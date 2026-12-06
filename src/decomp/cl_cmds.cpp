// The client's console commands and small setup pieces: key bindings cleared, button names translated, commands
// forwarded to the server, the URL command, the local connection reset, the controller config executed, the loading
// screen's subtitle timer and the client's skeleton for a model.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kCmdArgc = 0x00934248;   // the command's argument count
constexpr uint32_t kCmdArgv1 = 0x0092DF94;  // its first argument
constexpr uint32_t kCmdArgv3 = 0x0092DF9C;  // its third
constexpr uint32_t kEmpty = 0x0082DFEB;     // ""
constexpr uint32_t kBindings = 0x0093425C;  // the keys' binding strings (8 bytes a key)
constexpr uint32_t kZFree = 0x000428D0;
constexpr uint32_t kCopyString = 0x00299C80;  // CopyString(ebx string)
constexpr uint32_t kBindsChanged = 0x009403EC;  // the modified flags (bit 0: the bindings)

// a key's binding freed and set to "" (CopyString of ""), the bindings marked changed; eax the new string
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

}  // namespace decomp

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
