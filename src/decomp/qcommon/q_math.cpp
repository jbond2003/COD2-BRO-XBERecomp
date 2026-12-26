// qcommon / q_math: decompiled functions of this engine module, gathered from the batches they were done in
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
}  // namespace
}  // namespace
DECOMP_FUNC(00266FA0) { decomp::ReturnToPos1Rotate(ctx); }
DECOMP_FUNC(00267000) { decomp::ReturnToPos1(ctx); }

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

// VectorConstruct (array, element size, count, constructor; popped): the constructor run on each element in turn
// (ecx the element)
void VectorConstruct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_core_small(esp0 + 0x0C) - 1;
    if (int32_t(c.eax) >= 0) {
        const uint32_t ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
        W32_core_small(esp0 - 4, c.ebx);
        c.ebx = R32_core_small(esp0 + 0x10);
        W32_core_small(esp0 - 8, c.ebp);
        c.ebp = R32_core_small(esp0 + 8);
        W32_core_small(esp0 - 12, c.esi);
        c.esi = R32_core_small(esp0 + 4);
        W32_core_small(esp0 - 16, c.edi);
        c.esp = esp0 - 16;
        c.edi = c.eax + 1;
        do {
            c.ecx = c.esi;
            Raw(c.ebx, {}, 0x00011264);
            c.esi += c.ebp;
        } while (--c.edi != 0);
        c.edi = edi0, c.esi = esi0, c.ebp = ebp0, c.ebx = ebx0;
    }
    c.esp = esp0 + 0x14;
}

// VectorDestruct (array, element size, count, destructor; popped): the destructor run on each element from the last
// to the first (ecx the element)
void VectorDestruct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_core_small(esp0 + 0x0C);
    const uint32_t ebx0 = c.ebx, esi0 = c.esi;
    W32_core_small(esp0 - 4, c.ebx);
    c.ebx = R32_core_small(esp0 + 8);
    c.ecx = c.ebx * c.eax;
    W32_core_small(esp0 - 8, c.esi);
    c.esi = R32_core_small(esp0 + 4) + c.ecx;
    c.eax--;
    if (int32_t(c.eax) >= 0) {
        const uint32_t ebp0 = c.ebp, edi0 = c.edi;
        W32_core_small(esp0 - 12, c.ebp);
        c.ebp = R32_core_small(esp0 + 0x10);
        W32_core_small(esp0 - 16, c.edi);
        c.esp = esp0 - 16;
        c.edi = c.eax + 1;
        do {
            c.esi -= c.ebx;
            c.ecx = c.esi;
            Raw(c.ebp, {}, 0x000112A7);
        } while (--c.edi != 0);
        c.edi = edi0, c.ebp = ebp0;
    }
    c.esi = esi0, c.ebx = ebx0;
    c.esp = esp0 + 0x14;
}
}  // namespace

DECOMP_FUNC(00011240) {
    decomp::VectorConstruct(ctx);
}
DECOMP_FUNC(00011280) {
    decomp::VectorDestruct(ctx);
}

// ---- from eng_small5.cpp ----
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

// ClampFloat (002A9970): xmm1 clamped to xmm0..the argument (returned in xmm0) (in: XMM0, XMM1)
void ClampFloat(X86Context& c) {
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002A9983;
    LoadSS(c, 0, R32(c.esp + 0x4u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002A9983;
    c.xmm[0] = c.xmm[1];
loc_002A9983:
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

// Clear16BytesB (002B8440): the four words at eax set to zero (in: EAX)
void Clear16BytesB(X86Context& c) {
    c.ecx = 0u;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0xCu, c.ecx);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(002A4600) { decomp::AnglesToAxisArgs(ctx); }
DECOMP_FUNC(002A9970) { decomp::ClampFloat(ctx); }
DECOMP_FUNC(002AF300) { decomp::Clear8CAndFlag(ctx); }
DECOMP_FUNC(002B8440) { decomp::Clear16BytesB(ctx); }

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

// MatrixMultiply (002956B0): two 3x3 matrices multiplied (in: EAX, EDX)
void MatrixMultiply(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0xCu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x10u);
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x18u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x1Cu);
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x10u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x14u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x20u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0xCu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x20u);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x1Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x18u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x20u);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x1Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x18u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x20u, c.xmm[0].u[0]);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002956B0) { decomp::MatrixMultiply(ctx); }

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

// ReturnEcx (00221190): ecx returned in eax (through the stack)
void ReturnEcx(X86Context& c) {
    Push(c, c.ecx);
    c.eax = R32(c.esp);
    c.ecx = Pop(c);
    return Ret(c);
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

// ClearWordReturn0 (00236690): the word at eax cleared, 0 returned (in: EAX)
void ClearWordReturn0(X86Context& c) {
    W32(c.eax, 0x0u);
    c.eax = 0u;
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

// Clear16Bytes (0023AFE0): the four words at eax set to zero (in: EAX)
void Clear16Bytes(X86Context& c) {
    c.ecx = 0u;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0xCu, c.ecx);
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
}  // namespace
}  // namespace
DECOMP_FUNC(00221190) { decomp::ReturnEcx(ctx); }
DECOMP_FUNC(00225C50) { decomp::Quat_SetIdentity(ctx); }
DECOMP_FUNC(00234D50) { decomp::Vec3_ClearTwo(ctx); }
DECOMP_FUNC(002359E0) { decomp::MoveTowards(ctx); }
DECOMP_FUNC(00236690) { decomp::ClearWordReturn0(ctx); }
DECOMP_FUNC(00236800) { decomp::Clear20Bytes(ctx); }
DECOMP_FUNC(0023AFE0) { decomp::Clear16Bytes(ctx); }
DECOMP_FUNC(0024C770) { decomp::Mat3_RotateInPlace(ctx); }
DECOMP_FUNC(002549D0) { decomp::AnglesToAxisNegRight(ctx); }

// ---- from qcom_small5.cpp ----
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
namespace decomp {
namespace {

using namespace decomp::regs;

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
}  // namespace
}  // namespace
DECOMP_FUNC(00293170) { decomp::Clamp01(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void Lerp(X86Context& c) {
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00293230 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x4u);  // 00293234 mulss xmm0, [esp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0029323A addss xmm0, xmm1
    return Ret(c);  // 0029323E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293230) { decomp::exact::Lerp(ctx); }
namespace decomp::exact {
// AngleNormalizeShort (00294250): the angle xmm0 through a 16-bit short (times 65536/360, back by 360/65536) (in:
// XMM0)
static void AngleNormalizeShort(X86Context& c) {
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 00294250 mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00294258 cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 0029425C and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00294261 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 00294265 mulss xmm0, [0x0083EBD4]
    return Ret(c);  // 0029426D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00294250) { decomp::exact::AngleNormalizeShort(ctx); }
DECOMP_FUNC(00294270) { decomp::LerpAngle(ctx); }
DECOMP_FUNC(00294500) { decomp::MatrixMultiplyVec(ctx); }
DECOMP_FUNC(00294580) { decomp::MatrixTransposeMultiplyVec(ctx); }
DECOMP_FUNC(00295840) { decomp::MatrixMultiplyVec2(ctx); }
DECOMP_FUNC(002958C0) { decomp::VectorInverse(ctx); }
DECOMP_FUNC(002958F0) { decomp::Vec2_Perpendicular(ctx); }
DECOMP_FUNC(00295910) { decomp::CrossProduct(ctx); }
DECOMP_FUNC(00295A20) { decomp::VectorMA(ctx); }
DECOMP_FUNC(00295A60) { decomp::VectorScale(ctx); }
DECOMP_FUNC(00295A90) { decomp::VectorCopy(ctx); }
DECOMP_FUNC(00295AB0) { decomp::VectorAdd(ctx); }
DECOMP_FUNC(00295AE0) { decomp::VectorSubtract(ctx); }
DECOMP_FUNC(00295B10) { decomp::DotProduct(ctx); }
DECOMP_FUNC(00295BD0) { decomp::ClampChar(ctx); }
DECOMP_FUNC(00297670) { decomp::VectorNormalizeFast(ctx); }

// ---- from a1_r26.cpp ----
// Agent 1, round 26: small front end functions (0x30BE60-0x338960): menu and dialog callbacks, save and profile
// storage checks, bonus image loaders, UI text, picture and HUD element methods, pause screen unpausing and the
// launch loading screen.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Methods take their object in ecx (thiscall)
// unless a comment says otherwise; menu objects hang off the screens at [0x95F8F8]+4 (+0x3C, +0x40) and
// [0x95F8FC]+4 (+0x1C), and the dialog manager is [0x95F900].
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Vec2_ClampToBounds (00317190): clamps a 2D point into a bounding box
void Vec2_ClampToBounds(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0xCu;  // 00317190 sub esp, 0x0C
    LoadSS(c, 0, R32(c.ecx + 0x48u));  // 00317193 movss xmm0, dword ptr [ecx+0x48]
    fa = c.xmm[0].f[0]; fb = F(c.ecx + 0x5Cu);
    LoadSS(c, 1, R32(c.ecx + 0x4Cu));  // 0031719C movss xmm1, dword ptr [ecx+0x4C]
    c.xmm[2] = X86Xmm{};  // 003171A1 xorps xmm2, xmm2
    W32(c.esp, c.xmm[0].u[0]);  // 003171A4 movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003171A9 movss [esp+0x04], xmm1
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 003171AF movss [esp+0x08], xmm2
    if (fa > fb) {  // 003171B5 jbe 0x003171C1
        LoadSS(c, 0, R32(c.ecx + 0x5Cu));  // 003171B7 movss xmm0, dword ptr [ecx+0x5C]
        W32(c.esp, c.xmm[0].u[0]);  // 003171BC movss [esp], xmm0
    }
    if (c.xmm[1].f[0] > F(c.ecx + 0x60u)) {  // 003171C5 jbe 0x003171D2
        LoadSS(c, 1, R32(c.ecx + 0x60u));  // 003171C7 movss xmm1, dword ptr [ecx+0x60]
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003171CC movss [esp+0x04], xmm1
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x70u)) {  // 003171D6 jbe 0x003171E2
        LoadSS(c, 0, R32(c.ecx + 0x70u));  // 003171D8 movss xmm0, dword ptr [ecx+0x70]
        W32(c.esp, c.xmm[0].u[0]);  // 003171DD movss [esp], xmm0
    }
    if (c.xmm[1].f[0] > F(c.ecx + 0x74u)) {  // 003171E6 jbe 0x003171F3
        LoadSS(c, 1, R32(c.ecx + 0x74u));  // 003171E8 movss xmm1, dword ptr [ecx+0x74]
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003171ED movss [esp+0x04], xmm1
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x84u)) {  // 003171FA jbe 0x00317209
        LoadSS(c, 0, R32(c.ecx + 0x84u));  // 003171FC movss xmm0, dword ptr [ecx+0x84]
        W32(c.esp, c.xmm[0].u[0]);  // 00317204 movss [esp], xmm0
    }
    if (c.xmm[1].f[0] > F(c.ecx + 0x88u)) {  // 00317210 jbe 0x00317220
        LoadSS(c, 0, R32(c.ecx + 0x88u));  // 00317212 movss xmm0, dword ptr [ecx+0x88]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0031721A movss [esp+0x04], xmm0
    }
    c.edx = R32(c.esp);  // 00317220 mov edx, [esp]
    c.ecx = c.eax;  // 00317223 mov ecx, eax
    W32(c.ecx, c.edx);  // 00317225 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 00317227 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0031722B mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0031722E mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00317232 mov [ecx+0x08], edx
    c.esp = c.esp + 0xCu;  // 00317235 add esp, 0x0C
    return Ret(c);  // 00317238 ret
}
}  // namespace
DECOMP_FUNC(00317190) { decomp::Vec2_ClampToBounds(ctx); }

// ---- from a1_r27.cpp ----
// Agent 1, round 27: small functions from 0x2F4550 to 0x302210: the game interface entries the tables at
// [0x95F49C] and 0x8D20EC..0x8D2170 point at (setters of globals, script field accessors, empty and constant entries),
// checkpoint values, HUD message and meter calls, script waits and threads, objectives, turrets, teams, hints,
// weapon slots and ammo, actor angles, and the load command.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ReturnOne_002F4A20 (002F4A20): returns 1 in eax
void ReturnOne_002F4A20(X86Context& c) {
    c.eax = 0x1u;  // 002F4A20 mov eax, 0x01
    return Ret(c);  // 002F4A25 ret
}

// ReturnZero_002F4B20 (002F4B20): a game interface entry that returns 0
void ReturnZero_002F4B20(X86Context& c) {
    c.eax = 0u;  // 002F4B20 xor eax, eax
    return Ret(c);  // 002F4B22 ret
}

// ReturnZero_002F4B30 (002F4B30): a game interface entry that returns 0
void ReturnZero_002F4B30(X86Context& c) {
    c.eax = 0u;  // 002F4B30 xor eax, eax
    return Ret(c);  // 002F4B32 ret
}

// ReturnTrue_002F5080 (002F5080): returns true (al 1)
void ReturnTrue_002F5080(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 002F5080 mov al, 0x01
    return Ret(c);  // 002F5082 ret
}

// ReturnFalse_002F52E0 (002F52E0): a game interface entry that returns false
void ReturnFalse_002F52E0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 002F52E0 xor al, al
    return Ret(c);  // 002F52E2 ret
}

// ReturnFalse_002F52F0 (002F52F0): a game interface entry that returns false
void ReturnFalse_002F52F0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 002F52F0 xor al, al
    return Ret(c);  // 002F52F2 ret
}

// ReturnFalse_002F5300 (002F5300): a game interface entry that returns false
void ReturnFalse_002F5300(X86Context& c) {
    SetLow8(c.eax, 0u);  // 002F5300 xor al, al
    return Ret(c);  // 002F5302 ret
}

// ReturnTrue_002F5750 (002F5750): returns true (al 1)
void ReturnTrue_002F5750(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 002F5750 mov al, 0x01
    return Ret(c);  // 002F5752 ret
}
}  // namespace
DECOMP_FUNC(002F4A20) { decomp::ReturnOne_002F4A20(ctx); }
DECOMP_FUNC(002F4B20) { decomp::ReturnZero_002F4B20(ctx); }
DECOMP_FUNC(002F4B30) { decomp::ReturnZero_002F4B30(ctx); }
DECOMP_FUNC(002F5080) { decomp::ReturnTrue_002F5080(ctx); }
DECOMP_FUNC(002F52E0) { decomp::ReturnFalse_002F52E0(ctx); }
DECOMP_FUNC(002F52F0) { decomp::ReturnFalse_002F52F0(ctx); }
DECOMP_FUNC(002F5300) { decomp::ReturnFalse_002F5300(ctx); }
DECOMP_FUNC(002F5750) { decomp::ReturnTrue_002F5750(ctx); }

// ---- from a3_r10.cpp ----
// Small common, client, server and winding helpers in 0x2A0000-0x2F3FFF (batch r10),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r10.h, autotest.py) and in play where reached.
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

// Vec2_TimeToLeaveBox (002BA830): the time a point (edx) moving along ecx takes to leave the box around esi of half
// size xmm1 on x and y (the sooner of the two; the largest float on an axis it does not move on), plus 1; when
// negative 150, or 16 when 0x95BF0C is clear (in: ECX, EDX, XMM1, ESI)
void Vec2_TimeToLeaveBox(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[4] = X86Xmm{};
    LoadSS(c, 3, R32(0x82EED0u));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.xmm[2] = c.xmm[3];
        goto loc_002BA86F;
    }
    LoadSS(c, 0, R32(c.ecx));
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    LoadSS(c, 0, R32(c.edx));
    if (fa > fb) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        goto loc_002BA864;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
loc_002BA864:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx);
    c.xmm[2] = c.xmm[0];
loc_002BA86F:
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.xmm[0] = c.xmm[3];
        goto loc_002BA8A5;
    }
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    LoadSS(c, 0, R32(c.edx + 0x4u));
    if (fa > fb) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        goto loc_002BA89B;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
loc_002BA89B:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0x4u);
loc_002BA8A5:
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[0] = c.xmm[2];
    }
    if (c.xmm[0].f[0] >= c.xmm[4].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB20u);
        return Ret(c);
    }
    c.eax = R32(0x95BF0Cu);
    ua = c.eax;
    LoadSS(c, 0, R32(0x83EBF0u));
    if (ua == 0) {
        LoadSS(c, 0, R32(0x83EBB8u));
    }
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002BA830) { decomp::Vec2_TimeToLeaveBox(ctx); }

// ---- from a3_r13.cpp ----
// AI path and sight, spawn, vehicle, math, file and console functions (batch r13),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r13.h, autotest.py) and in play where reached.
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

// Matrix33_Inverse (00294E80): the inverse of a 3x3 matrix (eax) into ecx: the cofactors divided by the determinant
// (in: EAX, ECX)
void Matrix33_Inverse(X86Context& c) {
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 3, R32(c.eax + 0x1Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x20u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x10u);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x14u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.ecx, c.xmm[1].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x10u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x8u, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(c.eax + 0xCu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 3, R32(c.eax + 0x18u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x14u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0xCu, c.xmm[3].u[0]);
    LoadSS(c, 2, R32(c.eax));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x10u, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(c.eax));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0xCu);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0x14u, c.xmm[3].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 3, R32(c.eax + 0x18u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x10u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x18u, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
    LoadSS(c, 3, R32(c.eax + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0xCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);
    return Ret(c);
}

// AngleVectors (002A29A0): Q3's AngleVectors: the forward (ebx), right and up vectors of the angles (degrees)
// through FastSinCos, each out pointer optional (in: EBX, EDI, ESI)
void AngleVectors(X86Context& c) {
    c.esp = c.esp - 0x14u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x1Cu);
    x87_push(c, double(F(c.ebp + 0x4u)));
    c.ecx = c.esp + 0xCu;
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    FstpF(c, c.esp + 0x1Cu);
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.eax);
    c.eax = c.esp + 0xCu;
    CallAt(c, 0x000110F0, 0x002A29C7);
    x87_push(c, double(F(c.ebp)));
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    c.eax = c.esp + 0x8u;
    FstpF(c, c.esp + 0x20u);
    c.ecx = R32(c.esp + 0x20u);
    Push(c, c.ecx);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x000110F0, 0x002A29E6);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.xmm[1] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);
    W32(c.ebx, c.xmm[1].u[0]);
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);
    x87_push(c, double(F(c.ebp + 0x8u)));
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    c.ecx = c.esp + 0x1Cu;
    c.eax = c.esp + 0x24u;
    FstpF(c, c.esp + 0x24u);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    CallAt(c, 0x000110F0, 0x002A2A31);
    LoadSS(c, 1, R32(c.esp + 0x28u));
    LoadSS(c, 6, R32(c.esp + 0x10u));
    LoadSS(c, 2, R32(c.esp + 0x20u));
    LoadSS(c, 4, R32(c.esp + 0x14u));
    LoadSS(c, 3, R32(c.esp + 0x18u));
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];
    c.xmm[7] = c.xmm[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[3].f[0];
    c.xmm[5] = c.xmm[2];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];
    LoadSS(c, 7, R32(0x83EB34u));
    W32(c.edi, c.xmm[5].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];
    c.xmm[5] = c.xmm[2];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[7].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[0].f[0];
    W32(c.edi + 0x4u, c.xmm[5].u[0]);
    LoadSS(c, 5, R32(c.esp + 0x1Cu));
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[7].f[0];
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];
    c.xmm[6] = c.xmm[0];
    c.xmm[7] = c.xmm[1];
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];
    W32(c.esi, c.xmm[6].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.esp = c.esp + 0xCu;
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.esi + 0x4u, c.xmm[0].u[0]);
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];
    W32(c.esi + 0x8u, c.xmm[2].u[0]);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00294E80) { decomp::Matrix33_Inverse(ctx); }
DECOMP_FUNC(002A29A0) { decomp::AngleVectors(ctx); }

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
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
inline double& ST_eng_small6(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_eng_small6(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_eng_small6(c, 0));
    x87_pop(c);
}

// AngleVectors2D (002A2940): the sine and cosine of the angle argument (scaled by 0x83EDD8, FastSinCos) stored as
// forward (esi) and right (edi) vectors in the plane when each is set (in: ESI, EDI)
void AngleVectors2D(X86Context& c) {
    Push(c, c.ecx);
    x87_push(c, double(F(c.esp + 0x8u)));
    c.ecx = c.esp + 0x8u;
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    FstpF_eng_small6(c, c.esp + 0x8u);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.eax);
    c.eax = c.esp + 0x4u;
    CallAt(c, 0x000110F0, 0x002A2961);
    LoadSS(c, 1, R32(c.esp + 0xCu));
    LoadSS(c, 2, R32(c.esp + 0x4u));
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x4u;
    if (c.esi != 0) {
        W32(c.esi, c.xmm[1].u[0]);
        W32(c.esi + 0x4u, c.xmm[2].u[0]);
        W32(c.esi + 0x8u, c.xmm[0].u[0]);
    }
    if (c.edi != 0) {
        W32(c.edi, c.xmm[2].u[0]);
        c.xmm[2] = c.xmm[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
        W32(c.edi + 0x4u, c.xmm[2].u[0]);
        W32(c.edi + 0x8u, c.xmm[0].u[0]);
    }
    c.ecx = Pop(c);
    return Ret(c);
}

// Vec3_NormalizeX87 (002AE1E0): the vector at eax divided by its length (x87 sqrt, 1.0 over it in SSE) (in: EAX)
void Vec3_NormalizeX87(X86Context& c) {
    Push(c, c.ecx);
    x87_push(c, double(F(c.eax + 0x8u)));
    LoadSS(c, 0, R32(0x83EB20u));
    x87_push(c, double(F(c.eax + 0x4u)));
    LoadSS(c, 1, R32(c.eax));
    x87_push(c, double(F(c.eax)));
    { double v = ST_eng_small6(c, 0); x87_push(c, v); }
    { double s = ST_eng_small6(c, 1); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double v = ST_eng_small6(c, 2); x87_push(c, v); }
    { double s = ST_eng_small6(c, 3); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST_eng_small6(c, 3); x87_push(c, v); }
    { double s = ST_eng_small6(c, 4); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST_eng_small6(c, 0) = x87_prec(c, std::sqrt(ST_eng_small6(c, 0))); }
    { ST_eng_small6(c, 3) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    FstpF_eng_small6(c, c.esp);
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);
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

// Vec2_NormalizeX87 (002AE240): the 2D vector at eax divided by its length (x87 sqrt, 1.0 over it in SSE) (in: EAX)
void Vec2_NormalizeX87(X86Context& c) {
    Push(c, c.ecx);
    x87_push(c, double(F(c.eax + 0x4u)));
    LoadSS(c, 0, R32(0x83EB20u));
    x87_push(c, double(F(c.eax)));
    LoadSS(c, 1, R32(c.eax));
    { double v = ST_eng_small6(c, 0); x87_push(c, v); }
    { double s = ST_eng_small6(c, 1); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double v = ST_eng_small6(c, 2); x87_push(c, v); }
    { double s = ST_eng_small6(c, 3); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST_eng_small6(c, 0) = x87_prec(c, std::sqrt(ST_eng_small6(c, 0))); }
    { ST_eng_small6(c, 2) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    FstpF_eng_small6(c, c.esp);
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x4u);
    W32(c.eax, c.xmm[1].u[0]);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    c.ecx = Pop(c);
    return Ret(c);
}

// Vec4_LengthX87 (002AE320): the length of the 4D vector at eax on the x87 stack (in: EAX)
void Vec4_LengthX87(X86Context& c) {
    x87_push(c, double(F(c.eax + 0xCu)));
    x87_push(c, double(F(c.eax + 0x8u)));
    x87_push(c, double(F(c.eax + 0x4u)));
    x87_push(c, double(F(c.eax)));
    { double v = ST_eng_small6(c, 0); x87_push(c, v); }
    { double s = ST_eng_small6(c, 1); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double v = ST_eng_small6(c, 2); x87_push(c, v); }
    { double s = ST_eng_small6(c, 3); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST_eng_small6(c, 3); x87_push(c, v); }
    { double s = ST_eng_small6(c, 4); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST_eng_small6(c, 4); x87_push(c, v); }
    { double s = ST_eng_small6(c, 5); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST_eng_small6(c, 0) = x87_prec(c, std::sqrt(ST_eng_small6(c, 0))); }
    { ST_eng_small6(c, 4) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    return Ret(c);
}

// Vec4_NormalizeX87 (002AE5A0): the 4D vector at eax divided by its length (x87 sqrt, 1.0 over it in SSE) (in: EAX)
void Vec4_NormalizeX87(X86Context& c) {
    Push(c, c.ecx);
    x87_push(c, double(F(c.eax + 0xCu)));
    LoadSS(c, 0, R32(0x83EB20u));
    x87_push(c, double(F(c.eax + 0x8u)));
    x87_push(c, double(F(c.eax + 0x4u)));
    x87_push(c, double(F(c.eax)));
    { double v = ST_eng_small6(c, 0); x87_push(c, v); }
    { double s = ST_eng_small6(c, 1); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double v = ST_eng_small6(c, 2); x87_push(c, v); }
    { double s = ST_eng_small6(c, 3); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST_eng_small6(c, 3); x87_push(c, v); }
    { double s = ST_eng_small6(c, 4); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST_eng_small6(c, 4); x87_push(c, v); }
    { double s = ST_eng_small6(c, 5); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST_eng_small6(c, 0) = x87_prec(c, std::sqrt(ST_eng_small6(c, 0))); }
    { ST_eng_small6(c, 4) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<float>(ea) = (float)ST_eng_small6(c, 0); }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    W32(c.eax, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0xCu);
    W32(c.eax + 0x8u, c.xmm[1].u[0]);
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    c.ecx = Pop(c);
    return Ret(c);
}

// Vec3_ProjectPlaneScaled (002BCD10): the vector at the argument less the normal (eax) times their dot product
// scaled (by the second argument, multiplied when negative and divided otherwise), into edx (in: EAX, EDX)
void Vec3_ProjectPlaneScaled(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);
        goto loc_002BCD4E;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x8u);
loc_002BCD4E:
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

// Vec3_PlaneFromPoints (002BD320): three points copied to the stack and a plane made from them (the run-on part
// follows) (in: ECX, EAX)
void Vec3_PlaneFromPoints(X86Context& c) {
    c.esp = c.esp - 0x24u;
    c.edx = R32(c.esp + 0x28u);
    LoadSS(c, 0, R32(c.edx));
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x4u));
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x8u));
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.eax = c.esp;
    Push(c, c.eax);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    CallAt(c, 0x000C65C0, 0x002BD38F);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    CallAt(c, 0x000C6640, 0x002BD39E);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A2940) { decomp::AngleVectors2D(ctx); }
DECOMP_FUNC(002AE1E0) { decomp::Vec3_NormalizeX87(ctx); }
DECOMP_FUNC(002AE240) { decomp::Vec2_NormalizeX87(ctx); }
DECOMP_FUNC(002AE320) { decomp::Vec4_LengthX87(ctx); }
DECOMP_FUNC(002AE5A0) { decomp::Vec4_NormalizeX87(ctx); }
namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// Math_OneMinusSqrtOneMinus (002AFD60): 1 - sqrt(1 - x) of the argument on the x87 stack
static void Math_OneMinusSqrtOneMinus(X86Context& c) {
    x87_push(c, double(F(0x83EB20u)));  // 002AFD60 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 002AFD66 fsub [esp+0x04]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002AFD6A fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 002AFD6C fsubr [0x0083EB20]
    return Ret(c);  // 002AFD72 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFD60) { decomp::exact::Math_OneMinusSqrtOneMinus(ctx); }
DECOMP_FUNC(002BCD10) { decomp::Vec3_ProjectPlaneScaled(ctx); }
DECOMP_FUNC(002BD320) { decomp::Vec3_PlaneFromPoints(ctx); }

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

// st(i) of the x87 stack
inline double& ST_g_small6(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// Quat_UnpackW1 (002381F0): a packed short (eax) stored at esi and its partner sqrt(0x3FFF0001 - x*x) + 0.5 (x87,
// floored by 0x1F081B, _ftol) stored at esi+2, or 0 when not positive (in: EAX, ESI)
void Quat_UnpackW1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    W16(c.esi, uint16_t((c.eax & 0xFFFF)));
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    c.ecx = c.eax;
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.eax));
    c.eax = 0x3FFF0001u;
    c.eax = c.eax - c.ecx;
    ua = c.eax;
    W32(c.esp, c.eax);
    if (int32_t(ua) > 0) {
        { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
        c.esp = c.esp - 0x8u;
        { ST_g_small6(c, 0) = x87_prec(c, std::sqrt(ST_g_small6(c, 0))); }
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_g_small6(c, 0); ST_g_small6(c, 0) = x87_prec(c, (d + s)); }
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_g_small6(c, 0); x87_pop(c); }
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
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.eax));
    c.edx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
    c.eax = 0x3FFF0001u;
    c.eax = c.eax - c.edi;
    c.ecx = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));
    c.edi = c.edx;
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.edx));
    c.edx = c.ecx;
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.ecx));
    c.eax = c.eax - c.edi;
    c.eax = c.eax - c.edx;
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);
    c.edi = Pop(c);
    if (int32_t(ua) > 0) {
        { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
        c.esp = c.esp - 0x8u;
        { ST_g_small6(c, 0) = x87_prec(c, std::sqrt(ST_g_small6(c, 0))); }
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_g_small6(c, 0); ST_g_small6(c, 0) = x87_prec(c, (d + s)); }
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_g_small6(c, 0); x87_pop(c); }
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
}  // namespace
}  // namespace
DECOMP_FUNC(002381F0) { decomp::Quat_UnpackW1(ctx); }
DECOMP_FUNC(00238240) { decomp::Quat_UnpackW3(ctx); }

// ---- from qcom_small6.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small6.h, autotest.py) and in play.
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
inline double& ST_qcom_small6(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_qcom_small6(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_qcom_small6(c, 0));
    x87_pop(c);
}

// Vec3_Length (00297890): the length of the vector at eax: the sum of squares (SSE) through 0x33ACF4 (sqrt), on the
// x87 stack (in: EAX)
void Vec3_Length(X86Context& c) {
    Push(c, c.ecx);
    LoadSS(c, 2, R32(c.eax));
    LoadSS(c, 1, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.esp, c.xmm[3].u[0]);
    x87_push(c, double(F(c.esp)));
    CallAt(c, 0x0033ACF4, 0x002978C9);
    FstpF_qcom_small6(c, c.esp);
    x87_push(c, double(F(c.esp)));
    c.ecx = Pop(c);
    return Ret(c);
}

// Math_AcosClamped (002978E0): the arc cosine (_CIacos, 0x1F0FF4, x87) of the argument, returned in xmm0; pi
// (0x83ED00) when above pi or below -pi (0x83ED48)
void Math_AcosClamped(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.esp + 0x4u)));
    CallAt(c, 0x001F0FF4, 0x002978E9);
    FstpF_qcom_small6(c, c.esp + 0x4u);
    x87_push(c, double(F(c.esp + 0x4u)));
    FstpF_qcom_small6(c, c.esp + 0x4u);
    x87_push(c, double(F(0x83ED00u)));
    x87_push(c, double(F(c.esp + 0x4u)));
    da = ST_qcom_small6(c, 0); db = ST_qcom_small6(c, 1); x87_pop(c);
    { ST_qcom_small6(c, 0) = ST_qcom_small6(c, 0); x87_pop(c); }
    if (!(da > db)) {
        LoadSS(c, 1, R32(0x83ED48u));
        LoadSS(c, 0, R32(c.esp + 0x4u));
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00297920;
    }
    LoadSS(c, 0, R32(0x83ED00u));
loc_00297920:
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00297890) { decomp::Vec3_Length(ctx); }
DECOMP_FUNC(002978E0) { decomp::Math_AcosClamped(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// VM_Clear (002AF280): the VM table (0x927c38, three 0x8c-byte entries) cleared (Com_Memset32 of 0x23 words, then the tail bytes the game's inline memset writes) and the VM count 0x95f514 zeroed
void VM_Clear(X86Context& c) {
    Push(c, c.ebp);  // 002AF280 push ebp
    c.ebp = c.esp;  // 002AF281 mov ebp, esp
    c.esp = c.esp - 0xCu;  // 002AF283 sub esp, 0x0C
    Push(c, c.ebx);  // 002AF286 push ebx
    Push(c, c.esi);  // 002AF287 push esi
    W32(c.ebp - 0xCu, 0x8Cu);  // 002AF288 mov dword ptr [ebp-0x0C], 0x8C
    W32(c.ebp - 0x4u, 0x0u);  // 002AF28F mov dword ptr [ebp-0x04], 0x00
    c.esi = 0x927C38u;  // 002AF296 mov esi, 0x927C38
    goto loc_002AF2A0;  // 002AF29B jmp 0x002AF2A0
loc_002AF2A0:
    Push(c, 0x23u);  // 002AF2A0 push 0x23
    Push(c, 0x0u);  // 002AF2A2 push 0x00
    Push(c, c.esi);  // 002AF2A4 push esi
    W32(c.ebp - 0x8u, c.esi);  // 002AF2A5 mov [ebp-0x08], esi
    CallAt(c, 0x00293BE0, 0x002AF2AD);  // 002AF2A8 call 0x00293BE0
    c.esp = c.esp + 0xCu;  // 002AF2AD add esp, 0x0C
    c.ecx = R32(c.ebp - 0xCu);  // 002AF2B0 mov ecx, [ebp-0x0C]
    c.eax = c.ecx;  // 002AF2B3 mov eax, ecx
    c.ecx = c.ecx & 0x3u;  // 002AF2B5 and ecx, 0x03
    if (c.ecx == 0) goto loc_002AF2DE;  // 002AF2B8 jz 0x002AF2DE
    c.eax = c.eax & 0xFFFFFFFCu;  // 002AF2BA and eax, 0xFFFFFFFC
    c.ebx = R32(c.ebp - 0x8u);  // 002AF2BD mov ebx, [ebp-0x08]
    c.ebx = c.ebx + c.eax;  // 002AF2C0 add ebx, eax
    c.eax = R32(c.ebp - 0x4u);  // 002AF2C2 mov eax, [ebp-0x04]
    if (int32_t(c.ecx) >= int32_t(0x2u)) {  // 002AF2C8 jl 0x002AF2D7
        W16(c.ebx, uint16_t((c.eax & 0xFFFF)));  // 002AF2CA mov word ptr [ebx], ax
        if (c.ecx == 0x2u) goto loc_002AF2DE;  // 002AF2D0 jz 0x002AF2DE
        W8(c.ebx + 0x2u, uint8_t((c.eax & 0xFF)));  // 002AF2D2 mov byte ptr [ebx+0x02], al
        goto loc_002AF2DE;  // 002AF2D5 jmp 0x002AF2DE
    }
    if (c.ecx == 0x0u) goto loc_002AF2DE;  // 002AF2DA jz 0x002AF2DE
    W8(c.ebx, uint8_t((c.eax & 0xFF)));  // 002AF2DC mov byte ptr [ebx], al
loc_002AF2DE:
    c.esi = c.esi + 0x8Cu;  // 002AF2DE add esi, 0x8C
    if (int32_t(c.esi) < int32_t(0x927DDCu)) goto loc_002AF2A0;  // 002AF2EA jl 0x002AF2A0
    c.esi = Pop(c);  // 002AF2EC pop esi
    W32(0x95F514u, 0x0u);  // 002AF2ED mov dword ptr [0x0095F514], 0x00
    c.ebx = Pop(c);  // 002AF2F7 pop ebx
    c.esp = c.ebp;  // 002AF2F8 mov esp, ebp
    c.ebp = Pop(c);  // 002AF2FA pop ebp
    return Ret(c);  // 002AF2FB ret
}
}  // namespace decomp

DECOMP_FUNC(002AF280) { decomp::VM_Clear(ctx); }
