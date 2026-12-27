// Reference only, not compiled: the readable versions of functions of src/decomp/client/cl.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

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

// this in esi; this in eax
DECOMP_FUNC(0001D1B0) {
    ctx.eax = decomp::AnimScriptState_Clear(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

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

float F_cl_angles(uint32_t a) { return kernel::G<float>(a); }

void Zero(X86Context& c, int r) { c.xmm[r].u[0] = c.xmm[r].u[1] = c.xmm[r].u[2] = c.xmm[r].u[3] = 0; }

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

// the command in eax
DECOMP_FUNC(002ABC30) {
    decomp::CL_CmdButtons(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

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

// "unbind key": the named key's (Key_StringToKeynum, edi) binding cleared; nothing without exactly one argument.
// eax as the code leaves it (the caller's with the wrong argument count)
uint32_t Key_Unbind_f(uint32_t eax) {
    if (title_global<uint32_t>(kCmdArgc) != 2) return eax;
    const uint32_t key = CallReg(&X86Context::edi, title_global<uint32_t>(kCmdArgv1), 0x002B3490, {});
    if (key == 0xFFFFFFFFu) return key;
    return ClearBinding(key);
}

// the local connection reset (0x933608, 0x830 bytes zeroed): the five given values at +8..+0x18, the qport (cvar
// net_qport's value, truncated) at +0x1c, the state at +0x24 set to 1, and the client state (0x92bdf0) 5 with the
// cgame running, else 1; eax that state
uint32_t CL_ResetLocalConnection(const uint32_t (&v)[5]) {
    const uint32_t cvar = Call(0x00299710, {0x008344A8});
    const float qport = cvar != 0 ? at<float>(cvar, 0x1C) : 0.0f;
    X86Context& ctx = *t_ctx;
    ctx.xmm[0].f[0] = qport;  // xmm0 left holding it
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    for (uint32_t i = 0; i < 0x20C; i++) title_global<uint32_t>(0x00933608 + i * 4) = 0;
    for (uint32_t i = 0; i < 5; i++) title_global<uint32_t>(0x00933610 + i * 4) = v[i];
    title_global<int32_t>(0x00933624) = sse_cvtt(qport);
    title_global<uint32_t>(0x00933608) = 0;
    title_global<uint32_t>(0x00933628) = 0;
    title_global<uint32_t>(0x0093362C) = 1;
    const uint32_t state = (title_global<uint32_t>(0x0093F7F8) != 0 ? 4u : 0u) + 1;
    title_global<uint32_t>(0x0092BDF0) = state;
    return state;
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

// a hex digit's value: 0-9 (isdigit, 0x2a9610 with eax), a-f, else 0
int32_t HexDigit(int32_t c) {
    if (CallEax(0x002A9610, uint32_t(c), {}) != 0) return c - 0x30;
    if (c >= 0x61 && c <= 0x66) return c - 0x57;
    return 0;
}

// a key's number from its name (edi): -1 for none or "", the character of a one-letter name, "0xHL" read as hex
// (lowercase digits), else the name table's key (Q_strnicmp, 0x8d30b8) or -1
uint32_t Key_StringToKeynum(uint32_t str) {
    if (str == 0 || at<uint8_t>(str, 0) == 0) return 0xFFFFFFFFu;
    const int8_t c0 = at<int8_t>(str, 0);
    const uint8_t c1 = at<uint8_t>(str, 1);
    if (c1 == 0) return uint32_t(int32_t(c0));
    uint32_t len = 0;
    while (at<uint8_t>(str, len) != 0) len++;
    if (c0 == '0' && c1 == 'x' && len == 4) {
        const int32_t hi = HexDigit(at<int8_t>(str, 2));
        const int32_t lo = HexDigit(at<int8_t>(str, 3));
        return uint32_t(hi << 4) + uint32_t(lo);
    }
    if (title_global<uint32_t>(0x008D30B8) == 0) return 0xFFFFFFFFu;
    for (uint32_t t = 0x008D30B8; at<uint32_t>(t, 0) != 0; t += 8)
        if (Call(0x000441C0, {str, at<uint32_t>(t, 0), 0x1869F}) == 0) return at<uint32_t>(t, 4);
    return 0xFFFFFFFFu;
}

// a key's name (eax) for display: "<KEY NOT FOUND>" for -1, "<OUT OF RANGE>" outside 0-255; with `translate` (edi)
// and the pad's digit names on (cvar 0x93f7fc = 1) a digit's name (0x8d3858); a printable character upper-cased
// (toupper) into the name buffer (0x98b5c8), except " and, untranslated, ";"; else its name from the translated or
// plain table, or its hex name
uint32_t Key_KeynumToString(int32_t key, uint32_t translate) {
    if (key == -1) return 0x00834560;
    if (key < 0 || key > 0xFF) return 0x00834550;
    if (translate != 0 && at<uint32_t>(title_global<uint32_t>(0x0093F7FC), 0x20) == 1 && key >= 0x30 && key <= 0x39)
        return title_global<uint32_t>(0x008D3858 + uint32_t(key) * 4);
    uint32_t table = translate != 0 ? 0x008D3518 : 0x008D30B8;
    if (key > 0x20 && key < 0x7F && key != 0x22) {
        title_global<uint8_t>(0x0098B5C8) = uint8_t(Call(0x001EFD6D, {uint32_t(key)}));
        title_global<uint8_t>(0x0098B5C9) = 0;
        if (key != 0x3B || translate != 0) return 0x0098B5C8;
        table = 0x008D30B8;
    }
    const uint32_t t = KeyTableName(table, key);
    if (t != 0) return at<uint32_t>(t, 0);
    return KeyHexName(key);
}

// the bindings listed: each bound key's name made as Key_KeynumToString does (the printing is gone from this build)
void Key_Bindlist_f() {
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

DECOMP_FUNC(002C1DB0) {
    ctx.eax = decomp::Key_Unbind_f(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// cdecl: five values
DECOMP_FUNC(002C1B80) {
    const uint32_t v[5] = {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4)};
    ctx.eax = decomp::CL_ResetLocalConnection(v);
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(002B3490) {
    ctx.eax = decomp::Key_StringToKeynum(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the key in eax, translate in edi
DECOMP_FUNC(002AB980) {
    ctx.eax = decomp::Key_KeynumToString(int32_t(ctx.eax), ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B3370) {
    decomp::Key_Bindlist_f();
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
float KeyState_cl_keys(uint32_t button) {
    CallEax(0x002ABED0, button, {});
    return std::bit_cast<float>(t_ctx->xmm[0].u[0]);
}

int32_t KeyMove(uint32_t button, float scale) { return sse_cvtt(KeyState_cl_keys(button) * scale); }

// a move clamped to a signed byte
uint8_t ClampChar(int32_t v) { return v < -128 ? 0x80 : v > 127 ? 0x7F : uint8_t(v); }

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

// the command in esi
DECOMP_FUNC(002B3F40) {
    decomp::CL_KeyMove(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C1C20) {
    decomp::Key_Bind_f();
    decomp::ReturnCdecl(ctx);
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

// IN_PadConsumeAllPressed: every button's pressed edge of the pad taken
uint32_t IN_PadConsumeAllPressed(uint32_t pad) {
    uint32_t r = 0;
    for (uint32_t b = 0; b <= 15; b++) r = IN_PadConsumeEdge(pad, b, 0x1C);
    return r;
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

// the pad in edi
DECOMP_FUNC(00011B80) {
    ctx.eax = decomp::IN_PadConsumeAllPressed(ctx.edi);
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

// IN_PadReturnFalse, stdcall (pad, button): al cleared
DECOMP_FUNC(00056570) {
    ctx.eax &= 0xFFFFFF00u;
    ctx.esp += 4 + 8;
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

void SetPaused() { Call(kCvarSet2, {kClPaused, kOne_cl_scr, 1}); }

// CL_TogglePause: the pause menu (esi) opened: the pause flag 0x95f919 and cl_paused set, the sounds paused
// (S_PauseAllChannels, eax the sound state 0x95f4c4) and cl_paused set again; the overlay (the front end's +4, its
// first object) takes the subtitles setting 0x8dce69 at +0x40 and is shown (+0x88 with 0, 1), then the menu's +0xc
// with 0
void CL_TogglePause(uint32_t menu) {
    title_global<uint8_t>(0x0095F919) = 1;
    SetPaused();
    const uint32_t overlay = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(kFrontEnd), 4), 0);
    CallEax(0x002B6BE0, title_global<uint32_t>(0x0095F4C4), {});
    SetPaused();
    at<uint8_t>(overlay, 0x40) = title_global<uint8_t>(0x008DCE69);
    const uint32_t object = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(kFrontEnd), 4), 0);
    const uint32_t vt = Vtable(object);
    CallRegs(at<uint32_t>(vt, 0x88), {{&X86Context::ecx, object}, {&X86Context::edx, vt}}, {0, 1});
    const uint32_t mvt = Vtable(menu);
    CallRegs(at<uint32_t>(mvt, 0x0C), {{&X86Context::ecx, menu}, {&X86Context::eax, mvt}}, {0});
}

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

// the menu in esi
DECOMP_FUNC(0032DDE0) {
    decomp::CL_TogglePause(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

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

// SCR_AdjustFrom640_eng_small5 (002AB3F0): x and w (eax, esi) scaled by 640 over the screen width (0x92BF3C), y and h (ecx,
// edx) by 480 over the height (0x92BF40); null pointers skipped (in: EAX, ECX, EDX, ESI)
void SCR_AdjustFrom640_eng_small5(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    LoadSS(c, 1, R32(0x83EC0Cu));
    if (ua != 0) {
        c.xmm[0].f[0] = float(int32_t(R32(0x92BF3Cu)));
        c.xmm[2] = c.xmm[1];
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
        W32(c.eax, c.xmm[2].u[0]);
    }
    ua = c.ecx;
    LoadSS(c, 0, R32(0x83EC08u));
    if (ua != 0) {
        c.xmm[2].f[0] = float(int32_t(R32(0x92BF40u)));
        c.xmm[3] = c.xmm[0];
        c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[2].f[0];
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx);
        W32(c.ecx, c.xmm[3].u[0]);
    }
    if (c.edx != 0) {
        c.xmm[2].f[0] = float(int32_t(R32(0x92BF40u)));
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx);
        W32(c.edx, c.xmm[0].u[0]);
    }
    if (c.esi != 0) {
        c.xmm[0].f[0] = float(int32_t(R32(0x92BF3Cu)));
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi);
        W32(c.esi, c.xmm[1].u[0]);
    }
    return Ret(c);
}

DECOMP_FUNC(002AB3F0) { decomp::SCR_AdjustFrom640_eng_small5(ctx); }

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

// the overlay in esi, the frame time on the stack; the tail call's thiscall pops the argument (as ret 4)
DECOMP_FUNC(0032DF90) {
    decomp::CL_UpdatePauseOverlay(ctx.esi, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// st(i) of the x87 stack
inline double& ST_a3_r10(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r10(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r10(c, 0));
    x87_pop(c);
}

// CL_EmptyUnused_2AB3A0 (002AB3A0)
void CL_EmptyUnused_2AB3A0(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB3D0 (002AB3D0)
void CL_EmptyUnused_2AB3D0(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB3E0 (002AB3E0)
void CL_EmptyUnused_2AB3E0(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB540 (002AB540)
void CL_EmptyUnused_2AB540(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(002AB3A0) { decomp::CL_EmptyUnused_2AB3A0(ctx); }

DECOMP_FUNC(002AB3D0) { decomp::CL_EmptyUnused_2AB3D0(ctx); }

DECOMP_FUNC(002AB3E0) { decomp::CL_EmptyUnused_2AB3E0(ctx); }

DECOMP_FUNC(002AB540) { decomp::CL_EmptyUnused_2AB540(ctx); }

// CL_SetGlobal92BDF4 (002AB350): eax stored at 0x92BDF4 (in: EAX)
void CL_SetGlobal92BDF4(X86Context& c) {
    W32(0x92BDF4u, c.eax);
    return Ret(c);
}

// CL_SetUIStarted (002AB3C0): the UI started flag (0x933EE4) set
void CL_SetUIStarted(X86Context& c) {
    W32(0x933EE4u, 0x1u);
    return Ret(c);
}

DECOMP_FUNC(002AB350) { decomp::CL_SetGlobal92BDF4(ctx); }

DECOMP_FUNC(002AB3C0) { decomp::CL_SetUIStarted(ctx); }
