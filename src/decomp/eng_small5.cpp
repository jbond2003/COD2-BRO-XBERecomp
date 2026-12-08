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
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// AnglesToAxisArgs (002A4600): AnglesToAxis of ecx into eax
void AnglesToAxisArgs(X86Context& c) {
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002A2AF0, 0x002A4607);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// FxParticleComponent_Init (002A4B50): the particle component (esi) set up from the defaults at 0x9717F0, its name
// hashed (0x971800), then updated (in: ESI)
void FxParticleComponent_Init(X86Context& c) {
    LoadSS(c, 0, R32(0x9717FCu));
    c.eax = R32(0x9717F8u);
    c.ecx = R32(0x9717F4u);
    c.edx = R32(0x9717F0u);
    Push(c, c.edi);
    c.edi = 0u;
    W32(c.esi + 0xCu, c.edi);
    W16(c.esi + 0x2Au, uint16_t((c.edi & 0xFFFF)));
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x8u, c.edx);
    W32(c.esi + 0xCu, c.ecx);
    W32(c.esi + 0x10u, c.eax);
    W32(c.esi + 0x14u, c.edi);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W16(c.esi + 0x28u, uint16_t((c.edi & 0xFFFF)));
    W32(c.esi + 0x4u, c.edi);
    W16(c.esi + 0x2Au, uint16_t((c.edi & 0xFFFF)));
    W32(c.esi, 0x8375E0u);
    c.edx = R32(0x971800u);
    CallAt(c, 0x00292FE0, 0x002A4BA8);
    Push(c, c.edi);
    c.ecx = c.esi;
    W32(c.esi + 0x4u, c.eax);
    W32(c.esi + 0x2Cu, c.edi);
    CallAt(c, 0x002A46D0, 0x002A4BB6);
    c.eax = c.esi;
    c.edi = Pop(c);
    return Ret(c);
}

// CG_TimeSeconds (002A7D80): the client time (0x97253C) in seconds, in xmm0
void CG_TimeSeconds(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    return Ret(c);
}

// Vec4Copy (002A7EE0): the four words at ecx copied to eax (in: ECX, EAX)
void Vec4Copy(X86Context& c) {
    c.edx = R32(c.ecx);
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.edx);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.eax + 0xCu, c.ecx);
    return Ret(c);
}

// Vec4Set (002A7F00): the four floats xmm0 and the three arguments stored at eax (ret 0xC) (in: EAX, XMM0)
void Vec4Set(X86Context& c) {
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    return Ret(c, 0xC);
}

// G_EntityDrawnThisFrame (002A8010): 1 when the entity's model (+0x250) was stamped this frame (+0xFC against
// 0x985414), else 0 (in: EAX)
void G_EntityDrawnThisFrame(X86Context& c) {
    c.eax = R32(c.eax + 0x250u);
    if (c.eax != 0) {
        c.edx = R32(c.eax + 0xFCu);
        c.eax = R32(0x985414u);
        c.ecx = 0u;
        SetLow8(c.ecx, (c.edx == c.eax) ? 1u : 0u);
        SetLow8(c.eax, (c.ecx & 0xFF));
        return Ret(c);
    }
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// G_TeamsDiffer (002A8040): 1 when neither sentient's team (+0x244, its +4) is 3 and the two differ, else 0 (in:
// EAX, EDX)
void G_TeamsDiffer(X86Context& c) {
    c.ecx = R32(c.eax + 0x244u);
    c.eax = R32(c.ecx + 0x4u);
    if (c.eax == 0x3u) goto loc_002A8066;
    c.ecx = R32(c.edx + 0x244u);
    c.ecx = R32(c.ecx + 0x4u);
    if (c.ecx == 0x3u) goto loc_002A8066;
    c.edx = 0u;
    SetLow8(c.edx, (c.eax != c.ecx) ? 1u : 0u);
    SetLow8(c.eax, (c.edx & 0xFF));
    return Ret(c);
loc_002A8066:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// G_EntityTypeName (002A8070): the name of the entity's type (first byte, below 0x11) from 0x8D5090, else a warning
// text (in: EAX)
void G_EntityTypeName(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.eax)));
    if ((c.eax & 0xFF) < 0x11u) {
        c.ecx = (c.eax & 0xFF);
        c.eax = R32(c.ecx * 4 + 0x8D5090u);
        return Ret(c);
    }
    c.eax = 0x832838u;
    return Ret(c);
}

// G_IsLinkedTo (002A8150): 1 when the entity's link (+0x3CC) points at the argument, else 0 (in: EAX)
void G_IsLinkedTo(X86Context& c) {
    c.eax = R32(c.eax + 0x3CCu);
    if (c.eax == 0) goto loc_002A8168;
    c.ecx = R32(c.eax);
    if (c.ecx != R32(c.esp + 0x4u)) goto loc_002A8168;
    c.eax = 0x1u;
    return Ret(c);
loc_002A8168:
    c.eax = 0u;
    return Ret(c);
}

// G_CopySoundParams (002A8200): the sound fields +0x10, +0x14 and the shorts +0x18, +0x1A copied from ecx to eax
// (in: ECX, EAX)
void G_CopySoundParams(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);
    W32(c.eax + 0x10u, c.edx);
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x18u)));
    W16(c.eax + 0x18u, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(c.ecx + 0x14u);
    W32(c.eax + 0x14u, c.edx);
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x1Au)));
    W16(c.eax + 0x1Au, uint16_t((c.ecx & 0xFFFF)));
    return Ret(c);
}

// G_SetSoundParam18ForSlot (002A8220): the +0x18 float of slot ecx in the current table (0x928588) set from xmm0
// (in: ECX, XMM0)
void G_SetSoundParam18ForSlot(X86Context& c) {
    c.eax = R32(0x928588u);
    c.eax = uint32_t(R16(c.eax + c.ecx * 2 + 0x18u));
    c.edx = c.eax + c.eax * 2;
    c.edx = c.edx << 4u;
    W32(c.edx + 0x965D18u, c.xmm[0].u[0]);
    return Ret(c);
}

// G_ClearSoundParams (002A8240): the sound fields +0x10, +0x14 and the shorts +0x18, +0x1A of eax cleared (in: EAX)
void G_ClearSoundParams(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    c.ecx = 0u;
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    W16(c.eax + 0x18u, uint16_t((c.ecx & 0xFFFF)));
    W32(c.eax + 0x14u, c.xmm[0].u[0]);
    W16(c.eax + 0x1Au, uint16_t((c.ecx & 0xFFFF)));
    return Ret(c);
}

// G_GetSoundParam14Reg (002A82E0): the +0x14 float of slot eax in ecx's table, 0.0 for none (in: EAX, ECX)
void G_GetSoundParam14Reg(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    if ((c.eax & 0xFFFF) != 0) {
        c.eax = (c.eax & 0xFFFF);
        c.edx = c.eax + c.eax * 2;
        c.edx = c.edx << 4u;
        LoadSS(c, 0, R32(c.edx + 0x965D14u));
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// G_GetSoundParam00Reg (002A8300): the first float of slot eax in ecx's table, 0.0 for none (in: EAX, ECX)
void G_GetSoundParam00Reg(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    if ((c.eax & 0xFFFF) != 0) {
        c.eax = (c.eax & 0xFFFF);
        c.edx = c.eax + c.eax * 2;
        c.edx = c.edx << 4u;
        LoadSS(c, 0, R32(c.edx + 0x965D00u));
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// ReadVec3FromStream (002A8490): three floats read from the stream pointer at eax (advanced) into ecx (in: EAX, ECX)
void ReadVec3FromStream(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(c.eax);
    Push(c, c.esi);
    c.esi = R32(c.edx);
    c.edx = c.edx + 0x4u;
    W32(c.eax, c.edx);
    W32(c.esp + 0x4u, c.esi);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.ecx, c.xmm[0].u[0]);
    c.edx = R32(c.eax);
    c.esi = R32(c.edx);
    W32(c.esp + 0x4u, c.esi);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.edx = c.edx + 0x4u;
    W32(c.eax, c.edx);
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    c.edx = R32(c.eax);
    c.esi = R32(c.edx);
    W32(c.esp + 0x4u, c.esi);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.edx = c.edx + 0x4u;
    W32(c.eax, c.edx);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Table_GetOrDefault (002A8680): entry ecx of the table (+0xC) when it has one (+4) and its flag (+0x10) is set,
// else the default 0x8FEF0C (in: EAX, ECX)
void Table_GetOrDefault(X86Context& c) {
    c.edx = R32(c.eax + 0x4u);
    if (c.edx != 0) {
        c.edx = R32(c.eax + 0x10u);
        if (R32(c.edx + c.ecx * 4) != 0x0u) goto loc_002A8696;
    }
    c.eax = R32(0x8FEF0Cu);
    return Ret(c);
loc_002A8696:
    c.eax = R32(c.eax + 0xCu);
    c.eax = R32(c.eax + c.ecx * 4);
    return Ret(c);
}

// SL_AddRefIndex (002A86A0): the script string slot eax (0..1023, an error otherwise) of 0x964CE0 given a reference
// (0x11D600) (in: EAX)
void SL_AddRefIndex(X86Context& c) {
    if (int32_t(c.eax) >= 0) {
        if (int32_t(c.eax) < int32_t(0x400u)) goto loc_002A86BB;
    }
    Push(c, c.eax);
    Push(c, 0x832D34u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002A86B8);
    c.esp = c.esp + 0xCu;
loc_002A86BB:
    c.eax = c.eax * 4 + 0x964CE0u;
    Push(c, c.eax);
    CallAt(c, 0x0011D600, 0x002A86C8);
    return Ret(c);
}

// Com_ClearState (002A8920): 0x93EF68 and 0x929C00 cleared
void Com_ClearState(X86Context& c) {
    c.eax = 0u;
    W8(0x93EF68u, uint8_t((c.eax & 0xFF)));
    W32(0x929C00u, c.eax);
    return Ret(c);
}

// Com_CountRecords (002A8930): the number of 28-byte records between 0x95FEFC and 0x95FF00, 0 when there is no list
// (in: EDX)
void Com_CountRecords(X86Context& c) {
    c.eax = R32(0x95FEFCu);
    if (c.eax == 0) {
        return Ret(c);
    }
    c.ecx = R32(0x95FF00u);
    c.ecx = c.ecx - c.eax;
    c.eax = 0x92492493u;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    return Ret(c);
}

// IsDoubleByteLead (002A8B60): 1 when al is 0xA1..0xF7 and cl 0xA1..0xFE, else 0 (in: EAX, ECX)
void IsDoubleByteLead(X86Context& c) {
    if ((c.eax & 0xFF) < 0xA1u) goto loc_002A8B78;
    if ((c.eax & 0xFF) > 0xF7u) goto loc_002A8B78;
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002A8B78;
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002A8B78;
    c.eax = 0x1u;
    return Ret(c);
loc_002A8B78:
    c.eax = 0u;
    return Ret(c);
}

// Com_GetModeName (002A8C80): entry eax (0..13) of the table at 0x8D4CA8 (8 bytes each), else the first (in: EAX)
void Com_GetModeName(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_002A8C91;
    if (int32_t(c.eax) >= int32_t(0xEu)) goto loc_002A8C91;
    c.eax = R32(c.eax * 8 + 0x8D4CA8u);
    return Ret(c);
loc_002A8C91:
    c.eax = R32(0x8D4CA8u);
    return Ret(c);
}

// SV_GetSnapshotNum (002A8CA0): +0x20 of 0x93F7FC
void SV_GetSnapshotNum(X86Context& c) {
    c.eax = R32(0x93F7FCu);
    c.eax = R32(c.eax + 0x20u);
    return Ret(c);
}

// List_AppendPair (002A8CD0): edx at +0x10 and the argument at +0x19C of slot +0xC of the list at eax, then the
// count raised (ret 4) (in: EAX, EDX)
void List_AppendPair(X86Context& c) {
    c.ecx = R32(c.eax + 0xCu);
    W32(c.eax + c.ecx * 4 + 0x10u, c.edx);
    c.ecx = R32(c.eax + 0xCu);
    c.edx = R32(c.esp + 0x4u);
    W32(c.eax + c.ecx * 4 + 0x19Cu, c.edx);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);
    return Ret(c, 0x4);
}

// Table_SetSlot (002A8D10): slot (argument) (+4) of the table at eax set to ecx (ret 4) (in: EAX, ECX)
void Table_SetSlot(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);
    W32(c.eax + c.edx * 4 + 0x4u, c.ecx);
    return Ret(c, 0x4);
}

// ToggleByte1A4 (002A8DD0): the flag byte +0x1A4 of eax toggled (in: ECX, EAX)
void ToggleByte1A4(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1A4u)));
    SetLow8(c.ecx, ((c.ecx & 0xFF) == 0) ? 1u : 0u);
    W8(c.eax + 0x1A4u, uint8_t((c.ecx & 0xFF)));
    return Ret(c);
}

// AxisMultiplyVec (002A8EE0): the vector at eax through the axis rows at ecx+0xC, +0x18, +0x24, into edx (in: ECX,
// EAX, EDX)
void AxisMultiplyVec(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x24u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x28u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// AxisInvTransformPoint (002A8F60): the point at edx less the origin at eax through the axis rows at eax+0xC, into
// ecx (in: EDX, EAX, ECX)
void AxisInvTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);
    LoadSS(c, 2, R32(c.edx + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);
    LoadSS(c, 3, R32(c.eax + 0x14u));
    LoadSS(c, 4, R32(c.eax + 0x10u));
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0xCu));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x20u));
    LoadSS(c, 4, R32(c.eax + 0x1Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0x18u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x2Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x28u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x24u));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);
    return Ret(c);
}

// AxisTransposeMultiplyVec (002A9000): the vector at eax through the transposed axis at ecx+0xC, into edx (in: ECX,
// EAX, EDX)
void AxisTransposeMultiplyVec(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x24u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x28u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// AxisTransformPoint (002A9080): the point at ecx through the transposed axis at eax+0xC plus the origin at eax,
// into edx (in: EAX, ECX, EDX)
void AxisTransformPoint(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x24u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x28u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x4u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x2Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x8u);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// DebugPoints_Add (002A9390): the point (xmm0 and two arguments) stored in the ring of 8 at 0x98B320 (index
// 0x98B380) (in: XMM0)
void DebugPoints_Add(X86Context& c) {
    c.ecx = R32(0x98B380u);
    c.eax = c.ecx + c.ecx * 2;
    c.eax = c.eax * 4 + 0x98B320u;
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.ecx = c.ecx + 1u;
    c.ecx = c.ecx & 0x7u;
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(0x98B380u, c.ecx);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// Q_stricmpnArgs (002A95B0): Q_stricmpn with edx, ecx and eax
void Q_stricmpnArgs(X86Context& c) {
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x000441C0, 0x002A95B8);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Q_strncpyz (002A95C0): at most esi less 1 characters of ecx copied into edi, terminated (in: ESI, EDI)
void Q_strncpyz(X86Context& c) {
    c.eax = c.esi - 0x1u;
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edi);
    CallAt(c, 0x001EED80, 0x002A95CB);
    c.esp = c.esp + 0xCu;
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));
    return Ret(c);
}

// Q_isalpha (002A9630): 1 for a letter eax, else 0 (in: EAX)
void Q_isalpha(X86Context& c) {
    if (int32_t(c.eax) >= int32_t(0x61u)) {
        if (int32_t(c.eax) <= int32_t(0x7Au)) goto loc_002A9644;
    }
    if (int32_t(c.eax) < int32_t(0x41u)) goto loc_002A964A;
    if (int32_t(c.eax) > int32_t(0x5Au)) goto loc_002A964A;
loc_002A9644:
    c.eax = 0x1u;
    return Ret(c);
loc_002A964A:
    c.eax = 0u;
    return Ret(c);
}

// Q_isupper (002A9650): 1 for 'A'..'Z', else 0 (in: EAX)
void Q_isupper(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x41u)) goto loc_002A9660;
    if (int32_t(c.eax) > int32_t(0x5Au)) goto loc_002A9660;
    c.eax = 0x1u;
    return Ret(c);
loc_002A9660:
    c.eax = 0u;
    return Ret(c);
}

// Q_islower (002A9670): 1 for 'a'..'z', else 0 (in: EAX)
void Q_islower(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x61u)) goto loc_002A9680;
    if (int32_t(c.eax) > int32_t(0x7Au)) goto loc_002A9680;
    c.eax = 0x1u;
    return Ret(c);
loc_002A9680:
    c.eax = 0u;
    return Ret(c);
}

// Q_isprint (002A9690): 1 for 0x20..0x7E, else 0 (in: EAX)
void Q_isprint(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x20u)) goto loc_002A96A0;
    if (int32_t(c.eax) > int32_t(0x7Eu)) goto loc_002A96A0;
    c.eax = 0x1u;
    return Ret(c);
loc_002A96A0:
    c.eax = 0u;
    return Ret(c);
}

// Bit_Clear (002A9850): bit ecx of the array at edx cleared (in: ECX, EDX)
void Bit_Clear(X86Context& c) {
    c.eax = c.ecx;
    c.eax = uint32_t(int32_t(c.eax) >> 5u);
    c.eax = c.edx + c.eax * 4;
    c.ecx = c.ecx & 0x1Fu;
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    c.ecx = R32(c.eax);
    c.edx = ~c.edx;
    c.ecx = c.ecx & c.edx;
    W32(c.eax, c.ecx);
    return Ret(c);
}

// Bit_Set (002A9870): bit ecx of the array at edx set (in: ECX, EDX)
void Bit_Set(X86Context& c) {
    c.eax = c.ecx;
    c.eax = uint32_t(int32_t(c.eax) >> 5u);
    c.eax = c.edx + c.eax * 4;
    c.ecx = c.ecx & 0x1Fu;
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    W32(c.eax, R32(c.eax) | c.edx);
    return Ret(c);
}

// ClampFloat (002A9970): xmm1 clamped to xmm0..the argument (returned in xmm0) (in: XMM0, XMM1)
void ClampFloat(X86Context& c) {
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002A9983;
    LoadSS(c, 0, R32(c.esp + 0x4u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002A9983;
    c.xmm[0] = c.xmm[1];
loc_002A9983:
    return Ret(c);
}

// ColorIndex (002A9990): the digit al less '0', 7 when not 0..9 (in: EAX)
void ColorIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, (c.eax & 0xFF) - 0x30u);
    ua = (c.eax & 0xFF); ub = 0xAu;
    c.eax = (c.eax & 0xFF);
    if (ua >= ub) {
        c.eax = 0x7u;
    }
    return Ret(c);
}

// Parse_RestoreState (002A9B70): the parse state at eax put back into the current parse info (0x8D4CA0) and the line
// into esi (in: EAX, ESI)
void Parse_RestoreState(X86Context& c) {
    c.edx = R32(c.eax);
    c.ecx = R32(0x8D4CA0u);
    W32(c.ecx + 0x80u, c.edx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.esi, c.edx);
    c.edx = R32(c.eax + 0x8u);
    W32(c.ecx + 0x84u, c.edx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.ecx + 0x94u, c.edx);
    c.eax = R32(c.eax + 0x10u);
    W32(c.ecx + 0x98u, c.eax);
    return Ret(c);
}

// Parse_SaveState (002A9BA0): the current parse info's state, and the word the argument points to, saved into eax
// (in: EAX)
void Parse_SaveState(X86Context& c) {
    c.ecx = R32(0x8D4CA0u);
    c.edx = R32(c.ecx + 0x80u);
    W32(c.eax, c.edx);
    c.edx = R32(c.esp + 0x4u);
    c.edx = R32(c.edx);
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.ecx + 0x84u);
    W32(c.eax + 0x8u, c.edx);
    c.edx = R32(c.ecx + 0x94u);
    W32(c.eax + 0xCu, c.edx);
    c.ecx = R32(c.ecx + 0x98u);
    W32(c.eax + 0x10u, c.ecx);
    return Ret(c);
}

// Parse_GetCurrentPos (002A9C60): +0x80 of the current parse info
void Parse_GetCurrentPos(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    c.eax = R32(c.eax + 0x80u);
    return Ret(c);
}

// Parse_SetField90 (002A9C70): +0x90 of the current parse info set to ecx (in: ECX)
void Parse_SetField90(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    W32(c.eax + 0x90u, c.ecx);
    return Ret(c);
}

// Parse_SetField8C (002A9C80): +0x8C of the current parse info set to ecx (in: ECX)
void Parse_SetField8C(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    W32(c.eax + 0x8Cu, c.ecx);
    return Ret(c);
}

// Parse_SetField88 (002A9C90): +0x88 of the current parse info set to ecx (in: ECX)
void Parse_SetField88(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    W32(c.eax + 0x88u, c.ecx);
    return Ret(c);
}

// Com_InitParseInfo (002A9CA0): the parse depth (0x927F54) cleared and the current parse info set to the first
// (0x8D3AE0)
void Com_InitParseInfo(X86Context& c) {
    W32(0x927F54u, 0x0u);
    W32(0x8D4CA0u, 0x8D3AE0u);
    return Ret(c);
}

// Com_EndParseSession (002A9CC0): the parse depth lowered (an error when 0) and the current parse info set to it
void Com_EndParseSession(X86Context& c) {
    c.eax = R32(0x927F54u);
    if (c.eax == 0) {
        Push(c, 0x8338C8u);
        Push(c, c.eax);
        CallAt(c, 0x002938F0, 0x002A9CD4);
        c.esp = c.esp + 0x8u;
    }
    c.eax = c.eax - 1u;
    W32(0x927F54u, c.eax);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x11Cu));
    c.eax = c.eax + 0x8D3AE0u;
    W32(0x8D4CA0u, c.eax);
    return Ret(c);
}

// SetContentsFlags (002A9FC0): bits 0, 1 and 2 of +0x46 of eax set from bits 4, 3 and 2 of ecx's +0x2C (nothing for
// no ecx) (in: ECX, EAX, EBX)
void SetContentsFlags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx == 0) goto loc_002A9FFB;
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x10u) != 0) {
        W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) | 0x1u));
        goto loc_002A9FD4;
    }
    W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) & 0xFEu));
loc_002A9FD4:
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x8u) != 0) {
        W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) | 0x2u));
        goto loc_002A9FE4;
    }
    W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) & 0xFDu));
loc_002A9FE4:
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x2Cu)));
    c.edx = 0x4u;
    ua = (c.edx & 0xFF); ub = (c.ebx & 0xFF);
    c.ebx = Pop(c);
    if ((ua & ub) != 0) {
        W16(c.eax + 0x46u, uint16_t(uint32_t(R16(c.eax + 0x46u)) | (c.edx & 0xFFFF)));
        return Ret(c);
    }
    W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) & 0xFBu));
loc_002A9FFB:
    return Ret(c);
}

// ContentsToMask (002AA010): 7 less 1 for bit 2, less 2 for bit 3, less 4 for bit 4 of ecx's +0x2C; 0 for no ecx
// (in: ECX)
void ContentsToMask(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx == 0) {
        c.eax = 0u;
        return Ret(c);
    }
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x2Cu)));
    ua = (c.ecx & 0xFF); ub = 0x4u;
    c.eax = 0x7u;
    if ((ua & ub) != 0) {
        c.eax = 0x6u;
    }
    if (((c.ecx & 0xFF) & 0x8u) != 0) {
        c.eax = c.eax & 0xFFFFFFFDu;
    }
    if (((c.ecx & 0xFF) & 0x10u) != 0) {
        c.eax = c.eax & 0xFFFFFFFBu;
    }
    return Ret(c);
}

// Timer_IsRunning (002AA040): 1 when timer ecx (+0x14) of edx is after the level time, else 0 (in: ECX, EDX)
void Timer_IsRunning(X86Context& c) {
    c.ecx = R32(c.edx + c.ecx * 4 + 0x14u);
    c.edx = R32(0x98540Cu);
    c.eax = 0u;
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edx)) ? 1u : 0u);
    return Ret(c);
}

// Timer_Start5s (002AA060): timer ecx (+0x14) of edx set to the level time plus 5000 (in: ECX, EDX)
void Timer_Start5s(X86Context& c) {
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1388u;
    W32(c.edx + c.ecx * 4 + 0x14u, c.eax);
    return Ret(c);
}

// Timer_CheckOwner (002AA080): 1 when +4 is edx; else, with the argument set, 0 while edx's own timer is running,
// otherwise 1 when +8 has passed (in: EAX, EDX)
void Timer_CheckOwner(X86Context& c) {
    uint32_t ua = 0;
    if (R32(c.eax + 0x4u) == c.edx) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.ecx = R32(c.esp + 0x4u);
    ua = c.ecx;
    c.ecx = R32(0x98540Cu);
    Push(c, c.esi);
    if (ua == 0) goto loc_002AA0A7;
    c.edx = R32(c.edx + 0x4u);
    if (int32_t(c.ecx) > int32_t(R32(c.eax + c.edx * 4 + 0x8u))) goto loc_002AA0A7;
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AA0A7:
    c.esi = R32(c.eax + 0x8u);
    c.edx = 0u;
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);
    c.esi = Pop(c);
    c.eax = c.edx;
    return Ret(c);
}

// CompareY (002AA0F0): -1 when eax's +4 is above ecx's, else 1 (in: EAX, ECX)
void CompareY(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {
        c.eax = c.eax | 0xFFFFFFFFu;
        return Ret(c);
    }
    c.eax = 0x1u;
    return Ret(c);
}

// Record_InitType2 (002AA160): the five words at eax cleared, the first set to 2, 1 returned (in: EAX)
void Record_InitType2(X86Context& c) {
    c.ecx = 0u;
    c.edx = c.eax;
    W32(c.edx, c.ecx);
    W32(c.edx + 0x4u, c.ecx);
    W32(c.edx + 0x8u, c.ecx);
    W32(c.edx + 0xCu, c.ecx);
    W32(c.edx + 0x10u, c.ecx);
    W32(c.eax, 0x2u);
    c.eax = 0x1u;
    return Ret(c);
}

// IsTwo (002AA250): 1 when the argument is 2, else 0
void IsTwo(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.eax = 0u;
    SetLow8(c.eax, (c.ecx == 0x2u) ? 1u : 0u);
    return Ret(c);
}

// MSG_ReadShortRaw (002AA600): two bytes read from the message at eax (+4 data, +0x10 read count), -1 when past its
// size (+0xC) (in: EAX, EDX)
void MSG_ReadShortRaw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.ecx = R32(c.eax + 0x10u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x4u);
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));
    c.ecx = c.ecx + 1u;
    W32(c.eax + 0x10u, c.ecx);
    W8(c.esp + 0x4u, uint8_t((c.edx & 0xFF)));
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.esi * 1)));
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));
    c.edx = R32(c.eax + 0xCu);
    c.ecx = c.ecx + 1u;
    ua = c.ecx; ub = c.edx;
    W32(c.eax + 0x10u, c.ecx);
    c.esi = Pop(c);
    if (int32_t(ua) > int32_t(ub)) {
        W32(c.esp, 0xFFFFFFFFu);
    }
    SetLow16(c.eax, uint32_t(R16(c.esp)));
    c.ecx = Pop(c);
    return Ret(c);
}

// MSG_ReadByteRaw (002AA640): one byte read from the message at ecx, 0xFF when past its size (in: ECX)
void MSG_ReadByteRaw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = R32(c.ecx + 0x4u);
    SetLow8(c.eax, uint32_t(R8(c.edx + c.eax * 1)));
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0xCu);
    c.edx = c.edx + 1u;
    ua = c.edx; ub = c.esi;
    W32(c.ecx + 0x10u, c.edx);
    c.esi = Pop(c);
    if (int32_t(ua) > int32_t(ub)) {
        SetLow8(c.eax, (c.eax & 0xFF) | 0xFFu);
    }
    return Ret(c);
}

// MSG_ReadByteRaw2 (002AA660): one byte read from the message at ecx, 0xFF when past its size (a second copy) (in:
// ECX)
void MSG_ReadByteRaw2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = R32(c.ecx + 0x4u);
    SetLow8(c.eax, uint32_t(R8(c.edx + c.eax * 1)));
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0xCu);
    c.edx = c.edx + 1u;
    ua = c.edx; ub = c.esi;
    W32(c.ecx + 0x10u, c.edx);
    c.esi = Pop(c);
    if (int32_t(ua) > int32_t(ub)) {
        SetLow8(c.eax, (c.eax & 0xFF) | 0xFFu);
    }
    return Ret(c);
}

// MSG_WriteLongRaw (002AA680): the argument's four bytes appended to the message at eax (+4 data, +0xC size) (in:
// EAX, EBX)
void MSG_WriteLongRaw(X86Context& c) {
    c.edx = R32(c.eax + 0xCu);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));
    c.ecx = R32(c.eax + 0xCu);
    c.edx = R32(c.eax + 0x4u);
    c.ebx = R32(c.esp + 0x8u);
    c.ecx = c.ecx + 1u;
    W32(c.eax + 0xCu, c.ecx);
    c.ebx = c.ebx >> 8u;
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));
    c.ebx = R32(c.eax + 0xCu);
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x4u);
    c.ebx = c.ebx + 1u;
    W32(c.eax + 0xCu, c.ebx);
    c.edx = c.edx >> 16u;
    c.ecx = c.ebx;
    W8(c.ecx + c.esi * 1, uint8_t((c.edx & 0xFF)));
    c.esi = R32(c.eax + 0xCu);
    c.esi = c.esi + 1u;
    W32(c.eax + 0xCu, c.esi);
    c.ecx = c.esi;
    c.esi = R32(c.eax + 0x4u);
    W8(c.ecx + c.esi * 1, uint8_t(((c.edx >> 8) & 0xFF)));
    c.ecx = R32(c.eax + 0xCu);
    c.ecx = c.ecx + 1u;
    c.esi = Pop(c);
    W32(c.eax + 0xCu, c.ecx);
    c.ebx = Pop(c);
    return Ret(c);
}

// MSG_WriteShortRaw (002AA730): the argument's two low bytes appended to the message at eax (in: EAX)
void MSG_WriteShortRaw(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.edx = R32(c.eax + 0x4u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0xCu);
    W8(c.edx + c.esi * 1, uint8_t((c.ecx & 0xFF)));
    c.edx = R32(c.eax + 0xCu);
    c.esi = R32(c.eax + 0x4u);
    c.edx = c.edx + 1u;
    W32(c.eax + 0xCu, c.edx);
    W8(c.edx + c.esi * 1, uint8_t(((c.ecx >> 8) & 0xFF)));
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);
    c.esi = Pop(c);
    return Ret(c);
}

// MSG_WriteByteRaw (002AA780): the argument's low byte appended to the message at eax (in: EAX, EBX)
void MSG_WriteByteRaw(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.eax + 0xCu);
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);
    c.ebx = Pop(c);
    return Ret(c);
}

// MSG_WriteByteRaw2 (002AA7A0): the argument's low byte appended to the message at eax (a second copy) (in: EAX,
// EBX)
void MSG_WriteByteRaw2(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.eax + 0xCu);
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);
    c.ebx = Pop(c);
    return Ret(c);
}

// MSG_ReadByteNoCheck (002AA7C0): one byte read from the message at ecx, no size check (in: ECX)
void MSG_ReadByteNoCheck(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);
    c.eax = R32(c.ecx + 0x4u);
    c.eax = uint32_t(R8(c.eax + c.edx * 1));
    c.edx = c.edx + 1u;
    W32(c.ecx + 0x10u, c.edx);
    return Ret(c);
}

// MSG_WriteByteRaw3 (002AA7D0): the argument's low byte appended to the message at eax (a third copy) (in: EAX, EBX)
void MSG_WriteByteRaw3(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.eax + 0xCu);
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);
    c.ebx = Pop(c);
    return Ret(c);
}

// SV_InitMessageBuffers (002AAC00): the two 8 KB message buffers (0x92BF90 at 0x935328, 0x929CE0 at 0x929C10) set up
// empty
void SV_InitMessageBuffers(X86Context& c) {
    c.ecx = 0x2000u;
    c.eax = 0u;
    W32(0x935328u, 0x92BF90u);
    W32(0x93532Cu, c.ecx);
    W32(0x935330u, c.eax);
    W32(0x929C10u, 0x929CE0u);
    W32(0x929C14u, c.ecx);
    W32(0x929C18u, c.eax);
    return Ret(c);
}

// CL_GetMoveScale (002AAC70): 150 when 0x95BF0C is set, else 16, in xmm0
void CL_GetMoveScale(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95BF0Cu);
    ua = c.eax;
    LoadSS(c, 0, R32(0x83EBF0u));
    if (ua == 0) {
        LoadSS(c, 0, R32(0x83EBB8u));
    }
    return Ret(c);
}

// SV_GetGameField08 (002AB2D0): +8 of the +4 of 0x95F504
void SV_GetGameField08(X86Context& c) {
    c.eax = R32(0x95F504u);
    c.ecx = R32(c.eax + 0x4u);
    c.eax = R32(c.ecx + 0x8u);
    return Ret(c);
}

// R_GetWorldField58 (002AB320): +0x58 of 0x95F6B8
void R_GetWorldField58(X86Context& c) {
    c.eax = R32(0x95F6B8u);
    c.eax = R32(c.eax + 0x58u);
    return Ret(c);
}

// Com_ErrorBadIndex (002AB330): the fatal error 0x833F88 with eax's first word, -1 returned (in: EAX)
void Com_ErrorBadIndex(X86Context& c) {
    c.ecx = R32(c.eax);
    Push(c, c.ecx);
    Push(c, 0x833F88u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002AB33F);
    c.esp = c.esp + 0xCu;
    c.eax = c.eax | 0xFFFFFFFFu;
    return Ret(c);
}

// CL_IsState2 (002AB3B0): 1 when the client state (0x92BDF0) is 2, else 0
void CL_IsState2(X86Context& c) {
    c.ecx = R32(0x92BDF0u);
    c.eax = 0u;
    SetLow8(c.eax, (c.ecx == 0x2u) ? 1u : 0u);
    return Ret(c);
}

// SCR_AdjustFrom640 (002AB3F0): x and w (eax, esi) scaled by 640 over the screen width (0x92BF3C), y and h (ecx,
// edx) by 480 over the height (0x92BF40); null pointers skipped (in: EAX, ECX, EDX, ESI)
void SCR_AdjustFrom640(X86Context& c) {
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

// CL_ParseServerString (002AB500): a long and a string read from the message (edi); the string kept in the 64-slot
// ring 0x931608 when newer than 0x931600 (in: EAX)
void CL_ParseServerString(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x002AA5B0, 0x002AB509);
    c.esi = c.eax;
    CallAt(c, 0x002AA4F0, 0x002AB510);
    if (int32_t(R32(0x931600u)) < int32_t(c.esi)) {
        W32(0x931600u, c.esi);
        c.esi = c.esi & 0x3Fu;
        Push(c, 0x7Fu);
        c.esi = c.esi << 7u;
        Push(c, c.eax);
        c.esi = c.esi + 0x931608u;
        Push(c, c.esi);
        CallAt(c, 0x001EED80, 0x002AB533);
        c.esp = c.esp + 0xCu;
        W8(c.esi + 0x7Fu, uint8_t(0x0u));
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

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

// Com_NextServerId2 (002AC420): the server id 0x93FC28 raised (1 after a wrap to 0)
void Com_NextServerId2(X86Context& c) {
    W32(0x93FC28u, R32(0x93FC28u) + 1u);
    if (R32(0x93FC28u) == 0) {
        W32(0x93FC28u, 0x1u);
    }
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

// G_ClearField34C (002AC700): +0x34C of eax set to 0.0 and 1 returned in al (in: EAX)
void G_ClearField34C(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x34Cu, c.xmm[0].u[0]);
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// G_IsBelowRank (002AC710): 1 when the rank byte of eax's +0xC8 (0 when out of range) in ecx's table (+0x44, +0x40)
// is below the argument's +0x594, else 0 (ret 4) (in: EAX, ECX)
void G_IsBelowRank(X86Context& c) {
    c.eax = R32(c.eax + 0xC8u);
    if (c.eax >= R32(c.ecx + 0x40u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x44u);
    c.edx = uint32_t(R8(c.ecx + c.eax * 1));
    c.eax = R32(c.esp + 0x4u);
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(R32(c.eax + 0x594u))) ? 1u : 0u);
    return Ret(c, 0x4);
}

// Com_VersionString (002AC740): "%d %s %s" of 4504, the build date and time into 0x934C78, returned
void Com_VersionString(X86Context& c) {
    Push(c, 0x8353DCu);
    Push(c, 0x8353D0u);
    Push(c, 0x1198u);
    Push(c, 0x8353C4u);
    Push(c, 0x934C78u);
    CallAt(c, 0x001EE901, 0x002AC75E);
    c.esp = c.esp + 0x14u;
    c.eax = 0x934C78u;
    return Ret(c);
}

// CL_ClearFlag20 (002ACAF0): bit 5 of +0x2C of the first word of 0x92EFF4 cleared
void CL_ClearFlag20(X86Context& c) {
    c.eax = R32(0x92EFF4u);
    c.eax = R32(c.eax);
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFDFu);
    return Ret(c);
}

// Table_GetWord4D8 (002ACC00): entry ecx of the table at 0x95F4D8 (in: ECX)
void Table_GetWord4D8(X86Context& c) {
    c.eax = R32(0x95F4D8u);
    c.eax = R32(c.eax + c.ecx * 4);
    return Ret(c);
}

// StringOrEmpty (002AD150): eax stored at ecx, or the empty string 0x95F4DD when it is empty (in: EAX, ECX)
void StringOrEmpty(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x0u) {
        W32(c.ecx, 0x95F4DDu);
        return Ret(c);
    }
    W32(c.ecx, c.eax);
    return Ret(c);
}

// Com_GetField20Bits (002AD6B0): bits 20..24 of 0x95FFE4, 0 when bit 13 is set
void Com_GetField20Bits(X86Context& c) {
    c.eax = R32(0x95FFE4u);
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {
        c.eax = 0u;
        return Ret(c);
    }
    c.eax = uint32_t(int32_t(c.eax) >> 20u);
    c.eax = c.eax & 0x1Fu;
    return Ret(c);
}

// Com_GetRecord34 (002AD740): record eax (0..0x95F4D4, an error otherwise) of 52 bytes at 0x96BD10 (in: EAX)
void Com_GetRecord34(X86Context& c) {
    if (int32_t(c.eax) >= 0) {
        if (int32_t(c.eax) <= int32_t(R32(0x95F4D4u))) goto loc_002AD75C;
    }
    Push(c, c.eax);
    Push(c, 0x837524u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002AD759);
    c.esp = c.esp + 0xCu;
loc_002AD75C:
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x34u));
    c.eax = c.eax + 0x96BD10u;
    return Ret(c);
}

// Range_IsValid (002AD7F0): 1 when +4 is set, +0 is 0 and +8 is not negative, else 0 (in: EAX)
void Range_IsValid(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    if (c.ecx == 0) goto loc_002AD809;
    if (R32(c.eax) != 0x0u) goto loc_002AD809;
    c.ecx = R32(c.eax + 0x8u);
    if (int32_t(c.ecx) < 0) goto loc_002AD809;
    c.eax = 0x1u;
    return Ret(c);
loc_002AD809:
    c.eax = 0u;
    return Ret(c);
}

// Fade_Start (002AD850): +0x14 set to xmm0, +0x18 to 0.0 and the state +0x1C to 2 (in: EAX, XMM0)
void Fade_Start(X86Context& c) {
    W32(c.eax + 0x14u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x1Cu, 0x2u);
    W32(c.eax + 0x18u, c.xmm[0].u[0]);
    return Ret(c);
}

// Fill23Words (002AD8A0): the 23 words at ecx set to eax (in: ECX, EAX)
void Fill23Words(X86Context& c) {
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx + 0x10u, c.eax);
    W32(c.ecx + 0x14u, c.eax);
    W32(c.ecx + 0x18u, c.eax);
    W32(c.ecx + 0x1Cu, c.eax);
    W32(c.ecx + 0x20u, c.eax);
    W32(c.ecx + 0x24u, c.eax);
    W32(c.ecx + 0x28u, c.eax);
    W32(c.ecx + 0x2Cu, c.eax);
    W32(c.ecx + 0x30u, c.eax);
    W32(c.ecx + 0x34u, c.eax);
    W32(c.ecx + 0x38u, c.eax);
    W32(c.ecx + 0x3Cu, c.eax);
    W32(c.ecx + 0x40u, c.eax);
    W32(c.ecx + 0x44u, c.eax);
    W32(c.ecx + 0x48u, c.eax);
    W32(c.ecx + 0x4Cu, c.eax);
    W32(c.ecx + 0x50u, c.eax);
    W32(c.ecx + 0x54u, c.eax);
    W32(c.ecx + 0x58u, c.eax);
    return Ret(c);
}

// Snd_GetChannelVolume (002AD990): 1.0 for every channel name (compared with "SFX" and "MUSIC" first; a small number
// counts as "SFX") (in: EAX)
void Snd_GetChannelVolume(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    if (c.esi < 0x10000u) {
        c.esi = 0x83755Cu;
    }
    Push(c, 0x83755Cu);
    Push(c, c.esi);
    CallAt(c, 0x001F1443, 0x002AD9AB);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) {
        Push(c, 0x837554u);
        Push(c, c.esi);
        CallAt(c, 0x001F1443, 0x002AD9BD);
        c.esp = c.esp + 0x8u;
    }
    LoadSS(c, 0, R32(0x83EB20u));
    c.esi = Pop(c);
    return Ret(c);
}

// Effect_InitBase (002AE8C0): the object (eax) registered as a memory context (vtable 0x838220, list 0x9719FC of up
// to 20), then given the vtable 0x832614 and +4, +8 cleared (in: EAX)
void Effect_InitBase(X86Context& c) {
    W32(c.eax, 0x838220u);
    c.ecx = R32(0x9719F8u);
    if (int32_t(c.ecx) < int32_t(0x14u)) {
        W32(c.ecx * 4 + 0x9719FCu, c.eax);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    c.ecx = 0u;
    W32(c.eax, 0x832614u);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    return Ret(c);
}

// DObj_GetBoneBasePoseForEnt (002AE940): DObj_GetBoneBasePose of the entity's DObj (+0x22C) and bone eax (in: ECX)
void DObj_GetBoneBasePoseForEnt(X86Context& c) {
    c.edx = R32(c.ecx + 0x22Cu);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x00237CD0, 0x002AE94D);
    return Ret(c);
}

// G_AddEventToClient (002AE9D0): for a client (+0x23C) and a set ecx: the event byte cl and the argument byte into
// the ring of four (+0xC8, +0xD8; counter +0xC4) (in: EAX, ECX)
void G_AddEventToClient(X86Context& c) {
    c.eax = R32(c.eax + 0x23Cu);
    if (c.eax == 0) goto loc_002AEA0C;
    if (c.ecx == 0) goto loc_002AEA0C;
    c.edx = R32(c.eax + 0xC4u);
    c.ecx = (c.ecx & 0xFF);
    c.edx = c.edx & 0x3u;
    W32(c.eax + c.edx * 4 + 0xC8u, c.ecx);
    c.edx = R32(c.eax + 0xC4u);
    c.ecx = uint32_t(R8(c.esp + 0x4u));
    c.edx = c.edx & 0x3u;
    W32(c.eax + c.edx * 4 + 0xD8u, c.ecx);
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);
loc_002AEA0C:
    return Ret(c);
}

// vtosInt (002AEA10): "(%i %i %i)" of the vector at eax truncated, in the next of eight 32-byte buffers at 0x98B6E8
// (in: EAX)
void vtosInt(X86Context& c) {
    c.ecx = R32(0x98B7E8u);
    c.edx = uint32_t(sse_cvtt(F(c.eax + 0x4u)));
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.edi = c.edi << 5u;
    c.edi = c.edi + 0x98B6E8u;
    c.ecx = c.ecx + 1u;
    c.ecx = c.ecx & 0x7u;
    W32(0x98B7E8u, c.ecx);
    c.ecx = uint32_t(sse_cvtt(F(c.eax + 0x8u)));
    c.eax = uint32_t(sse_cvtt(F(c.eax)));
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, 0x832864u);
    c.esi = 0x20u;
    CallAt(c, 0x002A9460, 0x002AEA4D);
    c.esp = c.esp + 0x10u;
    c.eax = c.edi;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_SetSoundParam18Reg (002AEBD0): the current table (0x928588) set to eax and the +0x18 float of slot ecx from xmm0
// (in: EAX, ECX, XMM0)
void G_SetSoundParam18Reg(X86Context& c) {
    W32(0x928588u, c.eax);
    c.eax = uint32_t(R16(c.eax + c.ecx * 2 + 0x18u));
    c.edx = c.eax + c.eax * 2;
    c.edx = c.edx << 4u;
    W32(c.edx + 0x965D18u, c.xmm[0].u[0]);
    return Ret(c);
}

// G_ResetSoundParamsReg (002AEC80): the record of slot eax in ecx's table, when set: its two floats from xmm0 and
// its two shorts cleared (in: EAX, ECX, XMM0)
void G_ResetSoundParamsReg(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    c.ecx = 0u;
    if ((c.eax & 0xFFFF) != (c.ecx & 0xFFFF)) {
        c.eax = (c.eax & 0xFFFF);
        c.eax = c.eax + c.eax * 2;
        c.eax = c.eax << 4u;
        c.eax = c.eax + 0x965D00u;
        W32(c.eax, c.xmm[0].u[0]);
        W16(c.eax + 0x8u, uint16_t((c.ecx & 0xFFFF)));
        W32(c.eax + 0x4u, c.xmm[0].u[0]);
        W16(c.eax + 0xAu, uint16_t((c.ecx & 0xFFFF)));
    }
    return Ret(c);
}

// XAnim_IsLeaf (002AECB0): 1 when animation eax (0 when out of range) of the tree at ecx has no children (+0x20),
// else 0 (in: EAX, ECX)
void XAnim_IsLeaf(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.edx = 0u;
    SetLow8(c.edx, (uint32_t(R16(c.eax + c.ecx * 1 + 0x20u)) == (c.edx & 0xFFFF)) ? 1u : 0u);
    c.eax = c.edx;
    return Ret(c);
}

// XAnim_GetRootNumChildren (002AEF80): the children count (+0x20) of the first animation of the tree at eax (in:
// EAX)
void XAnim_GetRootNumChildren(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);
    c.eax = uint32_t(R16(c.ecx + 0x20u));
    return Ret(c);
}

// XAnim_GetNoteOffset (002AEFA0): the short +0x36 of animation eax (0 when out of range) of the tree at ecx, plus
// the argument (in: EAX, ECX)
void XAnim_GetNoteOffset(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = uint32_t(R16(c.eax + c.ecx * 1 + 0x36u));
    c.eax = c.eax + R32(c.esp + 0x4u);
    return Ret(c);
}

// XAnim_GetNumChildren (002AEFC0): the short +0x20 of animation eax (0 when out of range) of the tree at ecx (in:
// EAX, ECX)
void XAnim_GetNumChildren(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = uint32_t(R16(c.eax + c.ecx * 1 + 0x20u));
    return Ret(c);
}

// AnimInfo_Clear (002AF060): the index +2 set to -1 and the pointer +4 cleared (in: EAX)
void AnimInfo_Clear(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x4u);
    ua = c.ecx;
    W16(c.eax + 0x2u, uint16_t(0xFFFFu));
    if (ua != 0) {
        W32(c.eax + 0x4u, 0x0u);
    }
    return Ret(c);
}

// Clear8CAndFlag (002AF300): the 0x8C bytes at eax cleared and 0x95F514 zeroed
void Clear8CAndFlag(X86Context& c) {
    Push(c, 0x8Cu);
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x002971A0, 0x002AF30D);
    c.esp = c.esp + 0xCu;
    W32(0x95F514u, 0x0u);
    return Ret(c);
}

// ClearState927C38 (002AF320): the 0x1A4 bytes at 0x927C38 cleared
void ClearState927C38(X86Context& c) {
    Push(c, 0x1A4u);
    Push(c, 0x0u);
    Push(c, 0x927C38u);
    CallAt(c, 0x002971A0, 0x002AF331);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// SV_UnlinkAndClearOwner (002AF340): +0xD0 of eax cleared and the entity unlinked (SV_UnlinkEntity) (in: EAX)
void SV_UnlinkAndClearOwner(X86Context& c) {
    c.eax = c.eax + 0xD0u;
    W32(c.eax, 0x0u);
    return Jump(c, 0x002AACB0);
}

// G_GetDObjFirst (002AF620): the first word of the entity's DObj (+0x22C) (in: EAX)
void G_GetDObjFirst(X86Context& c) {
    c.ecx = R32(c.eax + 0x22Cu);
    c.eax = R32(c.ecx);
    return Ret(c);
}

// G_GetDObjMappedRecord (002AF630): the record of the DObj's first mapped index (+0x60) in its list (+0x20), 0 with
// no list (in: EAX)
void G_GetDObjMappedRecord(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) {
        c.eax = 0u;
        return Ret(c);
    }
    c.edx = uint32_t(R8(c.eax + 0x60u));
    c.edx = c.edx << 6u;
    c.eax = c.edx + c.ecx * 1 + 0x30u;
    return Ret(c);
}

// G_GetDObjNumModels (002AF650): the byte +0x2F of the entity's DObj (in: EAX)
void G_GetDObjNumModels(X86Context& c) {
    c.ecx = R32(c.eax + 0x22Cu);
    c.eax = uint32_t(R8(c.ecx + 0x2Fu));
    return Ret(c);
}

// G_UpdateDObjSkeleton (002AF670): DObj_UpdateSkeletons of the entity's DObj when it has one (in: EAX)
void G_UpdateDObjSkeleton(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x002DF880, 0x002AF680);
        c.ecx = Pop(c);
    }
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

// G_UpdateTimeOfDay (002AF780): the level time of day (hours, minutes, seconds, ms at 0x8DCE58) advanced by the
// frame time (0x8DDAA8 less 0x95FD14), capped at 86400, and split back (0x2A8890)
void G_UpdateTimeOfDay(X86Context& c) {
    c.eax = R32(0x8DCE64u);
    c.ecx = R32(0x8DCE60u);
    LoadSS(c, 1, R32(0x8DDAA8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x95FD14u);
    c.eax = c.eax + c.eax * 2;
    c.edx = c.ecx + c.eax * 8;
    c.ecx = R32(0x8DCE5Cu);
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x3Cu));
    c.eax = R32(0x8DCE58u);
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x3Cu));
    c.edx = c.edx + c.eax;
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x83ED5Cu));
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        c.xmm[0] = c.xmm[1];
    }
    Push(c, 0x8DCE64u);
    Push(c, 0x8DCE60u);
    Push(c, 0x8DCE5Cu);
    Push(c, 0x8DCE58u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    CallAt(c, 0x002A8890, 0x002AF7EB);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Loc_GetFilePath (002AF810): "localizedstrings/<name>" of localized file eax (28-byte records at 0x9600FC), "" when
// out of range (in: EAX, EDX)
void Loc_GetFilePath(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x9600FCu);
    ua = c.edi;
    c.esi = c.eax;
    if (ua == 0) goto loc_002AF869;
    c.ecx = R32(0x960100u);
    c.ecx = c.ecx - c.edi;
    c.eax = 0x92492493u;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    if (c.esi >= c.eax) goto loc_002AF869;
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1Cu));
    c.eax = R32(c.esi + c.edi * 1 + 0x18u);
    c.esi = c.esi + c.edi;
    if (c.eax >= 0x10u) {
        c.esi = R32(c.esi + 0x4u);
        goto loc_002AF853;
    }
    c.esi = c.esi + 0x4u;
loc_002AF853:
    Push(c, c.esi);
    Push(c, 0x833210u);
    Push(c, 0x833208u);
    CallAt(c, 0x002A93D0, 0x002AF863);
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_002AF869:
    c.edi = Pop(c);
    c.eax = 0x82DFEBu;
    c.esi = Pop(c);
    return Ret(c);
}

// Loc_GetFileName (002AF880): the name of localized file eax (inline below 16 characters), "" when out of range (in:
// EAX, EDX)
void Loc_GetFileName(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x9600FCu);
    ua = c.edi;
    c.esi = c.eax;
    if (ua == 0) goto loc_002AF8C7;
    c.ecx = R32(0x960100u);
    c.ecx = c.ecx - c.edi;
    c.eax = 0x92492493u;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    if (c.esi >= c.eax) goto loc_002AF8C7;
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1Cu));
    c.eax = R32(c.esi + c.edi * 1 + 0x18u);
    c.esi = c.esi + c.edi;
    if (c.eax >= 0x10u) {
        c.eax = R32(c.esi + 0x4u);
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.edi = Pop(c);
    c.eax = c.esi + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AF8C7:
    c.edi = Pop(c);
    c.eax = 0x82DFEBu;
    c.esi = Pop(c);
    return Ret(c);
}

// Com_GetRecordName (002AF8D0): the name of record eax (28-byte records at 0x95FEFC, inline below 16 characters), ""
// when out of range (in: EAX, EDX)
void Com_GetRecordName(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x95FEFCu);
    ua = c.edi;
    c.esi = c.eax;
    if (ua == 0) goto loc_002AF917;
    c.ecx = R32(0x95FF00u);
    c.ecx = c.ecx - c.edi;
    c.eax = 0x92492493u;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    if (c.esi >= c.eax) goto loc_002AF917;
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1Cu));
    c.eax = R32(c.esi + c.edi * 1 + 0x18u);
    c.esi = c.esi + c.edi;
    if (c.eax >= 0x10u) {
        c.eax = R32(c.esi + 0x4u);
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.edi = Pop(c);
    c.eax = c.esi + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AF917:
    c.edi = Pop(c);
    c.eax = 0x82DFEBu;
    c.esi = Pop(c);
    return Ret(c);
}

// StdString_CStr (002AF920): a short string's text inline (+8) or its pointer (+8) for 16 characters and more (in:
// EAX)
void StdString_CStr(X86Context& c) {
    if (R32(c.eax + 0x1Cu) >= 0x10u) {
        c.eax = R32(c.eax + 0x8u);
        return Ret(c);
    }
    c.eax = c.eax + 0x8u;
    return Ret(c);
}

// Com_DirNameSkipPath (002AFA10): the path's directory name (Com_DirName), then past its path (COM_SkipPath) (ret 4)
void Com_DirNameSkipPath(X86Context& c) {
    CallAt(c, 0x002A8AE0, 0x002AFA15);
    c.edx = c.eax;
    CallAt(c, 0x002A8A40, 0x002AFA1C);
    return Ret(c, 0x4);
}

// SV_IsNotState9to11 (002AFA20): 0 when 0x93F7FC's +0x20 is 9..11, else 1
void SV_IsNotState9to11(X86Context& c) {
    c.eax = R32(0x93F7FCu);
    c.eax = R32(c.eax + 0x20u);
    if (int32_t(c.eax) < int32_t(0x9u)) goto loc_002AFA35;
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_002AFA35;
    c.eax = 0u;
    return Ret(c);
loc_002AFA35:
    c.eax = 0x1u;
    return Ret(c);
}

// IsShiftJisPair (002AFA60): 1 when ecx is a Shift-JIS double-byte character, else 0 (in: ECX)
void IsShiftJisPair(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) >= 0x81u) {
        if ((c.eax & 0xFF) <= 0x9Fu) goto loc_002AFA75;
    }
    if ((c.eax & 0xFF) < 0xE0u) goto loc_002AFA8C;
    if ((c.eax & 0xFF) > 0xEFu) goto loc_002AFA8C;
loc_002AFA75:
    if ((c.ecx & 0xFF) >= 0x40u) {
        if ((c.ecx & 0xFF) <= 0x7Eu) goto loc_002AFA89;
    }
    if ((c.ecx & 0xFF) < 0x80u) goto loc_002AFA8C;
    if ((c.ecx & 0xFF) > 0xFCu) goto loc_002AFA8C;
loc_002AFA89:
    SetLow8(c.eax, 0x1u);
    return Ret(c);
loc_002AFA8C:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Big5ToIndex (002AFA90): the glyph index of the Big5 character ecx, 0 when it is not one (in: ECX)
void Big5ToIndex(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) >= 0xA1u) {
        if ((c.eax & 0xFF) <= 0xC6u) goto loc_002AFAA5;
    }
    if ((c.eax & 0xFF) < 0xC9u) goto loc_002AFAE2;
    if ((c.eax & 0xFF) > 0xF9u) goto loc_002AFAE2;
loc_002AFAA5:
    if ((c.ecx & 0xFF) >= 0x40u) {
        if ((c.ecx & 0xFF) <= 0x7Eu) goto loc_002AFAB9;
    }
    if ((c.ecx & 0xFF) < 0xA1u) goto loc_002AFAE2;
    if ((c.ecx & 0xFF) > 0xFEu) goto loc_002AFAE2;
loc_002AFAB9:
    c.ecx = c.ecx - 0xA140u;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (c.eax >= 0x60u) {
        c.ecx = c.ecx - 0x20u;
    }
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 5u;
    c.ecx = c.ecx & 0xFFu;
    c.eax = c.eax + c.ecx;
    return Ret(c);
loc_002AFAE2:
    c.eax = 0u;
    return Ret(c);
}

// IsGb2312Pair (002AFAF0): 1 when ecx is a GB2312 double-byte character, else 0 (in: ECX)
void IsGb2312Pair(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) < 0xB0u) goto loc_002AFB0D;
    if ((c.eax & 0xFF) > 0xC8u) goto loc_002AFB0D;
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002AFB0D;
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002AFB0D;
    c.eax = 0x1u;
    return Ret(c);
loc_002AFB0D:
    c.eax = 0u;
    return Ret(c);
}

// MemContext_StoreBlock (002AFBC0): the block ecx stored in slot eax of edx; when it has free space (+0x48), that
// space given to context eax (or none) (MemContext_AddFreeBlock) (in: EAX, EDX, ECX)
void MemContext_StoreBlock(X86Context& c) {
    W32(c.edx + c.eax * 4 + 0x4u, c.ecx);
    c.edx = R32(c.ecx + 0x48u);
    if (c.edx == 0) goto loc_002AFBF5;
    if (int32_t(c.eax) < 0) goto loc_002AFBEA;
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_002AFBEA;
    Push(c, c.esi);
    c.esi = R32(0x95F638u);
    c.eax = R32(c.esi + c.eax * 4 + 0x38u);
    c.esi = Pop(c);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    CallAt(c, 0x0028D860, 0x002AFBE9);
    return Ret(c);
loc_002AFBEA:
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    c.eax = 0u;
    CallAt(c, 0x0028D860, 0x002AFBF5);
loc_002AFBF5:
    return Ret(c);
}

// Ease2MinusAbs (002AFD80): xmm1 times (2 less its absolute value) (in: XMM1)
void Ease2MinusAbs(X86Context& c) {
    Push(c, c.ecx);
    LoadSS(c, 0, R32(0x83EBA8u));
    W32(c.esp, c.xmm[1].u[0]);
    c.eax = R32(c.esp);
    c.eax = c.eax & 0x7FFFFFFFu;
    W32(c.esp, c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.ecx = Pop(c);
    return Ret(c);
}

// Q_isalnum (002B0110): 1 for a letter or digit eax, else 0 (in: EAX)
void Q_isalnum(X86Context& c) {
    if (int32_t(c.eax) >= int32_t(0x61u)) {
        if (int32_t(c.eax) <= int32_t(0x7Au)) goto loc_002B0131;
    }
    if (int32_t(c.eax) >= int32_t(0x41u)) {
        if (int32_t(c.eax) <= int32_t(0x5Au)) goto loc_002B0131;
    }
    if (int32_t(c.eax) >= int32_t(0x30u)) {
        if (int32_t(c.eax) <= int32_t(0x39u)) goto loc_002B0131;
    }
    c.eax = 0u;
    return Ret(c);
loc_002B0131:
    c.eax = 0x1u;
    return Ret(c);
}

// Com_UngetToken (002B05B0): the last token pushed back (an error when it already was), its line restored
void Com_UngetToken(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    c.ecx = R32(c.eax + 0x84u);
    if (c.ecx != 0) {
        Push(c, 0x833898u);
        CallAt(c, 0x002A9C10, 0x002B05C9);
        c.eax = R32(0x8D4CA0u);
        c.ecx = R32(0x92EFECu);
        c.esp = c.esp + 0x4u;
        W32(0x9355D4u, c.ecx);
        W32(c.eax + 0x84u, 0x1u);
        return Ret(c);
    }
    c.edx = R32(0x92EFECu);
    W32(0x9355D4u, c.edx);
    W32(c.eax + 0x84u, 0x1u);
    return Ret(c);
}

// Path_NodeIndexPair (002B0B00): the pair index of the two node references at eax and edx (9-bit offsets into the
// node groups of esi) (in: EDX, EAX, ESI)
void Path_NodeIndexPair(X86Context& c) {
    SetLow16(c.edx, uint32_t(R16(c.edx)));
    c.ecx = 0u;
    SetLow16(c.ecx, uint32_t(R16(c.eax)));
    c.eax = 0u;
    SetLow16(c.eax, (c.ecx & 0xFFFF));
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);
    c.ecx = c.ecx & 0x1FFu;
    c.eax = c.eax - 1u;
    c.eax = (c.eax & 0xFFFF);
    c.eax = R32(c.esi + c.eax * 4 + 0x8u);
    c.eax = R32(c.eax + 0x4u);
    c.eax = c.eax + c.ecx;
    c.ecx = 0u;
    SetLow16(c.ecx, (c.edx & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.edx = c.edx & 0x1FFu;
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ecx + 0x4u)));
    c.eax = c.eax + c.edx;
    return Ret(c);
}

// Path_NodeIndexPairArgs (002B0B50): the same with the group table and the second reference on the stack (ret 8)
// (in: ECX, EAX)
void Path_NodeIndexPairArgs(X86Context& c) {
    SetLow16(c.ecx, uint32_t(R16(c.eax)));
    c.edx = 0u;
    SetLow16(c.edx, (c.ecx & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.ecx = c.ecx & 0x1FFu;
    c.edx = c.edx - 1u;
    c.eax = (c.edx & 0xFFFF);
    c.edx = R32(c.esp + 0x4u);
    c.edx = R32(c.edx + c.eax * 4 + 0x8u);
    c.eax = R32(c.esp + 0x8u);
    c.eax = uint32_t(R16(c.eax));
    c.eax = c.eax & 0x1FFu;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.edx + 0x4u)));
    c.eax = c.eax + c.ecx;
    return Ret(c, 0x8);
}

// PathNode_CanSeeOrSame (002B0DB0): 1 when ecx is eax, else PathNode_CanSee (ret 4) (in: ECX, EAX)
void PathNode_CanSeeOrSame(X86Context& c) {
    if (c.ecx == c.eax) {
        SetLow8(c.eax, 0x1u);
        return Ret(c, 0x4);
    }
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    CallAt(c, 0x002B0D10, 0x002B0DC3);
    return Ret(c, 0x4);
}

// Com_FormatTableName (002B1310): va of 0x833A5C with the name of entry eax (16-byte entries at 0x8D3990) (in: EAX)
void Com_FormatTableName(X86Context& c) {
    c.eax = c.eax << 4u;
    c.eax = R32(c.eax + 0x8D3990u);
    Push(c, c.eax);
    Push(c, 0x833A5Cu);
    CallAt(c, 0x002A93D0, 0x002B1324);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Cmd_TokenizeStringNoIgnore (002B1E40): Cmd_TokenizeString with 0
void Cmd_TokenizeStringNoIgnore(X86Context& c) {
    Push(c, 0x0u);
    CallAt(c, 0x002AA8B0, 0x002B1E47);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ArgvBuffer (002B1E70): argument eax (or "" past the count 0x934248) copied into edi, at most esi less 1
// characters, terminated (in: EAX, ESI, EDI)
void Cmd_ArgvBuffer(X86Context& c) {
    if (c.eax >= R32(0x934248u)) {
        c.ecx = c.esi - 0x1u;
        Push(c, c.ecx);
        c.eax = 0x82DFEBu;
        Push(c, c.eax);
        Push(c, c.edi);
        CallAt(c, 0x001EED80, 0x002B1E88);
        c.esp = c.esp + 0xCu;
        W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));
        return Ret(c);
    }
    c.eax = R32(c.eax * 4 + 0x92DF90u);
    c.ecx = c.esi - 0x1u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x001EED80, 0x002B1EA3);
    c.esp = c.esp + 0xCu;
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));
    return Ret(c);
}

// CM_UnlinkSectorOwner (002B2250): CM_SectorTree_UnlinkOwner_r of eax with the sector tree 0x935664
void CM_UnlinkSectorOwner(X86Context& c) {
    Push(c, 0x935664u);
    Push(c, c.eax);
    CallAt(c, 0x002AB010, 0x002B225B);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Key_GetBindingBuffer (002B2830): key eax's binding (0x93425C; "" for -1) copied into esi, at most edi less 1
// characters; empty when unbound (in: EAX, EDI, ESI)
void Key_GetBindingBuffer(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = 0x82DFEBu;
        goto loc_002B2847;
    }
    c.eax = R32(c.eax * 8 + 0x93425Cu);
    if (c.eax == 0) goto loc_002B285B;
loc_002B2847:
    c.ecx = c.edi - 0x1u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x001EED80, 0x002B2852);
    c.esp = c.esp + 0xCu;
    W8(c.esi + c.edi * 1 - 0x1u, uint8_t(0x0u));
    return Ret(c);
loc_002B285B:
    W8(c.esi, uint8_t(0x0u));
    return Ret(c);
}

// Key_KeynumToStringBuffer (002B2860): the key's name (Key_KeynumToString, edi 1) copied into ebx, at most esi less
// 1 characters (in: ESI, EBX)
void Key_KeynumToStringBuffer(X86Context& c) {
    Push(c, c.edi);
    c.edi = 0x1u;
    CallAt(c, 0x002AB980, 0x002B286B);
    c.ecx = c.esi - 0x1u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.ebx);
    CallAt(c, 0x001EED80, 0x002B2876);
    c.esp = c.esp + 0xCu;
    W8(c.ebx + c.esi * 1 - 0x1u, uint8_t(0x0u));
    c.edi = Pop(c);
    return Ret(c);
}

// CL_AddVdrCommand (002B3270): "vdr" stored in the next slot of the 64-slot command ring 0x92F5FC (counter 0x92F5F4)
void CL_AddVdrCommand(X86Context& c) {
    Push(c, c.esi);
    Push(c, 0x8344B4u);
    CallAt(c, 0x002A93D0, 0x002B327B);
    c.ecx = R32(0x92F5F4u);
    c.ecx = c.ecx + 1u;
    W32(0x92F5F4u, c.ecx);
    c.ecx = c.ecx & 0x3Fu;
    c.ecx = c.ecx << 7u;
    c.ecx = c.ecx + 0x92F5FCu;
    Push(c, 0x7Fu);
    c.esi = c.ecx;
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x001EED80, 0x002B329F);
    c.esp = c.esp + 0x10u;
    W8(c.esi + 0x7Fu, uint8_t(0x0u));
    c.esi = Pop(c);
    return Ret(c);
}

// CL_ForwardCommandToServer (002B3300): unless the command starts with '-' or '+', or the client is disconnected: on
// into CL_AddReliableCommand (with the command name alone when it has no arguments)
void CL_ForwardCommandToServer(X86Context& c) {
    c.ecx = R32(0x934248u);
    if (int32_t(c.ecx) == 0) {
        c.eax = 0x82DFEBu;
        goto loc_002B331B;
    }
    c.eax = R32(0x92DF90u);
    if (uint32_t(R8(c.eax)) == 0x2Du) goto loc_002B3338;
loc_002B331B:
    c.edx = R32(0x92BDF0u);
    if (c.edx == 0) goto loc_002B3338;
    if (uint32_t(R8(c.eax)) == 0x2Bu) goto loc_002B3338;
    if (int32_t(c.ecx) <= int32_t(0x1u)) {
        W32(c.esp + 0x4u, c.eax);
    }
    return Jump(c, 0x002AB8D0);
loc_002B3338:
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

// PM_SetLegsAnimIfChanged (002B4BB0): with legs animation allowed (+0xA): animation ecx (0x17 for none while the
// view is above 0.9) started when it differs from the current one (in: EDX, ECX)
void PM_SetLegsAnimIfChanged(X86Context& c) {
    c.eax = R32(0x92EFF4u);
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xAu)));
    if ((c.edx & 0xFF) == 0) goto loc_002B4BEF;
    if (c.ecx != 0) goto loc_002B4BD8;
    c.edx = R32(c.eax);
    LoadSS(c, 0, R32(c.edx + 0x88u));
    if (!(c.xmm[0].f[0] > F(0x83EC18u))) goto loc_002B4BD8;
    c.ecx = 0x17u;
loc_002B4BD8:
    c.eax = R32(c.eax);
    c.edx = R32(c.eax + 0x4ECu);
    c.edx = c.edx & 0xFFFFFDFFu;
    if (c.edx == c.ecx) goto loc_002B4BEF;
    return Jump(c, 0x002AC7E0);
loc_002B4BEF:
    return Ret(c);
}

// BG_GetWeaponField6EC (002B4BF0): +0x6EC of weapon ecx's definition (0x95F4D8) (in: ECX)
void BG_GetWeaponField6EC(X86Context& c) {
    c.eax = R32(0x95F4D8u);
    c.edx = R32(c.eax + c.ecx * 4);
    c.eax = R32(c.edx + 0x6ECu);
    return Ret(c);
}

// BG_GetWeaponField598 (002B4C00): +0x598 of weapon ecx's definition (in: ECX)
void BG_GetWeaponField598(X86Context& c) {
    c.eax = R32(0x95F4D8u);
    c.edx = R32(c.eax + c.ecx * 4);
    c.eax = R32(c.edx + 0x598u);
    return Ret(c);
}

// BG_GetWeaponField5A0 (002B4C10): +0x5A0 of weapon ecx's definition (in: ECX)
void BG_GetWeaponField5A0(X86Context& c) {
    c.eax = R32(0x95F4D8u);
    c.edx = R32(c.eax + c.ecx * 4);
    c.eax = R32(c.edx + 0x5A0u);
    return Ret(c);
}

// BG_GetWeaponSpreadRadians (002B4F90): weapon ecx's +0x860 (argument set) or +0x85C, times pi/180, in xmm0 (in:
// ECX)
void BG_GetWeaponSpreadRadians(X86Context& c) {
    c.eax = R32(0x95F4D8u);
    c.eax = R32(c.eax + c.ecx * 4);
    c.ecx = R32(c.esp + 0x4u);
    if (c.ecx != 0) {
        LoadSS(c, 0, R32(c.eax + 0x860u));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDA8u);
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.eax + 0x85Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDA8u);
    return Ret(c);
}

// BG_GetWeaponField6DC (002B57F0): +0x6DC of weapon ecx's definition (in: ECX)
void BG_GetWeaponField6DC(X86Context& c) {
    c.eax = R32(0x95F4D8u);
    c.edx = R32(c.eax + c.ecx * 4);
    c.eax = R32(c.edx + 0x6DCu);
    return Ret(c);
}

// BG_FindWeaponByName (002B5800): the index of the weapon named edx (by its hash), 0 for no name (in: EDX)
void BG_FindWeaponByName(X86Context& c) {
    if (c.edx == 0) goto loc_002B5818;
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002B5818;
    Push(c, c.esi);
    CallAt(c, 0x00292FE0, 0x002B580F);
    c.esi = c.eax;
    CallAt(c, 0x002ACB00, 0x002B5816);
    c.esi = Pop(c);
    return Ret(c);
loc_002B5818:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Q_stricmpPtrs (002B5900): Q_stricmpn of the strings at eax and ecx (99999 characters), -1 when either is missing
// (in: EAX, ECX)
void Q_stricmpPtrs(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.eax);
    ua = c.eax;
    c.ecx = R32(c.ecx);
    if (ua == 0) goto loc_002B591C;
    if (c.ecx == 0) goto loc_002B591C;
    Push(c, 0x1869Fu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B5918);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002B591C:
    c.eax = c.eax | 0xFFFFFFFFu;
    return Ret(c);
}

// Com_GetField20Plus74 (002B5FA0): bits 20..24 of 0x95FFE4 plus 0x74, 0x74 when bit 13 is set
void Com_GetField20Plus74(X86Context& c) {
    c.eax = R32(0x95FFE4u);
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {
        c.eax = 0u;
        c.eax = 0x74u;
        return Ret(c);
    }
    c.eax = uint32_t(int32_t(c.eax) >> 20u);
    c.eax = c.eax & 0x1Fu;
    c.eax = c.eax + 0x74u;
    return Ret(c);
}

// Scr_GetEntityByHandle (002B6C20): the entity of handle (argument: number in the low 12 bits, serial above) in the
// 512-slot table 0x962860, 0 when stale (ret 4)
void Scr_GetEntityByHandle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0xFFFu;
    c.eax = 0u;
    if (int32_t(c.ecx) >= int32_t(0x200u)) goto loc_002B6C4D;
    Push(c, c.esi);
    c.esi = R32(c.ecx * 8 + 0x962864u);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_002B6C4D;
    c.eax = R32(c.ecx * 8 + 0x962860u);
loc_002B6C4D:
    return Ret(c, 0x4);
}

// Scr_GetEntityByHandle2 (002B6C50): the same (a second copy) (ret 4)
void Scr_GetEntityByHandle2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0xFFFu;
    c.eax = 0u;
    if (int32_t(c.ecx) >= int32_t(0x200u)) goto loc_002B6C7D;
    Push(c, c.esi);
    c.esi = R32(c.ecx * 8 + 0x962864u);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_002B6C7D;
    c.eax = R32(c.ecx * 8 + 0x962860u);
loc_002B6C7D:
    return Ret(c, 0x4);
}

// SoundParams_Init (002B6D10): a sound parameter record set to its defaults: -1 ids, flags 0 and 1, volume and pitch
// 1.0, radius 50 to 1500 (in: EAX)
void SoundParams_Init(X86Context& c) {
    LoadSS(c, 1, R32(0x83EC30u));
    LoadSS(c, 0, R32(0x83EB20u));
    c.ecx = 0u;
    W32(c.eax + 0x14u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x83EDB0u));
    W32(c.eax, 0xFFFFFFFFu);
    W32(c.eax + 0x4u, 0xFFFFFFFFu);
    W8(c.eax + 0x8u, uint8_t((c.ecx & 0xFF)));
    W8(c.eax + 0x9u, uint8_t(0x1u));
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    W32(c.eax + 0x18u, c.xmm[1].u[0]);
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x28u, c.ecx);
    return Ret(c);
}

// G_GetBoneParent (002B7590): DObj_GetBoneParent of the entity's DObj and bone eax (in: ECX)
void G_GetBoneParent(X86Context& c) {
    c.edx = R32(c.ecx + 0x22Cu);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x0023A2A0, 0x002B759D);
    return Ret(c);
}

// G_RunNotifyCallbacks (002B75A0): the entity's notify callbacks run when it has any (+0x234) (ret 4) (in: EAX)
void G_RunNotifyCallbacks(X86Context& c) {
    c.ecx = R32(c.eax + 0x234u);
    if (c.ecx != 0) {
        Push(c, c.edx);
        c.edx = R32(c.esp + 0x8u);
        Push(c, c.edx);
        Push(c, c.eax);
        CallAt(c, 0x002B6DE0, 0x002B75B6);
    }
    return Ret(c, 0x4);
}

// AnimTree_IsActive (002B7B70): 1 when the node's parents are active and it has an active leaf, else 0 (in: EAX,
// EDI)
void AnimTree_IsActive(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.ecx = c.edi;
    CallAt(c, 0x002AEEF0, 0x002B7B7A);
    if ((c.eax & 0xFF) == 0) goto loc_002B7B93;
    Push(c, c.edi);
    Push(c, c.esi);
    CallAt(c, 0x002AEE60, 0x002B7B85);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_002B7B93;
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
loc_002B7B93:
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// NAL_SampleOrCopy (002B7D50): with a track (esi): sampled and its looping bit (+0x10, +0x34 bit 1) returned; else
// the state copied and 0 (in: ESI)
void NAL_SampleOrCopy(X86Context& c) {
    if (c.esi != 0) {
        Push(c, c.edx);
        c.edx = R32(c.esp + 0x10u);
        Push(c, c.edx);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x10u);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x18u);
        Push(c, c.eax);
        Push(c, c.ecx);
        c.ecx = c.esi;
        CallAt(c, 0x000881C0, 0x002B7D6D);
        c.edx = R32(c.esi + 0x10u);
        c.eax = R32(c.edx + 0x34u);
        c.eax = c.eax >> 1u;
        c.eax = c.eax & 0x1u;
        return Ret(c);
    }
    Push(c, c.eax);
    CallAt(c, 0x00086E50, 0x002B7D7F);
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// AnimInfo_SetName (002B7DE0): the 32-byte name record at esi set from eax (AnimName_Set) and +0x24, +0x2C cleared
// (in: ESI)
void AnimInfo_SetName(X86Context& c) {
    c.esp = c.esp - 0x20u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x4u;
    W32(c.esi + 0x2Cu, 0x0u);
    CallAt(c, 0x00011060, 0x002B7DF4);
    c.ecx = R32(c.esp);
    c.edx = R32(c.esp + 0x4u);
    c.eax = R32(c.esp + 0x8u);
    W32(c.esi, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    W32(c.esi + 0x4u, c.edx);
    c.edx = R32(c.esp + 0x10u);
    W32(c.esi + 0x8u, c.eax);
    c.eax = R32(c.esp + 0x14u);
    W32(c.esi + 0xCu, c.ecx);
    c.ecx = R32(c.esp + 0x18u);
    W32(c.esi + 0x10u, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    W32(c.esi + 0x14u, c.eax);
    W32(c.esi + 0x18u, c.ecx);
    W32(c.esi + 0x1Cu, c.edx);
    W32(c.esi + 0x24u, 0x0u);
    c.esp = c.esp + 0x20u;
    return Ret(c);
}

// Scr_FreeTempString (002B80D0): the script string at 0x965CE8 released when it is set and not empty
void Scr_FreeTempString(X86Context& c) {
    c.eax = R32(0x965CE8u);
    if (c.eax == 0) goto loc_002B80ED;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_002B80ED;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002B80ED;
    c.ecx = 0x965CE8u;
    return Jump(c, 0x0011D660);
loc_002B80ED:
    return Ret(c);
}

// SV_SendServerCommandSlot (002B82B0): the client's command sequence (+0x18) raised and the command edx added in its
// slot (of 64) (in: EAX)
void SV_SendServerCommandSlot(X86Context& c) {
    c.ecx = R32(c.eax + 0x18u);
    c.ecx = c.ecx + 1u;
    W32(c.eax + 0x18u, c.ecx);
    Push(c, c.edx);
    c.ecx = c.ecx & 0x3Fu;
    Push(c, c.ecx);
    CallAt(c, 0x002AF3D0, 0x002B82C1);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// SL_ConvertToString (002B8370): the text of script string eax (0x964CE0, +6), 0 when empty (in: EAX)
void SL_ConvertToString(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x964CE0u);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        return Ret(c);
    }
    c.eax = 0u;
    return Ret(c);
}

// Com_FindValue (002B8400): 0x29A6C0 of ecx and eax, its +4 when found, else 0
void Com_FindValue(X86Context& c) {
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x0029A6C0, 0x002B8407);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        return Ret(c);
    }
    c.eax = R32(c.eax + 0x4u);
    return Ret(c);
}

// Clear16BytesB (002B8440): the four words at eax set to zero (in: EAX)
void Clear16BytesB(X86Context& c) {
    c.ecx = 0u;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0xCu, c.ecx);
    return Ret(c);
}

// Cvar_InfoStringBuffer (002B8520): the info string for flag 4 copied into ebx (esi bytes; an error when below 1)
// (in: ESI, EBX)
void Cvar_InfoStringBuffer(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x1u)) {
        Push(c, c.esi);
        Push(c, 0x832E58u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002B8532);
        c.esp = c.esp + 0xCu;
    }
    Push(c, c.edi);
    c.edi = 0x4u;
    CallAt(c, 0x00299630, 0x002B8540);
    c.ecx = c.esi - 0x1u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.ebx);
    CallAt(c, 0x001EED80, 0x002B854B);
    c.esp = c.esp + 0xCu;
    W8(c.ebx + c.esi * 1 - 0x1u, uint8_t(0x0u));
    c.edi = Pop(c);
    return Ret(c);
}

// Big5LeadToIndex (002B8890): the glyph index (95 per row) of the double-byte character ecx (0xA1..0xF7 lead), 0
// when it is not one (in: ECX)
void Big5LeadToIndex(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) < 0xA1u) goto loc_002B88BE;
    if ((c.eax & 0xFF) > 0xF7u) goto loc_002B88BE;
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002B88BE;
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002B88BE;
    c.ecx = c.ecx - 0xA1A0u;
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x5Fu));
    c.ecx = c.ecx & 0xFFu;
    c.eax = c.eax + c.ecx;
    return Ret(c);
loc_002B88BE:
    c.eax = 0u;
    return Ret(c);
}

// ShiftJisToIndex (002B88D0): the glyph index (188 per row) of the Shift-JIS character ecx, 0 when it is not one
// (in: ECX)
void ShiftJisToIndex(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) >= 0x81u) {
        if ((c.eax & 0xFF) <= 0x9Fu) goto loc_002B88E5;
    }
    if ((c.eax & 0xFF) < 0xE0u) goto loc_002B8936;
    if ((c.eax & 0xFF) > 0xEFu) goto loc_002B8936;
loc_002B88E5:
    if ((c.ecx & 0xFF) >= 0x40u) {
        if ((c.ecx & 0xFF) <= 0x7Eu) goto loc_002B88F9;
    }
    if ((c.ecx & 0xFF) < 0x80u) goto loc_002B8936;
    if ((c.ecx & 0xFF) > 0xFCu) goto loc_002B8936;
loc_002B88F9:
    c.ecx = c.ecx - 0x8140u;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (c.eax >= 0x40u) {
        c.ecx = c.ecx - 1u;
    }
    c.edx = c.ecx;
    c.edx = c.edx & 0xFF00u;
    if (c.edx >= 0x5F00u) {
        c.ecx = c.ecx - 0x4000u;
    }
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xBCu));
    c.ecx = c.ecx & 0xFFu;
    c.eax = c.eax + c.ecx;
    return Ret(c);
loc_002B8936:
    c.eax = 0u;
    return Ret(c);
}

// Gb2312ToIndex (002B8940): the glyph index (96 per row) of the GB2312 character ecx, 0 when it is not one (in: ECX)
void Gb2312ToIndex(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) < 0xB0u) goto loc_002B8971;
    if ((c.eax & 0xFF) > 0xC8u) goto loc_002B8971;
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002B8971;
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002B8971;
    c.ecx = c.ecx - 0xB0A0u;
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    c.eax = c.eax + c.eax * 2;
    c.eax = c.eax << 5u;
    c.ecx = c.ecx & 0xFFu;
    c.eax = c.eax + c.ecx;
    return Ret(c);
loc_002B8971:
    c.eax = 0u;
    return Ret(c);
}

// Q_isfilename (002B9040): 1 for a letter, digit, '_' or '-', else 0 (in: EAX)
void Q_isfilename(X86Context& c) {
    if (int32_t(c.eax) >= int32_t(0x61u)) {
        if (int32_t(c.eax) <= int32_t(0x7Au)) goto loc_002B9068;
    }
    if (int32_t(c.eax) >= int32_t(0x41u)) {
        if (int32_t(c.eax) <= int32_t(0x5Au)) goto loc_002B9068;
    }
    if (int32_t(c.eax) >= int32_t(0x30u)) {
        if (int32_t(c.eax) <= int32_t(0x39u)) goto loc_002B9068;
    }
    if (c.eax == 0x5Fu) goto loc_002B9068;
    if (c.eax != 0x2Du) goto loc_002B9073;
loc_002B9068:
    if (c.eax == 0x20u) goto loc_002B9073;
    c.eax = 0x1u;
    return Ret(c);
loc_002B9073:
    c.eax = 0u;
    return Ret(c);
}

// Com_ParseUnget (002B90D0): the pushed back token used when there is one, then COM_ParseExt of ecx (in: ECX)
void Com_ParseUnget(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    c.edx = R32(c.eax + 0x84u);
    if (c.edx != 0) {
        c.edx = R32(c.eax + 0x98u);
        W32(c.eax + 0x84u, 0x0u);
        W32(c.ecx, c.edx);
        c.edx = R32(c.eax + 0x94u);
        W32(c.eax + 0x80u, c.edx);
    }
    Push(c, 0x1u);
    Push(c, c.ecx);
    CallAt(c, 0x002B0250, 0x002B9105);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Path_ReleaseNode (002B9820): the node's use count (ecx+2) lowered; at zero its six bytes swapped into the free
// slot (+0x24) of the list +0x64, which is raised (in: ECX, EAX)
void Path_ReleaseNode(X86Context& c) {
    W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) - 1u));
    if (uint32_t(R8(c.ecx + 0x2u)) == 0) {
        Push(c, c.ebx);
        Push(c, c.ebp);
        c.ebp = R32(c.eax + 0x64u);
        c.edx = c.ecx;
        Push(c, c.esi);
        c.esi = R32(c.edx);
        Push(c, c.edi);
        c.edi = R32(c.edx + 0x4u);
        c.ebx = R32(c.edx + 0x8u);
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
        c.edx = c.edx + c.edx * 2;
        c.edx = c.ebp + c.edx * 4;
        c.ebp = R32(c.edx);
        W32(c.ecx, c.ebp);
        c.ebp = R32(c.edx + 0x4u);
        W32(c.ecx + 0x4u, c.ebp);
        c.edx = R32(c.edx + 0x8u);
        W32(c.ecx + 0x8u, c.edx);
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
        c.edx = R32(c.eax + 0x64u);
        c.ecx = c.ecx + c.ecx * 2;
        c.ecx = c.edx + c.ecx * 4;
        W32(c.ecx, c.esi);
        W32(c.ecx + 0x4u, c.edi);
        c.edi = Pop(c);
        c.esi = Pop(c);
        W32(c.ecx + 0x8u, c.ebx);
        W16(c.eax + 0x24u, uint16_t(uint32_t(R16(c.eax + 0x24u)) + 1u));
        c.ebp = Pop(c);
        c.ebx = Pop(c);
    }
    return Ret(c);
}

// PathNode_GetData (002B9F50): the 128-byte record of node reference eax (9-bit offset into its group of 0x95F4F4),
// 0 for none (in: EAX)
void PathNode_GetData(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002B9F79;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B9F79;
    c.edx = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx != 0) goto loc_002B9F7C;
loc_002B9F79:
    c.eax = 0u;
    return Ret(c);
loc_002B9F7C:
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    return Ret(c);
}

// PathNode_GetData2 (002B9FD0): the same (a second copy) (in: EAX)
void PathNode_GetData2(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002B9FF9;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B9FF9;
    c.edx = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx != 0) goto loc_002B9FFC;
loc_002B9FF9:
    c.eax = 0u;
    return Ret(c);
loc_002B9FFC:
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    return Ret(c);
}

// Com_FormatTableName2 (002BA510): va of 0x833A5C with the name of entry eax (16-byte entries at 0x8D3990) (in: EAX)
void Com_FormatTableName2(X86Context& c) {
    c.eax = c.eax << 4u;
    c.eax = R32(c.eax + 0x8D3990u);
    Push(c, c.eax);
    Push(c, 0x833A5Cu);
    CallAt(c, 0x002A93D0, 0x002BA524);
    c.esp = c.esp + 0x8u;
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
}  // namespace decomp

DECOMP_FUNC(002A4600) { decomp::AnglesToAxisArgs(ctx); }
DECOMP_FUNC(002A4B50) { decomp::FxParticleComponent_Init(ctx); }
DECOMP_FUNC(002A7D80) { decomp::CG_TimeSeconds(ctx); }
DECOMP_FUNC(002A7EE0) { decomp::Vec4Copy(ctx); }
DECOMP_FUNC(002A7F00) { decomp::Vec4Set(ctx); }
DECOMP_FUNC(002A8010) { decomp::G_EntityDrawnThisFrame(ctx); }
DECOMP_FUNC(002A8040) { decomp::G_TeamsDiffer(ctx); }
DECOMP_FUNC(002A8070) { decomp::G_EntityTypeName(ctx); }
DECOMP_FUNC(002A8150) { decomp::G_IsLinkedTo(ctx); }
DECOMP_FUNC(002A8200) { decomp::G_CopySoundParams(ctx); }
DECOMP_FUNC(002A8220) { decomp::G_SetSoundParam18ForSlot(ctx); }
DECOMP_FUNC(002A8240) { decomp::G_ClearSoundParams(ctx); }
DECOMP_FUNC(002A82E0) { decomp::G_GetSoundParam14Reg(ctx); }
DECOMP_FUNC(002A8300) { decomp::G_GetSoundParam00Reg(ctx); }
DECOMP_FUNC(002A8490) { decomp::ReadVec3FromStream(ctx); }
DECOMP_FUNC(002A8680) { decomp::Table_GetOrDefault(ctx); }
DECOMP_FUNC(002A86A0) { decomp::SL_AddRefIndex(ctx); }
DECOMP_FUNC(002A8920) { decomp::Com_ClearState(ctx); }
DECOMP_FUNC(002A8930) { decomp::Com_CountRecords(ctx); }
DECOMP_FUNC(002A8B60) { decomp::IsDoubleByteLead(ctx); }
DECOMP_FUNC(002A8C80) { decomp::Com_GetModeName(ctx); }
DECOMP_FUNC(002A8CA0) { decomp::SV_GetSnapshotNum(ctx); }
DECOMP_FUNC(002A8CD0) { decomp::List_AppendPair(ctx); }
DECOMP_FUNC(002A8D10) { decomp::Table_SetSlot(ctx); }
DECOMP_FUNC(002A8DD0) { decomp::ToggleByte1A4(ctx); }
DECOMP_FUNC(002A8EE0) { decomp::AxisMultiplyVec(ctx); }
DECOMP_FUNC(002A8F60) { decomp::AxisInvTransformPoint(ctx); }
DECOMP_FUNC(002A9000) { decomp::AxisTransposeMultiplyVec(ctx); }
DECOMP_FUNC(002A9080) { decomp::AxisTransformPoint(ctx); }
DECOMP_FUNC(002A9390) { decomp::DebugPoints_Add(ctx); }
DECOMP_FUNC(002A95B0) { decomp::Q_stricmpnArgs(ctx); }
DECOMP_FUNC(002A95C0) { decomp::Q_strncpyz(ctx); }
DECOMP_FUNC(002A9630) { decomp::Q_isalpha(ctx); }
DECOMP_FUNC(002A9650) { decomp::Q_isupper(ctx); }
DECOMP_FUNC(002A9670) { decomp::Q_islower(ctx); }
DECOMP_FUNC(002A9690) { decomp::Q_isprint(ctx); }
DECOMP_FUNC(002A9850) { decomp::Bit_Clear(ctx); }
DECOMP_FUNC(002A9870) { decomp::Bit_Set(ctx); }
DECOMP_FUNC(002A9970) { decomp::ClampFloat(ctx); }
DECOMP_FUNC(002A9990) { decomp::ColorIndex(ctx); }
DECOMP_FUNC(002A9B70) { decomp::Parse_RestoreState(ctx); }
DECOMP_FUNC(002A9BA0) { decomp::Parse_SaveState(ctx); }
DECOMP_FUNC(002A9C60) { decomp::Parse_GetCurrentPos(ctx); }
DECOMP_FUNC(002A9C70) { decomp::Parse_SetField90(ctx); }
DECOMP_FUNC(002A9C80) { decomp::Parse_SetField8C(ctx); }
DECOMP_FUNC(002A9C90) { decomp::Parse_SetField88(ctx); }
DECOMP_FUNC(002A9CA0) { decomp::Com_InitParseInfo(ctx); }
DECOMP_FUNC(002A9CC0) { decomp::Com_EndParseSession(ctx); }
DECOMP_FUNC(002A9FC0) { decomp::SetContentsFlags(ctx); }
DECOMP_FUNC(002AA010) { decomp::ContentsToMask(ctx); }
DECOMP_FUNC(002AA040) { decomp::Timer_IsRunning(ctx); }
DECOMP_FUNC(002AA060) { decomp::Timer_Start5s(ctx); }
DECOMP_FUNC(002AA080) { decomp::Timer_CheckOwner(ctx); }
DECOMP_FUNC(002AA0F0) { decomp::CompareY(ctx); }
DECOMP_FUNC(002AA160) { decomp::Record_InitType2(ctx); }
DECOMP_FUNC(002AA250) { decomp::IsTwo(ctx); }
DECOMP_FUNC(002AA600) { decomp::MSG_ReadShortRaw(ctx); }
DECOMP_FUNC(002AA640) { decomp::MSG_ReadByteRaw(ctx); }
DECOMP_FUNC(002AA660) { decomp::MSG_ReadByteRaw2(ctx); }
DECOMP_FUNC(002AA680) { decomp::MSG_WriteLongRaw(ctx); }
DECOMP_FUNC(002AA730) { decomp::MSG_WriteShortRaw(ctx); }
DECOMP_FUNC(002AA780) { decomp::MSG_WriteByteRaw(ctx); }
DECOMP_FUNC(002AA7A0) { decomp::MSG_WriteByteRaw2(ctx); }
DECOMP_FUNC(002AA7C0) { decomp::MSG_ReadByteNoCheck(ctx); }
DECOMP_FUNC(002AA7D0) { decomp::MSG_WriteByteRaw3(ctx); }
DECOMP_FUNC(002AAC00) { decomp::SV_InitMessageBuffers(ctx); }
DECOMP_FUNC(002AAC70) { decomp::CL_GetMoveScale(ctx); }
DECOMP_FUNC(002AB2D0) { decomp::SV_GetGameField08(ctx); }
DECOMP_FUNC(002AB320) { decomp::R_GetWorldField58(ctx); }
DECOMP_FUNC(002AB330) { decomp::Com_ErrorBadIndex(ctx); }
DECOMP_FUNC(002AB3B0) { decomp::CL_IsState2(ctx); }
DECOMP_FUNC(002AB3F0) { decomp::SCR_AdjustFrom640(ctx); }
DECOMP_FUNC(002AB500) { decomp::CL_ParseServerString(ctx); }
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
DECOMP_FUNC(002AC420) { decomp::Com_NextServerId2(ctx); }
DECOMP_FUNC(002AC4A0) { decomp::CL_SetViewParams(ctx); }
DECOMP_FUNC(002AC4F0) { decomp::CL_SetBlurParams(ctx); }
DECOMP_FUNC(002AC590) { decomp::CL_GetPair(ctx); }
DECOMP_FUNC(002AC5D0) { decomp::CL_SetViewOrigin(ctx); }
DECOMP_FUNC(002AC600) { decomp::CL_SetBlurValues(ctx); }
DECOMP_FUNC(002AC700) { decomp::G_ClearField34C(ctx); }
DECOMP_FUNC(002AC710) { decomp::G_IsBelowRank(ctx); }
DECOMP_FUNC(002AC740) { decomp::Com_VersionString(ctx); }
DECOMP_FUNC(002ACAF0) { decomp::CL_ClearFlag20(ctx); }
DECOMP_FUNC(002ACC00) { decomp::Table_GetWord4D8(ctx); }
DECOMP_FUNC(002AD150) { decomp::StringOrEmpty(ctx); }
DECOMP_FUNC(002AD6B0) { decomp::Com_GetField20Bits(ctx); }
DECOMP_FUNC(002AD740) { decomp::Com_GetRecord34(ctx); }
DECOMP_FUNC(002AD7F0) { decomp::Range_IsValid(ctx); }
DECOMP_FUNC(002AD850) { decomp::Fade_Start(ctx); }
DECOMP_FUNC(002AD8A0) { decomp::Fill23Words(ctx); }
DECOMP_FUNC(002AD990) { decomp::Snd_GetChannelVolume(ctx); }
DECOMP_FUNC(002AE8C0) { decomp::Effect_InitBase(ctx); }
DECOMP_FUNC(002AE940) { decomp::DObj_GetBoneBasePoseForEnt(ctx); }
DECOMP_FUNC(002AE9D0) { decomp::G_AddEventToClient(ctx); }
DECOMP_FUNC(002AEA10) { decomp::vtosInt(ctx); }
DECOMP_FUNC(002AEBD0) { decomp::G_SetSoundParam18Reg(ctx); }
DECOMP_FUNC(002AEC80) { decomp::G_ResetSoundParamsReg(ctx); }
DECOMP_FUNC(002AECB0) { decomp::XAnim_IsLeaf(ctx); }
DECOMP_FUNC(002AEF80) { decomp::XAnim_GetRootNumChildren(ctx); }
DECOMP_FUNC(002AEFA0) { decomp::XAnim_GetNoteOffset(ctx); }
DECOMP_FUNC(002AEFC0) { decomp::XAnim_GetNumChildren(ctx); }
DECOMP_FUNC(002AF060) { decomp::AnimInfo_Clear(ctx); }
DECOMP_FUNC(002AF300) { decomp::Clear8CAndFlag(ctx); }
DECOMP_FUNC(002AF320) { decomp::ClearState927C38(ctx); }
DECOMP_FUNC(002AF340) { decomp::SV_UnlinkAndClearOwner(ctx); }
DECOMP_FUNC(002AF620) { decomp::G_GetDObjFirst(ctx); }
DECOMP_FUNC(002AF630) { decomp::G_GetDObjMappedRecord(ctx); }
DECOMP_FUNC(002AF650) { decomp::G_GetDObjNumModels(ctx); }
DECOMP_FUNC(002AF670) { decomp::G_UpdateDObjSkeleton(ctx); }
DECOMP_FUNC(002AF6E0) { decomp::CL_SetPendingView2(ctx); }
DECOMP_FUNC(002AF780) { decomp::G_UpdateTimeOfDay(ctx); }
DECOMP_FUNC(002AF810) { decomp::Loc_GetFilePath(ctx); }
DECOMP_FUNC(002AF880) { decomp::Loc_GetFileName(ctx); }
DECOMP_FUNC(002AF8D0) { decomp::Com_GetRecordName(ctx); }
DECOMP_FUNC(002AF920) { decomp::StdString_CStr(ctx); }
DECOMP_FUNC(002AFA10) { decomp::Com_DirNameSkipPath(ctx); }
DECOMP_FUNC(002AFA20) { decomp::SV_IsNotState9to11(ctx); }
DECOMP_FUNC(002AFA60) { decomp::IsShiftJisPair(ctx); }
DECOMP_FUNC(002AFA90) { decomp::Big5ToIndex(ctx); }
DECOMP_FUNC(002AFAF0) { decomp::IsGb2312Pair(ctx); }
DECOMP_FUNC(002AFBC0) { decomp::MemContext_StoreBlock(ctx); }
DECOMP_FUNC(002AFD80) { decomp::Ease2MinusAbs(ctx); }
DECOMP_FUNC(002B0110) { decomp::Q_isalnum(ctx); }
DECOMP_FUNC(002B05B0) { decomp::Com_UngetToken(ctx); }
DECOMP_FUNC(002B0B00) { decomp::Path_NodeIndexPair(ctx); }
DECOMP_FUNC(002B0B50) { decomp::Path_NodeIndexPairArgs(ctx); }
DECOMP_FUNC(002B0DB0) { decomp::PathNode_CanSeeOrSame(ctx); }
DECOMP_FUNC(002B1310) { decomp::Com_FormatTableName(ctx); }
DECOMP_FUNC(002B1E40) { decomp::Cmd_TokenizeStringNoIgnore(ctx); }
DECOMP_FUNC(002B1E70) { decomp::Cmd_ArgvBuffer(ctx); }
DECOMP_FUNC(002B2250) { decomp::CM_UnlinkSectorOwner(ctx); }
DECOMP_FUNC(002B2830) { decomp::Key_GetBindingBuffer(ctx); }
DECOMP_FUNC(002B2860) { decomp::Key_KeynumToStringBuffer(ctx); }
DECOMP_FUNC(002B3270) { decomp::CL_AddVdrCommand(ctx); }
DECOMP_FUNC(002B3300) { decomp::CL_ForwardCommandToServer(ctx); }
DECOMP_FUNC(002B4610) { decomp::IN_ForwardUp(ctx); }
DECOMP_FUNC(002B4620) { decomp::IN_ForwardDown(ctx); }
DECOMP_FUNC(002B4630) { decomp::IN_BackUp(ctx); }
DECOMP_FUNC(002B4640) { decomp::IN_BackDown(ctx); }
DECOMP_FUNC(002B4BB0) { decomp::PM_SetLegsAnimIfChanged(ctx); }
DECOMP_FUNC(002B4BF0) { decomp::BG_GetWeaponField6EC(ctx); }
DECOMP_FUNC(002B4C00) { decomp::BG_GetWeaponField598(ctx); }
DECOMP_FUNC(002B4C10) { decomp::BG_GetWeaponField5A0(ctx); }
DECOMP_FUNC(002B4F90) { decomp::BG_GetWeaponSpreadRadians(ctx); }
DECOMP_FUNC(002B57F0) { decomp::BG_GetWeaponField6DC(ctx); }
DECOMP_FUNC(002B5800) { decomp::BG_FindWeaponByName(ctx); }
DECOMP_FUNC(002B5900) { decomp::Q_stricmpPtrs(ctx); }
DECOMP_FUNC(002B5FA0) { decomp::Com_GetField20Plus74(ctx); }
DECOMP_FUNC(002B6C20) { decomp::Scr_GetEntityByHandle(ctx); }
DECOMP_FUNC(002B6C50) { decomp::Scr_GetEntityByHandle2(ctx); }
DECOMP_FUNC(002B6D10) { decomp::SoundParams_Init(ctx); }
DECOMP_FUNC(002B7590) { decomp::G_GetBoneParent(ctx); }
DECOMP_FUNC(002B75A0) { decomp::G_RunNotifyCallbacks(ctx); }
DECOMP_FUNC(002B7B70) { decomp::AnimTree_IsActive(ctx); }
DECOMP_FUNC(002B7D50) { decomp::NAL_SampleOrCopy(ctx); }
DECOMP_FUNC(002B7DE0) { decomp::AnimInfo_SetName(ctx); }
DECOMP_FUNC(002B80D0) { decomp::Scr_FreeTempString(ctx); }
DECOMP_FUNC(002B82B0) { decomp::SV_SendServerCommandSlot(ctx); }
DECOMP_FUNC(002B8370) { decomp::SL_ConvertToString(ctx); }
DECOMP_FUNC(002B8400) { decomp::Com_FindValue(ctx); }
DECOMP_FUNC(002B8440) { decomp::Clear16BytesB(ctx); }
DECOMP_FUNC(002B8520) { decomp::Cvar_InfoStringBuffer(ctx); }
DECOMP_FUNC(002B8890) { decomp::Big5LeadToIndex(ctx); }
DECOMP_FUNC(002B88D0) { decomp::ShiftJisToIndex(ctx); }
DECOMP_FUNC(002B8940) { decomp::Gb2312ToIndex(ctx); }
DECOMP_FUNC(002B9040) { decomp::Q_isfilename(ctx); }
DECOMP_FUNC(002B90D0) { decomp::Com_ParseUnget(ctx); }
DECOMP_FUNC(002B9820) { decomp::Path_ReleaseNode(ctx); }
DECOMP_FUNC(002B9F50) { decomp::PathNode_GetData(ctx); }
DECOMP_FUNC(002B9FD0) { decomp::PathNode_GetData2(ctx); }
DECOMP_FUNC(002BA510) { decomp::Com_FormatTableName2(ctx); }
DECOMP_FUNC(002BB770) { decomp::CL_GetConfigString(ctx); }
DECOMP_FUNC(002BB910) { decomp::CL_GetConfigStringPtr(ctx); }
