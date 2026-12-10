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

// Lerp (00293230): xmm1 plus (xmm0 less xmm1) times the argument (in: XMM0, XMM1)
void Lerp(X86Context& c) {
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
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
DECOMP_FUNC(00293230) { decomp::Lerp(ctx); }
DECOMP_FUNC(00294250) { decomp::AngleNormalizeShort(ctx); }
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
