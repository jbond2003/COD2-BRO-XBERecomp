// Small actor, bad place, ragdoll and vehicle physics helpers: the thin wrappers around the AI's grenade, eye,
// sight and turret code, bad place slots freed, ragdoll bodies and physics freed, and the vehicle physics lists
// walked.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
#include "decomp/decomp.h"

namespace decomp {
namespace {

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }

void Push(X86Context& c, uint32_t v) {
    c.esp -= 4;
    W32(c.esp, v);
}
uint32_t Pop(X86Context& c) {
    const uint32_t v = R32(c.esp);
    c.esp += 4;
    return v;
}
// the game's call: its return address pushed, the callee popping it (and its own arguments when it is ret N)
void CallAt(X86Context& c, uint32_t fn, uint32_t ret) {
    Push(c, ret);
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}
// the game's jmp into another function: it returns to this function's caller
void Jump(X86Context& c, uint32_t fn) {
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}
// ret N
void Ret(X86Context& c, uint32_t n = 0) { c.esp += 4 + n; }
// movss xmm, [mem]: the low lane loaded, the others zero
void LoadSS(X86Context& c, uint32_t i, uint32_t bits) {
    c.xmm[i].u[0] = bits;
    c.xmm[i].u[1] = c.xmm[i].u[2] = c.xmm[i].u[3] = 0;
}
float F(uint32_t a) { return kernel::G<float>(a); }

constexpr uint32_t kHandles = 0x0097A968;   // {entity, serial} for each of the 0x540 handles
constexpr uint32_t kBadPlaces = 0x0098A574; // the bad places, 0x28 bytes each

// Actor_Grenade_Recover / Actor_Grenade_Cower (eax actor): the stationary anim (esi the anim's record), the actor's
// +0x12c set to 1, then 0x203de0
void Actor_GrenadeAnim(X86Context& c, uint32_t anim, uint32_t ret) {
    Push(c, c.esi);
    c.esi = anim;
    W32(c.eax + 0x12C, 1);
    CallAt(c, 0x00203DE0, ret);
    c.esi = Pop(c);
    Ret(c);
}

// Actor_ThinkLinked (entity): +0x328 the next level time; on into 0x2e6490 when the entity has its +0x3cc
void Actor_ThinkLinked(X86Context& c) {
    c.eax = R32(0x0098540C);
    c.ecx = c.eax + 1;
    c.eax = R32(c.esp + 4);
    W32(c.eax + 0x328, c.ecx);
    c.ecx = R32(c.eax + 0x3CC);
    if (c.ecx != 0) return Jump(c, 0x002E6490);
    Ret(c);
}

// Actor_CopyEyeDirection / Actor_GetEyePosition (eax actor, esi out): the eye refreshed (0x2061b0), then the
// three words at `off` copied out
void Actor_CopyEye(X86Context& c, uint32_t off, uint32_t ret) {
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x002061B0, ret);
    c.eax = R32(c.edi + off);
    W32(c.esi, c.eax);
    c.ecx = R32(c.edi + off + 4);
    W32(c.esi + 4, c.ecx);
    c.edx = R32(c.edi + off + 8);
    W32(c.esi + 8, c.edx);
    c.edi = Pop(c);
    Ret(c);
}

// Sentient_EyeOrigin_2 (eax sentient, esi out): Sentient_EyeOrigin (0x2066e0) into a stack copy, then copied out
void Sentient_EyeOrigin_2(X86Context& c) {
    c.esp -= 0x0C;
    c.ecx = c.esp;
    CallAt(c, 0x002066E0, 0x00207D4B);
    for (uint32_t i = 0; i < 3; i++) {
        LoadSS(c, 0, R32(c.esp + i * 4));
        W32(c.esi + i * 4, c.xmm[0].u[0]);
    }
    c.esp += 0x0C;
    Ret(c);
}

// Actor_CanSeePointIgnoringEnt (eax actor, ecx entity, point; ret 4): Actor_CanSeePoint (0x20eb50) with the
// point, the actor's cone (+0x828) and range (+0x82c) and the entity's number (+0x224)
void Actor_CanSeePointIgnoringEnt(X86Context& c) {
    c.ecx = R32(c.ecx + 0x224);
    c.edx = R32(c.eax + 0x82C);
    Push(c, c.ecx);
    c.ecx = R32(c.eax + 0x828);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x0C);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0020EB50, 0x0020EC6F);
    Ret(c, 4);
}

// Actor_CanSeePointDefault (eax actor, point; ret 4): the same with 0 for the entity
void Actor_CanSeePointDefault(X86Context& c) {
    Push(c, c.ecx);
    c.ecx = c.esp;
    W32(c.ecx, 0);
    c.ecx = R32(c.eax + 0x82C);
    c.edx = R32(c.eax + 0x828);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x0C);
    Push(c, c.edx);
    Push(c, c.ecx);
    CallAt(c, 0x0020EB50, 0x0020ECA1);
    Ret(c, 4);
}

// Actor_UpdateVisibilityIfStaleCall (ecx actor, eax maximum age): Actor_UpdateVisibilityIfStale (0x212190) on the
// enemy's sentient (+4, its +0x3c)
void Actor_UpdateVisibilityIfStaleCall(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    c.ecx = R32(c.esi + 4);
    Push(c, c.eax);
    c.eax = R32(c.ecx + 0x3C);
    CallAt(c, 0x00212190, 0x0021383F);
    c.esi = Pop(c);
    Ret(c);
}

// Actor_EventGrenade (eax actor, grenade): 0x213e00 with the grenade unless the actor's entity has flag 0x8000000
// in +0x2a4
void Actor_EventGrenade(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.eax = R32(c.ebx);
    if (c.eax == 0 || (R32(c.eax + 0x2A4) & 0x8000000) == 0) {
        c.eax = R32(c.esp + 8);
        CallAt(c, 0x00213E00, 0x0021404E);
    }
    c.ebx = Pop(c);
    Ret(c);
}

// Sentient_SendPointEventAtSelf (ecx sentient, type; ret 4): 0x214a90 (eax the team's bit) with the entity, the
// type, its origin (+0x140) and 0
void Sentient_SendPointEventAtSelf(X86Context& c) {
    c.edx = R32(c.ecx);
    c.ecx = R32(c.ecx + 4);
    Push(c, 0);
    c.eax = c.edx + 0x140;
    Push(c, c.eax);
    c.eax = 1u << (c.ecx & 31);
    c.ecx = R32(c.esp + 0x0C);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x00214BC0);
    Ret(c, 4);
}

// Actor_Exposed_Resume (edx previous state): 0 from state 9, else on into Actor_Exposed_Start (0x21d300)
void Actor_Exposed_Resume(X86Context& c) {
    if (c.edx != 9) return Jump(c, 0x0021D300);
    c.eax = 0;
    Ret(c);
}

// Actor_UpdateAnimScriptThenMovement (eax actor): the anim script (0x205dd0), then on into the movement (0x21ea60)
void Actor_UpdateAnimScriptThenMovement(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    CallAt(c, 0x00205DD0, 0x0021EBA8);
    c.eax = c.esi;
    c.esi = Pop(c);
    Jump(c, 0x0021EA60);
}

// the bad place of index eax freed: its nodes released (0x2d0db0) while it is of type 1, its type cleared, then on
// into 0x11d660 with its name (ecx)
void BadPlace_FreeAt(X86Context& c, uint32_t ret) {
    if (int32_t(c.eax) < 0) return Ret(c);
    Push(c, c.esi);
    c.esi = (c.eax * 5) << 3;
    c.eax = R8(c.esi + kBadPlaces + 4);
    c.eax -= 1;
    if (c.eax == 0) {
        c.eax = R8(c.esi + kBadPlaces + 5);
        c.edx = R32(0x0095F4F4);
        Push(c, 0xFFFFFFFFu);
        Push(c, c.eax);
        c.ecx = c.esi + kBadPlaces + 8;
        Push(c, c.ecx);
        Push(c, c.edx);
        CallAt(c, 0x002D0DB0, ret);
    }
    W8(c.esi + kBadPlaces + 4, 0);
    c.ecx = c.esi + kBadPlaces;
    c.esi = Pop(c);
    Jump(c, 0x0011D660);
}

// BadPlace_Delete (ebx name): the bad place of that name (0x1fb4e0) freed
void BadPlace_Delete(X86Context& c) {
    CallAt(c, 0x001FB4E0, 0x00205AD5);
    BadPlace_FreeAt(c, 0x00205B07);
}

// the entity of the turret's owner handle (+0x1a0), 0 when stale
uint32_t TurretOwner(X86Context& c, uint32_t turret, uint32_t X86Context::* reg, uint32_t X86Context::* save) {
    c.*reg = R32(turret + 0x1A0);
    c.eax = c.*reg & 0xFFF;
    uint32_t ent = 0;
    if (int32_t(c.eax) < 0x540) {
        Push(c, c.*save);
        c.*save = R32(c.eax * 8 + kHandles + 4);
        c.*reg >>= 12;
        const bool same = c.*reg == c.*save;
        c.*save = Pop(c);
        if (same) ent = R32(c.eax * 8 + kHandles);
    }
    return ent;
}

// Actor_LeaveTurret (esi actor): the turret (+0x136c) released (0x205c00) when the actor is its user, the pointer
// cleared
void Actor_LeaveTurret(X86Context& c) {
    c.eax = R32(c.esi + 0x136C);
    if (c.eax != 0) {
        c.edx = 0;
        c.edx = TurretOwner(c, c.eax, &X86Context::ecx, &X86Context::ebx);
        if (c.edx == R32(c.esi)) {
            Push(c, c.esi);
            CallAt(c, 0x00205C00, 0x00205F31);
            c.esp += 4;
        }
    }
    W32(c.esi + 0x136C, 0);
    Ret(c);
}

// Actor_Turret_Finish (ecx actor): the turret released when the actor is its user
void Actor_Turret_Finish(X86Context& c) {
    c.eax = R32(c.ecx + 0x136C);
    if (c.eax == 0) return Ret(c);
    const uint32_t turret = c.eax;
    c.edx = R32(turret + 0x1A0);
    c.eax = c.edx;
    Push(c, c.esi);
    c.esi = TurretOwner(c, turret, &X86Context::edx, &X86Context::edi);
    const bool user = c.esi == R32(c.ecx);
    c.esi = Pop(c);
    if (user) {
        Push(c, c.ecx);
        CallAt(c, 0x00205C00, 0x00206013);
        c.ecx = Pop(c);
    }
    Ret(c);
}

// Actor_TrimPathFromEye (esi actor): the enemy's eye (Sentient_EyeOrigin 0x2066e0) into a stack copy, then
// Path_TrimToVisiblePoint (0x20c6d0: eax actor, ecx path +0x3c0, xmm4 the range +0x82c) with +0x7a8, the enemy
// entity's number and the eye
void Actor_TrimPathFromEye(X86Context& c) {
    c.eax = R32(c.esi + 4);
    c.eax = R32(c.eax + 0x3C);
    c.esp -= 0x0C;
    c.ecx = c.esp;
    CallAt(c, 0x002066E0, 0x0020D121);
    c.ecx = R32(c.esi + 4);
    c.edx = R32(c.ecx + 0x3C);
    c.eax = R32(c.edx);
    c.eax = R32(c.eax + 0x224);
    LoadSS(c, 4, R32(c.esi + 0x82C));
    c.ecx = c.esp;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.edx = c.esi + 0x7A8;
    Push(c, c.edx);
    c.ecx = c.esi + 0x3C0;
    c.eax = c.esi;
    CallAt(c, 0x0020C6D0, 0x0020D150);
    c.esp += 0x0C;
    Ret(c);
}

// ActorMove_Fly: the move's velocity (+0x10) its delta (+0x34) over the frame time (0x98a4e0), then the slide move
// (0x20ae40) without gravity
void ActorMove_Fly(X86Context& c) {
    c.eax = R32(0x0095F450);
    LoadSS(c, 0, R32(0x0083EB20));
    for (uint32_t i = 0; i < 2; i++) {
        c.xmm[1] = c.xmm[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x0098A4E0);
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x34 + i * 4);
        W32(c.eax + 0x10 + i * 4, c.xmm[1].u[0]);
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x0098A4E0);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x3C);
    Push(c, 0);
    W32(c.eax + 0x18, c.xmm[0].u[0]);
    CallAt(c, 0x0020AE40, 0x0020ED00);
    c.ecx = Pop(c);
    Ret(c);
}

// LiveMgr_PadInput (ecx manager, pad, input; ret 8): on into 0x2220e0 when the Live UI is up (+8) and the pad is
// its pad (+0x44d0) or it takes any (-1); al 0 otherwise
void LiveMgr_PadInput(X86Context& c) {
    c.eax = R32(c.ecx + 8);
    if (c.eax != 0) {
        c.eax = R32(c.ecx + 0x44D0);
        c.edx = R32(c.esp + 4);
        if (c.edx == c.eax || c.eax == 0xFFFFFFFFu) {
            W32(c.esp + 4, c.edx);
            return Jump(c, 0x002220E0);
        }
    }
    c.eax &= 0xFFFFFF00u;
    Ret(c, 8);
}

// PhysRagdoll_FindCapsuleById (ecx ragdoll, edx id): the capsule (+0xbf0 list, +0xc44 count) whose +0x128 is the
// id, or 0
void PhysRagdoll_FindCapsuleById(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0xC44);
    c.eax = c.ecx + 0xBF0;
    c.ecx = c.ecx + c.esi * 4 + 0xBF0;
    while (c.ecx != c.eax) {
        c.esi = R32(c.eax);
        if (R32(c.esi + 0x128) == c.edx) {
            c.eax = R32(c.eax);
            c.esi = Pop(c);
            return Ret(c);
        }
        c.eax += 4;
    }
    c.eax = 0;
    c.esi = Pop(c);
    Ret(c);
}

// Sentient_Free (eax sentient): its claims (0x2b7780, edx the entity) and node (0x200b50) let go, the entity's
// +0x244 cleared, 0x24c5a0 on 0x82fdc0, and the sentient count (0x95f420) one less, kept at +0x5c
void Sentient_Free(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.edx = R32(c.ebx);
    CallAt(c, 0x002B7780, 0x002029DA);
    Push(c, c.ebx);
    CallAt(c, 0x00200B50, 0x002029E0);
    c.eax = R32(c.ebx);
    W32(c.eax + 0x244, 0);
    c.esp += 4;
    c.eax = 0x0082FDC0;
    CallAt(c, 0x0024C5A0, 0x002029F9);
    c.eax = R32(0x0095F420);
    c.eax -= 1;
    W32(c.ebx + 0x5C, c.eax);
    W32(0x0095F420, c.eax);
    c.ebx = Pop(c);
    Ret(c);
}

// Actor_Grenade_Suspend (ecx actor): when the actor holds its grenade (+0x1310, the grenade's +0x378), the
// grenade put down (0x209070, 0x2d7fe0) if it is flagged (+0xd4 bit 0), and the hold cleared
void Actor_Grenade_Suspend(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi + 0x1310);
    if (c.eax != 0) {
        c.ecx = R32(c.eax + 0x378);
        if (c.ecx == R32(c.esi)) {
            if (R8(c.eax + 0xD4) & 1) {
                Push(c, c.edi);
                c.edi = c.esi;
                CallAt(c, 0x00209070, 0x0020F838);
                c.edi = R32(c.esi + 0x1310);
                CallAt(c, 0x002D7FE0, 0x0020F843);
                c.edi = Pop(c);
            }
            c.edx = R32(c.esi + 0x1310);
            W32(c.edx + 0x378, 0);
        }
    }
    c.esi = Pop(c);
    Ret(c);
}

// Actor_UpdateSightAndSelectEnemy (eax actor, arg; ret 4): 0x200050 when the actor has +0x12a0, the sight
// (0x2135d0), then the enemy selected (0x2185c0)
void Actor_UpdateSightAndSelectEnemy(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.ecx = R32(c.esi + 0x12A0);
    if (c.ecx != 0) CallAt(c, 0x00200050, 0x0021AA62);
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x0021AA68);
    c.eax = R32(c.esp + 8);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x0021AA73);
    c.esi = Pop(c);
    Ret(c, 4);
}

// Actor_HasPathToGoal (esi actor): 0 when +0x7df is set; else the path found (0x21a180) and 1 when it has points
// (+0x740 above 0)
void Actor_HasPathToGoal(X86Context& c) {
    c.eax = (c.eax & 0xFFFFFF00u) | R8(c.esi + 0x7DF);
    if ((c.eax & 0xFF) == 0) {
        Push(c, 1);
        Push(c, 1);
        Push(c, 0);
        c.eax = c.esi;
        CallAt(c, 0x0021A180, 0x0021B377);
        if (kernel::G<int16_t>(c.esi + 0x740) > 0) {
            c.eax = 1;
            return Ret(c);
        }
    }
    c.eax = 0;
    Ret(c);
}

// VehiclePhys_Destroy (esi): its two physics objects freed (0xb56e0 for +0x34, 0xb5710 for +0x30), then on into
// the pool's free (0x2b300, ecx the pool 0x8fe0d0)
void VehiclePhys_Destroy(X86Context& c) {
    c.eax = R32(c.esi + 0x34);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000B56E0, 0x0022552D);
        c.esp += 4;
        W32(c.esi + 0x34, 0);
    }
    c.eax = R32(c.esi + 0x30);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000B5710, 0x00225544);
        c.esp += 4;
        W32(c.esi + 0x30, 0);
    }
    c.eax = c.esi;
    c.ecx = 0x008FE0D0;
    Jump(c, 0x0002B300);
}

// PhysRagdoll_DestroyBodies (edi ragdoll): 0xb3640, then each of its 10 bodies (+0x28 list) freed (0xb56e0)
void PhysRagdoll_DestroyBodies(X86Context& c) {
    Push(c, c.esi);
    c.ecx = c.edi;
    CallAt(c, 0x000B3640, 0x00225A08);
    c.esi = 0;
    do {
        c.eax = R32(c.edi + 0x28);
        c.eax = R32(c.esi + c.eax);
        if (c.eax != 0) {
            Push(c, c.eax);
            CallAt(c, 0x000B56E0, 0x00225A20);
            c.esp += 4;
        }
        c.esi += 4;
    } while (int32_t(c.esi) < 0x28);
    c.esi = Pop(c);
    Ret(c);
}

// Ragdoll_RemoveBody (eax body, esi ragdoll): 0x225250, 0x226120 (edx the body) on +0x1010, then 0xb34a0
void Ragdoll_RemoveBody(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = c.eax;
    CallAt(c, 0x00225250, 0x00226208);
    c.eax = c.esi + 0x1010;
    Push(c, c.eax);
    c.edx = c.ebx;
    CallAt(c, 0x00226120, 0x00226216);
    Push(c, c.ebx);
    c.ecx = c.esi;
    CallAt(c, 0x000B34A0, 0x0022621E);
    c.ebx = Pop(c);
    Ret(c);
}

// a list of pointers (count at `count`, from `list`) walked, fn on each in eax
void ForEachEax(X86Context& c, uint32_t list, uint32_t count, uint32_t fn, uint32_t ret) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(count);
    c.esi = list;
    c.edi = c.edi * 4 + list;
    while (c.edi != c.esi) {
        c.eax = R32(c.esi);
        CallAt(c, fn, ret);
        c.esi += 4;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    Ret(c);
}

// Ragdoll_FreePhysics (esi ragdoll): its physics (+0x568) let go (0xb3690, 0x22c0f0 on the entity, 0x2b0a0 into
// the pool 0x8f0470), the pointer and the entity's +0x294 cleared
void Ragdoll_FreePhysics(X86Context& c, uint32_t r1, uint32_t r2, uint32_t r3) {
    c.ecx = R32(c.esi + 0x568);
    if (c.ecx == 0) return;
    Push(c, c.edi);
    c.edi = R32(c.esi);
    CallAt(c, 0x000B3690, r1);
    Push(c, c.edi);
    CallAt(c, 0x0022C0F0, r2);
    c.eax = R32(c.esi + 0x568);
    c.ecx = 0x008F0470;
    CallAt(c, 0x0002B0A0, r3);
    c.eax = R32(c.esi);
    W32(c.esi + 0x568, 0);
    W8(c.eax + 0x294, 0);
    c.edi = Pop(c);
}

// Ragdoll_UpdateFromEntity (esi ragdoll, time; ret 4): the entity's pose (0x2de120) into an aligned stack block,
// 0x22c760 (xmm0 the time), then 0xb31f0 with the physics when there is one
void Ragdoll_UpdateFromEntity(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp &= 0xFFFFFFF0u;
    c.esp -= 0x40;
    c.ecx = R32(c.esi);
    c.eax = c.esp;
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002DE120, 0x002302E5);
    LoadSS(c, 0, R32(c.ebp + 8));
    Push(c, c.esi);
    CallAt(c, 0x0022C760, 0x002302F0);
    c.ecx = R32(c.esi + 0x568);
    if (c.ecx != 0) CallAt(c, 0x000B31F0, 0x002302FF);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    Ret(c, 4);
}

// PhysRagdoll_BuildAndReset (esi ragdoll, eax): +0x1d34 set, built (0x231860), its times reset (+0x1d40 0, +0x1d44
// 1.0), 0xb3050, then +0x1d3c and +0x1d38 cleared
void PhysRagdoll_BuildAndReset(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    W32(c.esi + 0x1D34, c.eax);
    CallAt(c, 0x00231860, 0x0023433D);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x1D40, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x0083EB24));
    c.ecx = c.esi;
    W32(c.esi + 0x1D44, c.xmm[0].u[0]);
    CallAt(c, 0x000B3050, 0x0023435F);
    c.xmm[0] = X86Xmm{};
    W8(c.esi + 0x1D3C, 0);
    W32(c.esi + 0x1D38, c.xmm[0].u[0]);
    Ret(c);
}

// VehiclePhys_GetOrCreate (esi entity): the vehicle's physics (+0x248, its +0x300), made (0x2b2c0 from the pool
// 0x8fe0d0, set up by 0x233c40) when it has none
void VehiclePhys_GetOrCreate(X86Context& c) {
    c.eax = R32(c.esi + 0x248);
    c.eax = R32(c.eax + 0x300);
    if (c.eax != 0) return Ret(c);
    Push(c, c.ebx);
    c.edx = 0x008FE0D0;
    CallAt(c, 0x0002B2C0, 0x0023457B);
    c.ebx = c.eax;
    c.eax = c.esi;
    CallAt(c, 0x00233C40, 0x00234584);
    c.ecx = R32(c.esi + 0x248);
    W32(c.ecx + 0x300, c.ebx);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    Ret(c);
}

// VehiclePhys_ApplyDriveInputsAll (arg): 0x2341f0 (eax the vehicle, the argument) on each vehicle physics
// (0x8fe0b0, count 0x8fe0c4)
void VehiclePhys_ApplyDriveInputsAll(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x008FE0C4);
    c.esi = 0x008FE0B0;
    c.edi = c.edi * 4 + 0x008FE0B0;
    if (c.edi != c.esi) {
        Push(c, c.ebx);
        c.ebx = R32(c.esp + 0x10);
        do {
            c.eax = R32(c.esi);
            Push(c, c.ebx);
            CallAt(c, 0x002341F0, 0x002348C8);
            c.esi += 4;
        } while (c.esi != c.edi);
        c.ebx = Pop(c);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00204320) { decomp::Actor_GrenadeAnim(ctx, 0x00987BD8, 0x00204335); }
DECOMP_FUNC(00204340) { decomp::Actor_GrenadeAnim(ctx, 0x00987BC8, 0x00204355); }
DECOMP_FUNC(00206300) { decomp::Actor_ThinkLinked(ctx); }
DECOMP_FUNC(00206550) { decomp::Actor_CopyEye(ctx, 0x1C0, 0x00206558); }
DECOMP_FUNC(00206580) { decomp::Actor_CopyEye(ctx, 0x1B4, 0x00206588); }
DECOMP_FUNC(00207D40) { decomp::Sentient_EyeOrigin_2(ctx); }
DECOMP_FUNC(0020EC50) { decomp::Actor_CanSeePointIgnoringEnt(ctx); }
DECOMP_FUNC(0020EC80) { decomp::Actor_CanSeePointDefault(ctx); }
DECOMP_FUNC(00213830) { decomp::Actor_UpdateVisibilityIfStaleCall(ctx); }
DECOMP_FUNC(00214030) { decomp::Actor_EventGrenade(ctx); }
DECOMP_FUNC(00214BA0) { decomp::Sentient_SendPointEventAtSelf(ctx); }
DECOMP_FUNC(0021E7B0) { decomp::Actor_Exposed_Resume(ctx); }
DECOMP_FUNC(0021EBA0) { decomp::Actor_UpdateAnimScriptThenMovement(ctx); }
DECOMP_FUNC(00205760) { decomp::BadPlace_FreeAt(ctx, 0x00205792); }
DECOMP_FUNC(00205AD0) { decomp::BadPlace_Delete(ctx); }
DECOMP_FUNC(00205EF0) { decomp::Actor_LeaveTurret(ctx); }
DECOMP_FUNC(00205FD0) { decomp::Actor_Turret_Finish(ctx); }
DECOMP_FUNC(0020D110) { decomp::Actor_TrimPathFromEye(ctx); }
DECOMP_FUNC(0020ECB0) { decomp::ActorMove_Fly(ctx); }
DECOMP_FUNC(002227F0) { decomp::LiveMgr_PadInput(ctx); }
DECOMP_FUNC(00224FC0) { decomp::PhysRagdoll_FindCapsuleById(ctx); }
DECOMP_FUNC(002029D0) { decomp::Sentient_Free(ctx); }
DECOMP_FUNC(0020F810) { decomp::Actor_Grenade_Suspend(ctx); }
DECOMP_FUNC(0021AA50) { decomp::Actor_UpdateSightAndSelectEnemy(ctx); }
DECOMP_FUNC(0021B360) { decomp::Actor_HasPathToGoal(ctx); }
DECOMP_FUNC(00225520) { decomp::VehiclePhys_Destroy(ctx); }
DECOMP_FUNC(00225A00) { decomp::PhysRagdoll_DestroyBodies(ctx); }
DECOMP_FUNC(00226200) { decomp::Ragdoll_RemoveBody(ctx); }
// VehiclePhys_DebugDrawAll: 0x226950 on each vehicle physics in the debug list (0x8feb70, count 0x8feb9c)
DECOMP_FUNC(00228BC0) { decomp::ForEachEax(ctx, 0x008FEB70, 0x008FEB9C, 0x00226950, 0x00228BDF); }
DECOMP_FUNC(0022FB30) {
    decomp::Ragdoll_FreePhysics(ctx, 0x0022FB42, 0x0022FB48, 0x0022FB58);
    decomp::Ret(ctx);
}
DECOMP_FUNC(002302D0) { decomp::Ragdoll_UpdateFromEntity(ctx); }
// Phys_RagdollStepCallback: Ragdoll_CollideAll (0x233b80), then on into 0x22a0b0
DECOMP_FUNC(00233C30) {
    decomp::CallAt(ctx, 0x00233B80, 0x00233C35);
    decomp::Jump(ctx, 0x0022A0B0);
}
DECOMP_FUNC(00234330) { decomp::PhysRagdoll_BuildAndReset(ctx); }
DECOMP_FUNC(00234560) { decomp::VehiclePhys_GetOrCreate(ctx); }
DECOMP_FUNC(002348A0) { decomp::VehiclePhys_ApplyDriveInputsAll(ctx); }
// Ragdoll_Free (esi ragdoll): its physics freed, then on into the pool's free (0x2afb0, ecx the pool 0x8dfde0)
DECOMP_FUNC(002348E0) {
    decomp::Ragdoll_FreePhysics(ctx, 0x002348F2, 0x002348F8, 0x00234908);
    ctx.eax = ctx.esi;
    ctx.ecx = 0x008DFDE0;
    decomp::Jump(ctx, 0x0002AFB0);
}
