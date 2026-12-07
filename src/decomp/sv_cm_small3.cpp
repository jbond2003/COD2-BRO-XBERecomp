// Small server, collision, script, model and sound helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/sv_cm_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
#include <cmath>

#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// FS_ListFiles (002A1FB0): FS_ListFilteredFiles(path, extension, null, count).
void FS_ListFiles(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);
    c.ecx = R32(c.esp + 0x8u);
    c.edx = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0029EA80, 0x002A1FC6);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// FS_TouchFile_f (002A2440): console command (exactly one argument) that sets 0x00940280 and opens and closes the
// named file: Q3's FS_TouchFile_f.
void FS_TouchFile_f(X86Context& c) {
    Push(c, c.ecx);
    if (R32(0x934248u) != 0x2u) goto loc_002A247D;
    c.ecx = R32(0x92DF94u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(0x940280u, 0x1u);
    CallAt(c, 0x0029CDE0, 0x002A2469);
    c.eax = R32(c.esp + 0x10u);
    c.esp = c.esp + 0x10u;
    if (c.eax == 0) goto loc_002A247D;
    Push(c, c.eax);
    CallAt(c, 0x00297D70, 0x002A247A);
    c.esp = c.esp + 0x4u;
loc_002A247D:
    c.ecx = Pop(c);
    return Ret(c);
}

// Com_RunAndTimeServerPacket (002A2510): (from address in ESI; msg on the stack): SV_PacketEvent(msg in EAX, the
// 5-word address by value), Sys_Milliseconds before and after while com_speeds is set (results unused).
void Com_RunAndTimeServerPacket(X86Context& c) {
    c.eax = R32(0x9403E8u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx != 0) {
        CallAt(c, 0x002B1CA0, 0x002A2521);
    }
    c.edx = R32(c.esi);
    c.eax = R32(c.esi + 0x4u);
    c.esp = c.esp - 0x14u;
    c.ecx = c.esp;
    W32(c.ecx, c.edx);
    c.edx = R32(c.esi + 0x8u);
    W32(c.ecx + 0x4u, c.eax);
    c.eax = R32(c.esi + 0xCu);
    W32(c.ecx + 0x8u, c.edx);
    c.edx = R32(c.esi + 0x10u);
    W32(c.ecx + 0xCu, c.eax);
    c.eax = R32(c.esp + 0x18u);
    W32(c.ecx + 0x10u, c.edx);
    CallAt(c, 0x002C9DE0, 0x002A254B);
    c.eax = R32(0x9403E8u);
    c.ecx = R32(c.eax + 0x20u);
    c.esp = c.esp + 0x14u;
    if (c.ecx != 0) {
        return Jump(c, 0x002B1CA0);
    }
    return Ret(c);
}

// Com_Quit_f (002A6DC0): Q3's Com_Quit_f without Sys_Quit (unless 0x00947b08): CL/SV/Com/FS shutdown.
void Com_Quit_f(X86Context& c) {
    c.ecx = R32(0x947B08u);
    c.eax = 0u;
    if (c.ecx == c.eax) {
        W32(0x93FC28u, R32(0x93FC28u) + 1u);
        if (R32(0x93FC28u) == 0) {
            W32(0x93FC28u, 0x1u);
        }
        W32(0x95F510u, c.eax);
        W32(0x95F4ECu, c.eax);
        CallAt(c, 0x002F08E0, 0x002A6DED);
        CallAt(c, 0x002D86B0, 0x002A6DF2);
        CallAt(c, 0x0029C5B0, 0x002A6DF7);
        Push(c, 0x1u);
        CallAt(c, 0x0029A5C0, 0x002A6DFE);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// G_EntHasLiveDObj (002A7FF0): (entity in EAX): whether its DObj (+0x22c) is live (+0x9c bit 0 clear).
void G_EntHasLiveDObj(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax == 0) goto loc_002A8009;
    if ((uint32_t(R8(c.eax + 0x9Cu)) & 0x1u) != 0) goto loc_002A8009;
    SetLow8(c.eax, 0x1u);
    c.eax = (c.eax & 0xFF);
    return Ret(c);
loc_002A8009:
    SetLow8(c.eax, 0u);
    c.eax = (c.eax & 0xFF);
    return Ret(c);
}

// SV_GameSystemCalls (002A8750): __break 1 "Bad game system trap" with the trap number; -1.
void SV_GameSystemCalls(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.eax);
    Push(c, c.ecx);
    Push(c, 0x832DF8u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002A8763);
    c.esp = c.esp + 0xCu;
    c.eax = c.eax | 0xFFFFFFFFu;
    return Ret(c);
}

// Cmd_Invert_f (002A8840): invert, 0x002c5130 loadgame_continue, 0x002a8880 stringUsage, 0x002af760 frontend.
void Cmd_Invert_f(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x929C0Cu);
    ua = c.eax;
    W8(0x8DCE71u, uint8_t(0x1u));
    if (ua == 0) goto loc_002A886B;
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_002A886B;
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB34u);
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);
loc_002A886B:
    return Ret(c);
}

// nglVertexWriter_ClearSlot (002A8CF0)
void nglVertexWriter_ClearSlot(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    W32(c.ecx + c.eax * 4 + 0x4u, 0x0u);
    return Ret(c, 0x4);
}

// Com_PrintfStub (002A9BE0): formats into a 32000-byte local (_vsprintf) and drops it (a disabled print).
void Com_PrintfStub(X86Context& c) {
    c.eax = 0x7D00u;
    CallAt(c, 0x001F0FB0, 0x002A9BEA);
    c.ecx = R32(c.esp + 0x7D04u);
    c.eax = c.esp + 0x7D08u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    CallAt(c, 0x001EEA95, 0x002A9C04);
    c.esp = c.esp + 0x7D0Cu;
    return Ret(c);
}

// Com_ParseError (002A9C10): (was FUN_002a9c10): __break 1 "File %s, line %i: %s" with the parse info at
// 0x008d4ca0.
void Com_ParseError(X86Context& c) {
    c.eax = 0x7D00u;
    CallAt(c, 0x001F0FB0, 0x002A9C1A);
    c.ecx = R32(c.esp + 0x7D04u);
    c.eax = c.esp + 0x7D08u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    CallAt(c, 0x001EEA95, 0x002A9C34);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    c.eax = R32(0x8D4CA0u);
    c.ecx = R32(c.eax + 0x80u);
    Push(c, c.ecx);
    c.eax = c.eax + 0x9Cu;
    Push(c, c.eax);
    Push(c, 0x8338B0u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002A9C57);
    c.esp = c.esp + 0x7D20u;
    return Ret(c);
}

// Actor_GetAllowedStanceMask (002A9F90): (ECX node): the stances the node allows (bits 1 stand, 2 crouch, 4 prone)
// from its disallow flags (+0x46: 4 stand, 2 crouch, 1 prone).
void Actor_GetAllowedStanceMask(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x46u)));
    ua = (c.ecx & 0xFF); ub = 0x4u;
    c.eax = 0x7u;
    if ((ua & ub) != 0) {
        c.eax = 0x6u;
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {
        c.eax = c.eax & 0xFFFFFFFDu;
    }
    if (((c.ecx & 0xFF) & 0x1u) != 0) {
        c.eax = c.eax & 0xFFFFFFFBu;
    }
    return Ret(c);
}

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

// ProneBlend_Update (002AD810): (blend in EDX, time in ESI): 0 without a running blend (+4) or with +0 set, or
// when a blend out has ended (start cleared); else 1 (an ended blend in clears its duration).
void ProneBlend_Update(X86Context& c) {
    c.eax = R32(c.edx + 0x4u);
    if (c.eax == 0) goto loc_002AD832;
    if (R32(c.edx) != 0x0u) goto loc_002AD832;
    c.ecx = R32(c.edx + 0x8u);
    if (c.ecx == 0) goto loc_002AD842;
    if (int32_t(c.ecx) >= 0) goto loc_002AD835;
    c.eax = c.eax - c.ecx;
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002AD842;
    W32(c.edx + 0x4u, 0x0u);
loc_002AD832:
    c.eax = 0u;
    return Ret(c);
loc_002AD835:
    c.ecx = c.ecx + c.eax;
    if (int32_t(c.ecx) >= int32_t(c.esi)) goto loc_002AD842;
    W32(c.edx + 0x8u, 0x0u);
loc_002AD842:
    c.eax = 0x1u;
    return Ret(c);
}

// EntNotifyCallbacks_Init (002ADFE0): (EAX = table): zeroes the 0x3c-byte entity notify-callback table; returns
// it.
void EntNotifyCallbacks_Init(X86Context& c) {
    c.edx = 0u;
    W32(c.eax, c.edx);
    W32(c.eax + 0x4u, c.edx);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    c.ecx = c.eax + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.eax + 0x38u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x14u, c.edx);
    W32(c.eax + 0x1Cu, c.edx);
    W32(c.eax + 0x24u, c.edx);
    W32(c.eax + 0x2Cu, c.edx);
    W32(c.eax + 0x34u, c.edx);
    return Ret(c);
}

// Spg_GetRandomVariant (002AE1B0): (the callback SpgManager_Construct stores at 0x00909940): the first string of
// Spg_FindRandomVariant(rm_spg, key).
void Spg_GetRandomVariant(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.edx = R32(0x95F564u);
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    Push(c, c.eax);
    c.ebx = c.esp + 0x8u;
    CallAt(c, 0x002AE080, 0x002AE1C8);
    c.eax = R32(c.esp + 0x4u);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_EntityInValidCell (002AE8F0): (stdcall entity): whether the entity's cell is valid (always without cell data).
void G_EntityInValidCell(X86Context& c) {
    c.eax = R32(0x95BF0Cu);
    if (c.eax != 0) {
        SetLow8(c.eax, 0x1u);
        return Ret(c, 0x4);
    }
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + 0x458u);
    if (int32_t(c.eax) >= 0) {
        c.ecx = R32(0x95F6B8u);
        if (c.eax >= R32(c.ecx + 0x18u)) {
            c.eax = 0u;
        }
        c.edx = c.eax + c.eax * 4;
        c.eax = R32(c.ecx + 0x1Cu);
        c.edx = c.edx << 4u;
        c.ecx = R32(c.edx + c.eax * 1 + 0x3Cu);
        SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);
        return Ret(c, 0x4);
    }
    SetLow8(c.eax, 0u);
    return Ret(c, 0x4);
}

// Cmd_Frontend_f (002AF760)
void Cmd_Frontend_f(X86Context& c) {
    if (R32(0x934248u) <= 0x1u) goto loc_002AF77A;
    c.eax = R32(0x92DF94u);
    if (uint32_t(R8(c.eax)) != 0x31u) goto loc_002AF77A;
    W8(0x95F914u, uint8_t(0x0u));
loc_002AF77A:
    return Ret(c);
}

// Cmd_Cg_f (002AFB90)
void Cmd_Cg_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);
    c.ecx = 0x1u;
    ua = c.eax; ub = c.ecx;
    c.eax = R32(0x95F4FCu);
    if (int32_t(ua) > int32_t(ub)) {
        W32(c.eax + 0x4u, R32(c.eax + 0x4u) | c.ecx);
        return Ret(c);
    }
    c.edx = R32(c.eax + 0x4u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x4u);
    c.edx = ~c.edx;
    c.edx = c.edx ^ c.esi;
    c.edx = c.edx & c.ecx;
    c.ecx = c.esi;
    c.ecx = c.ecx ^ c.edx;
    W32(c.eax + 0x4u, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// Cmd_RenderEnts_f (002AFC90)
void Cmd_RenderEnts_f(X86Context& c) {
    c.eax = R32(0x95F4F8u);
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1A4u)));
    SetLow8(c.ecx, ((c.ecx & 0xFF) == 0) ? 1u : 0u);
    W8(c.eax + 0x1A4u, uint8_t((c.ecx & 0xFF)));
    return Ret(c);
}

// ResourceManager_OnZoneRemoved (002B1170): (ResourceManager vtable slot 1): +0x194 cleared when zone is the
// stream system's (0x0095f638) +0x34.
void ResourceManager_OnZoneRemoved(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.edx = R32(c.eax + 0x34u);
    if (c.edx == R32(c.esp + 0x4u)) {
        W32(c.ecx + 0x194u, 0x0u);
    }
    return Ret(c, 0x4);
}

// PathNode_IsUnclaimedFor (002B1210): (EAX node, ECX sentient): 1 when the sentient holds the claim (+4) or both
// the team's claim time (+8 + team * 4, team = sentient +4) and +8 have passed (level_time), else 0.
void PathNode_IsUnclaimedFor(X86Context& c) {
    if (R32(c.eax + 0x4u) == c.ecx) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.edx = R32(c.ecx + 0x4u);
    c.ecx = R32(0x98540Cu);
    Push(c, c.esi);
    if (int32_t(c.ecx) <= int32_t(R32(c.eax + c.edx * 4 + 0x8u))) {
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.esi = R32(c.eax + 0x8u);
    c.edx = 0u;
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);
    c.esi = Pop(c);
    c.eax = c.edx;
    return Ret(c);
}

// CL_ScaledMilliseconds (002B3250): refimport: Sys_Milliseconds() scaled by the cvar at 0x0093fce4 (CALL in its
// first 5 bytes).
void CL_ScaledMilliseconds(X86Context& c) {
    CallAt(c, 0x002B1CA0, 0x002B3255);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.eax = R32(0x93FCE4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x1Cu);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    return Ret(c);
}

// GScr_ClearEntFlag4000000 (002B74C0): clears flag 0x4000000 of the handle's entity's +0x2a4.
void GScr_ClearEntFlag4000000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002B74F5;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002B74F5;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_002B74F5;
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFBFFFFFFu);
loc_002B74F5:
    return Ret(c);
}

// G_EntGetTagIndex (002B8420): (EAX entity, ESI tag name): DObj_GetTagIndex on the entity's DObj (+0x22c), -1
// without one.
void G_EntGetTagIndex(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax != 0) {
        return Jump(c, 0x0023AEA0);
    }
    c.eax = c.eax | 0xFFFFFFFFu;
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

// BG_ParseWeaponFile (002BC7D0): (the "WEAPONFILE" asset callback: name, info map): a new weapon def
// (BG_AllocWeaponDef at the next index 0x0095f4d4) named and hashed, its 0x10a fields parsed (custom types up to
// 0xf: 0x002ad160, callback
void BG_ParseWeaponFile(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    c.ebx = R32(0x95F4D4u);
    Push(c, c.esi);
    c.ebx = c.ebx + 1u;
    Push(c, 0x10Au);
    Push(c, 0x8D2440u);
    W32(0x95F4D4u, c.ebx);
    CallAt(c, 0x002B5DF0, 0x002BC7EE);
    c.edx = R32(c.esp + 0x14u);
    c.esi = c.eax;
    SetLow8(c.eax, uint32_t(R8(c.edx)));
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) {
        W32(c.esi + 0x8u, 0x95F4DDu);
        goto loc_002BC809;
    }
    W32(c.esi + 0x8u, c.edx);
loc_002BC809:
    CallAt(c, 0x00292FE0, 0x002BC80E);
    Push(c, 0x2B5E80u);
    Push(c, 0x2AD160u);
    W32(c.esi + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x18u);
    Push(c, 0xFu);
    Push(c, c.eax);
    Push(c, 0x10Au);
    Push(c, c.esi);
    c.edx = 0x8D2440u;
    CallAt(c, 0x002B8DC0, 0x002BC832);
    c.esp = c.esp + 0x18u;
    ua = c.eax;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    if (ua == 0) {
        c.eax = R32(0x95F4D4u);
        c.ecx = R32(0x95F4D8u);
        W32(c.ecx + c.eax * 4, 0x0u);
        c.eax = c.eax - 1u;
        W32(0x95F4D4u, c.eax);
    }
    return Ret(c);
}

// G_AnimNote_CreateScript (002BEB20): (gap function, 11-11): the anim notes' script factory (kind, name, blend
// pair): a new 0xd4-byte AnimScript_Construct, or null.
void G_AnimNote_CreateScript(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0xD4u);
    Push(c, 0x10u);
    CallAt(c, 0x00042C50, 0x002BEB2D);
    c.ebx = c.eax;
    c.esp = c.esp + 0x8u;
    if (c.ebx != 0) {
        c.eax = R32(c.esp + 0x10u);
        c.ecx = R32(c.eax + 0x4u);
        LoadSS(c, 0, R32(c.eax));
        c.eax = R32(c.esp + 0x8u);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x10u);
        CallAt(c, 0x0001DC10, 0x002BEB4F);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// SV_MapRestartComp_f (002C0100)
void SV_MapRestartComp_f(X86Context& c) {
    Push(c, 0x8DD1D8u);
    CallAt(c, 0x002FC2A0, 0x002C010A);
    W8(0x95F508u, uint8_t(0x1u));
    return Ret(c);
}

// SV_AllocServerStatic (002C4ED0): the 0xec0-byte server static (0x00927e8c; __break 0 when already up or out of
// memory), 0x540 at
void SV_AllocServerStatic(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x927E84u);
    if (c.eax != 0) {
        Push(c, 0x832CF0u);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x002C4EE5);
        c.esp = c.esp + 0x8u;
    }
    Push(c, c.esi);
    Push(c, 0xEC0u);
    CallAt(c, 0x00042C10, 0x002C4EF3);
    Push(c, 0xEC0u);
    c.esi = c.eax;
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002971A0, 0x002C4F02);
    c.esp = c.esp + 0x10u;
    W32(0x927E8Cu, c.esi);
    ua = c.esi;
    c.esi = Pop(c);
    if (ua == 0) {
        Push(c, 0x832CC4u);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x002C4F1C);
        c.esp = c.esp + 0x8u;
    }
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x832CB8u);
    W32(0x927E90u, 0x540u);
    W32(0x927E84u, 0x1u);
    CallAt(c, 0x0029C030, 0x002C4F44);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Loc_FindScopedEntryValue (002C52E0): (name in EAX, prefix in ECX): Loc_FindEntryValue of "prefix_name".
void Loc_FindScopedEntryValue(X86Context& c) {
    c.esp = c.esp - 0x100u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, 0x82D7D0u);
    Push(c, c.edx);
    CallAt(c, 0x001EE901, 0x002C52F7);
    c.edx = c.esp + 0x10u;
    CallAt(c, 0x002C5260, 0x002C5300);
    c.esp = c.esp + 0x110u;
    return Ret(c);
}

// Loc_FindScopedStringEntry (002C53D0): (name in EAX, prefix in ECX): Loc_FindStringEntry of "prefix_name".
void Loc_FindScopedStringEntry(X86Context& c) {
    c.esp = c.esp - 0x100u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, 0x82D7D0u);
    Push(c, c.edx);
    CallAt(c, 0x001EE901, 0x002C53E7);
    c.eax = R32(c.esp + 0x114u);
    Push(c, c.eax);
    c.edx = c.esp + 0x14u;
    CallAt(c, 0x002C5310, 0x002C53F8);
    c.esp = c.esp + 0x114u;
    return Ret(c);
}

// FS_LoadFile (002CA590): (path in ECX, optional length out in ESI): FS_ReadFile's buffer, null when the file is
// empty or missing (*length = 0 then).
void FS_LoadFile(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.esi != 0) {
        W32(c.esi, c.edi);
    }
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002A1FD0, 0x002CA5A5);
    c.ecx = c.eax;
    c.esp = c.esp + 0x8u;
    if (int32_t(c.ecx) > 0) {
        ua = c.esi;
        c.eax = R32(c.esp + 0x4u);
        if (ua == 0) goto loc_002CA5BD;
        W32(c.esi, c.ecx);
        c.edi = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.eax = c.edi;
loc_002CA5BD:
    c.edi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Loc_ResetGlobalStringFile (002CA5C0): / 0x002ca5d0 (two identical copies): Loc_ResetStringFileState(0x0095fe70,
// 0).
void Loc_ResetGlobalStringFile(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    c.ebx = 0x95FE70u;
    CallAt(c, 0x002C5AC0, 0x002CA5CD);
    c.ebx = Pop(c);
    return Ret(c);
}

// Loc_ResetGlobalStringFile_2 (002CA5D0)
void Loc_ResetGlobalStringFile_2(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    c.ebx = 0x95FE70u;
    CallAt(c, 0x002C5AC0, 0x002CA5DD);
    c.ebx = Pop(c);
    return Ret(c);
}

// Loc_ClearStrings (002CA5E0): empties the localized-string map (0x0095fee8) and the two current-file strings.
void Loc_ClearStrings(X86Context& c) {
    c.eax = R32(0x95FEECu);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.ecx);
    c.ecx = 0x95FEE8u;
    CallAt(c, 0x000200D0, 0x002CA5F3);
    c.eax = R32(0x95FEECu);
    W32(c.eax + 0x4u, c.eax);
    c.eax = R32(0x95FEECu);
    W32(0x95FEF0u, 0x0u);
    W32(c.eax, c.eax);
    c.eax = R32(0x95FEECu);
    Push(c, 0x0u);
    W32(c.eax + 0x8u, c.eax);
    Push(c, 0x82DFEBu);
    c.ecx = 0x95FE74u;
    W32(0x95FE70u, 0x0u);
    CallAt(c, 0x00015920, 0x002CA62F);
    Push(c, 0x0u);
    Push(c, 0x82DFEBu);
    c.ecx = 0x95FE90u;
    CallAt(c, 0x00015920, 0x002CA640);
    return Ret(c);
}

// Loc_FindGlobalFlagBit (002CA650): (name in EDX): Loc_FindFlagBit in the string file state 0x0095fe70.
void Loc_FindGlobalFlagBit(X86Context& c) {
    Push(c, 0x95FE70u);
    CallAt(c, 0x002C5700, 0x002CA65A);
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

// SV_MapRestartInternal_f (002CFC20): "map_restart_internal": checkpoint "0" (forced), 0x0095f678/0x0095f679
// cleared, the game's checkpoint (0x0095f4e0) cleared (G_ClearCheckpoint), 0x002fc2a0(0x008dd1d8), restart flag
// 0x0095f508 = 1.
void SV_MapRestartInternal_f(X86Context& c) {
    Push(c, c.edi);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, 0x8353B8u);
    W8(0x95F678u, uint8_t(0x0u));
    W8(0x95F679u, uint8_t(0x0u));
    CallAt(c, 0x0029C030, 0x002CFC40);
    c.edi = R32(0x95F4E0u);
    c.esp = c.esp + 0xCu;
    W8(c.edi, uint8_t(0x0u));
    CallAt(c, 0x002CDBC0, 0x002CFC51);
    Push(c, 0x8DD1D8u);
    CallAt(c, 0x002FC2A0, 0x002CFC5B);
    W8(0x95F508u, uint8_t(0x1u));
    c.edi = Pop(c);
    return Ret(c);
}

// Loc_ListStringFiles (002CFC70): (list std::string in ESI): the ".str" files under `dir` ("dir/file;" each,
// Loc_LoadStringDir_r); their count (0x00929cd8).
void Loc_ListStringFiles(X86Context& c) {
    Push(c, 0x0u);
    Push(c, 0x82DFEBu);
    c.ecx = c.esi;
    W32(0x929CD8u, 0x0u);
    CallAt(c, 0x00015920, 0x002CFC88);
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.esi);
    Push(c, c.eax);
    Push(c, 0x833200u);
    CallAt(c, 0x002CA430, 0x002CFC98);
    c.eax = R32(0x929CD8u);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// BG_PlayerInTrajectoryBox (002D6710): (time in EAX, entity in ECX, origin in ESI): 1 when the origin is in the
// box at the entity's trajectory position.
void BG_PlayerInTrajectoryBox(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.edi);
    c.edi = c.ecx;
    c.edi = c.edi + 0x14u;
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x002D62C0, 0x002D6728);
    LoadSS(c, 0, R32(c.esi));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);
    LoadSS(c, 2, R32(0x83F01Cu));
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002D678C;
    LoadSS(c, 1, R32(0x83F018u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002D678C;
    LoadSS(c, 0, R32(c.esi + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002D678C;
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002D678C;
    LoadSS(c, 0, R32(c.esi + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);
    if (c.xmm[0].f[0] > F(0x83EB00u)) goto loc_002D678C;
    LoadSS(c, 1, R32(0x83F014u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002D678C;
    c.eax = 0x1u;
    c.edi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_002D678C:
    c.eax = 0u;
    c.edi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_DObjGetSkeletonBoneMatrixPtr (002DE3E0): TODO.
void G_DObjGetSkeletonBoneMatrixPtr(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x002D7210, 0x002DE3E8);
    c.eax = R32(c.edi + 0x22Cu);
    c.ecx = R32(c.eax + 0x20u);
    ua = c.ecx;
    c.edi = Pop(c);
    if (ua == 0) {
        c.eax = R32(c.esp + 0x4u);
        c.eax = c.eax << 6u;
        c.eax = c.eax + c.ecx;
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.eax + 0x60u));
    c.eax = c.eax << 6u;
    c.ecx = c.eax + c.ecx * 1 + 0x30u;
    c.eax = R32(c.esp + 0x4u);
    c.eax = c.eax << 6u;
    c.eax = c.eax + c.ecx;
    return Ret(c);
}

// G_DObjTryGetTagMatrix (002E6420): (entity in EDI, tag name hash in ESI; out on the stack): the tag's world
// matrix when the DObj has it.
void G_DObjTryGetTagMatrix(X86Context& c) {
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) {
        CallAt(c, 0x0023AEA0, 0x002E642F);
        if (int32_t(c.eax) >= 0) goto loc_002E6436;
    }
    c.eax = 0u;
    return Ret(c);
loc_002E6436:
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x002E3780, 0x002E6442);
    c.esp = c.esp + 0xCu;
    c.eax = 0x1u;
    return Ret(c);
}

// Think_ScriptLinked (002E74F0): think for script-linked entities: next think level_time + 1, G_GeneralLink while
// linked.
void Think_ScriptLinked(X86Context& c) {
    c.eax = R32(0x98540Cu);
    c.ecx = c.eax + 0x1u;
    c.eax = R32(c.esp + 0x4u);
    W32(c.eax + 0x328u, c.ecx);
    c.ecx = R32(c.eax + 0x3CCu);
    if (c.ecx != 0) {
        return Jump(c, 0x002E6490);
    }
    return Ret(c);
}

// G_FreeEntityDObj (002E8B40): DObj_Free of the entity's DObj; with free_model (low byte) also the ragdoll, the
// model memory (G_FreeXModel) and the entity-list slot.
void G_FreeEntityDObj(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x22Cu);
    if (c.edi == 0) goto loc_002E8BA7;
    Push(c, 0x0u);
    CallAt(c, 0x00240CE0, 0x002E8B57);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));
    c.esp = c.esp + 0x4u;
    if ((c.eax & 0xFF) == 0) goto loc_002E8BA7;
    Push(c, c.esi);
    c.esi = R32(c.ebp + 0x238u);
    if (c.esi != 0) {
        CallAt(c, 0x002348E0, 0x002E8B72);
        W32(c.ebp + 0x238u, 0x0u);
    }
    c.edi = R32(c.ebp + 0x22Cu);
    c.esi = R32(c.ebp + 0x220u);
    CallAt(c, 0x000231B0, 0x002E8B8D);
    W32(c.ebp + 0x22Cu, 0x0u);
    c.ebp = R32(c.ebp + 0x224u);
    Push(c, c.ebp);
    CallAt(c, 0x0024CAB0, 0x002E8BA3);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
loc_002E8BA7:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}

// PathNode_FindNearestNoPlanes (002EABB0): TODO.
void PathNode_FindNearestNoPlanes(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x18u);
    Push(c, c.edx);
    CallAt(c, 0x002EA820, 0x002EABCA);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Stream_LoadScn (002EE680): (load handler): with scn_zoneScenes (0x0095f4f8).
void Stream_LoadScn(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ebx);
    c.ebx = R32(0x95F4F8u);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x18u);
    CallAt(c, 0x002EE600, 0x002EE695);
    c.edi = Pop(c);
    c.ebx = Pop(c);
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

// SV_InitGameProgs (002F2D30): Q3's SV_InitGameProgs - VM_Create("game", SV_GameSystemCalls) into gvm (__break 0
// when null), no saved game buffer, VM_Call(0, Com_Milliseconds(), 0, savegame, sv +0), the client's +0x164
// cleared.
void SV_InitGameProgs(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0x2A8750u);
    Push(c, 0x832DF0u);
    CallAt(c, 0x002F2B80, 0x002F2D3F);
    c.esp = c.esp + 0x8u;
    ua = c.eax;
    W32(0x95F50Cu, c.eax);
    if (ua == 0) {
        Push(c, 0x832DD4u);
        Push(c, c.eax);
        CallAt(c, 0x002938F0, 0x002F2D56);
        c.esp = c.esp + 0x8u;
    }
    c.eax = R32(0x964CD0u);
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, 0x0u);
    W32(0x965CE4u, 0x0u);
    W32(0x965CE0u, 0x0u);
    CallAt(c, 0x0029C6B0, 0x002F2D7F);
    c.edx = R32(0x95F50Cu);
    Push(c, c.eax);
    Push(c, 0x0u);
    CallAt(c, 0x002A84E0, 0x002F2D8D);
    c.edx = R32(0x927E8Cu);
    c.esp = c.esp + 0x14u;
    W32(c.edx + 0x164u, 0x0u);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A1FB0) { decomp::FS_ListFiles(ctx); }
DECOMP_FUNC(002A2440) { decomp::FS_TouchFile_f(ctx); }
DECOMP_FUNC(002A2510) { decomp::Com_RunAndTimeServerPacket(ctx); }
DECOMP_FUNC(002A6DC0) { decomp::Com_Quit_f(ctx); }
DECOMP_FUNC(002A7FF0) { decomp::G_EntHasLiveDObj(ctx); }
DECOMP_FUNC(002A8750) { decomp::SV_GameSystemCalls(ctx); }
DECOMP_FUNC(002A8840) { decomp::Cmd_Invert_f(ctx); }
DECOMP_FUNC(002A8CF0) { decomp::nglVertexWriter_ClearSlot(ctx); }
DECOMP_FUNC(002A9BE0) { decomp::Com_PrintfStub(ctx); }
DECOMP_FUNC(002A9C10) { decomp::Com_ParseError(ctx); }
DECOMP_FUNC(002A9F90) { decomp::Actor_GetAllowedStanceMask(ctx); }
DECOMP_FUNC(002ABE60) { decomp::CL_AnalogStickLeanUp_f(ctx); }
DECOMP_FUNC(002ABE70) { decomp::CL_AnalogStickLeanDown_f(ctx); }
DECOMP_FUNC(002AD810) { decomp::ProneBlend_Update(ctx); }
DECOMP_FUNC(002ADFE0) { decomp::EntNotifyCallbacks_Init(ctx); }
DECOMP_FUNC(002AE1B0) { decomp::Spg_GetRandomVariant(ctx); }
DECOMP_FUNC(002AE8F0) { decomp::G_EntityInValidCell(ctx); }
DECOMP_FUNC(002AF760) { decomp::Cmd_Frontend_f(ctx); }
DECOMP_FUNC(002AFB90) { decomp::Cmd_Cg_f(ctx); }
DECOMP_FUNC(002AFC90) { decomp::Cmd_RenderEnts_f(ctx); }
DECOMP_FUNC(002B1170) { decomp::ResourceManager_OnZoneRemoved(ctx); }
DECOMP_FUNC(002B1210) { decomp::PathNode_IsUnclaimedFor(ctx); }
DECOMP_FUNC(002B3250) { decomp::CL_ScaledMilliseconds(ctx); }
DECOMP_FUNC(002B74C0) { decomp::GScr_ClearEntFlag4000000(ctx); }
DECOMP_FUNC(002B8420) { decomp::G_EntGetTagIndex(ctx); }
DECOMP_FUNC(002BB820) { decomp::CL_ActivateReloadUp_f(ctx); }
DECOMP_FUNC(002BB840) { decomp::CL_ActivateReloadDown_f(ctx); }
DECOMP_FUNC(002BB870) { decomp::CL_ActivateMeleeUp_f(ctx); }
DECOMP_FUNC(002BB890) { decomp::CL_ActivateMeleeDown_f(ctx); }
DECOMP_FUNC(002BB8C0) { decomp::CL_ActivateMoveUpUp_f(ctx); }
DECOMP_FUNC(002BC7D0) { decomp::BG_ParseWeaponFile(ctx); }
DECOMP_FUNC(002BEB20) { decomp::G_AnimNote_CreateScript(ctx); }
DECOMP_FUNC(002C0100) { decomp::SV_MapRestartComp_f(ctx); }
DECOMP_FUNC(002C4ED0) { decomp::SV_AllocServerStatic(ctx); }
DECOMP_FUNC(002C52E0) { decomp::Loc_FindScopedEntryValue(ctx); }
DECOMP_FUNC(002C53D0) { decomp::Loc_FindScopedStringEntry(ctx); }
DECOMP_FUNC(002CA590) { decomp::FS_LoadFile(ctx); }
DECOMP_FUNC(002CA5C0) { decomp::Loc_ResetGlobalStringFile(ctx); }
DECOMP_FUNC(002CA5D0) { decomp::Loc_ResetGlobalStringFile_2(ctx); }
DECOMP_FUNC(002CA5E0) { decomp::Loc_ClearStrings(ctx); }
DECOMP_FUNC(002CA650) { decomp::Loc_FindGlobalFlagBit(ctx); }
DECOMP_FUNC(002CD4D0) { decomp::CL_ActivateMoveUpDown_f(ctx); }
DECOMP_FUNC(002CD500) { decomp::IN_GrenadeAttackUp(ctx); }
DECOMP_FUNC(002CFC20) { decomp::SV_MapRestartInternal_f(ctx); }
DECOMP_FUNC(002CFC70) { decomp::Loc_ListStringFiles(ctx); }
DECOMP_FUNC(002D6710) { decomp::BG_PlayerInTrajectoryBox(ctx); }
DECOMP_FUNC(002DE3E0) { decomp::G_DObjGetSkeletonBoneMatrixPtr(ctx); }
DECOMP_FUNC(002E6420) { decomp::G_DObjTryGetTagMatrix(ctx); }
DECOMP_FUNC(002E74F0) { decomp::Think_ScriptLinked(ctx); }
DECOMP_FUNC(002E8B40) { decomp::G_FreeEntityDObj(ctx); }
DECOMP_FUNC(002EABB0) { decomp::PathNode_FindNearestNoPlanes(ctx); }
DECOMP_FUNC(002EE680) { decomp::Stream_LoadScn(ctx); }
DECOMP_FUNC(002F2B00) { decomp::CL_UpdateLoadingProgress(ctx); }
DECOMP_FUNC(002F2D30) { decomp::SV_InitGameProgs(ctx); }
