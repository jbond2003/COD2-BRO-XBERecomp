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
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// StringMap_LookupInto (00202990): a string map lookup (0x2BF80) of the argument's key in the table past ecx+6; the
// found word stored at esi, which is returned (ret 8) (in: ECX, ESI)
void StringMap_LookupInto(X86Context& c) {
    Push(c, c.ecx);
    Push(c, 0x0u);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    c.ecx = c.ecx + 0x6u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    Push(c, c.eax);
    CallAt(c, 0x0002BF80, 0x002029B4);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.esi, c.ecx);
    c.eax = c.esi;
    c.ecx = Pop(c);
    return Ret(c, 0x8);
}

// Actor_EntNodeClaimRevoked (002029C0): an entity's actor (+0x240 of its first word) told its node claim was revoked
// (Actor_NodeClaimRevoked) (in: EAX)
void Actor_EntNodeClaimRevoked(X86Context& c) {
    c.ecx = R32(c.eax);
    c.eax = R32(c.ecx + 0x240u);
    CallAt(c, 0x002027D0, 0x002029CD);
    return Ret(c, 0x4);
}

// Actor_Exposed_FinishUnless9 (00202B50): the exposed state's finish, unless the next state (edx) is 9 (in: EDX)
void Actor_Exposed_FinishUnless9(X86Context& c) {
    if (c.edx != 0x9u) {
        return Jump(c, 0x00201300);
    }
    return Ret(c);
}

// Actor_ShotAtEvent (00204360): events 0x10 and 0x11 (edx) passed on as Actor_ShotAt with quiet set or clear; others
// ignored (ret 0x10) (in: EDX)
void Actor_ShotAtEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.edx; ub = 0x10u;
    c.edx = c.edx - 0x10u;
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    if (ua != ub) {
        c.edx = c.edx - 1u;
        if (c.edx != 0) goto loc_00204381;
        Push(c, 0x1u);
        Push(c, c.esi);
        CallAt(c, 0x00203780, 0x00204375);
        c.edi = Pop(c);
        return Ret(c, 0x10);
    }
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x00203780, 0x00204381);
loc_00204381:
    c.edi = Pop(c);
    return Ret(c, 0x10);
}

// BadPlace_OnPathEvent (00205130): a type-1 record (ecx) linked into the world tree (0x2D0DB0); then bad place
// crossing paths cleared when esi is positive (in: ECX, ESI)
void BadPlace_OnPathEvent(X86Context& c) {
    c.eax = uint32_t(R8(c.ecx + 0x8u));
    c.eax = c.eax - 1u;
    if (c.eax == 0) {
        c.eax = uint32_t(R8(c.ecx + 0x9u));
        Push(c, c.esi);
        Push(c, c.eax);
        c.ecx = c.ecx + 0xCu;
        Push(c, c.ecx);
        c.ecx = R32(0x95F4F4u);
        Push(c, c.ecx);
        CallAt(c, 0x002D0DB0, 0x0020514D);
    }
    if (int32_t(c.esi) > 0) {
        return Jump(c, 0x00201E00);
    }
    return Ret(c);
}

// Actor_GetRootAnimDelta (00205A60): the actor's DObj (+0x22C of the entity's first word) root animation delta
// (DObj_GetRootAnimDelta) (in: EAX)
void Actor_GetRootAnimDelta(X86Context& c) {
    c.ecx = R32(c.eax);
    c.eax = R32(c.ecx + 0x22Cu);
    return Jump(c, 0x002D7E30);
}

// Actor_AdvanceAnimTime (00205BC0): the actor's DObj animation tree advanced by the frame time (level time 0x8DDA9C
// in ms times 0.001) (in: EAX)
void Actor_AdvanceAnimTime(X86Context& c) {
    c.eax = R32(c.eax);
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax != 0) {
        c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
        Push(c, c.esi);
        Push(c, 0x0u);
        Push(c, c.ecx);
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, c.eax);
        c.esi = 0u;
        CallAt(c, 0x002D7F20, 0x00205BED);
        c.esp = c.esp + 0xCu;
        c.esi = Pop(c);
    }
    return Ret(c);
}

// Actor_ForgetEntity (00206330): an entity (edi) dropped from the actor's turret (leaving it) and its +0x1310 slot
// (in: EAX, EDI)
void Actor_ForgetEntity(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    if (R32(c.esi + 0x136Cu) == c.edi) {
        CallAt(c, 0x00205EF0, 0x00206340);
    }
    if (R32(c.esi + 0x1310u) == c.edi) {
        W32(c.esi + 0x1310u, 0x0u);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_PushBlockedAndUpdate (00209260): the counter at +0xDC raised and the entity's update (0x206DC0) run on its
// +0x3C object (in: EAX)
void Actor_PushBlockedAndUpdate(X86Context& c) {
    W32(c.eax + 0xDCu, R32(c.eax + 0xDCu) + 1u);
    c.eax = R32(c.eax + 0x4u);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x3Cu);
    CallAt(c, 0x00206DC0, 0x00209272);
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_ClearBlockedAndUpdate (00209280): the counter at +0xDC cleared and the entity's other update (0x2072D0) run
// on its +0x3C object (in: EAX)
void Actor_ClearBlockedAndUpdate(X86Context& c) {
    W32(c.eax + 0xDCu, 0x0u);
    c.eax = R32(c.eax + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    return Jump(c, 0x002072D0);
}

// Actor_DetachGrenade (0020C970): the actor's held grenade (+0x1310), when the actor owns it, attached to its tag
// and relinked if bit 0 of +0xD4 is set, then its owner cleared (in: ESI)
void Actor_DetachGrenade(X86Context& c) {
    c.eax = R32(c.esi + 0x1310u);
    if (c.eax == 0) goto loc_0020C9B1;
    c.ecx = R32(c.eax + 0x378u);
    if (c.ecx != R32(c.esi)) goto loc_0020C9B1;
    if ((uint32_t(R8(c.eax + 0xD4u)) & 0x1u) != 0) {
        Push(c, c.edi);
        c.edi = c.esi;
        CallAt(c, 0x00209070, 0x0020C995);
        c.edi = R32(c.esi + 0x1310u);
        CallAt(c, 0x002D7FE0, 0x0020C9A0);
        c.edi = Pop(c);
    }
    c.edx = R32(c.esi + 0x1310u);
    W32(c.edx + 0x378u, 0x0u);
loc_0020C9B1:
    return Ret(c);
}

// Actor_TrySetTurret (00210CE0): the turret (eax) taken as the actor's (+0x136C) when Actor_CanUseTurret allows it;
// 1 if taken, else 0 with the slot cleared (in: EAX, ESI)
void Actor_TrySetTurret(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    c.ecx = c.esi;
    CallAt(c, 0x0026C4D0, 0x00210CEA);
    if (c.eax == 0) {
        W32(c.esi + 0x136Cu, c.eax);
        c.edi = Pop(c);
        return Ret(c);
    }
    W32(c.esi + 0x136Cu, c.edi);
    c.eax = 0x1u;
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_PathTo82C (00211170): the path query 0x210D10 with no start and the goal at +0x82C (in: EAX)
void Actor_PathTo82C(X86Context& c) {
    c.ecx = R32(c.eax + 0x82Cu);
    Push(c, c.ecx);
    Push(c, 0x0u);
    CallAt(c, 0x00210D10, 0x0021117E);
    return Ret(c);
}

// Actor_PathFrom828To82C (00211180): the path query 0x210D10 from +0x828 to +0x82C (in: EAX)
void Actor_PathFrom828To82C(X86Context& c) {
    c.ecx = R32(c.eax + 0x82Cu);
    c.edx = R32(c.eax + 0x828u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00210D10, 0x00211193);
    return Ret(c);
}

// Actor_PathTo82CForEnt (00212170): the path query 0x210D10 with no start and the goal at +0x82C, ebx the entity's
// first word (in: EAX, ECX)
void Actor_PathTo82CForEnt(X86Context& c) {
    c.edx = R32(c.eax + 0x82Cu);
    Push(c, c.ebx);
    c.ebx = R32(c.ecx);
    Push(c, c.edx);
    Push(c, 0x0u);
    CallAt(c, 0x00210D10, 0x00212181);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_GetVisibility (002137E0): the actor's visibility of a point (Actor_UpdateVisibilityIfNeeded), 0.0 when the
// entity has no actor (ret 8) (in: EAX)
void Actor_GetVisibility(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x3Cu);
    if (c.edi == 0) {
        c.xmm[0] = X86Xmm{};
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c, 0x8);
    }
    c.edx = R32(c.esp + 0x10u);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00212060, 0x00213806);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x8);
}

// Actor_PathTo82CForSelf (00213810): the path query 0x210D10 with no start and the goal at +0x82C, ebx the actor's
// own first word (in: EAX)
void Actor_PathTo82CForSelf(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.ecx + 0x3Cu);
    c.ecx = R32(c.eax + 0x82Cu);
    Push(c, c.ebx);
    c.ebx = R32(c.edx);
    Push(c, c.ecx);
    Push(c, 0x0u);
    CallAt(c, 0x00210D10, 0x00213827);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_SetCurrentAndThink (0021AC50): the current actor (0x95F450) set, its +0x40 hook (0x218790) run when set,
// then on into 0x20A730 (in: EAX)
void Actor_SetCurrentAndThink(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x40u);
    ua = c.ecx;
    W32(0x95F450u, c.eax);
    if (ua != 0) {
        CallAt(c, 0x00218790, 0x0021AC61);
    }
    return Jump(c, 0x0020A730);
}

// Actor_UpdateAnimBlend (0021EA30): the actor's state time update (0x21DC80) and 0x21BE30 run, then the DObj
// animation weights blended by the frame time (0x8DDAA0) (in: ESI)
void Actor_UpdateAnimBlend(X86Context& c) {
    c.eax = R32(0x8DDA9Cu);
    Push(c, c.edi);
    c.edi = R32(c.esi);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x0021DC80, 0x0021EA3F);
    Push(c, c.esi);
    CallAt(c, 0x0021BE30, 0x0021EA45);
    c.edi = R32(c.edi + 0x22Cu);
    if (c.edi != 0) {
        LoadSS(c, 0, R32(0x8DDAA0u));
        CallAt(c, 0x002CF530, 0x0021EA5C);
    }
    c.edi = Pop(c);
    return Ret(c);
}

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
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
    c.eax = c.eax + c.ecx * 1 + 0x30u;
    return Ret(c);
}

// ReturnEcx (00221190): ecx returned in eax (through the stack)
void ReturnEcx(X86Context& c) {
    Push(c, c.ecx);
    c.eax = R32(c.esp);
    c.ecx = Pop(c);
    return Ret(c);
}

// Live_Call2931C0Ret1 (002226B0): 0x2931C0 run, then 1 returned
void Live_Call2931C0Ret1(X86Context& c) {
    CallAt(c, 0x002931C0, 0x002226B5);
    c.eax = 0x1u;
    return Ret(c);
}

// Sys_InitArchCvars (002244E0): the arch cvar set to "ps2" and sys_cpuid to 1.0, then on into IN_InitCvars
void Sys_InitArchCvars(X86Context& c) {
    Push(c, 0x1u);
    Push(c, 0x83CAB0u);
    Push(c, 0x83CAA8u);
    CallAt(c, 0x0029C030, 0x002244F1);
    Push(c, 0x3F800000u);
    Push(c, 0x83CA9Cu);
    CallAt(c, 0x0029FDD0, 0x00224500);
    c.esp = c.esp + 0x14u;
    return Jump(c, 0x002BE180);
}

// LiveTask_Destruct (00224910): the object's vtable (ecx) set to 0x83C788's, then on into the base destructor
// 0x2248B0 (in: ECX)
void LiveTask_Destruct(X86Context& c) {
    c.eax = c.ecx;
    W32(c.eax, 0x83C788u);
    return Jump(c, 0x002248B0);
}

// Vehicle_FreePhysObjects (00224E70): the vehicle's two physics objects (+0x34 and +0x30) freed (0xB56E0, 0xB5710)
// and their slots cleared (in: ESI) (in: ESI)
void Vehicle_FreePhysObjects(X86Context& c) {
    c.eax = R32(c.esi + 0x34u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000B56E0, 0x00224E7D);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x34u, 0x0u);
    }
    c.eax = R32(c.esi + 0x30u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000B5710, 0x00224E94);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x30u, 0x0u);
    }
    return Ret(c);
}

// Vehicle_SetDriveParams (00224EB0): a vehicle's drive settings (+0x4CC from xmm0, then +0x4D0, +0x4C4, +0x4C8,
// +0x4D4, +0x4D8, +0x4E0, +0x4E4, +0x500 from the stack), its 16-byte vector at +0x4F0 from ecx and its speeds
// cleared (ret 0x20) (in: EAX, XMM0, ECX)
void Vehicle_SetDriveParams(X86Context& c) {
    W32(c.eax + 0x4CCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.eax + 0x4D0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.eax + 0x4C4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.eax + 0x4C8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.eax + 0x4D4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.eax + 0x4D8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    W32(c.eax + 0x4E0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.eax + 0x4E4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    Push(c, c.esi);
    c.esi = R32(c.ecx);
    c.edx = c.eax + 0x4F0u;
    W32(c.edx, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    W32(c.edx + 0x4u, c.esi);
    c.esi = R32(c.ecx + 0x8u);
    W32(c.edx + 0x8u, c.esi);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.eax + 0x500u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.edx + 0xCu, c.ecx);
    W32(c.eax + 0x430u, c.xmm[0].u[0]);
    W32(c.eax + 0x434u, c.xmm[0].u[0]);
    W32(c.eax + 0x4DCu, c.xmm[0].u[0]);
    W32(c.eax + 0x504u, 0x0u);
    c.esi = Pop(c);
    return Ret(c, 0x20);
}

// Vehicle_GetScaledSpeed (00224FA0): the vehicle settings' +4 times +0x43C times 0.02, in xmm0 (in: EAX)
void Vehicle_GetScaledSpeed(X86Context& c) {
    c.ecx = R32(c.eax + 0x420u);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x43Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830670u);
    return Ret(c);
}

// PhysObj_ResetState (002250E0): the physics object (esi) reset (0xB3050), its flag byte +0x1D3C and its time
// +0x1D38 cleared (in: ESI)
void PhysObj_ResetState(X86Context& c) {
    c.ecx = c.esi;
    CallAt(c, 0x000B3050, 0x002250E7);
    c.xmm[0] = X86Xmm{};
    W8(c.esi + 0x1D3Cu, uint8_t(0x0u));
    W32(c.esi + 0x1D38u, c.xmm[0].u[0]);
    return Ret(c);
}

// Vehicle_ScaleSteerLimits (002257B0): +0x4E0 and +0x4E4 set to the settings' +8 and +0xC times xmm0 (in: EAX, XMM0)
void Vehicle_ScaleSteerLimits(X86Context& c) {
    c.ecx = R32(c.eax + 0x420u);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x4E0u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x4E4u, c.xmm[1].u[0]);
    return Ret(c);
}

// Vehicle_GetBodyPose (002257E0): the address 0xD0 into the body (+8) of the vehicle's +0x444 object (in: EAX)
void Vehicle_GetBodyPose(X86Context& c) {
    c.ecx = R32(c.eax + 0x444u);
    c.eax = R32(c.ecx + 0x8u);
    c.eax = c.eax + 0xD0u;
    return Ret(c);
}

// Vehicle_MarkDirtyAndUpdate (00225940): when bit 0 of +0x450 is set: bit 1 set too and on into 0x231710 (in: ECX)
void Vehicle_MarkDirtyAndUpdate(X86Context& c) {
    if ((uint32_t(R8(c.ecx + 0x450u)) & 0x1u) != 0) {
        W32(c.ecx + 0x450u, R32(c.ecx + 0x450u) | 0x2u);
        return Jump(c, 0x00231710);
    }
    return Ret(c);
}

// Phys_FreeEntity (00225BA0): the entity's physics removed (Phys_RemoveEntity on +0x440), then the record freed into
// the pool 0x8FD690 (0x2B1F0) (in: ESI)
void Phys_FreeEntity(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x440u);
    CallAt(c, 0x00225AE0, 0x00225BAC);
    c.eax = c.esi;
    c.ecx = 0x8FD690u;
    c.edi = Pop(c);
    return Jump(c, 0x0002B1F0);
}

// Quat_SetIdentity (00225C50): the identity quaternion (0x82E290) copied to eax (in: EAX)
void Quat_SetIdentity(X86Context& c) {
    c.edx = R32(0x82E290u);
    c.ecx = c.eax;
    W32(c.ecx, c.edx);
    c.edx = R32(0x82E294u);
    W32(c.ecx + 0x4u, c.edx);
    c.edx = R32(0x82E298u);
    W32(c.ecx + 0x8u, c.edx);
    c.edx = R32(0x82E29Cu);
    W32(c.ecx + 0xCu, c.edx);
    return Ret(c);
}

// PhysRagdoll_AllocNext (002266F0): the next of two ragdoll slots (0x8FE0B0, counter 0x8FE0C4) constructed and
// returned, 0 when both are used
void PhysRagdoll_AllocNext(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x8FE0C4u);
    if (int32_t(c.eax) >= int32_t(0x2u)) {
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, c.esi);
    c.esi = R32(c.eax * 4 + 0x8FE0B0u);
    c.eax = c.eax + 1u;
    ua = c.esi;
    W32(0x8FE0C4u, c.eax);
    if (ua != 0) {
        CallAt(c, 0x00226310, 0x00226714);
    }
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// Vehicle_InitPhysics (00226830): the vehicle (eax) given its settings (ecx) and entity (edx), its speeds cleared
// and scales 1.0, its model from the settings, then its wheel tags set up (in: EAX, ECX, EDX)
void Vehicle_InitPhysics(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x42Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x428u, c.xmm[0].u[0]);
    W32(c.eax + 0x424u, c.xmm[0].u[0]);
    W32(c.eax + 0x430u, c.xmm[0].u[0]);
    W32(c.eax + 0x434u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.eax + 0x420u, c.ecx);
    W32(c.eax + 0x440u, c.edx);
    W32(c.eax + 0x438u, c.xmm[0].u[0]);
    W32(c.eax + 0x43Cu, c.xmm[0].u[0]);
    c.ecx = R32(c.ecx + 0x34u);
    Push(c, c.eax);
    W32(c.eax + 0x448u, c.ecx);
    CallAt(c, 0x00226720, 0x0022688E);
    return Ret(c);
}

// Ragdoll_CalcBasePose (00229910): the base pose of the entity's DObj (+0x440, then +0x22C) (in: EAX)
void Ragdoll_CalcBasePose(X86Context& c) {
    c.ecx = R32(c.eax + 0x440u);
    c.edx = R32(c.ecx + 0x22Cu);
    Push(c, c.edx);
    CallAt(c, 0x00240F00, 0x00229922);
    c.ecx = Pop(c);
    return Ret(c);
}

// PhysRagdoll_SetOwnerAndBounds (00229D10): +0x124 set to eax and the ragdoll's bounds computed
// (PhysRagdoll_ComputeBounds) (in: ECX, EAX)
void PhysRagdoll_SetOwnerAndBounds(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.ecx;
    W32(c.edi + 0x124u, c.eax);
    CallAt(c, 0x00229C90, 0x00229D1E);
    c.edi = Pop(c);
    return Ret(c);
}

// Ragdoll_UpdateBlend (0022EB70): the settle update, 0xB3690 on the body, then the blend time +0x1D40 raised by the
// argument: the blend (0x22B500) while under +0x1D44, else on into 0x22C0F0 (ret 4) (in: EAX, ESI)
void Ragdoll_UpdateBlend(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.eax);
    CallAt(c, 0x00225C80, 0x0022EB7D);
    c.ecx = c.edi;
    CallAt(c, 0x000B3690, 0x0022EB84);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x1D40u);
    LoadSS(c, 1, R32(c.edi + 0x1D44u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        Push(c, c.ecx);
        W32(c.edi + 0x1D40u, c.xmm[0].u[0]);
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, c.esi);
        c.edi = c.edi + 0x4B0u;
        Push(c, c.edi);
        CallAt(c, 0x0022B500, 0x0022EBBE);
        c.edi = Pop(c);
        return Ret(c, 0x4);
    }
    c.edi = Pop(c);
    W32(c.esp + 0x4u, c.esi);
    return Jump(c, 0x0022C0F0);
}

// Vehicle_ReleaseRagdollBody (00230310): the body at +0x568 released (0xB3690, 0x22C0F0, freed into the pool
// 0x8F0470), its slot and the entity's flag +0x294 cleared (in: ESI) (in: ESI)
void Vehicle_ReleaseRagdollBody(X86Context& c) {
    c.ecx = R32(c.esi + 0x568u);
    if (c.ecx != 0) {
        Push(c, c.edi);
        c.edi = R32(c.esi);
        CallAt(c, 0x000B3690, 0x00230322);
        Push(c, c.edi);
        CallAt(c, 0x0022C0F0, 0x00230328);
        c.eax = R32(c.esi + 0x568u);
        c.ecx = 0x8F0470u;
        CallAt(c, 0x0002B0A0, 0x00230338);
        c.eax = R32(c.esi);
        W32(c.esi + 0x568u, 0x0u);
        W8(c.eax + 0x294u, uint8_t(0x0u));
        c.edi = Pop(c);
    }
    return Ret(c);
}

// Phys_ApplyDefaultImpulse (002316E0): unless flag 0x400000 of +0x2A4 is set, 0x2303F0 with 0 and the range 1.0 to
// -1.0 (in: EAX)
void Phys_ApplyDefaultImpulse(X86Context& c) {
    if ((R32(c.eax + 0x2A4u) & 0x400000u) == 0) {
        Push(c, 0xBF800000u);
        Push(c, 0x3F800000u);
        Push(c, 0x0u);
        Push(c, c.eax);
        CallAt(c, 0x002303F0, 0x002316FE);
        c.esp = c.esp + 0x10u;
    }
    return Ret(c);
}

// R_CreateDefaultLightSet (00234980): a light set created with the ambient colour 0.4, 0.4, 0.4
void R_CreateDefaultLightSet(X86Context& c) {
    Push(c, c.esi);
    CallAt(c, 0x0006F7C0, 0x00234986);
    Push(c, 0x3ECCCCCDu);
    Push(c, 0x3ECCCCCDu);
    Push(c, 0x3ECCCCCDu);
    c.esi = c.eax;
    CallAt(c, 0x0006F8D0, 0x0023499C);
    c.esp = c.esp + 0xCu;
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// R_IsNotLoadingFrame (002349B0): 0 when both 0x95F6E4 and 0x988810 are set, else 1 (in al)
void R_IsNotLoadingFrame(X86Context& c) {
    c.eax = R32(0x95F6E4u);
    if (c.eax == 0) goto loc_002349C5;
    c.eax = R32(0x988810u);
    if (c.eax == 0) goto loc_002349C5;
    SetLow8(c.eax, 0u);
    return Ret(c);
loc_002349C5:
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// FX_SpawnBool (00234AF0): 0x9BD90 with the arguments and ecx and edx, its result as a bool in al
void FX_SpawnBool(X86Context& c) {
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x0009BD90, 0x00234B02);
    c.esp = c.esp + 0x14u;
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);
    return Ret(c);
}

// FX_GetStats (00234B20): the effects' counts into a 16-byte record (esi): two counters and the two words at
// 0x909EC0 (in: ESI)
void FX_GetStats(X86Context& c) {
    c.eax = 0u;
    c.ecx = c.esi;
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    CallAt(c, 0x000948C0, 0x00234B34);
    W32(c.esi, c.eax);
    CallAt(c, 0x0009BDF0, 0x00234B3B);
    c.edx = R32(0x909EC0u);
    W32(c.esi + 0x4u, c.eax);
    c.eax = R32(0x909EC4u);
    W32(c.esi + 0x8u, c.edx);
    W32(c.esi + 0xCu, c.eax);
    return Ret(c);
}

// Vec3_ClearTwo (00234D50): the vectors at ecx and eax set to zero (in: ECX, EAX)
void Vec3_ClearTwo(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    W32(c.ecx, c.xmm[0].u[0]);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    W32(c.eax, c.xmm[0].u[0]);
    return Ret(c);
}

// R_FreeLoadingTexture (00234D70): the texture at 0x95F6C8 freed (nglFreeTexture) and the slot cleared
void R_FreeLoadingTexture(X86Context& c) {
    c.eax = R32(0x95F6C8u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x0006ECE0, 0x00234D7F);
        c.esp = c.esp + 0x4u;
        W32(0x95F6C8u, 0x0u);
    }
    return Ret(c);
}

// R_TransformPoint (00235730): the point at eax through the 3x4 matrix at 0x95E568, into ecx (in: EAX, ECX)
void R_TransformPoint(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E574u);
    LoadSS(c, 1, R32(0x95E58Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E580u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E568u);
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E578u);
    LoadSS(c, 1, R32(0x95E590u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E584u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E56Cu);
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E57Cu);
    LoadSS(c, 1, R32(0x95E594u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E588u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E570u);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_RotateVector (002357F0): the vector at eax through the 3x3 part of the matrix at 0x95E568, into ecx (in: EAX,
// ECX)
void R_RotateVector(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E574u);
    LoadSS(c, 1, R32(0x95E58Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E580u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E578u);
    LoadSS(c, 1, R32(0x95E590u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E584u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E57Cu);
    LoadSS(c, 1, R32(0x95E594u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E588u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// MoveTowards (002359E0): xmm0 moved from xmm1 toward it by eax over edx (rising) or ecx (falling), never past it
// (in: XMM0, XMM1, EDX, EAX, ECX)
void MoveTowards(X86Context& c) {
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        if (int32_t(c.edx) <= 0) goto loc_00235A23;
        c.xmm[2].f[0] = float(int32_t(c.eax));
        c.xmm[3].f[0] = float(int32_t(c.edx));
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
        c.xmm[1] = c.xmm[2];
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00235A20;
        return Ret(c);
    }
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00235A20;
    if (int32_t(c.ecx) <= 0) goto loc_00235A23;
    c.xmm[2].f[0] = float(int32_t(c.eax));
    c.xmm[3].f[0] = float(int32_t(c.ecx));
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_00235A23;
loc_00235A20:
    c.xmm[0] = c.xmm[1];
loc_00235A23:
    return Ret(c);
}

// R_IsCurrentFrame (00235A70): 1 when the object's frame stamp (+0xFC) is the current frame (0x985414), else 0 (in:
// ECX)
void R_IsCurrentFrame(X86Context& c) {
    c.edx = R32(c.ecx + 0xFCu);
    c.ecx = R32(0x985414u);
    c.eax = 0u;
    SetLow8(c.eax, (c.edx == c.ecx) ? 1u : 0u);
    return Ret(c);
}

// R_StampCurrentFrame (00235A90): the object's frame stamp (+0xFC) set to the current frame (0x985414) (in: ECX)
void R_StampCurrentFrame(X86Context& c) {
    c.eax = R32(0x985414u);
    W32(c.ecx + 0xFCu, c.eax);
    return Ret(c);
}

// R_GetLightRecord (00236270): the 64-byte record eax in the list at +0x20 (past its 0x30-byte header) (in: ECX,
// EAX)
void R_GetLightRecord(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);
    c.eax = c.eax << 6u;
    c.eax = c.eax + c.edx * 1 + 0x30u;
    return Ret(c);
}

// R_InverseTransformPoint (00236280): the point at edx less the matrix origin (eax+0x30) through the transposed 3x3
// matrix at eax, into ecx (in: EDX, EAX, ECX)
void R_InverseTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x34u);
    LoadSS(c, 2, R32(c.edx + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x38u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    LoadSS(c, 4, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x30u);
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x18u));
    LoadSS(c, 4, R32(c.eax + 0x14u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0x10u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x28u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x24u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);
    return Ret(c);
}

// R_TransformPointByMatrix (00236320): the point at ecx through the 4x3 matrix at eax (rows +0, +0x10, +0x20, origin
// +0x30), into edx (in: EAX, ECX, EDX)
void R_TransformPointByMatrix(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x30u);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x24u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x34u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x28u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x38u);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_GetSlot38 (00236460): the word in slot ecx (+0x38) of the table at edx, stored at eax (in: ECX, EDX, EAX)
void R_GetSlot38(X86Context& c) {
    c.ecx = R32(c.edx + c.ecx * 4 + 0x38u);
    W32(c.eax, c.ecx);
    return Ret(c);
}

// R_HasList20 (00236480): 1 when +0x20 of ecx is set, else 0 (in: ECX)
void R_HasList20(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);
    c.eax = 0u;
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);
    return Ret(c);
}

// R_HasList20B (00236490): 1 when +0x20 of ecx is set, else 0 (a second copy) (in: ECX)
void R_HasList20B(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);
    c.eax = 0u;
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);
    return Ret(c);
}

// R_GetRecordOffset (002364A0): the byte at +0x2F times 64, plus 0x30 (in: EAX)
void R_GetRecordOffset(X86Context& c) {
    c.eax = uint32_t(R8(c.eax + 0x2Fu));
    c.eax = c.eax << 6u;
    c.eax = c.eax + 0x30u;
    return Ret(c);
}

// R_GetMappedRecord (002364B0): the 64-byte record of mapped index edx (byte +0x60) in the list at +0x20; 0 when
// there is no list (in: ECX, EDX)
void R_GetMappedRecord(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);
    if (c.eax == 0) {
        return Ret(c);
    }
    c.ecx = uint32_t(R8(c.ecx + c.edx * 1 + 0x60u));
    c.ecx = c.ecx << 6u;
    c.eax = c.ecx + c.eax * 1 + 0x30u;
    return Ret(c);
}

// ClearWordReturn0 (00236690): the word at eax cleared, 0 returned (in: EAX)
void ClearWordReturn0(X86Context& c) {
    W32(c.eax, 0x0u);
    c.eax = 0u;
    return Ret(c);
}

// R_AddToList32 (002367F0): edx added to the list of up to 32 words at +0x14 (count +0x10) unless it is full (in:
// EAX, EDX)
void R_AddToList32(X86Context& c) {
    c.ecx = R32(c.eax + 0x10u);
    if (int32_t(c.ecx) < int32_t(0x20u)) {
        W32(c.eax + c.ecx * 4 + 0x14u, c.edx);
        W32(c.eax + 0x10u, R32(c.eax + 0x10u) + 1u);
    }
    return Ret(c);
}

// Clear20Bytes (00236800): the five words at eax set to zero (in: EAX)
void Clear20Bytes(X86Context& c) {
    c.ecx = 0u;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0xCu, c.ecx);
    W32(c.eax + 0x10u, c.ecx);
    return Ret(c);
}

// R_SetAmbientBlue (00236860): the ambient colour set to 0, 0, 1.0
void R_SetAmbientBlue(X86Context& c) {
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    CallAt(c, 0x0006F8D0, 0x0023686E);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// R_GetLightSet (00236880): slot eax (+4) of the table at ecx; 0 for -1; when the slot is empty the ambient colour
// is set to 0, 0, 1.0 (and 0 returned) (in: EAX, ECX)
void R_GetLightSet(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, c.esi);
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);
    if (c.esi == 0) {
        Push(c, 0x3F800000u);
        Push(c, c.esi);
        Push(c, c.esi);
        CallAt(c, 0x0006F8D0, 0x0023689D);
        c.esp = c.esp + 0xCu;
    }
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// R_RelocateLightSet (002368C0): the four offsets (+0, +8, +0x10, +0x18) of the block at eax made pointers, and the
// block stored in slot (second argument) of the table (first argument) (ret 8) (in: EAX)
void R_RelocateLightSet(X86Context& c) {
    c.edx = R32(c.eax);
    c.ecx = R32(c.eax + 0x8u);
    c.edx = c.edx + c.eax;
    c.ecx = c.ecx + c.eax;
    W32(c.eax, c.edx);
    c.edx = R32(c.eax + 0x10u);
    W32(c.eax + 0x8u, c.ecx);
    c.ecx = R32(c.eax + 0x18u);
    c.edx = c.edx + c.eax;
    c.ecx = c.ecx + c.eax;
    W32(c.eax + 0x10u, c.edx);
    c.edx = R32(c.esp + 0x8u);
    W32(c.eax + 0x18u, c.ecx);
    c.ecx = R32(c.esp + 0x4u);
    W32(c.ecx + c.edx * 4 + 0x4u, c.eax);
    return Ret(c, 0x8);
}

// R_GetFogStart (002368F0): the fog start (0x95F69C) and its scale (0x8DB108) into eax and ecx (in: EAX, ECX)
void R_GetFogStart(X86Context& c) {
    LoadSS(c, 0, R32(0x95F69Cu));
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x8DB108u));
    W32(c.ecx, c.xmm[0].u[0]);
    return Ret(c);
}

// R_GetFogEnd (00236910): the fog end (0x95F698) and the far value (0x8DB104) into eax and ecx (in: EAX, ECX)
void R_GetFogEnd(X86Context& c) {
    LoadSS(c, 0, R32(0x95F698u));
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x8DB104u));
    W32(c.ecx, c.xmm[0].u[0]);
    return Ret(c);
}

// R_GetFogColorBytes (00236930): the fog colour (0x8DB10C, 0x8DB110, 0x8DB114) times 255, truncated, into ecx and
// the two pointer arguments (in: ECX)
void R_GetFogColorBytes(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB8Cu));
    LoadSS(c, 1, R32(0x8DB10Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    LoadSS(c, 1, R32(0x8DB110u));
    W32(c.ecx, c.eax);
    c.eax = R32(c.esp + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    LoadSS(c, 1, R32(0x8DB114u));
    W32(c.eax, c.edx);
    c.edx = R32(c.esp + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    W32(c.edx, c.ecx);
    return Ret(c);
}

// R_GetFogColor (00236980): the fog colour (0x8DB10C, 0x8DB110, 0x8DB114) into eax, ecx and edx (in: EAX, ECX, EDX)
void R_GetFogColor(X86Context& c) {
    LoadSS(c, 0, R32(0x8DB10Cu));
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x8DB110u));
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x8DB114u));
    W32(c.edx, c.xmm[0].u[0]);
    return Ret(c);
}

// R_GetFogMode (002369B0): the word at 0x8DB100 stored at ecx (in: ECX)
void R_GetFogMode(X86Context& c) {
    c.eax = R32(0x8DB100u);
    W32(c.ecx, c.eax);
    return Ret(c);
}

// R_SetFogStart (00236A50): the fog start (0x95F69C) from xmm0 and its scale (0x8DB108) from the argument (in: XMM0)
void R_SetFogStart(X86Context& c) {
    W32(0x95F69Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(0x8DB108u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_LinkFreeNode (00236E10): the node (eax less 0x80) cleared and appended to the second list (+0x18) of the list
// head 0x8DB128, its count +0x10 raised (in: EAX)
void R_LinkFreeNode(X86Context& c) {
    c.eax = c.eax + 0xFFFFFF80u;
    c.ecx = 0u;
    W8(c.eax + 0xECu, uint8_t((c.ecx & 0xFF)));
    W32(c.eax + 0xF0u, c.ecx);
    c.ecx = R32(0x8DB128u);
    c.edx = c.ecx + 0x18u;
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0x1Cu);
    W32(c.eax + 0x4u, c.edx);
    W32(c.edx, c.eax);
    W32(c.ecx + 0x1Cu, c.eax);
    W32(c.ecx + 0x10u, R32(c.ecx + 0x10u) + 1u);
    return Ret(c);
}

// R_LinkUsedNode (00236E40): the node (eax less 0x80) given ecx and appended to the first list (+8) of the list head
// 0x8DB128, its count +0 raised (in: EAX, ECX)
void R_LinkUsedNode(X86Context& c) {
    c.eax = c.eax + 0xFFFFFF80u;
    W32(c.eax + 0xF0u, c.ecx);
    c.ecx = R32(0x8DB128u);
    W8(c.eax + 0xECu, uint8_t(0x0u));
    c.edx = c.ecx + 0x8u;
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0xCu);
    W32(c.eax + 0x4u, c.edx);
    W32(c.edx, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx, R32(c.ecx) + 1u);
    return Ret(c);
}

// R_ScreenshotNameJpg (00237420): "screenshots/shot%04i.jpg" for 0 to 9999, else shot9999, into the buffer at edi
// (128 bytes) (in: EAX, ECX)
void R_ScreenshotNameJpg(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    if (int32_t(ua) < 0) goto loc_00237445;
    if (int32_t(c.eax) > int32_t(0x270Fu)) goto loc_00237445;
    Push(c, c.eax);
    Push(c, 0x83C3E0u);
    c.esi = 0x80u;
    CallAt(c, 0x002A9460, 0x0023743F);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_00237445:
    Push(c, 0x83C3FCu);
    c.esi = 0x80u;
    CallAt(c, 0x002A9460, 0x00237454);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// R_ScreenshotNameTga (00237460): "screenshots/shot%04i.tga" for 0 to 9999, else shot9999, into the buffer at edi
// (128 bytes) (in: EAX, ECX)
void R_ScreenshotNameTga(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    if (int32_t(ua) < 0) goto loc_00237485;
    if (int32_t(c.eax) > int32_t(0x270Fu)) goto loc_00237485;
    Push(c, c.eax);
    Push(c, 0x83C418u);
    c.esi = 0x80u;
    CallAt(c, 0x002A9460, 0x0023747F);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_00237485:
    Push(c, 0x83C434u);
    c.esi = 0x80u;
    CallAt(c, 0x002A9460, 0x00237494);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// R_FadeAndSetIndexes (00237B80): +0xC lowered by 0.005 and the three index bytes +0x10..+0x12 set to 0, 4 and 8 or
// 0x0C, 0x10 and 0x14 by the signs of the three words (in: EAX)
void R_FadeAndSetIndexes(X86Context& c) {
    c.ecx = R32(c.eax);
    c.edx = R32(c.eax + 0x4u);
    SetLow8(c.ecx, (int32_t(c.ecx) <= 0) ? 1u : 0u);
    SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB88u);
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    c.ecx = c.ecx & 0xCu;
    SetLow8(c.edx, (int32_t(c.edx) <= 0) ? 1u : 0u);
    SetLow8(c.edx, (c.edx & 0xFF) - 1u);
    W8(c.eax + 0x10u, uint8_t((c.ecx & 0xFF)));
    c.ecx = R32(c.eax + 0x8u);
    SetLow8(c.edx, (c.edx & 0xFF) & 0xCu);
    SetLow8(c.edx, (c.edx & 0xFF) + 0x4u);
    SetLow8(c.ecx, (int32_t(c.ecx) <= 0) ? 1u : 0u);
    SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0xCu);
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x8u);
    W8(c.eax + 0x11u, uint8_t((c.edx & 0xFF)));
    W8(c.eax + 0x12u, uint8_t((c.ecx & 0xFF)));
    return Ret(c);
}

// Model_GetNumBones (00237D60): the signed word +0x44 of the argument
void Model_GetNumBones(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x44u)))));
    return Ret(c);
}

// Model_GetField40 (00238180): the word +0x40 of the argument
void Model_GetField40(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + 0x40u);
    return Ret(c);
}

// Clear16Bytes (0023AFE0): the four words at eax set to zero (in: EAX)
void Clear16Bytes(X86Context& c) {
    c.ecx = 0u;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0xCu, c.ecx);
    return Ret(c);
}

// Model_GetField48 (0023B1A0): the word +0x48 of the argument
void Model_GetField48(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + 0x48u);
    return Ret(c);
}

// Model_GetBounds (0023B1B0): when the argument is set: its mins (+0) into edx and its maxs (+0x10) into ecx (in:
// EDX, ECX)
void Model_GetBounds(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    if (c.eax != 0) {
        Push(c, c.esi);
        c.esi = R32(c.eax);
        W32(c.edx, c.esi);
        c.esi = R32(c.eax + 0x4u);
        W32(c.edx + 0x4u, c.esi);
        c.esi = R32(c.eax + 0x8u);
        W32(c.edx + 0x8u, c.esi);
        c.edx = R32(c.eax + 0x10u);
        W32(c.ecx, c.edx);
        c.edx = R32(c.eax + 0x14u);
        W32(c.ecx + 0x4u, c.edx);
        c.eax = R32(c.eax + 0x18u);
        W32(c.ecx + 0x8u, c.eax);
        c.esi = Pop(c);
    }
    return Ret(c);
}

// DObj_GetTagIndexOrNone (0023B5B0): the tag index (DObj_GetTagIndex) for a set eax, else -1 (in: EAX)
void DObj_GetTagIndexOrNone(X86Context& c) {
    if (c.eax != 0) {
        return Jump(c, 0x0023AEA0);
    }
    c.eax = c.eax | 0xFFFFFFFFu;
    return Ret(c);
}

// R_ClearPendingFlag (0023B790): the word at 0x95F6E8 cleared when set
void R_ClearPendingFlag(X86Context& c) {
    c.eax = R32(0x95F6E8u);
    if (c.eax != 0) {
        W32(0x95F6E8u, 0x0u);
    }
    return Ret(c);
}

// DObj_ModelNameForIndex (0023BE80): 0x23B160 of model slot eax (+0x38) of ecx (in: EAX, ECX)
void DObj_ModelNameForIndex(X86Context& c) {
    c.edx = R32(c.ecx + c.eax * 4 + 0x38u);
    Push(c, c.edx);
    CallAt(c, 0x0023B160, 0x0023BE8A);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// DObj_GetModelBounds (0023BF00): when the first model (+0x38) is set: its mins into edx and its maxs into ecx (in:
// EAX, EDX, ECX)
void DObj_GetModelBounds(X86Context& c) {
    c.eax = R32(c.eax + 0x38u);
    if (c.eax != 0) {
        Push(c, c.esi);
        c.esi = R32(c.eax);
        W32(c.edx, c.esi);
        c.esi = R32(c.eax + 0x4u);
        W32(c.edx + 0x4u, c.esi);
        c.esi = R32(c.eax + 0x8u);
        W32(c.edx + 0x8u, c.esi);
        c.edx = R32(c.eax + 0x10u);
        W32(c.ecx, c.edx);
        c.edx = R32(c.eax + 0x14u);
        W32(c.ecx + 0x4u, c.edx);
        c.eax = R32(c.eax + 0x18u);
        W32(c.ecx + 0x8u, c.eax);
        c.esi = Pop(c);
    }
    return Ret(c);
}

// StringMap_LookupInto2 (0023CF90): the string map lookup (0x2BF80) of edx in ecx, with esi the output, which is
// returned (ret 4) (in: ESI)
void StringMap_LookupInto2(X86Context& c) {
    Push(c, c.ecx);
    Push(c, 0x0u);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    CallAt(c, 0x0002BF80, 0x0023CFA9);
    c.eax = c.esi;
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// SV_ClipToEntity (00241280): 0x2D03C0 with ecx, eax and 0
void SV_ClipToEntity(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002D03C0, 0x00241289);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Stream_RelocateSkeletonPack (00241F10): the pack's table offset (+0x18) made a pointer and relocated, its
// skeletons resolved, and the pack stored in slot edi of the argument (ret 4) (in: ESI, EDI)
void Stream_RelocateSkeletonPack(X86Context& c) {
    c.eax = R32(c.esi + 0x18u);
    c.eax = c.eax + c.esi;
    Push(c, c.esi);
    c.ecx = c.eax;
    W32(c.esi + 0x18u, c.eax);
    CallAt(c, 0x00055B00, 0x00241F20);
    Push(c, c.edi);
    Push(c, c.esi);
    CallAt(c, 0x00241D00, 0x00241F27);
    c.eax = R32(c.esp + 0x4u);
    W32(c.eax + c.edi * 4 + 0x4u, c.esi);
    return Ret(c, 0x4);
}

// Effect_Call241200 (00243760): 0x241200 with eax
void Effect_Call241200(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x00241200, 0x00243766);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// R_AddSceneSurfaces (00247320): the projection set up, the world's surfaces added when the world (0x95E608) has
// nodes (+0x100), then on into R_AddEntitySurfaces when there are entities (0x8DB148)
void R_AddSceneSurfaces(X86Context& c) {
    CallAt(c, 0x00236FB0, 0x00247325);
    c.eax = R32(0x95E608u);
    if (c.eax == 0) goto loc_0024733D;
    c.ecx = R32(c.eax + 0x100u);
    if (c.ecx == 0) goto loc_0024733D;
    CallAt(c, 0x00246FA0, 0x0024733D);
loc_0024733D:
    c.eax = R32(0x8DB148u);
    if (c.eax != 0) {
        return Jump(c, 0x00246D60);
    }
    return Ret(c);
}

// FX_FadeByDistance (00247B30): a fade in xmm0: xmm3 inside the near distance (eax) less the argument percent,
// blended to the far distance (ecx), xmm3 times the argument percent beyond, never below 0 (in: ECX, XMM1, XMM3,
// EAX)
void FX_FadeByDistance(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[2].f[0] = float(int32_t(c.ecx));
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = c.xmm[3];
    if (!(fa > fb)) goto loc_00247B99;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        LoadSS(c, 0, R32(c.esp + 0x4u));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB94u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
        goto loc_00247B99;
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    LoadSS(c, 2, R32(0x83EB90u));
    c.eax = c.eax - c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.esp + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB94u);
loc_00247B99:
    c.xmm[1] = X86Xmm{};
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0] = c.xmm[1];
    }
    return Ret(c);
}

// G_ClearSpawnRecord (00247BC0): the three shorts at eax and the sixteen words from +8 set to zero (in: EAX)
void G_ClearSpawnRecord(X86Context& c) {
    c.ecx = 0u;
    W16(c.eax, uint16_t((c.ecx & 0xFFFF)));
    W16(c.eax + 0x2u, uint16_t((c.ecx & 0xFFFF)));
    W16(c.eax + 0x4u, uint16_t((c.ecx & 0xFFFF)));
    c.eax = c.eax + 0x8u;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0xCu, c.ecx);
    W32(c.eax + 0x10u, c.ecx);
    W32(c.eax + 0x14u, c.ecx);
    W32(c.eax + 0x18u, c.ecx);
    W32(c.eax + 0x1Cu, c.ecx);
    W32(c.eax + 0x20u, c.ecx);
    W32(c.eax + 0x24u, c.ecx);
    W32(c.eax + 0x28u, c.ecx);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x30u, c.ecx);
    W32(c.eax + 0x34u, c.ecx);
    W32(c.eax + 0x38u, c.ecx);
    W32(c.eax + 0x3Cu, c.ecx);
    return Ret(c);
}

// G_FreeEntityStrings (00247C00): the four script strings at +0x38, +0x3C, +0x78 and +0x7C of esi released
// (0x11D660) (in: ESI)
void G_FreeEntityStrings(X86Context& c) {
    c.ecx = c.esi + 0x38u;
    CallAt(c, 0x0011D660, 0x00247C08);
    c.ecx = c.esi + 0x3Cu;
    CallAt(c, 0x0011D660, 0x00247C10);
    c.ecx = c.esi + 0x78u;
    CallAt(c, 0x0011D660, 0x00247C18);
    c.ecx = c.esi + 0x7Cu;
    return Jump(c, 0x0011D660);
}

// G_EntityLerpField0C (00247DE0): the entity's +0xC field, or when it has a linked entity (+0x3C, low 14 bits
// signed) the field lerped toward the linked one's by the fraction at edx+4 (in: EDX)
void G_EntityLerpField0C(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));
    c.ecx = R32(c.eax * 4 + 0x95C228u);
    c.eax = R32(c.ecx + 0x3Cu);
    c.eax = c.eax << 18u;
    c.eax = uint32_t(int32_t(c.eax) >> 18u);
    if (int32_t(c.eax) < 0) {
        LoadSS(c, 0, R32(c.ecx + 0xCu));
        return Ret(c);
    }
    c.eax = R32(c.eax * 4 + 0x95C228u);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0xCu);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0xCu);
    return Ret(c);
}

// G_EntityLerpField08 (00247E20): as G_EntityLerpField0C for the +8 field (in: EDX)
void G_EntityLerpField08(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));
    c.ecx = R32(c.eax * 4 + 0x95C228u);
    c.eax = R32(c.ecx + 0x3Cu);
    c.eax = c.eax << 18u;
    c.eax = uint32_t(int32_t(c.eax) >> 18u);
    if (int32_t(c.eax) < 0) {
        LoadSS(c, 0, R32(c.ecx + 0x8u));
        return Ret(c);
    }
    c.eax = R32(c.eax * 4 + 0x95C228u);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);
    return Ret(c);
}

// G_ResetMover (00248130): the mover (esi): its two script strings released, its two speeds -1, its vectors cleared,
// its angles limits pi, and its link bits reset (in: ESI)
void G_ResetMover(X86Context& c) {
    c.ecx = c.esi;
    CallAt(c, 0x0011D660, 0x00248137);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x0024813F);
    c.edx = R32(c.esi + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    W32(c.esi + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.edx = c.edx & 0xCFFFFFFFu;
    W32(c.esi + 0x3Cu, c.edx);
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0x14u, c.xmm[0].u[0]);
    W32(c.esi + 0x28u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    c.eax = c.edx;
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    c.eax = c.eax | 0xFFFFFFFu;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    W32(c.esi + 0x3Cu, c.eax);
    return Ret(c);
}

// FloatBits (00248390): xmm0's bits returned in eax (in: XMM0)
void FloatBits(X86Context& c) {
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    c.eax = R32(c.esp);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_GetVehicleOwnerEnt (002486B0): the entity of the vehicle's (+0x248) owner number (+0x178) in the entity table
// 0x950A28, 0 when there is no vehicle (in: EAX)
void G_GetVehicleOwnerEnt(X86Context& c) {
    c.eax = R32(c.eax + 0x248u);
    if (c.eax != 0) {
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));
        c.eax = R32(c.ecx * 4 + 0x950A28u);
        return Ret(c);
    }
    c.eax = 0u;
    return Ret(c);
}

// G_EntityByNum (002486D0): the entity of the signed short ax in the entity table 0x950A28 (in: EAX)
void G_EntityByNum(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    c.eax = R32(c.eax * 4 + 0x950A28u);
    return Ret(c);
}

// Vehicle_DecayTurnRate (00248730): the vehicle's +0x1F0 lowered by the argument's milliseconds and +0x1F4 raised by
// 450 times it (2.5 times more while +0x1F4 is 0..90 and +0x1F0 above 0.6), when +0x1F0 is positive (in: EAX)
void Vehicle_DecayTurnRate(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.eax + 0x248u);
    LoadSS(c, 0, R32(c.eax + 0x1F0u));
    c.xmm[2] = X86Xmm{};
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_002487C0;
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x4u)));
    LoadSS(c, 1, R32(c.eax + 0x1F0u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    LoadSS(c, 3, R32(c.eax + 0x1F4u));
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    W32(c.eax + 0x1F0u, c.xmm[1].u[0]);
    if (!(fa >= fb)) goto loc_002487A8;
    LoadSS(c, 2, R32(0x83EB64u));
    if (!(c.xmm[2].f[0] >= c.xmm[3].f[0])) goto loc_002487A8;
    if (!(c.xmm[1].f[0] > F(0x83EBA4u))) goto loc_002487A8;
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA0u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EAF8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    W32(c.eax + 0x1F4u, c.xmm[0].u[0]);
    return Ret(c);
loc_002487A8:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA0u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x1F4u);
    W32(c.eax + 0x1F4u, c.xmm[0].u[0]);
loc_002487C0:
    return Ret(c);
}

// G_SetDamageState8 (00248960): when ecx is not eax: +0x29C cleared, state +0x32C set to 8 and its time +0x328 to
// level time plus 10 (in: ECX, EAX)
void G_SetDamageState8(X86Context& c) {
    if (c.ecx != c.eax) {
        W32(c.eax + 0x29Cu, 0x0u);
        W32(c.eax + 0x32Cu, 0x8u);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0xAu;
        W32(c.eax + 0x328u, c.ecx);
    }
    return Ret(c);
}

// G_SetEntityMoveState (00248990): the mover state (+0x24C) given ecx (+0xC) when it changed, with flag 8 of +2
// cleared and its time +0x1C now (in: EAX, ECX)
void G_SetEntityMoveState(X86Context& c) {
    c.eax = R32(c.eax + 0x24Cu);
    if (R32(c.eax + 0xCu) != c.ecx) {
        W32(c.eax + 0xCu, c.ecx);
        c.ecx = R32(0x98540Cu);
        W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xF7u));
        W32(c.eax + 0x1Cu, c.ecx);
    }
    return Ret(c);
}

// IsNonZero (002489B0): 1 when ecx is set, else 0 (in: ECX)
void IsNonZero(X86Context& c) {
    c.eax = 0u;
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);
    return Ret(c);
}

// G_AdvanceLevelTime (00248A80): the frame counter (0x985408) raised, the previous time (0x985410) kept and the
// level time (0x98540C) advanced by ecx (in: ECX)
void G_AdvanceLevelTime(X86Context& c) {
    W32(0x985408u, R32(0x985408u) + 1u);
    c.eax = R32(0x98540Cu);
    W32(0x985410u, c.eax);
    c.eax = c.eax + c.ecx;
    W32(0x98540Cu, c.eax);
    return Ret(c);
}

// G_DPrintfDiscard (00248AC0): the arguments formatted into a 1 KB stack buffer (0x1EEA95) and dropped
void G_DPrintfDiscard(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.esp = c.esp - 0x400u;
    c.eax = c.esp + 0x408u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    CallAt(c, 0x001EEA95, 0x00248ADD);
    c.esp = c.esp + 0x40Cu;
    return Ret(c);
}

// G_ClearTrajectory (00248B90): the trajectory words +0x30..+0x48 and +0x5C..+0x68 of eax set to zero (in: EAX)
void G_ClearTrajectory(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    c.ecx = 0u;
    W32(c.eax + 0x30u, c.ecx);
    W32(c.eax + 0x34u, c.ecx);
    W32(c.eax + 0x38u, c.ecx);
    W32(c.eax + 0x3Cu, c.ecx);
    W32(c.eax + 0x40u, c.ecx);
    W32(c.eax + 0x44u, c.ecx);
    W32(c.eax + 0x48u, c.ecx);
    W32(c.eax + 0x5Cu, c.ecx);
    W32(c.eax + 0x60u, c.ecx);
    W32(c.eax + 0x64u, c.xmm[0].u[0]);
    W32(c.eax + 0x68u, c.ecx);
    return Ret(c);
}

// G_SetDamageState5 (00248E50): state +0x32C set to 5 and its time +0x328 to level time plus 200 (in: EAX)
void G_SetDamageState5(X86Context& c) {
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 0xC8u;
    W32(c.eax + 0x328u, c.ecx);
    W32(c.eax + 0x32Cu, 0x5u);
    return Ret(c);
}

// G_ClearVec6 (00248EA0): the six words at ecx+0x198 set to zero (in: ECX)
void G_ClearVec6(X86Context& c) {
    c.eax = 0u;
    c.ecx = c.ecx + 0x198u;
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx + 0x10u, c.eax);
    W32(c.ecx + 0x14u, c.eax);
    return Ret(c);
}

// G_GetSoundParam14 (00249B30): the +0x14 float (0x965D14) of the record of slot (argument) in ecx's table (+0x18),
// 0.0 for none (in: ECX)
void G_GetSoundParam14(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));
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

// G_GetSoundParam00 (00249B60): the first float (0x965D00) of the record of slot (argument) in ecx's table (+0x18),
// 0.0 for none (in: ECX)
void G_GetSoundParam00(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));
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

// G_MoverIsActive (0024AC30): 1 when byte +1 of the mover state (+0x24C) is set, else 0 (in: EAX, EDX)
void G_MoverIsActive(X86Context& c) {
    c.ecx = R32(c.eax + 0x24Cu);
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));
    c.eax = 0u;
    SetLow8(c.eax, ((c.edx & 0xFF) != 0) ? 1u : 0u);
    return Ret(c);
}

// G_InitTrajectory (0024AD60): a trajectory record set to its defaults: type 1, scale 1.0, index -1, the rest zero
// (in: EAX)
void G_InitTrajectory(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));
    c.ecx = 0u;
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.eax, 0x1u);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0x10u, c.ecx);
    W32(c.eax + 0x14u, c.ecx);
    W32(c.eax + 0x18u, c.ecx);
    W32(c.eax + 0x1Cu, 0xFFFFFFFFu);
    W32(c.eax + 0x20u, c.ecx);
    W32(c.eax + 0x24u, c.ecx);
    W32(c.eax + 0x28u, c.ecx);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x6Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x30u, c.ecx);
    W32(c.eax + 0x34u, c.ecx);
    W32(c.eax + 0x38u, c.ecx);
    W32(c.eax + 0x3Cu, c.ecx);
    W32(c.eax + 0x40u, c.ecx);
    W32(c.eax + 0x44u, c.ecx);
    W32(c.eax + 0x48u, c.ecx);
    W32(c.eax + 0x5Cu, c.ecx);
    W32(c.eax + 0x60u, c.ecx);
    W32(c.eax + 0x64u, c.xmm[0].u[0]);
    W32(c.eax + 0x68u, c.ecx);
    return Ret(c);
}

// G_Call296FF0With1 (0024B660): 0x296FF0 with 1
void G_Call296FF0With1(X86Context& c) {
    Push(c, 0x1u);
    CallAt(c, 0x00296FF0, 0x0024B667);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// G_GetAnimNoteOffset (0024B670): the short +0x36 of the animation record (low word of the argument) in the tree
// (high word) of 0x95F524, plus the second argument (each index 0 when out of range)
void G_GetAnimNoteOffset(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    SetLow16(c.edx, uint32_t(R16(c.eax + c.ecx * 1 + 0x36u)));
    SetLow16(c.edx, (c.edx & 0xFFFF) + uint32_t(R16(c.esp + 0x8u)));
    W16(c.esp + 0x4u, uint16_t((c.edx & 0xFFFF)));
    c.eax = R32(c.esp + 0x4u);
    return Ret(c);
}

// G_GetAnimNumFrames (0024B6C0): the short +0x20 of the animation record (low word of the argument) in the tree
// (high word) of 0x95F524
void G_GetAnimNumFrames(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = uint32_t(R16(c.eax + c.ecx * 1 + 0x20u));
    return Ret(c);
}

// G_AnimIsEmpty (0024B770): 1 when the short +0x20 of the animation record is 0, else 0
void G_AnimIsEmpty(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.edx = 0u;
    SetLow8(c.edx, (uint32_t(R16(c.eax + c.ecx * 1 + 0x20u)) == (c.edx & 0xFFFF)) ? 1u : 0u);
    c.eax = c.edx;
    return Ret(c);
}

// G_AnimIsLoopingOrEmpty (0024B7B0): 1 when the animation record has no frames (+0x20) or bit 0 or 1 of +0x34 set,
// else 0
void G_AnimIsLoopingOrEmpty(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = c.eax + c.edx;
    if (uint32_t(R16(c.eax + 0x20u)) == 0x0u) goto loc_0024B7F4;
    if ((uint32_t(R8(c.eax + 0x34u)) & 0x3u) != 0) goto loc_0024B7F4;
    c.eax = 0u;
    return Ret(c);
loc_0024B7F4:
    c.eax = 0x1u;
    return Ret(c);
}

// G_ResetSoundParams (0024B800): the record of slot (argument) in ecx's table (+0x18), when set: its two floats from
// xmm0 and its two shorts cleared (in: ECX, XMM0)
void G_ResetSoundParams(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));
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

// G_SetSoundParam18 (0024B840): the current table (0x928588) set to eax and the +0x18 float of slot (argument) from
// xmm0 (in: EAX, XMM0)
void G_SetSoundParam18(X86Context& c) {
    c.ecx = uint32_t(R16(c.esp + 0x4u));
    W32(0x928588u, c.eax);
    c.eax = uint32_t(R16(c.eax + c.ecx * 2 + 0x18u));
    c.edx = c.eax + c.eax * 2;
    c.edx = c.edx << 4u;
    W32(c.edx + 0x965D18u, c.xmm[0].u[0]);
    return Ret(c);
}

// G_DebugLine (0024B8A0): DebugDraw_AddLine with the arguments and depth test 1
void G_DebugLine(X86Context& c) {
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, 0x1u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.ecx);
    CallAt(c, 0x002B2F20, 0x0024B8B8);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// G_DebugString (0024B8C0): DebugDraw_AddString with the argument, eax, edx and 1
void G_DebugString(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002B30D0, 0x0024B8CE);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// G_UnlinkAndClearOwner (0024B8E0): +0xD0 of eax cleared and the entity unlinked (SV_UnlinkEntity) (in: EAX)
void G_UnlinkAndClearOwner(X86Context& c) {
    c.eax = c.eax + 0xD0u;
    W32(c.eax, 0x0u);
    return Jump(c, 0x002AACB0);
}

// ClipVelocity (0024BF40): the vector (argument) less the normal (eax) times its dot product, overbounced by 1.01 or
// 1/1.01 by the sign, into edx (in: EAX, EDX)
void ClipVelocity(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE34u);
        goto loc_0024BF82;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE30u);
loc_0024BF82:
    LoadSS(c, 1, R32(c.eax));
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.edx, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// G_GetAnimTree (0024C570): the animation tree named edi; "Could not find animation tree" error when missing and the
// argument is set
void G_GetAnimTree(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x002F5790, 0x0024C577);
    c.esi = c.eax;
    c.esp = c.esp + 0x4u;
    if (c.esi != 0) goto loc_0024C596;
    c.eax = R32(c.esp + 0x8u);
    if (c.eax == 0) goto loc_0024C596;
    Push(c, c.edi);
    Push(c, 0x83A8A4u);
    CallAt(c, 0x00248AF0, 0x0024C593);
    c.esp = c.esp + 0x8u;
loc_0024C596:
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// Mat3_RotateInPlace (0024C770): the vector at ecx through the 3x3 matrix at eax, in place (in: ECX, EAX)
void Mat3_RotateInPlace(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    LoadSS(c, 2, R32(c.ecx + 0x8u));
    LoadSS(c, 3, R32(c.eax + 0x8u));
    LoadSS(c, 4, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.ecx));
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

// G_DebugLineNoDepth (0024D0E0): DebugDraw_AddLine with the arguments, 1 and 0
void G_DebugLineNoDepth(X86Context& c) {
    c.edx = R32(c.esp + 0xCu);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x20u);
    CallAt(c, 0x002B2F20, 0x0024D0F9);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// G_SetGravityBounds (0024D370): the half extents of 0x950638 (plus and minus) and the value 0x950880 into the
// bounds 0x984D00 and 0x97A8A0
void G_SetGravityBounds(X86Context& c) {
    LoadSS(c, 0, R32(0x950638u));
    c.xmm[1] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB28u);
    W32(0x984D04u, c.xmm[0].u[0]);
    W32(0x984D00u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x950880u));
    W32(0x97A8A4u, c.xmm[1].u[0]);
    W32(0x97A8A0u, c.xmm[1].u[0]);
    W32(0x984D08u, c.xmm[0].u[0]);
    return Ret(c);
}

// G_GetEntitySentient (0024D530): the sentient (+0x198 of the actor at +0x240) of entity handle (argument: number in
// the low 12 bits, serial above), 0 when stale or none
void G_GetEntitySentient(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024D56B;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0024D56B;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_0024D56B;
    c.eax = R32(c.eax + 0x240u);
    if (c.eax == 0) goto loc_0024D56B;
    c.eax = c.eax + 0x198u;
    return Ret(c);
loc_0024D56B:
    c.eax = 0u;
    return Ret(c);
}

// G_GetEntitySentientOrPlayer (0024D570): as G_GetEntitySentient, the player slot record (0x9881CC) for a player
// entity (type 0xD) with no actor
void G_GetEntitySentientOrPlayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.eax = c.edx;
    c.eax = c.eax & 0xFFFu;
    c.ecx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024D59B;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_0024D59B;
    c.ecx = R32(c.eax * 8 + 0x97A968u);
loc_0024D59B:
    c.eax = R32(c.ecx + 0x240u);
    if (c.eax == 0) {
        if (uint32_t(R8(c.ecx)) == 0xDu) {
            CallAt(c, 0x00200300, 0x0024D5AF);
            c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1Cu));
            c.eax = c.eax + 0x9881CCu;
            return Ret(c);
        }
        c.eax = 0u;
        return Ret(c);
    }
    c.eax = c.eax + 0x198u;
    return Ret(c);
}

// G_CopyTargetSpawnVars (0024D830): when esi's name (+0x38, text from +6) names an entity, its spawn vars copied
// into edi (in: EAX)
void G_CopyTargetSpawnVars(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    c.ecx = R32(c.esi + 0x38u);
    ua = c.ecx;
    c.eax = c.esi + 0x38u;
    if (ua == 0) goto loc_0024D86A;
    c.ecx = c.ecx + 0x6u;
    if (c.ecx == 0) goto loc_0024D86A;
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_0024D86A;
    Push(c, 0x0u);
    CallAt(c, 0x0024B530, 0x0024D84E);
    c.esp = c.esp + 0x4u;
    if (int16_t((c.eax & 0xFFFF)) < 0) goto loc_0024D86A;
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    Push(c, c.edi);
    c.edi = c.esi + 0x78u;
    c.esi = R32(c.eax * 4 + 0x95C228u);
    CallAt(c, 0x00248080, 0x0024D869);
    c.edi = Pop(c);
loc_0024D86A:
    c.esi = Pop(c);
    return Ret(c);
}

// G_CopyTargetSpawnVarsToEsi (0024D870): when edi's name (+0x38, text from +6) names an entity, its spawn vars
// copied into esi (in: EAX)
void G_CopyTargetSpawnVarsToEsi(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x38u);
    c.edi = c.edi + 0x38u;
    if (c.eax == 0) goto loc_0024D8A9;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_0024D8A9;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0024D8A9;
    Push(c, 0x0u);
    c.eax = c.edi;
    CallAt(c, 0x0024B530, 0x0024D890);
    c.esp = c.esp + 0x4u;
    if (int16_t((c.eax & 0xFFFF)) < 0) goto loc_0024D8A9;
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    Push(c, c.esi);
    c.esi = R32(c.eax * 4 + 0x95C228u);
    CallAt(c, 0x00248080, 0x0024D8A8);
    c.esi = Pop(c);
loc_0024D8A9:
    c.edi = Pop(c);
    return Ret(c);
}

// G_ScrNotify (0024D930): Scr_Notify with the argument
void G_ScrNotify(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x002B75C0, 0x0024D93A);
    return Ret(c);
}

// Turret_ClearUser (0024E140): the turret entity (eax): its vehicle's +0x238, its +0x297 byte, flag 0x100000 of
// +0x10 and +0x1A0 cleared, then the turret's notify (0x97A840) (in: EAX)
void Turret_ClearUser(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.ecx = R32(c.esi + 0x248u);
    c.eax = 0u;
    W8(c.ecx + 0x238u, uint8_t((c.eax & 0xFF)));
    c.ecx = R32(c.esi + 0x10u);
    c.ecx = c.ecx & 0xFFEFFFFFu;
    W8(c.esi + 0x297u, uint8_t((c.eax & 0xFF)));
    W32(c.esi + 0x10u, c.ecx);
    W32(c.esi + 0x1A0u, c.eax);
    c.edx = R32(0x97A840u);
    Push(c, c.edx);
    CallAt(c, 0x002B75C0, 0x0024E175);
    c.esi = Pop(c);
    return Ret(c);
}

// G_InitGenericHumanTree (0024E180): the "generic_human" animation tree found (an error when missing) and kept at
// 0x987A90
void G_InitGenericHumanTree(X86Context& c) {
    Push(c, c.esi);
    Push(c, 0x83A894u);
    CallAt(c, 0x002F5790, 0x0024E18B);
    c.esi = c.eax;
    c.esp = c.esp + 0x4u;
    if (c.esi == 0) {
        Push(c, 0x83A894u);
        Push(c, 0x83A8A4u);
        CallAt(c, 0x00248AF0, 0x0024E1A3);
        c.esp = c.esp + 0x8u;
    }
    W32(0x987A90u, c.esi);
    c.esi = Pop(c);
    return Ret(c);
}

// Turret_SetFiring (0024E2C0): the mover state's firing byte (+1) set to bl, the fire notify (0x97A860) sent when it
// changes (in: EAX, ECX, EBX)
void Turret_SetFiring(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x24Cu);
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));
    c.eax = 0u;
    SetLow8(c.eax, ((c.ecx & 0xFF) != 0) ? 1u : 0u);
    c.ecx = 0u;
    SetLow8(c.ecx, (c.ebx != 0) ? 1u : 0u);
    if (c.eax != c.ecx) {
        c.edx = R32(0x97A860u);
        Push(c, c.edx);
        CallAt(c, 0x002B75C0, 0x0024E2EB);
    }
    W8(c.edi + 0x1u, uint8_t((c.ebx & 0xFF)));
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_ClearAnimGoalWeight (0024F550): AnimTree_ClearGoalWeight with the argument's low word in ebx
void G_ClearAnimGoalWeight(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ebx);
    c.ebx = uint32_t(R16(c.esp + 0xCu));
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    CallAt(c, 0x002BE720, 0x0024F564);
    c.esp = c.esp + 0x4u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Turret_AimAtDefault (0024FD40): Turret_UpdateTargetAngles toward zero angles when edx is set, else toward the
// mover state's angles (+0x3C, +0x40) (in: ECX, EDX)
void Turret_AimAtDefault(X86Context& c) {
    c.eax = R32(c.ecx + 0x24Cu);
    c.esp = c.esp - 0x8u;
    if (c.edx != 0) {
        c.xmm[0] = X86Xmm{};
        c.eax = c.esp;
        Push(c, c.eax);
        Push(c, c.ecx);
        W32(c.esp + 0x8u, c.xmm[0].u[0]);
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        CallAt(c, 0x0024E300, 0x0024FD66);
        c.esp = c.esp + 0x10u;
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.eax + 0x3Cu));
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x40u));
    c.eax = c.esp;
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    CallAt(c, 0x0024E300, 0x0024FD89);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Cmd_CheatsOk (00250B30): 1 when cheats are on (0x954F34) and the client alive (+0x350 above 0), else the matching
// print sent to the client and 0 (in: EAX)
void Cmd_CheatsOk(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x954F34u);
    ua = c.ecx;
    Push(c, c.esi);
    if (ua == 0) {
        Push(c, 0x83BD78u);
        goto loc_00250B51;
    }
    c.ecx = R32(c.eax + 0x350u);
    if (int32_t(c.ecx) > 0) goto loc_00250B69;
    Push(c, 0x83BD58u);
loc_00250B51:
    c.esi = R32(c.eax + 0x224u);
    CallAt(c, 0x002A93D0, 0x00250B5C);
    Push(c, c.esi);
    CallAt(c, 0x002BFFD0, 0x00250B62);
    c.esp = c.esp + 0x8u;
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_00250B69:
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
}

// G_GetAnimName (00250D90): the name of the animation record (low word of the argument) in the tree (high word):
// "<non-leaf anim>" with children, the loaded data's name (+0xC), else "<unknown>"
void G_GetAnimName(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = c.eax + c.edx;
    Push(c, c.edi);
    c.edi = c.eax;
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {
        c.eax = 0x832A60u;
        c.edi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x00250DE1);
    }
    c.edi = R32(c.edi + 0x24u);
    ua = c.edi;
    c.eax = c.edi + 0xCu;
    if (ua == 0) {
        c.eax = 0x832AECu;
    }
    c.edi = Pop(c);
    return Ret(c);
}

// G_ClientImpacts (00251920): ClientImpacts with the argument, the entity's touch count (+0x7C) and list (+0x80)
// (in: EAX)
void G_ClientImpacts(X86Context& c) {
    c.edx = R32(c.eax + 0x7Cu);
    c.ecx = c.eax + 0x80u;
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00250BF0, 0x00251935);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_ClearChildGoalWeights (002524F0): AnimTree_ClearChildGoalWeights with the argument's low word in eax and ecx in
// its slot (in: ECX)
void G_ClearChildGoalWeights(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));
    W32(c.esp + 0x4u, c.ecx);
    return Jump(c, 0x002C9A90);
}

// G_ClearGoalWeightBlend (00252500): AnimTree_ClearGoalWeight_r with the blend time xmm0 (0 under 0.001), the
// argument's low word and edx (in: XMM0)
void G_ClearGoalWeightBlend(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ecx);
    LoadSS(c, 1, R32(0x83EB4Cu));
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp, c.xmm[0].u[0]);
    if (fa > fb) {
        c.xmm[0] = X86Xmm{};
        W32(c.esp, c.xmm[0].u[0]);
    }
    c.eax = R32(c.esp);
    c.ecx = uint32_t(R16(c.esp + 0x8u));
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002C3E60, 0x0025252B);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// AnglesToAxisNegRight (002549D0): AnglesToAxis of the argument into eax, then the second (right) vector negated
// (in: EAX)
void AnglesToAxisNegRight(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.eax);
    c.edi = c.eax + 0xCu;
    c.esi = c.eax + 0x18u;
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.eax);
    CallAt(c, 0x002A2AF0, 0x002549E3);
    c.xmm[0] = X86Xmm{};
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);
    W32(c.edi, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);
    c.esp = c.esp + 0x8u;
    W32(c.edi + 0x4u, c.xmm[1].u[0]);
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Vehicle_SetCollmap (002551D0): the vehicle's collision map (by its +0x258 name +0x48) as the entity's brush model,
// contents 0x800000 (0xA00000 with bit 0 of +0x2A0) (in: ESI)
void Vehicle_SetCollmap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x258u);
    c.eax = R32(c.eax + 0x48u);
    Push(c, c.eax);
    CallAt(c, 0x0024C2C0, 0x002551DF);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_00255217;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x6u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_00255217;
    W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x002551FA);
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x1u;
    W32(c.esi + 0x134u, 0x800000u);
    if ((ua & ub) == 0) goto loc_00255217;
    W32(c.esi + 0x134u, 0xA00000u);
loc_00255217:
    return Ret(c);
}

// G_LinkOrVtos (002589B0): with no +0x3B8: on into vtos of the origin +0x140; else state +0x33C set to 2 and the
// entity linked (in: EAX)
void G_LinkOrVtos(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x3B8u);
    if (c.eax == 0) {
        c.eax = c.edi + 0x140u;
        c.edi = Pop(c);
        return Jump(c, 0x002B78B0);
    }
    W32(c.edi + 0x33Cu, 0x2u);
    CallAt(c, 0x002D7FE0, 0x002589D8);
    c.edi = Pop(c);
    return Ret(c);
}

// G_SetEntityAnimState (00258BD0): the two state bytes (+4, +5) from the arguments and +0xBC from xmm0, then the
// entity linked (in: ECX, EAX, XMM0)
void G_SetEntityAnimState(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));
    Push(c, c.edi);
    c.edi = c.eax;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));
    W8(c.edi + 0x5u, uint8_t((c.ecx & 0xFF)));
    W32(c.edi + 0xBCu, c.xmm[0].u[0]);
    CallAt(c, 0x002D7FE0, 0x00258BEE);
    c.edi = Pop(c);
    return Ret(c);
}

// G_TeleportAndLink (00258CC0): TeleportPlayer, then 0x24EBF0 with the argument and the entity, then the entity
// linked (in: EAX)
void G_TeleportAndLink(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x0024EEC0, 0x00258CC8);
    c.eax = R32(c.esp + 0x8u);
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x00258CD3);
    CallAt(c, 0x002D7FE0, 0x00258CD8);
    c.edi = Pop(c);
    return Ret(c);
}

// G_PlayerLeanOffset (00258FD0): PM_LeanOffset of the client's lean (+0x4C) with its view height (+0xA0), 16 and 20
// (in: EAX)
void G_PlayerLeanOffset(X86Context& c) {
    c.eax = R32(c.eax + 0x23Cu);
    c.ecx = R32(c.eax + 0xA0u);
    LoadSS(c, 1, R32(c.eax + 0x4Cu));
    Push(c, 0x41A00000u);
    Push(c, 0x41800000u);
    Push(c, c.ecx);
    CallAt(c, 0x002D9CC0, 0x00258FF1);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_GetAnimRootDelta (0025C850): AnimTree_GetRootDelta of the animation record (low word of the argument) in the
// tree (high word) of 0x95F524
void G_GetAnimRootDelta(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.eax = R32(c.esp + 0x8u);
    c.edx = R32(c.edx + 0x4u);
    Push(c, c.eax);
    c.eax = uint32_t(R16(c.esp + 0x8u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4;
    CallAt(c, 0x002E6650, 0x0025C87F);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_GetAnimRootDeltaBetween (0025C890): AnimTree_GetRootDeltaBetween of the animation record and two times
void G_GetAnimRootDeltaBetween(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.eax = R32(c.esp + 0xCu);
    c.edx = R32(c.edx + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.eax);
    c.eax = uint32_t(R16(c.esp + 0xCu));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4;
    CallAt(c, 0x002E6710, 0x0025C8C4);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// G_ClipToEntity1 (0025D010): SV_ClipToEntity with ecx, eax and 1
void G_ClipToEntity1(X86Context& c) {
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002E8270, 0x0025D019);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_ClipToEntity0 (0025D020): SV_ClipToEntity with ecx, eax and 0
void G_ClipToEntity0(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002E8270, 0x0025D029);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_EntitySightTrace (0025D030): SV_EntitySightTrace with the arguments, edx, eax and 1
void G_EntitySightTrace(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x002E75D0, 0x0025D048);
    c.esp = c.esp + 0x14u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_CapsuleTrace1 (00260140): 0x2E9840 with the arguments, eax and 1
void G_CapsuleTrace1(X86Context& c) {
    c.ecx = R32(c.esp + 0x18u);
    c.edx = R32(c.esp + 0x14u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x10u);
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x14u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x14u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x28u);
    Push(c, c.ecx);
    CallAt(c, 0x002E9840, 0x00260165);
    c.esp = c.esp + 0x18u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_CapsuleTrace0 (00260170): 0x2E9840 with the arguments, eax and 0
void G_CapsuleTrace0(X86Context& c) {
    c.ecx = R32(c.esp + 0x18u);
    c.edx = R32(c.esp + 0x14u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x10u);
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x14u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x14u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x28u);
    Push(c, c.ecx);
    CallAt(c, 0x002E9840, 0x00260195);
    c.esp = c.esp + 0x18u;
    c.ebx = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00202990) { decomp::StringMap_LookupInto(ctx); }
DECOMP_FUNC(002029C0) { decomp::Actor_EntNodeClaimRevoked(ctx); }
DECOMP_FUNC(00202B50) { decomp::Actor_Exposed_FinishUnless9(ctx); }
DECOMP_FUNC(00204360) { decomp::Actor_ShotAtEvent(ctx); }
DECOMP_FUNC(00205130) { decomp::BadPlace_OnPathEvent(ctx); }
DECOMP_FUNC(00205A60) { decomp::Actor_GetRootAnimDelta(ctx); }
DECOMP_FUNC(00205BC0) { decomp::Actor_AdvanceAnimTime(ctx); }
DECOMP_FUNC(00206330) { decomp::Actor_ForgetEntity(ctx); }
DECOMP_FUNC(00209260) { decomp::Actor_PushBlockedAndUpdate(ctx); }
DECOMP_FUNC(00209280) { decomp::Actor_ClearBlockedAndUpdate(ctx); }
DECOMP_FUNC(0020C970) { decomp::Actor_DetachGrenade(ctx); }
DECOMP_FUNC(00210CE0) { decomp::Actor_TrySetTurret(ctx); }
DECOMP_FUNC(00211170) { decomp::Actor_PathTo82C(ctx); }
DECOMP_FUNC(00211180) { decomp::Actor_PathFrom828To82C(ctx); }
DECOMP_FUNC(00212170) { decomp::Actor_PathTo82CForEnt(ctx); }
DECOMP_FUNC(002137E0) { decomp::Actor_GetVisibility(ctx); }
DECOMP_FUNC(00213810) { decomp::Actor_PathTo82CForSelf(ctx); }
DECOMP_FUNC(0021AC50) { decomp::Actor_SetCurrentAndThink(ctx); }
DECOMP_FUNC(0021EA30) { decomp::Actor_UpdateAnimBlend(ctx); }
DECOMP_FUNC(00220D00) { decomp::Pad_GetActiveField20(ctx); }
DECOMP_FUNC(00220D40) { decomp::Pad_GetOtherField50(ctx); }
DECOMP_FUNC(00221050) { decomp::Rumble_Clear(ctx); }
DECOMP_FUNC(00221150) { decomp::Pad_GetState(ctx); }
DECOMP_FUNC(00221190) { decomp::ReturnEcx(ctx); }
DECOMP_FUNC(002226B0) { decomp::Live_Call2931C0Ret1(ctx); }
DECOMP_FUNC(002244E0) { decomp::Sys_InitArchCvars(ctx); }
DECOMP_FUNC(00224910) { decomp::LiveTask_Destruct(ctx); }
DECOMP_FUNC(00224E70) { decomp::Vehicle_FreePhysObjects(ctx); }
DECOMP_FUNC(00224EB0) { decomp::Vehicle_SetDriveParams(ctx); }
DECOMP_FUNC(00224FA0) { decomp::Vehicle_GetScaledSpeed(ctx); }
DECOMP_FUNC(002250E0) { decomp::PhysObj_ResetState(ctx); }
DECOMP_FUNC(002257B0) { decomp::Vehicle_ScaleSteerLimits(ctx); }
DECOMP_FUNC(002257E0) { decomp::Vehicle_GetBodyPose(ctx); }
DECOMP_FUNC(00225940) { decomp::Vehicle_MarkDirtyAndUpdate(ctx); }
DECOMP_FUNC(00225BA0) { decomp::Phys_FreeEntity(ctx); }
DECOMP_FUNC(00225C50) { decomp::Quat_SetIdentity(ctx); }
DECOMP_FUNC(002266F0) { decomp::PhysRagdoll_AllocNext(ctx); }
DECOMP_FUNC(00226830) { decomp::Vehicle_InitPhysics(ctx); }
DECOMP_FUNC(00229910) { decomp::Ragdoll_CalcBasePose(ctx); }
DECOMP_FUNC(00229D10) { decomp::PhysRagdoll_SetOwnerAndBounds(ctx); }
DECOMP_FUNC(0022EB70) { decomp::Ragdoll_UpdateBlend(ctx); }
DECOMP_FUNC(00230310) { decomp::Vehicle_ReleaseRagdollBody(ctx); }
DECOMP_FUNC(002316E0) { decomp::Phys_ApplyDefaultImpulse(ctx); }
DECOMP_FUNC(00234980) { decomp::R_CreateDefaultLightSet(ctx); }
DECOMP_FUNC(002349B0) { decomp::R_IsNotLoadingFrame(ctx); }
DECOMP_FUNC(00234AF0) { decomp::FX_SpawnBool(ctx); }
DECOMP_FUNC(00234B20) { decomp::FX_GetStats(ctx); }
DECOMP_FUNC(00234D50) { decomp::Vec3_ClearTwo(ctx); }
DECOMP_FUNC(00234D70) { decomp::R_FreeLoadingTexture(ctx); }
DECOMP_FUNC(00235730) { decomp::R_TransformPoint(ctx); }
DECOMP_FUNC(002357F0) { decomp::R_RotateVector(ctx); }
DECOMP_FUNC(002359E0) { decomp::MoveTowards(ctx); }
DECOMP_FUNC(00235A70) { decomp::R_IsCurrentFrame(ctx); }
DECOMP_FUNC(00235A90) { decomp::R_StampCurrentFrame(ctx); }
DECOMP_FUNC(00236270) { decomp::R_GetLightRecord(ctx); }
DECOMP_FUNC(00236280) { decomp::R_InverseTransformPoint(ctx); }
DECOMP_FUNC(00236320) { decomp::R_TransformPointByMatrix(ctx); }
DECOMP_FUNC(00236460) { decomp::R_GetSlot38(ctx); }
DECOMP_FUNC(00236480) { decomp::R_HasList20(ctx); }
DECOMP_FUNC(00236490) { decomp::R_HasList20B(ctx); }
DECOMP_FUNC(002364A0) { decomp::R_GetRecordOffset(ctx); }
DECOMP_FUNC(002364B0) { decomp::R_GetMappedRecord(ctx); }
DECOMP_FUNC(00236690) { decomp::ClearWordReturn0(ctx); }
DECOMP_FUNC(002367F0) { decomp::R_AddToList32(ctx); }
DECOMP_FUNC(00236800) { decomp::Clear20Bytes(ctx); }
DECOMP_FUNC(00236860) { decomp::R_SetAmbientBlue(ctx); }
DECOMP_FUNC(00236880) { decomp::R_GetLightSet(ctx); }
DECOMP_FUNC(002368C0) { decomp::R_RelocateLightSet(ctx); }
DECOMP_FUNC(002368F0) { decomp::R_GetFogStart(ctx); }
DECOMP_FUNC(00236910) { decomp::R_GetFogEnd(ctx); }
DECOMP_FUNC(00236930) { decomp::R_GetFogColorBytes(ctx); }
DECOMP_FUNC(00236980) { decomp::R_GetFogColor(ctx); }
DECOMP_FUNC(002369B0) { decomp::R_GetFogMode(ctx); }
DECOMP_FUNC(00236A50) { decomp::R_SetFogStart(ctx); }
DECOMP_FUNC(00236E10) { decomp::R_LinkFreeNode(ctx); }
DECOMP_FUNC(00236E40) { decomp::R_LinkUsedNode(ctx); }
DECOMP_FUNC(00237420) { decomp::R_ScreenshotNameJpg(ctx); }
DECOMP_FUNC(00237460) { decomp::R_ScreenshotNameTga(ctx); }
DECOMP_FUNC(00237B80) { decomp::R_FadeAndSetIndexes(ctx); }
DECOMP_FUNC(00237D60) { decomp::Model_GetNumBones(ctx); }
DECOMP_FUNC(00238180) { decomp::Model_GetField40(ctx); }
DECOMP_FUNC(0023AFE0) { decomp::Clear16Bytes(ctx); }
DECOMP_FUNC(0023B1A0) { decomp::Model_GetField48(ctx); }
DECOMP_FUNC(0023B1B0) { decomp::Model_GetBounds(ctx); }
DECOMP_FUNC(0023B5B0) { decomp::DObj_GetTagIndexOrNone(ctx); }
DECOMP_FUNC(0023B790) { decomp::R_ClearPendingFlag(ctx); }
DECOMP_FUNC(0023BE80) { decomp::DObj_ModelNameForIndex(ctx); }
DECOMP_FUNC(0023BF00) { decomp::DObj_GetModelBounds(ctx); }
DECOMP_FUNC(0023CF90) { decomp::StringMap_LookupInto2(ctx); }
DECOMP_FUNC(00241280) { decomp::SV_ClipToEntity(ctx); }
DECOMP_FUNC(00241F10) { decomp::Stream_RelocateSkeletonPack(ctx); }
DECOMP_FUNC(00243760) { decomp::Effect_Call241200(ctx); }
DECOMP_FUNC(00247320) { decomp::R_AddSceneSurfaces(ctx); }
DECOMP_FUNC(00247B30) { decomp::FX_FadeByDistance(ctx); }
DECOMP_FUNC(00247BC0) { decomp::G_ClearSpawnRecord(ctx); }
DECOMP_FUNC(00247C00) { decomp::G_FreeEntityStrings(ctx); }
DECOMP_FUNC(00247DE0) { decomp::G_EntityLerpField0C(ctx); }
DECOMP_FUNC(00247E20) { decomp::G_EntityLerpField08(ctx); }
DECOMP_FUNC(00248130) { decomp::G_ResetMover(ctx); }
DECOMP_FUNC(00248390) { decomp::FloatBits(ctx); }
DECOMP_FUNC(002486B0) { decomp::G_GetVehicleOwnerEnt(ctx); }
DECOMP_FUNC(002486D0) { decomp::G_EntityByNum(ctx); }
DECOMP_FUNC(00248730) { decomp::Vehicle_DecayTurnRate(ctx); }
DECOMP_FUNC(00248960) { decomp::G_SetDamageState8(ctx); }
DECOMP_FUNC(00248990) { decomp::G_SetEntityMoveState(ctx); }
DECOMP_FUNC(002489B0) { decomp::IsNonZero(ctx); }
DECOMP_FUNC(00248A80) { decomp::G_AdvanceLevelTime(ctx); }
DECOMP_FUNC(00248AC0) { decomp::G_DPrintfDiscard(ctx); }
DECOMP_FUNC(00248B90) { decomp::G_ClearTrajectory(ctx); }
DECOMP_FUNC(00248E50) { decomp::G_SetDamageState5(ctx); }
DECOMP_FUNC(00248EA0) { decomp::G_ClearVec6(ctx); }
DECOMP_FUNC(00249B30) { decomp::G_GetSoundParam14(ctx); }
DECOMP_FUNC(00249B60) { decomp::G_GetSoundParam00(ctx); }
DECOMP_FUNC(0024AC30) { decomp::G_MoverIsActive(ctx); }
DECOMP_FUNC(0024AD60) { decomp::G_InitTrajectory(ctx); }
DECOMP_FUNC(0024B660) { decomp::G_Call296FF0With1(ctx); }
DECOMP_FUNC(0024B670) { decomp::G_GetAnimNoteOffset(ctx); }
DECOMP_FUNC(0024B6C0) { decomp::G_GetAnimNumFrames(ctx); }
DECOMP_FUNC(0024B770) { decomp::G_AnimIsEmpty(ctx); }
DECOMP_FUNC(0024B7B0) { decomp::G_AnimIsLoopingOrEmpty(ctx); }
DECOMP_FUNC(0024B800) { decomp::G_ResetSoundParams(ctx); }
DECOMP_FUNC(0024B840) { decomp::G_SetSoundParam18(ctx); }
DECOMP_FUNC(0024B8A0) { decomp::G_DebugLine(ctx); }
DECOMP_FUNC(0024B8C0) { decomp::G_DebugString(ctx); }
DECOMP_FUNC(0024B8E0) { decomp::G_UnlinkAndClearOwner(ctx); }
DECOMP_FUNC(0024BF40) { decomp::ClipVelocity(ctx); }
DECOMP_FUNC(0024C570) { decomp::G_GetAnimTree(ctx); }
DECOMP_FUNC(0024C770) { decomp::Mat3_RotateInPlace(ctx); }
DECOMP_FUNC(0024D0E0) { decomp::G_DebugLineNoDepth(ctx); }
DECOMP_FUNC(0024D370) { decomp::G_SetGravityBounds(ctx); }
DECOMP_FUNC(0024D530) { decomp::G_GetEntitySentient(ctx); }
DECOMP_FUNC(0024D570) { decomp::G_GetEntitySentientOrPlayer(ctx); }
DECOMP_FUNC(0024D830) { decomp::G_CopyTargetSpawnVars(ctx); }
DECOMP_FUNC(0024D870) { decomp::G_CopyTargetSpawnVarsToEsi(ctx); }
DECOMP_FUNC(0024D930) { decomp::G_ScrNotify(ctx); }
DECOMP_FUNC(0024E140) { decomp::Turret_ClearUser(ctx); }
DECOMP_FUNC(0024E180) { decomp::G_InitGenericHumanTree(ctx); }
DECOMP_FUNC(0024E2C0) { decomp::Turret_SetFiring(ctx); }
DECOMP_FUNC(0024F550) { decomp::G_ClearAnimGoalWeight(ctx); }
DECOMP_FUNC(0024FD40) { decomp::Turret_AimAtDefault(ctx); }
DECOMP_FUNC(00250B30) { decomp::Cmd_CheatsOk(ctx); }
DECOMP_FUNC(00250D90) { decomp::G_GetAnimName(ctx); }
DECOMP_FUNC(00251920) { decomp::G_ClientImpacts(ctx); }
DECOMP_FUNC(002524F0) { decomp::G_ClearChildGoalWeights(ctx); }
DECOMP_FUNC(00252500) { decomp::G_ClearGoalWeightBlend(ctx); }
DECOMP_FUNC(002549D0) { decomp::AnglesToAxisNegRight(ctx); }
DECOMP_FUNC(002551D0) { decomp::Vehicle_SetCollmap(ctx); }
DECOMP_FUNC(002589B0) { decomp::G_LinkOrVtos(ctx); }
DECOMP_FUNC(00258BD0) { decomp::G_SetEntityAnimState(ctx); }
DECOMP_FUNC(00258CC0) { decomp::G_TeleportAndLink(ctx); }
DECOMP_FUNC(00258FD0) { decomp::G_PlayerLeanOffset(ctx); }
DECOMP_FUNC(0025C850) { decomp::G_GetAnimRootDelta(ctx); }
DECOMP_FUNC(0025C890) { decomp::G_GetAnimRootDeltaBetween(ctx); }
DECOMP_FUNC(0025D010) { decomp::G_ClipToEntity1(ctx); }
DECOMP_FUNC(0025D020) { decomp::G_ClipToEntity0(ctx); }
DECOMP_FUNC(0025D030) { decomp::G_EntitySightTrace(ctx); }
DECOMP_FUNC(00260140) { decomp::G_CapsuleTrace1(ctx); }
DECOMP_FUNC(00260170) { decomp::G_CapsuleTrace0(ctx); }
