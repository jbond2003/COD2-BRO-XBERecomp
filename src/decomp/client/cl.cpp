// client / cl: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <vector>
#include <cmath>
#include <cstring>

// ---- from ai_live_small4.cpp ----
// Small actor, path, sentient and Live/voice helpers in 0x200000-0x224FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/ai_live_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Live_ReturnTrue_220D30 (00220D30): returns true in al
void Live_ReturnTrue_220D30(X86Context& c) {
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// Live_ReturnTrue_220D70 (00220D70): returns true in al
void Live_ReturnTrue_220D70(X86Context& c) {
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// Live_ClearFlag_8DD120 (00220D80): clears the byte flag 0x8DD120
void Live_ClearFlag_8DD120(X86Context& c) {
    W8(0x8DD120u, uint8_t(0x0u));
    return Ret(c);
}

// Live_Stub_220F70 (00220F70): does nothing (ret 4)
void Live_Stub_220F70(X86Context& c) {
    return Ret(c, 0x4);
}

// Live_Stub_220F80 (00220F80): does nothing (ret 0xC)
void Live_Stub_220F80(X86Context& c) {
    return Ret(c, 0xC);
}

// Live_Stub_220F90 (00220F90): does nothing (ret 0xC)
void Live_Stub_220F90(X86Context& c) {
    return Ret(c, 0xC);
}

// Live_ReturnZero_220FA0 (00220FA0): returns 0 (ret 8)
void Live_ReturnZero_220FA0(X86Context& c) {
    c.eax = 0u;
    return Ret(c, 0x8);
}

// Live_ReturnZero_220FB0 (00220FB0): returns 0 (ret 4)
void Live_ReturnZero_220FB0(X86Context& c) {
    c.eax = 0u;
    return Ret(c, 0x4);
}

// Live_ReturnFalse_220FC0 (00220FC0): returns false in al (ret 8)
void Live_ReturnFalse_220FC0(X86Context& c) {
    SetLow8(c.eax, 0u);
    return Ret(c, 0x8);
}

// Live_ReturnZero_2210E0 (002210E0): returns 0 (ret 8)
void Live_ReturnZero_2210E0(X86Context& c) {
    c.eax = 0u;
    return Ret(c, 0x8);
}

// Live_ReturnZero_2210F0 (002210F0): returns 0 (ret 0x10)
void Live_ReturnZero_2210F0(X86Context& c) {
    c.eax = 0u;
    return Ret(c, 0x10);
}

// Live_Stub_221200 (00221200): does nothing
void Live_Stub_221200(X86Context& c) {
    return Ret(c);
}

// Live_Callback_223130 (00223130): calls 0x2931C0 and returns 1 (ret 4)
void Live_Callback_223130(X86Context& c) {
    CallAt(c, 0x002931C0, 0x00223135);
    c.eax = 0x1u;
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00220D30) { decomp::Live_ReturnTrue_220D30(ctx); }
DECOMP_FUNC(00220D70) { decomp::Live_ReturnTrue_220D70(ctx); }
DECOMP_FUNC(00220D80) { decomp::Live_ClearFlag_8DD120(ctx); }
DECOMP_FUNC(00220F70) { decomp::Live_Stub_220F70(ctx); }
DECOMP_FUNC(00220F80) { decomp::Live_Stub_220F80(ctx); }
DECOMP_FUNC(00220F90) { decomp::Live_Stub_220F90(ctx); }
DECOMP_FUNC(00220FA0) { decomp::Live_ReturnZero_220FA0(ctx); }
DECOMP_FUNC(00220FB0) { decomp::Live_ReturnZero_220FB0(ctx); }
DECOMP_FUNC(00220FC0) { decomp::Live_ReturnFalse_220FC0(ctx); }
DECOMP_FUNC(002210E0) { decomp::Live_ReturnZero_2210E0(ctx); }
DECOMP_FUNC(002210F0) { decomp::Live_ReturnZero_2210F0(ctx); }
DECOMP_FUNC(00221200) { decomp::Live_Stub_221200(ctx); }
DECOMP_FUNC(00223130) { decomp::Live_Callback_223130(ctx); }

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kSetRef = 0x0011D5D0;    // a script reference set to the argument (ecx the slot; ret 4)
}  // namespace

// clears the script state (esi): its counts and the 0x400 script references from +0x558; this in eax
uint32_t AnimScriptState_Clear(uint32_t self) {
    at<uint32_t>(self, 0x80) = 0;
    at<uint32_t>(self, 0x9C) = 0;
    at<uint32_t>(self, 0xB8) = 0;
    at<uint32_t>(self, 0x488) = 0;
    at<uint32_t>(self, 0x4E0) = 0;
    at<uint32_t>(self, 0x4E4) = 0;
    at<uint32_t>(self, 0x524) = 0;
    for (uint32_t i = 0; i < 0x400; i++)
        CallRegs(kSetRef, {{&X86Context::ecx, self + 0x558 + i * 4}, {&X86Context::ebx, self + 0x558 + i * 4},
                           {&X86Context::ebp, 0x400 - i}, {&X86Context::edi, 0}},
                 {0});
    at<uint32_t>(self, 0x21F0) = 0;
    at<uint32_t>(self, 0x220C) = 0;
    at<uint32_t>(self, 0x2228) = 0;
    at<uint32_t>(self, 0x25F8) = 0;
    at<uint32_t>(self, 0x2650) = 0;
    at<uint32_t>(self, 0x2654) = 0;
    at<uint32_t>(self, 0x2694) = 0;
    return self;
}
}  // namespace

// this in esi; this in eax
DECOMP_FUNC(0001D1B0) {
    ctx.eax = decomp::AnimScriptState_Clear(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// ---- from cg_com_small3.cpp ----
// Small client game, view, rumble, cvar, string and common helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/cg_com_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CL_GetConfigStringText (0027AB20): (index in EAX; called from 0x0032fd80): cl.configstrings[index]'s text (+6),
// null outside 0-0x3ff or for an unset string.
void CL_GetConfigStringText(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_0027AB3A;
    if (int32_t(c.eax) >= int32_t(0x400u)) goto loc_0027AB3A;
    c.eax = R32(c.eax * 4 + 0x9606B8u);
    if (c.eax == 0) goto loc_0027AB3A;
    c.eax = c.eax + 0x6u;
    return Ret(c);
loc_0027AB3A:
    c.eax = 0u;
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(0027AB20) { decomp::CL_GetConfigStringText(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// SCR_RedrawFrontBuffer (00293720): the front buffer redrawn as a 640x480 quad (an empty frame first, then one
// with clear flags 0xf3).
static void SCR_RedrawFrontBuffer(X86Context& c) {
    c.eax = c.esp - 0x64u;  // 00293720 lea eax, [esp-0x64]
    c.esp = c.esp - 0x64u;  // 00293724 sub esp, 0x64
    Push(c, c.eax);  // 00293727 push eax
    CallAt(c, 0x0005DDB0, 0x0029372D);  // 00293728 call 0x0005DDB0
    CallAt(c, 0x00064690, 0x00293732);  // 0029372D call 0x00064690
    Push(c, 0x0u);  // 00293732 push 0x00
    CallAt(c, 0x0005E430, 0x00293739);  // 00293734 call 0x0005E430
    CallAt(c, 0x00064EC0, 0x0029373E);  // 00293739 call 0x00064EC0
    CallAt(c, 0x00064660, 0x00293743);  // 0029373E call 0x00064660
    CallAt(c, 0x0006AAB0, 0x00293748);  // 00293743 call 0x0006AAB0
    Push(c, c.eax);  // 00293748 push eax
    c.ecx = c.esp + 0xCu;  // 00293749 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0029374D push ecx
    CallAt(c, 0x0005DE20, 0x00293753);  // 0029374E call 0x0005DE20
    Push(c, 0x43F00000u);  // 00293753 push 0x43F00000
    Push(c, 0x44200000u);  // 00293758 push 0x44200000
    Push(c, 0x0u);  // 0029375D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0029375F lea edx, [esp+0x1C]
    Push(c, 0x0u);  // 00293763 push 0x00
    Push(c, c.edx);  // 00293765 push edx
    CallAt(c, 0x0005DED0, 0x0029376B);  // 00293766 call 0x0005DED0
    CallAt(c, 0x00064690, 0x00293770);  // 0029376B call 0x00064690
    Push(c, 0xF3u);  // 00293770 push 0xF3
    CallAt(c, 0x0005E430, 0x0029377A);  // 00293775 call 0x0005E430
    c.eax = c.esp + 0x28u;  // 0029377A lea eax, [esp+0x28]
    Push(c, c.eax);  // 0029377E push eax
    CallAt(c, 0x0005E270, 0x00293784);  // 0029377F call 0x0005E270
    CallAt(c, 0x00064EC0, 0x00293789);  // 00293784 call 0x00064EC0
    CallAt(c, 0x00064660, 0x0029378E);  // 00293789 call 0x00064660
    c.esp = c.esp + 0x90u;  // 0029378E add esp, 0x90
    return Ret(c);  // 00293794 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293720) { decomp::exact::SCR_RedrawFrontBuffer(ctx); }

// ---- from cl.cpp ----
// The client's input commands: the key buttons (kbutton_t: two keys holding it down, the down time, the milliseconds
// held, active, was pressed) set by the +command and -command pairs, and the stance commands that set cl_stance and
// cl_stanceTemp.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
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
}  // namespace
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
namespace decomp::exact {
static void Func_002AC0B0(X86Context& c) {
    W32(0x9341B0u, 0x1u);  // 002AC0B0 mov dword ptr [0x009341B0], 0x01
    return Ret(c);  // 002AC0BA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AC0B0) { decomp::exact::Func_002AC0B0(ctx); }

// ---- from cl_angles.cpp ----
// The view angles moved by the pad's or keys' look buttons each frame (CL_AdjustAngles).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (xmm and x87 included): a load clears a register's upper lanes, the scalar
// arithmetic and cvtsi2ss keep them, as the game's instructions do.
namespace decomp {
namespace {

constexpr uint32_t kKeyState = 0x002ABED0;  // CL_KeyState(eax button): xmm0
constexpr uint32_t kCrtPow = 0x001F1A6C;    // the C library's pow on the x87 stack (st1 ** st0... as the game calls it)
constexpr uint32_t kLook = 0x0098B800;      // the look speeds (pitch, yaw, roll) eased towards the targets
constexpr uint32_t kViewAngles = 0x00961798;  // cl.viewangles (pitch, yaw)
constexpr uint32_t kFrameMsec = 0x0092BE90;   // cls.frametime (ms)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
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
    c.esp = esp;
    return c.eax;
}

float F_cl_angles(uint32_t a) { return kernel::G<float>(a); }
void Ld(X86Context& c, int r, float v) {
    c.xmm[r].u[1] = c.xmm[r].u[2] = c.xmm[r].u[3] = 0;
    c.xmm[r].f[0] = v;
}
void Zero(X86Context& c, int r) { c.xmm[r].u[0] = c.xmm[r].u[1] = c.xmm[r].u[2] = c.xmm[r].u[3] = 0; }

// ucomiss a, b then lahf (eax's ah set from the flags); true when equal and ordered
bool Equal(X86Context& c, float a, float b) {
    const bool u = std::isnan(a) || std::isnan(b);
    const uint32_t zf = u || a == b, cf = u || a < b;
    c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | uint32_t(u) << 2 | 2u | cf) << 8);
    return zf && !u;
}

// a key's state (CL_KeyState) in xmm0
float KeyState(X86Context& c, uint32_t button) {
    c.eax = button;
    Raw(kKeyState, {});
    return c.xmm[0].f[0];
}

// the ease factor pow(the double at 0x83ed90, |d| * 0x83ed98) of a distance d (its bits through reg, stored at the game's slot
// first), left on the x87 stack as the game's call leaves it
void PowOf(X86Context& c, float d, uint32_t X86Context::*const reg) {
    X86Context& ctx = c;
    c.*reg = std::bit_cast<uint32_t>(d) & 0x7FFFFFFFu;
    const float a = std::bit_cast<float>(c.*reg);
    x87_push(ctx, X87(double(a) * double(g(0x0083ED98))));
    x87_push(ctx, kernel::G<double>(0x0083ED90));  // a double constant
    Raw(kCrtPow, {});
}

// the factor, clamped to 0x83eb24 below and 0x83ece8 above, worked out again for each test as the game does; the
// three distance slots are the game's (registers ecx/edx/eax in turn for the bits)
float Factor(X86Context& c, float d, uint32_t X86Context::*const regs[3]) {
    X86Context& ctx = c;
    PowOf(c, d, regs[0]);
    bool low = double(g(0x0083EB24)) > X87_ST(0);
    x87_pop(ctx);
    if (low) return g(0x0083EB24);
    PowOf(c, d, regs[1]);
    const double r = X87_ST(0);
    const bool high = r > double(g(0x0083ECE8));
    x87_pop(ctx);
    if (high) return g(0x0083ECE8);
    PowOf(c, d, regs[2]);
    const float f = float(X87_ST(0));
    x87_pop(ctx);
    return f;
}

float CvtSi(X86Context& c, int r, int32_t v) {
    c.xmm[r].f[0] = float(v);
    return c.xmm[r].f[0];
}
}  // namespace

// CL_AdjustAngles: with the pad's look ease on (0x929c28's integer), the look buttons give targets for pitch and yaw
// (0x83eda4 for the first of a pair, 0x83eb68 for the second, times the zoom sensitivity 0x93e6b4 while zoomed,
// 0x933fd0); each look speed (0x98b800) eases towards its target by frametime times a factor
// pow(0x83ed90, |speed - target| * 0x83ed98) clamped to 0x83eb24..0x83ece8, times 0x83eda0 (0x83ed9c when the
// target is 0) and 0x83eb4c, not passing it; then the view angles move by the speeds. Without it, the key buttons
// turn the view directly by cl_yawspeed and cl_pitchspeed times frametime (and the zoom sensitivity).
void CL_AdjustAngles(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    auto& x = c.xmm;
    const uint32_t e = esp0 - 0x34;  // the game's esp after its locals and esi
    c.esp = e;
    c.eax = kernel::R32(0x00929C28);
    c.ecx = kernel::R32(c.eax + 0x20);
    if (c.ecx != 0) {
        const uint32_t target = e + 0x28;  // pitch, yaw, roll
        Zero(c, 2);
        x[4] = x[2];
        x[3] = x[2];
        kernel::G<float>(target + 8) = x[2].f[0];
        kernel::G<float>(target + 4) = x[4].f[0];
        kernel::G<float>(target) = x[3].f[0];
        KeyState(c, 0x00933F00);
        Ld(c, 5, g(0x0083EDA4));
        Ld(c, 6, g(0x0083EB68));
        if (!Equal(c, x[0].f[0], x[2].f[0])) {
            x[4] = x[5];
            kernel::G<float>(target + 4) = x[4].f[0];
        } else if (KeyState(c, 0x00933EE8), !Equal(c, x[0].f[0], x[2].f[0])) {
            x[4] = x[6];
            kernel::G<float>(target + 4) = x[4].f[0];
        }
        KeyState(c, 0x00933F48);
        if (!Equal(c, x[0].f[0], x[2].f[0])) {
            x[3] = x[5];
            kernel::G<float>(target) = x[3].f[0];
        } else if (KeyState(c, 0x00933F60), !Equal(c, x[0].f[0], x[2].f[0])) {
            x[3] = x[6];
            kernel::G<float>(target) = x[3].f[0];
        }
        c.eax = kernel::R32(0x00933FD0);
        if (c.eax != 0) {
            c.eax = kernel::R32(0x0093E6B4);
            Ld(c, 0, F_cl_angles(c.eax + 0x1C));
            x[0].f[0] = x[0].f[0] * x[3].f[0];
            kernel::G<float>(target) = x[0].f[0];
            Ld(c, 0, F_cl_angles(c.eax + 0x1C));
            x[0].f[0] = x[0].f[0] * x[4].f[0];
            kernel::G<float>(target + 4) = x[0].f[0];
            Ld(c, 0, F_cl_angles(c.eax + 0x1C));
            x[0].f[0] = x[0].f[0] * x[2].f[0];
            kernel::G<float>(target + 8) = x[0].f[0];
        }
        c.esp = e - 4;
        c.edi = kernel::R32(kFrameMsec);
        const int32_t msec = int32_t(c.edi);
        for (c.esi = 0; int32_t(c.esi) < 0xC; c.esi += 4) {
            const uint32_t look = kLook + c.esi;
            const float t = F_cl_angles(target + c.esi);
            Ld(c, 0, t);
            const bool zero = Equal(c, t, x[2].f[0]);
            Ld(c, 0, zero ? g(0x0083ED9C) : g(0x0083EDA0));
            const float speed = x[0].f[0];
            const float cur = F_cl_angles(look);
            Ld(c, 0, cur);
            if (t > cur) {
                // rising towards the target
                x[0].f[0] = x[0].f[0] - t;
                const float d = x[0].f[0];
                static uint32_t X86Context::*const regs[3] = {&X86Context::ecx, &X86Context::edx,
                                                                    &X86Context::eax};
                Ld(c, 1, Factor(c, d, regs));
                CvtSi(c, 0, msec);
                x[0].f[0] = x[0].f[0] * x[1].f[0];
                x[0].f[0] = x[0].f[0] * speed;
                x[0].f[0] = x[0].f[0] * g(0x0083EB4C);
                x[0].f[0] = x[0].f[0] + F_cl_angles(look);
                const bool past = x[0].f[0] > t;
                kernel::G<float>(look) = x[0].f[0];
                if (past) {
                    c.ecx = std::bit_cast<uint32_t>(t);
                    kernel::W32(look, c.ecx);
                }
            } else {
                if (!(cur > t)) continue;  // equal (or unordered): xmm2 not cleared again
                // falling towards the target
                Ld(c, 0, cur);
                x[0].f[0] = x[0].f[0] - t;
                const float d = x[0].f[0];
                static uint32_t X86Context::*const regs[3] = {&X86Context::edx, &X86Context::eax,
                                                                    &X86Context::ecx};
                Ld(c, 0, Factor(c, d, regs));
                CvtSi(c, 1, msec);
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                x[1].f[0] = x[1].f[0] * speed;
                x[1].f[0] = x[1].f[0] * g(0x0083EB4C);
                Ld(c, 0, F_cl_angles(look));
                x[0].f[0] = x[0].f[0] - x[1].f[0];
                Ld(c, 1, t);
                const bool past = x[1].f[0] > x[0].f[0];
                kernel::G<float>(look) = x[0].f[0];
                if (past) {
                    c.edx = std::bit_cast<uint32_t>(t);
                    kernel::W32(look, c.edx);
                }
            }
            Zero(c, 2);
        }
        // the view angles moved by the speeds
        Ld(c, 1, g(0x0083EB4C));
        CvtSi(c, 0, msec);
        x[2] = x[0];
        x[2].f[0] = x[2].f[0] * F_cl_angles(kLook + 4);
        x[0].f[0] = x[0].f[0] * F_cl_angles(kLook);
        x[2].f[0] = x[2].f[0] * x[1].f[0];
        x[2].f[0] = x[2].f[0] + F_cl_angles(kViewAngles + 4);
        x[0].f[0] = x[0].f[0] * x[1].f[0];
        x[0].f[0] = x[0].f[0] + F_cl_angles(kViewAngles);
        kernel::G<float>(kViewAngles + 4) = x[2].f[0];
        kernel::G<float>(kViewAngles) = x[0].f[0];
    } else {
        // the key buttons turn the view directly
        c.eax = kernel::R32(0x00933FD0);
        CvtSi(c, 2, int32_t(kernel::R32(kFrameMsec)));
        if (c.eax != 0) {
            c.eax = kernel::R32(0x0093E6B4);
            x[2].f[0] = x[2].f[0] * F_cl_angles(c.eax + 0x1C);
        }
        c.eax = kernel::R32(0x00933FB8);
        x[2].f[0] = x[2].f[0] * g(0x0083EB4C);
        if (c.eax == 0) {
            c.esi = kernel::R32(0x00929B1C);  // cl_yawspeed
            KeyState(c, 0x00933F00);
            Ld(c, 3, F_cl_angles(kViewAngles + 4));
            x[0].f[0] = x[0].f[0] * x[2].f[0];
            x[0].f[0] = x[0].f[0] * F_cl_angles(c.esi + 0x1C);
            x[3].f[0] = x[3].f[0] - x[0].f[0];
            kernel::G<float>(kViewAngles + 4) = x[3].f[0];
            KeyState(c, 0x00933EE8);
            x[0].f[0] = x[0].f[0] * x[2].f[0];
            x[0].f[0] = x[0].f[0] * F_cl_angles(c.esi + 0x1C);
            x[0].f[0] = x[0].f[0] + x[3].f[0];
            kernel::G<float>(kViewAngles + 4) = x[0].f[0];
        }
        c.esi = kernel::R32(0x00934A60);  // cl_pitchspeed
        KeyState(c, 0x00933F48);
        x[0].f[0] = x[0].f[0] * F_cl_angles(c.esi + 0x1C);
        Ld(c, 3, F_cl_angles(kViewAngles));
        x[0].f[0] = x[0].f[0] * x[2].f[0];
        x[3].f[0] = x[3].f[0] - x[0].f[0];
        kernel::G<float>(kViewAngles) = x[3].f[0];
        KeyState(c, 0x00933F60);
        x[0].f[0] = x[0].f[0] * F_cl_angles(c.esi + 0x1C);
        x[0].f[0] = x[0].f[0] * x[2].f[0];
        x[0].f[0] = x[0].f[0] + x[3].f[0];
        kernel::G<float>(kViewAngles) = x[0].f[0];
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}
}  // namespace

DECOMP_FUNC(002B4170) { decomp::CL_AdjustAngles(ctx); }

// ---- from cl_buttons.cpp ----
// The client's user command buttons, decompiled: the key buttons held or pressed since the last command set as the
// command's button bits.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// CL_CmdButtons: each key button (kbutton_t, 0x18 bytes: +0 held, +4 pressed since the last command; the pressed
// flag cleared) sets its bit in the command's buttons (+4, +5): the seven at 0x934030 bits 0 to 6 of +4, the seven at
// 0x9340f0 bits 0 to 6 of +5; bit 7 of +4 when 0x92eff0 is set and 0x92bdf4 is not, bit 2 of +5 when 0x961770 is set.
// ecx 0, edx the first button's held word with its low byte 0x40
void CL_CmdButtons(uint32_t cmd) {
    for (uint32_t row = 0; row < 2; row++) {
        const uint32_t first = row == 0 ? 0x00934030u : 0x009340F0u;
        for (uint32_t i = 0; i < 7; i++) {
            const uint32_t button = first + i * 0x18;
            if (title_global<uint32_t>(button) != 0 || title_global<uint32_t>(button + 4) != 0)
                at<uint8_t>(cmd, 4 + row) |= uint8_t(1u << i);
            title_global<uint32_t>(button + 4) = 0;
        }
    }
    if (title_global<uint32_t>(0x0092EFF0) != 0 && title_global<uint32_t>(0x0092BDF4) == 0) at<uint8_t>(cmd, 4) |= 0x80;
    if (title_global<uint32_t>(0x00961770) != 0) at<uint8_t>(cmd, 5) |= 0x04;
    t_ctx->ecx = 0;
    t_ctx->edx = (title_global<uint32_t>(0x00934030) & ~0xFFu) | 0x40;
}
}  // namespace
}  // namespace

// the command in eax
DECOMP_FUNC(002ABC30) {
    decomp::CL_CmdButtons(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from cl_cmds.cpp ----
// The client's console commands and small setup pieces: key bindings cleared, button names translated, commands
// forwarded to the server, the URL command, the local connection reset, the controller config executed, the loading
// screen's subtitle timer and the client's skeleton for a model.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kCmdArgv3 = 0x0092DF9C;  // its third
constexpr uint32_t kBindings = 0x0093425C;  // the keys' binding strings (8 bytes a key)
constexpr uint32_t kZFree = 0x000428D0;
constexpr uint32_t kCopyString = 0x00299C80;  // CopyString(ebx string)
constexpr uint32_t kBindsChanged = 0x009403EC;  // the modified flags (bit 0: the bindings)

// a key's binding freed and set to "" (CopyString of ""), the bindings marked changed; eax the new string
// the game's stack depth for the life of the scope (its pushes)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

uint32_t ClearBinding(uint32_t key) {
    const uint32_t b = title_global<uint32_t>(kBindings + key * 8);
    if (b != 0) Call(kZFree, {b});
    const uint32_t s = CallReg(&X86Context::ebx, kEmpty, kCopyString, {});
    title_global<uint32_t>(kBindings + key * 8) = s;
    title_global<uint32_t>(kBindsChanged) |= 1;
    return s;
}
}  // namespace

// a model's client skeleton (+0x20) made when it has none: (bone count +0x2f) * 64 + 0x30 bytes of hunk (0x42c20,
// tagged for cl_cgame.cpp line 0x236) given to the object (0x240c00); eax the skeleton or the call's result
uint32_t CL_DObjCreateSkeleton(uint32_t obj) {
    if (at<uint32_t>(obj, 0x20) != 0) return at<uint32_t>(obj, 0x20);
    const uint32_t size = (uint32_t(at<uint8_t>(obj, 0x2F)) << 6) + 0x30;
    const uint32_t mem = Call(0x00042C20, {size, 0x0083534C, 0x00835354, 0x236});
    return Call(0x00240C00, {obj, mem});
}

// a button's display name (eax): "t:" names copied without the prefix into `out` (ecx, "%s") and `out` returned;
// otherwise the name's entry in the 19 button names (0x8d5a98: name, value) or 0
uint32_t Key_TranslateButtonName(uint32_t name, uint32_t out) {
    if (Call(0x001F1486, {name, 0x008377B0, 2}) == 0) {
        Call(0x001EE901, {out, 0x0082DDD4, name + 2});
        return out;
    }
    for (uint32_t i = 0; i < 0x13; i++)
        if (Call(0x001F1443, {name, title_global<uint32_t>(0x008D5A98 + i * 8)}) == 0) return title_global<uint32_t>(0x008D5A9C + i * 8);
    return 0;
}

// the URL command: its first argument opened (0x441c0, "open", 99999); when that fails and there are 4 or more
// arguments, the third read as a number (atoi). eax as the code leaves it
uint32_t CL_ShellExecute_URL_f() {
    const uint32_t url = title_global<uint32_t>(kCmdArgc) <= 1 ? kEmpty : title_global<uint32_t>(kCmdArgv1);
    if (url == 0) return 0;
    const uint32_t r = Call(0x000441C0, {url, 0x00834430, 0x1869F});
    if (r != 0) return r;
    const int32_t argc = title_global<int32_t>(kCmdArgc);
    if (argc < 4) return uint32_t(argc);
    return Call(0x001EEB81, {title_global<uint32_t>(kCmdArgv3)});
}

// a command forwarded to the server while connected (0x92bdf0 state 2) with arguments: the arguments from the first
// (0x2aaa10, eax 1) copied (strncpy, 127 bytes and a 0) into the next of the 64 reliable command slots (0x92f5fc,
// 0x80 bytes, counter 0x92f5f4). eax as the code leaves it (the caller's when not connected)
uint32_t CL_ForwardToServer_f(uint32_t eax) {
    if (title_global<uint32_t>(0x0092BDF0) != 2) return eax;
    if (title_global<int32_t>(kCmdArgc) <= 1) return 1;
    const uint32_t args = CallEax(0x002AAA10, 1, {});  // Cmd_ArgsFrom(eax 1)
    const uint32_t n = title_global<uint32_t>(0x0092F5F4) + 1;
    title_global<uint32_t>(0x0092F5F4) = n;
    const uint32_t slot = ((n & 0x3F) << 7) + 0x0092F5FC;
    const uint32_t r = Call(0x001EED80, {slot, args, 0x7F});
    at<uint8_t>(slot, 0x7F) = 0;
    return r;
}

// every key's binding cleared; eax the last binding word seen
uint32_t Key_Unbindall_f() {
    uint32_t eax = 0;
    for (uint32_t k = 0; k < 0x100; k++) {
        eax = title_global<uint32_t>(kBindings + k * 8);
        if (eax != 0) eax = ClearBinding(k);
    }
    return eax;
}

// the controller config (esi, 1 to 3, else the fourth) stored in cg_controllerconfig and its style_e/f/g/h.cfg
// executed (Cbuf_AddText 0x2aabb0 with eax, then 0x2c62b0)
uint32_t CL_ExecControllerConfig(uint32_t config) {
    const float f = float(int32_t(config));
    Call(0x0029FDD0, {0x0082E084, Bits(f)});
    uint32_t cmd = 0x0082DFF4;
    if (config == 1) cmd = 0x0082E030;
    else if (config == 2) cmd = 0x0082E01C;
    else if (config == 3) cmd = 0x0082E008;
    const uint32_t r = CallEax(0x002AABB0, cmd, {});
    return CallEax(0x002C62B0, r, {});
}

// the loading subtitle's timer (0x92708c) moved on by `ms` (times 0.001, x87); once past its end (0x926e24) while the
// loading screen is up (0x95f474), the next subtitle line shown (0x32f650 of 0x926e30, eax 0, through the caller's
// argument slot `slot`). eax as the code leaves it
uint32_t SCR_UpdateLoadingSubtitle(uint32_t slot) {
    double t = double(int32_t(kernel::R32(slot)));
    t = X87(t * title_global<double>(0x0083EF88));
    t = X87(t + double(title_global<float>(0x0092708C)));
    title_global<float>(0x0092708C) = float(t);
    const uint32_t screen = title_global<uint32_t>(0x0095F474);
    if (screen == 0) return 0;
    if (!(title_global<float>(0x0092708C) > title_global<float>(0x00926E24))) return screen;
    kernel::W32(slot, 0x00926E30);
    return CallEax(0x0032F650, 0, {0x00926E30});
}

// the bone matrix of the bone `name` (esi) of `obj` (edi): its index (0x23aea0), 0 when not found; the object's
// skeleton made when it has none (as CL_DObjCreateSkeleton, line 0x21c); the matrix at skeleton + 0x30 + (the
// object's bone base +0x60 + index) * 64, or index * 64 with no skeleton
uint32_t CL_DObjGetBoneMatrix(uint32_t obj, uint32_t name) {
    const uint32_t index = CallRegs(0x0023AEA0, {{&X86Context::eax, obj}, {&X86Context::esi, name}, {&X86Context::edi, obj}}, {});
    if (int32_t(index) < 0) return 0;
    if (at<uint32_t>(obj, 0x20) == 0) {
        const uint32_t size = (uint32_t(at<uint8_t>(obj, 0x2F)) << 6) + 0x30;
        const uint32_t mem = Call(0x00042C20, {size, 0x0083534C, 0x00835354, 0x21C});
        Call(0x00240C00, {obj, mem});
    }
    const uint32_t skel = at<uint32_t>(obj, 0x20);
    if (skel == 0) return index << 6;
    return (uint32_t(at<uint8_t>(obj, 0x60)) << 6) + skel + 0x30 + (index << 6);
}

// every key's down state (0x934258, 8 bytes a key) cleared and the down count (0x92eff0) counted back to 0; a held key
// bound to a "+command" (except ` and ~, and escape while the console is open: 0x9617a8 and 0x92bdf4 bit 0) gets its
// "-command key 0" (Com_sprintf "-%s %i %i\n" into a 0x400 buffer, esi size, edi buffer) added to the command buffer
void Key_ClearStates() {
    title_global<uint32_t>(0x0092EFF0) = 0;
    GuestArray<uint32_t, 0x100> buf({});
    for (uint32_t k = 0; k < 0x100; k++) {
        const uint32_t down = 0x00934258 + k * 8;
        if (title_global<uint8_t>(down) & 3) {
            const int32_t n = title_global<int32_t>(0x0092EFF0) - 1;
            title_global<uint32_t>(down) = 0;
            title_global<int32_t>(0x0092EFF0) = n < 0 ? 0 : n;
            const bool console_escape = title_global<uint32_t>(0x009617A8) != 0 && (title_global<uint8_t>(0x0092BDF4) & 1) && k == 0x1B;
            const uint32_t b = title_global<uint32_t>(kBindings + k * 8);
            if (k != 0x60 && k != 0x7E && !console_escape && b != 0 && at<uint8_t>(b, 0) == '+') {
                CallRegs(0x002A9460, {{&X86Context::esi, 0x400}, {&X86Context::edi, buf.addr()}}, {0x008344E8, b + 1, k, 0});
                CallEax(0x002AABB0, buf.addr(), {});
            }
        }
        title_global<uint32_t>(down) = 0;
    }
}

// the user command made for this frame into `out` (ebx): the view angles moved (CL_AdjustAngles), and unless the
// client is paused (0x934a5c cvar), the buttons (0x2abc30), the key moves (0x2b3f40), the analog moves (0x2b39e0) and
// the joystick moves (0x2b3e60) gathered, the view pitch and yaw compensations (cvars at 0x92f54c and 0x93ef60) added
// to the view (0x961798, 0x96179c) and the cvars set back to "0", and the pitch kept within 90 degrees of its value at
// the start; then the command finished (0x2abb30, edx). The calls pass their registers on as the code does; eax `out`
uint32_t CL_CreateCmd(uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t esi = ctx.esi, edi = ctx.edi;
    const float old_pitch = title_global<float>(0x00961798);
    GuestArray<uint32_t, 11> cmd({});
    const uint32_t c = cmd.addr();
    kernel::CallGuest(ctx, 0x002B4170, {});
    for (uint32_t i = 0; i < 11; i++) at<uint32_t>(c, i * 4) = 0;
    ctx.edi = c + 0x2C;  // past the zeroed command, as rep stosd leaves it
    ctx.eax = title_global<uint32_t>(0x00934A5C);
    ctx.ecx = at<uint32_t>(ctx.eax, 0x20);
    if (ctx.ecx == 0) {
        ctx.eax = c;
        ctx.esi = kernel::CallGuest(ctx, 0x002ABC30, {});
        kernel::CallGuest(ctx, 0x002B3F40, {});
        ctx.edi = ctx.esi;
        kernel::CallGuest(ctx, 0x002B39E0, {});
        ctx.ecx = ctx.esi;
        kernel::CallGuest(ctx, 0x002B3E60, {});
        const float zero = g(0x0083EAFC);
        ctx.ecx = title_global<uint32_t>(0x0092F54C);
        const float pc = at<float>(ctx.ecx, 0x1C);
        if (pc != zero) {
            const float p = title_global<float>(0x00961798) + pc;
            title_global<float>(0x00961798) = p;
            kernel::CallGuest(ctx, 0x0029C030, {0x00835158, 0x0082E098, 1});
        }
        ctx.ecx = title_global<uint32_t>(0x0093EF60);
        const float yc = at<float>(ctx.ecx, 0x1C);
        if (yc != zero) {
            const float y = yc + title_global<float>(0x0096179C);
            title_global<float>(0x0096179C) = y;
            kernel::CallGuest(ctx, 0x0029C030, {0x00835140, 0x0082E098, 1});
        }
        const float p = title_global<float>(0x00961798);
        const float limit = g(0x0083EB64);
        const float up = p - old_pitch;
        if (up > limit) title_global<float>(0x00961798) = old_pitch + limit;
        else {
            const float down = old_pitch - p;
            if (down > limit) title_global<float>(0x00961798) = old_pitch - limit;
        }
    }
    ctx.edx = c;
    kernel::CallGuest(ctx, 0x002ABB30, {});
    for (uint32_t i = 0; i < 11; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(c, i * 4);
    ctx.esi = esi, ctx.edi = edi;
    return out;
}

// the frame's user command made while connected (0x92bdf0 state 2): the frame time (0x947710 less the last 0x92e94c,
// at most 100) kept in 0x92f130, the command counter (0x9622ac) moved on and the command (CL_CreateCmd) stored in
// its slot of the 64 (0x9617ac, 0x2c bytes)
void CL_CreateNewCommands() {
    if (title_global<uint32_t>(0x0092BDF0) != 2) return;
    const uint32_t now = title_global<uint32_t>(0x00947710);
    const uint32_t msec = now - title_global<uint32_t>(0x0092E94C);
    title_global<uint32_t>(0x0092F130) = msec > 100 ? 100 : msec;
    const uint32_t n = title_global<uint32_t>(0x009622AC) + 1;
    title_global<uint32_t>(0x009622AC) = n;
    title_global<uint32_t>(0x0092E94C) = now;
    GuestArray<uint32_t, 11> cmd({});
    CallReg(&X86Context::ebx, cmd.addr(), 0x002C7A90, {});
    const uint32_t slot = (n & 0x3F) * 0x2C + 0x009617AC;
    for (uint32_t i = 0; i < 11; i++) at<uint32_t>(slot, i * 4) = at<uint32_t>(cmd.addr(), i * 4);
}
namespace {
// a key's name table (0x8d30b8 names, 0x8d3518 the translated ones: name, key) searched for `key`: the name or 0
uint32_t KeyTableName(uint32_t table, int32_t key) {
    if (title_global<uint32_t>(table) == 0) return 0;
    for (uint32_t t = table;; t += 8) {
        if (key == at<int32_t>(t, 4)) return t;
        if (at<uint32_t>(t, 8) == 0) return 0;
    }
}

// a key's hex name "0xHL" written to the name buffer (0x98b5c8)
uint32_t KeyHexName(int32_t key) {
    const int32_t hi = key >> 4;
    const int32_t lo = key & 0xF;
    title_global<uint8_t>(0x0098B5C8) = '0';
    title_global<uint8_t>(0x0098B5C9) = 'x';
    title_global<uint8_t>(0x0098B5CA) = uint8_t(hi > 9 ? hi + 0x57 : hi + 0x30);
    title_global<uint8_t>(0x0098B5CB) = uint8_t(lo > 9 ? lo + 0x57 : lo + 0x30);
    title_global<uint8_t>(0x0098B5CC) = 0;
    return 0x0098B5C8;
}

}  // namespace

// the bindings listed: each bound key's name made as Key_KeynumToString does (the printing is gone from this build)
uint32_t Key_Bindlist_f() {
    for (int32_t k = 0; k < 0x100; k++) {
        const uint32_t b = title_global<uint32_t>(kBindings + uint32_t(k) * 8);
        if (b == 0 || at<uint8_t>(b, 0) == 0) continue;
        if (k > 0x20 && k < 0x7F && k != 0x22) {
            title_global<uint8_t>(0x0098B5C8) = uint8_t(Call(0x001EFD6D, {uint32_t(k)}));
            title_global<uint8_t>(0x0098B5C9) = 0;
            if (k != 0x3B) continue;
        }
        if (KeyTableName(0x008D30B8, k) == 0) KeyHexName(k);
    }
    // what the last key leaves in eax: its binding when it has none, its record in the names, or its first digit
    const uint32_t b = title_global<uint32_t>(kBindings + 0xFF * 8);
    if (b == 0 || at<uint8_t>(b, 0) == 0) return b;
    for (uint32_t r = 0x008D30B8; title_global<uint32_t>(r) != 0; r += 8)
        if (title_global<uint32_t>(r + 4) == 0xFF) return r;
    return 0x0F + 0x57;
}

// the keys bound to "+activate", "toggle cl_run" and "+speed" named (Key_KeynumToString, translated, 7 characters)
// into the menu's (ebx) three empty name strings (+0x48, +0x4c, +0x50), the first key found for each; +0x54 set to 1
void Key_GetKeyNameForCommand(uint32_t menu) {
    StackDepth pushes(12);  // ebp, esi, edi
    for (uint32_t k = 0; k < 0x100; k++) {
        const uint32_t b = title_global<uint32_t>(kBindings + k * 8);
        static constexpr uint32_t kCommands[3] = {0x0082DFC0, 0x0082DFB0, 0x0082DFA8};
        for (uint32_t i = 0; i < 3; i++) {
            const uint32_t dst = at<uint32_t>(menu, 0x48 + i * 4);
            if (at<uint8_t>(dst, 0) != 0 || b == 0 || Call(0x000441C0, {b, kCommands[i], 0x1869F}) != 0) continue;
            const uint32_t name = CallRegs(0x002AB980, {{&X86Context::eax, k}, {&X86Context::edi, 1}, {&X86Context::esi, b},
                                                        {&X86Context::ebp, k}}, {});
            const uint32_t out = at<uint32_t>(menu, 0x48 + i * 4);
            Call(0x001EED80, {out, name, 7});
            at<uint8_t>(out, 7) = 0;
            break;
        }
    }
    at<uint8_t>(menu, 0x54) = 1;
}

// the pad's moves added to the command (ecx): the speed button (+4 bit 0x10) set by the run mode cvar (0x929c04: 2
// always, 1 never, else when cl_run 0x934c70 equals the speed key 0x933fd0); the frame scale (msec 0x92be90, times
// the run scale 0x93e6b4 while running, times 0.001); the side move (+0x15, from 0x961750) and up move (+0x16,
// 0x961758) added and kept to -128..127; the forward axis (0x961754) added to the forward move (+0x14) the same way,
// or with the look cvar (0x9341b0) turned into pitch (0x961798) by the pitch speed (0x934a60) and the scale
void CL_JoystickMove(uint32_t cmd) {
    auto clamp = [](int32_t v) -> uint8_t { return v < -128 ? 0x80 : v > 127 ? 0x7F : uint8_t(v); };
    const int32_t mode = at<int32_t>(title_global<uint32_t>(0x00929C04), 0x20);
    if (mode != 1) {
        if (mode == 2 || (at<uint32_t>(title_global<uint32_t>(0x00934C70), 0x20) ^ title_global<uint32_t>(0x00933FD0)) == 0)
            at<uint8_t>(cmd, 4) |= 0x10;
    }
    float f = float(title_global<int32_t>(0x0092BE90));
    if (title_global<uint32_t>(0x00933FD0) != 0) f = f * at<float>(title_global<uint32_t>(0x0093E6B4), 0x1C);
    f = f * g(0x0083EB4C);
    X86Context& ctx = *t_ctx;
    ctx.xmm[0].f[0] = f;  // xmm0 left holding the scale
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint8_t>(cmd, 0x15) = clamp(Wrap(uint32_t(int32_t(at<int8_t>(cmd, 0x15))) + title_global<uint32_t>(0x00961750)));
    if (title_global<uint32_t>(0x009341B0) != 0) {
        float x = float(title_global<int32_t>(0x00961754));
        x = x * at<float>(title_global<uint32_t>(0x00934A60), 0x1C);
        x = x * f;
        x = x + title_global<float>(0x00961798);
        title_global<float>(0x00961798) = x;
    } else {
        at<uint8_t>(cmd, 0x14) = clamp(Wrap(uint32_t(int32_t(at<int8_t>(cmd, 0x14))) + title_global<uint32_t>(0x00961754)));
    }
    at<uint8_t>(cmd, 0x16) = clamp(Wrap(uint32_t(int32_t(at<int8_t>(cmd, 0x16))) + title_global<uint32_t>(0x00961758)));
}
}  // namespace

// cdecl: (unused, the object)
DECOMP_FUNC(0027F8E0) {
    ctx.eax = decomp::CL_DObjCreateSkeleton(decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the output in ecx
DECOMP_FUNC(00292EE0) {
    ctx.eax = decomp::Key_TranslateButtonName(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B31F0) {
    ctx.eax = decomp::CL_ShellExecute_URL_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B32B0) {
    ctx.eax = decomp::CL_ForwardToServer_f(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C1D60) {
    ctx.eax = decomp::Key_Unbindall_f();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
}  // namespace decomp::exact
namespace decomp::exact {
static void Key_Unbind_f(X86Context& c) {
    if (R32(0x934248u) == 0x2u) {  // 002C1DB7 jnz 0x002C1DFD
        Push(c, c.esi);  // 002C1DB9 push esi
        Push(c, c.edi);  // 002C1DBA push edi
        c.edi = R32(0x92DF94u);  // 002C1DBB mov edi, [0x0092DF94]
        CallAt(c, 0x002B3490, 0x002C1DC6);  // 002C1DC1 call 0x002B3490
        c.esi = c.eax;  // 002C1DC6 mov esi, eax
        if (c.esi != 0xFFFFFFFFu) {  // 002C1DCB jz 0x002C1DFB
            c.eax = R32(c.esi * 8 + 0x93425Cu);  // 002C1DCD mov eax, [esi*8+0x93425C]
            if (c.eax != 0) {  // 002C1DD6 jz 0x002C1DE1
                Push(c, c.eax);  // 002C1DD8 push eax
                CallAt(c, 0x000428D0, 0x002C1DDE);  // 002C1DD9 call 0x000428D0
                c.esp = c.esp + 0x4u;  // 002C1DDE add esp, 0x04
            }
            Push(c, c.ebx);  // 002C1DE1 push ebx
            c.ebx = 0x82DFEBu;  // 002C1DE2 mov ebx, 0x82DFEB
            CallAt(c, 0x00299C80, 0x002C1DEC);  // 002C1DE7 call 0x00299C80
            W32(c.esi * 8 + 0x93425Cu, c.eax);  // 002C1DEC mov [esi*8+0x93425C], eax
            W32(0x9403ECu, R32(0x9403ECu) | 0x1u);  // 002C1DF3 or dword ptr [0x009403EC], 0x01
            c.ebx = Pop(c);  // 002C1DFA pop ebx
        }
        c.edi = Pop(c);  // 002C1DFB pop edi
        c.esi = Pop(c);  // 002C1DFC pop esi
    }
    return Ret(c);  // 002C1DFD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C1DB0) { decomp::exact::Key_Unbind_f(ctx); }

// cdecl: five values
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// the local connection reset (0x933608, 0x830 bytes zeroed): the five given values at +8..+0x18, the qport (cvar
// net_qport's value, truncated) at +0x1c, the state at +0x24 set to 1, and the client state (0x92bdf0) 5 with the
// cgame running, else 1; eax that state
static void CL_ResetLocalConnection(X86Context& c) {
    Push(c, 0x8344A8u);  // 002C1B80 push 0x8344A8
    CallAt(c, 0x00299710, 0x002C1B8A);  // 002C1B85 call 0x00299710
    c.xmm[0] = X86Xmm{};  // 002C1B8A xorps xmm0, xmm0
    c.edx = 0u;  // 002C1B8D xor edx, edx
    c.esp = c.esp + 0x4u;  // 002C1B8F add esp, 0x04
    if (c.eax != c.edx) {  // 002C1B94 jz 0x002C1B9B
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002C1B96 movss xmm0, dword ptr [eax+0x1C]
    }
    c.eax = 0u;  // 002C1B9B xor eax, eax
    Push(c, c.edi);  // 002C1B9D push edi
    c.ecx = 0x20Cu;  // 002C1B9E mov ecx, 0x20C
    c.edi = 0x933608u;  // 002C1BA3 mov edi, 0x933608
    x86_rep_stos(c, kernel::g_base, 4);  // 002C1BA8 rep stosd
    c.eax = R32(c.esp + 0x8u);  // 002C1BAA mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 002C1BAE mov ecx, [esp+0x0C]
    W32(0x933610u, c.eax);  // 002C1BB2 mov [0x00933610], eax
    c.eax = R32(c.esp + 0x10u);  // 002C1BB7 mov eax, [esp+0x10]
    W32(0x933614u, c.ecx);  // 002C1BBB mov [0x00933614], ecx
    c.ecx = R32(c.esp + 0x14u);  // 002C1BC1 mov ecx, [esp+0x14]
    W32(0x933618u, c.eax);  // 002C1BC5 mov [0x00933618], eax
    c.eax = R32(c.esp + 0x18u);  // 002C1BCA mov eax, [esp+0x18]
    W32(0x93361Cu, c.ecx);  // 002C1BCE mov [0x0093361C], ecx
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002C1BD4 cvttss2si ecx, xmm0
    W32(0x933620u, c.eax);  // 002C1BD8 mov [0x00933620], eax
    W32(0x933624u, c.ecx);  // 002C1BDD mov [0x00933624], ecx
    c.ecx = R32(0x93F7F8u);  // 002C1BE3 mov ecx, [0x0093F7F8]
    c.eax = 0u;  // 002C1BE9 xor eax, eax
    SetLow8(c.eax, (c.ecx != c.edx) ? 1u : 0u);  // 002C1BED setnz al
    W32(0x933608u, c.edx);  // 002C1BF0 mov [0x00933608], edx
    W32(0x933628u, c.edx);  // 002C1BF6 mov [0x00933628], edx
    W32(0x93362Cu, 0x1u);  // 002C1BFC mov dword ptr [0x0093362C], 0x01
    c.edi = Pop(c);  // 002C1C06 pop edi
    c.eax = c.eax * 4 + 0x1u;  // 002C1C07 lea eax, [eax*4+0x01]
    W32(0x92BDF0u, c.eax);  // 002C1C0E mov [0x0092BDF0], eax
    return Ret(c);  // 002C1C13 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C1B80) { decomp::exact::CL_ResetLocalConnection(ctx); }

// the config in esi
DECOMP_FUNC(00331030) {
    ctx.eax = decomp::CL_ExecControllerConfig(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the milliseconds
DECOMP_FUNC(00331F70) {
    ctx.eax = decomp::SCR_UpdateLoadingSubtitle(ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the bone name in eax, the object in edi
DECOMP_FUNC(0027FA50) {
    ctx.eax = decomp::CL_DObjGetBoneMatrix(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002D57C0) {
    decomp::Key_ClearStates();
    decomp::ReturnCdecl(ctx);
}

// the output in ebx
DECOMP_FUNC(002C7A90) {
    ctx.eax = decomp::CL_CreateCmd(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CD450) {
    decomp::CL_CreateNewCommands();
    decomp::ReturnCdecl(ctx);
}

// the name in edi
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
}  // namespace decomp::exact
namespace decomp::exact {
static void Key_StringToKeynum(X86Context& c) {
    uint32_t ua = 0;
    if (c.edi == 0) goto loc_002B356D;  // 002B3492 jz 0x002B356D
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 002B3498 mov al, byte ptr [edi]
    if ((c.eax & 0xFF) == 0) goto loc_002B356D;  // 002B349C jz 0x002B356D
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 002B34A2 mov cl, byte ptr [edi+0x01]
    if ((c.ecx & 0xFF) == 0) {  // 002B34A7 jnz 0x002B34AD
        c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002B34A9 movsx eax, al
        return Ret(c);  // 002B34AC ret
    }
    if ((c.eax & 0xFF) != 0x30u) goto loc_002B352C;  // 002B34AF jnz 0x002B352C
    if ((c.ecx & 0xFF) != 0x78u) goto loc_002B352C;  // 002B34B4 jnz 0x002B352C
    c.eax = c.edi;  // 002B34B6 mov eax, edi
    c.edx = c.eax + 0x1u;  // 002B34B8 lea edx, [eax+0x01]
    goto loc_002B34C0;  // 002B34BB jmp 0x002B34C0
loc_002B34C0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B34C0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B34C2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B34C0;  // 002B34C5 jnz 0x002B34C0
    c.eax = c.eax - c.edx;  // 002B34C7 sub eax, edx
    if (c.eax != 0x4u) goto loc_002B352C;  // 002B34CC jnz 0x002B352C
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x2u)))));  // 002B34CE movsx edx, byte ptr [edi+0x02]
    c.eax = c.edx;  // 002B34D2 mov eax, edx
    CallAt(c, 0x002A9610, 0x002B34D9);  // 002B34D4 call 0x002A9610
    if (c.eax != 0) {  // 002B34DB jz 0x002B34E2
        c.edx = c.edx - 0x30u;  // 002B34DD sub edx, 0x30
        goto loc_002B34F3;  // 002B34E0 jmp 0x002B34F3
    }
    if (int32_t(c.edx) < int32_t(0x61u)) goto loc_002B34F1;  // 002B34E5 jl 0x002B34F1
    if (int32_t(c.edx) > int32_t(0x66u)) goto loc_002B34F1;  // 002B34EA jnle 0x002B34F1
    c.edx = c.edx - 0x57u;  // 002B34EC sub edx, 0x57
    goto loc_002B34F3;  // 002B34EF jmp 0x002B34F3
loc_002B34F1:
    c.edx = 0u;  // 002B34F1 xor edx, edx
loc_002B34F3:
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3u)))));  // 002B34F3 movsx ecx, byte ptr [edi+0x03]
    c.eax = c.ecx;  // 002B34F7 mov eax, ecx
    CallAt(c, 0x002A9610, 0x002B34FE);  // 002B34F9 call 0x002A9610
    if (c.eax != 0) {  // 002B3500 jz 0x002B350D
        c.eax = c.edx;  // 002B3502 mov eax, edx
        c.ecx = c.ecx - 0x30u;  // 002B3504 sub ecx, 0x30
        c.eax = c.eax << 4u;  // 002B3507 shl eax, 0x04
        c.eax = c.eax + c.ecx;  // 002B350A add eax, ecx
        return Ret(c);  // 002B350C ret
    }
    if (int32_t(c.ecx) < int32_t(0x61u)) goto loc_002B3522;  // 002B3510 jl 0x002B3522
    if (int32_t(c.ecx) > int32_t(0x66u)) goto loc_002B3522;  // 002B3515 jnle 0x002B3522
    c.eax = c.edx;  // 002B3517 mov eax, edx
    c.ecx = c.ecx - 0x57u;  // 002B3519 sub ecx, 0x57
    c.eax = c.eax << 4u;  // 002B351C shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002B351F add eax, ecx
    return Ret(c);  // 002B3521 ret
loc_002B3522:
    c.eax = c.edx;  // 002B3522 mov eax, edx
    c.ecx = 0u;  // 002B3524 xor ecx, ecx
    c.eax = c.eax << 4u;  // 002B3526 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002B3529 add eax, ecx
    return Ret(c);  // 002B352B ret
loc_002B352C:
    c.eax = R32(0x8D30B8u);  // 002B352C mov eax, [0x008D30B8]
    ua = c.eax;
    Push(c, c.esi);  // 002B3533 push esi
    c.esi = 0x8D30B8u;  // 002B3534 mov esi, 0x8D30B8
    if (ua == 0) goto loc_002B3563;  // 002B3539 jz 0x002B3563
    goto loc_002B3540;  // 002B353B jmp 0x002B3540
loc_002B3540:
    c.eax = R32(c.esi);  // 002B3540 mov eax, [esi]
    if (c.eax != 0) {  // 002B3544 jz 0x002B3559
        Push(c, 0x1869Fu);  // 002B3546 push 0x1869F
        Push(c, c.eax);  // 002B354B push eax
        Push(c, c.edi);  // 002B354C push edi
        CallAt(c, 0x000441C0, 0x002B3552);  // 002B354D call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002B3552 add esp, 0x0C
        if (c.eax == 0) goto loc_002B3568;  // 002B3557 jz 0x002B3568
    }
    c.eax = R32(c.esi + 0x8u);  // 002B3559 mov eax, [esi+0x08]
    c.esi = c.esi + 0x8u;  // 002B355C add esi, 0x08
    if (c.eax != 0) goto loc_002B3540;  // 002B3561 jnz 0x002B3540
loc_002B3563:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002B3563 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 002B3566 pop esi
    return Ret(c);  // 002B3567 ret
loc_002B3568:
    c.eax = R32(c.esi + 0x4u);  // 002B3568 mov eax, [esi+0x04]
    c.esi = Pop(c);  // 002B356B pop esi
    return Ret(c);  // 002B356C ret
loc_002B356D:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002B356D or eax, 0xFFFFFFFF
    return Ret(c);  // 002B3570 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B3490) { decomp::exact::Key_StringToKeynum(ctx); }

// the key in eax, translate in edi
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a key's name (eax) for display: "<KEY NOT FOUND>" for -1, "<OUT OF RANGE>" outside 0-255; with `translate` (edi)
// and the pad's digit names on (cvar 0x93f7fc = 1) a digit's name (0x8d3858); a printable character upper-cased
// (toupper) into the name buffer (0x98b5c8), except " and, untranslated, ";"; else its name from the translated or
// plain table, or its hex name
static void Key_KeynumToString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002AB980 push esi
    c.esi = c.eax;  // 002AB981 mov esi, eax
    if (c.esi == 0xFFFFFFFFu) {  // 002AB986 jnz 0x002AB98F
        c.eax = 0x834560u;  // 002AB988 mov eax, 0x834560
        c.esi = Pop(c);  // 002AB98D pop esi
        return Ret(c);  // 002AB98E ret
    }
    if (int32_t(c.esi) < 0) goto loc_002ABA6C;  // 002AB991 jl 0x002ABA6C
    if (int32_t(c.esi) > int32_t(0xFFu)) goto loc_002ABA6C;  // 002AB99D jnle 0x002ABA6C
    if (c.edi == 0) goto loc_002AB9C5;  // 002AB9A5 jz 0x002AB9C5
    c.eax = R32(0x93F7FCu);  // 002AB9A7 mov eax, [0x0093F7FC]
    if (R32(c.eax + 0x20u) != 0x1u) goto loc_002AB9C5;  // 002AB9B0 jnz 0x002AB9C5
    if (int32_t(c.esi) < int32_t(0x30u)) goto loc_002AB9C5;  // 002AB9B5 jl 0x002AB9C5
    if (int32_t(c.esi) > int32_t(0x39u)) goto loc_002AB9C5;  // 002AB9BA jnle 0x002AB9C5
    c.eax = R32(c.esi * 4 + 0x8D3858u);  // 002AB9BC mov eax, [esi*4+0x8D3858]
    c.esi = Pop(c);  // 002AB9C3 pop esi
    return Ret(c);  // 002AB9C4 ret
loc_002AB9C5:
    if (int32_t(c.esi) <= int32_t(0x20u)) goto loc_002AB9F9;  // 002AB9C8 jle 0x002AB9F9
    if (int32_t(c.esi) >= int32_t(0x7Fu)) goto loc_002AB9F9;  // 002AB9CD jnl 0x002AB9F9
    if (c.esi == 0x22u) goto loc_002AB9F9;  // 002AB9D2 jz 0x002AB9F9
    Push(c, c.esi);  // 002AB9D4 push esi
    CallAt(c, 0x001EFD6D, 0x002AB9DA);  // 002AB9D5 call 0x001EFD6D
    c.esp = c.esp + 0x4u;  // 002AB9DA add esp, 0x04
    ua = c.esi; ub = 0x3Bu;
    W8(0x98B5C8u, uint8_t((c.eax & 0xFF)));  // 002AB9E0 mov byte ptr [0x0098B5C8], al
    W8(0x98B5C9u, uint8_t(0x0u));  // 002AB9E5 mov byte ptr [0x0098B5C9], 0x00
    if (ua == ub) {  // 002AB9EC jnz 0x002AB9F2
        if (c.edi == 0) goto loc_002ABA02;  // 002AB9F0 jz 0x002ABA02
    }
    c.eax = 0x98B5C8u;  // 002AB9F2 mov eax, 0x98B5C8
    c.esi = Pop(c);  // 002AB9F7 pop esi
    return Ret(c);  // 002AB9F8 ret
loc_002AB9F9:
    ua = c.edi;
    c.eax = 0x8D3518u;  // 002AB9FB mov eax, 0x8D3518
    if (ua != 0) goto loc_002ABA07;  // 002ABA00 jnz 0x002ABA07
loc_002ABA02:
    c.eax = 0x8D30B8u;  // 002ABA02 mov eax, 0x8D30B8
loc_002ABA07:
    if (R32(c.eax) == 0x0u) goto loc_002ABA1F;  // 002ABA0A jz 0x002ABA1F
    c.esp = c.esp;  // 002ABA0C lea esp, [esp]
loc_002ABA10:
    if (c.esi == R32(c.eax + 0x4u)) goto loc_002ABA40;  // 002ABA13 jz 0x002ABA40
    c.ecx = R32(c.eax + 0x8u);  // 002ABA15 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 002ABA18 add eax, 0x08
    if (c.ecx != 0) goto loc_002ABA10;  // 002ABA1D jnz 0x002ABA10
loc_002ABA1F:
    c.eax = c.esi;  // 002ABA1F mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 002ABA21 sar eax, 0x04
    c.esi = c.esi & 0xFu;  // 002ABA24 and esi, 0x0F
    ua = c.eax; ub = 0x9u;
    c.ecx = c.esi;  // 002ABA2A mov ecx, esi
    W8(0x98B5C8u, uint8_t(0x30u));  // 002ABA2C mov byte ptr [0x0098B5C8], 0x30
    W8(0x98B5C9u, uint8_t(0x78u));  // 002ABA33 mov byte ptr [0x0098B5C9], 0x78
    if (int32_t(ua) <= int32_t(ub)) goto loc_002ABA44;  // 002ABA3A jle 0x002ABA44
    SetLow8(c.eax, (c.eax & 0xFF) + 0x57u);  // 002ABA3C add al, 0x57
    goto loc_002ABA46;  // 002ABA3E jmp 0x002ABA46
loc_002ABA40:
    c.eax = R32(c.eax);  // 002ABA40 mov eax, [eax]
    c.esi = Pop(c);  // 002ABA42 pop esi
    return Ret(c);  // 002ABA43 ret
loc_002ABA44:
    SetLow8(c.eax, (c.eax & 0xFF) + 0x30u);  // 002ABA44 add al, 0x30
loc_002ABA46:
    ua = c.ecx; ub = 0x9u;
    W8(0x98B5CAu, uint8_t((c.eax & 0xFF)));  // 002ABA49 mov byte ptr [0x0098B5CA], al
    if (int32_t(ua) > int32_t(ub)) {  // 002ABA4E jle 0x002ABA55
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x57u);  // 002ABA50 add cl, 0x57
        goto loc_002ABA58;  // 002ABA53 jmp 0x002ABA58
    }
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x30u);  // 002ABA55 add cl, 0x30
loc_002ABA58:
    W8(0x98B5CBu, uint8_t((c.ecx & 0xFF)));  // 002ABA58 mov byte ptr [0x0098B5CB], cl
    W8(0x98B5CCu, uint8_t(0x0u));  // 002ABA5E mov byte ptr [0x0098B5CC], 0x00
    c.eax = 0x98B5C8u;  // 002ABA65 mov eax, 0x98B5C8
    c.esi = Pop(c);  // 002ABA6A pop esi
    return Ret(c);  // 002ABA6B ret
loc_002ABA6C:
    c.eax = 0x834550u;  // 002ABA6C mov eax, 0x834550
    c.esi = Pop(c);  // 002ABA71 pop esi
    return Ret(c);  // 002ABA72 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB980) { decomp::exact::Key_KeynumToString(ctx); }

DECOMP_FUNC(002B3370) {
    ctx.eax = decomp::Key_Bindlist_f();
    decomp::ReturnCdecl(ctx);
}

// the menu in ebx
DECOMP_FUNC(00319B40) {
    decomp::Key_GetKeyNameForCommand(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the command in ecx
DECOMP_FUNC(002B3E60) {
    decomp::CL_JoystickMove(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ---- from cl_draw.cpp ----
// The client's small screen draws, decompiled: a console character, the loading icon, the front end's pillarbox
// bars, and the console's typed characters filtered.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A front-end quad is a 0x64-byte record on the stack: set up (0x5ddb0), placed (0x5ded0: x0, y0, x1, y1), given a
// texture (0x5de20), colour (0x5deb0), alpha (0x5df20) or blend mode (0x5de40), then drawn (0x5e270).
namespace decomp {
namespace {

constexpr uint32_t kQuadInit = 0x0005DDB0;
constexpr uint32_t kQuadRect = 0x0005DED0;
constexpr uint32_t kQuadTexture = 0x0005DE20;
constexpr uint32_t kQuadBlend = 0x0005DE40;
constexpr uint32_t kQuadDraw = 0x0005E270;

// SCR_DrawSmallChar (the character in ecx; x and y in the 640x480 console grid on the stack): white, 8 wide and a
// third of the scale high, the virtual screen (0x92bf3c by 0x92bf40) scaled to 640x480, y moved down 16; the
// character's text made with va("%c") and drawn by the renderer's stretched text (0x928578). The width and height
// are stored over the two argument slots, as the game's code does
uint32_t SCR_DrawSmallChar(uint32_t ch) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t x_slot = entry - 0x14, y_slot = entry - 0x18, color = entry - 0x10;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(color + i * 4, title_global<uint32_t>(0x0083EB20));
    const float width = float(title_global<int32_t>(0x0092BF3C));
    const float height = float(title_global<int32_t>(0x0092BF40));
    const float sx = g(0x0083EC0C) / width;
    const float x = float(int32_t(kernel::R32(entry + 4))) * sx;
    const float w = sx * g(0x0083ED78);
    kernel::G<float>(x_slot) = x;
    kernel::G<float>(entry + 4) = w;
    const float sy = g(0x0083EC08) / height;
    float y = float(int32_t(kernel::R32(entry + 8))) + g(0x0083EBB8);
    y = y * sy;
    const float h = sy * g(0x0083ED74);
    kernel::G<float>(y_slot) = y;
    kernel::G<float>(entry + 8) = h;
    c.xmm[0].u[0] = Bits(w), c.xmm[1].u[0] = Bits(h), c.xmm[2].u[0] = Bits(y);  // as the game's code leaves them
    c.esp = entry - 0x18;
    const uint32_t text = Call(0x002A93D0, {0x0083401C, ch});  // va("%c", ch)
    const uint32_t r = CallRegs(title_global<uint32_t>(0x00928578),
                                {{&X86Context::eax, Bits(h)}, {&X86Context::ecx, Bits(y)}, {&X86Context::edx, Bits(x)}},
                                {Bits(x), Bits(y), 5, Bits(h), color, text, Bits(w), 0, 0});
    c.esp = entry;
    return r;
}

// SCR_DrawLoadingIcon: the loading icon's quad at its rectangle (0x8fef54..60: x0, y0, x1, y1 stored as x1 first),
// the current frame's texture (0x95f5e4 by the frame 0x95f604), blend mode 2, drawn
uint32_t SCR_DrawLoadingIcon() {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t quad = entry - 0x64;
    c.esp = quad;
    Call(kQuadInit, {quad});
    Call(kQuadRect, {quad, title_global<uint32_t>(0x008FEF60), title_global<uint32_t>(0x008FEF58), title_global<uint32_t>(0x008FEF5C),
                     title_global<uint32_t>(0x008FEF54)});
    Call(kQuadTexture, {quad, title_global<uint32_t>(0x0095F5E4 + title_global<uint32_t>(0x0095F604) * 4)});
    Call(kQuadBlend, {quad, 2, 0});
    const uint32_t r = Call(kQuadDraw, {quad});
    c.esp = entry;
    return r;
}

// CL_CharEventFiltered (the character in eax): the console key's characters (` and ~) dropped; others go to the
// console field (0x92e830, CL_CharEvent with the character in ebx) while the console is open (0x92bdf4 bit 0) or
// no front end is up (0x92bdf0); eax the call's, else as the tests leave it
uint32_t CL_CharEventFiltered(uint32_t ch) {
    if (ch == 0x60 || ch == 0x7E) return ch;
    if ((title_global<uint8_t>(0x0092BDF4) & 1) == 0) {
        const uint32_t fe = title_global<uint32_t>(0x0092BDF0);
        if (fe != 0) return fe;
    }
    return CallRegs(0x002C77D0, {{&X86Context::eax, 0x0092E830}, {&X86Context::ebx, ch}}, {});
}

// an unsigned screen coordinate as the game's code converts it: fild, plus 2^32 when the sign bit is set
float UnsignedToFloat(uint32_t addr) {
    const int32_t v = title_global<int32_t>(addr);
    double f = double(v);
    if (v < 0) f = X87(f + double(g(0x0083EB2C)));
    return float(f);
}

// one subtitle line drawn by the renderer's text draw (0x66490: font, x, y, 0, colour, 1, 1, text): yellow
// (0xe0ffff00) unless its flag word is set, then 0
void DrawSubtitleLine(uint32_t text, uint32_t x, uint32_t y, uint32_t flag) {
    const uint32_t font = title_global<uint32_t>(0x0095F8E0);
    const uint32_t color = title_global<uint16_t>(flag) != 0 ? 0u : 0xE0FFFF00u;
    const float fy = UnsignedToFloat(y);
    const float fx = UnsignedToFloat(x);
    Call(0x00066490, {font, Bits(fx), Bits(fy), 0, color, 0x3F800000, 0x3F800000, text});
}

// Subtitle_Draw: with subtitles on (0x8dce68) and a first line (0x95f474) shown while the time (0x92708c) has
// reached its start (0x926e74), that line and then the second (0x95f470), if any
void Subtitle_Draw() {
    if (title_global<uint8_t>(0x008DCE68) == 0) return;
    const uint32_t first = title_global<uint32_t>(0x0095F474);
    if (first == 0) return;
    if (!(g(0x0092708C) >= g(0x00926E74))) return;  // comiss; jb: NaN returns too
    DrawSubtitleLine(first, 0x00926E80, 0x00926E2C, 0x00926E78);
    const uint32_t second = title_global<uint32_t>(0x0095F470);
    if (second != 0) DrawSubtitleLine(second, 0x00926E28, 0x00927088, 0x00926E40);
}
}  // namespace
}  // namespace

// the character in ecx; x and y on the stack
DECOMP_FUNC(002B2C60) {
    ctx.eax = decomp::SCR_DrawSmallChar(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00292E60) {
    ctx.eax = decomp::SCR_DrawLoadingIcon();
    decomp::ReturnCdecl(ctx);
}

// the character in eax
DECOMP_FUNC(002CD090) {
    ctx.eax = decomp::CL_CharEventFiltered(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ecx kept (pushed and popped as the frame)
DECOMP_FUNC(0030FCA0) {
    const uint32_t ecx = ctx.ecx;
    decomp::Subtitle_Draw();
    ctx.ecx = ecx;
    decomp::ReturnCdecl(ctx);
}

// ---- from cl_keys.cpp ----
// The client's keys, decompiled: the "bind" command sets a key's binding, and the movement keys' states become a user
// command's moves.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kSpace = 0x0082D6E4;     // " "
constexpr uint32_t kArgc = 0x00934248;      // the command's argument count
constexpr uint32_t kArgv = 0x0092DF90;      // its arguments

// CL_KeyState (0x2ABED0, the button in eax): the fraction of the frame a button was held, in xmm0
float KeyState_cl_keys(uint32_t button) {
    CallEax(0x002ABED0, button, {});
    return std::bit_cast<float>(t_ctx->xmm[0].u[0]);
}

int32_t KeyMove(uint32_t button, float scale) { return sse_cvtt(KeyState_cl_keys(button) * scale); }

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

}  // namespace

// the command in esi
DECOMP_FUNC(002B3F40) {
    decomp::CL_KeyMove(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// Key_Bind_f: "bind key command...": nothing with fewer than two arguments, nor for an unknown key
// (Key_StringToKeynum 0x2B3490), nor with no command; else the rest of the arguments joined with spaces (the
// command's own buffer) become the key's binding (its number lower-cased first; the old one freed, the bindings
// marked changed). With 0x8DCE70 set, a command holding 0x82DFA8 is replaced by 0x82DFB0 (via "%s" 0x82DDD4)
static void Key_Bind_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x408u;  // 002C1C20 sub esp, 0x408
    c.eax = R32(0x934248u);  // 002C1C26 mov eax, [0x00934248]
    ua = c.eax; ub = 0x2u;
    Push(c, c.ebp);  // 002C1C2E push ebp
    c.ebp = c.eax;  // 002C1C2F mov ebp, eax
    W32(c.esp + 0x8u, c.ebp);  // 002C1C31 mov [esp+0x08], ebp
    if (int32_t(ua) < int32_t(ub)) goto loc_002C1D4D;  // 002C1C35 jl 0x002C1D4D
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 002C1C3E push edi
    c.edi = 0x82DFEBu;  // 002C1C3F mov edi, 0x82DFEB
    if (ua > ub) {  // 002C1C44 jbe 0x002C1C4C
        c.edi = R32(0x92DF94u);  // 002C1C46 mov edi, [0x0092DF94]
    }
    CallAt(c, 0x002B3490, 0x002C1C51);  // 002C1C4C call 0x002B3490
    if (c.eax == 0xFFFFFFFFu) goto loc_002C1D4C;  // 002C1C54 jz 0x002C1D4C
    Push(c, c.esi);  // 002C1C5A push esi
    Push(c, c.eax);  // 002C1C5B push eax
    CallAt(c, 0x001EED48, 0x002C1C61);  // 002C1C5C call 0x001EED48
    c.esp = c.esp + 0x4u;  // 002C1C61 add esp, 0x04
    ua = c.ebp; ub = 0x2u;
    c.esi = c.eax;  // 002C1C67 mov esi, eax
    W32(c.esp + 0xCu, c.esi);  // 002C1C69 mov [esp+0x0C], esi
    if (ua == ub) goto loc_002C1D4B;  // 002C1C6D jz 0x002C1D4B
    Push(c, c.ebx);  // 002C1C73 push ebx
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 002C1C74 mov byte ptr [esp+0x18], 0x00
    c.ebx = 0x2u;  // 002C1C79 mov ebx, 0x02
    if (int32_t(ua) <= int32_t(ub)) goto loc_002C1CE4;  // 002C1C7E jle 0x002C1CE4
    c.ebp = c.ebp - 1u;  // 002C1C80 dec ebp
loc_002C1C81:
    ua = c.ebx; ub = R32(0x934248u);
    c.eax = 0x82DFEBu;  // 002C1C87 mov eax, 0x82DFEB
    if (ua < ub) {  // 002C1C8C jnb 0x002C1C95
        c.eax = R32(c.ebx * 4 + 0x92DF90u);  // 002C1C8E mov eax, [ebx*4+0x92DF90]
    }
    c.edx = c.eax;  // 002C1C95 mov edx, eax
loc_002C1C97:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C1C97 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C1C99 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C1C97;  // 002C1C9C jnz 0x002C1C97
    c.edi = c.esp + 0x18u;  // 002C1C9E lea edi, [esp+0x18]
    c.eax = c.eax - c.edx;  // 002C1CA2 sub eax, edx
    c.edi = c.edi - 1u;  // 002C1CA4 dec edi
loc_002C1CA5:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 002C1CA5 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002C1CA8 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_002C1CA5;  // 002C1CAB jnz 0x002C1CA5
    c.ecx = c.eax;  // 002C1CAD mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 002C1CAF shr ecx, 0x02
    c.esi = c.edx;  // 002C1CB2 mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002C1CB4 rep movsd
    c.ecx = c.eax;  // 002C1CB6 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002C1CB8 and ecx, 0x03
    ua = c.ebx; ub = c.ebp;
    x86_rep_movs(c, kernel::g_base, 1);  // 002C1CBD rep movsb
    if (ua == ub) goto loc_002C1CD7;  // 002C1CBF jz 0x002C1CD7
    c.edi = c.esp + 0x18u;  // 002C1CC1 lea edi, [esp+0x18]
    c.edi = c.edi - 1u;  // 002C1CC5 dec edi
loc_002C1CC6:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 002C1CC6 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002C1CC9 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_002C1CC6;  // 002C1CCC jnz 0x002C1CC6
    SetLow16(c.eax, uint32_t(R16(0x82D6E4u)));  // 002C1CCE mov ax, word ptr [0x0082D6E4]
    W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 002C1CD4 mov word ptr [edi], ax
loc_002C1CD7:
    c.eax = R32(c.esp + 0x14u);  // 002C1CD7 mov eax, [esp+0x14]
    c.ebx = c.ebx + 1u;  // 002C1CDB inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002C1C81;  // 002C1CDE jl 0x002C1C81
    c.esi = R32(c.esp + 0x10u);  // 002C1CE0 mov esi, [esp+0x10]
loc_002C1CE4:
    SetLow8(c.eax, uint32_t(R8(0x8DCE70u)));  // 002C1CE4 mov al, byte ptr [0x008DCE70]
    if ((c.eax & 0xFF) == 0) goto loc_002C1D1A;  // 002C1CEB jz 0x002C1D1A
    c.ecx = c.esp + 0x18u;  // 002C1CED lea ecx, [esp+0x18]
    Push(c, 0x82DFA8u);  // 002C1CF1 push 0x82DFA8
    Push(c, c.ecx);  // 002C1CF6 push ecx
    CallAt(c, 0x001EFB10, 0x002C1CFC);  // 002C1CF7 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002C1CFC add esp, 0x08
    if (c.eax == 0) goto loc_002C1D1A;  // 002C1D01 jz 0x002C1D1A
    Push(c, 0x82DFB0u);  // 002C1D03 push 0x82DFB0
    c.edx = c.esp + 0x1Cu;  // 002C1D08 lea edx, [esp+0x1C]
    Push(c, 0x82DDD4u);  // 002C1D0C push 0x82DDD4
    Push(c, c.edx);  // 002C1D11 push edx
    CallAt(c, 0x001EE901, 0x002C1D17);  // 002C1D12 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 002C1D17 add esp, 0x0C
loc_002C1D1A:
    if (c.esi != 0xFFFFFFFFu) {  // 002C1D1D jz 0x002C1D4A
        c.eax = R32(c.esi * 8 + 0x93425Cu);  // 002C1D1F mov eax, [esi*8+0x93425C]
        if (c.eax != 0) {  // 002C1D28 jz 0x002C1D33
            Push(c, c.eax);  // 002C1D2A push eax
            CallAt(c, 0x000428D0, 0x002C1D30);  // 002C1D2B call 0x000428D0
            c.esp = c.esp + 0x4u;  // 002C1D30 add esp, 0x04
        }
        c.ebx = c.esp + 0x18u;  // 002C1D33 lea ebx, [esp+0x18]
        CallAt(c, 0x00299C80, 0x002C1D3C);  // 002C1D37 call 0x00299C80
        W32(c.esi * 8 + 0x93425Cu, c.eax);  // 002C1D3C mov [esi*8+0x93425C], eax
        W32(0x9403ECu, R32(0x9403ECu) | 0x1u);  // 002C1D43 or dword ptr [0x009403EC], 0x01
    }
    c.ebx = Pop(c);  // 002C1D4A pop ebx
loc_002C1D4B:
    c.esi = Pop(c);  // 002C1D4B pop esi
loc_002C1D4C:
    c.edi = Pop(c);  // 002C1D4C pop edi
loc_002C1D4D:
    c.ebp = Pop(c);  // 002C1D4D pop ebp
    c.esp = c.esp + 0x408u;  // 002C1D4E add esp, 0x408
    return Ret(c);  // 002C1D54 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C1C20) { decomp::exact::Key_Bind_f(ctx); }

// ---- from cl_main.cpp ----
// The client's small pieces: its snapshot and user command queries for the cgame, the reliable commands, the
// configstrings cleared, the key states, screen coordinates from 640x480, the cgame's VM shut down, the input cvars,
// the anim weight commands and the rumble stopped.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kVmCall = 0x002A84E0;       // VM_Call(edx vm; command, arguments...)
constexpr uint32_t kCgvm = 0x0093F7F8;         // the cgame's VM
constexpr uint32_t kComError = 0x002938F0;     // Com_Error(level, format, ...)
constexpr uint32_t kCvarGet = 0x0029C2D0;      // Cvar_Get(name, value, flags)
constexpr uint32_t kCvarSetValue = 0x0029FDD0; // Cvar_SetValue(name, value)
constexpr uint32_t kConfigStrings = 0x009606B8;  // the 0x400 configstrings, script strings (4 bytes each)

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

}  // namespace

// Char_IsDigit: '0'..'9'
uint32_t Char_IsDigit(int32_t c) { return c >= 0x30 && c <= 0x39 ? 1 : 0; }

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
}  // namespace

using decomp::Arg;

// the character in eax
DECOMP_FUNC(002A9610) {
    ctx.eax = decomp::Char_IsDigit(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// CL_RefCM_GetEntry: the 16-byte entry of the map's table (0x0095f6b8: count +0x10, entries +0x14); the first one
// for an index out of range
static void CL_RefCM_GetEntry(X86Context& c) {
    c.ecx = R32(0x95F6B8u);  // 002AAC90 mov ecx, [0x0095F6B8]
    c.eax = R32(c.esp + 0x4u);  // 002AAC96 mov eax, [esp+0x04]
    if (c.eax >= R32(c.ecx + 0x10u)) {  // 002AAC9D jb 0x002AACA1
        c.eax = 0u;  // 002AAC9F xor eax, eax
    }
    c.edx = R32(c.ecx + 0x14u);  // 002AACA1 mov edx, [ecx+0x14]
    c.eax = c.eax << 4u;  // 002AACA4 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 002AACA7 add eax, edx
    return Ret(c);  // 002AACA9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAC90) { decomp::exact::CL_RefCM_GetEntry(ctx); }

namespace decomp::exact {
// SCR_AdjustFrom640: the x and width scaled by the screen width (0x0092bf3c) times [0x0083ec14], the y and height by
// the height (0x0092bf40) times [0x0083ec10]; a null pointer left out. xmm0..2 and eax as the game's code leaves them
static void SCR_AdjustFrom640(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 002AB470 mov eax, [esp+0x04]
    ua = c.eax;
    c.xmm[0].f[0] = float(int32_t(R32(0x92BF3Cu)));  // 002AB476 cvtsi2ss xmm0, [0x0092BF3C]
    c.xmm[1].f[0] = float(int32_t(R32(0x92BF40u)));  // 002AB47E cvtsi2ss xmm1, [0x0092BF40]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC14u);  // 002AB486 mulss xmm0, [0x0083EC14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EC10u);  // 002AB48E mulss xmm1, [0x0083EC10]
    if (ua != 0) {  // 002AB496 jz 0x002AB4A4
        LoadSS(c, 2, R32(c.eax));  // 002AB498 movss xmm2, dword ptr [eax]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002AB49C mulss xmm2, xmm0
        W32(c.eax, c.xmm[2].u[0]);  // 002AB4A0 movss [eax], xmm2
    }
    c.eax = R32(c.esp + 0x8u);  // 002AB4A4 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 002AB4AA jz 0x002AB4B8
        LoadSS(c, 2, R32(c.eax));  // 002AB4AC movss xmm2, dword ptr [eax]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002AB4B0 mulss xmm2, xmm1
        W32(c.eax, c.xmm[2].u[0]);  // 002AB4B4 movss [eax], xmm2
    }
    c.eax = R32(c.esp + 0xCu);  // 002AB4B8 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 002AB4BE jz 0x002AB4CC
        LoadSS(c, 2, R32(c.eax));  // 002AB4C0 movss xmm2, dword ptr [eax]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002AB4C4 mulss xmm2, xmm0
        W32(c.eax, c.xmm[2].u[0]);  // 002AB4C8 movss [eax], xmm2
    }
    c.eax = R32(c.esp + 0x10u);  // 002AB4CC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 002AB4D2 jz 0x002AB4E0
        LoadSS(c, 0, R32(c.eax));  // 002AB4D4 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002AB4D8 mulss xmm0, xmm1
        W32(c.eax, c.xmm[0].u[0]);  // 002AB4DC movss [eax], xmm0
    }
    return Ret(c);  // 002AB4E0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB470) { decomp::exact::SCR_AdjustFrom640(ctx); }

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// CL_CGameCall8: the cgame's VM command 8 with a short argument (sign extended)
static void CL_CGameCall8(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x4u)))));  // 002AB710 movsx eax, word ptr [esp+0x04]
    c.edx = R32(0x93F7F8u);  // 002AB715 mov edx, [0x0093F7F8]
    Push(c, c.eax);  // 002AB71B push eax
    Push(c, 0x8u);  // 002AB71C push 0x08
    CallAt(c, 0x002A84E0, 0x002AB723);  // 002AB71E call 0x002A84E0
    c.esp = c.esp + 0x8u;  // 002AB723 add esp, 0x08
    return Ret(c);  // 002AB726 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB710) { decomp::exact::CL_CGameCall8(ctx); }

DECOMP_FUNC(002AB8D0) {
    ctx.eax = decomp::CL_AddReliableCommand(Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the button in eax (kept there); the result in xmm0
DECOMP_FUNC(002ABED0) {
    decomp::CL_KeyState(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// CL_ClearConfigstrings: every configstring set to "", then the cgame's VM told (command 0x14)
static void CL_ClearConfigstrings(X86Context& c) {
    Push(c, c.esi);  // 002AC450 push esi
    c.esi = 0x9606B8u;  // 002AC451 mov esi, 0x9606B8
    goto loc_002AC460;  // 002AC456 jmp 0x002AC460
loc_002AC460:
    Push(c, 0x82DFEBu);  // 002AC460 push 0x82DFEB
    c.ecx = c.esi;  // 002AC465 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x002AC46C);  // 002AC467 call 0x0011DD20
    c.esi = c.esi + 0x4u;  // 002AC46C add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x9616B8u)) goto loc_002AC460;  // 002AC475 jl 0x002AC460
    c.edx = R32(0x93F7F8u);  // 002AC477 mov edx, [0x0093F7F8]
    Push(c, 0x14u);  // 002AC47D push 0x14
    CallAt(c, 0x002A84E0, 0x002AC484);  // 002AC47F call 0x002A84E0
    c.esp = c.esp + 0x4u;  // 002AC484 add esp, 0x04
    c.esi = Pop(c);  // 002AC487 pop esi
    return Ret(c);  // 002AC488 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AC450) { decomp::exact::CL_ClearConfigstrings(ctx); }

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

// ---- from cl_pad.cpp ----
// The game pads: XInput opened on each of the four ports, polled once a frame into a pad block (0x58 bytes from
// 0x00902400: the buttons word +0x00, the eight analog buttons +0x02, the sticks +0x0a, the previous buttons +0x12,
// the analog buttons held +0x14, the pressed edges +0x1c (word) and +0x1e (bytes), the released edges +0x26 and +0x28,
// the capabilities +0x30, the handle +0x4c, inserted +0x50, removed +0x54), the XInput state (0x16 bytes from
// 0x00902290) and the rumble feedback (0x46 bytes from 0x009022e8), and the button and stick queries the input code
// makes of them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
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
}  // namespace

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

// ---- from cl_parse.cpp ----
// The client's server message parse and its configstrings, decompiled: a server message's commands read in turn,
// the configstrings refreshed after a game state, one configstring changed by a "cs" command, and the system info
// read again after either.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kStrncpy = 0x001EED80;        // strncpy
constexpr uint32_t kInfoValueForKey = 0x002B8F50;  // Info_ValueForKey(ecx info, edi key)
constexpr uint32_t kMsgReadLong = 0x002AA5B0;    // MSG_ReadLong(eax msg)
constexpr uint32_t kMsgReadString = 0x002AA4F0;  // MSG_ReadString(edi msg)
constexpr uint32_t kParseSnapshot = 0x002CCE80;  // CL_ParseSnapshot(eax msg)
constexpr uint32_t kConfigstrings = 0x009606B8;  // the configstrings' script strings (1024, 4 bytes each)
constexpr uint32_t kCgameRunning = 0x0093F7F8;   // the client game is loaded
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
}  // namespace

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

// ---- from cl_rumble.cpp ----
// A pad's rumble state made: its two motors each given a random phase (rand mod 16384, as a float), a kind of 3, a
// scale of 1 and no strength.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and xmm0 as the game leaves them.
namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves it
uint32_t Raw_cl_rumble(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

constexpr uint32_t kRand = 0x001EFCC0;  // the C library's rand
}  // namespace

// PadRumble_Construct (ecx the state): motors at +0xc, 0x10 bytes each. Returns the state
void PadRumble_Construct(X86Context& c) {
    const uint32_t esp0 = c.esp, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.ebp = c.ecx;
    c.esi = c.ebp + 0xC;
    c.esp = esp0 - 0xC;
    for (c.edi = 2; c.edi != 0; c.edi--) {
        Raw_cl_rumble(kRand);
        c.eax &= 0x80003FFFu;
        if (int32_t(c.eax) < 0) {
            c.eax = ((c.eax - 1) | 0xFFFFC000u) + 1;  // the sign kept, as the remainder of a signed division
        }
        c.xmm[0].f[0] = float(int32_t(c.eax));
        kernel::G<float>(c.esi) = c.xmm[0].f[0];
        c.xmm[0].u[0] = Bits(g(0x0083EB20));  // movss from memory: the upper lanes cleared
        c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        kernel::G<float>(c.esi + 8) = c.xmm[0].f[0];
        c.xmm[0].u[0] = c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        kernel::W32(c.esi + 4, 3);
        kernel::G<float>(c.esi + 0xC) = c.xmm[0].f[0];
        c.esi += 0x10;
    }
    c.eax = c.ebp;
    c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}
}  // namespace

// ecx the state
DECOMP_FUNC(0001ECC0) { decomp::PadRumble_Construct(ctx); }

// ---- from cl_scr.cpp ----
// The client's pause, loading screen and server command helpers, decompiled: pausing for the pause menu and dialogs,
// the loading screen's dots, a server command run.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kCvarSet2 = 0x0029C030;  // Cvar_Set2(name, value, force)
constexpr uint32_t kClPaused = 0x0082CA00;  // "cl_paused"
constexpr uint32_t kOne_cl_scr = 0x0082E058;       // "1"
constexpr uint32_t kFrontEnd = 0x0095F8FC;  // the front end's manager
constexpr uint32_t kDeveloper = 0x0093FCD8;  // the developer cvar

uint32_t Vtable(uint32_t object) { return at<uint32_t>(object, 0); }

void SetPaused() { Call(kCvarSet2, {kClPaused, kOne_cl_scr, 1}); }

// a call that leaves eax, ecx and edx as the callee leaves them (the caller reads them on); the regs set first
uint32_t CallLeave(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the game's jmp to another function at the caller's own depth: the call puts its return address in the dead return
// slot, which is put back after; the registers as the callee leaves them
void TailJump(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t return_slot = kernel::R32(c.esp);
    c.esp += 4;
    CallLeave(fn, {}, {});
    c.esp -= 4;
    kernel::W32(c.esp, return_slot);
}
}  // namespace

// CL_PauseForDialog: a dialog (ecx) opened, the game kept running or not (dl). A dialog of mode (+0xc) below 0 takes
// the developer setting in bit 0 of its flags (+0x20); a paused dialog that is not of mode 1 sets bit 1 for mode 0 and
// clears it otherwise. Its +0xc is called with "paused"; then, unless developer is set or a level runs (0x95f8f8) with
// the flag 0x95f918, cl_paused is set
void CL_PauseForDialog(uint32_t dialog, uint8_t keep_running) {
    const int32_t mode = at<int32_t>(dialog, 0x0C);
    if (mode < 0) {
        uint8_t f = at<uint8_t>(dialog, 0x20);
        f = at<uint32_t>(title_global<uint32_t>(kDeveloper), 0x20) != 0 ? uint8_t(f | 1) : uint8_t(f & 0xFE);
        at<uint8_t>(dialog, 0x20) = f;
    }
    if (keep_running == 0 && mode != 1) {
        uint8_t f = at<uint8_t>(dialog, 0x20);
        f = mode == 0 ? uint8_t(f | 2) : uint8_t(f & 0xFD);
        at<uint8_t>(dialog, 0x20) = f;
    }
    const uint32_t vt = Vtable(dialog);
    CallRegs(at<uint32_t>(vt, 0x0C), {{&X86Context::ecx, dialog}, {&X86Context::eax, vt}}, {keep_running == 0 ? 1u : 0u});
    if (at<uint32_t>(title_global<uint32_t>(kDeveloper), 0x20) != 0) return;
    if (title_global<uint32_t>(0x0095F8F8) != 0 && title_global<uint8_t>(0x0095F918) != 0) return;
    SetPaused();
}

// SCR_UpdateLoadingDots: the loading screen (esi): every 11th call (+0x40 counts) the next of its three dots (+0x3c,
// pictures +0x44..+0x4c) is shown (+0x7c with 1.0) and the others hidden (+0x7c with 0); then, in front end state 5
// (+0xc), the screen is redrawn (the game's jmp to SCR_UpdateScreen). eax, ecx and edx as the game leaves them
void SCR_UpdateLoadingDots(uint32_t screen) {
    X86Context& c = *t_ctx;
    const int32_t ticks = at<int32_t>(screen, 0x40) + 1;
    at<int32_t>(screen, 0x40) = ticks;
    c.ecx = uint32_t(ticks);
    if (ticks > 10) {
        const int32_t dot = at<int32_t>(screen, 0x3C) + 1;
        at<int32_t>(screen, 0x40) = 0;
        at<int32_t>(screen, 0x3C) = dot;
        if (dot > 2) at<int32_t>(screen, 0x3C) = 0;
        for (uint32_t i = 0; i < 3; i++) {
            const uint32_t pic = at<uint32_t>(screen, 0x44 + i * 4);
            const uint32_t vt = Vtable(pic);
            CallLeave(at<uint32_t>(vt, 0x7C), {{&X86Context::ecx, pic}, {i == 1 ? &X86Context::edx : &X86Context::eax, vt}},
                      {0});
        }
        const uint32_t pic = at<uint32_t>(screen, 0x44 + at<uint32_t>(screen, 0x3C) * 4);
        const uint32_t vt = Vtable(pic);
        CallLeave(at<uint32_t>(vt, 0x7C), {{&X86Context::ecx, pic}, {&X86Context::edx, vt}}, {0x3F800000});
    }
    c.eax = title_global<uint32_t>(kFrontEnd);
    if (at<int32_t>(c.eax, 0x0C) == 5) TailJump(0x002F1E60);
}


// CL_GetServerCommand: server command n (its text 0x931608 + (n & 63) * 0x80, the last run 0x931604) tokenized
// (Cmd_TokenizeString, eax the text, 0); "cs" changes a configstring (tokenized again with 3 around
// CL_ConfigstringModified); "clientLevelShot" queues the level shot's commands (Cbuf_AddText, eax) unless the cvar
// 0x93fcf0 is 0, which returns 0. 1 otherwise
uint32_t CL_GetServerCommand(uint32_t n) {
    const uint32_t text = 0x00931608 + (n & 0x3F) * 0x80;
    title_global<uint32_t>(0x00931604) = n;
    CallEax(0x002AA8B0, text, {0});
    const uint32_t cmd = title_global<uint32_t>(0x00934248) > 0 ? title_global<uint32_t>(0x0092DF90) : 0x0082DFEB;
    const void* c = kernel::HostPtr(cmd);
    if (std::memcmp(c, kernel::HostPtr(0x008352E8), 3) == 0) {
        CallEax(0x002AA8B0, text, {3});
        Call(0x002CD690, {});
        CallEax(0x002AA8B0, text, {3});
        return 1;
    }
    if (std::memcmp(c, kernel::HostPtr(0x008352D8), 16) == 0) {
        if (at<uint32_t>(title_global<uint32_t>(0x0093FCF0), 0x20) == 0) return 0;
        CallEax(0x002AABB0, 0x008352A4, {});
    }
    return 1;
}

// CL_ParseSnapshot: a snapshot read from the message (eax) into a zeroed 0x550-byte frame: valid (+0) 1, the delta
// byte (+4, 0xff past the end), the message's long (+8, MSG_ReadLong), the command number 0x9315fc (+0xc), the player
// state copied from the client's (0x95f534 +4, its +0x23c; 0x520 bytes at +0x20) and the server time 0x931600
// (+0x548); it becomes the current snapshot (0x960160) and its copy (0x9622d0). eax the command number less the
// previous snapshot's plus one
uint32_t CL_ParseSnapshot(uint32_t msg) {
    uint32_t frame[0x154] = {};
    frame[0x548 / 4] = title_global<uint32_t>(0x00931600);
    frame[2] = CallEax(0x002AA5B0, msg, {});
    frame[3] = title_global<uint32_t>(0x009315FC);
    const uint32_t read = at<uint32_t>(msg, 0x10);
    uint8_t delta = at<uint8_t>(at<uint32_t>(msg, 4), read);
    at<uint32_t>(msg, 0x10) = read + 1;
    if (int32_t(read + 1) > at<int32_t>(msg, 0x0C)) delta = 0xFF;
    frame[1] = delta;
    frame[0] = 1;
    const uint32_t ps = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F534), 4), 0x23C);
    for (uint32_t i = 0; i < 0x148; i++) frame[8 + i] = at<uint32_t>(ps, i * 4);
    const uint32_t result = frame[3] - (title_global<uint32_t>(0x0096016C) + 1);
    for (uint32_t i = 0; i < 0x154; i++) title_global<uint32_t>(0x00960160 + i * 4) = frame[i];
    for (uint32_t i = 0; i < 0x154; i++) title_global<uint32_t>(0x009622D0 + i * 4) = frame[i];
    return result;
}

// CL_PacketEvent: a packet from an address (five words by value) with its message: the last packet time
// (0x92f5f0) set from the real time (0x92be98); not connected (0x92bdf0) it is dropped. From another address than
// the server's (the netchan's remote address 0x933610; NET_CompareAdr 0x2aa260, eax and edx the two) it is named
// (NET_AdrToString 0x2aa2f0, the address by value) and dropped; one the netchan (0x933608, Netchan_Process with the
// message in ebx) accepts gives the server message sequence (0x9315fc, the message data's first word), the packet
// time again and is parsed (CL_ParseServerMessage, eax)
void CL_PacketEvent(const uint32_t from[5], uint32_t msg) {
    title_global<uint32_t>(0x0092F5F0) = title_global<uint32_t>(0x0092BE98);
    if (title_global<uint32_t>(0x0092BDF0) == 0) return;
    uint32_t differ;
    {
        GuestArray<uint32_t, 5> remote({title_global<uint32_t>(0x00933610), title_global<uint32_t>(0x00933614),
                                        title_global<uint32_t>(0x00933618), title_global<uint32_t>(0x0093361C),
                                        title_global<uint32_t>(0x00933620)});
        GuestArray<uint32_t, 5> source({from[0], from[1], from[2], from[3], from[4]});
        differ = CallRegs(0x002AA260, {{&X86Context::eax, source.addr()}, {&X86Context::edx, remote.addr()}}, {});
    }
    if (differ != 0) {
        Call(0x002AA2F0, {from[0], from[1], from[2], from[3], from[4]});
        return;
    }
    if (CallRegs(0x002B13B0, {{&X86Context::eax, 0x00933608}, {&X86Context::ebx, msg}}, {}) == 0) return;
    title_global<uint32_t>(0x009315FC) = at<uint32_t>(at<uint32_t>(msg, 4), 0);
    title_global<uint32_t>(0x0092F5F0) = title_global<uint32_t>(0x0092BE98);
    CallEax(0x002D54C0, msg, {});
}
}  // namespace

// the menu in esi
namespace decomp::exact {
// CL_TogglePause: the pause menu (esi) opened: the pause flag 0x95f919 and cl_paused set, the sounds paused
// (S_PauseAllChannels, eax the sound state 0x95f4c4) and cl_paused set again; the overlay (the front end's +4, its
// first object) takes the subtitles setting 0x8dce69 at +0x40 and is shown (+0x88 with 0, 1), then the menu's +0xc
// with 0
static void CL_TogglePause(X86Context& c) {
    Push(c, c.edi);  // 0032DDE0 push edi
    Push(c, 0x1u);  // 0032DDE1 push 0x01
    Push(c, 0x82E058u);  // 0032DDE3 push 0x82E058
    Push(c, 0x82CA00u);  // 0032DDE8 push 0x82CA00
    W8(0x95F919u, uint8_t(0x1u));  // 0032DDED mov byte ptr [0x0095F919], 0x01
    CallAt(c, 0x0029C030, 0x0032DDF9);  // 0032DDF4 call 0x0029C030
    c.eax = R32(0x95F8FCu);  // 0032DDF9 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0032DDFE mov ecx, [eax+0x04]
    c.eax = R32(0x95F4C4u);  // 0032DE01 mov eax, [0x0095F4C4]
    c.edi = R32(c.ecx);  // 0032DE06 mov edi, [ecx]
    c.esp = c.esp + 0xCu;  // 0032DE08 add esp, 0x0C
    CallAt(c, 0x002B6BE0, 0x0032DE10);  // 0032DE0B call 0x002B6BE0
    Push(c, 0x1u);  // 0032DE10 push 0x01
    Push(c, 0x82E058u);  // 0032DE12 push 0x82E058
    Push(c, 0x82CA00u);  // 0032DE17 push 0x82CA00
    CallAt(c, 0x0029C030, 0x0032DE21);  // 0032DE1C call 0x0029C030
    SetLow8(c.edx, uint32_t(R8(0x8DCE69u)));  // 0032DE21 mov dl, byte ptr [0x008DCE69]
    W8(c.edi + 0x40u, uint8_t((c.edx & 0xFF)));  // 0032DE27 mov byte ptr [edi+0x40], dl
    c.eax = R32(0x95F8FCu);  // 0032DE2A mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0032DE2F mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx);  // 0032DE32 mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 0032DE34 mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 0032DE36 add esp, 0x0C
    Push(c, 0x1u);  // 0032DE39 push 0x01
    Push(c, 0x0u);  // 0032DE3B push 0x00
    CallAt(c, R32(c.edx + 0x88u), 0x0032DE43);  // 0032DE3D call [edx+0x88]
    c.eax = R32(c.esi);  // 0032DE43 mov eax, [esi]
    Push(c, 0x0u);  // 0032DE45 push 0x00
    c.ecx = c.esi;  // 0032DE47 mov ecx, esi
    CallAt(c, R32(c.eax + 0xCu), 0x0032DE4C);  // 0032DE49 call [eax+0x0C]
    c.edi = Pop(c);  // 0032DE4C pop edi
    return Ret(c);  // 0032DE4D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0032DDE0) { decomp::exact::CL_TogglePause(ctx); }

// the dialog in ecx, keep running in dl
DECOMP_FUNC(0032DEC0) {
    decomp::CL_PauseForDialog(ctx.ecx, uint8_t(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the screen in esi
DECOMP_FUNC(0033AC10) {
    decomp::SCR_UpdateLoadingDots(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the command number in eax
DECOMP_FUNC(002D59F0) {
    ctx.eax = decomp::CL_GetServerCommand(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the message in eax
DECOMP_FUNC(002CCE80) {
    ctx.eax = decomp::CL_ParseSnapshot(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the address (five words) and the message on the stack
DECOMP_FUNC(002D5690) {
    const uint32_t from[5] = {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                              decomp::Arg(ctx, 4)};
    decomp::CL_PacketEvent(from, decomp::Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// ---- from eng_small4.cpp ----
// Small stream, zone, FX/sound component, network, path node, entity and client helpers in 0x270000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CL_Disconnect_f (002AB7B0): the disconnect command: does nothing in single player
void CL_Disconnect_f(X86Context& c) {
    return Ret(c);
}

// CL_UpdateGrenadeButton (002D58B0): the grenade key read; after the hold time, the selected grenade weapon chosen
// and cl_greadeButtonDown set, else cl_altFireButtonDown with the alt fire flag
void CL_UpdateGrenadeButton(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x934038u;
    CallAt(c, 0x002ABFE0, 0x002D58BB);
    c.eax = R32(0x971AA8u);
    if (c.eax == 0) goto loc_002D5943;
    c.eax = R32(0x97257Cu);
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_002D5943;
    if ((R32(0x972610u) & 0x106000u) != 0) goto loc_002D5943;
    c.eax = R32(0x97253Cu);
    c.esi = R32(0x94C23Cu);
    c.edx = R32(0x94ABB4u);
    c.ecx = c.eax;
    c.ecx = c.ecx - c.esi;
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_002D5943;
    Push(c, c.eax);
    Push(c, 0x82DED4u);
    CallAt(c, 0x002A93D0, 0x002D58FE);
    Push(c, 0x94C230u);
    CallAt(c, 0x0029FE40, 0x002D5908);
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(0x97294Cu)))));
    c.esp = c.esp + 0xCu;
    if (c.esi == 0) goto loc_002D5943;
    c.edx = c.esi;
    CallAt(c, 0x00276900, 0x002D591D);
    if (c.eax == 0) goto loc_002D5943;
    CallAt(c, 0x002CDE20, 0x002D5926);
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);
    if ((c.eax & 0xFF) == 0) goto loc_002D5943;
    Push(c, 0x3F800000u);
    Push(c, 0x8351A8u);
    CallAt(c, 0x0029FDD0, 0x002D593E);
    c.esp = c.esp + 0x8u;
    c.esi = Pop(c);
    return Ret(c);
loc_002D5943:
    if ((R32(0x972610u) & 0x100000u) != 0) {
        Push(c, 0x3F800000u);
        Push(c, 0x835190u);
        CallAt(c, 0x0029FDD0, 0x002D595E);
        c.esp = c.esp + 0x8u;
    }
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AB7B0) { decomp::CL_Disconnect_f(ctx); }
DECOMP_FUNC(002D58B0) { decomp::CL_UpdateGrenadeButton(ctx); }

// ---- from eng_small5.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CL_SetPair (002AB7A0): 0x92BE90 and 0x92BE94 set to eax and ecx (in: EAX, ECX)
void CL_SetPair(X86Context& c) {
    W32(0x92BE90u, c.eax);
    W32(0x92BE94u, c.ecx);
    return Ret(c);
}

// Key_GetBindingName (002AB960): the name of key eax from 0x93425C, "" for -1 (in: EAX)
void Key_GetBindingName(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = 0x82DFEBu;
        return Ret(c);
    }
    c.eax = R32(c.eax * 8 + 0x93425Cu);
    return Ret(c);
}

// Key_GetBindingFlags (002ABA80): the low two bits (signed) of key eax's flags at 0x934258, 0 for -1 (in: EAX)
void Key_GetBindingFlags(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = 0u;
        return Ret(c);
    }
    c.eax = R32(c.eax * 8 + 0x934258u);
    c.eax = c.eax << 30u;
    c.eax = uint32_t(int32_t(c.eax) >> 30u);
    return Ret(c);
}

// CL_NotLoading (002ABB10): 0 when the client state is 3 or 4, else 1
void CL_NotLoading(X86Context& c) {
    c.eax = R32(0x92BDF0u);
    if (c.eax == 0x3u) goto loc_002ABB25;
    if (c.eax == 0x4u) goto loc_002ABB25;
    c.eax = 0x1u;
    return Ret(c);
loc_002ABB25:
    c.eax = 0u;
    return Ret(c);
}

// CL_SetPendingView (002ABC00): when 0x947704's +0x20 is set: 0x9622B0 set to 1 and the two arguments and edx kept
// (in: EDX)
void CL_SetPendingView(X86Context& c) {
    c.eax = R32(0x947704u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx != 0) {
        c.ecx = R32(c.esp + 0x4u);
        c.eax = R32(c.esp + 0x8u);
        W32(0x9622B0u, 0x1u);
        W32(0x9622B4u, c.ecx);
        W32(0x9622B8u, c.edx);
        W32(0x9622BCu, c.eax);
    }
    return Ret(c);
}

// CL_SetLocalSlot (002ABDD0): slot eax (0..5, an error otherwise) of 0x961750 set to ecx (in: EAX)
void CL_SetLocalSlot(X86Context& c) {
    if (int32_t(c.eax) >= 0) {
        if (int32_t(c.eax) < int32_t(0x6u)) goto loc_002ABDE9;
    }
    Push(c, c.eax);
    Push(c, 0x835170u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002ABDE6);
    c.esp = c.esp + 0xCu;
loc_002ABDE9:
    W32(c.eax * 4 + 0x961750u, c.ecx);
    return Ret(c);
}

// CL_AddDeltas (002ABE00): ecx added to the current slot (0x96174C) of 0x96173C and the argument to its 0x961744
// (in: ECX)
void CL_AddDeltas(X86Context& c) {
    c.eax = R32(0x96174Cu);
    W32(c.eax * 4 + 0x96173Cu, R32(c.eax * 4 + 0x96173Cu) + c.ecx);
    c.eax = R32(0x96174Cu);
    c.ecx = R32(c.eax * 4 + 0x961744u);
    c.edx = R32(c.esp + 0x4u);
    c.ecx = c.ecx + c.edx;
    W32(c.eax * 4 + 0x961744u, c.ecx);
    return Ret(c);
}

// ColorFromIndex (002AC0C0): the colour of digit al (0..7, else white) from 0x82EA48 into ecx (in: EAX, ECX)
void ColorFromIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, (c.eax & 0xFF) - 0x30u);
    ua = (c.eax & 0xFF); ub = 0xAu;
    c.eax = (c.eax & 0xFF);
    if (ua >= ub) {
        c.eax = 0x7u;
    }
    c.eax = (c.eax & 0xFF);
    if (c.eax < 0x8u) {
        c.eax = c.eax << 4u;
        c.edx = R32(c.eax + 0x82EA48u);
        W32(c.ecx, c.edx);
        c.edx = R32(c.eax + 0x82EA4Cu);
        W32(c.ecx + 0x4u, c.edx);
        c.edx = R32(c.eax + 0x82EA50u);
        W32(c.ecx + 0x8u, c.edx);
        c.eax = R32(c.eax + 0x82EA54u);
        W32(c.ecx + 0xCu, c.eax);
        return Ret(c);
    }
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.ecx, c.xmm[0].u[0]);
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    W32(c.ecx + 0xCu, c.xmm[0].u[0]);
    return Ret(c);
}

// CL_ResetServerTime (002AC180): in state 2: the server time 0x92F094 copied to 0x9606B0 and 0x9606B4 (an error when
// 0x960160 is 0)
void CL_ResetServerTime(X86Context& c) {
    if (R32(0x92BDF0u) == 0x2u) {
        c.eax = R32(0x960160u);
        if (c.eax == 0) {
            Push(c, 0x8351DCu);
            Push(c, 0x1u);
            CallAt(c, 0x002938F0, 0x002AC19E);
            c.esp = c.esp + 0x8u;
        }
        c.eax = R32(0x92F094u);
        W32(0x9606B0u, c.eax);
        W32(0x9606B4u, c.eax);
    }
    return Ret(c);
}

// CL_SetStateActiveTime (002AC1C0): the client state set to 2 and the server time copied to 0x9606B0 and 0x9606B4
void CL_SetStateActiveTime(X86Context& c) {
    c.eax = R32(0x92F094u);
    W32(0x92BDF0u, 0x2u);
    W32(0x9606B0u, c.eax);
    W32(0x9606B4u, c.eax);
    return Ret(c);
}

// CL_SetViewParams (002AC4A0): the five floats xmm0 and four arguments stored at 0x961784 (in: XMM0)
void CL_SetViewParams(X86Context& c) {
    W32(0x961784u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(0x961788u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(0x96178Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(0x961790u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(0x961794u, c.xmm[0].u[0]);
    return Ret(c);
}

// CL_SetBlurParams (002AC4F0): 0x961768, 0x96176C and 0x961774 set to eax, ecx and xmm0 (in: EAX, ECX, XMM0)
void CL_SetBlurParams(X86Context& c) {
    W32(0x961768u, c.eax);
    W32(0x96176Cu, c.ecx);
    W32(0x961774u, c.xmm[0].u[0]);
    return Ret(c);
}

// CL_GetPair (002AC590): 0x96016C into ecx's word and 0x960168 into the argument's (in: ECX)
void CL_GetPair(X86Context& c) {
    c.eax = R32(0x96016Cu);
    W32(c.ecx, c.eax);
    c.edx = R32(0x960168u);
    c.eax = R32(c.esp + 0x4u);
    W32(c.eax, c.edx);
    return Ret(c);
}

// CL_SetViewOrigin (002AC5D0): the vector at eax copied to 0x961798 (in: EAX)
void CL_SetViewOrigin(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));
    W32(0x961798u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    W32(0x96179Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    W32(0x9617A0u, c.xmm[0].u[0]);
    return Ret(c);
}

// CL_SetBlurValues (002AC600): the two blur values 0x961778 and 0x96177C set from xmm0 and the argument (in: XMM0)
void CL_SetBlurValues(X86Context& c) {
    W32(0x961778u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(0x96177Cu, c.xmm[0].u[0]);
    return Ret(c);
}

// CL_ClearFlag20 (002ACAF0): bit 5 of +0x2C of the first word of 0x92EFF4 cleared
void CL_ClearFlag20(X86Context& c) {
    c.eax = R32(0x92EFF4u);
    c.eax = R32(c.eax);
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFDFu);
    return Ret(c);
}

// CL_SetPendingView2 (002AF6E0): as CL_SetPendingView (a second copy) (in: EDX)
void CL_SetPendingView2(X86Context& c) {
    c.eax = R32(0x947704u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx != 0) {
        c.ecx = R32(c.esp + 0x4u);
        c.eax = R32(c.esp + 0x8u);
        W32(0x9622B0u, 0x1u);
        W32(0x9622B4u, c.ecx);
        W32(0x9622B8u, c.edx);
        W32(0x9622BCu, c.eax);
    }
    return Ret(c);
}

// IN_ForwardUp (002B4610): IN_KeyUp of the button 0x934038
void IN_ForwardUp(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x934038u;
    CallAt(c, 0x002ABF50, 0x002B461B);
    c.esi = Pop(c);
    return Ret(c);
}

// IN_ForwardDown (002B4620): IN_KeyDown of the button 0x934038
void IN_ForwardDown(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x934038u;
    CallAt(c, 0x002ABFE0, 0x002B462B);
    c.esi = Pop(c);
    return Ret(c);
}

// IN_BackUp (002B4630): IN_KeyUp of the button 0x934188
void IN_BackUp(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x934188u;
    CallAt(c, 0x002ABF50, 0x002B463B);
    c.esi = Pop(c);
    return Ret(c);
}

// IN_BackDown (002B4640): IN_KeyDown of the button 0x934188
void IN_BackDown(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x934188u;
    CallAt(c, 0x002ABFE0, 0x002B464B);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_GetConfigString (002BB770): configstring eax (0..1023) copied into edi (esi bytes); 0 and empty when it is
// unset (in: EAX, ESI, EDI)
void CL_GetConfigString(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_002BB799;
    if (int32_t(c.eax) >= int32_t(0x400u)) goto loc_002BB799;
    c.eax = R32(c.eax * 4 + 0x9606B8u);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_002BB78D;
    }
    c.eax = 0u;
loc_002BB78D:
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_002BB79C;
    if (c.esi == 0) goto loc_002BB799;
    W8(c.edi, uint8_t(0x0u));
loc_002BB799:
    c.eax = 0u;
    return Ret(c);
loc_002BB79C:
    c.ecx = c.esi - 0x1u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x001EED80, 0x002BB7A7);
    c.esp = c.esp + 0xCu;
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));
    c.eax = 0x1u;
    return Ret(c);
}

// CL_GetConfigStringPtr (002BB910): the text of configstring eax, 0 when unset (in: EAX)
void CL_GetConfigStringPtr(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x9606B8u);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        return Ret(c);
    }
    c.eax = 0u;
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// CL_GetMoveScale (002AAC70): 150 when 0x95BF0C is set, else 16, in xmm0
static void CL_GetMoveScale(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95BF0Cu);  // 002AAC70 mov eax, [0x0095BF0C]
    ua = c.eax;
    LoadSS(c, 0, R32(0x83EBF0u));  // 002AAC77 movss xmm0, dword ptr [0x0083EBF0]
    if (ua == 0) {  // 002AAC7F jnz 0x002AAC89
        LoadSS(c, 0, R32(0x83EBB8u));  // 002AAC81 movss xmm0, dword ptr [0x0083EBB8]
    }
    return Ret(c);  // 002AAC89 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAC70) { decomp::exact::CL_GetMoveScale(ctx); }
namespace decomp::exact {
// CL_IsState2 (002AB3B0): 1 when the client state (0x92BDF0) is 2, else 0
static void CL_IsState2(X86Context& c) {
    c.ecx = R32(0x92BDF0u);  // 002AB3B0 mov ecx, [0x0092BDF0]
    c.eax = 0u;  // 002AB3B6 xor eax, eax
    SetLow8(c.eax, (c.ecx == 0x2u) ? 1u : 0u);  // 002AB3BB setz al
    return Ret(c);  // 002AB3BE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB3B0) { decomp::exact::CL_IsState2(ctx); }
namespace decomp::exact {
// SCR_AdjustFrom640_eng_small5 (002AB3F0): x and w (eax, esi) scaled by 640 over the screen width (0x92BF3C), y and h (ecx,
// edx) by 480 over the height (0x92BF40); null pointers skipped (in: EAX, ECX, EDX, ESI)
static void SCR_AdjustFrom640_eng_small5(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    LoadSS(c, 1, R32(0x83EC0Cu));  // 002AB3F2 movss xmm1, dword ptr [0x0083EC0C]
    if (ua != 0) {  // 002AB3FA jz 0x002AB413
        c.xmm[0].f[0] = float(int32_t(R32(0x92BF3Cu)));  // 002AB3FC cvtsi2ss xmm0, [0x0092BF3C]
        c.xmm[2] = c.xmm[1];  // 002AB404 movaps xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 002AB407 divss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);  // 002AB40B mulss xmm2, [eax]
        W32(c.eax, c.xmm[2].u[0]);  // 002AB40F movss [eax], xmm2
    }
    ua = c.ecx;
    LoadSS(c, 0, R32(0x83EC08u));  // 002AB415 movss xmm0, dword ptr [0x0083EC08]
    if (ua != 0) {  // 002AB41D jz 0x002AB436
        c.xmm[2].f[0] = float(int32_t(R32(0x92BF40u)));  // 002AB41F cvtsi2ss xmm2, [0x0092BF40]
        c.xmm[3] = c.xmm[0];  // 002AB427 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[2].f[0];  // 002AB42A divss xmm3, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx);  // 002AB42E mulss xmm3, [ecx]
        W32(c.ecx, c.xmm[3].u[0]);  // 002AB432 movss [ecx], xmm3
    }
    if (c.edx != 0) {  // 002AB438 jz 0x002AB44E
        c.xmm[2].f[0] = float(int32_t(R32(0x92BF40u)));  // 002AB43A cvtsi2ss xmm2, [0x0092BF40]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002AB442 divss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx);  // 002AB446 mulss xmm0, [edx]
        W32(c.edx, c.xmm[0].u[0]);  // 002AB44A movss [edx], xmm0
    }
    if (c.esi != 0) {  // 002AB450 jz 0x002AB466
        c.xmm[0].f[0] = float(int32_t(R32(0x92BF3Cu)));  // 002AB452 cvtsi2ss xmm0, [0x0092BF3C]
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002AB45A divss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi);  // 002AB45E mulss xmm1, [esi]
        W32(c.esi, c.xmm[1].u[0]);  // 002AB462 movss [esi], xmm1
    }
    return Ret(c);  // 002AB466 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB3F0) { decomp::exact::SCR_AdjustFrom640_eng_small5(ctx); }
namespace decomp::exact {
// CL_ParseServerString (002AB500): a long and a string read from the message (edi); the string kept in the 64-slot
// ring 0x931608 when newer than 0x931600 (in: EAX)
static void CL_ParseServerString(X86Context& c) {
    Push(c, c.esi);  // 002AB500 push esi
    Push(c, c.edi);  // 002AB501 push edi
    c.edi = c.eax;  // 002AB502 mov edi, eax
    CallAt(c, 0x002AA5B0, 0x002AB509);  // 002AB504 call 0x002AA5B0
    c.esi = c.eax;  // 002AB509 mov esi, eax
    CallAt(c, 0x002AA4F0, 0x002AB510);  // 002AB50B call 0x002AA4F0
    if (int32_t(R32(0x931600u)) < int32_t(c.esi)) {  // 002AB516 jnl 0x002AB53A
        W32(0x931600u, c.esi);  // 002AB518 mov [0x00931600], esi
        c.esi = c.esi & 0x3Fu;  // 002AB51E and esi, 0x3F
        Push(c, 0x7Fu);  // 002AB521 push 0x7F
        c.esi = c.esi << 7u;  // 002AB523 shl esi, 0x07
        Push(c, c.eax);  // 002AB526 push eax
        c.esi = c.esi + 0x931608u;  // 002AB527 add esi, 0x931608
        Push(c, c.esi);  // 002AB52D push esi
        CallAt(c, 0x001EED80, 0x002AB533);  // 002AB52E call 0x001EED80
        c.esp = c.esp + 0xCu;  // 002AB533 add esp, 0x0C
        W8(c.esi + 0x7Fu, uint8_t(0x0u));  // 002AB536 mov byte ptr [esi+0x7F], 0x00
    }
    c.edi = Pop(c);  // 002AB53A pop edi
    c.esi = Pop(c);  // 002AB53B pop esi
    return Ret(c);  // 002AB53C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB500) { decomp::exact::CL_ParseServerString(ctx); }
DECOMP_FUNC(002AB7A0) { decomp::CL_SetPair(ctx); }
DECOMP_FUNC(002AB960) { decomp::Key_GetBindingName(ctx); }
DECOMP_FUNC(002ABA80) { decomp::Key_GetBindingFlags(ctx); }
DECOMP_FUNC(002ABB10) { decomp::CL_NotLoading(ctx); }
DECOMP_FUNC(002ABC00) { decomp::CL_SetPendingView(ctx); }
DECOMP_FUNC(002ABDD0) { decomp::CL_SetLocalSlot(ctx); }
DECOMP_FUNC(002ABE00) { decomp::CL_AddDeltas(ctx); }
DECOMP_FUNC(002AC0C0) { decomp::ColorFromIndex(ctx); }
DECOMP_FUNC(002AC180) { decomp::CL_ResetServerTime(ctx); }
DECOMP_FUNC(002AC1C0) { decomp::CL_SetStateActiveTime(ctx); }
DECOMP_FUNC(002AC4A0) { decomp::CL_SetViewParams(ctx); }
DECOMP_FUNC(002AC4F0) { decomp::CL_SetBlurParams(ctx); }
DECOMP_FUNC(002AC590) { decomp::CL_GetPair(ctx); }
DECOMP_FUNC(002AC5D0) { decomp::CL_SetViewOrigin(ctx); }
DECOMP_FUNC(002AC600) { decomp::CL_SetBlurValues(ctx); }
DECOMP_FUNC(002ACAF0) { decomp::CL_ClearFlag20(ctx); }
DECOMP_FUNC(002AF6E0) { decomp::CL_SetPendingView2(ctx); }
namespace decomp::exact {
// Key_GetBindingBuffer (002B2830): key eax's binding (0x93425C; "" for -1) copied into esi, at most edi less 1
// characters; empty when unbound (in: EAX, EDI, ESI)
static void Key_GetBindingBuffer(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) {  // 002B2833 jnz 0x002B283C
        c.eax = 0x82DFEBu;  // 002B2835 mov eax, 0x82DFEB
        goto loc_002B2847;  // 002B283A jmp 0x002B2847
    }
    c.eax = R32(c.eax * 8 + 0x93425Cu);  // 002B283C mov eax, [eax*8+0x93425C]
    if (c.eax == 0) goto loc_002B285B;  // 002B2845 jz 0x002B285B
loc_002B2847:
    c.ecx = c.edi - 0x1u;  // 002B2847 lea ecx, [edi-0x01]
    Push(c, c.ecx);  // 002B284A push ecx
    Push(c, c.eax);  // 002B284B push eax
    Push(c, c.esi);  // 002B284C push esi
    CallAt(c, 0x001EED80, 0x002B2852);  // 002B284D call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002B2852 add esp, 0x0C
    W8(c.esi + c.edi * 1 - 0x1u, uint8_t(0x0u));  // 002B2855 mov byte ptr [esi+edi*1-0x01], 0x00
    return Ret(c);  // 002B285A ret
loc_002B285B:
    W8(c.esi, uint8_t(0x0u));  // 002B285B mov byte ptr [esi], 0x00
    return Ret(c);  // 002B285E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2830) { decomp::exact::Key_GetBindingBuffer(ctx); }
namespace decomp::exact {
// Key_KeynumToStringBuffer (002B2860): the key's name (Key_KeynumToString, edi 1) copied into ebx, at most esi less
// 1 characters (in: ESI, EBX)
static void Key_KeynumToStringBuffer(X86Context& c) {
    Push(c, c.edi);  // 002B2860 push edi
    c.edi = 0x1u;  // 002B2861 mov edi, 0x01
    CallAt(c, 0x002AB980, 0x002B286B);  // 002B2866 call 0x002AB980
    c.ecx = c.esi - 0x1u;  // 002B286B lea ecx, [esi-0x01]
    Push(c, c.ecx);  // 002B286E push ecx
    Push(c, c.eax);  // 002B286F push eax
    Push(c, c.ebx);  // 002B2870 push ebx
    CallAt(c, 0x001EED80, 0x002B2876);  // 002B2871 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002B2876 add esp, 0x0C
    W8(c.ebx + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002B2879 mov byte ptr [ebx+esi*1-0x01], 0x00
    c.edi = Pop(c);  // 002B287E pop edi
    return Ret(c);  // 002B287F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2860) { decomp::exact::Key_KeynumToStringBuffer(ctx); }
namespace decomp::exact {
// CL_AddVdrCommand (002B3270): "vdr" stored in the next slot of the 64-slot command ring 0x92F5FC (counter 0x92F5F4)
static void CL_AddVdrCommand(X86Context& c) {
    Push(c, c.esi);  // 002B3270 push esi
    Push(c, 0x8344B4u);  // 002B3271 push 0x8344B4
    CallAt(c, 0x002A93D0, 0x002B327B);  // 002B3276 call 0x002A93D0
    c.ecx = R32(0x92F5F4u);  // 002B327B mov ecx, [0x0092F5F4]
    c.ecx = c.ecx + 1u;  // 002B3281 inc ecx
    W32(0x92F5F4u, c.ecx);  // 002B3282 mov [0x0092F5F4], ecx
    c.ecx = c.ecx & 0x3Fu;  // 002B3288 and ecx, 0x3F
    c.ecx = c.ecx << 7u;  // 002B328B shl ecx, 0x07
    c.ecx = c.ecx + 0x92F5FCu;  // 002B328E add ecx, 0x92F5FC
    Push(c, 0x7Fu);  // 002B3294 push 0x7F
    c.esi = c.ecx;  // 002B3296 mov esi, ecx
    Push(c, c.eax);  // 002B3298 push eax
    Push(c, c.esi);  // 002B3299 push esi
    CallAt(c, 0x001EED80, 0x002B329F);  // 002B329A call 0x001EED80
    c.esp = c.esp + 0x10u;  // 002B329F add esp, 0x10
    W8(c.esi + 0x7Fu, uint8_t(0x0u));  // 002B32A2 mov byte ptr [esi+0x7F], 0x00
    c.esi = Pop(c);  // 002B32A6 pop esi
    return Ret(c);  // 002B32A7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B3270) { decomp::exact::CL_AddVdrCommand(ctx); }
namespace decomp::exact {
// CL_ForwardCommandToServer (002B3300): unless the command starts with '-' or '+', or the client is disconnected: on
// into CL_AddReliableCommand (with the command name alone when it has no arguments)
static void CL_ForwardCommandToServer(X86Context& c) {
    c.ecx = R32(0x934248u);  // 002B3300 mov ecx, [0x00934248]
    if (int32_t(c.ecx) == 0) {  // 002B3308 jnbe 0x002B3311
        c.eax = 0x82DFEBu;  // 002B330A mov eax, 0x82DFEB
        goto loc_002B331B;  // 002B330F jmp 0x002B331B
    }
    c.eax = R32(0x92DF90u);  // 002B3311 mov eax, [0x0092DF90]
    if (uint32_t(R8(c.eax)) == 0x2Du) goto loc_002B3338;  // 002B3319 jz 0x002B3338
loc_002B331B:
    c.edx = R32(0x92BDF0u);  // 002B331B mov edx, [0x0092BDF0]
    if (c.edx == 0) goto loc_002B3338;  // 002B3323 jz 0x002B3338
    if (uint32_t(R8(c.eax)) == 0x2Bu) goto loc_002B3338;  // 002B3328 jz 0x002B3338
    if (int32_t(c.ecx) <= int32_t(0x1u)) {  // 002B332D jnle 0x002B3333
        W32(c.esp + 0x4u, c.eax);  // 002B332F mov [esp+0x04], eax
    }
    return Jump(c, 0x002AB8D0);  // 002B3333 jmp 0x002AB8D0
loc_002B3338:
    return Ret(c);  // 002B3338 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B3300) { decomp::exact::CL_ForwardCommandToServer(ctx); }
DECOMP_FUNC(002B4610) { decomp::IN_ForwardUp(ctx); }
DECOMP_FUNC(002B4620) { decomp::IN_ForwardDown(ctx); }
DECOMP_FUNC(002B4630) { decomp::IN_BackUp(ctx); }
DECOMP_FUNC(002B4640) { decomp::IN_BackDown(ctx); }
DECOMP_FUNC(002BB770) { decomp::CL_GetConfigString(ctx); }
DECOMP_FUNC(002BB910) { decomp::CL_GetConfigStringPtr(ctx); }

// ---- from fe_items.cpp ----
// Front-end drawing helpers, decompiled: a menu item's colour set from its state, the dialog manager's backdrop and
// panel drawn, the pause overlay's fades and colours updated, a text element set up and the difficulty menu's
// pictures shown.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The UI elements are C++ objects of the game (thiscall: the object in ecx): vtable +0x3c draws a text, +0x44 a
// picture, +0x7c places an element (x, y) or sets a picture's alpha, +0x90 sets a colour (one packed word),
// +0xa0 gets a text's string (into a script string the caller releases with 0x11D640).
namespace decomp {
namespace {
constexpr uint32_t kDialogMgr = 0x0095F900;  // the dialog manager
constexpr uint32_t kInGame = 0x0095F8F8;     // the front end runs over a game (the pause menus)

uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}
}  // namespace

// CL_UpdatePauseOverlay: the pause overlay's update with the frame time: a closing overlay (+0x44 bit 3) closes the
// dialogs (+0xc of the dialog manager, -1) and, unless the manager is busy (+0x20 bit 0), unpauses (0x2B6BA0 with
// 0x95F4C4) and sets cl_paused (0x82CA00) to "0"; the manager's bit 2 cleared. Its four pictures shown (+0x34, 1)
// once its fade (+0x40) is exactly 0 while open (bit 2); a fade below 0 runs up by the time. Its slide (+0x3c) runs
// up to 0 (bit 0) or down to +0x38 (bit 1) by the time / 0x83EB94 * 0x83EC9C, the background's alpha (+0xc vtable
// +0x8c, with +0x34) set from it. Its two texts (+0x28, +0x2c) black over a game (0x95F8F8), else white; the second
// set by a tail call with the colour in the time's own argument slot
void CL_UpdatePauseOverlay(uint32_t self, uint32_t arg_slot) {
    if ((at<uint8_t>(self, 0x44) >> 3) & 1) {
        const uint32_t mgr = title_global<uint32_t>(kDialogMgr);
        VCall(mgr, 0xC, {0xFFFFFFFF});
        if (!(at<uint8_t>(mgr, 0x20) & 1)) {
            CallEax(0x002B6BA0, title_global<uint32_t>(0x0095F4C4), {});
            Call(0x0029C030, {0x0082CA00, 0x0082E098, 1});
        }
        at<uint8_t>(mgr, 0x20) &= 0xFB;
    }
    if (at<float>(self, 0x40) == 0.0f && ((at<uint8_t>(self, 0x44) >> 2) & 1)) {
        for (uint32_t k = 0; k < 4; k++) VCall(at<uint32_t>(self, k * 4), 0x34, {1});
    }
    const float dt = kernel::G<float>(arg_slot);
    if (0.0f > at<float>(self, 0x40)) at<float>(self, 0x40) = at<float>(self, 0x40) + dt;
    const uint8_t flags = at<uint8_t>(self, 0x44);
    const bool open = (flags >> 2) & 1;
    bool fade = false;
    if (open && (flags & 1) && 0.0f > at<float>(self, 0x3C)) {
        float step = dt / g(0x0083EB94);
        step = step * g(0x0083EC9C);
        const float v = step + at<float>(self, 0x3C);
        at<float>(self, 0x3C) = v;
        if (v > 0.0f) at<float>(self, 0x3C) = 0.0f;
        fade = true;
    } else if (open && ((flags >> 1) & 1) && at<float>(self, 0x3C) > at<float>(self, 0x38)) {
        float step = dt / g(0x0083EB94);
        step = step * g(0x0083EC9C);
        const float v = at<float>(self, 0x3C) - step;
        at<float>(self, 0x3C) = v;
        if (at<float>(self, 0x38) > v) at<uint32_t>(self, 0x3C) = at<uint32_t>(self, 0x38);
        fade = true;
    }
    if (fade) {
        float alpha = at<float>(self, 0x3C) / at<float>(self, 0x38);
        alpha = alpha * g(0x0083EF98);
        alpha = alpha + g(0x0083EF94);
        kernel::G<float>(arg_slot) = alpha;
        VCall(at<uint32_t>(self, 0xC), 0x8C, {at<uint32_t>(self, 0x34), Bits(alpha)});
    }
    const uint32_t color = title_global<uint32_t>(kInGame) != 0 ? 0xFF000000u : 0xFFFFFFFFu;
    kernel::W32(arg_slot, color);
    VCall(at<uint32_t>(self, 0x28), 0x90, {color});
    VCall(at<uint32_t>(self, 0x2C), 0x90, {color});
}
}  // namespace

// the overlay in esi, the frame time on the stack; the tail call's thiscall pops the argument (as ret 4)
DECOMP_FUNC(0032DF90) {
    decomp::CL_UpdatePauseOverlay(ctx.esi, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// ---- from g_loop_small4.cpp ----
// Small actor, ragdoll, renderer, game entity, path node, localisation and module helpers with loops or calls through tables in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_loop_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Persistent_SetValue (002B49A0): a persistent value set, added or erased (in: ECX, EDX, EBX)
void Persistent_SetValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x14u);
    c.eax = R32(c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.ecx = R32(c.edi + 0x568u);
    c.edi = c.edi + 0x560u;
    W32(c.esp + 0x10u, c.eax);
    c.eax = R32(c.edi);
    c.ecx = c.ecx + c.ecx * 2;
    c.esi = c.eax;
    c.ecx = c.esi + c.ecx * 4;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0xCu, c.edx);
    W32(c.esp + 0x14u, c.ebx);
    if (ua == ub) goto loc_002B49F2;
loc_002B49D5:
    if (R32(c.eax) != c.edx) {
        c.eax = c.eax + 0xCu;
        if (c.eax != c.ecx) goto loc_002B49D5;
        goto loc_002B49F2;
    }
    c.ecx = R32(c.eax + 0x8u);
    c.edx = c.ecx + c.ecx * 2;
    c.ecx = c.eax + c.edx * 4;
    Push(c, c.ecx);
    Push(c, c.edi);
    CallAt(c, 0x0001EFD0, 0x002B49F2);
loc_002B49F2:
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    CallAt(c, 0x0001EF30, 0x002B49FC);
    c.esi = 0x1u;
    if (c.ebx <= c.esi) goto loc_002B4A27;
    c.eax = 0u;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x14u, c.eax);
loc_002B4A10:
    c.eax = R32(c.ebp + c.esi * 4);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    W32(c.esp + 0x14u, c.eax);
    CallAt(c, 0x0001EF30, 0x002B4A22);
    c.esi = c.esi + 1u;
    if (c.esi < c.ebx) goto loc_002B4A10;
loc_002B4A27:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// Rumble_InitState (002AE840): (ECX state): its defaults set, the rumble table's scale filled and five channels
// cleared (in: ECX)
static void Rumble_InitState(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED58u));  // 002AE840 movss xmm0, dword ptr [0x0083ED58]
    W32(c.ecx, c.xmm[0].u[0]);  // 002AE848 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002AE84C movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 002AE854 movss [ecx+0x04], xmm0
    W32(c.ecx + 0x8u, 0x1u);  // 002AE859 mov dword ptr [ecx+0x08], 0x01
    if (uint32_t(R16(0x8D5138u)) == 0xFFFFu) goto loc_002AE88E;  // 002AE868 jz 0x002AE88E
    LoadSS(c, 0, R32(0x83ED54u));  // 002AE86A movss xmm0, dword ptr [0x0083ED54]
    c.eax = 0x8D5138u;  // 002AE872 mov eax, 0x8D5138
    goto loc_002AE880;  // 002AE877 jmp 0x002AE880
loc_002AE880:
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 002AE880 movss [eax+0x1C], xmm0
    c.eax = c.eax + 0x20u;  // 002AE885 add eax, 0x20
    if (uint32_t(R16(c.eax)) != 0xFFFFu) goto loc_002AE880;  // 002AE88C jnz 0x002AE880
loc_002AE88E:
    c.eax = 0u;  // 002AE88E xor eax, eax
    W32(c.ecx + 0x48u, c.eax);  // 002AE890 mov [ecx+0x48], eax
    W32(c.ecx + 0x88u, c.eax);  // 002AE893 mov [ecx+0x88], eax
    W32(c.ecx + 0xC8u, c.eax);  // 002AE899 mov [ecx+0xC8], eax
    W32(c.ecx + 0x108u, c.eax);  // 002AE89F mov [ecx+0x108], eax
    W32(c.ecx + 0x148u, c.eax);  // 002AE8A5 mov [ecx+0x148], eax
    return Ret(c);  // 002AE8AB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AE840) { decomp::exact::Rumble_InitState(ctx); }
DECOMP_FUNC(002B49A0) { decomp::Persistent_SetValue(ctx); }

// ---- from g_small5.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Pad_GetActiveField20 (00220D00): field +0x20 of the active pad object (0x95F8FC)
void Pad_GetActiveField20(X86Context& c) {
    c.eax = R32(0x95F8FCu);
    c.ecx = R32(c.eax + 0x4u);
    c.eax = R32(c.ecx + 0x20u);
    return Ret(c);
}

// Pad_GetOtherField50 (00220D40): field +0x50 of the other pad object (0x95F8F8)
void Pad_GetOtherField50(X86Context& c) {
    c.eax = R32(0x95F8F8u);
    c.ecx = R32(c.eax + 0x4u);
    c.eax = R32(c.ecx + 0x50u);
    return Ret(c);
}

// Rumble_Clear (00221050): a rumble record (ecx) cleared: two vectors, its flag byte, mode 2 and its two counters
// (in: ECX)
void Rumble_Clear(X86Context& c) {
    c.eax = 0u;
    c.edx = c.ecx + 0x4u;
    W32(c.edx, c.eax);
    W32(c.edx + 0x4u, c.eax);
    W32(c.edx + 0x8u, c.eax);
    c.edx = c.ecx + 0x10u;
    W32(c.edx, c.eax);
    W32(c.edx + 0x4u, c.eax);
    W32(c.edx + 0x8u, c.eax);
    W32(c.edx + 0xCu, c.eax);
    W32(c.edx + 0x10u, c.eax);
    W32(c.edx + 0x14u, c.eax);
    W32(c.edx + 0x18u, c.eax);
    W32(c.edx + 0x1Cu, c.eax);
    W8(c.ecx + 0x30u, uint8_t((c.eax & 0xFF)));
    W32(c.ecx + 0x34u, 0x2u);
    W32(c.ecx + 0x3Cu, c.eax);
    W32(c.ecx + 0x38u, c.eax);
    return Ret(c);
}

// Pad_GetState (00221150): the pad record (eax, 0 when only one pad +0x4470 is in use) inside the pad list
// (ecx+0x30, 0xFE8 bytes each) (in: ECX)
void Pad_GetState(X86Context& c) {
    if (R32(c.ecx + 0x4470u) == 0x1u) {
        c.eax = 0u;
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
    c.eax = c.eax + c.ecx * 1 + 0x30u;
    return Ret(c);
}

// Live_Call2931C0Ret1 (002226B0): 0x2931C0 run, then 1 returned
void Live_Call2931C0Ret1(X86Context& c) {
    CallAt(c, 0x002931C0, 0x002226B5);
    c.eax = 0x1u;
    return Ret(c);
}

// LiveTask_Destruct (00224910): the object's vtable (ecx) set to 0x83C788's, then on into the base destructor
// 0x2248B0 (in: ECX)
void LiveTask_Destruct(X86Context& c) {
    c.eax = c.ecx;
    W32(c.eax, 0x83C788u);
    return Jump(c, 0x002248B0);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00220D00) { decomp::Pad_GetActiveField20(ctx); }
DECOMP_FUNC(00220D40) { decomp::Pad_GetOtherField50(ctx); }
DECOMP_FUNC(00221050) { decomp::Rumble_Clear(ctx); }
DECOMP_FUNC(00221150) { decomp::Pad_GetState(ctx); }
DECOMP_FUNC(002226B0) { decomp::Live_Call2931C0Ret1(ctx); }
DECOMP_FUNC(00224910) { decomp::LiveTask_Destruct(ctx); }

// ---- from sv_cm_small3.cpp ----
// Small server, collision, script, model and sound helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/sv_cm_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CL_AnalogStickLeanUp_f (002ABE60)
void CL_AnalogStickLeanUp_f(X86Context& c) {
    c.eax = R32(0x929C2Cu);
    W32(c.eax + 0x20u, 0x0u);
    return Ret(c);
}

// CL_AnalogStickLeanDown_f (002ABE70)
void CL_AnalogStickLeanDown_f(X86Context& c) {
    c.eax = R32(0x929C2Cu);
    W32(c.eax + 0x20u, 0x1u);
    return Ret(c);
}

// CL_ActivateReloadUp_f (002BB820)
void CL_ActivateReloadUp_f(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x9340B0u;
    CallAt(c, 0x002ABF50, 0x002BB82B);
    c.esi = 0x934128u;
    CallAt(c, 0x002ABF50, 0x002BB835);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_ActivateReloadDown_f (002BB840)
void CL_ActivateReloadDown_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9605FCu);
    ua = c.eax;
    Push(c, c.esi);
    if (ua == 0) {
        ua = R32(0x960240u); ub = 0x106000u;
        c.esi = 0x934128u;
        if ((ua & ub) == 0) goto loc_002BB860;
    }
    c.esi = 0x9340B0u;
loc_002BB860:
    CallAt(c, 0x002ABFE0, 0x002BB865);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_ActivateMeleeUp_f (002BB870)
void CL_ActivateMeleeUp_f(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x9340B0u;
    CallAt(c, 0x002ABF50, 0x002BB87B);
    c.esi = 0x934098u;
    CallAt(c, 0x002ABF50, 0x002BB885);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_ActivateMeleeDown_f (002BB890)
void CL_ActivateMeleeDown_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9605FCu);
    ua = c.eax;
    Push(c, c.esi);
    if (ua == 0) {
        ua = R32(0x960240u); ub = 0x106000u;
        c.esi = 0x934098u;
        if ((ua & ub) == 0) goto loc_002BB8B0;
    }
    c.esi = 0x9340B0u;
loc_002BB8B0:
    CallAt(c, 0x002ABFE0, 0x002BB8B5);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_ActivateMoveUpUp_f (002BB8C0)
void CL_ActivateMoveUpUp_f(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x934008u;
    CallAt(c, 0x002ABF50, 0x002BB8CB);
    c.esi = 0x933FD8u;
    CallAt(c, 0x002ABF50, 0x002BB8D5);
    c.esi = 0x9340B0u;
    CallAt(c, 0x002ABF50, 0x002BB8DF);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_ActivateMoveUpDown_f (002CD4D0): /0x002bb8c0 +/-activatemoveup, 0x002bb890/0x002bb870 +/-activatemelee,
// 0x002bb840/0x002bb820 +/-activatereload, 0x002abe70/0x002abe60 +/-analogsticklean).
void CL_ActivateMoveUpDown_f(X86Context& c) {
    c.eax = R32(0x9605FCu);
    if (c.eax != 0) goto loc_002CD4EA;
    if ((R32(0x960240u) & 0x106000u) != 0) goto loc_002CD4EA;
    return Jump(c, 0x002C7DE0);
loc_002CD4EA:
    Push(c, c.esi);
    c.esi = 0x9340B0u;
    CallAt(c, 0x002ABFE0, 0x002CD4F5);
    c.esi = Pop(c);
    return Ret(c);
}

// IN_GrenadeAttackUp (002CD500): "-grenadeattack": its key up; with cvar 0x00927de8 also key 0x00934020 up, else
// with 0x0093efe8 cl_altFireButtonDown 0.
void IN_GrenadeAttackUp(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x934038u;
    CallAt(c, 0x002ABF50, 0x002CD50B);
    c.eax = R32(0x927DE8u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx != 0) {
        c.esi = 0x934020u;
        CallAt(c, 0x002ABF50, 0x002CD521);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(0x93EFE8u);
    c.eax = R32(c.ecx + 0x20u);
    if (c.eax != 0) {
        Push(c, 0x0u);
        Push(c, 0x835190u);
        CallAt(c, 0x0029FDD0, 0x002CD53C);
        c.esp = c.esp + 0x8u;
    }
    c.esi = Pop(c);
    return Ret(c);
}

// CL_UpdateLoadingProgress (002F2B00): (progress 0..1 on the stack): the pak load-progress callback (+0x35c of
// 0x0095f638) SV_SpawnServer installs - S_UpdateChannels on the sound system 0x0095f4c4, then the loading screen's
// SetProgress (0x0033ac80).
void CL_UpdateLoadingProgress(X86Context& c) {
    c.eax = R32(0x95F4C4u);
    Push(c, c.eax);
    CallAt(c, 0x002C8C20, 0x002F2B0B);
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.ecx);
    CallAt(c, 0x0033AC80, 0x002F2B15);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002ABE60) { decomp::CL_AnalogStickLeanUp_f(ctx); }
DECOMP_FUNC(002ABE70) { decomp::CL_AnalogStickLeanDown_f(ctx); }
namespace decomp::exact {
// CL_ScaledMilliseconds (002B3250): refimport: Sys_Milliseconds() scaled by the cvar at 0x0093fce4 (CALL in its
// first 5 bytes).
static void CL_ScaledMilliseconds(X86Context& c) {
    CallAt(c, 0x002B1CA0, 0x002B3255);  // 002B3250 call 0x002B1CA0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002B3255 cvtsi2ss xmm0, eax
    c.eax = R32(0x93FCE4u);  // 002B3259 mov eax, [0x0093FCE4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x1Cu);  // 002B325E mulss xmm0, [eax+0x1C]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B3263 cvttss2si eax, xmm0
    return Ret(c);  // 002B3267 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B3250) { decomp::exact::CL_ScaledMilliseconds(ctx); }
DECOMP_FUNC(002BB820) { decomp::CL_ActivateReloadUp_f(ctx); }
DECOMP_FUNC(002BB840) { decomp::CL_ActivateReloadDown_f(ctx); }
DECOMP_FUNC(002BB870) { decomp::CL_ActivateMeleeUp_f(ctx); }
DECOMP_FUNC(002BB890) { decomp::CL_ActivateMeleeDown_f(ctx); }
DECOMP_FUNC(002BB8C0) { decomp::CL_ActivateMoveUpUp_f(ctx); }
DECOMP_FUNC(002CD4D0) { decomp::CL_ActivateMoveUpDown_f(ctx); }
DECOMP_FUNC(002CD500) { decomp::IN_GrenadeAttackUp(ctx); }
DECOMP_FUNC(002F2B00) { decomp::CL_UpdateLoadingProgress(ctx); }

// ---- from a1_r26.cpp ----
// Agent 1, round 26: small front end functions (0x30BE60-0x338960): menu and dialog callbacks, save and profile
// storage checks, bonus image loaders, UI text, picture and HUD element methods, pause screen unpausing and the
// launch loading screen.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Methods take their object in ecx (thiscall)
// unless a comment says otherwise; menu objects hang off the screens at [0x95F8F8]+4 (+0x3C, +0x40) and
// [0x95F8FC]+4 (+0x1C), and the dialog manager is [0x95F900].
//
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
}  // namespace

// SCR_DrawLaunchLoadingScreen (0032ED10): draws INGAME_LOADING centred over a faded quad for two frames
void SCR_DrawLaunchLoadingScreen(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x74u;  // 0032ED10 sub esp, 0x74
    Push(c, c.ebx);  // 0032ED13 push ebx
    c.ebx = R32(0x95F5D8u);  // 0032ED14 mov ebx, [0x0095F5D8]
    Push(c, c.esi);  // 0032ED1A push esi
    Push(c, c.edi);  // 0032ED1B push edi
    c.edi = c.eax;  // 0032ED1C mov edi, eax
    c.esi = 0x82D06Cu;  // 0032ED1E mov esi, 0x82D06C
    c.eax = c.esi;  // 0032ED23 mov eax, esi
    CallAt(c, 0x00024440, 0x0032ED2A);  // 0032ED25 call 0x00024440
    Push(c, c.eax);  // 0032ED2A push eax
    c.eax = c.ebx;  // 0032ED2B mov eax, ebx
    CallAt(c, 0x002984F0, 0x0032ED32);  // 0032ED2D call 0x002984F0
    if (c.eax == 0) goto loc_0032ED42;  // 0032ED34 jz 0x0032ED42
    c.esi = R32(c.eax + 0x8u);  // 0032ED36 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032ED42;  // 0032ED3B jnz 0x0032ED42
    c.esi = 0x8379B4u;  // 0032ED3D mov esi, 0x8379B4
loc_0032ED42:
    c.eax = R32(0x95F8E0u);  // 0032ED42 mov eax, [0x0095F8E0]
    Push(c, c.esi);  // 0032ED47 push esi
    c.ecx = c.esp + 0x1Cu;  // 0032ED48 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0032ED4C push ecx
    c.edx = c.esp + 0x14u;  // 0032ED4D lea edx, [esp+0x14]
    Push(c, c.edx);  // 0032ED51 push edx
    Push(c, c.eax);  // 0032ED52 push eax
    CallAt(c, 0x000662C0, 0x0032ED58);  // 0032ED53 call 0x000662C0
    c.ebx = R32(c.esp + 0x1Cu);  // 0032ED58 mov ebx, [esp+0x1C]
    c.eax = 0x280u;  // 0032ED5C mov eax, 0x280
    c.eax = c.eax - c.ebx;  // 0032ED61 sub eax, ebx
    ua = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 0032ED65 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032ED69 fild [esp+0x20]
    if (int32_t(ua) < 0) {  // 0032ED6D jnl 0x0032ED75
        { uint32_t ea = (uint32_t)(0x83ECC0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032ED6F fadd [0x0083ECC0]
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0032ED75 fstp [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, kernel::G<double>(ea)); }  // 0032ED79 fld [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0032ED7D fmul [0x0083ECB0]
    CallAt(c, 0x001F0BF4, 0x0032ED88);  // 0032ED83 call 0x001F0BF4
    c.ecx = c.esp + 0x2Cu;  // 0032ED88 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0032ED8C push ecx
    W32(c.esp + 0x20u, c.eax);  // 0032ED8D mov [esp+0x20], eax
    CallAt(c, 0x0005DDB0, 0x0032ED96);  // 0032ED91 call 0x0005DDB0
    Push(c, 0x43F00000u);  // 0032ED96 push 0x43F00000
    Push(c, 0x44200000u);  // 0032ED9B push 0x44200000
    Push(c, 0x0u);  // 0032EDA0 push 0x00
    c.edx = c.esp + 0x3Cu;  // 0032EDA2 lea edx, [esp+0x3C]
    Push(c, 0x0u);  // 0032EDA6 push 0x00
    Push(c, c.edx);  // 0032EDA8 push edx
    CallAt(c, 0x0005DED0, 0x0032EDAE);  // 0032EDA9 call 0x0005DED0
    c.edi = c.edi << 24u;  // 0032EDAE shl edi, 0x18
    c.eax = c.esp + 0x44u;  // 0032EDB1 lea eax, [esp+0x44]
    Push(c, c.edi);  // 0032EDB5 push edi
    Push(c, c.eax);  // 0032EDB6 push eax
    CallAt(c, 0x0005DEB0, 0x0032EDBC);  // 0032EDB7 call 0x0005DEB0
    c.ecx = c.esp + 0x4Cu;  // 0032EDBC lea ecx, [esp+0x4C]
    Push(c, 0x43960000u);  // 0032EDC0 push 0x43960000
    Push(c, c.ecx);  // 0032EDC5 push ecx
    CallAt(c, 0x0005DF20, 0x0032EDCB);  // 0032EDC6 call 0x0005DF20
    Push(c, 0x0u);  // 0032EDCB push 0x00
    c.edx = c.esp + 0x58u;  // 0032EDCD lea edx, [esp+0x58]
    Push(c, 0x2u);  // 0032EDD1 push 0x02
    Push(c, c.edx);  // 0032EDD3 push edx
    CallAt(c, 0x0005DE40, 0x0032EDD9);  // 0032EDD4 call 0x0005DE40
    c.esp = c.esp + 0x44u;  // 0032EDD9 add esp, 0x44
    c.edi = 0x2u;  // 0032EDDC mov edi, 0x02
loc_0032EDE1:
    CallAt(c, 0x00064690, 0x0032EDE6);  // 0032EDE1 call 0x00064690
    Push(c, 0x3u);  // 0032EDE6 push 0x03
    CallAt(c, 0x0005E430, 0x0032EDED);  // 0032EDE8 call 0x0005E430
    c.eax = c.esp + 0x20u;  // 0032EDED lea eax, [esp+0x20]
    Push(c, c.eax);  // 0032EDF1 push eax
    CallAt(c, 0x0005E270, 0x0032EDF7);  // 0032EDF2 call 0x0005E270
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032EDF7 fild [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0032EDFB mov ecx, [esp+0x14]
    ua = c.ecx;
    c.eax = R32(0x95F8D4u);  // 0032EE01 mov eax, [0x0095F8D4]
    Push(c, c.esi);  // 0032EE06 push esi
    Push(c, 0x3F800000u);  // 0032EE07 push 0x3F800000
    Push(c, 0x3F800000u);  // 0032EE0C push 0x3F800000
    Push(c, 0xE0FFFFFFu);  // 0032EE11 push 0xE0FFFFFF
    Push(c, 0x0u);  // 0032EE16 push 0x00
    Push(c, 0x435C0000u);  // 0032EE18 push 0x435C0000
    if (int32_t(ua) < 0) {  // 0032EE1D jnl 0x0032EE25
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032EE1F fadd [0x0083EB2C]
    }
    FstpF(c, c.esp + 0x30u);  // 0032EE25 fstp [esp+0x30]
    c.edx = R32(c.esp + 0x30u);  // 0032EE29 mov edx, [esp+0x30]
    Push(c, c.edx);  // 0032EE2D push edx
    Push(c, c.eax);  // 0032EE2E push eax
    CallAt(c, 0x00066490, 0x0032EE34);  // 0032EE2F call 0x00066490
    c.esp = c.esp + 0x28u;  // 0032EE34 add esp, 0x28
    CallAt(c, 0x00064EC0, 0x0032EE3C);  // 0032EE37 call 0x00064EC0
    c.edi = c.edi - 1u;  // 0032EE3C dec edi
    if (c.edi != 0) goto loc_0032EDE1;  // 0032EE3D jnz 0x0032EDE1
    c.edi = Pop(c);  // 0032EE3F pop edi
    c.esi = Pop(c);  // 0032EE40 pop esi
    c.ebx = Pop(c);  // 0032EE41 pop ebx
    c.esp = c.esp + 0x74u;  // 0032EE42 add esp, 0x74
    return Ret(c);  // 0032EE45 ret
}
}  // namespace
DECOMP_FUNC(0032ED10) { decomp::SCR_DrawLaunchLoadingScreen(ctx); }

// ---- from a3_r10.cpp ----
// Small common, client, server and winding helpers in 0x2A0000-0x2F3FFF (batch r10),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r10.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CL_InitRef (002F10D0): Q3's CL_InitRef: the renderer's import table (0x22 words of client functions) passed to
// GetRefAPI (0x247980, version 14); an error when that fails, the 0x28 words of exports kept at 0x9284E8, and
// cl_paused set to 0x82E098
void CL_InitRef(X86Context& c) {
    c.esp = c.esp - 0x88u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    c.eax = c.esp + 0x8u;
    c.edx = 0xEu;
    W32(c.esp + 0x34u, 0x2BA5C0u);
    W32(c.esp + 0x38u, 0x2B1DC0u);
    W32(c.esp + 0x3Cu, 0x2AAAC0u);
    W32(c.esp + 0x40u, 0x2AAAA0u);
    W32(c.esp + 0x44u, 0x2C63A0u);
    W32(c.esp + 0x8u, 0x2AB760u);
    W32(c.esp + 0xCu, 0x2938F0u);
    W32(c.esp + 0x10u, 0x2B3250u);
    W32(c.esp + 0x14u, c.edi);
    W32(c.esp + 0x18u, c.edi);
    W32(c.esp + 0x1Cu, c.edi);
    W32(c.esp + 0x20u, c.edi);
    W32(c.esp + 0x24u, c.edi);
    W32(c.esp + 0x54u, 0x2A1FD0u);
    W32(c.esp + 0x58u, 0x297A30u);
    W32(c.esp + 0x60u, 0x2979F0u);
    W32(c.esp + 0x5Cu, 0x2A1FB0u);
    W32(c.esp + 0x68u, 0x29D4A0u);
    W32(c.esp + 0x6Cu, 0x2A1B30u);
    W32(c.esp + 0x70u, 0x297D70u);
    W32(c.esp + 0x74u, 0x297AF0u);
    W32(c.esp + 0x78u, 0x297A60u);
    W32(c.esp + 0x7Cu, 0x2AAC90u);
    W32(c.esp + 0x28u, 0x29C2D0u);
    W32(c.esp + 0x2Cu, 0x299710u);
    W32(c.esp + 0x30u, 0x29E6E0u);
    W32(c.esp + 0x48u, 0x29C4F0u);
    W32(c.esp + 0x4Cu, 0x29E700u);
    W32(c.esp + 0x80u, 0x2AB710u);
    W32(c.esp + 0x84u, 0x27F8E0u);
    W32(c.esp + 0x88u, 0x2AB470u);
    W32(c.esp + 0x8Cu, 0x2BB7C0u);
    CallAt(c, 0x00247980, 0x002F11E0);
    if (c.eax == c.edi) {
        Push(c, 0x834438u);
        Push(c, c.edi);
        CallAt(c, 0x002938F0, 0x002F11EF);
        c.esp = c.esp + 0x8u;
    }
    Push(c, 0x1u);
    c.esi = c.eax;
    Push(c, 0x82E098u);
    c.ecx = 0x28u;
    c.edi = 0x9284E8u;
    Push(c, 0x82CA00u);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x0029C030, 0x002F1211);
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x88u;
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// CL_SceneFX_f (002AFCB0): the SceneFX command: the scene's effect value (+0x1A0 of 0x95F4F8) toggled between 0 and
// 500 with no argument or -1, set to 500 with 1, or to the number given
static void CL_SceneFX_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);  // 002AFCB0 push ecx
    c.eax = R32(0x934248u);  // 002AFCB1 mov eax, [0x00934248]
    ua = c.eax; ub = 0x1u;
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_002AFD34;  // 002AFCB9 jle 0x002AFD34
    c.eax = 0x82DFEBu;  // 002AFCBB mov eax, 0x82DFEB
    if (ua > ub) {  // 002AFCC0 jbe 0x002AFCC7
        c.eax = R32(0x92DF94u);  // 002AFCC2 mov eax, [0x0092DF94]
    }
    Push(c, c.esi);  // 002AFCC7 push esi
    c.esi = R32(0x95F4F8u);  // 002AFCC8 mov esi, [0x0095F4F8]
    Push(c, c.eax);  // 002AFCCE push eax
    CallAt(c, 0x001EF056, 0x002AFCD4);  // 002AFCCF call 0x001EF056
    FstpF(c, c.esp + 0x8u);  // 002AFCD4 fstp [esp+0x08]
    x87_push(c, double(F(0x83EB34u)));  // 002AFCD8 fld [0x0083EB34]
    c.esp = c.esp + 0x4u;  // 002AFCDE add esp, 0x04
    x87_push(c, double(F(c.esp + 0x4u)));  // 002AFCE1 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002AFCE5 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002AFCE7 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002AFCE9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002AFCED jp 0x002AFD0E
        LoadSS(c, 1, R32(c.esi + 0x1A0u));  // 002AFCEF movss xmm1, dword ptr [esi+0x1A0]
        c.xmm[0] = X86Xmm{};  // 002AFCF7 xorps xmm0, xmm0
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002AFCFD lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002AFD21;  // 002AFD01 jnp 0x002AFD21
        W32(c.esi + 0x1A0u, c.xmm[0].u[0]);  // 002AFD03 movss [esi+0x1A0], xmm0
        c.esi = Pop(c);  // 002AFD0B pop esi
        c.ecx = Pop(c);  // 002AFD0C pop ecx
        return Ret(c);  // 002AFD0D ret
    }
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002AFD0E movss xmm0, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002AFD1B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002AFD29;  // 002AFD1F jp 0x002AFD29
loc_002AFD21:
    LoadSS(c, 0, R32(0x83EBECu));  // 002AFD21 movss xmm0, dword ptr [0x0083EBEC]
loc_002AFD29:
    W32(c.esi + 0x1A0u, c.xmm[0].u[0]);  // 002AFD29 movss [esi+0x1A0], xmm0
    c.esi = Pop(c);  // 002AFD31 pop esi
    c.ecx = Pop(c);  // 002AFD32 pop ecx
    return Ret(c);  // 002AFD33 ret
loc_002AFD34:
    c.ecx = R32(0x95F4F8u);  // 002AFD34 mov ecx, [0x0095F4F8]
    LoadSS(c, 1, R32(c.ecx + 0x1A0u));  // 002AFD3A movss xmm1, dword ptr [ecx+0x1A0]
    c.xmm[0] = X86Xmm{};  // 002AFD42 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002AFD48 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002AFD4C jp 0x002AFD56
        LoadSS(c, 0, R32(0x83EBECu));  // 002AFD4E movss xmm0, dword ptr [0x0083EBEC]
    }
    W32(c.ecx + 0x1A0u, c.xmm[0].u[0]);  // 002AFD56 movss [ecx+0x1A0], xmm0
    c.ecx = Pop(c);  // 002AFD5E pop ecx
    return Ret(c);  // 002AFD5F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFCB0) { decomp::exact::CL_SceneFX_f(ctx); }
DECOMP_FUNC(002F10D0) { decomp::CL_InitRef(ctx); }

// ---- from a3_r11.cpp ----
// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
namespace decomp {
namespace {

using namespace decomp::regs;

// Live_EmptyUnused_220D90 (00220D90)
void Live_EmptyUnused_220D90(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220DA0 (00220DA0)
void Live_EmptyUnused_220DA0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220DB0 (00220DB0)
void Live_EmptyUnused_220DB0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220F20 (00220F20)
void Live_EmptyUnused_220F20(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220F30 (00220F30)
void Live_EmptyUnused_220F30(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220F60 (00220F60)
void Live_EmptyUnused_220F60(X86Context& c) {
    return Ret(c);
}

// Pad_EmptyUnused_221170 (00221170)
void Pad_EmptyUnused_221170(X86Context& c) {
    return Ret(c);
}

// Pad_EmptyUnused_221180 (00221180)
void Pad_EmptyUnused_221180(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_2211A0 (002211A0)
void Live_EmptyUnused_2211A0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_2211C0 (002211C0)
void Live_EmptyUnused_2211C0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_2211D0 (002211D0)
void Live_EmptyUnused_2211D0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_2211F0 (002211F0)
void Live_EmptyUnused_2211F0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_221210 (00221210)
void Live_EmptyUnused_221210(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_221220 (00221220)
void Live_EmptyUnused_221220(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_221280 (00221280)
void Live_EmptyUnused_221280(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_222140 (00222140)
void Live_EmptyUnused_222140(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB550 (002AB550)
void CL_EmptyUnused_2AB550(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB700 (002AB700)
void CL_EmptyUnused_2AB700(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB790 (002AB790)
void CL_EmptyUnused_2AB790(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2ABAD0 (002ABAD0)
void CL_EmptyUnused_2ABAD0(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2ABAE0 (002ABAE0)
void CL_EmptyUnused_2ABAE0(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00220D90) { decomp::Live_EmptyUnused_220D90(ctx); }
DECOMP_FUNC(00220DA0) { decomp::Live_EmptyUnused_220DA0(ctx); }
DECOMP_FUNC(00220DB0) { decomp::Live_EmptyUnused_220DB0(ctx); }
DECOMP_FUNC(00220F20) { decomp::Live_EmptyUnused_220F20(ctx); }
DECOMP_FUNC(00220F30) { decomp::Live_EmptyUnused_220F30(ctx); }
DECOMP_FUNC(00220F60) { decomp::Live_EmptyUnused_220F60(ctx); }
DECOMP_FUNC(00221170) { decomp::Pad_EmptyUnused_221170(ctx); }
DECOMP_FUNC(00221180) { decomp::Pad_EmptyUnused_221180(ctx); }
DECOMP_FUNC(002211A0) { decomp::Live_EmptyUnused_2211A0(ctx); }
DECOMP_FUNC(002211C0) { decomp::Live_EmptyUnused_2211C0(ctx); }
DECOMP_FUNC(002211D0) { decomp::Live_EmptyUnused_2211D0(ctx); }
DECOMP_FUNC(002211F0) { decomp::Live_EmptyUnused_2211F0(ctx); }
DECOMP_FUNC(00221210) { decomp::Live_EmptyUnused_221210(ctx); }
DECOMP_FUNC(00221220) { decomp::Live_EmptyUnused_221220(ctx); }
DECOMP_FUNC(00221280) { decomp::Live_EmptyUnused_221280(ctx); }
DECOMP_FUNC(00222140) { decomp::Live_EmptyUnused_222140(ctx); }
namespace decomp::exact {
// CL_EmptyUnused_2AB3A0 (002AB3A0)
static void CL_EmptyUnused_2AB3A0(X86Context& c) {
    return Ret(c);  // 002AB3A0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB3A0) { decomp::exact::CL_EmptyUnused_2AB3A0(ctx); }
namespace decomp::exact {
// CL_EmptyUnused_2AB3D0 (002AB3D0)
static void CL_EmptyUnused_2AB3D0(X86Context& c) {
    return Ret(c);  // 002AB3D0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB3D0) { decomp::exact::CL_EmptyUnused_2AB3D0(ctx); }
namespace decomp::exact {
// CL_EmptyUnused_2AB3E0 (002AB3E0)
static void CL_EmptyUnused_2AB3E0(X86Context& c) {
    return Ret(c);  // 002AB3E0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB3E0) { decomp::exact::CL_EmptyUnused_2AB3E0(ctx); }
namespace decomp::exact {
// CL_EmptyUnused_2AB540 (002AB540)
static void CL_EmptyUnused_2AB540(X86Context& c) {
    return Ret(c);  // 002AB540 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB540) { decomp::exact::CL_EmptyUnused_2AB540(ctx); }
DECOMP_FUNC(002AB550) { decomp::CL_EmptyUnused_2AB550(ctx); }
DECOMP_FUNC(002AB700) { decomp::CL_EmptyUnused_2AB700(ctx); }
DECOMP_FUNC(002AB790) { decomp::CL_EmptyUnused_2AB790(ctx); }
DECOMP_FUNC(002ABAD0) { decomp::CL_EmptyUnused_2ABAD0(ctx); }
DECOMP_FUNC(002ABAE0) { decomp::CL_EmptyUnused_2ABAE0(ctx); }

// ---- from a3_r12.cpp ----
// Run-on parts and small renderer, client game, stream, effects command, network and server functions (batch r12),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r12.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// SCR_InitLoadingSpinner (002982D0): the four loading spinner images (0x1080-byte DDS copies from 0x8D5B38 on,
// aligned allocations) loaded as spinner_a..d into the 8 icon frames a a a b c d c b
void SCR_InitLoadingSpinner(X86Context& c) {
    c.esp = c.esp - 0x28u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x30000u);
    Push(c, 0x80u);
    Push(c, 0x1080u);
    CallAt(c, 0x00093950, 0x002982EB);
    Push(c, 0x30000u);
    c.ebx = c.eax;
    Push(c, 0x80u);
    c.ecx = 0x420u;
    c.esi = 0x8D5B38u;
    c.edi = c.ebx;
    Push(c, 0x1080u);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x00093950, 0x0029830F);
    Push(c, 0x30000u);
    c.ebp = c.eax;
    Push(c, 0x80u);
    c.ecx = 0x420u;
    c.esi = 0x8D6BB8u;
    c.edi = c.ebp;
    Push(c, 0x1080u);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x00093950, 0x00298333);
    Push(c, 0x30000u);
    c.edi = c.eax;
    Push(c, 0x80u);
    c.ecx = 0x420u;
    c.esi = 0x8D7C38u;
    Push(c, 0x1080u);
    W32(c.esp + 0x40u, c.eax);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x00093950, 0x00298359);
    c.edi = c.eax;
    c.esp = c.esp + 0x30u;
    c.ecx = 0x420u;
    c.esi = 0x8D8CB8u;
    x86_rep_movs(c, kernel::g_base, 4);
    Push(c, 0x8377A4u);
    c.ecx = c.esp + 0x1Cu;
    W32(c.esp + 0x18u, c.eax);
    CallAt(c, 0x00011060, 0x0029837C);
    Push(c, 0x1080u);
    Push(c, c.ebx);
    c.eax = c.esp + 0x20u;
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x000635A0, 0x0029838E);
    c.esp = c.esp + 0x10u;
    Push(c, 0x837798u);
    c.ecx = c.esp + 0x1Cu;
    W32(0x95F5E4u, c.eax);
    W32(0x95F5E8u, c.eax);
    W32(0x95F5ECu, c.eax);
    CallAt(c, 0x00011060, 0x002983AE);
    Push(c, 0x1080u);
    Push(c, c.ebp);
    c.ecx = c.esp + 0x20u;
    Push(c, 0x0u);
    Push(c, c.ecx);
    CallAt(c, 0x000635A0, 0x002983C0);
    c.esp = c.esp + 0x10u;
    Push(c, 0x83778Cu);
    c.ecx = c.esp + 0x1Cu;
    W32(0x95F5F0u, c.eax);
    CallAt(c, 0x00011060, 0x002983D6);
    c.edx = R32(c.esp + 0x10u);
    Push(c, 0x1080u);
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x000635A0, 0x002983EC);
    c.esp = c.esp + 0x10u;
    Push(c, 0x837780u);
    c.ecx = c.esp + 0x1Cu;
    W32(0x95F5F4u, c.eax);
    CallAt(c, 0x00011060, 0x00298402);
    Push(c, 0x1080u);
    c.ecx = R32(c.esp + 0x18u);
    Push(c, c.ecx);
    c.edx = c.esp + 0x20u;
    Push(c, 0x0u);
    Push(c, c.edx);
    CallAt(c, 0x000635A0, 0x00298418);
    c.ecx = R32(0x95F5F0u);
    c.esp = c.esp + 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(0x95F5F8u, c.eax);
    c.eax = R32(0x95F5F4u);
    c.ebp = Pop(c);
    W32(0x95F5FCu, c.eax);
    W32(0x95F600u, c.ecx);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x28u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002982D0) { decomp::SCR_InitLoadingSpinner(ctx); }

// ---- from a3_r13.cpp ----
// AI path and sight, spawn, vehicle, math, file and console functions (batch r13),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r13.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Live_SetPlayerStateFlag (00221920): a state flag (ebx) set or cleared (the byte argument) in a local player's word
// (+0x6C of the player ecx, player 0 when +0x4470 is 1) of the session (esi); when it changed, sent to the online
// service (0xD3EE3 with the session handle +0x14 and +0x4410/+0x4414), and for flag 0x10 the matching notification
// (0xD4ACA, 3, set or not) (ret 4) (in: ESI, EAX, EBX)
void Live_SetPlayerStateFlag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(c.esi + 0x4470u) == 0x1u) {
        c.ecx = 0u;
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));
    ua = (c.eax & 0xFF);
    Push(c, c.edi);
    if (ua != 0) {
        c.eax = c.ecx;
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
        c.edx = c.eax + c.esi * 1 + 0x6Cu;
        c.eax = R32(c.edx);
        c.edi = c.eax;
        c.edi = c.edi & c.ebx;
        if (c.edi == c.ebx) goto loc_002219D0;
        Push(c, 0x0u);
        c.eax = c.eax | c.ebx;
        Push(c, 0x0u);
        W32(c.edx, c.eax);
        c.edx = R32(c.esi + 0x4414u);
        Push(c, c.edx);
        c.edx = R32(c.esi + 0x4410u);
        Push(c, c.edx);
        Push(c, c.eax);
        c.eax = R32(c.esi + 0x14u);
        Push(c, c.ecx);
        Push(c, c.eax);
        CallAt(c, 0x000D3EE3, 0x0022196F);
        if (((c.ebx & 0xFF) & 0x10u) == 0) goto loc_002219D0;
        c.ecx = R32(c.esi + 0x14u);
        Push(c, 0x1u);
        Push(c, 0x3u);
        Push(c, c.ecx);
        CallAt(c, 0x000D4ACA, 0x00221981);
        c.edi = Pop(c);
        return Ret(c, 0x4);
    }
    c.edx = c.ecx;
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0xFE8u));
    c.edi = R32(c.edx + c.esi * 1 + 0x6Cu);
    ua = c.ebx; ub = c.edi;
    c.edx = c.edx + c.esi * 1 + 0x6Cu;
    if ((ua & ub) == 0) goto loc_002219D0;
    Push(c, 0x0u);
    c.eax = c.ebx;
    c.eax = ~c.eax;
    c.eax = c.eax & c.edi;
    Push(c, 0x0u);
    W32(c.edx, c.eax);
    c.edx = R32(c.esi + 0x4414u);
    Push(c, c.edx);
    c.edx = R32(c.esi + 0x4410u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esi + 0x14u);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000D3EE3, 0x002219BE);
    if (((c.ebx & 0xFF) & 0x10u) == 0) goto loc_002219D0;
    c.ecx = R32(c.esi + 0x14u);
    Push(c, 0x0u);
    Push(c, 0x3u);
    Push(c, c.ecx);
    CallAt(c, 0x000D4ACA, 0x002219D0);
loc_002219D0:
    c.edi = Pop(c);
    return Ret(c, 0x4);
}

// Console_Key (002F2930): Q3's Console_Key, cut down: ctrl-L (L with a modifier, 0x934750) adds "clear" to the
// command buffer; enter (0x0D, 0xBF) adds the edit line as a command (a backslash put in front unless the client is
// in state 2, a leading slash or backslash dropped), clears the field and updates the screen when disconnected
// (0x2F1E60); tab, 0xA3, 0xA4, 0xCD and 0xCE do nothing, nor 0xA5 and 0xA6 with a modifier; other keys go to the
// edit field (0x2C78D0) (in: EAX)
void Console_Key(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x100u;
    if (c.eax == 0x6Cu) {
        if ((uint32_t(R8(0x934750u)) & 0x3u) == 0) goto loc_002F29B1;
        c.eax = 0x83457Cu;
        CallAt(c, 0x002AABB0, 0x002F294E);
        c.esp = c.esp + 0x100u;
        return Ret(c);
    }
    if (c.eax == 0xDu) goto loc_002F29C6;
    if (c.eax == 0xBFu) goto loc_002F29C6;
    if (c.eax == 0x9u) goto loc_002F2AC6;
    if (c.eax == 0xA4u) goto loc_002F2AC6;
    if (c.eax == 0xA3u) goto loc_002F2AC6;
    if (c.eax == 0xCEu) goto loc_002F2AC6;
    if (c.eax == 0xCDu) goto loc_002F2AC6;
    if (c.eax != 0xA5u) {
        if (c.eax != 0xA6u) goto loc_002F29B1;
    }
    if ((uint32_t(R8(0x934750u)) & 0x3u) != 0) goto loc_002F2AC6;
loc_002F29B1:
    Push(c, c.eax);
    c.eax = 0x92E830u;
    CallAt(c, 0x002C78D0, 0x002F29BC);
    c.esp = c.esp + 0x4u;
    c.esp = c.esp + 0x100u;
    return Ret(c);
loc_002F29C6:
    c.eax = R32(0x92BDF0u);
    Push(c, c.esi);
    ua = c.eax; ub = 0x2u;
    SetLow8(c.eax, uint32_t(R8(0x92E84Cu)));
    Push(c, c.edi);
    c.esi = 0x100u;
    if (ua == ub) goto loc_002F2A2B;
    if ((c.eax & 0xFF) == 0x5Cu) goto loc_002F2A7A;
    if ((c.eax & 0xFF) == 0x2Fu) goto loc_002F2A2B;
    Push(c, 0xFFu);
    c.eax = c.esp + 0xCu;
    Push(c, 0x92E84Cu);
    Push(c, c.eax);
    CallAt(c, 0x001EED80, 0x002F29FC);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    Push(c, 0x834578u);
    c.edi = 0x92E84Cu;
    W8(c.esp + 0x11Bu, uint8_t(0x0u));
    CallAt(c, 0x002A9460, 0x002F2A18);
    c.eax = R32(0x92E830u);
    c.esp = c.esp + 0x14u;
    c.eax = c.eax + 1u;
    W32(0x92E830u, c.eax);
    SetLow8(c.eax, uint32_t(R8(0x92E84Cu)));
loc_002F2A2B:
    if ((c.eax & 0xFF) == 0x5Cu) goto loc_002F2A7A;
    if ((c.eax & 0xFF) == 0x2Fu) goto loc_002F2A7A;
    Push(c, 0x4u);
    Push(c, 0x82AC38u);
    Push(c, 0x92E84Cu);
    CallAt(c, 0x001F1486, 0x002F2A44);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002F2A6A;
    Push(c, 0x4u);
    Push(c, 0x834570u);
    Push(c, 0x92E84Cu);
    CallAt(c, 0x001F1486, 0x002F2A5C);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002F2A6A;
    c.eax = 0x92E84Cu;
    goto loc_002F2A7F;
loc_002F2A6A:
    SetLow8(c.eax, uint32_t(R8(0x92E84Cu)));
    if ((c.eax & 0xFF) == 0) goto loc_002F2AC4;
    c.eax = 0x92E84Cu;
    goto loc_002F2A7F;
loc_002F2A7A:
    c.eax = 0x92E84Du;
loc_002F2A7F:
    CallAt(c, 0x002AABB0, 0x002F2A84);
    c.eax = 0x82D288u;
    CallAt(c, 0x002AABB0, 0x002F2A8E);
    c.eax = 0u;
    c.ecx = 0x40u;
    c.edi = 0x92E84Cu;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(0x92E830u, c.eax);
    W32(0x92E834u, c.eax);
    c.eax = R32(0x92BDF0u);
    ua = c.eax;
    W32(0x92E838u, c.esi);
    W32(0x92E848u, 0x1u);
    if (ua != 0) goto loc_002F2AC4;
    CallAt(c, 0x002F1E60, 0x002F2AC4);
loc_002F2AC4:
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_002F2AC6:
    c.esp = c.esp + 0x100u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00221920) { decomp::Live_SetPlayerStateFlag(ctx); }
DECOMP_FUNC(002F2930) { decomp::Console_Key(ctx); }

// ---- from a3_r14.cpp ----
// Renderer, stream, file system, effects, sound bank and client functions with loops (batch r14),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r14.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Field_CharEvent (002C77D0): Q3's Field_CharEvent for the field (eax) and character (ebx): ctrl-v nothing, ctrl-c
// clears, backspace, ctrl-a and ctrl-e move, printable characters inserted or overstruck (0x92858C), 255 at most
// (in: EAX, ECX, EBX)
void Field_CharEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.eax;
    Push(c, c.edi);
    c.edi = c.esi + 0x1Cu;
    c.eax = c.edi;
    c.edx = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_002C77E0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C77E0;
    c.eax = c.eax - c.edx;
    ua = c.ebx; ub = 0x16u;
    c.ebp = c.eax;
    if (ua == ub) goto loc_002C78C4;
    if (c.ebx == 0x3u) {
        c.eax = 0u;
        c.ecx = 0x40u;
        x86_rep_stos(c, kernel::g_base, 4);
        W32(c.esi, c.eax);
        W32(c.esi + 0x4u, c.eax);
        W32(c.esi + 0x8u, 0x100u);
        CallAt(c, 0x002C1E00, 0x002C7813);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (c.ebx == 0x8u) {
        c.eax = R32(c.esi);
        if (int32_t(c.eax) <= 0) goto loc_002C78C4;
        c.ebp = c.ebp - c.eax;
        c.ebp = c.ebp + 1u;
        Push(c, c.ebp);
        c.ecx = c.eax + c.esi * 1 + 0x1Cu;
        Push(c, c.ecx);
        c.edx = c.eax + c.esi * 1 + 0x1Bu;
        Push(c, c.edx);
        CallAt(c, 0x001EF0C0, 0x002C7839);
        c.eax = R32(c.esi);
        c.esp = c.esp + 0xCu;
        c.eax = c.eax - 1u;
        W32(c.esi, c.eax);
        CallAt(c, 0x002C1E00, 0x002C7846);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (c.ebx == 0x1u) {
        c.edi = Pop(c);
        W32(c.esi, 0x0u);
        W32(c.esi + 0x4u, 0x0u);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (c.ebx == 0x5u) {
        W32(c.esi, c.ebp);
        CallAt(c, 0x002C1E00, 0x002C786C);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (int32_t(c.ebx) < int32_t(0x20u)) goto loc_002C78C9;
    c.eax = R32(0x92858Cu);
    if (c.eax != 0) {
        c.eax = R32(c.esi);
        if (c.eax == 0xFFu) goto loc_002C78C9;
        W8(c.eax + c.esi * 1 + 0x1Cu, uint8_t((c.ebx & 0xFF)));
        goto loc_002C78B5;
    }
    if (c.ebp == 0xFFu) goto loc_002C78C9;
    c.eax = R32(c.esi);
    c.ecx = c.ebp;
    c.ecx = c.ecx - c.eax;
    c.ecx = c.ecx + 1u;
    Push(c, c.ecx);
    c.edx = c.eax + c.esi * 1 + 0x1Cu;
    Push(c, c.edx);
    c.eax = c.eax + c.esi * 1 + 0x1Du;
    Push(c, c.eax);
    CallAt(c, 0x001EF0C0, 0x002C78AC);
    c.ecx = R32(c.esi);
    c.esp = c.esp + 0xCu;
    W8(c.ecx + c.esi * 1 + 0x1Cu, uint8_t((c.ebx & 0xFF)));
loc_002C78B5:
    c.eax = R32(c.esi);
    c.eax = c.eax + 1u;
    c.ebp = c.ebp + 1u;
    ua = c.eax; ub = c.ebp;
    W32(c.esi, c.eax);
    if (ua != ub) goto loc_002C78C4;
    W8(c.eax + c.esi * 1 + 0x1Cu, uint8_t(0x0u));
loc_002C78C4:
    CallAt(c, 0x002C1E00, 0x002C78C9);
loc_002C78C9:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// CL_ClearState (002CD020): Q3's CL_ClearState: every sound and channel stopped, every set config string emptied, cl
// and clc cleared
void CL_ClearState(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(0x95F4C4u);
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x002C8D60, 0x002CD02F);
    c.eax = R32(0x95F4C4u);
    Push(c, c.eax);
    CallAt(c, 0x002C8C20, 0x002CD03A);
    c.esi = 0x9606B8u;
loc_002CD040:
    if (R32(c.esi) != 0x0u) {
        Push(c, 0x0u);
        c.ecx = c.esp + 0x10u;
        CallAt(c, 0x0011D5D0, 0x002CD050);
        Push(c, c.eax);
        c.ecx = c.esi;
        CallAt(c, 0x0011D600, 0x002CD058);
        c.ecx = c.esp + 0xCu;
        CallAt(c, 0x0011D640, 0x002CD061);
    }
    c.esi = c.esi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x9616B8u)) goto loc_002CD040;
    c.eax = 0u;
    c.ecx = 0x9B0u;
    c.edi = 0x960160u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.ecx = 0x1212u;
    c.edi = 0x92F5F0u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// CL_StartHunkUsers (002F0A50): Q3's CL_StartHunkUsers while the client runs: cl_xmodelcheck, the renderer once
// (cls.rendererStarted) and the front-end zone once (0x92BE88)
void CL_StartHunkUsers(X86Context& c) {
    uint32_t ua = 0;
    goto loc_002F0A50;
loc_002F06B0:
    Push(c, c.ecx);
    c.ecx = R32(0x95F638u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x18u);
    if (c.esi == 0) {
        c.eax = 0u;
        goto loc_002F06F2;
    }
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    c.ebx = c.esi + 0x8u;
    W32(c.esp + 0xCu, 0x833F7Cu);
    CallAt(c, 0x000249A0, 0x002F06D9);
    if (c.eax != 0) {
        c.eax = R32(c.eax);
        if (c.eax >= R32(c.esi + 0x10u)) {
            c.eax = 0u;
        }
        c.ecx = R32(c.esi + 0x14u);
        c.eax = R32(c.ecx + c.eax * 4);
    }
    c.ecx = R32(0x95F638u);
loc_002F06F2:
    ua = c.eax;
    W32(0x95F4F0u, c.eax);
    if (ua == 0) goto loc_002F073F;
    c.edx = R32(c.eax + 0x28u);
    if (c.edx == 0xFFFFFFFFu) goto loc_002F071A;
    c.edx = R32(c.ecx + c.edx * 4 + 0x38u);
    if (c.edx == 0) goto loc_002F071A;
    c.ebx = R32(c.edx + 0xDCu);
    SetLow8(c.edx, (c.ebx == 0) ? 1u : 0u);
    if ((c.edx & 0xFF) != 0) goto loc_002F073F;
loc_002F071A:
    SetLow8(c.edx, uint32_t(R8(0x95EE01u)));
    if ((c.edx & 0xFF) != 0) goto loc_002F073F;
    c.esi = R32(0x8D9D38u);
    c.xmm[0] = X86Xmm{};
    c.esi = c.esi + 1u;
    Push(c, c.eax);
    W32(c.eax + 0x34u, c.xmm[0].u[0]);
    W32(0x8D9D38u, c.esi);
    CallAt(c, 0x00292D70, 0x002F073F);
loc_002F073F:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_002F0A50:
    c.eax = R32(0x947704u);
    if (c.eax == 0) goto loc_002F0AAC;
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002F0AAC;
    Push(c, 0x21u);
    Push(c, 0x82E098u);
    Push(c, 0x834458u);
    CallAt(c, 0x0029C2D0, 0x002F0A71);
    c.eax = R32(c.eax + 0x20u);
    W32(0x8DB11Cu, c.eax);
    c.eax = R32(0x92BE80u);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        W32(0x92BE80u, 0x1u);
        CallAt(c, 0x002D5650, 0x002F0A94);
    }
    c.eax = R32(0x92BE88u);
    if (c.eax != 0) goto loc_002F0AAC;
    W32(0x92BE88u, 0x1u);
    goto loc_002F06B0;
loc_002F0AAC:
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002C77D0) { decomp::Field_CharEvent(ctx); }
DECOMP_FUNC(002CD020) { decomp::CL_ClearState(ctx); }
DECOMP_FUNC(002F0A50) { decomp::CL_StartHunkUsers(ctx); }

// ---- from a3_r7.cpp ----
// Small actor, game and online helpers in 0x200000-0x22FFFF (batch r7),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r7.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Live_LaunchMultiplayer (00222820): the session record (0x8DD130, 0x27 words) cleared and filled from the argument
// (0x55 bytes), marked set (0x8DD1CE), the player's address (+0x34 of the player record) copied in twice, converted
// (0x1E7911) and the command load_mp_exe run (ret 4) (in: ECX)
void Live_LaunchMultiplayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    c.ebp = c.ecx;
    Push(c, c.edi);
    c.eax = 0u;
    c.ecx = 0x27u;
    c.edi = 0x8DD130u;
    x86_rep_stos(c, kernel::g_base, 4);
    W8(0x8DD1CEu, uint8_t(0x1u));
    c.ecx = 0x15u;
    c.edi = 0x8DD130u;
    x86_rep_movs(c, kernel::g_base, 4);
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }
    ua = R32(c.ebp + 0x4470u); ub = 0x1u;
    c.eax = R32(c.ebp + 0x44D0u);
    if (ua == ub) {
        c.eax = 0u;
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
    c.eax = c.eax + c.ebp * 1 + 0x34u;
    c.ecx = R32(c.eax);
    W32(0x8DD188u, c.ecx);
    c.edx = R32(c.eax + 0x4u);
    W32(0x8DD18Cu, c.edx);
    c.eax = R32(c.eax + 0x8u);
    Push(c, 0x8DD194u);
    W32(0x8DD190u, c.eax);
    CallAt(c, 0x001E7911, 0x0022288A);
    ua = R32(c.ebp + 0x4470u); ub = 0x1u;
    c.eax = R32(c.ebp + 0x44D0u);
    if (ua == ub) {
        c.eax = 0u;
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
    c.ecx = c.eax + c.ebp * 1 + 0x34u;
    c.eax = R32(0x8DCF18u);
    c.edx = c.eax + c.eax * 2;
    c.eax = c.edx * 4 + 0x8DD19Cu;
    c.edx = R32(c.ecx);
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.edx);
    c.ecx = R32(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.ecx);
    c.eax = 0x82C51Cu;
    CallAt(c, 0x002B1EB0, 0x002228CE);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00222820) { decomp::Live_LaunchMultiplayer(ctx); }

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CL_SetGlobal92BDF8 (002AB900): 0x92BDF8 set to 1
void CL_SetGlobal92BDF8(X86Context& c) {
    W32(0x92BDF8u, 0x1u);
    return Ret(c);
}

// CL_SetGlobal92BDFC (002AB910): 0x92BDFC set to 1
void CL_SetGlobal92BDFC(X86Context& c) {
    W32(0x92BDFCu, 0x1u);
    return Ret(c);
}

// Key_SetOverstrikeMode (002ABAA0): the key overstrike mode (0x92858C) set from eax (in: EAX)
void Key_SetOverstrikeMode(X86Context& c) {
    W32(0x92858Cu, c.eax);
    return Ret(c);
}

// Key_GetOverstrikeMode (002ABAB0): the key overstrike mode (0x92858C)
void Key_GetOverstrikeMode(X86Context& c) {
    c.eax = R32(0x92858Cu);
    return Ret(c);
}

// CL_ReturnZero_2ABAC0 (002ABAC0): returns 0
void CL_ReturnZero_2ABAC0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// IN_ClearKeyButtons (002ABAF0): the key buttons (0xB4 words at 0x933EE8) cleared
void IN_ClearKeyButtons(X86Context& c) {
    Push(c, c.edi);
    c.ecx = 0xB4u;
    c.eax = 0u;
    c.edi = 0x933EE8u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    return Ret(c);
}

// CL_SetGlobal961770 (002AC490): eax stored at 0x961770 (in: EAX)
void CL_SetGlobal961770(X86Context& c) {
    W32(0x961770u, c.eax);
    return Ret(c);
}

// CL_GetGlobal9622AC (002AC620): the word at 0x9622AC
void CL_GetGlobal9622AC(X86Context& c) {
    c.eax = R32(0x9622ACu);
    return Ret(c);
}

// CL_CopyGameState28_2AC680 (002AC680): the 0x28 words at 0x92BEB8 copied to eax (in: EAX)
void CL_CopyGameState28_2AC680(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.ecx = 0x28u;
    c.esi = 0x92BEB8u;
    c.edi = c.eax;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_ReturnOne_2AC7D0 (002AC7D0): returns 1
void CL_ReturnOne_2AC7D0(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// CL_GetTable928368 (002ACB70): the word at 0x928368 + eax*4 (in: EAX)
void CL_GetTable928368(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x928368u);
    return Ret(c);
}

// CL_GetTable935128 (002ACB80): the word at 0x935128 + eax*4 (in: EAX)
void CL_GetTable935128(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x935128u);
    return Ret(c);
}

// CL_GetTable935338 (002ACBA0): the word at 0x935338 + eax*4 (in: EAX)
void CL_GetTable935338(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x935338u);
    return Ret(c);
}

// CL_GetGlobal929B14 (002ACBB0): the word at 0x929B14
void CL_GetGlobal929B14(X86Context& c) {
    c.eax = R32(0x929B14u);
    return Ret(c);
}

// CL_GetGlobal92F5EC (002ACBD0): the word at 0x92F5EC
void CL_GetGlobal92F5EC(X86Context& c) {
    c.eax = R32(0x92F5ECu);
    return Ret(c);
}

// CL_GetGlobal95F4D4 (002ACBE0): the word at 0x95F4D4
void CL_GetGlobal95F4D4(X86Context& c) {
    c.eax = R32(0x95F4D4u);
    return Ret(c);
}

// CL_GetFirstWord_2ACBF0 (002ACBF0): the word at eax (in: EAX)
void CL_GetFirstWord_2ACBF0(X86Context& c) {
    c.eax = R32(c.eax);
    return Ret(c);
}

// CL_GetTable8D237C (002AD420): the word at 0x8D237C + eax*4 (in: EAX)
void CL_GetTable8D237C(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x8D237Cu);
    return Ret(c);
}

// CL_Disconnected (002D5780): when 0x947704 is on, the cvar 0x835238 set to 0x82E058, the client state cleared
// (CL_ClearState) and 0x92BDF0 cleared
void CL_Disconnected(X86Context& c) {
    c.eax = R32(0x947704u);
    if (c.eax == 0) goto loc_002D57B3;
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002D57B3;
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x835238u);
    CallAt(c, 0x0029C030, 0x002D57A1);
    c.esp = c.esp + 0xCu;
    CallAt(c, 0x002CD020, 0x002D57A9);
    W32(0x92BDF0u, 0x0u);
loc_002D57B3:
    return Ret(c);
}

// CL_SendCommands (002D5870): when connected (0x92BDF0 2) and not paused, new commands made (CL_CreateNewCommands)
// and, unless the state became 3 or 4, a packet written (CL_WritePacket)
void CL_SendCommands(X86Context& c) {
    if (R32(0x92BDF0u) != 0x2u) goto loc_002D58AA;
    c.eax = R32(0x93FCF0u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx != 0) {
        c.ecx = R32(0x93FCD8u);
        if (R32(c.ecx + 0x20u) == 0x1u) goto loc_002D58AA;
    }
    CallAt(c, 0x002CD450, 0x002D5896);
    c.eax = R32(0x92BDF0u);
    if (c.eax == 0x3u) goto loc_002D58AA;
    if (c.eax == 0x4u) goto loc_002D58AA;
    return Jump(c, 0x002B37E0);
loc_002D58AA:
    return Ret(c);
}

// CL_DrawActiveFrame (002F1D70): CG_DrawActiveFrame with the argument, 0x9606B0 and 0x92BE94
void CL_DrawActiveFrame(X86Context& c) {
    c.eax = R32(0x92BE94u);
    c.ecx = R32(0x9606B0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    CallAt(c, 0x0028B340, 0x002F1D89);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CL_MapLoading (002F2890): the map loading state set: cvars set, the client state cleared, the server name copied
// and the screen updated (the run-on part follows)
void CL_MapLoading(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    c.ebx = 0u;
    Push(c, 0x8344C8u);
    W8(0x95F916u, uint8_t(0x1u));
    W32(0x92BDF4u, c.ebx);
    CallAt(c, 0x0029C030, 0x002F28B1);
    c.eax = R32(0x947704u);
    c.esp = c.esp + 0xCu;
    if (c.eax == c.ebx) goto loc_002F28E1;
    if (R32(c.eax + 0x20u) == c.ebx) goto loc_002F28E1;
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x835238u);
    CallAt(c, 0x0029C030, 0x002F28D3);
    c.esp = c.esp + 0xCu;
    CallAt(c, 0x002CD020, 0x002F28DB);
    W32(0x92BDF0u, c.ebx);
loc_002F28E1:
    Push(c, 0x7Fu);
    Push(c, 0x8344BCu);
    Push(c, 0x92BE00u);
    CallAt(c, 0x001EED80, 0x002F28F2);
    c.esp = c.esp + 0xCu;
    W8(0x92BE7Fu, uint8_t((c.ebx & 0xFF)));
    W32(0x92BDF0u, 0x1u);
    CallAt(c, 0x002F1E60, 0x002F290A);
    c.ebx = R32(0x95F4C4u);
    CallAt(c, 0x002C8D60, 0x002F2915);
    c.eax = R32(0x95F4C4u);
    Push(c, c.eax);
    CallAt(c, 0x002C8C20, 0x002F2920);
    c.ebx = Pop(c);
    return Ret(c);
}

// CL_FinishLoading (002F2AD0): the hunk users started (CL_StartHunkUsers), the cvar 0x835238 set to 0x82E098, the
// screen updated (SCR_UpdateScreen) and the cvar 0x82CA00 set
void CL_FinishLoading(X86Context& c) {
    CallAt(c, 0x002F0A50, 0x002F2AD5);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, 0x835238u);
    CallAt(c, 0x0029C030, 0x002F2AE6);
    CallAt(c, 0x002F1E60, 0x002F2AEB);
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x82CA00u);
    CallAt(c, 0x0029C030, 0x002F2AFC);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// CL_ConnectFromInfo (002F2CE0): a server info record (esi): its name copied (0x1EED80), the record cleared
// (Com_Memset), 0x95F514 cleared and the connect started (0x2F2B80) (in: ESI)
void CL_ConnectFromInfo(X86Context& c) {
    c.esp = c.esp - 0x80u;
    Push(c, c.edi);
    c.edi = R32(c.esi);
    Push(c, 0x7Fu);
    c.eax = c.esi + 0x4u;
    Push(c, c.eax);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    CallAt(c, 0x001EED80, 0x002F2CF9);
    Push(c, 0x8Cu);
    Push(c, 0x0u);
    Push(c, c.esi);
    W8(c.esp + 0x9Bu, uint8_t(0x0u));
    CallAt(c, 0x002971A0, 0x002F2D0E);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edi);
    Push(c, c.edx);
    W32(0x95F514u, 0x0u);
    CallAt(c, 0x002F2B80, 0x002F2D23);
    c.esp = c.esp + 0x20u;
    c.edi = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// CL_SetGlobal92BDF4 (002AB350): eax stored at 0x92BDF4 (in: EAX)
static void CL_SetGlobal92BDF4(X86Context& c) {
    W32(0x92BDF4u, c.eax);  // 002AB350 mov [0x0092BDF4], eax
    return Ret(c);  // 002AB355 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB350) { decomp::exact::CL_SetGlobal92BDF4(ctx); }
namespace decomp::exact {
// CL_GetGlobal92BDF4 (002AB360): the word at 0x92BDF4
static void CL_GetGlobal92BDF4(X86Context& c) {
    c.eax = R32(0x92BDF4u);  // 002AB360 mov eax, [0x0092BDF4]
    return Ret(c);  // 002AB365 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB360) { decomp::exact::CL_GetGlobal92BDF4(ctx); }
namespace decomp::exact {
// CL_CopyGameState28_2AB380 (002AB380): the 0x28 words at 0x92BEB8 copied to eax (in: EAX)
static void CL_CopyGameState28_2AB380(X86Context& c) {
    Push(c, c.esi);  // 002AB380 push esi
    Push(c, c.edi);  // 002AB381 push edi
    c.ecx = 0x28u;  // 002AB382 mov ecx, 0x28
    c.esi = 0x92BEB8u;  // 002AB387 mov esi, 0x92BEB8
    c.edi = c.eax;  // 002AB38C mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 002AB38E rep movsd
    c.edi = Pop(c);  // 002AB390 pop edi
    c.esi = Pop(c);  // 002AB391 pop esi
    return Ret(c);  // 002AB392 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB380) { decomp::exact::CL_CopyGameState28_2AB380(ctx); }
namespace decomp::exact {
// CL_SetUIStarted (002AB3C0): the UI started flag (0x933EE4) set
static void CL_SetUIStarted(X86Context& c) {
    W32(0x933EE4u, 0x1u);  // 002AB3C0 mov dword ptr [0x00933EE4], 0x01
    return Ret(c);  // 002AB3CA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB3C0) { decomp::exact::CL_SetUIStarted(ctx); }
DECOMP_FUNC(002AB900) { decomp::CL_SetGlobal92BDF8(ctx); }
DECOMP_FUNC(002AB910) { decomp::CL_SetGlobal92BDFC(ctx); }
DECOMP_FUNC(002ABAA0) { decomp::Key_SetOverstrikeMode(ctx); }
DECOMP_FUNC(002ABAB0) { decomp::Key_GetOverstrikeMode(ctx); }
DECOMP_FUNC(002ABAC0) { decomp::CL_ReturnZero_2ABAC0(ctx); }
DECOMP_FUNC(002ABAF0) { decomp::IN_ClearKeyButtons(ctx); }
DECOMP_FUNC(002AC490) { decomp::CL_SetGlobal961770(ctx); }
DECOMP_FUNC(002AC620) { decomp::CL_GetGlobal9622AC(ctx); }
DECOMP_FUNC(002AC680) { decomp::CL_CopyGameState28_2AC680(ctx); }
DECOMP_FUNC(002AC7D0) { decomp::CL_ReturnOne_2AC7D0(ctx); }
DECOMP_FUNC(002ACB70) { decomp::CL_GetTable928368(ctx); }
DECOMP_FUNC(002ACB80) { decomp::CL_GetTable935128(ctx); }
DECOMP_FUNC(002ACBA0) { decomp::CL_GetTable935338(ctx); }
DECOMP_FUNC(002ACBB0) { decomp::CL_GetGlobal929B14(ctx); }
DECOMP_FUNC(002ACBD0) { decomp::CL_GetGlobal92F5EC(ctx); }
DECOMP_FUNC(002ACBE0) { decomp::CL_GetGlobal95F4D4(ctx); }
DECOMP_FUNC(002ACBF0) { decomp::CL_GetFirstWord_2ACBF0(ctx); }
DECOMP_FUNC(002AD420) { decomp::CL_GetTable8D237C(ctx); }
namespace decomp::exact {
// FreeWinding (002B2700): a winding freed (Z_Free) and marked 0xDEADDEAD, with the warning "freed a freed winding"
// when it already was; the active count (0x927B28) lowered (in: EAX)
static void FreeWinding(X86Context& c) {
    if (R32(c.eax) == 0xDEADDEADu) {  // 002B2706 jnz 0x002B2717
        Push(c, 0x833ED0u);  // 002B2708 push 0x833ED0
        Push(c, 0x0u);  // 002B270D push 0x00
        CallAt(c, 0x002938F0, 0x002B2714);  // 002B270F call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002B2714 add esp, 0x08
    }
    c.edx = R32(0x927B28u);  // 002B2717 mov edx, [0x00927B28]
    c.edx = c.edx - 1u;  // 002B271D dec edx
    Push(c, c.eax);  // 002B271E push eax
    W32(c.eax, 0xDEADDEADu);  // 002B271F mov dword ptr [eax], 0xDEADDEAD
    W32(0x927B28u, c.edx);  // 002B2725 mov [0x00927B28], edx
    CallAt(c, 0x000428D0, 0x002B2730);  // 002B272B call 0x000428D0
    c.ecx = Pop(c);  // 002B2730 pop ecx
    return Ret(c);  // 002B2731 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2700) { decomp::exact::FreeWinding(ctx); }
DECOMP_FUNC(002D5780) { decomp::CL_Disconnected(ctx); }
DECOMP_FUNC(002D5870) { decomp::CL_SendCommands(ctx); }
namespace decomp::exact {
// CL_CopyPlayerState (002D5AA0): when active, the player's state (eax+0x350) copied by 0x1FDF0 unless it is the same
// record (in: EAX, ECX)
static void CL_CopyPlayerState(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002D5AC4;  // 002D5AA3 jz 0x002D5AC4
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x390u)));  // 002D5AA5 mov cl, byte ptr [eax+0x390]
    if ((c.ecx & 0xFF) == 0) goto loc_002D5AC4;  // 002D5AAD jz 0x002D5AC4
    c.ecx = c.eax + 0x56Cu;  // 002D5AAF lea ecx, [eax+0x56C]
    c.eax = c.eax + 0x350u;  // 002D5AB5 add eax, 0x350
    if (c.eax == c.ecx) goto loc_002D5AC4;  // 002D5ABC jz 0x002D5AC4
    Push(c, c.eax);  // 002D5ABE push eax
    CallAt(c, 0x0001FDF0, 0x002D5AC4);  // 002D5ABF call 0x0001FDF0
loc_002D5AC4:
    return Ret(c);  // 002D5AC4 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D5AA0) { decomp::exact::CL_CopyPlayerState(ctx); }
namespace decomp::exact {
// CL_ApplyPredictedState (002D5AD0): the predicted state (ebx) copied into the player's client (two 0x5C-word blocks
// and six words) when active (the run-on part follows) (in: EAX)
static void CL_ApplyPredictedState(X86Context& c) {
    Push(c, c.ebx);  // 002D5AD0 push ebx
    c.ebx = c.eax;  // 002D5AD1 mov ebx, eax
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x390u)));  // 002D5AD3 mov al, byte ptr [ebx+0x390]
    if ((c.eax & 0xFF) == 0) goto loc_002D5B8F;  // 002D5ADB jz 0x002D5B8F
    if (uint32_t(R8(c.ebx)) == 0x0u) goto loc_002D5B8F;  // 002D5AE4 jz 0x002D5B8F
    c.eax = R32(0x95F534u);  // 002D5AEA mov eax, [0x0095F534]
    c.eax = R32(c.eax + 0x4u);  // 002D5AEF mov eax, [eax+0x04]
    Push(c, c.esi);  // 002D5AF2 push esi
    Push(c, c.edi);  // 002D5AF3 push edi
    c.edi = R32(c.eax + 0x23Cu);  // 002D5AF4 mov edi, [eax+0x23C]
    c.edi = c.edi + 0x110u;  // 002D5AFA add edi, 0x110
    c.esi = c.ebx + 0x50u;  // 002D5B00 lea esi, [ebx+0x50]
    c.ecx = 0x5Cu;  // 002D5B03 mov ecx, 0x5C
    x86_rep_movs(c, kernel::g_base, 4);  // 002D5B08 rep movsd
    c.edi = R32(c.eax + 0x23Cu);  // 002D5B0A mov edi, [eax+0x23C]
    c.esi = c.ebx + 0x1C0u;  // 002D5B10 lea esi, [ebx+0x1C0]
    c.edi = c.edi + 0x280u;  // 002D5B16 add edi, 0x280
    c.ecx = 0x5Cu;  // 002D5B1C mov ecx, 0x5C
    x86_rep_movs(c, kernel::g_base, 4);  // 002D5B21 rep movsd
    c.ecx = R32(c.eax + 0x23Cu);  // 002D5B23 mov ecx, [eax+0x23C]
    c.edx = R32(c.ebx + 0x330u);  // 002D5B29 mov edx, [ebx+0x330]
    W32(c.ecx + 0x3F0u, c.edx);  // 002D5B2F mov [ecx+0x3F0], edx
    c.edx = R32(c.ebx + 0x334u);  // 002D5B35 mov edx, [ebx+0x334]
    W32(c.ecx + 0x3F4u, c.edx);  // 002D5B3B mov [ecx+0x3F4], edx
    c.ecx = R32(c.eax + 0x23Cu);  // 002D5B41 mov ecx, [eax+0x23C]
    c.edx = R32(c.ebx + 0x338u);  // 002D5B47 mov edx, [ebx+0x338]
    W32(c.ecx + 0x3F8u, c.edx);  // 002D5B4D mov [ecx+0x3F8], edx
    c.edx = R32(c.ebx + 0x33Cu);  // 002D5B53 mov edx, [ebx+0x33C]
    W32(c.ecx + 0x3FCu, c.edx);  // 002D5B59 mov [ecx+0x3FC], edx
    c.eax = R32(c.eax + 0x23Cu);  // 002D5B5F mov eax, [eax+0x23C]
    c.ecx = R32(c.ebx + 0x340u);  // 002D5B65 mov ecx, [ebx+0x340]
    W32(c.eax + 0x400u, c.ecx);  // 002D5B6B mov [eax+0x400], ecx
    c.edx = R32(c.ebx + 0x344u);  // 002D5B71 mov edx, [ebx+0x344]
    W32(c.eax + 0x404u, c.edx);  // 002D5B77 mov [eax+0x404], edx
    c.esi = R32(c.ebx + 0x348u);  // 002D5B7D mov esi, [ebx+0x348]
    CallAt(c, 0x002CDE20, 0x002D5B88);  // 002D5B83 call 0x002CDE20
    CallAt(c, 0x002BB940, 0x002D5B8D);  // 002D5B88 call 0x002BB940
    c.edi = Pop(c);  // 002D5B8D pop edi
    c.esi = Pop(c);  // 002D5B8E pop esi
loc_002D5B8F:
    c.ebx = Pop(c);  // 002D5B8F pop ebx
    return Ret(c);  // 002D5B90 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D5AD0) { decomp::exact::CL_ApplyPredictedState(ctx); }
namespace decomp::exact {
// CL_RefreshConfigstringsFor (002D8830): the gamestate's +0x6B4 kept at +0x2C and the config strings refreshed
// (CL_RefreshConfigstrings of 0x964CE0) (in: EAX)
static void CL_RefreshConfigstringsFor(X86Context& c) {
    c.ecx = R32(c.eax + 0x6B4u);  // 002D8830 mov ecx, [eax+0x6B4]
    Push(c, 0x964CE0u);  // 002D8836 push 0x964CE0
    W32(c.eax + 0x2Cu, c.ecx);  // 002D883B mov [eax+0x2C], ecx
    CallAt(c, 0x002D55D0, 0x002D8843);  // 002D883E call 0x002D55D0
    c.ecx = Pop(c);  // 002D8843 pop ecx
    return Ret(c);  // 002D8844 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D8830) { decomp::exact::CL_RefreshConfigstringsFor(ctx); }
DECOMP_FUNC(002F1D70) { decomp::CL_DrawActiveFrame(ctx); }
DECOMP_FUNC(002F2890) { decomp::CL_MapLoading(ctx); }
DECOMP_FUNC(002F2AD0) { decomp::CL_FinishLoading(ctx); }
DECOMP_FUNC(002F2CE0) { decomp::CL_ConnectFromInfo(ctx); }

// ---- from g_small6.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Live_ReturnFalse_220F40 (00220F40): returns false (al 0)
void Live_ReturnFalse_220F40(X86Context& c) {
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Live_ReturnFalse_220F50 (00220F50): returns false (al 0)
void Live_ReturnFalse_220F50(X86Context& c) {
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Live_CopyNetAddress (00221010): a network address record copied from eax to ecx: the three words at +4, the byte
// at +0x30, the words at +0x34..+0x3C and the 32 words at +0x10 (in: EAX, ECX)
void Live_CopyNetAddress(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edx = c.eax + 0x4u;
    c.edi = R32(c.edx);
    c.esi = c.ecx + 0x4u;
    W32(c.esi, c.edi);
    c.edi = R32(c.edx + 0x4u);
    W32(c.esi + 0x4u, c.edi);
    c.edx = R32(c.edx + 0x8u);
    W32(c.esi + 0x8u, c.edx);
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x30u)));
    W8(c.ecx + 0x30u, uint8_t((c.edx & 0xFF)));
    c.edx = R32(c.eax + 0x34u);
    W32(c.ecx + 0x34u, c.edx);
    c.edx = R32(c.eax + 0x38u);
    W32(c.ecx + 0x38u, c.edx);
    c.edx = R32(c.eax + 0x3Cu);
    W32(c.ecx + 0x3Cu, c.edx);
    c.edi = c.ecx + 0x10u;
    c.esi = c.eax + 0x10u;
    c.ecx = 0x8u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Live_StartPlayerQuery (00221090): a player's (eax, or 0 in a one-player session) query started (0x379FFE) with its
// buffers in the session (edi) and its busy flag set (in: EAX, EDI)
void Live_StartPlayerQuery(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    if (R32(c.edi + 0x4470u) == 0x1u) {
        c.esi = 0u;
    }
    c.eax = c.esi;
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
    c.eax = c.eax + c.edi;
    c.ecx = c.eax + 0x74u;
    Push(c, c.ecx);
    c.eax = c.eax + 0x78u;
    Push(c, c.eax);
    c.edx = c.esi + c.esi * 2 + 0x1110u;
    c.eax = c.edi + c.edx * 4;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0xFAu);
    Push(c, c.esi);
    CallAt(c, 0x00379FFE, 0x002210C8);
    c.ecx = c.esi + c.esi * 2;
    W8(c.edi + c.ecx * 4 + 0x443Cu, uint8_t(0x1u));
    c.esi = Pop(c);
    return Ret(c);
}

// Live_ReturnZero_2211B0 (002211B0): returns 0
void Live_ReturnZero_2211B0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// Live_ReturnMinusOne (002211E0): returns -1 (in: EAX)
void Live_ReturnMinusOne(X86Context& c) {
    c.eax = c.eax | 0xFFFFFFFFu;
    return Ret(c);
}

// Live_ReturnZero_221250 (00221250): returns 0
void Live_ReturnZero_221250(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// Live_GetDrivePrefix (00221260): returns the drive prefix "d:" (0x83CAD8)
void Live_GetDrivePrefix(X86Context& c) {
    c.eax = 0x83CAD8u;
    return Ret(c);
}

// Live_GetEmptyString_221270 (00221270): returns the empty string (0x82DFEB)
void Live_GetEmptyString_221270(X86Context& c) {
    c.eax = 0x82DFEBu;
    return Ret(c);
}

// Live_ReleaseBuffer (00221370): a buffer (ecx+0x60) freed: one item (0x3E7440) or eax of them (0x3E7490) (in: ECX,
// EAX)
void Live_ReleaseBuffer(X86Context& c) {
    c.ecx = c.ecx + 0x60u;
    if (c.eax == 0x1u) {
        return Jump(c, 0x003E7440);
    }
    c.eax = c.eax << 2u;
    Push(c, c.eax);
    CallAt(c, 0x003E7490, 0x00221386);
    return Ret(c);
}

// Live_SendVectorEvent (00221390): when the session (ecx) has a handle (+0x4434) a three-float vector and two
// arguments passed to it (0xE0781) (ret 0xC) (in: ECX)
void Live_SendVectorEvent(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4434u);
    ua = c.eax;
    Push(c, c.esi);
    if (ua != 0) {
        c.ecx = R32(c.esp + 0x10u);
        c.edx = R32(c.esp + 0xCu);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0xCu);
        c.esi = R32(c.ecx);
        Push(c, c.edx);
        c.esp = c.esp - 0xCu;
        c.edx = c.esp;
        W32(c.edx, c.esi);
        c.esi = R32(c.ecx + 0x4u);
        c.ecx = R32(c.ecx + 0x8u);
        W32(c.edx + 0x4u, c.esi);
        Push(c, c.eax);
        W32(c.edx + 0x8u, c.ecx);
        CallAt(c, 0x000E0781, 0x002213C4);
    }
    c.esi = Pop(c);
    return Ret(c, 0xC);
}

// Live_ReadSessionInfo (002216E0): a 0x81-word record (edx) cleared; when the argument's kind is 2 it is read
// (0x379EC6) and checked (0x221450): true when that gives 0 (ret 4) (in: EDX)
void Live_ReadSessionInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);
    c.eax = 0u;
    c.ecx = 0x81u;
    c.edi = c.edx;
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = R32(c.esp + 0x8u);
    ua = R32(c.eax + 0x4u); ub = 0x2u;
    c.edi = Pop(c);
    if (ua != ub) goto loc_0022170B;
    Push(c, c.edx);
    CallAt(c, 0x00379EC6, 0x002216FD);
    CallAt(c, 0x00221450, 0x00221702);
    if (c.eax != 0) goto loc_0022170B;
    SetLow8(c.eax, 0x1u);
    return Ret(c, 0x4);
loc_0022170B:
    SetLow8(c.eax, 0u);
    return Ret(c, 0x4);
}

// Live_UpdatePlayerState (00221710): the player's (0 in a one-player session) state at +0x64 set to 0 or 2 by its
// flag (+0x70) when it was 1 and no busy bits are set, then the session updated (0x2214B0) (in: ECX)
void Live_UpdatePlayerState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = c.ecx;
    c.edx = R32(c.ebx + 0x4470u);
    c.ecx = 0x1u;
    if (c.edx == c.ecx) {
        c.eax = 0u;
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
    c.edx = R32(c.eax + c.ebx * 1 + 0x3Cu);
    ua = c.edx; ub = 0x10003u;
    c.eax = c.eax + c.ebx * 1 + 0x30u;
    if ((ua & ub) == 0) {
        if (R32(c.eax + 0x34u) == c.ecx) {
            SetLow8(c.edx, uint32_t(R8(c.eax + 0x40u)));
            c.ecx = 0u;
            SetLow8(c.ecx, ((c.edx & 0xFF) != 0) ? 1u : 0u);
            c.ecx = c.ecx - 1u;
            c.ecx = c.ecx & 0x2u;
        }
        W32(c.eax + 0x34u, c.ecx);
    }
    CallAt(c, 0x002214B0, 0x00221755);
    c.ebx = Pop(c);
    return Ret(c);
}

// Live_TogglePlayerFlags (002218D0): the player's (eax, 0 in a one-player session) flag bits edx toggled at +0x6C
// and sent to the service (0xD3EE3) (in: EAX, ESI, EDX)
void Live_TogglePlayerFlags(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    if (R32(c.esi + 0x4470u) == 0x1u) {
        c.edi = 0u;
    }
    c.eax = c.edi;
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
    c.ecx = c.eax + c.esi * 1 + 0x6Cu;
    c.eax = R32(c.ecx);
    if ((c.edx & c.eax) != 0) {
        c.edx = ~c.edx;
        c.edx = c.edx & c.eax;
        W32(c.ecx, c.edx);
        goto loc_002218FC;
    }
    c.eax = c.eax | c.edx;
    W32(c.ecx, c.eax);
loc_002218FC:
    c.edx = R32(c.esi + 0x4414u);
    c.eax = R32(c.esi + 0x4410u);
    c.ecx = R32(c.ecx);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.edx);
    c.edx = R32(c.esi + 0x14u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edi);
    Push(c, c.edx);
    CallAt(c, 0x000D3EE3, 0x0022191B);
    c.edi = Pop(c);
    return Ret(c);
}

// Live_TogglePlayerReady (00221D50): the player's (eax, 0 in a one-player session) ready bit (bit 0 at +0x6C)
// toggled and sent to the service (0xD3EE3) (in: EAX, EDX)
void Live_TogglePlayerReady(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.edx + 0x4470u);
    if (c.eax != 0x1u) goto loc_00221D64;
    c.esi = 0u;
    // (cmp eax, eax; jnz 0x221D64: a jump to the next instruction, never taken)
loc_00221D64:
    c.eax = c.esi;
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
    c.ecx = c.eax + c.edx * 1 + 0x6Cu;
    c.eax = R32(c.ecx);
    if (((c.eax & 0xFF) & 0x1u) != 0) {
        c.eax = c.eax & 0xFFFFFFFEu;
        goto loc_00221D7E;
    }
    c.eax = c.eax | 0x1u;
loc_00221D7E:
    Push(c, 0x0u);
    W32(c.ecx, c.eax);
    c.eax = R32(c.edx + 0x4414u);
    c.ecx = R32(c.ecx);
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.edx + 0x4410u);
    c.edx = R32(c.edx + 0x14u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edx);
    CallAt(c, 0x000D3EE3, 0x00221D9F);
    c.esi = Pop(c);
    return Ret(c);
}

// Live_SetPresence (00221E60): the presence value esi sent (0xD4D25) in a 0x18-byte record and kept at +0x4430 of
// the session (edi) (in: EDI, ESI)
void Live_SetPresence(X86Context& c) {
    c.esp = c.esp - 0x18u;
    c.eax = 0u;
    c.ecx = 0u;
    c.edx = 0u;
    W32(c.esp + 0x8u, c.eax);
    c.eax = c.esp;
    W32(c.esp + 0xCu, c.ecx);
    c.ecx = R32(0x7CFF9Cu);
    Push(c, c.eax);
    W32(c.esp + 0x18u, c.edx);
    W32(c.esp + 0x14u, c.edx);
    c.edx = R32(c.edi + 0x14u);
    Push(c, c.ecx);
    Push(c, c.edx);
    W32(c.esp + 0xCu, 0x18u);
    W32(c.esp + 0x10u, c.esi);
    CallAt(c, 0x000D4D25, 0x00221E99);
    W32(c.edi + 0x4430u, c.esi);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Live_GetPrivilegeBits (00222040): the service's flags read (0xD35AE): 0x20000 when that bit is set, else the
// 0x10000 bit (in: ECX)
void Live_GetPrivilegeBits(X86Context& c) {
    Push(c, c.ecx);
    if (R32(c.ecx + 0x4470u) == 0x1u) {
        c.eax = 0u;
    }
    c.edx = c.esp;
    Push(c, c.edx);
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.ecx + 0x14u);
    Push(c, c.eax);
    CallAt(c, 0x000D35AE, 0x0022205C);
    c.eax = R32(c.esp);
    if ((c.eax & 0x20000u) != 0) {
        c.eax = 0x20000u;
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.eax = c.eax & 0x10000u;
    c.ecx = Pop(c);
    return Ret(c);
}

// Live_SendIfSignedIn (00222080): when signed in (+0x442C bit 0) and online (+0x44CB) the session's +0x28 sent
// (0xD35A4) (in: EAX, ECX)
void Live_SendIfSignedIn(X86Context& c) {
    if ((uint32_t(R8(c.eax + 0x442Cu)) & 0x1u) == 0) goto loc_002220A0;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x44CBu)));
    if ((c.ecx & 0xFF) == 0) goto loc_002220A0;
    c.ecx = R32(c.eax + 0x28u);
    c.edx = R32(c.eax + 0x14u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x000D35A4, 0x002220A0);
loc_002220A0:
    return Ret(c);
}

// Live_SendArgIfSignedIn (002220B0): when signed in (+0x442C bit 0) and online (+0x44CB) the argument sent (0xD35A4)
// (ret 4) (in: EAX, ECX)
void Live_SendArgIfSignedIn(X86Context& c) {
    if ((uint32_t(R8(c.eax + 0x442Cu)) & 0x1u) == 0) goto loc_002220D1;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x44CBu)));
    if ((c.ecx & 0xFF) == 0) goto loc_002220D1;
    c.ecx = R32(c.esp + 0x4u);
    c.edx = R32(c.eax + 0x14u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x000D35A4, 0x002220D1);
loc_002220D1:
    return Ret(c, 0x4);
}

// Live_GetEmptyString_222190 (00222190): returns the empty string (0x82DFEB)
void Live_GetEmptyString_222190(X86Context& c) {
    c.eax = 0x82DFEBu;
    return Ret(c);
}

// Live_GetEmptyString_2221A0 (002221A0): returns the empty string (0x82DFEB)
void Live_GetEmptyString_2221A0(X86Context& c) {
    c.eax = 0x82DFEBu;
    return Ret(c);
}

// Live_GoOnline (002226C0): the session (0x95F6FC) marked online and told so (0xD35B8); returns true
void Live_GoOnline(X86Context& c) {
    c.eax = R32(0x95F6FCu);
    W8(c.eax + 0x44CBu, uint8_t(0x1u));
    c.ecx = R32(0x95F6FCu);
    c.edx = R32(c.ecx + 0x14u);
    Push(c, 0x0u);
    Push(c, c.edx);
    CallAt(c, 0x000D35B8, 0x002226DD);
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// Live_ToggleReadyOnce (002227C0): once (0x8DD1CD) the player's ready bit toggled (Live_TogglePlayerReady) and the
// flag at 0x8DD120 cleared (in: EAX, ECX)
void Live_ToggleReadyOnce(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x8DD1CDu)));
    if ((c.eax & 0xFF) == 0) {
        c.eax = R32(c.ecx + 0x44D0u);
        c.edx = c.ecx;
        CallAt(c, 0x00221D50, 0x002227D6);
        W8(0x8DD1CDu, uint8_t(0x1u));
    }
    W8(0x8DD120u, uint8_t(0x0u));
    return Ret(c);
}

// Live_SendVectorToSession (00222990): the three-float vector at the argument's +4 passed with the session's
// presence (+0x4430) to 0x2217D0; its byte result returned (ret 4)
void Live_SendVectorToSession(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);
    c.ecx = R32(0x95F6FCu);
    c.eax = R32(c.ecx + 0x4430u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edx = c.edx + 0x4u;
    c.edi = R32(c.edx);
    c.esp = c.esp - 0xCu;
    c.esi = c.esp;
    W32(c.esi, c.edi);
    c.edi = R32(c.edx + 0x4u);
    c.edx = R32(c.edx + 0x8u);
    W32(c.esi + 0x4u, c.edi);
    W32(c.esi + 0x8u, c.edx);
    CallAt(c, 0x002217D0, 0x002229BF);
    c.edi = Pop(c);
    c.eax = (c.eax & 0xFF);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// Live_RefreshSessionTwice (00223AE0): while the flag at 0x95F538 is set the session's value (+0x44D0) sent and
// flushed (0xD35A9, 0xD35C2); the session updated (0x223730); then the same again (in: EAX, ECX)
void Live_RefreshSessionTwice(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F538u)));
    ua = (c.eax & 0xFF);
    Push(c, c.esi);
    c.esi = c.ecx;
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x44D0u);
    if (ua != 0) {
        c.eax = R32(c.esi + 0x14u);
        Push(c, 0x0u);
        Push(c, c.edi);
        Push(c, c.eax);
        CallAt(c, 0x000D35A9, 0x00223AFF);
        c.ecx = R32(c.esi + 0x14u);
        Push(c, c.ecx);
        CallAt(c, 0x000D35C2, 0x00223B08);
    }
    c.ecx = c.esi;
    CallAt(c, 0x00223730, 0x00223B0F);
    SetLow8(c.eax, uint32_t(R8(0x95F538u)));
    if ((c.eax & 0xFF) != 0) {
        c.edx = R32(c.esi + 0x14u);
        Push(c, 0x0u);
        Push(c, c.edi);
        Push(c, c.edx);
        CallAt(c, 0x000D35A9, 0x00223B24);
        c.eax = R32(c.esi + 0x14u);
        Push(c, c.eax);
        CallAt(c, 0x000D35C2, 0x00223B2D);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Live_CreateStreamReader (00224490): a reader object (vtable 0x83C720) made, opened (0x2C442) on the argument file,
// and the session read through it (0x223B30) (ret 0x10)
void Live_CreateStreamReader(X86Context& c) {
    Push(c, c.esi);
    Push(c, 0x8u);
    CallAt(c, 0x00042C10, 0x00224498);
    c.esi = 0u;
    c.esp = c.esp + 0x4u;
    if (c.eax != c.esi) {
        W32(c.eax + 0x4u, c.esi);
        W32(c.eax, 0x83C720u);
        c.esi = c.eax;
    }
    c.ecx = R32(c.esp + 0x14u);
    c.eax = c.esi + 0x4u;
    Push(c, c.eax);
    Push(c, 0x10000u);
    Push(c, c.ecx);
    CallAt(c, 0x0002C442, 0x002244BF);
    c.edx = R32(c.esp + 0x10u);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00223B30, 0x002244D3);
    c.esi = Pop(c);
    return Ret(c, 0x10);
}

// Live_CreateStreamReader2 (00224B10): a reader object (vtable 0x83C720) made, opened (0x2C442) on the argument
// file, and read through it (0x224A50) (ret 0x10)
void Live_CreateStreamReader2(X86Context& c) {
    Push(c, c.esi);
    Push(c, 0x8u);
    CallAt(c, 0x00042C10, 0x00224B18);
    c.esi = 0u;
    c.esp = c.esp + 0x4u;
    if (c.eax != c.esi) {
        W32(c.eax + 0x4u, c.esi);
        W32(c.eax, 0x83C720u);
        c.esi = c.eax;
    }
    c.ecx = R32(c.esp + 0x14u);
    c.eax = c.esi + 0x4u;
    Push(c, c.eax);
    Push(c, 0x10000u);
    Push(c, c.ecx);
    CallAt(c, 0x0002C442, 0x00224B3F);
    c.edx = R32(c.esp + 0x10u);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00224A50, 0x00224B53);
    c.esi = Pop(c);
    return Ret(c, 0x10);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00220F40) { decomp::Live_ReturnFalse_220F40(ctx); }
DECOMP_FUNC(00220F50) { decomp::Live_ReturnFalse_220F50(ctx); }
DECOMP_FUNC(00221010) { decomp::Live_CopyNetAddress(ctx); }
DECOMP_FUNC(00221090) { decomp::Live_StartPlayerQuery(ctx); }
DECOMP_FUNC(002211B0) { decomp::Live_ReturnZero_2211B0(ctx); }
DECOMP_FUNC(002211E0) { decomp::Live_ReturnMinusOne(ctx); }
DECOMP_FUNC(00221250) { decomp::Live_ReturnZero_221250(ctx); }
DECOMP_FUNC(00221260) { decomp::Live_GetDrivePrefix(ctx); }
DECOMP_FUNC(00221270) { decomp::Live_GetEmptyString_221270(ctx); }
DECOMP_FUNC(00221370) { decomp::Live_ReleaseBuffer(ctx); }
DECOMP_FUNC(00221390) { decomp::Live_SendVectorEvent(ctx); }
DECOMP_FUNC(002216E0) { decomp::Live_ReadSessionInfo(ctx); }
DECOMP_FUNC(00221710) { decomp::Live_UpdatePlayerState(ctx); }
DECOMP_FUNC(002218D0) { decomp::Live_TogglePlayerFlags(ctx); }
DECOMP_FUNC(00221D50) { decomp::Live_TogglePlayerReady(ctx); }
DECOMP_FUNC(00221E60) { decomp::Live_SetPresence(ctx); }
DECOMP_FUNC(00222040) { decomp::Live_GetPrivilegeBits(ctx); }
DECOMP_FUNC(00222080) { decomp::Live_SendIfSignedIn(ctx); }
DECOMP_FUNC(002220B0) { decomp::Live_SendArgIfSignedIn(ctx); }
DECOMP_FUNC(00222190) { decomp::Live_GetEmptyString_222190(ctx); }
DECOMP_FUNC(002221A0) { decomp::Live_GetEmptyString_2221A0(ctx); }
DECOMP_FUNC(002226C0) { decomp::Live_GoOnline(ctx); }
DECOMP_FUNC(002227C0) { decomp::Live_ToggleReadyOnce(ctx); }
DECOMP_FUNC(00222990) { decomp::Live_SendVectorToSession(ctx); }
DECOMP_FUNC(00223AE0) { decomp::Live_RefreshSessionTwice(ctx); }
DECOMP_FUNC(00224490) { decomp::Live_CreateStreamReader(ctx); }
DECOMP_FUNC(00224B10) { decomp::Live_CreateStreamReader2(ctx); }

// ---- from qcom_small6.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// FXCmd_SetTransform (00298DF0): the command's (edx+0x8D20) flag 4 set and 12 words of ebx copied to its +0x1C0;
// with the argument set, its flags 8 set and ebx+0x20 kept at +0x1B8 (ret 4) (in: EDX, EBX)
void FXCmd_SetTransform(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    Push(c, c.esi);
    c.eax = c.eax + 0x20Cu;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));
    Push(c, c.edi);
    c.edi = R32(c.edx + 0x8D20u);
    c.edi = c.edi + 0x1C0u;
    ua = (c.eax & 0xFF);
    c.ecx = 0xCu;
    c.esi = c.ebx;
    x86_rep_movs(c, kernel::g_base, 4);
    if (ua != 0) {
        c.eax = R32(c.edx + 0x8D20u);
        c.esi = R32(c.eax);
        c.ecx = R32(c.ebx + 0x20u);
        c.esi = c.esi | 0x8u;
        W32(c.eax, c.esi);
        W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);
        W32(c.eax + 0x1B8u, c.ecx);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// Rumble_Destruct (0029AF80): a rumble's (esi) effect stopped (Rumble_Stop) and its links cleared, vtables 0x8376D0
// then 0x837624 set (in: ESI)
void Rumble_Destruct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x60u);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.eax; ub = c.edi;
    W32(c.esi, 0x8376D0u);
    if (ua != ub) {
        Push(c, c.eax);
        c.eax = R32(0x95F5C4u);
        CallAt(c, 0x00298CA0, 0x0029AF9B);
        W32(c.esi + 0x60u, c.edi);
    }
    c.eax = R32(c.esi + 0x64u);
    if (c.eax != c.edi) {
        W32(c.eax + 0x3Cu, c.edi);
        W32(c.esi + 0x64u, c.edi);
    }
    W32(c.esi + 0x4u, c.edi);
    W32(c.esi, 0x837624u);
    c.edi = Pop(c);
    return Ret(c);
}

// Rumble_SetScaleByRange (0029B190): the scale for xmm1 in the range xmm2..xmm0: 1 at or past the low end, 0 past
// the high end, else 1 - the fraction (Rumble_SetScale) (ret 8) (in: XMM2, XMM1)
void Rumble_SetScaleByRange(X86Context& c) {
    if (c.xmm[2].f[0] >= c.xmm[1].f[0]) {
        c.eax = R32(c.esp + 0x4u);
        LoadSS(c, 0, R32(0x83EB20u));
        Push(c, c.eax);
        CallAt(c, 0x00298BA0, 0x0029B1A7);
        return Ret(c, 0x8);
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {
        c.eax = R32(c.esp + 0x4u);
        c.xmm[0] = X86Xmm{};
        Push(c, c.eax);
        CallAt(c, 0x00298BA0, 0x0029B1C2);
        return Ret(c, 0x8);
    }
    c.eax = R32(c.esp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    Push(c, c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    CallAt(c, 0x00298BA0, 0x0029B1E7);
    return Ret(c, 0x8);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// IN_PadConnected (00293680): while the flag at 0x95F538 is clear, whether the argument's pad is connected
// (IN_PadCreate, IN_PadIsConnected); else false (in: EAX)
static void IN_PadConnected(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F538u)));  // 00293680 mov al, byte ptr [0x0095F538]
    if ((c.eax & 0xFF) != 0) {  // 00293687 jz 0x0029368C
        SetLow8(c.eax, 0u);  // 00293689 xor al, al
        return Ret(c);  // 0029368B ret
    }
    c.eax = R32(c.esp + 0x4u);  // 0029368C mov eax, [esp+0x04]
    Push(c, c.eax);  // 00293690 push eax
    CallAt(c, 0x00055E40, 0x00293696);  // 00293691 call 0x00055E40
    c.ecx = c.eax;  // 00293696 mov ecx, eax
    CallAt(c, 0x000560E0, 0x0029369D);  // 00293698 call 0x000560E0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0029369F setnz al
    return Ret(c);  // 002936A2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293680) { decomp::exact::IN_PadConnected(ctx); }
DECOMP_FUNC(00298DF0) { decomp::FXCmd_SetTransform(ctx); }
DECOMP_FUNC(0029AF80) { decomp::Rumble_Destruct(ctx); }
DECOMP_FUNC(0029B190) { decomp::Rumble_SetScaleByRange(ctx); }

// ---- from scr_misc_api.cpp ----
// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Key_GetBindingNames (002FD8C0): a command name: the game module's key binding names (VM_Call 0x0c), or KEY_UNBOUND, as two script strings pushed on the out array (0x15be0); eax the binding count
void Key_GetBindingNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002FD8C0 sub esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 002FD8C3 mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 002FD8C7 mov eax, [eax]
    Push(c, c.esi);  // 002FD8C9 push esi
    c.esi = 0u;  // 002FD8CA xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 002FD8CE push edi
    W32(c.esp + 0x8u, c.esi);  // 002FD8CF mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 002FD8D3 mov [esp+0x0C], esi
    if (ua != ub) {  // 002FD8D7 jz 0x002FD8DE
        c.eax = c.eax + 0x6u;  // 002FD8D9 add eax, 0x06
        goto loc_002FD8E0;  // 002FD8DC jmp 0x002FD8E0
    }
    c.eax = 0u;  // 002FD8DE xor eax, eax
loc_002FD8E0:
    c.edx = R32(0x93F7F8u);  // 002FD8E0 mov edx, [0x0093F7F8]
    if (c.edx != c.esi) {  // 002FD8E8 jz 0x002FD903
        c.ecx = c.esp + 0xCu;  // 002FD8EA lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002FD8EE push ecx
        c.ecx = c.esp + 0xCu;  // 002FD8EF lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002FD8F3 push ecx
        Push(c, c.eax);  // 002FD8F4 push eax
        Push(c, 0xCu);  // 002FD8F5 push 0x0C
        CallAt(c, 0x002A84E0, 0x002FD8FC);  // 002FD8F7 call 0x002A84E0
        c.esp = c.esp + 0x10u;  // 002FD8FC add esp, 0x10
        c.esi = c.eax;  // 002FD8FF mov esi, eax
        goto loc_002FD913;  // 002FD901 jmp 0x002FD913
    }
    W32(c.esp + 0x8u, 0x8344D0u);  // 002FD903 mov dword ptr [esp+0x08], 0x8344D0
    W32(c.esp + 0xCu, 0x82DFEBu);  // 002FD90B mov dword ptr [esp+0x0C], 0x82DFEB
loc_002FD913:
    c.edx = R32(c.esp + 0x8u);  // 002FD913 mov edx, [esp+0x08]
    Push(c, c.edx);  // 002FD917 push edx
    c.ecx = c.esp + 0x1Cu;  // 002FD918 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x002FD921);  // 002FD91C call 0x0011EB50
    c.edi = R32(c.esp + 0x14u);  // 002FD921 mov edi, [esp+0x14]
    c.eax = c.esp + 0x18u;  // 002FD925 lea eax, [esp+0x18]
    Push(c, c.eax);  // 002FD929 push eax
    c.ecx = c.edi;  // 002FD92A mov ecx, edi
    CallAt(c, 0x00015BE0, 0x002FD931);  // 002FD92C call 0x00015BE0
    c.ecx = c.esp + 0x18u;  // 002FD931 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x002FD93A);  // 002FD935 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 002FD93A mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002FD93E push ecx
    c.ecx = c.esp + 0x1Cu;  // 002FD93F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x002FD948);  // 002FD943 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 002FD948 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002FD94C push edx
    c.ecx = c.edi;  // 002FD94D mov ecx, edi
    CallAt(c, 0x00015BE0, 0x002FD954);  // 002FD94F call 0x00015BE0
    c.ecx = c.esp + 0x18u;  // 002FD954 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x002FD95D);  // 002FD958 call 0x0011D640
    c.edi = Pop(c);  // 002FD95D pop edi
    c.eax = c.esi;  // 002FD95E mov eax, esi
    c.esi = Pop(c);  // 002FD960 pop esi
    c.esp = c.esp + 0x8u;  // 002FD961 add esp, 0x08
    return Ret(c);  // 002FD964 ret
}
}  // namespace
DECOMP_FUNC(002FD8C0) { decomp::Key_GetBindingNames(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exits of the Xbox Live UI (UIX) features.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AtExit_UIXAlertFeature (00379DFB): at exit: the UIX alert feature 0x920EC0 given its base vtable (0x7CFED8) and destroyed
void AtExit_UIXAlertFeature(X86Context& c) {
    Push(c, 0x920EC0u);  // 00379DFB push 0x920EC0
    W32(0x920EC0u, 0x7CFED8u);  // 00379E00 mov dword ptr [0x00920EC0], 0x7CFED8
    CallAt(c, 0x000D3D6F, 0x00379E0F);  // 00379E0A call 0x000D3D6F
    return Ret(c);  // 00379E0F ret
}

// AtExit_UIXFriendsFeature (00379E10): at exit: the UIX friends feature 0x9211C0 destroyed
void AtExit_UIXFriendsFeature(X86Context& c) {
    c.ecx = 0x9211C0u;  // 00379E10 mov ecx, 0x9211C0
    return Jump(c, 0x000D6D7E);  // 00379E15 jmp 0x000D6D7E
}

// AtExit_UIXLogonFeature (00379E1A): at exit: the UIX logon feature 0x921288 destroyed
void AtExit_UIXLogonFeature(X86Context& c) {
    c.ecx = 0x921288u;  // 00379E1A mov ecx, 0x921288
    return Jump(c, 0x000D7959);  // 00379E1F jmp 0x000D7959
}

// AtExit_UIXPlayersFeature (00379E24): at exit: the UIX players feature 0x9215A8 destroyed
void AtExit_UIXPlayersFeature(X86Context& c) {
    c.ecx = 0x9215A8u;  // 00379E24 mov ecx, 0x9215A8
    return Jump(c, 0x000DAE20);  // 00379E29 jmp 0x000DAE20
}

// AtExit_UIXVoiceMailFeature (00379E2E): at exit: the UIX voice mail feature 0x921604 given its base vtables (0x7D0160, 0x7D0144) and destroyed
void AtExit_UIXVoiceMailFeature(X86Context& c) {
    Push(c, 0x921604u);  // 00379E2E push 0x921604
    W32(0x921604u, 0x7D0160u);  // 00379E33 mov dword ptr [0x00921604], 0x7D0160
    W32(0x92160Cu, 0x7D0144u);  // 00379E3D mov dword ptr [0x0092160C], 0x7D0144
    CallAt(c, 0x000DBBCA, 0x00379E4C);  // 00379E47 call 0x000DBBCA
    return Ret(c);  // 00379E4C ret
}
}  // namespace decomp

DECOMP_FUNC(00379DFB) { decomp::AtExit_UIXAlertFeature(ctx); }
DECOMP_FUNC(00379E10) { decomp::AtExit_UIXFriendsFeature(ctx); }
DECOMP_FUNC(00379E1A) { decomp::AtExit_UIXLogonFeature(ctx); }
DECOMP_FUNC(00379E24) { decomp::AtExit_UIXPlayersFeature(ctx); }
DECOMP_FUNC(00379E2E) { decomp::AtExit_UIXVoiceMailFeature(ctx); }
// ---- a1 round 1 ----
// Agent 1, round 1: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// Live_GetCurrentUser (00011220): the current signed-in user's 0xFE8-byte record from +0x30 (index +0x44D0, the first one while +0x4470 is 1)
void Live_GetCurrentUser(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = R32(c.ecx + 0x4470u); ub = 0x1u;
    c.eax = R32(c.ecx + 0x44D0u);  // 00011227 mov eax, [ecx+0x44D0]
    if (ua == ub) {  // 0001122D jnz 0x00011231
        c.eax = 0u;  // 0001122F xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 00011231 imul eax, eax, 0xFE8
    c.eax = c.eax + c.ecx * 1 + 0x30u;  // 00011237 lea eax, [eax+ecx*1+0x30]
    return Ret(c);  // 0001123B ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00011220) { decomp::Live_GetCurrentUser(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: pad rumble, the loading screen stage and Live engine feature starts.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// LiveMgr_StartFeatureForPadMask (00221EB0): starts the Live engine feature 0x7D0018 for the pads in the mask edi: their indices listed, the property 2 set to 1 (CLiveEngine_SetProperty) and the feature started (CLiveEngine_StartFeature); state +4 set to 1
void LiveMgr_StartFeatureForPadMask(X86Context& c) {
    c.esp = c.esp - 0x54u;  // 00221EB0 sub esp, 0x54
    c.edx = 0u;  // 00221EB3 xor edx, edx
    c.eax = 0u;  // 00221EB5 xor eax, eax
    W32(c.esi + 0x446Cu, c.edx);  // 00221EB7 mov [esi+0x446C], edx
    W32(c.esi + 0x4470u, c.edx);  // 00221EBD mov [esi+0x4470], edx
    W32(c.esp + 0x4u, c.edx);  // 00221EC3 mov [esp+0x04], edx
    W32(c.esp + 0x8u, 0x1u);  // 00221EC7 mov dword ptr [esp+0x08], 0x01
    W32(c.esp, 0x54u);  // 00221ECF mov dword ptr [esp], 0x54
    W32(c.esp + 0x50u, c.edx);  // 00221ED6 mov [esp+0x50], edx
    c.ecx = 0u;  // 00221EDA xor ecx, ecx
    Push(c, c.ebp);  // 00221EDC push ebp
    c.ecx = c.ecx;  // 00221EDD lea ecx, [ecx]
loc_00221EE0:
    c.ebp = 0x1u;  // 00221EE0 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00221EE5 shl ebp, cl
    if ((c.edi & c.ebp) != 0) {  // 00221EE9 jz 0x00221EF3
        c.ebp = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00221EEB movsx ebp, ax
        W32(c.esp + c.ebp * 4 + 0x10u, c.ecx);  // 00221EEE mov [esp+ebp*4+0x10], ecx
        c.eax = c.eax + 1u;  // 00221EF2 inc eax
    }
    c.ecx = c.ecx + 1u;  // 00221EF3 inc ecx
    if (c.ecx < 0x10u) goto loc_00221EE0;  // 00221EF7 jb 0x00221EE0
    c.ecx = R32(c.esi + 0x14u);  // 00221EF9 mov ecx, [esi+0x14]
    Push(c, 0x1u);  // 00221EFC push 0x01
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00221EFE movsx eax, ax
    Push(c, 0x2u);  // 00221F01 push 0x02
    Push(c, c.ecx);  // 00221F03 push ecx
    W32(c.esp + c.eax * 4 + 0x1Cu, c.edx);  // 00221F04 mov [esp+eax*4+0x1C], edx
    CallAt(c, 0x000D4ACA, 0x00221F0D);  // 00221F08 call 0x000D4ACA
    c.eax = R32(0x7D0018u);  // 00221F0D mov eax, [0x007D0018]
    c.ecx = R32(c.esi + 0x14u);  // 00221F12 mov ecx, [esi+0x14]
    c.edx = c.esp + 0x4u;  // 00221F15 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00221F19 push edx
    Push(c, c.eax);  // 00221F1A push eax
    Push(c, c.ecx);  // 00221F1B push ecx
    W32(c.esi + 0x4u, 0x1u);  // 00221F1C mov dword ptr [esi+0x04], 0x01
    CallAt(c, 0x000D4D25, 0x00221F28);  // 00221F23 call 0x000D4D25
    c.ebp = Pop(c);  // 00221F28 pop ebp
    c.esp = c.esp + 0x54u;  // 00221F29 add esp, 0x54
    return Ret(c);  // 00221F2C ret
}

// LiveMgr_StartFeatureForPadMaskEx (00221FC0): as LiveMgr_StartFeatureForPadMask for the pads in the mask ebx, with the property 2 set to 0 and the flag +0x4470 set
void LiveMgr_StartFeatureForPadMaskEx(X86Context& c) {
    c.esp = c.esp - 0x54u;  // 00221FC0 sub esp, 0x54
    Push(c, c.ebp);  // 00221FC3 push ebp
    c.edx = 0u;  // 00221FC4 xor edx, edx
    Push(c, c.edi);  // 00221FC6 push edi
    c.edi = 0x1u;  // 00221FC7 mov edi, 0x01
    c.eax = 0u;  // 00221FCC xor eax, eax
    W32(c.esi + 0x446Cu, c.edx);  // 00221FCE mov [esi+0x446C], edx
    W32(c.esi + 0x4470u, c.edi);  // 00221FD4 mov [esi+0x4470], edi
    W32(c.esp + 0xCu, c.edi);  // 00221FDA mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 00221FDE mov [esp+0x10], edi
    W32(c.esp + 0x8u, 0x54u);  // 00221FE2 mov dword ptr [esp+0x08], 0x54
    W32(c.esp + 0x58u, c.edx);  // 00221FEA mov [esp+0x58], edx
    W32(c.esp + 0x54u, c.edx);  // 00221FEE mov [esp+0x54], edx
    c.ecx = 0u;  // 00221FF2 xor ecx, ecx
loc_00221FF4:
    c.ebp = c.edi;  // 00221FF4 mov ebp, edi
    c.ebp = c.ebp << (c.ecx & 31);  // 00221FF6 shl ebp, cl
    if ((c.ebx & c.ebp) != 0) {  // 00221FFA jz 0x00222004
        c.ebp = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00221FFC movsx ebp, ax
        W32(c.esp + c.ebp * 4 + 0x14u, c.ecx);  // 00221FFF mov [esp+ebp*4+0x14], ecx
        c.eax = c.eax + 1u;  // 00222003 inc eax
    }
    c.ecx = c.ecx + 1u;  // 00222004 inc ecx
    if (c.ecx < 0x10u) goto loc_00221FF4;  // 00222008 jb 0x00221FF4
    c.ecx = R32(c.esi + 0x14u);  // 0022200A mov ecx, [esi+0x14]
    Push(c, c.edx);  // 0022200D push edx
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0022200E movsx eax, ax
    Push(c, 0x2u);  // 00222011 push 0x02
    Push(c, c.ecx);  // 00222013 push ecx
    W32(c.esp + c.eax * 4 + 0x20u, c.edx);  // 00222014 mov [esp+eax*4+0x20], edx
    CallAt(c, 0x000D4ACA, 0x0022201D);  // 00222018 call 0x000D4ACA
    c.eax = R32(0x7D0018u);  // 0022201D mov eax, [0x007D0018]
    c.ecx = R32(c.esi + 0x14u);  // 00222022 mov ecx, [esi+0x14]
    c.edx = c.esp + 0x8u;  // 00222025 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00222029 push edx
    Push(c, c.eax);  // 0022202A push eax
    Push(c, c.ecx);  // 0022202B push ecx
    CallAt(c, 0x000D4D25, 0x00222031);  // 0022202C call 0x000D4D25
    W32(c.esi + 0x4u, c.edi);  // 00222031 mov [esi+0x04], edi
    c.edi = Pop(c);  // 00222034 pop edi
    c.ebp = Pop(c);  // 00222035 pop ebp
    c.esp = c.esp + 0x54u;  // 00222036 add esp, 0x54
    return Ret(c);  // 00222039 ret
}

// IN_StopRumbleBothPads (002931C0): for both pads of the input device 0x8DCF18 (when there is one), the pad (IN_PadCreate) has its rumble motor set off (IN_SetRumbleMotor)
void IN_StopRumbleBothPads(X86Context& c) {
    c.eax = R32(0x8DCF18u);  // 002931C0 mov eax, [0x008DCF18]
    Push(c, c.esi);  // 002931C5 push esi
    c.esi = 0u;  // 002931C6 xor esi, esi
loc_002931C8:
    if (c.eax != 0xFFFFFFFFu) {  // 002931CB jz 0x002931E2
        Push(c, 0x0u);  // 002931CD push 0x00
        Push(c, c.esi);  // 002931CF push esi
        Push(c, c.eax);  // 002931D0 push eax
        CallAt(c, 0x00055E40, 0x002931D6);  // 002931D1 call 0x00055E40
        c.ecx = c.eax;  // 002931D6 mov ecx, eax
        CallAt(c, 0x00056A30, 0x002931DD);  // 002931D8 call 0x00056A30
        c.eax = R32(0x8DCF18u);  // 002931DD mov eax, [0x008DCF18]
    }
    c.esi = c.esi + 1u;  // 002931E2 inc esi
    if (int32_t(c.esi) < int32_t(0x2u)) goto loc_002931C8;  // 002931E6 jl 0x002931C8
    c.esi = Pop(c);  // 002931E8 pop esi
    return Ret(c);  // 002931E9 ret
}

// ShakeRumble_StartByName (002BDE90): starts a shake rumble from a description (ShakeRumbleDesc_Init) with the two given strengths, at full scale when a rumble target (0x95F5C4) is set (ShakeRumble_Start); the description's two strings released (ret 8)
void ShakeRumble_StartByName(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x40u;  // 002BDE90 sub esp, 0x40
    Push(c, c.esi);  // 002BDE93 push esi
    Push(c, c.edi);  // 002BDE94 push edi
    c.esi = c.esp + 0x8u;  // 002BDE95 lea esi, [esp+0x08]
    CallAt(c, 0x000146A0, 0x002BDE9E);  // 002BDE99 call 0x000146A0
    c.eax = R32(0x95F5C4u);  // 002BDE9E mov eax, [0x0095F5C4]
    ua = c.eax;
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 002BDEA5 movss xmm0, dword ptr [esp+0x4C]
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 002BDEAB movss xmm1, dword ptr [esp+0x50]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002BDEB1 movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002BDEB7 movss [esp+0x18], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002BDEBD movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002BDEC3 movss [esp+0x38], xmm1
    if (ua != 0) {  // 002BDEC9 jz 0x002BDEDF
        Push(c, 0x3F800000u);  // 002BDECB push 0x3F800000
        c.ecx = c.esp + 0x50u;  // 002BDED0 lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 002BDED4 push ecx
        Push(c, c.eax);  // 002BDED5 push eax
        c.ecx = c.esp + 0x14u;  // 002BDED6 lea ecx, [esp+0x14]
        CallAt(c, 0x0029B1F0, 0x002BDEDF);  // 002BDEDA call 0x0029B1F0
    }
    c.esi = c.esp + 0x60u;  // 002BDEDF lea esi, [esp+0x60]
    c.edi = 0x2u;  // 002BDEE3 mov edi, 0x02
    goto loc_002BDEF0;  // 002BDEE8 jmp 0x002BDEF0
loc_002BDEF0:
    c.esi = c.esi - 0x20u;  // 002BDEF0 sub esi, 0x20
    c.ecx = c.esi;  // 002BDEF3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002BDEFA);  // 002BDEF5 call 0x0011D640
    c.edi = c.edi - 1u;  // 002BDEFA dec edi
    if (c.edi != 0) goto loc_002BDEF0;  // 002BDEFB jnz 0x002BDEF0
    c.edi = Pop(c);  // 002BDEFD pop edi
    c.esi = Pop(c);  // 002BDEFE pop esi
    c.esp = c.esp + 0x40u;  // 002BDEFF add esp, 0x40
    return Ret(c, 0x8);  // 002BDF02 ret 0x08
}

}  // namespace decomp

DECOMP_FUNC(00221EB0) { decomp::LiveMgr_StartFeatureForPadMask(ctx); }
DECOMP_FUNC(00221FC0) { decomp::LiveMgr_StartFeatureForPadMaskEx(ctx); }
DECOMP_FUNC(002931C0) { decomp::IN_StopRumbleBothPads(ctx); }
DECOMP_FUNC(002BDE90) { decomp::ShakeRumble_StartByName(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: the pause into the front end.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CL_PauseIntoFrontEnd (0032DE50): pauses into the front end: sets the pause flag (0x95F919) and its cvar, then the menu's vtable +0x0C
void CL_PauseIntoFrontEnd(X86Context& c) {
    Push(c, 0x1u);  // 0032DE50 push 0x01
    Push(c, 0x82E058u);  // 0032DE52 push 0x82E058
    Push(c, 0x82CA00u);  // 0032DE57 push 0x82CA00
    W8(0x95F919u, uint8_t(0x1u));  // 0032DE5C mov byte ptr [0x0095F919], 0x01
    CallAt(c, 0x0029C030, 0x0032DE68);  // 0032DE63 call 0x0029C030
    c.eax = R32(c.esi);  // 0032DE68 mov eax, [esi]
    c.esp = c.esp + 0xCu;  // 0032DE6A add esp, 0x0C
    c.ecx = c.esi;  // 0032DE6D mov ecx, esi
    return Jump(c, R32(c.eax + 0xCu));  // 0032DE6F jmp [eax+0x0C]
}
}  // namespace decomp

DECOMP_FUNC(0032DE50) { decomp::CL_PauseIntoFrontEnd(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: edit field scrolling.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Field_AdjustScroll (002C1E00): scrolls an edit field so the cursor stays visible
void Field_AdjustScroll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0xCu;  // 002C1E00 sub esp, 0x0C
    c.eax = R32(c.esi + 0x18u);  // 002C1E03 mov eax, [esi+0x18]
    ua = c.eax;
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 002C1E08 movss xmm0, dword ptr [esi+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBBCu);  // 002C1E0D mulss xmm0, [0x0083EBBC]
    LoadSS(c, 2, R32(c.esi + 0x10u));  // 002C1E15 movss xmm2, dword ptr [esi+0x10]
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0xCu)));  // 002C1E1A cvtsi2ss xmm1, [esi+0x0C]
    Push(c, c.ebx);  // 002C1E1F push ebx
    Push(c, c.ebp);  // 002C1E20 push ebp
    Push(c, c.edi);  // 002C1E21 push edi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002C1E22 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002C1E28 movss [esp+0x14], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002C1E2E movss [esp+0x0C], xmm1
    if (ua != 0) {  // 002C1E34 jz 0x002C1E86
        c.xmm[3].f[0] = float(int32_t(R32(0x92BF40u)));  // 002C1E36 cvtsi2ss xmm3, [0x0092BF40]
        LoadSS(c, 4, R32(0x83EC08u));  // 002C1E3E movss xmm4, dword ptr [0x0083EC08]
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002C1E46 divss xmm4, xmm3
        c.xmm[3].f[0] = float(int32_t(R32(0x92BF3Cu)));  // 002C1E4A cvtsi2ss xmm3, [0x0092BF3C]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002C1E52 mulss xmm4, xmm0
        LoadSS(c, 0, R32(0x83EC0Cu));  // 002C1E56 movss xmm0, dword ptr [0x0083EC0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002C1E5E divss xmm0, xmm3
        c.xmm[3] = c.xmm[0];  // 002C1E62 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002C1E65 mulss xmm3, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002C1E69 mulss xmm0, xmm1
        W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 002C1E6D movss [esp+0x10], xmm4
        W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002C1E73 movss [esp+0x14], xmm3
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002C1E79 movss [esp+0x0C], xmm0
        c.ebx = 0x5u;  // 002C1E7F mov ebx, 0x05
        goto loc_002C1E88;  // 002C1E84 jmp 0x002C1E88
    }
    c.ebx = 0u;  // 002C1E86 xor ebx, ebx
loc_002C1E88:
    c.ebp = R32(c.esp + 0x14u);  // 002C1E88 mov ebp, [esp+0x14]
    c.edi = R32(c.esp + 0x10u);  // 002C1E8C mov edi, [esp+0x10]
    Push(c, 0x0u);  // 002C1E90 push 0x00
    Push(c, c.ebp);  // 002C1E92 push ebp
    Push(c, c.edi);  // 002C1E93 push edi
    c.eax = c.esi + 0x1Cu;  // 002C1E94 lea eax, [esi+0x1C]
    Push(c, c.ebx);  // 002C1E97 push ebx
    Push(c, c.eax);  // 002C1E98 push eax
    CallAt(c, R32(0x928570u), 0x002C1E9F);  // 002C1E99 call [0x00928570]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002C1E9F movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x14u;  // 002C1EA5 add esp, 0x14
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002C1EA8 cvtsi2ss xmm1, eax
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002C1EAF jbe 0x002C1ECA
        c.edx = c.esi + 0x1Cu;  // 002C1EB1 lea edx, [esi+0x1C]
        W32(c.esi + 0x4u, 0x0u);  // 002C1EB4 mov dword ptr [esi+0x04], 0x00
        CallAt(c, 0x002C0120, 0x002C1EC0);  // 002C1EBB call 0x002C0120
        c.edi = Pop(c);  // 002C1EC0 pop edi
        c.ebp = Pop(c);  // 002C1EC1 pop ebp
        W32(c.esi + 0x8u, c.eax);  // 002C1EC2 mov [esi+0x08], eax
        c.ebx = Pop(c);  // 002C1EC5 pop ebx
        c.esp = c.esp + 0xCu;  // 002C1EC6 add esp, 0x0C
        return Ret(c);  // 002C1EC9 ret
    }
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_002C1F10;  // 002C1ED1 jbe 0x002C1F10
loc_002C1ED3:
    c.eax = R32(c.esi + 0x4u);  // 002C1ED3 mov eax, [esi+0x04]
    if (int32_t(c.eax) <= 0) goto loc_002C1F10;  // 002C1ED8 jle 0x002C1F10
    Push(c, 0x0u);  // 002C1EDA push 0x00
    Push(c, c.ebp);  // 002C1EDC push ebp
    Push(c, c.edi);  // 002C1EDD push edi
    c.eax = c.eax + c.esi * 1 + 0x1Bu;  // 002C1EDE lea eax, [eax+esi*1+0x1B]
    Push(c, c.ebx);  // 002C1EE2 push ebx
    Push(c, c.eax);  // 002C1EE3 push eax
    CallAt(c, R32(0x928570u), 0x002C1EEA);  // 002C1EE4 call [0x00928570]
    c.esp = c.esp + 0x14u;  // 002C1EEA add esp, 0x14
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002C1EED cvtsi2ss xmm0, eax
    if (c.xmm[0].f[0] >= F(c.esp + 0xCu)) goto loc_002C1F10;  // 002C1EF6 jnb 0x002C1F10
    c.eax = R32(c.esi + 0x4u);  // 002C1EF8 mov eax, [esi+0x04]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002C1EFB movss xmm1, dword ptr [esp+0x0C]
    c.eax = c.eax - 1u;  // 002C1F01 dec eax
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x4u, c.eax);  // 002C1F05 mov [esi+0x04], eax
    if (fa > fb) goto loc_002C1ED3;  // 002C1F08 jnbe 0x002C1ED3
    goto loc_002C1F10;  // 002C1F0A jmp 0x002C1F10
loc_002C1F0C:
    c.edi = R32(c.esp + 0x10u);  // 002C1F0C mov edi, [esp+0x10]
loc_002C1F10:
    c.ecx = R32(c.esi + 0x4u);  // 002C1F10 mov ecx, [esi+0x04]
    Push(c, 0x0u);  // 002C1F13 push 0x00
    Push(c, c.ebp);  // 002C1F15 push ebp
    Push(c, c.edi);  // 002C1F16 push edi
    c.edx = c.ecx + c.esi * 1 + 0x1Cu;  // 002C1F17 lea edx, [ecx+esi*1+0x1C]
    Push(c, c.ebx);  // 002C1F1B push ebx
    Push(c, c.edx);  // 002C1F1C push edx
    CallAt(c, R32(0x928570u), 0x002C1F23);  // 002C1F1D call [0x00928570]
    c.ecx = R32(c.esi);  // 002C1F23 mov ecx, [esi]
    Push(c, 0x0u);  // 002C1F25 push 0x00
    c.edi = c.eax;  // 002C1F27 mov edi, eax
    c.eax = R32(c.esp + 0x28u);  // 002C1F29 mov eax, [esp+0x28]
    Push(c, c.ebp);  // 002C1F2D push ebp
    Push(c, c.eax);  // 002C1F2E push eax
    c.edx = c.ecx + c.esi * 1 + 0x1Cu;  // 002C1F2F lea edx, [ecx+esi*1+0x1C]
    Push(c, c.ebx);  // 002C1F33 push ebx
    Push(c, c.edx);  // 002C1F34 push edx
    CallAt(c, R32(0x928570u), 0x002C1F3B);  // 002C1F35 call [0x00928570]
    c.esp = c.esp + 0x28u;  // 002C1F3B add esp, 0x28
    ua = c.edi; ub = c.eax;
    c.edi = c.edi - c.eax;  // 002C1F3E sub edi, eax
    if (int32_t(ua - ub) < 0) goto loc_002C1FD1;  // 002C1F40 js 0x002C1FD1
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 002C1F46 cvtsi2ss xmm0, edi
    if (!(c.xmm[0].f[0] >= F(c.esp + 0xCu))) goto loc_002C1F58;  // 002C1F4F jb 0x002C1F58
    c.eax = R32(c.esi + 0x4u);  // 002C1F51 mov eax, [esi+0x04]
    c.eax = c.eax + 1u;  // 002C1F54 inc eax
loc_002C1F55:
    W32(c.esi + 0x4u, c.eax);  // 002C1F55 mov [esi+0x04], eax
loc_002C1F58:
    if (int32_t(c.edi) < 0) goto loc_002C1F0C;  // 002C1F5A jl 0x002C1F0C
loc_002C1F5C:
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 002C1F5C cvtsi2ss xmm0, edi
    if (c.xmm[0].f[0] >= F(c.esp + 0xCu)) goto loc_002C1F0C;  // 002C1F65 jnb 0x002C1F0C
    c.edx = R32(c.esi + 0x4u);  // 002C1F67 mov edx, [esi+0x04]
    c.eax = c.edx + c.esi * 1 + 0x1Cu;  // 002C1F6A lea eax, [edx+esi*1+0x1C]
    c.edi = c.eax + 0x1u;  // 002C1F6E lea edi, [eax+0x01]
loc_002C1F71:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C1F71 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C1F73 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C1F71;  // 002C1F76 jnz 0x002C1F71
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002C1F78 movss xmm0, dword ptr [esp+0x0C]
    c.eax = c.eax - c.edi;  // 002C1F7E sub eax, edi
    c.edi = c.eax;  // 002C1F80 mov edi, eax
    c.eax = R32(c.esi);  // 002C1F82 mov eax, [esi]
    c.eax = c.eax - c.edx;  // 002C1F84 sub eax, edx
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esi + 0x8u, c.eax);  // 002C1F8D mov [esi+0x08], eax
    if (!(fa > fb)) goto loc_002C1FCA;  // 002C1F90 jbe 0x002C1FCA
loc_002C1F92:
    c.eax = R32(c.esi + 0x8u);  // 002C1F92 mov eax, [esi+0x08]
    if (int32_t(c.eax) >= int32_t(c.edi)) goto loc_002C1FCA;  // 002C1F97 jnl 0x002C1FCA
    c.ecx = R32(c.esp + 0x10u);  // 002C1F99 mov ecx, [esp+0x10]
    c.edx = R32(c.esi + 0x4u);  // 002C1F9D mov edx, [esi+0x04]
    c.eax = c.eax + 1u;  // 002C1FA0 inc eax
    Push(c, c.eax);  // 002C1FA1 push eax
    Push(c, c.ebp);  // 002C1FA2 push ebp
    Push(c, c.ecx);  // 002C1FA3 push ecx
    c.eax = c.edx + c.esi * 1 + 0x1Cu;  // 002C1FA4 lea eax, [edx+esi*1+0x1C]
    Push(c, c.ebx);  // 002C1FA8 push ebx
    Push(c, c.eax);  // 002C1FA9 push eax
    CallAt(c, R32(0x928570u), 0x002C1FB0);  // 002C1FAA call [0x00928570]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002C1FB0 movss xmm1, dword ptr [esp+0x20]
    c.esp = c.esp + 0x14u;  // 002C1FB6 add esp, 0x14
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002C1FB9 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002C1FC0 jbe 0x002C1FC5
        W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 002C1FC2 inc [esi+0x08]
    }
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002C1F92;  // 002C1FC8 jnbe 0x002C1F92
loc_002C1FCA:
    c.edi = Pop(c);  // 002C1FCA pop edi
    c.ebp = Pop(c);  // 002C1FCB pop ebp
    c.ebx = Pop(c);  // 002C1FCC pop ebx
    c.esp = c.esp + 0xCu;  // 002C1FCD add esp, 0x0C
    return Ret(c);  // 002C1FD0 ret
loc_002C1FD1:
    c.eax = R32(c.esi + 0x4u);  // 002C1FD1 mov eax, [esi+0x04]
    if (c.eax == 0) {  // 002C1FD6 jnz 0x002C1FDC
        c.edi = 0u;  // 002C1FD8 xor edi, edi
        goto loc_002C1F5C;  // 002C1FDA jmp 0x002C1F5C
    }
    c.eax = c.eax - 1u;  // 002C1FDC dec eax
    goto loc_002C1F55;  // 002C1FDD jmp 0x002C1F55
}
}  // namespace decomp

DECOMP_FUNC(002C1E00) { decomp::Field_AdjustScroll(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Net_UnregisterSessionKeys (00220DE0): the three session key ids of the Live object in the argument (+0x44dc, 8 bytes each, ret 4) unregistered (XNetUnregisterKey) and zeroed where not already zero; +0x44f4 cleared
void Net_UnregisterSessionKeys(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00220DE0 sub esp, 0x08
    Push(c, c.ebx);  // 00220DE3 push ebx
    c.eax = 0u;  // 00220DE4 xor eax, eax
    Push(c, c.ebp);  // 00220DE6 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00220DE7 mov ebp, [esp+0x14]
    W32(c.esp + 0x9u, c.eax);  // 00220DEB mov [esp+0x09], eax
    Push(c, c.esi);  // 00220DEF push esi
    W16(c.esp + 0x11u, uint16_t((c.eax & 0xFFFF)));  // 00220DF0 mov word ptr [esp+0x11], ax
    Push(c, c.edi);  // 00220DF5 push edi
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00220DF6 mov byte ptr [esp+0x10], 0x00
    W8(c.esp + 0x17u, uint8_t((c.eax & 0xFF)));  // 00220DFB mov byte ptr [esp+0x17], al
    c.ebp = c.ebp + 0x44DCu;  // 00220DFF add ebp, 0x44DC
    c.ebx = 0x3u;  // 00220E05 mov ebx, 0x03
    c.ebx = c.ebx;  // 00220E0A lea ebx, [ebx]
loc_00220E10:
    c.ecx = 0x2u;  // 00220E10 mov ecx, 0x02
    c.edi = c.ebp;  // 00220E15 mov edi, ebp
    c.esi = c.esp + 0x10u;  // 00220E17 lea esi, [esp+0x10]
    c.edx = 0u;  // 00220E1B xor edx, edx
    // 00220E1D repe cmpsd: the key's two words against the zero key (ecx the words left, as the game leaves it)
    ua = 0u;
    while (c.ecx != 0) {
        const uint32_t a = R32(c.esi), b = R32(c.edi);
        c.esi = c.esi + (c.df ? 0xFFFFFFFCu : 4u);
        c.edi = c.edi + (c.df ? 0xFFFFFFFCu : 4u);
        c.ecx = c.ecx - 1u;
        ua = (a != b) ? 1u : 0u;
        if (ua != 0) break;
    }
    if (ua != 0) {  // 00220E1F jz 0x00220E35
        Push(c, c.ebp);  // 00220E21 push ebp
        CallAt(c, 0x00399F2D, 0x00220E27);  // 00220E22 call 0x00399F2D
        c.eax = R32(c.esp + 0x10u);  // 00220E27 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 00220E2B mov ecx, [esp+0x14]
        W32(c.ebp, c.eax);  // 00220E2F mov [ebp], eax
        W32(c.ebp + 0x4u, c.ecx);  // 00220E32 mov [ebp+0x04], ecx
    }
    c.ebp = c.ebp + 0x8u;  // 00220E35 add ebp, 0x08
    c.ebx = c.ebx - 1u;  // 00220E38 dec ebx
    if (c.ebx != 0) goto loc_00220E10;  // 00220E39 jnz 0x00220E10
    c.edx = R32(c.esp + 0x1Cu);  // 00220E3B mov edx, [esp+0x1C]
    c.edi = Pop(c);  // 00220E3F pop edi
    c.esi = Pop(c);  // 00220E40 pop esi
    c.ebp = Pop(c);  // 00220E41 pop ebp
    W32(c.edx + 0x44F4u, 0x0u);  // 00220E42 mov dword ptr [edx+0x44F4], 0x00
    c.ebx = Pop(c);  // 00220E4C pop ebx
    c.esp = c.esp + 0x8u;  // 00220E4D add esp, 0x08
    return Ret(c, 0x4);  // 00220E50 ret 0x04
}

// Live_IsXuidMuted (00220FD0): whether the XUID at eax (two dwords) is in the mute list of the Live object ecx (count +0x44, 16-byte entries from +0x48); al 1 or 0
void Live_IsXuidMuted(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00220FD0 push ebx
    Push(c, c.esi);  // 00220FD1 push esi
    c.esi = c.ecx;  // 00220FD2 mov esi, ecx
    c.edx = R32(c.esi + 0x44u);  // 00220FD4 mov edx, [esi+0x44]
    c.ecx = 0u;  // 00220FD7 xor ecx, ecx
    ua = c.edx;
    Push(c, c.edi);  // 00220FDB push edi
    if (int32_t(ua) == 0) goto loc_00220FFB;  // 00220FDC jbe 0x00220FFB
    c.edi = R32(c.eax);  // 00220FDE mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00220FE0 mov ebx, [eax+0x04]
    c.eax = c.esi + 0x48u;  // 00220FE3 lea eax, [esi+0x48]
loc_00220FE6:
    c.esi = R32(c.eax);  // 00220FE6 mov esi, [eax]
    if (c.esi == c.edi) {  // 00220FEA jnz 0x00220FF3
        c.esi = R32(c.eax + 0x4u);  // 00220FEC mov esi, [eax+0x04]
        if (c.esi == c.ebx) goto loc_00221001;  // 00220FF1 jz 0x00221001
    }
    c.ecx = c.ecx + 1u;  // 00220FF3 inc ecx
    c.eax = c.eax + 0x10u;  // 00220FF4 add eax, 0x10
    if (c.ecx < c.edx) goto loc_00220FE6;  // 00220FF9 jb 0x00220FE6
loc_00220FFB:
    c.edi = Pop(c);  // 00220FFB pop edi
    c.esi = Pop(c);  // 00220FFC pop esi
    SetLow8(c.eax, 0u);  // 00220FFD xor al, al
    c.ebx = Pop(c);  // 00220FFF pop ebx
    return Ret(c);  // 00221000 ret
loc_00221001:
    c.edi = Pop(c);  // 00221001 pop edi
    c.esi = Pop(c);  // 00221002 pop esi
    SetLow8(c.eax, 0x1u);  // 00221003 mov al, 0x01
    c.ebx = Pop(c);  // 00221005 pop ebx
    return Ret(c);  // 00221006 ret
}

// Live_EmptyStub (00221450): an empty check of the Live result code in eax (compares and a jump table that all end in the same ret); only ecx is changed
void Live_EmptyStub(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (int32_t(c.eax) <= int32_t(0x80155106u)) goto loc_00221489;  // 00221455 jle 0x00221489
    if (int32_t(c.eax) <= 0) {  // 00221459 jnle 0x00221476
        if (c.eax == 0) goto loc_00221489;  // 0022145B jz 0x00221489
        c.ecx = c.eax + 0x7FEAAEF9u;  // 0022145D lea ecx, [eax+0x7FEAAEF9]
        if (c.ecx > 0x12u) goto loc_00221489;  // 00221466 jnbe 0x00221489
        c.ecx = uint32_t(R8(c.ecx + 0x221494u));  // 00221468 movzx ecx, byte ptr [ecx+0x221494]
        switch (R32(c.ecx * 4 + 0x22148Cu)) {  // 0022146F jmp [ecx*4+0x22148C]
        case 0x221489u: goto loc_00221489;
        default: return Jump(c, R32(c.ecx * 4 + 0x22148Cu));
        }
    }
    c.ecx = c.eax;  // 00221476 mov ecx, eax
    c.ecx = c.ecx - 1u;  // 00221478 dec ecx
    if (c.ecx == 0) goto loc_00221489;  // 00221479 jz 0x00221489
    ua = c.ecx; ub = 0x48Fu;
    c.ecx = c.ecx - 0x48Fu;  // 0022147B sub ecx, 0x48F
    if (ua == ub) goto loc_00221489;  // 00221481 jz 0x00221489
    c.ecx = c.ecx - 0x14FC60u;  // 00221483 sub ecx, 0x14FC60
loc_00221489:
    return Ret(c);  // 00221489 ret
}

// Voice_RemoveRemoteTalker (002219E0): the remote talker with the XUID at ecx removed from the voice object eax (15 talkers of 72 bytes from +0x3fd4): the talker count (+0x4408) lowered, unregistered from the voice engine (XHVEngine_UnregisterRemoteTalker on +0x4434) unless flagged 0x10003, removed from the voice list (+0x24, method +4), its own release (+0x18) called and the list refreshed (+8) when voice is on (+0x4428)
void Voice_RemoveRemoteTalker(X86Context& c) {
    c.edx = R32(c.ecx);  // 002219E0 mov edx, [ecx]
    Push(c, c.ebx);  // 002219E2 push ebx
    c.ebx = R32(c.ecx + 0x4u);  // 002219E3 mov ebx, [ecx+0x04]
    Push(c, c.ebp);  // 002219E6 push ebp
    Push(c, c.esi);  // 002219E7 push esi
    Push(c, c.edi);  // 002219E8 push edi
    c.edi = c.eax;  // 002219E9 mov edi, eax
    c.esi = 0u;  // 002219EB xor esi, esi
    c.eax = c.edi + 0x3FD4u;  // 002219ED lea eax, [edi+0x3FD4]
loc_002219F3:
    c.ebp = R32(c.eax);  // 002219F3 mov ebp, [eax]
    if (c.ebp == c.edx) {  // 002219F7 jnz 0x00221A00
        c.ebp = R32(c.eax + 0x4u);  // 002219F9 mov ebp, [eax+0x04]
        if (c.ebp == c.ebx) goto loc_00221A0E;  // 002219FE jz 0x00221A0E
    }
    c.esi = c.esi + 1u;  // 00221A00 inc esi
    c.eax = c.eax + 0x48u;  // 00221A01 add eax, 0x48
    if (int32_t(c.esi) < int32_t(0xFu)) goto loc_002219F3;  // 00221A07 jl 0x002219F3
    c.edi = Pop(c);  // 00221A09 pop edi
    c.esi = Pop(c);  // 00221A0A pop esi
    c.ebp = Pop(c);  // 00221A0B pop ebp
    c.ebx = Pop(c);  // 00221A0C pop ebx
    return Ret(c);  // 00221A0D ret
loc_00221A0E:
    W16(c.edi + 0x4408u, uint16_t(uint32_t(R16(c.edi + 0x4408u)) - 1u));  // 00221A0E dec word ptr [edi+0x4408]
    if ((R32(c.ecx + 0x8u) & 0x10003u) == 0) {  // 00221A1C jnz 0x00221A3F
        c.edx = R32(c.ecx);  // 00221A1E mov edx, [ecx]
        c.esp = c.esp - 0xCu;  // 00221A20 sub esp, 0x0C
        c.eax = c.esp;  // 00221A23 mov eax, esp
        W32(c.eax, c.edx);  // 00221A25 mov [eax], edx
        c.edx = R32(c.ecx + 0x4u);  // 00221A27 mov edx, [ecx+0x04]
        c.ecx = R32(c.ecx + 0x8u);  // 00221A2A mov ecx, [ecx+0x08]
        W32(c.eax + 0x4u, c.edx);  // 00221A2D mov [eax+0x04], edx
        c.edx = R32(c.edi + 0x4434u);  // 00221A30 mov edx, [edi+0x4434]
        Push(c, c.edx);  // 00221A36 push edx
        W32(c.eax + 0x8u, c.ecx);  // 00221A37 mov [eax+0x08], ecx
        CallAt(c, 0x000E0765, 0x00221A3F);  // 00221A3A call 0x000E0765
    }
    c.eax = R32(c.edi + 0x24u);  // 00221A3F mov eax, [edi+0x24]
    c.edx = R32(c.eax);  // 00221A42 mov edx, [eax]
    c.ecx = c.esi + c.esi * 8;  // 00221A44 lea ecx, [esi+esi*8]
    c.esi = c.edi + c.ecx * 8 + 0x3FD0u;  // 00221A47 lea esi, [edi+ecx*8+0x3FD0]
    Push(c, c.esi);  // 00221A4E push esi
    Push(c, c.eax);  // 00221A4F push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00221A53);  // 00221A50 call [edx+0x04]
    c.eax = R32(c.esi);  // 00221A53 mov eax, [esi]
    c.ecx = c.esi;  // 00221A55 mov ecx, esi
    CallAt(c, R32(c.eax + 0x18u), 0x00221A5A);  // 00221A57 call [eax+0x18]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4428u)));  // 00221A5A mov al, byte ptr [edi+0x4428]
    if ((c.eax & 0xFF) != 0) {  // 00221A62 jz 0x00221A6D
        c.edi = R32(c.edi + 0x24u);  // 00221A64 mov edi, [edi+0x24]
        c.ecx = R32(c.edi);  // 00221A67 mov ecx, [edi]
        Push(c, c.edi);  // 00221A69 push edi
        CallAt(c, R32(c.ecx + 0x8u), 0x00221A6D);  // 00221A6A call [ecx+0x08]
    }
    c.edi = Pop(c);  // 00221A6D pop edi
    c.esi = Pop(c);  // 00221A6E pop esi
    c.ebp = Pop(c);  // 00221A6F pop ebp
    c.ebx = Pop(c);  // 00221A70 pop ebx
    return Ret(c);  // 00221A71 ret
}

// Voice_SetRemoteTalkerMuted (00221CF0): a remote talker's mute byte set (the argument, ret 4) for the XUID at ecx among the 15 talkers (72 bytes each from +0x3fd4) of the voice object edx, for the local pad eax (pad 0 when +0x4470 is 1); then the playback priorities updated (0x2214b0)
void Voice_SetRemoteTalkerMuted(X86Context& c) {
    Push(c, c.ebx);  // 00221CF0 push ebx
    Push(c, c.esi);  // 00221CF1 push esi
    Push(c, c.edi);  // 00221CF2 push edi
    c.ebx = c.edx;  // 00221CF3 mov ebx, edx
    c.edi = c.eax;  // 00221CF5 mov edi, eax
    if (R32(c.ebx + 0x4470u) == 0x1u) {  // 00221CFE jnz 0x00221D02
        c.edi = 0u;  // 00221D00 xor edi, edi
    }
    c.edx = R32(c.ecx);  // 00221D02 mov edx, [ecx]
    c.esi = R32(c.ecx + 0x4u);  // 00221D04 mov esi, [ecx+0x04]
    c.eax = 0u;  // 00221D07 xor eax, eax
    c.ecx = c.ebx + 0x3FD4u;  // 00221D09 lea ecx, [ebx+0x3FD4]
loc_00221D10:
    if (c.edx == R32(c.ecx)) {  // 00221D12 jnz 0x00221D19
        if (c.esi == R32(c.ecx + 0x4u)) goto loc_00221D28;  // 00221D17 jz 0x00221D28
    }
    c.eax = c.eax + 1u;  // 00221D19 inc eax
    c.ecx = c.ecx + 0x48u;  // 00221D1A add ecx, 0x48
    if (int32_t(c.eax) < int32_t(0xFu)) goto loc_00221D10;  // 00221D20 jl 0x00221D10
    c.edi = Pop(c);  // 00221D22 pop edi
    c.esi = Pop(c);  // 00221D23 pop esi
    c.ebx = Pop(c);  // 00221D24 pop ebx
    return Ret(c, 0x4);  // 00221D25 ret 0x04
loc_00221D28:
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 00221D28 mov dl, byte ptr [esp+0x10]
    c.eax = c.eax + c.eax * 8;  // 00221D2C lea eax, [eax+eax*8]
    c.ecx = c.edi + c.eax * 8;  // 00221D2F lea ecx, [edi+eax*8]
    W8(c.ecx + c.ebx * 1 + 0x4010u, uint8_t((c.edx & 0xFF)));  // 00221D32 mov byte ptr [ecx+ebx*1+0x4010], dl
    CallAt(c, 0x002214B0, 0x00221D3E);  // 00221D39 call 0x002214B0
    c.edi = Pop(c);  // 00221D3E pop edi
    c.esi = Pop(c);  // 00221D3F pop esi
    c.ebx = Pop(c);  // 00221D40 pop ebx
    return Ret(c, 0x4);  // 00221D41 ret 0x04
}

// Live_StartPlayersFeature (00221DB0): the Live object edi's open tasks (four 12-byte slots from +0x443c) closed (XOnlineTaskClose), then the players feature started (CLiveEngine_StartFeature, 0x7d0090) for the pad ebx with its player block (pad * 0xfe8 + 0x30) and the argument (ret 4); +0x4428 set, the pad kept at +0x4430
void Live_StartPlayersFeature(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 00221DB0 sub esp, 0x1C
    Push(c, c.ebp);  // 00221DB3 push ebp
    Push(c, c.esi);  // 00221DB4 push esi
    c.esi = c.edi + 0x443Cu;  // 00221DB5 lea esi, [edi+0x443C]
    c.ebp = 0x4u;  // 00221DBB mov ebp, 0x04
loc_00221DC0:
    if (uint32_t(R8(c.esi)) != 0x0u) {  // 00221DC3 jz 0x00221DD8
        c.eax = R32(c.esi + 0x4u);  // 00221DC5 mov eax, [esi+0x04]
        Push(c, c.eax);  // 00221DC8 push eax
        CallAt(c, 0x00379E8B, 0x00221DCE);  // 00221DC9 call 0x00379E8B
        W32(c.esi + 0x4u, 0x0u);  // 00221DCE mov dword ptr [esi+0x04], 0x00
        W8(c.esi, uint8_t(0x0u));  // 00221DD5 mov byte ptr [esi], 0x00
    }
    c.esi = c.esi + 0xCu;  // 00221DD8 add esi, 0x0C
    c.ebp = c.ebp - 1u;  // 00221DDB dec ebp
    if (c.ebp != 0) goto loc_00221DC0;  // 00221DDC jnz 0x00221DC0
    c.ecx = 0u;  // 00221DDE xor ecx, ecx
    W32(c.esp + 0xCu, c.ecx);  // 00221DE0 mov [esp+0x0C], ecx
    W32(c.esp + 0x10u, c.ecx);  // 00221DE4 mov [esp+0x10], ecx
    c.edx = c.ebx;  // 00221DE8 mov edx, ebx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0xFE8u));  // 00221DEA imul edx, edx, 0xFE8
    W32(c.esp + 0x14u, c.ecx);  // 00221DF0 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.ecx);  // 00221DF4 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.ecx);  // 00221DF8 mov [esp+0x1C], ecx
    c.eax = 0u;  // 00221DFC xor eax, eax
    W32(c.esp + 0x20u, c.ecx);  // 00221DFE mov [esp+0x20], ecx
    c.ecx = c.edx + c.edi * 1 + 0x30u;  // 00221E02 lea ecx, [edx+edi*1+0x30]
    c.edx = R32(c.esp + 0x28u);  // 00221E06 mov edx, [esp+0x28]
    W32(c.esp + 0x14u, c.eax);  // 00221E0A mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.eax);  // 00221E0E mov [esp+0x18], eax
    c.eax = c.esp + 0x8u;  // 00221E12 lea eax, [esp+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 00221E16 mov [esp+0x10], ecx
    c.ecx = R32(0x7D0090u);  // 00221E1A mov ecx, [0x007D0090]
    Push(c, c.eax);  // 00221E20 push eax
    W32(c.esp + 0x20u, c.edx);  // 00221E21 mov [esp+0x20], edx
    c.edx = R32(c.edi + 0x14u);  // 00221E25 mov edx, [edi+0x14]
    Push(c, c.ecx);  // 00221E28 push ecx
    Push(c, c.edx);  // 00221E29 push edx
    W8(c.edi + 0x4428u, uint8_t(0x1u));  // 00221E2A mov byte ptr [edi+0x4428], 0x01
    W32(c.esp + 0x18u, c.ebx);  // 00221E31 mov [esp+0x18], ebx
    W32(c.esp + 0x14u, 0x1Cu);  // 00221E35 mov dword ptr [esp+0x14], 0x1C
    W32(c.esp + 0x2Cu, 0x3u);  // 00221E3D mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x000D4D25, 0x00221E4A);  // 00221E45 call 0x000D4D25
    c.esi = Pop(c);  // 00221E4A pop esi
    W32(c.edi + 0x4430u, c.ebx);  // 00221E4B mov [edi+0x4430], ebx
    c.ebp = Pop(c);  // 00221E51 pop ebp
    c.esp = c.esp + 0x1Cu;  // 00221E52 add esp, 0x1C
    return Ret(c, 0x4);  // 00221E55 ret 0x04
}

// Live_StartLogonFeature (00221F30): the Live manager esi put in logon mode (+0x4470 = 3, +0x446c cleared): the pads of the mask edi listed (to 16, -terminated) in an 0x54-byte feature block with the argument (ret 4), the logon feature started (CLiveEngine_StartFeature, 0x7d0018) and +4 set
void Live_StartLogonFeature(X86Context& c) {
    c.esp = c.esp - 0x54u;  // 00221F30 sub esp, 0x54
    c.eax = 0x3u;  // 00221F33 mov eax, 0x03
    W32(c.esi + 0x4470u, c.eax);  // 00221F38 mov [esi+0x4470], eax
    W32(c.esp + 0x4u, c.eax);  // 00221F3E mov [esp+0x04], eax
    c.eax = R32(c.esp + 0x58u);  // 00221F42 mov eax, [esp+0x58]
    c.edx = 0u;  // 00221F46 xor edx, edx
    W32(c.esp + 0x50u, c.eax);  // 00221F48 mov [esp+0x50], eax
    c.eax = 0u;  // 00221F4C xor eax, eax
    W32(c.esi + 0x446Cu, c.edx);  // 00221F4E mov [esi+0x446C], edx
    W32(c.esp + 0x8u, 0x1u);  // 00221F54 mov dword ptr [esp+0x08], 0x01
    W32(c.esp, 0x54u);  // 00221F5C mov dword ptr [esp], 0x54
    W32(c.esp + 0x4Cu, c.edx);  // 00221F63 mov [esp+0x4C], edx
    c.ecx = 0u;  // 00221F67 xor ecx, ecx
    Push(c, c.ebp);  // 00221F69 push ebp
    c.ebx = c.ebx;  // 00221F6A lea ebx, [ebx]
loc_00221F70:
    c.ebp = 0x1u;  // 00221F70 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00221F75 shl ebp, cl
    if ((c.edi & c.ebp) != 0) {  // 00221F79 jz 0x00221F83
        c.ebp = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00221F7B movsx ebp, ax
        W32(c.esp + c.ebp * 4 + 0x10u, c.ecx);  // 00221F7E mov [esp+ebp*4+0x10], ecx
        c.eax = c.eax + 1u;  // 00221F82 inc eax
    }
    c.ecx = c.ecx + 1u;  // 00221F83 inc ecx
    if (c.ecx < 0x10u) goto loc_00221F70;  // 00221F87 jb 0x00221F70
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00221F89 movsx ecx, ax
    c.eax = R32(0x7D0018u);  // 00221F8C mov eax, [0x007D0018]
    W32(c.esp + c.ecx * 4 + 0x10u, c.edx);  // 00221F91 mov [esp+ecx*4+0x10], edx
    c.ecx = R32(c.esi + 0x14u);  // 00221F95 mov ecx, [esi+0x14]
    c.edx = c.esp + 0x4u;  // 00221F98 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00221F9C push edx
    Push(c, c.eax);  // 00221F9D push eax
    Push(c, c.ecx);  // 00221F9E push ecx
    CallAt(c, 0x000D4D25, 0x00221FA4);  // 00221F9F call 0x000D4D25
    W32(c.esi + 0x4u, 0x1u);  // 00221FA4 mov dword ptr [esi+0x04], 0x01
    c.ebp = Pop(c);  // 00221FAB pop ebp
    c.esp = c.esp + 0x54u;  // 00221FAC add esp, 0x54
    return Ret(c, 0x4);  // 00221FAF ret 0x04
}

// LiveMgr_SetInput (002220E0): (pad, value, ret 8): the Live engine's input set (CLiveEngine_SetInput on +0x14), for all four pads when the manager is in single mode (+0x4470 is 1); returns bit 4 of +0x442c
void LiveMgr_SetInput(X86Context& c) {
    Push(c, c.edi);  // 002220E0 push edi
    c.edi = c.ecx;  // 002220E1 mov edi, ecx
    if (R32(c.edi + 0x4470u) != 0x1u) goto loc_00222117;  // 002220EA jnz 0x00222117
    Push(c, c.ebx);  // 002220EC push ebx
    c.ebx = R32(c.esp + 0x10u);  // 002220ED mov ebx, [esp+0x10]
    Push(c, c.esi);  // 002220F1 push esi
    c.esi = 0u;  // 002220F2 xor esi, esi
loc_002220F4:
    c.eax = R32(c.edi + 0x14u);  // 002220F4 mov eax, [edi+0x14]
    Push(c, c.ebx);  // 002220F7 push ebx
    Push(c, c.esi);  // 002220F8 push esi
    Push(c, c.eax);  // 002220F9 push eax
    CallAt(c, 0x000D35A9, 0x002220FF);  // 002220FA call 0x000D35A9
    c.esi = c.esi + 1u;  // 002220FF inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_002220F4;  // 00222103 jl 0x002220F4
    c.eax = R32(c.edi + 0x442Cu);  // 00222105 mov eax, [edi+0x442C]
    c.esi = Pop(c);  // 0022210B pop esi
    c.ebx = Pop(c);  // 0022210C pop ebx
    c.eax = c.eax >> 4u;  // 0022210D shr eax, 0x04
    c.eax = c.eax & 0x1u;  // 00222110 and eax, 0x01
    c.edi = Pop(c);  // 00222113 pop edi
    return Ret(c, 0x8);  // 00222114 ret 0x08
loc_00222117:
    c.ecx = R32(c.esp + 0xCu);  // 00222117 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0022211B mov edx, [esp+0x08]
    c.eax = R32(c.edi + 0x14u);  // 0022211F mov eax, [edi+0x14]
    Push(c, c.ecx);  // 00222122 push ecx
    Push(c, c.edx);  // 00222123 push edx
    Push(c, c.eax);  // 00222124 push eax
    CallAt(c, 0x000D35A9, 0x0022212A);  // 00222125 call 0x000D35A9
    c.eax = R32(c.edi + 0x442Cu);  // 0022212A mov eax, [edi+0x442C]
    c.eax = c.eax >> 4u;  // 00222130 shr eax, 0x04
    c.eax = c.eax & 0x1u;  // 00222133 and eax, 0x01
    c.edi = Pop(c);  // 00222136 pop edi
    return Ret(c, 0x8);  // 00222137 ret 0x08
}

// Live_LogOff (00223380): the Live manager esi logged off: its state (+4) cleared, the engine logged off (CLiveEngine_LogOff 0xd35bd on +0x14), the local talkers registered again (0x222aa0), its own +0x4c method called and +0xc cleared
void Live_LogOff(X86Context& c) {
    c.eax = R32(c.esi + 0x14u);  // 00223380 mov eax, [esi+0x14]
    Push(c, c.eax);  // 00223383 push eax
    W32(c.esi + 0x4u, 0x0u);  // 00223384 mov dword ptr [esi+0x04], 0x00
    CallAt(c, 0x000D35BD, 0x00223390);  // 0022338B call 0x000D35BD
    c.eax = c.esi;  // 00223390 mov eax, esi
    CallAt(c, 0x00222AA0, 0x00223397);  // 00223392 call 0x00222AA0
    c.edx = R32(c.esi);  // 00223397 mov edx, [esi]
    c.ecx = c.esi;  // 00223399 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4Cu), 0x0022339E);  // 0022339B call [edx+0x4C]
    W32(c.esi + 0xCu, 0x0u);  // 0022339E mov dword ptr [esi+0x0C], 0x00
    return Ret(c);  // 002233A5 ret
}

// LiveMgr_Dtor (002248B0): the Live manager eax destroyed: its table set to the base's (0x83c738), its three COM objects (+0x20, +0x18, +0x1c) released through their tables, its D3D resource (+0x28) released, its Live engine (+0x14) released and 0x95f6fc cleared
void LiveMgr_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002248B0 push esi
    c.esi = c.eax;  // 002248B1 mov esi, eax
    c.eax = R32(c.esi + 0x20u);  // 002248B3 mov eax, [esi+0x20]
    ua = c.eax;
    W32(c.esi, 0x83C738u);  // 002248B8 mov dword ptr [esi], 0x83C738
    if (ua != 0) {  // 002248BE jz 0x002248C5
        c.ecx = R32(c.eax);  // 002248C0 mov ecx, [eax]
        Push(c, c.eax);  // 002248C2 push eax
        CallAt(c, R32(c.ecx), 0x002248C5);  // 002248C3 call [ecx]
    }
    c.eax = R32(c.esi + 0x28u);  // 002248C5 mov eax, [esi+0x28]
    if (c.eax != 0) {  // 002248CA jz 0x002248D2
        Push(c, c.eax);  // 002248CC push eax
        CallAt(c, 0x003E7EF0, 0x002248D2);  // 002248CD call 0x003E7EF0
    }
    c.eax = R32(c.esi + 0x18u);  // 002248D2 mov eax, [esi+0x18]
    if (c.eax != 0) {  // 002248D7 jz 0x002248DE
        c.edx = R32(c.eax);  // 002248D9 mov edx, [eax]
        Push(c, c.eax);  // 002248DB push eax
        CallAt(c, R32(c.edx), 0x002248DE);  // 002248DC call [edx]
    }
    c.eax = R32(c.esi + 0x1Cu);  // 002248DE mov eax, [esi+0x1C]
    if (c.eax != 0) {  // 002248E3 jz 0x002248EA
        c.ecx = R32(c.eax);  // 002248E5 mov ecx, [eax]
        Push(c, c.eax);  // 002248E7 push eax
        CallAt(c, R32(c.ecx), 0x002248EA);  // 002248E8 call [ecx]
    }
    c.esi = R32(c.esi + 0x14u);  // 002248EA mov esi, [esi+0x14]
    if (c.esi != 0) {  // 002248EF jz 0x002248F7
        Push(c, c.esi);  // 002248F1 push esi
        CallAt(c, 0x000D4637, 0x002248F7);  // 002248F2 call 0x000D4637
    }
    W32(0x95F6FCu, 0x0u);  // 002248F7 mov dword ptr [0x0095F6FC], 0x00
    c.esi = Pop(c);  // 00224901 pop esi
    return Ret(c);  // 00224902 ret
}

// Loc_ParseStringBuffer (002D8960): a localized strings buffer parsed: its reader begun (Loc_BeginStringFile, 0x95fe70), each line read (Loc_ReadLine into a 16 KB frame buffer) and parsed (Loc_ParseStringFile) until one is done; at the buffer's end without one, a Truncated file / ENDMARKER error string made (va)
void Loc_ParseStringBuffer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x4008u;  // 002D8960 mov eax, 0x4008
    CallAt(c, 0x001F0FB0, 0x002D896A);  // 002D8965 call 0x001F0FB0
    c.eax = R32(c.esp + 0x400Cu);  // 002D896A mov eax, [esp+0x400C]
    Push(c, c.ebx);  // 002D8971 push ebx
    Push(c, c.esi);  // 002D8972 push esi
    Push(c, c.edi);  // 002D8973 push edi
    Push(c, 0x0u);  // 002D8974 push 0x00
    c.edi = 0x95FE70u;  // 002D8976 mov edi, 0x95FE70
    CallAt(c, 0x002C5A00, 0x002D8980);  // 002D897B call 0x002C5A00
    c.eax = R32(c.esp + 0x401Cu);  // 002D8980 mov eax, [esp+0x401C]
    c.esi = 0u;  // 002D8987 xor esi, esi
    W32(c.esp + 0xCu, c.eax);  // 002D8989 mov [esp+0x0C], eax
    c.ecx = c.ecx;  // 002D898D lea ecx, [ecx]
loc_002D8990:
    Push(c, 0x95FE70u);  // 002D8990 push 0x95FE70
    c.ebx = c.esp + 0x18u;  // 002D8995 lea ebx, [esp+0x18]
    c.eax = c.esp + 0x10u;  // 002D8999 lea eax, [esp+0x10]
    CallAt(c, 0x002AF930, 0x002D89A2);  // 002D899D call 0x002AF930
    if (c.eax == 0) goto loc_002D89DE;  // 002D89A4 jz 0x002D89DE
    c.eax = c.ebx;  // 002D89A6 mov eax, ebx
    c.edx = c.eax + 0x1u;  // 002D89A8 lea edx, [eax+0x01]
    goto loc_002D89B0;  // 002D89AB jmp 0x002D89B0
loc_002D89B0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002D89B0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002D89B2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002D89B0;  // 002D89B5 jnz 0x002D89B0
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 002D89B7 sub eax, edx
    W32(c.esp + 0x10u, c.eax);  // 002D89B9 mov [esp+0x10], eax
    if (ua != ub) {  // 002D89BD jz 0x002D89D0
        c.ecx = c.esp + 0x14u;  // 002D89BF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 002D89C3 push ecx
        c.ebx = 0x95FE70u;  // 002D89C4 mov ebx, 0x95FE70
        CallAt(c, 0x002D0080, 0x002D89CE);  // 002D89C9 call 0x002D0080
        c.esi = c.eax;  // 002D89CE mov esi, eax
    }
    if (c.esi == 0) goto loc_002D8990;  // 002D89D2 jz 0x002D8990
    c.edi = Pop(c);  // 002D89D4 pop edi
    c.esi = Pop(c);  // 002D89D5 pop esi
    c.ebx = Pop(c);  // 002D89D6 pop ebx
    c.esp = c.esp + 0x4008u;  // 002D89D7 add esp, 0x4008
    return Ret(c);  // 002D89DD ret
loc_002D89DE:
    if (c.esi != 0) goto loc_002D89FD;  // 002D89E0 jnz 0x002D89FD
    c.eax = R32(0x95FE70u);  // 002D89E2 mov eax, [0x0095FE70]
    if (c.eax != 0) goto loc_002D89FD;  // 002D89E9 jnz 0x002D89FD
    Push(c, 0x833308u);  // 002D89EB push 0x833308
    Push(c, 0x833244u);  // 002D89F0 push 0x833244
    CallAt(c, 0x002A93D0, 0x002D89FA);  // 002D89F5 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002D89FA add esp, 0x08
loc_002D89FD:
    c.edi = Pop(c);  // 002D89FD pop edi
    c.esi = Pop(c);  // 002D89FE pop esi
    c.ebx = Pop(c);  // 002D89FF pop ebx
    c.esp = c.esp + 0x4008u;  // 002D8A00 add esp, 0x4008
    return Ret(c);  // 002D8A06 ret
}

// SCR_DrawScreenField (002F1D90): the screen drawn by the client state 0x92bdf0 (begin frame [0x928548]): 0 the console (+g_reloading 0 and the voice attenuation cleared), 1 the front end's movie and menus (0x95f8d0), 2 the game (CG_DrawActiveFrame), 5 nothing, any other an error; then the front end's movie and menus over it
void SCR_DrawScreenField(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 002F1D90 push 0x00
    CallAt(c, R32(0x928548u), 0x002F1D98);  // 002F1D92 call [0x00928548]
    c.eax = R32(0x92BDF0u);  // 002F1D98 mov eax, [0x0092BDF0]
    c.esp = c.esp + 0x4u;  // 002F1D9D add esp, 0x04
    if (c.eax == 0x5u) goto loc_002F1E51;  // 002F1DA3 jz 0x002F1E51
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 002F1DA9 sub eax, 0x00
    Push(c, c.esi);  // 002F1DAC push esi
    if (ua != ub) {  // 002F1DAD jz 0x002F1E07
        c.eax = c.eax - 1u;  // 002F1DAF dec eax
        if (c.eax != 0) {  // 002F1DB0 jz 0x002F1DDF
            c.eax = c.eax - 1u;  // 002F1DB2 dec eax
            if (c.eax != 0) {  // 002F1DB3 jz 0x002F1DC6
                Push(c, 0x833FF8u);  // 002F1DB5 push 0x833FF8
                Push(c, 0x0u);  // 002F1DBA push 0x00
                CallAt(c, 0x002938F0, 0x002F1DC1);  // 002F1DBC call 0x002938F0
                c.esp = c.esp + 0x8u;  // 002F1DC1 add esp, 0x08
                goto loc_002F1E2A;  // 002F1DC4 jmp 0x002F1E2A
            }
            c.eax = R32(0x92BE94u);  // 002F1DC6 mov eax, [0x0092BE94]
            c.ecx = R32(0x9606B0u);  // 002F1DCB mov ecx, [0x009606B0]
            Push(c, c.eax);  // 002F1DD1 push eax
            Push(c, 0x0u);  // 002F1DD2 push 0x00
            Push(c, 0x0u);  // 002F1DD4 push 0x00
            c.eax = 0u;  // 002F1DD6 xor eax, eax
            CallAt(c, 0x0028B340, 0x002F1DDD);  // 002F1DD8 call 0x0028B340
            goto loc_002F1E27;  // 002F1DDD jmp 0x002F1E27
        }
        SetLow8(c.eax, uint32_t(R8(0x95F919u)));  // 002F1DDF mov al, byte ptr [0x0095F919]
        if ((c.eax & 0xFF) != 0) {  // 002F1DE6 jz 0x002F1DF2
            c.esi = 0x95F8D0u;  // 002F1DE8 mov esi, 0x95F8D0
            CallAt(c, 0x003153D0, 0x002F1DF2);  // 002F1DED call 0x003153D0
        }
        SetLow8(c.eax, uint32_t(R8(0x95F918u)));  // 002F1DF2 mov al, byte ptr [0x0095F918]
        if ((c.eax & 0xFF) == 0) goto loc_002F1E2A;  // 002F1DF9 jz 0x002F1E2A
        c.esi = 0x95F8D0u;  // 002F1DFB mov esi, 0x95F8D0
        CallAt(c, 0x00315440, 0x002F1E05);  // 002F1E00 call 0x00315440
        goto loc_002F1E2A;  // 002F1E05 jmp 0x002F1E2A
    }
    W32(0x92BDF4u, 0x2u);  // 002F1E07 mov dword ptr [0x0092BDF4], 0x02
    CallAt(c, 0x000C53B0, 0x002F1E16);  // 002F1E11 call 0x000C53B0
    Push(c, 0x1u);  // 002F1E16 push 0x01
    Push(c, 0x82E098u);  // 002F1E18 push 0x82E098
    Push(c, 0x82C89Cu);  // 002F1E1D push 0x82C89C
    CallAt(c, 0x0029C030, 0x002F1E27);  // 002F1E22 call 0x0029C030
loc_002F1E27:
    c.esp = c.esp + 0xCu;  // 002F1E27 add esp, 0x0C
loc_002F1E2A:
    SetLow8(c.eax, uint32_t(R8(0x95F919u)));  // 002F1E2A mov al, byte ptr [0x0095F919]
    if ((c.eax & 0xFF) != 0) {  // 002F1E31 jz 0x002F1E3D
        c.esi = 0x95F8D0u;  // 002F1E33 mov esi, 0x95F8D0
        CallAt(c, 0x003153D0, 0x002F1E3D);  // 002F1E38 call 0x003153D0
    }
    SetLow8(c.eax, uint32_t(R8(0x95F918u)));  // 002F1E3D mov al, byte ptr [0x0095F918]
    if ((c.eax & 0xFF) != 0) {  // 002F1E44 jz 0x002F1E50
        c.esi = 0x95F8D0u;  // 002F1E46 mov esi, 0x95F8D0
        CallAt(c, 0x00315440, 0x002F1E50);  // 002F1E4B call 0x00315440
    }
    c.esi = Pop(c);  // 002F1E50 pop esi
loc_002F1E51:
    return Ret(c);  // 002F1E51 ret
}
}  // namespace decomp

DECOMP_FUNC(00220DE0) { decomp::Net_UnregisterSessionKeys(ctx); }
DECOMP_FUNC(00220FD0) { decomp::Live_IsXuidMuted(ctx); }
DECOMP_FUNC(00221450) { decomp::Live_EmptyStub(ctx); }
DECOMP_FUNC(002219E0) { decomp::Voice_RemoveRemoteTalker(ctx); }
DECOMP_FUNC(00221CF0) { decomp::Voice_SetRemoteTalkerMuted(ctx); }
DECOMP_FUNC(00221DB0) { decomp::Live_StartPlayersFeature(ctx); }
DECOMP_FUNC(00221F30) { decomp::Live_StartLogonFeature(ctx); }
DECOMP_FUNC(002220E0) { decomp::LiveMgr_SetInput(ctx); }
DECOMP_FUNC(00223380) { decomp::Live_LogOff(ctx); }
DECOMP_FUNC(002248B0) { decomp::LiveMgr_Dtor(ctx); }
DECOMP_FUNC(002D8960) { decomp::Loc_ParseStringBuffer(ctx); }
DECOMP_FUNC(002F1D90) { decomp::SCR_DrawScreenField(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Net_RegisterSessionKey (00220E60): a session key (the XNKID and key in the arguments, ret 0xc) registered with the Live object (the first argument): 0 when its id is already one of the three (+0x44dc); else the slot +0x44f4 (round robin of three) unregistered when in use (XNetUnregisterKey), given the id and registered (XNetRegisterKey); returns its result
void Net_RegisterSessionKey(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00220E60 sub esp, 0x08
    Push(c, c.ebx);  // 00220E63 push ebx
    Push(c, c.ebp);  // 00220E64 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00220E65 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 00220E69 push esi
    Push(c, c.edi);  // 00220E6A push edi
    c.edx = 0u;  // 00220E6B xor edx, edx
    c.eax = c.ebp + 0x44DCu;  // 00220E6D lea eax, [ebp+0x44DC]
loc_00220E73:
    c.esi = R32(c.esp + 0x20u);  // 00220E73 mov esi, [esp+0x20]
    c.ecx = 0x2u;  // 00220E77 mov ecx, 0x02
    c.edi = c.eax;  // 00220E7C mov edi, eax
    c.ebx = 0u;  // 00220E7E xor ebx, ebx
    // repe cmpsd: [esi] against [edi] while equal (ecx the words left, as the game leaves it)
    ua = 0u;
    while (c.ecx != 0) {
        const uint32_t a = R32(c.esi), b = R32(c.edi);
        c.esi = c.esi + (c.df ? 0xFFFFFFFCu : 4u);
        c.edi = c.edi + (c.df ? 0xFFFFFFFCu : 4u);
        c.ecx = c.ecx - 1u;
        ua = (a != b) ? 1u : 0u;
        if (ua != 0) break;
    }
    if (ua != 0) {  // 00220E82 jz 0x00220F14
        c.edx = c.edx + 1u;  // 00220E88 inc edx
        c.eax = c.eax + 0x8u;  // 00220E89 add eax, 0x08
        if (int32_t(c.edx) < int32_t(0x3u)) goto loc_00220E73;  // 00220E8F jl 0x00220E73
        c.ecx = R32(c.ebp + 0x44F4u);  // 00220E91 mov ecx, [ebp+0x44F4]
        c.eax = 0u;  // 00220E97 xor eax, eax
        W32(c.esp + 0x11u, c.eax);  // 00220E99 mov [esp+0x11], eax
        W16(c.esp + 0x15u, uint16_t((c.eax & 0xFFFF)));  // 00220E9D mov word ptr [esp+0x15], ax
        W8(c.esp + 0x17u, uint8_t((c.eax & 0xFF)));  // 00220EA2 mov byte ptr [esp+0x17], al
        c.eax = c.ebp + c.ecx * 8 + 0x44DCu;  // 00220EA6 lea eax, [ebp+ecx*8+0x44DC]
        c.ecx = 0x2u;  // 00220EAD mov ecx, 0x02
        c.edi = c.eax;  // 00220EB2 mov edi, eax
        c.esi = c.esp + 0x10u;  // 00220EB4 lea esi, [esp+0x10]
        c.edx = 0u;  // 00220EB8 xor edx, edx
        W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00220EBA mov byte ptr [esp+0x10], bl
        // repe cmpsd: [esi] against [edi] while equal (ecx the words left, as the game leaves it)
        ua = 0u;
        while (c.ecx != 0) {
            const uint32_t a = R32(c.esi), b = R32(c.edi);
            c.esi = c.esi + (c.df ? 0xFFFFFFFCu : 4u);
            c.edi = c.edi + (c.df ? 0xFFFFFFFCu : 4u);
            c.ecx = c.ecx - 1u;
            ua = (a != b) ? 1u : 0u;
            if (ua != 0) break;
        }
        if (ua != 0) {  // 00220EC0 jz 0x00220EC8
            Push(c, c.eax);  // 00220EC2 push eax
            CallAt(c, 0x00399F2D, 0x00220EC8);  // 00220EC3 call 0x00399F2D
        }
        c.eax = R32(c.esp + 0x20u);  // 00220EC8 mov eax, [esp+0x20]
        c.edx = R32(c.eax);  // 00220ECC mov edx, [eax]
        c.ecx = R32(c.ebp + 0x44F4u);  // 00220ECE mov ecx, [ebp+0x44F4]
        W32(c.ebp + c.ecx * 8 + 0x44DCu, c.edx);  // 00220ED4 mov [ebp+ecx*8+0x44DC], edx
        c.edx = R32(c.eax + 0x4u);  // 00220EDB mov edx, [eax+0x04]
        W32(c.ebp + c.ecx * 8 + 0x44E0u, c.edx);  // 00220EDE mov [ebp+ecx*8+0x44E0], edx
        c.edx = R32(c.ebp + 0x44F4u);  // 00220EE5 mov edx, [ebp+0x44F4]
        c.edx = c.edx + 1u;  // 00220EEB inc edx
        c.ecx = c.edx;  // 00220EEC mov ecx, edx
        ua = c.ecx; ub = 0x3u;
        W32(c.ebp + 0x44F4u, c.edx);  // 00220EF1 mov [ebp+0x44F4], edx
        if (int32_t(ua) >= int32_t(ub)) {  // 00220EF7 jl 0x00220EFF
            W32(c.ebp + 0x44F4u, c.ebx);  // 00220EF9 mov [ebp+0x44F4], ebx
        }
        c.ecx = R32(c.esp + 0x24u);  // 00220EFF mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 00220F03 push ecx
        Push(c, c.eax);  // 00220F04 push eax
        CallAt(c, 0x00399F22, 0x00220F0A);  // 00220F05 call 0x00399F22
        c.edi = Pop(c);  // 00220F0A pop edi
        c.esi = Pop(c);  // 00220F0B pop esi
        c.ebp = Pop(c);  // 00220F0C pop ebp
        c.ebx = Pop(c);  // 00220F0D pop ebx
        c.esp = c.esp + 0x8u;  // 00220F0E add esp, 0x08
        return Ret(c, 0xC);  // 00220F11 ret 0x0C
    }
    c.edi = Pop(c);  // 00220F14 pop edi
    c.esi = Pop(c);  // 00220F15 pop esi
    c.ebp = Pop(c);  // 00220F16 pop ebp
    c.eax = 0u;  // 00220F17 xor eax, eax
    c.ebx = Pop(c);  // 00220F19 pop ebx
    c.esp = c.esp + 0x8u;  // 00220F1A add esp, 0x08
    return Ret(c, 0xC);  // 00220F1D ret 0x0C
}

// Voice_IsTalkerTalking (002217D0): whether the talker with the XUID in the arguments (ret 0xc) is talking to the local pad eax (pad 0 in single mode) of the voice object ecx: the pad must be signed in and voice-capable, the voice engine say so (XHVEngine_IsTalking) and one of the 15 remote talkers match it, unmuted both ways; al 1 or 0
void Voice_IsTalkerTalking(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002217D0 push ebx
    Push(c, c.ebp);  // 002217D1 push ebp
    Push(c, c.esi);  // 002217D2 push esi
    Push(c, c.edi);  // 002217D3 push edi
    c.esi = c.ecx;  // 002217D4 mov esi, ecx
    c.edi = c.eax;  // 002217D6 mov edi, eax
    if (R32(c.esi + 0x4470u) == 0x1u) {  // 002217DF jnz 0x002217E3
        c.edi = 0u;  // 002217E1 xor edi, edi
    }
    c.eax = c.edi;  // 002217E3 mov eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 002217E5 imul eax, eax, 0xFE8
    c.ecx = R32(c.eax + c.esi * 1 + 0x64u);  // 002217EB mov ecx, [eax+esi*1+0x64]
    ua = c.ecx; ub = 0x2u;
    c.eax = c.eax + c.esi * 1 + 0x30u;  // 002217F2 lea eax, [eax+esi*1+0x30]
    if (ua == ub) goto loc_00221863;  // 002217F6 jz 0x00221863
    if ((R32(c.eax + 0xCu) & 0x10003u) != 0) goto loc_00221863;  // 002217FF jnz 0x00221863
    c.ebx = R32(c.esp + 0x14u);  // 00221801 mov ebx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00221805 mov edx, [esp+0x18]
    c.eax = R32(c.esi + 0x4434u);  // 00221809 mov eax, [esi+0x4434]
    c.ebp = R32(c.esp + 0x1Cu);  // 0022180F mov ebp, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 00221813 sub esp, 0x0C
    c.ecx = c.esp;  // 00221816 mov ecx, esp
    W32(c.ecx, c.ebx);  // 00221818 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.edx);  // 0022181A mov [ecx+0x04], edx
    Push(c, c.eax);  // 0022181D push eax
    W32(c.ecx + 0x8u, c.ebp);  // 0022181E mov [ecx+0x08], ebp
    CallAt(c, 0x000E07A5, 0x00221826);  // 00221821 call 0x000E07A5
    if (c.eax == 0) goto loc_00221863;  // 00221828 jz 0x00221863
    c.ecx = 0u;  // 0022182A xor ecx, ecx
    c.eax = c.esi + 0x3FD0u;  // 0022182C lea eax, [esi+0x3FD0]
loc_00221832:
    if (c.ebx != R32(c.eax + 0x4u)) goto loc_0022185A;  // 00221835 jnz 0x0022185A
    c.edx = R32(c.esp + 0x18u);  // 00221837 mov edx, [esp+0x18]
    if (c.edx != R32(c.eax + 0x8u)) goto loc_0022185A;  // 0022183E jnz 0x0022185A
    c.edx = R32(c.eax + 0xCu);  // 00221840 mov edx, [eax+0x0C]
    c.edx = c.edx ^ c.ebp;  // 00221843 xor edx, ebp
    if (((c.edx & 0xFF) & 0x3u) != 0) goto loc_0022185A;  // 00221848 jnz 0x0022185A
    SetLow8(c.edx, uint32_t(R8(c.eax + c.edi * 1 + 0x44u)));  // 0022184A mov dl, byte ptr [eax+edi*1+0x44]
    if ((c.edx & 0xFF) != 0) goto loc_0022185A;  // 00221850 jnz 0x0022185A
    SetLow8(c.edx, uint32_t(R8(c.eax + c.edi * 1 + 0x40u)));  // 00221852 mov dl, byte ptr [eax+edi*1+0x40]
    if ((c.edx & 0xFF) == 0) goto loc_0022186C;  // 00221858 jz 0x0022186C
loc_0022185A:
    c.ecx = c.ecx + 1u;  // 0022185A inc ecx
    c.eax = c.eax + 0x48u;  // 0022185B add eax, 0x48
    if (int32_t(c.ecx) < int32_t(0xFu)) goto loc_00221832;  // 00221861 jl 0x00221832
loc_00221863:
    SetLow8(c.eax, 0u);  // 00221863 xor al, al
    c.edi = Pop(c);  // 00221865 pop edi
    c.esi = Pop(c);  // 00221866 pop esi
    c.ebp = Pop(c);  // 00221867 pop ebp
    c.ebx = Pop(c);  // 00221868 pop ebx
    return Ret(c, 0xC);  // 00221869 ret 0x0C
loc_0022186C:
    c.edi = Pop(c);  // 0022186C pop edi
    c.esi = Pop(c);  // 0022186D pop esi
    c.ebp = Pop(c);  // 0022186E pop ebp
    SetLow8(c.eax, 0x1u);  // 0022186F mov al, 0x01
    c.ebx = Pop(c);  // 00221871 pop ebx
    return Ret(c, 0xC);  // 00221872 ret 0x0C
}

// Live_PollNotifications (002228E0): the Live manager's (0x95f6fc, when state 2) notifications polled (CLiveEngine_GetNotifications): when the friend or invite flag (0x20000 over 0x10000) changes from the one in the argument, the old icon (ebx or edi, method +0x7c) faded out and the new one shown, and the argument updated
void Live_PollNotifications(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002228E0 push ecx
    c.eax = R32(0x95F6FCu);  // 002228E1 mov eax, [0x0095F6FC]
    ua = R32(c.eax + 0x4u); ub = 0x2u;
    Push(c, c.ebp);  // 002228EA push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002228EB mov ebp, [esp+0x0C]
    if (ua != ub) goto loc_0022298D;  // 002228EF jnz 0x0022298D
    ua = R32(c.eax + 0x4470u); ub = 0x1u;
    c.ecx = R32(c.eax + 0x44D0u);  // 002228FC mov ecx, [eax+0x44D0]
    if (ua == ub) {  // 00222902 jnz 0x00222906
        c.ecx = 0u;  // 00222904 xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x14u);  // 00222906 mov eax, [eax+0x14]
    Push(c, c.esi);  // 00222909 push esi
    c.edx = c.esp + 0x8u;  // 0022290A lea edx, [esp+0x08]
    Push(c, c.edx);  // 0022290E push edx
    Push(c, 0x0u);  // 0022290F push 0x00
    Push(c, c.ecx);  // 00222911 push ecx
    Push(c, c.eax);  // 00222912 push eax
    CallAt(c, 0x000D35AE, 0x00222918);  // 00222913 call 0x000D35AE
    c.eax = R32(c.esp + 0x8u);  // 00222918 mov eax, [esp+0x08]
    if ((c.eax & 0x20000u) != 0) {  // 00222921 jz 0x0022292A
        c.esi = 0x20000u;  // 00222923 mov esi, 0x20000
        goto loc_00222931;  // 00222928 jmp 0x00222931
    }
    c.eax = c.eax & 0x10000u;  // 0022292A and eax, 0x10000
    c.esi = c.eax;  // 0022292F mov esi, eax
loc_00222931:
    c.eax = R32(c.ebp);  // 00222931 mov eax, [ebp]
    if (c.esi == c.eax) goto loc_0022298C;  // 00222936 jz 0x0022298C
    if (c.eax == 0x20000u) {  // 0022293D jnz 0x0022294A
        c.edx = R32(c.edi);  // 0022293F mov edx, [edi]
        Push(c, 0x0u);  // 00222941 push 0x00
        c.ecx = c.edi;  // 00222943 mov ecx, edi
        CallAt(c, R32(c.edx + 0x7Cu), 0x00222948);  // 00222945 call [edx+0x7C]
        goto loc_0022295A;  // 00222948 jmp 0x0022295A
    }
    if (c.eax != 0x10000u) goto loc_0022295A;  // 0022294F jnz 0x0022295A
    c.eax = R32(c.ebx);  // 00222951 mov eax, [ebx]
    Push(c, 0x0u);  // 00222953 push 0x00
    c.ecx = c.ebx;  // 00222955 mov ecx, ebx
    CallAt(c, R32(c.eax + 0x7Cu), 0x0022295A);  // 00222957 call [eax+0x7C]
loc_0022295A:
    if (c.esi == 0x20000u) {  // 00222960 jnz 0x00222975
        c.edx = R32(c.edi);  // 00222962 mov edx, [edi]
        Push(c, 0x3F800000u);  // 00222964 push 0x3F800000
        c.ecx = c.edi;  // 00222969 mov ecx, edi
        CallAt(c, R32(c.edx + 0x7Cu), 0x0022296E);  // 0022296B call [edx+0x7C]
        W32(c.ebp, c.esi);  // 0022296E mov [ebp], esi
        c.esi = Pop(c);  // 00222971 pop esi
        c.ebp = Pop(c);  // 00222972 pop ebp
        c.ecx = Pop(c);  // 00222973 pop ecx
        return Ret(c);  // 00222974 ret
    }
    if (c.esi == 0x10000u) {  // 0022297B jnz 0x00222989
        c.eax = R32(c.ebx);  // 0022297D mov eax, [ebx]
        Push(c, 0x3F800000u);  // 0022297F push 0x3F800000
        c.ecx = c.ebx;  // 00222984 mov ecx, ebx
        CallAt(c, R32(c.eax + 0x7Cu), 0x00222989);  // 00222986 call [eax+0x7C]
    }
    W32(c.ebp, c.esi);  // 00222989 mov [ebp], esi
loc_0022298C:
    c.esi = Pop(c);  // 0022298C pop esi
loc_0022298D:
    c.ebp = Pop(c);  // 0022298D pop ebp
    c.ecx = Pop(c);  // 0022298E pop ecx
    return Ret(c);  // 0022298F ret
}

// Voice_Shutdown (002233B0): the voice side of the Live object eax shut down: each of the 15 remote talkers still set removed (Voice_RemoveRemoteTalker), the voice engine released (+0x4434, and the Live property 4 cleared), each signed-in pad's voice-on flag (+0x6c bit 1) cleared and its notification state set (LiveEngine_NotificationSetState), and the talker lists (+0x4410 .. +0x4424) zeroed
void Voice_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002233B0 push ebx
    Push(c, c.ebp);  // 002233B1 push ebp
    Push(c, c.esi);  // 002233B2 push esi
    c.esi = c.eax;  // 002233B3 mov esi, eax
    Push(c, c.edi);  // 002233B5 push edi
    c.edi = c.esi + 0x3FD4u;  // 002233B6 lea edi, [esi+0x3FD4]
    c.ebx = 0xFu;  // 002233BC mov ebx, 0x0F
loc_002233C1:
    c.eax = R32(c.edi);  // 002233C1 mov eax, [edi]
    c.eax = c.eax | R32(c.edi + 0x4u);  // 002233C3 or eax, [edi+0x04]
    if (c.eax != 0) {  // 002233C6 jz 0x002233D1
        c.ecx = c.edi;  // 002233C8 mov ecx, edi
        c.eax = c.esi;  // 002233CA mov eax, esi
        CallAt(c, 0x002219E0, 0x002233D1);  // 002233CC call 0x002219E0
    }
    c.edi = c.edi + 0x48u;  // 002233D1 add edi, 0x48
    c.ebx = c.ebx - 1u;  // 002233D4 dec ebx
    if (c.ebx != 0) goto loc_002233C1;  // 002233D5 jnz 0x002233C1
    c.eax = R32(c.esi + 0x4434u);  // 002233D7 mov eax, [esi+0x4434]
    c.edi = 0u;  // 002233DD xor edi, edi
    if (c.eax != c.edi) {  // 002233E1 jz 0x002233FB
        Push(c, c.eax);  // 002233E3 push eax
        CallAt(c, 0x000E0A57, 0x002233E9);  // 002233E4 call 0x000E0A57
        c.ecx = R32(c.esi + 0x14u);  // 002233E9 mov ecx, [esi+0x14]
        Push(c, c.edi);  // 002233EC push edi
        Push(c, 0x4u);  // 002233ED push 0x04
        Push(c, c.ecx);  // 002233EF push ecx
        W32(c.esi + 0x4434u, c.edi);  // 002233F0 mov [esi+0x4434], edi
        CallAt(c, 0x000D4ACA, 0x002233FB);  // 002233F6 call 0x000D4ACA
    }
    c.ebp = c.esi + 0x34u;  // 002233FB lea ebp, [esi+0x34]
    c.ebx = 0x1u;  // 002233FE mov ebx, 0x01
loc_00223403:
    c.edx = R32(c.ebp);  // 00223403 mov edx, [ebp]
    c.edx = c.edx | R32(c.ebp + 0x4u);  // 00223406 or edx, [ebp+0x04]
    if (c.edx == 0) goto loc_0022344B;  // 00223409 jz 0x0022344B
    ua = R32(c.esi + 0x4470u); ub = c.ebx;
    c.ecx = c.edi;  // 00223411 mov ecx, edi
    if (ua == ub) {  // 00223413 jnz 0x00223417
        c.ecx = 0u;  // 00223415 xor ecx, ecx
    }
    c.eax = c.ecx;  // 00223417 mov eax, ecx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 00223419 imul eax, eax, 0xFE8
    c.edx = c.eax + c.esi * 1 + 0x6Cu;  // 0022341F lea edx, [eax+esi*1+0x6C]
    c.eax = R32(c.edx);  // 00223423 mov eax, [edx]
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) == 0) goto loc_0022344B;  // 00223427 jz 0x0022344B
    Push(c, 0x0u);  // 00223429 push 0x00
    c.eax = c.eax & 0xFFFFFFFEu;  // 0022342B and eax, 0xFFFFFFFE
    Push(c, 0x0u);  // 0022342E push 0x00
    W32(c.edx, c.eax);  // 00223430 mov [edx], eax
    c.edx = R32(c.esi + 0x4414u);  // 00223432 mov edx, [esi+0x4414]
    Push(c, c.edx);  // 00223438 push edx
    c.edx = R32(c.esi + 0x4410u);  // 00223439 mov edx, [esi+0x4410]
    Push(c, c.edx);  // 0022343F push edx
    Push(c, c.eax);  // 00223440 push eax
    c.eax = R32(c.esi + 0x14u);  // 00223441 mov eax, [esi+0x14]
    Push(c, c.ecx);  // 00223444 push ecx
    Push(c, c.eax);  // 00223445 push eax
    CallAt(c, 0x000D3EE3, 0x0022344B);  // 00223446 call 0x000D3EE3
loc_0022344B:
    c.edi = c.edi + 1u;  // 0022344B inc edi
    c.ebp = c.ebp + 0xFE8u;  // 0022344C add ebp, 0xFE8
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_00223403;  // 00223455 jl 0x00223403
    c.edx = c.esi + 0x4410u;  // 00223457 lea edx, [esi+0x4410]
    c.ecx = 0u;  // 0022345D xor ecx, ecx
    W32(c.edx, c.ecx);  // 0022345F mov [edx], ecx
    c.esi = c.esi + 0x4418u;  // 00223461 add esi, 0x4418
    W32(c.edx + 0x4u, c.ecx);  // 00223467 mov [edx+0x04], ecx
    c.eax = 0u;  // 0022346A xor eax, eax
    W32(c.esi, c.eax);  // 0022346C mov [esi], eax
    W32(c.esi + 0x4u, c.eax);  // 0022346E mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 00223471 mov [esi+0x08], eax
    c.edi = Pop(c);  // 00223474 pop edi
    W32(c.esi + 0xCu, c.eax);  // 00223475 mov [esi+0x0C], eax
    c.esi = Pop(c);  // 00223478 pop esi
    c.ebp = Pop(c);  // 00223479 pop ebp
    c.ebx = Pop(c);  // 0022347A pop ebx
    return Ret(c);  // 0022347B ret
}

// Live_HandleExit (002235E0): the Live engine's exit (the manager in the argument, ret 4) handled by its reason (CLiveEngine_GetExitInfo, 1 .. 7 by a jump table): voice restarted, voice and Live shut down (with 0x80151005 back to state 1), signed out, the exit info kept (84 bytes at +0x4475, state 3) or passed to its +0x38 method; then a pending mute list request (+0x4428) made
void Live_HandleExit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 002235E0 sub esp, 0x10
    Push(c, c.ebp);  // 002235E3 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 002235E4 mov ebp, [esp+0x18]
    c.ecx = R32(c.ebp + 0x14u);  // 002235E8 mov ecx, [ebp+0x14]
    Push(c, c.edi);  // 002235EB push edi
    c.eax = c.esp + 0x8u;  // 002235EC lea eax, [esp+0x08]
    Push(c, c.eax);  // 002235F0 push eax
    Push(c, c.ecx);  // 002235F1 push ecx
    CallAt(c, 0x000D35B3, 0x002235F7);  // 002235F2 call 0x000D35B3
    c.eax = R32(c.esp + 0xCu);  // 002235F7 mov eax, [esp+0x0C]
    c.eax = c.eax - 1u;  // 002235FB dec eax
    if (c.eax > 0x6u) goto loc_002236A4;  // 002235FF jnbe 0x002236A4
    Push(c, c.esi);  // 00223605 push esi
    switch (R32(c.eax * 4 + 0x2236CCu)) {  // 00223606 jmp [eax*4+0x2236CC]
    case 0x22364Fu: goto loc_0022364F;
    case 0x223658u: goto loc_00223658;
    case 0x223686u: goto loc_00223686;
    case 0x2236A3u: goto loc_002236A3;
    case 0x22360Du: goto loc_0022360D;
    case 0x223695u: goto loc_00223695;
    default: return Jump(c, R32(c.eax * 4 + 0x2236CCu));
    }
loc_0022360D:
    if (R32(c.ebp + 0x4u) == 0x1u) {  // 00223611 jnz 0x0022361A
        c.esi = c.ebp;  // 00223613 mov esi, ebp
        CallAt(c, 0x00223480, 0x0022361A);  // 00223615 call 0x00223480
    }
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x4474u)));  // 0022361A mov al, byte ptr [ebp+0x4474]
    if ((c.eax & 0xFF) == 0) {  // 00223622 jnz 0x00223633
        c.eax = R32(c.esp + 0x18u);  // 00223624 mov eax, [esp+0x18]
        c.edx = R32(c.ebp);  // 00223628 mov edx, [ebp]
        Push(c, c.eax);  // 0022362B push eax
        c.ecx = c.ebp;  // 0022362C mov ecx, ebp
        CallAt(c, R32(c.edx + 0x38u), 0x00223631);  // 0022362E call [edx+0x38]
        goto loc_002236A3;  // 00223631 jmp 0x002236A3
    }
    c.esi = R32(c.esp + 0x18u);  // 00223633 mov esi, [esp+0x18]
    c.edi = c.ebp + 0x4475u;  // 00223637 lea edi, [ebp+0x4475]
    c.ecx = 0x15u;  // 0022363D mov ecx, 0x15
    x86_rep_movs(c, kernel::g_base, 4);  // 00223642 rep movsd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 00223644 movsw
    W32(c.ebp + 0x10u, 0x3u);  // 00223646 mov dword ptr [ebp+0x10], 0x03
    goto loc_002236A3;  // 0022364D jmp 0x002236A3
loc_0022364F:
    c.esi = c.ebp;  // 0022364F mov esi, ebp
    CallAt(c, 0x00223480, 0x00223656);  // 00223651 call 0x00223480
    goto loc_002236A3;  // 00223656 jmp 0x002236A3
loc_00223658:
    c.eax = c.ebp;  // 00223658 mov eax, ebp
    CallAt(c, 0x002233B0, 0x0022365F);  // 0022365A call 0x002233B0
    c.esi = c.ebp;  // 0022365F mov esi, ebp
    CallAt(c, 0x00223380, 0x00223666);  // 00223661 call 0x00223380
    c.eax = R32(c.esp + 0x14u);  // 00223666 mov eax, [esp+0x14]
    ua = c.eax; ub = 0x80151005u;
    W32(c.ebp + 0x446Cu, c.eax);  // 0022366F mov [ebp+0x446C], eax
    if (ua != ub) goto loc_002236A3;  // 00223675 jnz 0x002236A3
    if (R32(c.ebp + 0x8u) != 0x2u) goto loc_002236A3;  // 0022367B jnz 0x002236A3
    W32(c.ebp + 0x10u, 0x1u);  // 0022367D mov dword ptr [ebp+0x10], 0x01
    goto loc_002236A3;  // 00223684 jmp 0x002236A3
loc_00223686:
    if (R32(c.ebp + 0x4u) != 0x1u) goto loc_002236A3;  // 0022368A jnz 0x002236A3
    W32(c.ebp + 0x4u, 0x0u);  // 0022368C mov dword ptr [ebp+0x04], 0x00
    goto loc_002236A3;  // 00223693 jmp 0x002236A3
loc_00223695:
    c.eax = c.ebp;  // 00223695 mov eax, ebp
    CallAt(c, 0x002233B0, 0x0022369C);  // 00223697 call 0x002233B0
    c.esi = c.ebp;  // 0022369C mov esi, ebp
    CallAt(c, 0x00223380, 0x002236A3);  // 0022369E call 0x00223380
loc_002236A3:
    c.esi = Pop(c);  // 002236A3 pop esi
loc_002236A4:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x4428u)));  // 002236A4 mov al, byte ptr [ebp+0x4428]
    if ((c.eax & 0xFF) != 0) {  // 002236AC jz 0x002236C2
        c.eax = R32(c.ebp + 0x4430u);  // 002236AE mov eax, [ebp+0x4430]
        c.edi = c.ebp;  // 002236B4 mov edi, ebp
        CallAt(c, 0x00221090, 0x002236BB);  // 002236B6 call 0x00221090
        W8(c.ebp + 0x4428u, uint8_t(0x0u));  // 002236BB mov byte ptr [ebp+0x4428], 0x00
    }
    c.edi = Pop(c);  // 002236C2 pop edi
    c.ebp = Pop(c);  // 002236C3 pop ebp
    c.esp = c.esp + 0x10u;  // 002236C4 add esp, 0x10
    return Ret(c, 0x4);  // 002236C7 ret 0x04
}

// Live_Frame (00223730): the Live manager ecx's frame: the Live engine's work done (CLiveEngine_DoWork, its flags into +0x442c): flag 8 the exit handled (Live_HandleExit), flag 4 a reboot (CLiveEngine_Reboot) or state 2 when +0x4474; the voice engine's work done; when signed in (+4 and +8 at 2), each open task (four 12-byte slots from +0x443c) continued and, once it ends, the friend mute update (0x1500f0) applied and the task closed
void Live_Frame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00223730 push ebp
    Push(c, c.esi);  // 00223731 push esi
    c.ebp = c.ecx;  // 00223732 mov ebp, ecx
    c.eax = R32(c.ebp + 0x14u);  // 00223734 mov eax, [ebp+0x14]
    Push(c, c.edi);  // 00223737 push edi
    c.esi = c.ebp + 0x442Cu;  // 00223738 lea esi, [ebp+0x442C]
    Push(c, c.esi);  // 0022373E push esi
    Push(c, c.eax);  // 0022373F push eax
    CallAt(c, 0x000D3ED4, 0x00223745);  // 00223740 call 0x000D3ED4
    if ((uint32_t(R8(c.esi)) & 0x8u) != 0) {  // 00223748 jz 0x00223750
        Push(c, c.ebp);  // 0022374A push ebp
        CallAt(c, 0x002235E0, 0x00223750);  // 0022374B call 0x002235E0
    }
    ua = uint32_t(R8(c.esi)); ub = 0x4u;
    c.edi = 0x2u;  // 00223753 mov edi, 0x02
    if ((ua & ub) == 0) goto loc_00223774;  // 00223758 jz 0x00223774
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x4474u)));  // 0022375A mov al, byte ptr [ebp+0x4474]
    if ((c.eax & 0xFF) == 0) {  // 00223762 jnz 0x00223771
        c.ecx = R32(c.ebp + 0x14u);  // 00223764 mov ecx, [ebp+0x14]
        Push(c, 0x0u);  // 00223767 push 0x00
        Push(c, c.ecx);  // 00223769 push ecx
        CallAt(c, 0x000D35B8, 0x0022376F);  // 0022376A call 0x000D35B8
        goto loc_00223774;  // 0022376F jmp 0x00223774
    }
    W32(c.ebp + 0x10u, c.edi);  // 00223771 mov [ebp+0x10], edi
loc_00223774:
    c.eax = R32(c.ebp + 0x4434u);  // 00223774 mov eax, [ebp+0x4434]
    if (c.eax != 0) {  // 0022377C jz 0x00223784
        Push(c, c.eax);  // 0022377E push eax
        CallAt(c, 0x000E0886, 0x00223784);  // 0022377F call 0x000E0886
    }
    if (R32(c.ebp + 0x8u) != c.edi) goto loc_002237E4;  // 00223787 jnz 0x002237E4
    if (R32(c.ebp + 0x4u) != c.edi) goto loc_002237E4;  // 0022378C jnz 0x002237E4
    c.edi = 0u;  // 0022378E xor edi, edi
    c.esi = c.ebp + 0x4440u;  // 00223790 lea esi, [ebp+0x4440]
loc_00223796:
    SetLow8(c.eax, uint32_t(R8(c.esi - 0x4u)));  // 00223796 mov al, byte ptr [esi-0x04]
    if ((c.eax & 0xFF) == 0) goto loc_002237DB;  // 0022379B jz 0x002237DB
    if ((c.eax & 0xFF) != 0) {  // 0022379F jz 0x002237AE
        c.edx = R32(c.esi);  // 002237A1 mov edx, [esi]
        Push(c, c.edx);  // 002237A3 push edx
        CallAt(c, 0x00379E80, 0x002237A9);  // 002237A4 call 0x00379E80
        W32(c.esi + 0x4u, c.eax);  // 002237A9 mov [esi+0x04], eax
        goto loc_002237B0;  // 002237AC jmp 0x002237B0
    }
    c.eax = 0u;  // 002237AE xor eax, eax
loc_002237B0:
    CallAt(c, 0x00221450, 0x002237B5);  // 002237B0 call 0x00221450
    if (c.eax == 0) goto loc_002237DB;  // 002237B7 jz 0x002237DB
    if (R32(c.esi + 0x4u) == 0x1500F0u) {  // 002237C0 jnz 0x002237C9
        Push(c, c.edi);  // 002237C2 push edi
        Push(c, c.ebp);  // 002237C3 push ebp
        CallAt(c, 0x002229D0, 0x002237C9);  // 002237C4 call 0x002229D0
    }
    c.eax = R32(c.esi);  // 002237C9 mov eax, [esi]
    Push(c, c.eax);  // 002237CB push eax
    CallAt(c, 0x00379E8B, 0x002237D1);  // 002237CC call 0x00379E8B
    W32(c.esi, 0x0u);  // 002237D1 mov dword ptr [esi], 0x00
    W8(c.esi - 0x4u, uint8_t(0x0u));  // 002237D7 mov byte ptr [esi-0x04], 0x00
loc_002237DB:
    c.edi = c.edi + 1u;  // 002237DB inc edi
    c.esi = c.esi + 0xCu;  // 002237DC add esi, 0x0C
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_00223796;  // 002237E2 jl 0x00223796
loc_002237E4:
    c.edi = Pop(c);  // 002237E4 pop edi
    c.esi = Pop(c);  // 002237E5 pop esi
    c.ebp = Pop(c);  // 002237E6 pop ebp
    return Ret(c);  // 002237E7 ret
}

// Live_Init (00224A50): the Live manager esi started (three arguments, ret 0xc): XOnlineStartup, the Live engine created (UIXCreateLiveEngine into +0x14, the damaged disc screen when it fails), its UI plugin created (UIXCreateUIPlugin into +0x18) and set, the D3D device's back buffer kept (+0x28, AddRef'd), the logon and friends features enabled, property 3 set and +8 set
void Live_Init(X86Context& c) {
    Push(c, c.ebp);  // 00224A50 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00224A51 mov ebp, [esp+0x10]
    Push(c, c.edi);  // 00224A55 push edi
    Push(c, 0x0u);  // 00224A56 push 0x00
    CallAt(c, 0x0037A3E0, 0x00224A5D);  // 00224A58 call 0x0037A3E0
    c.edi = c.esi + 0x14u;  // 00224A5D lea edi, [esi+0x14]
    Push(c, c.edi);  // 00224A60 push edi
    CallAt(c, 0x001E6F2A, 0x00224A66);  // 00224A61 call 0x001E6F2A
    Push(c, c.eax);  // 00224A66 push eax
    c.eax = R32(c.esp + 0x18u);  // 00224A67 mov eax, [esp+0x18]
    Push(c, c.eax);  // 00224A6B push eax
    CallAt(c, 0x000D463C, 0x00224A71);  // 00224A6C call 0x000D463C
    if (c.eax != 0) {  // 00224A73 jz 0x00224A7F
        Push(c, 0x95F8D0u);  // 00224A75 push 0x95F8D0
        CallAt(c, 0x0033AA20, 0x00224A7F);  // 00224A7A call 0x0033AA20
    }
    Push(c, c.ebx);  // 00224A7F push ebx
    c.ebx = c.esi + 0x18u;  // 00224A80 lea ebx, [esi+0x18]
    Push(c, c.ebx);  // 00224A83 push ebx
    Push(c, c.ebp);  // 00224A84 push ebp
    CallAt(c, 0x000DCE20, 0x00224A8A);  // 00224A85 call 0x000DCE20
    c.ecx = R32(c.esp + 0x10u);  // 00224A8A mov ecx, [esp+0x10]
    W32(c.esi + 0x20u, c.ebp);  // 00224A8E mov [esi+0x20], ebp
    W32(c.esi + 0x2Cu, c.ecx);  // 00224A91 mov [esi+0x2C], ecx
    c.edx = R32(0x3F8318u);  // 00224A94 mov edx, [0x003F8318]
    c.ecx = R32(c.edx + 0x1A14u);  // 00224A9A mov ecx, [edx+0x1A14]
    c.eax = R32(c.ecx);  // 00224AA0 mov eax, [ecx]
    if ((c.eax & 0xFFFFu) != 0) goto loc_00224AC2;  // 00224AA7 jnz 0x00224AC2
    c.eax = c.eax & 0x70000u;  // 00224AA9 and eax, 0x70000
    if (c.eax != 0x50000u) goto loc_00224AC2;  // 00224AB3 jnz 0x00224AC2
    c.eax = R32(c.ecx + 0x14u);  // 00224AB5 mov eax, [ecx+0x14]
    if (c.eax == 0) goto loc_00224AC2;  // 00224ABA jz 0x00224AC2
    Push(c, c.eax);  // 00224ABC push eax
    CallAt(c, 0x003E7EB0, 0x00224AC2);  // 00224ABD call 0x003E7EB0
loc_00224AC2:
    W32(c.ecx, R32(c.ecx) + 1u);  // 00224AC2 inc [ecx]
    c.eax = R32(c.ebx);  // 00224AC4 mov eax, [ebx]
    W32(c.esi + 0x28u, c.ecx);  // 00224AC6 mov [esi+0x28], ecx
    c.ecx = R32(c.edi);  // 00224AC9 mov ecx, [edi]
    Push(c, c.eax);  // 00224ACB push eax
    Push(c, c.ecx);  // 00224ACC push ecx
    W32(c.esi + 0x1Cu, 0x0u);  // 00224ACD mov dword ptr [esi+0x1C], 0x00
    CallAt(c, 0x000D3ED9, 0x00224AD9);  // 00224AD4 call 0x000D3ED9
    c.edx = R32(0x7D0018u);  // 00224AD9 mov edx, [0x007D0018]
    c.eax = R32(c.edi);  // 00224ADF mov eax, [edi]
    Push(c, c.edx);  // 00224AE1 push edx
    Push(c, c.eax);  // 00224AE2 push eax
    CallAt(c, 0x000D3EDE, 0x00224AE8);  // 00224AE3 call 0x000D3EDE
    c.ecx = R32(0x7CFF9Cu);  // 00224AE8 mov ecx, [0x007CFF9C]
    c.edx = R32(c.edi);  // 00224AEE mov edx, [edi]
    Push(c, c.ecx);  // 00224AF0 push ecx
    Push(c, c.edx);  // 00224AF1 push edx
    CallAt(c, 0x000D3EDE, 0x00224AF7);  // 00224AF2 call 0x000D3EDE
    c.eax = R32(c.edi);  // 00224AF7 mov eax, [edi]
    Push(c, 0x0u);  // 00224AF9 push 0x00
    Push(c, 0x3u);  // 00224AFB push 0x03
    Push(c, c.eax);  // 00224AFD push eax
    CallAt(c, 0x000D4ACA, 0x00224B03);  // 00224AFE call 0x000D4ACA
    c.ebx = Pop(c);  // 00224B03 pop ebx
    c.edi = Pop(c);  // 00224B04 pop edi
    W32(c.esi + 0x8u, 0x1u);  // 00224B05 mov dword ptr [esi+0x08], 0x01
    c.ebp = Pop(c);  // 00224B0C pop ebp
    return Ret(c, 0xC);  // 00224B0D ret 0x0C
}

// CL_Setenv_f (002AB7C0): the setenv command: with three or more arguments, the first (0x92df94) with = and the rest joined by spaces built in a 1 KB frame buffer (which is then left unused)
void CL_Setenv_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x400u;  // 002AB7C0 sub esp, 0x400
    Push(c, c.ebp);  // 002AB7C6 push ebp
    c.ebp = R32(0x934248u);  // 002AB7C7 mov ebp, [0x00934248]
    if (int32_t(c.ebp) <= int32_t(0x2u)) goto loc_002AB87A;  // 002AB7D0 jle 0x002AB87A
    ua = c.ebp; ub = 0x1u;
    c.ecx = 0x82DFEBu;  // 002AB7D9 mov ecx, 0x82DFEB
    if (ua > ub) {  // 002AB7DE jbe 0x002AB7E6
        c.ecx = R32(0x92DF94u);  // 002AB7E0 mov ecx, [0x0092DF94]
    }
    c.edx = c.esp + 0x4u;  // 002AB7E6 lea edx, [esp+0x04]
    c.ebx = c.ebx;  // 002AB7EA lea ebx, [ebx]
loc_002AB7F0:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002AB7F0 mov al, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002AB7F2 inc ecx
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 002AB7F3 mov byte ptr [edx], al
    c.edx = c.edx + 1u;  // 002AB7F5 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_002AB7F0;  // 002AB7F8 jnz 0x002AB7F0
    Push(c, c.edi);  // 002AB7FA push edi
    c.edi = c.esp + 0x8u;  // 002AB7FB lea edi, [esp+0x08]
    c.edi = c.edi - 1u;  // 002AB7FF dec edi
loc_002AB800:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 002AB800 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002AB803 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_002AB800;  // 002AB806 jnz 0x002AB800
    SetLow16(c.eax, uint32_t(R16(0x8344B8u)));  // 002AB808 mov ax, word ptr [0x008344B8]
    Push(c, c.ebx);  // 002AB80E push ebx
    c.ebx = 0x2u;  // 002AB80F mov ebx, 0x02
    ua = c.ebp; ub = c.ebx;
    W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 002AB816 mov word ptr [edi], ax
    if (int32_t(ua) <= int32_t(ub)) goto loc_002AB878;  // 002AB819 jle 0x002AB878
    Push(c, c.esi);  // 002AB81B push esi
loc_002AB81E:
    c.eax = 0x82DFEBu;  // 002AB81E mov eax, 0x82DFEB
    // 002AB823 jnb 0x002AB82C: the flags of cmp ebx, ebp (at 002AB81C and 002AB870, both ways in)
    if (c.ebx < c.ebp) c.eax = R32(c.ebx * 4 + 0x92DF90u);  // 002AB825 mov eax, [ebx*4+0x92DF90]
    c.edx = c.eax;  // 002AB82C mov edx, eax
    c.edi = c.edi;  // 002AB82E mov edi, edi
loc_002AB830:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AB830 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AB832 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AB830;  // 002AB835 jnz 0x002AB830
    c.edi = c.esp + 0x10u;  // 002AB837 lea edi, [esp+0x10]
    c.eax = c.eax - c.edx;  // 002AB83B sub eax, edx
    c.edi = c.edi - 1u;  // 002AB83D dec edi
    c.edi = c.edi;  // 002AB83E mov edi, edi
loc_002AB840:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 002AB840 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002AB843 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_002AB840;  // 002AB846 jnz 0x002AB840
    c.ecx = c.eax;  // 002AB848 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 002AB84A shr ecx, 0x02
    c.esi = c.edx;  // 002AB84D mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002AB84F rep movsd
    c.ecx = c.eax;  // 002AB851 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002AB853 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002AB856 rep movsb
    c.edi = c.esp + 0x10u;  // 002AB858 lea edi, [esp+0x10]
    c.edi = c.edi - 1u;  // 002AB85C dec edi
    c.ecx = c.ecx;  // 002AB85D lea ecx, [ecx]
loc_002AB860:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 002AB860 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002AB863 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_002AB860;  // 002AB866 jnz 0x002AB860
    SetLow16(c.ecx, uint32_t(R16(0x82D6E4u)));  // 002AB868 mov cx, word ptr [0x0082D6E4]
    c.ebx = c.ebx + 1u;  // 002AB86F inc ebx
    ua = c.ebx; ub = c.ebp;
    W16(c.edi, uint16_t((c.ecx & 0xFFFF)));  // 002AB872 mov word ptr [edi], cx
    if (int32_t(ua) < int32_t(ub)) goto loc_002AB81E;  // 002AB875 jl 0x002AB81E
    c.esi = Pop(c);  // 002AB877 pop esi
loc_002AB878:
    c.ebx = Pop(c);  // 002AB878 pop ebx
    c.edi = Pop(c);  // 002AB879 pop edi
loc_002AB87A:
    c.ebp = Pop(c);  // 002AB87A pop ebp
    c.esp = c.esp + 0x400u;  // 002AB87B add esp, 0x400
    return Ret(c);  // 002AB881 ret
}

// Loc_LoadStringFile (002D8850): reads a localized string file and parses each entry into the string table
void Loc_LoadStringFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x400Cu;  // 002D8850 mov eax, 0x400C
    CallAt(c, 0x001F0FB0, 0x002D885A);  // 002D8855 call 0x001F0FB0
    Push(c, c.ebp);  // 002D885A push ebp
    Push(c, c.esi);  // 002D885B push esi
    c.eax = c.esp + 0x8u;  // 002D885C lea eax, [esp+0x08]
    c.esi = c.ecx;  // 002D8860 mov esi, ecx
    Push(c, c.eax);  // 002D8862 push eax
    Push(c, c.esi);  // 002D8863 push esi
    c.ebp = 0u;  // 002D8864 xor ebp, ebp
    CallAt(c, 0x002A1FD0, 0x002D886B);  // 002D8866 call 0x002A1FD0
    c.esp = c.esp + 0x8u;  // 002D886B add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_002D8927;  // 002D8870 jle 0x002D8927
    c.eax = R32(c.esp + 0x8u);  // 002D8876 mov eax, [esp+0x08]
    if (c.eax == 0) goto loc_002D8927;  // 002D887C jz 0x002D8927
    c.ecx = R32(c.esp + 0x4018u);  // 002D8882 mov ecx, [esp+0x4018]
    Push(c, c.edi);  // 002D8889 push edi
    W32(c.esp + 0x10u, c.eax);  // 002D888A mov [esp+0x10], eax
    Push(c, c.ecx);  // 002D888E push ecx
    c.eax = c.esi;  // 002D888F mov eax, esi
    c.edi = 0x95FE70u;  // 002D8891 mov edi, 0x95FE70
    CallAt(c, 0x002C5A00, 0x002D889B);  // 002D8896 call 0x002C5A00
    c.edi = Pop(c);  // 002D889B pop edi
    Push(c, c.ebx);  // 002D889C push ebx
    c.ecx = c.ecx;  // 002D889D lea ecx, [ecx]
loc_002D88A0:
    Push(c, 0x95FE70u);  // 002D88A0 push 0x95FE70
    c.ebx = c.esp + 0x1Cu;  // 002D88A5 lea ebx, [esp+0x1C]
    c.eax = c.esp + 0x14u;  // 002D88A9 lea eax, [esp+0x14]
    CallAt(c, 0x002AF930, 0x002D88B2);  // 002D88AD call 0x002AF930
    if (c.eax == 0) goto loc_002D88E4;  // 002D88B4 jz 0x002D88E4
    c.eax = c.ebx;  // 002D88B6 mov eax, ebx
    c.edx = c.eax + 0x1u;  // 002D88B8 lea edx, [eax+0x01]
    goto loc_002D88C0;  // 002D88BB jmp 0x002D88C0
loc_002D88C0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002D88C0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002D88C2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002D88C0;  // 002D88C5 jnz 0x002D88C0
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 002D88C7 sub eax, edx
    W32(c.esp + 0x14u, c.eax);  // 002D88C9 mov [esp+0x14], eax
    if (ua != ub) {  // 002D88CD jz 0x002D88E0
        c.edx = c.esp + 0x18u;  // 002D88CF lea edx, [esp+0x18]
        Push(c, c.edx);  // 002D88D3 push edx
        c.ebx = 0x95FE70u;  // 002D88D4 mov ebx, 0x95FE70
        CallAt(c, 0x002D0080, 0x002D88DE);  // 002D88D9 call 0x002D0080
        c.ebp = c.eax;  // 002D88DE mov ebp, eax
    }
    if (c.ebp == 0) goto loc_002D88A0;  // 002D88E2 jz 0x002D88A0
loc_002D88E4:
    c.esi = R32(0x940A0Cu);  // 002D88E4 mov esi, [0x00940A0C]
    c.eax = R32(c.esp + 0xCu);  // 002D88EA mov eax, [esp+0x0C]
    c.esi = c.esi - 1u;  // 002D88EE dec esi
    Push(c, c.eax);  // 002D88EF push eax
    W32(0x940A0Cu, c.esi);  // 002D88F0 mov [0x00940A0C], esi
    CallAt(c, 0x000428D0, 0x002D88FB);  // 002D88F6 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002D88FB add esp, 0x04
    ua = c.ebp;
    c.ebx = Pop(c);  // 002D8900 pop ebx
    if (ua != 0) goto loc_002D8949;  // 002D8901 jnz 0x002D8949
    c.eax = R32(0x95FE70u);  // 002D8903 mov eax, [0x0095FE70]
    if (c.eax != 0) goto loc_002D8949;  // 002D890A jnz 0x002D8949
    Push(c, 0x833308u);  // 002D890C push 0x833308
    Push(c, 0x833244u);  // 002D8911 push 0x833244
    CallAt(c, 0x002A93D0, 0x002D891B);  // 002D8916 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002D891B add esp, 0x08
    c.esi = Pop(c);  // 002D891E pop esi
    c.ebp = Pop(c);  // 002D891F pop ebp
    c.esp = c.esp + 0x400Cu;  // 002D8920 add esp, 0x400C
    return Ret(c);  // 002D8926 ret
loc_002D8927:
    c.eax = R32(c.esp + 0x401Cu);  // 002D8927 mov eax, [esp+0x401C]
    if (c.eax != 0) goto loc_002D8949;  // 002D8930 jnz 0x002D8949
    Push(c, c.esi);  // 002D8932 push esi
    Push(c, 0x83322Cu);  // 002D8933 push 0x83322C
    CallAt(c, 0x002A93D0, 0x002D893D);  // 002D8938 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002D893D add esp, 0x08
    c.esi = Pop(c);  // 002D8940 pop esi
    c.ebp = Pop(c);  // 002D8941 pop ebp
    c.esp = c.esp + 0x400Cu;  // 002D8942 add esp, 0x400C
    return Ret(c);  // 002D8948 ret
loc_002D8949:
    c.esi = Pop(c);  // 002D8949 pop esi
    c.eax = c.ebp;  // 002D894A mov eax, ebp
    c.ebp = Pop(c);  // 002D894C pop ebp
    c.esp = c.esp + 0x400Cu;  // 002D894D add esp, 0x400C
    return Ret(c);  // 002D8953 ret
}

// CL_Shutdown (002F08E0): client shutdown: stops sound, cgame and UI and clears client state
void CL_Shutdown(X86Context& c) {
    c.eax = R32(0x98AD30u);  // 002F08E0 mov eax, [0x0098AD30]
    if (c.eax != 0) {  // 002F08E7 jz 0x002F08F7
        Push(c, 0x834170u);  // 002F08E9 push 0x834170
        CallAt(c, 0x001EFC4D, 0x002F08F3);  // 002F08EE call 0x001EFC4D
        c.esp = c.esp + 0x4u;  // 002F08F3 add esp, 0x04
        return Ret(c);  // 002F08F6 ret
    }
    W32(0x98AD30u, 0x1u);  // 002F08F7 mov dword ptr [0x0098AD30], 0x01
    CallAt(c, 0x002B2E80, 0x002F0906);  // 002F0901 call 0x002B2E80
    c.eax = R32(0x947704u);  // 002F0906 mov eax, [0x00947704]
    if (c.eax == 0) goto loc_002F0939;  // 002F090D jz 0x002F0939
    c.ecx = R32(c.eax + 0x20u);  // 002F090F mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002F0939;  // 002F0914 jz 0x002F0939
    Push(c, 0x1u);  // 002F0916 push 0x01
    Push(c, 0x82E058u);  // 002F0918 push 0x82E058
    Push(c, 0x835238u);  // 002F091D push 0x835238
    CallAt(c, 0x0029C030, 0x002F0927);  // 002F0922 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002F0927 add esp, 0x0C
    CallAt(c, 0x002CD020, 0x002F092F);  // 002F092A call 0x002CD020
    W32(0x92BDF0u, 0x0u);  // 002F092F mov dword ptr [0x0092BDF0], 0x00
loc_002F0939:
    Push(c, c.edi);  // 002F0939 push edi
    CallAt(c, 0x002B4910, 0x002F093F);  // 002F093A call 0x002B4910
    c.eax = R32(0x9284E8u);  // 002F093F mov eax, [0x009284E8]
    if (c.eax != 0) {  // 002F0946 jz 0x002F095D
        Push(c, 0x1u);  // 002F0948 push 0x01
        CallAt(c, c.eax, 0x002F094C);  // 002F094A call eax
        c.esp = c.esp + 0x4u;  // 002F094C add esp, 0x04
        c.ecx = 0x28u;  // 002F094F mov ecx, 0x28
        c.eax = 0u;  // 002F0954 xor eax, eax
        c.edi = 0x9284E8u;  // 002F0956 mov edi, 0x9284E8
        x86_rep_stos(c, kernel::g_base, 4);  // 002F095B rep stosd
    }
    CallAt(c, 0x002F0750, 0x002F0962);  // 002F095D call 0x002F0750
    CallAt(c, 0x002B3580, 0x002F0967);  // 002F0962 call 0x002B3580
    Push(c, 0x8341F0u);  // 002F0967 push 0x8341F0
    CallAt(c, 0x002B1DC0, 0x002F0971);  // 002F096C call 0x002B1DC0
    Push(c, 0x834164u);  // 002F0971 push 0x834164
    CallAt(c, 0x002B1DC0, 0x002F097B);  // 002F0976 call 0x002B1DC0
    Push(c, 0x834158u);  // 002F097B push 0x834158
    CallAt(c, 0x002B1DC0, 0x002F0985);  // 002F0980 call 0x002B1DC0
    Push(c, 0x8341E4u);  // 002F0985 push 0x8341E4
    CallAt(c, 0x002B1DC0, 0x002F098F);  // 002F098A call 0x002B1DC0
    Push(c, 0x83414Cu);  // 002F098F push 0x83414C
    CallAt(c, 0x002B1DC0, 0x002F0999);  // 002F0994 call 0x002B1DC0
    Push(c, 0x8341DCu);  // 002F0999 push 0x8341DC
    CallAt(c, 0x002B1DC0, 0x002F09A3);  // 002F099E call 0x002B1DC0
    Push(c, 0x83413Cu);  // 002F09A3 push 0x83413C
    CallAt(c, 0x002B1DC0, 0x002F09AD);  // 002F09A8 call 0x002B1DC0
    Push(c, 0x834128u);  // 002F09AD push 0x834128
    CallAt(c, 0x002B1DC0, 0x002F09B7);  // 002F09B2 call 0x002B1DC0
    Push(c, 0x834118u);  // 002F09B7 push 0x834118
    CallAt(c, 0x002B1DC0, 0x002F09C1);  // 002F09BC call 0x002B1DC0
    Push(c, 0x8341CCu);  // 002F09C1 push 0x8341CC
    CallAt(c, 0x002B1DC0, 0x002F09CB);  // 002F09C6 call 0x002B1DC0
    Push(c, 0x834114u);  // 002F09CB push 0x834114
    CallAt(c, 0x002B1DC0, 0x002F09D5);  // 002F09D0 call 0x002B1DC0
    Push(c, 0x834100u);  // 002F09D5 push 0x834100
    CallAt(c, 0x002B1DC0, 0x002F09DF);  // 002F09DA call 0x002B1DC0
    Push(c, 0x8341BCu);  // 002F09DF push 0x8341BC
    CallAt(c, 0x002B1DC0, 0x002F09E9);  // 002F09E4 call 0x002B1DC0
    Push(c, 0x8340F0u);  // 002F09E9 push 0x8340F0
    CallAt(c, 0x002B1DC0, 0x002F09F3);  // 002F09EE call 0x002B1DC0
    Push(c, 0x8341ACu);  // 002F09F3 push 0x8341AC
    CallAt(c, 0x002B1DC0, 0x002F09FD);  // 002F09F8 call 0x002B1DC0
    Push(c, 0x83419Cu);  // 002F09FD push 0x83419C
    CallAt(c, 0x002B1DC0, 0x002F0A07);  // 002F0A02 call 0x002B1DC0
    c.esp = c.esp + 0x40u;  // 002F0A07 add esp, 0x40
    Push(c, 0x834190u);  // 002F0A0A push 0x834190
    CallAt(c, 0x002B1DC0, 0x002F0A14);  // 002F0A0F call 0x002B1DC0
    Push(c, 0x8340E8u);  // 002F0A14 push 0x8340E8
    CallAt(c, 0x002B1DC0, 0x002F0A1E);  // 002F0A19 call 0x002B1DC0
    Push(c, 0x1u);  // 002F0A1E push 0x01
    Push(c, 0x82E098u);  // 002F0A20 push 0x82E098
    Push(c, 0x834184u);  // 002F0A25 push 0x834184
    CallAt(c, 0x0029C030, 0x002F0A2F);  // 002F0A2A call 0x0029C030
    c.ecx = 0x67u;  // 002F0A2F mov ecx, 0x67
    c.eax = 0u;  // 002F0A34 xor eax, eax
    c.edi = 0x92BDF0u;  // 002F0A36 mov edi, 0x92BDF0
    c.esp = c.esp + 0x14u;  // 002F0A3B add esp, 0x14
    x86_rep_stos(c, kernel::g_base, 4);  // 002F0A3E rep stosd
    W32(0x98AD30u, 0x0u);  // 002F0A40 mov dword ptr [0x0098AD30], 0x00
    c.edi = Pop(c);  // 002F0A4A pop edi
    return Ret(c);  // 002F0A4B ret
}
}  // namespace decomp

DECOMP_FUNC(00220E60) { decomp::Net_RegisterSessionKey(ctx); }
DECOMP_FUNC(002217D0) { decomp::Voice_IsTalkerTalking(ctx); }
DECOMP_FUNC(002228E0) { decomp::Live_PollNotifications(ctx); }
DECOMP_FUNC(002233B0) { decomp::Voice_Shutdown(ctx); }
DECOMP_FUNC(002235E0) { decomp::Live_HandleExit(ctx); }
DECOMP_FUNC(00223730) { decomp::Live_Frame(ctx); }
DECOMP_FUNC(00224A50) { decomp::Live_Init(ctx); }
DECOMP_FUNC(002AB7C0) { decomp::CL_Setenv_f(ctx); }
DECOMP_FUNC(002D8850) { decomp::Loc_LoadStringFile(ctx); }
DECOMP_FUNC(002F08E0) { decomp::CL_Shutdown(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r9(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r9(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r9(c, 0));
    x87_pop(c);
}
}  // namespace

// FE_SetupInGameLiveOptions (00223140): fills the in-game Xbox Live options menu items
void FE_SetupInGameLiveOptions(X86Context& c) {
    Push(c, c.ecx);  // 00223140 push ecx
    Push(c, c.ebx);  // 00223141 push ebx
    Push(c, c.edi);  // 00223142 push edi
    c.edi = R32(c.esi);  // 00223143 mov edi, [esi]
    Push(c, 0x0u);  // 00223145 push 0x00
    Push(c, c.eax);  // 00223147 push eax
    c.ebx = 0x83C9FCu;  // 00223148 mov ebx, 0x83C9FC
    W32(c.esi + 0x34u, c.eax);  // 0022314D mov [esi+0x34], eax
    CallAt(c, 0x003215C0, 0x00223155);  // 00223150 call 0x003215C0
    Push(c, c.eax);  // 00223155 push eax
    Push(c, 0x0u);  // 00223156 push 0x00
    c.ecx = c.esi;  // 00223158 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0022315D);  // 0022315A call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 0022315D mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00223160 mov edi, [esi]
    Push(c, 0x0u);  // 00223162 push 0x00
    Push(c, c.eax);  // 00223164 push eax
    c.ebx = 0x83C9ECu;  // 00223165 mov ebx, 0x83C9EC
    CallAt(c, 0x003215C0, 0x0022316F);  // 0022316A call 0x003215C0
    Push(c, c.eax);  // 0022316F push eax
    Push(c, 0x1u);  // 00223170 push 0x01
    c.ecx = c.esi;  // 00223172 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00223177);  // 00223174 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00223177 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0022317A mov edi, [esi]
    Push(c, 0x0u);  // 0022317C push 0x00
    Push(c, c.ecx);  // 0022317E push ecx
    c.ebx = 0x83C9E0u;  // 0022317F mov ebx, 0x83C9E0
    CallAt(c, 0x003215C0, 0x00223189);  // 00223184 call 0x003215C0
    Push(c, c.eax);  // 00223189 push eax
    Push(c, 0x2u);  // 0022318A push 0x02
    c.ecx = c.esi;  // 0022318C mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00223191);  // 0022318E call [edi+0x04]
    c.edx = R32(c.esi + 0x4u);  // 00223191 mov edx, [esi+0x04]
    c.ecx = R32(c.edx);  // 00223194 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 00223196 mov eax, [ecx]
    Push(c, 0x83C9CCu);  // 00223198 push 0x83C9CC
    CallAt(c, R32(c.eax + 0x30u), 0x002231A0);  // 0022319D call [eax+0x30]
    c.ecx = R32(c.esi + 0x4u);  // 002231A0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 002231A3 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 002231A6 mov edx, [ecx]
    Push(c, 0x83CA34u);  // 002231A8 push 0x83CA34
    CallAt(c, R32(c.edx + 0x30u), 0x002231B0);  // 002231AD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 002231B0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 002231B3 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 002231B6 mov edx, [ecx]
    Push(c, 0x83CA5Cu);  // 002231B8 push 0x83CA5C
    CallAt(c, R32(c.edx + 0x30u), 0x002231C0);  // 002231BD call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 002231C0 mov eax, [esi+0x34]
    Push(c, c.eax);  // 002231C3 push eax
    c.ebx = 0x82CBD0u;  // 002231C4 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x002231CE);  // 002231C9 call 0x003215C0
    Push(c, 0x98u);  // 002231CE push 0x98
    c.edi = c.eax;  // 002231D3 mov edi, eax
    CallAt(c, 0x00042C10, 0x002231DA);  // 002231D5 call 0x00042C10
    c.ebx = c.eax;  // 002231DA mov ebx, eax
    c.esp = c.esp + 0x4u;  // 002231DC add esp, 0x04
    if (c.ebx != 0) {  // 002231E1 jz 0x0022323A
        c.edx = R32(c.edi);  // 002231E3 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 002231E5 lea eax, [esp+0x08]
        Push(c, c.eax);  // 002231E9 push eax
        c.ecx = c.edi;  // 002231EA mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x002231F2);  // 002231EC call [edx+0xB4]
        c.ecx = R32(c.eax);  // 002231F2 mov ecx, [eax]
        c.edx = R32(c.edi);  // 002231F4 mov edx, [edi]
        Push(c, c.ecx);  // 002231F6 push ecx
        c.ecx = c.edi;  // 002231F7 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x002231FF);  // 002231F9 call [edx+0xA4]
        c.eax = R32(c.edi);  // 002231FF mov eax, [edi]
        Push(c, c.ecx);  // 00223201 push ecx
        FstpF_a3r9(c, c.esp);  // 00223202 fstp [esp]
        Push(c, 0x0u);  // 00223205 push 0x00
        Push(c, 0x0u);  // 00223207 push 0x00
        c.ecx = c.edi;  // 00223209 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00223211);  // 0022320B call [eax+0xCC]
        c.edx = R32(c.edi);  // 00223211 mov edx, [edi]
        Push(c, c.ecx);  // 00223213 push ecx
        c.ecx = c.edi;  // 00223214 mov ecx, edi
        FstpF_a3r9(c, c.esp);  // 00223216 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x0022321F);  // 00223219 call [edx+0xC8]
        c.eax = R32(c.edi);  // 0022321F mov eax, [edi]
        Push(c, c.ecx);  // 00223221 push ecx
        c.ecx = c.edi;  // 00223222 mov ecx, edi
        FstpF_a3r9(c, c.esp);  // 00223224 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x0022322D);  // 00223227 call [eax+0xB0]
        Push(c, c.eax);  // 0022322D push eax
        Push(c, c.ebx);  // 0022322E push ebx
        c.ecx = 0u;  // 0022322F xor ecx, ecx
        c.edx = 0u;  // 00223231 xor edx, edx
        CallAt(c, 0x00320690, 0x00223238);  // 00223233 call 0x00320690
        goto loc_0022323C;  // 00223238 jmp 0x0022323C
    }
    c.eax = 0u;  // 0022323A xor eax, eax
loc_0022323C:
    W32(c.esi + 0x38u, c.eax);  // 0022323C mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 0022323F mov edx, [eax]
    Push(c, 0x1u);  // 00223241 push 0x01
    c.ecx = c.eax;  // 00223243 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x0022324B);  // 00223245 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 0022324B mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0022324E mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00223250 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00223258);  // 00223255 call [eax+0x6C]
    c.edi = Pop(c);  // 00223258 pop edi
    c.ebx = Pop(c);  // 00223259 pop ebx
    c.ecx = Pop(c);  // 0022325A pop ecx
    return Ret(c);  // 0022325B ret
}

// FE_SetupXboxLiveSingle (00223260): fills the single player Xbox Live menu items
void FE_SetupXboxLiveSingle(X86Context& c) {
    Push(c, c.ecx);  // 00223260 push ecx
    Push(c, c.ebx);  // 00223261 push ebx
    Push(c, c.edi);  // 00223262 push edi
    c.edi = R32(c.esi);  // 00223263 mov edi, [esi]
    Push(c, 0x0u);  // 00223265 push 0x00
    Push(c, c.eax);  // 00223267 push eax
    c.ebx = 0x83C9FCu;  // 00223268 mov ebx, 0x83C9FC
    W32(c.esi + 0x34u, c.eax);  // 0022326D mov [esi+0x34], eax
    CallAt(c, 0x003215C0, 0x00223275);  // 00223270 call 0x003215C0
    Push(c, c.eax);  // 00223275 push eax
    Push(c, 0x0u);  // 00223276 push 0x00
    c.ecx = c.esi;  // 00223278 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0022327D);  // 0022327A call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 0022327D mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00223280 mov edi, [esi]
    Push(c, 0x0u);  // 00223282 push 0x00
    Push(c, c.eax);  // 00223284 push eax
    c.ebx = 0x83C9ECu;  // 00223285 mov ebx, 0x83C9EC
    CallAt(c, 0x003215C0, 0x0022328F);  // 0022328A call 0x003215C0
    Push(c, c.eax);  // 0022328F push eax
    Push(c, 0x1u);  // 00223290 push 0x01
    c.ecx = c.esi;  // 00223292 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00223297);  // 00223294 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00223297 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0022329A mov edi, [esi]
    Push(c, 0x0u);  // 0022329C push 0x00
    Push(c, c.ecx);  // 0022329E push ecx
    c.ebx = 0x83C9E0u;  // 0022329F mov ebx, 0x83C9E0
    CallAt(c, 0x003215C0, 0x002232A9);  // 002232A4 call 0x003215C0
    Push(c, c.eax);  // 002232A9 push eax
    Push(c, 0x2u);  // 002232AA push 0x02
    c.ecx = c.esi;  // 002232AC mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x002232B1);  // 002232AE call [edi+0x04]
    c.edx = R32(c.esi + 0x4u);  // 002232B1 mov edx, [esi+0x04]
    c.ecx = R32(c.edx);  // 002232B4 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 002232B6 mov eax, [ecx]
    Push(c, 0x83C9CCu);  // 002232B8 push 0x83C9CC
    CallAt(c, R32(c.eax + 0x30u), 0x002232C0);  // 002232BD call [eax+0x30]
    c.ecx = R32(c.esi + 0x4u);  // 002232C0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 002232C3 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 002232C6 mov edx, [ecx]
    Push(c, 0x83CA34u);  // 002232C8 push 0x83CA34
    CallAt(c, R32(c.edx + 0x30u), 0x002232D0);  // 002232CD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 002232D0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 002232D3 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 002232D6 mov edx, [ecx]
    Push(c, 0x83CA5Cu);  // 002232D8 push 0x83CA5C
    CallAt(c, R32(c.edx + 0x30u), 0x002232E0);  // 002232DD call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 002232E0 mov eax, [esi+0x34]
    Push(c, c.eax);  // 002232E3 push eax
    c.ebx = 0x82CBD0u;  // 002232E4 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x002232EE);  // 002232E9 call 0x003215C0
    Push(c, 0x98u);  // 002232EE push 0x98
    c.edi = c.eax;  // 002232F3 mov edi, eax
    CallAt(c, 0x00042C10, 0x002232FA);  // 002232F5 call 0x00042C10
    c.ebx = c.eax;  // 002232FA mov ebx, eax
    c.esp = c.esp + 0x4u;  // 002232FC add esp, 0x04
    if (c.ebx != 0) {  // 00223301 jz 0x0022335A
        c.edx = R32(c.edi);  // 00223303 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 00223305 lea eax, [esp+0x08]
        Push(c, c.eax);  // 00223309 push eax
        c.ecx = c.edi;  // 0022330A mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00223312);  // 0022330C call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00223312 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00223314 mov edx, [edi]
        Push(c, c.ecx);  // 00223316 push ecx
        c.ecx = c.edi;  // 00223317 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x0022331F);  // 00223319 call [edx+0xA4]
        c.eax = R32(c.edi);  // 0022331F mov eax, [edi]
        Push(c, c.ecx);  // 00223321 push ecx
        FstpF_a3r9(c, c.esp);  // 00223322 fstp [esp]
        Push(c, 0x0u);  // 00223325 push 0x00
        Push(c, 0x0u);  // 00223327 push 0x00
        c.ecx = c.edi;  // 00223329 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00223331);  // 0022332B call [eax+0xCC]
        c.edx = R32(c.edi);  // 00223331 mov edx, [edi]
        Push(c, c.ecx);  // 00223333 push ecx
        c.ecx = c.edi;  // 00223334 mov ecx, edi
        FstpF_a3r9(c, c.esp);  // 00223336 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x0022333F);  // 00223339 call [edx+0xC8]
        c.eax = R32(c.edi);  // 0022333F mov eax, [edi]
        Push(c, c.ecx);  // 00223341 push ecx
        c.ecx = c.edi;  // 00223342 mov ecx, edi
        FstpF_a3r9(c, c.esp);  // 00223344 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x0022334D);  // 00223347 call [eax+0xB0]
        Push(c, c.eax);  // 0022334D push eax
        Push(c, c.ebx);  // 0022334E push ebx
        c.ecx = 0u;  // 0022334F xor ecx, ecx
        c.edx = 0u;  // 00223351 xor edx, edx
        CallAt(c, 0x00320690, 0x00223358);  // 00223353 call 0x00320690
        goto loc_0022335C;  // 00223358 jmp 0x0022335C
    }
    c.eax = 0u;  // 0022335A xor eax, eax
loc_0022335C:
    W32(c.esi + 0x38u, c.eax);  // 0022335C mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 0022335F mov edx, [eax]
    Push(c, 0x1u);  // 00223361 push 0x01
    c.ecx = c.eax;  // 00223363 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x0022336B);  // 00223365 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 0022336B mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0022336E mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00223370 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00223378);  // 00223375 call [eax+0x6C]
    c.edi = Pop(c);  // 00223378 pop edi
    c.ebx = Pop(c);  // 00223379 pop ebx
    c.ecx = Pop(c);  // 0022337A pop ecx
    return Ret(c);  // 0022337B ret
}

// Voice_InitEngine (00223480): loads the DSP image and starts the voice chat engine
void Voice_InitEngine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 00223480 sub esp, 0x30
    Push(c, c.edi);  // 00223483 push edi
    c.eax = c.esp + 0x4u;  // 00223484 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00223488 push eax
    Push(c, 0x1u);  // 00223489 push 0x01
    c.ecx = c.esp + 0x10u;  // 0022348B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0022348F push ecx
    Push(c, 0x83CA88u);  // 00223490 push 0x83CA88
    W32(c.esp + 0x18u, 0x3u);  // 00223495 mov dword ptr [esp+0x18], 0x03
    W32(c.esp + 0x1Cu, 0x4u);  // 0022349D mov dword ptr [esp+0x1C], 0x04
    CallAt(c, 0x003C7881, 0x002234AA);  // 002234A5 call 0x003C7881
    c.eax = R32(c.esp + 0x4u);  // 002234AA mov eax, [esp+0x04]
    c.edx = 0u;  // 002234AE xor edx, edx
    W32(c.esp + 0x14u, c.edx);  // 002234B0 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.edx);  // 002234B4 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.edx);  // 002234B8 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.edx);  // 002234BC mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.edx);  // 002234C0 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.edx);  // 002234C4 mov [esp+0x28], edx
    c.edi = c.esi + 0x4434u;  // 002234C8 lea edi, [esi+0x4434]
    W32(c.esp + 0x2Cu, c.edx);  // 002234CE mov [esp+0x2C], edx
    Push(c, c.edi);  // 002234D2 push edi
    c.ecx = c.esp + 0x14u;  // 002234D3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002234D7 push ecx
    W32(c.esp + 0x38u, c.edx);  // 002234D8 mov [esp+0x38], edx
    W32(c.esp + 0x1Cu, 0x4u);  // 002234DC mov dword ptr [esp+0x1C], 0x04
    W32(c.esp + 0x18u, 0xFu);  // 002234E4 mov dword ptr [esp+0x18], 0x0F
    W32(c.esp + 0x24u, c.edx);  // 002234EC mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 002234F0 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, 0x5u);  // 002234F4 mov dword ptr [esp+0x2C], 0x05
    W32(c.esp + 0x20u, 0x4u);  // 002234FC mov dword ptr [esp+0x20], 0x04
    W32(c.esp + 0x30u, 0xAu);  // 00223504 mov dword ptr [esp+0x30], 0x0A
    CallAt(c, 0x000E09B4, 0x00223511);  // 0022350C call 0x000E09B4
    c.edx = R32(c.edi);  // 00223511 mov edx, [edi]
    Push(c, c.esi);  // 00223513 push esi
    Push(c, c.edx);  // 00223514 push edx
    CallAt(c, 0x000E0715, 0x0022351A);  // 00223515 call 0x000E0715
    c.eax = R32(0x7D0398u);  // 0022351A mov eax, [0x007D0398]
    c.ecx = R32(c.edi);  // 0022351F mov ecx, [edi]
    Push(c, c.eax);  // 00223521 push eax
    Push(c, c.ecx);  // 00223522 push ecx
    CallAt(c, 0x000E0710, 0x00223528);  // 00223523 call 0x000E0710
    c.edx = R32(0x7D0320u);  // 00223528 mov edx, [0x007D0320]
    c.eax = R32(c.edi);  // 0022352E mov eax, [edi]
    Push(c, c.edx);  // 00223530 push edx
    Push(c, c.eax);  // 00223531 push eax
    CallAt(c, 0x000E0710, 0x00223537);  // 00223532 call 0x000E0710
    c.ecx = R32(0x7D012Cu);  // 00223537 mov ecx, [0x007D012C]
    c.edx = R32(c.esi + 0x14u);  // 0022353D mov edx, [esi+0x14]
    Push(c, c.ecx);  // 00223540 push ecx
    Push(c, c.edx);  // 00223541 push edx
    W8(c.esi + 0x4438u, uint8_t(0x0u));  // 00223542 mov byte ptr [esi+0x4438], 0x00
    CallAt(c, 0x000D3F04, 0x0022354E);  // 00223549 call 0x000D3F04
    c.eax = R32(c.edi);  // 0022354E mov eax, [edi]
    c.ecx = R32(c.esi + 0x14u);  // 00223550 mov ecx, [esi+0x14]
    Push(c, c.eax);  // 00223553 push eax
    Push(c, 0x4u);  // 00223554 push 0x04
    Push(c, c.ecx);  // 00223556 push ecx
    CallAt(c, 0x000D4ACA, 0x0022355C);  // 00223557 call 0x000D4ACA
    c.edx = R32(c.esi + 0x14u);  // 0022355C mov edx, [esi+0x14]
    Push(c, 0x1u);  // 0022355F push 0x01
    Push(c, 0x5u);  // 00223561 push 0x05
    Push(c, c.edx);  // 00223563 push edx
    CallAt(c, 0x000D4ACA, 0x00223569);  // 00223564 call 0x000D4ACA
    c.ecx = R32(0x7D0090u);  // 00223569 mov ecx, [0x007D0090]
    c.edx = R32(c.esi + 0x14u);  // 0022356F mov edx, [esi+0x14]
    c.eax = c.esi + 0x24u;  // 00223572 lea eax, [esi+0x24]
    Push(c, c.eax);  // 00223575 push eax
    Push(c, 0x0u);  // 00223576 push 0x00
    Push(c, c.ecx);  // 00223578 push ecx
    Push(c, c.edx);  // 00223579 push edx
    CallAt(c, 0x000D35D6, 0x0022357F);  // 0022357A call 0x000D35D6
    c.eax = c.esi;  // 0022357F mov eax, esi
    CallAt(c, 0x00222AA0, 0x00223586);  // 00223581 call 0x00222AA0
    c.eax = R32(c.esi + 0x4470u);  // 00223586 mov eax, [esi+0x4470]
    ua = c.eax; ub = 0x3u;
    W32(c.esi + 0x4u, 0x2u);  // 0022358F mov dword ptr [esi+0x04], 0x02
    c.edi = Pop(c);  // 00223596 pop edi
    if (ua > ub) goto loc_002235C5;  // 00223597 jnbe 0x002235C5
    switch (R32(c.eax * 4 + 0x2235D0u)) {  // 00223599 jmp [eax*4+0x2235D0]
    case 0x2235A0u: goto loc_002235A0;
    case 0x2235B8u: goto loc_002235B8;
    default: return Jump(c, R32(c.eax * 4 + 0x2235D0u));
    }
loc_002235A0:
    c.eax = R32(c.esi + 0x14u);  // 002235A0 mov eax, [esi+0x14]
    Push(c, 0x1u);  // 002235A3 push 0x01
    Push(c, 0x2u);  // 002235A5 push 0x02
    Push(c, c.eax);  // 002235A7 push eax
    CallAt(c, 0x000D4ACA, 0x002235AD);  // 002235A8 call 0x000D4ACA
    c.edx = R32(c.esi);  // 002235AD mov edx, [esi]
    c.ecx = c.esi;  // 002235AF mov ecx, esi
    CallAt(c, R32(c.edx + 0x48u), 0x002235B4);  // 002235B1 call [edx+0x48]
    c.esp = c.esp + 0x30u;  // 002235B4 add esp, 0x30
    return Ret(c);  // 002235B7 ret
loc_002235B8:
    c.ecx = R32(c.esi + 0x14u);  // 002235B8 mov ecx, [esi+0x14]
    Push(c, 0x0u);  // 002235BB push 0x00
    Push(c, 0x2u);  // 002235BD push 0x02
    Push(c, c.ecx);  // 002235BF push ecx
    CallAt(c, 0x000D4ACA, 0x002235C5);  // 002235C0 call 0x000D4ACA
loc_002235C5:
    c.edx = R32(c.esi);  // 002235C5 mov edx, [esi]
    c.ecx = c.esi;  // 002235C7 mov ecx, esi
    CallAt(c, R32(c.edx + 0x48u), 0x002235CC);  // 002235C9 call [edx+0x48]
    c.esp = c.esp + 0x30u;  // 002235CC add esp, 0x30
    return Ret(c);  // 002235CF ret
}

// CL_ShutdownInput (002B3580): removes the input commands
void CL_ShutdownInput(X86Context& c) {
    Push(c, 0x835134u);  // 002B3580 push 0x835134
    CallAt(c, 0x002B1DC0, 0x002B358A);  // 002B3585 call 0x002B1DC0
    Push(c, 0x82D62Cu);  // 002B358A push 0x82D62C
    CallAt(c, 0x002B1DC0, 0x002B3594);  // 002B358F call 0x002B1DC0
    Push(c, 0x83512Cu);  // 002B3594 push 0x83512C
    CallAt(c, 0x002B1DC0, 0x002B359E);  // 002B3599 call 0x002B1DC0
    Push(c, 0x835120u);  // 002B359E push 0x835120
    CallAt(c, 0x002B1DC0, 0x002B35A8);  // 002B35A3 call 0x002B1DC0
    Push(c, 0x835114u);  // 002B35A8 push 0x835114
    CallAt(c, 0x002B1DC0, 0x002B35B2);  // 002B35AD call 0x002B1DC0
    Push(c, 0x83510Cu);  // 002B35B2 push 0x83510C
    CallAt(c, 0x002B1DC0, 0x002B35BC);  // 002B35B7 call 0x002B1DC0
    Push(c, 0x835104u);  // 002B35BC push 0x835104
    CallAt(c, 0x002B1DC0, 0x002B35C6);  // 002B35C1 call 0x002B1DC0
    Push(c, 0x8350FCu);  // 002B35C6 push 0x8350FC
    CallAt(c, 0x002B1DC0, 0x002B35D0);  // 002B35CB call 0x002B1DC0
    Push(c, 0x8350F4u);  // 002B35D0 push 0x8350F4
    CallAt(c, 0x002B1DC0, 0x002B35DA);  // 002B35D5 call 0x002B1DC0
    Push(c, 0x8350E8u);  // 002B35DA push 0x8350E8
    CallAt(c, 0x002B1DC0, 0x002B35E4);  // 002B35DF call 0x002B1DC0
    Push(c, 0x8350DCu);  // 002B35E4 push 0x8350DC
    CallAt(c, 0x002B1DC0, 0x002B35EE);  // 002B35E9 call 0x002B1DC0
    Push(c, 0x8350D4u);  // 002B35EE push 0x8350D4
    CallAt(c, 0x002B1DC0, 0x002B35F8);  // 002B35F3 call 0x002B1DC0
    Push(c, 0x8350CCu);  // 002B35F8 push 0x8350CC
    CallAt(c, 0x002B1DC0, 0x002B3602);  // 002B35FD call 0x002B1DC0
    Push(c, 0x8350C4u);  // 002B3602 push 0x8350C4
    CallAt(c, 0x002B1DC0, 0x002B360C);  // 002B3607 call 0x002B1DC0
    Push(c, 0x8350BCu);  // 002B360C push 0x8350BC
    CallAt(c, 0x002B1DC0, 0x002B3616);  // 002B3611 call 0x002B1DC0
    Push(c, 0x8350B0u);  // 002B3616 push 0x8350B0
    CallAt(c, 0x002B1DC0, 0x002B3620);  // 002B361B call 0x002B1DC0
    c.esp = c.esp + 0x40u;  // 002B3620 add esp, 0x40
    Push(c, 0x8350A4u);  // 002B3623 push 0x8350A4
    CallAt(c, 0x002B1DC0, 0x002B362D);  // 002B3628 call 0x002B1DC0
    Push(c, 0x83509Cu);  // 002B362D push 0x83509C
    CallAt(c, 0x002B1DC0, 0x002B3637);  // 002B3632 call 0x002B1DC0
    Push(c, 0x835094u);  // 002B3637 push 0x835094
    CallAt(c, 0x002B1DC0, 0x002B3641);  // 002B363C call 0x002B1DC0
    Push(c, 0x835088u);  // 002B3641 push 0x835088
    CallAt(c, 0x002B1DC0, 0x002B364B);  // 002B3646 call 0x002B1DC0
    Push(c, 0x83507Cu);  // 002B364B push 0x83507C
    CallAt(c, 0x002B1DC0, 0x002B3655);  // 002B3650 call 0x002B1DC0
    Push(c, 0x835070u);  // 002B3655 push 0x835070
    CallAt(c, 0x002B1DC0, 0x002B365F);  // 002B365A call 0x002B1DC0
    Push(c, 0x835064u);  // 002B365F push 0x835064
    CallAt(c, 0x002B1DC0, 0x002B3669);  // 002B3664 call 0x002B1DC0
    Push(c, 0x82DFA8u);  // 002B3669 push 0x82DFA8
    CallAt(c, 0x002B1DC0, 0x002B3673);  // 002B366E call 0x002B1DC0
    Push(c, 0x83505Cu);  // 002B3673 push 0x83505C
    CallAt(c, 0x002B1DC0, 0x002B367D);  // 002B3678 call 0x002B1DC0
    Push(c, 0x82D6ACu);  // 002B367D push 0x82D6AC
    CallAt(c, 0x002B1DC0, 0x002B3687);  // 002B3682 call 0x002B1DC0
    Push(c, 0x835054u);  // 002B3687 push 0x835054
    CallAt(c, 0x002B1DC0, 0x002B3691);  // 002B368C call 0x002B1DC0
    Push(c, 0x82D694u);  // 002B3691 push 0x82D694
    CallAt(c, 0x002B1DC0, 0x002B369B);  // 002B3696 call 0x002B1DC0
    Push(c, 0x83504Cu);  // 002B369B push 0x83504C
    CallAt(c, 0x002B1DC0, 0x002B36A5);  // 002B36A0 call 0x002B1DC0
    Push(c, 0x82DFC0u);  // 002B36A5 push 0x82DFC0
    CallAt(c, 0x002B1DC0, 0x002B36AF);  // 002B36AA call 0x002B1DC0
    Push(c, 0x835040u);  // 002B36AF push 0x835040
    CallAt(c, 0x002B1DC0, 0x002B36B9);  // 002B36B4 call 0x002B1DC0
    Push(c, 0x82D640u);  // 002B36B9 push 0x82D640
    CallAt(c, 0x002B1DC0, 0x002B36C3);  // 002B36BE call 0x002B1DC0
    c.esp = c.esp + 0x40u;  // 002B36C3 add esp, 0x40
    Push(c, 0x835038u);  // 002B36C6 push 0x835038
    CallAt(c, 0x002B1DC0, 0x002B36D0);  // 002B36CB call 0x002B1DC0
    Push(c, 0x82BE38u);  // 002B36D0 push 0x82BE38
    CallAt(c, 0x002B1DC0, 0x002B36DA);  // 002B36D5 call 0x002B1DC0
    Push(c, 0x83502Cu);  // 002B36DA push 0x83502C
    CallAt(c, 0x002B1DC0, 0x002B36E4);  // 002B36DF call 0x002B1DC0
    Push(c, 0x82BE5Cu);  // 002B36E4 push 0x82BE5C
    CallAt(c, 0x002B1DC0, 0x002B36EE);  // 002B36E9 call 0x002B1DC0
    Push(c, 0x835020u);  // 002B36EE push 0x835020
    CallAt(c, 0x002B1DC0, 0x002B36F8);  // 002B36F3 call 0x002B1DC0
    Push(c, 0x835018u);  // 002B36F8 push 0x835018
    CallAt(c, 0x002B1DC0, 0x002B3702);  // 002B36FD call 0x002B1DC0
    Push(c, 0x835010u);  // 002B3702 push 0x835010
    CallAt(c, 0x002B1DC0, 0x002B370C);  // 002B3707 call 0x002B1DC0
    Push(c, 0x82D654u);  // 002B370C push 0x82D654
    CallAt(c, 0x002B1DC0, 0x002B3716);  // 002B3711 call 0x002B1DC0
    Push(c, 0x835008u);  // 002B3716 push 0x835008
    CallAt(c, 0x002B1DC0, 0x002B3720);  // 002B371B call 0x002B1DC0
    Push(c, 0x835000u);  // 002B3720 push 0x835000
    CallAt(c, 0x002B1DC0, 0x002B372A);  // 002B3725 call 0x002B1DC0
    Push(c, 0x834FF8u);  // 002B372A push 0x834FF8
    CallAt(c, 0x002B1DC0, 0x002B3734);  // 002B372F call 0x002B1DC0
    Push(c, 0x82D610u);  // 002B3734 push 0x82D610
    CallAt(c, 0x002B1DC0, 0x002B373E);  // 002B3739 call 0x002B1DC0
    Push(c, 0x82BED8u);  // 002B373E push 0x82BED8
    CallAt(c, 0x002B1DC0, 0x002B3748);  // 002B3743 call 0x002B1DC0
    Push(c, 0x834FE8u);  // 002B3748 push 0x834FE8
    CallAt(c, 0x002B1DC0, 0x002B3752);  // 002B374D call 0x002B1DC0
    Push(c, 0x834FDCu);  // 002B3752 push 0x834FDC
    CallAt(c, 0x002B1DC0, 0x002B375C);  // 002B3757 call 0x002B1DC0
    Push(c, 0x834FD4u);  // 002B375C push 0x834FD4
    CallAt(c, 0x002B1DC0, 0x002B3766);  // 002B3761 call 0x002B1DC0
    c.esp = c.esp + 0x40u;  // 002B3766 add esp, 0x40
    Push(c, 0x834FC8u);  // 002B3769 push 0x834FC8
    CallAt(c, 0x002B1DC0, 0x002B3773);  // 002B376E call 0x002B1DC0
    Push(c, 0x834FBCu);  // 002B3773 push 0x834FBC
    CallAt(c, 0x002B1DC0, 0x002B377D);  // 002B3778 call 0x002B1DC0
    Push(c, 0x834FB0u);  // 002B377D push 0x834FB0
    CallAt(c, 0x002B1DC0, 0x002B3787);  // 002B3782 call 0x002B1DC0
    Push(c, 0x82D5ACu);  // 002B3787 push 0x82D5AC
    CallAt(c, 0x002B1DC0, 0x002B3791);  // 002B378C call 0x002B1DC0
    Push(c, 0x834F98u);  // 002B3791 push 0x834F98
    CallAt(c, 0x002B1DC0, 0x002B379B);  // 002B3796 call 0x002B1DC0
    Push(c, 0x82D5D4u);  // 002B379B push 0x82D5D4
    CallAt(c, 0x002B1DC0, 0x002B37A5);  // 002B37A0 call 0x002B1DC0
    Push(c, 0x834F84u);  // 002B37A5 push 0x834F84
    CallAt(c, 0x002B1DC0, 0x002B37AF);  // 002B37AA call 0x002B1DC0
    Push(c, 0x82D678u);  // 002B37AF push 0x82D678
    CallAt(c, 0x002B1DC0, 0x002B37B9);  // 002B37B4 call 0x002B1DC0
    Push(c, 0x834F74u);  // 002B37B9 push 0x834F74
    CallAt(c, 0x002B1DC0, 0x002B37C3);  // 002B37BE call 0x002B1DC0
    Push(c, 0x834F64u);  // 002B37C3 push 0x834F64
    CallAt(c, 0x002B1DC0, 0x002B37CD);  // 002B37C8 call 0x002B1DC0
    Push(c, 0x834F54u);  // 002B37CD push 0x834F54
    CallAt(c, 0x002B1DC0, 0x002B37D7);  // 002B37D2 call 0x002B1DC0
    c.esp = c.esp + 0x2Cu;  // 002B37D7 add esp, 0x2C
    return Ret(c);  // 002B37DA ret
}

// CL_WritePacket (002B37E0): builds and sends the client's command packet
void CL_WritePacket(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002B37E0 push ebp
    c.ebp = c.esp;  // 002B37E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002B37E3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x848u;  // 002B37E6 sub esp, 0x848
    c.eax = R32(0x92BDF0u);  // 002B37EC mov eax, [0x0092BDF0]
    ua = c.eax; ub = 0x3u;
    Push(c, c.ebx);  // 002B37F4 push ebx
    Push(c, c.ebp);  // 002B37F5 push ebp
    Push(c, c.esi);  // 002B37F6 push esi
    Push(c, c.edi);  // 002B37F7 push edi
    if (ua == ub) goto loc_002B39C9;  // 002B37F8 jz 0x002B39C9
    if (c.eax == 0x4u) goto loc_002B39C9;  // 002B3801 jz 0x002B39C9
    c.eax = 0u;  // 002B3807 xor eax, eax
    c.ecx = 0xBu;  // 002B3809 mov ecx, 0x0B
    c.edi = c.esp + 0x2Cu;  // 002B380E lea edi, [esp+0x2C]
    x86_rep_stos(c, kernel::g_base, 4);  // 002B3812 rep stosd
    W32(c.esp + 0x18u, c.eax);  // 002B3814 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 002B3818 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 002B381C mov [esp+0x20], eax
    c.ecx = c.esp + 0x58u;  // 002B3820 lea ecx, [esp+0x58]
    W32(c.esp + 0x24u, c.eax);  // 002B3824 mov [esp+0x24], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 002B3828 mov [esp+0x1C], ecx
    c.ecx = 0x200u;  // 002B382C mov ecx, 0x200
    c.edi = c.esp + 0x58u;  // 002B3831 lea edi, [esp+0x58]
    x86_rep_stos(c, kernel::g_base, 4);  // 002B3835 rep stosd
    c.edx = R32(0x9617A4u);  // 002B3837 mov edx, [0x009617A4]
    W32(c.esp + 0x28u, c.eax);  // 002B383D mov [esp+0x28], eax
    Push(c, c.edx);  // 002B3841 push edx
    c.eax = c.esp + 0x1Cu;  // 002B3842 lea eax, [esp+0x1C]
    c.ebp = c.esp + 0x30u;  // 002B3846 lea ebp, [esp+0x30]
    W32(c.esp + 0x24u, 0x800u);  // 002B384A mov dword ptr [esp+0x24], 0x800
    CallAt(c, 0x002AA6E0, 0x002B3857);  // 002B3852 call 0x002AA6E0
    c.eax = R32(0x9315FCu);  // 002B3857 mov eax, [0x009315FC]
    Push(c, c.eax);  // 002B385C push eax
    c.eax = c.esp + 0x20u;  // 002B385D lea eax, [esp+0x20]
    CallAt(c, 0x002AA6E0, 0x002B3866);  // 002B3861 call 0x002AA6E0
    c.ecx = R32(0x931600u);  // 002B3866 mov ecx, [0x00931600]
    Push(c, c.ecx);  // 002B386C push ecx
    CallAt(c, 0x002AA6E0, 0x002B3872);  // 002B386D call 0x002AA6E0
    c.eax = R32(0x92F5F8u);  // 002B3872 mov eax, [0x0092F5F8]
    c.ecx = R32(0x92F5F4u);  // 002B3877 mov ecx, [0x0092F5F4]
    c.esp = c.esp + 0xCu;  // 002B387D add esp, 0x0C
    c.eax = c.eax + 1u;  // 002B3880 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 002B3883 mov [esp+0x14], eax
    if (int32_t(ua) > int32_t(ub)) goto loc_002B38E9;  // 002B3887 jnle 0x002B38E9
    goto loc_002B3890;  // 002B3889 jmp 0x002B3890
loc_002B388B:
    c.eax = R32(c.esp + 0x14u);  // 002B388B mov eax, [esp+0x14]
loc_002B3890:
    c.edx = R32(c.esp + 0x1Cu);  // 002B3890 mov edx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x24u);  // 002B3894 mov ecx, [esp+0x24]
    c.ebx = R32(c.esp + 0x14u);  // 002B3898 mov ebx, [esp+0x14]
    W8(c.edx + c.ecx * 1, uint8_t(0x2u));  // 002B389C mov byte ptr [edx+ecx*1], 0x02
    W8(c.edx + c.ecx * 1 + 0x1u, uint8_t((c.eax & 0xFF)));  // 002B38A0 mov byte ptr [edx+ecx*1+0x01], al
    c.ecx = c.ecx + 1u;  // 002B38A4 inc ecx
    W8(c.edx + c.ecx * 1 + 0x1u, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B38A5 mov byte ptr [edx+ecx*1+0x01], ah
    c.ecx = c.ecx + 1u;  // 002B38A9 inc ecx
    c.ebx = c.ebx >> 16u;  // 002B38AA shr ebx, 0x10
    W8(c.edx + c.ecx * 1 + 0x1u, uint8_t((c.ebx & 0xFF)));  // 002B38AD mov byte ptr [edx+ecx*1+0x01], bl
    c.ebx = R32(c.esp + 0x14u);  // 002B38B1 mov ebx, [esp+0x14]
    c.ecx = c.ecx + 1u;  // 002B38B5 inc ecx
    c.ecx = c.ecx + 1u;  // 002B38B6 inc ecx
    c.ebx = c.ebx >> 24u;  // 002B38B7 shr ebx, 0x18
    c.eax = c.eax & 0x3Fu;  // 002B38BA and eax, 0x3F
    W8(c.edx + c.ecx * 1, uint8_t((c.ebx & 0xFF)));  // 002B38BD mov byte ptr [edx+ecx*1], bl
    c.eax = c.eax << 7u;  // 002B38C0 shl eax, 0x07
    c.ecx = c.ecx + 1u;  // 002B38C3 inc ecx
    c.eax = c.eax + 0x92F5FCu;  // 002B38C4 add eax, 0x92F5FC
    c.ebx = c.esp + 0x18u;  // 002B38C9 lea ebx, [esp+0x18]
    W32(c.esp + 0x24u, c.ecx);  // 002B38CD mov [esp+0x24], ecx
    CallAt(c, 0x002B1B60, 0x002B38D6);  // 002B38D1 call 0x002B1B60
    c.eax = R32(c.esp + 0x14u);  // 002B38D6 mov eax, [esp+0x14]
    c.ecx = R32(0x92F5F4u);  // 002B38DA mov ecx, [0x0092F5F4]
    c.eax = c.eax + 1u;  // 002B38E0 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 002B38E3 mov [esp+0x14], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B388B;  // 002B38E7 jle 0x002B388B
loc_002B38E9:
    c.ebx = R32(0x9622ACu);  // 002B38E9 mov ebx, [0x009622AC]
    c.ebx = c.ebx - R32(0x9622C0u);  // 002B38EF sub ebx, [0x009622C0]
    if (int32_t(c.ebx) > int32_t(0x20u)) {  // 002B38F8 jle 0x002B3901
        c.ebx = 0x20u;  // 002B38FA mov ebx, 0x20
        goto loc_002B390A;  // 002B38FF jmp 0x002B390A
    }
    if (int32_t(c.ebx) < int32_t(0x1u)) goto loc_002B398C;  // 002B3904 jl 0x002B398C
loc_002B390A:
    c.edx = R32(0x929808u);  // 002B390A mov edx, [0x00929808]
    c.eax = R32(c.edx + 0x20u);  // 002B3910 mov eax, [edx+0x20]
    if (c.eax != 0) goto loc_002B393B;  // 002B3915 jnz 0x002B393B
    c.eax = R32(0x960160u);  // 002B3917 mov eax, [0x00960160]
    if (c.eax == 0) goto loc_002B393B;  // 002B391E jz 0x002B393B
    c.eax = R32(0x9315FCu);  // 002B3920 mov eax, [0x009315FC]
    if (c.eax != R32(0x96016Cu)) goto loc_002B393B;  // 002B392B jnz 0x002B393B
    c.ecx = R32(c.esp + 0x1Cu);  // 002B392D mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x24u);  // 002B3931 mov eax, [esp+0x24]
    W8(c.ecx + c.eax * 1, uint8_t(0x0u));  // 002B3935 mov byte ptr [ecx+eax*1], 0x00
    goto loc_002B3947;  // 002B3939 jmp 0x002B3947
loc_002B393B:
    c.ecx = R32(c.esp + 0x1Cu);  // 002B393B mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x24u);  // 002B393F mov eax, [esp+0x24]
    W8(c.ecx + c.eax * 1, uint8_t(0x1u));  // 002B3943 mov byte ptr [ecx+eax*1], 0x01
loc_002B3947:
    c.eax = c.eax + 1u;  // 002B3947 inc eax
    W8(c.ecx + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B3948 mov byte ptr [ecx+eax*1], bl
    c.eax = c.eax + 1u;  // 002B394B inc eax
    c.edi = 0u;  // 002B394C xor edi, edi
    ua = c.ebx;
    W32(c.esp + 0x24u, c.eax);  // 002B3950 mov [esp+0x24], eax
    if (int32_t(ua) <= 0) goto loc_002B3994;  // 002B3954 jle 0x002B3994
    goto loc_002B3960;  // 002B3956 jmp 0x002B3960
loc_002B3960:
    c.ecx = R32(0x9622ACu);  // 002B3960 mov ecx, [0x009622AC]
    c.ecx = c.ecx - c.ebx;  // 002B3966 sub ecx, ebx
    c.esi = c.ecx + c.edi * 1 + 0x1u;  // 002B3968 lea esi, [ecx+edi*1+0x01]
    c.esi = c.esi & 0x3Fu;  // 002B396C and esi, 0x3F
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x2Cu));  // 002B396F imul esi, esi, 0x2C
    c.esi = c.esi + 0x9617ACu;  // 002B3972 add esi, 0x9617AC
    c.edx = c.esi;  // 002B3978 mov edx, esi
    c.eax = c.ebp;  // 002B397A mov eax, ebp
    c.ecx = c.esp + 0x18u;  // 002B397C lea ecx, [esp+0x18]
    CallAt(c, 0x002B1780, 0x002B3985);  // 002B3980 call 0x002B1780
    c.edi = c.edi + 1u;  // 002B3985 inc edi
    ua = c.edi; ub = c.ebx;
    c.ebp = c.esi;  // 002B3988 mov ebp, esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002B3960;  // 002B398A jl 0x002B3960
loc_002B398C:
    c.ecx = R32(c.esp + 0x1Cu);  // 002B398C mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x24u);  // 002B3990 mov eax, [esp+0x24]
loc_002B3994:
    c.edx = R32(0x92BE98u);  // 002B3994 mov edx, [0x0092BE98]
    W32(0x9622C8u, c.edx);  // 002B399A mov [0x009622C8], edx
    c.edx = R32(c.ebp);  // 002B39A0 mov edx, [ebp]
    W32(0x9622C4u, c.edx);  // 002B39A3 mov [0x009622C4], edx
    c.edx = R32(0x9622ACu);  // 002B39A9 mov edx, [0x009622AC]
    W32(0x9622C0u, c.edx);  // 002B39AF mov [0x009622C0], edx
    W8(c.ecx + c.eax * 1, uint8_t(0x3u));  // 002B39B5 mov byte ptr [ecx+eax*1], 0x03
    c.eax = c.eax + 1u;  // 002B39B9 inc eax
    Push(c, c.ecx);  // 002B39BA push ecx
    Push(c, c.eax);  // 002B39BB push eax
    c.eax = 0x933608u;  // 002B39BC mov eax, 0x933608
    CallAt(c, 0x002B1480, 0x002B39C6);  // 002B39C1 call 0x002B1480
    c.esp = c.esp + 0x8u;  // 002B39C6 add esp, 0x08
loc_002B39C9:
    c.edi = Pop(c);  // 002B39C9 pop edi
    c.esi = Pop(c);  // 002B39CA pop esi
    c.ebp = Pop(c);  // 002B39CB pop ebp
    c.ebx = Pop(c);  // 002B39CC pop ebx
    c.esp = c.ebp;  // 002B39CD mov esp, ebp
    c.ebp = Pop(c);  // 002B39CF pop ebp
    return Ret(c);  // 002B39D0 ret
}

// VM_Create (002F2B80): creates a game, cgame or ui VM
void VM_Create(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002F2B80 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002F2B81 mov ebp, [esp+0x08]
    ua = c.ebp;
    Push(c, c.esi);  // 002F2B87 push esi
    Push(c, c.edi);  // 002F2B88 push edi
    if (ua == 0) goto loc_002F2B99;  // 002F2B89 jz 0x002F2B99
    if (uint32_t(R8(c.ebp)) == 0x0u) goto loc_002F2B99;  // 002F2B8F jz 0x002F2B99
    c.eax = R32(c.esp + 0x14u);  // 002F2B91 mov eax, [esp+0x14]
    if (c.eax != 0) goto loc_002F2BA8;  // 002F2B97 jnz 0x002F2BA8
loc_002F2B99:
    Push(c, 0x832B4Cu);  // 002F2B99 push 0x832B4C
    Push(c, 0x0u);  // 002F2B9E push 0x00
    CallAt(c, 0x002938F0, 0x002F2BA5);  // 002F2BA0 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002F2BA5 add esp, 0x08
loc_002F2BA8:
    c.edi = 0u;  // 002F2BA8 xor edi, edi
    c.esi = 0x927C3Cu;  // 002F2BAA mov esi, 0x927C3C
loc_002F2BB0:
    if (c.esi == 0) goto loc_002F2BCF;  // 002F2BB2 jz 0x002F2BCF
    if (c.ebp == 0) goto loc_002F2BCF;  // 002F2BB6 jz 0x002F2BCF
    Push(c, 0x1869Fu);  // 002F2BB8 push 0x1869F
    Push(c, c.ebp);  // 002F2BBD push ebp
    Push(c, c.esi);  // 002F2BBE push esi
    CallAt(c, 0x000441C0, 0x002F2BC4);  // 002F2BBF call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002F2BC4 add esp, 0x0C
    if (c.eax == 0) goto loc_002F2C81;  // 002F2BC9 jz 0x002F2C81
loc_002F2BCF:
    c.esi = c.esi + 0x8Cu;  // 002F2BCF add esi, 0x8C
    c.edi = c.edi + 1u;  // 002F2BD5 inc edi
    if (int32_t(c.esi) < int32_t(0x927DE0u)) goto loc_002F2BB0;  // 002F2BDC jl 0x002F2BB0
    c.eax = 0u;  // 002F2BDE xor eax, eax
    c.ecx = 0x927C3Cu;  // 002F2BE0 mov ecx, 0x927C3C
loc_002F2BE5:
    if (uint32_t(R8(c.ecx)) != 0x0u) {  // 002F2BE8 jz 0x002F2BF9
        c.ecx = c.ecx + 0x8Cu;  // 002F2BEA add ecx, 0x8C
        c.eax = c.eax + 1u;  // 002F2BF0 inc eax
        if (int32_t(c.ecx) < int32_t(0x927DE0u)) goto loc_002F2BE5;  // 002F2BF7 jl 0x002F2BE5
    }
    if (c.eax == 0x3u) {  // 002F2BFC jnz 0x002F2C0D
        Push(c, 0x832B30u);  // 002F2BFE push 0x832B30
        Push(c, 0x0u);  // 002F2C03 push 0x00
        CallAt(c, 0x002938F0, 0x002F2C0A);  // 002F2C05 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002F2C0A add esp, 0x08
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x8Cu));  // 002F2C0D imul eax, eax, 0x8C
    Push(c, c.ebx);  // 002F2C13 push ebx
    c.eax = c.eax + 0x927C38u;  // 002F2C14 add eax, 0x927C38
    c.ebx = c.eax;  // 002F2C19 mov ebx, eax
    Push(c, 0x7Fu);  // 002F2C1B push 0x7F
    c.esi = c.ebx + 0x4u;  // 002F2C1D lea esi, [ebx+0x04]
    Push(c, c.ebp);  // 002F2C20 push ebp
    Push(c, c.esi);  // 002F2C21 push esi
    CallAt(c, 0x001EED80, 0x002F2C27);  // 002F2C22 call 0x001EED80
    c.eax = R32(c.esp + 0x24u);  // 002F2C27 mov eax, [esp+0x24]
    W8(c.esi + 0x7Fu, uint8_t(0x0u));  // 002F2C2B mov byte ptr [esi+0x7F], 0x00
    c.esp = c.esp + 0xCu;  // 002F2C2F add esp, 0x0C
    c.edi = 0x832B2Cu;  // 002F2C32 mov edi, 0x832B2C
    c.esi = c.ebp;  // 002F2C37 mov esi, ebp
    c.ecx = 0x3u;  // 002F2C39 mov ecx, 0x03
    c.edx = 0u;  // 002F2C3E xor edx, edx
    W32(c.ebx, c.eax);  // 002F2C40 mov [ebx], eax
    // repe cmpsb: [esi] against [edi] while equal (ecx the bytes left, as the game leaves it)
    ua = 0u;
    while (c.ecx != 0) {
        const uint8_t a = R8(c.esi), b = R8(c.edi);
        c.esi = c.esi + (c.df ? 0xFFFFFFFFu : 1u);
        c.edi = c.edi + (c.df ? 0xFFFFFFFFu : 1u);
        c.ecx = c.ecx - 1u;
        ua = (a != b) ? 1u : 0u;
        if (ua != 0) break;
    }
    if (ua == 0) goto loc_002F2CCF;  // 002F2C44 jz 0x002F2CCF
    c.edi = 0x832DF0u;  // 002F2C4A mov edi, 0x832DF0
    c.esi = c.ebp;  // 002F2C4F mov esi, ebp
    c.ecx = 0x5u;  // 002F2C51 mov ecx, 0x05
    c.eax = 0u;  // 002F2C56 xor eax, eax
    // repe cmpsb: [esi] against [edi] while equal (ecx the bytes left, as the game leaves it)
    ua = 0u;
    while (c.ecx != 0) {
        const uint8_t a = R8(c.esi), b = R8(c.edi);
        c.esi = c.esi + (c.df ? 0xFFFFFFFFu : 1u);
        c.edi = c.edi + (c.df ? 0xFFFFFFFFu : 1u);
        c.ecx = c.ecx - 1u;
        ua = (a != b) ? 1u : 0u;
        if (ua != 0) break;
    }
    if (ua != 0) goto loc_002F2C92;  // 002F2C5A jnz 0x002F2C92
    W32(c.ebx + 0x84u, 0xFFFFFFFFu);  // 002F2C5C mov dword ptr [ebx+0x84], 0xFFFFFFFF
    W32(c.ebx + 0x88u, 0x273D70u);  // 002F2C66 mov dword ptr [ebx+0x88], 0x273D70
    c.eax = c.ebx;  // 002F2C70 mov eax, ebx
    c.ebx = Pop(c);  // 002F2C72 pop ebx
    c.edi = Pop(c);  // 002F2C73 pop edi
    c.esi = Pop(c);  // 002F2C74 pop esi
    W32(0x8DB08Cu, 0x2A8580u);  // 002F2C75 mov dword ptr [0x008DB08C], 0x2A8580
    c.ebp = Pop(c);  // 002F2C7F pop ebp
    return Ret(c);  // 002F2C80 ret
loc_002F2C81:
    c.eax = c.edi;  // 002F2C81 mov eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x8Cu));  // 002F2C83 imul eax, eax, 0x8C
    c.edi = Pop(c);  // 002F2C89 pop edi
    c.esi = Pop(c);  // 002F2C8A pop esi
    c.eax = c.eax + 0x927C38u;  // 002F2C8B add eax, 0x927C38
    c.ebp = Pop(c);  // 002F2C90 pop ebp
    return Ret(c);  // 002F2C91 ret
loc_002F2C92:
    c.edi = 0x83521Cu;  // 002F2C92 mov edi, 0x83521C
    c.esi = c.ebp;  // 002F2C97 mov esi, ebp
    c.ecx = 0x6u;  // 002F2C99 mov ecx, 0x06
    c.edx = 0u;  // 002F2C9E xor edx, edx
    // repe cmpsb: [esi] against [edi] while equal (ecx the bytes left, as the game leaves it)
    ua = 0u;
    while (c.ecx != 0) {
        const uint8_t a = R8(c.esi), b = R8(c.edi);
        c.esi = c.esi + (c.df ? 0xFFFFFFFFu : 1u);
        c.edi = c.edi + (c.df ? 0xFFFFFFFFu : 1u);
        c.ecx = c.ecx - 1u;
        ua = (a != b) ? 1u : 0u;
        if (ua != 0) break;
    }
    if (ua != 0) goto loc_002F2CCF;  // 002F2CA2 jnz 0x002F2CCF
    c.eax = R32(c.esp + 0x18u);  // 002F2CA4 mov eax, [esp+0x18]
    W32(c.ebx, c.eax);  // 002F2CA8 mov [ebx], eax
    W32(c.ebx + 0x84u, 0xFFFFFFFFu);  // 002F2CAA mov dword ptr [ebx+0x84], 0xFFFFFFFF
    W32(c.ebx + 0x88u, 0x28B960u);  // 002F2CB4 mov dword ptr [ebx+0x88], 0x28B960
    c.eax = c.ebx;  // 002F2CBE mov eax, ebx
    c.ebx = Pop(c);  // 002F2CC0 pop ebx
    c.edi = Pop(c);  // 002F2CC1 pop edi
    c.esi = Pop(c);  // 002F2CC2 pop esi
    W32(0x8DA6D0u, 0x2A8580u);  // 002F2CC3 mov dword ptr [0x008DA6D0], 0x2A8580
    c.ebp = Pop(c);  // 002F2CCD pop ebp
    return Ret(c);  // 002F2CCE ret
loc_002F2CCF:
    c.ebx = Pop(c);  // 002F2CCF pop ebx
    c.edi = Pop(c);  // 002F2CD0 pop edi
    c.esi = Pop(c);  // 002F2CD1 pop esi
    c.eax = 0u;  // 002F2CD2 xor eax, eax
    c.ebp = Pop(c);  // 002F2CD4 pop ebp
    return Ret(c);  // 002F2CD5 ret
}
}  // namespace decomp

DECOMP_FUNC(00223140) { decomp::FE_SetupInGameLiveOptions(ctx); }
DECOMP_FUNC(00223260) { decomp::FE_SetupXboxLiveSingle(ctx); }
DECOMP_FUNC(00223480) { decomp::Voice_InitEngine(ctx); }
DECOMP_FUNC(002B3580) { decomp::CL_ShutdownInput(ctx); }
DECOMP_FUNC(002B37E0) { decomp::CL_WritePacket(ctx); }
DECOMP_FUNC(002F2B80) { decomp::VM_Create(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r10(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r10(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r10(c, 0));
    x87_pop(c);
}
}  // namespace

// Voice_UpdatePlaybackPriorities (002214B0): updates the playback priority of each remote talker
void Voice_UpdatePlaybackPriorities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002214B0 sub esp, 0x08
    Push(c, c.ebp);  // 002214B3 push ebp
    Push(c, c.esi);  // 002214B4 push esi
    Push(c, c.edi);  // 002214B5 push edi
    c.esi = c.ebx + 0x3FD4u;  // 002214B6 lea esi, [ebx+0x3FD4]
    W32(c.esp + 0x10u, 0xFu);  // 002214BC mov dword ptr [esp+0x10], 0x0F
loc_002214C4:
    c.eax = R32(c.esi);  // 002214C4 mov eax, [esi]
    c.eax = c.eax | R32(c.esi + 0x4u);  // 002214C6 or eax, [esi+0x04]
    if (c.eax == 0) goto loc_002216C0;  // 002214C9 jz 0x002216C0
    ua = R32(c.ebx + 0x4470u); ub = 0x1u;
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 002214D6 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    if (ua != ub) goto loc_002215CD;  // 002214DE jnz 0x002215CD
    c.eax = R32(c.ebx + 0x64u);  // 002214E4 mov eax, [ebx+0x64]
    if (c.eax != 0) goto loc_00221564;  // 002214E9 jnz 0x00221564
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 002214EB mov al, byte ptr [esi+0x40]
    if ((c.eax & 0xFF) != 0) goto loc_00221531;  // 002214F0 jnz 0x00221531
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Cu)));  // 002214F2 mov al, byte ptr [esi+0x3C]
    if ((c.eax & 0xFF) != 0) goto loc_00221531;  // 002214F7 jnz 0x00221531
    c.edi = 0u;  // 002214F9 xor edi, edi
    goto loc_00221500;  // 002214FB jmp 0x00221500
loc_00221500:
    Push(c, 0x0u);  // 00221500 push 0x00
    Push(c, c.edi);  // 00221502 push edi
    c.esp = c.esp - 0xCu;  // 00221503 sub esp, 0x0C
    c.ecx = c.esi;  // 00221506 mov ecx, esi
    c.eax = R32(c.ecx);  // 00221508 mov eax, [ecx]
    c.edx = c.esp;  // 0022150A mov edx, esp
    W32(c.edx, c.eax);  // 0022150C mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0022150E mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 00221511 mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 00221514 mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.ecx);  // 00221517 mov [edx+0x08], ecx
    c.edx = R32(c.ebx + 0x4434u);  // 0022151A mov edx, [ebx+0x4434]
    Push(c, c.edx);  // 00221520 push edx
    CallAt(c, 0x000E07E5, 0x00221526);  // 00221521 call 0x000E07E5
    c.edi = c.edi + 1u;  // 00221526 inc edi
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_00221500;  // 0022152A jl 0x00221500
    goto loc_00221696;  // 0022152C jmp 0x00221696
loc_00221531:
    c.edi = 0u;  // 00221531 xor edi, edi
loc_00221533:
    Push(c, 0xFFFFFFFFu);  // 00221533 push 0xFFFFFFFF
    Push(c, c.edi);  // 00221535 push edi
    c.esp = c.esp - 0xCu;  // 00221536 sub esp, 0x0C
    c.eax = c.esi;  // 00221539 mov eax, esi
    c.edx = R32(c.eax);  // 0022153B mov edx, [eax]
    c.ecx = c.esp;  // 0022153D mov ecx, esp
    W32(c.ecx, c.edx);  // 0022153F mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00221541 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00221544 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00221547 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0022154A mov [ecx+0x08], eax
    c.ecx = R32(c.ebx + 0x4434u);  // 0022154D mov ecx, [ebx+0x4434]
    Push(c, c.ecx);  // 00221553 push ecx
    CallAt(c, 0x000E07E5, 0x00221559);  // 00221554 call 0x000E07E5
    c.edi = c.edi + 1u;  // 00221559 inc edi
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_00221533;  // 0022155D jl 0x00221533
    goto loc_00221696;  // 0022155F jmp 0x00221696
loc_00221564:
    if (c.eax != 0x1u) goto loc_00221696;  // 00221567 jnz 0x00221696
    c.edi = 0u;  // 0022156D xor edi, edi
loc_00221570:
    Push(c, 0xFFFFFFFFu);  // 00221570 push 0xFFFFFFFF
    Push(c, c.edi);  // 00221572 push edi
    c.esp = c.esp - 0xCu;  // 00221573 sub esp, 0x0C
    c.edx = c.esi;  // 00221576 mov edx, esi
    c.ecx = R32(c.edx);  // 00221578 mov ecx, [edx]
    c.eax = c.esp;  // 0022157A mov eax, esp
    W32(c.eax, c.ecx);  // 0022157C mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022157E mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00221581 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 00221584 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 00221587 mov [eax+0x08], edx
    c.eax = R32(c.ebx + 0x4434u);  // 0022158A mov eax, [ebx+0x4434]
    Push(c, c.eax);  // 00221590 push eax
    CallAt(c, 0x000E07E5, 0x00221596);  // 00221591 call 0x000E07E5
    c.edi = c.edi + 1u;  // 00221596 inc edi
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_00221570;  // 0022159A jl 0x00221570
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x4438u)));  // 0022159C mov al, byte ptr [ebx+0x4438]
    if ((c.eax & 0xFF) != 0) goto loc_00221696;  // 002215A4 jnz 0x00221696
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 002215AA mov al, byte ptr [esi+0x40]
    if ((c.eax & 0xFF) != 0) goto loc_00221696;  // 002215AF jnz 0x00221696
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Cu)));  // 002215B5 mov al, byte ptr [esi+0x3C]
    if ((c.eax & 0xFF) != 0) goto loc_00221696;  // 002215BA jnz 0x00221696
    W32(c.esp + 0xCu, 0x0u);  // 002215C0 mov dword ptr [esp+0x0C], 0x00
    goto loc_00221696;  // 002215C8 jmp 0x00221696
loc_002215CD:
    c.edi = 0u;  // 002215CD xor edi, edi
    c.ebp = c.ebx + 0x64u;  // 002215CF lea ebp, [ebx+0x64]
loc_002215D2:
    c.eax = R32(c.ebp);  // 002215D2 mov eax, [ebp]
    if (c.eax != 0) goto loc_00221639;  // 002215D7 jnz 0x00221639
    SetLow8(c.eax, uint32_t(R8(c.edi + c.esi * 1 + 0x40u)));  // 002215D9 mov al, byte ptr [edi+esi*1+0x40]
    if ((c.eax & 0xFF) != 0) goto loc_00221611;  // 002215DF jnz 0x00221611
    SetLow8(c.eax, uint32_t(R8(c.edi + c.esi * 1 + 0x3Cu)));  // 002215E1 mov al, byte ptr [edi+esi*1+0x3C]
    if ((c.eax & 0xFF) != 0) goto loc_00221611;  // 002215E7 jnz 0x00221611
    Push(c, 0x0u);  // 002215E9 push 0x00
    Push(c, c.edi);  // 002215EB push edi
    c.esp = c.esp - 0xCu;  // 002215EC sub esp, 0x0C
    c.ecx = c.esi;  // 002215EF mov ecx, esi
    c.eax = R32(c.ecx);  // 002215F1 mov eax, [ecx]
    c.edx = c.esp;  // 002215F3 mov edx, esp
    W32(c.edx, c.eax);  // 002215F5 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 002215F7 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 002215FA mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 002215FD mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.ecx);  // 00221600 mov [edx+0x08], ecx
    c.edx = R32(c.ebx + 0x4434u);  // 00221603 mov edx, [ebx+0x4434]
    Push(c, c.edx);  // 00221609 push edx
    CallAt(c, 0x000E07E5, 0x0022160F);  // 0022160A call 0x000E07E5
    goto loc_00221686;  // 0022160F jmp 0x00221686
loc_00221611:
    Push(c, 0xFFFFFFFFu);  // 00221611 push 0xFFFFFFFF
    Push(c, c.edi);  // 00221613 push edi
    c.esp = c.esp - 0xCu;  // 00221614 sub esp, 0x0C
    c.eax = c.esi;  // 00221617 mov eax, esi
    c.edx = R32(c.eax);  // 00221619 mov edx, [eax]
    c.ecx = c.esp;  // 0022161B mov ecx, esp
    W32(c.ecx, c.edx);  // 0022161D mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0022161F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00221622 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00221625 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00221628 mov [ecx+0x08], eax
    c.ecx = R32(c.ebx + 0x4434u);  // 0022162B mov ecx, [ebx+0x4434]
    Push(c, c.ecx);  // 00221631 push ecx
    CallAt(c, 0x000E07E5, 0x00221637);  // 00221632 call 0x000E07E5
    goto loc_00221686;  // 00221637 jmp 0x00221686
loc_00221639:
    if (c.eax != 0x1u) goto loc_00221686;  // 0022163C jnz 0x00221686
    Push(c, 0xFFFFFFFFu);  // 0022163E push 0xFFFFFFFF
    Push(c, c.edi);  // 00221640 push edi
    c.esp = c.esp - 0xCu;  // 00221641 sub esp, 0x0C
    c.edx = c.esi;  // 00221644 mov edx, esi
    c.ecx = R32(c.edx);  // 00221646 mov ecx, [edx]
    c.eax = c.esp;  // 00221648 mov eax, esp
    W32(c.eax, c.ecx);  // 0022164A mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022164C mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0022164F mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 00221652 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 00221655 mov [eax+0x08], edx
    c.eax = R32(c.ebx + 0x4434u);  // 00221658 mov eax, [ebx+0x4434]
    Push(c, c.eax);  // 0022165E push eax
    CallAt(c, 0x000E07E5, 0x00221664);  // 0022165F call 0x000E07E5
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x4438u)));  // 00221664 mov al, byte ptr [ebx+0x4438]
    if ((c.eax & 0xFF) != 0) goto loc_00221686;  // 0022166C jnz 0x00221686
    SetLow8(c.eax, uint32_t(R8(c.edi + c.esi * 1 + 0x40u)));  // 0022166E mov al, byte ptr [edi+esi*1+0x40]
    if ((c.eax & 0xFF) != 0) goto loc_00221686;  // 00221674 jnz 0x00221686
    SetLow8(c.eax, uint32_t(R8(c.edi + c.esi * 1 + 0x3Cu)));  // 00221676 mov al, byte ptr [edi+esi*1+0x3C]
    if ((c.eax & 0xFF) != 0) goto loc_00221686;  // 0022167C jnz 0x00221686
    W32(c.esp + 0xCu, 0x0u);  // 0022167E mov dword ptr [esp+0x0C], 0x00
loc_00221686:
    c.edi = c.edi + 1u;  // 00221686 inc edi
    c.ebp = c.ebp + 0xFE8u;  // 00221687 add ebp, 0xFE8
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_002215D2;  // 00221690 jl 0x002215D2
loc_00221696:
    c.ecx = R32(c.esp + 0xCu);  // 00221696 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0022169A push ecx
    Push(c, 0x4u);  // 0022169B push 0x04
    c.esp = c.esp - 0xCu;  // 0022169D sub esp, 0x0C
    c.edx = c.esi;  // 002216A0 mov edx, esi
    c.ecx = R32(c.edx);  // 002216A2 mov ecx, [edx]
    c.eax = c.esp;  // 002216A4 mov eax, esp
    W32(c.eax, c.ecx);  // 002216A6 mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002216A8 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002216AB mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 002216AE mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 002216B1 mov [eax+0x08], edx
    c.eax = R32(c.ebx + 0x4434u);  // 002216B4 mov eax, [ebx+0x4434]
    Push(c, c.eax);  // 002216BA push eax
    CallAt(c, 0x000E07E5, 0x002216C0);  // 002216BB call 0x000E07E5
loc_002216C0:
    c.eax = R32(c.esp + 0x10u);  // 002216C0 mov eax, [esp+0x10]
    c.esi = c.esi + 0x48u;  // 002216C4 add esi, 0x48
    c.eax = c.eax - 1u;  // 002216C7 dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 002216C8 mov [esp+0x10], eax
    if (ua != 0) goto loc_002214C4;  // 002216CC jnz 0x002214C4
    c.edi = Pop(c);  // 002216D2 pop edi
    c.esi = Pop(c);  // 002216D3 pop esi
    c.ebp = Pop(c);  // 002216D4 pop ebp
    c.esp = c.esp + 0x8u;  // 002216D5 add esp, 0x08
    return Ret(c);  // 002216D8 ret
}

// Voice_AddRemoteTalker (00221A80): adds a remote talker to the voice engine
void Voice_AddRemoteTalker(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00221A80 sub esp, 0x10
    Push(c, c.ebx);  // 00221A83 push ebx
    Push(c, c.ebp);  // 00221A84 push ebp
    Push(c, c.esi);  // 00221A85 push esi
    c.ebx = c.ecx;  // 00221A86 mov ebx, ecx
    c.edx = c.edx | 0xFFFFFFFFu;  // 00221A88 or edx, 0xFFFFFFFF
    Push(c, c.edi);  // 00221A8B push edi
    c.ecx = 0u;  // 00221A8C xor ecx, ecx
    c.esi = c.ebx + 0x3FD4u;  // 00221A8E lea esi, [ebx+0x3FD4]
loc_00221A94:
    c.edi = R32(c.esi);  // 00221A94 mov edi, [esi]
    c.edi = c.edi | R32(c.esi + 0x4u);  // 00221A96 or edi, [esi+0x04]
    if (c.edi != 0) {  // 00221A99 jz 0x00221AA6
        c.ecx = c.ecx + 1u;  // 00221A9B inc ecx
        c.esi = c.esi + 0x48u;  // 00221A9C add esi, 0x48
        if (int32_t(c.ecx) < int32_t(0xFu)) goto loc_00221A94;  // 00221AA2 jl 0x00221A94
        goto loc_00221AA8;  // 00221AA4 jmp 0x00221AA8
    }
    c.edx = c.ecx;  // 00221AA6 mov edx, ecx
loc_00221AA8:
    c.ecx = c.edx + c.edx * 8;  // 00221AA8 lea ecx, [edx+edx*8]
    c.ebp = c.ebx + c.ecx * 8 + 0x3FD0u;  // 00221AAB lea ebp, [ebx+ecx*8+0x3FD0]
    c.edx = c.eax + 0x4u;  // 00221AB2 lea edx, [eax+0x04]
    c.esi = R32(c.edx);  // 00221AB5 mov esi, [edx]
    c.ecx = c.ebp + 0x4u;  // 00221AB7 lea ecx, [ebp+0x04]
    W32(c.ecx, c.esi);  // 00221ABA mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 00221ABC mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 00221ABF mov [ecx+0x04], esi
    c.edx = R32(c.edx + 0x8u);  // 00221AC2 mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00221AC5 mov [ecx+0x08], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x30u)));  // 00221AC8 mov cl, byte ptr [eax+0x30]
    W8(c.ebp + 0x30u, uint8_t((c.ecx & 0xFF)));  // 00221ACB mov byte ptr [ebp+0x30], cl
    c.edx = R32(c.eax + 0x34u);  // 00221ACE mov edx, [eax+0x34]
    W32(c.ebp + 0x34u, c.edx);  // 00221AD1 mov [ebp+0x34], edx
    c.ecx = R32(c.eax + 0x38u);  // 00221AD4 mov ecx, [eax+0x38]
    W32(c.ebp + 0x38u, c.ecx);  // 00221AD7 mov [ebp+0x38], ecx
    c.edx = R32(c.eax + 0x3Cu);  // 00221ADA mov edx, [eax+0x3C]
    W32(c.ebp + 0x3Cu, c.edx);  // 00221ADD mov [ebp+0x3C], edx
    c.esi = c.eax + 0x10u;  // 00221AE0 lea esi, [eax+0x10]
    c.edi = c.ebp + 0x10u;  // 00221AE3 lea edi, [ebp+0x10]
    c.ecx = 0x8u;  // 00221AE6 mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 00221AEB rep movsd
    c.eax = R32(c.ebx + 0x24u);  // 00221AED mov eax, [ebx+0x24]
    c.ecx = R32(c.eax);  // 00221AF0 mov ecx, [eax]
    Push(c, c.ebp);  // 00221AF2 push ebp
    Push(c, c.eax);  // 00221AF3 push eax
    CallAt(c, R32(c.ecx), 0x00221AF6);  // 00221AF4 call [ecx]
    if ((R32(c.ebp + 0xCu) & 0x10003u) == 0) {  // 00221AFD jnz 0x00221B6D
        c.esi = c.ebp + 0x4u;  // 00221AFF lea esi, [ebp+0x04]
        c.esp = c.esp - 0xCu;  // 00221B02 sub esp, 0x0C
        c.edx = c.esi;  // 00221B05 mov edx, esi
        c.ecx = R32(c.edx);  // 00221B07 mov ecx, [edx]
        c.eax = c.esp;  // 00221B09 mov eax, esp
        W32(c.eax, c.ecx);  // 00221B0B mov [eax], ecx
        c.ecx = R32(c.edx + 0x4u);  // 00221B0D mov ecx, [edx+0x04]
        c.edx = R32(c.edx + 0x8u);  // 00221B10 mov edx, [edx+0x08]
        W32(c.eax + 0x4u, c.ecx);  // 00221B13 mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.edx);  // 00221B16 mov [eax+0x08], edx
        c.eax = R32(c.ebx + 0x4434u);  // 00221B19 mov eax, [ebx+0x4434]
        Push(c, c.eax);  // 00221B1F push eax
        CallAt(c, 0x000E0749, 0x00221B25);  // 00221B20 call 0x000E0749
        c.edx = c.esp + 0x10u;  // 00221B25 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00221B29 push edx
        c.edx = R32(c.esi + 0x4u);  // 00221B2A mov edx, [esi+0x04]
        Push(c, 0x4u);  // 00221B2D push 0x04
        c.ecx = c.esp + 0x20u;  // 00221B2F lea ecx, [esp+0x20]
        c.esp = c.esp - 0xCu;  // 00221B33 sub esp, 0x0C
        W32(c.esp + 0x28u, c.ecx);  // 00221B36 mov [esp+0x28], ecx
        c.ecx = R32(c.esi);  // 00221B3A mov ecx, [esi]
        c.eax = c.esp;  // 00221B3C mov eax, esp
        W32(c.eax, c.ecx);  // 00221B3E mov [eax], ecx
        c.ecx = R32(c.esi + 0x8u);  // 00221B40 mov ecx, [esi+0x08]
        W32(c.eax + 0x4u, c.edx);  // 00221B43 mov [eax+0x04], edx
        c.edx = R32(c.ebx + 0x4434u);  // 00221B46 mov edx, [ebx+0x4434]
        Push(c, c.edx);  // 00221B4C push edx
        W32(c.esp + 0x30u, 0x1Au);  // 00221B4D mov dword ptr [esp+0x30], 0x1A
        W32(c.esp + 0x34u, 0x0u);  // 00221B55 mov dword ptr [esp+0x34], 0x00
        W32(c.esp + 0x28u, 0x1u);  // 00221B5D mov dword ptr [esp+0x28], 0x01
        W32(c.eax + 0x8u, c.ecx);  // 00221B65 mov [eax+0x08], ecx
        CallAt(c, 0x000E07C1, 0x00221B6D);  // 00221B68 call 0x000E07C1
    }
    W32(c.esp + 0x10u, 0x0u);  // 00221B6D mov dword ptr [esp+0x10], 0x00
    c.esi = c.ebx + 0x78u;  // 00221B75 lea esi, [ebx+0x78]
    goto loc_00221B80;  // 00221B78 jmp 0x00221B80
loc_00221B80:
    c.eax = R32(c.esi - 0x4u);  // 00221B80 mov eax, [esi-0x04]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 00221B85 mov dword ptr [esp+0x18], 0x00
    if (int32_t(ua) == 0) goto loc_00221BCE;  // 00221B8D jbe 0x00221BCE
    c.ecx = c.ebp + 0x4u;  // 00221B8F lea ecx, [ebp+0x04]
    c.eax = c.esi;  // 00221B92 mov eax, esi
loc_00221B94:
    c.edx = R32(c.eax);  // 00221B94 mov edx, [eax]
    if (c.edx == R32(c.ecx)) {  // 00221B98 jnz 0x00221BA2
        c.edx = R32(c.eax + 0x4u);  // 00221B9A mov edx, [eax+0x04]
        if (c.edx == R32(c.ecx + 0x4u)) goto loc_00221BB7;  // 00221BA0 jz 0x00221BB7
    }
    c.edx = R32(c.esp + 0x18u);  // 00221BA2 mov edx, [esp+0x18]
    c.edi = R32(c.esi - 0x4u);  // 00221BA6 mov edi, [esi-0x04]
    c.edx = c.edx + 1u;  // 00221BA9 inc edx
    c.eax = c.eax + 0x10u;  // 00221BAA add eax, 0x10
    ua = c.edx; ub = c.edi;
    W32(c.esp + 0x18u, c.edx);  // 00221BAF mov [esp+0x18], edx
    if (ua < ub) goto loc_00221B94;  // 00221BB3 jb 0x00221B94
    goto loc_00221BCE;  // 00221BB5 jmp 0x00221BCE
loc_00221BB7:
    c.eax = R32(c.esp + 0x10u);  // 00221BB7 mov eax, [esp+0x10]
    Push(c, 0x1u);  // 00221BBB push 0x01
    W8(c.eax + c.ebp * 1 + 0x44u, uint8_t(0x1u));  // 00221BBD mov byte ptr [eax+ebp*1+0x44], 0x01
    c.edx = R32(c.ebx);  // 00221BC2 mov edx, [ebx]
    Push(c, c.ecx);  // 00221BC4 push ecx
    c.eax = c.esi - 0x44u;  // 00221BC5 lea eax, [esi-0x44]
    Push(c, c.eax);  // 00221BC8 push eax
    c.ecx = c.ebx;  // 00221BC9 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x44u), 0x00221BCE);  // 00221BCB call [edx+0x44]
loc_00221BCE:
    c.eax = R32(c.esp + 0x10u);  // 00221BCE mov eax, [esp+0x10]
    c.eax = c.eax + 1u;  // 00221BD2 inc eax
    c.esi = c.esi + 0xFE8u;  // 00221BD3 add esi, 0xFE8
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x10u, c.eax);  // 00221BDC mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00221B80;  // 00221BE0 jl 0x00221B80
    if (uint32_t(R16(c.ebx + 0x4408u)) != 0x0u) goto loc_00221C73;  // 00221BEA jnz 0x00221C73
    if (R32(c.ebx + 0x4470u) != 0x1u) goto loc_00221C3E;  // 00221BF7 jnz 0x00221C3E
    c.ecx = R32(c.ebx + 0x34u);  // 00221BF9 mov ecx, [ebx+0x34]
    c.ecx = c.ecx | R32(c.ebx + 0x38u);  // 00221BFC or ecx, [ebx+0x38]
    if (c.ecx == 0) goto loc_00221C73;  // 00221BFF jz 0x00221C73
    if ((R32(c.ebx + 0x3Cu) & 0x10003u) != 0) goto loc_00221C73;  // 00221C08 jnz 0x00221C73
    c.esi = 0u;  // 00221C0A xor esi, esi
    c.esp = c.esp;  // 00221C0C lea esp, [esp]
loc_00221C10:
    c.edx = R32(0x7D0320u);  // 00221C10 mov edx, [0x007D0320]
    c.eax = R32(c.ebx + 0x4434u);  // 00221C16 mov eax, [ebx+0x4434]
    Push(c, c.edx);  // 00221C1C push edx
    Push(c, c.esi);  // 00221C1D push esi
    Push(c, c.eax);  // 00221C1E push eax
    CallAt(c, 0x000E073A, 0x00221C24);  // 00221C1F call 0x000E073A
    c.esi = c.esi + 1u;  // 00221C24 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00221C10;  // 00221C28 jl 0x00221C10
    W16(c.ebx + 0x4408u, uint16_t(uint32_t(R16(c.ebx + 0x4408u)) + 1u));  // 00221C2A inc word ptr [ebx+0x4408]
    CallAt(c, 0x002214B0, 0x00221C36);  // 00221C31 call 0x002214B0
    c.edi = Pop(c);  // 00221C36 pop edi
    c.esi = Pop(c);  // 00221C37 pop esi
    c.ebp = Pop(c);  // 00221C38 pop ebp
    c.ebx = Pop(c);  // 00221C39 pop ebx
    c.esp = c.esp + 0x10u;  // 00221C3A add esp, 0x10
    return Ret(c);  // 00221C3D ret
loc_00221C3E:
    c.esi = 0u;  // 00221C3E xor esi, esi
    c.edi = c.ebx + 0x3Cu;  // 00221C40 lea edi, [ebx+0x3C]
loc_00221C43:
    c.ecx = R32(c.edi - 0x8u);  // 00221C43 mov ecx, [edi-0x08]
    c.ecx = c.ecx | R32(c.edi - 0x4u);  // 00221C46 or ecx, [edi-0x04]
    if (c.ecx == 0) goto loc_00221C67;  // 00221C49 jz 0x00221C67
    if ((R32(c.edi) & 0x10003u) != 0) goto loc_00221C67;  // 00221C51 jnz 0x00221C67
    c.edx = R32(0x7D0320u);  // 00221C53 mov edx, [0x007D0320]
    c.eax = R32(c.ebx + 0x4434u);  // 00221C59 mov eax, [ebx+0x4434]
    Push(c, c.edx);  // 00221C5F push edx
    Push(c, c.esi);  // 00221C60 push esi
    Push(c, c.eax);  // 00221C61 push eax
    CallAt(c, 0x000E073A, 0x00221C67);  // 00221C62 call 0x000E073A
loc_00221C67:
    c.esi = c.esi + 1u;  // 00221C67 inc esi
    c.edi = c.edi + 0xFE8u;  // 00221C68 add edi, 0xFE8
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00221C43;  // 00221C71 jl 0x00221C43
loc_00221C73:
    W16(c.ebx + 0x4408u, uint16_t(uint32_t(R16(c.ebx + 0x4408u)) + 1u));  // 00221C73 inc word ptr [ebx+0x4408]
    CallAt(c, 0x002214B0, 0x00221C7F);  // 00221C7A call 0x002214B0
    c.edi = Pop(c);  // 00221C7F pop edi
    c.esi = Pop(c);  // 00221C80 pop esi
    c.ebp = Pop(c);  // 00221C81 pop ebp
    c.ebx = Pop(c);  // 00221C82 pop ebx
    c.esp = c.esp + 0x10u;  // 00221C83 add esp, 0x10
    return Ret(c);  // 00221C86 ret
}

// Sys_ListFiles (00223BF0): lists the files of a directory with an extension
void Sys_ListFiles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x41C4u;  // 00223BF0 mov eax, 0x41C4
    CallAt(c, 0x001F0FB0, 0x00223BFA);  // 00223BF5 call 0x001F0FB0
    c.eax = R32(c.esp + 0x41C8u);  // 00223BFA mov eax, [esp+0x41C8]
    Push(c, c.ebx);  // 00223C01 push ebx
    Push(c, c.ebp);  // 00223C02 push ebp
    Push(c, c.esi);  // 00223C03 push esi
    Push(c, c.edi);  // 00223C04 push edi
    c.edi = 0u;  // 00223C05 xor edi, edi
    if (c.edx != c.edi) {  // 00223C09 jz 0x00223C88
        c.ecx = c.esp + 0x10u;  // 00223C0B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00223C0F push ecx
        c.ecx = c.esp + 0x1D8u;  // 00223C10 lea ecx, [esp+0x1D8]
        Push(c, c.ecx);  // 00223C17 push ecx
        Push(c, c.edx);  // 00223C18 push edx
        Push(c, 0x82DFEBu);  // 00223C19 push 0x82DFEB
        W32(c.esp + 0x20u, c.edi);  // 00223C1E mov [esp+0x20], edi
        CallAt(c, 0x00223800, 0x00223C27);  // 00223C22 call 0x00223800
        c.ebx = R32(c.esp + 0x20u);  // 00223C27 mov ebx, [esp+0x20]
        c.edx = R32(c.esp + 0x41ECu);  // 00223C2B mov edx, [esp+0x41EC]
        c.esp = c.esp + 0x10u;  // 00223C32 add esp, 0x10
        ua = c.ebx; ub = c.edi;
        W32(c.esp + c.ebx * 4 + 0x1D4u, c.edi);  // 00223C37 mov [esp+ebx*4+0x1D4], edi
        W32(c.edx, c.ebx);  // 00223C3E mov [edx], ebx
        if (ua == ub) goto loc_00223CD3;  // 00223C40 jz 0x00223CD3
        c.esi = c.ebx * 4 + 0x4u;  // 00223C46 lea esi, [ebx*4+0x04]
        Push(c, c.esi);  // 00223C4D push esi
        CallAt(c, 0x00042C10, 0x00223C53);  // 00223C4E call 0x00042C10
        Push(c, c.esi);  // 00223C53 push esi
        c.ebp = c.eax;  // 00223C54 mov ebp, eax
        Push(c, c.edi);  // 00223C56 push edi
        Push(c, c.ebp);  // 00223C57 push ebp
        CallAt(c, 0x002971A0, 0x00223C5D);  // 00223C58 call 0x002971A0
        c.esp = c.esp + 0x10u;  // 00223C5D add esp, 0x10
        c.eax = 0u;  // 00223C60 xor eax, eax
        if (int32_t(c.ebx) > int32_t(c.edi)) {  // 00223C64 jle 0x00223C77
            c.ecx = c.ebx;  // 00223C66 mov ecx, ebx
            c.esi = c.esp + 0x1D4u;  // 00223C68 lea esi, [esp+0x1D4]
            c.edi = c.ebp;  // 00223C6F mov edi, ebp
            x86_rep_movs(c, kernel::g_base, 4);  // 00223C71 rep movsd
            c.eax = c.ebx;  // 00223C73 mov eax, ebx
            c.edi = 0u;  // 00223C75 xor edi, edi
        }
        W32(c.ebp + c.eax * 4, c.edi);  // 00223C77 mov [ebp+eax*4], edi
        c.edi = Pop(c);  // 00223C7B pop edi
        c.esi = Pop(c);  // 00223C7C pop esi
        c.eax = c.ebp;  // 00223C7D mov eax, ebp
        c.ebp = Pop(c);  // 00223C7F pop ebp
        c.ebx = Pop(c);  // 00223C80 pop ebx
        c.esp = c.esp + 0x41C4u;  // 00223C81 add esp, 0x41C4
        return Ret(c);  // 00223C87 ret
    }
    if (c.ecx != c.edi) goto loc_00223CE0;  // 00223C8A jnz 0x00223CE0
    c.ecx = 0x82DFEBu;  // 00223C8C mov ecx, 0x82DFEB
loc_00223C91:
    W32(c.esp + 0x10u, 0x10u);  // 00223C91 mov dword ptr [esp+0x10], 0x10
loc_00223C99:
    Push(c, c.ecx);  // 00223C99 push ecx
    Push(c, c.eax);  // 00223C9A push eax
    Push(c, 0x83CAB4u);  // 00223C9B push 0x83CAB4
    c.esi = 0x80u;  // 00223CA0 mov esi, 0x80
    c.edi = c.esp + 0x160u;  // 00223CA5 lea edi, [esp+0x160]
    CallAt(c, 0x002A9460, 0x00223CB1);  // 00223CAC call 0x002A9460
    c.esp = c.esp + 0xCu;  // 00223CB1 add esp, 0x0C
    c.eax = c.esp + 0x14u;  // 00223CB4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00223CB8 push eax
    c.ecx = c.edi;  // 00223CB9 mov ecx, edi
    Push(c, c.ecx);  // 00223CBB push ecx
    c.ebp = 0u;  // 00223CBC xor ebp, ebp
    CallAt(c, 0x001E79AD, 0x00223CC3);  // 00223CBE call 0x001E79AD
    c.esi = c.eax;  // 00223CC3 mov esi, eax
    if (c.esi != 0xFFFFFFFFu) goto loc_00223D00;  // 00223CC8 jnz 0x00223D00
    c.edx = R32(c.esp + 0x41DCu);  // 00223CCA mov edx, [esp+0x41DC]
    W32(c.edx, c.ebp);  // 00223CD1 mov [edx], ebp
loc_00223CD3:
    c.edi = Pop(c);  // 00223CD3 pop edi
    c.esi = Pop(c);  // 00223CD4 pop esi
    c.ebp = Pop(c);  // 00223CD5 pop ebp
    c.eax = 0u;  // 00223CD6 xor eax, eax
    c.ebx = Pop(c);  // 00223CD8 pop ebx
    c.esp = c.esp + 0x41C4u;  // 00223CD9 add esp, 0x41C4
    return Ret(c);  // 00223CDF ret
loc_00223CE0:
    if (uint32_t(R8(c.ecx)) != 0x2Fu) goto loc_00223C91;  // 00223CE3 jnz 0x00223C91
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 00223CE5 mov dl, byte ptr [ecx+0x01]
    if ((c.edx & 0xFF) != 0) goto loc_00223C91;  // 00223CEA jnz 0x00223C91
    c.ecx = 0x82DFEBu;  // 00223CEC mov ecx, 0x82DFEB
    W32(c.esp + 0x10u, c.edi);  // 00223CF1 mov [esp+0x10], edi
    goto loc_00223C99;  // 00223CF5 jmp 0x00223C99
loc_00223D00:
    c.eax = R32(c.esp + 0x41E0u);  // 00223D00 mov eax, [esp+0x41E0]
    ua = c.eax;
    c.eax = R32(c.esp + 0x14u);  // 00223D09 mov eax, [esp+0x14]
    if (ua == 0) {  // 00223D0D jnz 0x00223D1E
        c.edx = R32(c.esp + 0x10u);  // 00223D0F mov edx, [esp+0x10]
        c.eax = c.eax & 0x10u;  // 00223D13 and eax, 0x10
        c.ecx = c.eax;  // 00223D16 mov ecx, eax
        c.ecx = c.ecx ^ c.edx;  // 00223D18 xor ecx, edx
        if (c.ecx != 0) goto loc_00223D23;  // 00223D1A jnz 0x00223D23
        goto loc_00223D91;  // 00223D1C jmp 0x00223D91
    }
    c.eax = c.eax & 0x10u;  // 00223D1E and eax, 0x10
    if (c.eax == 0) goto loc_00223D91;  // 00223D21 jz 0x00223D91
loc_00223D23:
    if (c.eax != 0) {  // 00223D25 jz 0x00223D78
        Push(c, 0x1869Fu);  // 00223D27 push 0x1869F
        c.edx = c.esp + 0x44u;  // 00223D2C lea edx, [esp+0x44]
        Push(c, 0x82D700u);  // 00223D30 push 0x82D700
        Push(c, c.edx);  // 00223D35 push edx
        CallAt(c, 0x000441C0, 0x00223D3B);  // 00223D36 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 00223D3B add esp, 0x0C
        if (c.eax == 0) goto loc_00223D91;  // 00223D40 jz 0x00223D91
        Push(c, 0x1869Fu);  // 00223D42 push 0x1869F
        c.eax = c.esp + 0x44u;  // 00223D47 lea eax, [esp+0x44]
        Push(c, 0x8380A4u);  // 00223D4B push 0x8380A4
        Push(c, c.eax);  // 00223D50 push eax
        CallAt(c, 0x000441C0, 0x00223D56);  // 00223D51 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 00223D56 add esp, 0x0C
        if (c.eax == 0) goto loc_00223D91;  // 00223D5B jz 0x00223D91
        Push(c, 0x1869Fu);  // 00223D5D push 0x1869F
        c.ecx = c.esp + 0x44u;  // 00223D62 lea ecx, [esp+0x44]
        Push(c, 0x83CAC4u);  // 00223D66 push 0x83CAC4
        Push(c, c.ecx);  // 00223D6B push ecx
        CallAt(c, 0x000441C0, 0x00223D71);  // 00223D6C call 0x000441C0
        c.esp = c.esp + 0xCu;  // 00223D71 add esp, 0x0C
        if (c.eax == 0) goto loc_00223D91;  // 00223D76 jz 0x00223D91
    }
    c.ebx = c.esp + 0x40u;  // 00223D78 lea ebx, [esp+0x40]
    CallAt(c, 0x00299C80, 0x00223D81);  // 00223D7C call 0x00299C80
    W32(c.esp + c.ebp * 4 + 0x1D4u, c.eax);  // 00223D81 mov [esp+ebp*4+0x1D4], eax
    c.ebp = c.ebp + 1u;  // 00223D88 inc ebp
    if (c.ebp == 0xFFFu) goto loc_00223DA4;  // 00223D8F jz 0x00223DA4
loc_00223D91:
    c.edx = c.esp + 0x14u;  // 00223D91 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00223D95 push edx
    Push(c, c.esi);  // 00223D96 push esi
    CallAt(c, 0x001E7ABA, 0x00223D9C);  // 00223D97 call 0x001E7ABA
    if (c.eax != 0) goto loc_00223D00;  // 00223D9E jnz 0x00223D00
loc_00223DA4:
    Push(c, c.esi);  // 00223DA4 push esi
    W32(c.esp + c.ebp * 4 + 0x1D8u, 0x0u);  // 00223DA5 mov dword ptr [esp+ebp*4+0x1D8], 0x00
    CallAt(c, 0x001E7B0B, 0x00223DB5);  // 00223DB0 call 0x001E7B0B
    ua = c.ebp;
    c.eax = R32(c.esp + 0x41DCu);  // 00223DB7 mov eax, [esp+0x41DC]
    W32(c.eax, c.ebp);  // 00223DBE mov [eax], ebp
    if (ua == 0) goto loc_00223CD3;  // 00223DC0 jz 0x00223CD3
    c.esi = c.ebp * 4 + 0x4u;  // 00223DC6 lea esi, [ebp*4+0x04]
    Push(c, c.esi);  // 00223DCD push esi
    CallAt(c, 0x00042C10, 0x00223DD3);  // 00223DCE call 0x00042C10
    Push(c, c.esi);  // 00223DD3 push esi
    c.ebx = c.eax;  // 00223DD4 mov ebx, eax
    Push(c, 0x0u);  // 00223DD6 push 0x00
    Push(c, c.ebx);  // 00223DD8 push ebx
    CallAt(c, 0x002971A0, 0x00223DDE);  // 00223DD9 call 0x002971A0
    c.esp = c.esp + 0x10u;  // 00223DDE add esp, 0x10
    c.eax = 0u;  // 00223DE1 xor eax, eax
    if (int32_t(c.ebp) > 0) {  // 00223DE5 jle 0x00223DF6
        c.ecx = c.ebp;  // 00223DE7 mov ecx, ebp
        c.esi = c.esp + 0x1D4u;  // 00223DE9 lea esi, [esp+0x1D4]
        c.edi = c.ebx;  // 00223DF0 mov edi, ebx
        x86_rep_movs(c, kernel::g_base, 4);  // 00223DF2 rep movsd
        c.eax = c.ebp;  // 00223DF4 mov eax, ebp
    }
    c.edi = Pop(c);  // 00223DF6 pop edi
    c.esi = Pop(c);  // 00223DF7 pop esi
    W32(c.ebx + c.eax * 4, 0x0u);  // 00223DF8 mov dword ptr [ebx+eax*4], 0x00
    c.ebp = Pop(c);  // 00223DFF pop ebp
    c.eax = c.ebx;  // 00223E00 mov eax, ebx
    c.ebx = Pop(c);  // 00223E02 pop ebx
    c.esp = c.esp + 0x41C4u;  // 00223E03 add esp, 0x41C4
    return Ret(c);  // 00223E09 ret
}

// CL_CubemapShot_f (002B2880): the cubemapshot command
void CL_CubemapShot_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xA0u;  // 002B2880 sub esp, 0xA0
    LoadSS(c, 0, R32(0x83EB20u));  // 002B2886 movss xmm0, dword ptr [0x0083EB20]
    c.eax = R32(0x93F7F8u);  // 002B288E mov eax, [0x0093F7F8]
    ua = c.eax;
    W32(c.esp, c.xmm[0].u[0]);  // 002B2895 movss [esp], xmm0
    LoadSS(c, 0, R32(0x83ED70u));  // 002B289A movss xmm0, dword ptr [0x0083ED70]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002B28A2 movss [esp+0x04], xmm0
    if (ua == 0) goto loc_002B2B30;  // 002B28A8 jz 0x002B2B30
    Push(c, c.ebx);  // 002B28AE push ebx
    c.ebx = R32(0x934248u);  // 002B28AF mov ebx, [0x00934248]
    if (int32_t(c.ebx) < int32_t(0x3u)) goto loc_002B2B2F;  // 002B28B8 jl 0x002B2B2F
    ua = c.ebx; ub = 0x2u;
    c.ecx = R32(0x92DF98u);  // 002B28C1 mov ecx, [0x0092DF98]
    c.eax = 0x82DFEBu;  // 002B28C7 mov eax, 0x82DFEB
    if (ua > ub) {  // 002B28CC jbe 0x002B28D0
        c.eax = c.ecx;  // 002B28CE mov eax, ecx
    }
    Push(c, c.esi);  // 002B28D0 push esi
    c.esi = c.eax + 0x1u;  // 002B28D1 lea esi, [eax+0x01]
loc_002B28D4:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002B28D4 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B28D6 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_002B28D4;  // 002B28D9 jnz 0x002B28D4
    c.eax = c.eax - c.esi;  // 002B28DB sub eax, esi
    if (c.eax > 0x68u) goto loc_002B2B2E;  // 002B28E0 jnbe 0x002B2B2E
    if (c.ebx <= 0x2u) {  // 002B28E9 jnbe 0x002B28F0
        c.ecx = 0x82DFEBu;  // 002B28EB mov ecx, 0x82DFEB
    }
    c.edx = c.esp + 0x28u;  // 002B28F0 lea edx, [esp+0x28]
loc_002B28F4:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002B28F4 mov al, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002B28F6 inc ecx
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 002B28F7 mov byte ptr [edx], al
    c.edx = c.edx + 1u;  // 002B28F9 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_002B28F4;  // 002B28FC jnz 0x002B28F4
    c.esi = 0x1u;  // 002B28FE mov esi, 0x01
    ua = c.ebx; ub = c.esi;
    c.eax = 0x82DFEBu;  // 002B2905 mov eax, 0x82DFEB
    if (ua > ub) {  // 002B290A jbe 0x002B2911
        c.eax = R32(0x92DF94u);  // 002B290C mov eax, [0x0092DF94]
    }
    Push(c, c.eax);  // 002B2911 push eax
    CallAt(c, 0x001EEB81, 0x002B2917);  // 002B2912 call 0x001EEB81
    c.ebx = c.eax;  // 002B2917 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 002B2919 add esp, 0x04
    if (int32_t(c.ebx) < int32_t(0x4u)) goto loc_002B2B2E;  // 002B291F jl 0x002B2B2E
    if (int32_t(c.ebx) > int32_t(0x400u)) goto loc_002B2B2E;  // 002B292B jnle 0x002B2B2E
    c.eax = c.ebx - 0x1u;  // 002B2931 lea eax, [ebx-0x01]
    if ((c.ebx & c.eax) != 0) goto loc_002B2B2E;  // 002B2936 jnz 0x002B2B2E
    c.eax = R32(0x934248u);  // 002B293C mov eax, [0x00934248]
    ua = c.eax; ub = 0xAu;
    Push(c, c.edi);  // 002B2944 push edi
    if (ua != ub) goto loc_002B2A21;  // 002B2945 jnz 0x002B2A21
    Push(c, 0x833FB8u);  // 002B294B push 0x833FB8
    Push(c, 0x3u);  // 002B2950 push 0x03
    CallAt(c, 0x002AAAA0, 0x002B2957);  // 002B2952 call 0x002AAAA0
    c.esp = c.esp + 0x4u;  // 002B2957 add esp, 0x04
    Push(c, c.eax);  // 002B295A push eax
    CallAt(c, 0x001F1443, 0x002B2960);  // 002B295B call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002B2960 add esp, 0x08
    if (c.eax != 0) goto loc_002B2B2D;  // 002B2965 jnz 0x002B2B2D
    Push(c, 0x4u);  // 002B296B push 0x04
    CallAt(c, 0x002AAAA0, 0x002B2972);  // 002B296D call 0x002AAAA0
    Push(c, c.eax);  // 002B2972 push eax
    CallAt(c, 0x001EF056, 0x002B2978);  // 002B2973 call 0x001EF056
    FstpF_a3r10(c, c.esp + 0x28u);  // 002B2978 fstp [esp+0x28]
    Push(c, 0x5u);  // 002B297C push 0x05
    CallAt(c, 0x002AAAA0, 0x002B2983);  // 002B297E call 0x002AAAA0
    Push(c, c.eax);  // 002B2983 push eax
    CallAt(c, 0x001EF056, 0x002B2989);  // 002B2984 call 0x001EF056
    FstpF_a3r10(c, c.esp + 0x34u);  // 002B2989 fstp [esp+0x34]
    Push(c, 0x6u);  // 002B298D push 0x06
    CallAt(c, 0x002AAAA0, 0x002B2994);  // 002B298F call 0x002AAAA0
    Push(c, c.eax);  // 002B2994 push eax
    CallAt(c, 0x001EF056, 0x002B299A);  // 002B2995 call 0x001EF056
    FstpF_a3r10(c, c.esp + 0x40u);  // 002B299A fstp [esp+0x40]
    Push(c, 0x7u);  // 002B299E push 0x07
    CallAt(c, 0x002AAAA0, 0x002B29A5);  // 002B29A0 call 0x002AAAA0
    Push(c, c.eax);  // 002B29A5 push eax
    CallAt(c, 0x001EF056, 0x002B29AB);  // 002B29A6 call 0x001EF056
    FstpF_a3r10(c, c.esp + 0x34u);  // 002B29AB fstp [esp+0x34]
    Push(c, 0x8u);  // 002B29AF push 0x08
    CallAt(c, 0x002AAAA0, 0x002B29B6);  // 002B29B1 call 0x002AAAA0
    Push(c, c.eax);  // 002B29B6 push eax
    CallAt(c, 0x001EF056, 0x002B29BC);  // 002B29B7 call 0x001EF056
    FstpF_a3r10(c, c.esp + 0x40u);  // 002B29BC fstp [esp+0x40]
    Push(c, 0x9u);  // 002B29C0 push 0x09
    CallAt(c, 0x002AAAA0, 0x002B29C7);  // 002B29C2 call 0x002AAAA0
    Push(c, c.eax);  // 002B29C7 push eax
    CallAt(c, 0x001EF056, 0x002B29CD);  // 002B29C8 call 0x001EF056
    FstpF_a3r10(c, c.esp + 0x4Cu);  // 002B29CD fstp [esp+0x4C]
    c.edi = c.esi;  // 002B29D1 mov edi, esi
    c.esp = c.esp + 0x30u;  // 002B29D3 add esp, 0x30
    c.esi = 0x8FEF20u;  // 002B29D6 mov esi, 0x8FEF20
    goto loc_002B29E0;  // 002B29DB jmp 0x002B29E0
loc_002B29E0:
    c.eax = R32(c.esi);  // 002B29E0 mov eax, [esi]
    c.ecx = c.esp + 0x14u;  // 002B29E2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002B29E6 push ecx
    c.edx = c.esp + 0x24u;  // 002B29E7 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002B29EB push edx
    Push(c, c.edi);  // 002B29EC push edi
    Push(c, c.ebx);  // 002B29ED push ebx
    Push(c, c.eax);  // 002B29EE push eax
    c.ecx = c.esp + 0x40u;  // 002B29EF lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 002B29F3 push ecx
    Push(c, 0x833FA8u);  // 002B29F4 push 0x833FA8
    CallAt(c, 0x002A93D0, 0x002B29FE);  // 002B29F9 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002B29FE add esp, 0x0C
    Push(c, c.eax);  // 002B2A01 push eax
    CallAt(c, R32(0x928564u), 0x002B2A08);  // 002B2A02 call [0x00928564]
    c.esp = c.esp + 0x14u;  // 002B2A08 add esp, 0x14
    c.esi = c.esi + 0x4u;  // 002B2A0B add esi, 0x04
    c.edi = c.edi + 1u;  // 002B2A0E inc edi
    if (int32_t(c.esi) <= int32_t(0x8FEF34u)) goto loc_002B29E0;  // 002B2A15 jle 0x002B29E0
    c.edi = Pop(c);  // 002B2A17 pop edi
    c.esi = Pop(c);  // 002B2A18 pop esi
    c.ebx = Pop(c);  // 002B2A19 pop ebx
    c.esp = c.esp + 0xA0u;  // 002B2A1A add esp, 0xA0
    return Ret(c);  // 002B2A20 ret
loc_002B2A21:
    if (c.eax == 0x6u) {  // 002B2A24 jnz 0x002B2A94
        Push(c, 0x833FA0u);  // 002B2A26 push 0x833FA0
        Push(c, 0x3u);  // 002B2A2B push 0x03
        CallAt(c, 0x002AAAA0, 0x002B2A32);  // 002B2A2D call 0x002AAAA0
        c.esp = c.esp + 0x4u;  // 002B2A32 add esp, 0x04
        Push(c, c.eax);  // 002B2A35 push eax
        CallAt(c, 0x001F1443, 0x002B2A3B);  // 002B2A36 call 0x001F1443
        c.esp = c.esp + 0x8u;  // 002B2A3B add esp, 0x08
        if (c.eax != 0) goto loc_002B2B2D;  // 002B2A40 jnz 0x002B2B2D
        Push(c, 0x4u);  // 002B2A46 push 0x04
        CallAt(c, 0x002AAAA0, 0x002B2A4D);  // 002B2A48 call 0x002AAAA0
        Push(c, c.eax);  // 002B2A4D push eax
        CallAt(c, 0x001EF056, 0x002B2A53);  // 002B2A4E call 0x001EF056
        FstpF_a3r10(c, c.esp + 0x14u);  // 002B2A53 fstp [esp+0x14]
        Push(c, 0x5u);  // 002B2A57 push 0x05
        CallAt(c, 0x002AAAA0, 0x002B2A5E);  // 002B2A59 call 0x002AAAA0
        Push(c, c.eax);  // 002B2A5E push eax
        CallAt(c, 0x001EF056, 0x002B2A64);  // 002B2A5F call 0x001EF056
        FstpF_a3r10(c, c.esp + 0x20u);  // 002B2A64 fstp [esp+0x20]
        x87_push(c, double(F(c.esp + 0x1Cu)));  // 002B2A68 fld [esp+0x1C]
        c.esp = c.esp + 0x10u;  // 002B2A6C add esp, 0x10
        x87_push(c, double(F(0x83EB20u)));  // 002B2A6F fld [0x0083EB20]
        da = ST_a3r10(c, 0); db = ST_a3r10(c, 1); x87_pop(c);  // 002B2A75 fcomip st0, st1
        { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 002B2A77 fstp st0
        if (da > db) goto loc_002B2B2D;  // 002B2A79 jnbe 0x002B2B2D
        LoadSS(c, 0, R32(0x83EB20u));  // 002B2A7F movss xmm0, dword ptr [0x0083EB20]
        if (c.xmm[0].f[0] > F(c.esp + 0x10u)) goto loc_002B2B2D;  // 002B2A8C jnbe 0x002B2B2D
        goto loc_002B2A9D;  // 002B2A92 jmp 0x002B2A9D
    }
    if (c.eax != 0x3u) goto loc_002B2B2D;  // 002B2A97 jnz 0x002B2B2D
loc_002B2A9D:
    W32(0x93FC28u, R32(0x93FC28u) + 1u);  // 002B2A9D inc [0x0093FC28]
    if (R32(0x93FC28u) == 0) {  // 002B2AA3 jnz 0x002B2AAB
        W32(0x93FC28u, c.esi);  // 002B2AA5 mov [0x0093FC28], esi
    }
    Push(c, c.ebp);  // 002B2AAB push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002B2AAC mov ebp, [esp+0x10]
    W32(0x95F4ECu, c.esi);  // 002B2AB0 mov [0x0095F4EC], esi
    c.edi = 0x8FEF20u;  // 002B2AB6 mov edi, 0x8FEF20
    goto loc_002B2AC0;  // 002B2ABB jmp 0x002B2AC0
loc_002B2AC0:
    Push(c, 0x0u);  // 002B2AC0 push 0x00
    CallAt(c, R32(0x928548u), 0x002B2AC8);  // 002B2AC2 call [0x00928548]
    c.edx = R32(0x9606B0u);  // 002B2AC8 mov edx, [0x009606B0]
    Push(c, c.ebx);  // 002B2ACE push ebx
    Push(c, c.esi);  // 002B2ACF push esi
    Push(c, 0x0u);  // 002B2AD0 push 0x00
    Push(c, 0x0u);  // 002B2AD2 push 0x00
    Push(c, c.edx);  // 002B2AD4 push edx
    c.edx = R32(0x93F7F8u);  // 002B2AD5 mov edx, [0x0093F7F8]
    Push(c, 0x3u);  // 002B2ADB push 0x03
    CallAt(c, 0x002A84E0, 0x002B2AE2);  // 002B2ADD call 0x002A84E0
    Push(c, 0x0u);  // 002B2AE2 push 0x00
    Push(c, 0x0u);  // 002B2AE4 push 0x00
    CallAt(c, R32(0x92854Cu), 0x002B2AEC);  // 002B2AE6 call [0x0092854C]
    c.eax = R32(c.esp + 0x38u);  // 002B2AEC mov eax, [esp+0x38]
    c.ecx = R32(c.edi);  // 002B2AF0 mov ecx, [edi]
    c.esp = c.esp + 0x24u;  // 002B2AF2 add esp, 0x24
    Push(c, c.eax);  // 002B2AF5 push eax
    Push(c, c.ebp);  // 002B2AF6 push ebp
    Push(c, c.esi);  // 002B2AF7 push esi
    Push(c, c.ebx);  // 002B2AF8 push ebx
    Push(c, c.ecx);  // 002B2AF9 push ecx
    c.edx = c.esp + 0x44u;  // 002B2AFA lea edx, [esp+0x44]
    Push(c, c.edx);  // 002B2AFE push edx
    Push(c, 0x833FA8u);  // 002B2AFF push 0x833FA8
    CallAt(c, 0x002A93D0, 0x002B2B09);  // 002B2B04 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002B2B09 add esp, 0x0C
    Push(c, c.eax);  // 002B2B0C push eax
    CallAt(c, R32(0x928560u), 0x002B2B13);  // 002B2B0D call [0x00928560]
    c.esp = c.esp + 0x14u;  // 002B2B13 add esp, 0x14
    c.edi = c.edi + 0x4u;  // 002B2B16 add edi, 0x04
    c.esi = c.esi + 1u;  // 002B2B19 inc esi
    if (int32_t(c.edi) <= int32_t(0x8FEF34u)) goto loc_002B2AC0;  // 002B2B20 jle 0x002B2AC0
    W32(0x95F4ECu, 0x0u);  // 002B2B22 mov dword ptr [0x0095F4EC], 0x00
    c.ebp = Pop(c);  // 002B2B2C pop ebp
loc_002B2B2D:
    c.edi = Pop(c);  // 002B2B2D pop edi
loc_002B2B2E:
    c.esi = Pop(c);  // 002B2B2E pop esi
loc_002B2B2F:
    c.ebx = Pop(c);  // 002B2B2F pop ebx
loc_002B2B30:
    c.esp = c.esp + 0xA0u;  // 002B2B30 add esp, 0xA0
    return Ret(c);  // 002B2B36 ret
}

// IN_Frame (002BDF10): the input frame: reads the controllers
void IN_Frame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9284DCu);  // 002BDF10 mov eax, [0x009284DC]
    c.ecx = R32(c.eax + 0x20u);  // 002BDF15 mov ecx, [eax+0x20]
    c.esp = c.esp - 0xCu;  // 002BDF18 sub esp, 0x0C
    if (c.ecx == 0) goto loc_002BE142;  // 002BDF1D jz 0x002BE142
    CallAt(c, 0x00055E40, 0x002BDF28);  // 002BDF23 call 0x00055E40
    c.ecx = c.eax;  // 002BDF28 mov ecx, eax
    CallAt(c, 0x00055E70, 0x002BDF2F);  // 002BDF2A call 0x00055E70
    c.eax = R32(0x8D50D8u);  // 002BDF2F mov eax, [0x008D50D8]
    if (c.eax != 0xFFFFFFFFu) {  // 002BDF37 jz 0x002BDF58
        Push(c, c.eax);  // 002BDF39 push eax
        CallAt(c, 0x00055E40, 0x002BDF3F);  // 002BDF3A call 0x00055E40
        c.ecx = c.eax;  // 002BDF3F mov ecx, eax
        CallAt(c, 0x000560E0, 0x002BDF46);  // 002BDF41 call 0x000560E0
        if ((c.eax & 0xFF) == 0) {  // 002BDF48 jnz 0x002BDF53
            W8(0x8D50DCu, uint8_t((c.eax & 0xFF)));  // 002BDF4A mov byte ptr [0x008D50DC], al
            c.esp = c.esp + 0xCu;  // 002BDF4F add esp, 0x0C
            return Ret(c);  // 002BDF52 ret
        }
        c.eax = R32(0x8D50D8u);  // 002BDF53 mov eax, [0x008D50D8]
    }
    SetLow8(c.ecx, uint32_t(R8(0x8D50DCu)));  // 002BDF58 mov cl, byte ptr [0x008D50DC]
    if ((c.ecx & 0xFF) == 0) {  // 002BDF60 jnz 0x002BDF6C
        CallAt(c, 0x002B7200, 0x002BDF67);  // 002BDF62 call 0x002B7200
        c.eax = R32(0x8D50D8u);  // 002BDF67 mov eax, [0x008D50D8]
    }
    SetLow8(c.ecx, uint32_t(R8(0x95F919u)));  // 002BDF6C mov cl, byte ptr [0x0095F919]
    Push(c, c.ebp);  // 002BDF72 push ebp
    c.ebp = 0u;  // 002BDF73 xor ebp, ebp
    if (c.eax != 0xFFFFFFFFu) c.ebp = c.eax;  // 002BDF75 cmp eax, 0xFFFFFFFF; 002BDF78 cmovnz ebp, eax
    SetLow8(c.eax, uint32_t(R8(0x95F538u)));  // 002BDF7B mov al, byte ptr [0x0095F538]
    ua = (c.eax & 0xFF);
    W8(0x8D50DCu, uint8_t(0x1u));  // 002BDF82 mov byte ptr [0x008D50DC], 0x01
    W8(c.esp + 0x7u, uint8_t((c.ecx & 0xFF)));  // 002BDF89 mov byte ptr [esp+0x07], cl
    if (ua != 0) goto loc_002BE141;  // 002BDF8D jnz 0x002BE141
    ua = (c.ecx & 0xFF);
    Push(c, c.ebx);  // 002BDF95 push ebx
    Push(c, c.esi);  // 002BDF96 push esi
    Push(c, c.edi);  // 002BDF97 push edi
    if (ua != 0) goto loc_002BE049;  // 002BDF98 jnz 0x002BE049
    c.ecx = c.esp + 0x18u;  // 002BDF9E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 002BDFA2 push ecx
    c.edx = c.esp + 0x18u;  // 002BDFA3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002BDFA7 push edx
    Push(c, 0x1u);  // 002BDFA8 push 0x01
    Push(c, c.ebp);  // 002BDFAA push ebp
    CallAt(c, 0x00055E40, 0x002BDFB0);  // 002BDFAB call 0x00055E40
    c.ecx = c.eax;  // 002BDFB0 mov ecx, eax
    CallAt(c, 0x000569C0, 0x002BDFB7);  // 002BDFB2 call 0x000569C0
    c.esi = R32(c.esp + 0x14u);  // 002BDFB7 mov esi, [esp+0x14]
    CallAt(c, 0x0001EC70, 0x002BDFC0);  // 002BDFBB call 0x0001EC70
    c.esi = R32(c.esp + 0x18u);  // 002BDFC0 mov esi, [esp+0x18]
    c.edi = c.eax;  // 002BDFC4 mov edi, eax
    W32(c.esp + 0x14u, c.edi);  // 002BDFC6 mov [esp+0x14], edi
    CallAt(c, 0x0001EC70, 0x002BDFCF);  // 002BDFCA call 0x0001EC70
    ua = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 002BDFD1 mov [esp+0x18], eax
    if (ua == 0) {  // 002BDFD5 jnz 0x002BDFDB
        if (c.eax == 0) goto loc_002BDFED;  // 002BDFD9 jz 0x002BDFED
    }
    Push(c, 0x0u);  // 002BDFDB push 0x00
    Push(c, 0x0u);  // 002BDFDD push 0x00
    Push(c, c.eax);  // 002BDFDF push eax
    Push(c, c.edi);  // 002BDFE0 push edi
    Push(c, 0x3u);  // 002BDFE1 push 0x03
    c.eax = 0u;  // 002BDFE3 xor eax, eax
    CallAt(c, 0x00222FA0, 0x002BDFEA);  // 002BDFE5 call 0x00222FA0
    c.esp = c.esp + 0x14u;  // 002BDFEA add esp, 0x14
loc_002BDFED:
    c.eax = c.esp + 0x18u;  // 002BDFED lea eax, [esp+0x18]
    Push(c, c.eax);  // 002BDFF1 push eax
    c.ecx = c.esp + 0x18u;  // 002BDFF2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 002BDFF6 push ecx
    Push(c, 0x0u);  // 002BDFF7 push 0x00
    Push(c, c.ebp);  // 002BDFF9 push ebp
    CallAt(c, 0x00055E40, 0x002BDFFF);  // 002BDFFA call 0x00055E40
    c.ecx = c.eax;  // 002BDFFF mov ecx, eax
    CallAt(c, 0x000569C0, 0x002BE006);  // 002BE001 call 0x000569C0
    c.esi = R32(c.esp + 0x14u);  // 002BE006 mov esi, [esp+0x14]
    CallAt(c, 0x0001EC70, 0x002BE00F);  // 002BE00A call 0x0001EC70
    c.esi = R32(c.esp + 0x18u);  // 002BE00F mov esi, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 002BE013 mov [esp+0x14], eax
    CallAt(c, 0x0001EC70, 0x002BE01C);  // 002BE017 call 0x0001EC70
    Push(c, 0x0u);  // 002BE01C push 0x00
    W32(c.esp + 0x1Cu, c.eax);  // 002BE01E mov [esp+0x1C], eax
    Push(c, 0x0u);  // 002BE022 push 0x00
    c.eax = 0u - c.eax;  // 002BE024 neg eax
    Push(c, c.eax);  // 002BE026 push eax
    Push(c, 0x1u);  // 002BE027 push 0x01
    Push(c, 0x4u);  // 002BE029 push 0x04
    c.eax = c.ebp;  // 002BE02B mov eax, ebp
    CallAt(c, 0x00222FA0, 0x002BE032);  // 002BE02D call 0x00222FA0
    c.edx = R32(c.esp + 0x28u);  // 002BE032 mov edx, [esp+0x28]
    Push(c, 0x0u);  // 002BE036 push 0x00
    Push(c, 0x0u);  // 002BE038 push 0x00
    Push(c, c.edx);  // 002BE03A push edx
    Push(c, 0x0u);  // 002BE03B push 0x00
    Push(c, 0x4u);  // 002BE03D push 0x04
    c.eax = c.ebp;  // 002BE03F mov eax, ebp
    CallAt(c, 0x00222FA0, 0x002BE046);  // 002BE041 call 0x00222FA0
    c.esp = c.esp + 0x28u;  // 002BE046 add esp, 0x28
loc_002BE049:
    c.ebx = 0u;  // 002BE049 xor ebx, ebx
loc_002BE04E:
    if (c.ebx > 0xFu) goto loc_002BE08F;  // 002BE04E jnbe 0x002BE08F (both ways here compare ebx with 0x0F: 002BE04B and 002BE135)
    c.eax = uint32_t(R8(c.ebx + 0x2BE168u));  // 002BE050 movzx eax, byte ptr [ebx+0x2BE168]
    switch (R32(c.eax * 4 + 0x2BE148u)) {  // 002BE057 jmp [eax*4+0x2BE148]
    case 0x2BE073u: goto loc_002BE073;
    case 0x2BE07Au: goto loc_002BE07A;
    case 0x2BE081u: goto loc_002BE081;
    case 0x2BE088u: goto loc_002BE088;
    case 0x2BE05Eu: goto loc_002BE05E;
    case 0x2BE065u: goto loc_002BE065;
    case 0x2BE06Cu: goto loc_002BE06C;
    case 0x2BE08Fu: goto loc_002BE08F;
    default: return Jump(c, R32(c.eax * 4 + 0x2BE148u));
    }
loc_002BE05E:
    c.edi = 0xD4u;  // 002BE05E mov edi, 0xD4
    goto loc_002BE095;  // 002BE063 jmp 0x002BE095
loc_002BE065:
    c.edi = 0x1Bu;  // 002BE065 mov edi, 0x1B
    goto loc_002BE095;  // 002BE06A jmp 0x002BE095
loc_002BE06C:
    c.edi = 0x9u;  // 002BE06C mov edi, 0x09
    goto loc_002BE095;  // 002BE071 jmp 0x002BE095
loc_002BE073:
    c.edi = 0x9Cu;  // 002BE073 mov edi, 0x9C
    goto loc_002BE095;  // 002BE078 jmp 0x002BE095
loc_002BE07A:
    c.edi = 0x9Bu;  // 002BE07A mov edi, 0x9B
    goto loc_002BE095;  // 002BE07F jmp 0x002BE095
loc_002BE081:
    c.edi = 0x9Du;  // 002BE081 mov edi, 0x9D
    goto loc_002BE095;  // 002BE086 jmp 0x002BE095
loc_002BE088:
    c.edi = 0x9Au;  // 002BE088 mov edi, 0x9A
    goto loc_002BE095;  // 002BE08D jmp 0x002BE095
loc_002BE08F:
    c.edi = c.ebx + 0xCFu;  // 002BE08F lea edi, [ebx+0xCF]
loc_002BE095:
    Push(c, c.ebx);  // 002BE095 push ebx
    Push(c, c.ebp);  // 002BE096 push ebp
    CallAt(c, 0x00055E40, 0x002BE09C);  // 002BE097 call 0x00055E40
    c.ecx = c.eax;  // 002BE09C mov ecx, eax
    CallAt(c, 0x00056580, 0x002BE0A3);  // 002BE09E call 0x00056580
    if ((c.eax & 0xFF) == 0) goto loc_002BE0C8;  // 002BE0A5 jz 0x002BE0C8
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002BE0A7 mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    W32(0x8DCF18u, c.ebp);  // 002BE0AD mov [0x008DCF18], ebp
    if (ua != 0) goto loc_002BE0C8;  // 002BE0B3 jnz 0x002BE0C8
    Push(c, 0x0u);  // 002BE0B5 push 0x00
    Push(c, 0x0u);  // 002BE0B7 push 0x00
    Push(c, 0x1u);  // 002BE0B9 push 0x01
    Push(c, c.edi);  // 002BE0BB push edi
    Push(c, 0x1u);  // 002BE0BC push 0x01
    c.eax = 0u;  // 002BE0BE xor eax, eax
    CallAt(c, 0x00222FA0, 0x002BE0C5);  // 002BE0C0 call 0x00222FA0
    c.esp = c.esp + 0x14u;  // 002BE0C5 add esp, 0x14
loc_002BE0C8:
    Push(c, c.ebx);  // 002BE0C8 push ebx
    Push(c, c.ebp);  // 002BE0C9 push ebp
    CallAt(c, 0x00055E40, 0x002BE0CF);  // 002BE0CA call 0x00055E40
    c.ecx = c.eax;  // 002BE0CF mov ecx, eax
    CallAt(c, 0x000562D0, 0x002BE0D6);  // 002BE0D1 call 0x000562D0
    if ((c.eax & 0xFF) != 0) {  // 002BE0D8 jz 0x002BE134
        c.ecx = R32(0x95E7F4u);  // 002BE0DA mov ecx, [0x0095E7F4]
        c.edx = R32(0x95EE04u);  // 002BE0E0 mov edx, [0x0095EE04]
        c.eax = c.ecx;  // 002BE0E6 mov eax, ecx
        c.eax = c.eax & 0x3Fu;  // 002BE0E8 and eax, 0x3F
        c.ecx = c.ecx - c.edx;  // 002BE0EB sub ecx, edx
        ua = c.ecx; ub = 0x40u;
        c.esi = c.eax + c.eax * 2;  // 002BE0F0 lea esi, [eax+eax*2]
        c.esi = c.esi * 8 + 0x95E800u;  // 002BE0F3 lea esi, [esi*8+0x95E800]
        if (int32_t(ua) >= int32_t(ub)) {  // 002BE0FA jl 0x002BE112
            c.eax = R32(c.esi + 0x14u);  // 002BE0FC mov eax, [esi+0x14]
            if (c.eax != 0) {  // 002BE101 jz 0x002BE10C
                Push(c, c.eax);  // 002BE103 push eax
                CallAt(c, 0x000428D0, 0x002BE109);  // 002BE104 call 0x000428D0
                c.esp = c.esp + 0x4u;  // 002BE109 add esp, 0x04
            }
            W32(0x95EE04u, R32(0x95EE04u) + 1u);  // 002BE10C inc [0x0095EE04]
        }
        W32(0x95E7F4u, R32(0x95E7F4u) + 1u);  // 002BE112 inc [0x0095E7F4]
        CallAt(c, 0x002B1CA0, 0x002BE11D);  // 002BE118 call 0x002B1CA0
        W32(c.esi, c.eax);  // 002BE11D mov [esi], eax
        c.eax = 0u;  // 002BE11F xor eax, eax
        W32(c.esi + 0x4u, 0x1u);  // 002BE121 mov dword ptr [esi+0x04], 0x01
        W32(c.esi + 0x8u, c.edi);  // 002BE128 mov [esi+0x08], edi
        W32(c.esi + 0xCu, c.eax);  // 002BE12B mov [esi+0x0C], eax
        W32(c.esi + 0x10u, c.eax);  // 002BE12E mov [esi+0x10], eax
        W32(c.esi + 0x14u, c.eax);  // 002BE131 mov [esi+0x14], eax
    }
    c.ebx = c.ebx + 1u;  // 002BE134 inc ebx
    if (int32_t(c.ebx) <= int32_t(0xFu)) goto loc_002BE04E;  // 002BE138 jle 0x002BE04E
    c.edi = Pop(c);  // 002BE13E pop edi
    c.esi = Pop(c);  // 002BE13F pop esi
    c.ebx = Pop(c);  // 002BE140 pop ebx
loc_002BE141:
    c.ebp = Pop(c);  // 002BE141 pop ebp
loc_002BE142:
    c.esp = c.esp + 0xCu;  // 002BE142 add esp, 0x0C
    return Ret(c);  // 002BE145 ret
}

// G_SaveCheckpoint (002CD750): saves a checkpoint
void G_SaveCheckpoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 002CD750 push edi
    Push(c, 0x0u);  // 002CD751 push 0x00
    Push(c, 0x82E098u);  // 002CD753 push 0x82E098
    Push(c, 0x835390u);  // 002CD758 push 0x835390
    c.edi = c.eax;  // 002CD75D mov edi, eax
    CallAt(c, 0x0029C2D0, 0x002CD764);  // 002CD75F call 0x0029C2D0
    c.ecx = R32(c.eax + 0x20u);  // 002CD764 mov ecx, [eax+0x20]
    c.esp = c.esp + 0xCu;  // 002CD767 add esp, 0x0C
    if (c.ecx != 0) {  // 002CD76C jz 0x002CD777
        CallAt(c, 0x00042460, 0x002CD773);  // 002CD76E call 0x00042460
        c.edi = Pop(c);  // 002CD773 pop edi
        return Ret(c, 0x4);  // 002CD774 ret 0x04
    }
    if (c.edi == 0) goto loc_002CDBAE;  // 002CD779 jz 0x002CDBAE
    if (uint32_t(R8(c.edi)) == 0x0u) goto loc_002CDBAE;  // 002CD782 jz 0x002CDBAE
    c.eax = R32(c.ebx + 0x558u);  // 002CD788 mov eax, [ebx+0x558]
    ua = c.eax;
    Push(c, c.ebp);  // 002CD790 push ebp
    c.ebp = c.ebx + 0x558u;  // 002CD791 lea ebp, [ebx+0x558]
    if (ua == 0) goto loc_002CD7B5;  // 002CD797 jz 0x002CD7B5
    c.eax = c.eax + 0x6u;  // 002CD799 add eax, 0x06
    if (c.eax == 0) goto loc_002CD7B5;  // 002CD79C jz 0x002CD7B5
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002CD7B5;  // 002CD7A1 jz 0x002CD7B5
    Push(c, c.edi);  // 002CD7A3 push edi
    Push(c, c.ebp);  // 002CD7A4 push ebp
    CallAt(c, 0x0011D7C0, 0x002CD7AA);  // 002CD7A5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 002CD7AA add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_002CDBAD;  // 002CD7AF jnz 0x002CDBAD
loc_002CD7B5:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 002CD7B5 mov al, byte ptr [esp+0x0C]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 002CD7BB push esi
    if (ua == 0) {  // 002CD7BC jnz 0x002CD8A5
        Push(c, c.edi);  // 002CD7C2 push edi
        c.ecx = c.esp + 0x14u;  // 002CD7C3 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x002CD7CC);  // 002CD7C7 call 0x0011EB50
        c.edx = 0x82DDA8u;  // 002CD7CC mov edx, 0x82DDA8
        CallAt(c, 0x00292FE0, 0x002CD7D6);  // 002CD7D1 call 0x00292FE0
        c.ecx = R32(0x95F49Cu);  // 002CD7D6 mov ecx, [0x0095F49C]
        Push(c, 0x0u);  // 002CD7DC push 0x00
        Push(c, 0x0u);  // 002CD7DE push 0x00
        Push(c, 0x0u);  // 002CD7E0 push 0x00
        Push(c, c.eax);  // 002CD7E2 push eax
        c.eax = c.esp + 0x20u;  // 002CD7E3 lea eax, [esp+0x20]
        Push(c, c.eax);  // 002CD7E7 push eax
        CallAt(c, R32(c.ecx + 0x84u), 0x002CD7EE);  // 002CD7E8 call [ecx+0x84]
        c.esp = c.esp + 0x14u;  // 002CD7EE add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 002CD7F1 lea ecx, [esp+0x10]
        c.esi = c.eax;  // 002CD7F5 mov esi, eax
        CallAt(c, 0x0011D640, 0x002CD7FC);  // 002CD7F7 call 0x0011D640
        c.eax = c.esp + 0x10u;  // 002CD7FC lea eax, [esp+0x10]
        W32(c.esp + 0x10u, c.esi);  // 002CD800 mov [esp+0x10], esi
        CallAt(c, 0x00013860, 0x002CD809);  // 002CD804 call 0x00013860
        c.esi = c.eax;  // 002CD809 mov esi, eax
        if (c.esi == 0) goto loc_002CDBAC;  // 002CD80D jz 0x002CDBAC
        c.eax = R32(c.esi + 0x27Cu);  // 002CD813 mov eax, [esi+0x27C]
        ua = c.eax;
        c.edi = c.esi + 0x27Cu;  // 002CD81B lea edi, [esi+0x27C]
        if (ua == 0) goto loc_002CDBAC;  // 002CD821 jz 0x002CDBAC
        c.ecx = c.edi;  // 002CD827 mov ecx, edi
        CallAt(c, 0x00011200, 0x002CD82E);  // 002CD829 call 0x00011200
        if ((c.eax & 0xFF) != 0) goto loc_002CDBAC;  // 002CD830 jnz 0x002CDBAC
        Push(c, c.edi);  // 002CD836 push edi
        Push(c, c.ebp);  // 002CD837 push ebp
        CallAt(c, 0x0011D820, 0x002CD83D);  // 002CD838 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 002CD83D add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_002CDBAC;  // 002CD842 jnz 0x002CDBAC
        Push(c, c.edi);  // 002CD848 push edi
        c.ecx = c.ebp;  // 002CD849 mov ecx, ebp
        CallAt(c, 0x0011D600, 0x002CD850);  // 002CD84B call 0x0011D600
        Push(c, 0x988C58u);  // 002CD850 push 0x988C58
        c.ecx = c.ebx + 0x55Cu;  // 002CD855 lea ecx, [ebx+0x55C]
        CallAt(c, 0x0011DD20, 0x002CD860);  // 002CD85B call 0x0011DD20
        c.xmm[0] = X86Xmm{};  // 002CD860 xorps xmm0, xmm0
        W32(c.ebx + 0x378u, c.xmm[0].u[0]);  // 002CD863 movss [ebx+0x378], xmm0
        c.edx = R32(c.esi + 0x154u);  // 002CD86B mov edx, [esi+0x154]
        W32(c.ebx + 0x37Cu, c.edx);  // 002CD871 mov [ebx+0x37C], edx
        W32(c.ebx + 0x380u, c.xmm[0].u[0]);  // 002CD877 movss [ebx+0x380], xmm0
        c.eax = R32(c.esi + 0x140u);  // 002CD87F mov eax, [esi+0x140]
        W32(c.ebx + 0x384u, c.eax);  // 002CD885 mov [ebx+0x384], eax
        c.ecx = R32(c.esi + 0x144u);  // 002CD88B mov ecx, [esi+0x144]
        W32(c.ebx + 0x388u, c.ecx);  // 002CD891 mov [ebx+0x388], ecx
        c.edx = R32(c.esi + 0x148u);  // 002CD897 mov edx, [esi+0x148]
        W32(c.ebx + 0x38Cu, c.edx);  // 002CD89D mov [ebx+0x38C], edx
        goto loc_002CD915;  // 002CD8A3 jmp 0x002CD915
    }
    c.eax = R32(0x95F534u);  // 002CD8A5 mov eax, [0x0095F534]
    c.esi = R32(c.eax + 0x4u);  // 002CD8AA mov esi, [eax+0x04]
    if (c.esi == 0) goto loc_002CDBAC;  // 002CD8AF jz 0x002CDBAC
    Push(c, 0x988C58u);  // 002CD8B5 push 0x988C58
    c.ecx = c.ebx + 0x55Cu;  // 002CD8BA lea ecx, [ebx+0x55C]
    CallAt(c, 0x0011DD20, 0x002CD8C5);  // 002CD8C0 call 0x0011DD20
    Push(c, c.edi);  // 002CD8C5 push edi
    c.ecx = c.ebp;  // 002CD8C6 mov ecx, ebp
    CallAt(c, 0x0011DD20, 0x002CD8CD);  // 002CD8C8 call 0x0011DD20
    c.ecx = R32(c.esi + 0x150u);  // 002CD8CD mov ecx, [esi+0x150]
    W32(c.ebx + 0x378u, c.ecx);  // 002CD8D3 mov [ebx+0x378], ecx
    c.edx = R32(c.esi + 0x154u);  // 002CD8D9 mov edx, [esi+0x154]
    W32(c.ebx + 0x37Cu, c.edx);  // 002CD8DF mov [ebx+0x37C], edx
    c.eax = R32(c.esi + 0x158u);  // 002CD8E5 mov eax, [esi+0x158]
    W32(c.ebx + 0x380u, c.eax);  // 002CD8EB mov [ebx+0x380], eax
    c.ecx = R32(c.esi + 0x140u);  // 002CD8F1 mov ecx, [esi+0x140]
    W32(c.ebx + 0x384u, c.ecx);  // 002CD8F7 mov [ebx+0x384], ecx
    c.edx = R32(c.esi + 0x144u);  // 002CD8FD mov edx, [esi+0x144]
    W32(c.ebx + 0x388u, c.edx);  // 002CD903 mov [ebx+0x388], edx
    c.eax = R32(c.esi + 0x148u);  // 002CD909 mov eax, [esi+0x148]
    W32(c.ebx + 0x38Cu, c.eax);  // 002CD90F mov [ebx+0x38C], eax
loc_002CD915:
    c.eax = R32(0x95F534u);  // 002CD915 mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x4u);  // 002CD91A mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x23Cu);  // 002CD91D mov ecx, [ecx+0x23C]
    c.edx = R32(c.ecx + 0x100u);  // 002CD923 mov edx, [ecx+0x100]
    if (int32_t(c.edx) <= int32_t(R32(c.ecx + 0x108u))) {  // 002CD92F jnle 0x002CD944
        c.ecx = R32(c.eax + 0x4u);  // 002CD931 mov ecx, [eax+0x04]
        c.edx = R32(c.ecx + 0x23Cu);  // 002CD934 mov edx, [ecx+0x23C]
        c.ecx = R32(c.edx + 0x100u);  // 002CD93A mov ecx, [edx+0x100]
        if (c.ecx != 0) goto loc_002CD953;  // 002CD942 jnz 0x002CD953
    }
    c.ecx = R32(c.eax + 0x4u);  // 002CD944 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x23Cu);  // 002CD947 mov edx, [ecx+0x23C]
    c.ecx = R32(c.edx + 0x108u);  // 002CD94D mov ecx, [edx+0x108]
loc_002CD953:
    ua = c.ecx;
    LoadSS(c, 0, R32(0x83ECE8u));  // 002CD955 movss xmm0, dword ptr [0x0083ECE8]
    W32(c.ebx + 0x4u, c.ecx);  // 002CD95D mov [ebx+0x04], ecx
    W32(c.ebx + 0x34Cu, c.xmm[0].u[0]);  // 002CD960 movss [ebx+0x34C], xmm0
    if (ua == 0) {  // 002CD968 jnz 0x002CD97C
        c.edx = R32(c.eax + 0x4u);  // 002CD96A mov edx, [eax+0x04]
        c.ecx = R32(c.edx + 0x23Cu);  // 002CD96D mov ecx, [edx+0x23C]
        c.edx = R32(c.ecx + 0x108u);  // 002CD973 mov edx, [ecx+0x108]
        W32(c.ebx + 0x4u, c.edx);  // 002CD979 mov [ebx+0x04], edx
    }
    c.eax = R32(c.eax + 0x4u);  // 002CD97C mov eax, [eax+0x04]
    c.esi = R32(c.eax + 0x23Cu);  // 002CD97F mov esi, [eax+0x23C]
    c.esi = c.esi + 0x110u;  // 002CD985 add esi, 0x110
    c.edi = c.ebx + 0x50u;  // 002CD98B lea edi, [ebx+0x50]
    c.ecx = 0x5Cu;  // 002CD98E mov ecx, 0x5C
    x86_rep_movs(c, kernel::g_base, 4);  // 002CD993 rep movsd
    c.esi = R32(c.eax + 0x23Cu);  // 002CD995 mov esi, [eax+0x23C]
    c.esi = c.esi + 0x280u;  // 002CD99B add esi, 0x280
    c.edi = c.ebx + 0x1C0u;  // 002CD9A1 lea edi, [ebx+0x1C0]
    c.ecx = 0x5Cu;  // 002CD9A7 mov ecx, 0x5C
    x86_rep_movs(c, kernel::g_base, 4);  // 002CD9AC rep movsd
    c.ecx = R32(c.eax + 0x23Cu);  // 002CD9AE mov ecx, [eax+0x23C]
    c.edx = R32(c.ecx + 0x3F0u);  // 002CD9B4 mov edx, [ecx+0x3F0]
    W32(c.ebx + 0x330u, c.edx);  // 002CD9BA mov [ebx+0x330], edx
    c.ecx = R32(c.ecx + 0x3F4u);  // 002CD9C0 mov ecx, [ecx+0x3F4]
    W32(c.ebx + 0x334u, c.ecx);  // 002CD9C6 mov [ebx+0x334], ecx
    c.edx = R32(c.eax + 0x23Cu);  // 002CD9CC mov edx, [eax+0x23C]
    c.ecx = R32(c.edx + 0x3F8u);  // 002CD9D2 mov ecx, [edx+0x3F8]
    W32(c.ebx + 0x338u, c.ecx);  // 002CD9D8 mov [ebx+0x338], ecx
    c.edx = R32(c.edx + 0x3FCu);  // 002CD9DE mov edx, [edx+0x3FC]
    W32(c.ebx + 0x33Cu, c.edx);  // 002CD9E4 mov [ebx+0x33C], edx
    c.ecx = R32(c.eax + 0x23Cu);  // 002CD9EA mov ecx, [eax+0x23C]
    c.edx = R32(c.ecx + 0x400u);  // 002CD9F0 mov edx, [ecx+0x400]
    W32(c.ebx + 0x340u, c.edx);  // 002CD9F6 mov [ebx+0x340], edx
    c.ecx = R32(c.ecx + 0x404u);  // 002CD9FC mov ecx, [ecx+0x404]
    c.edx = R32(0x95F4D8u);  // 002CDA02 mov edx, [0x0095F4D8]
    W32(c.ebx + 0x344u, c.ecx);  // 002CDA08 mov [ebx+0x344], ecx
    c.eax = R32(c.eax + 0x23Cu);  // 002CDA0E mov eax, [eax+0x23C]
    c.ecx = R32(c.eax + 0x80u);  // 002CDA14 mov ecx, [eax+0x80]
    c.edi = R32(c.edx + c.ecx * 4);  // 002CDA1A mov edi, [edx+ecx*4]
    c.ebp = R32(c.edi + 0x98u);  // 002CDA1D mov ebp, [edi+0x98]
    c.esi = 0x5u;  // 002CDA23 mov esi, 0x05
    if (c.ebp == c.esi) {  // 002CDA2A jnz 0x002CDA45
        c.eax = R32(c.eax + 0x94u);  // 002CDA2C mov eax, [eax+0x94]
        c.edx = R32(c.edx + c.eax * 4);  // 002CDA32 mov edx, [edx+eax*4]
        c.edi = R32(c.edx + 0x98u);  // 002CDA35 mov edi, [edx+0x98]
        c.ecx = 0u;  // 002CDA3B xor ecx, ecx
        SetLow8(c.ecx, (c.edi == c.esi) ? 1u : 0u);  // 002CDA3F setz cl
        c.ecx = c.ecx - 1u;  // 002CDA42 dec ecx
        c.ecx = c.ecx & c.eax;  // 002CDA43 and ecx, eax
    }
    c.esi = R32(c.ebx + 0x594u);  // 002CDA45 mov esi, [ebx+0x594]
    c.edx = R32(0x95F4F8u);  // 002CDA4B mov edx, [0x0095F4F8]
    c.esi = c.esi + 1u;  // 002CDA51 inc esi
    W32(c.ebx + 0x348u, c.ecx);  // 002CDA52 mov [ebx+0x348], ecx
    W8(c.ebx + 0x390u, uint8_t(0x1u));  // 002CDA58 mov byte ptr [ebx+0x390], 0x01
    W32(c.ebx + 0x594u, c.esi);  // 002CDA5F mov [ebx+0x594], esi
    c.edi = R32(c.edx + 0x194u);  // 002CDA65 mov edi, [edx+0x194]
    c.ecx = R32(c.edi);  // 002CDA6B mov ecx, [edi]
    c.eax = 0u;  // 002CDA6D xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_002CDA97;  // 002CDA71 jbe 0x002CDA97
loc_002CDA73:
    ua = c.eax; ub = c.ecx;
    c.edx = c.eax;  // 002CDA75 mov edx, eax
    if (ua >= ub) {  // 002CDA77 jb 0x002CDA7B
        c.edx = 0u;  // 002CDA79 xor edx, edx
    }
    c.esi = R32(c.edi + 0x4u);  // 002CDA7B mov esi, [edi+0x04]
    if (uint32_t(R8(c.esi + c.edx * 1)) == 0x1u) {  // 002CDA82 jnz 0x002CDA90
        ua = c.eax; ub = c.ecx;
        c.edx = c.eax;  // 002CDA86 mov edx, eax
        if (ua >= ub) {  // 002CDA88 jb 0x002CDA8C
            c.edx = 0u;  // 002CDA8A xor edx, edx
        }
        W8(c.esi + c.edx * 1, uint8_t(0x2u));  // 002CDA8C mov byte ptr [esi+edx*1], 0x02
    }
    c.ecx = R32(c.edi);  // 002CDA90 mov ecx, [edi]
    c.eax = c.eax + 1u;  // 002CDA92 inc eax
    if (c.eax < c.ecx) goto loc_002CDA73;  // 002CDA95 jb 0x002CDA73
loc_002CDA97:
    c.ecx = c.ebx + 0x350u;  // 002CDA97 lea ecx, [ebx+0x350]
    c.eax = c.ebx + 0x56Cu;  // 002CDA9D lea eax, [ebx+0x56C]
    if (c.eax != c.ecx) {  // 002CDAA5 jz 0x002CDAAD
        Push(c, c.eax);  // 002CDAA7 push eax
        CallAt(c, 0x0001FDF0, 0x002CDAAD);  // 002CDAA8 call 0x0001FDF0
    }
    W32(c.ebx + 0x554u, 0x0u);  // 002CDAAD mov dword ptr [ebx+0x554], 0x00
    c.ebp = R32(0x97D36Cu);  // 002CDAB7 mov ebp, [0x0097D36C]
    c.edi = 0x97D370u;  // 002CDABD mov edi, 0x97D370
    c.ebp = c.ebp * 4 + 0x97D370u;  // 002CDAC2 lea ebp, [ebp*4+0x97D370]
    if (c.ebp == c.edi) goto loc_002CDBAC;  // 002CDACB jz 0x002CDBAC
loc_002CDAD1:
    c.esi = R32(c.edi);  // 002CDAD1 mov esi, [edi]
    if (c.esi == 0) goto loc_002CDBA1;  // 002CDAD5 jz 0x002CDBA1
    if (uint32_t(R8(c.esi)) != 0xBu) goto loc_002CDBA1;  // 002CDADE jnz 0x002CDBA1
    c.ecx = c.esi;  // 002CDAE4 mov ecx, esi
    CallAt(c, 0x001FB860, 0x002CDAEB);  // 002CDAE6 call 0x001FB860
    if (int32_t(c.eax) < 0) goto loc_002CDBA1;  // 002CDAED jl 0x002CDBA1
    c.eax = R32(c.ebx + 0x554u);  // 002CDAF3 mov eax, [ebx+0x554]
    if (int32_t(c.eax) >= int32_t(0x10u)) goto loc_002CDBAC;  // 002CDAFC jnl 0x002CDBAC
    c.ecx = R32(c.esi + 0x140u);  // 002CDB02 mov ecx, [esi+0x140]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 002CDB08 imul eax, eax, 0x1C
    W32(c.eax + c.ebx * 1 + 0x3A4u, c.ecx);  // 002CDB0B mov [eax+ebx*1+0x3A4], ecx
    c.edx = R32(c.ebx + 0x554u);  // 002CDB12 mov edx, [ebx+0x554]
    c.eax = R32(c.esi + 0x144u);  // 002CDB18 mov eax, [esi+0x144]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x1Cu));  // 002CDB1E imul edx, edx, 0x1C
    W32(c.edx + c.ebx * 1 + 0x3A8u, c.eax);  // 002CDB21 mov [edx+ebx*1+0x3A8], eax
    c.ecx = R32(c.ebx + 0x554u);  // 002CDB28 mov ecx, [ebx+0x554]
    c.edx = R32(c.esi + 0x148u);  // 002CDB2E mov edx, [esi+0x148]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 002CDB34 imul ecx, ecx, 0x1C
    W32(c.ecx + c.ebx * 1 + 0x3ACu, c.edx);  // 002CDB37 mov [ecx+ebx*1+0x3AC], edx
    c.eax = R32(c.ebx + 0x554u);  // 002CDB3E mov eax, [ebx+0x554]
    c.ecx = R32(c.esi + 0x150u);  // 002CDB44 mov ecx, [esi+0x150]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 002CDB4A imul eax, eax, 0x1C
    W32(c.eax + c.ebx * 1 + 0x398u, c.ecx);  // 002CDB4D mov [eax+ebx*1+0x398], ecx
    c.edx = R32(c.ebx + 0x554u);  // 002CDB54 mov edx, [ebx+0x554]
    c.eax = R32(c.esi + 0x154u);  // 002CDB5A mov eax, [esi+0x154]
    c.edx = c.edx + 0x21u;  // 002CDB60 add edx, 0x21
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x1Cu));  // 002CDB63 imul edx, edx, 0x1C
    W32(c.edx + c.ebx * 1, c.eax);  // 002CDB66 mov [edx+ebx*1], eax
    c.ecx = R32(c.ebx + 0x554u);  // 002CDB69 mov ecx, [ebx+0x554]
    c.edx = R32(c.esi + 0x158u);  // 002CDB6F mov edx, [esi+0x158]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 002CDB75 imul ecx, ecx, 0x1C
    W32(c.ecx + c.ebx * 1 + 0x3A0u, c.edx);  // 002CDB78 mov [ecx+ebx*1+0x3A0], edx
    c.eax = R32(c.ebx + 0x554u);  // 002CDB7F mov eax, [ebx+0x554]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 002CDB85 imul eax, eax, 0x1C
    c.esi = c.esi + 0x264u;  // 002CDB88 add esi, 0x264
    Push(c, c.esi);  // 002CDB8E push esi
    c.ecx = c.eax + c.ebx * 1 + 0x394u;  // 002CDB8F lea ecx, [eax+ebx*1+0x394]
    CallAt(c, 0x0011D600, 0x002CDB9B);  // 002CDB96 call 0x0011D600
    W32(c.ebx + 0x554u, R32(c.ebx + 0x554u) + 1u);  // 002CDB9B inc [ebx+0x554]
loc_002CDBA1:
    c.edi = c.edi + 0x4u;  // 002CDBA1 add edi, 0x04
    if (c.edi != c.ebp) goto loc_002CDAD1;  // 002CDBA6 jnz 0x002CDAD1
loc_002CDBAC:
    c.esi = Pop(c);  // 002CDBAC pop esi
loc_002CDBAD:
    c.ebp = Pop(c);  // 002CDBAD pop ebp
loc_002CDBAE:
    c.edi = Pop(c);  // 002CDBAE pop edi
    return Ret(c, 0x4);  // 002CDBAF ret 0x04
}

// Movie_Open (00332030): opens a .xbv movie
void Movie_Open(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 00332030 mov al, byte ptr [0x0095F916]
    c.esp = c.esp - 0x200u;  // 00332035 sub esp, 0x200
    Push(c, c.ebx);  // 0033203B push ebx
    c.ebx = 0u;  // 0033203C xor ebx, ebx
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 00332040 jz 0x0033204C
        SetLow8(c.eax, 0u);  // 00332042 xor al, al
        c.ebx = Pop(c);  // 00332044 pop ebx
        c.esp = c.esp + 0x200u;  // 00332045 add esp, 0x200
        return Ret(c);  // 0033204B ret
    }
    c.eax = R32(0x82D7F0u);  // 0033204C mov eax, [0x0082D7F0]
    c.ecx = R32(0x82D7F4u);  // 00332051 mov ecx, [0x0082D7F4]
    W32(c.esp + 0x4u, c.eax);  // 00332057 mov [esp+0x04], eax
    c.eax = R32(c.esp + 0x208u);  // 0033205B mov eax, [esp+0x208]
    W8(0x95F46Cu, uint8_t((c.ebx & 0xFF)));  // 00332062 mov byte ptr [0x0095F46C], bl
    W32(c.esp + 0x8u, c.ecx);  // 00332068 mov [esp+0x08], ecx
    c.edx = c.eax;  // 0033206C mov edx, eax
    c.edi = c.edi;  // 0033206E mov edi, edi
loc_00332070:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00332070 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00332072 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00332070;  // 00332075 jnz 0x00332070
    Push(c, c.edi);  // 00332077 push edi
    c.edi = c.esp + 0x8u;  // 00332078 lea edi, [esp+0x08]
    c.eax = c.eax - c.edx;  // 0033207C sub eax, edx
    c.edi = c.edi - 1u;  // 0033207E dec edi
loc_00332080:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 00332080 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 00332083 inc edi
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00332080;  // 00332086 jnz 0x00332080
    Push(c, c.esi);  // 00332088 push esi
    c.ecx = c.eax;  // 00332089 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 0033208B shr ecx, 0x02
    c.esi = c.edx;  // 0033208E mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 00332090 rep movsd
    Push(c, 0x7u);  // 00332092 push 0x07
    c.ecx = c.eax;  // 00332094 mov ecx, eax
    c.edx = c.esp + 0x10u;  // 00332096 lea edx, [esp+0x10]
    c.ecx = c.ecx & 0x3u;  // 0033209A and ecx, 0x03
    Push(c, 0x82D7E8u);  // 0033209D push 0x82D7E8
    Push(c, c.edx);  // 003320A2 push edx
    x86_rep_movs(c, kernel::g_base, 1);  // 003320A3 rep movsb
    CallAt(c, 0x001EE960, 0x003320AA);  // 003320A5 call 0x001EE960
    Push(c, 0x2248u);  // 003320AA push 0x2248
    CallAt(c, 0x00042C10, 0x003320B4);  // 003320AF call 0x00042C10
    c.esp = c.esp + 0x10u;  // 003320B4 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    c.esi = Pop(c);  // 003320B9 pop esi
    if (ua == ub) goto loc_00332143;  // 003320BA jz 0x00332143
    c.ecx = c.eax;  // 003320C0 mov ecx, eax
    CallAt(c, 0x000CBC10, 0x003320C7);  // 003320C2 call 0x000CBC10
    ua = c.eax; ub = c.ebx;
    W32(0x95F454u, c.eax);  // 003320C9 mov [0x0095F454], eax
    if (ua == ub) goto loc_00332149;  // 003320CE jz 0x00332149
    Push(c, 0x64u);  // 003320D0 push 0x64
    CallAt(c, 0x00042C10, 0x003320D7);  // 003320D2 call 0x00042C10
    c.edx = c.eax;  // 003320D7 mov edx, eax
    c.esp = c.esp + 0x4u;  // 003320D9 add esp, 0x04
    if (c.edx != c.ebx) {  // 003320DE jz 0x0033212D
        c.eax = 0u;  // 003320E0 xor eax, eax
        c.edi = c.edx;  // 003320E2 mov edi, edx
        c.ecx = 0x19u;  // 003320E4 mov ecx, 0x19
        x86_rep_stos(c, kernel::g_base, 4);  // 003320E9 rep stosd
        c.ecx = c.esp + 0x8u;  // 003320EB lea ecx, [esp+0x08]
        W32(0x95F458u, c.edx);  // 003320EF mov [0x0095F458], edx
        CallAt(c, 0x00315F00, 0x003320FA);  // 003320F5 call 0x00315F00
        if ((c.eax & 0xFF) != 0) goto loc_00332154;  // 003320FC jnz 0x00332154
        c.ecx = R32(0x95F454u);  // 003320FE mov ecx, [0x0095F454]
        if (c.ecx != c.ebx) {  // 00332106 jz 0x0033210E
            c.edx = R32(c.ecx);  // 00332108 mov edx, [ecx]
            Push(c, 0x1u);  // 0033210A push 0x01
            CallAt(c, R32(c.edx), 0x0033210E);  // 0033210C call [edx]
        }
        c.eax = R32(0x95F458u);  // 0033210E mov eax, [0x0095F458]
        Push(c, c.eax);  // 00332113 push eax
        CallAt(c, 0x000428D0, 0x00332119);  // 00332114 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00332119 add esp, 0x04
        c.edi = Pop(c);  // 0033211C pop edi
        W32(0x95F454u, c.ebx);  // 0033211D mov [0x0095F454], ebx
        SetLow8(c.eax, 0u);  // 00332123 xor al, al
        c.ebx = Pop(c);  // 00332125 pop ebx
        c.esp = c.esp + 0x200u;  // 00332126 add esp, 0x200
        return Ret(c);  // 0033212C ret
    }
    c.ecx = R32(0x95F454u);  // 0033212D mov ecx, [0x0095F454]
    ua = c.ecx; ub = c.ebx;
    W32(0x95F458u, c.ebx);  // 00332135 mov [0x0095F458], ebx
    if (ua == ub) goto loc_00332143;  // 0033213B jz 0x00332143
    c.eax = R32(c.ecx);  // 0033213D mov eax, [ecx]
    Push(c, 0x1u);  // 0033213F push 0x01
    CallAt(c, R32(c.eax), 0x00332143);  // 00332141 call [eax]
loc_00332143:
    W32(0x95F454u, c.ebx);  // 00332143 mov [0x0095F454], ebx
loc_00332149:
    c.edi = Pop(c);  // 00332149 pop edi
    SetLow8(c.eax, 0u);  // 0033214A xor al, al
    c.ebx = Pop(c);  // 0033214C pop ebx
    c.esp = c.esp + 0x200u;  // 0033214D add esp, 0x200
    return Ret(c);  // 00332153 ret
loc_00332154:
    if (uint32_t(R8(0x95F46Du)) != (c.ebx & 0xFF)) goto loc_00332183;  // 0033215A jnz 0x00332183
    c.eax = R32(0x95F5DCu);  // 0033215C mov eax, [0x0095F5DC]
    if (c.eax == c.ebx) goto loc_00332183;  // 00332163 jz 0x00332183
    if (c.eax == 0x4u) {  // 00332168 jnz 0x0033216E
        Push(c, 0x1u);  // 0033216A push 0x01
        goto loc_00332178;  // 0033216C jmp 0x00332178
    }
    if (c.eax == 0x3u) {  // 00332171 jnz 0x00332177
        Push(c, 0x2u);  // 00332173 push 0x02
        goto loc_00332178;  // 00332175 jmp 0x00332178
    }
    Push(c, c.ebx);  // 00332177 push ebx
loc_00332178:
    c.ecx = R32(0x95F454u);  // 00332178 mov ecx, [0x0095F454]
    CallAt(c, 0x000CF130, 0x00332183);  // 0033217E call 0x000CF130
loc_00332183:
    c.ecx = R32(0x95F454u);  // 00332183 mov ecx, [0x0095F454]
    Push(c, 0x3u);  // 00332189 push 0x03
    W8(0x95F46Du, uint8_t((c.ebx & 0xFF)));  // 0033218B mov byte ptr [0x0095F46D], bl
    CallAt(c, 0x000CF0C0, 0x00332196);  // 00332191 call 0x000CF0C0
    c.ecx = R32(0x95F458u);  // 00332196 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0033219C push ecx
    CallAt(c, 0x0005DDB0, 0x003321A2);  // 0033219D call 0x0005DDB0
    c.edx = R32(0x95F458u);  // 003321A2 mov edx, [0x0095F458]
    Push(c, 0x43F00000u);  // 003321A8 push 0x43F00000
    Push(c, 0x44200000u);  // 003321AD push 0x44200000
    Push(c, c.ebx);  // 003321B2 push ebx
    Push(c, c.ebx);  // 003321B3 push ebx
    Push(c, c.edx);  // 003321B4 push edx
    CallAt(c, 0x0005DED0, 0x003321BA);  // 003321B5 call 0x0005DED0
    c.eax = R32(0x95F458u);  // 003321BA mov eax, [0x0095F458]
    Push(c, 0x43FA0000u);  // 003321BF push 0x43FA0000
    Push(c, c.eax);  // 003321C4 push eax
    CallAt(c, 0x0005DF20, 0x003321CA);  // 003321C5 call 0x0005DF20
    c.ecx = R32(0x95F454u);  // 003321CA mov ecx, [0x0095F454]
    c.edx = R32(c.ecx + 0x30u);  // 003321D0 mov edx, [ecx+0x30]
    c.eax = R32(0x95F458u);  // 003321D3 mov eax, [0x0095F458]
    Push(c, c.edx);  // 003321D8 push edx
    Push(c, c.eax);  // 003321D9 push eax
    CallAt(c, 0x0005DE20, 0x003321DF);  // 003321DA call 0x0005DE20
    c.xmm[0] = X86Xmm{};  // 003321DF xorps xmm0, xmm0
    c.ecx = R32(0x95F454u);  // 003321E2 mov ecx, [0x0095F454]
    c.esp = c.esp + 0x28u;  // 003321E8 add esp, 0x28
    W32(0x95F45Cu, c.xmm[0].u[0]);  // 003321EB movss [0x0095F45C], xmm0
    CallAt(c, 0x000CF750, 0x003321F8);  // 003321F3 call 0x000CF750
    if ((c.eax & 0xFF) != 0) goto loc_00332214;  // 003321FA jnz 0x00332214
    c.esp = c.esp;  // 003321FC lea esp, [esp]
loc_00332200:
    CallAt(c, 0x00331FB0, 0x00332205);  // 00332200 call 0x00331FB0
    c.ecx = R32(0x95F454u);  // 00332205 mov ecx, [0x0095F454]
    CallAt(c, 0x000CF750, 0x00332210);  // 0033220B call 0x000CF750
    if ((c.eax & 0xFF) == 0) goto loc_00332200;  // 00332212 jz 0x00332200
loc_00332214:
    c.edi = Pop(c);  // 00332214 pop edi
    W8(0x95F46Cu, uint8_t(0x1u));  // 00332215 mov byte ptr [0x0095F46C], 0x01
    SetLow8(c.eax, 0x1u);  // 0033221C mov al, 0x01
    c.ebx = Pop(c);  // 0033221E pop ebx
    c.esp = c.esp + 0x200u;  // 0033221F add esp, 0x200
    return Ret(c);  // 00332225 ret
}
}  // namespace decomp

DECOMP_FUNC(002214B0) { decomp::Voice_UpdatePlaybackPriorities(ctx); }
DECOMP_FUNC(00221A80) { decomp::Voice_AddRemoteTalker(ctx); }
DECOMP_FUNC(00223BF0) { decomp::Sys_ListFiles(ctx); }
DECOMP_FUNC(002B2880) { decomp::CL_CubemapShot_f(ctx); }
DECOMP_FUNC(002BDF10) { decomp::IN_Frame(ctx); }
DECOMP_FUNC(002CD750) { decomp::G_SaveCheckpoint(ctx); }
DECOMP_FUNC(00332030) { decomp::Movie_Open(ctx); }
