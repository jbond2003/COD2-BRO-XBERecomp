// Small script side helpers: the BRO script function table cleared, the game import slots the script code fills, an
// object's zone check, flags and a word of an entity's +0x23c part set by handle, a script camera shake, and two
// calls passed on with their arguments rearranged.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kHandles = 0x0097A968;  // {entity, serial} for each of the 0x540 handles
constexpr uint32_t kImport = 0x0095F49C;   // the game import table (pointer)
constexpr uint32_t kZoneStack = 0x0095F638;  // the streaming's zone context: its zones from +0x38

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }

uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32(c.esp, *--p);
    }
    c.esp -= 4;
    W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

// the entity of a handle: eax the entity (true), or the game's registers where it gave up (false)
bool Lookup(X86Context& c, uint32_t handle) {
    c.ecx = handle;
    c.eax = handle & 0xFFF;
    if (c.eax >= 0x540) return false;
    c.edx = R32(kHandles + 4 + c.eax * 8);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return false;
    c.eax = R32(kHandles + c.eax * 8);
    return c.eax != 0;
}

}  // namespace

// BroFuncs_Clear: the BRO script function table (0x927170, 0x34 {hash, function} pairs) zeroed and its count
// (0x92716c) too. eax and ecx 0, as the game's rep stosd leaves them
void BroFuncs_Clear(X86Context& c) {
    W32(c.esp - 4, c.edi);
    for (uint32_t i = 0; i < 0x68; i++) W32(0x00927170 + i * 4, 0);
    c.eax = 0;
    c.ecx = 0;
    W32(0x0092716C, 0);
}

// Vec_UpFromHeight (object, unused, out): out = (0, the object's +0x50, 0); eax out, xmm0 the height, xmm1 zero
void Vec_UpFromHeight(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 4);
    c.xmm[0].u[0] = R32(c.eax + 0x50);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.eax = R32(esp0 + 0x0C);
    c.xmm[1].u[0] = c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
    W32(c.eax, c.xmm[1].u[0]);
    W32(c.eax + 4, c.xmm[0].u[0]);
    W32(c.eax + 8, c.xmm[1].u[0]);
}

// Obj_ZoneIdle (object): in al, whether the object has a zone (+0x28, -1 none) that is loaded (the zone context's
// +0x38 list) with nothing at its +0xdc; the rest of eax and ecx as the game leaves them
void Obj_ZoneIdle(X86Context& c) {
    c.eax = R32(c.esp + 4);
    if (c.eax != 0) {
        c.eax = R32(c.eax + 0x28);
        if (c.eax != 0xFFFFFFFFu) {
            c.ecx = R32(kZoneStack);
            c.eax = R32(c.ecx + c.eax * 4 + 0x38);
            if (c.eax != 0) {
                c.ecx = R32(c.eax + 0xDC);
                c.eax = (c.eax & 0xFFFFFF00u) | (c.ecx == 0 ? 1u : 0u);
                return;
            }
        }
    }
    c.eax &= 0xFFFFFF00u;
}

// Ent_SetPartByte58C (handle, value): the word at +0x58c of the entity's +0x23c part set to the value's low byte
void Ent_SetPartByte58C(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4))) return;
    c.eax = R32(c.eax + 0x23C);
    if (c.eax == 0) return;
    c.ecx = kernel::G<uint8_t>(esp0 + 8);
    W32(c.eax + 0x58C, c.ecx);
}

// Ent_SetPartFlag (handle, off): the bit of the +0x23c part's flags (+0x2c) cleared when off is not 0, set when it is
void Ent_SetPartFlag(X86Context& c, uint32_t bit) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4))) return;
    c.ecx = R32(c.eax + 0x23C);
    if (c.ecx == 0) return;
    const uint8_t off = kernel::G<uint8_t>(esp0 + 8);
    c.ecx = (c.ecx & 0xFFFFFF00u) | off;
    c.eax = R32(c.eax + 0x23C);
    c.ecx = R32(c.eax + 0x2C);
    c.ecx = off != 0 ? (c.ecx & ~bit) : (c.ecx | bit);
    W32(c.eax + 0x2C, c.ecx);
}

// BroScr_ShakeCamera (scale, seconds, origin, radius): CG_StartShakeCamera (0x27fe10: origin in eax, scale in xmm0;
// the milliseconds, seconds * 1000 + 0.5 truncated, and the radius on the stack)
void BroScr_ShakeCamera(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 0x10);
    c.xmm[0].u[0] = R32(esp0 + 8);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.xmm[0].f[0] = c.xmm[0].f[0] * g(0x0083EB9C);
    c.xmm[0].f[0] = c.xmm[0].f[0] + g(0x0083EB24);
    const uint32_t radius = c.eax;
    c.eax = R32(esp0 + 0x0C);
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[0].u[0] = R32(esp0 + 4);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    Raw(0x0027FE10, {c.ecx, radius}, 0x0030234F);
}

// BroScr_SetImports: the script code's functions put in the game import table's slots +0x654 ... +0x680
void BroScr_SetImports(X86Context& c) {
    static const uint32_t fns[12] = {0x00302EE0, 0x00303A70, 0x00303A40, 0x00303A10, 0x00302E60, 0x00302D60,
                                     0x003039E0, 0x003039B0, 0x00303980, 0x00302C90, 0x003026C0, 0x00302640};
    uint32_t X86Context::* const regs[3] = {&X86Context::eax, &X86Context::ecx, &X86Context::edx};
    for (uint32_t i = 0; i < 12; i++) {
        c.*regs[i % 3] = R32(kImport);
        W32(c.*regs[i % 3] + 0x654 + i * 4, fns[i]);
    }
}

// Ent_ByHandleThen (handle, ...): with the handle's entity in the handle's slot, the game jumps into 0x2e91f0 (which
// returns to the caller); nothing without an entity. Returns whether the jump was made
bool Ent_ByHandleThen(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4))) return false;
    W32(esp0 + 4, c.eax);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, 0x002E91F0);
    }
    c.esp = esp0;
    return true;
}

// Ent_CallWithZero (a, b, c, d): 0x3051c0 with (a, b, c, 0, d)
void Ent_CallWithZero(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 0x10);
    c.ecx = R32(esp0 + 0x0C);
    c.edx = R32(esp0 + 8);
    const uint32_t d = c.eax;
    c.eax = R32(esp0 + 4);
    Raw(0x003051C0, {c.eax, c.edx, c.ecx, 0, d}, 0x003056BB);
}

}  // namespace decomp

DECOMP_FUNC(002F4FF0) {
    decomp::BroFuncs_Clear(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5B60) {
    decomp::Vec_UpFromHeight(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F6130) {
    decomp::Obj_ZoneIdle(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F7A50) {
    decomp::Ent_SetPartByte58C(ctx);
    decomp::ReturnCdecl(ctx);
}
// the part's flags 0x200000, 0x100000 and 0x80000
DECOMP_FUNC(002F7B60) {
    decomp::Ent_SetPartFlag(ctx, 0x200000);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F7BC0) {
    decomp::Ent_SetPartFlag(ctx, 0x100000);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F7C20) {
    decomp::Ent_SetPartFlag(ctx, 0x80000);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00302320) {
    decomp::BroScr_ShakeCamera(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00303BB0) {
    decomp::BroScr_SetImports(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00305110) {
    decomp::Ent_ByHandleThen(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003056A0) {
    decomp::Ent_CallWithZero(ctx);
    decomp::ReturnCdecl(ctx);
}
