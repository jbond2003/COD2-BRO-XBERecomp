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
