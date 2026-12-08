// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small5.h, autotest.py) and in play.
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

// Stream_IsState2 (0028C2B0): +0xE0 equal to 2, in al (in: EAX)
void Stream_IsState2(X86Context& c) {
    SetLow8(c.eax, (R32(c.eax + 0xE0u) == 0x2u) ? 1u : 0u);
    return Ret(c);
}

// RoundToFloat (0028C360): xmm0 plus 0.5 truncated, back as a float (in: XMM0)
void RoundToFloat(X86Context& c) {
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[0].f[0] = float(int32_t(c.eax));
    return Ret(c);
}

// Stream_GetZoneEntry (0028C3E0): the +0x2C of entry ecx (0 when out of range) in the current zone (+0x1CC) table
// (in: EAX, ECX)
void Stream_GetZoneEntry(X86Context& c) {
    c.edx = R32(c.eax + 0x1CCu);
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);
    c.edx = R32(c.eax + 0x1Cu);
    c.eax = c.eax + 0x1Cu;
    if (c.ecx >= c.edx) {
        c.ecx = 0u;
    }
    c.eax = R32(c.eax + 0x4u);
    c.ecx = R32(c.eax + c.ecx * 4);
    c.eax = R32(c.ecx + 0x2Cu);
    return Ret(c);
}

// Stream_GetZoneEntryField24 (0028C400): the +0x24 of the +0x2C of entry ecx in the current zone table (in: EAX,
// ECX)
void Stream_GetZoneEntryField24(X86Context& c) {
    c.edx = R32(c.eax + 0x1CCu);
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);
    c.edx = R32(c.eax + 0x1Cu);
    c.eax = c.eax + 0x1Cu;
    if (c.ecx >= c.edx) {
        c.ecx = 0u;
    }
    c.eax = R32(c.eax + 0x4u);
    c.ecx = R32(c.eax + c.ecx * 4);
    c.edx = R32(c.ecx + 0x2Cu);
    c.eax = R32(c.edx + 0x24u);
    return Ret(c);
}

// MemContext_IsState3 (0028C730): 1 when the context eax (in ecx's table +0x38) is missing or in state 3 (+0xDC),
// else 0 (in: EAX, ECX)
void MemContext_IsState3(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C74E;
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);
    if (c.eax == 0) goto loc_0028C74E;
    c.ecx = R32(c.eax + 0xDCu);
    c.edx = 0u;
    SetLow8(c.edx, (c.ecx == 0x3u) ? 1u : 0u);
    SetLow8(c.eax, (c.edx & 0xFF));
    return Ret(c);
loc_0028C74E:
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// MemContext_IsIdle (0028C760): 1 when the context eax (in ecx's table +0x38) exists and its state (+0xDC) is 0,
// else 0 (in: EAX, ECX)
void MemContext_IsIdle(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C77D;
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);
    if (c.eax == 0) goto loc_0028C77D;
    c.ecx = R32(c.eax + 0xDCu);
    c.edx = 0u;
    SetLow8(c.edx, (c.ecx == 0) ? 1u : 0u);
    SetLow8(c.eax, (c.edx & 0xFF));
    return Ret(c);
loc_0028C77D:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Stream_ResetPriority (0028C9F0): +0x34 of eax set to 0x82EED0 (in: EAX)
void Stream_ResetPriority(X86Context& c) {
    LoadSS(c, 0, R32(0x82EED0u));
    W32(c.eax + 0x34u, c.xmm[0].u[0]);
    return Ret(c);
}

// Stream_SetPriority (0028CA00): +0x34 of eax set to xmm0 and the change counter 0x8D9D38 raised, when eax is set
// (in: EAX, XMM0)
void Stream_SetPriority(X86Context& c) {
    if (c.eax != 0) {
        W32(c.eax + 0x34u, c.xmm[0].u[0]);
        W32(0x8D9D38u, R32(0x8D9D38u) + 1u);
    }
    return Ret(c);
}

// MemContext_GetCurrent (0028CCD0): +0x34 of the context manager (0x95F638)
void MemContext_GetCurrent(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.eax = R32(c.eax + 0x34u);
    return Ret(c);
}

// Stream_FindRawName (0028CFE0): the name table (+0x58) of eax searched (NameTable_Find); its word stored through
// the second argument and 1 when found, else 0 (ret 8) (in: EAX)
void Stream_FindRawName(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.eax + 0x58u);
    if (c.eax == 0) goto loc_0028D007;
    Push(c, c.ebx);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    c.ebx = c.eax + 0xCu;
    CallAt(c, 0x000249A0, 0x0028CFF5);
    ua = c.eax;
    c.ebx = Pop(c);
    if (ua == 0) goto loc_0028D007;
    c.edx = R32(c.eax);
    c.eax = R32(c.esp + 0x8u);
    W32(c.eax, c.edx);
    SetLow8(c.eax, 0x1u);
    return Ret(c, 0x8);
loc_0028D007:
    SetLow8(c.eax, 0u);
    return Ret(c, 0x8);
}

// Stream_ClearZoneSlot (0028D010): slot ecx (+0x5C) of the resource manager (0x95F630) cleared (in: ECX)
void Stream_ClearZoneSlot(X86Context& c) {
    c.eax = R32(0x95F630u);
    W32(c.eax + c.ecx * 4 + 0x5Cu, 0x0u);
    return Ret(c);
}

// Stream_FindRawNameGlobal (0028D080): as Stream_FindRawName on the resource manager (0x95F630), the result through
// eax (in: EAX)
void Stream_FindRawNameGlobal(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    c.ecx = R32(0x95F630u);
    W32(c.esp, c.eax);
    c.eax = R32(c.ecx + 0x58u);
    if (c.eax == 0) goto loc_0028D0B0;
    Push(c, c.ebx);
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.ebx = c.eax + 0xCu;
    CallAt(c, 0x000249A0, 0x0028D09F);
    ua = c.eax;
    c.ebx = Pop(c);
    if (ua == 0) goto loc_0028D0B0;
    c.eax = R32(c.eax);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.ecx, c.eax);
    SetLow8(c.eax, 0x1u);
    c.ecx = Pop(c);
    return Ret(c);
loc_0028D0B0:
    SetLow8(c.eax, 0u);
    c.ecx = Pop(c);
    return Ret(c);
}

// MemContext_PopSaved (0028D840): unless the saved context is -1: the saved byte restored to 0x95F5D0 and on into
// MemContext_Pop (in: EAX)
void MemContext_PopSaved(X86Context& c) {
    if (R32(c.eax) != 0xFFFFFFFFu) {
        SetLow8(c.eax, uint32_t(R8(c.eax + 0x4u)));
        c.edx = R32(0x95F638u);
        W8(0x95F5D1u, uint8_t(0x0u));
        W8(0x95F5D0u, uint8_t((c.eax & 0xFF)));
        return Jump(c, 0x0028C690);
    }
    return Ret(c);
}

// MemContext_GetCount (0028DFD0): +0x10 of the current context's (+0x34) record edx (in: EDX)
void MemContext_GetCount(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.ecx = R32(c.eax + 0x34u);
    c.eax = R32(c.edx + c.ecx * 4 + 0x4u);
    c.eax = R32(c.eax + 0x10u);
    return Ret(c);
}

// MemContext_GetEntry (0028DFE0): entry ecx (0 when out of range) of the current context's record (argument) (ret 4)
// (in: ECX)
void MemContext_GetEntry(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.edx = R32(c.eax + 0x34u);
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);
    c.edx = R32(c.eax + 0x10u);
    c.eax = c.eax + 0x10u;
    if (c.ecx >= c.edx) {
        c.edx = R32(c.eax + 0x4u);
        c.ecx = 0u;
        c.eax = R32(c.edx + c.ecx * 4);
        return Ret(c, 0x4);
    }
    c.eax = R32(c.eax + 0x4u);
    c.eax = R32(c.eax + c.ecx * 4);
    return Ret(c, 0x4);
}

// Stream_RelocateRawPack (0028E9D0): the pack (esi): table (+0x14) relocated, its +8 set and stored in +0x58 of the
// first argument (ret 8) (in: ESI)
void Stream_RelocateRawPack(X86Context& c) {
    c.ecx = R32(c.esi + 0x14u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x14u, c.ecx);
    CallAt(c, 0x00055B00, 0x0028E9DE);
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.esp + 0x4u);
    W32(c.esi + 0x8u, c.eax);
    W32(c.ecx + 0x58u, c.esi);
    return Ret(c, 0x8);
}

// Stream_RelocateZonePack (0028E9F0): the pack (esi): table (+0xE8) relocated and stored in slot (second argument)
// of the first (ret 8) (in: ESI)
void Stream_RelocateZonePack(X86Context& c) {
    c.ecx = R32(c.esi + 0xE8u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0xE8u, c.ecx);
    CallAt(c, 0x00055B00, 0x0028EA04);
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax + c.ecx * 4 + 0x5Cu, c.esi);
    return Ret(c, 0x8);
}

// Stream_FindZoneRawFileGlobal (0028ED60): Stream_FindZoneRawFile on the resource manager
void Stream_FindZoneRawFileGlobal(X86Context& c) {
    c.edx = R32(0x95F630u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    CallAt(c, 0x0028EA20, 0x0028ED75);
    return Ret(c);
}

// Stream_AddZoneRawFileGlobal (0028ED80): Stream_AddZoneRawFile on the resource manager
void Stream_AddZoneRawFileGlobal(X86Context& c) {
    c.edx = R32(0x95F630u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    CallAt(c, 0x0028EAA0, 0x0028ED96);
    return Ret(c);
}

// Stream_RelocateRawPackGlobal (0028EDA0): as Stream_RelocateRawPack into the resource manager (in: ESI)
void Stream_RelocateRawPackGlobal(X86Context& c) {
    c.ecx = R32(c.esi + 0x14u);
    Push(c, c.edi);
    c.edi = R32(0x95F630u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x14u, c.ecx);
    CallAt(c, 0x00055B00, 0x0028EDB5);
    c.eax = R32(c.esp + 0x8u);
    W32(c.esi + 0x8u, c.eax);
    W32(c.edi + 0x58u, c.esi);
    c.edi = Pop(c);
    return Ret(c);
}

// Stream_RelocateZonePackGlobal (0028EDD0): as Stream_RelocateZonePack into the resource manager (in: ESI)
void Stream_RelocateZonePackGlobal(X86Context& c) {
    c.ecx = R32(c.esi + 0xE8u);
    Push(c, c.edi);
    c.edi = R32(0x95F630u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0xE8u, c.ecx);
    CallAt(c, 0x00055B00, 0x0028EDEB);
    c.eax = R32(c.esp + 0x8u);
    W32(c.edi + c.eax * 4 + 0x5Cu, c.esi);
    c.edi = Pop(c);
    return Ret(c);
}

// Stream_Call28E610 (0028FBC0): 0x28E610 on the resource manager with a cleared byte
void Stream_Call28E610(X86Context& c) {
    Push(c, c.ecx);
    c.ecx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x0028E610, 0x0028FBD5);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_RegisterFontGlobal (0028FCB0): Stream_RegisterFont on the resource manager
void Stream_RegisterFontGlobal(X86Context& c) {
    c.edx = R32(0x95F630u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0028FBE0, 0x0028FCBE);
    return Ret(c);
}

// MemContext_ListActiveIfAny (00290140): MemContext_ListActive when there is a context manager
void MemContext_ListActiveIfAny(X86Context& c) {
    c.eax = R32(0x95F638u);
    if (c.eax != 0) {
        Push(c, c.ecx);
        CallAt(c, 0x0028FF70, 0x0029014F);
    }
    return Ret(c);
}

// Stream_FindEffectGlobal (00290B10): Stream_FindEffect on the resource manager
void Stream_FindEffectGlobal(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x95F630u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00290150, 0x00290B2F);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_FindSkelGlobal (00290B40): Stream_FindSkel on the resource manager
void Stream_FindSkelGlobal(X86Context& c) {
    Push(c, c.ecx);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    c.eax = R32(0x95F630u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    SetLow8(c.eax, 0u);
    CallAt(c, 0x002901F0, 0x00290B58);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_FindMeshFileGlobal (00290B60): Stream_FindMeshFile on the resource manager
void Stream_FindMeshFileGlobal(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00290400, 0x00290B78);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_FindInZonesGlobal (00290B80): Stream_FindInZones on the resource manager
void Stream_FindInZonesGlobal(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    SetLow8(c.eax, 0u);
    CallAt(c, 0x002904B0, 0x00290B9C);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_Find290550Global (00290BA0): 0x290550 on the resource manager, al 0
void Stream_Find290550Global(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    SetLow8(c.eax, 0u);
    CallAt(c, 0x00290550, 0x00290BB8);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_FindTextureGlobal (00290BC0): Stream_FindTexture on the resource manager
void Stream_FindTextureGlobal(X86Context& c) {
    Push(c, c.ecx);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    c.eax = R32(0x95F630u);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00290620, 0x00290BD8);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_Find290550AnyGlobal (00290BE0): 0x290550 on the resource manager with -1, al 1
void Stream_Find290550AnyGlobal(X86Context& c) {
    Push(c, c.ecx);
    c.ecx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.ecx);
    SetLow8(c.eax, 0x1u);
    CallAt(c, 0x00290550, 0x00290BF9);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_Call291140Global (002911A0): 0x291140 on the resource manager
void Stream_Call291140Global(X86Context& c) {
    c.ecx = R32(0x95F630u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    CallAt(c, 0x00291140, 0x002911B5);
    return Ret(c);
}

// Com_HasBraces (00292F40): 1 when the string has both a '{' and a '}' (0x1EF5E0, strchr), else 0
void Com_HasBraces(X86Context& c) {
    Push(c, 0x7Bu);
    Push(c, c.eax);
    CallAt(c, 0x001EF5E0, 0x00292F48);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_00292F61;
    Push(c, 0x7Du);
    Push(c, c.eax);
    CallAt(c, 0x001EF5E0, 0x00292F57);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_00292F61;
    SetLow8(c.eax, 0x1u);
    return Ret(c);
loc_00292F61:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// MemContext_SwapSaved (00293090): the saved byte 0x95F5D1 set to al, the current byte 0x95F5D0 returned in al and
// replaced by cl (in: EAX, ECX)
void MemContext_SwapSaved(X86Context& c) {
    W8(0x95F5D1u, uint8_t((c.eax & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));
    W8(0x95F5D0u, uint8_t((c.ecx & 0xFF)));
    return Ret(c);
}

// Clamp01 (00293170): xmm0 clamped to 0..1 (in: XMM0)
void Clamp01(X86Context& c) {
    c.xmm[1] = X86Xmm{};
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {
        LoadSS(c, 1, R32(0x83EB20u));
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00293188;
    }
    c.xmm[0] = c.xmm[1];
loc_00293188:
    return Ret(c);
}

// Object837624_Init (00293190): the object (ecx) given the vtable 0x837624 and a cleared +4 (in: ECX)
void Object837624_Init(X86Context& c) {
    W32(c.ecx, 0x837624u);
    W32(c.ecx + 0x4u, 0x0u);
    return Ret(c);
}

// Letter_ToFraction (002931A0): the letter al less 'a' over 25 (in: EAX)
void Letter_ToFraction(X86Context& c) {
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));
    c.eax = c.eax - 0x61u;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC4u);
    return Ret(c);
}

// LinearFalloff (002931F0): 1.0 at or below the near distance xmm1 (xmm2 at or above it), 0.0 beyond the far
// argument, else the falloff between (in: XMM2, XMM1)
void LinearFalloff(X86Context& c) {
    if (c.xmm[2].f[0] >= c.xmm[1].f[0]) {
        LoadSS(c, 0, R32(0x83EB20u));
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.esp + 0x4u));
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {
        c.xmm[0] = X86Xmm{};
        return Ret(c);
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    return Ret(c);
}

// Lerp (00293230): xmm1 plus (xmm0 less xmm1) times the argument (in: XMM0, XMM1)
void Lerp(X86Context& c) {
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    return Ret(c);
}

// UI_SetItemWord20E (00293240): the item's (+0x8D20) short +0x20E from the argument (ret 4) (in: EAX, EDX)
void UI_SetItemWord20E(X86Context& c) {
    c.ecx = R32(c.eax + 0x8D20u);
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x4u)));
    W16(c.ecx + 0x20Eu, uint16_t((c.edx & 0xFFFF)));
    return Ret(c, 0x4);
}

// UI_SetItemField208 (00293260): the item's (+0x8D20) +0x208 set to edx (in: EAX, EDX)
void UI_SetItemField208(X86Context& c) {
    c.ecx = R32(c.eax + 0x8D20u);
    W32(c.ecx + 0x208u, c.edx);
    return Ret(c);
}

// UI_SetItemField200 (00293270): the item's (+0x8D20) +0x200 set to edx (in: EAX, EDX)
void UI_SetItemField200(X86Context& c) {
    c.ecx = R32(c.eax + 0x8D20u);
    W32(c.ecx + 0x200u, c.edx);
    return Ret(c);
}

// UI_SetItemString (00293280): the item's (+0x8D20) script string +0x1FC set from the argument and the argument's
// string released (ret 4) (in: ECX)
void UI_SetItemString(X86Context& c) {
    c.ecx = R32(c.ecx + 0x8D20u);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x00293296);
    c.ecx = c.esp + 0x4u;
    CallAt(c, 0x0011D640, 0x0029329F);
    return Ret(c, 0x4);
}

// UI_SetItemFlag2 (002932B0): with al set, bit 1 of the argument item's (+0x8D20) +0x20C set (ret 4) (in: EAX)
void UI_SetItemFlag2(X86Context& c) {
    if ((c.eax & 0xFF) != 0) {
        c.eax = R32(c.esp + 0x4u);
        c.eax = R32(c.eax + 0x8D20u);
        c.eax = c.eax + 0x20Cu;
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x2u));
    }
    return Ret(c, 0x4);
}

// UI_SetItemField204 (002932D0): the item's (+0x8D20) +0x204 set to edx (in: EAX, EDX)
void UI_SetItemField204(X86Context& c) {
    c.ecx = R32(c.eax + 0x8D20u);
    W32(c.ecx + 0x204u, c.edx);
    return Ret(c);
}

// PtrList_Get (00293540): entry (argument) of the list at eax, 0 when the list is empty (ret 4) (in: EAX)
void PtrList_Get(X86Context& c) {
    if (R32(c.eax) == 0x0u) {
        c.eax = 0u;
        return Ret(c, 0x4);
    }
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + c.ecx * 4 + 0x4u);
    return Ret(c, 0x4);
}

// Com_GetLocalizedName (002936B0): the name of entry eax (1..22) in the table 0x8D4D08, else "default" (in: EAX)
void Com_GetLocalizedName(X86Context& c) {
    if (int32_t(c.eax) <= 0) goto loc_002936C3;
    if (int32_t(c.eax) >= int32_t(0x17u)) goto loc_002936C3;
    c.eax = c.eax << 4u;
    c.eax = R32(c.eax + 0x8D4D08u);
    return Ret(c);
loc_002936C3:
    c.eax = 0x831F70u;
    return Ret(c);
}

// Com_ClearPending (002936D0): the word at 0x95F590 cleared when set
void Com_ClearPending(X86Context& c) {
    c.eax = R32(0x95F590u);
    if (c.eax != 0) {
        W32(0x95F590u, 0x0u);
    }
    return Ret(c);
}

// Com_NextServerId (00293900): the server id 0x93FC28 raised (1 after a wrap to 0) and 0x95F510 and 0x95F4EC cleared
void Com_NextServerId(X86Context& c) {
    W32(0x93FC28u, R32(0x93FC28u) + 1u);
    if (R32(0x93FC28u) == 0) {
        W32(0x93FC28u, 0x1u);
    }
    c.eax = 0u;
    W32(0x95F510u, c.eax);
    W32(0x95F4ECu, c.eax);
    return Ret(c);
}

// Com_SetRedirect (002939A0): with all three set: the redirect buffer (eax), size (edx) and flush (ecx) kept and the
// buffer emptied (in: EAX, EDX, ECX)
void Com_SetRedirect(X86Context& c) {
    if (c.eax == 0) goto loc_002939C0;
    if (c.edx == 0) goto loc_002939C0;
    if (c.ecx == 0) goto loc_002939C0;
    W32(0x947B00u, c.eax);
    W32(0x93FCB0u, c.edx);
    W32(0x940354u, c.ecx);
    W8(c.eax, uint8_t(0x0u));
loc_002939C0:
    return Ret(c);
}

// Com_RandomRange (00293DE0): the next random number (seed 0x8D5A70, times 0x343FD plus 0x269EC3) scaled into
// edx..ecx (in: ECX, EDX)
void Com_RandomRange(X86Context& c) {
    c.eax = R32(0x8D5A70u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    c.eax = c.eax + 0x269EC3u;
    W32(0x8D5A70u, c.eax);
    c.eax = c.eax >> 17u;
    c.ecx = c.ecx - c.edx;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(c.ecx));
    c.eax = uint32_t(int32_t(c.eax) >> 15u);
    c.eax = c.eax + c.edx;
    return Ret(c);
}

// SetPlaneSignbits (002940C0): the sign bits of the plane normal at ecx into byte +0x11 (in: ECX)
void SetPlaneSignbits(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    SetLow8(c.eax, 0u);
    if (c.xmm[0].f[0] > F(c.ecx)) {
        SetLow8(c.eax, 0x1u);
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {
        SetLow8(c.eax, (c.eax & 0xFF) | 0x2u);
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x8u)) {
        SetLow8(c.eax, (c.eax & 0xFF) | 0x4u);
    }
    W8(c.ecx + 0x11u, uint8_t((c.eax & 0xFF)));
    return Ret(c);
}

// ProjectPointOnPlane (002940E0): the point at ecx projected onto the plane with the normal at eax, into edx (in:
// EAX, ECX, EDX)
void ProjectPointOnPlane(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));
    LoadSS(c, 1, R32(c.eax + 0x8u));
    LoadSS(c, 0, R32(c.eax));
    LoadSS(c, 4, R32(c.ecx));
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x83EB20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];
    W32(c.edx, c.xmm[4].u[0]);
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// AngleNormalizeShort (00294250): the angle xmm0 through a 16-bit short (times 65536/360, back by 360/65536) (in:
// XMM0)
void AngleNormalizeShort(X86Context& c) {
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.eax = c.eax & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);
    return Ret(c);
}

// LerpAngle (00294270): from xmm1 to xmm0 by the argument fraction, the shorter way round (in: XMM0, XMM1)
void LerpAngle(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[2] = c.xmm[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    fa = c.xmm[2].f[0]; fb = F(0x83EB60u);
    LoadSS(c, 2, R32(0x83EBCCu));
    if (fa > fb) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];
    }
    LoadSS(c, 4, R32(0x83EBD0u));
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];
    if (c.xmm[4].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    return Ret(c);
}

// Plane_Negate (002942C0): the plane at ecx negated (normal and copy of the distance word) into eax (in: ECX, EAX)
void Plane_Negate(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    W32(c.eax, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.eax + 0xCu, c.ecx);
    return Ret(c);
}

// InvTransformPoint (002943D0): the point at edx less the origin +0x24 through the transposed axis at eax, into ecx
// (in: EDX, EAX, ECX)
void InvTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x28u);
    LoadSS(c, 2, R32(c.edx + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x2Cu);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    LoadSS(c, 4, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x24u);
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x14u));
    LoadSS(c, 4, R32(c.eax + 0x10u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0xCu));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x20u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);
    return Ret(c);
}

// TransformPoint (00294470): the point (argument) through the axis at eax plus its origin +0x24, into edx (in: EAX,
// EDX)
void TransformPoint(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x24u);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x28u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x2Cu);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// MatrixMultiplyVec (00294500): the vector at ecx through the 3x3 matrix at eax (rows), into edx (in: EAX, ECX, EDX)
void MatrixMultiplyVec(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// MatrixTransposeMultiplyVec (00294580): the vector (argument) through the transposed 3x3 matrix at eax, into edx
// (in: EAX, EDX)
void MatrixTransposeMultiplyVec(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// MatrixMultiplyVec2 (00295840): the vector at ecx through the 3x3 matrix at eax (rows), into edx (a second copy)
// (in: EAX, ECX, EDX)
void MatrixMultiplyVec2(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// VectorInverse (002958C0): the vector at eax negated (in: EAX)
void VectorInverse(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax);
    W32(c.eax, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x8u);
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// Vec2_Perpendicular (002958F0): (y, -x, 0) of the vector at ecx into eax (in: ECX, EAX)
void Vec2_Perpendicular(X86Context& c) {
    c.edx = R32(c.ecx + 0x4u);
    c.xmm[0] = X86Xmm{};
    W32(c.eax, c.edx);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// CrossProduct (00295910): the cross product of eax and the argument into edx (in: EAX, EDX)
void CrossProduct(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx));
    LoadSS(c, 1, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// Vec2DistanceSquared (00295970): the 2D squared distance of eax and ecx in xmm0 (in: EAX, ECX)
void Vec2DistanceSquared(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
}

// DistanceSquared (002959A0): the squared distance of eax and ecx in xmm0 (in: EAX, ECX)
void DistanceSquared(X86Context& c) {
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x8u);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    c.xmm[0] = c.xmm[3];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
}

// VectorMA (00295A20): edx plus ecx times xmm0 into eax (in: ECX, XMM0, EDX, EAX)
void VectorMA(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edx);
    W32(c.eax, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edx + 0x4u);
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edx + 0x8u);
    W32(c.eax + 0x8u, c.xmm[1].u[0]);
    return Ret(c);
}

// VectorScale (00295A60): ecx times xmm0 into eax (in: ECX, XMM0, EAX)
void VectorScale(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x8u, c.xmm[1].u[0]);
    return Ret(c);
}

// VectorCopy (00295A90): the vector at ecx copied to eax (in: ECX, EAX)
void VectorCopy(X86Context& c) {
    c.edx = R32(c.ecx);
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.edx);
    c.ecx = R32(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.ecx);
    return Ret(c);
}

// VectorAdd (00295AB0): edx plus ecx into eax (in: EDX, ECX, EAX)
void VectorAdd(X86Context& c) {
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx);
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// VectorSubtract (00295AE0): edx less ecx into eax (in: EDX, ECX, EAX)
void VectorSubtract(X86Context& c) {
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// DotProduct (00295B10): the dot product of eax and ecx in xmm0 (in: ECX, EAX)
void DotProduct(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    return Ret(c);
}

// ClampChar (00295BD0): eax clamped to -128..127 in al (in: EAX)
void ClampChar(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0xFFFFFF80u)) {
        SetLow8(c.eax, 0x80u);
        return Ret(c);
    }
    if (int32_t(c.eax) > int32_t(0x7Fu)) {
        SetLow8(c.eax, 0x7Fu);
    }
    return Ret(c);
}

// Rand_NextSeed (00295BE0): the seed at ecx times 0x10DCD plus 1 (in: ECX)
void Rand_NextSeed(X86Context& c) {
    c.eax = R32(c.ecx);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x10DCDu));
    c.eax = c.eax + 1u;
    W32(c.ecx, c.eax);
    return Ret(c);
}

// FS_GetHandleFile (00295F20): the file word of handle eax (288-byte entries at 0x9477A0) (in: EAX)
void FS_GetHandleFile(X86Context& c) {
    c.eax = c.eax + c.eax * 8;
    c.eax = c.eax << 5u;
    c.eax = R32(c.eax + 0x9477A0u);
    return Ret(c);
}

// Com_HasDedicated (00296040): 1 when 0x95F578 is set, else 0
void Com_HasDedicated(X86Context& c) {
    c.ecx = R32(0x95F578u);
    c.eax = 0u;
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);
    return Ret(c);
}

// Range_Init (00296070): the record at eax: ecx at +8, the two arguments at +0xC and +0x10, the rest zero (ret 8)
// (in: EAX, ECX)
void Range_Init(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);
    W32(c.eax + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax, 0x0u);
    W32(c.eax + 0x4u, 0x0u);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x10u, c.ecx);
    return Ret(c, 0x8);
}

// NameMap_Lookup (00296610): the value of key (argument) in map eax of the table at ecx (UintMap_Find, index into
// +0x14, 0 when out of range), 0 when missing (ret 4) (in: EAX, ECX)
void NameMap_Lookup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);
    if (ua == ub) goto loc_00296643;
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);
    if (c.esi == 0) goto loc_00296643;
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    c.eax = c.esi + 0x8u;
    Push(c, c.eax);
    CallAt(c, 0x000231F0, 0x0029662C);
    if (c.eax == 0) goto loc_00296643;
    c.eax = R32(c.eax);
    if (c.eax >= R32(c.esi + 0x10u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.esi + 0x14u);
    c.eax = R32(c.ecx + c.eax * 4);
    c.esi = Pop(c);
    return Ret(c, 0x4);
loc_00296643:
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// Pack_RelocateIntoSlot (002966A0): the pack (esi): table (+0x18) relocated and stored in slot (second argument) of
// the first (ret 8) (in: ESI)
void Pack_RelocateIntoSlot(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x18u, c.ecx);
    CallAt(c, 0x00055B00, 0x002966AE);
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);
    return Ret(c, 0x8);
}

// Mem_InstallHooks (002968F0): the six allocator hooks written into the table at esi and installed
// (Mem_SetAllocatorHooks) (in: ESI)
void Mem_InstallHooks(X86Context& c) {
    Push(c, c.esi);
    W32(c.esi, 0x293080u);
    W32(c.esi + 0x4u, 0x2968E0u);
    W32(c.esi + 0x8u, 0x296760u);
    W32(c.esi + 0xCu, 0x296770u);
    W32(c.esi + 0x10u, 0x296820u);
    W32(c.esi + 0x14u, 0x296780u);
    CallAt(c, 0x000938F0, 0x0029691F);
    c.esp = c.esp + 0x4u;
    c.eax = c.esi;
    return Ret(c);
}

// Object837624_InitEax (00296930): the object (eax) given the vtable 0x837624 and a cleared +4 (in: EAX)
void Object837624_InitEax(X86Context& c) {
    W32(c.eax, 0x837624u);
    W32(c.eax + 0x4u, 0x0u);
    return Ret(c);
}

// FxComponent_Destruct (00296960): the component (esi) given the vtable 0x8375E0, its effect system stopped when it
// has one (+0x2C, its +4), then the base vtable 0x837624 and +4 cleared (in: ESI)
void FxComponent_Destruct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x2Cu);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.eax; ub = c.edi;
    W32(c.esi, 0x8375E0u);
    if (ua != ub) {
        c.ecx = R32(c.eax + 0x4u);
        if (c.ecx != c.edi) {
            CallAt(c, 0x00094800, 0x0029697C);
            W32(c.esi + 0x4u, c.edi);
            W32(c.esi, 0x837624u);
            c.edi = Pop(c);
            return Ret(c);
        }
        W32(c.esi + 0x2Cu, c.edi);
    }
    W32(c.esi + 0x4u, c.edi);
    W32(c.esi, 0x837624u);
    c.edi = Pop(c);
    return Ret(c);
}

// PostIncrement (00296A10): the counter at edx raised and its old value stored at eax (in: EDX, EAX)
void PostIncrement(X86Context& c) {
    c.ecx = R32(c.edx);
    Push(c, c.esi);
    c.esi = c.ecx + 0x1u;
    W32(c.edx, c.esi);
    W32(c.eax, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// ListPair_Init (00296A20): the record at eax: 1, then two empty list heads (each pointing at its own sentinel) (in:
// EAX)
void ListPair_Init(X86Context& c) {
    W32(c.eax, 0x1u);
    c.ecx = c.eax + 0x4u;
    Push(c, c.esi);
    c.esi = c.ecx + 0x4u;
    c.edx = c.ecx + 0x8u;
    W32(c.ecx + 0xCu, c.esi);
    c.ecx = c.ecx + 0x10u;
    W32(c.ecx - 0x10u, 0x0u);
    W32(c.esi, c.edx);
    W32(c.edx, 0x0u);
    c.esi = c.ecx + 0x4u;
    c.edx = c.ecx + 0x8u;
    W32(c.esi, c.edx);
    W32(c.ecx + 0xCu, c.esi);
    W32(c.ecx, 0x0u);
    W32(c.edx, 0x0u);
    c.esi = Pop(c);
    return Ret(c);
}

// UI_SetItemFlag8 (00296A60): bit 3 of the item's (+0x8D20) +0x20C set or cleared by cl (in: EAX, ECX)
void UI_SetItemFlag8(X86Context& c) {
    c.eax = R32(c.eax + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    if ((c.ecx & 0xFF) != 0) {
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x8u));
        return Ret(c);
    }
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) & 0xF7u));
    return Ret(c);
}

// Stream_IsIdleUnflagged (00296CF0): 1 when bit 1 of +0x50 is clear and +0 is 0, else 0 (in: EAX)
void Stream_IsIdleUnflagged(X86Context& c) {
    c.ecx = R32(c.eax + 0x50u);
    c.ecx = c.ecx >> 1u;
    if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_00296D05;
    if (R32(c.eax) != 0x0u) goto loc_00296D05;
    c.eax = 0x1u;
    return Ret(c);
loc_00296D05:
    c.eax = 0u;
    return Ret(c);
}

// Pack_RelocateIntoSlot2 (00296DC0): the pack (esi): table (+0x18) relocated and stored in slot (second argument) of
// the first (ret 8) (in: ESI)
void Pack_RelocateIntoSlot2(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x18u, c.ecx);
    CallAt(c, 0x00055B00, 0x00296DCE);
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);
    return Ret(c, 0x8);
}

// Pack_RelocateIntoSlot3 (00296E30): the same for another pack type (ret 8) (in: ESI)
void Pack_RelocateIntoSlot3(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x18u, c.ecx);
    CallAt(c, 0x00055B00, 0x00296E3E);
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);
    return Ret(c, 0x8);
}

// VectorNormalizeFast (00297670): the vector at eax scaled by its fast inverse square root (0x5F3759DF, one Newton
// step) (in: EAX)
void VectorNormalizeFast(X86Context& c) {
    Push(c, c.ecx);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    LoadSS(c, 1, R32(c.eax + 0x8u));
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    W32(c.esp, c.xmm[0].u[0]);
    c.ecx = R32(c.esp);
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);
    c.edx = 0x5F3759DFu;
    c.edx = c.edx - c.ecx;
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);
    LoadSS(c, 0, R32(0x83EAF4u));
    W32(c.esp, c.edx);
    LoadSS(c, 2, R32(c.esp));
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    c.ecx = Pop(c);
    return Ret(c);
}

// Rand_NextFloat (00297930): the seed at ecx advanced (times 0x10DCD plus 1) and its low 16 bits over 65536 in xmm0
// (in: ECX)
void Rand_NextFloat(X86Context& c) {
    c.eax = R32(c.ecx);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x10DCDu));
    c.eax = c.eax + 1u;
    W32(c.ecx, c.eax);
    c.eax = c.eax & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB40u);
    return Ret(c);
}

// SV_IsClientReady (00298070): 0 when +0xC is set and either 0x940A04's +0x20 is set or +0x10 differs from
// 0x93F7FC's +0x20, else 1 (in: ECX)
void SV_IsClientReady(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0xCu);
    if (c.eax == 0) goto loc_0029809B;
    c.edx = R32(0x940A04u);
    Push(c, c.esi);
    c.esi = R32(c.edx + 0x20u);
    ua = c.esi;
    c.esi = Pop(c);
    if (ua == 0) {
        if (c.eax == 0) goto loc_0029809B;
        c.eax = R32(c.ecx + 0x10u);
        c.ecx = R32(0x93F7FCu);
        if (c.eax == R32(c.ecx + 0x20u)) goto loc_0029809B;
    }
    c.eax = 0u;
    return Ret(c);
loc_0029809B:
    c.eax = 0x1u;
    return Ret(c);
}

// Zone_LookupValue (00298440): the +4 of the entry for key ecx in zone eax of the zone table (0x95F5D8), 0 when
// missing (in: EAX, ECX)
void Zone_LookupValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);
    W32(c.esp + 0x4u, c.ecx);
    if (ua == ub) goto loc_00298484;
    c.edx = R32(0x95F5D8u);
    c.esi = R32(c.edx + c.eax * 4 + 0x4u);
    if (c.esi == 0) goto loc_00298484;
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    c.ecx = c.esi + 0x8u;
    Push(c, c.ecx);
    CallAt(c, 0x000231F0, 0x00298467);
    if (c.eax == 0) goto loc_00298484;
    c.eax = R32(c.eax);
    if (c.eax >= R32(c.esi + 0x10u)) {
        c.eax = 0u;
    }
    c.edx = R32(c.esi + 0x14u);
    c.eax = R32(c.edx + c.eax * 4);
    if (c.eax == 0) goto loc_00298484;
    c.eax = R32(c.eax + 0x4u);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_00298484:
    c.eax = 0u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Com_HashEntName (00298550): the case-insensitive hash of the name at eax's first word (+6), or of no name, stored
// at esi (in: EAX, ESI)
void Com_HashEntName(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax != 0) {
        c.edx = c.eax + 0x6u;
        CallAt(c, 0x00292FE0, 0x0029855E);
        W32(c.esi, c.eax);
        c.eax = c.esi;
        return Ret(c);
    }
    c.edx = 0u;
    CallAt(c, 0x00292FE0, 0x0029856A);
    W32(c.esi, c.eax);
    c.eax = c.esi;
    return Ret(c);
}

// FxComponent_Init (002987D0): the component (eax) given vtable 0x837624, edx at +8, the two arguments at +0xC and
// +0x10, xmm0 at +0x20, the rest zero (ret 8) (in: EAX, EDX, XMM0)
void FxComponent_Init(X86Context& c) {
    c.ecx = 0u;
    W32(c.eax, 0x837624u);
    W32(c.eax + 0xCu, c.ecx);
    W16(c.eax + 0x2Au, uint16_t((c.ecx & 0xFFFF)));
    W32(c.eax + 0x8u, c.edx);
    c.edx = R32(c.esp + 0x4u);
    W32(c.eax + 0xCu, c.edx);
    c.edx = R32(c.esp + 0x8u);
    W32(c.eax + 0x20u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x10u, c.edx);
    W32(c.eax + 0x14u, c.ecx);
    W32(c.eax + 0x24u, c.xmm[0].u[0]);
    W16(c.eax + 0x28u, uint16_t((c.ecx & 0xFFFF)));
    W32(c.eax + 0x4u, c.ecx);
    W16(c.eax + 0x2Au, uint16_t((c.ecx & 0xFFFF)));
    return Ret(c, 0x8);
}

// FX_Call296B00 (00298DB0): 0x296B00 with the effects manager (0x95F5B4), ecx and the argument
void FX_Call296B00(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.edx = R32(0x95F5B4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00296B00, 0x00298DC2);
    return Ret(c);
}

// FX_Call296B80 (00298DD0): 0x296B80 with the effects manager, edx, ecx and the argument
void FX_Call296B80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    c.eax = R32(0x95F5B4u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00296B80, 0x00298DE2);
    return Ret(c);
}

// UI_SetItemColor (00298E40): bit 0 of the item's (+0x8D20) +0x20C set and its colour +0x1D0 copied from edx (in:
// ECX, EDX)
void UI_SetItemColor(X86Context& c) {
    c.eax = R32(c.ecx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x1u));
    c.eax = c.eax + 0x20Cu;
    c.eax = R32(c.ecx + 0x8D20u);
    Push(c, c.esi);
    c.esi = R32(c.edx);
    W32(c.eax + 0x1D0u, c.esi);
    c.esi = R32(c.edx + 0x4u);
    c.eax = R32(c.ecx + 0x8D20u);
    W32(c.eax + 0x1D4u, c.esi);
    c.ecx = R32(c.ecx + 0x8D20u);
    c.edx = R32(c.edx + 0x8u);
    W32(c.ecx + 0x1D8u, c.edx);
    c.esi = Pop(c);
    return Ret(c);
}

// Parser_Reset (002995D0): the parser (esi): +0x45C cleared, its parameter block reset (0x237B0) and +0x258 emptied
// (in: ESI)
void Parser_Reset(X86Context& c) {
    c.eax = c.esi + 0x8u;
    W32(c.esi + 0x45Cu, 0x0u);
    CallAt(c, 0x000237B0, 0x002995E2);
    W8(c.esi + 0x258u, uint8_t(0x0u));
    return Ret(c);
}

// AddPointToBounds2 (00299E90): the mins at eax lowered to ecx's and the maxs at edx raised to esi's (in: EAX, ECX,
// ESI, EDX)
void AddPointToBounds2(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.eax));
    fa = c.xmm[0].f[0]; fb = F(c.ecx);
    Push(c, c.edi);
    if (fa > fb) {
        c.edi = R32(c.ecx);
        W32(c.eax, c.edi);
    }
    LoadSS(c, 0, R32(c.esi));
    if (c.xmm[0].f[0] > F(c.edx)) {
        c.edi = R32(c.esi);
        W32(c.edx, c.edi);
    }
    LoadSS(c, 0, R32(c.eax + 0x4u));
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {
        c.edi = R32(c.ecx + 0x4u);
        W32(c.eax + 0x4u, c.edi);
    }
    LoadSS(c, 0, R32(c.esi + 0x4u));
    if (c.xmm[0].f[0] > F(c.edx + 0x4u)) {
        c.edi = R32(c.esi + 0x4u);
        W32(c.edx + 0x4u, c.edi);
    }
    LoadSS(c, 0, R32(c.eax + 0x8u));
    fa = c.xmm[0].f[0]; fb = F(c.ecx + 0x8u);
    c.edi = Pop(c);
    if (fa > fb) {
        c.ecx = R32(c.ecx + 0x8u);
        W32(c.eax + 0x8u, c.ecx);
    }
    LoadSS(c, 0, R32(c.esi + 0x8u));
    if (c.xmm[0].f[0] > F(c.edx + 0x8u)) {
        c.eax = R32(c.esi + 0x8u);
        W32(c.edx + 0x8u, c.eax);
    }
    return Ret(c);
}

// TransformPoint2 (0029A1A0): the point (argument) through the axis at eax plus its origin +0x24, into edx (a second
// copy) (in: EAX, EDX)
void TransformPoint2(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x24u);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x28u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x2Cu);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// Vec2DistanceSquared2 (0029A590): the 2D squared distance of eax and ecx in xmm0 (a second copy) (in: EAX, ECX)
void Vec2DistanceSquared2(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
}

// FS_BuildOSPathNoGame (0029AB80): FS_BuildOSPath with ecx, the argument, eax and 0
void FS_BuildOSPathNoGame(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    CallAt(c, 0x00297EF0, 0x0029AB91);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Com_LookupNameExt (0029AE20): "name.ext" (ecx, eax) formatted into a 128-byte stack buffer and looked up in the
// string map (0x2BF80); the found word stored at esi, which is returned (ret 8) (in: ESI)
void Com_LookupNameExt(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0xCu;
    Push(c, 0x8379D0u);
    Push(c, c.edx);
    W8(c.esp + 0x93u, uint8_t(0x0u));
    W8(c.esp + 0x14u, uint8_t(0x0u));
    CallAt(c, 0x001EE901, 0x0029AE44);
    c.esp = c.esp + 0x10u;
    Push(c, 0x0u);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x90u);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x9Cu);
    Push(c, c.eax);
    CallAt(c, 0x0002BF80, 0x0029AE71);
    c.ecx = R32(c.esp);
    W32(c.esi, c.ecx);
    c.eax = c.esi;
    c.esp = c.esp + 0x84u;
    return Ret(c, 0x8);
}

// G_GetEntityOrigin (0029AFC0): the origin (+0x140) of the entity of handle +0xC of ecx (the null entity when stale)
// copied to eax (in: ECX, EAX)
void G_GetEntityOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0xCu);
    c.ecx = c.edx;
    Push(c, c.esi);
    c.ecx = c.ecx & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0029AFED;
    Push(c, c.edi);
    c.edi = R32(c.ecx * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);
    if (ua != ub) goto loc_0029AFED;
    c.esi = R32(c.ecx * 8 + 0x97A968u);
loc_0029AFED:
    c.esi = c.esi + 0x140u;
    c.ecx = R32(c.esi);
    c.edx = c.eax;
    W32(c.edx, c.ecx);
    c.ecx = R32(c.esi + 0x4u);
    W32(c.edx + 0x4u, c.ecx);
    c.ecx = R32(c.esi + 0x8u);
    W32(c.edx + 0x8u, c.ecx);
    c.ecx = R32(c.esi + 0xCu);
    W32(c.edx + 0xCu, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// FX_IsEffectActiveGlobal (0029B2B0): FX_IsEffectActive on the effects manager (0x95F5B4)
void FX_IsEffectActiveGlobal(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(0x95F5B4u);
    CallAt(c, 0x00299150, 0x0029B2BC);
    c.esi = Pop(c);
    return Ret(c);
}

// G_EndScriptWait (0029B820): when the entity's wait (+0x3C4) is set and its id (+0x3C8) is the argument: the notify
// sent and both cleared (ret 4) (in: EAX)
void G_EndScriptWait(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    if (c.esi == 0) goto loc_0029B857;
    c.eax = R32(c.esi + 0x3C4u);
    if (c.eax == 0) goto loc_0029B857;
    c.ecx = R32(c.esi + 0x3C8u);
    if (c.ecx != R32(c.esp + 0x8u)) goto loc_0029B857;
    Push(c, c.eax);
    CallAt(c, 0x002B75C0, 0x0029B843);
    W32(c.esi + 0x3C4u, 0x0u);
    W32(c.esi + 0x3C8u, 0x0u);
loc_0029B857:
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// StringMap_LookupInto3 (0029B9D0): the string map lookup (0x2BF80) of edx in ecx, with esi the output, which is
// returned (ret 4) (in: ESI)
void StringMap_LookupInto3(X86Context& c) {
    Push(c, c.ecx);
    Push(c, 0x0u);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    CallAt(c, 0x0002BF80, 0x0029B9E9);
    c.eax = c.esi;
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// Parser_Reset2 (0029BDB0): as Parser_Reset (a second copy) (in: ESI)
void Parser_Reset2(X86Context& c) {
    c.eax = c.esi + 0x8u;
    W32(c.esi + 0x45Cu, 0x0u);
    CallAt(c, 0x000237B0, 0x0029BDC2);
    W8(c.esi + 0x258u, uint8_t(0x0u));
    return Ret(c);
}

// Cvar_InfoStringInto (0029BE60): the info string (Cvar_InfoString) copied into ebx, at most esi less 1 characters,
// terminated (in: ESI, EBX)
void Cvar_InfoStringInto(X86Context& c) {
    CallAt(c, 0x00299630, 0x0029BE65);
    c.ecx = c.esi - 0x1u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.ebx);
    CallAt(c, 0x001EED80, 0x0029BE70);
    c.esp = c.esp + 0xCu;
    W8(c.ebx + c.esi * 1 - 0x1u, uint8_t(0x0u));
    return Ret(c);
}

// Cvar_VariableStringBuffer (0029BFA0): the named cvar's string copied into esi (edi bytes), empty when there is no
// such cvar (in: ESI, EDI)
void Cvar_VariableStringBuffer(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x00299710, 0x0029BFA6);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) {
        W8(c.esi, uint8_t((c.eax & 0xFF)));
        return Ret(c);
    }
    c.edx = R32(c.eax + 0x4u);
    c.ecx = c.edi - 0x1u;
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.esi);
    CallAt(c, 0x001EED80, 0x0029BFBE);
    c.esp = c.esp + 0xCu;
    W8(c.esi + c.edi * 1 - 0x1u, uint8_t(0x0u));
    return Ret(c);
}

// Cvar_VariableString (0029BFD0): the named cvar's string, "" when there is none
void Cvar_VariableString(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x00299710, 0x0029BFD6);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) {
        c.eax = 0x82DFEBu;
        return Ret(c);
    }
    c.eax = R32(c.eax + 0x4u);
    return Ret(c);
}

// Cvar_VariableInteger (0029BFF0): the named cvar's integer (+0x20), 0 when there is none
void Cvar_VariableInteger(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x00299710, 0x0029BFF6);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) {
        return Ret(c);
    }
    c.eax = R32(c.eax + 0x20u);
    return Ret(c);
}

// Cvar_VariableValue (0029C010): the named cvar's value (+0x1C) in xmm0, 0.0 when there is none
void Cvar_VariableValue(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x00299710, 0x0029C016);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        LoadSS(c, 0, R32(c.eax + 0x1Cu));
    }
    return Ret(c);
}

// Zone_FindByName (0029D5C0): the +4 of the zone named eax (hash of the name, Zone_FindByHash on 0x95F5D8), 0 when
// missing (in: EAX)
void Zone_FindByName(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.esi);
    c.esi = R32(0x95F5D8u);
    if (ua == 0) goto loc_0029D5E1;
    CallAt(c, 0x00024440, 0x0029D5D0);
    Push(c, c.eax);
    c.eax = c.esi;
    CallAt(c, 0x002984F0, 0x0029D5D8);
    if (c.eax == 0) goto loc_0029D5E1;
    c.eax = R32(c.eax + 0x4u);
    c.esi = Pop(c);
    return Ret(c);
loc_0029D5E1:
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// FX_Effects29B620 (0029E1A0): 0x29B620 on the effects manager with eax
void FX_Effects29B620(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(0x95F5B4u);
    Push(c, c.eax);
    CallAt(c, 0x0029B620, 0x0029E1AD);
    c.esi = Pop(c);
    return Ret(c);
}

// FX_Effects29B620B (0029E1B0): 0x29B620 on the effects manager with eax (a second copy)
void FX_Effects29B620B(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(0x95F5B4u);
    Push(c, c.eax);
    CallAt(c, 0x0029B620, 0x0029E1BD);
    c.esi = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0028C2B0) { decomp::Stream_IsState2(ctx); }
DECOMP_FUNC(0028C360) { decomp::RoundToFloat(ctx); }
DECOMP_FUNC(0028C3E0) { decomp::Stream_GetZoneEntry(ctx); }
DECOMP_FUNC(0028C400) { decomp::Stream_GetZoneEntryField24(ctx); }
DECOMP_FUNC(0028C730) { decomp::MemContext_IsState3(ctx); }
DECOMP_FUNC(0028C760) { decomp::MemContext_IsIdle(ctx); }
DECOMP_FUNC(0028C9F0) { decomp::Stream_ResetPriority(ctx); }
DECOMP_FUNC(0028CA00) { decomp::Stream_SetPriority(ctx); }
DECOMP_FUNC(0028CCD0) { decomp::MemContext_GetCurrent(ctx); }
DECOMP_FUNC(0028CFE0) { decomp::Stream_FindRawName(ctx); }
DECOMP_FUNC(0028D010) { decomp::Stream_ClearZoneSlot(ctx); }
DECOMP_FUNC(0028D080) { decomp::Stream_FindRawNameGlobal(ctx); }
DECOMP_FUNC(0028D840) { decomp::MemContext_PopSaved(ctx); }
DECOMP_FUNC(0028DFD0) { decomp::MemContext_GetCount(ctx); }
DECOMP_FUNC(0028DFE0) { decomp::MemContext_GetEntry(ctx); }
DECOMP_FUNC(0028E9D0) { decomp::Stream_RelocateRawPack(ctx); }
DECOMP_FUNC(0028E9F0) { decomp::Stream_RelocateZonePack(ctx); }
DECOMP_FUNC(0028ED60) { decomp::Stream_FindZoneRawFileGlobal(ctx); }
DECOMP_FUNC(0028ED80) { decomp::Stream_AddZoneRawFileGlobal(ctx); }
DECOMP_FUNC(0028EDA0) { decomp::Stream_RelocateRawPackGlobal(ctx); }
DECOMP_FUNC(0028EDD0) { decomp::Stream_RelocateZonePackGlobal(ctx); }
DECOMP_FUNC(0028FBC0) { decomp::Stream_Call28E610(ctx); }
DECOMP_FUNC(0028FCB0) { decomp::Stream_RegisterFontGlobal(ctx); }
DECOMP_FUNC(00290140) { decomp::MemContext_ListActiveIfAny(ctx); }
DECOMP_FUNC(00290B10) { decomp::Stream_FindEffectGlobal(ctx); }
DECOMP_FUNC(00290B40) { decomp::Stream_FindSkelGlobal(ctx); }
DECOMP_FUNC(00290B60) { decomp::Stream_FindMeshFileGlobal(ctx); }
DECOMP_FUNC(00290B80) { decomp::Stream_FindInZonesGlobal(ctx); }
DECOMP_FUNC(00290BA0) { decomp::Stream_Find290550Global(ctx); }
DECOMP_FUNC(00290BC0) { decomp::Stream_FindTextureGlobal(ctx); }
DECOMP_FUNC(00290BE0) { decomp::Stream_Find290550AnyGlobal(ctx); }
DECOMP_FUNC(002911A0) { decomp::Stream_Call291140Global(ctx); }
DECOMP_FUNC(00292F40) { decomp::Com_HasBraces(ctx); }
DECOMP_FUNC(00293090) { decomp::MemContext_SwapSaved(ctx); }
DECOMP_FUNC(00293170) { decomp::Clamp01(ctx); }
DECOMP_FUNC(00293190) { decomp::Object837624_Init(ctx); }
DECOMP_FUNC(002931A0) { decomp::Letter_ToFraction(ctx); }
DECOMP_FUNC(002931F0) { decomp::LinearFalloff(ctx); }
DECOMP_FUNC(00293230) { decomp::Lerp(ctx); }
DECOMP_FUNC(00293240) { decomp::UI_SetItemWord20E(ctx); }
DECOMP_FUNC(00293260) { decomp::UI_SetItemField208(ctx); }
DECOMP_FUNC(00293270) { decomp::UI_SetItemField200(ctx); }
DECOMP_FUNC(00293280) { decomp::UI_SetItemString(ctx); }
DECOMP_FUNC(002932B0) { decomp::UI_SetItemFlag2(ctx); }
DECOMP_FUNC(002932D0) { decomp::UI_SetItemField204(ctx); }
DECOMP_FUNC(00293540) { decomp::PtrList_Get(ctx); }
DECOMP_FUNC(002936B0) { decomp::Com_GetLocalizedName(ctx); }
DECOMP_FUNC(002936D0) { decomp::Com_ClearPending(ctx); }
DECOMP_FUNC(00293900) { decomp::Com_NextServerId(ctx); }
DECOMP_FUNC(002939A0) { decomp::Com_SetRedirect(ctx); }
DECOMP_FUNC(00293DE0) { decomp::Com_RandomRange(ctx); }
DECOMP_FUNC(002940C0) { decomp::SetPlaneSignbits(ctx); }
DECOMP_FUNC(002940E0) { decomp::ProjectPointOnPlane(ctx); }
DECOMP_FUNC(00294250) { decomp::AngleNormalizeShort(ctx); }
DECOMP_FUNC(00294270) { decomp::LerpAngle(ctx); }
DECOMP_FUNC(002942C0) { decomp::Plane_Negate(ctx); }
DECOMP_FUNC(002943D0) { decomp::InvTransformPoint(ctx); }
DECOMP_FUNC(00294470) { decomp::TransformPoint(ctx); }
DECOMP_FUNC(00294500) { decomp::MatrixMultiplyVec(ctx); }
DECOMP_FUNC(00294580) { decomp::MatrixTransposeMultiplyVec(ctx); }
DECOMP_FUNC(00295840) { decomp::MatrixMultiplyVec2(ctx); }
DECOMP_FUNC(002958C0) { decomp::VectorInverse(ctx); }
DECOMP_FUNC(002958F0) { decomp::Vec2_Perpendicular(ctx); }
DECOMP_FUNC(00295910) { decomp::CrossProduct(ctx); }
DECOMP_FUNC(00295970) { decomp::Vec2DistanceSquared(ctx); }
DECOMP_FUNC(002959A0) { decomp::DistanceSquared(ctx); }
DECOMP_FUNC(00295A20) { decomp::VectorMA(ctx); }
DECOMP_FUNC(00295A60) { decomp::VectorScale(ctx); }
DECOMP_FUNC(00295A90) { decomp::VectorCopy(ctx); }
DECOMP_FUNC(00295AB0) { decomp::VectorAdd(ctx); }
DECOMP_FUNC(00295AE0) { decomp::VectorSubtract(ctx); }
DECOMP_FUNC(00295B10) { decomp::DotProduct(ctx); }
DECOMP_FUNC(00295BD0) { decomp::ClampChar(ctx); }
DECOMP_FUNC(00295BE0) { decomp::Rand_NextSeed(ctx); }
DECOMP_FUNC(00295F20) { decomp::FS_GetHandleFile(ctx); }
DECOMP_FUNC(00296040) { decomp::Com_HasDedicated(ctx); }
DECOMP_FUNC(00296070) { decomp::Range_Init(ctx); }
DECOMP_FUNC(00296610) { decomp::NameMap_Lookup(ctx); }
DECOMP_FUNC(002966A0) { decomp::Pack_RelocateIntoSlot(ctx); }
DECOMP_FUNC(002968F0) { decomp::Mem_InstallHooks(ctx); }
DECOMP_FUNC(00296930) { decomp::Object837624_InitEax(ctx); }
DECOMP_FUNC(00296960) { decomp::FxComponent_Destruct(ctx); }
DECOMP_FUNC(00296A10) { decomp::PostIncrement(ctx); }
DECOMP_FUNC(00296A20) { decomp::ListPair_Init(ctx); }
DECOMP_FUNC(00296A60) { decomp::UI_SetItemFlag8(ctx); }
DECOMP_FUNC(00296CF0) { decomp::Stream_IsIdleUnflagged(ctx); }
DECOMP_FUNC(00296DC0) { decomp::Pack_RelocateIntoSlot2(ctx); }
DECOMP_FUNC(00296E30) { decomp::Pack_RelocateIntoSlot3(ctx); }
DECOMP_FUNC(00297670) { decomp::VectorNormalizeFast(ctx); }
DECOMP_FUNC(00297930) { decomp::Rand_NextFloat(ctx); }
DECOMP_FUNC(00298070) { decomp::SV_IsClientReady(ctx); }
DECOMP_FUNC(00298440) { decomp::Zone_LookupValue(ctx); }
DECOMP_FUNC(00298550) { decomp::Com_HashEntName(ctx); }
DECOMP_FUNC(002987D0) { decomp::FxComponent_Init(ctx); }
DECOMP_FUNC(00298DB0) { decomp::FX_Call296B00(ctx); }
DECOMP_FUNC(00298DD0) { decomp::FX_Call296B80(ctx); }
DECOMP_FUNC(00298E40) { decomp::UI_SetItemColor(ctx); }
DECOMP_FUNC(002995D0) { decomp::Parser_Reset(ctx); }
DECOMP_FUNC(00299E90) { decomp::AddPointToBounds2(ctx); }
DECOMP_FUNC(0029A1A0) { decomp::TransformPoint2(ctx); }
DECOMP_FUNC(0029A590) { decomp::Vec2DistanceSquared2(ctx); }
DECOMP_FUNC(0029AB80) { decomp::FS_BuildOSPathNoGame(ctx); }
DECOMP_FUNC(0029AE20) { decomp::Com_LookupNameExt(ctx); }
DECOMP_FUNC(0029AFC0) { decomp::G_GetEntityOrigin(ctx); }
DECOMP_FUNC(0029B2B0) { decomp::FX_IsEffectActiveGlobal(ctx); }
DECOMP_FUNC(0029B820) { decomp::G_EndScriptWait(ctx); }
DECOMP_FUNC(0029B9D0) { decomp::StringMap_LookupInto3(ctx); }
DECOMP_FUNC(0029BDB0) { decomp::Parser_Reset2(ctx); }
DECOMP_FUNC(0029BE60) { decomp::Cvar_InfoStringInto(ctx); }
DECOMP_FUNC(0029BFA0) { decomp::Cvar_VariableStringBuffer(ctx); }
DECOMP_FUNC(0029BFD0) { decomp::Cvar_VariableString(ctx); }
DECOMP_FUNC(0029BFF0) { decomp::Cvar_VariableInteger(ctx); }
DECOMP_FUNC(0029C010) { decomp::Cvar_VariableValue(ctx); }
DECOMP_FUNC(0029D5C0) { decomp::Zone_FindByName(ctx); }
DECOMP_FUNC(0029E1A0) { decomp::FX_Effects29B620(ctx); }
DECOMP_FUNC(0029E1B0) { decomp::FX_Effects29B620B(ctx); }
