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
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Actor_SentientIndexPart (00200060): the run-on part of a sentient index (edx >> 4 into eax), going on into the
// next part (0x200065) (in: EDX)
void Actor_SentientIndexPart(X86Context& c) {
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    return Jump(c, 0x00200065);
}

// Actor_RecordSentientPositionThunk1 (00201410): a jump to Actor_RecordSentientPosition (0x200050)
void Actor_RecordSentientPositionThunk1(X86Context& c) {
    return Jump(c, 0x00200050);
}

// Actor_RecordSentientPositionThunk2 (00201420): a jump to Actor_RecordSentientPosition (0x200050)
void Actor_RecordSentientPositionThunk2(X86Context& c) {
    return Jump(c, 0x00200050);
}

// Actor_RecordSentientPositionThunk3 (00202B90): a jump to Actor_RecordSentientPosition (0x200050)
void Actor_RecordSentientPositionThunk3(X86Context& c) {
    return Jump(c, 0x00200050);
}

// BadPlace_AddFromArgs (00205D80): a bad place made (BadPlace_Alloc) with its kind and team from the arguments and
// seven words copied in from esi; linked into the world tree (0x2D0DB0) when the kind is 1; then on to
// BadPlace_ClearCrossingPaths (in: EBX)
void BadPlace_AddFromArgs(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));
    CallAt(c, 0x00205B20, 0x00205D8A);
    if (c.eax != 0) {
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));
        Push(c, c.esi);
        c.esi = R32(c.esp + 0x14u);
        Push(c, c.edi);
        W8(c.eax + 0x9u, uint8_t((c.ecx & 0xFF)));
        c.edx = c.eax + 0xCu;
        W8(c.eax + 0x8u, uint8_t((c.ebx & 0xFF)));
        c.ecx = 0x7u;
        c.edi = c.edx;
        c.eax = (c.ebx & 0xFF);
        c.eax = c.eax - 1u;
        ua = c.eax;
        x86_rep_movs(c, kernel::g_base, 4);
        c.edi = Pop(c);
        c.esi = Pop(c);
        if (ua == 0) {
            c.eax = uint32_t(R8(c.esp + 0x8u));
            c.ecx = R32(0x95F4F4u);
            Push(c, 0x1u);
            Push(c, c.eax);
            Push(c, c.edx);
            Push(c, c.ecx);
            CallAt(c, 0x002D0DB0, 0x00205DC7);
        }
        c.ebx = Pop(c);
        return Jump(c, 0x00201E00);
    }
    c.ebx = Pop(c);
    return Ret(c);
}

// BadPlace_AddRecord (00206020): a type-1 bad place made (BadPlace_Alloc) from the seven words at edx and the team
// argument, linked into the world tree (0x2D0DB0) and crossing paths cleared (in: EBX, EDX)
void BadPlace_AddRecord(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x28u)));
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.edx;
    c.ecx = 0x7u;
    c.edi = c.esp + 0xCu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = R32(c.esp + 0x2Cu);
    CallAt(c, 0x00205B20, 0x00206040);
    if (c.eax != 0) {
        c.edx = R32(0x95F4F4u);
        W8(c.eax + 0x9u, uint8_t((c.ebx & 0xFF)));
        W8(c.eax + 0x8u, uint8_t(0x1u));
        c.eax = c.eax + 0xCu;
        c.edi = c.eax;
        c.ecx = 0x7u;
        c.esi = c.esp + 0xCu;
        x86_rep_movs(c, kernel::g_base, 4);
        Push(c, 0x1u);
        c.ecx = (c.ebx & 0xFF);
        Push(c, c.ecx);
        Push(c, c.eax);
        Push(c, c.edx);
        CallAt(c, 0x002D0DB0, 0x0020606E);
        CallAt(c, 0x00201E00, 0x00206073);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// Actor_PopEcxReturn (0020F800): a pop of ecx and return (the shared tail of a caller's frame)
void Actor_PopEcxReturn(X86Context& c) {
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_GetLookAheadOrSight (002120F0): the actor's (edx) timed value at +0x838 while +0x83C plus ecx has not passed
// the level time; else a path test (0x210D10) or, when the point at ecx+0xC is not zero, Actor_CanSeePointDefault
// (in: EDX, ECX)
void Actor_GetLookAheadOrSight(X86Context& c) {
    c.eax = R32(c.edx + 0x83Cu);
    if (c.eax == 0) goto loc_0021210D;
    c.eax = c.eax + c.ecx;
    if (int32_t(c.eax) < int32_t(R32(0x98540Cu))) goto loc_0021210D;
    LoadSS(c, 0, R32(c.edx + 0x838u));
    return Ret(c);
loc_0021210D:
    c.ecx = R32(c.edx + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.ecx + 0x8u);
    if (c.ebx != 0) {
        c.eax = R32(c.edx + 0x82Cu);
        c.ecx = R32(c.edx + 0x828u);
        Push(c, c.eax);
        Push(c, c.ecx);
        c.eax = c.edx;
        CallAt(c, 0x00210D10, 0x0021212D);
        c.ebx = Pop(c);
        return Ret(c);
    }
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    c.esi = c.ecx + 0xCu;
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212168;
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212168;
    LoadSS(c, 1, R32(c.ecx + 0x14u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212168;
    Push(c, c.esi);
    c.eax = c.edx;
    CallAt(c, 0x0020EC80, 0x00212168);
loc_00212168:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_EnemyLastKnownCheckPart (0021DA00): the run-on part of a think state: the enemy slot's last known time
// (+0x86C) past ecx forgets it (Actor_ForgetEnemyLastKnownTime) and gives 5, else 2 (in: EDX, ESI, ECX)
void Actor_EnemyLastKnownCheckPart(X86Context& c) {
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    c.eax = R32(c.edx + c.esi * 1 + 0x86Cu);
    if (int32_t(c.eax) > int32_t(c.ecx)) {
        CallAt(c, 0x001FA680, 0x0021DA20);
        c.ebx = Pop(c);
        c.edi = Pop(c);
        c.eax = 0x5u;
        c.esi = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.eax = 0x2u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_TryStartAimState (0021E7C0): an actor (eax) put into state 4 and its animation reacquired; when its enemy is
// visible and shootable its path trimmed, aim counters cleared and timers set from the level time (0x21D3C0), true;
// else false (in: EAX)
void Actor_TryStartAimState(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    W32(c.edi + 0x12Cu, 0x4u);
    CallAt(c, 0x001FB5C0, 0x0021E7D3);
    c.eax = R32(c.edi + 0x830u);
    Push(c, c.eax);
    c.eax = R32(c.edi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    c.esi = c.edi;
    CallAt(c, 0x00212190, 0x0021E7E7);
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021E854;
    c.eax = c.edi;
    CallAt(c, 0x0020EAF0, 0x0021E7FB);
    if (c.eax == 0) goto loc_0021E854;
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    c.esi = c.edi + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    CallAt(c, 0x001FEE70, 0x0021E813);
    c.eax = 0u;
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));
    W32(c.edi + 0x7C4u, c.eax);
    W32(c.edi + 0x28u, 0xC8u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.edi + 0x34u, c.edx);
    CallAt(c, 0x0021D3C0, 0x0021E84E);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    SetLow8(c.eax, 0x1u);
    c.esi = Pop(c);
    return Ret(c);
loc_0021E854:
    c.edi = Pop(c);
    SetLow8(c.eax, 0u);
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_GrenadeThinkPart (00220C00): the run-on part of a grenade think: take cover (Actor_Grenade_TakeCover) and
// when that gives 1 return, else the animation script and movement updated and 0 (in: EDI)
void Actor_GrenadeThinkPart(X86Context& c) {
    CallAt(c, 0x0021AC70, 0x00220C05);
    if (c.eax == 0x1u) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.esi = c.edi;
    CallAt(c, 0x00205DD0, 0x00220C26);
    c.eax = c.edi;
    CallAt(c, 0x0021EA60, 0x00220C2D);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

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
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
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
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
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
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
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
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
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

// FS_ReadItems (00223020): eax items of the argument's size read from file edx into ecx (FS_Read) (in: EAX)
void FS_ReadItems(X86Context& c) {
    c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.esp + 0x4u)));
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x00297AF0, 0x0022302D);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// FS_CallWithArg (002237F0): 0x29A8B0 called with eax, ecx and the argument
void FS_CallWithArg(X86Context& c) {
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    CallAt(c, 0x0029A8B0, 0x002237FB);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Sys_RegisterExitHandler (002239B0): the function 0x223130 registered (0x1E7767)
void Sys_RegisterExitHandler(X86Context& c) {
    Push(c, 0x223130u);
    CallAt(c, 0x001E7767, 0x002239BA);
    return Ret(c);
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

// Vehicle_Thunk_B31F0 (002250D0): a jump to 0xB31F0
void Vehicle_Thunk_B31F0(X86Context& c) {
    return Jump(c, 0x000B31F0);
}

// Phys_FillContactRecord (00225420): a contact record (the argument) filled: the body (edx) and its +0x160, two
// arguments, xmm0, the four words at ecx, a further argument and 16 words copied in, +0x48 cleared (ret 0x14) (in:
// EDX, XMM0, ECX)
void Phys_FillContactRecord(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    W32(c.eax, c.edx);
    W32(c.eax + 0x4u, c.esi);
    c.esi = R32(c.esp + 0x10u);
    c.edx = c.edx + 0x160u;
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x8u, c.esi);
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    c.esi = R32(c.ecx);
    c.edx = c.eax + 0x20u;
    W32(c.edx, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    W32(c.edx + 0x4u, c.esi);
    c.esi = R32(c.ecx + 0x8u);
    W32(c.edx + 0x8u, c.esi);
    c.ecx = R32(c.ecx + 0xCu);
    c.esi = R32(c.esp + 0x18u);
    Push(c, c.edi);
    W32(c.edx + 0xCu, c.ecx);
    c.edx = R32(c.esp + 0x18u);
    c.edi = c.eax + 0x70u;
    c.ecx = 0x10u;
    W32(c.eax + 0x40u, c.edx);
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    W32(c.eax + 0x48u, 0x0u);
    c.esi = Pop(c);
    return Ret(c, 0x14);
}

// Vehicle_Thunk_B41A0 (00225510): a jump to 0xB41A0
void Vehicle_Thunk_B41A0(X86Context& c) {
    return Jump(c, 0x000B41A0);
}

// Phys_DetachBody (00225960): unless already detached (+0x450 bit 0), the body's 16-word pose saved at +0x460, the
// flag set, its physics object freed (0x2B150) and cleared, and the body reset (0x2ABB0) (in: ECX, EBX)
void Phys_DetachBody(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x450u)));
    c.eax = 0x1u;
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {
        c.edx = R32(c.ebx + 0x444u);
        Push(c, c.esi);
        c.esi = R32(c.edx + 0x8u);
        Push(c, c.edi);
        c.edi = c.ebx + 0x460u;
        c.ecx = 0x10u;
        x86_rep_movs(c, kernel::g_base, 4);
        W32(c.ebx + 0x450u, R32(c.ebx + 0x450u) | c.eax);
        c.eax = R32(c.ebx + 0x444u);
        c.ecx = 0x8FB490u;
        CallAt(c, 0x0002B150, 0x0022599D);
        c.edi = Pop(c);
        W32(c.ebx + 0x444u, 0x0u);
        c.eax = c.ebx;
        c.esi = Pop(c);
        return Jump(c, 0x0002ABB0);
    }
    return Ret(c);
}

// Vehicle_SetWheelState (002259D0): the wheel state (eax) stored at +0x1D34, the vehicle updated (0xB3640, 0xB3050)
// and its +0x1D3C and +0x1D38 cleared (in: ESI, EAX)
void Vehicle_SetWheelState(X86Context& c) {
    c.ecx = c.esi;
    W32(c.esi + 0x1D34u, c.eax);
    CallAt(c, 0x000B3640, 0x002259DD);
    c.ecx = c.esi;
    CallAt(c, 0x000B3050, 0x002259E4);
    c.xmm[0] = X86Xmm{};
    W8(c.esi + 0x1D3Cu, uint8_t(0x0u));
    W32(c.esi + 0x1D38u, c.xmm[0].u[0]);
    return Ret(c);
}

// Vehicle_SetField1D30 (00225A30): ecx stored at eax+0x1D30 (in: EAX, ECX)
void Vehicle_SetField1D30(X86Context& c) {
    W32(c.eax + 0x1D30u, c.ecx);
    return Ret(c);
}

// Vehicle_GetSpeedFactor (00225BC0): the vehicle's speed (|+0x30| over +0x500, x87) clamped to 0..1, and (1 - that)
// times 0x83EBA8, the type's +0x38 and 0x8DB410 (in: ECX, EAX)
void Vehicle_GetSpeedFactor(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x20u;
    c.ecx = c.ecx + 0x30u;
    c.edx = R32(c.ecx);
    W32(c.esp + 0x10u, c.edx);
    x87_push(c, double(F(c.esp + 0x10u)));
    { ST(c, 0) = std::fabs(ST(c, 0)); }
    c.edx = R32(c.ecx + 0x4u);
    { uint32_t ea = (uint32_t)(c.eax + 0x500u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.esp + 0x14u, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.esp + 0x18u, c.edx);
    W32(c.esp + 0x1Cu, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }
    x87_push(c, double(F(0x83EAFCu)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    if (da > db) {
        c.xmm[1] = X86Xmm{};
        goto loc_00225C1E;
    }
    LoadSS(c, 1, R32(c.esp + 0xCu));
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00225C1E;
    c.xmm[1] = c.xmm[0];
loc_00225C1E:
    c.edx = R32(c.eax + 0x420u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0x38u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x8DB410u);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Phys_SwapVectorsScratch (002260C0): three 16-byte vectors (eax, edx, the first argument) and the one at the second
// argument moved through the stack's red zone; nothing kept (in: EAX, EDX)
void Phys_SwapVectorsScratch(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    c.ecx = c.esp - 0x10u;
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    c.ecx = R32(c.esp + 0x4u);
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }
    c.ecx = R32(c.esp + 0x8u);
    c.eax = c.esp - 0x10u;
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    c.edx = c.esp - 0x10u;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }
    c.eax = c.esp - 0x10u;
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.edx = c.esp - 0x10u;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    c.eax = c.esp - 0x10u;
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }
    c.ecx = c.esp - 0x10u;
    c.edx = c.esp - 0x10u;
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    c.esp = c.esp - 0x10u;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Phys_SetPoseFromBody (0022D3E0): the body's 16-word pose (+0x170) copied to its entity (+0x154)+0x160 and set
// (G_SetPoseFromPhysics) (in: EAX)
void Phys_SetPoseFromBody(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x154u);
    c.esi = c.eax + 0x170u;
    c.edi = c.edi + 0x160u;
    c.ecx = 0x10u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.eax + 0x154u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Jump(c, 0x002DDF80);
}

// Vehicle_UpdateThenTick (0022EBD0): 0xB3690 called, then on to 0x22C0F0
void Vehicle_UpdateThenTick(X86Context& c) {
    CallAt(c, 0x000B3690, 0x0022EBD5);
    return Jump(c, 0x0022C0F0);
}

// Phys_ApplyPendingDetach (00231710): when bit 1 of +0x450 is set it and bit 0 are cleared, 0x22D650 called, and
// when bit 2 was set the 16-word pose at +0x460 copied back into the physics object (in: ECX)
void Phys_ApplyPendingDetach(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = c.ecx;
    c.eax = R32(c.edi + 0x450u);
    c.eax = c.eax >> 1u;
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00231763;
    c.eax = R32(c.edi + 0x450u);
    Push(c, c.ebx);
    c.eax = c.eax & 0xFFFFFFFDu;
    c.ebx = c.eax;
    c.ebx = c.ebx & 0xFFFFFFFEu;
    W32(c.edi + 0x450u, c.eax);
    W32(c.edi + 0x450u, c.ebx);
    c.ebx = c.ebx >> 2u;
    Push(c, c.edi);
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x1u);
    CallAt(c, 0x0022D650, 0x00231746);
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);
    if (ua == 0) goto loc_00231763;
    c.edx = R32(c.edi + 0x444u);
    Push(c, c.esi);
    c.esi = c.edi + 0x460u;
    c.edi = R32(c.edx + 0x8u);
    c.ecx = 0x10u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.esi = Pop(c);
loc_00231763:
    c.edi = Pop(c);
    return Ret(c);
}

// FX_RegisterSystemPart (00234500): the run-on part of an effects system set up: parameters set (0xB40D0, 0xB4130,
// 0xB4160), callbacks registered (0xB2FF0) and 0x225370 added to the shutdown list (0x988780) when it has room (in:
// EBX)
void FX_RegisterSystemPart(X86Context& c) {
    c.ebx = c.ebx + 1u;
    Push(c, 0x8u);
    Push(c, 0x4u);
    CallAt(c, 0x000B40D0, 0x0023450A);
    Push(c, 0x430D9C29u);
    CallAt(c, 0x000B4130, 0x00234514);
    Push(c, 0x233C30u);
    CallAt(c, 0x000B4160, 0x0023451E);
    c.edx = c.esp + 0x28u;
    Push(c, c.edx);
    W32(c.esp + 0x2Cu, 0x230E40u);
    W32(c.esp + 0x30u, 0x22CEC0u);
    CallAt(c, 0x000B2FF0, 0x00234538);
    c.eax = R32(0x988780u);
    c.esp = c.esp + 0x28u;
    if (int32_t(c.eax) < int32_t(0x20u)) {
        W32(c.eax * 4 + 0x988784u, 0x225370u);
        W32(0x988780u, R32(0x988780u) + 1u);
    }
    c.esp = c.esp + 0x3Cu;
    return Ret(c);
}

// FX_ResetParticleSystemThunk1 (00234B10): a jump to FX_ResetParticleSystem
void FX_ResetParticleSystemThunk1(X86Context& c) {
    return Jump(c, 0x00094170);
}

// R_SetGlobal8DB1A8 (00234C80): eax stored at 0x8DB1A8 (in: EAX)
void R_SetGlobal8DB1A8(X86Context& c) {
    W32(0x8DB1A8u, c.eax);
    return Ret(c);
}

// R_ReturnZero_234C90 (00234C90): returns 0
void R_ReturnZero_234C90(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_SetFogScale (00235270): 0x95E514 set: 0x83EB7C when bit 0 of 0x95E600 is set, else the scene's +0x1C, or
// 0x83EB78 when that is 0
void R_SetFogScale(X86Context& c) {
    if ((uint32_t(R8(0x95E600u)) & 0x1u) != 0) {
        LoadSS(c, 0, R32(0x83EB7Cu));
        W32(0x95E514u, c.xmm[0].u[0]);
        return Ret(c);
    }
    c.ecx = R32(0x95E378u);
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        W32(0x95E514u, c.xmm[0].u[0]);
        return Ret(c);
    }
    LoadSS(c, 0, R32(0x83EB78u));
    W32(0x95E514u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_SubtractHeader (00235AA0): eax - 0x80 (in: EAX)
void R_SubtractHeader(X86Context& c) {
    c.eax = c.eax + 0xFFFFFF80u;
    return Ret(c);
}

// R_ClearRecord18 (00235AB0): 0x18 words at edx cleared; edx returned (in: EDX)
void R_ClearRecord18(X86Context& c) {
    Push(c, c.edi);
    c.eax = 0u;
    c.ecx = 0x18u;
    c.edi = c.edx;
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// R_ClearField108 (00236250): the word at eax+0x108 cleared (in: EAX)
void R_ClearField108(X86Context& c) {
    W32(c.eax + 0x108u, 0x0u);
    return Ret(c);
}

// R_GetByte2F (002363B0): the byte at eax+0x2F (in: EAX)
void R_GetByte2F(X86Context& c) {
    c.eax = uint32_t(R8(c.eax + 0x2Fu));
    return Ret(c);
}

// R_GetFirstWord_2363C0 (002363C0): the word at eax (in: EAX)
void R_GetFirstWord_2363C0(X86Context& c) {
    c.eax = R32(c.eax);
    return Ret(c);
}

// R_NoMoreSurfaces_GetName (002363E0): returns the name "NoMoreSurfaces" (0x83C570)
void R_NoMoreSurfaces_GetName(X86Context& c) {
    c.eax = 0x83C570u;
    return Ret(c);
}

// R_ReturnZero_2363F0 (002363F0): returns 0
void R_ReturnZero_2363F0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_ReturnZero_236400 (00236400): returns 0
void R_ReturnZero_236400(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_ReturnOne_236450 (00236450): returns 1
void R_ReturnOne_236450(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// R_GetByte2E (00236470): the byte at eax+0x2E (in: EAX)
void R_GetByte2E(X86Context& c) {
    c.eax = uint32_t(R8(c.eax + 0x2Eu));
    return Ret(c);
}

// R_GetShort06 (002365A0): the signed short at eax+6 (in: EAX)
void R_GetShort06(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x6u)))));
    return Ret(c);
}

// R_GetField18 (002365B0): the word at eax+0x18 (in: EAX)
void R_GetField18(X86Context& c) {
    c.eax = R32(c.eax + 0x18u);
    return Ret(c);
}

// R_GetField24 (002365C0): the word at eax+0x24 (in: EAX)
void R_GetField24(X86Context& c) {
    c.eax = R32(c.eax + 0x24u);
    return Ret(c);
}

// R_GetField20 (002365D0): the word at eax+0x20 (in: EAX)
void R_GetField20(X86Context& c) {
    c.eax = R32(c.eax + 0x20u);
    return Ret(c);
}

// R_GetByte00 (00236650): the byte at eax (in: EAX)
void R_GetByte00(X86Context& c) {
    c.eax = uint32_t(R8(c.eax));
    return Ret(c);
}

// R_GetShort04 (00236660): the signed short at eax+4 (in: EAX)
void R_GetShort04(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x4u)))));
    return Ret(c);
}

// R_GetShort02 (00236670): the signed short at eax+2 (in: EAX)
void R_GetShort02(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2u)))));
    return Ret(c);
}

// R_NoSurfaces_GetName (00236680): returns the name "NoSurfaces" (0x83C5CC)
void R_NoSurfaces_GetName(X86Context& c) {
    c.eax = 0x83C5CCu;
    return Ret(c);
}

// R_ReturnZero_2366A0 (002366A0): returns 0
void R_ReturnZero_2366A0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_SetGlobal95F6A8 (002366B0): eax stored at 0x95F6A8 (in: EAX)
void R_SetGlobal95F6A8(X86Context& c) {
    W32(0x95F6A8u, c.eax);
    return Ret(c);
}

// R_SetXModelCheckCvar (002366C0): the cl_xmodelcheck cvar pointer (0x8DB11C) set from eax (in: EAX)
void R_SetXModelCheckCvar(X86Context& c) {
    W32(0x8DB11Cu, c.eax);
    return Ret(c);
}

// R_SetWorldFogEnabled (00236A90): the world fog switch (0x8DB100) set from eax (in: EAX)
void R_SetWorldFogEnabled(X86Context& c) {
    W32(0x8DB100u, c.eax);
    return Ret(c);
}

// XAnim_CloneParts (00238190): a 0x34-byte copy of the argument made (0x42C10), its +0x2C and +0x30 cleared and its
// table (8 bytes a part, +2 parts) copied (Z_MallocDebug, Com_MemcpyPrefetch); returned
void XAnim_CloneParts(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x34u);
    CallAt(c, 0x00042C10, 0x0023819F);
    c.ebx = c.eax;
    c.eax = 0u;
    c.ecx = 0xDu;
    c.esi = c.ebp;
    c.edi = c.ebx;
    x86_rep_movs(c, kernel::g_base, 4);
    W32(c.ebx + 0x2Cu, c.eax);
    W32(c.ebx + 0x30u, c.eax);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x2u)))));
    Push(c, 0xF7u);
    Push(c, 0x83C5B0u);
    c.eax = c.eax << 3u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002381D0);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x2u)))));
    c.ecx = c.ecx << 3u;
    W32(c.ebx + 0x24u, c.eax);
    c.edx = R32(c.ebp + 0x24u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00293AB0, 0x002381E5);
    c.esp = c.esp + 0x20u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    return Ret(c);
}

// Quat_UnpackW1 (002381F0): a packed short (eax) stored at esi and its partner sqrt(0x3FFF0001 - x*x) + 0.5 (x87,
// floored by 0x1F081B, _ftol) stored at esi+2, or 0 when not positive (in: EAX, ESI)
void Quat_UnpackW1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    W16(c.esi, uint16_t((c.eax & 0xFFFF)));
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    c.ecx = c.eax;
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(c.eax));
    c.eax = 0x3FFF0001u;
    c.eax = c.eax - c.ecx;
    ua = c.eax;
    W32(c.esp, c.eax);
    if (int32_t(ua) > 0) {
        { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
        c.esp = c.esp - 0x8u;
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        CallAt(c, 0x001F081B, 0x00238223);
        c.esp = c.esp + 0x8u;
        CallAt(c, 0x001F0BF4, 0x0023822B);
        W16(c.esi + 0x2u, uint16_t((c.eax & 0xFFFF)));
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.eax = 0u;
    W16(c.esi + 0x2u, uint16_t((c.eax & 0xFFFF)));
    c.ecx = Pop(c);
    return Ret(c);
}

// Quat_UnpackW3 (00238240): three packed shorts (eax) stored at esi and the fourth sqrt(0x3FFF0001 - x*x - y*y -
// z*z) + 0.5 (x87, floored by 0x1F081B, _ftol) stored at esi+6, or 0 when not positive (in: ECX, EAX, ESI, EDX)
void Quat_UnpackW3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    SetLow16(c.ecx, uint32_t(R16(c.eax)));
    c.eax = c.eax + 0x4u;
    W16(c.esi, uint16_t((c.ecx & 0xFFFF)));
    SetLow16(c.edx, uint32_t(R16(c.eax - 0x2u)));
    W16(c.esi + 0x2u, uint16_t((c.edx & 0xFFFF)));
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    Push(c, c.edi);
    c.edi = c.eax;
    c.edi = uint32_t(int32_t(c.edi) * int32_t(c.eax));
    c.edx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
    c.eax = 0x3FFF0001u;
    c.eax = c.eax - c.edi;
    c.ecx = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));
    c.edi = c.edx;
    c.edi = uint32_t(int32_t(c.edi) * int32_t(c.edx));
    c.edx = c.ecx;
    c.edx = uint32_t(int32_t(c.edx) * int32_t(c.ecx));
    c.eax = c.eax - c.edi;
    c.eax = c.eax - c.edx;
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);
    c.edi = Pop(c);
    if (int32_t(ua) > 0) {
        { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
        c.esp = c.esp - 0x8u;
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        CallAt(c, 0x001F081B, 0x0023829C);
        c.esp = c.esp + 0x8u;
        CallAt(c, 0x001F0BF4, 0x002382A4);
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.eax = 0u;
    W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));
    c.ecx = Pop(c);
    return Ret(c);
}

// Color_PackFloat4 (00238300): four floats at esi (alpha at +0xC first) scaled by 0x83EB8C and truncated (_ftol)
// into one ARGB word (in: ESI)
void Color_PackFloat4(X86Context& c) {
    x87_push(c, double(F(c.esi + 0xCu)));
    Push(c, c.edi);
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x0023830F);
    x87_push(c, double(F(c.esi)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    c.edi = c.eax;
    c.edi = c.edi << 8u;
    CallAt(c, 0x001F0BF4, 0x00238321);
    x87_push(c, double(F(c.esi + 0x4u)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    c.edi = c.edi | c.eax;
    c.edi = c.edi << 8u;
    CallAt(c, 0x001F0BF4, 0x00238334);
    x87_push(c, double(F(c.esi + 0x8u)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    c.edi = c.edi | c.eax;
    c.edi = c.edi << 8u;
    CallAt(c, 0x001F0BF4, 0x00238347);
    c.eax = c.eax | c.edi;
    c.edi = Pop(c);
    return Ret(c);
}

// Z_FreeThunk_238720 (00238720): Z_Free of eax
void Z_FreeThunk_238720(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x00238726);
    c.ecx = Pop(c);
    return Ret(c);
}

// Mem_AllocZeroed_238730 (00238730): edi bytes allocated (0x42C10) and zeroed (Com_Memset); returned
void Mem_AllocZeroed_238730(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x00042C10, 0x00238737);
    Push(c, c.edi);
    c.esi = c.eax;
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002971A0, 0x00238742);
    c.esp = c.esp + 0x10u;
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// Res_Destruct_23B0C0 (0023B0C0): the vtable set to 0x83BEA4, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_23B0C0(X86Context& c) {
    W32(c.ecx, 0x83BEA4u);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_23B0D0 (0023B0D0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x83BEB0; returned (in: EDX)
void Res_Construct_23B0D0(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(c.edx, 0x83BEB0u);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// Res_Destruct_23B110 (0023B110): the vtable set to 0x83BE8C, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_23B110(X86Context& c) {
    W32(c.ecx, 0x83BE8Cu);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_23B120 (0023B120): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x83BE98; returned (in: EDX)
void Res_Construct_23B120(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(c.edx, 0x83BE98u);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// Res_Construct_23B3E0 (0023B3E0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// vtable set to 0x83BE70 and its 0x63 words cleared; returned (in: EDX)
void Res_Construct_23B3E0(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    W32(c.edx, 0x83BE70u);
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// FX_ResetParticleSystemThunk2 (0023B6C0): a jump to FX_ResetParticleSystem
void FX_ResetParticleSystemThunk2(X86Context& c) {
    return Jump(c, 0x00094170);
}

// FX_FreeEffectListThunk (0023C2D0): a jump to FX_FreeEffectList
void FX_FreeEffectListThunk(X86Context& c) {
    return Jump(c, 0x0023B7B0);
}

// FX_Restart (0023C2E0): the effect pool set up again, the effects cleared, the particle system reset and the effect
// lights freed
void FX_Restart(X86Context& c) {
    CallAt(c, 0x0023B800, 0x0023C2E5);
    CallAt(c, 0x0023B6D0, 0x0023C2EA);
    CallAt(c, 0x00094170, 0x0023C2EF);
    return Jump(c, 0x00236AA0);
}

// RE_BeginRegistration (0023F0C0): the renderer set up (R_Init), the 0x28-word config copied to the argument, three
// settings kept and a stretch pic drawn (RE_StretchPic)
void RE_BeginRegistration(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x0023D8A0, 0x0023F0C7);
    c.edi = R32(c.esp + 0xCu);
    c.eax = R32(0x95E628u);
    c.edx = R32(0x95E738u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = 0x28u;
    c.esi = 0x95E740u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = R32(0x95E60Cu);
    Push(c, 0x0u);
    Push(c, 0x0u);
    W32(0x95E6BCu, c.eax);
    W32(0x95E710u, c.ecx);
    W32(0x95E6F4u, c.edx);
    W32(0x95E390u, 0x1u);
    CallAt(c, 0x002360F0, 0x0023F120);
    c.esp = c.esp + 0x24u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// FX_NewTagOrigin (00247150): a 16-byte tag origin record allocated (or none), filled (FX_GetEntityTagOrigin) and
// pushed on the list at 0x988714; returned
void FX_NewTagOrigin(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x10u);
    CallAt(c, 0x00042C10, 0x0024715A);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        W8(c.eax + 0xCu, uint8_t(0x0u));
        c.edi = c.eax;
        goto loc_0024716B;
    }
    c.edi = 0u;
loc_0024716B:
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.eax);
    Push(c, c.edi);
    W32(c.esp + 0x10u, c.edi);
    CallAt(c, 0x002462B0, 0x0024717A);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    c.esi = 0x988714u;
    CallAt(c, 0x000138C0, 0x00247189);
    c.eax = c.edi;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// R_ClearGlobal94D4D8 (00247C70): the word at 0x94D4D8 cleared
void R_ClearGlobal94D4D8(X86Context& c) {
    W32(0x94D4D8u, 0x0u);
    return Ret(c);
}

// Zlib_Uncompress (00248350): uncompress(eax, the argument, edx, ecx)
void Zlib_Uncompress(X86Context& c) {
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00057CF0, 0x0024835D);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Zlib_Compress (00248370): compress2 with level 1 of eax, ecx, edx and the argument
void Zlib_Compress(X86Context& c) {
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00057D90, 0x0024837F);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// R_SetGlobal8DB08C (002483A0): eax stored at 0x8DB08C (in: EAX)
void R_SetGlobal8DB08C(X86Context& c) {
    W32(0x8DB08Cu, c.eax);
    return Ret(c);
}

// R_ReturnZeroShort (00248450): returns 0 in ax
void R_ReturnZeroShort(X86Context& c) {
    SetLow16(c.eax, 0u);
    return Ret(c);
}

// R_ReturnZero_248610 (00248610): returns 0
void R_ReturnZero_248610(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_ReturnZero_2488C0 (002488C0): returns 0
void R_ReturnZero_2488C0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// Vehicle_GetDefTable (00248A70): returns 0x950E00
void Vehicle_GetDefTable(X86Context& c) {
    c.eax = 0x950E00u;
    return Ret(c);
}

// G_GetFrameStamp (00248B40): the frame stamp (0x985414)
void G_GetFrameStamp(X86Context& c) {
    c.eax = R32(0x985414u);
    return Ret(c);
}

// Vehicle_GetHandle950230 (00248B50): the word at 0x950230 + eax*4 (in: EAX)
void Vehicle_GetHandle950230(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x950230u);
    return Ret(c);
}

// Vehicle_ClearHandles (00248B60): the 0x100 words at 0x950230 cleared and the first set to 1
void Vehicle_ClearHandles(X86Context& c) {
    Push(c, c.edi);
    c.ecx = 0x100u;
    c.eax = 0u;
    c.edi = 0x950230u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(0x950230u, 0x1u);
    c.edi = Pop(c);
    return Ret(c);
}

// R_ClearFirstWord_248B80 (00248B80): the word at eax cleared (in: EAX)
void R_ClearFirstWord_248B80(X86Context& c) {
    W32(c.eax, 0x0u);
    return Ret(c);
}

// Vehicle_GetDef95C0B0 (00248C30): the word at 0x95C0B0 + eax*4 (in: EAX)
void Vehicle_GetDef95C0B0(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x95C0B0u);
    return Ret(c);
}

// Vehicle_GetPartPtr (00248EC0): eax + 0x198 (in: EAX)
void Vehicle_GetPartPtr(X86Context& c) {
    c.eax = c.eax + 0x198u;
    return Ret(c);
}

// Vehicle_ClearByte01 (00248F40): the byte at eax+1 cleared (in: EAX)
void Vehicle_ClearByte01(X86Context& c) {
    W8(c.eax + 0x1u, uint8_t(0x0u));
    return Ret(c);
}

// Vehicle_FreeTables (00249E10): the tables at 0x95F694 (its count at 0x986000 cleared) and 0x95F690 freed and
// cleared
void Vehicle_FreeTables(X86Context& c) {
    c.eax = R32(0x95F694u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x00249E1F);
        c.esp = c.esp + 0x4u;
        W32(0x95F694u, 0x0u);
        W16(0x986000u, uint16_t(0x0u));
    }
    c.eax = R32(0x95F690u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x00249E44);
        c.esp = c.esp + 0x4u;
        W32(0x95F690u, 0x0u);
    }
    return Ret(c);
}

// Vehicle_FindDefIndexThunk (00249E60): a jump to Vehicle_FindDefIndex
void Vehicle_FindDefIndexThunk(X86Context& c) {
    return Jump(c, 0x002487D0);
}

// Scr_FreeStringThunk (0024B080): 0x28FB0 called with eax
void Scr_FreeStringThunk(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x00028FB0, 0x0024B086);
    c.ecx = Pop(c);
    return Ret(c);
}

// Scr_SetStringCopy (0024B090): a script string copied (ScriptString_Copy) from eax into a temporary and passed with
// the argument to 0x28EF0 (ret 4)
void Scr_SetStringCopy(X86Context& c) {
    Push(c, c.ecx);
    c.ecx = c.esp;
    Push(c, c.eax);
    CallAt(c, 0x0011D5E0, 0x0024B099);
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x00028EF0, 0x0024B0A3);
    c.esp = c.esp + 0x8u;
    return Ret(c, 0x4);
}

// G_ClearEntityLists (0024C9C0): three entity lists cleared (0x280A0): 0x984CEC of 0x40, 0x987A78 and 0x97A640 of
// 0x20
void G_ClearEntityLists(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0x40u;
    c.esi = 0x984CECu;
    CallAt(c, 0x000280A0, 0x0024C9D1);
    c.ebx = 0x20u;
    c.esi = 0x987A78u;
    CallAt(c, 0x000280A0, 0x0024C9E0);
    c.esi = 0x97A640u;
    CallAt(c, 0x000280A0, 0x0024C9EA);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Scr_CallWithArg_24D5D0 (0024D5D0): 0x28F60 called with ecx and the argument (ret 4)
void Scr_CallWithArg_24D5D0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x00028F60, 0x0024D5DB);
    c.esp = c.esp + 0x8u;
    return Ret(c, 0x4);
}

// G_ReleaseClientEntity (0024D760): when the client (edi) has an entity (+0x224) it is released (0x27FA0) and its
// slot in esi's table (+0x2AB0) cleared (in: EAX, EDI)
void G_ReleaseClientEntity(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.edi + 0x224u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x00027FA0, 0x0024D773);
        c.eax = R32(c.edi + 0x228u);
        W32(c.esi + c.eax * 4 + 0x2AB0u, 0x0u);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// G_FreeFieldStrings_82FB70 (0024E1B0): G_FreeFieldStrings of the field table 0x82FB70
void G_FreeFieldStrings_82FB70(X86Context& c) {
    c.eax = 0x82FB70u;
    return Jump(c, 0x0024C5A0);
}

// G_FreeFieldStrings_82FDC0 (0024E1C0): G_FreeFieldStrings of the field table 0x82FDC0
void G_FreeFieldStrings_82FDC0(X86Context& c) {
    c.eax = 0x82FDC0u;
    return Jump(c, 0x0024C5A0);
}

// Turret_PickIdleTarget (0024FCC0): after 0x1194 ms past its last pick (+0x1C), a turret's (edi) random idle angles
// (Q_rand) set at +0x68/+0x6C and aimed (Turret_UpdateTargetAngles) (in: EDI)
void Turret_PickIdleTarget(X86Context& c) {
    c.ecx = R32(0x98540Cu);
    Push(c, c.esi);
    c.esi = R32(c.edi + 0x24Cu);
    c.eax = R32(c.esi + 0x1Cu);
    c.eax = c.eax + 0x1194u;
    if (int32_t(c.ecx) > int32_t(c.eax)) {
        Push(c, c.ebx);
        CallAt(c, 0x001EFCC0, 0x0024FCDF);
        c.ecx = c.eax;
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
        c.ebx = 0xBB8u;
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebx; if (!d) x86_trap(c, 0x24FCE7, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24FCE7, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24FCE7, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
        c.eax = R32(0x98540Cu);
        c.ebx = 0xCu;
        c.eax = c.eax - c.edx;
        W32(c.esi + 0x1Cu, c.eax);
        c.eax = c.ecx;
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebx; if (!d) x86_trap(c, 0x24FCFB, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24FCFB, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24FCFB, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
        c.eax = c.ecx;
        c.ecx = 0x28u;
        c.ebx = Pop(c);
        c.xmm[0].f[0] = float(int32_t(c.edx));
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x24FD0A, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24FD0A, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24FD0A, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECD0u);
        W32(c.esi + 0x68u, c.xmm[0].u[0]);
        c.xmm[0].f[0] = float(int32_t(c.edx));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB5Cu);
        W32(c.esi + 0x6Cu, c.xmm[0].u[0]);
    }
    c.esi = c.esi + 0x68u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edx = 0x1u;
    CallAt(c, 0x0024E300, 0x0024FD39);
    c.esp = c.esp + 0x8u;
    c.esi = Pop(c);
    return Ret(c);
}

// G_RegisterStatusbarCvar (00250CD0): the statusbar cvar made (Cvar_Get, default 0x82E098, flags 0x100) and kept at
// 0x95F674
void G_RegisterStatusbarCvar(X86Context& c) {
    Push(c, 0x100u);
    Push(c, 0x82E098u);
    Push(c, 0x83BE30u);
    CallAt(c, 0x0029C2D0, 0x00250CE4);
    c.esp = c.esp + 0xCu;
    W32(0x95F674u, c.eax);
    return Ret(c);
}

// G_SetPlayerHealth (00251810): the health (eax, at least 10) set in the cvar 0x832FF8 and the player's health
// fields (+0x580, +0x108, +0x100 and the client's +0x350) set from the cvar value + 0.5 (in: EAX)
void G_SetPlayerHealth(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0xAu)) {
        c.eax = 0xAu;
    }
    c.ecx = R32(0x95F534u);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    Push(c, c.eax);
    Push(c, 0x82DED4u);
    CallAt(c, 0x002A93D0, 0x0025182F);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, 0x832FF8u);
    CallAt(c, 0x0029C030, 0x0025183C);
    LoadSS(c, 0, R32(0x950CE8u));
    c.eax = R32(c.esi + 0x23Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.eax + 0x580u, c.edx);
    c.eax = R32(c.esi + 0x23Cu);
    c.ecx = R32(c.eax + 0x580u);
    W32(c.eax + 0x108u, c.ecx);
    c.eax = R32(c.esi + 0x23Cu);
    c.edx = R32(c.eax + 0x108u);
    W32(c.eax + 0x100u, c.edx);
    c.eax = R32(c.esi + 0x23Cu);
    c.ecx = R32(c.eax + 0x100u);
    c.esp = c.esp + 0x14u;
    W32(c.esi + 0x350u, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// Scr_MakeNamedString (002547D0): the name (esi) hashed (Com_HashKeyNoCase) and, when it is a name, added to the
// name map (NameMap_Insert); the hash stored at edi, which is returned (in: ESI, EDI)
void Scr_MakeNamedString(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    c.edx = c.esi;
    CallAt(c, 0x00292FE0, 0x002547D8);
    ua = c.esi;
    c.ebx = c.eax;
    if (ua != 0) {
        Push(c, c.esi);
        CallAt(c, 0x002F5470, 0x002547E4);
        Push(c, c.esi);
        Push(c, c.eax);
        CallAt(c, 0x00300B30, 0x002547EB);
        c.esp = c.esp + 0xCu;
    }
    W32(c.edi, c.ebx);
    c.eax = c.edi;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_InitMover (00255150): the mover (ebx) given its move direction from its angles when they are not zero
// (G_SetMovedir), its brush model set and its flags, contents (0x405C0008) and +0xD4 set (in: EBX)
void G_InitMover(X86Context& c) {
    LoadSS(c, 1, R32(c.ebx + 0x150u));
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    c.esi = c.ebx + 0x150u;
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025518D;
    LoadSS(c, 1, R32(c.ebx + 0x154u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025518D;
    LoadSS(c, 1, R32(c.ebx + 0x158u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025519A;
loc_0025518D:
    Push(c, c.edi);
    c.edi = c.ebx + 0x310u;
    CallAt(c, 0x002D70A0, 0x00255199);
    c.edi = Pop(c);
loc_0025519A:
    c.eax = c.ebx;
    CallAt(c, 0x002D87A0, 0x002551A1);
    c.eax = R32(c.ebx + 0x10u);
    c.eax = c.eax | 0x2u;
    W32(c.ebx + 0x134u, 0x405C0008u);
    W32(c.ebx + 0xD4u, 0x1u);
    W32(c.ebx + 0x10u, c.eax);
    c.esi = Pop(c);
    return Ret(c);
}

// SV_LinkEntityThunk (002551C0): a jump to SV_LinkEntity
void SV_LinkEntityThunk(X86Context& c) {
    return Jump(c, 0x002D7FE0);
}

// AnimTree_GetRootDeltaThunk (0025D000): AnimTree_GetTreeRootDelta of the short argument (in: EDI, ESI)
void AnimTree_GetRootDeltaThunk(X86Context& c) {
    c.ecx = uint32_t(R16(c.esp + 0x4u));
    goto loc_002E7520;
loc_002E7520:
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x60u;
    LoadSS(c, 0, R32(0x83EB20u));
    c.eax = 0x1u;
    Push(c, 0x0u);
    Push(c, c.eax);
    W8(0x929CC8u, uint8_t((c.eax & 0xFF)));
    W32(0x92980Cu, c.eax);
    c.eax = c.esp + 0x8u;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    Push(c, c.eax);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    Push(c, c.ecx);
    Push(c, c.edx);
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    CallAt(c, 0x002E67D0, 0x002E7586);
    c.esp = c.esp + 0x14u;
    c.eax = c.esp;
    Push(c, c.eax);
    c.ecx = c.esp + 0x24u;
    CallAt(c, 0x0001C890, 0x002E7596);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.edi, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    W32(c.edi + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.esi, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.esi + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_PlayFxAtTag (00266CD0): an effect command (FXCmd_Type8AtTag, kind 0x21) at the entity's model tag with the
// vector argument and a default color; -1 when that fails (in: EAX, XMM0)
void G_PlayFxAtTag(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x30u;
    c.ecx = R32(c.eax + 0x248u);
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x178u)))));
    c.ecx = R32(c.edx * 4 + 0x950A28u);
    c.edx = R32(c.ebp + 0x8u);
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.edx = R32(0x82E290u);
    W32(c.esp + 0x10u, c.edx);
    c.edx = R32(0x82E294u);
    W32(c.esp + 0x14u, c.edx);
    c.edx = R32(0x82E298u);
    W32(c.esp + 0x18u, c.edx);
    c.edx = R32(0x82E29Cu);
    W32(c.esp + 0x1Cu, c.edx);
    c.edx = R32(c.ebp + 0xCu);
    W32(c.esp + 0x20u, c.edx);
    c.edx = c.esp;
    Push(c, c.edx);
    Push(c, 0x21u);
    Push(c, c.ecx);
    c.ecx = R32(c.ebp + 0x10u);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x002A5C40, 0x00266D36);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        c.eax = c.eax | 0xFFFFFFFFu;
    }
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_TouchIfNear (00267A50): when the other entity is set and the squared distance between the two is below 0x83EB40,
// 1; else 0x262E00 with the argument (in: ECX)
void G_TouchIfNear(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x10u;
    c.eax = R32(c.ecx + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    if (c.eax != 0) {
        c.edx = R32(c.ecx);
        c.eax = R32(c.eax);
        { uint32_t ea = (uint32_t)(c.edx + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
        { uint32_t ea = (uint32_t)(c.eax + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }
        c.xmm[1] = c.xmm[0];
        c.xmm[2] = c.xmm[0];
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
        LoadSS(c, 0, R32(c.esp));
        if (!(c.xmm[0].f[0] >= F(0x83EB40u))) goto loc_00267AAC;
    }
    c.eax = 0x1u;
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_00267AAC:
    Push(c, c.ecx);
    c.ecx = R32(c.ebp + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x00262E00, 0x00267AB6);
    c.esp = c.esp + 0x8u;
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00200060) { decomp::Actor_SentientIndexPart(ctx); }
DECOMP_FUNC(00201410) { decomp::Actor_RecordSentientPositionThunk1(ctx); }
DECOMP_FUNC(00201420) { decomp::Actor_RecordSentientPositionThunk2(ctx); }
DECOMP_FUNC(00202B90) { decomp::Actor_RecordSentientPositionThunk3(ctx); }
DECOMP_FUNC(00205D80) { decomp::BadPlace_AddFromArgs(ctx); }
DECOMP_FUNC(00206020) { decomp::BadPlace_AddRecord(ctx); }
DECOMP_FUNC(0020F800) { decomp::Actor_PopEcxReturn(ctx); }
DECOMP_FUNC(002120F0) { decomp::Actor_GetLookAheadOrSight(ctx); }
DECOMP_FUNC(0021DA00) { decomp::Actor_EnemyLastKnownCheckPart(ctx); }
DECOMP_FUNC(0021E7C0) { decomp::Actor_TryStartAimState(ctx); }
DECOMP_FUNC(00220C00) { decomp::Actor_GrenadeThinkPart(ctx); }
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
DECOMP_FUNC(00223020) { decomp::FS_ReadItems(ctx); }
DECOMP_FUNC(002237F0) { decomp::FS_CallWithArg(ctx); }
DECOMP_FUNC(002239B0) { decomp::Sys_RegisterExitHandler(ctx); }
DECOMP_FUNC(00223AE0) { decomp::Live_RefreshSessionTwice(ctx); }
DECOMP_FUNC(00224490) { decomp::Live_CreateStreamReader(ctx); }
DECOMP_FUNC(00224B10) { decomp::Live_CreateStreamReader2(ctx); }
DECOMP_FUNC(002250D0) { decomp::Vehicle_Thunk_B31F0(ctx); }
DECOMP_FUNC(00225420) { decomp::Phys_FillContactRecord(ctx); }
DECOMP_FUNC(00225510) { decomp::Vehicle_Thunk_B41A0(ctx); }
DECOMP_FUNC(00225960) { decomp::Phys_DetachBody(ctx); }
DECOMP_FUNC(002259D0) { decomp::Vehicle_SetWheelState(ctx); }
DECOMP_FUNC(00225A30) { decomp::Vehicle_SetField1D30(ctx); }
DECOMP_FUNC(00225BC0) { decomp::Vehicle_GetSpeedFactor(ctx); }
DECOMP_FUNC(002260C0) { decomp::Phys_SwapVectorsScratch(ctx); }
DECOMP_FUNC(0022D3E0) { decomp::Phys_SetPoseFromBody(ctx); }
DECOMP_FUNC(0022EBD0) { decomp::Vehicle_UpdateThenTick(ctx); }
DECOMP_FUNC(00231710) { decomp::Phys_ApplyPendingDetach(ctx); }
DECOMP_FUNC(00234500) { decomp::FX_RegisterSystemPart(ctx); }
DECOMP_FUNC(00234B10) { decomp::FX_ResetParticleSystemThunk1(ctx); }
DECOMP_FUNC(00234C80) { decomp::R_SetGlobal8DB1A8(ctx); }
DECOMP_FUNC(00234C90) { decomp::R_ReturnZero_234C90(ctx); }
DECOMP_FUNC(00235270) { decomp::R_SetFogScale(ctx); }
DECOMP_FUNC(00235AA0) { decomp::R_SubtractHeader(ctx); }
DECOMP_FUNC(00235AB0) { decomp::R_ClearRecord18(ctx); }
DECOMP_FUNC(00236250) { decomp::R_ClearField108(ctx); }
DECOMP_FUNC(002363B0) { decomp::R_GetByte2F(ctx); }
DECOMP_FUNC(002363C0) { decomp::R_GetFirstWord_2363C0(ctx); }
DECOMP_FUNC(002363E0) { decomp::R_NoMoreSurfaces_GetName(ctx); }
DECOMP_FUNC(002363F0) { decomp::R_ReturnZero_2363F0(ctx); }
DECOMP_FUNC(00236400) { decomp::R_ReturnZero_236400(ctx); }
DECOMP_FUNC(00236450) { decomp::R_ReturnOne_236450(ctx); }
DECOMP_FUNC(00236470) { decomp::R_GetByte2E(ctx); }
DECOMP_FUNC(002365A0) { decomp::R_GetShort06(ctx); }
DECOMP_FUNC(002365B0) { decomp::R_GetField18(ctx); }
DECOMP_FUNC(002365C0) { decomp::R_GetField24(ctx); }
DECOMP_FUNC(002365D0) { decomp::R_GetField20(ctx); }
DECOMP_FUNC(00236650) { decomp::R_GetByte00(ctx); }
DECOMP_FUNC(00236660) { decomp::R_GetShort04(ctx); }
DECOMP_FUNC(00236670) { decomp::R_GetShort02(ctx); }
DECOMP_FUNC(00236680) { decomp::R_NoSurfaces_GetName(ctx); }
DECOMP_FUNC(002366A0) { decomp::R_ReturnZero_2366A0(ctx); }
DECOMP_FUNC(002366B0) { decomp::R_SetGlobal95F6A8(ctx); }
DECOMP_FUNC(002366C0) { decomp::R_SetXModelCheckCvar(ctx); }
DECOMP_FUNC(00236A90) { decomp::R_SetWorldFogEnabled(ctx); }
DECOMP_FUNC(00238190) { decomp::XAnim_CloneParts(ctx); }
DECOMP_FUNC(002381F0) { decomp::Quat_UnpackW1(ctx); }
DECOMP_FUNC(00238240) { decomp::Quat_UnpackW3(ctx); }
DECOMP_FUNC(00238300) { decomp::Color_PackFloat4(ctx); }
DECOMP_FUNC(00238720) { decomp::Z_FreeThunk_238720(ctx); }
DECOMP_FUNC(00238730) { decomp::Mem_AllocZeroed_238730(ctx); }
DECOMP_FUNC(0023B0C0) { decomp::Res_Destruct_23B0C0(ctx); }
DECOMP_FUNC(0023B0D0) { decomp::Res_Construct_23B0D0(ctx); }
DECOMP_FUNC(0023B110) { decomp::Res_Destruct_23B110(ctx); }
DECOMP_FUNC(0023B120) { decomp::Res_Construct_23B120(ctx); }
DECOMP_FUNC(0023B3E0) { decomp::Res_Construct_23B3E0(ctx); }
DECOMP_FUNC(0023B6C0) { decomp::FX_ResetParticleSystemThunk2(ctx); }
DECOMP_FUNC(0023C2D0) { decomp::FX_FreeEffectListThunk(ctx); }
DECOMP_FUNC(0023C2E0) { decomp::FX_Restart(ctx); }
DECOMP_FUNC(0023F0C0) { decomp::RE_BeginRegistration(ctx); }
DECOMP_FUNC(00247150) { decomp::FX_NewTagOrigin(ctx); }
DECOMP_FUNC(00247C70) { decomp::R_ClearGlobal94D4D8(ctx); }
DECOMP_FUNC(00248350) { decomp::Zlib_Uncompress(ctx); }
DECOMP_FUNC(00248370) { decomp::Zlib_Compress(ctx); }
DECOMP_FUNC(002483A0) { decomp::R_SetGlobal8DB08C(ctx); }
DECOMP_FUNC(00248450) { decomp::R_ReturnZeroShort(ctx); }
DECOMP_FUNC(00248610) { decomp::R_ReturnZero_248610(ctx); }
DECOMP_FUNC(002488C0) { decomp::R_ReturnZero_2488C0(ctx); }
DECOMP_FUNC(00248A70) { decomp::Vehicle_GetDefTable(ctx); }
DECOMP_FUNC(00248B40) { decomp::G_GetFrameStamp(ctx); }
DECOMP_FUNC(00248B50) { decomp::Vehicle_GetHandle950230(ctx); }
DECOMP_FUNC(00248B60) { decomp::Vehicle_ClearHandles(ctx); }
DECOMP_FUNC(00248B80) { decomp::R_ClearFirstWord_248B80(ctx); }
DECOMP_FUNC(00248C30) { decomp::Vehicle_GetDef95C0B0(ctx); }
DECOMP_FUNC(00248EC0) { decomp::Vehicle_GetPartPtr(ctx); }
DECOMP_FUNC(00248F40) { decomp::Vehicle_ClearByte01(ctx); }
DECOMP_FUNC(00249E10) { decomp::Vehicle_FreeTables(ctx); }
DECOMP_FUNC(00249E60) { decomp::Vehicle_FindDefIndexThunk(ctx); }
DECOMP_FUNC(0024B080) { decomp::Scr_FreeStringThunk(ctx); }
DECOMP_FUNC(0024B090) { decomp::Scr_SetStringCopy(ctx); }
DECOMP_FUNC(0024C9C0) { decomp::G_ClearEntityLists(ctx); }
DECOMP_FUNC(0024D5D0) { decomp::Scr_CallWithArg_24D5D0(ctx); }
DECOMP_FUNC(0024D760) { decomp::G_ReleaseClientEntity(ctx); }
DECOMP_FUNC(0024E1B0) { decomp::G_FreeFieldStrings_82FB70(ctx); }
DECOMP_FUNC(0024E1C0) { decomp::G_FreeFieldStrings_82FDC0(ctx); }
DECOMP_FUNC(0024FCC0) { decomp::Turret_PickIdleTarget(ctx); }
DECOMP_FUNC(00250CD0) { decomp::G_RegisterStatusbarCvar(ctx); }
DECOMP_FUNC(00251810) { decomp::G_SetPlayerHealth(ctx); }
DECOMP_FUNC(002547D0) { decomp::Scr_MakeNamedString(ctx); }
DECOMP_FUNC(00255150) { decomp::G_InitMover(ctx); }
DECOMP_FUNC(002551C0) { decomp::SV_LinkEntityThunk(ctx); }
DECOMP_FUNC(0025D000) { decomp::AnimTree_GetRootDeltaThunk(ctx); }
DECOMP_FUNC(00266CD0) { decomp::G_PlayFxAtTag(ctx); }
DECOMP_FUNC(00267A50) { decomp::G_TouchIfNear(ctx); }
