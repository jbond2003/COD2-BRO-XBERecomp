// Small actor, path, sentient and Live/voice helpers in 0x200000-0x224FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/ai_live_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// AnimRef_Init (002028A0): the anim reference at EDI for a name (stack argument) plus ".anim": its zone string looked
// up, then its "ANIM" FX trigger entry; marked missing (+0x10) when there is none, else registered with 0x200450;
// returns EDI (ret 4) (in: EDI, ECX)
void AnimRef_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x108u;
    c.eax = R32(c.esp + 0x10Cu);
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, 0x988C58u);
    c.ebx = 0u;
    Push(c, 0xFEu);
    c.edx = c.esp + 0x10u;
    W32(c.edi + 0x8u, c.eax);
    Push(c, c.edx);
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    W32(c.edi, c.ebx);
    W32(c.edi + 0x4u, c.ebx);
    W32(c.edi + 0xCu, c.ebx);
    W8(c.edi + 0x10u, uint8_t((c.ebx & 0xFF)));
    W32(c.edi + 0x14u, c.ebx);
    W32(c.edi + 0x18u, c.ecx);
    W32(c.edi + 0x1Cu, 0xFFFFFFFFu);
    CallAt(c, 0x000442E0, 0x002028E5);
    c.eax = R32(c.esp + 0x18u);
    Push(c, 0x83CE94u);
    c.ecx = (c.eax & 0xFFFF);
    Push(c, 0xFEu);
    c.edx = c.esp + 0x20u;
    W16(c.esp + 0x126u, uint16_t((c.eax & 0xFFFF)));
    Push(c, c.edx);
    c.eax = c.esp + 0x2Cu;
    Push(c, c.eax);
    W32(c.esp + 0x28u, c.ecx);
    CallAt(c, 0x00044330, 0x00202911);
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x28u)));
    c.esp = c.esp + 0x20u;
    Push(c, c.ebx);
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));
    c.edx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    c.edx = R32(0x95F5A8u);
    W16(c.esp + 0x116u, uint16_t((c.ecx & 0xFFFF)));
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    c.eax = R32(0x95F638u);
    c.ecx = c.esp + 0x18u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edx = R32(c.eax + 0x34u);
    CallAt(c, 0x0002BF80, 0x00202949);
    c.esi = R32(c.esp + 0xCu);
    if (c.esi != c.ebx) {
        Push(c, 0x83846Cu);
        CallAt(c, 0x00023640, 0x0020295B);
        W32(c.edi + 0x14u, c.eax);
    }
    c.eax = R32(c.edi + 0x14u);
    c.esi = Pop(c);
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);
    if (ua == ub) {
        W8(c.edi + 0x10u, uint8_t(0x1u));
        c.eax = c.edi;
        c.esp = c.esp + 0x108u;
        return Ret(c, 0x4);
    }
    Push(c, c.edi);
    CallAt(c, 0x00200450, 0x0020297C);
    c.eax = c.edi;
    c.esp = c.esp + 0x108u;
    return Ret(c, 0x4);
}

// Path_GetNegotiationNodeInfo (00204E10): a negotiation node's script name hashed (no case) and inserted in the name
// map (in: EAX)
void Path_GetNegotiationNodeInfo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x386u)))));
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x1Cu));
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    c.eax = c.ecx + c.eax * 1 + 0x18u;
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00204E37;
    }
    c.esi = 0u;
    goto loc_00204E65;
loc_00204E37:
    c.edx = 0u;
    SetLow16(c.edx, (c.eax & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.ecx = (c.edx & 0xFFFF);
    c.edx = R32(0x95F4F4u);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) {
        c.esi = 0u;
        goto loc_00204E65;
    }
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    c.esi = c.eax;
loc_00204E65:
    c.eax = R32(c.esi + 0x40u);
    W32(c.ebp + 0x8u, c.eax);
    W32(c.ebp + 0xCu, 0x0u);
    c.eax = R32(c.esi + 0x3Cu);
    if (c.eax == 0) goto loc_00204EA9;
    c.edi = c.eax + 0x6u;
    if (c.edi == 0) goto loc_00204EA9;
    Push(c, c.ebx);
    Push(c, c.edi);
    CallAt(c, 0x002F5470, 0x00204E87);
    c.ebx = c.eax;
    Push(c, c.edi);
    Push(c, c.ebx);
    CallAt(c, 0x00300B30, 0x00204E90);
    c.edx = R32(c.esp + 0x24u);
    c.esp = c.esp + 0xCu;
    c.eax = c.ebx;
    c.ebx = Pop(c);
    W16(c.ebp + 0x4u, uint16_t((c.eax & 0xFFFF)));
    c.ecx = R32(c.esi + 0x50u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.edx, c.ecx);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
loc_00204EA9:
    c.edx = R32(c.esp + 0x14u);
    c.eax = 0u;
    W16(c.ebp + 0x4u, uint16_t((c.eax & 0xFFFF)));
    c.ecx = R32(c.esi + 0x50u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.edx, c.ecx);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}

// Actor_ReleaseTurret (00205C00): the actor leaves its turret: script notifies, the turret entity unlinked and linked
// back at its tag offset
void Actor_ReleaseTurret(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x136Cu);
    W8(c.edi + 0x297u, uint8_t(0x0u));
    W32(c.edi + 0x1A0u, 0x0u);
    c.eax = R32(0x97A864u);
    Push(c, c.eax);
    c.esi = c.edi;
    CallAt(c, 0x002B75C0, 0x00205C2B);
    c.ecx = R32(0x97A864u);
    c.esi = R32(c.ebp);
    Push(c, c.ecx);
    CallAt(c, 0x002B75C0, 0x00205C3A);
    c.ebp = R32(c.ebp);
    c.eax = R32(c.ebp + 0x3CCu);
    if (c.eax == 0) goto loc_00205CA0;
    if (R32(c.eax) != c.edi) goto loc_00205CA0;
    c.esi = R32(c.edi + 0x3CCu);
    if (c.esi == 0) {
        c.eax = c.ebp;
        CallAt(c, 0x002B7900, 0x00205C5C);
        c.edi = R32(c.edi + 0x24Cu);
        W8(c.edi + 0x3u, uint8_t(uint32_t(R8(c.edi + 0x3u)) & 0xFDu));
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.esi + 0x8u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x002F6320, 0x00205C77);
        c.esp = c.esp + 0x4u;
        goto loc_00205C81;
    }
    c.eax = 0x82DFEBu;
loc_00205C81:
    c.esi = R32(c.esi);
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ebp);
    c.eax = c.esi;
    CallAt(c, 0x002DF740, 0x00205C8E);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_00205CA0;
    Push(c, 0x0u);
    Push(c, c.ebp);
    CallAt(c, 0x002E3F10, 0x00205C9D);
    c.esp = c.esp + 0x8u;
loc_00205CA0:
    c.edi = R32(c.edi + 0x24Cu);
    W8(c.edi + 0x3u, uint8_t(uint32_t(R8(c.edi + 0x3u)) & 0xFDu));
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// Actor_Turret_Pain (00205F40): pain while on a turret: the actor leaves it when it is using one (in: EDX, ECX)
void Actor_Turret_Pain(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ebp = c.edx;
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x244u);
    ua = c.edi;
    c.esi = c.ecx;
    if (ua == 0) goto loc_00205FC5;
    Push(c, c.ebx);
    c.ebx = R32(c.esi + 0x4u);
    if (R32(c.ebx + 0x30u) == 0x1u) goto loc_00205FC4;
    CallAt(c, 0x001FE0C0, 0x00205F63);
    if (c.eax == 0) goto loc_00205FC4;
    c.ecx = R32(c.edi + 0x4u);
    c.eax = 0u;
    W32(c.esp + 0x10u, c.eax);
    W32(c.esp + 0x1Cu, c.eax);
    W32(c.esp + 0x20u, c.eax);
    c.eax = R32(c.ebx + 0x4u);
    W32(c.esp + 0x14u, 0x2u);
    W32(c.esp + 0x18u, 0x1u);
    if (c.ecx != R32(c.esp + c.eax * 4 + 0x10u)) goto loc_00205FC4;
    c.edx = R32(c.esi + 0x136Cu);
    c.ecx = R32(c.edx + 0x24Cu);
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2u)));
    if (((c.eax & 0xFF) & 0x10u) != 0) {
        CallAt(c, 0x00205EF0, 0x00205FAA);
        c.ebx = Pop(c);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x14u;
        return Ret(c, 0x14);
    }
    c.eax = c.eax | 0x10u;
    W16(c.ecx + 0x2u, uint16_t((c.eax & 0xFFFF)));
    c.eax = R32(c.ebp + 0x244u);
    W32(c.ecx + 0x4Cu, c.eax);
loc_00205FC4:
    c.ebx = Pop(c);
loc_00205FC5:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c, 0x14);
}

// Actor_GetMuzzleInfo (00206080): the actor's weapon muzzle tag ("tag_flash") looked up in its DObj and its world
// matrix read (in: EDI)
void Actor_GetMuzzleInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x1CCu);
    c.ecx = R32(0x98540Cu);
    c.esp = c.esp - 0x40u;
    ua = c.eax; ub = c.ecx;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x4Cu);
    if (ua != ub) {
        if ((uint32_t(R8(0x98EBACu)) & 0x1u) == 0) {
            c.eax = R32(0x98EBACu);
            c.eax = c.eax | 0x1u;
            c.edx = 0x8389C0u;
            W32(0x98EBACu, c.eax);
            CallAt(c, 0x00292FE0, 0x002060BD);
            W32(0x98EBA8u, c.eax);
        }
        c.ebx = R32(c.edi);
        c.eax = R32(c.ebx + 0x22Cu);
        if (c.eax == 0) goto loc_002061A0;
        Push(c, c.esi);
        c.esi = R32(0x98EBA8u);
        CallAt(c, 0x0023AEA0, 0x002060DE);
        ua = c.eax;
        c.esi = Pop(c);
        if (int32_t(ua) < 0) goto loc_002061A0;
        c.ecx = c.esp + 0x8u;
        Push(c, c.ecx);
        Push(c, c.eax);
        Push(c, c.ebx);
        CallAt(c, 0x002E3780, 0x002060F3);
        c.edx = R32(0x98540Cu);
        LoadSS(c, 0, R32(c.esp + 0x44u));
        W32(c.edi + 0x1D0u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x48u));
        W32(c.edi + 0x1D4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x4Cu));
        W32(c.edi + 0x1D8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x14u));
        W32(c.edi + 0x1DCu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x18u));
        W32(c.edi + 0x1E0u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x1Cu));
        c.esp = c.esp + 0xCu;
        W32(c.edi + 0x1CCu, c.edx);
        W32(c.edi + 0x1E4u, c.xmm[0].u[0]);
    }
    c.eax = R32(c.edi + 0x1D0u);
    W32(c.ebp, c.eax);
    c.ecx = R32(c.edi + 0x1D4u);
    c.eax = R32(c.esp + 0x50u);
    ua = c.eax;
    W32(c.ebp + 0x4u, c.ecx);
    c.edx = R32(c.edi + 0x1D8u);
    W32(c.ebp + 0x8u, c.edx);
    if (ua != 0) {
        c.ecx = R32(c.edi + 0x1DCu);
        W32(c.eax, c.ecx);
        c.edx = R32(c.edi + 0x1E0u);
        W32(c.eax + 0x4u, c.edx);
        c.ecx = R32(c.edi + 0x1E4u);
        W32(c.eax + 0x8u, c.ecx);
    }
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c, 0x8);
loc_002061A0:
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c, 0x8);
}

// Actor_RefreshEyeOrigin (002061B0): the actor's eye tag world position and its 2D look direction, refreshed once a
// frame (in: EDI)
void Actor_RefreshEyeOrigin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x98540Cu);
    c.ecx = R32(c.edi + 0x1B0u);
    c.esp = c.esp - 0x40u;
    if (c.ecx == c.eax) goto loc_002062F9;
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    W32(c.edi + 0x1B0u, c.eax);
    c.eax = R32(c.ebx + 0x22Cu);
    ua = c.eax;
    c.ecx = 0x1u;
    if (ua == 0) goto loc_002061EA;
    if ((uint32_t(R8(c.eax + 0x9Cu)) & (c.ecx & 0xFF)) != 0) goto loc_002061EA;
    SetLow8(c.eax, (c.ecx & 0xFF));
    goto loc_002061EC;
loc_002061EA:
    SetLow8(c.eax, 0u);
loc_002061EC:
    Push(c, c.esi);
    c.esi = (c.eax & 0xFF);
    if ((uint32_t(R8(0x98EBB4u)) & (c.ecx & 0xFF)) == 0) {
        c.eax = R32(0x98EBB4u);
        c.eax = c.eax | c.ecx;
        c.edx = 0x83D3E8u;
        W32(0x98EBB4u, c.eax);
        CallAt(c, 0x00292FE0, 0x0020620E);
        W32(0x98EBB0u, c.eax);
    }
    if (c.esi == 0) goto loc_002062A1;
    c.eax = R32(c.ebx + 0x22Cu);
    if (c.eax == 0) goto loc_002062A1;
    c.esi = R32(0x98EBB0u);
    CallAt(c, 0x0023AEA0, 0x00206230);
    if (int32_t(c.eax) < 0) goto loc_002062A1;
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.ebx);
    CallAt(c, 0x002E3780, 0x00206240);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    W32(c.edi + 0x1B4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x48u));
    W32(c.edi + 0x1B8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4Cu));
    W32(c.edi + 0x1BCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    c.esi = c.edi + 0x1C0u;
    W32(c.esi, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x28u));
    c.esp = c.esp + 0xCu;
    W32(c.edi + 0x1C4u, c.xmm[0].u[0]);
    CallAt(c, 0x00297700, 0x00206290);
    c.xmm[0] = X86Xmm{};
    c.esi = Pop(c);
    W32(c.edi + 0x1C8u, c.xmm[0].u[0]);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c);
loc_002062A1:
    c.eax = R32(c.edi);
    c.edx = R32(c.eax + 0x140u);
    W32(c.edi + 0x1B4u, c.edx);
    c.ecx = R32(c.eax + 0x144u);
    c.edx = R32(c.edi + 0x108u);
    W32(c.edi + 0x1B8u, c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    c.eax = R32(c.edi + 0x10Cu);
    c.ecx = R32(c.edi + 0x110u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x830C1Cu);
    c.esi = Pop(c);
    W32(c.edi + 0x1BCu, c.xmm[0].u[0]);
    W32(c.edi + 0x1C0u, c.edx);
    W32(c.edi + 0x1C4u, c.eax);
    W32(c.edi + 0x1C8u, c.ecx);
    c.ebx = Pop(c);
loc_002062F9:
    c.esp = c.esp + 0x40u;
    return Ret(c);
}

// Sentient_EyeOrigin (002066E0): a sentient's eye position: the actor's refreshed eye tag, or the player's view
// origin plus lean (in: ECX, EAX)
void Sentient_EyeOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    c.esi = c.ecx;
    c.ecx = R32(c.eax);
    c.edx = R32(c.ecx + 0x22Cu);
    ua = c.edx;
    Push(c, c.edi);
    if (ua == 0) goto loc_002066FD;
    if ((uint32_t(R8(c.edx + 0x9Cu)) & 0x1u) != 0) goto loc_002066FD;
    SetLow8(c.edx, 0x1u);
    goto loc_002066FF;
loc_002066FD:
    SetLow8(c.edx, 0u);
loc_002066FF:
    c.edi = R32(c.ecx + 0x240u);
    if (c.edi == 0) goto loc_0020672F;
    if ((c.edx & 0xFF) == 0) goto loc_0020672F;
    CallAt(c, 0x002061B0, 0x00206712);
    c.eax = R32(c.edi + 0x1B4u);
    W32(c.esi, c.eax);
    c.ecx = R32(c.edi + 0x1B8u);
    W32(c.esi + 0x4u, c.ecx);
    c.edx = R32(c.edi + 0x1BCu);
    c.edi = Pop(c);
    W32(c.esi + 0x8u, c.edx);
    c.esi = Pop(c);
    return Ret(c);
loc_0020672F:
    c.ecx = R32(c.ecx + 0x140u);
    W32(c.esi, c.ecx);
    c.edx = R32(c.eax);
    c.ecx = R32(c.edx + 0x144u);
    W32(c.esi + 0x4u, c.ecx);
    c.edx = R32(c.eax);
    LoadSS(c, 0, R32(c.edx + 0x148u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax);
    c.ecx = R32(c.ecx + 0x23Cu);
    if (c.ecx != 0) {
        LoadSS(c, 1, R32(c.ecx + 0xACu));
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
        W32(c.esi + 0x8u, c.xmm[1].u[0]);
        c.eax = R32(c.eax);
        c.eax = R32(c.eax + 0x23Cu);
        c.edx = R32(c.eax + 0xA0u);
        LoadSS(c, 1, R32(c.eax + 0x4Cu));
        Push(c, 0x41A00000u);
        Push(c, 0x41800000u);
        Push(c, c.edx);
        CallAt(c, 0x002D9CC0, 0x00206791);
        c.esp = c.esp + 0xCu;
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x830C1Cu);
    c.edi = Pop(c);
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_GetWeaponFireOrigin (002076E0): where the actor's shots start: the muzzle, or the eye when the muzzle is not
// known (in: EAX, ESI)
void Actor_GetWeaponFireOrigin(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x108u);
    W32(c.esi, c.eax);
    c.ecx = R32(c.edi + 0x10Cu);
    W32(c.esi + 0x4u, c.ecx);
    c.edx = R32(c.edi + 0x110u);
    W32(c.esi + 0x8u, c.edx);
    c.eax = R32(c.edi + 0x114u);
    W32(c.esi + 0xCu, c.eax);
    c.ecx = R32(c.edi + 0x118u);
    W32(c.esi + 0x10u, c.ecx);
    c.edx = R32(c.edi + 0x11Cu);
    W32(c.esi + 0x14u, c.edx);
    c.eax = R32(c.edi + 0x120u);
    W32(c.esi + 0x18u, c.eax);
    c.ecx = R32(c.edi + 0x124u);
    c.ebp = c.esi + 0x30u;
    W32(c.esi + 0x1Cu, c.ecx);
    c.edx = R32(c.edi + 0x128u);
    Push(c, c.ebp);
    c.ebx = c.esi + 0x24u;
    Push(c, c.ebx);
    W32(c.esi + 0x20u, c.edx);
    CallAt(c, 0x00206080, 0x00207742);
    if (c.eax == 0) {
        CallAt(c, 0x002061B0, 0x0020774B);
        c.eax = R32(c.edi + 0x1B4u);
        W32(c.ebx, c.eax);
        c.ecx = R32(c.edi + 0x1B8u);
        W32(c.ebx + 0x4u, c.ecx);
        c.edx = R32(c.edi + 0x1BCu);
        W32(c.ebx + 0x8u, c.edx);
        c.eax = R32(c.esi);
        c.ecx = R32(c.esi + 0x4u);
        c.edx = R32(c.esi + 0x8u);
        W32(c.ebp, c.eax);
        W32(c.esi + 0x34u, c.ecx);
        W32(c.esi + 0x38u, c.edx);
    }
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Player_RecordEyeHistory (00207C60): the player's eye position written into its ring of recent positions (one per
// frame)
void Player_RecordEyeHistory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x98540Cu);
    c.edx = R32(0x95F424u);
    c.ecx = c.eax;
    c.ecx = c.ecx - c.edx;
    c.edx = R32(0x94D584u);
    c.esp = c.esp - 0xCu;
    if (int32_t(c.ecx) <= int32_t(c.edx)) goto loc_00207D32;
    c.edx = R32(0x95F428u);
    c.edx = c.edx + 1u;
    c.edx = c.edx & 0x80000001u;
    ua = c.edx;
    W32(0x95F424u, c.eax);
    if (int32_t(ua) < 0) {
        c.edx = c.edx - 1u;
        c.edx = c.edx | 0xFFFFFFFEu;
        c.edx = c.edx + 1u;
    }
    c.eax = R32(c.esp + 0x10u);
    W32(0x95F428u, c.edx);
    c.ecx = R32(c.eax + 0x7Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00207CCD;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_00207CCD;
    c.edx = R32(c.eax * 8 + 0x97A968u);
loc_00207CCD:
    c.eax = R32(c.edx + 0x244u);
    c.ecx = c.esp;
    CallAt(c, 0x002066E0, 0x00207CDB);
    c.eax = R32(0x95F428u);
    LoadSS(c, 0, R32(c.esp));
    c.ecx = c.eax + c.eax * 2;
    W32(c.ecx * 4 + 0x95F42Cu, c.xmm[0].u[0]);
    c.eax = R32(0x95F428u);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.ecx = R32(0x98540Cu);
    c.edx = c.eax + c.eax * 2;
    W32(c.edx * 4 + 0x95F430u, c.xmm[0].u[0]);
    c.eax = R32(0x95F428u);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    c.eax = c.eax + c.eax * 2;
    W32(c.eax * 4 + 0x95F434u, c.xmm[0].u[0]);
    c.edx = R32(0x95F428u);
    W32(c.edx * 4 + 0x95F444u, c.ecx);
loc_00207D32:
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Actor_Grenade_AttachToTag (00209070): the grenade the actor holds attached to its hand tag, placed at the tag's
// world matrix (in: EDI)
void Actor_Grenade_AttachToTag(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x1310u);
    c.ecx = uint32_t(R8(c.eax + 0x3u));
    c.edx = R32(0x95F4D8u);
    c.eax = R32(c.edx + c.ecx * 4);
    c.ecx = R32(c.eax + 0x57Cu);
    c.edx = R32(c.edi);
    c.esp = c.esp - 0x40u;
    Push(c, 0x831E14u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002E9230, 0x0020909A);
    SetLow8(c.ecx, uint32_t(R8(0x98EEE4u)));
    c.eax = 0x1u;
    c.esp = c.esp + 0xCu;
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {
        c.ecx = R32(0x98EEE4u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x831E14u;
        W32(0x98EEE4u, c.ecx);
        CallAt(c, 0x00292FE0, 0x002090C4);
        W32(0x98EEE0u, c.eax);
    }
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    c.eax = R32(c.ebx + 0x22Cu);
    if (c.eax == 0) goto loc_002090F6;
    Push(c, c.esi);
    c.esi = R32(0x98EEE0u);
    CallAt(c, 0x0023AEA0, 0x002090E2);
    ua = c.eax;
    c.esi = Pop(c);
    if (int32_t(ua) < 0) goto loc_002090F6;
    c.ecx = c.esp + 0x4u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.ebx);
    CallAt(c, 0x002E3780, 0x002090F3);
    c.esp = c.esp + 0xCu;
loc_002090F6:
    c.edx = R32(c.edi + 0x1310u);
    LoadSS(c, 0, R32(c.esp + 0x34u));
    W32(c.edx + 0x140u, c.xmm[0].u[0]);
    c.eax = R32(c.edi + 0x1310u);
    LoadSS(c, 1, R32(c.esp + 0x38u));
    LoadSS(c, 2, R32(c.esp + 0x3Cu));
    W32(c.eax + 0x144u, c.xmm[1].u[0]);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x148u, c.xmm[2].u[0]);
    c.edx = R32(c.edi + 0x1310u);
    W32(c.edx + 0x20u, c.xmm[0].u[0]);
    c.eax = R32(c.edi + 0x1310u);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x24u, c.xmm[1].u[0]);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x28u, c.xmm[2].u[0]);
    c.edx = R32(c.edi + 0x1310u);
    W32(c.edx + 0x34u, c.xmm[0].u[0]);
    c.eax = R32(c.edi + 0x1310u);
    W32(c.eax + 0x30u, c.xmm[0].u[0]);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x2Cu, c.xmm[0].u[0]);
    c.edx = R32(c.edi + 0x1310u);
    c.eax = R32(0x98540Cu);
    W32(c.edx + 0x18u, c.eax);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x14u, 0x5u);
    c.eax = R32(c.edi + 0x1310u);
    W32(c.eax + 0xD4u, R32(c.eax + 0xD4u) & 0xFFFFFFFEu);
    c.edx = R32(c.edi + 0x1310u);
    W32(c.edx + 0x378u, 0x0u);
    c.eax = R32(c.edi + 0x1310u);
    W32(c.eax + 0x2C8u, c.xmm[0].u[0]);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x2C4u, c.xmm[0].u[0]);
    c.edx = R32(c.edi + 0x1310u);
    W32(c.edx + 0x2C0u, c.xmm[0].u[0]);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c);
}

// Path_RouteBetween (0020C8B0): a path between two points: the nearest path node to each, then the A* search between
// them (in: EBX)
void Path_RouteBetween(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x214u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x20u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    c.esi = c.ebx;
    CallAt(c, 0x002EA820, 0x0020C8E6);
    c.edi = c.eax;
    c.esp = c.esp + 0x18u;
    if (c.edi != 0) {
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        Push(c, 0x0u);
        Push(c, 0x0u);
        Push(c, 0x0u);
        c.eax = c.esp + 0x20u;
        Push(c, 0x43400000u);
        Push(c, c.eax);
        c.eax = 0xFFFFFFFEu;
        c.ecx = 0x40u;
        c.esi = c.ebp;
        CallAt(c, 0x002EA820, 0x0020C915);
        c.esp = c.esp + 0x18u;
        if (c.eax != 0) goto loc_0020C92A;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x10);
loc_0020C92A:
    c.edx = R32(c.esp + 0x220u);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x218u);
    Push(c, c.edx);
    Push(c, 0x1u);
    Push(c, c.ebx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x22Cu);
    Push(c, c.ebp);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp + 0x2Cu, c.edi);
    CallAt(c, 0x001FDA90, 0x0020C955);
    c.esp = c.esp + 0x20u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x10);
}

// Sentient_SetGoalEntity (00210C00): the goal entity set: path trimmed, goal node cleared, the goal taken from the
// entity
void Sentient_SetGoalEntity(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (c.ebx == R32(c.ebp + 0x8u)) goto loc_00210CD3;
    c.eax = R32(c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x240u);
    if (c.edi != 0) {
        c.ebx = R32(c.edi);
        c.esi = c.edi + 0x3C0u;
        c.ebx = c.ebx + 0x140u;
        CallAt(c, 0x001FEE70, 0x00210C35);
        c.ebx = R32(c.esp + 0x18u);
        c.eax = 0u;
        W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));
        W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));
        W32(c.edi + 0x7C4u, c.eax);
    }
    c.ecx = R32(c.ebp);
    c.esi = R32(c.ecx + 0x240u);
    if (c.esi == 0) goto loc_00210CB4;
    c.ecx = c.esi + 0x834u;
    W32(c.ecx, 0x0u);
    c.eax = R32(c.ebx + 0x244u);
    if (c.eax == 0) goto loc_00210CB4;
    c.eax = c.eax - R32(0x985378u);
    c.edx = c.eax;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    c.eax = c.edx + c.esi * 1 + 0x850u;
    c.edx = R32(c.eax);
    W32(c.ecx, c.edx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.ecx + 0x4u, c.edx);
    c.edx = R32(c.eax + 0x8u);
    W32(c.ecx + 0x8u, c.edx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.ecx + 0xCu, c.edx);
    c.eax = R32(c.eax + 0x10u);
    W32(c.ecx + 0x10u, c.eax);
loc_00210CB4:
    W16(c.esp + 0x18u, uint16_t(0x0u));
    c.ecx = R32(c.esp + 0x18u);
    W32(c.ebp + 0x8u, c.ebx);
    Push(c, c.ecx);
    c.ebx = c.ebp;
    CallAt(c, 0x00200A00, 0x00210CCA);
    c.eax = c.ebp;
    CallAt(c, 0x00210AC0, 0x00210CD1);
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_00210CD3:
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// ActorMove_Air (00211460): an actor's move in the air: step-slide moves under gravity
void ActorMove_Air(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(0x98A4E8u);
    if (c.eax == 0) goto loc_0021159C;
    LoadSS(c, 3, R32(0x98A508u));
    fa = c.xmm[3].f[0]; fb = F(0x83ED28u);
    c.eax = R32(0x95F450u);
    if (!(fa >= fb)) goto loc_0021150D;
    LoadSS(c, 1, R32(c.eax + 0x10u));
    LoadSS(c, 0, R32(c.eax + 0x14u));
    LoadSS(c, 2, R32(c.eax + 0x18u));
    c.xmm[4] = c.xmm[1];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[0] = c.xmm[2];
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    if (!(c.xmm[4].f[0] >= c.xmm[0].f[0])) goto loc_0021150D;
    LoadSS(c, 0, R32(c.eax + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A500u);
    c.xmm[1] = X86Xmm{};
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A504u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    W32(c.eax + 0x18u, c.xmm[1].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A508u);
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A508u);
    Push(c, 0x1u);
    W32(c.eax + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x0020ED10, 0x00211509);
    c.esp = c.esp + 0x4u;
    return Ret(c);
loc_0021150D:
    LoadSS(c, 0, R32(c.eax + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A504u);
    LoadSS(c, 1, R32(c.eax + 0x18u));
    LoadSS(c, 2, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x98A500u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.xmm[2] = X86Xmm{};
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1BCu);
        goto loc_00211556;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1B8u);
loc_00211556:
    LoadSS(c, 2, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.eax + 0x10u, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(0x98A504u));
    LoadSS(c, 2, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.eax + 0x14u, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(0x98A508u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.eax + 0x18u, c.xmm[0].u[0]);
loc_0021159C:
    Push(c, 0x1u);
    CallAt(c, 0x0020ED10, 0x002115A3);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// Actor_NoticeGrenade (00213E00): the actor notices a grenade: a random reaction delay, the "grenade danger" notify,
// the landing spot updated, and whether it is safe from it (in: EAX, EBX)
void Actor_NoticeGrenade(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.ebx + 0x1310u);
    if (c.eax != 0) goto loc_00213EEB;
    CallAt(c, 0x001EFCC0, 0x00213E19);
    LoadSS(c, 1, R32(c.ebx + 0x130Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F258u);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_00213EEB;
    W32(c.ebx + 0x1310u, c.esi);
    c.ecx = R32(c.esi + 0x2B0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00213E9E;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_00213E9E;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_00213E9E;
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x244u);
    if (c.edi == 0) goto loc_00213E9D;
    c.eax = R32(c.ebx + 0x4u);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.ecx);
    CallAt(c, 0x000123D0, 0x00213E80);
    c.ecx = R32(c.edi + 0x4u);
    c.esp = c.esp + 0x4u;
    if (c.ecx != c.eax) goto loc_00213E9D;
    c.edx = R32(0x97A6F8u);
    c.edi = R32(c.ebx);
    Push(c, c.edx);
    c.eax = c.esi;
    CallAt(c, 0x0024F570, 0x00213E9A);
    c.esp = c.esp + 0x4u;
loc_00213E9D:
    c.edi = Pop(c);
loc_00213E9E:
    CallAt(c, 0x002128A0, 0x00213EA3);
    c.eax = R32(c.ebx + 0x4u);
    c.eax = R32(c.eax);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    c.ecx = c.esp + 0x4u;
    c.edx = c.ebx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    CallAt(c, 0x0020C9C0, 0x00213EDD);
    if (c.eax == 0) goto loc_00213EEB;
    W32(c.ebx + 0x1310u, 0x0u);
loc_00213EEB:
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Actor_Death_Cleanup (00214BD0): the actor's death: point event sent, grenade dropped to its tag, relinked, its
// sentient dissociated and path cleared
void Actor_Death_Cleanup(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    c.ecx = R32(c.ebp + 0x4u);
    c.edx = R32(c.ecx);
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    Push(c, c.edi);
    c.eax = c.edx + 0x140u;
    Push(c, c.eax);
    c.eax = 0x1u;
    c.eax = c.eax << (c.ecx & 31);
    Push(c, 0x6u);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x00214BF9);
    c.eax = R32(c.ebp + 0x1310u);
    if (c.eax == c.edi) goto loc_00214C37;
    c.ecx = R32(c.eax + 0x378u);
    if (c.ecx != R32(c.ebp)) goto loc_00214C37;
    if ((uint32_t(R8(c.eax + 0xD4u)) & 0x1u) != 0) {
        c.edi = c.ebp;
        CallAt(c, 0x00209070, 0x00214C1E);
        c.edi = R32(c.ebp + 0x1310u);
        CallAt(c, 0x002D7FE0, 0x00214C29);
        c.edi = 0u;
    }
    c.edx = R32(c.ebp + 0x1310u);
    W32(c.edx + 0x378u, c.edi);
loc_00214C37:
    c.eax = R32(c.ebp + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x00200B50, 0x00214C40);
    c.ebx = R32(c.ebp);
    c.esp = c.esp + 0x4u;
    c.esi = c.ebp + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    CallAt(c, 0x001FEE70, 0x00214C57);
    W16(c.esi + 0x380u, uint16_t((c.edi & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.edi & 0xFFFF)));
    W32(c.ebp + 0x7C4u, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Sentient_SetEnemy (002184F0): the sentient's enemy set: point events to the old and new enemy and to itself (in:
// EDX, ECX)
void Sentient_SetEnemy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    ua = c.ebx;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.edx;
    c.esi = c.ecx;
    if (ua == 0) goto loc_00218532;
    c.eax = R32(c.esi + 0x40u);
    if (c.eax == 0) goto loc_00218532;
    if (int32_t(R32(0x98540Cu)) < int32_t(c.eax)) goto loc_00218532;
    c.edx = R32(c.esi);
    c.ecx = R32(c.esi + 0x4u);
    Push(c, 0x0u);
    c.eax = c.edx + 0x140u;
    Push(c, c.eax);
    c.eax = 0x1u;
    c.eax = c.eax << (c.ecx & 31);
    Push(c, 0x4u);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x0021852B);
    W32(c.esi + 0x40u, 0x0u);
loc_00218532:
    c.eax = R32(c.esi + 0x3Cu);
    if (c.eax == c.edi) goto loc_002185AE;
    if (c.ebx == 0) goto loc_00218558;
    c.ecx = R32(c.esi + 0x40u);
    if (c.ecx == 0) goto loc_00218558;
    if (c.eax == 0) goto loc_00218558;
    Push(c, 0x4u);
    c.ecx = c.esi;
    CallAt(c, 0x00214BA0, 0x00218551);
    W32(c.esi + 0x40u, 0x0u);
loc_00218558:
    c.eax = R32(c.esi + 0x3Cu);
    if (c.eax != 0) {
        W16(c.eax + 0x44u, uint16_t(uint32_t(R16(c.eax + 0x44u)) - 1u));
    }
    if (c.edi != 0) {
        W16(c.edi + 0x44u, uint16_t(uint32_t(R16(c.edi + 0x44u)) + 1u));
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x3E8u;
        W32(c.esi + 0x40u, c.ecx);
        goto loc_00218583;
    }
    W32(c.esi + 0x40u, 0x0u);
loc_00218583:
    ua = R32(c.esi + 0x4u); ub = 0x2u;
    W32(c.esi + 0x3Cu, c.edi);
    if (ua != ub) goto loc_002185AE;
    c.edx = R32(c.esi);
    c.eax = R32(c.edx + 0x240u);
    if (c.eax == 0) goto loc_002185AE;
    c.ecx = R32(0x98540Cu);
    c.edx = R32(c.eax + 0x34u);
    c.ecx = c.ecx + 0x1F4u;
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_002185AE;
    W32(c.eax + 0x34u, c.ecx);
loc_002185AE:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Path_RouteFromNodeSearch (00218A40): (EAX origin, ECX path): nearest path node to the origin, a check of it
// (0x2BE70), then the node search 0x216390 from it; 0 when there is no node (ret 0x28) (in: EAX, ECX)
void Path_RouteFromNodeSearch(X86Context& c) {
    c.esp = c.esp - 0x224u;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x24Cu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x24Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0x30u;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.esi = c.ecx;
    Push(c, c.edi);
    c.ecx = c.esp + 0x44u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218A7D);
    c.esp = c.esp + 0x18u;
    if (c.eax != 0) {
        W32(c.esp + 0x10u, c.eax);
        c.eax = R32(c.esp + 0x248u);
        LoadSS(c, 0, R32(c.eax));
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x4u));
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x24Cu));
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x250u));
        W32(c.esp + 0x28u, c.edi);
        c.edi = R32(c.esp + 0x240u);
        c.eax = c.esp + 0x10u;
        W32(c.esp + 0x20u, c.xmm[0].u[0]);
        W32(c.esp + 0x24u, c.ebx);
        W32(c.esp + 0x2Cu, c.ebp);
        CallAt(c, 0x0002BE70, 0x00218ADE);
        if ((c.eax & 0xFF) == 0) goto loc_00218AF1;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x224u;
    return Ret(c, 0x28);
loc_00218AF1:
    c.eax = R32(c.esp + 0x25Cu);
    c.ecx = R32(c.esp + 0x244u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x240u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x240u);
    Push(c, 0x1u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00216390, 0x00218B1F);
    c.esp = c.esp + 0x20u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x224u;
    return Ret(c, 0x28);
}

// Path_RouteNearPoint (00218B30): (EAX path, EDI point): nearest path node to the start, then the search 0x216770
// towards the point (ret 0x1C) (in: EAX)
void Path_RouteNearPoint(X86Context& c) {
    c.esp = c.esp - 0x218u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x2Cu;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218B5D);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0x218u;
        return Ret(c, 0x1C);
    }
    c.ecx = R32(c.esp + 0x228u);
    LoadSS(c, 0, R32(c.edi));
    W32(c.esp + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x238u);
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x230u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x22Cu);
    Push(c, 0x1u);
    Push(c, c.esi);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x234u);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x4u));
    Push(c, c.edx);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x248u));
    Push(c, c.eax);
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x250u));
    Push(c, c.ecx);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    CallAt(c, 0x00216770, 0x00218BDA);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x218u;
    return Ret(c, 0x1C);
}

// Path_RouteAwayInsidePlanes (00218BF0): a path away from a point that stays inside the boundary planes (in: EAX)
void Path_RouteAwayInsidePlanes(X86Context& c) {
    c.ecx = R32(c.esp + 0x1Cu);
    c.esp = c.esp - 0x228u;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x250u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x250u);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x30u;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.ecx);
    c.edx = c.esp + 0x44u;
    Push(c, 0x43400000u);
    Push(c, c.edx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218C2E);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x228u;
        return Ret(c, 0x28);
    }
    c.ecx = R32(c.esp + 0x250u);
    LoadSS(c, 0, R32(c.esp + 0x24Cu));
    W32(c.esp + 0x28u, c.ecx);
    c.ecx = R32(c.esp + 0x25Cu);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x244u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x240u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi));
    Push(c, 0x0u);
    Push(c, c.edx);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x4u));
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x250u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x8u));
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x258u));
    Push(c, c.esi);
    Push(c, c.eax);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x264u));
    Push(c, c.ecx);
    W32(c.esp + 0x40u, c.xmm[0].u[0]);
    W32(c.esp + 0x44u, c.ebx);
    W32(c.esp + 0x4Cu, c.ebp);
    CallAt(c, 0x00216AE0, 0x00218CCF);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x228u;
    return Ret(c, 0x28);
}

// Path_RouteAway (00218CE0): a path away from a point (in: EAX)
void Path_RouteAway(X86Context& c) {
    c.esp = c.esp - 0x21Cu;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x30u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218D0D);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0x21Cu;
        return Ret(c, 0x1C);
    }
    c.ecx = R32(c.esp + 0x23Cu);
    LoadSS(c, 0, R32(c.esp + 0x238u));
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x230u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x22Cu);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi));
    Push(c, 0x0u);
    Push(c, c.edx);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x4u));
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x23Cu);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x8u));
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x244u));
    Push(c, c.esi);
    Push(c, c.eax);
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x250u));
    Push(c, c.ecx);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);
    CallAt(c, 0x00216F10, 0x00218D99);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x21Cu;
    return Ret(c, 0x1C);
}

// Path_RouteNearPointInsidePlanes (00218DB0): a path to near a point that stays inside the boundary planes (in: EAX,
// EDI, EBX)
void Path_RouteNearPointInsidePlanes(X86Context& c) {
    c.esp = c.esp - 0x214u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x22Cu);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ecx = c.esp + 0x2Cu;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218DE2);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x214u;
        return Ret(c, 0x18);
    }
    c.ecx = R32(c.esp + 0x234u);
    LoadSS(c, 0, R32(c.esp + 0x22Cu));
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x22Cu);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x228u);
    Push(c, 0x0u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x238u);
    Push(c, c.esi);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
    W32(c.esp + 0x2Cu, c.edi);
    W32(c.esp + 0x30u, c.ebp);
    W32(c.esp + 0x34u, c.ebx);
    CallAt(c, 0x002172E0, 0x00218E3D);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x214u;
    return Ret(c, 0x18);
}

// Path_RouteAwayFromGrenadeInsidePlanes (00218FA0): a path away from a grenade that stays inside the boundary planes
// (in: EAX, EBX, ECX)
void Path_RouteAwayFromGrenadeInsidePlanes(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x21Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.edi);
    c.esi = c.ecx;
    Push(c, c.ebp);
    c.ecx = c.esp + 0x20u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218FD5);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x18);
    }
    c.edx = R32(c.esp + 0x228u);
    c.ecx = R32(c.esp + 0x220u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x21Cu);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x224u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x234u);
    c.edx = c.ebx;
    c.ecx = c.ebp;
    CallAt(c, 0x00218EE0, 0x0021901A);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x18);
}

// Path_SearchAwayFromGrenade (00219030): the A* search away from a grenade, and the path built from the nodes it
// found (in: EAX, ESI, EDI, EBX)
void Path_SearchAwayFromGrenade(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    LoadSS(c, 0, R32(0x83EB34u));
    c.ecx = R32(c.esp + 0x20u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x2Cu);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    Push(c, c.ebp);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.edi);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    Push(c, c.esi);
    c.xmm[1] = c.xmm[0];
    Push(c, c.ecx);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    Push(c, c.ebx);
    W32(c.esp + 0x3Cu, 0x0u);
    W32(c.esp + 0x34u, c.xmm[2].u[0]);
    CallAt(c, 0x00217E00, 0x002190BC);
    c.esp = c.esp + 0x20u;
    if (c.eax == 0) {
        c.eax = R32(c.esp + 0x1Cu);
        if (c.eax == c.edi) {
            c.eax = 0u;
            c.ebp = Pop(c);
            c.esp = c.esp + 0x1Cu;
            return Ret(c, 0xC);
        }
        if (c.ebx != 0) goto loc_002190E4;
    }
    c.eax = 0x1u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0xC);
loc_002190E4:
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ebp);
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, 0x0u);
    Push(c, c.esi);
    c.ecx = c.ebx;
    CallAt(c, 0x002144F0, 0x002190F7);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0xC);
}

// Path_RouteInsidePlanes (00219230): a path between two points that stays inside the boundary planes (in: EAX, EBX,
// ECX)
void Path_RouteInsidePlanes(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x21Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, c.ebx);
    c.esi = c.ecx;
    Push(c, c.ebp);
    c.ecx = c.esp + 0x20u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00219265);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x18);
    }
    c.edx = R32(c.esp + 0x228u);
    c.ecx = R32(c.esp + 0x220u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x220u);
    Push(c, c.esi);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x224u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x224u);
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edx = c.edi;
    c.esi = c.ebx;
    c.ecx = c.ebp;
    c.edi = c.eax;
    CallAt(c, 0x00219180, 0x002192AE);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x18);
}

// Actor_FindPathAwayFromGrenade (002198F0): the actor's path away from a grenade, inside its boundary planes when it
// has them (in: EDI)
void Actor_FindPathAwayFromGrenade(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ebp = c.edi + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    c.esi = c.ebp;
    CallAt(c, 0x001FEE70, 0x0021990B);
    c.eax = R32(c.esp + 0x48u);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    W16(c.ebp + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.ebp + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    W32(c.edi + 0x7C4u, c.ebx);
    if (ua == ub) goto loc_0021996E;
    c.esi = c.esp + 0xCu;
    c.edx = c.esp + 0x1Cu;
    c.ecx = c.edi;
    CallAt(c, 0x001FA6E0, 0x00219938);
    if (c.eax == c.ebx) goto loc_0021996E;
    c.ecx = R32(c.esp + 0x4Cu);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x48u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x48u);
    Push(c, c.ecx);
    c.ecx = R32(c.edi);
    Push(c, c.edx);
    c.edx = R32(c.edi + 0x4u);
    c.edx = R32(c.edx + 0x4u);
    Push(c, c.edx);
    c.ebx = c.eax;
    c.ecx = c.ecx + 0x140u;
    Push(c, c.ebp);
    c.eax = c.esi;
    CallAt(c, 0x00218FA0, 0x00219965);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x10);
loc_0021996E:
    c.eax = R32(c.esp + 0x4Cu);
    c.ecx = R32(c.esp + 0x44u);
    c.edx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.edi);
    Push(c, c.ecx);
    c.ecx = R32(c.edi + 0x4u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    c.eax = c.eax + 0x140u;
    Push(c, c.edx);
    c.ebx = c.ebp;
    CallAt(c, 0x00219100, 0x00219992);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x10);
}

// Actor_FindPathAway (002199A0): the actor's path away from a point, inside its boundary planes when it has them (in:
// EAX)
void Actor_FindPathAway(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x3Cu);
    c.ebx = R32(c.ebp);
    Push(c, c.esi);
    c.esi = c.ebp + 0x3C0u;
    Push(c, c.edi);
    c.ebx = c.ebx + 0x140u;
    c.edi = c.eax;
    W32(c.esp + 0x44u, c.esi);
    CallAt(c, 0x001FEE70, 0x002199C5);
    c.eax = R32(c.esp + 0x50u);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    W16(c.esi + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    W32(c.ebp + 0x7C4u, c.ebx);
    if (ua == ub) goto loc_00219A35;
    c.esi = c.esp + 0x10u;
    c.edx = c.esp + 0x20u;
    c.ecx = c.ebp;
    CallAt(c, 0x001FA6E0, 0x002199F2);
    if (c.eax == c.ebx) goto loc_00219A35;
    c.ecx = R32(c.ebp + 0x4u);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = c.esi;
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x58u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x1Cu);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x5Cu);
    Push(c, 0x45C80000u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x60u);
    Push(c, c.eax);
    c.eax = R32(c.ebp);
    c.edi = c.ecx + 0xCu;
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.ecx);
    c.eax = c.eax + 0x140u;
    Push(c, c.edx);
    CallAt(c, 0x00218BF0, 0x00219A2B);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x10);
loc_00219A35:
    c.ecx = R32(c.ebp + 0x4u);
    c.eax = R32(c.esp + 0x4Cu);
    c.edx = R32(c.ecx + 0x1Cu);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x50u);
    Push(c, 0x45C80000u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x54u);
    Push(c, c.eax);
    c.eax = R32(c.ebp);
    c.edi = c.ecx + 0xCu;
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.ecx);
    c.eax = c.eax + 0x140u;
    Push(c, c.edx);
    CallAt(c, 0x00218CE0, 0x00219A65);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x10);
}

// Actor_FindPathToGoal (0021A180): the actor's path to its goal position (in: EAX)
void Actor_FindPathToGoal(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) > int16_t(0x0u)) goto loc_0021A1D5;
    c.ecx = R32(c.edi + 0x39Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0021A1C8;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0021A1C8;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_0021A1C8;
    c.ecx = R32(c.eax + 0x244u);
    if (c.ecx != 0) goto loc_0021A254;
loc_0021A1C8:
    c.eax = R32(0x98540Cu);
    if (int32_t(c.eax) < int32_t(R32(c.edi + 0x7C0u))) goto loc_0021A254;
loc_0021A1D5:
    Push(c, 0x0u);
    CallAt(c, 0x00201E90, 0x0021A1DC);
    c.eax = R32(c.edi + 0x4u);
    c.ecx = R32(c.edi);
    LoadSS(c, 2, R32(c.eax + 0x10u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x144u);
    LoadSS(c, 1, R32(c.eax + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x140u);
    LoadSS(c, 3, R32(c.eax + 0x14u));
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x148u);
    c.xmm[4] = c.xmm[2];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    if (!(c.xmm[4].f[0] > c.xmm[1].f[0])) {
        c.xmm[0] = c.xmm[3];
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
        if (!(c.xmm[0].f[0] > F(0x83EB6Cu))) goto loc_0021A254;
    }
    c.ecx = R32(c.esp + 0x10u);
    c.edx = R32(c.esp + 0xCu);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.ecx = R32(c.edi + 0x4u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.ecx = c.ecx + 0xCu;
    Push(c, c.ecx);
    Push(c, c.edi);
    c.eax = 0u;
    CallAt(c, 0x0021A030, 0x0021A254);
loc_0021A254:
    c.edi = Pop(c);
    return Ret(c, 0xC);
}

// Actor_Grenade_FindCover (0021DB00): cover from a grenade: candidates gathered and the best one claimed (in: ECX,
// EAX)
void Actor_Grenade_FindCover(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    c.ebx = c.ecx;
    c.ecx = R32(c.eax);
    W32(c.ebx + 0x1350u, c.ecx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.ebx + 0x1354u, c.edx);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83F01Cu);
    c.eax = R32(c.ebx);
    W32(c.ebx + 0x1358u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    Push(c, 0x201640u);
    W32(c.ebx + 0x135Cu, c.xmm[1].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    Push(c, 0x20D030u);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    Push(c, 0x42A00000u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    Push(c, 0x49100000u);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    c.eax = 0x1FFCu;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    CallAt(c, 0x001FFE10, 0x0021DB90);
    c.ecx = R32(c.ebx);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.ecx + 0x140u, c.xmm[0].u[0]);
    c.edx = R32(c.ebx);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.edx + 0x144u, c.xmm[0].u[0]);
    c.eax = R32(c.ebx);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    Push(c, c.ebx);
    W32(c.eax + 0x148u, c.xmm[0].u[0]);
    CallAt(c, 0x0021C810, 0x0021DBC6);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0x4);
}

// Actor_UpdateMovement (0021EA60): the actor's move for the frame: linked to a tag or moved by its anim mode,
// applied, impacts and triggers touched (in: EAX)
void Actor_UpdateMovement(X86Context& c) {
    c.esp = c.esp - 0x60u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.esi = R32(c.edi);
    if ((R32(c.esi + 0x2A4u) & 0x40000000u) != 0) goto loc_0021EB9A;
    if (R32(c.edi + 0x278u) == 0x8u) goto loc_0021EB76;
    c.eax = R32(c.esi + 0x3CCu);
    if (c.eax != 0) {
        c.eax = c.esp + 0x38u;
        Push(c, c.eax);
        c.eax = c.esi;
        CallAt(c, 0x002DF3E0, 0x0021EAA0);
        c.eax = R32(c.esi + 0x3CCu);
        c.eax = c.eax + 0x10u;
        Push(c, c.eax);
        c.edx = c.esp + 0x10u;
        c.eax = c.esp + 0x40u;
        CallAt(c, 0x002954A0, 0x0021EAB7);
        LoadSS(c, 0, R32(c.esp + 0x34u));
        W32(c.esi + 0x140u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x38u));
        W32(c.esi + 0x144u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x3Cu));
        c.esp = c.esp + 0x8u;
        c.ecx = c.edx;
        W32(c.esi + 0x148u, c.xmm[0].u[0]);
        CallAt(c, 0x002A1830, 0x0021EAEB);
        W32(c.esi + 0x154u, c.xmm[0].u[0]);
        if (R32(c.edi + 0x278u) == 0x1u) {
            W32(c.edi + 0x278u, 0x7u);
            CallAt(c, 0x001FFDB0, 0x0021EB0B);
        }
        Push(c, c.ebx);
        Push(c, c.edi);
        CallAt(c, 0x0021DC80, 0x0021EB12);
        c.xmm[0] = X86Xmm{};
        W32(c.edi + 0x2A8u, c.xmm[0].u[0]);
        W32(c.edi + 0x2A4u, c.xmm[0].u[0]);
        W32(c.edi + 0x2A0u, c.xmm[0].u[0]);
        Push(c, 0x1u);
        Push(c, c.esi);
        W32(c.edi + 0x2CCu, c.xmm[0].u[0]);
        W32(c.edi + 0x2C8u, c.xmm[0].u[0]);
        W32(c.edi + 0x2C4u, c.xmm[0].u[0]);
        CallAt(c, 0x002E3F10, 0x0021EB4D);
        c.esp = c.esp + 0x8u;
        goto loc_0021EB76;
    }
    Push(c, c.ebx);
    Push(c, c.edi);
    CallAt(c, 0x0021DC80, 0x0021EB59);
    Push(c, c.edi);
    CallAt(c, 0x0021BE30, 0x0021EB5F);
    c.edx = R32(c.edi + 0x318u);
    c.ecx = c.edi + 0x31Cu;
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.esi);
    CallAt(c, 0x00250BF0, 0x0021EB73);
    c.esp = c.esp + 0xCu;
loc_0021EB76:
    if (R32(c.edi + 0x278u) != 0x1u) {
        W32(c.edi + 0x798u, 0x0u);
    }
    c.edi = R32(c.edi);
    c.esi = c.edi + 0x140u;
    Push(c, c.edi);
    CallAt(c, 0x00207780, 0x0021EB97);
    c.esp = c.esp + 0x4u;
loc_0021EB9A:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x60u;
    return Ret(c);
}

// Actor_Grenade_NodeClaimRevoked (0021F4E0): the actor's claimed node taken from it while reacting to a grenade:
// claim revoked, reaction chosen again (in: ECX, EAX)
void Actor_Grenade_NodeClaimRevoked(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.edx = R32(c.edi + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));
    if ((c.eax & 0xFFFF) != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021F4FB;
    }
    c.esi = 0u;
    goto loc_0021F529;
loc_0021F4FB:
    c.esi = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) {
        c.esi = 0u;
        goto loc_0021F529;
    }
    c.esi = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.esi;
    c.esi = c.eax;
loc_0021F529:
    W16(c.esp + 0x8u, uint16_t(0x0u));
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x00200960, 0x0021F53B);
    c.ecx = R32(c.edi + 0x4u);
    c.edx = R32(c.ecx + 0x4u);
    Push(c, c.edx);
    CallAt(c, 0x002BA0D0, 0x0021F547);
    c.eax = R32(c.edi + 0x28u);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0x259u) {
        if (c.eax != 0x25Cu) goto loc_0021F56E;
    }
    c.eax = R32(c.edi + 0x1310u);
    if (c.eax == 0) goto loc_0021F56E;
    Push(c, 0x1u);
    c.eax = c.edi;
    CallAt(c, 0x0021E120, 0x0021F56E);
loc_0021F56E:
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_Grenade_UpdateReaction (0021F6D0): the grenade reaction: throw back when it can, else check the claimed node
// is still safe and choose again (in: ESI)
void Actor_Grenade_UpdateReaction(X86Context& c) {
    c.eax = R32(c.esi + 0x1310u);
    c.eax = R32(c.eax + 0x378u);
    c.ecx = R32(c.esi);
    c.esp = c.esp - 0xCu;
    if (c.eax != c.ecx) {
        if (c.eax != 0) goto loc_0021F70D;
        c.eax = R32(c.esi + 0x1324u);
        if (c.eax != 0) goto loc_0021F70D;
    }
    Push(c, c.esi);
    CallAt(c, 0x0021AF20, 0x0021F6F9);
    if (c.eax != 0) goto loc_0021F784;
    c.ecx = R32(c.esi + 0x1310u);
    W32(c.ecx + 0x378u, c.eax);
loc_0021F70D:
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.edi);
    c.edi = c.eax + 0x48u;
    c.eax = c.edi;
    CallAt(c, 0x00014480, 0x0021F71B);
    if ((c.eax & 0xFF) != 0) {
        c.eax = c.edi;
        CallAt(c, 0x002B9F90, 0x0021F726);
        c.ecx = c.eax;
        c.ecx = c.ecx + 0x44u;
        goto loc_0021F76F;
    }
    if (int16_t(uint32_t(R16(c.esi + 0x740u))) > int16_t(0x0u)) {
        LoadSS(c, 0, R32(c.esi + 0x750u));
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esi + 0x754u));
        W32(c.esp + 0x8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esi + 0x758u));
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        c.ecx = c.esp + 0x4u;
        goto loc_0021F76F;
    }
    c.ecx = R32(c.esi);
    c.ecx = c.ecx + 0x140u;
loc_0021F76F:
    c.edx = c.esi;
    CallAt(c, 0x0020C9C0, 0x0021F776);
    if (c.eax == 0) {
        Push(c, 0x1u);
        c.eax = c.esi;
        CallAt(c, 0x0021E120, 0x0021F783);
    }
    c.edi = Pop(c);
loc_0021F784:
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Actor_Exposed_ReacquireProximatePath (0021F9D0): exposed state: combat when it can, else a path away to get back in
// range (in: ESI)
void Actor_Exposed_ReacquireProximatePath(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x10u;
    c.eax = c.esi;
    CallAt(c, 0x0021E7C0, 0x0021F9DA);
    if ((c.eax & 0xFF) == 0) {
        c.eax = R32(c.esi + 0x4u);
        c.eax = R32(c.eax + 0x3Cu);
        c.eax = R32(c.eax);
        LoadSS(c, 0, R32(c.eax + 0x140u));
        LoadSS(c, 1, R32(c.eax + 0x144u));
        LoadSS(c, 2, R32(c.eax + 0x148u));
        c.eax = R32(c.esi);
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);
        c.eax = c.eax + 0x140u;
        c.xmm[3] = c.xmm[0];
        W32(c.esp + 0x8u, c.xmm[1].u[0]);
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);
        W32(c.esp + 0xCu, c.xmm[2].u[0]);
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);
        c.xmm[0] = c.xmm[2];
        c.xmm[2] = c.xmm[1];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
        c.xmm[1] = c.xmm[3];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC24u);
        LoadSS(c, 1, R32(c.esi + 0x82Cu));
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F028u);
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.esp, c.xmm[0].u[0]);
        if (fa > fb) {
            W32(c.esp, c.xmm[1].u[0]);
        }
        c.ecx = R32(c.esp);
        Push(c, 0x1u);
        Push(c, c.ecx);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        Push(c, c.esi);
        c.eax = 0x1u;
        CallAt(c, 0x002199A0, 0x0021FA8A);
        W32(c.esi + 0x28u, 0xD1u);
        c.eax = R32(0x98540Cu);
        c.eax = c.eax + 1u;
        W32(c.esi + 0x2Cu, c.eax);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x1F5u;
        W32(c.esi + 0x34u, c.ecx);
        if (uint32_t(R16(c.esi + 0x740u)) != 0x0u) {
            W32(c.esi + 0x7ACu, 0xFFFFFFFEu);
            c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x740u)))));
            c.edx = c.edx + 1u;
            W32(c.esi + 0x7A8u, c.edx);
            c.esp = c.esp + 0x10u;
            return Ret(c);
        }
        W32(c.esi + 0x28u, 0xD2u);
        c.eax = R32(0x98540Cu);
        c.eax = c.eax + 1u;
        W32(c.esi + 0x2Cu, c.eax);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x1F5u;
        W32(c.esi + 0x34u, c.ecx);
    }
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Actor_Exposed_ReacquireDirectPath (0021FB00): exposed state: combat when it can, else a path to the enemy trimmed
// at the goal (in: EAX)
void Actor_Exposed_ReacquireDirectPath(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x0021E7C0, 0x0021FB0B);
    if ((c.eax & 0xFF) != 0) goto loc_0021FC0A;
    c.eax = R32(c.edi + 0x4u);
    c.ecx = R32(c.eax + 0x3Cu);
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    Push(c, 0x1u);
    Push(c, 0x1u);
    Push(c, 0x0u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    Push(c, c.ecx);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    Push(c, c.edi);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    CallAt(c, 0x00219C40, 0x0021FB52);
    c.eax = R32(c.edi + 0x4u);
    LoadSS(c, 2, R32(c.esp + 0xCu));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x14u);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    LoadSS(c, 1, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0xCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x10u);
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    if (!(c.xmm[3].f[0] > F(0x83EB6Cu))) {
        c.xmm[2] = c.xmm[1];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
        c.xmm[1] = c.xmm[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
        if (!(c.xmm[2].f[0] > F(c.eax + 0x1Cu))) goto loc_0021FBA3;
    }
    CallAt(c, 0x00201CF0, 0x0021FBA3);
loc_0021FBA3:
    W32(c.edi + 0x28u, 0xCFu);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.edi + 0x34u, c.edx);
    if (uint32_t(R16(c.edi + 0x740u)) != 0x0u) {
        W32(c.edi + 0x7ACu, 0xFFFFFFFEu);
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x740u)))));
        c.eax = c.eax + 1u;
        W32(c.edi + 0x7A8u, c.eax);
        c.edi = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c);
    }
    W32(c.edi + 0x28u, 0xD0u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.edi + 0x34u, c.edx);
loc_0021FC0A:
    c.edi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Actor_CriticalSection_Think (002201A0): the actor's think in a critical section: state transitions, sight, enemy,
// anim script and movement (in: ECX, EDX)
void Actor_CriticalSection_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x98540Cu);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.ecx;
    c.ebx = c.edx;
    c.eax = c.eax - R32(c.esi + 0xC4u);
    if (int32_t(c.eax) > int32_t(0x2710u)) {
        c.eax = R32(c.esi + 0xA0u);
        W32(c.esi + c.eax * 8 + 0x38u, 0x3u);
        c.ecx = R32(c.esi + 0xA0u);
        W32(c.esi + c.ecx * 8 + 0x3Cu, 0x0u);
        c.ecx = R32(c.esi + 0xA0u);
        c.ecx = c.ecx + 1u;
        c.eax = c.esi;
        W32(c.esi + 0xA0u, c.ecx);
        CallAt(c, 0x001FD860, 0x002201E8);
        W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);
        c.esi = Pop(c);
        c.eax = 0x1u;
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(c.esi + 0x12A0u);
    ua = c.ecx;
    W32(c.esi + 0x13E8u, 0x83D31Cu);
    if (ua != 0) {
        CallAt(c, 0x00200050, 0x0022020F);
    }
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x00220215);
    Push(c, 0x1u);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x0022021D);
    c.eax = R32(c.esi + 0x278u);
    ua = c.eax; ub = 0x1u;
    c.edx = R32(c.esi + 0x250u);
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x284u)));
    W32(c.esi + 0x254u, c.edx);
    W32(c.esi + 0x27Cu, c.eax);
    W8(c.esi + 0x285u, uint8_t((c.ecx & 0xFF)));
    if (ua != ub) goto loc_0022025A;
    if (int16_t(uint32_t(R16(c.esi + 0x740u))) > int16_t(0x0u)) goto loc_0022025A;
    W32(c.esi + 0x27Cu, 0x7u);
loc_0022025A:
    CallAt(c, 0x00205DD0, 0x0022025F);
    c.eax = c.esi;
    CallAt(c, 0x0021EA60, 0x00220266);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_AnimCustom_Think (002203E0): the actor's think while a custom anim plays: anim script, sight, enemy and
// movement (in: ECX, EDX)
void Actor_AnimCustom_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = c.esi + 0x258u;
    W32(c.esi + 0x254u, c.eax);
    c.eax = R32(c.esi + 0x280u);
    ua = c.eax;
    c.ebx = c.edx;
    W32(c.esi + 0x13E8u, 0x83D378u);
    if (ua != 0) {
        W32(c.esi + 0x27Cu, c.eax);
        goto loc_00220418;
    }
    W32(c.esi + 0x27Cu, 0x4u);
loc_00220418:
    W8(c.esi + 0x285u, uint8_t(0x1u));
    CallAt(c, 0x00205DD0, 0x00220424);
    c.ecx = R32(c.esi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002204B4;
    Push(c, c.edi);
    c.edi = R32(c.eax * 8 + 0x8DD22Cu);
    c.edx = c.ecx;
    c.edx = c.edx >> 8u;
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);
    if (ua != ub) goto loc_002204B4;
    c.edx = R32(c.eax * 8 + 0x8DD228u);
    if (c.edx == 0) goto loc_002204B4;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002204B4;
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    if (c.ecx != c.edx) goto loc_002204B4;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == 0) goto loc_002204B4;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax == 0) goto loc_002204B4;
    c.ecx = R32(c.esi + 0x12A0u);
    if (c.ecx != 0) {
        CallAt(c, 0x00200050, 0x0022049A);
    }
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x002204A0);
    Push(c, 0x1u);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x002204A8);
    c.eax = c.esi;
    CallAt(c, 0x0021EA60, 0x002204AF);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
loc_002204B4:
    c.eax = R32(c.esi + 0xA0u);
    W32(c.esi + c.eax * 8 + 0x38u, 0x3u);
    c.ecx = R32(c.esi + 0xA0u);
    W32(c.esi + c.ecx * 8 + 0x3Cu, 0x0u);
    c.ecx = R32(c.esi + 0xA0u);
    c.ecx = c.ecx + 1u;
    c.eax = c.esi;
    W32(c.esi + 0xA0u, c.ecx);
    CallAt(c, 0x001FD860, 0x002204E4);
    W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c);
}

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

// Voice_ClearTalker (002213D0): (ECX talker): its fields cleared, state 2 (in: ECX)
void Voice_ClearTalker(X86Context& c) {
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
    W8(c.ecx + 0x40u, uint8_t((c.eax & 0xFF)));
    W32(c.ecx + 0x44u, c.eax);
    return Ret(c);
}

// Voice_ClearRemoteTalker (00221410): (ECX talker): its fields cleared, state 2 (the word at +0x40 cleared whole)
// (in: ECX)
void Voice_ClearRemoteTalker(X86Context& c) {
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
    W32(c.ecx + 0x40u, c.eax);
    W32(c.ecx + 0x44u, c.eax);
    return Ret(c);
}

// Live_Callback_223130 (00223130): calls 0x2931C0 and returns 1 (ret 4)
void Live_Callback_223130(X86Context& c) {
    CallAt(c, 0x002931C0, 0x00223135);
    c.eax = 0x1u;
    return Ret(c, 0x4);
}

// LiveMgr_Construct (00224920): the Live manager object built on its base and its vtable set (in: EAX)
void LiveMgr_Construct(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    CallAt(c, 0x00222DF0, 0x00224928);
    c.eax = 0u;
    W32(c.esi + 0x44CCu, c.eax);
    W8(c.esi + 0x44D4u, uint8_t((c.eax & 0xFF)));
    W32(c.esi + 0x44D8u, c.eax);
    W32(c.esi + 0x44F4u, c.eax);
    W32(c.esi, 0x83C788u);
    W32(c.esi + 0x44D0u, 0xFFFFFFFFu);
    c.ecx = c.esi + 0x44DCu;
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx + 0x10u, c.eax);
    W32(c.ecx + 0x14u, c.eax);
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002028A0) { decomp::AnimRef_Init(ctx); }
DECOMP_FUNC(00204E10) { decomp::Path_GetNegotiationNodeInfo(ctx); }
DECOMP_FUNC(00205C00) { decomp::Actor_ReleaseTurret(ctx); }
DECOMP_FUNC(00205F40) { decomp::Actor_Turret_Pain(ctx); }
DECOMP_FUNC(00206080) { decomp::Actor_GetMuzzleInfo(ctx); }
DECOMP_FUNC(002061B0) { decomp::Actor_RefreshEyeOrigin(ctx); }
DECOMP_FUNC(002066E0) { decomp::Sentient_EyeOrigin(ctx); }
DECOMP_FUNC(002076E0) { decomp::Actor_GetWeaponFireOrigin(ctx); }
DECOMP_FUNC(00207C60) { decomp::Player_RecordEyeHistory(ctx); }
DECOMP_FUNC(00209070) { decomp::Actor_Grenade_AttachToTag(ctx); }
DECOMP_FUNC(0020C8B0) { decomp::Path_RouteBetween(ctx); }
DECOMP_FUNC(00210C00) { decomp::Sentient_SetGoalEntity(ctx); }
DECOMP_FUNC(00211460) { decomp::ActorMove_Air(ctx); }
DECOMP_FUNC(00213E00) { decomp::Actor_NoticeGrenade(ctx); }
DECOMP_FUNC(00214BD0) { decomp::Actor_Death_Cleanup(ctx); }
DECOMP_FUNC(002184F0) { decomp::Sentient_SetEnemy(ctx); }
DECOMP_FUNC(00218A40) { decomp::Path_RouteFromNodeSearch(ctx); }
DECOMP_FUNC(00218B30) { decomp::Path_RouteNearPoint(ctx); }
DECOMP_FUNC(00218BF0) { decomp::Path_RouteAwayInsidePlanes(ctx); }
DECOMP_FUNC(00218CE0) { decomp::Path_RouteAway(ctx); }
DECOMP_FUNC(00218DB0) { decomp::Path_RouteNearPointInsidePlanes(ctx); }
DECOMP_FUNC(00218FA0) { decomp::Path_RouteAwayFromGrenadeInsidePlanes(ctx); }
DECOMP_FUNC(00219030) { decomp::Path_SearchAwayFromGrenade(ctx); }
DECOMP_FUNC(00219230) { decomp::Path_RouteInsidePlanes(ctx); }
DECOMP_FUNC(002198F0) { decomp::Actor_FindPathAwayFromGrenade(ctx); }
DECOMP_FUNC(002199A0) { decomp::Actor_FindPathAway(ctx); }
DECOMP_FUNC(0021A180) { decomp::Actor_FindPathToGoal(ctx); }
DECOMP_FUNC(0021DB00) { decomp::Actor_Grenade_FindCover(ctx); }
DECOMP_FUNC(0021EA60) { decomp::Actor_UpdateMovement(ctx); }
DECOMP_FUNC(0021F4E0) { decomp::Actor_Grenade_NodeClaimRevoked(ctx); }
DECOMP_FUNC(0021F6D0) { decomp::Actor_Grenade_UpdateReaction(ctx); }
DECOMP_FUNC(0021F9D0) { decomp::Actor_Exposed_ReacquireProximatePath(ctx); }
DECOMP_FUNC(0021FB00) { decomp::Actor_Exposed_ReacquireDirectPath(ctx); }
DECOMP_FUNC(002201A0) { decomp::Actor_CriticalSection_Think(ctx); }
DECOMP_FUNC(002203E0) { decomp::Actor_AnimCustom_Think(ctx); }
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
DECOMP_FUNC(002213D0) { decomp::Voice_ClearTalker(ctx); }
DECOMP_FUNC(00221410) { decomp::Voice_ClearRemoteTalker(ctx); }
DECOMP_FUNC(00223130) { decomp::Live_Callback_223130(ctx); }
DECOMP_FUNC(00224920) { decomp::LiveMgr_Construct(ctx); }
