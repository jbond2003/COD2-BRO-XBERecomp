// The client's pause, loading screen and server command helpers, decompiled: pausing for the pause menu and dialogs,
// the loading screen's dots, a server command run.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cstring>

namespace decomp {
namespace {

constexpr uint32_t kCvarSet2 = 0x0029C030;  // Cvar_Set2(name, value, force)
constexpr uint32_t kClPaused = 0x0082CA00;  // "cl_paused"
constexpr uint32_t kOne = 0x0082E058;       // "1"
constexpr uint32_t kFrontEnd = 0x0095F8FC;  // the front end's manager
constexpr uint32_t kDeveloper = 0x0093FCD8;  // the developer cvar

uint32_t Vtable(uint32_t object) { return at<uint32_t>(object, 0); }

void SetPaused() { Call(kCvarSet2, {kClPaused, kOne, 1}); }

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
}  // namespace decomp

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
