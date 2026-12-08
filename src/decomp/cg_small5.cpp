// Small client game (HUD, view, local entities, events) and stream helpers in 0x270000-0x28BFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/cg_small5.h, autotest.py) and in play.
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

// G_PushOrBlock (00271070): for an entity with no +0x38, +0x14, +0x297 or +0x3B4: its pusher (+0x380), when it is
// another entity not blocked (0x11200 on +0x2F8), marked and moved (0x270990) with ebx, else the entity itself (in:
// ESI)
void G_PushOrBlock(X86Context& c) {
    c.eax = R32(c.esi + 0x38u);
    if (c.eax != 0) goto loc_002710DD;
    c.eax = R32(c.esi + 0x14u);
    if (c.eax != 0) goto loc_002710DD;
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x297u)));
    if ((c.eax & 0xFF) != 0) goto loc_002710DD;
    c.eax = R32(c.esi + 0x3B4u);
    if (c.eax != 0) goto loc_002710DD;
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x380u);
    if (c.edi == 0) goto loc_002710CA;
    c.ecx = c.esi + 0x2F8u;
    CallAt(c, 0x00011200, 0x002710A8);
    if ((c.eax & 0xFF) != 0) goto loc_002710CA;
    if (c.esi == c.edi) goto loc_002710CA;
    Push(c, c.ebx);
    W8(c.edi + 0x297u, uint8_t(0x1u));
    c.eax = R32(c.esi + 0x380u);
    Push(c, c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x00270990, 0x002710C5);
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
    return Ret(c);
loc_002710CA:
    Push(c, c.ebx);
    Push(c, c.ebx);
    Push(c, c.esi);
    W8(c.esi + 0x297u, uint8_t(0x1u));
    CallAt(c, 0x00270990, 0x002710D9);
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
loc_002710DD:
    return Ret(c);
}

// CG_IsFlag14Set (00275030): bit 20 of 0x972610
void CG_IsFlag14Set(X86Context& c) {
    c.eax = R32(0x972610u);
    c.eax = c.eax >> 20u;
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);
    return Ret(c);
}

// CG_AddViewOffset (00275740): the view offset (0x972FCC) added to the vector at eax (in: EAX)
void CG_AddViewOffset(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972FCCu);
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972FD0u);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972FD4u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_ClearSceneCallback (002758A0): the scene callback 2 cleared and the two blend values (0x973A5C, 0x973A60)
// zeroed
void CG_ClearSceneCallback(X86Context& c) {
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x2u);
    CallAt(c, 0x0005E5C0, 0x002758AB);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0xCu;
    W32(0x973A5Cu, c.xmm[0].u[0]);
    W32(0x973A60u, c.xmm[0].u[0]);
    return Ret(c);
}

// CubicInterpolate (002758D0): the cubic interpolation of xmm1..xmm4 by xmm5 (in: XMM1, XMM2, XMM3, XMM4, XMM5)
void CubicInterpolate(X86Context& c) {
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];
    c.xmm[0] = c.xmm[4];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    return Ret(c);
}

// CG_ResetHudIndexes (00275950): 0x972AF4 and 0x972AEC set to -1 and 0x972C40 to 1 (in: EAX)
void CG_ResetHudIndexes(X86Context& c) {
    c.eax = c.eax | 0xFFFFFFFFu;
    W32(0x972AF4u, c.eax);
    W32(0x972AECu, c.eax);
    W32(0x972C40u, 0x1u);
    return Ret(c);
}

// CG_SetTime (00275A00): the client time (0x97253C) and its copy (0x972540) set to eax (in: EAX)
void CG_SetTime(X86Context& c) {
    W32(0x97253Cu, c.eax);
    W32(0x972540u, c.eax);
    return Ret(c);
}

// CG_HudAlignX (00275B10): the x position of a HUD element by its alignment (+0x18): left, centre (half the width
// less the argument) or right (in: EAX, ECX)
void CG_HudAlignX(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.eax + 0x18u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua != ub) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) {
            c.eax = c.eax - 1u;
            if (c.eax != 0) {
                c.xmm[0] = X86Xmm{};
                return Ret(c);
            }
            LoadSS(c, 0, R32(c.ecx + 0xCu));
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4u);
            return Ret(c);
        }
        LoadSS(c, 0, R32(c.ecx + 0xCu));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    return Ret(c);
}

// CG_HudLerpY (00275C00): the element's y lerped over its move time (+0x54, +0x58) from +0x50 to +8, then aligned by
// +0x18 against the height (edi+0xC) (in: EAX, EDI)
void CG_HudLerpY(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x58u);
    ua = c.edx;
    Push(c, c.ebx);
    if (int32_t(ua) <= 0) goto loc_00275C44;
    c.ecx = R32(0x97253Cu);
    c.ecx = c.ecx - R32(c.eax + 0x54u);
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00275C44;
    c.ebx = R32(c.eax + 0x8u);
    LoadSS(c, 2, R32(0x83EB20u));
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x50u);
    c.ebx = c.ebx - c.esi;
    c.ebx = uint32_t(int32_t(c.ebx) * int32_t(c.ecx));
    c.xmm[1].f[0] = float(int32_t(c.edx));
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];
    c.xmm[0].f[0] = float(int32_t(c.ebx));
    c.xmm[1].f[0] = float(int32_t(c.esi));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.esi = Pop(c);
    goto loc_00275C49;
loc_00275C44:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x8u)));
loc_00275C49:
    c.eax = R32(c.eax + 0x18u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    c.ebx = Pop(c);
    if (ua == ub) goto loc_00275C6F;
    c.eax = c.eax - 1u;
    if (c.eax != 0) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) goto loc_00275C6F;
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xCu);
        return Ret(c);
    }
    LoadSS(c, 1, R32(c.edi + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
loc_00275C6F:
    return Ret(c);
}

// CG_HudLerpX (00275C70): the element's x lerped over its move time from +0x4C to +4, then aligned by +0x14 against
// the width (edi+8) (in: EAX, EDI)
void CG_HudLerpX(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x58u);
    ua = c.edx;
    Push(c, c.ebx);
    if (int32_t(ua) <= 0) goto loc_00275CB4;
    c.ecx = R32(0x97253Cu);
    c.ecx = c.ecx - R32(c.eax + 0x54u);
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00275CB4;
    c.ebx = R32(c.eax + 0x4u);
    LoadSS(c, 2, R32(0x83EB20u));
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x4Cu);
    c.ebx = c.ebx - c.esi;
    c.ebx = uint32_t(int32_t(c.ebx) * int32_t(c.ecx));
    c.xmm[1].f[0] = float(int32_t(c.edx));
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];
    c.xmm[0].f[0] = float(int32_t(c.ebx));
    c.xmm[1].f[0] = float(int32_t(c.esi));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.esi = Pop(c);
    goto loc_00275CB9;
loc_00275CB4:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x4u)));
loc_00275CB9:
    c.eax = R32(c.eax + 0x14u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    c.ebx = Pop(c);
    if (ua == ub) goto loc_00275CDF;
    c.eax = c.eax - 1u;
    if (c.eax != 0) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) goto loc_00275CDF;
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);
        return Ret(c);
    }
    LoadSS(c, 1, R32(c.edi + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
loc_00275CDF:
    return Ret(c);
}

// CG_HudWidthOrDefault (00275CE0): eax as a float, or the argument's +0x28 when 0 (in: EAX)
void CG_HudWidthOrDefault(X86Context& c) {
    if (c.eax != 0) {
        c.xmm[0].f[0] = float(int32_t(c.eax));
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.eax + 0x28u));
    return Ret(c);
}

// CG_UpdateFrameInterpolation (00275DB0): the interpolation fraction (0x972530) of the time between the two
// snapshots, 0 when they match, never below 0
void CG_UpdateFrameInterpolation(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x971AA8u);
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(0x971AACu);
    c.eax = R32(c.edx + 0x4u);
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;
    if (ua == ub) {
        c.xmm[0] = X86Xmm{};
        W32(0x972530u, c.xmm[0].u[0]);
        return Ret(c);
    }
    c.edx = R32(0x97253Cu);
    c.edx = c.edx - c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(0x972530u, c.xmm[0].u[0]);
    if (fa > fb) {
        W32(0x972530u, c.xmm[1].u[0]);
    }
    return Ret(c);
}

// CG_ScaleXY (00276130): the x (ecx) and y (eax) scaled by the screen scales 0x9758B8 and 0x9758BC (in: ECX, EAX)
void CG_ScaleXY(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758B8u);
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);
    W32(c.eax, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_ScaleRect (00276160): x, y, width and height (esi, edx, ecx, eax) scaled by the screen scales (in: ESI, EDX,
// ECX, EAX)
void CG_ScaleRect(X86Context& c) {
    LoadSS(c, 0, R32(c.esi));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758B8u);
    W32(c.esi, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758B8u);
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);
    W32(c.eax, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_GetViewOrigin (00276F40): the view origin (0x972BB0) copied to eax (in: EAX)
void CG_GetViewOrigin(X86Context& c) {
    LoadSS(c, 0, R32(0x972BB0u));
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x972BB4u));
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x972BB8u));
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_ResetBlur (002770C0): the blur scale (0x973A58) 1.0 and the two blur values cleared
void CG_ResetBlur(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));
    W32(0x973A58u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(0x961778u, c.xmm[0].u[0]);
    W32(0x96177Cu, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_FreeLocalEntity (00277690): the local entity (esi) unlinked from the active list and put on the free list
// (0x94C9D8); an error when not active (in: ESI)
void CG_FreeLocalEntity(X86Context& c) {
    if (R32(c.esi) == 0x0u) {
        Push(c, 0x839910u);
        CallAt(c, 0x00277630, 0x0027769F);
        c.esp = c.esp + 0x4u;
    }
    c.ecx = R32(c.esi + 0x4u);
    c.eax = R32(c.esi);
    W32(c.eax + 0x4u, c.ecx);
    c.edx = R32(c.esi + 0x4u);
    c.eax = R32(c.esi);
    c.ecx = R32(0x94C9D8u);
    W32(c.edx, c.eax);
    W32(c.esi + 0x4u, c.ecx);
    W32(0x94C9D8u, c.esi);
    return Ret(c);
}

// CG_HudLerpHeight (00277790): the element's height (+0x34, the default +0x28 for 0) lerped from +0x40 over its
// scale time (+0x44, +0x48) (in: EAX, ESI)
void CG_HudLerpHeight(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x34u);
    ua = c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    if (ua == 0) {
        LoadSS(c, 1, R32(c.esi + 0x28u));
    }
    c.edx = R32(c.eax + 0x48u);
    if (int32_t(c.edx) <= 0) goto loc_002777E9;
    c.ecx = R32(0x97253Cu);
    c.ecx = c.ecx - R32(c.eax + 0x44u);
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_002777E9;
    c.eax = R32(c.eax + 0x40u);
    ua = c.eax;
    c.xmm[2].f[0] = float(int32_t(c.eax));
    if (ua == 0) {
        LoadSS(c, 2, R32(c.esi + 0x28u));
    }
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[3].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];
    c.xmm[3].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
loc_002777E9:
    c.xmm[0] = c.xmm[1];
    return Ret(c);
}

// CG_HudLerpWidth (002777F0): the element's width (+0x30, the default +0x28 for 0) lerped from +0x3C over its scale
// time (in: EAX, ESI)
void CG_HudLerpWidth(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x30u);
    ua = c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    if (ua == 0) {
        LoadSS(c, 1, R32(c.esi + 0x28u));
    }
    c.edx = R32(c.eax + 0x48u);
    if (int32_t(c.edx) <= 0) goto loc_00277849;
    c.ecx = R32(0x97253Cu);
    c.ecx = c.ecx - R32(c.eax + 0x44u);
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00277849;
    c.eax = R32(c.eax + 0x3Cu);
    ua = c.eax;
    c.xmm[2].f[0] = float(int32_t(c.eax));
    if (ua == 0) {
        LoadSS(c, 2, R32(c.esi + 0x28u));
    }
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[3].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];
    c.xmm[3].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
loc_00277849:
    c.xmm[0] = c.xmm[1];
    return Ret(c);
}

// CG_ApplyBobOffset (00278AB0): the bob offsets (0x972C24, 0x972C28) taken from y and added to z of the vector at
// eax (in: EAX)
void CG_ApplyBobOffset(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972C24u);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x972C28u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x8u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_AddRefEntity (002795B0): the entity's refEntity (+0x3C) added to the scene (in: EAX)
void CG_AddRefEntity(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    Push(c, 0xFFFFFFFFu);
    c.esi = c.esi + 0x3Cu;
    CallAt(c, 0x00238820, 0x002795BD);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
}

// CG_CopyLerpOrigin (002798E0): the origin (+0x140) copied to +0x60 (in: EAX)
void CG_CopyLerpOrigin(X86Context& c) {
    c.ecx = R32(c.eax + 0x140u);
    W32(c.eax + 0x60u, c.ecx);
    c.edx = R32(c.eax + 0x144u);
    W32(c.eax + 0x64u, c.edx);
    c.ecx = R32(c.eax + 0x148u);
    W32(c.eax + 0x68u, c.ecx);
    return Ret(c);
}

// CG_ResetShellShock (0027C890): the shell shock sound stopped, the blur reset, the scene callback cleared and
// 0x961770 zeroed
void CG_ResetShellShock(X86Context& c) {
    CallAt(c, 0x0027B860, 0x0027C895);
    LoadSS(c, 0, R32(0x83EB20u));
    Push(c, 0x0u);
    W32(0x973A58u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    Push(c, 0x0u);
    Push(c, 0x2u);
    W32(0x961778u, c.xmm[0].u[0]);
    W32(0x96177Cu, c.xmm[0].u[0]);
    CallAt(c, 0x0005E5C0, 0x0027C8C3);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0xCu;
    W32(0x973A5Cu, c.xmm[0].u[0]);
    W32(0x973A60u, c.xmm[0].u[0]);
    W32(0x961770u, 0x0u);
    return Ret(c);
}

// CG_TranslateCgame (0027CCD0): CG_TranslateString of "cgame"
void CG_TranslateCgame(X86Context& c) {
    Push(c, 0x83521Cu);
    CallAt(c, 0x0027B9F0, 0x0027CCDA);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// CG_CenterPrintInt (00282CF0): CG_CenterPrint with the argument as a float, ecx and 0
void CG_CenterPrintInt(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x4u)));
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, c.ecx);
    c.eax = 0u;
    CallAt(c, 0x002800A0, 0x00282D05);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CG_EntityEvent10 (0028A310): for an entity of type 10 (first byte), 0x288DF0 with dl 0; others nothing (in: EAX)
void CG_EntityEvent10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = uint32_t(R8(c.edi));
    ua = c.eax; ub = 0xAu;
    c.eax = c.eax - 0xAu;
    if (ua != ub) {
        c.eax = c.eax - 1u;
        c.edi = Pop(c);
        return Ret(c);
    }
    SetLow8(c.edx, 0u);
    CallAt(c, 0x00288DF0, 0x0028A325);
    c.edi = Pop(c);
    return Ret(c);
}

// CG_AddPacketEntity (0028A330): for an entity type below 0x11: its lerp positions calculated, then on into
// CG_AddCEntity (in: ESI)
void CG_AddPacketEntity(X86Context& c) {
    if (uint32_t(R8(c.esi)) < 0x11u) {
        Push(c, c.esi);
        CallAt(c, 0x002821E0, 0x0028A33B);
        c.esp = c.esp + 0x4u;
        c.eax = c.esi;
        return Jump(c, 0x0028A250);
    }
    return Ret(c);
}

// CG_BulletTracer (0028A350): CG_BulletTracerAndWhizBy with the argument, ecx, eax and the client number 0x8DA6E0
void CG_BulletTracer(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);
    Push(c, c.eax);
    c.eax = R32(0x8DA6E0u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00289270, 0x0028A361);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CG_ForceCheckEvents (0028A980): +0x418 set to 1, then CG_CheckEvents (in: EAX)
void CG_ForceCheckEvents(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    W32(c.esi + 0x418u, 0x1u);
    CallAt(c, 0x0028A510, 0x0028A992);
    c.esi = Pop(c);
    return Ret(c);
}

// CG_TransitionPlayerState (0028A9A0): damage feedback when the damage count (+0x28) changed and is set (+0x2C,
// +0x30, +0x34), the ammo check, then the playerstate events (in: ESI, EAX)
void CG_TransitionPlayerState(X86Context& c) {
    c.ecx = R32(c.esi + 0x28u);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x28u);
    if (c.eax == c.ecx) goto loc_0028A9C3;
    c.eax = R32(c.edi + 0x34u);
    if (c.eax == 0) goto loc_0028A9C3;
    c.ecx = R32(c.edi + 0x30u);
    Push(c, c.eax);
    c.eax = R32(c.edi + 0x2Cu);
    CallAt(c, 0x0027EB80, 0x0028A9C0);
    c.esp = c.esp + 0x4u;
loc_0028A9C3:
    CallAt(c, 0x002793F0, 0x0028A9C8);
    c.edx = R32(c.esp + 0xCu);
    c.eax = R32(c.esp + 0x8u);
    c.ecx = c.esi;
    CallAt(c, 0x0028A440, 0x0028A9D7);
    c.edi = Pop(c);
    return Ret(c);
}

// Stream_IsLoadedRequest (0028BCB0): 1 when the request's id (+0x20) is edx and its state (+0x10) 1, else 0 (in:
// EAX, EDX)
void Stream_IsLoadedRequest(X86Context& c) {
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx != c.edx) goto loc_0028BCC3;
    if (R32(c.eax + 0x10u) != 0x1u) goto loc_0028BCC3;
    c.eax = 0x1u;
    return Ret(c);
loc_0028BCC3:
    c.eax = 0u;
    return Ret(c);
}

// Stream_IsIdleRequest (0028BCD0): 1 when the request's id (+0x20) is edx and its state (+0x10) 0, else 0 (in: EAX,
// EDX)
void Stream_IsIdleRequest(X86Context& c) {
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx != c.edx) goto loc_0028BCE4;
    c.ecx = R32(c.eax + 0x10u);
    if (c.ecx != 0) goto loc_0028BCE4;
    c.eax = 0x1u;
    return Ret(c);
loc_0028BCE4:
    c.eax = 0u;
    return Ret(c);
}

// Copy16From0C (0028BD70): the 16 bytes at ecx+0xC copied to eax (in: ECX, EAX)
void Copy16From0C(X86Context& c) {
    c.ecx = c.ecx + 0xCu;
    Push(c, c.esi);
    c.esi = R32(c.ecx);
    c.edx = c.eax;
    W32(c.edx, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    W32(c.edx + 0x4u, c.esi);
    c.esi = R32(c.ecx + 0x8u);
    W32(c.edx + 0x8u, c.esi);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.edx + 0xCu, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// MemContext_Register (0028BF40): the object's vtable (eax) set to 0x838220's and the object added to the list of up
// to 20 at 0x9719FC (in: EAX)
void MemContext_Register(X86Context& c) {
    W32(c.eax, 0x838220u);
    c.ecx = R32(0x9719F8u);
    if (int32_t(c.ecx) < int32_t(0x14u)) {
        W32(c.ecx * 4 + 0x9719FCu, c.eax);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00271070) { decomp::G_PushOrBlock(ctx); }
DECOMP_FUNC(00275030) { decomp::CG_IsFlag14Set(ctx); }
DECOMP_FUNC(00275740) { decomp::CG_AddViewOffset(ctx); }
DECOMP_FUNC(002758A0) { decomp::CG_ClearSceneCallback(ctx); }
DECOMP_FUNC(002758D0) { decomp::CubicInterpolate(ctx); }
DECOMP_FUNC(00275950) { decomp::CG_ResetHudIndexes(ctx); }
DECOMP_FUNC(00275A00) { decomp::CG_SetTime(ctx); }
DECOMP_FUNC(00275B10) { decomp::CG_HudAlignX(ctx); }
DECOMP_FUNC(00275C00) { decomp::CG_HudLerpY(ctx); }
DECOMP_FUNC(00275C70) { decomp::CG_HudLerpX(ctx); }
DECOMP_FUNC(00275CE0) { decomp::CG_HudWidthOrDefault(ctx); }
DECOMP_FUNC(00275DB0) { decomp::CG_UpdateFrameInterpolation(ctx); }
DECOMP_FUNC(00276130) { decomp::CG_ScaleXY(ctx); }
DECOMP_FUNC(00276160) { decomp::CG_ScaleRect(ctx); }
DECOMP_FUNC(00276F40) { decomp::CG_GetViewOrigin(ctx); }
DECOMP_FUNC(002770C0) { decomp::CG_ResetBlur(ctx); }
DECOMP_FUNC(00277690) { decomp::CG_FreeLocalEntity(ctx); }
DECOMP_FUNC(00277790) { decomp::CG_HudLerpHeight(ctx); }
DECOMP_FUNC(002777F0) { decomp::CG_HudLerpWidth(ctx); }
DECOMP_FUNC(00278AB0) { decomp::CG_ApplyBobOffset(ctx); }
DECOMP_FUNC(002795B0) { decomp::CG_AddRefEntity(ctx); }
DECOMP_FUNC(002798E0) { decomp::CG_CopyLerpOrigin(ctx); }
DECOMP_FUNC(0027C890) { decomp::CG_ResetShellShock(ctx); }
DECOMP_FUNC(0027CCD0) { decomp::CG_TranslateCgame(ctx); }
DECOMP_FUNC(00282CF0) { decomp::CG_CenterPrintInt(ctx); }
DECOMP_FUNC(0028A310) { decomp::CG_EntityEvent10(ctx); }
DECOMP_FUNC(0028A330) { decomp::CG_AddPacketEntity(ctx); }
DECOMP_FUNC(0028A350) { decomp::CG_BulletTracer(ctx); }
DECOMP_FUNC(0028A980) { decomp::CG_ForceCheckEvents(ctx); }
DECOMP_FUNC(0028A9A0) { decomp::CG_TransitionPlayerState(ctx); }
DECOMP_FUNC(0028BCB0) { decomp::Stream_IsLoadedRequest(ctx); }
DECOMP_FUNC(0028BCD0) { decomp::Stream_IsIdleRequest(ctx); }
DECOMP_FUNC(0028BD70) { decomp::Copy16From0C(ctx); }
DECOMP_FUNC(0028BF40) { decomp::MemContext_Register(ctx); }
