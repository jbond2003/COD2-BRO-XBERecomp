// collision / phys: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"

// ---- from ai_game_small3.cpp ----
// Small actor, sentient, path, player, vehicle and game entity helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/ai_game_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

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
}  // namespace
}  // namespace
DECOMP_FUNC(00225070) { decomp::Phys_SetSegment(ctx); }
DECOMP_FUNC(002263C0) { decomp::PhysRagdoll_TakeBody(ctx); }

// ---- from ai_phys_small.cpp ----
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
namespace decomp {
namespace {

using namespace decomp::regs;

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
}  // namespace
}  // namespace
DECOMP_FUNC(00224FC0) { decomp::PhysRagdoll_FindCapsuleById(ctx); }
DECOMP_FUNC(00225A00) { decomp::PhysRagdoll_DestroyBodies(ctx); }
DECOMP_FUNC(00226200) { decomp::Ragdoll_RemoveBody(ctx); }
DECOMP_FUNC(0022FB30) {
    decomp::Ragdoll_FreePhysics(ctx, 0x0022FB42, 0x0022FB48, 0x0022FB58);
    decomp::Ret(ctx);
}
DECOMP_FUNC(002302D0) { decomp::Ragdoll_UpdateFromEntity(ctx); }
DECOMP_FUNC(00234330) { decomp::PhysRagdoll_BuildAndReset(ctx); }
// Ragdoll_Free (esi ragdoll): its physics freed, then on into the pool's free (0x2afb0, ecx the pool 0x8dfde0)
DECOMP_FUNC(002348E0) {
    decomp::Ragdoll_FreePhysics(ctx, 0x002348F2, 0x002348F8, 0x00234908);
    ctx.eax = ctx.esi;
    ctx.ecx = 0x008DFDE0;
    decomp::Jump(ctx, 0x0002AFB0);
}

// ---- from core_small.cpp ----
// Small core helpers: the compiler's array constructor and destructor loops, scalar deleting destructors of a few
// classes, flag setters, the forwarding of a call through an object's vtable, a pointer table walk, a string copy
// and a sort comparison.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_core_small(uint32_t a) { return kernel::R32(a); }
void W32_core_small(uint32_t a, uint32_t v) { kernel::W32(a, v); }
}  // namespace

// Phys_UpdateAll: 0x228bf0 run on each body of the table at 0x8feb70 (count 0x8feb9c; esi the body)
void Phys_UpdateAll(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, edi0 = c.edi;
    W32_core_small(esp0 - 4, c.ebx);
    c.ebx = R32_core_small(0x008FEB9C);
    W32_core_small(esp0 - 8, c.edi);
    c.edi = 0x008FEB70;
    c.ebx = c.ebx * 4 + 0x008FEB70;
    if (c.ebx != c.edi) {
        const uint32_t esi0 = c.esi;
        W32_core_small(esp0 - 12, c.esi);
        c.esp = esp0 - 12;
        do {
            c.esi = R32_core_small(c.edi);
            Raw(0x00228BF0, {}, 0x0022A0D7);
            c.edi += 4;
        } while (c.edi != c.ebx);
        c.esi = esi0;
    }
    c.edi = edi0, c.ebx = ebx0;
    c.esp = esp0;
}
}  // namespace
DECOMP_FUNC(0022A0B0) {
    decomp::Phys_UpdateAll(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from eng_mid.cpp ----
// Middle-sized engine functions: anim scripts, vector inserts, texture freeing, effect systems and their random
// ranges, physics constants and the collision world's layout.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Phys_InitConstants: the physics constants set (0x8bd5d0, 0x8bd5d4 from 0x7ce2fc, 0x83f010) and the physics tables set up in turn (0xc0a00, 0xbb4f0, 0xb93d0, 0xb9500, 0xbe390, 0xb9430, 0xb9440)
void Phys_InitConstants(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 0, R32(0x7CE2FCu));  // 000BE640 movss xmm0, dword ptr [0x007CE2FC]
    c.esp = c.esp - 0x8u;  // 000BE648 sub esp, 0x08
    Push(c, c.ebx);  // 000BE64B push ebx
    W32(0x8BD5D0u, c.xmm[0].u[0]);  // 000BE64C movss [0x008BD5D0], xmm0
    LoadSS(c, 0, R32(0x83F010u));  // 000BE654 movss xmm0, dword ptr [0x0083F010]
    Push(c, c.esi);  // 000BE65C push esi
    W32(0x8BD5D4u, c.xmm[0].u[0]);  // 000BE65D movss [0x008BD5D4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000BE665 movss xmm0, dword ptr [esp+0x14]
    c.esi = c.ecx;  // 000BE66B mov esi, ecx
    c.xmm[1] = c.xmm[0];  // 000BE66D movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esi + 0x10u);  // 000BE670 divss xmm1, [esi+0x10]
    c.ebx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 000BE675 cvttss2si ebx, xmm1
    ua = c.ebx; ub = 0x1u;
    Push(c, c.edi);  // 000BE67C push edi
    if (int32_t(ua) < int32_t(ub)) {  // 000BE67D jnl 0x000BE684
        c.ebx = 0x1u;  // 000BE67F mov ebx, 0x01
    }
    c.xmm[1].f[0] = float(int32_t(c.ebx));  // 000BE684 cvtsi2ss xmm1, ebx
    c.xmm[2] = c.xmm[0];  // 000BE688 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 000BE68B divss xmm2, xmm1
    if (c.xmm[2].f[0] > F(c.esi + 0x10u)) {  // 000BE693 jbe 0x000BE696
        c.ebx = c.ebx + 1u;  // 000BE695 inc ebx
    }
    c.edi = R32(c.esi + 0x1ECu);  // 000BE696 mov edi, [esi+0x1EC]
    c.eax = R32(c.esi + 0x1F8u);  // 000BE69C mov eax, [esi+0x1F8]
    c.ecx = c.edi;  // 000BE6A2 mov ecx, edi
    Push(c, c.ebp);  // 000BE6A4 push ebp
    c.ebp = c.ecx + c.eax * 4;  // 000BE6A5 lea ebp, [ecx+eax*4]
    ua = c.ebp; ub = c.edi;
    c.xmm[1].f[0] = float(int32_t(c.ebx));  // 000BE6AA cvtsi2ss xmm1, ebx
    c.xmm[2] = c.xmm[0];  // 000BE6AE movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 000BE6B1 divss xmm2, xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 000BE6B5 movss [esp+0x14], xmm2
    if (ua == ub) goto loc_000BE6DA;  // 000BE6BB jz 0x000BE6DA
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000BE6BD movss [esp+0x10], xmm0
loc_000BE6C3:
    c.eax = R32(c.edi);  // 000BE6C3 mov eax, [edi]
    c.edx = c.esp + 0x10u;  // 000BE6C5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 000BE6C9 push edx
    Push(c, c.eax);  // 000BE6CA push eax
    CallAt(c, 0x000C0A00, 0x000BE6D0);  // 000BE6CB call 0x000C0A00
    c.edi = c.edi + 0x4u;  // 000BE6D0 add edi, 0x04
    c.esp = c.esp + 0x8u;  // 000BE6D3 add esp, 0x08
    if (c.edi != c.ebp) goto loc_000BE6C3;  // 000BE6D8 jnz 0x000BE6C3
loc_000BE6DA:
    c.edi = R32(c.esi + 0x1D8u);  // 000BE6DA mov edi, [esi+0x1D8]
    c.ecx = R32(c.esi + 0x1E4u);  // 000BE6E0 mov ecx, [esi+0x1E4]
    c.edx = c.edi;  // 000BE6E6 mov edx, edi
    c.ebp = c.edx + c.ecx * 4;  // 000BE6E8 lea ebp, [edx+ecx*4]
    if (c.ebp == c.edi) goto loc_000BE72B;  // 000BE6ED jz 0x000BE72B
loc_000BE6F0:
    c.eax = R32(c.edi);  // 000BE6F0 mov eax, [edi]
    LoadSS(c, 0, R32(c.eax + 0x13Cu));  // 000BE6F2 movss xmm0, dword ptr [eax+0x13C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 000BE6FA mulss xmm0, [esp+0x1C]
    c.ecx = c.eax + 0xE0u;  // 000BE700 lea ecx, [eax+0xE0]
    Push(c, c.ecx);  // 000BE706 push ecx
    c.edx = c.eax + 0xD0u;  // 000BE707 lea edx, [eax+0xD0]
    Push(c, c.edx);  // 000BE70D push edx
    Push(c, c.ecx);  // 000BE70E push ecx
    c.ecx = R32(c.eax + 0x1B0u);  // 000BE70F mov ecx, [eax+0x1B0]
    W32(c.esp, c.xmm[0].u[0]);  // 000BE715 movss [esp], xmm0
    Push(c, c.ecx);  // 000BE71A push ecx
    Push(c, c.eax);  // 000BE71B push eax
    CallAt(c, 0x000BB4F0, 0x000BE721);  // 000BE71C call 0x000BB4F0
    c.edi = c.edi + 0x4u;  // 000BE721 add edi, 0x04
    c.esp = c.esp + 0x14u;  // 000BE724 add esp, 0x14
    if (c.edi != c.ebp) goto loc_000BE6F0;  // 000BE729 jnz 0x000BE6F0
loc_000BE72B:
    c.edi = R32(c.esi + 0x254u);  // 000BE72B mov edi, [esi+0x254]
    c.edx = R32(c.esi + 0x260u);  // 000BE731 mov edx, [esi+0x260]
    c.eax = c.edi;  // 000BE737 mov eax, edi
    c.ebp = c.eax + c.edx * 4;  // 000BE739 lea ebp, [eax+edx*4]
    if (c.ebp == c.edi) goto loc_000BE75F;  // 000BE73E jz 0x000BE75F
loc_000BE740:
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000BE740 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = c.esp + 0x10u;  // 000BE746 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 000BE74A push ecx
    c.ecx = R32(c.edi);  // 000BE74B mov ecx, [edi]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000BE74D movss [esp+0x14], xmm0
    CallAt(c, 0x000B93D0, 0x000BE758);  // 000BE753 call 0x000B93D0
    c.edi = c.edi + 0x4u;  // 000BE758 add edi, 0x04
    if (c.edi != c.ebp) goto loc_000BE740;  // 000BE75D jnz 0x000BE740
loc_000BE75F:
    c.edi = R32(c.esi + 0x2A4u);  // 000BE75F mov edi, [esi+0x2A4]
    c.edx = R32(c.esi + 0x2B0u);  // 000BE765 mov edx, [esi+0x2B0]
    c.eax = c.edi;  // 000BE76B mov eax, edi
    c.ebp = c.eax + c.edx * 4;  // 000BE76D lea ebp, [eax+edx*4]
    if (c.ebp == c.edi) goto loc_000BE793;  // 000BE772 jz 0x000BE793
loc_000BE774:
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000BE774 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = c.esp + 0x10u;  // 000BE77A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 000BE77E push ecx
    c.ecx = R32(c.edi);  // 000BE77F mov ecx, [edi]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000BE781 movss [esp+0x14], xmm0
    CallAt(c, 0x000B9500, 0x000BE78C);  // 000BE787 call 0x000B9500
    c.edi = c.edi + 0x4u;  // 000BE78C add edi, 0x04
    if (c.edi != c.ebp) goto loc_000BE774;  // 000BE791 jnz 0x000BE774
loc_000BE793:
    c.eax = 0u;  // 000BE793 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_000BE7B7;  // 000BE797 jle 0x000BE7B7
    c.ebp = R32(c.esp + 0x14u);  // 000BE799 mov ebp, [esp+0x14]
    c.ecx = c.ecx;  // 000BE79D lea ecx, [ecx]
loc_000BE7A0:
    c.edi = c.eax + 0x1u;  // 000BE7A0 lea edi, [eax+0x01]
    SetLow8(c.edx, (c.edi == c.ebx) ? 1u : 0u);  // 000BE7A5 setz dl
    c.ecx = c.esi;  // 000BE7A8 mov ecx, esi
    Push(c, c.edx);  // 000BE7AA push edx
    Push(c, c.ebp);  // 000BE7AB push ebp
    CallAt(c, 0x000BE390, 0x000BE7B1);  // 000BE7AC call 0x000BE390
    c.eax = c.edi;  // 000BE7B1 mov eax, edi
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_000BE7A0;  // 000BE7B5 jl 0x000BE7A0
loc_000BE7B7:
    c.eax = R32(c.esi + 0x1ECu);  // 000BE7B7 mov eax, [esi+0x1EC]
    c.ecx = R32(c.esi + 0x1F8u);  // 000BE7BD mov ecx, [esi+0x1F8]
    c.edx = c.eax;  // 000BE7C3 mov edx, eax
    c.edx = c.edx + c.ecx * 4;  // 000BE7C5 lea edx, [edx+ecx*4]
    ua = c.edx; ub = c.eax;
    c.ebp = Pop(c);  // 000BE7CA pop ebp
    if (ua == ub) goto loc_000BE82B;  // 000BE7CB jz 0x000BE82B
    c.ecx = c.ecx;  // 000BE7CD lea ecx, [ecx]
loc_000BE7D0:
    c.ecx = R32(c.eax);  // 000BE7D0 mov ecx, [eax]
    c.ebx = R32(0x7CE0C0u);  // 000BE7D2 mov ebx, [0x007CE0C0]
    c.edi = c.ecx + 0x110u;  // 000BE7D8 lea edi, [ecx+0x110]
    W32(c.edi, c.ebx);  // 000BE7DE mov [edi], ebx
    c.ebx = R32(0x7CE0C4u);  // 000BE7E0 mov ebx, [0x007CE0C4]
    W32(c.edi + 0x4u, c.ebx);  // 000BE7E6 mov [edi+0x04], ebx
    c.ebx = R32(0x7CE0C8u);  // 000BE7E9 mov ebx, [0x007CE0C8]
    W32(c.edi + 0x8u, c.ebx);  // 000BE7EF mov [edi+0x08], ebx
    c.ebx = R32(0x7CE0CCu);  // 000BE7F2 mov ebx, [0x007CE0CC]
    W32(c.edi + 0xCu, c.ebx);  // 000BE7F8 mov [edi+0x0C], ebx
    c.edi = R32(0x7CE0C0u);  // 000BE7FB mov edi, [0x007CE0C0]
    c.ecx = c.ecx + 0x120u;  // 000BE801 add ecx, 0x120
    W32(c.ecx, c.edi);  // 000BE807 mov [ecx], edi
    c.edi = R32(0x7CE0C4u);  // 000BE809 mov edi, [0x007CE0C4]
    W32(c.ecx + 0x4u, c.edi);  // 000BE80F mov [ecx+0x04], edi
    c.edi = R32(0x7CE0C8u);  // 000BE812 mov edi, [0x007CE0C8]
    W32(c.ecx + 0x8u, c.edi);  // 000BE818 mov [ecx+0x08], edi
    c.edi = R32(0x7CE0CCu);  // 000BE81B mov edi, [0x007CE0CC]
    c.eax = c.eax + 0x4u;  // 000BE821 add eax, 0x04
    ua = c.eax; ub = c.edx;
    W32(c.ecx + 0xCu, c.edi);  // 000BE826 mov [ecx+0x0C], edi
    if (ua != ub) goto loc_000BE7D0;  // 000BE829 jnz 0x000BE7D0
loc_000BE82B:
    c.edi = R32(c.esi + 0x254u);  // 000BE82B mov edi, [esi+0x254]
    c.eax = R32(c.esi + 0x260u);  // 000BE831 mov eax, [esi+0x260]
    c.ecx = c.edi;  // 000BE837 mov ecx, edi
    c.ebx = c.ecx + c.eax * 4;  // 000BE839 lea ebx, [ecx+eax*4]
    if (c.ebx == c.edi) goto loc_000BE85F;  // 000BE83E jz 0x000BE85F
loc_000BE840:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000BE840 movss xmm0, dword ptr [esp+0x18]
    c.ecx = R32(c.edi);  // 000BE846 mov ecx, [edi]
    c.edx = c.esp + 0x10u;  // 000BE848 lea edx, [esp+0x10]
    Push(c, c.edx);  // 000BE84C push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000BE84D movss [esp+0x14], xmm0
    CallAt(c, 0x000B9430, 0x000BE858);  // 000BE853 call 0x000B9430
    c.edi = c.edi + 0x4u;  // 000BE858 add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BE840;  // 000BE85D jnz 0x000BE840
loc_000BE85F:
    c.edi = R32(c.esi + 0x2A4u);  // 000BE85F mov edi, [esi+0x2A4]
    c.eax = R32(c.esi + 0x2B0u);  // 000BE865 mov eax, [esi+0x2B0]
    c.ecx = c.edi;  // 000BE86B mov ecx, edi
    c.esi = c.ecx + c.eax * 4;  // 000BE86D lea esi, [ecx+eax*4]
    if (c.esi == c.edi) goto loc_000BE893;  // 000BE872 jz 0x000BE893
loc_000BE874:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000BE874 movss xmm0, dword ptr [esp+0x18]
    c.ecx = R32(c.edi);  // 000BE87A mov ecx, [edi]
    c.edx = c.esp + 0x10u;  // 000BE87C lea edx, [esp+0x10]
    Push(c, c.edx);  // 000BE880 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000BE881 movss [esp+0x14], xmm0
    CallAt(c, 0x000B9440, 0x000BE88C);  // 000BE887 call 0x000B9440
    c.edi = c.edi + 0x4u;  // 000BE88C add edi, 0x04
    if (c.edi != c.esi) goto loc_000BE874;  // 000BE891 jnz 0x000BE874
loc_000BE893:
    c.edi = Pop(c);  // 000BE893 pop edi
    c.esi = Pop(c);  // 000BE894 pop esi
    c.ebx = Pop(c);  // 000BE895 pop ebx
    c.esp = c.esp + 0x8u;  // 000BE896 add esp, 0x08
    return Ret(c, 0x4);  // 000BE899 ret 0x04
}

// CM_WorldLayout: a collision world laid out in a block: each table at its aligned offset (the sizes of CM_WorldSize), the physics world (0xbe8a0) and every pool initialised (0xc0360, 0xc03c0, 0xb5820, 0xb5880, 0xc0420, 0xb5900, 0xb5940, 0xc29e0, 0xc0480, 0xc04e0)
void CM_WorldLayout(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000BEB00 push esi
    c.esi = R32(c.esp + 0xCu);  // 000BEB01 mov esi, [esp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 000BEB05 mov ecx, [esi+0x08]
    c.edx = R32(c.esi + 0x4u);  // 000BEB08 mov edx, [esi+0x04]
    c.ecx = c.ecx + 0xFu;  // 000BEB0B add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BEB0E and ecx, 0xFFFFFFF0
    c.eax = c.ecx + 0x300u;  // 000BEB11 lea eax, [ecx+0x300]
    ua = c.eax; ub = c.edx;
    Push(c, c.edi);  // 000BEB19 push edi
    if (ua > ub) goto loc_000BEB2C;  // 000BEB1A jnbe 0x000BEB2C
    ua = c.ecx;
    W32(c.esi + 0x8u, c.eax);  // 000BEB1E mov [esi+0x08], eax
    if (ua == 0) goto loc_000BEB2C;  // 000BEB21 jz 0x000BEB2C
    CallAt(c, 0x000BE8A0, 0x000BEB28);  // 000BEB23 call 0x000BE8A0
    c.edi = c.eax;  // 000BEB28 mov edi, eax
    goto loc_000BEB2E;  // 000BEB2A jmp 0x000BEB2E
loc_000BEB2C:
    c.edi = 0u;  // 000BEB2C xor edi, edi
loc_000BEB2E:
    Push(c, c.ebx);  // 000BEB2E push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000BEB2F mov ebx, [esp+0x10]
    c.ecx = R32(c.ebx + 0xCu);  // 000BEB33 mov ecx, [ebx+0x0C]
    ua = c.ecx;
    Push(c, c.ebp);  // 000BEB38 push ebp
    if (int32_t(ua) <= 0) goto loc_000BEB6E;  // 000BEB39 jle 0x000BEB6E
    W32(c.edi + 0x1B4u, c.ecx);  // 000BEB3B mov [edi+0x1B4], ecx
    c.eax = R32(c.esi + 0x8u);  // 000BEB41 mov eax, [esi+0x08]
    c.edx = R32(c.esi + 0x4u);  // 000BEB44 mov edx, [esi+0x04]
    c.eax = c.eax + 0x3u;  // 000BEB47 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000BEB4A and eax, 0xFFFFFFFC
    c.ecx = c.ecx + c.ecx * 2;  // 000BEB4D lea ecx, [ecx+ecx*2]
    c.ecx = c.eax + c.ecx * 8;  // 000BEB50 lea ecx, [eax+ecx*8]
    if (c.ecx <= c.edx) {  // 000BEB55 jnbe 0x000BEB5C
        W32(c.esi + 0x8u, c.ecx);  // 000BEB57 mov [esi+0x08], ecx
        goto loc_000BEB5E;  // 000BEB5A jmp 0x000BEB5E
    }
    c.eax = 0u;  // 000BEB5C xor eax, eax
loc_000BEB5E:
    W32(c.edi + 0x1B0u, c.eax);  // 000BEB5E mov [edi+0x1B0], eax
    W32(c.edi + 0x1B8u, 0x0u);  // 000BEB64 mov dword ptr [edi+0x1B8], 0x00
loc_000BEB6E:
    c.eax = R32(c.ebx);  // 000BEB6E mov eax, [ebx]
    if (int32_t(c.eax) <= 0) goto loc_000BEBA6;  // 000BEB72 jle 0x000BEBA6
    W32(c.edi + 0x1CCu, c.eax);  // 000BEB74 mov [edi+0x1CC], eax
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x3Cu));  // 000BEB7A imul eax, eax, 0x3C
    c.ecx = R32(c.esi + 0x8u);  // 000BEB7D mov ecx, [esi+0x08]
    c.edx = R32(c.esi + 0x4u);  // 000BEB80 mov edx, [esi+0x04]
    c.ecx = c.ecx + 0x3u;  // 000BEB83 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000BEB86 and ecx, 0xFFFFFFFC
    c.eax = c.eax + c.ecx;  // 000BEB89 add eax, ecx
    if (c.eax <= c.edx) {  // 000BEB8D jnbe 0x000BEB94
        W32(c.esi + 0x8u, c.eax);  // 000BEB8F mov [esi+0x08], eax
        goto loc_000BEB96;  // 000BEB92 jmp 0x000BEB96
    }
    c.ecx = 0u;  // 000BEB94 xor ecx, ecx
loc_000BEB96:
    W32(c.edi + 0x1C8u, c.ecx);  // 000BEB96 mov [edi+0x1C8], ecx
    W32(c.edi + 0x1D0u, 0x0u);  // 000BEB9C mov dword ptr [edi+0x1D0], 0x00
loc_000BEBA6:
    c.edx = R32(c.ebx + 0x4u);  // 000BEBA6 mov edx, [ebx+0x04]
    Push(c, c.esi);  // 000BEBA9 push esi
    Push(c, c.edx);  // 000BEBAA push edx
    c.ecx = c.edi + 0x1D4u;  // 000BEBAB lea ecx, [edi+0x1D4]
    CallAt(c, 0x000C0360, 0x000BEBB6);  // 000BEBB1 call 0x000C0360
    c.eax = R32(c.ebx);  // 000BEBB6 mov eax, [ebx]
    Push(c, c.esi);  // 000BEBB8 push esi
    Push(c, c.eax);  // 000BEBB9 push eax
    c.ecx = c.edi + 0x1E8u;  // 000BEBBA lea ecx, [edi+0x1E8]
    CallAt(c, 0x000C03C0, 0x000BEBC5);  // 000BEBC0 call 0x000C03C0
    c.ecx = R32(c.ebx + 0xCu);  // 000BEBC5 mov ecx, [ebx+0x0C]
    ua = c.ecx;
    c.ebp = c.edi + 0x1FCu;  // 000BEBCA lea ebp, [edi+0x1FC]
    if (int32_t(ua) <= 0) goto loc_000BEC0C;  // 000BEBD0 jle 0x000BEC0C
    c.eax = c.ecx;  // 000BEBD2 mov eax, ecx
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));  // 000BEBD4 imul eax, eax, 0x38
    W32(c.ebp + 0xCu, c.ecx);  // 000BEBD7 mov [ebp+0x0C], ecx
    c.edx = R32(c.esi + 0x8u);  // 000BEBDA mov edx, [esi+0x08]
    c.edx = c.edx + 0x3u;  // 000BEBDD add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000BEBE0 and edx, 0xFFFFFFFC
    c.eax = c.eax + c.edx;  // 000BEBE3 add eax, edx
    if (c.eax <= R32(c.esi + 0x4u)) {  // 000BEBE8 jnbe 0x000BEBEF
        W32(c.esi + 0x8u, c.eax);  // 000BEBEA mov [esi+0x08], eax
        goto loc_000BEBF1;  // 000BEBED jmp 0x000BEBF1
    }
    c.edx = 0u;  // 000BEBEF xor edx, edx
loc_000BEBF1:
    c.eax = c.ecx + c.ecx * 2;  // 000BEBF1 lea eax, [ecx+ecx*2]
    c.eax = c.eax << 4u;  // 000BEBF4 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 000BEBF7 add eax, edx
    c.ecx = c.eax + c.ecx * 4;  // 000BEBF9 lea ecx, [eax+ecx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 000BEBFC mov [ebp+0x08], ecx
    c.ecx = c.ebp;  // 000BEBFF mov ecx, ebp
    W32(c.ebp, c.edx);  // 000BEC01 mov [ebp], edx
    W32(c.ebp + 0x4u, c.eax);  // 000BEC04 mov [ebp+0x04], eax
    CallAt(c, 0x000B5820, 0x000BEC0C);  // 000BEC07 call 0x000B5820
loc_000BEC0C:
    c.eax = R32(c.ebx + 0x8u);  // 000BEC0C mov eax, [ebx+0x08]
    c.edx = 0u;  // 000BEC0F xor edx, edx
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_000BEC43;  // 000BEC13 jle 0x000BEC43
    W32(c.edi + 0x214u, c.eax);  // 000BEC15 mov [edi+0x214], eax
    c.ecx = R32(c.esi + 0x8u);  // 000BEC1B mov ecx, [esi+0x08]
    c.ebp = R32(c.esi + 0x4u);  // 000BEC1E mov ebp, [esi+0x04]
    c.ecx = c.ecx + 0xFu;  // 000BEC21 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BEC24 and ecx, 0xFFFFFFF0
    c.eax = c.eax << 7u;  // 000BEC27 shl eax, 0x07
    c.eax = c.eax + c.ecx;  // 000BEC2A add eax, ecx
    if (c.eax <= c.ebp) {  // 000BEC2E jnbe 0x000BEC35
        W32(c.esi + 0x8u, c.eax);  // 000BEC30 mov [esi+0x08], eax
        goto loc_000BEC37;  // 000BEC33 jmp 0x000BEC37
    }
    c.ecx = 0u;  // 000BEC35 xor ecx, ecx
loc_000BEC37:
    W32(c.edi + 0x210u, c.ecx);  // 000BEC37 mov [edi+0x210], ecx
    W32(c.edi + 0x218u, c.edx);  // 000BEC3D mov [edi+0x218], edx
loc_000BEC43:
    c.eax = R32(c.ebx + 0x8u);  // 000BEC43 mov eax, [ebx+0x08]
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_000BEC78;  // 000BEC48 jle 0x000BEC78
    W32(c.edi + 0x220u, c.eax);  // 000BEC4A mov [edi+0x220], eax
    c.ecx = R32(c.esi + 0x8u);  // 000BEC50 mov ecx, [esi+0x08]
    c.ebp = R32(c.esi + 0x4u);  // 000BEC53 mov ebp, [esi+0x04]
    c.ecx = c.ecx + 0xFu;  // 000BEC56 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BEC59 and ecx, 0xFFFFFFF0
    c.eax = c.eax << 7u;  // 000BEC5C shl eax, 0x07
    c.eax = c.eax + c.ecx;  // 000BEC5F add eax, ecx
    if (c.eax <= c.ebp) {  // 000BEC63 jnbe 0x000BEC6A
        W32(c.esi + 0x8u, c.eax);  // 000BEC65 mov [esi+0x08], eax
        goto loc_000BEC6C;  // 000BEC68 jmp 0x000BEC6C
    }
    c.ecx = 0u;  // 000BEC6A xor ecx, ecx
loc_000BEC6C:
    W32(c.edi + 0x21Cu, c.ecx);  // 000BEC6C mov [edi+0x21C], ecx
    W32(c.edi + 0x224u, c.edx);  // 000BEC72 mov [edi+0x224], edx
loc_000BEC78:
    c.ecx = R32(c.ebx + 0x10u);  // 000BEC78 mov ecx, [ebx+0x10]
    ua = c.ecx; ub = c.edx;
    c.ebp = c.edi + 0x228u;  // 000BEC7D lea ebp, [edi+0x228]
    if (int32_t(ua) <= int32_t(ub)) goto loc_000BECBF;  // 000BEC83 jle 0x000BECBF
    c.eax = c.ecx;  // 000BEC85 mov eax, ecx
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x58u));  // 000BEC87 imul eax, eax, 0x58
    W32(c.ebp + 0xCu, c.ecx);  // 000BEC8A mov [ebp+0x0C], ecx
    c.edx = R32(c.esi + 0x8u);  // 000BEC8D mov edx, [esi+0x08]
    c.edx = c.edx + 0xFu;  // 000BEC90 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 000BEC93 and edx, 0xFFFFFFF0
    c.eax = c.eax + c.edx;  // 000BEC96 add eax, edx
    if (c.eax <= R32(c.esi + 0x4u)) {  // 000BEC9B jnbe 0x000BECA2
        W32(c.esi + 0x8u, c.eax);  // 000BEC9D mov [esi+0x08], eax
        goto loc_000BECA4;  // 000BECA0 jmp 0x000BECA4
    }
    c.edx = 0u;  // 000BECA2 xor edx, edx
loc_000BECA4:
    c.eax = c.ecx + c.ecx * 4;  // 000BECA4 lea eax, [ecx+ecx*4]
    c.eax = c.eax << 4u;  // 000BECA7 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 000BECAA add eax, edx
    c.ecx = c.eax + c.ecx * 4;  // 000BECAC lea ecx, [eax+ecx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 000BECAF mov [ebp+0x08], ecx
    c.ecx = c.ebp;  // 000BECB2 mov ecx, ebp
    W32(c.ebp, c.edx);  // 000BECB4 mov [ebp], edx
    W32(c.ebp + 0x4u, c.eax);  // 000BECB7 mov [ebp+0x04], eax
    CallAt(c, 0x000B5880, 0x000BECBF);  // 000BECBA call 0x000B5880
loc_000BECBF:
    c.edx = R32(c.ebx + 0x14u);  // 000BECBF mov edx, [ebx+0x14]
    Push(c, c.esi);  // 000BECC2 push esi
    Push(c, c.edx);  // 000BECC3 push edx
    c.ecx = c.edi + 0x23Cu;  // 000BECC4 lea ecx, [edi+0x23C]
    CallAt(c, 0x000C0420, 0x000BECCF);  // 000BECCA call 0x000C0420
    c.ecx = R32(c.ebx + 0x18u);  // 000BECCF mov ecx, [ebx+0x18]
    ua = c.ecx;
    c.ebp = c.edi + 0x250u;  // 000BECD4 lea ebp, [edi+0x250]
    if (int32_t(ua) <= 0) goto loc_000BED16;  // 000BECDA jle 0x000BED16
    c.eax = c.ecx;  // 000BECDC mov eax, ecx
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x68u));  // 000BECDE imul eax, eax, 0x68
    W32(c.ebp + 0xCu, c.ecx);  // 000BECE1 mov [ebp+0x0C], ecx
    c.edx = R32(c.esi + 0x8u);  // 000BECE4 mov edx, [esi+0x08]
    c.edx = c.edx + 0xFu;  // 000BECE7 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 000BECEA and edx, 0xFFFFFFF0
    c.eax = c.eax + c.edx;  // 000BECED add eax, edx
    if (c.eax <= R32(c.esi + 0x4u)) {  // 000BECF2 jnbe 0x000BECF9
        W32(c.esi + 0x8u, c.eax);  // 000BECF4 mov [esi+0x08], eax
        goto loc_000BECFB;  // 000BECF7 jmp 0x000BECFB
    }
    c.edx = 0u;  // 000BECF9 xor edx, edx
loc_000BECFB:
    c.eax = c.ecx + c.ecx * 2;  // 000BECFB lea eax, [ecx+ecx*2]
    c.eax = c.eax << 5u;  // 000BECFE shl eax, 0x05
    c.eax = c.eax + c.edx;  // 000BED01 add eax, edx
    c.ecx = c.eax + c.ecx * 4;  // 000BED03 lea ecx, [eax+ecx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 000BED06 mov [ebp+0x08], ecx
    c.ecx = c.ebp;  // 000BED09 mov ecx, ebp
    W32(c.ebp, c.edx);  // 000BED0B mov [ebp], edx
    W32(c.ebp + 0x4u, c.eax);  // 000BED0E mov [ebp+0x04], eax
    CallAt(c, 0x000B5900, 0x000BED16);  // 000BED11 call 0x000B5900
loc_000BED16:
    c.edx = R32(c.ebx + 0x1Cu);  // 000BED16 mov edx, [ebx+0x1C]
    ua = c.edx;
    c.ecx = c.edi + 0x264u;  // 000BED1B lea ecx, [edi+0x264]
    if (int32_t(ua) <= 0) goto loc_000BED58;  // 000BED21 jle 0x000BED58
    W32(c.ecx + 0xCu, c.edx);  // 000BED23 mov [ecx+0x0C], edx
    c.eax = R32(c.esi + 0x8u);  // 000BED26 mov eax, [esi+0x08]
    c.eax = c.eax + 0x3u;  // 000BED29 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000BED2C and eax, 0xFFFFFFFC
    c.ebp = c.edx + c.edx * 2;  // 000BED2F lea ebp, [edx+edx*2]
    c.ebp = c.eax + c.ebp * 8;  // 000BED32 lea ebp, [eax+ebp*8]
    if (c.ebp <= R32(c.esi + 0x4u)) {  // 000BED38 jnbe 0x000BED3F
        W32(c.esi + 0x8u, c.ebp);  // 000BED3A mov [esi+0x08], ebp
        goto loc_000BED41;  // 000BED3D jmp 0x000BED41
    }
    c.eax = 0u;  // 000BED3F xor eax, eax
loc_000BED41:
    c.ebp = c.edx;  // 000BED41 mov ebp, edx
    c.ebp = c.ebp << 4u;  // 000BED43 shl ebp, 0x04
    W32(c.ecx, c.eax);  // 000BED46 mov [ecx], eax
    c.eax = c.eax + c.ebp;  // 000BED48 add eax, ebp
    c.edx = c.eax + c.edx * 4;  // 000BED4A lea edx, [eax+edx*4]
    W32(c.ecx + 0x4u, c.eax);  // 000BED4D mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 000BED50 mov [ecx+0x08], edx
    CallAt(c, 0x000B5940, 0x000BED58);  // 000BED53 call 0x000B5940
loc_000BED58:
    c.eax = R32(c.ebx + 0x20u);  // 000BED58 mov eax, [ebx+0x20]
    Push(c, c.esi);  // 000BED5B push esi
    Push(c, c.eax);  // 000BED5C push eax
    c.ecx = c.edi + 0x278u;  // 000BED5D lea ecx, [edi+0x278]
    CallAt(c, 0x000C29E0, 0x000BED68);  // 000BED63 call 0x000C29E0
    c.ecx = R32(c.ebx + 0x24u);  // 000BED68 mov ecx, [ebx+0x24]
    Push(c, c.esi);  // 000BED6B push esi
    Push(c, c.ecx);  // 000BED6C push ecx
    c.ecx = c.edi + 0x28Cu;  // 000BED6D lea ecx, [edi+0x28C]
    CallAt(c, 0x000C0480, 0x000BED78);  // 000BED73 call 0x000C0480
    c.edx = R32(c.ebx + 0x28u);  // 000BED78 mov edx, [ebx+0x28]
    Push(c, c.esi);  // 000BED7B push esi
    Push(c, c.edx);  // 000BED7C push edx
    c.ecx = c.edi + 0x2A0u;  // 000BED7D lea ecx, [edi+0x2A0]
    CallAt(c, 0x000C04E0, 0x000BED88);  // 000BED83 call 0x000C04E0
    c.eax = R32(c.ebx);  // 000BED88 mov eax, [ebx]
    c.ebx = R32(c.ebx + 0x2Cu);  // 000BED8A mov ebx, [ebx+0x2C]
    c.ecx = c.ebx + c.ebx * 4 + 0x5u;  // 000BED8D lea ecx, [ebx+ebx*4+0x05]
    c.ebx = R32(c.esi + 0x4u);  // 000BED91 mov ebx, [esi+0x04]
    c.eax = c.eax << 6u;  // 000BED94 shl eax, 0x06
    c.ecx = c.ecx << 5u;  // 000BED97 shl ecx, 0x05
    c.ecx = c.ecx + c.eax;  // 000BED9A add ecx, eax
    c.eax = R32(c.esi + 0x8u);  // 000BED9C mov eax, [esi+0x08]
    c.eax = c.eax + 0xFu;  // 000BED9F add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000BEDA2 and eax, 0xFFFFFFF0
    c.edx = c.eax + c.ecx * 1;  // 000BEDA5 lea edx, [eax+ecx*1]
    c.ebp = Pop(c);  // 000BEDA8 pop ebp
    ua = c.edx; ub = c.ebx;
    c.ebx = Pop(c);  // 000BEDAB pop ebx
    if (ua <= ub) {  // 000BEDAC jnbe 0x000BEDB3
        W32(c.esi + 0x8u, c.edx);  // 000BEDAE mov [esi+0x08], edx
        goto loc_000BEDB5;  // 000BEDB1 jmp 0x000BEDB5
    }
    c.eax = 0u;  // 000BEDB3 xor eax, eax
loc_000BEDB5:
    c.ecx = c.ecx + c.eax;  // 000BEDB5 add ecx, eax
    W32(c.edi + 0x2B4u, c.eax);  // 000BEDB7 mov [edi+0x2B4], eax
    W32(c.edi + 0x2BCu, c.eax);  // 000BEDBD mov [edi+0x2BC], eax
    W32(c.edi + 0x2B8u, c.ecx);  // 000BEDC3 mov [edi+0x2B8], ecx
    c.eax = c.edi;  // 000BEDC9 mov eax, edi
    c.edi = Pop(c);  // 000BEDCB pop edi
    c.esi = Pop(c);  // 000BEDCC pop esi
    return Ret(c);  // 000BEDCD ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000BE640) { Phys_InitConstants(ctx); }
DECOMP_FUNC(000BEB00) { CM_WorldLayout(ctx); }

// ---- from eng_small.cpp ----
// Small engine functions: the renderer's (ngl) materials, textures, fonts, vertex buffers and render lists, the
// animation library's (NAL) small methods, memory pools, and other helpers of the engine below the game.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// VehicleSlots_Remove: a vehicle (eax) removed from the active slots of the manager (ecx): the slot found from its address, its physics freed and the last active slot moved into its place (0x2b5f0 when it is the only one)
void VehicleSlots_Remove(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.ecx);  // 0002AFB0 push ecx
    Push(c, c.ebx);  // 0002AFB1 push ebx
    Push(c, c.ebp);  // 0002AFB2 push ebp
    c.ebx = c.eax;  // 0002AFB3 mov ebx, eax
    Push(c, c.esi);  // 0002AFB5 push esi
    c.esi = c.ecx;  // 0002AFB6 mov esi, ecx
    c.edx = R32(c.esi + 0x10680u);  // 0002AFB8 mov edx, [esi+0x10680]
    c.ecx = c.ebx;  // 0002AFBE mov ecx, ebx
    flags_a = c.ecx; c.ecx = c.ecx - c.edx;  // 0002AFC0 sub ecx, edx
    c.eax = 0x2F149903u;  // 0002AFC2 mov eax, 0x2F149903
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002AFC7 imul ecx
    c.eax = R32(c.esi + 0x10684u);  // 0002AFC9 mov eax, [esi+0x10684]
    c.edx = uint32_t(int32_t(c.edx) >> 0x8u);  // 0002AFCF sar edx, 0x08
    Push(c, c.edi);  // 0002AFD2 push edi
    c.edi = c.edx;  // 0002AFD3 mov edi, edx
    c.edi = c.edi >> 0x1Fu;  // 0002AFD5 shr edi, 0x1F
    c.edi = c.edi + c.edx;  // 0002AFD8 add edi, edx
    flags_a = c.eax; flags_b = 0x1u;  // 0002AFDA cmp eax, 0x01
    c.ebp = R32(c.esi + c.edi * 4 + 0x105C0u);  // 0002AFDD mov ebp, [esi+edi*4+0x105C0]
    if (flags_a == flags_b) {  // 0002AFE4 jnz 0x0002AFF1
        CallAt(c, 0x0002B5F0, 0x0002AFEB);  // 0002AFE6 call 0x0002B5F0
        c.edi = Pop(c);  // 0002AFEB pop edi
        c.esi = Pop(c);  // 0002AFEC pop esi
        c.ebp = Pop(c);  // 0002AFED pop ebp
        c.ebx = Pop(c);  // 0002AFEE pop ebx
        c.ecx = Pop(c);  // 0002AFEF pop ecx
        return Ret(c);  // 0002AFF0 ret
    }
    c.ecx = R32(c.ebx + 0x568u);  // 0002AFF1 mov ecx, [ebx+0x568]
    // test ecx, ecx
    if (c.ecx != 0) {  // 0002AFF9 jz 0x0002B033
        c.eax = R32(c.ebx);  // 0002AFFB mov eax, [ebx]
        W32(c.esp + 0x10u, c.eax);  // 0002AFFD mov [esp+0x10], eax
        CallAt(c, 0x000B3690, 0x0002B006);  // 0002B001 call 0x000B3690
        c.ecx = R32(c.esp + 0x10u);  // 0002B006 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0002B00A push ecx
        CallAt(c, 0x0022C0F0, 0x0002B010);  // 0002B00B call 0x0022C0F0
        c.eax = R32(c.ebx + 0x568u);  // 0002B010 mov eax, [ebx+0x568]
        c.ecx = 0x8F0470u;  // 0002B016 mov ecx, 0x8F0470
        CallAt(c, 0x0002B0A0, 0x0002B020);  // 0002B01B call 0x0002B0A0
        c.edx = R32(c.ebx);  // 0002B020 mov edx, [ebx]
        W32(c.ebx + 0x568u, 0x0u);  // 0002B022 mov dword ptr [ebx+0x568], 0x00
        W8(c.edx + 0x294u, uint8_t(0x0u));  // 0002B02C mov byte ptr [edx+0x294], 0x00
    }
    c.ebx = R32(c.esi + 0x10684u);  // 0002B033 mov ebx, [esi+0x10684]
    c.edx = R32(c.esi + 0x10680u);  // 0002B039 mov edx, [esi+0x10680]
    c.ebx = c.ebx - 1u;  // 0002B03F dec ebx
    W32(c.esi + 0x10684u, c.ebx);  // 0002B040 mov [esi+0x10684], ebx
    c.eax = c.ebx;  // 0002B046 mov eax, ebx
    c.ebx = R32(c.esi + c.eax * 4 + 0x10500u);  // 0002B048 mov ebx, [esi+eax*4+0x10500]
    c.ecx = c.ebx;  // 0002B04F mov ecx, ebx
    flags_a = c.ecx; c.ecx = c.ecx - c.edx;  // 0002B051 sub ecx, edx
    c.eax = 0x2F149903u;  // 0002B053 mov eax, 0x2F149903
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B058 imul ecx
    c.ecx = R32(c.esi + c.ebp * 4 + 0x10500u);  // 0002B05A mov ecx, [esi+ebp*4+0x10500]
    c.edx = uint32_t(int32_t(c.edx) >> 0x8u);  // 0002B061 sar edx, 0x08
    W32(c.esi + c.ebp * 4 + 0x10500u, c.ebx);  // 0002B064 mov [esi+ebp*4+0x10500], ebx
    c.eax = c.edx;  // 0002B06B mov eax, edx
    c.eax = c.eax >> 0x1Fu;  // 0002B06D shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0002B070 add eax, edx
    c.edx = R32(c.esi + 0x10684u);  // 0002B072 mov edx, [esi+0x10684]
    W32(c.esi + c.edx * 4 + 0x10500u, c.ecx);  // 0002B078 mov [esi+edx*4+0x10500], ecx
    c.ecx = R32(c.esi + 0x10684u);  // 0002B07F mov ecx, [esi+0x10684]
    W32(c.esi + c.edi * 4 + 0x105C0u, c.ecx);  // 0002B085 mov [esi+edi*4+0x105C0], ecx
    c.edi = Pop(c);  // 0002B08C pop edi
    W32(c.esi + c.eax * 4 + 0x105C0u, c.ebp);  // 0002B08D mov [esi+eax*4+0x105C0], ebp
    c.esi = Pop(c);  // 0002B094 pop esi
    c.ebp = Pop(c);  // 0002B095 pop ebp
    c.ebx = Pop(c);  // 0002B096 pop ebx
    c.ecx = Pop(c);  // 0002B097 pop ecx
    return Ret(c);  // 0002B098 ret
}

// VehicleSlots_FreeAll: the physics objects of every active vehicle slot of the manager (first argument) freed (ret 4)
void VehicleSlots_FreeAll(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0002B570 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x10684u);  // 0002B574 mov ecx, [eax+0x10684]
    Push(c, c.ebx);  // 0002B57A push ebx
    c.ebx = 0u;  // 0002B57B xor ebx, ebx
    // test ecx, ecx
    if (int32_t(c.ecx) > 0) {  // 0002B57F jle 0x0002B5E2
        Push(c, c.ebp);  // 0002B581 push ebp
        Push(c, c.esi);  // 0002B582 push esi
        Push(c, c.edi);  // 0002B583 push edi
        c.ebp = c.eax + 0x10500u;  // 0002B584 lea ebp, [eax+0x10500]
        // lea ebx, [ebx]: no change
        do {
            c.esi = R32(c.ebp);  // 0002B590 mov esi, [ebp]
            c.ecx = R32(c.esi + 0x568u);  // 0002B593 mov ecx, [esi+0x568]
            // test ecx, ecx
            if (c.ecx != 0) {  // 0002B59B jz 0x0002B5D1
                c.edi = R32(c.esi);  // 0002B59D mov edi, [esi]
                CallAt(c, 0x000B3690, 0x0002B5A4);  // 0002B59F call 0x000B3690
                Push(c, c.edi);  // 0002B5A4 push edi
                CallAt(c, 0x0022C0F0, 0x0002B5AA);  // 0002B5A5 call 0x0022C0F0
                c.eax = R32(c.esi + 0x568u);  // 0002B5AA mov eax, [esi+0x568]
                c.ecx = 0x8F0470u;  // 0002B5B0 mov ecx, 0x8F0470
                CallAt(c, 0x0002B0A0, 0x0002B5BA);  // 0002B5B5 call 0x0002B0A0
                c.eax = R32(c.esi);  // 0002B5BA mov eax, [esi]
                W32(c.esi + 0x568u, 0x0u);  // 0002B5BC mov dword ptr [esi+0x568], 0x00
                W8(c.eax + 0x294u, uint8_t(0x0u));  // 0002B5C6 mov byte ptr [eax+0x294], 0x00
                c.eax = R32(c.esp + 0x14u);  // 0002B5CD mov eax, [esp+0x14]
            }
            c.ecx = R32(c.eax + 0x10684u);  // 0002B5D1 mov ecx, [eax+0x10684]
            c.ebx = c.ebx + 1u;  // 0002B5D7 inc ebx
            c.ebp = c.ebp + 0x4u;  // 0002B5D8 add ebp, 0x04
            // cmp ebx, ecx
        } while (int32_t(c.ebx) < int32_t(c.ecx));  // 0002B5DD jl 0x0002B590
        c.edi = Pop(c);  // 0002B5DF pop edi
        c.esi = Pop(c);  // 0002B5E0 pop esi
        c.ebp = Pop(c);  // 0002B5E1 pop ebp
    }
    c.ebx = Pop(c);  // 0002B5E2 pop ebx
    return Ret(c, 0x4);  // 0002B5E3 ret 0x04
}

// PhysPool6_Init: six entries of 0x1d50 bytes from the block at +0xb010 handed out in order (after 0x2b6d0), the count cleared
void PhysPool6_Init(X86Context& c) {
    Push(c, c.esi);  // 0002B740 push esi
    CallAt(c, 0x0002B6D0, 0x0002B746);  // 0002B741 call 0x0002B6D0
    c.eax = 0u;  // 0002B746 xor eax, eax
    W32(c.esi + 0xAFF8u, c.eax);  // 0002B748 mov [esi+0xAFF8], eax
    c.ecx = R32(c.esi + 0xB010u);  // 0002B74E mov ecx, [esi+0xB010]
    W32(c.esi + 0xAFE0u, c.ecx);  // 0002B754 mov [esi+0xAFE0], ecx
    W32(c.esi + 0xAFFCu, 0x1u);  // 0002B75A mov dword ptr [esi+0xAFFC], 0x01
    c.edx = R32(c.esi + 0xB010u);  // 0002B764 mov edx, [esi+0xB010]
    c.edx = c.edx + 0x1D50u;  // 0002B76A add edx, 0x1D50
    W32(c.esi + 0xAFE4u, c.edx);  // 0002B770 mov [esi+0xAFE4], edx
    W32(c.esi + 0xB000u, 0x2u);  // 0002B776 mov dword ptr [esi+0xB000], 0x02
    c.ecx = R32(c.esi + 0xB010u);  // 0002B780 mov ecx, [esi+0xB010]
    c.ecx = c.ecx + 0x3AA0u;  // 0002B786 add ecx, 0x3AA0
    W32(c.esi + 0xAFE8u, c.ecx);  // 0002B78C mov [esi+0xAFE8], ecx
    W32(c.esi + 0xB004u, 0x3u);  // 0002B792 mov dword ptr [esi+0xB004], 0x03
    c.edx = R32(c.esi + 0xB010u);  // 0002B79C mov edx, [esi+0xB010]
    c.edx = c.edx + 0x57F0u;  // 0002B7A2 add edx, 0x57F0
    W32(c.esi + 0xAFECu, c.edx);  // 0002B7A8 mov [esi+0xAFEC], edx
    W32(c.esi + 0xB008u, 0x4u);  // 0002B7AE mov dword ptr [esi+0xB008], 0x04
    c.ecx = R32(c.esi + 0xB010u);  // 0002B7B8 mov ecx, [esi+0xB010]
    c.ecx = c.ecx + 0x7540u;  // 0002B7BE add ecx, 0x7540
    W32(c.esi + 0xAFF0u, c.ecx);  // 0002B7C4 mov [esi+0xAFF0], ecx
    W32(c.esi + 0xB00Cu, 0x5u);  // 0002B7CA mov dword ptr [esi+0xB00C], 0x05
    c.edx = R32(c.esi + 0xB010u);  // 0002B7D4 mov edx, [esi+0xB010]
    c.edx = c.edx + 0x9290u;  // 0002B7DA add edx, 0x9290
    W32(c.esi + 0xAFF4u, c.edx);  // 0002B7E0 mov [esi+0xAFF4], edx
    W32(c.esi + 0xB014u, c.eax);  // 0002B7E6 mov [esi+0xB014], eax
    return Ret(c);  // 0002B7EC ret
}

// PhysPool12_Init: twelve entries of 0xd0 bytes from the block at +0x1950 handed out in order, the count cleared
void PhysPool12_Init(X86Context& c) {
    Push(c, c.ebx);  // 0002B7F0 push ebx
    Push(c, c.esi);  // 0002B7F1 push esi
    Push(c, c.edi);  // 0002B7F2 push edi
    c.ecx = 0x2u;  // 0002B7F3 mov ecx, 0x02
    c.esi = 0x270u;  // 0002B7F8 mov esi, 0x270
    c.eax = c.edx + 0x1860u;  // 0002B7FD lea eax, [edx+0x1860]
    do {
        c.edi = c.ecx - 0x2u;  // 0002B803 lea edi, [ecx-0x02]
        W32(c.eax + 0x78u, c.edi);  // 0002B806 mov [eax+0x78], edi
        c.ebx = R32(c.edx + 0x1950u);  // 0002B809 mov ebx, [edx+0x1950]
        c.edi = c.esi - 0x270u;  // 0002B80F lea edi, [esi-0x270]
        c.ebx = c.ebx + c.edi;  // 0002B815 add ebx, edi
        W32(c.eax, c.ebx);  // 0002B817 mov [eax], ebx
        c.ebx = c.ecx - 0x1u;  // 0002B819 lea ebx, [ecx-0x01]
        W32(c.eax + 0x7Cu, c.ebx);  // 0002B81C mov [eax+0x7C], ebx
        c.ebx = R32(c.edx + 0x1950u);  // 0002B81F mov ebx, [edx+0x1950]
        c.edi = c.ebx + c.edi * 1 + 0xD0u;  // 0002B825 lea edi, [ebx+edi*1+0xD0]
        W32(c.eax + 0x4u, c.edi);  // 0002B82C mov [eax+0x04], edi
        W32(c.eax + 0x80u, c.ecx);  // 0002B82F mov [eax+0x80], ecx
        c.edi = R32(c.edx + 0x1950u);  // 0002B835 mov edi, [edx+0x1950]
        c.edi = c.esi + c.edi * 1 - 0xD0u;  // 0002B83B lea edi, [esi+edi*1-0xD0]
        W32(c.eax + 0x8u, c.edi);  // 0002B842 mov [eax+0x08], edi
        c.edi = c.ecx + 0x1u;  // 0002B845 lea edi, [ecx+0x01]
        W32(c.eax + 0x84u, c.edi);  // 0002B848 mov [eax+0x84], edi
        c.edi = R32(c.edx + 0x1950u);  // 0002B84E mov edi, [edx+0x1950]
        c.edi = c.edi + c.esi;  // 0002B854 add edi, esi
        W32(c.eax + 0xCu, c.edi);  // 0002B856 mov [eax+0x0C], edi
        c.edi = c.ecx + 0x2u;  // 0002B859 lea edi, [ecx+0x02]
        W32(c.eax + 0x88u, c.edi);  // 0002B85C mov [eax+0x88], edi
        c.edi = R32(c.edx + 0x1950u);  // 0002B862 mov edi, [edx+0x1950]
        c.edi = c.esi + c.edi * 1 + 0xD0u;  // 0002B868 lea edi, [esi+edi*1+0xD0]
        W32(c.eax + 0x10u, c.edi);  // 0002B86F mov [eax+0x10], edi
        c.edi = c.ecx + 0x3u;  // 0002B872 lea edi, [ecx+0x03]
        W32(c.eax + 0x8Cu, c.edi);  // 0002B875 mov [eax+0x8C], edi
        c.edi = R32(c.edx + 0x1950u);  // 0002B87B mov edi, [edx+0x1950]
        c.edi = c.esi + c.edi * 1 + 0x1A0u;  // 0002B881 lea edi, [esi+edi*1+0x1A0]
        c.ecx = c.ecx + 0x6u;  // 0002B888 add ecx, 0x06
        W32(c.eax + 0x14u, c.edi);  // 0002B88B mov [eax+0x14], edi
        c.edi = c.ecx - 0x2u;  // 0002B88E lea edi, [ecx-0x02]
        c.eax = c.eax + 0x18u;  // 0002B891 add eax, 0x18
        c.esi = c.esi + 0x4E0u;  // 0002B894 add esi, 0x4E0
        // cmp edi, 0x1E
    } while (int32_t(c.edi) < int32_t(0x1Eu));  // 0002B89D jl 0x0002B803
    c.edi = Pop(c);  // 0002B8A3 pop edi
    c.esi = Pop(c);  // 0002B8A4 pop esi
    W32(c.edx + 0x1954u, 0x0u);  // 0002B8A5 mov dword ptr [edx+0x1954], 0x00
    c.ebx = Pop(c);  // 0002B8AF pop ebx
    return Ret(c);  // 0002B8B0 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0002AFB0) { VehicleSlots_Remove(ctx); }
DECOMP_FUNC(0002B570) { VehicleSlots_FreeAll(ctx); }
DECOMP_FUNC(0002B740) { PhysPool6_Init(ctx); }
DECOMP_FUNC(0002B7F0) { PhysPool12_Init(ctx); }

// ---- from eng_small2.cpp ----
// Small engine functions, second batch: handle lookups, the heap, renderer resources (vertex buffers, textures,
// render targets, meshes, shader lists), resource release passes and effect pools.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// PhysManager_ResetSlots: the vehicle slots freed (0x2b570) and the manager's slot table at +0x10500 refilled: six entries per row pointing 0x570 bytes apart into the block at +0x10680, numbered in order; the count +0x10684 cleared
void PhysManager_ResetSlots(X86Context& c) {
    Push(c, c.esi);  // 0002B5F0 push esi
    CallAt(c, 0x0002B570, 0x0002B5F6);  // 0002B5F1 call 0x0002B570
    Push(c, c.ebx);  // 0002B5F6 push ebx
    c.ecx = 0x2u;  // 0002B5F7 mov ecx, 0x02
    c.edx = 0x1050u;  // 0002B5FC mov edx, 0x1050
    c.eax = c.esi + 0x10500u;  // 0002B601 lea eax, [esi+0x10500]
    Push(c, c.edi);  // 0002B607 push edi
    goto loc_0002B610;  // 0002B608 jmp 0x0002B610
loc_0002B610:
    c.edi = c.ecx - 0x2u;  // 0002B610 lea edi, [ecx-0x02]
    W32(c.eax + 0xC0u, c.edi);  // 0002B613 mov [eax+0xC0], edi
    c.ebx = R32(c.esi + 0x10680u);  // 0002B619 mov ebx, [esi+0x10680]
    c.edi = c.edx - 0x1050u;  // 0002B61F lea edi, [edx-0x1050]
    c.ebx = c.ebx + c.edi;  // 0002B625 add ebx, edi
    W32(c.eax, c.ebx);  // 0002B627 mov [eax], ebx
    c.ebx = c.ecx - 0x1u;  // 0002B629 lea ebx, [ecx-0x01]
    W32(c.eax + 0xC4u, c.ebx);  // 0002B62C mov [eax+0xC4], ebx
    c.ebx = R32(c.esi + 0x10680u);  // 0002B632 mov ebx, [esi+0x10680]
    c.edi = c.ebx + c.edi * 1 + 0x570u;  // 0002B638 lea edi, [ebx+edi*1+0x570]
    W32(c.eax + 0x4u, c.edi);  // 0002B63F mov [eax+0x04], edi
    W32(c.eax + 0xC8u, c.ecx);  // 0002B642 mov [eax+0xC8], ecx
    c.edi = R32(c.esi + 0x10680u);  // 0002B648 mov edi, [esi+0x10680]
    c.edi = c.edx + c.edi * 1 - 0x570u;  // 0002B64E lea edi, [edx+edi*1-0x570]
    W32(c.eax + 0x8u, c.edi);  // 0002B655 mov [eax+0x08], edi
    c.edi = c.ecx + 0x1u;  // 0002B658 lea edi, [ecx+0x01]
    W32(c.eax + 0xCCu, c.edi);  // 0002B65B mov [eax+0xCC], edi
    c.edi = R32(c.esi + 0x10680u);  // 0002B661 mov edi, [esi+0x10680]
    c.edi = c.edi + c.edx;  // 0002B667 add edi, edx
    W32(c.eax + 0xCu, c.edi);  // 0002B669 mov [eax+0x0C], edi
    c.edi = c.ecx + 0x2u;  // 0002B66C lea edi, [ecx+0x02]
    W32(c.eax + 0xD0u, c.edi);  // 0002B66F mov [eax+0xD0], edi
    c.edi = R32(c.esi + 0x10680u);  // 0002B675 mov edi, [esi+0x10680]
    c.edi = c.edx + c.edi * 1 + 0x570u;  // 0002B67B lea edi, [edx+edi*1+0x570]
    W32(c.eax + 0x10u, c.edi);  // 0002B682 mov [eax+0x10], edi
    c.edi = c.ecx + 0x3u;  // 0002B685 lea edi, [ecx+0x03]
    W32(c.eax + 0xD4u, c.edi);  // 0002B688 mov [eax+0xD4], edi
    c.edi = R32(c.esi + 0x10680u);  // 0002B68E mov edi, [esi+0x10680]
    c.edi = c.edx + c.edi * 1 + 0xAE0u;  // 0002B694 lea edi, [edx+edi*1+0xAE0]
    c.ecx = c.ecx + 0x6u;  // 0002B69B add ecx, 0x06
    W32(c.eax + 0x14u, c.edi);  // 0002B69E mov [eax+0x14], edi
    c.edi = c.ecx - 0x2u;  // 0002B6A1 lea edi, [ecx-0x02]
    c.eax = c.eax + 0x18u;  // 0002B6A4 add eax, 0x18
    c.edx = c.edx + 0x20A0u;  // 0002B6A7 add edx, 0x20A0
    if (int32_t(c.edi) < int32_t(0x30u)) goto loc_0002B610;  // 0002B6B0 jl 0x0002B610
    c.edi = Pop(c);  // 0002B6B6 pop edi
    W32(c.esi + 0x10684u, 0x0u);  // 0002B6B7 mov dword ptr [esi+0x10684], 0x00
    c.ebx = Pop(c);  // 0002B6C1 pop ebx
    return Ret(c);  // 0002B6C2 ret
}

// PhysManager_FreeBodies: every body of the manager (count +0xb014, list +0xafe0) reset (0xb3640) and its shapes freed (0xb56e0) (ret 4)
void PhysManager_FreeBodies(X86Context& c) {
    Push(c, c.ebx);  // 0002B6D0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0002B6D1 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx + 0xB014u);  // 0002B6D5 mov eax, [ebx+0xB014]
    Push(c, c.ebp);  // 0002B6DB push ebp
    c.ebp = 0u;  // 0002B6DC xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_0002B72F;  // 0002B6E0 jle 0x0002B72F
    Push(c, c.esi);  // 0002B6E2 push esi
    c.ebx = c.ebx + 0xAFE0u;  // 0002B6E3 add ebx, 0xAFE0
    Push(c, c.edi);  // 0002B6E9 push edi
    c.ebx = c.ebx;  // 0002B6EA lea ebx, [ebx]
loc_0002B6F0:
    c.edi = R32(c.ebx);  // 0002B6F0 mov edi, [ebx]
    c.ecx = c.edi;  // 0002B6F2 mov ecx, edi
    CallAt(c, 0x000B3640, 0x0002B6F9);  // 0002B6F4 call 0x000B3640
    c.esi = 0u;  // 0002B6F9 xor esi, esi
    goto loc_0002B700;  // 0002B6FB jmp 0x0002B700
loc_0002B700:
    c.eax = R32(c.edi + 0x28u);  // 0002B700 mov eax, [edi+0x28]
    c.eax = R32(c.esi + c.eax * 1);  // 0002B703 mov eax, [esi+eax*1]
    if (c.eax != 0) {  // 0002B708 jz 0x0002B713
        Push(c, c.eax);  // 0002B70A push eax
        CallAt(c, 0x000B56E0, 0x0002B710);  // 0002B70B call 0x000B56E0
        c.esp = c.esp + 0x4u;  // 0002B710 add esp, 0x04
    }
    c.esi = c.esi + 0x4u;  // 0002B713 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x28u)) goto loc_0002B700;  // 0002B719 jl 0x0002B700
    c.ecx = R32(c.esp + 0x14u);  // 0002B71B mov ecx, [esp+0x14]
    c.eax = R32(c.ecx + 0xB014u);  // 0002B71F mov eax, [ecx+0xB014]
    c.ebp = c.ebp + 1u;  // 0002B725 inc ebp
    c.ebx = c.ebx + 0x4u;  // 0002B726 add ebx, 0x04
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0002B6F0;  // 0002B72B jl 0x0002B6F0
    c.edi = Pop(c);  // 0002B72D pop edi
    c.esi = Pop(c);  // 0002B72E pop esi
loc_0002B72F:
    c.ebp = Pop(c);  // 0002B72F pop ebp
    c.ebx = Pop(c);  // 0002B730 pop ebx
    return Ret(c, 0x4);  // 0002B731 ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0002B5F0) { PhysManager_ResetSlots(ctx); }
DECOMP_FUNC(0002B6D0) { PhysManager_FreeBodies(ctx); }

// ---- from g_loop_small4.cpp ----
// Small actor, ragdoll, renderer, game entity, path node, localisation and module helpers with loops or calls through tables in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_loop_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// PhysRagdoll_SetBoundsAndMinMass (00225010): (EAX bounds, ECX ragdoll): the bounds copied to +0x100 and +0x120 set
// to the smallest body mass value (+0x30 of each body) (in: EAX, ECX, EDI)
void PhysRagdoll_SetBoundsAndMinMass(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.eax);
    c.edx = c.ecx + 0x100u;
    W32(c.edx, c.esi);
    c.esi = R32(c.eax + 0x4u);
    W32(c.edx + 0x4u, c.esi);
    c.esi = R32(c.eax + 0x8u);
    W32(c.edx + 0x8u, c.esi);
    c.eax = R32(c.eax + 0xCu);
    W32(c.edx + 0xCu, c.eax);
    c.edx = R32(c.ecx + 0xA0u);
    c.eax = R32(c.ecx + 0x80u);
    W32(c.ecx + 0x120u, c.edx);
    c.edx = R32(c.ecx + 0x84u);
    c.edx = c.edx << 6u;
    c.edx = c.edx + c.eax;
    if (c.edx == c.eax) goto loc_0022506E;
    c.edi = c.edi;
loc_00225050:
    LoadSS(c, 0, R32(c.ecx + 0x120u));
    if (c.xmm[0].f[0] > F(c.eax + 0x30u)) {
        c.esi = R32(c.eax + 0x30u);
        W32(c.ecx + 0x120u, c.esi);
    }
    c.eax = c.eax + 0x40u;
    if (c.eax != c.edx) goto loc_00225050;
loc_0022506E:
    c.esi = Pop(c);
    return Ret(c);
}

// Ragdoll_UpdateJointMotors (002255D0): (ESI ragdoll): each of its eight joints' motor set by the ragdoll's flags
// (+0x504) and the joint's flags (in: ESI, EBX)
void Ragdoll_UpdateJointMotors(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.esi + 0x4A0u;
    c.ebp = 0x8u;
    SetLow8(c.ebx, 0x10u);
loc_002255E0:
    c.ecx = R32(c.edi);
    if (c.ecx == 0) goto loc_0022569A;
    c.eax = R32(c.esi + 0x504u);
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00225609;
    if ((uint32_t(R8(c.ecx + 0xA4u)) & 0x20u) == 0) goto loc_00225609;
    c.eax = R32(c.esi + 0x4CCu);
    Push(c, c.eax);
    goto loc_00225695;
loc_00225609:
    if (((c.eax & 0xFF) & 0x2u) == 0) goto loc_0022561F;
    if ((uint32_t(R8(c.ecx + 0xA4u)) & 0x40u) == 0) goto loc_0022561F;
    c.edx = R32(c.esi + 0x4D0u);
    Push(c, c.edx);
    goto loc_00225695;
loc_0022561F:
    if (((c.eax & 0xFF) & 0x4u) == 0) goto loc_0022564F;
    if ((uint32_t(R8(c.ecx + 0xA4u)) & (c.ebx & 0xFF)) == 0) goto loc_0022564F;
    c.eax = R32(c.esi + 0x4C8u);
    LoadSS(c, 0, R32(c.esi + 0x4C4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x4D8u);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000B6390, 0x0022564D);
    goto loc_0022569A;
loc_0022564F:
    if (((c.eax & 0xFF) & 0x8u) == 0) goto loc_00225686;
    if ((uint32_t(R8(c.ecx + 0xA4u)) & (c.ebx & 0xFF)) == 0) goto loc_00225686;
    c.edx = R32(c.esi + 0x4C8u);
    LoadSS(c, 0, R32(c.esi + 0x4C4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x4D8u);
    c.xmm[1] = X86Xmm{};
    Push(c, c.edx);
    Push(c, c.ecx);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    W32(c.esp, c.xmm[1].u[0]);
    CallAt(c, 0x000B6390, 0x00225684);
    goto loc_0022569A;
loc_00225686:
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) != 0) {
        c.eax = R32(c.esi + 0x4D4u);
        Push(c, c.eax);
        goto loc_00225695;
    }
    Push(c, 0x0u);
loc_00225695:
    CallAt(c, 0x000B63C0, 0x0022569A);
loc_0022569A:
    c.edi = c.edi + 0x4u;
    c.ebp = c.ebp - 1u;
    if (c.ebp != 0) goto loc_002255E0;
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Phys_RemoveEntity (00225AE0): an entity's physics bodies destroyed and their pool slots freed (in: ECX, EDI)
void Phys_RemoveEntity(X86Context& c) {
    c.eax = R32(0x8FCDE4u);
    Push(c, c.ebx);
    c.ebx = 0u;
    if (int32_t(c.eax) <= 0) goto loc_00225B2A;
    Push(c, c.esi);
    c.ecx = c.ecx;
loc_00225AF0:
    c.esi = R32(c.ebx * 4 + 0x8FCCF0u);
    if (R32(c.esi + 0x4u) == c.edi) {
        W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) & 0xFFBFFFFFu);
        c.eax = R32(c.esi + 0x8u);
        Push(c, c.eax);
        CallAt(c, 0x000B56E0, 0x00225B0F);
        c.esp = c.esp + 0x4u;
        c.eax = c.esi;
        c.ecx = 0x8FB490u;
        CallAt(c, 0x0002B150, 0x00225B1E);
        goto loc_00225B21;
    }
    c.ebx = c.ebx + 1u;
loc_00225B21:
    if (int32_t(c.ebx) < int32_t(R32(0x8FCDE4u))) goto loc_00225AF0;
    c.esi = Pop(c);
loc_00225B2A:
    c.ebx = Pop(c);
    return Ret(c);
}

// Ragdoll_UpdateSettle (00225C80): the ragdoll's rest state updated and its settle time counted (in: ECX, EDI)
void Ragdoll_UpdateSettle(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0u;
loc_00225C85:
    c.eax = R32(c.edi + 0x58u);
    c.esi = R32(c.ebx + c.eax * 1);
    if (c.esi != 0) {
        Push(c, 0x41A00000u);
        c.ecx = c.esi;
        CallAt(c, 0x000B7550, 0x00225C9B);
        W32(c.esi + 0x30u, R32(c.esi + 0x30u) | 0x800u);
    }
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.ebx) < int32_t(0x28u)) goto loc_00225C85;
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    c.ecx = c.edi;
    CallAt(c, 0x000B3730, 0x00225CB6);
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x470u)));
    ua = (c.eax & 0xFF);
    W8(c.edi + 0x1D3Cu, uint8_t(0x0u));
    if (ua == 0) goto loc_00225D91;
    LoadSS(c, 1, R32(c.edi + 0x1D38u));
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x10u);
    LoadSS(c, 0, R32(0x83EB20u));
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.edi + 0x1D38u, c.xmm[1].u[0]);
    if (fa >= fb) {
        W8(c.edi + 0x1D3Cu, uint8_t(0x1u));
    }
    c.xmm[2] = c.xmm[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[2] = X86Xmm{};
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {
        W32(c.esp + 0x10u, c.xmm[2].u[0]);
        goto loc_00225D24;
    }
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    if (fa > fb) goto loc_00225D24;
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
loc_00225D24:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x989240u);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    c.esi = 0u;
    c.ebx = c.ebx;
loc_00225D40:
    c.edx = R32(c.edi + 0x28u);
    c.eax = R32(c.esi + c.edx * 1);
    ua = c.eax;
    c.ecx = R32(c.edi + 0x58u);
    c.ecx = R32(c.esi + c.ecx * 1);
    if (ua != 0) {
        LoadSS(c, 0, R32(c.esp + 0x8u));
        W32(c.eax + 0x134u, c.xmm[0].u[0]);
    }
    if (c.ecx != 0) {
        LoadSS(c, 0, R32(c.esp + 0x10u));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC30u);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB5Cu);
        Push(c, c.ecx);
        W32(c.esp, c.xmm[0].u[0]);
        CallAt(c, 0x000B7550, 0x00225D83);
    }
    c.esi = c.esi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x28u)) goto loc_00225D40;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
loc_00225D91:
    c.xmm[0] = X86Xmm{};
    c.esi = Pop(c);
    W32(c.edi + 0x1D38u, c.xmm[0].u[0]);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// PhysRagdoll_RemoveCapsule (00226120): a capsule found by id removed from the ragdoll with its pairs
void PhysRagdoll_RemoveCapsule(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    Push(c, c.esi);
    c.ecx = c.ebp;
    CallAt(c, 0x00224FC0, 0x00226130);
    c.esi = c.eax;
    ua = c.esi;
    W32(c.esp + 0xCu, c.esi);
    if (ua == 0) goto loc_002261F2;
    c.ecx = c.ebp + 0x10u;
    CallAt(c, 0x0002AF10, 0x00226146);
    c.eax = R32(c.ebp + 0xCC4u);
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);
    if (int32_t(ua) <= 0) goto loc_002261F2;
    c.eax = c.ebp + 0xC88u;
    Push(c, c.ebx);
    W32(c.esp + 0x18u, c.eax);
    Push(c, c.edi);
loc_00226168:
    c.ecx = R32(c.esp + 0x1Cu);
    c.ecx = R32(c.ecx);
    if (R32(c.ecx) != c.esi) {
        if (R32(c.ecx + 0x4u) != c.esi) goto loc_002261CC;
    }
    c.edi = R32(c.ebp + 0xCC0u);
    c.eax = c.ebp + 0xC50u;
    c.ecx = c.ecx - c.edi;
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);
    c.ebx = c.ecx;
    c.ecx = R32(c.eax + 0x74u);
    ua = c.ecx; ub = 0x1u;
    c.edx = R32(c.eax + c.ebx * 4 + 0x54u);
    if (ua == ub) {
        CallAt(c, 0x0002B500, 0x0022619B);
        goto loc_002261E0;
    }
    c.ecx = c.ecx - 1u;
    W32(c.eax + 0x74u, c.ecx);
    c.esi = R32(c.eax + c.ecx * 4 + 0x38u);
    c.ecx = c.esi;
    c.ecx = c.ecx - c.edi;
    c.edi = R32(c.eax + c.edx * 4 + 0x38u);
    W32(c.eax + c.edx * 4 + 0x38u, c.esi);
    c.esi = R32(c.eax + 0x74u);
    W32(c.eax + c.esi * 4 + 0x38u, c.edi);
    c.esi = R32(c.eax + 0x74u);
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);
    W32(c.eax + c.ebx * 4 + 0x54u, c.esi);
    c.esi = R32(c.esp + 0x14u);
    W32(c.eax + c.ecx * 4 + 0x54u, c.edx);
    goto loc_002261E0;
loc_002261CC:
    c.ecx = R32(c.esp + 0x10u);
    c.eax = R32(c.esp + 0x1Cu);
    c.ecx = c.ecx + 1u;
    c.eax = c.eax + 0x4u;
    W32(c.esp + 0x10u, c.ecx);
    W32(c.esp + 0x1Cu, c.eax);
loc_002261E0:
    c.edx = R32(c.esp + 0x10u);
    if (int32_t(c.edx) < int32_t(R32(c.ebp + 0xCC4u))) goto loc_00226168;
    c.edi = Pop(c);
    c.ebx = Pop(c);
loc_002261F2:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c, 0x4);
}

// PhysRagdoll_Construct (00226310): (ESI ragdoll): its two arrays of eight 0x40-byte matrices built and its fields
// cleared; returns it (in: ESI)
void PhysRagdoll_Construct(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = c.esi + 0x20u;
    c.ebx = 0x8u;
    c.ebx = c.ebx;
loc_00226320:
    Push(c, 0x1B920u);
    Push(c, 0x3u);
    Push(c, 0x10u);
    Push(c, c.edi);
    CallAt(c, 0x00011240, 0x0022632F);
    c.edi = c.edi + 0x40u;
    c.ebx = c.ebx - 1u;
    if (c.ebx != 0) goto loc_00226320;
    c.edi = c.esi + 0x220u;
    c.ebx = 0x8u;
loc_00226340:
    Push(c, 0x1B920u);
    Push(c, 0x3u);
    Push(c, 0x10u);
    Push(c, c.edi);
    CallAt(c, 0x00011240, 0x0022634F);
    c.edi = c.edi + 0x40u;
    c.ebx = c.ebx - 1u;
    if (c.ebx != 0) goto loc_00226340;
    c.eax = 0u;
    W32(c.esi + 0x420u, c.eax);
    W32(c.esi + 0x440u, c.eax);
    W32(c.esi + 0x44Cu, c.eax);
    W32(c.esi + 0x450u, c.eax);
    c.edx = c.eax;
    c.edx = c.edx | 0x1u;
    W32(c.esi + 0x450u, c.edx);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0xFFFFFFFBu;
    W32(c.esi + 0x450u, c.ecx);
    W32(c.esi + 0x4A0u, c.eax);
    W32(c.esi + 0x4A4u, c.eax);
    W32(c.esi + 0x4A8u, c.eax);
    W32(c.esi + 0x4ACu, c.eax);
    W32(c.esi + 0x4B0u, c.eax);
    W32(c.esi + 0x4B4u, c.eax);
    W32(c.esi + 0x4B8u, c.eax);
    W32(c.esi + 0x4BCu, c.eax);
    c.edi = Pop(c);
    W32(c.esi + 0x4C0u, c.eax);
    c.eax = c.esi;
    c.ebx = Pop(c);
    return Ret(c);
}

// RagdollBodyDefs_Construct (002264F0): (EBX defs): its two arrays of ten 0x40-byte matrices built and its counts
// cleared; returns it (in: EBX)
void RagdollBodyDefs_Construct(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.ebx + 0x10u;
    c.edi = 0xAu;
    c.ebx = c.ebx;
loc_00226500:
    Push(c, 0x1B920u);
    Push(c, 0x3u);
    Push(c, 0x10u);
    Push(c, c.esi);
    CallAt(c, 0x00011240, 0x0022650F);
    c.esi = c.esi + 0x40u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_00226500;
    c.esi = c.ebx + 0x290u;
    c.edi = 0xAu;
loc_00226520:
    Push(c, 0x1B920u);
    Push(c, 0x3u);
    Push(c, 0x10u);
    Push(c, c.esi);
    CallAt(c, 0x00011240, 0x0022652F);
    c.esi = c.esi + 0x40u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_00226520;
    c.edi = Pop(c);
    W32(c.ebx, 0x0u);
    W32(c.ebx + 0x568u, 0x0u);
    c.eax = c.ebx;
    c.esi = Pop(c);
    return Ret(c);
}

// PhysRagdoll_GetBoundingSphere (00229930): the sphere round all the ragdoll's capsules (in: EAX)
void PhysRagdoll_GetBoundingSphere(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x14u;
    Push(c, c.ebx);
    c.ebx = R32(c.ebp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.eax;
    c.eax = R32(c.ebp + 0x8u);
    c.ecx = R32(c.esi + 0xBF0u);
    Push(c, c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x0002A910, 0x00229951);
    c.eax = R32(c.esi + 0xC44u);
    c.esp = c.esp + 0x8u;
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_00229995;
    c.esi = c.esi + 0xBF4u;
    c.edi = c.eax - 0x1u;
loc_00229968:
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.ecx = R32(c.esi);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    CallAt(c, 0x0002A910, 0x00229979);
    c.eax = R32(c.esp + 0x14u);
    c.ecx = R32(c.ebp + 0x8u);
    Push(c, c.eax);
    c.edx = c.ebx;
    c.eax = c.esp + 0x1Cu;
    CallAt(c, 0x0002A230, 0x0022998C);
    c.esp = c.esp + 0xCu;
    c.esi = c.esi + 0x4u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_00229968;
loc_00229995:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}

// PhysRagdoll_ComputeBounds (00229C90): the ragdoll's bounding sphere merged from its bodies (in: ECX, EDI)
void PhysRagdoll_ComputeBounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.eax = R32(c.edi + 0x80u);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ecx = c.eax + 0x20u;
    Push(c, c.esi);
    c.esi = R32(c.ecx);
    c.ebx = c.edi + 0x90u;
    c.edx = c.ebx;
    W32(c.edx, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    W32(c.edx + 0x4u, c.esi);
    c.esi = R32(c.ecx + 0x8u);
    W32(c.edx + 0x8u, c.esi);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.edx + 0xCu, c.ecx);
    c.edx = R32(c.eax + 0x30u);
    c.eax = R32(c.edi + 0x84u);
    ua = c.eax; ub = 0x1u;
    c.ebp = c.edi + 0xA0u;
    W32(c.ebp, c.edx);
    if (int32_t(ua) <= int32_t(ub)) goto loc_00229D0A;
    c.eax = c.eax - 1u;
    c.esi = 0x40u;
    W32(c.esp + 0xCu, c.eax);
    c.esp = c.esp;
loc_00229CE0:
    c.eax = R32(c.edi + 0x80u);
    c.ecx = R32(c.eax + c.esi * 1 + 0x30u);
    c.eax = c.eax + c.esi;
    Push(c, c.ecx);
    c.eax = c.eax + 0x20u;
    c.edx = c.ebp;
    c.ecx = c.ebx;
    CallAt(c, 0x0002A230, 0x00229CF9);
    c.eax = R32(c.esp + 0x10u);
    c.esp = c.esp + 0x4u;
    c.esi = c.esi + 0x40u;
    c.eax = c.eax - 1u;
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);
    if (ua != 0) goto loc_00229CE0;
loc_00229D0A:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Ragdoll_UpdateAll (00230350): every active ragdoll updated (in: ECX)
void Ragdoll_UpdateAll(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x8F0464u);
    c.esi = 0x8F02E0u;
    c.edi = c.edi * 4 + 0x8F02E0u;
    if (c.edi == c.esi) goto loc_00230381;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x10u);
    c.ecx = c.ecx;
loc_00230370:
    c.eax = R32(c.esi);
    Push(c, c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x002301F0, 0x00230379);
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_00230370;
    c.ebx = Pop(c);
loc_00230381:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Ragdoll_UpdateAllFromEntities (00230390): each ragdoll's launch target updated from its entity's matrix
void Ragdoll_UpdateAllFromEntities(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x44u;
    Push(c, c.ebx);
    c.ebx = R32(0x8F0464u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0x8F02E0u;
    c.ebx = c.ebx * 4 + 0x8F02E0u;
    if (c.ebx == c.edi) goto loc_002303E2;
loc_002303B2:
    c.esi = R32(c.edi);
    c.ecx = R32(c.esi);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002DE120, 0x002303C1);
    LoadSS(c, 0, R32(c.ebp + 0x8u));
    Push(c, c.esi);
    CallAt(c, 0x0022C760, 0x002303CC);
    c.ecx = R32(c.esi + 0x568u);
    if (c.ecx != 0) {
        CallAt(c, 0x000B31F0, 0x002303DB);
    }
    c.edi = c.edi + 0x4u;
    if (c.edi != c.ebx) goto loc_002303B2;
loc_002303E2:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// PhysRagdoll_Collide (00231770): the ragdoll's capsules collided with the world and with each other (in: EBX)
void PhysRagdoll_Collide(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x18u;
    c.eax = R32(c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.edx = c.esp + 0x14u;
    W32(0x95F6F0u, c.eax);
    Push(c, c.edx);
    c.eax = c.ebx;
    CallAt(c, 0x00229930, 0x00231793);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    CallAt(c, 0x0022D7D0, 0x002317A2);
    c.edx = R32(c.ebx + 0xC44u);
    c.eax = c.ebx + c.edx * 4 + 0xBF0u;
    c.edi = c.ebx + 0xBF0u;
    c.esp = c.esp + 0x8u;
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);
    if (ua == ub) goto loc_002317E0;
loc_002317C0:
    c.esi = R32(c.edi);
    c.eax = c.esi;
    CallAt(c, 0x0002A340, 0x002317C9);
    Push(c, c.esi);
    CallAt(c, 0x0002A5D0, 0x002317CF);
    Push(c, c.esi);
    CallAt(c, 0x0002A620, 0x002317D5);
    c.eax = R32(c.esp + 0xCu);
    c.edi = c.edi + 0x4u;
    if (c.edi != c.eax) goto loc_002317C0;
loc_002317E0:
    c.eax = R32(c.ebx + 0xCC4u);
    c.esi = c.ebx + 0xC88u;
    c.edi = c.ebx + c.eax * 4 + 0xC88u;
    if (c.edi == c.esi) goto loc_00231806;
loc_002317F7:
    c.ecx = R32(c.esi);
    Push(c, c.ecx);
    CallAt(c, 0x00229D20, 0x002317FF);
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002317F7;
loc_00231806:
    c.eax = c.ebx;
    CallAt(c, 0x0002AB10, 0x0023180D);
    c.edi = Pop(c);
    W32(0x95F6F0u, 0x0u);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Ragdoll_CollideAll (00233B80): every active ragdoll collided
void Ragdoll_CollideAll(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x8F0464u);
    c.esi = 0x8F02E0u;
    c.edi = c.edi * 4 + 0x8F02E0u;
    if (c.edi == c.esi) goto loc_00233BBF;
    Push(c, c.ebx);
    c.esp = c.esp;
loc_00233BA0:
    c.eax = R32(c.esi);
    c.eax = R32(c.eax + 0x568u);
    if (c.eax != 0) {
        c.ebx = c.eax + 0x1010u;
        CallAt(c, 0x00231770, 0x00233BB7);
    }
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_00233BA0;
    c.ebx = Pop(c);
loc_00233BBF:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00225010) { decomp::PhysRagdoll_SetBoundsAndMinMass(ctx); }
DECOMP_FUNC(002255D0) { decomp::Ragdoll_UpdateJointMotors(ctx); }
DECOMP_FUNC(00225AE0) { decomp::Phys_RemoveEntity(ctx); }
DECOMP_FUNC(00225C80) { decomp::Ragdoll_UpdateSettle(ctx); }
DECOMP_FUNC(00226120) { decomp::PhysRagdoll_RemoveCapsule(ctx); }
DECOMP_FUNC(00226310) { decomp::PhysRagdoll_Construct(ctx); }
DECOMP_FUNC(002264F0) { decomp::RagdollBodyDefs_Construct(ctx); }
DECOMP_FUNC(00229930) { decomp::PhysRagdoll_GetBoundingSphere(ctx); }
DECOMP_FUNC(00229C90) { decomp::PhysRagdoll_ComputeBounds(ctx); }
DECOMP_FUNC(00230350) { decomp::Ragdoll_UpdateAll(ctx); }
DECOMP_FUNC(00230390) { decomp::Ragdoll_UpdateAllFromEntities(ctx); }
DECOMP_FUNC(00231770) { decomp::PhysRagdoll_Collide(ctx); }
DECOMP_FUNC(00233B80) { decomp::Ragdoll_CollideAll(ctx); }

// ---- from g_mid_small4.cpp ----
// Mid-sized actor, game entity, vehicle, weapon, path node and localisation functions with drafts complete in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_mid_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// RagdollBodyDef_Set (00225100): a ragdoll body def's bones, shape and sizes set (in: EAX)
void RagdollBodyDef_Set(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.ecx = R32(c.esp + 0x58u);
    c.edx = R32(c.esp + 0x54u);
    c.esi = R32(c.esp + 0x50u);
    c.edi = R32(c.esp + 0x4Cu);
    W32(c.eax + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.eax + 0x34u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    c.ebx = R32(c.esp + 0x14u);
    W32(c.eax, c.ebx);
    c.ebx = R32(c.esp + 0x18u);
    W32(c.eax + 0x4u, c.ebx);
    c.ebp = R32(c.esp + 0x24u);
    c.ebp = R32(c.ebp);
    LoadSS(c, 0, R32(c.esp + 0x2Cu));
    c.ebx = c.eax + 0x10u;
    W32(c.ebx, c.ebp);
    c.ebp = R32(c.esp + 0x24u);
    c.ebp = R32(c.ebp + 0x4u);
    W32(c.ebx + 0x4u, c.ebp);
    c.ebp = R32(c.esp + 0x24u);
    c.ebp = R32(c.ebp + 0x8u);
    W32(c.ebx + 0x8u, c.ebp);
    c.ebp = R32(c.esp + 0x24u);
    c.ebp = R32(c.ebp + 0xCu);
    W32(c.ebx + 0xCu, c.ebp);
    c.ebx = R32(c.esp + 0x28u);
    W32(c.eax + 0x38u, c.ebx);
    c.ebx = R32(c.esp + 0x38u);
    W32(c.eax + 0xB4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x30u));
    W32(c.eax + 0xDCu, c.ebx);
    c.ebx = R32(c.esp + 0x3Cu);
    W32(c.eax + 0xD0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x34u));
    W32(c.eax + 0xE0u, c.ebx);
    c.ebx = R32(c.esp + 0x40u);
    W32(c.eax + 0xD4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    W32(c.eax + 0xECu, c.ebx);
    W32(c.eax + 0xF0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x48u));
    W32(c.eax + 0xF4u, c.xmm[0].u[0]);
    c.ebp = R32(c.edi);
    c.ebx = c.eax + 0x120u;
    W32(c.ebx, c.ebp);
    c.ebp = R32(c.edi + 0x4u);
    W32(c.ebx + 0x4u, c.ebp);
    c.ebp = R32(c.edi + 0x8u);
    W32(c.ebx + 0x8u, c.ebp);
    c.edi = R32(c.edi + 0xCu);
    W32(c.ebx + 0xCu, c.edi);
    c.ebx = R32(c.esi);
    c.edi = c.eax + 0x130u;
    W32(c.edi, c.ebx);
    c.ebx = R32(c.esi + 0x4u);
    W32(c.edi + 0x4u, c.ebx);
    c.ebx = R32(c.esi + 0x8u);
    W32(c.edi + 0x8u, c.ebx);
    c.esi = R32(c.esi + 0xCu);
    W32(c.edi + 0xCu, c.esi);
    c.edi = R32(c.edx);
    c.esi = c.eax + 0x140u;
    W32(c.esi, c.edi);
    c.edi = R32(c.edx + 0x4u);
    W32(c.esi + 0x4u, c.edi);
    c.edi = R32(c.edx + 0x8u);
    W32(c.esi + 0x8u, c.edi);
    c.edx = R32(c.edx + 0xCu);
    W32(c.esi + 0xCu, c.edx);
    c.edx = R32(c.ecx);
    c.eax = c.eax + 0x150u;
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.eax + 0x8u, c.edx);
    c.ecx = R32(c.ecx + 0xCu);
    c.ebp = Pop(c);
    W32(c.eax + 0xCu, c.ecx);
    c.ebx = Pop(c);
    return Ret(c, 0x48);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00225100) { decomp::RagdollBodyDef_Set(ctx); }

// ---- from g_small4.cpp ----
// Small ragdoll, memory pool, game entity, trigger, turret and command helpers in 0x225000-0x26FFFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Ragdoll_StorePointer (00225000): (EAX slot, ECX value): the value stored in the slot (in: EAX, ECX)
void Ragdoll_StorePointer(X86Context& c) {
    W32(c.eax, c.ecx);
    return Ret(c);
}

// Ragdoll_NoOpCallback (00225370): does nothing (a physics callback left empty)
void Ragdoll_NoOpCallback(X86Context& c) {
    return Ret(c);
}

// Ragdoll_SetJointDamping (002256B0): (EAX ragdoll): the damping of its four joints (+0x4A0..+0x4AC, fields +0x64 and
// +0x68) from its settings: the first setting over the frame time while settling (+0x428 above the threshold), else
// the second and third times a constant over the frame time (in: EAX)
void Ragdoll_SetJointDamping(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.eax + 0x428u));
    fa = c.xmm[0].f[0]; fb = F(0x83EBF8u);
    c.edx = R32(c.eax + 0x4A4u);
    c.ecx = R32(c.eax + 0x420u);
    if (fa > fb) {
        LoadSS(c, 0, R32(c.ecx + 0x50u));
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x8DB410u);
        W32(c.edx + 0x64u, c.xmm[0].u[0]);
        c.ecx = R32(c.eax + 0x4A0u);
        W32(c.ecx + 0x64u, c.xmm[0].u[0]);
        c.edx = R32(c.eax + 0x4A4u);
        W32(c.edx + 0x68u, c.xmm[0].u[0]);
        c.ecx = R32(c.eax + 0x4A0u);
        W32(c.ecx + 0x68u, c.xmm[0].u[0]);
        c.edx = R32(c.eax + 0x4ACu);
        W32(c.edx + 0x64u, c.xmm[0].u[0]);
        c.ecx = R32(c.eax + 0x4A8u);
        W32(c.ecx + 0x64u, c.xmm[0].u[0]);
        c.edx = R32(c.eax + 0x4ACu);
        W32(c.edx + 0x68u, c.xmm[0].u[0]);
        c.eax = R32(c.eax + 0x4A8u);
        W32(c.eax + 0x68u, c.xmm[0].u[0]);
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.ecx + 0x54u));
    LoadSS(c, 1, R32(0x83EB20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x8DB410u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    W32(c.edx + 0x64u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x4A0u);
    W32(c.ecx + 0x64u, c.xmm[0].u[0]);
    c.edx = R32(c.eax + 0x4ACu);
    W32(c.edx + 0x64u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x4A8u);
    W32(c.ecx + 0x64u, c.xmm[0].u[0]);
    c.edx = R32(c.eax + 0x420u);
    LoadSS(c, 0, R32(c.edx + 0x58u));
    c.ecx = R32(c.eax + 0x4A4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    W32(c.ecx + 0x68u, c.xmm[0].u[0]);
    c.edx = R32(c.eax + 0x4A0u);
    W32(c.edx + 0x68u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x4ACu);
    W32(c.ecx + 0x68u, c.xmm[0].u[0]);
    c.edx = R32(c.eax + 0x4A8u);
    W32(c.edx + 0x68u, c.xmm[0].u[0]);
    return Ret(c);
}

// Ragdoll_CacheBip01Bones (00226220): the ragdoll's Bip01 bone indexes looked up in its DObj and cached, one each
// (in: EAX)
void Ragdoll_CacheBip01Bones(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x22Cu);
    Push(c, 0x832A30u);
    Push(c, c.esi);
    CallAt(c, 0x0023A340, 0x00226232);
    Push(c, 0x83C714u);
    Push(c, c.esi);
    W32(0x8DB3D8u, c.eax);
    CallAt(c, 0x0023A340, 0x00226242);
    Push(c, 0x83C700u);
    Push(c, c.esi);
    W32(0x8DB3DCu, c.eax);
    CallAt(c, 0x0023A340, 0x00226252);
    Push(c, 0x83C6F0u);
    Push(c, c.esi);
    W32(0x8DB3E0u, c.eax);
    CallAt(c, 0x0023A340, 0x00226262);
    Push(c, 0x83C67Cu);
    Push(c, c.esi);
    W32(0x8DB3E4u, c.eax);
    CallAt(c, 0x0023A340, 0x00226272);
    Push(c, 0x83C6DCu);
    Push(c, c.esi);
    W32(0x8DB3E8u, c.eax);
    CallAt(c, 0x0023A340, 0x00226282);
    Push(c, 0x83C6CCu);
    Push(c, c.esi);
    W32(0x8DB3ECu, c.eax);
    CallAt(c, 0x0023A340, 0x00226292);
    Push(c, 0x83C66Cu);
    Push(c, c.esi);
    W32(0x8DB3F0u, c.eax);
    CallAt(c, 0x0023A340, 0x002262A2);
    Push(c, 0x83C6BCu);
    Push(c, c.esi);
    W32(0x8DB3F4u, c.eax);
    CallAt(c, 0x0023A340, 0x002262B2);
    Push(c, 0x83C6ACu);
    Push(c, c.esi);
    W32(0x8DB3F8u, c.eax);
    CallAt(c, 0x0023A340, 0x002262C2);
    Push(c, 0x83C65Cu);
    Push(c, c.esi);
    W32(0x8DB3FCu, c.eax);
    CallAt(c, 0x0023A340, 0x002262D2);
    Push(c, 0x83C69Cu);
    Push(c, c.esi);
    W32(0x8DB400u, c.eax);
    CallAt(c, 0x0023A340, 0x002262E2);
    Push(c, 0x83C68Cu);
    Push(c, c.esi);
    W32(0x8DB404u, c.eax);
    CallAt(c, 0x0023A340, 0x002262F2);
    Push(c, 0x83C64Cu);
    Push(c, c.esi);
    W32(0x8DB408u, c.eax);
    CallAt(c, 0x0023A340, 0x00226302);
    W32(0x8DB40Cu, c.eax);
    c.esi = Pop(c);
    return Ret(c);
}

// Ragdoll_Update (002301F0): the ragdoll's frame: settle, bodies written to the pose, bone poses blended, "ragdoll
// done" notified and its physics freed when it ends
void Ragdoll_Update(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x568u);
    if (c.edi == 0) goto loc_002302CA;
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.esi);
    c.esi = R32(c.ebp);
    Push(c, c.eax);
    CallAt(c, 0x00225C80, 0x00230212);
    c.ecx = c.edi;
    CallAt(c, 0x000B3690, 0x00230219);
    LoadSS(c, 0, R32(c.edi + 0x1D40u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x14u);
    LoadSS(c, 1, R32(c.edi + 0x1D44u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        Push(c, c.ecx);
        W32(c.edi + 0x1D40u, c.xmm[0].u[0]);
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, c.esi);
        c.edi = c.edi + 0x4B0u;
        Push(c, c.edi);
        CallAt(c, 0x0022B500, 0x00230253);
        goto loc_0023025B;
    }
    Push(c, c.esi);
    CallAt(c, 0x0022C0F0, 0x0023025B);
loc_0023025B:
    c.ecx = R32(c.ebp + 0x568u);
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1D3Cu)));
    if ((c.eax & 0xFF) == 0) {
        c.edx = R32(c.ebp);
        LoadSS(c, 0, R32(0x83F10Cu));
        if (!(c.xmm[0].f[0] > F(c.edx + 0x148u))) goto loc_002302C9;
    }
    c.eax = R32(0x97A754u);
    c.esi = R32(c.ebp);
    Push(c, c.eax);
    CallAt(c, 0x002B75C0, 0x0023028D);
    c.ecx = R32(c.ebp + 0x568u);
    if (c.ecx == 0) goto loc_002302C9;
    c.esi = R32(c.ebp);
    CallAt(c, 0x000B3690, 0x0023029F);
    Push(c, c.esi);
    CallAt(c, 0x0022C0F0, 0x002302A5);
    c.eax = R32(c.ebp + 0x568u);
    c.ecx = 0x8F0470u;
    CallAt(c, 0x0002B0A0, 0x002302B5);
    c.ecx = R32(c.ebp);
    W32(c.ebp + 0x568u, 0x0u);
    W8(c.ecx + 0x294u, uint8_t(0x0u));
loc_002302C9:
    c.esi = Pop(c);
loc_002302CA:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}

// Ragdoll_StartPhysics (00234380): the ragdoll's physics started: old objects destroyed, state initialised and the
// ragdoll built (in: EBX)
void Ragdoll_StartPhysics(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = R32(c.ebp + 0x568u);
    if (c.esi != 0) {
        c.ecx = c.esi;
        W32(c.esi + 0x1D34u, c.ebx);
        CallAt(c, 0x000B3640, 0x0023439D);
        c.ecx = c.esi;
        CallAt(c, 0x000B3050, 0x002343A4);
        c.xmm[0] = X86Xmm{};
        W8(c.esi + 0x1D3Cu, uint8_t(0x0u));
        W32(c.esi + 0x1D38u, c.xmm[0].u[0]);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c, 0x4);
    }
    c.eax = R32(0x8FB484u);
    ua = c.eax; ub = 0x6u;
    Push(c, c.edi);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002343E1;
    c.edi = R32(c.eax * 4 + 0x8FB450u);
    c.eax = c.eax + 1u;
    ua = c.edi;
    W32(0x8FB484u, c.eax);
    if (ua == 0) goto loc_002343E1;
    Push(c, c.ebp);
    CallAt(c, 0x00029CE0, 0x002343DD);
    c.esi = c.eax;
    goto loc_002343E3;
loc_002343E1:
    c.esi = 0u;
loc_002343E3:
    c.eax = R32(c.ebp);
    Push(c, c.eax);
    W32(c.ebp + 0x568u, c.esi);
    Push(c, c.esi);
    W32(c.esi + 0x1D34u, c.ebx);
    CallAt(c, 0x00231860, 0x002343F9);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x1D40u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EB24u));
    c.ecx = c.esi;
    W32(c.esi + 0x1D44u, c.xmm[0].u[0]);
    CallAt(c, 0x000B3050, 0x0023441B);
    c.xmm[0] = X86Xmm{};
    W8(c.esi + 0x1D3Cu, uint8_t(0x0u));
    W32(c.esi + 0x1D38u, c.xmm[0].u[0]);
    c.ebp = R32(c.ebp);
    c.eax = R32(c.ebp + 0x2A4u);
    c.edi = Pop(c);
    c.eax = c.eax | 0x410000u;
    c.esi = Pop(c);
    W32(c.ebp + 0x2A4u, c.eax);
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// PhysBody_Clear (002492F0): the physics body's script strings cleared and its fields reset (in: EDI)
void PhysBody_Clear(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    c.esi = c.edi + 0x38u;
    c.ecx = c.esi;
    W16(c.edi, uint16_t(0xFFFFu));
    W16(c.edi + 0x2u, uint16_t(0x0u));
    W32(c.edi + 0x4u, c.xmm[0].u[0]);
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    W32(c.edi + 0xCu, c.xmm[0].u[0]);
    W32(c.edi + 0x10u, c.xmm[0].u[0]);
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.edi + 0x18u, c.xmm[0].u[0]);
    W32(c.edi + 0x14u, c.xmm[0].u[0]);
    W32(c.edi + 0x28u, c.xmm[0].u[0]);
    W32(c.edi + 0x24u, c.xmm[0].u[0]);
    W32(c.edi + 0x20u, c.xmm[0].u[0]);
    W32(c.edi + 0x34u, c.xmm[0].u[0]);
    W32(c.edi + 0x30u, c.xmm[0].u[0]);
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);
    CallAt(c, 0x0011D660, 0x0024934A);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x00249352);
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
    c.esi = c.edi + 0x78u;
    c.ecx = c.esi;
    CallAt(c, 0x0011D660, 0x002493D1);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x002493D9);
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
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00225000) { decomp::Ragdoll_StorePointer(ctx); }
DECOMP_FUNC(00225370) { decomp::Ragdoll_NoOpCallback(ctx); }
DECOMP_FUNC(002256B0) { decomp::Ragdoll_SetJointDamping(ctx); }
DECOMP_FUNC(00226220) { decomp::Ragdoll_CacheBip01Bones(ctx); }
DECOMP_FUNC(002301F0) { decomp::Ragdoll_Update(ctx); }
DECOMP_FUNC(00234380) { decomp::Ragdoll_StartPhysics(ctx); }
DECOMP_FUNC(002492F0) { decomp::PhysBody_Clear(ctx); }

// ---- from g_small5.cpp ----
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
namespace decomp {
namespace {

using namespace decomp::regs;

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
}  // namespace
}  // namespace
DECOMP_FUNC(002250E0) { decomp::PhysObj_ResetState(ctx); }
DECOMP_FUNC(00225BA0) { decomp::Phys_FreeEntity(ctx); }
DECOMP_FUNC(002266F0) { decomp::PhysRagdoll_AllocNext(ctx); }
DECOMP_FUNC(00229910) { decomp::Ragdoll_CalcBasePose(ctx); }
DECOMP_FUNC(00229D10) { decomp::PhysRagdoll_SetOwnerAndBounds(ctx); }
DECOMP_FUNC(0022EB70) { decomp::Ragdoll_UpdateBlend(ctx); }
DECOMP_FUNC(002316E0) { decomp::Phys_ApplyDefaultImpulse(ctx); }

// ---- from sys_small.cpp ----
// Small system functions: collision pools and trace settings, physics resets, the sound system, the file system and
// its requests, the save device, and the script VM's import calls and string helpers (its result setters, which
// suspend the script thread, are left to the recompiled code).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// CM_SetQueryOrigin2D: the two words of the argument kept at 0x90a850 (the collision query's 2D point)
void CM_SetQueryOrigin2D(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B2FF0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 000B2FF4 mov ecx, [eax]
    W32(0x90A850u, c.ecx);  // 000B2FF6 mov [0x0090A850], ecx
    c.edx = R32(c.eax + 0x4u);  // 000B2FFC mov edx, [eax+0x04]
    W32(0x90A854u, c.edx);  // 000B2FFF mov [0x0090A854], edx
    return Ret(c);  // 000B3005 ret
}

// CM_Box12_Clear: twelve words at ecx cleared
void CM_Box12_Clear(X86Context& c) {
    c.eax = c.ecx;  // 000B4000 mov eax, ecx
    c.ecx = 0u;  // 000B4002 xor ecx, ecx
    W32(c.eax, c.ecx);  // 000B4004 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 000B4006 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 000B4009 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 000B400C mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 000B400F mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 000B4012 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 000B4015 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 000B4018 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 000B401B mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 000B401E mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 000B4021 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 000B4024 mov [eax+0x2C], ecx
    return Ret(c);  // 000B4027 ret
}

// CM_SetTraceStart: the trace settings (0x90a87c): two words and a float of the arguments kept at +0x14..+0x1c
void CM_SetTraceStart(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4070 mov eax, [0x0090A87C]
    c.ecx = R32(c.esp + 0x4u);  // 000B4075 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000B4079 movss xmm0, dword ptr [esp+0x0C]
    W32(c.eax + 0x14u, c.ecx);  // 000B407F mov [eax+0x14], ecx
    c.edx = R32(0x90A87Cu);  // 000B4082 mov edx, [0x0090A87C]
    c.eax = R32(c.esp + 0x8u);  // 000B4088 mov eax, [esp+0x08]
    W32(c.edx + 0x18u, c.eax);  // 000B408C mov [edx+0x18], eax
    c.ecx = R32(0x90A87Cu);  // 000B408F mov ecx, [0x0090A87C]
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 000B4095 movss [ecx+0x1C], xmm0
    return Ret(c);  // 000B409A ret
}

// CM_SetTraceEnd: the trace settings (0x90a87c): two words and a float of the arguments kept at +0x20..+0x28
void CM_SetTraceEnd(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B40D0 mov eax, [0x0090A87C]
    c.ecx = R32(c.esp + 0x4u);  // 000B40D5 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000B40D9 movss xmm0, dword ptr [esp+0x0C]
    W32(c.eax + 0x20u, c.ecx);  // 000B40DF mov [eax+0x20], ecx
    c.edx = R32(0x90A87Cu);  // 000B40E2 mov edx, [0x0090A87C]
    c.eax = R32(c.esp + 0x8u);  // 000B40E8 mov eax, [esp+0x08]
    W32(c.edx + 0x24u, c.eax);  // 000B40EC mov [edx+0x24], eax
    c.ecx = R32(0x90A87Cu);  // 000B40EF mov ecx, [0x0090A87C]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 000B40F5 movss [ecx+0x28], xmm0
    return Ret(c);  // 000B40FA ret
}

// CM_TraceThunk: the trace settings (0x90a87c) and the argument passed on to 0xbe640
void CM_TraceThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4170 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4174 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B417A push eax
    CallAt(c, 0x000BE640, 0x000B4180);  // 000B417B call 0x000BE640
    return Ret(c);  // 000B4180 ret
}

// CM_Pool1C0_Reset: a pool of 0x1c0-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool1C0_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B57A0 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B57A3 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B57A7 jle 0x000B57D0
        Push(c, c.ebx);  // 000B57A9 push ebx
        c.edx = 0u;  // 000B57AA xor edx, edx
        Push(c, c.edi);  // 000B57AC push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B57B0 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B57B3 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B57B6 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B57B8 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B57BB add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B57BD mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B57C0 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B57C3 inc eax
            c.edx = c.edx + 0x1C0u;  // 000B57C4 add edx, 0x1C0
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B57CC jl 0x000B57B0
        c.edi = Pop(c);  // 000B57CE pop edi
        c.ebx = Pop(c);  // 000B57CF pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B57D0 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B57D7 ret
}

// CM_Pool170_Reset: a pool of 0x170-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool170_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B57E0 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B57E3 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B57E7 jle 0x000B5810
        Push(c, c.ebx);  // 000B57E9 push ebx
        c.edx = 0u;  // 000B57EA xor edx, edx
        Push(c, c.edi);  // 000B57EC push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B57F0 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B57F3 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B57F6 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B57F8 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B57FB add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B57FD mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B5800 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B5803 inc eax
            c.edx = c.edx + 0x170u;  // 000B5804 add edx, 0x170
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B580C jl 0x000B57F0
        c.edi = Pop(c);  // 000B580E pop edi
        c.ebx = Pop(c);  // 000B580F pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B5810 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B5817 ret
}

// CM_Pool30_Reset: a pool of 0x30-byte entries reset: the back pointer (+0x2c) of each entry in use cleared, then every index and entry address put back in order, none in use
void CM_Pool30_Reset(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 000B5820 mov eax, [ecx+0x10]
    c.edx = 0u;  // 000B5823 xor edx, edx
    // test eax, eax
    if (int32_t(c.eax) > 0) {  // 000B5827 jle 0x000B584B
        // lea esp, [esp]: no change
        do {
            c.eax = R32(c.ecx + 0x4u);  // 000B5830 mov eax, [ecx+0x04]
            c.eax = R32(c.eax + c.edx * 4);  // 000B5833 mov eax, [eax+edx*4]
            c.eax = R32(c.eax + 0x2Cu);  // 000B5836 mov eax, [eax+0x2C]
            // test eax, eax
            if (c.eax != 0) {  // 000B583B jz 0x000B5843
                W32(c.eax, 0x0u);  // 000B583D mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.ecx + 0x10u);  // 000B5843 mov eax, [ecx+0x10]
            c.edx = c.edx + 1u;  // 000B5846 inc edx
            // cmp edx, eax
        } while (int32_t(c.edx) < int32_t(c.eax));  // 000B5849 jl 0x000B5830
    }
    c.edx = R32(c.ecx + 0xCu);  // 000B584B mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B584E xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B5852 jle 0x000B5875
        Push(c, c.ebx);  // 000B5854 push ebx
        c.edx = 0u;  // 000B5855 xor edx, edx
        Push(c, c.edi);  // 000B5857 push edi
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B5858 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B585B mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B585E mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B5860 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B5863 add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B5865 mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B5868 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B586B inc eax
            c.edx = c.edx + 0x30u;  // 000B586C add edx, 0x30
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B5871 jl 0x000B5858
        c.edi = Pop(c);  // 000B5873 pop edi
        c.ebx = Pop(c);  // 000B5874 pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B5875 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B587C ret
}

// CM_Pool50_Reset: a pool of 0x50-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool50_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B5880 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B5883 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B5887 jle 0x000B58AD
        Push(c, c.ebx);  // 000B5889 push ebx
        c.edx = 0u;  // 000B588A xor edx, edx
        Push(c, c.edi);  // 000B588C push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B5890 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B5893 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B5896 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B5898 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B589B add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B589D mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B58A0 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B58A3 inc eax
            c.edx = c.edx + 0x50u;  // 000B58A4 add edx, 0x50
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B58A9 jl 0x000B5890
        c.edi = Pop(c);  // 000B58AB pop edi
        c.ebx = Pop(c);  // 000B58AC pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B58AD mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B58B4 ret
}

// CM_Pool60_Reset: a pool of 0x60-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool60_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B5900 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B5903 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B5907 jle 0x000B592D
        Push(c, c.ebx);  // 000B5909 push ebx
        c.edx = 0u;  // 000B590A xor edx, edx
        Push(c, c.edi);  // 000B590C push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B5910 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B5913 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B5916 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B5918 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B591B add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B591D mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B5920 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B5923 inc eax
            c.edx = c.edx + 0x60u;  // 000B5924 add edx, 0x60
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B5929 jl 0x000B5910
        c.edi = Pop(c);  // 000B592B pop edi
        c.ebx = Pop(c);  // 000B592C pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B592D mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B5934 ret
}

// CM_Pool10_Reset: a pool of 0x10-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool10_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B5940 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B5943 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B5947 jle 0x000B596D
        Push(c, c.ebx);  // 000B5949 push ebx
        c.edx = 0u;  // 000B594A xor edx, edx
        Push(c, c.edi);  // 000B594C push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B5950 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B5953 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B5956 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B5958 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B595B add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B595D mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B5960 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B5963 inc eax
            c.edx = c.edx + 0x10u;  // 000B5964 add edx, 0x10
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B5969 jl 0x000B5950
        c.edi = Pop(c);  // 000B596B pop edi
        c.ebx = Pop(c);  // 000B596C pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B596D mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B5974 ret
}

// CM_Pool1B0_Reset: a pool of 0x1b0-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool1B0_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B61B0 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B61B3 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B61B7 jle 0x000B61E0
        Push(c, c.ebx);  // 000B61B9 push ebx
        c.edx = 0u;  // 000B61BA xor edx, edx
        Push(c, c.edi);  // 000B61BC push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B61C0 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B61C3 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B61C6 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B61C8 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B61CB add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B61CD mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B61D0 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B61D3 inc eax
            c.edx = c.edx + 0x1B0u;  // 000B61D4 add edx, 0x1B0
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B61DC jl 0x000B61C0
        c.edi = Pop(c);  // 000B61DE pop edi
        c.ebx = Pop(c);  // 000B61DF pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B61E0 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B61E7 ret
}

// CM_Pool1C0_Init: a pool of N 0x1c0-byte entries carved out of the arena (second argument; none when it does not fit) and reset (ret 8)
void CM_Pool1C0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C0360 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C0361 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C0367 jle 0x000C03AF
        c.eax = c.esi;  // 000C0369 mov eax, esi
        Push(c, c.ebx);  // 000C036B push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1C8u));  // 000C036C imul eax, eax, 0x1C8
        Push(c, c.edi);  // 000C0372 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C0373 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C0377 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C037A mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C037D mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C0380 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C0383 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C0386 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C038A jnbe 0x000C0391
            W32(c.edi + 0x8u, c.eax);  // 000C038C mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C0391 xor edx, edx
        }
        c.eax = c.esi;  // 000C0393 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1C0u));  // 000C0395 imul eax, eax, 0x1C0
        c.eax = c.eax + c.edx;  // 000C039B add eax, edx
        W32(c.ecx, c.edx);  // 000C039D mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C039F lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C03A2 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C03A5 mov [ecx+0x08], edx
        CallAt(c, 0x000B57A0, 0x000C03AD);  // 000C03A8 call 0x000B57A0
        c.edi = Pop(c);  // 000C03AD pop edi
        c.ebx = Pop(c);  // 000C03AE pop ebx
    }
    c.esi = Pop(c);  // 000C03AF pop esi
    return Ret(c, 0x8);  // 000C03B0 ret 0x08
}

// CM_Pool170_Init: a pool of N 0x170-byte entries carved out of the arena and reset (ret 8)
void CM_Pool170_Init(X86Context& c) {
    Push(c, c.esi);  // 000C03C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C03C1 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C03C7 jle 0x000C040F
        c.eax = c.esi;  // 000C03C9 mov eax, esi
        Push(c, c.ebx);  // 000C03CB push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x178u));  // 000C03CC imul eax, eax, 0x178
        Push(c, c.edi);  // 000C03D2 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C03D3 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C03D7 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C03DA mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C03DD mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C03E0 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C03E3 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C03E6 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C03EA jnbe 0x000C03F1
            W32(c.edi + 0x8u, c.eax);  // 000C03EC mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C03F1 xor edx, edx
        }
        c.eax = c.esi;  // 000C03F3 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x170u));  // 000C03F5 imul eax, eax, 0x170
        c.eax = c.eax + c.edx;  // 000C03FB add eax, edx
        W32(c.ecx, c.edx);  // 000C03FD mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C03FF lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C0402 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C0405 mov [ecx+0x08], edx
        CallAt(c, 0x000B57E0, 0x000C040D);  // 000C0408 call 0x000B57E0
        c.edi = Pop(c);  // 000C040D pop edi
        c.ebx = Pop(c);  // 000C040E pop ebx
    }
    c.esi = Pop(c);  // 000C040F pop esi
    return Ret(c, 0x8);  // 000C0410 ret 0x08
}

// CM_PoolF0_Init: a pool of N 0xf0-byte entries carved out of the arena and reset (ret 8)
void CM_PoolF0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C0420 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C0421 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C0427 jle 0x000C046F
        c.eax = c.esi;  // 000C0429 mov eax, esi
        Push(c, c.ebx);  // 000C042B push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xF8u));  // 000C042C imul eax, eax, 0xF8
        Push(c, c.edi);  // 000C0432 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C0433 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C0437 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C043A mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C043D mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C0440 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C0443 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C0446 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C044A jnbe 0x000C0451
            W32(c.edi + 0x8u, c.eax);  // 000C044C mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C0451 xor edx, edx
        }
        c.eax = c.esi;  // 000C0453 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xF0u));  // 000C0455 imul eax, eax, 0xF0
        c.eax = c.eax + c.edx;  // 000C045B add eax, edx
        W32(c.ecx, c.edx);  // 000C045D mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C045F lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C0462 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C0465 mov [ecx+0x08], edx
        CallAt(c, 0x000B58C0, 0x000C046D);  // 000C0468 call 0x000B58C0
        c.edi = Pop(c);  // 000C046D pop edi
        c.ebx = Pop(c);  // 000C046E pop ebx
    }
    c.esi = Pop(c);  // 000C046F pop esi
    return Ret(c, 0x8);  // 000C0470 ret 0x08
}

// CM_PoolE0_Init: a pool of N 0xe0-byte entries carved out of the arena and reset (ret 8)
void CM_PoolE0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C0480 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C0481 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C0487 jle 0x000C04CF
        c.eax = c.esi;  // 000C0489 mov eax, esi
        Push(c, c.ebx);  // 000C048B push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xE8u));  // 000C048C imul eax, eax, 0xE8
        Push(c, c.edi);  // 000C0492 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C0493 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C0497 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C049A mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C049D mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C04A0 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C04A3 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C04A6 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C04AA jnbe 0x000C04B1
            W32(c.edi + 0x8u, c.eax);  // 000C04AC mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C04B1 xor edx, edx
        }
        c.eax = c.esi;  // 000C04B3 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xE0u));  // 000C04B5 imul eax, eax, 0xE0
        c.eax = c.eax + c.edx;  // 000C04BB add eax, edx
        W32(c.ecx, c.edx);  // 000C04BD mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C04BF lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C04C2 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C04C5 mov [ecx+0x08], edx
        CallAt(c, 0x000B5980, 0x000C04CD);  // 000C04C8 call 0x000B5980
        c.edi = Pop(c);  // 000C04CD pop edi
        c.ebx = Pop(c);  // 000C04CE pop ebx
    }
    c.esi = Pop(c);  // 000C04CF pop esi
    return Ret(c, 0x8);  // 000C04D0 ret 0x08
}

// CM_PoolD0_Init: a pool of N 0xd0-byte entries carved out of the arena and reset (ret 8)
void CM_PoolD0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C04E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C04E1 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C04E7 jle 0x000C052F
        c.eax = c.esi;  // 000C04E9 mov eax, esi
        Push(c, c.ebx);  // 000C04EB push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xD8u));  // 000C04EC imul eax, eax, 0xD8
        Push(c, c.edi);  // 000C04F2 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C04F3 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C04F7 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C04FA mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C04FD mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C0500 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C0503 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C0506 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C050A jnbe 0x000C0511
            W32(c.edi + 0x8u, c.eax);  // 000C050C mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C0511 xor edx, edx
        }
        c.eax = c.esi;  // 000C0513 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xD0u));  // 000C0515 imul eax, eax, 0xD0
        c.eax = c.eax + c.edx;  // 000C051B add eax, edx
        W32(c.ecx, c.edx);  // 000C051D mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C051F lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C0522 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C0525 mov [ecx+0x08], edx
        CallAt(c, 0x000B59C0, 0x000C052D);  // 000C0528 call 0x000B59C0
        c.edi = Pop(c);  // 000C052D pop edi
        c.ebx = Pop(c);  // 000C052E pop ebx
    }
    c.esi = Pop(c);  // 000C052F pop esi
    return Ret(c, 0x8);  // 000C0530 ret 0x08
}

// CM_Pool1B0_Init: a pool of N 0x1b0-byte entries carved out of the arena and reset (ret 8)
void CM_Pool1B0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C29E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C29E1 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C29E7 jle 0x000C2A2F
        c.eax = c.esi;  // 000C29E9 mov eax, esi
        Push(c, c.ebx);  // 000C29EB push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1B8u));  // 000C29EC imul eax, eax, 0x1B8
        Push(c, c.edi);  // 000C29F2 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C29F3 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C29F7 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C29FA mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C29FD mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C2A00 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C2A03 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C2A06 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C2A0A jnbe 0x000C2A11
            W32(c.edi + 0x8u, c.eax);  // 000C2A0C mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C2A11 xor edx, edx
        }
        c.eax = c.esi;  // 000C2A13 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1B0u));  // 000C2A15 imul eax, eax, 0x1B0
        c.eax = c.eax + c.edx;  // 000C2A1B add eax, edx
        W32(c.ecx, c.edx);  // 000C2A1D mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C2A1F lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C2A22 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C2A25 mov [ecx+0x08], edx
        CallAt(c, 0x000B61B0, 0x000C2A2D);  // 000C2A28 call 0x000B61B0
        c.edi = Pop(c);  // 000C2A2D pop edi
        c.ebx = Pop(c);  // 000C2A2E pop ebx
    }
    c.esi = Pop(c);  // 000C2A2F pop esi
    return Ret(c, 0x8);  // 000C2A30 ret 0x08
}

// File_OpenDevice: an Xbox file opened with the access and sharing of the mode bits, seeked when asked
void File_OpenDevice(X86Context& c) {
    Push(c, c.ebx);  // 000CBA40 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000CBA41 mov ebx, [esp+0x10]
    Push(c, c.esi);  // 000CBA45 push esi
    c.eax = c.ebx;  // 000CBA46 mov eax, ebx
    c.eax = c.eax << 0x1Cu;  // 000CBA48 shl eax, 0x1C
    c.eax = ~c.eax;  // 000CBA4B not eax
    c.eax = c.eax & 0x20000000u;  // 000CBA4D and eax, 0x20000000
    Push(c, 0x0u);  // 000CBA52 push 0x00
    c.ecx = c.ebx;  // 000CBA54 mov ecx, ebx
    c.ecx = c.ecx >> 0x2u;  // 000CBA56 shr ecx, 0x02
    c.eax = c.eax | 0x40000000u;  // 000CBA59 or eax, 0x40000000
    Push(c, c.eax);  // 000CBA5E push eax
    c.ecx = ~c.ecx;  // 000CBA5F not ecx
    c.ecx = c.ecx & 0x1u;  // 000CBA61 and ecx, 0x01
    c.ecx = c.ecx | 0x2u;  // 000CBA64 or ecx, 0x02
    Push(c, c.ecx);  // 000CBA67 push ecx
    c.eax = c.ebx;  // 000CBA68 mov eax, ebx
    c.eax = c.eax & 0x2u;  // 000CBA6A and eax, 0x02
    Push(c, 0x0u);  // 000CBA6D push 0x00
    c.ecx = c.ebx * 4;  // 000CBA6F lea ecx, [ebx*4]
    c.edx = c.ebx;  // 000CBA76 mov edx, ebx
    c.edx = c.edx & 0x3u;  // 000CBA78 and edx, 0x03
    Push(c, c.edx);  // 000CBA7B push edx
    c.edx = R32(c.esp + 0x24u);  // 000CBA7C mov edx, [esp+0x24]
    c.eax = c.eax | c.ecx;  // 000CBA80 or eax, ecx
    c.eax = c.eax << 0x1Du;  // 000CBA82 shl eax, 0x1D
    Push(c, c.eax);  // 000CBA85 push eax
    Push(c, c.edx);  // 000CBA86 push edx
    CallAt(c, 0x001E7D56, 0x000CBA8C);  // 000CBA87 call 0x001E7D56
    c.esi = c.eax;  // 000CBA8C mov esi, eax
    // cmp esi, 0xFFFFFFFF
    if (c.esi != 0xFFFFFFFFu) {  // 000CBA91 jz 0x000CBAC5
        // test bl, 0x04
        if (int8_t(((c.ebx & 0xFF) & 0x4u)) != 0) {  // 000CBA96 jz 0x000CBABA
            c.eax = R32(c.esp + 0x18u);  // 000CBA98 mov eax, [esp+0x18]
            c.ecx = 0u;  // 000CBA9C xor ecx, ecx
            Push(c, c.ecx);  // 000CBA9E push ecx
            Push(c, c.ecx);  // 000CBA9F push ecx
            Push(c, c.ecx);  // 000CBAA0 push ecx
            Push(c, c.eax);  // 000CBAA1 push eax
            Push(c, c.esi);  // 000CBAA2 push esi
            CallAt(c, 0x001E826B, 0x000CBAA8);  // 000CBAA3 call 0x001E826B
            Push(c, c.esi);  // 000CBAA8 push esi
            CallAt(c, 0x001E80ED, 0x000CBAAE);  // 000CBAA9 call 0x001E80ED
            Push(c, 0x0u);  // 000CBAAE push 0x00
            Push(c, 0x0u);  // 000CBAB0 push 0x00
            Push(c, 0x0u);  // 000CBAB2 push 0x00
            Push(c, c.esi);  // 000CBAB4 push esi
            CallAt(c, 0x001E8171, 0x000CBABA);  // 000CBAB5 call 0x001E8171
        }
        c.eax = R32(c.esp + 0xCu);  // 000CBABA mov eax, [esp+0x0C]
        W32(c.eax, c.esi);  // 000CBABE mov [eax], esi
        c.esi = Pop(c);  // 000CBAC0 pop esi
        c.eax = 0u;  // 000CBAC1 xor eax, eax
        c.ebx = Pop(c);  // 000CBAC3 pop ebx
        return Ret(c);  // 000CBAC4 ret
    }
    CallAt(c, 0x001E7C84, 0x000CBACA);  // 000CBAC5 call 0x001E7C84
    c.esi = Pop(c);  // 000CBACA pop esi
    c.eax = 0x1u;  // 000CBACB mov eax, 0x01
    c.ebx = Pop(c);  // 000CBAD0 pop ebx
    return Ret(c);  // 000CBAD1 ret
}

// File_GetSize: the file's size (low and high words) written to the argument; 0 returned
void File_GetSize(X86Context& c) {
    Push(c, c.esi);  // 000CBB00 push esi
    c.esi = R32(c.esp + 0x8u);  // 000CBB01 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 000CBB05 mov eax, [esi]
    Push(c, c.edi);  // 000CBB07 push edi
    Push(c, 0x0u);  // 000CBB08 push 0x00
    Push(c, c.eax);  // 000CBB0A push eax
    CallAt(c, 0x001E84E1, 0x000CBB10);  // 000CBB0B call 0x001E84E1
    c.edi = R32(c.esp + 0x10u);  // 000CBB10 mov edi, [esp+0x10]
    W32(c.edi + 0x4u, c.eax);  // 000CBB14 mov [edi+0x04], eax
    c.esi = R32(c.esi);  // 000CBB17 mov esi, [esi]
    Push(c, c.esi);  // 000CBB19 push esi
    CallAt(c, 0x001E843A, 0x000CBB1F);  // 000CBB1A call 0x001E843A
    W32(c.edi, c.eax);  // 000CBB1F mov [edi], eax
    c.edi = Pop(c);  // 000CBB21 pop edi
    c.eax = 0u;  // 000CBB22 xor eax, eax
    c.esi = Pop(c);  // 000CBB24 pop esi
    return Ret(c);  // 000CBB25 ret
}

// File_SetResult: the handle and the value 4 written to the two out arguments; 0 returned
void File_SetResult(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000CBB30 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000CBB34 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0xCu);  // 000CBB38 mov edx, [esp+0x0C]
    W32(c.eax, c.ecx);  // 000CBB3C mov [eax], ecx
    W32(c.edx, 0x4u);  // 000CBB3E mov dword ptr [edx], 0x04
    c.eax = 0u;  // 000CBB44 xor eax, eax
    return Ret(c);  // 000CBB46 ret
}

// File_ReadAsync: an overlapped read or write of the file started with the completion routine 0xcbb50; true when it failed
void File_ReadAsync(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x4u);  // 000CBB70 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 000CBB74 mov ecx, [esp+0x10]
    Push(c, 0xCBB50u);  // 000CBB78 push 0xCBB50
    W32(0x920844u, c.eax);  // 000CBB7D mov [0x00920844], eax
    flags_a = R32(c.esp + 0x10u); flags_b = 0x1u;  // 000CBB82 cmp dword ptr [esp+0x10], 0x01
    W32(0x920838u, c.ecx);  // 000CBB87 mov [0x00920838], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000CBB8D mov ecx, [esp+0x1C]
    Push(c, 0x920830u);  // 000CBB91 push 0x920830
    W32(0x92083Cu, 0x0u);  // 000CBB96 mov dword ptr [0x0092083C], 0x00
    Push(c, c.ecx);  // 000CBBA0 push ecx
    if (flags_a == flags_b) {  // 000CBBA1 jnz 0x000CBBBE
        c.edx = R32(c.esp + 0x14u);  // 000CBBA3 mov edx, [esp+0x14]
        c.eax = R32(c.edx);  // 000CBBA7 mov eax, [edx]
        c.edx = R32(c.esp + 0x20u);  // 000CBBA9 mov edx, [esp+0x20]
        Push(c, c.edx);  // 000CBBAD push edx
        Push(c, c.eax);  // 000CBBAE push eax
        CallAt(c, 0x001E83E9, 0x000CBBB4);  // 000CBBAF call 0x001E83E9
        c.ecx = 0u;  // 000CBBB4 xor ecx, ecx
        // test eax, eax
        SetLow8(c.ecx, (c.eax == 0) ? 1u : 0u);  // 000CBBB8 setz cl
        c.eax = c.ecx;  // 000CBBBB mov eax, ecx
        return Ret(c);  // 000CBBBD ret
    }
    c.edx = R32(c.esp + 0x20u);  // 000CBBBE mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x14u);  // 000CBBC2 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 000CBBC6 mov eax, [eax]
    Push(c, c.edx);  // 000CBBC8 push edx
    Push(c, c.eax);  // 000CBBC9 push eax
    CallAt(c, 0x001E8398, 0x000CBBCF);  // 000CBBCA call 0x001E8398
    c.ecx = 0u;  // 000CBBCF xor ecx, ecx
    // test eax, eax
    SetLow8(c.ecx, (c.eax == 0) ? 1u : 0u);  // 000CBBD3 setz cl
    c.eax = c.ecx;  // 000CBBD6 mov eax, ecx
    return Ret(c);  // 000CBBD8 ret
}

// File_Sleep: an alertable sleep of 0 (0x1e8659); 0 returned
void File_Sleep(X86Context& c) {
    Push(c, 0x1u);  // 000CBC00 push 0x01
    Push(c, 0x0u);  // 000CBC02 push 0x00
    CallAt(c, 0x001E8659, 0x000CBC09);  // 000CBC04 call 0x001E8659
    c.eax = 0u;  // 000CBC09 xor eax, eax
    return Ret(c);  // 000CBC0B ret
}

// ScrVec_Call22B20: a vector got from the script import at 0x922b20 and copied to the argument (ret 4)
void ScrVec_Call22B20(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119DA0 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119DA2 sub esp, 0x0C
    Push(c, c.esi);  // 00119DA5 push esi
    Push(c, c.eax);  // 00119DA6 push eax
    c.ecx = c.esp + 0x8u;  // 00119DA7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119DAB push ecx
    CallAt(c, R32(0x922B20u), 0x00119DB2);  // 00119DAC call [0x00922B20]
    c.esi = R32(c.eax);  // 00119DB2 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 00119DB4 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 00119DB8 mov edx, ecx
    W32(c.edx, c.esi);  // 00119DBA mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00119DBC mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00119DBF mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 00119DC2 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00119DC5 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 00119DC8 mov [edx+0x08], eax
    c.eax = c.ecx;  // 00119DCB mov eax, ecx
    c.esi = Pop(c);  // 00119DCD pop esi
    c.esp = c.esp + 0xCu;  // 00119DCE add esp, 0x0C
    return Ret(c, 0x4);  // 00119DD1 ret 0x04
}

// ScrVec_Call22B94: the script import at 0x922b94 called with the two words; the argument returned (ret 4)
void ScrVec_Call22B94(X86Context& c) {
    c.ecx = R32(c.ecx);  // 00119F80 mov ecx, [ecx]
    Push(c, c.esi);  // 00119F82 push esi
    c.esi = R32(c.esp + 0x8u);  // 00119F83 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 00119F87 mov eax, [esi]
    Push(c, c.eax);  // 00119F89 push eax
    Push(c, c.ecx);  // 00119F8A push ecx
    CallAt(c, R32(0x922B94u), 0x00119F91);  // 00119F8B call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00119F91 add esp, 0x08
    c.eax = c.esi;  // 00119F94 mov eax, esi
    c.esi = Pop(c);  // 00119F96 pop esi
    return Ret(c, 0x4);  // 00119F97 ret 0x04
}

// ScrVec_Call22BA0: a vector got from the script import at 0x922ba0 and copied to the argument (ret 4)
void ScrVec_Call22BA0(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119FF0 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119FF2 sub esp, 0x0C
    Push(c, c.esi);  // 00119FF5 push esi
    Push(c, c.eax);  // 00119FF6 push eax
    c.ecx = c.esp + 0x8u;  // 00119FF7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119FFB push ecx
    CallAt(c, R32(0x922BA0u), 0x0011A002);  // 00119FFC call [0x00922BA0]
    c.esi = R32(c.eax);  // 0011A002 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011A004 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 0011A008 mov edx, ecx
    W32(c.edx, c.esi);  // 0011A00A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0011A00C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0011A00F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 0011A012 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0011A015 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 0011A018 mov [edx+0x08], eax
    c.eax = c.ecx;  // 0011A01B mov eax, ecx
    c.esi = Pop(c);  // 0011A01D pop esi
    c.esp = c.esp + 0xCu;  // 0011A01E add esp, 0x0C
    return Ret(c, 0x4);  // 0011A021 ret 0x04
}

// ScrString_PassToImport: a copy of the script string (argument) passed with the object to the script import at 0x922c2c (ret 4)
void ScrString_PassToImport(X86Context& c) {
    Push(c, c.ecx);  // 0011A0A0 push ecx
    Push(c, c.esi);  // 0011A0A1 push esi
    Push(c, c.edi);  // 0011A0A2 push edi
    c.edi = R32(c.esp + 0x10u);  // 0011A0A3 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0011A0A7 push ecx
    c.esi = c.ecx;  // 0011A0A8 mov esi, ecx
    c.ecx = c.esp;  // 0011A0AA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011A0AC mov [esp+0x0C], esp
    Push(c, c.edi);  // 0011A0B0 push edi
    CallAt(c, 0x0011D5E0, 0x0011A0B6);  // 0011A0B1 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0011A0B6 mov eax, [esi]
    Push(c, c.eax);  // 0011A0B8 push eax
    CallAt(c, R32(0x922C2Cu), 0x0011A0BF);  // 0011A0B9 call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 0011A0BF add esp, 0x08
    c.eax = c.edi;  // 0011A0C2 mov eax, edi
    c.edi = Pop(c);  // 0011A0C4 pop edi
    c.esi = Pop(c);  // 0011A0C5 pop esi
    c.ecx = Pop(c);  // 0011A0C6 pop ecx
    return Ret(c, 0x4);  // 0011A0C7 ret 0x04
}

// Scr_CallImport221C4: the script import at 0x9221c4 called with three arguments, its result stored in the first
void Scr_CallImport221C4(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 0011A2E0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0011A2E4 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0011A2E8 mov edx, [esp+0x08]
    Push(c, c.eax);  // 0011A2EC push eax
    Push(c, 0x0u);  // 0011A2ED push 0x00
    Push(c, 0x0u);  // 0011A2EF push 0x00
    Push(c, c.ecx);  // 0011A2F1 push ecx
    Push(c, c.edx);  // 0011A2F2 push edx
    CallAt(c, R32(0x9221C4u), 0x0011A2F9);  // 0011A2F3 call [0x009221C4]
    c.ecx = R32(c.esp + 0x18u);  // 0011A2F9 mov ecx, [esp+0x18]
    W32(c.ecx, c.eax);  // 0011A2FD mov [ecx], eax
    c.esp = c.esp + 0x14u;  // 0011A2FF add esp, 0x14
    c.eax = c.ecx;  // 0011A302 mov eax, ecx
    return Ret(c);  // 0011A304 ret
}

// Scr_CallImport222F0: the script import at 0x9222f0 called with three arguments, its result stored in the first
void Scr_CallImport222F0(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 0011A390 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0011A394 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0011A398 mov edx, [esp+0x08]
    Push(c, c.eax);  // 0011A39C push eax
    Push(c, c.ecx);  // 0011A39D push ecx
    Push(c, c.edx);  // 0011A39E push edx
    CallAt(c, R32(0x9222F0u), 0x0011A3A5);  // 0011A39F call [0x009222F0]
    c.ecx = R32(c.esp + 0x10u);  // 0011A3A5 mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0011A3A9 mov [ecx], eax
    c.esp = c.esp + 0xCu;  // 0011A3AB add esp, 0x0C
    c.eax = c.ecx;  // 0011A3AE mov eax, ecx
    return Ret(c);  // 0011A3B0 ret
}

// Scr_CallImport221DC: the script import at 0x9221dc called with the object's word and the argument
void Scr_CallImport221DC(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0011A3C0 mov ecx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 0011A3C4 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011A3C8 mov eax, [eax]
    Push(c, 0x0u);  // 0011A3CA push 0x00
    Push(c, 0x0u);  // 0011A3CC push 0x00
    Push(c, 0x0u);  // 0011A3CE push 0x00
    Push(c, c.ecx);  // 0011A3D0 push ecx
    Push(c, c.eax);  // 0011A3D1 push eax
    CallAt(c, R32(0x9221DCu), 0x0011A3D8);  // 0011A3D2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0011A3D8 add esp, 0x14
    return Ret(c);  // 0011A3DB ret
}

// Scr_GetVectorImport: a vector (from 0x922eb8 filled) got from the script import at 0x922290 and copied to the first argument
void Scr_GetVectorImport(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011A660 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 0011A663 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011A667 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011A66F push eax
    c.ecx = c.esp + 0x4u;  // 0011A670 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A674 push ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011A675 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011A67B movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011A681 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922290u), 0x0011A68D);  // 0011A687 call [0x00922290]
    c.eax = R32(c.esp + 0x18u);  // 0011A68D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x8u);  // 0011A691 mov ecx, [esp+0x08]
    c.edx = c.eax;  // 0011A695 mov edx, eax
    W32(c.edx, c.ecx);  // 0011A697 mov [edx], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011A699 mov ecx, [esp+0x0C]
    W32(c.edx + 0x4u, c.ecx);  // 0011A69D mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011A6A0 mov ecx, [esp+0x10]
    W32(c.edx + 0x8u, c.ecx);  // 0011A6A4 mov [edx+0x08], ecx
    c.esp = c.esp + 0x14u;  // 0011A6A7 add esp, 0x14
    return Ret(c);  // 0011A6AA ret
}

// Scr_ObjectDeletingDtor_B130: an object destroyed (0x11b130) and freed (0x2f5e10) when bit 0 of the argument is set (ret 4)
void Scr_ObjectDeletingDtor_B130(X86Context& c) {
    Push(c, c.esi);  // 0011B110 push esi
    c.esi = c.ecx;  // 0011B111 mov esi, ecx
    CallAt(c, 0x0011B130, 0x0011B118);  // 0011B113 call 0x0011B130
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0011B11D jz 0x0011B128
        Push(c, c.esi);  // 0011B11F push esi
        CallAt(c, 0x002F5E10, 0x0011B125);  // 0011B120 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B125 add esp, 0x04
    }
    c.eax = c.esi;  // 0011B128 mov eax, esi
    c.esi = Pop(c);  // 0011B12A pop esi
    return Ret(c, 0x4);  // 0011B12B ret 0x04
}

// Scr_ObjectDeletingDtor_CCA0: an object destroyed (0x11cca0) and freed (0x2f5e10) when bit 0 of the argument is set (ret 4)
void Scr_ObjectDeletingDtor_CCA0(X86Context& c) {
    Push(c, c.esi);  // 0011CDD0 push esi
    c.esi = c.ecx;  // 0011CDD1 mov esi, ecx
    CallAt(c, 0x0011CCA0, 0x0011CDD8);  // 0011CDD3 call 0x0011CCA0
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0011CDDD jz 0x0011CDE8
        Push(c, c.esi);  // 0011CDDF push esi
        CallAt(c, 0x002F5E10, 0x0011CDE5);  // 0011CDE0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CDE5 add esp, 0x04
    }
    c.eax = c.esi;  // 0011CDE8 mov eax, esi
    c.esi = Pop(c);  // 0011CDEA pop esi
    return Ret(c, 0x4);  // 0011CDEB ret 0x04
}

// Scr_EndOnThunk: the address of the first argument and the second passed on to 0x11d7c0
void Scr_EndOnThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011DAC0 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011DAC4 push eax
    c.ecx = c.esp + 0x8u;  // 0011DAC5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011DAC9 push ecx
    CallAt(c, 0x0011D7C0, 0x0011DACF);  // 0011DACA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0011DACF add esp, 0x08
    return Ret(c);  // 0011DAD2 ret
}

// ScrString_AssignInt: a number printed with the format 0x8325b8 and assigned to the string (0x11dd20) (ret 4)
void ScrString_AssignInt(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E0F0 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011E0F4 sub esp, 0x10
    Push(c, c.esi);  // 0011E0F7 push esi
    Push(c, c.eax);  // 0011E0F8 push eax
    c.esi = c.ecx;  // 0011E0F9 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011E0FB lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011E0FF push 0x8325B8
    Push(c, c.ecx);  // 0011E104 push ecx
    CallAt(c, R32(0x922158u), 0x0011E10B);  // 0011E105 call [0x00922158]
    c.esp = c.esp + 0xCu;  // 0011E10B add esp, 0x0C
    c.edx = c.esp + 0x4u;  // 0011E10E lea edx, [esp+0x04]
    Push(c, c.edx);  // 0011E112 push edx
    c.ecx = c.esi;  // 0011E113 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0011E11A);  // 0011E115 call 0x0011DD20
    c.eax = c.esi;  // 0011E11A mov eax, esi
    c.esi = Pop(c);  // 0011E11C pop esi
    c.esp = c.esp + 0x10u;  // 0011E11D add esp, 0x10
    return Ret(c, 0x4);  // 0011E120 ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(000B2FF0) { CM_SetQueryOrigin2D(ctx); }
DECOMP_FUNC(000B4000) { CM_Box12_Clear(ctx); }
DECOMP_FUNC(000B4070) { CM_SetTraceStart(ctx); }
DECOMP_FUNC(000B40D0) { CM_SetTraceEnd(ctx); }
DECOMP_FUNC(000B4170) { CM_TraceThunk(ctx); }
DECOMP_FUNC(000B57A0) { CM_Pool1C0_Reset(ctx); }
DECOMP_FUNC(000B57E0) { CM_Pool170_Reset(ctx); }
DECOMP_FUNC(000B5820) { CM_Pool30_Reset(ctx); }
DECOMP_FUNC(000B5880) { CM_Pool50_Reset(ctx); }
DECOMP_FUNC(000B5900) { CM_Pool60_Reset(ctx); }
DECOMP_FUNC(000B5940) { CM_Pool10_Reset(ctx); }
DECOMP_FUNC(000B61B0) { CM_Pool1B0_Reset(ctx); }
DECOMP_FUNC(000C0360) { CM_Pool1C0_Init(ctx); }
DECOMP_FUNC(000C03C0) { CM_Pool170_Init(ctx); }
DECOMP_FUNC(000C0420) { CM_PoolF0_Init(ctx); }
DECOMP_FUNC(000C0480) { CM_PoolE0_Init(ctx); }
DECOMP_FUNC(000C04E0) { CM_PoolD0_Init(ctx); }
DECOMP_FUNC(000C29E0) { CM_Pool1B0_Init(ctx); }
DECOMP_FUNC(000CBA40) { File_OpenDevice(ctx); }
DECOMP_FUNC(000CBB00) { File_GetSize(ctx); }
DECOMP_FUNC(000CBB30) { File_SetResult(ctx); }
DECOMP_FUNC(000CBB70) { File_ReadAsync(ctx); }
DECOMP_FUNC(000CBC00) { File_Sleep(ctx); }
DECOMP_FUNC(00119DA0) { ScrVec_Call22B20(ctx); }
DECOMP_FUNC(00119F80) { ScrVec_Call22B94(ctx); }
DECOMP_FUNC(00119FF0) { ScrVec_Call22BA0(ctx); }
DECOMP_FUNC(0011A0A0) { ScrString_PassToImport(ctx); }
DECOMP_FUNC(0011A2E0) { Scr_CallImport221C4(ctx); }
DECOMP_FUNC(0011A390) { Scr_CallImport222F0(ctx); }
DECOMP_FUNC(0011A3C0) { Scr_CallImport221DC(ctx); }
DECOMP_FUNC(0011A660) { Scr_GetVectorImport(ctx); }
DECOMP_FUNC(0011B110) { Scr_ObjectDeletingDtor_B130(ctx); }
DECOMP_FUNC(0011CDD0) { Scr_ObjectDeletingDtor_CCA0(ctx); }
DECOMP_FUNC(0011DAC0) { Scr_EndOnThunk(ctx); }
DECOMP_FUNC(0011E0F0) { ScrString_AssignInt(ctx); }

// ---- from sys_small2.cpp ----
// Small system functions, second batch: collision world sizes, physics worlds, sound voices and the file system's
// requests and handles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// CM_AllocWorld: the collision world's memory: its size from the counts (0xbe2a0) kept at 0x90a880 with alignment 0x10 at 0x90a884, the block allocated and the world laid out in it (0xbeb00) and kept at 0x90a87c
void CM_AllocWorld(X86Context& c) {
    goto loc_000BEDD0;  // 000B4190 jmp 0x000BEDD0
loc_000BEDD0:
    c.esp = c.esp - 0xCu;  // 000BEDD0 sub esp, 0x0C
    Push(c, c.esi);  // 000BEDD3 push esi
    c.esi = R32(c.esp + 0x14u);  // 000BEDD4 mov esi, [esp+0x14]
    Push(c, c.esi);  // 000BEDD8 push esi
    CallAt(c, 0x000BE2A0, 0x000BEDDE);  // 000BEDD9 call 0x000BE2A0
    Push(c, 0x0u);  // 000BEDDE push 0x00
    Push(c, 0x10u);  // 000BEDE0 push 0x10
    Push(c, c.eax);  // 000BEDE2 push eax
    W32(0x90A880u, c.eax);  // 000BEDE3 mov [0x0090A880], eax
    W32(0x90A884u, 0x10u);  // 000BEDE8 mov dword ptr [0x0090A884], 0x10
    CallAt(c, 0x00093950, 0x000BEDF7);  // 000BEDF2 call 0x00093950
    c.ecx = R32(0x90A880u);  // 000BEDF7 mov ecx, [0x0090A880]
    c.edx = c.esp + 0x14u;  // 000BEDFD lea edx, [esp+0x14]
    Push(c, c.edx);  // 000BEE01 push edx
    c.ecx = c.ecx + c.eax;  // 000BEE02 add ecx, eax
    Push(c, c.esi);  // 000BEE04 push esi
    W32(c.esp + 0x1Cu, c.eax);  // 000BEE05 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 000BEE09 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.eax);  // 000BEE0D mov [esp+0x24], eax
    CallAt(c, 0x000BEB00, 0x000BEE16);  // 000BEE11 call 0x000BEB00
    c.esp = c.esp + 0x18u;  // 000BEE16 add esp, 0x18
    W32(0x90A87Cu, c.eax);  // 000BEE19 mov [0x0090A87C], eax
    c.esi = Pop(c);  // 000BEE1E pop esi
    c.esp = c.esp + 0xCu;  // 000BEE1F add esp, 0x0C
    return Ret(c);  // 000BEE22 ret
}

// CM_WorldSize: the size in bytes of a collision world from its counts (the argument's twelve words): each table's entries times their size, each rounded up to 4 or 16 bytes
void CM_WorldSize(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000BE2A0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 000BE2A4 mov ecx, [eax+0x0C]
    Push(c, c.esi);  // 000BE2A7 push esi
    c.edx = R32(c.eax);  // 000BE2A8 mov edx, [eax]
    c.esi = c.ecx + c.ecx * 2 + 0x60u;  // 000BE2AA lea esi, [ecx+ecx*2+0x60]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x38u));  // 000BE2AE imul ecx, ecx, 0x38
    c.esi = c.esi << 3u;  // 000BE2B1 shl esi, 0x03
    Push(c, c.edi);  // 000BE2B4 push edi
    c.edi = c.esi + 0x3u;  // 000BE2B5 lea edi, [esi+0x03]
    c.esi = c.edx;  // 000BE2B8 mov esi, edx
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x3Cu));  // 000BE2BA imul esi, esi, 0x3C
    c.edi = c.edi & 0xFFFFFFFCu;  // 000BE2BD and edi, 0xFFFFFFFC
    c.edi = c.edi + c.esi;  // 000BE2C0 add edi, esi
    c.esi = R32(c.eax + 0x4u);  // 000BE2C2 mov esi, [eax+0x04]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1C8u));  // 000BE2C5 imul esi, esi, 0x1C8
    c.edi = c.edi + 0xFu;  // 000BE2CB add edi, 0x0F
    c.edi = c.edi & 0xFFFFFFF0u;  // 000BE2CE and edi, 0xFFFFFFF0
    c.esi = c.esi + c.edi;  // 000BE2D1 add esi, edi
    c.esi = c.esi + 0xFu;  // 000BE2D3 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE2D6 and esi, 0xFFFFFFF0
    c.edi = c.edx;  // 000BE2D9 mov edi, edx
    c.edi = uint32_t(int32_t(c.edi) * int32_t(0x178u));  // 000BE2DB imul edi, edi, 0x178
    c.esi = c.esi + c.edi;  // 000BE2E1 add esi, edi
    c.esi = c.esi + 0x3u;  // 000BE2E3 add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 000BE2E6 and esi, 0xFFFFFFFC
    c.esi = c.esi + c.ecx;  // 000BE2E9 add esi, ecx
    c.ecx = R32(c.eax + 0x8u);  // 000BE2EB mov ecx, [eax+0x08]
    c.esi = c.esi + 0xFu;  // 000BE2EE add esi, 0x0F
    c.ecx = c.ecx << 7u;  // 000BE2F1 shl ecx, 0x07
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE2F4 and esi, 0xFFFFFFF0
    c.esi = c.esi + c.ecx;  // 000BE2F7 add esi, ecx
    c.esi = c.esi + 0xFu;  // 000BE2F9 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE2FC and esi, 0xFFFFFFF0
    c.esi = c.esi + c.ecx;  // 000BE2FF add esi, ecx
    c.ecx = R32(c.eax + 0x10u);  // 000BE301 mov ecx, [eax+0x10]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x58u));  // 000BE304 imul ecx, ecx, 0x58
    c.esi = c.esi + 0xFu;  // 000BE307 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE30A and esi, 0xFFFFFFF0
    c.ecx = c.ecx + c.esi;  // 000BE30D add ecx, esi
    c.esi = R32(c.eax + 0x14u);  // 000BE30F mov esi, [eax+0x14]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0xF8u));  // 000BE312 imul esi, esi, 0xF8
    c.ecx = c.ecx + 0xFu;  // 000BE318 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BE31B and ecx, 0xFFFFFFF0
    c.esi = c.esi + c.ecx;  // 000BE31E add esi, ecx
    c.ecx = R32(c.eax + 0x18u);  // 000BE320 mov ecx, [eax+0x18]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x68u));  // 000BE323 imul ecx, ecx, 0x68
    c.esi = c.esi + 0xFu;  // 000BE326 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE329 and esi, 0xFFFFFFF0
    c.ecx = c.ecx + c.esi;  // 000BE32C add ecx, esi
    c.esi = R32(c.eax + 0x1Cu);  // 000BE32E mov esi, [eax+0x1C]
    c.ecx = c.ecx + 0x3u;  // 000BE331 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000BE334 and ecx, 0xFFFFFFFC
    c.esi = c.esi + c.esi * 2;  // 000BE337 lea esi, [esi+esi*2]
    c.esi = c.ecx + c.esi * 8;  // 000BE33A lea esi, [ecx+esi*8]
    c.ecx = R32(c.eax + 0x20u);  // 000BE33D mov ecx, [eax+0x20]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x1B8u));  // 000BE340 imul ecx, ecx, 0x1B8
    c.esi = c.esi + 0xFu;  // 000BE346 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE349 and esi, 0xFFFFFFF0
    c.ecx = c.ecx + c.esi;  // 000BE34C add ecx, esi
    c.esi = R32(c.eax + 0x24u);  // 000BE34E mov esi, [eax+0x24]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0xE8u));  // 000BE351 imul esi, esi, 0xE8
    c.ecx = c.ecx + 0xFu;  // 000BE357 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BE35A and ecx, 0xFFFFFFF0
    c.esi = c.esi + c.ecx;  // 000BE35D add esi, ecx
    c.ecx = R32(c.eax + 0x28u);  // 000BE35F mov ecx, [eax+0x28]
    c.eax = R32(c.eax + 0x2Cu);  // 000BE362 mov eax, [eax+0x2C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0xD8u));  // 000BE365 imul ecx, ecx, 0xD8
    c.esi = c.esi + 0xFu;  // 000BE36B add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE36E and esi, 0xFFFFFFF0
    c.ecx = c.ecx + c.esi;  // 000BE371 add ecx, esi
    c.eax = c.eax + c.eax * 4 + 0x5u;  // 000BE373 lea eax, [eax+eax*4+0x05]
    c.eax = c.eax << 5u;  // 000BE377 shl eax, 0x05
    c.ecx = c.ecx + 0xFu;  // 000BE37A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BE37D and ecx, 0xFFFFFFF0
    c.eax = c.eax + c.ecx;  // 000BE380 add eax, ecx
    c.edx = c.edx << 6u;  // 000BE382 shl edx, 0x06
    c.eax = c.eax + c.edx;  // 000BE385 add eax, edx
    c.eax = c.eax + 0xFu;  // 000BE387 add eax, 0x0F
    c.edi = Pop(c);  // 000BE38A pop edi
    c.eax = c.eax & 0xFFFFFFF0u;  // 000BE38B and eax, 0xFFFFFFF0
    c.esi = Pop(c);  // 000BE38E pop esi
    return Ret(c);  // 000BE38F ret
}

// PhysWorld_Init: a physics world (ecx) cleared (+0x1b0..+0x2f8), its body reset (0xbc0e0) and its settings set from the constants (0x7ce304, 0x83edd0, 0x83ec24, 0x7ce300) and counts 4, 4, 4, 8; ecx returned
void PhysWorld_Init(X86Context& c) {
    Push(c, c.ebx);  // 000BE8A0 push ebx
    Push(c, c.ebp);  // 000BE8A1 push ebp
    Push(c, c.esi);  // 000BE8A2 push esi
    c.esi = c.ecx;  // 000BE8A3 mov esi, ecx
    Push(c, c.edi);  // 000BE8A5 push edi
    c.edi = 0u;  // 000BE8A6 xor edi, edi
    W32(c.esi + 0x1B0u, c.edi);  // 000BE8A8 mov [esi+0x1B0], edi
    W32(c.esi + 0x1B4u, c.edi);  // 000BE8AE mov [esi+0x1B4], edi
    W32(c.esi + 0x1BCu, c.edi);  // 000BE8B4 mov [esi+0x1BC], edi
    W32(c.esi + 0x1B8u, c.edi);  // 000BE8BA mov [esi+0x1B8], edi
    W32(c.esi + 0x1C8u, c.edi);  // 000BE8C0 mov [esi+0x1C8], edi
    W32(c.esi + 0x1CCu, c.edi);  // 000BE8C6 mov [esi+0x1CC], edi
    W32(c.esi + 0x1D0u, c.edi);  // 000BE8CC mov [esi+0x1D0], edi
    W32(c.esi + 0x1D4u, c.edi);  // 000BE8D2 mov [esi+0x1D4], edi
    W32(c.esi + 0x1D8u, c.edi);  // 000BE8D8 mov [esi+0x1D8], edi
    W32(c.esi + 0x1DCu, c.edi);  // 000BE8DE mov [esi+0x1DC], edi
    W32(c.esi + 0x1E0u, c.edi);  // 000BE8E4 mov [esi+0x1E0], edi
    W32(c.esi + 0x1E4u, c.edi);  // 000BE8EA mov [esi+0x1E4], edi
    W32(c.esi + 0x1E8u, c.edi);  // 000BE8F0 mov [esi+0x1E8], edi
    W32(c.esi + 0x1ECu, c.edi);  // 000BE8F6 mov [esi+0x1EC], edi
    W32(c.esi + 0x1F0u, c.edi);  // 000BE8FC mov [esi+0x1F0], edi
    W32(c.esi + 0x1F4u, c.edi);  // 000BE902 mov [esi+0x1F4], edi
    W32(c.esi + 0x1F8u, c.edi);  // 000BE908 mov [esi+0x1F8], edi
    W32(c.esi + 0x1FCu, c.edi);  // 000BE90E mov [esi+0x1FC], edi
    W32(c.esi + 0x200u, c.edi);  // 000BE914 mov [esi+0x200], edi
    W32(c.esi + 0x204u, c.edi);  // 000BE91A mov [esi+0x204], edi
    W32(c.esi + 0x208u, c.edi);  // 000BE920 mov [esi+0x208], edi
    W32(c.esi + 0x20Cu, c.edi);  // 000BE926 mov [esi+0x20C], edi
    W32(c.esi + 0x210u, c.edi);  // 000BE92C mov [esi+0x210], edi
    W32(c.esi + 0x214u, c.edi);  // 000BE932 mov [esi+0x214], edi
    W32(c.esi + 0x218u, c.edi);  // 000BE938 mov [esi+0x218], edi
    W32(c.esi + 0x21Cu, c.edi);  // 000BE93E mov [esi+0x21C], edi
    W32(c.esi + 0x220u, c.edi);  // 000BE944 mov [esi+0x220], edi
    W32(c.esi + 0x224u, c.edi);  // 000BE94A mov [esi+0x224], edi
    W32(c.esi + 0x228u, c.edi);  // 000BE950 mov [esi+0x228], edi
    W32(c.esi + 0x22Cu, c.edi);  // 000BE956 mov [esi+0x22C], edi
    W32(c.esi + 0x230u, c.edi);  // 000BE95C mov [esi+0x230], edi
    W32(c.esi + 0x234u, c.edi);  // 000BE962 mov [esi+0x234], edi
    W32(c.esi + 0x238u, c.edi);  // 000BE968 mov [esi+0x238], edi
    W32(c.esi + 0x23Cu, c.edi);  // 000BE96E mov [esi+0x23C], edi
    W32(c.esi + 0x240u, c.edi);  // 000BE974 mov [esi+0x240], edi
    W32(c.esi + 0x244u, c.edi);  // 000BE97A mov [esi+0x244], edi
    W32(c.esi + 0x248u, c.edi);  // 000BE980 mov [esi+0x248], edi
    W32(c.esi + 0x24Cu, c.edi);  // 000BE986 mov [esi+0x24C], edi
    W32(c.esi + 0x250u, c.edi);  // 000BE98C mov [esi+0x250], edi
    W32(c.esi + 0x254u, c.edi);  // 000BE992 mov [esi+0x254], edi
    W32(c.esi + 0x258u, c.edi);  // 000BE998 mov [esi+0x258], edi
    W32(c.esi + 0x25Cu, c.edi);  // 000BE99E mov [esi+0x25C], edi
    W32(c.esi + 0x260u, c.edi);  // 000BE9A4 mov [esi+0x260], edi
    W32(c.esi + 0x264u, c.edi);  // 000BE9AA mov [esi+0x264], edi
    W32(c.esi + 0x268u, c.edi);  // 000BE9B0 mov [esi+0x268], edi
    W32(c.esi + 0x26Cu, c.edi);  // 000BE9B6 mov [esi+0x26C], edi
    W32(c.esi + 0x270u, c.edi);  // 000BE9BC mov [esi+0x270], edi
    W32(c.esi + 0x274u, c.edi);  // 000BE9C2 mov [esi+0x274], edi
    W32(c.esi + 0x278u, c.edi);  // 000BE9C8 mov [esi+0x278], edi
    W32(c.esi + 0x27Cu, c.edi);  // 000BE9CE mov [esi+0x27C], edi
    W32(c.esi + 0x280u, c.edi);  // 000BE9D4 mov [esi+0x280], edi
    W32(c.esi + 0x284u, c.edi);  // 000BE9DA mov [esi+0x284], edi
    W32(c.esi + 0x288u, c.edi);  // 000BE9E0 mov [esi+0x288], edi
    W32(c.esi + 0x28Cu, c.edi);  // 000BE9E6 mov [esi+0x28C], edi
    W32(c.esi + 0x290u, c.edi);  // 000BE9EC mov [esi+0x290], edi
    W32(c.esi + 0x294u, c.edi);  // 000BE9F2 mov [esi+0x294], edi
    W32(c.esi + 0x298u, c.edi);  // 000BE9F8 mov [esi+0x298], edi
    W32(c.esi + 0x29Cu, c.edi);  // 000BE9FE mov [esi+0x29C], edi
    c.ebx = c.esi + 0x210u;  // 000BEA04 lea ebx, [esi+0x210]
    c.ebp = c.esi + 0x21Cu;  // 000BEA0A lea ebp, [esi+0x21C]
    W32(c.esi + 0x2A0u, c.edi);  // 000BEA10 mov [esi+0x2A0], edi
    W32(c.esi + 0x2A4u, c.edi);  // 000BEA16 mov [esi+0x2A4], edi
    W32(c.esi + 0x2A8u, c.edi);  // 000BEA1C mov [esi+0x2A8], edi
    W32(c.esi + 0x2ACu, c.edi);  // 000BEA22 mov [esi+0x2AC], edi
    W32(c.esi + 0x2B0u, c.edi);  // 000BEA28 mov [esi+0x2B0], edi
    W32(c.esi + 0x2B4u, c.edi);  // 000BEA2E mov [esi+0x2B4], edi
    W32(c.esi + 0x2B8u, c.edi);  // 000BEA34 mov [esi+0x2B8], edi
    W32(c.esi + 0x2BCu, c.edi);  // 000BEA3A mov [esi+0x2BC], edi
    W32(c.esi + 0x2C0u, c.edi);  // 000BEA40 mov [esi+0x2C0], edi
    W32(c.esi + 0x2C4u, c.edi);  // 000BEA46 mov [esi+0x2C4], edi
    W32(c.esi + 0x2C8u, c.edi);  // 000BEA4C mov [esi+0x2C8], edi
    W32(c.esi + 0x2CCu, c.edi);  // 000BEA52 mov [esi+0x2CC], edi
    W32(c.esi + 0x2D0u, c.edi);  // 000BEA58 mov [esi+0x2D0], edi
    W32(c.esi + 0x2D4u, c.edi);  // 000BEA5E mov [esi+0x2D4], edi
    W32(c.esi + 0x2D8u, c.edi);  // 000BEA64 mov [esi+0x2D8], edi
    W32(c.esi + 0x2DCu, c.edi);  // 000BEA6A mov [esi+0x2DC], edi
    W32(c.esi + 0x2E0u, c.edi);  // 000BEA70 mov [esi+0x2E0], edi
    W32(c.esi + 0x2E4u, c.edi);  // 000BEA76 mov [esi+0x2E4], edi
    W32(c.esi + 0x2E8u, c.edi);  // 000BEA7C mov [esi+0x2E8], edi
    W32(c.esi + 0x2ECu, c.edi);  // 000BEA82 mov [esi+0x2EC], edi
    c.ecx = c.esi + 0x40u;  // 000BEA88 lea ecx, [esi+0x40]
    W32(c.esi + 0x2F0u, c.edi);  // 000BEA8B mov [esi+0x2F0], edi
    W32(c.esi + 0x2F4u, c.edi);  // 000BEA91 mov [esi+0x2F4], edi
    W32(c.esi + 0x2F8u, c.edi);  // 000BEA97 mov [esi+0x2F8], edi
    CallAt(c, 0x000BC0E0, 0x000BEAA2);  // 000BEA9D call 0x000BC0E0
    LoadSS(c, 0, R32(0x7CE304u));  // 000BEAA2 movss xmm0, dword ptr [0x007CE304]
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 000BEAAA movss [esi+0x10], xmm0
    LoadSS(c, 0, R32(0x83EDD0u));  // 000BEAAF movss xmm0, dword ptr [0x0083EDD0]
    c.eax = 0x4u;  // 000BEAB7 mov eax, 0x04
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 000BEABC movss [esi+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 000BEAC1 movss xmm0, dword ptr [0x0083EC24]
    W32(c.esi + 0x8u, c.edi);  // 000BEAC9 mov [esi+0x08], edi
    W32(c.esi + 0xCu, c.edi);  // 000BEACC mov [esi+0x0C], edi
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 000BEACF movss [esi+0x28], xmm0
    LoadSS(c, 0, R32(0x7CE300u));  // 000BEAD4 movss xmm0, dword ptr [0x007CE300]
    c.edi = Pop(c);  // 000BEADC pop edi
    W32(c.esi + 0x14u, c.eax);  // 000BEADD mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 000BEAE0 mov [esi+0x18], eax
    W32(c.esi + 0x20u, c.eax);  // 000BEAE3 mov [esi+0x20], eax
    W32(c.esi + 0x30u, c.ebx);  // 000BEAE6 mov [esi+0x30], ebx
    W32(c.esi + 0x34u, c.ebp);  // 000BEAE9 mov [esi+0x34], ebp
    W32(c.esi + 0x24u, 0x8u);  // 000BEAEC mov dword ptr [esi+0x24], 0x08
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 000BEAF3 movss [esi+0x2C], xmm0
    c.eax = c.esi;  // 000BEAF8 mov eax, esi
    c.esi = Pop(c);  // 000BEAFA pop esi
    c.ebp = Pop(c);  // 000BEAFB pop ebp
    c.ebx = Pop(c);  // 000BEAFC pop ebx
    return Ret(c);  // 000BEAFD ret
}

// BitMask64_Test: the first words of the two arguments' masks passed on to 0x1f1443
void BitMask64_Test(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C5790 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 000C5794 mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 000C5796 mov [esp+0x08], ecx
    c.edx = R32(c.esp + 0x4u);  // 000C579A mov edx, [esp+0x04]
    c.eax = R32(c.edx);  // 000C579E mov eax, [edx]
    W32(c.esp + 0x4u, c.eax);  // 000C57A0 mov [esp+0x04], eax
    return Jump(c, 0x001F1443);  // 000C57A4 jmp 0x001F1443
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(000B4190) { CM_AllocWorld(ctx); }
DECOMP_FUNC(000BE2A0) { CM_WorldSize(ctx); }
DECOMP_FUNC(000BE8A0) { PhysWorld_Init(ctx); }
DECOMP_FUNC(000C5790) { BitMask64_Test(ctx); }

// ---- from a3_r11.cpp ----
// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
namespace decomp {
namespace {

using namespace decomp::regs;

// Phys_EmptyUnused_2250C0 (002250C0)
void Phys_EmptyUnused_2250C0(X86Context& c) {
    return Ret(c);
}

// Ragdoll_EmptyUnused_225360 (00225360): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Ragdoll_EmptyUnused_225360(X86Context& c) {
    return Ret(c);
}

// Ragdoll_EmptyUnused_225410 (00225410): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Ragdoll_EmptyUnused_225410(X86Context& c) {
    return Ret(c);
}

// Phys_EmptyUnused_2259C0 (002259C0)
void Phys_EmptyUnused_2259C0(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002250C0) { decomp::Phys_EmptyUnused_2250C0(ctx); }
DECOMP_FUNC(00225360) { decomp::Ragdoll_EmptyUnused_225360(ctx); }
DECOMP_FUNC(00225410) { decomp::Ragdoll_EmptyUnused_225410(ctx); }
DECOMP_FUNC(002259C0) { decomp::Phys_EmptyUnused_2259C0(ctx); }

// ---- from a3_r8.cpp ----
// Small renderer, physics, game and client game helpers in 0x220000-0x29FFFF (batch r8),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r8.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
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

// Phys_TransformBodyPoints (00226420): the four floats at eax and the transforms of body ecx (64-byte records at
// 0x988D30 and 0x988FB0) and the argument's +0x564 passed to 0xBBB90, its two 16-byte results stored at the second
// and third arguments (ret 0xC) (in: EAX, ECX)
void Phys_TransformBodyPoints(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x30u;
    c.edx = R32(c.eax);
    W32(c.esp, c.edx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.esp + 0x4u, c.edx);
    c.edx = R32(c.eax + 0x8u);
    c.eax = R32(c.eax + 0xCu);
    W32(c.esp + 0xCu, c.eax);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.esp + 0x8u, c.edx);
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    c.edx = c.esp;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    c.eax = c.edx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    c.edx = R32(c.ebp + 0x8u);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    c.eax = R32(c.edx + 0x564u);
    Push(c, c.eax);
    c.ecx = c.ecx << 6u;
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.eax = c.ecx + 0x988D30u;
    Push(c, c.eax);
    c.ecx = c.ecx + 0x988FB0u;
    Push(c, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x000BBB90, 0x00226492);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    c.ecx = R32(c.ebp + 0xCu);
    c.edx = c.esp + 0x18u;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    c.eax = c.edx;
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 0, R32(c.esp + 0x24u));
    c.ecx = R32(c.ebp + 0x10u);
    c.edx = c.esp + 0x18u;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    c.eax = c.edx;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.esp = c.esp + 0x18u;
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0xC);
}

// Phys_InitSystem (00234450): the physics system started: x87 and SSE set to round and flush (controlfp, mxcsr
// 0x6000), its parameters set (0xB4000, 0xB4190 with 90, 5, 150, 96, 54 and 300; 0xB4070, 0xB40D0, 0xB4130), its
// callbacks registered (0xB4160, 0xB2FF0) and 0x225370 added to the list at 0x988780 (32 at most)
void Phys_InitSystem(X86Context& c) {
    c.esp = c.esp - 0x3Cu;
    Push(c, 0x300u);
    Push(c, 0x300u);
    CallAt(c, 0x001F0A40, 0x00234462);
    Push(c, 0x30000u);
    Push(c, 0x20000u);
    CallAt(c, 0x001F0A40, 0x00234471);
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<uint32_t>(ea) = c.mxcsr; }
    c.eax = R32(c.esp + 0x10u);
    c.eax = c.eax | 0x6000u;
    W32(c.esp + 0x10u, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x86_set_mxcsr(c, kernel::G<uint32_t>(ea)); }
    c.esp = c.esp + 0x10u;
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x000B4000, 0x00234494);
    c.ecx = 0x1u;
    W32(c.esp + 0x1Cu, c.ecx);
    c.eax = 0u;
    W32(c.esp + 0x24u, c.ecx);
    c.edx = 0x5u;
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    W32(c.esp + 0x10u, 0x5Au);
    W32(c.esp + 0x14u, c.edx);
    W32(c.esp + 0x18u, 0x96u);
    W32(c.esp + 0x1Cu, 0x60u);
    W32(c.esp + 0x30u, 0x36u);
    W32(c.esp + 0x38u, c.eax);
    W32(c.esp + 0x24u, c.eax);
    W32(c.esp + 0x34u, c.eax);
    W32(c.esp + 0x2Cu, c.edx);
    W32(c.esp + 0x3Cu, 0x12Cu);
    CallAt(c, 0x000B4190, 0x002344EE);
    Push(c, 0x4138F5C3u);
    Push(c, 0x4u);
    Push(c, 0x4u);
    CallAt(c, 0x000B4070, 0x002344FC);
    Push(c, 0x43908000u);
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

// Phys_ApplyFriction (0024AF10): a velocity (ecx) slowed by the argument times 300 over its length (to zero when
// that is the whole length or the velocity is zero) and added to the position edx (in: ECX, EDX)
void Phys_ApplyFriction(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp, c.xmm[0].u[0]);
    if (EvenParity(ua & ub)) {
        x87_push(c, double(F(c.esp + 0x8u)));
        { uint32_t ea = (uint32_t)(0x83ED04u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
        x87_push(c, double(F(c.esp)));
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d / s)); x87_pop(c); }
        { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }
        FstpF(c, c.esp);
        x87_push(c, double(F(0x83EAFCu)));
        x87_push(c, double(F(c.esp)));
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);
        { ST(c, 0) = ST(c, 0); x87_pop(c); }
        if (da > db) {
            LoadSS(c, 1, R32(c.ecx));
            LoadSS(c, 0, R32(c.esp));
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
            c.xmm[2] = c.xmm[0];
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
            c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx + 0x4u);
            W32(c.ecx + 0x8u, c.xmm[0].u[0]);
            W32(c.ecx + 0x4u, c.xmm[2].u[0]);
            W32(c.ecx, c.xmm[1].u[0]);
            LoadSS(c, 0, R32(c.edx));
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
            W32(c.edx, c.xmm[0].u[0]);
            LoadSS(c, 0, R32(c.edx + 0x4u));
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);
            W32(c.edx + 0x4u, c.xmm[0].u[0]);
            LoadSS(c, 0, R32(c.edx + 0x8u));
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);
            W32(c.edx + 0x8u, c.xmm[0].u[0]);
            c.ecx = Pop(c);
            return Ret(c);
        }
        W32(c.ecx + 0x8u, c.xmm[1].u[0]);
        W32(c.ecx + 0x4u, c.xmm[1].u[0]);
        W32(c.ecx, c.xmm[1].u[0]);
    }
    c.ecx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00226420) { decomp::Phys_TransformBodyPoints(ctx); }
DECOMP_FUNC(00234450) { decomp::Phys_InitSystem(ctx); }
DECOMP_FUNC(0024AF10) { decomp::Phys_ApplyFriction(ctx); }

// ---- from g_small6.cpp ----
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
namespace decomp {
namespace {

using namespace decomp::regs;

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
}  // namespace
}  // namespace
DECOMP_FUNC(00225420) { decomp::Phys_FillContactRecord(ctx); }
DECOMP_FUNC(00225960) { decomp::Phys_DetachBody(ctx); }
DECOMP_FUNC(002260C0) { decomp::Phys_SwapVectorsScratch(ctx); }
DECOMP_FUNC(0022D3E0) { decomp::Phys_SetPoseFromBody(ctx); }
DECOMP_FUNC(00231710) { decomp::Phys_ApplyPendingDetach(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exits of the ragdoll pools.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AtExit_RagdollPool (00379CD0): at exit: the ragdoll pool 0x8DFDE0's physics released
void AtExit_RagdollPool(X86Context& c) {
    Push(c, 0x8DFDE0u);  // 00379CD0 push 0x8DFDE0
    CallAt(c, 0x0002B570, 0x00379CDA);  // 00379CD5 call 0x0002B570
    return Ret(c);  // 00379CDA ret
}

// AtExit_RagdollPhysPool (00379CE0): at exit: the ragdoll physics pool 0x8F0470 destroyed
void AtExit_RagdollPhysPool(X86Context& c) {
    Push(c, 0x8F0470u);  // 00379CE0 push 0x8F0470
    CallAt(c, 0x0002B6D0, 0x00379CEA);  // 00379CE5 call 0x0002B6D0
    return Ret(c);  // 00379CEA ret
}
}  // namespace decomp

DECOMP_FUNC(00379CD0) { decomp::AtExit_RagdollPool(ctx); }
DECOMP_FUNC(00379CE0) { decomp::AtExit_RagdollPhysPool(ctx); }
// ---- a1 round 1 ----
// Agent 1, round 1: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// PhysRagdoll_InitLists (00029B70): a ragdoll's (esi) five list heads (+0x28 of each 0x30-byte block from +0) made empty, the list at +0x460 too (head +0xF0), 0x2B3A0 run on +0xF0 and +0x4A4 cleared; returns esi
void PhysRagdoll_InitLists(X86Context& c) {
    W32(c.esi + 0x28u, c.esi);  // 00029B70 mov [esi+0x28], esi
    Push(c, c.edi);  // 00029B73 push edi
    c.edi = 0u;  // 00029B74 xor edi, edi
    W32(c.esi + 0x2Cu, c.edi);  // 00029B76 mov [esi+0x2C], edi
    W32(c.esi + 0x5Cu, c.edi);  // 00029B79 mov [esi+0x5C], edi
    c.eax = c.esi + 0x30u;  // 00029B7C lea eax, [esi+0x30]
    W32(c.eax + 0x28u, c.eax);  // 00029B7F mov [eax+0x28], eax
    W32(c.esi + 0x8Cu, c.edi);  // 00029B82 mov [esi+0x8C], edi
    c.eax = c.esi + 0x60u;  // 00029B88 lea eax, [esi+0x60]
    W32(c.eax + 0x28u, c.eax);  // 00029B8B mov [eax+0x28], eax
    W32(c.esi + 0xBCu, c.edi);  // 00029B8E mov [esi+0xBC], edi
    c.eax = c.esi + 0x90u;  // 00029B94 lea eax, [esi+0x90]
    W32(c.eax + 0x28u, c.eax);  // 00029B9A mov [eax+0x28], eax
    c.eax = c.esi + 0xC0u;  // 00029B9D lea eax, [esi+0xC0]
    c.ecx = c.esi + 0xF0u;  // 00029BA3 lea ecx, [esi+0xF0]
    W32(c.eax + 0x28u, c.eax);  // 00029BA9 mov [eax+0x28], eax
    W32(c.eax + 0x2Cu, c.edi);  // 00029BAC mov [eax+0x2C], edi
    W32(c.ecx + 0x370u, c.ecx);  // 00029BAF mov [ecx+0x370], ecx
    W32(c.ecx + 0x374u, c.edi);  // 00029BB5 mov [ecx+0x374], edi
    CallAt(c, 0x0002B3A0, 0x00029BC0);  // 00029BBB call 0x0002B3A0
    W32(c.esi + 0x4A4u, c.edi);  // 00029BC0 mov [esi+0x4A4], edi
    c.eax = c.esi;  // 00029BC6 mov eax, esi
    c.edi = Pop(c);  // 00029BC8 pop edi
    return Ret(c);  // 00029BC9 ret
}

// VehiclePhys_AllocFromPool (0002B2C0): the next of the five pooled objects (edx+0xAA0, count +0xACC), its vtable set to 0x83C5F0 and its 13 links (+0x1B0, 8 each) set to -1; 0 when the pool is used up
void VehiclePhys_AllocFromPool(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.edx + 0xACCu);  // 0002B2C0 mov ecx, [edx+0xACC]
    if (int32_t(c.ecx) >= int32_t(0x5u)) {  // 0002B2C9 jl 0x0002B2CE
        c.eax = 0u;  // 0002B2CB xor eax, eax
        return Ret(c);  // 0002B2CD ret
    }
    c.eax = R32(c.edx + c.ecx * 4 + 0xAA0u);  // 0002B2CE mov eax, [edx+ecx*4+0xAA0]
    c.ecx = c.ecx + 1u;  // 0002B2D5 inc ecx
    ua = c.eax;
    W32(c.edx + 0xACCu, c.ecx);  // 0002B2D8 mov [edx+0xACC], ecx
    if (ua == 0) goto loc_0002B2FD;  // 0002B2DE jz 0x0002B2FD
    W32(c.eax, 0x83C5F0u);  // 0002B2E0 mov dword ptr [eax], 0x83C5F0
    c.ecx = c.eax + 0x1B0u;  // 0002B2E6 lea ecx, [eax+0x1B0]
    c.edx = 0xDu;  // 0002B2EC mov edx, 0x0D
loc_0002B2F1:
    W32(c.ecx, 0xFFFFFFFFu);  // 0002B2F1 mov dword ptr [ecx], 0xFFFFFFFF
    c.ecx = c.ecx + 0x8u;  // 0002B2F7 add ecx, 0x08
    c.edx = c.edx - 1u;  // 0002B2FA dec edx
    if (c.edx != 0) goto loc_0002B2F1;  // 0002B2FB jnz 0x0002B2F1
loc_0002B2FD:
    return Ret(c);  // 0002B2FD ret
}

// RagdollCapsulePool_ResetSlots (0002B4C0): the ten capsule slots (esi+0xBE0) pointed at the 0x130-byte blocks from +0xC30 and numbered, the used count (+0xC34) cleared
void RagdollCapsulePool_ResetSlots(X86Context& c) {
    c.edx = 0u;  // 0002B4C0 xor edx, edx
    c.ecx = 0u;  // 0002B4C2 xor ecx, ecx
    c.eax = c.esi + 0xBE0u;  // 0002B4C4 lea eax, [esi+0xBE0]
    Push(c, c.edi);  // 0002B4CA push edi
    goto loc_0002B4D0;  // 0002B4CB jmp 0x0002B4D0
loc_0002B4D0:
    W32(c.eax + 0x28u, c.edx);  // 0002B4D0 mov [eax+0x28], edx
    c.edi = R32(c.esi + 0xC30u);  // 0002B4D3 mov edi, [esi+0xC30]
    c.edi = c.edi + c.ecx;  // 0002B4D9 add edi, ecx
    W32(c.eax, c.edi);  // 0002B4DB mov [eax], edi
    c.ecx = c.ecx + 0x130u;  // 0002B4DD add ecx, 0x130
    c.edx = c.edx + 1u;  // 0002B4E3 inc edx
    c.eax = c.eax + 0x4u;  // 0002B4E4 add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0xBE0u)) goto loc_0002B4D0;  // 0002B4ED jl 0x0002B4D0
    W32(c.esi + 0xC34u, 0x0u);  // 0002B4EF mov dword ptr [esi+0xC34], 0x00
    c.edi = Pop(c);  // 0002B4F9 pop edi
    return Ret(c);  // 0002B4FA ret
}

// PhysRagdoll_ResetLaunch (000B3050): a ragdoll's launch state cleared: flags +0x470, +0x478, +0x474, +0x484 and the mode +0x4A0 zero, +0x480 the constant 0x83EB9C
void PhysRagdoll_ResetLaunch(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 000B3050 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB9Cu));  // 000B3053 movss xmm1, dword ptr [0x0083EB9C]
    c.eax = 0u;  // 000B305B xor eax, eax
    W8(c.ecx + 0x470u, uint8_t((c.eax & 0xFF)));  // 000B305D mov byte ptr [ecx+0x470], al
    W8(c.ecx + 0x478u, uint8_t((c.eax & 0xFF)));  // 000B3063 mov byte ptr [ecx+0x478], al
    W32(c.ecx + 0x474u, c.xmm[0].u[0]);  // 000B3069 movss [ecx+0x474], xmm0
    W32(c.ecx + 0x480u, c.xmm[1].u[0]);  // 000B3071 movss [ecx+0x480], xmm1
    W32(c.ecx + 0x484u, c.xmm[0].u[0]);  // 000B3079 movss [ecx+0x484], xmm0
    W32(c.ecx + 0x4A0u, c.eax);  // 000B3081 mov [ecx+0x4A0], eax
    return Ret(c);  // 000B3087 ret
}

// PhysRagdoll_SetLaunchTarget (000B3090): a ragdoll's launch target (+0x490, 16 bytes) copied from the argument and its mode (+0x4A0) set to 2
void PhysRagdoll_SetLaunchTarget(X86Context& c) {
    Push(c, c.ebp);  // 000B3090 push ebp
    c.ebp = c.esp;  // 000B3091 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B3093 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000B3096 sub esp, 0x10
    c.eax = R32(c.ebp + 0x8u);  // 000B3099 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B309C movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B309F movaps [esp], xmm0
    c.eax = R32(c.esp);  // 000B30A3 mov eax, [esp]
    c.edx = c.ecx + 0x490u;  // 000B30A6 lea edx, [ecx+0x490]
    W32(c.edx, c.eax);  // 000B30AC mov [edx], eax
    c.eax = R32(c.esp + 0x4u);  // 000B30AE mov eax, [esp+0x04]
    W32(c.edx + 0x4u, c.eax);  // 000B30B2 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x8u);  // 000B30B5 mov eax, [esp+0x08]
    W32(c.edx + 0x8u, c.eax);  // 000B30B9 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0xCu);  // 000B30BC mov eax, [esp+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000B30C0 mov [edx+0x0C], eax
    W32(c.ecx + 0x4A0u, 0x2u);  // 000B30C3 mov dword ptr [ecx+0x4A0], 0x02
    c.esp = c.ebp;  // 000B30CD mov esp, ebp
    c.ebp = Pop(c);  // 000B30CF pop ebp
    return Ret(c, 0x4);  // 000B30D0 ret 0x04
}

// PhysRagdoll_AllocBody (000B3110): a body allocated (PhysWorld_AllocBody) and stored in the ragdoll's body table (+0x28) at the argument's index
void PhysRagdoll_AllocBody(X86Context& c) {
    Push(c, c.esi);  // 000B3110 push esi
    c.esi = c.ecx;  // 000B3111 mov esi, ecx
    CallAt(c, 0x000B47B0, 0x000B3118);  // 000B3113 call 0x000B47B0
    c.ecx = R32(c.esi + 0x28u);  // 000B3118 mov ecx, [esi+0x28]
    c.edx = R32(c.esp + 0x8u);  // 000B311B mov edx, [esp+0x08]
    W32(c.ecx + c.edx * 4, c.eax);  // 000B311F mov [ecx+edx*4], eax
    c.esi = Pop(c);  // 000B3122 pop esi
    return Ret(c, 0x4);  // 000B3123 ret 0x04
}

// PhysRagdoll_CreateJoint (000B3130): a 0x1B0 constraint (PhysWorld_AllocConstraint1B0) made between two of the ragdoll's bodies (indexes in the arguments) and stored at the second's index in +0x58; returns it
void PhysRagdoll_CreateJoint(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000B3130 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 000B3134 push ebx
    Push(c, c.esi);  // 000B3135 push esi
    Push(c, c.edi);  // 000B3136 push edi
    c.edi = R32(c.esp + 0x14u);  // 000B3137 mov edi, [esp+0x14]
    c.esi = c.ecx;  // 000B313B mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 000B313D mov eax, [esi+0x28]
    c.ebx = R32(c.esi + 0x58u);  // 000B3140 mov ebx, [esi+0x58]
    c.edi = c.edi << 2u;  // 000B3143 shl edi, 0x02
    c.ecx = R32(c.eax + c.edi * 1);  // 000B3146 mov ecx, [eax+edi*1]
    c.eax = R32(c.eax + c.edx * 4);  // 000B3149 mov eax, [eax+edx*4]
    Push(c, c.ecx);  // 000B314C push ecx
    Push(c, c.eax);  // 000B314D push eax
    c.ebx = c.ebx + c.edi;  // 000B314E add ebx, edi
    CallAt(c, 0x000B4B40, 0x000B3155);  // 000B3150 call 0x000B4B40
    W32(c.ebx, c.eax);  // 000B3155 mov [ebx], eax
    c.ecx = R32(c.esi + 0x58u);  // 000B3157 mov ecx, [esi+0x58]
    c.eax = R32(c.edi + c.ecx * 1);  // 000B315A mov eax, [edi+ecx*1]
    c.esp = c.esp + 0x8u;  // 000B315D add esp, 0x08
    c.edi = Pop(c);  // 000B3160 pop edi
    c.esi = Pop(c);  // 000B3161 pop esi
    c.ebx = Pop(c);  // 000B3162 pop ebx
    return Ret(c, 0x8);  // 000B3163 ret 0x08
}

// PhysRagdoll_FreeConstraintD0 (000B31C0): the ragdoll's constraint at the argument's index (+0x88) freed (PhysWorld_FreeConstraintD0) and its slot cleared
void PhysRagdoll_FreeConstraintD0(X86Context& c) {
    Push(c, c.esi);  // 000B31C0 push esi
    c.esi = c.ecx;  // 000B31C1 mov esi, ecx
    c.eax = R32(c.esi + 0x88u);  // 000B31C3 mov eax, [esi+0x88]
    Push(c, c.edi);  // 000B31C9 push edi
    c.edi = R32(c.esp + 0xCu);  // 000B31CA mov edi, [esp+0x0C]
    c.ecx = R32(c.eax + c.edi * 4);  // 000B31CE mov ecx, [eax+edi*4]
    Push(c, c.ecx);  // 000B31D1 push ecx
    CallAt(c, 0x000B49B0, 0x000B31D7);  // 000B31D2 call 0x000B49B0
    c.edx = R32(c.esi + 0x88u);  // 000B31D7 mov edx, [esi+0x88]
    c.esp = c.esp + 0x4u;  // 000B31DD add esp, 0x04
    W32(c.edx + c.edi * 4, 0x0u);  // 000B31E0 mov dword ptr [edx+edi*4], 0x00
    c.edi = Pop(c);  // 000B31E7 pop edi
    c.esi = Pop(c);  // 000B31E8 pop esi
    return Ret(c, 0x4);  // 000B31E9 ret 0x04
}

// PhysRagdoll_SetBodiesField134 (000B38A0): the float argument stored at +0x134 of each of the ragdoll's bodies (+0x28, count +0x2C) that is set
void PhysRagdoll_SetBodiesField134(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 000B38A0 mov eax, [ecx+0x28]
    c.ecx = R32(c.ecx + 0x2Cu);  // 000B38A3 mov ecx, [ecx+0x2C]
    c.edx = c.eax + c.ecx * 4;  // 000B38A6 lea edx, [eax+ecx*4]
    if (c.edx == c.eax) goto loc_000B38C8;  // 000B38AB jz 0x000B38C8
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B38AD movss xmm0, dword ptr [esp+0x04]
loc_000B38B3:
    c.ecx = R32(c.eax);  // 000B38B3 mov ecx, [eax]
    if (c.ecx != 0) {  // 000B38B7 jz 0x000B38C1
        W32(c.ecx + 0x134u, c.xmm[0].u[0]);  // 000B38B9 movss [ecx+0x134], xmm0
    }
    c.eax = c.eax + 0x4u;  // 000B38C1 add eax, 0x04
    if (c.eax != c.edx) goto loc_000B38B3;  // 000B38C6 jnz 0x000B38B3
loc_000B38C8:
    return Ret(c, 0x4);  // 000B38C8 ret 0x04
}

// PhysRagdoll_DampLinear (000B3BA0): the linear damping (0xB3960) applied to each of the ragdoll's bodies with the argument
void PhysRagdoll_DampLinear(X86Context& c) {
    Push(c, c.esi);  // 000B3BA0 push esi
    Push(c, c.edi);  // 000B3BA1 push edi
    c.edi = c.ecx;  // 000B3BA2 mov edi, ecx
    c.eax = R32(c.edi + 0x2Cu);  // 000B3BA4 mov eax, [edi+0x2C]
    c.esi = 0u;  // 000B3BA7 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_000B3BC4;  // 000B3BAB jle 0x000B3BC4
    Push(c, c.ebx);  // 000B3BAD push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000B3BAE mov ebx, [esp+0x10]
loc_000B3BB2:
    Push(c, c.ebx);  // 000B3BB2 push ebx
    Push(c, c.esi);  // 000B3BB3 push esi
    c.ecx = c.edi;  // 000B3BB4 mov ecx, edi
    CallAt(c, 0x000B3960, 0x000B3BBB);  // 000B3BB6 call 0x000B3960
    c.eax = R32(c.edi + 0x2Cu);  // 000B3BBB mov eax, [edi+0x2C]
    c.esi = c.esi + 1u;  // 000B3BBE inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_000B3BB2;  // 000B3BC1 jl 0x000B3BB2
    c.ebx = Pop(c);  // 000B3BC3 pop ebx
loc_000B3BC4:
    c.edi = Pop(c);  // 000B3BC4 pop edi
    c.esi = Pop(c);  // 000B3BC5 pop esi
    return Ret(c, 0x4);  // 000B3BC6 ret 0x04
}

// PhysRagdoll_DampAngular (000B3BD0): the angular damping (0xB3A80) applied to each of the ragdoll's bodies with the argument
void PhysRagdoll_DampAngular(X86Context& c) {
    Push(c, c.esi);  // 000B3BD0 push esi
    Push(c, c.edi);  // 000B3BD1 push edi
    c.edi = c.ecx;  // 000B3BD2 mov edi, ecx
    c.eax = R32(c.edi + 0x2Cu);  // 000B3BD4 mov eax, [edi+0x2C]
    c.esi = 0u;  // 000B3BD7 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_000B3BF4;  // 000B3BDB jle 0x000B3BF4
    Push(c, c.ebx);  // 000B3BDD push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000B3BDE mov ebx, [esp+0x10]
loc_000B3BE2:
    Push(c, c.ebx);  // 000B3BE2 push ebx
    Push(c, c.esi);  // 000B3BE3 push esi
    c.ecx = c.edi;  // 000B3BE4 mov ecx, edi
    CallAt(c, 0x000B3A80, 0x000B3BEB);  // 000B3BE6 call 0x000B3A80
    c.eax = R32(c.edi + 0x2Cu);  // 000B3BEB mov eax, [edi+0x2C]
    c.esi = c.esi + 1u;  // 000B3BEE inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_000B3BE2;  // 000B3BF1 jl 0x000B3BE2
    c.ebx = Pop(c);  // 000B3BF3 pop ebx
loc_000B3BF4:
    c.edi = Pop(c);  // 000B3BF4 pop edi
    c.esi = Pop(c);  // 000B3BF5 pop esi
    return Ret(c, 0x4);  // 000B3BF6 ret 0x04
}

// PhysWorld_GetStaticBody (000B4030): the physics world's (0x90A87C) static body (+0x40)
void PhysWorld_GetStaticBody(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4030 mov eax, [0x0090A87C]
    c.eax = c.eax + 0x40u;  // 000B4035 add eax, 0x40
    return Ret(c);  // 000B4038 ret
}

// PhysWorld_AllocLink10 (000B4450): the next 0x10-byte link of the world's pool (+0x268, count +0x274 of +0x270) with its two words set from the arguments (written at 0 when the pool is used up, as the game does)
void PhysWorld_AllocLink10(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4450 mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x274u);  // 000B4455 mov ecx, [eax+0x274]
    if (int32_t(c.ecx) >= int32_t(R32(c.eax + 0x270u))) {  // 000B4461 jl 0x000B4473
        c.ecx = R32(c.esp + 0x4u);  // 000B4463 mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 000B4467 mov edx, [esp+0x08]
        c.eax = 0u;  // 000B446B xor eax, eax
        W32(c.eax, c.ecx);  // 000B446D mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 000B446F mov [eax+0x04], edx
        return Ret(c);  // 000B4472 ret
    }
    c.edx = R32(c.eax + 0x268u);  // 000B4473 mov edx, [eax+0x268]
    c.edx = R32(c.edx + c.ecx * 4);  // 000B4479 mov edx, [edx+ecx*4]
    c.ecx = c.ecx + 1u;  // 000B447C inc ecx
    W32(c.eax + 0x274u, c.ecx);  // 000B447D mov [eax+0x274], ecx
    c.ecx = R32(c.esp + 0x4u);  // 000B4483 mov ecx, [esp+0x04]
    c.eax = c.edx;  // 000B4487 mov eax, edx
    c.edx = R32(c.esp + 0x8u);  // 000B4489 mov edx, [esp+0x08]
    W32(c.eax, c.ecx);  // 000B448D mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 000B448F mov [eax+0x04], edx
    return Ret(c);  // 000B4492 ret
}

// PhysWorld_FindObject1c0ByOwner (000B44A0): the world's 0x1C0 object (+0x1D8, count +0x1E4) whose owner (+0x1B0) is the argument, else 0
void PhysWorld_FindObject1c0ByOwner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x90A87Cu);  // 000B44A0 mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x1D8u);  // 000B44A5 mov ecx, [eax+0x1D8]
    c.edx = R32(c.eax + 0x1E4u);  // 000B44AB mov edx, [eax+0x1E4]
    c.eax = c.ecx;  // 000B44B1 mov eax, ecx
    c.edx = c.eax + c.edx * 4;  // 000B44B3 lea edx, [eax+edx*4]
    ua = c.edx; ub = c.ecx;
    Push(c, c.esi);  // 000B44B8 push esi
    if (ua == ub) goto loc_000B44D1;  // 000B44B9 jz 0x000B44D1
    c.esi = R32(c.esp + 0x8u);  // 000B44BB mov esi, [esp+0x08]
loc_000B44C0:
    c.eax = R32(c.ecx);  // 000B44C0 mov eax, [ecx]
    if (R32(c.eax + 0x1B0u) == c.esi) goto loc_000B44D3;  // 000B44C8 jz 0x000B44D3
    c.ecx = c.ecx + 0x4u;  // 000B44CA add ecx, 0x04
    if (c.edx != c.ecx) goto loc_000B44C0;  // 000B44CF jnz 0x000B44C0
loc_000B44D1:
    c.eax = 0u;  // 000B44D1 xor eax, eax
loc_000B44D3:
    c.esi = Pop(c);  // 000B44D3 pop esi
    return Ret(c);  // 000B44D4 ret
}

// PhysWorld_AllocBody (000B47B0): the next body of the world's pool (+0x1EC, count +0x1F8 of +0x1F4), 0 when used up
void PhysWorld_AllocBody(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B47B0 mov ecx, [0x0090A87C]
    c.edx = R32(c.ecx + 0x1F8u);  // 000B47B6 mov edx, [ecx+0x1F8]
    if (int32_t(c.edx) >= int32_t(R32(c.ecx + 0x1F4u))) {  // 000B47C2 jl 0x000B47C7
        c.eax = 0u;  // 000B47C4 xor eax, eax
        return Ret(c);  // 000B47C6 ret
    }
    c.eax = R32(c.ecx + 0x1ECu);  // 000B47C7 mov eax, [ecx+0x1EC]
    c.eax = R32(c.eax + c.edx * 4);  // 000B47CD mov eax, [eax+edx*4]
    c.edx = c.edx + 1u;  // 000B47D0 inc edx
    W32(c.ecx + 0x1F8u, c.edx);  // 000B47D1 mov [ecx+0x1F8], edx
    return Ret(c);  // 000B47D7 ret
}

// PhysWorld_AllocConstraint50 (000B47E0): a 0x50 constraint from the world's pool at +0x228 (PhysConstraintPool_Alloc) between the two argument bodies
void PhysWorld_AllocConstraint50(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000B47E0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000B47E4 mov ecx, [esp+0x04]
    c.edx = R32(0x90A87Cu);  // 000B47E8 mov edx, [0x0090A87C]
    Push(c, c.eax);  // 000B47EE push eax
    Push(c, c.ecx);  // 000B47EF push ecx
    c.edx = c.edx + 0x228u;  // 000B47F0 add edx, 0x228
    Push(c, 0x0u);  // 000B47F6 push 0x00
    Push(c, c.edx);  // 000B47F8 push edx
    CallAt(c, 0x000B5FE0, 0x000B47FE);  // 000B47F9 call 0x000B5FE0
    c.esp = c.esp + 0x10u;  // 000B47FE add esp, 0x10
    return Ret(c);  // 000B4801 ret
}

// PhysWorld_AllocConstraint28c (000B48C0): a 0x28C constraint from the world's pool at +0x28C (PhysConstraintPool28c_Alloc) between the two argument bodies
void PhysWorld_AllocConstraint28c(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000B48C0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000B48C4 mov ecx, [esp+0x04]
    c.edx = R32(0x90A87Cu);  // 000B48C8 mov edx, [0x0090A87C]
    Push(c, c.eax);  // 000B48CE push eax
    Push(c, c.ecx);  // 000B48CF push ecx
    c.edx = c.edx + 0x28Cu;  // 000B48D0 add edx, 0x28C
    Push(c, 0x0u);  // 000B48D6 push 0x00
    Push(c, c.edx);  // 000B48D8 push edx
    CallAt(c, 0x000B6040, 0x000B48DE);  // 000B48D9 call 0x000B6040
    c.esp = c.esp + 0x10u;  // 000B48DE add esp, 0x10
    return Ret(c);  // 000B48E1 ret
}

// PhysWorld_FreeConstraintD0 (000B49B0): the argument constraint returned to the world's 0xD0 pool (+0x2A0, 0xB5F10)
void PhysWorld_FreeConstraintD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B49B0 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B49B4 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B49BA push eax
    c.ecx = c.ecx + 0x2A0u;  // 000B49BB add ecx, 0x2A0
    CallAt(c, 0x000B5F10, 0x000B49C6);  // 000B49C1 call 0x000B5F10
    return Ret(c);  // 000B49C6 ret
}

// PhysWorld_AllocObject1c0 (000B4B10): the next 0x1C0 object of the world's pool (+0x1D8, count +0x1E4 of +0x1E0), 0 when used up
void PhysWorld_AllocObject1c0(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4B10 mov ecx, [0x0090A87C]
    c.edx = R32(c.ecx + 0x1E4u);  // 000B4B16 mov edx, [ecx+0x1E4]
    if (int32_t(c.edx) >= int32_t(R32(c.ecx + 0x1E0u))) {  // 000B4B22 jl 0x000B4B27
        c.eax = 0u;  // 000B4B24 xor eax, eax
        return Ret(c);  // 000B4B26 ret
    }
    c.eax = R32(c.ecx + 0x1D8u);  // 000B4B27 mov eax, [ecx+0x1D8]
    c.eax = R32(c.eax + c.edx * 4);  // 000B4B2D mov eax, [eax+edx*4]
    c.edx = c.edx + 1u;  // 000B4B30 inc edx
    W32(c.ecx + 0x1E4u, c.edx);  // 000B4B31 mov [ecx+0x1E4], edx
    return Ret(c);  // 000B4B37 ret
}

// PhysWorld_GetBodyPair_Wrapper (000B4BC0): the world's body pair entry (+0x1FC, 0xB62D0) of the two argument bodies
void PhysWorld_GetBodyPair_Wrapper(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000B4BC0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000B4BC4 mov ecx, [esp+0x04]
    c.edx = R32(0x90A87Cu);  // 000B4BC8 mov edx, [0x0090A87C]
    Push(c, c.eax);  // 000B4BCE push eax
    Push(c, c.ecx);  // 000B4BCF push ecx
    c.edx = c.edx + 0x1FCu;  // 000B4BD0 add edx, 0x1FC
    Push(c, 0x0u);  // 000B4BD6 push 0x00
    Push(c, c.edx);  // 000B4BD8 push edx
    CallAt(c, 0x000B62D0, 0x000B4BDE);  // 000B4BD9 call 0x000B62D0
    c.esp = c.esp + 0x10u;  // 000B4BDE add esp, 0x10
    return Ret(c);  // 000B4BE1 ret
}

// PhysWorld_DestroyBody (000B56E0): a body's constraints removed (PhysWorld_RemoveBodyConstraints) and the body returned to the world's pool (+0x1E8, 0xB5B70)
void PhysWorld_DestroyBody(X86Context& c) {
    Push(c, c.esi);  // 000B56E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000B56E1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 000B56E5 push esi
    CallAt(c, 0x000B5010, 0x000B56EB);  // 000B56E6 call 0x000B5010
    c.ecx = R32(0x90A87Cu);  // 000B56EB mov ecx, [0x0090A87C]
    c.esp = c.esp + 0x4u;  // 000B56F1 add esp, 0x04
    Push(c, c.esi);  // 000B56F4 push esi
    c.ecx = c.ecx + 0x1E8u;  // 000B56F5 add ecx, 0x1E8
    CallAt(c, 0x000B5B70, 0x000B5700);  // 000B56FB call 0x000B5B70
    c.esi = Pop(c);  // 000B5700 pop esi
    return Ret(c);  // 000B5701 ret
}

// PhysWorld_DestroyObject1c0 (000B5710): an object's constraints removed (PhysWorld_RemoveBodyConstraints) and the object returned to the world's pool (+0x1D4, 0xB5AE0)
void PhysWorld_DestroyObject1c0(X86Context& c) {
    Push(c, c.esi);  // 000B5710 push esi
    c.esi = R32(c.esp + 0x8u);  // 000B5711 mov esi, [esp+0x08]
    Push(c, c.esi);  // 000B5715 push esi
    CallAt(c, 0x000B5010, 0x000B571B);  // 000B5716 call 0x000B5010
    c.ecx = R32(0x90A87Cu);  // 000B571B mov ecx, [0x0090A87C]
    c.esp = c.esp + 0x4u;  // 000B5721 add esp, 0x04
    Push(c, c.esi);  // 000B5724 push esi
    c.ecx = c.ecx + 0x1D4u;  // 000B5725 add ecx, 0x1D4
    CallAt(c, 0x000B5AE0, 0x000B5730);  // 000B572B call 0x000B5AE0
    c.esi = Pop(c);  // 000B5730 pop esi
    return Ret(c);  // 000B5731 ret
}

// PhysConstraintPoolF0_Reset (000B58C0): a pool of 0xF0-byte constraints made all free: its index table (+8) numbered, its pointer table (+4) pointed at the blocks (+0), the used count (+0x10) cleared
void PhysConstraintPoolF0_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B58C0 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B58C3 xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_000B58F0;  // 000B58C7 jle 0x000B58F0
    Push(c, c.ebx);  // 000B58C9 push ebx
    c.edx = 0u;  // 000B58CA xor edx, edx
    Push(c, c.edi);  // 000B58CC push edi
    c.ecx = c.ecx;  // 000B58CD lea ecx, [ecx]
loc_000B58D0:
    c.edi = R32(c.ecx + 0x8u);  // 000B58D0 mov edi, [ecx+0x08]
    W32(c.edi + c.eax * 4, c.eax);  // 000B58D3 mov [edi+eax*4], eax
    c.edi = R32(c.ecx);  // 000B58D6 mov edi, [ecx]
    c.ebx = R32(c.ecx + 0x4u);  // 000B58D8 mov ebx, [ecx+0x04]
    c.edi = c.edi + c.edx;  // 000B58DB add edi, edx
    W32(c.ebx + c.eax * 4, c.edi);  // 000B58DD mov [ebx+eax*4], edi
    c.edi = R32(c.ecx + 0xCu);  // 000B58E0 mov edi, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 000B58E3 inc eax
    c.edx = c.edx + 0xF0u;  // 000B58E4 add edx, 0xF0
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_000B58D0;  // 000B58EC jl 0x000B58D0
    c.edi = Pop(c);  // 000B58EE pop edi
    c.ebx = Pop(c);  // 000B58EF pop ebx
loc_000B58F0:
    W32(c.ecx + 0x10u, 0x0u);  // 000B58F0 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B58F7 ret
}

// PhysConstraintPoolE0_Reset (000B5980): the same for a pool of 0xE0-byte constraints
void PhysConstraintPoolE0_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B5980 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B5983 xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_000B59B0;  // 000B5987 jle 0x000B59B0
    Push(c, c.ebx);  // 000B5989 push ebx
    c.edx = 0u;  // 000B598A xor edx, edx
    Push(c, c.edi);  // 000B598C push edi
    c.ecx = c.ecx;  // 000B598D lea ecx, [ecx]
loc_000B5990:
    c.edi = R32(c.ecx + 0x8u);  // 000B5990 mov edi, [ecx+0x08]
    W32(c.edi + c.eax * 4, c.eax);  // 000B5993 mov [edi+eax*4], eax
    c.edi = R32(c.ecx);  // 000B5996 mov edi, [ecx]
    c.ebx = R32(c.ecx + 0x4u);  // 000B5998 mov ebx, [ecx+0x04]
    c.edi = c.edi + c.edx;  // 000B599B add edi, edx
    W32(c.ebx + c.eax * 4, c.edi);  // 000B599D mov [ebx+eax*4], edi
    c.edi = R32(c.ecx + 0xCu);  // 000B59A0 mov edi, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 000B59A3 inc eax
    c.edx = c.edx + 0xE0u;  // 000B59A4 add edx, 0xE0
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_000B5990;  // 000B59AC jl 0x000B5990
    c.edi = Pop(c);  // 000B59AE pop edi
    c.ebx = Pop(c);  // 000B59AF pop ebx
loc_000B59B0:
    W32(c.ecx + 0x10u, 0x0u);  // 000B59B0 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B59B7 ret
}

// PhysConstraint1B0_Init (000B5AA0): a 0x1B0 constraint's 12 links (+0x34, 8 each) set to -1, its list head (+0x110) made empty and +0x30 cleared
void PhysConstraint1B0_Init(X86Context& c) {
    c.eax = c.ecx;  // 000B5AA0 mov eax, ecx
    Push(c, c.esi);  // 000B5AA2 push esi
    c.edx = c.eax + 0x34u;  // 000B5AA3 lea edx, [eax+0x34]
    c.esi = 0xCu;  // 000B5AA6 mov esi, 0x0C
    goto loc_000B5AB0;  // 000B5AAB jmp 0x000B5AB0
loc_000B5AB0:
    W32(c.edx, 0xFFFFFFFFu);  // 000B5AB0 mov dword ptr [edx], 0xFFFFFFFF
    c.edx = c.edx + 0x8u;  // 000B5AB6 add edx, 0x08
    c.esi = c.esi - 1u;  // 000B5AB9 dec esi
    if (c.esi != 0) goto loc_000B5AB0;  // 000B5ABA jnz 0x000B5AB0
    c.edx = c.eax + 0x110u;  // 000B5ABC lea edx, [eax+0x110]
    c.ecx = 0u;  // 000B5AC2 xor ecx, ecx
    W32(c.edx + 0x80u, c.edx);  // 000B5AC4 mov [edx+0x80], edx
    W32(c.edx + 0x84u, c.ecx);  // 000B5ACA mov [edx+0x84], ecx
    W32(c.eax + 0x30u, c.ecx);  // 000B5AD0 mov [eax+0x30], ecx
    c.esi = Pop(c);  // 000B5AD3 pop esi
    return Ret(c);  // 000B5AD4 ret
}

// PhysPairTree_AllocNode (000B5F90): the next 0x18-byte node of a pair tree's pool (+0, count +8 of +4), cleared, with the pair (8 bytes) from the argument (written at 0 when used up, as the game does)
void PhysPairTree_AllocNode(X86Context& c) {
    c.edx = R32(c.ecx + 0x8u);  // 000B5F90 mov edx, [ecx+0x08]
    if (int32_t(c.edx) >= int32_t(R32(c.ecx + 0x4u))) {  // 000B5F96 jl 0x000B5F9C
        c.eax = 0u;  // 000B5F98 xor eax, eax
        goto loc_000B5FAA;  // 000B5F9A jmp 0x000B5FAA
    }
    Push(c, c.edi);  // 000B5F9C push edi
    c.edi = R32(c.ecx);  // 000B5F9D mov edi, [ecx]
    c.eax = c.edx + c.edx * 2;  // 000B5F9F lea eax, [edx+edx*2]
    c.edx = c.edx + 1u;  // 000B5FA2 inc edx
    c.eax = c.edi + c.eax * 8;  // 000B5FA3 lea eax, [edi+eax*8]
    W32(c.ecx + 0x8u, c.edx);  // 000B5FA6 mov [ecx+0x08], edx
    c.edi = Pop(c);  // 000B5FA9 pop edi
loc_000B5FAA:
    c.ecx = R32(c.esp + 0x4u);  // 000B5FAA mov ecx, [esp+0x04]
    W32(c.eax, 0x0u);  // 000B5FAE mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 000B5FB4 mov dword ptr [eax+0x04], 0x00
    W32(c.eax + 0x8u, 0x0u);  // 000B5FBB mov dword ptr [eax+0x08], 0x00
    c.edx = R32(c.ecx);  // 000B5FC2 mov edx, [ecx]
    W32(c.eax + 0xCu, c.edx);  // 000B5FC4 mov [eax+0x0C], edx
    c.ecx = R32(c.ecx + 0x4u);  // 000B5FC7 mov ecx, [ecx+0x04]
    W32(c.eax + 0x10u, c.ecx);  // 000B5FCA mov [eax+0x10], ecx
    W32(c.eax + 0x14u, 0x0u);  // 000B5FCD mov dword ptr [eax+0x14], 0x00
    return Ret(c, 0x4);  // 000B5FD4 ret 0x04
}

// PhysContact_AllocBufferB0 (000B72F0): 0xA0 bytes, 16-aligned, taken from the argument's arena (+0x2BC, end +0x2B8) for the contact's +0xB0 (0 when it does not fit)
void PhysContact_AllocBufferB0(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 000B72F0 mov edx, [esp+0x04]
    c.eax = R32(c.edx + 0x2BCu);  // 000B72F4 mov eax, [edx+0x2BC]
    c.eax = c.eax + 0xFu;  // 000B72FA add eax, 0x0F
    Push(c, c.esi);  // 000B72FD push esi
    c.eax = c.eax & 0xFFFFFFF0u;  // 000B72FE and eax, 0xFFFFFFF0
    Push(c, c.edi);  // 000B7301 push edi
    c.edi = R32(c.edx + 0x2B8u);  // 000B7302 mov edi, [edx+0x2B8]
    c.esi = c.eax + 0xA0u;  // 000B7308 lea esi, [eax+0xA0]
    if (c.esi <= c.edi) {  // 000B7310 jnbe 0x000B731C
        ua = c.eax;
        W32(c.edx + 0x2BCu, c.esi);  // 000B7314 mov [edx+0x2BC], esi
        if (ua != 0) goto loc_000B731E;  // 000B731A jnz 0x000B731E
    }
    c.eax = 0u;  // 000B731C xor eax, eax
loc_000B731E:
    c.edi = Pop(c);  // 000B731E pop edi
    W32(c.ecx + 0xB0u, c.eax);  // 000B731F mov [ecx+0xB0], eax
    c.esi = Pop(c);  // 000B7325 pop esi
    return Ret(c, 0x4);  // 000B7326 ret 0x04
}

// PhysContact_AllocBufferB4 (000B7330): the same for the contact's +0xB4
void PhysContact_AllocBufferB4(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 000B7330 mov edx, [esp+0x04]
    c.eax = R32(c.edx + 0x2BCu);  // 000B7334 mov eax, [edx+0x2BC]
    c.eax = c.eax + 0xFu;  // 000B733A add eax, 0x0F
    Push(c, c.esi);  // 000B733D push esi
    c.eax = c.eax & 0xFFFFFFF0u;  // 000B733E and eax, 0xFFFFFFF0
    Push(c, c.edi);  // 000B7341 push edi
    c.edi = R32(c.edx + 0x2B8u);  // 000B7342 mov edi, [edx+0x2B8]
    c.esi = c.eax + 0xA0u;  // 000B7348 lea esi, [eax+0xA0]
    if (c.esi <= c.edi) {  // 000B7350 jnbe 0x000B735C
        ua = c.eax;
        W32(c.edx + 0x2BCu, c.esi);  // 000B7354 mov [edx+0x2BC], esi
        if (ua != 0) goto loc_000B735E;  // 000B735A jnz 0x000B735E
    }
    c.eax = 0u;  // 000B735C xor eax, eax
loc_000B735E:
    c.edi = Pop(c);  // 000B735E pop edi
    W32(c.ecx + 0xB4u, c.eax);  // 000B735F mov [ecx+0xB4], eax
    c.esi = Pop(c);  // 000B7365 pop esi
    return Ret(c, 0x4);  // 000B7366 ret 0x04
}

// PhysBody_SetParam1A0 (000B7550): a body's float +0x1A0 set from the argument and its flag 0x100 (+0x30) set when it is above the constant 0x83EAFC, else cleared
void PhysBody_SetParam1A0(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B7550 movss xmm0, dword ptr [esp+0x04]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    c.eax = R32(c.ecx + 0x30u);  // 000B755D mov eax, [ecx+0x30]
    W32(c.ecx + 0x1A0u, c.xmm[0].u[0]);  // 000B7560 movss [ecx+0x1A0], xmm0
    if (fa > fb) {  // 000B7568 jbe 0x000B7575
        c.eax = c.eax | 0x100u;  // 000B756A or eax, 0x100
        W32(c.ecx + 0x30u, c.eax);  // 000B756F mov [ecx+0x30], eax
        return Ret(c, 0x4);  // 000B7572 ret 0x04
    }
    c.eax = c.eax & 0xFFFFFEFFu;  // 000B7575 and eax, 0xFFFFFEFF
    W32(c.ecx + 0x30u, c.eax);  // 000B757A mov [ecx+0x30], eax
    return Ret(c, 0x4);  // 000B757D ret 0x04
}

// PhysConstraint_UpdateLengthSq (000B9300): a constraint's +0x48 set to the sum of the squares of +0x34, +0x3C and +0x44
void PhysConstraint_UpdateLengthSq(X86Context& c) {
    LoadSS(c, 2, R32(c.ecx + 0x44u));  // 000B9300 movss xmm2, dword ptr [ecx+0x44]
    LoadSS(c, 1, R32(c.ecx + 0x3Cu));  // 000B9305 movss xmm1, dword ptr [ecx+0x3C]
    LoadSS(c, 0, R32(c.ecx + 0x34u));  // 000B930A movss xmm0, dword ptr [ecx+0x34]
    c.xmm[3] = c.xmm[2];  // 000B930F movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 000B9312 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 000B9316 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000B9319 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000B931D movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 000B9320 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000B9324 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 000B9328 addss xmm3, xmm1
    W32(c.ecx + 0x48u, c.xmm[3].u[0]);  // 000B932C movss [ecx+0x48], xmm3
    return Ret(c, 0x4);  // 000B9331 ret 0x04
}

// PhysConstraint60_ComputeTargetRate (000B93D0): a 0x60 constraint's rate (+0x3C): (target +0x38 - current +0x34) / (the dynamic body's +0x13C * the time step argument)
void PhysConstraint60_ComputeTargetRate(X86Context& c) {
    c.eax = R32(c.ecx);  // 000B93D0 mov eax, [ecx]
    if (c.eax != 0) {  // 000B93D4 jz 0x000B93DF
        if ((uint32_t(R8(c.eax + 0x144u)) & 0x10u) == 0) goto loc_000B93E2;  // 000B93DD jz 0x000B93E2
    }
    c.eax = R32(c.ecx + 0x4u);  // 000B93DF mov eax, [ecx+0x04]
loc_000B93E2:
    LoadSS(c, 1, R32(c.eax + 0x13Cu));  // 000B93E2 movss xmm1, dword ptr [eax+0x13C]
    LoadSS(c, 0, R32(c.ecx + 0x38u));  // 000B93EA movss xmm0, dword ptr [ecx+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x34u);  // 000B93EF subss xmm0, [ecx+0x34]
    c.eax = c.eax + 0x13Cu;  // 000B93F4 add eax, 0x13C
    c.eax = R32(c.esp + 0x4u);  // 000B93F9 mov eax, [esp+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);  // 000B93FD mulss xmm1, [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000B9401 divss xmm0, xmm1
    W32(c.ecx + 0x3Cu, c.xmm[0].u[0]);  // 000B9405 movss [ecx+0x3C], xmm0
    return Ret(c, 0x4);  // 000B940A ret 0x04
}

// PhysConstraint60_AdvanceTarget (000B9410): a 0x60 constraint's current value (+0x34) advanced by its rate (+0x3C) times the time step argument
void PhysConstraint60_AdvanceTarget(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x3Cu));  // 000B9410 movss xmm0, dword ptr [ecx+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x4u);  // 000B9415 mulss xmm0, [esp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x34u);  // 000B941B addss xmm0, [ecx+0x34]
    W32(c.ecx + 0x34u, c.xmm[0].u[0]);  // 000B9420 movss [ecx+0x34], xmm0
    return Ret(c, 0x4);  // 000B9425 ret 0x04
}

// PhysConstraint60_SnapToTarget (000B9430): a 0x60 constraint's current value (+0x34) set to its target (+0x38)
void PhysConstraint60_SnapToTarget(X86Context& c) {
    c.eax = R32(c.ecx + 0x38u);  // 000B9430 mov eax, [ecx+0x38]
    W32(c.ecx + 0x34u, c.eax);  // 000B9433 mov [ecx+0x34], eax
    return Ret(c, 0x4);  // 000B9436 ret 0x04
}

// PhysConstraint_RestoreFrame (000B9440): a constraint's 4x4 frame at +0x10 copied back from the one at +0x50
void PhysConstraint_RestoreFrame(X86Context& c) {
    Push(c, c.esi);  // 000B9440 push esi
    Push(c, c.edi);  // 000B9441 push edi
    c.esi = c.ecx + 0x50u;  // 000B9442 lea esi, [ecx+0x50]
    c.edi = c.ecx + 0x10u;  // 000B9445 lea edi, [ecx+0x10]
    c.ecx = 0x10u;  // 000B9448 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 000B944D rep movsd
    c.edi = Pop(c);  // 000B944F pop edi
    c.esi = Pop(c);  // 000B9450 pop esi
    return Ret(c, 0x4);  // 000B9451 ret 0x04
}

// Phys_SphereMassProperties (000BAAE0): a solid sphere's mass (r^3 times the constant 0x7CDDB0) and its three inertia terms (times r^2 and 0x83EC44) from the radius argument
void Phys_SphereMassProperties(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000BAAE0 sub esp, 0x0C
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 000BAAE3 movss xmm1, dword ptr [esp+0x10]
    c.eax = R32(c.esp + 0x18u);  // 000BAAE9 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 000BAAED mov ecx, [esp+0x14]
    c.xmm[0] = c.xmm[1];  // 000BAAF1 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000BAAF4 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000BAAF8 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x7CDDB0u);  // 000BAAFC mulss xmm0, [0x007CDDB0]
    W32(c.eax, c.xmm[0].u[0]);  // 000BAB04 movss [eax], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000BAB08 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000BAB0C mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC44u);  // 000BAB10 mulss xmm0, [0x0083EC44]
    W32(c.esp, c.xmm[0].u[0]);  // 000BAB18 movss [esp], xmm0
    c.edx = R32(c.esp);  // 000BAB1D mov edx, [esp]
    W32(c.ecx, c.edx);  // 000BAB20 mov [ecx], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000BAB22 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 000BAB28 mov eax, [esp+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000BAB2C movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 000BAB32 mov edx, [esp+0x08]
    W32(c.ecx + 0x4u, c.eax);  // 000BAB36 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 000BAB39 mov [ecx+0x08], edx
    c.esp = c.esp + 0xCu;  // 000BAB3C add esp, 0x0C
    return Ret(c);  // 000BAB3F ret
}

// PhysBody_SetMass (000BBCC0): a body's inverse mass (+0x130) set to the constant 0x83EB20 over the argument
void PhysBody_SetMass(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 000BBCC0 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x4u);  // 000BBCC8 divss xmm0, [esp+0x04]
    W32(c.ecx + 0x130u, c.xmm[0].u[0]);  // 000BBCCE movss [ecx+0x130], xmm0
    return Ret(c, 0x4);  // 000BBCD6 ret 0x04
}

// PhysContact_SolveNormalImpulse (000BCB40): a contact's normal impulse: ((target velocity +0x78 - the normal velocity (PhysContact_GetNormalVelocity)) - +0x80 * the impulse +0x68) / +0x84 + +0x68, then clamped (PhysConstraint_ClampImpulse) (x87)
void PhysContact_SolveNormalImpulse(X86Context& c) {
    Push(c, c.esi);  // 000BCB40 push esi
    c.esi = c.ecx;  // 000BCB41 mov esi, ecx
    CallAt(c, 0x000BF880, 0x000BCB48);  // 000BCB43 call 0x000BF880
    { uint32_t ea = (uint32_t)(c.esi + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 000BCB48 fsubr [esi+0x78]
    x87_push(c, double(F(c.esi + 0x80u)));  // 000BCB4B fld [esi+0x80]
    Push(c, c.ecx);  // 000BCB51 push ecx
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000BCB52 fmul [esi+0x68]
    c.ecx = c.esi;  // 000BCB55 mov ecx, esi
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d - s)); x87_pop(c); }  // 000BCB57 fsubp st1, st0
    { uint32_t ea = (uint32_t)(c.esi + 0x84u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000BCB59 fdiv [esi+0x84]
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000BCB5F fadd [esi+0x68]
    FstpF(c, c.esp);  // 000BCB62 fstp [esp]
    CallAt(c, 0x000BEF00, 0x000BCB6A);  // 000BCB65 call 0x000BEF00
    c.esi = Pop(c);  // 000BCB6A pop esi
    return Ret(c);  // 000BCB6B ret
}

// PhysObj_SetTargetPoint (000C2DA0): the 16 bytes at the argument copied into the object's first part's (+0x28, then +4) target (+0x40) and its flag +0x5C set
void PhysObj_SetTargetPoint(X86Context& c) {
    Push(c, c.ebp);  // 000C2DA0 push ebp
    c.ebp = c.esp;  // 000C2DA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C2DA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000C2DA6 sub esp, 0x10
    c.eax = R32(c.ecx + 0x28u);  // 000C2DA9 mov eax, [ecx+0x28]
    c.eax = R32(c.eax + 0x4u);  // 000C2DAC mov eax, [eax+0x04]
    c.ecx = R32(c.ebp + 0x8u);  // 000C2DAF mov ecx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C2DB2 movups xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C2DB5 movaps [esp], xmm0
    c.ecx = R32(c.esp);  // 000C2DB9 mov ecx, [esp]
    c.edx = c.eax + 0x40u;  // 000C2DBC lea edx, [eax+0x40]
    W32(c.edx, c.ecx);  // 000C2DBF mov [edx], ecx
    c.ecx = R32(c.esp + 0x4u);  // 000C2DC1 mov ecx, [esp+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 000C2DC5 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x8u);  // 000C2DC8 mov ecx, [esp+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000C2DCC mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0xCu);  // 000C2DCF mov ecx, [esp+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 000C2DD3 mov [edx+0x0C], ecx
    W8(c.eax + 0x5Cu, uint8_t(0x1u));  // 000C2DD6 mov byte ptr [eax+0x5C], 0x01
    c.esp = c.ebp;  // 000C2DDA mov esp, ebp
    c.ebp = Pop(c);  // 000C2DDC pop ebp
    return Ret(c, 0x4);  // 000C2DDD ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(00029B70) { decomp::PhysRagdoll_InitLists(ctx); }
DECOMP_FUNC(0002B2C0) { decomp::VehiclePhys_AllocFromPool(ctx); }
DECOMP_FUNC(0002B4C0) { decomp::RagdollCapsulePool_ResetSlots(ctx); }
DECOMP_FUNC(000B3050) { decomp::PhysRagdoll_ResetLaunch(ctx); }
DECOMP_FUNC(000B3090) { decomp::PhysRagdoll_SetLaunchTarget(ctx); }
DECOMP_FUNC(000B3110) { decomp::PhysRagdoll_AllocBody(ctx); }
DECOMP_FUNC(000B3130) { decomp::PhysRagdoll_CreateJoint(ctx); }
DECOMP_FUNC(000B31C0) { decomp::PhysRagdoll_FreeConstraintD0(ctx); }
DECOMP_FUNC(000B38A0) { decomp::PhysRagdoll_SetBodiesField134(ctx); }
DECOMP_FUNC(000B3BA0) { decomp::PhysRagdoll_DampLinear(ctx); }
DECOMP_FUNC(000B3BD0) { decomp::PhysRagdoll_DampAngular(ctx); }
DECOMP_FUNC(000B4030) { decomp::PhysWorld_GetStaticBody(ctx); }
DECOMP_FUNC(000B4450) { decomp::PhysWorld_AllocLink10(ctx); }
DECOMP_FUNC(000B44A0) { decomp::PhysWorld_FindObject1c0ByOwner(ctx); }
DECOMP_FUNC(000B47B0) { decomp::PhysWorld_AllocBody(ctx); }
DECOMP_FUNC(000B47E0) { decomp::PhysWorld_AllocConstraint50(ctx); }
DECOMP_FUNC(000B48C0) { decomp::PhysWorld_AllocConstraint28c(ctx); }
DECOMP_FUNC(000B49B0) { decomp::PhysWorld_FreeConstraintD0(ctx); }
DECOMP_FUNC(000B4B10) { decomp::PhysWorld_AllocObject1c0(ctx); }
DECOMP_FUNC(000B4BC0) { decomp::PhysWorld_GetBodyPair_Wrapper(ctx); }
DECOMP_FUNC(000B56E0) { decomp::PhysWorld_DestroyBody(ctx); }
DECOMP_FUNC(000B5710) { decomp::PhysWorld_DestroyObject1c0(ctx); }
DECOMP_FUNC(000B58C0) { decomp::PhysConstraintPoolF0_Reset(ctx); }
DECOMP_FUNC(000B5980) { decomp::PhysConstraintPoolE0_Reset(ctx); }
DECOMP_FUNC(000B5AA0) { decomp::PhysConstraint1B0_Init(ctx); }
DECOMP_FUNC(000B5F90) { decomp::PhysPairTree_AllocNode(ctx); }
DECOMP_FUNC(000B72F0) { decomp::PhysContact_AllocBufferB0(ctx); }
DECOMP_FUNC(000B7330) { decomp::PhysContact_AllocBufferB4(ctx); }
DECOMP_FUNC(000B7550) { decomp::PhysBody_SetParam1A0(ctx); }
DECOMP_FUNC(000B9300) { decomp::PhysConstraint_UpdateLengthSq(ctx); }
DECOMP_FUNC(000B93D0) { decomp::PhysConstraint60_ComputeTargetRate(ctx); }
DECOMP_FUNC(000B9410) { decomp::PhysConstraint60_AdvanceTarget(ctx); }
DECOMP_FUNC(000B9430) { decomp::PhysConstraint60_SnapToTarget(ctx); }
DECOMP_FUNC(000B9440) { decomp::PhysConstraint_RestoreFrame(ctx); }
DECOMP_FUNC(000BAAE0) { decomp::Phys_SphereMassProperties(ctx); }
DECOMP_FUNC(000BBCC0) { decomp::PhysBody_SetMass(ctx); }
DECOMP_FUNC(000BCB40) { decomp::PhysContact_SolveNormalImpulse(ctx); }
DECOMP_FUNC(000C2DA0) { decomp::PhysObj_SetTargetPoint(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: ragdoll bone matrices and the physics frame.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// PhysRagdoll_RestoreBoneMatrices (00225A40): copies a ragdoll's saved bone matrices (the second argument, 64 bytes each) back to its bones (+0x30 of +0x20 of the ragdoll +0x22C), one per bone (count +0x2F)
void PhysRagdoll_RestoreBoneMatrices(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00225A40 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00225A41 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx + 0x22Cu);  // 00225A45 mov eax, [ebx+0x22C]
    c.edx = uint32_t(R8(c.eax + 0x2Fu));  // 00225A4B movzx edx, byte ptr [eax+0x2F]
    ua = c.edx;
    Push(c, c.ebp);  // 00225A51 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00225A52 mov ebp, [esp+0x10]
    if (int32_t(ua) <= 0) goto loc_00225A7F;  // 00225A56 jle 0x00225A7F
    Push(c, c.esi);  // 00225A58 push esi
    c.eax = 0u;  // 00225A59 xor eax, eax
    Push(c, c.edi);  // 00225A5B push edi
    c.esp = c.esp;  // 00225A5C lea esp, [esp]
loc_00225A60:
    c.ecx = R32(c.ebx + 0x22Cu);  // 00225A60 mov ecx, [ebx+0x22C]
    c.ecx = R32(c.ecx + 0x20u);  // 00225A66 mov ecx, [ecx+0x20]
    c.edi = c.ecx + c.eax * 1 + 0x30u;  // 00225A69 lea edi, [ecx+eax*1+0x30]
    c.esi = c.eax + c.ebp * 1;  // 00225A6D lea esi, [eax+ebp*1]
    c.ecx = 0x10u;  // 00225A70 mov ecx, 0x10
    c.eax = c.eax + 0x40u;  // 00225A75 add eax, 0x40
    c.edx = c.edx - 1u;  // 00225A78 dec edx
    ua = c.edx;
    x86_rep_movs(c, kernel::g_base, 4);  // 00225A79 rep movsd
    if (ua != 0) goto loc_00225A60;  // 00225A7B jnz 0x00225A60
    c.edi = Pop(c);  // 00225A7D pop edi
    c.esi = Pop(c);  // 00225A7E pop esi
loc_00225A7F:
    c.ebp = Pop(c);  // 00225A7F pop ebp
    c.ebx = Pop(c);  // 00225A80 pop ebx
    return Ret(c);  // 00225A81 ret
}

// PhysRagdoll_SaveBoneMatrices (00225A90): copies a ragdoll's bone matrices (+0x30 of +0x20 of the ragdoll +0x22C) to the second argument, 64 bytes per bone (count +0x2F)
void PhysRagdoll_SaveBoneMatrices(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00225A90 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00225A91 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx + 0x22Cu);  // 00225A95 mov eax, [ebx+0x22C]
    c.edx = uint32_t(R8(c.eax + 0x2Fu));  // 00225A9B movzx edx, byte ptr [eax+0x2F]
    ua = c.edx;
    Push(c, c.ebp);  // 00225AA1 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00225AA2 mov ebp, [esp+0x10]
    if (int32_t(ua) <= 0) goto loc_00225ACF;  // 00225AA6 jle 0x00225ACF
    Push(c, c.esi);  // 00225AA8 push esi
    c.eax = 0u;  // 00225AA9 xor eax, eax
    Push(c, c.edi);  // 00225AAB push edi
    c.esp = c.esp;  // 00225AAC lea esp, [esp]
loc_00225AB0:
    c.ecx = R32(c.ebx + 0x22Cu);  // 00225AB0 mov ecx, [ebx+0x22C]
    c.ecx = R32(c.ecx + 0x20u);  // 00225AB6 mov ecx, [ecx+0x20]
    c.esi = c.ecx + c.eax * 1 + 0x30u;  // 00225AB9 lea esi, [ecx+eax*1+0x30]
    c.edi = c.eax + c.ebp * 1;  // 00225ABD lea edi, [eax+ebp*1]
    c.ecx = 0x10u;  // 00225AC0 mov ecx, 0x10
    c.eax = c.eax + 0x40u;  // 00225AC5 add eax, 0x40
    c.edx = c.edx - 1u;  // 00225AC8 dec edx
    ua = c.edx;
    x86_rep_movs(c, kernel::g_base, 4);  // 00225AC9 rep movsd
    if (ua != 0) goto loc_00225AB0;  // 00225ACB jnz 0x00225AB0
    c.edi = Pop(c);  // 00225ACD pop edi
    c.esi = Pop(c);  // 00225ACE pop esi
loc_00225ACF:
    c.ebp = Pop(c);  // 00225ACF pop ebp
    c.ebx = Pop(c);  // 00225AD0 pop ebx
    return Ret(c);  // 00225AD1 ret
}

// Ragdoll_RefreshBoneMatrices (0022C890): for a ragdoll's 10 bones (indices at +0x550): the bone's world matrix (G_DObjGetWorldBoneMatrix) copied to its current and previous matrices (+0x290.., +0x10..); xmm0 stored at +0x564 (ret 4)
void Ragdoll_RefreshBoneMatrices(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0022C890 push ebp
    c.ebp = c.esp;  // 0022C891 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022C893 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 0022C896 sub esp, 0x54
    c.eax = R32(c.ebp + 0x8u);  // 0022C899 mov eax, [ebp+0x08]
    Push(c, c.ebx);  // 0022C89C push ebx
    Push(c, c.esi);  // 0022C89D push esi
    c.ecx = c.eax + 0x550u;  // 0022C89E lea ecx, [eax+0x550]
    Push(c, c.edi);  // 0022C8A4 push edi
    W32(c.eax + 0x564u, c.xmm[0].u[0]);  // 0022C8A5 movss [eax+0x564], xmm0
    c.ebx = c.eax + 0x10u;  // 0022C8AD lea ebx, [eax+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 0022C8B0 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, 0xAu);  // 0022C8B4 mov dword ptr [esp+0x1C], 0x0A
    goto loc_0022C8C1;  // 0022C8BC jmp 0x0022C8C1
loc_0022C8BE:
    c.eax = R32(c.ebp + 0x8u);  // 0022C8BE mov eax, [ebp+0x08]
loc_0022C8C1:
    c.edx = R32(c.esp + 0x18u);  // 0022C8C1 mov edx, [esp+0x18]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));  // 0022C8C5 movsx ecx, word ptr [edx]
    c.eax = R32(c.eax);  // 0022C8C8 mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0022C8CA lea edx, [esp+0x20]
    Push(c, c.edx);  // 0022C8CE push edx
    CallAt(c, 0x002D6800, 0x0022C8D4);  // 0022C8CF call 0x002D6800
    c.edx = R32(c.esp + 0x18u);  // 0022C8D4 mov edx, [esp+0x18]
    c.esi = c.eax;  // 0022C8D8 mov esi, eax
    c.edi = c.ebx + 0x280u;  // 0022C8DA lea edi, [ebx+0x280]
    c.ecx = 0x10u;  // 0022C8E0 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 0022C8E5 rep movsd
    c.esi = c.eax;  // 0022C8E7 mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 0022C8E9 mov eax, [esp+0x1C]
    c.edi = c.ebx;  // 0022C8ED mov edi, ebx
    c.edx = c.edx + 0x2u;  // 0022C8EF add edx, 0x02
    c.ebx = c.ebx + 0x40u;  // 0022C8F2 add ebx, 0x40
    c.ecx = 0x10u;  // 0022C8F5 mov ecx, 0x10
    c.eax = c.eax - 1u;  // 0022C8FA dec eax
    ua = c.eax;
    x86_rep_movs(c, kernel::g_base, 4);  // 0022C8FB rep movsd
    W32(c.esp + 0x18u, c.edx);  // 0022C8FD mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 0022C901 mov [esp+0x1C], eax
    if (ua != 0) goto loc_0022C8BE;  // 0022C905 jnz 0x0022C8BE
    c.edi = Pop(c);  // 0022C907 pop edi
    c.esi = Pop(c);  // 0022C908 pop esi
    c.ebx = Pop(c);  // 0022C909 pop ebx
    c.esp = c.ebp;  // 0022C90A mov esp, ebp
    c.ebp = Pop(c);  // 0022C90C pop ebp
    return Ret(c, 0x4);  // 0022C90D ret 0x04
}

// G_VehiclePhysicsFrame (00233BD0): a physics frame of the given time scaled by 0x8FF028: ragdolls from entities, Phys_RunFrame, physics objects, ragdolls, then every vehicle of the list 0x8FEB70 (count 0x8FEB9C) from its physics
void G_VehiclePhysicsFrame(X86Context& c) {
    x87_push(c, double(F(0x8FF028u)));  // 00233BD0 fld [0x008FF028]
    Push(c, c.esi);  // 00233BD6 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00233BD7 fmul [esp+0x08]
    Push(c, c.edi);  // 00233BDB push edi
    FstpF(c, c.esp + 0xCu);  // 00233BDC fstp [esp+0x0C]
    c.esi = R32(c.esp + 0xCu);  // 00233BE0 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00233BE4 push esi
    CallAt(c, 0x00230390, 0x00233BEA);  // 00233BE5 call 0x00230390
    Push(c, c.esi);  // 00233BEA push esi
    CallAt(c, 0x000B4170, 0x00233BF0);  // 00233BEB call 0x000B4170
    CallAt(c, 0x00230930, 0x00233BF5);  // 00233BF0 call 0x00230930
    Push(c, c.esi);  // 00233BF5 push esi
    CallAt(c, 0x00230350, 0x00233BFB);  // 00233BF6 call 0x00230350
    c.edi = R32(0x8FEB9Cu);  // 00233BFB mov edi, [0x008FEB9C]
    c.esi = 0x8FEB70u;  // 00233C01 mov esi, 0x8FEB70
    c.edi = c.edi * 4 + 0x8FEB70u;  // 00233C06 lea edi, [edi*4+0x8FEB70]
    c.esp = c.esp + 0xCu;  // 00233C0D add esp, 0x0C
    if (c.edi == c.esi) goto loc_00233C23;  // 00233C12 jz 0x00233C23
loc_00233C14:
    c.eax = R32(c.esi);  // 00233C14 mov eax, [esi]
    Push(c, c.eax);  // 00233C16 push eax
    CallAt(c, 0x0022D230, 0x00233C1C);  // 00233C17 call 0x0022D230
    c.esi = c.esi + 0x4u;  // 00233C1C add esi, 0x04
    if (c.esi != c.edi) goto loc_00233C14;  // 00233C21 jnz 0x00233C14
loc_00233C23:
    c.edi = Pop(c);  // 00233C23 pop edi
    c.esi = Pop(c);  // 00233C24 pop esi
    return Ret(c);  // 00233C25 ret
}
}  // namespace decomp

DECOMP_FUNC(00225A40) { decomp::PhysRagdoll_RestoreBoneMatrices(ctx); }
DECOMP_FUNC(00225A90) { decomp::PhysRagdoll_SaveBoneMatrices(ctx); }
DECOMP_FUNC(0022C890) { decomp::Ragdoll_RefreshBoneMatrices(ctx); }
DECOMP_FUNC(00233BD0) { decomp::G_VehiclePhysicsFrame(ctx); }
// ---- a1 round 2 ----
// Agent 1, round 2: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// PhysRagdoll_InitState (00029CE0): a ragdoll (edi) set up: its lists (PhysRagdoll_InitLists), two more list heads, the capsule pool (RagdollCapsulePool_ResetSlots) and pair pool (RagdollCapsulePairPool_Reset), its owner (+0x1D30) from the argument
void PhysRagdoll_InitState(X86Context& c) {
    Push(c, c.ebx);  // 00029CE0 push ebx
    Push(c, c.esi);  // 00029CE1 push esi
    c.esi = c.edi;  // 00029CE2 mov esi, edi
    CallAt(c, 0x00029B70, 0x00029CE9);  // 00029CE4 call 0x00029B70
    c.eax = c.edi + 0x4B0u;  // 00029CE9 lea eax, [edi+0x4B0]
    W32(c.eax + 0x5A0u, c.eax);  // 00029CEF mov [eax+0x5A0], eax
    c.ebx = 0u;  // 00029CF5 xor ebx, ebx
    W32(c.eax + 0x5A4u, c.ebx);  // 00029CF7 mov [eax+0x5A4], ebx
    c.eax = c.eax + 0x5B0u;  // 00029CFD add eax, 0x5B0
    c.esi = c.edi + 0x1020u;  // 00029D02 lea esi, [edi+0x1020]
    W32(c.eax + 0x5A0u, c.eax);  // 00029D08 mov [eax+0x5A0], eax
    W32(c.eax + 0x5A4u, c.ebx);  // 00029D0E mov [eax+0x5A4], ebx
    W32(c.esi + 0xC30u, c.esi);  // 00029D14 mov [esi+0xC30], esi
    W32(c.esi + 0xC34u, c.ebx);  // 00029D1A mov [esi+0xC34], ebx
    CallAt(c, 0x0002B4C0, 0x00029D25);  // 00029D20 call 0x0002B4C0
    c.eax = c.edi + 0x1C60u;  // 00029D25 lea eax, [edi+0x1C60]
    W32(c.eax + 0x70u, c.eax);  // 00029D2B mov [eax+0x70], eax
    W32(c.eax + 0x74u, c.ebx);  // 00029D2E mov [eax+0x74], ebx
    CallAt(c, 0x0002B500, 0x00029D36);  // 00029D31 call 0x0002B500
    c.eax = R32(c.esp + 0xCu);  // 00029D36 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00029D3A pop esi
    W32(c.edi + 0x1D30u, c.eax);  // 00029D3B mov [edi+0x1D30], eax
    c.eax = c.edi;  // 00029D41 mov eax, edi
    c.ebx = Pop(c);  // 00029D43 pop ebx
    return Ret(c, 0x4);  // 00029D44 ret 0x04
}

// Ragdoll_AddForce (00029D50): a force (the 16 bytes at eax) added to one of the ragdoll's bodies (PhysRagdoll_AddBodyForce)
void Ragdoll_AddForce(X86Context& c) {
    Push(c, c.ebp);  // 00029D50 push ebp
    c.ebp = c.esp;  // 00029D51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00029D53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00029D56 sub esp, 0x10
    c.ecx = R32(c.eax);  // 00029D59 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00029D5B mov edx, [eax+0x04]
    W32(c.esp, c.ecx);  // 00029D5E mov [esp], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00029D61 mov ecx, [eax+0x08]
    W32(c.esp + 0x4u, c.edx);  // 00029D64 mov [esp+0x04], edx
    c.edx = R32(c.eax + 0xCu);  // 00029D68 mov edx, [eax+0x0C]
    W32(c.esp + 0x8u, c.ecx);  // 00029D6B mov [esp+0x08], ecx
    W32(c.esp + 0xCu, c.edx);  // 00029D6F mov [esp+0x0C], edx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00029D73 movss xmm0, dword ptr [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029D79 movaps xmm1, [esp]
    c.edx = R32(c.ebp + 0xCu);  // 00029D7D mov edx, [ebp+0x0C]
    c.eax = c.esp;  // 00029D80 lea eax, [esp]
    c.ecx = c.eax;  // 00029D83 mov ecx, eax
    Push(c, c.ecx);  // 00029D85 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 00029D86 mov ecx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00029D89 movups [eax], xmm1
    Push(c, c.edx);  // 00029D8C push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00029D8D movss [esp+0x14], xmm0
    CallAt(c, 0x000B38D0, 0x00029D98);  // 00029D93 call 0x000B38D0
    c.esp = c.ebp;  // 00029D98 mov esp, ebp
    c.ebp = Pop(c);  // 00029D9A pop ebp
    return Ret(c, 0x8);  // 00029D9B ret 0x08
}

// Ragdoll_AddForceAtPoint (00029DA0): a force added at a point to one of the ragdoll's bodies (PhysRagdoll_AddBodyForceAtPoint)
void Ragdoll_AddForceAtPoint(X86Context& c) {
    Push(c, c.ebp);  // 00029DA0 push ebp
    c.ebp = c.esp;  // 00029DA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00029DA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 00029DA6 sub esp, 0x20
    c.edx = R32(c.eax);  // 00029DA9 mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00029DAB movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp, c.edx);  // 00029DB1 mov [esp], edx
    c.edx = R32(c.eax + 0x4u);  // 00029DB4 mov edx, [eax+0x04]
    W32(c.esp + 0x4u, c.edx);  // 00029DB7 mov [esp+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 00029DBB mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00029DBE mov eax, [eax+0x0C]
    W32(c.esp + 0xCu, c.eax);  // 00029DC1 mov [esp+0x0C], eax
    c.eax = R32(c.ecx);  // 00029DC5 mov eax, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 00029DC7 mov [esp+0x08], edx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029DCB movaps xmm1, [esp]
    W32(c.esp, c.eax);  // 00029DCF mov [esp], eax
    c.eax = R32(c.ecx + 0x8u);  // 00029DD2 mov eax, [ecx+0x08]
    c.edx = c.esp + 0x10u;  // 00029DD5 lea edx, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00029DD9 movups [edx], xmm1
    c.edx = R32(c.ecx + 0x4u);  // 00029DDC mov edx, [ecx+0x04]
    c.ecx = R32(c.ecx + 0xCu);  // 00029DDF mov ecx, [ecx+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 00029DE2 mov [esp+0x08], eax
    c.eax = R32(c.ebp + 0x10u);  // 00029DE6 mov eax, [ebp+0x10]
    W32(c.esp + 0xCu, c.ecx);  // 00029DE9 mov [esp+0x0C], ecx
    Push(c, c.eax);  // 00029DED push eax
    c.eax = R32(c.ebp + 0xCu);  // 00029DEE mov eax, [ebp+0x0C]
    W32(c.esp + 0x8u, c.edx);  // 00029DF1 mov [esp+0x08], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029DF5 movaps xmm1, [esp+0x04]
    c.ecx = c.esp + 0x14u;  // 00029DFA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00029DFE push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 00029DFF mov ecx, [ebp+0x08]
    c.edx = c.esp + 0x8u;  // 00029E02 lea edx, [esp+0x08]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00029E06 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00029E0C movss xmm0, dword ptr [esp+0x14]
    Push(c, c.edx);  // 00029E12 push edx
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00029E13 movups [edx], xmm1
    Push(c, c.eax);  // 00029E16 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00029E17 movss [esp+0x1C], xmm0
    CallAt(c, 0x000B3300, 0x00029E22);  // 00029E1D call 0x000B3300
    c.esp = c.ebp;  // 00029E22 mov esp, ebp
    c.ebp = Pop(c);  // 00029E24 pop ebp
    return Ret(c, 0xC);  // 00029E25 ret 0x0C
}

// RagdollCapsule_UpdateWorldPoints (0002A5D0): a capsule's segment transformed (RagdollCapsule_TransformSegment) and each of its spheres (+0x80, count +0x84, 0x40 each) moved into the world (RagdollSphere_TransformToWorld)
void RagdollCapsule_UpdateWorldPoints(X86Context& c) {
    Push(c, c.ebx);  // 0002A5D0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0002A5D1 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx + 0x124u);  // 0002A5D5 mov eax, [ebx+0x124]
    Push(c, c.esi);  // 0002A5DB push esi
    Push(c, c.edi);  // 0002A5DC push edi
    c.ecx = c.ebx + 0xB0u;  // 0002A5DD lea ecx, [ebx+0xB0]
    c.eax = c.eax + 0x40u;  // 0002A5E3 add eax, 0x40
    Push(c, c.ecx);  // 0002A5E6 push ecx
    CallAt(c, 0x002279C0, 0x0002A5EC);  // 0002A5E7 call 0x002279C0
    c.edi = R32(c.ebx + 0x84u);  // 0002A5EC mov edi, [ebx+0x84]
    c.esi = R32(c.ebx + 0x80u);  // 0002A5F2 mov esi, [ebx+0x80]
    c.edi = c.edi << 6u;  // 0002A5F8 shl edi, 0x06
    c.edi = c.edi + c.esi;  // 0002A5FB add edi, esi
    if (c.edi == c.esi) goto loc_0002A618;  // 0002A5FF jz 0x0002A618
loc_0002A601:
    c.ecx = R32(c.ebx + 0x124u);  // 0002A601 mov ecx, [ebx+0x124]
    c.ecx = c.ecx + 0x40u;  // 0002A607 add ecx, 0x40
    c.eax = c.esi;  // 0002A60A mov eax, esi
    CallAt(c, 0x00029BD0, 0x0002A611);  // 0002A60C call 0x00029BD0
    c.esi = c.esi + 0x40u;  // 0002A611 add esi, 0x40
    if (c.esi != c.edi) goto loc_0002A601;  // 0002A616 jnz 0x0002A601
loc_0002A618:
    c.edi = Pop(c);  // 0002A618 pop edi
    c.esi = Pop(c);  // 0002A619 pop esi
    c.ebx = Pop(c);  // 0002A61A pop ebx
    return Ret(c, 0x4);  // 0002A61B ret 0x04
}

// PhysContact_ComputeBias_2 (0002AD30): a contact's bias (+0x7C) from its depth (0xBC510) less a slop over the time step argument (at least 0x830678), scaled and limited, with +0x78 and +0x80 set (x87)
void PhysContact_ComputeBias_2(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0002AD30 movss xmm0, dword ptr [esp+0x04]
    LoadSS(c, 1, R32(0x830678u));  // 0002AD36 movss xmm1, dword ptr [0x00830678]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.esi);  // 0002AD41 push esi
    c.esi = c.ecx;  // 0002AD42 mov esi, ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0002AD44 movss [esp+0x08], xmm0
    if (!(fa > fb)) {  // 0002AD4A jnbe 0x0002AD52
        W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0002AD4C movss [esp+0x08], xmm1
    }
    c.ecx = c.esi;  // 0002AD52 mov ecx, esi
    CallAt(c, 0x000BC510, 0x0002AD59);  // 0002AD54 call 0x000BC510
    { uint32_t ea = (uint32_t)(0x830670u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0002AD59 fsub [0x00830670]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 0002AD5F fdiv [esp+0x08]
    { ST(c, 0) = -ST(c, 0); }  // 0002AD63 fchs
    FstpF(c, c.esp + 0x8u);  // 0002AD65 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 0002AD69 fld [esp+0x08]
    x87_push(c, double(F(0x83EAFCu)));  // 0002AD6D fld [0x0083EAFC]
    c.eax = R32(c.esp + 0x8u);  // 0002AD73 mov eax, [esp+0x08]
    W32(c.esi + 0x7Cu, c.eax);  // 0002AD77 mov [esi+0x7C], eax
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0002AD7A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0002AD7C fstp st0
    if (da > db) {  // 0002AD7E jbe 0x0002AD93
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 0002AD80 movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83066Cu);  // 0002AD86 mulss xmm0, [0x0083066C]
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 0002AD8E movss [esi+0x7C], xmm0
    }
    c.xmm[1] = X86Xmm{};  // 0002AD93 xorps xmm1, xmm1
    c.xmm[0] = c.xmm[1];  // 0002AD96 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 0002AD99 subss xmm0, [esp+0x0C]
    if (c.xmm[0].f[0] > F(c.esi + 0x7Cu)) {  // 0002ADA3 jbe 0x0002ADAA
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 0002ADA5 movss [esi+0x7C], xmm0
    }
    LoadSS(c, 0, R32(c.esi + 0x7Cu));  // 0002ADAA movss xmm0, dword ptr [esi+0x7C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0x80u, c.xmm[1].u[0]);  // 0002ADB2 movss [esi+0x80], xmm1
    if (fa >= fb) {  // 0002ADBA jb 0x0002ADCB
        c.ecx = R32(c.esi + 0x7Cu);  // 0002ADBC mov ecx, [esi+0x7C]
        W32(c.esi + 0x78u, c.ecx);  // 0002ADBF mov [esi+0x78], ecx
        W32(c.esi + 0x7Cu, c.xmm[1].u[0]);  // 0002ADC2 movss [esi+0x7C], xmm1
        c.esi = Pop(c);  // 0002ADC7 pop esi
        return Ret(c, 0x8);  // 0002ADC8 ret 0x08
    }
    W32(c.esi + 0x78u, c.xmm[1].u[0]);  // 0002ADCB movss [esi+0x78], xmm1
    c.esi = Pop(c);  // 0002ADD0 pop esi
    return Ret(c, 0x8);  // 0002ADD1 ret 0x08
}

// PhysWorld_AllocContact (0002ADE0): 0xA0 bytes, 16-aligned, from the world's arena (+0x2BC, end +0x2B8) appended to the contact list (+0x2CC head, +0x2D0 tail, count +0x2D4)
void PhysWorld_AllocContact(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x2BCu);  // 0002ADE0 mov eax, [ecx+0x2BC]
    c.eax = c.eax + 0xFu;  // 0002ADE6 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0002ADE9 and eax, 0xFFFFFFF0
    Push(c, c.esi);  // 0002ADEC push esi
    c.esi = R32(c.ecx + 0x2B8u);  // 0002ADED mov esi, [ecx+0x2B8]
    c.edx = c.eax + 0xA0u;  // 0002ADF3 lea edx, [eax+0xA0]
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 0002ADFB pop esi
    if (ua <= ub) {  // 0002ADFC jnbe 0x0002AE08
        ua = c.eax;
        W32(c.ecx + 0x2BCu, c.edx);  // 0002AE00 mov [ecx+0x2BC], edx
        if (ua != 0) goto loc_0002AE0A;  // 0002AE06 jnz 0x0002AE0A
    }
    c.eax = 0u;  // 0002AE08 xor eax, eax
loc_0002AE0A:
    W32(c.ecx + 0x2D4u, R32(c.ecx + 0x2D4u) + 1u);  // 0002AE0A inc [ecx+0x2D4]
    c.edx = R32(c.ecx + 0x2D0u);  // 0002AE10 mov edx, [ecx+0x2D0]
    if (c.edx != 0) {  // 0002AE18 jz 0x0002AE29
        W32(c.edx, c.eax);  // 0002AE1A mov [edx], eax
        W32(c.ecx + 0x2D0u, c.eax);  // 0002AE1C mov [ecx+0x2D0], eax
        W32(c.eax, 0x0u);  // 0002AE22 mov dword ptr [eax], 0x00
        return Ret(c);  // 0002AE28 ret
    }
    W32(c.ecx + 0x2CCu, c.eax);  // 0002AE29 mov [ecx+0x2CC], eax
    W32(c.ecx + 0x2D0u, c.eax);  // 0002AE2F mov [ecx+0x2D0], eax
    W32(c.eax, 0x0u);  // 0002AE35 mov dword ptr [eax], 0x00
    return Ret(c);  // 0002AE3B ret
}

// PhysContacts_Add (0002AE40): a contact record added to the contact set (0xBE080)
void PhysContacts_Add(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x2BCu);  // 0002AE40 mov eax, [ecx+0x2BC]
    c.eax = c.eax + 0xFu;  // 0002AE46 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0002AE49 and eax, 0xFFFFFFF0
    Push(c, c.esi);  // 0002AE4C push esi
    c.esi = R32(c.ecx + 0x2B8u);  // 0002AE4D mov esi, [ecx+0x2B8]
    c.edx = c.eax + 0xA0u;  // 0002AE53 lea edx, [eax+0xA0]
    if (c.edx > c.esi) goto loc_0002AE6B;  // 0002AE5B jnbe 0x0002AE6B
    ua = c.eax;
    W32(c.ecx + 0x2BCu, c.edx);  // 0002AE5F mov [ecx+0x2BC], edx
    if (ua == 0) goto loc_0002AE6B;  // 0002AE65 jz 0x0002AE6B
    c.esi = c.eax;  // 0002AE67 mov esi, eax
    goto loc_0002AE6D;  // 0002AE69 jmp 0x0002AE6D
loc_0002AE6B:
    c.esi = 0u;  // 0002AE6B xor esi, esi
loc_0002AE6D:
    W32(c.ecx + 0x2ECu, R32(c.ecx + 0x2ECu) + 1u);  // 0002AE6D inc [ecx+0x2EC]
    c.eax = R32(c.ecx + 0x2E8u);  // 0002AE73 mov eax, [ecx+0x2E8]
    if (c.eax != 0) {  // 0002AE7B jz 0x0002AE81
        W32(c.eax, c.esi);  // 0002AE7D mov [eax], esi
        goto loc_0002AE87;  // 0002AE7F jmp 0x0002AE87
    }
    W32(c.ecx + 0x2E4u, c.esi);  // 0002AE81 mov [ecx+0x2E4], esi
loc_0002AE87:
    c.eax = R32(c.esp + 0x1Cu);  // 0002AE87 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x14u);  // 0002AE8B mov edx, [esp+0x14]
    Push(c, c.eax);  // 0002AE8F push eax
    c.eax = R32(c.esp + 0x14u);  // 0002AE90 mov eax, [esp+0x14]
    W32(c.ecx + 0x2E8u, c.esi);  // 0002AE94 mov [ecx+0x2E8], esi
    c.ecx = R32(c.esp + 0x1Cu);  // 0002AE9A mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0002AE9E push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0002AE9F mov ecx, [esp+0x14]
    Push(c, c.edx);  // 0002AEA3 push edx
    c.edx = R32(c.esp + 0x14u);  // 0002AEA4 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0002AEA8 push eax
    Push(c, c.ecx);  // 0002AEA9 push ecx
    Push(c, c.edx);  // 0002AEAA push edx
    c.ecx = c.esi;  // 0002AEAB mov ecx, esi
    W32(c.esi, 0x0u);  // 0002AEAD mov dword ptr [esi], 0x00
    CallAt(c, 0x000BE080, 0x0002AEB8);  // 0002AEB3 call 0x000BE080
    c.eax = c.esi;  // 0002AEB8 mov eax, esi
    c.esi = Pop(c);  // 0002AEBA pop esi
    return Ret(c, 0x18);  // 0002AEBB ret 0x18
}

// PhysContactSet_AddPoint (0002AEC0): a 64-byte point (the argument) appended to a contact set's points (+0x80, count +0x84, at most 2; the third copied to 0 as the game does)
void PhysContactSet_AddPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.edx + 0x84u);  // 0002AEC0 mov ecx, [edx+0x84]
    ua = c.ecx; ub = 0x2u;
    Push(c, c.esi);  // 0002AEC9 push esi
    Push(c, c.edi);  // 0002AECA push edi
    if (int32_t(ua) >= int32_t(ub)) {  // 0002AECB jl 0x0002AEE1
        c.esi = R32(c.esp + 0xCu);  // 0002AECD mov esi, [esp+0x0C]
        c.eax = 0u;  // 0002AED1 xor eax, eax
        c.ecx = 0x10u;  // 0002AED3 mov ecx, 0x10
        c.edi = c.eax;  // 0002AED8 mov edi, eax
        x86_rep_movs(c, kernel::g_base, 4);  // 0002AEDA rep movsd
        c.edi = Pop(c);  // 0002AEDC pop edi
        c.esi = Pop(c);  // 0002AEDD pop esi
        return Ret(c, 0x4);  // 0002AEDE ret 0x04
    }
    c.esi = R32(c.edx + 0x80u);  // 0002AEE1 mov esi, [edx+0x80]
    c.eax = c.ecx;  // 0002AEE7 mov eax, ecx
    c.eax = c.eax << 6u;  // 0002AEE9 shl eax, 0x06
    c.eax = c.eax + c.esi;  // 0002AEEC add eax, esi
    c.esi = R32(c.esp + 0xCu);  // 0002AEEE mov esi, [esp+0x0C]
    c.ecx = c.ecx + 1u;  // 0002AEF2 inc ecx
    W32(c.edx + 0x84u, c.ecx);  // 0002AEF3 mov [edx+0x84], ecx
    c.ecx = 0x10u;  // 0002AEF9 mov ecx, 0x10
    c.edi = c.eax;  // 0002AEFE mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0002AF00 rep movsd
    c.edi = Pop(c);  // 0002AF02 pop edi
    c.esi = Pop(c);  // 0002AF03 pop esi
    return Ret(c, 0x4);  // 0002AF04 ret 0x04
}

// RagdollSlotPool50_Reset (0002B3A0): ten slots (+0x320) pointed at the 0x50-byte blocks from +0x370 and numbered 1 to 10 (+0x348), the used count (+0x374) cleared
void RagdollSlotPool50_Reset(X86Context& c) {
    c.eax = 0u;  // 0002B3A0 xor eax, eax
    W32(c.ecx + 0x348u, c.eax);  // 0002B3A2 mov [ecx+0x348], eax
    c.edx = R32(c.ecx + 0x370u);  // 0002B3A8 mov edx, [ecx+0x370]
    W32(c.ecx + 0x320u, c.edx);  // 0002B3AE mov [ecx+0x320], edx
    W32(c.ecx + 0x34Cu, 0x1u);  // 0002B3B4 mov dword ptr [ecx+0x34C], 0x01
    c.edx = R32(c.ecx + 0x370u);  // 0002B3BE mov edx, [ecx+0x370]
    c.edx = c.edx + 0x50u;  // 0002B3C4 add edx, 0x50
    W32(c.ecx + 0x324u, c.edx);  // 0002B3C7 mov [ecx+0x324], edx
    W32(c.ecx + 0x350u, 0x2u);  // 0002B3CD mov dword ptr [ecx+0x350], 0x02
    c.edx = R32(c.ecx + 0x370u);  // 0002B3D7 mov edx, [ecx+0x370]
    c.edx = c.edx + 0xA0u;  // 0002B3DD add edx, 0xA0
    W32(c.ecx + 0x328u, c.edx);  // 0002B3E3 mov [ecx+0x328], edx
    W32(c.ecx + 0x354u, 0x3u);  // 0002B3E9 mov dword ptr [ecx+0x354], 0x03
    c.edx = R32(c.ecx + 0x370u);  // 0002B3F3 mov edx, [ecx+0x370]
    c.edx = c.edx + 0xF0u;  // 0002B3F9 add edx, 0xF0
    W32(c.ecx + 0x32Cu, c.edx);  // 0002B3FF mov [ecx+0x32C], edx
    W32(c.ecx + 0x358u, 0x4u);  // 0002B405 mov dword ptr [ecx+0x358], 0x04
    c.edx = R32(c.ecx + 0x370u);  // 0002B40F mov edx, [ecx+0x370]
    c.edx = c.edx + 0x140u;  // 0002B415 add edx, 0x140
    W32(c.ecx + 0x330u, c.edx);  // 0002B41B mov [ecx+0x330], edx
    W32(c.ecx + 0x35Cu, 0x5u);  // 0002B421 mov dword ptr [ecx+0x35C], 0x05
    c.edx = R32(c.ecx + 0x370u);  // 0002B42B mov edx, [ecx+0x370]
    c.edx = c.edx + 0x190u;  // 0002B431 add edx, 0x190
    W32(c.ecx + 0x334u, c.edx);  // 0002B437 mov [ecx+0x334], edx
    W32(c.ecx + 0x360u, 0x6u);  // 0002B43D mov dword ptr [ecx+0x360], 0x06
    c.edx = R32(c.ecx + 0x370u);  // 0002B447 mov edx, [ecx+0x370]
    c.edx = c.edx + 0x1E0u;  // 0002B44D add edx, 0x1E0
    W32(c.ecx + 0x338u, c.edx);  // 0002B453 mov [ecx+0x338], edx
    W32(c.ecx + 0x364u, 0x7u);  // 0002B459 mov dword ptr [ecx+0x364], 0x07
    c.edx = R32(c.ecx + 0x370u);  // 0002B463 mov edx, [ecx+0x370]
    c.edx = c.edx + 0x230u;  // 0002B469 add edx, 0x230
    W32(c.ecx + 0x33Cu, c.edx);  // 0002B46F mov [ecx+0x33C], edx
    W32(c.ecx + 0x368u, 0x8u);  // 0002B475 mov dword ptr [ecx+0x368], 0x08
    c.edx = R32(c.ecx + 0x370u);  // 0002B47F mov edx, [ecx+0x370]
    c.edx = c.edx + 0x280u;  // 0002B485 add edx, 0x280
    W32(c.ecx + 0x340u, c.edx);  // 0002B48B mov [ecx+0x340], edx
    W32(c.ecx + 0x36Cu, 0x9u);  // 0002B491 mov dword ptr [ecx+0x36C], 0x09
    c.edx = R32(c.ecx + 0x370u);  // 0002B49B mov edx, [ecx+0x370]
    c.edx = c.edx + 0x2D0u;  // 0002B4A1 add edx, 0x2D0
    W32(c.ecx + 0x344u, c.edx);  // 0002B4A7 mov [ecx+0x344], edx
    W32(c.ecx + 0x374u, c.eax);  // 0002B4AD mov [ecx+0x374], eax
    return Ret(c);  // 0002B4B3 ret
}

// RagdollCapsulePairPool_Reset (0002B500): seven slots (+0x38) pointed at the 8-byte blocks from +0x70 and numbered (+0x54), the used count (+0x74) cleared
void RagdollCapsulePairPool_Reset(X86Context& c) {
    c.ecx = 0u;  // 0002B500 xor ecx, ecx
    W32(c.eax + 0x54u, c.ecx);  // 0002B502 mov [eax+0x54], ecx
    c.edx = R32(c.eax + 0x70u);  // 0002B505 mov edx, [eax+0x70]
    W32(c.eax + 0x38u, c.edx);  // 0002B508 mov [eax+0x38], edx
    W32(c.eax + 0x58u, 0x1u);  // 0002B50B mov dword ptr [eax+0x58], 0x01
    c.edx = R32(c.eax + 0x70u);  // 0002B512 mov edx, [eax+0x70]
    c.edx = c.edx + 0x8u;  // 0002B515 add edx, 0x08
    W32(c.eax + 0x3Cu, c.edx);  // 0002B518 mov [eax+0x3C], edx
    W32(c.eax + 0x5Cu, 0x2u);  // 0002B51B mov dword ptr [eax+0x5C], 0x02
    c.edx = R32(c.eax + 0x70u);  // 0002B522 mov edx, [eax+0x70]
    c.edx = c.edx + 0x10u;  // 0002B525 add edx, 0x10
    W32(c.eax + 0x40u, c.edx);  // 0002B528 mov [eax+0x40], edx
    W32(c.eax + 0x60u, 0x3u);  // 0002B52B mov dword ptr [eax+0x60], 0x03
    c.edx = R32(c.eax + 0x70u);  // 0002B532 mov edx, [eax+0x70]
    c.edx = c.edx + 0x18u;  // 0002B535 add edx, 0x18
    W32(c.eax + 0x44u, c.edx);  // 0002B538 mov [eax+0x44], edx
    W32(c.eax + 0x64u, 0x4u);  // 0002B53B mov dword ptr [eax+0x64], 0x04
    c.edx = R32(c.eax + 0x70u);  // 0002B542 mov edx, [eax+0x70]
    c.edx = c.edx + 0x20u;  // 0002B545 add edx, 0x20
    W32(c.eax + 0x48u, c.edx);  // 0002B548 mov [eax+0x48], edx
    W32(c.eax + 0x68u, 0x5u);  // 0002B54B mov dword ptr [eax+0x68], 0x05
    c.edx = R32(c.eax + 0x70u);  // 0002B552 mov edx, [eax+0x70]
    c.edx = c.edx + 0x28u;  // 0002B555 add edx, 0x28
    W32(c.eax + 0x4Cu, c.edx);  // 0002B558 mov [eax+0x4C], edx
    W32(c.eax + 0x6Cu, 0x6u);  // 0002B55B mov dword ptr [eax+0x6C], 0x06
    c.edx = R32(c.eax + 0x70u);  // 0002B562 mov edx, [eax+0x70]
    c.edx = c.edx + 0x30u;  // 0002B565 add edx, 0x30
    W32(c.eax + 0x50u, c.edx);  // 0002B568 mov [eax+0x50], edx
    W32(c.eax + 0x74u, c.ecx);  // 0002B56B mov [eax+0x74], ecx
    return Ret(c);  // 0002B56E ret
}

// PhysSphere_Support (000ACD00): a sphere's support point: its centre (+0x10) plus the direction argument scaled by the radius (+0x1C) over its length
void PhysSphere_Support(X86Context& c) {
    Push(c, c.ebp);  // 000ACD00 push ebp
    c.ebp = c.esp;  // 000ACD01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000ACD03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000ACD06 sub esp, 0x20
    c.eax = R32(c.ebp + 0xCu);  // 000ACD09 mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000ACD0C movaps xmm1, [eax]
    c.xmm[0] = c.xmm[1];  // 000ACD0F movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000ACD12 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000ACD15 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000ACD18 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000ACD1B shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000ACD1F shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000ACD23 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000ACD27 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ACD2B movaps [esp+0x10], xmm0
    x87_push(c, double(F(c.esp + 0x10u)));  // 000ACD30 fld [esp+0x10]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000ACD34 fsqrt
    c.ecx = c.ecx + 0x10u;  // 000ACD36 add ecx, 0x10
    { uint32_t ea = (uint32_t)(c.ecx + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 000ACD39 fdivr [ecx+0x0C]
    c.edx = R32(c.ecx);  // 000ACD3C mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000ACD3E mov eax, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 000ACD41 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 000ACD45 mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 000ACD48 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 000ACD4C mov eax, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000ACD4F mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000ACD53 mov eax, [ebp+0x08]
    W32(c.esp + 0x18u, c.edx);  // 000ACD56 mov [esp+0x18], edx
    FstpF(c, c.esp + 0xCu);  // 000ACD5A fstp [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000ACD5E movss xmm0, dword ptr [esp+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000ACD64 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000ACD68 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ACD6B movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000ACD70 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ACD73 movaps [eax], xmm0
    c.esp = c.ebp;  // 000ACD76 mov esp, ebp
    c.ebp = Pop(c);  // 000ACD78 pop ebp
    return Ret(c, 0x8);  // 000ACD79 ret 0x08
}

// PhysBox_Support (000ACD80): a box's support point in a direction
void PhysBox_Support(X86Context& c) {
    Push(c, c.ebp);  // 000ACD80 push ebp
    c.ebp = c.esp;  // 000ACD81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000ACD83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000ACD86 sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 000ACD89 mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000ACD8C movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(0x7CC4D0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ACD8F movaps xmm0, [0x007CC4D0]
    { uint32_t ea = (uint32_t)(0x7CC470u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000ACD96 movaps xmm2, [0x007CC470]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 2); }  // 000ACD9D cmpps xmm0, xmm1, 0x02
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000ACDA1 movaps xmm1, [ecx+0x20]
    c.ecx = c.ecx + 0x10u;  // 000ACDA5 add ecx, 0x10
    c.edx = R32(c.ecx);  // 000ACDA8 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000ACDAA mov eax, [ecx+0x04]
    W32(c.esp, c.edx);  // 000ACDAD mov [esp], edx
    c.edx = R32(c.ecx + 0x8u);  // 000ACDB0 mov edx, [ecx+0x08]
    W32(c.esp + 0x4u, c.eax);  // 000ACDB3 mov [esp+0x04], eax
    c.eax = R32(c.ecx + 0xCu);  // 000ACDB7 mov eax, [ecx+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 000ACDBA xorps xmm2, xmm1
    c.xmm[3] = c.xmm[0];  // 000ACDBD movaps xmm3, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a & b; } }  // 000ACDC0 andps xmm1, xmm0
    W32(c.esp + 0xCu, c.eax);  // 000ACDC3 mov [esp+0x0C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000ACDC7 mov eax, [ebp+0x08]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000ACDCA andnps xmm3, xmm2
    W32(c.esp + 0x8u, c.edx);  // 000ACDCD mov [esp+0x08], edx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ACDD1 movaps xmm0, [esp]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a | b; } }  // 000ACDD5 orps xmm1, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000ACDD8 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ACDDB movups [eax], xmm0
    c.esp = c.ebp;  // 000ACDDE mov esp, ebp
    c.ebp = Pop(c);  // 000ACDE0 pop ebp
    return Ret(c, 0x8);  // 000ACDE1 ret 0x08
}

// PhysRagdoll_UpdateLaunchToTarget (000B31F0): while a ragdoll's launch counter (+0x4A0) runs, its bodies pushed toward the target (+0x490, PhysBodies_LaunchTowardTarget), the counter cleared once close (below 0x7CD0A4)
void PhysRagdoll_UpdateLaunchToTarget(X86Context& c) {
    Push(c, c.ecx);  // 000B31F0 push ecx
    Push(c, c.esi);  // 000B31F1 push esi
    c.esi = c.ecx;  // 000B31F2 mov esi, ecx
    c.eax = R32(c.esi + 0x4A0u);  // 000B31F4 mov eax, [esi+0x4A0]
    if (c.eax == 0) goto loc_000B323A;  // 000B31FC jz 0x000B323A
    c.edx = R32(c.esi + 0x2Cu);  // 000B31FE mov edx, [esi+0x2C]
    c.eax = c.eax - 1u;  // 000B3201 dec eax
    W32(c.esi + 0x4A0u, c.eax);  // 000B3202 mov [esi+0x4A0], eax
    c.eax = c.esp + 0x4u;  // 000B3208 lea eax, [esp+0x04]
    Push(c, c.eax);  // 000B320C push eax
    c.eax = R32(c.esi + 0x28u);  // 000B320D mov eax, [esi+0x28]
    c.ecx = c.esi + 0x490u;  // 000B3210 lea ecx, [esi+0x490]
    Push(c, c.ecx);  // 000B3216 push ecx
    Push(c, c.edx);  // 000B3217 push edx
    Push(c, c.eax);  // 000B3218 push eax
    CallAt(c, 0x000BAD60, 0x000B321E);  // 000B3219 call 0x000BAD60
    LoadSS(c, 0, R32(0x7CD0A4u));  // 000B321E movss xmm0, dword ptr [0x007CD0A4]
    c.esp = c.esp + 0x10u;  // 000B3226 add esp, 0x10
    if (!(c.xmm[0].f[0] > F(c.esp + 0x4u))) goto loc_000B323A;  // 000B322E jbe 0x000B323A
    W32(c.esi + 0x4A0u, 0x0u);  // 000B3230 mov dword ptr [esi+0x4A0], 0x00
loc_000B323A:
    c.esi = Pop(c);  // 000B323A pop esi
    c.ecx = Pop(c);  // 000B323B pop ecx
    return Ret(c);  // 000B323C ret
}

// PhysRagdoll_GetCenterOfMass (000B3240): the centre of mass of a ragdoll's bodies (PhysBodies_GetCenterOfMass)
void PhysRagdoll_GetCenterOfMass(X86Context& c) {
    Push(c, c.ebp);  // 000B3240 push ebp
    c.ebp = c.esp;  // 000B3241 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B3243 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000B3246 sub esp, 0x20
    c.eax = R32(c.ebp + 0x10u);  // 000B3249 mov eax, [ebp+0x10]
    Push(c, c.eax);  // 000B324C push eax
    c.edx = c.esp + 0x14u;  // 000B324D lea edx, [esp+0x14]
    Push(c, c.edx);  // 000B3251 push edx
    c.edx = R32(c.ecx + 0x2Cu);  // 000B3252 mov edx, [ecx+0x2C]
    c.eax = c.esp + 0x8u;  // 000B3255 lea eax, [esp+0x08]
    Push(c, c.eax);  // 000B3259 push eax
    c.eax = R32(c.ecx + 0x28u);  // 000B325A mov eax, [ecx+0x28]
    Push(c, c.edx);  // 000B325D push edx
    Push(c, c.eax);  // 000B325E push eax
    CallAt(c, 0x000BAB40, 0x000B3264);  // 000B325F call 0x000BAB40
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B3264 movaps xmm0, [esp+0x14]
    c.edx = R32(c.ebp + 0x8u);  // 000B3269 mov edx, [ebp+0x08]
    c.ecx = c.esp + 0x14u;  // 000B326C lea ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B3270 movups [ecx], xmm0
    c.eax = R32(c.esp + 0x14u);  // 000B3273 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 000B3277 mov ecx, [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B327B movaps xmm0, [esp+0x24]
    W32(c.edx, c.eax);  // 000B3280 mov [edx], eax
    c.eax = R32(c.esp + 0x1Cu);  // 000B3282 mov eax, [esp+0x1C]
    W32(c.edx + 0x4u, c.ecx);  // 000B3286 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 000B3289 mov [edx+0x08], eax
    c.edx = R32(c.ebp + 0xCu);  // 000B328C mov edx, [ebp+0x0C]
    c.ecx = c.esp + 0x14u;  // 000B328F lea ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B3293 movups [ecx], xmm0
    c.eax = R32(c.esp + 0x14u);  // 000B3296 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 000B329A mov ecx, [esp+0x18]
    W32(c.edx, c.eax);  // 000B329E mov [edx], eax
    c.eax = R32(c.esp + 0x1Cu);  // 000B32A0 mov eax, [esp+0x1C]
    W32(c.edx + 0x4u, c.ecx);  // 000B32A4 mov [edx+0x04], ecx
    c.esp = c.esp + 0x14u;  // 000B32A7 add esp, 0x14
    W32(c.edx + 0x8u, c.eax);  // 000B32AA mov [edx+0x08], eax
    c.esp = c.ebp;  // 000B32AD mov esp, ebp
    c.ebp = Pop(c);  // 000B32AF pop ebp
    return Ret(c, 0xC);  // 000B32B0 ret 0x0C
}

// PhysRagdoll_AddBodyForceAtPoint (000B3300): when the indexed body is set, the launch state reset and a force added at a point to it (PhysBody_AddForceAtPoint)
void PhysRagdoll_AddBodyForceAtPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 000B3300 mov edx, [esp+0x04]
    c.eax = R32(c.ecx + 0x28u);  // 000B3304 mov eax, [ecx+0x28]
    c.eax = c.eax + c.edx * 4;  // 000B3307 lea eax, [eax+edx*4]
    Push(c, c.esi);  // 000B330A push esi
    c.esi = R32(c.eax);  // 000B330B mov esi, [eax]
    c.edx = 0u;  // 000B330D xor edx, edx
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 000B3311 pop esi
    if (ua != ub) {  // 000B3312 jz 0x000B3359
        c.xmm[0] = X86Xmm{};  // 000B3314 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB9Cu));  // 000B3317 movss xmm1, dword ptr [0x0083EB9C]
        W8(c.ecx + 0x470u, uint8_t((c.edx & 0xFF)));  // 000B331F mov byte ptr [ecx+0x470], dl
        W8(c.ecx + 0x478u, uint8_t((c.edx & 0xFF)));  // 000B3325 mov byte ptr [ecx+0x478], dl
        c.edx = R32(c.esp + 0x8u);  // 000B332B mov edx, [esp+0x08]
        W32(c.ecx + 0x474u, c.xmm[0].u[0]);  // 000B332F movss [ecx+0x474], xmm0
        W32(c.ecx + 0x480u, c.xmm[1].u[0]);  // 000B3337 movss [ecx+0x480], xmm1
        W32(c.ecx + 0x484u, c.xmm[0].u[0]);  // 000B333F movss [ecx+0x484], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 000B3347 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 000B334B push ecx
        c.ecx = R32(c.esp + 0x10u);  // 000B334C mov ecx, [esp+0x10]
        Push(c, c.edx);  // 000B3350 push edx
        Push(c, c.ecx);  // 000B3351 push ecx
        c.ecx = R32(c.eax);  // 000B3352 mov ecx, [eax]
        CallAt(c, 0x000BBD30, 0x000B3359);  // 000B3354 call 0x000BBD30
    }
    return Ret(c, 0x10);  // 000B3359 ret 0x10
}

// PhysRagdoll_DestroyObjects (000B3640): each of a ragdoll's objects (+0xB8, count +0xBC) destroyed (PhysWorld_DestroyObject1c0), the counts (+0xBC, +0xEC) cleared
void PhysRagdoll_DestroyObjects(X86Context& c) {
    Push(c, c.ebx);  // 000B3640 push ebx
    Push(c, c.esi);  // 000B3641 push esi
    Push(c, c.edi);  // 000B3642 push edi
    c.edi = c.ecx;  // 000B3643 mov edi, ecx
    c.esi = R32(c.edi + 0xB8u);  // 000B3645 mov esi, [edi+0xB8]
    c.eax = R32(c.edi + 0xBCu);  // 000B364B mov eax, [edi+0xBC]
    c.ecx = c.esi;  // 000B3651 mov ecx, esi
    c.ebx = c.ecx + c.eax * 4;  // 000B3653 lea ebx, [ecx+eax*4]
    if (c.ebx == c.esi) goto loc_000B3676;  // 000B3658 jz 0x000B3676
    c.ebx = c.ebx;  // 000B365A lea ebx, [ebx]
loc_000B3660:
    c.eax = R32(c.esi);  // 000B3660 mov eax, [esi]
    if (c.eax != 0) {  // 000B3664 jz 0x000B366F
        Push(c, c.eax);  // 000B3666 push eax
        CallAt(c, 0x000B5710, 0x000B366C);  // 000B3667 call 0x000B5710
        c.esp = c.esp + 0x4u;  // 000B366C add esp, 0x04
    }
    c.esi = c.esi + 0x4u;  // 000B366F add esi, 0x04
    if (c.esi != c.ebx) goto loc_000B3660;  // 000B3674 jnz 0x000B3660
loc_000B3676:
    W32(c.edi + 0xBCu, 0x0u);  // 000B3676 mov dword ptr [edi+0xBC], 0x00
    W32(c.edi + 0xECu, 0x0u);  // 000B3680 mov dword ptr [edi+0xEC], 0x00
    c.edi = Pop(c);  // 000B368A pop edi
    c.esi = Pop(c);  // 000B368B pop esi
    c.ebx = Pop(c);  // 000B368C pop ebx
    return Ret(c);  // 000B368D ret
}

// PhysRagdoll_WriteBodiesToPose (000B3690): each attached bone (+0x410, count +0x464) whose body is set written to the pose through the callback 0x90A850
void PhysRagdoll_WriteBodiesToPose(X86Context& c) {
    Push(c, c.ebx);  // 000B3690 push ebx
    Push(c, c.esi);  // 000B3691 push esi
    Push(c, c.edi);  // 000B3692 push edi
    c.edi = c.ecx;  // 000B3693 mov edi, ecx
    c.eax = R32(c.edi + 0x464u);  // 000B3695 mov eax, [edi+0x464]
    c.esi = c.edi + 0x410u;  // 000B369B lea esi, [edi+0x410]
    c.ebx = c.edi + c.eax * 4 + 0x410u;  // 000B36A1 lea ebx, [edi+eax*4+0x410]
    if (c.ebx == c.esi) goto loc_000B36D5;  // 000B36AA jz 0x000B36D5
    c.esp = c.esp;  // 000B36AC lea esp, [esp]
loc_000B36B0:
    c.eax = R32(c.esi);  // 000B36B0 mov eax, [esi]
    c.ecx = R32(c.eax + 0x44u);  // 000B36B2 mov ecx, [eax+0x44]
    c.edx = R32(c.edi + 0x28u);  // 000B36B5 mov edx, [edi+0x28]
    c.ecx = R32(c.edx + c.ecx * 4);  // 000B36B8 mov ecx, [edx+ecx*4]
    if (c.ecx != 0) {  // 000B36BD jz 0x000B36CE
        Push(c, c.eax);  // 000B36BF push eax
        c.eax = R32(c.eax + 0x40u);  // 000B36C0 mov eax, [eax+0x40]
        Push(c, c.ecx);  // 000B36C3 push ecx
        Push(c, c.eax);  // 000B36C4 push eax
        CallAt(c, R32(0x90A850u), 0x000B36CB);  // 000B36C5 call [0x0090A850]
        c.esp = c.esp + 0xCu;  // 000B36CB add esp, 0x0C
    }
    c.esi = c.esi + 0x4u;  // 000B36CE add esi, 0x04
    if (c.esi != c.ebx) goto loc_000B36B0;  // 000B36D3 jnz 0x000B36B0
loc_000B36D5:
    c.edi = Pop(c);  // 000B36D5 pop edi
    c.esi = Pop(c);  // 000B36D6 pop esi
    c.ebx = Pop(c);  // 000B36D7 pop ebx
    return Ret(c);  // 000B36D8 ret
}

// PhysRagdoll_PoseToBodies (000B36E0): each attached bone whose body is set read from the pose through the callback 0x90A854
void PhysRagdoll_PoseToBodies(X86Context& c) {
    Push(c, c.ebx);  // 000B36E0 push ebx
    Push(c, c.esi);  // 000B36E1 push esi
    Push(c, c.edi);  // 000B36E2 push edi
    c.edi = c.ecx;  // 000B36E3 mov edi, ecx
    c.eax = R32(c.edi + 0x464u);  // 000B36E5 mov eax, [edi+0x464]
    c.esi = c.edi + 0x410u;  // 000B36EB lea esi, [edi+0x410]
    c.ebx = c.edi + c.eax * 4 + 0x410u;  // 000B36F1 lea ebx, [edi+eax*4+0x410]
    if (c.ebx == c.esi) goto loc_000B3725;  // 000B36FA jz 0x000B3725
    c.esp = c.esp;  // 000B36FC lea esp, [esp]
loc_000B3700:
    c.eax = R32(c.esi);  // 000B3700 mov eax, [esi]
    c.ecx = R32(c.eax + 0x44u);  // 000B3702 mov ecx, [eax+0x44]
    c.edx = R32(c.edi + 0x28u);  // 000B3705 mov edx, [edi+0x28]
    c.ecx = R32(c.edx + c.ecx * 4);  // 000B3708 mov ecx, [edx+ecx*4]
    if (c.ecx != 0) {  // 000B370D jz 0x000B371E
        Push(c, c.eax);  // 000B370F push eax
        c.eax = R32(c.eax + 0x40u);  // 000B3710 mov eax, [eax+0x40]
        Push(c, c.ecx);  // 000B3713 push ecx
        Push(c, c.eax);  // 000B3714 push eax
        CallAt(c, R32(0x90A854u), 0x000B371B);  // 000B3715 call [0x0090A854]
        c.esp = c.esp + 0xCu;  // 000B371B add esp, 0x0C
    }
    c.esi = c.esi + 0x4u;  // 000B371E add esi, 0x04
    if (c.esi != c.ebx) goto loc_000B3700;  // 000B3723 jnz 0x000B3700
loc_000B3725:
    c.edi = Pop(c);  // 000B3725 pop edi
    c.esi = Pop(c);  // 000B3726 pop esi
    c.ebx = Pop(c);  // 000B3727 pop ebx
    return Ret(c);  // 000B3728 ret
}

// PhysRagdoll_AddBodyForce (000B38D0): when the indexed body is set, the launch state reset and a force added to it
void PhysRagdoll_AddBodyForce(X86Context& c) {
    Push(c, c.ebp);  // 000B38D0 push ebp
    c.ebp = c.esp;  // 000B38D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B38D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 000B38D6 sub esp, 0x1C
    c.edx = R32(c.ebp + 0x8u);  // 000B38D9 mov edx, [ebp+0x08]
    c.eax = R32(c.ecx + 0x28u);  // 000B38DC mov eax, [ecx+0x28]
    c.eax = c.eax + c.edx * 4;  // 000B38DF lea eax, [eax+edx*4]
    Push(c, c.esi);  // 000B38E2 push esi
    c.esi = R32(c.eax);  // 000B38E3 mov esi, [eax]
    c.edx = 0u;  // 000B38E5 xor edx, edx
    if (c.esi != c.edx) {  // 000B38E9 jz 0x000B394F
        c.xmm[0] = X86Xmm{};  // 000B38EB xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB9Cu));  // 000B38EE movss xmm1, dword ptr [0x0083EB9C]
        W32(c.ecx + 0x480u, c.xmm[1].u[0]);  // 000B38F6 movss [ecx+0x480], xmm1
        W8(c.ecx + 0x470u, uint8_t((c.edx & 0xFF)));  // 000B38FE mov byte ptr [ecx+0x470], dl
        W8(c.ecx + 0x478u, uint8_t((c.edx & 0xFF)));  // 000B3904 mov byte ptr [ecx+0x478], dl
        W32(c.ecx + 0x474u, c.xmm[0].u[0]);  // 000B390A movss [ecx+0x474], xmm0
        W32(c.ecx + 0x484u, c.xmm[0].u[0]);  // 000B3912 movss [ecx+0x484], xmm0
        c.eax = R32(c.eax);  // 000B391A mov eax, [eax]
        c.ecx = R32(c.ebp + 0xCu);  // 000B391C mov ecx, [ebp+0x0C]
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B391F movups xmm0, [ecx]
        c.eax = c.eax + 0x110u;  // 000B3922 add eax, 0x110
        c.edx = c.eax;  // 000B3927 mov edx, eax
        c.ecx = R32(c.edx);  // 000B3929 mov ecx, [edx]
        W32(c.esp + 0x10u, c.ecx);  // 000B392B mov [esp+0x10], ecx
        c.ecx = R32(c.edx + 0x4u);  // 000B392F mov ecx, [edx+0x04]
        W32(c.esp + 0x14u, c.ecx);  // 000B3932 mov [esp+0x14], ecx
        c.ecx = R32(c.edx + 0x8u);  // 000B3936 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000B3939 mov edx, [edx+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 000B393C mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 000B3940 mov [esp+0x1C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B3944 movaps xmm1, [esp+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B3949 addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B394C movaps [eax], xmm1
    }
    c.esi = Pop(c);  // 000B394F pop esi
    c.esp = c.ebp;  // 000B3950 mov esp, ebp
    c.ebp = Pop(c);  // 000B3952 pop ebp
    return Ret(c, 0x8);  // 000B3953 ret 0x08
}

// PhysRagdoll_AddAttachedObject (000B3F90): the argument added to the ragdoll's object list (+0xB8, count +0xBC, at most 10) unless it is there already
void PhysRagdoll_AddAttachedObject(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 000B3F90 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000B3F91 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 000B3F95 push esi
    c.esi = R32(c.ecx + 0xBCu);  // 000B3F96 mov esi, [ecx+0xBC]
    c.eax = 0u;  // 000B3F9C xor eax, eax
    ua = c.esi;
    Push(c, c.edi);  // 000B3FA0 push edi
    if (int32_t(ua) <= 0) goto loc_000B3FC5;  // 000B3FA1 jle 0x000B3FC5
    c.edi = R32(c.ecx + 0xB8u);  // 000B3FA3 mov edi, [ecx+0xB8]
    c.edx = c.edi;  // 000B3FA9 mov edx, edi
    goto loc_000B3FB0;  // 000B3FAB jmp 0x000B3FB0
loc_000B3FB0:
    if (R32(c.edx) != c.ebx) {  // 000B3FB2 jz 0x000B3FBE
        c.eax = c.eax + 1u;  // 000B3FB4 inc eax
        c.edx = c.edx + 0x4u;  // 000B3FB5 add edx, 0x04
        if (int32_t(c.eax) < int32_t(c.esi)) goto loc_000B3FB0;  // 000B3FBA jl 0x000B3FB0
        goto loc_000B3FC5;  // 000B3FBC jmp 0x000B3FC5
    }
    c.eax = c.edi + c.eax * 4;  // 000B3FBE lea eax, [edi+eax*4]
    if (c.eax != 0) goto loc_000B3FEC;  // 000B3FC3 jnz 0x000B3FEC
loc_000B3FC5:
    c.eax = R32(c.ecx + 0xBCu);  // 000B3FC5 mov eax, [ecx+0xBC]
    if (int32_t(c.eax) >= int32_t(0xAu)) {  // 000B3FCE jl 0x000B3FDA
        c.edi = Pop(c);  // 000B3FD0 pop edi
        c.esi = Pop(c);  // 000B3FD1 pop esi
        c.edx = 0u;  // 000B3FD2 xor edx, edx
        W32(c.edx, c.ebx);  // 000B3FD4 mov [edx], ebx
        c.ebx = Pop(c);  // 000B3FD6 pop ebx
        return Ret(c, 0x4);  // 000B3FD7 ret 0x04
    }
    c.edx = R32(c.ecx + 0xB8u);  // 000B3FDA mov edx, [ecx+0xB8]
    c.edx = c.edx + c.eax * 4;  // 000B3FE0 lea edx, [edx+eax*4]
    c.eax = c.eax + 1u;  // 000B3FE3 inc eax
    W32(c.ecx + 0xBCu, c.eax);  // 000B3FE4 mov [ecx+0xBC], eax
    W32(c.edx, c.ebx);  // 000B3FEA mov [edx], ebx
loc_000B3FEC:
    c.edi = Pop(c);  // 000B3FEC pop edi
    c.esi = Pop(c);  // 000B3FED pop esi
    c.ebx = Pop(c);  // 000B3FEE pop ebx
    return Ret(c, 0x4);  // 000B3FEF ret 0x04
}

// PhysWorld_AllocConstraint (000B4860): the next 0x60 constraint of the world's pool (+0x254, count +0x260 of +0x25C), its links set to -1 and its two bodies from the arguments
void PhysWorld_AllocConstraint(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x90A87Cu);  // 000B4860 mov eax, [0x0090A87C]
    c.edx = R32(c.eax + 0x260u);  // 000B4865 mov edx, [eax+0x260]
    if (int32_t(c.edx) >= int32_t(R32(c.eax + 0x25Cu))) {  // 000B4871 jl 0x000B4883
        c.edx = R32(c.esp + 0x4u);  // 000B4873 mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 000B4877 mov ecx, [esp+0x08]
        c.eax = 0u;  // 000B487B xor eax, eax
        W32(c.eax, c.edx);  // 000B487D mov [eax], edx
        W32(c.eax + 0x4u, c.ecx);  // 000B487F mov [eax+0x04], ecx
        return Ret(c);  // 000B4882 ret
    }
    c.ecx = R32(c.eax + 0x254u);  // 000B4883 mov ecx, [eax+0x254]
    c.ecx = R32(c.ecx + c.edx * 4);  // 000B4889 mov ecx, [ecx+edx*4]
    c.edx = c.edx + 1u;  // 000B488C inc edx
    ua = c.ecx;
    W32(c.eax + 0x260u, c.edx);  // 000B488F mov [eax+0x260], edx
    if (ua != 0) {  // 000B4895 jz 0x000B48B0
        c.eax = c.ecx + 0x48u;  // 000B4897 lea eax, [ecx+0x48]
        W32(c.eax, 0xFFFFFFFFu);  // 000B489A mov dword ptr [eax], 0xFFFFFFFF
        c.eax = c.eax + 0x8u;  // 000B48A0 add eax, 0x08
        W32(c.eax, 0xFFFFFFFFu);  // 000B48A3 mov dword ptr [eax], 0xFFFFFFFF
        W32(c.eax + 0x8u, 0xFFFFFFFFu);  // 000B48A9 mov dword ptr [eax+0x08], 0xFFFFFFFF
    }
    c.edx = R32(c.esp + 0x4u);  // 000B48B0 mov edx, [esp+0x04]
    c.eax = c.ecx;  // 000B48B4 mov eax, ecx
    c.ecx = R32(c.esp + 0x8u);  // 000B48B6 mov ecx, [esp+0x08]
    W32(c.eax, c.edx);  // 000B48BA mov [eax], edx
    W32(c.eax + 0x4u, c.ecx);  // 000B48BC mov [eax+0x04], ecx
    return Ret(c);  // 000B48BF ret
}

// PhysWorld_AllocConstraint1B0 (000B4B40): the next 0x1B0 constraint of the world's pool (+0x27C, count +0x288 of +0x284), initialised (PhysConstraint1B0_Init) with its two bodies from the arguments
void PhysWorld_AllocConstraint1B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x90A87Cu);  // 000B4B40 mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x288u);  // 000B4B45 mov ecx, [eax+0x288]
    if (int32_t(c.ecx) >= int32_t(R32(c.eax + 0x284u))) {  // 000B4B51 jl 0x000B4B63
        c.ecx = R32(c.esp + 0x4u);  // 000B4B53 mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 000B4B57 mov edx, [esp+0x08]
        c.eax = 0u;  // 000B4B5B xor eax, eax
        W32(c.eax, c.ecx);  // 000B4B5D mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 000B4B5F mov [eax+0x04], edx
        return Ret(c);  // 000B4B62 ret
    }
    c.edx = R32(c.eax + 0x27Cu);  // 000B4B63 mov edx, [eax+0x27C]
    Push(c, c.esi);  // 000B4B69 push esi
    c.esi = R32(c.edx + c.ecx * 4);  // 000B4B6A mov esi, [edx+ecx*4]
    c.ecx = c.ecx + 1u;  // 000B4B6D inc ecx
    ua = c.esi;
    W32(c.eax + 0x288u, c.ecx);  // 000B4B70 mov [eax+0x288], ecx
    if (ua != 0) {  // 000B4B76 jz 0x000B4B7F
        c.ecx = c.esi;  // 000B4B78 mov ecx, esi
        CallAt(c, 0x000B5AA0, 0x000B4B7F);  // 000B4B7A call 0x000B5AA0
    }
    c.ecx = R32(c.esp + 0x8u);  // 000B4B7F mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 000B4B83 mov edx, [esp+0x0C]
    c.eax = c.esi;  // 000B4B87 mov eax, esi
    c.esi = Pop(c);  // 000B4B89 pop esi
    W32(c.eax, c.ecx);  // 000B4B8A mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 000B4B8C mov [eax+0x04], edx
    return Ret(c);  // 000B4B8F ret
}

// PhysConstraintPoolD0_Reset (000B59C0): a pool of 0xD0-byte constraints made all free (index table +8, pointer table +4, blocks +0, used count +0x10 cleared)
void PhysConstraintPoolD0_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B59C0 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B59C3 xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_000B59F0;  // 000B59C7 jle 0x000B59F0
    Push(c, c.ebx);  // 000B59C9 push ebx
    c.edx = 0u;  // 000B59CA xor edx, edx
    Push(c, c.edi);  // 000B59CC push edi
    c.ecx = c.ecx;  // 000B59CD lea ecx, [ecx]
loc_000B59D0:
    c.edi = R32(c.ecx + 0x8u);  // 000B59D0 mov edi, [ecx+0x08]
    W32(c.edi + c.eax * 4, c.eax);  // 000B59D3 mov [edi+eax*4], eax
    c.edi = R32(c.ecx);  // 000B59D6 mov edi, [ecx]
    c.ebx = R32(c.ecx + 0x4u);  // 000B59D8 mov ebx, [ecx+0x04]
    c.edi = c.edi + c.edx;  // 000B59DB add edi, edx
    W32(c.ebx + c.eax * 4, c.edi);  // 000B59DD mov [ebx+eax*4], edi
    c.edi = R32(c.ecx + 0xCu);  // 000B59E0 mov edi, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 000B59E3 inc eax
    c.edx = c.edx + 0xD0u;  // 000B59E4 add edx, 0xD0
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_000B59D0;  // 000B59EC jl 0x000B59D0
    c.edi = Pop(c);  // 000B59EE pop edi
    c.ebx = Pop(c);  // 000B59EF pop ebx
loc_000B59F0:
    W32(c.ecx + 0x10u, 0x0u);  // 000B59F0 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B59F7 ret
}

// PhysPairTree_RotateRight (000B5A00): a red-black tree's right rotation about the node argument
void PhysPairTree_RotateRight(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000B5A00 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx);  // 000B5A04 mov edx, [ecx]
    c.eax = R32(c.edx);  // 000B5A06 mov eax, [edx]
    Push(c, c.esi);  // 000B5A08 push esi
    c.esi = R32(c.eax + 0x4u);  // 000B5A09 mov esi, [eax+0x04]
    W32(c.edx, c.esi);  // 000B5A0C mov [edx], esi
    c.edx = R32(c.ecx);  // 000B5A0E mov edx, [ecx]
    c.esi = R32(c.eax + 0x8u);  // 000B5A10 mov esi, [eax+0x08]
    W32(c.eax + 0x4u, c.edx);  // 000B5A13 mov [eax+0x04], edx
    c.esi = 0u - c.esi;  // 000B5A16 neg esi
    c.edx = 0u;  // 000B5A18 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) <= 0) ? 1u : 0u);  // 000B5A1C setle dl
    Push(c, c.edi);  // 000B5A1F push edi
    c.edx = c.edx - 1u;  // 000B5A20 dec edx
    c.esi = c.esi & c.edx;  // 000B5A21 and esi, edx
    c.edx = R32(c.ecx);  // 000B5A23 mov edx, [ecx]
    c.edi = R32(c.edx + 0x8u);  // 000B5A25 mov edi, [edx+0x08]
    c.esi = c.esi + 1u;  // 000B5A28 inc esi
    c.edi = c.edi + c.esi;  // 000B5A29 add edi, esi
    W32(c.edx + 0x8u, c.edi);  // 000B5A2B mov [edx+0x08], edi
    c.edx = R32(c.ecx);  // 000B5A2E mov edx, [ecx]
    c.esi = R32(c.edx + 0x8u);  // 000B5A30 mov esi, [edx+0x08]
    c.edx = 0u;  // 000B5A33 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) <= 0) ? 1u : 0u);  // 000B5A37 setle dl
    c.edi = Pop(c);  // 000B5A3A pop edi
    c.edx = c.edx - 1u;  // 000B5A3B dec edx
    c.edx = c.edx & c.esi;  // 000B5A3C and edx, esi
    c.esi = R32(c.eax + 0x8u);  // 000B5A3E mov esi, [eax+0x08]
    c.edx = c.edx + 1u;  // 000B5A41 inc edx
    c.esi = c.esi + c.edx;  // 000B5A42 add esi, edx
    W32(c.eax + 0x8u, c.esi);  // 000B5A44 mov [eax+0x08], esi
    W32(c.ecx, c.eax);  // 000B5A47 mov [ecx], eax
    c.esi = Pop(c);  // 000B5A49 pop esi
    return Ret(c, 0x4);  // 000B5A4A ret 0x04
}

// PhysPairTree_RotateLeft (000B5A50): a red-black tree's left rotation about the node argument
void PhysPairTree_RotateLeft(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000B5A50 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx);  // 000B5A54 mov edx, [ecx]
    c.eax = R32(c.edx + 0x4u);  // 000B5A56 mov eax, [edx+0x04]
    Push(c, c.esi);  // 000B5A59 push esi
    c.esi = R32(c.eax);  // 000B5A5A mov esi, [eax]
    W32(c.edx + 0x4u, c.esi);  // 000B5A5C mov [edx+0x04], esi
    c.edx = R32(c.ecx);  // 000B5A5F mov edx, [ecx]
    c.esi = R32(c.eax + 0x8u);  // 000B5A61 mov esi, [eax+0x08]
    W32(c.eax, c.edx);  // 000B5A64 mov [eax], edx
    c.edx = 0u;  // 000B5A66 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) <= 0) ? 1u : 0u);  // 000B5A6A setle dl
    Push(c, c.edi);  // 000B5A6D push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 000B5A6E or edi, 0xFFFFFFFF
    c.edx = c.edx - 1u;  // 000B5A71 dec edx
    c.esi = c.esi & c.edx;  // 000B5A72 and esi, edx
    c.edx = R32(c.ecx);  // 000B5A74 mov edx, [ecx]
    c.edi = c.edi - c.esi;  // 000B5A76 sub edi, esi
    W32(c.edx + 0x8u, R32(c.edx + 0x8u) + c.edi);  // 000B5A78 add [edx+0x08], edi
    c.edx = R32(c.ecx);  // 000B5A7B mov edx, [ecx]
    c.esi = R32(c.edx + 0x8u);  // 000B5A7D mov esi, [edx+0x08]
    c.esi = 0u - c.esi;  // 000B5A80 neg esi
    c.edx = 0u;  // 000B5A82 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) <= 0) ? 1u : 0u);  // 000B5A86 setle dl
    c.edi = Pop(c);  // 000B5A89 pop edi
    c.edx = c.edx - 1u;  // 000B5A8A dec edx
    c.edx = c.edx & c.esi;  // 000B5A8B and edx, esi
    c.esi = c.esi | 0xFFFFFFFFu;  // 000B5A8D or esi, 0xFFFFFFFF
    c.esi = c.esi - c.edx;  // 000B5A90 sub esi, edx
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) + c.esi);  // 000B5A92 add [eax+0x08], esi
    W32(c.ecx, c.eax);  // 000B5A95 mov [ecx], eax
    c.esi = Pop(c);  // 000B5A97 pop esi
    return Ret(c, 0x4);  // 000B5A98 ret 0x04
}

// PhysConstraintPool_Alloc (000B5FE0): the next constraint of a pool (+4 table, count +0x10 of +0xC), its links set to -1 and +0x48 cleared, with its two bodies from the arguments
void PhysConstraintPool_Alloc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000B5FE0 mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x10u);  // 000B5FE4 mov edx, [eax+0x10]
    if (int32_t(c.edx) >= int32_t(R32(c.eax + 0xCu))) {  // 000B5FEA jl 0x000B5FFC
        c.edx = R32(c.esp + 0xCu);  // 000B5FEC mov edx, [esp+0x0C]
        c.ecx = R32(c.esp + 0x10u);  // 000B5FF0 mov ecx, [esp+0x10]
        c.eax = 0u;  // 000B5FF4 xor eax, eax
        W32(c.eax, c.edx);  // 000B5FF6 mov [eax], edx
        W32(c.eax + 0x4u, c.ecx);  // 000B5FF8 mov [eax+0x04], ecx
        return Ret(c);  // 000B5FFB ret
    }
    c.ecx = R32(c.eax + 0x4u);  // 000B5FFC mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + c.edx * 4);  // 000B5FFF mov ecx, [ecx+edx*4]
    c.edx = c.edx + 1u;  // 000B6002 inc edx
    ua = c.ecx;
    W32(c.eax + 0x10u, c.edx);  // 000B6005 mov [eax+0x10], edx
    if (ua != 0) {  // 000B6008 jz 0x000B602B
        c.xmm[0] = X86Xmm{};  // 000B600A xorps xmm0, xmm0
        c.eax = c.ecx + 0x30u;  // 000B600D lea eax, [ecx+0x30]
        W32(c.eax, 0xFFFFFFFFu);  // 000B6010 mov dword ptr [eax], 0xFFFFFFFF
        c.eax = c.eax + 0x8u;  // 000B6016 add eax, 0x08
        W32(c.eax, 0xFFFFFFFFu);  // 000B6019 mov dword ptr [eax], 0xFFFFFFFF
        W32(c.eax + 0x8u, 0xFFFFFFFFu);  // 000B601F mov dword ptr [eax+0x08], 0xFFFFFFFF
        W32(c.ecx + 0x48u, c.xmm[0].u[0]);  // 000B6026 movss [ecx+0x48], xmm0
    }
    c.edx = R32(c.esp + 0xCu);  // 000B602B mov edx, [esp+0x0C]
    c.eax = c.ecx;  // 000B602F mov eax, ecx
    c.ecx = R32(c.esp + 0x10u);  // 000B6031 mov ecx, [esp+0x10]
    W32(c.eax, c.edx);  // 000B6035 mov [eax], edx
    W32(c.eax + 0x4u, c.ecx);  // 000B6037 mov [eax+0x04], ecx
    return Ret(c);  // 000B603A ret
}

// PhysConstraintPool28c_Alloc (000B6040): the same for a pool of 0x28C constraints
void PhysConstraintPool28c_Alloc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000B6040 mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x10u);  // 000B6044 mov edx, [eax+0x10]
    if (int32_t(c.edx) >= int32_t(R32(c.eax + 0xCu))) {  // 000B604A jl 0x000B605C
        c.edx = R32(c.esp + 0xCu);  // 000B604C mov edx, [esp+0x0C]
        c.ecx = R32(c.esp + 0x10u);  // 000B6050 mov ecx, [esp+0x10]
        c.eax = 0u;  // 000B6054 xor eax, eax
        W32(c.eax, c.edx);  // 000B6056 mov [eax], edx
        W32(c.eax + 0x4u, c.ecx);  // 000B6058 mov [eax+0x04], ecx
        return Ret(c);  // 000B605B ret
    }
    c.ecx = R32(c.eax + 0x4u);  // 000B605C mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + c.edx * 4);  // 000B605F mov ecx, [ecx+edx*4]
    c.edx = c.edx + 1u;  // 000B6062 inc edx
    ua = c.ecx;
    W32(c.eax + 0x10u, c.edx);  // 000B6065 mov [eax+0x10], edx
    if (ua != 0) {  // 000B6068 jz 0x000B6093
        W32(c.ecx + 0xA8u, 0xFFFFFFFFu);  // 000B606A mov dword ptr [ecx+0xA8], 0xFFFFFFFF
        c.eax = c.ecx + 0xA8u;  // 000B6074 lea eax, [ecx+0xA8]
        c.eax = c.eax + 0x8u;  // 000B607A add eax, 0x08
        W32(c.eax, 0xFFFFFFFFu);  // 000B607D mov dword ptr [eax], 0xFFFFFFFF
        c.eax = c.eax + 0x8u;  // 000B6083 add eax, 0x08
        W32(c.eax, 0xFFFFFFFFu);  // 000B6086 mov dword ptr [eax], 0xFFFFFFFF
        W32(c.eax + 0x8u, 0xFFFFFFFFu);  // 000B608C mov dword ptr [eax+0x08], 0xFFFFFFFF
    }
    c.edx = R32(c.esp + 0xCu);  // 000B6093 mov edx, [esp+0x0C]
    c.eax = c.ecx;  // 000B6097 mov eax, ecx
    c.ecx = R32(c.esp + 0x10u);  // 000B6099 mov ecx, [esp+0x10]
    W32(c.eax, c.edx);  // 000B609D mov [eax], edx
    W32(c.eax + 0x4u, c.ecx);  // 000B609F mov [eax+0x04], ecx
    return Ret(c);  // 000B60A2 ret
}

// PhysConstraint_SetAnchors (000B6510): a constraint's flag bit 0 (+0xA4) set, its body (+4) and its two anchor vectors (+0x10, +0x20) from the arguments
void PhysConstraint_SetAnchors(X86Context& c) {
    Push(c, c.ebp);  // 000B6510 push ebp
    c.ebp = c.esp;  // 000B6511 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B6513 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000B6516 sub esp, 0x10
    c.eax = R32(c.ecx + 0xA4u);  // 000B6519 mov eax, [ecx+0xA4]
    c.edx = R32(c.ebp + 0xCu);  // 000B651F mov edx, [ebp+0x0C]
    c.eax = c.eax | 0x1u;  // 000B6522 or eax, 0x01
    W32(c.ecx + 0xA4u, c.eax);  // 000B6525 mov [ecx+0xA4], eax
    c.eax = R32(c.ebp + 0x8u);  // 000B652B mov eax, [ebp+0x08]
    W32(c.ecx + 0x4u, c.eax);  // 000B652E mov [ecx+0x04], eax
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B6531 movups xmm0, [edx]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B6534 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 000B6538 mov edx, [esp]
    c.eax = c.ecx + 0x10u;  // 000B653B lea eax, [ecx+0x10]
    W32(c.eax, c.edx);  // 000B653E mov [eax], edx
    c.edx = R32(c.esp + 0x4u);  // 000B6540 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000B6544 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 000B6547 mov edx, [esp+0x08]
    W32(c.eax + 0x8u, c.edx);  // 000B654B mov [eax+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 000B654E mov edx, [esp+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 000B6552 mov [eax+0x0C], edx
    c.eax = R32(c.ebp + 0x10u);  // 000B6555 mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B6558 movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B655B movaps [esp], xmm0
    c.edx = R32(c.esp);  // 000B655F mov edx, [esp]
    c.eax = R32(c.esp + 0x4u);  // 000B6562 mov eax, [esp+0x04]
    c.ecx = c.ecx + 0x20u;  // 000B6566 add ecx, 0x20
    W32(c.ecx, c.edx);  // 000B6569 mov [ecx], edx
    c.edx = R32(c.esp + 0x8u);  // 000B656B mov edx, [esp+0x08]
    W32(c.ecx + 0x4u, c.eax);  // 000B656F mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0xCu);  // 000B6572 mov eax, [esp+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 000B6576 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 000B6579 mov [ecx+0x0C], eax
    c.esp = c.ebp;  // 000B657C mov esp, ebp
    c.ebp = Pop(c);  // 000B657E pop ebp
    return Ret(c, 0xC);  // 000B657F ret 0x0C
}

// PhysWorld_AllocContactC0 (000B7370): 0xC0 bytes, 16-aligned, from the world's arena appended to the second contact list (+0x2F0 head, +0x2F4 tail, count +0x2F8)
void PhysWorld_AllocContactC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x2BCu);  // 000B7370 mov eax, [ecx+0x2BC]
    c.eax = c.eax + 0xFu;  // 000B7376 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000B7379 and eax, 0xFFFFFFF0
    Push(c, c.esi);  // 000B737C push esi
    c.esi = R32(c.ecx + 0x2B8u);  // 000B737D mov esi, [ecx+0x2B8]
    c.edx = c.eax + 0xC0u;  // 000B7383 lea edx, [eax+0xC0]
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 000B738B pop esi
    if (ua <= ub) {  // 000B738C jnbe 0x000B7398
        ua = c.eax;
        W32(c.ecx + 0x2BCu, c.edx);  // 000B7390 mov [ecx+0x2BC], edx
        if (ua != 0) goto loc_000B739A;  // 000B7396 jnz 0x000B739A
    }
    c.eax = 0u;  // 000B7398 xor eax, eax
loc_000B739A:
    W32(c.ecx + 0x2F8u, R32(c.ecx + 0x2F8u) + 1u);  // 000B739A inc [ecx+0x2F8]
    c.edx = R32(c.ecx + 0x2F4u);  // 000B73A0 mov edx, [ecx+0x2F4]
    if (c.edx != 0) {  // 000B73A8 jz 0x000B73B9
        W32(c.edx, c.eax);  // 000B73AA mov [edx], eax
        W32(c.ecx + 0x2F4u, c.eax);  // 000B73AC mov [ecx+0x2F4], eax
        W32(c.eax, 0x0u);  // 000B73B2 mov dword ptr [eax], 0x00
        return Ret(c);  // 000B73B8 ret
    }
    W32(c.ecx + 0x2F0u, c.eax);  // 000B73B9 mov [ecx+0x2F0], eax
    W32(c.ecx + 0x2F4u, c.eax);  // 000B73BF mov [ecx+0x2F4], eax
    W32(c.eax, 0x0u);  // 000B73C5 mov dword ptr [eax], 0x00
    return Ret(c);  // 000B73CB ret
}

// PhysConstraint_SetPoints (000B74F0): a constraint's two points (+0x10, +0x20) set from the vector arguments
void PhysConstraint_SetPoints(X86Context& c) {
    Push(c, c.ebp);  // 000B74F0 push ebp
    c.ebp = c.esp;  // 000B74F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B74F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000B74F6 sub esp, 0x10
    c.eax = R32(c.ebp + 0x8u);  // 000B74F9 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B74FC movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B74FF movaps [esp], xmm0
    c.eax = R32(c.esp);  // 000B7503 mov eax, [esp]
    c.edx = c.ecx + 0x10u;  // 000B7506 lea edx, [ecx+0x10]
    W32(c.edx, c.eax);  // 000B7509 mov [edx], eax
    c.eax = R32(c.esp + 0x4u);  // 000B750B mov eax, [esp+0x04]
    W32(c.edx + 0x4u, c.eax);  // 000B750F mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x8u);  // 000B7512 mov eax, [esp+0x08]
    W32(c.edx + 0x8u, c.eax);  // 000B7516 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0xCu);  // 000B7519 mov eax, [esp+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000B751D mov [edx+0x0C], eax
    c.edx = R32(c.ebp + 0xCu);  // 000B7520 mov edx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B7523 movups xmm0, [edx]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B7526 movaps [esp], xmm0
    c.eax = R32(c.esp);  // 000B752A mov eax, [esp]
    c.edx = R32(c.esp + 0x4u);  // 000B752D mov edx, [esp+0x04]
    c.ecx = c.ecx + 0x20u;  // 000B7531 add ecx, 0x20
    W32(c.ecx, c.eax);  // 000B7534 mov [ecx], eax
    c.eax = R32(c.esp + 0x8u);  // 000B7536 mov eax, [esp+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 000B753A mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 000B753D mov edx, [esp+0x0C]
    W32(c.ecx + 0x8u, c.eax);  // 000B7541 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.edx);  // 000B7544 mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 000B7547 mov esp, ebp
    c.ebp = Pop(c);  // 000B7549 pop ebp
    return Ret(c, 0x8);  // 000B754A ret 0x08
}

// PhysCone_SetAxisAngle (000B7580): a cone limit's axis (the normalized first argument, Vec3A_NormalizeDup) and the cosine and sine of its angle (+0x10, +0x14) (x87)
void PhysCone_SetAxisAngle(X86Context& c) {
    Push(c, c.ebp);  // 000B7580 push ebp
    c.ebp = c.esp;  // 000B7581 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B7583 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 000B7586 sub esp, 0x1C
    c.eax = R32(c.ebp + 0x8u);  // 000B7589 mov eax, [ebp+0x08]
    Push(c, c.esi);  // 000B758C push esi
    c.esi = c.ecx;  // 000B758D mov esi, ecx
    Push(c, c.eax);  // 000B758F push eax
    c.ecx = c.esp + 0x14u;  // 000B7590 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 000B7594 push ecx
    CallAt(c, 0x000B88C0, 0x000B759A);  // 000B7595 call 0x000B88C0
    x87_push(c, double(F(c.ebp + 0xCu)));  // 000B759A fld [ebp+0x0C]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 000B759D fcos
    c.ecx = R32(c.eax);  // 000B759F mov ecx, [eax]
    c.edx = c.esi;  // 000B75A1 mov edx, esi
    W32(c.edx, c.ecx);  // 000B75A3 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000B75A5 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 000B75A8 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B75AB mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000B75AE mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 000B75B1 mov eax, [eax+0x0C]
    c.esp = c.esp + 0x8u;  // 000B75B4 add esp, 0x08
    W32(c.edx + 0xCu, c.eax);  // 000B75B7 mov [edx+0x0C], eax
    FstpF(c, c.esi + 0x10u);  // 000B75BA fstp [esi+0x10]
    x87_push(c, double(F(c.ebp + 0xCu)));  // 000B75BD fld [ebp+0x0C]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 000B75C0 fsin
    FstpF(c, c.esi + 0x14u);  // 000B75C2 fstp [esi+0x14]
    c.esi = Pop(c);  // 000B75C5 pop esi
    c.esp = c.ebp;  // 000B75C6 mov esp, ebp
    c.ebp = Pop(c);  // 000B75C8 pop ebp
    return Ret(c, 0x8);  // 000B75C9 ret 0x08
}

// PhysDir_SetNormalized (000B75D0): the object's direction set to the normalized vector argument (Vec3A_NormalizeDup)
void PhysDir_SetNormalized(X86Context& c) {
    Push(c, c.ebp);  // 000B75D0 push ebp
    c.ebp = c.esp;  // 000B75D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B75D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 000B75D6 sub esp, 0x1C
    c.eax = R32(c.ebp + 0x8u);  // 000B75D9 mov eax, [ebp+0x08]
    Push(c, c.esi);  // 000B75DC push esi
    c.esi = c.ecx;  // 000B75DD mov esi, ecx
    Push(c, c.eax);  // 000B75DF push eax
    c.ecx = c.esp + 0x14u;  // 000B75E0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 000B75E4 push ecx
    CallAt(c, 0x000B88C0, 0x000B75EA);  // 000B75E5 call 0x000B88C0
    c.edx = R32(c.eax);  // 000B75EA mov edx, [eax]
    W32(c.esi, c.edx);  // 000B75EC mov [esi], edx
    c.ecx = R32(c.eax + 0x4u);  // 000B75EE mov ecx, [eax+0x04]
    W32(c.esi + 0x4u, c.ecx);  // 000B75F1 mov [esi+0x04], ecx
    c.edx = R32(c.eax + 0x8u);  // 000B75F4 mov edx, [eax+0x08]
    W32(c.esi + 0x8u, c.edx);  // 000B75F7 mov [esi+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 000B75FA mov eax, [eax+0x0C]
    c.esp = c.esp + 0x8u;  // 000B75FD add esp, 0x08
    W32(c.esi + 0xCu, c.eax);  // 000B7600 mov [esi+0x0C], eax
    c.esi = Pop(c);  // 000B7603 pop esi
    c.esp = c.ebp;  // 000B7604 mov esp, ebp
    c.ebp = Pop(c);  // 000B7606 pop ebp
    return Ret(c, 0x4);  // 000B7607 ret 0x04
}

// PhysContact_ComputeBias (000B8810): a contact's bias term from its penetration and the time step (calls 0xBCC60)
void PhysContact_ComputeBias(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B8810 movss xmm0, dword ptr [esp+0x04]
    LoadSS(c, 1, R32(0x7CD880u));  // 000B8816 movss xmm1, dword ptr [0x007CD880]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.esi);  // 000B8821 push esi
    c.esi = c.ecx;  // 000B8822 mov esi, ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000B8824 movss [esp+0x08], xmm0
    if (!(fa > fb)) {  // 000B882A jnbe 0x000B8832
        W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000B882C movss [esp+0x08], xmm1
    }
    c.ecx = c.esi;  // 000B8832 mov ecx, esi
    CallAt(c, 0x000BCC60, 0x000B8839);  // 000B8834 call 0x000BCC60
    { uint32_t ea = (uint32_t)(0x7CD878u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000B8839 fsub [0x007CD878]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000B883F fdiv [esp+0x08]
    { ST(c, 0) = -ST(c, 0); }  // 000B8843 fchs
    FstpF(c, c.esp + 0x8u);  // 000B8845 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 000B8849 fld [esp+0x08]
    x87_push(c, double(F(0x83EAFCu)));  // 000B884D fld [0x0083EAFC]
    c.eax = R32(c.esp + 0x8u);  // 000B8853 mov eax, [esp+0x08]
    W32(c.esi + 0x7Cu, c.eax);  // 000B8857 mov [esi+0x7C], eax
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B885A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B885C fstp st0
    if (da > db) {  // 000B885E jbe 0x000B8873
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 000B8860 movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x7CD874u);  // 000B8866 mulss xmm0, [0x007CD874]
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000B886E movss [esi+0x7C], xmm0
    }
    c.xmm[1] = X86Xmm{};  // 000B8873 xorps xmm1, xmm1
    c.xmm[0] = c.xmm[1];  // 000B8876 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 000B8879 subss xmm0, [esp+0x0C]
    if (c.xmm[0].f[0] > F(c.esi + 0x7Cu)) {  // 000B8883 jbe 0x000B888A
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000B8885 movss [esi+0x7C], xmm0
    }
    LoadSS(c, 0, R32(c.esi + 0x7Cu));  // 000B888A movss xmm0, dword ptr [esi+0x7C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0x80u, c.xmm[1].u[0]);  // 000B8892 movss [esi+0x80], xmm1
    if (fa >= fb) {  // 000B889A jb 0x000B88AB
        c.ecx = R32(c.esi + 0x7Cu);  // 000B889C mov ecx, [esi+0x7C]
        W32(c.esi + 0x78u, c.ecx);  // 000B889F mov [esi+0x78], ecx
        W32(c.esi + 0x7Cu, c.xmm[1].u[0]);  // 000B88A2 movss [esi+0x7C], xmm1
        c.esi = Pop(c);  // 000B88A7 pop esi
        return Ret(c, 0x8);  // 000B88A8 ret 0x08
    }
    W32(c.esi + 0x78u, c.xmm[1].u[0]);  // 000B88AB movss [esi+0x78], xmm1
    c.esi = Pop(c);  // 000B88B0 pop esi
    return Ret(c, 0x8);  // 000B88B1 ret 0x08
}

// PhysBody_Translate (000B8BA0): the position (+0x30) of the body argument moved by the vector argument
void PhysBody_Translate(X86Context& c) {
    Push(c, c.ebp);  // 000B8BA0 push ebp
    c.ebp = c.esp;  // 000B8BA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B8BA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000B8BA6 sub esp, 0x20
    c.ecx = R32(c.ebp + 0xCu);  // 000B8BA9 mov ecx, [ebp+0x0C]
    c.edx = R32(c.ecx);  // 000B8BAC mov edx, [ecx]
    c.eax = R32(c.ebp + 0x8u);  // 000B8BAE mov eax, [ebp+0x08]
    W32(c.esp, c.edx);  // 000B8BB1 mov [esp], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B8BB4 mov edx, [ecx+0x04]
    W32(c.esp + 0x4u, c.edx);  // 000B8BB7 mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B8BBB mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B8BBE mov ecx, [ecx+0x0C]
    W32(c.esp + 0x8u, c.edx);  // 000B8BC1 mov [esp+0x08], edx
    c.eax = c.eax + 0x30u;  // 000B8BC5 add eax, 0x30
    W32(c.esp + 0xCu, c.ecx);  // 000B8BC8 mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B8BCC movaps xmm0, [esp]
    c.edx = c.eax;  // 000B8BD0 mov edx, eax
    c.ecx = R32(c.edx);  // 000B8BD2 mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 000B8BD4 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B8BD8 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000B8BDB mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B8BDF mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B8BE2 mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000B8BE5 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000B8BE9 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B8BED movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B8BF2 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B8BF5 movaps [eax], xmm1
    c.esp = c.ebp;  // 000B8BF8 mov esp, ebp
    c.ebp = Pop(c);  // 000B8BFA pop ebp
    return Ret(c);  // 000B8BFB ret
}

// PhysBody_ComputeScaledInertia (000B8C00): a body's inertia (+0xE0) from its inertia tensor (0xBC620) over the mass argument (at least 0x7CD880), +0xD0 set to the constant vector 0x7CD650
void PhysBody_ComputeScaledInertia(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B8C00 push ebp
    c.ebp = c.esp;  // 000B8C01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B8C03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 000B8C06 sub esp, 0x1C
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 000B8C09 movss xmm0, dword ptr [ebp+0x08]
    LoadSS(c, 1, R32(0x7CD880u));  // 000B8C0E movss xmm1, dword ptr [0x007CD880]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.esi);  // 000B8C19 push esi
    c.esi = c.ecx;  // 000B8C1A mov esi, ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000B8C1C movss [esp+0x0C], xmm0
    if (!(fa > fb)) {  // 000B8C22 jnbe 0x000B8C2A
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 000B8C24 movss [esp+0x0C], xmm1
    }
    c.eax = c.esp + 0x10u;  // 000B8C2A lea eax, [esp+0x10]
    Push(c, c.eax);  // 000B8C2E push eax
    c.ecx = c.esi;  // 000B8C2F mov ecx, esi
    CallAt(c, 0x000BC620, 0x000B8C36);  // 000B8C31 call 0x000BC620
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B8C36 movaps xmm1, [eax]
    LoadSS(c, 0, R32(0x83EB28u));  // 000B8C39 movss xmm0, dword ptr [0x0083EB28]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 000B8C41 divss xmm0, [esp+0x0C]
    c.ecx = c.esi + 0xE0u;  // 000B8C47 lea ecx, [esi+0xE0]
    c.esi = c.esi + 0xD0u;  // 000B8C4D add esi, 0xD0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000B8C53 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B8C57 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B8C5A movaps [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 000B8C5F mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 000B8C63 mov eax, [esp+0x14]
    W32(c.ecx, c.edx);  // 000B8C67 mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 000B8C69 mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 000B8C6D mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x1Cu);  // 000B8C70 mov eax, [esp+0x1C]
    W32(c.ecx + 0x8u, c.edx);  // 000B8C74 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 000B8C77 mov [ecx+0x0C], eax
    c.ecx = R32(0x7CD650u);  // 000B8C7A mov ecx, [0x007CD650]
    W32(c.esi, c.ecx);  // 000B8C80 mov [esi], ecx
    c.edx = R32(0x7CD654u);  // 000B8C82 mov edx, [0x007CD654]
    W32(c.esi + 0x4u, c.edx);  // 000B8C88 mov [esi+0x04], edx
    c.eax = R32(0x7CD658u);  // 000B8C8B mov eax, [0x007CD658]
    W32(c.esi + 0x8u, c.eax);  // 000B8C90 mov [esi+0x08], eax
    c.ecx = R32(0x7CD65Cu);  // 000B8C93 mov ecx, [0x007CD65C]
    W32(c.esi + 0xCu, c.ecx);  // 000B8C99 mov [esi+0x0C], ecx
    c.esi = Pop(c);  // 000B8C9C pop esi
    c.esp = c.ebp;  // 000B8C9D mov esp, ebp
    c.ebp = Pop(c);  // 000B8C9F pop ebp
    return Ret(c, 0x4);  // 000B8CA0 ret 0x04
}

// PhysWorld_AddContact140 (000B8CB0): a 0x140 contact between two bodies added (0xBDFA0) and its inertia set up (PhysBody_ComputeScaledInertia)
void PhysWorld_AddContact140(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x2BCu);  // 000B8CB0 mov eax, [ecx+0x2BC]
    c.eax = c.eax + 0xFu;  // 000B8CB6 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000B8CB9 and eax, 0xFFFFFFF0
    Push(c, c.esi);  // 000B8CBC push esi
    c.esi = R32(c.ecx + 0x2B8u);  // 000B8CBD mov esi, [ecx+0x2B8]
    c.edx = c.eax + 0x140u;  // 000B8CC3 lea edx, [eax+0x140]
    if (c.edx > c.esi) goto loc_000B8CDB;  // 000B8CCB jnbe 0x000B8CDB
    ua = c.eax;
    W32(c.ecx + 0x2BCu, c.edx);  // 000B8CCF mov [ecx+0x2BC], edx
    if (ua == 0) goto loc_000B8CDB;  // 000B8CD5 jz 0x000B8CDB
    c.esi = c.eax;  // 000B8CD7 mov esi, eax
    goto loc_000B8CDD;  // 000B8CD9 jmp 0x000B8CDD
loc_000B8CDB:
    c.esi = 0u;  // 000B8CDB xor esi, esi
loc_000B8CDD:
    W32(c.ecx + 0x2E0u, R32(c.ecx + 0x2E0u) + 1u);  // 000B8CDD inc [ecx+0x2E0]
    c.eax = R32(c.ecx + 0x2DCu);  // 000B8CE3 mov eax, [ecx+0x2DC]
    if (c.eax != 0) {  // 000B8CEB jz 0x000B8CF1
        W32(c.eax, c.esi);  // 000B8CED mov [eax], esi
        goto loc_000B8CF7;  // 000B8CEF jmp 0x000B8CF7
    }
    W32(c.ecx + 0x2D8u, c.esi);  // 000B8CF1 mov [ecx+0x2D8], esi
loc_000B8CF7:
    c.eax = R32(c.esp + 0x18u);  // 000B8CF7 mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x10u);  // 000B8CFB mov edx, [esp+0x10]
    W32(c.ecx + 0x2DCu, c.esi);  // 000B8CFF mov [ecx+0x2DC], esi
    c.ecx = R32(c.esp + 0x14u);  // 000B8D05 mov ecx, [esp+0x14]
    Push(c, c.eax);  // 000B8D09 push eax
    c.eax = R32(c.esp + 0x10u);  // 000B8D0A mov eax, [esp+0x10]
    Push(c, c.ecx);  // 000B8D0E push ecx
    c.ecx = R32(c.esp + 0x10u);  // 000B8D0F mov ecx, [esp+0x10]
    Push(c, c.edx);  // 000B8D13 push edx
    Push(c, c.eax);  // 000B8D14 push eax
    Push(c, c.ecx);  // 000B8D15 push ecx
    c.ecx = c.esi;  // 000B8D16 mov ecx, esi
    W32(c.esi, 0x0u);  // 000B8D18 mov dword ptr [esi], 0x00
    CallAt(c, 0x000BDFA0, 0x000B8D23);  // 000B8D1E call 0x000BDFA0
    c.edx = R32(c.esp + 0x1Cu);  // 000B8D23 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 000B8D27 push edx
    c.ecx = c.esi;  // 000B8D28 mov ecx, esi
    CallAt(c, 0x000B8C00, 0x000B8D2F);  // 000B8D2A call 0x000B8C00
    c.esi = Pop(c);  // 000B8D2F pop esi
    return Ret(c, 0x18);  // 000B8D30 ret 0x18
}

// PhysConstraint_SetPoints_2 (000B92A0): a constraint's two points (+0x10, +0x20) set from the vector arguments
void PhysConstraint_SetPoints_2(X86Context& c) {
    Push(c, c.ebp);  // 000B92A0 push ebp
    c.ebp = c.esp;  // 000B92A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B92A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000B92A6 sub esp, 0x10
    c.eax = R32(c.ebp + 0x8u);  // 000B92A9 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B92AC movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B92AF movaps [esp], xmm0
    c.eax = R32(c.esp);  // 000B92B3 mov eax, [esp]
    c.edx = c.ecx + 0x10u;  // 000B92B6 lea edx, [ecx+0x10]
    W32(c.edx, c.eax);  // 000B92B9 mov [edx], eax
    c.eax = R32(c.esp + 0x4u);  // 000B92BB mov eax, [esp+0x04]
    W32(c.edx + 0x4u, c.eax);  // 000B92BF mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x8u);  // 000B92C2 mov eax, [esp+0x08]
    W32(c.edx + 0x8u, c.eax);  // 000B92C6 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0xCu);  // 000B92C9 mov eax, [esp+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000B92CD mov [edx+0x0C], eax
    c.edx = R32(c.ebp + 0xCu);  // 000B92D0 mov edx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B92D3 movups xmm0, [edx]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B92D6 movaps [esp], xmm0
    c.eax = R32(c.esp);  // 000B92DA mov eax, [esp]
    c.edx = R32(c.esp + 0x4u);  // 000B92DD mov edx, [esp+0x04]
    c.ecx = c.ecx + 0x20u;  // 000B92E1 add ecx, 0x20
    W32(c.ecx, c.eax);  // 000B92E4 mov [ecx], eax
    c.eax = R32(c.esp + 0x8u);  // 000B92E6 mov eax, [esp+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 000B92EA mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 000B92ED mov edx, [esp+0x0C]
    W32(c.ecx + 0x8u, c.eax);  // 000B92F1 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.edx);  // 000B92F4 mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 000B92F7 mov esp, ebp
    c.ebp = Pop(c);  // 000B92F9 pop ebp
    return Ret(c, 0x8);  // 000B92FA ret 0x08
}

// PhysSpring_Init (000B9340): a spring's two points (+0x10, +0x20), stiffness (+0x30) and length (+0x34, +0x38) from the arguments, +0x3C and +0x40 cleared and +0x44 set
void PhysSpring_Init(X86Context& c) {
    Push(c, c.ebp);  // 000B9340 push ebp
    c.ebp = c.esp;  // 000B9341 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B9343 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000B9346 sub esp, 0x10
    c.eax = R32(c.ebp + 0x8u);  // 000B9349 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B934C movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B934F movaps [esp], xmm0
    c.eax = R32(c.esp);  // 000B9353 mov eax, [esp]
    c.edx = c.ecx + 0x10u;  // 000B9356 lea edx, [ecx+0x10]
    W32(c.edx, c.eax);  // 000B9359 mov [edx], eax
    c.eax = R32(c.esp + 0x4u);  // 000B935B mov eax, [esp+0x04]
    W32(c.edx + 0x4u, c.eax);  // 000B935F mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x8u);  // 000B9362 mov eax, [esp+0x08]
    W32(c.edx + 0x8u, c.eax);  // 000B9366 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0xCu);  // 000B9369 mov eax, [esp+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000B936D mov [edx+0x0C], eax
    c.edx = R32(c.ebp + 0xCu);  // 000B9370 mov edx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B9373 movups xmm0, [edx]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B9376 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 000B937A mov edx, [esp]
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 000B937D movss xmm0, dword ptr [ebp+0x10]
    c.eax = c.ecx + 0x20u;  // 000B9382 lea eax, [ecx+0x20]
    W32(c.eax, c.edx);  // 000B9385 mov [eax], edx
    c.edx = R32(c.esp + 0x4u);  // 000B9387 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000B938B mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 000B938E mov edx, [esp+0x08]
    W32(c.ecx + 0x30u, c.xmm[0].u[0]);  // 000B9392 movss [ecx+0x30], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 000B9397 movss xmm0, dword ptr [ebp+0x14]
    W32(c.eax + 0x8u, c.edx);  // 000B939C mov [eax+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 000B939F mov edx, [esp+0x0C]
    W32(c.ecx + 0x34u, c.xmm[0].u[0]);  // 000B93A3 movss [ecx+0x34], xmm0
    W32(c.ecx + 0x38u, c.xmm[0].u[0]);  // 000B93A8 movss [ecx+0x38], xmm0
    c.xmm[0] = X86Xmm{};  // 000B93AD xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.edx);  // 000B93B0 mov [eax+0x0C], edx
    W32(c.ecx + 0x3Cu, c.xmm[0].u[0]);  // 000B93B3 movss [ecx+0x3C], xmm0
    W32(c.ecx + 0x40u, c.xmm[0].u[0]);  // 000B93B8 movss [ecx+0x40], xmm0
    W32(c.ecx + 0x44u, 0x1u);  // 000B93BD mov dword ptr [ecx+0x44], 0x01
    c.esp = c.ebp;  // 000B93C4 mov esp, ebp
    c.ebp = Pop(c);  // 000B93C6 pop ebp
    return Ret(c, 0x10);  // 000B93C7 ret 0x10
}

// PhysConstraint_InitFrame (000B9460): a constraint's float +0xA0 from the argument, +0xA4 the constant 0x83EB20, both frames (+0x10, +0x50) copied from the matrix argument, +0x90 cleared and +0xA8 set
void PhysConstraint_InitFrame(X86Context& c) {
    Push(c, c.ebp);  // 000B9460 push ebp
    c.ebp = c.esp;  // 000B9461 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B9463 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 000B9466 sub esp, 0x18
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 000B9469 movss xmm0, dword ptr [ebp+0x08]
    c.edx = R32(c.ebp + 0xCu);  // 000B946E mov edx, [ebp+0x0C]
    c.eax = c.ecx;  // 000B9471 mov eax, ecx
    Push(c, c.esi);  // 000B9473 push esi
    Push(c, c.edi);  // 000B9474 push edi
    W32(c.eax + 0xA0u, c.xmm[0].u[0]);  // 000B9475 movss [eax+0xA0], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000B947D movss xmm0, dword ptr [0x0083EB20]
    c.esi = c.edx;  // 000B9485 mov esi, edx
    W32(c.eax + 0xA4u, c.xmm[0].u[0]);  // 000B9487 movss [eax+0xA4], xmm0
    c.xmm[0] = X86Xmm{};  // 000B948F xorps xmm0, xmm0
    c.edi = c.eax + 0x10u;  // 000B9492 lea edi, [eax+0x10]
    c.ecx = 0x10u;  // 000B9495 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 000B949A rep movsd
    c.esi = c.edx;  // 000B949C mov esi, edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000B949E movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000B94A4 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000B94AA movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000B94B0 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B94B6 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B94BB movaps [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 000B94C0 mov edx, [esp+0x10]
    c.edi = c.eax + 0x50u;  // 000B94C4 lea edi, [eax+0x50]
    c.ecx = 0x10u;  // 000B94C7 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 000B94CC rep movsd
    c.ecx = c.eax + 0x90u;  // 000B94CE lea ecx, [eax+0x90]
    W32(c.ecx, c.edx);  // 000B94D4 mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 000B94D6 mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 000B94DA mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 000B94DD mov edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.edx);  // 000B94E1 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 000B94E4 mov edx, [esp+0x1C]
    c.edi = Pop(c);  // 000B94E8 pop edi
    W32(c.ecx + 0xCu, c.edx);  // 000B94E9 mov [ecx+0x0C], edx
    W8(c.eax + 0xA8u, uint8_t(0x1u));  // 000B94EC mov byte ptr [eax+0xA8], 0x01
    c.esi = Pop(c);  // 000B94F3 pop esi
    c.esp = c.ebp;  // 000B94F4 mov esp, ebp
    c.ebp = Pop(c);  // 000B94F6 pop ebp
    return Ret(c, 0x8);  // 000B94F7 ret 0x08
}

// PhysConstraint_AddWorldContact (000B95C0): the constraint's two points moved into the world by their bodies (0x2AC30) and a contact between the bodies added (PhysWorld_AddContact140)
void PhysConstraint_AddWorldContact(X86Context& c) {
    Push(c, c.ebp);  // 000B95C0 push ebp
    c.ebp = c.esp;  // 000B95C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B95C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 000B95C6 sub esp, 0x24
    c.eax = R32(c.ebp + 0xCu);  // 000B95C9 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 000B95CC push ebx
    Push(c, c.esi);  // 000B95CD push esi
    Push(c, c.edi);  // 000B95CE push edi
    c.esi = c.ecx;  // 000B95CF mov esi, ecx
    c.edi = R32(c.esi + 0x4u);  // 000B95D1 mov edi, [esi+0x04]
    c.ebx = R32(c.esi);  // 000B95D4 mov ebx, [esi]
    Push(c, c.eax);  // 000B95D6 push eax
    c.ecx = c.esi + 0x30u;  // 000B95D7 lea ecx, [esi+0x30]
    Push(c, c.ecx);  // 000B95DA push ecx
    c.edx = c.esi + 0x20u;  // 000B95DB lea edx, [esi+0x20]
    Push(c, c.edx);  // 000B95DE push edx
    c.eax = c.esp + 0x1Cu;  // 000B95DF lea eax, [esp+0x1C]
    Push(c, c.edi);  // 000B95E3 push edi
    Push(c, c.eax);  // 000B95E4 push eax
    CallAt(c, 0x0002AC30, 0x000B95EA);  // 000B95E5 call 0x0002AC30
    c.esp = c.esp + 0xCu;  // 000B95EA add esp, 0x0C
    Push(c, c.eax);  // 000B95ED push eax
    Push(c, c.edi);  // 000B95EE push edi
    c.esi = c.esi + 0x10u;  // 000B95EF add esi, 0x10
    Push(c, c.esi);  // 000B95F2 push esi
    c.ecx = c.esp + 0x34u;  // 000B95F3 lea ecx, [esp+0x34]
    Push(c, c.ebx);  // 000B95F7 push ebx
    Push(c, c.ecx);  // 000B95F8 push ecx
    CallAt(c, 0x0002AC30, 0x000B95FE);  // 000B95F9 call 0x0002AC30
    c.ecx = R32(c.ebp + 0x8u);  // 000B95FE mov ecx, [ebp+0x08]
    c.esp = c.esp + 0xCu;  // 000B9601 add esp, 0x0C
    Push(c, c.eax);  // 000B9604 push eax
    Push(c, c.ebx);  // 000B9605 push ebx
    CallAt(c, 0x000B8CB0, 0x000B960B);  // 000B9606 call 0x000B8CB0
    c.edi = Pop(c);  // 000B960B pop edi
    c.esi = Pop(c);  // 000B960C pop esi
    c.ebx = Pop(c);  // 000B960D pop ebx
    c.esp = c.ebp;  // 000B960E mov esp, ebp
    c.ebp = Pop(c);  // 000B9610 pop ebp
    return Ret(c, 0x8);  // 000B9611 ret 0x08
}

// PhysBody_WorldToRelative (000BA9D0): a world point made relative to a body
void PhysBody_WorldToRelative(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000BA9D0 push ebp
    c.ebp = c.esp;  // 000BA9D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BA9D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xCu;  // 000BA9D6 sub esp, 0x0C
    c.eax = R32(c.ebp + 0xCu);  // 000BA9D9 mov eax, [ebp+0x0C]
    ua = uint32_t(R8(c.eax + 0x144u)); ub = 0x10u;
    Push(c, c.esi);  // 000BA9E3 push esi
    if ((ua & ub) != 0) {  // 000BA9E4 jz 0x000BAA09
        c.ecx = R32(c.ebp + 0x10u);  // 000BA9E6 mov ecx, [ebp+0x10]
        c.esi = R32(c.ecx);  // 000BA9E9 mov esi, [ecx]
        c.eax = R32(c.ebp + 0x8u);  // 000BA9EB mov eax, [ebp+0x08]
        c.edx = c.eax;  // 000BA9EE mov edx, eax
        W32(c.edx, c.esi);  // 000BA9F0 mov [edx], esi
        c.esi = R32(c.ecx + 0x4u);  // 000BA9F2 mov esi, [ecx+0x04]
        W32(c.edx + 0x4u, c.esi);  // 000BA9F5 mov [edx+0x04], esi
        c.esi = R32(c.ecx + 0x8u);  // 000BA9F8 mov esi, [ecx+0x08]
        W32(c.edx + 0x8u, c.esi);  // 000BA9FB mov [edx+0x08], esi
        c.ecx = R32(c.ecx + 0xCu);  // 000BA9FE mov ecx, [ecx+0x0C]
        W32(c.edx + 0xCu, c.ecx);  // 000BAA01 mov [edx+0x0C], ecx
        c.esi = Pop(c);  // 000BAA04 pop esi
        c.esp = c.ebp;  // 000BAA05 mov esp, ebp
        c.ebp = Pop(c);  // 000BAA07 pop ebp
        return Ret(c);  // 000BAA08 ret
    }
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BAA09 movaps xmm0, [eax+0x30]
    c.edx = R32(c.ebp + 0x10u);  // 000BAA0D mov edx, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BAA10 movaps xmm1, [edx]
    c.eax = R32(c.ebp + 0x8u);  // 000BAA13 mov eax, [ebp+0x08]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BAA16 subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BAA19 movups [eax], xmm1
    c.esi = Pop(c);  // 000BAA1C pop esi
    c.esp = c.ebp;  // 000BAA1D mov esp, ebp
    c.ebp = Pop(c);  // 000BAA1F pop ebp
    return Ret(c);  // 000BAA20 ret
}

// PhysBody_SetInertia (000BBCE0): a body's inverse inertia (+0xB0) from the vector argument (a refined reciprocal: rcpps and one Newton step)
void PhysBody_SetInertia(X86Context& c) {
    Push(c, c.ebp);  // 000BBCE0 push ebp
    c.ebp = c.esp;  // 000BBCE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BBCE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000BBCE6 sub esp, 0x10
    c.eax = R32(c.ebp + 0x8u);  // 000BBCE9 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BBCEC movups xmm0, [eax]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = 1.0f / b; } }  // 000BBCEF rcpps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 000BBCF2 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BBCF5 mulps xmm2, xmm0
    { uint32_t ea = (uint32_t)(0x7CDDF0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BBCF8 movaps xmm0, [0x007CDDF0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BBCFF subps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BBD02 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BBD05 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 000BBD09 mov edx, [esp]
    c.eax = R32(c.esp + 0x4u);  // 000BBD0C mov eax, [esp+0x04]
    c.ecx = c.ecx + 0xB0u;  // 000BBD10 add ecx, 0xB0
    W32(c.ecx, c.edx);  // 000BBD16 mov [ecx], edx
    c.edx = R32(c.esp + 0x8u);  // 000BBD18 mov edx, [esp+0x08]
    W32(c.ecx + 0x4u, c.eax);  // 000BBD1C mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0xCu);  // 000BBD1F mov eax, [esp+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 000BBD23 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 000BBD26 mov [ecx+0x0C], eax
    c.esp = c.ebp;  // 000BBD29 mov esp, ebp
    c.ebp = Pop(c);  // 000BBD2B pop ebp
    return Ret(c, 0x4);  // 000BBD2C ret 0x04
}

// PhysObject1c0_Init (000BBDE0): a 0x1C0 physics object set up: its frame (16 words) copied from the argument, which is also kept as its owner (+0x1B0), its two vectors (+0xD0, +0xE0) the constant 0x7CDE20, +0x13C and +0x140 the constant 0x83EB20, flag 0x20 set in +0x144
void PhysObject1c0_Init(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000BBDE0 mov edx, [esp+0x04]
    c.eax = c.ecx;  // 000BBDE4 mov eax, ecx
    W32(c.eax + 0x144u, 0x0u);  // 000BBDE6 mov dword ptr [eax+0x144], 0x00
    Push(c, c.esi);  // 000BBDF0 push esi
    Push(c, c.edi);  // 000BBDF1 push edi
    LoadSS(c, 0, R32(0x83EB20u));  // 000BBDF2 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = 0x10u;  // 000BBDFA mov ecx, 0x10
    c.esi = c.edx;  // 000BBDFF mov esi, edx
    c.edi = c.eax;  // 000BBE01 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 000BBE03 rep movsd
    c.esi = R32(0x7CDE20u);  // 000BBE05 mov esi, [0x007CDE20]
    c.ecx = c.eax + 0xD0u;  // 000BBE0B lea ecx, [eax+0xD0]
    W32(c.ecx, c.esi);  // 000BBE11 mov [ecx], esi
    c.esi = R32(0x7CDE24u);  // 000BBE13 mov esi, [0x007CDE24]
    W32(c.ecx + 0x4u, c.esi);  // 000BBE19 mov [ecx+0x04], esi
    c.esi = R32(0x7CDE28u);  // 000BBE1C mov esi, [0x007CDE28]
    W32(c.ecx + 0x8u, c.esi);  // 000BBE22 mov [ecx+0x08], esi
    c.esi = R32(0x7CDE2Cu);  // 000BBE25 mov esi, [0x007CDE2C]
    W32(c.ecx + 0xCu, c.esi);  // 000BBE2B mov [ecx+0x0C], esi
    c.esi = R32(0x7CDE20u);  // 000BBE2E mov esi, [0x007CDE20]
    c.ecx = c.eax + 0xE0u;  // 000BBE34 lea ecx, [eax+0xE0]
    W32(c.ecx, c.esi);  // 000BBE3A mov [ecx], esi
    c.esi = R32(0x7CDE24u);  // 000BBE3C mov esi, [0x007CDE24]
    W32(c.ecx + 0x4u, c.esi);  // 000BBE42 mov [ecx+0x04], esi
    c.esi = R32(0x7CDE28u);  // 000BBE45 mov esi, [0x007CDE28]
    W32(c.ecx + 0x8u, c.esi);  // 000BBE4B mov [ecx+0x08], esi
    c.esi = R32(0x7CDE2Cu);  // 000BBE4E mov esi, [0x007CDE2C]
    W32(c.ecx + 0xCu, c.esi);  // 000BBE54 mov [ecx+0x0C], esi
    c.ecx = R32(c.eax + 0x144u);  // 000BBE57 mov ecx, [eax+0x144]
    c.ecx = c.ecx | 0x20u;  // 000BBE5D or ecx, 0x20
    c.edi = Pop(c);  // 000BBE60 pop edi
    W32(c.eax + 0x1B0u, c.edx);  // 000BBE61 mov [eax+0x1B0], edx
    W32(c.eax + 0x150u, 0x0u);  // 000BBE67 mov dword ptr [eax+0x150], 0x00
    W32(c.eax + 0x154u, 0x0u);  // 000BBE71 mov dword ptr [eax+0x154], 0x00
    W32(c.eax + 0x13Cu, c.xmm[0].u[0]);  // 000BBE7B movss [eax+0x13C], xmm0
    W32(c.eax + 0x140u, c.xmm[0].u[0]);  // 000BBE83 movss [eax+0x140], xmm0
    W32(c.eax + 0x144u, c.ecx);  // 000BBE8B mov [eax+0x144], ecx
    c.esi = Pop(c);  // 000BBE91 pop esi
    return Ret(c, 0x4);  // 000BBE92 ret 0x04
}

// PhysContact_GetNormalVelocityB (000BC710): the relative velocity of a contact's two bodies (+0x8C, +0x90 or the static +0x50) along its normal (+0x10), on the x87 stack
void PhysContact_GetNormalVelocityB(X86Context& c) {
    Push(c, c.ebp);  // 000BC710 push ebp
    c.ebp = c.esp;  // 000BC711 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BC713 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000BC716 sub esp, 0x10
    c.eax = R32(c.ecx + 0x90u);  // 000BC719 mov eax, [ecx+0x90]
    if (c.eax != 0) {  // 000BC721 jz 0x000BC72D
        c.eax = R32(c.eax + 0x34u);  // 000BC723 mov eax, [eax+0x34]
        c.eax = c.eax + 0xE0u;  // 000BC726 add eax, 0xE0
        goto loc_000BC730;  // 000BC72B jmp 0x000BC730
    }
    c.eax = c.ecx + 0x50u;  // 000BC72D lea eax, [ecx+0x50]
loc_000BC730:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC730 movaps xmm1, [eax]
    c.eax = R32(c.ecx + 0x8Cu);  // 000BC733 mov eax, [ecx+0x8C]
    c.edx = R32(c.eax + 0x34u);  // 000BC739 mov edx, [eax+0x34]
    { uint32_t ea = (uint32_t)(c.edx + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC73C movaps xmm0, [edx+0xE0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC743 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC746 movaps xmm1, [ecx+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC74A mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000BC74D movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000BC750 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BC753 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BC757 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000BC75B addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000BC75F addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BC763 movaps [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000BC767 fld [esp]
    c.esp = c.ebp;  // 000BC76A mov esp, ebp
    c.ebp = Pop(c);  // 000BC76C pop ebp
    return Ret(c);  // 000BC76D ret
}

// PhysContact_TripleProductNeg (000BCC60): minus the triple product of a contact's vectors (+0x10 . (+0x20 x +0x30)), on the x87 stack
void PhysContact_TripleProductNeg(X86Context& c) {
    Push(c, c.ebp);  // 000BCC60 push ebp
    c.ebp = c.esp;  // 000BCC61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BCC63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000BCC66 sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCC69 movaps xmm1, [ecx+0x30]
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BCC6D movaps xmm0, [ecx+0x20]
    c.xmm[2] = c.xmm[0];  // 000BCC71 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BCC74 shufps xmm2, xmm0, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BCC78 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000BCC7B movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BCC7E shufps xmm3, xmm1, 0xC9
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCC82 movaps xmm1, [ecx+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BCC86 mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BCC89 subps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BCC8C shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BCC90 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000BCC93 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BCC96 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000BCC9A movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BCC9D shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000BCCA1 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000BCCA5 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x7CE060u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCCA9 movaps xmm1, [0x007CE060]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000BCCB0 xorps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BCCB3 movaps [esp], xmm1
    x87_push(c, double(F(c.esp)));  // 000BCCB7 fld [esp]
    c.esp = c.ebp;  // 000BCCBA mov esp, ebp
    c.ebp = Pop(c);  // 000BCCBC pop ebp
    return Ret(c);  // 000BCCBD ret
}

// PhysConstraint_CheckLimit (000BEE70): a constraint's limit flag (+0x8C bit 3) set when its value (+0x68) is inside the limits (+0x60, +0x64) widened by a tolerance, the two outputs accumulated
void PhysConstraint_CheckLimit(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx + 0x84u));  // 000BEE70 movss xmm1, dword ptr [ecx+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x80u);  // 000BEE78 subss xmm1, [ecx+0x80]
    LoadSS(c, 0, R32(0x83ECA0u));  // 000BEE80 movss xmm0, dword ptr [0x0083ECA0]
    LoadSS(c, 2, R32(c.ecx + 0x68u));  // 000BEE88 movss xmm2, dword ptr [ecx+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000BEE8D divss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x60u));  // 000BEE91 movss xmm1, dword ptr [ecx+0x60]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000BEE96 addss xmm1, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_000BEEF1;  // 000BEE9D jbe 0x000BEEF1
    LoadSS(c, 1, R32(c.ecx + 0x64u));  // 000BEE9F movss xmm1, dword ptr [ecx+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000BEEA4 subss xmm1, xmm0
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_000BEEF1;  // 000BEEAB jbe 0x000BEEF1
    c.eax = R32(c.ecx + 0x8Cu);  // 000BEEAD mov eax, [ecx+0x8C]
    LoadSS(c, 0, R32(c.ecx + 0x70u));  // 000BEEB3 movss xmm0, dword ptr [ecx+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x74u);  // 000BEEB8 subss xmm0, [ecx+0x74]
    LoadSS(c, 1, R32(c.ecx + 0x74u));  // 000BEEBD movss xmm1, dword ptr [ecx+0x74]
    c.eax = c.eax | 0x8u;  // 000BEEC2 or eax, 0x08
    W32(c.ecx + 0x8Cu, c.eax);  // 000BEEC5 mov [ecx+0x8C], eax
    c.eax = R32(c.esp + 0x8u);  // 000BEECB mov eax, [esp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000BEECF mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax);  // 000BEED3 addss xmm1, [eax]
    W32(c.eax, c.xmm[1].u[0]);  // 000BEED7 movss [eax], xmm1
    c.eax = R32(c.esp + 0x4u);  // 000BEEDB mov eax, [esp+0x04]
    c.xmm[1] = c.xmm[0];  // 000BEEDF movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000BEEE2 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax);  // 000BEEE6 addss xmm1, [eax]
    W32(c.eax, c.xmm[1].u[0]);  // 000BEEEA movss [eax], xmm1
    return Ret(c, 0x8);  // 000BEEEE ret 0x08
loc_000BEEF1:
    W32(c.ecx + 0x8Cu, R32(c.ecx + 0x8Cu) & 0xFFFFFFF7u);  // 000BEEF1 and dword ptr [ecx+0x8C], 0xFFFFFFF7
    return Ret(c, 0x8);  // 000BEEF8 ret 0x08
}

// PhysConstraint_ClampImpulse (000BEF00): a constraint's impulse clamped to its limits
void PhysConstraint_ClampImpulse(X86Context& c) {
    c.eax = R32(c.ecx + 0x8Cu);  // 000BEF00 mov eax, [ecx+0x8C]
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 000BEF08 jz 0x000BEF23
        c.edx = R32(c.ecx + 0x90u);  // 000BEF0A mov edx, [ecx+0x90]
        x87_push(c, double(F(c.edx + 0x68u)));  // 000BEF10 fld [edx+0x68]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000BEF13 fabs
        { uint32_t ea = (uint32_t)(c.ecx + 0x88u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000BEF15 fmul [ecx+0x88]
        { uint32_t ea = (uint32_t)(c.ecx + 0x64u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BEF1B fst [ecx+0x64]
        { ST(c, 0) = -ST(c, 0); }  // 000BEF1E fchs
        FstpF(c, c.ecx + 0x60u);  // 000BEF20 fstp [ecx+0x60]
    }
    LoadSS(c, 1, R32(c.ecx + 0x60u));  // 000BEF23 movss xmm1, dword ptr [ecx+0x60]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000BEF28 movss xmm0, dword ptr [esp+0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000BEF31 jbe 0x000BEF42
        x87_push(c, double(F(c.ecx + 0x60u)));  // 000BEF33 fld [ecx+0x60]
        c.eax = c.eax | 0x2u;  // 000BEF36 or eax, 0x02
        W32(c.ecx + 0x8Cu, c.eax);  // 000BEF39 mov [ecx+0x8C], eax
        return Ret(c, 0x4);  // 000BEF3F ret 0x04
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x64u)) {  // 000BEF46 jbe 0x000BEF57
        x87_push(c, double(F(c.ecx + 0x64u)));  // 000BEF48 fld [ecx+0x64]
        c.eax = c.eax | 0x2u;  // 000BEF4B or eax, 0x02
        W32(c.ecx + 0x8Cu, c.eax);  // 000BEF4E mov [ecx+0x8C], eax
        return Ret(c, 0x4);  // 000BEF54 ret 0x04
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 000BEF57 fld [esp+0x04]
    c.eax = c.eax & 0xFFFFFFFDu;  // 000BEF5B and eax, 0xFFFFFFFD
    W32(c.ecx + 0x8Cu, c.eax);  // 000BEF5E mov [ecx+0x8C], eax
    return Ret(c, 0x4);  // 000BEF64 ret 0x04
}

// PhysConstraintPool30_Destroy (000BF4B0): each constraint's back pointer (+0x2C) cleared, then the pool's words cleared
void PhysConstraintPool30_Destroy(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 000BF4B0 mov eax, [ecx+0x10]
    Push(c, c.esi);  // 000BF4B3 push esi
    c.esi = 0u;  // 000BF4B4 xor esi, esi
    c.edx = 0u;  // 000BF4B6 xor edx, edx
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_000BF4D7;  // 000BF4BA jle 0x000BF4D7
    c.esp = c.esp;  // 000BF4BC lea esp, [esp]
loc_000BF4C0:
    c.eax = R32(c.ecx + 0x4u);  // 000BF4C0 mov eax, [ecx+0x04]
    c.eax = R32(c.eax + c.edx * 4);  // 000BF4C3 mov eax, [eax+edx*4]
    c.eax = R32(c.eax + 0x2Cu);  // 000BF4C6 mov eax, [eax+0x2C]
    if (c.eax != c.esi) {  // 000BF4CB jz 0x000BF4CF
        W32(c.eax, c.esi);  // 000BF4CD mov [eax], esi
    }
    c.eax = R32(c.ecx + 0x10u);  // 000BF4CF mov eax, [ecx+0x10]
    c.edx = c.edx + 1u;  // 000BF4D2 inc edx
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_000BF4C0;  // 000BF4D5 jl 0x000BF4C0
loc_000BF4D7:
    W32(c.ecx + 0x8u, c.esi);  // 000BF4D7 mov [ecx+0x08], esi
    W32(c.ecx, c.esi);  // 000BF4DA mov [ecx], esi
    W32(c.ecx + 0xCu, c.esi);  // 000BF4DC mov [ecx+0x0C], esi
    W32(c.ecx + 0x4u, c.esi);  // 000BF4DF mov [ecx+0x04], esi
    W32(c.ecx + 0x10u, c.esi);  // 000BF4E2 mov [ecx+0x10], esi
    c.esi = Pop(c);  // 000BF4E5 pop esi
    return Ret(c);  // 000BF4E6 ret
}

// PhysContact_SolveRestitutionImpulse (000BFA50): a contact's restitution impulse solved, clamped (PhysConstraint_ClampImpulse) and applied (0xBF960); the largest squared change kept (x87)
void PhysContact_SolveRestitutionImpulse(X86Context& c) {
    Push(c, c.ecx);  // 000BFA50 push ecx
    Push(c, c.esi);  // 000BFA51 push esi
    c.esi = c.ecx;  // 000BFA52 mov esi, ecx
    c.eax = R32(c.esi + 0x70u);  // 000BFA54 mov eax, [esi+0x70]
    W32(c.esi + 0x74u, c.eax);  // 000BFA57 mov [esi+0x74], eax
    CallAt(c, 0x000BF880, 0x000BFA5F);  // 000BFA5A call 0x000BF880
    x87_push(c, double(F(c.esi + 0x80u)));  // 000BFA5F fld [esi+0x80]
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000BFA65 fmul [esi+0x68]
    c.ecx = R32(c.esi + 0x68u);  // 000BFA68 mov ecx, [esi+0x68]
    Push(c, c.ecx);  // 000BFA6B push ecx
    W32(c.esi + 0x6Cu, c.ecx);  // 000BFA6C mov [esi+0x6C], ecx
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000BFA6F faddp st1, st0
    c.ecx = c.esi;  // 000BFA71 mov ecx, esi
    { uint32_t ea = (uint32_t)(c.esi + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000BFA73 fsub [esi+0x78]
    { uint32_t ea = (uint32_t)(c.esi + 0x70u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BFA76 fst [esi+0x70]
    { uint32_t ea = (uint32_t)(c.esi + 0x84u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000BFA79 fdiv [esi+0x84]
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 000BFA7F fsubr [esi+0x68]
    FstpF(c, c.esp);  // 000BFA82 fstp [esp]
    CallAt(c, 0x000BEF00, 0x000BFA8A);  // 000BFA85 call 0x000BEF00
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BFA8A fst [esi+0x68]
    c.edx = c.esp + 0x4u;  // 000BFA8D lea edx, [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esi + 0x6Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000BFA91 fsub [esi+0x6C]
    Push(c, c.edx);  // 000BFA94 push edx
    c.ecx = c.esi;  // 000BFA95 mov ecx, esi
    FstpF(c, c.esp + 0x8u);  // 000BFA97 fstp [esp+0x08]
    CallAt(c, 0x000BF960, 0x000BFAA0);  // 000BFA9B call 0x000BF960
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 000BFAA0 mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_000BFACB;  // 000BFAA6 jz 0x000BFACB
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 000BFAA8 movss xmm0, dword ptr [esi+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x6Cu);  // 000BFAAD subss xmm0, [esi+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x84u);  // 000BFAB2 mulss xmm0, [esi+0x84]
    c.eax = R32(c.esp + 0xCu);  // 000BFABA mov eax, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 000BFABE mulss xmm0, xmm0
    if (!(c.xmm[0].f[0] > F(c.eax))) goto loc_000BFACB;  // 000BFAC5 jbe 0x000BFACB
    W32(c.eax, c.xmm[0].u[0]);  // 000BFAC7 movss [eax], xmm0
loc_000BFACB:
    c.esi = Pop(c);  // 000BFACB pop esi
    c.ecx = Pop(c);  // 000BFACC pop ecx
    return Ret(c, 0x8);  // 000BFACD ret 0x08
}

// PhysContact_SolveFrictionImpulse (000BFAD0): a contact's friction impulse (from 0xBC770) solved, clamped (PhysConstraint_ClampImpulse) and applied (0xBF960) (x87)
void PhysContact_SolveFrictionImpulse(X86Context& c) {
    Push(c, c.esi);  // 000BFAD0 push esi
    Push(c, c.edi);  // 000BFAD1 push edi
    c.esi = c.ecx;  // 000BFAD2 mov esi, ecx
    CallAt(c, 0x000BC770, 0x000BFAD9);  // 000BFAD4 call 0x000BC770
    { uint32_t ea = (uint32_t)(c.esi + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 000BFAD9 fsubr [esi+0x78]
    c.eax = R32(c.esi + 0x9Cu);  // 000BFADC mov eax, [esi+0x9C]
    c.edx = R32(c.esp + 0xCu);  // 000BFAE2 mov edx, [esp+0x0C]
    FstpF(c, c.esi + 0x78u);  // 000BFAE6 fstp [esi+0x78]
    c.ecx = R32(c.eax);  // 000BFAE9 mov ecx, [eax]
    if (c.ecx == c.edx) {  // 000BFAED jnz 0x000BFAF9
        c.ecx = R32(0x90A85Cu);  // 000BFAEF mov ecx, [0x0090A85C]
        if (c.ecx == 0) goto loc_000BFB01;  // 000BFAF7 jz 0x000BFB01
    }
    c.xmm[0] = X86Xmm{};  // 000BFAF9 xorps xmm0, xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000BFAFC movss [eax+0x04], xmm0
loc_000BFB01:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 000BFB01 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 000BFB06 mulss xmm0, [esp+0x10]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000BFB0C movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 000BFB12 mov edx, [esp+0x0C]
    c.edi = c.esi + 0x68u;  // 000BFB16 lea edi, [esi+0x68]
    Push(c, c.edx);  // 000BFB19 push edx
    c.ecx = c.esi;  // 000BFB1A mov ecx, esi
    W32(c.edi, c.xmm[0].u[0]);  // 000BFB1C movss [edi], xmm0
    CallAt(c, 0x000BEF00, 0x000BFB25);  // 000BFB20 call 0x000BEF00
    FstpF(c, c.edi);  // 000BFB25 fstp [edi]
    Push(c, c.edi);  // 000BFB27 push edi
    c.ecx = c.esi;  // 000BFB28 mov ecx, esi
    CallAt(c, 0x000BF960, 0x000BFB2F);  // 000BFB2A call 0x000BF960
    c.edi = Pop(c);  // 000BFB2F pop edi
    c.esi = Pop(c);  // 000BFB30 pop esi
    return Ret(c, 0x8);  // 000BFB31 ret 0x08
}

// PhysContact_ApplyImpulse (000BFF80): a contact's impulse direction (+0x40, +0x50) times the argument added to the velocities of its bodies (+0x8C, +0x90 when set)
void PhysContact_ApplyImpulse(X86Context& c) {
    Push(c, c.ebp);  // 000BFF80 push ebp
    c.ebp = c.esp;  // 000BFF81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BFF83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 000BFF86 sub esp, 0x18
    c.eax = R32(c.ecx + 0x8Cu);  // 000BFF89 mov eax, [ecx+0x8C]
    c.edx = R32(c.ebp + 0x8u);  // 000BFF8F mov edx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.ecx + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFF92 movaps xmm1, [ecx+0x40]
    LoadSS(c, 0, R32(c.edx));  // 000BFF96 movss xmm0, dword ptr [edx]
    Push(c, c.esi);  // 000BFF9A push esi
    c.eax = c.eax + 0x20u;  // 000BFF9B add eax, 0x20
    Push(c, c.edi);  // 000BFF9E push edi
    c.esi = c.eax;  // 000BFF9F mov esi, eax
    c.edi = R32(c.esi);  // 000BFFA1 mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 000BFFA3 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 000BFFA7 mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000BFFAA mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 000BFFAE mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000BFFB1 mov esi, [esi+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BFFB4 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFFB8 mulps xmm0, xmm1
    W32(c.esp + 0x18u, c.edi);  // 000BFFBB mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.esi);  // 000BFFBF mov [esp+0x1C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFFC3 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BFFC8 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFFCB movaps [eax], xmm1
    c.eax = R32(c.ecx + 0x90u);  // 000BFFCE mov eax, [ecx+0x90]
    if (c.eax != 0) {  // 000BFFD6 jz 0x000BFFF2
        { uint32_t ea = (uint32_t)(c.ecx + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFFD8 movaps xmm1, [ecx+0x50]
        LoadSS(c, 0, R32(c.edx));  // 000BFFDC movss xmm0, dword ptr [edx]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BFFE0 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFFE4 mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFFE7 movaps xmm1, [eax+0x20]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFFEB subps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.eax + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFFEE movaps [eax+0x20], xmm1
    }
    c.edi = Pop(c);  // 000BFFF2 pop edi
    c.esi = Pop(c);  // 000BFFF3 pop esi
    c.esp = c.ebp;  // 000BFFF4 mov esp, ebp
    c.ebp = Pop(c);  // 000BFFF6 pop ebp
    return Ret(c, 0x4);  // 000BFFF7 ret 0x04
}

// PhysContactMatch_DistanceSq (000C2D10): the sum of the squared distances between the three points (+0x10, +0x20, +0x30) of two contact matches, on the x87 stack
void PhysContactMatch_DistanceSq(X86Context& c) {
    Push(c, c.ebp);  // 000C2D10 push ebp
    c.ebp = c.esp;  // 000C2D11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C2D13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000C2D16 sub esp, 0x10
    c.eax = R32(c.ebp + 0x8u);  // 000C2D19 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C2D1C movaps xmm1, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C2D20 movaps xmm0, [ecx+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000C2D24 subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C2D27 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000C2D2A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000C2D2D shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000C2D31 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000C2D34 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000C2D38 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000C2D3C movaps xmm2, [eax+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000C2D40 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C2D44 movaps xmm1, [ecx+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000C2D48 subps xmm1, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000C2D4B mulps xmm1, xmm1
    c.xmm[2] = c.xmm[1];  // 000C2D4E movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000C2D51 shufps xmm2, xmm1, 0xAA
    c.xmm[3] = c.xmm[1];  // 000C2D55 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000C2D58 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 000C2D5C addss xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C2D60 movaps xmm3, [eax+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000C2D64 addss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000C2D68 movaps xmm2, [ecx+0x20]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000C2D6C subps xmm2, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000C2D6F mulps xmm2, xmm2
    c.xmm[3] = c.xmm[2];  // 000C2D72 movaps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 000C2D75 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000C2D78 shufps xmm3, xmm2, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000C2D7C shufps xmm4, xmm2, 0x55
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 000C2D80 addss xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 000C2D84 addss xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 000C2D88 addss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 000C2D8C addss xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000C2D90 movaps [esp], xmm2
    x87_push(c, double(F(c.esp)));  // 000C2D94 fld [esp]
    c.esp = c.ebp;  // 000C2D97 mov esp, ebp
    c.ebp = Pop(c);  // 000C2D99 pop ebp
    return Ret(c, 0x4);  // 000C2D9A ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(00029CE0) { decomp::PhysRagdoll_InitState(ctx); }
DECOMP_FUNC(00029D50) { decomp::Ragdoll_AddForce(ctx); }
DECOMP_FUNC(00029DA0) { decomp::Ragdoll_AddForceAtPoint(ctx); }
DECOMP_FUNC(0002A5D0) { decomp::RagdollCapsule_UpdateWorldPoints(ctx); }
DECOMP_FUNC(0002AD30) { decomp::PhysContact_ComputeBias_2(ctx); }
DECOMP_FUNC(0002ADE0) { decomp::PhysWorld_AllocContact(ctx); }
DECOMP_FUNC(0002AE40) { decomp::PhysContacts_Add(ctx); }
DECOMP_FUNC(0002AEC0) { decomp::PhysContactSet_AddPoint(ctx); }
DECOMP_FUNC(0002B3A0) { decomp::RagdollSlotPool50_Reset(ctx); }
DECOMP_FUNC(0002B500) { decomp::RagdollCapsulePairPool_Reset(ctx); }
DECOMP_FUNC(000ACD00) { decomp::PhysSphere_Support(ctx); }
DECOMP_FUNC(000ACD80) { decomp::PhysBox_Support(ctx); }
DECOMP_FUNC(000B31F0) { decomp::PhysRagdoll_UpdateLaunchToTarget(ctx); }
DECOMP_FUNC(000B3240) { decomp::PhysRagdoll_GetCenterOfMass(ctx); }
DECOMP_FUNC(000B3300) { decomp::PhysRagdoll_AddBodyForceAtPoint(ctx); }
DECOMP_FUNC(000B3640) { decomp::PhysRagdoll_DestroyObjects(ctx); }
DECOMP_FUNC(000B3690) { decomp::PhysRagdoll_WriteBodiesToPose(ctx); }
DECOMP_FUNC(000B36E0) { decomp::PhysRagdoll_PoseToBodies(ctx); }
DECOMP_FUNC(000B38D0) { decomp::PhysRagdoll_AddBodyForce(ctx); }
DECOMP_FUNC(000B3F90) { decomp::PhysRagdoll_AddAttachedObject(ctx); }
DECOMP_FUNC(000B4860) { decomp::PhysWorld_AllocConstraint(ctx); }
DECOMP_FUNC(000B4B40) { decomp::PhysWorld_AllocConstraint1B0(ctx); }
DECOMP_FUNC(000B59C0) { decomp::PhysConstraintPoolD0_Reset(ctx); }
DECOMP_FUNC(000B5A00) { decomp::PhysPairTree_RotateRight(ctx); }
DECOMP_FUNC(000B5A50) { decomp::PhysPairTree_RotateLeft(ctx); }
DECOMP_FUNC(000B5FE0) { decomp::PhysConstraintPool_Alloc(ctx); }
DECOMP_FUNC(000B6040) { decomp::PhysConstraintPool28c_Alloc(ctx); }
DECOMP_FUNC(000B6510) { decomp::PhysConstraint_SetAnchors(ctx); }
DECOMP_FUNC(000B7370) { decomp::PhysWorld_AllocContactC0(ctx); }
DECOMP_FUNC(000B74F0) { decomp::PhysConstraint_SetPoints(ctx); }
DECOMP_FUNC(000B7580) { decomp::PhysCone_SetAxisAngle(ctx); }
DECOMP_FUNC(000B75D0) { decomp::PhysDir_SetNormalized(ctx); }
DECOMP_FUNC(000B8810) { decomp::PhysContact_ComputeBias(ctx); }
DECOMP_FUNC(000B8BA0) { decomp::PhysBody_Translate(ctx); }
DECOMP_FUNC(000B8C00) { decomp::PhysBody_ComputeScaledInertia(ctx); }
DECOMP_FUNC(000B8CB0) { decomp::PhysWorld_AddContact140(ctx); }
DECOMP_FUNC(000B92A0) { decomp::PhysConstraint_SetPoints_2(ctx); }
DECOMP_FUNC(000B9340) { decomp::PhysSpring_Init(ctx); }
DECOMP_FUNC(000B9460) { decomp::PhysConstraint_InitFrame(ctx); }
DECOMP_FUNC(000B95C0) { decomp::PhysConstraint_AddWorldContact(ctx); }
DECOMP_FUNC(000BA9D0) { decomp::PhysBody_WorldToRelative(ctx); }
DECOMP_FUNC(000BBCE0) { decomp::PhysBody_SetInertia(ctx); }
DECOMP_FUNC(000BBDE0) { decomp::PhysObject1c0_Init(ctx); }
DECOMP_FUNC(000BC710) { decomp::PhysContact_GetNormalVelocityB(ctx); }
DECOMP_FUNC(000BCC60) { decomp::PhysContact_TripleProductNeg(ctx); }
DECOMP_FUNC(000BEE70) { decomp::PhysConstraint_CheckLimit(ctx); }
DECOMP_FUNC(000BEF00) { decomp::PhysConstraint_ClampImpulse(ctx); }
DECOMP_FUNC(000BF4B0) { decomp::PhysConstraintPool30_Destroy(ctx); }
DECOMP_FUNC(000BFA50) { decomp::PhysContact_SolveRestitutionImpulse(ctx); }
DECOMP_FUNC(000BFAD0) { decomp::PhysContact_SolveFrictionImpulse(ctx); }
DECOMP_FUNC(000BFF80) { decomp::PhysContact_ApplyImpulse(ctx); }
DECOMP_FUNC(000C2D10) { decomp::PhysContactMatch_DistanceSq(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: joints, forces, ragdoll bones and the vehicle body.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Phys_JointEntitiesAtPoints (00225DB0): joins two entities' bodies by a ball joint at the given points (PhysWorld_AllocConstraint)
void Phys_JointEntitiesAtPoints(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00225DB0 push ebp
    c.ebp = c.esp;  // 00225DB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00225DB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 00225DB6 sub esp, 0x28
    c.eax = R32(0x8FCDE4u);  // 00225DB9 mov eax, [0x008FCDE4]
    Push(c, c.ebx);  // 00225DBE push ebx
    c.ecx = 0x8FCCF0u;  // 00225DBF mov ecx, 0x8FCCF0
    c.eax = c.eax * 4 + 0x8FCCF0u;  // 00225DC4 lea eax, [eax*4+0x8FCCF0]
    ua = c.eax; ub = c.ecx;
    Push(c, c.edi);  // 00225DCD push edi
    c.edi = R32(c.ebp + 0x8u);  // 00225DCE mov edi, [ebp+0x08]
    if (ua == ub) goto loc_00225DE5;  // 00225DD1 jz 0x00225DE5
loc_00225DD3:
    c.ebx = R32(c.ecx);  // 00225DD3 mov ebx, [ecx]
    if (R32(c.ebx + 0x4u) == c.edx) goto loc_00225EA9;  // 00225DD8 jz 0x00225EA9
    c.ecx = c.ecx + 0x4u;  // 00225DDE add ecx, 0x04
    if (c.eax != c.ecx) goto loc_00225DD3;  // 00225DE3 jnz 0x00225DD3
loc_00225DE5:
    c.edx = 0u;  // 00225DE5 xor edx, edx
loc_00225DE7:
    c.ecx = 0x8FCCF0u;  // 00225DE7 mov ecx, 0x8FCCF0
    if (c.eax == c.ecx) goto loc_00225E08;  // 00225DEE jz 0x00225E08
loc_00225DF0:
    c.edi = R32(c.ecx);  // 00225DF0 mov edi, [ecx]
    c.edi = R32(c.edi + 0x4u);  // 00225DF2 mov edi, [edi+0x04]
    if (c.edi == R32(c.ebp + 0xCu)) goto loc_00225EB3;  // 00225DF8 jz 0x00225EB3
    c.ecx = c.ecx + 0x4u;  // 00225DFE add ecx, 0x04
    if (c.eax != c.ecx) goto loc_00225DF0;  // 00225E03 jnz 0x00225DF0
    c.edi = R32(c.ebp + 0x8u);  // 00225E05 mov edi, [ebp+0x08]
loc_00225E08:
    c.eax = 0u;  // 00225E08 xor eax, eax
loc_00225E0A:
    if (c.edx == 0) goto loc_00225EA3;  // 00225E0C jz 0x00225EA3
    if (c.eax == 0) goto loc_00225EA3;  // 00225E14 jz 0x00225EA3
    c.ecx = R32(c.esi);  // 00225E1A mov ecx, [esi]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00225E1C movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x10u, c.ecx);  // 00225E22 mov [esp+0x10], ecx
    c.ecx = R32(c.esi + 0x4u);  // 00225E26 mov ecx, [esi+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00225E29 mov [esp+0x14], ecx
    c.ecx = R32(c.esi + 0x8u);  // 00225E2D mov ecx, [esi+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 00225E30 mov [esp+0x18], ecx
    c.ecx = R32(c.esi + 0xCu);  // 00225E34 mov ecx, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 00225E37 mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00225E3B movaps xmm1, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 00225E40 lea ecx, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00225E44 movups [ecx], xmm1
    c.ecx = R32(c.edi);  // 00225E47 mov ecx, [edi]
    W32(c.esp + 0x10u, c.ecx);  // 00225E49 mov [esp+0x10], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00225E4D mov ecx, [edi+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00225E50 mov [esp+0x14], ecx
    c.ecx = R32(c.edi + 0x8u);  // 00225E54 mov ecx, [edi+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 00225E57 mov [esp+0x18], ecx
    c.ecx = R32(c.edi + 0xCu);  // 00225E5B mov ecx, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 00225E5E mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00225E62 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00225E67 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00225E6D movss xmm0, dword ptr [esp+0x1C]
    c.ecx = c.esp + 0x10u;  // 00225E73 lea ecx, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00225E77 movups [ecx], xmm1
    c.ecx = R32(c.ebp + 0x14u);  // 00225E7A mov ecx, [ebp+0x14]
    Push(c, c.ecx);  // 00225E7D push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00225E7E mov ecx, [ebp+0x10]
    Push(c, c.ecx);  // 00225E81 push ecx
    c.ecx = c.esp + 0x28u;  // 00225E82 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00225E86 push ecx
    c.ecx = c.esp + 0x1Cu;  // 00225E87 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00225E8B push ecx
    Push(c, c.eax);  // 00225E8C push eax
    Push(c, c.edx);  // 00225E8D push edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00225E8E movss [esp+0x34], xmm0
    CallAt(c, 0x000B4860, 0x00225E99);  // 00225E94 call 0x000B4860
    c.esp = c.esp + 0x8u;  // 00225E99 add esp, 0x08
    c.ecx = c.eax;  // 00225E9C mov ecx, eax
    CallAt(c, 0x000B9340, 0x00225EA3);  // 00225E9E call 0x000B9340
loc_00225EA3:
    c.edi = Pop(c);  // 00225EA3 pop edi
    c.ebx = Pop(c);  // 00225EA4 pop ebx
    c.esp = c.ebp;  // 00225EA5 mov esp, ebp
    c.ebp = Pop(c);  // 00225EA7 pop ebp
    return Ret(c);  // 00225EA8 ret
loc_00225EA9:
    c.ecx = R32(c.ecx);  // 00225EA9 mov ecx, [ecx]
    c.edx = R32(c.ecx + 0x8u);  // 00225EAB mov edx, [ecx+0x08]
    goto loc_00225DE7;  // 00225EAE jmp 0x00225DE7
loc_00225EB3:
    c.eax = R32(c.ecx);  // 00225EB3 mov eax, [ecx]
    c.eax = R32(c.eax + 0x8u);  // 00225EB5 mov eax, [eax+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 00225EB8 mov edi, [ebp+0x08]
    goto loc_00225E0A;  // 00225EBB jmp 0x00225E0A
}

// Phys_JointEntityToWorld (00225EC0): joins an entity's body to the world's static body by a ball joint at a point
void Phys_JointEntityToWorld(X86Context& c) {
    Push(c, c.ebp);  // 00225EC0 push ebp
    c.ebp = c.esp;  // 00225EC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00225EC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 00225EC6 sub esp, 0x28
    c.ecx = R32(0x8FCDE4u);  // 00225EC9 mov ecx, [0x008FCDE4]
    Push(c, c.ebx);  // 00225ECF push ebx
    Push(c, c.esi);  // 00225ED0 push esi
    c.esi = c.eax;  // 00225ED1 mov esi, eax
    c.eax = 0x8FCCF0u;  // 00225ED3 mov eax, 0x8FCCF0
    c.ecx = c.ecx * 4 + 0x8FCCF0u;  // 00225ED8 lea ecx, [ecx*4+0x8FCCF0]
    if (c.ecx == c.eax) goto loc_00225F96;  // 00225EE1 jz 0x00225F96
loc_00225EE7:
    c.ebx = R32(c.eax);  // 00225EE7 mov ebx, [eax]
    if (R32(c.ebx + 0x4u) != c.esi) {  // 00225EEC jz 0x00225EFB
        c.eax = c.eax + 0x4u;  // 00225EEE add eax, 0x04
        if (c.ecx != c.eax) goto loc_00225EE7;  // 00225EF3 jnz 0x00225EE7
        c.esi = Pop(c);  // 00225EF5 pop esi
        c.ebx = Pop(c);  // 00225EF6 pop ebx
        c.esp = c.ebp;  // 00225EF7 mov esp, ebp
        c.ebp = Pop(c);  // 00225EF9 pop ebp
        return Ret(c);  // 00225EFA ret
    }
    c.eax = R32(c.eax);  // 00225EFB mov eax, [eax]
    c.esi = R32(c.eax + 0x8u);  // 00225EFD mov esi, [eax+0x08]
    if (c.esi == 0) goto loc_00225F96;  // 00225F02 jz 0x00225F96
    c.ecx = R32(c.edx);  // 00225F08 mov ecx, [edx]
    c.eax = R32(c.edx + 0x4u);  // 00225F0A mov eax, [edx+0x04]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00225F0D movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x10u, c.ecx);  // 00225F13 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00225F17 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00225F1A mov edx, [edx+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 00225F1D mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 00225F21 mov [esp+0x18], ecx
    c.ecx = R32(c.edi);  // 00225F25 mov ecx, [edi]
    W32(c.esp + 0x1Cu, c.edx);  // 00225F27 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00225F2B movaps xmm1, [esp+0x10]
    c.edx = R32(c.edi + 0x4u);  // 00225F30 mov edx, [edi+0x04]
    c.eax = c.esp + 0x20u;  // 00225F33 lea eax, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00225F37 movups [eax], xmm1
    c.eax = R32(c.edi + 0x8u);  // 00225F3A mov eax, [edi+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 00225F3D mov [esp+0x10], ecx
    c.ecx = R32(c.edi + 0xCu);  // 00225F41 mov ecx, [edi+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 00225F44 mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0xCu);  // 00225F48 mov eax, [ebp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 00225F4B mov [esp+0x14], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 00225F4F mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00225F53 movaps xmm1, [esp+0x10]
    c.ecx = R32(c.ebp + 0x8u);  // 00225F58 mov ecx, [ebp+0x08]
    Push(c, c.eax);  // 00225F5B push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00225F5C movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00225F62 movss xmm0, dword ptr [esp+0x20]
    c.edx = c.esp + 0x14u;  // 00225F68 lea edx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00225F6C movups [edx], xmm1
    Push(c, c.ecx);  // 00225F6F push ecx
    c.edx = c.esp + 0x28u;  // 00225F70 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00225F74 push edx
    c.eax = c.esp + 0x1Cu;  // 00225F75 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00225F79 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00225F7A movss [esp+0x2C], xmm0
    CallAt(c, 0x000B4030, 0x00225F85);  // 00225F80 call 0x000B4030
    Push(c, c.eax);  // 00225F85 push eax
    Push(c, c.esi);  // 00225F86 push esi
    CallAt(c, 0x000B4860, 0x00225F8C);  // 00225F87 call 0x000B4860
    c.esp = c.esp + 0x8u;  // 00225F8C add esp, 0x08
    c.ecx = c.eax;  // 00225F8F mov ecx, eax
    CallAt(c, 0x000B9340, 0x00225F96);  // 00225F91 call 0x000B9340
loc_00225F96:
    c.esi = Pop(c);  // 00225F96 pop esi
    c.ebx = Pop(c);  // 00225F97 pop ebx
    c.esp = c.ebp;  // 00225F98 mov esp, ebp
    c.ebp = Pop(c);  // 00225F9A pop ebp
    return Ret(c);  // 00225F9B ret
}

// Phys_AttachEntityToWorld (00225FA0): attaches an entity's body to the world's static body by a fixed constraint
void Phys_AttachEntityToWorld(X86Context& c) {
    Push(c, c.ebp);  // 00225FA0 push ebp
    c.ebp = c.esp;  // 00225FA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00225FA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 00225FA6 sub esp, 0x28
    c.ecx = R32(0x8FCDE4u);  // 00225FA9 mov ecx, [0x008FCDE4]
    Push(c, c.ebx);  // 00225FAF push ebx
    Push(c, c.esi);  // 00225FB0 push esi
    c.esi = c.eax;  // 00225FB1 mov esi, eax
    c.eax = 0x8FCCF0u;  // 00225FB3 mov eax, 0x8FCCF0
    c.ecx = c.ecx * 4 + 0x8FCCF0u;  // 00225FB8 lea ecx, [ecx*4+0x8FCCF0]
    if (c.ecx == c.eax) goto loc_0022606C;  // 00225FC1 jz 0x0022606C
loc_00225FC7:
    c.ebx = R32(c.eax);  // 00225FC7 mov ebx, [eax]
    if (R32(c.ebx + 0x4u) != c.esi) {  // 00225FCC jz 0x00225FDB
        c.eax = c.eax + 0x4u;  // 00225FCE add eax, 0x04
        if (c.ecx != c.eax) goto loc_00225FC7;  // 00225FD3 jnz 0x00225FC7
        c.esi = Pop(c);  // 00225FD5 pop esi
        c.ebx = Pop(c);  // 00225FD6 pop ebx
        c.esp = c.ebp;  // 00225FD7 mov esp, ebp
        c.ebp = Pop(c);  // 00225FD9 pop ebp
        return Ret(c);  // 00225FDA ret
    }
    c.eax = R32(c.eax);  // 00225FDB mov eax, [eax]
    c.esi = R32(c.eax + 0x8u);  // 00225FDD mov esi, [eax+0x08]
    if (c.esi == 0) goto loc_0022606C;  // 00225FE2 jz 0x0022606C
    c.ecx = R32(c.edx);  // 00225FE8 mov ecx, [edx]
    c.eax = R32(c.edx + 0x4u);  // 00225FEA mov eax, [edx+0x04]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00225FED movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x10u, c.ecx);  // 00225FF3 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00225FF7 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00225FFA mov edx, [edx+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 00225FFD mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 00226001 mov [esp+0x18], ecx
    c.ecx = R32(c.edi);  // 00226005 mov ecx, [edi]
    W32(c.esp + 0x1Cu, c.edx);  // 00226007 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022600B movaps xmm1, [esp+0x10]
    c.edx = R32(c.edi + 0x4u);  // 00226010 mov edx, [edi+0x04]
    c.eax = c.esp + 0x20u;  // 00226013 lea eax, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226017 movups [eax], xmm1
    c.eax = R32(c.edi + 0x8u);  // 0022601A mov eax, [edi+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 0022601D mov [esp+0x10], ecx
    c.ecx = R32(c.edi + 0xCu);  // 00226021 mov ecx, [edi+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 00226024 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 00226028 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 0022602C mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00226030 movaps xmm1, [esp+0x10]
    c.edx = c.esp + 0x10u;  // 00226035 lea edx, [esp+0x10]
    c.eax = c.esp + 0x20u;  // 00226039 lea eax, [esp+0x20]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0022603D movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00226043 movss xmm0, dword ptr [esp+0x1C]
    Push(c, c.eax);  // 00226049 push eax
    c.ecx = c.edx;  // 0022604A mov ecx, edx
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022604C movups [edx], xmm1
    Push(c, c.ecx);  // 0022604F push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00226050 movss [esp+0x24], xmm0
    CallAt(c, 0x000B4030, 0x0022605B);  // 00226056 call 0x000B4030
    Push(c, c.eax);  // 0022605B push eax
    Push(c, c.esi);  // 0022605C push esi
    CallAt(c, 0x000B47E0, 0x00226062);  // 0022605D call 0x000B47E0
    c.esp = c.esp + 0x8u;  // 00226062 add esp, 0x08
    c.ecx = c.eax;  // 00226065 mov ecx, eax
    CallAt(c, 0x000B92A0, 0x0022606C);  // 00226067 call 0x000B92A0
loc_0022606C:
    c.esi = Pop(c);  // 0022606C pop esi
    c.ebx = Pop(c);  // 0022606D pop ebx
    c.esp = c.ebp;  // 0022606E mov esp, ebp
    c.ebp = Pop(c);  // 00226070 pop ebp
    return Ret(c);  // 00226071 ret
}

// Phys_AddForceToEntityBodies (00226890): adds a force at a point to each body of an entity (PhysBody_AddForceAtPoint)
void Phys_AddForceToEntityBodies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00226890 push ebp
    c.ebp = c.esp;  // 00226891 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00226893 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 00226896 sub esp, 0x44
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 00226899 movss xmm0, dword ptr [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022689E movaps xmm1, [eax]
    Push(c, c.ebx);  // 002268A1 push ebx
    Push(c, c.esi);  // 002268A2 push esi
    Push(c, c.edi);  // 002268A3 push edi
    c.edi = R32(0x8FCDE4u);  // 002268A4 mov edi, [0x008FCDE4]
    c.esi = 0x8FCCF0u;  // 002268AA mov esi, 0x8FCCF0
    c.edi = c.edi * 4 + 0x8FCCF0u;  // 002268AF lea edi, [edi*4+0x8FCCF0]
    ua = c.edi; ub = c.esi;
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002268B8 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002268BC mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002268BF movaps [esp+0x40], xmm0
    if (ua == ub) goto loc_0022693A;  // 002268C4 jz 0x0022693A
    c.ebx = R32(c.ebp + 0x14u);  // 002268C6 mov ebx, [ebp+0x14]
    c.esp = c.esp;  // 002268C9 lea esp, [esp]
loc_002268D0:
    c.eax = R32(c.esi);  // 002268D0 mov eax, [esi]
    c.ecx = R32(c.ebp + 0x8u);  // 002268D2 mov ecx, [ebp+0x08]
    if (R32(c.eax + 0x4u) == c.ecx) {  // 002268D8 jnz 0x00226933
        c.edx = R32(c.ebp + 0xCu);  // 002268DA mov edx, [ebp+0x0C]
        c.ecx = R32(c.edx);  // 002268DD mov ecx, [edx]
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002268DF movss xmm0, dword ptr [esp+0x2C]
        W32(c.esp + 0x10u, c.ecx);  // 002268E5 mov [esp+0x10], ecx
        c.ecx = R32(c.edx + 0x4u);  // 002268E9 mov ecx, [edx+0x04]
        W32(c.esp + 0x14u, c.ecx);  // 002268EC mov [esp+0x14], ecx
        c.ecx = R32(c.edx + 0x8u);  // 002268F0 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 002268F3 mov edx, [edx+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 002268F6 mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 002268FA mov [esp+0x1C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002268FE movaps xmm1, [esp+0x10]
        c.ecx = c.esp + 0x20u;  // 00226903 lea ecx, [esp+0x20]
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226907 movups [ecx], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022690A movaps xmm1, [esp+0x40]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0022690F movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00226915 movss xmm0, dword ptr [esp+0x3C]
        c.edx = c.esp + 0x30u;  // 0022691B lea edx, [esp+0x30]
        Push(c, c.ebx);  // 0022691F push ebx
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226920 movups [edx], xmm1
        Push(c, c.ecx);  // 00226923 push ecx
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00226924 movss [esp+0x44], xmm0
        c.ecx = R32(c.eax + 0x8u);  // 0022692A mov ecx, [eax+0x08]
        Push(c, c.edx);  // 0022692D push edx
        CallAt(c, 0x000BBD30, 0x00226933);  // 0022692E call 0x000BBD30
    }
    c.esi = c.esi + 0x4u;  // 00226933 add esi, 0x04
    if (c.esi != c.edi) goto loc_002268D0;  // 00226938 jnz 0x002268D0
loc_0022693A:
    c.edi = Pop(c);  // 0022693A pop edi
    c.esi = Pop(c);  // 0022693B pop esi
    c.ebx = Pop(c);  // 0022693C pop ebx
    c.esp = c.ebp;  // 0022693D mov esp, ebp
    c.ebp = Pop(c);  // 0022693F pop ebp
    return Ret(c);  // 00226940 ret
}

// Ragdoll_ShiftBoneMatrices (0022C760): keeps the ragdoll's 10 bone matrices as the previous ones and reads the current from the model (identity without one), then shifts the origin and angles likewise
void Ragdoll_ShiftBoneMatrices(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0022C760 push ebp
    c.ebp = c.esp;  // 0022C761 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022C763 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x94u;  // 0022C766 sub esp, 0x94
    c.eax = R32(c.ebp + 0x8u);  // 0022C76C mov eax, [ebp+0x08]
    Push(c, c.ebx);  // 0022C76F push ebx
    Push(c, c.esi);  // 0022C770 push esi
    c.ecx = c.eax + 0x550u;  // 0022C771 lea ecx, [eax+0x550]
    Push(c, c.edi);  // 0022C777 push edi
    W32(c.eax + 0x564u, c.xmm[0].u[0]);  // 0022C778 movss [eax+0x564], xmm0
    c.ebx = c.eax + 0x10u;  // 0022C780 lea ebx, [eax+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 0022C783 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, 0xAu);  // 0022C787 mov dword ptr [esp+0x1C], 0x0A
loc_0022C790:
    c.edx = R32(c.esp + 0x18u);  // 0022C790 mov edx, [esp+0x18]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));  // 0022C794 movsx edx, word ptr [edx]
    c.edi = c.ebx + 0x280u;  // 0022C797 lea edi, [ebx+0x280]
    c.ecx = 0x10u;  // 0022C79D mov ecx, 0x10
    c.esi = c.ebx;  // 0022C7A2 mov esi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 0022C7A4 rep movsd
    c.ecx = R32(c.eax);  // 0022C7A6 mov ecx, [eax]
    c.ecx = R32(c.ecx + 0x22Cu);  // 0022C7A8 mov ecx, [ecx+0x22C]
    if (c.ecx == 0) {  // 0022C7B0 jnz 0x0022C7C8
        c.eax = c.esp + 0x60u;  // 0022C7B2 lea eax, [esp+0x60]
        Push(c, c.eax);  // 0022C7B6 push eax
        CallAt(c, 0x0001C140, 0x0022C7BC);  // 0022C7B7 call 0x0001C140
        c.eax = R32(c.ebp + 0x8u);  // 0022C7BC mov eax, [ebp+0x08]
        c.esp = c.esp + 0x4u;  // 0022C7BF add esp, 0x04
        c.esi = c.esp + 0x60u;  // 0022C7C2 lea esi, [esp+0x60]
        goto loc_0022C7D2;  // 0022C7C6 jmp 0x0022C7D2
    }
    c.ecx = R32(c.ecx + 0x20u);  // 0022C7C8 mov ecx, [ecx+0x20]
    c.edx = c.edx << 6u;  // 0022C7CB shl edx, 0x06
    c.esi = c.ecx + c.edx * 1 + 0x30u;  // 0022C7CE lea esi, [ecx+edx*1+0x30]
loc_0022C7D2:
    c.edi = c.esp + 0x20u;  // 0022C7D2 lea edi, [esp+0x20]
    c.ecx = 0x10u;  // 0022C7D6 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 0022C7DB rep movsd
    c.edi = c.ebx;  // 0022C7DD mov edi, ebx
    c.ecx = 0x10u;  // 0022C7DF mov ecx, 0x10
    c.esi = c.esp + 0x20u;  // 0022C7E4 lea esi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 0022C7E8 rep movsd
    c.esi = R32(c.esp + 0x18u);  // 0022C7EA mov esi, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0022C7EE mov ecx, [esp+0x1C]
    c.esi = c.esi + 0x2u;  // 0022C7F2 add esi, 0x02
    c.ebx = c.ebx + 0x40u;  // 0022C7F5 add ebx, 0x40
    c.ecx = c.ecx - 1u;  // 0022C7F8 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.esi);  // 0022C7F9 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.ecx);  // 0022C7FD mov [esp+0x1C], ecx
    if (ua != 0) goto loc_0022C790;  // 0022C801 jnz 0x0022C790
    c.ecx = c.eax + 0x520u;  // 0022C803 lea ecx, [eax+0x520]
    c.edx = c.eax + 0x540u;  // 0022C809 lea edx, [eax+0x540]
    c.esi = c.ecx;  // 0022C80F mov esi, ecx
    c.edi = R32(c.esi);  // 0022C811 mov edi, [esi]
    W32(c.edx, c.edi);  // 0022C813 mov [edx], edi
    c.edi = R32(c.esi + 0x4u);  // 0022C815 mov edi, [esi+0x04]
    W32(c.edx + 0x4u, c.edi);  // 0022C818 mov [edx+0x04], edi
    c.edi = R32(c.esi + 0x8u);  // 0022C81B mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0022C81E mov esi, [esi+0x0C]
    W32(c.edx + 0x8u, c.edi);  // 0022C821 mov [edx+0x08], edi
    W32(c.edx + 0xCu, c.esi);  // 0022C824 mov [edx+0x0C], esi
    c.edx = c.eax + 0x510u;  // 0022C827 lea edx, [eax+0x510]
    c.esi = c.eax + 0x530u;  // 0022C82D lea esi, [eax+0x530]
    c.eax = R32(c.eax);  // 0022C833 mov eax, [eax]
    c.edi = c.edx;  // 0022C835 mov edi, edx
    c.ebx = R32(c.edi);  // 0022C837 mov ebx, [edi]
    W32(c.esi, c.ebx);  // 0022C839 mov [esi], ebx
    c.ebx = R32(c.edi + 0x4u);  // 0022C83B mov ebx, [edi+0x04]
    W32(c.esi + 0x4u, c.ebx);  // 0022C83E mov [esi+0x04], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0022C841 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0022C844 mov edi, [edi+0x0C]
    W32(c.esi + 0x8u, c.ebx);  // 0022C847 mov [esi+0x08], ebx
    W32(c.esi + 0xCu, c.edi);  // 0022C84A mov [esi+0x0C], edi
    c.esi = c.eax + 0x140u;  // 0022C84D lea esi, [eax+0x140]
    c.edi = R32(c.esi);  // 0022C853 mov edi, [esi]
    W32(c.ecx, c.edi);  // 0022C855 mov [ecx], edi
    c.edi = R32(c.esi + 0x4u);  // 0022C857 mov edi, [esi+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 0022C85A mov [ecx+0x04], edi
    c.edi = R32(c.esi + 0x8u);  // 0022C85D mov edi, [esi+0x08]
    W32(c.ecx + 0x8u, c.edi);  // 0022C860 mov [ecx+0x08], edi
    c.esi = R32(c.esi + 0xCu);  // 0022C863 mov esi, [esi+0x0C]
    W32(c.ecx + 0xCu, c.esi);  // 0022C866 mov [ecx+0x0C], esi
    c.eax = c.eax + 0x150u;  // 0022C869 add eax, 0x150
    c.ecx = R32(c.eax);  // 0022C86E mov ecx, [eax]
    W32(c.edx, c.ecx);  // 0022C870 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0022C872 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0022C875 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022C878 mov ecx, [eax+0x08]
    c.edi = Pop(c);  // 0022C87B pop edi
    W32(c.edx + 0x8u, c.ecx);  // 0022C87C mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 0022C87F mov eax, [eax+0x0C]
    c.esi = Pop(c);  // 0022C882 pop esi
    W32(c.edx + 0xCu, c.eax);  // 0022C883 mov [edx+0x0C], eax
    c.ebx = Pop(c);  // 0022C886 pop ebx
    c.esp = c.ebp;  // 0022C887 mov esp, ebp
    c.ebp = Pop(c);  // 0022C889 pop ebp
    return Ret(c, 0x4);  // 0022C88A ret 0x04
}

// Ragdoll_BindBones (0022C910): finds the ragdoll's bones in the model (DObj_FindBoneIndex2) and reads their world matrices
void Ragdoll_BindBones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0022C910 push ebp
    c.ebp = c.esp;  // 0022C911 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022C913 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 0022C916 sub esp, 0x54
    LoadSS(c, 0, R32(0x83F0CCu));  // 0022C919 movss xmm0, dword ptr [0x0083F0CC]
    Push(c, c.ebx);  // 0022C921 push ebx
    Push(c, c.esi);  // 0022C922 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0022C923 mov esi, [ebp+0x08]
    Push(c, c.edi);  // 0022C926 push edi
    c.ecx = c.esi + 0x10u;  // 0022C927 lea ecx, [esi+0x10]
    c.edi = c.esi + 0x550u;  // 0022C92A lea edi, [esi+0x550]
    W32(c.esi, c.eax);  // 0022C930 mov [esi], eax
    W32(c.esi + 0x564u, c.xmm[0].u[0]);  // 0022C932 movss [esi+0x564], xmm0
    W8(c.esp + 0x17u, uint8_t(0x1u));  // 0022C93A mov byte ptr [esp+0x17], 0x01
    c.ebx = 0x8DB38Cu;  // 0022C93F mov ebx, 0x8DB38C
    W32(c.esp + 0x18u, c.ecx);  // 0022C944 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edi);  // 0022C948 mov [esp+0x1C], edi
    c.esp = c.esp;  // 0022C94C lea esp, [esp]
loc_0022C950:
    c.edx = R32(c.esi);  // 0022C950 mov edx, [esi]
    c.ecx = R32(c.ebx - 0x4u);  // 0022C952 mov ecx, [ebx-0x04]
    c.eax = R32(c.edx + 0x22Cu);  // 0022C955 mov eax, [edx+0x22C]
    Push(c, c.ecx);  // 0022C95B push ecx
    Push(c, c.eax);  // 0022C95C push eax
    CallAt(c, 0x0023A340, 0x0022C962);  // 0022C95D call 0x0023A340
    ua = (c.eax & 0xFFFF);
    W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 0022C965 mov word ptr [edi], ax
    if (int16_t(ua) < 0) {  // 0022C968 jnl 0x0022C98E
        c.edx = R32(c.esp + 0x18u);  // 0022C96A mov edx, [esp+0x18]
        c.edx = c.edx + 0x280u;  // 0022C96E add edx, 0x280
        Push(c, c.edx);  // 0022C974 push edx
        W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 0022C975 mov byte ptr [esp+0x1B], 0x00
        CallAt(c, 0x0001C140, 0x0022C97F);  // 0022C97A call 0x0001C140
        c.eax = R32(c.esp + 0x1Cu);  // 0022C97F mov eax, [esp+0x1C]
        Push(c, c.eax);  // 0022C983 push eax
        CallAt(c, 0x0001C140, 0x0022C989);  // 0022C984 call 0x0001C140
        c.esp = c.esp + 0x8u;  // 0022C989 add esp, 0x08
        goto loc_0022C9C9;  // 0022C98C jmp 0x0022C9C9
    }
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0022C98E movsx ecx, ax
    W32(c.ebx, c.ecx);  // 0022C991 mov [ebx], ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi)))));  // 0022C993 movsx ecx, word ptr [edi]
    c.eax = R32(c.esi);  // 0022C996 mov eax, [esi]
    c.edx = c.esp + 0x20u;  // 0022C998 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0022C99C push edx
    CallAt(c, 0x002D6800, 0x0022C9A2);  // 0022C99D call 0x002D6800
    c.edi = R32(c.esp + 0x18u);  // 0022C9A2 mov edi, [esp+0x18]
    c.edi = c.edi + 0x280u;  // 0022C9A6 add edi, 0x280
    c.ecx = 0x10u;  // 0022C9AC mov ecx, 0x10
    c.esi = c.eax;  // 0022C9B1 mov esi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0022C9B3 rep movsd
    c.edi = R32(c.esp + 0x18u);  // 0022C9B5 mov edi, [esp+0x18]
    c.ecx = 0x10u;  // 0022C9B9 mov ecx, 0x10
    c.esi = c.eax;  // 0022C9BE mov esi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0022C9C0 rep movsd
    c.edi = R32(c.esp + 0x1Cu);  // 0022C9C2 mov edi, [esp+0x1C]
    c.esi = R32(c.ebp + 0x8u);  // 0022C9C6 mov esi, [ebp+0x08]
loc_0022C9C9:
    c.ecx = R32(c.esp + 0x18u);  // 0022C9C9 mov ecx, [esp+0x18]
    c.edi = c.edi + 0x2u;  // 0022C9CD add edi, 0x02
    c.ebx = c.ebx + 0x8u;  // 0022C9D0 add ebx, 0x08
    c.ecx = c.ecx + 0x40u;  // 0022C9D3 add ecx, 0x40
    ua = c.ebx; ub = 0x8DB3DCu;
    W32(c.esp + 0x1Cu, c.edi);  // 0022C9DC mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ecx);  // 0022C9E0 mov [esp+0x18], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0022C950;  // 0022C9E4 jl 0x0022C950
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x17u)));  // 0022C9EA mov al, byte ptr [esp+0x17]
    c.edi = Pop(c);  // 0022C9EE pop edi
    c.esi = Pop(c);  // 0022C9EF pop esi
    c.ebx = Pop(c);  // 0022C9F0 pop ebx
    c.esp = c.ebp;  // 0022C9F1 mov esp, ebp
    c.ebp = Pop(c);  // 0022C9F3 pop ebp
    return Ret(c, 0x4);  // 0022C9F4 ret 0x04
}

// PhysVehicle_CreateBody (0022D650): creates a vehicle's physics body: writes its wheel bones, takes the model's bounds centre, allocates the body (PhysWorld_AllocBody) and sets it up
void PhysVehicle_CreateBody(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0022D650 push ebp
    c.ebp = c.esp;  // 0022D651 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022D653 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 0022D656 sub esp, 0x64
    Push(c, c.ebx);  // 0022D659 push ebx
    Push(c, c.esi);  // 0022D65A push esi
    c.esi = R32(c.ebp + 0x8u);  // 0022D65B mov esi, [ebp+0x08]
    c.ecx = R32(c.esi + 0x440u);  // 0022D65E mov ecx, [esi+0x440]
    Push(c, c.edi);  // 0022D664 push edi
    c.eax = c.esp + 0x30u;  // 0022D665 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0022D669 push eax
    Push(c, c.ecx);  // 0022D66A push ecx
    CallAt(c, 0x002DE120, 0x0022D670);  // 0022D66B call 0x002DE120
    c.eax = R32(c.esi + 0x450u);  // 0022D670 mov eax, [esi+0x450]
    c.eax = c.eax & 0xFFFFFFFEu;  // 0022D676 and eax, 0xFFFFFFFE
    c.ebx = c.eax;  // 0022D679 mov ebx, eax
    W32(c.esi + 0x450u, c.eax);  // 0022D67B mov [esi+0x450], eax
    c.ebx = c.ebx | 0x4u;  // 0022D681 or ebx, 0x04
    c.eax = c.esi;  // 0022D684 mov eax, esi
    W32(c.esi + 0x450u, c.ebx);  // 0022D686 mov [esi+0x450], ebx
    CallAt(c, 0x002257F0, 0x0022D691);  // 0022D68C call 0x002257F0
    c.edx = R32(c.esi + 0x440u);  // 0022D691 mov edx, [esi+0x440]
    c.eax = R32(c.edx + 0x22Cu);  // 0022D697 mov eax, [edx+0x22C]
    c.eax = R32(c.eax + 0x38u);  // 0022D69D mov eax, [eax+0x38]
    LoadSS(c, 0, R32(0x83EB24u));  // 0022D6A0 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = c.eax;  // 0022D6A8 mov ecx, eax
    c.edx = R32(c.ecx);  // 0022D6AA mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 0022D6AC mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022D6B0 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0022D6B3 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022D6B7 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022D6BA mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x10u;  // 0022D6BD add eax, 0x10
    W32(c.esp + 0x18u, c.edx);  // 0022D6C0 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 0022D6C4 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0022D6C6 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0022D6CA mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022D6CD movaps xmm1, [esp+0x10]
    W32(c.esp + 0x20u, c.edx);  // 0022D6D2 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0022D6D6 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022D6D9 mov eax, [eax+0x0C]
    W32(c.esp + 0x24u, c.ecx);  // 0022D6DC mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 0022D6E0 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0022D6E4 mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022D6E8 movaps xmm2, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022D6ED addps xmm2, xmm1
    c.ecx = c.esp + 0x30u;  // 0022D6F0 lea ecx, [esp+0x30]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022D6F4 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[2];  // 0022D6F8 movaps xmm1, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022D6FB mulps xmm1, xmm0
    Push(c, c.ecx);  // 0022D6FE push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022D6FF movaps [esp+0x24], xmm1
    CallAt(c, 0x0001C140, 0x0022D709);  // 0022D704 call 0x0001C140
    c.eax = R32(0x8FCDE4u);  // 0022D709 mov eax, [0x008FCDE4]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D70E movaps xmm0, [0x0082E0B0]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0022D715 xorps xmm0, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0022D71A add esp, 0x04
    ua = c.eax; ub = 0x1Eu;
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022D720 movaps [esp+0x60], xmm0
    if (int32_t(ua) >= int32_t(ub)) {  // 0022D725 jl 0x0022D72B
        c.ebx = 0u;  // 0022D727 xor ebx, ebx
        goto loc_0022D738;  // 0022D729 jmp 0x0022D738
    }
    c.ebx = R32(c.eax * 4 + 0x8FCCF0u);  // 0022D72B mov ebx, [eax*4+0x8FCCF0]
    c.eax = c.eax + 1u;  // 0022D732 inc eax
    W32(0x8FCDE4u, c.eax);  // 0022D733 mov [0x008FCDE4], eax
loc_0022D738:
    W32(c.esi + 0x444u, c.ebx);  // 0022D738 mov [esi+0x444], ebx
    CallAt(c, 0x000B47B0, 0x0022D743);  // 0022D73E call 0x000B47B0
    c.esi = R32(c.esi + 0x440u);  // 0022D743 mov esi, [esi+0x440]
    c.ecx = R32(c.esp + 0x20u);  // 0022D749 mov ecx, [esp+0x20]
    c.xmm[0] = X86Xmm{};  // 0022D74D xorps xmm0, xmm0
    W32(c.ebx + 0x8u, c.eax);  // 0022D750 mov [ebx+0x08], eax
    c.edx = c.esi;  // 0022D753 mov edx, esi
    c.edx = c.edx + 0x160u;  // 0022D755 add edx, 0x160
    W32(c.ebx + 0xCu, c.edx);  // 0022D75B mov [ebx+0x0C], edx
    c.edx = R32(c.esp + 0x24u);  // 0022D75E mov edx, [esp+0x24]
    c.eax = c.ebx + 0x20u;  // 0022D762 lea eax, [ebx+0x20]
    W32(c.eax, c.ecx);  // 0022D765 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0022D767 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0022D76B mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0022D76E mov edx, [esp+0x2C]
    W32(c.eax + 0x8u, c.ecx);  // 0022D772 mov [eax+0x08], ecx
    W32(c.ebx, c.esi);  // 0022D775 mov [ebx], esi
    W32(c.ebx + 0x4u, c.esi);  // 0022D777 mov [ebx+0x04], esi
    W32(c.eax + 0xCu, c.edx);  // 0022D77A mov [eax+0x0C], edx
    c.eax = R32(c.ebp + 0x8u);  // 0022D77D mov eax, [ebp+0x08]
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 0022D780 movss [ebx+0x10], xmm0
    W32(c.ebx + 0x40u, 0x0u);  // 0022D785 mov dword ptr [ebx+0x40], 0x00
    W32(c.ebx + 0x48u, 0x0u);  // 0022D78C mov dword ptr [ebx+0x48], 0x00
    c.edi = c.ebx + 0x70u;  // 0022D793 lea edi, [ebx+0x70]
    c.ecx = 0x10u;  // 0022D796 mov ecx, 0x10
    c.esi = c.esp + 0x30u;  // 0022D79B lea esi, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 0022D79F rep movsd
    c.ecx = R32(c.eax + 0x444u);  // 0022D7A1 mov ecx, [eax+0x444]
    W32(c.ecx + 0x48u, c.eax);  // 0022D7A7 mov [ecx+0x48], eax
    c.edx = R32(c.eax + 0x420u);  // 0022D7AA mov edx, [eax+0x420]
    Push(c, 0x1u);  // 0022D7B0 push 0x01
    Push(c, c.edx);  // 0022D7B2 push edx
    Push(c, c.eax);  // 0022D7B3 push eax
    CallAt(c, 0x0022A590, 0x0022D7B9);  // 0022D7B4 call 0x0022A590
    c.edi = Pop(c);  // 0022D7B9 pop edi
    c.esi = Pop(c);  // 0022D7BA pop esi
    c.ebx = Pop(c);  // 0022D7BB pop ebx
    c.esp = c.ebp;  // 0022D7BC mov esp, ebp
    c.ebp = Pop(c);  // 0022D7BE pop ebp
    return Ret(c, 0x4);  // 0022D7BF ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(00225DB0) { decomp::Phys_JointEntitiesAtPoints(ctx); }
DECOMP_FUNC(00225EC0) { decomp::Phys_JointEntityToWorld(ctx); }
DECOMP_FUNC(00225FA0) { decomp::Phys_AttachEntityToWorld(ctx); }
DECOMP_FUNC(00226890) { decomp::Phys_AddForceToEntityBodies(ctx); }
DECOMP_FUNC(0022C760) { decomp::Ragdoll_ShiftBoneMatrices(ctx); }
DECOMP_FUNC(0022C910) { decomp::Ragdoll_BindBones(ctx); }
DECOMP_FUNC(0022D650) { decomp::PhysVehicle_CreateBody(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: ragdoll capsules, vehicle wheels and physics poses.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// VehiclePhys_GetWheelMatrix (00226550): the matrix of a vehicle wheel (ecx, +0x4A0) from its steer angle (+0x94) and position (+0x50)
void VehiclePhys_GetWheelMatrix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00226550 push ebp
    c.ebp = c.esp;  // 00226551 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00226553 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 00226556 sub esp, 0x2C
    ua = c.ecx; ub = 0x5u;
    c.edx = R32(c.esi + c.ecx * 4 + 0x4A0u);  // 0022655C mov edx, [esi+ecx*4+0x4A0]
    x87_push(c, double(F(c.edx + 0x94u)));  // 00226563 fld [edx+0x94]
    { uint32_t ea = (uint32_t)(0x82E140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00226569 movaps xmm0, [0x0082E140]
    { double v = ST(c, 0); x87_push(c, v); }  // 00226570 fld st0
    c.xmm[1] = c.xmm[0];  // 00226572 movaps xmm1, xmm0
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 00226575 fcos
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00226577 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(0x82E160u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022657B movaps xmm0, [0x0082E160]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00226582 mulps xmm0, xmm1
    Push(c, c.edi);  // 00226585 push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00226586 movaps [esp+0x10], xmm0
    FstpF(c, c.esp + 0xCu);  // 0022658B fstp [esp+0x0C]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 0022658F fsin
    FstpF(c, c.esp + 0x8u);  // 00226591 fstp [esp+0x08]
    if (ua == ub) goto loc_002265BF;  // 00226595 jz 0x002265BF
    if (c.ecx == 0x4u) goto loc_002265BF;  // 0022659A jz 0x002265BF
    c.edx = c.edx + 0x50u;  // 0022659C add edx, 0x50
    c.edi = R32(c.edx);  // 0022659F mov edi, [edx]
    W32(c.esp + 0x10u, c.edi);  // 002265A1 mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x4u);  // 002265A5 mov edi, [edx+0x04]
    W32(c.esp + 0x14u, c.edi);  // 002265A8 mov [esp+0x14], edi
    c.edi = R32(c.edx + 0x8u);  // 002265AC mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002265AF mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 002265B2 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edx);  // 002265B6 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002265BA movaps xmm0, [esp+0x10]
loc_002265BF:
    { uint32_t ea = (uint32_t)(0x8305C0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002265BF movaps xmm1, [0x008305C0]
    c.edi = R32(c.esp + 0x10u);  // 002265C6 mov edi, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 002265CA movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 002265CD shufps xmm2, xmm0, 0xC6
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002265D1 movss xmm0, dword ptr [esp+0x0C]
    c.edx = c.eax;  // 002265D7 mov edx, eax
    W32(c.edx, c.edi);  // 002265D9 mov [edx], edi
    c.edi = R32(c.esp + 0x14u);  // 002265DB mov edi, [esp+0x14]
    W32(c.edx + 0x4u, c.edi);  // 002265DF mov [edx+0x04], edi
    c.edi = R32(c.esp + 0x18u);  // 002265E2 mov edi, [esp+0x18]
    W32(c.edx + 0x8u, c.edi);  // 002265E6 mov [edx+0x08], edi
    c.edi = R32(c.esp + 0x1Cu);  // 002265E9 mov edi, [esp+0x1C]
    W32(c.edx + 0xCu, c.edi);  // 002265ED mov [edx+0x0C], edi
    { uint32_t ea = (uint32_t)(0x82E170u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002265F0 movaps xmm5, [0x0082E170]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002265F7 shufps xmm0, xmm0, 0x00
    c.xmm[3] = c.xmm[2];  // 002265FB movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 002265FE movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00226601 shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00226605 mulps xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00226608 movss xmm1, dword ptr [esp+0x08]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022660E shufps xmm1, xmm1, 0x00
    c.xmm[6] = c.xmm[2];  // 00226612 movaps xmm6, xmm2
    c.xmm[4] = c.xmm[1];  // 00226615 movaps xmm4, xmm1
    c.xmm[2] = c.xmm[5];  // 00226618 movaps xmm2, xmm5
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022661B mulps xmm2, xmm6
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022661E mulps xmm4, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00226621 addps xmm2, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00226624 movaps [esp+0x10], xmm2
    c.edi = R32(c.esp + 0x10u);  // 00226629 mov edi, [esp+0x10]
    c.edx = c.eax + 0x10u;  // 0022662D lea edx, [eax+0x10]
    W32(c.edx, c.edi);  // 00226630 mov [edx], edi
    c.edi = R32(c.esp + 0x14u);  // 00226632 mov edi, [esp+0x14]
    W32(c.edx + 0x4u, c.edi);  // 00226636 mov [edx+0x04], edi
    c.edi = R32(c.esp + 0x18u);  // 00226639 mov edi, [esp+0x18]
    W32(c.edx + 0x8u, c.edi);  // 0022663D mov [edx+0x08], edi
    c.edi = R32(c.esp + 0x1Cu);  // 00226640 mov edi, [esp+0x1C]
    W32(c.edx + 0xCu, c.edi);  // 00226644 mov [edx+0x0C], edi
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00226647 mulps xmm0, xmm3
    c.xmm[2] = c.xmm[1];  // 0022664A movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022664D shufps xmm2, xmm1, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00226651 mulps xmm5, xmm2
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00226654 subps xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00226657 movaps [esp+0x20], xmm0
    c.edi = R32(c.esp + 0x20u);  // 0022665C mov edi, [esp+0x20]
    c.edx = c.eax + 0x20u;  // 00226660 lea edx, [eax+0x20]
    W32(c.edx, c.edi);  // 00226663 mov [edx], edi
    c.edi = R32(c.esp + 0x24u);  // 00226665 mov edi, [esp+0x24]
    W32(c.edx + 0x4u, c.edi);  // 00226669 mov [edx+0x04], edi
    c.edi = R32(c.esp + 0x28u);  // 0022666C mov edi, [esp+0x28]
    W32(c.edx + 0x8u, c.edi);  // 00226670 mov [edx+0x08], edi
    c.edi = R32(c.esp + 0x2Cu);  // 00226673 mov edi, [esp+0x2C]
    W32(c.edx + 0xCu, c.edi);  // 00226677 mov [edx+0x0C], edi
    c.ecx = R32(c.esi + c.ecx * 4 + 0x4A0u);  // 0022667A mov ecx, [esi+ecx*4+0x4A0]
    { uint32_t ea = (uint32_t)(c.ecx + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00226681 movaps xmm1, [ecx+0x40]
    LoadSS(c, 0, R32(c.ecx + 0x98u));  // 00226685 movss xmm0, dword ptr [ecx+0x98]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022668D shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00226691 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00226694 movaps xmm1, [ecx+0x30]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 00226698 subps xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 0022669B xorps xmm0, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022669E movaps [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 002266A3 mov edx, [esp+0x20]
    c.ecx = c.eax + 0x30u;  // 002266A7 lea ecx, [eax+0x30]
    W32(c.ecx, c.edx);  // 002266AA mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 002266AC mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 002266B0 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 002266B3 mov edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.edx);  // 002266B7 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 002266BA mov edx, [esp+0x2C]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002266BE movss [eax+0x0C], xmm0
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 002266C3 movss [eax+0x1C], xmm0
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 002266C8 movss [eax+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002266CD movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0xCu, c.edx);  // 002266D5 mov [ecx+0x0C], edx
    W32(c.eax + 0x3Cu, c.xmm[0].u[0]);  // 002266D8 movss [eax+0x3C], xmm0
    c.edi = Pop(c);  // 002266DD pop edi
    c.esp = c.ebp;  // 002266DE mov esp, ebp
    c.ebp = Pop(c);  // 002266E0 pop ebp
    return Ret(c);  // 002266E1 ret
}

// RagdollCapsule_TransformSegment (002279C0): a ragdoll capsule's segment end points moved by its body's matrix
void RagdollCapsule_TransformSegment(X86Context& c) {
    Push(c, c.ebp);  // 002279C0 push ebp
    c.ebp = c.esp;  // 002279C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002279C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 002279C6 sub esp, 0x54
    Push(c, c.ebx);  // 002279C9 push ebx
    Push(c, c.esi);  // 002279CA push esi
    Push(c, c.edi);  // 002279CB push edi
    c.ecx = R32(c.ebp + 0x8u);  // 002279CC mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 002279CF mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002279D1 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002279D5 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002279D8 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002279DC mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002279DF mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002279E2 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 002279E6 mov [esp+0x1C], ecx
    c.edx = c.eax;  // 002279EA mov edx, eax
    c.ecx = R32(c.edx);  // 002279EC mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 002279EE mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002279F2 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 002279F5 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002279F9 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002279FC mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 002279FF mov [esp+0x2C], edx
    W32(c.esp + 0x28u, c.ecx);  // 00227A03 mov [esp+0x28], ecx
    c.ecx = c.eax + 0x10u;  // 00227A07 lea ecx, [eax+0x10]
    c.edx = c.ecx;  // 00227A0A mov edx, ecx
    c.esi = R32(c.edx);  // 00227A0C mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 00227A0E mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 00227A12 mov esi, [edx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 00227A15 mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 00227A19 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00227A1C mov edx, [edx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00227A1F movaps xmm0, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 00227A24 mov [esp+0x48], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00227A28 movaps xmm2, [esp+0x20]
    W32(c.esp + 0x4Cu, c.edx);  // 00227A2D mov [esp+0x4C], edx
    c.edx = c.eax + 0x20u;  // 00227A31 lea edx, [eax+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00227A34 movaps xmm3, [esp+0x40]
    c.esi = c.edx;  // 00227A39 mov esi, edx
    c.edi = R32(c.esi);  // 00227A3B mov edi, [esi]
    W32(c.esp + 0x50u, c.edi);  // 00227A3D mov [esp+0x50], edi
    c.edi = R32(c.esi + 0x4u);  // 00227A41 mov edi, [esi+0x04]
    W32(c.esp + 0x54u, c.edi);  // 00227A44 mov [esp+0x54], edi
    c.edi = R32(c.esi + 0x8u);  // 00227A48 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00227A4B mov esi, [esi+0x0C]
    W32(c.esp + 0x58u, c.edi);  // 00227A4E mov [esp+0x58], edi
    W32(c.esp + 0x5Cu, c.esi);  // 00227A52 mov [esp+0x5C], esi
    c.esi = c.eax + 0x30u;  // 00227A56 lea esi, [eax+0x30]
    c.edi = c.esi;  // 00227A59 mov edi, esi
    c.ebx = R32(c.edi);  // 00227A5B mov ebx, [edi]
    W32(c.esp + 0x30u, c.ebx);  // 00227A5D mov [esp+0x30], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00227A61 mov ebx, [edi+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 00227A64 mov [esp+0x34], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00227A68 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00227A6B mov edi, [edi+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 00227A6E mov [esp+0x3C], edi
    c.edi = R32(c.ebp + 0x8u);  // 00227A72 mov edi, [ebp+0x08]
    W32(c.esp + 0x38u, c.ebx);  // 00227A75 mov [esp+0x38], ebx
    c.xmm[1] = c.xmm[0];  // 00227A79 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00227A7C shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00227A80 mulps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00227A83 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00227A88 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00227A8B movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00227A8E shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00227A92 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00227A95 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00227A98 shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00227A9C movaps xmm0, [esp+0x50]
    c.edi = c.edi + 0x30u;  // 00227AA1 add edi, 0x30
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00227AA4 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227AA7 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00227AAA addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00227AAD movaps [esp+0x50], xmm1
    c.ebx = R32(c.esp + 0x50u);  // 00227AB2 mov ebx, [esp+0x50]
    W32(c.edi, c.ebx);  // 00227AB6 mov [edi], ebx
    c.ebx = R32(c.esp + 0x54u);  // 00227AB8 mov ebx, [esp+0x54]
    W32(c.edi + 0x4u, c.ebx);  // 00227ABC mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x58u);  // 00227ABF mov ebx, [esp+0x58]
    W32(c.edi + 0x8u, c.ebx);  // 00227AC3 mov [edi+0x08], ebx
    c.ebx = R32(c.esp + 0x5Cu);  // 00227AC6 mov ebx, [esp+0x5C]
    W32(c.edi + 0xCu, c.ebx);  // 00227ACA mov [edi+0x0C], ebx
    c.edi = R32(c.ebp + 0x8u);  // 00227ACD mov edi, [ebp+0x08]
    c.edi = c.edi + 0x10u;  // 00227AD0 add edi, 0x10
    c.ebx = R32(c.edi);  // 00227AD3 mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 00227AD5 mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00227AD9 mov ebx, [edi+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 00227ADC mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00227AE0 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00227AE3 mov edi, [edi+0x0C]
    W32(c.esp + 0x5Cu, c.edi);  // 00227AE6 mov [esp+0x5C], edi
    c.edi = R32(c.eax);  // 00227AEA mov edi, [eax]
    W32(c.esp + 0x40u, c.edi);  // 00227AEC mov [esp+0x40], edi
    c.edi = R32(c.eax + 0x4u);  // 00227AF0 mov edi, [eax+0x04]
    W32(c.esp + 0x44u, c.edi);  // 00227AF3 mov [esp+0x44], edi
    c.edi = R32(c.eax + 0x8u);  // 00227AF7 mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00227AFA mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 00227AFD mov [esp+0x4C], eax
    c.eax = R32(c.ecx);  // 00227B01 mov eax, [ecx]
    W32(c.esp + 0x20u, c.eax);  // 00227B03 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0x4u);  // 00227B07 mov eax, [ecx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 00227B0A mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0x8u);  // 00227B0E mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00227B11 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 00227B14 mov [esp+0x28], eax
    c.eax = R32(c.edx);  // 00227B18 mov eax, [edx]
    W32(c.esp + 0x2Cu, c.ecx);  // 00227B1A mov [esp+0x2C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00227B1E mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00227B21 movaps xmm3, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 00227B26 mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x8u);  // 00227B2A mov eax, [edx+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 00227B2D mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0xCu);  // 00227B31 mov ecx, [edx+0x0C]
    c.edx = R32(c.esi);  // 00227B34 mov edx, [esi]
    W32(c.esp + 0x18u, c.eax);  // 00227B36 mov [esp+0x18], eax
    c.eax = R32(c.esi + 0x4u);  // 00227B3A mov eax, [esi+0x04]
    W32(c.esp + 0x58u, c.ebx);  // 00227B3D mov [esp+0x58], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00227B41 movaps xmm0, [esp+0x50]
    W32(c.esp + 0x1Cu, c.ecx);  // 00227B46 mov [esp+0x1C], ecx
    c.ecx = R32(c.esi + 0x8u);  // 00227B4A mov ecx, [esi+0x08]
    W32(c.esp + 0x30u, c.edx);  // 00227B4D mov [esp+0x30], edx
    c.edx = R32(c.esi + 0xCu);  // 00227B51 mov edx, [esi+0x0C]
    W32(c.esp + 0x34u, c.eax);  // 00227B54 mov [esp+0x34], eax
    c.eax = R32(c.ebp + 0x8u);  // 00227B58 mov eax, [ebp+0x08]
    c.xmm[1] = c.xmm[0];  // 00227B5B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00227B5E shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x48u, c.edi);  // 00227B62 mov [esp+0x48], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00227B66 movaps xmm2, [esp+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00227B6B mulps xmm2, xmm1
    W32(c.esp + 0x38u, c.ecx);  // 00227B6E mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00227B72 mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00227B76 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00227B7B addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00227B7E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00227B81 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00227B85 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00227B88 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00227B8B shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00227B8F movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00227B94 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227B97 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00227B9A addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00227B9D movaps [esp+0x50], xmm1
    c.ecx = R32(c.esp + 0x50u);  // 00227BA2 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 00227BA6 mov edx, [esp+0x54]
    c.eax = c.eax + 0x40u;  // 00227BAA add eax, 0x40
    W32(c.eax, c.ecx);  // 00227BAD mov [eax], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00227BAF mov ecx, [esp+0x58]
    W32(c.eax + 0x4u, c.edx);  // 00227BB3 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x5Cu);  // 00227BB6 mov edx, [esp+0x5C]
    c.edi = Pop(c);  // 00227BBA pop edi
    W32(c.eax + 0x8u, c.ecx);  // 00227BBB mov [eax+0x08], ecx
    c.esi = Pop(c);  // 00227BBE pop esi
    W32(c.eax + 0xCu, c.edx);  // 00227BBF mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 00227BC2 pop ebx
    c.esp = c.ebp;  // 00227BC3 mov esp, ebp
    c.ebp = Pop(c);  // 00227BC5 pop ebp
    return Ret(c, 0x4);  // 00227BC6 ret 0x04
}

// RagdollCapsule_CollidePair (00229D20): collides two ragdoll capsules: their closest points, a contact point on the body pair when they overlap
void RagdollCapsule_CollidePair(X86Context& c) {
    Push(c, c.ebp);  // 00229D20 push ebp
    c.ebp = c.esp;  // 00229D21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00229D23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 00229D26 sub esp, 0x74
    Push(c, c.ebx);  // 00229D29 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 00229D2A mov ebx, [ebp+0x08]
    c.eax = R32(c.ebx + 0x4u);  // 00229D2D mov eax, [ebx+0x04]
    Push(c, c.esi);  // 00229D30 push esi
    Push(c, c.edi);  // 00229D31 push edi
    c.edi = R32(c.ebx);  // 00229D32 mov edi, [ebx]
    c.ecx = c.esp + 0x30u;  // 00229D34 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00229D38 push ecx
    c.ecx = R32(c.eax + 0xD0u);  // 00229D39 mov ecx, [eax+0xD0]
    c.edx = c.esp + 0x24u;  // 00229D3F lea edx, [esp+0x24]
    Push(c, c.edx);  // 00229D43 push edx
    c.edx = R32(c.edi + 0xD0u);  // 00229D44 mov edx, [edi+0xD0]
    Push(c, c.ecx);  // 00229D4A push ecx
    c.ecx = c.eax + 0xF0u;  // 00229D4B lea ecx, [eax+0xF0]
    c.eax = c.eax + 0xE0u;  // 00229D51 add eax, 0xE0
    Push(c, c.eax);  // 00229D56 push eax
    Push(c, c.edx);  // 00229D57 push edx
    c.eax = c.edi + 0xF0u;  // 00229D58 lea eax, [edi+0xF0]
    Push(c, c.eax);  // 00229D5E push eax
    c.edx = c.edi + 0xE0u;  // 00229D5F lea edx, [edi+0xE0]
    Push(c, c.edx);  // 00229D65 push edx
    c.esi = c.esp + 0x5Cu;  // 00229D66 lea esi, [esp+0x5C]
    CallAt(c, 0x00227290, 0x00229D6F);  // 00229D6A call 0x00227290
    c.esp = c.esp + 0x1Cu;  // 00229D6F add esp, 0x1C
    if ((c.eax & 0xFF) != 0) {  // 00229D74 jz 0x00229EED
        c.eax = R32(c.ebx + 0x4u);  // 00229D7A mov eax, [ebx+0x04]
        c.eax = R32(c.eax + 0x124u);  // 00229D7D mov eax, [eax+0x124]
        c.ecx = R32(c.edi + 0x124u);  // 00229D83 mov ecx, [edi+0x124]
        Push(c, c.eax);  // 00229D89 push eax
        Push(c, c.ecx);  // 00229D8A push ecx
        CallAt(c, 0x000B4BC0, 0x00229D90);  // 00229D8B call 0x000B4BC0
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 00229D90 movss xmm0, dword ptr [esp+0x24]
        { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00229D96 movaps xmm1, [esp+0x38]
        c.edx = c.esp + 0x18u;  // 00229D9B lea edx, [esp+0x18]
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00229D9F movups [edx], xmm1
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00229DA2 movss [esp+0x24], xmm0
        W32(c.esp + 0x14u, c.eax);  // 00229DA8 mov [esp+0x14], eax
        c.eax = R32(c.ebx + 0x4u);  // 00229DAC mov eax, [ebx+0x04]
        c.edx = R32(c.eax + 0x124u);  // 00229DAF mov edx, [eax+0x124]
        c.ebx = R32(c.ebx);  // 00229DB5 mov ebx, [ebx]
        c.edx = c.edx + 0x40u;  // 00229DB7 add edx, 0x40
        c.esi = c.edx;  // 00229DBA mov esi, edx
        c.ecx = 0xCu;  // 00229DBC mov ecx, 0x0C
        c.edi = c.esp + 0x58u;  // 00229DC1 lea edi, [esp+0x58]
        x86_rep_movs(c, kernel::g_base, 4);  // 00229DC5 rep movsd
        { uint32_t ea = (uint32_t)(c.esp + 0x68u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 00229DC7 movaps xmm5, [esp+0x68]
        { uint32_t ea = (uint32_t)(c.esp + 0x58u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00229DCC movaps xmm2, [esp+0x58]
        { uint32_t ea = (uint32_t)(c.esp + 0x78u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00229DD1 movaps xmm4, [esp+0x78]
        c.xmm[0] = c.xmm[2];  // 00229DD6 movaps xmm0, xmm2
        { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 00229DD9 shufps xmm0, xmm5, 0x44
        { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 00229DDD shufps xmm2, xmm5, 0xEE
        c.xmm[1] = c.xmm[0];  // 00229DE1 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 00229DE4 shufps xmm0, xmm4, 0x5D
        { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00229DE8 shufps xmm1, xmm4, 0x08
        { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00229DEC shufps xmm2, xmm4, 0xA8
        { uint32_t ea = (uint32_t)(c.edx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00229DF0 movaps xmm4, [edx+0x30]
        c.xmm[3] = c.xmm[0];  // 00229DF4 movaps xmm3, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x28u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00229DF7 movaps xmm0, [esp+0x28]
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00229DFC subps xmm0, xmm4
        LoadSS(c, 4, R32(c.esp + 0x34u));  // 00229DFF movss xmm4, dword ptr [esp+0x34]
        c.xmm[5] = c.xmm[0];  // 00229E05 movaps xmm5, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 00229E08 shufps xmm5, xmm0, 0xAA
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00229E0C mulps xmm2, xmm5
        c.xmm[5] = c.xmm[0];  // 00229E0F movaps xmm5, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 00229E12 shufps xmm5, xmm0, 0x55
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00229E16 mulps xmm3, xmm5
        c.xmm[5] = c.xmm[0];  // 00229E19 movaps xmm5, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 00229E1C shufps xmm5, xmm0, 0x00
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00229E20 mulps xmm1, xmm5
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229E23 addps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229E26 addps xmm1, xmm2
        c.ecx = c.esp + 0x28u;  // 00229E29 lea ecx, [esp+0x28]
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00229E2D movups [ecx], xmm1
        W32(c.esp + 0x34u, c.xmm[4].u[0]);  // 00229E30 movss [esp+0x34], xmm4
        c.edx = R32(c.ebx + 0x124u);  // 00229E36 mov edx, [ebx+0x124]
        c.esp = c.esp + 0x8u;  // 00229E3C add esp, 0x08
        c.edx = c.edx + 0x40u;  // 00229E3F add edx, 0x40
        c.ecx = 0xCu;  // 00229E42 mov ecx, 0x0C
        c.esi = c.edx;  // 00229E47 mov esi, edx
        c.edi = c.esp + 0x50u;  // 00229E49 lea edi, [esp+0x50]
        x86_rep_movs(c, kernel::g_base, 4);  // 00229E4D rep movsd
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 00229E4F movaps xmm5, [esp+0x60]
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00229E54 movaps xmm2, [esp+0x50]
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00229E59 movaps xmm4, [esp+0x70]
        c.xmm[0] = c.xmm[2];  // 00229E5E movaps xmm0, xmm2
        { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 00229E61 shufps xmm0, xmm5, 0x44
        { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 00229E65 shufps xmm2, xmm5, 0xEE
        c.xmm[1] = c.xmm[0];  // 00229E69 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 00229E6C shufps xmm0, xmm4, 0x5D
        { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00229E70 shufps xmm1, xmm4, 0x08
        c.xmm[3] = c.xmm[0];  // 00229E74 movaps xmm3, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00229E77 movaps xmm0, [esp+0x40]
        { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00229E7C shufps xmm2, xmm4, 0xA8
        { uint32_t ea = (uint32_t)(c.edx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00229E80 movaps xmm4, [edx+0x30]
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00229E84 subps xmm0, xmm4
        LoadSS(c, 4, R32(c.esp + 0x3Cu));  // 00229E87 movss xmm4, dword ptr [esp+0x3C]
        c.xmm[5] = c.xmm[0];  // 00229E8D movaps xmm5, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 00229E90 shufps xmm5, xmm0, 0xAA
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00229E94 mulps xmm2, xmm5
        c.xmm[5] = c.xmm[0];  // 00229E97 movaps xmm5, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 00229E9A shufps xmm5, xmm0, 0x55
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00229E9E mulps xmm3, xmm5
        c.xmm[5] = c.xmm[0];  // 00229EA1 movaps xmm5, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 00229EA4 shufps xmm5, xmm0, 0x00
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00229EA8 mulps xmm1, xmm5
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229EAB addps xmm1, xmm3
        Push(c, 0x42C80000u);  // 00229EAE push 0x42C80000
        Push(c, 0x0u);  // 00229EB3 push 0x00
        Push(c, 0x0u);  // 00229EB5 push 0x00
        c.edx = c.esp + 0x3Cu;  // 00229EB7 lea edx, [esp+0x3C]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229EBB addps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00229EBE movups [edx], xmm1
        c.ecx = c.esp + 0x1Cu;  // 00229EC1 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00229EC5 push ecx
        c.edx = c.esp + 0x30u;  // 00229EC6 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00229ECA push edx
        W32(c.esp + 0x50u, c.xmm[4].u[0]);  // 00229ECB movss [esp+0x50], xmm4
        c.edx = R32(c.eax + 0x124u);  // 00229ED1 mov edx, [eax+0x124]
        c.eax = R32(c.ebx + 0x124u);  // 00229ED7 mov eax, [ebx+0x124]
        c.ecx = c.esp + 0x44u;  // 00229EDD lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00229EE1 push ecx
        c.ecx = R32(c.esp + 0x24u);  // 00229EE2 mov ecx, [esp+0x24]
        Push(c, c.edx);  // 00229EE6 push edx
        Push(c, c.eax);  // 00229EE7 push eax
        CallAt(c, 0x000C2DE0, 0x00229EED);  // 00229EE8 call 0x000C2DE0
    }
    c.edi = Pop(c);  // 00229EED pop edi
    c.esi = Pop(c);  // 00229EEE pop esi
    c.ebx = Pop(c);  // 00229EEF pop ebx
    c.esp = c.ebp;  // 00229EF0 mov esp, ebp
    c.ebp = Pop(c);  // 00229EF2 pop ebp
    return Ret(c, 0x4);  // 00229EF3 ret 0x04
}

// PhysObj_GetInheritedVelocity (00229F00): the velocity an object inherits from what it stands on: a body's velocity or a vehicle's path motion
void PhysObj_GetInheritedVelocity(X86Context& c) {
    Push(c, c.ebp);  // 00229F00 push ebp
    c.ebp = c.esp;  // 00229F01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00229F03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 00229F06 sub esp, 0x18
    Push(c, c.ebx);  // 00229F09 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 00229F0A mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 00229F0D push esi
    c.esi = c.eax;  // 00229F0E mov esi, eax
    c.ecx = R32(c.esi + 0x2A4u);  // 00229F10 mov ecx, [esi+0x2A4]
    c.eax = 0x400000u;  // 00229F16 mov eax, 0x400000
    if ((c.eax & c.ecx) != 0) goto loc_00229F4A;  // 00229F1D jnz 0x00229F4A
loc_00229F20:
    c.ecx = R32(c.esi + 0x248u);  // 00229F20 mov ecx, [esi+0x248]
    if (c.ecx != 0) goto loc_00229F94;  // 00229F28 jnz 0x00229F94
    c.esi = R32(c.esi + 0x3CCu);  // 00229F2A mov esi, [esi+0x3CC]
    if (c.esi == 0) goto loc_0022A05B;  // 00229F32 jz 0x0022A05B
    c.esi = R32(c.esi);  // 00229F38 mov esi, [esi]
    if (c.esi == 0) goto loc_0022A05B;  // 00229F3C jz 0x0022A05B
    if ((R32(c.esi + 0x2A4u) & c.eax) == 0) goto loc_00229F20;  // 00229F48 jz 0x00229F20
loc_00229F4A:
    c.edx = c.esi;  // 00229F4A mov edx, esi
    CallAt(c, 0x002253B0, 0x00229F51);  // 00229F4C call 0x002253B0
    if (c.eax != 0) {  // 00229F53 jz 0x00229F8C
        c.ecx = c.eax + 0xD0u;  // 00229F55 lea ecx, [eax+0xD0]
        c.edx = R32(c.ecx);  // 00229F5B mov edx, [ecx]
        W32(c.ebx, c.edx);  // 00229F5D mov [ebx], edx
        c.edx = R32(c.ecx + 0x4u);  // 00229F5F mov edx, [ecx+0x04]
        W32(c.ebx + 0x4u, c.edx);  // 00229F62 mov [ebx+0x04], edx
        c.edx = R32(c.ecx + 0x8u);  // 00229F65 mov edx, [ecx+0x08]
        W32(c.ebx + 0x8u, c.edx);  // 00229F68 mov [ebx+0x08], edx
        c.ecx = R32(c.ecx + 0xCu);  // 00229F6B mov ecx, [ecx+0x0C]
        W32(c.ebx + 0xCu, c.ecx);  // 00229F6E mov [ebx+0x0C], ecx
        c.eax = c.eax + 0xE0u;  // 00229F71 add eax, 0xE0
        c.edx = R32(c.eax);  // 00229F76 mov edx, [eax]
        W32(c.edi, c.edx);  // 00229F78 mov [edi], edx
        c.ecx = R32(c.eax + 0x4u);  // 00229F7A mov ecx, [eax+0x04]
        W32(c.edi + 0x4u, c.ecx);  // 00229F7D mov [edi+0x04], ecx
        c.edx = R32(c.eax + 0x8u);  // 00229F80 mov edx, [eax+0x08]
        W32(c.edi + 0x8u, c.edx);  // 00229F83 mov [edi+0x08], edx
        c.eax = R32(c.eax + 0xCu);  // 00229F86 mov eax, [eax+0x0C]
        W32(c.edi + 0xCu, c.eax);  // 00229F89 mov [edi+0x0C], eax
    }
    SetLow8(c.eax, 0x1u);  // 00229F8C mov al, 0x01
    c.esi = Pop(c);  // 00229F8E pop esi
    c.ebx = Pop(c);  // 00229F8F pop ebx
    c.esp = c.ebp;  // 00229F90 mov esp, ebp
    c.ebp = Pop(c);  // 00229F92 pop ebp
    return Ret(c);  // 00229F93 ret
loc_00229F94:
    c.ecx = c.esi;  // 00229F94 mov ecx, esi
    CallAt(c, 0x0024BEC0, 0x00229F9B);  // 00229F96 call 0x0024BEC0
    Push(c, c.esi);  // 00229F9B push esi
    c.eax = 0x32u;  // 00229F9C mov eax, 0x32
    CallAt(c, 0x00252530, 0x00229FA6);  // 00229FA1 call 0x00252530
    c.esi = R32(c.esi + 0x248u);  // 00229FA6 mov esi, [esi+0x248]
    LoadSS(c, 1, R32(c.esi + 0x108u));  // 00229FAC movss xmm1, dword ptr [esi+0x108]
    LoadSS(c, 0, R32(c.esi + 0x100u));  // 00229FB4 movss xmm0, dword ptr [esi+0x100]
    LoadSS(c, 2, R32(0x83ED00u));  // 00229FBC movss xmm2, dword ptr [0x0083ED00]
    LoadSS(c, 3, R32(0x83ECFCu));  // 00229FC4 movss xmm3, dword ptr [0x0083ECFC]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00229FCC movss [esp+0x1C], xmm1
    LoadSS(c, 1, R32(c.esi + 0x104u));  // 00229FD2 movss xmm1, dword ptr [esi+0x104]
    c.esp = c.esp + 0x4u;  // 00229FDA add esp, 0x04
    c.esi = c.esi + 0xC0u;  // 00229FDD add esi, 0xC0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00229FE3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00229FE9 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00229FEF movss [esp+0x14], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00229FF5 movaps xmm0, [esp+0x10]
    LoadSS(c, 1, R32(0x83066Cu));  // 00229FFA movss xmm1, dword ptr [0x0083066C]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022A002 movaps [ebx], xmm0
    LoadSS(c, 4, R32(c.esi + 0x58u));  // 0022A005 movss xmm4, dword ptr [esi+0x58]
    LoadSS(c, 0, R32(c.esi + 0x50u));  // 0022A00A movss xmm0, dword ptr [esi+0x50]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0022A00F mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0022A013 mulss xmm4, xmm3
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0022A017 movss [esp+0x18], xmm4
    LoadSS(c, 4, R32(c.esi + 0x54u));  // 0022A01D movss xmm4, dword ptr [esi+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0022A022 mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0022A026 mulss xmm0, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0022A02A mulss xmm4, xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0022A02E movss [esp+0x1C], xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0022A034 mulss xmm4, xmm3
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0022A038 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0022A03E movss [esp+0x14], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022A044 movaps xmm0, [esp+0x10]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022A049 shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022A04D mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022A050 movaps [edi], xmm0
    SetLow8(c.eax, 0x1u);  // 0022A053 mov al, 0x01
    c.esi = Pop(c);  // 0022A055 pop esi
    c.ebx = Pop(c);  // 0022A056 pop ebx
    c.esp = c.ebp;  // 0022A057 mov esp, ebp
    c.ebp = Pop(c);  // 0022A059 pop ebp
    return Ret(c);  // 0022A05A ret
loc_0022A05B:
    c.ecx = R32(0x82E110u);  // 0022A05B mov ecx, [0x0082E110]
    W32(c.ebx, c.ecx);  // 0022A061 mov [ebx], ecx
    c.edx = R32(0x82E114u);  // 0022A063 mov edx, [0x0082E114]
    W32(c.ebx + 0x4u, c.edx);  // 0022A069 mov [ebx+0x04], edx
    c.eax = R32(0x82E118u);  // 0022A06C mov eax, [0x0082E118]
    W32(c.ebx + 0x8u, c.eax);  // 0022A071 mov [ebx+0x08], eax
    c.ecx = R32(0x82E11Cu);  // 0022A074 mov ecx, [0x0082E11C]
    W32(c.ebx + 0xCu, c.ecx);  // 0022A07A mov [ebx+0x0C], ecx
    c.edx = R32(0x82E110u);  // 0022A07D mov edx, [0x0082E110]
    W32(c.edi, c.edx);  // 0022A083 mov [edi], edx
    c.eax = R32(0x82E114u);  // 0022A085 mov eax, [0x0082E114]
    W32(c.edi + 0x4u, c.eax);  // 0022A08A mov [edi+0x04], eax
    c.ecx = R32(0x82E118u);  // 0022A08D mov ecx, [0x0082E118]
    W32(c.edi + 0x8u, c.ecx);  // 0022A093 mov [edi+0x08], ecx
    c.edx = R32(0x82E11Cu);  // 0022A096 mov edx, [0x0082E11C]
    c.esi = Pop(c);  // 0022A09C pop esi
    W32(c.edi + 0xCu, c.edx);  // 0022A09D mov [edi+0x0C], edx
    SetLow8(c.eax, 0u);  // 0022A0A0 xor al, al
    c.ebx = Pop(c);  // 0022A0A2 pop ebx
    c.esp = c.ebp;  // 0022A0A3 mov esp, ebp
    c.ebp = Pop(c);  // 0022A0A5 pop ebp
    return Ret(c);  // 0022A0A6 ret
}

// Vehicle_UpdateFromPhysics (0022D230): sets a vehicle's pose from its physics body and its bones' matrices from the skeleton
void Vehicle_UpdateFromPhysics(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0022D230 push ebp
    c.ebp = c.esp;  // 0022D231 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022D233 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 0022D236 sub esp, 0x64
    Push(c, c.ebx);  // 0022D239 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0022D23A mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebx + 0x154u);  // 0022D23D mov ecx, [ebx+0x154]
    Push(c, c.esi);  // 0022D243 push esi
    Push(c, c.edi);  // 0022D244 push edi
    c.eax = c.esp + 0x30u;  // 0022D245 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0022D249 push eax
    Push(c, c.ecx);  // 0022D24A push ecx
    CallAt(c, 0x002DE120, 0x0022D250);  // 0022D24B call 0x002DE120
    c.esi = c.eax;  // 0022D250 mov esi, eax
    c.edi = c.ebx + 0x170u;  // 0022D252 lea edi, [ebx+0x170]
    c.ecx = 0x10u;  // 0022D258 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 0022D25D rep movsd
    c.esi = R32(c.ebx + 0x34u);  // 0022D25F mov esi, [ebx+0x34]
    c.edx = c.ebx + 0x160u;  // 0022D262 lea edx, [ebx+0x160]
    c.eax = R32(c.edx);  // 0022D268 mov eax, [edx]
    c.ecx = 0x10u;  // 0022D26A mov ecx, 0x10
    c.edi = c.esp + 0x30u;  // 0022D26F lea edi, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 0022D273 rep movsd
    c.ecx = R32(c.edx + 0x4u);  // 0022D275 mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022D278 movaps xmm3, [esp+0x40]
    c.edi = R32(c.ebx + 0x154u);  // 0022D27D mov edi, [ebx+0x154]
    W32(c.esp + 0x20u, c.eax);  // 0022D283 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0022D287 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0022D28A mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0022D28E mov ecx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 0022D291 mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.eax);  // 0022D295 mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D299 movaps xmm0, [esp+0x20]
    c.xmm[1] = c.xmm[0];  // 0022D29E movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022D2A1 shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 0022D2A5 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022D2A8 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022D2AD mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0022D2B0 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0022D2B3 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022D2B7 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0022D2BA movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0022D2BD shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D2C1 movaps xmm0, [esp+0x50]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022D2C6 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022D2C9 addps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022D2CC addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D2CF movaps xmm0, [esp+0x60]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0022D2D4 subps xmm0, xmm1
    c.edi = c.edi + 0x160u;  // 0022D2D7 add edi, 0x160
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022D2DD movaps [esp+0x60], xmm0
    c.ecx = 0x10u;  // 0022D2E2 mov ecx, 0x10
    c.esi = c.esp + 0x30u;  // 0022D2E7 lea esi, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 0022D2EB rep movsd
    c.eax = R32(c.ebx + 0x154u);  // 0022D2ED mov eax, [ebx+0x154]
    CallAt(c, 0x002DDF80, 0x0022D2F8);  // 0022D2F3 call 0x002DDF80
    c.edx = c.ebx + 0x134u;  // 0022D2F8 lea edx, [ebx+0x134]
    W32(c.esp + 0x18u, 0x98A490u);  // 0022D2FE mov dword ptr [esp+0x18], 0x98A490
    W32(c.esp + 0x1Cu, c.edx);  // 0022D306 mov [esp+0x1C], edx
    c.ebx = c.ebx;  // 0022D30A lea ebx, [ebx]
loc_0022D310:
    c.eax = R32(c.esp + 0x18u);  // 0022D310 mov eax, [esp+0x18]
    c.edi = R32(c.ebx + 0x154u);  // 0022D314 mov edi, [ebx+0x154]
    c.esi = R32(c.eax);  // 0022D31A mov esi, [eax]
    c.eax = R32(c.edi + 0x22Cu);  // 0022D31C mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_0022D376;  // 0022D324 jz 0x0022D376
    if (c.esi != 0) {  // 0022D328 jz 0x0022D334
        Push(c, c.esi);  // 0022D32A push esi
        CallAt(c, 0x0023A440, 0x0022D330);  // 0022D32B call 0x0023A440
        c.ebx = c.eax;  // 0022D330 mov ebx, eax
        goto loc_0022D337;  // 0022D332 jmp 0x0022D337
    }
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0022D334 or ebx, 0xFFFFFFFF
loc_0022D337:
    if ((uint32_t(R8(0x98B840u)) & 0x1u) == 0) {  // 0022D33E jnz 0x0022D35C
        c.eax = R32(0x98B840u);  // 0022D340 mov eax, [0x0098B840]
        c.eax = c.eax | 0x1u;  // 0022D345 or eax, 0x01
        c.edx = 0x832B04u;  // 0022D348 mov edx, 0x832B04
        W32(0x98B840u, c.eax);  // 0022D34D mov [0x0098B840], eax
        CallAt(c, 0x00292FE0, 0x0022D357);  // 0022D352 call 0x00292FE0
        W32(0x98B83Cu, c.eax);  // 0022D357 mov [0x0098B83C], eax
    }
    if (int32_t(c.ebx) >= 0) goto loc_0022D36F;  // 0022D35E jnl 0x0022D36F
    if (c.esi != R32(0x98B83Cu)) goto loc_0022D36F;  // 0022D366 jnz 0x0022D36F
    c.ebx = R32(c.ebp + 0x8u);  // 0022D368 mov ebx, [ebp+0x08]
    c.esi = 0u;  // 0022D36B xor esi, esi
    goto loc_0022D379;  // 0022D36D jmp 0x0022D379
loc_0022D36F:
    c.esi = c.ebx;  // 0022D36F mov esi, ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0022D371 mov ebx, [ebp+0x08]
    goto loc_0022D379;  // 0022D374 jmp 0x0022D379
loc_0022D376:
    c.esi = c.esi | 0xFFFFFFFFu;  // 0022D376 or esi, 0xFFFFFFFF
loc_0022D379:
    CallAt(c, 0x002D7210, 0x0022D37E);  // 0022D379 call 0x002D7210
    c.eax = R32(c.edi + 0x22Cu);  // 0022D37E mov eax, [edi+0x22C]
    c.ecx = R32(c.eax + 0x20u);  // 0022D384 mov ecx, [eax+0x20]
    if (c.ecx == 0) {  // 0022D389 jnz 0x0022D38F
        c.eax = 0u;  // 0022D38B xor eax, eax
        goto loc_0022D39A;  // 0022D38D jmp 0x0022D39A
    }
    c.edx = uint32_t(R8(c.eax + 0x60u));  // 0022D38F movzx edx, byte ptr [eax+0x60]
    c.edx = c.edx << 6u;  // 0022D393 shl edx, 0x06
    c.eax = c.edx + c.ecx * 1 + 0x30u;  // 0022D396 lea eax, [edx+ecx*1+0x30]
loc_0022D39A:
    c.ecx = R32(c.esp + 0x1Cu);  // 0022D39A mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(c.ecx));  // 0022D39E movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EF10u);  // 0022D3A2 addss xmm0, [0x0083EF10]
    c.esi = c.esi << 6u;  // 0022D3AA shl esi, 0x06
    W32(c.esi + c.eax * 1 + 0x38u, c.xmm[0].u[0]);  // 0022D3AD movss [esi+eax*1+0x38], xmm0
    c.eax = R32(c.esp + 0x18u);  // 0022D3B3 mov eax, [esp+0x18]
    c.eax = c.eax + 0x4u;  // 0022D3B7 add eax, 0x04
    c.ecx = c.ecx + 0x4u;  // 0022D3BA add ecx, 0x04
    ua = c.eax; ub = 0x98A4A0u;
    W32(c.esp + 0x18u, c.eax);  // 0022D3C2 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 0022D3C6 mov [esp+0x1C], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0022D310;  // 0022D3CA jl 0x0022D310
    c.edi = Pop(c);  // 0022D3D0 pop edi
    c.esi = Pop(c);  // 0022D3D1 pop esi
    c.ebx = Pop(c);  // 0022D3D2 pop ebx
    c.esp = c.ebp;  // 0022D3D3 mov esp, ebp
    c.ebp = Pop(c);  // 0022D3D5 pop ebp
    return Ret(c, 0x4);  // 0022D3D6 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(00226550) { decomp::VehiclePhys_GetWheelMatrix(ctx); }
DECOMP_FUNC(002279C0) { decomp::RagdollCapsule_TransformSegment(ctx); }
DECOMP_FUNC(00229D20) { decomp::RagdollCapsule_CollidePair(ctx); }
DECOMP_FUNC(00229F00) { decomp::PhysObj_GetInheritedVelocity(ctx); }
DECOMP_FUNC(0022D230) { decomp::Vehicle_UpdateFromPhysics(ctx); }
// ---- a1 round 3 ----
// Agent 1, round 3: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// RagdollSphere_TransformToWorld (00029BD0): a ragdoll sphere's centre (eax) multiplied by its bone's transform (ecx) into world space, copied to +0x10, and its flag +0x34 cleared
void RagdollSphere_TransformToWorld(X86Context& c) {
    Push(c, c.ebp);  // 00029BD0 push ebp
    c.ebp = c.esp;  // 00029BD1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00029BD3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x5Cu;  // 00029BD6 sub esp, 0x5C
    Push(c, c.esi);  // 00029BD9 push esi
    c.edx = c.eax + 0x20u;  // 00029BDA lea edx, [eax+0x20]
    c.esi = R32(c.edx);  // 00029BDD mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 00029BDF mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 00029BE3 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00029BE6 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 00029BEA mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00029BED mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 00029BF0 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.esi);  // 00029BF4 mov [esp+0x18], esi
    c.edx = c.ecx;  // 00029BF8 mov edx, ecx
    c.esi = R32(c.edx);  // 00029BFA mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 00029BFC mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 00029C00 mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 00029C03 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 00029C07 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00029C0A mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 00029C0D mov [esp+0x2C], edx
    c.edx = c.ecx + 0x10u;  // 00029C11 lea edx, [ecx+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00029C14 mov [esp+0x28], esi
    c.esi = R32(c.edx);  // 00029C18 mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 00029C1A mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 00029C1E mov esi, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00029C21 movaps xmm0, [esp+0x10]
    W32(c.esp + 0x44u, c.esi);  // 00029C26 mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 00029C2A mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00029C2D mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 00029C30 mov [esp+0x4C], edx
    c.edx = c.ecx + 0x20u;  // 00029C34 lea edx, [ecx+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00029C37 movaps xmm2, [esp+0x20]
    W32(c.esp + 0x48u, c.esi);  // 00029C3C mov [esp+0x48], esi
    c.esi = R32(c.edx);  // 00029C40 mov esi, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00029C42 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x50u, c.esi);  // 00029C47 mov [esp+0x50], esi
    c.esi = R32(c.edx + 0x4u);  // 00029C4B mov esi, [edx+0x04]
    W32(c.esp + 0x54u, c.esi);  // 00029C4E mov [esp+0x54], esi
    c.esi = R32(c.edx + 0x8u);  // 00029C52 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00029C55 mov edx, [edx+0x0C]
    c.ecx = c.ecx + 0x30u;  // 00029C58 add ecx, 0x30
    W32(c.esp + 0x5Cu, c.edx);  // 00029C5B mov [esp+0x5C], edx
    c.edx = R32(c.ecx);  // 00029C5F mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 00029C61 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 00029C65 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00029C68 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00029C6C mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00029C6F mov ecx, [ecx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 00029C72 mov [esp+0x3C], ecx
    W32(c.esp + 0x38u, c.edx);  // 00029C76 mov [esp+0x38], edx
    c.xmm[1] = c.xmm[0];  // 00029C7A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00029C7D shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00029C81 mulps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029C84 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00029C89 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00029C8C movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00029C8F shufps xmm2, xmm0, 0x55
    W32(c.esp + 0x58u, c.esi);  // 00029C93 mov [esp+0x58], esi
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00029C97 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00029C9A movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00029C9D shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00029CA1 movaps xmm0, [esp+0x50]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00029CA6 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00029CA9 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00029CAC addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00029CAF movups [eax], xmm1
    c.ecx = c.eax;  // 00029CB2 mov ecx, eax
    c.esi = R32(c.ecx);  // 00029CB4 mov esi, [ecx]
    c.edx = c.eax + 0x10u;  // 00029CB6 lea edx, [eax+0x10]
    W32(c.edx, c.esi);  // 00029CB9 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00029CBB mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00029CBE mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 00029CC1 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00029CC4 mov ecx, [ecx+0x0C]
    W32(c.edx + 0x8u, c.esi);  // 00029CC7 mov [edx+0x08], esi
    W32(c.edx + 0xCu, c.ecx);  // 00029CCA mov [edx+0x0C], ecx
    W8(c.eax + 0x34u, uint8_t(0x0u));  // 00029CCD mov byte ptr [eax+0x34], 0x00
    c.esi = Pop(c);  // 00029CD1 pop esi
    c.esp = c.ebp;  // 00029CD2 mov esp, ebp
    c.ebp = Pop(c);  // 00029CD4 pop ebp
    return Ret(c);  // 00029CD5 ret
}

// RagdollCapsulePool_Free (0002AF10): a ragdoll capsule (eax) handed back to its pool: swapped with the last one in use (+0xBE0, +0xC08), or the slots reset (RagdollCapsulePool_ResetSlots) when it was the only one
void RagdollCapsulePool_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0002AF10 push ebp
    Push(c, c.esi);  // 0002AF11 push esi
    c.esi = c.ecx;  // 0002AF12 mov esi, ecx
    c.ebp = R32(c.esi + 0xC30u);  // 0002AF14 mov ebp, [esi+0xC30]
    c.eax = c.eax - c.ebp;  // 0002AF1A sub eax, ebp
    c.ecx = c.eax;  // 0002AF1C mov ecx, eax
    c.eax = 0x6BCA1AF3u;  // 0002AF1E mov eax, 0x6BCA1AF3
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002AF23 imul ecx
    c.eax = R32(c.esi + 0xC34u);  // 0002AF25 mov eax, [esi+0xC34]
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 0002AF2B sar edx, 0x07
    c.ecx = c.edx;  // 0002AF2E mov ecx, edx
    c.ecx = c.ecx >> 31u;  // 0002AF30 shr ecx, 0x1F
    c.ecx = c.ecx + c.edx;  // 0002AF33 add ecx, edx
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 0002AF38 push edi
    c.edi = R32(c.esi + c.ecx * 4 + 0xC08u);  // 0002AF39 mov edi, [esi+ecx*4+0xC08]
    if (ua == ub) {  // 0002AF40 jnz 0x0002AF4B
        CallAt(c, 0x0002B4C0, 0x0002AF47);  // 0002AF42 call 0x0002B4C0
        c.edi = Pop(c);  // 0002AF47 pop edi
        c.esi = Pop(c);  // 0002AF48 pop esi
        c.ebp = Pop(c);  // 0002AF49 pop ebp
        return Ret(c);  // 0002AF4A ret
    }
    c.eax = c.eax - 1u;  // 0002AF4B dec eax
    W32(c.esi + 0xC34u, c.eax);  // 0002AF4C mov [esi+0xC34], eax
    Push(c, c.ebx);  // 0002AF52 push ebx
    c.ebx = R32(c.esi + c.eax * 4 + 0xBE0u);  // 0002AF53 mov ebx, [esi+eax*4+0xBE0]
    c.edx = c.ebx;  // 0002AF5A mov edx, ebx
    c.edx = c.edx - c.ebp;  // 0002AF5C sub edx, ebp
    c.eax = 0x6BCA1AF3u;  // 0002AF5E mov eax, 0x6BCA1AF3
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002AF63 imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 0002AF65 sar edx, 0x07
    c.eax = c.edx;  // 0002AF68 mov eax, edx
    c.eax = c.eax >> 31u;  // 0002AF6A shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0002AF6D add eax, edx
    c.edx = R32(c.esi + c.edi * 4 + 0xBE0u);  // 0002AF6F mov edx, [esi+edi*4+0xBE0]
    W32(c.esi + c.edi * 4 + 0xBE0u, c.ebx);  // 0002AF76 mov [esi+edi*4+0xBE0], ebx
    c.ebx = R32(c.esi + 0xC34u);  // 0002AF7D mov ebx, [esi+0xC34]
    W32(c.esi + c.ebx * 4 + 0xBE0u, c.edx);  // 0002AF83 mov [esi+ebx*4+0xBE0], edx
    c.edx = R32(c.esi + 0xC34u);  // 0002AF8A mov edx, [esi+0xC34]
    c.ebx = Pop(c);  // 0002AF90 pop ebx
    W32(c.esi + c.ecx * 4 + 0xC08u, c.edx);  // 0002AF91 mov [esi+ecx*4+0xC08], edx
    W32(c.esi + c.eax * 4 + 0xC08u, c.edi);  // 0002AF98 mov [esi+eax*4+0xC08], edi
    c.edi = Pop(c);  // 0002AF9F pop edi
    c.esi = Pop(c);  // 0002AFA0 pop esi
    c.ebp = Pop(c);  // 0002AFA1 pop ebp
    return Ret(c);  // 0002AFA2 ret
}

// RagdollPhysPool_Free (0002B0A0): a ragdoll (eax) handed back to its pool: its bodies destroyed (PhysRagdoll_DestroyBodies) and swapped with the last one in use, or the pool re-initialised (PhysPool6_Init) when it was the only one
void RagdollPhysPool_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0002B0A0 push ebx
    Push(c, c.ebp);  // 0002B0A1 push ebp
    Push(c, c.esi);  // 0002B0A2 push esi
    c.esi = c.ecx;  // 0002B0A3 mov esi, ecx
    c.ebp = R32(c.esi + 0xB010u);  // 0002B0A5 mov ebp, [esi+0xB010]
    Push(c, c.edi);  // 0002B0AB push edi
    c.edi = c.eax;  // 0002B0AC mov edi, eax
    c.ecx = c.edi;  // 0002B0AE mov ecx, edi
    c.ecx = c.ecx - c.ebp;  // 0002B0B0 sub ecx, ebp
    c.eax = 0x8BBC50C9u;  // 0002B0B2 mov eax, 0x8BBC50C9
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B0B7 imul ecx
    c.eax = R32(c.esi + 0xB014u);  // 0002B0B9 mov eax, [esi+0xB014]
    c.edx = c.edx + c.ecx;  // 0002B0BF add edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 12u);  // 0002B0C1 sar edx, 0x0C
    c.ebx = c.edx;  // 0002B0C4 mov ebx, edx
    c.ebx = c.ebx >> 31u;  // 0002B0C6 shr ebx, 0x1F
    c.ebx = c.ebx + c.edx;  // 0002B0C9 add ebx, edx
    ua = c.eax; ub = 0x1u;
    c.ebp = R32(c.esi + c.ebx * 4 + 0xAFF8u);  // 0002B0CE mov ebp, [esi+ebx*4+0xAFF8]
    if (ua == ub) {  // 0002B0D5 jnz 0x0002B0E1
        CallAt(c, 0x0002B740, 0x0002B0DC);  // 0002B0D7 call 0x0002B740
        c.edi = Pop(c);  // 0002B0DC pop edi
        c.esi = Pop(c);  // 0002B0DD pop esi
        c.ebp = Pop(c);  // 0002B0DE pop ebp
        c.ebx = Pop(c);  // 0002B0DF pop ebx
        return Ret(c);  // 0002B0E0 ret
    }
    CallAt(c, 0x00225A00, 0x0002B0E6);  // 0002B0E1 call 0x00225A00
    c.edi = R32(c.esi + 0xB014u);  // 0002B0E6 mov edi, [esi+0xB014]
    c.edx = R32(c.esi + 0xB010u);  // 0002B0EC mov edx, [esi+0xB010]
    c.edi = c.edi - 1u;  // 0002B0F2 dec edi
    W32(c.esi + 0xB014u, c.edi);  // 0002B0F3 mov [esi+0xB014], edi
    c.eax = c.edi;  // 0002B0F9 mov eax, edi
    c.edi = R32(c.esi + c.eax * 4 + 0xAFE0u);  // 0002B0FB mov edi, [esi+eax*4+0xAFE0]
    c.ecx = c.edi;  // 0002B102 mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 0002B104 sub ecx, edx
    c.eax = 0x8BBC50C9u;  // 0002B106 mov eax, 0x8BBC50C9
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B10B imul ecx
    c.edx = c.edx + c.ecx;  // 0002B10D add edx, ecx
    c.ecx = R32(c.esi + c.ebp * 4 + 0xAFE0u);  // 0002B10F mov ecx, [esi+ebp*4+0xAFE0]
    c.edx = uint32_t(int32_t(c.edx) >> 12u);  // 0002B116 sar edx, 0x0C
    W32(c.esi + c.ebp * 4 + 0xAFE0u, c.edi);  // 0002B119 mov [esi+ebp*4+0xAFE0], edi
    c.eax = c.edx;  // 0002B120 mov eax, edx
    c.eax = c.eax >> 31u;  // 0002B122 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0002B125 add eax, edx
    c.edx = R32(c.esi + 0xB014u);  // 0002B127 mov edx, [esi+0xB014]
    W32(c.esi + c.edx * 4 + 0xAFE0u, c.ecx);  // 0002B12D mov [esi+edx*4+0xAFE0], ecx
    c.ecx = R32(c.esi + 0xB014u);  // 0002B134 mov ecx, [esi+0xB014]
    W32(c.esi + c.ebx * 4 + 0xAFF8u, c.ecx);  // 0002B13A mov [esi+ebx*4+0xAFF8], ecx
    c.edi = Pop(c);  // 0002B141 pop edi
    W32(c.esi + c.eax * 4 + 0xAFF8u, c.ebp);  // 0002B142 mov [esi+eax*4+0xAFF8], ebp
    c.esi = Pop(c);  // 0002B149 pop esi
    c.ebp = Pop(c);  // 0002B14A pop ebp
    c.ebx = Pop(c);  // 0002B14B pop ebx
    return Ret(c);  // 0002B14C ret
}

// PhysObjPool_Free (0002B150): an object (eax) handed back to the pool in ecx: swapped with the last one in use through the index tables (+0x1860, +0x18D8), or the pool re-initialised (PhysPool12_Init) when it was the only one
void PhysObjPool_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0002B150 push ebp
    c.ebp = R32(c.ecx + 0x1950u);  // 0002B151 mov ebp, [ecx+0x1950]
    c.eax = c.eax - c.ebp;  // 0002B157 sub eax, ebp
    c.edx = c.eax;  // 0002B159 mov edx, eax
    c.eax = 0x4EC4EC4Fu;  // 0002B15B mov eax, 0x4EC4EC4F
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B160 imul edx
    c.eax = R32(c.ecx + 0x1954u);  // 0002B162 mov eax, [ecx+0x1954]
    Push(c, c.esi);  // 0002B168 push esi
    c.edx = uint32_t(int32_t(c.edx) >> 6u);  // 0002B169 sar edx, 0x06
    c.esi = c.edx;  // 0002B16C mov esi, edx
    c.esi = c.esi >> 31u;  // 0002B16E shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 0002B171 add esi, edx
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 0002B176 push edi
    c.edi = R32(c.ecx + c.esi * 4 + 0x18D8u);  // 0002B177 mov edi, [ecx+esi*4+0x18D8]
    if (ua == ub) {  // 0002B17E jnz 0x0002B18A
        c.edi = Pop(c);  // 0002B180 pop edi
        c.esi = Pop(c);  // 0002B181 pop esi
        c.edx = c.ecx;  // 0002B182 mov edx, ecx
        c.ebp = Pop(c);  // 0002B184 pop ebp
        return Jump(c, 0x0002B7F0);  // 0002B185 jmp 0x0002B7F0
    }
    c.eax = c.eax - 1u;  // 0002B18A dec eax
    W32(c.ecx + 0x1954u, c.eax);  // 0002B18B mov [ecx+0x1954], eax
    Push(c, c.ebx);  // 0002B191 push ebx
    c.ebx = R32(c.ecx + c.eax * 4 + 0x1860u);  // 0002B192 mov ebx, [ecx+eax*4+0x1860]
    c.edx = c.ebx;  // 0002B199 mov edx, ebx
    c.edx = c.edx - c.ebp;  // 0002B19B sub edx, ebp
    c.eax = 0x4EC4EC4Fu;  // 0002B19D mov eax, 0x4EC4EC4F
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B1A2 imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 6u);  // 0002B1A4 sar edx, 0x06
    c.eax = c.edx;  // 0002B1A7 mov eax, edx
    c.eax = c.eax >> 31u;  // 0002B1A9 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0002B1AC add eax, edx
    c.edx = R32(c.ecx + c.edi * 4 + 0x1860u);  // 0002B1AE mov edx, [ecx+edi*4+0x1860]
    W32(c.ecx + c.edi * 4 + 0x1860u, c.ebx);  // 0002B1B5 mov [ecx+edi*4+0x1860], ebx
    c.ebx = R32(c.ecx + 0x1954u);  // 0002B1BC mov ebx, [ecx+0x1954]
    W32(c.ecx + c.ebx * 4 + 0x1860u, c.edx);  // 0002B1C2 mov [ecx+ebx*4+0x1860], edx
    c.edx = R32(c.ecx + 0x1954u);  // 0002B1C9 mov edx, [ecx+0x1954]
    c.ebx = Pop(c);  // 0002B1CF pop ebx
    W32(c.ecx + c.esi * 4 + 0x18D8u, c.edx);  // 0002B1D0 mov [ecx+esi*4+0x18D8], edx
    W32(c.ecx + c.eax * 4 + 0x18D8u, c.edi);  // 0002B1D7 mov [ecx+eax*4+0x18D8], edi
    c.edi = Pop(c);  // 0002B1DE pop edi
    c.esi = Pop(c);  // 0002B1DF pop esi
    c.ebp = Pop(c);  // 0002B1E0 pop ebp
    return Ret(c);  // 0002B1E1 ret
}

// VehiclePhysPool_Free (0002B300): a vehicle physics object (eax) handed back to its pool: swapped with the last one in use (+0xAA0, +0xAB4), or the pool reset (0x2B8C0) when it was the only one
void VehiclePhysPool_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0002B300 push ebp
    c.ebp = R32(c.ecx + 0xAC8u);  // 0002B301 mov ebp, [ecx+0xAC8]
    c.eax = c.eax - c.ebp;  // 0002B307 sub eax, ebp
    c.edx = c.eax;  // 0002B309 mov edx, eax
    c.eax = 0x78787879u;  // 0002B30B mov eax, 0x78787879
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B310 imul edx
    c.eax = R32(c.ecx + 0xACCu);  // 0002B312 mov eax, [ecx+0xACC]
    Push(c, c.esi);  // 0002B318 push esi
    c.edx = uint32_t(int32_t(c.edx) >> 8u);  // 0002B319 sar edx, 0x08
    c.esi = c.edx;  // 0002B31C mov esi, edx
    c.esi = c.esi >> 31u;  // 0002B31E shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 0002B321 add esi, edx
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 0002B326 push edi
    c.edi = R32(c.ecx + c.esi * 4 + 0xAB4u);  // 0002B327 mov edi, [ecx+esi*4+0xAB4]
    if (ua == ub) {  // 0002B32E jnz 0x0002B33A
        c.edi = Pop(c);  // 0002B330 pop edi
        c.esi = Pop(c);  // 0002B331 pop esi
        c.eax = c.ecx;  // 0002B332 mov eax, ecx
        c.ebp = Pop(c);  // 0002B334 pop ebp
        return Jump(c, 0x0002B8C0);  // 0002B335 jmp 0x0002B8C0
    }
    c.eax = c.eax - 1u;  // 0002B33A dec eax
    W32(c.ecx + 0xACCu, c.eax);  // 0002B33B mov [ecx+0xACC], eax
    Push(c, c.ebx);  // 0002B341 push ebx
    c.ebx = R32(c.ecx + c.eax * 4 + 0xAA0u);  // 0002B342 mov ebx, [ecx+eax*4+0xAA0]
    c.edx = c.ebx;  // 0002B349 mov edx, ebx
    c.edx = c.edx - c.ebp;  // 0002B34B sub edx, ebp
    c.eax = 0x78787879u;  // 0002B34D mov eax, 0x78787879
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B352 imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 8u);  // 0002B354 sar edx, 0x08
    c.eax = c.edx;  // 0002B357 mov eax, edx
    c.eax = c.eax >> 31u;  // 0002B359 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0002B35C add eax, edx
    c.edx = R32(c.ecx + c.edi * 4 + 0xAA0u);  // 0002B35E mov edx, [ecx+edi*4+0xAA0]
    W32(c.ecx + c.edi * 4 + 0xAA0u, c.ebx);  // 0002B365 mov [ecx+edi*4+0xAA0], ebx
    c.ebx = R32(c.ecx + 0xACCu);  // 0002B36C mov ebx, [ecx+0xACC]
    W32(c.ecx + c.ebx * 4 + 0xAA0u, c.edx);  // 0002B372 mov [ecx+ebx*4+0xAA0], edx
    c.edx = R32(c.ecx + 0xACCu);  // 0002B379 mov edx, [ecx+0xACC]
    c.ebx = Pop(c);  // 0002B37F pop ebx
    W32(c.ecx + c.esi * 4 + 0xAB4u, c.edx);  // 0002B380 mov [ecx+esi*4+0xAB4], edx
    W32(c.ecx + c.eax * 4 + 0xAB4u, c.edi);  // 0002B387 mov [ecx+eax*4+0xAB4], edi
    c.edi = Pop(c);  // 0002B38E pop edi
    c.esi = Pop(c);  // 0002B38F pop esi
    c.ebp = Pop(c);  // 0002B390 pop ebp
    return Ret(c);  // 0002B391 ret
}

// Vec4_ClampSplat (0002B990): the vector in ecx clamped between two scalars (each splatted to four lanes) into eax
void Vec4_ClampSplat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0002B990 push ebp
    c.ebp = c.esp;  // 0002B991 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0002B993 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 0002B996 sub esp, 0x1C
    c.edx = R32(c.ebp + 0x8u);  // 0002B999 mov edx, [ebp+0x08]
    LoadSS(c, 1, R32(c.edx));  // 0002B99C movss xmm1, dword ptr [edx]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002B9A0 movaps xmm0, [ecx]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0002B9A3 shufps xmm1, xmm1, 0x00
    c.xmm[2] = c.xmm[1];  // 0002B9A7 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002B9AA movaps [esp+0x0C], xmm0
    { c.xmm[2].u[0] = sse_cmp(c.xmm[2].f[0], c.xmm[0].f[0], 2); }  // 0002B9AF cmpss xmm2, xmm0, 0x02
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0002B9B4 movss [esp+0x0C], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002B9BA movaps xmm2, [esp+0x0C]
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 0002B9BF movmskps edx, xmm2
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 0002B9C2 xor dl, 0xFF
    ua = (c.edx & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 0002B9C8 push esi
    if ((ua & ub) == 0) goto loc_0002B9D3;  // 0002B9C9 jz 0x0002B9D3
loc_0002B9CB:
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0002B9CB movaps [eax], xmm1
    c.esi = Pop(c);  // 0002B9CE pop esi
    c.esp = c.ebp;  // 0002B9CF mov esp, ebp
    c.ebp = Pop(c);  // 0002B9D1 pop ebp
    return Ret(c);  // 0002B9D2 ret
loc_0002B9D3:
    c.edx = R32(c.ebp + 0xCu);  // 0002B9D3 mov edx, [ebp+0x0C]
    LoadSS(c, 1, R32(c.edx));  // 0002B9D6 movss xmm1, dword ptr [edx]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0002B9DA shufps xmm1, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0002B9DE movaps [esp+0x10], xmm1
    { c.xmm[0].u[0] = sse_cmp(c.xmm[0].f[0], c.xmm[1].f[0], 2); }  // 0002B9E3 cmpss xmm0, xmm1, 0x02
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0002B9E8 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002B9EE movaps xmm0, [esp+0x10]
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 0002B9F3 movmskps edx, xmm0
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 0002B9F6 xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_0002B9CB;  // 0002B9FC jnz 0x0002B9CB
    c.esi = R32(c.ecx);  // 0002B9FE mov esi, [ecx]
    c.edx = c.eax;  // 0002BA00 mov edx, eax
    W32(c.edx, c.esi);  // 0002BA02 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0002BA04 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0002BA07 mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 0002BA0A mov esi, [ecx+0x08]
    W32(c.edx + 0x8u, c.esi);  // 0002BA0D mov [edx+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 0002BA10 mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 0002BA13 mov [edx+0x0C], ecx
    c.esi = Pop(c);  // 0002BA16 pop esi
    c.esp = c.ebp;  // 0002BA17 mov esp, ebp
    c.ebp = Pop(c);  // 0002BA19 pop ebp
    return Ret(c);  // 0002BA1A ret
}

// Phys_GjkContact (000B25D0): a contact from the closest points of two shapes (Gjk_ClosestPoints): normal and depth
void Phys_GjkContact(X86Context& c) {
    Push(c, c.ebp);  // 000B25D0 push ebp
    c.ebp = c.esp;  // 000B25D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B25D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 000B25D6 sub esp, 0x1C
    c.eax = R32(0x8BD430u);  // 000B25D9 mov eax, [0x008BD430]
    c.ecx = R32(c.ebp + 0x10u);  // 000B25DE mov ecx, [ebp+0x10]
    c.edx = R32(c.ebp + 0xCu);  // 000B25E1 mov edx, [ebp+0x0C]
    Push(c, c.esi);  // 000B25E4 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000B25E5 mov esi, [ebp+0x14]
    Push(c, 0x0u);  // 000B25E8 push 0x00
    Push(c, 0x0u);  // 000B25EA push 0x00
    Push(c, 0x0u);  // 000B25EC push 0x00
    Push(c, 0x0u);  // 000B25EE push 0x00
    Push(c, 0x0u);  // 000B25F0 push 0x00
    Push(c, c.eax);  // 000B25F2 push eax
    c.eax = R32(c.ebp + 0x8u);  // 000B25F3 mov eax, [ebp+0x08]
    Push(c, c.esi);  // 000B25F6 push esi
    Push(c, c.ecx);  // 000B25F7 push ecx
    Push(c, c.edx);  // 000B25F8 push edx
    Push(c, c.eax);  // 000B25F9 push eax
    CallAt(c, 0x000B1B40, 0x000B25FF);  // 000B25FA call 0x000B1B40
    c.esp = c.esp + 0x28u;  // 000B25FF add esp, 0x28
    if (c.eax == 0x1u) {  // 000B2605 jnz 0x000B26B8
        { uint32_t ea = (uint32_t)(c.esi + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B260B movaps xmm0, [esi+0x20]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B260F mulps xmm0, xmm0
        c.xmm[1] = c.xmm[0];  // 000B2612 movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 000B2615 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B2618 shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B261C shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B2620 addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B2624 addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B2628 movaps [esp+0x10], xmm0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B262D movss xmm0, dword ptr [esp+0x10]
        if (c.xmm[0].f[0] > F(0x8BD434u)) {  // 000B263A jbe 0x000B26B3
            x87_push(c, double(F(c.esp + 0x10u)));  // 000B263C fld [esp+0x10]
            c.eax = c.esi + 0x10u;  // 000B2640 lea eax, [esi+0x10]
            { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000B2643 fsqrt
            c.ecx = c.eax;  // 000B2645 mov ecx, eax
            FstpF(c, c.esp + 0xCu);  // 000B2647 fstp [esp+0x0C]
            LoadSS(c, 0, R32(c.esp + 0xCu));  // 000B264B movss xmm0, dword ptr [esp+0x0C]
            { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000B2651 shufps xmm0, xmm0, 0x00
            c.xmm[1] = c.xmm[0];  // 000B2655 movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B2658 shufps xmm1, xmm0, 0x00
            { uint32_t ea = (uint32_t)(c.esi + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B265C movaps xmm0, [esi+0x20]
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000B2660 divps xmm0, xmm1
            LoadSS(c, 1, R32(0x7CCE08u));  // 000B2663 movss xmm1, dword ptr [0x007CCE08]
            { uint32_t ea = (uint32_t)(c.esi + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B266B movaps [esi+0x20], xmm0
            { uint32_t ea = (uint32_t)(c.esi + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B266F movaps xmm0, [esi+0x20]
            { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B2673 shufps xmm1, xmm1, 0x00
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B2677 mulps xmm0, xmm1
            { uint32_t ea = (uint32_t)(c.esi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B267A movaps xmm1, [esi]
            { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000B267D subps xmm1, xmm0
            { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B2680 movaps [esi], xmm1
            c.edx = R32(c.ecx);  // 000B2683 mov edx, [ecx]
            W32(c.esp + 0x10u, c.edx);  // 000B2685 mov [esp+0x10], edx
            c.edx = R32(c.ecx + 0x4u);  // 000B2689 mov edx, [ecx+0x04]
            W32(c.esp + 0x14u, c.edx);  // 000B268C mov [esp+0x14], edx
            c.edx = R32(c.ecx + 0x8u);  // 000B2690 mov edx, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 000B2693 mov ecx, [ecx+0x0C]
            W32(c.esp + 0x18u, c.edx);  // 000B2696 mov [esp+0x18], edx
            W32(c.esp + 0x1Cu, c.ecx);  // 000B269A mov [esp+0x1C], ecx
            { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B269E movaps xmm1, [esp+0x10]
            { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B26A3 addps xmm1, xmm0
            { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B26A6 movaps [eax], xmm1
            c.eax = 0x1u;  // 000B26A9 mov eax, 0x01
            c.esi = Pop(c);  // 000B26AE pop esi
            c.esp = c.ebp;  // 000B26AF mov esp, ebp
            c.ebp = Pop(c);  // 000B26B1 pop ebp
            return Ret(c);  // 000B26B2 ret
        }
        c.eax = 0x2u;  // 000B26B3 mov eax, 0x02
    }
    c.esi = Pop(c);  // 000B26B8 pop esi
    c.esp = c.ebp;  // 000B26B9 mov esp, ebp
    c.ebp = Pop(c);  // 000B26BB pop ebp
    return Ret(c);  // 000B26BC ret
}

// PhysRagdoll_AddEmptySlots (000B3360): n empty entries pushed onto each of a ragdoll's three slot lists (+0x28, +0x58, +0x88, counts at +0x2C, +0x5C, +0x8C) while there is room
void PhysRagdoll_AddEmptySlots(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000B3360 mov eax, [esp+0x04]
    if (int32_t(c.eax) <= 0) goto loc_000B33D7;  // 000B3366 jle 0x000B33D7
    Push(c, c.esi);  // 000B3368 push esi
    c.esi = c.eax;  // 000B3369 mov esi, eax
    goto loc_000B3370;  // 000B336B jmp 0x000B3370
loc_000B3370:
    c.eax = R32(c.ecx + 0x2Cu);  // 000B3370 mov eax, [ecx+0x2C]
    if (int32_t(c.eax) >= int32_t(0xAu)) {  // 000B3376 jl 0x000B337C
        c.eax = 0u;  // 000B3378 xor eax, eax
        goto loc_000B3388;  // 000B337A jmp 0x000B3388
    }
    c.edx = R32(c.ecx + 0x28u);  // 000B337C mov edx, [ecx+0x28]
    c.edx = c.edx + c.eax * 4;  // 000B337F lea edx, [edx+eax*4]
    c.eax = c.eax + 1u;  // 000B3382 inc eax
    W32(c.ecx + 0x2Cu, c.eax);  // 000B3383 mov [ecx+0x2C], eax
    c.eax = c.edx;  // 000B3386 mov eax, edx
loc_000B3388:
    W32(c.eax, 0x0u);  // 000B3388 mov dword ptr [eax], 0x00
    c.eax = R32(c.ecx + 0x5Cu);  // 000B338E mov eax, [ecx+0x5C]
    if (int32_t(c.eax) >= int32_t(0xAu)) {  // 000B3394 jl 0x000B339A
        c.eax = 0u;  // 000B3396 xor eax, eax
        goto loc_000B33A6;  // 000B3398 jmp 0x000B33A6
    }
    c.edx = R32(c.ecx + 0x58u);  // 000B339A mov edx, [ecx+0x58]
    c.edx = c.edx + c.eax * 4;  // 000B339D lea edx, [edx+eax*4]
    c.eax = c.eax + 1u;  // 000B33A0 inc eax
    W32(c.ecx + 0x5Cu, c.eax);  // 000B33A1 mov [ecx+0x5C], eax
    c.eax = c.edx;  // 000B33A4 mov eax, edx
loc_000B33A6:
    W32(c.eax, 0x0u);  // 000B33A6 mov dword ptr [eax], 0x00
    c.eax = R32(c.ecx + 0x8Cu);  // 000B33AC mov eax, [ecx+0x8C]
    if (int32_t(c.eax) >= int32_t(0xAu)) {  // 000B33B5 jl 0x000B33BB
        c.eax = 0u;  // 000B33B7 xor eax, eax
        goto loc_000B33CD;  // 000B33B9 jmp 0x000B33CD
    }
    c.edx = R32(c.ecx + 0x88u);  // 000B33BB mov edx, [ecx+0x88]
    c.edx = c.edx + c.eax * 4;  // 000B33C1 lea edx, [edx+eax*4]
    c.eax = c.eax + 1u;  // 000B33C4 inc eax
    W32(c.ecx + 0x8Cu, c.eax);  // 000B33C5 mov [ecx+0x8C], eax
    c.eax = c.edx;  // 000B33CB mov eax, edx
loc_000B33CD:
    c.esi = c.esi - 1u;  // 000B33CD dec esi
    ua = c.esi;
    W32(c.eax, 0x0u);  // 000B33CE mov dword ptr [eax], 0x00
    if (ua != 0) goto loc_000B3370;  // 000B33D4 jnz 0x000B3370
    c.esi = Pop(c);  // 000B33D6 pop esi
loc_000B33D7:
    return Ret(c, 0x4);  // 000B33D7 ret 0x04
}

// PhysRagdoll_SolveJointPositions (000B33E0): each of a ragdoll's joints snapped to its anchor (PhysJoint_SnapBodyToAnchor) in a loop
void PhysRagdoll_SolveJointPositions(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;  // 000B33E0 sub esp, 0x08
    Push(c, c.ebx);  // 000B33E3 push ebx
    Push(c, c.ebp);  // 000B33E4 push ebp
    Push(c, c.esi);  // 000B33E5 push esi
    Push(c, c.edi);  // 000B33E6 push edi
    c.ebx = c.ecx;  // 000B33E7 mov ebx, ecx
    c.ebp = 0u;  // 000B33E9 xor ebp, ebp
    goto loc_000B33F0;  // 000B33EB jmp 0x000B33F0
loc_000B33F0:
    c.eax = R32(0x8BD470u);  // 000B33F0 mov eax, [0x008BD470]
    c.ebp = c.ebp + 1u;  // 000B33F5 inc ebp
    if (int32_t(c.ebp) >= int32_t(c.eax)) goto loc_000B3451;  // 000B33F8 jnl 0x000B3451
    c.esi = R32(c.ebx + 0x58u);  // 000B33FA mov esi, [ebx+0x58]
    c.eax = R32(c.ebx + 0x5Cu);  // 000B33FD mov eax, [ebx+0x5C]
    c.xmm[0] = X86Xmm{};  // 000B3400 xorps xmm0, xmm0
    c.ecx = c.esi;  // 000B3403 mov ecx, esi
    c.edi = c.ecx + c.eax * 4;  // 000B3405 lea edi, [ecx+eax*4]
    ua = c.edi; ub = c.esi;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000B340A movss [esp+0x10], xmm0
    if (ua == ub) goto loc_000B3451;  // 000B3410 jz 0x000B3451
loc_000B3412:
    c.ecx = R32(c.esi);  // 000B3412 mov ecx, [esi]
    if (c.ecx == 0) goto loc_000B343B;  // 000B3416 jz 0x000B343B
    CallAt(c, 0x000B7770, 0x000B341D);  // 000B3418 call 0x000B7770
    FstpF(c, c.esp + 0x14u);  // 000B341D fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x10u)));  // 000B3421 fld [esp+0x10]
    x87_push(c, double(F(c.esp + 0x14u)));  // 000B3425 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B3429 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B342B fstp st0
    if (!(da > db)) goto loc_000B343B;  // 000B342D jbe 0x000B343B
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000B342F movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000B3435 movss [esp+0x10], xmm0
loc_000B343B:
    c.esi = c.esi + 0x4u;  // 000B343B add esi, 0x04
    if (c.esi != c.edi) goto loc_000B3412;  // 000B3440 jnz 0x000B3412
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B3442 movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] > F(0x83EFFCu)) goto loc_000B33F0;  // 000B344F jnbe 0x000B33F0
loc_000B3451:
    c.edi = Pop(c);  // 000B3451 pop edi
    c.esi = Pop(c);  // 000B3452 pop esi
    c.ebp = Pop(c);  // 000B3453 pop ebp
    c.ebx = Pop(c);  // 000B3454 pop ebx
    c.esp = c.esp + 0x8u;  // 000B3455 add esp, 0x08
    return Ret(c);  // 000B3458 ret
}

// PhysRagdoll_AttachBodyToObject (000B35B0): a ragdoll body tied to an object: the object's physics record found or made, a 0x50 constraint set between the two points, and the object listed on the ragdoll
void PhysRagdoll_AttachBodyToObject(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000B35B0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000B35B1 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 000B35B5 push esi
    c.esi = c.ecx;  // 000B35B6 mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 000B35B8 mov eax, [esi+0x28]
    if (R32(c.eax + c.ebx * 4) != 0x0u) {  // 000B35BF jz 0x000B3638
        Push(c, c.ebp);  // 000B35C1 push ebp
        c.ebp = R32(c.esp + 0x10u);  // 000B35C2 mov ebp, [esp+0x10]
        Push(c, c.edi);  // 000B35C6 push edi
        Push(c, c.ebp);  // 000B35C7 push ebp
        CallAt(c, 0x000B44A0, 0x000B35CD);  // 000B35C8 call 0x000B44A0
        c.edi = c.eax;  // 000B35CD mov edi, eax
        c.esp = c.esp + 0x4u;  // 000B35CF add esp, 0x04
        if (c.edi == 0) {  // 000B35D4 jnz 0x000B35E5
            CallAt(c, 0x000B4B10, 0x000B35DB);  // 000B35D6 call 0x000B4B10
            c.edi = c.eax;  // 000B35DB mov edi, eax
            Push(c, c.ebp);  // 000B35DD push ebp
            c.ecx = c.edi;  // 000B35DE mov ecx, edi
            CallAt(c, 0x000BBDE0, 0x000B35E5);  // 000B35E0 call 0x000BBDE0
        }
        c.ecx = R32(c.esi + 0x28u);  // 000B35E5 mov ecx, [esi+0x28]
        c.edx = R32(c.ecx + c.ebx * 4);  // 000B35E8 mov edx, [ecx+ebx*4]
        Push(c, c.edi);  // 000B35EB push edi
        Push(c, c.edx);  // 000B35EC push edx
        CallAt(c, 0x000B47E0, 0x000B35F2);  // 000B35ED call 0x000B47E0
        c.ecx = R32(c.esp + 0x28u);  // 000B35F2 mov ecx, [esp+0x28]
        c.ebx = c.eax;  // 000B35F6 mov ebx, eax
        c.eax = R32(c.esp + 0x24u);  // 000B35F8 mov eax, [esp+0x24]
        c.esp = c.esp + 0x8u;  // 000B35FC add esp, 0x08
        Push(c, c.eax);  // 000B35FF push eax
        Push(c, c.ecx);  // 000B3600 push ecx
        c.ecx = c.ebx;  // 000B3601 mov ecx, ebx
        CallAt(c, 0x000B92A0, 0x000B3608);  // 000B3603 call 0x000B92A0
        Push(c, c.edi);  // 000B3608 push edi
        c.ecx = c.esi;  // 000B3609 mov ecx, esi
        CallAt(c, 0x000B3F90, 0x000B3610);  // 000B360B call 0x000B3F90
        c.eax = R32(c.esi + 0xECu);  // 000B3610 mov eax, [esi+0xEC]
        ua = c.eax; ub = 0xAu;
        c.edi = Pop(c);  // 000B3619 pop edi
        c.ebp = Pop(c);  // 000B361A pop ebp
        if (int32_t(ua) >= int32_t(ub)) {  // 000B361B jl 0x000B3626
            c.ecx = 0u;  // 000B361D xor ecx, ecx
            c.esi = Pop(c);  // 000B361F pop esi
            W32(c.ecx, c.ebx);  // 000B3620 mov [ecx], ebx
            c.ebx = Pop(c);  // 000B3622 pop ebx
            return Ret(c, 0x10);  // 000B3623 ret 0x10
        }
        c.edx = R32(c.esi + 0xE8u);  // 000B3626 mov edx, [esi+0xE8]
        c.ecx = c.edx + c.eax * 4;  // 000B362C lea ecx, [edx+eax*4]
        c.eax = c.eax + 1u;  // 000B362F inc eax
        W32(c.esi + 0xECu, c.eax);  // 000B3630 mov [esi+0xEC], eax
        W32(c.ecx, c.ebx);  // 000B3636 mov [ecx], ebx
    }
    c.esi = Pop(c);  // 000B3638 pop esi
    c.ebx = Pop(c);  // 000B3639 pop ebx
    return Ret(c, 0x10);  // 000B363A ret 0x10
}

// PhysRagdoll_DampBodyLinear (000B3960): a ragdoll body's (index edx) linear motion damped from the ragdoll's factors (+0, +4, +8), its damping state (+0x470 to +0x484) reset
void PhysRagdoll_DampBodyLinear(X86Context& c) {
    Push(c, c.ebp);  // 000B3960 push ebp
    c.ebp = c.esp;  // 000B3961 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B3963 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 000B3966 sub esp, 0x3C
    c.edx = R32(c.ebp + 0x8u);  // 000B3969 mov edx, [ebp+0x08]
    c.eax = R32(c.ecx + 0x28u);  // 000B396C mov eax, [ecx+0x28]
    c.eax = c.eax + c.edx * 4;  // 000B396F lea eax, [eax+edx*4]
    Push(c, c.esi);  // 000B3972 push esi
    c.esi = R32(c.eax);  // 000B3973 mov esi, [eax]
    c.edx = 0u;  // 000B3975 xor edx, edx
    if (c.esi != c.edx) {  // 000B3979 jz 0x000B3A72
        c.xmm[0] = X86Xmm{};  // 000B397F xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB9Cu));  // 000B3982 movss xmm1, dword ptr [0x0083EB9C]
        LoadSS(c, 2, R32(0x83EB20u));  // 000B398A movss xmm2, dword ptr [0x0083EB20]
        W32(c.ecx + 0x480u, c.xmm[1].u[0]);  // 000B3992 movss [ecx+0x480], xmm1
        W32(c.ecx + 0x474u, c.xmm[0].u[0]);  // 000B399A movss [ecx+0x474], xmm0
        W32(c.ecx + 0x484u, c.xmm[0].u[0]);  // 000B39A2 movss [ecx+0x484], xmm0
        W8(c.ecx + 0x470u, uint8_t((c.edx & 0xFF)));  // 000B39AA mov byte ptr [ecx+0x470], dl
        W8(c.ecx + 0x478u, uint8_t((c.edx & 0xFF)));  // 000B39B0 mov byte ptr [ecx+0x478], dl
        c.ecx = R32(c.ebp + 0xCu);  // 000B39B6 mov ecx, [ebp+0x0C]
        c.eax = R32(c.eax);  // 000B39B9 mov eax, [eax]
        { uint32_t ea = (uint32_t)(c.eax + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B39BB movaps xmm0, [eax+0xD0]
        { uint32_t ea = (uint32_t)(0x7CCE20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B39C2 movaps xmm3, [0x007CCE20]
        c.xmm[1] = c.xmm[2];  // 000B39C9 movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x8u);  // 000B39CC subss xmm1, [ecx+0x08]
        c.xmm[4] = c.xmm[0];  // 000B39D1 movaps xmm4, xmm0
        c.eax = c.eax + 0x110u;  // 000B39D4 add eax, 0x110
        c.edx = c.eax;  // 000B39D9 mov edx, eax
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B39DB shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000B39DF mulps xmm4, xmm1
        c.xmm[1] = c.xmm[3];  // 000B39E2 movaps xmm1, xmm3
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000B39E5 xorps xmm1, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B39E8 movaps [esp+0x30], xmm1
        c.xmm[1] = c.xmm[2];  // 000B39ED movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x4u);  // 000B39F0 subss xmm1, [ecx+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 000B39F5 subss xmm2, [ecx]
        c.xmm[4] = c.xmm[0];  // 000B39F9 movaps xmm4, xmm0
        c.xmm[2].u[0] = c.xmm[2].u[0];  // 000B39FC movss xmm2, xmm2
        { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000B3A00 shufps xmm2, xmm2, 0x00
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B3A04 mulps xmm0, xmm2
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B3A07 shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000B3A0B mulps xmm4, xmm1
        c.xmm[1] = c.xmm[3];  // 000B3A0E movaps xmm1, xmm3
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 000B3A11 xorps xmm3, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000B3A14 movaps [esp+0x10], xmm3
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B3A19 movss xmm0, dword ptr [esp+0x10]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000B3A1F movss [esp+0x10], xmm0
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000B3A25 xorps xmm1, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B3A28 movaps [esp+0x20], xmm1
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 000B3A2D movss xmm0, dword ptr [esp+0x24]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000B3A33 movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 000B3A39 movss xmm0, dword ptr [esp+0x38]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000B3A3F movss [esp+0x18], xmm0
        c.ecx = c.esp + 0x10u;  // 000B3A45 lea ecx, [esp+0x10]
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B3A49 movups xmm0, [ecx]
        c.ecx = R32(c.edx);  // 000B3A4C mov ecx, [edx]
        W32(c.esp + 0x10u, c.ecx);  // 000B3A4E mov [esp+0x10], ecx
        c.ecx = R32(c.edx + 0x4u);  // 000B3A52 mov ecx, [edx+0x04]
        W32(c.esp + 0x14u, c.ecx);  // 000B3A55 mov [esp+0x14], ecx
        c.ecx = R32(c.edx + 0x8u);  // 000B3A59 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000B3A5C mov edx, [edx+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 000B3A5F mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 000B3A63 mov [esp+0x1C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B3A67 movaps xmm1, [esp+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B3A6C addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B3A6F movaps [eax], xmm1
    }
    c.esi = Pop(c);  // 000B3A72 pop esi
    c.esp = c.ebp;  // 000B3A73 mov esp, ebp
    c.ebp = Pop(c);  // 000B3A75 pop ebp
    return Ret(c, 0x8);  // 000B3A76 ret 0x08
}

// PhysRagdoll_DampBodyAngular (000B3A80): a ragdoll body's angular motion damped from the ragdoll's factors, as PhysRagdoll_DampBodyLinear does for the linear one
void PhysRagdoll_DampBodyAngular(X86Context& c) {
    Push(c, c.ebp);  // 000B3A80 push ebp
    c.ebp = c.esp;  // 000B3A81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B3A83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 000B3A86 sub esp, 0x3C
    c.edx = R32(c.ebp + 0x8u);  // 000B3A89 mov edx, [ebp+0x08]
    c.eax = R32(c.ecx + 0x28u);  // 000B3A8C mov eax, [ecx+0x28]
    c.eax = c.eax + c.edx * 4;  // 000B3A8F lea eax, [eax+edx*4]
    Push(c, c.esi);  // 000B3A92 push esi
    c.esi = R32(c.eax);  // 000B3A93 mov esi, [eax]
    c.edx = 0u;  // 000B3A95 xor edx, edx
    if (c.esi != c.edx) {  // 000B3A99 jz 0x000B3B92
        c.xmm[0] = X86Xmm{};  // 000B3A9F xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB9Cu));  // 000B3AA2 movss xmm1, dword ptr [0x0083EB9C]
        LoadSS(c, 2, R32(0x83EB20u));  // 000B3AAA movss xmm2, dword ptr [0x0083EB20]
        W32(c.ecx + 0x480u, c.xmm[1].u[0]);  // 000B3AB2 movss [ecx+0x480], xmm1
        W32(c.ecx + 0x474u, c.xmm[0].u[0]);  // 000B3ABA movss [ecx+0x474], xmm0
        W32(c.ecx + 0x484u, c.xmm[0].u[0]);  // 000B3AC2 movss [ecx+0x484], xmm0
        W8(c.ecx + 0x470u, uint8_t((c.edx & 0xFF)));  // 000B3ACA mov byte ptr [ecx+0x470], dl
        W8(c.ecx + 0x478u, uint8_t((c.edx & 0xFF)));  // 000B3AD0 mov byte ptr [ecx+0x478], dl
        c.ecx = R32(c.ebp + 0xCu);  // 000B3AD6 mov ecx, [ebp+0x0C]
        c.eax = R32(c.eax);  // 000B3AD9 mov eax, [eax]
        { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B3ADB movaps xmm0, [eax+0xE0]
        { uint32_t ea = (uint32_t)(0x7CCE20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B3AE2 movaps xmm3, [0x007CCE20]
        c.xmm[1] = c.xmm[2];  // 000B3AE9 movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x8u);  // 000B3AEC subss xmm1, [ecx+0x08]
        c.xmm[4] = c.xmm[0];  // 000B3AF1 movaps xmm4, xmm0
        c.eax = c.eax + 0x120u;  // 000B3AF4 add eax, 0x120
        c.edx = c.eax;  // 000B3AF9 mov edx, eax
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B3AFB shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000B3AFF mulps xmm4, xmm1
        c.xmm[1] = c.xmm[3];  // 000B3B02 movaps xmm1, xmm3
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000B3B05 xorps xmm1, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B3B08 movaps [esp+0x30], xmm1
        c.xmm[1] = c.xmm[2];  // 000B3B0D movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x4u);  // 000B3B10 subss xmm1, [ecx+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 000B3B15 subss xmm2, [ecx]
        c.xmm[4] = c.xmm[0];  // 000B3B19 movaps xmm4, xmm0
        c.xmm[2].u[0] = c.xmm[2].u[0];  // 000B3B1C movss xmm2, xmm2
        { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000B3B20 shufps xmm2, xmm2, 0x00
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B3B24 mulps xmm0, xmm2
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B3B27 shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000B3B2B mulps xmm4, xmm1
        c.xmm[1] = c.xmm[3];  // 000B3B2E movaps xmm1, xmm3
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 000B3B31 xorps xmm3, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000B3B34 movaps [esp+0x10], xmm3
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B3B39 movss xmm0, dword ptr [esp+0x10]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000B3B3F movss [esp+0x10], xmm0
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000B3B45 xorps xmm1, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B3B48 movaps [esp+0x20], xmm1
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 000B3B4D movss xmm0, dword ptr [esp+0x24]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000B3B53 movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 000B3B59 movss xmm0, dword ptr [esp+0x38]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000B3B5F movss [esp+0x18], xmm0
        c.ecx = c.esp + 0x10u;  // 000B3B65 lea ecx, [esp+0x10]
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B3B69 movups xmm0, [ecx]
        c.ecx = R32(c.edx);  // 000B3B6C mov ecx, [edx]
        W32(c.esp + 0x10u, c.ecx);  // 000B3B6E mov [esp+0x10], ecx
        c.ecx = R32(c.edx + 0x4u);  // 000B3B72 mov ecx, [edx+0x04]
        W32(c.esp + 0x14u, c.ecx);  // 000B3B75 mov [esp+0x14], ecx
        c.ecx = R32(c.edx + 0x8u);  // 000B3B79 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000B3B7C mov edx, [edx+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 000B3B7F mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 000B3B83 mov [esp+0x1C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B3B87 movaps xmm1, [esp+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B3B8C addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B3B8F movaps [eax], xmm1
    }
    c.esi = Pop(c);  // 000B3B92 pop esi
    c.esp = c.ebp;  // 000B3B93 mov esp, ebp
    c.ebp = Pop(c);  // 000B3B95 pop ebp
    return Ret(c, 0x8);  // 000B3B96 ret 0x08
}

// PhysRagdoll_AddVelocityForce (000B3C00): each body of a ragdoll whose velocity along the direction is below the target given a velocity change toward it
void PhysRagdoll_AddVelocityForce(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B3C00 push ebp
    c.ebp = c.esp;  // 000B3C01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B3C03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 000B3C06 sub esp, 0x38
    c.eax = R32(c.ebp + 0x8u);  // 000B3C09 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B3C0C movups xmm1, [eax]
    c.xmm[0] = c.xmm[1];  // 000B3C0F movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B3C12 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B3C15 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B3C18 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000B3C1B shufps xmm3, xmm0, 0x55
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000B3C1F shufps xmm2, xmm0, 0xAA
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000B3C23 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B3C27 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B3C2B movaps [esp+0x18], xmm0
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 000B3C30 movss xmm3, dword ptr [esp+0x18]
    fa = c.xmm[3].f[0]; fb = F(0x83ED50u);
    Push(c, c.esi);  // 000B3C3D push esi
    Push(c, c.edi);  // 000B3C3E push edi
    if (!(fa > fb)) goto loc_000B3CF8;  // 000B3C3F jbe 0x000B3CF8
    c.eax = R32(c.ecx + 0x28u);  // 000B3C45 mov eax, [ecx+0x28]
    c.ecx = R32(c.ecx + 0x2Cu);  // 000B3C48 mov ecx, [ecx+0x2C]
    c.edx = c.eax + c.ecx * 4;  // 000B3C4B lea edx, [eax+ecx*4]
    if (c.edx == c.eax) goto loc_000B3CF8;  // 000B3C50 jz 0x000B3CF8
    c.xmm[4] = X86Xmm{};  // 000B3C56 xorps xmm4, xmm4
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 000B3C59 movss xmm2, dword ptr [esp+0x2C]
loc_000B3C60:
    c.ecx = R32(c.eax);  // 000B3C60 mov ecx, [eax]
    if (c.ecx == 0) goto loc_000B3CED;  // 000B3C64 jz 0x000B3CED
    { uint32_t ea = (uint32_t)(c.ecx + 0xD0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B3C6A movaps xmm5, [ecx+0xD0]
    c.xmm[0] = c.xmm[1];  // 000B3C71 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B3C74 subps xmm0, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B3C77 mulps xmm0, xmm1
    c.xmm[5] = c.xmm[0];  // 000B3C7A movaps xmm5, xmm0
    c.xmm[6] = c.xmm[0];  // 000B3C7D movaps xmm6, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 000B3C80 shufps xmm5, xmm0, 0xAA
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 000B3C84 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000B3C88 addss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 000B3C8C addss xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B3C90 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000B3C95 movss xmm0, dword ptr [esp+0x30]
    if (!(c.xmm[0].f[0] >= c.xmm[4].f[0])) goto loc_000B3CED;  // 000B3C9E jb 0x000B3CED
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 000B3CA0 divss xmm0, xmm3
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B3CA4 movss xmm0, xmm0
    c.esi = c.esp + 0x20u;  // 000B3CA8 lea esi, [esp+0x20]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000B3CAC shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B3CB0 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B3CB3 movups [esi], xmm0
    c.ecx = c.ecx + 0x110u;  // 000B3CB6 add ecx, 0x110
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 000B3CBC movss [esp+0x2C], xmm2
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B3CC2 movups xmm0, [esi]
    c.esi = c.ecx;  // 000B3CC5 mov esi, ecx
    c.edi = R32(c.esi);  // 000B3CC7 mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 000B3CC9 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 000B3CCD mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000B3CD0 mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 000B3CD4 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000B3CD7 mov esi, [esi+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 000B3CDA mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.esi);  // 000B3CDE mov [esp+0x1C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B3CE2 movaps xmm5, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 000B3CE7 addps xmm5, xmm0
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 000B3CEA movaps [ecx], xmm5
loc_000B3CED:
    c.eax = c.eax + 0x4u;  // 000B3CED add eax, 0x04
    if (c.eax != c.edx) goto loc_000B3C60;  // 000B3CF2 jnz 0x000B3C60
loc_000B3CF8:
    c.edi = Pop(c);  // 000B3CF8 pop edi
    c.esi = Pop(c);  // 000B3CF9 pop esi
    c.esp = c.ebp;  // 000B3CFA mov esp, ebp
    c.ebp = Pop(c);  // 000B3CFC pop ebp
    return Ret(c, 0x4);  // 000B3CFD ret 0x04
}

// PhysRagdoll_FreeBone (000B3EF0): a ragdoll bone (edx) handed back to its pool: swapped with the last one in use (+0x320, +0x348), or the pool reset (RagdollSlotPool50_Reset) when it was the only one
void PhysRagdoll_FreeBone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 000B3EF0 mov edx, [esp+0x04]
    Push(c, c.ebp);  // 000B3EF4 push ebp
    c.ebp = R32(c.ecx + 0x370u);  // 000B3EF5 mov ebp, [ecx+0x370]
    c.edx = c.edx - c.ebp;  // 000B3EFB sub edx, ebp
    c.eax = 0x66666667u;  // 000B3EFD mov eax, 0x66666667
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B3F02 imul edx
    c.eax = R32(c.ecx + 0x374u);  // 000B3F04 mov eax, [ecx+0x374]
    Push(c, c.esi);  // 000B3F0A push esi
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 000B3F0B sar edx, 0x05
    c.esi = c.edx;  // 000B3F0E mov esi, edx
    c.esi = c.esi >> 31u;  // 000B3F10 shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 000B3F13 add esi, edx
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 000B3F18 push edi
    c.edi = R32(c.ecx + c.esi * 4 + 0x348u);  // 000B3F19 mov edi, [ecx+esi*4+0x348]
    if (ua == ub) {  // 000B3F20 jnz 0x000B3F2D
        CallAt(c, 0x0002B3A0, 0x000B3F27);  // 000B3F22 call 0x0002B3A0
        c.edi = Pop(c);  // 000B3F27 pop edi
        c.esi = Pop(c);  // 000B3F28 pop esi
        c.ebp = Pop(c);  // 000B3F29 pop ebp
        return Ret(c, 0x4);  // 000B3F2A ret 0x04
    }
    c.eax = c.eax - 1u;  // 000B3F2D dec eax
    W32(c.ecx + 0x374u, c.eax);  // 000B3F2E mov [ecx+0x374], eax
    Push(c, c.ebx);  // 000B3F34 push ebx
    c.ebx = R32(c.ecx + c.eax * 4 + 0x320u);  // 000B3F35 mov ebx, [ecx+eax*4+0x320]
    c.edx = c.ebx;  // 000B3F3C mov edx, ebx
    c.edx = c.edx - c.ebp;  // 000B3F3E sub edx, ebp
    c.eax = 0x66666667u;  // 000B3F40 mov eax, 0x66666667
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B3F45 imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 000B3F47 sar edx, 0x05
    c.eax = c.edx;  // 000B3F4A mov eax, edx
    c.eax = c.eax >> 31u;  // 000B3F4C shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B3F4F add eax, edx
    c.edx = R32(c.ecx + c.edi * 4 + 0x320u);  // 000B3F51 mov edx, [ecx+edi*4+0x320]
    W32(c.ecx + c.edi * 4 + 0x320u, c.ebx);  // 000B3F58 mov [ecx+edi*4+0x320], ebx
    c.ebx = R32(c.ecx + 0x374u);  // 000B3F5F mov ebx, [ecx+0x374]
    W32(c.ecx + c.ebx * 4 + 0x320u, c.edx);  // 000B3F65 mov [ecx+ebx*4+0x320], edx
    c.edx = R32(c.ecx + 0x374u);  // 000B3F6C mov edx, [ecx+0x374]
    c.ebx = Pop(c);  // 000B3F72 pop ebx
    W32(c.ecx + c.esi * 4 + 0x348u, c.edx);  // 000B3F73 mov [ecx+esi*4+0x348], edx
    W32(c.ecx + c.eax * 4 + 0x348u, c.edi);  // 000B3F7A mov [ecx+eax*4+0x348], edi
    c.edi = Pop(c);  // 000B3F81 pop edi
    c.esi = Pop(c);  // 000B3F82 pop esi
    c.ebp = Pop(c);  // 000B3F83 pop ebp
    return Ret(c, 0x4);  // 000B3F84 ret 0x04
}

// PhysPool1c0_Free (000B5AE0): a 0x1C0-byte object handed back to its pool (0xB57A0 when it was the last one)
void PhysPool1c0_Free(X86Context& c) {
    c.eax = R32(c.ecx);  // 000B5AE0 mov eax, [ecx]
    Push(c, c.ebp);  // 000B5AE2 push ebp
    Push(c, c.esi);  // 000B5AE3 push esi
    c.esi = R32(c.esp + 0xCu);  // 000B5AE4 mov esi, [esp+0x0C]
    c.esi = c.esi - c.eax;  // 000B5AE8 sub esi, eax
    c.eax = 0x92492493u;  // 000B5AEA mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5AEF imul esi
    c.eax = R32(c.ecx + 0x8u);  // 000B5AF1 mov eax, [ecx+0x08]
    c.edx = c.edx + c.esi;  // 000B5AF4 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 8u);  // 000B5AF6 sar edx, 0x08
    Push(c, c.edi);  // 000B5AF9 push edi
    c.edi = c.edx;  // 000B5AFA mov edi, edx
    c.edi = c.edi >> 31u;  // 000B5AFC shr edi, 0x1F
    c.edi = c.edi + c.edx;  // 000B5AFF add edi, edx
    c.ebp = R32(c.eax + c.edi * 4);  // 000B5B01 mov ebp, [eax+edi*4]
    c.eax = R32(c.ecx + 0x10u);  // 000B5B04 mov eax, [ecx+0x10]
    if (c.eax == 0x1u) {  // 000B5B0A jnz 0x000B5B17
        CallAt(c, 0x000B57A0, 0x000B5B11);  // 000B5B0C call 0x000B57A0
        c.edi = Pop(c);  // 000B5B11 pop edi
        c.esi = Pop(c);  // 000B5B12 pop esi
        c.ebp = Pop(c);  // 000B5B13 pop ebp
        return Ret(c, 0x4);  // 000B5B14 ret 0x04
    }
    c.edx = R32(c.ecx);  // 000B5B17 mov edx, [ecx]
    c.eax = c.eax - 1u;  // 000B5B19 dec eax
    W32(c.ecx + 0x10u, c.eax);  // 000B5B1A mov [ecx+0x10], eax
    Push(c, c.ebx);  // 000B5B1D push ebx
    c.ebx = R32(c.ecx + 0x4u);  // 000B5B1E mov ebx, [ecx+0x04]
    c.eax = R32(c.ebx + c.eax * 4);  // 000B5B21 mov eax, [ebx+eax*4]
    c.esi = c.eax;  // 000B5B24 mov esi, eax
    c.esi = c.esi - c.edx;  // 000B5B26 sub esi, edx
    W32(c.esp + 0x14u, c.eax);  // 000B5B28 mov [esp+0x14], eax
    c.eax = 0x92492493u;  // 000B5B2C mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5B31 imul esi
    c.edx = c.edx + c.esi;  // 000B5B33 add edx, esi
    c.esi = R32(c.esp + 0x14u);  // 000B5B35 mov esi, [esp+0x14]
    c.edx = uint32_t(int32_t(c.edx) >> 8u);  // 000B5B39 sar edx, 0x08
    c.eax = c.edx;  // 000B5B3C mov eax, edx
    c.eax = c.eax >> 31u;  // 000B5B3E shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B5B41 add eax, edx
    c.edx = R32(c.ebx + c.ebp * 4);  // 000B5B43 mov edx, [ebx+ebp*4]
    W32(c.ebx + c.ebp * 4, c.esi);  // 000B5B46 mov [ebx+ebp*4], esi
    c.esi = R32(c.ecx + 0x10u);  // 000B5B49 mov esi, [ecx+0x10]
    c.ebx = R32(c.ecx + 0x4u);  // 000B5B4C mov ebx, [ecx+0x04]
    W32(c.ebx + c.esi * 4, c.edx);  // 000B5B4F mov [ebx+esi*4], edx
    c.esi = R32(c.ecx + 0x10u);  // 000B5B52 mov esi, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B5B55 mov edx, [ecx+0x08]
    W32(c.edx + c.edi * 4, c.esi);  // 000B5B58 mov [edx+edi*4], esi
    c.ecx = R32(c.ecx + 0x8u);  // 000B5B5B mov ecx, [ecx+0x08]
    c.ebx = Pop(c);  // 000B5B5E pop ebx
    c.edi = Pop(c);  // 000B5B5F pop edi
    c.esi = Pop(c);  // 000B5B60 pop esi
    W32(c.ecx + c.eax * 4, c.ebp);  // 000B5B61 mov [ecx+eax*4], ebp
    c.ebp = Pop(c);  // 000B5B64 pop ebp
    return Ret(c, 0x4);  // 000B5B65 ret 0x04
}

// PhysBodyPool_Free (000B5B70): a body handed back to its pool (0xB57E0 when it was the last one)
void PhysBodyPool_Free(X86Context& c) {
    c.eax = R32(c.ecx);  // 000B5B70 mov eax, [ecx]
    Push(c, c.ebp);  // 000B5B72 push ebp
    Push(c, c.esi);  // 000B5B73 push esi
    c.esi = R32(c.esp + 0xCu);  // 000B5B74 mov esi, [esp+0x0C]
    c.esi = c.esi - c.eax;  // 000B5B78 sub esi, eax
    c.eax = 0xB21642C9u;  // 000B5B7A mov eax, 0xB21642C9
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5B7F imul esi
    c.eax = R32(c.ecx + 0x8u);  // 000B5B81 mov eax, [ecx+0x08]
    c.edx = c.edx + c.esi;  // 000B5B84 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 8u);  // 000B5B86 sar edx, 0x08
    Push(c, c.edi);  // 000B5B89 push edi
    c.edi = c.edx;  // 000B5B8A mov edi, edx
    c.edi = c.edi >> 31u;  // 000B5B8C shr edi, 0x1F
    c.edi = c.edi + c.edx;  // 000B5B8F add edi, edx
    c.ebp = R32(c.eax + c.edi * 4);  // 000B5B91 mov ebp, [eax+edi*4]
    c.eax = R32(c.ecx + 0x10u);  // 000B5B94 mov eax, [ecx+0x10]
    if (c.eax == 0x1u) {  // 000B5B9A jnz 0x000B5BA7
        CallAt(c, 0x000B57E0, 0x000B5BA1);  // 000B5B9C call 0x000B57E0
        c.edi = Pop(c);  // 000B5BA1 pop edi
        c.esi = Pop(c);  // 000B5BA2 pop esi
        c.ebp = Pop(c);  // 000B5BA3 pop ebp
        return Ret(c, 0x4);  // 000B5BA4 ret 0x04
    }
    c.edx = R32(c.ecx);  // 000B5BA7 mov edx, [ecx]
    c.eax = c.eax - 1u;  // 000B5BA9 dec eax
    W32(c.ecx + 0x10u, c.eax);  // 000B5BAA mov [ecx+0x10], eax
    Push(c, c.ebx);  // 000B5BAD push ebx
    c.ebx = R32(c.ecx + 0x4u);  // 000B5BAE mov ebx, [ecx+0x04]
    c.eax = R32(c.ebx + c.eax * 4);  // 000B5BB1 mov eax, [ebx+eax*4]
    c.esi = c.eax;  // 000B5BB4 mov esi, eax
    c.esi = c.esi - c.edx;  // 000B5BB6 sub esi, edx
    W32(c.esp + 0x14u, c.eax);  // 000B5BB8 mov [esp+0x14], eax
    c.eax = 0xB21642C9u;  // 000B5BBC mov eax, 0xB21642C9
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5BC1 imul esi
    c.edx = c.edx + c.esi;  // 000B5BC3 add edx, esi
    c.esi = R32(c.esp + 0x14u);  // 000B5BC5 mov esi, [esp+0x14]
    c.edx = uint32_t(int32_t(c.edx) >> 8u);  // 000B5BC9 sar edx, 0x08
    c.eax = c.edx;  // 000B5BCC mov eax, edx
    c.eax = c.eax >> 31u;  // 000B5BCE shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B5BD1 add eax, edx
    c.edx = R32(c.ebx + c.ebp * 4);  // 000B5BD3 mov edx, [ebx+ebp*4]
    W32(c.ebx + c.ebp * 4, c.esi);  // 000B5BD6 mov [ebx+ebp*4], esi
    c.esi = R32(c.ecx + 0x10u);  // 000B5BD9 mov esi, [ecx+0x10]
    c.ebx = R32(c.ecx + 0x4u);  // 000B5BDC mov ebx, [ecx+0x04]
    W32(c.ebx + c.esi * 4, c.edx);  // 000B5BDF mov [ebx+esi*4], edx
    c.esi = R32(c.ecx + 0x10u);  // 000B5BE2 mov esi, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B5BE5 mov edx, [ecx+0x08]
    W32(c.edx + c.edi * 4, c.esi);  // 000B5BE8 mov [edx+edi*4], esi
    c.ecx = R32(c.ecx + 0x8u);  // 000B5BEB mov ecx, [ecx+0x08]
    c.ebx = Pop(c);  // 000B5BEE pop ebx
    c.edi = Pop(c);  // 000B5BEF pop edi
    c.esi = Pop(c);  // 000B5BF0 pop esi
    W32(c.ecx + c.eax * 4, c.ebp);  // 000B5BF1 mov [ecx+eax*4], ebp
    c.ebp = Pop(c);  // 000B5BF4 pop ebp
    return Ret(c, 0x4);  // 000B5BF5 ret 0x04
}

// PhysConstraintPool30_Free (000B5C00): a 0x30-byte constraint handed back to its pool (0xB5820 when it was the last one)
void PhysConstraintPool30_Free(X86Context& c) {
    Push(c, c.ebx);  // 000B5C00 push ebx
    Push(c, c.esi);  // 000B5C01 push esi
    c.esi = R32(c.esp + 0xCu);  // 000B5C02 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 000B5C06 push edi
    c.edi = R32(c.ecx);  // 000B5C07 mov edi, [ecx]
    c.edx = c.esi;  // 000B5C09 mov edx, esi
    c.edx = c.edx - c.edi;  // 000B5C0B sub edx, edi
    c.eax = 0x2AAAAAABu;  // 000B5C0D mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5C12 imul edx
    c.eax = R32(c.ecx + 0x8u);  // 000B5C14 mov eax, [ecx+0x08]
    c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 000B5C17 sar edx, 0x03
    c.edi = c.edx;  // 000B5C1A mov edi, edx
    c.edi = c.edi >> 31u;  // 000B5C1C shr edi, 0x1F
    c.edi = c.edi + c.edx;  // 000B5C1F add edi, edx
    c.ebx = R32(c.eax + c.edi * 4);  // 000B5C21 mov ebx, [eax+edi*4]
    if (R32(c.ecx + 0x10u) == 0x1u) {  // 000B5C28 jnz 0x000B5C35
        CallAt(c, 0x000B5820, 0x000B5C2F);  // 000B5C2A call 0x000B5820
        c.edi = Pop(c);  // 000B5C2F pop edi
        c.esi = Pop(c);  // 000B5C30 pop esi
        c.ebx = Pop(c);  // 000B5C31 pop ebx
        return Ret(c, 0x4);  // 000B5C32 ret 0x04
    }
    c.esi = R32(c.esi + 0x2Cu);  // 000B5C35 mov esi, [esi+0x2C]
    if (c.esi != 0) {  // 000B5C3A jz 0x000B5C42
        W32(c.esi, 0x0u);  // 000B5C3C mov dword ptr [esi], 0x00
    }
    c.edx = R32(c.ecx + 0x10u);  // 000B5C42 mov edx, [ecx+0x10]
    c.esi = R32(c.ecx + 0x4u);  // 000B5C45 mov esi, [ecx+0x04]
    c.edx = c.edx - 1u;  // 000B5C48 dec edx
    W32(c.ecx + 0x10u, c.edx);  // 000B5C49 mov [ecx+0x10], edx
    c.eax = c.edx;  // 000B5C4C mov eax, edx
    Push(c, c.ebp);  // 000B5C4E push ebp
    c.ebp = R32(c.esi + c.eax * 4);  // 000B5C4F mov ebp, [esi+eax*4]
    c.eax = R32(c.ecx);  // 000B5C52 mov eax, [ecx]
    c.edx = c.ebp;  // 000B5C54 mov edx, ebp
    c.edx = c.edx - c.eax;  // 000B5C56 sub edx, eax
    c.eax = 0x2AAAAAABu;  // 000B5C58 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5C5D imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 000B5C5F sar edx, 0x03
    c.eax = c.edx;  // 000B5C62 mov eax, edx
    c.eax = c.eax >> 31u;  // 000B5C64 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B5C67 add eax, edx
    c.edx = R32(c.esi + c.ebx * 4);  // 000B5C69 mov edx, [esi+ebx*4]
    W32(c.esi + c.ebx * 4, c.ebp);  // 000B5C6C mov [esi+ebx*4], ebp
    c.esi = R32(c.ecx + 0x10u);  // 000B5C6F mov esi, [ecx+0x10]
    c.ebp = R32(c.ecx + 0x4u);  // 000B5C72 mov ebp, [ecx+0x04]
    W32(c.ebp + c.esi * 4, c.edx);  // 000B5C75 mov [ebp+esi*4], edx
    c.esi = R32(c.ecx + 0x10u);  // 000B5C79 mov esi, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B5C7C mov edx, [ecx+0x08]
    W32(c.edx + c.edi * 4, c.esi);  // 000B5C7F mov [edx+edi*4], esi
    c.ecx = R32(c.ecx + 0x8u);  // 000B5C82 mov ecx, [ecx+0x08]
    c.ebp = Pop(c);  // 000B5C85 pop ebp
    c.edi = Pop(c);  // 000B5C86 pop edi
    c.esi = Pop(c);  // 000B5C87 pop esi
    W32(c.ecx + c.eax * 4, c.ebx);  // 000B5C88 mov [ecx+eax*4], ebx
    c.ebx = Pop(c);  // 000B5C8B pop ebx
    return Ret(c, 0x4);  // 000B5C8C ret 0x04
}

// PhysConstraintPool50_Free (000B5C90): a 0x50-byte constraint handed back to its pool (swap with the last used, or 0xB5880 when it was the last one)
void PhysConstraintPool50_Free(X86Context& c) {
    c.eax = R32(c.ecx);  // 000B5C90 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 000B5C92 mov edx, [esp+0x04]
    c.edx = c.edx - c.eax;  // 000B5C96 sub edx, eax
    c.eax = 0x66666667u;  // 000B5C98 mov eax, 0x66666667
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5C9D imul edx
    c.eax = R32(c.ecx + 0x8u);  // 000B5C9F mov eax, [ecx+0x08]
    Push(c, c.ebx);  // 000B5CA2 push ebx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 000B5CA3 sar edx, 0x05
    Push(c, c.esi);  // 000B5CA6 push esi
    c.esi = c.edx;  // 000B5CA7 mov esi, edx
    c.esi = c.esi >> 31u;  // 000B5CA9 shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 000B5CAC add esi, edx
    c.ebx = R32(c.eax + c.esi * 4);  // 000B5CAE mov ebx, [eax+esi*4]
    c.eax = R32(c.ecx + 0x10u);  // 000B5CB1 mov eax, [ecx+0x10]
    if (c.eax == 0x1u) {  // 000B5CB7 jnz 0x000B5CC3
        CallAt(c, 0x000B5880, 0x000B5CBE);  // 000B5CB9 call 0x000B5880
        c.esi = Pop(c);  // 000B5CBE pop esi
        c.ebx = Pop(c);  // 000B5CBF pop ebx
        return Ret(c, 0x4);  // 000B5CC0 ret 0x04
    }
    Push(c, c.ebp);  // 000B5CC3 push ebp
    c.eax = c.eax - 1u;  // 000B5CC4 dec eax
    W32(c.ecx + 0x10u, c.eax);  // 000B5CC5 mov [ecx+0x10], eax
    Push(c, c.edi);  // 000B5CC8 push edi
    c.edi = R32(c.ecx + 0x4u);  // 000B5CC9 mov edi, [ecx+0x04]
    c.ebp = R32(c.edi + c.eax * 4);  // 000B5CCC mov ebp, [edi+eax*4]
    c.eax = R32(c.ecx);  // 000B5CCF mov eax, [ecx]
    c.edx = c.ebp;  // 000B5CD1 mov edx, ebp
    c.edx = c.edx - c.eax;  // 000B5CD3 sub edx, eax
    c.eax = 0x66666667u;  // 000B5CD5 mov eax, 0x66666667
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5CDA imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 000B5CDC sar edx, 0x05
    c.eax = c.edx;  // 000B5CDF mov eax, edx
    c.eax = c.eax >> 31u;  // 000B5CE1 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B5CE4 add eax, edx
    c.edx = R32(c.edi + c.ebx * 4);  // 000B5CE6 mov edx, [edi+ebx*4]
    W32(c.edi + c.ebx * 4, c.ebp);  // 000B5CE9 mov [edi+ebx*4], ebp
    c.edi = R32(c.ecx + 0x10u);  // 000B5CEC mov edi, [ecx+0x10]
    c.ebp = R32(c.ecx + 0x4u);  // 000B5CEF mov ebp, [ecx+0x04]
    W32(c.ebp + c.edi * 4, c.edx);  // 000B5CF2 mov [ebp+edi*4], edx
    c.edi = R32(c.ecx + 0x10u);  // 000B5CF6 mov edi, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B5CF9 mov edx, [ecx+0x08]
    W32(c.edx + c.esi * 4, c.edi);  // 000B5CFC mov [edx+esi*4], edi
    c.ecx = R32(c.ecx + 0x8u);  // 000B5CFF mov ecx, [ecx+0x08]
    c.edi = Pop(c);  // 000B5D02 pop edi
    c.ebp = Pop(c);  // 000B5D03 pop ebp
    c.esi = Pop(c);  // 000B5D04 pop esi
    W32(c.ecx + c.eax * 4, c.ebx);  // 000B5D05 mov [ecx+eax*4], ebx
    c.ebx = Pop(c);  // 000B5D08 pop ebx
    return Ret(c, 0x4);  // 000B5D09 ret 0x04
}

// PhysConstraintPoolF0_Free (000B5D10): a 0xF0-byte constraint handed back to its pool (PhysConstraintPoolF0_Reset when it was the last one)
void PhysConstraintPoolF0_Free(X86Context& c) {
    c.eax = R32(c.ecx);  // 000B5D10 mov eax, [ecx]
    Push(c, c.ebp);  // 000B5D12 push ebp
    Push(c, c.esi);  // 000B5D13 push esi
    c.esi = R32(c.esp + 0xCu);  // 000B5D14 mov esi, [esp+0x0C]
    c.esi = c.esi - c.eax;  // 000B5D18 sub esi, eax
    c.eax = 0x88888889u;  // 000B5D1A mov eax, 0x88888889
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5D1F imul esi
    c.eax = R32(c.ecx + 0x8u);  // 000B5D21 mov eax, [ecx+0x08]
    c.edx = c.edx + c.esi;  // 000B5D24 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 000B5D26 sar edx, 0x07
    Push(c, c.edi);  // 000B5D29 push edi
    c.edi = c.edx;  // 000B5D2A mov edi, edx
    c.edi = c.edi >> 31u;  // 000B5D2C shr edi, 0x1F
    c.edi = c.edi + c.edx;  // 000B5D2F add edi, edx
    c.ebp = R32(c.eax + c.edi * 4);  // 000B5D31 mov ebp, [eax+edi*4]
    c.eax = R32(c.ecx + 0x10u);  // 000B5D34 mov eax, [ecx+0x10]
    if (c.eax == 0x1u) {  // 000B5D3A jnz 0x000B5D47
        CallAt(c, 0x000B58C0, 0x000B5D41);  // 000B5D3C call 0x000B58C0
        c.edi = Pop(c);  // 000B5D41 pop edi
        c.esi = Pop(c);  // 000B5D42 pop esi
        c.ebp = Pop(c);  // 000B5D43 pop ebp
        return Ret(c, 0x4);  // 000B5D44 ret 0x04
    }
    c.edx = R32(c.ecx);  // 000B5D47 mov edx, [ecx]
    c.eax = c.eax - 1u;  // 000B5D49 dec eax
    W32(c.ecx + 0x10u, c.eax);  // 000B5D4A mov [ecx+0x10], eax
    Push(c, c.ebx);  // 000B5D4D push ebx
    c.ebx = R32(c.ecx + 0x4u);  // 000B5D4E mov ebx, [ecx+0x04]
    c.eax = R32(c.ebx + c.eax * 4);  // 000B5D51 mov eax, [ebx+eax*4]
    c.esi = c.eax;  // 000B5D54 mov esi, eax
    c.esi = c.esi - c.edx;  // 000B5D56 sub esi, edx
    W32(c.esp + 0x14u, c.eax);  // 000B5D58 mov [esp+0x14], eax
    c.eax = 0x88888889u;  // 000B5D5C mov eax, 0x88888889
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5D61 imul esi
    c.edx = c.edx + c.esi;  // 000B5D63 add edx, esi
    c.esi = R32(c.esp + 0x14u);  // 000B5D65 mov esi, [esp+0x14]
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 000B5D69 sar edx, 0x07
    c.eax = c.edx;  // 000B5D6C mov eax, edx
    c.eax = c.eax >> 31u;  // 000B5D6E shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B5D71 add eax, edx
    c.edx = R32(c.ebx + c.ebp * 4);  // 000B5D73 mov edx, [ebx+ebp*4]
    W32(c.ebx + c.ebp * 4, c.esi);  // 000B5D76 mov [ebx+ebp*4], esi
    c.esi = R32(c.ecx + 0x10u);  // 000B5D79 mov esi, [ecx+0x10]
    c.ebx = R32(c.ecx + 0x4u);  // 000B5D7C mov ebx, [ecx+0x04]
    W32(c.ebx + c.esi * 4, c.edx);  // 000B5D7F mov [ebx+esi*4], edx
    c.esi = R32(c.ecx + 0x10u);  // 000B5D82 mov esi, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B5D85 mov edx, [ecx+0x08]
    W32(c.edx + c.edi * 4, c.esi);  // 000B5D88 mov [edx+edi*4], esi
    c.ecx = R32(c.ecx + 0x8u);  // 000B5D8B mov ecx, [ecx+0x08]
    c.ebx = Pop(c);  // 000B5D8E pop ebx
    c.edi = Pop(c);  // 000B5D8F pop edi
    c.esi = Pop(c);  // 000B5D90 pop esi
    W32(c.ecx + c.eax * 4, c.ebp);  // 000B5D91 mov [ecx+eax*4], ebp
    c.ebp = Pop(c);  // 000B5D94 pop ebp
    return Ret(c, 0x4);  // 000B5D95 ret 0x04
}

// PhysConstraintPool60_Free (000B5DA0): a 0x60-byte constraint handed back to its pool (swap with the last used, or 0xB5900 when it was the last one)
void PhysConstraintPool60_Free(X86Context& c) {
    c.eax = R32(c.ecx);  // 000B5DA0 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 000B5DA2 mov edx, [esp+0x04]
    c.edx = c.edx - c.eax;  // 000B5DA6 sub edx, eax
    c.eax = 0x2AAAAAABu;  // 000B5DA8 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5DAD imul edx
    c.eax = R32(c.ecx + 0x8u);  // 000B5DAF mov eax, [ecx+0x08]
    Push(c, c.ebx);  // 000B5DB2 push ebx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 000B5DB3 sar edx, 0x04
    Push(c, c.esi);  // 000B5DB6 push esi
    c.esi = c.edx;  // 000B5DB7 mov esi, edx
    c.esi = c.esi >> 31u;  // 000B5DB9 shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 000B5DBC add esi, edx
    c.ebx = R32(c.eax + c.esi * 4);  // 000B5DBE mov ebx, [eax+esi*4]
    c.eax = R32(c.ecx + 0x10u);  // 000B5DC1 mov eax, [ecx+0x10]
    if (c.eax == 0x1u) {  // 000B5DC7 jnz 0x000B5DD3
        CallAt(c, 0x000B5900, 0x000B5DCE);  // 000B5DC9 call 0x000B5900
        c.esi = Pop(c);  // 000B5DCE pop esi
        c.ebx = Pop(c);  // 000B5DCF pop ebx
        return Ret(c, 0x4);  // 000B5DD0 ret 0x04
    }
    Push(c, c.ebp);  // 000B5DD3 push ebp
    c.eax = c.eax - 1u;  // 000B5DD4 dec eax
    W32(c.ecx + 0x10u, c.eax);  // 000B5DD5 mov [ecx+0x10], eax
    Push(c, c.edi);  // 000B5DD8 push edi
    c.edi = R32(c.ecx + 0x4u);  // 000B5DD9 mov edi, [ecx+0x04]
    c.ebp = R32(c.edi + c.eax * 4);  // 000B5DDC mov ebp, [edi+eax*4]
    c.eax = R32(c.ecx);  // 000B5DDF mov eax, [ecx]
    c.edx = c.ebp;  // 000B5DE1 mov edx, ebp
    c.edx = c.edx - c.eax;  // 000B5DE3 sub edx, eax
    c.eax = 0x2AAAAAABu;  // 000B5DE5 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5DEA imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 000B5DEC sar edx, 0x04
    c.eax = c.edx;  // 000B5DEF mov eax, edx
    c.eax = c.eax >> 31u;  // 000B5DF1 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B5DF4 add eax, edx
    c.edx = R32(c.edi + c.ebx * 4);  // 000B5DF6 mov edx, [edi+ebx*4]
    W32(c.edi + c.ebx * 4, c.ebp);  // 000B5DF9 mov [edi+ebx*4], ebp
    c.edi = R32(c.ecx + 0x10u);  // 000B5DFC mov edi, [ecx+0x10]
    c.ebp = R32(c.ecx + 0x4u);  // 000B5DFF mov ebp, [ecx+0x04]
    W32(c.ebp + c.edi * 4, c.edx);  // 000B5E02 mov [ebp+edi*4], edx
    c.edi = R32(c.ecx + 0x10u);  // 000B5E06 mov edi, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B5E09 mov edx, [ecx+0x08]
    W32(c.edx + c.esi * 4, c.edi);  // 000B5E0C mov [edx+esi*4], edi
    c.ecx = R32(c.ecx + 0x8u);  // 000B5E0F mov ecx, [ecx+0x08]
    c.edi = Pop(c);  // 000B5E12 pop edi
    c.ebp = Pop(c);  // 000B5E13 pop ebp
    c.esi = Pop(c);  // 000B5E14 pop esi
    W32(c.ecx + c.eax * 4, c.ebx);  // 000B5E15 mov [ecx+eax*4], ebx
    c.ebx = Pop(c);  // 000B5E18 pop ebx
    return Ret(c, 0x4);  // 000B5E19 ret 0x04
}

// PhysConstraintPoolE0_Free (000B5E80): a 0xE0-byte constraint handed back to its pool (PhysConstraintPoolE0_Reset when it was the last one)
void PhysConstraintPoolE0_Free(X86Context& c) {
    c.eax = R32(c.ecx);  // 000B5E80 mov eax, [ecx]
    Push(c, c.ebp);  // 000B5E82 push ebp
    Push(c, c.esi);  // 000B5E83 push esi
    c.esi = R32(c.esp + 0xCu);  // 000B5E84 mov esi, [esp+0x0C]
    c.esi = c.esi - c.eax;  // 000B5E88 sub esi, eax
    c.eax = 0x92492493u;  // 000B5E8A mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5E8F imul esi
    c.eax = R32(c.ecx + 0x8u);  // 000B5E91 mov eax, [ecx+0x08]
    c.edx = c.edx + c.esi;  // 000B5E94 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 000B5E96 sar edx, 0x07
    Push(c, c.edi);  // 000B5E99 push edi
    c.edi = c.edx;  // 000B5E9A mov edi, edx
    c.edi = c.edi >> 31u;  // 000B5E9C shr edi, 0x1F
    c.edi = c.edi + c.edx;  // 000B5E9F add edi, edx
    c.ebp = R32(c.eax + c.edi * 4);  // 000B5EA1 mov ebp, [eax+edi*4]
    c.eax = R32(c.ecx + 0x10u);  // 000B5EA4 mov eax, [ecx+0x10]
    if (c.eax == 0x1u) {  // 000B5EAA jnz 0x000B5EB7
        CallAt(c, 0x000B5980, 0x000B5EB1);  // 000B5EAC call 0x000B5980
        c.edi = Pop(c);  // 000B5EB1 pop edi
        c.esi = Pop(c);  // 000B5EB2 pop esi
        c.ebp = Pop(c);  // 000B5EB3 pop ebp
        return Ret(c, 0x4);  // 000B5EB4 ret 0x04
    }
    c.edx = R32(c.ecx);  // 000B5EB7 mov edx, [ecx]
    c.eax = c.eax - 1u;  // 000B5EB9 dec eax
    W32(c.ecx + 0x10u, c.eax);  // 000B5EBA mov [ecx+0x10], eax
    Push(c, c.ebx);  // 000B5EBD push ebx
    c.ebx = R32(c.ecx + 0x4u);  // 000B5EBE mov ebx, [ecx+0x04]
    c.eax = R32(c.ebx + c.eax * 4);  // 000B5EC1 mov eax, [ebx+eax*4]
    c.esi = c.eax;  // 000B5EC4 mov esi, eax
    c.esi = c.esi - c.edx;  // 000B5EC6 sub esi, edx
    W32(c.esp + 0x14u, c.eax);  // 000B5EC8 mov [esp+0x14], eax
    c.eax = 0x92492493u;  // 000B5ECC mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5ED1 imul esi
    c.edx = c.edx + c.esi;  // 000B5ED3 add edx, esi
    c.esi = R32(c.esp + 0x14u);  // 000B5ED5 mov esi, [esp+0x14]
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 000B5ED9 sar edx, 0x07
    c.eax = c.edx;  // 000B5EDC mov eax, edx
    c.eax = c.eax >> 31u;  // 000B5EDE shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B5EE1 add eax, edx
    c.edx = R32(c.ebx + c.ebp * 4);  // 000B5EE3 mov edx, [ebx+ebp*4]
    W32(c.ebx + c.ebp * 4, c.esi);  // 000B5EE6 mov [ebx+ebp*4], esi
    c.esi = R32(c.ecx + 0x10u);  // 000B5EE9 mov esi, [ecx+0x10]
    c.ebx = R32(c.ecx + 0x4u);  // 000B5EEC mov ebx, [ecx+0x04]
    W32(c.ebx + c.esi * 4, c.edx);  // 000B5EEF mov [ebx+esi*4], edx
    c.esi = R32(c.ecx + 0x10u);  // 000B5EF2 mov esi, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B5EF5 mov edx, [ecx+0x08]
    W32(c.edx + c.edi * 4, c.esi);  // 000B5EF8 mov [edx+edi*4], esi
    c.ecx = R32(c.ecx + 0x8u);  // 000B5EFB mov ecx, [ecx+0x08]
    c.ebx = Pop(c);  // 000B5EFE pop ebx
    c.edi = Pop(c);  // 000B5EFF pop edi
    c.esi = Pop(c);  // 000B5F00 pop esi
    W32(c.ecx + c.eax * 4, c.ebp);  // 000B5F01 mov [ecx+eax*4], ebp
    c.ebp = Pop(c);  // 000B5F04 pop ebp
    return Ret(c, 0x4);  // 000B5F05 ret 0x04
}

// PhysConstraintPoolD0_Free (000B5F10): a 0xD0-byte constraint handed back to its pool (PhysConstraintPoolD0_Reset when it was the last one)
void PhysConstraintPoolD0_Free(X86Context& c) {
    c.eax = R32(c.ecx);  // 000B5F10 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 000B5F12 mov edx, [esp+0x04]
    c.edx = c.edx - c.eax;  // 000B5F16 sub edx, eax
    c.eax = 0x4EC4EC4Fu;  // 000B5F18 mov eax, 0x4EC4EC4F
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5F1D imul edx
    c.eax = R32(c.ecx + 0x8u);  // 000B5F1F mov eax, [ecx+0x08]
    Push(c, c.ebx);  // 000B5F22 push ebx
    c.edx = uint32_t(int32_t(c.edx) >> 6u);  // 000B5F23 sar edx, 0x06
    Push(c, c.esi);  // 000B5F26 push esi
    c.esi = c.edx;  // 000B5F27 mov esi, edx
    c.esi = c.esi >> 31u;  // 000B5F29 shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 000B5F2C add esi, edx
    c.ebx = R32(c.eax + c.esi * 4);  // 000B5F2E mov ebx, [eax+esi*4]
    c.eax = R32(c.ecx + 0x10u);  // 000B5F31 mov eax, [ecx+0x10]
    if (c.eax == 0x1u) {  // 000B5F37 jnz 0x000B5F43
        CallAt(c, 0x000B59C0, 0x000B5F3E);  // 000B5F39 call 0x000B59C0
        c.esi = Pop(c);  // 000B5F3E pop esi
        c.ebx = Pop(c);  // 000B5F3F pop ebx
        return Ret(c, 0x4);  // 000B5F40 ret 0x04
    }
    Push(c, c.ebp);  // 000B5F43 push ebp
    c.eax = c.eax - 1u;  // 000B5F44 dec eax
    W32(c.ecx + 0x10u, c.eax);  // 000B5F45 mov [ecx+0x10], eax
    Push(c, c.edi);  // 000B5F48 push edi
    c.edi = R32(c.ecx + 0x4u);  // 000B5F49 mov edi, [ecx+0x04]
    c.ebp = R32(c.edi + c.eax * 4);  // 000B5F4C mov ebp, [edi+eax*4]
    c.eax = R32(c.ecx);  // 000B5F4F mov eax, [ecx]
    c.edx = c.ebp;  // 000B5F51 mov edx, ebp
    c.edx = c.edx - c.eax;  // 000B5F53 sub edx, eax
    c.eax = 0x4EC4EC4Fu;  // 000B5F55 mov eax, 0x4EC4EC4F
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B5F5A imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 6u);  // 000B5F5C sar edx, 0x06
    c.eax = c.edx;  // 000B5F5F mov eax, edx
    c.eax = c.eax >> 31u;  // 000B5F61 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B5F64 add eax, edx
    c.edx = R32(c.edi + c.ebx * 4);  // 000B5F66 mov edx, [edi+ebx*4]
    W32(c.edi + c.ebx * 4, c.ebp);  // 000B5F69 mov [edi+ebx*4], ebp
    c.edi = R32(c.ecx + 0x10u);  // 000B5F6C mov edi, [ecx+0x10]
    c.ebp = R32(c.ecx + 0x4u);  // 000B5F6F mov ebp, [ecx+0x04]
    W32(c.ebp + c.edi * 4, c.edx);  // 000B5F72 mov [ebp+edi*4], edx
    c.edi = R32(c.ecx + 0x10u);  // 000B5F76 mov edi, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B5F79 mov edx, [ecx+0x08]
    W32(c.edx + c.esi * 4, c.edi);  // 000B5F7C mov [edx+esi*4], edi
    c.ecx = R32(c.ecx + 0x8u);  // 000B5F7F mov ecx, [ecx+0x08]
    c.edi = Pop(c);  // 000B5F82 pop edi
    c.ebp = Pop(c);  // 000B5F83 pop ebp
    c.esi = Pop(c);  // 000B5F84 pop esi
    W32(c.ecx + c.eax * 4, c.ebx);  // 000B5F85 mov [ecx+eax*4], ebx
    c.ebx = Pop(c);  // 000B5F88 pop ebx
    return Ret(c, 0x4);  // 000B5F89 ret 0x04
}

// PhysConstraintPool1B0_Free (000B6250): a 0x1B0-byte constraint handed back to its pool (0xB61B0 when it was the last one)
void PhysConstraintPool1B0_Free(X86Context& c) {
    c.eax = R32(c.ecx);  // 000B6250 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 000B6252 mov edx, [esp+0x04]
    c.edx = c.edx - c.eax;  // 000B6256 sub edx, eax
    c.eax = 0x4BDA12F7u;  // 000B6258 mov eax, 0x4BDA12F7
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B625D imul edx
    c.eax = R32(c.ecx + 0x8u);  // 000B625F mov eax, [ecx+0x08]
    Push(c, c.ebx);  // 000B6262 push ebx
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 000B6263 sar edx, 0x07
    Push(c, c.esi);  // 000B6266 push esi
    c.esi = c.edx;  // 000B6267 mov esi, edx
    c.esi = c.esi >> 31u;  // 000B6269 shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 000B626C add esi, edx
    c.ebx = R32(c.eax + c.esi * 4);  // 000B626E mov ebx, [eax+esi*4]
    c.eax = R32(c.ecx + 0x10u);  // 000B6271 mov eax, [ecx+0x10]
    if (c.eax == 0x1u) {  // 000B6277 jnz 0x000B6283
        CallAt(c, 0x000B61B0, 0x000B627E);  // 000B6279 call 0x000B61B0
        c.esi = Pop(c);  // 000B627E pop esi
        c.ebx = Pop(c);  // 000B627F pop ebx
        return Ret(c, 0x4);  // 000B6280 ret 0x04
    }
    Push(c, c.ebp);  // 000B6283 push ebp
    c.eax = c.eax - 1u;  // 000B6284 dec eax
    W32(c.ecx + 0x10u, c.eax);  // 000B6285 mov [ecx+0x10], eax
    Push(c, c.edi);  // 000B6288 push edi
    c.edi = R32(c.ecx + 0x4u);  // 000B6289 mov edi, [ecx+0x04]
    c.ebp = R32(c.edi + c.eax * 4);  // 000B628C mov ebp, [edi+eax*4]
    c.eax = R32(c.ecx);  // 000B628F mov eax, [ecx]
    c.edx = c.ebp;  // 000B6291 mov edx, ebp
    c.edx = c.edx - c.eax;  // 000B6293 sub edx, eax
    c.eax = 0x4BDA12F7u;  // 000B6295 mov eax, 0x4BDA12F7
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000B629A imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 000B629C sar edx, 0x07
    c.eax = c.edx;  // 000B629F mov eax, edx
    c.eax = c.eax >> 31u;  // 000B62A1 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 000B62A4 add eax, edx
    c.edx = R32(c.edi + c.ebx * 4);  // 000B62A6 mov edx, [edi+ebx*4]
    W32(c.edi + c.ebx * 4, c.ebp);  // 000B62A9 mov [edi+ebx*4], ebp
    c.edi = R32(c.ecx + 0x10u);  // 000B62AC mov edi, [ecx+0x10]
    c.ebp = R32(c.ecx + 0x4u);  // 000B62AF mov ebp, [ecx+0x04]
    W32(c.ebp + c.edi * 4, c.edx);  // 000B62B2 mov [ebp+edi*4], edx
    c.edi = R32(c.ecx + 0x10u);  // 000B62B6 mov edi, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B62B9 mov edx, [ecx+0x08]
    W32(c.edx + c.esi * 4, c.edi);  // 000B62BC mov [edx+esi*4], edi
    c.ecx = R32(c.ecx + 0x8u);  // 000B62BF mov ecx, [ecx+0x08]
    c.edi = Pop(c);  // 000B62C2 pop edi
    c.ebp = Pop(c);  // 000B62C3 pop ebp
    c.esi = Pop(c);  // 000B62C4 pop esi
    W32(c.ecx + c.eax * 4, c.ebx);  // 000B62C5 mov [ecx+eax*4], ebx
    c.ebx = Pop(c);  // 000B62C8 pop ebx
    return Ret(c, 0x4);  // 000B62C9 ret 0x04
}

// PhysWorld_GetBodyPair (000B62D0): the pair record of two bodies found or added in the world's pair tree (PhysPairTree_Insert), a new record taken from the world's pair pool (0x90A87C) and cleared
void PhysWorld_GetBodyPair(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 000B62D0 sub esp, 0x08
    Push(c, c.ebx);  // 000B62D3 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 000B62D4 mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 000B62D8 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 000B62D9 mov ebp, [esp+0x20]
    ua = c.ebx; ub = c.ebp;
    Push(c, c.esi);  // 000B62DF push esi
    Push(c, c.edi);  // 000B62E0 push edi
    if (ua < ub) {  // 000B62E1 jnb 0x000B62ED
        W32(c.esp + 0x10u, c.ebx);  // 000B62E3 mov [esp+0x10], ebx
        W32(c.esp + 0x14u, c.ebp);  // 000B62E7 mov [esp+0x14], ebp
        goto loc_000B62F5;  // 000B62EB jmp 0x000B62F5
    }
    W32(c.esp + 0x10u, c.ebp);  // 000B62ED mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebx);  // 000B62F1 mov [esp+0x14], ebx
loc_000B62F5:
    c.esi = R32(0x90A87Cu);  // 000B62F5 mov esi, [0x0090A87C]
    c.esi = c.esi + 0x1B0u;  // 000B62FB add esi, 0x1B0
    c.ecx = c.esi + 0xCu;  // 000B6301 lea ecx, [esi+0x0C]
    c.eax = c.esp + 0x10u;  // 000B6304 lea eax, [esp+0x10]
    Push(c, c.ecx);  // 000B6308 push ecx
    c.ecx = c.esi;  // 000B6309 mov ecx, esi
    W32(c.esi + 0x10u, c.eax);  // 000B630B mov [esi+0x10], eax
    CallAt(c, 0x000B60B0, 0x000B6313);  // 000B630E call 0x000B60B0
    c.ecx = R32(c.esi + 0x14u);  // 000B6313 mov ecx, [esi+0x14]
    c.eax = R32(c.ecx + 0x14u);  // 000B6316 mov eax, [ecx+0x14]
    c.ecx = c.ecx + 0x14u;  // 000B6319 add ecx, 0x14
    c.edi = 0u;  // 000B631C xor edi, edi
    if (c.eax != c.edi) goto loc_000B6379;  // 000B6320 jnz 0x000B6379
    c.edx = R32(0x90A87Cu);  // 000B6322 mov edx, [0x0090A87C]
    c.esi = R32(c.edx + 0x20Cu);  // 000B6328 mov esi, [edx+0x20C]
    if (int32_t(c.esi) >= int32_t(R32(c.edx + 0x208u))) {  // 000B6334 jl 0x000B633A
        c.eax = 0u;  // 000B6336 xor eax, eax
        goto loc_000B636D;  // 000B6338 jmp 0x000B636D
    }
    c.eax = R32(c.edx + 0x200u);  // 000B633A mov eax, [edx+0x200]
    c.eax = R32(c.eax + c.esi * 4);  // 000B6340 mov eax, [eax+esi*4]
    c.esi = c.esi + 1u;  // 000B6343 inc esi
    ua = c.eax; ub = c.edi;
    W32(c.edx + 0x20Cu, c.esi);  // 000B6346 mov [edx+0x20C], esi
    if (ua == ub) goto loc_000B636D;  // 000B634C jz 0x000B636D
    c.edx = c.eax + 0xCu;  // 000B634E lea edx, [eax+0x0C]
    W32(c.edx, c.edi);  // 000B6351 mov [edx], edi
    W32(c.edx + 0x4u, c.edi);  // 000B6353 mov [edx+0x04], edi
    W32(c.edx + 0x8u, c.edi);  // 000B6356 mov [edx+0x08], edi
    c.esi = c.eax + 0x18u;  // 000B6359 lea esi, [eax+0x18]
    W32(c.esi, c.edi);  // 000B635C mov [esi], edi
    W32(c.esi + 0x4u, c.edi);  // 000B635E mov [esi+0x04], edi
    W32(c.esi + 0x8u, c.edi);  // 000B6361 mov [esi+0x08], edi
    W32(c.eax + 0x24u, c.edx);  // 000B6364 mov [eax+0x24], edx
    W32(c.eax + 0x28u, c.esi);  // 000B6367 mov [eax+0x28], esi
    W32(c.eax + 0x2Cu, c.edi);  // 000B636A mov [eax+0x2C], edi
loc_000B636D:
    W32(c.ecx, c.eax);  // 000B636D mov [ecx], eax
    W32(c.eax, c.ebx);  // 000B636F mov [eax], ebx
    W32(c.eax + 0x4u, c.ebp);  // 000B6371 mov [eax+0x04], ebp
    c.edx = R32(c.ecx);  // 000B6374 mov edx, [ecx]
    W32(c.edx + 0x2Cu, c.ecx);  // 000B6376 mov [edx+0x2C], ecx
loc_000B6379:
    c.eax = R32(c.ecx);  // 000B6379 mov eax, [ecx]
    c.edi = Pop(c);  // 000B637B pop edi
    c.esi = Pop(c);  // 000B637C pop esi
    c.ebp = Pop(c);  // 000B637D pop ebp
    c.ebx = Pop(c);  // 000B637E pop ebx
    c.esp = c.esp + 0x8u;  // 000B637F add esp, 0x08
    return Ret(c);  // 000B6382 ret
}

// PhysConstraint28c_Setup (000B63F0): a 0x28C-byte constraint's bodies, points and limits set from the arguments
void PhysConstraint28c_Setup(X86Context& c) {
    Push(c, c.ebp);  // 000B63F0 push ebp
    c.ebp = c.esp;  // 000B63F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B63F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000B63F6 sub esp, 0x10
    c.eax = R32(c.ebp + 0x8u);  // 000B63F9 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B63FC movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B63FF movaps [esp], xmm0
    c.eax = R32(c.esp);  // 000B6403 mov eax, [esp]
    c.edx = c.ecx + 0x30u;  // 000B6406 lea edx, [ecx+0x30]
    W32(c.edx, c.eax);  // 000B6409 mov [edx], eax
    c.eax = R32(c.esp + 0x4u);  // 000B640B mov eax, [esp+0x04]
    W32(c.edx + 0x4u, c.eax);  // 000B640F mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x8u);  // 000B6412 mov eax, [esp+0x08]
    W32(c.edx + 0x8u, c.eax);  // 000B6416 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0xCu);  // 000B6419 mov eax, [esp+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000B641D mov [edx+0x0C], eax
    c.edx = R32(c.ebp + 0xCu);  // 000B6420 mov edx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B6423 movups xmm0, [edx]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B6426 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 000B642A mov edx, [esp]
    LoadSS(c, 1, R32(0x83EB20u));  // 000B642D movss xmm1, dword ptr [0x0083EB20]
    c.eax = c.ecx + 0x40u;  // 000B6435 lea eax, [ecx+0x40]
    W32(c.eax, c.edx);  // 000B6438 mov [eax], edx
    c.edx = R32(c.esp + 0x4u);  // 000B643A mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000B643E mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 000B6441 mov edx, [esp+0x08]
    W32(c.eax + 0x8u, c.edx);  // 000B6445 mov [eax+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 000B6448 mov edx, [esp+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 000B644C mov [eax+0x0C], edx
    c.eax = R32(c.ebp + 0x10u);  // 000B644F mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B6452 movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B6455 movaps [esp], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 000B6459 movss xmm0, dword ptr [ebp+0x14]
    c.eax = R32(c.esp);  // 000B645E mov eax, [esp]
    W32(c.ecx + 0x60u, c.xmm[0].u[0]);  // 000B6461 movss [ecx+0x60], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x18u));  // 000B6466 movss xmm0, dword ptr [ebp+0x18]
    W32(c.ecx + 0x64u, c.xmm[0].u[0]);  // 000B646B movss [ecx+0x64], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x1Cu));  // 000B6470 movss xmm0, dword ptr [ebp+0x1C]
    W32(c.ecx + 0x68u, c.xmm[0].u[0]);  // 000B6475 movss [ecx+0x68], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x20u));  // 000B647A movss xmm0, dword ptr [ebp+0x20]
    c.edx = c.ecx + 0x50u;  // 000B647F lea edx, [ecx+0x50]
    W32(c.edx, c.eax);  // 000B6482 mov [edx], eax
    c.eax = R32(c.esp + 0x4u);  // 000B6484 mov eax, [esp+0x04]
    W32(c.ecx + 0x6Cu, c.xmm[0].u[0]);  // 000B6488 movss [ecx+0x6C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x24u));  // 000B648D movss xmm0, dword ptr [ebp+0x24]
    W32(c.edx + 0x4u, c.eax);  // 000B6492 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x8u);  // 000B6495 mov eax, [esp+0x08]
    W32(c.ecx + 0x70u, c.xmm[0].u[0]);  // 000B6499 movss [ecx+0x70], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x28u));  // 000B649E movss xmm0, dword ptr [ebp+0x28]
    W32(c.ecx + 0x74u, c.xmm[0].u[0]);  // 000B64A3 movss [ecx+0x74], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x2Cu));  // 000B64A8 movss xmm0, dword ptr [ebp+0x2C]
    W32(c.edx + 0x8u, c.eax);  // 000B64AD mov [edx+0x08], eax
    c.eax = R32(c.esp + 0xCu);  // 000B64B0 mov eax, [esp+0x0C]
    W32(c.ecx + 0x78u, c.xmm[0].u[0]);  // 000B64B4 movss [ecx+0x78], xmm0
    c.xmm[0] = X86Xmm{};  // 000B64B9 xorps xmm0, xmm0
    W32(c.edx + 0xCu, c.eax);  // 000B64BC mov [edx+0x0C], eax
    W32(c.ecx + 0x88u, c.xmm[0].u[0]);  // 000B64BF movss [ecx+0x88], xmm0
    W32(c.ecx + 0xA0u, 0x1u);  // 000B64C7 mov dword ptr [ecx+0xA0], 0x01
    W32(c.ecx + 0xA4u, 0x0u);  // 000B64D1 mov dword ptr [ecx+0xA4], 0x00
    W32(c.ecx + 0x7Cu, c.xmm[1].u[0]);  // 000B64DB movss [ecx+0x7C], xmm1
    W32(c.ecx + 0x8Cu, c.xmm[0].u[0]);  // 000B64E0 movss [ecx+0x8C], xmm0
    W32(c.ecx + 0x94u, c.xmm[0].u[0]);  // 000B64E8 movss [ecx+0x94], xmm0
    W32(c.ecx + 0x90u, c.xmm[0].u[0]);  // 000B64F0 movss [ecx+0x90], xmm0
    W32(c.ecx + 0x98u, c.xmm[0].u[0]);  // 000B64F8 movss [ecx+0x98], xmm0
    c.esp = c.ebp;  // 000B6500 mov esp, ebp
    c.ebp = Pop(c);  // 000B6502 pop ebp
    return Ret(c, 0x28);  // 000B6503 ret 0x28
}

// PhysBody_OffsetByPosition (000B71D0): a point offset by a body's position (+0x30) when the body is set, else the point copied
void PhysBody_OffsetByPosition(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B71D0 push ebp
    c.ebp = c.esp;  // 000B71D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B71D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000B71D6 sub esp, 0x2C
    c.eax = R32(c.ebp + 0xCu);  // 000B71D9 mov eax, [ebp+0x0C]
    ua = uint32_t(R8(c.eax + 0x144u)); ub = 0x10u;
    Push(c, c.esi);  // 000B71E3 push esi
    if ((ua & ub) != 0) {  // 000B71E4 jz 0x000B7209
        c.ecx = R32(c.ebp + 0x10u);  // 000B71E6 mov ecx, [ebp+0x10]
        c.esi = R32(c.ecx);  // 000B71E9 mov esi, [ecx]
        c.eax = R32(c.ebp + 0x8u);  // 000B71EB mov eax, [ebp+0x08]
        c.edx = c.eax;  // 000B71EE mov edx, eax
        W32(c.edx, c.esi);  // 000B71F0 mov [edx], esi
        c.esi = R32(c.ecx + 0x4u);  // 000B71F2 mov esi, [ecx+0x04]
        W32(c.edx + 0x4u, c.esi);  // 000B71F5 mov [edx+0x04], esi
        c.esi = R32(c.ecx + 0x8u);  // 000B71F8 mov esi, [ecx+0x08]
        W32(c.edx + 0x8u, c.esi);  // 000B71FB mov [edx+0x08], esi
        c.ecx = R32(c.ecx + 0xCu);  // 000B71FE mov ecx, [ecx+0x0C]
        W32(c.edx + 0xCu, c.ecx);  // 000B7201 mov [edx+0x0C], ecx
        c.esi = Pop(c);  // 000B7204 pop esi
        c.esp = c.ebp;  // 000B7205 mov esp, ebp
        c.ebp = Pop(c);  // 000B7207 pop ebp
        return Ret(c);  // 000B7208 ret
    }
    c.edx = R32(c.ebp + 0x10u);  // 000B7209 mov edx, [ebp+0x10]
    c.ecx = R32(c.edx);  // 000B720C mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 000B720E mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B7212 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000B7215 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B7219 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B721C mov edx, [edx+0x0C]
    c.eax = c.eax + 0x30u;  // 000B721F add eax, 0x30
    W32(c.esp + 0x18u, c.ecx);  // 000B7222 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 000B7226 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 000B7228 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 000B722C mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B722F movaps xmm0, [esp+0x10]
    W32(c.esp + 0x20u, c.ecx);  // 000B7234 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B7238 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 000B723B mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 000B723F mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x8u);  // 000B7242 mov eax, [ebp+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 000B7245 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 000B7249 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B724D movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B7252 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B7255 movups [eax], xmm1
    c.esi = Pop(c);  // 000B7258 pop esi
    c.esp = c.ebp;  // 000B7259 mov esp, ebp
    c.ebp = Pop(c);  // 000B725B pop ebp
    return Ret(c);  // 000B725C ret
}

// PhysBody_OffsetPoint (000B7260): a point plus a body's position (+0x70) when the body is set, else the point copied
void PhysBody_OffsetPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B7260 push ebp
    c.ebp = c.esp;  // 000B7261 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B7263 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000B7266 sub esp, 0x2C
    c.eax = R32(c.ebp + 0xCu);  // 000B7269 mov eax, [ebp+0x0C]
    ua = uint32_t(R8(c.eax + 0x144u)); ub = 0x10u;
    Push(c, c.esi);  // 000B7273 push esi
    if ((ua & ub) != 0) {  // 000B7274 jz 0x000B7299
        c.ecx = R32(c.ebp + 0x10u);  // 000B7276 mov ecx, [ebp+0x10]
        c.esi = R32(c.ecx);  // 000B7279 mov esi, [ecx]
        c.eax = R32(c.ebp + 0x8u);  // 000B727B mov eax, [ebp+0x08]
        c.edx = c.eax;  // 000B727E mov edx, eax
        W32(c.edx, c.esi);  // 000B7280 mov [edx], esi
        c.esi = R32(c.ecx + 0x4u);  // 000B7282 mov esi, [ecx+0x04]
        W32(c.edx + 0x4u, c.esi);  // 000B7285 mov [edx+0x04], esi
        c.esi = R32(c.ecx + 0x8u);  // 000B7288 mov esi, [ecx+0x08]
        W32(c.edx + 0x8u, c.esi);  // 000B728B mov [edx+0x08], esi
        c.ecx = R32(c.ecx + 0xCu);  // 000B728E mov ecx, [ecx+0x0C]
        W32(c.edx + 0xCu, c.ecx);  // 000B7291 mov [edx+0x0C], ecx
        c.esi = Pop(c);  // 000B7294 pop esi
        c.esp = c.ebp;  // 000B7295 mov esp, ebp
        c.ebp = Pop(c);  // 000B7297 pop ebp
        return Ret(c);  // 000B7298 ret
    }
    c.edx = R32(c.ebp + 0x10u);  // 000B7299 mov edx, [ebp+0x10]
    c.ecx = R32(c.edx);  // 000B729C mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 000B729E mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B72A2 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000B72A5 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B72A9 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B72AC mov edx, [edx+0x0C]
    c.eax = c.eax + 0x70u;  // 000B72AF add eax, 0x70
    W32(c.esp + 0x18u, c.ecx);  // 000B72B2 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 000B72B6 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 000B72B8 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 000B72BC mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B72BF movaps xmm0, [esp+0x10]
    W32(c.esp + 0x20u, c.ecx);  // 000B72C4 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B72C8 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 000B72CB mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 000B72CF mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x8u);  // 000B72D2 mov eax, [ebp+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 000B72D5 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 000B72D9 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B72DD movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B72E2 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B72E5 movups [eax], xmm1
    c.esi = Pop(c);  // 000B72E8 pop esi
    c.esp = c.ebp;  // 000B72E9 mov esp, ebp
    c.ebp = Pop(c);  // 000B72EB pop ebp
    return Ret(c);  // 000B72EC ret
}

// PhysBody_RotateVector (000B73D0): a vector rotated by a body's 3x3 orientation (+0x40), or copied when there is no body
void PhysBody_RotateVector(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B73D0 push ebp
    c.ebp = c.esp;  // 000B73D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B73D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x4Cu;  // 000B73D6 sub esp, 0x4C
    c.eax = R32(c.ebp + 0xCu);  // 000B73D9 mov eax, [ebp+0x0C]
    ua = uint32_t(R8(c.eax + 0x144u)); ub = 0x10u;
    Push(c, c.esi);  // 000B73E3 push esi
    if ((ua & ub) != 0) {  // 000B73E4 jz 0x000B7409
        c.ecx = R32(c.ebp + 0x10u);  // 000B73E6 mov ecx, [ebp+0x10]
        c.esi = R32(c.ecx);  // 000B73E9 mov esi, [ecx]
        c.eax = R32(c.ebp + 0x8u);  // 000B73EB mov eax, [ebp+0x08]
        c.edx = c.eax;  // 000B73EE mov edx, eax
        W32(c.edx, c.esi);  // 000B73F0 mov [edx], esi
        c.esi = R32(c.ecx + 0x4u);  // 000B73F2 mov esi, [ecx+0x04]
        W32(c.edx + 0x4u, c.esi);  // 000B73F5 mov [edx+0x04], esi
        c.esi = R32(c.ecx + 0x8u);  // 000B73F8 mov esi, [ecx+0x08]
        W32(c.edx + 0x8u, c.esi);  // 000B73FB mov [edx+0x08], esi
        c.ecx = R32(c.ecx + 0xCu);  // 000B73FE mov ecx, [ecx+0x0C]
        W32(c.edx + 0xCu, c.ecx);  // 000B7401 mov [edx+0x0C], ecx
        c.esi = Pop(c);  // 000B7404 pop esi
        c.esp = c.ebp;  // 000B7405 mov esp, ebp
        c.ebp = Pop(c);  // 000B7407 pop ebp
        return Ret(c);  // 000B7408 ret
    }
    c.edx = R32(c.ebp + 0x10u);  // 000B7409 mov edx, [ebp+0x10]
    c.ecx = R32(c.edx);  // 000B740C mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 000B740E mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B7412 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000B7415 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B7419 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B741C mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000B741F mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000B7423 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B7427 movaps xmm0, [esp+0x10]
    c.eax = c.eax + 0x40u;  // 000B742C add eax, 0x40
    c.ecx = c.eax;  // 000B742F mov ecx, eax
    c.edx = R32(c.ecx);  // 000B7431 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000B7433 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B7437 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000B743A mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B743E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B7441 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000B7444 mov [esp+0x28], edx
    c.edx = c.eax + 0x10u;  // 000B7448 lea edx, [eax+0x10]
    W32(c.esp + 0x2Cu, c.ecx);  // 000B744B mov [esp+0x2C], ecx
    c.ecx = R32(c.edx);  // 000B744F mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000B7451 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B7455 mov ecx, [edx+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 000B7458 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B745C mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B745F mov edx, [edx+0x0C]
    c.eax = c.eax + 0x20u;  // 000B7462 add eax, 0x20
    W32(c.esp + 0x38u, c.ecx);  // 000B7465 mov [esp+0x38], ecx
    c.ecx = R32(c.eax);  // 000B7469 mov ecx, [eax]
    c.xmm[1] = c.xmm[0];  // 000B746B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B746E shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 000B7472 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B7475 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000B747A mulps xmm1, xmm2
    W32(c.esp + 0x3Cu, c.edx);  // 000B747D mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x4u);  // 000B7481 mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B7484 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x40u, c.ecx);  // 000B7489 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B748D mov ecx, [eax+0x08]
    c.xmm[2] = c.xmm[0];  // 000B7490 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B7493 shufps xmm2, xmm0, 0x55
    W32(c.esp + 0x44u, c.edx);  // 000B7497 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 000B749B mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x8u);  // 000B749E mov eax, [ebp+0x08]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B74A1 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000B74A4 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000B74A7 shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x48u, c.ecx);  // 000B74AB mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 000B74AF mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B74B3 movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B74B8 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B74BB mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B74BE addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B74C1 movups [eax], xmm1
    c.esi = Pop(c);  // 000B74C4 pop esi
    c.esp = c.ebp;  // 000B74C5 mov esp, ebp
    c.ebp = Pop(c);  // 000B74C7 pop ebp
    return Ret(c);  // 000B74C8 ret
}

// PhysConstraint_SetWorldAxes (000B7610): a constraint's two axes (+0xA0, +0xE0) set from the arguments through 0xB88C0, and when +0x30 is set the third (+0xC0, 0xB8990) and their cross (+0xD0)
void PhysConstraint_SetWorldAxes(X86Context& c) {
    Push(c, c.ebp);  // 000B7610 push ebp
    c.ebp = c.esp;  // 000B7611 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B7613 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 000B7616 sub esp, 0x14
    c.eax = R32(c.ebp + 0x8u);  // 000B7619 mov eax, [ebp+0x08]
    Push(c, c.ebx);  // 000B761C push ebx
    Push(c, c.esi);  // 000B761D push esi
    Push(c, c.edi);  // 000B761E push edi
    c.esi = c.ecx;  // 000B761F mov esi, ecx
    Push(c, c.eax);  // 000B7621 push eax
    c.ecx = c.esp + 0x14u;  // 000B7622 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 000B7626 push ecx
    CallAt(c, 0x000B88C0, 0x000B762C);  // 000B7627 call 0x000B88C0
    c.ecx = R32(c.eax);  // 000B762C mov ecx, [eax]
    c.edi = c.esi + 0xA0u;  // 000B762E lea edi, [esi+0xA0]
    c.edx = c.edi;  // 000B7634 mov edx, edi
    W32(c.edx, c.ecx);  // 000B7636 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000B7638 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 000B763B mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B763E mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000B7641 mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 000B7644 mov eax, [eax+0x0C]
    c.ecx = R32(c.ebp + 0xCu);  // 000B7647 mov ecx, [ebp+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000B764A mov [edx+0x0C], eax
    Push(c, c.ecx);  // 000B764D push ecx
    c.edx = c.esp + 0x1Cu;  // 000B764E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 000B7652 push edx
    CallAt(c, 0x000B88C0, 0x000B7658);  // 000B7653 call 0x000B88C0
    c.edx = R32(c.eax);  // 000B7658 mov edx, [eax]
    c.ecx = c.esi + 0xE0u;  // 000B765A lea ecx, [esi+0xE0]
    W32(c.ecx, c.edx);  // 000B7660 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000B7662 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000B7665 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000B7668 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000B766B mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 000B766E mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 000B7671 mov [ecx+0x0C], eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x30u)));  // 000B7674 mov al, byte ptr [esi+0x30]
    c.esp = c.esp + 0x10u;  // 000B7677 add esp, 0x10
    if (((c.eax & 0xFF) & 0x10u) != 0) {  // 000B767C jz 0x000B76F4
        c.ecx = c.esp + 0x10u;  // 000B767E lea ecx, [esp+0x10]
        Push(c, c.edi);  // 000B7682 push edi
        Push(c, c.ecx);  // 000B7683 push ecx
        CallAt(c, 0x000B8990, 0x000B7689);  // 000B7684 call 0x000B8990
        c.ebx = R32(c.eax);  // 000B7689 mov ebx, [eax]
        c.ecx = c.esi + 0xC0u;  // 000B768B lea ecx, [esi+0xC0]
        c.edx = c.ecx;  // 000B7691 mov edx, ecx
        W32(c.edx, c.ebx);  // 000B7693 mov [edx], ebx
        c.ebx = R32(c.eax + 0x4u);  // 000B7695 mov ebx, [eax+0x04]
        W32(c.edx + 0x4u, c.ebx);  // 000B7698 mov [edx+0x04], ebx
        c.ebx = R32(c.eax + 0x8u);  // 000B769B mov ebx, [eax+0x08]
        W32(c.edx + 0x8u, c.ebx);  // 000B769E mov [edx+0x08], ebx
        c.eax = R32(c.eax + 0xCu);  // 000B76A1 mov eax, [eax+0x0C]
        W32(c.edx + 0xCu, c.eax);  // 000B76A4 mov [edx+0x0C], eax
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B76A7 movaps xmm1, [ecx]
        { uint32_t ea = (uint32_t)(c.edi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B76AA movaps xmm0, [edi]
        c.xmm[2] = c.xmm[0];  // 000B76AD movaps xmm2, xmm0
        c.xmm[3] = c.xmm[1];  // 000B76B0 movaps xmm3, xmm1
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000B76B3 shufps xmm2, xmm0, 0xC9
        { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000B76B7 shufps xmm3, xmm1, 0xC9
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B76BB mulps xmm2, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B76BE mulps xmm0, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B76C1 subps xmm0, xmm2
        c.xmm[1] = c.xmm[0];  // 000B76C4 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000B76C7 shufps xmm1, xmm0, 0xC9
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B76CB movaps [esp+0x18], xmm1
        c.ecx = R32(c.esp + 0x18u);  // 000B76D0 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x1Cu);  // 000B76D4 mov edx, [esp+0x1C]
        c.eax = R32(c.esp + 0x20u);  // 000B76D8 mov eax, [esp+0x20]
        c.esp = c.esp + 0x8u;  // 000B76DC add esp, 0x08
        c.esi = c.esi + 0xD0u;  // 000B76DF add esi, 0xD0
        W32(c.esi, c.ecx);  // 000B76E5 mov [esi], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 000B76E7 mov ecx, [esp+0x1C]
        W32(c.esi + 0x4u, c.edx);  // 000B76EB mov [esi+0x04], edx
        W32(c.esi + 0x8u, c.eax);  // 000B76EE mov [esi+0x08], eax
        W32(c.esi + 0xCu, c.ecx);  // 000B76F1 mov [esi+0x0C], ecx
    }
    c.edi = Pop(c);  // 000B76F4 pop edi
    c.esi = Pop(c);  // 000B76F5 pop esi
    c.ebx = Pop(c);  // 000B76F6 pop ebx
    c.esp = c.ebp;  // 000B76F7 mov esp, ebp
    c.ebp = Pop(c);  // 000B76F9 pop ebp
    return Ret(c, 0x8);  // 000B76FA ret 0x08
}

// PhysJoint_SnapBodyToAnchor (000B7770): a joint's body moved (PhysBody_Translate) so its anchor meets the other body's (0x2AC30, PhysBody_OffsetByPosition); returns the squared gap on the x87 stack
void PhysJoint_SnapBodyToAnchor(X86Context& c) {
    Push(c, c.ebp);  // 000B7770 push ebp
    c.ebp = c.esp;  // 000B7771 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B7773 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 000B7776 sub esp, 0x44
    Push(c, c.ebx);  // 000B7779 push ebx
    Push(c, c.esi);  // 000B777A push esi
    c.esi = c.ecx;  // 000B777B mov esi, ecx
    Push(c, c.edi);  // 000B777D push edi
    c.edi = R32(c.esi + 0x4u);  // 000B777E mov edi, [esi+0x04]
    c.eax = c.esi + 0x20u;  // 000B7781 lea eax, [esi+0x20]
    Push(c, c.eax);  // 000B7784 push eax
    c.ecx = c.esp + 0x14u;  // 000B7785 lea ecx, [esp+0x14]
    Push(c, c.edi);  // 000B7789 push edi
    Push(c, c.ecx);  // 000B778A push ecx
    CallAt(c, 0x0002AC30, 0x000B7790);  // 000B778B call 0x0002AC30
    Push(c, c.eax);  // 000B7790 push eax
    c.edx = c.esp + 0x30u;  // 000B7791 lea edx, [esp+0x30]
    Push(c, c.edi);  // 000B7795 push edi
    Push(c, c.edx);  // 000B7796 push edx
    CallAt(c, 0x000B71D0, 0x000B779C);  // 000B7797 call 0x000B71D0
    c.ebx = R32(c.esi);  // 000B779C mov ebx, [esi]
    c.esi = c.esi + 0x10u;  // 000B779E add esi, 0x10
    Push(c, c.esi);  // 000B77A1 push esi
    W32(c.esp + 0x28u, c.eax);  // 000B77A2 mov [esp+0x28], eax
    c.eax = c.esp + 0x4Cu;  // 000B77A6 lea eax, [esp+0x4C]
    Push(c, c.ebx);  // 000B77AA push ebx
    Push(c, c.eax);  // 000B77AB push eax
    CallAt(c, 0x0002AC30, 0x000B77B1);  // 000B77AC call 0x0002AC30
    Push(c, c.eax);  // 000B77B1 push eax
    c.ecx = c.esp + 0x68u;  // 000B77B2 lea ecx, [esp+0x68]
    Push(c, c.ebx);  // 000B77B6 push ebx
    Push(c, c.ecx);  // 000B77B7 push ecx
    CallAt(c, 0x000B71D0, 0x000B77BD);  // 000B77B8 call 0x000B71D0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B77BD movaps xmm0, [eax]
    c.edx = R32(c.esp + 0x3Cu);  // 000B77C0 mov edx, [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B77C4 movaps xmm1, [edx]
    c.eax = c.esp + 0x40u;  // 000B77C7 lea eax, [esp+0x40]
    Push(c, c.eax);  // 000B77CB push eax
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B77CC subps xmm0, xmm1
    Push(c, c.edi);  // 000B77CF push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B77D0 movaps [esp+0x48], xmm0
    CallAt(c, 0x000B8BA0, 0x000B77DA);  // 000B77D5 call 0x000B8BA0
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B77DA movaps xmm0, [esp+0x48]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B77DF mulps xmm0, xmm0
    c.esp = c.esp + 0x38u;  // 000B77E2 add esp, 0x38
    c.xmm[1] = c.xmm[0];  // 000B77E5 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B77E8 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B77EB shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B77EF shufps xmm2, xmm0, 0x55
    c.edi = Pop(c);  // 000B77F3 pop edi
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B77F4 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B77F8 addss xmm0, xmm1
    c.esi = Pop(c);  // 000B77FC pop esi
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B77FD movaps [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 000B7802 fld [esp+0x08]
    c.ebx = Pop(c);  // 000B7806 pop ebx
    c.esp = c.ebp;  // 000B7807 mov esp, ebp
    c.ebp = Pop(c);  // 000B7809 pop ebp
    return Ret(c);  // 000B780A ret
}

// PhysConstraint_ResetAccum (000B9500): a constraint's accumulated vectors (+0x40, +0x80) zeroed, then, when both bodies are set, its rows rebuilt through 0xBB4F0 with the step scaled by the body's +0x13C
void PhysConstraint_ResetAccum(X86Context& c) {
    Push(c, c.ebp);  // 000B9500 push ebp
    c.ebp = c.esp;  // 000B9501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B9503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000B9506 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 000B9509 xorps xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000B950C movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000B9512 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000B9518 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 000B951E movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B9523 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B9527 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 000B952B mov edx, [esp]
    c.eax = c.ecx + 0x40u;  // 000B952E lea eax, [ecx+0x40]
    W32(c.eax, c.edx);  // 000B9531 mov [eax], edx
    c.edx = R32(c.esp + 0x4u);  // 000B9533 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000B9537 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 000B953A mov edx, [esp+0x08]
    W32(c.eax + 0x8u, c.edx);  // 000B953E mov [eax+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 000B9541 mov edx, [esp+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 000B9545 mov [eax+0x0C], edx
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B9548 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 000B954C mov edx, [esp]
    c.eax = c.ecx + 0x80u;  // 000B954F lea eax, [ecx+0x80]
    W32(c.eax, c.edx);  // 000B9555 mov [eax], edx
    c.edx = R32(c.esp + 0x4u);  // 000B9557 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000B955B mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 000B955E mov edx, [esp+0x08]
    W32(c.eax + 0x8u, c.edx);  // 000B9562 mov [eax+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 000B9565 mov edx, [esp+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 000B9569 mov [eax+0x0C], edx
    c.eax = R32(c.ecx);  // 000B956C mov eax, [ecx]
    if (c.eax != 0) {  // 000B9570 jz 0x000B957B
        if ((uint32_t(R8(c.eax + 0x144u)) & 0x10u) == 0) goto loc_000B957E;  // 000B9579 jz 0x000B957E
    }
    c.eax = R32(c.ecx + 0x4u);  // 000B957B mov eax, [ecx+0x04]
loc_000B957E:
    LoadSS(c, 0, R32(c.eax + 0x13Cu));  // 000B957E movss xmm0, dword ptr [eax+0x13C]
    c.edx = c.ecx + 0x90u;  // 000B9586 lea edx, [ecx+0x90]
    Push(c, c.edx);  // 000B958C push edx
    c.eax = c.eax + 0x13Cu;  // 000B958D add eax, 0x13C
    c.eax = R32(c.ebp + 0x8u);  // 000B9592 mov eax, [ebp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);  // 000B9595 mulss xmm0, [eax]
    c.edx = c.esp + 0x4u;  // 000B9599 lea edx, [esp+0x04]
    Push(c, c.edx);  // 000B959D push edx
    Push(c, c.ecx);  // 000B959E push ecx
    c.edx = c.ecx + 0x50u;  // 000B959F lea edx, [ecx+0x50]
    W32(c.esp, c.xmm[0].u[0]);  // 000B95A2 movss [esp], xmm0
    Push(c, c.edx);  // 000B95A7 push edx
    c.ecx = c.ecx + 0x10u;  // 000B95A8 add ecx, 0x10
    Push(c, c.ecx);  // 000B95AB push ecx
    CallAt(c, 0x000BB4F0, 0x000B95B1);  // 000B95AC call 0x000BB4F0
    c.esp = c.esp + 0x14u;  // 000B95B1 add esp, 0x14
    c.esp = c.ebp;  // 000B95B4 mov esp, ebp
    c.ebp = Pop(c);  // 000B95B6 pop ebp
    return Ret(c, 0x4);  // 000B95B7 ret 0x04
}

// PhysContact_ComputeBias_3 (000BAA30): a contact's bias from its separation (PhysContact_GetSeparation) and the step, clamped to the limits at 0x83EAFC and 0x7CDB14, set at +0x78/+0x7C/+0x80
void PhysContact_ComputeBias_3(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000BAA30 movss xmm0, dword ptr [esp+0x04]
    LoadSS(c, 1, R32(0x7CDB20u));  // 000BAA36 movss xmm1, dword ptr [0x007CDB20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.esi);  // 000BAA41 push esi
    c.esi = c.ecx;  // 000BAA42 mov esi, ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000BAA44 movss [esp+0x08], xmm0
    if (!(fa > fb)) {  // 000BAA4A jnbe 0x000BAA52
        W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000BAA4C movss [esp+0x08], xmm1
    }
    c.ecx = c.esi;  // 000BAA52 mov ecx, esi
    CallAt(c, 0x000BC510, 0x000BAA59);  // 000BAA54 call 0x000BC510
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000BAA59 fadd [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x7CDB18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000BAA5D fsub [0x007CDB18]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000BAA63 fdiv [esp+0x08]
    { ST(c, 0) = -ST(c, 0); }  // 000BAA67 fchs
    FstpF(c, c.esp + 0x8u);  // 000BAA69 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 000BAA6D fld [esp+0x08]
    x87_push(c, double(F(0x83EAFCu)));  // 000BAA71 fld [0x0083EAFC]
    c.eax = R32(c.esp + 0x8u);  // 000BAA77 mov eax, [esp+0x08]
    W32(c.esi + 0x7Cu, c.eax);  // 000BAA7B mov [esi+0x7C], eax
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000BAA7E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000BAA80 fstp st0
    if (da > db) {  // 000BAA82 jbe 0x000BAA97
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 000BAA84 movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x7CDB14u);  // 000BAA8A mulss xmm0, [0x007CDB14]
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000BAA92 movss [esi+0x7C], xmm0
    }
    c.xmm[1] = X86Xmm{};  // 000BAA97 xorps xmm1, xmm1
    c.xmm[0] = c.xmm[1];  // 000BAA9A movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 000BAA9D subss xmm0, [esp+0x10]
    if (c.xmm[0].f[0] > F(c.esi + 0x7Cu)) {  // 000BAAA7 jbe 0x000BAAAE
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000BAAA9 movss [esi+0x7C], xmm0
    }
    LoadSS(c, 0, R32(c.esi + 0x7Cu));  // 000BAAAE movss xmm0, dword ptr [esi+0x7C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0x80u, c.xmm[1].u[0]);  // 000BAAB6 movss [esi+0x80], xmm1
    if (fa >= fb) {  // 000BAABE jb 0x000BAACF
        c.ecx = R32(c.esi + 0x7Cu);  // 000BAAC0 mov ecx, [esi+0x7C]
        W32(c.esi + 0x78u, c.ecx);  // 000BAAC3 mov [esi+0x78], ecx
        W32(c.esi + 0x7Cu, c.xmm[1].u[0]);  // 000BAAC6 movss [esi+0x7C], xmm1
        c.esi = Pop(c);  // 000BAACB pop esi
        return Ret(c, 0xC);  // 000BAACC ret 0x0C
    }
    W32(c.esi + 0x78u, c.xmm[1].u[0]);  // 000BAACF movss [esi+0x78], xmm1
    c.esi = Pop(c);  // 000BAAD4 pop esi
    return Ret(c, 0xC);  // 000BAAD5 ret 0x0C
}

// Phys_PointsBoundingSphere (000BAC80): a bounding sphere of a point list (12-byte stride): the centre as the average and the largest squared distance from it
void Phys_PointsBoundingSphere(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BAC80 push ebp
    c.ebp = c.esp;  // 000BAC81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BAC83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 000BAC86 sub esp, 0x1C
    c.eax = R32(0x7CDB90u);  // 000BAC89 mov eax, [0x007CDB90]
    c.ecx = R32(0x7CDB94u);  // 000BAC8E mov ecx, [0x007CDB94]
    c.edx = R32(0x7CDB98u);  // 000BAC94 mov edx, [0x007CDB98]
    W32(c.esp + 0xCu, c.eax);  // 000BAC9A mov [esp+0x0C], eax
    c.eax = R32(0x7CDB9Cu);  // 000BAC9E mov eax, [0x007CDB9C]
    W32(c.esp + 0x10u, c.ecx);  // 000BACA3 mov [esp+0x10], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 000BACA7 mov ecx, [ebp+0x0C]
    ua = c.ecx;
    Push(c, c.esi);  // 000BACAC push esi
    c.esi = R32(c.ebp + 0x8u);  // 000BACAD mov esi, [ebp+0x08]
    W32(c.esp + 0x18u, c.edx);  // 000BACB0 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 000BACB4 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BACB8 movaps xmm0, [esp+0x10]
    if (int32_t(ua) <= 0) goto loc_000BACCF;  // 000BACBD jle 0x000BACCF
    c.eax = c.esi;  // 000BACBF mov eax, esi
    c.edx = c.ecx;  // 000BACC1 mov edx, ecx
loc_000BACC3:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BACC3 movups xmm1, [eax]
    c.eax = c.eax + 0xCu;  // 000BACC6 add eax, 0x0C
    c.edx = c.edx - 1u;  // 000BACC9 dec edx
    ua = c.edx;
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BACCA addps xmm0, xmm1
    if (ua != 0) goto loc_000BACC3;  // 000BACCD jnz 0x000BACC3
loc_000BACCF:
    ua = c.ecx;
    c.edx = R32(c.ebp + 0x10u);  // 000BACD1 mov edx, [ebp+0x10]
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 000BACD4 cvtsi2ss xmm1, ecx
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000BACD8 shufps xmm1, xmm1, 0x00
    c.xmm[2] = c.xmm[1];  // 000BACDC movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000BACDF shufps xmm2, xmm1, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000BACE3 divps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000BACE6 movaps xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 000BACE9 xorps xmm0, xmm0
    W32(c.edx, c.xmm[0].u[0]);  // 000BACEC movss [edx], xmm0
    if (int32_t(ua) <= 0) goto loc_000BAD2D;  // 000BACF0 jle 0x000BAD2D
    c.eax = c.esi;  // 000BACF2 mov eax, esi
loc_000BACF4:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BACF4 movups xmm0, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BACF7 subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BACFA mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 000BACFD movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000BAD00 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000BAD03 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000BAD07 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000BAD0B addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000BAD0F addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BAD13 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000BAD18 movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] > F(c.edx)) {  // 000BAD21 jbe 0x000BAD27
        W32(c.edx, c.xmm[0].u[0]);  // 000BAD23 movss [edx], xmm0
    }
    c.eax = c.eax + 0xCu;  // 000BAD27 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 000BAD2A dec ecx
    if (c.ecx != 0) goto loc_000BACF4;  // 000BAD2B jnz 0x000BACF4
loc_000BAD2D:
    x87_push(c, double(F(c.edx)));  // 000BAD2D fld [edx]
    c.ecx = c.esp + 0x10u;  // 000BAD2F lea ecx, [esp+0x10]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000BAD33 fsqrt
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BAD35 movups [ecx], xmm1
    c.eax = R32(c.esp + 0x10u);  // 000BAD38 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 000BAD3C mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 000BAD40 pop esi
    FstpF(c, c.edx);  // 000BAD41 fstp [edx]
    c.edx = R32(c.ebp + 0x14u);  // 000BAD43 mov edx, [ebp+0x14]
    W32(c.edx, c.eax);  // 000BAD46 mov [edx], eax
    c.eax = R32(c.esp + 0x14u);  // 000BAD48 mov eax, [esp+0x14]
    W32(c.edx + 0x4u, c.ecx);  // 000BAD4C mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 000BAD4F mov [edx+0x08], eax
    c.esp = c.ebp;  // 000BAD52 mov esp, ebp
    c.ebp = Pop(c);  // 000BAD54 pop ebp
    return Ret(c);  // 000BAD55 ret
}

// Phys_BoxMassProperties (000BB280): a box's mass and diagonal inertia from its half sizes and density
void Phys_BoxMassProperties(X86Context& c) {
    Push(c, c.ebp);  // 000BB280 push ebp
    c.ebp = c.esp;  // 000BB281 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BB283 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 000BB286 sub esp, 0x30
    c.eax = R32(c.ebp + 0x8u);  // 000BB289 mov eax, [ebp+0x08]
    LoadSS(c, 0, R32(c.eax));  // 000BB28C movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x4u);  // 000BB290 mulss xmm0, [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);  // 000BB295 mulss xmm0, [eax+0x08]
    c.ecx = R32(c.ebp + 0x10u);  // 000BB29A mov ecx, [ebp+0x10]
    W32(c.ecx, c.xmm[0].u[0]);  // 000BB29D movss [ecx], xmm0
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000BB2A1 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 000BB2A6 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 0, R32(c.eax));  // 000BB2AB movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 000BB2AF mulss xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000BB2B3 movss [esp+0x0C], xmm0
    c.xmm[3] = c.xmm[1];  // 000BB2B9 movaps xmm3, xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 000BB2BC movss [esp], xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 000BB2C1 mulss xmm3, xmm1
    c.edx = R32(c.ebp + 0xCu);  // 000BB2C5 mov edx, [ebp+0x0C]
    c.xmm[1] = c.xmm[2];  // 000BB2C8 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000BB2CB mulss xmm1, xmm2
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000BB2CF movss [esp+0x04], xmm1
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 000BB2D5 movss [esp+0x08], xmm3
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BB2DB movaps xmm0, [esp]
    c.xmm[1] = c.xmm[0];  // 000BB2DF movaps xmm1, xmm0
    LoadSS(c, 0, R32(c.eax));  // 000BB2E2 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 000BB2E6 mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);  // 000BB2EA mulss xmm0, [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x7CDDB8u);  // 000BB2EF mulss xmm0, [0x007CDDB8]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BB2F7 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BB2FB mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000BB2FE movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000BB301 shufps xmm1, xmm0, 0x55
    c.xmm[2] = c.xmm[0];  // 000BB305 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000BB308 addps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000BB30B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BB30E shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BB312 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BB315 movaps [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BB319 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000BB31E movss xmm0, dword ptr [esp+0x04]
    W32(c.esp, c.xmm[0].u[0]);  // 000BB324 movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000BB329 movss xmm0, dword ptr [esp+0x10]
    c.eax = R32(c.esp);  // 000BB32F mov eax, [esp]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000BB332 movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 000BB338 mov ecx, [esp+0x04]
    W32(c.edx, c.eax);  // 000BB33C mov [edx], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000BB33E movaps [esp+0x20], xmm2
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 000BB343 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000BB349 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 000BB34F mov eax, [esp+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 000BB353 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 000BB356 mov [edx+0x08], eax
    c.esp = c.ebp;  // 000BB359 mov esp, ebp
    c.ebp = Pop(c);  // 000BB35B pop ebp
    return Ret(c);  // 000BB35C ret
}

// PhysBody_AddForceAtPoint (000BBD30): a force at a world point added to a body's force and, through the offset from its centre, its torque
void PhysBody_AddForceAtPoint(X86Context& c) {
    Push(c, c.ebp);  // 000BBD30 push ebp
    c.ebp = c.esp;  // 000BBD31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BBD33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 000BBD36 sub esp, 0x18
    c.edx = R32(c.ebp + 0x8u);  // 000BBD39 mov edx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BBD3C movups xmm0, [edx]
    c.eax = c.ecx + 0x110u;  // 000BBD3F lea eax, [ecx+0x110]
    Push(c, c.esi);  // 000BBD45 push esi
    Push(c, c.edi);  // 000BBD46 push edi
    c.esi = c.eax;  // 000BBD47 mov esi, eax
    c.edi = R32(c.esi);  // 000BBD49 mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 000BBD4B mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 000BBD4F mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000BBD52 mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 000BBD56 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000BBD59 mov esi, [esi+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 000BBD5C mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.esi);  // 000BBD60 mov [esp+0x1C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BBD64 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BBD69 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BBD6C movaps [eax], xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BBD6F movaps xmm2, [ecx+0x30]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BBD73 movups xmm1, [edx]
    c.eax = R32(c.ebp + 0xCu);  // 000BBD76 mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BBD79 movups xmm0, [eax]
    c.eax = c.ecx + 0x120u;  // 000BBD7C lea eax, [ecx+0x120]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BBD82 subps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000BBD85 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BBD88 shufps xmm2, xmm0, 0xC9
    c.xmm[3] = c.xmm[1];  // 000BBD8C movaps xmm3, xmm1
    c.ecx = c.eax;  // 000BBD8F mov ecx, eax
    c.edx = R32(c.ecx);  // 000BBD91 mov edx, [ecx]
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BBD93 shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BBD97 mulps xmm2, xmm1
    W32(c.esp + 0x10u, c.edx);  // 000BBD9A mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 000BBD9E mov edx, [ecx+0x04]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BBDA1 mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BBDA4 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000BBDA7 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000BBDAA shufps xmm1, xmm0, 0xC9
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 000BBDAE movss xmm0, dword ptr [ebp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 000BBDB3 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 000BBDB7 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000BBDBA mov ecx, [ecx+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BBDBD shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BBDC1 mulps xmm0, xmm1
    W32(c.esp + 0x18u, c.edx);  // 000BBDC4 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 000BBDC8 mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BBDCC movaps xmm1, [esp+0x10]
    c.edi = Pop(c);  // 000BBDD1 pop edi
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BBDD2 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BBDD5 movaps [eax], xmm1
    c.esi = Pop(c);  // 000BBDD8 pop esi
    c.esp = c.ebp;  // 000BBDD9 mov esp, ebp
    c.ebp = Pop(c);  // 000BBDDB pop ebp
    return Ret(c, 0xC);  // 000BBDDC ret 0x0C
}

// PhysContact_GetSeparation (000BC510): a contact's separation: its second world point (body position +0x30 plus offset, or the fixed point) minus the first, along the normal (+0x10)
void PhysContact_GetSeparation(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BC510 push ebp
    c.ebp = c.esp;  // 000BC511 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BC513 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 000BC516 sub esp, 0x38
    c.eax = R32(c.ecx + 0x98u);  // 000BC519 mov eax, [ecx+0x98]
    ua = c.eax;
    Push(c, c.esi);  // 000BC521 push esi
    Push(c, c.edi);  // 000BC522 push edi
    c.edx = c.ecx + 0x30u;  // 000BC523 lea edx, [ecx+0x30]
    if (ua != 0) {  // 000BC526 jz 0x000BC578
        c.esi = R32(c.edx);  // 000BC528 mov esi, [edx]
        c.eax = R32(c.eax + 0x34u);  // 000BC52A mov eax, [eax+0x34]
        W32(c.esp + 0x10u, c.esi);  // 000BC52D mov [esp+0x10], esi
        c.esi = R32(c.edx + 0x4u);  // 000BC531 mov esi, [edx+0x04]
        W32(c.esp + 0x14u, c.esi);  // 000BC534 mov [esp+0x14], esi
        c.esi = R32(c.edx + 0x8u);  // 000BC538 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000BC53B mov edx, [edx+0x0C]
        c.eax = c.eax + 0x30u;  // 000BC53E add eax, 0x30
        W32(c.esp + 0x1Cu, c.edx);  // 000BC541 mov [esp+0x1C], edx
        c.edx = R32(c.eax);  // 000BC545 mov edx, [eax]
        W32(c.esp + 0x20u, c.edx);  // 000BC547 mov [esp+0x20], edx
        c.edx = R32(c.eax + 0x4u);  // 000BC54B mov edx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 000BC54E mov [esp+0x24], edx
        c.edx = R32(c.eax + 0x8u);  // 000BC552 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000BC555 mov eax, [eax+0x0C]
        W32(c.esp + 0x28u, c.edx);  // 000BC558 mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 000BC55C mov [esp+0x2C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC560 movaps xmm1, [esp+0x20]
        W32(c.esp + 0x18u, c.esi);  // 000BC565 mov [esp+0x18], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC569 movaps xmm0, [esp+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BC56E addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BC571 movaps [esp+0x20], xmm1
        goto loc_000BC593;  // 000BC576 jmp 0x000BC593
    }
    c.eax = R32(c.edx);  // 000BC578 mov eax, [edx]
    W32(c.esp + 0x20u, c.eax);  // 000BC57A mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x4u);  // 000BC57E mov eax, [edx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 000BC581 mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 000BC585 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000BC588 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 000BC58B mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.edx);  // 000BC58F mov [esp+0x2C], edx
loc_000BC593:
    c.eax = R32(c.ecx + 0x94u);  // 000BC593 mov eax, [ecx+0x94]
    c.eax = R32(c.eax + 0x34u);  // 000BC599 mov eax, [eax+0x34]
    c.esi = c.ecx + 0x20u;  // 000BC59C lea esi, [ecx+0x20]
    c.edi = R32(c.esi);  // 000BC59F mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 000BC5A1 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 000BC5A5 mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000BC5A8 mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 000BC5AC mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000BC5AF mov esi, [esi+0x0C]
    c.eax = c.eax + 0x30u;  // 000BC5B2 add eax, 0x30
    W32(c.esp + 0x1Cu, c.esi);  // 000BC5B5 mov [esp+0x1C], esi
    c.esi = R32(c.eax);  // 000BC5B9 mov esi, [eax]
    W32(c.esp + 0x30u, c.esi);  // 000BC5BB mov [esp+0x30], esi
    c.esi = R32(c.eax + 0x4u);  // 000BC5BF mov esi, [eax+0x04]
    W32(c.esp + 0x34u, c.esi);  // 000BC5C2 mov [esp+0x34], esi
    c.esi = R32(c.eax + 0x8u);  // 000BC5C6 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000BC5C9 mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 000BC5CC mov [esp+0x38], esi
    W32(c.esp + 0x18u, c.edi);  // 000BC5D0 mov [esp+0x18], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC5D4 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x3Cu, c.eax);  // 000BC5D9 mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC5DD movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BC5E2 addps xmm0, xmm1
    c.edx = c.esp + 0x20u;  // 000BC5E5 lea edx, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC5E9 movaps xmm1, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC5EC subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC5EF movaps xmm1, [ecx+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC5F3 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000BC5F6 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000BC5F9 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BC5FC shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BC600 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000BC604 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000BC608 addss xmm0, xmm1
    c.edi = Pop(c);  // 000BC60C pop edi
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BC60D movaps [esp+0x2C], xmm0
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 000BC612 fld [esp+0x2C]
    c.esi = Pop(c);  // 000BC616 pop esi
    c.esp = c.ebp;  // 000BC617 mov esp, ebp
    c.ebp = Pop(c);  // 000BC619 pop ebp
    return Ret(c);  // 000BC61A ret
}

// PhysContact_GetPointSeparationVec (000BC620): the second point in world space (body position +0x30 plus the offset, or the offset) minus the first's
void PhysContact_GetPointSeparationVec(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BC620 push ebp
    c.ebp = c.esp;  // 000BC621 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BC623 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 000BC626 sub esp, 0x3C
    c.eax = R32(c.ecx + 0x134u);  // 000BC629 mov eax, [ecx+0x134]
    ua = c.eax;
    Push(c, c.esi);  // 000BC631 push esi
    c.edx = c.ecx + 0x20u;  // 000BC632 lea edx, [ecx+0x20]
    if (ua != 0) {  // 000BC635 jz 0x000BC687
        c.esi = R32(c.edx);  // 000BC637 mov esi, [edx]
        c.eax = R32(c.eax + 0x34u);  // 000BC639 mov eax, [eax+0x34]
        W32(c.esp + 0x10u, c.esi);  // 000BC63C mov [esp+0x10], esi
        c.esi = R32(c.edx + 0x4u);  // 000BC640 mov esi, [edx+0x04]
        W32(c.esp + 0x14u, c.esi);  // 000BC643 mov [esp+0x14], esi
        c.esi = R32(c.edx + 0x8u);  // 000BC647 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000BC64A mov edx, [edx+0x0C]
        c.eax = c.eax + 0x30u;  // 000BC64D add eax, 0x30
        W32(c.esp + 0x1Cu, c.edx);  // 000BC650 mov [esp+0x1C], edx
        c.edx = R32(c.eax);  // 000BC654 mov edx, [eax]
        W32(c.esp + 0x20u, c.edx);  // 000BC656 mov [esp+0x20], edx
        c.edx = R32(c.eax + 0x4u);  // 000BC65A mov edx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 000BC65D mov [esp+0x24], edx
        c.edx = R32(c.eax + 0x8u);  // 000BC661 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000BC664 mov eax, [eax+0x0C]
        W32(c.esp + 0x28u, c.edx);  // 000BC667 mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 000BC66B mov [esp+0x2C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC66F movaps xmm1, [esp+0x20]
        W32(c.esp + 0x18u, c.esi);  // 000BC674 mov [esp+0x18], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC678 movaps xmm0, [esp+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BC67D addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BC680 movaps [esp+0x20], xmm1
        goto loc_000BC6A2;  // 000BC685 jmp 0x000BC6A2
    }
    c.eax = R32(c.edx);  // 000BC687 mov eax, [edx]
    W32(c.esp + 0x20u, c.eax);  // 000BC689 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x4u);  // 000BC68D mov eax, [edx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 000BC690 mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 000BC694 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000BC697 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 000BC69A mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.edx);  // 000BC69E mov [esp+0x2C], edx
loc_000BC6A2:
    c.eax = R32(c.ecx + 0x130u);  // 000BC6A2 mov eax, [ecx+0x130]
    c.eax = R32(c.eax + 0x34u);  // 000BC6A8 mov eax, [eax+0x34]
    c.eax = c.eax + 0x30u;  // 000BC6AB add eax, 0x30
    c.ecx = c.ecx + 0x10u;  // 000BC6AE add ecx, 0x10
    c.esi = R32(c.ecx);  // 000BC6B1 mov esi, [ecx]
    W32(c.esp + 0x10u, c.esi);  // 000BC6B3 mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 000BC6B7 mov esi, [ecx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000BC6BA mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 000BC6BE mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000BC6C1 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000BC6C4 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax);  // 000BC6C8 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 000BC6CA mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000BC6CE mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 000BC6D1 mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000BC6D5 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000BC6D8 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 000BC6DB mov [esp+0x18], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC6DF movaps xmm1, [esp+0x10]
    W32(c.esp + 0x3Cu, c.eax);  // 000BC6E4 mov [esp+0x3C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000BC6E8 mov eax, [ebp+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 000BC6EB mov [esp+0x38], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC6EF movaps xmm0, [esp+0x30]
    c.edx = c.esp + 0x20u;  // 000BC6F4 lea edx, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BC6F8 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC6FB movaps xmm1, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC6FE subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BC701 movups [eax], xmm0
    c.esi = Pop(c);  // 000BC704 pop esi
    c.esp = c.ebp;  // 000BC705 mov esp, ebp
    c.ebp = Pop(c);  // 000BC707 pop ebp
    return Ret(c, 0x4);  // 000BC708 ret 0x04
}

// PhysContact_GetNormalVelocity_2 (000BC770): a contact's relative point velocity (second minus first) dotted with its normal (+0x10), returned on the x87 stack
void PhysContact_GetNormalVelocity_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BC770 push ebp
    c.ebp = c.esp;  // 000BC771 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BC773 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000BC776 sub esp, 0x2C
    c.eax = R32(c.ecx + 0x98u);  // 000BC779 mov eax, [ecx+0x98]
    ua = c.eax;
    Push(c, c.esi);  // 000BC781 push esi
    if (ua != 0) {  // 000BC782 jz 0x000BC7E4
        c.eax = R32(c.eax + 0x34u);  // 000BC784 mov eax, [eax+0x34]
        { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC787 movaps xmm0, [eax+0xE0]
        c.edx = R32(c.eax + 0xD0u);  // 000BC78E mov edx, [eax+0xD0]
        { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC794 movaps xmm1, [ecx+0x30]
        c.eax = c.eax + 0xD0u;  // 000BC798 add eax, 0xD0
        W32(c.esp + 0x10u, c.edx);  // 000BC79D mov [esp+0x10], edx
        c.edx = R32(c.eax + 0x4u);  // 000BC7A1 mov edx, [eax+0x04]
        c.xmm[2] = c.xmm[0];  // 000BC7A4 movaps xmm2, xmm0
        W32(c.esp + 0x14u, c.edx);  // 000BC7A7 mov [esp+0x14], edx
        c.edx = R32(c.eax + 0x8u);  // 000BC7AB mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000BC7AE mov eax, [eax+0x0C]
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BC7B1 shufps xmm2, xmm0, 0xC9
        c.xmm[3] = c.xmm[1];  // 000BC7B5 movaps xmm3, xmm1
        { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BC7B8 shufps xmm3, xmm1, 0xC9
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BC7BC mulps xmm2, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC7BF mulps xmm0, xmm3
        W32(c.esp + 0x18u, c.edx);  // 000BC7C2 mov [esp+0x18], edx
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC7C6 subps xmm0, xmm2
        W32(c.esp + 0x1Cu, c.eax);  // 000BC7C9 mov [esp+0x1C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC7CD movaps xmm1, [esp+0x10]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BC7D2 shufps xmm0, xmm0, 0xC9
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BC7D6 addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BC7D9 movaps [esp+0x20], xmm1
        c.edx = c.esp + 0x20u;  // 000BC7DE lea edx, [esp+0x20]
        goto loc_000BC7E7;  // 000BC7E2 jmp 0x000BC7E7
    }
    c.edx = c.ecx + 0x50u;  // 000BC7E4 lea edx, [ecx+0x50]
loc_000BC7E7:
    c.eax = R32(c.ecx + 0x94u);  // 000BC7E7 mov eax, [ecx+0x94]
    c.eax = R32(c.eax + 0x34u);  // 000BC7ED mov eax, [eax+0x34]
    { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC7F0 movaps xmm0, [eax+0xE0]
    c.esi = R32(c.eax + 0xD0u);  // 000BC7F7 mov esi, [eax+0xD0]
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC7FD movaps xmm1, [ecx+0x20]
    c.eax = c.eax + 0xD0u;  // 000BC801 add eax, 0xD0
    c.xmm[2] = c.xmm[0];  // 000BC806 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BC809 shufps xmm2, xmm0, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BC80D mulps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000BC810 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BC813 shufps xmm3, xmm1, 0xC9
    W32(c.esp + 0x10u, c.esi);  // 000BC817 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 000BC81B mov esi, [eax+0x04]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC81E mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC821 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000BC824 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000BC827 shufps xmm1, xmm0, 0xC9
    W32(c.esp + 0x14u, c.esi);  // 000BC82B mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 000BC82F mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000BC832 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 000BC835 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.eax);  // 000BC839 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC83D movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BC842 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC845 movaps xmm1, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC848 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC84B movaps xmm1, [ecx+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC84F mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000BC852 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000BC855 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BC858 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BC85C shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000BC860 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000BC864 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BC868 movaps [esp+0x20], xmm0
    x87_push(c, double(F(c.esp + 0x20u)));  // 000BC86D fld [esp+0x20]
    c.esi = Pop(c);  // 000BC871 pop esi
    c.esp = c.ebp;  // 000BC872 mov esp, ebp
    c.ebp = Pop(c);  // 000BC874 pop ebp
    return Ret(c);  // 000BC875 ret
}

// PhysContact_GetStateNormalVelocity (000BC880): a contact's stored relative velocity along its normal
void PhysContact_GetStateNormalVelocity(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BC880 push ebp
    c.ebp = c.esp;  // 000BC881 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BC883 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000BC886 sub esp, 0x2C
    c.eax = R32(c.ecx + 0x98u);  // 000BC889 mov eax, [ecx+0x98]
    ua = c.eax;
    Push(c, c.esi);  // 000BC891 push esi
    if (ua != 0) {  // 000BC892 jz 0x000BC8F4
        c.eax = R32(c.eax + 0x34u);  // 000BC894 mov eax, [eax+0x34]
        { uint32_t ea = (uint32_t)(c.eax + 0x100u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC897 movaps xmm0, [eax+0x100]
        c.edx = R32(c.eax + 0xF0u);  // 000BC89E mov edx, [eax+0xF0]
        { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC8A4 movaps xmm1, [ecx+0x30]
        c.eax = c.eax + 0xF0u;  // 000BC8A8 add eax, 0xF0
        W32(c.esp + 0x10u, c.edx);  // 000BC8AD mov [esp+0x10], edx
        c.edx = R32(c.eax + 0x4u);  // 000BC8B1 mov edx, [eax+0x04]
        c.xmm[2] = c.xmm[0];  // 000BC8B4 movaps xmm2, xmm0
        W32(c.esp + 0x14u, c.edx);  // 000BC8B7 mov [esp+0x14], edx
        c.edx = R32(c.eax + 0x8u);  // 000BC8BB mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000BC8BE mov eax, [eax+0x0C]
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BC8C1 shufps xmm2, xmm0, 0xC9
        c.xmm[3] = c.xmm[1];  // 000BC8C5 movaps xmm3, xmm1
        { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BC8C8 shufps xmm3, xmm1, 0xC9
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BC8CC mulps xmm2, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC8CF mulps xmm0, xmm3
        W32(c.esp + 0x18u, c.edx);  // 000BC8D2 mov [esp+0x18], edx
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC8D6 subps xmm0, xmm2
        W32(c.esp + 0x1Cu, c.eax);  // 000BC8D9 mov [esp+0x1C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC8DD movaps xmm1, [esp+0x10]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BC8E2 shufps xmm0, xmm0, 0xC9
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BC8E6 addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BC8E9 movaps [esp+0x20], xmm1
        c.edx = c.esp + 0x20u;  // 000BC8EE lea edx, [esp+0x20]
        goto loc_000BC8F7;  // 000BC8F2 jmp 0x000BC8F7
    }
    c.edx = c.ecx + 0x50u;  // 000BC8F4 lea edx, [ecx+0x50]
loc_000BC8F7:
    c.eax = R32(c.ecx + 0x94u);  // 000BC8F7 mov eax, [ecx+0x94]
    c.eax = R32(c.eax + 0x34u);  // 000BC8FD mov eax, [eax+0x34]
    { uint32_t ea = (uint32_t)(c.eax + 0x100u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC900 movaps xmm0, [eax+0x100]
    c.esi = R32(c.eax + 0xF0u);  // 000BC907 mov esi, [eax+0xF0]
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC90D movaps xmm1, [ecx+0x20]
    c.eax = c.eax + 0xF0u;  // 000BC911 add eax, 0xF0
    c.xmm[2] = c.xmm[0];  // 000BC916 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BC919 shufps xmm2, xmm0, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BC91D mulps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000BC920 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BC923 shufps xmm3, xmm1, 0xC9
    W32(c.esp + 0x10u, c.esi);  // 000BC927 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 000BC92B mov esi, [eax+0x04]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC92E mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC931 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000BC934 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000BC937 shufps xmm1, xmm0, 0xC9
    W32(c.esp + 0x14u, c.esi);  // 000BC93B mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 000BC93F mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000BC942 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 000BC945 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.eax);  // 000BC949 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC94D movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BC952 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC955 movaps xmm1, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC958 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC95B movaps xmm1, [ecx+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC95F mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000BC962 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000BC965 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BC968 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BC96C shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000BC970 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000BC974 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BC978 movaps [esp+0x20], xmm0
    x87_push(c, double(F(c.esp + 0x20u)));  // 000BC97D fld [esp+0x20]
    c.esi = Pop(c);  // 000BC981 pop esi
    c.esp = c.ebp;  // 000BC982 mov esp, ebp
    c.ebp = Pop(c);  // 000BC984 pop ebp
    return Ret(c);  // 000BC985 ret
}

// PhysContact_GetJacobianSum (000BC990): the sum over a contact's one or two bodies of (offset cross normal) plus the normal scaled by the body's +0x30
void PhysContact_GetJacobianSum(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BC990 push ebp
    c.ebp = c.esp;  // 000BC991 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BC993 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000BC996 sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC999 movaps xmm1, [ecx+0x20]
    { uint32_t ea = (uint32_t)(c.ecx + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC99D movaps xmm0, [ecx+0x40]
    c.eax = R32(c.ecx + 0x94u);  // 000BC9A1 mov eax, [ecx+0x94]
    c.xmm[2] = c.xmm[0];  // 000BC9A7 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BC9AA shufps xmm2, xmm0, 0xC9
    c.xmm[3] = c.xmm[1];  // 000BC9AE movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BC9B1 shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC9B5 mulps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000BC9B8 movaps xmm3, [ecx+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BC9BC mulps xmm2, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BC9BF subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000BC9C2 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000BC9C5 shufps xmm1, xmm0, 0xC9
    LoadSS(c, 0, R32(c.eax + 0x30u));  // 000BC9C9 movss xmm0, dword ptr [eax+0x30]
    c.eax = R32(c.ecx + 0x98u);  // 000BC9CE mov eax, [ecx+0x98]
    ua = c.eax;
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BC9D6 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC9DA mulps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BC9DD addps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000BC9E0 movaps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000BC9E3 movaps [esp], xmm2
    if (ua != 0) {  // 000BC9E7 jz 0x000BCA25
        { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BC9E9 movaps xmm1, [ecx+0x30]
        { uint32_t ea = (uint32_t)(c.ecx + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BC9ED movaps xmm0, [ecx+0x50]
        c.xmm[4] = c.xmm[0];  // 000BC9F1 movaps xmm4, xmm0
        { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[3]; }  // 000BC9F4 shufps xmm4, xmm0, 0xC9
        c.xmm[5] = c.xmm[1];  // 000BC9F8 movaps xmm5, xmm1
        { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[3]; }  // 000BC9FB shufps xmm5, xmm1, 0xC9
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BC9FF mulps xmm0, xmm5
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000BCA02 mulps xmm4, xmm1
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BCA05 subps xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 000BCA08 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000BCA0B shufps xmm1, xmm0, 0xC9
        LoadSS(c, 0, R32(c.eax + 0x30u));  // 000BCA0F movss xmm0, dword ptr [eax+0x30]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BCA14 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BCA18 mulps xmm0, xmm3
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BCA1B addps xmm0, xmm1
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000BCA1E addps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000BCA21 movaps [esp], xmm2
    }
    c.eax = R32(c.ebp + 0x8u);  // 000BCA25 mov eax, [ebp+0x08]
    c.edx = R32(c.esp);  // 000BCA28 mov edx, [esp]
    c.ecx = c.eax;  // 000BCA2B mov ecx, eax
    W32(c.ecx, c.edx);  // 000BCA2D mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 000BCA2F mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000BCA33 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 000BCA36 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000BCA3A mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 000BCA3D mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000BCA41 mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 000BCA44 mov esp, ebp
    c.ebp = Pop(c);  // 000BCA46 pop ebp
    return Ret(c, 0x4);  // 000BCA47 ret 0x04
}

// PhysContact_GetRelativeVelocity (000BCA50): the velocity of a contact's second point (body +0x98, or the fixed +0x50) minus the first's, each linear plus angular cross offset
void PhysContact_GetRelativeVelocity(X86Context& c) {
    Push(c, c.ebp);  // 000BCA50 push ebp
    c.ebp = c.esp;  // 000BCA51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BCA53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000BCA56 sub esp, 0x20
    c.eax = R32(c.ecx + 0x98u);  // 000BCA59 mov eax, [ecx+0x98]
    if (c.eax != 0) {  // 000BCA61 jz 0x000BCAC1
        c.eax = R32(c.eax + 0x34u);  // 000BCA63 mov eax, [eax+0x34]
        { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BCA66 movaps xmm0, [eax+0xE0]
        c.edx = R32(c.eax + 0xD0u);  // 000BCA6D mov edx, [eax+0xD0]
        { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCA73 movaps xmm1, [ecx+0x30]
        c.eax = c.eax + 0xD0u;  // 000BCA77 add eax, 0xD0
        W32(c.esp, c.edx);  // 000BCA7C mov [esp], edx
        c.edx = R32(c.eax + 0x4u);  // 000BCA7F mov edx, [eax+0x04]
        c.xmm[2] = c.xmm[0];  // 000BCA82 movaps xmm2, xmm0
        W32(c.esp + 0x4u, c.edx);  // 000BCA85 mov [esp+0x04], edx
        c.edx = R32(c.eax + 0x8u);  // 000BCA89 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000BCA8C mov eax, [eax+0x0C]
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BCA8F shufps xmm2, xmm0, 0xC9
        c.xmm[3] = c.xmm[1];  // 000BCA93 movaps xmm3, xmm1
        { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BCA96 shufps xmm3, xmm1, 0xC9
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BCA9A mulps xmm2, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BCA9D mulps xmm0, xmm3
        W32(c.esp + 0x8u, c.edx);  // 000BCAA0 mov [esp+0x08], edx
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BCAA4 subps xmm0, xmm2
        W32(c.esp + 0xCu, c.eax);  // 000BCAA7 mov [esp+0x0C], eax
        { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCAAB movaps xmm1, [esp]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BCAAF shufps xmm0, xmm0, 0xC9
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BCAB3 addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BCAB6 movaps [esp+0x10], xmm1
        c.edx = c.esp + 0x10u;  // 000BCABB lea edx, [esp+0x10]
        goto loc_000BCAC4;  // 000BCABF jmp 0x000BCAC4
    }
    c.edx = c.ecx + 0x50u;  // 000BCAC1 lea edx, [ecx+0x50]
loc_000BCAC4:
    c.eax = R32(c.ecx + 0x94u);  // 000BCAC4 mov eax, [ecx+0x94]
    c.eax = R32(c.eax + 0x34u);  // 000BCACA mov eax, [eax+0x34]
    { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BCACD movaps xmm0, [eax+0xE0]
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCAD4 movaps xmm1, [ecx+0x20]
    c.ecx = R32(c.eax + 0xD0u);  // 000BCAD8 mov ecx, [eax+0xD0]
    c.eax = c.eax + 0xD0u;  // 000BCADE add eax, 0xD0
    c.xmm[2] = c.xmm[0];  // 000BCAE3 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BCAE6 shufps xmm2, xmm0, 0xC9
    W32(c.esp, c.ecx);  // 000BCAEA mov [esp], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000BCAED mov ecx, [eax+0x04]
    c.xmm[3] = c.xmm[1];  // 000BCAF0 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BCAF3 shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BCAF7 mulps xmm2, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BCAFA mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BCAFD subps xmm0, xmm2
    W32(c.esp + 0x4u, c.ecx);  // 000BCB00 mov [esp+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000BCB04 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000BCB07 mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 000BCB0A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000BCB0D shufps xmm1, xmm0, 0xC9
    W32(c.esp + 0xCu, c.eax);  // 000BCB11 mov [esp+0x0C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000BCB15 mov eax, [ebp+0x08]
    W32(c.esp + 0x8u, c.ecx);  // 000BCB18 mov [esp+0x08], ecx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BCB1C movaps xmm0, [esp]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BCB20 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCB23 movaps xmm1, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BCB26 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BCB29 movups [eax], xmm0
    c.esp = c.ebp;  // 000BCB2C mov esp, ebp
    c.ebp = Pop(c);  // 000BCB2E pop ebp
    return Ret(c, 0x4);  // 000BCB2F ret 0x04
}

// PhysContact_GetRelativeVelocity_2 (000BCB70): the same for the contact layout with the bodies at +0x130/+0x134
void PhysContact_GetRelativeVelocity_2(X86Context& c) {
    Push(c, c.ebp);  // 000BCB70 push ebp
    c.ebp = c.esp;  // 000BCB71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BCB73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000BCB76 sub esp, 0x20
    c.eax = R32(c.ecx + 0x134u);  // 000BCB79 mov eax, [ecx+0x134]
    if (c.eax != 0) {  // 000BCB81 jz 0x000BCBE1
        c.eax = R32(c.eax + 0x34u);  // 000BCB83 mov eax, [eax+0x34]
        { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BCB86 movaps xmm0, [eax+0xE0]
        c.edx = R32(c.eax + 0xD0u);  // 000BCB8D mov edx, [eax+0xD0]
        { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCB93 movaps xmm1, [ecx+0x20]
        c.eax = c.eax + 0xD0u;  // 000BCB97 add eax, 0xD0
        W32(c.esp, c.edx);  // 000BCB9C mov [esp], edx
        c.edx = R32(c.eax + 0x4u);  // 000BCB9F mov edx, [eax+0x04]
        c.xmm[2] = c.xmm[0];  // 000BCBA2 movaps xmm2, xmm0
        W32(c.esp + 0x4u, c.edx);  // 000BCBA5 mov [esp+0x04], edx
        c.edx = R32(c.eax + 0x8u);  // 000BCBA9 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000BCBAC mov eax, [eax+0x0C]
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BCBAF shufps xmm2, xmm0, 0xC9
        c.xmm[3] = c.xmm[1];  // 000BCBB3 movaps xmm3, xmm1
        { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BCBB6 shufps xmm3, xmm1, 0xC9
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BCBBA mulps xmm2, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BCBBD mulps xmm0, xmm3
        W32(c.esp + 0x8u, c.edx);  // 000BCBC0 mov [esp+0x08], edx
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BCBC4 subps xmm0, xmm2
        W32(c.esp + 0xCu, c.eax);  // 000BCBC7 mov [esp+0x0C], eax
        { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCBCB movaps xmm1, [esp]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BCBCF shufps xmm0, xmm0, 0xC9
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BCBD3 addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BCBD6 movaps [esp+0x10], xmm1
        c.edx = c.esp + 0x10u;  // 000BCBDB lea edx, [esp+0x10]
        goto loc_000BCBE4;  // 000BCBDF jmp 0x000BCBE4
    }
    c.edx = c.ecx + 0x40u;  // 000BCBE1 lea edx, [ecx+0x40]
loc_000BCBE4:
    c.eax = R32(c.ecx + 0x130u);  // 000BCBE4 mov eax, [ecx+0x130]
    c.eax = R32(c.eax + 0x34u);  // 000BCBEA mov eax, [eax+0x34]
    { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BCBED movaps xmm0, [eax+0xE0]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCBF4 movaps xmm1, [ecx+0x10]
    c.ecx = R32(c.eax + 0xD0u);  // 000BCBF8 mov ecx, [eax+0xD0]
    c.eax = c.eax + 0xD0u;  // 000BCBFE add eax, 0xD0
    c.xmm[2] = c.xmm[0];  // 000BCC03 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BCC06 shufps xmm2, xmm0, 0xC9
    W32(c.esp, c.ecx);  // 000BCC0A mov [esp], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000BCC0D mov ecx, [eax+0x04]
    c.xmm[3] = c.xmm[1];  // 000BCC10 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BCC13 shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BCC17 mulps xmm2, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BCC1A mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BCC1D subps xmm0, xmm2
    W32(c.esp + 0x4u, c.ecx);  // 000BCC20 mov [esp+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000BCC24 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000BCC27 mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 000BCC2A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000BCC2D shufps xmm1, xmm0, 0xC9
    W32(c.esp + 0xCu, c.eax);  // 000BCC31 mov [esp+0x0C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000BCC35 mov eax, [ebp+0x08]
    W32(c.esp + 0x8u, c.ecx);  // 000BCC38 mov [esp+0x08], ecx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BCC3C movaps xmm0, [esp]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BCC40 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BCC43 movaps xmm1, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BCC46 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BCC49 movups [eax], xmm0
    c.esp = c.ebp;  // 000BCC4C mov esp, ebp
    c.ebp = Pop(c);  // 000BCC4E pop ebp
    return Ret(c, 0x4);  // 000BCC4F ret 0x04
}

// PhysContact_SetBodies (000BDFA0): a contact's two bodies and points set: the first's directly, the second's as given when it has a body, else its point velocity (PhysBody_GetPointVelocity) and world point (PhysBody_OffsetByPosition); then 0xC0E80
void PhysContact_SetBodies(X86Context& c) {
    Push(c, c.ebp);  // 000BDFA0 push ebp
    c.ebp = c.esp;  // 000BDFA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BDFA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 000BDFA6 sub esp, 0x14
    c.eax = R32(c.ebp + 0x8u);  // 000BDFA9 mov eax, [ebp+0x08]
    Push(c, c.ebx);  // 000BDFAC push ebx
    Push(c, c.esi);  // 000BDFAD push esi
    c.esi = c.ecx;  // 000BDFAE mov esi, ecx
    c.ecx = R32(c.eax + 0x150u);  // 000BDFB0 mov ecx, [eax+0x150]
    c.eax = R32(c.ebp + 0xCu);  // 000BDFB6 mov eax, [ebp+0x0C]
    W32(c.esi + 0x130u, c.ecx);  // 000BDFB9 mov [esi+0x130], ecx
    c.ecx = R32(c.eax);  // 000BDFBF mov ecx, [eax]
    c.edx = c.esi + 0x10u;  // 000BDFC1 lea edx, [esi+0x10]
    W32(c.edx, c.ecx);  // 000BDFC4 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000BDFC6 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 000BDFC9 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000BDFCC mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000BDFCF mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 000BDFD2 mov eax, [eax+0x0C]
    Push(c, c.edi);  // 000BDFD5 push edi
    c.edi = R32(c.ebp + 0x10u);  // 000BDFD6 mov edi, [ebp+0x10]
    W32(c.edx + 0xCu, c.eax);  // 000BDFD9 mov [edx+0x0C], eax
    c.eax = R32(c.edi + 0x150u);  // 000BDFDC mov eax, [edi+0x150]
    if (c.eax != 0) {  // 000BDFE4 jz 0x000BE00A
        c.edx = R32(c.ebp + 0x14u);  // 000BDFE6 mov edx, [ebp+0x14]
        W32(c.esi + 0x134u, c.eax);  // 000BDFE9 mov [esi+0x134], eax
        c.eax = R32(c.edx);  // 000BDFEF mov eax, [edx]
        c.ecx = c.esi + 0x20u;  // 000BDFF1 lea ecx, [esi+0x20]
        W32(c.ecx, c.eax);  // 000BDFF4 mov [ecx], eax
        c.eax = R32(c.edx + 0x4u);  // 000BDFF6 mov eax, [edx+0x04]
        W32(c.ecx + 0x4u, c.eax);  // 000BDFF9 mov [ecx+0x04], eax
        c.eax = R32(c.edx + 0x8u);  // 000BDFFC mov eax, [edx+0x08]
        W32(c.ecx + 0x8u, c.eax);  // 000BDFFF mov [ecx+0x08], eax
        c.edx = R32(c.edx + 0xCu);  // 000BE002 mov edx, [edx+0x0C]
        W32(c.ecx + 0xCu, c.edx);  // 000BE005 mov [ecx+0x0C], edx
        goto loc_000BE064;  // 000BE008 jmp 0x000BE064
    }
    c.ebx = R32(c.ebp + 0x14u);  // 000BE00A mov ebx, [ebp+0x14]
    Push(c, c.ebx);  // 000BE00D push ebx
    c.eax = c.esp + 0x14u;  // 000BE00E lea eax, [esp+0x14]
    Push(c, c.edi);  // 000BE012 push edi
    Push(c, c.eax);  // 000BE013 push eax
    W32(c.esi + 0x134u, 0x0u);  // 000BE014 mov dword ptr [esi+0x134], 0x00
    CallAt(c, 0x000BF7E0, 0x000BE023);  // 000BE01E call 0x000BF7E0
    c.edx = R32(c.eax);  // 000BE023 mov edx, [eax]
    c.ecx = c.esi + 0x40u;  // 000BE025 lea ecx, [esi+0x40]
    W32(c.ecx, c.edx);  // 000BE028 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000BE02A mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000BE02D mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000BE030 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000BE033 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 000BE036 mov eax, [eax+0x0C]
    Push(c, c.ebx);  // 000BE039 push ebx
    W32(c.ecx + 0xCu, c.eax);  // 000BE03A mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x20u;  // 000BE03D lea ecx, [esp+0x20]
    Push(c, c.edi);  // 000BE041 push edi
    Push(c, c.ecx);  // 000BE042 push ecx
    CallAt(c, 0x000B71D0, 0x000BE048);  // 000BE043 call 0x000B71D0
    c.ecx = R32(c.eax);  // 000BE048 mov ecx, [eax]
    c.edx = c.esi + 0x20u;  // 000BE04A lea edx, [esi+0x20]
    W32(c.edx, c.ecx);  // 000BE04D mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000BE04F mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 000BE052 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000BE055 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000BE058 mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 000BE05B mov eax, [eax+0x0C]
    c.esp = c.esp + 0x18u;  // 000BE05E add esp, 0x18
    W32(c.edx + 0xCu, c.eax);  // 000BE061 mov [edx+0x0C], eax
loc_000BE064:
    c.ecx = R32(c.ebp + 0x18u);  // 000BE064 mov ecx, [ebp+0x18]
    W32(c.esi + 0x138u, c.ecx);  // 000BE067 mov [esi+0x138], ecx
    c.ecx = c.esi;  // 000BE06D mov ecx, esi
    CallAt(c, 0x000C0E80, 0x000BE074);  // 000BE06F call 0x000C0E80
    c.edi = Pop(c);  // 000BE074 pop edi
    c.esi = Pop(c);  // 000BE075 pop esi
    c.ebx = Pop(c);  // 000BE076 pop ebx
    c.esp = c.ebp;  // 000BE077 mov esp, ebp
    c.ebp = Pop(c);  // 000BE079 pop ebp
    return Ret(c, 0x14);  // 000BE07A ret 0x14
}

// PhysConstraint_CheckMassRatio (000BEF70): al 1 when both bodies' inverse masses sit inside their limits and the combined ratio is positive, else al 0
void PhysConstraint_CheckMassRatio(X86Context& c) {
    c.eax = R32(c.ecx + 0xB0u);  // 000BEF70 mov eax, [ecx+0xB0]
    LoadSS(c, 1, R32(c.eax + 0x84u));  // 000BEF76 movss xmm1, dword ptr [eax+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x80u);  // 000BEF7E subss xmm1, [eax+0x80]
    LoadSS(c, 3, R32(0x83ECA0u));  // 000BEF86 movss xmm3, dword ptr [0x0083ECA0]
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 000BEF8E movss xmm2, dword ptr [eax+0x68]
    c.edx = R32(c.ecx + 0xB4u);  // 000BEF93 mov edx, [ecx+0xB4]
    c.xmm[0] = c.xmm[3];  // 000BEF99 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000BEF9C divss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x60u));  // 000BEFA0 movss xmm1, dword ptr [eax+0x60]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000BEFA5 addss xmm1, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_000BF0A9;  // 000BEFAC jbe 0x000BF0A9
    LoadSS(c, 1, R32(c.eax + 0x64u));  // 000BEFB2 movss xmm1, dword ptr [eax+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000BEFB7 subss xmm1, xmm0
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_000BF0A9;  // 000BEFBE jbe 0x000BF0A9
    LoadSS(c, 1, R32(c.edx + 0x84u));  // 000BEFC4 movss xmm1, dword ptr [edx+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x80u);  // 000BEFCC subss xmm1, [edx+0x80]
    LoadSS(c, 2, R32(c.edx + 0x68u));  // 000BEFD4 movss xmm2, dword ptr [edx+0x68]
    c.xmm[0] = c.xmm[3];  // 000BEFD9 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000BEFDC divss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x60u));  // 000BEFE0 movss xmm1, dword ptr [edx+0x60]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000BEFE5 addss xmm1, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_000BF0A9;  // 000BEFEC jbe 0x000BF0A9
    LoadSS(c, 1, R32(c.edx + 0x64u));  // 000BEFF2 movss xmm1, dword ptr [edx+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000BEFF7 subss xmm1, xmm0
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_000BF0A9;  // 000BEFFE jbe 0x000BF0A9
    LoadSS(c, 1, R32(c.ecx + 0x94u));  // 000BF004 movss xmm1, dword ptr [ecx+0x94]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x90u);  // 000BF00C subss xmm1, [ecx+0x90]
    c.xmm[2] = X86Xmm{};  // 000BF014 xorps xmm2, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x78u);  // 000BF017 mulss xmm1, [ecx+0x78]
    LoadSS(c, 4, R32(c.eax + 0x88u));  // 000BF01C movss xmm4, dword ptr [eax+0x88]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 000BF024 mulss xmm4, xmm1
    c.xmm[0] = c.xmm[2];  // 000BF028 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 000BF02B subss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000BF02F subss xmm0, xmm3
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_000BF0A9;  // 000BF036 jnb 0x000BF0A9
    LoadSS(c, 4, R32(c.edx + 0x88u));  // 000BF038 movss xmm4, dword ptr [edx+0x88]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 000BF040 mulss xmm4, xmm1
    c.xmm[1] = c.xmm[2];  // 000BF044 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 000BF047 subss xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 000BF04B subss xmm1, xmm3
    if (c.xmm[2].f[0] >= c.xmm[1].f[0]) goto loc_000BF0A9;  // 000BF052 jnb 0x000BF0A9
    LoadSS(c, 2, R32(c.eax + 0x84u));  // 000BF054 movss xmm2, dword ptr [eax+0x84]
    LoadSS(c, 3, R32(c.edx + 0x84u));  // 000BF05C movss xmm3, dword ptr [edx+0x84]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x80u);  // 000BF064 subss xmm2, [eax+0x80]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x68u);  // 000BF06C mulss xmm2, [eax+0x68]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.edx + 0x80u);  // 000BF071 subss xmm3, [edx+0x80]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.edx + 0x68u);  // 000BF079 mulss xmm3, [edx+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 000BF07E mulss xmm0, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[1].f[0];  // 000BF082 mulss xmm1, xmm1
    c.xmm[4] = c.xmm[1];  // 000BF086 movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 000BF089 mulss xmm4, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000BF08D mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000BF091 mulss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000BF095 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000BF099 mulss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000BF09D addss xmm0, xmm1
    if (!(c.xmm[4].f[0] > c.xmm[0].f[0])) goto loc_000BF0A9;  // 000BF0A4 jbe 0x000BF0A9
    SetLow8(c.eax, 0x1u);  // 000BF0A6 mov al, 0x01
    return Ret(c);  // 000BF0A8 ret
loc_000BF0A9:
    SetLow8(c.eax, 0u);  // 000BF0A9 xor al, al
    return Ret(c);  // 000BF0AB ret
}

// PhysConstraint_ComputeSplitWeights (000BF0B0): a constraint's two bodies' weights from their inverse masses (+0x68) and +0x88; al 1 with the square-root ratio scaled, or al 0 and the flag 4 cleared when the bodies are too light
void PhysConstraint_ComputeSplitWeights(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x8u;  // 000BF0B0 sub esp, 0x08
    c.edx = R32(c.ecx + 0xB0u);  // 000BF0B3 mov edx, [ecx+0xB0]
    c.eax = R32(c.ecx + 0xB4u);  // 000BF0B9 mov eax, [ecx+0xB4]
    c.xmm[5] = X86Xmm{};  // 000BF0BF xorps xmm5, xmm5
    LoadSS(c, 0, R32(c.edx + 0x88u));  // 000BF0C2 movss xmm0, dword ptr [edx+0x88]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x78u);  // 000BF0CA mulss xmm0, [ecx+0x78]
    LoadSS(c, 2, R32(c.eax + 0x88u));  // 000BF0CF movss xmm2, dword ptr [eax+0x88]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx + 0x78u);  // 000BF0D7 mulss xmm2, [ecx+0x78]
    LoadSS(c, 3, R32(c.edx + 0x68u));  // 000BF0DC movss xmm3, dword ptr [edx+0x68]
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 000BF0E1 movss xmm4, dword ptr [eax+0x68]
    c.xmm[1] = c.xmm[5];  // 000BF0E6 movaps xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000BF0E9 subss xmm1, xmm0
    c.xmm[0] = c.xmm[5];  // 000BF0ED movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000BF0F0 subss xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 000BF0F4 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000BF0F7 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 000BF0FB mulss xmm0, xmm0
    c.xmm[1] = c.xmm[3];  // 000BF0FF movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000BF102 mulss xmm1, xmm3
    c.xmm[6] = c.xmm[4];  // 000BF106 movaps xmm6, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000BF109 mulss xmm1, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 000BF10D mulss xmm6, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 000BF111 mulss xmm6, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 000BF115 mulss xmm0, xmm2
    LoadSS(c, 2, R32(0x83EFFCu));  // 000BF119 movss xmm2, dword ptr [0x0083EFFC]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[6].f[0];  // 000BF121 addss xmm1, xmm6
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000BF128 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 000BF12E movss [esp], xmm0
    if (fa >= fb) goto loc_000BF15B;  // 000BF133 jnb 0x000BF15B
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_000BF15B;  // 000BF138 jnbe 0x000BF15B
    W32(c.eax + 0x8Cu, R32(c.eax + 0x8Cu) & 0xFFFFFFFBu);  // 000BF13A and dword ptr [eax+0x8C], 0xFFFFFFFB
    c.ecx = R32(c.edx + 0x68u);  // 000BF141 mov ecx, [edx+0x68]
    c.edx = R32(c.esp + 0xCu);  // 000BF144 mov edx, [esp+0x0C]
    W32(c.edx, c.ecx);  // 000BF148 mov [edx], ecx
    c.eax = R32(c.eax + 0x68u);  // 000BF14A mov eax, [eax+0x68]
    c.ecx = R32(c.esp + 0x10u);  // 000BF14D mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 000BF151 mov [ecx], eax
    SetLow8(c.eax, 0u);  // 000BF153 xor al, al
    c.esp = c.esp + 0x8u;  // 000BF155 add esp, 0x08
    return Ret(c, 0x8);  // 000BF158 ret 0x08
loc_000BF15B:
    c.ecx = R32(c.eax + 0x8Cu);  // 000BF15B mov ecx, [eax+0x8C]
    c.ecx = c.ecx | 0x4u;  // 000BF161 or ecx, 0x04
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    W32(c.eax + 0x8Cu, c.ecx);  // 000BF167 mov [eax+0x8C], ecx
    if (fa > fb) {  // 000BF16D jbe 0x000BF182
        x87_push(c, double(F(c.esp)));  // 000BF16F fld [esp]
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000BF172 fdiv [esp+0x04]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000BF176 fsqrt
        FstpF(c, c.esp + 0x4u);  // 000BF178 fstp [esp+0x04]
        LoadSS(c, 5, R32(c.esp + 0x4u));  // 000BF17C movss xmm5, dword ptr [esp+0x04]
    }
    c.edx = R32(c.esp + 0xCu);  // 000BF182 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 000BF186 mov eax, [esp+0x10]
    c.xmm[0] = c.xmm[5];  // 000BF18A movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000BF18D mulss xmm0, xmm3
    W32(c.edx, c.xmm[0].u[0]);  // 000BF191 movss [edx], xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 000BF195 mulss xmm5, xmm4
    W32(c.eax, c.xmm[5].u[0]);  // 000BF199 movss [eax], xmm5
    SetLow8(c.eax, 0x1u);  // 000BF19D mov al, 0x01
    c.esp = c.esp + 0x8u;  // 000BF19F add esp, 0x08
    return Ret(c, 0x8);  // 000BF1A2 ret 0x08
}

// PhysBody_UpdateSleep (000BF330): a body's motion energy (+0x168) from its velocities; below the threshold the rest timer grows by the step and sets the asleep flag (4) once past the limit, above it the timer and flag are cleared
void PhysBody_UpdateSleep(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000BF330 push ebp
    c.ebp = c.esp;  // 000BF331 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BF333 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000BF336 sub esp, 0x10
    c.eax = R32(c.ebp + 0x8u);  // 000BF339 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BF33C movaps xmm0, [eax+0xE0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BF343 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000BF346 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BF349 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000BF34D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BF350 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000BF354 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000BF358 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0xD0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF35C movaps xmm1, [eax+0xD0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000BF363 mulps xmm1, xmm1
    c.xmm[2] = c.xmm[1];  // 000BF366 movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000BF369 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000BF36C shufps xmm2, xmm1, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000BF370 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 000BF374 addss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000BF378 addss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000BF37C addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BF380 movaps [esp], xmm1
    LoadSS(c, 0, R32(c.esp));  // 000BF384 movss xmm0, dword ptr [esp]
    fa = c.xmm[0].f[0]; fb = F(c.ebp + 0xCu);
    W32(c.eax + 0x168u, c.xmm[0].u[0]);  // 000BF38D movss [eax+0x168], xmm0
    if (fa > fb) {  // 000BF395 jbe 0x000BF3B5
        c.ecx = R32(c.eax + 0x144u);  // 000BF397 mov ecx, [eax+0x144]
        c.xmm[0] = X86Xmm{};  // 000BF39D xorps xmm0, xmm0
        c.ecx = c.ecx & 0xFFFFFFFBu;  // 000BF3A0 and ecx, 0xFFFFFFFB
        W32(c.eax + 0x164u, c.xmm[0].u[0]);  // 000BF3A3 movss [eax+0x164], xmm0
        W32(c.eax + 0x144u, c.ecx);  // 000BF3AB mov [eax+0x144], ecx
        c.esp = c.ebp;  // 000BF3B1 mov esp, ebp
        c.ebp = Pop(c);  // 000BF3B3 pop ebp
        return Ret(c);  // 000BF3B4 ret
    }
    c.ecx = R32(c.eax + 0x144u);  // 000BF3B5 mov ecx, [eax+0x144]
    if (((c.ecx & 0xFF) & 0x4u) != 0) goto loc_000BF3F5;  // 000BF3BE jnz 0x000BF3F5
    LoadSS(c, 0, R32(c.eax + 0x164u));  // 000BF3C0 movss xmm0, dword ptr [eax+0x164]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0x10u);  // 000BF3C8 addss xmm0, [ebp+0x10]
    fa = c.xmm[0].f[0]; fb = F(0x83EB24u);
    W32(c.eax + 0x164u, c.xmm[0].u[0]);  // 000BF3D4 movss [eax+0x164], xmm0
    if (!(fa >= fb)) goto loc_000BF3F5;  // 000BF3DC jb 0x000BF3F5
    c.edx = R32(c.eax + 0x15Cu);  // 000BF3DE mov edx, [eax+0x15C]
    if (int32_t(c.edx) < int32_t(R32(c.eax + 0x160u))) goto loc_000BF3F5;  // 000BF3EA jl 0x000BF3F5
    c.ecx = c.ecx | 0x4u;  // 000BF3EC or ecx, 0x04
    W32(c.eax + 0x144u, c.ecx);  // 000BF3EF mov [eax+0x144], ecx
loc_000BF3F5:
    c.esp = c.ebp;  // 000BF3F5 mov esp, ebp
    c.ebp = Pop(c);  // 000BF3F7 pop ebp
    return Ret(c);  // 000BF3F8 ret
}

// PhysBody_AccumulateVelocityDots (000BF400): the dot of (+0xB0 - +0xC0) with +0xC0 added to the second argument and its squared length to the first
void PhysBody_AccumulateVelocityDots(X86Context& c) {
    Push(c, c.ebp);  // 000BF400 push ebp
    c.ebp = c.esp;  // 000BF401 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BF403 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000BF406 sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.ecx + 0xB0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF409 movaps xmm1, [ecx+0xB0]
    c.edx = R32(c.ecx + 0xC4u);  // 000BF410 mov edx, [ecx+0xC4]
    { uint32_t ea = (uint32_t)(c.ecx + 0xC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BF416 movaps xmm0, [ecx+0xC0]
    c.eax = c.ecx + 0xC0u;  // 000BF41D lea eax, [ecx+0xC0]
    c.ecx = R32(c.eax);  // 000BF423 mov ecx, [eax]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BF425 subps xmm1, xmm0
    W32(c.esp, c.ecx);  // 000BF428 mov [esp], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000BF42B mov ecx, [eax+0x08]
    W32(c.esp + 0x4u, c.edx);  // 000BF42E mov [esp+0x04], edx
    c.edx = R32(c.eax + 0xCu);  // 000BF432 mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 000BF435 mov eax, [ebp+0x0C]
    W32(c.esp + 0x8u, c.ecx);  // 000BF438 mov [esp+0x08], ecx
    W32(c.esp + 0xCu, c.edx);  // 000BF43C mov [esp+0x0C], edx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BF440 movaps xmm2, [esp]
    c.xmm[0] = c.xmm[1];  // 000BF444 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BF447 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000BF44A movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000BF44D shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000BF451 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000BF454 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000BF458 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000BF45C addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BF460 movaps [esp], xmm0
    LoadSS(c, 0, R32(c.eax));  // 000BF464 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp);  // 000BF468 addss xmm0, [esp]
    W32(c.eax, c.xmm[0].u[0]);  // 000BF46D movss [eax], xmm0
    c.eax = R32(c.ebp + 0x8u);  // 000BF471 mov eax, [ebp+0x08]
    c.xmm[0] = c.xmm[1];  // 000BF474 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BF477 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000BF47A movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000BF47D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BF480 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BF484 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000BF488 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000BF48C addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BF490 movaps [esp], xmm0
    LoadSS(c, 0, R32(c.eax));  // 000BF494 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp);  // 000BF498 addss xmm0, [esp]
    W32(c.eax, c.xmm[0].u[0]);  // 000BF49D movss [eax], xmm0
    c.esp = c.ebp;  // 000BF4A1 mov esp, ebp
    c.ebp = Pop(c);  // 000BF4A3 pop ebp
    return Ret(c, 0x8);  // 000BF4A4 ret 0x08
}

// PhysBody_AddVelocity (000BF720): two vectors added to a body's linear (+0xD0) and angular (+0xE0) velocity
void PhysBody_AddVelocity(X86Context& c) {
    Push(c, c.ebp);  // 000BF720 push ebp
    c.ebp = c.esp;  // 000BF721 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BF723 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000BF726 sub esp, 0x2C
    c.edx = R32(c.ebp + 0xCu);  // 000BF729 mov edx, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x8u);  // 000BF72C mov ecx, [ebp+0x08]
    Push(c, c.esi);  // 000BF72F push esi
    c.esi = R32(c.edx);  // 000BF730 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 000BF732 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 000BF736 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000BF739 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 000BF73D mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000BF740 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 000BF743 mov [esp+0x1C], edx
    c.eax = c.ecx + 0xD0u;  // 000BF747 lea eax, [ecx+0xD0]
    W32(c.esp + 0x18u, c.esi);  // 000BF74D mov [esp+0x18], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BF751 movaps xmm0, [esp+0x10]
    c.edx = c.eax;  // 000BF756 mov edx, eax
    c.esi = R32(c.edx);  // 000BF758 mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 000BF75A mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 000BF75E mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 000BF761 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 000BF765 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000BF768 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 000BF76B mov [esp+0x2C], edx
    W32(c.esp + 0x28u, c.esi);  // 000BF76F mov [esp+0x28], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF773 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BF778 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BF77B movaps [eax], xmm1
    c.eax = c.ecx + 0xE0u;  // 000BF77E lea eax, [ecx+0xE0]
    c.ecx = R32(c.ebp + 0x10u);  // 000BF784 mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx);  // 000BF787 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000BF789 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000BF78D mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000BF790 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000BF794 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000BF797 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000BF79A mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 000BF79E mov [esp+0x2C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BF7A2 movaps xmm0, [esp+0x20]
    c.edx = c.eax;  // 000BF7A7 mov edx, eax
    c.ecx = R32(c.edx);  // 000BF7A9 mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 000BF7AB mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000BF7AF mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000BF7B2 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000BF7B6 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000BF7B9 mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000BF7BC mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000BF7C0 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF7C4 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BF7C9 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BF7CC movaps [eax], xmm1
    c.esi = Pop(c);  // 000BF7CF pop esi
    c.esp = c.ebp;  // 000BF7D0 mov esp, ebp
    c.ebp = Pop(c);  // 000BF7D2 pop ebp
    return Ret(c);  // 000BF7D3 ret
}

// PhysBody_GetPointVelocity (000BF7E0): a body's velocity at a point: linear velocity plus angular velocity cross the offset from its centre
void PhysBody_GetPointVelocity(X86Context& c) {
    Push(c, c.ebp);  // 000BF7E0 push ebp
    c.ebp = c.esp;  // 000BF7E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BF7E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000BF7E6 sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 000BF7E9 mov eax, [ebp+0x0C]
    if ((uint32_t(R8(c.eax + 0x144u)) & 0x10u) != 0) {  // 000BF7F3 jz 0x000BF821
        c.edx = R32(0x7CE0C0u);  // 000BF7F5 mov edx, [0x007CE0C0]
        c.eax = R32(c.ebp + 0x8u);  // 000BF7FB mov eax, [ebp+0x08]
        c.ecx = c.eax;  // 000BF7FE mov ecx, eax
        W32(c.ecx, c.edx);  // 000BF800 mov [ecx], edx
        c.edx = R32(0x7CE0C4u);  // 000BF802 mov edx, [0x007CE0C4]
        W32(c.ecx + 0x4u, c.edx);  // 000BF808 mov [ecx+0x04], edx
        c.edx = R32(0x7CE0C8u);  // 000BF80B mov edx, [0x007CE0C8]
        W32(c.ecx + 0x8u, c.edx);  // 000BF811 mov [ecx+0x08], edx
        c.edx = R32(0x7CE0CCu);  // 000BF814 mov edx, [0x007CE0CC]
        W32(c.ecx + 0xCu, c.edx);  // 000BF81A mov [ecx+0x0C], edx
        c.esp = c.ebp;  // 000BF81D mov esp, ebp
        c.ebp = Pop(c);  // 000BF81F pop ebp
        return Ret(c);  // 000BF820 ret
    }
    { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BF821 movaps xmm0, [eax+0xE0]
    c.ecx = R32(c.ebp + 0x10u);  // 000BF828 mov ecx, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF82B movaps xmm1, [ecx]
    c.eax = c.eax + 0xD0u;  // 000BF82E add eax, 0xD0
    c.edx = R32(c.eax);  // 000BF833 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 000BF835 mov ecx, [eax+0x04]
    c.xmm[2] = c.xmm[0];  // 000BF838 movaps xmm2, xmm0
    W32(c.esp, c.edx);  // 000BF83B mov [esp], edx
    c.edx = R32(c.eax + 0x8u);  // 000BF83E mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000BF841 mov eax, [eax+0x0C]
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BF844 shufps xmm2, xmm0, 0xC9
    c.xmm[3] = c.xmm[1];  // 000BF848 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BF84B shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BF84F mulps xmm2, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BF852 mulps xmm0, xmm3
    W32(c.esp + 0xCu, c.eax);  // 000BF855 mov [esp+0x0C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000BF859 mov eax, [ebp+0x08]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BF85C subps xmm0, xmm2
    W32(c.esp + 0x4u, c.ecx);  // 000BF85F mov [esp+0x04], ecx
    W32(c.esp + 0x8u, c.edx);  // 000BF863 mov [esp+0x08], edx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF867 movaps xmm1, [esp]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BF86B shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BF86F addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BF872 movups [eax], xmm1
    c.esp = c.ebp;  // 000BF875 mov esp, ebp
    c.ebp = Pop(c);  // 000BF877 pop ebp
    return Ret(c);  // 000BF878 ret
}

// PhysContact_GetNormalVelocity (000BF880): a contact's relative velocity along its normal
void PhysContact_GetNormalVelocity(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BF880 push ebp
    c.ebp = c.esp;  // 000BF881 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BF883 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000BF886 sub esp, 0x10
    c.eax = R32(c.ecx + 0x94u);  // 000BF889 mov eax, [ecx+0x94]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BF88F movaps xmm0, [eax+0x20]
    c.edx = R32(c.eax + 0x10u);  // 000BF893 mov edx, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF896 movaps xmm1, [ecx+0x20]
    c.eax = c.eax + 0x10u;  // 000BF89A add eax, 0x10
    W32(c.esp, c.edx);  // 000BF89D mov [esp], edx
    c.edx = R32(c.eax + 0x4u);  // 000BF8A0 mov edx, [eax+0x04]
    W32(c.esp + 0x4u, c.edx);  // 000BF8A3 mov [esp+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000BF8A7 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000BF8AA mov eax, [eax+0x0C]
    c.xmm[2] = c.xmm[0];  // 000BF8AD movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BF8B0 shufps xmm2, xmm0, 0xC9
    c.xmm[3] = c.xmm[1];  // 000BF8B4 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BF8B7 shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BF8BB mulps xmm2, xmm1
    W32(c.esp + 0xCu, c.eax);  // 000BF8BE mov [esp+0x0C], eax
    c.eax = R32(c.ecx + 0x98u);  // 000BF8C2 mov eax, [ecx+0x98]
    ua = c.eax;
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BF8CA mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BF8CD subps xmm0, xmm2
    W32(c.esp + 0x8u, c.edx);  // 000BF8D0 mov [esp+0x08], edx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF8D4 movaps xmm1, [esp]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BF8D8 shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BF8DC addps xmm1, xmm0
    if (ua != 0) {  // 000BF8DF jz 0x000BF92C
        { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BF8E1 movaps xmm0, [eax+0x20]
        c.edx = R32(c.eax + 0x10u);  // 000BF8E5 mov edx, [eax+0x10]
        { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BF8E8 movaps xmm2, [ecx+0x30]
        c.eax = c.eax + 0x10u;  // 000BF8EC add eax, 0x10
        W32(c.esp, c.edx);  // 000BF8EF mov [esp], edx
        c.edx = R32(c.eax + 0x4u);  // 000BF8F2 mov edx, [eax+0x04]
        c.xmm[3] = c.xmm[0];  // 000BF8F5 movaps xmm3, xmm0
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BF8F8 shufps xmm3, xmm0, 0xC9
        c.xmm[4] = c.xmm[2];  // 000BF8FC movaps xmm4, xmm2
        W32(c.esp + 0x4u, c.edx);  // 000BF8FF mov [esp+0x04], edx
        c.edx = R32(c.eax + 0x8u);  // 000BF903 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000BF906 mov eax, [eax+0x0C]
        { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[3]; }  // 000BF909 shufps xmm4, xmm2, 0xC9
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000BF90D mulps xmm3, xmm2
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BF910 mulps xmm0, xmm4
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BF913 subps xmm0, xmm3
        W32(c.esp + 0x8u, c.edx);  // 000BF916 mov [esp+0x08], edx
        W32(c.esp + 0xCu, c.eax);  // 000BF91A mov [esp+0x0C], eax
        { uint32_t ea = (uint32_t)(c.esp); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BF91E movaps xmm2, [esp]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BF922 shufps xmm0, xmm0, 0xC9
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000BF926 addps xmm2, xmm0
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BF929 subps xmm1, xmm2
    }
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BF92C movaps xmm0, [ecx+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000BF930 mulps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000BF933 movaps xmm0, xmm1
    c.xmm[2] = c.xmm[1];  // 000BF936 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 000BF939 shufps xmm0, xmm1, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BF93D shufps xmm2, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000BF941 addss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000BF945 addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BF949 movaps [esp], xmm1
    x87_push(c, double(F(c.esp)));  // 000BF94D fld [esp]
    c.esp = c.ebp;  // 000BF950 mov esp, ebp
    c.ebp = Pop(c);  // 000BF952 pop ebp
    return Ret(c);  // 000BF953 ret
}

// PhysConstraint_ApplyImpulse (000BF960): a constraint row's impulse applied to its bodies' linear and angular velocities
void PhysConstraint_ApplyImpulse(X86Context& c) {
    Push(c, c.ebp);  // 000BF960 push ebp
    c.ebp = c.esp;  // 000BF961 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BF963 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 000BF966 sub esp, 0x18
    c.eax = R32(c.ecx + 0x94u);  // 000BF969 mov eax, [ecx+0x94]
    LoadSS(c, 0, R32(c.eax + 0x30u));  // 000BF96F movss xmm0, dword ptr [eax+0x30]
    c.edx = R32(c.ebp + 0x8u);  // 000BF974 mov edx, [ebp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx);  // 000BF977 mulss xmm0, [edx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF97B movaps xmm1, [ecx+0x10]
    Push(c, c.esi);  // 000BF97F push esi
    c.eax = c.eax + 0x10u;  // 000BF980 add eax, 0x10
    Push(c, c.edi);  // 000BF983 push edi
    c.esi = c.eax;  // 000BF984 mov esi, eax
    c.edi = R32(c.esi);  // 000BF986 mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 000BF988 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 000BF98C mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000BF98F mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 000BF993 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000BF996 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 000BF999 mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.edi);  // 000BF99D mov [esp+0x18], edi
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BF9A1 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BF9A5 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF9A8 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BF9AD addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BF9B0 movaps [eax], xmm1
    c.eax = R32(c.ecx + 0x94u);  // 000BF9B3 mov eax, [ecx+0x94]
    { uint32_t ea = (uint32_t)(c.ecx + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF9B9 movaps xmm1, [ecx+0x40]
    LoadSS(c, 0, R32(c.edx));  // 000BF9BD movss xmm0, dword ptr [edx]
    c.eax = c.eax + 0x20u;  // 000BF9C1 add eax, 0x20
    c.esi = c.eax;  // 000BF9C4 mov esi, eax
    c.edi = R32(c.esi);  // 000BF9C6 mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 000BF9C8 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 000BF9CC mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000BF9CF mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 000BF9D3 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000BF9D6 mov esi, [esi+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BF9D9 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BF9DD mulps xmm0, xmm1
    W32(c.esp + 0x18u, c.edi);  // 000BF9E0 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.esi);  // 000BF9E4 mov [esp+0x1C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BF9E8 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BF9ED addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BF9F0 movaps [eax], xmm1
    c.eax = R32(c.ecx + 0x98u);  // 000BF9F3 mov eax, [ecx+0x98]
    if (c.eax != 0) {  // 000BF9FB jz 0x000BFA3D
        LoadSS(c, 0, R32(c.eax + 0x30u));  // 000BF9FD movss xmm0, dword ptr [eax+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx);  // 000BFA02 mulss xmm0, [edx]
        { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFA06 movaps xmm1, [ecx+0x10]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BFA0A shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFA0E mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFA11 movaps xmm1, [eax+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFA15 subps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFA18 movaps [eax+0x10], xmm1
        { uint32_t ea = (uint32_t)(c.ecx + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFA1C movaps xmm1, [ecx+0x50]
        c.ecx = R32(c.ecx + 0x98u);  // 000BFA20 mov ecx, [ecx+0x98]
        LoadSS(c, 0, R32(c.edx));  // 000BFA26 movss xmm0, dword ptr [edx]
        c.ecx = c.ecx + 0x20u;  // 000BFA2A add ecx, 0x20
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BFA2D shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFA31 mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFA34 movaps xmm1, [ecx]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFA37 subps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFA3A movaps [ecx], xmm1
    }
    c.edi = Pop(c);  // 000BFA3D pop edi
    c.esi = Pop(c);  // 000BFA3E pop esi
    c.esp = c.ebp;  // 000BFA3F mov esp, ebp
    c.ebp = Pop(c);  // 000BFA41 pop ebp
    return Ret(c, 0x4);  // 000BFA42 ret 0x04
}

// PhysContact_GetRelativeVelocity_3 (000BFB40): the point velocity of the first body (+0x130) minus the second's (+0x134, when set)
void PhysContact_GetRelativeVelocity_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BFB40 push ebp
    c.ebp = c.esp;  // 000BFB41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BFB43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000BFB46 sub esp, 0x20
    c.eax = R32(c.ecx + 0x130u);  // 000BFB49 mov eax, [ecx+0x130]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFB4F movaps xmm0, [eax+0x20]
    c.edx = R32(c.eax + 0x10u);  // 000BFB53 mov edx, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFB56 movaps xmm1, [ecx+0x10]
    c.eax = c.eax + 0x10u;  // 000BFB5A add eax, 0x10
    W32(c.esp, c.edx);  // 000BFB5D mov [esp], edx
    c.edx = R32(c.eax + 0x4u);  // 000BFB60 mov edx, [eax+0x04]
    W32(c.esp + 0x4u, c.edx);  // 000BFB63 mov [esp+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000BFB67 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000BFB6A mov eax, [eax+0x0C]
    c.xmm[2] = c.xmm[0];  // 000BFB6D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BFB70 shufps xmm2, xmm0, 0xC9
    c.xmm[3] = c.xmm[1];  // 000BFB74 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BFB77 shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BFB7B mulps xmm2, xmm1
    W32(c.esp + 0xCu, c.eax);  // 000BFB7E mov [esp+0x0C], eax
    c.eax = R32(c.ecx + 0x134u);  // 000BFB82 mov eax, [ecx+0x134]
    ua = c.eax;
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFB8A mulps xmm0, xmm3
    W32(c.esp + 0x8u, c.edx);  // 000BFB8D mov [esp+0x08], edx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFB91 movaps xmm1, [esp]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BFB95 subps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BFB98 shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BFB9C addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFB9F movaps [esp], xmm1
    if (ua != 0) {  // 000BFBA3 jz 0x000BFBF6
        { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFBA5 movaps xmm0, [eax+0x20]
        { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BFBA9 movaps xmm2, [ecx+0x20]
        c.ecx = R32(c.eax + 0x10u);  // 000BFBAD mov ecx, [eax+0x10]
        c.edx = R32(c.eax + 0x14u);  // 000BFBB0 mov edx, [eax+0x14]
        c.eax = c.eax + 0x10u;  // 000BFBB3 add eax, 0x10
        c.xmm[3] = c.xmm[0];  // 000BFBB6 movaps xmm3, xmm0
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BFBB9 shufps xmm3, xmm0, 0xC9
        c.xmm[4] = c.xmm[2];  // 000BFBBD movaps xmm4, xmm2
        { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[3]; }  // 000BFBC0 shufps xmm4, xmm2, 0xC9
        W32(c.esp + 0x10u, c.ecx);  // 000BFBC4 mov [esp+0x10], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000BFBC8 mov ecx, [eax+0x08]
        W32(c.esp + 0x14u, c.edx);  // 000BFBCB mov [esp+0x14], edx
        c.edx = R32(c.eax + 0xCu);  // 000BFBCF mov edx, [eax+0x0C]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000BFBD2 mulps xmm3, xmm2
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFBD5 mulps xmm0, xmm4
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BFBD8 subps xmm0, xmm3
        W32(c.esp + 0x18u, c.ecx);  // 000BFBDB mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 000BFBDF mov [esp+0x1C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BFBE3 movaps xmm2, [esp+0x10]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BFBE8 shufps xmm0, xmm0, 0xC9
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000BFBEC addps xmm2, xmm0
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFBEF subps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFBF2 movaps [esp], xmm1
    }
    c.eax = R32(c.ebp + 0x8u);  // 000BFBF6 mov eax, [ebp+0x08]
    c.edx = R32(c.esp);  // 000BFBF9 mov edx, [esp]
    c.ecx = c.eax;  // 000BFBFC mov ecx, eax
    W32(c.ecx, c.edx);  // 000BFBFE mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 000BFC00 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000BFC04 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 000BFC07 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000BFC0B mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 000BFC0E mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000BFC12 mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 000BFC15 mov esp, ebp
    c.ebp = Pop(c);  // 000BFC17 pop ebp
    return Ret(c, 0x4);  // 000BFC18 ret 0x04
}

// PhysBody_ApplyPositionCorrection (000BFD60): a body's velocity corrected by the contact's point velocity (0xBCB70), its three solver rows rescaled by the step, then 0xBFC20
void PhysBody_ApplyPositionCorrection(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000BFD60 push ebp
    c.ebp = c.esp;  // 000BFD61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BFD63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 000BFD66 sub esp, 0x14
    Push(c, c.ebx);  // 000BFD69 push ebx
    Push(c, c.esi);  // 000BFD6A push esi
    Push(c, c.edi);  // 000BFD6B push edi
    c.eax = c.esp + 0x10u;  // 000BFD6C lea eax, [esp+0x10]
    Push(c, c.eax);  // 000BFD70 push eax
    c.esi = c.ecx;  // 000BFD71 mov esi, ecx
    CallAt(c, 0x000BCB70, 0x000BFD78);  // 000BFD73 call 0x000BCB70
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFD78 movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esi + 0xD0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFD7B movaps xmm1, [esi+0xD0]
    c.ecx = R32(c.ebp + 0x8u);  // 000BFD82 mov ecx, [ebp+0x08]
    c.edi = R32(0x90A85Cu);  // 000BFD85 mov edi, [0x0090A85C]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFD8B subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esi + 0xD0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFD8E movaps [esi+0xD0], xmm1
    c.eax = R32(c.esi + 0x138u);  // 000BFD95 mov eax, [esi+0x138]
    ua = R32(c.eax); ub = c.ecx;
    c.xmm[1] = X86Xmm{};  // 000BFD9D xorps xmm1, xmm1
    if (ua == ub) {  // 000BFDA0 jnz 0x000BFDA6
        if (c.edi == 0) goto loc_000BFDAB;  // 000BFDA4 jz 0x000BFDAB
    }
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 000BFDA6 movss [eax+0x04], xmm1
loc_000BFDAB:
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 000BFDAB movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 000BFDB0 movss xmm0, dword ptr [ebp+0x0C]
    c.edx = c.esi + 0x90u;  // 000BFDB5 lea edx, [esi+0x90]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 000BFDBB mulss xmm2, xmm0
    W32(c.edx, c.xmm[2].u[0]);  // 000BFDBF movss [edx], xmm2
    c.eax = R32(c.esi + 0x138u);  // 000BFDC3 mov eax, [esi+0x138]
    c.ebx = R32(c.eax + 0x8u);  // 000BFDC9 mov ebx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 000BFDCC add eax, 0x08
    if (c.ebx == c.ecx) {  // 000BFDD1 jnz 0x000BFDD7
        if (c.edi == 0) goto loc_000BFDDC;  // 000BFDD5 jz 0x000BFDDC
    }
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 000BFDD7 movss [eax+0x04], xmm1
loc_000BFDDC:
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 000BFDDC movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 000BFDE1 mulss xmm2, xmm0
    W32(c.esi + 0x94u, c.xmm[2].u[0]);  // 000BFDE5 movss [esi+0x94], xmm2
    c.eax = R32(c.esi + 0x138u);  // 000BFDED mov eax, [esi+0x138]
    c.ebx = R32(c.eax + 0x10u);  // 000BFDF3 mov ebx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 000BFDF6 add eax, 0x10
    if (c.ebx == c.ecx) {  // 000BFDFB jnz 0x000BFE01
        if (c.edi == 0) goto loc_000BFE06;  // 000BFDFF jz 0x000BFE06
    }
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 000BFE01 movss [eax+0x04], xmm1
loc_000BFE06:
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 000BFE06 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000BFE0B mulss xmm1, xmm0
    Push(c, c.edx);  // 000BFE0F push edx
    c.ecx = c.esi;  // 000BFE10 mov ecx, esi
    W32(c.esi + 0x98u, c.xmm[1].u[0]);  // 000BFE12 movss [esi+0x98], xmm1
    CallAt(c, 0x000BFC20, 0x000BFE1F);  // 000BFE1A call 0x000BFC20
    c.edi = Pop(c);  // 000BFE1F pop edi
    c.esi = Pop(c);  // 000BFE20 pop esi
    c.ebx = Pop(c);  // 000BFE21 pop ebx
    c.esp = c.ebp;  // 000BFE22 mov esp, ebp
    c.ebp = Pop(c);  // 000BFE24 pop ebp
    return Ret(c, 0x8);  // 000BFE25 ret 0x08
}

// PhysConstraint_ApplyScaledImpulses (000C01E0): each of a constraint's up to three rows: the impulse blended toward the previous by the factor, clamped (PhysConstraint_ClampImpulse) and applied (PhysConstraint_ApplyImpulse); then 0xC0000
void PhysConstraint_ApplyScaledImpulses(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000C01E0 push ebp
    Push(c, c.esi);  // 000C01E1 push esi
    c.ebp = c.ecx;  // 000C01E2 mov ebp, ecx
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x9Cu)));  // 000C01E4 mov al, byte ptr [ebp+0x9C]
    ua = (c.eax & 0xFF); ub = 0x8u;
    c.esi = c.ebp + 0x10u;  // 000C01EC lea esi, [ebp+0x10]
    Push(c, c.edi);  // 000C01EF push edi
    if ((ua & ub) != 0) {  // 000C01F0 jz 0x000C020C
        LoadSS(c, 0, R32(c.esi + 0x68u));  // 000C01F2 movss xmm0, dword ptr [esi+0x68]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x6Cu);  // 000C01F7 subss xmm0, [esi+0x6C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 000C01FC mulss xmm0, [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x6Cu);  // 000C0202 addss xmm0, [esi+0x6C]
        W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 000C0207 movss [esi+0x68], xmm0
    }
    c.eax = R32(c.esi + 0x68u);  // 000C020C mov eax, [esi+0x68]
    c.edi = c.esi + 0x68u;  // 000C020F lea edi, [esi+0x68]
    Push(c, c.eax);  // 000C0212 push eax
    c.ecx = c.esi;  // 000C0213 mov ecx, esi
    CallAt(c, 0x000BEF00, 0x000C021A);  // 000C0215 call 0x000BEF00
    FstpF(c, c.edi);  // 000C021A fstp [edi]
    Push(c, c.edi);  // 000C021C push edi
    c.ecx = c.esi;  // 000C021D mov ecx, esi
    CallAt(c, 0x000BF960, 0x000C0224);  // 000C021F call 0x000BF960
    c.esi = R32(c.ebp + 0xB0u);  // 000C0224 mov esi, [ebp+0xB0]
    if (c.esi == 0) goto loc_000C02B9;  // 000C022C jz 0x000C02B9
    if ((uint32_t(R8(c.esi + 0x8Cu)) & 0x8u) != 0) {  // 000C0239 jz 0x000C0255
        LoadSS(c, 0, R32(c.esi + 0x68u));  // 000C023B movss xmm0, dword ptr [esi+0x68]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x6Cu);  // 000C0240 subss xmm0, [esi+0x6C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 000C0245 mulss xmm0, [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x6Cu);  // 000C024B addss xmm0, [esi+0x6C]
        W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 000C0250 movss [esi+0x68], xmm0
    }
    c.ecx = R32(c.esi + 0x68u);  // 000C0255 mov ecx, [esi+0x68]
    c.edi = c.esi + 0x68u;  // 000C0258 lea edi, [esi+0x68]
    Push(c, c.ecx);  // 000C025B push ecx
    c.ecx = c.esi;  // 000C025C mov ecx, esi
    CallAt(c, 0x000BEF00, 0x000C0263);  // 000C025E call 0x000BEF00
    FstpF(c, c.edi);  // 000C0263 fstp [edi]
    Push(c, c.edi);  // 000C0265 push edi
    c.ecx = c.esi;  // 000C0266 mov ecx, esi
    CallAt(c, 0x000BF960, 0x000C026D);  // 000C0268 call 0x000BF960
    c.esi = R32(c.ebp + 0xB4u);  // 000C026D mov esi, [ebp+0xB4]
    if (c.esi == 0) goto loc_000C02B9;  // 000C0275 jz 0x000C02B9
    if ((uint32_t(R8(c.esi + 0x8Cu)) & 0x8u) != 0) {  // 000C027E jz 0x000C029A
        LoadSS(c, 0, R32(c.esi + 0x68u));  // 000C0280 movss xmm0, dword ptr [esi+0x68]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x6Cu);  // 000C0285 subss xmm0, [esi+0x6C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 000C028A mulss xmm0, [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x6Cu);  // 000C0290 addss xmm0, [esi+0x6C]
        W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 000C0295 movss [esi+0x68], xmm0
    }
    c.edx = R32(c.esi + 0x68u);  // 000C029A mov edx, [esi+0x68]
    c.edi = c.esi + 0x68u;  // 000C029D lea edi, [esi+0x68]
    Push(c, c.edx);  // 000C02A0 push edx
    c.ecx = c.esi;  // 000C02A1 mov ecx, esi
    CallAt(c, 0x000BEF00, 0x000C02A8);  // 000C02A3 call 0x000BEF00
    FstpF(c, c.edi);  // 000C02A8 fstp [edi]
    Push(c, c.edi);  // 000C02AA push edi
    c.ecx = c.esi;  // 000C02AB mov ecx, esi
    CallAt(c, 0x000BF960, 0x000C02B2);  // 000C02AD call 0x000BF960
    c.ecx = c.ebp;  // 000C02B2 mov ecx, ebp
    CallAt(c, 0x000C0000, 0x000C02B9);  // 000C02B4 call 0x000C0000
loc_000C02B9:
    c.edi = Pop(c);  // 000C02B9 pop edi
    c.esi = Pop(c);  // 000C02BA pop esi
    c.ebp = Pop(c);  // 000C02BB pop ebp
    return Ret(c, 0x4);  // 000C02BC ret 0x04
}

// PhysContact_SolveNormalAndFriction (000C02C0): a contact's normal row solved (impulse clamped by PhysConstraint_ClampImpulse and applied), then both friction rows, then 0xC0000
void PhysContact_SolveNormalAndFriction(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000C02C0 push ebp
    Push(c, c.esi);  // 000C02C1 push esi
    Push(c, c.edi);  // 000C02C2 push edi
    c.edi = c.ecx;  // 000C02C3 mov edi, ecx
    c.esi = c.edi + 0x10u;  // 000C02C5 lea esi, [edi+0x10]
    c.ecx = c.esi;  // 000C02C8 mov ecx, esi
    CallAt(c, 0x000BC770, 0x000C02CF);  // 000C02CA call 0x000BC770
    { uint32_t ea = (uint32_t)(c.esi + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 000C02CF fsubr [esi+0x78]
    c.eax = R32(c.esi + 0x9Cu);  // 000C02D2 mov eax, [esi+0x9C]
    c.ebp = R32(c.esp + 0x10u);  // 000C02D8 mov ebp, [esp+0x10]
    FstpF(c, c.esi + 0x78u);  // 000C02DC fstp [esi+0x78]
    c.ecx = R32(c.eax);  // 000C02DF mov ecx, [eax]
    if (c.ecx == c.ebp) {  // 000C02E3 jnz 0x000C02EF
        c.ecx = R32(0x90A85Cu);  // 000C02E5 mov ecx, [0x0090A85C]
        if (c.ecx == 0) goto loc_000C02F7;  // 000C02ED jz 0x000C02F7
    }
    c.xmm[0] = X86Xmm{};  // 000C02EF xorps xmm0, xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000C02F2 movss [eax+0x04], xmm0
loc_000C02F7:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 000C02F7 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 000C02FC mulss xmm0, [esp+0x14]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000C0302 movss [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 000C0308 mov eax, [esp+0x10]
    Push(c, c.ebx);  // 000C030C push ebx
    c.ebx = c.esi + 0x68u;  // 000C030D lea ebx, [esi+0x68]
    Push(c, c.eax);  // 000C0310 push eax
    c.ecx = c.esi;  // 000C0311 mov ecx, esi
    W32(c.ebx, c.xmm[0].u[0]);  // 000C0313 movss [ebx], xmm0
    CallAt(c, 0x000BEF00, 0x000C031C);  // 000C0317 call 0x000BEF00
    FstpF(c, c.ebx);  // 000C031C fstp [ebx]
    Push(c, c.ebx);  // 000C031E push ebx
    c.ecx = c.esi;  // 000C031F mov ecx, esi
    CallAt(c, 0x000BF960, 0x000C0326);  // 000C0321 call 0x000BF960
    c.ecx = R32(c.edi + 0xB0u);  // 000C0326 mov ecx, [edi+0xB0]
    ua = c.ecx;
    c.ebx = Pop(c);  // 000C032E pop ebx
    if (ua == 0) goto loc_000C0354;  // 000C032F jz 0x000C0354
    c.esi = R32(c.esp + 0x14u);  // 000C0331 mov esi, [esp+0x14]
    Push(c, c.esi);  // 000C0335 push esi
    Push(c, c.ebp);  // 000C0336 push ebp
    CallAt(c, 0x000BFAD0, 0x000C033C);  // 000C0337 call 0x000BFAD0
    c.ecx = R32(c.edi + 0xB4u);  // 000C033C mov ecx, [edi+0xB4]
    if (c.ecx == 0) goto loc_000C0354;  // 000C0344 jz 0x000C0354
    Push(c, c.esi);  // 000C0346 push esi
    Push(c, c.ebp);  // 000C0347 push ebp
    CallAt(c, 0x000BFAD0, 0x000C034D);  // 000C0348 call 0x000BFAD0
    c.ecx = c.edi;  // 000C034D mov ecx, edi
    CallAt(c, 0x000C0000, 0x000C0354);  // 000C034F call 0x000C0000
loc_000C0354:
    c.edi = Pop(c);  // 000C0354 pop edi
    c.esi = Pop(c);  // 000C0355 pop esi
    c.ebp = Pop(c);  // 000C0356 pop ebp
    return Ret(c, 0x8);  // 000C0357 ret 0x08
}

// PhysBody_MulInvInertia (000C0540): a vector times a body's inverse inertia (the diagonal +0xB0 when the body is flagged, else the 3x3 at +0x80)
void PhysBody_MulInvInertia(X86Context& c) {
    Push(c, c.ebp);  // 000C0540 push ebp
    c.ebp = c.esp;  // 000C0541 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C0543 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x40u;  // 000C0546 sub esp, 0x40
    c.eax = R32(c.ebp + 0xCu);  // 000C0549 mov eax, [ebp+0x0C]
    if ((uint32_t(R8(c.eax + 0x144u)) & 0x2u) != 0) {  // 000C0553 jz 0x000C0576
        { uint32_t ea = (uint32_t)(c.eax + 0xB0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0555 movaps xmm0, [eax+0xB0]
        c.eax = R32(c.ebp + 0x10u);  // 000C055C mov eax, [ebp+0x10]
        c.xmm[1] = c.xmm[0];  // 000C055F movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C0562 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0566 movaps xmm0, [eax]
        c.eax = R32(c.ebp + 0x8u);  // 000C0569 mov eax, [ebp+0x08]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C056C mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C056F movups [eax], xmm0
        c.esp = c.ebp;  // 000C0572 mov esp, ebp
        c.ebp = Pop(c);  // 000C0574 pop ebp
        return Ret(c);  // 000C0575 ret
    }
    c.ecx = R32(c.ebp + 0x10u);  // 000C0576 mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx);  // 000C0579 mov edx, [ecx]
    W32(c.esp, c.edx);  // 000C057B mov [esp], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C057E mov edx, [ecx+0x04]
    W32(c.esp + 0x4u, c.edx);  // 000C0581 mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C0585 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C0588 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x8u, c.edx);  // 000C058B mov [esp+0x08], edx
    c.eax = c.eax + 0x80u;  // 000C058F add eax, 0x80
    W32(c.esp + 0xCu, c.ecx);  // 000C0594 mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0598 movaps xmm0, [esp]
    c.edx = c.eax;  // 000C059C mov edx, eax
    c.ecx = R32(c.edx);  // 000C059E mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 000C05A0 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000C05A4 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000C05A7 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000C05AB mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000C05AE mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000C05B1 mov [esp+0x18], ecx
    c.ecx = c.eax + 0x10u;  // 000C05B5 lea ecx, [eax+0x10]
    W32(c.esp + 0x1Cu, c.edx);  // 000C05B8 mov [esp+0x1C], edx
    c.edx = R32(c.ecx);  // 000C05BC mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000C05BE mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C05C2 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000C05C5 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C05C9 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C05CC mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x20u;  // 000C05CF add eax, 0x20
    W32(c.esp + 0x28u, c.edx);  // 000C05D2 mov [esp+0x28], edx
    c.edx = R32(c.eax);  // 000C05D6 mov edx, [eax]
    c.xmm[1] = c.xmm[0];  // 000C05D8 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C05DB shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 000C05DF movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C05E2 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000C05E7 mulps xmm1, xmm2
    W32(c.esp + 0x2Cu, c.ecx);  // 000C05EA mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000C05EE mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C05F1 movaps xmm3, [esp+0x20]
    W32(c.esp + 0x30u, c.edx);  // 000C05F6 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 000C05FA mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000C05FD mov eax, [eax+0x0C]
    c.xmm[2] = c.xmm[0];  // 000C0600 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000C0603 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000C0607 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000C060A movaps xmm2, xmm0
    W32(c.esp + 0x3Cu, c.eax);  // 000C060D mov [esp+0x3C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000C0611 mov eax, [ebp+0x08]
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000C0614 shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x34u, c.ecx);  // 000C0618 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 000C061C mov [esp+0x38], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0620 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C0625 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0628 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C062B addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C062E movups [eax], xmm1
    c.esp = c.ebp;  // 000C0631 mov esp, ebp
    c.ebp = Pop(c);  // 000C0633 pop ebp
    return Ret(c);  // 000C0634 ret
}

// PhysBody_InvInertiaTimes (000C0640): a vector times a body's inverse inertia (the diagonal +0xB0 when the body is flagged, else the 3x3 at +0x80) scaled by the factor
void PhysBody_InvInertiaTimes(X86Context& c) {
    Push(c, c.ebp);  // 000C0640 push ebp
    c.ebp = c.esp;  // 000C0641 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C0643 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x40u;  // 000C0646 sub esp, 0x40
    c.eax = R32(c.ebp + 0xCu);  // 000C0649 mov eax, [ebp+0x0C]
    if ((uint32_t(R8(c.eax + 0x144u)) & 0x2u) != 0) {  // 000C0653 jz 0x000C0682
        { uint32_t ea = (uint32_t)(c.eax + 0xB0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0655 movaps xmm1, [eax+0xB0]
        LoadSS(c, 0, R32(c.ebp + 0x14u));  // 000C065C movss xmm0, dword ptr [ebp+0x14]
        c.eax = R32(c.ebp + 0x10u);  // 000C0661 mov eax, [ebp+0x10]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000C0664 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0668 mulps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 000C066B movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C066E shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0672 movaps xmm0, [eax]
        c.eax = R32(c.ebp + 0x8u);  // 000C0675 mov eax, [ebp+0x08]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0678 mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C067B movups [eax], xmm0
        c.esp = c.ebp;  // 000C067E mov esp, ebp
        c.ebp = Pop(c);  // 000C0680 pop ebp
        return Ret(c);  // 000C0681 ret
    }
    c.ecx = R32(c.ebp + 0x10u);  // 000C0682 mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx);  // 000C0685 mov edx, [ecx]
    W32(c.esp, c.edx);  // 000C0687 mov [esp], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C068A mov edx, [ecx+0x04]
    W32(c.esp + 0x4u, c.edx);  // 000C068D mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C0691 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C0694 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x8u, c.edx);  // 000C0697 mov [esp+0x08], edx
    c.eax = c.eax + 0x80u;  // 000C069B add eax, 0x80
    W32(c.esp + 0xCu, c.ecx);  // 000C06A0 mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C06A4 movaps xmm0, [esp]
    c.edx = c.eax;  // 000C06A8 mov edx, eax
    c.ecx = R32(c.edx);  // 000C06AA mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 000C06AC mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000C06B0 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000C06B3 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000C06B7 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000C06BA mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000C06BD mov [esp+0x18], ecx
    c.ecx = c.eax + 0x10u;  // 000C06C1 lea ecx, [eax+0x10]
    W32(c.esp + 0x1Cu, c.edx);  // 000C06C4 mov [esp+0x1C], edx
    c.edx = R32(c.ecx);  // 000C06C8 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000C06CA mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C06CE mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000C06D1 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C06D5 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C06D8 mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x20u;  // 000C06DB add eax, 0x20
    c.xmm[1] = c.xmm[0];  // 000C06DE movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C06E1 shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x28u, c.edx);  // 000C06E5 mov [esp+0x28], edx
    c.edx = R32(c.eax);  // 000C06E9 mov edx, [eax]
    c.xmm[2] = c.xmm[1];  // 000C06EB movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C06EE movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000C06F3 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000C06F6 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000C06F9 shufps xmm2, xmm0, 0x55
    W32(c.esp + 0x2Cu, c.ecx);  // 000C06FD mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000C0701 mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C0704 movaps xmm3, [esp+0x20]
    W32(c.esp + 0x30u, c.edx);  // 000C0709 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 000C070D mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000C0710 mov eax, [eax+0x0C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000C0713 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000C0716 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000C0719 shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x3Cu, c.eax);  // 000C071D mov [esp+0x3C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000C0721 mov eax, [ebp+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 000C0724 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 000C0728 mov [esp+0x38], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C072C movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0731 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C0734 addps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C0737 addps xmm1, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 000C073A movss xmm0, dword ptr [ebp+0x14]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000C073F shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0743 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C0746 movups [eax], xmm0
    c.esp = c.ebp;  // 000C0749 mov esp, ebp
    c.ebp = Pop(c);  // 000C074B pop ebp
    return Ret(c);  // 000C074C ret
}

// PhysBody_IntegrateVelocities (000C0B90): a body's velocities saved (+0xF0, +0x100), the force scaled by the step and inverse mass added to the linear one, and the torque times the inverse inertia (PhysBody_InvInertiaTimes) to the angular one
void PhysBody_IntegrateVelocities(X86Context& c) {
    Push(c, c.ebp);  // 000C0B90 push ebp
    c.ebp = c.esp;  // 000C0B91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C0B93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 000C0B96 sub esp, 0x24
    c.eax = R32(c.ebp + 0x8u);  // 000C0B99 mov eax, [ebp+0x08]
    Push(c, c.ebx);  // 000C0B9C push ebx
    Push(c, c.esi);  // 000C0B9D push esi
    Push(c, c.edi);  // 000C0B9E push edi
    c.ecx = c.eax + 0xD0u;  // 000C0B9F lea ecx, [eax+0xD0]
    LoadSS(c, 0, R32(c.eax + 0x130u));  // 000C0BA5 movss xmm0, dword ptr [eax+0x130]
    c.esi = c.ecx;  // 000C0BAD mov esi, ecx
    c.edi = R32(c.esi);  // 000C0BAF mov edi, [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0xCu);  // 000C0BB1 mulss xmm0, [ebp+0x0C]
    c.edx = c.eax + 0xF0u;  // 000C0BB6 lea edx, [eax+0xF0]
    W32(c.edx, c.edi);  // 000C0BBC mov [edx], edi
    c.edi = R32(c.esi + 0x4u);  // 000C0BBE mov edi, [esi+0x04]
    W32(c.edx + 0x4u, c.edi);  // 000C0BC1 mov [edx+0x04], edi
    c.edi = R32(c.esi + 0x8u);  // 000C0BC4 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000C0BC7 mov esi, [esi+0x0C]
    W32(c.edx + 0x8u, c.edi);  // 000C0BCA mov [edx+0x08], edi
    W32(c.edx + 0xCu, c.esi);  // 000C0BCD mov [edx+0x0C], esi
    { uint32_t ea = (uint32_t)(c.eax + 0x110u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0BD0 movaps xmm1, [eax+0x110]
    c.esi = c.eax + 0xE0u;  // 000C0BD7 lea esi, [eax+0xE0]
    c.edx = c.eax + 0x100u;  // 000C0BDD lea edx, [eax+0x100]
    c.edi = c.esi;  // 000C0BE3 mov edi, esi
    c.ebx = R32(c.edi);  // 000C0BE5 mov ebx, [edi]
    W32(c.edx, c.ebx);  // 000C0BE7 mov [edx], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000C0BE9 mov ebx, [edi+0x04]
    W32(c.edx + 0x4u, c.ebx);  // 000C0BEC mov [edx+0x04], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000C0BEF mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000C0BF2 mov edi, [edi+0x0C]
    W32(c.edx + 0x8u, c.ebx);  // 000C0BF5 mov [edx+0x08], ebx
    W32(c.edx + 0xCu, c.edi);  // 000C0BF8 mov [edx+0x0C], edi
    c.edx = c.ecx;  // 000C0BFB mov edx, ecx
    c.edi = R32(c.edx);  // 000C0BFD mov edi, [edx]
    W32(c.esp + 0x10u, c.edi);  // 000C0BFF mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x4u);  // 000C0C03 mov edi, [edx+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000C0C06 mov [esp+0x14], edi
    c.edi = R32(c.edx + 0x8u);  // 000C0C0A mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000C0C0D mov edx, [edx+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000C0C10 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0C14 mulps xmm0, xmm1
    W32(c.esp + 0x1Cu, c.edx);  // 000C0C17 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.edi);  // 000C0C1B mov [esp+0x18], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0C1F movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C0C24 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C0C27 movaps [ecx], xmm1
    c.ecx = R32(c.ebp + 0xCu);  // 000C0C2A mov ecx, [ebp+0x0C]
    Push(c, c.ecx);  // 000C0C2D push ecx
    c.edx = c.eax + 0x120u;  // 000C0C2E lea edx, [eax+0x120]
    Push(c, c.edx);  // 000C0C34 push edx
    Push(c, c.eax);  // 000C0C35 push eax
    c.eax = c.esp + 0x2Cu;  // 000C0C36 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 000C0C3A push eax
    CallAt(c, 0x000C0640, 0x000C0C40);  // 000C0C3B call 0x000C0640
    c.ecx = R32(c.eax);  // 000C0C40 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000C0C42 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 000C0C45 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000C0C49 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 000C0C4C mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 000C0C50 mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 000C0C53 mov [esp+0x28], ecx
    c.eax = c.esi;  // 000C0C57 mov eax, esi
    c.ecx = R32(c.eax);  // 000C0C59 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 000C0C5B mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 000C0C5F mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0C62 movaps xmm0, [esp+0x20]
    W32(c.esp + 0x30u, c.ecx);  // 000C0C67 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000C0C6B mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000C0C6E mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000C0C72 mov edx, [eax+0x0C]
    c.esp = c.esp + 0x10u;  // 000C0C75 add esp, 0x10
    W32(c.esp + 0x28u, c.ecx);  // 000C0C78 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 000C0C7C mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0C80 movaps xmm1, [esp+0x20]
    c.edi = Pop(c);  // 000C0C85 pop edi
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C0C86 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C0C89 movaps [esi], xmm1
    c.esi = Pop(c);  // 000C0C8C pop esi
    c.ebx = Pop(c);  // 000C0C8D pop ebx
    c.esp = c.ebp;  // 000C0C8E mov esp, ebp
    c.ebp = Pop(c);  // 000C0C90 pop ebp
    return Ret(c);  // 000C0C91 ret
}

// PhysBody_InitSolverState (000C13E0): a body's three solver rows (+0x138) set from the argument and its +0x90 scaled by 1/step, and its angular velocity added to its linear one
void PhysBody_InitSolverState(X86Context& c) {
    Push(c, c.ebp);  // 000C13E0 push ebp
    c.ebp = c.esp;  // 000C13E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C13E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000C13E6 sub esp, 0x20
    { uint32_t ea = (uint32_t)(c.ecx + 0x90u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C13E9 movaps xmm1, [ecx+0x90]
    c.eax = R32(c.ecx + 0x138u);  // 000C13F0 mov eax, [ecx+0x138]
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 000C13F6 movss xmm0, dword ptr [ebp+0x0C]
    c.edx = R32(c.ebp + 0x8u);  // 000C13FB mov edx, [ebp+0x08]
    W32(c.eax, c.edx);  // 000C13FE mov [eax], edx
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000C1400 shufps xmm0, xmm0, 0x00
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000C1404 divss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C1408 movaps [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 000C140D movss xmm1, dword ptr [esp+0x10]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 000C1413 movss [eax+0x04], xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x90u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C1418 movaps xmm1, [ecx+0x90]
    c.eax = R32(c.ecx + 0x138u);  // 000C141F mov eax, [ecx+0x138]
    W32(c.eax + 0x8u, c.edx);  // 000C1425 mov [eax+0x08], edx
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000C1428 shufps xmm1, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000C142C divss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C1430 movaps [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 000C1435 movss xmm1, dword ptr [esp+0x10]
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 000C143B movss [eax+0x0C], xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x90u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C1440 movaps xmm1, [ecx+0x90]
    c.eax = c.eax + 0x8u;  // 000C1447 add eax, 0x08
    c.eax = R32(c.ecx + 0x138u);  // 000C144A mov eax, [ecx+0x138]
    W32(c.eax + 0x10u, c.edx);  // 000C1450 mov [eax+0x10], edx
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000C1453 shufps xmm1, xmm1, 0xAA
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000C1457 divss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C145B movaps [esp+0x10], xmm1
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000C1460 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 000C1466 movss [eax+0x14], xmm0
    c.eax = c.eax + 0x10u;  // 000C146B add eax, 0x10
    c.eax = c.ecx + 0xD0u;  // 000C146E lea eax, [ecx+0xD0]
    c.ecx = c.ecx + 0xE0u;  // 000C1474 add ecx, 0xE0
    c.edx = R32(c.ecx);  // 000C147A mov edx, [ecx]
    W32(c.esp, c.edx);  // 000C147C mov [esp], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C147F mov edx, [ecx+0x04]
    W32(c.esp + 0x4u, c.edx);  // 000C1482 mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C1486 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C1489 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x8u, c.edx);  // 000C148C mov [esp+0x08], edx
    W32(c.esp + 0xCu, c.ecx);  // 000C1490 mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C1494 movaps xmm0, [esp]
    c.edx = c.eax;  // 000C1498 mov edx, eax
    c.ecx = R32(c.edx);  // 000C149A mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 000C149C mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000C14A0 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000C14A3 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000C14A7 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000C14AA mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000C14AD mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000C14B1 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C14B5 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C14BA addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C14BD movaps [eax], xmm1
    c.esp = c.ebp;  // 000C14C0 mov esp, ebp
    c.ebp = Pop(c);  // 000C14C2 pop ebp
    return Ret(c, 0x8);  // 000C14C3 ret 0x08
}

// PhysWorld_Destroy (000C2A40): a physics world's pool counts and lists zeroed and its constraint pool destroyed (PhysConstraintPool30_Destroy)
void PhysWorld_Destroy(X86Context& c) {
    Push(c, c.esi);  // 000C2A40 push esi
    c.esi = c.ecx;  // 000C2A41 mov esi, ecx
    Push(c, c.edi);  // 000C2A43 push edi
    c.edi = 0u;  // 000C2A44 xor edi, edi
    W32(c.esi + 0x2A8u, c.edi);  // 000C2A46 mov [esi+0x2A8], edi
    W32(c.esi + 0x2A0u, c.edi);  // 000C2A4C mov [esi+0x2A0], edi
    W32(c.esi + 0x2ACu, c.edi);  // 000C2A52 mov [esi+0x2AC], edi
    W32(c.esi + 0x2A4u, c.edi);  // 000C2A58 mov [esi+0x2A4], edi
    W32(c.esi + 0x2B0u, c.edi);  // 000C2A5E mov [esi+0x2B0], edi
    W32(c.esi + 0x294u, c.edi);  // 000C2A64 mov [esi+0x294], edi
    W32(c.esi + 0x28Cu, c.edi);  // 000C2A6A mov [esi+0x28C], edi
    W32(c.esi + 0x298u, c.edi);  // 000C2A70 mov [esi+0x298], edi
    W32(c.esi + 0x290u, c.edi);  // 000C2A76 mov [esi+0x290], edi
    W32(c.esi + 0x29Cu, c.edi);  // 000C2A7C mov [esi+0x29C], edi
    W32(c.esi + 0x280u, c.edi);  // 000C2A82 mov [esi+0x280], edi
    W32(c.esi + 0x278u, c.edi);  // 000C2A88 mov [esi+0x278], edi
    W32(c.esi + 0x284u, c.edi);  // 000C2A8E mov [esi+0x284], edi
    W32(c.esi + 0x27Cu, c.edi);  // 000C2A94 mov [esi+0x27C], edi
    W32(c.esi + 0x288u, c.edi);  // 000C2A9A mov [esi+0x288], edi
    W32(c.esi + 0x26Cu, c.edi);  // 000C2AA0 mov [esi+0x26C], edi
    W32(c.esi + 0x264u, c.edi);  // 000C2AA6 mov [esi+0x264], edi
    W32(c.esi + 0x270u, c.edi);  // 000C2AAC mov [esi+0x270], edi
    W32(c.esi + 0x268u, c.edi);  // 000C2AB2 mov [esi+0x268], edi
    W32(c.esi + 0x274u, c.edi);  // 000C2AB8 mov [esi+0x274], edi
    W32(c.esi + 0x258u, c.edi);  // 000C2ABE mov [esi+0x258], edi
    W32(c.esi + 0x250u, c.edi);  // 000C2AC4 mov [esi+0x250], edi
    W32(c.esi + 0x25Cu, c.edi);  // 000C2ACA mov [esi+0x25C], edi
    W32(c.esi + 0x254u, c.edi);  // 000C2AD0 mov [esi+0x254], edi
    W32(c.esi + 0x260u, c.edi);  // 000C2AD6 mov [esi+0x260], edi
    W32(c.esi + 0x244u, c.edi);  // 000C2ADC mov [esi+0x244], edi
    W32(c.esi + 0x23Cu, c.edi);  // 000C2AE2 mov [esi+0x23C], edi
    W32(c.esi + 0x248u, c.edi);  // 000C2AE8 mov [esi+0x248], edi
    W32(c.esi + 0x240u, c.edi);  // 000C2AEE mov [esi+0x240], edi
    W32(c.esi + 0x24Cu, c.edi);  // 000C2AF4 mov [esi+0x24C], edi
    W32(c.esi + 0x230u, c.edi);  // 000C2AFA mov [esi+0x230], edi
    W32(c.esi + 0x228u, c.edi);  // 000C2B00 mov [esi+0x228], edi
    W32(c.esi + 0x234u, c.edi);  // 000C2B06 mov [esi+0x234], edi
    W32(c.esi + 0x22Cu, c.edi);  // 000C2B0C mov [esi+0x22C], edi
    W32(c.esi + 0x238u, c.edi);  // 000C2B12 mov [esi+0x238], edi
    W32(c.esi + 0x21Cu, c.edi);  // 000C2B18 mov [esi+0x21C], edi
    W32(c.esi + 0x220u, c.edi);  // 000C2B1E mov [esi+0x220], edi
    W32(c.esi + 0x224u, c.edi);  // 000C2B24 mov [esi+0x224], edi
    c.ecx = c.esi + 0x1FCu;  // 000C2B2A lea ecx, [esi+0x1FC]
    W32(c.esi + 0x210u, c.edi);  // 000C2B30 mov [esi+0x210], edi
    W32(c.esi + 0x214u, c.edi);  // 000C2B36 mov [esi+0x214], edi
    W32(c.esi + 0x218u, c.edi);  // 000C2B3C mov [esi+0x218], edi
    CallAt(c, 0x000BF4B0, 0x000C2B47);  // 000C2B42 call 0x000BF4B0
    W32(c.esi + 0x1F0u, c.edi);  // 000C2B47 mov [esi+0x1F0], edi
    W32(c.esi + 0x1E8u, c.edi);  // 000C2B4D mov [esi+0x1E8], edi
    W32(c.esi + 0x1F4u, c.edi);  // 000C2B53 mov [esi+0x1F4], edi
    W32(c.esi + 0x1ECu, c.edi);  // 000C2B59 mov [esi+0x1EC], edi
    W32(c.esi + 0x1F8u, c.edi);  // 000C2B5F mov [esi+0x1F8], edi
    W32(c.esi + 0x1DCu, c.edi);  // 000C2B65 mov [esi+0x1DC], edi
    W32(c.esi + 0x1D4u, c.edi);  // 000C2B6B mov [esi+0x1D4], edi
    W32(c.esi + 0x1E0u, c.edi);  // 000C2B71 mov [esi+0x1E0], edi
    W32(c.esi + 0x1D8u, c.edi);  // 000C2B77 mov [esi+0x1D8], edi
    W32(c.esi + 0x1E4u, c.edi);  // 000C2B7D mov [esi+0x1E4], edi
    W32(c.esi + 0x1C8u, c.edi);  // 000C2B83 mov [esi+0x1C8], edi
    W32(c.esi + 0x1CCu, c.edi);  // 000C2B89 mov [esi+0x1CC], edi
    W32(c.esi + 0x1D0u, c.edi);  // 000C2B8F mov [esi+0x1D0], edi
    W32(c.esi + 0x1B0u, c.edi);  // 000C2B95 mov [esi+0x1B0], edi
    W32(c.esi + 0x1B4u, c.edi);  // 000C2B9B mov [esi+0x1B4], edi
    W32(c.esi + 0x1B8u, c.edi);  // 000C2BA1 mov [esi+0x1B8], edi
    c.edi = Pop(c);  // 000C2BA7 pop edi
    c.esi = Pop(c);  // 000C2BA8 pop esi
    return Ret(c);  // 000C2BA9 ret
}

// PhysContact_ComputeBiasAndBounce (000C2BB0): a contact's bias from its separation and its bounce from the normal velocity
void PhysContact_ComputeBiasAndBounce(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);  // 000C2BB0 push ecx
    Push(c, c.esi);  // 000C2BB1 push esi
    c.esi = c.ecx;  // 000C2BB2 mov esi, ecx
    CallAt(c, 0x000BC510, 0x000C2BB9);  // 000C2BB4 call 0x000BC510
    FstpF(c, c.esp + 0x4u);  // 000C2BB9 fstp [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000C2BBD movss xmm0, dword ptr [esp+0x14]
    LoadSS(c, 1, R32(0x7CE5A0u));  // 000C2BC3 movss xmm1, dword ptr [0x007CE5A0]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 000C2BCE jnbe 0x000C2BD3
        c.xmm[0] = c.xmm[1];  // 000C2BD0 movaps xmm0, xmm1
    }
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 000C2BD3 movss xmm2, dword ptr [esp+0x04]
    c.xmm[1] = X86Xmm{};  // 000C2BD9 xorps xmm1, xmm1
    c.xmm[3] = c.xmm[2];  // 000C2BDC movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(0x7CE598u);  // 000C2BDF subss xmm3, [0x007CE598]
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[0].f[0];  // 000C2BE7 divss xmm3, xmm0
    c.xmm[0] = c.xmm[1];  // 000C2BEB movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000C2BEE subss xmm0, xmm3
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000C2BF5 movss [esi+0x7C], xmm0
    if (fa > fb) {  // 000C2BFA jbe 0x000C2C09
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x7CE594u);  // 000C2BFC mulss xmm0, [0x007CE594]
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000C2C04 movss [esi+0x7C], xmm0
    }
    LoadSS(c, 0, R32(0x83F094u));  // 000C2C09 movss xmm0, dword ptr [0x0083F094]
    if (c.xmm[0].f[0] > F(c.esi + 0x7Cu)) {  // 000C2C15 jbe 0x000C2C1C
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000C2C17 movss [esi+0x7C], xmm0
    }
    LoadSS(c, 0, R32(c.esi + 0x7Cu));  // 000C2C1C movss xmm0, dword ptr [esi+0x7C]
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 000C2C24 jb 0x000C2C33
        c.eax = R32(c.esi + 0x7Cu);  // 000C2C26 mov eax, [esi+0x7C]
        W32(c.esi + 0x78u, c.eax);  // 000C2C29 mov [esi+0x78], eax
        W32(c.esi + 0x7Cu, c.xmm[1].u[0]);  // 000C2C2C movss [esi+0x7C], xmm1
        goto loc_000C2C38;  // 000C2C31 jmp 0x000C2C38
    }
    W32(c.esi + 0x78u, c.xmm[1].u[0]);  // 000C2C33 movss [esi+0x78], xmm1
loc_000C2C38:
    LoadSS(c, 0, R32(0x83EFFCu));  // 000C2C38 movss xmm0, dword ptr [0x0083EFFC]
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 000C2C40 movss xmm3, dword ptr [esp+0x0C]
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_000C2CF7;  // 000C2C49 jbe 0x000C2CF7
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 000C2C4F movss xmm3, dword ptr [esp+0x10]
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_000C2CF7;  // 000C2C58 jbe 0x000C2CF7
    if (!(c.xmm[2].f[0] >= c.xmm[1].f[0])) goto loc_000C2CF7;  // 000C2C61 jb 0x000C2CF7
    c.ecx = c.esi;  // 000C2C67 mov ecx, esi
    CallAt(c, 0x000BC880, 0x000C2C6E);  // 000C2C69 call 0x000BC880
    FstpF(c, c.esp + 0x4u);  // 000C2C6E fstp [esp+0x04]
    c.ecx = c.esi;  // 000C2C72 mov ecx, esi
    CallAt(c, 0x000BC770, 0x000C2C79);  // 000C2C74 call 0x000BC770
    FstpF(c, c.esp + 0x14u);  // 000C2C79 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x4u)));  // 000C2C7D fld [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000C2C81 movss xmm0, dword ptr [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 000C2C87 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000C2C8B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000C2C8D fstp st0
    if (!(da > db)) {  // 000C2C8F jnbe 0x000C2C97
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 000C2C91 movss xmm0, dword ptr [esp+0x04]
    }
    c.ecx = R32(c.esi + 0x94u);  // 000C2C97 mov ecx, [esi+0x94]
    c.edx = R32(c.ecx + 0x34u);  // 000C2C9D mov edx, [ecx+0x34]
    if (!(c.xmm[0].f[0] > F(c.edx + 0x134u))) goto loc_000C2CF4;  // 000C2CA7 jbe 0x000C2CF4
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 000C2CA9 mulss xmm0, [esp+0x0C]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 000C2CAF movss xmm1, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 000C2CB8 jbe 0x000C2CBD
        c.xmm[0] = c.xmm[1];  // 000C2CBA movaps xmm0, xmm1
    }
    LoadSS(c, 1, R32(0x7CE5A4u));  // 000C2CBD movss xmm1, dword ptr [0x007CE5A4]
    if (c.xmm[1].f[0] >= F(c.esi + 0x7Cu)) {  // 000C2CC9 jb 0x000C2CE6
        c.xmm[1] = X86Xmm{};  // 000C2CCB xorps xmm1, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000C2CCE subss xmm1, xmm0
        LoadSS(c, 0, R32(c.esi + 0x7Cu));  // 000C2CD2 movss xmm0, dword ptr [esi+0x7C]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_000C2CF4;  // 000C2CDA jbe 0x000C2CF4
        c.xmm[0] = X86Xmm{};  // 000C2CDC xorps xmm0, xmm0
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000C2CDF movss [esi+0x7C], xmm0
        goto loc_000C2CEF;  // 000C2CE4 jmp 0x000C2CEF
    }
    LoadSS(c, 1, R32(c.esi + 0x78u));  // 000C2CE6 movss xmm1, dword ptr [esi+0x78]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000C2CEB subss xmm1, xmm0
loc_000C2CEF:
    W32(c.esi + 0x78u, c.xmm[1].u[0]);  // 000C2CEF movss [esi+0x78], xmm1
loc_000C2CF4:
    c.xmm[1] = X86Xmm{};  // 000C2CF4 xorps xmm1, xmm1
loc_000C2CF7:
    W32(c.esi + 0x80u, c.xmm[1].u[0]);  // 000C2CF7 movss [esi+0x80], xmm1
    c.esi = Pop(c);  // 000C2CFF pop esi
    c.ecx = Pop(c);  // 000C2D00 pop ecx
    return Ret(c, 0xC);  // 000C2D01 ret 0x0C
}

}  // namespace
}  // namespace
DECOMP_FUNC(00029BD0) { decomp::RagdollSphere_TransformToWorld(ctx); }
DECOMP_FUNC(0002AF10) { decomp::RagdollCapsulePool_Free(ctx); }
DECOMP_FUNC(0002B0A0) { decomp::RagdollPhysPool_Free(ctx); }
DECOMP_FUNC(0002B150) { decomp::PhysObjPool_Free(ctx); }
DECOMP_FUNC(0002B300) { decomp::VehiclePhysPool_Free(ctx); }
DECOMP_FUNC(0002B990) { decomp::Vec4_ClampSplat(ctx); }
DECOMP_FUNC(000B25D0) { decomp::Phys_GjkContact(ctx); }
DECOMP_FUNC(000B3360) { decomp::PhysRagdoll_AddEmptySlots(ctx); }
DECOMP_FUNC(000B33E0) { decomp::PhysRagdoll_SolveJointPositions(ctx); }
DECOMP_FUNC(000B35B0) { decomp::PhysRagdoll_AttachBodyToObject(ctx); }
DECOMP_FUNC(000B3960) { decomp::PhysRagdoll_DampBodyLinear(ctx); }
DECOMP_FUNC(000B3A80) { decomp::PhysRagdoll_DampBodyAngular(ctx); }
DECOMP_FUNC(000B3C00) { decomp::PhysRagdoll_AddVelocityForce(ctx); }
DECOMP_FUNC(000B3EF0) { decomp::PhysRagdoll_FreeBone(ctx); }
DECOMP_FUNC(000B5AE0) { decomp::PhysPool1c0_Free(ctx); }
DECOMP_FUNC(000B5B70) { decomp::PhysBodyPool_Free(ctx); }
DECOMP_FUNC(000B5C00) { decomp::PhysConstraintPool30_Free(ctx); }
DECOMP_FUNC(000B5C90) { decomp::PhysConstraintPool50_Free(ctx); }
DECOMP_FUNC(000B5D10) { decomp::PhysConstraintPoolF0_Free(ctx); }
DECOMP_FUNC(000B5DA0) { decomp::PhysConstraintPool60_Free(ctx); }
DECOMP_FUNC(000B5E80) { decomp::PhysConstraintPoolE0_Free(ctx); }
DECOMP_FUNC(000B5F10) { decomp::PhysConstraintPoolD0_Free(ctx); }
DECOMP_FUNC(000B6250) { decomp::PhysConstraintPool1B0_Free(ctx); }
DECOMP_FUNC(000B62D0) { decomp::PhysWorld_GetBodyPair(ctx); }
DECOMP_FUNC(000B63F0) { decomp::PhysConstraint28c_Setup(ctx); }
DECOMP_FUNC(000B71D0) { decomp::PhysBody_OffsetByPosition(ctx); }
DECOMP_FUNC(000B7260) { decomp::PhysBody_OffsetPoint(ctx); }
DECOMP_FUNC(000B73D0) { decomp::PhysBody_RotateVector(ctx); }
DECOMP_FUNC(000B7610) { decomp::PhysConstraint_SetWorldAxes(ctx); }
DECOMP_FUNC(000B7770) { decomp::PhysJoint_SnapBodyToAnchor(ctx); }
DECOMP_FUNC(000B9500) { decomp::PhysConstraint_ResetAccum(ctx); }
DECOMP_FUNC(000BAA30) { decomp::PhysContact_ComputeBias_3(ctx); }
DECOMP_FUNC(000BAC80) { decomp::Phys_PointsBoundingSphere(ctx); }
DECOMP_FUNC(000BB280) { decomp::Phys_BoxMassProperties(ctx); }
DECOMP_FUNC(000BBD30) { decomp::PhysBody_AddForceAtPoint(ctx); }
DECOMP_FUNC(000BC510) { decomp::PhysContact_GetSeparation(ctx); }
DECOMP_FUNC(000BC620) { decomp::PhysContact_GetPointSeparationVec(ctx); }
DECOMP_FUNC(000BC770) { decomp::PhysContact_GetNormalVelocity_2(ctx); }
DECOMP_FUNC(000BC880) { decomp::PhysContact_GetStateNormalVelocity(ctx); }
DECOMP_FUNC(000BC990) { decomp::PhysContact_GetJacobianSum(ctx); }
DECOMP_FUNC(000BCA50) { decomp::PhysContact_GetRelativeVelocity(ctx); }
DECOMP_FUNC(000BCB70) { decomp::PhysContact_GetRelativeVelocity_2(ctx); }
DECOMP_FUNC(000BDFA0) { decomp::PhysContact_SetBodies(ctx); }
DECOMP_FUNC(000BEF70) { decomp::PhysConstraint_CheckMassRatio(ctx); }
DECOMP_FUNC(000BF0B0) { decomp::PhysConstraint_ComputeSplitWeights(ctx); }
DECOMP_FUNC(000BF330) { decomp::PhysBody_UpdateSleep(ctx); }
DECOMP_FUNC(000BF400) { decomp::PhysBody_AccumulateVelocityDots(ctx); }
DECOMP_FUNC(000BF720) { decomp::PhysBody_AddVelocity(ctx); }
DECOMP_FUNC(000BF7E0) { decomp::PhysBody_GetPointVelocity(ctx); }
DECOMP_FUNC(000BF880) { decomp::PhysContact_GetNormalVelocity(ctx); }
DECOMP_FUNC(000BF960) { decomp::PhysConstraint_ApplyImpulse(ctx); }
DECOMP_FUNC(000BFB40) { decomp::PhysContact_GetRelativeVelocity_3(ctx); }
DECOMP_FUNC(000BFD60) { decomp::PhysBody_ApplyPositionCorrection(ctx); }
DECOMP_FUNC(000C01E0) { decomp::PhysConstraint_ApplyScaledImpulses(ctx); }
DECOMP_FUNC(000C02C0) { decomp::PhysContact_SolveNormalAndFriction(ctx); }
DECOMP_FUNC(000C0540) { decomp::PhysBody_MulInvInertia(ctx); }
DECOMP_FUNC(000C0640) { decomp::PhysBody_InvInertiaTimes(ctx); }
DECOMP_FUNC(000C0B90) { decomp::PhysBody_IntegrateVelocities(ctx); }
DECOMP_FUNC(000C13E0) { decomp::PhysBody_InitSolverState(ctx); }
DECOMP_FUNC(000C2A40) { decomp::PhysWorld_Destroy(ctx); }
DECOMP_FUNC(000C2BB0) { decomp::PhysContact_ComputeBiasAndBounce(ctx); }

// ---- a1 round 4 ----
// Agent 1, round 4: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// PhysRagdoll_RemoveBody (000B34A0): a ragdoll body (index ebp) taken out: every entry naming it in the ragdoll's three lists (+0x58, +0x88, +0xE8) cleared, then the body freed
void PhysRagdoll_RemoveBody(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B34A0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 000B34A1 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 000B34A5 push esi
    c.esi = c.ecx;  // 000B34A6 mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 000B34A8 mov eax, [esi+0x28]
    Push(c, c.edi);  // 000B34AB push edi
    c.edi = R32(c.eax + c.ebp * 4);  // 000B34AC mov edi, [eax+ebp*4]
    if (c.edi == 0) goto loc_000B359B;  // 000B34B1 jz 0x000B359B
    c.eax = R32(c.esi + 0x58u);  // 000B34B7 mov eax, [esi+0x58]
    c.ecx = R32(c.esi + 0x5Cu);  // 000B34BA mov ecx, [esi+0x5C]
    c.edx = c.eax;  // 000B34BD mov edx, eax
    c.edx = c.edx + c.ecx * 4;  // 000B34BF lea edx, [edx+ecx*4]
    ua = c.edx; ub = c.eax;
    Push(c, c.ebx);  // 000B34C4 push ebx
    if (ua == ub) goto loc_000B34E3;  // 000B34C5 jz 0x000B34E3
loc_000B34C7:
    c.ecx = R32(c.eax);  // 000B34C7 mov ecx, [eax]
    if (c.ecx == 0) goto loc_000B34DC;  // 000B34CB jz 0x000B34DC
    if (R32(c.ecx) != c.edi) {  // 000B34CF jz 0x000B34D6
        if (R32(c.ecx + 0x4u) != c.edi) goto loc_000B34DC;  // 000B34D4 jnz 0x000B34DC
    }
    W32(c.eax, 0x0u);  // 000B34D6 mov dword ptr [eax], 0x00
loc_000B34DC:
    c.eax = c.eax + 0x4u;  // 000B34DC add eax, 0x04
    if (c.eax != c.edx) goto loc_000B34C7;  // 000B34E1 jnz 0x000B34C7
loc_000B34E3:
    c.eax = R32(c.esi + 0x88u);  // 000B34E3 mov eax, [esi+0x88]
    c.ecx = R32(c.esi + 0x8Cu);  // 000B34E9 mov ecx, [esi+0x8C]
    c.edx = c.eax;  // 000B34EF mov edx, eax
    c.edx = c.edx + c.ecx * 4;  // 000B34F1 lea edx, [edx+ecx*4]
    if (c.edx == c.eax) goto loc_000B3514;  // 000B34F6 jz 0x000B3514
loc_000B34F8:
    c.ecx = R32(c.eax);  // 000B34F8 mov ecx, [eax]
    if (c.ecx == 0) goto loc_000B350D;  // 000B34FC jz 0x000B350D
    if (R32(c.ecx) != c.edi) {  // 000B3500 jz 0x000B3507
        if (R32(c.ecx + 0x4u) != c.edi) goto loc_000B350D;  // 000B3505 jnz 0x000B350D
    }
    W32(c.eax, 0x0u);  // 000B3507 mov dword ptr [eax], 0x00
loc_000B350D:
    c.eax = c.eax + 0x4u;  // 000B350D add eax, 0x04
    if (c.eax != c.edx) goto loc_000B34F8;  // 000B3512 jnz 0x000B34F8
loc_000B3514:
    c.eax = R32(c.esi + 0xE8u);  // 000B3514 mov eax, [esi+0xE8]
    c.ecx = R32(c.esi + 0xECu);  // 000B351A mov ecx, [esi+0xEC]
    c.edx = c.eax;  // 000B3520 mov edx, eax
    c.edx = c.edx + c.ecx * 4;  // 000B3522 lea edx, [edx+ecx*4]
    if (c.edx == c.eax) goto loc_000B354C;  // 000B3527 jz 0x000B354C
    c.esp = c.esp;  // 000B3529 lea esp, [esp]
loc_000B3530:
    c.ecx = R32(c.eax);  // 000B3530 mov ecx, [eax]
    if (c.ecx == 0) goto loc_000B3545;  // 000B3534 jz 0x000B3545
    if (R32(c.ecx) != c.edi) {  // 000B3538 jz 0x000B353F
        if (R32(c.ecx + 0x4u) != c.edi) goto loc_000B3545;  // 000B353D jnz 0x000B3545
    }
    W32(c.eax, 0x0u);  // 000B353F mov dword ptr [eax], 0x00
loc_000B3545:
    c.eax = c.eax + 0x4u;  // 000B3545 add eax, 0x04
    if (c.eax != c.edx) goto loc_000B3530;  // 000B354A jnz 0x000B3530
loc_000B354C:
    c.eax = R32(c.esi + 0x464u);  // 000B354C mov eax, [esi+0x464]
    c.ebx = 0u;  // 000B3552 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_000B3581;  // 000B3556 jle 0x000B3581
    c.edi = c.esi + 0x410u;  // 000B3558 lea edi, [esi+0x410]
    c.edi = c.edi;  // 000B355E mov edi, edi
loc_000B3560:
    c.eax = R32(c.edi);  // 000B3560 mov eax, [edi]
    if (R32(c.eax + 0x44u) == c.ebp) {  // 000B3565 jnz 0x000B3575
        Push(c, c.eax);  // 000B3567 push eax
        c.ecx = c.esi + 0xF0u;  // 000B3568 lea ecx, [esi+0xF0]
        CallAt(c, 0x000B3EF0, 0x000B3573);  // 000B356E call 0x000B3EF0
        goto loc_000B3579;  // 000B3573 jmp 0x000B3579
    }
    c.ebx = c.ebx + 1u;  // 000B3575 inc ebx
    c.edi = c.edi + 0x4u;  // 000B3576 add edi, 0x04
loc_000B3579:
    if (int32_t(c.ebx) < int32_t(R32(c.esi + 0x464u))) goto loc_000B3560;  // 000B357F jl 0x000B3560
loc_000B3581:
    c.eax = R32(c.esi + 0x28u);  // 000B3581 mov eax, [esi+0x28]
    c.ecx = R32(c.eax + c.ebp * 4);  // 000B3584 mov ecx, [eax+ebp*4]
    Push(c, c.ecx);  // 000B3587 push ecx
    CallAt(c, 0x000B56E0, 0x000B358D);  // 000B3588 call 0x000B56E0
    c.edx = R32(c.esi + 0x28u);  // 000B358D mov edx, [esi+0x28]
    c.esp = c.esp + 0x4u;  // 000B3590 add esp, 0x04
    W32(c.edx + c.ebp * 4, 0x0u);  // 000B3593 mov dword ptr [edx+ebp*4], 0x00
    c.ebx = Pop(c);  // 000B359A pop ebx
loc_000B359B:
    c.edi = Pop(c);  // 000B359B pop edi
    c.esi = Pop(c);  // 000B359C pop esi
    c.ebp = Pop(c);  // 000B359D pop ebp
    return Ret(c, 0x4);  // 000B359E ret 0x04
}

// PhysRagdoll_UpdateRestState (000B3730): a ragdoll's rest state from its bodies (+0x28, count +0x2C): the largest and the average motion energy (+0x168) kept at +0x480/+0x484 and the bodies at rest counted at +0x47C
void PhysRagdoll_UpdateRestState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.edx = R32(c.ecx + 0x2Cu);  // 000B3730 mov edx, [ecx+0x2C]
    Push(c, c.ebp);  // 000B3733 push ebp
    Push(c, c.esi);  // 000B3734 push esi
    Push(c, c.edi);  // 000B3735 push edi
    c.edi = R32(c.ecx + 0x28u);  // 000B3736 mov edi, [ecx+0x28]
    c.eax = c.edi;  // 000B3739 mov eax, edi
    c.edx = c.edi + c.edx * 4;  // 000B373B lea edx, [edi+edx*4]
    c.ebp = 0u;  // 000B373E xor ebp, ebp
    if (c.edx == c.eax) goto loc_000B3751;  // 000B3742 jz 0x000B3751
loc_000B3744:
    if (R32(c.eax) != 0x0u) {  // 000B3747 jz 0x000B374A
        c.ebp = c.ebp + 1u;  // 000B3749 inc ebp
    }
    c.eax = c.eax + 0x4u;  // 000B374A add eax, 0x04
    if (c.eax != c.edx) goto loc_000B3744;  // 000B374F jnz 0x000B3744
loc_000B3751:
    c.xmm[2] = X86Xmm{};  // 000B3751 xorps xmm2, xmm2
    LoadSS(c, 0, R32(0x83EB20u));  // 000B3754 movss xmm0, dword ptr [0x0083EB20]
    c.esi = c.edi;  // 000B375C mov esi, edi
    ua = c.edx; ub = c.esi;
    W32(c.ecx + 0x480u, c.xmm[2].u[0]);  // 000B3760 movss [ecx+0x480], xmm2
    W32(c.ecx + 0x484u, c.xmm[2].u[0]);  // 000B3768 movss [ecx+0x484], xmm2
    if (ua == ub) goto loc_000B37BA;  // 000B3770 jz 0x000B37BA
loc_000B3772:
    c.eax = R32(c.esi);  // 000B3772 mov eax, [esi]
    if (c.eax != 0) {  // 000B3776 jz 0x000B37B3
        LoadSS(c, 1, R32(c.eax + 0x168u));  // 000B3778 movss xmm1, dword ptr [eax+0x168]
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx + 0x480u);  // 000B3780 addss xmm1, [ecx+0x480]
        W32(c.ecx + 0x480u, c.xmm[1].u[0]);  // 000B3788 movss [ecx+0x480], xmm1
        ua = R32(c.eax + 0x15Cu); ub = 0x0u;
        c.xmm[1] = c.xmm[0];  // 000B3797 movaps xmm1, xmm0
        if (int32_t(ua) <= int32_t(ub)) {  // 000B379A jnle 0x000B379F
            c.xmm[1] = c.xmm[2];  // 000B379C movaps xmm1, xmm2
        }
        LoadSS(c, 3, R32(c.ecx + 0x484u));  // 000B379F movss xmm3, dword ptr [ecx+0x484]
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 000B37A7 addss xmm3, xmm1
        W32(c.ecx + 0x484u, c.xmm[3].u[0]);  // 000B37AB movss [ecx+0x484], xmm3
    }
    c.esi = c.esi + 0x4u;  // 000B37B3 add esi, 0x04
    if (c.esi != c.edx) goto loc_000B3772;  // 000B37B8 jnz 0x000B3772
loc_000B37BA:
    LoadSS(c, 3, R32(c.ecx + 0x480u));  // 000B37BA movss xmm3, dword ptr [ecx+0x480]
    c.xmm[1].f[0] = float(int32_t(c.ebp));  // 000B37C2 cvtsi2ss xmm1, ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000B37C6 divss xmm0, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 000B37CA mulss xmm3, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x484u);  // 000B37CE mulss xmm0, [ecx+0x484]
    c.eax = c.edi;  // 000B37D6 mov eax, edi
    ua = c.edx; ub = c.eax;
    W32(c.ecx + 0x480u, c.xmm[3].u[0]);  // 000B37DA movss [ecx+0x480], xmm3
    W32(c.ecx + 0x484u, c.xmm[0].u[0]);  // 000B37E2 movss [ecx+0x484], xmm0
    W32(c.ecx + 0x47Cu, 0x0u);  // 000B37EA mov dword ptr [ecx+0x47C], 0x00
    if (ua == ub) goto loc_000B3812;  // 000B37F4 jz 0x000B3812
loc_000B37F6:
    c.esi = R32(c.eax);  // 000B37F6 mov esi, [eax]
    if (c.esi == 0) goto loc_000B380B;  // 000B37FA jz 0x000B380B
    if ((uint32_t(R8(c.esi + 0x144u)) & 0x4u) == 0) goto loc_000B380B;  // 000B3803 jz 0x000B380B
    W32(c.ecx + 0x47Cu, R32(c.ecx + 0x47Cu) + 1u);  // 000B3805 inc [ecx+0x47C]
loc_000B380B:
    c.eax = c.eax + 0x4u;  // 000B380B add eax, 0x04
    if (c.eax != c.edx) goto loc_000B37F6;  // 000B3810 jnz 0x000B37F6
loc_000B3812:
    c.eax = R32(c.ecx + 0x47Cu);  // 000B3812 mov eax, [ecx+0x47C]
    c.edi = Pop(c);  // 000B3818 pop edi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 000B3819 cvtsi2ss xmm0, eax
    c.xmm[3] = c.xmm[0];  // 000B381D movaps xmm3, xmm0
    c.esi = Pop(c);  // 000B3820 pop esi
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[1].f[0];  // 000B3821 divss xmm3, xmm1
    ua = c.eax; ub = c.ebp;
    W32(c.ecx + 0x488u, c.xmm[3].u[0]);  // 000B3827 movss [ecx+0x488], xmm3
    SetLow8(c.edx, 0x1u);  // 000B382F mov dl, 0x01
    c.ebp = Pop(c);  // 000B3831 pop ebp
    if (ua == ub) {  // 000B3832 jnz 0x000B383C
        W8(c.ecx + 0x478u, uint8_t((c.edx & 0xFF)));  // 000B3834 mov byte ptr [ecx+0x478], dl
        goto loc_000B3843;  // 000B383A jmp 0x000B3843
    }
    W8(c.ecx + 0x478u, uint8_t(0x0u));  // 000B383C mov byte ptr [ecx+0x478], 0x00
loc_000B3843:
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EBC0u);  // 000B3843 mulss xmm1, [0x0083EBC0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000B384E jbe 0x000B3862
        W32(c.ecx + 0x474u, c.xmm[2].u[0]);  // 000B3850 movss [ecx+0x474], xmm2
        W8(c.ecx + 0x470u, uint8_t(0x0u));  // 000B3858 mov byte ptr [ecx+0x470], 0x00
        return Ret(c, 0x4);  // 000B385F ret 0x04
    }
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x470u)));  // 000B3862 mov al, byte ptr [ecx+0x470]
    if ((c.eax & 0xFF) != 0) goto loc_000B389B;  // 000B386A jnz 0x000B389B
    LoadSS(c, 0, R32(c.ecx + 0x474u));  // 000B386C movss xmm0, dword ptr [ecx+0x474]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x4u);  // 000B3874 addss xmm0, [esp+0x04]
    fa = c.xmm[0].f[0]; fb = F(0x7CD0A0u);
    W32(c.ecx + 0x474u, c.xmm[0].u[0]);  // 000B3881 movss [ecx+0x474], xmm0
    if (!(fa >= fb)) {  // 000B3889 jnb 0x000B3895
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x478u)));  // 000B388B mov al, byte ptr [ecx+0x478]
        if ((c.eax & 0xFF) == 0) goto loc_000B389B;  // 000B3893 jz 0x000B389B
    }
    W8(c.ecx + 0x470u, uint8_t((c.edx & 0xFF)));  // 000B3895 mov byte ptr [ecx+0x470], dl
loc_000B389B:
    return Ret(c, 0x4);  // 000B389B ret 0x04
}

// PhysRagdoll_AttachBodyAtPoint (000B3DC0): a ragdoll body (index ecx) tied to a world point: the point brought into the body's frame and a constraint made between them
void PhysRagdoll_AttachBodyAtPoint(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000B3DC0 push ebp
    c.ebp = c.esp;  // 000B3DC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B3DC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000B3DC6 sub esp, 0x54
    Push(c, c.ebx);  // 000B3DC9 push ebx
    c.ebx = c.ecx;  // 000B3DCA mov ebx, ecx
    c.eax = R32(c.ebx + 0x28u);  // 000B3DCC mov eax, [ebx+0x28]
    c.ecx = R32(c.ebp + 0xCu);  // 000B3DCF mov ecx, [ebp+0x0C]
    c.eax = R32(c.eax + c.ecx * 4);  // 000B3DD2 mov eax, [eax+ecx*4]
    ua = c.eax;
    Push(c, c.esi);  // 000B3DD7 push esi
    Push(c, c.edi);  // 000B3DD8 push edi
    if (ua != 0) {  // 000B3DD9 jz 0x000B3EE7
        c.edx = R32(c.ebp + 0x10u);  // 000B3DDF mov edx, [ebp+0x10]
        { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B3DE2 movups xmm1, [edx]
        c.edx = R32(c.ebp + 0x8u);  // 000B3DE5 mov edx, [ebp+0x08]
        c.esi = c.edx;  // 000B3DE8 mov esi, edx
        c.ecx = 0xCu;  // 000B3DEA mov ecx, 0x0C
        c.edi = c.esp + 0x30u;  // 000B3DEF lea edi, [esp+0x30]
        x86_rep_movs(c, kernel::g_base, 4);  // 000B3DF3 rep movsd
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000B3DF5 movaps xmm6, [esp+0x40]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B3DFA movaps xmm3, [esp+0x30]
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B3DFF movaps xmm5, [esp+0x50]
        c.xmm[0] = c.xmm[3];  // 000B3E04 movaps xmm0, xmm3
        { X86Xmm a = c.xmm[0], b = c.xmm[6]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000B3E07 shufps xmm0, xmm6, 0x44
        { X86Xmm a = c.xmm[3], b = c.xmm[6]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000B3E0B shufps xmm3, xmm6, 0xEE
        { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000B3E0F shufps xmm3, xmm5, 0xA8
        c.xmm[2] = c.xmm[0];  // 000B3E13 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000B3E16 shufps xmm0, xmm5, 0x5D
        { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000B3E1A shufps xmm2, xmm5, 0x08
        { uint32_t ea = (uint32_t)(c.edx + 0x30u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B3E1E movaps xmm5, [edx+0x30]
        c.xmm[4] = c.xmm[0];  // 000B3E22 movaps xmm4, xmm0
        c.xmm[0] = c.xmm[1];  // 000B3E25 movaps xmm0, xmm1
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B3E28 subps xmm0, xmm5
        c.xmm[5] = c.xmm[0];  // 000B3E2B movaps xmm5, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 000B3E2E shufps xmm5, xmm0, 0xAA
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B3E32 mulps xmm3, xmm5
        c.xmm[5] = c.xmm[0];  // 000B3E35 movaps xmm5, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000B3E38 shufps xmm5, xmm0, 0x55
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000B3E3C mulps xmm4, xmm5
        c.xmm[5] = c.xmm[0];  // 000B3E3F movaps xmm5, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 000B3E42 shufps xmm5, xmm0, 0x00
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B3E46 mulps xmm2, xmm5
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000B3E49 addps xmm2, xmm4
        c.xmm[4] = c.xmm[2];  // 000B3E4C movaps xmm4, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 000B3E4F addps xmm4, xmm3
        c.esi = c.eax;  // 000B3E52 mov esi, eax
        c.ecx = 0xCu;  // 000B3E54 mov ecx, 0x0C
        c.edi = c.esp + 0x30u;  // 000B3E59 lea edi, [esp+0x30]
        x86_rep_movs(c, kernel::g_base, 4);  // 000B3E5D rep movsd
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000B3E5F movaps xmm6, [esp+0x40]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B3E64 movaps xmm3, [esp+0x30]
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B3E69 movaps xmm5, [esp+0x50]
        c.xmm[0] = c.xmm[3];  // 000B3E6E movaps xmm0, xmm3
        { X86Xmm a = c.xmm[0], b = c.xmm[6]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000B3E71 shufps xmm0, xmm6, 0x44
        { X86Xmm a = c.xmm[3], b = c.xmm[6]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000B3E75 shufps xmm3, xmm6, 0xEE
        c.xmm[2] = c.xmm[0];  // 000B3E79 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000B3E7C shufps xmm2, xmm5, 0x08
        { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000B3E80 shufps xmm0, xmm5, 0x5D
        { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000B3E84 shufps xmm3, xmm5, 0xA8
        { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B3E88 movaps xmm5, [eax+0x30]
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000B3E8C subps xmm1, xmm5
        LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 000B3E8F movss xmm5, dword ptr [esp+0x1C]
        c.xmm[6] = c.xmm[1];  // 000B3E95 movaps xmm6, xmm1
        { X86Xmm a = c.xmm[6], b = c.xmm[1]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 000B3E98 shufps xmm6, xmm1, 0xAA
        { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B3E9C mulps xmm3, xmm6
        c.xmm[6] = c.xmm[1];  // 000B3E9F movaps xmm6, xmm1
        { X86Xmm a = c.xmm[6], b = c.xmm[1]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 000B3EA2 shufps xmm6, xmm1, 0x55
        { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B3EA6 mulps xmm0, xmm6
        c.xmm[6] = c.xmm[1];  // 000B3EA9 movaps xmm6, xmm1
        { X86Xmm a = c.xmm[6], b = c.xmm[1]; c.xmm[6].u[0] = a.u[0]; c.xmm[6].u[1] = a.u[0]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[0]; }  // 000B3EAC shufps xmm6, xmm1, 0x00
        { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B3EB0 mulps xmm2, xmm6
        c.eax = c.esp + 0x10u;  // 000B3EB3 lea eax, [esp+0x10]
        Push(c, c.eax);  // 000B3EB7 push eax
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000B3EB8 addps xmm2, xmm0
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 000B3EBB movss xmm0, dword ptr [esp+0x30]
        c.ecx = c.esp + 0x24u;  // 000B3EC1 lea ecx, [esp+0x24]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000B3EC5 addps xmm2, xmm3
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000B3EC8 movups [eax], xmm2
        c.eax = R32(c.ebp + 0xCu);  // 000B3ECB mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 000B3ECE push ecx
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 000B3ECF movups [ecx], xmm4
        Push(c, c.eax);  // 000B3ED2 push eax
        Push(c, c.edx);  // 000B3ED3 push edx
        c.ecx = c.ebx;  // 000B3ED4 mov ecx, ebx
        W32(c.esp + 0x2Cu, c.xmm[5].u[0]);  // 000B3ED6 movss [esp+0x2C], xmm5
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000B3EDC movss [esp+0x3C], xmm0
        CallAt(c, 0x000B35B0, 0x000B3EE7);  // 000B3EE2 call 0x000B35B0
    }
    c.edi = Pop(c);  // 000B3EE7 pop edi
    c.esi = Pop(c);  // 000B3EE8 pop esi
    c.ebx = Pop(c);  // 000B3EE9 pop ebx
    c.esp = c.ebp;  // 000B3EEA mov esp, ebp
    c.ebp = Pop(c);  // 000B3EEC pop ebp
    return Ret(c, 0xC);  // 000B3EED ret 0x0C
}

// PhysJoint_ComputeVelocityError (000B6780): a joint's anchor points and axes turned into world space (PhysBody_RotateVector, PhysBody_OffsetPoint) and the velocity error between its two bodies along them, when the joint is active
void PhysJoint_ComputeVelocityError(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B6780 push ebp
    c.ebp = c.esp;  // 000B6781 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B6783 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x58u;  // 000B6786 sub esp, 0x58
    Push(c, c.esi);  // 000B6789 push esi
    c.esi = c.ecx;  // 000B678A mov esi, ecx
    ua = uint32_t(R8(c.esi + 0xA4u)); ub = 0x1u;
    Push(c, c.edi);  // 000B6793 push edi
    if ((ua & ub) != 0) {  // 000B6794 jz 0x000B688D
        c.ecx = R32(c.esi);  // 000B679A mov ecx, [esi]
        c.eax = c.esi + 0x40u;  // 000B679C lea eax, [esi+0x40]
        Push(c, c.eax);  // 000B679F push eax
        Push(c, c.ecx);  // 000B67A0 push ecx
        c.edx = c.esp + 0x28u;  // 000B67A1 lea edx, [esp+0x28]
        Push(c, c.edx);  // 000B67A5 push edx
        CallAt(c, 0x000B73D0, 0x000B67AB);  // 000B67A6 call 0x000B73D0
        c.ecx = R32(c.esi);  // 000B67AB mov ecx, [esi]
        LoadSS(c, 0, R32(c.esi + 0x60u));  // 000B67AD movss xmm0, dword ptr [esi+0x60]
        c.eax = c.esi + 0x30u;  // 000B67B2 lea eax, [esi+0x30]
        Push(c, c.eax);  // 000B67B5 push eax
        Push(c, c.ecx);  // 000B67B6 push ecx
        c.edx = c.esp + 0x54u;  // 000B67B7 lea edx, [esp+0x54]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000B67BB shufps xmm0, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x34u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B67BF mulps xmm0, [esp+0x34]
        Push(c, c.edx);  // 000B67C4 push edx
        { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B67C5 movaps [esp+0x48], xmm0
        CallAt(c, 0x000B73D0, 0x000B67CF);  // 000B67CA call 0x000B73D0
        c.ecx = R32(c.eax);  // 000B67CF mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000B67D1 mov edx, [eax+0x04]
        W32(c.esp + 0x28u, c.ecx);  // 000B67D4 mov [esp+0x28], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000B67D8 mov ecx, [eax+0x08]
        W32(c.esp + 0x2Cu, c.edx);  // 000B67DB mov [esp+0x2C], edx
        c.edx = R32(c.eax + 0xCu);  // 000B67DF mov edx, [eax+0x0C]
        W32(c.esp + 0x30u, c.ecx);  // 000B67E2 mov [esp+0x30], ecx
        c.ecx = R32(c.esi + 0x4u);  // 000B67E6 mov ecx, [esi+0x04]
        c.eax = c.esi + 0x10u;  // 000B67E9 lea eax, [esi+0x10]
        W32(c.esp + 0x34u, c.edx);  // 000B67EC mov [esp+0x34], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x28u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B67F0 movaps xmm0, [esp+0x28]
        { uint32_t ea = (uint32_t)(c.esp + 0x48u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B67F5 addps xmm0, [esp+0x48]
        Push(c, c.eax);  // 000B67FA push eax
        Push(c, c.ecx);  // 000B67FB push ecx
        c.edx = c.esp + 0x50u;  // 000B67FC lea edx, [esp+0x50]
        Push(c, c.edx);  // 000B6800 push edx
        { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B6801 movaps [esp+0x34], xmm0
        CallAt(c, 0x000B73D0, 0x000B680B);  // 000B6806 call 0x000B73D0
        c.ecx = R32(c.esi + 0x4u);  // 000B680B mov ecx, [esi+0x04]
        c.eax = c.esp + 0x54u;  // 000B680E lea eax, [esp+0x54]
        Push(c, c.eax);  // 000B6812 push eax
        Push(c, c.ecx);  // 000B6813 push ecx
        c.edx = c.esp + 0x6Cu;  // 000B6814 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 000B6818 push edx
        CallAt(c, 0x000B7260, 0x000B681E);  // 000B6819 call 0x000B7260
        c.ecx = R32(c.esi);  // 000B681E mov ecx, [esi]
        c.edi = c.eax;  // 000B6820 mov edi, eax
        c.eax = c.esp + 0x40u;  // 000B6822 lea eax, [esp+0x40]
        Push(c, c.eax);  // 000B6826 push eax
        Push(c, c.ecx);  // 000B6827 push ecx
        c.edx = c.esp + 0x88u;  // 000B6828 lea edx, [esp+0x88]
        Push(c, c.edx);  // 000B682F push edx
        CallAt(c, 0x000B7260, 0x000B6835);  // 000B6830 call 0x000B7260
        { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B6835 movaps xmm1, [edi]
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B6838 movaps xmm0, [eax]
        c.eax = R32(c.esi + 0xA4u);  // 000B683B mov eax, [esi+0xA4]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B6841 subps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B6844 mulps xmm0, [esp+0x5C]
        c.xmm[1] = c.xmm[0];  // 000B6849 movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 000B684C movaps xmm2, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B684F shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B6853 shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B6857 addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B685B addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B685F movaps [esp+0x6C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 000B6864 movss xmm0, dword ptr [esp+0x6C]
        c.esp = c.esp + 0x3Cu;  // 000B686A add esp, 0x3C
        if (c.xmm[0].f[0] >= F(c.esi + 0x74u)) {  // 000B6871 jb 0x000B6884
            c.eax = c.eax | 0x2u;  // 000B6873 or eax, 0x02
            W32(c.esi + 0xA4u, c.eax);  // 000B6876 mov [esi+0xA4], eax
            c.edi = Pop(c);  // 000B687C pop edi
            c.esi = Pop(c);  // 000B687D pop esi
            c.esp = c.ebp;  // 000B687E mov esp, ebp
            c.ebp = Pop(c);  // 000B6880 pop ebp
            return Ret(c, 0x4);  // 000B6881 ret 0x04
        }
        c.eax = c.eax & 0xFFFFFFFDu;  // 000B6884 and eax, 0xFFFFFFFD
        W32(c.esi + 0xA4u, c.eax);  // 000B6887 mov [esi+0xA4], eax
    }
    c.edi = Pop(c);  // 000B688D pop edi
    c.esi = Pop(c);  // 000B688E pop esi
    c.esp = c.ebp;  // 000B688F mov esp, ebp
    c.ebp = Pop(c);  // 000B6891 pop ebp
    return Ret(c, 0x4);  // 000B6892 ret 0x04
}

// PhysJoint_ComputeAnchorError (000B7020): a joint's anchor and axis points brought into world space for both bodies (0x2AC30, PhysBody_OffsetByPosition) and the positional error between them, when the joint is active (+0xA4)
void PhysJoint_ComputeAnchorError(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B7020 push ebp
    c.ebp = c.esp;  // 000B7021 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B7023 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000B7026 sub esp, 0x54
    Push(c, c.ebx);  // 000B7029 push ebx
    Push(c, c.esi);  // 000B702A push esi
    c.esi = c.ecx;  // 000B702B mov esi, ecx
    c.eax = R32(c.esi + 0xA4u);  // 000B702D mov eax, [esi+0xA4]
    ua = (c.eax & 0xFF); ub = 0x1u;
    Push(c, c.edi);  // 000B7035 push edi
    W32(c.esp + 0xCu, c.eax);  // 000B7036 mov [esp+0x0C], eax
    if ((ua & ub) != 0) {  // 000B703A jz 0x000B7117
        c.edi = R32(c.esi);  // 000B7040 mov edi, [esi]
        c.eax = c.esi + 0x40u;  // 000B7042 lea eax, [esi+0x40]
        Push(c, c.eax);  // 000B7045 push eax
        c.ecx = c.esp + 0x24u;  // 000B7046 lea ecx, [esp+0x24]
        Push(c, c.edi);  // 000B704A push edi
        Push(c, c.ecx);  // 000B704B push ecx
        CallAt(c, 0x0002AC30, 0x000B7051);  // 000B704C call 0x0002AC30
        LoadSS(c, 0, R32(c.esi + 0x60u));  // 000B7051 movss xmm0, dword ptr [esi+0x60]
        c.edx = c.esi + 0x30u;  // 000B7056 lea edx, [esi+0x30]
        Push(c, c.edx);  // 000B7059 push edx
        c.eax = c.esp + 0x50u;  // 000B705A lea eax, [esp+0x50]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000B705E shufps xmm0, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B7062 mulps xmm0, [esp+0x30]
        Push(c, c.edi);  // 000B7067 push edi
        Push(c, c.eax);  // 000B7068 push eax
        { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B7069 movaps [esp+0x48], xmm0
        CallAt(c, 0x0002AC30, 0x000B7073);  // 000B706E call 0x0002AC30
        c.ecx = R32(c.eax);  // 000B7073 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000B7075 mov edx, [eax+0x04]
        c.ebx = R32(c.esi + 0x4u);  // 000B7078 mov ebx, [esi+0x04]
        W32(c.esp + 0x28u, c.ecx);  // 000B707B mov [esp+0x28], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000B707F mov ecx, [eax+0x08]
        W32(c.esp + 0x2Cu, c.edx);  // 000B7082 mov [esp+0x2C], edx
        c.edx = R32(c.eax + 0xCu);  // 000B7086 mov edx, [eax+0x0C]
        c.eax = c.esi + 0x10u;  // 000B7089 lea eax, [esi+0x10]
        W32(c.esp + 0x30u, c.ecx);  // 000B708C mov [esp+0x30], ecx
        Push(c, c.eax);  // 000B7090 push eax
        W32(c.esp + 0x38u, c.edx);  // 000B7091 mov [esp+0x38], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B7095 movaps xmm0, [esp+0x2C]
        { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B709A addps xmm0, [esp+0x4C]
        c.ecx = c.esp + 0x4Cu;  // 000B709F lea ecx, [esp+0x4C]
        Push(c, c.ebx);  // 000B70A3 push ebx
        Push(c, c.ecx);  // 000B70A4 push ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B70A5 movaps [esp+0x34], xmm0
        CallAt(c, 0x0002AC30, 0x000B70AF);  // 000B70AA call 0x0002AC30
        c.edx = c.esp + 0x54u;  // 000B70AF lea edx, [esp+0x54]
        Push(c, c.edx);  // 000B70B3 push edx
        c.eax = c.esp + 0x68u;  // 000B70B4 lea eax, [esp+0x68]
        Push(c, c.ebx);  // 000B70B8 push ebx
        Push(c, c.eax);  // 000B70B9 push eax
        CallAt(c, 0x000B71D0, 0x000B70BF);  // 000B70BA call 0x000B71D0
        c.ecx = c.esp + 0x40u;  // 000B70BF lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 000B70C3 push ecx
        c.edx = c.esp + 0x84u;  // 000B70C4 lea edx, [esp+0x84]
        Push(c, c.edi);  // 000B70CB push edi
        Push(c, c.edx);  // 000B70CC push edx
        c.ebx = c.eax;  // 000B70CD mov ebx, eax
        CallAt(c, 0x000B71D0, 0x000B70D4);  // 000B70CF call 0x000B71D0
        { uint32_t ea = (uint32_t)(c.ebx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B70D4 movaps xmm1, [ebx]
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B70D7 movaps xmm0, [eax]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B70DA subps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B70DD mulps xmm0, [esp+0x5C]
        c.xmm[1] = c.xmm[0];  // 000B70E2 movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 000B70E5 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B70E8 shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B70EC shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B70F0 addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B70F4 addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B70F8 movaps [esp+0x6C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 000B70FD movss xmm0, dword ptr [esp+0x6C]
        c.esp = c.esp + 0x3Cu;  // 000B7103 add esp, 0x3C
        if (c.xmm[0].f[0] > F(c.esi + 0x74u)) {  // 000B710A jbe 0x000B7111
            LoadSS(c, 0, R32(c.esi + 0x74u));  // 000B710C movss xmm0, dword ptr [esi+0x74]
        }
        c.eax = R32(c.esp + 0xCu);  // 000B7111 mov eax, [esp+0x0C]
        goto loc_000B711A;  // 000B7115 jmp 0x000B711A
    }
    c.xmm[0] = X86Xmm{};  // 000B7117 xorps xmm0, xmm0
loc_000B711A:
    c.ecx = R32(c.esi + 0xC8u);  // 000B711A mov ecx, [esi+0xC8]
    ua = c.ecx;
    W32(c.esi + 0x98u, c.xmm[0].u[0]);  // 000B7122 movss [esi+0x98], xmm0
    if (ua != 0) {  // 000B712A jz 0x000B713A
        c.ecx = R32(c.esi + 0xB4u);  // 000B712C mov ecx, [esi+0xB4]
        W32(c.esi + 0x9Cu, c.ecx);  // 000B7132 mov [esi+0x9C], ecx
        goto loc_000B7145;  // 000B7138 jmp 0x000B7145
    }
    c.xmm[0] = X86Xmm{};  // 000B713A xorps xmm0, xmm0
    W32(c.esi + 0x9Cu, c.xmm[0].u[0]);  // 000B713D movss [esi+0x9C], xmm0
loc_000B7145:
    c.edx = R32(c.esi + 0xCCu);  // 000B7145 mov edx, [esi+0xCC]
    if (c.edx == 0) goto loc_000B719B;  // 000B714D jz 0x000B719B
    c.ecx = R32(c.esi + 0xD0u);  // 000B714F mov ecx, [esi+0xD0]
    if (c.ecx != 0) {  // 000B7157 jz 0x000B7189
        if ((uint32_t(R8(c.ecx + 0x8Cu)) & 0x4u) != 0) {  // 000B7160 jz 0x000B716B
            c.eax = c.eax | 0x4u;  // 000B7162 or eax, 0x04
            W32(c.esi + 0xA4u, c.eax);  // 000B7165 mov [esi+0xA4], eax
        }
        CallAt(c, 0x000BCB40, 0x000B7170);  // 000B716B call 0x000BCB40
        x87_push(c, double(F(c.esi + 0x90u)));  // 000B7170 fld [esi+0x90]
        { uint32_t ea = (uint32_t)(c.esi + 0x60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000B7176 fdiv [esi+0x60]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d * s)); x87_pop(c); }  // 000B7179 fmulp st1, st0
        { uint32_t ea = (uint32_t)(c.esi + 0x8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000B717B fadd [esi+0x8C]
        FstpF(c, c.esi + 0x8Cu);  // 000B7181 fstp [esi+0x8C]
        goto loc_000B719B;  // 000B7187 jmp 0x000B719B
    }
    if ((uint32_t(R8(c.edx + 0x8Cu)) & 0x2u) == 0) goto loc_000B719B;  // 000B7190 jz 0x000B719B
    c.eax = c.eax | 0x4u;  // 000B7192 or eax, 0x04
    W32(c.esi + 0xA4u, c.eax);  // 000B7195 mov [esi+0xA4], eax
loc_000B719B:
    LoadSS(c, 0, R32(c.esi + 0x8Cu));  // 000B719B movss xmm0, dword ptr [esi+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0x8u);  // 000B71A3 mulss xmm0, [ebp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x94u);  // 000B71A8 addss xmm0, [esi+0x94]
    c.edi = Pop(c);  // 000B71B0 pop edi
    W32(c.esi + 0x94u, c.xmm[0].u[0]);  // 000B71B1 movss [esi+0x94], xmm0
    c.esi = Pop(c);  // 000B71B9 pop esi
    c.ebx = Pop(c);  // 000B71BA pop ebx
    c.esp = c.ebp;  // 000B71BB mov esp, ebp
    c.ebp = Pop(c);  // 000B71BD pop ebp
    return Ret(c, 0x4);  // 000B71BE ret 0x04
}

// PhysJoint_AddLimitContact (000B7810): when the joint is set, a contact added at its anchor (0x2AC30, PhysContacts_Add) with the negated axis, its bias from the argument (PhysContact_ComputeBias)
void PhysJoint_AddLimitContact(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B7810 push ebp
    c.ebp = c.esp;  // 000B7811 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B7813 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 000B7816 sub esp, 0x34
    Push(c, c.ebx);  // 000B7819 push ebx
    Push(c, c.esi);  // 000B781A push esi
    c.esi = c.ecx;  // 000B781B mov esi, ecx
    ua = uint32_t(R8(c.esi + 0x30u)); ub = 0x40u;
    Push(c, c.edi);  // 000B7821 push edi
    c.edi = R32(c.ebp + 0xCu);  // 000B7822 mov edi, [ebp+0x0C]
    if ((ua & ub) != 0) {  // 000B7825 jz 0x000B78D9
        c.ebx = R32(c.esi + 0x4u);  // 000B782B mov ebx, [esi+0x04]
        c.eax = c.esi + 0xF0u;  // 000B782E lea eax, [esi+0xF0]
        Push(c, c.eax);  // 000B7834 push eax
        c.ecx = c.esp + 0x14u;  // 000B7835 lea ecx, [esp+0x14]
        Push(c, c.ebx);  // 000B7839 push ebx
        Push(c, c.ecx);  // 000B783A push ecx
        CallAt(c, 0x0002AC30, 0x000B7840);  // 000B783B call 0x0002AC30
        c.eax = R32(c.esp + 0x20u);  // 000B7840 mov eax, [esp+0x20]
        c.edx = R32(c.esp + 0x1Cu);  // 000B7844 mov edx, [esp+0x1C]
        c.ecx = R32(c.esp + 0x24u);  // 000B7848 mov ecx, [esp+0x24]
        { uint32_t ea = (uint32_t)(0x7CD5F0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B784C movaps xmm1, [0x007CD5F0]
        W32(c.esp + 0x30u, c.eax);  // 000B7853 mov [esp+0x30], eax
        W32(c.esp + 0x2Cu, c.edx);  // 000B7857 mov [esp+0x2C], edx
        c.edx = R32(c.esp + 0x28u);  // 000B785B mov edx, [esp+0x28]
        W32(c.esp + 0x34u, c.ecx);  // 000B785F mov [esp+0x34], ecx
        W32(c.esp + 0x38u, c.edx);  // 000B7863 mov [esp+0x38], edx
        c.eax = c.edi;  // 000B7867 mov eax, edi
        c.ecx = R32(c.eax);  // 000B7869 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000B786B mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.ecx);  // 000B786E mov [esp+0x1C], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000B7872 mov ecx, [eax+0x08]
        c.esp = c.esp + 0xCu;  // 000B7875 add esp, 0x0C
        W32(c.esp + 0x14u, c.edx);  // 000B7878 mov [esp+0x14], edx
        c.edx = R32(c.eax + 0xCu);  // 000B787C mov edx, [eax+0x0C]
        c.eax = R32(c.ebp + 0x10u);  // 000B787F mov eax, [ebp+0x10]
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B7882 movaps xmm0, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 000B7885 mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 000B7889 mov [esp+0x1C], edx
        c.ecx = c.esi + 0x64u;  // 000B788D lea ecx, [esi+0x64]
        Push(c, c.ecx);  // 000B7890 push ecx
        c.edx = c.esp + 0x34u;  // 000B7891 lea edx, [esp+0x34]
        Push(c, c.edx);  // 000B7895 push edx
        c.edx = R32(c.esi);  // 000B7896 mov edx, [esi]
        c.eax = c.esp + 0x28u;  // 000B7898 lea eax, [esp+0x28]
        Push(c, c.eax);  // 000B789C push eax
        Push(c, c.ebx);  // 000B789D push ebx
        c.ecx = c.esp + 0x20u;  // 000B789E lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 000B78A2 push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 000B78A3 mov ecx, [ebp+0x08]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000B78A6 xorps xmm1, xmm0
        Push(c, c.edx);  // 000B78A9 push edx
        { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B78AA movaps [esp+0x48], xmm1
        CallAt(c, 0x0002AE40, 0x000B78B4);  // 000B78AF call 0x0002AE40
        LoadSS(c, 0, R32(0x83EB74u));  // 000B78B4 movss xmm0, dword ptr [0x0083EB74]
        c.ecx = R32(c.ebp + 0x14u);  // 000B78BC mov ecx, [ebp+0x14]
        Push(c, 0x40A00000u);  // 000B78BF push 0x40A00000
        W32(c.eax + 0x60u, c.xmm[0].u[0]);  // 000B78C4 movss [eax+0x60], xmm0
        c.xmm[0] = X86Xmm{};  // 000B78C9 xorps xmm0, xmm0
        Push(c, c.ecx);  // 000B78CC push ecx
        c.ecx = c.eax;  // 000B78CD mov ecx, eax
        W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000B78CF movss [eax+0x64], xmm0
        CallAt(c, 0x000B8810, 0x000B78D9);  // 000B78D4 call 0x000B8810
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x30u)));  // 000B78D9 mov al, byte ptr [esi+0x30]
    if (int8_t((c.eax & 0xFF)) < 0) {  // 000B78DE jns 0x000B797A
        c.ebx = R32(c.esi + 0x4u);  // 000B78E4 mov ebx, [esi+0x04]
        c.edx = c.esi + 0x100u;  // 000B78E7 lea edx, [esi+0x100]
        Push(c, c.edx);  // 000B78ED push edx
        c.eax = c.esp + 0x24u;  // 000B78EE lea eax, [esp+0x24]
        Push(c, c.ebx);  // 000B78F2 push ebx
        Push(c, c.eax);  // 000B78F3 push eax
        CallAt(c, 0x0002AC30, 0x000B78F9);  // 000B78F4 call 0x0002AC30
        c.ecx = R32(c.esp + 0x2Cu);  // 000B78F9 mov ecx, [esp+0x2C]
        c.eax = R32(c.esp + 0x34u);  // 000B78FD mov eax, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 000B7901 mov edx, [esp+0x30]
        W32(c.esp + 0x1Cu, c.ecx);  // 000B7905 mov [esp+0x1C], ecx
        c.ecx = R32(c.esp + 0x38u);  // 000B7909 mov ecx, [esp+0x38]
        W32(c.esp + 0x24u, c.eax);  // 000B790D mov [esp+0x24], eax
        c.eax = R32(c.edi + 0x4u);  // 000B7911 mov eax, [edi+0x04]
        c.esp = c.esp + 0xCu;  // 000B7914 add esp, 0x0C
        W32(c.esp + 0x14u, c.edx);  // 000B7917 mov [esp+0x14], edx
        c.edx = R32(c.edi);  // 000B791B mov edx, [edi]
        W32(c.esp + 0x1Cu, c.ecx);  // 000B791D mov [esp+0x1C], ecx
        c.ecx = R32(c.edi + 0x8u);  // 000B7921 mov ecx, [edi+0x08]
        W32(c.esp + 0x24u, c.eax);  // 000B7924 mov [esp+0x24], eax
        W32(c.esp + 0x20u, c.edx);  // 000B7928 mov [esp+0x20], edx
        c.edx = R32(c.edi + 0xCu);  // 000B792C mov edx, [edi+0x0C]
        W32(c.esp + 0x28u, c.ecx);  // 000B792F mov [esp+0x28], ecx
        c.ecx = R32(c.ebp + 0x10u);  // 000B7933 mov ecx, [ebp+0x10]
        c.eax = c.esi + 0x6Cu;  // 000B7936 lea eax, [esi+0x6C]
        Push(c, c.eax);  // 000B7939 push eax
        Push(c, c.ecx);  // 000B793A push ecx
        c.ecx = R32(c.esi);  // 000B793B mov ecx, [esi]
        W32(c.esp + 0x34u, c.edx);  // 000B793D mov [esp+0x34], edx
        c.edx = c.esp + 0x18u;  // 000B7941 lea edx, [esp+0x18]
        Push(c, c.edx);  // 000B7945 push edx
        Push(c, c.ebx);  // 000B7946 push ebx
        c.eax = c.esp + 0x30u;  // 000B7947 lea eax, [esp+0x30]
        Push(c, c.eax);  // 000B794B push eax
        Push(c, c.ecx);  // 000B794C push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 000B794D mov ecx, [ebp+0x08]
        CallAt(c, 0x0002AE40, 0x000B7955);  // 000B7950 call 0x0002AE40
        LoadSS(c, 0, R32(0x83EB74u));  // 000B7955 movss xmm0, dword ptr [0x0083EB74]
        c.edx = R32(c.ebp + 0x14u);  // 000B795D mov edx, [ebp+0x14]
        Push(c, 0x40A00000u);  // 000B7960 push 0x40A00000
        W32(c.eax + 0x60u, c.xmm[0].u[0]);  // 000B7965 movss [eax+0x60], xmm0
        c.xmm[0] = X86Xmm{};  // 000B796A xorps xmm0, xmm0
        Push(c, c.edx);  // 000B796D push edx
        c.ecx = c.eax;  // 000B796E mov ecx, eax
        W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000B7970 movss [eax+0x64], xmm0
        CallAt(c, 0x000B8810, 0x000B797A);  // 000B7975 call 0x000B8810
    }
    c.edi = Pop(c);  // 000B797A pop edi
    c.esi = Pop(c);  // 000B797B pop esi
    c.ebx = Pop(c);  // 000B797C pop ebx
    c.esp = c.ebp;  // 000B797D mov esp, ebp
    c.ebp = Pop(c);  // 000B797F pop ebp
    return Ret(c, 0x10);  // 000B7980 ret 0x10
}

// PhysConstraint_UpdateWorldFrames (000B7990): a constraint's frames turned into world space by its bodies' rotations (0xB9080) and the relative frame (0x29AA0) stored at +0xF0
void PhysConstraint_UpdateWorldFrames(X86Context& c) {
    Push(c, c.ebp);  // 000B7990 push ebp
    c.ebp = c.esp;  // 000B7991 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B7993 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 000B7996 sub esp, 0x64
    Push(c, c.ebx);  // 000B7999 push ebx
    Push(c, c.esi);  // 000B799A push esi
    Push(c, c.edi);  // 000B799B push edi
    c.edi = c.ecx;  // 000B799C mov edi, ecx
    c.esi = c.edi + 0xB0u;  // 000B799E lea esi, [edi+0xB0]
    c.eax = c.esi;  // 000B79A4 mov eax, esi
    c.ecx = R32(c.eax);  // 000B79A6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000B79A8 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 000B79AB mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B79AF mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000B79B2 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000B79B6 mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 000B79B9 mov eax, [ebp+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000B79BC mov [esp+0x18], ecx
    Push(c, c.eax);  // 000B79C0 push eax
    c.ecx = c.esp + 0x14u;  // 000B79C1 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 000B79C5 mov [esp+0x20], edx
    Push(c, c.ecx);  // 000B79C9 push ecx
    c.edx = c.esp + 0x38u;  // 000B79CA lea edx, [esp+0x38]
    Push(c, c.edx);  // 000B79CE push edx
    CallAt(c, 0x000B9080, 0x000B79D4);  // 000B79CF call 0x000B9080
    c.ebx = R32(c.ebp + 0x8u);  // 000B79D4 mov ebx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B79D7 movups xmm0, [ebx]
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B79DA movaps xmm2, [esp+0x5C]
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B79DF movaps xmm3, [esp+0x4C]
    c.xmm[1] = c.xmm[0];  // 000B79E4 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B79E7 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B79EB mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000B79EE movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000B79F1 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B79F5 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000B79F8 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B79FB shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B79FF movaps xmm0, [esp+0x3C]
    c.eax = c.esp + 0x1Cu;  // 000B7A04 lea eax, [esp+0x1C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B7A08 mulps xmm0, xmm1
    Push(c, c.eax);  // 000B7A0B push eax
    c.ecx = c.esp + 0x30u;  // 000B7A0C lea ecx, [esp+0x30]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B7A10 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B7A13 addps xmm0, xmm2
    Push(c, c.ecx);  // 000B7A16 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B7A17 movaps [esp+0x24], xmm0
    CallAt(c, 0x00029AA0, 0x000B7A21);  // 000B7A1C call 0x00029AA0
    c.ecx = R32(c.eax);  // 000B7A21 mov ecx, [eax]
    c.edx = c.edi + 0xF0u;  // 000B7A23 lea edx, [edi+0xF0]
    W32(c.edx, c.ecx);  // 000B7A29 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000B7A2B mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 000B7A2E mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B7A31 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000B7A34 mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 000B7A37 mov eax, [eax+0x0C]
    c.ecx = R32(c.esi);  // 000B7A3A mov ecx, [esi]
    W32(c.edx + 0xCu, c.eax);  // 000B7A3C mov [edx+0x0C], eax
    c.edx = R32(c.esi + 0x4u);  // 000B7A3F mov edx, [esi+0x04]
    c.eax = R32(c.esi + 0x8u);  // 000B7A42 mov eax, [esi+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 000B7A45 mov [esp+0x24], ecx
    c.ecx = R32(c.esi + 0xCu);  // 000B7A49 mov ecx, [esi+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000B7A4C mov [esp+0x28], edx
    c.edx = R32(c.ebp + 0x10u);  // 000B7A50 mov edx, [ebp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 000B7A53 mov [esp+0x2C], eax
    Push(c, c.edx);  // 000B7A57 push edx
    c.eax = c.esp + 0x28u;  // 000B7A58 lea eax, [esp+0x28]
    W32(c.esp + 0x34u, c.ecx);  // 000B7A5C mov [esp+0x34], ecx
    Push(c, c.eax);  // 000B7A60 push eax
    c.ecx = c.esp + 0x4Cu;  // 000B7A61 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 000B7A65 push ecx
    CallAt(c, 0x000B9080, 0x000B7A6B);  // 000B7A66 call 0x000B9080
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B7A6B movups xmm0, [ebx]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B7A6E movaps xmm2, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B7A73 movaps xmm3, [esp+0x60]
    c.xmm[1] = c.xmm[0];  // 000B7A78 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B7A7B shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B7A7F mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000B7A82 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000B7A85 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B7A89 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000B7A8C movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B7A8F shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B7A93 movaps xmm0, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B7A98 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B7A9B addps xmm0, xmm3
    c.edx = c.esp + 0x30u;  // 000B7A9E lea edx, [esp+0x30]
    Push(c, c.edx);  // 000B7AA2 push edx
    c.eax = c.esp + 0x44u;  // 000B7AA3 lea eax, [esp+0x44]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B7AA7 addps xmm0, xmm2
    Push(c, c.eax);  // 000B7AAA push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B7AAB movaps [esp+0x38], xmm0
    CallAt(c, 0x00029AA0, 0x000B7AB5);  // 000B7AB0 call 0x00029AA0
    c.ecx = R32(c.eax);  // 000B7AB5 mov ecx, [eax]
    c.esp = c.esp + 0x28u;  // 000B7AB7 add esp, 0x28
    c.edi = c.edi + 0x100u;  // 000B7ABA add edi, 0x100
    W32(c.edi, c.ecx);  // 000B7AC0 mov [edi], ecx
    c.edx = R32(c.eax + 0x4u);  // 000B7AC2 mov edx, [eax+0x04]
    W32(c.edi + 0x4u, c.edx);  // 000B7AC5 mov [edi+0x04], edx
    c.ecx = R32(c.eax + 0x8u);  // 000B7AC8 mov ecx, [eax+0x08]
    W32(c.edi + 0x8u, c.ecx);  // 000B7ACB mov [edi+0x08], ecx
    c.edx = R32(c.eax + 0xCu);  // 000B7ACE mov edx, [eax+0x0C]
    W32(c.edi + 0xCu, c.edx);  // 000B7AD1 mov [edi+0x0C], edx
    c.edi = Pop(c);  // 000B7AD4 pop edi
    c.esi = Pop(c);  // 000B7AD5 pop esi
    c.ebx = Pop(c);  // 000B7AD6 pop ebx
    c.esp = c.ebp;  // 000B7AD7 mov esp, ebp
    c.ebp = Pop(c);  // 000B7AD9 pop ebp
    return Ret(c, 0xC);  // 000B7ADA ret 0x0C
}

// PhysContacts_AddPair (000B8D40): a contact between two bodies added (PhysContacts_Add) with its friction and restitution set from the arguments and the defaults at 0x83EB74, 0x83EB70
void PhysContacts_AddPair(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B8D40 push ebp
    c.ebp = c.esp;  // 000B8D41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B8D43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 000B8D46 sub esp, 0x34
    Push(c, c.ebx);  // 000B8D49 push ebx
    Push(c, c.esi);  // 000B8D4A push esi
    Push(c, c.edi);  // 000B8D4B push edi
    W32(c.esp + 0x1Cu, c.ecx);  // 000B8D4C mov [esp+0x1C], ecx
    c.ebx = R32(c.ebp + 0xCu);  // 000B8D50 mov ebx, [ebp+0x0C]
    c.edi = R32(c.ebp + 0x14u);  // 000B8D53 mov edi, [ebp+0x14]
    c.eax = c.edi;  // 000B8D56 mov eax, edi
    c.edx = R32(c.eax);  // 000B8D58 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 000B8D5A mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 000B8D5E mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000B8D61 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 000B8D65 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000B8D68 mov eax, [eax+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000B8D6B mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 000B8D6F mov [esp+0x2C], eax
    c.edx = c.ebx;  // 000B8D73 mov edx, ebx
    c.eax = R32(c.edx);  // 000B8D75 mov eax, [edx]
    W32(c.esp + 0x30u, c.eax);  // 000B8D77 mov [esp+0x30], eax
    c.eax = R32(c.edx + 0x4u);  // 000B8D7B mov eax, [edx+0x04]
    W32(c.esp + 0x34u, c.eax);  // 000B8D7E mov [esp+0x34], eax
    c.eax = R32(c.edx + 0x8u);  // 000B8D82 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B8D85 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.eax);  // 000B8D88 mov [esp+0x38], eax
    c.eax = R32(c.ebp + 0x20u);  // 000B8D8C mov eax, [ebp+0x20]
    Push(c, c.eax);  // 000B8D8F push eax
    W32(c.esp + 0x40u, c.edx);  // 000B8D90 mov [esp+0x40], edx
    c.edx = R32(c.ebp + 0x18u);  // 000B8D94 mov edx, [ebp+0x18]
    Push(c, c.edx);  // 000B8D97 push edx
    c.edx = R32(c.ebp + 0x10u);  // 000B8D98 mov edx, [ebp+0x10]
    c.eax = c.esp + 0x28u;  // 000B8D9B lea eax, [esp+0x28]
    Push(c, c.eax);  // 000B8D9F push eax
    Push(c, c.edx);  // 000B8DA0 push edx
    c.edx = R32(c.ebp + 0x8u);  // 000B8DA1 mov edx, [ebp+0x08]
    c.eax = c.esp + 0x40u;  // 000B8DA4 lea eax, [esp+0x40]
    Push(c, c.eax);  // 000B8DA8 push eax
    Push(c, c.edx);  // 000B8DA9 push edx
    CallAt(c, 0x0002AE40, 0x000B8DAF);  // 000B8DAA call 0x0002AE40
    LoadSS(c, 0, R32(0x83EB74u));  // 000B8DAF movss xmm0, dword ptr [0x0083EB74]
    LoadSS(c, 1, R32(c.ebp + 0x24u));  // 000B8DB7 movss xmm1, dword ptr [ebp+0x24]
    c.esi = c.eax;  // 000B8DBC mov esi, eax
    W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 000B8DBE movss [esi+0x60], xmm0
    LoadSS(c, 0, R32(0x83EB70u));  // 000B8DC3 movss xmm0, dword ptr [0x0083EB70]
    W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 000B8DCB movss [esi+0x64], xmm0
    LoadSS(c, 0, R32(0x7CD880u));  // 000B8DD0 movss xmm0, dword ptr [0x007CD880]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 000B8DDB movss [esp+0x18], xmm1
    if (!(fa > fb)) {  // 000B8DE1 jnbe 0x000B8DE9
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000B8DE3 movss [esp+0x18], xmm0
    }
    c.ecx = c.esi;  // 000B8DE9 mov ecx, esi
    CallAt(c, 0x000BCC60, 0x000B8DF0);  // 000B8DEB call 0x000BCC60
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000B8DF0 fdiv [esp+0x18]
    c.xmm[0] = X86Xmm{};  // 000B8DF4 xorps xmm0, xmm0
    W32(c.esi + 0x78u, c.xmm[0].u[0]);  // 000B8DF7 movss [esi+0x78], xmm0
    W32(c.esi + 0x80u, c.xmm[0].u[0]);  // 000B8DFC movss [esi+0x80], xmm0
    { uint32_t ea = (uint32_t)(0x83EB28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000B8E04 fmul [0x0083EB28]
    FstpF(c, c.esi + 0x7Cu);  // 000B8E0A fstp [esi+0x7C]
    c.edx = R32(c.edi + 0x8u);  // 000B8E0D mov edx, [edi+0x08]
    c.eax = R32(c.edi);  // 000B8E10 mov eax, [edi]
    c.ecx = R32(c.edi + 0x4u);  // 000B8E12 mov ecx, [edi+0x04]
    W32(c.esp + 0x38u, c.edx);  // 000B8E15 mov [esp+0x38], edx
    c.edx = R32(c.ebx + 0x4u);  // 000B8E19 mov edx, [ebx+0x04]
    W32(c.esp + 0x30u, c.eax);  // 000B8E1C mov [esp+0x30], eax
    c.eax = R32(c.edi + 0xCu);  // 000B8E20 mov eax, [edi+0x0C]
    W32(c.esp + 0x34u, c.ecx);  // 000B8E23 mov [esp+0x34], ecx
    c.ecx = R32(c.ebx);  // 000B8E27 mov ecx, [ebx]
    W32(c.esp + 0x24u, c.edx);  // 000B8E29 mov [esp+0x24], edx
    c.edx = R32(c.ebp + 0x20u);  // 000B8E2D mov edx, [ebp+0x20]
    W32(c.esp + 0x3Cu, c.eax);  // 000B8E30 mov [esp+0x3C], eax
    c.eax = R32(c.ebx + 0x8u);  // 000B8E34 mov eax, [ebx+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 000B8E37 mov [esp+0x20], ecx
    c.ecx = R32(c.ebx + 0xCu);  // 000B8E3B mov ecx, [ebx+0x0C]
    c.edx = c.edx + 0x8u;  // 000B8E3E add edx, 0x08
    Push(c, c.edx);  // 000B8E41 push edx
    c.edx = R32(c.ebp + 0x10u);  // 000B8E42 mov edx, [ebp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 000B8E45 mov [esp+0x2C], eax
    c.eax = R32(c.ebp + 0x1Cu);  // 000B8E49 mov eax, [ebp+0x1C]
    Push(c, c.eax);  // 000B8E4C push eax
    W32(c.esp + 0x34u, c.ecx);  // 000B8E4D mov [esp+0x34], ecx
    c.ecx = c.esp + 0x38u;  // 000B8E51 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 000B8E55 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000B8E56 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 000B8E59 push edx
    c.eax = c.esp + 0x30u;  // 000B8E5A lea eax, [esp+0x30]
    Push(c, c.eax);  // 000B8E5E push eax
    Push(c, c.ecx);  // 000B8E5F push ecx
    c.ecx = R32(c.esp + 0x34u);  // 000B8E60 mov ecx, [esp+0x34]
    CallAt(c, 0x0002AE40, 0x000B8E69);  // 000B8E64 call 0x0002AE40
    LoadSS(c, 0, R32(0x83EB74u));  // 000B8E69 movss xmm0, dword ptr [0x0083EB74]
    LoadSS(c, 1, R32(c.ebp + 0x24u));  // 000B8E71 movss xmm1, dword ptr [ebp+0x24]
    c.esi = c.eax;  // 000B8E76 mov esi, eax
    W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 000B8E78 movss [esi+0x60], xmm0
    LoadSS(c, 0, R32(0x83EB70u));  // 000B8E7D movss xmm0, dword ptr [0x0083EB70]
    W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 000B8E85 movss [esi+0x64], xmm0
    LoadSS(c, 0, R32(0x7CD880u));  // 000B8E8A movss xmm0, dword ptr [0x007CD880]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 000B8E95 movss [esp+0x18], xmm1
    if (!(fa > fb)) {  // 000B8E9B jnbe 0x000B8EA3
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000B8E9D movss [esp+0x18], xmm0
    }
    c.ecx = c.esi;  // 000B8EA3 mov ecx, esi
    CallAt(c, 0x000BCC60, 0x000B8EAA);  // 000B8EA5 call 0x000BCC60
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000B8EAA fdiv [esp+0x18]
    c.xmm[0] = X86Xmm{};  // 000B8EAE xorps xmm0, xmm0
    c.edi = Pop(c);  // 000B8EB1 pop edi
    W32(c.esi + 0x78u, c.xmm[0].u[0]);  // 000B8EB2 movss [esi+0x78], xmm0
    W32(c.esi + 0x80u, c.xmm[0].u[0]);  // 000B8EB7 movss [esi+0x80], xmm0
    { uint32_t ea = (uint32_t)(0x83EB28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000B8EBF fmul [0x0083EB28]
    FstpF(c, c.esi + 0x7Cu);  // 000B8EC5 fstp [esi+0x7C]
    c.esi = Pop(c);  // 000B8EC8 pop esi
    c.ebx = Pop(c);  // 000B8EC9 pop ebx
    c.esp = c.ebp;  // 000B8ECA mov esp, ebp
    c.ebp = Pop(c);  // 000B8ECC pop ebp
    return Ret(c, 0x20);  // 000B8ECD ret 0x20
}

// PhysConstraint_UpdateFlipFlags (000B9620): a constraint's axes turned into world space (PhysBody_RotateVector, four times) and its flip bits (+0) set from the signs of their triple products
void PhysConstraint_UpdateFlipFlags(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B9620 push ebp
    c.ebp = c.esp;  // 000B9621 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B9623 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x4Cu;  // 000B9626 sub esp, 0x4C
    Push(c, c.esi);  // 000B9629 push esi
    c.esi = c.ecx;  // 000B962A mov esi, ecx
    c.ecx = R32(c.esi);  // 000B962C mov ecx, [esi]
    c.eax = c.esi + 0x70u;  // 000B962E lea eax, [esi+0x70]
    Push(c, c.eax);  // 000B9631 push eax
    Push(c, c.ecx);  // 000B9632 push ecx
    c.edx = c.esp + 0x18u;  // 000B9633 lea edx, [esp+0x18]
    Push(c, c.edx);  // 000B9637 push edx
    CallAt(c, 0x000B73D0, 0x000B963D);  // 000B9638 call 0x000B73D0
    c.ecx = R32(c.esi + 0x4u);  // 000B963D mov ecx, [esi+0x04]
    c.eax = c.esi + 0x80u;  // 000B9640 lea eax, [esi+0x80]
    Push(c, c.eax);  // 000B9646 push eax
    Push(c, c.ecx);  // 000B9647 push ecx
    c.edx = c.esp + 0x34u;  // 000B9648 lea edx, [esp+0x34]
    Push(c, c.edx);  // 000B964C push edx
    CallAt(c, 0x000B73D0, 0x000B9652);  // 000B964D call 0x000B73D0
    c.ecx = R32(c.esi + 0x4u);  // 000B9652 mov ecx, [esi+0x04]
    c.eax = c.esi + 0x90u;  // 000B9655 lea eax, [esi+0x90]
    Push(c, c.eax);  // 000B965B push eax
    Push(c, c.ecx);  // 000B965C push ecx
    c.edx = c.esp + 0x60u;  // 000B965D lea edx, [esp+0x60]
    Push(c, c.edx);  // 000B9661 push edx
    CallAt(c, 0x000B73D0, 0x000B9667);  // 000B9662 call 0x000B73D0
    c.ecx = R32(c.esi + 0x4u);  // 000B9667 mov ecx, [esi+0x04]
    c.eax = c.esi + 0x40u;  // 000B966A lea eax, [esi+0x40]
    Push(c, c.eax);  // 000B966D push eax
    Push(c, c.ecx);  // 000B966E push ecx
    c.edx = c.esp + 0x5Cu;  // 000B966F lea edx, [esp+0x5C]
    Push(c, c.edx);  // 000B9673 push edx
    CallAt(c, 0x000B73D0, 0x000B9679);  // 000B9674 call 0x000B73D0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B9679 movaps xmm2, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B967E movaps xmm0, [esp+0x50]
    c.eax = R32(c.esi + 0xCu);  // 000B9683 mov eax, [esi+0x0C]
    c.xmm[4] = c.xmm[0];  // 000B9686 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[3]; }  // 000B9689 shufps xmm4, xmm0, 0xC9
    c.xmm[1] = c.xmm[2];  // 000B968D movaps xmm1, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000B9690 shufps xmm1, xmm2, 0xC9
    c.xmm[3] = c.xmm[1];  // 000B9694 movaps xmm3, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B9697 mulps xmm3, xmm0
    c.xmm[0] = c.xmm[2];  // 000B969A movaps xmm0, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B969D mulps xmm0, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B96A0 subps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B96A3 movaps xmm3, [esp+0x60]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000B96A8 shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B96AC mulps xmm0, xmm3
    c.xmm[4] = c.xmm[0];  // 000B96AF movaps xmm4, xmm0
    c.xmm[5] = c.xmm[0];  // 000B96B2 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000B96B5 shufps xmm4, xmm0, 0xAA
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000B96B9 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 000B96BD addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000B96C1 addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B96C5 movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 000B96CA movss xmm0, dword ptr [esp+0x60]
    c.esp = c.esp + 0x30u;  // 000B96D0 add esp, 0x30
    if (c.xmm[0].f[0] >= F(0x83F0F4u)) {  // 000B96DA jb 0x000B96E1
        c.eax = c.eax | 0x1u;  // 000B96DC or eax, 0x01
        goto loc_000B96E4;  // 000B96DF jmp 0x000B96E4
    }
    c.eax = c.eax & 0xFFFFFFFEu;  // 000B96E1 and eax, 0xFFFFFFFE
loc_000B96E4:
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B96E4 movaps xmm0, [esp+0x40]
    c.xmm[4] = c.xmm[0];  // 000B96E9 movaps xmm4, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000B96EC mulps xmm1, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[3]; }  // 000B96EF shufps xmm4, xmm0, 0xC9
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B96F3 mulps xmm2, xmm4
    c.xmm[0] = c.xmm[2];  // 000B96F6 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B96F9 subps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000B96FC shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B9700 mulps xmm0, xmm3
    c.xmm[1] = c.xmm[0];  // 000B9703 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B9706 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B9709 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B970D shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B9711 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B9715 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B9719 movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EDC8u));  // 000B971E movss xmm0, dword ptr [0x0083EDC8]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x40u);
    W32(c.esi + 0xCu, c.eax);  // 000B972B mov [esi+0x0C], eax
    if (fa >= fb) {  // 000B972E jb 0x000B973D
        c.eax = c.eax | 0x2u;  // 000B9730 or eax, 0x02
        W32(c.esi + 0xCu, c.eax);  // 000B9733 mov [esi+0x0C], eax
        c.esi = Pop(c);  // 000B9736 pop esi
        c.esp = c.ebp;  // 000B9737 mov esp, ebp
        c.ebp = Pop(c);  // 000B9739 pop ebp
        return Ret(c, 0x4);  // 000B973A ret 0x04
    }
    c.eax = c.eax & 0xFFFFFFFDu;  // 000B973D and eax, 0xFFFFFFFD
    W32(c.esi + 0xCu, c.eax);  // 000B9740 mov [esi+0x0C], eax
    c.esi = Pop(c);  // 000B9743 pop esi
    c.esp = c.ebp;  // 000B9744 mov esp, ebp
    c.ebp = Pop(c);  // 000B9746 pop ebp
    return Ret(c, 0x4);  // 000B9747 ret 0x04
}

// PhysBody_ComputeWorldInertia (000BA860): a body's inertia in world space: its rotation (0xB9080) times the body-space inertia times the rotation's transpose
void PhysBody_ComputeWorldInertia(X86Context& c) {
    Push(c, c.ebp);  // 000BA860 push ebp
    c.ebp = c.esp;  // 000BA861 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BA863 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 000BA866 sub esp, 0xA4
    c.eax = R32(c.ebp + 0x8u);  // 000BA86C mov eax, [ebp+0x08]
    Push(c, c.ebx);  // 000BA86F push ebx
    Push(c, c.esi);  // 000BA870 push esi
    Push(c, c.edi);  // 000BA871 push edi
    c.ebx = c.ecx;  // 000BA872 mov ebx, ecx
    Push(c, c.eax);  // 000BA874 push eax
    c.ecx = c.ebx + 0x90u;  // 000BA875 lea ecx, [ebx+0x90]
    Push(c, c.ecx);  // 000BA87B push ecx
    c.edx = c.esp + 0x48u;  // 000BA87C lea edx, [esp+0x48]
    Push(c, c.edx);  // 000BA880 push edx
    CallAt(c, 0x000B9080, 0x000BA886);  // 000BA881 call 0x000B9080
    c.ecx = 0xCu;  // 000BA886 mov ecx, 0x0C
    c.esi = c.esp + 0x4Cu;  // 000BA88B lea esi, [esp+0x4C]
    c.edi = c.esp + 0x8Cu;  // 000BA88F lea edi, [esp+0x8C]
    x86_rep_movs(c, kernel::g_base, 4);  // 000BA896 rep movsd
    c.eax = c.ebx + 0x10u;  // 000BA898 lea eax, [ebx+0x10]
    c.ecx = 0xCu;  // 000BA89B mov ecx, 0x0C
    c.esi = c.eax;  // 000BA8A0 mov esi, eax
    c.edi = c.esp + 0x4Cu;  // 000BA8A2 lea edi, [esp+0x4C]
    x86_rep_movs(c, kernel::g_base, 4);  // 000BA8A6 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BA8A8 movaps xmm0, [esp+0x4C]
    c.xmm[1] = c.xmm[0];  // 000BA8AD movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BA8B0 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[1];  // 000BA8B4 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xACu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BA8B7 movaps xmm1, [esp+0xAC]
    c.xmm[3] = c.xmm[1];  // 000BA8BF movaps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000BA8C2 mulps xmm3, xmm2
    c.xmm[4] = c.xmm[3];  // 000BA8C5 movaps xmm4, xmm3
    c.xmm[2] = c.xmm[0];  // 000BA8C8 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BA8CB shufps xmm2, xmm0, 0x55
    c.xmm[3] = c.xmm[2];  // 000BA8CF movaps xmm3, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x9Cu); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BA8D2 movaps xmm2, [esp+0x9C]
    c.xmm[5] = c.xmm[2];  // 000BA8DA movaps xmm5, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000BA8DD mulps xmm5, xmm3
    c.xmm[3] = c.xmm[0];  // 000BA8E0 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000BA8E3 shufps xmm3, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 000BA8E7 movaps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x8Cu); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000BA8EA movaps xmm3, [esp+0x8C]
    c.xmm[6] = c.xmm[3];  // 000BA8F2 movaps xmm6, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000BA8F5 mulps xmm6, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BA8F8 movaps xmm0, [esp+0x5C]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 000BA8FD addps xmm6, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 000BA900 addps xmm6, xmm4
    c.xmm[4] = c.xmm[0];  // 000BA903 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000BA906 shufps xmm4, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 000BA90A movaps [esp+0x2C], xmm6
    c.edx = R32(c.esp + 0x2Cu);  // 000BA90F mov edx, [esp+0x2C]
    c.xmm[5] = c.xmm[1];  // 000BA913 movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000BA916 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 000BA919 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000BA91C shufps xmm4, xmm0, 0x55
    c.xmm[6] = c.xmm[2];  // 000BA920 movaps xmm6, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000BA923 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[0];  // 000BA926 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000BA929 shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 000BA92D movaps xmm0, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BA930 mulps xmm0, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BA933 addps xmm0, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BA936 addps xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BA939 movaps [esp+0x3C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BA93E movaps xmm0, [esp+0x6C]
    c.xmm[4] = c.xmm[0];  // 000BA943 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000BA946 shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000BA94A mulps xmm1, xmm4
    c.ecx = c.eax;  // 000BA94D mov ecx, eax
    W32(c.ecx, c.edx);  // 000BA94F mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 000BA951 mov edx, [esp+0x30]
    c.xmm[4] = c.xmm[0];  // 000BA955 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000BA958 shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BA95C mulps xmm2, xmm4
    W32(c.ecx + 0x4u, c.edx);  // 000BA95F mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 000BA962 mov edx, [esp+0x34]
    c.xmm[4] = c.xmm[0];  // 000BA966 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000BA969 shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000BA96D mulps xmm3, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 000BA970 addps xmm3, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 000BA973 addps xmm3, xmm1
    W32(c.ecx + 0x8u, c.edx);  // 000BA976 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x38u);  // 000BA979 mov edx, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 000BA97D add esp, 0x0C
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000BA980 movaps [esp+0x10], xmm3
    W32(c.ecx + 0xCu, c.edx);  // 000BA985 mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0x30u);  // 000BA988 mov edx, [esp+0x30]
    c.ecx = c.eax + 0x10u;  // 000BA98C lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 000BA98F mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 000BA991 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.edx);  // 000BA995 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 000BA998 mov edx, [esp+0x38]
    W32(c.ecx + 0x8u, c.edx);  // 000BA99C mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x3Cu);  // 000BA99F mov edx, [esp+0x3C]
    W32(c.ecx + 0xCu, c.edx);  // 000BA9A3 mov [ecx+0x0C], edx
    c.ecx = R32(c.esp + 0x10u);  // 000BA9A6 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 000BA9AA mov edx, [esp+0x14]
    c.eax = c.eax + 0x20u;  // 000BA9AE add eax, 0x20
    W32(c.eax, c.ecx);  // 000BA9B1 mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 000BA9B3 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 000BA9B7 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 000BA9BA mov edx, [esp+0x1C]
    c.edi = Pop(c);  // 000BA9BE pop edi
    W32(c.eax + 0x8u, c.ecx);  // 000BA9BF mov [eax+0x08], ecx
    c.esi = Pop(c);  // 000BA9C2 pop esi
    W32(c.eax + 0xCu, c.edx);  // 000BA9C3 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 000BA9C6 pop ebx
    c.esp = c.ebp;  // 000BA9C7 mov esp, ebp
    c.ebp = Pop(c);  // 000BA9C9 pop ebp
    return Ret(c, 0x4);  // 000BA9CA ret 0x04
}

// PhysBodies_GetCenterOfMass (000BAB40): the mass-weighted centre and the total mass of a list of bodies (null entries skipped)
void PhysBodies_GetCenterOfMass(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BAB40 push ebp
    c.ebp = c.esp;  // 000BAB41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BAB43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 000BAB46 sub esp, 0x24
    Push(c, c.ebx);  // 000BAB49 push ebx
    Push(c, c.esi);  // 000BAB4A push esi
    Push(c, c.edi);  // 000BAB4B push edi
    c.edx = R32(0x7CDD10u);  // 000BAB4C mov edx, [0x007CDD10]
    c.ecx = R32(c.ebp + 0x10u);  // 000BAB52 mov ecx, [ebp+0x10]
    c.xmm[0] = X86Xmm{};  // 000BAB55 xorps xmm0, xmm0
    c.eax = c.ecx;  // 000BAB58 mov eax, ecx
    W32(c.eax, c.edx);  // 000BAB5A mov [eax], edx
    c.edx = R32(0x7CDD14u);  // 000BAB5C mov edx, [0x007CDD14]
    W32(c.eax + 0x4u, c.edx);  // 000BAB62 mov [eax+0x04], edx
    c.edx = R32(0x7CDD18u);  // 000BAB65 mov edx, [0x007CDD18]
    W32(c.eax + 0x8u, c.edx);  // 000BAB6B mov [eax+0x08], edx
    c.edx = R32(0x7CDD1Cu);  // 000BAB6E mov edx, [0x007CDD1C]
    W32(c.eax + 0xCu, c.edx);  // 000BAB74 mov [eax+0x0C], edx
    c.edx = R32(0x7CDB90u);  // 000BAB77 mov edx, [0x007CDB90]
    c.eax = R32(c.ebp + 0x14u);  // 000BAB7D mov eax, [ebp+0x14]
    W32(c.eax, c.edx);  // 000BAB80 mov [eax], edx
    c.edx = R32(0x7CDB94u);  // 000BAB82 mov edx, [0x007CDB94]
    W32(c.eax + 0x4u, c.edx);  // 000BAB88 mov [eax+0x04], edx
    c.edx = R32(0x7CDB98u);  // 000BAB8B mov edx, [0x007CDB98]
    W32(c.eax + 0x8u, c.edx);  // 000BAB91 mov [eax+0x08], edx
    c.edx = R32(0x7CDB9Cu);  // 000BAB94 mov edx, [0x007CDB9C]
    W32(c.eax + 0xCu, c.edx);  // 000BAB9A mov [eax+0x0C], edx
    c.eax = R32(c.ebp + 0xCu);  // 000BAB9D mov eax, [ebp+0x0C]
    c.esi = R32(c.ebp + 0x18u);  // 000BABA0 mov esi, [ebp+0x18]
    c.edx = 0u;  // 000BABA3 xor edx, edx
    ua = c.eax;
    W32(c.esi, c.xmm[0].u[0]);  // 000BABA7 movss [esi], xmm0
    if (int32_t(ua) <= 0) goto loc_000BAC60;  // 000BABAB jle 0x000BAC60
    LoadSS(c, 3, R32(0x83EB20u));  // 000BABB1 movss xmm3, dword ptr [0x0083EB20]
    c.esp = c.esp;  // 000BABB9 lea esp, [esp]
loc_000BABC0:
    c.eax = R32(c.ebp + 0x8u);  // 000BABC0 mov eax, [ebp+0x08]
    c.eax = R32(c.eax + c.edx * 4);  // 000BABC3 mov eax, [eax+edx*4]
    if (c.eax != 0) {  // 000BABC8 jz 0x000BAC54
        { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000BABCE movaps xmm4, [eax+0x30]
        c.edi = c.ecx;  // 000BABD2 mov edi, ecx
        c.ebx = R32(c.edi);  // 000BABD4 mov ebx, [edi]
        W32(c.esp + 0x10u, c.ebx);  // 000BABD6 mov [esp+0x10], ebx
        c.ebx = R32(c.edi + 0x4u);  // 000BABDA mov ebx, [edi+0x04]
        W32(c.esp + 0x14u, c.ebx);  // 000BABDD mov [esp+0x14], ebx
        c.ebx = R32(c.edi + 0x8u);  // 000BABE1 mov ebx, [edi+0x08]
        c.edi = R32(c.edi + 0xCu);  // 000BABE4 mov edi, [edi+0x0C]
        c.xmm[1] = c.xmm[3];  // 000BABE7 movaps xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.eax + 0x130u);  // 000BABEA divss xmm1, [eax+0x130]
        W32(c.esp + 0x1Cu, c.edi);  // 000BABF2 mov [esp+0x1C], edi
        c.xmm[0].u[0] = c.xmm[1].u[0];  // 000BABF6 movss xmm0, xmm1
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BABFA shufps xmm0, xmm0, 0x00
        c.xmm[2] = c.xmm[0];  // 000BABFE movaps xmm2, xmm0
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BAC01 mulps xmm2, xmm4
        W32(c.esp + 0x18u, c.ebx);  // 000BAC04 mov [esp+0x18], ebx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000BAC08 movaps xmm4, [esp+0x10]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 000BAC0D addps xmm4, xmm2
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 000BAC10 movaps [ecx], xmm4
        { uint32_t ea = (uint32_t)(c.eax + 0xD0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BAC13 movaps xmm2, [eax+0xD0]
        c.eax = R32(c.ebp + 0x14u);  // 000BAC1A mov eax, [ebp+0x14]
        c.edi = c.eax;  // 000BAC1D mov edi, eax
        c.ebx = R32(c.edi);  // 000BAC1F mov ebx, [edi]
        W32(c.esp + 0x20u, c.ebx);  // 000BAC21 mov [esp+0x20], ebx
        c.ebx = R32(c.edi + 0x4u);  // 000BAC25 mov ebx, [edi+0x04]
        W32(c.esp + 0x24u, c.ebx);  // 000BAC28 mov [esp+0x24], ebx
        c.ebx = R32(c.edi + 0x8u);  // 000BAC2C mov ebx, [edi+0x08]
        c.edi = R32(c.edi + 0xCu);  // 000BAC2F mov edi, [edi+0x0C]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BAC32 mulps xmm0, xmm2
        W32(c.esp + 0x28u, c.ebx);  // 000BAC35 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.edi);  // 000BAC39 mov [esp+0x2C], edi
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BAC3D movaps xmm2, [esp+0x20]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000BAC42 addps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000BAC45 movaps [eax], xmm2
        LoadSS(c, 0, R32(c.esi));  // 000BAC48 movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000BAC4C addss xmm0, xmm1
        W32(c.esi, c.xmm[0].u[0]);  // 000BAC50 movss [esi], xmm0
    }
    c.eax = R32(c.ebp + 0xCu);  // 000BAC54 mov eax, [ebp+0x0C]
    c.edx = c.edx + 1u;  // 000BAC57 inc edx
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_000BABC0;  // 000BAC5A jl 0x000BABC0
loc_000BAC60:
    LoadSS(c, 0, R32(c.esi));  // 000BAC60 movss xmm0, dword ptr [esi]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BAC64 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 000BAC68 movaps xmm1, xmm0
    c.edi = Pop(c);  // 000BAC6B pop edi
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000BAC6C shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BAC70 movaps xmm0, [ecx]
    c.esi = Pop(c);  // 000BAC73 pop esi
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000BAC74 divps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BAC77 movaps [ecx], xmm0
    c.ebx = Pop(c);  // 000BAC7A pop ebx
    c.esp = c.ebp;  // 000BAC7B mov esp, ebp
    c.ebp = Pop(c);  // 000BAC7D pop ebp
    return Ret(c);  // 000BAC7E ret
}

// Phys_PointsBoxCenterSize (000BB360): the centre and half size of the axis-aligned box around a point list (12-byte stride), from the per-axis minimum and maximum
void Phys_PointsBoxCenterSize(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BB360 push ebp
    c.ebp = c.esp;  // 000BB361 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BB363 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000BB366 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EB70u));  // 000BB369 movss xmm0, dword ptr [0x0083EB70]
    c.ecx = R32(c.ebp + 0xCu);  // 000BB371 mov ecx, [ebp+0x0C]
    ua = c.ecx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000BB376 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000BB37C movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000BB382 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 000BB388 movss [esp], xmm0
    LoadSS(c, 0, R32(0x83EB74u));  // 000BB38D movss xmm0, dword ptr [0x0083EB74]
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BB395 movaps xmm2, [esp]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000BB399 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000BB39F movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000BB3A5 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 000BB3AB movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BB3B0 movaps xmm0, [esp]
    if (int32_t(ua) <= 0) goto loc_000BB494;  // 000BB3B4 jle 0x000BB494
    c.eax = R32(c.ebp + 0x8u);  // 000BB3BA mov eax, [ebp+0x08]
    c.ecx = c.ecx;  // 000BB3BD lea ecx, [ecx]
loc_000BB3C0:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BB3C0 movups xmm1, [eax]
    c.xmm[3] = c.xmm[2];  // 000BB3C3 movaps xmm3, xmm2
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BB3C6 movaps [esp], xmm1
    { c.xmm[3].u[0] = sse_cmp(c.xmm[3].f[0], c.xmm[1].f[0], 2); }  // 000BB3CA cmpss xmm3, xmm1, 0x02
    W32(c.esp, c.xmm[3].u[0]);  // 000BB3CF movss [esp], xmm3
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000BB3D4 movaps xmm3, [esp]
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 000BB3D8 movmskps edx, xmm3
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 000BB3DB xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 000BB3E1 jz 0x000BB3F1
        c.xmm[3] = c.xmm[1];  // 000BB3E3 movaps xmm3, xmm1
        { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000BB3E6 shufps xmm3, xmm2, 0x50
        { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000BB3EA shufps xmm3, xmm2, 0xE8
        c.xmm[2] = c.xmm[3];  // 000BB3EE movaps xmm2, xmm3
    }
    c.xmm[3] = c.xmm[1];  // 000BB3F1 movaps xmm3, xmm1
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BB3F4 movaps [esp], xmm0
    { c.xmm[3].u[0] = sse_cmp(c.xmm[3].f[0], c.xmm[0].f[0], 2); }  // 000BB3F8 cmpss xmm3, xmm0, 0x02
    W32(c.esp, c.xmm[3].u[0]);  // 000BB3FD movss [esp], xmm3
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000BB402 movaps xmm3, [esp]
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 000BB406 movmskps edx, xmm3
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 000BB409 xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 000BB40F jz 0x000BB41F
        c.xmm[3] = c.xmm[1];  // 000BB411 movaps xmm3, xmm1
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000BB414 shufps xmm3, xmm0, 0x50
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000BB418 shufps xmm3, xmm0, 0xE8
        c.xmm[0] = c.xmm[3];  // 000BB41C movaps xmm0, xmm3
    }
    c.xmm[3] = c.xmm[1];  // 000BB41F movaps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 000BB422 cmpps xmm3, xmm2, 0x01
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 000BB426 movmskps edx, xmm3
    if (((c.edx & 0xFF) & 0x2u) != 0) {  // 000BB42C jz 0x000BB43C
        c.xmm[3] = c.xmm[2];  // 000BB42E movaps xmm3, xmm2
        { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000BB431 shufps xmm3, xmm1, 0x50
        { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000BB435 shufps xmm3, xmm2, 0xE8
        c.xmm[2] = c.xmm[3];  // 000BB439 movaps xmm2, xmm3
    }
    c.xmm[3] = c.xmm[0];  // 000BB43C movaps xmm3, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 000BB43F cmpps xmm3, xmm1, 0x01
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 000BB443 movmskps edx, xmm3
    if (((c.edx & 0xFF) & 0x2u) != 0) {  // 000BB449 jz 0x000BB459
        c.xmm[3] = c.xmm[0];  // 000BB44B movaps xmm3, xmm0
        { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000BB44E shufps xmm3, xmm1, 0x50
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000BB452 shufps xmm3, xmm0, 0xE8
        c.xmm[0] = c.xmm[3];  // 000BB456 movaps xmm0, xmm3
    }
    c.xmm[3] = c.xmm[1];  // 000BB459 movaps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 000BB45C cmpps xmm3, xmm2, 0x01
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 000BB460 movmskps edx, xmm3
    if (((c.edx & 0xFF) & 0x4u) != 0) {  // 000BB466 jz 0x000BB473
        c.xmm[3] = c.xmm[1];  // 000BB468 movaps xmm3, xmm1
        { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[3]; c.xmm[3].u[3] = b.u[3]; }  // 000BB46B shufps xmm3, xmm2, 0xFA
        { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[2]; }  // 000BB46F shufps xmm2, xmm3, 0x84
    }
    c.xmm[3] = c.xmm[0];  // 000BB473 movaps xmm3, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 000BB476 cmpps xmm3, xmm1, 0x01
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 000BB47A movmskps edx, xmm3
    if (((c.edx & 0xFF) & 0x4u) != 0) {  // 000BB480 jz 0x000BB48A
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 000BB482 shufps xmm1, xmm0, 0xFA
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 000BB486 shufps xmm0, xmm1, 0x84
    }
    c.eax = c.eax + 0xCu;  // 000BB48A add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 000BB48D dec ecx
    if (c.ecx != 0) goto loc_000BB3C0;  // 000BB48E jnz 0x000BB3C0
loc_000BB494:
    LoadSS(c, 1, R32(0x83EB24u));  // 000BB494 movss xmm1, dword ptr [0x0083EB24]
    c.ecx = R32(c.ebp + 0x14u);  // 000BB49C mov ecx, [ebp+0x14]
    c.xmm[3] = c.xmm[2];  // 000BB49F movaps xmm3, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 000BB4A2 addps xmm3, xmm0
    c.eax = c.esp;  // 000BB4A5 lea eax, [esp]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000BB4A8 shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000BB4AC mulps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BB4AF movups [eax], xmm1
    c.edx = R32(c.esp);  // 000BB4B2 mov edx, [esp]
    c.eax = R32(c.esp + 0x4u);  // 000BB4B5 mov eax, [esp+0x04]
    W32(c.ecx, c.edx);  // 000BB4B9 mov [ecx], edx
    c.edx = R32(c.esp + 0x8u);  // 000BB4BB mov edx, [esp+0x08]
    W32(c.ecx + 0x4u, c.eax);  // 000BB4BF mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 000BB4C2 mov [ecx+0x08], edx
    c.ecx = R32(c.ebp + 0x10u);  // 000BB4C5 mov ecx, [ebp+0x10]
    c.eax = c.esp;  // 000BB4C8 lea eax, [esp]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BB4CB subps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000BB4CE movups [eax], xmm0
    c.edx = R32(c.esp);  // 000BB4D1 mov edx, [esp]
    c.eax = R32(c.esp + 0x4u);  // 000BB4D4 mov eax, [esp+0x04]
    W32(c.ecx, c.edx);  // 000BB4D8 mov [ecx], edx
    c.edx = R32(c.esp + 0x8u);  // 000BB4DA mov edx, [esp+0x08]
    W32(c.ecx + 0x4u, c.eax);  // 000BB4DE mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 000BB4E1 mov [ecx+0x08], edx
    c.esp = c.ebp;  // 000BB4E4 mov esp, ebp
    c.ebp = Pop(c);  // 000BB4E6 pop ebp
    return Ret(c);  // 000BB4E7 ret
}

// Phys_GetVelocityAtLocalPoint (000BBB90): the velocity at a body-local point: the rows built (0xBB4F0), the point turned by them and the angular velocity crossed with it, plus the linear one
void Phys_GetVelocityAtLocalPoint(X86Context& c) {
    Push(c, c.ebp);  // 000BBB90 push ebp
    c.ebp = c.esp;  // 000BBB91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BBB93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 000BBB96 sub esp, 0x44
    c.eax = R32(c.ebp + 0x14u);  // 000BBB99 mov eax, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 000BBB9C mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 000BBB9F push ebx
    c.ebx = R32(c.ebp + 0x1Cu);  // 000BBBA0 mov ebx, [ebp+0x1C]
    Push(c, c.esi);  // 000BBBA3 push esi
    c.esi = R32(c.ebp + 0xCu);  // 000BBBA4 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 000BBBA7 push edi
    c.edi = R32(c.ebp + 0x18u);  // 000BBBA8 mov edi, [ebp+0x18]
    Push(c, c.ebx);  // 000BBBAB push ebx
    Push(c, c.edi);  // 000BBBAC push edi
    Push(c, c.eax);  // 000BBBAD push eax
    Push(c, c.esi);  // 000BBBAE push esi
    Push(c, c.ecx);  // 000BBBAF push ecx
    CallAt(c, 0x000BB4F0, 0x000BBBB5);  // 000BBBB0 call 0x000BB4F0
    c.edx = R32(c.ebp + 0x10u);  // 000BBBB5 mov edx, [ebp+0x10]
    c.eax = R32(c.edx);  // 000BBBB8 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000BBBBA mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 000BBBBD mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 000BBBC1 mov eax, [edx+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 000BBBC4 mov [esp+0x28], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000BBBC8 mov ecx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 000BBBCB mov [esp+0x2C], eax
    c.edx = c.esi;  // 000BBBCF mov edx, esi
    c.eax = R32(c.edx);  // 000BBBD1 mov eax, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000BBBD3 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000BBBD7 mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BBBDA movaps xmm0, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 000BBBDF mov [esp+0x34], eax
    c.eax = R32(c.edx + 0x8u);  // 000BBBE3 mov eax, [edx+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 000BBBE6 mov [esp+0x38], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000BBBEA mov ecx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 000BBBED mov [esp+0x3C], eax
    c.edx = c.esi + 0x10u;  // 000BBBF1 lea edx, [esi+0x10]
    c.eax = R32(c.edx);  // 000BBBF4 mov eax, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 000BBBF6 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000BBBFA mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.eax);  // 000BBBFD mov [esp+0x44], eax
    c.eax = R32(c.edx + 0x8u);  // 000BBC01 mov eax, [edx+0x08]
    c.xmm[1] = c.xmm[0];  // 000BBC04 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000BBC07 shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x48u, c.ecx);  // 000BBC0B mov [esp+0x48], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000BBC0F mov ecx, [edx+0x0C]
    c.esp = c.esp + 0x14u;  // 000BBC12 add esp, 0x14
    c.esi = c.esi + 0x20u;  // 000BBC15 add esi, 0x20
    c.edx = R32(c.esi);  // 000BBC18 mov edx, [esi]
    W32(c.esp + 0x38u, c.eax);  // 000BBC1A mov [esp+0x38], eax
    c.eax = R32(c.esi + 0x4u);  // 000BBC1E mov eax, [esi+0x04]
    c.xmm[2] = c.xmm[1];  // 000BBC21 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BBC24 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000BBC29 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000BBC2C movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BBC2F shufps xmm2, xmm0, 0x55
    W32(c.esp + 0x3Cu, c.ecx);  // 000BBC33 mov [esp+0x3C], ecx
    c.ecx = R32(c.esi + 0x8u);  // 000BBC37 mov ecx, [esi+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000BBC3A movaps xmm3, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000BBC3F mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000BBC42 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000BBC45 shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x40u, c.edx);  // 000BBC49 mov [esp+0x40], edx
    c.edx = R32(c.esi + 0xCu);  // 000BBC4D mov edx, [esi+0x0C]
    W32(c.esp + 0x44u, c.eax);  // 000BBC50 mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.ecx);  // 000BBC54 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 000BBC58 mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BBC5C movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BBC61 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BBC64 addps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BBC67 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BBC6A movaps xmm0, [ebx]
    c.xmm[2] = c.xmm[0];  // 000BBC6D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000BBC70 shufps xmm2, xmm0, 0xC9
    c.eax = c.edi;  // 000BBC74 mov eax, edi
    c.ecx = R32(c.eax);  // 000BBC76 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000BBC78 mov edx, [eax+0x04]
    c.xmm[3] = c.xmm[1];  // 000BBC7B movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 000BBC7E shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BBC82 mulps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BBC85 mulps xmm2, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000BBC88 subps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000BBC8B shufps xmm0, xmm0, 0xC9
    W32(c.esp + 0x40u, c.ecx);  // 000BBC8F mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 000BBC93 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x8u);  // 000BBC97 mov ecx, [eax+0x08]
    c.edx = R32(c.eax + 0xCu);  // 000BBC9A mov edx, [eax+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 000BBC9D mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 000BBCA1 mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BBCA5 movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BBCAA addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BBCAD movaps [edi], xmm1
    c.edi = Pop(c);  // 000BBCB0 pop edi
    c.esi = Pop(c);  // 000BBCB1 pop esi
    c.ebx = Pop(c);  // 000BBCB2 pop ebx
    c.esp = c.ebp;  // 000BBCB3 mov esp, ebp
    c.ebp = Pop(c);  // 000BBCB5 pop ebp
    return Ret(c);  // 000BBCB6 ret
}

// PhysConstraint_UpdateLimits (000BF1B0): a constraint's limit flag (8 at +0x9C) set when its inverse-mass span is outside the limits, the limit impulses written out, then PhysConstraint_CheckLimit or PhysConstraint_CheckMassRatio on its bodies
void PhysConstraint_UpdateLimits(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(0x83ECA0u));  // 000BF1B0 movss xmm0, dword ptr [0x0083ECA0]
    Push(c, c.ebx);  // 000BF1B8 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000BF1B9 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 000BF1BD push ebp
    Push(c, c.esi);  // 000BF1BE push esi
    c.esi = c.ecx;  // 000BF1BF mov esi, ecx
    LoadSS(c, 1, R32(c.esi + 0x94u));  // 000BF1C1 movss xmm1, dword ptr [esi+0x94]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x90u);  // 000BF1C9 subss xmm1, [esi+0x90]
    LoadSS(c, 2, R32(c.esi + 0x78u));  // 000BF1D1 movss xmm2, dword ptr [esi+0x78]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000BF1D6 divss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x70u));  // 000BF1DA movss xmm1, dword ptr [esi+0x70]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000BF1DF addss xmm1, xmm0
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.edi);  // 000BF1E6 push edi
    c.edi = R32(c.esp + 0x18u);  // 000BF1E7 mov edi, [esp+0x18]
    if (!(fa > fb)) goto loc_000BF23F;  // 000BF1EB jbe 0x000BF23F
    LoadSS(c, 1, R32(c.esi + 0x74u));  // 000BF1ED movss xmm1, dword ptr [esi+0x74]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000BF1F2 subss xmm1, xmm0
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_000BF23F;  // 000BF1F9 jbe 0x000BF23F
    c.eax = R32(c.esi + 0x9Cu);  // 000BF1FB mov eax, [esi+0x9C]
    LoadSS(c, 0, R32(c.esi + 0x80u));  // 000BF201 movss xmm0, dword ptr [esi+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x84u);  // 000BF209 subss xmm0, [esi+0x84]
    LoadSS(c, 1, R32(c.esi + 0x84u));  // 000BF211 movss xmm1, dword ptr [esi+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000BF219 mulss xmm1, xmm0
    c.eax = c.eax | 0x8u;  // 000BF21D or eax, 0x08
    W32(c.esi + 0x9Cu, c.eax);  // 000BF220 mov [esi+0x9C], eax
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi);  // 000BF226 addss xmm1, [edi]
    W32(c.edi, c.xmm[1].u[0]);  // 000BF22A movss [edi], xmm1
    c.xmm[1] = c.xmm[0];  // 000BF22E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000BF231 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx);  // 000BF235 addss xmm1, [ebx]
    W32(c.ebx, c.xmm[1].u[0]);  // 000BF239 movss [ebx], xmm1
    goto loc_000BF246;  // 000BF23D jmp 0x000BF246
loc_000BF23F:
    W32(c.esi + 0x9Cu, R32(c.esi + 0x9Cu) & 0xFFFFFFF7u);  // 000BF23F and dword ptr [esi+0x9C], 0xFFFFFFF7
loc_000BF246:
    c.ebp = R32(c.esi + 0xB0u);  // 000BF246 mov ebp, [esi+0xB0]
    if (c.ebp != 0) {  // 000BF24E jz 0x000BF321
        c.eax = R32(c.esi + 0xB4u);  // 000BF254 mov eax, [esi+0xB4]
        if (c.eax == 0) {  // 000BF25C jnz 0x000BF26E
            Push(c, c.edi);  // 000BF25E push edi
            Push(c, c.ebx);  // 000BF25F push ebx
            c.ecx = c.ebp;  // 000BF260 mov ecx, ebp
            CallAt(c, 0x000BEE70, 0x000BF267);  // 000BF262 call 0x000BEE70
            c.edi = Pop(c);  // 000BF267 pop edi
            c.esi = Pop(c);  // 000BF268 pop esi
            c.ebp = Pop(c);  // 000BF269 pop ebp
            c.ebx = Pop(c);  // 000BF26A pop ebx
            return Ret(c, 0x8);  // 000BF26B ret 0x08
        }
        c.ecx = c.esi;  // 000BF26E mov ecx, esi
        CallAt(c, 0x000BEF70, 0x000BF275);  // 000BF270 call 0x000BEF70
        if ((c.eax & 0xFF) != 0) {  // 000BF277 jz 0x000BF302
            c.eax = R32(c.ebp + 0x8Cu);  // 000BF27D mov eax, [ebp+0x8C]
            c.ecx = 0x8u;  // 000BF283 mov ecx, 0x08
            c.eax = c.eax | c.ecx;  // 000BF288 or eax, ecx
            W32(c.ebp + 0x8Cu, c.eax);  // 000BF28A mov [ebp+0x8C], eax
            c.eax = R32(c.esi + 0xB0u);  // 000BF290 mov eax, [esi+0xB0]
            LoadSS(c, 0, R32(c.eax + 0x70u));  // 000BF296 movss xmm0, dword ptr [eax+0x70]
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x74u);  // 000BF29B subss xmm0, [eax+0x74]
            LoadSS(c, 1, R32(c.eax + 0x74u));  // 000BF2A0 movss xmm1, dword ptr [eax+0x74]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000BF2A5 mulss xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi);  // 000BF2A9 addss xmm1, [edi]
            W32(c.edi, c.xmm[1].u[0]);  // 000BF2AD movss [edi], xmm1
            c.xmm[1] = c.xmm[0];  // 000BF2B1 movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000BF2B4 mulss xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx);  // 000BF2B8 addss xmm1, [ebx]
            W32(c.ebx, c.xmm[1].u[0]);  // 000BF2BC movss [ebx], xmm1
            c.eax = R32(c.esi + 0xB4u);  // 000BF2C0 mov eax, [esi+0xB4]
            W32(c.eax + 0x8Cu, R32(c.eax + 0x8Cu) | c.ecx);  // 000BF2C6 or [eax+0x8C], ecx
            c.esi = R32(c.esi + 0xB4u);  // 000BF2CC mov esi, [esi+0xB4]
            LoadSS(c, 0, R32(c.esi + 0x70u));  // 000BF2D2 movss xmm0, dword ptr [esi+0x70]
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x74u);  // 000BF2D7 subss xmm0, [esi+0x74]
            c.xmm[1] = c.xmm[0];  // 000BF2DC movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x74u);  // 000BF2DF mulss xmm1, [esi+0x74]
            c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi);  // 000BF2E4 addss xmm1, [edi]
            W32(c.edi, c.xmm[1].u[0]);  // 000BF2E8 movss [edi], xmm1
            c.edi = Pop(c);  // 000BF2EC pop edi
            c.esi = Pop(c);  // 000BF2ED pop esi
            c.xmm[1] = c.xmm[0];  // 000BF2EE movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000BF2F1 mulss xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx);  // 000BF2F5 addss xmm1, [ebx]
            c.ebp = Pop(c);  // 000BF2F9 pop ebp
            W32(c.ebx, c.xmm[1].u[0]);  // 000BF2FA movss [ebx], xmm1
            c.ebx = Pop(c);  // 000BF2FE pop ebx
            return Ret(c, 0x8);  // 000BF2FF ret 0x08
        }
        c.edx = R32(c.ebp + 0x8Cu);  // 000BF302 mov edx, [ebp+0x8C]
        c.eax = 0xFFFFFFF7u;  // 000BF308 mov eax, 0xFFFFFFF7
        c.edx = c.edx & c.eax;  // 000BF30D and edx, eax
        W32(c.ebp + 0x8Cu, c.edx);  // 000BF30F mov [ebp+0x8C], edx
        c.esi = R32(c.esi + 0xB4u);  // 000BF315 mov esi, [esi+0xB4]
        W32(c.esi + 0x8Cu, R32(c.esi + 0x8Cu) & c.eax);  // 000BF31B and [esi+0x8C], eax
    }
    c.edi = Pop(c);  // 000BF321 pop edi
    c.esi = Pop(c);  // 000BF322 pop esi
    c.ebp = Pop(c);  // 000BF323 pop ebp
    c.ebx = Pop(c);  // 000BF324 pop ebx
    return Ret(c, 0x8);  // 000BF325 ret 0x08
}

// PhysContact_ApplyImpulseToBodies (000BFC20): an impulse vector applied to a contact's first body (+0x130) and, negated, to the second (+0x134, when set): linear by the inverse mass, angular through the contact's rows (+0x30 to +0x80)
void PhysContact_ApplyImpulseToBodies(X86Context& c) {
    Push(c, c.ebp);  // 000BFC20 push ebp
    c.ebp = c.esp;  // 000BFC21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BFC23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 000BFC26 sub esp, 0x18
    c.eax = R32(c.ecx + 0x130u);  // 000BFC29 mov eax, [ecx+0x130]
    LoadSS(c, 0, R32(c.eax + 0x30u));  // 000BFC2F movss xmm0, dword ptr [eax+0x30]
    c.edx = R32(c.ebp + 0x8u);  // 000BFC34 mov edx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFC37 movaps xmm1, [edx]
    Push(c, c.esi);  // 000BFC3A push esi
    c.eax = c.eax + 0x10u;  // 000BFC3B add eax, 0x10
    Push(c, c.edi);  // 000BFC3E push edi
    c.esi = c.eax;  // 000BFC3F mov esi, eax
    c.edi = R32(c.esi);  // 000BFC41 mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 000BFC43 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 000BFC47 mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000BFC4A mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 000BFC4E mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000BFC51 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 000BFC54 mov [esp+0x1C], esi
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BFC58 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFC5C mulps xmm0, xmm1
    W32(c.esp + 0x18u, c.edi);  // 000BFC5F mov [esp+0x18], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFC63 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BFC68 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFC6B movaps [eax], xmm1
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFC6E movaps xmm0, [edx]
    c.eax = R32(c.ecx + 0x130u);  // 000BFC71 mov eax, [ecx+0x130]
    c.xmm[1] = c.xmm[0];  // 000BFC77 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BFC7A shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[1];  // 000BFC7E movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFC81 movaps xmm1, [ecx+0x70]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000BFC85 mulps xmm1, xmm2
    c.eax = c.eax + 0x20u;  // 000BFC88 add eax, 0x20
    c.xmm[2] = c.xmm[0];  // 000BFC8B movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BFC8E shufps xmm2, xmm0, 0x55
    c.esi = c.eax;  // 000BFC92 mov esi, eax
    c.edi = R32(c.esi);  // 000BFC94 mov edi, [esi]
    c.xmm[3] = c.xmm[2];  // 000BFC96 movaps xmm3, xmm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BFC99 movaps xmm2, [ecx+0x50]
    W32(c.esp + 0x10u, c.edi);  // 000BFC9D mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 000BFCA1 mov edi, [esi+0x04]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BFCA4 mulps xmm2, xmm3
    c.xmm[3] = c.xmm[0];  // 000BFCA7 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000BFCAA shufps xmm3, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFCAE movaps xmm0, [ecx+0x30]
    W32(c.esp + 0x14u, c.edi);  // 000BFCB2 mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 000BFCB6 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000BFCB9 mov esi, [esi+0x0C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFCBC mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BFCBF addps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BFCC2 addps xmm0, xmm1
    W32(c.esp + 0x18u, c.edi);  // 000BFCC5 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.esi);  // 000BFCC9 mov [esp+0x1C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFCCD movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000BFCD2 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFCD5 movaps [eax], xmm1
    c.eax = R32(c.ecx + 0x134u);  // 000BFCD8 mov eax, [ecx+0x134]
    if (c.eax != 0) {  // 000BFCE0 jz 0x000BFD4A
        { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFCE2 movaps xmm1, [edx]
        LoadSS(c, 0, R32(c.eax + 0x30u));  // 000BFCE5 movss xmm0, dword ptr [eax+0x30]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000BFCEA shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFCEE mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFCF1 movaps xmm1, [eax+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFCF5 subps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFCF8 movaps [eax+0x10], xmm1
        { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFCFC movaps xmm0, [edx]
        c.xmm[1] = c.xmm[0];  // 000BFCFF movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BFD02 shufps xmm1, xmm0, 0xAA
        c.xmm[2] = c.xmm[1];  // 000BFD06 movaps xmm2, xmm1
        { uint32_t ea = (uint32_t)(c.ecx + 0x80u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFD09 movaps xmm1, [ecx+0x80]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000BFD10 mulps xmm1, xmm2
        c.xmm[2] = c.xmm[0];  // 000BFD13 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BFD16 shufps xmm2, xmm0, 0x55
        c.xmm[3] = c.xmm[2];  // 000BFD1A movaps xmm3, xmm2
        { uint32_t ea = (uint32_t)(c.ecx + 0x60u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BFD1D movaps xmm2, [ecx+0x60]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BFD21 mulps xmm2, xmm3
        c.xmm[3] = c.xmm[0];  // 000BFD24 movaps xmm3, xmm0
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000BFD27 shufps xmm3, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.ecx + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFD2B movaps xmm0, [ecx+0x40]
        c.ecx = R32(c.ecx + 0x134u);  // 000BFD2F mov ecx, [ecx+0x134]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFD35 mulps xmm0, xmm3
        c.ecx = c.ecx + 0x20u;  // 000BFD38 add ecx, 0x20
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BFD3B addps xmm0, xmm2
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BFD3E addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFD41 movaps xmm1, [ecx]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFD44 subps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFD47 movaps [ecx], xmm1
    }
    c.edi = Pop(c);  // 000BFD4A pop edi
    c.esi = Pop(c);  // 000BFD4B pop esi
    c.esp = c.ebp;  // 000BFD4C mov esp, ebp
    c.ebp = Pop(c);  // 000BFD4E pop ebp
    return Ret(c, 0x4);  // 000BFD4F ret 0x04
}

// PhysContact_ApplyRelativeVelocity (000BFE30): a contact's relative velocity (PhysContact_GetRelativeVelocity_3) kept, its correction along the rows built and applied to the bodies (PhysContact_ApplyImpulseToBodies)
void PhysContact_ApplyRelativeVelocity(X86Context& c) {
    Push(c, c.ebp);  // 000BFE30 push ebp
    c.ebp = c.esp;  // 000BFE31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BFE33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 000BFE36 sub esp, 0x14
    Push(c, c.ebx);  // 000BFE39 push ebx
    Push(c, c.esi);  // 000BFE3A push esi
    c.esi = c.ecx;  // 000BFE3B mov esi, ecx
    Push(c, c.edi);  // 000BFE3D push edi
    c.edi = c.esi + 0xB0u;  // 000BFE3E lea edi, [esi+0xB0]
    c.ecx = c.edi;  // 000BFE44 mov ecx, edi
    c.edx = R32(c.ecx);  // 000BFE46 mov edx, [ecx]
    c.eax = c.esi + 0xC0u;  // 000BFE48 lea eax, [esi+0xC0]
    W32(c.eax, c.edx);  // 000BFE4E mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 000BFE50 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000BFE53 mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 000BFE56 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000BFE59 mov ecx, [ecx+0x0C]
    W32(c.eax + 0x8u, c.edx);  // 000BFE5C mov [eax+0x08], edx
    c.edx = c.esp + 0x10u;  // 000BFE5F lea edx, [esp+0x10]
    W32(c.eax + 0xCu, c.ecx);  // 000BFE63 mov [eax+0x0C], ecx
    Push(c, c.edx);  // 000BFE66 push edx
    c.ecx = c.esi;  // 000BFE67 mov ecx, esi
    CallAt(c, 0x000BFB40, 0x000BFE6E);  // 000BFE69 call 0x000BFB40
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFE6E movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(c.esi + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFE71 movaps xmm0, [esi+0xD0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFE78 subps xmm1, xmm0
    c.eax = c.esi + 0x90u;  // 000BFE7B lea eax, [esi+0x90]
    c.edx = c.eax;  // 000BFE81 mov edx, eax
    c.ebx = R32(c.edx);  // 000BFE83 mov ebx, [edx]
    { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFE85 movups [edi], xmm1
    c.ecx = c.esi + 0xA0u;  // 000BFE88 lea ecx, [esi+0xA0]
    W32(c.ecx, c.ebx);  // 000BFE8E mov [ecx], ebx
    c.ebx = R32(c.edx + 0x4u);  // 000BFE90 mov ebx, [edx+0x04]
    W32(c.ecx + 0x4u, c.ebx);  // 000BFE93 mov [ecx+0x04], ebx
    c.ebx = R32(c.edx + 0x8u);  // 000BFE96 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000BFE99 mov edx, [edx+0x0C]
    W32(c.ecx + 0x8u, c.ebx);  // 000BFE9C mov [ecx+0x08], ebx
    W32(c.ecx + 0xCu, c.edx);  // 000BFE9F mov [ecx+0x0C], edx
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFEA2 movaps xmm0, [edi]
    c.xmm[1] = c.xmm[0];  // 000BFEA5 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000BFEA8 shufps xmm1, xmm0, 0xAA
    c.xmm[0] = c.xmm[1];  // 000BFEAC movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esi + 0x110u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFEAF movaps xmm1, [esi+0x110]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000BFEB6 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFEB9 movaps xmm0, [edi]
    c.xmm[2] = c.xmm[0];  // 000BFEBC movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000BFEBF shufps xmm2, xmm0, 0x55
    c.xmm[0] = c.xmm[2];  // 000BFEC3 movaps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esi + 0x100u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000BFEC6 movaps xmm2, [esi+0x100]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BFECD mulps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFED0 movaps xmm0, [edi]
    c.xmm[3] = c.xmm[0];  // 000BFED3 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000BFED6 shufps xmm3, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esi + 0xF0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFEDA movaps xmm0, [esi+0xF0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFEE1 mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BFEE4 addps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000BFEE7 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFEEA movaps xmm1, [eax]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFEED subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFEF0 movaps [eax], xmm1
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFEF3 movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(c.esi + 0xA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000BFEF6 movaps xmm0, [esi+0xA0]
    c.eax = c.esp + 0x10u;  // 000BFEFD lea eax, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000BFF01 subps xmm1, xmm0
    Push(c, c.eax);  // 000BFF04 push eax
    c.ecx = c.esi;  // 000BFF05 mov ecx, esi
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000BFF07 movaps [esp+0x14], xmm1
    CallAt(c, 0x000BFC20, 0x000BFF11);  // 000BFF0C call 0x000BFC20
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000BFF11 movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esi + 0x120u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000BFF16 movaps xmm3, [esi+0x120]
    c.eax = R32(c.ebp + 0x8u);  // 000BFF1D mov eax, [ebp+0x08]
    c.xmm[0] = c.xmm[1];  // 000BFF20 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFF23 mulps xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000BFF26 mulss xmm1, xmm3
    c.xmm[2] = c.xmm[0];  // 000BFF2A movaps xmm2, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000BFF2D mulps xmm2, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000BFF30 mulps xmm0, xmm0
    c.xmm[3] = c.xmm[1];  // 000BFF33 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 000BFF36 mulss xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[0]; }  // 000BFF3A shufps xmm3, xmm0, 0x10
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000BFF3E shufps xmm3, xmm2, 0xA8
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000BFF42 movaps [esp+0x10], xmm3
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000BFF47 movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] > F(c.eax)) {  // 000BFF50 jbe 0x000BFF56
        W32(c.eax, c.xmm[0].u[0]);  // 000BFF52 movss [eax], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000BFF56 movss xmm0, dword ptr [esp+0x14]
    if (c.xmm[0].f[0] > F(c.eax)) {  // 000BFF5F jbe 0x000BFF65
        W32(c.eax, c.xmm[0].u[0]);  // 000BFF61 movss [eax], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000BFF65 movss xmm0, dword ptr [esp+0x18]
    if (c.xmm[0].f[0] > F(c.eax)) {  // 000BFF6E jbe 0x000BFF74
        W32(c.eax, c.xmm[0].u[0]);  // 000BFF70 movss [eax], xmm0
    }
    c.edi = Pop(c);  // 000BFF74 pop edi
    c.esi = Pop(c);  // 000BFF75 pop esi
    c.ebx = Pop(c);  // 000BFF76 pop ebx
    c.esp = c.ebp;  // 000BFF77 mov esp, ebp
    c.ebp = Pop(c);  // 000BFF79 pop ebp
    return Ret(c, 0x4);  // 000BFF7A ret 0x04
}

// PhysConstraint_SolveLimitRow (000C0080): a constraint's limit row solved: the impulse from the normal velocity (PhysContact_GetNormalVelocity), clamped (PhysConstraint_ClampImpulse) and applied (PhysConstraint_ApplyImpulse), the squared change kept, then each body's restitution (PhysContact_SolveRestitutionImpulse)
void PhysConstraint_SolveLimitRow(X86Context& c) {
    Push(c, c.ecx);  // 000C0080 push ecx
    Push(c, c.ebx);  // 000C0081 push ebx
    Push(c, c.esi);  // 000C0082 push esi
    Push(c, c.edi);  // 000C0083 push edi
    c.edi = c.ecx;  // 000C0084 mov edi, ecx
    c.eax = R32(c.edi + 0x80u);  // 000C0086 mov eax, [edi+0x80]
    c.esi = c.edi + 0x10u;  // 000C008C lea esi, [edi+0x10]
    c.ecx = c.esi;  // 000C008F mov ecx, esi
    W32(c.esi + 0x74u, c.eax);  // 000C0091 mov [esi+0x74], eax
    CallAt(c, 0x000BF880, 0x000C0099);  // 000C0094 call 0x000BF880
    x87_push(c, double(F(c.esi + 0x80u)));  // 000C0099 fld [esi+0x80]
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000C009F fmul [esi+0x68]
    c.ecx = R32(c.esi + 0x68u);  // 000C00A2 mov ecx, [esi+0x68]
    Push(c, c.ecx);  // 000C00A5 push ecx
    W32(c.esi + 0x6Cu, c.ecx);  // 000C00A6 mov [esi+0x6C], ecx
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000C00A9 faddp st1, st0
    c.ecx = c.esi;  // 000C00AB mov ecx, esi
    { uint32_t ea = (uint32_t)(c.esi + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000C00AD fsub [esi+0x78]
    { uint32_t ea = (uint32_t)(c.esi + 0x70u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000C00B0 fst [esi+0x70]
    { uint32_t ea = (uint32_t)(c.esi + 0x84u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000C00B3 fdiv [esi+0x84]
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 000C00B9 fsubr [esi+0x68]
    FstpF(c, c.esp);  // 000C00BC fstp [esp]
    CallAt(c, 0x000BEF00, 0x000C00C4);  // 000C00BF call 0x000BEF00
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000C00C4 fst [esi+0x68]
    c.edx = c.esp + 0xCu;  // 000C00C7 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esi + 0x6Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000C00CB fsub [esi+0x6C]
    Push(c, c.edx);  // 000C00CE push edx
    c.ecx = c.esi;  // 000C00CF mov ecx, esi
    FstpF(c, c.esp + 0x10u);  // 000C00D1 fstp [esp+0x10]
    CallAt(c, 0x000BF960, 0x000C00DA);  // 000C00D5 call 0x000BF960
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 000C00DA movss xmm0, dword ptr [esi+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x6Cu);  // 000C00DF subss xmm0, [esi+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x84u);  // 000C00E4 mulss xmm0, [esi+0x84]
    c.ebx = R32(c.esp + 0x14u);  // 000C00EC mov ebx, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 000C00F0 mulss xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.ebx)) {  // 000C00F7 jbe 0x000C00FD
        W32(c.ebx, c.xmm[0].u[0]);  // 000C00F9 movss [ebx], xmm0
    }
    c.ecx = R32(c.edi + 0xB0u);  // 000C00FD mov ecx, [edi+0xB0]
    if (c.ecx == 0) goto loc_000C01CA;  // 000C0105 jz 0x000C01CA
    c.eax = R32(c.edi + 0xB4u);  // 000C010B mov eax, [edi+0xB4]
    SetLow8(c.eax, (c.eax == 0) ? 1u : 0u);  // 000C0113 setz al
    Push(c, c.eax);  // 000C0116 push eax
    Push(c, c.ebx);  // 000C0117 push ebx
    CallAt(c, 0x000BFA50, 0x000C011D);  // 000C0118 call 0x000BFA50
    c.esi = R32(c.edi + 0xB4u);  // 000C011D mov esi, [edi+0xB4]
    if (c.esi == 0) goto loc_000C01CA;  // 000C0125 jz 0x000C01CA
    c.ecx = R32(c.esi + 0x70u);  // 000C012B mov ecx, [esi+0x70]
    W32(c.esi + 0x74u, c.ecx);  // 000C012E mov [esi+0x74], ecx
    c.ecx = c.esi;  // 000C0131 mov ecx, esi
    CallAt(c, 0x000BF880, 0x000C0138);  // 000C0133 call 0x000BF880
    x87_push(c, double(F(c.esi + 0x80u)));  // 000C0138 fld [esi+0x80]
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000C013E fmul [esi+0x68]
    c.edx = R32(c.esi + 0x68u);  // 000C0141 mov edx, [esi+0x68]
    Push(c, c.ecx);  // 000C0144 push ecx
    c.ecx = c.esi;  // 000C0145 mov ecx, esi
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000C0147 faddp st1, st0
    W32(c.esi + 0x6Cu, c.edx);  // 000C0149 mov [esi+0x6C], edx
    { uint32_t ea = (uint32_t)(c.esi + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000C014C fsub [esi+0x78]
    { uint32_t ea = (uint32_t)(c.esi + 0x70u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000C014F fst [esi+0x70]
    { uint32_t ea = (uint32_t)(c.esi + 0x84u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 000C0152 fdiv [esi+0x84]
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 000C0158 fsubr [esi+0x68]
    FstpF(c, c.esp);  // 000C015B fstp [esp]
    CallAt(c, 0x000BEF00, 0x000C0163);  // 000C015E call 0x000BEF00
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000C0163 fst [esi+0x68]
    c.eax = c.esp + 0x14u;  // 000C0166 lea eax, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esi + 0x6Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000C016A fsub [esi+0x6C]
    Push(c, c.eax);  // 000C016D push eax
    c.ecx = c.esi;  // 000C016E mov ecx, esi
    FstpF(c, c.esp + 0x18u);  // 000C0170 fstp [esp+0x18]
    CallAt(c, 0x000BF960, 0x000C0179);  // 000C0174 call 0x000BF960
    c.ecx = c.edi;  // 000C0179 mov ecx, edi
    CallAt(c, 0x000C0000, 0x000C0180);  // 000C017B call 0x000C0000
    c.eax = R32(c.edi + 0xB0u);  // 000C0180 mov eax, [edi+0xB0]
    LoadSS(c, 0, R32(c.eax + 0x68u));  // 000C0186 movss xmm0, dword ptr [eax+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x6Cu);  // 000C018B subss xmm0, [eax+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x84u);  // 000C0190 mulss xmm0, [eax+0x84]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 000C0198 mulss xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.ebx)) {  // 000C019F jbe 0x000C01A5
        W32(c.ebx, c.xmm[0].u[0]);  // 000C01A1 movss [ebx], xmm0
    }
    c.edi = R32(c.edi + 0xB4u);  // 000C01A5 mov edi, [edi+0xB4]
    LoadSS(c, 0, R32(c.edi + 0x68u));  // 000C01AB movss xmm0, dword ptr [edi+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x6Cu);  // 000C01B0 subss xmm0, [edi+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edi + 0x84u);  // 000C01B5 mulss xmm0, [edi+0x84]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 000C01BD mulss xmm0, xmm0
    if (!(c.xmm[0].f[0] > F(c.ebx))) goto loc_000C01CA;  // 000C01C4 jbe 0x000C01CA
    W32(c.ebx, c.xmm[0].u[0]);  // 000C01C6 movss [ebx], xmm0
loc_000C01CA:
    c.edi = Pop(c);  // 000C01CA pop edi
    c.esi = Pop(c);  // 000C01CB pop esi
    c.ebx = Pop(c);  // 000C01CC pop ebx
    c.ecx = Pop(c);  // 000C01CD pop ecx
    return Ret(c, 0x4);  // 000C01CE ret 0x04
}

// PhysBody_InertiaTimes (000C0750): a vector times a body's inertia: the diagonal (+0xB0) when the body is flagged, else its 3x3
void PhysBody_InertiaTimes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000C0750 push ebp
    c.ebp = c.esp;  // 000C0751 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C0753 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x68u;  // 000C0756 sub esp, 0x68
    c.eax = R32(c.ebp + 0xCu);  // 000C0759 mov eax, [ebp+0x0C]
    ua = uint32_t(R8(c.eax + 0x144u)); ub = 0x2u;
    Push(c, c.esi);  // 000C0763 push esi
    Push(c, c.edi);  // 000C0764 push edi
    if ((ua & ub) != 0) {  // 000C0765 jz 0x000C078A
        { uint32_t ea = (uint32_t)(c.eax + 0xB0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0767 movaps xmm0, [eax+0xB0]
        c.eax = R32(c.ebp + 0x10u);  // 000C076E mov eax, [ebp+0x10]
        c.xmm[1] = c.xmm[0];  // 000C0771 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C0774 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0778 movaps xmm0, [eax]
        c.eax = R32(c.ebp + 0x8u);  // 000C077B mov eax, [ebp+0x08]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C077E mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C0781 movups [eax], xmm0
        c.edi = Pop(c);  // 000C0784 pop edi
        c.esi = Pop(c);  // 000C0785 pop esi
        c.esp = c.ebp;  // 000C0786 mov esp, ebp
        c.ebp = Pop(c);  // 000C0788 pop ebp
        return Ret(c);  // 000C0789 ret
    }
    c.ecx = c.eax + 0xB0u;  // 000C078A lea ecx, [eax+0xB0]
    c.edx = R32(c.ecx);  // 000C0790 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 000C0792 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C0796 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000C0799 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C079D mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C07A0 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000C07A3 mov [esp+0x1C], ecx
    W32(c.esp + 0x18u, c.edx);  // 000C07A7 mov [esp+0x18], edx
    c.edx = R32(c.ebp + 0x10u);  // 000C07AB mov edx, [ebp+0x10]
    c.esi = c.eax;  // 000C07AE mov esi, eax
    c.ecx = 0xCu;  // 000C07B0 mov ecx, 0x0C
    c.edi = c.esp + 0x40u;  // 000C07B5 lea edi, [esp+0x40]
    x86_rep_movs(c, kernel::g_base, 4);  // 000C07B9 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000C07BB movaps xmm4, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C07C0 movaps xmm3, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C07C5 movaps xmm1, [esp+0x60]
    c.xmm[0] = c.xmm[3];  // 000C07CA movaps xmm0, xmm3
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000C07CD shufps xmm0, xmm4, 0x44
    c.xmm[2] = c.xmm[0];  // 000C07D1 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000C07D4 shufps xmm0, xmm1, 0x5D
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000C07D8 shufps xmm2, xmm1, 0x08
    { X86Xmm a = c.xmm[3], b = c.xmm[4]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000C07DC shufps xmm3, xmm4, 0xEE
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000C07E0 movaps xmm4, [esp+0x10]
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000C07E5 shufps xmm3, xmm1, 0xA8
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C07E9 movaps xmm1, [edx]
    c.ecx = c.eax;  // 000C07EC mov ecx, eax
    c.edx = R32(c.ecx);  // 000C07EE mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 000C07F0 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C07F4 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000C07F7 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C07FB mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C07FE mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 000C0801 mov [esp+0x38], edx
    c.edx = c.eax + 0x10u;  // 000C0805 lea edx, [eax+0x10]
    W32(c.esp + 0x3Cu, c.ecx);  // 000C0808 mov [esp+0x3C], ecx
    c.ecx = R32(c.edx);  // 000C080C mov ecx, [edx]
    c.xmm[5] = c.xmm[1];  // 000C080E movaps xmm5, xmm1
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 000C0811 shufps xmm5, xmm1, 0xAA
    W32(c.esp + 0x20u, c.ecx);  // 000C0815 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000C0819 mov ecx, [edx+0x04]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000C081C mulps xmm3, xmm5
    c.xmm[5] = c.xmm[1];  // 000C081F movaps xmm5, xmm1
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000C0822 shufps xmm5, xmm1, 0x55
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0826 mulps xmm0, xmm5
    W32(c.esp + 0x24u, c.ecx);  // 000C0829 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000C082D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000C0830 mov edx, [edx+0x0C]
    c.xmm[5] = c.xmm[1];  // 000C0833 movaps xmm5, xmm1
    c.eax = c.eax + 0x20u;  // 000C0836 add eax, 0x20
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 000C0839 shufps xmm5, xmm1, 0x00
    W32(c.esp + 0x28u, c.ecx);  // 000C083D mov [esp+0x28], ecx
    c.ecx = R32(c.eax);  // 000C0841 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 000C0843 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 000C0847 mov edx, [eax+0x04]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000C084A mulps xmm2, xmm5
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000C084D addps xmm2, xmm0
    W32(c.esp + 0x10u, c.ecx);  // 000C0850 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000C0854 mov ecx, [eax+0x08]
    c.xmm[0] = c.xmm[2];  // 000C0857 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C085A addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C085D movaps xmm3, [esp+0x20]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0862 mulps xmm0, xmm4
    W32(c.esp + 0x14u, c.edx);  // 000C0865 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000C0869 mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x8u);  // 000C086C mov eax, [ebp+0x08]
    c.xmm[1] = c.xmm[0];  // 000C086F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000C0872 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x18u, c.ecx);  // 000C0876 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000C087A mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000C087E movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000C0883 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000C0886 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000C0889 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000C088D mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000C0890 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C0893 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0897 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C089C mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C089F addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C08A2 addps xmm0, xmm2
    c.edi = Pop(c);  // 000C08A5 pop edi
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C08A6 movups [eax], xmm0
    c.esi = Pop(c);  // 000C08A9 pop esi
    c.esp = c.ebp;  // 000C08AA mov esp, ebp
    c.ebp = Pop(c);  // 000C08AC pop ebp
    return Ret(c);  // 000C08AD ret
}

// PhysBody_InertiaDivide (000C08B0): a vector divided by a body's inertia: by the diagonal (+0xB0) when the body is flagged, else through the reciprocal of its 3x3
void PhysBody_InertiaDivide(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000C08B0 push ebp
    c.ebp = c.esp;  // 000C08B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C08B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x68u;  // 000C08B6 sub esp, 0x68
    c.eax = R32(c.ebp + 0xCu);  // 000C08B9 mov eax, [ebp+0x0C]
    ua = uint32_t(R8(c.eax + 0x144u)); ub = 0x2u;
    { uint32_t ea = (uint32_t)(c.eax + 0xB0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C08C3 movaps xmm0, [eax+0xB0]
    Push(c, c.esi);  // 000C08CA push esi
    Push(c, c.edi);  // 000C08CB push edi
    if ((ua & ub) != 0) {  // 000C08CC jz 0x000C08EA
        c.eax = R32(c.ebp + 0x10u);  // 000C08CE mov eax, [ebp+0x10]
        c.xmm[1] = c.xmm[0];  // 000C08D1 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C08D4 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C08D8 movaps xmm0, [eax]
        c.eax = R32(c.ebp + 0x8u);  // 000C08DB mov eax, [ebp+0x08]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000C08DE divps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C08E1 movups [eax], xmm0
        c.edi = Pop(c);  // 000C08E4 pop edi
        c.esi = Pop(c);  // 000C08E5 pop esi
        c.esp = c.ebp;  // 000C08E6 mov esp, ebp
        c.ebp = Pop(c);  // 000C08E8 pop ebp
        return Ret(c);  // 000C08E9 ret
    }
    { uint32_t ea = (uint32_t)(0x7CE090u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000C08EA movaps xmm4, [0x007CE090]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = 1.0f / b; } }  // 000C08F1 rcpps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 000C08F4 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000C08F7 mulps xmm2, xmm0
    c.esi = c.eax;  // 000C08FA mov esi, eax
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 000C08FC subps xmm4, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000C08FF mulps xmm4, xmm1
    c.ecx = 0xCu;  // 000C0902 mov ecx, 0x0C
    c.edi = c.esp + 0x40u;  // 000C0907 lea edi, [esp+0x40]
    x86_rep_movs(c, kernel::g_base, 4);  // 000C090B rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000C090D movaps xmm5, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C0912 movaps xmm3, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0917 movaps xmm1, [esp+0x60]
    c.ecx = R32(c.ebp + 0x10u);  // 000C091C mov ecx, [ebp+0x10]
    c.xmm[0] = c.xmm[3];  // 000C091F movaps xmm0, xmm3
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000C0922 shufps xmm0, xmm5, 0x44
    c.xmm[2] = c.xmm[0];  // 000C0926 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000C0929 shufps xmm0, xmm1, 0x5D
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000C092D shufps xmm2, xmm1, 0x08
    { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000C0931 shufps xmm3, xmm5, 0xEE
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000C0935 shufps xmm3, xmm1, 0xA8
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0939 movaps xmm1, [ecx]
    c.edx = c.eax;  // 000C093C mov edx, eax
    c.ecx = R32(c.edx);  // 000C093E mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000C0940 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000C0944 mov ecx, [edx+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 000C0947 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000C094B mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000C094E mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000C0951 mov [esp+0x38], ecx
    c.ecx = c.eax + 0x10u;  // 000C0955 lea ecx, [eax+0x10]
    W32(c.esp + 0x3Cu, c.edx);  // 000C0958 mov [esp+0x3C], edx
    c.edx = R32(c.ecx);  // 000C095C mov edx, [ecx]
    c.xmm[5] = c.xmm[1];  // 000C095E movaps xmm5, xmm1
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 000C0961 shufps xmm5, xmm1, 0xAA
    W32(c.esp + 0x20u, c.edx);  // 000C0965 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C0969 mov edx, [ecx+0x04]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000C096C mulps xmm3, xmm5
    c.xmm[5] = c.xmm[1];  // 000C096F movaps xmm5, xmm1
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000C0972 shufps xmm5, xmm1, 0x55
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0976 mulps xmm0, xmm5
    W32(c.esp + 0x24u, c.edx);  // 000C0979 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C097D mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C0980 mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x20u;  // 000C0983 add eax, 0x20
    c.xmm[5] = c.xmm[1];  // 000C0986 movaps xmm5, xmm1
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 000C0989 shufps xmm5, xmm1, 0x00
    W32(c.esp + 0x28u, c.edx);  // 000C098D mov [esp+0x28], edx
    c.edx = R32(c.eax);  // 000C0991 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 000C0993 mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000C0997 mov ecx, [eax+0x04]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000C099A mulps xmm2, xmm5
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000C099D addps xmm2, xmm0
    W32(c.esp + 0x10u, c.edx);  // 000C09A0 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 000C09A4 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000C09A7 mov eax, [eax+0x0C]
    c.xmm[0] = c.xmm[2];  // 000C09AA movaps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C09AD addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C09B0 movaps xmm3, [esp+0x20]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C09B5 mulps xmm0, xmm4
    c.xmm[1] = c.xmm[0];  // 000C09B8 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000C09BB shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x1Cu, c.eax);  // 000C09BF mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000C09C3 mov eax, [ebp+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 000C09C6 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 000C09CA mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000C09CE movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000C09D3 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000C09D6 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000C09D9 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000C09DD mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000C09E0 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C09E3 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C09E7 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C09EC mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C09EF addps xmm0, xmm3
    c.edi = Pop(c);  // 000C09F2 pop edi
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C09F3 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C09F6 movups [eax], xmm0
    c.esi = Pop(c);  // 000C09F9 pop esi
    c.esp = c.ebp;  // 000C09FA mov esp, ebp
    c.ebp = Pop(c);  // 000C09FC pop ebp
    return Ret(c);  // 000C09FD ret
}

// PhysBody_PreStep (000C0A00): a body's angular velocity limited: above the limit (+0x138) it is scaled down through the inverse inertia (PhysBody_InertiaDivide) and the change stored at +0x120
void PhysBody_PreStep(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000C0A00 push ebp
    c.ebp = c.esp;  // 000C0A01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C0A03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 000C0A06 sub esp, 0x3C
    c.eax = R32(c.ebp + 0xCu);  // 000C0A09 mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 000C0A0C push esi
    c.esi = R32(c.ebp + 0x8u);  // 000C0A0D mov esi, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esi + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0A10 movaps xmm0, [esi+0xE0]
    LoadSS(c, 1, R32(c.esi + 0x13Cu));  // 000C0A17 movss xmm1, dword ptr [esi+0x13C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);  // 000C0A1F mulss xmm1, [eax]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0A23 mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 000C0A26 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000C0A29 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000C0A2D movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000C0A30 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000C0A34 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000C0A38 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C0A3C movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esi + 0x138u));  // 000C0A41 movss xmm0, dword ptr [esi+0x138]
    c.xmm[2] = c.xmm[0];  // 000C0A49 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 000C0A4C mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 000C0A50 movss xmm0, dword ptr [esp+0x20]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 000C0A59 movss [esp+0x0C], xmm1
    if (fa > fb) {  // 000C0A5F jbe 0x000C0AFB
        x87_push(c, double(F(c.esp + 0x20u)));  // 000C0A65 fld [esp+0x20]
        { uint32_t ea = (uint32_t)(c.esi + 0xE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0A69 movaps xmm1, [esi+0xE0]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000C0A70 fsqrt
        c.ecx = c.esp + 0x20u;  // 000C0A72 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 000C0A76 push ecx
        c.edx = c.esp + 0x34u;  // 000C0A77 lea edx, [esp+0x34]
        Push(c, c.esi);  // 000C0A7B push esi
        Push(c, c.edx);  // 000C0A7C push edx
        { uint32_t ea = (uint32_t)(c.esi + 0x138u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 000C0A7D fdivr [esi+0x138]
        { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000C0A83 fsub [0x0083EB20]
        FstpF(c, c.esp + 0x14u);  // 000C0A89 fstp [esp+0x14]
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 000C0A8D movss xmm0, dword ptr [esp+0x14]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000C0A93 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0A97 mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C0A9A movaps [esp+0x2C], xmm0
        CallAt(c, 0x000C08B0, 0x000C0AA4);  // 000C0A9F call 0x000C08B0
        c.edx = R32(c.eax);  // 000C0AA4 mov edx, [eax]
        W32(c.esp + 0x1Cu, c.edx);  // 000C0AA6 mov [esp+0x1C], edx
        c.edx = R32(c.eax + 0x4u);  // 000C0AAA mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.edx);  // 000C0AAD mov [esp+0x20], edx
        c.edx = R32(c.eax + 0x8u);  // 000C0AB1 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000C0AB4 mov eax, [eax+0x0C]
        W32(c.esp + 0x24u, c.edx);  // 000C0AB7 mov [esp+0x24], edx
        c.ecx = c.esi + 0x120u;  // 000C0ABB lea ecx, [esi+0x120]
        W32(c.esp + 0x28u, c.eax);  // 000C0AC1 mov [esp+0x28], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0AC5 movaps xmm0, [esp+0x1C]
        c.edx = c.ecx;  // 000C0ACA mov edx, ecx
        c.eax = R32(c.edx);  // 000C0ACC mov eax, [edx]
        W32(c.esp + 0x2Cu, c.eax);  // 000C0ACE mov [esp+0x2C], eax
        c.eax = R32(c.edx + 0x4u);  // 000C0AD2 mov eax, [edx+0x04]
        W32(c.esp + 0x30u, c.eax);  // 000C0AD5 mov [esp+0x30], eax
        c.eax = R32(c.edx + 0x8u);  // 000C0AD9 mov eax, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000C0ADC mov edx, [edx+0x0C]
        W32(c.esp + 0x34u, c.eax);  // 000C0ADF mov [esp+0x34], eax
        W32(c.esp + 0x38u, c.edx);  // 000C0AE3 mov [esp+0x38], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0AE7 movaps xmm1, [esp+0x2C]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C0AEC addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C0AEF movaps [ecx], xmm1
        LoadSS(c, 1, R32(c.esp + 0x18u));  // 000C0AF2 movss xmm1, dword ptr [esp+0x18]
        c.esp = c.esp + 0xCu;  // 000C0AF8 add esp, 0x0C
    }
    { uint32_t ea = (uint32_t)(c.esi + 0x110u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000C0AFB movaps xmm2, [esi+0x110]
    c.xmm[0].u[0] = c.xmm[1].u[0];  // 000C0B02 movss xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000C0B06 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 000C0B0A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C0B0D shufps xmm1, xmm0, 0x00
    c.eax = c.esi + 0x110u;  // 000C0B11 lea eax, [esi+0x110]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a / b; } }  // 000C0B17 divps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000C0B1A movaps [eax], xmm2
    c.xmm[1] = c.xmm[0];  // 000C0B1D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C0B20 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esi + 0x120u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C0B24 movaps xmm0, [esi+0x120]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000C0B2B divps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esi + 0x120u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C0B2E movaps [esi+0x120], xmm0
    LoadSS(c, 0, R32(c.esi + 0x134u));  // 000C0B35 movss xmm0, dword ptr [esi+0x134]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x130u);  // 000C0B3D divss xmm0, [esi+0x130]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x7CE2F8u);  // 000C0B45 mulss xmm0, [0x007CE2F8]
    { uint32_t ea = (uint32_t)(c.esi + 0xC0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0B4D movaps xmm1, [esi+0xC0]
    c.ecx = c.eax;  // 000C0B54 mov ecx, eax
    c.edx = R32(c.ecx);  // 000C0B56 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000C0B58 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C0B5C mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000C0B5F mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C0B63 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C0B66 mov ecx, [ecx+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000C0B69 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C0B6D mulps xmm0, xmm1
    W32(c.esp + 0x28u, c.edx);  // 000C0B70 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 000C0B74 mov [esp+0x2C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C0B78 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C0B7D addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C0B80 movaps [eax], xmm1
    c.esi = Pop(c);  // 000C0B83 pop esi
    c.esp = c.ebp;  // 000C0B84 mov esp, ebp
    c.ebp = Pop(c);  // 000C0B86 pop ebp
    return Ret(c);  // 000C0B87 ret
}

// PhysContact_ComputeAngularTerms (000C14D0): a contact's angular terms: each body's inverse inertia times its offset row (PhysBody_MulInvInertia) stored at +0x40/+0x50 and the effective mass at +0x84
void PhysContact_ComputeAngularTerms(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000C14D0 push ebp
    c.ebp = c.esp;  // 000C14D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C14D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 000C14D6 sub esp, 0x24
    Push(c, c.ebx);  // 000C14D9 push ebx
    Push(c, c.esi);  // 000C14DA push esi
    c.esi = c.ecx;  // 000C14DB mov esi, ecx
    Push(c, c.edi);  // 000C14DD push edi
    c.edi = c.esi + 0x10u;  // 000C14DE lea edi, [esi+0x10]
    c.eax = c.edi;  // 000C14E1 mov eax, edi
    c.ecx = R32(c.eax);  // 000C14E3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000C14E5 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 000C14E8 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000C14EC mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000C14EF mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000C14F3 mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000C14F6 mov [esp+0x18], ecx
    c.ecx = R32(c.esi + 0x8Cu);  // 000C14FA mov ecx, [esi+0x8C]
    c.eax = c.esp + 0x10u;  // 000C1500 lea eax, [esp+0x10]
    Push(c, c.eax);  // 000C1504 push eax
    W32(c.esp + 0x20u, c.edx);  // 000C1505 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x34u);  // 000C1509 mov edx, [ecx+0x34]
    Push(c, c.edx);  // 000C150C push edx
    c.eax = c.esp + 0x28u;  // 000C150D lea eax, [esp+0x28]
    Push(c, c.eax);  // 000C1511 push eax
    CallAt(c, 0x000C0540, 0x000C1517);  // 000C1512 call 0x000C0540
    c.ebx = R32(c.eax);  // 000C1517 mov ebx, [eax]
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C1519 movaps xmm1, [edi]
    c.ecx = c.esi + 0x40u;  // 000C151C lea ecx, [esi+0x40]
    c.edx = c.ecx;  // 000C151F mov edx, ecx
    W32(c.edx, c.ebx);  // 000C1521 mov [edx], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000C1523 mov ebx, [eax+0x04]
    W32(c.edx + 0x4u, c.ebx);  // 000C1526 mov [edx+0x04], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000C1529 mov ebx, [eax+0x08]
    W32(c.edx + 0x8u, c.ebx);  // 000C152C mov [edx+0x08], ebx
    c.eax = R32(c.eax + 0xCu);  // 000C152F mov eax, [eax+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000C1532 mov [edx+0x0C], eax
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C1535 movaps xmm0, [ecx]
    c.eax = R32(c.esi + 0x90u);  // 000C1538 mov eax, [esi+0x90]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C153E mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000C1541 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000C1544 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000C1547 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000C154B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000C154F addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000C1553 addss xmm0, xmm1
    c.esp = c.esp + 0xCu;  // 000C1557 add esp, 0x0C
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C155C movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000C1561 movss xmm0, dword ptr [esp+0x10]
    W32(c.esi + 0x84u, c.xmm[0].u[0]);  // 000C1567 movss [esi+0x84], xmm0
    if (ua != 0) {  // 000C156F jz 0x000C15FD
        c.eax = R32(c.eax + 0x34u);  // 000C1575 mov eax, [eax+0x34]
        c.ecx = c.edi;  // 000C1578 mov ecx, edi
        c.edx = R32(c.ecx);  // 000C157A mov edx, [ecx]
        W32(c.esp + 0x10u, c.edx);  // 000C157C mov [esp+0x10], edx
        c.edx = R32(c.ecx + 0x4u);  // 000C1580 mov edx, [ecx+0x04]
        W32(c.esp + 0x14u, c.edx);  // 000C1583 mov [esp+0x14], edx
        c.edx = R32(c.ecx + 0x8u);  // 000C1587 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000C158A mov ecx, [ecx+0x0C]
        W32(c.esp + 0x18u, c.edx);  // 000C158D mov [esp+0x18], edx
        c.edx = c.esp + 0x10u;  // 000C1591 lea edx, [esp+0x10]
        Push(c, c.edx);  // 000C1595 push edx
        W32(c.esp + 0x20u, c.ecx);  // 000C1596 mov [esp+0x20], ecx
        Push(c, c.eax);  // 000C159A push eax
        c.ecx = c.esp + 0x28u;  // 000C159B lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 000C159F push ecx
        CallAt(c, 0x000C0540, 0x000C15A5);  // 000C15A0 call 0x000C0540
        c.ebx = R32(c.eax);  // 000C15A5 mov ebx, [eax]
        { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C15A7 movaps xmm1, [edi]
        c.ecx = c.esi + 0x50u;  // 000C15AA lea ecx, [esi+0x50]
        c.edx = c.ecx;  // 000C15AD mov edx, ecx
        W32(c.edx, c.ebx);  // 000C15AF mov [edx], ebx
        c.ebx = R32(c.eax + 0x4u);  // 000C15B1 mov ebx, [eax+0x04]
        W32(c.edx + 0x4u, c.ebx);  // 000C15B4 mov [edx+0x04], ebx
        c.ebx = R32(c.eax + 0x8u);  // 000C15B7 mov ebx, [eax+0x08]
        W32(c.edx + 0x8u, c.ebx);  // 000C15BA mov [edx+0x08], ebx
        c.eax = R32(c.eax + 0xCu);  // 000C15BD mov eax, [eax+0x0C]
        W32(c.edx + 0xCu, c.eax);  // 000C15C0 mov [edx+0x0C], eax
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C15C3 movaps xmm0, [ecx]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C15C6 mulps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 000C15C9 movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 000C15CC movaps xmm2, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000C15CF shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000C15D3 shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000C15D7 addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000C15DB addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C15DF movaps [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.esi + 0x84u));  // 000C15E4 movss xmm0, dword ptr [esi+0x84]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x1Cu);  // 000C15EC addss xmm0, [esp+0x1C]
        c.esp = c.esp + 0xCu;  // 000C15F2 add esp, 0x0C
        W32(c.esi + 0x84u, c.xmm[0].u[0]);  // 000C15F5 movss [esi+0x84], xmm0
    }
    c.edi = Pop(c);  // 000C15FD pop edi
    c.esi = Pop(c);  // 000C15FE pop esi
    c.ebx = Pop(c);  // 000C15FF pop ebx
    c.esp = c.ebp;  // 000C1600 mov esp, ebp
    c.ebp = Pop(c);  // 000C1602 pop ebp
    return Ret(c);  // 000C1603 ret
}

// Mat3_RotateInertia (000C1610): a 3x3 (eax) multiplied on both sides by another, the result written to the third argument
void Mat3_RotateInertia(X86Context& c) {
    Push(c, c.ebp);  // 000C1610 push ebp
    c.ebp = c.esp;  // 000C1611 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C1613 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x98u;  // 000C1616 sub esp, 0x98
    c.eax = R32(c.ebp + 0xCu);  // 000C161C mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 000C161F push esi
    Push(c, c.edi);  // 000C1620 push edi
    c.ecx = 0xCu;  // 000C1621 mov ecx, 0x0C
    c.esi = c.eax;  // 000C1626 mov esi, eax
    c.edi = c.esp + 0x40u;  // 000C1628 lea edi, [esp+0x40]
    x86_rep_movs(c, kernel::g_base, 4);  // 000C162C rep movsd
    c.ecx = R32(c.ebp + 0x8u);  // 000C162E mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 000C1631 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 000C1633 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C1637 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000C163A mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C163E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C1641 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000C1644 mov [esp+0x1C], ecx
    c.ecx = 0xCu;  // 000C1648 mov ecx, 0x0C
    c.esi = c.eax;  // 000C164D mov esi, eax
    c.edi = c.esp + 0x70u;  // 000C164F lea edi, [esp+0x70]
    x86_rep_movs(c, kernel::g_base, 4);  // 000C1653 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000C1655 movaps xmm4, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000C165D movaps xmm2, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C1662 movaps xmm3, [esp+0x90]
    c.xmm[0] = c.xmm[2];  // 000C166A movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000C166D shufps xmm0, xmm4, 0x44
    c.xmm[1] = c.xmm[0];  // 000C1671 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C1674 shufps xmm1, xmm3, 0x08
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000C1678 shufps xmm0, xmm3, 0x5D
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000C167C shufps xmm2, xmm4, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000C1680 shufps xmm2, xmm3, 0xA8
    W32(c.esp + 0x18u, c.edx);  // 000C1684 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C1688 movaps xmm3, [esp+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000C168D mulps xmm1, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C1690 mulps xmm0, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000C1693 mulps xmm2, xmm3
    c.xmm[3] = c.xmm[1];  // 000C1696 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000C1699 shufps xmm3, xmm1, 0xAA
    c.xmm[4] = c.xmm[3];  // 000C169D movaps xmm4, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C16A0 movaps xmm3, [esp+0x60]
    c.xmm[5] = c.xmm[3];  // 000C16A5 movaps xmm5, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000C16A8 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[1];  // 000C16AB movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000C16AE shufps xmm4, xmm1, 0x55
    c.xmm[6] = c.xmm[4];  // 000C16B2 movaps xmm6, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000C16B5 movaps xmm4, [esp+0x50]
    c.xmm[7] = c.xmm[4];  // 000C16BA movaps xmm7, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 000C16BD mulps xmm7, xmm6
    c.xmm[6] = c.xmm[1];  // 000C16C0 movaps xmm6, xmm1
    { X86Xmm a = c.xmm[6], b = c.xmm[1]; c.xmm[6].u[0] = a.u[0]; c.xmm[6].u[1] = a.u[0]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[0]; }  // 000C16C3 shufps xmm6, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C16C7 movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000C16CC mulps xmm1, xmm6
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C16CF addps xmm1, xmm7
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C16D2 addps xmm1, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C16D5 movaps [esp+0x10], xmm1
    c.xmm[1] = c.xmm[0];  // 000C16DA movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000C16DD shufps xmm1, xmm0, 0xAA
    c.xmm[5] = c.xmm[3];  // 000C16E1 movaps xmm5, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000C16E4 mulps xmm5, xmm1
    c.xmm[1] = c.xmm[0];  // 000C16E7 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000C16EA shufps xmm1, xmm0, 0x55
    c.xmm[6] = c.xmm[4];  // 000C16EE movaps xmm6, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000C16F1 mulps xmm6, xmm1
    c.xmm[1] = c.xmm[0];  // 000C16F4 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C16F7 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C16FB movaps xmm0, [esp+0x40]
    c.xmm[7] = c.xmm[0];  // 000C1700 movaps xmm7, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 000C1703 mulps xmm7, xmm1
    c.xmm[1] = c.xmm[2];  // 000C1706 movaps xmm1, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000C1709 shufps xmm1, xmm2, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000C170D mulps xmm3, xmm1
    c.xmm[1] = c.xmm[2];  // 000C1710 movaps xmm1, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000C1713 shufps xmm1, xmm2, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000C1717 mulps xmm4, xmm1
    c.xmm[1] = c.xmm[2];  // 000C171A movaps xmm1, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000C171D shufps xmm1, xmm2, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C1721 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a + b; } }  // 000C1724 addps xmm7, xmm6
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C1727 addps xmm0, xmm4
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a + b; } }  // 000C172A addps xmm7, xmm5
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C172D addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 000C1730 movaps [esp+0x30], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C1735 movaps [esp+0x20], xmm0
    c.eax = R32(c.ebp + 0x10u);  // 000C173A mov eax, [ebp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 000C173D mov ecx, [esp+0x10]
    c.edx = c.eax;  // 000C1741 mov edx, eax
    W32(c.edx, c.ecx);  // 000C1743 mov [edx], ecx
    c.ecx = R32(c.esp + 0x14u);  // 000C1745 mov ecx, [esp+0x14]
    W32(c.edx + 0x4u, c.ecx);  // 000C1749 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x18u);  // 000C174C mov ecx, [esp+0x18]
    W32(c.edx + 0x8u, c.ecx);  // 000C1750 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000C1753 mov ecx, [esp+0x1C]
    W32(c.edx + 0xCu, c.ecx);  // 000C1757 mov [edx+0x0C], ecx
    c.ecx = R32(c.esp + 0x30u);  // 000C175A mov ecx, [esp+0x30]
    c.edx = c.eax + 0x10u;  // 000C175E lea edx, [eax+0x10]
    W32(c.edx, c.ecx);  // 000C1761 mov [edx], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000C1763 mov ecx, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 000C1767 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x38u);  // 000C176A mov ecx, [esp+0x38]
    W32(c.edx + 0x8u, c.ecx);  // 000C176E mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000C1771 mov ecx, [esp+0x3C]
    W32(c.edx + 0xCu, c.ecx);  // 000C1775 mov [edx+0x0C], ecx
    c.edx = R32(c.esp + 0x20u);  // 000C1778 mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 000C177C mov ecx, [esp+0x24]
    c.eax = c.eax + 0x20u;  // 000C1780 add eax, 0x20
    W32(c.eax, c.edx);  // 000C1783 mov [eax], edx
    c.edx = R32(c.esp + 0x28u);  // 000C1785 mov edx, [esp+0x28]
    W32(c.eax + 0x4u, c.ecx);  // 000C1789 mov [eax+0x04], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000C178C mov ecx, [esp+0x2C]
    W32(c.eax + 0x8u, c.edx);  // 000C1790 mov [eax+0x08], edx
    c.edi = Pop(c);  // 000C1793 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 000C1794 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 000C1797 pop esi
    c.esp = c.ebp;  // 000C1798 mov esp, ebp
    c.ebp = Pop(c);  // 000C179A pop ebp
    return Ret(c);  // 000C179B ret
}

// PhysBody_Integrate (000C1980): a body moved by the step: its velocity saved to +0x30 and its position and rotation advanced (0xB9080 and the 3x3 products)
void PhysBody_Integrate(X86Context& c) {
    Push(c, c.ebp);  // 000C1980 push ebp
    c.ebp = c.esp;  // 000C1981 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C1983 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 000C1986 sub esp, 0xA4
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 000C198C movss xmm0, dword ptr [ebp+0x0C]
    Push(c, c.ebx);  // 000C1991 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 000C1992 mov ebx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.ebx + 0xD0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C1995 movaps xmm1, [ebx+0xD0]
    c.eax = c.ebx + 0x30u;  // 000C199C lea eax, [ebx+0x30]
    c.ecx = c.eax;  // 000C199F mov ecx, eax
    c.edx = R32(c.ecx);  // 000C19A1 mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 000C19A3 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C19A7 mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 000C19AA mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 000C19AE mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000C19B1 mov ecx, [ecx+0x0C]
    Push(c, c.esi);  // 000C19B4 push esi
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000C19B5 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C19B9 mulps xmm0, xmm1
    W32(c.esp + 0x14u, c.edx);  // 000C19BC mov [esp+0x14], edx
    c.edx = R32(c.ebp + 0xCu);  // 000C19C0 mov edx, [ebp+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000C19C3 mov [esp+0x18], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C19C7 movaps xmm1, [esp+0x0C]
    Push(c, c.edi);  // 000C19CC push edi
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000C19CD addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000C19D0 movaps [eax], xmm1
    Push(c, c.edx);  // 000C19D3 push edx
    c.eax = c.ebx + 0xE0u;  // 000C19D4 lea eax, [ebx+0xE0]
    Push(c, c.eax);  // 000C19DA push eax
    c.ecx = c.esp + 0x48u;  // 000C19DB lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 000C19DF push ecx
    CallAt(c, 0x000B9080, 0x000C19E5);  // 000C19E0 call 0x000B9080
    c.ecx = 0xCu;  // 000C19E5 mov ecx, 0x0C
    c.esi = c.esp + 0x4Cu;  // 000C19EA lea esi, [esp+0x4C]
    c.edi = c.esp + 0x8Cu;  // 000C19EE lea edi, [esp+0x8C]
    x86_rep_movs(c, kernel::g_base, 4);  // 000C19F5 rep movsd
    c.ecx = 0xCu;  // 000C19F7 mov ecx, 0x0C
    c.esi = c.ebx;  // 000C19FC mov esi, ebx
    c.edi = c.esp + 0x4Cu;  // 000C19FE lea edi, [esp+0x4C]
    x86_rep_movs(c, kernel::g_base, 4);  // 000C1A02 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C1A04 movaps xmm0, [esp+0x4C]
    c.xmm[1] = c.xmm[0];  // 000C1A09 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000C1A0C shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[1];  // 000C1A10 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xACu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000C1A13 movaps xmm1, [esp+0xAC]
    c.xmm[3] = c.xmm[1];  // 000C1A1B movaps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000C1A1E mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000C1A21 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000C1A24 shufps xmm2, xmm0, 0x55
    c.xmm[4] = c.xmm[3];  // 000C1A28 movaps xmm4, xmm3
    c.xmm[3] = c.xmm[2];  // 000C1A2B movaps xmm3, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x9Cu); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000C1A2E movaps xmm2, [esp+0x9C]
    c.xmm[5] = c.xmm[2];  // 000C1A36 movaps xmm5, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000C1A39 mulps xmm5, xmm3
    c.xmm[3] = c.xmm[0];  // 000C1A3C movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000C1A3F shufps xmm3, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 000C1A43 movaps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x8Cu); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000C1A46 movaps xmm3, [esp+0x8C]
    c.xmm[6] = c.xmm[3];  // 000C1A4E movaps xmm6, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000C1A51 mulps xmm6, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C1A54 movaps xmm0, [esp+0x5C]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 000C1A59 addps xmm6, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 000C1A5C addps xmm6, xmm4
    c.xmm[4] = c.xmm[0];  // 000C1A5F movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000C1A62 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[1];  // 000C1A66 movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000C1A69 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 000C1A6C movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000C1A6F shufps xmm4, xmm0, 0x55
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 000C1A73 movaps [esp+0x1C], xmm6
    c.xmm[6] = c.xmm[2];  // 000C1A78 movaps xmm6, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000C1A7B mulps xmm6, xmm4
    c.xmm[4] = c.xmm[0];  // 000C1A7E movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000C1A81 shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 000C1A85 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000C1A88 mulps xmm0, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C1A8B addps xmm0, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000C1A8E addps xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C1A91 movaps [esp+0x3C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C1A96 movaps xmm0, [esp+0x6C]
    c.xmm[4] = c.xmm[0];  // 000C1A9B movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000C1A9E shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000C1AA2 mulps xmm1, xmm4
    c.esp = c.esp + 0xCu;  // 000C1AA5 add esp, 0x0C
    c.xmm[4] = c.xmm[0];  // 000C1AA8 movaps xmm4, xmm0
    c.eax = R32(c.esp + 0x10u);  // 000C1AAB mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 000C1AAF mov ecx, [esp+0x14]
    c.edx = c.ebx;  // 000C1AB3 mov edx, ebx
    W32(c.edx, c.eax);  // 000C1AB5 mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 000C1AB7 mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 000C1ABB mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000C1ABE mov ecx, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 000C1AC2 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x30u);  // 000C1AC5 mov eax, [esp+0x30]
    W32(c.edx + 0xCu, c.ecx);  // 000C1AC9 mov [edx+0x0C], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000C1ACC mov ecx, [esp+0x34]
    c.edx = c.ebx + 0x10u;  // 000C1AD0 lea edx, [ebx+0x10]
    W32(c.edx, c.eax);  // 000C1AD3 mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 000C1AD5 mov eax, [esp+0x38]
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000C1AD9 shufps xmm4, xmm0, 0x55
    W32(c.edx + 0x4u, c.ecx);  // 000C1ADD mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000C1AE0 mov ecx, [esp+0x3C]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000C1AE4 mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000C1AE7 movaps xmm4, xmm0
    W32(c.edx + 0x8u, c.eax);  // 000C1AEA mov [edx+0x08], eax
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000C1AED shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000C1AF1 mulps xmm3, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 000C1AF4 addps xmm3, xmm2
    W32(c.edx + 0xCu, c.ecx);  // 000C1AF7 mov [edx+0x0C], ecx
    c.ebx = c.ebx + 0x20u;  // 000C1AFA add ebx, 0x20
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 000C1AFD addps xmm3, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000C1B00 movaps [esp+0x20], xmm3
    c.edx = R32(c.esp + 0x20u);  // 000C1B05 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 000C1B09 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 000C1B0D mov ecx, [esp+0x28]
    W32(c.ebx, c.edx);  // 000C1B11 mov [ebx], edx
    c.edx = R32(c.esp + 0x2Cu);  // 000C1B13 mov edx, [esp+0x2C]
    W32(c.ebx + 0x4u, c.eax);  // 000C1B17 mov [ebx+0x04], eax
    c.edi = Pop(c);  // 000C1B1A pop edi
    W32(c.ebx + 0x8u, c.ecx);  // 000C1B1B mov [ebx+0x08], ecx
    c.esi = Pop(c);  // 000C1B1E pop esi
    W32(c.ebx + 0xCu, c.edx);  // 000C1B1F mov [ebx+0x0C], edx
    c.ebx = Pop(c);  // 000C1B22 pop ebx
    c.esp = c.ebp;  // 000C1B23 mov esp, ebp
    c.ebp = Pop(c);  // 000C1B25 pop ebp
    return Ret(c);  // 000C1B26 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(000B34A0) { decomp::PhysRagdoll_RemoveBody(ctx); }
DECOMP_FUNC(000B3730) { decomp::PhysRagdoll_UpdateRestState(ctx); }
DECOMP_FUNC(000B3DC0) { decomp::PhysRagdoll_AttachBodyAtPoint(ctx); }
DECOMP_FUNC(000B6780) { decomp::PhysJoint_ComputeVelocityError(ctx); }
DECOMP_FUNC(000B7020) { decomp::PhysJoint_ComputeAnchorError(ctx); }
DECOMP_FUNC(000B7810) { decomp::PhysJoint_AddLimitContact(ctx); }
DECOMP_FUNC(000B7990) { decomp::PhysConstraint_UpdateWorldFrames(ctx); }
DECOMP_FUNC(000B8D40) { decomp::PhysContacts_AddPair(ctx); }
DECOMP_FUNC(000B9620) { decomp::PhysConstraint_UpdateFlipFlags(ctx); }
DECOMP_FUNC(000BA860) { decomp::PhysBody_ComputeWorldInertia(ctx); }
DECOMP_FUNC(000BAB40) { decomp::PhysBodies_GetCenterOfMass(ctx); }
DECOMP_FUNC(000BB360) { decomp::Phys_PointsBoxCenterSize(ctx); }
DECOMP_FUNC(000BBB90) { decomp::Phys_GetVelocityAtLocalPoint(ctx); }
DECOMP_FUNC(000BF1B0) { decomp::PhysConstraint_UpdateLimits(ctx); }
DECOMP_FUNC(000BFC20) { decomp::PhysContact_ApplyImpulseToBodies(ctx); }
DECOMP_FUNC(000BFE30) { decomp::PhysContact_ApplyRelativeVelocity(ctx); }
DECOMP_FUNC(000C0080) { decomp::PhysConstraint_SolveLimitRow(ctx); }
DECOMP_FUNC(000C0750) { decomp::PhysBody_InertiaTimes(ctx); }
DECOMP_FUNC(000C08B0) { decomp::PhysBody_InertiaDivide(ctx); }
DECOMP_FUNC(000C0A00) { decomp::PhysBody_PreStep(ctx); }
DECOMP_FUNC(000C14D0) { decomp::PhysContact_ComputeAngularTerms(ctx); }
DECOMP_FUNC(000C1610) { decomp::Mat3_RotateInertia(ctx); }
DECOMP_FUNC(000C1980) { decomp::PhysBody_Integrate(ctx); }
