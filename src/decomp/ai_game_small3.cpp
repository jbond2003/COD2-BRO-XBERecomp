// Small actor, sentient, path, player, vehicle and game entity helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/ai_game_small3.h).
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

// SP_info_grenade_hint (00202A70): spawn - the entity's origin becomes a grenade hint (0x0095ee20, at most 128);
// entity freed.
void SP_info_grenade_hint(X86Context& c) {
    c.edx = R32(0x985FD4u);
    if (c.edx >= 0x80u) {
        Push(c, 0x80u);
        Push(c, 0x83D0CCu);
        CallAt(c, 0x00248AF0, 0x00202A8D);
        c.edx = R32(0x985FD4u);
        c.esp = c.esp + 0x8u;
    }
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x140u);
    c.eax = c.edx + c.edx * 2;
    c.eax = c.eax << 2u;
    W32(c.eax + 0x95EE20u, c.esi);
    c.esi = R32(c.ecx + 0x144u);
    W32(c.eax + 0x95EE24u, c.esi);
    c.esi = R32(c.ecx + 0x148u);
    c.edx = c.edx + 1u;
    Push(c, 0x0u);
    Push(c, c.ecx);
    W32(c.eax + 0x95EE28u, c.esi);
    W32(0x985FD4u, c.edx);
    CallAt(c, 0x002BE420, 0x00202AD4);
    c.esp = c.esp + 0x8u;
    c.esi = Pop(c);
    return Ret(c);
}

// Sentient_TakeNodeClaim (002048C0): EAX other sentient, EBX sentient: claims the other's node (+0x48).
void Sentient_TakeNodeClaim(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x48u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_0020492F;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0020492F;
    c.edx = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_0020492F;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    ua = c.eax;
    Push(c, c.esi);
    c.esi = c.eax;
    if (ua != 0) {
        Push(c, c.edi);
        c.edi = c.ebx + 0x48u;
        c.eax = c.edi;
        CallAt(c, 0x00014480, 0x00204907);
        if ((c.eax & 0xFF) != 0) {
            c.eax = c.edi;
            CallAt(c, 0x002BA010, 0x00204912);
            c.edx = c.eax;
            CallAt(c, 0x002BA2A0, 0x00204919);
        }
        c.eax = c.ebx;
        CallAt(c, 0x002CABF0, 0x00204920);
        SetLow16(c.eax, uint32_t(R16(c.esi)));
        W16(c.edi, uint16_t((c.eax & 0xFFFF)));
        SetLow16(c.ecx, uint32_t(R16(c.esi)));
        W16(c.ebx + 0x50u, uint16_t((c.ecx & 0xFFFF)));
        c.edi = Pop(c);
    }
    c.esi = Pop(c);
loc_0020492F:
    return Ret(c);
}

// Actor_Grenade_CoverAttack (00204F80): (actor in EAX): grenade state: cower without an enemy, else the cover
// attack anim.
void Actor_Grenade_CoverAttack(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.ecx + 0x3Cu);
    if (c.edx == 0) {
        W32(c.eax + 0x28u, 0x25Au);
        c.edx = R32(0x98540Cu);
        c.edx = c.edx + 1u;
        W32(c.eax + 0x2Cu, c.edx);
        c.ecx = R32(0x98540Cu);
        Push(c, c.esi);
        c.ecx = c.ecx + 0x1F5u;
        c.esi = 0x987BC8u;
        W32(c.eax + 0x34u, c.ecx);
        W32(c.eax + 0x12Cu, 0x1u);
        CallAt(c, 0x00203DE0, 0x00204FBF);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(c.eax + 0x280u);
    ua = c.ecx;
    c.edx = R32(c.eax + 0x820u);
    W32(c.eax + 0x12Cu, 0x3u);
    W32(c.eax + 0x254u, c.edx);
    if (ua != 0) {
        W32(c.eax + 0x27Cu, c.ecx);
        W8(c.eax + 0x285u, uint8_t(0x1u));
        return Ret(c);
    }
    W32(c.eax + 0x27Cu, 0x4u);
    W8(c.eax + 0x285u, uint8_t(0x1u));
    return Ret(c);
}

// Sentient_GetLaggedEyeOrigin (00207C00): EAX sentient, ECX out, ESI out time: a player's eye one frame back, else
// the eye now.
void Sentient_GetLaggedEyeOrigin(X86Context& c) {
    c.edx = R32(c.eax);
    Push(c, c.edi);
    c.edi = R32(c.edx + 0x23Cu);
    if (c.edi != 0) {
        c.edx = R32(0x95F428u);
        c.edx = c.edx - 1u;
        if (int32_t(c.edx) < 0) {
            c.edx = 0x1u;
        }
        c.eax = c.edx + c.edx * 2;
        c.eax = c.eax << 2u;
        c.edi = R32(c.eax + 0x95F42Cu);
        W32(c.ecx, c.edi);
        c.edi = R32(c.eax + 0x95F430u);
        W32(c.ecx + 0x4u, c.edi);
        c.eax = R32(c.eax + 0x95F434u);
        W32(c.ecx + 0x8u, c.eax);
        c.ecx = R32(c.edx * 4 + 0x95F444u);
        W32(c.esi, c.ecx);
        c.edi = Pop(c);
        return Ret(c);
    }
    CallAt(c, 0x002066E0, 0x00207C4B);
    c.edx = R32(0x98540Cu);
    W32(c.esi, c.edx);
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_Grenade_Grab (002091E0): ESI actor: grabs a grenade (attach / detach the model, the grenade stops, owner
// set).
void Actor_Grenade_Grab(X86Context& c) {
    c.eax = R32(c.esi + 0x1310u);
    c.ecx = uint32_t(R8(c.eax + 0x3u));
    c.edx = R32(0x95F4D8u);
    c.eax = R32(c.edx + c.ecx * 4);
    c.ecx = R32(c.esi);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x57Cu);
    Push(c, 0x831E14u);
    Push(c, c.edi);
    Push(c, c.ecx);
    CallAt(c, 0x002E9230, 0x00209208);
    Push(c, 0x0u);
    Push(c, 0x831E14u);
    Push(c, c.edi);
    c.edi = R32(c.esi);
    c.ecx = c.ecx | 0xFFFFFFFFu;
    CallAt(c, 0x002E9370, 0x0020921A);
    c.edx = R32(c.esi + 0x1310u);
    W32(c.esi + 0x12Cu, 0x3u);
    W32(c.edx + 0x14u, 0x0u);
    c.eax = R32(c.esi + 0x1310u);
    W32(c.eax + 0xD4u, R32(c.eax + 0xD4u) | 0x1u);
    c.eax = R32(c.esi);
    c.eax = R32(c.eax + 0x224u);
    c.ecx = R32(c.esi + 0x1310u);
    c.esp = c.esp + 0x18u;
    W32(c.ecx + 0x2B0u, c.eax);
    c.edi = Pop(c);
    return Ret(c);
}

// Path_Route (0020C820): (EAX goal point, stack path, team, start node, two search arguments; ret 0x14): a route
// from `start` to the node nearest the goal.
void Path_Route(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x18u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x0020C84D);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x14);
    }
    c.ecx = R32(c.esp + 0x214u);
    W32(c.esp + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x21Cu);
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x21Cu);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x218u);
    Push(c, 0x1u);
    Push(c, c.esi);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x220u);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x001FDA90, 0x0020C897);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x14);
}

// Actor_CanShootEnemy (0020EAF0): (EAX actor): a clear shot from the muzzle at the sentient's enemy.
void Actor_CanShootEnemy(X86Context& c) {
    c.esp = c.esp - 0x18u;
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    c.ecx = c.esp + 0x4u;
    CallAt(c, 0x002066E0, 0x0020EB05);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBB8u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x00206080, 0x0020EB25);
    if (c.eax == 0) {
        c.edi = Pop(c);
        c.esp = c.esp + 0x18u;
        return Ret(c);
    }
    Push(c, c.edi);
    c.eax = c.esp + 0x14u;
    c.ecx = c.esp + 0x8u;
    CallAt(c, 0x0020A140, 0x0020EB3C);
    c.edi = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Actor_Grenade_Finish (0020F7A0): / 0x0020f810 (EDX next state, ECX actor): grenade state finish / suspend - the
// held grenade released.
void Actor_Grenade_Finish(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    ua = c.edx; ub = 0x1u;
    Push(c, c.esi);
    c.esi = c.ecx;
    if (ua != ub) {
        c.ecx = R32(c.esi + 0x4u);
        W16(c.esp + 0x4u, uint16_t(0x0u));
        c.eax = R32(c.esp + 0x4u);
        Push(c, c.eax);
        Push(c, c.ecx);
        CallAt(c, 0x00200960, 0x0020F7BE);
    }
    c.eax = R32(c.esi + 0x1310u);
    if (c.eax == 0) goto loc_0020F7FF;
    c.edx = R32(c.eax + 0x378u);
    if (c.edx != R32(c.esi)) goto loc_0020F7FF;
    if ((uint32_t(R8(c.eax + 0xD4u)) & 0x1u) != 0) {
        Push(c, c.edi);
        c.edi = c.esi;
        CallAt(c, 0x00209070, 0x0020F7E3);
        c.edi = R32(c.esi + 0x1310u);
        CallAt(c, 0x002D7FE0, 0x0020F7EE);
        c.edi = Pop(c);
    }
    c.eax = R32(c.esi + 0x1310u);
    W32(c.eax + 0x378u, 0x0u);
loc_0020F7FF:
    c.esi = Pop(c);
    return Jump(c, 0x0020F800);
}

// Actor_UpdateVisibilityIfNeeded (00212060): (ESI actor, EDI sentient; stack cone cos, max squared distance,
// maximum age; ret 12; XMM0).
void Actor_UpdateVisibilityIfNeeded(X86Context& c) {
    c.edx = R32(0x985378u);
    c.ecx = c.edi;
    c.ecx = c.ecx - c.edx;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 4u;
    c.ecx = c.eax + c.esi * 1 + 0x850u;
    c.eax = R32(c.ecx + 0x8u);
    if (c.eax == 0) goto loc_002120D1;
    c.edx = R32(c.esp + 0xCu);
    c.eax = c.eax + c.edx;
    if (int32_t(c.eax) < int32_t(R32(0x98540Cu))) goto loc_002120D1;
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_002120D1;
    LoadSS(c, 0, R32(c.esi + 0x828u));
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x4u))) goto loc_002120D1;
    LoadSS(c, 0, R32(c.esi + 0x82Cu));
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x8u))) goto loc_002120D1;
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    return Ret(c, 0xC);
loc_002120D1:
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.eax = c.esi;
    CallAt(c, 0x00210D10, 0x002120E5);
    c.ebx = Pop(c);
    return Ret(c, 0xC);
}

// Actor_UpdateVisibilityIfStale (00212190): (EAX sentient, ESI actor; stack maximum age; ret 4; XMM0).
void Actor_UpdateVisibilityIfStale(X86Context& c) {
    c.edx = R32(0x985378u);
    Push(c, c.edi);
    c.edi = c.eax;
    c.ecx = c.edi;
    c.ecx = c.ecx - c.edx;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 4u;
    c.ecx = c.eax + c.esi * 1 + 0x850u;
    c.eax = R32(c.ecx + 0x8u);
    if (c.eax == 0) goto loc_002121D9;
    c.edx = R32(c.esp + 0x8u);
    c.eax = c.eax + c.edx;
    if (int32_t(c.eax) < int32_t(R32(0x98540Cu))) goto loc_002121D9;
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.edi = Pop(c);
    return Ret(c, 0x4);
loc_002121D9:
    c.eax = R32(c.esi + 0x82Cu);
    c.edi = R32(c.edi);
    c.ecx = R32(c.esi + 0x828u);
    Push(c, c.ebx);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ebx = c.edi;
    c.eax = c.esi;
    CallAt(c, 0x00210D10, 0x002121F3);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    return Ret(c, 0x4);
}

// Actor_Death_Start (00212990): (ECX actor): death state Start.
void Actor_Death_Start(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = c.ecx;
    if (R32(c.edi + 0x278u) == 0x8u) goto loc_002129F9;
    c.eax = R32(c.edi);
    c.ecx = R32(c.eax + 0x3CCu);
    if (c.ecx != 0) goto loc_002129F9;
    Push(c, c.esi);
    c.esi = R32(0x98540Cu);
    c.edx = c.edi + 0x198u;
    CallAt(c, 0x002AD810, 0x002129BA);
    ua = c.eax;
    c.esi = Pop(c);
    if (ua != 0) goto loc_002129F9;
    c.ecx = R32(0x98540Cu);
    c.xmm[0] = X86Xmm{};
    Push(c, c.eax);
    c.eax = R32(c.edi);
    W32(c.edi + 0x19Cu, c.ecx);
    W32(c.edx, 0x1u);
    W32(c.edi + 0x1A0u, 0x1F4u);
    W32(c.edi + 0x1A8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1ACu, c.xmm[0].u[0]);
    CallAt(c, 0x00211DB0, 0x002129F6);
    c.esp = c.esp + 0x4u;
loc_002129F9:
    W32(c.edi + 0x28u, 0x190u);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 1u;
    W32(c.edi + 0x2Cu, c.edx);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1F5u;
    W32(c.edi + 0x34u, c.eax);
    c.eax = 0u;
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_Pain_Finish (00218850): (ECX actor; state Finish): sends the pending pain event.
void Actor_Pain_Finish(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi);
    c.ecx = R32(c.eax + 0x374u);
    if (c.ecx != 0) {
        c.ecx = R32(c.esi + 0x4u);
        c.edx = R32(c.ecx);
        c.ecx = R32(c.ecx + 0x4u);
        Push(c, 0x0u);
        c.eax = c.edx + 0x140u;
        Push(c, c.eax);
        c.eax = 0x1u;
        c.eax = c.eax << (c.ecx & 31);
        Push(c, 0x5u);
        Push(c, c.edx);
        CallAt(c, 0x00214A90, 0x0021887F);
        c.ecx = R32(c.esi);
        W32(c.ecx + 0x374u, 0x0u);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// Path_RouteNearPoint (00218E50): (EAX point; stack path, team, a3, a4, a5; ret 0x14): a route near a point.
void Path_RouteNearPoint(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x18u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218E7D);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x14);
    }
    c.ecx = R32(c.esp + 0x21Cu);
    LoadSS(c, 0, R32(c.esp + 0x218u));
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x218u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x214u);
    Push(c, 0x0u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x224u);
    Push(c, c.esi);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    CallAt(c, 0x002176B0, 0x00218ECB);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x14);
}

// Path_RouteAwayFromGrenade (00219100): (EAX start point, EBX path; stack team, grenade point, radius, a4; ret
// 0x10).
void Path_RouteAwayFromGrenade(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.eax;
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x1Cu;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x0021912E);
    c.edi = c.eax;
    c.esp = c.esp + 0x18u;
    if (c.edi == 0) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x10);
    }
    c.edx = R32(c.esp + 0x21Cu);
    c.eax = R32(c.esp + 0x218u);
    c.ecx = R32(c.esp + 0x210u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x21Cu);
    Push(c, c.ecx);
    CallAt(c, 0x00219030, 0x00219166);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x10);
}

// Actor_AnimMove (002198A0): (EDI actor, EAX; stack run flag; ret 4): run, walk or stationary animation by
// Actor_AvoidOthers.
void Actor_AnimMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.eax);
    c.eax = c.edi;
    CallAt(c, 0x00214C80, 0x002198A8);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua != ub) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) {
            c.eax = c.eax - 1u;
            if (c.eax == 0) goto loc_002198DE;
            return Ret(c, 0x4);
        }
        Push(c, c.esi);
        c.esi = 0x987BB8u;
        c.eax = c.edi;
        CallAt(c, 0x00203DE0, 0x002198C3);
        c.esi = Pop(c);
        return Ret(c, 0x4);
    }
    c.eax = R32(c.esp + 0x4u);
    if (c.eax == 0) goto loc_002198DE;
    W32(c.esp + 0x4u, 0x987BB8u);
    c.eax = c.edi;
    return Jump(c, 0x00201A10);
loc_002198DE:
    W32(c.esp + 0x4u, 0x987BB8u);
    c.eax = c.edi;
    return Jump(c, 0x00201A80);
}

// Actor_Grenade_Start (002207A0): (ECX actor; state Start): grenade reaction time and distance reaction.
void Actor_Grenade_Start(X86Context& c) {
    c.eax = R32(c.ecx + 0x1310u);
    if (c.eax == 0) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.eax = R32(0x8D5A70u);
    c.edx = R32(0x98540Cu);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    c.eax = c.eax + 0x269EC3u;
    W32(0x8D5A70u, c.eax);
    c.eax = c.eax >> 17u;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x3E8u));
    c.eax = uint32_t(int32_t(c.eax) >> 15u);
    Push(c, c.edi);
    c.eax = c.eax + c.edx;
    c.edi = c.ecx;
    W32(c.ecx + 0x1318u, c.eax);
    CallAt(c, 0x0021F790, 0x002207E7);
    c.eax = 0u;
    c.edi = Pop(c);
    return Ret(c);
}

// Sys_QueEvent (00222FA0): (time in EAX): Q3's Sys_QueEvent; a full queue drops (and Z_Frees) the oldest event.
void Sys_QueEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95E7F4u);
    c.edx = R32(0x95EE04u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.ecx;
    c.eax = c.eax & 0x3Fu;
    c.ecx = c.ecx - c.edx;
    ua = c.ecx; ub = 0x40u;
    c.esi = c.eax + c.eax * 2;
    c.esi = c.esi * 8 + 0x95E800u;
    if (int32_t(ua) >= int32_t(ub)) {
        c.eax = R32(c.esi + 0x14u);
        if (c.eax != 0) {
            Push(c, c.eax);
            CallAt(c, 0x000428D0, 0x00222FD3);
            c.esp = c.esp + 0x4u;
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);
    }
    c.ecx = R32(0x95E7F4u);
    c.ecx = c.ecx + 1u;
    ua = c.edi;
    W32(0x95E7F4u, c.ecx);
    if (ua == 0) {
        CallAt(c, 0x002B1CA0, 0x00222FF2);
        c.edi = c.eax;
    }
    c.eax = R32(c.esp + 0xCu);
    c.ecx = R32(c.esp + 0x10u);
    c.edx = R32(c.esp + 0x14u);
    W32(c.esi + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x18u);
    W32(c.esi + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x1Cu);
    W32(c.esi, c.edi);
    c.edi = Pop(c);
    W32(c.esi + 0xCu, c.edx);
    W32(c.esi + 0x10u, c.eax);
    W32(c.esi + 0x14u, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// Phys_SetSegment (00225070): ECX a, EAX b, XMM0 radius -> stack out (a, b, radius).
void Phys_SetSegment(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.ecx);
    c.esi = c.edx;
    W32(c.esi, c.edi);
    c.edi = R32(c.ecx + 0x4u);
    W32(c.esi + 0x4u, c.edi);
    c.edi = R32(c.ecx + 0x8u);
    W32(c.esi + 0x8u, c.edi);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.esi + 0xCu, c.ecx);
    c.esi = R32(c.eax);
    c.ecx = c.edx + 0x10u;
    W32(c.ecx, c.esi);
    c.esi = R32(c.eax + 0x4u);
    W32(c.ecx + 0x4u, c.esi);
    c.esi = R32(c.eax + 0x8u);
    W32(c.ecx + 0x8u, c.esi);
    c.eax = R32(c.eax + 0xCu);
    c.edi = Pop(c);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.edx + 0x20u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// PhysRagdoll_TakeBody (002263C0): EDX ragdoll, EDI id: the next free capsule.
void PhysRagdoll_TakeBody(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.edx + 0xC44u);
    ua = c.ecx; ub = 0xAu;
    Push(c, c.esi);
    if (int32_t(ua) >= int32_t(ub)) {
        c.esi = 0u;
        CallAt(c, 0x00042460, 0x002263D3);
        W32(c.esi + 0x128u, c.edi);
        c.eax = c.esi;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edx + c.ecx * 4 + 0xBF0u);
    c.ecx = c.ecx + 1u;
    W32(c.edx + 0xC44u, c.ecx);
    c.ecx = 0u;
    if (c.eax != c.ecx) {
        W32(c.eax + 0x80u, c.eax);
        W32(c.eax + 0x84u, c.ecx);
        W32(c.eax + 0x124u, c.ecx);
    }
    ua = c.eax; ub = c.ecx;
    c.esi = c.eax;
    if (ua == ub) {
        CallAt(c, 0x00042460, 0x0022640E);
    }
    W32(c.esi + 0x128u, c.edi);
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// R_InitDebugMeshes (0023B360): (out in ESI): out[3] = a new cdDebug material (Z_Malloc), out[0..2] = the meshes
// "dbgsphr", "dbgcyl", "dbghemi".
void R_InitDebugMeshes(X86Context& c) {
    c.esp = c.esp - 0x20u;
    Push(c, 0x18u);
    CallAt(c, 0x00042C10, 0x0023B36A);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        c.ecx = c.eax;
        CallAt(c, 0x00046870, 0x0023B378);
        goto loc_0023B37C;
    }
    c.eax = 0u;
loc_0023B37C:
    Push(c, 0x1u);
    Push(c, 0x83C5E8u);
    c.ecx = c.esp + 0x8u;
    W32(c.esi + 0xCu, c.eax);
    CallAt(c, 0x00011060, 0x0023B38F);
    Push(c, c.eax);
    CallAt(c, 0x00067450, 0x0023B395);
    c.esp = c.esp + 0x8u;
    Push(c, 0x1u);
    Push(c, 0x83C5E0u);
    c.ecx = c.esp + 0x8u;
    W32(c.esi, c.eax);
    CallAt(c, 0x00011060, 0x0023B3AA);
    Push(c, c.eax);
    CallAt(c, 0x00067450, 0x0023B3B0);
    c.esp = c.esp + 0x8u;
    Push(c, 0x1u);
    Push(c, 0x83C5D8u);
    c.ecx = c.esp + 0x8u;
    W32(c.esi + 0x4u, c.eax);
    CallAt(c, 0x00011060, 0x0023B3C6);
    Push(c, c.eax);
    CallAt(c, 0x00067450, 0x0023B3CC);
    W32(c.esi + 0x8u, c.eax);
    c.esp = c.esp + 0x28u;
    return Ret(c);
}

// VehNode_Alloc (002490C0): a new reset vehicle node from the pool at 0x00988520; g_numVehNodes counts it.
void VehNode_Alloc(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x988520u;
    CallAt(c, 0x00248F70, 0x002490CB);
    c.esi = c.eax;
    c.ecx = c.esi;
    CallAt(c, 0x0011D660, 0x002490D4);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x002490DC);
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
    c.eax = c.eax | 0xFFFFFFFu;
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    W32(c.esi + 0x3Cu, c.eax);
    W32(0x94D4D8u, R32(0x94D4D8u) + 1u);
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// multi_trigger (00249A40): (activator in EAX, trigger in ESI): fires a multiple trigger: stores the activator
// (+0x378); unless waiting or blocked (+0x32c 0x1c, +0x328 set) schedules the next think: after wait (+0x384) +
// random spread (+0x388) ...
void multi_trigger(X86Context& c) {
    W32(c.esi + 0x378u, c.eax);
    if (R32(c.esi + 0x32Cu) == 0x1Cu) goto loc_00249ADC;
    c.eax = R32(c.esi + 0x328u);
    if (c.eax != 0) goto loc_00249ADC;
    LoadSS(c, 0, R32(c.esi + 0x384u));
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {
        W32(c.esi + 0x32Cu, 0x12u);
        CallAt(c, 0x001EFCC0, 0x00249A7D);
        c.edx = R32(0x98540Cu);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECF8u);
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x388u);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x384u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC74u);
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        c.edx = c.edx - c.ecx;
        W32(c.esi + 0x328u, c.edx);
        return Ret(c);
    }
    W32(c.esi + 0x338u, 0x0u);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.esi + 0x328u, c.eax);
    W32(c.esi + 0x32Cu, 0xCu);
loc_00249ADC:
    return Ret(c);
}

// Pickup_ClipsForAllWeapons (0024E740): (entity in ESI): two clips for each of the client's four weapon slots;
// returns -1.
void Pickup_ClipsForAllWeapons(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x23Cu);
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3F9u)))));
    Push(c, c.esi);
    c.ecx = 0x2u;
    CallAt(c, 0x0024CE90, 0x0024E759);
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3FAu)))));
    Push(c, c.esi);
    c.ecx = 0x2u;
    CallAt(c, 0x0024CE90, 0x0024E76B);
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3FBu)))));
    Push(c, c.esi);
    c.ecx = 0x2u;
    CallAt(c, 0x0024CE90, 0x0024E77D);
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3FCu)))));
    Push(c, c.esi);
    c.ecx = 0x2u;
    CallAt(c, 0x0024CE90, 0x0024E78F);
    c.esp = c.esp + 0x10u;
    c.eax = c.eax | 0xFFFFFFFFu;
    c.edi = Pop(c);
    return Ret(c);
}

// TeleportPlayer (0024EEC0): (entity in EAX, origin in ECX): Q3's TeleportPlayer - origin (+1 z), toggles
// EF_TELEPORT_BIT, entity state from the player state, current origin.
void TeleportPlayer(X86Context& c) {
    c.edx = R32(c.eax + 0x23Cu);
    Push(c, c.esi);
    c.esi = R32(c.ecx);
    W32(c.edx, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    c.edx = R32(c.eax + 0x23Cu);
    W32(c.edx + 0x4u, c.esi);
    c.ecx = R32(c.ecx + 0x8u);
    c.edx = R32(c.eax + 0x23Cu);
    W32(c.edx + 0x8u, c.ecx);
    c.ecx = R32(c.eax + 0x23Cu);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB20u);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x23Cu);
    W32(c.ecx + 0xC0u, R32(c.ecx + 0xC0u) ^ 0x8u);
    c.ecx = R32(c.eax + 0x23Cu);
    CallAt(c, 0x002BCF90, 0x0024EF13);
    c.edx = R32(c.eax + 0x23Cu);
    c.ecx = R32(c.edx);
    W32(c.eax + 0x140u, c.ecx);
    c.edx = R32(c.eax + 0x23Cu);
    c.ecx = R32(c.edx + 0x4u);
    W32(c.eax + 0x144u, c.ecx);
    c.edx = R32(c.eax + 0x23Cu);
    c.ecx = R32(c.edx + 0x8u);
    W32(c.eax + 0x148u, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// SP_info_player_start (0024F000): Q3's SP_info_player_start - renamed info_player_deathmatch, think 5 in 200 ms.
void SP_info_player_start(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = c.esi + 0x25Cu;
    Push(c, 0x984B70u);
    c.ecx = c.edi;
    CallAt(c, 0x0011D600, 0x0024F018);
    c.edi = R32(c.edi);
    if (c.edi != 0) {
        c.edx = c.edi + 0x6u;
        goto loc_0024F025;
    }
    c.edx = 0u;
loc_0024F025:
    CallAt(c, 0x00292FE0, 0x0024F02A);
    W32(c.esi + 0x260u, c.eax);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0xC8u;
    W32(c.esi + 0x328u, c.eax);
    W32(c.esi + 0x32Cu, 0x5u);
    CallAt(c, 0x002FB310, 0x0024F04F);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_EntityList_Add (0024F060): (entity in ESI, list in EDI): gives the entity a handle (+0x224) if it has none and
// appends it to the list (count +0x2aac, entries +0x2ab0, max 0x1000; index in +0x228).
void G_EntityList_Add(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.eax = R32(c.esi + 0x224u);
    if (c.eax == 0) {
        Push(c, c.ebx);
        c.ebx = c.esp + 0x4u;
        c.eax = 0x97A8C0u;
        CallAt(c, 0x00027F30, 0x0024F07A);
        c.eax = R32(c.eax);
        W32(c.esi + 0x224u, c.eax);
        c.eax = c.eax & 0xFFFu;
        ua = c.eax; ub = 0x540u;
        c.ebx = Pop(c);
        if (int32_t(ua) < int32_t(ub)) {
            W32(c.eax * 8 + 0x97A968u, c.esi);
        }
        c.eax = R32(c.edi + 0x2AACu);
        if (int32_t(c.eax) < int32_t(0x1000u)) {
            W32(c.edi + c.eax * 4 + 0x2AB0u, c.esi);
            W32(c.edi + 0x2AACu, R32(c.edi + 0x2AACu) + 1u);
        }
        c.ecx = R32(c.edi + 0x2AACu);
        c.ecx = c.ecx - 1u;
        W32(c.esi + 0x228u, c.ecx);
    }
    c.ecx = Pop(c);
    return Ret(c);
}

// Pain_ForwardToOwner (00250B70): pain callback - health back to 99999, the damage to the owner (handle +0x1a0).
void Pain_ForwardToOwner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.eax + 0x1A0u);
    W32(c.eax + 0x350u, 0x1869Fu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00250BAB;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_00250BAB;
    c.edx = R32(c.eax * 8 + 0x97A968u);
loc_00250BAB:
    c.eax = R32(c.edx + 0x29Cu);
    if (c.eax != 0) {
        c.eax = R32(c.esp + 0x1Cu);
        c.ecx = R32(c.esp + 0x14u);
        Push(c, 0xFFFFFFFFu);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x14u);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x24u);
        Push(c, 0x0u);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x1Cu);
        Push(c, c.ecx);
        Push(c, c.eax);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x30u);
        Push(c, c.edx);
        CallAt(c, 0x00250340, 0x00250BDD);
        c.esp = c.esp + 0x24u;
    }
    return Ret(c);
}

// ClientDeathReload (002518A0): death reload - fade out, g_reloading 1, reload time in 2 s (unless 0x0095bf9c).
void ClientDeathReload(X86Context& c) {
    c.eax = R32(0x95BF9Cu);
    if (c.eax == 0) {
        c.eax = R32(0x98540Cu);
        c.eax = c.eax + 0x3E8u;
        Push(c, c.eax);
        Push(c, 0x83BDC4u);
        CallAt(c, 0x002A93D0, 0x002518BE);
        c.esp = c.esp + 0x4u;
        c.ecx = c.esp;
        W32(c.ecx, 0x0u);
        CallAt(c, 0x002BFFD0, 0x002518CE);
        Push(c, 0x1u);
        Push(c, 0x82E058u);
        Push(c, 0x82C89Cu);
        CallAt(c, 0x0029C030, 0x002518DF);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x7D0u;
        Push(c, 0x7D0u);
        Push(c, 0x83BDB4u);
        W32(0x985E28u, c.ecx);
        CallAt(c, 0x002A93D0, 0x00251900);
        c.esp = c.esp + 0x14u;
        c.ecx = c.esp;
        W32(c.ecx, 0x0u);
        CallAt(c, 0x002BFFD0, 0x00251910);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// LookAtKiller (00253440): (attacker in EAX, inflictor in ECX, self in ESI): Q3's LookAtKiller (+0x104 of the
// client).
void LookAtKiller(X86Context& c) {
    c.esp = c.esp - 0xCu;
    if (c.eax == 0) goto loc_00253480;
    if (c.eax == c.esi) goto loc_00253480;
    LoadSS(c, 0, R32(c.eax + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    goto loc_002534BB;
loc_00253480:
    if (c.ecx == 0) goto loc_002534E5;
    if (c.ecx == c.esi) goto loc_002534E5;
    LoadSS(c, 0, R32(c.ecx + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x144u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x148u));
loc_002534BB:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x148u);
    c.ecx = c.esp;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    CallAt(c, 0x002A1830, 0x002534D1);
    c.ecx = R32(c.esi + 0x23Cu);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.ecx + 0x104u, c.eax);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002534E5:
    c.eax = R32(c.esi + 0x23Cu);
    c.edx = uint32_t(sse_cvtt(F(c.esi + 0x154u)));
    W32(c.eax + 0x104u, c.edx);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Die_trigger_damage (00253E30): trigger_damage's die callback: Activate_trigger_damage, health reset to 32000
// without a total.
void Die_trigger_damage(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x18u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002522A0, 0x00253E49);
    c.eax = R32(c.esi + 0x370u);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        W32(c.esi + 0x350u, 0x7D00u);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Pain_trigger_damage (00253E70): trigger_damage's pain callback, as Die_trigger_damage.
void Pain_trigger_damage(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x14u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002522A0, 0x00253E89);
    c.eax = R32(c.esi + 0x370u);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        W32(c.esi + 0x350u, 0x7D00u);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Use_trigger_damage (00253EB0): trigger_damage's use callback: activates with the full damage total.
void Use_trigger_damage(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x370u);
    Push(c, 0xFFFFFFFFu);
    c.edi = c.edi + 1u;
    Push(c, c.eax);
    CallAt(c, 0x002522A0, 0x00253EC9);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// SP_script_origin (00255580): spawn for script_origin.
void SP_script_origin(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    CallAt(c, 0x0024C3B0, 0x0025558B);
    c.edi = c.esi;
    W32(c.esi + 0x134u, 0x0u);
    CallAt(c, 0x002D7FE0, 0x0025559C);
    c.eax = R32(c.esi + 0xA8u);
    if (c.eax != 0) {
        c.eax = R32(c.esi + 0x10u);
        c.eax = c.eax | 0x80u;
        c.edi = Pop(c);
        W32(c.esi + 0x10u, c.eax);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.esi + 0xD4u);
    c.eax = c.eax | 0x1u;
    c.edi = Pop(c);
    W32(c.esi + 0xD4u, c.eax);
    c.esi = Pop(c);
    return Ret(c);
}

// SP_script_brushmodel (002555D0): spawn for script_brushmodel.
void SP_script_brushmodel(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x002555DD);
    CallAt(c, 0x0024C3B0, 0x002555E2);
    c.edi = c.esi;
    W32(c.esi + 0x134u, 0x1u);
    CallAt(c, 0x002D7FE0, 0x002555F3);
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x1u) != 0) {
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | 0x3000u);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Use_Func_Rotate (002581A0): func_rotate use callback: starts the rotation, linked.
void Use_Func_Rotate(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.eax = R32(c.edi + 0x2A0u);
    if (((c.eax & 0xFF) & 0x4u) != 0) {
        c.ecx = R32(c.edi + 0x2FCu);
        W32(c.edi + 0x58u, c.ecx);
        goto loc_002581D2;
    }
    if (((c.eax & 0xFF) & 0x8u) != 0) {
        c.edx = R32(c.edi + 0x2FCu);
        W32(c.edi + 0x50u, c.edx);
        goto loc_002581D2;
    }
    c.ecx = R32(c.edi + 0x2FCu);
    W32(c.edi + 0x54u, c.ecx);
loc_002581D2:
    if (((c.eax & 0xFF) & 0x2u) != 0) {
        W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) & 0xFFFFFFEFu);
    }
    CallAt(c, 0x002D7FE0, 0x002581E2);
    c.edi = Pop(c);
    return Ret(c);
}

// Use_Static (002581F0): use callback: toggles the link.
void Use_Static(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.ecx = R32(c.edi + 0xD0u);
    ua = c.ecx;
    c.eax = c.edi + 0xD0u;
    if (ua != 0) {
        W32(c.eax, 0x0u);
        c.edi = Pop(c);
        return Jump(c, 0x002AACB0);
    }
    CallAt(c, 0x002D7FE0, 0x00258216);
    c.edi = Pop(c);
    return Ret(c);
}

// Use_DropNamedItem (002589E0): use callback: think 0x11 next frame.
void Use_DropNamedItem(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    W32(c.edi + 0x32Cu, 0x11u);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.edi + 0x328u, c.eax);
    CallAt(c, 0x002D7FE0, 0x00258A00);
    c.edi = Pop(c);
    return Ret(c);
}

// Use_ToggleLink (00258BA0): use callback: toggles the link (linking clears byte +0x297).
void Use_ToggleLink(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.ecx = R32(c.edi + 0xD0u);
    ua = c.ecx;
    c.eax = c.edi + 0xD0u;
    if (ua != 0) {
        W32(c.eax, 0x0u);
        c.edi = Pop(c);
        return Jump(c, 0x002AACB0);
    }
    W8(c.edi + 0x297u, uint8_t(0x0u));
    CallAt(c, 0x002D7FE0, 0x00258BCD);
    c.edi = Pop(c);
    return Ret(c);
}

// SelectSpawnPoint (00259000): (avoid point in EAX, angles out in EBX; cdecl origin out): Q3's SelectSpawnPoint.
void SelectSpawnPoint(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x0024EF50, 0x0025900E);
    c.edi = c.eax;
    CallAt(c, 0x00254FA0, 0x00259015);
    c.esi = c.eax;
    if (c.esi != c.edi) goto loc_0025902D;
    CallAt(c, 0x00254FA0, 0x00259020);
    c.esi = c.eax;
    if (c.esi != c.edi) goto loc_0025902D;
    CallAt(c, 0x00254FA0, 0x0025902B);
    c.esi = c.eax;
loc_0025902D:
    if (c.esi == 0) {
        Push(c, 0x83BDD8u);
        CallAt(c, 0x00248AF0, 0x0025903B);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esi + 0x140u);
    W32(c.ebp, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.ebp + 0x4u, c.ecx);
    LoadSS(c, 0, R32(c.esi + 0x148u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEF8u);
    W32(c.ebp + 0x8u, c.xmm[0].u[0]);
    c.edx = R32(c.esi + 0x150u);
    W32(c.ebx, c.edx);
    c.eax = R32(c.esi + 0x154u);
    W32(c.ebx + 0x4u, c.eax);
    c.ecx = R32(c.esi + 0x158u);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    W32(c.ebx + 0x8u, c.ecx);
    c.ebp = Pop(c);
    return Ret(c);
}

// BoxEntity_SetSolidity (00259180): TODO.
void BoxEntity_SetSolidity(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = c.eax;
    c.edx = R32(c.edi + 0x10u);
    c.edx = c.edx | 0x2u;
    ua = c.ecx;
    c.eax = 0x1u;
    W32(c.edi + 0x338u, 0xAu);
    W32(c.edi + 0x134u, 0x401C0008u);
    W32(c.edi + 0xD4u, c.eax);
    W32(c.edi + 0x10u, c.edx);
    if (ua != 0) {
        W32(c.edi + 0x2A0u, R32(c.edi + 0x2A0u) | c.eax);
        W32(c.edi + 0x134u, 0x405C0008u);
        CallAt(c, 0x002D7FE0, 0x002591C4);
        c.edi = Pop(c);
        return Ret(c);
    }
    W32(c.edi + 0x2A0u, R32(c.edi + 0x2A0u) & 0xFFFFFFFEu);
    W32(c.edi + 0x134u, 0x411C0008u);
    CallAt(c, 0x002D7FE0, 0x002591DC);
    c.edi = Pop(c);
    return Ret(c);
}

// SP_trigger_mount (002591E0): spawn for trigger_mount.
void SP_trigger_mount(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.ebx = c.edi;
    W32(c.edi + 0x338u, 0xAu);
    CallAt(c, 0x00255150, 0x002591F7);
    ua = uint32_t(R8(c.edi + 0x2A0u)); ub = 0x1u;
    c.eax = R32(c.edi + 0x134u);
    if ((ua & ub) != 0) {
        c.eax = c.eax | 0x400000u;
        W32(c.edi + 0x134u, c.eax);
        CallAt(c, 0x002D7FE0, 0x00259216);
        c.edi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.eax = c.eax | 0x1000000u;
    W32(c.edi + 0x134u, c.eax);
    CallAt(c, 0x002D7FE0, 0x00259229);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_trigger_lookat (00259230): spawn for trigger_lookat.
void SP_trigger_lookat(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.eax = c.edi;
    CallAt(c, 0x002D87A0, 0x0025923C);
    c.eax = R32(c.edi + 0x10u);
    c.eax = c.eax | 0x2u;
    W32(c.edi + 0x134u, 0x20000000u);
    W32(c.edi + 0xD4u, 0x1u);
    W32(c.edi + 0x10u, c.eax);
    CallAt(c, 0x002D7FE0, 0x0025925E);
    c.edi = Pop(c);
    return Ret(c);
}

// SP_trigger_once (002593B0): spawn for trigger_once.
void SP_trigger_once(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB34u));
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.eax = 0x9u;
    c.ebx = c.edi;
    W32(c.edi + 0x384u, c.xmm[0].u[0]);
    W32(c.edi + 0x338u, c.eax);
    W32(c.edi + 0x33Cu, c.eax);
    CallAt(c, 0x00255150, 0x002593DE);
    c.eax = c.edi;
    CallAt(c, 0x002482F0, 0x002593E5);
    CallAt(c, 0x002D7FE0, 0x002593EA);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_trigger_friendlychain (002594E0): spawn for trigger_friendlychain.
void SP_trigger_friendlychain(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.eax = R32(c.edi + 0x26Cu);
    ua = c.eax;
    W32(c.edi + 0x338u, 0x5u);
    if (ua == 0) goto loc_00259508;
    if (c.eax == 0) goto loc_00259508;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_00259508;
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00259515;
loc_00259508:
    Push(c, 0x839CC0u);
    CallAt(c, 0x00248AF0, 0x00259512);
    c.esp = c.esp + 0x4u;
loc_00259515:
    c.ebx = c.edi;
    CallAt(c, 0x00255150, 0x0025951C);
    c.eax = c.edi;
    CallAt(c, 0x002482F0, 0x00259523);
    CallAt(c, 0x002D7FE0, 0x00259528);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Use_Item (0025B520): use callback: RespawnItem.
void Use_Item(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x00258CE0, 0x0025B52C);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Turret_TryAimAtTarget (0025D1E0): (turret in EAX, angles out in EDI; point, aiming on the stack): aims at the
// point when Turret_CanTargetPoint allows it (Turret_UpdateAimState), else clears info +2 bit 0x40.
void Turret_TryAimAtTarget(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x14u);
    Push(c, c.esi);
    c.esi = c.eax;
    Push(c, c.edi);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.esi);
    CallAt(c, 0x0025CCD0, 0x0025D1F8);
    c.esp = c.esp + 0x10u;
    if (c.eax == 0) {
        c.esi = R32(c.esi + 0x24Cu);
        W8(c.esi + 0x2u, uint8_t(uint32_t(R8(c.esi + 0x2u)) & 0xBFu));
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.edi);
    Push(c, c.ebx);
    c.ecx = c.esi;
    CallAt(c, 0x0024FB10, 0x0025D21C);
    c.esp = c.esp + 0x8u;
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_SetEntityAnimTree (0025DF60): (anims in EAX, entity in EDI): a new anim tree (+0x254) for other anims (none:
// cleared), the DObj updated, the old tree queued for freeing.
void G_SetEntityAnimTree(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.esi);
    c.esi = R32(c.edi + 0x254u);
    if (ua != 0) {
        if (c.esi != 0) {
            if (R32(c.esi + 0x8u) == c.eax) goto loc_0025DFB9;
        }
        Push(c, c.eax);
        Push(c, c.edi);
        CallAt(c, 0x002C4A00, 0x0025DF7B);
        c.esp = c.esp + 0x8u;
        W32(c.edi + 0x254u, c.eax);
        goto loc_0025DF94;
    }
    if (c.esi == 0) goto loc_0025DFB9;
    W32(c.edi + 0x254u, 0x0u);
loc_0025DF94:
    Push(c, c.edi);
    CallAt(c, 0x002E8BE0, 0x0025DF9A);
    c.esp = c.esp + 0x4u;
    if (c.esi == 0) goto loc_0025DFB9;
    c.eax = R32(0x987070u);
    W32(c.eax * 4 + 0x987074u, c.esi);
    W32(0x987070u, R32(0x987070u) + 1u);
    c.esi = Pop(c);
    return Jump(c, 0x002CED30);
loc_0025DFB9:
    c.esi = Pop(c);
    return Ret(c);
}

// G_ReloadLevel (00263B80): (EBX passed on, cdecl full): a level reload ("g_reloading" set around it); returns the
// last Cvar_Set2 result.
void G_ReloadLevel(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x82C89Cu);
    CallAt(c, 0x0029C030, 0x00263B92);
    c.eax = R32(c.esp + 0x14u);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0) {
        CallAt(c, 0x0025F650, 0x00263BA2);
        CallAt(c, 0x0024AD30, 0x00263BA7);
        CallAt(c, 0x001FB470, 0x00263BAC);
        SetLow8(c.ebx, 0x1u);
        CallAt(c, 0x002E8BB0, 0x00263BB3);
        CallAt(c, 0x002CED30, 0x00263BB8);
    }
    Push(c, c.ecx);
    c.ecx = c.esp;
    c.eax = 0x83B2F0u;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x00263BCB);
    c.ecx = c.esp;
    c.eax = 0x83B2E0u;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x00263BDD);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, 0x82C89Cu);
    CallAt(c, 0x0029C030, 0x00263BEE);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// ClientDisconnect (002655B0): (entity handle): Q3's ClientDisconnect.
void ClientDisconnect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.eax = c.edx;
    c.eax = c.eax & 0xFFFu;
    Push(c, c.esi);
    c.ecx = 0u;
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002655DD;
    c.edi = R32(c.eax * 8 + 0x97A96Cu);
    c.esi = c.edx;
    c.esi = c.esi >> 12u;
    if (c.esi != c.edi) goto loc_002655DD;
    c.ecx = R32(c.eax * 8 + 0x97A968u);
loc_002655DD:
    c.edi = R32(c.ecx + 0x23Cu);
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00265601;
    c.ecx = R32(c.eax * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    if (c.edx != c.ecx) goto loc_00265601;
    c.esi = R32(c.eax * 8 + 0x97A968u);
loc_00265601:
    if (R32(c.edi + 0x520u) == 0x2u) {
        c.eax = c.esi;
        CallAt(c, 0x00265500, 0x00265611);
    }
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002BE420, 0x00265619);
    c.esp = c.esp + 0x8u;
    W32(c.edi + 0x520u, 0x0u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Think_MatchTeam (00266D50): MatchTeam with the entity's own state.
void Think_MatchTeam(X86Context& c) {
    c.eax = R32(0x98540Cu);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.ecx = uint32_t(R8(c.edi + 0x298u));
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x00262BA0, 0x00266D68);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    return Ret(c);
}

// ReturnToPos1Rotate (00266FA0): MatchTeam state 10.
void ReturnToPos1Rotate(X86Context& c) {
    c.eax = R32(0x98540Cu);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    Push(c, c.eax);
    Push(c, 0xAu);
    CallAt(c, 0x00262BA0, 0x00266FB2);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    return Ret(c);
}

// Think_MatchTeam2To3 (00266FC0): MatchTeam state 5.
void Think_MatchTeam2To3(X86Context& c) {
    c.eax = R32(0x98540Cu);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    Push(c, c.eax);
    Push(c, 0x5u);
    CallAt(c, 0x00262BA0, 0x00266FD2);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    return Ret(c);
}

// Think_MatchTeam3To2 (00266FE0): MatchTeam state 6.
void Think_MatchTeam3To2(X86Context& c) {
    c.eax = R32(0x98540Cu);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    Push(c, c.eax);
    Push(c, 0x6u);
    CallAt(c, 0x00262BA0, 0x00266FF2);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    return Ret(c);
}

// ReturnToPos1 (00267000): Q3's ReturnToPos1 (MatchTeam state 4).
void ReturnToPos1(X86Context& c) {
    c.eax = R32(0x98540Cu);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    Push(c, c.eax);
    Push(c, 0x4u);
    CallAt(c, 0x00262BA0, 0x00267012);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    return Ret(c);
}

// Artillery_Incoming (00267980): the incoming-shell sound, think 9 in 1.1 s; returns the sound call's EAX.
void Artillery_Incoming(X86Context& c) {
    c.eax = R32(0x98540Cu);
    c.ecx = R32(c.esp + 0x4u);
    Push(c, 0x0u);
    Push(c, 0xFFFFFFFFu);
    c.eax = c.eax + 0x44Cu;
    Push(c, 0x0u);
    Push(c, 0x83B140u);
    W32(c.ecx + 0x328u, c.eax);
    W32(c.ecx + 0x32Cu, 0x9u);
    CallAt(c, 0x002A6990, 0x002679AE);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Artillery_Fire (002679C0): think 0xb after the weapon's fire delay (+0x754) and the "MP_Artillery_Fire" sound.
void Artillery_Fire(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.eax = uint32_t(R8(c.ecx + 0x3u));
    c.edx = R32(0x95F4D8u);
    c.eax = R32(c.edx + c.eax * 4);
    c.edx = R32(c.eax + 0x754u);
    c.eax = R32(0x98540Cu);
    Push(c, 0x0u);
    Push(c, 0xFFFFFFFFu);
    c.edx = c.edx + c.eax;
    Push(c, 0x0u);
    Push(c, 0x83B150u);
    W32(c.ecx + 0x328u, c.edx);
    W32(c.ecx + 0x32Cu, 0xBu);
    CallAt(c, 0x002A6990, 0x002679FE);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Think_DropNamedItem (00267A10): drops the item named by +0x3b8 in place (vtos of the origin when that fails).
void Think_DropNamedItem(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.eax = R32(c.edi + 0x3B8u);
    if (c.eax != 0) {
        c.esi = c.eax + 0x6u;
        goto loc_00267A27;
    }
    c.esi = 0u;
loc_00267A27:
    CallAt(c, 0x002B6A70, 0x00267A2C);
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = 0u;
    c.esi = c.edi;
    CallAt(c, 0x00264F60, 0x00267A38);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        c.eax = c.edi + 0x140u;
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Jump(c, 0x002B78B0);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Cmd_DropWeapon_f (002694E0): drop the current weapon (Drop_Weapon, event 0x97) when 0x00955184 and cheats are
// set.
void Cmd_DropWeapon_f(X86Context& c) {
    c.eax = R32(0x955184u);
    if (c.eax == 0) goto loc_0026951C;
    c.eax = R32(0x954F34u);
    if (c.eax == 0) goto loc_0026951C;
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.eax = uint32_t(R8(c.edi + 0x3u));
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x00268350, 0x00269503);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) {
        Push(c, 0x0u);
        Push(c, 0x97u);
        c.eax = c.edi;
        CallAt(c, 0x002A80B0, 0x00269518);
        c.esp = c.esp + 0x8u;
    }
    c.edi = Pop(c);
loc_0026951C:
    return Ret(c);
}

// Cmd_Kill_f (00269520): "kill": unless 0x0095bf9c, health 0, flag bit 0 cleared, player_die (mod 0x15, damage
// 100000).
void Cmd_Kill_f(X86Context& c) {
    c.eax = R32(0x95BF9Cu);
    c.ecx = 0u;
    if (c.eax == c.ecx) {
        c.eax = R32(c.esp + 0x4u);
        c.edx = R32(c.eax + 0x2A4u);
        Push(c, c.ecx);
        Push(c, c.ecx);
        Push(c, c.ecx);
        Push(c, c.ecx);
        Push(c, 0x15u);
        Push(c, 0x186A0u);
        c.edx = c.edx & 0xFFFFFFFEu;
        Push(c, c.eax);
        W32(c.eax + 0x2A4u, c.edx);
        c.edx = R32(c.eax + 0x23Cu);
        Push(c, c.eax);
        W32(c.eax + 0x350u, c.ecx);
        Push(c, c.eax);
        W32(c.edx + 0x100u, c.ecx);
        CallAt(c, 0x00269450, 0x00269563);
        c.esp = c.esp + 0x24u;
    }
    return Ret(c);
}

// Think_SpawnNewDoorTriggerRotate (0026B920): the trigger with contents 0x1c0000; doors spawned open (+0x2a0 bit
// 1) turn.
void Think_SpawnNewDoorTriggerRotate(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    CallAt(c, 0x00266D70, 0x0026B92A);
    W32(c.eax + 0x134u, 0x1C0000u);
    if ((uint32_t(R8(c.ebx + 0x2A0u)) & 0x1u) != 0) {
        CallAt(c, 0x00262040, 0x0026B942);
    }
    c.ebx = Pop(c);
    return Ret(c);
}

// Think_SpawnNewDoorTrigger_Entry (0026B950): think wrapper (EBX = the entity) of Think_SpawnNewDoorTrigger.
void Think_SpawnNewDoorTrigger_Entry(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    CallAt(c, 0x00266D70, 0x0026B95A);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_CanUseTurret (0026C4D0): (actor in ECX, turret in EDI): whether the actor can use the turret.
void Actor_CanUseTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x136Cu);
    if (c.eax == 0) goto loc_0026C513;
    c.edx = R32(c.eax + 0x1A0u);
    c.eax = c.edx;
    Push(c, c.esi);
    c.eax = c.eax & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026C508;
    Push(c, c.ebx);
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.ebx;
    c.ebx = Pop(c);
    if (ua != ub) goto loc_0026C508;
    c.esi = R32(c.eax * 8 + 0x97A968u);
loc_0026C508:
    ua = c.esi; ub = R32(c.ecx);
    c.esi = Pop(c);
    if (ua != ub) goto loc_0026C513;
    c.eax = 0x1u;
    return Ret(c);
loc_0026C513:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x297u)));
    if ((c.eax & 0xFF) != 0) {
        c.eax = 0u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24Cu);
    if ((uint32_t(R8(c.eax + 0x2u)) & 0x2u) != 0) {
        Push(c, c.ecx);
        Push(c, c.edi);
        CallAt(c, 0x00262E00, 0x0026C533);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    Push(c, c.edi);
    CallAt(c, 0x00267A50, 0x0026C53D);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// Touch_Item_Auto (0026D440): Touch_Item re-armed on every touch (not for clients with +0x630).
void Touch_Item_Auto(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0xCu);
    ua = c.edx;
    c.ecx = R32(c.esp + 0x8u);
    if (ua == 0) goto loc_0026D462;
    c.eax = R32(c.ecx + 0x23Cu);
    if (c.eax == 0) goto loc_0026D462;
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x630u);
    ua = c.esi;
    c.esi = Pop(c);
    if (ua != 0) goto loc_0026D47E;
loc_0026D462:
    c.eax = R32(c.esp + 0x4u);
    W8(c.eax + 0x297u, uint8_t(0x1u));
    W32(c.esp + 0xCu, c.edx);
    W32(c.esp + 0x8u, c.ecx);
    W32(c.esp + 0x4u, c.eax);
    return Jump(c, 0x0026D0D0);
loc_0026D47E:
    return Ret(c);
}

// Bullet_Fire (0026F670): (fire in EAX, attacker in EBX; cdecl target, spread, damage, flags): dead.
void Bullet_Fire(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.eax);
    c.esi = c.esp + 0xCu;
    CallAt(c, 0x00253CB0, 0x0026F685);
    c.esp = c.esp + 0x4u;
    if (c.ebx == 0) {
        c.ecx = R32(0x95F534u);
        c.edx = R32(c.ecx + 0x8u);
        c.eax = R32(c.edx + 0x224u);
        goto loc_0026F6A3;
    }
    c.eax = R32(c.ebx + 0x224u);
loc_0026F6A3:
    c.ecx = R32(c.esp + 0x24u);
    c.edx = R32(c.esp + 0x20u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, 0x0u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x2Cu);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    c.edi = c.edi + 0x24u;
    Push(c, c.edi);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x0026F0A0, 0x0026F6C5);
    c.esp = c.esp + 0x24u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00202A70) { decomp::SP_info_grenade_hint(ctx); }
DECOMP_FUNC(002048C0) { decomp::Sentient_TakeNodeClaim(ctx); }
DECOMP_FUNC(00204F80) { decomp::Actor_Grenade_CoverAttack(ctx); }
DECOMP_FUNC(00207C00) { decomp::Sentient_GetLaggedEyeOrigin(ctx); }
DECOMP_FUNC(002091E0) { decomp::Actor_Grenade_Grab(ctx); }
DECOMP_FUNC(0020C820) { decomp::Path_Route(ctx); }
DECOMP_FUNC(0020EAF0) { decomp::Actor_CanShootEnemy(ctx); }
DECOMP_FUNC(0020F7A0) { decomp::Actor_Grenade_Finish(ctx); }
DECOMP_FUNC(00212060) { decomp::Actor_UpdateVisibilityIfNeeded(ctx); }
DECOMP_FUNC(00212190) { decomp::Actor_UpdateVisibilityIfStale(ctx); }
DECOMP_FUNC(00212990) { decomp::Actor_Death_Start(ctx); }
DECOMP_FUNC(00218850) { decomp::Actor_Pain_Finish(ctx); }
DECOMP_FUNC(00218E50) { decomp::Path_RouteNearPoint(ctx); }
DECOMP_FUNC(00219100) { decomp::Path_RouteAwayFromGrenade(ctx); }
DECOMP_FUNC(002198A0) { decomp::Actor_AnimMove(ctx); }
DECOMP_FUNC(002207A0) { decomp::Actor_Grenade_Start(ctx); }
DECOMP_FUNC(00222FA0) { decomp::Sys_QueEvent(ctx); }
DECOMP_FUNC(00225070) { decomp::Phys_SetSegment(ctx); }
DECOMP_FUNC(002263C0) { decomp::PhysRagdoll_TakeBody(ctx); }
DECOMP_FUNC(0023B360) { decomp::R_InitDebugMeshes(ctx); }
DECOMP_FUNC(002490C0) { decomp::VehNode_Alloc(ctx); }
DECOMP_FUNC(00249A40) { decomp::multi_trigger(ctx); }
DECOMP_FUNC(0024E740) { decomp::Pickup_ClipsForAllWeapons(ctx); }
DECOMP_FUNC(0024EEC0) { decomp::TeleportPlayer(ctx); }
DECOMP_FUNC(0024F000) { decomp::SP_info_player_start(ctx); }
DECOMP_FUNC(0024F060) { decomp::G_EntityList_Add(ctx); }
DECOMP_FUNC(00250B70) { decomp::Pain_ForwardToOwner(ctx); }
DECOMP_FUNC(002518A0) { decomp::ClientDeathReload(ctx); }
DECOMP_FUNC(00253440) { decomp::LookAtKiller(ctx); }
DECOMP_FUNC(00253E30) { decomp::Die_trigger_damage(ctx); }
DECOMP_FUNC(00253E70) { decomp::Pain_trigger_damage(ctx); }
DECOMP_FUNC(00253EB0) { decomp::Use_trigger_damage(ctx); }
DECOMP_FUNC(00255580) { decomp::SP_script_origin(ctx); }
DECOMP_FUNC(002555D0) { decomp::SP_script_brushmodel(ctx); }
DECOMP_FUNC(002581A0) { decomp::Use_Func_Rotate(ctx); }
DECOMP_FUNC(002581F0) { decomp::Use_Static(ctx); }
DECOMP_FUNC(002589E0) { decomp::Use_DropNamedItem(ctx); }
DECOMP_FUNC(00258BA0) { decomp::Use_ToggleLink(ctx); }
DECOMP_FUNC(00259000) { decomp::SelectSpawnPoint(ctx); }
DECOMP_FUNC(00259180) { decomp::BoxEntity_SetSolidity(ctx); }
DECOMP_FUNC(002591E0) { decomp::SP_trigger_mount(ctx); }
DECOMP_FUNC(00259230) { decomp::SP_trigger_lookat(ctx); }
DECOMP_FUNC(002593B0) { decomp::SP_trigger_once(ctx); }
DECOMP_FUNC(002594E0) { decomp::SP_trigger_friendlychain(ctx); }
DECOMP_FUNC(0025B520) { decomp::Use_Item(ctx); }
DECOMP_FUNC(0025D1E0) { decomp::Turret_TryAimAtTarget(ctx); }
DECOMP_FUNC(0025DF60) { decomp::G_SetEntityAnimTree(ctx); }
DECOMP_FUNC(00263B80) { decomp::G_ReloadLevel(ctx); }
DECOMP_FUNC(002655B0) { decomp::ClientDisconnect(ctx); }
DECOMP_FUNC(00266D50) { decomp::Think_MatchTeam(ctx); }
DECOMP_FUNC(00266FA0) { decomp::ReturnToPos1Rotate(ctx); }
DECOMP_FUNC(00266FC0) { decomp::Think_MatchTeam2To3(ctx); }
DECOMP_FUNC(00266FE0) { decomp::Think_MatchTeam3To2(ctx); }
DECOMP_FUNC(00267000) { decomp::ReturnToPos1(ctx); }
DECOMP_FUNC(00267980) { decomp::Artillery_Incoming(ctx); }
DECOMP_FUNC(002679C0) { decomp::Artillery_Fire(ctx); }
DECOMP_FUNC(00267A10) { decomp::Think_DropNamedItem(ctx); }
DECOMP_FUNC(002694E0) { decomp::Cmd_DropWeapon_f(ctx); }
DECOMP_FUNC(00269520) { decomp::Cmd_Kill_f(ctx); }
DECOMP_FUNC(0026B920) { decomp::Think_SpawnNewDoorTriggerRotate(ctx); }
DECOMP_FUNC(0026B950) { decomp::Think_SpawnNewDoorTrigger_Entry(ctx); }
DECOMP_FUNC(0026C4D0) { decomp::Actor_CanUseTurret(ctx); }
DECOMP_FUNC(0026D440) { decomp::Touch_Item_Auto(ctx); }
DECOMP_FUNC(0026F670) { decomp::Bullet_Fire(ctx); }
