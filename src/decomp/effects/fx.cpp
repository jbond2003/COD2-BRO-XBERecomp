// effects / fx: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"

// ---- from cg_com_small3.cpp ----
// Small client game, view, rumble, cvar, string and common helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/cg_com_small3.h).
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

// FxParticleComponent_StopAfter (00293120): / 0x00293150 (slot 7): flags +0x2a |= 3 and both timers (+0x18, +0x1c)
// = delay; the particle one also stops its system (definition +0x2c, system +4).
void FxParticleComponent_StopAfter(X86Context& c) {
    W8(c.ecx + 0x2Au, uint8_t(uint32_t(R8(c.ecx + 0x2Au)) | 0x3u));
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);
    c.ecx = R32(c.ecx + 0x2Cu);
    if (c.ecx == 0) goto loc_00293147;
    c.ecx = R32(c.ecx + 0x4u);
    if (c.ecx == 0) goto loc_00293147;
    CallAt(c, 0x00094800, 0x00293147);
loc_00293147:
    return Ret(c, 0x4);
}

// FxSoundComponent_StopAfter (00293150)
void FxSoundComponent_StopAfter(X86Context& c) {
    W8(c.ecx + 0x2Au, uint8_t(uint32_t(R8(c.ecx + 0x2Au)) | 0x3u));
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);
    return Ret(c, 0x4);
}

// MemHook_FreeIndirect (002968E0)
void MemHook_FreeIndirect(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.eax);
    W32(c.esp + 0x4u, c.ecx);
    return Jump(c, 0x000428D0);
}

// FxParticleComponent_SetValue (00296940): (FxParticleComponent vtable slot 9): +0x14 = value, also +8 of the
// object at +0x2c when set.
void FxParticleComponent_SetValue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    W32(c.ecx + 0x14u, c.eax);
    c.ecx = R32(c.ecx + 0x2Cu);
    if (c.ecx != 0) {
        W32(c.ecx + 0x8u, c.eax);
    }
    return Ret(c, 0x4);
}

// FxSoundComponent_IsBusy (002986E0)
void FxSoundComponent_IsBusy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);
    ua = (c.eax & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    if ((ua & ub) == 0) goto loc_0029874B;
    c.ecx = R32(c.ecx + 0x64u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029874B;
    c.esi = R32(c.eax * 8 + 0x962864u);
    c.edx = c.ecx;
    c.edx = c.edx >> 12u;
    if (c.edx != c.esi) goto loc_0029874B;
    c.edx = R32(c.eax * 8 + 0x962860u);
    if (c.edx == 0) goto loc_0029874B;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029873B;
    c.edx = R32(c.eax * 8 + 0x962864u);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0029873B;
    c.esi = R32(c.eax * 8 + 0x962860u);
loc_0029873B:
    CallAt(c, 0x002B6C80, 0x00298740);
    if ((c.eax & 0xFF) == 0) goto loc_0029874B;
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
loc_0029874B:
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// FxSoundComponent_IsState3 (00298750): (sound vtable +0x28): 1 without a live channel, 0 without a voice, else
// voice state 3.
void FxSoundComponent_IsState3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.ecx + 0x64u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    ua = c.eax; ub = 0x200u;
    Push(c, c.esi);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002987BE;
    c.esi = R32(c.eax * 8 + 0x962864u);
    c.edx = c.ecx;
    c.edx = c.edx >> 12u;
    if (c.edx != c.esi) goto loc_002987BE;
    c.eax = R32(c.eax * 8 + 0x962860u);
    if (c.eax == 0) goto loc_002987BE;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002987A2;
    c.esi = R32(c.eax * 8 + 0x962864u);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.esi) goto loc_002987A2;
    c.edx = R32(c.eax * 8 + 0x962860u);
loc_002987A2:
    c.edx = R32(c.edx);
    if (c.edx == 0xFFFFFFFFu) {
        SetLow8(c.eax, 0u);
        c.esi = Pop(c);
        return Ret(c);
    }
    Push(c, c.edx);
    CallAt(c, 0x000C4400, 0x002987B3);
    c.esp = c.esp + 0x4u;
    SetLow8(c.eax, (c.eax == 0x3u) ? 1u : 0u);
    c.esi = Pop(c);
    return Ret(c);
loc_002987BE:
    SetLow8(c.eax, 0x1u);
    c.esi = Pop(c);
    return Ret(c);
}

// FxShakeRumbleComponent_ScaleParam (0029AED0): (slot 2): the rumble's (+0x60) scale, when it has one.
void FxShakeRumbleComponent_ScaleParam(X86Context& c) {
    c.eax = R32(c.ecx + 0x60u);
    if (c.eax != 0) {
        c.edx = R32(0x95F5C4u);
        LoadSS(c, 0, R32(c.esp + 0x8u));
        Push(c, c.eax);
        CallAt(c, 0x00298BA0, 0x0029AEE9);
    }
    return Ret(c, 0x8);
}

// FxShakeRumbleComponent_IsDone (0029AEF0): (shake/rumble): not done while its sound (+0x64) has +0x3c or its
// rumble (+0x60) is active.
void FxShakeRumbleComponent_IsDone(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0029AF23;
    c.eax = R32(c.ecx + 0x64u);
    if (c.eax != 0) {
        c.edx = R32(c.eax + 0x3Cu);
        if (c.edx != 0) goto loc_0029AF20;
    }
    c.ecx = R32(c.ecx + 0x60u);
    c.edx = R32(0x95F5C4u);
    Push(c, c.ecx);
    CallAt(c, 0x00298C50, 0x0029AF16);
    if ((c.eax & 0xFF) != 0) goto loc_0029AF20;
    c.eax = 0x1u;
    return Ret(c);
loc_0029AF20:
    c.eax = 0u;
    return Ret(c);
loc_0029AF23:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(00293120) { decomp::FxParticleComponent_StopAfter(ctx); }
DECOMP_FUNC(00293150) { decomp::FxSoundComponent_StopAfter(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// FxComponentB_ClearSlot (00293530)
static void FxComponentB_ClearSlot(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00293530 mov eax, [esp+0x04]
    W32(c.ecx + c.eax * 4 + 0x4u, 0x0u);  // 00293534 mov dword ptr [ecx+eax*4+0x04], 0x00
    return Ret(c, 0x4);  // 0029353C ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00293530) { decomp::exact::FxComponentB_ClearSlot(ctx); }
DECOMP_FUNC(002968E0) { decomp::MemHook_FreeIndirect(ctx); }
DECOMP_FUNC(00296940) { decomp::FxParticleComponent_SetValue(ctx); }
DECOMP_FUNC(002986E0) { decomp::FxSoundComponent_IsBusy(ctx); }
DECOMP_FUNC(00298750) { decomp::FxSoundComponent_IsState3(ctx); }
DECOMP_FUNC(0029AED0) { decomp::FxShakeRumbleComponent_ScaleParam(ctx); }
DECOMP_FUNC(0029AEF0) { decomp::FxShakeRumbleComponent_IsDone(ctx); }
namespace decomp::exact {
// FxSoundComponent_Stop (0029D6E0): (sound vtable +0x10): S_StopChannel on the handle's (+0x64) live channel.
static void FxSoundComponent_Stop(X86Context& c) {
    c.ecx = R32(c.ecx + 0x64u);  // 0029D6E0 mov ecx, [ecx+0x64]
    c.eax = c.ecx;  // 0029D6E3 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029D6E5 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029D738;  // 0029D6EF jnl 0x0029D738
    c.edx = c.ecx;  // 0029D6F1 mov edx, ecx
    Push(c, c.edi);  // 0029D6F3 push edi
    c.edi = R32(c.eax * 8 + 0x962864u);  // 0029D6F4 mov edi, [eax*8+0x962864]
    c.edx = c.edx >> 12u;  // 0029D6FB shr edx, 0x0C
    if (c.edx != c.edi) goto loc_0029D737;  // 0029D700 jnz 0x0029D737
    c.eax = R32(c.eax * 8 + 0x962860u);  // 0029D702 mov eax, [eax*8+0x962860]
    if (c.eax == 0) goto loc_0029D737;  // 0029D70B jz 0x0029D737
    c.eax = c.ecx;  // 0029D70D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029D70F and eax, 0xFFF
    c.edi = 0u;  // 0029D714 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029D732;  // 0029D71B jnl 0x0029D732
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0029D71D mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0029D724 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0029D732;  // 0029D729 jnz 0x0029D732
    c.edi = R32(c.eax * 8 + 0x962860u);  // 0029D72B mov edi, [eax*8+0x962860]
loc_0029D732:
    CallAt(c, 0x002C3400, 0x0029D737);  // 0029D732 call 0x002C3400
loc_0029D737:
    c.edi = Pop(c);  // 0029D737 pop edi
loc_0029D738:
    return Ret(c);  // 0029D738 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029D6E0) { decomp::exact::FxSoundComponent_Stop(ctx); }

// ---- from cg_shake.cpp ----
// The camera shake's noise, decompiled: a shake channel's value at the current time, a sum of octaves of 1D
// gradient noise, and a shake's scale by the camera's distance.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// CameraShake_SetDistanceScale (ebx the shake's origin or none; the shake and a range, ret 8): the shake's scale
// (+0x2c) is the global shake scale (0x964b80) over a distance: without an origin twice the scale (0x83eba8); else
// the camera's distance (the view matrix 0x62250's translation less the origin; the length by rsqrtss and one
// Newton step, a zero or NaN square kept as is) times the range, at least twice the scale; a distance of 0 gives the
// scale itself. Its frame is 16-aligned below the entry; answers the shake
uint32_t CameraShake_SetDistanceScale(uint32_t origin, uint32_t shake, float range) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = ((entry - 4) & ~15u) - 0x68;  // push ebp, the aligned frame
    ctx.esp = a - 8;                                 // push esi, edi
    const float scale = title_global<float>(0x00964B80);
    title_global<float>(a + 4) = scale;
    float d;
    if (origin == 0) {
        d = scale * g(0x0083EBA8);
    } else {
        const uint32_t view = Call(0x00062250, {});
        for (uint32_t k = 0; k < 0x40; k += 4) kernel::W32(a + 0x28 + k, at<uint32_t>(view, k));
        float v[3];
        for (uint32_t i = 0; i < 3; i++) {
            v[i] = title_global<float>(a + 0x58 + i * 4) - at<float>(origin, i * 4);
            v[i] = v[i] * v[i];
        }
        float square = v[0] + v[1];
        square = square + v[2];
        for (int i = 0; i < 4; i++) ctx.xmm[2].f[i] = v[1];  // xmm2 as the game leaves it (the y lane spread)
        const float zero = g(0x0082E680);
        float distance = square;
        if (!(square == zero || square != square || zero != zero)) {
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].u[i] = at<uint32_t>(0x0082E670, i * 4);
            const float y = 1.0f / std::sqrt(square);  // rsqrtss, exact as recompiled
            const float sy = square * y;
            const float syy = sy * y;
            float h = g(0x0082E660) - syy;
            h = h * sy;
            distance = h * g(0x0082E670);
            // xmm3 as the game leaves it: s y y, then the other lanes of the squared difference
            ctx.xmm[3].f[0] = syy;
            ctx.xmm[3].f[1] = v[1];
            ctx.xmm[3].f[2] = v[2];
            const float w = title_global<float>(a + 0x64) - at<float>(origin, 0x0C);
            ctx.xmm[3].f[3] = w * w;
        }
        d = distance * range;
        const float least = scale * g(0x0083EBA8);
        if (least > d) d = least;
    }
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    const float zero = g(0x0083EAFC);
    if (d == zero) {  // ordered equal
        ctx.xmm[0].f[0] = g(0x0083EB20);
        at<float>(shake, 0x2C) = ctx.xmm[0].f[0];
        ctx.xmm[1].f[0] = scale * at<float>(shake, 0x2C);
    } else {
        ctx.xmm[0].f[0] = d;
        for (int i = 0; i < 4; i++) ctx.xmm[2].u[i] = 0;
        ctx.xmm[2].f[0] = g(0x0083EB20) / d;
        at<float>(shake, 0x2C) = ctx.xmm[2].f[0];
        ctx.xmm[1].f[0] = scale * ctx.xmm[2].f[0];
    }
    at<float>(shake, 0x2C) = ctx.xmm[1].f[0];
    ctx.esp = entry;
    return shake;
}
}  // namespace
}  // namespace

// the origin in ebx; the shake and the range (ret 8)
DECOMP_FUNC(002C94D0) {
    ctx.eax = decomp::CameraShake_SetDistanceScale(ctx.ebx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// ---- from cgame.cpp ----
// The client game's view and drawing helpers, decompiled. Adapted from cgame.cpp of SmokeDoggy044's CoD2 BRO custom
// engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his. Each function was checked against
// the game's own code; where his version adds a feature of his engine, this one keeps the game's behaviour.
namespace decomp {

// the DObj handle of a weapon's model (cg_weaponInfo 0x00975fa8, 0xc4 bytes each: +0x00 the weapon's model data, its
// handle at +0x8c) into out; 0 for a weapon without one. ecx: the handle (the caller hands eax and ecx on as they are)
uint32_t WeaponModel_GetDObjHandle(uint32_t weapon, uint32_t out) {
    uint32_t handle = title_global<uint32_t>(0x00975FA8 + weapon * 0xC4);
    if (handle != 0) handle = at<uint32_t>(handle, 0x8C);
    title_global<uint32_t>(out) = handle;
    return handle;
}
}  // namespace

// the weapon in ecx, out in eax
DECOMP_FUNC(00278E30) {
    ctx.ecx = decomp::WeaponModel_GetDObjHandle(ctx.ecx, ctx.eax);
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

// PtrVector_Insert: count copies of a value inserted into a pointer vector at a position (std::vector::insert): in place when it fits, else a new block of the grown size (0x42c10) with the old parts copied around the new ones and the old block freed, under its SEH frame
void PtrVector_Insert(X86Context& c) {
    Push(c, c.ebp);  // 00028C70 push ebp
    c.ebp = c.esp;  // 00028C71 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00028C73 push 0xFFFFFFFF
    Push(c, 0x372910u);  // 00028C75 push 0x372910
    c.eax = R32(c.fs_base);  // 00028C7A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00028C80 push eax
    W32(c.fs_base, c.esp);  // 00028C81 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00028C88 sub esp, 0x40
    Push(c, c.ebx);  // 00028C8B push ebx
    Push(c, c.esi);  // 00028C8C push esi
    Push(c, c.edi);  // 00028C8D push edi
    W32(c.ebp - 0x10u, c.esp);  // 00028C8E mov [ebp-0x10], esp
    c.ebx = c.ecx;  // 00028C91 mov ebx, ecx
    c.esi = c.edx;  // 00028C93 mov esi, edx
    c.eax = R32(c.ebp + 0xCu);  // 00028C95 mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax);  // 00028C98 mov ecx, [eax]
    W32(c.ebp - 0x18u, c.ecx);  // 00028C9A mov [ebp-0x18], ecx
    c.ecx = R32(c.esi + 0x4u);  // 00028C9D mov ecx, [esi+0x04]
    if (c.ecx == 0) {  // 00028CA2 jnz 0x00028CA8
        c.eax = 0u;  // 00028CA4 xor eax, eax
        goto loc_00028CB0;  // 00028CA6 jmp 0x00028CB0
    }
    c.eax = R32(c.esi + 0xCu);  // 00028CA8 mov eax, [esi+0x0C]
    c.eax = c.eax - c.ecx;  // 00028CAB sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00028CAD sar eax, 0x02
loc_00028CB0:
    if (c.ebx == 0) goto loc_00028EBC;  // 00028CB2 jz 0x00028EBC
    if (c.ecx == 0) {  // 00028CBA jnz 0x00028CC0
        c.edx = 0u;  // 00028CBC xor edx, edx
        goto loc_00028CC8;  // 00028CBE jmp 0x00028CC8
    }
    c.edx = R32(c.esi + 0x8u);  // 00028CC0 mov edx, [esi+0x08]
    c.edx = c.edx - c.ecx;  // 00028CC3 sub edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00028CC5 sar edx, 0x02
loc_00028CC8:
    c.edi = 0x3FFFFFFFu;  // 00028CC8 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.edx;  // 00028CCD sub edi, edx
    if (c.edi < c.ebx) {  // 00028CD1 jnb 0x00028CD8
        CallAt(c, 0x000156F0, 0x00028CD8);  // 00028CD3 call 0x000156F0
    }
    if (c.ecx == 0) {  // 00028CDA jnz 0x00028CE0
        c.edx = 0u;  // 00028CDC xor edx, edx
        goto loc_00028CE8;  // 00028CDE jmp 0x00028CE8
    }
    c.edx = R32(c.esi + 0x8u);  // 00028CE0 mov edx, [esi+0x08]
    c.edx = c.edx - c.ecx;  // 00028CE3 sub edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00028CE5 sar edx, 0x02
loc_00028CE8:
    c.edx = c.edx + c.ebx;  // 00028CE8 add edx, ebx
    if (c.eax >= c.edx) goto loc_00028DED;  // 00028CEC jnb 0x00028DED
    c.edx = c.eax;  // 00028CF2 mov edx, eax
    c.edx = c.edx >> 1u;  // 00028CF4 shr edx, 0x01
    c.edi = 0x3FFFFFFFu;  // 00028CF6 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.edx;  // 00028CFB sub edi, edx
    if (c.edi < c.eax) {  // 00028CFF jnb 0x00028D05
        c.eax = 0u;  // 00028D01 xor eax, eax
        goto loc_00028D07;  // 00028D03 jmp 0x00028D07
    }
    c.eax = c.eax + c.edx;  // 00028D05 add eax, edx
loc_00028D07:
    if (c.ecx == 0) {  // 00028D09 jnz 0x00028D0F
        c.edx = 0u;  // 00028D0B xor edx, edx
        goto loc_00028D17;  // 00028D0D jmp 0x00028D17
    }
    c.edx = R32(c.esi + 0x8u);  // 00028D0F mov edx, [esi+0x08]
    c.edx = c.edx - c.ecx;  // 00028D12 sub edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00028D14 sar edx, 0x02
loc_00028D17:
    c.edx = c.edx + c.ebx;  // 00028D17 add edx, ebx
    if (c.eax >= c.edx) goto loc_00028D2F;  // 00028D1B jnb 0x00028D2F
    if (c.ecx == 0) {  // 00028D1F jnz 0x00028D25
        c.eax = 0u;  // 00028D21 xor eax, eax
        goto loc_00028D2D;  // 00028D23 jmp 0x00028D2D
    }
    c.eax = R32(c.esi + 0x8u);  // 00028D25 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 00028D28 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00028D2A sar eax, 0x02
loc_00028D2D:
    c.eax = c.eax + c.ebx;  // 00028D2D add eax, ebx
loc_00028D2F:
    c.eax = c.eax << 2u;  // 00028D2F shl eax, 0x02
    W32(c.ebp - 0x28u, c.eax);  // 00028D32 mov [ebp-0x28], eax
    Push(c, c.eax);  // 00028D35 push eax
    CallAt(c, 0x00042C10, 0x00028D3B);  // 00028D36 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00028D3B add esp, 0x04
    W32(c.ebp - 0x20u, c.eax);  // 00028D3E mov [ebp-0x20], eax
    W32(c.ebp - 0x4u, 0x0u);  // 00028D41 mov dword ptr [ebp-0x04], 0x00
    c.edx = R32(c.ebp + 0x8u);  // 00028D48 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 00028D4B push edx
    Push(c, c.esi);  // 00028D4C push esi
    c.ecx = c.eax;  // 00028D4D mov ecx, eax
    c.edx = R32(c.esi + 0x4u);  // 00028D4F mov edx, [esi+0x04]
    CallAt(c, 0x0001B620, 0x00028D57);  // 00028D52 call 0x0001B620
    c.edi = c.eax;  // 00028D57 mov edi, eax
    W32(c.ebp - 0x24u, c.edi);  // 00028D59 mov [ebp-0x24], edi
    W32(c.ebp - 0x30u, c.edi);  // 00028D5C mov [ebp-0x30], edi
    c.eax = R32(c.ebp - 0x34u);  // 00028D5F mov eax, [ebp-0x34]
    W8(c.ebp - 0x11u, uint8_t((c.eax & 0xFF)));  // 00028D62 mov byte ptr [ebp-0x11], al
    Push(c, c.eax);  // 00028D65 push eax
    Push(c, c.ebx);  // 00028D66 push ebx
    Push(c, c.edi);  // 00028D67 push edi
    c.edx = c.ebp - 0x18u;  // 00028D68 lea edx, [ebp-0x18]
    CallAt(c, 0x0001B810, 0x00028D70);  // 00028D6B call 0x0001B810
    c.esp = c.esp + 0xCu;  // 00028D70 add esp, 0x0C
    c.edi = c.edi + c.ebx * 4;  // 00028D73 lea edi, [edi+ebx*4]
    W32(c.ebp - 0x24u, c.edi);  // 00028D76 mov [ebp-0x24], edi
    c.eax = R32(c.esi + 0x8u);  // 00028D79 mov eax, [esi+0x08]
    Push(c, c.eax);  // 00028D7C push eax
    Push(c, c.esi);  // 00028D7D push esi
    c.ecx = c.edi;  // 00028D7E mov ecx, edi
    c.edx = R32(c.ebp + 0x8u);  // 00028D80 mov edx, [ebp+0x08]
    CallAt(c, 0x0001B620, 0x00028D88);  // 00028D83 call 0x0001B620
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00028D88 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.esi + 0x4u);  // 00028D8F mov ecx, [esi+0x04]
    if (c.ecx == 0) {  // 00028D94 jnz 0x00028D9A
        c.eax = 0u;  // 00028D96 xor eax, eax
        goto loc_00028DA2;  // 00028D98 jmp 0x00028DA2
    }
    c.eax = R32(c.esi + 0x8u);  // 00028D9A mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 00028D9D sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00028D9F sar eax, 0x02
loc_00028DA2:
    c.ebx = c.ebx + c.eax;  // 00028DA2 add ebx, eax
    if (c.ecx != 0) {  // 00028DA6 jz 0x00028DB1
        Push(c, c.ecx);  // 00028DA8 push ecx
        CallAt(c, 0x000428D0, 0x00028DAE);  // 00028DA9 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00028DAE add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x28u);  // 00028DB1 mov ecx, [ebp-0x28]
    c.eax = R32(c.ebp - 0x20u);  // 00028DB4 mov eax, [ebp-0x20]
    c.ecx = c.ecx + c.eax;  // 00028DB7 add ecx, eax
    W32(c.esi + 0xCu, c.ecx);  // 00028DB9 mov [esi+0x0C], ecx
    c.edx = c.eax + c.ebx * 4;  // 00028DBC lea edx, [eax+ebx*4]
    W32(c.esi + 0x8u, c.edx);  // 00028DBF mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.eax);  // 00028DC2 mov [esi+0x04], eax
    c.ecx = R32(c.ebp - 0xCu);  // 00028DC5 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028DC8 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028DCF pop edi
    c.esi = Pop(c);  // 00028DD0 pop esi
    c.ebx = Pop(c);  // 00028DD1 pop ebx
    c.esp = c.ebp;  // 00028DD2 mov esp, ebp
    c.ebp = Pop(c);  // 00028DD4 pop ebp
    return Ret(c, 0x8);  // 00028DD5 ret 0x08
loc_00028DED:
    c.edx = R32(c.esi + 0x8u);  // 00028DED mov edx, [esi+0x08]
    W32(c.ebp - 0x2Cu, c.edx);  // 00028DF0 mov [ebp-0x2C], edx
    c.ecx = c.edx;  // 00028DF3 mov ecx, edx
    c.edi = R32(c.ebp + 0x8u);  // 00028DF5 mov edi, [ebp+0x08]
    c.ecx = c.ecx - c.edi;  // 00028DF8 sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 00028DFA sar ecx, 0x02
    c.eax = c.ebx * 4;  // 00028DFD lea eax, [ebx*4]
    W32(c.ebp - 0x1Cu, c.eax);  // 00028E04 mov [ebp-0x1C], eax
    if (c.ecx >= c.ebx) goto loc_00028E84;  // 00028E09 jnb 0x00028E84
    c.eax = c.eax + c.edi;  // 00028E0B add eax, edi
    c.ecx = R32(c.ebp - 0x38u);  // 00028E0D mov ecx, [ebp-0x38]
    Push(c, c.ecx);  // 00028E10 push ecx
    Push(c, c.eax);  // 00028E11 push eax
    Push(c, c.edi);  // 00028E12 push edi
    CallAt(c, 0x0001B880, 0x00028E18);  // 00028E13 call 0x0001B880
    c.esp = c.esp + 0xCu;  // 00028E18 add esp, 0x0C
    W32(c.ebp - 0x4u, 0x2u);  // 00028E1B mov dword ptr [ebp-0x04], 0x02
    c.eax = R32(c.esi + 0x8u);  // 00028E22 mov eax, [esi+0x08]
    c.edx = c.eax;  // 00028E25 mov edx, eax
    c.edx = c.edx - c.edi;  // 00028E27 sub edx, edi
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00028E29 sar edx, 0x02
    c.ebx = c.ebx - c.edx;  // 00028E2C sub ebx, edx
    W32(c.ebp - 0x3Cu, c.ebx);  // 00028E2E mov [ebp-0x3C], ebx
    W32(c.ebp - 0x40u, c.eax);  // 00028E31 mov [ebp-0x40], eax
    W32(c.ebp - 0x44u, c.eax);  // 00028E34 mov [ebp-0x44], eax
    c.ecx = R32(c.ebp - 0x48u);  // 00028E37 mov ecx, [ebp-0x48]
    W8(c.ebp - 0x12u, uint8_t((c.ecx & 0xFF)));  // 00028E3A mov byte ptr [ebp-0x12], cl
    Push(c, c.ecx);  // 00028E3D push ecx
    Push(c, c.ebx);  // 00028E3E push ebx
    Push(c, c.eax);  // 00028E3F push eax
    c.edx = c.ebp - 0x18u;  // 00028E40 lea edx, [ebp-0x18]
    CallAt(c, 0x0001B810, 0x00028E48);  // 00028E43 call 0x0001B810
    c.esp = c.esp + 0xCu;  // 00028E48 add esp, 0x0C
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00028E4B mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = R32(c.ebp - 0x1Cu);  // 00028E52 mov eax, [ebp-0x1C]
    c.edx = R32(c.esi + 0x8u);  // 00028E55 mov edx, [esi+0x08]
    c.edx = c.edx + c.eax;  // 00028E58 add edx, eax
    W32(c.esi + 0x8u, c.edx);  // 00028E5A mov [esi+0x08], edx
    c.esi = c.edx;  // 00028E5D mov esi, edx
    c.esi = c.esi - c.eax;  // 00028E5F sub esi, eax
    if (c.edi == c.esi) goto loc_00028EBC;  // 00028E63 jz 0x00028EBC
loc_00028E65:
    c.eax = R32(c.ebp - 0x18u);  // 00028E65 mov eax, [ebp-0x18]
    W32(c.edi, c.eax);  // 00028E68 mov [edi], eax
    c.edi = c.edi + 0x4u;  // 00028E6A add edi, 0x04
    if (c.edi != c.esi) goto loc_00028E65;  // 00028E6F jnz 0x00028E65
    c.ecx = R32(c.ebp - 0xCu);  // 00028E71 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028E74 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028E7B pop edi
    c.esi = Pop(c);  // 00028E7C pop esi
    c.ebx = Pop(c);  // 00028E7D pop ebx
    c.esp = c.ebp;  // 00028E7E mov esp, ebp
    c.ebp = Pop(c);  // 00028E80 pop ebp
    return Ret(c, 0x8);  // 00028E81 ret 0x08
loc_00028E84:
    c.ebx = c.edx;  // 00028E84 mov ebx, edx
    c.ebx = c.ebx - c.eax;  // 00028E86 sub ebx, eax
    c.ecx = R32(c.ebp - 0x4Cu);  // 00028E88 mov ecx, [ebp-0x4C]
    Push(c, c.ecx);  // 00028E8B push ecx
    Push(c, c.edx);  // 00028E8C push edx
    Push(c, c.ebx);  // 00028E8D push ebx
    CallAt(c, 0x0001B880, 0x00028E93);  // 00028E8E call 0x0001B880
    c.esp = c.esp + 0xCu;  // 00028E93 add esp, 0x0C
    W32(c.esi + 0x8u, c.eax);  // 00028E96 mov [esi+0x08], eax
    c.eax = R32(c.ebp - 0x2Cu);  // 00028E99 mov eax, [ebp-0x2C]
    c.ecx = c.ebx;  // 00028E9C mov ecx, ebx
    c.edx = c.edi;  // 00028E9E mov edx, edi
    CallAt(c, 0x0001B640, 0x00028EA5);  // 00028EA0 call 0x0001B640
    c.edx = R32(c.ebp - 0x1Cu);  // 00028EA5 mov edx, [ebp-0x1C]
    c.eax = c.edx + c.edi * 1;  // 00028EA8 lea eax, [edx+edi*1]
    if (c.edi == c.eax) goto loc_00028EBC;  // 00028EAD jz 0x00028EBC
loc_00028EB0:
    c.ecx = R32(c.ebp - 0x18u);  // 00028EB0 mov ecx, [ebp-0x18]
    W32(c.edi, c.ecx);  // 00028EB3 mov [edi], ecx
    c.edi = c.edi + 0x4u;  // 00028EB5 add edi, 0x04
    if (c.edi != c.eax) goto loc_00028EB0;  // 00028EBA jnz 0x00028EB0
loc_00028EBC:
    c.ecx = R32(c.ebp - 0xCu);  // 00028EBC mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028EBF mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028EC6 pop edi
    c.esi = Pop(c);  // 00028EC7 pop esi
    c.ebx = Pop(c);  // 00028EC8 pop ebx
    c.esp = c.ebp;  // 00028EC9 mov esp, ebp
    c.ebp = Pop(c);  // 00028ECB pop ebp
    return Ret(c, 0x8);  // 00028ECC ret 0x08
}

// FxSystem_Update: an effect system's frame: its parameters swapped (0x94990), the time kept at 0x909998, its emitters updated and finished (0x9c7b0, 0x9c730), new emitters added (0x9f2d0) with their matrices (0x972c0)
void FxSystem_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x20u;  // 00094C60 sub esp, 0x20
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 00094C63 movss xmm2, dword ptr [esp+0x24]
    c.xmm[1] = X86Xmm{};  // 00094C69 xorps xmm1, xmm1
    Push(c, c.esi);  // 00094C6C push esi
    c.esi = c.ecx;  // 00094C6D mov esi, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x40u);  // 00094C6F subss xmm2, [esi+0x40]
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = c.xmm[2];  // 00094C77 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x44u);  // 00094C7A subss xmm0, [esi+0x44]
    c.eax = 0x1u;  // 00094C7F mov eax, 0x01
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00094C84 movss [esp+0x04], xmm2
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00094C8A movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.eax);  // 00094C90 mov [esp+0x0C], eax
    if (fa > fb) goto loc_00094E09;  // 00094C94 jnbe 0x00094E09
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00094E09;  // 00094C9D jnbe 0x00094E09
    Push(c, c.ebx);  // 00094CA3 push ebx
    Push(c, c.ebp);  // 00094CA4 push ebp
    c.ebp = 0u;  // 00094CA5 xor ebp, ebp
    if (int16_t(uint32_t(R16(c.esi + 0x62u))) > int16_t((c.ebp & 0xFFFF))) {  // 00094CAB jle 0x00094CB2
        CallAt(c, 0x00094990, 0x00094CB2);  // 00094CAD call 0x00094990
    }
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00094CB2 movss xmm0, dword ptr [esp+0x30]
    W32(0x909998u, c.xmm[0].u[0]);  // 00094CB8 movss [0x00909998], xmm0
    c.ebx = R32(c.esi + 0x54u);  // 00094CC0 mov ebx, [esi+0x54]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x5Au)))));  // 00094CC3 movsx eax, word ptr [esi+0x5A]
    c.ecx = c.ebx;  // 00094CC7 mov ecx, ebx
    c.eax = c.ecx + c.eax * 4;  // 00094CC9 lea eax, [ecx+eax*4]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x30u, c.ebp);  // 00094CCE mov [esp+0x30], ebp
    W32(c.esp + 0x10u, c.ebx);  // 00094CD2 mov [esp+0x10], ebx
    W32(c.esp + 0x28u, c.eax);  // 00094CD6 mov [esp+0x28], eax
    if (ua == ub) goto loc_00094DEA;  // 00094CDA jz 0x00094DEA
    Push(c, c.edi);  // 00094CE0 push edi
loc_00094CE1:
    c.ecx = R32(c.esi + 0x48u);  // 00094CE1 mov ecx, [esi+0x48]
    c.edx = R32(c.ecx + 0x50u);  // 00094CE4 mov edx, [ecx+0x50]
    c.edi = R32(c.ebx);  // 00094CE7 mov edi, [ebx]
    ua = c.edi;
    LoadSS(c, 1, R32(c.edx + c.ebp * 1 + 0x8u));  // 00094CEB movss xmm1, dword ptr [edx+ebp*1+0x08]
    c.eax = c.edx + c.ebp * 1;  // 00094CF1 lea eax, [edx+ebp*1]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00094CF4 movss [esp+0x20], xmm1
    if (ua == 0) goto loc_00094E10;  // 00094CFA jz 0x00094E10
    SetLow16(c.ecx, uint32_t(R16(c.edi + 0xAEu)));  // 00094D00 mov cx, word ptr [edi+0xAE]
    SetLow8(c.edx, (c.ecx & 0xFF));  // 00094D07 mov dl, cl
    SetLow8(c.edx, (c.edx & 0xFF) >> 2u);  // 00094D09 shr dl, 0x02
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00094D0F jz 0x00094D32
        c.ecx = R32(0x909F60u);  // 00094D11 mov ecx, [0x00909F60]
        Push(c, 0x0u);  // 00094D17 push 0x00
        Push(c, c.edi);  // 00094D19 push edi
        CallAt(c, 0x0009F350, 0x00094D1F);  // 00094D1A call 0x0009F350
        W32(c.ebx, 0x0u);  // 00094D1F mov dword ptr [ebx], 0x00
        W32(c.esp + 0x18u, 0x0u);  // 00094D25 mov dword ptr [esp+0x18], 0x00
        goto loc_00094DCA;  // 00094D2D jmp 0x00094DCA
    }
    c.eax = R32(c.eax + 0x10u);  // 00094D32 mov eax, [eax+0x10]
    if (c.eax != 0) {  // 00094D37 jz 0x00094D62
        W32(c.edi, c.eax);  // 00094D39 mov [edi], eax
        c.eax = R32(c.esp + 0x34u);  // 00094D3B mov eax, [esp+0x34]
        c.ecx = R32(c.esi + 0x48u);  // 00094D3F mov ecx, [esi+0x48]
        Push(c, c.eax);  // 00094D42 push eax
        CallAt(c, 0x000965A0, 0x00094D48);  // 00094D43 call 0x000965A0
        c.ecx = 0u;  // 00094D48 xor ecx, ecx
        SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 00094D4C setnz cl
        c.edx = 0u;  // 00094D4F xor edx, edx
        SetLow16(c.edx, uint32_t(R16(c.edi + 0xAEu)));  // 00094D51 mov dx, word ptr [edi+0xAE]
        c.edx = c.edx & 0xFFFEu;  // 00094D58 and edx, 0xFFFE
        c.ecx = c.ecx | c.edx;  // 00094D5E or ecx, edx
        goto loc_00094D6E;  // 00094D60 jmp 0x00094D6E
    }
    W32(c.edi, 0x0u);  // 00094D62 mov dword ptr [edi], 0x00
    c.ecx = c.ecx & 0xFFFEu;  // 00094D68 and ecx, 0xFFFE
loc_00094D6E:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00094D6E movss xmm0, dword ptr [esp+0x10]
    W16(c.edi + 0xAEu, uint16_t((c.ecx & 0xFFFF)));  // 00094D74 mov word ptr [edi+0xAE], cx
    c.eax = R32(c.esi + 0x48u);  // 00094D7B mov eax, [esi+0x48]
    c.ecx = R32(c.eax + 0x50u);  // 00094D7E mov ecx, [eax+0x50]
    c.edx = R32(c.esi + 0x4Cu);  // 00094D81 mov edx, [esi+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + c.ebp * 1 + 0x4u);  // 00094D84 subss xmm0, [ecx+ebp*1+0x04]
    c.ebx = R32(c.ecx + c.ebp * 1 + 0x14u);  // 00094D8A mov ebx, [ecx+ebp*1+0x14]
    c.eax = c.ecx + c.ebp * 1;  // 00094D8E lea eax, [ecx+ebp*1]
    c.ecx = R32(c.esp + 0x1Cu);  // 00094D91 mov ecx, [esp+0x1C]
    c.edx = c.edx & 0x1u;  // 00094D95 and edx, 0x01
    Push(c, c.edx);  // 00094D98 push edx
    Push(c, c.ecx);  // 00094D99 push ecx
    Push(c, c.ecx);  // 00094D9A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00094D9B movss [esp], xmm0
    Push(c, c.esi);  // 00094DA0 push esi
    Push(c, c.edi);  // 00094DA1 push edi
    c.ecx = c.ebx;  // 00094DA2 mov ecx, ebx
    CallAt(c, 0x0009C7B0, 0x00094DA9);  // 00094DA4 call 0x0009C7B0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00094DA9 movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] >= F(c.esp + 0x20u)) {  // 00094DB4 jb 0x00094DC6
        Push(c, c.edi);  // 00094DB6 push edi
        Push(c, c.esi);  // 00094DB7 push esi
        c.ecx = c.ebx;  // 00094DB8 mov ecx, ebx
        CallAt(c, 0x0009C730, 0x00094DBF);  // 00094DBA call 0x0009C730
        W8(c.edi + 0xAEu, uint8_t(uint32_t(R8(c.edi + 0xAEu)) | 0x4u));  // 00094DBF or byte ptr [edi+0xAE], 0x04
    }
    c.ebx = R32(c.esp + 0x14u);  // 00094DC6 mov ebx, [esp+0x14]
loc_00094DCA:
    c.edi = R32(c.esp + 0x34u);  // 00094DCA mov edi, [esp+0x34]
    c.eax = R32(c.esp + 0x2Cu);  // 00094DCE mov eax, [esp+0x2C]
    c.ebx = c.ebx + 0x4u;  // 00094DD2 add ebx, 0x04
    c.edi = c.edi + 1u;  // 00094DD5 inc edi
    c.ebp = c.ebp + 0x3Cu;  // 00094DD6 add ebp, 0x3C
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x34u, c.edi);  // 00094DDB mov [esp+0x34], edi
    W32(c.esp + 0x14u, c.ebx);  // 00094DDF mov [esp+0x14], ebx
    if (ua != ub) goto loc_00094CE1;  // 00094DE3 jnz 0x00094CE1
    c.edi = Pop(c);  // 00094DE9 pop edi
loc_00094DEA:
    ua = uint32_t(R16(c.esi + 0x62u)); ub = 0x0u;
    c.ebp = Pop(c);  // 00094DEF pop ebp
    c.ebx = Pop(c);  // 00094DF0 pop ebx
    if (int16_t(ua) > int16_t(ub)) {  // 00094DF1 jle 0x00094DFA
        c.ecx = c.esi;  // 00094DF3 mov ecx, esi
        CallAt(c, 0x00094990, 0x00094DFA);  // 00094DF5 call 0x00094990
    }
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00094DFA movss xmm0, dword ptr [esp+0x04]
    c.eax = R32(c.esp + 0xCu);  // 00094E00 mov eax, [esp+0x0C]
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 00094E04 movss [esi+0x44], xmm0
loc_00094E09:
    c.esi = Pop(c);  // 00094E09 pop esi
    c.esp = c.esp + 0x20u;  // 00094E0A add esp, 0x20
    return Ret(c, 0x4);  // 00094E0D ret 0x04
loc_00094E10:
    ua = uint32_t(R8(c.esi + 0x4Cu)); ub = 0x1u;
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00094E14 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00094E19 movss [esp+0x24], xmm0
    if ((ua & ub) != 0) goto loc_00094DCA;  // 00094E1F jnz 0x00094DCA
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00094E21 movss xmm2, dword ptr [esp+0x10]
    if (!(c.xmm[2].f[0] >= c.xmm[0].f[0])) goto loc_00094DCA;  // 00094E2A jb 0x00094DCA
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_00094DCA;  // 00094E2F jbe 0x00094DCA
    c.edi = R32(c.ecx + 0x50u);  // 00094E31 mov edi, [ecx+0x50]
    c.edi = R32(c.edi + c.ebp * 1 + 0xCu);  // 00094E34 mov edi, [edi+ebp*1+0x0C]
    c.ecx = R32(c.ecx + 0x50u);  // 00094E38 mov ecx, [ecx+0x50]
    c.edx = R32(c.eax + 0x10u);  // 00094E3B mov edx, [eax+0x10]
    c.eax = R32(c.eax);  // 00094E3E mov eax, [eax]
    c.edi = c.edi >> 1u;  // 00094E40 shr edi, 0x01
    c.edi = c.edi & 0x1u;  // 00094E42 and edi, 0x01
    Push(c, c.edi);  // 00094E45 push edi
    c.ecx = c.ecx + c.ebp * 1 + 0x18u;  // 00094E46 lea ecx, [ecx+ebp*1+0x18]
    Push(c, c.ecx);  // 00094E4A push ecx
    c.ecx = R32(0x909F60u);  // 00094E4B mov ecx, [0x00909F60]
    Push(c, c.edx);  // 00094E51 push edx
    Push(c, c.eax);  // 00094E52 push eax
    CallAt(c, 0x0009F2D0, 0x00094E58);  // 00094E53 call 0x0009F2D0
    c.edi = c.eax;  // 00094E58 mov edi, eax
    if (c.edi == 0) goto loc_00094DCA;  // 00094E5C jz 0x00094DCA
    if ((uint32_t(R8(c.esi + 0x4Eu)) & 0x1u) == 0) goto loc_00094E86;  // 00094E66 jz 0x00094E86
    c.ecx = R32(c.edi);  // 00094E68 mov ecx, [edi]
    if (c.ecx == 0) goto loc_00094E86;  // 00094E6C jz 0x00094E86
    c.edx = R32(c.ecx);  // 00094E6E mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x10u), 0x00094E73);  // 00094E70 call [edx+0x10]
    if (c.eax != 0) goto loc_00094E86;  // 00094E75 jnz 0x00094E86
    c.ecx = R32(c.edi);  // 00094E77 mov ecx, [edi]
    if (c.ecx == 0) goto loc_00094E86;  // 00094E7B jz 0x00094E86
    c.eax = R32(c.ecx);  // 00094E7D mov eax, [ecx]
    c.edx = c.esi + 0x20u;  // 00094E7F lea edx, [esi+0x20]
    Push(c, c.edx);  // 00094E82 push edx
    CallAt(c, R32(c.eax + 0x14u), 0x00094E86);  // 00094E83 call [eax+0x14]
loc_00094E86:
    Push(c, c.esi);  // 00094E86 push esi
    c.ecx = c.edi;  // 00094E87 mov ecx, edi
    CallAt(c, 0x000972C0, 0x00094E8E);  // 00094E89 call 0x000972C0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00094E8E movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00094E94 subss xmm0, [esp+0x24]
    W32(c.ebx, c.edi);  // 00094E9A mov [ebx], edi
    c.ecx = R32(c.esi + 0x4Cu);  // 00094E9C mov ecx, [esi+0x4C]
    c.eax = 0u;  // 00094E9F xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x4Cu)));  // 00094EA1 mov ax, word ptr [esi+0x4C]
    Push(c, 0x0u);  // 00094EA5 push 0x00
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00094EA7 movss [esp+0x2C], xmm0
    c.eax = c.eax & 0xFFFFFFFEu;  // 00094EAD and eax, 0xFFFFFFFE
    c.eax = c.eax + 0x2u;  // 00094EB0 add eax, 0x02
    c.eax = c.eax ^ c.ecx;  // 00094EB3 xor eax, ecx
    c.eax = c.eax & 0xFFFEu;  // 00094EB5 and eax, 0xFFFE
    c.ecx = c.ecx ^ c.eax;  // 00094EBA xor ecx, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00094EBC mov eax, [esp+0x2C]
    W32(c.esi + 0x4Cu, c.ecx);  // 00094EC0 mov [esi+0x4C], ecx
    Push(c, c.eax);  // 00094EC3 push eax
    W32(c.edi + 0xB0u, c.xmm[0].u[0]);  // 00094EC4 movss [edi+0xB0], xmm0
    c.ecx = R32(c.esi + 0x48u);  // 00094ECC mov ecx, [esi+0x48]
    c.edx = R32(c.ecx + 0x50u);  // 00094ECF mov edx, [ecx+0x50]
    c.ecx = R32(c.edx + c.ebp * 1 + 0x14u);  // 00094ED2 mov ecx, [edx+ebp*1+0x14]
    Push(c, c.eax);  // 00094ED6 push eax
    Push(c, c.esi);  // 00094ED7 push esi
    Push(c, c.edi);  // 00094ED8 push edi
    CallAt(c, 0x0009C7B0, 0x00094EDE);  // 00094ED9 call 0x0009C7B0
    goto loc_00094DCA;  // 00094EDE jmp 0x00094DCA
}

// apsEffect_Init: an aps effect object set up: its matrix identity (0x1c140), its definition looked up (0x9d000) and its pointer and parameter arrays reserved and filled (0x95b10, 0x95bc0, 0x95a90, 0x95c70)
void apsEffect_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x8BB764u);  // 00095470 mov eax, [0x008BB764]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00095475 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0xCu;  // 0009547B sub esp, 0x0C
    Push(c, c.ebx);  // 0009547E push ebx
    Push(c, c.ebp);  // 0009547F push ebp
    Push(c, c.esi);  // 00095480 push esi
    c.esi = c.ecx;  // 00095481 mov esi, ecx
    c.ebp = R32(c.esi + 0x4Cu);  // 00095483 mov ebp, [esi+0x4C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00095486 mov ecx, [esp+0x1C]
    Push(c, c.edi);  // 0009548A push edi
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0009548B movss [esi+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 00095490 xorps xmm0, xmm0
    c.ebp = c.ebp & 0xFFFF0000u;  // 00095493 and ebp, 0xFFFF0000
    W32(c.esi + 0x4Cu, c.ebp);  // 00095499 mov [esi+0x4C], ebp
    c.edi = 0u;  // 0009549C xor edi, edi
    Push(c, c.esi);  // 0009549E push esi
    W32(c.esi + 0x64u, c.eax);  // 0009549F mov [esi+0x64], eax
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 000954A2 movss [esi+0x44], xmm0
    W32(c.esi + 0x48u, c.ecx);  // 000954A7 mov [esi+0x48], ecx
    W16(c.esi + 0x4Eu, uint16_t((c.edi & 0xFFFF)));  // 000954AA mov word ptr [esi+0x4E], di
    CallAt(c, 0x0001C140, 0x000954B3);  // 000954AE call 0x0001C140
    c.eax = R32(c.esi + 0x48u);  // 000954B3 mov eax, [esi+0x48]
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x56u)))));  // 000954B6 movsx ebx, word ptr [eax+0x56]
    c.esp = c.esp + 0x4u;  // 000954BA add esp, 0x04
    if (c.ebx != c.edi) goto loc_00095530;  // 000954BF jnz 0x00095530
    c.edx = R32(0x909908u);  // 000954C1 mov edx, [0x00909908]
    c.eax = c.eax + 0x6Cu;  // 000954C7 add eax, 0x6C
    Push(c, c.eax);  // 000954CA push eax
    Push(c, 0x7C5008u);  // 000954CB push 0x7C5008
    Push(c, 0x1u);  // 000954D0 push 0x01
    Push(c, c.edx);  // 000954D2 push edx
    CallAt(c, 0x0009D000, 0x000954D8);  // 000954D3 call 0x0009D000
    c.esp = c.esp + 0x10u;  // 000954D8 add esp, 0x10
loc_000954DB:
    if (int32_t(c.ebx) <= int32_t(c.edi)) goto loc_000954F5;  // 000954DD jle 0x000954F5
    W32(c.esp + 0x24u, c.edi);  // 000954DF mov [esp+0x24], edi
    c.ebp = c.esi + 0x54u;  // 000954E3 lea ebp, [esi+0x54]
loc_000954E6:
    c.eax = c.esp + 0x24u;  // 000954E6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 000954EA push eax
    c.ecx = c.ebp;  // 000954EB mov ecx, ebp
    CallAt(c, 0x00095B10, 0x000954F2);  // 000954ED call 0x00095B10
    c.ebx = c.ebx - 1u;  // 000954F2 dec ebx
    if (c.ebx != 0) goto loc_000954E6;  // 000954F3 jnz 0x000954E6
loc_000954F5:
    c.ecx = R32(c.esi + 0x48u);  // 000954F5 mov ecx, [esi+0x48]
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x5Eu)))));  // 000954F8 movsx ebx, word ptr [ecx+0x5E]
    if (c.ebx == c.edi) goto loc_000955AC;  // 000954FE jz 0x000955AC
    Push(c, c.ebx);  // 00095504 push ebx
    c.ecx = c.esi + 0x5Cu;  // 00095505 lea ecx, [esi+0x5C]
    CallAt(c, 0x00095BC0, 0x0009550D);  // 00095508 call 0x00095BC0
    if (c.eax != 0) goto loc_0009555C;  // 0009550F jnz 0x0009555C
    c.esi = R32(c.esi + 0x48u);  // 00095511 mov esi, [esi+0x48]
    c.eax = R32(c.esi + 0xBCu);  // 00095514 mov eax, [esi+0xBC]
    c.esi = c.esi + 0xACu;  // 0009551A add esi, 0xAC
    c.eax = c.eax + 1u;  // 00095520 inc eax
    c.edi = Pop(c);  // 00095521 pop edi
    W32(c.esi + 0x10u, c.eax);  // 00095522 mov [esi+0x10], eax
    c.esi = Pop(c);  // 00095525 pop esi
    c.ebp = Pop(c);  // 00095526 pop ebp
    c.eax = 0u;  // 00095527 xor eax, eax
    c.ebx = Pop(c);  // 00095529 pop ebx
    c.esp = c.esp + 0xCu;  // 0009552A add esp, 0x0C
    return Ret(c, 0x8);  // 0009552D ret 0x08
loc_00095530:
    Push(c, c.ebx);  // 00095530 push ebx
    c.ecx = c.esi + 0x54u;  // 00095531 lea ecx, [esi+0x54]
    CallAt(c, 0x00095A90, 0x00095539);  // 00095534 call 0x00095A90
    if (c.eax != 0) goto loc_000954DB;  // 0009553B jnz 0x000954DB
    c.esi = R32(c.esi + 0x48u);  // 0009553D mov esi, [esi+0x48]
    c.eax = R32(c.esi + 0xB8u);  // 00095540 mov eax, [esi+0xB8]
    c.esi = c.esi + 0xACu;  // 00095546 add esi, 0xAC
    c.eax = c.eax + 1u;  // 0009554C inc eax
    c.edi = Pop(c);  // 0009554D pop edi
    W32(c.esi + 0xCu, c.eax);  // 0009554E mov [esi+0x0C], eax
    c.esi = Pop(c);  // 00095551 pop esi
    c.ebp = Pop(c);  // 00095552 pop ebp
    c.eax = 0u;  // 00095553 xor eax, eax
    c.ebx = Pop(c);  // 00095555 pop ebx
    c.esp = c.esp + 0xCu;  // 00095556 add esp, 0x0C
    return Ret(c, 0x8);  // 00095559 ret 0x08
loc_0009555C:
    if (int32_t(c.ebx) <= int32_t(c.edi)) goto loc_000955AC;  // 0009555E jle 0x000955AC
    c.ebp = c.esi + 0x5Cu;  // 00095560 lea ebp, [esi+0x5C]
loc_00095563:
    c.ecx = R32(c.esi + 0x48u);  // 00095563 mov ecx, [esi+0x48]
    c.edx = R32(c.ecx + 0x58u);  // 00095566 mov edx, [ecx+0x58]
    c.ecx = R32(c.ecx + 0x50u);  // 00095569 mov ecx, [ecx+0x50]
    c.eax = c.edx + c.edi * 1;  // 0009556C lea eax, [edx+edi*1]
    c.edx = R32(c.eax + 0x20u);  // 0009556F mov edx, [eax+0x20]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3Cu));  // 00095572 imul edx, edx, 0x3C
    c.edx = R32(c.edx + c.ecx * 1 + 0x14u);  // 00095575 mov edx, [edx+ecx*1+0x14]
    c.ecx = R32(c.eax + 0x24u);  // 00095579 mov ecx, [eax+0x24]
    c.edx = R32(c.edx);  // 0009557C mov edx, [edx]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0009557E mov ecx, [edx+ecx*4]
    c.eax = R32(c.eax + 0x28u);  // 00095581 mov eax, [eax+0x28]
    W32(c.esp + 0x10u, c.ecx);  // 00095584 mov [esp+0x10], ecx
    c.ecx = R32(c.ecx + 0x4u);  // 00095588 mov ecx, [ecx+0x04]
    LoadSS(c, 0, R32(c.ecx + c.eax * 4));  // 0009558B movss xmm0, dword ptr [ecx+eax*4]
    c.edx = c.esp + 0x10u;  // 00095590 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00095594 push edx
    c.ecx = c.ebp;  // 00095595 mov ecx, ebp
    W32(c.esp + 0x18u, c.eax);  // 00095597 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009559B movss [esp+0x1C], xmm0
    CallAt(c, 0x00095C70, 0x000955A6);  // 000955A1 call 0x00095C70
    c.edi = c.edi + 0x2Cu;  // 000955A6 add edi, 0x2C
    c.ebx = c.ebx - 1u;  // 000955A9 dec ebx
    if (c.ebx != 0) goto loc_00095563;  // 000955AA jnz 0x00095563
loc_000955AC:
    c.eax = R32(c.esi + 0x48u);  // 000955AC mov eax, [esi+0x48]
    c.ebp = R32(c.eax + 0xACu);  // 000955AF mov ebp, [eax+0xAC]
    c.eax = c.eax + 0xACu;  // 000955B5 add eax, 0xAC
    c.ebp = c.ebp + 1u;  // 000955BA inc ebp
    W32(c.eax, c.ebp);  // 000955BB mov [eax], ebp
    c.esi = R32(c.esi + 0x48u);  // 000955BD mov esi, [esi+0x48]
    c.edi = R32(c.esi + 0xACu);  // 000955C0 mov edi, [esi+0xAC]
    c.edx = R32(c.esi + 0xB0u);  // 000955C6 mov edx, [esi+0xB0]
    c.ecx = R32(c.esi + 0xB4u);  // 000955CC mov ecx, [esi+0xB4]
    c.esi = c.esi + 0xACu;  // 000955D2 add esi, 0xAC
    c.edi = c.edi + 1u;  // 000955D8 inc edi
    c.edx = c.edx + 1u;  // 000955D9 inc edx
    c.eax = c.edx;  // 000955DA mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.esi, c.edi);  // 000955DE mov [esi], edi
    W32(c.esi + 0x4u, c.edx);  // 000955E0 mov [esi+0x04], edx
    if (int32_t(ua) > int32_t(ub)) {  // 000955E3 jle 0x000955E8
        W32(c.esi + 0x8u, c.eax);  // 000955E5 mov [esi+0x08], eax
    }
    c.edi = Pop(c);  // 000955E8 pop edi
    c.esi = Pop(c);  // 000955E9 pop esi
    c.ebp = Pop(c);  // 000955EA pop ebp
    c.eax = 0x1u;  // 000955EB mov eax, 0x01
    c.ebx = Pop(c);  // 000955F0 pop ebx
    c.esp = c.esp + 0xCu;  // 000955F1 add esp, 0x0C
    return Ret(c, 0x8);  // 000955F4 ret 0x08
}

// FxRange_Random: random values in an effect range: the effect random seed (0x909f6c, times 0x3e39b193) turned into floats in [1,2) and scaled between the range's ends
void FxRange_Random(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00099340 push ecx
    LoadSS(c, 1, R32(0x83EB20u));  // 00099341 movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 00099349 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0009934A mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0009934E push ebp
    Push(c, c.esi);  // 0009934F push esi
    c.esi = R32(c.esp + 0x18u);  // 00099350 mov esi, [esp+0x18]
    c.ebp = 0u;  // 00099354 xor ebp, ebp
    ua = c.ebx; ub = 0x4u;
    Push(c, c.edi);  // 00099359 push edi
    W32(c.esp + 0x10u, c.ecx);  // 0009935A mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_000994C8;  // 0009935E jl 0x000994C8
    c.edi = c.ebx - 0x4u;  // 00099364 lea edi, [ebx-0x04]
    c.edi = c.edi >> 2u;  // 00099367 shr edi, 0x02
    c.edi = c.edi + 1u;  // 0009936A inc edi
    c.eax = c.ecx + 0x14u;  // 0009936B lea eax, [ecx+0x14]
    c.ebp = c.edi * 4;  // 0009936E lea ebp, [edi*4]
loc_00099375:
    c.ecx = R32(0x909F6Cu);  // 00099375 mov ecx, [0x00909F6C]
    LoadSS(c, 2, R32(c.eax - 0x10u));  // 0009937B movss xmm2, dword ptr [eax-0x10]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099380 imul ecx, ecx, 0x3E39B193
    LoadSS(c, 0, R32(c.eax - 0x4u));  // 00099386 movss xmm0, dword ptr [eax-0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0009938B subss xmm0, xmm2
    c.edx = 0x3039u;  // 0009938F mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099394 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099396 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 0009939C mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 000993A2 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 000993A5 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 000993AB mov [esp+0x1C], edx
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 000993AF movss xmm3, dword ptr [esp+0x1C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 000993B5 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000993B9 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000993BD addss xmm0, xmm2
    W32(c.esi, c.xmm[0].u[0]);  // 000993C1 movss [esi], xmm0
    c.ecx = R32(0x909F6Cu);  // 000993C5 mov ecx, [0x00909F6C]
    LoadSS(c, 2, R32(c.eax - 0xCu));  // 000993CB movss xmm2, dword ptr [eax-0x0C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 000993D0 imul ecx, ecx, 0x3E39B193
    LoadSS(c, 0, R32(c.eax));  // 000993D6 movss xmm0, dword ptr [eax]
    c.edx = 0x3039u;  // 000993DA mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 000993DF sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 000993E1 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 000993E7 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 000993ED shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 000993F0 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 000993F6 mov [esp+0x1C], edx
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 000993FA movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00099400 subss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00099404 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00099408 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0009940C addss xmm0, xmm2
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00099410 movss [esi+0x04], xmm0
    c.ecx = R32(0x909F6Cu);  // 00099415 mov ecx, [0x00909F6C]
    LoadSS(c, 2, R32(c.eax - 0x8u));  // 0009941B movss xmm2, dword ptr [eax-0x08]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099420 imul ecx, ecx, 0x3E39B193
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00099426 movss xmm0, dword ptr [eax+0x04]
    c.edx = 0x3039u;  // 0009942B mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099430 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099432 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099438 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 0009943E shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099441 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099447 mov [esp+0x1C], edx
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 0009944B movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00099451 subss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00099455 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00099459 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0009945D addss xmm0, xmm2
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00099461 movss [esi+0x08], xmm0
    c.ecx = R32(0x909F6Cu);  // 00099466 mov ecx, [0x00909F6C]
    LoadSS(c, 2, R32(c.eax - 0x4u));  // 0009946C movss xmm2, dword ptr [eax-0x04]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099471 imul ecx, ecx, 0x3E39B193
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00099477 movss xmm0, dword ptr [eax+0x08]
    c.edx = 0x3039u;  // 0009947C mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099481 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099483 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099489 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 0009948F shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099492 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099498 mov [esp+0x1C], edx
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 0009949C movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000994A2 subss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 000994A6 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000994AA mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000994AE addss xmm0, xmm2
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 000994B2 movss [esi+0x0C], xmm0
    c.esi = c.esi + 0x10u;  // 000994B7 add esi, 0x10
    c.eax = c.eax + 0x10u;  // 000994BA add eax, 0x10
    c.edi = c.edi - 1u;  // 000994BD dec edi
    if (c.edi != 0) goto loc_00099375;  // 000994BE jnz 0x00099375
    c.ecx = R32(c.esp + 0x10u);  // 000994C4 mov ecx, [esp+0x10]
loc_000994C8:
    if (int32_t(c.ebp) >= int32_t(c.ebx)) goto loc_00099535;  // 000994CA jnl 0x00099535
    c.ebx = c.ebx - c.ebp;  // 000994CC sub ebx, ebp
    c.ecx = c.ecx + c.ebp * 4 + 0x4u;  // 000994CE lea ecx, [ecx+ebp*4+0x04]
    c.edx = c.ebx;  // 000994D2 mov edx, ebx
    goto loc_000994E0;  // 000994D4 jmp 0x000994E0
loc_000994E0:
    c.edi = R32(0x909F6Cu);  // 000994E0 mov edi, [0x00909F6C]
    LoadSS(c, 2, R32(c.ecx));  // 000994E6 movss xmm2, dword ptr [ecx]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x3E39B193u));  // 000994EA imul edi, edi, 0x3E39B193
    LoadSS(c, 0, R32(c.ecx + 0xCu));  // 000994F0 movss xmm0, dword ptr [ecx+0x0C]
    c.eax = 0x3039u;  // 000994F5 mov eax, 0x3039
    c.eax = c.eax - c.edi;  // 000994FA sub eax, edi
    c.eax = c.eax & 0x7FFFFFFFu;  // 000994FC and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 00099501 mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 00099506 shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 00099509 or eax, 0x3F800000
    W32(c.esp + 0x1Cu, c.eax);  // 0009950E mov [esp+0x1C], eax
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 00099512 movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00099518 subss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 0009951C subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00099520 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00099524 addss xmm0, xmm2
    W32(c.esi, c.xmm[0].u[0]);  // 00099528 movss [esi], xmm0
    c.esi = c.esi + 0x4u;  // 0009952C add esi, 0x04
    c.ecx = c.ecx + 0x4u;  // 0009952F add ecx, 0x04
    c.edx = c.edx - 1u;  // 00099532 dec edx
    if (c.edx != 0) goto loc_000994E0;  // 00099533 jnz 0x000994E0
loc_00099535:
    c.edi = Pop(c);  // 00099535 pop edi
    c.esi = Pop(c);  // 00099536 pop esi
    c.ebp = Pop(c);  // 00099537 pop ebp
    c.ebx = Pop(c);  // 00099538 pop ebx
    c.ecx = Pop(c);  // 00099539 pop ecx
    return Ret(c, 0x8);  // 0009953A ret 0x08
}

// FxVector_Random: a random vector of an effect: each component from the effect random seed (0x909f6c) between its minimum and maximum
void FxVector_Random(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000996B0 push ecx
    LoadSS(c, 0, R32(0x83EB20u));  // 000996B1 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 4, R32(0x83EB24u));  // 000996B9 movss xmm4, dword ptr [0x0083EB24]
    LoadSS(c, 3, R32(0x83EBA8u));  // 000996C1 movss xmm3, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 000996C9 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000996CA mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 000996CE push ebp
    Push(c, c.esi);  // 000996CF push esi
    c.esi = R32(c.esp + 0x18u);  // 000996D0 mov esi, [esp+0x18]
    c.ebp = 0u;  // 000996D4 xor ebp, ebp
    ua = c.ebx; ub = 0x4u;
    Push(c, c.edi);  // 000996D9 push edi
    W32(c.esp + 0x10u, c.ecx);  // 000996DA mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_000998E9;  // 000996DE jl 0x000998E9
    c.edi = c.ebx - 0x4u;  // 000996E4 lea edi, [ebx-0x04]
    c.edi = c.edi >> 2u;  // 000996E7 shr edi, 0x02
    c.edi = c.edi + 1u;  // 000996EA inc edi
    c.eax = c.ecx + 0x8u;  // 000996EB lea eax, [ecx+0x08]
    c.ebp = c.edi * 4;  // 000996EE lea ebp, [edi*4]
    goto loc_00099700;  // 000996F5 jmp 0x00099700
loc_00099700:
    c.ecx = R32(0x909F6Cu);  // 00099700 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099706 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 0009970C mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099711 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099713 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099719 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 0009971F shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099722 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099728 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0009972C movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099732 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099739 jbe 0x0009974C
        c.xmm[1] = c.xmm[0];  // 0009973B movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0009973E subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099742 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099746 mulss xmm1, xmm3
        goto loc_0009975F;  // 0009974A jmp 0x0009975F
    }
    c.xmm[1] = c.xmm[2];  // 0009974C movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0009974F subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099753 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099757 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0009975B addss xmm1, xmm0
loc_0009975F:
    LoadSS(c, 2, R32(c.eax));  // 0009975F movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax - 0x4u);  // 00099763 subss xmm2, [eax-0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099768 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax - 0x4u);  // 0009976C addss xmm2, [eax-0x04]
    W32(c.esi, c.xmm[2].u[0]);  // 00099771 movss [esi], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099775 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 0009977B imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099781 mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099786 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099788 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 0009978E mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099794 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099797 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 0009979D mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 000997A1 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000997A7 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 000997AE jbe 0x000997C1
        c.xmm[1] = c.xmm[0];  // 000997B0 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000997B3 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000997B7 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000997BB mulss xmm1, xmm3
        goto loc_000997D4;  // 000997BF jmp 0x000997D4
    }
    c.xmm[1] = c.xmm[2];  // 000997C1 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000997C4 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000997C8 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000997CC mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000997D0 addss xmm1, xmm0
loc_000997D4:
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 000997D4 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax);  // 000997D9 subss xmm2, [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000997DD mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax);  // 000997E1 addss xmm2, [eax]
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 000997E5 movss [esi+0x04], xmm2
    c.ecx = R32(0x909F6Cu);  // 000997EA mov ecx, [0x00909F6C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 000997F0 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 000997F6 mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 000997FB sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 000997FD and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099803 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099809 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 0009980C or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099812 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099816 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0009981C subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099823 jbe 0x00099836
        c.xmm[1] = c.xmm[0];  // 00099825 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099828 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0009982C mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099830 mulss xmm1, xmm3
        goto loc_00099849;  // 00099834 jmp 0x00099849
    }
    c.xmm[1] = c.xmm[2];  // 00099836 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099839 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0009983D mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099841 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099845 addss xmm1, xmm0
loc_00099849:
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 00099849 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x4u);  // 0009984E subss xmm2, [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099853 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x4u);  // 00099857 addss xmm2, [eax+0x04]
    W32(c.esi + 0x8u, c.xmm[2].u[0]);  // 0009985C movss [esi+0x08], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099861 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099867 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 0009986D mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099872 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099874 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 0009987A mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099880 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099883 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099889 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0009988D movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099893 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 0009989A jbe 0x000998AD
        c.xmm[1] = c.xmm[0];  // 0009989C movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0009989F subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000998A3 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000998A7 mulss xmm1, xmm3
        goto loc_000998C0;  // 000998AB jmp 0x000998C0
    }
    c.xmm[1] = c.xmm[2];  // 000998AD movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000998B0 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000998B4 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000998B8 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000998BC addss xmm1, xmm0
loc_000998C0:
    LoadSS(c, 2, R32(c.eax + 0xCu));  // 000998C0 movss xmm2, dword ptr [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);  // 000998C5 subss xmm2, [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000998CA mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x8u);  // 000998CE addss xmm2, [eax+0x08]
    W32(c.esi + 0xCu, c.xmm[2].u[0]);  // 000998D3 movss [esi+0x0C], xmm2
    c.esi = c.esi + 0x10u;  // 000998D8 add esi, 0x10
    c.eax = c.eax + 0x10u;  // 000998DB add eax, 0x10
    c.edi = c.edi - 1u;  // 000998DE dec edi
    if (c.edi != 0) goto loc_00099700;  // 000998DF jnz 0x00099700
    c.ecx = R32(c.esp + 0x10u);  // 000998E5 mov ecx, [esp+0x10]
loc_000998E9:
    if (int32_t(c.ebp) >= int32_t(c.ebx)) goto loc_0009997A;  // 000998EB jnl 0x0009997A
    c.ebx = c.ebx - c.ebp;  // 000998F1 sub ebx, ebp
    c.ecx = c.ecx + c.ebp * 4 + 0x4u;  // 000998F3 lea ecx, [ecx+ebp*4+0x04]
    c.edx = c.ebx;  // 000998F7 mov edx, ebx
    c.esp = c.esp;  // 000998F9 lea esp, [esp]
loc_00099900:
    c.edi = R32(0x909F6Cu);  // 00099900 mov edi, [0x00909F6C]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x3E39B193u));  // 00099906 imul edi, edi, 0x3E39B193
    c.eax = 0x3039u;  // 0009990C mov eax, 0x3039
    c.eax = c.eax - c.edi;  // 00099911 sub eax, edi
    c.eax = c.eax & 0x7FFFFFFFu;  // 00099913 and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 00099918 mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 0009991D shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 00099920 or eax, 0x3F800000
    W32(c.esp + 0x1Cu, c.eax);  // 00099925 mov [esp+0x1C], eax
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099929 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0009992F subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099936 jbe 0x00099949
        c.xmm[1] = c.xmm[0];  // 00099938 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0009993B subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0009993F mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099943 mulss xmm1, xmm3
        goto loc_0009995C;  // 00099947 jmp 0x0009995C
    }
    c.xmm[1] = c.xmm[2];  // 00099949 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0009994C subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099950 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099954 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099958 addss xmm1, xmm0
loc_0009995C:
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0009995C movss xmm2, dword ptr [ecx+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 00099961 subss xmm2, [ecx]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099965 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.ecx);  // 00099969 addss xmm2, [ecx]
    W32(c.esi, c.xmm[2].u[0]);  // 0009996D movss [esi], xmm2
    c.esi = c.esi + 0x4u;  // 00099971 add esi, 0x04
    c.ecx = c.ecx + 0x4u;  // 00099974 add ecx, 0x04
    c.edx = c.edx - 1u;  // 00099977 dec edx
    if (c.edx != 0) goto loc_00099900;  // 00099978 jnz 0x00099900
loc_0009997A:
    c.edi = Pop(c);  // 0009997A pop edi
    c.esi = Pop(c);  // 0009997B pop esi
    c.ebp = Pop(c);  // 0009997C pop ebp
    c.ebx = Pop(c);  // 0009997D pop ebx
    c.ecx = Pop(c);  // 0009997E pop ecx
    return Ret(c, 0x8);  // 0009997F ret 0x08
}

// FxVector_Random2: the same for a second vector kind
void FxVector_Random2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000999B0 push ecx
    LoadSS(c, 0, R32(0x83EB20u));  // 000999B1 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 4, R32(0x83EB24u));  // 000999B9 movss xmm4, dword ptr [0x0083EB24]
    LoadSS(c, 3, R32(0x83EBA8u));  // 000999C1 movss xmm3, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 000999C9 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000999CA mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 000999CE push ebp
    Push(c, c.esi);  // 000999CF push esi
    c.esi = R32(c.esp + 0x18u);  // 000999D0 mov esi, [esp+0x18]
    c.ebp = 0u;  // 000999D4 xor ebp, ebp
    ua = c.ebx; ub = 0x4u;
    Push(c, c.edi);  // 000999D9 push edi
    W32(c.esp + 0x10u, c.ecx);  // 000999DA mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00099BEA;  // 000999DE jl 0x00099BEA
    c.edi = c.ebx - 0x4u;  // 000999E4 lea edi, [ebx-0x04]
    c.edi = c.edi >> 2u;  // 000999E7 shr edi, 0x02
    c.edi = c.edi + 1u;  // 000999EA inc edi
    c.eax = c.ecx + 0x4u;  // 000999EB lea eax, [ecx+0x04]
    c.ebp = c.edi * 4;  // 000999EE lea ebp, [edi*4]
    goto loc_00099A00;  // 000999F5 jmp 0x00099A00
loc_00099A00:
    c.ecx = R32(0x909F6Cu);  // 00099A00 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099A06 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099A0C mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099A11 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099A13 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099A19 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099A1F shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099A22 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099A28 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099A2C movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099A32 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099A39 jbe 0x00099A4C
        c.xmm[1] = c.xmm[0];  // 00099A3B movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099A3E subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099A42 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099A46 mulss xmm1, xmm3
        goto loc_00099A5F;  // 00099A4A jmp 0x00099A5F
    }
    c.xmm[1] = c.xmm[2];  // 00099A4C movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099A4F subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099A53 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099A57 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099A5B addss xmm1, xmm0
loc_00099A5F:
    LoadSS(c, 2, R32(c.eax + 0xCu));  // 00099A5F movss xmm2, dword ptr [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax);  // 00099A64 subss xmm2, [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099A68 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax);  // 00099A6C addss xmm2, [eax]
    W32(c.esi, c.xmm[2].u[0]);  // 00099A70 movss [esi], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099A74 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099A7A imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099A80 mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099A85 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099A87 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099A8D mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099A93 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099A96 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099A9C mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099AA0 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099AA6 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099AAD jbe 0x00099AC0
        c.xmm[1] = c.xmm[0];  // 00099AAF movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099AB2 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099AB6 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099ABA mulss xmm1, xmm3
        goto loc_00099AD3;  // 00099ABE jmp 0x00099AD3
    }
    c.xmm[1] = c.xmm[2];  // 00099AC0 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099AC3 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099AC7 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099ACB mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099ACF addss xmm1, xmm0
loc_00099AD3:
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 00099AD3 movss xmm2, dword ptr [eax+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x4u);  // 00099AD8 subss xmm2, [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099ADD mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x4u);  // 00099AE1 addss xmm2, [eax+0x04]
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 00099AE6 movss [esi+0x04], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099AEB mov ecx, [0x00909F6C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099AF1 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099AF7 mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099AFC sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099AFE and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099B04 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099B0A shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099B0D or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099B13 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099B17 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099B1D subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099B24 jbe 0x00099B37
        c.xmm[1] = c.xmm[0];  // 00099B26 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099B29 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099B2D mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099B31 mulss xmm1, xmm3
        goto loc_00099B4A;  // 00099B35 jmp 0x00099B4A
    }
    c.xmm[1] = c.xmm[2];  // 00099B37 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099B3A subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099B3E mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099B42 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099B46 addss xmm1, xmm0
loc_00099B4A:
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 00099B4A movss xmm2, dword ptr [eax+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);  // 00099B4F subss xmm2, [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099B54 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x8u);  // 00099B58 addss xmm2, [eax+0x08]
    W32(c.esi + 0x8u, c.xmm[2].u[0]);  // 00099B5D movss [esi+0x08], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099B62 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099B68 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099B6E mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099B73 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099B75 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099B7B mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099B81 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099B84 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099B8A mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099B8E movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099B94 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099B9B jbe 0x00099BAE
        c.xmm[1] = c.xmm[0];  // 00099B9D movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099BA0 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099BA4 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099BA8 mulss xmm1, xmm3
        goto loc_00099BC1;  // 00099BAC jmp 0x00099BC1
    }
    c.xmm[1] = c.xmm[2];  // 00099BAE movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099BB1 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099BB5 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099BB9 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099BBD addss xmm1, xmm0
loc_00099BC1:
    LoadSS(c, 2, R32(c.eax + 0x18u));  // 00099BC1 movss xmm2, dword ptr [eax+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0xCu);  // 00099BC6 subss xmm2, [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099BCB mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0xCu);  // 00099BCF addss xmm2, [eax+0x0C]
    W32(c.esi + 0xCu, c.xmm[2].u[0]);  // 00099BD4 movss [esi+0x0C], xmm2
    c.esi = c.esi + 0x10u;  // 00099BD9 add esi, 0x10
    c.eax = c.eax + 0x10u;  // 00099BDC add eax, 0x10
    c.edi = c.edi - 1u;  // 00099BDF dec edi
    if (c.edi != 0) goto loc_00099A00;  // 00099BE0 jnz 0x00099A00
    c.ecx = R32(c.esp + 0x10u);  // 00099BE6 mov ecx, [esp+0x10]
loc_00099BEA:
    if (int32_t(c.ebp) >= int32_t(c.ebx)) goto loc_00099C7A;  // 00099BEC jnl 0x00099C7A
    c.ebx = c.ebx - c.ebp;  // 00099BF2 sub ebx, ebp
    c.ecx = c.ecx + c.ebp * 4 + 0x4u;  // 00099BF4 lea ecx, [ecx+ebp*4+0x04]
    c.edx = c.ebx;  // 00099BF8 mov edx, ebx
    c.ebx = c.ebx;  // 00099BFA lea ebx, [ebx]
loc_00099C00:
    c.edi = R32(0x909F6Cu);  // 00099C00 mov edi, [0x00909F6C]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x3E39B193u));  // 00099C06 imul edi, edi, 0x3E39B193
    c.eax = 0x3039u;  // 00099C0C mov eax, 0x3039
    c.eax = c.eax - c.edi;  // 00099C11 sub eax, edi
    c.eax = c.eax & 0x7FFFFFFFu;  // 00099C13 and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 00099C18 mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 00099C1D shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 00099C20 or eax, 0x3F800000
    W32(c.esp + 0x1Cu, c.eax);  // 00099C25 mov [esp+0x1C], eax
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099C29 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099C2F subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099C36 jbe 0x00099C49
        c.xmm[1] = c.xmm[0];  // 00099C38 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099C3B subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099C3F mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099C43 mulss xmm1, xmm3
        goto loc_00099C5C;  // 00099C47 jmp 0x00099C5C
    }
    c.xmm[1] = c.xmm[2];  // 00099C49 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099C4C subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099C50 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099C54 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099C58 addss xmm1, xmm0
loc_00099C5C:
    LoadSS(c, 2, R32(c.ecx + 0xCu));  // 00099C5C movss xmm2, dword ptr [ecx+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 00099C61 subss xmm2, [ecx]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099C65 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.ecx);  // 00099C69 addss xmm2, [ecx]
    W32(c.esi, c.xmm[2].u[0]);  // 00099C6D movss [esi], xmm2
    c.esi = c.esi + 0x4u;  // 00099C71 add esi, 0x04
    c.ecx = c.ecx + 0x4u;  // 00099C74 add ecx, 0x04
    c.edx = c.edx - 1u;  // 00099C77 dec edx
    if (c.edx != 0) goto loc_00099C00;  // 00099C78 jnz 0x00099C00
loc_00099C7A:
    c.edi = Pop(c);  // 00099C7A pop edi
    c.esi = Pop(c);  // 00099C7B pop esi
    c.ebp = Pop(c);  // 00099C7C pop ebp
    c.ebx = Pop(c);  // 00099C7D pop ebx
    c.ecx = Pop(c);  // 00099C7E pop ecx
    return Ret(c, 0x8);  // 00099C7F ret 0x08
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00028C70) { PtrVector_Insert(ctx); }
DECOMP_FUNC(00094C60) { FxSystem_Update(ctx); }
DECOMP_FUNC(00095470) { apsEffect_Init(ctx); }
DECOMP_FUNC(00099340) { FxRange_Random(ctx); }
DECOMP_FUNC(000996B0) { FxVector_Random(ctx); }
DECOMP_FUNC(000999B0) { FxVector_Random2(ctx); }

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

// RumbleQueue_Create: the rumble queue (0x24 bytes, two empty lists) made and kept at 0x95f5c4 (0 when the allocation fails)
void RumbleQueue_Create(X86Context& c) {
    Push(c, 0x24u);  // 00024260 push 0x24
    Push(c, 0x4u);  // 00024262 push 0x04
    CallAt(c, 0x00042C60, 0x00024269);  // 00024264 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 00024269 add esp, 0x08
    // test eax, eax
    if (c.eax != 0) {  // 0002426E jz 0x000242B3
        W32(c.eax, 0x1u);  // 00024270 mov dword ptr [eax], 0x01
        c.ecx = c.eax + 0x4u;  // 00024276 lea ecx, [eax+0x04]
        Push(c, c.esi);  // 00024279 push esi
        c.esi = c.ecx + 0x4u;  // 0002427A lea esi, [ecx+0x04]
        c.edx = c.ecx + 0x8u;  // 0002427D lea edx, [ecx+0x08]
        W32(c.ecx + 0xCu, c.esi);  // 00024280 mov [ecx+0x0C], esi
        c.ecx = c.ecx + 0x10u;  // 00024283 add ecx, 0x10
        W32(c.ecx - 0x10u, 0x0u);  // 00024286 mov dword ptr [ecx-0x10], 0x00
        W32(c.esi, c.edx);  // 0002428D mov [esi], edx
        W32(c.edx, 0x0u);  // 0002428F mov dword ptr [edx], 0x00
        c.esi = c.ecx + 0x4u;  // 00024295 lea esi, [ecx+0x04]
        c.edx = c.ecx + 0x8u;  // 00024298 lea edx, [ecx+0x08]
        W32(c.esi, c.edx);  // 0002429B mov [esi], edx
        W32(c.ecx + 0xCu, c.esi);  // 0002429D mov [ecx+0x0C], esi
        W32(c.ecx, 0x0u);  // 000242A0 mov dword ptr [ecx], 0x00
        W32(c.edx, 0x0u);  // 000242A6 mov dword ptr [edx], 0x00
        W32(0x95F5C4u, c.eax);  // 000242AC mov [0x0095F5C4], eax
        c.esi = Pop(c);  // 000242B1 pop esi
        return Ret(c);  // 000242B2 ret
    }
    W32(0x95F5C4u, 0x0u);  // 000242B3 mov dword ptr [0x0095F5C4], 0x00
    return Ret(c);  // 000242BD ret
}

// FX_InitSystem: the effects system set up: its lists, the effect kinds registered, the settings read and the defaults set
void FX_InitSystem(X86Context& c) {
    c.ecx = 0x909950u;  // 00094610 mov ecx, 0x909950
    W32(0x909944u, 0x0u);  // 00094615 mov dword ptr [0x00909944], 0x00
    CallAt(c, 0x00094750, 0x00094624);  // 0009461F call 0x00094750
    c.ecx = R32(0x8BB760u);  // 00094624 mov ecx, [0x008BB760]
    Push(c, 0x4u);  // 0009462A push 0x04
    W32(0x909940u, 0x0u);  // 0009462C mov dword ptr [0x00909940], 0x00
    c.eax = R32(c.ecx);  // 00094636 mov eax, [ecx]
    Push(c, 0x8u);  // 00094638 push 0x08
    CallAt(c, R32(c.eax + 0x4u), 0x0009463D);  // 0009463A call [eax+0x04]
    // test eax, eax
    if (c.eax != 0) {  // 0009463F jz 0x00094648
        c.ecx = c.eax;  // 00094641 mov ecx, eax
        CallAt(c, 0x0009D040, 0x00094648);  // 00094643 call 0x0009D040
    }
    c.ecx = R32(c.esp + 0xCu);  // 00094648 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0009464C push ecx
    CallAt(c, 0x0009D110, 0x00094652);  // 0009464D call 0x0009D110
    CallAt(c, 0x0009EED0, 0x00094657);  // 00094652 call 0x0009EED0
    CallAt(c, 0x0009ECE0, 0x0009465C);  // 00094657 call 0x0009ECE0
    CallAt(c, 0x0009EB90, 0x00094661);  // 0009465C call 0x0009EB90
    CallAt(c, 0x0009EA50, 0x00094666);  // 00094661 call 0x0009EA50
    CallAt(c, 0x0009E910, 0x0009466B);  // 00094666 call 0x0009E910
    CallAt(c, 0x0009E7D0, 0x00094670);  // 0009466B call 0x0009E7D0
    CallAt(c, 0x0009E690, 0x00094675);  // 00094670 call 0x0009E690
    CallAt(c, 0x0009E500, 0x0009467A);  // 00094675 call 0x0009E500
    CallAt(c, 0x0009CCA0, 0x0009467F);  // 0009467A call 0x0009CCA0
    CallAt(c, 0x0009E190, 0x00094684);  // 0009467F call 0x0009E190
    c.edx = R32(c.esp + 0xCu);  // 00094684 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 00094688 push edx
    CallAt(c, 0x0009D5A0, 0x0009468E);  // 00094689 call 0x0009D5A0
    LoadSS(c, 0, R32(0x83F0CCu));  // 0009468E movss xmm0, dword ptr [0x0083F0CC]
    c.ecx = R32(0x909944u);  // 00094696 mov ecx, [0x00909944]
    LoadSS(c, 1, R32(0x83EBECu));  // 0009469C movss xmm1, dword ptr [0x0083EBEC]
    W32(0x909910u, c.xmm[0].u[0]);  // 000946A4 movss [0x00909910], xmm0
    W32(0x90991Cu, c.xmm[0].u[0]);  // 000946AC movss [0x0090991C], xmm0
    LoadSS(c, 0, R32(0x83EB9Cu));  // 000946B4 movss xmm0, dword ptr [0x0083EB9C]
    W32(0x909920u, c.xmm[0].u[0]);  // 000946BC movss [0x00909920], xmm0
    LoadSS(c, 0, R32(0x7C4DACu));  // 000946C4 movss xmm0, dword ptr [0x007C4DAC]
    W32(0x909924u, c.xmm[0].u[0]);  // 000946CC movss [0x00909924], xmm0
    LoadSS(c, 0, R32(0x83ECC8u));  // 000946D4 movss xmm0, dword ptr [0x0083ECC8]
    W32(0x909928u, c.xmm[0].u[0]);  // 000946DC movss [0x00909928], xmm0
    LoadSS(c, 0, R32(0x7C4DA8u));  // 000946E4 movss xmm0, dword ptr [0x007C4DA8]
    W32(0x90992Cu, c.xmm[0].u[0]);  // 000946EC movss [0x0090992C], xmm0
    LoadSS(c, 0, R32(0x7C4DA0u));  // 000946F4 movss xmm0, dword ptr [0x007C4DA0]
    W32(0x909930u, c.xmm[0].u[0]);  // 000946FC movss [0x00909930], xmm0
    LoadSS(c, 0, R32(0x7C4DA4u));  // 00094704 movss xmm0, dword ptr [0x007C4DA4]
    c.eax = 0x1u;  // 0009470C mov eax, 0x01
    W32(0x909934u, c.xmm[0].u[0]);  // 00094711 movss [0x00909934], xmm0
    LoadSS(c, 0, R32(0x83EBB8u));  // 00094719 movss xmm0, dword ptr [0x0083EBB8]
    c.ecx = c.ecx | c.eax;  // 00094721 or ecx, eax
    c.esp = c.esp + 0x8u;  // 00094723 add esp, 0x08
    W32(0x909918u, c.xmm[1].u[0]);  // 00094726 movss [0x00909918], xmm1
    W32(0x909914u, c.xmm[0].u[0]);  // 0009472E movss [0x00909914], xmm0
    W32(0x909938u, c.eax);  // 00094736 mov [0x00909938], eax
    W32(0x909944u, c.ecx);  // 0009473B mov [0x00909944], ecx
    return Ret(c);  // 00094741 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00024260) { RumbleQueue_Create(ctx); }
DECOMP_FUNC(00094610) { FX_InitSystem(ctx); }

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

// FxNull_Init: the null effect shader object (0xc bytes from the allocator at 0x8bb760, vtable 0x7c66f4) made and linked on the shader list 0x909904
void FxNull_Init(X86Context& c) {
    goto loc_0009CD00;  // 00094160 jmp 0x0009CD00
loc_0009CD00:
    c.ecx = R32(0x8BB760u);  // 0009CD00 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009CD06 mov eax, [ecx]
    Push(c, 0x4u);  // 0009CD08 push 0x04
    Push(c, 0xCu);  // 0009CD0A push 0x0C
    CallAt(c, R32(c.eax + 0x4u), 0x0009CD0F);  // 0009CD0C call [eax+0x04]
    if (c.eax != 0) {  // 0009CD11 jz 0x0009CD2D
        W32(c.eax, 0x7B3EC0u);  // 0009CD13 mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0009CD19 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0009CD1F mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0009CD22 mov [0x00909904], eax
        W32(c.eax, 0x7C66F4u);  // 0009CD27 mov dword ptr [eax], 0x7C66F4
    }
    return Ret(c);  // 0009CD2D ret
}

// FX_ResetParticleSystem: the effect pools' statistics reset (0x9bd80), then every effect of the pool at 0x909994+8 flagged (0x96420, 0x96430) and the bounds of every effect and of the systems at 0x9099ac gathered (0x949e0)
void FX_ResetParticleSystem(X86Context& c) {
    CallAt(c, 0x0009BD80, 0x00094175);  // 00094170 call 0x0009BD80
    goto loc_000950B0;  // 00094175 jmp 0x000950B0
loc_000950B0:
    Push(c, c.ebp);  // 000950B0 push ebp
    c.ebp = c.esp;  // 000950B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000950B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 000950B6 sub esp, 0x28
    Push(c, c.esi);  // 000950B9 push esi
    c.esi = R32(0x909994u);  // 000950BA mov esi, [0x00909994]
    c.esi = c.esi + 0x8u;  // 000950C0 add esi, 0x08
    Push(c, c.edi);  // 000950C3 push edi
    c.ecx = c.esi;  // 000950C4 mov ecx, esi
    CallAt(c, 0x0009B960, 0x000950CB);  // 000950C6 call 0x0009B960
    c.eax = R32(c.esi);  // 000950CB mov eax, [esi]
    c.edi = 0u;  // 000950CD xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_000950EE;  // 000950D1 jle 0x000950EE
loc_000950D3:
    Push(c, c.edi);  // 000950D3 push edi
    c.ecx = c.esi;  // 000950D4 mov ecx, esi
    CallAt(c, 0x0009B810, 0x000950DB);  // 000950D6 call 0x0009B810
    if (c.eax != 0) {  // 000950DD jz 0x000950E7
        c.ecx = R32(c.eax + 0x48u);  // 000950DF mov ecx, [eax+0x48]
        CallAt(c, 0x00096420, 0x000950E7);  // 000950E2 call 0x00096420
    }
    c.eax = R32(c.esi);  // 000950E7 mov eax, [esi]
    c.edi = c.edi + 1u;  // 000950E9 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_000950D3;  // 000950EC jl 0x000950D3
loc_000950EE:
    c.eax = R32(c.esi);  // 000950EE mov eax, [esi]
    c.edi = 0u;  // 000950F0 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00095121;  // 000950F4 jle 0x00095121
loc_000950F6:
    Push(c, c.edi);  // 000950F6 push edi
    c.ecx = c.esi;  // 000950F7 mov ecx, esi
    CallAt(c, 0x0009B810, 0x000950FE);  // 000950F9 call 0x0009B810
    if (c.eax == 0) goto loc_0009511A;  // 00095100 jz 0x0009511A
    c.eax = R32(c.eax + 0x48u);  // 00095102 mov eax, [eax+0x48]
    if (c.eax == 0) goto loc_0009511A;  // 00095107 jz 0x0009511A
    c.ecx = R32(c.eax + 0xC0u);  // 00095109 mov ecx, [eax+0xC0]
    if (c.ecx != 0) goto loc_0009511A;  // 00095111 jnz 0x0009511A
    c.ecx = c.eax;  // 00095113 mov ecx, eax
    CallAt(c, 0x00096430, 0x0009511A);  // 00095115 call 0x00096430
loc_0009511A:
    c.eax = R32(c.esi);  // 0009511A mov eax, [esi]
    c.edi = c.edi + 1u;  // 0009511C inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_000950F6;  // 0009511F jl 0x000950F6
loc_00095121:
    c.eax = R32(c.esi);  // 00095121 mov eax, [esi]
    c.edi = 0u;  // 00095123 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0009514F;  // 00095127 jle 0x0009514F
    c.esp = c.esp;  // 00095129 lea esp, [esp]
loc_00095130:
    Push(c, c.edi);  // 00095130 push edi
    c.ecx = c.esi;  // 00095131 mov ecx, esi
    CallAt(c, 0x0009B810, 0x00095138);  // 00095133 call 0x0009B810
    if (c.eax != 0) {  // 0009513A jz 0x00095148
        c.ecx = c.esp + 0x10u;  // 0009513C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00095140 push ecx
        c.ecx = c.eax;  // 00095141 mov ecx, eax
        CallAt(c, 0x000949E0, 0x00095148);  // 00095143 call 0x000949E0
    }
    c.eax = R32(c.esi);  // 00095148 mov eax, [esi]
    c.edi = c.edi + 1u;  // 0009514A inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00095130;  // 0009514D jl 0x00095130
loc_0009514F:
    c.eax = R32(0x909B8Cu);  // 0009514F mov eax, [0x00909B8C]
    c.esi = 0u;  // 00095154 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0009517F;  // 00095158 jle 0x0009517F
    c.ebx = c.ebx;  // 0009515A lea ebx, [ebx]
loc_00095160:
    c.ecx = R32(c.esi * 4 + 0x9099ACu);  // 00095160 mov ecx, [esi*4+0x9099AC]
    if (c.ecx != 0) {  // 00095169 jz 0x00095175
        c.edx = c.esp + 0x10u;  // 0009516B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0009516F push edx
        CallAt(c, 0x000949E0, 0x00095175);  // 00095170 call 0x000949E0
    }
    c.eax = R32(0x909B8Cu);  // 00095175 mov eax, [0x00909B8C]
    c.esi = c.esi + 1u;  // 0009517A inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00095160;  // 0009517D jl 0x00095160
loc_0009517F:
    c.edi = Pop(c);  // 0009517F pop edi
    c.esi = Pop(c);  // 00095180 pop esi
    c.esp = c.ebp;  // 00095181 mov esp, ebp
    c.ebp = Pop(c);  // 00095183 pop ebp
    return Ret(c);  // 00095184 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00094160) { FxNull_Init(ctx); }
DECOMP_FUNC(00094170) { FX_ResetParticleSystem(ctx); }

// ---- from eng_small4.cpp ----
// Small stream, zone, FX/sound component, network, path node, entity and client helpers in 0x270000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small4.h) and in play.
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

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// IntList16_Add (00293440): (EAX list, EDX value): the value appended to a list of at most 16 (count first) (in: EAX,
// EDX)
static void IntList16_Add(X86Context& c) {
    c.ecx = R32(c.eax);  // 00293440 mov ecx, [eax]
    if (int32_t(c.ecx) < int32_t(0x10u)) {  // 00293445 jnl 0x0029344D
        W32(c.eax + c.ecx * 4 + 0x4u, c.edx);  // 00293447 mov [eax+ecx*4+0x04], edx
        W32(c.eax, R32(c.eax) + 1u);  // 0029344B inc [eax]
    }
    return Ret(c);  // 0029344D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293440) { decomp::exact::IntList16_Add(ctx); }
namespace decomp::exact {
// FxComponent_IsDone (0029D650): (ECX effect component): whether it has finished: inactive, its entity gone, its
// delay done or its FX system finished (in: ECX)
static void FxComponent_IsDone(X86Context& c) {
    c.eax = c.ecx;  // 0029D650 mov eax, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Au)));  // 0029D652 mov cl, byte ptr [eax+0x2A]
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 1u);  // 0029D655 shr cl, 0x01
    if (((c.ecx & 0xFF) & 0x1u) == 0) {  // 0029D65A jnz 0x0029D65F
        SetLow8(c.eax, 0u);  // 0029D65C xor al, al
        return Ret(c);  // 0029D65E ret
    }
    Push(c, c.esi);  // 0029D65F push esi
    c.esi = R32(c.eax + 0xCu);  // 0029D660 mov esi, [eax+0x0C]
    c.edx = c.esi;  // 0029D663 mov edx, esi
    c.edx = c.edx & 0xFFFu;  // 0029D665 and edx, 0xFFF
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_0029D68C;  // 0029D671 jnl 0x0029D68C
    c.ecx = R32(c.edx * 8 + 0x97A96Cu);  // 0029D673 mov ecx, [edx*8+0x97A96C]
    c.esi = c.esi >> 12u;  // 0029D67A shr esi, 0x0C
    if (c.esi != c.ecx) goto loc_0029D68C;  // 0029D67F jnz 0x0029D68C
    c.ecx = R32(c.edx * 8 + 0x97A968u);  // 0029D681 mov ecx, [edx*8+0x97A968]
    if (c.ecx != 0) goto loc_0029D692;  // 0029D68A jnz 0x0029D692
loc_0029D68C:
    if ((uint32_t(R8(c.eax + 0x10u)) & 0x1u) == 0) goto loc_0029D6CE;  // 0029D690 jz 0x0029D6CE
loc_0029D692:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x2Au)));  // 0029D692 mov dl, byte ptr [eax+0x2A]
    SetLow8(c.edx, (c.edx & 0xFF) & 0x1u);  // 0029D695 and dl, 0x01
    if ((c.edx & 0xFF) != 0) {  // 0029D698 jz 0x0029D6A3
        c.xmm[0] = X86Xmm{};  // 0029D69A xorps xmm0, xmm0
        if (c.xmm[0].f[0] >= F(c.eax + 0x1Cu)) goto loc_0029D6CE;  // 0029D6A1 jnb 0x0029D6CE
    }
    c.ecx = R32(c.eax + 0x2Cu);  // 0029D6A3 mov ecx, [eax+0x2C]
    if (c.ecx == 0) goto loc_0029D6CE;  // 0029D6A8 jz 0x0029D6CE
    c.esi = R32(c.ecx + 0x4u);  // 0029D6AA mov esi, [ecx+0x04]
    if (c.esi == 0) goto loc_0029D6CE;  // 0029D6AF jz 0x0029D6CE
    if ((c.edx & 0xFF) == 0) goto loc_0029D6C0;  // 0029D6B3 jz 0x0029D6C0
    CallAt(c, 0x00024200, 0x0029D6BA);  // 0029D6B5 call 0x00024200
    if ((c.eax & 0xFF) != 0) goto loc_0029D6C0;  // 0029D6BC jnz 0x0029D6C0
    c.esi = Pop(c);  // 0029D6BE pop esi
    return Ret(c);  // 0029D6BF ret
loc_0029D6C0:
    c.ecx = c.esi;  // 0029D6C0 mov ecx, esi
    CallAt(c, 0x00094EF0, 0x0029D6C7);  // 0029D6C2 call 0x00094EF0
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0029D6C9 setnz al
    c.esi = Pop(c);  // 0029D6CC pop esi
    return Ret(c);  // 0029D6CD ret
loc_0029D6CE:
    SetLow8(c.eax, 0x1u);  // 0029D6CE mov al, 0x01
    c.esi = Pop(c);  // 0029D6D0 pop esi
    return Ret(c);  // 0029D6D1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029D650) { decomp::exact::FxComponent_IsDone(ctx); }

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

// FxParticleComponent_Init (002A4B50): the particle component (esi) set up from the defaults at 0x9717F0, its name
// hashed (0x971800), then updated (in: ESI)
void FxParticleComponent_Init(X86Context& c) {
    LoadSS(c, 0, R32(0x9717FCu));
    c.eax = R32(0x9717F8u);
    c.ecx = R32(0x9717F4u);
    c.edx = R32(0x9717F0u);
    Push(c, c.edi);
    c.edi = 0u;
    W32(c.esi + 0xCu, c.edi);
    W16(c.esi + 0x2Au, uint16_t((c.edi & 0xFFFF)));
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x8u, c.edx);
    W32(c.esi + 0xCu, c.ecx);
    W32(c.esi + 0x10u, c.eax);
    W32(c.esi + 0x14u, c.edi);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W16(c.esi + 0x28u, uint16_t((c.edi & 0xFFFF)));
    W32(c.esi + 0x4u, c.edi);
    W16(c.esi + 0x2Au, uint16_t((c.edi & 0xFFFF)));
    W32(c.esi, 0x8375E0u);
    c.edx = R32(0x971800u);
    CallAt(c, 0x00292FE0, 0x002A4BA8);
    Push(c, c.edi);
    c.ecx = c.esi;
    W32(c.esi + 0x4u, c.eax);
    W32(c.esi + 0x2Cu, c.edi);
    CallAt(c, 0x002A46D0, 0x002A4BB6);
    c.eax = c.esi;
    c.edi = Pop(c);
    return Ret(c);
}

// Vec4Copy (002A7EE0): the four words at ecx copied to eax (in: ECX, EAX)
void Vec4Copy(X86Context& c) {
    c.edx = R32(c.ecx);
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.edx);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.eax + 0xCu, c.ecx);
    return Ret(c);
}

// Vec4Set (002A7F00): the four floats xmm0 and the three arguments stored at eax (ret 0xC) (in: EAX, XMM0)
void Vec4Set(X86Context& c) {
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    return Ret(c, 0xC);
}

// Effect_InitBase (002AE8C0): the object (eax) registered as a memory context (vtable 0x838220, list 0x9719FC of up
// to 20), then given the vtable 0x832614 and +4, +8 cleared (in: EAX)
void Effect_InitBase(X86Context& c) {
    W32(c.eax, 0x838220u);
    c.ecx = R32(0x9719F8u);
    if (int32_t(c.ecx) < int32_t(0x14u)) {
        W32(c.ecx * 4 + 0x9719FCu, c.eax);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    c.ecx = 0u;
    W32(c.eax, 0x832614u);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A4B50) { decomp::FxParticleComponent_Init(ctx); }
DECOMP_FUNC(002A7EE0) { decomp::Vec4Copy(ctx); }
DECOMP_FUNC(002A7F00) { decomp::Vec4Set(ctx); }
DECOMP_FUNC(002AE8C0) { decomp::Effect_InitBase(ctx); }

// ---- from fx.cpp ----
// The effects system: effect definitions and systems, their emitters and particle pools, random numbers and the
// effects the game plays.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};
}  // namespace

// a system (ecx) told to stop: flag 1 of +0x4c
void FxSystem_Stop(uint32_t system) { at<uint32_t>(system, 0x4C) |= 1; }

// the effects' random number index (0x90993c) back to 0, or to the saved one (0x909f04)
void FxRandom_Reset() { title_global<uint32_t>(0x0090993C) = 0; }
void FxRandom_Restore() { title_global<uint32_t>(0x0090993C) = title_global<uint32_t>(0x00909F04); }

// a parameter block (ecx): value index of its array (+4) set
void FxParamBlock_Set(uint32_t block, uint32_t index, uint32_t value_bits) {
    at<uint32_t>(at<uint32_t>(block, 4) + index * 4, 0) = value_bits;
}

// an effect definition (ecx): the value (+8) of element `element` of its elements (+0x50, 0x3c bytes each)
void FxEffectDef_SetElementValue(uint32_t definition, uint32_t element, uint32_t value_bits) {
    at<uint32_t>(at<uint32_t>(definition, 0x50), element * 0x3C + 8) = value_bits;
}

// the global aps memory manager's (0x909f08) allocation and pool registration (thiscall, two arguments)
uint32_t apsAlloc(uint32_t a, uint32_t b) {
    return CallReg(&X86Context::ecx, title_global<uint32_t>(0x00909F08), 0x0009BBA0, {a, b});
}
uint32_t apsAddPool(uint32_t a, uint32_t b) {
    return CallReg(&X86Context::ecx, title_global<uint32_t>(0x00909F08), 0x0009BF50, {a, b});
}

// whether the particle pool (0x909f64) has room for `count` more: its capacity (+8) less its use (+0xc)
uint32_t apsPool_HasRoom(int32_t count) {
    const uint32_t pool = title_global<uint32_t>(0x00909F64);
    return Wrap(at<uint32_t>(pool, 8) - at<uint32_t>(pool, 0xC)) >= count ? 1 : 0;
}

// a system's (ecx) bounds updated: 0x949e0 with a 32-byte aligned local for its result (the stack argument unused)
uint32_t FxSystem_UpdateBounds(uint32_t system) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebp = ctx.ebp;
    kernel::W32(entry - 4, ebp);
    ctx.ebp = entry - 4;
    ctx.esp = ((entry - 4) & ~15u) - 0x20;
    const uint32_t local = ctx.esp;
    const uint32_t r = CallRegs(0x000949E0, {{&X86Context::eax, local}, {&X86Context::ecx, system}}, {local});
    ctx.esp = entry;
    ctx.ebp = ebp;
    return r;
}

// a source action (ecx): the particles to spawn this step, its rate (+4 → +8) times the time added to the fraction
// carried in the particle data (+0x80); xmm0 left with the new fraction and xmm1 with the count as a float
uint32_t apsActionSource_Count(uint32_t action, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    float x = at<float>(at<uint32_t>(action, 4), 8);
    x = x * time;
    x = x + at<float>(data, 0x80);
    const int32_t n = sse_cvtt(x);
    const float whole = float(n);
    x = x - whole;
    at<float>(data, 0x80) = x;
    ctx.xmm[0].f[0] = x;
    ctx.xmm[1].f[0] = whole;
    return uint32_t(n);
}

// a burst action (ecx): its count (+4 → +8) once, the data's +0x80 then set to 0x83eb34; none when that is below 0
uint32_t apsActionBurst_Count(uint32_t action, uint32_t data) {
    X86Context& ctx = *t_ctx;
    if (0.0f > at<float>(data, 0x80)) {
        ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        return 0;
    }
    const float v = g(0x0083EB34);
    ctx.xmm[0].f[0] = v;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<float>(data, 0x80) = v;
    return uint32_t(sse_cvtt(at<float>(at<uint32_t>(action, 4), 8)));
}

// a system's (ecx) emitter by name: the name made a 32-byte key in a local (0x11060), looked up in the system's
// definition (+0x48) by 0x964b0
uint32_t FxSystem_FindEmitterByName(uint32_t system, uint32_t name) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t definition = at<uint32_t>(system, 0x48);
    kernel::W32(entry - 0x24, ctx.esi);
    ctx.esp = entry - 0x24;
    const uint32_t key = CallRegs(0x00011060, {{&X86Context::eax, name}, {&X86Context::ecx, entry - 0x20},
                                               {&X86Context::esi, definition}},
                                  {name});
    const uint32_t r = CallRegs(0x000964B0, {{&X86Context::ecx, definition}, {&X86Context::esi, definition}}, {key});
    ctx.esp = entry;
    return r;
}

// the effects' draw buffers flipped (index 0x909f2c of two, the current one 0x909f18[i] into 0x909f3c, the counts
// 0x909f38 and 0x909f48 cleared); the buffer in eax
uint32_t FxBuffers_Flip() {
    int32_t i = title_global<int32_t>(0x00909F2C) + 1;
    title_global<int32_t>(0x00909F2C) = i;
    if (i >= 2) {
        i = 0;
        title_global<int32_t>(0x00909F2C) = 0;
    }
    const uint32_t buffer = title_global<uint32_t>(0x00909F18 + uint32_t(i) * 4);
    title_global<uint32_t>(0x00909F3C) = buffer;
    title_global<uint32_t>(0x00909F38) = 0;
    title_global<uint32_t>(0x00909F48) = 0;
    return buffer;
}

// an effect (esi) freed: its handle released (0x29560) and its slot put on the free list (0x988814, count 0x988810,
// at most 0xf0), the slot's first word the free count; the count in eax
void FX_FreeEffect(uint32_t effect) {
    X86Context& ctx = *t_ctx;
    if (effect == 0) return;
    CallReg(&X86Context::ecx, effect, 0x00029560, {});
    at<uint16_t>(effect, 0) = title_global<uint16_t>(0x00988810);
    const int32_t count = title_global<int32_t>(0x00988810);
    ctx.eax = uint32_t(count);
    if (count >= 0xF0) return;
    title_global<uint32_t>(0x00988814 + uint32_t(count) * 4) = at<uint32_t>(effect, 0);
    title_global<int32_t>(0x00988810) = count + 1;
}

// a component's (eax) entity: its handle (+0xc) checked against the entity table (0x97a968, 0x540 entries)
uint32_t FxComponent_GetEntity(uint32_t component) {
    const uint32_t handle = at<uint32_t>(component, 0xC);
    const uint32_t slot = handle & 0xFFF;
    if (slot >= 0x540) return 0;
    if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + slot * 8)) return 0;
    return title_global<uint32_t>(0x0097A968 + slot * 8);
}

// whether there is room for a definition's particles (its count at +0x56): the pool 0x909994 not full and the
// particle pool's apsPool_HasRoom (ecx 0x909f60)
uint32_t FX_HasParticleRoom(uint32_t definition) {
    const uint32_t pool = title_global<uint32_t>(0x00909994);
    if (at<uint32_t>(pool, 8) == at<uint32_t>(pool, 0xC)) return 0;
    const uint32_t r = CallRegs(0x0009F220, {{&X86Context::ecx, title_global<uint32_t>(0x00909F60)},
                                             {&X86Context::edx, definition}},
                                {uint32_t(int32_t(at<int16_t>(definition, 0x56)))});
    return r != 0 ? 1 : 0;
}

// a shake/rumble description (eax) destroyed: its two names (+0x38, +0x18) freed (0x11d640, thiscall); eax as the
// last of those leaves it
uint32_t ShakeRumbleDesc_Destroy(uint32_t desc) {
    StackDepth pushes(8);  // esi, edi
    uint32_t r = 0;
    for (uint32_t i = 0; i < 2; i++) {
        const uint32_t name = desc + 0x38 - i * 0x20;
        r = CallRegs(0x0011D640, {{&X86Context::ecx, name}, {&X86Context::esi, name}, {&X86Context::edi, 2 - i}}, {});
    }
    return r;
}

// a memory pool's (ecx) slot table (+0x1c) freed unless it is the pool's own (+0x24), the slots cleared; eax the
// table, or what the allocator left
uint32_t apsMemoryPool_FreeSlots(uint32_t pool) {
    StackDepth push_esi(4);
    const uint32_t slots = at<uint32_t>(pool, 0x1C);
    uint32_t r = slots;
    if (slots != 0) {
        if (slots != pool + 0x24) {
            const uint32_t allocator = title_global<uint32_t>(0x008BB760);
            r = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
                         {{&X86Context::eax, slots}, {&X86Context::ecx, allocator}, {&X86Context::esi, pool}}, {slots});
        }
        at<uint32_t>(pool, 0x1C) = 0;
    }
    at<uint32_t>(pool, 0x18) = 0;
    return r;
}

// a shake/rumble component (ecx) stopped: its shake (+0x60) ended (0x298ca0, eax 0x95f5c4) and its rumble (+0x64)
// let go; eax the rumble
uint32_t FxShakeRumbleComponent_Stop(uint32_t component) {
    StackDepth push_esi(4);
    const uint32_t shake = at<uint32_t>(component, 0x60);
    if (shake != 0) {
        CallRegs(0x00298CA0, {{&X86Context::eax, title_global<uint32_t>(0x0095F5C4)}, {&X86Context::esi, component}},
                 {shake});  // pops its argument
        at<uint32_t>(component, 0x60) = 0;
    }
    const uint32_t rumble = at<uint32_t>(component, 0x64);
    if (rumble != 0) {
        at<uint32_t>(rumble, 0x3C) = 0;
        at<uint32_t>(component, 0x64) = 0;
    }
    return rumble;
}

// an item freed back to a memory pool (ecx): its slot (from the base +0x18, size +0x14) pushed on the free list
// (+0x20, the entries +0x1c of 8 bytes), the use count (+4) down; eax the slot
uint32_t apsMemoryPool_Free(uint32_t pool, uint32_t item) {
    if (item == 0) return 0;
    const int32_t slot = Wrap(item - at<uint32_t>(pool, 0x18)) / at<int32_t>(pool, 0x14);
    const uint32_t entry = at<uint32_t>(pool, 0x1C) + uint32_t(slot) * 8;
    at<uint16_t>(entry, 2) = at<uint16_t>(pool, 0x20);
    at<uint16_t>(pool, 0x20) = uint16_t(slot);
    at<uint32_t>(entry, 4) &= 0xFF000000u;
    at<uint8_t>(entry, 7) = 0;
    at<uint32_t>(pool, 4) -= 1;
    return uint32_t(slot);
}

// an effect stopped (marked for at once, flag 4 of +0x4e, when asked), its systems stopped (0x94ad0) and the effect
// given back to the effect pool (0x909994 + 8)
uint32_t FX_StopEffect(uint32_t effect, uint32_t immediate) {
    StackDepth push_esi(4);
    if (effect == 0) return t_ctx->eax;
    if (immediate != 0) at<uint16_t>(effect, 0x4E) |= 4;
    CallRegs(0x00094AD0, {{&X86Context::ecx, effect}, {&X86Context::esi, effect}}, {});
    return CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909994) + 8}, {&X86Context::esi, effect}},
                    {effect});
}

// a block of `size` bytes from the allocator 0x8bb760 (its +4: size, alignment 4), with its tag (0x8bb764) and the
// effects flag (0x909948) set for the call, as the array allocations do
uint32_t ArrayAlloc(uint32_t size) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t tag = title_global<uint32_t>(0x008BB764), flag = title_global<uint32_t>(0x00909948);
    kernel::W32(entry - 4, ctx.esi);
    kernel::W32(entry - 8, ctx.edi);
    StackDepth pushes(8);
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 1;
    const uint32_t r = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 4),
                                {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
                                 {&X86Context::edx, size}, {&X86Context::esi, tag}, {&X86Context::edi, flag}},
                                {size, 4});
    title_global<uint32_t>(0x00909948) = flag;
    title_global<uint32_t>(0x008BB764) = tag;
    return r;
}

// an array of `count` pointers
uint32_t apsPtrArray_Alloc(uint32_t count) { return ArrayAlloc(count * 4); }

// an array of `count` 12-byte parameters
uint32_t apsParamArray_Alloc(uint32_t count) { return ArrayAlloc(count * 12); }

// an array (ecx: data, then two 16-bit counts) freed through the allocator's +8, tag and flag set for the call; eax
// as the allocator leaves it
void apsArray_Free(uint32_t array) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.esi);
    StackDepth push_esi(4);
    if (at<uint32_t>(array, 0) == 0) return;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t flag = title_global<uint32_t>(0x00909948), tag = title_global<uint32_t>(0x008BB764);
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.edi);
    StackDepth pushes(8);
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 1;
    const uint32_t data = at<uint32_t>(array, 0);
    ctx.eax = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
                       {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
                        {&X86Context::edx, data}, {&X86Context::ebx, flag}, {&X86Context::esi, array},
                        {&X86Context::edi, tag}},
                       {data});
    title_global<uint32_t>(0x008BB764) = tag;
    title_global<uint32_t>(0x00909948) = flag;
    at<uint32_t>(array, 0) = 0;
    at<uint16_t>(array, 4) = 0;
    at<uint16_t>(array, 6) = 0;
}

// whether a component's (ecx) owner entity is gone: its handle (+0xc) no longer naming a live entity of the table
// 0x97a968, and the component not kept (bit 0 of +0x10); the answer in al, eax's other bits the handle's slot
uint32_t FxComponent_OwnerGone(uint32_t component) {
    X86Context& ctx = *t_ctx;
    const uint32_t handle = at<uint32_t>(component, 0xC);
    const uint32_t slot = handle & 0xFFF;
    uint32_t edx = handle;
    if (slot < 0x540) {
        edx = handle >> 12;
        if (edx == title_global<uint32_t>(0x0097A96C + slot * 8)) {
            edx = title_global<uint32_t>(0x0097A968 + slot * 8);
            if (edx != 0) {
                ctx.edx = edx;
                return slot & ~0xFFu;
            }
        }
    }
    const uint8_t kept = at<uint8_t>(component, 0x10);
    ctx.edx = (edx & ~0xFFu) | kept;
    return (slot & ~0xFFu) | ((kept & 1) ? 0u : 1u);
}

// a curve (ecx: scale +0, value +4, four keys of (time, value) from +8, in use +0x28) at time t, on the x87 stack:
// the value of the first key past t, else value times scale; 0x83eafc when not in use. eax the key, edx its address
void FxCurve_Evaluate(uint32_t curve, float t) {
    X86Context& ctx = *t_ctx;
    if (at<uint32_t>(curve, 0x28) == 0) {
        ctx.eax = 0;
        x87_push(ctx, double(g(0x0083EAFC)));
        return;
    }
    ctx.xmm[0].f[0] = t;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    uint32_t i = 0, key = curve + 8;
    for (; i < 4; i++, key += 8) {
        const float time = at<float>(key, 0);
        ctx.xmm[1].f[0] = time;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
        if (time > t) {
            ctx.eax = i;
            ctx.edx = key;
            x87_push(ctx, double(at<float>(curve, 0xC + i * 8)));
            return;
        }
    }
    ctx.eax = i;
    ctx.edx = key;
    x87_push(ctx, double(at<float>(curve, 4)));
    X87_ST(0) = X87(X87_ST(0) * double(at<float>(curve, 0)));
}

// a linear scale action (ecx: its rate +4 → +8): the float at byte `offset` of each particle from `begin` to `end`
// (the stride the data's +0x88) raised by rate times the time; eax and ecx left at the end, xmm0 the step
void LinearScale(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time, uint32_t offset_at) {
    X86Context& ctx = *t_ctx;
    float step = at<float>(at<uint32_t>(action, 4), 8);
    step = step * time;
    ctx.xmm[0].f[0] = step;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    const uint32_t offset = at<uint8_t>(data, offset_at);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const uint32_t stop = offset + end;
    uint32_t p = begin + offset;
    for (; p != stop; p += stride) {
        float v = at<float>(p, 0);
        v = v + step;
        at<float>(p, 0) = v;
        ctx.xmm[1].f[0] = v;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    }
    ctx.eax = p;
    ctx.ecx = stop;
    ctx.edx = stride;
}

// memory freed (edi, the tag in esi): back to the aps manager (0x9bea0), else the tag's pool (0x28bfc0, the
// pools 0x95f638 + 0x38, 0..0x62), else the general heap 0x95f6d8 (0x42e30); eax as the last call leaves it
uint32_t FxMem_Free(uint32_t memory, int32_t tag) {
    if (memory == 0) return t_ctx->eax;
    uint32_t r = CallRegs(0x0009BEA0, {{&X86Context::esi, uint32_t(tag)}, {&X86Context::edi, memory}}, {memory});
    if (r != 0) return r;
    if (tag != -1) {
        const uint32_t pools = title_global<uint32_t>(0x0095F638);
        const bool in_range = tag >= 0 && tag < 0x63;
        const uint32_t pool = in_range ? at<uint32_t>(pools, 0x38 + uint32_t(tag) * 4) : 0;
        r = CallRegs(0x0028BFC0, {{&X86Context::eax, in_range ? pools : 0}, {&X86Context::ecx, pool},
                                  {&X86Context::esi, uint32_t(tag)}, {&X86Context::edi, memory}},
                     {memory});  // pops its argument
        if ((r & 0xFF) != 0) return r;
    }
    return CallRegs(0x00042E30, {{&X86Context::eax, r}, {&X86Context::ecx, title_global<uint32_t>(0x0095F6D8)},
                                 {&X86Context::esi, uint32_t(tag)}, {&X86Context::edi, memory}},
                    {memory});
}

// memory allocated (size esi, alignment edi, the tag in ebx): from the aps manager (apsAlloc), else the tag's pool
// (0x28c0f0), else the general heap 0x95f6d8 (0x42de0)
uint32_t FxMem_Alloc(uint32_t size, uint32_t align, int32_t tag) {
    uint32_t r = Call(0x0009BE80, {size, align});
    if (r != 0) return r;
    if (tag != -1) {
        const uint32_t pools = title_global<uint32_t>(0x0095F638);
        const bool in_range = tag >= 0 && tag < 0x63;
        const uint32_t pool = in_range ? at<uint32_t>(pools, 0x38 + uint32_t(tag) * 4) : 0;
        r = CallRegs(0x0028C0F0, {{&X86Context::eax, in_range ? pools : 0}, {&X86Context::ecx, pool}}, {align, size});
        if (r != 0) return r;
    }
    return CallRegs(0x00042DE0, {{&X86Context::eax, r}, {&X86Context::ecx, title_global<uint32_t>(0x0095F6D8)}},
                    {size, align});
}

// whether an effect with serial `id` is in a list (esi: count, then the effects) and still playing (its +0 set or
// flag 2 of +0x50); the answer in al, eax's other bits as the game leaves them
uint32_t FX_IsEffectActive(uint32_t list, uint32_t id) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebx(4);
    const uint32_t count = at<uint32_t>(list, 0);
    for (uint32_t i = 0; i < count; i++) {
        ctx.edx = list + 4 + i * 4;
        if (at<uint32_t>(at<uint32_t>(list, 4 + i * 4), 0x4C) != id) continue;
        const uint32_t effect = at<uint32_t>(list, 4 + i * 4);
        ctx.ecx = at<uint32_t>(effect, 0x50) >> 1;
        if ((ctx.ecx & 1) != 0 || at<uint32_t>(effect, 0) != 0) return (effect & ~0xFFu) | 1;
        return effect & ~0xFFu;
    }
    ctx.ecx = count;
    return count & ~0xFFu;
}

// a system (esi) run ahead by `time` (its age +0x40 set back first) in steps of 0x83066c through 0x94c60; ecx
// left with the last step's time (the slot it was pushed from), eax, xmm0 and xmm1 as the game leaves them
void FxSystem_Prewarm(uint32_t system, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ecx);
    StackDepth push_ecx(4);
    float age = at<float>(system, 0x40);
    age = age - time;
    at<float>(system, 0x40) = age;
    ctx.xmm[1].f[0] = time;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    if (!(time > 0.0f)) {
        ctx.ecx = title_global<uint32_t>(entry - 4);
        return;
    }
    float step = 0.0f;
    for (;;) {
        step = step + g(0x0083066C);
        title_global<float>(entry - 4) = step;
        float at_time = step;
        at_time = at_time + at<float>(system, 0x40);
        ctx.eax = CallReg(&X86Context::ecx, system, 0x00094C60, {Bits(at_time)});  // pops its argument
        if (!(time > title_global<float>(entry - 4))) break;
        step = title_global<float>(entry - 4);
    }
    ctx.xmm[0].f[0] = time;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.ecx = title_global<uint32_t>(entry - 4);
}

// a random value around `base` over 2^octaves (pow through the C library on the x87 stack, the game's own random
// seed 0x8d5a70): base / s + (base * s - base / s) * r / 32768; the second argument's slot reused for the
// intermediate values; the result in xmm0
float FX_RandomInOctaves(float base, float octaves, uint32_t octaves_slot) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, kernel::G<double>(0x0083ED38));
    x87_push(ctx, double(octaves));
    Call(0x001F1A6C, {});  // pow
    const float spread = float(X87_ST(0));
    x87_pop(ctx);
    const uint32_t seed = title_global<uint32_t>(0x008D5A70) * 0x343FDu + 0x269EC3u;
    title_global<uint32_t>(0x008D5A70) = seed;
    const uint32_t r = seed >> 17;
    double rd = double(int32_t(r));
    if (int32_t(r) < 0) rd = X87(rd + double(g(0x0083EB2C)));
    const float rf = float(rd);
    title_global<float>(octaves_slot) = rf;
    float hi = spread;
    hi = hi * base;
    float lo = base;
    lo = lo / spread;
    hi = hi - lo;
    hi = hi * rf;
    hi = hi / g(0x0083EBC8);
    hi = hi + lo;
    ctx.xmm[1].f[0] = lo;
    ctx.xmm[2].f[0] = spread;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    return hi;
}

// a box's (ecx) bounding sphere into out (centre, then the radius at +0xc): FxBox_Center (0x95990) into an aligned
// local, FxBox_Radius (0x95d60) on the x87 stack
void FxBox_Sphere(uint32_t box, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebp = ctx.ebp;
    kernel::W32(entry - 4, ebp);
    ctx.ebp = entry - 4;
    const uint32_t base = ((entry - 4) & ~15u) - 0x1C - 4;
    kernel::W32(base, ctx.esi);
    ctx.esp = base;
    const uint32_t local = base + 0x10;
    const uint32_t centre = CallRegs(0x00095990, {{&X86Context::eax, local}, {&X86Context::esi, box}}, {local});
    uint32_t v[4];
    for (uint32_t i = 0; i < 4; i++) v[i] = at<uint32_t>(centre, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(local, i * 4) = v[i];
    CallRegs(0x00095D60, {{&X86Context::ecx, box}, {&X86Context::esi, box}}, {});
    at<float>(out, 0xC) = float(X87_ST(0));
    x87_pop(ctx);
    at<uint32_t>(out, 0) = at<uint32_t>(local, 0);
    at<uint32_t>(out, 4) = at<uint32_t>(local, 4);
    at<uint32_t>(out, 8) = at<uint32_t>(local, 8);
    ctx.xmm[0].u[0] = at<uint32_t>(local, 8);
    ctx.eax = out;
    ctx.esp = entry;
    ctx.ebp = ebp;
}

// a component's (ecx) entity's origin (+0x140, four dwords) into out (eax); with no entity, from address 0x140
void FxComponent_GetEntityOrigin(uint32_t component, uint32_t out) {
    const uint32_t handle = at<uint32_t>(component, 0xC);
    const uint32_t slot = handle & 0xFFF;
    uint32_t entity = 0;
    if (slot < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + slot * 8))
        entity = title_global<uint32_t>(0x0097A968 + slot * 8);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(entity + 0x140, i);
    t_ctx->ecx = at<uint32_t>(entity + 0x140, 0xC);
    t_ctx->edx = out;
}

// an array (ecx) resized to `count` elements of `size` bytes through the allocator's +0xc (data, bytes, alignment
// 4), tag and flag set for the call; 0 when it has no data. The array keeps its old pointer. (The two callers keep
// the size and the allocator's table in edx and ebx the other way round.)
uint32_t ArrayResize(uint32_t array, uint32_t count, uint32_t size) {
    X86Context& ctx = *t_ctx;
    if (at<uint32_t>(array, 0) == 0) return 0;
    const uint32_t entry = ctx.esp;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t tag = title_global<uint32_t>(0x008BB764), flag = title_global<uint32_t>(0x00909948);
    kernel::W32(entry - 4, ctx.ebx);
    kernel::W32(entry - 8, ctx.esi);
    kernel::W32(entry - 12, ctx.edi);
    StackDepth pushes(12);
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 1;
    const uint32_t r = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 0xC),
                                {{&X86Context::eax, allocator}, {&X86Context::ecx, allocator},
                                 {&X86Context::edx, size == 4 ? at<uint32_t>(allocator, 0) : count * size},
                                 {&X86Context::ebx, size == 4 ? count * size : at<uint32_t>(allocator, 0)},
                                 {&X86Context::esi, tag}, {&X86Context::edi, flag}},
                                {at<uint32_t>(array, 0), count * size, 4});
    title_global<uint32_t>(0x00909948) = flag;
    title_global<uint32_t>(0x008BB764) = tag;
    return r;
}

// a system's (ecx) saved parameters (+0x5c, 12-byte entries: block, index, value; count +0x62) swapped with their
// blocks' values through FxParamBlock_Set; ecx left with the last value (the slot it was pushed from), eax as the
// game leaves it
uint32_t FxSystem_SwapParams(uint32_t system) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ecx);
    StackDepth pushes(12);  // ecx (the local), esi, edi
    uint32_t eax = uint32_t(int32_t(at<int16_t>(system, 0x62))) * 3;
    const uint32_t begin = at<uint32_t>(system, 0x5C);
    const uint32_t end = begin + eax * 4;
    for (uint32_t e = begin; e != end; e += 0xC) {
        const uint32_t block = at<uint32_t>(e, 0);
        const uint32_t index = at<uint32_t>(e, 4);
        const uint32_t old = at<uint32_t>(at<uint32_t>(block, 4) + index * 4, 0);
        title_global<uint32_t>(entry - 4) = old;
        ctx.xmm[0].u[0] = old;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        eax = CallRegs(0x0009C330, {{&X86Context::eax, index}, {&X86Context::ecx, block},
                                    {&X86Context::edx, at<uint32_t>(e, 8)}, {&X86Context::esi, e},
                                    {&X86Context::edi, end}},
                       {index, at<uint32_t>(e, 8)});  // pops its arguments
        at<uint32_t>(e, 8) = title_global<uint32_t>(entry - 4);
        ctx.xmm[0].u[0] = title_global<uint32_t>(entry - 4);
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    }
    ctx.ecx = title_global<uint32_t>(entry - 4);
    return eax;
}

// the global effect systems (0x9099ac, count 0x909b8c) drawn: the list prepared (0x95250 on 0x9099a8 with
// 0x95f6e0), the lights (0x6f7c0) set to 0.4 grey (0x6f8d0) and each system drawn with them (FxSystem_Draw); eax
// the count
uint32_t FX_DrawGlobalSystems() {
    StackDepth pushes(8);  // esi, edi
    CallReg(&X86Context::ecx, 0x009099A8, 0x00095250, {title_global<uint32_t>(0x0095F6E0)});  // pops its argument
    const uint32_t lights = Call(0x0006F7C0, {});
    CallReg(&X86Context::edi, lights, 0x0006F8D0, {0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD});
    for (int32_t i = 0; i < title_global<int32_t>(0x00909B8C); i++)
        CallRegs(0x00094F60, {{&X86Context::ecx, title_global<uint32_t>(0x009099AC + uint32_t(i) * 4)},
                                  {&X86Context::esi, uint32_t(i)}, {&X86Context::edi, lights}},
                     {lights});  // pops its argument
    return title_global<uint32_t>(0x00909B8C);
}

// an effect handle (ecx) released: its effect (+4) stopped (FX_StopEffect), with its memory tag (+0x18) set and
// the random index kept around the stop when it has one; eax as the last call leaves it
uint32_t FX_ReleaseEffectHandle(uint32_t handle) {
    StackDepth push_esi(4);
    const uint32_t effect = at<uint32_t>(handle, 4);
    if (effect == 0) return t_ctx->eax;
    const uint32_t tag = at<uint32_t>(handle, 0x18);
    if (tag == 0xFFFFFFFF) {
        const uint32_t r = CallRegs(0x00095210, {{&X86Context::ecx, effect}, {&X86Context::esi, handle}}, {effect, 0});
        at<uint32_t>(handle, 4) = 0;
        return r;
    }
    title_global<uint32_t>(0x008BB764) = tag;
    title_global<uint32_t>(0x00909948) = 1;
    CallRegs(0x0009B9C0, {{&X86Context::eax, tag}, {&X86Context::ecx, effect}, {&X86Context::esi, handle}}, {});
    CallRegs(0x00095210, {{&X86Context::ecx, effect}, {&X86Context::esi, handle}}, {at<uint32_t>(handle, 4), 0});
    const uint32_t r = CallReg(&X86Context::esi, handle, 0x0009BEC0, {});
    at<uint32_t>(handle, 4) = 0;
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 0;
    return r;
}

// a system's (ecx) matrix set (0x95fd0 with its definition +0x48) and passed to each of its emitters (+0x54, count
// +0x5a) through FxEmitter_SetMatrix; eax as the last call leaves it
uint32_t FxSystem_SetMatrix(uint32_t system, uint32_t matrix) {
    StackDepth pushes(12);  // ebx, esi, edi
    uint32_t r = CallRegs(0x00095FD0, {{&X86Context::eax, matrix}, {&X86Context::ecx, at<uint32_t>(system, 0x48)},
                                       {&X86Context::edi, system}},
                          {system, at<uint32_t>(system, 0x48), matrix});
    const uint32_t begin = at<uint32_t>(system, 0x54);
    const uint32_t count = uint32_t(int32_t(at<int16_t>(system, 0x5A)));
    const uint32_t end = begin + count * 4;
    r = begin;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t emitter = at<uint32_t>(p, 0);
        if (emitter == 0) continue;
        r = CallRegs(0x000972C0, {{&X86Context::eax, r}, {&X86Context::ecx, emitter}, {&X86Context::edx, count},
                                  {&X86Context::ebx, end}, {&X86Context::esi, p}, {&X86Context::edi, system}},
                     {system});  // pops its argument
    }
    t_ctx->edx = count;
    return r;
}

// a box's (ecx: mins, maxs as four lanes each) centre into out, through aligned locals as the game does
void FxBox_Center(uint32_t box, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t local = ((entry - 4) & ~15u) - 0x20;
    for (uint32_t i = 0; i < 0x20; i += 4) title_global<uint32_t>(local + i) = at<uint32_t>(box, i);
    const float half = g(0x0083EB24);
    for (uint32_t i = 0; i < 4; i++) {
        const float lo = title_global<float>(local + i * 4);
        float v = title_global<float>(local + 0x10 + i * 4);
        v = v + lo;
        v = v * half;
        at<float>(out, i * 4) = v;
        ctx.xmm[0].f[i] = v;
        ctx.xmm[1].f[i] = half;
    }
    ctx.eax = out;
    ctx.ecx = box + 0x10;
    ctx.edx = at<uint32_t>(box, 0x18);
}

// an exponential scale action (ecx: its rate +4 → +8): the float at byte `offset` of each particle from `begin` to
// `end` (the stride the data's +0x88) multiplied by e^(ln(rate) * time), taken as 1 + x + x*x/2 on the x87 stack as
// the game does; the factor is left in the data argument's slot
void ExpScale(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, uint32_t data_slot, float time,
              uint32_t offset_at) {
    X86Context& ctx = *t_ctx;
    const double rate = double(at<float>(at<uint32_t>(action, 4), 8));
    const uint32_t offset = at<uint8_t>(data, offset_at);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    double x = 0.693147180559945309417 * std::log2(rate);  // fldln2, fyl2x
    x = X87(x * double(time));
    double f = X87(double(g(0x0083EB24)) * x);
    f = X87(f + double(g(0x0083EB20)));
    f = X87(f * x);
    f = X87(f + double(g(0x0083EB20)));
    title_global<float>(data_slot) = float(f);
    const uint32_t stop = offset + end;
    uint32_t p = begin + offset;
    ctx.eax = p;
    ctx.ecx = stop;
    ctx.edx = stride;
    if (p == stop) return;
    const float factor = title_global<float>(data_slot);
    ctx.xmm[0].f[0] = factor;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    for (; p != stop; p += stride) {
        float v = at<float>(p, 0);
        v = v * factor;
        at<float>(p, 0) = v;
        ctx.xmm[1].f[0] = v;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    }
    ctx.eax = p;
}

// a random spawn action (ecx: its generator +0xc → +0x40): the time left (the data's +0x80) run down by `time`, and
// one particle counted per interval the generator draws (its table +4: 1, the time slot) until it is above 0; the
// two argument slots reused for the running values, as the game does; the count in eax
uint32_t apsActionRandomSpawn_Count(uint32_t action, uint32_t data, uint32_t data_slot, uint32_t time_slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t generator = at<uint32_t>(at<uint32_t>(action, 0xC), 0x40);
    StackDepth pushes(12);  // ebx, esi, edi
    float left = at<float>(data, 0x80);
    left = left - title_global<float>(time_slot);
    title_global<float>(data_slot) = left;
    ctx.xmm[1].u[0] = ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    uint32_t count = 0;
    if (!(0.0f < left || left != left)) {
        do {
            count++;
            CallRegs(at<uint32_t>(at<uint32_t>(generator, 0), 4),
                     {{&X86Context::eax, time_slot}, {&X86Context::ecx, generator}, {&X86Context::edx, at<uint32_t>(generator, 0)},
                      {&X86Context::ebx, data}, {&X86Context::esi, generator}, {&X86Context::edi, count}},
                     {1, time_slot});  // pops its arguments
            left = title_global<float>(time_slot);
            left = left + title_global<float>(data_slot);
            title_global<float>(data_slot) = left;
        } while (0.0f >= left);
    }
    ctx.xmm[0].f[0] = left;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<float>(data, 0x80) = left;
    return count;
}

// the component freed to its pool (0x44910 on 0x95f5cc) when asked (bit 0 of the flags)
void FreeComponent(uint32_t component, uint32_t flags) {
    if (flags & 1) CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F5CC), 0x00044910, {component});
}

// a sound component's deleting destructor (ecx, the flags on the stack)
void FxSoundComponent_DeletingDtor(uint32_t component, uint32_t flags) {
    StackDepth push_esi(4);
    CallReg(&X86Context::esi, component, 0x0029EE30, {});
    FreeComponent(component, flags);
}

// a particle component's deleting destructor (ecx, the flags on the stack): its system (+0x2c → +4) told to stop,
// or the reference cleared when it has none
void FxParticleComponent_DeletingDtor(uint32_t component, uint32_t flags) {
    StackDepth push_esi(4);
    at<uint32_t>(component, 0) = 0x008375E0;
    const uint32_t owner = at<uint32_t>(component, 0x2C);
    if (owner != 0) {
        const uint32_t system = at<uint32_t>(owner, 4);
        if (system != 0)
            CallRegs(0x00094800, {{&X86Context::eax, system}, {&X86Context::ecx, system}, {&X86Context::esi, component}},
                     {});  // FxSystem_Stop
        else
            at<uint32_t>(component, 0x2C) = 0;
    }
    at<uint32_t>(component, 0) = 0x00837624;
    at<uint32_t>(component, 4) = 0;
    FreeComponent(component, flags);
}

// a shake/rumble component's deleting destructor (ecx, the flags on the stack): its shake ended and rumble let go
void FxShakeRumbleComponent_DeletingDtor(uint32_t component, uint32_t flags) {
    StackDepth pushes(8);  // esi, edi
    at<uint32_t>(component, 0) = 0x008376D0;
    const uint32_t shake = at<uint32_t>(component, 0x60);
    if (shake != 0) {
        CallRegs(0x00298CA0, {{&X86Context::eax, title_global<uint32_t>(0x0095F5C4)}, {&X86Context::esi, component},
                              {&X86Context::edi, 0}},
                 {shake});  // pops its argument
        at<uint32_t>(component, 0x60) = 0;
    }
    const uint32_t rumble = at<uint32_t>(component, 0x64);
    if (rumble != 0) {
        at<uint32_t>(rumble, 0x3C) = 0;
        at<uint32_t>(component, 0x64) = 0;
    }
    at<uint32_t>(component, 0) = 0x00837624;
    at<uint32_t>(component, 4) = 0;
    if (flags & 1)
        CallRegs(0x00044910, {{&X86Context::ecx, title_global<uint32_t>(0x0095F5CC)}, {&X86Context::edi, 0}}, {component});
}

// an entity's (eax) sound notification ended: its notify handle (+0x3c4) released (0x2b75c0) and cleared with +0x3c8
void Entity_EndSoundNotify(uint32_t entity) {
    StackDepth push_esi(4);
    if (entity == 0) return;
    const uint32_t notify = at<uint32_t>(entity, 0x3C4);
    t_ctx->eax = notify;
    if (notify == 0) return;
    t_ctx->eax = CallRegs(0x002B75C0, {{&X86Context::eax, notify}, {&X86Context::esi, entity}}, {notify});  // pops it
    at<uint32_t>(entity, 0x3C4) = 0;
    at<uint32_t>(entity, 0x3C8) = 0;
}

// a DObj handle (at eax) resolved through the table 0x981418 (0x540 entries); 0 when stale
uint32_t DObjHandle_Resolve(uint32_t at_handle) {
    const uint32_t handle = at<uint32_t>(at_handle, 0);
    const uint32_t slot = handle & 0xFFF;
    t_ctx->ecx = slot;
    t_ctx->edx = handle;
    if (slot >= 0x540) return 0;
    t_ctx->edx = handle >> 12;
    if ((handle >> 12) != title_global<uint32_t>(0x0098141C + slot * 8)) return 0;
    return title_global<uint32_t>(0x00981418 + slot * 8);
}

// lahf after ucomiss with 0: SF 0, ZF, AF 0, PF, bit 1, CF
uint32_t LahfCompareZero(uint32_t eax, float v) {
    const bool unordered = v != v;
    const uint32_t zf = unordered || v == 0.0f, pf = unordered, cf = unordered || v < 0.0f;
    return (eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
}

// a camera shake's (ecx) amplitudes set: the first (xmm0) into +0x18 and +0x28, the second (the stack) into +0x14 and
// +0x24, each only when it is not 0
void CameraShake_SetAmplitude(uint32_t shake, float a, float b) {
    X86Context& ctx = *t_ctx;
    if (!(a == 0.0f)) {
        at<float>(shake, 0x18) = a;
        at<float>(shake, 0x28) = a;
    }
    if (!(b == 0.0f)) {
        at<float>(shake, 0x14) = b;
        at<float>(shake, 0x24) = b;
    }
    ctx.eax = LahfCompareZero(ctx.eax, b);
    ctx.xmm[0].f[0] = b;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
}

// the effect lights (0x988714, count 0x98871c) each freed (0x428d0) and the list emptied (0x13970: ebx 0, esi the
// list)
uint32_t FX_FreeAllEffectLights() {
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t begin = title_global<uint32_t>(0x00988714);
    const uint32_t end = begin + title_global<uint32_t>(0x0098871C) * 4;
    for (uint32_t p = begin; p != end; p += 4)
        if (at<uint32_t>(p, 0) != 0)
            CallRegs(0x000428D0, {{&X86Context::eax, at<uint32_t>(p, 0)}, {&X86Context::esi, p}, {&X86Context::edi, end}},
                     {at<uint32_t>(p, 0)});
    return CallRegs(0x00013970, {{&X86Context::ebx, 0}, {&X86Context::esi, 0x00988714}, {&X86Context::edi, end}}, {});
}

// a free camera-shake slot of a set (edx): the first of its five 0x40-byte slots (from +0xc) whose in-use flag
// (+0x3c) is clear, zeroed and marked in use; 0 when none is free
uint32_t CameraShake_AllocSlot(uint32_t set) {
    StackDepth push_edi(4);
    X86Context& ctx = *t_ctx;
    uint32_t i = 0;
    for (; i < 5; i++)
        if (at<uint32_t>(set, 0x48 + i * 0x40) == 0) break;
    if (i == 5) {
        ctx.ecx = set + 0x48 + 5 * 0x40;
        return 0;
    }
    const uint32_t slot = Wrap(i * 0x40 + set + 0xC);
    ctx.edx = slot;
    if (slot == 0) {
        ctx.ecx = set + 0x48 + i * 0x40;
        return 0;
    }
    for (uint32_t k = 0; k < 0x40; k += 4) at<uint32_t>(slot, k) = 0;
    at<uint32_t>(slot, 0) = 0;
    at<uint32_t>(slot, 0x3C) = 1;
    ctx.ecx = 0;
    return slot;
}

// a shake/rumble description (esi) set up: its two names (+0x18, +0x38) emptied (0x11d5d0), flags cleared and its
// two ranges 0 to 0x83eb20; xmm0 0 and xmm1 the constant after
uint32_t ShakeRumbleDesc_Init(uint32_t desc) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // ebp, edi
    for (uint32_t i = 0; i < 2; i++) {
        const uint32_t name = desc + 0x18 + i * 0x20;
        CallRegs(0x0011D5D0, {{&X86Context::ecx, name}, {&X86Context::edi, name}, {&X86Context::ebp, 2 - i}}, {0});
    }
    const float one = g(0x0083EB20);
    at<uint8_t>(desc, 0) = 0;
    at<float>(desc, 4) = 0.0f;
    at<float>(desc, 8) = one;
    at<float>(desc, 0xC) = 0.0f;
    at<float>(desc, 0x10) = one;
    at<float>(desc, 0x14) = 0.0f;
    at<uint8_t>(desc, 0x1C) = 0;
    at<uint8_t>(desc, 0x20) = 0;
    at<float>(desc, 0x24) = 0.0f;
    at<float>(desc, 0x28) = one;
    at<float>(desc, 0x2C) = 0.0f;
    at<float>(desc, 0x30) = one;
    at<float>(desc, 0x34) = 0.0f;
    at<uint8_t>(desc, 0x3C) = 0;
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].f[0] = one;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    return desc;
}

// every system in a list (ecx: count +0x1e4, systems from +4) has its bounds updated (0x949e0, ret 4), with a
// 16-byte aligned local for the result; eax the count
uint32_t FxSystemList_UpdateBounds(uint32_t list) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebp = ctx.ebp;
    kernel::W32(entry - 4, ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(frame - 0x28, ctx.ebx);
    kernel::W32(frame - 0x2C, ctx.esi);
    kernel::W32(frame - 0x30, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = frame - 0x30;
    const uint32_t local = frame - 0x20;
    int32_t i = 0;
    uint32_t count = at<uint32_t>(list, 0x1E4);
    for (; i < int32_t(count); i++) {
        const uint32_t system = at<uint32_t>(list, 4 + i * 4);
        if (system != 0)
            CallRegs(0x000949E0, {{&X86Context::eax, local}, {&X86Context::ecx, system}, {&X86Context::ebx, list},
                                  {&X86Context::esi, list + 4 + i * 4}, {&X86Context::edi, uint32_t(i)}},
                     {local});
        count = at<uint32_t>(list, 0x1E4);
    }
    ctx.esp = entry;
    ctx.ebp = ebp;
    return count;
}

// `count` systems (0x70 bytes each) from the allocator (its +4, with the given alignment), each one's lists and
// counts cleared and its id (+0x64) none
uint32_t FxSystem_AllocArray(int32_t count, uint32_t align) {
    X86Context& ctx = *t_ctx;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    StackDepth push_esi(4);
    const uint32_t array = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 4),
                                    {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
                                     {&X86Context::edx, uint32_t(count) * 0x70}, {&X86Context::esi, uint32_t(count)}},
                                    {uint32_t(count) * 0x70, align});
    ctx.edx = 0;
    if (count <= 0) return array;
    uint32_t p = array + 0x5A;
    for (int32_t n = count; n != 0; n--, p += 0x70) {
        if (p - 0x5A == 0) continue;
        at<uint32_t>(p - 0x12, 0) = 0;
        at<uint32_t>(p - 6, 0) = 0;
        at<uint16_t>(p - 2, 0) = 0;
        at<uint16_t>(p, 0) = 0;
        at<uint32_t>(p + 2, 0) = 0;
        at<uint16_t>(p + 6, 0) = 0;
        at<uint16_t>(p + 8, 0) = 0;
        at<uint32_t>(p + 0xA, 0) = 0xFFFFFFFF;
    }
    ctx.ecx = p;
    return array;
}

// the system pool (0x909994) made: 0x2c bytes from the allocator, its memory manager (+8) set up (0x9b6e0), `count`
// systems (0x95f20) at +0 and registered with the manager (0x9b9d0); eax what that leaves, 0 when out of memory
uint32_t FxSystemPool_Init(uint32_t count) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    kernel::W32(entry - 4, ctx.esi);
    StackDepth push_esi(4);
    const uint32_t pool = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 4),
                                   {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator}},
                                   {0x2C, 0x10});
    if (pool == 0) return 0;
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.edi);
    StackDepth pushes(8);  // ebx, edi
    const uint32_t manager = pool + 8;
    title_global<uint32_t>(0x00909994) = pool;
    CallRegs(0x0009B6E0, {{&X86Context::ecx, manager}, {&X86Context::esi, pool}, {&X86Context::edi, manager}}, {0});
    at<uint32_t>(pool, 4) = count;
    const uint32_t systems = CallRegs(0x00095F20, {{&X86Context::ebx, count}, {&X86Context::esi, pool},
                                                    {&X86Context::edi, manager}},
                                      {count, 0x10});
    at<uint32_t>(pool, 0) = systems;
    return CallRegs(0x0009B9D0, {{&X86Context::eax, systems}, {&X86Context::ecx, manager}, {&X86Context::ebx, count},
                                 {&X86Context::esi, pool}, {&X86Context::edi, manager}},
                    {count, 0x70, systems});
}

// the system pool (ecx) destroyed: its manager (+8) cleared (0x9ba60), every system (0x94ad0) destroyed, the array
// freed, the manager torn down (0x9bee0) and 0x909994 cleared; eax what the last call left
uint32_t FxSystemPool_Destroy(uint32_t pool) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebx);
    kernel::W32(entry - 8, ctx.ebp);
    kernel::W32(entry - 12, ctx.esi);
    StackDepth pushes(12);
    const uint32_t manager = pool + 8;
    CallRegs(0x0009BA60, {{&X86Context::ecx, manager}, {&X86Context::esi, pool}, {&X86Context::ebp, manager}}, {});
    const uint32_t systems = at<uint32_t>(pool, 0);
    const int32_t count = int32_t(at<uint32_t>(pool, 4));
    if (count > 0) {
        kernel::W32(entry - 16, ctx.edi);
        StackDepth push_edi(4);
        for (int32_t i = 0; i < count; i++) {
            const uint32_t system = systems + uint32_t(i) * 0x70;
            CallRegs(0x00094AD0, {{&X86Context::ecx, system}, {&X86Context::edi, system},
                                  {&X86Context::esi, uint32_t(count - i)}, {&X86Context::ebx, systems},
                                  {&X86Context::ebp, manager}},
                     {});
        }
    }
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
             {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
              {&X86Context::ebx, systems}, {&X86Context::ebp, manager}, {&X86Context::esi, count > 0 ? 0 : uint32_t(count)}},
             {systems});
    const uint32_t r = CallRegs(0x0009BEE0, {{&X86Context::ecx, manager}, {&X86Context::ebx, systems},
                                             {&X86Context::ebp, manager}},
                                {});
    title_global<uint32_t>(0x00909994) = 0;
    return r;
}

// a system (ecx) drawn: each of its emitters (+0x54, count +0x5a) drawn (0x95e80, ret 4) with the argument, flag 2
// of +0x4e set when one says 1; eax as the last step leaves it
uint32_t FxSystem_Draw(uint32_t system, uint32_t arg) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    uint32_t eax = uint32_t(at<uint16_t>(system, 0x4E)) & 0xFFFFFFFDu;
    at<uint16_t>(system, 0x4E) = uint16_t(eax);
    const uint32_t begin = at<uint32_t>(system, 0x54);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
    ctx.edx = begin;
    ctx.ecx = uint32_t(int32_t(at<int16_t>(system, 0x5A)));
    if (begin == end) return eax;
    StackDepth push_ebp(4);
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t emitter = at<uint32_t>(p, 0);
        ctx.ecx = emitter;
        if (emitter == 0) continue;
        eax = CallRegs(0x00095E80, {{&X86Context::ecx, emitter}, {&X86Context::esi, p}, {&X86Context::edi, system},
                                    {&X86Context::ebx, end}, {&X86Context::ebp, arg}},
                       {arg});
        if (eax == 1) {
            eax = (eax & 0xFFFF0000u) | uint16_t(at<uint16_t>(system, 0x4E) | 2);
            at<uint16_t>(system, 0x4E) = uint16_t(eax);
        }
    }
    return eax;
}

// every system in a list (ecx) destroyed: flagged (4 of +0x4e), destroyed (0x94ad0) and handed back to the pool's
// manager (0x909994 +8, 0x9b770), its entry and the count cleared; eax the count as last read
uint32_t FxSystemList_DestroyAll(uint32_t list) {
    StackDepth pushes(8);  // ebx, ebp
    uint32_t count = at<uint32_t>(list, 0x1E4);
    if (int32_t(count) > 0) {
        StackDepth more(8);  // esi, edi
        for (int32_t i = 0; i < int32_t(count); i++) {
            const uint32_t slot = list + 4 + uint32_t(i) * 4;
            const uint32_t system = at<uint32_t>(slot, 0);
            if (system != 0) {
                at<uint16_t>(system, 0x4E) |= 4;
                CallRegs(0x00094AD0, {{&X86Context::ecx, system}, {&X86Context::esi, system}, {&X86Context::edi, slot},
                                      {&X86Context::ebx, uint32_t(i)}, {&X86Context::ebp, list}},
                         {});
                CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909994) + 8},
                                      {&X86Context::esi, system}, {&X86Context::edi, slot},
                                      {&X86Context::ebx, uint32_t(i)}, {&X86Context::ebp, list}},
                         {system});
            }
            at<uint32_t>(slot, 0) = 0;
            count = at<uint32_t>(list, 0x1E4);
        }
    }
    at<uint32_t>(list, 0x1E4) = 0;
    return count;
}

// an angular drag action (ecx: its rate +4 → +8): the float at byte +0x99 of each particle from `begin` to `end`
// (the stride the data's +0x88) scaled by a cubic in minus rate times the time (0x7c90b8, 0x83eb24, 0x83eb20);
// eax and ecx left at the end, xmm0 the factor
void apsActionAngularDrag_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    float x = at<float>(at<uint32_t>(action, 4), 8);
    x = x * time;
    const uint32_t offset = at<uint8_t>(data, 0x99);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const float one = g(0x0083EB20);
    float m = 0.0f;
    m = m - x;
    float f = m * g(0x007C90B8);
    f = f + g(0x0083EB24);
    f = f * m;
    const uint32_t stop = offset + end;
    uint32_t p = begin + offset;
    f = f + one;
    f = f * m;
    f = f + one;
    ctx.xmm[0].f[0] = f;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].f[0] = m;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = one;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    for (; p != stop; p += stride) {
        float v = at<float>(p, 0);
        v = v * f;
        at<float>(p, 0) = v;
        ctx.xmm[1].f[0] = v;
    }
    ctx.eax = p;
    ctx.ecx = stop;
    ctx.edx = stride;
}

// a position move action: the position (+0, three floats) of each particle from `begin` to `end` (the stride the
// data's +0x88) moved by its velocity (byte +0x97) times the time, four lanes at once with the fourth kept
void apsActionPositionMove_Apply(uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(entry - 4, ctx.ebp);
    kernel::W32(frame - 0x10, ctx.esi);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    uint32_t v = at<uint8_t>(data, 0x97) + begin;
    ctx.edx = stride;
    ctx.ecx = v;
    ctx.eax = begin;
    if (begin == end) return;
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = time;
    uint32_t p = begin;
    for (; p != end; p += stride, v += stride) {
        for (uint32_t i = 0; i < 4; i++) {
            float a = at<float>(v, i * 4);
            a = a * time;
            x1.f[i] = a;
        }
        for (uint32_t i = 0; i < 4; i++) {
            float b = at<float>(p, i * 4);
            b = b + x1.f[i];
            x0.f[i] = b;
        }
        x1.f[0] = at<float>(p, 0xC);
        x1.u[1] = x1.u[2] = x1.u[3] = 0;
        for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = x0.f[i];
        at<float>(p, 0xC) = x1.f[0];
    }
    ctx.eax = p;
    ctx.ecx = v;
}

// a UV frame action (ecx: its rate +4 → +0x10, range +8 to +0xc): the float at byte +0x94 of each particle from
// `begin` to `end` (the stride the data's +0x88) advanced by rate times the time and wrapped into the range
void apsActionUVFrame_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t params = at<uint32_t>(action, 4);
    const uint32_t offset = at<uint8_t>(data, 0x94);
    float step = at<float>(params, 0x10);
    const float low = at<float>(params, 8);
    const float high = at<float>(params, 0xC);
    step = step * time;
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const uint32_t stop = offset + end;
    uint32_t p = offset + begin;
    ctx.edx = end;
    ctx.xmm[1].f[0] = high;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = low;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    ctx.xmm[3].f[0] = step;
    ctx.xmm[3].u[1] = ctx.xmm[3].u[2] = ctx.xmm[3].u[3] = 0;
    for (; p != stop; p += stride) {
        X86Xmm& x0 = ctx.xmm[0];
        float x = at<float>(p, 0);
        x0.u[1] = x0.u[2] = x0.u[3] = 0;
        x = x + step;
        if (x >= high) {
            x = x - high;
            x = x + low;
        }
        if (low > x) {
            float d = low;
            d = d - x;
            ctx.xmm[4].f[0] = d;
            ctx.xmm[4].u[1] = ctx.xmm[4].u[2] = ctx.xmm[4].u[3] = 0;
            x = high;
            x = x - d;
        }
        x0.f[0] = x;
        at<float>(p, 0) = x;
    }
    ctx.eax = p;
    ctx.ecx = stop;
}

// an effect played at a position (esi) with no direction: an identity axis (0x1c140) and the position made a
// matrix in a 16-byte aligned local, then 0x23c040(effect, matrix, 0, 0, -1, 0); eax what that leaves
uint32_t FX_PlayEffectAt(uint32_t effect, uint32_t position) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebp = ctx.ebp;
    kernel::W32(entry - 4, ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    const uint32_t matrix = frame - 0x40;
    ctx.ebp = entry - 4;
    ctx.esp = frame - 0x50;
    CallRegs(0x0001C140, {{&X86Context::eax, matrix}}, {matrix});
    const float x = at<float>(position, 0), y = at<float>(position, 4), z = at<float>(position, 8);
    at<float>(frame - 0x44, 0) = x;
    at<float>(frame - 0x48, 0) = z;
    at<float>(frame - 0x4C, 0) = y;
    at<float>(frame - 0x50, 0) = x;
    at<float>(frame - 0x10, 0) = x;
    at<float>(frame - 0x0C, 0) = y;
    at<float>(frame - 0x08, 0) = z;
    at<float>(frame - 0x04, 0) = x;
    ctx.xmm[0].f[0] = x, ctx.xmm[0].f[1] = y, ctx.xmm[0].f[2] = z, ctx.xmm[0].f[3] = x;
    ctx.xmm[1].f[0] = z;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = y;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    const uint32_t r = CallRegs(0x0023C040, {{&X86Context::eax, frame - 0x60}, {&X86Context::ecx, matrix},
                                             {&X86Context::edx, effect}},
                                {effect, matrix, 0, 0, 0xFFFFFFFF, 0});
    ctx.esp = entry;
    ctx.ebp = ebp;
    return r;
}

// a trigger table's (esi: entries +0x20 of 0x34 bytes, count +0x24) entry by name (strcmp 0x1f1443); 0 when none
uint32_t FXTriggerTable_Find(uint32_t table, uint32_t name) {
    StackDepth pushes(12);  // ebx, ebp, edi
    for (uint32_t i = 0; i < at<uint32_t>(table, 0x24); i++) {
        const uint32_t entry = at<uint32_t>(table, 0x20) + i * 0x34;
        if (CallRegs(0x001F1443, {{&X86Context::ebx, i * 0x34}, {&X86Context::ebp, name}, {&X86Context::edi, i}},
                     {entry, name}) == 0)
            return at<uint32_t>(table, 0x20) + i * 0x34;
    }
    return 0;
}

// an emitter taken out of a list (ecx: emitters +4, count word +0xa): released (0x971a0 with the argument) and its
// slot handed back to the particle pool's manager (0x909f64 +8, 0x9b770), the list's last emitter moved into its
// index (+0xac, then none), the count lowered; eax the count as a word less one
uint32_t FxEmitterList_Remove(uint32_t list, uint32_t emitter, uint32_t arg) {
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t index = uint32_t(int32_t(at<int16_t>(emitter, 0xAC)));
    CallRegs(0x000971A0, {{&X86Context::eax, arg}, {&X86Context::ecx, emitter}, {&X86Context::ebx, index},
                          {&X86Context::esi, list}, {&X86Context::edi, emitter}},
             {arg});
    CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909F64) + 8}, {&X86Context::ebx, index},
                          {&X86Context::esi, list}, {&X86Context::edi, emitter}},
             {emitter});
    at<uint16_t>(emitter, 0xAC) = 0xFFFF;
    if (at<int16_t>(list, 0xA) > 1) {
        const uint32_t emitters = at<uint32_t>(list, 4);
        const uint32_t last = at<uint32_t>(emitters + uint32_t(int32_t(at<int16_t>(list, 0xA))) * 4 - 4, 0);
        at<uint32_t>(emitters + index * 4, 0) = last;
        at<uint16_t>(at<uint32_t>(at<uint32_t>(list, 4) + index * 4, 0), 0xAC) = uint16_t(index);
    }
    uint32_t eax = at<uint16_t>(list, 0xA);
    if (uint16_t(eax) != 0) {
        eax = eax - 1;
        at<uint16_t>(list, 0xA) = uint16_t(eax);
    }
    return eax;
}

// a rumble's (edx) two lists (+8 and +0x18, each a head and an end marker after it) searched for the entry with
// the id (+8); its scale (+0x10) set to xmm0. The walk stops before an entry with no next one.
uint32_t Rumble_SetScale(uint32_t rumble, uint32_t id, uint32_t scale_bits) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    uint32_t list = rumble + 8, eax = 0, ecx = 0;
    for (uint32_t n = 0; n < 2; n++, list += 0x10) {
        ecx = at<uint32_t>(list, 0);
        eax = ecx != 0 ? at<uint32_t>(ecx, 0) : 0;
        if (ecx == list + 4 || eax == 0) continue;
        for (;;) {
            if (at<uint32_t>(ecx, 8) == id) {
                at<uint32_t>(ecx, 0x10) = scale_bits;
                break;
            }
            if (eax == 0) break;
            ecx = eax;
            eax = at<uint32_t>(eax, 0);
            if (eax == 0) break;
        }
    }
    ctx.ecx = ecx;
    ctx.edx = list;
    return eax;
}

// an emitter's (ecx) origin set: the new one (16 bytes) at +0x40, the old one moved to +0x50, or the new one there
// too when +0x50 still holds the unset marker 0x7c5330 (its first three lanes equal)
uint32_t FxEmitter_SetOrigin(uint32_t emitter, uint32_t origin) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(entry - 4, ctx.ebp);
    kernel::W32(frame - 0x10, ctx.esi);
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    uint32_t mask = 0;
    for (uint32_t i = 0; i < 4; i++) {
        x0.u[i] = title_global<uint32_t>(0x007C5330 + i * 4);
        const bool equal = at<float>(emitter, 0x50 + i * 4) == x0.f[i];
        x1.u[i] = equal ? 0xFFFFFFFFu : 0;
        if (equal) mask |= 1u << i;
    }
    const uint32_t from = (mask & 7) == 7 ? origin : emitter + 0x40;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(emitter, 0x50 + i) = at<uint32_t>(from, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(emitter, 0x40 + i) = at<uint32_t>(origin, i);
    ctx.ecx = emitter + 0x40;
    ctx.edx = at<uint32_t>(origin, 8);
    return at<uint32_t>(origin, 0xC);
}

// the first effect in a list (ecx: count +0, effects from +4) with the id (+0x4c, eax) stopped: each of its
// components (count +0, from +4) told to stop (its table's +0xc); eax the effect's component count as last read,
// or the list's count when none has the id
uint32_t FX_StopEffectById(uint32_t list, uint32_t id) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    const uint32_t count = at<uint32_t>(list, 0);
    uint32_t i = 0;
    for (; i < count; i++)
        if (at<uint32_t>(at<uint32_t>(list, 4 + i * 4), 0x4C) == id) break;
    ctx.ecx = count;
    if (i == count) {
        if (count != 0) ctx.edx = list + 4 + i * 4;
        return i;
    }
    StackDepth push_ebx(4);
    ctx.edx = list + 4 + i * 4;
    const uint32_t effect = at<uint32_t>(list, 4 + i * 4);
    uint32_t n = at<uint32_t>(effect, 0);
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t component = at<uint32_t>(effect, 4 + j * 4);
        const uint32_t table = at<uint32_t>(component, 0);
        CallRegs(at<uint32_t>(table, 0xC), {{&X86Context::eax, table}, {&X86Context::ecx, component},
                                            {&X86Context::ebx, effect}, {&X86Context::esi, j},
                                            {&X86Context::edi, effect + 4 + j * 4}},
                 {});
        n = at<uint32_t>(effect, 0);
    }
    return n;
}

// a component list (esi: count +0, from +4) pruned: each component that says it is done (its table's +0x20) and
// is not kept (flag 1 of +0x10) deleted (its table's +0, flags 1) and replaced by the last one; eax the count
uint32_t FX_PruneComponents(uint32_t list) {
    StackDepth push_ebp(4);
    uint32_t count = at<uint32_t>(list, 0);
    if (count == 0) return 0;
    StackDepth push_edi(4);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t slot = list + 4 + i * 4;
        const uint32_t component = at<uint32_t>(slot, 0);
        const uint32_t table = at<uint32_t>(component, 0);
        const uint32_t done = CallRegs(at<uint32_t>(table, 0x20), {{&X86Context::eax, table},
                                                                   {&X86Context::ecx, component},
                                                                   {&X86Context::ebp, i}, {&X86Context::edi, slot}},
                                       {});
        if ((done & 0xFF) != 0 && (at<uint8_t>(at<uint32_t>(slot, 0), 0x10) & 1) == 0) {
            const uint32_t c = at<uint32_t>(slot, 0);
            if (c != 0)
                CallRegs(at<uint32_t>(at<uint32_t>(c, 0), 0), {{&X86Context::ecx, c},
                                                               {&X86Context::edx, at<uint32_t>(c, 0)},
                                                               {&X86Context::ebp, i}, {&X86Context::edi, slot}},
                         {1});
            at<uint32_t>(slot, 0) = at<uint32_t>(list, at<uint32_t>(list, 0) * 4);
            if (at<uint32_t>(list, 0) != 0) at<uint32_t>(list, 0) = at<uint32_t>(list, 0) - 1;
            i--;
        }
        count = at<uint32_t>(list, 0);
    }
    return count;
}

// every effect in a list (esi: count +0, from +4) with the id (+0x4c) freed: its components destroyed (0x296d10)
// and its memory back to the small heap 0x95f5bc (0x44910), replaced by the last one; eax the count
uint32_t FX_FreeEffectsById(uint32_t list, uint32_t id) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebp(4);
    uint32_t count = at<uint32_t>(list, 0);
    if (count == 0) return 0;
    StackDepth pushes(8);  // ebx, edi
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t slot = list + 4 + i * 4;
        const uint32_t effect = at<uint32_t>(slot, 0);
        if (at<uint32_t>(effect, 0x4C) == id) {
            if (effect != 0) {
                CallRegs(0x00296D10, {{&X86Context::eax, id}, {&X86Context::ebx, effect}, {&X86Context::ebp, i},
                                      {&X86Context::edi, slot}},
                         {effect});
                CallRegs(0x00044910, {{&X86Context::ecx, title_global<uint32_t>(0x0095F5BC)},
                                      {&X86Context::ebx, effect}, {&X86Context::ebp, i}, {&X86Context::edi, slot}},
                         {effect});
            }
            const uint32_t n = at<uint32_t>(list, 0);
            ctx.ecx = n;
            ctx.edx = at<uint32_t>(list, n * 4);
            at<uint32_t>(slot, 0) = ctx.edx;
            if (n != 0) at<uint32_t>(list, 0) = n - 1;
            i--;
        }
        count = at<uint32_t>(list, 0);
    }
    return count;
}

// an effect system made from a definition: a system from the pool (0x909994 +8, 0x9ba90) set up (0x95470); on
// failure a log line (0x9d000 on 0x909908) and 0, the system destroyed when the set-up failed
uint32_t apsEffect_Create(uint32_t definition, uint32_t arg) {
    StackDepth pushes(8);  // esi, edi
    const uint32_t system = CallRegs(0x0009BA90, {{&X86Context::ecx, title_global<uint32_t>(0x00909994) + 8}},
                                     {0x70});
    if (system == 0) {
        CallRegs(0x0009D000, {{&X86Context::edx, title_global<uint32_t>(0x00909908)}, {&X86Context::esi, 0}},
                 {title_global<uint32_t>(0x00909908), 1, 0x007C5030});
        return 0;
    }
    const uint32_t r = CallRegs(0x00095470, {{&X86Context::eax, arg}, {&X86Context::ecx, system},
                                             {&X86Context::esi, system}, {&X86Context::edi, definition}},
                                {definition, arg});
    if (r != 0) return system;
    CallRegs(0x0009D000, {{&X86Context::ecx, title_global<uint32_t>(0x00909908)}, {&X86Context::esi, system},
                          {&X86Context::edi, definition + 0x6C}},
             {title_global<uint32_t>(0x00909908), 1, 0x007C504C, definition + 0x6C});
    CallRegs(0x00094AD0, {{&X86Context::ecx, system}, {&X86Context::esi, system},
                          {&X86Context::edi, definition + 0x6C}},
             {});
    return 0;
}

// a pool set (ecx: pools +0, count word +6) cleared: each pool's slot table freed (unless its own) and the pool
// freed to the allocator, then the set's array resized to none (0x9c620)
uint32_t apsPoolSet_Clear(uint32_t set) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, set);
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.ebp);
    kernel::W32(entry - 16, ctx.edi);
    StackDepth pushes(16);  // ecx, ebx, ebp, edi
    const uint32_t begin = at<uint32_t>(set, 0);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(set, 6))) * 4;
    if (begin != end) {
        kernel::W32(entry - 20, ctx.esi);
        StackDepth push_esi(4);
        for (uint32_t p = begin; p != end; p += 4) {
            const uint32_t pool = at<uint32_t>(p, 0);
            const uint32_t table = at<uint32_t>(pool, 0x1C);
            uint32_t allocator = title_global<uint32_t>(0x008BB760);
            if (table != 0) {
                if (table != pool + 0x24)
                    CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
                             {{&X86Context::eax, table}, {&X86Context::ecx, allocator},
                              {&X86Context::edx, at<uint32_t>(allocator, 0)}, {&X86Context::ebx, end},
                              {&X86Context::ebp, 0}, {&X86Context::esi, pool}, {&X86Context::edi, p}},
                             {table});
                at<uint32_t>(pool, 0x1C) = 0;
            }
            at<uint32_t>(pool, 0x18) = 0;
            allocator = title_global<uint32_t>(0x008BB760);  // read again: the first free may have changed it
            CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
                     {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
                      {&X86Context::ebx, end}, {&X86Context::ebp, 0}, {&X86Context::esi, pool}, {&X86Context::edi, p}},
                     {pool});
        }
    }
    return CallRegs(0x0009C620, {{&X86Context::ecx, set}, {&X86Context::ebx, end}, {&X86Context::ebp, 0},
                                 {&X86Context::edi, end}},
                    {0});
}

// an element added to a list (ecx): by 0x9cb60, or 0x9f570 when the element has +0x14; an element whose type
// (its table's +4) is 'SpDe' becomes the list's +8 (by the second way only when +8 is empty). The element is
// passed by the address of the argument.
uint32_t apsElementList_Add(uint32_t list, uint32_t element, uint32_t at_element) {
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t type = CallRegs(at<uint32_t>(at<uint32_t>(element, 0), 4),
                                   {{&X86Context::eax, at<uint32_t>(element, 0)}, {&X86Context::ecx, element},
                                    {&X86Context::ebx, element}, {&X86Context::edi, list}},
                                   {});
    const uint32_t spawn = type == 0x53704465 ? element : 0;
    if (at<uint32_t>(element, 0x14) == 0) {
        const uint32_t r = CallRegs(0x0009CB60, {{&X86Context::eax, 0}, {&X86Context::ecx, list},
                                                 {&X86Context::ebx, element}, {&X86Context::esi, spawn},
                                                 {&X86Context::edi, list}},
                                    {at_element});
        if (spawn != 0) at<uint32_t>(list, 8) = spawn;
        return r;
    }
    uint32_t r = CallRegs(0x0009F570, {{&X86Context::eax, at<uint32_t>(element, 0x14)}, {&X86Context::ecx, list},
                                       {&X86Context::edx, at_element}, {&X86Context::ebx, element},
                                       {&X86Context::esi, spawn}, {&X86Context::edi, list}},
                          {at_element});
    if (spawn != 0) {
        r = at<uint32_t>(list, 8);
        if (r == 0) at<uint32_t>(list, 8) = spawn;
    }
    return r;
}

// a memory pool (ecx) set up for `count` slots of `size` bytes at `base`: its slot table (0x9c210, 4-aligned) made
// when it has none, the slots chained in order (the last one's next none) and the free list at 0; eax the table,
// or 0 for no slots
uint32_t apsMemoryPool_Init(uint32_t pool, uint32_t count, uint32_t size, uint32_t base) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    at<uint32_t>(pool, 0) = count;
    at<uint32_t>(pool, 0x14) = size;
    at<uint32_t>(pool, 0x18) = base;
    ctx.ecx = size;
    ctx.edx = base;
    if (count == 0) return 0;
    if (at<uint32_t>(pool, 0x1C) == 0)
        at<uint32_t>(pool, 0x1C) = CallRegs(0x0009C210, {{&X86Context::ecx, 0}, {&X86Context::esi, pool}}, {count, 4});
    int32_t i = 0;
    for (; i < int32_t(at<uint32_t>(pool, 0)); i++) {
        const uint32_t slot = at<uint32_t>(pool, 0x1C) + uint32_t(i) * 8;
        at<uint16_t>(slot, 0) = uint16_t(i);
        at<uint16_t>(at<uint32_t>(pool, 0x1C) + uint32_t(i) * 8, 2) = uint16_t(i + 1);
        at<uint32_t>(at<uint32_t>(pool, 0x1C) + uint32_t(i) * 8, 4) &= 0xFF000000u;
        at<uint8_t>(at<uint32_t>(pool, 0x1C) + uint32_t(i) * 8, 7) = 0;
    }
    const uint32_t n = at<uint32_t>(pool, 0);
    const uint32_t table = at<uint32_t>(pool, 0x1C);
    at<uint16_t>(table + n * 8 - 6, 0) = 0xFFFF;
    at<uint16_t>(pool, 0x20) = 0;
    ctx.ecx = n;
    ctx.edx = n;
    return table;
}

// an effect's components (count +0, from +4) let go: those to be recycled (bit 3 of +0x10) told so (their table's
// +0x1c with 0x40000000) and kept in the recycle list of 0x95f5b4 (+0x808, count +0x804, at most 64), the others
// deleted (their table's +0, flags 1); eax the count
uint32_t FX_FreeEffectComponents(uint32_t effect) {
    StackDepth pushes(8);  // ebx, ebp
    uint32_t count = at<uint32_t>(effect, 0);
    if (count == 0) return 0;
    StackDepth more(8);  // esi, edi
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t component = at<uint32_t>(effect, 4 + i * 4);
        if ((at<uint32_t>(component, 0x10) >> 3) & 1) {
            const uint32_t recycle = title_global<uint32_t>(0x0095F5B4);
            const uint32_t table = at<uint32_t>(component, 0);
            CallRegs(at<uint32_t>(table, 0x1C), {{&X86Context::eax, (at<uint32_t>(component, 0x10) >> 3)},
                                                 {&X86Context::ecx, component}, {&X86Context::edx, table},
                                                 {&X86Context::ebx, effect + 4 + i * 4}, {&X86Context::ebp, i},
                                                 {&X86Context::esi, component}, {&X86Context::edi, recycle}},
                     {0x40000000});
            const int32_t n = int32_t(at<uint32_t>(recycle, 0x804));
            if (n < 0x40) {
                at<uint32_t>(recycle + uint32_t(n) * 4, 0x808) = component;
                at<uint32_t>(recycle, 0x804) += 1;
            }
        } else if (component != 0) {
            const uint32_t table = at<uint32_t>(component, 0);
            CallRegs(at<uint32_t>(table, 0), {{&X86Context::eax, table}, {&X86Context::ecx, component},
                                              {&X86Context::ebx, effect + 4 + i * 4}, {&X86Context::ebp, i},
                                              {&X86Context::esi, component}},
                     {1});
        }
        count = at<uint32_t>(effect, 0);
        t_ctx->ecx = effect;
    }
    return count;
}

// every effect handle (0x988ce8, count 0x988cf0) released (0x29560) and its slot put back on the free list
// (0x988814, count 0x988810, at most 240); both effect vectors emptied (0x13970) and freed (0x939b0), and cleared
uint32_t FX_ClearEffects() {
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t begin = title_global<uint32_t>(0x00988CE8);
    const uint32_t end = begin + title_global<uint32_t>(0x00988CF0) * 4;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t handle = at<uint32_t>(p, 0);
        if (handle == 0) continue;
        CallRegs(0x00029560, {{&X86Context::ecx, handle}, {&X86Context::ebx, end}, {&X86Context::ebp, 0},
                              {&X86Context::esi, handle}, {&X86Context::edi, p}},
                 {});
        at<uint16_t>(handle, 0) = uint16_t(title_global<uint32_t>(0x00988810));
        const int32_t n = int32_t(title_global<uint32_t>(0x00988810));
        if (n < 0xF0) {
            title_global<uint32_t>(0x00988814 + uint32_t(n) * 4) = at<uint32_t>(handle, 0);
            title_global<uint32_t>(0x00988810) += 1;
        }
    }
    CallRegs(0x00013970, {{&X86Context::ebx, 0}, {&X86Context::ebp, 0}, {&X86Context::esi, 0x00988CE8},
                          {&X86Context::edi, end}},
             {});
    CallRegs(0x00013970, {{&X86Context::ebx, 0}, {&X86Context::ebp, 0}, {&X86Context::esi, 0x00988804},
                          {&X86Context::edi, end}},
             {});
    const uint32_t handles = title_global<uint32_t>(0x00988CE8);
    if (handles != 0)
        CallRegs(0x000939B0, {{&X86Context::eax, handles}, {&X86Context::ebx, 0}, {&X86Context::ebp, 0},
                              {&X86Context::esi, 0x00988804}, {&X86Context::edi, end}},
                 {handles});
    const uint32_t live = title_global<uint32_t>(0x00988804);
    title_global<uint32_t>(0x00988CE8) = 0;
    title_global<uint32_t>(0x00988CEC) = 0;
    title_global<uint32_t>(0x00988CF0) = 0;
    uint32_t r = live;
    if (live != 0)
        r = CallRegs(0x000939B0, {{&X86Context::eax, live}, {&X86Context::ebx, 0}, {&X86Context::ebp, 0},
                                  {&X86Context::esi, 0x00988804}, {&X86Context::edi, end}},
                     {live});
    title_global<uint32_t>(0x00988804) = 0;
    title_global<uint32_t>(0x00988808) = 0;
    title_global<uint32_t>(0x0098880C) = 0;
    return r;
}

// every effect in a list (esi: count +0, from +4) freed (0x296d10, then the small heap 0x95f5bc), every recycled
// component (+0x808, count +0x804) deleted, then all effects cleared (0x23b6d0)
uint32_t FX_FreeAllEffects(uint32_t list) {
    if (at<uint32_t>(list, 0) != 0) {
        StackDepth push_edi(4);
        while (at<uint32_t>(list, 0) != 0) {
            const uint32_t effect = at<uint32_t>(list, 4);
            if (effect != 0) {
                CallRegs(0x00296D10, {{&X86Context::esi, list}, {&X86Context::edi, effect}}, {effect});
                CallRegs(0x00044910, {{&X86Context::ecx, title_global<uint32_t>(0x0095F5BC)},
                                      {&X86Context::esi, list}, {&X86Context::edi, effect}},
                         {effect});
            }
            at<uint32_t>(list, 4) = at<uint32_t>(list, at<uint32_t>(list, 0) * 4);
            if (at<uint32_t>(list, 0) != 0) at<uint32_t>(list, 0) -= 1;
        }
    }
    while (at<uint32_t>(list, 0x804) != 0) {
        const uint32_t component = at<uint32_t>(list, 0x808);
        if (component != 0) {
            const uint32_t table = at<uint32_t>(component, 0);
            CallRegs(at<uint32_t>(table, 0), {{&X86Context::ecx, component}, {&X86Context::edx, table},
                                              {&X86Context::esi, list}},
                     {1});
        }
        at<uint32_t>(list, 0x808) = at<uint32_t>(list, 0x804 + at<uint32_t>(list, 0x804) * 4);
        if (at<uint32_t>(list, 0x804) != 0) at<uint32_t>(list, 0x804) -= 1;
    }
    return CallRegs(0x0023B6D0, {{&X86Context::esi, list}}, {});
}

// whether a system (ecx) is finished: when stopping (flag 1 of +0x4c), once its emitters (+0x54, count word +0x5a)
// hold no particles (+0xc0); then (or when not stopping) once its time (+0x44) has reached every element's start
// (+8 of each 0x3c-byte element of its definition +0x48: +0x50, count word +0x56)
uint32_t FxSystem_IsFinished(uint32_t system) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    if (at<uint8_t>(system, 0x4C) & 1) {
        const uint32_t begin = at<uint32_t>(system, 0x54);
        const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
        ctx.edx = uint32_t(int32_t(at<int16_t>(system, 0x5A)));
        if (begin == end) return 1;
        uint32_t particles = 0;
        for (uint32_t p = begin; p != end; p += 4) {
            ctx.edx = at<uint32_t>(p, 0);
            if (ctx.edx != 0) particles = Wrap(particles + at<uint32_t>(ctx.edx, 0xC0));
        }
        if (particles == 0) return 1;
    }
    const uint32_t definition = at<uint32_t>(system, 0x48);
    ctx.edx = definition;
    const int32_t count = at<int16_t>(definition, 0x56);
    if (count <= 0) return 1;
    uint32_t element = at<uint32_t>(definition, 0x50) + 8;
    const float time = at<float>(system, 0x44);
    for (int32_t i = 0; i < count; i++, element += 0x3C) {
        ctx.edx = element;
        const float start = at<float>(element, 0);
        ctx.xmm[0].f[0] = start;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        if (start > time) return 0;
    }
    return 1;
}

// a shake/rumble record (esi) set up from seven stack arguments (`args` their address): its id (the first), the
// second negated, three more, the fifth plus the fade (xmm1) and that plus the sixth, the fade itself, and its name
// (the seventh, a script string passed by value: copied with 0x11d5e0, let go with 0x11d640); +0x2c says whether
// the name is not empty
uint32_t ShakeRumbleRecord_Init(uint32_t record, uint32_t args, float fade) {
    X86Context& ctx = *t_ctx;
    StackDepth push_edi(4);
    float x = 0.0f;
    x = x - at<float>(args, 4);
    at<float>(record, 0xC) = x;
    at<float>(record, 0x10) = at<float>(args, 8);
    at<float>(record, 0x14) = at<float>(args, 0xC);
    float y = at<float>(args, 0x10);
    at<float>(record, 0x18) = y;
    y = y + fade;
    at<float>(record, 0x1C) = y;
    y = y + at<float>(args, 0x14);
    at<uint32_t>(record, 0) = 0;
    at<uint32_t>(record, 4) = 0;
    at<uint32_t>(record, 8) = at<uint32_t>(args, 0);
    at<float>(record, 0x20) = y;
    at<float>(record, 0x24) = fade;
    const uint32_t name = args + 0x18;
    CallRegs(0x0011D5E0, {{&X86Context::eax, at<uint32_t>(args, 0)}, {&X86Context::ecx, record + 0x28},
                          {&X86Context::edi, record + 0x28}},
             {name});
    const uint32_t str = at<uint32_t>(record, 0x28);
    const bool has = str != 0 && str + 6 != 0 && at<uint8_t>(str, 6) != 0;
    at<uint8_t>(record, 0x2C) = has ? 1 : 0;
    CallRegs(0x0011D640, {{&X86Context::ecx, name}, {&X86Context::edi, str}}, {});
    ctx.xmm[0].f[0] = y;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    return record;
}

// a parameter choice's (eax) flags: bits 1, 2, 4, 8 and 0x10 for parameters 0xd, 0xe, 0x12, 0x16 and 0x20 whose
// value (0x24940) is there and not 0
uint32_t ParamChoice_GetFlags(uint32_t choice) {
    StackDepth pushes(12);  // ebx, esi, edi
    const uint16_t names[5] = {0xD, 0xE, 0x12, 0x16, 0x20};
    uint32_t flags = 0;
    for (uint32_t i = 0; i < 5; i++) {
        const uint32_t value = CallRegs(0x00024940, {{&X86Context::ebx, names[i]}, {&X86Context::esi, flags},
                                                     {&X86Context::edi, choice}},
                                        {});
        if (value != 0 && at<uint32_t>(value, 0) != 0) flags |= 1u << i;
    }
    return flags;
}

// a view (ecx) reset: three rows of 0x7c4c00, 0x7c4c10 and 0x7c4bf0 scaled by 0x7c4bd0, then 0 and 0x83eb20
uint32_t FxView_Reset(uint32_t view) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t local = ((entry - 4) & ~15u) - 0x10;
    const float scale = g(0x007C4BD0);
    const uint32_t rows[3] = {0x007C4C00, 0x007C4C10, 0x007C4BF0};
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) {
            float v = g(rows[r] + i * 4);
            v = v * scale;
            at<float>(view, r * 0x10 + i * 4) = v;
            if (r != 0) at<float>(local, i * 4) = v;
        }
    at<float>(view, 0x30) = 0.0f;
    const float one = g(0x0083EB20);
    at<float>(view, 0x34) = one;
    ctx.edx = at<uint32_t>(view, 0x2C);
    ctx.xmm[0].f[0] = one;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].f[i] = scale;
    return view + 0x20;
}

// an emitter added to a list (ecx): 0xd0 bytes from the particle pool's manager (0x909f64 +8, 0x9ba90), set up
// (0x97a10 with the four arguments), given the list's count as its index (+0xac) and pushed (0x9f570 on +4); when
// the set-up fails it is released (0x971a0) and its slot handed back; eax the emitter or 0
uint32_t FxEmitterList_Add(uint32_t list, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, list);
    kernel::W32(entry - 8, ctx.esi);
    kernel::W32(entry - 12, ctx.edi);
    StackDepth pushes(12);  // ecx, esi, edi
    const uint32_t emitter = CallRegs(0x0009BA90, {{&X86Context::ecx, title_global<uint32_t>(0x00909F64) + 8},
                                                   {&X86Context::edi, list}},
                                      {0xD0});
    kernel::W32(entry - 4, emitter);
    if (emitter == 0) return 0;
    const uint32_t r = CallRegs(0x00097A10, {{&X86Context::eax, a}, {&X86Context::ecx, emitter},
                                             {&X86Context::edx, b}, {&X86Context::esi, emitter},
                                             {&X86Context::edi, list}},
                                {a, b, c, d});
    if (r == 0) {
        CallRegs(0x000971A0, {{&X86Context::eax, 0}, {&X86Context::ecx, emitter}, {&X86Context::esi, emitter},
                              {&X86Context::edi, list}},
                 {0});
        CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909F64) + 8},
                              {&X86Context::esi, emitter}, {&X86Context::edi, list}},
                 {emitter});
        return 0;
    }
    at<uint16_t>(emitter, 0xAC) = at<uint16_t>(list, 0xA);
    CallRegs(0x0009F570, {{&X86Context::ecx, list + 4}, {&X86Context::edx, entry - 4},
                          {&X86Context::esi, emitter}, {&X86Context::edi, list}},
             {entry - 4});
    return emitter;
}

// the fading components of a list (edi: +0x808, count +0x804) updated (their table's +4 with the argument) and,
// once faded out (flag 1 of +0x2a and the fade +0x1c under 0x83eb4c), deleted (their table's +0, flags 1) and
// replaced by the last one; eax the count
uint32_t FX_UpdateFadingComponents(uint32_t list, uint32_t arg) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebp(4);
    uint32_t count = at<uint32_t>(list, 0x804);
    if (count == 0) return 0;
    StackDepth pushes(8);  // ebx, esi
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t slot = list + 0x808 + i * 4;
        uint32_t component = at<uint32_t>(slot, 0);
        if (at<uint8_t>(component, 0x2A) & 1) {
            const uint32_t table = at<uint32_t>(component, 0);
            CallRegs(at<uint32_t>(table, 4), {{&X86Context::eax, table}, {&X86Context::ecx, component},
                                              {&X86Context::edx, arg}, {&X86Context::ebx, 1}, {&X86Context::ebp, i},
                                              {&X86Context::esi, slot}, {&X86Context::edi, list}},
                     {arg});
            component = at<uint32_t>(slot, 0);
            ctx.ecx = component;
            if (at<uint8_t>(component, 0x2A) & 1) {
                const float limit = g(0x0083EB4C);
                ctx.xmm[0].f[0] = limit;
                ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
                if (limit > at<float>(component, 0x1C)) {
                    if (component != 0)
                        CallRegs(at<uint32_t>(at<uint32_t>(component, 0), 0),
                                 {{&X86Context::eax, at<uint32_t>(component, 0)}, {&X86Context::ecx, component},
                                  {&X86Context::ebx, 1}, {&X86Context::ebp, i}, {&X86Context::esi, slot},
                                  {&X86Context::edi, list}},
                                 {1});
                    const uint32_t n = at<uint32_t>(list, 0x804);
                    ctx.ecx = n;
                    ctx.edx = at<uint32_t>(list + n * 4, 0x804);
                    at<uint32_t>(slot, 0) = ctx.edx;
                    if (at<uint32_t>(list, 0x804) != 0) at<uint32_t>(list, 0x804) -= 1;
                    i--;
                }
            }
        }
        count = at<uint32_t>(list, 0x804);
    }
    return count;
}

// a sound component's (ecx) parent set (+0x14): when its sound (handle +0x64) is live, the sound's parent (+0x28)
// set too and its voice (+0) moved to the parent's position (+0x30, 0xc4690)
uint32_t FxSoundComponent_SetParent(uint32_t component, uint32_t parent) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 0x10, ctx.esi);
    StackDepth frame(0x10);
    at<uint32_t>(component, 0x14) = parent;
    const uint32_t handle = at<uint32_t>(component, 0x64);
    const uint32_t slot = handle & 0xFFF;
    ctx.ecx = handle;
    if (int32_t(slot) >= 0x200) return slot;
    kernel::W32(entry - 0x14, ctx.edi);
    StackDepth push_edi(4);
    ctx.edx = handle >> 12;
    if (handle >> 12 != title_global<uint32_t>(0x00962864 + slot * 8)) return slot;
    if (title_global<uint32_t>(0x00962860 + slot * 8) == 0) return 0;
    uint32_t sound = 0;
    if (handle >> 12 == title_global<uint32_t>(0x00962864 + slot * 8)) sound = title_global<uint32_t>(0x00962860 + slot * 8);
    ctx.ecx = handle >> 12;
    at<uint32_t>(sound, 0x28) = parent;
    const uint32_t voice = at<uint32_t>(sound, 0);
    ctx.edx = voice;
    if (voice == 0xFFFFFFFF) return slot;
    const uint32_t position = entry - 0xC;
    at<uint32_t>(position, 0) = at<uint32_t>(parent, 0x30);
    at<uint32_t>(position, 4) = at<uint32_t>(parent, 0x34);
    at<uint32_t>(position, 8) = at<uint32_t>(parent, 0x38);
    ctx.xmm[0].u[0] = at<uint32_t>(parent, 0x38);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    return CallRegs(0x000C4690, {{&X86Context::eax, position}, {&X86Context::esi, parent}}, {voice, position});
}

// every effect in a list with the id (+0x4c) has each of its components called through their table (+0x14 with
// one argument, or +8 with two); the two locals keep the index and the place in the list; eax the list
uint32_t FX_CallComponentsById(uint32_t list, uint32_t id, uint32_t slot, uint32_t a, uint32_t b, bool two) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, 0);  // the index
    StackDepth locals(8);
    if (at<uint32_t>(list, 0) == 0) return list;
    kernel::W32(entry - 0xC, ctx.ebx);
    kernel::W32(entry - 0x10, ctx.ebp);
    kernel::W32(entry - 0x14, ctx.esi);
    kernel::W32(entry - 0x18, ctx.edi);
    StackDepth pushes(16);
    uint32_t i = 0, p = list + 4;
    kernel::W32(entry - 8, p);
    do {
        const uint32_t effect = at<uint32_t>(p, 0);
        if (at<uint32_t>(effect, 0x4C) == id) {
            for (uint32_t j = 0; j < at<uint32_t>(effect, 0); j++) {
                const uint32_t component = at<uint32_t>(effect, 4 + j * 4);
                const uint32_t table = at<uint32_t>(component, 0);
                if (two)
                    CallRegs(at<uint32_t>(table, slot), {{&X86Context::eax, a}, {&X86Context::ecx, component},
                                                         {&X86Context::edx, table}, {&X86Context::ebx, effect},
                                                         {&X86Context::ebp, b}, {&X86Context::esi, j},
                                                         {&X86Context::edi, effect + 4 + j * 4}},
                             {a, b});
                else
                    CallRegs(at<uint32_t>(table, slot), {{&X86Context::ecx, component}, {&X86Context::edx, table},
                                                         {&X86Context::ebx, effect}, {&X86Context::ebp, a},
                                                         {&X86Context::esi, j}, {&X86Context::edi, effect + 4 + j * 4}},
                             {a});
            }
        }
        i++;
        p += 4;
        kernel::W32(entry - 4, i);
        kernel::W32(entry - 8, p);
        ctx.ecx = i;
        ctx.edx = at<uint32_t>(list, 0);
    } while (i < at<uint32_t>(list, 0));
    return list;
}

// the size of a box (ecx: min +0, max +0x10): half the length of max minus min (rsqrt as 1 / sqrt, refined once by
// 0x7c4df0 and 0x7c4e00; the squared length itself when it equals 0x7c4e10), returned on the x87 stack
void FxBox_Radius(uint32_t box) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    X86Xmm sq, r, x2;
    for (uint32_t i = 0; i < 4; i++) {
        float d = at<float>(box, 0x10 + i * 4);
        d = d - at<float>(box, i * 4);
        d = d * d;
        sq.f[i] = d;
    }
    for (uint32_t i = 0; i < 4; i++) x2.f[i] = sq.f[1];
    float len = sq.f[0];
    len = len + sq.f[1];
    len = len + sq.f[2];
    sq.f[0] = len;
    for (uint32_t i = 0; i < 4; i++) at<float>(frame - 0x20, i * 4) = sq.f[i];
    if (len == g(0x007C4E10) || len != len) {
        r = sq;
        ctx.eax = sq.u[3];
        ctx.ecx = sq.u[1];
        ctx.edx = sq.u[2];
    } else {
        float y = std::sqrt(len);
        y = 1.0f / y;
        float x0 = len * y;
        float x3 = x0 * y;
        float x1 = g(0x007C4DF0);
        x1 = x1 - x3;
        x1 = x1 * x0;
        for (uint32_t i = 1; i < 4; i++) r.u[i] = title_global<uint32_t>(0x007C4DF0 + i * 4);
        float v = x1 * g(0x007C4E00);
        r.f[0] = v;
        for (uint32_t i = 0; i < 4; i++) x2.u[i] = title_global<uint32_t>(0x007C4E00 + i * 4);
    }
    const float half = g(0x0083EB24);
    for (uint32_t i = 0; i < 4; i++) {
        float v = r.f[i];
        v = v * half;
        r.f[i] = v;
        at<float>(frame - 0x10, i * 4) = v;
        ctx.xmm[1].f[i] = half;
    }
    ctx.xmm[0] = r;
    ctx.xmm[2] = x2;
    x87_push(ctx, double(r.f[0]));
}

// a vector drag action (ecx: its rate +4 → +8): the three floats at byte `offset_at` of each particle from `begin`
// to `end` (the stride the data's +0x88) scaled by the same cubic as the angular drag, four lanes at once through a
// local with three kept
void VectorDrag(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time, uint32_t offset_at) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(frame - 0x1C, ctx.esi);
    kernel::W32(frame - 0x20, ctx.edi);
    float x = at<float>(at<uint32_t>(action, 4), 8);
    x = x * time;
    const uint32_t offset = at<uint8_t>(data, offset_at);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const float one = g(0x0083EB20);
    float m = 0.0f;
    m = m - x;
    float f = m * g(0x007C90B8);
    f = f + g(0x0083EB24);
    f = f * m;
    const uint32_t stop = offset + end;
    uint32_t p = begin + offset;
    f = f + one;
    f = f * m;
    f = f + one;
    ctx.edx = stride;
    ctx.ecx = stop;
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = f;
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
    ctx.xmm[1].f[0] = m;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = one;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    if (p != stop) {
        ctx.xmm[1].u[0] = at<uint32_t>(frame - 4, 0);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = f;
        for (; p != stop; p += stride) {
            for (uint32_t i = 0; i < 4; i++) {
                float v = at<float>(p, i * 4);
                v = v * f;
                x0.f[i] = v;
                at<float>(frame - 0x10, i * 4) = v;
            }
            for (uint32_t i = 0; i < 3; i++) at<float>(p, i * 4) = x0.f[i];
        }
    }
    ctx.eax = p;
}

// a component's (edx) position into `out` (eax, 16 bytes): its parent's (+0x14) origin (+0x30), else its entity's
// (handle +0xc in the entity table 0x97a968) origin (+0x140) with x again in the fourth lane
uint32_t FxComponent_GetPosition(uint32_t component, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(frame - 0x1C, ctx.esi);
    kernel::W32(frame - 0x20, ctx.edi);
    const uint32_t parent = at<uint32_t>(component, 0x14);
    if (parent != 0) {
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(parent, 0x30 + i);
        ctx.ecx = at<uint32_t>(parent, 0x3C);
        ctx.edx = out;
        return out;
    }
    const uint32_t handle = at<uint32_t>(component, 0xC);
    const uint32_t slot = handle & 0xFFF;
    ctx.ecx = slot;
    ctx.edx = handle;
    uint32_t entity = 0;
    if (int32_t(slot) < 0x540) {
        ctx.edx = handle >> 12;
        if (handle >> 12 == title_global<uint32_t>(0x0097A96C + slot * 8))
            entity = title_global<uint32_t>(0x0097A968 + slot * 8);
    }
    const uint32_t x = at<uint32_t>(entity, 0x140), y = at<uint32_t>(entity, 0x144), z = at<uint32_t>(entity, 0x148);
    const uint32_t v[4] = {x, y, z, x};
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(frame - 0x10, i * 4) = v[i];
        ctx.xmm[0].u[i] = v[i];
        at<uint32_t>(out, i * 4) = v[i];
    }
    ctx.xmm[1].u[0] = y;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].u[0] = z;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    return out;
}

// a system's (ecx) sort key (+0x50): the nearest of its emitters' depths (+0xb8, from 0x7c5004) truncated and held
// to 0..0xffffff in the low bits, its definition's priority (+0x68, made positive) in the top seven, and bit 24 set
// unless the system has flag 2 of +0x4e
uint32_t FxSystem_UpdateSortKey(uint32_t system) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    const uint32_t begin = at<uint32_t>(system, 0x54);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
    float nearest = g(0x007C5004);
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t emitter = at<uint32_t>(p, 0);
        if (emitter == 0) continue;
        const float depth = at<float>(emitter, 0xB8);
        ctx.xmm[0].f[0] = depth;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        if (nearest > depth) nearest = depth;
    }
    ctx.xmm[1].f[0] = nearest;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    int32_t v = sse_cvtt(nearest);
    if (v < 0) v = 0;
    else if (v >= 0xFFFFFF) v = 0xFFFFFF;
    const uint32_t key = (at<uint32_t>(system, 0x50) & 0xFF000000u) | (uint32_t(v) & 0xFFFFFF);
    at<uint32_t>(system, 0x50) = key;
    const int32_t priority = int32_t(at<uint32_t>(at<uint32_t>(system, 0x48), 0x68));
    const uint32_t sign = uint32_t(priority >> 31);
    const uint32_t magnitude = Wrap((uint32_t(priority) ^ sign) - sign);
    const uint32_t flag = ~(uint32_t(int32_t(at<int16_t>(system, 0x4E))) << 23) & 0x1000000u;
    const uint32_t r = (((magnitude << 25) | (key & 0xFFFFFF)) & 0xFEFFFFFFu) | flag;
    at<uint32_t>(system, 0x50) = r;
    ctx.edx = flag;
    return r;
}

// every system in a list (ecx: count +0x1e4, from +4) updated (0x94c60 with the time) with its memory tag (+0x64)
// set and the effects' random numbers reset around it; one that is done is destroyed (0x94ad0), handed back to the
// pool's manager and replaced by the last; eax the count
uint32_t FxSystemList_Update(uint32_t list, uint32_t time) {
    StackDepth pushes(8);  // ebx, esi
    uint32_t count = at<uint32_t>(list, 0x1E4);
    if (int32_t(count) <= 0) return count;
    StackDepth more(8);  // ebp, edi
    for (int32_t i = 0; i < int32_t(count); i++) {
        const uint32_t slot = list + 4 + uint32_t(i) * 4;
        const uint32_t system = at<uint32_t>(slot, 0);
        title_global<uint32_t>(0x008BB764) = at<uint32_t>(system, 0x64);
        title_global<uint32_t>(0x00909948) = 1;
        CallRegs(0x0009B9C0, {{&X86Context::ebx, uint32_t(i)}, {&X86Context::esi, list}, {&X86Context::ebp, slot},
                              {&X86Context::edi, system}},
                 {});
        const uint32_t alive = CallRegs(0x00094C60, {{&X86Context::ecx, system}, {&X86Context::ebx, uint32_t(i)},
                                                     {&X86Context::esi, list}, {&X86Context::ebp, slot},
                                                     {&X86Context::edi, system}},
                                        {time});
        if (alive == 0) {
            CallRegs(0x00094AD0, {{&X86Context::ecx, system}, {&X86Context::ebx, uint32_t(i)},
                                  {&X86Context::esi, list}, {&X86Context::ebp, slot}, {&X86Context::edi, system}},
                     {});
            CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909994) + 8},
                                  {&X86Context::ebx, uint32_t(i)}, {&X86Context::esi, list},
                                  {&X86Context::ebp, slot}, {&X86Context::edi, system}},
                     {system});
            const uint32_t n = at<uint32_t>(list, 0x1E4) - 1;
            at<uint32_t>(list, 0x1E4) = n;
            if (uint32_t(i) != n) at<uint32_t>(slot, 0) = at<uint32_t>(list + n * 4, 4);
            i--;
        }
        CallRegs(0x0009BEC0, {{&X86Context::ebx, uint32_t(i)}, {&X86Context::esi, list},
                              {&X86Context::ebp, list + 4 + uint32_t(i) * 4}, {&X86Context::edi, system}},
                 {});
        title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
        title_global<uint32_t>(0x00909948) = 0;
        count = at<uint32_t>(list, 0x1E4);
    }
    return count;
}

// lahf after ucomiss a, b: SF 0, ZF, AF 0, PF, bit 1, CF
uint32_t LahfCompare(uint32_t eax, float a, float b) {
    const bool unordered = a != a || b != b;
    const uint32_t zf = unordered || a == b, pf = unordered, cf = unordered || a < b;
    return (eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
}

// a slot from a memory pool (ecx): the head of its free list (+0x20; a log line through 0x9d000 and 0 when there
// is none) taken, marked in use with the owner's low 24 bits, the use counts (+4, peak +8) and the owner range
// (+0xc, +0x10) updated; eax its address (base +0x18 plus index times the size +0x14)
uint32_t apsMemoryPool_Alloc(uint32_t pool, uint32_t owner) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    const int32_t index = at<int16_t>(pool, 0x20);
    if (index == -1) {
        CallRegs(0x0009D000, {{&X86Context::eax, at<uint32_t>(pool, 0)}, {&X86Context::ecx, at<uint32_t>(pool, 0x14)},
                              {&X86Context::edx, title_global<uint32_t>(0x00909908)}, {&X86Context::esi, 0xFFFFFFFF}},
                 {title_global<uint32_t>(0x00909908), 1, 0x007C5F90, at<uint32_t>(pool, 0x14), at<uint32_t>(pool, 0)});
        return 0;
    }
    const uint32_t slot = at<uint32_t>(pool, 0x1C) + uint32_t(index) * 8;
    at<uint16_t>(pool, 0x20) = at<uint16_t>(slot, 2);
    const uint32_t old = at<uint32_t>(slot, 4);
    at<uint32_t>(slot, 4) = old ^ ((old ^ owner) & 0xFFFFFF);
    at<uint16_t>(slot, 2) = 0xFFFF;
    at<uint8_t>(slot, 7) = 1;
    const uint32_t used = at<uint32_t>(pool, 4) + 1;
    at<uint32_t>(pool, 4) = used;
    if (int32_t(used) > int32_t(at<uint32_t>(pool, 8))) at<uint32_t>(pool, 8) = used;
    if (int32_t(owner) < int32_t(at<uint32_t>(pool, 0xC))) at<uint32_t>(pool, 0xC) = owner;
    if (int32_t(at<uint32_t>(pool, 0x10)) < int32_t(owner)) at<uint32_t>(pool, 0x10) = owner;
    ctx.edx = at<uint32_t>(pool, 0x18);
    return Wrap(at<uint32_t>(pool, 0x14) * uint32_t(index) + at<uint32_t>(pool, 0x18));
}

// a pointer array (ecx: data +0, capacity word +4, count word +6) made to hold `capacity`: resized in place
// (0x95880), else a new block (0x95830) with the pointers copied and the old one freed (0x957d0); 0 when out of
// memory, else 1
uint32_t apsPtrArray_Reserve(uint32_t array, uint32_t capacity) {
    StackDepth pushes(8);  // ebp, esi
    if (int32_t(capacity) <= int32_t(at<int16_t>(array, 4))) return 1;
    StackDepth push_edi(4);
    const uint32_t count = uint32_t(int32_t(at<int16_t>(array, 6)));
    if (CallRegs(0x00095880, {{&X86Context::ecx, array}, {&X86Context::ebp, capacity}, {&X86Context::esi, array},
                              {&X86Context::edi, count}},
                 {capacity, count}) != 0) {
        at<uint16_t>(array, 4) = uint16_t(capacity);
        return 1;
    }
    StackDepth push_ebx(4);
    const uint32_t block = CallRegs(0x00095830, {{&X86Context::ecx, array}, {&X86Context::ebp, capacity},
                                                 {&X86Context::esi, array}, {&X86Context::edi, count}},
                                    {capacity, count});
    if (block == 0) return 0;
    for (int32_t i = 0; i < int32_t(count); i++) at<uint32_t>(block, uint32_t(i) * 4) = at<uint32_t>(at<uint32_t>(array, 0), uint32_t(i) * 4);
    CallRegs(0x000957D0, {{&X86Context::ecx, array}, {&X86Context::ebx, block}, {&X86Context::ebp, capacity},
                          {&X86Context::esi, array}, {&X86Context::edi, count}},
             {});
    at<uint32_t>(array, 0) = block;
    at<uint16_t>(array, 4) = uint16_t(capacity);
    at<uint16_t>(array, 6) = uint16_t(count);
    return 1;
}

// a random number (0x1efcc0) reduced, keeping its sign, modulo 0x4000
int32_t RandMod4000(uint32_t edi, uint32_t esi) {
    uint32_t v = CallRegs(0x001EFCC0, {{&X86Context::edi, edi}, {&X86Context::esi, esi}}, {}) & 0x80003FFFu;
    if (int32_t(v) < 0) v = ((v - 1) | 0xFFFFC000u) + 1;
    return int32_t(v);
}

// an alpha fade action (ecx: its params +4 → +8 the alpha, +0xc the fade-out point): each particle's alpha (byte
// +0x90) from its age (byte +0x95) and life (byte +0x96): full until the age passes life times the fade-out point,
// then falling to 0 at the end of its life
void apsActionAlphaFade_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t params = at<uint32_t>(action, 4);
    const float alpha = at<float>(params, 8), point = at<float>(params, 0xC);
    const float one = g(0x0083EB20);
    kernel::W32(entry - 4, Bits(alpha));
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.ebp);
    kernel::W32(entry - 16, ctx.esi);
    kernel::W32(entry - 20, ctx.edi);
    const uint32_t o95 = at<uint8_t>(data, 0x95), o96 = at<uint8_t>(data, 0x96), o90 = at<uint8_t>(data, 0x90);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    float span = one;
    span = span - point;
    float scale = alpha;
    scale = scale / span;
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = span;
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
    ctx.xmm[3].f[0] = scale;
    ctx.xmm[4].f[0] = point;
    ctx.xmm[5].f[0] = one;
    ctx.eax = stride;
    ctx.edx = begin;
    if (begin == end) return;
    uint32_t c = o96 + begin;
    const uint32_t life = o95 - o96, out = o90 - o96;  // (life: the age, relative to the life)
    uint32_t p = begin;
    for (;;) {
        const float lifetime = at<float>(c, 0);
        float age = at<float>(life + c, 0);
        float t = lifetime * point;
        float v = 0.0f;
        if (t > age) {
            v = std::bit_cast<float>(kernel::R32(entry - 4));
        } else if (lifetime > age) {
            age = age / lifetime;
            v = one;
            v = v - age;
            v = v * scale;
        }
        x0.f[0] = v;
        at<float>(out + c, 0) = v;
        p += stride;
        c += stride;
        if (p == end) break;
    }
    ctx.edx = p;
    ctx.ecx = c;
}

// an alpha fade-in-out action (ecx: its params +4 → +8 the fade-in point, +0xc the alpha, +0x10 the fade-out
// point): each particle's alpha (byte +0x90) from the fraction of its life (byte +0x96) its age (byte +0x95) is:
// rising to the alpha by the fade-in point, the alpha until the fade-out point, then falling to 0
void apsActionAlphaFadeInOut_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t params = at<uint32_t>(action, 4);
    const float alpha = at<float>(params, 0xC), in = at<float>(params, 8), out_point = at<float>(params, 0x10);
    float span = g(0x0083EB20);
    const uint32_t o95 = at<uint8_t>(data, 0x95), o96 = at<uint8_t>(data, 0x96), o90 = at<uint8_t>(data, 0x90);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    span = span - out_point;
    float rise = alpha;
    float fall = alpha;
    rise = rise / in;
    fall = fall / span;
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = span;
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
    ctx.eax = stride;
    ctx.edx = begin;
    if (begin == end) return;
    const uint32_t age_at = o95 - o96, out = o90 - o96;
    uint32_t c = o96 + begin, p = begin;
    for (;;) {
        const float age = at<float>(age_at + c, 0);
        const float life = at<float>(c, 0);
        float f = age;
        f = f / life;
        float v;
        if (in > f) {
            f = f * rise;
            v = f;
        } else if (out_point > f) {
            v = alpha;
        } else if (life > age) {
            v = g(0x0083EB20);
            v = v - f;
            v = v * fall;
        } else {
            v = 0.0f;
        }
        x0.f[0] = f;
        at<float>(out + c, 0) = v;
        ctx.xmm[1].f[0] = v;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
        p += stride;
        c += stride;
        if (p == end) break;
    }
    ctx.edx = p;
    ctx.ecx = c;
}

// a move action: each particle from `begin` while below `end` (the stride the data's +0x88) moved by its velocity
// (byte +0x97) times the time, four lanes at once through a local with the fourth kept, and its angle (byte +0x92)
// turned by its spin (byte +0x99) times the time
void apsActionMove_Apply(uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u;
    kernel::W32(A - 0x28, ctx.ebx);
    kernel::W32(A - 0x2C, ctx.esi);
    kernel::W32(A - 0x30, ctx.edi);
    const uint32_t velocity = at<uint8_t>(data, 0x97), angle = at<uint8_t>(data, 0x92);
    const uint32_t stride = at<uint32_t>(data, 0x88), spin = at<uint8_t>(data, 0x99);
    kernel::W32(A - 0x18, velocity);
    kernel::W32(A - 0x14, spin);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = time;
    ctx.xmm[3].f[0] = time;
    ctx.xmm[3].u[1] = ctx.xmm[3].u[2] = ctx.xmm[3].u[3] = 0;
    ctx.edx = angle;
    if (begin >= end) {
        ctx.eax = begin;
        ctx.ecx = end;
        return;
    }
    uint32_t p = begin;
    X86Xmm& x0 = ctx.xmm[0];
    do {
        X86Xmm old, step;
        for (uint32_t i = 0; i < 4; i++) {
            old.u[i] = at<uint32_t>(p, i * 4);
            kernel::W32(A - 0x10 + i * 4, old.u[i]);
        }
        for (uint32_t i = 0; i < 4; i++) {
            float v = at<float>(velocity + p, i * 4);
            v = v * time;
            step.f[i] = v;
        }
        for (uint32_t i = 0; i < 4; i++) {
            float v = old.f[i];
            v = v + step.f[i];
            x0.f[i] = v;
        }
        const uint32_t w = at<uint32_t>(p, 0xC);
        for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = x0.f[i];
        at<uint32_t>(p, 0xC) = w;
        for (uint32_t i = 0; i < 4; i++) at<float>(A - 0x10, i * 4) = x0.f[i];
        float a = at<float>(spin + p, 0);
        a = a * time;
        a = a + at<float>(angle + p, 0);
        at<float>(angle + p, 0) = a;
        x0.f[0] = a;
        x0.u[1] = x0.u[2] = x0.u[3] = 0;
        ctx.xmm[1].u[0] = w;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
        p += stride;
    } while (p < end);
    ctx.eax = p + 0xC;
    ctx.ecx = p;
}

// a life action: each particle from `begin` to `end` (the stride the data's +0x88) whose age (byte +0x95) is past
// its life (byte +0x96) is killed (0x971d0), after spawning its death effects (0x9c9e0 on the spawner 0x909f10,
// with its spawn data, byte +0x91 when the data has flag 0x20 of +0x84) when the spawner has any (+8). The stride
// is kept in the data argument's own stack slot, and the life's offset in the first argument's.
uint32_t apsActionLife_Apply(uint32_t begin, uint32_t end, uint32_t data) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const uint32_t o95 = at<uint8_t>(data, 0x95), o96 = at<uint8_t>(data, 0x96);
    kernel::W32(entry + 0xC, stride);
    const uint32_t spawn = (at<uint8_t>(data, 0x84) & 0x20) ? at<uint8_t>(data, 0x91) : 0;
    const bool spawner = at<uint32_t>(title_global<uint32_t>(0x00909F10), 8) != 0;
    ctx.ecx = stride;
    ctx.edx = o95;
    if (begin == end) return o96;
    const uint32_t age_at = o95 - o96;
    if (spawner) kernel::W32(entry + 4, age_at);
    uint32_t c = o96 + begin;
    for (uint32_t p = begin; p != end; p += stride, c += stride) {
        const float age = at<float>(age_at + c, 0);
        ctx.xmm[0].f[0] = age;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        if (!(age > at<float>(c, 0))) continue;
        if (spawner)
            CallRegs(0x0009C9E0, {{&X86Context::eax, c + spawn - o96}, {&X86Context::ecx, title_global<uint32_t>(0x00909F10)},
                                  {&X86Context::edx, age_at}, {&X86Context::ebx, data},
                                  {&X86Context::ebp, spawn - o96}, {&X86Context::esi, p}, {&X86Context::edi, c}},
                     {c + spawn - o96, p});
        CallRegs(0x000971D0, {{&X86Context::ecx, data}, {&X86Context::ebx, data}, {&X86Context::ebp, age_at},
                              {&X86Context::esi, p}, {&X86Context::edi, c}},
                 {p});
    }
    return end;
}

// a random fade-in-out action (ecx: its params +4 → +8 the fade-in point, +0xc the fade-out point): like the
// alpha fade-in-out, with each particle's own alpha (byte +0x98)
void apsActionRandomFadeInOut_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t params = at<uint32_t>(action, 4);
    const float in = at<float>(params, 8), out_point = at<float>(params, 0xC);
    const float one = g(0x0083EB20);
    kernel::W32(entry - 8, Bits(in));
    kernel::W32(entry - 4, Bits(out_point));
    kernel::W32(entry - 0xC, ctx.ebx);
    kernel::W32(entry - 0x10, ctx.ebp);
    kernel::W32(entry - 0x14, ctx.esi);
    kernel::W32(entry - 0x18, ctx.edi);
    const uint32_t o96 = at<uint8_t>(data, 0x96), o95 = at<uint8_t>(data, 0x95), o98 = at<uint8_t>(data, 0x98);
    const uint32_t o90 = at<uint8_t>(data, 0x90), stride = at<uint32_t>(data, 0x88);
    float span = one;
    span = span - out_point;
    float rise = one;
    rise = rise / in;
    float fall = one;
    fall = fall / span;
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = out_point;
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
    ctx.eax = stride;
    ctx.ecx = end;
    if (begin == end) return;
    uint32_t c = o96 + begin;
    for (uint32_t p = begin; p != end; p += stride, c += stride) {
        const float age = at<float>(o95 - o96 + c, 0);
        const float life = at<float>(c, 0);
        const float alpha = at<float>(o98 - o96 + c, 0);
        float f = age;
        f = f / life;
        float v;
        if (std::bit_cast<float>(kernel::R32(entry - 8)) > f) {
            f = f * alpha;
            f = f * rise;
            v = f;
        } else if (std::bit_cast<float>(kernel::R32(entry - 4)) > f) {
            v = alpha;
        } else if (life > age) {
            v = one;
            v = v - f;
            v = v * alpha;
            v = v * fall;
        } else {
            v = 0.0f;
        }
        x0.f[0] = f;
        at<float>(o90 - o96 + c, 0) = v;
        ctx.ecx = c + stride;
    }
    ctx.edx = end;
}

// every effect on an entity let go: its effect handles (0x988ce8 whose +0x18 is the entity) released (0x29560),
// put back on the free list and cleared, and its global systems (0x9099ac, count 0x909b8c, +0x64 the entity) freed
// (0x95210) with the random numbers reset around it and replaced by the last; eax the system count
uint32_t FX_KillEffectsOnEntity(uint32_t entity) {
    StackDepth pushes(8);  // esi, edi
    for (int32_t i = 0; i < int32_t(title_global<uint32_t>(0x00988CF0)); i++) {
        const uint32_t handle = at<uint32_t>(title_global<uint32_t>(0x00988CE8), uint32_t(i) * 4);
        if (handle == 0 || at<uint32_t>(handle, 0x18) != entity) continue;
        CallRegs(0x00029560, {{&X86Context::ecx, handle}, {&X86Context::esi, handle}, {&X86Context::edi, uint32_t(i)}},
                 {});
        at<uint16_t>(handle, 0) = uint16_t(title_global<uint32_t>(0x00988810));
        const int32_t n = int32_t(title_global<uint32_t>(0x00988810));
        if (n < 0xF0) {
            title_global<uint32_t>(0x00988814 + uint32_t(n) * 4) = at<uint32_t>(handle, 0);
            title_global<uint32_t>(0x00988810) += 1;
        }
        at<uint32_t>(title_global<uint32_t>(0x00988CE8), uint32_t(i) * 4) = 0;
    }
    uint32_t count = title_global<uint32_t>(0x00909B8C);
    for (int32_t i = 0; i < int32_t(count); i++) {
        const uint32_t system = title_global<uint32_t>(0x009099AC + uint32_t(i) * 4);
        if (at<uint32_t>(system, 0x64) != entity) continue;
        title_global<uint32_t>(0x008BB764) = entity;
        title_global<uint32_t>(0x00909948) = 1;
        CallRegs(0x0009B9C0, {{&X86Context::ecx, entity}, {&X86Context::esi, uint32_t(i)}, {&X86Context::edi, system}}, {});
        CallRegs(0x00095210, {{&X86Context::esi, uint32_t(i)}, {&X86Context::edi, system}}, {system, 1});
        CallRegs(0x0009BEC0, {{&X86Context::esi, uint32_t(i)}, {&X86Context::edi, system}}, {});
        const uint32_t n = title_global<uint32_t>(0x00909B8C) - 1;
        title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
        title_global<uint32_t>(0x00909948) = 0;
        title_global<uint32_t>(0x00909B8C) = n;
        count = n;
        if (uint32_t(i) != n) {
            title_global<uint32_t>(0x009099AC + uint32_t(i) * 4) = title_global<uint32_t>(0x009099AC + n * 4);
            count = title_global<uint32_t>(0x00909B8C);
        }
        i--;
    }
    return count;
}

// an emitter (ecx) drawn: 3 when it has no definition (+0), 2 when it has no particles (+0xc0) or is hidden (flag
// 1 of +0xae clear or flag 4 set); else its bounding sphere (0x95e20 on its bounds +0x60, into a 16-byte aligned
// local) and its definition's draw (its table's +4) with its block (+0xbc), count, render data (+0x84), the sphere,
// its matrix (+0x10, when flag 2) and the view. The matrix and the view are pushed once for both calls: the
// sphere call takes only its first argument off.
uint32_t FxEmitter_Draw(uint32_t emitter, uint32_t view) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u;
    kernel::W32(A - 0x28, ctx.ebx);
    kernel::W32(A - 0x2C, ctx.esi);
    kernel::W32(A - 0x30, ctx.edi);
    const uint32_t definition = at<uint32_t>(emitter, 0);
    kernel::W32(A - 0x14, definition);
    ctx.ecx = definition;
    if (definition == 0) return 3;
    const uint32_t count = at<uint32_t>(emitter, 0xC0);
    kernel::W32(A - 0x18, count);
    if (count == 0) return 2;
    const uint16_t flags = at<uint16_t>(emitter, 0xAE);
    if (!(flags & 1)) return 2;
    ctx.edx = (ctx.edx & ~0xFFu) | ((flags & 0xFF) >> 2);
    if ((flags >> 2) & 1) return 2;
    const uint32_t matrix = (flags & 2) ? emitter + 0x10 : 0;
    const uint32_t table = at<uint32_t>(definition, 0);
    const uint32_t block = at<uint32_t>(emitter, 0xBC);
    kernel::W32(A - 0x34, view);
    kernel::W32(A - 0x38, matrix);
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x38;
    const uint32_t sphere = CallRegs(0x00095E20, {{&X86Context::eax, matrix}, {&X86Context::ecx, emitter + 0x60},
                                                  {&X86Context::edx, A - 0x10}, {&X86Context::ebx, table},
                                                  {&X86Context::esi, emitter}, {&X86Context::edi, block}},
                                     {A - 0x10});
    const uint32_t r = CallRegs(at<uint32_t>(table, 4), {{&X86Context::eax, count}, {&X86Context::ecx, definition},
                                                         {&X86Context::ebx, table}, {&X86Context::esi, emitter + 0x84},
                                                         {&X86Context::edi, block}},
                                {block, count, emitter + 0x84, sphere});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return r;
}

// an op (ecx) added to the draw list: when its sphere (the fourth argument, copied to a 16-byte aligned local) is in
// view (0x29200 with its radius), a node (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `node_table`,
// +0x7c 0, +0x80 the op) set up (0x9ef90, its depth on the x87 stack) and added to the scene (0x9e490); 1, 0 when out
// of view, 2 when the buffer gives no node
uint32_t FxOp_AddToList(uint32_t op, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t sphere, uint32_t a4, uint32_t a5,
                        uint32_t node_table) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    kernel::W32(A - 0x18, ctx.ebx);
    kernel::W32(A - 0x1C, ctx.esi);
    kernel::W32(A - 0x20, ctx.edi);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L + i, at<uint32_t>(sphere, i));
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x20;
    const uint32_t radius = at<uint32_t>(sphere, 0xC);
    const uint32_t seen = CallRegs(0x00029200, {{&X86Context::eax, radius}, {&X86Context::ecx, L},
                                                {&X86Context::edx, radius}, {&X86Context::ebx, sphere},
                                                {&X86Context::edi, op}},
                                   {L, radius});
    auto leave = [&](uint32_t r) {
        ctx.esp = entry;
        ctx.ebp = saved_ebp;
        return r;
    };
    if ((seen & 0xFF) == 0) return leave(0);
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    ctx.edx = node + 0x90;
    title_global<uint32_t>(0x009025A8) = node + 0x90;
    if (node == 0) return leave(2);
    at<uint32_t>(node, 0x7C) = 0;
    at<uint32_t>(node, 0) = node_table;
    at<uint32_t>(node, 0x80) = op;
    const uint32_t r = CallRegs(0x0009EF90, {{&X86Context::eax, a1}, {&X86Context::ecx, op}, {&X86Context::edx, a2},
                                             {&X86Context::ebx, sphere}, {&X86Context::esi, node},
                                             {&X86Context::edi, op}},
                                {node, a0, a1, a2, sphere, a4, a5});
    const uint32_t depth = std::bit_cast<uint32_t>(float(X87_ST(0)));
    x87_pop(ctx);
    kernel::W32(A - 0x14, depth);
    CallRegs(0x0009E490, {{&X86Context::eax, r}, {&X86Context::ecx, op}, {&X86Context::edx, depth},
                          {&X86Context::ebx, sphere}, {&X86Context::esi, node}, {&X86Context::edi, op}},
             {node, depth});
    return leave(1);
}

// four-lane SSE steps, one float operation per lane and statement
static X86Xmm PsLoad(uint32_t address) {
    X86Xmm r;
    for (uint32_t i = 0; i < 4; i++) r.u[i] = kernel::R32(address + i * 4);
    return r;
}
static X86Xmm PsSplat(const X86Xmm& a, uint32_t lane) {
    X86Xmm r;
    for (uint32_t i = 0; i < 4; i++) r.u[i] = a.u[lane];
    return r;
}
static X86Xmm PsAdd(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) {
        float v = a.f[i];
        v = v + b.f[i];
        a.f[i] = v;
    }
    return a;
}
static X86Xmm PsSub(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) {
        float v = a.f[i];
        v = v - b.f[i];
        a.f[i] = v;
    }
    return a;
}
static X86Xmm PsMul(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) {
        float v = a.f[i];
        v = v * b.f[i];
        a.f[i] = v;
    }
    return a;
}
static X86Xmm PsAndn(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] = ~a.u[i] & b.u[i];
    return a;
}
static X86Xmm PsXor(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] ^= b.u[i];
    return a;
}
static X86Xmm SsScalar(uint32_t bits) {
    X86Xmm r;
    r.u[0] = bits;
    r.u[1] = r.u[2] = r.u[3] = 0;
    return r;
}

// the queued effect spawns (eax: their count +0x910, 0x210 bytes each from +0x920) each spawned (0x2a5810, the queue in edi) and the
// queue emptied. eax: the count as last read
uint32_t FX_FlushSpawnQueue(uint32_t q) {
    StackDepth pushes(8);  // esi, edi
    uint32_t n = at<uint32_t>(q, 0x910);
    if (n != 0) {
        StackDepth push_ebx(4);
        for (uint32_t i = 0; i < n; i++) {
            const uint32_t entry = q + 0x920 + i * 0x210;
            CallRegs(0x002A5810, {{&X86Context::ebx, entry}, {&X86Context::esi, i}, {&X86Context::edi, q}}, {entry});
            n = at<uint32_t>(q, 0x910);
        }
    }
    at<uint32_t>(q, 0x910) = 0;
    return n;
}

// an effect command of type 9 (eax, the name a script string in the argument slot): the effect started (0x2a5a40 with
// -1, the effects 0x95f5b4 in esi throughout), its flags set (bit 0 on, +0xc bit 0 off, kind 9 at +0x1b4; bit 9 on, +0xc bit 9 off), the argument kept at
// +0x128, the name 0x971908 copied into the argument slot, assigned to the effect's +0x1fc and released there, +0x208
// set to -1 and 0x298e90 called. eax as that leaves it
uint32_t FXCmd_Type9(uint32_t cmd) {
    X86Context& ctx = *t_ctx;
    const uint32_t slot = ctx.esp + 4;
    StackDepth push_esi(4);
    const uint32_t fx = title_global<uint32_t>(0x0095F5B4);
    using R = X86Context;
    CallRegs(0x002A5A40, {{&R::esi, fx}}, {cmd, 0xFFFFFFFFu});
    uint32_t e = at<uint32_t>(fx, 0x8D20);
    at<uint32_t>(e, 0) |= 1;
    at<uint32_t>(e, 0xC) &= ~1u;
    at<uint32_t>(e, 0x1B4) = 9;
    e = at<uint32_t>(fx, 0x8D20);
    at<uint32_t>(e, 0) |= 0x200;
    at<uint32_t>(e, 0xC) &= ~0x200u;
    at<uint32_t>(e, 0x128) = at<uint32_t>(slot, 0);
    CallRegs(0x0011D5E0, {{&R::ecx, slot}, {&R::esi, fx}}, {0x00971908});
    CallRegs(0x0011D600, {{&R::ecx, at<uint32_t>(fx, 0x8D20) + 0x1FC}, {&R::esi, fx}}, {slot});
    CallRegs(0x0011D640, {{&R::ecx, slot}, {&R::esi, fx}}, {});
    at<uint32_t>(at<uint32_t>(fx, 0x8D20), 0x208) = 0xFFFFFFFFu;
    return CallRegs(0x00298E90, {{&R::esi, fx}}, {});
}

// minps and maxps, lane by lane: the first operand where it is the smaller (larger), else the second (NaNs give the
// second)
static X86Xmm PsMin(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] = a.f[i] < b.f[i] ? a.u[i] : b.u[i];
    return a;
}
static X86Xmm PsMax(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] = a.f[i] > b.f[i] ? a.u[i] : b.u[i];
    return a;
}

// an effect system's bounds (mins, then maxs, 32 bytes into out): every live emitter's (the system +0x54 its emitter
// pointers, +0x5a their count; an emitter live with +0xc0 set, its bounds at +0x60 and +0x70) taken in by minps and
// maxps from empty bounds (0x007c5000 in each lane, the maxs that with the signs flipped by 0x007c4db0). eax: past the
// last emitter pointer, edx: the end of them; xmm0 and xmm1: the maxs and mins
void FxSystem_GetBounds(uint32_t system, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t big = title_global<uint32_t>(0x007C5000);
    X86Xmm mins;
    for (uint32_t i = 0; i < 4; i++) mins.u[i] = big;
    X86Xmm maxs = PsXor(PsLoad(0x007C4DB0), mins);
    const uint32_t first = at<uint32_t>(system, 0x54);
    const uint32_t end = first + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
    for (uint32_t e = first; e != end; e += 4) {
        const uint32_t emitter = at<uint32_t>(e, 0);
        if (emitter == 0 || at<uint32_t>(emitter, 0xC0) == 0) continue;
        mins = PsMin(mins, PsLoad(emitter + 0x60));
        ctx.xmm[2] = PsLoad(emitter + 0x70);
        maxs = PsMax(maxs, ctx.xmm[2]);
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = mins.u[i];
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x10 + i * 4) = maxs.u[i];
    ctx.xmm[0] = maxs, ctx.xmm[1] = mins;
    ctx.eax = end, ctx.ecx = 0, ctx.edx = end;
}

// the sine and cosine of x together by the particle system's packed polynomial: lanes (x + c, x, x + c, x) with c a
// quarter turn (0x0083efe0) brought into range (sign mask 0x007c8700, scale 0x007c8830, the round-to-whole trick with
// 0x008bbbd0, offsets 0x007c8840 and 0x007c8850), then an odd polynomial (0x007c8860 ... 0x007c88a0) summed from the
// highest power down. Lane 0 into first, lane 1 into second. eax and ecx: the two out pointers; xmm0..xmm6 as the
// game's code leaves them
void apsSinCos(float x, uint32_t first, uint32_t second) {
    X86Context& ctx = *t_ctx;
    const uint32_t c = title_global<uint32_t>(0x0083EFE0);
    X86Xmm k;
    k.u[0] = c, k.u[1] = 0, k.u[2] = c, k.u[3] = 0;
    const X86Xmm round = PsLoad(0x008BBBD0);
    const X86Xmm c9 = PsLoad(0x007C88A0);
    X86Xmm xs;
    for (uint32_t i = 0; i < 4; i++) xs.f[i] = x;
    const X86Xmm a = PsAdd(xs, k);
    const X86Xmm mask = PsLoad(0x007C8700);
    const X86Xmm absa = PsAndn(mask, a);
    X86Xmm t = PsXor(mask, absa);
    t = PsMul(t, PsLoad(0x007C8830));
    X86Xmm r = PsSub(t, round);
    r = PsAdd(r, round);
    const X86Xmm off1 = PsLoad(0x007C8840);
    r = PsSub(r, t);
    const X86Xmm off2 = PsLoad(0x007C8850);
    r = PsSub(r, off1);
    X86Xmm v = PsAndn(mask, r);
    v = PsSub(v, off2);
    const X86Xmm v2 = PsMul(v, v);
    const X86Xmm v4 = PsMul(v2, v2);
    X86Xmm v3 = PsMul(v, v2);
    X86Xmm v5 = PsMul(v, v4);
    X86Xmm sum = PsMul(v5, v4);
    sum = PsMul(sum, c9);
    const X86Xmm c7 = PsLoad(0x007C8890);
    X86Xmm v7 = PsMul(v3, v4);
    const X86Xmm c5 = PsLoad(0x007C8880);
    v7 = PsMul(v7, c7);
    sum = PsAdd(sum, v7);
    v5 = PsMul(v5, c5);
    sum = PsAdd(sum, v5);
    const X86Xmm c3 = PsLoad(0x007C8870);
    v3 = PsMul(v3, c3);
    sum = PsAdd(sum, v3);
    const X86Xmm c1 = PsLoad(0x007C8860);
    v = PsMul(v, c1);
    sum = PsAdd(sum, v);
    at<uint32_t>(first, 0) = sum.u[0];
    at<uint32_t>(second, 0) = sum.u[1];
    ctx.xmm[0] = SsScalar(sum.u[1]);
    ctx.xmm[1] = c1, ctx.xmm[2] = c3, ctx.xmm[3] = c5, ctx.xmm[4] = sum, ctx.xmm[5] = c7, ctx.xmm[6] = v7;
    ctx.eax = first, ctx.ecx = second;
}

// a unit quaternion (x, y, z, w into out) for a turn of angle about axis (16-byte aligned): the half angle (by
// 0x0083eb24) through apsSinCos, the axis times its first answer, w its second, then all four divided by their length
// on the x87 (z, y, x, w squares summed; 0x0083eb20 over the root). The game's aligned frame below the return
// address (esp, at entry) takes the answers. eax: out, ecx: the second answer's slot; xmm0..xmm6 as the code leaves them
void Quat_FromAxisAngle(uint32_t out, uint32_t axis, float angle, uint32_t esp) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = ((esp - 4) & ~15u) - 0x40;
    const float half = angle * g(0x0083EB24);
    apsSinCos(half, frame + 0x0C, frame + 0x08);
    const float w = at<float>(frame, 0x08);
    at<float>(out, 0x0C) = w;
    const X86Xmm a = PsLoad(axis);
    const X86Xmm sv = PsSplat(SsScalar(at<uint32_t>(frame, 0x0C)), 0);
    const X86Xmm p = PsMul(sv, a);
    at<float>(out, 0) = p.f[0];
    at<float>(out, 4) = p.f[1];
    const float x = p.f[0], y = p.f[1], z = p.f[2];
    double sum = X87(double(z) * double(z));
    sum = X87(sum + X87(double(y) * double(y)));
    sum = X87(sum + X87(double(x) * double(x)));
    sum = X87(sum + X87(double(w) * double(w)));
    const double root = X87(std::sqrt(sum));
    const double inverse = X87(double(g(0x0083EB20)) / root);
    at<float>(out, 0) = float(X87(double(x) * inverse));
    at<float>(out, 4) = float(X87(double(y) * inverse));
    at<float>(out, 8) = float(X87(double(z) * inverse));
    at<float>(out, 0x0C) = float(X87(inverse * double(w)));
    ctx.xmm[0] = p, ctx.xmm[1] = a, ctx.xmm[2] = p;
    ctx.eax = out, ctx.ecx = frame + 0x08;
}

// an emitter definition's action (this +0x08) run over an emitter's particles: the particle blocks walked from
// FxEmitter_BeginParticles (0x00097200, the time 0) to its end by 0x00097580, each block given to the action's first
// virtual (begin, end, data, the emitter, 0, 8888.89), then FxEmitter_EndParticles (0x000979d0). The game keeps the
// block in its second argument's slot and the end in its own frame below the return address (esp, at entry), and its
// calls are made from its own stack depths. eax: the last call's answer, or 0
uint32_t FxEmitterDef_Finish(uint32_t def, uint32_t data, uint32_t emitter, uint32_t esp) {
    X86Context& ctx = *t_ctx;
    if (at<uint32_t>(def, 0x08) == 0) return 0;
    const uint32_t block = esp + 8, end = esp - 4;
    const uint32_t saved_esp = ctx.esp;
    ctx.esp = esp - 0x0C;
    uint32_t r = CallReg(&X86Context::ecx, emitter, 0x00097200, {block, end, 0});
    if (r == 0) {
        ctx.esp = saved_esp;
        return 0;
    }
    if (title_global<uint32_t>(block) != title_global<uint32_t>(end)) {
        ctx.esp = esp - 0x14;
        do {
            const uint32_t action = at<uint32_t>(def, 0x08);
            CallReg(&X86Context::ecx, action, at<uint32_t>(action, 0),
                    {title_global<uint32_t>(block), title_global<uint32_t>(end), data, emitter, 0, 0x460AE38E});
            CallReg(&X86Context::ecx, emitter, 0x00097580, {block, end});
        } while (title_global<uint32_t>(block) != title_global<uint32_t>(end));
        ctx.esp = esp - 0x0C;
    }
    r = CallReg(&X86Context::ecx, emitter, 0x000979D0, {});
    ctx.esp = saved_esp;
    return r;
}


// DObj_GetOwnerPlacement: an entity's (eax) placement for its effects: with a pose (+0x88) its origin (+0x60) into
// origin (ecx) and an axis from its angles (+0x70) into axis (ebx): forward and up from AngleVectors (0x2a2af0: the
// angles and forward on the stack, right in edi, up in esi), the second row the right vector negated (0 - each);
// without one the refdef's origin and axis (0x972fd8, 0x972fe4)
void DObj_GetOwnerPlacement(uint32_t ent, uint32_t origin, uint32_t axis) {
    X86Context& ctx = *t_ctx;
    const uint32_t pose = at<uint32_t>(ent, 0x88);
    if (pose == 0) {
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(origin, i * 4) = title_global<uint32_t>(0x00972FD8 + i * 4);
        for (uint32_t i = 0; i < 9; i++) at<uint32_t>(axis, i * 4) = title_global<uint32_t>(0x00972FE4 + i * 4);
        ctx.xmm[0].u[0] = title_global<uint32_t>(0x00973004), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        return;
    }
    at<uint32_t>(origin, 0) = at<uint32_t>(pose, 0x60);
    at<uint32_t>(origin, 4) = at<uint32_t>(pose, 0x64);
    at<uint32_t>(origin, 8) = at<uint32_t>(pose, 0x68);
    GuestArray<float, 3> right({});
    ctx.eax = CallRegs(0x002A2AF0, {{&X86Context::esi, axis + 0x18}, {&X86Context::edi, right.addr()}, {&X86Context::ecx, origin},
                                    {&X86Context::eax, pose + 0x70}},
                       {pose + 0x70, axis});
    const float r0 = at<float>(right.addr(), 0), r1 = at<float>(right.addr(), 4), r2 = at<float>(right.addr(), 8);
    at<float>(axis, 0x0C) = 0.0f - r0;
    at<float>(axis, 0x10) = 0.0f - r1;
    at<float>(axis, 0x14) = 0.0f - r2;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    ctx.xmm[0].u[0] = Bits(0.0f - r2);
    ctx.xmm[1].u[0] = Bits(0.0f - r1);
}

// ZoneAliasList_NextVariant: the next variant of a name among the 99 zones of a list (eax, +4 on): the first zone
// whose hash table (0x231f0 with the zone's +8 and the key's address) finds the key gives an index (0 past +0x10) into
// its entries (+0x14); an entry with variants (+0 the count, +4 the values) gives its only value, or the next in turn
// (+8, wrapping), its value; 0 with none
uint32_t ZoneAliasList_NextVariant(uint32_t list, uint32_t key_addr) {
    for (uint32_t i = 0; i < 0x63; i++) {
        const uint32_t zone = at<uint32_t>(list, 4 + i * 4);
        if (zone == 0) continue;
        const uint32_t found = Call(0x000231F0, {zone + 8, key_addr});
        if (found == 0) continue;
        uint32_t index = at<uint32_t>(found, 0);
        if (index >= at<uint32_t>(zone, 0x10)) index = 0;
        const uint32_t entry = at<uint32_t>(at<uint32_t>(zone, 0x14), index * 4);
        if (entry == 0) continue;
        const uint32_t count = at<uint32_t>(entry, 0);
        if (count == 0) return 0;
        if (count == 1) return at<uint32_t>(at<uint32_t>(entry, 4), 0);
        uint32_t next = (at<uint32_t>(entry, 8) + 1) % count;
        at<uint32_t>(entry, 8) = next;
        if (next >= count) next = 0;
        return at<uint32_t>(at<uint32_t>(entry, 4), next * 4);
    }
    return 0;
}
}  // namespace

// the system in ecx
DECOMP_FUNC(00094800) {
    decomp::FxSystem_Stop(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B9C0) {
    decomp::FxRandom_Reset();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009BEC0) {
    ctx.eax = decomp::title_global<uint32_t>(0x00909F04);
    decomp::FxRandom_Restore();
    decomp::ReturnCdecl(ctx);
}

// the block in ecx, the index and the value on the stack (ret 8); eax the array, ecx the index, xmm0 the value
DECOMP_FUNC(0009C330) {
    const uint32_t index = decomp::Arg(ctx, 0), value = decomp::Arg(ctx, 1);
    const uint32_t array = decomp::at<uint32_t>(ctx.ecx, 4);
    decomp::FxParamBlock_Set(ctx.ecx, index, value);
    ctx.eax = array;
    ctx.ecx = index;
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 8;
}

// the definition in ecx, the element and the value on the stack (ret 8)
DECOMP_FUNC(00096460) {
    const uint32_t element = decomp::Arg(ctx, 0), value = decomp::Arg(ctx, 1);
    const uint32_t elements = decomp::at<uint32_t>(ctx.ecx, 0x50);
    decomp::FxEffectDef_SetElementValue(ctx.ecx, element, value);
    ctx.eax = element * 0x3C;
    ctx.ecx = elements;
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 8;
}

// the definition in ecx, the index on the stack (ret 4); the answer in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// whether emitter `index` of a system definition (ecx) is visible: bit 0 of its byte +0xc
static void FxSystemDef_IsEmitterVisible(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000965A0 mov eax, [esp+0x04]
    c.ecx = R32(c.ecx + 0x50u);  // 000965A4 mov ecx, [ecx+0x50]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3Cu));  // 000965A7 imul eax, eax, 0x3C
    c.eax = uint32_t(R8(c.ecx + c.eax * 1 + 0xCu));  // 000965AA movzx eax, byte ptr [ecx+eax*1+0x0C]
    c.eax = c.eax & 0x1u;  // 000965AF and eax, 0x01
    return Ret(c, 0x4);  // 000965B2 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000965A0) { decomp::exact::FxSystemDef_IsEmitterVisible(ctx); }

DECOMP_FUNC(0009BE80) {
    ctx.eax = decomp::apsAlloc(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009C050) {
    ctx.eax = decomp::apsAddPool(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the component in eax; the answer in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// whether a component (eax) is delayed and its delay (+0x1c) is under 0x83eb4c (flag 1 of +0x2a); xmm0 left with
// the constant when the flag is set
static void FxComponent_DelayDone(X86Context& c) {
    if ((uint32_t(R8(c.eax + 0x2Au)) & 0x1u) == 0) goto loc_0002421A;  // 00024204 jz 0x0002421A
    LoadSS(c, 0, R32(0x83EB4Cu));  // 00024206 movss xmm0, dword ptr [0x0083EB4C]
    if (!(c.xmm[0].f[0] > F(c.eax + 0x1Cu))) goto loc_0002421A;  // 00024212 jbe 0x0002421A
    c.eax = 0x1u;  // 00024214 mov eax, 0x01
    return Ret(c);  // 00024219 ret
loc_0002421A:
    c.eax = 0u;  // 0002421A xor eax, eax
    return Ret(c);  // 0002421C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00024200) { decomp::exact::FxComponent_DelayDone(ctx); }

// the count on the stack (ret 4); the answer in eax
DECOMP_FUNC(0009F220) {
    const uint32_t pool = decomp::title_global<uint32_t>(0x00909F64);
    ctx.eax = decomp::apsPool_HasRoom(int32_t(decomp::Arg(ctx, 0)));
    ctx.ecx = decomp::at<uint32_t>(pool, 8) - decomp::at<uint32_t>(pool, 0xC);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 4;
}

// the system in ecx, an unused argument on the stack (ret 4)
DECOMP_FUNC(00094AB0) {
    ctx.eax = decomp::FxSystem_UpdateBounds(ctx.ecx);
    ctx.esp += 4 + 4;
}

// the action in ecx, the data and the time on the stack (ret 8); the count in eax
DECOMP_FUNC(000A0E50) {
    const uint32_t data = decomp::Arg(ctx, 0);
    const float time = decomp::ArgF(ctx, 1);
    ctx.eax = decomp::apsActionSource_Count(ctx.ecx, data, time);
    ctx.edx = data;
    ctx.esp += 4 + 8;
}

// the action in ecx, the data and the time on the stack (ret 8); the count in eax
DECOMP_FUNC(000A0E90) {
    const uint32_t data = decomp::Arg(ctx, 0);
    ctx.eax = decomp::apsActionBurst_Count(ctx.ecx, data);
    ctx.esp += 4 + 8;
}

// the emitter in ecx, the particle on the stack (ret 4)
namespace decomp::exact {
// a particle queued to be killed (a ring of 200 at 0x909ba0, next index 0x909ed4) when the emitter (ecx) has
// particles (+0xbc); the next index in eax, else 0
static void FxEmitter_QueueParticleKill(X86Context& c) {
    c.eax = R32(c.ecx + 0xBCu);  // 000971D0 mov eax, [ecx+0xBC]
    if (c.eax != 0) {  // 000971D8 jz 0x000971F9
        c.eax = R32(0x909ED4u);  // 000971DA mov eax, [0x00909ED4]
        if (c.eax == 0xC8u) {  // 000971E4 jnz 0x000971E8
            c.eax = 0u;  // 000971E6 xor eax, eax
        }
        c.ecx = R32(c.esp + 0x4u);  // 000971E8 mov ecx, [esp+0x04]
        W32(c.eax * 4 + 0x909BA0u, c.ecx);  // 000971EC mov [eax*4+0x909BA0], ecx
        c.eax = c.eax + 1u;  // 000971F3 inc eax
        W32(0x909ED4u, c.eax);  // 000971F4 mov [0x00909ED4], eax
    }
    return Ret(c, 0x4);  // 000971F9 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000971D0) { decomp::exact::FxEmitter_QueueParticleKill(ctx); }

// the system in ecx, the name on the stack (ret 4); the emitter in eax
DECOMP_FUNC(00094810) {
    ctx.eax = decomp::FxSystem_FindEmitterByName(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0009D2F0) {
    ctx.eax = decomp::FxBuffers_Flip();
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// the effect in esi
DECOMP_FUNC(00238540) {
    decomp::FX_FreeEffect(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the component in eax; the entity in eax
DECOMP_FUNC(000241D0) {
    const uint32_t handle = decomp::at<uint32_t>(ctx.eax, 0xC);
    ctx.eax = decomp::FxComponent_GetEntity(ctx.eax);
    ctx.ecx = handle & 0xFFF;
    ctx.edx = ctx.ecx < 0x540 ? handle >> 12 : handle;
    decomp::ReturnCdecl(ctx);
}

// the definition on the stack; the answer in eax
DECOMP_FUNC(00094890) {
    ctx.eax = decomp::FX_HasParticleRoom(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the emitter in ecx, an unused argument on the stack (ret 4)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// an emitter's (ecx) particles freed: its block (+0xbc) back to the allocator 0x8bb760 (its +8), its size (+0xc0)
// taken off the use count 0x909ec0; eax the block, or what the allocator left
static void FxEmitter_FreeParticles(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000971A0 push esi
    c.esi = c.ecx;  // 000971A1 mov esi, ecx
    c.eax = R32(c.esi + 0xBCu);  // 000971A3 mov eax, [esi+0xBC]
    ua = c.eax;
    c.ecx = R32(0x8BB760u);  // 000971AB mov ecx, [0x008BB760]
    if (ua != 0) {  // 000971B1 jz 0x000971B9
        c.edx = R32(c.ecx);  // 000971B3 mov edx, [ecx]
        Push(c, c.eax);  // 000971B5 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x000971B9);  // 000971B6 call [edx+0x08]
    }
    c.esi = R32(c.esi + 0xC0u);  // 000971B9 mov esi, [esi+0xC0]
    if (c.esi != 0) {  // 000971C1 jz 0x000971C9
        W32(0x909EC0u, R32(0x909EC0u) - c.esi);  // 000971C3 sub [0x00909EC0], esi
    }
    c.esi = Pop(c);  // 000971C9 pop esi
    return Ret(c, 0x4);  // 000971CA ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000971A0) { decomp::exact::FxEmitter_FreeParticles(ctx); }

// the description in eax
DECOMP_FUNC(00014710) {
    ctx.eax = decomp::ShakeRumbleDesc_Destroy(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the pool in ecx
DECOMP_FUNC(0009BEE0) {
    ctx.eax = decomp::apsMemoryPool_FreeSlots(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the component in ecx
DECOMP_FUNC(0029AE90) {
    ctx.eax = decomp::FxShakeRumbleComponent_Stop(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the component in ecx; the answer in al
namespace decomp::exact {
// whether a component's (ecx) owner is gone: its owner (+0x2c) not in use (+0xc), else when it follows its owner
// (bit 1 of +0x2a) FxComponent_OwnerGone (0x29b0b0); the answer in al, the rest of eax as the game leaves it
static void FxComponentB_IsOwnerGone(X86Context& c) {
    c.eax = R32(c.ecx + 0x2Cu);  // 0029D620 mov eax, [ecx+0x2C]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xCu)));  // 0029D623 mov dl, byte ptr [eax+0x0C]
    if ((c.edx & 0xFF) == 0) {  // 0029D628 jnz 0x0029D62D
        SetLow8(c.eax, 0x1u);  // 0029D62A mov al, 0x01
        return Ret(c);  // 0029D62C ret
    }
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2Au)));  // 0029D62D mov dl, byte ptr [ecx+0x2A]
    SetLow8(c.edx, (c.edx & 0xFF) >> 1u);  // 0029D630 shr dl, 0x01
    if (((c.edx & 0xFF) & 0x1u) == 0) {  // 0029D635 jnz 0x0029D63A
        SetLow8(c.eax, 0u);  // 0029D637 xor al, al
        return Ret(c);  // 0029D639 ret
    }
    CallAt(c, 0x0029B0B0, 0x0029D63F);  // 0029D63A call 0x0029B0B0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0029D641 setnz al
    return Ret(c);  // 0029D644 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029D620) { decomp::exact::FxComponentB_IsOwnerGone(ctx); }

// the pool in ecx, the item on the stack (ret 4)
DECOMP_FUNC(0009B770) {
    const uint32_t pool = ctx.ecx, item = decomp::Arg(ctx, 0);
    if (item != 0) {
        const uint32_t entries = decomp::at<uint32_t>(pool, 0x1C);
        ctx.eax = decomp::apsMemoryPool_Free(pool, item);
        ctx.edx = entries + ctx.eax * 8;
    } else {
        ctx.eax = 0;
    }
    ctx.esp += 4 + 4;
}

// the effect and whether at once on the stack
DECOMP_FUNC(00095210) {
    ctx.eax = decomp::FX_StopEffect(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the count and an unused argument on the stack (ret 8); the array in eax
DECOMP_FUNC(00095830) {
    ctx.eax = decomp::apsPtrArray_Alloc(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}

// the box in ecx, r on the stack (ret 4)
namespace decomp::exact {
// a box (ecx: mins, maxs as four lanes each) grown by r on every side; xmm0..2 as the game leaves them
static void FxBox_Expand(X86Context& c) {
    Push(c, c.ebp);  // 00097B60 push ebp
    c.ebp = c.esp;  // 00097B61 mov ebp, esp
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 00097B63 movss xmm0, dword ptr [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00097B68 movaps xmm2, [ecx]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00097B6B shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 00097B6F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00097B72 shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 00097B76 subps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00097B79 movaps [ecx], xmm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097B7C movaps xmm1, [ecx+0x10]
    c.xmm[2] = c.xmm[0];  // 00097B80 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00097B83 shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00097B87 addps xmm2, xmm1
    c.esp = c.esp & 0xFFFFFFF0u;  // 00097B8A and esp, 0xFFFFFFF0
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00097B8D movaps [ecx+0x10], xmm2
    c.esp = c.ebp;  // 00097B91 mov esp, ebp
    c.ebp = Pop(c);  // 00097B93 pop ebp
    return Ret(c, 0x4);  // 00097B94 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00097B60) { decomp::exact::FxBox_Expand(ctx); }

// the component in ecx; the answer in al
DECOMP_FUNC(0029B0B0) {
    ctx.eax = decomp::FxComponent_OwnerGone(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the curve in ecx, t on the stack (ret 4); the value on the x87 stack
DECOMP_FUNC(0009C6E0) {
    decomp::FxCurve_Evaluate(ctx.ecx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A1190) {
    decomp::LinearScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5), 0x8D);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A1260) {
    decomp::LinearScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5), 0x8E);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A1330) {
    decomp::LinearScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5), 0x93);
    ctx.esp += 4 + 0x18;
}

// the count and an unused argument on the stack (ret 8); the array in eax
DECOMP_FUNC(000958E0) {
    ctx.eax = decomp::apsParamArray_Alloc(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}

// the array in ecx
DECOMP_FUNC(000957D0) {
    decomp::apsArray_Free(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the memory in edi, the tag in esi
DECOMP_FUNC(00236BA0) {
    ctx.eax = decomp::FxMem_Free(ctx.edi, int32_t(ctx.esi));
    decomp::ReturnCdecl(ctx);
}

// the size in esi, the alignment in edi, the tag in ebx; the memory in eax
DECOMP_FUNC(00236BF0) {
    ctx.eax = decomp::FxMem_Alloc(ctx.esi, ctx.edi, int32_t(ctx.ebx));
    decomp::ReturnCdecl(ctx);
}

// the effect in eax
namespace decomp::exact {
// an effect handle from the free list (0x988814, count 0x988810) over the effect array 0x95f6e4 (0x1c bytes each),
// cleared; 0 when there is none
static void FX_AllocEffect(X86Context& c) {
    c.edx = R32(0x95F6E4u);  // 0023B970 mov edx, [0x0095F6E4]
    c.ecx = 0u;  // 0023B976 xor ecx, ecx
    if (c.edx != c.ecx) {  // 0023B97A jz 0x0023B985
        c.eax = R32(0x988810u);  // 0023B97C mov eax, [0x00988810]
        if (c.eax != c.ecx) goto loc_0023B988;  // 0023B983 jnz 0x0023B988
    }
    c.eax = 0u;  // 0023B985 xor eax, eax
    return Ret(c);  // 0023B987 ret
loc_0023B988:
    c.eax = c.eax - 1u;  // 0023B988 dec eax
    W32(0x988810u, c.eax);  // 0023B989 mov [0x00988810], eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax * 4 + 0x988816u)))));  // 0023B98E movsx eax, word ptr [eax*4+0x988816]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 0023B996 imul eax, eax, 0x1C
    c.eax = c.eax + c.edx;  // 0023B999 add eax, edx
    if (c.eax != 0) {  // 0023B99B jz 0x0023B9BE
        W32(c.eax + 0xCu, c.ecx);  // 0023B99D mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ecx);  // 0023B9A0 mov [eax+0x10], ecx
        W16(c.eax + 0x16u, uint16_t((c.ecx & 0xFFFF)));  // 0023B9A3 mov word ptr [eax+0x16], cx
        W32(c.eax + 0x4u, c.ecx);  // 0023B9A7 mov [eax+0x04], ecx
        W32(c.eax + 0xCu, c.ecx);  // 0023B9AA mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ecx);  // 0023B9AD mov [eax+0x10], ecx
        W32(c.eax + 0x8u, c.ecx);  // 0023B9B0 mov [eax+0x08], ecx
        W32(c.eax + 0x18u, 0xFFFFFFFFu);  // 0023B9B3 mov dword ptr [eax+0x18], 0xFFFFFFFF
        W16(c.eax + 0x16u, uint16_t((c.ecx & 0xFFFF)));  // 0023B9BA mov word ptr [eax+0x16], cx
    }
    return Ret(c);  // 0023B9BE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023B970) { decomp::exact::FX_AllocEffect(ctx); }

// the list in esi, the serial in edi; the answer in al
DECOMP_FUNC(00299150) {
    ctx.eax = decomp::FX_IsEffectActive(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the direction in eax, the effect and where on the stack
namespace decomp::exact {
// an effect played along a direction (eax): an axis built from it (0x29a430: edi the direction, esi and ebx the
// other two rows) and the effect played with it (0x23d5a0: eax the axis, ecx the second argument, the first on
// the stack)
static void FX_PlayEffectAlongDir(X86Context& c) {
    c.esp = c.esp - 0x24u;  // 0023E620 sub esp, 0x24
    LoadSS(c, 0, R32(c.eax));  // 0023E623 movss xmm0, dword ptr [eax]
    Push(c, c.ebx);  // 0023E627 push ebx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0023E628 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0023E62E movss xmm0, dword ptr [eax+0x04]
    Push(c, c.esi);  // 0023E633 push esi
    Push(c, c.edi);  // 0023E634 push edi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0023E635 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0023E63B movss xmm0, dword ptr [eax+0x08]
    c.ebx = c.esp + 0x18u;  // 0023E640 lea ebx, [esp+0x18]
    c.esi = c.esp + 0xCu;  // 0023E644 lea esi, [esp+0x0C]
    c.edi = c.esp + 0x24u;  // 0023E648 lea edi, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0023E64C movss [esp+0x2C], xmm0
    CallAt(c, 0x0029A430, 0x0023E657);  // 0023E652 call 0x0029A430
    c.eax = R32(c.esp + 0x34u);  // 0023E657 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0023E65B mov ecx, [esp+0x38]
    Push(c, c.eax);  // 0023E65F push eax
    c.eax = c.esi;  // 0023E660 mov eax, esi
    CallAt(c, 0x0023D5A0, 0x0023E667);  // 0023E662 call 0x0023D5A0
    c.esp = c.esp + 0x4u;  // 0023E667 add esp, 0x04
    c.edi = Pop(c);  // 0023E66A pop edi
    c.esi = Pop(c);  // 0023E66B pop esi
    c.ebx = Pop(c);  // 0023E66C pop ebx
    c.esp = c.esp + 0x24u;  // 0023E66D add esp, 0x24
    return Ret(c);  // 0023E670 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023E620) { decomp::exact::FX_PlayEffectAlongDir(ctx); }

// the system in esi, the time on the stack (ret 4)
DECOMP_FUNC(000240B0) {
    decomp::FxSystem_Prewarm(ctx.esi, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the base and the octaves on the stack; the result in xmm0
DECOMP_FUNC(002969A0) {
    const float r = decomp::FX_RandomInOctaves(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.esp + 8);
    ctx.eax = decomp::title_global<uint32_t>(0x008D5A70) >> 17;
    ctx.xmm[0].f[0] = r;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// the box in ecx, out on the stack (ret 4)
DECOMP_FUNC(00095E20) {
    decomp::FxBox_Sphere(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list in ecx, the particle and the position on the stack (ret 8)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// an element list's (ecx) death effect (its +8 → +4 → +8) spawned (0x956e0) at a position (four floats copied to
// an aligned local) for a particle, with the effects owner 0x909998
static void apsElementList_SpawnDeathEffect(X86Context& c) {
    Push(c, c.ebp);  // 0009C9E0 push ebp
    c.ebp = c.esp;  // 0009C9E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009C9E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 0009C9E6 sub esp, 0x10
    c.eax = R32(c.ecx + 0x8u);  // 0009C9E9 mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_0009CA1E;  // 0009C9EE jz 0x0009CA1E
    c.eax = R32(c.eax + 0x4u);  // 0009C9F0 mov eax, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0009C9F3 mov eax, [eax+0x08]
    if (c.eax == 0) goto loc_0009CA1E;  // 0009C9F8 jz 0x0009CA1E
    c.edx = R32(0x909998u);  // 0009C9FA mov edx, [0x00909998]
    c.ecx = R32(c.ebp + 0xCu);  // 0009CA00 mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009CA03 movups xmm0, [ecx]
    c.ecx = R32(c.ebp + 0x8u);  // 0009CA06 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0009CA09 push edx
    Push(c, c.eax);  // 0009CA0A push eax
    c.eax = c.esp + 0x8u;  // 0009CA0B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0009CA0F push eax
    Push(c, c.ecx);  // 0009CA10 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009CA11 movaps [esp+0x10], xmm0
    CallAt(c, 0x000956E0, 0x0009CA1B);  // 0009CA16 call 0x000956E0
    c.esp = c.esp + 0x10u;  // 0009CA1B add esp, 0x10
loc_0009CA1E:
    c.esp = c.ebp;  // 0009CA1E mov esp, ebp
    c.ebp = Pop(c);  // 0009CA20 pop ebp
    return Ret(c, 0x8);  // 0009CA21 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(0009C9E0) { decomp::exact::apsElementList_SpawnDeathEffect(ctx); }

// the components in ebx; the answer in al
namespace decomp::exact {
// whether every component of an effect (ebx: count, then the components) is finished (their table's +0x28); the
// answer in al, eax's other bits as the game leaves them
static void FX_EffectComponentsFinished(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ebx);  // 00293410 mov eax, [ebx]
    Push(c, c.esi);  // 00293412 push esi
    c.esi = 0u;  // 00293413 xor esi, esi
    ua = c.eax;
    Push(c, c.edi);  // 00293417 push edi
    if (int32_t(ua) == 0) goto loc_00293435;  // 00293418 jbe 0x00293435
    c.edi = c.ebx + 0x4u;  // 0029341A lea edi, [ebx+0x04]
    c.ecx = c.ecx;  // 0029341D lea ecx, [ecx]
loc_00293420:
    c.ecx = R32(c.edi);  // 00293420 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00293422 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x28u), 0x00293427);  // 00293424 call [eax+0x28]
    if ((c.eax & 0xFF) == 0) goto loc_0029343A;  // 00293429 jz 0x0029343A
    c.eax = R32(c.ebx);  // 0029342B mov eax, [ebx]
    c.esi = c.esi + 1u;  // 0029342D inc esi
    c.edi = c.edi + 0x4u;  // 0029342E add edi, 0x04
    if (c.esi < c.eax) goto loc_00293420;  // 00293433 jb 0x00293420
loc_00293435:
    c.edi = Pop(c);  // 00293435 pop edi
    SetLow8(c.eax, 0x1u);  // 00293436 mov al, 0x01
    c.esi = Pop(c);  // 00293438 pop esi
    return Ret(c);  // 00293439 ret
loc_0029343A:
    c.edi = Pop(c);  // 0029343A pop edi
    SetLow8(c.eax, 0u);  // 0029343B xor al, al
    c.esi = Pop(c);  // 0029343D pop esi
    return Ret(c);  // 0029343E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293410) { decomp::exact::FX_EffectComponentsFinished(ctx); }

// the component in ecx, out in eax
DECOMP_FUNC(0029AF30) {
    decomp::FxComponent_GetEntityOrigin(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the array in ecx, the count and an unused argument on the stack (ret 8)
DECOMP_FUNC(00095880) {
    ctx.eax = decomp::ArrayResize(ctx.ecx, decomp::Arg(ctx, 0), 4);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00095930) {
    ctx.eax = decomp::ArrayResize(ctx.ecx, decomp::Arg(ctx, 0), 12);
    ctx.esp += 4 + 8;
}

// the count and the alignment on the stack; the table in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a memory pool's slot table: `count` 8-byte slots from the allocator (its +4, with the given alignment), each one's
// links set to none (0xffff) and its flags and owner cleared
static void apsMemoryPool_AllocSlots(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0009C210 mov edx, [esp+0x08]
    c.ecx = R32(0x8BB760u);  // 0009C214 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009C21A mov eax, [ecx]
    Push(c, c.esi);  // 0009C21C push esi
    c.esi = R32(c.esp + 0x8u);  // 0009C21D mov esi, [esp+0x08]
    Push(c, c.edx);  // 0009C221 push edx
    c.edx = c.esi * 8;  // 0009C222 lea edx, [esi*8]
    Push(c, c.edx);  // 0009C229 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0009C22D);  // 0009C22A call [eax+0x04]
    if (int32_t(c.esi) <= 0) goto loc_0009C258;  // 0009C22F jle 0x0009C258
    c.ecx = c.eax + 0x4u;  // 0009C231 lea ecx, [eax+0x04]
    c.edx = c.edx | 0xFFFFFFFFu;  // 0009C234 or edx, 0xFFFFFFFF
    Push(c, c.edi);  // 0009C237 push edi
loc_0009C238:
    c.edi = c.ecx - 0x4u;  // 0009C238 lea edi, [ecx-0x04]
    if (c.edi != 0) {  // 0009C23D jz 0x0009C251
        W32(c.ecx, R32(c.ecx) & 0xFF000000u);  // 0009C23F and dword ptr [ecx], 0xFF000000
        W16(c.ecx - 0x4u, uint16_t((c.edx & 0xFFFF)));  // 0009C245 mov word ptr [ecx-0x04], dx
        W16(c.ecx - 0x2u, uint16_t((c.edx & 0xFFFF)));  // 0009C249 mov word ptr [ecx-0x02], dx
        W8(c.ecx + 0x3u, uint8_t(0x0u));  // 0009C24D mov byte ptr [ecx+0x03], 0x00
    }
    c.ecx = c.ecx + 0x8u;  // 0009C251 add ecx, 0x08
    c.esi = c.esi - 1u;  // 0009C254 dec esi
    if (c.esi != 0) goto loc_0009C238;  // 0009C255 jnz 0x0009C238
    c.edi = Pop(c);  // 0009C257 pop edi
loc_0009C258:
    c.esi = Pop(c);  // 0009C258 pop esi
    return Ret(c);  // 0009C259 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009C210) { decomp::exact::apsMemoryPool_AllocSlots(ctx); }

// the system in ecx
DECOMP_FUNC(00094990) {
    ctx.eax = decomp::FxSystem_SwapParams(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00236AE0) {
    ctx.eax = decomp::FX_DrawGlobalSystems();
    decomp::ReturnCdecl(ctx);
}

// the handle in ecx
DECOMP_FUNC(00029560) {
    ctx.eax = decomp::FX_ReleaseEffectHandle(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the system in ecx, the matrix on the stack (ret 4)
DECOMP_FUNC(00095600) {
    ctx.eax = decomp::FxSystem_SetMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the box in ecx, out on the stack (ret 4)
DECOMP_FUNC(00095990) {
    decomp::FxBox_Center(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A11E0) {
    decomp::ExpScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), ctx.esp + 0xC,
                     decomp::ArgF(ctx, 5), 0x8D);
    ctx.esp += 4 + 0x18;
}

namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
static void ExpScale_000A12B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.ecx + 0x4u);  // 000A12B0 mov ecx, [ecx+0x04]
    x87_push(c, double(F(c.ecx + 0x8u)));  // 000A12B3 fld [ecx+0x08]
    c.eax = R32(c.esp + 0xCu);  // 000A12B6 mov eax, [esp+0x0C]
    { x87_push(c, 0.693147180559945309417); }  // 000A12BA fldln2
    c.ecx = uint32_t(R8(c.eax + 0x8Eu));  // 000A12BC movzx ecx, byte ptr [eax+0x8E]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 000A12C3 fxch st1
    c.edx = R32(c.eax + 0x88u);  // 000A12C5 mov edx, [eax+0x88]
    c.eax = R32(c.esp + 0x4u);  // 000A12CB mov eax, [esp+0x04]
    Push(c, c.esi);  // 000A12CF push esi
    c.esi = R32(c.esp + 0xCu);  // 000A12D0 mov esi, [esp+0x0C]
    { double v = ST(c, 1) * std::log2(ST(c, 0)); x87_pop(c); ST(c, 0) = v; }  // 000A12D4 fyl2x
    c.eax = c.eax + c.ecx;  // 000A12D6 add eax, ecx
    c.ecx = c.ecx + c.esi;  // 000A12D8 add ecx, esi
    ua = c.eax; ub = c.ecx;
    c.esi = Pop(c);  // 000A12DC pop esi
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A12DD fmul [esp+0x18]
    x87_push(c, double(F(0x83EB24u)));  // 000A12E1 fld [0x0083EB24]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A12E7 fmul st0, st1
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A12E9 fadd [0x0083EB20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A12EF fmul st0, st1
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A12F1 fadd [0x0083EB20]
    FstpF(c, c.esp + 0xCu);  // 000A12F7 fstp [esp+0x0C]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000A12FB fstp st0
    if (ua == ub) goto loc_000A1322;  // 000A12FD jz 0x000A1322
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A12FF movss xmm0, dword ptr [esp+0x0C]
    goto loc_000A1310;  // 000A1305 jmp 0x000A1310
loc_000A1310:
    LoadSS(c, 1, R32(c.eax));  // 000A1310 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A1314 mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 000A1318 movss [eax], xmm1
    c.eax = c.eax + c.edx;  // 000A131C add eax, edx
    if (c.eax != c.ecx) goto loc_000A1310;  // 000A1320 jnz 0x000A1310
loc_000A1322:
    return Ret(c, 0x18);  // 000A1322 ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A12B0) { decomp::exact::ExpScale_000A12B0(ctx); }

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void ExpScale(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.ecx + 0x4u);  // 000A1380 mov ecx, [ecx+0x04]
    x87_push(c, double(F(c.ecx + 0x8u)));  // 000A1383 fld [ecx+0x08]
    c.eax = R32(c.esp + 0xCu);  // 000A1386 mov eax, [esp+0x0C]
    { x87_push(c, 0.693147180559945309417); }  // 000A138A fldln2
    c.ecx = uint32_t(R8(c.eax + 0x93u));  // 000A138C movzx ecx, byte ptr [eax+0x93]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 000A1393 fxch st1
    c.edx = R32(c.eax + 0x88u);  // 000A1395 mov edx, [eax+0x88]
    c.eax = R32(c.esp + 0x4u);  // 000A139B mov eax, [esp+0x04]
    Push(c, c.esi);  // 000A139F push esi
    c.esi = R32(c.esp + 0xCu);  // 000A13A0 mov esi, [esp+0x0C]
    { double v = ST(c, 1) * std::log2(ST(c, 0)); x87_pop(c); ST(c, 0) = v; }  // 000A13A4 fyl2x
    c.eax = c.eax + c.ecx;  // 000A13A6 add eax, ecx
    c.ecx = c.ecx + c.esi;  // 000A13A8 add ecx, esi
    ua = c.eax; ub = c.ecx;
    c.esi = Pop(c);  // 000A13AC pop esi
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A13AD fmul [esp+0x18]
    x87_push(c, double(F(0x83EB24u)));  // 000A13B1 fld [0x0083EB24]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A13B7 fmul st0, st1
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A13B9 fadd [0x0083EB20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A13BF fmul st0, st1
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A13C1 fadd [0x0083EB20]
    FstpF(c, c.esp + 0xCu);  // 000A13C7 fstp [esp+0x0C]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000A13CB fstp st0
    if (ua == ub) goto loc_000A13F2;  // 000A13CD jz 0x000A13F2
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A13CF movss xmm0, dword ptr [esp+0x0C]
    goto loc_000A13E0;  // 000A13D5 jmp 0x000A13E0
loc_000A13E0:
    LoadSS(c, 1, R32(c.eax));  // 000A13E0 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A13E4 mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 000A13E8 movss [eax], xmm1
    c.eax = c.eax + c.edx;  // 000A13EC add eax, edx
    if (c.eax != c.ecx) goto loc_000A13E0;  // 000A13F0 jnz 0x000A13E0
loc_000A13F2:
    return Ret(c, 0x18);  // 000A13F2 ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A1380) { decomp::exact::ExpScale(ctx); }

// the action in ecx, the data and the time on the stack (ret 8); the count in eax
DECOMP_FUNC(000A0EC0) {
    ctx.eax = decomp::apsActionRandomSpawn_Count(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp + 4, ctx.esp + 8);
    ctx.esp += 4 + 8;
}

// the component in esi
namespace decomp::exact {
// a sound component's (esi) destructor: its sound (+0x64, a handle of the table 0x962860) stopped (0x2c3400, edi
// the sound) while it is still live, the base class's table (0x837624) set and its +4 cleared
static void FxSoundComponent_Dtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x64u);  // 0029EE30 mov ecx, [esi+0x64]
    c.eax = c.ecx;  // 0029EE33 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029EE35 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    W32(c.esi, 0x837674u);  // 0029EE3F mov dword ptr [esi], 0x837674
    if (int32_t(ua) >= int32_t(ub)) goto loc_0029EE8E;  // 0029EE45 jnl 0x0029EE8E
    c.edx = c.ecx;  // 0029EE47 mov edx, ecx
    Push(c, c.edi);  // 0029EE49 push edi
    c.edi = R32(c.eax * 8 + 0x962864u);  // 0029EE4A mov edi, [eax*8+0x962864]
    c.edx = c.edx >> 12u;  // 0029EE51 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_0029EE8D;  // 0029EE56 jnz 0x0029EE8D
    c.eax = R32(c.eax * 8 + 0x962860u);  // 0029EE58 mov eax, [eax*8+0x962860]
    if (c.eax == 0) goto loc_0029EE8D;  // 0029EE61 jz 0x0029EE8D
    c.eax = c.ecx;  // 0029EE63 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029EE65 and eax, 0xFFF
    c.edi = 0u;  // 0029EE6A xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029EE88;  // 0029EE71 jnl 0x0029EE88
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0029EE73 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0029EE7A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0029EE88;  // 0029EE7F jnz 0x0029EE88
    c.edi = R32(c.eax * 8 + 0x962860u);  // 0029EE81 mov edi, [eax*8+0x962860]
loc_0029EE88:
    CallAt(c, 0x002C3400, 0x0029EE8D);  // 0029EE88 call 0x002C3400
loc_0029EE8D:
    c.edi = Pop(c);  // 0029EE8D pop edi
loc_0029EE8E:
    W32(c.esi, 0x837624u);  // 0029EE8E mov dword ptr [esi], 0x837624
    W32(c.esi + 0x4u, 0x0u);  // 0029EE94 mov dword ptr [esi+0x04], 0x00
    return Ret(c);  // 0029EE9B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029EE30) { decomp::exact::FxSoundComponent_Dtor(ctx); }

// the component in ecx, the flags on the stack (ret 4); the component in eax
DECOMP_FUNC(00024320) {
    decomp::FxSoundComponent_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.eax = ctx.ecx;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00024350) {
    decomp::FxParticleComponent_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.eax = ctx.ecx;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000243A0) {
    decomp::FxShakeRumbleComponent_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.eax = ctx.ecx;
    ctx.esp += 4 + 4;
}

// the entity in eax
DECOMP_FUNC(0029B7F0) {
    decomp::Entity_EndSoundNotify(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the handle's address in eax; the DObj in eax
DECOMP_FUNC(000244C0) {
    ctx.eax = decomp::DObjHandle_Resolve(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the shake in ecx, the first amplitude in xmm0, the second on the stack (ret 4)
DECOMP_FUNC(002AE740) {
    decomp::CameraShake_SetAmplitude(ctx.ecx, ctx.xmm[0].f[0], decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the string in esi, the format and its arguments on the stack; the string in eax
namespace decomp::exact {
// a 32-byte string (esi) formatted (vsprintf 0x1eea95 with the caller's arguments), its length kept in its last byte
static void FixedStr32_Format(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000244F0 mov ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 000244F4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 000244F8 push eax
    Push(c, c.ecx);  // 000244F9 push ecx
    Push(c, c.esi);  // 000244FA push esi
    W8(c.esi + 0x1Fu, uint8_t(0x0u));  // 000244FB mov byte ptr [esi+0x1F], 0x00
    W8(c.esi, uint8_t(0x0u));  // 000244FF mov byte ptr [esi], 0x00
    CallAt(c, 0x001EEA95, 0x00024507);  // 00024502 call 0x001EEA95
    c.eax = c.esi;  // 00024507 mov eax, esi
    c.esp = c.esp + 0xCu;  // 00024509 add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 0002450C lea edx, [eax+0x01]
loc_00024510:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00024510 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00024512 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00024510;  // 00024515 jnz 0x00024510
    c.eax = c.eax - c.edx;  // 00024517 sub eax, edx
    W8(c.esi + 0x1Fu, uint8_t((c.eax & 0xFF)));  // 00024519 mov byte ptr [esi+0x1F], al
    c.eax = c.esi;  // 0002451C mov eax, esi
    return Ret(c);  // 0002451E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000244F0) { decomp::exact::FixedStr32_Format(ctx); }

DECOMP_FUNC(00236AA0) {
    ctx.eax = decomp::FX_FreeAllEffectLights();
    decomp::ReturnCdecl(ctx);
}

// the set in edx; the slot in eax
DECOMP_FUNC(002A7F70) {
    ctx.eax = decomp::CameraShake_AllocSlot(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the description in esi; the description in eax
DECOMP_FUNC(000146A0) {
    ctx.eax = decomp::ShakeRumbleDesc_Init(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the list in ecx
DECOMP_FUNC(00095060) {
    ctx.eax = decomp::FxSystemList_UpdateBounds(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the count and the alignment on the stack; the array in eax
DECOMP_FUNC(00095F20) {
    ctx.eax = decomp::FxSystem_AllocArray(int32_t(decomp::Arg(ctx, 0)), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the count on the stack
DECOMP_FUNC(000951C0) {
    ctx.eax = decomp::FxSystemPool_Init(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the pool in ecx
DECOMP_FUNC(00095F80) {
    ctx.eax = decomp::FxSystemPool_Destroy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the system in ecx, the argument on the stack (ret 4)
DECOMP_FUNC(00094F60) {
    const uint32_t system = ctx.ecx;
    ctx.eax = decomp::FxSystem_Draw(system, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list in ecx
DECOMP_FUNC(00095300) {
    ctx.eax = decomp::FxSystemList_DestroyAll(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A1580) {
    decomp::apsActionAngularDrag_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                       decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A1B60) {
    decomp::apsActionPositionMove_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                        decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A16B0) {
    decomp::apsActionUVFrame_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                   decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the effect on the stack, the position in esi
DECOMP_FUNC(00241200) {
    ctx.eax = decomp::FX_PlayEffectAt(decomp::Arg(ctx, 0), ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the table in esi, the name on the stack (ret 4); the entry in eax
DECOMP_FUNC(00023640) {
    ctx.eax = decomp::FXTriggerTable_Find(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list in ecx, the emitter and an argument on the stack (ret 8)
DECOMP_FUNC(0009F350) {
    const uint32_t emitter = decomp::Arg(ctx, 0), arg = decomp::Arg(ctx, 1);
    ctx.eax = decomp::FxEmitterList_Remove(ctx.ecx, emitter, arg);
    ctx.esp += 4 + 8;
}

// the rumble in edx, the id on the stack (ret 4), the scale in xmm0
DECOMP_FUNC(00298BA0) {
    ctx.eax = decomp::Rumble_SetScale(ctx.edx, decomp::Arg(ctx, 0), ctx.xmm[0].u[0]);
    ctx.esp += 4 + 4;
}

// the emitter in ecx, the origin on the stack (ret 4)
DECOMP_FUNC(00097340) {
    ctx.eax = decomp::FxEmitter_SetOrigin(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list in ecx, the id in eax
DECOMP_FUNC(00296AB0) {
    ctx.eax = decomp::FX_StopEffectById(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the list in esi
DECOMP_FUNC(00296C90) {
    ctx.eax = decomp::FX_PruneComponents(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the list in esi, the id on the stack (ret 4)
DECOMP_FUNC(0029B620) {
    ctx.eax = decomp::FX_FreeEffectsById(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the definition and an argument on the stack; the system in eax
DECOMP_FUNC(00095670) {
    ctx.eax = decomp::apsEffect_Create(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the set in ecx
DECOMP_FUNC(0009BFF0) {
    ctx.eax = decomp::apsPoolSet_Clear(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in ecx, the element on the stack (ret 4)
DECOMP_FUNC(0009CB00) {
    ctx.eax = decomp::apsElementList_Add(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the pool in ecx; the count, slot size and base on the stack (ret 0xc); eax the table
DECOMP_FUNC(0009B9D0) {
    ctx.eax = decomp::apsMemoryPool_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// the effect on the stack; the one to evict in eax
namespace decomp::exact {
// an effect to evict for a new one (its priority +0x68): from the newest of the live effects (0x988804, count
// 0x98880c) back to the oldest (none when there is one), the first whose definition's priority (+0x50 >> 25) is
// above it and which may be evicted (bit 0x1000000); 0 when one of no higher priority comes first
static void FX_FindEvictableEffect(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x98880Cu);  // 00236B40 mov eax, [0x0098880C]
    ua = c.eax;
    Push(c, c.ebx);  // 00236B47 push ebx
    c.ebx = R32(0x988804u);  // 00236B48 mov ebx, [0x00988804]
    if (ua == 0) goto loc_00236B96;  // 00236B4E jz 0x00236B96
    c.edx = c.ebx + c.eax * 4 - 0x4u;  // 00236B50 lea edx, [ebx+eax*4-0x04]
    if (c.edx == c.ebx) goto loc_00236B96;  // 00236B56 jz 0x00236B96
    c.eax = R32(c.esp + 0x8u);  // 00236B58 mov eax, [esp+0x08]
    Push(c, c.ebp);  // 00236B5C push ebp
    Push(c, c.esi);  // 00236B5D push esi
    Push(c, c.edi);  // 00236B5E push edi
    c.edi = R32(c.eax + 0x68u);  // 00236B5F mov edi, [eax+0x68]
    c.eax = 0u;  // 00236B62 xor eax, eax
loc_00236B64:
    c.esi = R32(c.edx);  // 00236B64 mov esi, [edx]
    c.ecx = R32(c.esi + 0x4u);  // 00236B66 mov ecx, [esi+0x04]
    if (c.ecx != 0) {  // 00236B6B jz 0x00236B81
        c.ecx = R32(c.ecx + 0x50u);  // 00236B6D mov ecx, [ecx+0x50]
        c.ebp = c.ecx;  // 00236B70 mov ebp, ecx
        c.ebp = c.ebp >> 25u;  // 00236B72 shr ebp, 0x19
        if (int32_t(c.ebp) <= int32_t(c.edi)) goto loc_00236B91;  // 00236B77 jle 0x00236B91
        if ((c.ecx & 0x1000000u) != 0) goto loc_00236B8F;  // 00236B7F jnz 0x00236B8F
    }
    c.ecx = c.edx;  // 00236B81 mov ecx, edx
    c.edx = c.edx - 0x4u;  // 00236B83 sub edx, 0x04
    if (c.ecx != c.ebx) goto loc_00236B64;  // 00236B88 jnz 0x00236B64
    c.edi = Pop(c);  // 00236B8A pop edi
    c.esi = Pop(c);  // 00236B8B pop esi
    c.ebp = Pop(c);  // 00236B8C pop ebp
    c.ebx = Pop(c);  // 00236B8D pop ebx
    return Ret(c);  // 00236B8E ret
loc_00236B8F:
    c.eax = c.esi;  // 00236B8F mov eax, esi
loc_00236B91:
    c.edi = Pop(c);  // 00236B91 pop edi
    c.esi = Pop(c);  // 00236B92 pop esi
    c.ebp = Pop(c);  // 00236B93 pop ebp
    c.ebx = Pop(c);  // 00236B94 pop ebx
    return Ret(c);  // 00236B95 ret
loc_00236B96:
    c.eax = 0u;  // 00236B96 xor eax, eax
    c.ebx = Pop(c);  // 00236B98 pop ebx
    return Ret(c);  // 00236B99 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00236B40) { decomp::exact::FX_FindEvictableEffect(ctx); }

// the effect on the stack (ret 4)
DECOMP_FUNC(00296D10) {
    ctx.eax = decomp::FX_FreeEffectComponents(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0023B6D0) {
    ctx.eax = decomp::FX_ClearEffects();
    decomp::ReturnCdecl(ctx);
}

// the list in esi
DECOMP_FUNC(0029B860) {
    ctx.eax = decomp::FX_FreeAllEffects(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the system in ecx; 1 when finished
DECOMP_FUNC(00094EF0) {
    ctx.eax = decomp::FxSystem_IsFinished(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the record in esi, the fade in xmm1, seven arguments on the stack (the last a script string; ret 0x1c)
DECOMP_FUNC(00024110) {
    ctx.eax = decomp::ShakeRumbleRecord_Init(ctx.esi, ctx.esp + 4, ctx.xmm[1].f[0]);
    ctx.esp += 4 + 0x1C;
}

// the choice in eax; the flags in eax
DECOMP_FUNC(002990D0) {
    ctx.eax = decomp::ParamChoice_GetFlags(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the view in ecx
DECOMP_FUNC(00094750) {
    ctx.eax = decomp::FxView_Reset(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in ecx, four arguments on the stack (ret 0x10); the emitter in eax
DECOMP_FUNC(0009F2D0) {
    ctx.eax = decomp::FxEmitterList_Add(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                        decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the list in edi, the argument on the stack (ret 4)
DECOMP_FUNC(00296C00) {
    ctx.eax = decomp::FX_UpdateFadingComponents(ctx.edi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the component in ecx, the parent on the stack (ret 4)
DECOMP_FUNC(0029B010) {
    ctx.eax = decomp::FxSoundComponent_SetParent(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the emitter in ecx, the matrix on the stack (ret 4)
namespace decomp::exact {
// an emitter's (ecx) matrix (16 floats at +0x10) set from the argument, its old origin (+0x40) moved to +0x50, or
// the new one (+0x30 of the matrix) there too when +0x50 still holds the unset marker 0x7c5330
static void FxEmitter_SetMatrix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000972C0 push ebp
    c.ebp = c.esp;  // 000972C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000972C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x8u;  // 000972C6 sub esp, 0x08
    { uint32_t ea = (uint32_t)(0x7C5330u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000972C9 movaps xmm0, [0x007C5330]
    { uint32_t ea = (uint32_t)(c.ecx + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000972D0 movaps xmm1, [ecx+0x50]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 0); }  // 000972D4 cmpps xmm1, xmm0, 0x00
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000972D8 movmskps eax, xmm1
    Push(c, c.esi);  // 000972DB push esi
    c.esi = R32(c.ebp + 0x8u);  // 000972DC mov esi, [ebp+0x08]
    c.eax = c.eax & 0x7u;  // 000972DF and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    Push(c, c.edi);  // 000972E4 push edi
    if (ua == ub) {  // 000972E5 jnz 0x00097313
        c.edx = c.esi + 0x30u;  // 000972E7 lea edx, [esi+0x30]
        c.eax = R32(c.edx);  // 000972EA mov eax, [edx]
        W32(c.ecx + 0x50u, c.eax);  // 000972EC mov [ecx+0x50], eax
        c.eax = R32(c.edx + 0x4u);  // 000972EF mov eax, [edx+0x04]
        W32(c.ecx + 0x54u, c.eax);  // 000972F2 mov [ecx+0x54], eax
        c.eax = R32(c.edx + 0x8u);  // 000972F5 mov eax, [edx+0x08]
        W32(c.ecx + 0x58u, c.eax);  // 000972F8 mov [ecx+0x58], eax
        c.edx = R32(c.edx + 0xCu);  // 000972FB mov edx, [edx+0x0C]
        W32(c.ecx + 0x5Cu, c.edx);  // 000972FE mov [ecx+0x5C], edx
        c.edi = c.ecx + 0x10u;  // 00097301 lea edi, [ecx+0x10]
        c.ecx = 0x10u;  // 00097304 mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 00097309 rep movsd
        c.edi = Pop(c);  // 0009730B pop edi
        c.esi = Pop(c);  // 0009730C pop esi
        c.esp = c.ebp;  // 0009730D mov esp, ebp
        c.ebp = Pop(c);  // 0009730F pop ebp
        return Ret(c, 0x4);  // 00097310 ret 0x04
    }
    c.eax = c.ecx + 0x40u;  // 00097313 lea eax, [ecx+0x40]
    c.edx = R32(c.eax);  // 00097316 mov edx, [eax]
    W32(c.ecx + 0x50u, c.edx);  // 00097318 mov [ecx+0x50], edx
    c.edx = R32(c.eax + 0x4u);  // 0009731B mov edx, [eax+0x04]
    W32(c.ecx + 0x54u, c.edx);  // 0009731E mov [ecx+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 00097321 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00097324 mov eax, [eax+0x0C]
    W32(c.ecx + 0x58u, c.edx);  // 00097327 mov [ecx+0x58], edx
    W32(c.ecx + 0x5Cu, c.eax);  // 0009732A mov [ecx+0x5C], eax
    c.edi = c.ecx + 0x10u;  // 0009732D lea edi, [ecx+0x10]
    c.ecx = 0x10u;  // 00097330 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 00097335 rep movsd
    c.edi = Pop(c);  // 00097337 pop edi
    c.esi = Pop(c);  // 00097338 pop esi
    c.esp = c.ebp;  // 00097339 mov esp, ebp
    c.ebp = Pop(c);  // 0009733B pop ebp
    return Ret(c, 0x4);  // 0009733C ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000972C0) { decomp::exact::FxEmitter_SetMatrix(ctx); }

// the list, the id and the value on the stack (ret 0xc): each matching effect's components' +0x14
DECOMP_FUNC(00296B00) {
    ctx.eax = decomp::FX_CallComponentsById(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x14, decomp::Arg(ctx, 2), 0,
                                            false);
    ctx.esp += 4 + 0xC;
}

// the box in ecx; the radius on the x87 stack
DECOMP_FUNC(00095D60) {
    decomp::FxBox_Radius(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A14D0) {
    decomp::VectorDrag(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5),
                       0x97);
    ctx.esp += 4 + 0x18;
}

namespace decomp::exact {
static void VectorDrag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A1600 push ebp
    c.ebp = c.esp;  // 000A1601 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A1603 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 000A1606 sub esp, 0x18
    c.ecx = R32(c.ecx + 0x4u);  // 000A1609 mov ecx, [ecx+0x04]
    c.eax = R32(c.ebp + 0x10u);  // 000A160C mov eax, [ebp+0x10]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 000A160F movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0x1Cu);  // 000A1614 mulss xmm0, [ebp+0x1C]
    c.ecx = uint32_t(R8(c.eax + 0x9Au));  // 000A1619 movzx ecx, byte ptr [eax+0x9A]
    c.edx = R32(c.eax + 0x88u);  // 000A1620 mov edx, [eax+0x88]
    c.xmm[1] = X86Xmm{};  // 000A1626 xorps xmm1, xmm1
    c.eax = R32(c.ebp + 0x8u);  // 000A1629 mov eax, [ebp+0x08]
    LoadSS(c, 2, R32(0x83EB20u));  // 000A162C movss xmm2, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A1634 subss xmm1, xmm0
    Push(c, c.esi);  // 000A1638 push esi
    c.esi = R32(c.ebp + 0xCu);  // 000A1639 mov esi, [ebp+0x0C]
    c.xmm[0] = c.xmm[1];  // 000A163C movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x7C90B8u);  // 000A163F mulss xmm0, [0x007C90B8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 000A1647 addss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000A164F mulss xmm0, xmm1
    c.eax = c.eax + c.ecx;  // 000A1653 add eax, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A1655 addss xmm0, xmm2
    c.ecx = c.ecx + c.esi;  // 000A1659 add ecx, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000A165D mulss xmm0, xmm1
    Push(c, c.edi);  // 000A1661 push edi
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A1662 addss xmm0, xmm2
    if (ua == ub) goto loc_000A169F;  // 000A1666 jz 0x000A169F
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000A1668 movss xmm1, dword ptr [esp+0x1C]
    c.xmm[2].u[0] = c.xmm[0].u[0];  // 000A166E movss xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000A1672 shufps xmm2, xmm2, 0x00
loc_000A1676:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A1676 movups xmm0, [eax]
    c.esi = c.esp + 0x10u;  // 000A1679 lea esi, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A167D mulps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A1680 movups [esi], xmm0
    c.edi = R32(c.esp + 0x10u);  // 000A1683 mov edi, [esp+0x10]
    c.esi = c.eax;  // 000A1687 mov esi, eax
    W32(c.esi, c.edi);  // 000A1689 mov [esi], edi
    c.edi = R32(c.esp + 0x14u);  // 000A168B mov edi, [esp+0x14]
    W32(c.esi + 0x4u, c.edi);  // 000A168F mov [esi+0x04], edi
    c.edi = R32(c.esp + 0x18u);  // 000A1692 mov edi, [esp+0x18]
    c.eax = c.eax + c.edx;  // 000A1696 add eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x8u, c.edi);  // 000A169A mov [esi+0x08], edi
    if (ua != ub) goto loc_000A1676;  // 000A169D jnz 0x000A1676
loc_000A169F:
    c.edi = Pop(c);  // 000A169F pop edi
    c.esi = Pop(c);  // 000A16A0 pop esi
    c.esp = c.ebp;  // 000A16A1 mov esp, ebp
    c.ebp = Pop(c);  // 000A16A3 pop ebp
    return Ret(c, 0x18);  // 000A16A4 ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A1600) { decomp::exact::VectorDrag(ctx); }

// the emitter in ecx; where the block and its end go and the time on the stack (ret 0xc)
namespace decomp::exact {
// an emitter's (ecx) particles opened for an update: none (0) when it has no block (+0xbc); else the block and its
// end (count +0xc0 times the stride +0x88) given back and kept in 0x909ec8/0x909ecc with the time (0x909ed0), the
// bounds start (0x909ee0: 0x7c5000 four times, then that xor 0x7c52d0) and the kill queue (0x909ed4) reset
static void FxEmitter_BeginParticles(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00097200 push ebp
    c.ebp = c.esp;  // 00097201 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00097203 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 00097206 sub esp, 0x28
    c.eax = R32(c.ecx + 0xBCu);  // 00097209 mov eax, [ecx+0xBC]
    ua = c.eax;
    Push(c, c.esi);  // 00097211 push esi
    Push(c, c.edi);  // 00097212 push edi
    if (ua == 0) {  // 00097213 jnz 0x0009721F
        c.eax = 0u;  // 00097215 xor eax, eax
        c.edi = Pop(c);  // 00097217 pop edi
        c.esi = Pop(c);  // 00097218 pop esi
        c.esp = c.ebp;  // 00097219 mov esp, ebp
        c.ebp = Pop(c);  // 0009721B pop ebp
        return Ret(c, 0xC);  // 0009721C ret 0x0C
    }
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0009721F movss xmm0, dword ptr [ebp+0x10]
    c.edx = R32(c.ebp + 0x8u);  // 00097224 mov edx, [ebp+0x08]
    W32(0x909ED0u, c.xmm[0].u[0]);  // 00097227 movss [0x00909ED0], xmm0
    c.eax = R32(c.ecx + 0xBCu);  // 0009722F mov eax, [ecx+0xBC]
    LoadSS(c, 0, R32(0x7C5000u));  // 00097235 movss xmm0, dword ptr [0x007C5000]
    W32(c.edx, c.eax);  // 0009723D mov [edx], eax
    W32(0x909EC8u, c.eax);  // 0009723F mov [0x00909EC8], eax
    c.eax = R32(c.ecx + 0xC0u);  // 00097244 mov eax, [ecx+0xC0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ecx + 0x88u)));  // 0009724A imul eax, [ecx+0x88]
    c.ecx = R32(c.edx);  // 00097251 mov ecx, [edx]
    c.edx = R32(c.ebp + 0xCu);  // 00097253 mov edx, [ebp+0x0C]
    c.eax = c.eax + c.ecx;  // 00097256 add eax, ecx
    W32(c.edx, c.eax);  // 00097258 mov [edx], eax
    { uint32_t ea = (uint32_t)(0x7C52D0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009725A movaps xmm1, [0x007C52D0]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00097261 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00097267 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0009726D movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00097273 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00097279 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 0009727E xorps xmm1, xmm0
    c.ecx = 0x8u;  // 00097281 mov ecx, 0x08
    c.esi = c.esp + 0x10u;  // 00097286 lea esi, [esp+0x10]
    c.edi = 0x909EE0u;  // 0009728A mov edi, 0x909EE0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009728F movaps [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097294 movaps [esp+0x20], xmm1
    x86_rep_movs(c, kernel::g_base, 4);  // 00097299 rep movsd
    c.edi = Pop(c);  // 0009729B pop edi
    W32(0x909ECCu, c.eax);  // 0009729C mov [0x00909ECC], eax
    W32(0x909ED4u, 0x0u);  // 000972A1 mov dword ptr [0x00909ED4], 0x00
    c.eax = 0x1u;  // 000972AB mov eax, 0x01
    c.esi = Pop(c);  // 000972B0 pop esi
    c.esp = c.ebp;  // 000972B1 mov esp, ebp
    c.ebp = Pop(c);  // 000972B3 pop ebp
    return Ret(c, 0xC);  // 000972B4 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(00097200) { decomp::exact::FxEmitter_BeginParticles(ctx); }

// the component in edx, out in eax
DECOMP_FUNC(0029B0F0) {
    ctx.eax = decomp::FxComponent_GetPosition(ctx.edx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
namespace decomp::exact {
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// a trajectory action (ecx: its params +4 → +8, +0xc): each particle from `begin` to `end` (the stride the data's
// +0x88) moves along its trajectory. Its handle (byte +0xa3) is made by the callback 0x909940 when it has none
// (with the param +8; its speed, byte +0xa4, then +0xc), its distance (byte +0xa5) advanced by speed times the time,
// and 0xa2900 gives the distance it reached, the segment's length and the segment's two ends; the particle is
// killed (0x971d0) when that fails. Otherwise its position becomes the point that far along the segment and its
// angle (byte +0x92) the direction of the segment in the x/y plane: an arcsine from a polynomial (the square root
// one on the x87 for the larger half), folded into the quadrant and scaled by 0x909984.
static void apsActionTrajectory_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000A2AA0 push ebp
    c.ebp = c.esp;  // 000A2AA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A2AA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 000A2AA6 sub esp, 0xA4
    c.eax = R32(0x909940u);  // 000A2AAC mov eax, [0x00909940]
    LoadSS(c, 0, R32(0x909984u));  // 000A2AB1 movss xmm0, dword ptr [0x00909984]
    Push(c, c.ebx);  // 000A2AB9 push ebx
    Push(c, c.esi);  // 000A2ABA push esi
    c.esi = R32(c.ebp + 0xCu);  // 000A2ABB mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 000A2ABE push edi
    c.edi = R32(c.ebp + 0x10u);  // 000A2ABF mov edi, [ebp+0x10]
    c.edx = uint32_t(R8(c.edi + 0x92u));  // 000A2AC2 movzx edx, byte ptr [edi+0x92]
    c.ebx = uint32_t(R8(c.edi + 0xA4u));  // 000A2AC9 movzx ebx, byte ptr [edi+0xA4]
    W32(c.esp + 0x28u, c.eax);  // 000A2AD0 mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0x4u);  // 000A2AD4 mov eax, [ecx+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000A2AD7 mov [esp+0x30], ecx
    c.ecx = R32(c.edi + 0x88u);  // 000A2ADB mov ecx, [edi+0x88]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000A2AE1 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 000A2AE7 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 000A2AEC mov [esp+0x24], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000A2AF0 mov ecx, [ebp+0x08]
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000A2AF5 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A2AFB movss xmm0, dword ptr [eax+0x0C]
    c.eax = uint32_t(R8(c.edi + 0xA3u));  // 000A2B00 movzx eax, byte ptr [edi+0xA3]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 000A2B07 movss [esp+0x38], xmm0
    W32(c.esp + 0x10u, c.ecx);  // 000A2B0D mov [esp+0x10], ecx
    if (ua == ub) goto loc_000A2E35;  // 000A2B11 jz 0x000A2E35
    c.esi = c.eax + c.ecx * 1;  // 000A2B17 lea esi, [eax+ecx*1]
    c.ecx = uint32_t(R8(c.edi + 0xA5u));  // 000A2B1A movzx ecx, byte ptr [edi+0xA5]
    c.ecx = c.ecx - c.eax;  // 000A2B21 sub ecx, eax
    W32(c.esp + 0x14u, c.ecx);  // 000A2B23 mov [esp+0x14], ecx
    c.edx = c.edx - c.eax;  // 000A2B27 sub edx, eax
    c.ecx = 0xCu;  // 000A2B29 mov ecx, 0x0C
    c.ebx = c.ebx - c.eax;  // 000A2B2E sub ebx, eax
    c.ecx = c.ecx - c.eax;  // 000A2B30 sub ecx, eax
    W32(c.esp + 0x2Cu, c.edx);  // 000A2B32 mov [esp+0x2C], edx
    W32(c.esp + 0x34u, c.ecx);  // 000A2B36 mov [esp+0x34], ecx
    c.ebx = c.ebx;  // 000A2B3A lea ebx, [ebx]
loc_000A2B40:
    c.eax = R32(c.esi);  // 000A2B40 mov eax, [esi]
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 000A2B44 mov [esp+0x0C], eax
    if (ua == 0) {  // 000A2B48 jnz 0x000A2B79
        c.eax = R32(c.esp + 0x28u);  // 000A2B4A mov eax, [esp+0x28]
        if (c.eax == 0) goto loc_000A2E1C;  // 000A2B50 jz 0x000A2E1C
        c.edx = R32(c.esp + 0x3Cu);  // 000A2B56 mov edx, [esp+0x3C]
        Push(c, c.edx);  // 000A2B5A push edx
        CallAt(c, c.eax, 0x000A2B5D);  // 000A2B5B call eax
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 000A2B5D movss xmm0, dword ptr [esp+0x3C]
        c.esp = c.esp + 0x4u;  // 000A2B63 add esp, 0x04
        ua = c.eax;
        W32(c.esi, c.eax);  // 000A2B68 mov [esi], eax
        W32(c.esp + 0xCu, c.eax);  // 000A2B6A mov [esp+0x0C], eax
        W32(c.ebx + c.esi * 1, c.xmm[0].u[0]);  // 000A2B6E movss [ebx+esi*1], xmm0
        if (ua == 0) goto loc_000A2E1C;  // 000A2B73 jz 0x000A2E1C
    }
    LoadSS(c, 0, R32(c.ebx + c.esi * 1));  // 000A2B79 movss xmm0, dword ptr [ebx+esi*1]
    c.eax = R32(c.esp + 0x14u);  // 000A2B7E mov eax, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0x1Cu);  // 000A2B82 mulss xmm0, [ebp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + c.esi * 1);  // 000A2B87 addss xmm0, [eax+esi*1]
    c.xmm[7] = X86Xmm{};  // 000A2B8C xorps xmm7, xmm7
    c.ecx = c.esp + 0x90u;  // 000A2B8F lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 000A2B96 push ecx
    c.edx = c.esp + 0x74u;  // 000A2B97 lea edx, [esp+0x74]
    Push(c, c.edx);  // 000A2B9B push edx
    c.eax = c.esp + 0x24u;  // 000A2B9C lea eax, [esp+0x24]
    Push(c, c.eax);  // 000A2BA0 push eax
    c.ecx = c.esp + 0x24u;  // 000A2BA1 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 000A2BA5 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 000A2BA6 mov ecx, [esp+0x40]
    c.edx = c.esp + 0x1Cu;  // 000A2BAA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 000A2BAE push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000A2BAF movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[7].u[0]);  // 000A2BB5 movss [esp+0x30], xmm7
    CallAt(c, 0x000A2900, 0x000A2BC0);  // 000A2BBB call 0x000A2900
    ua = c.eax;
    c.eax = R32(c.esp + 0x14u);  // 000A2BC2 mov eax, [esp+0x14]
    if (ua == 0) {  // 000A2BC6 jnz 0x000A2BE4
        c.ecx = R32(c.esp + 0x10u);  // 000A2BC8 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 000A2BCC push ecx
        W32(c.esi, 0x0u);  // 000A2BCD mov dword ptr [esi], 0x00
        c.ecx = c.edi;  // 000A2BD3 mov ecx, edi
        W32(c.eax + c.esi * 1, c.xmm[7].u[0]);  // 000A2BD5 movss [eax+esi*1], xmm7
        CallAt(c, 0x000971D0, 0x000A2BDF);  // 000A2BDA call 0x000971D0
        goto loc_000A2E1C;  // 000A2BDF jmp 0x000A2E1C
    }
    c.edx = R32(c.esp + 0xCu);  // 000A2BE4 mov edx, [esp+0x0C]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 000A2BE8 movss xmm1, dword ptr [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A2BEE movaps xmm2, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2BF3 movaps xmm0, [esp+0x90]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A2BFB subps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2BFE movaps [esp+0x40], xmm0
    W32(c.esi, c.edx);  // 000A2C03 mov [esi], edx
    W32(c.eax + c.esi * 1, c.xmm[1].u[0]);  // 000A2C05 movss [eax+esi*1], xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x1Cu);  // 000A2C0A divss xmm1, [esp+0x1C]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 000A2C10 movss xmm1, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A2C14 shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A2C18 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000A2C1B addps xmm2, xmm0
    W32(c.esp + 0x48u, c.xmm[7].u[0]);  // 000A2C1E movss [esp+0x48], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A2C24 movaps xmm1, [esp+0x40]
    c.xmm[5] = c.xmm[2];  // 000A2C29 movaps xmm5, xmm2
    c.xmm[0] = c.xmm[1];  // 000A2C2C movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A2C2F mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A2C32 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000A2C35 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A2C38 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A2C3C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A2C40 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2C44 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2C48 movaps [esp+0x80], xmm0
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 000A2C50 movss xmm2, dword ptr [esp+0x80]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[7].f[0]));  // 000A2C5C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A2C60 jnp 0x000A2CB6
        { uint32_t ea = (uint32_t)(0x7C8BA0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A2C62 movaps xmm2, [0x007C8BA0]
        { uint32_t ea = (uint32_t)(0x7C8BF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A2C69 movaps xmm3, [0x007C8BF0]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000A2C70 andnps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A2C73 movaps [esp+0x60], xmm2
        { float a = c.xmm[0].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A2C78 rsqrtss xmm0, xmm2
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 000A2C7C movss [esp+0x60], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2C82 movaps xmm0, [esp+0x60]
        c.xmm[4] = c.xmm[0];  // 000A2C87 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 000A2C8A mulss xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 000A2C8E mulss xmm4, xmm2
        { uint32_t ea = (uint32_t)(0x7C8BE0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A2C92 movaps xmm2, [0x007C8BE0]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000A2C99 subss xmm2, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 000A2C9D mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000A2CA1 mulss xmm2, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A2CA5 movaps [esp+0xA0], xmm2
        c.eax = c.esp + 0xA0u;  // 000A2CAD lea eax, [esp+0xA0]
        goto loc_000A2CBB;  // 000A2CB4 jmp 0x000A2CBB
    }
    c.eax = 0x7C8C20u;  // 000A2CB6 mov eax, 0x7C8C20
loc_000A2CBB:
    c.ecx = R32(c.eax);  // 000A2CBB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A2CBD mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 000A2CC0 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A2CC4 mov ecx, [eax+0x08]
    W32(c.esp + 0x54u, c.edx);  // 000A2CC7 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0xCu);  // 000A2CCB mov edx, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 000A2CCE mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 000A2CD2 mov [esp+0x5C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2CD6 movaps xmm0, [esp+0x50]
    c.xmm[2] = c.xmm[0];  // 000A2CDB movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000A2CDE shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A2CE2 mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A2CE5 movaps [esp+0x40], xmm1
    x87_push(c, double(F(c.esp + 0x40u)));  // 000A2CEA fld [esp+0x40]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A2CEE fabs
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000A2CF0 fst [esp+0x0C]
    x87_push(c, double(F(0x83EB24u)));  // 000A2CF4 fld [0x0083EB24]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000A2CFA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000A2CFC fstp st0
    if (da > db) {  // 000A2CFE jbe 0x000A2D48
        LoadSS(c, 4, R32(c.esp + 0xCu));  // 000A2D00 movss xmm4, dword ptr [esp+0x0C]
        c.xmm[3] = c.xmm[4];  // 000A2D06 movaps xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 000A2D09 mulss xmm3, xmm4
        c.xmm[1] = c.xmm[4];  // 000A2D0D movaps xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000A2D10 mulss xmm1, xmm3
        c.xmm[2] = c.xmm[3];  // 000A2D14 movaps xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000A2D17 mulss xmm2, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE9Cu);  // 000A2D1B mulss xmm1, [0x0083EE9C]
        c.xmm[0] = c.xmm[2];  // 000A2D23 movaps xmm0, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 000A2D26 mulss xmm2, [0x0083EE98]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000A2D2E mulss xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE94u);  // 000A2D32 mulss xmm0, [0x0083EE94]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2D3A addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A2D3E addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000A2D42 addss xmm0, xmm4
        goto loc_000A2DB6;  // 000A2D46 jmp 0x000A2DB6
    }
    x87_push(c, double(F(0x83EB20u)));  // 000A2D48 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000A2D4E fsub [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A2D52 fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A2D58 fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A2D5A fsqrt
    FstpF(c, c.esp + 0xCu);  // 000A2D5C fstp [esp+0x0C]
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 000A2D60 movss xmm3, dword ptr [esp+0x0C]
    c.xmm[4] = c.xmm[3];  // 000A2D66 movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 000A2D69 mulss xmm4, xmm3
    c.xmm[1] = c.xmm[4];  // 000A2D6D movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000A2D70 mulss xmm1, xmm3
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 000A2D74 mulss xmm3, [0x0083EBA8]
    c.xmm[2] = c.xmm[1];  // 000A2D7C movaps xmm2, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE90u);  // 000A2D7F mulss xmm1, [0x0083EE90]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A2D87 mulss xmm2, xmm4
    c.xmm[0] = c.xmm[2];  // 000A2D8B movaps xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 000A2D8E mulss xmm2, [0x0083ED2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000A2D96 mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE8Cu);  // 000A2D9A mulss xmm0, [0x0083EE8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000A2DA2 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A2DA6 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000A2DAA subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EE88u);  // 000A2DAE addss xmm0, [0x0083EE88]
loc_000A2DB6:
    if (c.xmm[7].f[0] > F(c.esp + 0x40u)) {  // 000A2DBB jbe 0x000A2DC6
        c.xmm[1] = c.xmm[7];  // 000A2DBD movaps xmm1, xmm7
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A2DC0 subss xmm1, xmm0
        goto loc_000A2DC9;  // 000A2DC4 jmp 0x000A2DC9
    }
    c.xmm[1] = c.xmm[0];  // 000A2DC6 movaps xmm1, xmm0
loc_000A2DC9:
    fa = c.xmm[7].f[0]; fb = F(c.esp + 0x44u);
    LoadSS(c, 0, R32(0x83ED0Cu));  // 000A2DCE movss xmm0, dword ptr [0x0083ED0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A2DD6 subss xmm0, xmm1
    if (fa > fb) {  // 000A2DDA jbe 0x000A2DEB
        LoadSS(c, 1, R32(0x83EDACu));  // 000A2DDC movss xmm1, dword ptr [0x0083EDAC]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A2DE4 subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 000A2DE8 movaps xmm0, xmm1
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x20u);  // 000A2DEB mulss xmm0, [esp+0x20]
    if (c.xmm[7].f[0] > c.xmm[0].f[0]) {  // 000A2DF4 jbe 0x000A2DFE
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EDACu);  // 000A2DF6 addss xmm0, [0x0083EDAC]
    }
    c.eax = R32(c.esp + 0x2Cu);  // 000A2DFE mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x10u);  // 000A2E02 mov ecx, [esp+0x10]
    W32(c.eax + c.esi * 1, c.xmm[0].u[0]);  // 000A2E06 movss [eax+esi*1], xmm0
    c.eax = R32(c.esp + 0x34u);  // 000A2E0B mov eax, [esp+0x34]
    LoadSS(c, 0, R32(c.eax + c.esi * 1));  // 000A2E0F movss xmm0, dword ptr [eax+esi*1]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 000A2E14 movups [ecx], xmm5
    W32(c.eax + c.esi * 1, c.xmm[0].u[0]);  // 000A2E17 movss [eax+esi*1], xmm0
loc_000A2E1C:
    c.ecx = R32(c.esp + 0x24u);  // 000A2E1C mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x10u);  // 000A2E20 mov eax, [esp+0x10]
    c.eax = c.eax + c.ecx;  // 000A2E24 add eax, ecx
    c.esi = c.esi + c.ecx;  // 000A2E26 add esi, ecx
    ua = c.eax; ub = R32(c.ebp + 0xCu);
    W32(c.esp + 0x10u, c.eax);  // 000A2E2B mov [esp+0x10], eax
    if (ua != ub) goto loc_000A2B40;  // 000A2E2F jnz 0x000A2B40
loc_000A2E35:
    c.edi = Pop(c);  // 000A2E35 pop edi
    c.esi = Pop(c);  // 000A2E36 pop esi
    c.ebx = Pop(c);  // 000A2E37 pop ebx
    c.esp = c.ebp;  // 000A2E38 mov esp, ebp
    c.ebp = Pop(c);  // 000A2E3A pop ebp
    return Ret(c, 0x18);  // 000A2E3B ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A2AA0) { decomp::exact::apsActionTrajectory_Apply(ctx); }

namespace decomp::exact {
// the live effects (0x988804) rebuilt from the effect handles (0x988ce8, count 0x988cf0): emptied (0x13970), then
// every handle with a system (+4) pushed (0x138c0, through a local) and the list sorted (0x238390 over 0..count-1);
// the redo flag 0x95f6e8 cleared, eax what it was
static void FX_SortEffects(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0023C300 push ecx
    c.eax = R32(0x988CF0u);  // 0023C301 mov eax, [0x00988CF0]
    Push(c, c.ebx);  // 0023C306 push ebx
    Push(c, c.ebp);  // 0023C307 push ebp
    Push(c, c.esi);  // 0023C308 push esi
    Push(c, c.edi);  // 0023C309 push edi
    c.edi = R32(0x988CE8u);  // 0023C30A mov edi, [0x00988CE8]
    c.ebx = 0u;  // 0023C310 xor ebx, ebx
    c.esi = 0x988804u;  // 0023C312 mov esi, 0x988804
    c.ebp = c.edi + c.eax * 4;  // 0023C317 lea ebp, [edi+eax*4]
    CallAt(c, 0x00013970, 0x0023C31F);  // 0023C31A call 0x00013970
    if (c.edi == c.ebp) goto loc_0023C34A;  // 0023C321 jz 0x0023C34A
loc_0023C323:
    c.eax = R32(c.edi);  // 0023C323 mov eax, [edi]
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 0023C327 mov [esp+0x10], eax
    if (ua == 0) goto loc_0023C343;  // 0023C32B jz 0x0023C343
    c.ecx = R32(c.eax + 0x4u);  // 0023C32D mov ecx, [eax+0x04]
    if (c.ecx == 0) goto loc_0023C343;  // 0023C332 jz 0x0023C343
    c.ecx = c.esp + 0x10u;  // 0023C334 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0023C338 push ecx
    c.esi = 0x988804u;  // 0023C339 mov esi, 0x988804
    CallAt(c, 0x000138C0, 0x0023C343);  // 0023C33E call 0x000138C0
loc_0023C343:
    c.edi = c.edi + 0x4u;  // 0023C343 add edi, 0x04
    if (c.edi != c.ebp) goto loc_0023C323;  // 0023C348 jnz 0x0023C323
loc_0023C34A:
    c.eax = R32(0x98880Cu);  // 0023C34A mov eax, [0x0098880C]
    ua = c.eax;
    c.edi = Pop(c);  // 0023C351 pop edi
    c.esi = Pop(c);  // 0023C352 pop esi
    c.ebp = Pop(c);  // 0023C353 pop ebp
    c.ebx = Pop(c);  // 0023C354 pop ebx
    if (ua != 0) {  // 0023C355 jz 0x0023C363
        c.eax = c.eax - 1u;  // 0023C357 dec eax
        Push(c, c.eax);  // 0023C358 push eax
        Push(c, 0x0u);  // 0023C359 push 0x00
        CallAt(c, 0x00238390, 0x0023C360);  // 0023C35B call 0x00238390
        c.esp = c.esp + 0x8u;  // 0023C360 add esp, 0x08
    }
    c.eax = R32(0x95F6E8u);  // 0023C363 mov eax, [0x0095F6E8]
    if (c.eax != 0) {  // 0023C36A jz 0x0023C376
        W32(0x95F6E8u, 0x0u);  // 0023C36C mov dword ptr [0x0095F6E8], 0x00
    }
    c.ecx = Pop(c);  // 0023C376 pop ecx
    return Ret(c);  // 0023C377 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023C300) { decomp::exact::FX_SortEffects(ctx); }

// the system in ecx; the key in eax
DECOMP_FUNC(00094FC0) {
    ctx.eax = decomp::FxSystem_UpdateSortKey(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in ecx, the time on the stack (ret 4)
DECOMP_FUNC(00095250) {
    ctx.eax = decomp::FxSystemList_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool in ecx, the owner on the stack (ret 4); the slot in eax
DECOMP_FUNC(0009BA90) {
    ctx.eax = decomp::apsMemoryPool_Alloc(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the array in ecx, the capacity on the stack (ret 4); 1 or 0 in eax
DECOMP_FUNC(00095A90) {
    ctx.eax = decomp::apsPtrArray_Reserve(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the slot in esi, the type in eax, the duration on the stack (ret 4)
namespace decomp::exact {
// a camera shake slot (esi) set up for a shake type (eax, looked up in 0x8d5138, 0x20 bytes each): two random
// phases (+0xc, +0x1c), both axes' kind 2, amplitude (+8 of the type) and frequency (+0xc), and its duration (+0x30)
// the argument, or the type's (+4) when that is 0x83eafc
static void CameraShake_InitSlot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.edi);  // 002AE780 push edi
    c.edi = 0x8D5138u;  // 002AE781 mov edi, 0x8D5138
loc_002AE786:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi)))));  // 002AE786 movsx ecx, word ptr [edi]
    if (c.ecx != c.eax) {  // 002AE78B jz 0x002AE792
        c.edi = c.edi + 0x20u;  // 002AE78D add edi, 0x20
        goto loc_002AE786;  // 002AE790 jmp 0x002AE786
    }
    CallAt(c, 0x001EFCC0, 0x002AE797);  // 002AE792 call 0x001EFCC0
    c.eax = c.eax & 0x80003FFFu;  // 002AE797 and eax, 0x80003FFF
    if (int32_t(c.eax) < 0) {  // 002AE79C jns 0x002AE7A5
        c.eax = c.eax - 1u;  // 002AE79E dec eax
        c.eax = c.eax | 0xFFFFC000u;  // 002AE79F or eax, 0xFFFFC000
        c.eax = c.eax + 1u;  // 002AE7A4 inc eax
    }
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002AE7A5 cvtsi2ss xmm0, eax
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002AE7A9 movss [esi+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002AE7AE movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x10u, 0x2u);  // 002AE7B6 mov dword ptr [esi+0x10], 0x02
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 002AE7BD movss [esi+0x14], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002AE7C2 movss [esi+0x18], xmm0
    c.edx = R32(c.edi + 0xCu);  // 002AE7C7 mov edx, [edi+0x0C]
    W32(c.esi + 0x18u, c.edx);  // 002AE7CA mov [esi+0x18], edx
    c.eax = R32(c.edi + 0x8u);  // 002AE7CD mov eax, [edi+0x08]
    W32(c.esi + 0x14u, c.eax);  // 002AE7D0 mov [esi+0x14], eax
    CallAt(c, 0x001EFCC0, 0x002AE7D8);  // 002AE7D3 call 0x001EFCC0
    c.eax = c.eax & 0x80003FFFu;  // 002AE7D8 and eax, 0x80003FFF
    if (int32_t(c.eax) < 0) {  // 002AE7DD jns 0x002AE7E6
        c.eax = c.eax - 1u;  // 002AE7DF dec eax
        c.eax = c.eax | 0xFFFFC000u;  // 002AE7E0 or eax, 0xFFFFC000
        c.eax = c.eax + 1u;  // 002AE7E5 inc eax
    }
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002AE7E6 cvtsi2ss xmm0, eax
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 002AE7EA movss [esi+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002AE7EF movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 002AE7F7 movss [esi+0x24], xmm0
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 002AE7FC movss [esi+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002AE801 movss xmm0, dword ptr [esp+0x08]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esi + 0x20u, 0x2u);  // 002AE80E mov dword ptr [esi+0x20], 0x02
    c.ecx = R32(c.edi + 0x8u);  // 002AE815 mov ecx, [edi+0x08]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002AE818 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esi + 0x24u, c.ecx);  // 002AE81C mov [esi+0x24], ecx
    c.edx = R32(c.edi + 0xCu);  // 002AE81F mov edx, [edi+0x0C]
    W32(c.esi + 0x28u, c.edx);  // 002AE822 mov [esi+0x28], edx
    if (EvenParity(ua & ub)) {  // 002AE825 jnp 0x002AE830
        W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 002AE827 movss [esi+0x30], xmm0
        c.edi = Pop(c);  // 002AE82C pop edi
        return Ret(c, 0x4);  // 002AE82D ret 0x04
    }
    c.eax = R32(c.edi + 0x4u);  // 002AE830 mov eax, [edi+0x04]
    W32(c.esi + 0x30u, c.eax);  // 002AE833 mov [esi+0x30], eax
    c.edi = Pop(c);  // 002AE836 pop edi
    return Ret(c, 0x4);  // 002AE837 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(002AE780) { decomp::exact::CameraShake_InitSlot(ctx); }

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A0F30) {
    decomp::apsActionAlphaFade_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A0FE0) {
    decomp::apsActionAlphaFadeInOut_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A1400) {
    decomp::apsActionMove_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

namespace decomp::exact {
// a spawn-on-death action (ecx: its params +4 → +8 the effect to spawn): on the step whose time is 0x7c90bc (the
// particles' last), each particle from `begin` to `end` spawns it (0x956e0 with the system 0x909998) at its
// position (copied to a 16-byte aligned local), with its spawn data (byte +0x91) when the data has flag 0x20 of
// +0x84
static void apsActionSpawnOnDeath_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A1850 push ebp
    c.ebp = c.esp;  // 000A1851 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A1853 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 000A1856 sub esp, 0x14
    LoadSS(c, 0, R32(c.ebp + 0x1Cu));  // 000A1859 movss xmm0, dword ptr [ebp+0x1C]
    fa = c.xmm[0].f[0]; fb = F(0x7C90BCu);
    c.edx = R32(c.ebp + 0x10u);  // 000A1865 mov edx, [ebp+0x10]
    Push(c, c.ebx);  // 000A1868 push ebx
    c.ebx = R32(c.edx + 0x88u);  // 000A1869 mov ebx, [edx+0x88]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 000A186F lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 000A1873 push esi
    Push(c, c.edi);  // 000A1874 push edi
    if (EvenParity(ua & ub)) goto loc_000A18DB;  // 000A1875 jp 0x000A18DB
    c.eax = R32(c.ecx + 0x4u);  // 000A1877 mov eax, [ecx+0x04]
    c.eax = R32(c.eax + 0x8u);  // 000A187A mov eax, [eax+0x08]
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 000A187F mov [esp+0x0C], eax
    if (ua == 0) goto loc_000A18DB;  // 000A1883 jz 0x000A18DB
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x84u)));  // 000A1885 mov cl, byte ptr [edx+0x84]
    c.edi = R32(c.ebp + 0x8u);  // 000A188B mov edi, [ebp+0x08]
    c.esi = 0u;  // 000A188E xor esi, esi
    if (((c.ecx & 0xFF) & 0x20u) != 0) {  // 000A1893 jz 0x000A189E
        c.esi = uint32_t(R8(c.edx + 0x91u));  // 000A1895 movzx esi, byte ptr [edx+0x91]
        c.esi = c.esi + c.edi;  // 000A189C add esi, edi
    }
    if (c.edi == R32(c.ebp + 0xCu)) goto loc_000A18DB;  // 000A18A1 jz 0x000A18DB
    goto loc_000A18B0;  // 000A18A3 jmp 0x000A18B0
loc_000A18A5:
    c.eax = R32(c.esp + 0xCu);  // 000A18A5 mov eax, [esp+0x0C]
    c.esp = c.esp;  // 000A18A9 lea esp, [esp]
loc_000A18B0:
    c.ecx = R32(0x909998u);  // 000A18B0 mov ecx, [0x00909998]
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A18B6 movups xmm0, [edi]
    Push(c, c.ecx);  // 000A18B9 push ecx
    Push(c, c.eax);  // 000A18BA push eax
    c.edx = c.esp + 0x18u;  // 000A18BB lea edx, [esp+0x18]
    Push(c, c.edx);  // 000A18BF push edx
    Push(c, c.esi);  // 000A18C0 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A18C1 movaps [esp+0x20], xmm0
    CallAt(c, 0x000956E0, 0x000A18CB);  // 000A18C6 call 0x000956E0
    c.esp = c.esp + 0x10u;  // 000A18CB add esp, 0x10
    c.edi = c.edi + c.ebx;  // 000A18CE add edi, ebx
    if (c.esi != 0) {  // 000A18D2 jz 0x000A18D6
        c.esi = c.esi + c.ebx;  // 000A18D4 add esi, ebx
    }
    if (c.edi != R32(c.ebp + 0xCu)) goto loc_000A18A5;  // 000A18D9 jnz 0x000A18A5
loc_000A18DB:
    c.edi = Pop(c);  // 000A18DB pop edi
    c.esi = Pop(c);  // 000A18DC pop esi
    c.ebx = Pop(c);  // 000A18DD pop ebx
    c.esp = c.ebp;  // 000A18DE mov esp, ebp
    c.ebp = Pop(c);  // 000A18E0 pop ebp
    return Ret(c, 0x18);  // 000A18E1 ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A1850) { decomp::exact::apsActionSpawnOnDeath_Apply(ctx); }

// begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A0970) {
    ctx.eax = decomp::apsActionLife_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A10A0) {
    decomp::apsActionRandomFadeInOut_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

// the component in esi; the falloff in xmm0
namespace decomp::exact {
// a shake/rumble component's (esi) falloff for the player (0x95f534 → +4, its origin +0x140): 1 inside its near
// distance (+0x44) and when it has no live entity (handle +0xc) or no proper range, falling to 0 at its far
// distance (+0x48), and 0 beyond (both compared with the squared distance); the result in xmm0
static void FxShakeRumble_GetFalloff(X86Context& c) {
    Push(c, c.ebp);  // 002A22D0 push ebp
    c.ebp = c.esp;  // 002A22D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002A22D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 002A22D6 sub esp, 0x10
    c.ecx = R32(c.esi + 0xCu);  // 002A22D9 mov ecx, [esi+0x0C]
    c.eax = c.ecx;  // 002A22DC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002A22DE and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002A23A1;  // 002A22E8 jnl 0x002A23A1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002A22EE mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002A22F5 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002A23A1;  // 002A22FA jnz 0x002A23A1
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002A2300 mov ecx, [eax*8+0x97A968]
    if (c.ecx == 0) goto loc_002A23A1;  // 002A2309 jz 0x002A23A1
    LoadSS(c, 1, R32(c.esi + 0x44u));  // 002A230F movss xmm1, dword ptr [esi+0x44]
    c.xmm[0] = X86Xmm{};  // 002A2314 xorps xmm0, xmm0
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002A23A1;  // 002A231A jbe 0x002A23A1
    LoadSS(c, 1, R32(c.esi + 0x48u));  // 002A2320 movss xmm1, dword ptr [esi+0x48]
    if (!(c.xmm[1].f[0] > F(c.esi + 0x44u))) goto loc_002A23A1;  // 002A2329 jbe 0x002A23A1
    c.eax = c.esp;  // 002A232B lea eax, [esp]
    c.ecx = c.esi;  // 002A232E mov ecx, esi
    CallAt(c, 0x0029AF30, 0x002A2335);  // 002A2330 call 0x0029AF30
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002A2335 movaps xmm2, [eax]
    c.eax = R32(0x95F534u);  // 002A2338 mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x4u);  // 002A233D mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.ecx + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002A2340 movaps xmm1, [ecx+0x140]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002A2347 subps xmm1, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002A234A mulps xmm1, xmm1
    c.xmm[2] = c.xmm[1];  // 002A234D movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 002A2350 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002A2353 shufps xmm2, xmm1, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002A2357 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 002A235B addss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 002A235F addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x44u));  // 002A2363 movss xmm2, dword ptr [esi+0x44]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002A2368 movaps [esp], xmm1
    LoadSS(c, 1, R32(c.esp));  // 002A236C movss xmm1, dword ptr [esp]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_002A23A1;  // 002A2374 jnbe 0x002A23A1
    LoadSS(c, 2, R32(c.esi + 0x48u));  // 002A2376 movss xmm2, dword ptr [esi+0x48]
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_002A23A9;  // 002A237E jbe 0x002A23A9
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x44u);  // 002A2380 subss xmm1, [esi+0x44]
    c.xmm[0] = c.xmm[2];  // 002A2385 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x44u);  // 002A2388 subss xmm0, [esi+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002A238D divss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002A2391 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002A2399 subss xmm0, xmm1
    c.esp = c.ebp;  // 002A239D mov esp, ebp
    c.ebp = Pop(c);  // 002A239F pop ebp
    return Ret(c);  // 002A23A0 ret
loc_002A23A1:
    LoadSS(c, 0, R32(0x83EB20u));  // 002A23A1 movss xmm0, dword ptr [0x0083EB20]
loc_002A23A9:
    c.esp = c.ebp;  // 002A23A9 mov esp, ebp
    c.ebp = Pop(c);  // 002A23AB pop ebp
    return Ret(c);  // 002A23AC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A22D0) { decomp::exact::FxShakeRumble_GetFalloff(ctx); }

// the effect on the stack, the axis in eax, the origin in ecx
namespace decomp::exact {
// an effect played with an axis (eax, three rows) at an origin (ecx): the rows and the origin made a 4x4 matrix in
// a 16-byte aligned local (each row's first value again in its fourth lane), then 0x23c040(effect, matrix, 0, 0,
// -1, 0); eax what that leaves
static void FX_PlayEffectWithAxis(X86Context& c) {
    Push(c, c.ebp);  // 0023D5A0 push ebp
    c.ebp = c.esp;  // 0023D5A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023D5A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x50u;  // 0023D5A6 sub esp, 0x50
    LoadSS(c, 0, R32(c.eax));  // 0023D5A9 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0023D5AD movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0023D5B2 movss xmm2, dword ptr [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0023D5B7 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0023D5BD movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 0023D5C3 movss xmm1, dword ptr [eax+0x14]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 0023D5C8 movss [esp+0x04], xmm2
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 0023D5CE movss xmm2, dword ptr [eax+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 0023D5D3 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023D5D8 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023D5DC movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 0023D5E1 movss xmm0, dword ptr [eax+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0023D5E6 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0023D5EC movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 0023D5F2 movss xmm1, dword ptr [eax+0x20]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 0023D5F7 movss [esp+0x04], xmm2
    LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 0023D5FD movss xmm2, dword ptr [eax+0x1C]
    W32(c.esp, c.xmm[0].u[0]);  // 0023D602 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023D607 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023D60B movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 0023D610 movss xmm0, dword ptr [eax+0x18]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0023D615 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0023D61B movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0023D621 movss xmm1, dword ptr [ecx+0x08]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 0023D626 movss [esp+0x04], xmm2
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0023D62C movss xmm2, dword ptr [ecx+0x04]
    W32(c.esp, c.xmm[0].u[0]);  // 0023D631 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023D636 movaps xmm0, [esp]
    Push(c, 0x0u);  // 0023D63A push 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023D63C movaps [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 0023D641 movss xmm0, dword ptr [ecx]
    Push(c, 0xFFFFFFFFu);  // 0023D645 push 0xFFFFFFFF
    Push(c, c.ecx);  // 0023D647 push ecx
    c.eax = c.esp;  // 0023D648 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0023D64A movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0023D650 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0023D656 movss [esp+0x10], xmm2
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0023D65C movss [esp+0x0C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023D662 movaps xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 0023D667 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 0023D668 mov ecx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023D66B movaps [esp+0x50], xmm0
    W32(c.eax, 0x0u);  // 0023D670 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0023D676 mov eax, esp
    W32(c.eax, 0x0u);  // 0023D678 mov dword ptr [eax], 0x00
    c.eax = c.esp + 0x20u;  // 0023D67E lea eax, [esp+0x20]
    Push(c, c.eax);  // 0023D682 push eax
    Push(c, c.ecx);  // 0023D683 push ecx
    CallAt(c, 0x0023C040, 0x0023D689);  // 0023D684 call 0x0023C040
    c.esp = c.esp + 0x18u;  // 0023D689 add esp, 0x18
    c.esp = c.ebp;  // 0023D68C mov esp, ebp
    c.ebp = Pop(c);  // 0023D68E pop ebp
    return Ret(c);  // 0023D68F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023D5A0) { decomp::exact::FX_PlayEffectWithAxis(ctx); }

// the entity on the stack
DECOMP_FUNC(0023B5C0) {
    ctx.eax = decomp::FX_KillEffectsOnEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the emitter in ecx, the view on the stack (ret 4)
DECOMP_FUNC(00095E80) {
    ctx.eax = decomp::FxEmitter_Draw(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the emitter in ecx
namespace decomp::exact {
// an emitter's (ecx) particle update closed: its bounds (+0x60) taken from the running bounds (0x909ee0), moved
// into place (0x97910) when it has a matrix (flag 2 of +0xae), and the particles queued to be killed (0x909ba0,
// count 0x909ed4, the newest first) removed by moving the last live particle into each one's place, the counts
// (+0xc0 and 0x909ec0) lowered; eax 0 when it has no block (+0xbc)
static void FxEmitter_EndParticles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_000979D0;
loc_00097100:
    Push(c, c.ecx);  // 00097100 push ecx
    c.edx = R32(0x909ED4u);  // 00097101 mov edx, [0x00909ED4]
    if (c.edx == 0) goto loc_00097186;  // 00097109 jz 0x00097186
    Push(c, c.ebx);  // 0009710B push ebx
    W32(0x909ED4u, 0x0u);  // 0009710C mov dword ptr [0x00909ED4], 0x00
    c.eax = R32(c.ecx + 0xC0u);  // 00097116 mov eax, [ecx+0xC0]
    c.ebx = R32(c.ecx + 0x88u);  // 0009711C mov ebx, [ecx+0x88]
    Push(c, c.ebp);  // 00097122 push ebp
    Push(c, c.esi);  // 00097123 push esi
    c.esi = c.eax;  // 00097124 mov esi, eax
    c.esi = c.esi - c.edx;  // 00097126 sub esi, edx
    W32(c.ecx + 0xC0u, c.esi);  // 00097128 mov [ecx+0xC0], esi
    Push(c, c.edi);  // 0009712E push edi
    c.edi = R32(0x909EC0u);  // 0009712F mov edi, [0x00909EC0]
    c.edi = c.edi - c.edx;  // 00097135 sub edi, edx
    c.eax = c.eax - 1u;  // 00097137 dec eax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ebx));  // 00097138 imul eax, ebx
    W32(0x909EC0u, c.edi);  // 0009713B mov [0x00909EC0], edi
    c.eax = c.eax + R32(c.ecx + 0xBCu);  // 00097141 add eax, [ecx+0xBC]
    c.ebp = c.edx * 4 + 0x909B9Cu;  // 00097147 lea ebp, [edx*4+0x909B9C]
    W32(c.esp + 0x10u, c.edx);  // 0009714E mov [esp+0x10], edx
loc_00097152:
    c.edi = R32(c.ebp);  // 00097152 mov edi, [ebp]
    c.ebp = c.ebp - 0x4u;  // 00097155 sub ebp, 0x04
    if (c.eax != c.edi) {  // 0009715A jz 0x0009716E
        c.ecx = c.ebx;  // 0009715C mov ecx, ebx
        c.edx = c.ecx;  // 0009715E mov edx, ecx
        c.ecx = c.ecx >> 2u;  // 00097160 shr ecx, 0x02
        c.esi = c.eax;  // 00097163 mov esi, eax
        x86_rep_movs(c, kernel::g_base, 4);  // 00097165 rep movsd
        c.ecx = c.edx;  // 00097167 mov ecx, edx
        c.ecx = c.ecx & 0x3u;  // 00097169 and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 0009716C rep movsb
    }
    c.ecx = R32(c.esp + 0x10u);  // 0009716E mov ecx, [esp+0x10]
    c.eax = c.eax - c.ebx;  // 00097172 sub eax, ebx
    c.ecx = c.ecx - 1u;  // 00097174 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00097175 mov [esp+0x10], ecx
    if (ua != 0) goto loc_00097152;  // 00097179 jnz 0x00097152
    c.edi = Pop(c);  // 0009717B pop edi
    c.esi = Pop(c);  // 0009717C pop esi
    W32(c.ebp, 0x0u);  // 0009717D mov dword ptr [ebp], 0x00
    c.ebp = Pop(c);  // 00097184 pop ebp
    c.ebx = Pop(c);  // 00097185 pop ebx
loc_00097186:
    c.ecx = Pop(c);  // 00097186 pop ecx
    return Ret(c);  // 00097187 ret
loc_000979D0:
    Push(c, c.ebx);  // 000979D0 push ebx
    c.ebx = c.ecx;  // 000979D1 mov ebx, ecx
    c.eax = R32(c.ebx + 0xBCu);  // 000979D3 mov eax, [ebx+0xBC]
    if (c.eax != 0) {  // 000979DB jz 0x00097A08
        ua = uint32_t(R8(c.ebx + 0xAEu)); ub = 0x2u;
        Push(c, c.esi);  // 000979E4 push esi
        Push(c, c.edi);  // 000979E5 push edi
        c.edi = c.ebx + 0x60u;  // 000979E6 lea edi, [ebx+0x60]
        c.ecx = 0x8u;  // 000979E9 mov ecx, 0x08
        c.esi = 0x909EE0u;  // 000979EE mov esi, 0x909EE0
        x86_rep_movs(c, kernel::g_base, 4);  // 000979F3 rep movsd
        c.edi = Pop(c);  // 000979F5 pop edi
        c.esi = Pop(c);  // 000979F6 pop esi
        if ((ua & ub) != 0) {  // 000979F7 jz 0x00097A00
            c.ecx = c.ebx;  // 000979F9 mov ecx, ebx
            CallAt(c, 0x00097910, 0x00097A00);  // 000979FB call 0x00097910
        }
        c.ecx = c.ebx;  // 00097A00 mov ecx, ebx
        c.ebx = Pop(c);  // 00097A02 pop ebx
        goto loc_00097100;  // 00097A03 jmp 0x00097100
    }
    c.ebx = Pop(c);  // 00097A08 pop ebx
    return Ret(c);  // 00097A09 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000979D0) { decomp::exact::FxEmitter_EndParticles(ctx); }

// the op in ecx; six arguments, the fourth the sphere, on the stack (ret 0x18) (FxOpdd_AddToList)
namespace decomp::exact {
static void FxOp_AddToList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009E560 push ebp
    c.ebp = c.esp;  // 0009E561 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009E563 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009E566 sub esp, 0x14
    Push(c, c.ebx);  // 0009E569 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 0009E56A mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 0009E56D push esi
    Push(c, c.edi);  // 0009E56E push edi
    c.edi = c.ecx;  // 0009E56F mov edi, ecx
    c.eax = c.ebx;  // 0009E571 mov eax, ebx
    c.ecx = R32(c.eax);  // 0009E573 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009E575 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009E578 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009E57C mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009E57F mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009E583 mov edx, [eax+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 0009E586 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009E589 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009E58D push eax
    c.ecx = c.esp + 0x14u;  // 0009E58E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009E592 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0009E593 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009E59C);  // 0009E597 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009E59C add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009E5A1 jnz 0x0009E5AE
        c.eax = 0u;  // 0009E5A3 xor eax, eax
        c.edi = Pop(c);  // 0009E5A5 pop edi
        c.esi = Pop(c);  // 0009E5A6 pop esi
        c.ebx = Pop(c);  // 0009E5A7 pop ebx
        c.esp = c.ebp;  // 0009E5A8 mov esp, ebp
        c.ebp = Pop(c);  // 0009E5AA pop ebp
        return Ret(c, 0x18);  // 0009E5AB ret 0x18
    }
    c.esi = R32(0x9025A8u);  // 0009E5AE mov esi, [0x009025A8]
    c.esi = c.esi + 0xFu;  // 0009E5B4 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0009E5B7 and esi, 0xFFFFFFF0
    ua = c.esi;
    c.edx = c.esi + 0x90u;  // 0009E5BA lea edx, [esi+0x90]
    W32(0x9025A8u, c.edx);  // 0009E5C0 mov [0x009025A8], edx
    if (ua != 0) {  // 0009E5C6 jz 0x0009E617
        c.eax = R32(c.ebp + 0x1Cu);  // 0009E5C8 mov eax, [ebp+0x1C]
        c.ecx = R32(c.ebp + 0x18u);  // 0009E5CB mov ecx, [ebp+0x18]
        c.edx = R32(c.ebp + 0x10u);  // 0009E5CE mov edx, [ebp+0x10]
        Push(c, c.eax);  // 0009E5D1 push eax
        c.eax = R32(c.ebp + 0xCu);  // 0009E5D2 mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 0009E5D5 push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0009E5D6 mov ecx, [ebp+0x08]
        Push(c, c.ebx);  // 0009E5D9 push ebx
        Push(c, c.edx);  // 0009E5DA push edx
        Push(c, c.eax);  // 0009E5DB push eax
        Push(c, c.ecx);  // 0009E5DC push ecx
        W32(c.esi + 0x7Cu, 0x0u);  // 0009E5DD mov dword ptr [esi+0x7C], 0x00
        W32(c.esi, 0x7C7344u);  // 0009E5E4 mov dword ptr [esi], 0x7C7344
        Push(c, c.esi);  // 0009E5EA push esi
        c.ecx = c.edi;  // 0009E5EB mov ecx, edi
        W32(c.esi + 0x80u, c.edi);  // 0009E5ED mov [esi+0x80], edi
        CallAt(c, 0x0009EF90, 0x0009E5F8);  // 0009E5F3 call 0x0009EF90
        FstpF(c, c.esp + 0xCu);  // 0009E5F8 fstp [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 0009E5FC mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0009E600 push edx
        Push(c, c.esi);  // 0009E601 push esi
        c.ecx = c.edi;  // 0009E602 mov ecx, edi
        CallAt(c, 0x0009E490, 0x0009E609);  // 0009E604 call 0x0009E490
        c.eax = 0x1u;  // 0009E609 mov eax, 0x01
        c.edi = Pop(c);  // 0009E60E pop edi
        c.esi = Pop(c);  // 0009E60F pop esi
        c.ebx = Pop(c);  // 0009E610 pop ebx
        c.esp = c.ebp;  // 0009E611 mov esp, ebp
        c.ebp = Pop(c);  // 0009E613 pop ebp
        return Ret(c, 0x18);  // 0009E614 ret 0x18
    }
    c.edi = Pop(c);  // 0009E617 pop edi
    c.esi = Pop(c);  // 0009E618 pop esi
    c.eax = 0x2u;  // 0009E619 mov eax, 0x02
    c.ebx = Pop(c);  // 0009E61E pop ebx
    c.esp = c.ebp;  // 0009E61F mov esp, ebp
    c.ebp = Pop(c);  // 0009E621 pop ebp
    return Ret(c, 0x18);  // 0009E622 ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(0009E560) { decomp::exact::FxOp_AddToList(ctx); }

// FxOp1dd_AddToList
DECOMP_FUNC(0009E6F0) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C75C4);
    ctx.esp += 4 + 0x18;
}

// FxOp9d5_AddToList
DECOMP_FUNC(0009E830) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C783C);
    ctx.esp += 4 + 0x18;
}

// FxOpd5_AddToList
DECOMP_FUNC(0009E970) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C7ABC);
    ctx.esp += 4 + 0x18;
}

// FxOp15b_AddToList
DECOMP_FUNC(0009EAB0) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C7D3C);
    ctx.esp += 4 + 0x18;
}

// FxOp5b_AddToList
namespace decomp::exact {
static void FxOp_AddToList_0009EBF0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009EBF0 push ebp
    c.ebp = c.esp;  // 0009EBF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009EBF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009EBF6 sub esp, 0x14
    Push(c, c.ebx);  // 0009EBF9 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 0009EBFA mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 0009EBFD push esi
    Push(c, c.edi);  // 0009EBFE push edi
    c.edi = c.ecx;  // 0009EBFF mov edi, ecx
    c.eax = c.ebx;  // 0009EC01 mov eax, ebx
    c.ecx = R32(c.eax);  // 0009EC03 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009EC05 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009EC08 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009EC0C mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009EC0F mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009EC13 mov edx, [eax+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 0009EC16 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009EC19 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009EC1D push eax
    c.ecx = c.esp + 0x14u;  // 0009EC1E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009EC22 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0009EC23 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009EC2C);  // 0009EC27 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009EC2C add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009EC31 jnz 0x0009EC3E
        c.eax = 0u;  // 0009EC33 xor eax, eax
        c.edi = Pop(c);  // 0009EC35 pop edi
        c.esi = Pop(c);  // 0009EC36 pop esi
        c.ebx = Pop(c);  // 0009EC37 pop ebx
        c.esp = c.ebp;  // 0009EC38 mov esp, ebp
        c.ebp = Pop(c);  // 0009EC3A pop ebp
        return Ret(c, 0x18);  // 0009EC3B ret 0x18
    }
    c.esi = R32(0x9025A8u);  // 0009EC3E mov esi, [0x009025A8]
    c.esi = c.esi + 0xFu;  // 0009EC44 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0009EC47 and esi, 0xFFFFFFF0
    ua = c.esi;
    c.edx = c.esi + 0x90u;  // 0009EC4A lea edx, [esi+0x90]
    W32(0x9025A8u, c.edx);  // 0009EC50 mov [0x009025A8], edx
    if (ua != 0) {  // 0009EC56 jz 0x0009ECA7
        c.eax = R32(c.ebp + 0x1Cu);  // 0009EC58 mov eax, [ebp+0x1C]
        c.ecx = R32(c.ebp + 0x18u);  // 0009EC5B mov ecx, [ebp+0x18]
        c.edx = R32(c.ebp + 0x10u);  // 0009EC5E mov edx, [ebp+0x10]
        Push(c, c.eax);  // 0009EC61 push eax
        c.eax = R32(c.ebp + 0xCu);  // 0009EC62 mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 0009EC65 push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0009EC66 mov ecx, [ebp+0x08]
        Push(c, c.ebx);  // 0009EC69 push ebx
        Push(c, c.edx);  // 0009EC6A push edx
        Push(c, c.eax);  // 0009EC6B push eax
        Push(c, c.ecx);  // 0009EC6C push ecx
        W32(c.esi + 0x7Cu, 0x0u);  // 0009EC6D mov dword ptr [esi+0x7C], 0x00
        W32(c.esi, 0x7C7FBCu);  // 0009EC74 mov dword ptr [esi], 0x7C7FBC
        Push(c, c.esi);  // 0009EC7A push esi
        c.ecx = c.edi;  // 0009EC7B mov ecx, edi
        W32(c.esi + 0x80u, c.edi);  // 0009EC7D mov [esi+0x80], edi
        CallAt(c, 0x0009EF90, 0x0009EC88);  // 0009EC83 call 0x0009EF90
        FstpF(c, c.esp + 0xCu);  // 0009EC88 fstp [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 0009EC8C mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0009EC90 push edx
        Push(c, c.esi);  // 0009EC91 push esi
        c.ecx = c.edi;  // 0009EC92 mov ecx, edi
        CallAt(c, 0x0009E490, 0x0009EC99);  // 0009EC94 call 0x0009E490
        c.eax = 0x1u;  // 0009EC99 mov eax, 0x01
        c.edi = Pop(c);  // 0009EC9E pop edi
        c.esi = Pop(c);  // 0009EC9F pop esi
        c.ebx = Pop(c);  // 0009ECA0 pop ebx
        c.esp = c.ebp;  // 0009ECA1 mov esp, ebp
        c.ebp = Pop(c);  // 0009ECA3 pop ebp
        return Ret(c, 0x18);  // 0009ECA4 ret 0x18
    }
    c.edi = Pop(c);  // 0009ECA7 pop edi
    c.esi = Pop(c);  // 0009ECA8 pop esi
    c.eax = 0x2u;  // 0009ECA9 mov eax, 0x02
    c.ebx = Pop(c);  // 0009ECAE pop ebx
    c.esp = c.ebp;  // 0009ECAF mov esp, ebp
    c.ebp = Pop(c);  // 0009ECB1 pop ebp
    return Ret(c, 0x18);  // 0009ECB2 ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(0009EBF0) { decomp::exact::FxOp_AddToList_0009EBF0(ctx); }

// FxOpGrid_AddToList
DECOMP_FUNC(0009EDC0) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C75BC);
    ctx.esp += 4 + 0x18;
}

// FxOp53_AddToList
DECOMP_FUNC(0009F0F0) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C733C);
    ctx.esp += 4 + 0x18;
}




// the queue in eax
DECOMP_FUNC(002A5940) {
    ctx.eax = decomp::FX_FlushSpawnQueue(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the command in eax, the name (a script string) in the argument slot; cdecl
DECOMP_FUNC(002A5BB0) {
    ctx.eax = decomp::FXCmd_Type9(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// cdecl: out, m, v
namespace decomp::exact {
// a vector through a 4x4 matrix's rotation rows (m: rows of four floats): row0 * x + row1 * y, then + row2 * z, all
// four lanes (v 16-byte aligned, out not). eax: out; ecx and edx: the third row's last two words; xmm0..xmm3 as the
// game's code leaves them
static void Mat44_TransformVector(X86Context& c) {
    Push(c, c.ebp);  // 000A4D30 push ebp
    c.ebp = c.esp;  // 000A4D31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A4D33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 000A4D36 sub esp, 0x30
    c.eax = R32(c.ebp + 0xCu);  // 000A4D39 mov eax, [ebp+0x0C]
    c.ecx = c.eax;  // 000A4D3C mov ecx, eax
    c.edx = R32(c.ecx);  // 000A4D3E mov edx, [ecx]
    W32(c.esp, c.edx);  // 000A4D40 mov [esp], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A4D43 mov edx, [ecx+0x04]
    W32(c.esp + 0x4u, c.edx);  // 000A4D46 mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A4D4A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A4D4D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x8u, c.edx);  // 000A4D50 mov [esp+0x08], edx
    c.edx = c.eax + 0x10u;  // 000A4D54 lea edx, [eax+0x10]
    W32(c.esp + 0xCu, c.ecx);  // 000A4D57 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx);  // 000A4D5B mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 000A4D5D mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000A4D61 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000A4D64 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000A4D68 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A4D6B mov edx, [edx+0x0C]
    c.eax = c.eax + 0x20u;  // 000A4D6E add eax, 0x20
    W32(c.esp + 0x18u, c.ecx);  // 000A4D71 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 000A4D75 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 000A4D77 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 000A4D7B mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A4D7E movaps xmm3, [esp+0x10]
    W32(c.esp + 0x20u, c.ecx);  // 000A4D83 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A4D87 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 000A4D8A mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 000A4D8E mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x10u);  // 000A4D91 mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A4D94 movaps xmm0, [eax]
    c.eax = R32(c.ebp + 0x8u);  // 000A4D97 mov eax, [ebp+0x08]
    c.xmm[1] = c.xmm[0];  // 000A4D9A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A4D9D shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 000A4DA1 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A4DA4 movaps xmm1, [esp]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A4DA8 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000A4DAB movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A4DAE shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000A4DB2 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000A4DB5 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A4DB8 shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x28u, c.ecx);  // 000A4DBC mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 000A4DC0 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A4DC4 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000A4DC9 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A4DCC mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000A4DCF addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A4DD2 movups [eax], xmm1
    c.esp = c.ebp;  // 000A4DD5 mov esp, ebp
    c.ebp = Pop(c);  // 000A4DD7 pop ebp
    return Ret(c);  // 000A4DD8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000A4D30) { decomp::exact::Mat44_TransformVector(ctx); }

// cdecl: out, m, point
namespace decomp::exact {
// a point through a 4x4 matrix (m: three rotation rows, then the origin): origin + row0 * x, then + row1 * y, then
// + row2 * z, all four lanes (out 16-byte aligned). eax: out; ecx and edx: the origin's second and third words;
// xmm0..xmm3 as the game's code leaves them
static void Mat44_TransformPoint(X86Context& c) {
    Push(c, c.ebp);  // 00097BA0 push ebp
    c.ebp = c.esp;  // 00097BA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00097BA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x50u;  // 00097BA6 sub esp, 0x50
    c.eax = R32(c.ebp + 0x10u);  // 00097BA9 mov eax, [ebp+0x10]
    c.ecx = R32(c.eax);  // 00097BAC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00097BAE mov edx, [eax+0x04]
    W32(c.esp, c.ecx);  // 00097BB1 mov [esp], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00097BB4 mov ecx, [eax+0x08]
    W32(c.esp + 0x4u, c.edx);  // 00097BB7 mov [esp+0x04], edx
    c.edx = R32(c.eax + 0xCu);  // 00097BBB mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 00097BBE mov eax, [ebp+0x0C]
    W32(c.esp + 0x8u, c.ecx);  // 00097BC1 mov [esp+0x08], ecx
    W32(c.esp + 0xCu, c.edx);  // 00097BC5 mov [esp+0x0C], edx
    c.ecx = c.eax;  // 00097BC9 mov ecx, eax
    c.edx = R32(c.ecx);  // 00097BCB mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 00097BCD mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 00097BD1 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00097BD4 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 00097BD8 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00097BDB mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 00097BDE mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00097BE2 movaps xmm0, [esp]
    W32(c.esp + 0x1Cu, c.ecx);  // 00097BE6 mov [esp+0x1C], ecx
    c.edx = c.eax + 0x10u;  // 00097BEA lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00097BED mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 00097BEF mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00097BF3 mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00097BF6 movaps xmm2, [esp+0x10]
    W32(c.esp + 0x34u, c.ecx);  // 00097BFB mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00097BFF mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00097C02 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 00097C05 mov [esp+0x38], ecx
    c.ecx = c.eax + 0x20u;  // 00097C09 lea ecx, [eax+0x20]
    W32(c.esp + 0x3Cu, c.edx);  // 00097C0C mov [esp+0x3C], edx
    c.edx = R32(c.ecx);  // 00097C10 mov edx, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00097C12 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 00097C17 mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 00097C1B mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00097C1E mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 00097C22 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00097C25 mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x30u;  // 00097C28 add eax, 0x30
    W32(c.esp + 0x48u, c.edx);  // 00097C2B mov [esp+0x48], edx
    c.edx = R32(c.eax);  // 00097C2F mov edx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00097C31 mov [esp+0x4C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00097C35 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00097C38 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 00097C3C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00097C3F mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 00097C42 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00097C45 shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00097C49 mulps xmm2, xmm1
    W32(c.esp + 0x2Cu, c.eax);  // 00097C4C mov [esp+0x2C], eax
    c.eax = R32(c.ebp + 0x8u);  // 00097C50 mov eax, [ebp+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00097C53 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 00097C57 mov [esp+0x28], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097C5B movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00097C60 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00097C63 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00097C66 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00097C6A mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00097C6D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00097C70 shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00097C74 movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00097C79 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00097C7C mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00097C7F addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097C82 movaps [eax], xmm1
    c.esp = c.ebp;  // 00097C85 mov esp, ebp
    c.ebp = Pop(c);  // 00097C87 pop ebp
    return Ret(c);  // 00097C88 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00097BA0) { decomp::exact::Mat44_TransformPoint(ctx); }

// the system in ecx, out on the stack; the callee removes it
DECOMP_FUNC(000949E0) {
    decomp::FxSystem_GetBounds(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the emitter in ecx; its frame from the entry esp
namespace decomp::exact {
// an emitter's bounds (+0x60 mins, +0x70 maxs) moved into the world: its eight corners (0x0009f880) each through the
// emitter's matrix (+0x10) by Mat44_TransformPoint and taken in by minps and maxps from empty bounds (0x007c5000, the
// maxs that with the signs flipped by 0x007c52d0). The game's 16-byte aligned frame below the return address (esp, at
// entry) holds the corners and each point, and eax is left at that point; xmm0..xmm3 as the code leaves them
static void FxEmitter_TransformBounds(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00097910 push ebp
    c.ebp = c.esp;  // 00097911 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00097913 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB4u;  // 00097916 sub esp, 0xB4
    Push(c, c.ebx);  // 0009791C push ebx
    Push(c, c.esi);  // 0009791D push esi
    c.esi = c.ecx;  // 0009791E mov esi, ecx
    Push(c, c.edi);  // 00097920 push edi
    c.ecx = c.esp + 0x40u;  // 00097921 lea ecx, [esp+0x40]
    c.eax = c.esi + 0x60u;  // 00097925 lea eax, [esi+0x60]
    Push(c, c.ecx);  // 00097928 push ecx
    Push(c, c.eax);  // 00097929 push eax
    W32(c.esp + 0x14u, c.eax);  // 0009792A mov [esp+0x14], eax
    CallAt(c, 0x0009F880, 0x00097933);  // 0009792E call 0x0009F880
    LoadSS(c, 0, R32(0x7C5000u));  // 00097933 movss xmm0, dword ptr [0x007C5000]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0009793B movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00097941 movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00097947 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0009794D movss [esp+0x18], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097953 movaps xmm1, [esp+0x18]
    { uint32_t ea = (uint32_t)(0x7C52D0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00097958 movaps xmm0, [0x007C52D0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0009795F xorps xmm0, xmm1
    c.edi = c.esi + 0x10u;  // 00097962 lea edi, [esi+0x10]
    c.esp = c.esp + 0x8u;  // 00097965 add esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097968 movaps [esp+0x20], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009796D movaps [esp+0x30], xmm0
    c.esi = c.esp + 0x40u;  // 00097972 lea esi, [esp+0x40]
    c.ebx = 0x8u;  // 00097976 mov ebx, 0x08
    goto loc_00097980;  // 0009797B jmp 0x00097980
loc_00097980:
    Push(c, c.esi);  // 00097980 push esi
    c.edx = c.esp + 0x14u;  // 00097981 lea edx, [esp+0x14]
    Push(c, c.edi);  // 00097985 push edi
    Push(c, c.edx);  // 00097986 push edx
    CallAt(c, 0x00097BA0, 0x0009798C);  // 00097987 call 0x00097BA0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009798C movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009798F movaps xmm1, [esp+0x2C]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 00097994 minps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097997 movaps [esp+0x2C], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009799C movaps xmm1, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 000979A1 add esp, 0x0C
    c.esi = c.esi + 0x10u;  // 000979A4 add esi, 0x10
    c.ebx = c.ebx - 1u;  // 000979A7 dec ebx
    ua = c.ebx;
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 000979A8 maxps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000979AB movaps [esp+0x30], xmm1
    if (ua != 0) goto loc_00097980;  // 000979B0 jnz 0x00097980
    c.edi = R32(c.esp + 0xCu);  // 000979B2 mov edi, [esp+0x0C]
    c.ecx = 0x8u;  // 000979B6 mov ecx, 0x08
    c.esi = c.esp + 0x20u;  // 000979BB lea esi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 000979BF rep movsd
    c.edi = Pop(c);  // 000979C1 pop edi
    c.esi = Pop(c);  // 000979C2 pop esi
    c.ebx = Pop(c);  // 000979C3 pop ebx
    c.esp = c.ebp;  // 000979C4 mov esp, ebp
    c.ebp = Pop(c);  // 000979C6 pop ebp
    return Ret(c);  // 000979C7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00097910) { decomp::exact::FxEmitter_TransformBounds(ctx); }

// cdecl: x, then the two out pointers
DECOMP_FUNC(000A06E0) {
    decomp::apsSinCos(decomp::ArgF(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// out in ecx, the axis and the angle on the stack (the callee removes them); its frame from the entry esp
DECOMP_FUNC(0009FE70) {
    decomp::Quat_FromAxisAngle(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// the definition in ecx; the data and the emitter on the stack (the callee removes them); its frame from the entry esp
DECOMP_FUNC(0009C730) {
    ctx.eax = decomp::FxEmitterDef_Finish(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// the entity in eax, the origin in ecx, the axis in ebx
DECOMP_FUNC(00284A80) {
    decomp::DObj_GetOwnerPlacement(ctx.eax, ctx.ecx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the list in eax; the key on the stack, its slot's address passed on (ret 4)
DECOMP_FUNC(00299280) {
    ctx.eax = decomp::ZoneAliasList_NextVariant(ctx.eax, ctx.esp + 4);
    ctx.esp += 4 + 4;
}
namespace decomp {

// FxEmitter_AddParticle: a particle (its size the emitter's stride +0x88) copied into the emitter's buffer (+0xbc) at
// its count (+0xc0) unless the buffer is missing or full (+0xa8, compared signed), as rep movsd then rep movsb; its
// point as a box (x, y, z, z twice) in the game's aligned frame (`e` the stack pointer at entry) grown by its size
// (the float at byte +0x8d of the emitter into the particle when flag 2 of +0x84 is set, else 1) by FxBox_Expand,
// taken into the emitter's bounds (+0x60, +0x70) by minps and maxps; the count and its high mark (+0xc4) and the live
// particles' count and high mark (0x00909ec0, 0x00909ec4) moved on. Returns eax as the game leaves it (the buffer, or
// the live count); ecx, edx, xmm0 and xmm1 as the game leaves them after a copy
uint32_t FxEmitter_AddParticle(uint32_t emitter, uint32_t particle, uint32_t e) {
    X86Context& c = *t_ctx;
    const uint32_t buf = at<uint32_t>(emitter, 0xBC);
    if (buf == 0) return 0;
    const uint32_t count = at<uint32_t>(emitter, 0xC0);
    if (int32_t(count) >= int32_t(at<uint32_t>(emitter, 0xA8))) return buf;
    const uint32_t stride = at<uint32_t>(emitter, 0x88);
    uint32_t dst = stride * count + at<uint32_t>(emitter, 0xBC), src = particle;
    for (uint32_t k = stride >> 2; k; k--, src += 4, dst += 4) at<uint32_t>(dst, 0) = at<uint32_t>(src, 0);
    for (uint32_t k = stride & 3; k; k--, src++, dst++) at<uint8_t>(dst, 0) = at<uint8_t>(src, 0);
    const uint32_t x = at<uint32_t>(particle, 0), y = at<uint32_t>(particle, 4), z = at<uint32_t>(particle, 8);
    const uint32_t box = ((e - 4) & ~15u) - 0x20;
    for (uint32_t half = 0; half < 0x20; half += 0x10) {
        at<uint32_t>(box, half) = x, at<uint32_t>(box, half + 4) = y;
        at<uint32_t>(box, half + 8) = z, at<uint32_t>(box, half + 0xC) = z;
    }
    const uint32_t size = (at<uint8_t>(emitter, 0x84) & 2) ? at<uint32_t>(particle + at<uint8_t>(emitter, 0x8D), 0)
                                                           : 0x3F800000u;
    const uint32_t saved = c.esp;
    c.esp = box - 0x10;
    CallReg(&X86Context::ecx, box, 0x00097B60, {size});
    c.esp = saved;
    const X86Xmm mins = PsLoad(box), maxs = PsLoad(box + 0x10);
    const X86Xmm lo = PsMin(PsLoad(emitter + 0x60), mins);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(emitter, 0x60 + i * 4) = lo.u[i];
    const X86Xmm hi = PsMax(PsLoad(emitter + 0x70), maxs);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(emitter, 0x70 + i * 4) = hi.u[i];
    c.xmm[0] = maxs, c.xmm[1] = hi;
    const uint32_t n = at<uint32_t>(emitter, 0xC0) + 1;
    c.ecx = at<uint32_t>(emitter, 0xC4);
    at<uint32_t>(emitter, 0xC0) = n;
    if (int32_t(n) > int32_t(c.ecx)) at<uint32_t>(emitter, 0xC4) = n;
    c.edx = n;
    const uint32_t live = title_global<uint32_t>(0x00909EC0) + 1;
    c.ecx = title_global<uint32_t>(0x00909EC4);
    title_global<uint32_t>(0x00909EC0) = live;
    if (int32_t(live) > int32_t(c.ecx)) title_global<uint32_t>(0x00909EC4) = live;
    return live;
}
}  // namespace

// FxEmitter_AddParticle: the emitter in ecx, the particle on the stack (ret 4)
DECOMP_FUNC(00097810) {
    ctx.eax = decomp::FxEmitter_AddParticle(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 4 + 4;
}
namespace decomp {

}  // namespace

// apsPath_FindSegment: five arguments on the stack (ret 0x14)
namespace decomp::exact {
// apsPath_FindSegment (cursor, distance, length, a, b): walking a path's points (x, y, z words, 12 bytes each, ended
// by an x of -1) from *cursor, the segment the distance falls in: each segment's length (the squared length, or
// itself when it equals 0x7c8c00 or is a NaN, else through 1 / sqrt refined once by 0x7c8be0 and 0x7c8bf0) taken off
// the distance until one is longer. Then the cursor left at its start, *length its length, *distance what is left,
// a and b its ends as (x, y, z, x). Returns 1, or 0 at the path's end; xmm0 the last length looked at
static void apsPath_FindSegment(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A2900 push ebp
    c.ebp = c.esp;  // 000A2901 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A2903 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x7Cu;  // 000A2906 sub esp, 0x7C
    c.ecx = R32(c.ebp + 0x8u);  // 000A2909 mov ecx, [ebp+0x08]
    c.eax = R32(c.ecx);  // 000A290C mov eax, [ecx]
    c.edx = R32(c.ebp + 0xCu);  // 000A290E mov edx, [ebp+0x0C]
    LoadSS(c, 3, R32(c.edx));  // 000A2911 movss xmm3, dword ptr [edx]
    Push(c, c.edi);  // 000A2915 push edi
    if (R32(c.eax) == 0xFFFFFFFFu) goto loc_000A2A38;  // 000A2919 jz 0x000A2A38
    { uint32_t ea = (uint32_t)(0x7C8C00u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A291F movaps xmm2, [0x007C8C00]
    { uint32_t ea = (uint32_t)(0x7C8BE0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000A2926 movaps xmm4, [0x007C8BE0]
    { uint32_t ea = (uint32_t)(0x7C8BF0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000A292D movaps xmm5, [0x007C8BF0]
loc_000A2934:
    if (R32(c.eax + 0xCu) == 0xFFFFFFFFu) goto loc_000A2A38;  // 000A2938 jz 0x000A2A38
    LoadSS(c, 0, R32(c.eax));  // 000A293E movss xmm0, dword ptr [eax]
    LoadSS(c, 6, R32(c.eax + 0x14u));  // 000A2942 movss xmm6, dword ptr [eax+0x14]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000A2947 movss xmm1, dword ptr [eax+0x08]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000A294C movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000A2952 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A2958 movss xmm0, dword ptr [eax+0x0C]
    W32(c.esp + 0x38u, c.xmm[6].u[0]);  // 000A295D movss [esp+0x38], xmm6
    LoadSS(c, 6, R32(c.eax + 0x10u));  // 000A2963 movss xmm6, dword ptr [eax+0x10]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 000A2968 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 000A296E movss xmm1, dword ptr [eax+0x04]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000A2973 movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A2979 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[6].u[0]);  // 000A297F movss [esp+0x34], xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2985 movaps xmm0, [esp+0x30]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 000A298A movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A2990 movaps xmm1, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2995 movaps [esp+0x60], xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A299A subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A299D mulps xmm0, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A29A0 movaps [esp+0x50], xmm1
    c.xmm[1] = c.xmm[0];  // 000A29A5 movaps xmm1, xmm0
    c.xmm[6] = c.xmm[0];  // 000A29A8 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A29AB shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 000A29AF shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000A29B3 addss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A29B7 addss xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A29BE movaps [esp+0x40], xmm0
    if (!((fa < fb || fa > fb))) {  // 000A29C3 jnz 0x000A29E7
        c.edi = R32(c.esp + 0x40u);  // 000A29C5 mov edi, [esp+0x40]
        W32(c.esp + 0x10u, c.edi);  // 000A29C9 mov [esp+0x10], edi
        c.edi = R32(c.esp + 0x44u);  // 000A29CD mov edi, [esp+0x44]
        W32(c.esp + 0x14u, c.edi);  // 000A29D1 mov [esp+0x14], edi
        c.edi = R32(c.esp + 0x48u);  // 000A29D5 mov edi, [esp+0x48]
        W32(c.esp + 0x18u, c.edi);  // 000A29D9 mov [esp+0x18], edi
        c.edi = R32(c.esp + 0x4Cu);  // 000A29DD mov edi, [esp+0x4C]
        W32(c.esp + 0x1Cu, c.edi);  // 000A29E1 mov [esp+0x1C], edi
        goto loc_000A2A1A;  // 000A29E5 jmp 0x000A2A1A
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A29E7 movaps [esp+0x70], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 000A29EC rsqrtss xmm1, xmm0
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 000A29F0 movss [esp+0x70], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A29F6 movaps xmm1, [esp+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000A29FB mulss xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 000A29FF movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 000A2A02 mulss xmm6, xmm1
    c.xmm[1] = c.xmm[4];  // 000A2A06 movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[6].f[0];  // 000A2A09 subss xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A2A0D mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 000A2A11 mulss xmm1, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A2A15 movaps [esp+0x10], xmm1
loc_000A2A1A:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000A2A1A movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_000A2A41;  // 000A2A23 jnbe 0x000A2A41
    c.edi = R32(c.eax + 0xCu);  // 000A2A25 mov edi, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 000A2A28 add eax, 0x0C
    ua = c.edi; ub = 0xFFFFFFFFu;
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 000A2A2E subss xmm3, xmm0
    if (ua != ub) goto loc_000A2934;  // 000A2A32 jnz 0x000A2934
loc_000A2A38:
    c.eax = 0u;  // 000A2A38 xor eax, eax
    c.edi = Pop(c);  // 000A2A3A pop edi
    c.esp = c.ebp;  // 000A2A3B mov esp, ebp
    c.ebp = Pop(c);  // 000A2A3D pop ebp
    return Ret(c, 0x14);  // 000A2A3E ret 0x14
loc_000A2A41:
    W32(c.ecx, c.eax);  // 000A2A41 mov [ecx], eax
    c.eax = R32(c.ebp + 0x10u);  // 000A2A43 mov eax, [ebp+0x10]
    c.ecx = R32(c.ebp + 0x14u);  // 000A2A46 mov ecx, [ebp+0x14]
    W32(c.eax, c.xmm[0].u[0]);  // 000A2A49 movss [eax], xmm0
    c.eax = R32(c.esp + 0x54u);  // 000A2A4D mov eax, [esp+0x54]
    W32(c.edx, c.xmm[3].u[0]);  // 000A2A51 movss [edx], xmm3
    c.edx = R32(c.esp + 0x50u);  // 000A2A55 mov edx, [esp+0x50]
    W32(c.ecx, c.edx);  // 000A2A59 mov [ecx], edx
    c.edx = R32(c.esp + 0x58u);  // 000A2A5B mov edx, [esp+0x58]
    W32(c.ecx + 0x4u, c.eax);  // 000A2A5F mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x5Cu);  // 000A2A62 mov eax, [esp+0x5C]
    W32(c.ecx + 0x8u, c.edx);  // 000A2A66 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x60u);  // 000A2A69 mov edx, [esp+0x60]
    W32(c.ecx + 0xCu, c.eax);  // 000A2A6D mov [ecx+0x0C], eax
    c.ecx = R32(c.ebp + 0x18u);  // 000A2A70 mov ecx, [ebp+0x18]
    c.eax = R32(c.esp + 0x64u);  // 000A2A73 mov eax, [esp+0x64]
    W32(c.ecx, c.edx);  // 000A2A77 mov [ecx], edx
    c.edx = R32(c.esp + 0x68u);  // 000A2A79 mov edx, [esp+0x68]
    W32(c.ecx + 0x4u, c.eax);  // 000A2A7D mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x6Cu);  // 000A2A80 mov eax, [esp+0x6C]
    W32(c.ecx + 0x8u, c.edx);  // 000A2A84 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 000A2A87 mov [ecx+0x0C], eax
    c.eax = 0x1u;  // 000A2A8A mov eax, 0x01
    c.edi = Pop(c);  // 000A2A8F pop edi
    c.esp = c.ebp;  // 000A2A90 mov esp, ebp
    c.ebp = Pop(c);  // 000A2A92 pop ebp
    return Ret(c, 0x14);  // 000A2A93 ret 0x14
}
}  // namespace decomp::exact
DECOMP_FUNC(000A2900) { decomp::exact::apsPath_FindSegment(ctx); }
namespace decomp {
namespace {

}  // namespace
}  // namespace

// thiscall: the emitter in ecx
namespace decomp::exact {
// FxEmitter_UpdateVisibility (thiscall: the emitter): with no camera (0x90259c) the emitter marked culled (flag 8 of
// +0xae) at distance 0; else its bounds (+0x60) give a centre (0x95990, w set to z) and a radius (0x95d60, on the x87
// stack), the distance to the camera's position (+0x250: the length by rsqrtss and one Newton step, a zero or NaN
// square kept as is) less the radius, at least 0, kept at +0xb8, and the culled flag set by the camera's sphere test
// (0x29200 of the centre and the radius). Its frame is 16-aligned below the entry; answers the test's eax
static void FxEmitter_UpdateVisibility(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000973B0 push ebp
    c.ebp = c.esp;  // 000973B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000973B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 000973B6 sub esp, 0x34
    Push(c, c.ebx);  // 000973B9 push ebx
    c.ebx = R32(0x90259Cu);  // 000973BA mov ebx, [0x0090259C]
    ua = c.ebx;
    Push(c, c.esi);  // 000973C2 push esi
    Push(c, c.edi);  // 000973C3 push edi
    c.esi = c.ecx;  // 000973C4 mov esi, ecx
    if (ua == 0) {  // 000973C6 jnz 0x000973E1
        c.xmm[0] = X86Xmm{};  // 000973C8 xorps xmm0, xmm0
        W8(c.esi + 0xAEu, uint8_t(uint32_t(R8(c.esi + 0xAEu)) | 0x8u));  // 000973CB or byte ptr [esi+0xAE], 0x08
        W32(c.esi + 0xB8u, c.xmm[0].u[0]);  // 000973D2 movss [esi+0xB8], xmm0
        c.edi = Pop(c);  // 000973DA pop edi
        c.esi = Pop(c);  // 000973DB pop esi
        c.ebx = Pop(c);  // 000973DC pop ebx
        c.esp = c.ebp;  // 000973DD mov esp, ebp
        c.ebp = Pop(c);  // 000973DF pop ebp
        return Ret(c);  // 000973E0 ret
    }
    c.eax = c.esp + 0x30u;  // 000973E1 lea eax, [esp+0x30]
    c.edi = c.esi + 0x60u;  // 000973E5 lea edi, [esi+0x60]
    Push(c, c.eax);  // 000973E8 push eax
    c.ecx = c.edi;  // 000973E9 mov ecx, edi
    CallAt(c, 0x00095990, 0x000973F0);  // 000973EB call 0x00095990
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000973F0 movaps xmm1, [esp+0x30]
    c.xmm[0] = c.xmm[1];  // 000973F5 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[0]; }  // 000973F8 shufps xmm0, xmm1, 0x10
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 000973FC shufps xmm0, xmm1, 0xA8
    c.ecx = c.edi;  // 00097400 mov ecx, edi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00097402 movaps [esp+0x30], xmm0
    CallAt(c, 0x00095D60, 0x0009740C);  // 00097407 call 0x00095D60
    FstpF(c, c.esp + 0xCu);  // 0009740C fstp [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ebx + 0x250u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097410 movaps xmm1, [ebx+0x250]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00097417 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0009741C subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0009741F mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 00097422 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 00097425 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00097428 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0009742C shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00097430 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00097434 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x7C5330u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097438 movaps xmm1, [0x007C5330]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00097442 movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 00097447 jnz 0x0009746B
        c.ecx = R32(c.esp + 0x20u);  // 00097449 mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x24u);  // 0009744D mov edx, [esp+0x24]
        c.eax = R32(c.esp + 0x28u);  // 00097451 mov eax, [esp+0x28]
        W32(c.esp + 0x10u, c.ecx);  // 00097455 mov [esp+0x10], ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 00097459 mov ecx, [esp+0x2C]
        W32(c.esp + 0x14u, c.edx);  // 0009745D mov [esp+0x14], edx
        W32(c.esp + 0x18u, c.eax);  // 00097461 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.ecx);  // 00097465 mov [esp+0x1C], ecx
        goto loc_000974A9;  // 00097469 jmp 0x000974A9
    }
    { uint32_t ea = (uint32_t)(0x7C5320u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0009746B movaps xmm2, [0x007C5320]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00097472 movaps [esp+0x20], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 00097477 rsqrtss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0009747B movss [esp+0x20], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097481 movaps xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00097486 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 0009748A movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 0009748D mulss xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x7C5310u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097491 movaps xmm1, [0x007C5310]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00097498 subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0009749C mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000974A0 mulss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000974A4 movaps [esp+0x10], xmm1
loc_000974A9:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000974A9 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 000974AF subss xmm0, [esp+0x0C]
    c.xmm[1] = X86Xmm{};  // 000974B5 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000974BB jbe 0x000974C0
        c.xmm[0] = c.xmm[1];  // 000974BD movaps xmm0, xmm1
    }
    c.edx = R32(c.esp + 0xCu);  // 000974C0 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 000974C4 push edx
    c.eax = c.esp + 0x34u;  // 000974C5 lea eax, [esp+0x34]
    Push(c, c.eax);  // 000974C9 push eax
    W32(c.esi + 0xB8u, c.xmm[0].u[0]);  // 000974CA movss [esi+0xB8], xmm0
    CallAt(c, 0x00029200, 0x000974D7);  // 000974D2 call 0x00029200
    c.esp = c.esp + 0x8u;  // 000974D7 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 000974DC jz 0x000974EC
        W8(c.esi + 0xAEu, uint8_t(uint32_t(R8(c.esi + 0xAEu)) | 0x8u));  // 000974DE or byte ptr [esi+0xAE], 0x08
        c.edi = Pop(c);  // 000974E5 pop edi
        c.esi = Pop(c);  // 000974E6 pop esi
        c.ebx = Pop(c);  // 000974E7 pop ebx
        c.esp = c.ebp;  // 000974E8 mov esp, ebp
        c.ebp = Pop(c);  // 000974EA pop ebp
        return Ret(c);  // 000974EB ret
    }
    W8(c.esi + 0xAEu, uint8_t(uint32_t(R8(c.esi + 0xAEu)) & 0xF7u));  // 000974EC and byte ptr [esi+0xAE], 0xF7
    c.edi = Pop(c);  // 000974F3 pop edi
    c.esi = Pop(c);  // 000974F4 pop esi
    c.ebx = Pop(c);  // 000974F5 pop ebx
    c.esp = c.ebp;  // 000974F6 mov esp, ebp
    c.ebp = Pop(c);  // 000974F8 pop ebp
    return Ret(c);  // 000974F9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000973B0) { decomp::exact::FxEmitter_UpdateVisibility(ctx); }

// ---- from fx_actions.cpp ----
// Eight of the particle system's actions, decompiled: a colour shifted over each particle's life, a fixed move and
// a force added, both in the emitter's frame when the action asks for it, the particles turned to the angle one
// of the emitter's axes makes in the view, the particles moved along their own Frenet frame, and the emitters'
// action that makes new particles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// An action (ecx) has its definition at +4; Apply gets the first and the end particle, the pool (+0x10 the emitter's
// matrix rows, +0x88 the particle size, then byte offsets into a particle: +0x8f its colour, +0x95 its age, +0x96
// its life, +0x97 its velocity, +0x9b its tangent, +0x9c normal, +0x9d binormal, +0x9e curvature, +0x9f torsion)
// and three more arguments, the last the time step (ret 0x18).
namespace decomp {

// fx.cpp
void Mat44_TransformVector(uint32_t out, uint32_t m, uint32_t v);
void Mat44_TransformPoint(uint32_t out, uint32_t m, uint32_t pt);
uint32_t FxEmitter_AddParticle(uint32_t emitter, uint32_t particle, uint32_t e);
namespace {

// apsActionColorShift_Apply: between the start (def +8) and end (def +0x18) fractions of each particle's life its
// colour (three floats) goes from the definition's first colour (+0xc) to its second (+0x1c), clamped to 0x83eafc
// and 0x83eb20; the colour's fourth float kept. eax the end, ecx and edx as the game's loop leaves them
void apsActionColorShift_Apply(uint32_t action, uint32_t first, uint32_t end, uint32_t pool) {
    X86Context& c = *t_ctx;
    const uint32_t def = at<uint32_t>(action, 4);
    const float start = at<float>(def, 8), stop = at<float>(def, 0x18);
    float from[3], delta[3];
    for (uint32_t i = 0; i < 3; i++) {
        from[i] = at<float>(def, 0xC + i * 4);
        delta[i] = at<float>(def, 0x1C + i * 4) - from[i];
    }
    float span = stop - start;
    const float inv = g(0x0083EB20) / span;
    const uint32_t stride = at<uint32_t>(pool, 0x88);
    const uint32_t age_off = at<uint8_t>(pool, 0x95), life_off = at<uint8_t>(pool, 0x96);
    const uint32_t color_off = at<uint8_t>(pool, 0x8F);
    c.ecx = end;
    c.edx = color_off;
    if (first == end) {
        c.eax = end;
        return;
    }
    const float lo = g(0x0083EAFC), hi = g(0x0083EB20);
    uint32_t p = first;
    do {
        const float life = at<float>(p + life_off, 0);
        const float age = at<float>(p + age_off, 0);
        const float begin = life * start;
        if (age >= begin) {
            const float finish = life * stop;
            if (finish >= age) {
                float f = age - begin;
                f = f / life;
                f = f * inv;
                for (uint32_t i = 0; i < 3; i++) {
                    float v = delta[i] * f;
                    v = from[i] + v;
                    v = lo > v ? lo : v;
                    v = hi < v ? hi : v;
                    at<float>(p + color_off, i * 4) = v;
                }
            }
        }
        p += stride;
    } while (p != end);
    c.eax = end;
    c.ecx = life_off + end;
    c.edx = color_off + end + 0xC;
}


}  // namespace
}  // namespace

// the action in ecx; the first and end particles, the pool, two more and the time step on the stack (ret 0x18)
DECOMP_FUNC(000A1BC0) {
    decomp::apsActionColorShift_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

namespace decomp::exact {
// apsActionMoveFixed_Apply: every particle moved by the definition's vector (+8, +0xc, +0x10), in the emitter's frame
// when its flag (+0x14) is set, times the time step
static void apsActionMoveFixed_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A39F0 push ebp
    c.ebp = c.esp;  // 000A39F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A39F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x4Cu;  // 000A39F6 sub esp, 0x4C
    c.eax = R32(c.ecx + 0x4u);  // 000A39F9 mov eax, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 000A39FC movss xmm1, dword ptr [eax+0x10]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 000A3A01 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 000A3A06 movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000A3A0C movss xmm1, dword ptr [eax+0x0C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 000A3A11 movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 000A3A17 movss xmm1, dword ptr [eax+0x14]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000A3A1C movss [esp+0x08], xmm1
    c.eax = R32(c.esp + 0x8u);  // 000A3A22 mov eax, [esp+0x08]
    ua = c.eax;
    Push(c, c.esi);  // 000A3A28 push esi
    c.esi = R32(c.ebp + 0x10u);  // 000A3A29 mov esi, [ebp+0x10]
    c.edx = R32(c.esi + 0x88u);  // 000A3A2C mov edx, [esi+0x88]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000A3A32 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A3A38 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A3A3E movaps xmm0, [esp+0x10]
    if (ua != 0) {  // 000A3A43 jz 0x000A3B23
        c.eax = c.esi + 0x10u;  // 000A3A49 lea eax, [esi+0x10]
        c.ecx = c.eax;  // 000A3A4C mov ecx, eax
        c.esi = R32(c.ecx);  // 000A3A4E mov esi, [ecx]
        W32(c.esp + 0x20u, c.esi);  // 000A3A50 mov [esp+0x20], esi
        c.esi = R32(c.ecx + 0x4u);  // 000A3A54 mov esi, [ecx+0x04]
        W32(c.esp + 0x24u, c.esi);  // 000A3A57 mov [esp+0x24], esi
        c.esi = R32(c.ecx + 0x8u);  // 000A3A5B mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000A3A5E mov ecx, [ecx+0x0C]
        W32(c.esp + 0x2Cu, c.ecx);  // 000A3A61 mov [esp+0x2C], ecx
        c.ecx = c.eax + 0x10u;  // 000A3A65 lea ecx, [eax+0x10]
        W32(c.esp + 0x28u, c.esi);  // 000A3A68 mov [esp+0x28], esi
        c.esi = R32(c.ecx);  // 000A3A6C mov esi, [ecx]
        W32(c.esp + 0x10u, c.esi);  // 000A3A6E mov [esp+0x10], esi
        c.esi = R32(c.ecx + 0x4u);  // 000A3A72 mov esi, [ecx+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A3A75 movaps xmm3, [esp+0x20]
        W32(c.esp + 0x14u, c.esi);  // 000A3A7A mov [esp+0x14], esi
        c.esi = R32(c.ecx + 0x8u);  // 000A3A7E mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000A3A81 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x1Cu, c.ecx);  // 000A3A84 mov [esp+0x1C], ecx
        c.ecx = c.eax + 0x20u;  // 000A3A88 lea ecx, [eax+0x20]
        W32(c.esp + 0x18u, c.esi);  // 000A3A8B mov [esp+0x18], esi
        c.esi = R32(c.ecx);  // 000A3A8F mov esi, [ecx]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000A3A91 movaps xmm6, [esp+0x10]
        W32(c.esp + 0x40u, c.esi);  // 000A3A96 mov [esp+0x40], esi
        c.esi = R32(c.ecx + 0x4u);  // 000A3A9A mov esi, [ecx+0x04]
        W32(c.esp + 0x44u, c.esi);  // 000A3A9D mov [esp+0x44], esi
        c.esi = R32(c.ecx + 0x8u);  // 000A3AA1 mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000A3AA4 mov ecx, [ecx+0x0C]
        c.eax = c.eax + 0x30u;  // 000A3AA7 add eax, 0x30
        W32(c.esp + 0x4Cu, c.ecx);  // 000A3AAA mov [esp+0x4C], ecx
        c.ecx = R32(c.eax);  // 000A3AAE mov ecx, [eax]
        W32(c.esp + 0x30u, c.ecx);  // 000A3AB0 mov [esp+0x30], ecx
        c.ecx = R32(c.eax + 0x4u);  // 000A3AB4 mov ecx, [eax+0x04]
        W32(c.esp + 0x34u, c.ecx);  // 000A3AB7 mov [esp+0x34], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000A3ABB mov ecx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000A3ABE mov eax, [eax+0x0C]
        c.xmm[1] = c.xmm[3];  // 000A3AC1 movaps xmm1, xmm3
        W32(c.esp + 0x48u, c.esi);  // 000A3AC4 mov [esp+0x48], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000A3AC8 movaps xmm5, [esp+0x40]
        { X86Xmm a = c.xmm[1], b = c.xmm[6]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[1]; }  // 000A3ACD shufps xmm1, xmm6, 0x44
        W32(c.esp + 0x38u, c.ecx);  // 000A3AD1 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.eax);  // 000A3AD5 mov [esp+0x3C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 000A3AD9 movaps xmm7, [esp+0x30]
        c.xmm[4] = c.xmm[5];  // 000A3ADE movaps xmm4, xmm5
        { X86Xmm a = c.xmm[4], b = c.xmm[7]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[1]; }  // 000A3AE1 shufps xmm4, xmm7, 0x44
        c.xmm[2] = c.xmm[1];  // 000A3AE5 movaps xmm2, xmm1
        { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[2]; }  // 000A3AE8 shufps xmm2, xmm4, 0x88
        { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[3]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[3]; }  // 000A3AEC shufps xmm1, xmm4, 0xDD
        c.xmm[4] = c.xmm[0];  // 000A3AF0 movaps xmm4, xmm0
        { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000A3AF3 shufps xmm4, xmm0, 0xAA
        { X86Xmm a = c.xmm[3], b = c.xmm[6]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000A3AF7 shufps xmm3, xmm6, 0xAA
        { X86Xmm a = c.xmm[5], b = c.xmm[7]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 000A3AFB shufps xmm5, xmm7, 0xAA
        { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[2]; }  // 000A3AFF shufps xmm3, xmm5, 0x88
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000A3B03 mulps xmm3, xmm4
        c.xmm[4] = c.xmm[0];  // 000A3B06 movaps xmm4, xmm0
        { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000A3B09 shufps xmm4, xmm0, 0x55
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A3B0D mulps xmm1, xmm4
        c.xmm[4] = c.xmm[0];  // 000A3B10 movaps xmm4, xmm0
        { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000A3B13 shufps xmm4, xmm0, 0x00
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000A3B17 mulps xmm2, xmm4
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000A3B1A addps xmm2, xmm1
        c.xmm[0] = c.xmm[2];  // 000A3B1D movaps xmm0, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000A3B20 addps xmm0, xmm3
    }
    LoadSS(c, 1, R32(c.ebp + 0x1Cu));  // 000A3B23 movss xmm1, dword ptr [ebp+0x1C]
    c.ecx = R32(c.ebp + 0x8u);  // 000A3B28 mov ecx, [ebp+0x08]
    c.esi = R32(c.ebp + 0xCu);  // 000A3B2B mov esi, [ebp+0x0C]
    ua = c.ecx; ub = c.esi;
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A3B30 shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A3B34 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A3B37 movaps [esp+0x40], xmm0
    if (ua == ub) goto loc_000A3B9A;  // 000A3B3C jz 0x000A3B9A
    LoadSS(c, 3, R32(c.esp + 0x48u));  // 000A3B3E movss xmm3, dword ptr [esp+0x48]
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 000A3B44 movss xmm4, dword ptr [esp+0x44]
    LoadSS(c, 5, R32(c.esp + 0x40u));  // 000A3B4A movss xmm5, dword ptr [esp+0x40]
    c.eax = c.ecx;  // 000A3B50 mov eax, ecx
    c.eax = c.eax - c.edx;  // 000A3B52 sub eax, edx
    c.eax = c.eax + 0x8u;  // 000A3B54 add eax, 0x08
    goto loc_000A3B60;  // 000A3B57 jmp 0x000A3B60
loc_000A3B60:
    LoadSS(c, 0, R32(c.ecx));  // 000A3B60 movss xmm0, dword ptr [ecx]
    LoadSS(c, 1, R32(c.edx + c.eax * 1 - 0x4u));  // 000A3B64 movss xmm1, dword ptr [edx+eax*1-0x04]
    LoadSS(c, 2, R32(c.eax + c.edx * 1));  // 000A3B6A movss xmm2, dword ptr [eax+edx*1]
    c.eax = c.eax + c.edx;  // 000A3B6F add eax, edx
    c.xmm[6] = c.xmm[5];  // 000A3B71 movaps xmm6, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[0].f[0];  // 000A3B74 addss xmm6, xmm0
    c.xmm[0] = c.xmm[4];  // 000A3B78 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A3B7B addss xmm0, xmm1
    W32(c.eax - 0x4u, c.xmm[0].u[0]);  // 000A3B7F movss [eax-0x04], xmm0
    c.ecx = c.ecx + c.edx;  // 000A3B84 add ecx, edx
    ua = c.ecx; ub = c.esi;
    c.xmm[0] = c.xmm[3];  // 000A3B88 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A3B8B addss xmm0, xmm2
    W32(c.eax - 0x8u, c.xmm[6].u[0]);  // 000A3B8F movss [eax-0x08], xmm6
    W32(c.eax, c.xmm[0].u[0]);  // 000A3B94 movss [eax], xmm0
    if (ua != ub) goto loc_000A3B60;  // 000A3B98 jnz 0x000A3B60
loc_000A3B9A:
    c.esi = Pop(c);  // 000A3B9A pop esi
    c.esp = c.ebp;  // 000A3B9B mov esp, ebp
    c.ebp = Pop(c);  // 000A3B9D pop ebp
    return Ret(c, 0x18);  // 000A3B9E ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A39F0) { decomp::exact::apsActionMoveFixed_Apply(ctx); }

namespace decomp::exact {
// apsActionForce_Apply: every particle's velocity gets the definition's force (+8, +0xc, +0x10) times the time step,
// in the emitter's frame when its flag (+0x14) is set
static void apsActionForce_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A3BB0 push ebp
    c.ebp = c.esp;  // 000A3BB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A3BB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x58u;  // 000A3BB6 sub esp, 0x58
    c.eax = R32(c.ecx + 0x4u);  // 000A3BB9 mov eax, [ecx+0x04]
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 000A3BBC movss xmm2, dword ptr [eax+0x10]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000A3BC1 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.ebp + 0x1Cu));  // 000A3BC6 movss xmm0, dword ptr [ebp+0x1C]
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 000A3BCB movss [esp+0x10], xmm2
    LoadSS(c, 2, R32(c.eax + 0xCu));  // 000A3BD1 movss xmm2, dword ptr [eax+0x0C]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 000A3BD6 movss [esp+0x14], xmm1
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000A3BDC movss [esp+0x08], xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A3BE2 shufps xmm0, xmm0, 0x00
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 000A3BE6 movss [esp+0x0C], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A3BEC movaps xmm1, [esp+0x08]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A3BF1 mulps xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 000A3BF4 movss xmm0, dword ptr [eax+0x14]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000A3BF9 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 000A3BFF mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 000A3C05 push esi
    c.esi = R32(c.ebp + 0x10u);  // 000A3C06 mov esi, [ebp+0x10]
    c.edx = R32(c.esi + 0x88u);  // 000A3C09 mov edx, [esi+0x88]
    Push(c, c.edi);  // 000A3C0F push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A3C10 movaps [esp+0x50], xmm1
    if (ua != 0) {  // 000A3C15 jz 0x000A3CF7
        c.eax = c.esi + 0x10u;  // 000A3C1B lea eax, [esi+0x10]
        c.ecx = c.eax;  // 000A3C1E mov ecx, eax
        c.edi = R32(c.ecx);  // 000A3C20 mov edi, [ecx]
        W32(c.esp + 0x20u, c.edi);  // 000A3C22 mov [esp+0x20], edi
        c.edi = R32(c.ecx + 0x4u);  // 000A3C26 mov edi, [ecx+0x04]
        W32(c.esp + 0x24u, c.edi);  // 000A3C29 mov [esp+0x24], edi
        c.edi = R32(c.ecx + 0x8u);  // 000A3C2D mov edi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000A3C30 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x2Cu, c.ecx);  // 000A3C33 mov [esp+0x2C], ecx
        c.ecx = c.eax + 0x10u;  // 000A3C37 lea ecx, [eax+0x10]
        W32(c.esp + 0x28u, c.edi);  // 000A3C3A mov [esp+0x28], edi
        c.edi = R32(c.ecx);  // 000A3C3E mov edi, [ecx]
        W32(c.esp + 0x10u, c.edi);  // 000A3C40 mov [esp+0x10], edi
        c.edi = R32(c.ecx + 0x4u);  // 000A3C44 mov edi, [ecx+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A3C47 movaps xmm3, [esp+0x20]
        W32(c.esp + 0x14u, c.edi);  // 000A3C4C mov [esp+0x14], edi
        c.edi = R32(c.ecx + 0x8u);  // 000A3C50 mov edi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000A3C53 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x1Cu, c.ecx);  // 000A3C56 mov [esp+0x1C], ecx
        c.ecx = c.eax + 0x20u;  // 000A3C5A lea ecx, [eax+0x20]
        W32(c.esp + 0x18u, c.edi);  // 000A3C5D mov [esp+0x18], edi
        c.edi = R32(c.ecx);  // 000A3C61 mov edi, [ecx]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000A3C63 movaps xmm6, [esp+0x10]
        W32(c.esp + 0x40u, c.edi);  // 000A3C68 mov [esp+0x40], edi
        c.edi = R32(c.ecx + 0x4u);  // 000A3C6C mov edi, [ecx+0x04]
        W32(c.esp + 0x44u, c.edi);  // 000A3C6F mov [esp+0x44], edi
        c.edi = R32(c.ecx + 0x8u);  // 000A3C73 mov edi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000A3C76 mov ecx, [ecx+0x0C]
        c.eax = c.eax + 0x30u;  // 000A3C79 add eax, 0x30
        W32(c.esp + 0x4Cu, c.ecx);  // 000A3C7C mov [esp+0x4C], ecx
        c.ecx = R32(c.eax);  // 000A3C80 mov ecx, [eax]
        W32(c.esp + 0x30u, c.ecx);  // 000A3C82 mov [esp+0x30], ecx
        c.ecx = R32(c.eax + 0x4u);  // 000A3C86 mov ecx, [eax+0x04]
        W32(c.esp + 0x34u, c.ecx);  // 000A3C89 mov [esp+0x34], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000A3C8D mov ecx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000A3C90 mov eax, [eax+0x0C]
        c.xmm[0] = c.xmm[3];  // 000A3C93 movaps xmm0, xmm3
        W32(c.esp + 0x48u, c.edi);  // 000A3C96 mov [esp+0x48], edi
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000A3C9A movaps xmm5, [esp+0x40]
        { X86Xmm a = c.xmm[0], b = c.xmm[6]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000A3C9F shufps xmm0, xmm6, 0x44
        W32(c.esp + 0x38u, c.ecx);  // 000A3CA3 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.eax);  // 000A3CA7 mov [esp+0x3C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 000A3CAB movaps xmm7, [esp+0x30]
        c.xmm[4] = c.xmm[5];  // 000A3CB0 movaps xmm4, xmm5
        { X86Xmm a = c.xmm[4], b = c.xmm[7]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[1]; }  // 000A3CB3 shufps xmm4, xmm7, 0x44
        c.xmm[2] = c.xmm[0];  // 000A3CB7 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[2]; }  // 000A3CBA shufps xmm2, xmm4, 0x88
        { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[3]; }  // 000A3CBE shufps xmm0, xmm4, 0xDD
        { X86Xmm a = c.xmm[3], b = c.xmm[6]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000A3CC2 shufps xmm3, xmm6, 0xAA
        { X86Xmm a = c.xmm[5], b = c.xmm[7]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 000A3CC6 shufps xmm5, xmm7, 0xAA
        c.xmm[4] = c.xmm[1];  // 000A3CCA movaps xmm4, xmm1
        { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000A3CCD shufps xmm4, xmm1, 0xAA
        { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[2]; }  // 000A3CD1 shufps xmm3, xmm5, 0x88
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000A3CD5 mulps xmm3, xmm4
        c.xmm[4] = c.xmm[1];  // 000A3CD8 movaps xmm4, xmm1
        { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000A3CDB shufps xmm4, xmm1, 0x55
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A3CDF mulps xmm0, xmm4
        c.xmm[4] = c.xmm[1];  // 000A3CE2 movaps xmm4, xmm1
        { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000A3CE5 shufps xmm4, xmm1, 0x00
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000A3CE9 mulps xmm2, xmm4
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000A3CEC addps xmm2, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000A3CEF addps xmm2, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A3CF2 movaps [esp+0x50], xmm2
    }
    c.eax = uint32_t(R8(c.esi + 0x97u));  // 000A3CF7 movzx eax, byte ptr [esi+0x97]
    c.ecx = R32(c.ebp + 0x8u);  // 000A3CFE mov ecx, [ebp+0x08]
    c.esi = R32(c.ebp + 0xCu);  // 000A3D01 mov esi, [ebp+0x0C]
    c.ecx = c.ecx + c.eax;  // 000A3D04 add ecx, eax
    c.esi = c.esi + c.eax;  // 000A3D06 add esi, eax
    if (c.ecx == c.esi) goto loc_000A3D6A;  // 000A3D0A jz 0x000A3D6A
    LoadSS(c, 3, R32(c.esp + 0x58u));  // 000A3D0C movss xmm3, dword ptr [esp+0x58]
    LoadSS(c, 4, R32(c.esp + 0x54u));  // 000A3D12 movss xmm4, dword ptr [esp+0x54]
    LoadSS(c, 5, R32(c.esp + 0x50u));  // 000A3D18 movss xmm5, dword ptr [esp+0x50]
    c.eax = c.ecx;  // 000A3D1E mov eax, ecx
    c.eax = c.eax - c.edx;  // 000A3D20 sub eax, edx
    c.eax = c.eax + 0x8u;  // 000A3D22 add eax, 0x08
    goto loc_000A3D30;  // 000A3D25 jmp 0x000A3D30
loc_000A3D30:
    LoadSS(c, 0, R32(c.ecx));  // 000A3D30 movss xmm0, dword ptr [ecx]
    LoadSS(c, 1, R32(c.edx + c.eax * 1 - 0x4u));  // 000A3D34 movss xmm1, dword ptr [edx+eax*1-0x04]
    LoadSS(c, 2, R32(c.eax + c.edx * 1));  // 000A3D3A movss xmm2, dword ptr [eax+edx*1]
    c.eax = c.eax + c.edx;  // 000A3D3F add eax, edx
    c.xmm[6] = c.xmm[5];  // 000A3D41 movaps xmm6, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[0].f[0];  // 000A3D44 addss xmm6, xmm0
    c.xmm[0] = c.xmm[4];  // 000A3D48 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A3D4B addss xmm0, xmm1
    W32(c.eax - 0x4u, c.xmm[0].u[0]);  // 000A3D4F movss [eax-0x04], xmm0
    c.ecx = c.ecx + c.edx;  // 000A3D54 add ecx, edx
    ua = c.ecx; ub = c.esi;
    c.xmm[0] = c.xmm[3];  // 000A3D58 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A3D5B addss xmm0, xmm2
    W32(c.eax - 0x8u, c.xmm[6].u[0]);  // 000A3D5F movss [eax-0x08], xmm6
    W32(c.eax, c.xmm[0].u[0]);  // 000A3D64 movss [eax], xmm0
    if (ua != ub) goto loc_000A3D30;  // 000A3D68 jnz 0x000A3D30
loc_000A3D6A:
    c.edi = Pop(c);  // 000A3D6A pop edi
    c.esi = Pop(c);  // 000A3D6B pop esi
    c.esp = c.ebp;  // 000A3D6C mov esp, ebp
    c.ebp = Pop(c);  // 000A3D6E pop ebp
    return Ret(c, 0x18);  // 000A3D6F ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A3BB0) { decomp::exact::apsActionForce_Apply(ctx); }

// the emitter's X, Y and Z axes: the first and end particles and the pool on the stack, three more unused (ret 0x18)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// apsActionAngleToEmitter{X,Y,Z}_Apply: the angle of one of the emitter's axes (its matrix row at the pool's +0x10,
// +0x20 or +0x30) seen in the view: apsAtan2 of the row's dot products with the view's two axes (0x909960 and
// 0x909970, each ((x x' + y y') + z z')), plus 0x909980 - 0x83ed0c, times 0x909984, at the x87's precision, written
// to every particle's angle (the byte offset at the pool's +0x92). Nothing when both dot products are 0
static void apsActionAngleToEmitter_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A1FA0 push ebp
    c.ebp = c.esp;  // 000A1FA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A1FA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 000A1FA6 sub esp, 0x28
    c.eax = R32(c.ebp + 0x10u);  // 000A1FA9 mov eax, [ebp+0x10]
    c.edx = R32(c.ebp + 0x8u);  // 000A1FAC mov edx, [ebp+0x08]
    c.ecx = R32(c.eax + 0x10u);  // 000A1FAF mov ecx, [eax+0x10]
    LoadSS(c, 0, R32(0x909980u));  // 000A1FB2 movss xmm0, dword ptr [0x00909980]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ED0Cu);  // 000A1FBA subss xmm0, [0x0083ED0C]
    { uint32_t ea = (uint32_t)(0x909960u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A1FC2 movaps xmm2, [0x00909960]
    Push(c, c.esi);  // 000A1FC9 push esi
    c.esi = uint32_t(R8(c.eax + 0x92u));  // 000A1FCA movzx esi, byte ptr [eax+0x92]
    c.eax = c.eax + 0x10u;  // 000A1FD1 add eax, 0x10
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000A1FD4 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x909984u));  // 000A1FDA movss xmm0, dword ptr [0x00909984]
    Push(c, c.edi);  // 000A1FE2 push edi
    c.edi = R32(c.eax + 0x78u);  // 000A1FE3 mov edi, [eax+0x78]
    c.esi = c.esi + c.edx;  // 000A1FE6 add esi, edx
    c.edx = R32(c.eax + 0x4u);  // 000A1FE8 mov edx, [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A1FEB movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.ecx);  // 000A1FF1 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A1FF5 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000A1FF8 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000A1FFC mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000A1FFF mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000A2003 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A2007 movaps xmm1, [esp+0x10]
    c.xmm[0] = c.xmm[1];  // 000A200C movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A200F mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000A2012 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A2015 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A2019 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A201C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A2020 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2024 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2028 movaps [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(0x909970u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A202D movaps xmm0, [0x00909970]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A2034 mulps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000A2037 movaps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A203A movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A203D shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A2041 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2045 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A2049 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 000A204D movss xmm1, dword ptr [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2053 movaps [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 000A2058 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 000A205E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A2062 jp 0x000A2073
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 000A2064 movss xmm1, dword ptr [esp+0x10]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 000A206D lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000A20AA;  // 000A2071 jnp 0x000A20AA
    }
    c.eax = R32(c.esp + 0x10u);  // 000A2073 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x20u);  // 000A2077 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 000A207B push eax
    Push(c, c.ecx);  // 000A207C push ecx
    CallAt(c, 0x000A4AC0, 0x000A2082);  // 000A207D call 0x000A4AC0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A2082 fadd [esp+0x10]
    c.eax = R32(c.ebp + 0xCu);  // 000A2086 mov eax, [ebp+0x0C]
    c.esp = c.esp + 0x8u;  // 000A2089 add esp, 0x08
    ua = c.esi; ub = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A208E fmul [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 000A2092 fstp [esp+0x0C]
    if (ua >= ub) goto loc_000A20AA;  // 000A2096 jnb 0x000A20AA
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A2098 movss xmm0, dword ptr [esp+0x0C]
    c.edi = c.edi;  // 000A209E mov edi, edi
loc_000A20A0:
    W32(c.esi, c.xmm[0].u[0]);  // 000A20A0 movss [esi], xmm0
    c.esi = c.esi + c.edi;  // 000A20A4 add esi, edi
    if (c.esi < c.eax) goto loc_000A20A0;  // 000A20A8 jb 0x000A20A0
loc_000A20AA:
    c.edi = Pop(c);  // 000A20AA pop edi
    c.esi = Pop(c);  // 000A20AB pop esi
    c.esp = c.ebp;  // 000A20AC mov esp, ebp
    c.ebp = Pop(c);  // 000A20AE pop ebp
    return Ret(c, 0x18);  // 000A20AF ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A1FA0) { decomp::exact::apsActionAngleToEmitter_Apply(ctx); }

namespace decomp::exact {
static void apsActionAngleToEmitter_Apply_000A20C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A20C0 push ebp
    c.ebp = c.esp;  // 000A20C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A20C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 000A20C6 sub esp, 0x28
    c.eax = R32(c.ebp + 0x10u);  // 000A20C9 mov eax, [ebp+0x10]
    c.edx = R32(c.ebp + 0x8u);  // 000A20CC mov edx, [ebp+0x08]
    LoadSS(c, 0, R32(0x909980u));  // 000A20CF movss xmm0, dword ptr [0x00909980]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ED0Cu);  // 000A20D7 subss xmm0, [0x0083ED0C]
    { uint32_t ea = (uint32_t)(0x909960u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A20DF movaps xmm2, [0x00909960]
    Push(c, c.esi);  // 000A20E6 push esi
    c.esi = uint32_t(R8(c.eax + 0x92u));  // 000A20E7 movzx esi, byte ptr [eax+0x92]
    c.eax = c.eax + 0x20u;  // 000A20EE add eax, 0x20
    Push(c, c.edi);  // 000A20F1 push edi
    c.edi = R32(c.eax + 0x68u);  // 000A20F2 mov edi, [eax+0x68]
    c.ecx = R32(c.eax);  // 000A20F5 mov ecx, [eax]
    c.esi = c.esi + c.edx;  // 000A20F7 add esi, edx
    c.edx = R32(c.eax + 0x4u);  // 000A20F9 mov edx, [eax+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000A20FC movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x909984u));  // 000A2102 movss xmm0, dword ptr [0x00909984]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A210A movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.ecx);  // 000A2110 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A2114 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000A2117 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000A211B mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000A211E mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000A2122 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A2126 movaps xmm1, [esp+0x10]
    c.xmm[0] = c.xmm[1];  // 000A212B movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A212E mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000A2131 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A2134 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A2138 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A213B shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A213F addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2143 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2147 movaps [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(0x909970u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A214C movaps xmm0, [0x00909970]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A2153 mulps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000A2156 movaps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A2159 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A215C shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A2160 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2164 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A2168 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 000A216C movss xmm1, dword ptr [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2172 movaps [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 000A2177 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 000A217D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A2181 jp 0x000A2192
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 000A2183 movss xmm1, dword ptr [esp+0x10]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 000A218C lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000A21CA;  // 000A2190 jnp 0x000A21CA
    }
    c.eax = R32(c.esp + 0x10u);  // 000A2192 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x20u);  // 000A2196 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 000A219A push eax
    Push(c, c.ecx);  // 000A219B push ecx
    CallAt(c, 0x000A4AC0, 0x000A21A1);  // 000A219C call 0x000A4AC0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A21A1 fadd [esp+0x10]
    c.eax = R32(c.ebp + 0xCu);  // 000A21A5 mov eax, [ebp+0x0C]
    c.esp = c.esp + 0x8u;  // 000A21A8 add esp, 0x08
    ua = c.esi; ub = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A21AD fmul [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 000A21B1 fstp [esp+0x0C]
    if (ua >= ub) goto loc_000A21CA;  // 000A21B5 jnb 0x000A21CA
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A21B7 movss xmm0, dword ptr [esp+0x0C]
    c.ecx = c.ecx;  // 000A21BD lea ecx, [ecx]
loc_000A21C0:
    W32(c.esi, c.xmm[0].u[0]);  // 000A21C0 movss [esi], xmm0
    c.esi = c.esi + c.edi;  // 000A21C4 add esi, edi
    if (c.esi < c.eax) goto loc_000A21C0;  // 000A21C8 jb 0x000A21C0
loc_000A21CA:
    c.edi = Pop(c);  // 000A21CA pop edi
    c.esi = Pop(c);  // 000A21CB pop esi
    c.esp = c.ebp;  // 000A21CC mov esp, ebp
    c.ebp = Pop(c);  // 000A21CE pop ebp
    return Ret(c, 0x18);  // 000A21CF ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A20C0) { decomp::exact::apsActionAngleToEmitter_Apply_000A20C0(ctx); }

namespace decomp::exact {
static void apsActionAngleToEmitter_Apply_000A21E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A21E0 push ebp
    c.ebp = c.esp;  // 000A21E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A21E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 000A21E6 sub esp, 0x28
    c.eax = R32(c.ebp + 0x10u);  // 000A21E9 mov eax, [ebp+0x10]
    c.edx = R32(c.ebp + 0x8u);  // 000A21EC mov edx, [ebp+0x08]
    LoadSS(c, 0, R32(0x909980u));  // 000A21EF movss xmm0, dword ptr [0x00909980]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ED0Cu);  // 000A21F7 subss xmm0, [0x0083ED0C]
    { uint32_t ea = (uint32_t)(0x909960u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A21FF movaps xmm2, [0x00909960]
    Push(c, c.esi);  // 000A2206 push esi
    c.esi = uint32_t(R8(c.eax + 0x92u));  // 000A2207 movzx esi, byte ptr [eax+0x92]
    c.eax = c.eax + 0x30u;  // 000A220E add eax, 0x30
    Push(c, c.edi);  // 000A2211 push edi
    c.edi = R32(c.eax + 0x58u);  // 000A2212 mov edi, [eax+0x58]
    c.ecx = R32(c.eax);  // 000A2215 mov ecx, [eax]
    c.esi = c.esi + c.edx;  // 000A2217 add esi, edx
    c.edx = R32(c.eax + 0x4u);  // 000A2219 mov edx, [eax+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000A221C movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x909984u));  // 000A2222 movss xmm0, dword ptr [0x00909984]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A222A movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.ecx);  // 000A2230 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A2234 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000A2237 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000A223B mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000A223E mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000A2242 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A2246 movaps xmm1, [esp+0x10]
    c.xmm[0] = c.xmm[1];  // 000A224B movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A224E mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000A2251 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A2254 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A2258 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A225B shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A225F addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2263 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2267 movaps [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(0x909970u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A226C movaps xmm0, [0x00909970]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A2273 mulps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000A2276 movaps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A2279 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A227C shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A2280 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2284 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A2288 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 000A228C movss xmm1, dword ptr [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2292 movaps [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 000A2297 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 000A229D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A22A1 jp 0x000A22B2
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 000A22A3 movss xmm1, dword ptr [esp+0x10]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 000A22AC lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000A22EA;  // 000A22B0 jnp 0x000A22EA
    }
    c.eax = R32(c.esp + 0x10u);  // 000A22B2 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x20u);  // 000A22B6 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 000A22BA push eax
    Push(c, c.ecx);  // 000A22BB push ecx
    CallAt(c, 0x000A4AC0, 0x000A22C1);  // 000A22BC call 0x000A4AC0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A22C1 fadd [esp+0x10]
    c.eax = R32(c.ebp + 0xCu);  // 000A22C5 mov eax, [ebp+0x0C]
    c.esp = c.esp + 0x8u;  // 000A22C8 add esp, 0x08
    ua = c.esi; ub = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A22CD fmul [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 000A22D1 fstp [esp+0x0C]
    if (ua >= ub) goto loc_000A22EA;  // 000A22D5 jnb 0x000A22EA
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A22D7 movss xmm0, dword ptr [esp+0x0C]
    c.ecx = c.ecx;  // 000A22DD lea ecx, [ecx]
loc_000A22E0:
    W32(c.esi, c.xmm[0].u[0]);  // 000A22E0 movss [esi], xmm0
    c.esi = c.esi + c.edi;  // 000A22E4 add esi, edi
    if (c.esi < c.eax) goto loc_000A22E0;  // 000A22E8 jb 0x000A22E0
loc_000A22EA:
    c.edi = Pop(c);  // 000A22EA pop edi
    c.esi = Pop(c);  // 000A22EB pop esi
    c.esp = c.ebp;  // 000A22EC mov esp, ebp
    c.ebp = Pop(c);  // 000A22EE pop ebp
    return Ret(c, 0x18);  // 000A22EF ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A21E0) { decomp::exact::apsActionAngleToEmitter_Apply_000A21E0(ctx); }

namespace decomp::exact {
// apsActionFrenetMove_Apply: each particle moves along its own Frenet frame. Its velocity is its tangent times the
// speed (def +8); the tangent turns towards the normal by the curvature and the binormal away from it by the torsion
// (each times the time step), both are made unit length and the normal is their cross product. Then the curvature
// and torsion each drift by a random rate between the definition's min (+0xc, +0x1c) and max (+0x10, +0x20) times
// the time step and are clamped to [+0x14, +0x18] and [+0x24, +0x28]. Every vector is read back from the particle
// before each step, as the game does. eax, ecx and edx as the game's loop leaves them, xmm0 the last torsion
static void apsActionFrenetMove_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A2300 push ebp
    c.ebp = c.esp;  // 000A2301 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A2303 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x184u;  // 000A2306 sub esp, 0x184
    Push(c, c.ebx);  // 000A230C push ebx
    Push(c, c.esi);  // 000A230D push esi
    Push(c, c.edi);  // 000A230E push edi
    c.eax = R32(c.ecx + 0x4u);  // 000A230F mov eax, [ecx+0x04]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 000A2312 movss xmm0, dword ptr [eax+0x14]
    LoadSS(c, 4, R32(c.eax + 0xCu));  // 000A2317 movss xmm4, dword ptr [eax+0x0C]
    LoadSS(c, 5, R32(c.eax + 0x1Cu));  // 000A231C movss xmm5, dword ptr [eax+0x1C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000A2321 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 3, R32(c.eax + 0x20u));  // 000A2326 movss xmm3, dword ptr [eax+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 000A232B movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 000A2331 movss xmm0, dword ptr [eax+0x18]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 000A2336 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.eax + 0x24u));  // 000A233C movss xmm0, dword ptr [eax+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000A2341 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax + 0x28u));  // 000A2347 movss xmm0, dword ptr [eax+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000A234C movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 000A2352 movss xmm0, dword ptr [eax+0x10]
    c.eax = R32(c.ebp + 0x10u);  // 000A2357 mov eax, [ebp+0x10]
    c.edx = R32(c.eax + 0x88u);  // 000A235A mov edx, [eax+0x88]
    c.ecx = uint32_t(R8(c.eax + 0x97u));  // 000A2360 movzx ecx, byte ptr [eax+0x97]
    W32(c.esp + 0x104u, c.edx);  // 000A2367 mov [esp+0x104], edx
    c.edx = uint32_t(R8(c.eax + 0x9Cu));  // 000A236E movzx edx, byte ptr [eax+0x9C]
    c.ebx = R32(c.ebp + 0x8u);  // 000A2375 mov ebx, [ebp+0x08]
    c.ecx = c.ecx + c.ebx;  // 000A2378 add ecx, ebx
    c.edx = c.edx + c.ebx;  // 000A237A add edx, ebx
    W32(c.esp + 0x1Cu, c.ecx);  // 000A237C mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x88u);  // 000A2380 mov ecx, [eax+0x88]
    W32(c.esp + 0x10u, c.edx);  // 000A2386 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x88u);  // 000A238A mov edx, [eax+0x88]
    c.esi = uint32_t(R8(c.eax + 0x9Eu));  // 000A2390 movzx esi, byte ptr [eax+0x9E]
    c.edi = uint32_t(R8(c.eax + 0x9Du));  // 000A2397 movzx edi, byte ptr [eax+0x9D]
    W32(c.esp + 0x20u, c.ecx);  // 000A239E mov [esp+0x20], ecx
    c.ecx = uint32_t(R8(c.eax + 0x9Bu));  // 000A23A2 movzx ecx, byte ptr [eax+0x9B]
    W32(c.esp + 0x14u, c.edx);  // 000A23A9 mov [esp+0x14], edx
    W32(c.esp + 0xF4u, c.edx);  // 000A23AD mov [esp+0xF4], edx
    W32(c.esp + 0x10Cu, c.edx);  // 000A23B4 mov [esp+0x10C], edx
    c.edx = uint32_t(R8(c.eax + 0x9Fu));  // 000A23BB movzx edx, byte ptr [eax+0x9F]
    c.eax = R32(c.eax + 0x88u);  // 000A23C2 mov eax, [eax+0x88]
    c.ecx = c.ecx + c.ebx;  // 000A23C8 add ecx, ebx
    c.edi = c.edi + c.ebx;  // 000A23CA add edi, ebx
    c.esi = c.esi + c.ebx;  // 000A23CC add esi, ebx
    c.edx = c.edx + c.ebx;  // 000A23CE add edx, ebx
    c.ebx = R32(c.ebp + 0xCu);  // 000A23D0 mov ebx, [ebp+0x0C]
    W32(c.esp + 0xFCu, c.eax);  // 000A23D3 mov [esp+0xFC], eax
    c.eax = R32(c.esp + 0x1Cu);  // 000A23DA mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x54u, c.xmm[4].u[0]);  // 000A23E0 movss [esp+0x54], xmm4
    W32(c.esp + 0x50u, c.xmm[5].u[0]);  // 000A23E6 movss [esp+0x50], xmm5
    if (ua >= ub) goto loc_000A28F6;  // 000A23EC jnb 0x000A28F6
    LoadSS(c, 2, R32(c.ebp + 0x1Cu));  // 000A23F2 movss xmm2, dword ptr [ebp+0x1C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 000A23F7 subss xmm3, xmm5
    LoadSS(c, 5, R32(c.esp + 0xDCu));  // 000A23FB movss xmm5, dword ptr [esp+0xDC]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 000A2404 movss xmm1, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 000A2408 subss xmm0, xmm4
    LoadSS(c, 4, R32(c.esp + 0xBCu));  // 000A240C movss xmm4, dword ptr [esp+0xBC]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A2415 shufps xmm1, xmm1, 0x00
    W32(c.esp + 0x5Cu, c.xmm[3].u[0]);  // 000A2419 movss [esp+0x5C], xmm3
    LoadSS(c, 3, R32(c.esp + 0xACu));  // 000A241F movss xmm3, dword ptr [esp+0xAC]
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A2428 movaps [esp+0x120], xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000A2430 shufps xmm2, xmm2, 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 000A2434 movss [esp+0x4C], xmm0
    goto loc_000A2450;  // 000A243A jmp 0x000A2450
loc_000A243C:
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A243C movaps xmm1, [esp+0x120]
    goto loc_000A2450;  // 000A2444 jmp 0x000A2450
loc_000A2450:
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2450 movups xmm0, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A2453 mulps xmm0, xmm1
    c.ebx = c.esp + 0xA0u;  // 000A2456 lea ebx, [esp+0xA0]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A245D movups [ebx], xmm0
    c.ebx = R32(c.esp + 0xA0u);  // 000A2460 mov ebx, [esp+0xA0]
    W32(c.eax, c.ebx);  // 000A2467 mov [eax], ebx
    c.ebx = R32(c.esp + 0xA4u);  // 000A2469 mov ebx, [esp+0xA4]
    W32(c.eax + 0x4u, c.ebx);  // 000A2470 mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0xA8u);  // 000A2473 mov ebx, [esp+0xA8]
    W32(c.eax + 0x8u, c.ebx);  // 000A247A mov [eax+0x08], ebx
    c.eax = R32(c.esp + 0x10u);  // 000A247D mov eax, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2481 movups xmm0, [eax]
    c.xmm[1] = c.xmm[3];  // 000A2484 movaps xmm1, xmm3
    LoadSS(c, 1, R32(c.esi));  // 000A2487 movss xmm1, dword ptr [esi]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A248B shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A248F mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A2492 movups xmm1, [ecx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A2495 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000A2498 addps xmm1, xmm0
    c.eax = c.esp + 0xB0u;  // 000A249B lea eax, [esp+0xB0]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A24A2 movups [eax], xmm1
    c.ebx = R32(c.esp + 0xB0u);  // 000A24A5 mov ebx, [esp+0xB0]
    c.eax = c.ecx;  // 000A24AC mov eax, ecx
    W32(c.eax, c.ebx);  // 000A24AE mov [eax], ebx
    c.ebx = R32(c.esp + 0xB4u);  // 000A24B0 mov ebx, [esp+0xB4]
    W32(c.eax + 0x4u, c.ebx);  // 000A24B7 mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0xB8u);  // 000A24BA mov ebx, [esp+0xB8]
    W32(c.eax + 0x8u, c.ebx);  // 000A24C1 mov [eax+0x08], ebx
    LoadSS(c, 1, R32(c.edx));  // 000A24C4 movss xmm1, dword ptr [edx]
    c.eax = R32(c.esp + 0x10u);  // 000A24C8 mov eax, [esp+0x10]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A24CC shufps xmm1, xmm1, 0x00
    c.xmm[0] = c.xmm[4];  // 000A24D0 movaps xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A24D3 movups xmm0, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A24D6 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A24D9 movups xmm1, [edi]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A24DC mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000A24DF subps xmm1, xmm0
    c.eax = c.esp + 0xD0u;  // 000A24E2 lea eax, [esp+0xD0]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A24E9 movups [eax], xmm1
    c.ebx = R32(c.esp + 0xD0u);  // 000A24EC mov ebx, [esp+0xD0]
    c.eax = c.edi;  // 000A24F3 mov eax, edi
    W32(c.eax, c.ebx);  // 000A24F5 mov [eax], ebx
    c.ebx = R32(c.esp + 0xD4u);  // 000A24F7 mov ebx, [esp+0xD4]
    W32(c.eax + 0x4u, c.ebx);  // 000A24FE mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0xD8u);  // 000A2501 mov ebx, [esp+0xD8]
    W32(c.eax + 0x8u, c.ebx);  // 000A2508 mov [eax+0x08], ebx
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A250B movups xmm1, [ecx]
    c.xmm[0] = c.xmm[5];  // 000A250E movaps xmm0, xmm5
    c.xmm[0] = c.xmm[1];  // 000A2511 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A2514 mulps xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 000A2517 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 000A251A movaps xmm7, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 000A251D shufps xmm6, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000A2521 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000A2525 addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000A2529 addss xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x170u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A252D movaps [esp+0x170], xmm0
    LoadSS(c, 6, R32(c.esp + 0x170u));  // 000A2535 movss xmm6, dword ptr [esp+0x170]
    SetHigh8(c.eax, LahfOf(c.xmm[6].f[0], F(0x83EAFCu)));  // 000A2545 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A2549 jnp 0x000A25B4
        { uint32_t ea = (uint32_t)(0x7C8BA0u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000A254B movaps xmm6, [0x007C8BA0]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[6].u[i], b = v.u[i]; c.xmm[6].u[i] = ~a & b; } }  // 000A2552 andnps xmm6, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 000A2555 movaps [esp+0x30], xmm6
        { float a = c.xmm[0].f[0], b = c.xmm[6].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A255A rsqrtss xmm0, xmm6
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A255E movss [esp+0x30], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2564 movaps xmm0, [esp+0x30]
        c.xmm[7] = c.xmm[0];  // 000A2569 movaps xmm7, xmm0
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 000A256C mulss xmm7, xmm0
        { uint32_t ea = (uint32_t)(0x7C8BE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2570 movaps xmm0, [0x007C8BE0]
        { uint32_t ea = (uint32_t)(c.esp + 0x150u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 000A2577 movaps [esp+0x150], xmm6
        c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esp + 0x150u);  // 000A257F mulss xmm7, [esp+0x150]
        { uint32_t ea = (uint32_t)(0x7C8BF0u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000A2588 movaps xmm6, [0x007C8BF0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 000A258F subss xmm0, xmm7
        c.xmm[7] = c.xmm[0];  // 000A2593 movaps xmm7, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2596 movaps xmm0, [esp+0x30]
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 000A259B mulss xmm7, xmm0
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 000A259F mulss xmm7, xmm6
        { uint32_t ea = (uint32_t)(c.esp + 0x130u); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 000A25A3 movaps [esp+0x130], xmm7
        c.eax = c.esp + 0x130u;  // 000A25AB lea eax, [esp+0x130]
        goto loc_000A25B9;  // 000A25B2 jmp 0x000A25B9
    }
    c.eax = 0x7C8C20u;  // 000A25B4 mov eax, 0x7C8C20
loc_000A25B9:
    c.ebx = R32(c.eax);  // 000A25B9 mov ebx, [eax]
    W32(c.esp + 0xC0u, c.ebx);  // 000A25BB mov [esp+0xC0], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000A25C2 mov ebx, [eax+0x04]
    W32(c.esp + 0xC4u, c.ebx);  // 000A25C5 mov [esp+0xC4], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000A25CC mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A25CF mov eax, [eax+0x0C]
    W32(c.esp + 0xCCu, c.eax);  // 000A25D2 mov [esp+0xCC], eax
    W32(c.esp + 0xC8u, c.ebx);  // 000A25D9 mov [esp+0xC8], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A25E0 movaps xmm0, [esp+0xC0]
    c.xmm[6] = c.xmm[0];  // 000A25E8 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[0]; c.xmm[6].u[1] = a.u[0]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[0]; }  // 000A25EB shufps xmm6, xmm0, 0x00
    LoadSS(c, 0, R32(c.esp + 0xECu));  // 000A25EF movss xmm0, dword ptr [esp+0xEC]
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A25F8 mulps xmm1, xmm6
    c.eax = c.esp + 0xE0u;  // 000A25FB lea eax, [esp+0xE0]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A2602 movups [eax], xmm1
    LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 000A2605 movss xmm1, dword ptr [esp+0x8C]
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 000A260E movss [esp+0xEC], xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2617 movups xmm0, [eax]
    c.eax = c.esp + 0x80u;  // 000A261A lea eax, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2621 movups [eax], xmm0
    c.ebx = R32(c.esp + 0x80u);  // 000A2624 mov ebx, [esp+0x80]
    c.eax = c.ecx;  // 000A262B mov eax, ecx
    W32(c.eax, c.ebx);  // 000A262D mov [eax], ebx
    c.ebx = R32(c.esp + 0x84u);  // 000A262F mov ebx, [esp+0x84]
    W32(c.eax + 0x4u, c.ebx);  // 000A2636 mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0x88u);  // 000A2639 mov ebx, [esp+0x88]
    W32(c.eax + 0x8u, c.ebx);  // 000A2640 mov [eax+0x08], ebx
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 000A2643 movss [esp+0x8C], xmm1
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A264C movups xmm1, [edi]
    c.xmm[0] = c.xmm[1];  // 000A264F movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A2652 mulps xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 000A2655 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 000A2658 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 000A265B shufps xmm6, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000A265F shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000A2663 addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000A2667 addss xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x140u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A266B movaps [esp+0x140], xmm0
    LoadSS(c, 6, R32(c.esp + 0x140u));  // 000A2673 movss xmm6, dword ptr [esp+0x140]
    SetHigh8(c.eax, LahfOf(c.xmm[6].f[0], F(0x83EAFCu)));  // 000A2683 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A2687 jnp 0x000A26F2
        { uint32_t ea = (uint32_t)(0x7C8BA0u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000A2689 movaps xmm6, [0x007C8BA0]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[6].u[i], b = v.u[i]; c.xmm[6].u[i] = ~a & b; } }  // 000A2690 andnps xmm6, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 000A2693 movaps [esp+0x30], xmm6
        { float a = c.xmm[0].f[0], b = c.xmm[6].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A2698 rsqrtss xmm0, xmm6
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A269C movss [esp+0x30], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A26A2 movaps xmm0, [esp+0x30]
        c.xmm[7] = c.xmm[0];  // 000A26A7 movaps xmm7, xmm0
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 000A26AA mulss xmm7, xmm0
        { uint32_t ea = (uint32_t)(0x7C8BE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A26AE movaps xmm0, [0x007C8BE0]
        { uint32_t ea = (uint32_t)(c.esp + 0x160u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 000A26B5 movaps [esp+0x160], xmm6
        c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esp + 0x160u);  // 000A26BD mulss xmm7, [esp+0x160]
        { uint32_t ea = (uint32_t)(0x7C8BF0u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000A26C6 movaps xmm6, [0x007C8BF0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 000A26CD subss xmm0, xmm7
        c.xmm[7] = c.xmm[0];  // 000A26D1 movaps xmm7, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A26D4 movaps xmm0, [esp+0x30]
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 000A26D9 mulss xmm7, xmm0
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 000A26DD mulss xmm7, xmm6
        { uint32_t ea = (uint32_t)(c.esp + 0x180u); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 000A26E1 movaps [esp+0x180], xmm7
        c.eax = c.esp + 0x180u;  // 000A26E9 lea eax, [esp+0x180]
        goto loc_000A26F7;  // 000A26F0 jmp 0x000A26F7
    }
    c.eax = 0x7C8C20u;  // 000A26F2 mov eax, 0x7C8C20
loc_000A26F7:
    c.ebx = R32(c.eax);  // 000A26F7 mov ebx, [eax]
    W32(c.esp + 0x90u, c.ebx);  // 000A26F9 mov [esp+0x90], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000A2700 mov ebx, [eax+0x04]
    W32(c.esp + 0x94u, c.ebx);  // 000A2703 mov [esp+0x94], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000A270A mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A270D mov eax, [eax+0x0C]
    W32(c.esp + 0x9Cu, c.eax);  // 000A2710 mov [esp+0x9C], eax
    W32(c.esp + 0x98u, c.ebx);  // 000A2717 mov [esp+0x98], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A271E movaps xmm0, [esp+0x90]
    c.xmm[6] = c.xmm[0];  // 000A2726 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[0]; c.xmm[6].u[1] = a.u[0]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[0]; }  // 000A2729 shufps xmm6, xmm0, 0x00
    LoadSS(c, 0, R32(c.esp + 0x11Cu));  // 000A272D movss xmm0, dword ptr [esp+0x11C]
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A2736 mulps xmm1, xmm6
    c.eax = c.esp + 0x110u;  // 000A2739 lea eax, [esp+0x110]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A2740 movups [eax], xmm1
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 000A2743 movss xmm1, dword ptr [esp+0x6C]
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 000A2749 movss [esp+0x11C], xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2752 movups xmm0, [eax]
    c.eax = c.esp + 0x60u;  // 000A2755 lea eax, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2759 movups [eax], xmm0
    c.ebx = R32(c.esp + 0x60u);  // 000A275C mov ebx, [esp+0x60]
    c.eax = c.edi;  // 000A2760 mov eax, edi
    W32(c.eax, c.ebx);  // 000A2762 mov [eax], ebx
    c.ebx = R32(c.esp + 0x64u);  // 000A2764 mov ebx, [esp+0x64]
    W32(c.eax + 0x4u, c.ebx);  // 000A2768 mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0x68u);  // 000A276B mov ebx, [esp+0x68]
    W32(c.eax + 0x8u, c.ebx);  // 000A276F mov [eax+0x08], ebx
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2772 movups xmm0, [ecx]
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 000A2775 movss [esp+0x6C], xmm1
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A277B movups xmm1, [edi]
    c.xmm[6] = c.xmm[0];  // 000A277E movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[3]; }  // 000A2781 shufps xmm6, xmm0, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000A2785 mulps xmm6, xmm1
    c.xmm[7] = c.xmm[1];  // 000A2788 movaps xmm7, xmm1
    { X86Xmm a = c.xmm[7], b = c.xmm[1]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[3]; }  // 000A278B shufps xmm7, xmm1, 0xC9
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 000A278F movss xmm1, dword ptr [esp+0x7C]
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A2795 mulps xmm0, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A2798 subps xmm0, xmm6
    c.eax = c.esp + 0x70u;  // 000A279B lea eax, [esp+0x70]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000A279F shufps xmm0, xmm0, 0xC9
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A27A3 movups [eax], xmm0
    c.ebx = R32(c.esp + 0x70u);  // 000A27A6 mov ebx, [esp+0x70]
    c.eax = R32(c.esp + 0x10u);  // 000A27AA mov eax, [esp+0x10]
    W32(c.eax, c.ebx);  // 000A27AE mov [eax], ebx
    c.ebx = R32(c.esp + 0x74u);  // 000A27B0 mov ebx, [esp+0x74]
    W32(c.eax + 0x4u, c.ebx);  // 000A27B4 mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0x78u);  // 000A27B7 mov ebx, [esp+0x78]
    W32(c.eax + 0x8u, c.ebx);  // 000A27BB mov [eax+0x08], ebx
    c.ebx = R32(0x909F6Cu);  // 000A27BE mov ebx, [0x00909F6C]
    LoadSS(c, 0, R32(0x83EB20u));  // 000A27C4 movss xmm0, dword ptr [0x0083EB20]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0x3E39B193u));  // 000A27CC imul ebx, ebx, 0x3E39B193
    c.eax = 0x3039u;  // 000A27D2 mov eax, 0x3039
    c.eax = c.eax - c.ebx;  // 000A27D7 sub eax, ebx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A27D9 and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 000A27DE mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 000A27E3 shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000A27E6 or eax, 0x3F800000
    W32(c.esp + 0x18u, c.eax);  // 000A27EB mov [esp+0x18], eax
    LoadSS(c, 6, R32(c.esp + 0x18u));  // 000A27EF movss xmm6, dword ptr [esp+0x18]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 000A27F5 subss xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x4Cu);  // 000A27F9 mulss xmm6, [esp+0x4C]
    c.xmm[6].f[0] = c.xmm[6].f[0] + F(c.esp + 0x54u);  // 000A27FF addss xmm6, [esp+0x54]
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 000A2805 movss [esp+0x7C], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x1Cu));  // 000A280B movss xmm1, dword ptr [ebp+0x1C]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 000A2810 mulss xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] + F(c.esi);  // 000A2814 addss xmm6, [esi]
    W32(c.esi, c.xmm[6].u[0]);  // 000A2818 movss [esi], xmm6
    c.ebx = R32(0x909F6Cu);  // 000A281C mov ebx, [0x00909F6C]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0x3E39B193u));  // 000A2822 imul ebx, ebx, 0x3E39B193
    c.eax = 0x3039u;  // 000A2828 mov eax, 0x3039
    c.eax = c.eax - c.ebx;  // 000A282D sub eax, ebx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A282F and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 000A2834 mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 000A2839 shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000A283C or eax, 0x3F800000
    W32(c.esp + 0x18u, c.eax);  // 000A2841 mov [esp+0x18], eax
    LoadSS(c, 6, R32(c.esp + 0x18u));  // 000A2845 movss xmm6, dword ptr [esp+0x18]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 000A284B subss xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x5Cu);  // 000A284F mulss xmm6, [esp+0x5C]
    c.xmm[6].f[0] = c.xmm[6].f[0] + F(c.esp + 0x50u);  // 000A2855 addss xmm6, [esp+0x50]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 000A285B mulss xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] + F(c.edx);  // 000A285F addss xmm6, [edx]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 000A2863 movss xmm1, dword ptr [esp+0x24]
    W32(c.edx, c.xmm[6].u[0]);  // 000A2869 movss [edx], xmm6
    LoadSS(c, 0, R32(c.esi));  // 000A286D movss xmm0, dword ptr [esi]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 000A2874 jnbe 0x000A2881
        LoadSS(c, 1, R32(c.esp + 0x58u));  // 000A2876 movss xmm1, dword ptr [esp+0x58]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_000A2884;  // 000A287F jbe 0x000A2884
    }
    c.xmm[0] = c.xmm[1];  // 000A2881 movaps xmm0, xmm1
loc_000A2884:
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 000A2884 movss xmm1, dword ptr [esp+0x28]
    W32(c.esi, c.xmm[0].u[0]);  // 000A288A movss [esi], xmm0
    LoadSS(c, 0, R32(c.edx));  // 000A288E movss xmm0, dword ptr [edx]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 000A2895 jnbe 0x000A28A2
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 000A2897 movss xmm1, dword ptr [esp+0x2C]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_000A28A5;  // 000A28A0 jbe 0x000A28A5
    }
    c.xmm[0] = c.xmm[1];  // 000A28A2 movaps xmm0, xmm1
loc_000A28A5:
    c.eax = R32(c.esp + 0x20u);  // 000A28A5 mov eax, [esp+0x20]
    c.ebx = R32(c.esp + 0x1Cu);  // 000A28A9 mov ebx, [esp+0x1C]
    c.ebx = c.ebx + c.eax;  // 000A28AD add ebx, eax
    c.eax = R32(c.esp + 0x104u);  // 000A28AF mov eax, [esp+0x104]
    W32(c.esp + 0x1Cu, c.ebx);  // 000A28B6 mov [esp+0x1C], ebx
    c.ebx = R32(c.esp + 0x10u);  // 000A28BA mov ebx, [esp+0x10]
    c.ecx = c.ecx + c.eax;  // 000A28BE add ecx, eax
    c.eax = R32(c.esp + 0x14u);  // 000A28C0 mov eax, [esp+0x14]
    c.ebx = c.ebx + c.eax;  // 000A28C4 add ebx, eax
    c.edi = c.edi + R32(c.esp + 0xF4u);  // 000A28C6 add edi, [esp+0xF4]
    c.eax = R32(c.esp + 0xFCu);  // 000A28CD mov eax, [esp+0xFC]
    W32(c.esp + 0x10u, c.ebx);  // 000A28D4 mov [esp+0x10], ebx
    c.ebx = R32(c.esp + 0x10Cu);  // 000A28D8 mov ebx, [esp+0x10C]
    W32(c.edx, c.xmm[0].u[0]);  // 000A28DF movss [edx], xmm0
    c.esi = c.esi + c.ebx;  // 000A28E3 add esi, ebx
    c.ebx = R32(c.ebp + 0xCu);  // 000A28E5 mov ebx, [ebp+0x0C]
    c.edx = c.edx + c.eax;  // 000A28E8 add edx, eax
    c.eax = R32(c.esp + 0x1Cu);  // 000A28EA mov eax, [esp+0x1C]
    if (c.eax < c.ebx) goto loc_000A243C;  // 000A28F0 jb 0x000A243C
loc_000A28F6:
    c.edi = Pop(c);  // 000A28F6 pop edi
    c.esi = Pop(c);  // 000A28F7 pop esi
    c.ebx = Pop(c);  // 000A28F8 pop ebx
    c.esp = c.ebp;  // 000A28F9 mov esp, ebp
    c.ebp = Pop(c);  // 000A28FB pop ebp
    return Ret(c, 0x18);  // 000A28FC ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A2300) { decomp::exact::apsActionFrenetMove_Apply(ctx); }

// the emitters' action in ecx; the first and end particles, the pool, two more and the time step on the stack
// (ret 0x18); its frame from the entry esp
namespace decomp::exact {
// apsActionEmitter_Apply, the emitters' action (SrcA, Brst, RSpn): the action's vtable slot 5 (pool, time step) says
// how many particles to make, at most up to the pool's capacity (+0xa8 less its count +0xc0, compared signed). Each
// is built in one particle on the stack (zeroed once, the pool's size +0x88) from the 16 generators of the action's
// definition (+0xc), always called in the game's order whether or not the pool keeps the field (its flags +0x84,
// each field's byte offset at +0x8d on), and added to the pool with FxEmitter_AddParticle. The particles are spread
// along the emitter's path since the last frame: from +0x50 to its matrix's origin row (in the copy of its matrix
// +0x10 at the game's frame +0x150), in steps of 1/count, the copy's origin row moved to each one; positions,
// velocities (with flag 0x8000 their tangent, normal and binormal) and spins taken through that matrix unless the
// byte at +0xae has flag 2. The work areas are the game's own, in its 16-aligned frame below the entry esp. eax
// as the game leaves it
static void apsActionEmitter_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A2E40 push ebp
    c.ebp = c.esp;  // 000A2E41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A2E43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x344u;  // 000A2E46 sub esp, 0x344
    Push(c, c.ebx);  // 000A2E4C push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 000A2E4D mov ebx, [ebp+0x10]
    Push(c, c.esi);  // 000A2E50 push esi
    c.esi = c.ecx;  // 000A2E51 mov esi, ecx
    c.ecx = R32(c.ebp + 0x1Cu);  // 000A2E53 mov ecx, [ebp+0x1C]
    c.eax = R32(c.esi);  // 000A2E56 mov eax, [esi]
    Push(c, c.edi);  // 000A2E58 push edi
    Push(c, c.ecx);  // 000A2E59 push ecx
    Push(c, c.ebx);  // 000A2E5A push ebx
    c.ecx = c.esi;  // 000A2E5B mov ecx, esi
    CallAt(c, R32(c.eax + 0x14u), 0x000A2E60);  // 000A2E5D call [eax+0x14]
    c.edx = c.eax;  // 000A2E60 mov edx, eax
    if (int32_t(c.edx) <= 0) goto loc_000A39DF;  // 000A2E64 jle 0x000A39DF
    c.ecx = R32(c.ebx + 0xC0u);  // 000A2E6A mov ecx, [ebx+0xC0]
    c.eax = R32(c.ebx + 0xA8u);  // 000A2E70 mov eax, [ebx+0xA8]
    c.edi = c.ecx + c.edx * 1;  // 000A2E76 lea edi, [ecx+edx*1]
    if (int32_t(c.edi) >= int32_t(c.eax)) {  // 000A2E7B jl 0x000A2E81
        c.eax = c.eax - c.ecx;  // 000A2E7D sub eax, ecx
        c.edx = c.eax;  // 000A2E7F mov edx, eax
    }
    if (int32_t(c.edx) <= 0) goto loc_000A39DF;  // 000A2E83 jle 0x000A39DF
    c.eax = R32(c.esi + 0xCu);  // 000A2E89 mov eax, [esi+0x0C]
    c.ecx = R32(c.eax);  // 000A2E8C mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 000A2E8E mov [esp+0x24], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000A2E92 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 000A2E95 mov [esp+0x4C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A2E99 mov ecx, [eax+0x08]
    W32(c.esp + 0x50u, c.ecx);  // 000A2E9C mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0xCu);  // 000A2EA0 mov ecx, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 000A2EA3 mov [esp+0x58], ecx
    c.ecx = R32(c.eax + 0x10u);  // 000A2EA7 mov ecx, [eax+0x10]
    W32(c.esp + 0x34u, c.ecx);  // 000A2EAA mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0x14u);  // 000A2EAE mov ecx, [eax+0x14]
    W32(c.esp + 0x28u, c.ecx);  // 000A2EB1 mov [esp+0x28], ecx
    c.ecx = R32(c.eax + 0x18u);  // 000A2EB5 mov ecx, [eax+0x18]
    W32(c.esp + 0x54u, c.ecx);  // 000A2EB8 mov [esp+0x54], ecx
    c.ecx = R32(c.eax + 0x1Cu);  // 000A2EBC mov ecx, [eax+0x1C]
    W32(c.esp + 0x3Cu, c.ecx);  // 000A2EBF mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x20u);  // 000A2EC3 mov ecx, [eax+0x20]
    W32(c.esp + 0x7Cu, c.ecx);  // 000A2EC6 mov [esp+0x7C], ecx
    c.ecx = R32(c.eax + 0x24u);  // 000A2ECA mov ecx, [eax+0x24]
    W32(c.esp + 0x44u, c.ecx);  // 000A2ECD mov [esp+0x44], ecx
    c.ecx = R32(c.eax + 0x28u);  // 000A2ED1 mov ecx, [eax+0x28]
    W32(c.esp + 0x5Cu, c.ecx);  // 000A2ED4 mov [esp+0x5C], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 000A2ED8 mov ecx, [eax+0x2C]
    W32(c.esp + 0x2Cu, c.ecx);  // 000A2EDB mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x30u);  // 000A2EDF mov ecx, [eax+0x30]
    W32(c.esp + 0x30u, c.ecx);  // 000A2EE2 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x34u);  // 000A2EE6 mov ecx, [eax+0x34]
    W32(c.esp + 0x9Cu, c.ecx);  // 000A2EE9 mov [esp+0x9C], ecx
    c.ecx = R32(c.eax + 0x38u);  // 000A2EF0 mov ecx, [eax+0x38]
    c.eax = R32(c.eax + 0x3Cu);  // 000A2EF3 mov eax, [eax+0x3C]
    W32(c.esp + 0x38u, c.ecx);  // 000A2EF6 mov [esp+0x38], ecx
    c.ecx = R32(c.ebx + 0x88u);  // 000A2EFA mov ecx, [ebx+0x88]
    c.esi = c.ecx;  // 000A2F00 mov esi, ecx
    c.ecx = c.ecx >> 2u;  // 000A2F02 shr ecx, 0x02
    W32(c.esp + 0x40u, c.eax);  // 000A2F05 mov [esp+0x40], eax
    c.eax = 0u;  // 000A2F09 xor eax, eax
    c.edi = c.esp + 0x210u;  // 000A2F0B lea edi, [esp+0x210]
    x86_rep_stos(c, kernel::g_base, 4);  // 000A2F12 rep stosd
    c.ecx = c.esi;  // 000A2F14 mov ecx, esi
    c.ecx = c.ecx & 0x3u;  // 000A2F16 and ecx, 0x03
    ua = c.edx; ub = 0x1u;
    x86_rep_stos(c, kernel::g_base, 1);  // 000A2F1C rep stosb
    c.esi = c.ebx + 0x10u;  // 000A2F1E lea esi, [ebx+0x10]
    c.ecx = 0x10u;  // 000A2F21 mov ecx, 0x10
    c.edi = c.esp + 0x150u;  // 000A2F26 lea edi, [esp+0x150]
    x86_rep_movs(c, kernel::g_base, 4);  // 000A2F2D rep movsd
    c.ecx = R32(c.esp + 0x180u);  // 000A2F2F mov ecx, [esp+0x180]
    c.eax = R32(c.esp + 0x184u);  // 000A2F36 mov eax, [esp+0x184]
    W32(c.esp + 0x60u, c.ecx);  // 000A2F3D mov [esp+0x60], ecx
    c.ecx = R32(c.esp + 0x188u);  // 000A2F41 mov ecx, [esp+0x188]
    W32(c.esp + 0x64u, c.eax);  // 000A2F48 mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x18Cu);  // 000A2F4C mov eax, [esp+0x18C]
    W32(c.esp + 0x68u, c.ecx);  // 000A2F53 mov [esp+0x68], ecx
    W32(c.esp + 0x6Cu, c.eax);  // 000A2F57 mov [esp+0x6C], eax
    if (int32_t(ua) > int32_t(ub)) {  // 000A2F5B jle 0x000A2FC5
        { uint32_t ea = (uint32_t)(c.ebx + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A2F5D movaps xmm1, [ebx+0x50]
        { uint32_t ea = (uint32_t)(c.esp + 0x180u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2F61 movaps xmm0, [esp+0x180]
        c.ecx = R32(c.ebx + 0x50u);  // 000A2F69 mov ecx, [ebx+0x50]
        c.eax = R32(c.ebx + 0x54u);  // 000A2F6C mov eax, [ebx+0x54]
        c.edi = R32(c.esp + 0x28u);  // 000A2F6F mov edi, [esp+0x28]
        c.esi = R32(c.esp + 0x24u);  // 000A2F73 mov esi, [esp+0x24]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A2F77 subps xmm0, xmm1
        LoadSS(c, 1, R32(0x83EB20u));  // 000A2F7A movss xmm1, dword ptr [0x0083EB20]
        c.xmm[2].f[0] = float(int32_t(c.edx));  // 000A2F82 cvtsi2ss xmm2, edx
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 000A2F86 divss xmm1, xmm2
        W32(c.esp + 0x10u, c.ecx);  // 000A2F8A mov [esp+0x10], ecx
        c.ecx = R32(c.ebx + 0x58u);  // 000A2F8E mov ecx, [ebx+0x58]
        W32(c.esp + 0x14u, c.eax);  // 000A2F91 mov [esp+0x14], eax
        c.eax = R32(c.ebx + 0x5Cu);  // 000A2F95 mov eax, [ebx+0x5C]
        W32(c.esp + 0x18u, c.ecx);  // 000A2F98 mov [esp+0x18], ecx
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A2F9C shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A2FA0 mulps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 000A2FA3 movaps xmm1, xmm0
        W32(c.esp + 0x1Cu, c.eax);  // 000A2FA6 mov [esp+0x1C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2FAA movaps xmm0, [esp+0x10]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000A2FAF addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0xF0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A2FB2 movaps [esp+0xF0], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A2FBA movaps [esp+0x60], xmm0
        W32(c.esp + 0x48u, c.edx);  // 000A2FBF mov [esp+0x48], edx
        goto loc_000A3010;  // 000A2FC3 jmp 0x000A3010
    }
    c.ecx = R32(0x7C8C00u);  // 000A2FC5 mov ecx, [0x007C8C00]
    c.eax = R32(0x7C8C04u);  // 000A2FCB mov eax, [0x007C8C04]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A2FD0 movaps xmm0, [esp+0x60]
    c.edi = R32(c.esp + 0x28u);  // 000A2FD5 mov edi, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 000A2FD9 mov esi, [esp+0x24]
    W32(c.esp + 0xF0u, c.ecx);  // 000A2FDD mov [esp+0xF0], ecx
    c.ecx = R32(0x7C8C08u);  // 000A2FE4 mov ecx, [0x007C8C08]
    W32(c.esp + 0xF4u, c.eax);  // 000A2FEA mov [esp+0xF4], eax
    c.eax = R32(0x7C8C0Cu);  // 000A2FF1 mov eax, [0x007C8C0C]
    W32(c.esp + 0xF8u, c.ecx);  // 000A2FF6 mov [esp+0xF8], ecx
    W32(c.esp + 0xFCu, c.eax);  // 000A2FFD mov [esp+0xFC], eax
    W32(c.esp + 0x48u, c.edx);  // 000A3004 mov [esp+0x48], edx
    goto loc_000A3010;  // 000A3008 jmp 0x000A3010
loc_000A300A:
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A300A movaps xmm0, [esp+0x60]
loc_000A3010:
    ua = c.esi;
    c.ecx = R32(c.esp + 0x60u);  // 000A3012 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 000A3016 mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 000A301A mov eax, [esp+0x68]
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000A301E addps xmm0, [esp+0xF0]
    W32(c.esp + 0x180u, c.ecx);  // 000A3026 mov [esp+0x180], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 000A302D mov ecx, [esp+0x6C]
    W32(c.esp + 0x184u, c.edx);  // 000A3031 mov [esp+0x184], edx
    W32(c.esp + 0x188u, c.eax);  // 000A3038 mov [esp+0x188], eax
    W32(c.esp + 0x18Cu, c.ecx);  // 000A303F mov [esp+0x18C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A3046 movaps [esp+0x60], xmm0
    if (ua != 0) {  // 000A304B jz 0x000A3060
        c.edx = R32(c.esi);  // 000A304D mov edx, [esi]
        c.eax = c.esp + 0xA0u;  // 000A304F lea eax, [esp+0xA0]
        Push(c, c.eax);  // 000A3056 push eax
        Push(c, 0x3u);  // 000A3057 push 0x03
        c.ecx = c.esi;  // 000A3059 mov ecx, esi
        CallAt(c, R32(c.edx + 0x4u), 0x000A305E);  // 000A305B call [edx+0x04]
        goto loc_000A3093;  // 000A305E jmp 0x000A3093
    }
    c.ecx = R32(0x7C8C00u);  // 000A3060 mov ecx, [0x007C8C00]
    c.edx = R32(0x7C8C04u);  // 000A3066 mov edx, [0x007C8C04]
    c.eax = R32(0x7C8C08u);  // 000A306C mov eax, [0x007C8C08]
    W32(c.esp + 0xA0u, c.ecx);  // 000A3071 mov [esp+0xA0], ecx
    c.ecx = R32(0x7C8C0Cu);  // 000A3078 mov ecx, [0x007C8C0C]
    W32(c.esp + 0xA4u, c.edx);  // 000A307E mov [esp+0xA4], edx
    W32(c.esp + 0xA8u, c.eax);  // 000A3085 mov [esp+0xA8], eax
    W32(c.esp + 0xACu, c.ecx);  // 000A308C mov [esp+0xAC], ecx
loc_000A3093:
    if ((uint32_t(R8(c.ebx + 0xAEu)) & 0x2u) == 0) {  // 000A309A jnz 0x000A30E3
        c.edx = c.esp + 0xA0u;  // 000A309C lea edx, [esp+0xA0]
        Push(c, c.edx);  // 000A30A3 push edx
        c.eax = c.esp + 0x154u;  // 000A30A4 lea eax, [esp+0x154]
        Push(c, c.eax);  // 000A30AB push eax
        c.ecx = c.esp + 0x318u;  // 000A30AC lea ecx, [esp+0x318]
        Push(c, c.ecx);  // 000A30B3 push ecx
        CallAt(c, 0x00097BA0, 0x000A30B9);  // 000A30B4 call 0x00097BA0
        c.edx = R32(c.eax);  // 000A30B9 mov edx, [eax]
        W32(c.esp + 0xACu, c.edx);  // 000A30BB mov [esp+0xAC], edx
        c.ecx = R32(c.eax + 0x4u);  // 000A30C2 mov ecx, [eax+0x04]
        W32(c.esp + 0xB0u, c.ecx);  // 000A30C5 mov [esp+0xB0], ecx
        c.edx = R32(c.eax + 0x8u);  // 000A30CC mov edx, [eax+0x08]
        W32(c.esp + 0xB4u, c.edx);  // 000A30CF mov [esp+0xB4], edx
        c.eax = R32(c.eax + 0xCu);  // 000A30D6 mov eax, [eax+0x0C]
        c.esp = c.esp + 0xCu;  // 000A30D9 add esp, 0x0C
        W32(c.esp + 0xACu, c.eax);  // 000A30DC mov [esp+0xAC], eax
    }
    LoadSS(c, 0, R32(c.esp + 0x21Cu));  // 000A30E3 movss xmm0, dword ptr [esp+0x21C]
    c.eax = R32(c.esp + 0x4Cu);  // 000A30EC mov eax, [esp+0x4C]
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A30F2 movaps xmm1, [esp+0xA0]
    c.ecx = c.esp + 0x210u;  // 000A30FA lea ecx, [esp+0x210]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A3101 movups [ecx], xmm1
    W32(c.esp + 0x21Cu, c.xmm[0].u[0]);  // 000A3104 movss [esp+0x21C], xmm0
    if (ua != 0) {  // 000A310D jz 0x000A3125
        c.ecx = c.eax;  // 000A310F mov ecx, eax
        c.edx = R32(c.ecx);  // 000A3111 mov edx, [ecx]
        c.eax = c.esp + 0x28u;  // 000A3113 lea eax, [esp+0x28]
        Push(c, c.eax);  // 000A3117 push eax
        Push(c, 0x1u);  // 000A3118 push 0x01
        CallAt(c, R32(c.edx + 0x4u), 0x000A311D);  // 000A311A call [edx+0x04]
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 000A311D movss xmm0, dword ptr [esp+0x28]
        goto loc_000A312D;  // 000A3123 jmp 0x000A312D
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 000A3125 movss xmm0, dword ptr [0x0083EB20]
loc_000A312D:
    if ((uint32_t(R8(c.ebx + 0x84u)) & 0x2u) != 0) {  // 000A3134 jz 0x000A3146
        c.ecx = uint32_t(R8(c.ebx + 0x8Du));  // 000A3136 movzx ecx, byte ptr [ebx+0x8D]
        W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[0].u[0]);  // 000A313D movss [esp+ecx*1+0x210], xmm0
    }
    c.eax = R32(c.esp + 0x50u);  // 000A3146 mov eax, [esp+0x50]
    if (c.eax != 0) {  // 000A314C jz 0x000A316A
        c.ecx = c.eax;  // 000A314E mov ecx, eax
        c.edx = R32(c.ecx);  // 000A3150 mov edx, [ecx]
        c.eax = c.esp + 0xD8u;  // 000A3152 lea eax, [esp+0xD8]
        Push(c, c.eax);  // 000A3159 push eax
        Push(c, 0x1u);  // 000A315A push 0x01
        CallAt(c, R32(c.edx + 0x4u), 0x000A315F);  // 000A315C call [edx+0x04]
        LoadSS(c, 0, R32(c.esp + 0xD8u));  // 000A315F movss xmm0, dword ptr [esp+0xD8]
        goto loc_000A3172;  // 000A3168 jmp 0x000A3172
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 000A316A movss xmm0, dword ptr [0x0083EB20]
loc_000A3172:
    if ((uint32_t(R8(c.ebx + 0x84u)) & 0x4u) != 0) {  // 000A3179 jz 0x000A318B
        c.ecx = uint32_t(R8(c.ebx + 0x8Eu));  // 000A317B movzx ecx, byte ptr [ebx+0x8E]
        W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[0].u[0]);  // 000A3182 movss [esp+ecx*1+0x210], xmm0
    }
    if ((uint32_t(R8(c.ebx + 0x84u)) & 0x8u) == 0) goto loc_000A31EA;  // 000A3192 jz 0x000A31EA
    c.eax = R32(c.esp + 0x58u);  // 000A3194 mov eax, [esp+0x58]
    if (c.eax != 0) {  // 000A319A jz 0x000A31AF
        c.ecx = c.eax;  // 000A319C mov ecx, eax
        c.edx = R32(c.ecx);  // 000A319E mov edx, [ecx]
        c.eax = c.esp + 0x1A0u;  // 000A31A0 lea eax, [esp+0x1A0]
        Push(c, c.eax);  // 000A31A7 push eax
        Push(c, 0x3u);  // 000A31A8 push 0x03
        CallAt(c, R32(c.edx + 0x4u), 0x000A31AD);  // 000A31AA call [edx+0x04]
        goto loc_000A31C3;  // 000A31AD jmp 0x000A31C3
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 000A31AF movss xmm0, dword ptr [0x0083EB20]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A31B7 shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A31BB movaps [esp+0x1A0], xmm0
loc_000A31C3:
    c.eax = uint32_t(R8(c.ebx + 0x8Fu));  // 000A31C3 movzx eax, byte ptr [ebx+0x8F]
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x21Cu));  // 000A31CA movss xmm0, dword ptr [esp+eax*1+0x21C]
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A31D3 movaps xmm1, [esp+0x1A0]
    c.eax = c.esp + c.eax * 1 + 0x210u;  // 000A31DB lea eax, [esp+eax*1+0x210]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A31E2 movups [eax], xmm1
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A31E5 movss [eax+0x0C], xmm0
loc_000A31EA:
    if ((uint32_t(R8(c.ebx + 0x84u)) & 0x10u) == 0) goto loc_000A322F;  // 000A31F1 jz 0x000A322F
    c.eax = R32(c.esp + 0x34u);  // 000A31F3 mov eax, [esp+0x34]
    if (c.eax != 0) {  // 000A31F9 jz 0x000A3217
        c.ecx = c.eax;  // 000A31FB mov ecx, eax
        c.edx = R32(c.ecx);  // 000A31FD mov edx, [ecx]
        c.eax = c.esp + 0xC4u;  // 000A31FF lea eax, [esp+0xC4]
        Push(c, c.eax);  // 000A3206 push eax
        Push(c, 0x1u);  // 000A3207 push 0x01
        CallAt(c, R32(c.edx + 0x4u), 0x000A320C);  // 000A3209 call [edx+0x04]
        LoadSS(c, 0, R32(c.esp + 0xC4u));  // 000A320C movss xmm0, dword ptr [esp+0xC4]
        goto loc_000A321F;  // 000A3215 jmp 0x000A321F
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 000A3217 movss xmm0, dword ptr [0x0083EB20]
loc_000A321F:
    c.ecx = uint32_t(R8(c.ebx + 0x90u));  // 000A321F movzx ecx, byte ptr [ebx+0x90]
    W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[0].u[0]);  // 000A3226 movss [esp+ecx*1+0x210], xmm0
loc_000A322F:
    if ((uint32_t(R8(c.ebx + 0x84u)) & 0x20u) != 0) {  // 000A3236 jz 0x000A32A1
        ua = c.edi;
        c.esi = uint32_t(R8(c.ebx + 0x91u));  // 000A323A movzx esi, byte ptr [ebx+0x91]
        c.esi = c.esp + c.esi * 1 + 0x210u;  // 000A3241 lea esi, [esp+esi*1+0x210]
        if (ua == 0) goto loc_000A32CB;  // 000A3248 jz 0x000A32CB
        c.edx = R32(c.edi);  // 000A324E mov edx, [edi]
        c.eax = c.esp + 0x140u;  // 000A3250 lea eax, [esp+0x140]
        Push(c, c.eax);  // 000A3257 push eax
        Push(c, 0x3u);  // 000A3258 push 0x03
        c.ecx = c.edi;  // 000A325A mov ecx, edi
        CallAt(c, R32(c.edx + 0x4u), 0x000A325F);  // 000A325C call [edx+0x04]
        c.ecx = R32(c.esp + 0x148u);  // 000A325F mov ecx, [esp+0x148]
        c.edx = R32(c.esp + 0x144u);  // 000A3266 mov edx, [esp+0x144]
        c.eax = R32(c.esp + 0x140u);  // 000A326D mov eax, [esp+0x140]
        Push(c, c.ecx);  // 000A3274 push ecx
        Push(c, c.edx);  // 000A3275 push edx
        Push(c, c.eax);  // 000A3276 push eax
        c.ecx = c.esp + 0x32Cu;  // 000A3277 lea ecx, [esp+0x32C]
        Push(c, c.ecx);  // 000A327E push ecx
        CallAt(c, 0x000A00F0, 0x000A3284);  // 000A327F call 0x000A00F0
        c.edx = R32(c.eax);  // 000A3284 mov edx, [eax]
        W32(c.esi, c.edx);  // 000A3286 mov [esi], edx
        c.ecx = R32(c.eax + 0x4u);  // 000A3288 mov ecx, [eax+0x04]
        W32(c.esi + 0x4u, c.ecx);  // 000A328B mov [esi+0x04], ecx
        c.edx = R32(c.eax + 0x8u);  // 000A328E mov edx, [eax+0x08]
        W32(c.esi + 0x8u, c.edx);  // 000A3291 mov [esi+0x08], edx
        c.eax = R32(c.eax + 0xCu);  // 000A3294 mov eax, [eax+0x0C]
        W32(c.esi + 0xCu, c.eax);  // 000A3297 mov [esi+0x0C], eax
        c.esi = R32(c.esp + 0x34u);  // 000A329A mov esi, [esp+0x34]
        c.esp = c.esp + 0x10u;  // 000A329E add esp, 0x10
    }
    c.xmm[4] = X86Xmm{};  // 000A32A1 xorps xmm4, xmm4
loc_000A32A4:
    c.eax = R32(c.esp + 0x54u);  // 000A32A4 mov eax, [esp+0x54]
    if (c.eax == 0) goto loc_000A32EF;  // 000A32AA jz 0x000A32EF
    c.ecx = c.eax;  // 000A32AC mov ecx, eax
    c.edx = R32(c.ecx);  // 000A32AE mov edx, [ecx]
    c.eax = c.esp + 0xCCu;  // 000A32B0 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 000A32B7 push eax
    Push(c, 0x1u);  // 000A32B8 push 0x01
    CallAt(c, R32(c.edx + 0x4u), 0x000A32BD);  // 000A32BA call [edx+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCCu));  // 000A32BD movss xmm0, dword ptr [esp+0xCC]
    c.xmm[4] = X86Xmm{};  // 000A32C6 xorps xmm4, xmm4
    goto loc_000A32F7;  // 000A32C9 jmp 0x000A32F7
loc_000A32CB:
    c.xmm[4] = X86Xmm{};  // 000A32CB xorps xmm4, xmm4
    LoadSS(c, 0, R32(0x83EB20u));  // 000A32CE movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi, c.xmm[4].u[0]);  // 000A32D6 movss [esi], xmm4
    W32(c.esi + 0x4u, c.xmm[4].u[0]);  // 000A32DA movss [esi+0x04], xmm4
    W32(c.esi + 0x8u, c.xmm[4].u[0]);  // 000A32DF movss [esi+0x08], xmm4
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 000A32E4 movss [esi+0x0C], xmm0
    c.esi = R32(c.esp + 0x24u);  // 000A32E9 mov esi, [esp+0x24]
    goto loc_000A32A4;  // 000A32ED jmp 0x000A32A4
loc_000A32EF:
    LoadSS(c, 0, R32(0x83EB20u));  // 000A32EF movss xmm0, dword ptr [0x0083EB20]
loc_000A32F7:
    if ((uint32_t(R8(c.ebx + 0x84u)) & 0x40u) != 0) {  // 000A32FE jz 0x000A3310
        c.ecx = uint32_t(R8(c.ebx + 0x92u));  // 000A3300 movzx ecx, byte ptr [ebx+0x92]
        W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[0].u[0]);  // 000A3307 movss [esp+ecx*1+0x210], xmm0
    }
    c.eax = R32(c.esp + 0x3Cu);  // 000A3310 mov eax, [esp+0x3C]
    if (c.eax != 0) {  // 000A3316 jz 0x000A3337
        c.ecx = c.eax;  // 000A3318 mov ecx, eax
        c.edx = R32(c.ecx);  // 000A331A mov edx, [ecx]
        c.eax = c.esp + 0xBCu;  // 000A331C lea eax, [esp+0xBC]
        Push(c, c.eax);  // 000A3323 push eax
        Push(c, 0x1u);  // 000A3324 push 0x01
        CallAt(c, R32(c.edx + 0x4u), 0x000A3329);  // 000A3326 call [edx+0x04]
        LoadSS(c, 0, R32(c.esp + 0xBCu));  // 000A3329 movss xmm0, dword ptr [esp+0xBC]
        c.xmm[4] = X86Xmm{};  // 000A3332 xorps xmm4, xmm4
        goto loc_000A333F;  // 000A3335 jmp 0x000A333F
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 000A3337 movss xmm0, dword ptr [0x0083EB20]
loc_000A333F:
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x84u)));  // 000A333F mov al, byte ptr [ebx+0x84]
    if (int8_t((c.eax & 0xFF)) < 0) {  // 000A3347 jns 0x000A3359
        c.ecx = uint32_t(R8(c.ebx + 0x93u));  // 000A3349 movzx ecx, byte ptr [ebx+0x93]
        W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[0].u[0]);  // 000A3350 movss [esp+ecx*1+0x210], xmm0
    }
    c.eax = R32(c.esp + 0x7Cu);  // 000A3359 mov eax, [esp+0x7C]
    if (c.eax != 0) {  // 000A335F jz 0x000A3380
        c.ecx = c.eax;  // 000A3361 mov ecx, eax
        c.edx = R32(c.ecx);  // 000A3363 mov edx, [ecx]
        c.eax = c.esp + 0xDCu;  // 000A3365 lea eax, [esp+0xDC]
        Push(c, c.eax);  // 000A336C push eax
        Push(c, 0x1u);  // 000A336D push 0x01
        CallAt(c, R32(c.edx + 0x4u), 0x000A3372);  // 000A336F call [edx+0x04]
        LoadSS(c, 0, R32(c.esp + 0xDCu));  // 000A3372 movss xmm0, dword ptr [esp+0xDC]
        c.xmm[4] = X86Xmm{};  // 000A337B xorps xmm4, xmm4
        goto loc_000A3383;  // 000A337E jmp 0x000A3383
    }
    c.xmm[0] = c.xmm[4];  // 000A3380 movaps xmm0, xmm4
loc_000A3383:
    c.eax = R32(c.ebx + 0x84u);  // 000A3383 mov eax, [ebx+0x84]
    if ((((c.eax >> 8) & 0xFF) & 0x1u) != 0) {  // 000A338C jz 0x000A339E
        c.ecx = uint32_t(R8(c.ebx + 0x94u));  // 000A338E movzx ecx, byte ptr [ebx+0x94]
        W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[0].u[0]);  // 000A3395 movss [esp+ecx*1+0x210], xmm0
    }
    c.edx = uint32_t(R8(c.ebx + 0x95u));  // 000A339E movzx edx, byte ptr [ebx+0x95]
    c.eax = R32(c.esp + 0x44u);  // 000A33A5 mov eax, [esp+0x44]
    ua = c.eax;
    W32(c.esp + c.edx * 1 + 0x210u, c.xmm[4].u[0]);  // 000A33AB movss [esp+edx*1+0x210], xmm4
    if (ua != 0) {  // 000A33B4 jz 0x000A33D5
        c.edx = c.esp + 0xD0u;  // 000A33B6 lea edx, [esp+0xD0]
        c.ecx = c.eax;  // 000A33BD mov ecx, eax
        c.eax = R32(c.ecx);  // 000A33BF mov eax, [ecx]
        Push(c, c.edx);  // 000A33C1 push edx
        Push(c, 0x1u);  // 000A33C2 push 0x01
        CallAt(c, R32(c.eax + 0x4u), 0x000A33C7);  // 000A33C4 call [eax+0x04]
        LoadSS(c, 0, R32(c.esp + 0xD0u));  // 000A33C7 movss xmm0, dword ptr [esp+0xD0]
        c.xmm[4] = X86Xmm{};  // 000A33D0 xorps xmm4, xmm4
        goto loc_000A33DD;  // 000A33D3 jmp 0x000A33DD
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 000A33D5 movss xmm0, dword ptr [0x0083EB20]
loc_000A33DD:
    c.eax = uint32_t(R8(c.ebx + 0x96u));  // 000A33DD movzx eax, byte ptr [ebx+0x96]
    W32(c.esp + c.eax * 1 + 0x210u, c.xmm[0].u[0]);  // 000A33E4 movss [esp+eax*1+0x210], xmm0
    c.eax = R32(c.esp + 0x5Cu);  // 000A33ED mov eax, [esp+0x5C]
    if (c.eax != 0) {  // 000A33F3 jz 0x000A3414
        c.ecx = c.eax;  // 000A33F5 mov ecx, eax
        c.edx = R32(c.ecx);  // 000A33F7 mov edx, [ecx]
        c.eax = c.esp + 0xD4u;  // 000A33F9 lea eax, [esp+0xD4]
        Push(c, c.eax);  // 000A3400 push eax
        Push(c, 0x1u);  // 000A3401 push 0x01
        CallAt(c, R32(c.edx + 0x4u), 0x000A3406);  // 000A3403 call [edx+0x04]
        LoadSS(c, 0, R32(c.esp + 0xD4u));  // 000A3406 movss xmm0, dword ptr [esp+0xD4]
        c.xmm[4] = X86Xmm{};  // 000A340F xorps xmm4, xmm4
        goto loc_000A341C;  // 000A3412 jmp 0x000A341C
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 000A3414 movss xmm0, dword ptr [0x0083EB20]
loc_000A341C:
    c.eax = R32(c.ebx + 0x84u);  // 000A341C mov eax, [ebx+0x84]
    if ((((c.eax >> 8) & 0xFF) & 0x10u) != 0) {  // 000A3425 jz 0x000A3437
        c.ecx = uint32_t(R8(c.ebx + 0x98u));  // 000A3427 movzx ecx, byte ptr [ebx+0x98]
        W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[0].u[0]);  // 000A342E movss [esp+ecx*1+0x210], xmm0
    }
    c.eax = R32(c.ebx + 0x84u);  // 000A3437 mov eax, [ebx+0x84]
    if ((((c.eax >> 8) & 0xFF) & 0x8u) == 0) goto loc_000A37E6;  // 000A3440 jz 0x000A37E6
    c.eax = R32(c.esp + 0x2Cu);  // 000A3446 mov eax, [esp+0x2C]
    if (c.eax != 0) {  // 000A344C jz 0x000A3464
        c.ecx = c.eax;  // 000A344E mov ecx, eax
        c.edx = R32(c.ecx);  // 000A3450 mov edx, [ecx]
        c.eax = c.esp + 0x80u;  // 000A3452 lea eax, [esp+0x80]
        Push(c, c.eax);  // 000A3459 push eax
        Push(c, 0x3u);  // 000A345A push 0x03
        CallAt(c, R32(c.edx + 0x4u), 0x000A345F);  // 000A345C call [edx+0x04]
        c.xmm[4] = X86Xmm{};  // 000A345F xorps xmm4, xmm4
        goto loc_000A3497;  // 000A3462 jmp 0x000A3497
    }
    c.ecx = R32(0x7C8C00u);  // 000A3464 mov ecx, [0x007C8C00]
    c.edx = R32(0x7C8C04u);  // 000A346A mov edx, [0x007C8C04]
    c.eax = R32(0x7C8C08u);  // 000A3470 mov eax, [0x007C8C08]
    W32(c.esp + 0x80u, c.ecx);  // 000A3475 mov [esp+0x80], ecx
    c.ecx = R32(0x7C8C0Cu);  // 000A347C mov ecx, [0x007C8C0C]
    W32(c.esp + 0x84u, c.edx);  // 000A3482 mov [esp+0x84], edx
    W32(c.esp + 0x88u, c.eax);  // 000A3489 mov [esp+0x88], eax
    W32(c.esp + 0x8Cu, c.ecx);  // 000A3490 mov [esp+0x8C], ecx
loc_000A3497:
    if ((uint32_t(R8(c.ebx + 0xAEu)) & 0x2u) == 0) {  // 000A349E jnz 0x000A34EA
        c.edx = c.esp + 0x80u;  // 000A34A0 lea edx, [esp+0x80]
        Push(c, c.edx);  // 000A34A7 push edx
        c.eax = c.esp + 0x154u;  // 000A34A8 lea eax, [esp+0x154]
        Push(c, c.eax);  // 000A34AF push eax
        c.ecx = c.esp + 0x348u;  // 000A34B0 lea ecx, [esp+0x348]
        Push(c, c.ecx);  // 000A34B7 push ecx
        CallAt(c, 0x000A4D30, 0x000A34BD);  // 000A34B8 call 0x000A4D30
        c.edx = R32(c.eax);  // 000A34BD mov edx, [eax]
        c.xmm[4] = X86Xmm{};  // 000A34BF xorps xmm4, xmm4
        W32(c.esp + 0x8Cu, c.edx);  // 000A34C2 mov [esp+0x8C], edx
        c.ecx = R32(c.eax + 0x4u);  // 000A34C9 mov ecx, [eax+0x04]
        W32(c.esp + 0x90u, c.ecx);  // 000A34CC mov [esp+0x90], ecx
        c.edx = R32(c.eax + 0x8u);  // 000A34D3 mov edx, [eax+0x08]
        W32(c.esp + 0x94u, c.edx);  // 000A34D6 mov [esp+0x94], edx
        c.eax = R32(c.eax + 0xCu);  // 000A34DD mov eax, [eax+0x0C]
        c.esp = c.esp + 0xCu;  // 000A34E0 add esp, 0x0C
        W32(c.esp + 0x8Cu, c.eax);  // 000A34E3 mov [esp+0x8C], eax
    }
    c.eax = uint32_t(R8(c.ebx + 0x97u));  // 000A34EA movzx eax, byte ptr [ebx+0x97]
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x21Cu));  // 000A34F1 movss xmm0, dword ptr [esp+eax*1+0x21C]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A34FA movaps xmm1, [esp+0x80]
    c.eax = c.esp + c.eax * 1 + 0x210u;  // 000A3502 lea eax, [esp+eax*1+0x210]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A3509 movups [eax], xmm1
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A350C movss [eax+0x0C], xmm0
    c.eax = R32(c.ebx + 0x84u);  // 000A3511 mov eax, [ebx+0x84]
    if (int8_t(((c.eax >> 8) & 0xFF)) >= 0) goto loc_000A37E6;  // 000A3519 jns 0x000A37E6
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A351F movaps xmm2, [esp+0x80]
    { uint32_t ea = (uint32_t)(0x7C8BE0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000A3527 movaps xmm5, [0x007C8BE0]
    c.xmm[0] = c.xmm[2];  // 000A352E movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A3531 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000A3534 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 000A3537 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A353A shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A353E shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A3542 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(0x7C8BA0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A3546 movaps xmm3, [0x007C8BA0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A354D addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1C0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A3551 movaps [esp+0x1C0], xmm0
    LoadSS(c, 1, R32(c.esp + 0x1C0u));  // 000A3559 movss xmm1, dword ptr [esp+0x1C0]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[4].f[0]));  // 000A3565 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A3569 jnp 0x000A35BD
        c.xmm[1] = c.xmm[3];  // 000A356B movaps xmm1, xmm3
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 000A356E andnps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xE0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A3571 movaps [esp+0xE0], xmm1
        { float a = c.xmm[0].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A3579 rsqrtss xmm0, xmm1
        W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 000A357D movss [esp+0xE0], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A3586 movaps xmm0, [esp+0xE0]
        c.xmm[6] = c.xmm[0];  // 000A358E movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 000A3591 mulss xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 000A3595 mulss xmm6, xmm1
        c.xmm[1] = c.xmm[5];  // 000A3599 movaps xmm1, xmm5
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[6].f[0];  // 000A359C subss xmm1, xmm6
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A35A0 mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x7C8BF0u);  // 000A35A4 mulss xmm1, [0x007C8BF0]
        { uint32_t ea = (uint32_t)(c.esp + 0x200u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A35AC movaps [esp+0x200], xmm1
        c.eax = c.esp + 0x200u;  // 000A35B4 lea eax, [esp+0x200]
        goto loc_000A35C2;  // 000A35BB jmp 0x000A35C2
    }
    c.eax = 0x7C8C20u;  // 000A35BD mov eax, 0x7C8C20
loc_000A35C2:
    c.ecx = R32(c.eax);  // 000A35C2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A35C4 mov edx, [eax+0x04]
    W32(c.esp + 0x120u, c.ecx);  // 000A35C7 mov [esp+0x120], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A35CE mov ecx, [eax+0x08]
    W32(c.esp + 0x124u, c.edx);  // 000A35D1 mov [esp+0x124], edx
    c.edx = R32(c.eax + 0xCu);  // 000A35D8 mov edx, [eax+0x0C]
    W32(c.esp + 0x128u, c.ecx);  // 000A35DB mov [esp+0x128], ecx
    W32(c.esp + 0x12Cu, c.edx);  // 000A35E2 mov [esp+0x12C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A35E9 movaps xmm0, [esp+0x120]
    c.xmm[1] = c.xmm[0];  // 000A35F1 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A35F4 shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000A35F8 mulps xmm2, xmm1
    c.xmm[0] = c.xmm[2];  // 000A35FB movaps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A35FE movaps [esp+0x190], xmm0
    LoadSS(c, 1, R32(c.esp + 0x198u));  // 000A3606 movss xmm1, dword ptr [esp+0x198]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[4].f[0]));  // 000A3612 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A3616 jnp 0x000A365D
        c.xmm[2] = c.xmm[3];  // 000A3618 movaps xmm2, xmm3
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 000A361B xorps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x1F0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A361E movaps [esp+0x1F0], xmm2
        LoadSS(c, 2, R32(c.esp + 0x1F0u));  // 000A3626 movss xmm2, dword ptr [esp+0x1F0]
        W32(c.esp + 0x13Cu, c.xmm[1].u[0]);  // 000A362F movss [esp+0x13C], xmm1
        W32(c.esp + 0x138u, c.xmm[2].u[0]);  // 000A3638 movss [esp+0x138], xmm2
        W32(c.esp + 0x134u, c.xmm[4].u[0]);  // 000A3641 movss [esp+0x134], xmm4
        W32(c.esp + 0x130u, c.xmm[1].u[0]);  // 000A364A movss [esp+0x130], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A3653 movaps xmm1, [esp+0x130]
        goto loc_000A36A9;  // 000A365B jmp 0x000A36A9
    }
    c.xmm[1] = c.xmm[3];  // 000A365D movaps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000A3660 xorps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x1E0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A3663 movaps [esp+0x1E0], xmm1
    LoadSS(c, 1, R32(c.esp + 0x194u));  // 000A366B movss xmm1, dword ptr [esp+0x194]
    LoadSS(c, 2, R32(c.esp + 0x1E0u));  // 000A3674 movss xmm2, dword ptr [esp+0x1E0]
    W32(c.esp + 0x10Cu, c.xmm[1].u[0]);  // 000A367D movss [esp+0x10C], xmm1
    W32(c.esp + 0x108u, c.xmm[4].u[0]);  // 000A3686 movss [esp+0x108], xmm4
    W32(c.esp + 0x104u, c.xmm[2].u[0]);  // 000A368F movss [esp+0x104], xmm2
    W32(c.esp + 0x100u, c.xmm[1].u[0]);  // 000A3698 movss [esp+0x100], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A36A1 movaps xmm1, [esp+0x100]
loc_000A36A9:
    c.xmm[2] = c.xmm[1];  // 000A36A9 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000A36AC mulps xmm2, xmm1
    c.xmm[6] = c.xmm[2];  // 000A36AF movaps xmm6, xmm2
    c.xmm[7] = c.xmm[2];  // 000A36B2 movaps xmm7, xmm2
    { X86Xmm a = c.xmm[6], b = c.xmm[2]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 000A36B5 shufps xmm6, xmm2, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[2]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000A36B9 shufps xmm7, xmm2, 0x55
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[7].f[0];  // 000A36BD addss xmm2, xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 000A36C1 addss xmm2, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A36C5 movaps [esp+0x1B0], xmm2
    LoadSS(c, 6, R32(c.esp + 0x1B0u));  // 000A36CD movss xmm6, dword ptr [esp+0x1B0]
    SetHigh8(c.eax, LahfOf(c.xmm[6].f[0], c.xmm[4].f[0]));  // 000A36D9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A36DD jnp 0x000A372B
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000A36DF andnps xmm3, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0xE0u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000A36E2 movaps [esp+0xE0], xmm3
        { float a = c.xmm[2].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 000A36EA rsqrtss xmm2, xmm3
        W32(c.esp + 0xE0u, c.xmm[2].u[0]);  // 000A36EE movss [esp+0xE0], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A36F7 movaps xmm2, [esp+0xE0]
        c.xmm[6] = c.xmm[2];  // 000A36FF movaps xmm6, xmm2
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 000A3702 mulss xmm6, xmm2
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 000A3706 mulss xmm6, xmm3
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[6].f[0];  // 000A370A subss xmm5, xmm6
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 000A370E mulss xmm5, xmm2
        c.xmm[5].f[0] = c.xmm[5].f[0] * F(0x7C8BF0u);  // 000A3712 mulss xmm5, [0x007C8BF0]
        { uint32_t ea = (uint32_t)(c.esp + 0x1D0u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 000A371A movaps [esp+0x1D0], xmm5
        c.eax = c.esp + 0x1D0u;  // 000A3722 lea eax, [esp+0x1D0]
        goto loc_000A3730;  // 000A3729 jmp 0x000A3730
    }
    c.eax = 0x7C8C20u;  // 000A372B mov eax, 0x7C8C20
loc_000A3730:
    c.ecx = R32(c.eax);  // 000A3730 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A3732 mov edx, [eax+0x04]
    W32(c.esp + 0x110u, c.ecx);  // 000A3735 mov [esp+0x110], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A373C mov ecx, [eax+0x08]
    W32(c.esp + 0x114u, c.edx);  // 000A373F mov [esp+0x114], edx
    c.edx = R32(c.eax + 0xCu);  // 000A3746 mov edx, [eax+0x0C]
    c.eax = uint32_t(R8(c.ebx + 0x9Bu));  // 000A3749 movzx eax, byte ptr [ebx+0x9B]
    W32(c.esp + 0x118u, c.ecx);  // 000A3750 mov [esp+0x118], ecx
    W32(c.esp + 0x11Cu, c.edx);  // 000A3757 mov [esp+0x11C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A375E movaps xmm2, [esp+0x110]
    c.xmm[3] = c.xmm[2];  // 000A3766 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000A3769 shufps xmm3, xmm2, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A376D mulps xmm1, xmm3
    c.xmm[2] = c.xmm[0];  // 000A3770 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000A3773 shufps xmm2, xmm0, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000A3777 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[2];  // 000A377A movaps xmm3, xmm2
    c.eax = c.esp + c.eax * 1 + 0x210u;  // 000A377D lea eax, [esp+eax*1+0x210]
    c.xmm[5] = c.xmm[0];  // 000A3784 movaps xmm5, xmm0
    c.xmm[2] = c.xmm[1];  // 000A3787 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000A378A shufps xmm2, xmm1, 0xC9
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000A378E mulps xmm5, xmm2
    c.xmm[2] = c.xmm[5];  // 000A3791 movaps xmm2, xmm5
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000A3794 subps xmm2, xmm3
    LoadSS(c, 3, R32(c.eax + 0xCu));  // 000A3797 movss xmm3, dword ptr [eax+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A379C movups [eax], xmm0
    W32(c.eax + 0xCu, c.xmm[3].u[0]);  // 000A379F movss [eax+0x0C], xmm3
    c.eax = uint32_t(R8(c.ebx + 0x9Cu));  // 000A37A4 movzx eax, byte ptr [ebx+0x9C]
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x21Cu));  // 000A37AB movss xmm0, dword ptr [esp+eax*1+0x21C]
    c.eax = c.esp + c.eax * 1 + 0x210u;  // 000A37B4 lea eax, [esp+eax*1+0x210]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A37BB movups [eax], xmm1
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A37BE movss [eax+0x0C], xmm0
    c.eax = uint32_t(R8(c.ebx + 0x9Du));  // 000A37C3 movzx eax, byte ptr [ebx+0x9D]
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x21Cu));  // 000A37CA movss xmm0, dword ptr [esp+eax*1+0x21C]
    c.eax = c.esp + c.eax * 1 + 0x210u;  // 000A37D3 lea eax, [esp+eax*1+0x210]
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000A37DA shufps xmm2, xmm2, 0xC9
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A37DE movups [eax], xmm2
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A37E1 movss [eax+0x0C], xmm0
loc_000A37E6:
    c.eax = R32(c.ebx + 0x84u);  // 000A37E6 mov eax, [ebx+0x84]
    if ((((c.eax >> 8) & 0xFF) & 0x40u) == 0) goto loc_000A38A1;  // 000A37EF jz 0x000A38A1
    c.eax = R32(c.esp + 0x9Cu);  // 000A37F5 mov eax, [esp+0x9C]
    if (c.eax != 0) {  // 000A37FE jz 0x000A3813
        c.edx = c.esp + 0x10u;  // 000A3800 lea edx, [esp+0x10]
        c.ecx = c.eax;  // 000A3804 mov ecx, eax
        c.eax = R32(c.ecx);  // 000A3806 mov eax, [ecx]
        Push(c, c.edx);  // 000A3808 push edx
        Push(c, 0x3u);  // 000A3809 push 0x03
        CallAt(c, R32(c.eax + 0x4u), 0x000A380E);  // 000A380B call [eax+0x04]
        c.xmm[4] = X86Xmm{};  // 000A380E xorps xmm4, xmm4
        goto loc_000A3839;  // 000A3811 jmp 0x000A3839
    }
    c.eax = R32(0x7C8C00u);  // 000A3813 mov eax, [0x007C8C00]
    c.ecx = R32(0x7C8C04u);  // 000A3818 mov ecx, [0x007C8C04]
    c.edx = R32(0x7C8C08u);  // 000A381E mov edx, [0x007C8C08]
    W32(c.esp + 0x10u, c.eax);  // 000A3824 mov [esp+0x10], eax
    c.eax = R32(0x7C8C0Cu);  // 000A3828 mov eax, [0x007C8C0C]
    W32(c.esp + 0x14u, c.ecx);  // 000A382D mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 000A3831 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 000A3835 mov [esp+0x1C], eax
loc_000A3839:
    if ((uint32_t(R8(c.ebx + 0xAEu)) & 0x2u) == 0) {  // 000A3840 jnz 0x000A387D
        c.ecx = c.esp + 0x10u;  // 000A3842 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 000A3846 push ecx
        c.edx = c.esp + 0x154u;  // 000A3847 lea edx, [esp+0x154]
        Push(c, c.edx);  // 000A384E push edx
        c.eax = c.esp + 0x338u;  // 000A384F lea eax, [esp+0x338]
        Push(c, c.eax);  // 000A3856 push eax
        CallAt(c, 0x000A4D30, 0x000A385C);  // 000A3857 call 0x000A4D30
        c.ecx = R32(c.eax);  // 000A385C mov ecx, [eax]
        c.xmm[4] = X86Xmm{};  // 000A385E xorps xmm4, xmm4
        W32(c.esp + 0x1Cu, c.ecx);  // 000A3861 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 000A3865 mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.edx);  // 000A3868 mov [esp+0x20], edx
        c.ecx = R32(c.eax + 0x8u);  // 000A386C mov ecx, [eax+0x08]
        W32(c.esp + 0x24u, c.ecx);  // 000A386F mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0xCu);  // 000A3873 mov edx, [eax+0x0C]
        c.esp = c.esp + 0xCu;  // 000A3876 add esp, 0x0C
        W32(c.esp + 0x1Cu, c.edx);  // 000A3879 mov [esp+0x1C], edx
    }
    c.eax = uint32_t(R8(c.ebx + 0x9Au));  // 000A387D movzx eax, byte ptr [ebx+0x9A]
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x21Cu));  // 000A3884 movss xmm0, dword ptr [esp+eax*1+0x21C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A388D movaps xmm1, [esp+0x10]
    c.eax = c.esp + c.eax * 1 + 0x210u;  // 000A3892 lea eax, [esp+eax*1+0x210]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A3899 movups [eax], xmm1
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A389C movss [eax+0x0C], xmm0
loc_000A38A1:
    c.eax = R32(c.esp + 0x30u);  // 000A38A1 mov eax, [esp+0x30]
    if (c.eax != 0) {  // 000A38A7 jz 0x000A38C8
        c.edx = c.esp + 0xC8u;  // 000A38A9 lea edx, [esp+0xC8]
        c.ecx = c.eax;  // 000A38B0 mov ecx, eax
        c.eax = R32(c.ecx);  // 000A38B2 mov eax, [ecx]
        Push(c, c.edx);  // 000A38B4 push edx
        Push(c, 0x1u);  // 000A38B5 push 0x01
        CallAt(c, R32(c.eax + 0x4u), 0x000A38BA);  // 000A38B7 call [eax+0x04]
        LoadSS(c, 0, R32(c.esp + 0xC8u));  // 000A38BA movss xmm0, dword ptr [esp+0xC8]
        c.xmm[4] = X86Xmm{};  // 000A38C3 xorps xmm4, xmm4
        goto loc_000A38CB;  // 000A38C6 jmp 0x000A38CB
    }
    c.xmm[0] = c.xmm[4];  // 000A38C8 movaps xmm0, xmm4
loc_000A38CB:
    c.eax = R32(c.ebx + 0x84u);  // 000A38CB mov eax, [ebx+0x84]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {  // 000A38D4 jz 0x000A38E6
        c.eax = uint32_t(R8(c.ebx + 0x99u));  // 000A38D6 movzx eax, byte ptr [ebx+0x99]
        W32(c.esp + c.eax * 1 + 0x210u, c.xmm[0].u[0]);  // 000A38DD movss [esp+eax*1+0x210], xmm0
    }
    c.eax = R32(c.esp + 0x38u);  // 000A38E6 mov eax, [esp+0x38]
    if (c.eax != 0) {  // 000A38EC jz 0x000A390D
        c.ecx = c.eax;  // 000A38EE mov ecx, eax
        c.edx = R32(c.ecx);  // 000A38F0 mov edx, [ecx]
        c.eax = c.esp + 0xB8u;  // 000A38F2 lea eax, [esp+0xB8]
        Push(c, c.eax);  // 000A38F9 push eax
        Push(c, 0x1u);  // 000A38FA push 0x01
        CallAt(c, R32(c.edx + 0x4u), 0x000A38FF);  // 000A38FC call [edx+0x04]
        LoadSS(c, 0, R32(c.esp + 0xB8u));  // 000A38FF movss xmm0, dword ptr [esp+0xB8]
        c.xmm[4] = X86Xmm{};  // 000A3908 xorps xmm4, xmm4
        goto loc_000A3910;  // 000A390B jmp 0x000A3910
    }
    c.xmm[0] = c.xmm[4];  // 000A390D movaps xmm0, xmm4
loc_000A3910:
    if ((R32(c.ebx + 0x84u) & 0x40000u) != 0) {  // 000A391A jz 0x000A392C
        c.ecx = uint32_t(R8(c.ebx + 0x9Eu));  // 000A391C movzx ecx, byte ptr [ebx+0x9E]
        W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[0].u[0]);  // 000A3923 movss [esp+ecx*1+0x210], xmm0
    }
    c.eax = R32(c.esp + 0x40u);  // 000A392C mov eax, [esp+0x40]
    if (c.eax != 0) {  // 000A3932 jz 0x000A3953
        c.ecx = c.eax;  // 000A3934 mov ecx, eax
        c.edx = R32(c.ecx);  // 000A3936 mov edx, [ecx]
        c.eax = c.esp + 0xC0u;  // 000A3938 lea eax, [esp+0xC0]
        Push(c, c.eax);  // 000A393F push eax
        Push(c, 0x1u);  // 000A3940 push 0x01
        CallAt(c, R32(c.edx + 0x4u), 0x000A3945);  // 000A3942 call [edx+0x04]
        LoadSS(c, 0, R32(c.esp + 0xC0u));  // 000A3945 movss xmm0, dword ptr [esp+0xC0]
        c.xmm[4] = X86Xmm{};  // 000A394E xorps xmm4, xmm4
        goto loc_000A3956;  // 000A3951 jmp 0x000A3956
    }
    c.xmm[0] = c.xmm[4];  // 000A3953 movaps xmm0, xmm4
loc_000A3956:
    if ((R32(c.ebx + 0x84u) & 0x80000u) != 0) {  // 000A3960 jz 0x000A3972
        c.ecx = uint32_t(R8(c.ebx + 0x9Fu));  // 000A3962 movzx ecx, byte ptr [ebx+0x9F]
        W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[0].u[0]);  // 000A3969 movss [esp+ecx*1+0x210], xmm0
    }
    if ((R32(c.ebx + 0x84u) & 0x800000u) != 0) {  // 000A397C jz 0x000A398E
        c.edx = uint32_t(R8(c.ebx + 0xA3u));  // 000A397E movzx edx, byte ptr [ebx+0xA3]
        W32(c.esp + c.edx * 1 + 0x210u, c.xmm[4].u[0]);  // 000A3985 movss [esp+edx*1+0x210], xmm4
    }
    if ((R32(c.ebx + 0x84u) & 0x2000000u) != 0) {  // 000A3998 jz 0x000A39AA
        c.eax = uint32_t(R8(c.ebx + 0xA5u));  // 000A399A movzx eax, byte ptr [ebx+0xA5]
        W32(c.esp + c.eax * 1 + 0x210u, c.xmm[4].u[0]);  // 000A39A1 movss [esp+eax*1+0x210], xmm4
    }
    if ((R32(c.ebx + 0x84u) & 0x100000u) != 0) {  // 000A39B4 jz 0x000A39C6
        c.ecx = uint32_t(R8(c.ebx + 0xA0u));  // 000A39B6 movzx ecx, byte ptr [ebx+0xA0]
        W32(c.esp + c.ecx * 1 + 0x210u, c.xmm[4].u[0]);  // 000A39BD movss [esp+ecx*1+0x210], xmm4
    }
    c.edx = c.esp + 0x210u;  // 000A39C6 lea edx, [esp+0x210]
    Push(c, c.edx);  // 000A39CD push edx
    c.ecx = c.ebx;  // 000A39CE mov ecx, ebx
    CallAt(c, 0x00097810, 0x000A39D5);  // 000A39D0 call 0x00097810
    W32(c.esp + 0x48u, R32(c.esp + 0x48u) - 1u);  // 000A39D5 dec [esp+0x48]
    if (R32(c.esp + 0x48u) != 0) goto loc_000A300A;  // 000A39D9 jnz 0x000A300A
loc_000A39DF:
    c.edi = Pop(c);  // 000A39DF pop edi
    c.esi = Pop(c);  // 000A39E0 pop esi
    c.ebx = Pop(c);  // 000A39E1 pop ebx
    c.esp = c.ebp;  // 000A39E2 mov esp, ebp
    c.ebp = Pop(c);  // 000A39E4 pop ebp
    return Ret(c, 0x18);  // 000A39E5 ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(000A2E40) { decomp::exact::apsActionEmitter_Apply(ctx); }

// ---- from fx_arrays.cpp ----
// The particle library's (aps) growable arrays, decompiled: pointer and parameter arrays pushed onto and reserved,
// pointer vectors pushed at either end, and a block taken from the pool set's best fitting pool.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// An array is { +0 data, +4 capacity (16-bit), +6 count (16-bit) }; all are thiscall (the array in ecx). The arrays
// grow through their own methods (grow in place, allocate, free the old data); the vectors through the library's
// allocator object 0x8BB760 (vtable +4 allocate(size, align), +8 free) with the allocation tag 0x909948 cleared for
// the call.
namespace decomp {
namespace {

constexpr uint32_t kAllocator = 0x008BB760;  // the library's allocator object
constexpr uint32_t kAllocTag = 0x00909948;   // the allocation tag, cleared around the library's own allocations

uint32_t This(uint32_t object, uint32_t fn, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, fn, args);
}

// the library allocator's method (vtable slot) with the allocation tag cleared for the call
uint32_t Allocator(uint32_t slot, std::initializer_list<uint32_t> args) {
    const uint32_t tag = title_global<uint32_t>(kAllocTag);
    title_global<uint32_t>(kAllocTag) = 0;
    const uint32_t allocator = title_global<uint32_t>(kAllocator);
    const uint32_t result = This(allocator, at<uint32_t>(at<uint32_t>(allocator, 0), slot), args);
    title_global<uint32_t>(kAllocTag) = tag;
    return result;
}

int16_t& Capacity(uint32_t array) { return at<int16_t>(array, 4); }
int16_t& Count(uint32_t array) { return at<int16_t>(array, 6); }

// the capacity the arrays grow to from a count: one more up to 3, then four more
int32_t Grown(int32_t count) { return count > 3 ? count + 4 : count + 1; }

void Copy12(uint32_t to, uint32_t from) {
    for (uint32_t k = 0; k < 12; k += 4) kernel::W32(to + k, kernel::R32(from + k));
}
}  // namespace

// apsPtrArray_PushBack: a pointer (read through value) added at the end, the array grown first when full (in place
// by 0x95880, else into a new block from 0x95830 with the old one freed by 0x957D0). eax 1, or 0 without data
uint32_t apsPtrArray_PushBack(uint32_t array, uint32_t value) {
    if (Count(array) >= Capacity(array)) {
        const int32_t count = Count(array);
        const int32_t capacity = Grown(count);
        if (This(array, 0x00095880, {uint32_t(capacity), uint32_t(count + 1)}) == 0) {
            const uint32_t data = This(array, 0x00095830, {uint32_t(capacity), uint32_t(count + 1)});
            if (data == 0) return 0;
            for (int32_t i = 0; i < count; i++)
                kernel::W32(data + uint32_t(i) * 4, at<uint32_t>(at<uint32_t>(array, 0), uint32_t(i) * 4));
            This(array, 0x000957D0);
            Count(array) = int16_t(count);
            at<uint32_t>(array, 0) = data;
            Capacity(array) = int16_t(capacity);
            kernel::W32(data + uint32_t(Count(array)) * 4, kernel::R32(value));
            Count(array)++;
            return 1;
        }
        Capacity(array) = int16_t(capacity);
    }
    const uint32_t data = at<uint32_t>(array, 0);
    if (data == 0) return 0;
    kernel::W32(data + uint32_t(int32_t(Count(array))) * 4, kernel::R32(value));
    Count(array)++;
    return 1;
}

// apsParamArray_Reserve: room for size parameters (12 bytes each): nothing when the capacity is enough, else grown
// in place (0x95930) or moved to a new block (0x958E0, the old one freed by 0x957D0). eax 1, or 0 when that fails
uint32_t apsParamArray_Reserve(uint32_t array, int32_t size) {
    if (size <= Capacity(array)) return 1;
    const int32_t count = Count(array);
    if (This(array, 0x00095930, {uint32_t(size), uint32_t(count)}) != 0) {
        Capacity(array) = int16_t(size);
        return 1;
    }
    const uint32_t data = This(array, 0x000958E0, {uint32_t(size), uint32_t(count)});
    if (data == 0) return 0;
    for (int32_t i = 0; i < count; i++) Copy12(data + uint32_t(i) * 12, at<uint32_t>(array, 0) + uint32_t(i) * 12);
    This(array, 0x000957D0);
    at<uint32_t>(array, 0) = data;
    Count(array) = int16_t(count);
    Capacity(array) = int16_t(size);
    return 1;
}

// apsParamArray_PushBack: a parameter (12 bytes, read through value) added at the end, the array grown first when
// full as apsPtrArray_PushBack does. eax 1, or 0 without data
uint32_t apsParamArray_PushBack(uint32_t array, uint32_t value) {
    uint32_t slot;
    if (Count(array) >= Capacity(array)) {
        const int32_t count = Count(array);
        const int32_t capacity = Grown(count);
        if (This(array, 0x00095930, {uint32_t(capacity), uint32_t(count + 1)}) == 0) {
            const uint32_t data = This(array, 0x000958E0, {uint32_t(capacity), uint32_t(count + 1)});
            if (data == 0) return 0;
            for (int32_t i = 0; i < count; i++)
                Copy12(data + uint32_t(i) * 12, at<uint32_t>(array, 0) + uint32_t(i) * 12);
            This(array, 0x000957D0);
            at<uint32_t>(array, 0) = data;
            Capacity(array) = int16_t(capacity);
            Count(array) = int16_t(count);
            slot = data + uint32_t(count) * 12;
            Copy12(slot, value);
            Count(array)++;
            return 1;
        }
        Capacity(array) = int16_t(capacity);
    }
    const uint32_t data = at<uint32_t>(array, 0);
    if (data == 0) return 0;
    slot = data + uint32_t(int32_t(Count(array))) * 12;
    Copy12(slot, value);
    Count(array)++;
    return 1;
}

// apsPoolSet_Alloc: a block of size (none for 0) from the pool set's pools (+0 the pools, +6 their count; a pool's
// +0x14 is its block size): the pool of exactly that size (a later one only while the chosen one has nothing free,
// its +0 equal to its +4), else the smallest larger one; the largest size asked kept in +0x18. The pool's allocation
// (0x9BA90) counted in +0x10 and +8 (bytes), a failure in +0x14 and +0xc. eax the block or 0
uint32_t apsPoolSet_Alloc(uint32_t set, int32_t size) {
    if (size == 0) return 0;
    if (size > at<int32_t>(set, 0x18)) at<int32_t>(set, 0x18) = size;
    const uint32_t first = at<uint32_t>(set, 0);
    const uint32_t end = first + uint32_t(int32_t(Count(set))) * 4;
    uint32_t best = 0;
    int32_t best_gap = 0x40000000;
    for (uint32_t p = first; p != end; p += 4) {
        const uint32_t pool = kernel::R32(p);
        const int32_t gap = Wrap(at<uint32_t>(pool, 0x14) - uint32_t(size));
        if (gap == 0) {
            if (best != 0 && at<uint32_t>(best, 0) != at<uint32_t>(best, 4)) continue;
            best = pool;
        } else {
            if (gap < 0 || gap >= best_gap) continue;
            best_gap = gap;
            best = pool;
        }
    }
    if (best == 0) return 0;
    const uint32_t block = This(best, 0x0009BA90, {uint32_t(size)});
    if (block == 0) {
        at<uint32_t>(set, 0x14)++;
        at<uint32_t>(set, 0xC) += uint32_t(size);
    } else {
        at<uint32_t>(set, 0x10)++;
        at<uint32_t>(set, 8) += uint32_t(size);
    }
    return block;
}

// apsPtrVector_PushFront: with room, the pointers are moved up one place and nothing else is done (the value is not
// stored and the count not changed, as in the game); when full, a new block of count + 1 pointers is made with the
// value first and the old ones after it, the old block freed. eax 1, or 0 when the allocation fails
uint32_t apsPtrVector_PushFront(uint32_t vector, uint32_t value) {
    const int16_t count16 = Count(vector);
    if (count16 < Capacity(vector)) {
        if (count16 > 0) {
            const uint32_t data = at<uint32_t>(vector, 0);
            for (uint32_t p = data + uint32_t(int32_t(count16)) * 4; p != at<uint32_t>(vector, 0); p -= 4)
                kernel::W32(p, kernel::R32(p - 4));
        }
        return 1;
    }
    const int32_t count = count16;
    const uint32_t data = Allocator(4, {uint32_t(count + 1) * 4, 4});
    if (data == 0) return 0;
    for (int32_t i = 0; i < Count(vector); i++)
        kernel::W32(data + 4 + uint32_t(i) * 4, at<uint32_t>(at<uint32_t>(vector, 0), uint32_t(i) * 4));
    if (at<uint32_t>(vector, 0) != 0) {
        Allocator(8, {at<uint32_t>(vector, 0)});
        at<uint32_t>(vector, 0) = 0;
        Capacity(vector) = 0;
        Count(vector) = 0;
    }
    Capacity(vector) = int16_t(count + 1);
    Count(vector) = int16_t(count);
    at<uint32_t>(vector, 0) = data;
    kernel::W32(data, kernel::R32(value));
    Count(vector)++;
    return 1;
}

// apsPtrVector_PushBack: a pointer (read through value) added at the end; when full the vector moves to a new block
// (one more pointer up to 3, then four more), the old block freed. eax 1, or 0 when the allocation fails
uint32_t apsPtrVector_PushBack(uint32_t vector, uint32_t value) {
    if (Count(vector) < Capacity(vector)) {
        kernel::W32(at<uint32_t>(vector, 0) + uint32_t(int32_t(Count(vector))) * 4, kernel::R32(value));
        Count(vector)++;
        return 1;
    }
    const int32_t count = Count(vector);
    const int32_t capacity = Grown(count);
    const uint32_t data = Allocator(4, {uint32_t(capacity) * 4, 4});
    if (data == 0) return 0;
    for (int32_t i = 0; i < count; i++)
        kernel::W32(data + uint32_t(i) * 4, at<uint32_t>(at<uint32_t>(vector, 0), uint32_t(i) * 4));
    if (at<uint32_t>(vector, 0) != 0) {
        Allocator(8, {at<uint32_t>(vector, 0)});
        at<uint32_t>(vector, 0) = 0;
        Capacity(vector) = 0;
        Count(vector) = 0;
    }
    Capacity(vector) = int16_t(capacity);
    Count(vector) = int16_t(count);
    at<uint32_t>(vector, 0) = data;
    kernel::W32(data + uint32_t(count) * 4, kernel::R32(value));
    Count(vector)++;
    return 1;
}
}  // namespace

// each: the array in ecx, the value (a pointer) on the stack, ret 4
DECOMP_FUNC(00095B10) {
    ctx.eax = decomp::apsPtrArray_PushBack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00095BC0) {
    ctx.eax = decomp::apsParamArray_Reserve(ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00095C70) {
    ctx.eax = decomp::apsParamArray_PushBack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the set in ecx, the size and an unused word on the stack (ret 8)
DECOMP_FUNC(0009BBA0) {
    ctx.eax = decomp::apsPoolSet_Alloc(ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(0009CB60) {
    ctx.eax = decomp::apsPtrVector_PushFront(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0009F570) {
    ctx.eax = decomp::apsPtrVector_PushBack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ---- from fx_math.cpp ----
// The effects system's vector math, decompiled: a vector rotated by a quaternion, a matrix from a quaternion and a
// translation, a box's eight corners, the particle actions' arc tangent and a weighted random pick from a list of
// parameter choices.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every product and sum is one statement in the game's operand order (the first operand the one the game's
// instruction writes), so NaN inputs come out as the game's do.
namespace decomp {
namespace {

struct Vec4 {
    float v[4];
};

Vec4 Load4(uint32_t addr) {
    Vec4 r;
    for (uint32_t i = 0; i < 4; i++) r.v[i] = at<float>(addr, i * 4);
    return r;
}
void Store4(uint32_t addr, const Vec4& a) {
    for (uint32_t i = 0; i < 4; i++) at<float>(addr, i * 4) = a.v[i];
}
Vec4 Splat(float f) { return {{f, f, f, f}}; }
Vec4 Mul(const Vec4& a, const Vec4& b) {
    Vec4 r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] * b.v[i];
    return r;
}
Vec4 Add(const Vec4& a, const Vec4& b) {
    Vec4 r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] + b.v[i];
    return r;
}
Vec4 Sub(const Vec4& a, const Vec4& b) {
    Vec4 r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] - b.v[i];
    return r;
}
void SetXmm(int r, const Vec4& a) {
    for (int i = 0; i < 4; i++) t_ctx->xmm[r].f[i] = a.v[i];
}
void SetXmmScalar(int r, float f) {
    t_ctx->xmm[r] = {};
    t_ctx->xmm[r].f[0] = f;
}

// Quat_RotateVector: the vector (three floats, in place) rotated by the quaternion q (x, y, z, w): q * (v, 0) * the
// conjugate of q, the conjugate's parts taken as 0 - each. The game leaves the second result (before its last sum) in
// its argument's slot (arg_slot). edx the quaternion's w bits
void Quat_RotateVector(uint32_t q, uint32_t vec, uint32_t arg_slot) {
    const float zero = 0.0f;
    const float q0 = at<float>(q, 0), q1 = at<float>(q, 4), q2 = at<float>(q, 8), q3 = at<float>(q, 0xC);
    const float v0 = at<float>(vec, 0), v1 = at<float>(vec, 4), v2 = at<float>(vec, 8);
    const float nq0 = zero - q0;
    const float nq2 = zero - q2;
    // the product q * (v, 0)
    float t = v2 * q1;
    float a = v0 * q3;
    a = a + t;
    t = q0 * zero;
    a = a + t;
    t = q2 * v1;
    a = a - t;
    float b = v1 * q3;
    t = q0 * v2;
    b = b - t;
    t = q2 * v0;
    b = b + t;
    t = q1 * zero;
    b = b + t;
    float c = q0 * v1;
    t = v2 * q3;
    c = c + t;
    const float nq1 = zero - q1;
    t = v0 * q1;
    c = c - t;
    t = q2 * zero;
    c = c + t;
    float d = q3 * zero;
    t = q0 * v0;
    d = d - t;
    t = v1 * q1;
    d = d - t;
    t = q2 * at<float>(vec, 8);
    d = d - t;
    // times the conjugate
    float x = b * nq2;
    t = q3 * a;
    x = x + t;
    t = d * nq0;
    x = x + t;
    t = c * nq1;
    x = x - t;
    float y = d * nq1;
    t = nq2 * a;
    float z = d * nq2;
    y = y - t;
    t = q3 * b;
    float u = b * nq0;
    y = y + t;
    float w = nq1 * a;
    z = z + w;
    z = z - u;
    float s = c * nq0;
    kernel::W32(arg_slot, Bits(y));
    float r = q3 * c;
    y = y + s;
    z = z + r;
    at<float>(vec, 0) = x;
    at<float>(vec, 4) = y;
    at<float>(vec, 8) = z;
    t_ctx->edx = Bits(q3);
}

// Mat44_FromQuatTranslation: a 4x4 matrix (out, rows of four floats) from the quaternion q scaled by 0x83f1f0 (its
// parts x, y, z, w) and the translation row (four floats copied as the last row). The first three rows' fourth float
// is the row's first, as the game's packing leaves it. eax the last row, ecx and edx its last two words, the xmm
// registers as the game leaves them
void Mat44_FromQuatTranslation(uint32_t out, uint32_t q, uint32_t translation) {
    X86Context& c = *t_ctx;
    const float k = g(0x0083F1F0);
    const float one = g(0x0083EB20);
    float y = at<float>(q, 4), z = at<float>(q, 8), x = at<float>(q, 0), w = at<float>(q, 0xC);
    y = y * k;
    x = x * k;
    z = z * k;
    w = w * k;
    const float yy = y * y;
    float r00 = one - yy;
    const float zz = z * z;
    r00 = r00 - zz;
    const float xy = x * y;
    const float xz = x * z;
    const float wy = w * y;
    const float wz = w * z;
    const float zy = z * y;
    const float xx = x * x;
    const float r02 = wy + xz;
    const float r20 = xz - wy;
    const float wx = w * x;
    float one_xx = one - xx;
    const float r01 = xy - wz;
    const float r10 = wz + xy;
    const Vec4 row0 = {{r00, r01, r02, r00}};
    const float r12 = zy - wx;
    const float r11 = one_xx - zz;
    const float r22 = one_xx - yy;
    const Vec4 row1 = {{r10, r11, r12, r10}};
    Store4(out + 0x10, row1);
    const float r21 = wx + zy;
    const Vec4 row2 = {{r20, r21, r22, r20}};
    Store4(out + 0x20, row2);
    Store4(out, row0);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out + 0x30, i * 4) = at<uint32_t>(translation, i * 4);
    c.eax = out + 0x30;
    c.edx = at<uint32_t>(translation, 8);
    c.ecx = at<uint32_t>(translation, 0xC);
    SetXmm(0, row2);
    SetXmmScalar(1, r22);
    SetXmm(2, row1);
    SetXmmScalar(3, r21);
    SetXmmScalar(4, r20);
    SetXmmScalar(5, r10);
    SetXmm(6, row0);
    SetXmmScalar(7, r01);
}

// FxBox_GetCorners: a box's (min, max: four floats each) eight corners (out, four floats each): min, min plus the
// size along each axis (0x7c87b0, 0x7c87c0, 0x7c87d0: the axes), max less it along each, and max. eax the last
// corner, ecx and edx max's first two words, the xmm registers as the game leaves them
void FxBox_GetCorners(uint32_t box, uint32_t out) {
    X86Context& c = *t_ctx;
    const Vec4 lo = Load4(box), hi = Load4(box + 0x10);
    const Vec4 ax = Load4(0x007C87B0), ay = Load4(0x007C87C0), az = Load4(0x007C87D0);
    const Vec4 size = Sub(hi, lo);
    Store4(out, lo);
    const Vec4 dx = Splat(size.v[0]), dy = Splat(size.v[1]), dz = Splat(size.v[2]);
    Store4(out + 0x10, Add(lo, Mul(ax, dx)));
    Store4(out + 0x20, Add(lo, Mul(ay, dy)));
    Store4(out + 0x30, Add(lo, Mul(az, dz)));
    const Vec4 c4 = Sub(hi, Mul(ax, dx));
    Store4(out + 0x40, c4);
    const Vec4 c5 = Sub(hi, Mul(ay, dy));
    Store4(out + 0x50, c5);
    const Vec4 zstep = Mul(az, dz);
    const Vec4 c6 = Sub(hi, zstep);
    Store4(out + 0x60, c6);
    Store4(out + 0x70, hi);
    c.eax = out + 0x70;
    c.ecx = Bits(hi.v[0]);
    c.edx = Bits(hi.v[1]);
    SetXmm(0, zstep);
    SetXmm(1, dz);
    SetXmm(2, c6);
    SetXmm(3, c5);
    SetXmm(4, c4);
    SetXmm(5, dz);
}


// ParamChoiceList_PickRandom: one of a list's choices (list: +0 the count, +4 on the choices) picked at random by
// weight: a choice's weight is its parameter set's field 0x21 (the set's +0x20 field defs, +0x1e their count; its
// value index in the choice's +0 table, the value at the def's +8), 1.0 when it has none; the first 32 weights are
// kept in the game's frame (frame: 0x80 bytes below the return address, the weights from +0xc). The game's rand
// (0x8d5a70) scaled by (sum - 0x83eafc) / 0x83ebc8 plus 0x83eafc at the x87 precision picks the choice whose
// running sum passes it, else the last. ecx the count - 1, edx the list, xmm0 to xmm3 as the game leaves them
uint32_t ParamChoiceList_PickRandom(uint32_t list, uint32_t frame) {
    X86Context& c = *t_ctx;
    const float one = g(0x0083EB20);
    const uint32_t count = at<uint32_t>(list, 0);
    float sum = 0.0f;
    float weight = 0.0f;
    kernel::W32(frame + 8, 0);
    uint32_t stored = 0;
    float x2 = 0.0f;
    if (count != 0) {
        x2 = one;
        for (uint32_t k = 0; k < count; k++) {
            const uint32_t choice = at<uint32_t>(list, 4 + k * 4);
            const uint32_t set = at<uint32_t>(choice, 4);
            const uint32_t defs = uint32_t(at<uint16_t>(set, 0x1E));
            uint32_t j = 0;
            for (; j < defs; j++)
                if (at<uint16_t>(at<uint32_t>(at<uint32_t>(set, 0x20), j * 4), 0) == 0x21) break;
            if (j >= defs) j = 0xFFFFFFFFu;
            const int32_t field = int16_t(uint16_t(j));
            weight = one;
            if (field != -1) {
                const int32_t value = at<int16_t>(at<uint32_t>(choice, 0), uint32_t(field) * 2);
                if (value != -1) {
                    const uint32_t def = at<uint32_t>(at<uint32_t>(set, 0x20), uint32_t(uint16_t(field)) * 4);
                    const uint32_t p = at<uint32_t>(def, 8) + uint32_t(uint16_t(value)) * 4;
                    if (p != 0) weight = at<float>(p, 0);
                }
            }
            if (int32_t(stored) < 0x20) {
                at<float>(frame + 0xC, stored * 4) = weight;
                stored++;
                kernel::W32(frame + 8, stored);
            }
            weight = weight + sum;
            sum = weight;
        }
    }
    at<float>(frame, 4) = sum;
    uint32_t seed = title_global<uint32_t>(0x008D5A70);
    seed = seed * 0x343FDu + 0x269EC3u;
    title_global<uint32_t>(0x008D5A70) = seed;
    const float r = float(int32_t(seed >> 17));
    at<float>(frame, 0) = r;
    double d = X87(double(sum) - double(g(0x0083EAFC)));
    d = X87(d * double(r));
    d = X87(d / double(g(0x0083EBC8)));
    d = X87(d + double(g(0x0083EAFC)));
    const float pick = float(d);
    at<float>(frame, 4) = pick;
    const uint32_t last = count - 1;
    float acc = 0.0f;
    float x1 = sum;
    uint32_t result = 0;
    bool found = false;
    if (last != 0) {
        x1 = pick;
        uint32_t i = 0;
        do {
            if (pick >= acc) {
                x2 = at<float>(frame + 0xC, i * 4);
                x2 = x2 + acc;
                if (x2 > pick) {
                    result = at<uint32_t>(list, 4 + i * 4);
                    found = true;
                    break;
                }
            }
            x2 = at<float>(frame + 0xC, i * 4);
            i++;
            x2 = x2 + acc;
            acc = x2;
        } while (i < last);
    }
    if (!found) result = at<uint32_t>(list, at<uint32_t>(list, 0) * 4);
    c.ecx = last;
    c.edx = list;
    SetXmmScalar(0, acc);
    SetXmmScalar(1, x1);
    SetXmmScalar(2, x2);
    c.xmm[3] = {};
    return result;
}


// FX_AxesFromForward: two axes at right angles to a unit forward vector (edi): right (esi) is (f2, -f0, f1) with its
// part along forward taken out (r - (f . r) f), then normalized unless its length (__CIsqrt, as a float) is
// 0x83eafc exactly; up (ebx) is right x forward. Every value read from memory where the game reads it
void FX_AxesFromForward(uint32_t f, uint32_t r, uint32_t up) {
    X86Context& ctx = *t_ctx;
    at<float>(r, 4) = 0.0f - at<float>(f, 0);
    at<uint32_t>(r, 8) = at<uint32_t>(f, 4);
    at<uint32_t>(r, 0) = at<uint32_t>(f, 8);
    float d = at<float>(f, 0) * at<float>(r, 0);
    float t = at<float>(f, 8) * at<float>(r, 8);
    d = d + t;
    t = at<float>(r, 4) * at<float>(f, 4);
    d = d + t;
    const float neg = 0.0f - d;
    t = at<float>(f, 0) * neg;
    at<float>(r, 0) = t + at<float>(r, 0);
    t = at<float>(f, 4) * neg;
    at<float>(r, 4) = t + at<float>(r, 4);
    t = at<float>(f, 8) * neg;
    const float r2 = t + at<float>(r, 8);
    const float r0 = at<float>(r, 0), r1 = at<float>(r, 4);
    at<float>(r, 8) = r2;
    float sq = r2 * r2;
    t = r0 * r0;
    sq = sq + t;
    t = r1 * r1;
    sq = sq + t;
    x87_push(ctx, double(sq));
    Call(0x0033ACF4, {});  // __CIsqrt
    const float len = float(X87_ST(0));
    x87_pop(ctx);
    if (!(len == g(0x0083EAFC))) {
        const float inv = g(0x0083EB20) / len;
        at<float>(r, 0) = at<float>(r, 0) * inv;
        at<float>(r, 4) = at<float>(r, 4) * inv;
        at<float>(r, 8) = at<float>(r, 8) * inv;
    }
    float a = at<float>(r, 4) * at<float>(f, 8);
    float b = at<float>(r, 8) * at<float>(f, 4);
    at<float>(up, 0) = a - b;
    a = at<float>(r, 8) * at<float>(f, 0);
    b = at<float>(f, 8) * at<float>(r, 0);
    at<float>(up, 4) = a - b;
    a = at<float>(f, 4) * at<float>(r, 0);
    b = at<float>(r, 4) * at<float>(f, 0);
    at<float>(up, 8) = a - b;
}


// Quat_FromEuler: three angles to a quaternion: each made by Quat_FromAxisAngle (0x9fe70) about its axis (0x7c87b0,
// 0x7c87c0, 0x7c87d0, each times 0x7c8790 lane by lane), z first, then x, then y, all in the game's 16-aligned frame
// below the entry esp, at the game's esp for each call; then y * (x * z), every product and sum in the game's order
void Quat_FromEuler(uint32_t out, uint32_t x_angle, uint32_t y_angle, uint32_t z_angle) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = ((entry - 4) & ~15u) - 0x40;
    const float one = g(0x007C8790);
    // the quaternion about an axis (0x7c87d0 etc.) by an angle into the frame at q; the axis built at axis
    const auto about = [&](uint32_t q, uint32_t axis_const, uint32_t axis, uint32_t angle) {
        for (uint32_t i = 0; i < 4; i++) at<float>(axis, i * 4) = g(axis_const + i * 4) * one;
        ctx.esp = frame;
        CallReg(&X86Context::ecx, q, 0x0009FE70, {axis, angle});
    };
    for (uint32_t i = 0; i < 4; i++) at<float>(frame + 0x10, i * 4) = one;
    about(frame, 0x007C87D0, frame + 0x20, z_angle);
    about(frame + 0x20, 0x007C87B0, frame + 0x30, x_angle);
    about(frame + 0x10, 0x007C87C0, frame + 0x30, y_angle);
    ctx.esp = entry;
    float a[4], b[4], c[4];
    for (uint32_t i = 0; i < 4; i++) {
        a[i] = at<float>(frame, i * 4);         // z
        b[i] = at<float>(frame + 0x20, i * 4);  // x
        c[i] = at<float>(frame + 0x10, i * 4);  // y
    }
    float t0 = b[2] * a[1];
    float p = a[3] * b[0];
    t0 = t0 + p;
    p = b[3] * a[0];
    t0 = t0 + p;
    p = a[2] * b[1];
    t0 = t0 - p;
    float t1 = b[1] * a[3];
    p = b[2] * a[0];
    t1 = t1 - p;
    p = a[1] * b[3];
    t1 = t1 + p;
    p = a[2] * b[0];
    t1 = t1 + p;
    float t2 = b[2] * a[3];
    p = b[1] * a[0];
    t2 = t2 + p;
    p = a[1] * b[0];
    t2 = t2 - p;
    p = a[2] * b[3];
    t2 = t2 + p;
    float t3 = b[3] * a[3];
    p = b[0] * a[0];
    t3 = t3 - p;
    p = b[1] * a[1];
    t3 = t3 - p;
    p = b[2] * a[2];
    t3 = t3 - p;
    float r0 = c[2] * t1;
    p = c[3] * t0;
    r0 = r0 + p;
    p = t3 * c[0];
    r0 = r0 + p;
    p = c[1] * t2;
    r0 = r0 - p;
    float r1 = c[1] * t3;
    p = c[2] * t0;
    r1 = r1 - p;
    p = c[3] * t1;
    r1 = r1 + p;
    p = t2 * c[0];
    r1 = r1 + p;
    float r2 = c[2] * t3;
    p = c[1] * t0;
    r2 = r2 + p;
    p = t1 * c[0];
    r2 = r2 - p;
    p = c[3] * t2;
    r2 = r2 + p;
    float r3 = c[3] * t3;
    p = t0 * c[0];
    r3 = r3 - p;
    p = c[1] * t1;
    r3 = r3 - p;
    p = c[2] * t2;
    r3 = r3 - p;
    at<float>(frame + 0x2C, 0) = t3;
    at<float>(frame, 0) = r0;
    at<float>(frame, 4) = r1;
    at<float>(frame, 8) = r2;
    at<float>(frame, 0xC) = r3;
    at<float>(out, 0) = r0;
    at<float>(out, 4) = r1;
    at<float>(out, 8) = r2;
    at<float>(out, 0xC) = r3;
    ctx.eax = out;
    ctx.ecx = out;
}
}  // namespace
}  // namespace

// the quaternion in ecx, the vector on the stack (ret 4)
DECOMP_FUNC(0009F6C0) {
    const uint32_t vec = decomp::Arg(ctx, 0);
    decomp::Quat_RotateVector(ctx.ecx, vec, ctx.esp + 4);
    ctx.eax = vec;
    ctx.esp += 4 + 4;
}

// the matrix, the quaternion and the translation on the stack
DECOMP_FUNC(0009FA80) {
    decomp::Mat44_FromQuatTranslation(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the box and the corners on the stack
DECOMP_FUNC(0009F880) {
    decomp::FxBox_GetCorners(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// y and x on the stack; the result on the x87 stack
namespace decomp::exact {
// apsAtan2: the angle of (x, y) in radians by a polynomial (y over the length when y is the smaller, else x over it,
// measured from 0x83ed0c), x negative taking it from 0x7c8cc0 and y negative negating it; 0 when |y| + |x| is
// 0x83ed20. The result is pushed on the x87 stack and left in x's argument slot (x_slot); ah as the game's lahf after
// the first compare leaves it, xmm0 to xmm4 as its math leaves them. frame is the game's frame (three words)
static void apsAtan2(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xCu;  // 000A4AC0 sub esp, 0x0C
    x87_push(c, double(F(c.esp + 0x14u)));  // 000A4AC3 fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A4AC7 fabs
    FstpF(c, c.esp + 0x4u);  // 000A4AC9 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x10u)));  // 000A4ACD fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A4AD1 fabs
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000A4AD3 fst [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A4AD6 fadd [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 000A4ADA fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000A4AE0 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000A4AE2 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 000A4AE4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A4AE8 jp 0x000A4AFB
        c.xmm[0] = X86Xmm{};  // 000A4AEA xorps xmm0, xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A4AED movss [esp+0x14], xmm0
        x87_push(c, double(F(c.esp + 0x14u)));  // 000A4AF3 fld [esp+0x14]
        c.esp = c.esp + 0xCu;  // 000A4AF7 add esp, 0x0C
        return Ret(c);  // 000A4AFA ret
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 000A4AFB fld [esp+0x10]
    LoadSS(c, 0, R32(c.esp));  // 000A4AFF movss xmm0, dword ptr [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A4B04 fmul [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 000A4B08 movss xmm1, dword ptr [esp+0x04]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    x87_push(c, double(F(c.esp + 0x14u)));  // 000A4B11 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A4B15 fmul [esp+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000A4B19 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A4B1B fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 000A4B1D fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x8u);  // 000A4B23 fstp [esp+0x08]
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 000A4B27 movss xmm4, dword ptr [esp+0x08]
    if (fa > fb) {  // 000A4B2D jbe 0x000A4C16
        LoadSS(c, 0, R32(0x83EB24u));  // 000A4B33 movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 000A4B3B mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp, c.xmm[4].u[0]);  // 000A4B42 movss [esp], xmm4
        if (fa > fb) {  // 000A4B47 jbe 0x000A4B9A
            c.xmm[3] = c.xmm[4];  // 000A4B49 movaps xmm3, xmm4
            c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 000A4B4C mulss xmm3, xmm4
            c.xmm[0] = c.xmm[3];  // 000A4B50 movaps xmm0, xmm3
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000A4B53 mulss xmm0, xmm4
            c.xmm[2] = c.xmm[0];  // 000A4B57 movaps xmm2, xmm0
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE9Cu);  // 000A4B5A mulss xmm0, [0x0083EE9C]
            c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000A4B62 mulss xmm2, xmm3
            c.xmm[1] = c.xmm[2];  // 000A4B66 movaps xmm1, xmm2
            c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 000A4B69 mulss xmm2, [0x0083EE98]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000A4B71 mulss xmm1, xmm3
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE94u);  // 000A4B75 mulss xmm1, [0x0083EE94]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000A4B7D addss xmm1, xmm2
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000A4B81 addss xmm1, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 000A4B85 movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 000A4B8D addss xmm1, xmm4
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A4B91 subss xmm0, xmm1
            goto loc_000A4CD9;  // 000A4B95 jmp 0x000A4CD9
        }
        x87_push(c, double(F(0x83EB20u)));  // 000A4B9A fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000A4BA0 fsub [esp]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A4BA3 fmul [0x0083EB24]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A4BA9 fabs
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A4BAB fsqrt
        FstpF(c, c.esp);  // 000A4BAD fstp [esp]
        LoadSS(c, 3, R32(c.esp));  // 000A4BB0 movss xmm3, dword ptr [esp]
        c.xmm[4] = c.xmm[3];  // 000A4BB5 movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 000A4BB8 mulss xmm4, xmm3
        c.xmm[0] = c.xmm[4];  // 000A4BBC movaps xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000A4BBF mulss xmm0, xmm3
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 000A4BC3 mulss xmm3, [0x0083EBA8]
        c.xmm[2] = c.xmm[0];  // 000A4BCB movaps xmm2, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE90u);  // 000A4BCE mulss xmm0, [0x0083EE90]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A4BD6 mulss xmm2, xmm4
        c.xmm[1] = c.xmm[2];  // 000A4BDA movaps xmm1, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 000A4BDD mulss xmm2, [0x0083ED2C]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 000A4BE5 mulss xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE8Cu);  // 000A4BE9 mulss xmm1, [0x0083EE8C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000A4BF1 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A4BF5 subss xmm1, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 000A4BF9 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 000A4C01 subss xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EE88u);  // 000A4C05 addss xmm1, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A4C0D subss xmm0, xmm1
        goto loc_000A4CD9;  // 000A4C11 jmp 0x000A4CD9
    }
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 000A4C16 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 000A4C1A movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp, c.xmm[4].u[0]);  // 000A4C25 movss [esp], xmm4
    if (fa > fb) {  // 000A4C2A jbe 0x000A4C6E
        c.xmm[3] = c.xmm[4];  // 000A4C2C movaps xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 000A4C2F mulss xmm3, xmm4
        c.xmm[1] = c.xmm[3];  // 000A4C33 movaps xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 000A4C36 mulss xmm1, xmm4
        c.xmm[2] = c.xmm[1];  // 000A4C3A movaps xmm2, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE9Cu);  // 000A4C3D mulss xmm1, [0x0083EE9C]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000A4C45 mulss xmm2, xmm3
        c.xmm[0] = c.xmm[2];  // 000A4C49 movaps xmm0, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 000A4C4C mulss xmm2, [0x0083EE98]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000A4C54 mulss xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE94u);  // 000A4C58 mulss xmm0, [0x0083EE94]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A4C60 addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A4C64 addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000A4C68 addss xmm0, xmm4
        goto loc_000A4CD9;  // 000A4C6C jmp 0x000A4CD9
    }
    x87_push(c, double(F(0x83EB20u)));  // 000A4C6E fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000A4C74 fsub [esp]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A4C77 fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A4C7D fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A4C7F fsqrt
    FstpF(c, c.esp);  // 000A4C81 fstp [esp]
    LoadSS(c, 3, R32(c.esp));  // 000A4C84 movss xmm3, dword ptr [esp]
    c.xmm[4] = c.xmm[3];  // 000A4C89 movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 000A4C8C mulss xmm4, xmm3
    c.xmm[1] = c.xmm[4];  // 000A4C90 movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000A4C93 mulss xmm1, xmm3
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 000A4C97 mulss xmm3, [0x0083EBA8]
    c.xmm[2] = c.xmm[1];  // 000A4C9F movaps xmm2, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE90u);  // 000A4CA2 mulss xmm1, [0x0083EE90]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A4CAA mulss xmm2, xmm4
    c.xmm[0] = c.xmm[2];  // 000A4CAE movaps xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 000A4CB1 mulss xmm2, [0x0083ED2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000A4CB9 mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE8Cu);  // 000A4CBD mulss xmm0, [0x0083EE8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000A4CC5 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A4CC9 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000A4CCD subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EE88u);  // 000A4CD1 addss xmm0, [0x0083EE88]
loc_000A4CD9:
    c.xmm[1] = X86Xmm{};  // 000A4CD9 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 000A4CE1 jbe 0x000A4CF2
        LoadSS(c, 2, R32(0x7C8CC0u));  // 000A4CE3 movss xmm2, dword ptr [0x007C8CC0]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000A4CEB subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 000A4CEF movaps xmm0, xmm2
    }
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 000A4CF7 jbe 0x000A4D00
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A4CF9 subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 000A4CFD movaps xmm0, xmm1
    }
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A4D00 movss [esp+0x14], xmm0
    x87_push(c, double(F(c.esp + 0x14u)));  // 000A4D06 fld [esp+0x14]
    c.esp = c.esp + 0xCu;  // 000A4D0A add esp, 0x0C
    return Ret(c);  // 000A4D0D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000A4AC0) { decomp::exact::apsAtan2(ctx); }

// the list on the stack
DECOMP_FUNC(00298F50) {
    ctx.eax = decomp::ParamChoiceList_PickRandom(decomp::Arg(ctx, 0), ctx.esp - 0x8C);
    decomp::ReturnCdecl(ctx);
}

// forward in edi, right in esi, up in ebx
DECOMP_FUNC(0029A430) {
    decomp::FX_AxesFromForward(ctx.edi, ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the quaternion out and the x, y and z angles on the stack; eax and ecx out
DECOMP_FUNC(000A00F0) {
    decomp::Quat_FromEuler(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// ---- from fx_spawn.cpp ----
// The particle system's effect spawning, decompiled: an effect made and placed (by a matrix or at a point), a
// particle group set up with its buffer, the timed spawn action that starts an effect at each particle whose timer
// runs out, a shake and rumble started from its description, a pointer vector resized and a pool added to a set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;

constexpr uint32_t kEffectCount = 0x00909B8C;  // the effects spawned this frame (at most 0x78)
constexpr uint32_t kEffectList = 0x009099AC;   // their pointers

// apsEffect_Spawn: unless 0x78 effects were spawned already, an effect of the template (a2, a3) made
// (apsEffect_Create 0x95670); when spawning is shut (0x9099a8) or the list is full it is marked dead (+0x4e bit 4),
// destroyed and given back to the pool (0x909994 + 8), and 0 is answered. Else it is listed and placed: its 64-byte
// matrix copied, multiplied by the given matrix and point (0x9fa80) when there is one, else only moved to the point
// (four words), then set (0x95600). Answers the effect
uint32_t apsEffect_Spawn(uint32_t matrix, uint32_t point, uint32_t def, uint32_t owner) {
    if (int32_t(title_global<uint32_t>(kEffectCount)) >= 0x78) return 0;
    const uint32_t effect = Call(0x00095670, {def, owner});
    if (effect == 0) return 0;
    if (title_global<uint32_t>(0x009099A8) != 0 || title_global<uint32_t>(kEffectCount) == 0x78) {
        at<uint16_t>(effect, 0x4E) = uint16_t(at<uint16_t>(effect, 0x4E) | 4);
        CallRegs(0x00094AD0, {{kEcx, effect}}, {});
        CallRegs(0x0009B770, {{kEcx, title_global<uint32_t>(0x00909994) + 8}}, {effect});
        return 0;
    }
    title_global<uint32_t>(kEffectList + title_global<uint32_t>(kEffectCount) * 4) = effect;
    title_global<uint32_t>(kEffectCount) += 1;
    GuestArray<uint32_t, 16> local({});
    for (uint32_t i = 0; i < 16; i++) at<uint32_t>(local.addr(), i * 4) = at<uint32_t>(effect, i * 4);
    if (matrix != 0) {
        Call(0x0009FA80, {local.addr(), matrix, point});
    } else {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(local.addr(), 0x30 + i * 4) = at<uint32_t>(point, i * 4);
    }
    CallRegs(0x00095600, {{kEcx, effect}}, {local.addr()});
    return effect;
}

// apsActionSpawnTimed_Apply (ecx the action, its definition at +4: +8 the period, +0xc the effect, +0x10 the first
// delay): for each particle from first to end (the pool's +0x88 the stride) its timer (the byte offset +0xa0) gets
// the first delay while its age (offset +0x95) is 0, then counts down by the time step; when it runs out it starts
// again (the period added, and at least the period) and the effect is spawned at the particle's position, with the
// particle's matrix (offset +0x91) when the pool has one (+0x84 bit 0x20)
void apsActionSpawnTimed_Apply(uint32_t action, uint32_t first, uint32_t end, uint32_t pool, float dt) {
    const uint32_t def = at<uint32_t>(action, 4);
    float period = at<float>(def, 8);
    const uint32_t effect = at<uint32_t>(def, 0x0C);
    if (effect == 0) return;
    const uint32_t stride = at<uint32_t>(pool, 0x88);
    uint32_t age = first + at<uint8_t>(pool, 0x95);
    uint32_t timer = first + at<uint8_t>(pool, 0xA0);
    uint32_t matrix = 0;
    if (at<uint8_t>(pool, 0x84) & 0x20) matrix = first + at<uint8_t>(pool, 0x91);
    for (uint32_t p = first; p != end;) {
        if (at<float>(age, 0) == 0.0f) at<float>(timer, 0) = at<float>(at<uint32_t>(action, 4), 0x10) + at<float>(timer, 0);
        float t = at<float>(timer, 0) - dt;
        at<float>(timer, 0) = t;
        if (0.0f >= t) {  // comiss: not when unordered
            t = t + period;
            at<float>(timer, 0) = t;
            if (0.0f >= t) at<float>(timer, 0) = period;
            GuestArray<uint32_t, 4> position({at<uint32_t>(p, 0), at<uint32_t>(p, 4), at<uint32_t>(p, 8), at<uint32_t>(p, 12)});
            Call(0x000956E0, {matrix, position.addr(), effect, title_global<uint32_t>(0x00909998)});
        }
        age += stride;
        p += stride;
        timer += stride;
        if (matrix != 0) matrix += stride;
    }
}


// ShakeRumble_Start (ecx the shake description: two channels of 0x20 bytes from +4, each {start, strength, hold,
// fade out, fade in, the sound name}): the manager's next id taken (its first word, counted on); each channel with a
// strength above 0x83eafc gets a record from the small heap (0x95f5c8, 0x30 bytes) set up by ShakeRumbleRecord_Init
// (0x24110: the record in esi, the fade out in xmm1, the name copied into its by-value slot by ScriptString_Copy
// 0x11d5e0), appended to the channel's list (the manager's +0x10 / +0x20: end node, count at -0xc). The id written to
// out and out answered. The calls run at the game's stack depth: the name's slot is the one the game pushes
uint32_t ShakeRumble_Start(uint32_t desc, uint32_t manager, uint32_t out, float falloff) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t id = at<uint32_t>(manager, 0);
    at<uint32_t>(manager, 0) = id + 1;
    kernel::W32(entry + 4, 2);  // the game counts the channels down in the manager's argument slot
    for (uint32_t channel = 0; channel < 2; channel++) {
        const uint32_t ch = desc + 0x14 + channel * 0x20;  // the game's edi: the channel's fade in
        const uint32_t list = manager + 0x10 + channel * 0x10;
        if (!(at<float>(ch, -0x0C) > g(0x0083EAFC))) {
            kernel::W32(entry + 4, 1 - channel);
            continue;
        }
        c.esp = entry - 20;  // push ecx, ebx, ebp, esi, edi
        const uint32_t record = CallRegs(0x00044850, {{kEcx, title_global<uint32_t>(0x0095F5C8)}}, {0x30, 0});
        if (record != 0) {
            c.esp = entry - 24;  // the name's by-value slot
            const uint32_t name = c.esp;
            CallRegs(0x0011D5E0, {{kEcx, name}}, {ch + 4});
            c.xmm[1].f[0] = at<float>(ch, -4);
            c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
            CallRegs(0x00024110, {{kEcx, Bits(falloff)}, {&X86Context::esi, record}},
                     {id, at<uint32_t>(ch, -0x10), Bits(falloff), at<uint32_t>(ch, -0x0C), at<uint32_t>(ch, -8),
                      at<uint32_t>(ch, 0)});
        }
        c.esp = entry;
        at<uint32_t>(record, 0) = list - 4;
        const uint32_t last = at<uint32_t>(list, 0);
        at<uint32_t>(record, 4) = last;
        at<uint32_t>(last, 0) = record;
        at<uint32_t>(list, 0) = record;
        at<uint32_t>(list, -0x0C) += 1;
        kernel::W32(entry + 4, 1 - channel);
    }
    c.esp = entry;
    at<uint32_t>(out, 0) = id;
    return out;
}


// the game's stack depth below the entry esp for the life of the scope (its pushes), so the calls run on the same
// stack addresses as in the game
struct Depth {
    uint32_t saved;
    explicit Depth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth() { t_ctx->esp = saved; }
};

// the effects allocator 0x8bb760: its +4 allocates (size, alignment), its +8 frees; the vtable in edx
uint32_t FxAlloc(uint32_t size, uint32_t align) {
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t vtable = at<uint32_t>(allocator, 0);
    return CallRegs(at<uint32_t>(vtable, 4), {{kEcx, allocator}, {kEdx, vtable}, {kEax, size}}, {size, align});
}
uint32_t FxFree(uint32_t block) {
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t vtable = at<uint32_t>(allocator, 0);
    return CallRegs(at<uint32_t>(vtable, 8), {{kEcx, allocator}, {kEdx, vtable}, {kEax, block}}, {block});
}

// apsPtrVector_Resize (ecx the vector: +0 its data, +4 its capacity, +6 its count, 16-bit): a size within the
// capacity only sets the count (the old count left in the argument's slot, as the game's code does); else a new
// block of that many pointers allocated with the allocation hook 0x909948 off for the call (0 answered without
// memory), the pointers copied over, the old block freed the same way, and the size made count and capacity
uint32_t apsPtrVector_Resize(uint32_t vec, uint32_t size) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    if (int32_t(size) <= int32_t(at<int16_t>(vec, 4))) {
        const int32_t old = at<int16_t>(vec, 6);
        at<uint16_t>(vec, 6) = uint16_t(size);
        kernel::W32(entry + 4, uint32_t(old));
        return 1;
    }
    Depth d(16);  // push ebp, esi, ebx, edi
    uint32_t hook = title_global<uint32_t>(0x00909948);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t data = FxAlloc(size * 4, 4);
    title_global<uint32_t>(0x00909948) = hook;
    if (data == 0) return 0;
    for (int32_t i = 0; i < at<int16_t>(vec, 6); i++) at<uint32_t>(data, uint32_t(i) * 4) = at<uint32_t>(at<uint32_t>(vec, 0), uint32_t(i) * 4);
    if (at<uint32_t>(vec, 0) != 0) {
        hook = title_global<uint32_t>(0x00909948);
        title_global<uint32_t>(0x00909948) = 0;
        FxFree(at<uint32_t>(vec, 0));
        title_global<uint32_t>(0x00909948) = hook;
        at<uint32_t>(vec, 0) = 0;
        at<uint16_t>(vec, 4) = 0;
        at<uint16_t>(vec, 6) = 0;
    }
    at<uint32_t>(vec, 0) = data;
    at<uint16_t>(vec, 6) = uint16_t(size);
    at<uint16_t>(vec, 4) = uint16_t(size);
    return 1;
}

// apsPoolSet_AddPool (ecx the pool set; the item size and count, ret 8): nothing for an empty pool (0 answered); else
// one block (16 aligned) holding the pool's header (the size times 8 plus 0xa3, rounded to 0x80) and its items
// (rounded to 0x80): the header cleared (+0xc 0x7fffffff, +0x10 and the 16-bit +0x20 -1, +0x1c its free list at
// +0x24), the items laid out (0x9b9d0) and the pool added to the set's list (apsPtrVector_PushBack, through the
// argument's slot, where the game keeps the pool); 1 answered
uint32_t apsPoolSet_AddPool(uint32_t set, uint32_t item_size, uint32_t count) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t total = item_size * count;
    if (int32_t(total) <= 0) return 0;
    Depth d(16);  // push ebx, ebp, edi, esi
    const uint32_t header = (item_size * 8 + 0xA3) & 0xFFFFFF80u;
    const uint32_t pool = FxAlloc(((total + 0x7F) & 0xFFFFFF80u) + header, 0x10);
    if (pool == 0) return 0;
    at<uint32_t>(pool, 0x10) = 0xFFFFFFFFu;
    at<uint16_t>(pool, 0x20) = 0xFFFF;
    at<uint32_t>(pool, 0x1C) = pool + 0x24;
    at<uint32_t>(pool, 0) = 0;
    at<uint32_t>(pool, 4) = 0;
    at<uint32_t>(pool, 8) = 0;
    at<uint32_t>(pool, 0x0C) = 0x7FFFFFFF;
    at<uint32_t>(pool, 0x14) = 0;
    at<uint32_t>(pool, 0x18) = 0;
    kernel::W32(entry + 4, pool);
    CallRegs(0x0009B9D0, {{kEcx, pool}, {kEdx, count}, {kEax, pool}}, {item_size, count, pool + header});
    CallRegs(0x0009F570, {{kEcx, set}, {kEax, entry + 4}}, {entry + 4});
    return 1;
}
}  // namespace
}  // namespace

// cdecl: the matrix, the point, the template and its owner
DECOMP_FUNC(000956E0) {
    ctx.eax = decomp::apsEffect_Spawn(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the group in ecx; the capacity, the renderer, the layout and the sorted flag (ret 0x10)
namespace decomp::exact {
// apsGroup_Create (ecx the group): the renderer (a1) and the nine-word layout (a2, +0x84..: +0x88 the particle size)
// kept, the capacity (a0, +0xa8), counts and the bounds cleared, the bounds' min (+0x60) set to the big value
// 0x7c5000 in four lanes and the max (+0x70) to the same with the sign mask 0x7c52d0, the free index -1 (+0xac) and
// the flags 1, or 3 with a3 (+0xae); the particle buffer allocated (the allocator 0x8bb760, its +4: size times
// capacity, 0x80 aligned). Without memory an error is printed and 0 answered; else the matrix (+0x10) made identity,
// +0xb0..+0xb8 cleared and 1 answered
static void apsGroup_Create(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00097A10 push ebp
    c.ebp = c.esp;  // 00097A11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00097A13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 00097A16 sub esp, 0x14
    c.xmm[0] = X86Xmm{};  // 00097A19 xorps xmm0, xmm0
    c.eax = R32(c.ebp + 0xCu);  // 00097A1C mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 00097A1F push ebx
    c.ebx = c.ecx;  // 00097A20 mov ebx, ecx
    W32(c.ebx, c.eax);  // 00097A22 mov [ebx], eax
    W32(c.ebx + 0x80u, c.xmm[0].u[0]);  // 00097A24 movss [ebx+0x80], xmm0
    Push(c, c.esi);  // 00097A2C push esi
    c.esi = R32(c.ebp + 0x10u);  // 00097A2D mov esi, [ebp+0x10]
    Push(c, c.edi);  // 00097A30 push edi
    c.edi = c.ebx + 0x84u;  // 00097A31 lea edi, [ebx+0x84]
    c.ecx = 0x9u;  // 00097A37 mov ecx, 0x09
    x86_rep_movs(c, kernel::g_base, 4);  // 00097A3C rep movsd
    c.ecx = R32(c.ebp + 0x8u);  // 00097A3E mov ecx, [ebp+0x08]
    W32(c.ebx + 0xA8u, c.ecx);  // 00097A41 mov [ebx+0xA8], ecx
    c.esi = 0u;  // 00097A47 xor esi, esi
    W32(c.ebx + 0xC0u, c.esi);  // 00097A49 mov [ebx+0xC0], esi
    W32(c.ebx + 0xC4u, c.esi);  // 00097A4F mov [ebx+0xC4], esi
    W32(c.ebx + 0x58u, c.xmm[0].u[0]);  // 00097A55 movss [ebx+0x58], xmm0
    W32(c.ebx + 0x54u, c.xmm[0].u[0]);  // 00097A5A movss [ebx+0x54], xmm0
    W32(c.ebx + 0x50u, c.xmm[0].u[0]);  // 00097A5F movss [ebx+0x50], xmm0
    LoadSS(c, 0, R32(0x7C5000u));  // 00097A64 movss xmm0, dword ptr [0x007C5000]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00097A6C movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00097A72 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00097A78 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00097A7E movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00097A84 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.ebx + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00097A89 movups [ebx+0x60], xmm0
    { uint32_t ea = (uint32_t)(0x7C52D0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097A8D movaps xmm1, [0x007C52D0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00097A94 xorps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097A97 movaps [esp+0x10], xmm1
    c.eax = R32(c.esp + 0x10u);  // 00097A9C mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 00097AA0 mov ecx, [esp+0x14]
    c.edx = c.ebx + 0x70u;  // 00097AA4 lea edx, [ebx+0x70]
    W32(c.edx, c.eax);  // 00097AA7 mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 00097AA9 mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 00097AAD mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00097AB0 mov ecx, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 00097AB4 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 00097AB7 mov [edx+0x0C], ecx
    c.edx = R32(c.ebp + 0x14u);  // 00097ABA mov edx, [ebp+0x14]
    c.eax = R32(c.ebx + 0x88u);  // 00097ABD mov eax, [ebx+0x88]
    c.edx = 0u - c.edx;  // 00097AC3 neg edx
    c.edx = c.edx != 0 ? 0xFFFFFFFFu : 0u;  // sbb edx, edx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebx + 0xA8u)));  // 00097AC7 imul eax, [ebx+0xA8]
    c.edx = c.edx & 0x2u;  // 00097ACE and edx, 0x02
    c.edx = c.edx | 0x1u;  // 00097AD1 or edx, 0x01
    W16(c.ebx + 0xACu, uint16_t(0xFFFFu));  // 00097AD4 mov word ptr [ebx+0xAC], 0xFFFF
    W16(c.ebx + 0xAEu, uint16_t((c.edx & 0xFFFF)));  // 00097ADD mov word ptr [ebx+0xAE], dx
    c.ecx = R32(0x8BB760u);  // 00097AE4 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00097AEA mov edx, [ecx]
    Push(c, 0x80u);  // 00097AEC push 0x80
    Push(c, c.eax);  // 00097AF1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00097AF5);  // 00097AF2 call [edx+0x04]
    ua = c.eax; ub = c.esi;
    W32(c.ebx + 0xBCu, c.eax);  // 00097AF7 mov [ebx+0xBC], eax
    if (ua == ub) {  // 00097AFD jnz 0x00097B1F
        c.eax = R32(0x909908u);  // 00097AFF mov eax, [0x00909908]
        Push(c, 0x7C5520u);  // 00097B04 push 0x7C5520
        Push(c, 0x1u);  // 00097B09 push 0x01
        Push(c, c.eax);  // 00097B0B push eax
        CallAt(c, 0x0009D000, 0x00097B11);  // 00097B0C call 0x0009D000
        c.esp = c.esp + 0xCu;  // 00097B11 add esp, 0x0C
        c.eax = 0u;  // 00097B14 xor eax, eax
        c.edi = Pop(c);  // 00097B16 pop edi
        c.esi = Pop(c);  // 00097B17 pop esi
        c.ebx = Pop(c);  // 00097B18 pop ebx
        c.esp = c.ebp;  // 00097B19 mov esp, ebp
        c.ebp = Pop(c);  // 00097B1B pop ebp
        return Ret(c, 0x10);  // 00097B1C ret 0x10
    }
    c.ecx = c.ebx + 0x10u;  // 00097B1F lea ecx, [ebx+0x10]
    Push(c, c.ecx);  // 00097B22 push ecx
    CallAt(c, 0x0001C140, 0x00097B28);  // 00097B23 call 0x0001C140
    c.xmm[0] = X86Xmm{};  // 00097B28 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 00097B2B add esp, 0x04
    c.edi = Pop(c);  // 00097B2E pop edi
    c.esi = Pop(c);  // 00097B2F pop esi
    W32(c.ebx + 0xB0u, c.xmm[0].u[0]);  // 00097B30 movss [ebx+0xB0], xmm0
    W32(c.ebx + 0xB4u, c.xmm[0].u[0]);  // 00097B38 movss [ebx+0xB4], xmm0
    W32(c.ebx + 0xB8u, c.xmm[0].u[0]);  // 00097B40 movss [ebx+0xB8], xmm0
    c.eax = 0x1u;  // 00097B48 mov eax, 0x01
    c.ebx = Pop(c);  // 00097B4D pop ebx
    c.esp = c.ebp;  // 00097B4E mov esp, ebp
    c.ebp = Pop(c);  // 00097B50 pop ebp
    return Ret(c, 0x10);  // 00097B51 ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(00097A10) { decomp::exact::apsGroup_Create(ctx); }

// the action in ecx; the first and end particles, the pool, two unused, the time step (ret 0x18)
DECOMP_FUNC(000A1730) {
    decomp::apsActionSpawnTimed_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                      decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the description in ecx; the manager, the id's out and the falloff (ret 0xc)
DECOMP_FUNC(0029B1F0) {
    ctx.eax = decomp::ShakeRumble_Start(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::ArgF(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

// the vector in ecx, the size (ret 4)
DECOMP_FUNC(0009C620) {
    ctx.eax = decomp::apsPtrVector_Resize(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool set in ecx; the item size and count (ret 8)
DECOMP_FUNC(0009BF50) {
    ctx.eax = decomp::apsPoolSet_AddPool(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// ---- from fx_update.cpp ----
// The effects' per-frame upkeep, decompiled: an effect's components updated and the finished ones freed, the sound
// components over a limit dropped, and the finished effects' markers drawn and freed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A component list is a count followed by the components (each a C++ object of the game: vtable +0 its deleting
// destructor, +4 its update, +0x10 its stop, +0x18 "finished"); a component's +0xc is its entity's handle (an index in
// the low 12 bits into the 0x540-entry table 0x97A968, 8 bytes each: the entity, then the handle's serial).
namespace decomp {
namespace {

constexpr uint32_t kHandles = 0x0097A968;  // the entity handle table (entity, serial)

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// the entity a handle names, or 0 when the handle is stale or out of range
uint32_t HandleEntity(uint32_t handle) {
    const int32_t index = int32_t(handle & 0xFFF);
    if (index >= 0x540 || (handle >> 12) != title_global<uint32_t>(kHandles + uint32_t(index) * 8 + 4)) return 0;
    return title_global<uint32_t>(kHandles + uint32_t(index) * 8);
}

// a list's component removed: deleted (vtable +0, 1) and the last one moved into its place
void RemoveComponent(uint32_t list, uint32_t index) {
    const uint32_t slot = list + 4 + index * 4;
    const uint32_t component = kernel::R32(slot);
    if (component != 0) VCall(component, 0, {1});
    kernel::W32(slot, kernel::R32(list + at<uint32_t>(list, 0) * 4));
    if (at<uint32_t>(list, 0) != 0) at<uint32_t>(list, 0)--;
}
}  // namespace

// FX_UpdateEffect: an effect's components updated with the time (nothing while +0x50 bit 1 is set; the list pruned
// first by 0x296C90 when bit 0 is). A finished component (+0x18) has its entity's notify (+0x3c4) sent and cleared
// (Scr_Notify 0x2B75C0, the entity in esi) and is removed; a slot whose component was removed by the update itself
// is done again
void FX_UpdateEffect(uint32_t fx, uint32_t time) {
    if ((at<uint32_t>(fx, 0x50) >> 1) & 1) return;
    if (at<uint8_t>(fx, 0x50) & 1) CallReg(&X86Context::esi, fx, 0x00296C90, {});
    uint32_t count = at<uint32_t>(fx, 0);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t slot = fx + 4 + i * 4;
        VCall(kernel::R32(slot), 4, {time});
        if (int32_t(count) > at<int32_t>(fx, 0)) {
            i--, count--;
            continue;
        }
        const uint32_t component = kernel::R32(slot);
        if ((VCall(component, 0x18) & 0xFF) == 0) continue;
        const uint32_t entity = HandleEntity(at<uint32_t>(component, 0xC));
        if (entity != 0 && at<uint32_t>(entity, 0x3C4) != 0) {
            CallReg(&X86Context::esi, entity, 0x002B75C0, {at<uint32_t>(entity, 0x3C4)});
            at<uint32_t>(entity, 0x3C4) = 0;
            at<uint32_t>(entity, 0x3C8) = 0;
        }
        RemoveComponent(fx, i);
        i--, count--;
    }
}

// FX_LimitSoundComponents: among the lists (a count, then component lists) the playing sound components (+0x2a bit
// 2) of one alias (+4) on one entity are counted; at the limit or over it the one of highest priority (+0x28, the
// first found on a tie) is stopped (+0x10) and removed. eax the count
uint32_t FX_LimitSoundComponents(uint32_t lists, uint32_t alias, uint32_t entity, int32_t limit) {
    uint32_t best = 0, best_list = 0, best_index = 0;
    int32_t best_priority = 0, found = 0;
    bool over = false;
    const uint32_t count = at<uint32_t>(lists, 0);
    for (uint32_t l = 0; l < count; l++) {
        const uint32_t list = at<uint32_t>(lists, 4 + l * 4);
        const uint32_t n = at<uint32_t>(list, 0);
        for (uint32_t k = 0; k < n; k++) {
            const uint32_t c = at<uint32_t>(list, 4 + k * 4);
            if (c == 0 || ((at<uint8_t>(c, 0x2A) >> 2) & 1) == 0) continue;
            if (entity != HandleEntity(at<uint32_t>(c, 0xC)) || alias != at<uint32_t>(c, 4)) continue;
            if (++found >= limit) over = true;
            const int32_t priority = at<int16_t>(c, 0x28);
            if (best != 0 && priority <= best_priority) continue;
            best = c;
            best_priority = priority;
            best_list = l;
            best_index = k;
        }
    }
    if (over) {
        VCall(best, 0x10);
        RemoveComponent(at<uint32_t>(lists, 4 + best_list * 4), best_index);
    }
    return uint32_t(found);
}

// FX_FreeFinishedEffects: each effect marker of the list 0x988714 (count 0x98871C) still marked (+0xc) drawn as a
// sphere of radius 2 at its position (0x6F9F0, colour 1, 0x83EB58, 0, 1) and unmarked; the others freed and taken
// out of the list, which is closed up
void FX_FreeFinishedEffects() {
    const uint32_t list = title_global<uint32_t>(0x00988714);
    const uint32_t end = list + title_global<uint32_t>(0x0098871C) * 4;
    bool removed = false;
    for (uint32_t p = list; p != end; p += 4) {
        const uint32_t marker = kernel::R32(p);
        if (at<uint8_t>(marker, 0xC) != 0) {
            const float one = g(0x0083EB20);
            GuestArray<float, 8> vectors({at<float>(marker, 0), at<float>(marker, 4), at<float>(marker, 8),
                                          at<float>(marker, 0), one, g(0x0083EB58), 0.0f, one});
            Call(0x0006F9F0, {0x40000000, vectors.addr(), title_global<uint32_t>(0x0095F6EC),
                              title_global<uint32_t>(0x008DB380), vectors.addr() + 16});
            at<uint8_t>(marker, 0xC) = 0;
        } else {
            kernel::W32(p, 0);
            Call(0x000428D0, {marker});
            removed = true;
        }
    }
    if (!removed) return;
    // std::remove of the empty slots, then the count cut to the slots kept
    const uint32_t first = title_global<uint32_t>(0x00988714);
    const uint32_t last = first + title_global<uint32_t>(0x0098871C) * 4;
    uint32_t out = first;
    for (uint32_t p = first; p != last; p += 4) {
        const uint32_t v = kernel::R32(p);
        if (v == 0) continue;
        if (out != p) kernel::W32(out, v);
        out += 4;
    }
    title_global<uint32_t>(0x0098871C) -= (last - out) / 4;
}

// the library allocator's free (0x8BB760 vtable +8) of an array's block, the allocation tag 0x909948 set to 1 and
// 0x8BB764 to -1 for the call; the array's data and its two 16-bit counts cleared
void FreeArray(uint32_t array) {
    const uint32_t saved_764 = title_global<uint32_t>(0x008BB764), saved_tag = title_global<uint32_t>(0x00909948);
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 1;
    VCall(allocator, 8, {at<uint32_t>(array, 0)});
    title_global<uint32_t>(0x00909948) = saved_tag;
    title_global<uint32_t>(0x008BB764) = saved_764;
    at<uint32_t>(array, 0) = 0;
    at<uint16_t>(array, 4) = 0;
    at<uint16_t>(array, 6) = 0;
}

// FxSystem_Destroy: each emitter of the system's list (+0x54, count +0x5a) released to the emitter pool 0x909F60
// (0x9F350, with the system's +0x4e bit 2), the two arrays (+0x5c, +0x54) freed, the owner's (+0x48) count +0xb0
// taken down (the inlined destructors then find both arrays already freed)
void FxSystem_Destroy(uint32_t system) {
    const uint32_t pool = title_global<uint32_t>(0x00909F60);
    const uint32_t first = at<uint32_t>(system, 0x54);
    const uint32_t end = first + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
    const uint32_t flag = at<uint8_t>(system, 0x4E) & 4;
    for (uint32_t p = first; p != end; p += 4) {
        const uint32_t emitter = kernel::R32(p);
        if (emitter != 0) CallReg(&X86Context::ecx, pool, 0x0009F350, {emitter, flag});
    }
    if (at<uint32_t>(system, 0x5C) != 0) FreeArray(system + 0x5C);
    if (at<uint32_t>(system, 0x54) != 0) FreeArray(system + 0x54);
    const uint32_t owner = at<uint32_t>(system, 0x48);
    if (owner != 0) at<uint32_t>(owner, 0xB0)--;
}

}  // namespace

// the component in esi; eax the component
namespace decomp::exact {
// FxSoundComponent_Create: a sound component made in place from the template 0x96D8E8 (vtable 0x837674): the
// alias, handle, owner, volumes and pitch ranges, an optional offset (0x96D8FC, flag 0x40), the flags 0x10 and 8 from
// the template, 4 always; its sound looked up by name (0xC5810); the handle's entity (entity 0 when the handle is
// stale, as the game reads it) given the component's id (+4) in +0x3c8 when it has a notify (+0x3c4) and no id yet;
// then a first update (0x29D7C0). eax the component
static void FxSoundComponent_Create(X86Context& c) {
    Push(c, c.ebx);  // 0029DF60 push ebx
    Push(c, c.ebp);  // 0029DF61 push ebp
    Push(c, c.edi);  // 0029DF62 push edi
    LoadSS(c, 0, R32(0x96D8F4u));  // 0029DF63 movss xmm0, dword ptr [0x0096D8F4]
    c.eax = R32(0x96D8F0u);  // 0029DF6B mov eax, [0x0096D8F0]
    c.ecx = R32(0x96D8ECu);  // 0029DF70 mov ecx, [0x0096D8EC]
    c.edx = R32(0x96D8E8u);  // 0029DF76 mov edx, [0x0096D8E8]
    c.ebx = 0u;  // 0029DF7C xor ebx, ebx
    W32(c.esi + 0xCu, c.ebx);  // 0029DF7E mov [esi+0x0C], ebx
    W16(c.esi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 0029DF81 mov word ptr [esi+0x2A], bx
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 0029DF85 movss [esi+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 0029DF8A xorps xmm0, xmm0
    W32(c.esi + 0x8u, c.edx);  // 0029DF8D mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.ecx);  // 0029DF90 mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.eax);  // 0029DF93 mov [esi+0x10], eax
    W32(c.esi + 0x14u, c.ebx);  // 0029DF96 mov [esi+0x14], ebx
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 0029DF99 movss [esi+0x24], xmm0
    W16(c.esi + 0x28u, uint16_t((c.ebx & 0xFFFF)));  // 0029DF9E mov word ptr [esi+0x28], bx
    W32(c.esi + 0x4u, c.ebx);  // 0029DFA2 mov [esi+0x04], ebx
    W16(c.esi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 0029DFA5 mov word ptr [esi+0x2A], bx
    W32(c.esi, 0x837674u);  // 0029DFA9 mov dword ptr [esi], 0x837674
    W32(c.esi + 0x64u, c.ebx);  // 0029DFAF mov [esi+0x64], ebx
    LoadSS(c, 0, R32(0x96D904u));  // 0029DFB2 movss xmm0, dword ptr [0x0096D904]
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0029DFBA movss [esi+0x40], xmm0
    LoadSS(c, 0, R32(0x96D908u));  // 0029DFBF movss xmm0, dword ptr [0x0096D908]
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 0029DFC7 movss [esi+0x44], xmm0
    LoadSS(c, 0, R32(0x96D90Cu));  // 0029DFCC movss xmm0, dword ptr [0x0096D90C]
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0029DFD4 movss [esi+0x48], xmm0
    LoadSS(c, 0, R32(0x96D910u));  // 0029DFD9 movss xmm0, dword ptr [0x0096D910]
    W32(c.esi + 0x4Cu, c.xmm[0].u[0]);  // 0029DFE1 movss [esi+0x4C], xmm0
    LoadSS(c, 0, R32(0x96D914u));  // 0029DFE6 movss xmm0, dword ptr [0x0096D914]
    W32(c.esi + 0x50u, c.xmm[0].u[0]);  // 0029DFEE movss [esi+0x50], xmm0
    LoadSS(c, 0, R32(0x96D900u));  // 0029DFF3 movss xmm0, dword ptr [0x0096D900]
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 0029DFFB movss [esi+0x54], xmm0
    W16(c.esi + 0x5Cu, uint16_t((c.ebx & 0xFFFF)));  // 0029E000 mov word ptr [esi+0x5C], bx
    c.eax = R32(0x96D92Cu);  // 0029E004 mov eax, [0x0096D92C]
    W32(c.esi + 0x60u, c.eax);  // 0029E009 mov [esi+0x60], eax
    if (R32(0x96D8FCu) != c.ebx) {  // 0029E012 jz 0x0029E037
        W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x40u));  // 0029E014 or byte ptr [esi+0x2A], 0x40
        c.edx = R32(0x96D8FCu);  // 0029E018 mov edx, [0x0096D8FC]
        c.eax = R32(c.edx);  // 0029E01E mov eax, [edx]
        c.ecx = c.esi + 0x30u;  // 0029E020 lea ecx, [esi+0x30]
        W32(c.ecx, c.eax);  // 0029E023 mov [ecx], eax
        c.eax = R32(c.edx + 0x4u);  // 0029E025 mov eax, [edx+0x04]
        W32(c.ecx + 0x4u, c.eax);  // 0029E028 mov [ecx+0x04], eax
        c.eax = R32(c.edx + 0x8u);  // 0029E02B mov eax, [edx+0x08]
        W32(c.ecx + 0x8u, c.eax);  // 0029E02E mov [ecx+0x08], eax
        c.edx = R32(c.edx + 0xCu);  // 0029E031 mov edx, [edx+0x0C]
        W32(c.ecx + 0xCu, c.edx);  // 0029E034 mov [ecx+0x0C], edx
    }
    if (R32(0x96D91Cu) != c.ebx) {  // 0029E03D jz 0x0029E043
        W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x10u));  // 0029E03F or byte ptr [esi+0x2A], 0x10
    }
    if (uint32_t(R8(0x96D920u)) != (c.ebx & 0xFF)) {  // 0029E049 jz 0x0029E04F
        W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x8u));  // 0029E04B or byte ptr [esi+0x2A], 0x08
    }
    W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x4u));  // 0029E04F or byte ptr [esi+0x2A], 0x04
    SetLow16(c.eax, uint32_t(R16(0x96D918u)));  // 0029E053 mov ax, word ptr [0x0096D918]
    W16(c.esi + 0x5Eu, uint16_t((c.eax & 0xFFFF)));  // 0029E059 mov word ptr [esi+0x5E], ax
    c.ecx = R32(0x96D924u);  // 0029E05D mov ecx, [0x0096D924]
    W32(c.esi + 0x4u, c.ecx);  // 0029E063 mov [esi+0x04], ecx
    c.edx = R32(0x96D8F8u);  // 0029E066 mov edx, [0x0096D8F8]
    Push(c, c.edx);  // 0029E06C push edx
    CallAt(c, 0x000C5810, 0x0029E072);  // 0029E06D call 0x000C5810
    W32(c.esi + 0x68u, c.eax);  // 0029E072 mov [esi+0x68], eax
    c.ecx = R32(0x96D8ECu);  // 0029E075 mov ecx, [0x0096D8EC]
    c.eax = c.ecx;  // 0029E07B mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029E07D and eax, 0xFFF
    c.esp = c.esp + 0x4u;  // 0029E082 add esp, 0x04
    c.edx = 0u;  // 0029E085 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0029E0A5;  // 0029E08C jnl 0x0029E0A5
    c.ebp = R32(c.eax * 8 + 0x97A96Cu);  // 0029E08E mov ebp, [eax*8+0x97A96C]
    c.edi = c.ecx;  // 0029E095 mov edi, ecx
    c.edi = c.edi >> 12u;  // 0029E097 shr edi, 0x0C
    if (c.edi != c.ebp) goto loc_0029E0A5;  // 0029E09C jnz 0x0029E0A5
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0029E09E mov edx, [eax*8+0x97A968]
loc_0029E0A5:
    if (R32(c.edx + 0x3C4u) == c.ebx) goto loc_0029E10A;  // 0029E0AB jz 0x0029E10A
    c.eax = c.ecx;  // 0029E0AD mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029E0AF and eax, 0xFFF
    c.edx = 0u;  // 0029E0B4 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0029E0D4;  // 0029E0BB jnl 0x0029E0D4
    c.ebp = R32(c.eax * 8 + 0x97A96Cu);  // 0029E0BD mov ebp, [eax*8+0x97A96C]
    c.edi = c.ecx;  // 0029E0C4 mov edi, ecx
    c.edi = c.edi >> 12u;  // 0029E0C6 shr edi, 0x0C
    if (c.edi != c.ebp) goto loc_0029E0D4;  // 0029E0CB jnz 0x0029E0D4
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0029E0CD mov edx, [eax*8+0x97A968]
loc_0029E0D4:
    if (R32(c.edx + 0x3C8u) != c.ebx) goto loc_0029E10A;  // 0029E0DA jnz 0x0029E10A
    c.edi = R32(c.esi + 0x4u);  // 0029E0DC mov edi, [esi+0x04]
    c.eax = c.ecx;  // 0029E0DF mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029E0E1 and eax, 0xFFF
    c.edx = 0u;  // 0029E0E6 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0029E104;  // 0029E0ED jnl 0x0029E104
    c.ebp = R32(c.eax * 8 + 0x97A96Cu);  // 0029E0EF mov ebp, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0029E0F6 shr ecx, 0x0C
    if (c.ecx != c.ebp) goto loc_0029E104;  // 0029E0FB jnz 0x0029E104
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0029E0FD mov edx, [eax*8+0x97A968]
loc_0029E104:
    W32(c.edx + 0x3C8u, c.edi);  // 0029E104 mov [edx+0x3C8], edi
loc_0029E10A:
    Push(c, c.ebx);  // 0029E10A push ebx
    c.ecx = c.esi;  // 0029E10B mov ecx, esi
    CallAt(c, 0x0029D7C0, 0x0029E112);  // 0029E10D call 0x0029D7C0
    c.edi = Pop(c);  // 0029E112 pop edi
    c.ebp = Pop(c);  // 0029E113 pop ebp
    c.eax = c.esi;  // 0029E114 mov eax, esi
    c.ebx = Pop(c);  // 0029E116 pop ebx
    return Ret(c);  // 0029E117 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029DF60) { decomp::exact::FxSoundComponent_Create(ctx); }

// the system in ecx
DECOMP_FUNC(00094AD0) {
    decomp::FxSystem_Destroy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in edi; the table, prefix and name on the stack (ret 0xc)
namespace decomp::exact {
// FX_CollectTriggers: an effect's trigger objects gathered into list (a count, then at most 16): the trigger named
// name looked up (0x2BF80, its result written into the name's own argument slot) in the two trigger tables of
// 0x95F638 (+0x2c, +0x34, the second only when it finds another), then, with a prefix, in the table table under the
// name formatted from both (0x837A2C, into the game's 32-byte frame buffer); each found one's object (0x23640,
// 0x837A34) added
static void FX_CollectTriggers(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0029E1C0 sub esp, 0x20
    c.edx = R32(0x95F5A8u);  // 0029E1C3 mov edx, [0x0095F5A8]
    Push(c, c.ebp);  // 0029E1C9 push ebp
    c.ebp = R32(c.esp + 0x30u);  // 0029E1CA mov ebp, [esp+0x30]
    Push(c, c.esi);  // 0029E1CE push esi
    Push(c, 0x0u);  // 0029E1CF push 0x00
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0029E1D1 mov byte ptr [esp+0x38], 0x00
    c.eax = R32(c.esp + 0x38u);  // 0029E1D6 mov eax, [esp+0x38]
    Push(c, c.eax);  // 0029E1DA push eax
    c.eax = R32(0x95F638u);  // 0029E1DB mov eax, [0x0095F638]
    Push(c, c.ebp);  // 0029E1E0 push ebp
    c.ecx = c.esp + 0x40u;  // 0029E1E1 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0029E1E5 push ecx
    Push(c, c.edx);  // 0029E1E6 push edx
    c.edx = R32(c.eax + 0x2Cu);  // 0029E1E7 mov edx, [eax+0x2C]
    CallAt(c, 0x0002BF80, 0x0029E1EF);  // 0029E1EA call 0x0002BF80
    c.esi = R32(c.esp + 0x34u);  // 0029E1EF mov esi, [esp+0x34]
    if (c.esi == 0) goto loc_0029E212;  // 0029E1F5 jz 0x0029E212
    Push(c, 0x837A34u);  // 0029E1F7 push 0x837A34
    CallAt(c, 0x00023640, 0x0029E201);  // 0029E1FC call 0x00023640
    if (c.eax == 0) goto loc_0029E212;  // 0029E203 jz 0x0029E212
    c.ecx = R32(c.edi);  // 0029E205 mov ecx, [edi]
    if (int32_t(c.ecx) >= int32_t(0x10u)) goto loc_0029E212;  // 0029E20A jnl 0x0029E212
    W32(c.edi + c.ecx * 4 + 0x4u, c.eax);  // 0029E20C mov [edi+ecx*4+0x04], eax
    W32(c.edi, R32(c.edi) + 1u);  // 0029E210 inc [edi]
loc_0029E212:
    c.eax = R32(0x95F5A8u);  // 0029E212 mov eax, [0x0095F5A8]
    Push(c, 0x0u);  // 0029E217 push 0x00
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0029E219 mov byte ptr [esp+0x38], 0x00
    c.ecx = R32(c.esp + 0x38u);  // 0029E21E mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0029E222 push ecx
    c.ecx = R32(0x95F638u);  // 0029E223 mov ecx, [0x0095F638]
    Push(c, c.ebp);  // 0029E229 push ebp
    c.edx = c.esp + 0x40u;  // 0029E22A lea edx, [esp+0x40]
    Push(c, c.edx);  // 0029E22E push edx
    c.edx = R32(c.ecx + 0x34u);  // 0029E22F mov edx, [ecx+0x34]
    Push(c, c.eax);  // 0029E232 push eax
    CallAt(c, 0x0002BF80, 0x0029E238);  // 0029E233 call 0x0002BF80
    c.eax = R32(c.esp + 0x34u);  // 0029E238 mov eax, [esp+0x34]
    if (c.eax == 0) goto loc_0029E261;  // 0029E23E jz 0x0029E261
    if (c.eax == c.esi) goto loc_0029E261;  // 0029E242 jz 0x0029E261
    Push(c, 0x837A34u);  // 0029E244 push 0x837A34
    c.esi = c.eax;  // 0029E249 mov esi, eax
    CallAt(c, 0x00023640, 0x0029E250);  // 0029E24B call 0x00023640
    if (c.eax == 0) goto loc_0029E261;  // 0029E252 jz 0x0029E261
    c.ecx = R32(c.edi);  // 0029E254 mov ecx, [edi]
    if (int32_t(c.ecx) >= int32_t(0x10u)) goto loc_0029E261;  // 0029E259 jnl 0x0029E261
    W32(c.edi + c.ecx * 4 + 0x4u, c.eax);  // 0029E25B mov [edi+ecx*4+0x04], eax
    W32(c.edi, R32(c.edi) + 1u);  // 0029E25F inc [edi]
loc_0029E261:
    c.eax = R32(c.esp + 0x30u);  // 0029E261 mov eax, [esp+0x30]
    if (c.eax == 0) goto loc_0029E2C1;  // 0029E267 jz 0x0029E2C1
    Push(c, c.ebp);  // 0029E269 push ebp
    Push(c, c.eax);  // 0029E26A push eax
    Push(c, 0x837A2Cu);  // 0029E26B push 0x837A2C
    c.esi = c.esp + 0x14u;  // 0029E270 lea esi, [esp+0x14]
    CallAt(c, 0x000244F0, 0x0029E279);  // 0029E274 call 0x000244F0
    c.ecx = R32(0x95F5A8u);  // 0029E279 mov ecx, [0x0095F5A8]
    c.esp = c.esp + 0xCu;  // 0029E27F add esp, 0x0C
    Push(c, 0x0u);  // 0029E282 push 0x00
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0029E284 mov byte ptr [esp+0x38], 0x00
    c.edx = R32(c.esp + 0x38u);  // 0029E289 mov edx, [esp+0x38]
    Push(c, c.edx);  // 0029E28D push edx
    c.edx = R32(c.esp + 0x34u);  // 0029E28E mov edx, [esp+0x34]
    Push(c, c.eax);  // 0029E292 push eax
    c.eax = c.esp + 0x40u;  // 0029E293 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0029E297 push eax
    Push(c, c.ecx);  // 0029E298 push ecx
    CallAt(c, 0x0002BF80, 0x0029E29E);  // 0029E299 call 0x0002BF80
    c.esi = R32(c.esp + 0x34u);  // 0029E29E mov esi, [esp+0x34]
    if (c.esi == 0) goto loc_0029E2C1;  // 0029E2A4 jz 0x0029E2C1
    Push(c, 0x837A34u);  // 0029E2A6 push 0x837A34
    CallAt(c, 0x00023640, 0x0029E2B0);  // 0029E2AB call 0x00023640
    if (c.eax == 0) goto loc_0029E2C1;  // 0029E2B2 jz 0x0029E2C1
    c.ecx = R32(c.edi);  // 0029E2B4 mov ecx, [edi]
    if (int32_t(c.ecx) >= int32_t(0x10u)) goto loc_0029E2C1;  // 0029E2B9 jnl 0x0029E2C1
    W32(c.edi + c.ecx * 4 + 0x4u, c.eax);  // 0029E2BB mov [edi+ecx*4+0x04], eax
    W32(c.edi, R32(c.edi) + 1u);  // 0029E2BF inc [edi]
loc_0029E2C1:
    c.esi = Pop(c);  // 0029E2C1 pop esi
    c.ebp = Pop(c);  // 0029E2C2 pop ebp
    c.esp = c.esp + 0x20u;  // 0029E2C3 add esp, 0x20
    return Ret(c, 0xC);  // 0029E2C6 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E1C0) { decomp::exact::FX_CollectTriggers(ctx); }

// the effect in ebx, the time on the stack (ret 4)
DECOMP_FUNC(0029B8F0) {
    decomp::FX_UpdateEffect(ctx.ebx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ret 0x10
DECOMP_FUNC(0029B680) {
    ctx.eax = decomp::FX_LimitSoundComponents(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                              int32_t(decomp::Arg(ctx, 3)));
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0023B420) {
    decomp::FX_FreeFinishedEffects();
    decomp::ReturnCdecl(ctx);
}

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

// FX_FreeEffectList (0023B7B0): each effect of a list released and the list freed
void FX_FreeEffectList(X86Context& c) {
    c.ecx = R32(0x95F6E4u);
    if (c.ecx == 0) goto loc_0023B7F3;
    c.eax = R32(c.ecx - 0x4u);
    Push(c, c.ebx);
    c.ebx = c.ecx - 0x4u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));
    c.esi = c.esi + c.ecx;
    c.eax = c.eax - 1u;
    if (int32_t(c.eax) < 0) goto loc_0023B7DE;
    Push(c, c.edi);
    c.edi = c.eax + 0x1u;
loc_0023B7D0:
    c.esi = c.esi - 0x1Cu;
    c.ecx = c.esi;
    CallAt(c, 0x00029560, 0x0023B7DA);
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_0023B7D0;
    c.edi = Pop(c);
loc_0023B7DE:
    Push(c, c.ebx);
    CallAt(c, 0x000428D0, 0x0023B7E4);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    W32(0x95F6E4u, 0x0u);
    c.ebx = Pop(c);
loc_0023B7F3:
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0023B7B0) { decomp::FX_FreeEffectList(ctx); }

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

// FX_SpawnQueuedEffect (002A5810): a queued effect spawned (in: ECX, EDI)
void FX_SpawnQueuedEffect(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(c.edi);
    c.eax = 0u;
    if (int32_t(c.edx) == 0) goto loc_002A5934;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = R32(c.ebx + 0x1F8u);
    c.ecx = c.edi + 0x4u;
    Push(c, c.ebp);
    c.ecx = c.ecx;
loc_002A5830:
    c.ebp = R32(c.ecx);
    if (R32(c.ebp + 0x4Cu) != c.esi) {
        c.eax = c.eax + 1u;
        c.ecx = c.ecx + 0x4u;
        if (c.eax < c.edx) goto loc_002A5830;
        c.ebp = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c, 0x4);
    }
    c.esi = R32(c.edi + c.eax * 4 + 0x4u);
    if (c.esi == 0) goto loc_002A5931;
    c.ecx = R32(c.ebx + 0x1F0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002A592D;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002A592D;
    c.ebp = R32(c.eax * 8 + 0x97A968u);
    if (c.ebp == 0) goto loc_002A592D;
    c.eax = R32(0x95F534u);
    c.eax = R32(c.eax + 0x4u);
    LoadSS(c, 2, R32(c.ebp + 0x148u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x148u);
    LoadSS(c, 1, R32(c.ebp + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x144u);
    LoadSS(c, 0, R32(c.ebp + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.esp + 0xCu, c.xmm[3].u[0]);
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.ebx);
    Push(c, c.edi);
    CallAt(c, 0x0029EEA0, 0x002A58F3);
    c.edx = R32(c.esp + 0xCu);
    Push(c, c.edx);
    c.ebx = c.eax;
    c.eax = R32(c.esp + 0x18u);
    Push(c, c.esi);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x002A4EC0, 0x002A5906);
    c.ecx = R32(c.esp + 0x14u);
    Push(c, c.esi);
    Push(c, c.ecx);
    Push(c, c.edi);
    c.ebx = c.ebx + c.eax;
    CallAt(c, 0x002A4BC0, 0x002A5914);
    c.edx = R32(c.esp + 0x14u);
    Push(c, c.esi);
    Push(c, c.edx);
    Push(c, c.edi);
    c.ebx = c.ebx + c.eax;
    CallAt(c, 0x002A3820, 0x002A5922);
    c.eax = c.eax + c.ebx;
    if (c.eax != 0) goto loc_002A592D;
    c.eax = c.ebp;
    CallAt(c, 0x0029B7F0, 0x002A592D);
loc_002A592D:
    W32(c.esi + 0x50u, R32(c.esi + 0x50u) & 0xFFFFFFFDu);
loc_002A5931:
    c.ebp = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_002A5934:
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// FXCmd_Alloc (002A5A40): an effect command allocated from its pool (in: ESI)
void FXCmd_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x910u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.ecx; ub = 0x40u;
    W32(c.esi + 0x8D20u, c.edi);
    if (int32_t(ua) < int32_t(ub)) goto loc_002A5AC9;
    c.eax = 0u;
    if (int32_t(c.ecx) <= int32_t(c.edi)) goto loc_002A5AC9;
    c.ecx = c.esi + 0xAD4u;
loc_002A5A65:
    if (R32(c.ecx) != c.edi) {
        c.edx = R32(c.esi + 0x910u);
        c.eax = c.eax + 1u;
        c.ecx = c.ecx + 0x210u;
        if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002A5A65;
        goto loc_002A5AC9;
    }
    c.ecx = R32(c.esi + 0x910u);
    if (int32_t(c.ecx) <= int32_t(0x1u)) goto loc_002A5AB8;
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_002A5AB8;
    c.ecx = c.ecx - 1u;
    c.edx = 0u;
    SetLow8(c.edx, (int32_t(c.ecx) <= int32_t(c.edi)) ? 1u : 0u);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x210u));
    c.edx = c.edx - 1u;
    c.ecx = c.ecx & c.edx;
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x210u));
    Push(c, c.ebx);
    c.ecx = c.ecx + c.esi * 1 + 0x920u;
    Push(c, c.ecx);
    c.ebx = c.eax + c.esi * 1 + 0x920u;
    CallAt(c, 0x00024520, 0x002A5AB7);
    c.ebx = Pop(c);
loc_002A5AB8:
    c.eax = R32(c.esi + 0x910u);
    if (c.eax == c.edi) goto loc_002A5AC9;
    c.eax = c.eax - 1u;
    W32(c.esi + 0x910u, c.eax);
loc_002A5AC9:
    if (int32_t(R32(c.esi + 0x910u)) >= int32_t(0x40u)) {
        c.eax = c.esi;
        CallAt(c, 0x002A5940, 0x002A5AD9);
    }
    c.edx = R32(c.esi + 0x910u);
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x210u));
    c.eax = c.edx + c.esi * 1 + 0x920u;
    W32(c.eax + 0x8u, c.edi);
    W32(c.eax + 0x4u, c.edi);
    W32(c.eax, c.edi);
    W32(c.eax + 0x14u, c.edi);
    W32(c.eax + 0x10u, c.edi);
    W32(c.eax + 0xCu, c.edi);
    W32(c.eax + 0x1F0u, c.edi);
    W32(c.eax + 0x1F8u, c.edi);
    c.edx = c.edx | 0xFFFFFFFFu;
    W32(c.eax + 0x204u, c.edx);
    W16(c.eax + 0x20Eu, uint16_t((c.edx & 0xFFFF)));
    W32(c.eax + 0x208u, c.edx);
    W16(c.eax + 0x20Cu, uint16_t((c.edi & 0xFFFF)));
    W32(c.eax + 0x200u, c.edi);
    c.eax = R32(c.esi + 0x910u);
    c.ecx = c.eax;
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x210u));
    c.eax = c.eax + 1u;
    W32(c.esi + 0x910u, c.eax);
    c.ecx = c.ecx + c.esi * 1 + 0x920u;
    W32(c.esi + 0x8D20u, c.ecx);
    c.eax = R32(c.ebp + 0x224u);
    W32(c.ecx + 0x1F0u, c.eax);
    c.eax = R32(c.esp + 0x10u);
    if (c.eax != c.edx) goto loc_002A5B75;
    c.eax = R32(c.ebp + 0x220u);
    if (c.eax != c.edx) goto loc_002A5B75;
    c.ecx = R32(0x95F638u);
    c.eax = R32(c.ecx + 0x34u);
loc_002A5B75:
    c.edx = R32(c.esi + 0x8D20u);
    W32(c.edx + 0x1F4u, c.eax);
    c.eax = R32(c.esi + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) & 0xFBu));
    c.eax = c.eax + 0x20Cu;
    c.eax = R32(c.esi + 0x8D20u);
    W32(c.eax + 0x1F8u, c.edi);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// FX_InitEffectPool (0023B800): the effect pool's free list built
static void FX_InitEffectPool(X86Context& c) {
    c.eax = R32(0x95F6E4u);  // 0023B800 mov eax, [0x0095F6E4]
    if (c.eax != 0) goto loc_0023B966;  // 0023B807 jnz 0x0023B966
    Push(c, c.esi);  // 0023B80D push esi
    Push(c, 0x1A44u);  // 0023B80E push 0x1A44
    CallAt(c, 0x00042C30, 0x0023B818);  // 0023B813 call 0x00042C30
    c.esp = c.esp + 0x4u;  // 0023B818 add esp, 0x04
    if (c.eax != 0) {  // 0023B81D jz 0x0023B83C
        Push(c, 0x29650u);  // 0023B81F push 0x29650
        Push(c, 0xF0u);  // 0023B824 push 0xF0
        c.esi = c.eax + 0x4u;  // 0023B829 lea esi, [eax+0x04]
        Push(c, 0x1Cu);  // 0023B82C push 0x1C
        Push(c, c.esi);  // 0023B82E push esi
        W32(c.eax, 0xF0u);  // 0023B82F mov dword ptr [eax], 0xF0
        CallAt(c, 0x00011240, 0x0023B83A);  // 0023B835 call 0x00011240
        goto loc_0023B83E;  // 0023B83A jmp 0x0023B83E
    }
    c.esi = 0u;  // 0023B83C xor esi, esi
loc_0023B83E:
    W32(0x95F6E4u, c.esi);  // 0023B83E mov [0x0095F6E4], esi
    W32(0x988810u, 0x0u);  // 0023B844 mov dword ptr [0x00988810], 0x00
    c.ecx = 0u;  // 0023B84E xor ecx, ecx
    c.eax = c.esi + 0x1Cu;  // 0023B850 lea eax, [esi+0x1C]
    goto loc_0023B860;  // 0023B853 jmp 0x0023B860
loc_0023B860:
    W16(c.eax - 0x1Au, uint16_t((c.ecx & 0xFFFF)));  // 0023B860 mov word ptr [eax-0x1A], cx
    W16(c.eax - 0x1Cu, uint16_t((c.ecx & 0xFFFF)));  // 0023B864 mov word ptr [eax-0x1C], cx
    c.edx = R32(0x988810u);  // 0023B868 mov edx, [0x00988810]
    if (int32_t(c.edx) < int32_t(0xF0u)) {  // 0023B874 jnl 0x0023B886
        c.esi = R32(c.eax - 0x1Cu);  // 0023B876 mov esi, [eax-0x1C]
        W32(c.edx * 4 + 0x988814u, c.esi);  // 0023B879 mov [edx*4+0x988814], esi
        W32(0x988810u, R32(0x988810u) + 1u);  // 0023B880 inc [0x00988810]
    }
    c.edx = c.ecx + 0x1u;  // 0023B886 lea edx, [ecx+0x01]
    W16(c.eax + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 0023B889 mov word ptr [eax+0x02], dx
    W16(c.eax, uint16_t((c.edx & 0xFFFF)));  // 0023B88D mov word ptr [eax], dx
    c.edx = R32(0x988810u);  // 0023B890 mov edx, [0x00988810]
    if (int32_t(c.edx) < int32_t(0xF0u)) {  // 0023B89C jnl 0x0023B8AD
        c.esi = R32(c.eax);  // 0023B89E mov esi, [eax]
        W32(c.edx * 4 + 0x988814u, c.esi);  // 0023B8A0 mov [edx*4+0x988814], esi
        W32(0x988810u, R32(0x988810u) + 1u);  // 0023B8A7 inc [0x00988810]
    }
    c.edx = c.ecx + 0x2u;  // 0023B8AD lea edx, [ecx+0x02]
    W16(c.eax + 0x1Eu, uint16_t((c.edx & 0xFFFF)));  // 0023B8B0 mov word ptr [eax+0x1E], dx
    W16(c.eax + 0x1Cu, uint16_t((c.edx & 0xFFFF)));  // 0023B8B4 mov word ptr [eax+0x1C], dx
    c.edx = R32(0x988810u);  // 0023B8B8 mov edx, [0x00988810]
    if (int32_t(c.edx) < int32_t(0xF0u)) {  // 0023B8C4 jnl 0x0023B8D6
        c.esi = R32(c.eax + 0x1Cu);  // 0023B8C6 mov esi, [eax+0x1C]
        W32(c.edx * 4 + 0x988814u, c.esi);  // 0023B8C9 mov [edx*4+0x988814], esi
        W32(0x988810u, R32(0x988810u) + 1u);  // 0023B8D0 inc [0x00988810]
    }
    c.edx = c.ecx + 0x3u;  // 0023B8D6 lea edx, [ecx+0x03]
    W16(c.eax + 0x3Au, uint16_t((c.edx & 0xFFFF)));  // 0023B8D9 mov word ptr [eax+0x3A], dx
    W16(c.eax + 0x38u, uint16_t((c.edx & 0xFFFF)));  // 0023B8DD mov word ptr [eax+0x38], dx
    c.edx = R32(0x988810u);  // 0023B8E1 mov edx, [0x00988810]
    if (int32_t(c.edx) < int32_t(0xF0u)) {  // 0023B8ED jnl 0x0023B8FF
        c.esi = R32(c.eax + 0x38u);  // 0023B8EF mov esi, [eax+0x38]
        W32(c.edx * 4 + 0x988814u, c.esi);  // 0023B8F2 mov [edx*4+0x988814], esi
        W32(0x988810u, R32(0x988810u) + 1u);  // 0023B8F9 inc [0x00988810]
    }
    c.edx = c.ecx + 0x4u;  // 0023B8FF lea edx, [ecx+0x04]
    W16(c.eax + 0x56u, uint16_t((c.edx & 0xFFFF)));  // 0023B902 mov word ptr [eax+0x56], dx
    W16(c.eax + 0x54u, uint16_t((c.edx & 0xFFFF)));  // 0023B906 mov word ptr [eax+0x54], dx
    c.edx = R32(0x988810u);  // 0023B90A mov edx, [0x00988810]
    if (int32_t(c.edx) < int32_t(0xF0u)) {  // 0023B916 jnl 0x0023B928
        c.esi = R32(c.eax + 0x54u);  // 0023B918 mov esi, [eax+0x54]
        W32(c.edx * 4 + 0x988814u, c.esi);  // 0023B91B mov [edx*4+0x988814], esi
        W32(0x988810u, R32(0x988810u) + 1u);  // 0023B922 inc [0x00988810]
    }
    c.edx = c.ecx + 0x5u;  // 0023B928 lea edx, [ecx+0x05]
    W16(c.eax + 0x72u, uint16_t((c.edx & 0xFFFF)));  // 0023B92B mov word ptr [eax+0x72], dx
    W16(c.eax + 0x70u, uint16_t((c.edx & 0xFFFF)));  // 0023B92F mov word ptr [eax+0x70], dx
    c.edx = R32(0x988810u);  // 0023B933 mov edx, [0x00988810]
    if (int32_t(c.edx) < int32_t(0xF0u)) {  // 0023B93F jnl 0x0023B951
        c.esi = R32(c.eax + 0x70u);  // 0023B941 mov esi, [eax+0x70]
        W32(c.edx * 4 + 0x988814u, c.esi);  // 0023B944 mov [edx*4+0x988814], esi
        W32(0x988810u, R32(0x988810u) + 1u);  // 0023B94B inc [0x00988810]
    }
    c.ecx = c.ecx + 0x6u;  // 0023B951 add ecx, 0x06
    c.eax = c.eax + 0xA8u;  // 0023B954 add eax, 0xA8
    if (int32_t(c.ecx) < int32_t(0xF0u)) goto loc_0023B860;  // 0023B95F jl 0x0023B860
    c.esi = Pop(c);  // 0023B965 pop esi
loc_0023B966:
    return Ret(c);  // 0023B966 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023B800) { decomp::exact::FX_InitEffectPool(ctx); }
DECOMP_FUNC(002A5810) { decomp::FX_SpawnQueuedEffect(ctx); }
DECOMP_FUNC(002A5A40) { decomp::FXCmd_Alloc(ctx); }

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
}  // namespace
}  // namespace
namespace decomp::exact {
// FX_SpawnBool (00234AF0): 0x9BD90 with the arguments and ecx and edx, its result as a bool in al
static void FX_SpawnBool(X86Context& c) {
    Push(c, c.eax);  // 00234AF0 push eax
    c.eax = R32(c.esp + 0xCu);  // 00234AF1 mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00234AF5 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00234AF6 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00234AFA push edx
    Push(c, c.eax);  // 00234AFB push eax
    Push(c, c.ecx);  // 00234AFC push ecx
    CallAt(c, 0x0009BD90, 0x00234B02);  // 00234AFD call 0x0009BD90
    c.esp = c.esp + 0x14u;  // 00234B02 add esp, 0x14
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00234B07 setnz al
    return Ret(c);  // 00234B0A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00234AF0) { decomp::exact::FX_SpawnBool(ctx); }
DECOMP_FUNC(00234B20) { decomp::FX_GetStats(ctx); }
namespace decomp::exact {
// Effect_Call241200 (00243760): 0x241200 with eax
static void Effect_Call241200(X86Context& c) {
    Push(c, c.eax);  // 00243760 push eax
    CallAt(c, 0x00241200, 0x00243766);  // 00243761 call 0x00241200
    c.esp = c.esp + 0x4u;  // 00243766 add esp, 0x04
    return Ret(c);  // 00243769 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00243760) { decomp::exact::Effect_Call241200(ctx); }
DECOMP_FUNC(00247B30) { decomp::FX_FadeByDistance(ctx); }

// ---- from lahf_large.cpp ----
// Larger free functions with ucomiss/fucomip + lahf + test ah + jp compares: the script mover's trajectory setup,
// the effects system's view, the renderer's scene start, an effects draw, the subtitles, the anim parameter
// defaults and a script box test (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's. x87 arithmetic is the game's own, at its precision (x87_prec), one operation a line.
namespace decomp {
namespace {
using namespace regs;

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

// FxSystem_SetView: the effects system's view: the 4x4 view matrix (first argument) transposed with packed SSE and kept, with values worked out from it, in the effects globals (0x909950 on), the second argument at 0x909984; then FxBuffers_Flip (0x9D2F0)
void FxSystem_SetView(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000941B0 push ebp
    c.ebp = c.esp;  // 000941B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000941B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC8u;  // 000941B6 sub esp, 0xC8
    Push(c, c.esi);  // 000941BC push esi
    Push(c, c.edi);  // 000941BD push edi
    c.eax = R32(c.ebp + 0x8u);  // 000941BE mov eax, [ebp+0x08]
    LoadSS(c, 4, R32(c.ebp + 0xCu));  // 000941C1 movss xmm4, dword ptr [ebp+0x0C]
    W32(0x909984u, c.xmm[4].u[0]);  // 000941C6 movss [0x00909984], xmm4
    c.ecx = c.eax;  // 000941CE mov ecx, eax
    c.edx = R32(c.ecx);  // 000941D0 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000941D2 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000941D6 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000941D9 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000941DD mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000941E0 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000941E3 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 000941E7 mov [esp+0x2C], ecx
    c.edx = c.eax + 0x10u;  // 000941EB lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000941EE mov ecx, [edx]
    W32(c.esp + 0x50u, c.ecx);  // 000941F0 mov [esp+0x50], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000941F4 mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000941F7 movaps xmm2, [esp+0x20]
    W32(c.esp + 0x54u, c.ecx);  // 000941FC mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00094200 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00094203 mov edx, [edx+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 00094206 mov [esp+0x58], ecx
    c.ecx = c.eax + 0x20u;  // 0009420A lea ecx, [eax+0x20]
    W32(c.esp + 0x5Cu, c.edx);  // 0009420D mov [esp+0x5C], edx
    c.edx = R32(c.ecx);  // 00094211 mov edx, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 00094213 movaps xmm5, [esp+0x50]
    W32(c.esp + 0x30u, c.edx);  // 00094218 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009421C mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0009421F mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00094223 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00094226 mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x30u;  // 00094229 add eax, 0x30
    W32(c.esp + 0x38u, c.edx);  // 0009422C mov [esp+0x38], edx
    c.edx = R32(c.eax);  // 00094230 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00094232 mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00094236 mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00094239 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 0009423E mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 00094242 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00094245 mov eax, [eax+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 00094248 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 0009424C mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 00094250 mov [esp+0x4C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 00094254 movaps xmm6, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 00094259 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 0009425C shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[3];  // 00094260 movaps xmm1, xmm3
    { X86Xmm a = c.xmm[1], b = c.xmm[6]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[1]; }  // 00094263 shufps xmm1, xmm6, 0x44
    c.xmm[7] = c.xmm[0];  // 00094267 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[1]; c.xmm[7].u[0] = a.u[0]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[2]; }  // 0009426A shufps xmm7, xmm1, 0x88
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 0009426E movaps [esp+0x30], xmm7
    c.ecx = R32(c.esp + 0x30u);  // 00094273 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00094277 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 0009427B mov eax, [esp+0x38]
    W32(c.esp + 0x60u, c.ecx);  // 0009427F mov [esp+0x60], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00094283 mov ecx, [esp+0x3C]
    W32(c.esp + 0x64u, c.edx);  // 00094287 mov [esp+0x64], edx
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[3]; }  // 0009428B shufps xmm0, xmm1, 0xDD
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009428F movaps [esp+0x40], xmm0
    c.edx = R32(c.esp + 0x40u);  // 00094294 mov edx, [esp+0x40]
    W32(c.esp + 0x68u, c.eax);  // 00094298 mov [esp+0x68], eax
    c.eax = R32(c.esp + 0x44u);  // 0009429C mov eax, [esp+0x44]
    W32(c.esp + 0x6Cu, c.ecx);  // 000942A0 mov [esp+0x6C], ecx
    c.ecx = R32(c.esp + 0x48u);  // 000942A4 mov ecx, [esp+0x48]
    W32(c.esp + 0x70u, c.edx);  // 000942A8 mov [esp+0x70], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000942AC mov edx, [esp+0x4C]
    { X86Xmm a = c.xmm[3], b = c.xmm[6]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000942B0 shufps xmm3, xmm6, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000942B4 shufps xmm2, xmm5, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[2]; }  // 000942B8 shufps xmm2, xmm3, 0x88
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000942BC movaps [esp+0x20], xmm2
    W32(c.esp + 0x74u, c.eax);  // 000942C1 mov [esp+0x74], eax
    c.eax = R32(c.esp + 0x20u);  // 000942C5 mov eax, [esp+0x20]
    W32(c.esp + 0x78u, c.ecx);  // 000942C9 mov [esp+0x78], ecx
    c.ecx = R32(c.esp + 0x24u);  // 000942CD mov ecx, [esp+0x24]
    W32(c.esp + 0x7Cu, c.edx);  // 000942D1 mov [esp+0x7C], edx
    c.edx = R32(c.esp + 0x28u);  // 000942D5 mov edx, [esp+0x28]
    W32(c.esp + 0x80u, c.eax);  // 000942D9 mov [esp+0x80], eax
    c.eax = R32(c.esp + 0x2Cu);  // 000942E0 mov eax, [esp+0x2C]
    W32(c.esp + 0x84u, c.ecx);  // 000942E4 mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 000942EB mov [esp+0x88], edx
    c.xmm[5] = X86Xmm{};  // 000942F2 xorps xmm5, xmm5
    W32(c.esp + 0x8Cu, c.eax);  // 000942F5 mov [esp+0x8C], eax
    c.ecx = 0xCu;  // 000942FC mov ecx, 0x0C
    c.esi = c.esp + 0x60u;  // 00094301 lea esi, [esp+0x60]
    c.edi = c.esp + 0x90u;  // 00094305 lea edi, [esp+0x90]
    x86_rep_movs(c, kernel::g_base, 4);  // 0009430C rep movsd
    c.eax = R32(c.esp + 0xA8u);  // 0009430E mov eax, [esp+0xA8]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00094315 movaps xmm1, [esp+0x90]
    c.ecx = R32(c.esp + 0xA0u);  // 0009431D mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 00094324 mov edx, [esp+0xA4]
    c.xmm[0].u[0] = c.xmm[4].u[0];  // 0009432B movss xmm0, xmm4
    W32(0x909968u, c.eax);  // 0009432F mov [0x00909968], eax
    c.eax = R32(c.esp + 0xB4u);  // 00094334 mov eax, [esp+0xB4]
    LoadSS(c, 7, R32(0x909968u));  // 0009433B movss xmm7, dword ptr [0x00909968]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00094343 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00094347 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(0x909970u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009434A movaps [0x00909970], xmm1
    LoadSS(c, 6, R32(0x909978u));  // 00094351 movss xmm6, dword ptr [0x00909978]
    W32(0x909960u, c.ecx);  // 00094359 mov [0x00909960], ecx
    c.ecx = R32(c.esp + 0xACu);  // 0009435F mov ecx, [esp+0xAC]
    W32(0x909964u, c.edx);  // 00094366 mov [0x00909964], edx
    c.edx = R32(c.esp + 0xB0u);  // 0009436C mov edx, [esp+0xB0]
    fa = c.xmm[6].f[0]; fb = c.xmm[5].f[0];
    W32(0x909954u, c.eax);  // 00094376 mov [0x00909954], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0009437B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x90996Cu, c.ecx);  // 0009437F mov [0x0090996C], ecx
    c.ecx = R32(c.esp + 0xB8u);  // 00094385 mov ecx, [esp+0xB8]
    W32(0x909950u, c.edx);  // 0009438C mov [0x00909950], edx
    c.edx = R32(c.esp + 0xBCu);  // 00094392 mov edx, [esp+0xBC]
    W32(0x909958u, c.ecx);  // 00094399 mov [0x00909958], ecx
    W32(0x90995Cu, c.edx);  // 0009439F mov [0x0090995C], edx
    if (!EvenParity(ua & ub)) {  // 000943A5 jp 0x000943B4
        SetHigh8(c.eax, LahfOf(c.xmm[7].f[0], c.xmm[5].f[0]));  // 000943AA lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00094600;  // 000943AE jnp 0x00094600
    }
    x87_push(c, double(F(0x909968u)));  // 000943B4 fld [0x00909968]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000943BA fabs
    FstpF(c, c.esp + 0x18u);  // 000943BC fstp [esp+0x18]
    x87_push(c, double(F(0x909978u)));  // 000943C0 fld [0x00909978]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000943C6 fabs
    FstpF(c, c.esp + 0x14u);  // 000943C8 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x18u)));  // 000943CC fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000943D0 fadd [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 000943D4 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000943DA fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000943DC fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 000943DE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000945F5;  // 000943E2 jnp 0x000945F5
    x87_push(c, double(F(0x909968u)));  // 000943E8 fld [0x00909968]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000943EE movss xmm0, dword ptr [esp+0x14]
    { uint32_t ea = (uint32_t)(0x909968u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000943F4 fmul [0x00909968]
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 000943FA movss xmm4, dword ptr [esp+0x18]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    x87_push(c, double(F(0x909978u)));  // 00094403 fld [0x00909978]
    { uint32_t ea = (uint32_t)(0x909978u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00094409 fmul [0x00909978]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0009440F faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00094411 fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 00094413 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x1Cu);  // 00094419 fstp [esp+0x1C]
    if (fa > fb) {  // 0009441D jbe 0x0009450C
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x1Cu);  // 00094423 mulss xmm4, [esp+0x1C]
        LoadSS(c, 0, R32(0x83EB24u));  // 00094429 movss xmm0, dword ptr [0x0083EB24]
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 00094434 movss [esp+0x14], xmm4
        if (fa > fb) {  // 0009443A jbe 0x0009448D
            c.xmm[3] = c.xmm[4];  // 0009443C movaps xmm3, xmm4
            c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 0009443F mulss xmm3, xmm4
            c.xmm[0] = c.xmm[3];  // 00094443 movaps xmm0, xmm3
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00094446 mulss xmm0, xmm4
            c.xmm[2] = c.xmm[0];  // 0009444A movaps xmm2, xmm0
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE9Cu);  // 0009444D mulss xmm0, [0x0083EE9C]
            c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 00094455 mulss xmm2, xmm3
            c.xmm[1] = c.xmm[2];  // 00094459 movaps xmm1, xmm2
            c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 0009445C mulss xmm2, [0x0083EE98]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00094464 mulss xmm1, xmm3
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE94u);  // 00094468 mulss xmm1, [0x0083EE94]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00094470 addss xmm1, xmm2
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00094474 addss xmm1, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 00094478 movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 00094480 addss xmm1, xmm4
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00094484 subss xmm0, xmm1
            goto loc_000945D8;  // 00094488 jmp 0x000945D8
        }
        x87_push(c, double(F(0x83EB20u)));  // 0009448D fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00094493 fsub [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00094497 fmul [0x0083EB24]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0009449D fabs
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0009449F fsqrt
        FstpF(c, c.esp + 0x14u);  // 000944A1 fstp [esp+0x14]
        LoadSS(c, 3, R32(c.esp + 0x14u));  // 000944A5 movss xmm3, dword ptr [esp+0x14]
        c.xmm[4] = c.xmm[3];  // 000944AB movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 000944AE mulss xmm4, xmm3
        c.xmm[0] = c.xmm[4];  // 000944B2 movaps xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000944B5 mulss xmm0, xmm3
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 000944B9 mulss xmm3, [0x0083EBA8]
        c.xmm[2] = c.xmm[0];  // 000944C1 movaps xmm2, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE90u);  // 000944C4 mulss xmm0, [0x0083EE90]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000944CC mulss xmm2, xmm4
        c.xmm[1] = c.xmm[2];  // 000944D0 movaps xmm1, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 000944D3 mulss xmm2, [0x0083ED2C]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 000944DB mulss xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE8Cu);  // 000944DF mulss xmm1, [0x0083EE8C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000944E7 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000944EB subss xmm1, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 000944EF movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 000944F7 subss xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EE88u);  // 000944FB addss xmm1, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00094503 subss xmm0, xmm1
        goto loc_000945D8;  // 00094507 jmp 0x000945D8
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 0009450C mulss xmm0, [esp+0x1C]
    c.xmm[4] = c.xmm[0];  // 00094512 movaps xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00094515 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 00094520 movss [esp+0x14], xmm4
    if (fa > fb) {  // 00094526 jbe 0x0009456A
        c.xmm[3] = c.xmm[4];  // 00094528 movaps xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 0009452B mulss xmm3, xmm4
        c.xmm[1] = c.xmm[3];  // 0009452F movaps xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 00094532 mulss xmm1, xmm4
        c.xmm[2] = c.xmm[1];  // 00094536 movaps xmm2, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE9Cu);  // 00094539 mulss xmm1, [0x0083EE9C]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 00094541 mulss xmm2, xmm3
        c.xmm[0] = c.xmm[2];  // 00094545 movaps xmm0, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 00094548 mulss xmm2, [0x0083EE98]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00094550 mulss xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE94u);  // 00094554 mulss xmm0, [0x0083EE94]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0009455C addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00094560 addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00094564 addss xmm0, xmm4
        goto loc_000945D8;  // 00094568 jmp 0x000945D8
    }
    x87_push(c, double(F(0x83EB20u)));  // 0009456A fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00094570 fsub [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00094574 fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0009457A fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0009457C fsqrt
    FstpF(c, c.esp + 0x14u);  // 0009457E fstp [esp+0x14]
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 00094582 movss xmm3, dword ptr [esp+0x14]
    c.xmm[4] = c.xmm[3];  // 00094588 movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0009458B mulss xmm4, xmm3
    c.xmm[1] = c.xmm[4];  // 0009458F movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00094592 mulss xmm1, xmm3
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 00094596 mulss xmm3, [0x0083EBA8]
    c.xmm[2] = c.xmm[1];  // 0009459E movaps xmm2, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE90u);  // 000945A1 mulss xmm1, [0x0083EE90]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000945A9 mulss xmm2, xmm4
    c.xmm[0] = c.xmm[2];  // 000945AD movaps xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 000945B0 mulss xmm2, [0x0083ED2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000945B8 mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE8Cu);  // 000945BC mulss xmm0, [0x0083EE8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000945C4 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000945C8 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000945CC subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EE88u);  // 000945D0 addss xmm0, [0x0083EE88]
loc_000945D8:
    if (c.xmm[5].f[0] > c.xmm[7].f[0]) {  // 000945DB jbe 0x000945EC
        LoadSS(c, 1, R32(0x7C4C60u));  // 000945DD movss xmm1, dword ptr [0x007C4C60]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000945E5 subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 000945E9 movaps xmm0, xmm1
    }
    if (!(c.xmm[5].f[0] > c.xmm[6].f[0])) goto loc_000945F8;  // 000945EF jbe 0x000945F8
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[0].f[0];  // 000945F1 subss xmm5, xmm0
loc_000945F5:
    c.xmm[0] = c.xmm[5];  // 000945F5 movaps xmm0, xmm5
loc_000945F8:
    W32(0x909980u, c.xmm[0].u[0]);  // 000945F8 movss [0x00909980], xmm0
loc_00094600:
    CallAt(c, 0x0009D2F0, 0x00094605);  // 00094600 call 0x0009D2F0
    c.edi = Pop(c);  // 00094605 pop edi
    c.esi = Pop(c);  // 00094606 pop esi
    c.esp = c.ebp;  // 00094607 mov esp, ebp
    c.ebp = Pop(c);  // 00094609 pop ebp
    return Ret(c);  // 0009460A ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000941B0) { FxSystem_SetView(ctx); }

// ---- from lahf_small.cpp ----
// Small free functions with ucomiss/lahf/test ah/jp compares: anim angle helpers, a particle action, script
// builtins and a UI panel scale (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// apsActionAngleFromVelocity_Apply: a particle range's angle (byte offset +0x92 in each particle) set from its velocity (+0x97), projected on the two axes at 0x909960/0x909970 (through 0xa4d30 first when flag 2 of +0xae), through atan2 (0xa4ac0) scaled and offset by the values at 0x909980/0x909984; zero velocities are left; flag 0x20 of +0x84 hands the range to 0xa4460 (ret 0x18)
void apsActionAngleFromVelocity_Apply(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A4640 push ebp
    c.ebp = c.esp;  // 000A4641 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A4643 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000A4646 sub esp, 0x54
    c.eax = R32(c.ebp + 0x10u);  // 000A4649 mov eax, [ebp+0x10]
    ua = uint32_t(R8(c.eax + 0x84u)); ub = 0x20u;
    Push(c, c.ebx);  // 000A4653 push ebx
    Push(c, c.esi);  // 000A4654 push esi
    Push(c, c.edi);  // 000A4655 push edi
    if ((ua & ub) != 0) {  // 000A4656 jz 0x000A467A
        c.ecx = R32(c.ebp + 0x1Cu);  // 000A4658 mov ecx, [ebp+0x1C]
        c.edx = R32(c.ebp + 0x14u);  // 000A465B mov edx, [ebp+0x14]
        Push(c, c.ecx);  // 000A465E push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 000A465F mov ecx, [ebp+0x08]
        Push(c, c.edx);  // 000A4662 push edx
        Push(c, c.eax);  // 000A4663 push eax
        c.eax = R32(c.ebp + 0xCu);  // 000A4664 mov eax, [ebp+0x0C]
        Push(c, c.eax);  // 000A4667 push eax
        Push(c, c.ecx);  // 000A4668 push ecx
        CallAt(c, 0x000A4460, 0x000A466E);  // 000A4669 call 0x000A4460
        c.esp = c.esp + 0x14u;  // 000A466E add esp, 0x14
        c.edi = Pop(c);  // 000A4671 pop edi
        c.esi = Pop(c);  // 000A4672 pop esi
        c.ebx = Pop(c);  // 000A4673 pop ebx
        c.esp = c.ebp;  // 000A4674 mov esp, ebp
        c.ebp = Pop(c);  // 000A4676 pop ebp
        return Ret(c, 0x18);  // 000A4677 ret 0x18
    }
    ua = uint32_t(R8(c.eax + 0xAEu)); ub = 0x2u;
    c.edx = R32(c.eax + 0x88u);  // 000A4681 mov edx, [eax+0x88]
    LoadSS(c, 0, R32(0x909980u));  // 000A4687 movss xmm0, dword ptr [0x00909980]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ED0Cu);  // 000A468F subss xmm0, [0x0083ED0C]
    c.edi = uint32_t(R8(c.eax + 0x97u));  // 000A4697 movzx edi, byte ptr [eax+0x97]
    c.ecx = uint32_t(R8(c.eax + 0x92u));  // 000A469E movzx ecx, byte ptr [eax+0x92]
    W32(c.esp + 0x18u, c.edx);  // 000A46A5 mov [esp+0x18], edx
    c.edx = R32(c.ebp + 0x8u);  // 000A46A9 mov edx, [ebp+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A46AC movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x909984u));  // 000A46B2 movss xmm0, dword ptr [0x00909984]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A46BA movss [esp+0x14], xmm0
    c.ebx = c.edx;  // 000A46C0 mov ebx, edx
    if ((ua & ub) == 0) goto loc_000A47BE;  // 000A46C2 jz 0x000A47BE
    if (c.edx == R32(c.ebp + 0xCu)) goto loc_000A4869;  // 000A46CB jz 0x000A4869
    c.eax = c.eax + 0x10u;  // 000A46D1 add eax, 0x10
    W32(c.esp + 0x1Cu, c.eax);  // 000A46D4 mov [esp+0x1C], eax
    c.esi = c.ecx + c.edx * 1;  // 000A46D8 lea esi, [ecx+edx*1]
    c.edi = c.edi - c.ecx;  // 000A46DB sub edi, ecx
    c.ecx = c.ecx;  // 000A46DD lea ecx, [ecx]
loc_000A46E0:
    c.ecx = R32(c.esp + 0x1Cu);  // 000A46E0 mov ecx, [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.edi + c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A46E4 movups xmm0, [edi+esi*1]
    c.eax = c.esp + 0x20u;  // 000A46E8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 000A46EC push eax
    Push(c, c.ecx);  // 000A46ED push ecx
    c.edx = c.esp + 0x58u;  // 000A46EE lea edx, [esp+0x58]
    Push(c, c.edx);  // 000A46F2 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A46F3 movaps [esp+0x2C], xmm0
    CallAt(c, 0x000A4D30, 0x000A46FD);  // 000A46F8 call 0x000A4D30
    c.ecx = R32(c.eax);  // 000A46FD mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A46FF mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 000A4702 mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A4706 mov ecx, [eax+0x08]
    W32(c.esp + 0x30u, c.edx);  // 000A4709 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0xCu);  // 000A470D mov edx, [eax+0x0C]
    W32(c.esp + 0x34u, c.ecx);  // 000A4710 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 000A4714 mov [esp+0x38], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A4718 movaps xmm1, [esp+0x2C]
    c.xmm[0] = c.xmm[1];  // 000A471D movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x909960u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A4720 mulps xmm0, [0x00909960]
    { uint32_t ea = (uint32_t)(0x909970u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A4727 mulps xmm1, [0x00909970]
    c.xmm[2] = c.xmm[0];  // 000A472E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A4731 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A4735 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A4738 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A473C addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A4740 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4744 movaps [esp+0x4C], xmm0
    c.xmm[0] = c.xmm[1];  // 000A4749 movaps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A474C movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A474F shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A4753 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A4757 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A475B addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 000A475F movss xmm1, dword ptr [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 000A4765 add esp, 0x0C
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4768 movaps [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 000A476D xorps xmm0, xmm0
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A4770 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_000A4788;  // jp (test ah, 0x44)
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 000A4779 movss xmm1, dword ptr [esp+0x30]
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A477F ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_000A47A4;  // jnp (test ah, 0x44)
loc_000A4788:
    c.eax = R32(c.esp + 0x30u);  // 000A4788 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x40u);  // 000A478C mov ecx, [esp+0x40]
    Push(c, c.eax);  // 000A4790 push eax
    Push(c, c.ecx);  // 000A4791 push ecx
    CallAt(c, 0x000A4AC0, 0x000A4797);  // 000A4792 call 0x000A4AC0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A4797 fadd [esp+0x18]
    c.esp = c.esp + 0x8u;  // 000A479B add esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A479E fmul [esp+0x14]
    FstpF(c, c.esi);  // 000A47A2 fstp [esi]
loc_000A47A4:
    c.eax = R32(c.esp + 0x18u);  // 000A47A4 mov eax, [esp+0x18]
    c.ebx = c.ebx + c.eax;  // 000A47A8 add ebx, eax
    c.esi = c.esi + c.eax;  // 000A47AA add esi, eax
    if (c.ebx != R32(c.ebp + 0xCu)) goto loc_000A46E0;  // 000A47AF jnz 0x000A46E0
    c.edi = Pop(c);  // 000A47B5 pop edi
    c.esi = Pop(c);  // 000A47B6 pop esi
    c.ebx = Pop(c);  // 000A47B7 pop ebx
    c.esp = c.ebp;  // 000A47B8 mov esp, ebp
    c.ebp = Pop(c);  // 000A47BA pop ebp
    return Ret(c, 0x18);  // 000A47BB ret 0x18
loc_000A47BE:
    if (c.edx == R32(c.ebp + 0xCu)) goto loc_000A4869;  // 000A47C1 jz 0x000A4869
    c.esi = c.ecx + c.edx * 1;  // 000A47C7 lea esi, [ecx+edx*1]
    c.edi = c.edi - c.ecx;  // 000A47CA sub edi, ecx
    c.esp = c.esp;  // 000A47CC lea esp, [esp]
loc_000A47D0:
    { uint32_t ea = (uint32_t)(c.esi + c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A47D0 movups xmm1, [esi+edi*1]
    c.xmm[0] = c.xmm[1];  // 000A47D4 movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x909960u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A47D7 mulps xmm0, [0x00909960]
    { uint32_t ea = (uint32_t)(0x909970u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A47DE mulps xmm1, [0x00909970]
    c.xmm[2] = c.xmm[0];  // 000A47E5 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A47E8 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A47EC movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A47EF shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A47F3 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A47F7 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A47FB movaps [esp+0x30], xmm0
    c.xmm[0] = c.xmm[1];  // 000A4800 movaps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A4803 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A4806 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A480A shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A480E addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A4812 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 000A4816 movss xmm1, dword ptr [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A481C movaps [esp+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 000A4821 xorps xmm0, xmm0
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A4824 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_000A483C;  // jp (test ah, 0x44)
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 000A482D movss xmm1, dword ptr [esp+0x40]
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A4833 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_000A4858;  // jnp (test ah, 0x44)
loc_000A483C:
    c.edx = R32(c.esp + 0x40u);  // 000A483C mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x30u);  // 000A4840 mov eax, [esp+0x30]
    Push(c, c.edx);  // 000A4844 push edx
    Push(c, c.eax);  // 000A4845 push eax
    CallAt(c, 0x000A4AC0, 0x000A484B);  // 000A4846 call 0x000A4AC0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A484B fadd [esp+0x18]
    c.esp = c.esp + 0x8u;  // 000A484F add esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A4852 fmul [esp+0x14]
    FstpF(c, c.esi);  // 000A4856 fstp [esi]
loc_000A4858:
    c.eax = R32(c.esp + 0x18u);  // 000A4858 mov eax, [esp+0x18]
    c.ebx = c.ebx + c.eax;  // 000A485C add ebx, eax
    c.esi = c.esi + c.eax;  // 000A485E add esi, eax
    if (c.ebx != R32(c.ebp + 0xCu)) goto loc_000A47D0;  // 000A4863 jnz 0x000A47D0
loc_000A4869:
    c.edi = Pop(c);  // 000A4869 pop edi
    c.esi = Pop(c);  // 000A486A pop esi
    c.ebx = Pop(c);  // 000A486B pop ebx
    c.esp = c.ebp;  // 000A486C mov esp, ebp
    c.ebp = Pop(c);  // 000A486E pop ebp
    return Ret(c, 0x18);  // 000A486F ret 0x18
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000A4640) { apsActionAngleFromVelocity_Apply(ctx); }

// ---- from mixed_small6.cpp ----
// Small free functions of the engine (ngl matrices and lights, particle actions, bounds), game script builtins, hud
// components and the CRT qsort (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// apsActionOrientedMove_Apply: the 'OMov' particle action: position += velocity * delta; the rotation quaternion (+0x91) advanced by the angular velocity (+0x9a, rotated by it through 0x9f6c0) times delta / 2 and renormalised (ret 0x18)
void apsActionOrientedMove_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A18F0 push ebp
    c.ebp = c.esp;  // 000A18F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A18F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000A18F6 sub esp, 0x54
    c.ecx = R32(c.ebp + 0x10u);  // 000A18F9 mov ecx, [ebp+0x10]
    c.eax = uint32_t(R8(c.ecx + 0x97u));  // 000A18FC movzx eax, byte ptr [ecx+0x97]
    c.edx = R32(c.ebp + 0xCu);  // 000A1903 mov edx, [ebp+0x0C]
    Push(c, c.ebx);  // 000A1906 push ebx
    c.ebx = R32(c.ecx + 0x88u);  // 000A1907 mov ebx, [ecx+0x88]
    Push(c, c.esi);  // 000A190D push esi
    c.esi = uint32_t(R8(c.ecx + 0x91u));  // 000A190E movzx esi, byte ptr [ecx+0x91]
    c.ecx = uint32_t(R8(c.ecx + 0x9Au));  // 000A1915 movzx ecx, byte ptr [ecx+0x9A]
    Push(c, c.edi);  // 000A191C push edi
    c.edi = R32(c.ebp + 0x8u);  // 000A191D mov edi, [ebp+0x08]
    c.eax = c.eax + c.edi;  // 000A1920 add eax, edi
    c.ecx = c.ecx + c.edi;  // 000A1922 add ecx, edi
    c.esi = c.esi + c.edi;  // 000A1924 add esi, edi
    ua = c.edi; ub = c.edx;
    W32(c.esp + 0x10u, c.eax);  // 000A1928 mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.ecx);  // 000A192C mov [esp+0x14], ecx
    if (ua == ub) goto loc_000A1B4E;  // 000A1930 jz 0x000A1B4E
    LoadSS(c, 0, R32(c.ebp + 0x1Cu));  // 000A1936 movss xmm0, dword ptr [ebp+0x1C]
    c.xmm[1].u[0] = c.xmm[0].u[0];  // 000A193B movss xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 000A193F mulss xmm0, [0x0083EB24]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A1947 shufps xmm1, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A194B movaps [esp+0x50], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000A1950 movss [esp+0x28], xmm0
    goto loc_000A1965;  // 000A1956 jmp 0x000A1965
loc_000A1958:
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A1958 movaps xmm1, [esp+0x50]
    c.ecx = R32(c.esp + 0x14u);  // 000A195D mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 000A1961 mov eax, [esp+0x10]
loc_000A1965:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A1965 movups xmm0, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A1968 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A196B movups xmm1, [edi]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000A196E addps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 000A1971 movss xmm0, dword ptr [esp+0x3C]
    c.eax = c.esp + 0x30u;  // 000A1977 lea eax, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A197B movups [eax], xmm1
    c.eax = R32(c.esp + 0x30u);  // 000A197E mov eax, [esp+0x30]
    c.edx = c.edi;  // 000A1982 mov edx, edi
    W32(c.edx, c.eax);  // 000A1984 mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 000A1986 mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.eax);  // 000A198A mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x38u);  // 000A198D mov eax, [esp+0x38]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000A1991 movss [esp+0x3C], xmm0
    W32(c.edx + 0x8u, c.eax);  // 000A1997 mov [edx+0x08], eax
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A199A movups xmm0, [ecx]
    c.ecx = c.esp + 0x40u;  // 000A199D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 000A19A1 push ecx
    c.ecx = c.esi;  // 000A19A2 mov ecx, esi
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A19A4 movaps [esp+0x44], xmm0
    CallAt(c, 0x0009F6C0, 0x000A19AE);  // 000A19A9 call 0x0009F6C0
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 000A19AE movss xmm4, dword ptr [esp+0x44]
    LoadSS(c, 5, R32(c.esp + 0x40u));  // 000A19B4 movss xmm5, dword ptr [esp+0x40]
    c.xmm[7] = X86Xmm{};  // 000A19BA xorps xmm7, xmm7
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 000A19BD movss xmm0, dword ptr [esi+0x08]
    LoadSS(c, 1, R32(c.esi + 0xCu));  // 000A19C2 movss xmm1, dword ptr [esi+0x0C]
    LoadSS(c, 6, R32(c.esp + 0x48u));  // 000A19C7 movss xmm6, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esi + 0x8u));  // 000A19CD movss xmm2, dword ptr [esi+0x08]
    LoadSS(c, 3, R32(c.esi + 0x8u));  // 000A19D2 movss xmm3, dword ptr [esi+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 000A19D7 mulss xmm1, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000A19DB mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A19DF addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi));  // 000A19E3 movss xmm1, dword ptr [esi]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[7].f[0];  // 000A19E7 mulss xmm1, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A19EB addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 000A19EF movss xmm1, dword ptr [esi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 000A19F4 mulss xmm2, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[6].f[0];  // 000A19F8 mulss xmm1, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A19FC subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 000A1A00 movss xmm1, dword ptr [esi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[7].f[0];  // 000A1A05 mulss xmm1, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000A1A09 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi));  // 000A1A0D movss xmm2, dword ptr [esi]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[6].f[0];  // 000A1A11 mulss xmm2, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000A1A15 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0xCu));  // 000A1A19 movss xmm2, dword ptr [esi+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A1A1E mulss xmm2, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[7].f[0];  // 000A1A22 mulss xmm3, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000A1A26 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 000A1A2A movss xmm2, dword ptr [esi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 000A1A2F mulss xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 000A1A33 addss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi));  // 000A1A37 movss xmm3, dword ptr [esi]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 000A1A3B mulss xmm3, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 000A1A3F subss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi + 0xCu));  // 000A1A43 movss xmm3, dword ptr [esi+0x0C]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[6].f[0];  // 000A1A48 mulss xmm3, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 000A1A4C addss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi + 0xCu));  // 000A1A50 movss xmm3, dword ptr [esi+0x0C]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[7].f[0];  // 000A1A55 mulss xmm3, xmm7
    LoadSS(c, 7, R32(c.esi));  // 000A1A59 movss xmm7, dword ptr [esi]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 000A1A5D mulss xmm7, xmm5
    LoadSS(c, 5, R32(c.esi + 0x4u));  // 000A1A61 movss xmm5, dword ptr [esi+0x04]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 000A1A66 mulss xmm5, xmm4
    LoadSS(c, 4, R32(c.esi + 0x8u));  // 000A1A6A movss xmm4, dword ptr [esi+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 000A1A6F subss xmm3, xmm7
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[6].f[0];  // 000A1A73 mulss xmm4, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 000A1A77 subss xmm3, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 000A1A7B subss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 000A1A7F movss xmm4, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000A1A85 mulss xmm0, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 000A1A89 mulss xmm1, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A1A8D mulss xmm2, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 000A1A91 mulss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi));  // 000A1A95 movss xmm4, dword ptr [esi]
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 000A1A99 addss xmm4, xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 000A1A9D movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A1AA2 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 000A1AA6 movss xmm1, dword ptr [esi+0x08]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 000A1AAB movss [esp+0x18], xmm4
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000A1AB1 movss [esp+0x20], xmm0
    x87_push(c, double(F(c.esp + 0x18u)));  // 000A1AB7 fld [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000A1ABB addss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A1ABF fmul [esp+0x18]
    LoadSS(c, 2, R32(c.esi + 0xCu));  // 000A1AC3 movss xmm2, dword ptr [esi+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 000A1AC8 addss xmm2, xmm3
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000A1ACC movss [esp+0x1C], xmm2
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 000A1AD2 fld [esp+0x1C]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 000A1AD6 movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A1ADC fmul [esp+0x1C]
    c.eax = R32(c.esp + 0x10u);  // 000A1AE0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 000A1AE4 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 000A1AE8 add eax, ebx
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000A1AEA faddp st1, st0
    W32(c.esp + 0x10u, c.eax);  // 000A1AEC mov [esp+0x10], eax
    x87_push(c, double(F(c.esp + 0x20u)));  // 000A1AF0 fld [esp+0x20]
    c.eax = R32(c.ebp + 0xCu);  // 000A1AF4 mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A1AF7 fmul [esp+0x20]
    c.edi = c.edi + c.ebx;  // 000A1AFB add edi, ebx
    c.ecx = c.ecx + c.ebx;  // 000A1AFD add ecx, ebx
    W32(c.esp + 0x14u, c.ecx);  // 000A1AFF mov [esp+0x14], ecx
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000A1B03 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x24u)));  // 000A1B05 fld [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A1B09 fmul [esp+0x24]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000A1B0D faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A1B0F fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 000A1B11 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x2Cu);  // 000A1B17 fstp [esp+0x2C]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 000A1B1B movss xmm3, dword ptr [esp+0x2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 000A1B21 mulss xmm4, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000A1B25 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000A1B29 mulss xmm1, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000A1B2D mulss xmm2, xmm3
    W32(c.esi, c.xmm[4].u[0]);  // 000A1B31 movss [esi], xmm4
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 000A1B35 movss [esi+0x04], xmm0
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 000A1B3A movss [esi+0x08], xmm1
    W32(c.esi + 0xCu, c.xmm[2].u[0]);  // 000A1B3F movss [esi+0x0C], xmm2
    c.esi = c.esi + c.ebx;  // 000A1B44 add esi, ebx
    if (c.edi != c.eax) goto loc_000A1958;  // 000A1B48 jnz 0x000A1958
loc_000A1B4E:
    c.edi = Pop(c);  // 000A1B4E pop edi
    c.esi = Pop(c);  // 000A1B4F pop esi
    c.ebx = Pop(c);  // 000A1B50 pop ebx
    c.esp = c.ebp;  // 000A1B51 mov esp, ebp
    c.ebp = Pop(c);  // 000A1B53 pop ebp
    return Ret(c, 0x18);  // 000A1B54 ret 0x18
}

// FxEmitter_AdvanceParticles: a particle range advanced: each particle's age (+0x95) plus the pass time (0x909ed0) and the bounds accumulator (0x909ee0 min, 0x909ef0 max) grown by its extent (flag 2 of +0x84: size +0x8d times sqrt 2; flag 4: sizes +0x8e/+0x93; else 1); the next range returned empty (ret 8)
void FxEmitter_AdvanceParticles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00097580 push ebp
    c.ebp = c.esp;  // 00097581 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00097583 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 00097586 sub esp, 0x14
    c.eax = R32(c.ecx + 0xBCu);  // 00097589 mov eax, [ecx+0xBC]
    ua = c.eax;
    Push(c, c.ebx);  // 00097591 push ebx
    Push(c, c.esi);  // 00097592 push esi
    Push(c, c.edi);  // 00097593 push edi
    if (ua == 0) goto loc_000977F9;  // 00097594 jz 0x000977F9
    c.edx = uint32_t(R8(c.ecx + 0x95u));  // 0009759A movzx edx, byte ptr [ecx+0x95]
    c.eax = R32(0x909EC8u);  // 000975A1 mov eax, [0x00909EC8]
    c.ebx = R32(c.ecx + 0x84u);  // 000975A6 mov ebx, [ecx+0x84]
    c.edi = R32(0x909ECCu);  // 000975AC mov edi, [0x00909ECC]
    c.esi = R32(c.ecx + 0x88u);  // 000975B2 mov esi, [ecx+0x88]
    c.edx = c.edx + c.eax;  // 000975B8 add edx, eax
    if (((c.ebx & 0xFF) & 0x2u) == 0) goto loc_0009768C;  // 000975BD jz 0x0009768C
    c.ecx = uint32_t(R8(c.ecx + 0x8Du));  // 000975C3 movzx ecx, byte ptr [ecx+0x8D]
    c.ecx = c.ecx + c.eax;  // 000975CA add ecx, eax
    if (c.eax == c.edi) goto loc_000977E3;  // 000975CE jz 0x000977E3
    LoadSS(c, 4, R32(0x83F1F0u));  // 000975D4 movss xmm4, dword ptr [0x0083F1F0]
    c.esp = c.esp;  // 000975DC lea esp, [esp]
loc_000975E0:
    LoadSS(c, 0, R32(c.edx));  // 000975E0 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x909ED0u);  // 000975E4 addss xmm0, [0x00909ED0]
    W32(c.edx, c.xmm[0].u[0]);  // 000975EC movss [edx], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 000975F0 movss xmm0, dword ptr [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000975F4 movups xmm1, [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000975F7 mulss xmm0, xmm4
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000975FB movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000975FF shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 00097603 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00097606 shufps xmm2, xmm0, 0x00
    c.xmm[3] = c.xmm[2];  // 0009760A movaps xmm3, xmm2
    { uint32_t ea = (uint32_t)(0x909EF0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0009760D movaps xmm2, [0x00909EF0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 00097614 addps xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x909EE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097617 movaps xmm1, [0x00909EE0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 0009761E maxps xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00097621 movaps [esp+0x10], xmm2
    c.ebx = R32(c.esp + 0x10u);  // 00097626 mov ebx, [esp+0x10]
    W32(0x909EF0u, c.ebx);  // 0009762A mov [0x00909EF0], ebx
    c.ebx = R32(c.esp + 0x14u);  // 00097630 mov ebx, [esp+0x14]
    W32(0x909EF4u, c.ebx);  // 00097634 mov [0x00909EF4], ebx
    c.ebx = R32(c.esp + 0x18u);  // 0009763A mov ebx, [esp+0x18]
    W32(0x909EF8u, c.ebx);  // 0009763E mov [0x00909EF8], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00097644 mov ebx, [esp+0x1C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 00097648 minps xmm1, xmm3
    { uint32_t ea = (uint32_t)(0x909EE0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009764B movaps [0x00909EE0], xmm1
    W32(0x909EFCu, c.ebx);  // 00097652 mov [0x00909EFC], ebx
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00097658 movups xmm3, [eax]
    c.xmm[5] = c.xmm[0];  // 0009765B movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0009765E shufps xmm5, xmm0, 0x00
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 00097662 subps xmm3, xmm5
    c.eax = c.eax + c.esi;  // 00097665 add eax, esi
    c.ecx = c.ecx + c.esi;  // 00097667 add ecx, esi
    c.edx = c.edx + c.esi;  // 00097669 add edx, esi
    ua = c.eax; ub = c.edi;
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 0009766D minps xmm1, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 00097670 maxps xmm2, xmm3
    { uint32_t ea = (uint32_t)(0x909EE0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097673 movaps [0x00909EE0], xmm1
    { uint32_t ea = (uint32_t)(0x909EF0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0009767A movaps [0x00909EF0], xmm2
    if (ua != ub) goto loc_000975E0;  // 00097681 jnz 0x000975E0
    goto loc_000977E3;  // 00097687 jmp 0x000977E3
loc_0009768C:
    if (((c.ebx & 0xFF) & 0x4u) == 0) goto loc_00097764;  // 0009768F jz 0x00097764
    c.ebx = uint32_t(R8(c.ecx + 0x8Eu));  // 00097695 movzx ebx, byte ptr [ecx+0x8E]
    c.ecx = uint32_t(R8(c.ecx + 0x93u));  // 0009769C movzx ecx, byte ptr [ecx+0x93]
    c.ebx = c.ebx + c.eax;  // 000976A3 add ebx, eax
    c.ecx = c.ecx + c.eax;  // 000976A5 add ecx, eax
    if (c.eax == c.edi) goto loc_000977E3;  // 000976A9 jz 0x000977E3
    LoadSS(c, 4, R32(0x83EB24u));  // 000976AF movss xmm4, dword ptr [0x0083EB24]
    goto loc_000976C0;  // 000976B7 jmp 0x000976C0
loc_000976C0:
    LoadSS(c, 0, R32(c.edx));  // 000976C0 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x909ED0u);  // 000976C4 addss xmm0, [0x00909ED0]
    W32(c.edx, c.xmm[0].u[0]);  // 000976CC movss [edx], xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000976D0 movups xmm0, [eax]
    c.xmm[1] = c.xmm[0];  // 000976D3 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[0]; }  // 000976D6 shufps xmm1, xmm0, 0x10
    c.xmm[2] = c.xmm[1];  // 000976DA movaps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000976DD movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[0]; }  // 000976E0 shufps xmm1, xmm0, 0x10
    c.xmm[3] = c.xmm[1];  // 000976E4 movaps xmm3, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 000976E7 movss xmm1, dword ptr [ecx]
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000976EB shufps xmm2, xmm0, 0xA8
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000976EF shufps xmm3, xmm0, 0xA8
    LoadSS(c, 0, R32(c.ebx));  // 000976F3 movss xmm0, dword ptr [ebx]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 000976FA jbe 0x00097709
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 000976FC mulss xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00097700 addss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 00097704 movaps xmm0, xmm1
        goto loc_00097711;  // 00097707 jmp 0x00097711
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00097709 mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0009770D addss xmm0, xmm1
loc_00097711:
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 00097711 movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00097715 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 00097719 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0009771C shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 00097720 subps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00097723 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00097726 shufps xmm1, xmm0, 0x00
    c.xmm[0] = c.xmm[1];  // 0009772A movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x909EE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009772D movaps xmm1, [0x00909EE0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 00097734 minps xmm1, xmm2
    { uint32_t ea = (uint32_t)(0x909EE0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097737 movaps [0x00909EE0], xmm1
    { uint32_t ea = (uint32_t)(0x909EF0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009773E movaps xmm1, [0x00909EF0]
    c.eax = c.eax + c.esi;  // 00097745 add eax, esi
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00097747 addps xmm0, xmm3
    c.ebx = c.ebx + c.esi;  // 0009774A add ebx, esi
    c.ecx = c.ecx + c.esi;  // 0009774C add ecx, esi
    c.edx = c.edx + c.esi;  // 0009774E add edx, esi
    ua = c.eax; ub = c.edi;
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 00097752 maxps xmm1, xmm0
    { uint32_t ea = (uint32_t)(0x909EF0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097755 movaps [0x00909EF0], xmm1
    if (ua != ub) goto loc_000976C0;  // 0009775C jnz 0x000976C0
    goto loc_000977E3;  // 00097762 jmp 0x000977E3
loc_00097764:
    if (c.eax == c.edi) goto loc_000977E3;  // 00097766 jz 0x000977E3
    LoadSS(c, 3, R32(0x83EB20u));  // 00097768 movss xmm3, dword ptr [0x0083EB20]
    { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 00097770 shufps xmm3, xmm3, 0x00
    c.xmm[4] = c.xmm[3];  // 00097774 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00097777 shufps xmm4, xmm3, 0x00
    goto loc_00097780;  // 0009777B jmp 0x00097780
loc_00097780:
    LoadSS(c, 0, R32(c.edx));  // 00097780 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x909ED0u);  // 00097784 addss xmm0, [0x00909ED0]
    W32(c.edx, c.xmm[0].u[0]);  // 0009778C movss [edx], xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00097790 movups xmm0, [eax]
    c.xmm[1] = c.xmm[0];  // 00097793 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[0]; }  // 00097796 shufps xmm1, xmm0, 0x10
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0009779A shufps xmm1, xmm0, 0xA8
    c.xmm[2] = c.xmm[0];  // 0009779E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[0]; }  // 000977A1 shufps xmm2, xmm0, 0x10
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000977A5 shufps xmm2, xmm0, 0xA8
    c.xmm[0] = c.xmm[3];  // 000977A9 movaps xmm0, xmm3
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000977AC shufps xmm0, xmm3, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000977B0 subps xmm1, xmm0
    c.xmm[0] = c.xmm[4];  // 000977B3 movaps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000977B6 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x909EE0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000977B9 movaps xmm2, [0x00909EE0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 000977C0 minps xmm2, xmm1
    { uint32_t ea = (uint32_t)(0x909EF0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000977C3 movaps xmm1, [0x00909EF0]
    c.eax = c.eax + c.esi;  // 000977CA add eax, esi
    c.edx = c.edx + c.esi;  // 000977CC add edx, esi
    ua = c.eax; ub = c.edi;
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 000977D0 maxps xmm1, xmm0
    { uint32_t ea = (uint32_t)(0x909EE0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000977D3 movaps [0x00909EE0], xmm2
    { uint32_t ea = (uint32_t)(0x909EF0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000977DA movaps [0x00909EF0], xmm1
    if (ua != ub) goto loc_00097780;  // 000977E1 jnz 0x00097780
loc_000977E3:
    c.ecx = R32(c.ebp + 0xCu);  // 000977E3 mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x8u);  // 000977E6 mov edx, [ebp+0x08]
    c.eax = 0u;  // 000977E9 xor eax, eax
    W32(c.ecx, c.eax);  // 000977EB mov [ecx], eax
    W32(c.edx, c.eax);  // 000977ED mov [edx], eax
    W32(0x909ECCu, c.eax);  // 000977EF mov [0x00909ECC], eax
    W32(0x909EC8u, c.eax);  // 000977F4 mov [0x00909EC8], eax
loc_000977F9:
    c.edi = Pop(c);  // 000977F9 pop edi
    c.esi = Pop(c);  // 000977FA pop esi
    c.ebx = Pop(c);  // 000977FB pop ebx
    c.esp = c.ebp;  // 000977FC mov esp, ebp
    c.ebp = Pop(c);  // 000977FE pop ebp
    return Ret(c, 0x8);  // 000977FF ret 0x08
}

// FxMatrix_Multiply: out = a * b for 4x4 row matrices with an affine last column (rows 0-2 rotated by b, row 3 moved by b's row 3), packed SSE, all four lanes
void FxMatrix_Multiply(X86Context& c) {
    Push(c, c.ebp);  // 00095FD0 push ebp
    c.ebp = c.esp;  // 00095FD1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00095FD3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x94u;  // 00095FD6 sub esp, 0x94
    Push(c, c.ebx);  // 00095FDC push ebx
    Push(c, c.esi);  // 00095FDD push esi
    Push(c, c.edi);  // 00095FDE push edi
    c.eax = R32(c.ebp + 0xCu);  // 00095FDF mov eax, [ebp+0x0C]
    c.ecx = c.eax;  // 00095FE2 mov ecx, eax
    c.edx = R32(c.ecx);  // 00095FE4 mov edx, [ecx]
    W32(c.esp + 0x60u, c.edx);  // 00095FE6 mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x4u);  // 00095FEA mov edx, [ecx+0x04]
    W32(c.esp + 0x64u, c.edx);  // 00095FED mov [esp+0x64], edx
    c.edx = R32(c.ecx + 0x8u);  // 00095FF1 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00095FF4 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x6Cu, c.ecx);  // 00095FF7 mov [esp+0x6C], ecx
    W32(c.esp + 0x68u, c.edx);  // 00095FFB mov [esp+0x68], edx
    c.edx = c.eax + 0x10u;  // 00095FFF lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00096002 mov ecx, [edx]
    W32(c.esp + 0x50u, c.ecx);  // 00096004 mov [esp+0x50], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00096008 mov ecx, [edx+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0009600B mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009600F mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00096012 mov edx, [edx+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 00096015 mov [esp+0x58], ecx
    c.eax = c.eax + 0x20u;  // 00096019 add eax, 0x20
    c.ecx = R32(c.eax);  // 0009601C mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0009601E mov [esp+0x30], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00096022 mov [esp+0x5C], edx
    c.edx = R32(c.eax + 0x4u);  // 00096026 mov edx, [eax+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00096029 mov ecx, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 0009602C mov [esp+0x38], ecx
    W32(c.esp + 0x34u, c.edx);  // 00096030 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 00096034 mov edx, [eax+0x0C]
    c.ebx = R32(c.ebp + 0x10u);  // 00096037 mov ebx, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009603A movaps xmm0, [esp+0x60]
    W32(c.esp + 0x3Cu, c.edx);  // 0009603F mov [esp+0x3C], edx
    c.eax = c.ebx;  // 00096043 mov eax, ebx
    c.ecx = R32(c.eax);  // 00096045 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00096047 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009604A mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009604E mov ecx, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 00096051 mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.edx);  // 00096055 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 00096059 mov edx, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0009605C mov [esp+0x1C], edx
    c.eax = c.ebx + 0x10u;  // 00096060 lea eax, [ebx+0x10]
    c.ecx = c.eax;  // 00096063 mov ecx, eax
    c.edx = R32(c.ecx);  // 00096065 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 00096067 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009606B mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0009606E mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 00096072 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096075 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00096078 mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.edx);  // 0009607C mov [esp+0x28], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00096080 movaps xmm3, [esp+0x20]
    c.edx = c.ebx + 0x20u;  // 00096085 lea edx, [ebx+0x20]
    c.ecx = c.edx;  // 00096088 mov ecx, edx
    c.esi = R32(c.ecx);  // 0009608A mov esi, [ecx]
    W32(c.esp + 0x40u, c.esi);  // 0009608C mov [esp+0x40], esi
    c.esi = R32(c.ecx + 0x4u);  // 00096090 mov esi, [ecx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 00096093 mov [esp+0x44], esi
    c.esi = R32(c.ecx + 0x8u);  // 00096097 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009609A mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0009609D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000960A0 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x4Cu, c.ecx);  // 000960A4 mov [esp+0x4C], ecx
    W32(c.esp + 0x48u, c.esi);  // 000960A8 mov [esp+0x48], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000960AC movaps xmm2, [esp+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000960B1 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000960B4 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000960B7 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000960BB mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000960BE movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000960C1 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000960C5 movaps xmm0, [esp+0x10]
    c.ecx = c.ebx;  // 000960CA mov ecx, ebx
    c.esi = R32(c.ecx);  // 000960CC mov esi, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000960CE mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000960D1 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000960D4 addps xmm0, xmm2
    W32(c.esp + 0x40u, c.esi);  // 000960D7 mov [esp+0x40], esi
    c.esi = R32(c.ecx + 0x4u);  // 000960DB mov esi, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000960DE movaps [esp+0x60], xmm0
    W32(c.esp + 0x44u, c.esi);  // 000960E3 mov [esp+0x44], esi
    c.esi = R32(c.ecx + 0x8u);  // 000960E7 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000960EA mov ecx, [ecx+0x0C]
    W32(c.esp + 0x4Cu, c.ecx);  // 000960ED mov [esp+0x4C], ecx
    W32(c.esp + 0x48u, c.esi);  // 000960F1 mov [esp+0x48], esi
    c.ecx = c.eax;  // 000960F5 mov ecx, eax
    c.esi = R32(c.ecx);  // 000960F7 mov esi, [ecx]
    W32(c.esp + 0x20u, c.esi);  // 000960F9 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 000960FD mov esi, [ecx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 00096100 mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 00096104 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096107 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 0009610A mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.esi);  // 0009610E mov [esp+0x28], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00096112 movaps xmm3, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00096117 movaps xmm0, [esp+0x50]
    c.ecx = c.edx;  // 0009611C mov ecx, edx
    c.esi = R32(c.ecx);  // 0009611E mov esi, [ecx]
    W32(c.esp + 0x10u, c.esi);  // 00096120 mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 00096124 mov esi, [ecx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00096127 mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 0009612B mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009612E mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 00096131 mov [esp+0x1C], ecx
    W32(c.esp + 0x18u, c.esi);  // 00096135 mov [esp+0x18], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00096139 movaps xmm2, [esp+0x10]
    c.ecx = c.ebx;  // 0009613E mov ecx, ebx
    c.esi = R32(c.ecx);  // 00096140 mov esi, [ecx]
    W32(c.esp + 0x20u, c.esi);  // 00096142 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 00096146 mov esi, [ecx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 00096149 mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 0009614D mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096150 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00096153 mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.esi);  // 00096157 mov [esp+0x28], esi
    c.ecx = c.eax;  // 0009615B mov ecx, eax
    c.esi = R32(c.ecx);  // 0009615D mov esi, [ecx]
    W32(c.esp + 0x10u, c.esi);  // 0009615F mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 00096163 mov esi, [ecx+0x04]
    c.xmm[1] = c.xmm[0];  // 00096166 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00096169 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0009616D mulps xmm2, xmm1
    W32(c.esp + 0x14u, c.esi);  // 00096170 mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 00096174 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096177 mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0009617A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0009617D shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00096181 mulps xmm3, xmm1
    W32(c.esp + 0x1Cu, c.ecx);  // 00096184 mov [esp+0x1C], ecx
    c.xmm[1] = c.xmm[0];  // 00096188 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0009618B shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009618F movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00096194 mulps xmm0, xmm1
    W32(c.esp + 0x18u, c.esi);  // 00096197 mov [esp+0x18], esi
    c.ecx = c.edx;  // 0009619B mov ecx, edx
    c.esi = R32(c.ecx);  // 0009619D mov esi, [ecx]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0009619F addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000961A2 movaps xmm3, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000961A7 addps xmm0, xmm2
    W32(c.esp + 0x50u, c.esi);  // 000961AA mov [esp+0x50], esi
    c.esi = R32(c.ecx + 0x4u);  // 000961AE mov esi, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000961B1 movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000961B6 movaps xmm0, [esp+0x30]
    W32(c.esp + 0x54u, c.esi);  // 000961BB mov [esp+0x54], esi
    c.esi = R32(c.ecx + 0x8u);  // 000961BF mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000961C2 mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 000961C5 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000961C8 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x58u, c.esi);  // 000961CC mov [esp+0x58], esi
    W32(c.esp + 0x5Cu, c.ecx);  // 000961D0 mov [esp+0x5C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000961D4 movaps xmm2, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000961D9 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000961DC movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000961DF shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000961E3 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000961E6 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000961E9 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000961ED movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000961F2 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000961F5 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000961F8 addps xmm0, xmm2
    c.ecx = R32(c.esp + 0x60u);  // 000961FB mov ecx, [esp+0x60]
    W32(c.esp + 0x70u, c.ecx);  // 000961FF mov [esp+0x70], ecx
    c.ecx = R32(c.esp + 0x64u);  // 00096203 mov ecx, [esp+0x64]
    W32(c.esp + 0x74u, c.ecx);  // 00096207 mov [esp+0x74], ecx
    c.ecx = R32(c.esp + 0x68u);  // 0009620B mov ecx, [esp+0x68]
    W32(c.esp + 0x78u, c.ecx);  // 0009620F mov [esp+0x78], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00096213 mov ecx, [esp+0x6C]
    W32(c.esp + 0x7Cu, c.ecx);  // 00096217 mov [esp+0x7C], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0009621B mov ecx, [esp+0x40]
    W32(c.esp + 0x80u, c.ecx);  // 0009621F mov [esp+0x80], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00096226 mov ecx, [esp+0x44]
    W32(c.esp + 0x84u, c.ecx);  // 0009622A mov [esp+0x84], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00096231 mov ecx, [esp+0x48]
    W32(c.esp + 0x88u, c.ecx);  // 00096235 mov [esp+0x88], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0009623C mov ecx, [esp+0x4C]
    c.edi = R32(c.ebp + 0x8u);  // 00096240 mov edi, [ebp+0x08]
    W32(c.esp + 0x8Cu, c.ecx);  // 00096243 mov [esp+0x8C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009624A movaps [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 0009624F mov ecx, [esp+0x30]
    W32(c.esp + 0x90u, c.ecx);  // 00096253 mov [esp+0x90], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0009625A mov ecx, [esp+0x34]
    W32(c.esp + 0x94u, c.ecx);  // 0009625E mov [esp+0x94], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00096265 mov ecx, [esp+0x38]
    W32(c.esp + 0x98u, c.ecx);  // 00096269 mov [esp+0x98], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00096270 mov ecx, [esp+0x3C]
    W32(c.esp + 0x9Cu, c.ecx);  // 00096274 mov [esp+0x9C], ecx
    c.ecx = 0xCu;  // 0009627B mov ecx, 0x0C
    c.esi = c.esp + 0x70u;  // 00096280 lea esi, [esp+0x70]
    x86_rep_movs(c, kernel::g_base, 4);  // 00096284 rep movsd
    c.ecx = c.ebx;  // 00096286 mov ecx, ebx
    c.esi = R32(c.ecx);  // 00096288 mov esi, [ecx]
    W32(c.esp + 0x10u, c.esi);  // 0009628A mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 0009628E mov esi, [ecx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00096291 mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 00096295 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096298 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 0009629B mov [esp+0x1C], ecx
    c.ecx = R32(c.eax);  // 0009629F mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 000962A1 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000962A5 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 000962A8 mov [esp+0x54], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000962AC mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000962AF mov eax, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 000962B2 mov [esp+0x58], ecx
    c.ecx = R32(c.edx);  // 000962B6 mov ecx, [edx]
    W32(c.esp + 0x5Cu, c.eax);  // 000962B8 mov [esp+0x5C], eax
    c.eax = R32(c.edx + 0x4u);  // 000962BC mov eax, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000962BF movaps xmm3, [esp+0x50]
    W32(c.esp + 0x30u, c.ecx);  // 000962C4 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000962C8 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000962CB mov edx, [edx+0x0C]
    c.ebx = c.ebx + 0x30u;  // 000962CE add ebx, 0x30
    W32(c.esp + 0x34u, c.eax);  // 000962D1 mov [esp+0x34], eax
    c.eax = R32(c.ebx);  // 000962D5 mov eax, [ebx]
    W32(c.esp + 0x38u, c.ecx);  // 000962D7 mov [esp+0x38], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 000962DB mov ecx, [ebx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 000962DE mov [esp+0x24], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 000962E2 mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000962E5 movaps xmm0, [ecx+0x30]
    c.xmm[1] = c.xmm[0];  // 000962E9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000962EC shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x3Cu, c.edx);  // 000962F0 mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000962F4 movaps xmm2, [esp+0x30]
    c.edx = R32(c.ebx + 0x8u);  // 000962F9 mov edx, [ebx+0x08]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000962FC mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000962FF movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00096302 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00096306 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00096309 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0009630C shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x20u, c.eax);  // 00096310 mov [esp+0x20], eax
    c.eax = R32(c.ebx + 0xCu);  // 00096314 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 00096317 mov [esp+0x18], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009631B movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00096320 mulps xmm0, xmm1
    W32(c.esp + 0x28u, c.edx);  // 00096323 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 00096327 mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009632B movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00096330 addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00096333 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00096336 addps xmm1, xmm2
    c.edx = R32(c.ebp + 0x8u);  // 00096339 mov edx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009633C movaps [esp+0x30], xmm1
    c.eax = R32(c.esp + 0x30u);  // 00096341 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00096345 mov ecx, [esp+0x34]
    c.edx = c.edx + 0x30u;  // 00096349 add edx, 0x30
    W32(c.edx, c.eax);  // 0009634C mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 0009634E mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 00096352 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00096355 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 00096359 pop edi
    W32(c.edx + 0x8u, c.eax);  // 0009635A mov [edx+0x08], eax
    c.esi = Pop(c);  // 0009635D pop esi
    W32(c.edx + 0xCu, c.ecx);  // 0009635E mov [edx+0x0C], ecx
    c.ebx = Pop(c);  // 00096361 pop ebx
    c.esp = c.ebp;  // 00096362 mov esp, ebp
    c.ebp = Pop(c);  // 00096364 pop ebp
    return Ret(c);  // 00096365 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00095FD0) { FxMatrix_Multiply(ctx); }
DECOMP_FUNC(00097580) { FxEmitter_AdvanceParticles(ctx); }
DECOMP_FUNC(000A18F0) { apsActionOrientedMove_Apply(ctx); }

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

// Pack_RelocateIntoSlot (002966A0): the pack (esi): table (+0x18) relocated and stored in slot (second argument) of
// the first (ret 8) (in: ESI)
void Pack_RelocateIntoSlot(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x18u, c.ecx);
    CallAt(c, 0x00055B00, 0x002966AE);
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);
    return Ret(c, 0x8);
}

// Object837624_InitEax (00296930): the object (eax) given the vtable 0x837624 and a cleared +4 (in: EAX)
void Object837624_InitEax(X86Context& c) {
    W32(c.eax, 0x837624u);
    W32(c.eax + 0x4u, 0x0u);
    return Ret(c);
}

// FxComponent_Destruct (00296960): the component (esi) given the vtable 0x8375E0, its effect system stopped when it
// has one (+0x2C, its +4), then the base vtable 0x837624 and +4 cleared (in: ESI)
void FxComponent_Destruct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x2Cu);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.eax; ub = c.edi;
    W32(c.esi, 0x8375E0u);
    if (ua != ub) {
        c.ecx = R32(c.eax + 0x4u);
        if (c.ecx != c.edi) {
            CallAt(c, 0x00094800, 0x0029697C);
            W32(c.esi + 0x4u, c.edi);
            W32(c.esi, 0x837624u);
            c.edi = Pop(c);
            return Ret(c);
        }
        W32(c.esi + 0x2Cu, c.edi);
    }
    W32(c.esi + 0x4u, c.edi);
    W32(c.esi, 0x837624u);
    c.edi = Pop(c);
    return Ret(c);
}

// PostIncrement (00296A10): the counter at edx raised and its old value stored at eax (in: EDX, EAX)
void PostIncrement(X86Context& c) {
    c.ecx = R32(c.edx);
    Push(c, c.esi);
    c.esi = c.ecx + 0x1u;
    W32(c.edx, c.esi);
    W32(c.eax, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// FxComponent_Init (002987D0): the component (eax) given vtable 0x837624, edx at +8, the two arguments at +0xC and
// +0x10, xmm0 at +0x20, the rest zero (ret 8) (in: EAX, EDX, XMM0)
void FxComponent_Init(X86Context& c) {
    c.ecx = 0u;
    W32(c.eax, 0x837624u);
    W32(c.eax + 0xCu, c.ecx);
    W16(c.eax + 0x2Au, uint16_t((c.ecx & 0xFFFF)));
    W32(c.eax + 0x8u, c.edx);
    c.edx = R32(c.esp + 0x4u);
    W32(c.eax + 0xCu, c.edx);
    c.edx = R32(c.esp + 0x8u);
    W32(c.eax + 0x20u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x10u, c.edx);
    W32(c.eax + 0x14u, c.ecx);
    W32(c.eax + 0x24u, c.xmm[0].u[0]);
    W16(c.eax + 0x28u, uint16_t((c.ecx & 0xFFFF)));
    W32(c.eax + 0x4u, c.ecx);
    W16(c.eax + 0x2Au, uint16_t((c.ecx & 0xFFFF)));
    return Ret(c, 0x8);
}

// FX_Call296B00 (00298DB0): 0x296B00 with the effects manager (0x95F5B4), ecx and the argument
void FX_Call296B00(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.edx = R32(0x95F5B4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00296B00, 0x00298DC2);
    return Ret(c);
}

// FX_Call296B80 (00298DD0): 0x296B80 with the effects manager, edx, ecx and the argument
void FX_Call296B80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    c.eax = R32(0x95F5B4u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00296B80, 0x00298DE2);
    return Ret(c);
}

// Vec2DistanceSquared2 (0029A590): the 2D squared distance of eax and ecx in xmm0 (a second copy) (in: EAX, ECX)
void Vec2DistanceSquared2(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
}

// FX_IsEffectActiveGlobal (0029B2B0): FX_IsEffectActive on the effects manager (0x95F5B4)
void FX_IsEffectActiveGlobal(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(0x95F5B4u);
    CallAt(c, 0x00299150, 0x0029B2BC);
    c.esi = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace
namespace decomp::exact {
// PtrList_Get (00293540): entry (argument) of the list at eax, 0 when the list is empty (ret 4) (in: EAX)
static void PtrList_Get(X86Context& c) {
    if (R32(c.eax) == 0x0u) {  // 00293543 jnz 0x0029354A
        c.eax = 0u;  // 00293545 xor eax, eax
        return Ret(c, 0x4);  // 00293547 ret 0x04
    }
    c.ecx = R32(c.esp + 0x4u);  // 0029354A mov ecx, [esp+0x04]
    c.eax = R32(c.eax + c.ecx * 4 + 0x4u);  // 0029354E mov eax, [eax+ecx*4+0x04]
    return Ret(c, 0x4);  // 00293552 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00293540) { decomp::exact::PtrList_Get(ctx); }
DECOMP_FUNC(002966A0) { decomp::Pack_RelocateIntoSlot(ctx); }
DECOMP_FUNC(00296930) { decomp::Object837624_InitEax(ctx); }
DECOMP_FUNC(00296960) { decomp::FxComponent_Destruct(ctx); }
DECOMP_FUNC(00296A10) { decomp::PostIncrement(ctx); }
DECOMP_FUNC(002987D0) { decomp::FxComponent_Init(ctx); }
DECOMP_FUNC(00298DB0) { decomp::FX_Call296B00(ctx); }
DECOMP_FUNC(00298DD0) { decomp::FX_Call296B80(ctx); }
DECOMP_FUNC(0029A590) { decomp::Vec2DistanceSquared2(ctx); }
DECOMP_FUNC(0029B2B0) { decomp::FX_IsEffectActiveGlobal(ctx); }
namespace decomp::exact {
// FX_Effects29B620 (0029E1A0): 0x29B620 on the effects manager with eax
static void FX_Effects29B620(X86Context& c) {
    Push(c, c.esi);  // 0029E1A0 push esi
    c.esi = R32(0x95F5B4u);  // 0029E1A1 mov esi, [0x0095F5B4]
    Push(c, c.eax);  // 0029E1A7 push eax
    CallAt(c, 0x0029B620, 0x0029E1AD);  // 0029E1A8 call 0x0029B620
    c.esi = Pop(c);  // 0029E1AD pop esi
    return Ret(c);  // 0029E1AE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E1A0) { decomp::exact::FX_Effects29B620(ctx); }
namespace decomp::exact {
// FX_Effects29B620B (0029E1B0): 0x29B620 on the effects manager with eax (a second copy)
static void FX_Effects29B620B(X86Context& c) {
    Push(c, c.esi);  // 0029E1B0 push esi
    c.esi = R32(0x95F5B4u);  // 0029E1B1 mov esi, [0x0095F5B4]
    Push(c, c.eax);  // 0029E1B7 push eax
    CallAt(c, 0x0029B620, 0x0029E1BD);  // 0029E1B8 call 0x0029B620
    c.esi = Pop(c);  // 0029E1BD pop esi
    return Ret(c);  // 0029E1BE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E1B0) { decomp::exact::FX_Effects29B620B(ctx); }

// ---- from tr_main.cpp ----
// The renderer front end's small functions (the refexport table GetRefAPI fills at 0x0098f220): the scene and frame
// lists cleared, the far cull distance, the world map, entities put on the frame's lists, the stubs this build leaves
// empty, culling against the view and portals, levels of detail, the world's cells, fog, 2D pictures and text, and
// the cached and default lighting, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The frame's back end data (its pointer at 0x008db128) starts with two entity lists, each a count and a list head
// whose first node points back at the head: +0 the count of the scene's entities, +4..+0xc their head (+8 the first
// node, +0xc the last), +0x10 the count of the view model entities, +0x14..+0x1c their head. A reference entity is
// linked through the node 0x80 bytes before it: +0 the next, +4 the previous, +0xec a flag, +0xf0 its cell.
namespace decomp {
namespace {

// the effects list being sorted (0x00988804) and an effect's sort key: its system's (+4) +0x50, -1 without one
uint32_t FxAt(int32_t i) { return at<uint32_t>(title_global<uint32_t>(0x00988804), uint32_t(i) * 4); }
void FxSet(int32_t i, uint32_t v) { at<uint32_t>(title_global<uint32_t>(0x00988804), uint32_t(i) * 4) = v; }
uint32_t FxKey(uint32_t effect) {
    const uint32_t system = at<uint32_t>(effect, 4);
    return system ? at<uint32_t>(system, 0x50) : 0xFFFFFFFFu;
}
}  // namespace

// FX_SortEffects_r: the effects lo..hi (0x00988804) sorted by their keys, quicksort leaving runs of five or fewer:
// the median of the first, middle and last moved before the last as the pivot, the two scans from either end swapping
// until they cross, the pivot put back, the left part sorted by recursion and the right part by the loop. Returns
// what the game leaves in eax: the span of the last part left (hi - lo of the call that ends it)
uint32_t FX_SortEffects_r(int32_t lo, int32_t hi) {
    uint32_t result = uint32_t(hi - lo);
    while (hi - lo > 4) {
        const int32_t mid = (lo + hi) / 2;
        if (FxKey(FxAt(lo)) > FxKey(FxAt(mid))) {
            const uint32_t t = FxAt(lo);
            FxSet(lo, FxAt(mid));
            FxSet(mid, t);
        }
        if (FxKey(FxAt(lo)) > FxKey(FxAt(hi))) {
            const uint32_t t = FxAt(lo);
            FxSet(lo, FxAt(hi));
            FxSet(hi, t);
        }
        if (FxKey(FxAt(mid)) > FxKey(FxAt(hi))) {
            const uint32_t t = FxAt(mid);
            FxSet(mid, FxAt(hi));
            FxSet(hi, t);
        }
        const uint32_t m = FxAt(mid);
        FxSet(mid, FxAt(hi - 1));
        FxSet(hi - 1, m);
        const uint32_t pivot = FxKey(FxAt(hi - 1));
        int32_t i = lo, j = hi - 1;
        for (;;) {
            do i++; while (FxKey(FxAt(i)) < pivot);
            do j--; while (FxKey(FxAt(j)) > pivot);
            const uint32_t t = FxAt(i);
            if (j < i) {
                FxSet(i, FxAt(hi - 1));
                FxSet(hi - 1, t);
                break;
            }
            FxSet(i, FxAt(j));
            FxSet(j, t);
        }
        result = FX_SortEffects_r(lo, j);
        lo = i + 1;
    }
    return result;
}
}  // namespace

// FX_SortEffects_r (lo, hi; cdecl): eax as the game leaves it
DECOMP_FUNC(00238390) {
    using decomp::Arg;
    ctx.eax = decomp::FX_SortEffects_r(int32_t(Arg(ctx, 0)), int32_t(Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// FX_PlayBoltedEffect: an effect played at an origin (eax), or at an entity's bone: the bolt (the origin then three
// axes, zero) filled in by FX_GetBoltMatrix (0x2463c0: edi the bolt; entity, bone) when there is an entity, nothing
// played when that fails; then the effect spawned (FX_SpawnEffect 0x23c040) with a matrix of the three axes and the
// origin, each row's w its x, the entity, owner and bone, and whether there is a bone (the low byte of the word the
// game pushes, its upper bytes eax's). Returns the effect, or 0
uint32_t FX_PlayBoltedEffect(uint32_t origin, uint32_t effect, uint32_t entity, uint32_t owner, uint32_t bone) {
    GuestArray<uint32_t, 12> bolt({});
    const uint32_t b = bolt.addr();
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(b, i * 4) = at<uint32_t>(origin, i * 4);
    for (uint32_t i = 3; i < 12; i++) at<float>(b, i * 4) = 0.0f;
    uint32_t eax = origin;
    if (entity) {
        eax = CallReg(&X86Context::edi, b, 0x002463C0, {entity, bone});
        if ((eax & 0xFF) == 0) return 0;
    }
    GuestArray<uint32_t, 16> matrix({});
    const uint32_t m = matrix.addr();
    const uint32_t rows[4] = {3, 6, 9, 0};  // the axes, then the origin
    for (uint32_t r = 0; r < 4; r++) {
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(m, r * 16 + i * 4) = at<uint32_t>(b, (rows[r] + i) * 4);
        at<uint32_t>(m, r * 16 + 12) = at<uint32_t>(b, rows[r] * 4);
    }
    const uint32_t has_bone = (eax & ~0xFFu) | (bone != 0 ? 1u : 0u);
    return Call(0x0023C040, {effect, m, entity, owner, bone, has_bone});
}
}  // namespace

// FX_PlayBoltedEffect (eax the origin; effect, entity, owner, bone; cdecl): eax the effect or 0
DECOMP_FUNC(00247190) {
    using decomp::Arg;
    ctx.eax = decomp::FX_PlayBoltedEffect(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// FX_GetEntityTagOrigin: where an effect on an entity (a handle: the index in its low 12 bits into the entity table
// 0x0097a968, eight bytes an entry, the serial above them checked against the entry's) starts: its "tag_flash"-like
// tag (the script string 0x008389c0 looked up once by 0x292fe0, kept at 0x0098e954, bit 0 of 0x0098e958 the guard)
// on the entity's model, through the player's view model (0x27f920 with the client's DObj, client info 0x00975fa8
// by byte +3 of the entity, 0xc4 bytes each) for the player's entity (0x0095f534 +4), else the entity's DObj
// (+0x22c, 0x284d00); without the tag the entity's origin (+0x140). +0xc of `out` set to 1 either way. Every call
// gets the registers the game has at it and is made at the game's depth, the tag's matrix in the game's frame (`e`
// the game's stack pointer at entry). Returns what the game leaves in eax; xmm0 the origin's z when the tag is found
uint32_t FX_GetEntityTagOrigin(uint32_t out, uint32_t handle, uint32_t e) {
    const uint32_t index = handle & 0xFFF;
    uint32_t ent = 0;
    if (index < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + index * 8)) ent = title_global<uint32_t>(0x0097A968 + index * 8);
    uint32_t info = 0x00975FA8 + uint32_t(at<uint8_t>(ent, 3)) * 0xC4;
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    const uint32_t m = e - 0x40;  // the tag's matrix, its origin at +0x30
    c.esp = e - 0x50;
    uint32_t name;
    if (!(title_global<uint8_t>(0x0098E958) & 1)) {
        title_global<uint32_t>(0x0098E958) |= 1;
        name = CallRegs(0x00292FE0, {{&X86Context::eax, title_global<uint32_t>(0x0098E958)}, {&X86Context::ecx, index < 0x540 ? handle >> 12 : handle},
                                     {&X86Context::edx, 0x008389C0}, {&X86Context::ebx, 1}, {&X86Context::esi, ent},
                                     {&X86Context::edi, info}, {&X86Context::ebp, out}}, {});
        title_global<uint32_t>(0x0098E954) = name;
    } else {
        name = title_global<uint32_t>(0x0098E954);
    }
    uint32_t found = 0;
    const uint32_t player = title_global<uint32_t>(0x0095F534);
    if (at<uint32_t>(player, 4) == ent) {
        info = at<uint32_t>(info, 0);
        if (info) {
            found = CallRegs(0x0027F920, {{&X86Context::eax, name}, {&X86Context::ecx, player}, {&X86Context::edx, m},
                                          {&X86Context::ebx, 1}, {&X86Context::esi, ent}, {&X86Context::edi, info},
                                          {&X86Context::ebp, out}}, {m});
        }
    } else {
        const uint32_t dobj = at<uint32_t>(ent, 0x22C);
        if (dobj) {
            found = CallRegs(0x00284D00, {{&X86Context::eax, name}, {&X86Context::ecx, dobj}, {&X86Context::edx, m},
                                          {&X86Context::ebx, 1}, {&X86Context::esi, ent}, {&X86Context::edi, info},
                                          {&X86Context::ebp, out}}, {ent, m});
        }
    }
    c.esp = saved;
    if (found) {
        c.xmm[0].u[0] = at<uint32_t>(m, 0x38), c.xmm[0].u[1] = 0, c.xmm[0].u[2] = 0, c.xmm[0].u[3] = 0;
        at<uint32_t>(out, 0) = at<uint32_t>(m, 0x30);
        at<uint32_t>(out, 4) = at<uint32_t>(m, 0x34);
        at<uint8_t>(out, 0xC) = 1;
        at<uint32_t>(out, 8) = at<uint32_t>(m, 0x38);
        return found;
    }
    const uint32_t x = at<uint32_t>(ent, 0x140);
    at<uint32_t>(out, 0) = x;
    at<uint32_t>(out, 4) = at<uint32_t>(ent, 0x144);
    at<uint8_t>(out, 0xC) = 1;
    at<uint32_t>(out, 8) = at<uint32_t>(ent, 0x148);
    return x;
}
}  // namespace

// FX_GetEntityTagOrigin (out, handle; stdcall): eax and xmm0 as the game leaves them
DECOMP_FUNC(002462B0) {
    using decomp::Arg;
    ctx.eax = decomp::FX_GetEntityTagOrigin(Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// ---- from ui_sounds.cpp ----
// The front end's sounds, decompiled: a menu's selection sound, its option item's, the keyboard's typing sound, the
// screen manager's screen change with its sound, and an effect's sound resumed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A sound handle: its low 12 bits index the handle table 0x962860 (8 bytes each: the sound's entry, the generation),
// the bits above its generation. The sounds are played by SoundSystem_Play (0x2c30a0, ecx the sound system
// 0x95f4c4; the handle out, three words, the colour and position vectors, four -1.0) after the sound's id is looked up
// by name (0xc5810), the id in eax.
namespace decomp {
namespace {
constexpr uint32_t kSoundStatus = 0x000C4400;  // a sound's status by its id (cdecl)

}  // namespace
}  // namespace

// thiscall: the component in ecx
namespace decomp::exact {
// FxSoundComponent_Resume (thiscall: the component): when the sound of its handle (+0x64) is paused (status 3) it is
// resumed (0xc3ff0 of its id), and with a pause count (+0x60) the effects' pause dropped (0x32f650 of 0)
static void FxSoundComponent_Resume(X86Context& c) {
    Push(c, c.esi);  // 0029ED60 push esi
    c.esi = c.ecx;  // 0029ED61 mov esi, ecx
    c.ecx = R32(c.esi + 0x64u);  // 0029ED63 mov ecx, [esi+0x64]
    c.eax = c.ecx;  // 0029ED66 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029ED68 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029EE25;  // 0029ED72 jnl 0x0029EE25
    c.edx = c.ecx;  // 0029ED78 mov edx, ecx
    Push(c, c.edi);  // 0029ED7A push edi
    c.edi = R32(c.eax * 8 + 0x962864u);  // 0029ED7B mov edi, [eax*8+0x962864]
    c.edx = c.edx >> 12u;  // 0029ED82 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_0029EE24;  // 0029ED87 jnz 0x0029EE24
    c.eax = R32(c.eax * 8 + 0x962860u);  // 0029ED8D mov eax, [eax*8+0x962860]
    if (c.eax == 0) goto loc_0029EE24;  // 0029ED96 jz 0x0029EE24
    c.eax = c.ecx;  // 0029ED9C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029ED9E and eax, 0xFFF
    c.edx = 0u;  // 0029EDA3 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029EDC1;  // 0029EDAA jnl 0x0029EDC1
    c.edi = R32(c.eax * 8 + 0x962864u);  // 0029EDAC mov edi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0029EDB3 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_0029EDC1;  // 0029EDB8 jnz 0x0029EDC1
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0029EDBA mov edx, [eax*8+0x962860]
loc_0029EDC1:
    c.edx = R32(c.edx);  // 0029EDC1 mov edx, [edx]
    if (c.edx == 0xFFFFFFFFu) goto loc_0029EE24;  // 0029EDC6 jz 0x0029EE24
    Push(c, c.edx);  // 0029EDC8 push edx
    CallAt(c, 0x000C4400, 0x0029EDCE);  // 0029EDC9 call 0x000C4400
    c.esp = c.esp + 0x4u;  // 0029EDCE add esp, 0x04
    SetLow8(c.eax, (c.eax == 0x3u) ? 1u : 0u);  // 0029EDD4 setz al
    if ((c.eax & 0xFF) == 0) goto loc_0029EE24;  // 0029EDD9 jz 0x0029EE24
    c.ecx = R32(c.esi + 0x64u);  // 0029EDDB mov ecx, [esi+0x64]
    c.eax = c.ecx;  // 0029EDDE mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029EDE0 and eax, 0xFFF
    c.edx = 0u;  // 0029EDE5 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029EE03;  // 0029EDEC jnl 0x0029EE03
    c.edi = R32(c.eax * 8 + 0x962864u);  // 0029EDEE mov edi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0029EDF5 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_0029EE03;  // 0029EDFA jnz 0x0029EE03
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0029EDFC mov edx, [eax*8+0x962860]
loc_0029EE03:
    c.edx = R32(c.edx);  // 0029EE03 mov edx, [edx]
    if (c.edx != 0xFFFFFFFFu) {  // 0029EE08 jz 0x0029EE13
        Push(c, c.edx);  // 0029EE0A push edx
        CallAt(c, 0x000C3FF0, 0x0029EE10);  // 0029EE0B call 0x000C3FF0
        c.esp = c.esp + 0x4u;  // 0029EE10 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x60u);  // 0029EE13 mov eax, [esi+0x60]
    if (c.eax == 0) goto loc_0029EE24;  // 0029EE18 jz 0x0029EE24
    Push(c, 0x0u);  // 0029EE1A push 0x00
    CallAt(c, 0x0032F650, 0x0029EE21);  // 0029EE1C call 0x0032F650
    c.esp = c.esp + 0x4u;  // 0029EE21 add esp, 0x04
loc_0029EE24:
    c.edi = Pop(c);  // 0029EE24 pop edi
loc_0029EE25:
    c.esi = Pop(c);  // 0029EE25 pop esi
    return Ret(c);  // 0029EE26 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029ED60) { decomp::exact::FxSoundComponent_Resume(ctx); }

// ---- from a1_r33.cpp ----
// Agent 1, round 33: small functions from 0x160010 to 0x17A440, more of the first missions' script code: calls
// that fill a callee's missing arguments with the undefined values (0x922EA4..0x922EC0) or the level's values,
// effect origins ("script_origin" named "_fx_creation"), vehicle set ups, level checks and thread starts, and the
// script functor's constructor and run.
// Named from what the code does; a wrapper is named after the callee it fills in for.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Fx_CreateScriptOrigin15F380 (00164E20): spawns a "script_origin" (0x9222F0), names it "_fx_creation" (0x922B54) and passes it to 0x15F380
void Fx_CreateScriptOrigin15F380(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00164E20 push 0xFFFFFFFF
    Push(c, 0x36E322u);  // 00164E22 push 0x36E322
    c.eax = R32(c.fs_base);  // 00164E27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00164E2D push eax
    W32(c.fs_base, c.esp);  // 00164E2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00164E35 sub esp, 0x08
    Push(c, c.esi);  // 00164E38 push esi
    Push(c, 0x83AB88u);  // 00164E39 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 00164E3E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00164E47);  // 00164E42 call 0x0011EB50
    Push(c, 0x0u);  // 00164E47 push 0x00
    c.eax = c.esp + 0x28u;  // 00164E49 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00164E4D push eax
    c.ecx = c.esp + 0xCu;  // 00164E4E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00164E52 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00164E53 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x00164E61);  // 00164E5B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00164E61 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00164E64 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00164E68 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00164E6A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00164E77);  // 00164E72 call 0x0011D640
    Push(c, 0x825234u);  // 00164E77 push 0x825234
    c.ecx = c.esp + 0xCu;  // 00164E7C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00164E85);  // 00164E80 call 0x0011EB50
    Push(c, c.ecx);  // 00164E85 push ecx
    c.edx = c.esp + 0xCu;  // 00164E86 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00164E8A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00164E8C mov [esp+0x08], esp
    Push(c, c.edx);  // 00164E90 push edx
    W32(c.esp + 0x1Cu, 0x1u);  // 00164E91 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00164E9E);  // 00164E99 call 0x0011D5E0
    Push(c, c.esi);  // 00164E9E push esi
    CallAt(c, R32(0x922B54u), 0x00164EA5);  // 00164E9F call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00164EA5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00164EA8 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00164EAC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00164EB9);  // 00164EB4 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 00164EB9 mov eax, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 00164EBD mov edx, [esp+0x30]
    Push(c, c.eax);  // 00164EC1 push eax
    c.eax = R32(c.esp + 0x38u);  // 00164EC2 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00164EC6 sub esp, 0x0C
    c.ecx = c.esp;  // 00164EC9 mov ecx, esp
    W32(c.ecx, c.edx);  // 00164ECB mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 00164ECD mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 00164ED1 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00164ED4 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x34u);  // 00164ED7 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00164EDB mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00164EDF sub esp, 0x0C
    c.eax = c.esp;  // 00164EE2 mov eax, esp
    W32(c.eax, c.ecx);  // 00164EE4 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00164EE6 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00164EEA mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00164EED mov edx, [esp+0x3C]
    Push(c, c.edx);  // 00164EF1 push edx
    Push(c, c.ecx);  // 00164EF2 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00164EF3 mov [eax+0x08], ecx
    c.eax = c.esp;  // 00164EF6 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00164EF8 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 00164EFC mov [eax], esi
    CallAt(c, 0x0015F380, 0x00164F03);  // 00164EFE call 0x0015F380
    c.ecx = R32(c.esp + 0x30u);  // 00164F03 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 00164F07 add esp, 0x24
    W32(c.fs_base, c.ecx);  // 00164F0A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00164F11 pop esi
    c.esp = c.esp + 0x14u;  // 00164F12 add esp, 0x14
    return Ret(c);  // 00164F15 ret
}

// Fx_CreateScriptOrigin15F720 (00165120): spawns a "script_origin" (0x9222F0), names it "_fx_creation" (0x922B54) and passes it to 0x15F720
void Fx_CreateScriptOrigin15F720(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00165120 push 0xFFFFFFFF
    Push(c, 0x36E33Cu);  // 00165122 push 0x36E33C
    c.eax = R32(c.fs_base);  // 00165127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016512D push eax
    W32(c.fs_base, c.esp);  // 0016512E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00165135 sub esp, 0x08
    Push(c, c.esi);  // 00165138 push esi
    Push(c, 0x83AB88u);  // 00165139 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0016513E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00165147);  // 00165142 call 0x0011EB50
    Push(c, 0x0u);  // 00165147 push 0x00
    c.eax = c.esp + 0x28u;  // 00165149 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0016514D push eax
    c.ecx = c.esp + 0xCu;  // 0016514E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00165152 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00165153 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x00165161);  // 0016515B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00165161 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00165164 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00165168 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0016516A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00165177);  // 00165172 call 0x0011D640
    Push(c, 0x825234u);  // 00165177 push 0x825234
    c.ecx = c.esp + 0xCu;  // 0016517C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00165185);  // 00165180 call 0x0011EB50
    Push(c, c.ecx);  // 00165185 push ecx
    c.edx = c.esp + 0xCu;  // 00165186 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0016518A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0016518C mov [esp+0x08], esp
    Push(c, c.edx);  // 00165190 push edx
    W32(c.esp + 0x1Cu, 0x1u);  // 00165191 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x0016519E);  // 00165199 call 0x0011D5E0
    Push(c, c.esi);  // 0016519E push esi
    CallAt(c, R32(0x922B54u), 0x001651A5);  // 0016519F call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 001651A5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 001651A8 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 001651AC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001651B9);  // 001651B4 call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 001651B9 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x44u);  // 001651BD mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x40u);  // 001651C1 mov edx, [esp+0x40]
    Push(c, c.eax);  // 001651C5 push eax
    c.eax = R32(c.esp + 0x40u);  // 001651C6 mov eax, [esp+0x40]
    Push(c, c.ecx);  // 001651CA push ecx
    Push(c, c.edx);  // 001651CB push edx
    c.edx = R32(c.esp + 0x3Cu);  // 001651CC mov edx, [esp+0x3C]
    Push(c, c.eax);  // 001651D0 push eax
    c.eax = R32(c.esp + 0x44u);  // 001651D1 mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 001651D5 sub esp, 0x0C
    c.ecx = c.esp;  // 001651D8 mov ecx, esp
    W32(c.ecx, c.edx);  // 001651DA mov [ecx], edx
    c.edx = R32(c.esp + 0x54u);  // 001651DC mov edx, [esp+0x54]
    W32(c.ecx + 0x4u, c.eax);  // 001651E0 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x3Cu);  // 001651E3 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 001651E7 push eax
    Push(c, c.ecx);  // 001651E8 push ecx
    c.eax = c.esp;  // 001651E9 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 001651EB mov [ecx+0x08], edx
    W32(c.esp + 0x6Cu, c.esp);  // 001651EE mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 001651F2 mov [eax], esi
    CallAt(c, 0x0015F720, 0x001651F9);  // 001651F4 call 0x0015F720
    c.ecx = R32(c.esp + 0x30u);  // 001651F9 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 001651FD add esp, 0x24
    W32(c.fs_base, c.ecx);  // 00165200 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00165207 pop esi
    c.esp = c.esp + 0x14u;  // 00165208 add esp, 0x14
    return Ret(c);  // 0016520B ret
}
}  // namespace
DECOMP_FUNC(00164E20) { decomp::Fx_CreateScriptOrigin15F380(ctx); }
DECOMP_FUNC(00165120) { decomp::Fx_CreateScriptOrigin15F720(ctx); }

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

// QuatMultiplyAlt (002AE610): a quaternion product of eax and the argument stored at edx, with the signs the game
// uses (its w is aw*bw - ax*bx + az*bz + ay*by), no caller found in the game's code or data (ret 4) (in: EAX, EDX)
void QuatMultiplyAlt(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.ecx + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 3, R32(c.ecx + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 4, R32(c.eax + 0x8u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ecx + 0xCu);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0xCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.ecx + 0xCu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x4u);
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx);
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];
    LoadSS(c, 3, R32(c.eax));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx + 0x8u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    LoadSS(c, 3, R32(c.eax));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx + 0x4u);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0xCu));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ecx + 0x8u);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.ecx));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.eax + 0x4u);
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];
    W32(c.edx + 0xCu, c.xmm[0].u[0]);
    W32(c.edx, c.xmm[1].u[0]);
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    W32(c.edx + 0x8u, c.xmm[3].u[0]);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AE610) { decomp::QuatMultiplyAlt(ctx); }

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

// FX_EmptyUnused_234BB0 (00234BB0)
void FX_EmptyUnused_234BB0(X86Context& c) {
    return Ret(c);
}

// FX_EmptyUnused_238530 (00238530)
void FX_EmptyUnused_238530(X86Context& c) {
    return Ret(c);
}

// FX_EmptyUnused_247BB0 (00247BB0)
void FX_EmptyUnused_247BB0(X86Context& c) {
    return Ret(c);
}

// FX_EmptyUnused_2A7FB0 (002A7FB0)
void FX_EmptyUnused_2A7FB0(X86Context& c) {
    return Ret(c);
}

// FX_EmptyUnused_2A7FE0 (002A7FE0)
void FX_EmptyUnused_2A7FE0(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00234BB0) { decomp::FX_EmptyUnused_234BB0(ctx); }
DECOMP_FUNC(00238530) { decomp::FX_EmptyUnused_238530(ctx); }
DECOMP_FUNC(00247BB0) { decomp::FX_EmptyUnused_247BB0(ctx); }
DECOMP_FUNC(002A7FB0) { decomp::FX_EmptyUnused_2A7FB0(ctx); }
DECOMP_FUNC(002A7FE0) { decomp::FX_EmptyUnused_2A7FE0(ctx); }

// ---- from a3_r12.cpp ----
// Run-on parts and small renderer, client game, stream, effects command, network and server functions (batch r12),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r12.h, autotest.py) and in play where reached.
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

// FXCmd_Type8AtTag (002A5C40): an effects command of kind 8 at the entity's (eax) model tag (ecx, its index at
// +0x204) with the name, value and transform arguments; nothing without a model or tag (in: EAX, ECX)
void FXCmd_Type8AtTag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x84u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x94u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) {
        c.esi = c.ecx;
        CallAt(c, 0x0023AEA0, 0x002A5C63);
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0xCu, c.eax);
        if (ua != ub) goto loc_002A5C78;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
loc_002A5C78:
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.edi);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A5C89);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    W32(c.eax + 0x1B4u, 0x8u);
    c.eax = R32(c.esp + 0x98u);
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    CallAt(c, 0x001EED80, 0x002A5CB4);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Fu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x100u);
    c.ecx = R32(c.eax + 0xCu);
    c.edx = R32(c.esp + 0xA8u);
    c.ecx = c.ecx & 0xFFFFFEFFu;
    W32(c.eax + 0xCu, c.ecx);
    c.edi = c.eax + 0xA8u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x20u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x200u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);
    W32(c.eax + 0x128u, c.edx);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    c.edi = c.edi + 0x1C0u;
    c.ecx = 0xCu;
    c.esi = c.ebp;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.edi = R32(c.eax);
    c.ecx = R32(c.ebp + 0x20u);
    c.edi = c.edi | 0x8u;
    W32(c.eax, c.edi);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);
    W32(c.eax + 0x1B8u, c.ecx);
    c.ecx = R32(c.esp + 0x1Cu);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esp = c.esp + 0xCu;
    W32(c.eax + 0x204u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x14u;
    CallAt(c, 0x0011D5E0, 0x002A5D67);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A5D7D);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A5D86);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.eax + 0x208u, 0xFFFFFFFFu);
    CallAt(c, 0x00298E90, 0x002A5D9D);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A5C40) { decomp::FXCmd_Type8AtTag(ctx); }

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

// FXCmd_Type8WithName (002A5DB0): an effects command of kind 8 with its name (copied, 0x7F at most) and transform,
// unless effects are off (0x96D958)
void FXCmd_Type8WithName(X86Context& c) {
    c.eax = R32(0x96D958u);
    c.esp = c.esp - 0x84u;
    if (c.eax != 0) {
        c.eax = 0u;
        c.esp = c.esp + 0x84u;
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x88u);
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A5DE2);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    c.edi = R32(c.eax + 0xCu);
    c.ecx = R32(c.esp + 0x98u);
    Push(c, 0x7Fu);
    Push(c, c.ecx);
    c.edx = c.esp + 0x18u;
    c.edi = c.edi & 0xFFFFFFFEu;
    W32(c.eax + 0xCu, c.edi);
    Push(c, c.edx);
    W32(c.eax + 0x1B4u, 0x8u);
    CallAt(c, 0x001EED80, 0x002A5E12);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Bu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x100u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFEFFu);
    c.edi = c.eax + 0xA8u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x1Cu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x200u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);
    c.ecx = R32(c.esp + 0xA8u);
    c.esp = c.esp + 0xCu;
    W32(c.eax + 0x128u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D5E0, 0x002A5E6F);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A5E85);
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x0011D640, 0x002A5E8E);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.esi = R32(c.esp + 0xA0u);
    c.eax = c.eax + 0x20Cu;
    c.edi = c.edi + 0x1C0u;
    c.ecx = 0xCu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.eax + 0x208u, 0xFFFFFFFFu);
    CallAt(c, 0x00298E90, 0x002A5ED1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A5DB0) { decomp::FXCmd_Type8WithName(ctx); }

// ---- from a3_r14.cpp ----
// Renderer, stream, file system, effects, sound bank and client functions with loops (batch r14),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r14.h, autotest.py) and in play where reached.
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
inline uint32_t LahfOf_a3_r14(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r14(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// FXCmd_Commit (00298E90): an effects command committed when its entity handle (+0x1F0) is live: an instance (0x54
// bytes from the small heap 0x95F5BC) appended to the list (esi, at most 0x200); else the command dropped; returns
// the new id or 0 (in: ESI)
void FXCmd_Commit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x8D20u);
    if (c.eax == 0) goto loc_00298EE2;
    c.ecx = R32(c.eax + 0x1F0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00298EC7;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_00298EC7;
    c.ecx = R32(c.eax * 8 + 0x97A968u);
    if (c.ecx != 0) goto loc_00298EE5;
loc_00298EC7:
    c.eax = R32(c.esi + 0x910u);
    if (c.eax != 0) {
        c.eax = c.eax - 1u;
        W32(c.esi + 0x910u, c.eax);
    }
    W32(c.esi + 0x8D20u, 0x0u);
loc_00298EE2:
    c.eax = 0u;
    return Ret(c);
loc_00298EE5:
    c.ecx = R32(c.esi);
    c.eax = 0x200u;
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;
    if (ua == ub) goto loc_00298EE2;
    c.ecx = R32(0x95F5BCu);
    Push(c, 0x0u);
    Push(c, 0x54u);
    CallAt(c, 0x00044850, 0x00298EFF);
    if (c.eax != 0) {
        c.ecx = R32(c.esi + 0x8D20u);
        c.ecx = R32(c.ecx + 0x1F4u);
        CallAt(c, 0x00296D80, 0x00298F14);
        goto loc_00298F18;
    }
    c.eax = 0u;
loc_00298F18:
    c.ecx = R32(c.eax + 0x4Cu);
    c.edx = R32(c.esi + 0x8D20u);
    W32(c.edx + 0x1F8u, c.ecx);
    c.ecx = R32(c.esi);
    if (int32_t(c.ecx) < int32_t(0x200u)) {
        W32(c.esi + c.ecx * 4 + 0x4u, c.eax);
        W32(c.esi, R32(c.esi) + 1u);
    }
    W32(c.esi + 0x8D20u, 0x0u);
    c.eax = R32(c.eax + 0x4Cu);
    return Ret(c);
}

// CameraShake_Start (002C9620): a camera shake of a type (row of 0x8D5138) started unless its cooldown has not
// passed: a slot (CameraShake_AllocSlot) with the strength and duration (the row's unless given), scaled by the
// manager's +4 for the player
void CameraShake_Start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.edi);
    c.edi = 0x8D5138u;
    goto loc_002C9630;
loc_002C9630:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi)))));
    if (c.eax != c.ebp) {
        c.edi = c.edi + 0x20u;
        goto loc_002C9630;
    }
    LoadSS(c, 0, R32(c.esp + 0x20u));
    SetHigh8(c.eax, LahfOf_a3_r14(c.xmm[0].f[0], F(0x83EB34u)));
    if (EvenParity_a3_r14(((c.eax >> 8) & 0xFF) & 0x44u)) {
        W32(c.edi + 0x18u, c.xmm[0].u[0]);
    }
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    LoadSS(c, 2, R32(c.edi + 0x18u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x1Cu);
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {
        c.edi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        return Ret(c, 0x18);
    }
    c.xmm[1] = X86Xmm{};
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x4u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    SetHigh8(c.eax, LahfOf_a3_r14(c.xmm[0].f[0], c.xmm[1].f[0]));
    if (EvenParity_a3_r14(((c.eax >> 8) & 0xFF) & 0x44u)) {
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
    }
    ua = uint32_t(R16(c.edi + 0x2u)); ub = 0x0u;
    Push(c, c.esi);
    if (ua == ub) {
        LoadSS(c, 0, R32(c.esp + 0x1Cu));
        SetHigh8(c.eax, LahfOf_a3_r14(c.xmm[0].f[0], c.xmm[1].f[0]));
        if (!EvenParity_a3_r14(((c.eax >> 8) & 0xFF) & 0x44u)) {
            LoadSS(c, 0, R32(0x83EB20u));
        }
        c.edx = R32(c.esp + 0x10u);
        CallAt(c, 0x002A7F70, 0x002C96CD);
        c.esi = c.eax;
        if (c.esi == 0) {
            c.esi = Pop(c);
            c.edi = Pop(c);
            c.ebp = Pop(c);
            return Ret(c, 0x18);
        }
        Push(c, c.ebx);
        c.ebx = R32(c.esp + 0x1Cu);
        W32(c.esi, c.ebp);
        W32(c.esi + 0x4u, c.xmm[0].u[0]);
        W32(c.esi + 0x8u, c.xmm[1].u[0]);
        c.ecx = R32(c.edi + 0x10u);
        Push(c, c.ecx);
        Push(c, c.esi);
        CallAt(c, 0x002C94D0, 0x002C96F4);
        c.edi = R32(c.esp + 0x14u);
        c.ebx = Pop(c);
        goto loc_002C971A;
    }
    c.edi = R32(c.esp + 0x10u);
    c.edx = c.edi;
    CallAt(c, 0x002A7F70, 0x002C9706);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    c.esi = c.eax;
    W32(c.esi, c.ebp);
    W32(c.esi + 0x4u, c.xmm[0].u[0]);
    W32(c.esi + 0x8u, c.xmm[1].u[0]);
loc_002C971A:
    c.edx = R32(0x95F534u);
    c.eax = R32(c.edx + 0x4u);
    ua = c.eax;
    LoadSS(c, 0, R32(c.edi + 0x4u));
    if (ua == 0) goto loc_002C9747;
    c.eax = R32(c.eax + 0x23Cu);
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x20u) != 0) goto loc_002C9747;
    c.eax = R32(c.edi + 0x8u);
    if (c.eax == 0) goto loc_002C9747;
    LoadSS(c, 0, R32(0x83EB20u));
loc_002C9747:
    LoadSS(c, 1, R32(c.esi + 0x4u));
    c.ecx = R32(c.esp + 0x14u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.esi + 0x4u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.esi + 0x34u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    Push(c, c.ecx);
    c.eax = c.ebp;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    CallAt(c, 0x002AE780, 0x002C976F);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x18);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00298E90) { decomp::FXCmd_Commit(ctx); }
DECOMP_FUNC(002C9620) { decomp::CameraShake_Start(ctx); }

// ---- from a3_r9.cpp ----
// Small common, file system, shake and effects command helpers in 0x290000-0x2AFFFF (batch r9),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r9.h, autotest.py) and in play where reached.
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

// Shake_Construct (002A3730): a shake or rumble component (esi, vtable 0x8376D0) filled from its many arguments
// (delay, times, scales, the squared radii and flags) and its first update run (0x2A3570) (ret 0x40) (in: ESI, XMM0,
// ECX)
void Shake_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);
    c.eax = 0u;
    W32(c.esi + 0xCu, c.eax);
    W16(c.esi + 0x2Au, uint16_t((c.eax & 0xFFFF)));
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.esi + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.esi + 0x34u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.esi + 0x40u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esp + 0x28u));
    W32(c.esi + 0x44u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    W32(c.esi + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esp + 0x2Cu));
    W32(c.esi + 0xCu, c.edx);
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x38u)));
    W32(c.esi + 0x4Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x30u));
    W32(c.esi + 0x10u, c.ecx);
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3Cu)));
    W8(c.esi + 0x58u, uint8_t((c.edx & 0xFF)));
    c.edx = R32(c.esp + 0x40u);
    W32(c.esi + 0x50u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x34u));
    W8(c.esi + 0x59u, uint8_t((c.ecx & 0xFF)));
    W32(c.esi + 0x14u, c.eax);
    W16(c.esi + 0x28u, uint16_t((c.eax & 0xFFFF)));
    W32(c.esi + 0x4u, c.eax);
    W16(c.esi + 0x2Au, uint16_t((c.eax & 0xFFFF)));
    W32(c.esi, 0x8376D0u);
    W32(c.esi + 0x48u, c.xmm[1].u[0]);
    W32(c.esi + 0x54u, c.xmm[0].u[0]);
    W32(c.esi + 0x5Cu, c.edx);
    W32(c.esi + 0x60u, c.eax);
    Push(c, c.eax);
    c.ecx = c.esi;
    W32(c.esi + 0x64u, c.eax);
    CallAt(c, 0x002A3570, 0x002A3815);
    c.eax = c.esi;
    return Ret(c, 0x40);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A3730) { decomp::Shake_Construct(ctx); }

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

// FX_InitEmitter (002A4660): an emitter (edi, vtable 0x8376FC) filled from eax, ecx, xmm0 and the argument and given
// a tag origin record (FX_GetEntityTagOrigin) pushed on the list at 0x988714 (in: EDI, XMM0, EAX, ECX)
void FX_InitEmitter(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = 0u;
    W32(c.edi + 0xCu, c.ebx);
    W16(c.edi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    W32(c.edi + 0x20u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    Push(c, 0x10u);
    W32(c.edi + 0x8u, c.eax);
    W32(c.edi + 0xCu, c.esi);
    W32(c.edi + 0x10u, c.ecx);
    W32(c.edi + 0x14u, c.ebx);
    W32(c.edi + 0x24u, c.xmm[0].u[0]);
    W16(c.edi + 0x28u, uint16_t((c.ebx & 0xFFFF)));
    W32(c.edi + 0x4u, c.ebx);
    W16(c.edi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));
    W32(c.edi, 0x8376FCu);
    CallAt(c, 0x00042C10, 0x002A46A0);
    c.esp = c.esp + 0x4u;
    if (c.eax != c.ebx) {
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));
        c.ebx = c.eax;
    }
    Push(c, c.esi);
    Push(c, c.ebx);
    W32(c.esp + 0x14u, c.ebx);
    CallAt(c, 0x002462B0, 0x002A46B7);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.esi = 0x988714u;
    CallAt(c, 0x000138C0, 0x002A46C6);
    c.esi = Pop(c);
    W32(c.edi + 0x2Cu, c.ebx);
    c.eax = c.edi;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// FX_SetField30 (002A7F30): xmm0 stored at eax+0x30 (in: EAX, XMM0)
void FX_SetField30(X86Context& c) {
    W32(c.eax + 0x30u, c.xmm[0].u[0]);
    return Ret(c);
}

// FX_ClearField3C (002A7F60): the word at eax+0x3C cleared (in: EAX)
void FX_ClearField3C(X86Context& c) {
    W32(c.eax + 0x3Cu, 0x0u);
    return Ret(c);
}

// Res_Destruct_2AE8B0 (002AE8B0): the vtable set to 0x832614, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_2AE8B0(X86Context& c) {
    W32(c.ecx, 0x832614u);
    return Jump(c, 0x0028D7D0);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A4660) { decomp::FX_InitEmitter(ctx); }
DECOMP_FUNC(002A7F30) { decomp::FX_SetField30(ctx); }
DECOMP_FUNC(002A7F60) { decomp::FX_ClearField3C(ctx); }
DECOMP_FUNC(002AE8B0) { decomp::Res_Destruct_2AE8B0(ctx); }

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

// Color_PackFloat4 (00238300): four floats at esi (alpha at +0xC first) scaled by 0x83EB8C and truncated (_ftol)
// into one ARGB word (in: ESI)
void Color_PackFloat4(X86Context& c) {
    x87_push(c, double(F(c.esi + 0xCu)));
    Push(c, c.edi);
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST_g_small6(c, 0); ST_g_small6(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x0023830F);
    x87_push(c, double(F(c.esi)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST_g_small6(c, 0); ST_g_small6(c, 0) = x87_prec(c, (d * s)); }
    c.edi = c.eax;
    c.edi = c.edi << 8u;
    CallAt(c, 0x001F0BF4, 0x00238321);
    x87_push(c, double(F(c.esi + 0x4u)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST_g_small6(c, 0); ST_g_small6(c, 0) = x87_prec(c, (d * s)); }
    c.edi = c.edi | c.eax;
    c.edi = c.edi << 8u;
    CallAt(c, 0x001F0BF4, 0x00238334);
    x87_push(c, double(F(c.esi + 0x8u)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST_g_small6(c, 0); ST_g_small6(c, 0) = x87_prec(c, (d * s)); }
    c.edi = c.edi | c.eax;
    c.edi = c.edi << 8u;
    CallAt(c, 0x001F0BF4, 0x00238347);
    c.eax = c.eax | c.edi;
    c.edi = Pop(c);
    return Ret(c);
}

// Res_Construct_23B3E0 (0023B3E0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// vtable set to 0x83BE70 and its 0x63 words cleared; returned (in: EDX)
void Res_Construct_23B3E0(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    W32(c.edx, 0x83BE70u);
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// FX_ResetParticleSystemThunk2 (0023B6C0): a jump to FX_ResetParticleSystem
void FX_ResetParticleSystemThunk2(X86Context& c) {
    return Jump(c, 0x00094170);
}

// FX_NewTagOrigin (00247150): a 16-byte tag origin record allocated (or none), filled (FX_GetEntityTagOrigin) and
// pushed on the list at 0x988714; returned
void FX_NewTagOrigin(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x10u);
    CallAt(c, 0x00042C10, 0x0024715A);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        W8(c.eax + 0xCu, uint8_t(0x0u));
        c.edi = c.eax;
        goto loc_0024716B;
    }
    c.edi = 0u;
loc_0024716B:
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.eax);
    Push(c, c.edi);
    W32(c.esp + 0x10u, c.edi);
    CallAt(c, 0x002462B0, 0x0024717A);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    c.esi = 0x988714u;
    CallAt(c, 0x000138C0, 0x00247189);
    c.eax = c.edi;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// FX_RegisterSystemPart (00234500): the run-on part of an effects system set up: parameters set (0xB40D0, 0xB4130,
// 0xB4160), callbacks registered (0xB2FF0) and 0x225370 added to the shutdown list (0x988780) when it has room (in:
// EBX)
static void FX_RegisterSystemPart(X86Context& c) {
    c.ebx = c.ebx + 1u;  // 00234500 inc ebx
    Push(c, 0x8u);  // 00234501 push 0x08
    Push(c, 0x4u);  // 00234503 push 0x04
    CallAt(c, 0x000B40D0, 0x0023450A);  // 00234505 call 0x000B40D0
    Push(c, 0x430D9C29u);  // 0023450A push 0x430D9C29
    CallAt(c, 0x000B4130, 0x00234514);  // 0023450F call 0x000B4130
    Push(c, 0x233C30u);  // 00234514 push 0x233C30
    CallAt(c, 0x000B4160, 0x0023451E);  // 00234519 call 0x000B4160
    c.edx = c.esp + 0x28u;  // 0023451E lea edx, [esp+0x28]
    Push(c, c.edx);  // 00234522 push edx
    W32(c.esp + 0x2Cu, 0x230E40u);  // 00234523 mov dword ptr [esp+0x2C], 0x230E40
    W32(c.esp + 0x30u, 0x22CEC0u);  // 0023452B mov dword ptr [esp+0x30], 0x22CEC0
    CallAt(c, 0x000B2FF0, 0x00234538);  // 00234533 call 0x000B2FF0
    c.eax = R32(0x988780u);  // 00234538 mov eax, [0x00988780]
    c.esp = c.esp + 0x28u;  // 0023453D add esp, 0x28
    if (int32_t(c.eax) < int32_t(0x20u)) {  // 00234543 jnl 0x00234556
        W32(c.eax * 4 + 0x988784u, 0x225370u);  // 00234545 mov dword ptr [eax*4+0x988784], 0x225370
        W32(0x988780u, R32(0x988780u) + 1u);  // 00234550 inc [0x00988780]
    }
    c.esp = c.esp + 0x3Cu;  // 00234556 add esp, 0x3C
    return Ret(c);  // 00234559 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00234500) { decomp::exact::FX_RegisterSystemPart(ctx); }
namespace decomp::exact {
// FX_ResetParticleSystemThunk1 (00234B10): a jump to FX_ResetParticleSystem
static void FX_ResetParticleSystemThunk1(X86Context& c) {
    return Jump(c, 0x00094170);  // 00234B10 jmp 0x00094170
}
}  // namespace decomp::exact
DECOMP_FUNC(00234B10) { decomp::exact::FX_ResetParticleSystemThunk1(ctx); }
DECOMP_FUNC(00238300) { decomp::Color_PackFloat4(ctx); }
DECOMP_FUNC(0023B3E0) { decomp::Res_Construct_23B3E0(ctx); }
DECOMP_FUNC(0023B6C0) { decomp::FX_ResetParticleSystemThunk2(ctx); }
namespace decomp::exact {
// FX_FreeEffectListThunk (0023C2D0): a jump to FX_FreeEffectList
static void FX_FreeEffectListThunk(X86Context& c) {
    return Jump(c, 0x0023B7B0);  // 0023C2D0 jmp 0x0023B7B0
}
}  // namespace decomp::exact
DECOMP_FUNC(0023C2D0) { decomp::exact::FX_FreeEffectListThunk(ctx); }
namespace decomp::exact {
// FX_Restart (0023C2E0): the effect pool set up again, the effects cleared, the particle system reset and the effect
// lights freed
static void FX_Restart(X86Context& c) {
    CallAt(c, 0x0023B800, 0x0023C2E5);  // 0023C2E0 call 0x0023B800
    CallAt(c, 0x0023B6D0, 0x0023C2EA);  // 0023C2E5 call 0x0023B6D0
    CallAt(c, 0x00094170, 0x0023C2EF);  // 0023C2EA call 0x00094170
    return Jump(c, 0x00236AA0);  // 0023C2EF jmp 0x00236AA0
}
}  // namespace decomp::exact
DECOMP_FUNC(0023C2E0) { decomp::exact::FX_Restart(ctx); }
DECOMP_FUNC(00247150) { decomp::FX_NewTagOrigin(ctx); }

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

// FX_ScaleEmitterParam (002930C0): when the effect (ecx+0x2C) has a system, the named emitter's parameter
// (FxSystem_FindEmitterByName, FxSystem_GetEmitterParam) multiplied by the second argument and set back (ret 8) (in:
// ECX)
void FX_ScaleEmitterParam(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.ecx;
    c.eax = R32(c.edi + 0x2Cu);
    if (c.eax == 0) goto loc_0029310B;
    c.ecx = R32(c.eax + 0x4u);
    if (c.ecx == 0) goto loc_0029310B;
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.eax);
    CallAt(c, 0x00094810, 0x002930DC);
    c.esi = c.eax;
    if (int32_t(c.esi) >= 0) {
        c.ecx = R32(c.edi + 0x2Cu);
        c.ecx = R32(c.ecx + 0x4u);
        Push(c, c.esi);
        CallAt(c, 0x00094960, 0x002930EE);
        FstpF_qcom_small6(c, c.esp + 0xCu);
        x87_push(c, double(F(c.esp + 0xCu)));
        c.edx = R32(c.edi + 0x2Cu);
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST_qcom_small6(c, 0); ST_qcom_small6(c, 0) = x87_prec(c, (d * s)); }
        Push(c, c.ecx);
        c.ecx = R32(c.edx + 0x4u);
        FstpF_qcom_small6(c, c.esp);
        Push(c, c.esi);
        CallAt(c, 0x00094920, 0x0029310A);
    }
    c.esi = Pop(c);
loc_0029310B:
    c.edi = Pop(c);
    return Ret(c, 0x8);
}

// Res_Destruct_2966C0 (002966C0): the vtable set to 0x837618, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_2966C0(X86Context& c) {
    W32(c.ecx, 0x837618u);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_2966D0 (002966D0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x837650; returned (in: EDX)
void Res_Construct_2966D0(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(c.edx, 0x837650u);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// HeapRes_Destruct (00296710): the block of a heap resource (+4) freed, vtables 0x8376C4 then 0x83760C set (in: ECX)
void HeapRes_Destruct(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.eax);
    W32(c.esi, 0x8376C4u);
    CallAt(c, 0x000428D0, 0x00296722);
    c.esp = c.esp + 0x4u;
    W32(c.esi, 0x83760Cu);
    c.esi = Pop(c);
    return Ret(c);
}

// HeapRes_Construct (00296730): a heap resource (esi, vtable 0x8376C4) given a 1 MB block (0x42C10) and its heap set
// up over it (Heap_Init); returned (in: ESI)
void HeapRes_Construct(X86Context& c) {
    Push(c, 0x100000u);
    W32(c.esi, 0x8376C4u);
    CallAt(c, 0x00042C10, 0x00296740);
    Push(c, 0x0u);
    c.ecx = c.eax + 0x100000u;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.edx = c.esi + 0x8u;
    Push(c, c.edx);
    W32(c.esi + 0x4u, c.eax);
    CallAt(c, 0x00042470, 0x00296756);
    c.esp = c.esp + 0x14u;
    c.eax = c.esi;
    return Ret(c);
}

// FX_StopEffectById_95F5B4 (00298DA0): FX_StopEffectById of the effects at 0x95F5B4
void FX_StopEffectById_95F5B4(X86Context& c) {
    c.ecx = R32(0x95F5B4u);
    return Jump(c, 0x00296AB0);
}

}  // namespace
}  // namespace
DECOMP_FUNC(002930C0) { decomp::FX_ScaleEmitterParam(ctx); }
DECOMP_FUNC(002966C0) { decomp::Res_Destruct_2966C0(ctx); }
DECOMP_FUNC(002966D0) { decomp::Res_Construct_2966D0(ctx); }
DECOMP_FUNC(00296710) { decomp::HeapRes_Destruct(ctx); }
DECOMP_FUNC(00296730) { decomp::HeapRes_Construct(ctx); }
DECOMP_FUNC(00298DA0) { decomp::FX_StopEffectById_95F5B4(ctx); }
namespace decomp::exact {
// ShakeRumble_StartByRange (0029E120): a rumble started (ShakeRumble_Start) with a scale for xmm2 in the range
// xmm1..xmm0: 1, 0 or 1 - the fraction; esi returned (ret 4) (in: XMM2, XMM0, ESI)
static void ShakeRumble_StartByRange(X86Context& c) {
    Push(c, c.ecx);  // 0029E120 push ecx
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) {  // 0029E124 jb 0x0029E148
        LoadSS(c, 0, R32(0x83EB20u));  // 0029E126 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp, c.xmm[0].u[0]);  // 0029E12E movss [esp], xmm0
        c.eax = R32(c.esp);  // 0029E133 mov eax, [esp]
        Push(c, c.eax);  // 0029E136 push eax
        Push(c, c.esi);  // 0029E137 push esi
        Push(c, c.ecx);  // 0029E138 push ecx
        c.ecx = R32(c.esp + 0x14u);  // 0029E139 mov ecx, [esp+0x14]
        CallAt(c, 0x0029B1F0, 0x0029E142);  // 0029E13D call 0x0029B1F0
        c.eax = c.esi;  // 0029E142 mov eax, esi
        c.ecx = Pop(c);  // 0029E144 pop ecx
        return Ret(c, 0x4);  // 0029E145 ret 0x04
    }
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 0029E14B jb 0x0029E16A
        c.xmm[0] = X86Xmm{};  // 0029E14D xorps xmm0, xmm0
        W32(c.esp, c.xmm[0].u[0]);  // 0029E150 movss [esp], xmm0
        c.eax = R32(c.esp);  // 0029E155 mov eax, [esp]
        Push(c, c.eax);  // 0029E158 push eax
        Push(c, c.esi);  // 0029E159 push esi
        Push(c, c.ecx);  // 0029E15A push ecx
        c.ecx = R32(c.esp + 0x14u);  // 0029E15B mov ecx, [esp+0x14]
        CallAt(c, 0x0029B1F0, 0x0029E164);  // 0029E15F call 0x0029B1F0
        c.eax = c.esi;  // 0029E164 mov eax, esi
        c.ecx = Pop(c);  // 0029E166 pop ecx
        return Ret(c, 0x4);  // 0029E167 ret 0x04
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0029E16A subss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0029E16E subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0029E172 divss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 0029E176 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0029E17E subss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 0029E182 movss [esp], xmm1
    c.eax = R32(c.esp);  // 0029E187 mov eax, [esp]
    Push(c, c.eax);  // 0029E18A push eax
    Push(c, c.esi);  // 0029E18B push esi
    Push(c, c.ecx);  // 0029E18C push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0029E18D mov ecx, [esp+0x14]
    CallAt(c, 0x0029B1F0, 0x0029E196);  // 0029E191 call 0x0029B1F0
    c.eax = c.esi;  // 0029E196 mov eax, esi
    c.ecx = Pop(c);  // 0029E198 pop ecx
    return Ret(c, 0x4);  // 0029E199 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E120) { decomp::exact::ShakeRumble_StartByRange(ctx); }

// ---- from scr_misc_api.cpp ----
// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// FX_IsActive (002FD630): whether an effect (FX_IsEffectActive in the list [0x95f5b4]) is still playing
void FX_IsActive(X86Context& c) {
    Push(c, c.esi);  // 002FD630 push esi
    c.esi = R32(0x95F5B4u);  // 002FD631 mov esi, [0x0095F5B4]
    Push(c, c.edi);  // 002FD637 push edi
    c.edi = R32(c.esp + 0xCu);  // 002FD638 mov edi, [esp+0x0C]
    CallAt(c, 0x00299150, 0x002FD641);  // 002FD63C call 0x00299150
    c.edi = Pop(c);  // 002FD641 pop edi
    c.esi = Pop(c);  // 002FD642 pop esi
    return Ret(c);  // 002FD643 ret
}
}  // namespace
DECOMP_FUNC(002FD630) { decomp::FX_IsActive(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exit frees of the effect lists.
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

// AtExit_FxEffectList (00379C60): at exit: the effect list 0x988CE8 freed (Mem_AlignedFree) and cleared
void AtExit_FxEffectList(X86Context& c) {
    c.eax = R32(0x988CE8u);  // 00379C60 mov eax, [0x00988CE8]
    if (c.eax != 0) {  // 00379C67 jz 0x00379C7C
        Push(c, c.eax);  // 00379C69 push eax
        CallAt(c, 0x000939B0, 0x00379C6F);  // 00379C6A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379C6F add esp, 0x04
        W32(0x988CE8u, 0x0u);  // 00379C72 mov dword ptr [0x00988CE8], 0x00
    }
    return Ret(c);  // 00379C7C ret
}

// AtExit_FxEffectPool (00379C80): at exit: the effect pool 0x988804 freed (Mem_AlignedFree) and cleared
void AtExit_FxEffectPool(X86Context& c) {
    c.eax = R32(0x988804u);  // 00379C80 mov eax, [0x00988804]
    if (c.eax != 0) {  // 00379C87 jz 0x00379C9C
        Push(c, c.eax);  // 00379C89 push eax
        CallAt(c, 0x000939B0, 0x00379C8F);  // 00379C8A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379C8F add esp, 0x04
        W32(0x988804u, 0x0u);  // 00379C92 mov dword ptr [0x00988804], 0x00
    }
    return Ret(c);  // 00379C9C ret
}

// AtExit_FreeAligned_988714 (00379CA0): at exit: the effect light list 0x988714 freed (Mem_AlignedFree) and cleared
void AtExit_FreeAligned_988714(X86Context& c) {
    c.eax = R32(0x988714u);  // 00379CA0 mov eax, [0x00988714]
    if (c.eax != 0) {  // 00379CA7 jz 0x00379CBC
        Push(c, c.eax);  // 00379CA9 push eax
        CallAt(c, 0x000939B0, 0x00379CAF);  // 00379CAA call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379CAF add esp, 0x04
        W32(0x988714u, 0x0u);  // 00379CB2 mov dword ptr [0x00988714], 0x00
    }
    return Ret(c);  // 00379CBC ret
}
}  // namespace decomp

DECOMP_FUNC(00379C60) { decomp::AtExit_FxEffectList(ctx); }
DECOMP_FUNC(00379C80) { decomp::AtExit_FxEffectPool(ctx); }
DECOMP_FUNC(00379CA0) { decomp::AtExit_FreeAligned_988714(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: the at-exits of the effect tables' script strings.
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

// AtExit_FxScriptStrings_970844 (00379A50): at exit: the two effect tables before 0x9717E0 (0xF9C bytes each): their 15 script strings released (vector_call_iterator with ScriptString_Release)
void AtExit_FxScriptStrings_970844(X86Context& c) {
    Push(c, c.esi);  // 00379A50 push esi
    Push(c, c.edi);  // 00379A51 push edi
    c.esi = 0x9717E0u;  // 00379A52 mov esi, 0x9717E0
    c.edi = 0x2u;  // 00379A57 mov edi, 0x02
    c.esp = c.esp;  // 00379A5C lea esp, [esp]
loc_00379A60:
    Push(c, 0x11D640u);  // 00379A60 push 0x11D640
    Push(c, 0xFu);  // 00379A65 push 0x0F
    Push(c, 0x4u);  // 00379A67 push 0x04
    c.esi = c.esi - 0xF9Cu;  // 00379A69 sub esi, 0xF9C
    Push(c, c.esi);  // 00379A6F push esi
    CallAt(c, 0x00011280, 0x00379A75);  // 00379A70 call 0x00011280
    c.edi = c.edi - 1u;  // 00379A75 dec edi
    if (c.edi != 0) goto loc_00379A60;  // 00379A76 jnz 0x00379A60
    c.edi = Pop(c);  // 00379A78 pop edi
    c.esi = Pop(c);  // 00379A79 pop esi
    return Ret(c);  // 00379A7A ret
}

// AtExit_FxScriptStrings_9718a0 (00379A80): at exit: the two 0x60-byte records before 0x971900: their 15 script strings released
void AtExit_FxScriptStrings_9718a0(X86Context& c) {
    Push(c, c.esi);  // 00379A80 push esi
    Push(c, c.edi);  // 00379A81 push edi
    c.esi = 0x971900u;  // 00379A82 mov esi, 0x971900
    c.edi = 0x2u;  // 00379A87 mov edi, 0x02
    c.esp = c.esp;  // 00379A8C lea esp, [esp]
loc_00379A90:
    Push(c, 0x11D640u);  // 00379A90 push 0x11D640
    Push(c, 0xFu);  // 00379A95 push 0x0F
    Push(c, 0x4u);  // 00379A97 push 0x04
    c.esi = c.esi - 0x60u;  // 00379A99 sub esi, 0x60
    Push(c, c.esi);  // 00379A9C push esi
    CallAt(c, 0x00011280, 0x00379AA2);  // 00379A9D call 0x00011280
    c.edi = c.edi - 1u;  // 00379AA2 dec edi
    if (c.edi != 0) goto loc_00379A90;  // 00379AA3 jnz 0x00379A90
    c.edi = Pop(c);  // 00379AA5 pop edi
    c.esi = Pop(c);  // 00379AA6 pop esi
    return Ret(c);  // 00379AA7 ret
}

// AtExit_FxScriptStrings_96e90c (00379AB0): at exit: the two effect tables before 0x96F8A8 (0xF9C bytes each): their 15 script strings released
void AtExit_FxScriptStrings_96e90c(X86Context& c) {
    Push(c, c.esi);  // 00379AB0 push esi
    Push(c, c.edi);  // 00379AB1 push edi
    c.esi = 0x96F8A8u;  // 00379AB2 mov esi, 0x96F8A8
    c.edi = 0x2u;  // 00379AB7 mov edi, 0x02
    c.esp = c.esp;  // 00379ABC lea esp, [esp]
loc_00379AC0:
    Push(c, 0x11D640u);  // 00379AC0 push 0x11D640
    Push(c, 0xFu);  // 00379AC5 push 0x0F
    Push(c, 0x4u);  // 00379AC7 push 0x04
    c.esi = c.esi - 0xF9Cu;  // 00379AC9 sub esi, 0xF9C
    Push(c, c.esi);  // 00379ACF push esi
    CallAt(c, 0x00011280, 0x00379AD5);  // 00379AD0 call 0x00011280
    c.edi = c.edi - 1u;  // 00379AD5 dec edi
    if (c.edi != 0) goto loc_00379AC0;  // 00379AD6 jnz 0x00379AC0
    c.edi = Pop(c);  // 00379AD8 pop edi
    c.esi = Pop(c);  // 00379AD9 pop esi
    return Ret(c);  // 00379ADA ret
}

// AtExit_FxScriptStrings_971970 (00379AE0): at exit: the two 0x60-byte records before 0x9719D0: their 15 script strings released
void AtExit_FxScriptStrings_971970(X86Context& c) {
    Push(c, c.esi);  // 00379AE0 push esi
    Push(c, c.edi);  // 00379AE1 push edi
    c.esi = 0x9719D0u;  // 00379AE2 mov esi, 0x9719D0
    c.edi = 0x2u;  // 00379AE7 mov edi, 0x02
    c.esp = c.esp;  // 00379AEC lea esp, [esp]
loc_00379AF0:
    Push(c, 0x11D640u);  // 00379AF0 push 0x11D640
    Push(c, 0xFu);  // 00379AF5 push 0x0F
    Push(c, 0x4u);  // 00379AF7 push 0x04
    c.esi = c.esi - 0x60u;  // 00379AF9 sub esi, 0x60
    Push(c, c.esi);  // 00379AFC push esi
    CallAt(c, 0x00011280, 0x00379B02);  // 00379AFD call 0x00011280
    c.edi = c.edi - 1u;  // 00379B02 dec edi
    if (c.edi != 0) goto loc_00379AF0;  // 00379B03 jnz 0x00379AF0
    c.edi = Pop(c);  // 00379B05 pop edi
    c.esi = Pop(c);  // 00379B06 pop esi
    return Ret(c);  // 00379B07 ret
}
}  // namespace decomp

DECOMP_FUNC(00379A50) { decomp::AtExit_FxScriptStrings_970844(ctx); }
DECOMP_FUNC(00379A80) { decomp::AtExit_FxScriptStrings_9718a0(ctx); }
DECOMP_FUNC(00379AB0) { decomp::AtExit_FxScriptStrings_96e90c(ctx); }
DECOMP_FUNC(00379AE0) { decomp::AtExit_FxScriptStrings_971970(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: effect updates, effect name tables and the rumble reset.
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

// FX_ClearScriptStringTables (00293450): clears the script strings and counts of the four effect name tables (15 entries per record)
void FX_ClearScriptStringTables(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00293450 sub esp, 0x0C
    Push(c, c.ebx);  // 00293453 push ebx
    Push(c, c.ebp);  // 00293454 push ebp
    Push(c, c.esi);  // 00293455 push esi
    Push(c, c.edi);  // 00293456 push edi
    c.edi = 0u;  // 00293457 xor edi, edi
    c.esi = 0u;  // 00293459 xor esi, esi
    W32(c.esp + 0x14u, c.edi);  // 0029345B mov [esp+0x14], edi
    W32(c.esp + 0x10u, c.esi);  // 0029345F mov [esp+0x10], esi
    goto loc_00293470;  // 00293463 jmp 0x00293470
loc_00293465:
    c.esi = R32(c.esp + 0x10u);  // 00293465 mov esi, [esp+0x10]
    c.edi = R32(c.esp + 0x14u);  // 00293469 mov edi, [esp+0x14]
    c.ecx = c.ecx;  // 0029346D lea ecx, [ecx]
loc_00293470:
    c.ebx = c.esi;  // 00293470 mov ebx, esi
    c.ebp = c.edi;  // 00293472 mov ebp, edi
    W32(c.esp + 0x18u, 0xFu);  // 00293474 mov dword ptr [esp+0x18], 0x0F
    c.esp = c.esp;  // 0029347C lea esp, [esp]
loc_00293480:
    c.ecx = c.esi + 0x96F8A8u;  // 00293480 lea ecx, [esi+0x96F8A8]
    CallAt(c, 0x0011D660, 0x0029348B);  // 00293486 call 0x0011D660
    c.ecx = c.esi + 0x96D970u;  // 0029348B lea ecx, [esi+0x96D970]
    W16(c.ebx + 0x970820u, uint16_t(0x0u));  // 00293491 mov word ptr [ebx+0x970820], 0x00
    CallAt(c, 0x0011D660, 0x0029349F);  // 0029349A call 0x0011D660
    c.ecx = c.edi + 0x971840u;  // 0029349F lea ecx, [edi+0x971840]
    W16(c.ebx + 0x96E8E8u, uint16_t(0x0u));  // 002934A5 mov word ptr [ebx+0x96E8E8], 0x00
    CallAt(c, 0x0011D660, 0x002934B3);  // 002934AE call 0x0011D660
    c.ecx = c.edi + 0x971910u;  // 002934B3 lea ecx, [edi+0x971910]
    W16(c.ebp + 0x97187Cu, uint16_t(0x0u));  // 002934B9 mov word ptr [ebp+0x97187C], 0x00
    CallAt(c, 0x0011D660, 0x002934C7);  // 002934C2 call 0x0011D660
    c.eax = R32(c.esp + 0x18u);  // 002934C7 mov eax, [esp+0x18]
    W16(c.ebp + 0x97194Cu, uint16_t(0x0u));  // 002934CB mov word ptr [ebp+0x97194C], 0x00
    c.esi = c.esi + 0x4u;  // 002934D4 add esi, 0x04
    c.edi = c.edi + 0x4u;  // 002934D7 add edi, 0x04
    c.ebx = c.ebx + 0x2u;  // 002934DA add ebx, 0x02
    c.ebp = c.ebp + 0x2u;  // 002934DD add ebp, 0x02
    c.eax = c.eax - 1u;  // 002934E0 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 002934E1 mov [esp+0x18], eax
    if (ua != 0) goto loc_00293480;  // 002934E5 jnz 0x00293480
    c.eax = R32(c.esp + 0x10u);  // 002934E7 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 002934EB mov ecx, [esp+0x14]
    c.edx = 0u;  // 002934EF xor edx, edx
    W32(c.eax + 0x970840u, c.edx);  // 002934F1 mov [eax+0x970840], edx
    W32(c.eax + 0x96E908u, c.edx);  // 002934F7 mov [eax+0x96E908], edx
    c.eax = c.eax + 0xF9Cu;  // 002934FD add eax, 0xF9C
    W32(c.ecx + 0x97189Cu, c.edx);  // 00293502 mov [ecx+0x97189C], edx
    W32(c.ecx + 0x97196Cu, c.edx);  // 00293508 mov [ecx+0x97196C], edx
    c.ecx = c.ecx + 0x60u;  // 0029350E add ecx, 0x60
    ua = c.eax; ub = 0x1F38u;
    W32(c.esp + 0x10u, c.eax);  // 00293516 mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.ecx);  // 0029351A mov [esp+0x14], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00293465;  // 0029351E jl 0x00293465
    c.edi = Pop(c);  // 00293524 pop edi
    c.esi = Pop(c);  // 00293525 pop esi
    c.ebp = Pop(c);  // 00293526 pop ebp
    c.ebx = Pop(c);  // 00293527 pop ebx
    c.esp = c.esp + 0xCu;  // 00293528 add esp, 0x0C
    return Ret(c);  // 0029352B ret
}

// Rumble_ResetAll (00298B20): empties the two rumble lists and turns off the rumble motor of each pad
void Rumble_ResetAll(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00298B20 push ecx
    Push(c, c.ebx);  // 00298B21 push ebx
    Push(c, c.ebp);  // 00298B22 push ebp
    Push(c, c.esi);  // 00298B23 push esi
    c.esi = c.eax;  // 00298B24 mov esi, eax
    c.ebx = 0u;  // 00298B26 xor ebx, ebx
    Push(c, c.edi);  // 00298B28 push edi
    c.esi = c.esi + 0x8u;  // 00298B29 add esi, 0x08
    c.ebp = 0x2u;  // 00298B2C mov ebp, 0x02
loc_00298B31:
    c.eax = R32(c.esi);  // 00298B31 mov eax, [esi]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00298B35 mov byte ptr [esp+0x10], 0x00
    c.edi = c.esi + 0x4u;  // 00298B3A lea edi, [esi+0x04]
    if (ua != 0) {  // 00298B3D jz 0x00298B43
        c.ecx = R32(c.eax);  // 00298B3F mov ecx, [eax]
        goto loc_00298B45;  // 00298B41 jmp 0x00298B45
    }
    c.ecx = 0u;  // 00298B43 xor ecx, ecx
loc_00298B45:
    if (c.eax == c.edi) {  // 00298B47 jnz 0x00298B4D
        c.ecx = 0u;  // 00298B49 xor ecx, ecx
        c.eax = 0u;  // 00298B4B xor eax, eax
    }
    c.edx = R32(c.esp + 0x10u);  // 00298B4D mov edx, [esp+0x10]
    Push(c, c.edx);  // 00298B51 push edx
    Push(c, c.ebx);  // 00298B52 push ebx
    Push(c, c.edi);  // 00298B53 push edi
    Push(c, c.ecx);  // 00298B54 push ecx
    Push(c, c.eax);  // 00298B55 push eax
    CallAt(c, 0x000248F0, 0x00298B5B);  // 00298B56 call 0x000248F0
    W32(c.esi, c.edi);  // 00298B5B mov [esi], edi
    W32(c.esi + 0x8u, c.esi);  // 00298B5D mov [esi+0x08], esi
    W32(c.esi - 0x4u, 0x0u);  // 00298B60 mov dword ptr [esi-0x04], 0x00
    c.esp = c.esp + 0x14u;  // 00298B67 add esp, 0x14
    c.esi = c.esi + 0x10u;  // 00298B6A add esi, 0x10
    c.ebp = c.ebp - 1u;  // 00298B6D dec ebp
    if (c.ebp != 0) goto loc_00298B31;  // 00298B6E jnz 0x00298B31
    c.eax = R32(0x8DCF18u);  // 00298B70 mov eax, [0x008DCF18]
    c.esi = 0u;  // 00298B75 xor esi, esi
loc_00298B77:
    if (c.eax != 0xFFFFFFFFu) {  // 00298B7A jz 0x00298B91
        Push(c, 0x0u);  // 00298B7C push 0x00
        Push(c, c.esi);  // 00298B7E push esi
        Push(c, c.eax);  // 00298B7F push eax
        CallAt(c, 0x00055E40, 0x00298B85);  // 00298B80 call 0x00055E40
        c.ecx = c.eax;  // 00298B85 mov ecx, eax
        CallAt(c, 0x00056A30, 0x00298B8C);  // 00298B87 call 0x00056A30
        c.eax = R32(0x8DCF18u);  // 00298B8C mov eax, [0x008DCF18]
    }
    c.esi = c.esi + 1u;  // 00298B91 inc esi
    if (int32_t(c.esi) < int32_t(0x2u)) goto loc_00298B77;  // 00298B95 jl 0x00298B77
    c.edi = Pop(c);  // 00298B97 pop edi
    c.esi = Pop(c);  // 00298B98 pop esi
    c.ebp = Pop(c);  // 00298B99 pop ebp
    c.ebx = Pop(c);  // 00298B9A pop ebx
    c.ecx = Pop(c);  // 00298B9B pop ecx
    return Ret(c);  // 00298B9C ret
}

// FX_UpdateEffects (002A5980): updates each active effect, freeing finished ones and spawning queued ones
void FX_UpdateEffects(X86Context& c) {
    Push(c, c.ebx);  // 002A5980 push ebx
    Push(c, c.ebp);  // 002A5981 push ebp
    Push(c, c.esi);  // 002A5982 push esi
    Push(c, c.edi);  // 002A5983 push edi
    c.edi = c.eax;  // 002A5984 mov edi, eax
    c.eax = R32(c.esp + 0x14u);  // 002A5986 mov eax, [esp+0x14]
    Push(c, c.eax);  // 002A598A push eax
    CallAt(c, 0x00296C00, 0x002A5990);  // 002A598B call 0x00296C00
    c.eax = R32(c.edi);  // 002A5990 mov eax, [edi]
    c.ebp = 0u;  // 002A5992 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_002A59F1;  // 002A5996 jbe 0x002A59F1
    c.esi = c.edi + 0x4u;  // 002A5998 lea esi, [edi+0x04]
    goto loc_002A59A0;  // 002A599B jmp 0x002A59A0
loc_002A59A0:
    c.ecx = R32(c.esp + 0x14u);  // 002A59A0 mov ecx, [esp+0x14]
    c.ebx = R32(c.esi);  // 002A59A4 mov ebx, [esi]
    Push(c, c.ecx);  // 002A59A6 push ecx
    CallAt(c, 0x0029B8F0, 0x002A59AC);  // 002A59A7 call 0x0029B8F0
    c.ebx = R32(c.esi);  // 002A59AC mov ebx, [esi]
    c.edx = R32(c.ebx + 0x50u);  // 002A59AE mov edx, [ebx+0x50]
    c.edx = c.edx >> 1u;  // 002A59B1 shr edx, 0x01
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_002A59E7;  // 002A59B6 jnz 0x002A59E7
    if (R32(c.ebx) != 0x0u) goto loc_002A59E7;  // 002A59BB jnz 0x002A59E7
    if (c.ebx != 0) {  // 002A59BF jz 0x002A59D3
        Push(c, c.ebx);  // 002A59C1 push ebx
        CallAt(c, 0x00296D10, 0x002A59C7);  // 002A59C2 call 0x00296D10
        c.ecx = R32(0x95F5BCu);  // 002A59C7 mov ecx, [0x0095F5BC]
        Push(c, c.ebx);  // 002A59CD push ebx
        CallAt(c, 0x00044910, 0x002A59D3);  // 002A59CE call 0x00044910
    }
    c.eax = R32(c.edi);  // 002A59D3 mov eax, [edi]
    c.ecx = R32(c.edi + c.eax * 4);  // 002A59D5 mov ecx, [edi+eax*4]
    W32(c.esi, c.ecx);  // 002A59D8 mov [esi], ecx
    c.eax = R32(c.edi);  // 002A59DA mov eax, [edi]
    if (c.eax != 0) {  // 002A59DE jz 0x002A59E3
        c.eax = c.eax - 1u;  // 002A59E0 dec eax
        W32(c.edi, c.eax);  // 002A59E1 mov [edi], eax
    }
    c.ebp = c.ebp - 1u;  // 002A59E3 dec ebp
    c.esi = c.esi - 0x4u;  // 002A59E4 sub esi, 0x04
loc_002A59E7:
    c.eax = R32(c.edi);  // 002A59E7 mov eax, [edi]
    c.ebp = c.ebp + 1u;  // 002A59E9 inc ebp
    c.esi = c.esi + 0x4u;  // 002A59EA add esi, 0x04
    if (c.ebp < c.eax) goto loc_002A59A0;  // 002A59EF jb 0x002A59A0
loc_002A59F1:
    c.eax = R32(c.edi + 0x910u);  // 002A59F1 mov eax, [edi+0x910]
    c.esi = 0u;  // 002A59F7 xor esi, esi
    if (c.eax <= c.esi) goto loc_002A5A2B;  // 002A59FB jbe 0x002A5A2B
    c.ebx = c.edi + 0x920u;  // 002A59FD lea ebx, [edi+0x920]
loc_002A5A03:
    Push(c, c.ebx);  // 002A5A03 push ebx
    CallAt(c, 0x002A5810, 0x002A5A09);  // 002A5A04 call 0x002A5810
    c.eax = R32(c.edi + 0x910u);  // 002A5A09 mov eax, [edi+0x910]
    c.esi = c.esi + 1u;  // 002A5A0F inc esi
    c.ebx = c.ebx + 0x210u;  // 002A5A10 add ebx, 0x210
    if (c.esi < c.eax) goto loc_002A5A03;  // 002A5A18 jb 0x002A5A03
    W32(c.edi + 0x910u, 0x0u);  // 002A5A1A mov dword ptr [edi+0x910], 0x00
    c.edi = Pop(c);  // 002A5A24 pop edi
    c.esi = Pop(c);  // 002A5A25 pop esi
    c.ebp = Pop(c);  // 002A5A26 pop ebp
    c.ebx = Pop(c);  // 002A5A27 pop ebx
    return Ret(c, 0x4);  // 002A5A28 ret 0x04
loc_002A5A2B:
    W32(c.edi + 0x910u, c.esi);  // 002A5A2B mov [edi+0x910], esi
    c.edi = Pop(c);  // 002A5A31 pop edi
    c.esi = Pop(c);  // 002A5A32 pop esi
    c.ebp = Pop(c);  // 002A5A33 pop ebp
    c.ebx = Pop(c);  // 002A5A34 pop ebx
    return Ret(c, 0x4);  // 002A5A35 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(00293450) { decomp::FX_ClearScriptStringTables(ctx); }
DECOMP_FUNC(00298B20) { decomp::Rumble_ResetAll(ctx); }
DECOMP_FUNC(002A5980) { decomp::FX_UpdateEffects(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: the shake and rumble component.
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

// FxShakeRumbleComponent_Update (002A3570): an effect's shake and rumble: the camera shake and pad rumble by the falloff with distance
void FxShakeRumbleComponent_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002A3570 movss xmm0, dword ptr [esp+0x04]
    c.esp = c.esp - 0x40u;  // 002A3576 sub esp, 0x40
    Push(c, c.edi);  // 002A3579 push edi
    c.edi = c.ecx;  // 002A357A mov edi, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x24u);  // 002A357C addss xmm0, [edi+0x24]
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 002A3581 movss xmm1, dword ptr [edi+0x20]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 002A3589 movss [edi+0x24], xmm0
    if (fa > fb) goto loc_002A371F;  // 002A358E jnbe 0x002A371F
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Au)));  // 002A3594 mov al, byte ptr [edi+0x2A]
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 002A3597 shr al, 0x01
    ua = (c.eax & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 002A359B push esi
    c.esi = c.edi;  // 002A359C mov esi, edi
    if ((ua & ub) != 0) goto loc_002A36C4;  // 002A359E jnz 0x002A36C4
    W8(c.edi + 0x2Au, uint8_t(uint32_t(R8(c.edi + 0x2Au)) | 0x2u));  // 002A35A4 or byte ptr [edi+0x2A], 0x02
    CallAt(c, 0x002A22D0, 0x002A35AD);  // 002A35A8 call 0x002A22D0
    LoadSS(c, 2, R32(c.edi + 0x30u));  // 002A35AD movss xmm2, dword ptr [edi+0x30]
    c.xmm[1] = X86Xmm{};  // 002A35B2 xorps xmm1, xmm1
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002A35B8 movss [esp+0x4C], xmm0
    if (!(fa > fb)) goto loc_002A3616;  // 002A35BE jbe 0x002A3616
    LoadSS(c, 2, R32(c.edi + 0x34u));  // 002A35C0 movss xmm2, dword ptr [edi+0x34]
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_002A3616;  // 002A35C8 jbe 0x002A3616
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002A3616;  // 002A35CD jbe 0x002A3616
    c.ecx = R32(c.edi + 0x38u);  // 002A35CF mov ecx, [edi+0x38]
    c.edx = R32(c.edi + 0x2Cu);  // 002A35D2 mov edx, [edi+0x2C]
    Push(c, c.ecx);  // 002A35D5 push ecx
    Push(c, c.edx);  // 002A35D6 push edx
    Push(c, 0x3F800000u);  // 002A35D7 push 0x3F800000
    Push(c, 0x0u);  // 002A35DC push 0x00
    Push(c, 0x1u);  // 002A35DE push 0x01
    Push(c, 0x964B80u);  // 002A35E0 push 0x964B80
    CallAt(c, 0x002C9620, 0x002A35EA);  // 002A35E5 call 0x002C9620
    ua = c.eax;
    W32(c.edi + 0x64u, c.eax);  // 002A35EC mov [edi+0x64], eax
    if (ua == 0) goto loc_002A3616;  // 002A35EF jz 0x002A3616
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 002A35F1 movss xmm1, dword ptr [esp+0x4C]
    LoadSS(c, 2, R32(c.edi + 0x30u));  // 002A35F7 movss xmm2, dword ptr [edi+0x30]
    LoadSS(c, 0, R32(c.edi + 0x34u));  // 002A35FC movss xmm0, dword ptr [edi+0x34]
    Push(c, c.ecx);  // 002A3601 push ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002A3602 mulss xmm2, xmm1
    c.ecx = c.eax;  // 002A3606 mov ecx, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002A3608 mulss xmm0, xmm1
    W32(c.esp, c.xmm[2].u[0]);  // 002A360C movss [esp], xmm2
    CallAt(c, 0x002AE740, 0x002A3616);  // 002A3611 call 0x002AE740
loc_002A3616:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x59u)));  // 002A3616 mov al, byte ptr [edi+0x59]
    if ((c.eax & 0xFF) == 0) goto loc_002A371E;  // 002A361B jz 0x002A371E
    c.esi = c.esp + 0x8u;  // 002A3621 lea esi, [esp+0x08]
    CallAt(c, 0x000146A0, 0x002A362A);  // 002A3625 call 0x000146A0
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x58u)));  // 002A362A mov al, byte ptr [edi+0x58]
    ua = (c.eax & 0xFF);
    LoadSS(c, 2, R32(0x83EB20u));  // 002A362F movss xmm2, dword ptr [0x0083EB20]
    c.xmm[1] = X86Xmm{};  // 002A3637 xorps xmm1, xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002A363A movss [esp+0x10], xmm2
    if (ua == 0) {  // 002A3640 jnz 0x002A3648
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002A3642 movss [esp+0x10], xmm1
    }
    LoadSS(c, 0, R32(c.edi + 0x4Cu));  // 002A3648 movss xmm0, dword ptr [edi+0x4C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002A364D movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edi + 0x3Cu));  // 002A3653 movss xmm0, dword ptr [edi+0x3C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002A365B jbe 0x002A3662
        c.xmm[0] = c.xmm[1];  // 002A365D movaps xmm0, xmm1
        goto loc_002A366A;  // 002A3660 jmp 0x002A366A
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_002A366A;  // 002A3665 jbe 0x002A366A
    c.xmm[0] = c.xmm[2];  // 002A3667 movaps xmm0, xmm2
loc_002A366A:
    c.eax = R32(0x95F5C4u);  // 002A366A mov eax, [0x0095F5C4]
    ua = c.eax;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002A3671 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4Cu));  // 002A3677 movss xmm0, dword ptr [edi+0x4C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002A367C movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.edi + 0x50u));  // 002A3682 movss xmm0, dword ptr [edi+0x50]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002A3687 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.edi + 0x54u));  // 002A368D movss xmm0, dword ptr [edi+0x54]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002A3692 movss [esp+0x3C], xmm0
    if (ua != 0) {  // 002A3698 jz 0x002A36B3
        c.ecx = R32(c.esp + 0x4Cu);  // 002A369A mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 002A369E push ecx
        c.edx = c.esp + 0x50u;  // 002A369F lea edx, [esp+0x50]
        Push(c, c.edx);  // 002A36A3 push edx
        Push(c, c.eax);  // 002A36A4 push eax
        c.ecx = c.esp + 0x14u;  // 002A36A5 lea ecx, [esp+0x14]
        CallAt(c, 0x0029B1F0, 0x002A36AE);  // 002A36A9 call 0x0029B1F0
        c.eax = R32(c.eax);  // 002A36AE mov eax, [eax]
        W32(c.edi + 0x60u, c.eax);  // 002A36B0 mov [edi+0x60], eax
    }
    c.eax = c.esp + 0x8u;  // 002A36B3 lea eax, [esp+0x08]
    CallAt(c, 0x00014710, 0x002A36BC);  // 002A36B7 call 0x00014710
    c.esi = Pop(c);  // 002A36BC pop esi
    c.edi = Pop(c);  // 002A36BD pop edi
    c.esp = c.esp + 0x40u;  // 002A36BE add esp, 0x40
    return Ret(c, 0x4);  // 002A36C1 ret 0x04
loc_002A36C4:
    CallAt(c, 0x002A22D0, 0x002A36C9);  // 002A36C4 call 0x002A22D0
    c.ecx = R32(c.edi + 0x64u);  // 002A36C9 mov ecx, [edi+0x64]
    if (c.ecx == 0) goto loc_002A370B;  // 002A36CE jz 0x002A370B
    LoadSS(c, 1, R32(c.edi + 0x34u));  // 002A36D0 movss xmm1, dword ptr [edi+0x34]
    c.xmm[3] = X86Xmm{};  // 002A36D5 xorps xmm3, xmm3
    LoadSS(c, 2, R32(c.edi + 0x30u));  // 002A36D8 movss xmm2, dword ptr [edi+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002A36DD mulss xmm1, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));  // 002A36E4 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002A36E8 mulss xmm2, xmm0
    if (EvenParity(ua & ub)) {  // 002A36EC jnp 0x002A36F8
        W32(c.ecx + 0x18u, c.xmm[1].u[0]);  // 002A36EE movss [ecx+0x18], xmm1
        W32(c.ecx + 0x28u, c.xmm[1].u[0]);  // 002A36F3 movss [ecx+0x28], xmm1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[3].f[0]));  // 002A36FB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A370B;  // 002A36FF jnp 0x002A370B
    W32(c.ecx + 0x14u, c.xmm[2].u[0]);  // 002A3701 movss [ecx+0x14], xmm2
    W32(c.ecx + 0x24u, c.xmm[2].u[0]);  // 002A3706 movss [ecx+0x24], xmm2
loc_002A370B:
    c.edx = R32(0x95F5C4u);  // 002A370B mov edx, [0x0095F5C4]
    if (c.edx == 0) goto loc_002A371E;  // 002A3713 jz 0x002A371E
    c.ecx = R32(c.edi + 0x60u);  // 002A3715 mov ecx, [edi+0x60]
    Push(c, c.ecx);  // 002A3718 push ecx
    CallAt(c, 0x00298BA0, 0x002A371E);  // 002A3719 call 0x00298BA0
loc_002A371E:
    c.esi = Pop(c);  // 002A371E pop esi
loc_002A371F:
    c.edi = Pop(c);  // 002A371F pop edi
    c.esp = c.esp + 0x40u;  // 002A3720 add esp, 0x40
    return Ret(c, 0x4);  // 002A3723 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(002A3570) { decomp::FxShakeRumbleComponent_Update(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: effect parameter choices.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ParamChoiceList_PickPerGroup (0029B320): picks one parameter choice in each group
void ParamChoiceList_PickPerGroup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x220u;  // 0029B320 sub esp, 0x220
    Push(c, c.esi);  // 0029B326 push esi
    c.esi = R32(c.esp + 0x228u);  // 0029B327 mov esi, [esp+0x228]
    c.eax = R32(c.esi);  // 0029B32E mov eax, [esi]
    if (c.eax == 0) goto loc_0029B616;  // 0029B332 jz 0x0029B616
    Push(c, c.ebp);  // 0029B338 push ebp
    c.ebp = 0u;  // 0029B339 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_0029B615;  // 0029B33D jbe 0x0029B615
    Push(c, c.ebx);  // 0029B343 push ebx
    c.esi = c.esi + 0x4u;  // 0029B344 add esi, 0x04
    Push(c, c.edi);  // 0029B347 push edi
    goto loc_0029B350;  // 0029B348 jmp 0x0029B350
loc_0029B350:
    c.edi = R32(c.esi);  // 0029B350 mov edi, [esi]
    c.ebx = 0x22u;  // 0029B352 mov ebx, 0x22
    CallAt(c, 0x00024940, 0x0029B35C);  // 0029B357 call 0x00024940
    if (c.eax != 0) {  // 0029B35E jz 0x0029B364
        c.eax = R32(c.eax);  // 0029B360 mov eax, [eax]
        goto loc_0029B366;  // 0029B362 jmp 0x0029B366
    }
    c.eax = 0u;  // 0029B364 xor eax, eax
loc_0029B366:
    if (c.eax != 0) {  // 0029B368 jz 0x0029B36F
        if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0029B38B;  // 0029B36D jnz 0x0029B38B
    }
    c.eax = R32(c.esp + 0x234u);  // 0029B36F mov eax, [esp+0x234]
    c.ecx = R32(c.eax);  // 0029B376 mov ecx, [eax]
    c.ebp = c.ebp + 1u;  // 0029B378 inc ebp
    c.esi = c.esi + 0x4u;  // 0029B379 add esi, 0x04
    if (c.ebp < c.ecx) goto loc_0029B350;  // 0029B37E jb 0x0029B350
    c.edi = Pop(c);  // 0029B380 pop edi
    c.ebx = Pop(c);  // 0029B381 pop ebx
    c.ebp = Pop(c);  // 0029B382 pop ebp
    c.esi = Pop(c);  // 0029B383 pop esi
    c.esp = c.esp + 0x220u;  // 0029B384 add esp, 0x220
    return Ret(c);  // 0029B38A ret
loc_0029B38B:
    c.edx = R32(c.esp + 0x234u);  // 0029B38B mov edx, [esp+0x234]
    c.ecx = 0x41u;  // 0029B392 mov ecx, 0x41
    c.esi = c.edx;  // 0029B397 mov esi, edx
    c.edi = c.esp + 0x28u;  // 0029B399 lea edi, [esp+0x28]
    x86_rep_movs(c, kernel::g_base, 4);  // 0029B39D rep movsd
    c.ecx = R32(c.esp + 0x28u);  // 0029B39F mov ecx, [esp+0x28]
    c.esi = 0u;  // 0029B3A3 xor esi, esi
    ua = c.ecx;
    W32(c.edx, 0x0u);  // 0029B3A7 mov dword ptr [edx], 0x00
    W32(c.esp + 0x20u, 0x0u);  // 0029B3AD mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0x1Cu, 0x0u);  // 0029B3B5 mov dword ptr [esp+0x1C], 0x00
    if (int32_t(ua) == 0) goto loc_0029B46A;  // 0029B3BD jbe 0x0029B46A
loc_0029B3C3:
    c.ebx = R32(c.esp + c.esi * 4 + 0x2Cu);  // 0029B3C3 mov ebx, [esp+esi*4+0x2C]
    c.edi = R32(c.ebx + 0x4u);  // 0029B3C7 mov edi, [ebx+0x04]
    c.ecx = uint32_t(R16(c.edi + 0x1Eu));  // 0029B3CA movzx ecx, word ptr [edi+0x1E]
    c.eax = 0u;  // 0029B3CE xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029B3EF;  // 0029B3D2 jbe 0x0029B3EF
    c.edx = R32(c.edi + 0x20u);  // 0029B3D4 mov edx, [edi+0x20]
loc_0029B3D7:
    c.ebp = R32(c.edx);  // 0029B3D7 mov ebp, [edx]
    if (uint32_t(R16(c.ebp)) == 0x22u) goto loc_0029B41F;  // 0029B3DE jz 0x0029B41F
    c.eax = c.eax + 1u;  // 0029B3E0 inc eax
    c.edx = c.edx + 0x4u;  // 0029B3E1 add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029B3D7;  // 0029B3E6 jb 0x0029B3D7
    c.edx = R32(c.esp + 0x234u);  // 0029B3E8 mov edx, [esp+0x234]
loc_0029B3EF:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029B3EF or eax, 0xFFFFFFFF
loc_0029B3F2:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029B3F2 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029B428;  // 0029B3F8 jz 0x0029B428
    c.ecx = R32(c.ebx);  // 0029B3FA mov ecx, [ebx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0029B3FC movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029B428;  // 0029B403 jz 0x0029B428
    c.edi = R32(c.edi + 0x20u);  // 0029B405 mov edi, [edi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 0029B408 movzx eax, ax
    c.eax = R32(c.edi + c.eax * 4);  // 0029B40B mov eax, [edi+eax*4]
    c.eax = R32(c.eax + 0x8u);  // 0029B40E mov eax, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 0029B411 movzx ecx, cx
    c.eax = c.eax + c.ecx * 4;  // 0029B414 lea eax, [eax+ecx*4]
    if (c.eax == 0) goto loc_0029B428;  // 0029B419 jz 0x0029B428
    c.eax = R32(c.eax);  // 0029B41B mov eax, [eax]
    goto loc_0029B42A;  // 0029B41D jmp 0x0029B42A
loc_0029B41F:
    c.edx = R32(c.esp + 0x234u);  // 0029B41F mov edx, [esp+0x234]
    goto loc_0029B3F2;  // 0029B426 jmp 0x0029B3F2
loc_0029B428:
    c.eax = 0u;  // 0029B428 xor eax, eax
loc_0029B42A:
    if (c.eax != 0) {  // 0029B42C jz 0x0029B433
        if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0029B45D;  // 0029B431 jnz 0x0029B45D
    }
    c.ecx = c.esi;  // 0029B433 mov ecx, esi
    c.eax = c.esi;  // 0029B435 mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0029B437 sar eax, 0x05
    c.ebp = R32(c.esp + c.eax * 4 + 0x1Cu);  // 0029B43A mov ebp, [esp+eax*4+0x1C]
    c.ecx = c.ecx & 0x1Fu;  // 0029B43E and ecx, 0x1F
    c.edi = 0x1u;  // 0029B441 mov edi, 0x01
    c.eax = c.esp + c.eax * 4 + 0x1Cu;  // 0029B446 lea eax, [esp+eax*4+0x1C]
    c.edi = c.edi << (c.ecx & 31);  // 0029B44A shl edi, cl
    c.ebp = c.ebp | c.edi;  // 0029B44C or ebp, edi
    W32(c.eax, c.ebp);  // 0029B44E mov [eax], ebp
    c.eax = R32(c.edx);  // 0029B450 mov eax, [edx]
    if (int32_t(c.eax) >= int32_t(0x40u)) goto loc_0029B45D;  // 0029B455 jnl 0x0029B45D
    W32(c.edx + c.eax * 4 + 0x4u, c.ebx);  // 0029B457 mov [edx+eax*4+0x04], ebx
    W32(c.edx, R32(c.edx) + 1u);  // 0029B45B inc [edx]
loc_0029B45D:
    c.ecx = R32(c.esp + 0x28u);  // 0029B45D mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 0029B461 inc esi
    if (c.esi < c.ecx) goto loc_0029B3C3;  // 0029B464 jb 0x0029B3C3
loc_0029B46A:
    c.eax = 0u;  // 0029B46A xor eax, eax
    ua = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 0029B46E mov [esp+0x10], eax
    if (int32_t(ua) == 0) goto loc_0029B613;  // 0029B472 jbe 0x0029B613
    goto loc_0029B480;  // 0029B478 jmp 0x0029B480
loc_0029B480:
    c.ecx = c.eax;  // 0029B480 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 0029B482 and ecx, 0x1F
    c.edx = 0x1u;  // 0029B485 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0029B48A shl edx, cl
    c.ecx = c.eax;  // 0029B48C mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0029B48E sar ecx, 0x05
    if ((R32(c.esp + c.ecx * 4 + 0x1Cu) & c.edx) != 0) goto loc_0029B602;  // 0029B495 jnz 0x0029B602
    c.edi = R32(c.esp + c.eax * 4 + 0x2Cu);  // 0029B49B mov edi, [esp+eax*4+0x2C]
    c.esi = R32(c.edi + 0x4u);  // 0029B49F mov esi, [edi+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029B4A2 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029B4A6 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029B4C0;  // 0029B4AA jbe 0x0029B4C0
    c.edx = R32(c.esi + 0x20u);  // 0029B4AC mov edx, [esi+0x20]
loc_0029B4B0:
    c.ebx = R32(c.edx);  // 0029B4B0 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x22u) goto loc_0029B4C3;  // 0029B4B6 jz 0x0029B4C3
    c.eax = c.eax + 1u;  // 0029B4B8 inc eax
    c.edx = c.edx + 0x4u;  // 0029B4B9 add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029B4B0;  // 0029B4BE jb 0x0029B4B0
loc_0029B4C0:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029B4C0 or eax, 0xFFFFFFFF
loc_0029B4C3:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029B4C3 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029B4F6;  // 0029B4C9 jz 0x0029B4F6
    c.edx = R32(c.edi);  // 0029B4CB mov edx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 0029B4CD movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029B4F6;  // 0029B4D4 jz 0x0029B4F6
    c.edx = R32(c.esi + 0x20u);  // 0029B4D6 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 0029B4D9 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 0029B4DC mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 0029B4DF mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 0029B4E2 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 0029B4E5 lea eax, [edx+ecx*4]
    c.edi = 0u;  // 0029B4E8 xor edi, edi
    if (c.eax == c.edi) goto loc_0029B4F6;  // 0029B4EC jz 0x0029B4F6
    c.eax = R32(c.eax);  // 0029B4EE mov eax, [eax]
    W32(c.esp + 0x18u, c.eax);  // 0029B4F0 mov [esp+0x18], eax
    goto loc_0029B4FC;  // 0029B4F4 jmp 0x0029B4FC
loc_0029B4F6:
    c.edi = 0u;  // 0029B4F6 xor edi, edi
    W32(c.esp + 0x18u, c.edi);  // 0029B4F8 mov [esp+0x18], edi
loc_0029B4FC:
    W32(c.esp + 0x12Cu, c.edi);  // 0029B4FC mov [esp+0x12C], edi
loc_0029B503:
    c.ecx = c.edi;  // 0029B503 mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 0029B505 and ecx, 0x1F
    c.ebp = 0x1u;  // 0029B508 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0029B50D shl ebp, cl
    c.eax = c.edi;  // 0029B50F mov eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0029B511 sar eax, 0x05
    ua = R32(c.esp + c.eax * 4 + 0x1Cu); ub = c.ebp;
    W32(c.esp + 0x14u, c.ebp);  // 0029B518 mov [esp+0x14], ebp
    W32(c.esp + 0x24u, c.eax);  // 0029B51C mov [esp+0x24], eax
    if ((ua & ub) != 0) goto loc_0029B5CD;  // 0029B520 jnz 0x0029B5CD
    c.ebx = R32(c.esp + c.edi * 4 + 0x2Cu);  // 0029B526 mov ebx, [esp+edi*4+0x2C]
    c.esi = R32(c.ebx + 0x4u);  // 0029B52A mov esi, [ebx+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029B52D movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029B531 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029B555;  // 0029B535 jbe 0x0029B555
    c.edx = R32(c.esi + 0x20u);  // 0029B537 mov edx, [esi+0x20]
    c.ebx = c.ebx;  // 0029B53A lea ebx, [ebx]
loc_0029B540:
    c.ebp = R32(c.edx);  // 0029B540 mov ebp, [edx]
    if (uint32_t(R16(c.ebp)) == 0x22u) goto loc_0029B585;  // 0029B547 jz 0x0029B585
    c.eax = c.eax + 1u;  // 0029B549 inc eax
    c.edx = c.edx + 0x4u;  // 0029B54A add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029B540;  // 0029B54F jb 0x0029B540
    c.ebp = R32(c.esp + 0x14u);  // 0029B551 mov ebp, [esp+0x14]
loc_0029B555:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029B555 or eax, 0xFFFFFFFF
loc_0029B558:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029B558 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029B58B;  // 0029B55E jz 0x0029B58B
    c.ecx = R32(c.ebx);  // 0029B560 mov ecx, [ebx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0029B562 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029B58B;  // 0029B569 jz 0x0029B58B
    c.edx = (c.eax & 0xFFFF);  // 0029B56B movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 0029B56E mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 0029B571 mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 0029B574 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 0029B577 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 0029B57A lea eax, [ecx+eax*4]
    if (c.eax == 0) goto loc_0029B58B;  // 0029B57F jz 0x0029B58B
    c.eax = R32(c.eax);  // 0029B581 mov eax, [eax]
    goto loc_0029B58D;  // 0029B583 jmp 0x0029B58D
loc_0029B585:
    c.ebp = R32(c.esp + 0x14u);  // 0029B585 mov ebp, [esp+0x14]
    goto loc_0029B558;  // 0029B589 jmp 0x0029B558
loc_0029B58B:
    c.eax = 0u;  // 0029B58B xor eax, eax
loc_0029B58D:
    if (c.eax == 0) goto loc_0029B5CD;  // 0029B58F jz 0x0029B5CD
    c.edx = R32(c.esp + 0x18u);  // 0029B591 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0029B595 push edx
    Push(c, c.eax);  // 0029B596 push eax
    CallAt(c, 0x001F1443, 0x0029B59C);  // 0029B597 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0029B59C add esp, 0x08
    if (c.eax != 0) goto loc_0029B5CD;  // 0029B5A1 jnz 0x0029B5CD
    c.eax = R32(c.esp + 0x24u);  // 0029B5A3 mov eax, [esp+0x24]
    c.edx = R32(c.esp + c.eax * 4 + 0x1Cu);  // 0029B5A7 mov edx, [esp+eax*4+0x1C]
    c.eax = c.esp + c.eax * 4 + 0x1Cu;  // 0029B5AB lea eax, [esp+eax*4+0x1C]
    c.edx = c.edx | c.ebp;  // 0029B5AF or edx, ebp
    W32(c.eax, c.edx);  // 0029B5B1 mov [eax], edx
    c.eax = R32(c.esp + 0x12Cu);  // 0029B5B3 mov eax, [esp+0x12C]
    if (int32_t(c.eax) >= int32_t(0x40u)) goto loc_0029B5CD;  // 0029B5BD jnl 0x0029B5CD
    W32(c.esp + c.eax * 4 + 0x130u, c.ebx);  // 0029B5BF mov [esp+eax*4+0x130], ebx
    W32(c.esp + 0x12Cu, R32(c.esp + 0x12Cu) + 1u);  // 0029B5C6 inc [esp+0x12C]
loc_0029B5CD:
    c.eax = R32(c.esp + 0x28u);  // 0029B5CD mov eax, [esp+0x28]
    c.edi = c.edi + 1u;  // 0029B5D1 inc edi
    if (c.edi < c.eax) goto loc_0029B503;  // 0029B5D4 jb 0x0029B503
    c.eax = c.esp + 0x12Cu;  // 0029B5DA lea eax, [esp+0x12C]
    Push(c, c.eax);  // 0029B5E1 push eax
    CallAt(c, 0x00298F50, 0x0029B5E7);  // 0029B5E2 call 0x00298F50
    c.edx = R32(c.esp + 0x238u);  // 0029B5E7 mov edx, [esp+0x238]
    c.ecx = R32(c.edx);  // 0029B5EE mov ecx, [edx]
    c.esp = c.esp + 0x4u;  // 0029B5F0 add esp, 0x04
    if (int32_t(c.ecx) < int32_t(0x40u)) {  // 0029B5F6 jnl 0x0029B5FE
        W32(c.edx + c.ecx * 4 + 0x4u, c.eax);  // 0029B5F8 mov [edx+ecx*4+0x04], eax
        W32(c.edx, R32(c.edx) + 1u);  // 0029B5FC inc [edx]
    }
    c.eax = R32(c.esp + 0x10u);  // 0029B5FE mov eax, [esp+0x10]
loc_0029B602:
    c.ecx = R32(c.esp + 0x28u);  // 0029B602 mov ecx, [esp+0x28]
    c.eax = c.eax + 1u;  // 0029B606 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 0029B609 mov [esp+0x10], eax
    if (ua < ub) goto loc_0029B480;  // 0029B60D jb 0x0029B480
loc_0029B613:
    c.edi = Pop(c);  // 0029B613 pop edi
    c.ebx = Pop(c);  // 0029B614 pop ebx
loc_0029B615:
    c.ebp = Pop(c);  // 0029B615 pop ebp
loc_0029B616:
    c.esi = Pop(c);  // 0029B616 pop esi
    c.esp = c.esp + 0x220u;  // 0029B617 add esp, 0x220
    return Ret(c);  // 0029B61D ret
}
}  // namespace decomp

DECOMP_FUNC(0029B320) { decomp::ParamChoiceList_PickPerGroup(ctx); }

// ---- a1 round 5 ----
// Agent 1, round 5: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// Mat44_FromDirection (0009FC20): a 4x4 matrix whose forward row is the given direction and whose other rows are made perpendicular to it
void Mat44_FromDirection(X86Context& c) {
    Push(c, c.ebp);  // 0009FC20 push ebp
    c.ebp = c.esp;  // 0009FC21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009FC23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 0009FC26 sub esp, 0x2C
    Push(c, c.esi);  // 0009FC29 push esi
    c.ecx = R32(c.ebp + 0xCu);  // 0009FC2A mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0009FC2D movaps xmm2, [ecx]
    c.eax = R32(c.ebp + 0x10u);  // 0009FC30 mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009FC33 movaps xmm0, [eax]
    c.xmm[6] = X86Xmm{};  // 0009FC36 xorps xmm6, xmm6
    { uint32_t ea = (uint32_t)(0x7C8740u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0009FC39 movaps xmm5, [0x007C8740]
    c.xmm[1] = c.xmm[2];  // 0009FC40 movaps xmm1, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0009FC43 shufps xmm1, xmm2, 0xC9
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0009FC47 mulps xmm1, xmm0
    c.xmm[3] = c.xmm[1];  // 0009FC4A movaps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0009FC4D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0009FC50 shufps xmm1, xmm0, 0xC9
    c.xmm[0] = c.xmm[2];  // 0009FC54 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0009FC57 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0009FC5A movaps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0009FC5D subps xmm1, xmm3
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0009FC60 shufps xmm1, xmm1, 0xC9
    c.xmm[0] = c.xmm[1];  // 0009FC64 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0009FC67 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 0009FC6A movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 0009FC6D movaps xmm4, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0009FC70 shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 0009FC74 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0009FC78 addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(0x7C8700u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0009FC7C movaps xmm4, [0x007C8700]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0009FC83 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009FC87 movaps [esp+0x20], xmm0
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 0009FC8C movss xmm3, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[6].f[0]));  // 0009FC95 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0009FC99 jnp 0x0009FCDE
        c.xmm[3] = c.xmm[4];  // 0009FC9B movaps xmm3, xmm4
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 0009FC9E andnps xmm3, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0009FCA1 movaps [esp+0x20], xmm3
        { float a = c.xmm[0].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 0009FCA6 rsqrtss xmm0, xmm3
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009FCAA movss [esp+0x20], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009FCB0 movaps xmm0, [esp+0x20]
        c.xmm[7] = c.xmm[0];  // 0009FCB5 movaps xmm7, xmm0
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 0009FCB8 mulss xmm7, xmm0
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[3].f[0];  // 0009FCBC mulss xmm7, xmm3
        c.xmm[3] = c.xmm[5];  // 0009FCC0 movaps xmm3, xmm5
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 0009FCC3 subss xmm3, xmm7
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0009FCC7 mulss xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x7C8750u);  // 0009FCCB mulss xmm3, [0x007C8750]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0009FCD3 movaps [esp+0x20], xmm3
        c.eax = c.esp + 0x20u;  // 0009FCD8 lea eax, [esp+0x20]
        goto loc_0009FCE3;  // 0009FCDC jmp 0x0009FCE3
    }
    c.eax = 0x7C8780u;  // 0009FCDE mov eax, 0x7C8780
loc_0009FCE3:
    c.edx = R32(c.eax);  // 0009FCE3 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 0009FCE5 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 0009FCE9 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0009FCEC mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0009FCF0 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009FCF3 mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 0009FCF6 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.edx);  // 0009FCFA mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009FCFE movaps xmm0, [esp+0x10]
    c.xmm[3] = c.xmm[0];  // 0009FD03 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0009FD06 shufps xmm3, xmm0, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0009FD0A mulps xmm1, xmm3
    c.xmm[3] = c.xmm[2];  // 0009FD0D movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 0009FD10 shufps xmm3, xmm2, 0xC9
    c.xmm[0] = c.xmm[1];  // 0009FD14 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 0009FD17 shufps xmm0, xmm1, 0xC9
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0009FD1B mulps xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 0009FD1E movaps xmm2, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0009FD21 mulps xmm2, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0009FD24 subps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 0009FD27 shufps xmm2, xmm2, 0xC9
    c.xmm[0] = c.xmm[2];  // 0009FD2B movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0009FD2E mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 0009FD31 movaps xmm3, xmm0
    c.xmm[7] = c.xmm[0];  // 0009FD34 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0009FD37 shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 0009FD3B shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 0009FD3F addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0009FD43 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009FD47 movaps [esp+0x20], xmm0
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 0009FD4C movss xmm3, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[6].f[0]));  // 0009FD55 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0009FD59 jnp 0x0009FD9B
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 0009FD5B andnps xmm4, xmm0
        c.xmm[0] = c.xmm[4];  // 0009FD5E movaps xmm0, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009FD61 movaps [esp+0x20], xmm0
        { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 0009FD66 rsqrtss xmm3, xmm0
        W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0009FD6A movss [esp+0x20], xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0009FD70 movaps xmm3, [esp+0x20]
        c.xmm[4] = c.xmm[3];  // 0009FD75 movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0009FD78 mulss xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0009FD7C mulss xmm4, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 0009FD80 subss xmm5, xmm4
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 0009FD84 mulss xmm5, xmm3
        c.xmm[5].f[0] = c.xmm[5].f[0] * F(0x7C8750u);  // 0009FD88 mulss xmm5, [0x007C8750]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 0009FD90 movaps [esp+0x20], xmm5
        c.eax = c.esp + 0x20u;  // 0009FD95 lea eax, [esp+0x20]
        goto loc_0009FDA0;  // 0009FD99 jmp 0x0009FDA0
    }
    c.eax = 0x7C8780u;  // 0009FD9B mov eax, 0x7C8780
loc_0009FDA0:
    c.edx = R32(c.eax);  // 0009FDA0 mov edx, [eax]
    c.esi = R32(c.ecx);  // 0009FDA2 mov esi, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 0009FDA4 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 0009FDA8 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0009FDAB mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0009FDAF mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009FDB2 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0009FDB5 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 0009FDB9 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009FDBD movaps xmm0, [esp+0x10]
    c.eax = R32(c.ebp + 0x8u);  // 0009FDC2 mov eax, [ebp+0x08]
    c.edx = c.eax;  // 0009FDC5 mov edx, eax
    c.xmm[3] = c.xmm[0];  // 0009FDC7 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0009FDCA shufps xmm3, xmm0, 0x00
    LoadSS(c, 0, R32(0x909984u));  // 0009FDCE movss xmm0, dword ptr [0x00909984]
    W32(c.edx, c.esi);  // 0009FDD6 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0009FDD8 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0009FDDB mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 0009FDDE mov esi, [ecx+0x08]
    W32(c.edx + 0x8u, c.esi);  // 0009FDE1 mov [edx+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 0009FDE4 mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 0009FDE7 mov [edx+0x0C], ecx
    c.edx = c.eax + 0x20u;  // 0009FDEA lea edx, [eax+0x20]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0009FDED shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0009FDF1 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009FDF4 movaps [esp+0x10], xmm1
    c.ecx = R32(c.esp + 0x10u);  // 0009FDF9 mov ecx, [esp+0x10]
    W32(c.edx, c.ecx);  // 0009FDFD mov [edx], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0009FDFF mov ecx, [esp+0x14]
    W32(c.edx + 0x4u, c.ecx);  // 0009FE03 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0009FE06 mov ecx, [esp+0x18]
    W32(c.edx + 0x8u, c.ecx);  // 0009FE0A mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0009FE0D mov ecx, [esp+0x1C]
    W32(c.edx + 0xCu, c.ecx);  // 0009FE11 mov [edx+0x0C], ecx
    c.edx = c.eax + 0x10u;  // 0009FE14 lea edx, [eax+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0009FE17 mulps xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0009FE1A movaps [esp+0x20], xmm2
    c.ecx = R32(c.esp + 0x20u);  // 0009FE1F mov ecx, [esp+0x20]
    W32(c.edx, c.ecx);  // 0009FE23 mov [edx], ecx
    c.ecx = R32(c.esp + 0x24u);  // 0009FE25 mov ecx, [esp+0x24]
    W32(c.edx + 0x4u, c.ecx);  // 0009FE29 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0009FE2C mov ecx, [esp+0x28]
    W32(c.edx + 0x8u, c.ecx);  // 0009FE30 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0009FE33 mov ecx, [esp+0x2C]
    W32(c.edx + 0xCu, c.ecx);  // 0009FE37 mov [edx+0x0C], ecx
    c.edx = R32(0x7C88E0u);  // 0009FE3A mov edx, [0x007C88E0]
    c.eax = c.eax + 0x30u;  // 0009FE40 add eax, 0x30
    W32(c.eax, c.edx);  // 0009FE43 mov [eax], edx
    c.ecx = R32(0x7C88E4u);  // 0009FE45 mov ecx, [0x007C88E4]
    W32(c.eax + 0x4u, c.ecx);  // 0009FE4B mov [eax+0x04], ecx
    c.edx = R32(0x7C88E8u);  // 0009FE4E mov edx, [0x007C88E8]
    W32(c.eax + 0x8u, c.edx);  // 0009FE54 mov [eax+0x08], edx
    c.ecx = R32(0x7C88ECu);  // 0009FE57 mov ecx, [0x007C88EC]
    W32(c.eax + 0xCu, c.ecx);  // 0009FE5D mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 0009FE60 pop esi
    c.esp = c.ebp;  // 0009FE61 mov esp, ebp
    c.ebp = Pop(c);  // 0009FE63 pop ebp
    return Ret(c);  // 0009FE64 ret
}

// Quat_FromMat44 (000A0340): the quaternion of a 4x4 matrix's rotation, by its largest diagonal term
void Quat_FromMat44(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000A0340 push ebp
    c.ebp = c.esp;  // 000A0341 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A0343 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 000A0346 sub esp, 0x34
    c.ecx = R32(c.ebp + 0xCu);  // 000A0349 mov ecx, [ebp+0x0C]
    Push(c, c.ebx);  // 000A034C push ebx
    Push(c, c.esi);  // 000A034D push esi
    c.edx = c.ecx + 0x20u;  // 000A034E lea edx, [ecx+0x20]
    c.eax = c.edx;  // 000A0351 mov eax, edx
    c.esi = R32(c.eax);  // 000A0353 mov esi, [eax]
    W32(c.esp + 0x2Cu, c.esi);  // 000A0355 mov [esp+0x2C], esi
    c.esi = R32(c.eax + 0x4u);  // 000A0359 mov esi, [eax+0x04]
    W32(c.esp + 0x30u, c.esi);  // 000A035C mov [esp+0x30], esi
    c.esi = R32(c.eax + 0x8u);  // 000A0360 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A0363 mov eax, [eax+0x0C]
    W32(c.esp + 0x34u, c.esi);  // 000A0366 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.eax);  // 000A036A mov [esp+0x38], eax
    Push(c, c.edi);  // 000A036E push edi
    c.eax = c.ecx + 0x10u;  // 000A036F lea eax, [ecx+0x10]
    c.esi = c.eax;  // 000A0372 mov esi, eax
    c.edi = R32(c.esi);  // 000A0374 mov edi, [esi]
    W32(c.esp + 0x20u, c.edi);  // 000A0376 mov [esp+0x20], edi
    c.edi = R32(c.esi + 0x4u);  // 000A037A mov edi, [esi+0x04]
    W32(c.esp + 0x24u, c.edi);  // 000A037D mov [esp+0x24], edi
    c.edi = R32(c.esi + 0x8u);  // 000A0381 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A0384 mov esi, [esi+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 000A0387 mov [esp+0x2C], esi
    W32(c.esp + 0x28u, c.edi);  // 000A038B mov [esp+0x28], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A038F movaps xmm0, [esp+0x20]
    c.esi = c.ecx;  // 000A0394 mov esi, ecx
    c.edi = R32(c.esi);  // 000A0396 mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 000A0398 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 000A039C mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000A039F mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 000A03A3 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A03A6 mov esi, [esi+0x0C]
    c.xmm[1] = c.xmm[0];  // 000A03A9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000A03AC shufps xmm1, xmm0, 0x55
    W32(c.esp + 0x18u, c.edi);  // 000A03B0 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.esi);  // 000A03B4 mov [esp+0x1C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A03B8 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000A03BD addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A03C0 movaps xmm1, [esp+0x30]
    c.xmm[2] = c.xmm[1];  // 000A03C5 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A03C8 shufps xmm2, xmm1, 0xAA
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000A03CC addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A03CF movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000A03D4 movss xmm0, dword ptr [esp+0x30]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 000A03E1 jbe 0x000A0539
        x87_push(c, double(F(c.esp + 0x30u)));  // 000A03E7 fld [esp+0x30]
        LoadSS(c, 1, R32(0x83EB24u));  // 000A03EB movss xmm1, dword ptr [0x0083EB24]
        { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A03F3 fadd [0x0083EB20]
        c.esi = c.eax;  // 000A03F9 mov esi, eax
        c.edi = R32(c.esi);  // 000A03FB mov edi, [esi]
        W32(c.esp + 0x30u, c.edi);  // 000A03FD mov [esp+0x30], edi
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A0401 fsqrt
        c.edi = R32(c.esi + 0x4u);  // 000A0403 mov edi, [esi+0x04]
        W32(c.esp + 0x34u, c.edi);  // 000A0406 mov [esp+0x34], edi
        c.edi = R32(c.esi + 0x8u);  // 000A040A mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000A040D mov esi, [esi+0x0C]
        W32(c.esp + 0x3Cu, c.esi);  // 000A0410 mov [esp+0x3C], esi
        c.esi = c.edx;  // 000A0414 mov esi, edx
        W32(c.esp + 0x38u, c.edi);  // 000A0416 mov [esp+0x38], edi
        c.edi = R32(c.esi);  // 000A041A mov edi, [esi]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A041C movaps xmm0, [esp+0x30]
        W32(c.esp + 0x20u, c.edi);  // 000A0421 mov [esp+0x20], edi
        c.edi = R32(c.esi + 0x4u);  // 000A0425 mov edi, [esi+0x04]
        c.xmm[2] = c.xmm[0];  // 000A0428 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A042B shufps xmm2, xmm0, 0xAA
        W32(c.esp + 0x24u, c.edi);  // 000A042F mov [esp+0x24], edi
        c.edi = R32(c.esi + 0x8u);  // 000A0433 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000A0436 mov esi, [esi+0x0C]
        W32(c.esp + 0x2Cu, c.esi);  // 000A0439 mov [esp+0x2C], esi
        c.esi = R32(c.edx);  // 000A043D mov esi, [edx]
        W32(c.esp + 0x28u, c.edi);  // 000A043F mov [esp+0x28], edi
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A0443 movaps xmm0, [esp+0x20]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A0448 subps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000A044B fst [esp+0x0C]
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0xCu);  // 000A044F divss xmm1, [esp+0x0C]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A0455 fmul [0x0083EB24]
        c.xmm[1].u[0] = c.xmm[1].u[0];  // 000A045B movss xmm1, xmm1
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A045F shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A0463 mulps xmm0, xmm1
        FstpF(c, c.esp + 0x1Cu);  // 000A0466 fstp [esp+0x1C]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A046A movaps [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 000A046F movss xmm0, dword ptr [esp+0x34]
        W32(c.esp + 0x30u, c.esi);  // 000A0475 mov [esp+0x30], esi
        c.esi = R32(c.edx + 0x4u);  // 000A0479 mov esi, [edx+0x04]
        W32(c.esp + 0x34u, c.esi);  // 000A047C mov [esp+0x34], esi
        c.esi = R32(c.edx + 0x8u);  // 000A0480 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000A0483 mov edx, [edx+0x0C]
        W32(c.esp + 0x3Cu, c.edx);  // 000A0486 mov [esp+0x3C], edx
        W32(c.esp + 0x38u, c.esi);  // 000A048A mov [esp+0x38], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A048E movaps xmm2, [esp+0x30]
        c.edx = c.ecx;  // 000A0493 mov edx, ecx
        c.esi = R32(c.edx);  // 000A0495 mov esi, [edx]
        W32(c.esp + 0x20u, c.esi);  // 000A0497 mov [esp+0x20], esi
        c.esi = R32(c.edx + 0x4u);  // 000A049B mov esi, [edx+0x04]
        W32(c.esp + 0x24u, c.esi);  // 000A049E mov [esp+0x24], esi
        c.esi = R32(c.edx + 0x8u);  // 000A04A2 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000A04A5 mov edx, [edx+0x0C]
        W32(c.esp + 0x2Cu, c.edx);  // 000A04A8 mov [esp+0x2C], edx
        c.edx = R32(c.ecx);  // 000A04AC mov edx, [ecx]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A04AE movss [esp+0x10], xmm0
        W32(c.esp + 0x28u, c.esi);  // 000A04B4 mov [esp+0x28], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A04B8 movaps xmm0, [esp+0x20]
        c.xmm[3] = c.xmm[0];  // 000A04BD movaps xmm3, xmm0
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000A04C0 shufps xmm3, xmm0, 0xAA
        c.xmm[0] = c.xmm[3];  // 000A04C4 movaps xmm0, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A04C7 subps xmm0, xmm2
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A04CA mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A04CD movaps [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 000A04D2 movss xmm0, dword ptr [esp+0x30]
        W32(c.esp + 0x30u, c.edx);  // 000A04D8 mov [esp+0x30], edx
        c.edx = R32(c.ecx + 0x4u);  // 000A04DC mov edx, [ecx+0x04]
        W32(c.esp + 0x34u, c.edx);  // 000A04DF mov [esp+0x34], edx
        c.edx = R32(c.ecx + 0x8u);  // 000A04E3 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000A04E6 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x38u, c.edx);  // 000A04E9 mov [esp+0x38], edx
        c.edx = R32(c.eax);  // 000A04ED mov edx, [eax]
        W32(c.esp + 0x3Cu, c.ecx);  // 000A04EF mov [esp+0x3C], ecx
        c.ecx = R32(c.eax + 0x4u);  // 000A04F3 mov ecx, [eax+0x04]
        W32(c.esp + 0x20u, c.edx);  // 000A04F6 mov [esp+0x20], edx
        c.edx = R32(c.eax + 0x8u);  // 000A04FA mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000A04FD mov eax, [eax+0x0C]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A0500 movss [esp+0x14], xmm0
        W32(c.esp + 0x24u, c.ecx);  // 000A0506 mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 000A050A mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 000A050E mov [esp+0x2C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A0512 movaps xmm0, [esp+0x30]
        c.xmm[2] = c.xmm[0];  // 000A0517 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A051A shufps xmm2, xmm0, 0x55
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A051E movaps xmm0, [esp+0x20]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A0523 subps xmm0, xmm2
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A0526 mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A0529 movaps [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 000A052E movss xmm0, dword ptr [esp+0x30]
        goto loc_000A06B0;  // 000A0534 jmp 0x000A06B0
    }
    c.ebx = R32(c.eax);  // 000A0539 mov ebx, [eax]
    W32(c.esp + 0x30u, c.ebx);  // 000A053B mov [esp+0x30], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000A053F mov ebx, [eax+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 000A0542 mov [esp+0x34], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000A0546 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A0549 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 000A054C mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.ebx);  // 000A0550 mov [esp+0x38], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A0554 movaps xmm0, [esp+0x30]
    c.eax = c.ecx;  // 000A0559 mov eax, ecx
    c.ebx = R32(c.eax);  // 000A055B mov ebx, [eax]
    W32(c.esp + 0x20u, c.ebx);  // 000A055D mov [esp+0x20], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000A0561 mov ebx, [eax+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 000A0564 mov [esp+0x24], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000A0568 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A056B mov eax, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 000A056E mov [esp+0x2C], eax
    W32(c.esp + 0x28u, c.ebx);  // 000A0572 mov [esp+0x28], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A0576 movaps xmm1, [esp+0x20]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000A057B shufps xmm0, xmm0, 0x55
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A057F movaps [esp+0x30], xmm1
    { c.xmm[0].u[0] = sse_cmp(c.xmm[0].f[0], c.xmm[1].f[0], 2); }  // 000A0584 cmpss xmm0, xmm1, 0x02
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A0589 movss [esp+0x30], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A058F movaps xmm0, [esp+0x30]
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000A0594 movmskps eax, xmm0
    SetLow8(c.eax, (c.eax & 0xFF) ^ 0xFFu);  // 000A0597 xor al, 0xFF
    c.edx = 0u;  // 000A0599 xor edx, edx
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.esi = 0x1u;  // 000A059D mov esi, 0x01
    c.edi = 0x2u;  // 000A05A2 mov edi, 0x02
    if ((ua & ub) != 0) {  // 000A05A7 jz 0x000A05AF
        c.edx = c.esi;  // 000A05A9 mov edx, esi
        c.esi = c.edi;  // 000A05AB mov esi, edi
        c.edi = 0u;  // 000A05AD xor edi, edi
    }
    c.eax = R32(c.ecx + 0x20u);  // 000A05AF mov eax, [ecx+0x20]
    W32(c.esp + 0x30u, c.eax);  // 000A05B2 mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x24u);  // 000A05B6 mov eax, [ecx+0x24]
    W32(c.esp + 0x34u, c.eax);  // 000A05B9 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0x28u);  // 000A05BD mov eax, [ecx+0x28]
    W32(c.esp + 0x38u, c.eax);  // 000A05C0 mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x2Cu);  // 000A05C4 mov eax, [ecx+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 000A05C7 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 000A05CD mov [esp+0x3C], eax
    c.eax = c.edx + c.edx * 4;  // 000A05D1 lea eax, [edx+edx*4]
    if (c.xmm[0].f[0] > F(c.ecx + c.eax * 4)) {  // 000A05D8 jbe 0x000A05E6
        c.edx = 0x2u;  // 000A05DA mov edx, 0x02
        c.esi = 0u;  // 000A05DF xor esi, esi
        c.edi = 0x1u;  // 000A05E1 mov edi, 0x01
    }
    c.eax = c.edx + c.edx * 4;  // 000A05E6 lea eax, [edx+edx*4]
    x87_push(c, double(F(c.ecx + c.eax * 4u)));  // 000A05E9 fld [ecx+eax*4]
    c.ebx = c.esi + c.esi * 4;  // 000A05EC lea ebx, [esi+esi*4]
    { uint32_t ea = (uint32_t)(c.ecx + c.ebx * 4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000A05EF fsub [ecx+ebx*4]
    c.eax = c.edi + c.edi * 4;  // 000A05F2 lea eax, [edi+edi*4]
    { uint32_t ea = (uint32_t)(c.ecx + c.eax * 4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000A05F5 fsub [ecx+eax*4]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A05F8 fadd [0x0083EB20]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A05FE fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000A0600 fst [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A0604 fmul [0x0083EB24]
    FstpF(c, c.esp + c.edx * 4u + 0x24u);  // 000A060A fstp [esp+edx*4+0x24]
    x87_push(c, double(F(0x83EAFCu)));  // 000A060E fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 000A0614 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000A0618 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000A061A fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 000A061C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A0620 jnp 0x000A0632
        LoadSS(c, 0, R32(0x83EB24u));  // 000A0622 movss xmm0, dword ptr [0x0083EB24]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 000A062A divss xmm0, [esp+0x0C]
        goto loc_000A0638;  // 000A0630 jmp 0x000A0638
    }
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A0632 movss xmm0, dword ptr [esp+0x0C]
loc_000A0638:
    c.eax = c.esi + c.edi * 4;  // 000A0638 lea eax, [esi+edi*4]
    LoadSS(c, 1, R32(c.ecx + c.eax * 4));  // 000A063B movss xmm1, dword ptr [ecx+eax*4]
    c.ebx = c.edi + c.esi * 4;  // 000A0640 lea ebx, [edi+esi*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + c.ebx * 4);  // 000A0643 subss xmm1, [ecx+ebx*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A0648 mulss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 000A064C movss [esp+0x20], xmm1
    c.eax = c.edx + c.esi * 4;  // 000A0652 lea eax, [edx+esi*4]
    LoadSS(c, 1, R32(c.ecx + c.eax * 4));  // 000A0655 movss xmm1, dword ptr [ecx+eax*4]
    c.ebx = c.esi + c.edx * 4;  // 000A065A lea ebx, [esi+edx*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx + c.ebx * 4);  // 000A065D addss xmm1, [ecx+ebx*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A0662 mulss xmm1, xmm0
    W32(c.esp + c.esi * 4 + 0x24u, c.xmm[1].u[0]);  // 000A0666 movss [esp+esi*4+0x24], xmm1
    c.eax = c.edx + c.edi * 4;  // 000A066C lea eax, [edx+edi*4]
    LoadSS(c, 1, R32(c.ecx + c.eax * 4));  // 000A066F movss xmm1, dword ptr [ecx+eax*4]
    c.edx = c.edi + c.edx * 4;  // 000A0674 lea edx, [edi+edx*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx + c.edx * 4);  // 000A0677 addss xmm1, [ecx+edx*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A067C mulss xmm1, xmm0
    W32(c.esp + c.edi * 4 + 0x24u, c.xmm[1].u[0]);  // 000A0680 movss [esp+edi*4+0x24], xmm1
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 000A0686 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000A068C movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 000A0692 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A0698 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 000A069E movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A06A4 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 000A06AA movss xmm0, dword ptr [esp+0x2C]
loc_000A06B0:
    c.eax = R32(c.ebp + 0x8u);  // 000A06B0 mov eax, [ebp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 000A06B3 mov edx, [esp+0x10]
    c.ecx = c.eax;  // 000A06B7 mov ecx, eax
    W32(c.ecx, c.edx);  // 000A06B9 mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 000A06BB mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 000A06BF mov [ecx+0x04], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000A06C2 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 000A06C8 mov edx, [esp+0x18]
    c.edi = Pop(c);  // 000A06CC pop edi
    W32(c.ecx + 0x8u, c.edx);  // 000A06CD mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x18u);  // 000A06D0 mov edx, [esp+0x18]
    c.esi = Pop(c);  // 000A06D4 pop esi
    W32(c.ecx + 0xCu, c.edx);  // 000A06D5 mov [ecx+0x0C], edx
    c.ebx = Pop(c);  // 000A06D8 pop ebx
    c.esp = c.ebp;  // 000A06D9 mov esp, ebp
    c.ebp = Pop(c);  // 000A06DB pop ebp
    return Ret(c);  // 000A06DC ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0009FC20) { decomp::Mat44_FromDirection(ctx); }
DECOMP_FUNC(000A0340) { decomp::Quat_FromMat44(ctx); }

// ---- a2 round 12 ----
// agent 2, round 12: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r12.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a2_r12(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a2_r12(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a2_r12(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a2_r12(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a2_r12(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// apsActionPlaneBounce_Apply (000A1D20): the particle action: particles that cross the plane bounce off it with the action's friction and resilience
void apsActionPlaneBounce_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A1D20 push ebp
    c.ebp = c.esp;  // 000A1D21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A1D23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 000A1D26 sub esp, 0x44
    Push(c, c.ebx);  // 000A1D29 push ebx
    Push(c, c.esi);  // 000A1D2A push esi
    Push(c, c.edi);  // 000A1D2B push edi
    c.eax = R32(c.ecx + 0x4u);  // 000A1D2C mov eax, [ecx+0x04]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 000A1D2F movss xmm0, dword ptr [eax+0x08]
    c.xmm[7] = X86Xmm{};  // 000A1D34 xorps xmm7, xmm7
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A1D37 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A1D3D movss xmm0, dword ptr [eax+0x0C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A1D42 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 000A1D48 movss xmm0, dword ptr [eax+0x10]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000A1D4D movss [esp+0x18], xmm0
    c.eax = c.esp + 0x10u;  // 000A1D53 lea eax, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A1D57 movups xmm1, [eax]
    c.xmm[0] = c.xmm[1];  // 000A1D5A movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A1D5D mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A1D60 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000A1D63 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A1D66 shufps xmm3, xmm0, 0x55
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A1D6A shufps xmm2, xmm0, 0xAA
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A1D6E addss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 000A1D72 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 000A1D75 addss xmm3, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000A1D79 movaps [esp+0x20], xmm3
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 000A1D7E movss xmm0, dword ptr [esp+0x20]
    fa = c.xmm[0].f[0]; fb = c.xmm[7].f[0];
    { uint32_t ea = (uint32_t)(0x7C8BA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A1D87 movaps xmm0, [0x007C8BA0]
    c.esi = R32(c.ebp + 0x10u);  // 000A1D8E mov esi, [ebp+0x10]
    c.ebx = R32(c.esi + 0x88u);  // 000A1D91 mov ebx, [esi+0x88]
    SetHigh8(c.eax, LahfOf_a2_r12(fa, fb));  // 000A1D97 lahf
    if (EvenParity_a2_r12(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A1D9B jnp 0x000A1DE7
        { uint32_t ea = (uint32_t)(0x7C8BF0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000A1D9D movaps xmm4, [0x007C8BF0]
        c.xmm[2] = c.xmm[0];  // 000A1DA4 movaps xmm2, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000A1DA7 andnps xmm2, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A1DAA movaps [esp+0x20], xmm2
        { float a = c.xmm[3].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 000A1DAF rsqrtss xmm3, xmm2
        W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 000A1DB3 movss [esp+0x20], xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A1DB9 movaps xmm3, [esp+0x20]
        c.xmm[5] = c.xmm[3];  // 000A1DBE movaps xmm5, xmm3
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 000A1DC1 mulss xmm5, xmm3
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 000A1DC5 mulss xmm5, xmm2
        { uint32_t ea = (uint32_t)(0x7C8BE0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A1DC9 movaps xmm2, [0x007C8BE0]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 000A1DD0 subss xmm2, xmm5
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000A1DD4 mulss xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A1DD8 mulss xmm2, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A1DDC movaps [esp+0x30], xmm2
        c.eax = c.esp + 0x30u;  // 000A1DE1 lea eax, [esp+0x30]
        goto loc_000A1DEC;  // 000A1DE5 jmp 0x000A1DEC
    }
    c.eax = 0x7C8C20u;  // 000A1DE7 mov eax, 0x7C8C20
loc_000A1DEC:
    c.edx = R32(c.eax);  // 000A1DEC mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 000A1DEE mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 000A1DF2 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000A1DF5 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 000A1DF9 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A1DFC mov eax, [eax+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000A1DFF mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 000A1E03 mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A1E07 movaps xmm2, [esp+0x20]
    c.edi = R32(c.ebp + 0x8u);  // 000A1E0C mov edi, [ebp+0x08]
    c.xmm[3] = c.xmm[2];  // 000A1E0F movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000A1E12 shufps xmm3, xmm2, 0x00
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 000A1E16 movss xmm2, dword ptr [esp+0x2C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A1E1C mulps xmm1, xmm3
    c.edx = c.esp + 0x20u;  // 000A1E1F lea edx, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A1E23 movups [edx], xmm1
    c.eax = c.edx;  // 000A1E26 mov eax, edx
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 000A1E28 movss [esp+0x2C], xmm2
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A1E2E movups xmm1, [eax]
    c.edx = c.esp + 0x20u;  // 000A1E31 lea edx, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A1E35 movups [edx], xmm1
    c.eax = R32(c.esp + 0x20u);  // 000A1E38 mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 000A1E3C mov edx, [esp+0x24]
    W32(c.esp + 0x10u, c.eax);  // 000A1E40 mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x28u);  // 000A1E44 mov eax, [esp+0x28]
    W32(c.esp + 0x18u, c.eax);  // 000A1E48 mov [esp+0x18], eax
    c.eax = R32(c.ecx + 0x4u);  // 000A1E4C mov eax, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 000A1E4F movss xmm1, dword ptr [eax+0x14]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 000A1E54 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 000A1E5A movss xmm1, dword ptr [eax+0x18]
    c.ecx = c.eax;  // 000A1E5F mov ecx, eax
    LoadSS(c, 5, R32(c.ecx + 0x20u));  // 000A1E61 movss xmm5, dword ptr [ecx+0x20]
    c.ecx = uint32_t(R8(c.esi + 0x97u));  // 000A1E66 movzx ecx, byte ptr [esi+0x97]
    W32(c.esp + 0x14u, c.edx);  // 000A1E6D mov [esp+0x14], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 000A1E71 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 000A1E77 movss xmm1, dword ptr [eax+0x1C]
    c.edx = c.esp + 0x10u;  // 000A1E7C lea edx, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A1E80 movups xmm3, [edx]
    c.edx = R32(c.ebp + 0xCu);  // 000A1E83 mov edx, [ebp+0x0C]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 000A1E86 movss [esp+0x28], xmm1
    c.eax = c.esp + 0x20u;  // 000A1E8C lea eax, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A1E90 movups xmm1, [eax]
    c.eax = c.ecx + c.edi * 1;  // 000A1E93 lea eax, [ecx+edi*1]
    c.edx = c.edx + c.ecx;  // 000A1E96 add edx, ecx
    c.ecx = uint32_t(R8(c.esi + 0x8Cu));  // 000A1E98 movzx ecx, byte ptr [esi+0x8C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 000A1E9F xorps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A1EA2 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000A1EA5 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000A1EA8 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A1EAB shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A1EAF shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A1EB3 addss xmm0, xmm2
    c.ecx = c.ecx + c.edi;  // 000A1EB7 add ecx, edi
    ua = c.eax; ub = c.edx;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A1EBB addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A1EBF movaps [esp+0x30], xmm0
    if (ua == ub) goto loc_000A1F8B;  // 000A1EC4 jz 0x000A1F8B
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000A1ECA movss xmm0, dword ptr [esp+0x30]
    LoadSS(c, 6, R32(0x83EB20u));  // 000A1ED0 movss xmm6, dword ptr [0x0083EB20]
    LoadSS(c, 4, R32(c.esp + 0x2Cu));  // 000A1ED8 movss xmm4, dword ptr [esp+0x2C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A1EDE shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A1EE2 movaps [esp+0x30], xmm0
loc_000A1EE7:
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A1EE7 movups xmm0, [ecx]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A1EEA mulps xmm0, xmm3
    c.xmm[1] = c.xmm[0];  // 000A1EED movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000A1EF0 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A1EF3 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A1EF7 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A1EFB addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A1EFF addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x30u);  // 000A1F03 addss xmm0, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A1F09 movaps [esp+0x10], xmm0
    if (!(c.xmm[7].f[0] > F(c.esp + 0x10u))) goto loc_000A1F7F;  // 000A1F13 jbe 0x000A1F7F
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A1F15 movups xmm2, [eax]
    c.xmm[0] = c.xmm[2];  // 000A1F18 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A1F1B mulps xmm0, xmm3
    c.xmm[1] = c.xmm[0];  // 000A1F1E movaps xmm1, xmm0
    c.xmm[7] = c.xmm[0];  // 000A1F21 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A1F24 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000A1F28 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000A1F2C addss xmm0, xmm7
    c.xmm[7] = X86Xmm{};  // 000A1F30 xorps xmm7, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A1F33 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A1F37 movaps [esp+0x40], xmm0
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 000A1F3C movss xmm1, dword ptr [esp+0x40]
    if (!(c.xmm[7].f[0] > c.xmm[1].f[0])) goto loc_000A1F7F;  // 000A1F45 jbe 0x000A1F7F
    c.xmm[0] = c.xmm[5];  // 000A1F47 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000A1F4A addss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000A1F4E mulss xmm0, xmm1
    c.xmm[1] = c.xmm[3];  // 000A1F52 movaps xmm1, xmm3
    c.esi = c.esp + 0x20u;  // 000A1F55 lea esi, [esp+0x20]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A1F59 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A1F5D mulps xmm1, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000A1F60 subps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A1F63 movups [esi], xmm2
    c.edi = R32(c.esp + 0x20u);  // 000A1F66 mov edi, [esp+0x20]
    c.esi = c.eax;  // 000A1F6A mov esi, eax
    W32(c.esi, c.edi);  // 000A1F6C mov [esi], edi
    c.edi = R32(c.esp + 0x24u);  // 000A1F6E mov edi, [esp+0x24]
    W32(c.esi + 0x4u, c.edi);  // 000A1F72 mov [esi+0x04], edi
    c.edi = R32(c.esp + 0x28u);  // 000A1F75 mov edi, [esp+0x28]
    c.xmm[0] = c.xmm[4];  // 000A1F79 movaps xmm0, xmm4
    W32(c.esi + 0x8u, c.edi);  // 000A1F7C mov [esi+0x08], edi
loc_000A1F7F:
    c.eax = c.eax + c.ebx;  // 000A1F7F add eax, ebx
    c.ecx = c.ecx + c.ebx;  // 000A1F81 add ecx, ebx
    if (c.eax != c.edx) goto loc_000A1EE7;  // 000A1F85 jnz 0x000A1EE7
loc_000A1F8B:
    c.edi = Pop(c);  // 000A1F8B pop edi
    c.esi = Pop(c);  // 000A1F8C pop esi
    c.ebx = Pop(c);  // 000A1F8D pop ebx
    c.esp = c.ebp;  // 000A1F8E mov esp, ebp
    c.ebp = Pop(c);  // 000A1F90 pop ebp
    return Ret(c, 0x18);  // 000A1F91 ret 0x18
}

// apsActionPointAttract_Apply (000A3D80): the particle action: particles pulled toward a point (with its falloff, 0x97BA0)
void apsActionPointAttract_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A3D80 push ebp
    c.ebp = c.esp;  // 000A3D81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A3D83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 000A3D86 sub esp, 0x34
    c.eax = R32(c.ecx + 0x4u);  // 000A3D89 mov eax, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 000A3D8C movss xmm1, dword ptr [eax+0x10]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 000A3D91 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 4, R32(c.eax + 0x14u));  // 000A3D96 movss xmm4, dword ptr [eax+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ebp + 0x1Cu);  // 000A3D9B mulss xmm4, [ebp+0x1C]
    Push(c, c.ebx);  // 000A3DA0 push ebx
    Push(c, c.esi);  // 000A3DA1 push esi
    c.esi = R32(c.ebp + 0x10u);  // 000A3DA2 mov esi, [ebp+0x10]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 000A3DA5 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000A3DAB movss xmm1, dword ptr [eax+0x0C]
    ua = uint32_t(R8(c.esi + 0xAEu)); ub = 0x2u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000A3DB7 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 000A3DBD movss [esp+0x20], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000A3DC3 movss [esp+0x1C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000A3DC9 movaps xmm6, [esp+0x1C]
    Push(c, c.edi);  // 000A3DCE push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 000A3DCF movaps [esp+0x20], xmm6
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 000A3DD4 movss [esp+0x18], xmm4
    if ((ua & ub) == 0) {  // 000A3DDA jnz 0x000A3E18
        c.ecx = c.esp + 0x20u;  // 000A3DDC lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 000A3DE0 push ecx
        c.edx = c.esi + 0x10u;  // 000A3DE1 lea edx, [esi+0x10]
        Push(c, c.edx);  // 000A3DE4 push edx
        c.eax = c.esp + 0x38u;  // 000A3DE5 lea eax, [esp+0x38]
        Push(c, c.eax);  // 000A3DE9 push eax
        CallAt(c, 0x00097BA0, 0x000A3DEF);  // 000A3DEA call 0x00097BA0
        c.ecx = R32(c.eax);  // 000A3DEF mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000A3DF1 mov edx, [eax+0x04]
        LoadSS(c, 4, R32(c.esp + 0x24u));  // 000A3DF4 movss xmm4, dword ptr [esp+0x24]
        W32(c.esp + 0x2Cu, c.ecx);  // 000A3DFA mov [esp+0x2C], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000A3DFE mov ecx, [eax+0x08]
        W32(c.esp + 0x30u, c.edx);  // 000A3E01 mov [esp+0x30], edx
        c.edx = R32(c.eax + 0xCu);  // 000A3E05 mov edx, [eax+0x0C]
        W32(c.esp + 0x34u, c.ecx);  // 000A3E08 mov [esp+0x34], ecx
        W32(c.esp + 0x38u, c.edx);  // 000A3E0C mov [esp+0x38], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000A3E10 movaps xmm6, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 000A3E15 add esp, 0x0C
    }
    c.eax = uint32_t(R8(c.esi + 0x8Cu));  // 000A3E18 movzx eax, byte ptr [esi+0x8C]
    c.ecx = uint32_t(R8(c.esi + 0x97u));  // 000A3E1F movzx ecx, byte ptr [esi+0x97]
    c.edi = R32(c.ebp + 0x8u);  // 000A3E26 mov edi, [ebp+0x08]
    c.edx = R32(c.esi + 0x88u);  // 000A3E29 mov edx, [esi+0x88]
    c.eax = c.eax + c.edi;  // 000A3E2F add eax, edi
    c.ecx = c.ecx + c.edi;  // 000A3E31 add ecx, edi
    ua = c.eax; ub = R32(c.ebp + 0xCu);
    c.esi = c.edx;  // 000A3E36 mov esi, edx
    if (ua >= ub) goto loc_000A3EF2;  // 000A3E38 jnb 0x000A3EF2
    LoadSS(c, 5, R32(0x83EB4Cu));  // 000A3E3E movss xmm5, dword ptr [0x0083EB4C]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 000A3E46 movss xmm3, dword ptr [esp+0x2C]
    c.esp = c.esp;  // 000A3E4C lea esp, [esp]
loc_000A3E50:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A3E50 movups xmm1, [eax]
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000A3E53 subps xmm1, xmm6
    c.xmm[0] = c.xmm[1];  // 000A3E56 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A3E59 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A3E5C movaps xmm2, xmm0
    c.xmm[7] = c.xmm[0];  // 000A3E5F movaps xmm7, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A3E62 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000A3E66 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000A3E6A addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A3E6E addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A3E72 movaps [esp+0x30], xmm0
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 000A3E77 movss xmm2, dword ptr [esp+0x30]
    fa = c.xmm[5].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 000A3E80 movss [esp+0x18], xmm2
    if (fa > fb) {  // 000A3E86 jbe 0x000A3E91
        c.xmm[2] = c.xmm[5];  // 000A3E88 movaps xmm2, xmm5
        W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 000A3E8B movss [esp+0x18], xmm2
    }
    x87_push(c, double(F(c.esp + 0x18u)));  // 000A3E91 fld [esp+0x18]
    c.edi = c.esp + 0x20u;  // 000A3E95 lea edi, [esp+0x20]
    { ST_a2_r12(c, 0) = x87_prec(c, std::sqrt(ST_a2_r12(c, 0))); }  // 000A3E99 fsqrt
    c.eax = c.eax + c.edx;  // 000A3E9B add eax, edx
    FstpF_a2_r12(c, c.esp + 0x1Cu);  // 000A3E9D fstp [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000A3EA1 movss xmm0, dword ptr [esp+0x1C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A3EA7 shufps xmm0, xmm0, 0x00
    c.xmm[7] = c.xmm[0];  // 000A3EAB movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[0]; c.xmm[7].u[1] = a.u[0]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[0]; }  // 000A3EAE shufps xmm7, xmm0, 0x00
    c.xmm[0] = c.xmm[4];  // 000A3EB2 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000A3EB5 divss xmm0, xmm2
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 000A3EB9 divps xmm1, xmm7
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A3EBC shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A3EC0 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A3EC3 movups xmm0, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A3EC6 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A3EC9 movups [edi], xmm0
    c.ebx = R32(c.esp + 0x20u);  // 000A3ECC mov ebx, [esp+0x20]
    c.edi = c.ecx;  // 000A3ED0 mov edi, ecx
    W32(c.edi, c.ebx);  // 000A3ED2 mov [edi], ebx
    c.ebx = R32(c.esp + 0x24u);  // 000A3ED4 mov ebx, [esp+0x24]
    W32(c.edi + 0x4u, c.ebx);  // 000A3ED8 mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x28u);  // 000A3EDB mov ebx, [esp+0x28]
    W32(c.edi + 0x8u, c.ebx);  // 000A3EDF mov [edi+0x08], ebx
    c.edi = R32(c.ebp + 0xCu);  // 000A3EE2 mov edi, [ebp+0x0C]
    c.ecx = c.ecx + c.esi;  // 000A3EE5 add ecx, esi
    ua = c.eax; ub = c.edi;
    c.xmm[1] = c.xmm[3];  // 000A3EE9 movaps xmm1, xmm3
    if (ua < ub) goto loc_000A3E50;  // 000A3EEC jb 0x000A3E50
loc_000A3EF2:
    c.edi = Pop(c);  // 000A3EF2 pop edi
    c.esi = Pop(c);  // 000A3EF3 pop esi
    c.ebx = Pop(c);  // 000A3EF4 pop ebx
    c.esp = c.ebp;  // 000A3EF5 mov esp, ebp
    c.ebp = Pop(c);  // 000A3EF7 pop ebp
    return Ret(c, 0x18);  // 000A3EF8 ret 0x18
}

// apsActionLineAttract_Apply (000A3F00): the particle action: particles pulled toward the nearest point of a line
void apsActionLineAttract_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A3F00 push ebp
    c.ebp = c.esp;  // 000A3F01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A3F03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 000A3F06 sub esp, 0x44
    Push(c, c.ebx);  // 000A3F09 push ebx
    Push(c, c.esi);  // 000A3F0A push esi
    Push(c, c.edi);  // 000A3F0B push edi
    c.eax = R32(c.ecx + 0x4u);  // 000A3F0C mov eax, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 000A3F0F movss xmm1, dword ptr [eax+0x10]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 000A3F14 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000A3F19 movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000A3F1F movss xmm1, dword ptr [eax+0x0C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000A3F24 movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A3F2A movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 000A3F30 movss xmm0, dword ptr [eax+0x14]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 000A3F35 movss [esp+0x34], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A3F3B movaps xmm3, [esp+0x30]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 000A3F40 movss xmm1, dword ptr [eax+0x1C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000A3F45 movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A3F4B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 000A3F51 movss xmm0, dword ptr [eax+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0x1Cu);  // 000A3F56 mulss xmm0, [ebp+0x1C]
    c.esi = R32(c.ebp + 0x10u);  // 000A3F5B mov esi, [ebp+0x10]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000A3F5E movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 000A3F64 movss xmm1, dword ptr [eax+0x18]
    ua = uint32_t(R8(c.esi + 0xAEu)); ub = 0x2u;
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 000A3F70 movss [esp+0x34], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000A3F76 movaps xmm4, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000A3F7B movaps [esp+0x20], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 000A3F80 movaps [esp+0x30], xmm4
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000A3F85 movss [esp+0x1C], xmm0
    if ((ua & ub) == 0) {  // 000A3F8B jnz 0x000A3FF3
        c.ecx = c.esp + 0x20u;  // 000A3F8D lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 000A3F91 push ecx
        c.edi = c.esi + 0x10u;  // 000A3F92 lea edi, [esi+0x10]
        c.edx = c.esp + 0x44u;  // 000A3F95 lea edx, [esp+0x44]
        Push(c, c.edi);  // 000A3F99 push edi
        Push(c, c.edx);  // 000A3F9A push edx
        CallAt(c, 0x00097BA0, 0x000A3FA0);  // 000A3F9B call 0x00097BA0
        c.ecx = R32(c.eax);  // 000A3FA0 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000A3FA2 mov edx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 000A3FA5 mov [esp+0x2C], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000A3FA9 mov ecx, [eax+0x08]
        W32(c.esp + 0x30u, c.edx);  // 000A3FAC mov [esp+0x30], edx
        c.edx = R32(c.eax + 0xCu);  // 000A3FB0 mov edx, [eax+0x0C]
        c.eax = c.esp + 0x3Cu;  // 000A3FB3 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 000A3FB7 push eax
        W32(c.esp + 0x38u, c.ecx);  // 000A3FB8 mov [esp+0x38], ecx
        c.ecx = c.esp + 0x50u;  // 000A3FBC lea ecx, [esp+0x50]
        Push(c, c.edi);  // 000A3FC0 push edi
        Push(c, c.ecx);  // 000A3FC1 push ecx
        W32(c.esp + 0x44u, c.edx);  // 000A3FC2 mov [esp+0x44], edx
        CallAt(c, 0x00097BA0, 0x000A3FCB);  // 000A3FC6 call 0x00097BA0
        c.edx = R32(c.eax);  // 000A3FCB mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 000A3FCD mov ecx, [eax+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A3FD0 movaps xmm3, [esp+0x38]
        W32(c.esp + 0x48u, c.edx);  // 000A3FD5 mov [esp+0x48], edx
        c.edx = R32(c.eax + 0x8u);  // 000A3FD9 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000A3FDC mov eax, [eax+0x0C]
        W32(c.esp + 0x4Cu, c.ecx);  // 000A3FDF mov [esp+0x4C], ecx
        W32(c.esp + 0x50u, c.edx);  // 000A3FE3 mov [esp+0x50], edx
        W32(c.esp + 0x54u, c.eax);  // 000A3FE7 mov [esp+0x54], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x48u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000A3FEB movaps xmm4, [esp+0x48]
        c.esp = c.esp + 0x18u;  // 000A3FF0 add esp, 0x18
    }
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 000A3FF3 subps xmm4, xmm3
    c.xmm[0] = c.xmm[4];  // 000A3FF6 movaps xmm0, xmm4
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A3FF9 mulps xmm0, xmm4
    c.xmm[1] = c.xmm[0];  // 000A3FFC movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000A3FFF movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A4002 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A4006 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A400A addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A400E addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4012 movaps [esp+0x30], xmm0
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 000A4017 movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf_a2_r12(c.xmm[1].f[0], F(0x83EAFCu)));  // 000A4024 lahf
    if (EvenParity_a2_r12(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A4028 jnp 0x000A4078
        { uint32_t ea = (uint32_t)(0x7C8BA0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A402A movaps xmm1, [0x007C8BA0]
        { uint32_t ea = (uint32_t)(0x7C8BF0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A4031 movaps xmm2, [0x007C8BF0]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 000A4038 andnps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A403B movaps [esp+0x30], xmm1
        { float a = c.xmm[0].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A4040 rsqrtss xmm0, xmm1
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A4044 movss [esp+0x30], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A404A movaps xmm0, [esp+0x30]
        c.xmm[5] = c.xmm[0];  // 000A404F movaps xmm5, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[0].f[0];  // 000A4052 mulss xmm5, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 000A4056 mulss xmm5, xmm1
        { uint32_t ea = (uint32_t)(0x7C8BE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A405A movaps xmm1, [0x007C8BE0]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 000A4061 subss xmm1, xmm5
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A4065 mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000A4069 mulss xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A406D movaps [esp+0x20], xmm1
        c.eax = c.esp + 0x20u;  // 000A4072 lea eax, [esp+0x20]
        goto loc_000A407D;  // 000A4076 jmp 0x000A407D
    }
    c.eax = 0x7C8C20u;  // 000A4078 mov eax, 0x7C8C20
loc_000A407D:
    c.ecx = R32(c.eax);  // 000A407D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A407F mov edx, [eax+0x04]
    c.edi = R32(c.ebp + 0x8u);  // 000A4082 mov edi, [ebp+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 000A4085 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A4089 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000A408C mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000A4090 mov edx, [eax+0x0C]
    c.eax = uint32_t(R8(c.esi + 0x8Cu));  // 000A4093 movzx eax, byte ptr [esi+0x8C]
    W32(c.esp + 0x38u, c.ecx);  // 000A409A mov [esp+0x38], ecx
    c.ecx = uint32_t(R8(c.esi + 0x97u));  // 000A409E movzx ecx, byte ptr [esi+0x97]
    W32(c.esp + 0x3Cu, c.edx);  // 000A40A5 mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A40A9 movaps xmm0, [esp+0x30]
    c.edx = R32(c.esi + 0x88u);  // 000A40AE mov edx, [esi+0x88]
    c.eax = c.eax + c.edi;  // 000A40B4 add eax, edi
    c.ecx = c.ecx + c.edi;  // 000A40B6 add ecx, edi
    ua = c.eax; ub = R32(c.ebp + 0xCu);
    c.xmm[1] = c.xmm[0];  // 000A40BB movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A40BE shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000A40C2 mulps xmm4, xmm1
    c.esi = c.edx;  // 000A40C5 mov esi, edx
    if (ua >= ub) goto loc_000A41B7;  // 000A40C7 jnb 0x000A41B7
    LoadSS(c, 6, R32(0x83EB4Cu));  // 000A40CD movss xmm6, dword ptr [0x0083EB4C]
    LoadSS(c, 5, R32(c.esp + 0x3Cu));  // 000A40D5 movss xmm5, dword ptr [esp+0x3C]
    goto loc_000A40E0;  // 000A40DB jmp 0x000A40E0
loc_000A40E0:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A40E0 movups xmm1, [eax]
    c.xmm[0] = c.xmm[1];  // 000A40E3 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A40E6 subps xmm0, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A40E9 mulps xmm0, xmm4
    c.xmm[2] = c.xmm[0];  // 000A40EC movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A40EF shufps xmm2, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000A40F3 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000A40F6 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000A40FA addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A40FE addss xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000A4102 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000A4105 shufps xmm2, xmm0, 0x00
    c.xmm[0] = c.xmm[4];  // 000A4109 movaps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A410C mulps xmm0, xmm2
    c.xmm[2] = c.xmm[3];  // 000A410F movaps xmm2, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000A4112 addps xmm2, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000A4115 subps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 000A4118 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A411B mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A411E movaps xmm2, xmm0
    c.xmm[7] = c.xmm[0];  // 000A4121 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A4124 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000A4128 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000A412C addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A4130 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4134 movaps [esp+0x20], xmm0
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 000A4139 movss xmm2, dword ptr [esp+0x20]
    fa = c.xmm[6].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 000A4142 movss [esp+0x14], xmm2
    if (fa > fb) {  // 000A4148 jbe 0x000A4153
        c.xmm[2] = c.xmm[6];  // 000A414A movaps xmm2, xmm6
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 000A414D movss [esp+0x14], xmm2
    }
    x87_push(c, double(F(c.esp + 0x14u)));  // 000A4153 fld [esp+0x14]
    c.edi = c.esp + 0x30u;  // 000A4157 lea edi, [esp+0x30]
    { ST_a2_r12(c, 0) = x87_prec(c, std::sqrt(ST_a2_r12(c, 0))); }  // 000A415B fsqrt
    c.eax = c.eax + c.edx;  // 000A415D add eax, edx
    FstpF_a2_r12(c, c.esp + 0x18u);  // 000A415F fstp [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000A4163 movss xmm0, dword ptr [esp+0x18]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A4169 shufps xmm0, xmm0, 0x00
    c.xmm[7] = c.xmm[0];  // 000A416D movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[0]; c.xmm[7].u[1] = a.u[0]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[0]; }  // 000A4170 shufps xmm7, xmm0, 0x00
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000A4174 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000A417A divss xmm0, xmm2
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 000A417E divps xmm1, xmm7
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A4181 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A4185 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A4188 movups xmm0, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A418B subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A418E movups [edi], xmm0
    c.ebx = R32(c.esp + 0x30u);  // 000A4191 mov ebx, [esp+0x30]
    c.edi = c.ecx;  // 000A4195 mov edi, ecx
    W32(c.edi, c.ebx);  // 000A4197 mov [edi], ebx
    c.ebx = R32(c.esp + 0x34u);  // 000A4199 mov ebx, [esp+0x34]
    W32(c.edi + 0x4u, c.ebx);  // 000A419D mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x38u);  // 000A41A0 mov ebx, [esp+0x38]
    W32(c.edi + 0x8u, c.ebx);  // 000A41A4 mov [edi+0x08], ebx
    c.edi = R32(c.ebp + 0xCu);  // 000A41A7 mov edi, [ebp+0x0C]
    c.ecx = c.ecx + c.esi;  // 000A41AA add ecx, esi
    ua = c.eax; ub = c.edi;
    c.xmm[1] = c.xmm[5];  // 000A41AE movaps xmm1, xmm5
    if (ua < ub) goto loc_000A40E0;  // 000A41B1 jb 0x000A40E0
loc_000A41B7:
    c.edi = Pop(c);  // 000A41B7 pop edi
    c.esi = Pop(c);  // 000A41B8 pop esi
    c.ebx = Pop(c);  // 000A41B9 pop ebx
    c.esp = c.ebp;  // 000A41BA mov esp, ebp
    c.ebp = Pop(c);  // 000A41BC pop ebp
    return Ret(c, 0x18);  // 000A41BD ret 0x18
}

// apsActionDecayLineAttract_Apply (000A41C0): the particle action: particles pulled toward a line with a decaying strength
void apsActionDecayLineAttract_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A41C0 push ebp
    c.ebp = c.esp;  // 000A41C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A41C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000A41C6 sub esp, 0x54
    Push(c, c.ebx);  // 000A41C9 push ebx
    Push(c, c.esi);  // 000A41CA push esi
    Push(c, c.edi);  // 000A41CB push edi
    c.eax = R32(c.ecx + 0x4u);  // 000A41CC mov eax, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 000A41CF movss xmm1, dword ptr [eax+0x10]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 000A41D4 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000A41D9 movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000A41DF movss xmm1, dword ptr [eax+0x0C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000A41E4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A41EA movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 000A41F0 movss xmm0, dword ptr [eax+0x14]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 000A41F5 movss [esp+0x34], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000A41FB movaps xmm4, [esp+0x30]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 000A4200 movss xmm1, dword ptr [eax+0x1C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000A4205 movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A420B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 000A4211 movss xmm0, dword ptr [eax+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0x1Cu);  // 000A4216 mulss xmm0, [ebp+0x1C]
    c.esi = R32(c.ebp + 0x10u);  // 000A421B mov esi, [ebp+0x10]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000A421E movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 000A4224 movss xmm1, dword ptr [eax+0x18]
    ua = uint32_t(R8(c.esi + 0xAEu)); ub = 0x2u;
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 000A4230 movss [esp+0x34], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A4236 movaps xmm1, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 000A423B movaps [esp+0x20], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A4240 movaps [esp+0x30], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000A4245 movss [esp+0x1C], xmm0
    if ((ua & ub) == 0) {  // 000A424B jnz 0x000A42B3
        c.ecx = c.esp + 0x20u;  // 000A424D lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 000A4251 push ecx
        c.edi = c.esi + 0x10u;  // 000A4252 lea edi, [esi+0x10]
        c.edx = c.esp + 0x54u;  // 000A4255 lea edx, [esp+0x54]
        Push(c, c.edi);  // 000A4259 push edi
        Push(c, c.edx);  // 000A425A push edx
        CallAt(c, 0x00097BA0, 0x000A4260);  // 000A425B call 0x00097BA0
        c.ecx = R32(c.eax);  // 000A4260 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000A4262 mov edx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 000A4265 mov [esp+0x2C], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000A4269 mov ecx, [eax+0x08]
        W32(c.esp + 0x30u, c.edx);  // 000A426C mov [esp+0x30], edx
        c.edx = R32(c.eax + 0xCu);  // 000A4270 mov edx, [eax+0x0C]
        c.eax = c.esp + 0x3Cu;  // 000A4273 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 000A4277 push eax
        W32(c.esp + 0x38u, c.ecx);  // 000A4278 mov [esp+0x38], ecx
        c.ecx = c.esp + 0x60u;  // 000A427C lea ecx, [esp+0x60]
        Push(c, c.edi);  // 000A4280 push edi
        Push(c, c.ecx);  // 000A4281 push ecx
        W32(c.esp + 0x44u, c.edx);  // 000A4282 mov [esp+0x44], edx
        CallAt(c, 0x00097BA0, 0x000A428B);  // 000A4286 call 0x00097BA0
        c.edx = R32(c.eax);  // 000A428B mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 000A428D mov ecx, [eax+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000A4290 movaps xmm4, [esp+0x38]
        W32(c.esp + 0x48u, c.edx);  // 000A4295 mov [esp+0x48], edx
        c.edx = R32(c.eax + 0x8u);  // 000A4299 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000A429C mov eax, [eax+0x0C]
        W32(c.esp + 0x4Cu, c.ecx);  // 000A429F mov [esp+0x4C], ecx
        W32(c.esp + 0x50u, c.edx);  // 000A42A3 mov [esp+0x50], edx
        W32(c.esp + 0x54u, c.eax);  // 000A42A7 mov [esp+0x54], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x48u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A42AB movaps xmm1, [esp+0x48]
        c.esp = c.esp + 0x18u;  // 000A42B0 add esp, 0x18
    }
    c.eax = uint32_t(R8(c.esi + 0x8Cu));  // 000A42B3 movzx eax, byte ptr [esi+0x8C]
    c.ecx = uint32_t(R8(c.esi + 0x97u));  // 000A42BA movzx ecx, byte ptr [esi+0x97]
    c.edi = R32(c.ebp + 0x8u);  // 000A42C1 mov edi, [ebp+0x08]
    c.edx = R32(c.esi + 0x88u);  // 000A42C4 mov edx, [esi+0x88]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000A42CA subps xmm1, xmm4
    c.xmm[0] = c.xmm[1];  // 000A42CD movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A42D0 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A42D3 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000A42D6 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A42D9 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A42DD shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A42E1 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(0x7C8BF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A42E5 movaps xmm3, [0x007C8BF0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A42EC addss xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = 1.0f / std::sqrt(b); } }  // 000A42F0 rsqrtps xmm2, xmm0
    c.xmm[5] = c.xmm[2];  // 000A42F3 movaps xmm5, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000A42F6 mulps xmm5, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000A42F9 mulps xmm5, xmm0
    { uint32_t ea = (uint32_t)(0x7C8BE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A42FC movaps xmm0, [0x007C8BE0]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A4303 subps xmm0, xmm5
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A4306 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A4309 mulps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A430C movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 000A4311 movss xmm0, dword ptr [esp+0x20]
    c.eax = c.eax + c.edi;  // 000A4317 add eax, edi
    c.ecx = c.ecx + c.edi;  // 000A4319 add ecx, edi
    ua = c.eax; ub = R32(c.ebp + 0xCu);
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A431E shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A4322 mulps xmm1, xmm0
    c.xmm[5] = c.xmm[1];  // 000A4325 movaps xmm5, xmm1
    c.esi = c.edx;  // 000A4328 mov esi, edx
    if (ua >= ub) goto loc_000A4454;  // 000A432A jnb 0x000A4454
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 000A4330 movss xmm6, dword ptr [esp+0x3C]
loc_000A4336:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A4336 movups xmm2, [eax]
    LoadSS(c, 7, R32(0x83EB20u));  // 000A4339 movss xmm7, dword ptr [0x0083EB20]
    c.xmm[0] = c.xmm[2];  // 000A4341 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A4344 subps xmm0, xmm4
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A4347 mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 000A434A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A434D shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A4351 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A4354 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A4358 addss xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 000A435C xorps xmm3, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A435F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 000A4363 movss xmm1, dword ptr [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4369 movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 000A436E movss xmm0, dword ptr [esp+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A4374 mulss xmm1, xmm0
    if (c.xmm[3].f[0] > c.xmm[1].f[0]) goto loc_000A4388;  // 000A437B jnbe 0x000A4388
    fa = c.xmm[1].f[0]; fb = c.xmm[7].f[0];
    c.xmm[3] = c.xmm[7];  // 000A4380 movaps xmm3, xmm7
    if (fa > fb) goto loc_000A4388;  // 000A4383 jnbe 0x000A4388
    c.xmm[3] = c.xmm[1];  // 000A4385 movaps xmm3, xmm1
loc_000A4388:
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000A4388 movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A438C shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[7];  // 000A4390 movaps xmm1, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 000A4393 subss xmm1, xmm3
    c.xmm[3] = c.xmm[5];  // 000A4397 movaps xmm3, xmm5
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000A439A mulps xmm3, xmm0
    c.xmm[0] = c.xmm[4];  // 000A439D movaps xmm0, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000A43A0 addps xmm0, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000A43A3 subps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 000A43A6 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A43A9 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000A43AC movaps xmm3, xmm0
    c.xmm[7] = c.xmm[0];  // 000A43AF movaps xmm7, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000A43B2 shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000A43B6 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000A43BA addss xmm0, xmm7
    LoadSS(c, 7, R32(0x83EB4Cu));  // 000A43BE movss xmm7, dword ptr [0x0083EB4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A43C6 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A43CA movaps [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 000A43CF movss xmm0, dword ptr [esp+0x50]
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    c.xmm[3] = c.xmm[0];  // 000A43D8 movaps xmm3, xmm0
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 000A43DB movss [esp+0x14], xmm3
    if (fa > fb) {  // 000A43E1 jbe 0x000A43EC
        c.xmm[3] = c.xmm[7];  // 000A43E3 movaps xmm3, xmm7
        W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 000A43E6 movss [esp+0x14], xmm3
    }
    x87_push(c, double(F(c.esp + 0x14u)));  // 000A43EC fld [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[3].f[0];  // 000A43F0 divss xmm1, xmm3
    { ST_a2_r12(c, 0) = x87_prec(c, std::sqrt(ST_a2_r12(c, 0))); }  // 000A43F4 fsqrt
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x1Cu);  // 000A43F6 mulss xmm1, [esp+0x1C]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 000A43FC movss xmm1, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A4400 shufps xmm1, xmm1, 0x00
    c.edi = c.esp + 0x30u;  // 000A4404 lea edi, [esp+0x30]
    c.eax = c.eax + c.edx;  // 000A4408 add eax, edx
    FstpF_a2_r12(c, c.esp + 0x18u);  // 000A440A fstp [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000A440E movss xmm0, dword ptr [esp+0x18]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A4414 shufps xmm0, xmm0, 0x00
    c.xmm[7] = c.xmm[0];  // 000A4418 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[0]; c.xmm[7].u[1] = a.u[0]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[0]; }  // 000A441B shufps xmm7, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A441F movups xmm0, [ecx]
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a / b; } }  // 000A4422 divps xmm2, xmm7
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000A4425 mulps xmm2, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A4428 subps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A442B movups [edi], xmm0
    c.ebx = R32(c.esp + 0x30u);  // 000A442E mov ebx, [esp+0x30]
    c.edi = c.ecx;  // 000A4432 mov edi, ecx
    W32(c.edi, c.ebx);  // 000A4434 mov [edi], ebx
    c.ebx = R32(c.esp + 0x34u);  // 000A4436 mov ebx, [esp+0x34]
    W32(c.edi + 0x4u, c.ebx);  // 000A443A mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x38u);  // 000A443D mov ebx, [esp+0x38]
    W32(c.edi + 0x8u, c.ebx);  // 000A4441 mov [edi+0x08], ebx
    c.edi = R32(c.ebp + 0xCu);  // 000A4444 mov edi, [ebp+0x0C]
    c.ecx = c.ecx + c.esi;  // 000A4447 add ecx, esi
    ua = c.eax; ub = c.edi;
    c.xmm[1] = c.xmm[6];  // 000A444B movaps xmm1, xmm6
    if (ua < ub) goto loc_000A4336;  // 000A444E jb 0x000A4336
loc_000A4454:
    c.edi = Pop(c);  // 000A4454 pop edi
    c.esi = Pop(c);  // 000A4455 pop esi
    c.ebx = Pop(c);  // 000A4456 pop ebx
    c.esp = c.ebp;  // 000A4457 mov esp, ebp
    c.ebp = Pop(c);  // 000A4459 pop ebp
    return Ret(c, 0x18);  // 000A445A ret 0x18
}

// apsOrientToVelocity (000A4460): turns each particle to face along its velocity (0xA4D30, 0x9FC20, 0xA0340)
void apsOrientToVelocity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A4460 push ebp
    c.ebp = c.esp;  // 000A4461 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A4463 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 000A4466 sub esp, 0xD4
    c.ecx = R32(c.ebp + 0x8u);  // 000A446C mov ecx, [ebp+0x08]
    c.edx = R32(c.ebp + 0xCu);  // 000A446F mov edx, [ebp+0x0C]
    Push(c, c.ebx);  // 000A4472 push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 000A4473 mov ebx, [ebp+0x10]
    c.eax = R32(c.ebx + 0x88u);  // 000A4476 mov eax, [ebx+0x88]
    Push(c, c.esi);  // 000A447C push esi
    W32(c.esp + 0x24u, c.eax);  // 000A447D mov [esp+0x24], eax
    c.eax = uint32_t(R8(c.ebx + 0x97u));  // 000A4481 movzx eax, byte ptr [ebx+0x97]
    Push(c, c.edi);  // 000A4488 push edi
    c.edi = uint32_t(R8(c.ebx + 0x91u));  // 000A4489 movzx edi, byte ptr [ebx+0x91]
    c.esi = c.eax + c.ecx * 1;  // 000A4490 lea esi, [eax+ecx*1]
    c.eax = c.eax + c.edx;  // 000A4493 add eax, edx
    c.edi = c.edi + c.ecx;  // 000A4495 add edi, ecx
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x2Cu, c.eax);  // 000A4499 mov [esp+0x2C], eax
    if (ua == ub) goto loc_000A4630;  // 000A449D jz 0x000A4630
    goto loc_000A44B0;  // 000A44A3 jmp 0x000A44B0
loc_000A44B0:
    ua = uint32_t(R8(c.ebx + 0xAEu)); ub = 0x2u;
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A44B7 movups xmm2, [esi]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A44BA movaps [esp+0x10], xmm2
    if ((ua & ub) != 0) {  // 000A44BF jz 0x000A44FA
        c.eax = c.esp + 0x10u;  // 000A44C1 lea eax, [esp+0x10]
        Push(c, c.eax);  // 000A44C5 push eax
        c.ecx = c.ebx + 0x10u;  // 000A44C6 lea ecx, [ebx+0x10]
        Push(c, c.ecx);  // 000A44C9 push ecx
        c.edx = c.esp + 0x98u;  // 000A44CA lea edx, [esp+0x98]
        Push(c, c.edx);  // 000A44D1 push edx
        CallAt(c, 0x000A4D30, 0x000A44D7);  // 000A44D2 call 0x000A4D30
        c.ecx = R32(c.eax);  // 000A44D7 mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 000A44D9 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 000A44DD mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.edx);  // 000A44E0 mov [esp+0x20], edx
        c.ecx = R32(c.eax + 0x8u);  // 000A44E4 mov ecx, [eax+0x08]
        W32(c.esp + 0x24u, c.ecx);  // 000A44E7 mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0xCu);  // 000A44EB mov edx, [eax+0x0C]
        W32(c.esp + 0x28u, c.edx);  // 000A44EE mov [esp+0x28], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A44F2 movaps xmm2, [esp+0x1C]
        c.esp = c.esp + 0xCu;  // 000A44F7 add esp, 0x0C
    }
    c.xmm[0] = c.xmm[2];  // 000A44FA movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A44FD mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000A4500 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 000A4503 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A4506 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A450A shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A450E addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A4512 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4516 movaps [esp+0x70], xmm0
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 000A451B movss xmm1, dword ptr [esp+0x70]
    SetHigh8(c.eax, LahfOf_a2_r12(c.xmm[1].f[0], F(0x83EAFCu)));  // 000A4528 lahf
    if (EvenParity_a2_r12(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A452C jnp 0x000A4582
        { uint32_t ea = (uint32_t)(0x7C8BA0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A452E movaps xmm1, [0x007C8BA0]
        { uint32_t ea = (uint32_t)(0x7C8BF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A4535 movaps xmm3, [0x007C8BF0]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 000A453C andnps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A453F movaps [esp+0x50], xmm1
        { float a = c.xmm[0].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A4544 rsqrtss xmm0, xmm1
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 000A4548 movss [esp+0x50], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A454E movaps xmm0, [esp+0x50]
        c.xmm[4] = c.xmm[0];  // 000A4553 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 000A4556 mulss xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 000A455A mulss xmm4, xmm1
        { uint32_t ea = (uint32_t)(0x7C8BE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A455E movaps xmm1, [0x007C8BE0]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 000A4565 subss xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A4569 mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000A456D mulss xmm1, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A4571 movaps [esp+0x80], xmm1
        c.eax = c.esp + 0x80u;  // 000A4579 lea eax, [esp+0x80]
        goto loc_000A4587;  // 000A4580 jmp 0x000A4587
    }
    c.eax = 0x7C8C20u;  // 000A4582 mov eax, 0x7C8C20
loc_000A4587:
    c.ecx = R32(c.eax);  // 000A4587 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A4589 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000A458C mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A4590 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000A4593 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000A4597 mov edx, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000A459A mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000A459E mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A45A2 movaps xmm0, [esp+0x30]
    c.xmm[1] = c.xmm[0];  // 000A45A7 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A45AA shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(0x7C8C40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A45AE movaps xmm0, [0x007C8C40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000A45B5 mulps xmm2, xmm1
    c.eax = c.esp + 0x60u;  // 000A45B8 lea eax, [esp+0x60]
    c.xmm[1] = c.xmm[0];  // 000A45BC movaps xmm1, xmm0
    Push(c, c.eax);  // 000A45BF push eax
    c.ecx = c.esp + 0x14u;  // 000A45C0 lea ecx, [esp+0x14]
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A45C4 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(0x7C8C70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A45C8 movaps xmm0, [0x007C8C70]
    Push(c, c.ecx);  // 000A45CF push ecx
    c.edx = c.esp + 0xA8u;  // 000A45D0 lea edx, [esp+0xA8]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A45D7 mulps xmm0, xmm1
    Push(c, c.edx);  // 000A45DA push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A45DB movaps [esp+0x1C], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A45E0 movaps [esp+0x6C], xmm0
    CallAt(c, 0x0009FC20, 0x000A45EA);  // 000A45E5 call 0x0009FC20
    c.eax = c.esp + 0xACu;  // 000A45EA lea eax, [esp+0xAC]
    Push(c, c.eax);  // 000A45F1 push eax
    c.ecx = c.esp + 0x50u;  // 000A45F2 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 000A45F6 push ecx
    CallAt(c, 0x000A0340, 0x000A45FC);  // 000A45F7 call 0x000A0340
    c.eax = R32(c.esp + 0x54u);  // 000A45FC mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 000A4600 mov ecx, [esp+0x58]
    c.edx = c.edi;  // 000A4604 mov edx, edi
    W32(c.edx, c.eax);  // 000A4606 mov [edx], eax
    c.eax = R32(c.esp + 0x5Cu);  // 000A4608 mov eax, [esp+0x5C]
    W32(c.edx + 0x4u, c.ecx);  // 000A460C mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x60u);  // 000A460F mov ecx, [esp+0x60]
    W32(c.edx + 0x8u, c.eax);  // 000A4613 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x3Cu);  // 000A4616 mov eax, [esp+0x3C]
    c.esi = c.esi + c.eax;  // 000A461A add esi, eax
    c.edi = c.edi + c.eax;  // 000A461C add edi, eax
    c.eax = R32(c.esp + 0x40u);  // 000A461E mov eax, [esp+0x40]
    c.esp = c.esp + 0x14u;  // 000A4622 add esp, 0x14
    ua = c.esi; ub = c.eax;
    W32(c.edx + 0xCu, c.ecx);  // 000A4627 mov [edx+0x0C], ecx
    if (ua != ub) goto loc_000A44B0;  // 000A462A jnz 0x000A44B0
loc_000A4630:
    c.edi = Pop(c);  // 000A4630 pop edi
    c.esi = Pop(c);  // 000A4631 pop esi
    c.ebx = Pop(c);  // 000A4632 pop ebx
    c.esp = c.ebp;  // 000A4633 mov esp, ebp
    c.ebp = Pop(c);  // 000A4635 pop ebp
    return Ret(c);  // 000A4636 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(000A1D20) { decomp::apsActionPlaneBounce_Apply(ctx); }
DECOMP_FUNC(000A3D80) { decomp::apsActionPointAttract_Apply(ctx); }
DECOMP_FUNC(000A3F00) { decomp::apsActionLineAttract_Apply(ctx); }
DECOMP_FUNC(000A41C0) { decomp::apsActionDecayLineAttract_Apply(ctx); }
DECOMP_FUNC(000A4460) { decomp::apsOrientToVelocity(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// RcString_Reserve (0029E2D0): a ref-counted string ecx given room for the size in the first argument (ret 8): its body made (16 bytes, Z_Malloc) or unshared (RcString_MakeUnique); when larger than its capacity (+0xc) the capacity rounded up to 20, a new buffer allocated (Heap_Alloc16), the old text copied when the second argument says so, and the old buffer freed
void RcString_Reserve(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0029E2D0 push ebx
    Push(c, c.ebp);  // 0029E2D1 push ebp
    Push(c, c.esi);  // 0029E2D2 push esi
    Push(c, c.edi);  // 0029E2D3 push edi
    c.edi = c.ecx;  // 0029E2D4 mov edi, ecx
    c.eax = R32(c.edi);  // 0029E2D6 mov eax, [edi]
    c.ebp = 0u;  // 0029E2D8 xor ebp, ebp
    if (c.eax != c.ebp) goto loc_0029E2FD;  // 0029E2DC jnz 0x0029E2FD
    Push(c, 0x10u);  // 0029E2DE push 0x10
    CallAt(c, 0x00042C10, 0x0029E2E5);  // 0029E2E0 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0029E2E5 add esp, 0x04
    if (c.eax != c.ebp) {  // 0029E2EA jz 0x0029E2F9
        W32(c.eax, c.ebp);  // 0029E2EC mov [eax], ebp
        W32(c.eax + 0x4u, c.ebp);  // 0029E2EE mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.ebp);  // 0029E2F1 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ebp);  // 0029E2F4 mov [eax+0x0C], ebp
        goto loc_0029E2FB;  // 0029E2F7 jmp 0x0029E2FB
    }
    c.eax = 0u;  // 0029E2F9 xor eax, eax
loc_0029E2FB:
    W32(c.edi, c.eax);  // 0029E2FB mov [edi], eax
loc_0029E2FD:
    CallAt(c, 0x0029BDD0, 0x0029E302);  // 0029E2FD call 0x0029BDD0
    c.esi = R32(c.edi);  // 0029E302 mov esi, [edi]
    c.eax = R32(c.esi + 0xCu);  // 0029E304 mov eax, [esi+0x0C]
    c.ecx = R32(c.esp + 0x14u);  // 0029E307 mov ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax != c.ebp) ? 1u : 0u);  // 0029E30D setnz bl
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_0029E379;  // 0029E312 jl 0x0029E379
    if (c.ecx == 0x1u) {  // 0029E317 jnz 0x0029E31E
        W32(c.esi + 0xCu, c.ecx);  // 0029E319 mov [esi+0x0C], ecx
        goto loc_0029E335;  // 0029E31C jmp 0x0029E335
    }
    c.eax = c.ecx;  // 0029E31E mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0029E320 cdq
    c.ebp = 0x14u;  // 0029E321 mov ebp, 0x14
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebp; if (!d) x86_trap(c, 0x29E326, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x29E326, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x29E326, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0029E326 idiv ebp
    if (c.edx != 0) {  // 0029E32A jz 0x0029E330
        c.ecx = c.ecx - c.edx;  // 0029E32C sub ecx, edx
        c.ecx = c.ecx + c.ebp;  // 0029E32E add ecx, ebp
    }
    W32(c.esi + 0xCu, c.ecx);  // 0029E330 mov [esi+0x0C], ecx
    c.ebp = 0u;  // 0029E333 xor ebp, ebp
loc_0029E335:
    c.eax = R32(c.edi);  // 0029E335 mov eax, [edi]
    c.eax = R32(c.eax + 0xCu);  // 0029E337 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 0029E33A push eax
    CallAt(c, 0x00042C30, 0x0029E340);  // 0029E33B call 0x00042C30
    c.esp = c.esp + 0x4u;  // 0029E340 add esp, 0x04
    ua = (c.ebx & 0xFF);
    c.esi = c.eax;  // 0029E345 mov esi, eax
    if (ua == 0) goto loc_0029E362;  // 0029E347 jz 0x0029E362
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0029E349 mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) goto loc_0029E362;  // 0029E34F jz 0x0029E362
    c.ecx = R32(c.edi);  // 0029E351 mov ecx, [edi]
    c.ecx = R32(c.ecx + 0x8u);  // 0029E353 mov ecx, [ecx+0x08]
    c.edx = c.esi;  // 0029E356 mov edx, esi
loc_0029E358:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 0029E358 mov al, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 0029E35A inc ecx
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 0029E35B mov byte ptr [edx], al
    c.edx = c.edx + 1u;  // 0029E35D inc edx
    if ((c.eax & 0xFF) != 0) goto loc_0029E358;  // 0029E360 jnz 0x0029E358
loc_0029E362:
    c.edx = R32(c.edi);  // 0029E362 mov edx, [edi]
    c.eax = R32(c.edx + 0x8u);  // 0029E364 mov eax, [edx+0x08]
    if (c.eax != c.ebp) {  // 0029E369 jz 0x0029E374
        Push(c, c.eax);  // 0029E36B push eax
        CallAt(c, 0x000428D0, 0x0029E371);  // 0029E36C call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0029E371 add esp, 0x04
    }
    c.eax = R32(c.edi);  // 0029E374 mov eax, [edi]
    W32(c.eax + 0x8u, c.esi);  // 0029E376 mov [eax+0x08], esi
loc_0029E379:
    c.edi = Pop(c);  // 0029E379 pop edi
    c.esi = Pop(c);  // 0029E37A pop esi
    c.ebp = Pop(c);  // 0029E37B pop ebp
    c.ebx = Pop(c);  // 0029E37C pop ebx
    return Ret(c, 0x8);  // 0029E37D ret 0x08
}
}  // namespace decomp

DECOMP_FUNC(0029E2D0) { decomp::RcString_Reserve(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r9(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r9(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r9(c, 0));
    x87_pop(c);
}
}  // namespace

// FX_ParseEffectTexture (00238570): parses an effect's texture field
void FX_ParseEffectTexture(X86Context& c) {
    c.esp = c.esp - 0xC8u;  // 00238570 sub esp, 0xC8
    Push(c, c.ebx);  // 00238576 push ebx
    c.ebx = 0u;  // 00238577 xor ebx, ebx
    c.ecx = c.edi;  // 00238579 mov ecx, edi
    W8(c.esp + 0x8Bu, uint8_t((c.ebx & 0xFF)));  // 0023857B mov byte ptr [esp+0x8B], bl
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00238582 mov byte ptr [esp+0x0C], bl
    CallAt(c, 0x000557C0, 0x0023858B);  // 00238586 call 0x000557C0
    if (c.eax > 0x8u) goto loc_002386E3;  // 0023858E jnbe 0x002386E3
    switch (R32(c.eax * 4 + 0x2386FCu)) {  // 00238594 jmp [eax*4+0x2386FC]
    case 0x23859Bu: goto loc_0023859B;
    case 0x2385E9u: goto loc_002385E9;
    case 0x23863Du: goto loc_0023863D;
    case 0x238657u: goto loc_00238657;
    case 0x238671u: goto loc_00238671;
    case 0x23868Bu: goto loc_0023868B;
    case 0x2386E3u: goto loc_002386E3;
    case 0x2386C9u: goto loc_002386C9;
    default: return Jump(c, R32(c.eax * 4 + 0x2386FCu));
    }
loc_0023859B:
    Push(c, 0x7Fu);  // 0023859B push 0x7F
    c.eax = c.esp + 0x8u;  // 0023859D lea eax, [esp+0x08]
    Push(c, c.eax);  // 002385A1 push eax
    c.ecx = c.esp + 0x14u;  // 002385A2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002385A6 push ecx
    c.ecx = c.edi;  // 002385A7 mov ecx, edi
    CallAt(c, 0x00055880, 0x002385AE);  // 002385A9 call 0x00055880
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 002385AE mov al, byte ptr [esp+0x04]
    W8(c.esp + 0x8Bu, uint8_t((c.eax & 0xFF)));  // 002385B2 mov byte ptr [esp+0x8B], al
    c.edx = (c.eax & 0xFF);  // 002385B9 movzx edx, al
    c.eax = c.esp + 0xCu;  // 002385BC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002385C0 push eax
    c.ecx = c.esp + 0x90u;  // 002385C1 lea ecx, [esp+0x90]
    W8(c.esp + c.edx * 1 + 0x10u, uint8_t((c.ebx & 0xFF)));  // 002385C8 mov byte ptr [esp+edx*1+0x10], bl
    CallAt(c, 0x00011060, 0x002385D1);  // 002385CC call 0x00011060
    Push(c, c.eax);  // 002385D1 push eax
    CallAt(c, 0x00063530, 0x002385D7);  // 002385D2 call 0x00063530
    c.esp = c.esp + 0x4u;  // 002385D7 add esp, 0x04
    W32(c.esi, c.ebx);  // 002385DA mov [esi], ebx
    W32(c.esi + 0x4u, c.eax);  // 002385DC mov [esi+0x04], eax
    c.eax = c.esi;  // 002385DF mov eax, esi
    c.ebx = Pop(c);  // 002385E1 pop ebx
    c.esp = c.esp + 0xC8u;  // 002385E2 add esp, 0xC8
    return Ret(c);  // 002385E8 ret
loc_002385E9:
    Push(c, 0x7Fu);  // 002385E9 push 0x7F
    c.ecx = c.esp + 0x8u;  // 002385EB lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002385EF push ecx
    c.edx = c.esp + 0x14u;  // 002385F0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 002385F4 push edx
    c.ecx = c.edi;  // 002385F5 mov ecx, edi
    CallAt(c, 0x00055880, 0x002385FC);  // 002385F7 call 0x00055880
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 002385FC mov al, byte ptr [esp+0x04]
    W8(c.esp + 0x8Bu, uint8_t((c.eax & 0xFF)));  // 00238600 mov byte ptr [esp+0x8B], al
    c.eax = (c.eax & 0xFF);  // 00238607 movzx eax, al
    Push(c, 0x1u);  // 0023860A push 0x01
    c.ecx = c.esp + 0x10u;  // 0023860C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00238610 push ecx
    c.ecx = c.esp + 0xB4u;  // 00238611 lea ecx, [esp+0xB4]
    W8(c.esp + c.eax * 1 + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00238618 mov byte ptr [esp+eax*1+0x14], bl
    CallAt(c, 0x00011060, 0x00238621);  // 0023861C call 0x00011060
    Push(c, c.eax);  // 00238621 push eax
    CallAt(c, 0x00067450, 0x00238627);  // 00238622 call 0x00067450
    c.esp = c.esp + 0x8u;  // 00238627 add esp, 0x08
    W32(c.esi + 0x4u, c.eax);  // 0023862A mov [esi+0x04], eax
    W32(c.esi, 0x1u);  // 0023862D mov dword ptr [esi], 0x01
    c.eax = c.esi;  // 00238633 mov eax, esi
    c.ebx = Pop(c);  // 00238635 pop ebx
    c.esp = c.esp + 0xC8u;  // 00238636 add esp, 0xC8
    return Ret(c);  // 0023863C ret
loc_0023863D:
    c.ecx = c.edi;  // 0023863D mov ecx, edi
    CallAt(c, 0x00055800, 0x00238644);  // 0023863F call 0x00055800
    W32(c.esi + 0x4u, c.eax);  // 00238644 mov [esi+0x04], eax
    W32(c.esi, 0x2u);  // 00238647 mov dword ptr [esi], 0x02
    c.eax = c.esi;  // 0023864D mov eax, esi
    c.ebx = Pop(c);  // 0023864F pop ebx
    c.esp = c.esp + 0xC8u;  // 00238650 add esp, 0xC8
    return Ret(c);  // 00238656 ret
loc_00238657:
    c.ecx = c.edi;  // 00238657 mov ecx, edi
    CallAt(c, 0x000557C0, 0x0023865E);  // 00238659 call 0x000557C0
    W32(c.esi + 0x4u, c.eax);  // 0023865E mov [esi+0x04], eax
    W32(c.esi, 0x3u);  // 00238661 mov dword ptr [esi], 0x03
    c.eax = c.esi;  // 00238667 mov eax, esi
    c.ebx = Pop(c);  // 00238669 pop ebx
    c.esp = c.esp + 0xC8u;  // 0023866A add esp, 0xC8
    return Ret(c);  // 00238670 ret
loc_00238671:
    c.ecx = c.edi;  // 00238671 mov ecx, edi
    CallAt(c, 0x00055840, 0x00238678);  // 00238673 call 0x00055840
    FstpF_a3r9(c, c.esi + 0x4u);  // 00238678 fstp [esi+0x04]
    W32(c.esi, 0x4u);  // 0023867B mov dword ptr [esi], 0x04
    c.eax = c.esi;  // 00238681 mov eax, esi
    c.ebx = Pop(c);  // 00238683 pop ebx
    c.esp = c.esp + 0xC8u;  // 00238684 add esp, 0xC8
    return Ret(c);  // 0023868A ret
loc_0023868B:
    c.ecx = c.edi;  // 0023868B mov ecx, edi
    CallAt(c, 0x00055840, 0x00238692);  // 0023868D call 0x00055840
    FstpF_a3r9(c, c.esp + 0x4u);  // 00238692 fstp [esp+0x04]
    c.ecx = c.edi;  // 00238696 mov ecx, edi
    CallAt(c, 0x00055840, 0x0023869D);  // 00238698 call 0x00055840
    FstpF_a3r9(c, c.esp + 0x8u);  // 0023869D fstp [esp+0x08]
    c.ecx = c.edi;  // 002386A1 mov ecx, edi
    CallAt(c, 0x00055840, 0x002386A8);  // 002386A3 call 0x00055840
    FstpF_a3r9(c, c.esi + 0xCu);  // 002386A8 fstp [esi+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 002386AB mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 002386AF mov edx, [esp+0x04]
    W32(c.esi + 0x8u, c.eax);  // 002386B3 mov [esi+0x08], eax
    W32(c.esi, 0x5u);  // 002386B6 mov dword ptr [esi], 0x05
    W32(c.esi + 0x4u, c.edx);  // 002386BC mov [esi+0x04], edx
    c.eax = c.esi;  // 002386BF mov eax, esi
    c.ebx = Pop(c);  // 002386C1 pop ebx
    c.esp = c.esp + 0xC8u;  // 002386C2 add esp, 0xC8
    return Ret(c);  // 002386C8 ret
loc_002386C9:
    c.ecx = c.edi;  // 002386C9 mov ecx, edi
    CallAt(c, 0x00055800, 0x002386D0);  // 002386CB call 0x00055800
    W32(c.esi + 0x4u, c.eax);  // 002386D0 mov [esi+0x04], eax
    W32(c.esi, 0x8u);  // 002386D3 mov dword ptr [esi], 0x08
    c.eax = c.esi;  // 002386D9 mov eax, esi
    c.ebx = Pop(c);  // 002386DB pop ebx
    c.esp = c.esp + 0xC8u;  // 002386DC add esp, 0xC8
    return Ret(c);  // 002386E2 ret
loc_002386E3:
    CallAt(c, 0x00042460, 0x002386E8);  // 002386E3 call 0x00042460
    W32(c.esi + 0x4u, c.ebx);  // 002386E8 mov [esi+0x04], ebx
    W32(c.esi, 0x2u);  // 002386EB mov dword ptr [esi], 0x02
    c.eax = c.esi;  // 002386F1 mov eax, esi
    c.ebx = Pop(c);  // 002386F3 pop ebx
    c.esp = c.esp + 0xC8u;  // 002386F4 add esp, 0xC8
    return Ret(c);  // 002386FA ret
}
}  // namespace decomp

DECOMP_FUNC(00238570) { decomp::FX_ParseEffectTexture(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r10(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r10(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r10(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf_a3r10(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r10(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// CL_UpdateRumble (00298810): updates the controller rumble
void CL_UpdateRumble(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 00298810 sub esp, 0x1C
    Push(c, c.ebx);  // 00298813 push ebx
    Push(c, c.ebp);  // 00298814 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 00298815 mov ebp, [esp+0x28]
    c.ebx = 0u;  // 00298819 xor ebx, ebx
    Push(c, c.esi);  // 0029881B push esi
    Push(c, c.edi);  // 0029881C push edi
    W32(c.esp + 0x14u, c.ebx);  // 0029881D mov [esp+0x14], ebx
    c.ebp = c.ebp + 0x8u;  // 00298821 add ebp, 0x08
loc_00298824:
    c.esi = R32(c.ebp);  // 00298824 mov esi, [ebp]
    ua = c.esi; ub = c.ebx;
    c.xmm[2] = X86Xmm{};  // 00298829 xorps xmm2, xmm2
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0029882C movss [esp+0x10], xmm2
    W32(c.esp + 0x24u, c.esi);  // 00298832 mov [esp+0x24], esi
    if (ua != ub) {  // 00298836 jz 0x0029883C
        c.edi = R32(c.esi);  // 00298838 mov edi, [esi]
        goto loc_0029883E;  // 0029883A jmp 0x0029883E
    }
    c.edi = 0u;  // 0029883C xor edi, edi
loc_0029883E:
    c.eax = c.ebp + 0x4u;  // 0029883E lea eax, [ebp+0x04]
    if (c.esi == c.eax) {  // 00298843 jnz 0x00298852
        W32(c.esp + 0x28u, c.ebx);  // 00298845 mov [esp+0x28], ebx
        W32(c.esp + 0x24u, c.ebx);  // 00298849 mov [esp+0x24], ebx
        goto loc_00298AB4;  // 0029884D jmp 0x00298AB4
    }
    if (c.edi == c.ebx) goto loc_00298AB4;  // 00298854 jz 0x00298AB4
    goto loc_00298860;  // 0029885A jmp 0x00298860
loc_0029885C:
    c.esi = R32(c.esp + 0x24u);  // 0029885C mov esi, [esp+0x24]
loc_00298860:
    ua = c.edi; ub = c.ebx;
    c.eax = c.edi;  // 00298862 mov eax, edi
    if (ua != ub) {  // 00298864 jz 0x0029886C
        W32(c.esp + 0x24u, c.edi);  // 00298866 mov [esp+0x24], edi
        c.edi = R32(c.edi);  // 0029886A mov edi, [edi]
    }
    LoadSS(c, 0, R32(c.esi + 0xCu));  // 0029886C movss xmm0, dword ptr [esi+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x34u);  // 00298871 addss xmm0, [esp+0x34]
    W32(c.esp + 0x1Cu, c.eax);  // 00298877 mov [esp+0x1C], eax
    ua = uint32_t(R8(c.esi + 0x2Cu)); ub = (c.ebx & 0xFF);
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0029887E movss [esp+0x30], xmm2
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00298884 movss [esp+0x20], xmm0
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 0029888A movss [esi+0x0C], xmm0
    if (ua == ub) goto loc_002989C8;  // 0029888F jz 0x002989C8
    if (c.xmm[0].f[0] >= F(c.esi + 0x24u)) {  // 00298899 jb 0x002988D4
        c.ecx = R32(c.esi);  // 0029889B mov ecx, [esi]
        c.edx = R32(c.esi + 0x4u);  // 0029889D mov edx, [esi+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 002988A0 mov [ecx+0x04], edx
        c.ecx = R32(c.esi);  // 002988A3 mov ecx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 002988A5 mov eax, [esi+0x04]
        W32(c.eax, c.ecx);  // 002988A8 mov [eax], ecx
        W32(c.esi, c.ebx);  // 002988AA mov [esi], ebx
        W32(c.esi + 0x4u, c.ebx);  // 002988AC mov [esi+0x04], ebx
        W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) - 1u);  // 002988AF dec [ebp-0x04]
        c.ecx = c.esi + 0x28u;  // 002988B2 lea ecx, [esi+0x28]
        W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 002988B5 movss [esp+0x30], xmm2
        CallAt(c, 0x0011D640, 0x002988C0);  // 002988BB call 0x0011D640
        c.ecx = R32(0x95F5C8u);  // 002988C0 mov ecx, [0x0095F5C8]
        Push(c, c.esi);  // 002988C6 push esi
        CallAt(c, 0x00044910, 0x002988CC);  // 002988C7 call 0x00044910
        c.xmm[2] = X86Xmm{};  // 002988CC xorps xmm2, xmm2
        goto loc_00298A94;  // 002988CF jmp 0x00298A94
    }
    if (!(c.xmm[0].f[0] >= c.xmm[2].f[0])) goto loc_00298A94;  // 002988D7 jb 0x00298A94
    c.eax = R32(c.esi + 0x28u);  // 002988DD mov eax, [esi+0x28]
    if (c.eax != c.ebx) {  // 002988E2 jz 0x002988EA
        c.eax = uint32_t(R16(c.eax + 0x2u));  // 002988E4 movzx eax, word ptr [eax+0x02]
        goto loc_002988EC;  // 002988E8 jmp 0x002988EC
    }
    c.eax = 0u;  // 002988EA xor eax, eax
loc_002988EC:
    x87_push(c, double(F(c.esp + 0x20u)));  // 002988EC fld [esp+0x20]
    c.eax = c.eax - 1u;  // 002988F0 dec eax
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.esi + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d / s)); }  // 002988F3 fdiv [esi+0x24]
    W32(c.esp + 0x18u, c.eax);  // 002988F6 mov [esp+0x18], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002988FA fild [esp+0x18]
    if (int32_t(ua) < 0) {  // 002988FE jnl 0x00298906
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d + s)); }  // 00298900 fadd [0x0083EB2C]
    }
    FstpF_a3r10(c, c.esp + 0x18u);  // 00298906 fstp [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 0029890A fmul [esp+0x18]
    FstpF_a3r10(c, c.esp + 0x18u);  // 0029890E fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00298912 fld [esp+0x18]
    CallAt(c, 0x001F0BF4, 0x0029891B);  // 00298916 call 0x001F0BF4
    c.ecx = R32(c.esi + 0x28u);  // 0029891B mov ecx, [esi+0x28]
    if (c.ecx != c.ebx) {  // 00298920 jz 0x00298928
        c.ecx = uint32_t(R16(c.ecx + 0x2u));  // 00298922 movzx ecx, word ptr [ecx+0x02]
        goto loc_0029892A;  // 00298926 jmp 0x0029892A
    }
    c.ecx = 0u;  // 00298928 xor ecx, ecx
loc_0029892A:
    c.ecx = c.ecx + 0xFFFFFFFEu;  // 0029892A add ecx, 0xFFFFFFFE
    ua = c.eax; ub = c.ecx;
    c.ecx = R32(c.esi + 0x28u);  // 0029892F mov ecx, [esi+0x28]
    if (ua >= ub) goto loc_0029899C;  // 00298932 jnb 0x0029899C
    ua = c.ecx; ub = c.ebx;
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 00298936 movss xmm3, dword ptr [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0029893C cvtsi2ss xmm0, eax
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 00298940 subss xmm3, xmm0
    if (ua != ub) {  // 00298944 jz 0x0029894B
        c.ecx = c.ecx + 0x6u;  // 00298946 add ecx, 0x06
        goto loc_0029894D;  // 00298949 jmp 0x0029894D
    }
    c.ecx = 0u;  // 0029894B xor ecx, ecx
loc_0029894D:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.eax * 1)))));  // 0029894D movsx edx, byte ptr [ecx+eax*1]
    c.ecx = R32(c.esi + 0x28u);  // 00298951 mov ecx, [esi+0x28]
    LoadSS(c, 2, R32(0x83EBC4u));  // 00298954 movss xmm2, dword ptr [0x0083EBC4]
    c.edx = c.edx - 0x61u;  // 0029895C sub edx, 0x61
    ua = c.ecx; ub = c.ebx;
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00298961 cvtsi2ss xmm1, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 00298965 divss xmm1, xmm2
    if (ua != ub) {  // 00298969 jz 0x00298970
        c.ecx = c.ecx + 0x6u;  // 0029896B add ecx, 0x06
        goto loc_00298972;  // 0029896E jmp 0x00298972
    }
    c.ecx = 0u;  // 00298970 xor ecx, ecx
loc_00298972:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.eax * 1 + 0x1u)))));  // 00298972 movsx eax, byte ptr [ecx+eax*1+0x01]
    c.eax = c.eax - 0x61u;  // 00298977 sub eax, 0x61
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0029897A cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0029897E divss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 00298982 xorps xmm2, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00298985 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00298989 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0029898D addss xmm0, xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00298991 movss [esp+0x30], xmm0
    goto loc_00298A94;  // 00298997 jmp 0x00298A94
loc_0029899C:
    if (c.ecx != c.ebx) {  // 0029899E jz 0x002989A5
        c.ecx = c.ecx + 0x6u;  // 002989A0 add ecx, 0x06
        goto loc_002989A7;  // 002989A3 jmp 0x002989A7
    }
    c.ecx = 0u;  // 002989A5 xor ecx, ecx
loc_002989A7:
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.eax * 1)))));  // 002989A7 movsx ecx, byte ptr [ecx+eax*1]
    c.xmm[2] = X86Xmm{};  // 002989AB xorps xmm2, xmm2
    c.ecx = c.ecx - 0x61u;  // 002989AE sub ecx, 0x61
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002989B1 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC4u);  // 002989B5 divss xmm0, [0x0083EBC4]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002989BD movss [esp+0x30], xmm0
    goto loc_00298A94;  // 002989C3 jmp 0x00298A94
loc_002989C8:
    if (!(c.xmm[0].f[0] >= F(c.esi + 0x20u))) goto loc_00298A15;  // 002989CC jb 0x00298A15
    LoadSS(c, 1, R32(c.esi + 0x24u));  // 002989CE movss xmm1, dword ptr [esi+0x24]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002989D6 lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00298A15;  // 002989DA jnp 0x00298A15
    c.edx = R32(c.esi);  // 002989DC mov edx, [esi]
    c.eax = R32(c.esi + 0x4u);  // 002989DE mov eax, [esi+0x04]
    W32(c.edx + 0x4u, c.eax);  // 002989E1 mov [edx+0x04], eax
    c.ecx = R32(c.esi + 0x4u);  // 002989E4 mov ecx, [esi+0x04]
    c.edx = R32(c.esi);  // 002989E7 mov edx, [esi]
    W32(c.ecx, c.edx);  // 002989E9 mov [ecx], edx
    W32(c.esi, c.ebx);  // 002989EB mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 002989ED mov [esi+0x04], ebx
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) - 1u);  // 002989F0 dec [ebp-0x04]
    c.ecx = c.esi + 0x28u;  // 002989F3 lea ecx, [esi+0x28]
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 002989F6 movss [esp+0x30], xmm2
    CallAt(c, 0x0011D640, 0x00298A01);  // 002989FC call 0x0011D640
    c.ecx = R32(0x95F5C8u);  // 00298A01 mov ecx, [0x0095F5C8]
    Push(c, c.esi);  // 00298A07 push esi
    CallAt(c, 0x00044910, 0x00298A0D);  // 00298A08 call 0x00044910
    c.xmm[2] = X86Xmm{};  // 00298A0D xorps xmm2, xmm2
    goto loc_00298A94;  // 00298A10 jmp 0x00298A94
loc_00298A15:
    if (!(c.xmm[0].f[0] >= F(c.esi + 0x1Cu))) goto loc_00298A58;  // 00298A19 jb 0x00298A58
    LoadSS(c, 1, R32(c.esi + 0x24u));  // 00298A1B movss xmm1, dword ptr [esi+0x24]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[2].f[0]));  // 00298A23 lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00298A58;  // 00298A27 jnp 0x00298A58
    LoadSS(c, 1, R32(c.esi + 0x20u));  // 00298A29 movss xmm1, dword ptr [esi+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x1Cu);  // 00298A2E subss xmm1, [esi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x1Cu);  // 00298A33 subss xmm0, [esi+0x1C]
    LoadSS(c, 3, R32(c.esi + 0x14u));  // 00298A38 movss xmm3, dword ptr [esi+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00298A3D divss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 00298A41 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00298A44 subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00298A48 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 00298A4C addss xmm1, xmm3
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00298A50 movss [esp+0x30], xmm1
    goto loc_00298A94;  // 00298A56 jmp 0x00298A94
loc_00298A58:
    if (c.xmm[0].f[0] >= F(c.esi + 0x18u)) {  // 00298A5C jb 0x00298A6B
        LoadSS(c, 0, R32(c.esi + 0x14u));  // 00298A5E movss xmm0, dword ptr [esi+0x14]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00298A63 movss [esp+0x30], xmm0
        goto loc_00298A94;  // 00298A69 jmp 0x00298A94
    }
    if (c.xmm[0].f[0] >= c.xmm[2].f[0]) {  // 00298A6E jb 0x00298A8E
        LoadSS(c, 1, R32(c.esi + 0x14u));  // 00298A70 movss xmm1, dword ptr [esi+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x18u);  // 00298A75 divss xmm0, [esi+0x18]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00298A7A subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00298A7E mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00298A82 addss xmm1, xmm2
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00298A86 movss [esp+0x30], xmm1
        goto loc_00298A94;  // 00298A8C jmp 0x00298A94
    }
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00298A8E movss [esp+0x30], xmm2
loc_00298A94:
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 00298A94 movss xmm0, dword ptr [esi+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x30u);  // 00298A99 mulss xmm0, [esp+0x30]
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00298AA4 jbe 0x00298AAC
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00298AA6 movss [esp+0x10], xmm0
    }
    if (c.edi != c.ebx) goto loc_0029885C;  // 00298AAE jnz 0x0029885C
loc_00298AB4:
    c.eax = R32(0x93FCD8u);  // 00298AB4 mov eax, [0x0093FCD8]
    if (R32(c.eax + 0x20u) != c.ebx) goto loc_00298ACF;  // 00298ABC jnz 0x00298ACF
    if (uint32_t(R8(0x8DCE72u)) == (c.ebx & 0xFF)) goto loc_00298ACF;  // 00298AC4 jz 0x00298ACF
    if (R32(0x92BDF0u) != 0x5u) goto loc_00298AD5;  // 00298ACD jnz 0x00298AD5
loc_00298ACF:
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00298ACF movss [esp+0x10], xmm2
loc_00298AD5:
    c.eax = R32(0x8DCF18u);  // 00298AD5 mov eax, [0x008DCF18]
    if (c.eax != 0xFFFFFFFFu) {  // 00298ADD jz 0x00298AF6
        c.ecx = R32(c.esp + 0x10u);  // 00298ADF mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 00298AE3 mov edx, [esp+0x14]
        Push(c, c.ecx);  // 00298AE7 push ecx
        Push(c, c.edx);  // 00298AE8 push edx
        Push(c, c.eax);  // 00298AE9 push eax
        CallAt(c, 0x00055E40, 0x00298AEF);  // 00298AEA call 0x00055E40
        c.ecx = c.eax;  // 00298AEF mov ecx, eax
        CallAt(c, 0x00056A30, 0x00298AF6);  // 00298AF1 call 0x00056A30
    }
    c.eax = R32(c.esp + 0x14u);  // 00298AF6 mov eax, [esp+0x14]
    c.eax = c.eax + 1u;  // 00298AFA inc eax
    c.ebp = c.ebp + 0x10u;  // 00298AFB add ebp, 0x10
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x14u, c.eax);  // 00298B01 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00298824;  // 00298B05 jl 0x00298824
    c.edi = Pop(c);  // 00298B0B pop edi
    c.esi = Pop(c);  // 00298B0C pop esi
    c.ebp = Pop(c);  // 00298B0D pop ebp
    c.ebx = Pop(c);  // 00298B0E pop ebx
    c.esp = c.esp + 0x1Cu;  // 00298B0F add esp, 0x1C
    return Ret(c, 0x8);  // 00298B12 ret 0x08
}

// Com_EventLoop (002A40F0): handles the queued system events
void Com_EventLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002A40F0 push ebp
    c.ebp = c.esp;  // 002A40F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002A40F3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x840u;  // 002A40F6 sub esp, 0x840
    c.eax = 0u;  // 002A40FC xor eax, eax
    Push(c, c.ebx);  // 002A40FE push ebx
    W32(c.esp + 0x18u, c.eax);  // 002A40FF mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 002A4103 mov [esp+0x1C], eax
    Push(c, c.ebp);  // 002A4107 push ebp
    Push(c, c.esi);  // 002A4108 push esi
    W32(c.esp + 0x28u, c.eax);  // 002A4109 mov [esp+0x28], eax
    c.ecx = c.esp + 0x4Cu;  // 002A410D lea ecx, [esp+0x4C]
    Push(c, c.edi);  // 002A4111 push edi
    W32(c.esp + 0x28u, c.ecx);  // 002A4112 mov [esp+0x28], ecx
    W32(c.esp + 0x30u, c.eax);  // 002A4116 mov [esp+0x30], eax
    c.ecx = 0x200u;  // 002A411A mov ecx, 0x200
    c.edi = c.esp + 0x50u;  // 002A411F lea edi, [esp+0x50]
    c.esi = c.esp + 0x38u;  // 002A4123 lea esi, [esp+0x38]
    W32(c.esp + 0x34u, c.eax);  // 002A4127 mov [esp+0x34], eax
    W32(c.esp + 0x2Cu, 0x800u);  // 002A412B mov dword ptr [esp+0x2C], 0x800
    x86_rep_stos(c, kernel::g_base, 4);  // 002A4133 rep stosd
    CallAt(c, 0x0029C700, 0x002A413A);  // 002A4135 call 0x0029C700
    c.ecx = R32(c.eax + 0x4u);  // 002A413A mov ecx, [eax+0x04]
    ua = c.ecx;
    c.edi = R32(c.eax);  // 002A413F mov edi, [eax]
    c.ebx = R32(c.eax + 0x8u);  // 002A4141 mov ebx, [eax+0x08]
    c.esi = R32(c.eax + 0xCu);  // 002A4144 mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x10u);  // 002A4147 mov edx, [eax+0x10]
    c.ebp = R32(c.eax + 0x14u);  // 002A414A mov ebp, [eax+0x14]
    if (ua == 0) goto loc_002A431B;  // 002A414D jz 0x002A431B
loc_002A4153:
    if (c.ecx > 0x6u) goto loc_002A42E9;  // 002A4156 jnbe 0x002A42E9
    switch (R32(c.ecx * 4 + 0x2A4424u)) {  // 002A415C jmp [ecx*4+0x2A4424]
    case 0x2A42F9u: goto loc_002A42F9;
    case 0x2A4163u: goto loc_002A4163;
    case 0x2A4175u: goto loc_002A4175;
    case 0x2A41BBu: goto loc_002A41BB;
    case 0x2A41D8u: goto loc_002A41D8;
    case 0x2A41FDu: goto loc_002A41FD;
    case 0x2A423Du: goto loc_002A423D;
    default: return Jump(c, R32(c.ecx * 4 + 0x2A4424u));
    }
loc_002A4163:
    Push(c, c.edi);  // 002A4163 push edi
    c.eax = c.esi;  // 002A4164 mov eax, esi
    c.ecx = c.ebx;  // 002A4166 mov ecx, ebx
    CallAt(c, 0x002CD0C0, 0x002A416D);  // 002A4168 call 0x002CD0C0
    c.esp = c.esp + 0x4u;  // 002A416D add esp, 0x04
    goto loc_002A42F9;  // 002A4170 jmp 0x002A42F9
loc_002A4175:
    if (c.ebx == 0x60u) goto loc_002A42F9;  // 002A4178 jz 0x002A42F9
    if (c.ebx == 0x7Eu) goto loc_002A42F9;  // 002A4181 jz 0x002A42F9
    if ((uint32_t(R8(0x92BDF4u)) & 0x1u) != 0) {  // 002A418E jz 0x002A419F
        c.eax = 0x92E830u;  // 002A4190 mov eax, 0x92E830
        CallAt(c, 0x002C77D0, 0x002A419A);  // 002A4195 call 0x002C77D0
        goto loc_002A42F9;  // 002A419A jmp 0x002A42F9
    }
    c.eax = R32(0x92BDF0u);  // 002A419F mov eax, [0x0092BDF0]
    if (c.eax != 0) goto loc_002A42F9;  // 002A41A6 jnz 0x002A42F9
    c.eax = 0x92E830u;  // 002A41AC mov eax, 0x92E830
    CallAt(c, 0x002C77D0, 0x002A41B6);  // 002A41B1 call 0x002C77D0
    goto loc_002A42F9;  // 002A41B6 jmp 0x002A42F9
loc_002A41BB:
    c.eax = R32(0x96174Cu);  // 002A41BB mov eax, [0x0096174C]
    W32(c.eax * 4 + 0x96173Cu, R32(c.eax * 4 + 0x96173Cu) + c.ebx);  // 002A41C0 add [eax*4+0x96173C], ebx
    c.eax = R32(0x96174Cu);  // 002A41C7 mov eax, [0x0096174C]
    W32(c.eax * 4 + 0x961744u, R32(c.eax * 4 + 0x961744u) + c.esi);  // 002A41CC add [eax*4+0x961744], esi
    goto loc_002A42F9;  // 002A41D3 jmp 0x002A42F9
loc_002A41D8:
    if (int32_t(c.ebx) >= 0) {  // 002A41DA jl 0x002A41E1
        if (int32_t(c.ebx) < int32_t(0x6u)) goto loc_002A41F1;  // 002A41DF jl 0x002A41F1
    }
    Push(c, c.ebx);  // 002A41E1 push ebx
    Push(c, 0x835170u);  // 002A41E2 push 0x835170
    Push(c, 0x1u);  // 002A41E7 push 0x01
    CallAt(c, 0x002938F0, 0x002A41EE);  // 002A41E9 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002A41EE add esp, 0x0C
loc_002A41F1:
    W32(c.ebx * 4 + 0x961750u, c.esi);  // 002A41F1 mov [ebx*4+0x961750], esi
    goto loc_002A42F9;  // 002A41F8 jmp 0x002A42F9
loc_002A41FD:
    c.eax = c.ebp;  // 002A41FD mov eax, ebp
    CallAt(c, 0x002AABB0, 0x002A4204);  // 002A41FF call 0x002AABB0
    Push(c, c.ebp);  // 002A4204 push ebp
    CallAt(c, 0x000428D0, 0x002A420A);  // 002A4205 call 0x000428D0
    c.ecx = R32(0x935330u);  // 002A420A mov ecx, [0x00935330]
    c.edx = R32(0x93532Cu);  // 002A4210 mov edx, [0x0093532C]
    c.eax = c.ecx + 0x1u;  // 002A4216 lea eax, [ecx+0x01]
    c.esp = c.esp + 0x4u;  // 002A4219 add esp, 0x04
    if (int32_t(c.eax) >= int32_t(c.edx)) goto loc_002A42F9;  // 002A421E jnl 0x002A42F9
    SetLow8(c.edx, uint32_t(R8(0x82D288u)));  // 002A4224 mov dl, byte ptr [0x0082D288]
    c.esi = R32(0x935328u);  // 002A422A mov esi, [0x00935328]
    W8(c.esi + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 002A4230 mov byte ptr [esi+ecx*1], dl
    W32(0x935330u, c.eax);  // 002A4233 mov [0x00935330], eax
    goto loc_002A42F9;  // 002A4238 jmp 0x002A42F9
loc_002A423D:
    c.eax = c.ebp;  // 002A423D mov eax, ebp
    c.ebx = R32(c.eax);  // 002A423F mov ebx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 002A4241 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 002A4244 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002A4248 mov ecx, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 002A424B mov [esp+0x18], ecx
    c.ecx = R32(c.eax + 0xCu);  // 002A424F mov ecx, [eax+0x0C]
    c.eax = R32(c.eax + 0x10u);  // 002A4252 mov eax, [eax+0x10]
    W32(c.esp + 0x1Cu, c.ecx);  // 002A4255 mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.eax);  // 002A4259 mov [esp+0x20], eax
    c.eax = R32(c.esp + 0x2Cu);  // 002A425D mov eax, [esp+0x2C]
    c.ecx = c.edx - 0x14u;  // 002A4261 lea ecx, [edx-0x14]
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x10u, c.ebx);  // 002A4266 mov [esp+0x10], ebx
    W32(c.esp + 0x30u, c.ecx);  // 002A426A mov [esp+0x30], ecx
    Push(c, c.ebp);  // 002A426E push ebp
    if (ua > ub) {  // 002A426F jbe 0x002A427B
        CallAt(c, 0x000428D0, 0x002A4276);  // 002A4271 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002A4276 add esp, 0x04
        goto loc_002A42F9;  // 002A4279 jmp 0x002A42F9
    }
    c.edi = R32(c.esp + 0x2Cu);  // 002A427B mov edi, [esp+0x2C]
    c.edx = c.ecx;  // 002A427F mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 002A4281 shr ecx, 0x02
    c.esi = c.ebp + 0x14u;  // 002A4284 lea esi, [ebp+0x14]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A4287 rep movsd
    c.ecx = c.edx;  // 002A4289 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 002A428B and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002A428E rep movsb
    CallAt(c, 0x000428D0, 0x002A4295);  // 002A4290 call 0x000428D0
    c.eax = R32(0x93FCF0u);  // 002A4295 mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002A429A mov ecx, [eax+0x20]
    c.esp = c.esp + 0x4u;  // 002A429D add esp, 0x04
    if (c.ecx != 0) {  // 002A42A2 jz 0x002A42B7
        c.ecx = c.esp + 0x24u;  // 002A42A4 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 002A42A8 push ecx
        c.esi = c.esp + 0x14u;  // 002A42A9 lea esi, [esp+0x14]
        CallAt(c, 0x002A2510, 0x002A42B2);  // 002A42AD call 0x002A2510
        c.esp = c.esp + 0x4u;  // 002A42B2 add esp, 0x04
        goto loc_002A42F9;  // 002A42B5 jmp 0x002A42F9
    }
    c.ecx = R32(c.esp + 0x14u);  // 002A42B7 mov ecx, [esp+0x14]
    c.edx = c.esp + 0x24u;  // 002A42BB lea edx, [esp+0x24]
    Push(c, c.edx);  // 002A42BF push edx
    c.edx = R32(c.esp + 0x1Cu);  // 002A42C0 mov edx, [esp+0x1C]
    c.esp = c.esp - 0x14u;  // 002A42C4 sub esp, 0x14
    c.eax = c.esp;  // 002A42C7 mov eax, esp
    W32(c.eax, c.ebx);  // 002A42C9 mov [eax], ebx
    W32(c.eax + 0x4u, c.ecx);  // 002A42CB mov [eax+0x04], ecx
    c.ecx = R32(c.esp + 0x34u);  // 002A42CE mov ecx, [esp+0x34]
    W32(c.eax + 0x8u, c.edx);  // 002A42D2 mov [eax+0x08], edx
    c.edx = R32(c.esp + 0x38u);  // 002A42D5 mov edx, [esp+0x38]
    W32(c.eax + 0xCu, c.ecx);  // 002A42D9 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edx);  // 002A42DC mov [eax+0x10], edx
    CallAt(c, 0x002D5690, 0x002A42E4);  // 002A42DF call 0x002D5690
    c.esp = c.esp + 0x18u;  // 002A42E4 add esp, 0x18
    goto loc_002A42F9;  // 002A42E7 jmp 0x002A42F9
loc_002A42E9:
    Push(c, c.ecx);  // 002A42E9 push ecx
    Push(c, 0x837D1Cu);  // 002A42EA push 0x837D1C
    Push(c, 0x0u);  // 002A42EF push 0x00
    CallAt(c, 0x002938F0, 0x002A42F6);  // 002A42F1 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002A42F6 add esp, 0x0C
loc_002A42F9:
    c.esi = c.esp + 0x38u;  // 002A42F9 lea esi, [esp+0x38]
    CallAt(c, 0x0029C700, 0x002A4302);  // 002A42FD call 0x0029C700
    c.ecx = R32(c.eax + 0x4u);  // 002A4302 mov ecx, [eax+0x04]
    ua = c.ecx;
    c.edi = R32(c.eax);  // 002A4307 mov edi, [eax]
    c.ebx = R32(c.eax + 0x8u);  // 002A4309 mov ebx, [eax+0x08]
    c.esi = R32(c.eax + 0xCu);  // 002A430C mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x10u);  // 002A430F mov edx, [eax+0x10]
    c.ebp = R32(c.eax + 0x14u);  // 002A4312 mov ebp, [eax+0x14]
    if (ua != 0) goto loc_002A4153;  // 002A4315 jnz 0x002A4153
loc_002A431B:
    c.eax = c.esp + 0x10u;  // 002A431B lea eax, [esp+0x10]
    Push(c, c.eax);  // 002A431F push eax
    c.ebx = c.esp + 0x28u;  // 002A4320 lea ebx, [esp+0x28]
    c.eax = 0u;  // 002A4324 xor eax, eax
    CallAt(c, 0x002AA1C0, 0x002A432B);  // 002A4326 call 0x002AA1C0
    c.esp = c.esp + 0x4u;  // 002A432B add esp, 0x04
    if (c.eax == 0) goto loc_002A437A;  // 002A4330 jz 0x002A437A
loc_002A4332:
    c.eax = R32(c.esp + 0x10u);  // 002A4332 mov eax, [esp+0x10]
    c.ecx = c.esp + 0x24u;  // 002A4336 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 002A433A push ecx
    c.ecx = R32(c.esp + 0x18u);  // 002A433B mov ecx, [esp+0x18]
    c.esp = c.esp - 0x14u;  // 002A433F sub esp, 0x14
    c.edx = c.esp;  // 002A4342 mov edx, esp
    W32(c.edx, c.eax);  // 002A4344 mov [edx], eax
    c.eax = R32(c.esp + 0x30u);  // 002A4346 mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.ecx);  // 002A434A mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x34u);  // 002A434D mov ecx, [esp+0x34]
    W32(c.edx + 0x8u, c.eax);  // 002A4351 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x38u);  // 002A4354 mov eax, [esp+0x38]
    W32(c.edx + 0xCu, c.ecx);  // 002A4358 mov [edx+0x0C], ecx
    W32(c.edx + 0x10u, c.eax);  // 002A435B mov [edx+0x10], eax
    CallAt(c, 0x002D5690, 0x002A4363);  // 002A435E call 0x002D5690
    c.ecx = c.esp + 0x28u;  // 002A4363 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 002A4367 push ecx
    c.ebx = c.esp + 0x40u;  // 002A4368 lea ebx, [esp+0x40]
    c.eax = 0u;  // 002A436C xor eax, eax
    CallAt(c, 0x002AA1C0, 0x002A4373);  // 002A436E call 0x002AA1C0
    c.esp = c.esp + 0x1Cu;  // 002A4373 add esp, 0x1C
    if (c.eax != 0) goto loc_002A4332;  // 002A4378 jnz 0x002A4332
loc_002A437A:
    c.edx = c.esp + 0x10u;  // 002A437A lea edx, [esp+0x10]
    Push(c, c.edx);  // 002A437E push edx
    c.ebx = c.esp + 0x28u;  // 002A437F lea ebx, [esp+0x28]
    c.eax = 0x1u;  // 002A4383 mov eax, 0x01
    CallAt(c, 0x002AA1C0, 0x002A438D);  // 002A4388 call 0x002AA1C0
    c.esp = c.esp + 0x4u;  // 002A438D add esp, 0x04
    if (c.eax == 0) goto loc_002A4417;  // 002A4392 jz 0x002A4417
    c.esi = R32(0x9403E8u);  // 002A4398 mov esi, [0x009403E8]
    c.edi = c.edi;  // 002A439E mov edi, edi
loc_002A43A0:
    c.eax = R32(0x93FCF0u);  // 002A43A0 mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002A43A5 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002A43FD;  // 002A43AA jz 0x002A43FD
    c.eax = R32(c.esi + 0x20u);  // 002A43AC mov eax, [esi+0x20]
    if (c.eax != 0) {  // 002A43B1 jz 0x002A43B8
        CallAt(c, 0x002B1CA0, 0x002A43B8);  // 002A43B3 call 0x002B1CA0
    }
    c.edx = R32(c.esp + 0x10u);  // 002A43B8 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 002A43BC mov eax, [esp+0x14]
    c.esp = c.esp - 0x14u;  // 002A43C0 sub esp, 0x14
    c.ecx = c.esp;  // 002A43C3 mov ecx, esp
    W32(c.ecx, c.edx);  // 002A43C5 mov [ecx], edx
    c.edx = R32(c.esp + 0x2Cu);  // 002A43C7 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 002A43CB mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x30u);  // 002A43CE mov eax, [esp+0x30]
    W32(c.ecx + 0x8u, c.edx);  // 002A43D2 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x34u);  // 002A43D5 mov edx, [esp+0x34]
    W32(c.ecx + 0xCu, c.eax);  // 002A43D9 mov [ecx+0x0C], eax
    c.eax = c.esp + 0x38u;  // 002A43DC lea eax, [esp+0x38]
    W32(c.ecx + 0x10u, c.edx);  // 002A43E0 mov [ecx+0x10], edx
    CallAt(c, 0x002C9DE0, 0x002A43E8);  // 002A43E3 call 0x002C9DE0
    c.esi = R32(0x9403E8u);  // 002A43E8 mov esi, [0x009403E8]
    c.eax = R32(c.esi + 0x20u);  // 002A43EE mov eax, [esi+0x20]
    c.esp = c.esp + 0x14u;  // 002A43F1 add esp, 0x14
    if (c.eax == 0) goto loc_002A43FD;  // 002A43F6 jz 0x002A43FD
    CallAt(c, 0x002B1CA0, 0x002A43FD);  // 002A43F8 call 0x002B1CA0
loc_002A43FD:
    c.eax = c.esp + 0x10u;  // 002A43FD lea eax, [esp+0x10]
    Push(c, c.eax);  // 002A4401 push eax
    c.ebx = c.esp + 0x28u;  // 002A4402 lea ebx, [esp+0x28]
    c.eax = 0x1u;  // 002A4406 mov eax, 0x01
    CallAt(c, 0x002AA1C0, 0x002A4410);  // 002A440B call 0x002AA1C0
    c.esp = c.esp + 0x4u;  // 002A4410 add esp, 0x04
    if (c.eax != 0) goto loc_002A43A0;  // 002A4415 jnz 0x002A43A0
loc_002A4417:
    c.eax = c.edi;  // 002A4417 mov eax, edi
    c.edi = Pop(c);  // 002A4419 pop edi
    c.esi = Pop(c);  // 002A441A pop esi
    c.ebp = Pop(c);  // 002A441B pop ebp
    c.ebx = Pop(c);  // 002A441C pop ebx
    c.esp = c.ebp;  // 002A441D mov esp, ebp
    c.ebp = Pop(c);  // 002A441F pop ebp
    return Ret(c);  // 002A4420 ret
}

// FxParticleComponent_Update (002A46D0): updates a particle effect component
void FxParticleComponent_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002A46D0 push ebp
    c.ebp = c.esp;  // 002A46D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002A46D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 002A46D6 sub esp, 0x74
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 002A46D9 movss xmm0, dword ptr [ebp+0x08]
    Push(c, c.ebx);  // 002A46DE push ebx
    Push(c, c.esi);  // 002A46DF push esi
    Push(c, c.edi);  // 002A46E0 push edi
    c.edi = c.ecx;  // 002A46E1 mov edi, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x24u);  // 002A46E3 addss xmm0, [edi+0x24]
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 002A46E8 movss xmm1, dword ptr [edi+0x20]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 002A46F0 movss [edi+0x24], xmm0
    if (fa > fb) goto loc_002A4B39;  // 002A46F5 jnbe 0x002A4B39
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Au)));  // 002A46FB mov al, byte ptr [edi+0x2A]
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 002A46FE shr al, 0x01
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_002A4B24;  // 002A4702 jnz 0x002A4B24
    c.edx = R32(0x971804u);  // 002A4708 mov edx, [0x00971804]
    c.ecx = 0u;  // 002A470E xor ecx, ecx
    ua = c.edx; ub = c.ecx;
    c.eax = 0x80u;  // 002A4712 mov eax, 0x80
    if (ua != ub) {  // 002A4717 jz 0x002A471F
        W8(c.edi + 0x2Au, uint8_t(uint32_t(R8(c.edi + 0x2Au)) | 0x40u));  // 002A4719 or byte ptr [edi+0x2A], 0x40
        goto loc_002A4723;  // 002A471D jmp 0x002A4723
    }
    W16(c.edi + 0x2Au, uint16_t(uint32_t(R16(c.edi + 0x2Au)) | (c.eax & 0xFFFF)));  // 002A471F or word ptr [edi+0x2A], ax
loc_002A4723:
    SetLow8(c.edx, uint32_t(R8(0x97182Cu)));  // 002A4723 mov dl, byte ptr [0x0097182C]
    if ((c.edx & 0xFF) != 0) {  // 002A472B jz 0x002A4739
        W8(c.edi + 0x2Bu, uint8_t(uint32_t(R8(c.edi + 0x2Bu)) | 0x1u));  // 002A472D or byte ptr [edi+0x2B], 0x01
        W16(c.edi + 0x2Au, uint16_t(uint32_t(R16(c.edi + 0x2Au)) | (c.eax & 0xFFFF)));  // 002A4731 or word ptr [edi+0x2A], ax
        W8(c.edi + 0x2Au, uint8_t(uint32_t(R8(c.edi + 0x2Au)) & 0xBFu));  // 002A4735 and byte ptr [edi+0x2A], 0xBF
    }
    SetLow8(c.eax, uint32_t(R8(0x971838u)));  // 002A4739 mov al, byte ptr [0x00971838]
    if ((c.eax & 0xFF) != 0) {  // 002A4740 jz 0x002A4746
        W8(c.edi + 0x2Bu, uint8_t(uint32_t(R8(c.edi + 0x2Bu)) | 0x2u));  // 002A4742 or byte ptr [edi+0x2B], 0x02
    }
    c.esi = R32(c.edi + 0xCu);  // 002A4746 mov esi, [edi+0x0C]
    c.eax = c.esi;  // 002A4749 mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 002A474B and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0x18u, c.esi);  // 002A4755 mov [esp+0x18], esi
    W32(c.esp + 0x14u, c.ecx);  // 002A4759 mov [esp+0x14], ecx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002A477A;  // 002A475D jnl 0x002A477A
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 002A475F mov ebx, [eax*8+0x97A96C]
    c.edx = c.esi;  // 002A4766 mov edx, esi
    c.edx = c.edx >> 12u;  // 002A4768 shr edx, 0x0C
    if (c.edx != c.ebx) goto loc_002A477A;  // 002A476D jnz 0x002A477A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002A476F mov eax, [eax*8+0x97A968]
    W32(c.esp + 0x14u, c.eax);  // 002A4776 mov [esp+0x14], eax
loc_002A477A:
    c.edx = R32(c.esp + 0x14u);  // 002A477A mov edx, [esp+0x14]
    c.ebx = R32(c.edx + 0x22Cu);  // 002A477E mov ebx, [edx+0x22C]
    ua = c.ebx; ub = c.ecx;
    c.eax = R32(0x971828u);  // 002A4786 mov eax, [0x00971828]
    W32(c.esp + 0x10u, c.ecx);  // 002A478B mov [esp+0x10], ecx
    if (ua != ub) {  // 002A478F jz 0x002A479B
        c.ecx = R32(c.ebx + 0x8Cu);  // 002A4791 mov ecx, [ebx+0x8C]
        W32(c.esp + 0x10u, c.ecx);  // 002A4797 mov [esp+0x10], ecx
    }
    if (c.eax != 0xFFFFFFFFu) goto loc_002A4802;  // 002A479E jnz 0x002A4802
    c.edx = 0x97180Cu;  // 002A47A0 mov edx, 0x97180C
    CallAt(c, 0x00292FE0, 0x002A47AA);  // 002A47A5 call 0x00292FE0
    ua = c.ebx;
    W32(c.esp + 0x1Cu, c.eax);  // 002A47AC mov [esp+0x1C], eax
    if (ua != 0) {  // 002A47B0 jz 0x002A47C4
        c.esi = c.eax;  // 002A47B2 mov esi, eax
        c.eax = c.ebx;  // 002A47B4 mov eax, ebx
        CallAt(c, 0x0023AEA0, 0x002A47BB);  // 002A47B6 call 0x0023AEA0
        if (c.eax != 0xFFFFFFFFu) goto loc_002A47FE;  // 002A47BE jnz 0x002A47FE
        c.esi = R32(c.esp + 0x18u);  // 002A47C0 mov esi, [esp+0x18]
    }
    c.edx = R32(c.esp + 0x14u);  // 002A47C4 mov edx, [esp+0x14]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x3u)));  // 002A47C8 mov al, byte ptr [edx+0x03]
    if ((c.eax & 0xFF) == 0) goto loc_002A482D;  // 002A47CD jz 0x002A482D
    c.ecx = (c.eax & 0xFF);  // 002A47CF movzx ecx, al
    c.eax = c.esp + 0x14u;  // 002A47D2 lea eax, [esp+0x14]
    CallAt(c, 0x00278E30, 0x002A47DB);  // 002A47D6 call 0x00278E30
    CallAt(c, 0x000244C0, 0x002A47E0);  // 002A47DB call 0x000244C0
    if (c.eax == 0) goto loc_002A482D;  // 002A47E2 jz 0x002A482D
    c.esi = R32(c.esp + 0x1Cu);  // 002A47E4 mov esi, [esp+0x1C]
    CallAt(c, 0x0023AEA0, 0x002A47ED);  // 002A47E8 call 0x0023AEA0
    if (int32_t(c.eax) <= 0) goto loc_002A4829;  // 002A47EF jle 0x002A4829
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = R32(c.esp + 0x14u);  // 002A47F4 mov ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.ecx);  // 002A47F8 mov [esp+0x10], ecx
    if (ua == ub) goto loc_002A4829;  // 002A47FC jz 0x002A4829
loc_002A47FE:
    c.esi = R32(c.esp + 0x18u);  // 002A47FE mov esi, [esp+0x18]
loc_002A4802:
    c.edx = R32(c.esp + 0x10u);  // 002A4802 mov edx, [esp+0x10]
    Push(c, c.eax);  // 002A4806 push eax
    Push(c, c.esi);  // 002A4807 push esi
    Push(c, c.edx);  // 002A4808 push edx
    c.eax = c.edi;  // 002A4809 mov eax, edi
    CallAt(c, 0x000241D0, 0x002A4810);  // 002A480B call 0x000241D0
    c.ecx = R32(0x971830u);  // 002A4810 mov ecx, [0x00971830]
    c.eax = c.eax + 0x140u;  // 002A4816 add eax, 0x140
    Push(c, c.ecx);  // 002A481B push ecx
    CallAt(c, 0x00247190, 0x002A4821);  // 002A481C call 0x00247190
    c.esp = c.esp + 0x10u;  // 002A4821 add esp, 0x10
    goto loc_002A4B03;  // 002A4824 jmp 0x002A4B03
loc_002A4829:
    c.esi = R32(c.esp + 0x18u);  // 002A4829 mov esi, [esp+0x18]
loc_002A482D:
    c.eax = R32(c.edi + 0x14u);  // 002A482D mov eax, [edi+0x14]
    if (c.eax != 0) {  // 002A4832 jz 0x002A4852
        c.edx = R32(c.esp + 0x10u);  // 002A4834 mov edx, [esp+0x10]
        Push(c, 0x1u);  // 002A4838 push 0x01
        Push(c, 0xFFFFFFFFu);  // 002A483A push 0xFFFFFFFF
        Push(c, c.esi);  // 002A483C push esi
        Push(c, c.edx);  // 002A483D push edx
        Push(c, c.eax);  // 002A483E push eax
        c.eax = R32(0x971830u);  // 002A483F mov eax, [0x00971830]
        Push(c, c.eax);  // 002A4844 push eax
        CallAt(c, 0x0023C040, 0x002A484A);  // 002A4845 call 0x0023C040
        c.esp = c.esp + 0x18u;  // 002A484A add esp, 0x18
        goto loc_002A4B03;  // 002A484D jmp 0x002A4B03
    }
    c.eax = 0u;  // 002A4852 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x2Au)));  // 002A4854 mov ax, word ptr [edi+0x2A]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 002A4858 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 7u);  // 002A485A shr cl, 0x07
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_002A49E2;  // 002A4860 jz 0x002A49E2
    c.eax = c.eax >> 9u;  // 002A4866 shr eax, 0x09
    SetLow8(c.ebx, 0u);  // 002A4869 xor bl, bl
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.eax = 0x9717F4u;  // 002A486D mov eax, 0x9717F4
    if ((ua & ub) != 0) {  // 002A4872 jz 0x002A48ED
        CallAt(c, 0x00013860, 0x002A4879);  // 002A4874 call 0x00013860
        { uint32_t ea = (uint32_t)(0x82E140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002A4879 movaps xmm0, [0x0082E140]
        { uint32_t ea = (uint32_t)(0x82E160u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002A4880 movaps xmm1, [0x0082E160]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002A4887 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002A488B mulps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002A488E movaps [esp+0x40], xmm1
        { uint32_t ea = (uint32_t)(0x82E170u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002A4893 movaps xmm1, [0x0082E170]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002A489A mulps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002A489D movaps [esp+0x50], xmm1
        { uint32_t ea = (uint32_t)(0x82E180u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002A48A2 movaps xmm1, [0x0082E180]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002A48A9 mulps xmm1, xmm0
        c.eax = c.eax + 0x140u;  // 002A48AC add eax, 0x140
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002A48B1 movaps [esp+0x60], xmm1
        LoadSS(c, 0, R32(c.eax));  // 002A48B6 movss xmm0, dword ptr [eax]
        LoadSS(c, 1, R32(c.eax + 0x8u));  // 002A48BA movss xmm1, dword ptr [eax+0x08]
        LoadSS(c, 2, R32(c.eax + 0x4u));  // 002A48BF movss xmm2, dword ptr [eax+0x04]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002A48C4 movss [esp+0x2C], xmm0
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002A48CA movss [esp+0x28], xmm1
        W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 002A48D0 movss [esp+0x24], xmm2
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A48D6 movss [esp+0x20], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002A48DC movaps xmm0, [esp+0x20]
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002A48E1 movaps [esp+0x70], xmm0
        SetLow8(c.ebx, 0x1u);  // 002A48E6 mov bl, 0x01
        goto loc_002A49A8;  // 002A48E8 jmp 0x002A49A8
    }
    CallAt(c, 0x00013860, 0x002A48F2);  // 002A48ED call 0x00013860
    LoadSS(c, 0, R32(c.eax + 0x154u));  // 002A48F2 movss xmm0, dword ptr [eax+0x154]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED00u);  // 002A48FA mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 002A4902 divss xmm0, [0x0083EB60]
    c.eax = 0x9717F4u;  // 002A490A mov eax, 0x9717F4
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002A490F movss [esp+0x1C], xmm0
    CallAt(c, 0x00013860, 0x002A491A);  // 002A4915 call 0x00013860
    LoadSS(c, 0, R32(c.eax + 0x150u));  // 002A491A movss xmm0, dword ptr [eax+0x150]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED00u);  // 002A4922 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 002A492A divss xmm0, [0x0083EB60]
    c.eax = 0x9717F4u;  // 002A4932 mov eax, 0x9717F4
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002A4937 movss [esp+0x18], xmm0
    CallAt(c, 0x00013860, 0x002A4942);  // 002A493D call 0x00013860
    LoadSS(c, 0, R32(c.eax + 0x158u));  // 002A4942 movss xmm0, dword ptr [eax+0x158]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 002A494A movss xmm1, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED00u);  // 002A4950 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 002A4958 divss xmm0, [0x0083EB60]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002A4960 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 002A4966 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002A496C movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002A4972 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A4978 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002A497E movaps xmm0, [esp+0x20]
    c.eax = 0x9717F4u;  // 002A4983 mov eax, 0x9717F4
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002A4988 movaps [esp+0x30], xmm0
    CallAt(c, 0x00013860, 0x002A4992);  // 002A498D call 0x00013860
    c.edx = c.esp + 0x40u;  // 002A4992 lea edx, [esp+0x40]
    c.eax = c.eax + 0x140u;  // 002A4996 add eax, 0x140
    Push(c, c.edx);  // 002A499B push edx
    c.ecx = c.esp + 0x34u;  // 002A499C lea ecx, [esp+0x34]
    CallAt(c, 0x0029FF50, 0x002A49A5);  // 002A49A0 call 0x0029FF50
    c.esp = c.esp + 0x4u;  // 002A49A5 add esp, 0x04
loc_002A49A8:
    c.eax = R32(c.esp + 0x10u);  // 002A49A8 mov eax, [esp+0x10]
    c.edx = R32(0x971830u);  // 002A49AC mov edx, [0x00971830]
    Push(c, 0x1u);  // 002A49B2 push 0x01
    Push(c, 0xFFFFFFFFu);  // 002A49B4 push 0xFFFFFFFF
    Push(c, c.esi);  // 002A49B6 push esi
    Push(c, c.eax);  // 002A49B7 push eax
    c.ecx = c.esp + 0x50u;  // 002A49B8 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 002A49BC push ecx
    Push(c, c.edx);  // 002A49BD push edx
    CallAt(c, 0x0023C040, 0x002A49C3);  // 002A49BE call 0x0023C040
    c.esp = c.esp + 0x18u;  // 002A49C3 add esp, 0x18
    ua = c.eax;
    W32(c.edi + 0x2Cu, c.eax);  // 002A49C8 mov [edi+0x2C], eax
    if (ua == 0) goto loc_002A4B06;  // 002A49CB jz 0x002A4B06
    if ((c.ebx & 0xFF) == 0) goto loc_002A4B06;  // 002A49D3 jz 0x002A4B06
    W8(c.eax + 0x16u, uint8_t(uint32_t(R8(c.eax + 0x16u)) | 0x4u));  // 002A49D9 or byte ptr [eax+0x16], 0x04
    goto loc_002A4B06;  // 002A49DD jmp 0x002A4B06
loc_002A49E2:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 002A49E2 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 6u);  // 002A49E4 shr cl, 0x06
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 002A49EA jz 0x002A4A7C
        c.eax = R32(0x971804u);  // 002A49F0 mov eax, [0x00971804]
        LoadSS(c, 0, R32(c.eax));  // 002A49F5 movss xmm0, dword ptr [eax]
        LoadSS(c, 1, R32(c.eax + 0x8u));  // 002A49F9 movss xmm1, dword ptr [eax+0x08]
        LoadSS(c, 2, R32(c.eax + 0x4u));  // 002A49FE movss xmm2, dword ptr [eax+0x04]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A4A03 movss [esp+0x20], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002A4A09 movss [esp+0x2C], xmm0
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002A4A0F movss [esp+0x28], xmm1
        W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 002A4A15 movss [esp+0x24], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002A4A1B movaps xmm0, [esp+0x20]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002A4A20 movaps [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.eax + 0x10u));  // 002A4A25 movss xmm0, dword ptr [eax+0x10]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A4A2A movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002A4A30 movss xmm0, dword ptr [eax+0x14]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002A4A35 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 002A4A3B movss xmm0, dword ptr [eax+0x18]
        c.eax = R32(0x971830u);  // 002A4A40 mov eax, [0x00971830]
        c.edx = c.esp + 0x30u;  // 002A4A45 lea edx, [esp+0x30]
        Push(c, c.edx);  // 002A4A49 push edx
        Push(c, c.eax);  // 002A4A4A push eax
        c.eax = c.esp + 0x28u;  // 002A4A4B lea eax, [esp+0x28]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002A4A4F movss [esp+0x30], xmm0
        CallAt(c, 0x0023E620, 0x002A4A5A);  // 002A4A55 call 0x0023E620
        c.esp = c.esp + 0x8u;  // 002A4A5A add esp, 0x08
        ua = c.eax;
        W32(c.edi + 0x2Cu, c.eax);  // 002A4A5F mov [edi+0x2C], eax
        if (ua == 0) goto loc_002A4B06;  // 002A4A62 jz 0x002A4B06
        c.eax = R32(c.eax + 0x4u);  // 002A4A68 mov eax, [eax+0x04]
        SetLow16(c.ecx, uint32_t(R16(c.eax + 0x4Eu)));  // 002A4A6B mov cx, word ptr [eax+0x4E]
        SetLow16(c.ecx, (c.ecx & 0xFFFF) | 0x1u);  // 002A4A6F or cx, 0x01
        W16(c.eax + 0x4Eu, uint16_t((c.ecx & 0xFFFF)));  // 002A4A73 mov word ptr [eax+0x4E], cx
        goto loc_002A4B06;  // 002A4A77 jmp 0x002A4B06
    }
    ua = ((c.eax >> 8) & 0xFF); ub = 0x1u;
    c.eax = c.edi;  // 002A4A7F mov eax, edi
    if ((ua & ub) != 0) {  // 002A4A81 jz 0x002A4AE8
        CallAt(c, 0x000241D0, 0x002A4A88);  // 002A4A83 call 0x000241D0
        c.eax = c.eax + 0x140u;  // 002A4A88 add eax, 0x140
        c.edx = R32(c.eax);  // 002A4A8D mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 002A4A8F mov ecx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 002A4A92 mov [esp+0x30], edx
        c.edx = R32(c.eax + 0x8u);  // 002A4A96 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 002A4A99 mov eax, [eax+0x0C]
        W32(c.esp + 0x3Cu, c.eax);  // 002A4A9C mov [esp+0x3C], eax
        c.eax = R32(0x971804u);  // 002A4AA0 mov eax, [0x00971804]
        LoadSS(c, 0, R32(c.eax + 0x10u));  // 002A4AA5 movss xmm0, dword ptr [eax+0x10]
        W32(c.esp + 0x34u, c.ecx);  // 002A4AAA mov [esp+0x34], ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A4AAE movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002A4AB4 movss xmm0, dword ptr [eax+0x14]
        c.ecx = c.esp + 0x30u;  // 002A4AB9 lea ecx, [esp+0x30]
        W32(c.esp + 0x38u, c.edx);  // 002A4ABD mov [esp+0x38], edx
        c.edx = R32(0x971830u);  // 002A4AC1 mov edx, [0x00971830]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002A4AC7 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 002A4ACD movss xmm0, dword ptr [eax+0x18]
        Push(c, c.ecx);  // 002A4AD2 push ecx
        Push(c, c.edx);  // 002A4AD3 push edx
        c.eax = c.esp + 0x28u;  // 002A4AD4 lea eax, [esp+0x28]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002A4AD8 movss [esp+0x30], xmm0
        CallAt(c, 0x0023E620, 0x002A4AE3);  // 002A4ADE call 0x0023E620
        c.esp = c.esp + 0x8u;  // 002A4AE3 add esp, 0x08
        goto loc_002A4B03;  // 002A4AE6 jmp 0x002A4B03
    }
    CallAt(c, 0x000241D0, 0x002A4AED);  // 002A4AE8 call 0x000241D0
    c.ecx = R32(0x971830u);  // 002A4AED mov ecx, [0x00971830]
    c.eax = c.eax + 0x140u;  // 002A4AF3 add eax, 0x140
    Push(c, c.ecx);  // 002A4AF8 push ecx
    c.esi = c.eax;  // 002A4AF9 mov esi, eax
    CallAt(c, 0x00241200, 0x002A4B00);  // 002A4AFB call 0x00241200
    c.esp = c.esp + 0x4u;  // 002A4B00 add esp, 0x04
loc_002A4B03:
    W32(c.edi + 0x2Cu, c.eax);  // 002A4B03 mov [edi+0x2C], eax
loc_002A4B06:
    c.ecx = 0x2u;  // 002A4B06 mov ecx, 0x02
    W16(c.edi + 0x2Au, uint16_t(uint32_t(R16(c.edi + 0x2Au)) | (c.ecx & 0xFFFF)));  // 002A4B0B or word ptr [edi+0x2A], cx
    c.eax = R32(c.edi + 0x2Cu);  // 002A4B0F mov eax, [edi+0x2C]
    if (c.eax == 0) goto loc_002A4B24;  // 002A4B14 jz 0x002A4B24
    c.edx = R32(0x971834u);  // 002A4B16 mov edx, [0x00971834]
    if (c.edx == 0) goto loc_002A4B24;  // 002A4B1E jz 0x002A4B24
    W16(c.eax + 0x16u, uint16_t(uint32_t(R16(c.eax + 0x16u)) | (c.ecx & 0xFFFF)));  // 002A4B20 or word ptr [eax+0x16], cx
loc_002A4B24:
    if ((uint32_t(R8(c.edi + 0x2Au)) & 0x1u) == 0) goto loc_002A4B39;  // 002A4B28 jz 0x002A4B39
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 002A4B2A movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x8u);  // 002A4B2F subss xmm0, [ebp+0x08]
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 002A4B34 movss [edi+0x1C], xmm0
loc_002A4B39:
    c.edi = Pop(c);  // 002A4B39 pop edi
    c.esi = Pop(c);  // 002A4B3A pop esi
    c.ebx = Pop(c);  // 002A4B3B pop ebx
    c.esp = c.ebp;  // 002A4B3C mov esp, ebp
    c.ebp = Pop(c);  // 002A4B3E pop ebp
    return Ret(c, 0x4);  // 002A4B3F ret 0x04
}

// FX_AddLightComponents (002A4BC0): adds the light components of an effect
void FX_AddLightComponents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x6D0u;  // 002A4BC0 sub esp, 0x6D0
    c.eax = R32(c.esp + 0x6D8u);  // 002A4BC6 mov eax, [esp+0x6D8]
    c.ecx = R32(c.eax + 0x1F4u);  // 002A4BCD mov ecx, [eax+0x1F4]
    Push(c, c.ebx);  // 002A4BD3 push ebx
    Push(c, c.ebp);  // 002A4BD4 push ebp
    Push(c, c.esi);  // 002A4BD5 push esi
    Push(c, c.edi);  // 002A4BD6 push edi
    c.ebx = 0u;  // 002A4BD7 xor ebx, ebx
    Push(c, 0x837A08u);  // 002A4BD9 push 0x837A08
    Push(c, c.ebx);  // 002A4BDE push ebx
    Push(c, c.ecx);  // 002A4BDF push ecx
    c.edi = c.esp + 0x3Cu;  // 002A4BE0 lea edi, [esp+0x3C]
    W32(c.esp + 0x20u, c.ebx);  // 002A4BE4 mov [esp+0x20], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 002A4BE8 mov [esp+0x3C], ebx
    CallAt(c, 0x0029E1C0, 0x002A4BF1);  // 002A4BEC call 0x0029E1C0
    c.ebp = R32(c.esp + 0x30u);  // 002A4BF1 mov ebp, [esp+0x30]
    c.esi = c.esp + 0x34u;  // 002A4BF5 lea esi, [esp+0x34]
    c.ebp = c.esp + c.ebp * 4 + 0x34u;  // 002A4BF9 lea ebp, [esp+ebp*4+0x34]
    c.edx = c.esi;  // 002A4BFD mov edx, esi
    ua = c.edx; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.esi);  // 002A4C01 mov [esp+0x1C], esi
    W32(c.esp + 0x28u, c.ebp);  // 002A4C05 mov [esp+0x28], ebp
    if (ua == ub) goto loc_002A4EA3;  // 002A4C09 jz 0x002A4EA3
loc_002A4C10:
    c.eax = R32(c.esi);  // 002A4C10 mov eax, [esi]
    W32(c.esp + 0x284u, c.eax);  // 002A4C12 mov [esp+0x284], eax
    c.eax = c.esp + 0x288u;  // 002A4C19 lea eax, [esp+0x288]
    W32(c.esp + 0x280u, 0x8376B8u);  // 002A4C20 mov dword ptr [esp+0x280], 0x8376B8
    CallAt(c, 0x00023690, 0x002A4C30);  // 002A4C2B call 0x00023690
    c.eax = R32(c.esp + 0x6E8u);  // 002A4C30 mov eax, [esp+0x6E8]
    c.edi = c.esp + 0x280u;  // 002A4C37 lea edi, [esp+0x280]
    W8(c.esp + 0x4D8u, uint8_t((c.ebx & 0xFF)));  // 002A4C3E mov byte ptr [esp+0x4D8], bl
    W32(c.esp + 0x6DCu, c.ebx);  // 002A4C45 mov [esp+0x6DC], ebx
    CallAt(c, 0x00023B20, 0x002A4C51);  // 002A4C4C call 0x00023B20
    c.edx = R32(c.esp + 0x280u);  // 002A4C51 mov edx, [esp+0x280]
    c.ecx = c.esp + 0x74u;  // 002A4C58 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 002A4C5C push ecx
    c.ecx = c.esp + 0x284u;  // 002A4C5D lea ecx, [esp+0x284]
    W32(c.esp + 0x78u, c.ebx);  // 002A4C64 mov [esp+0x78], ebx
    W32(c.esp + 0x17Cu, c.ebx);  // 002A4C68 mov [esp+0x17C], ebx
    W32(c.esp + 0x280u, c.ebx);  // 002A4C6F mov [esp+0x280], ebx
    CallAt(c, R32(c.edx + 0x4u), 0x002A4C79);  // 002A4C76 call [edx+0x04]
    c.eax = c.esp + 0x178u;  // 002A4C79 lea eax, [esp+0x178]
    Push(c, c.eax);  // 002A4C80 push eax
    CallAt(c, 0x0029B320, 0x002A4C86);  // 002A4C81 call 0x0029B320
    c.eax = R32(c.esp + 0x17Cu);  // 002A4C86 mov eax, [esp+0x17C]
    c.esp = c.esp + 0x4u;  // 002A4C8D add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, c.ebx);  // 002A4C92 mov [esp+0x20], ebx
    if (ua <= ub) goto loc_002A4E58;  // 002A4C96 jbe 0x002A4E58
    c.ecx = c.esp + 0x17Cu;  // 002A4C9C lea ecx, [esp+0x17C]
    W32(c.esp + 0x18u, c.ecx);  // 002A4CA3 mov [esp+0x18], ecx
loc_002A4CA7:
    c.edx = R32(c.esp + 0x18u);  // 002A4CA7 mov edx, [esp+0x18]
    c.edi = R32(c.edx);  // 002A4CAB mov edi, [edx]
    c.esi = R32(c.edi + 0x4u);  // 002A4CAD mov esi, [edi+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 002A4CB0 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A4CB4 xor eax, eax
    if (c.ecx <= c.ebx) goto loc_002A4CD1;  // 002A4CB8 jbe 0x002A4CD1
    c.edx = R32(c.esi + 0x20u);  // 002A4CBA mov edx, [esi+0x20]
    c.ecx = c.ecx;  // 002A4CBD lea ecx, [ecx]
loc_002A4CC0:
    c.ebp = R32(c.edx);  // 002A4CC0 mov ebp, [edx]
    if (uint32_t(R16(c.ebp)) == 0x17u) goto loc_002A4CD4;  // 002A4CC7 jz 0x002A4CD4
    c.eax = c.eax + 1u;  // 002A4CC9 inc eax
    c.edx = c.edx + 0x4u;  // 002A4CCA add edx, 0x04
    if (c.eax < c.ecx) goto loc_002A4CC0;  // 002A4CCF jb 0x002A4CC0
loc_002A4CD1:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A4CD1 or eax, 0xFFFFFFFF
loc_002A4CD4:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A4CD4 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A4D05;  // 002A4CDA jz 0x002A4D05
    c.ecx = R32(c.edi);  // 002A4CDC mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A4CDE movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A4D05;  // 002A4CE5 jz 0x002A4D05
    c.edx = (c.eax & 0xFFFF);  // 002A4CE7 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A4CEA mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A4CED mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A4CF0 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A4CF3 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A4CF6 lea eax, [ecx+eax*4]
    if (c.eax == c.ebx) goto loc_002A4D05;  // 002A4CFB jz 0x002A4D05
    c.edx = R32(c.eax);  // 002A4CFD mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 002A4CFF mov [esp+0x10], edx
    goto loc_002A4D09;  // 002A4D03 jmp 0x002A4D09
loc_002A4D05:
    W32(c.esp + 0x10u, c.ebx);  // 002A4D05 mov [esp+0x10], ebx
loc_002A4D09:
    c.eax = c.edi;  // 002A4D09 mov eax, edi
    CallAt(c, 0x002990D0, 0x002A4D10);  // 002A4D0B call 0x002990D0
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 002A4D10 movzx ecx, word ptr [esi+0x1E]
    W32(c.esp + 0x2Cu, c.eax);  // 002A4D14 mov [esp+0x2C], eax
    c.eax = 0u;  // 002A4D18 xor eax, eax
    if (c.ecx <= c.ebx) goto loc_002A4D32;  // 002A4D1C jbe 0x002A4D32
    c.edx = R32(c.esi + 0x20u);  // 002A4D1E mov edx, [esi+0x20]
loc_002A4D21:
    c.ebp = R32(c.edx);  // 002A4D21 mov ebp, [edx]
    if (uint32_t(R16(c.ebp)) == 0x10u) goto loc_002A4D35;  // 002A4D28 jz 0x002A4D35
    c.eax = c.eax + 1u;  // 002A4D2A inc eax
    c.edx = c.edx + 0x4u;  // 002A4D2B add edx, 0x04
    if (c.eax < c.ecx) goto loc_002A4D21;  // 002A4D30 jb 0x002A4D21
loc_002A4D32:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A4D32 or eax, 0xFFFFFFFF
loc_002A4D35:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A4D35 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A4D64;  // 002A4D3B jz 0x002A4D64
    c.ecx = R32(c.edi);  // 002A4D3D mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A4D3F movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A4D64;  // 002A4D46 jz 0x002A4D64
    c.edx = (c.eax & 0xFFFF);  // 002A4D48 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A4D4B mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A4D4E mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A4D51 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A4D54 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A4D57 lea eax, [ecx+eax*4]
    if (c.eax == c.ebx) goto loc_002A4D64;  // 002A4D5C jz 0x002A4D64
    LoadSS(c, 0, R32(c.eax));  // 002A4D5E movss xmm0, dword ptr [eax]
    goto loc_002A4D67;  // 002A4D62 jmp 0x002A4D67
loc_002A4D64:
    c.xmm[0] = X86Xmm{};  // 002A4D64 xorps xmm0, xmm0
loc_002A4D67:
    ua = R32(c.esp + 0x10u); ub = c.ebx;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002A4D6B movss [esp+0x24], xmm0
    if (ua == ub) goto loc_002A4E2D;  // 002A4D71 jz 0x002A4E2D
    c.ecx = R32(0x95F5CCu);  // 002A4D77 mov ecx, [0x0095F5CC]
    Push(c, c.ebx);  // 002A4D7D push ebx
    Push(c, 0x30u);  // 002A4D7E push 0x30
    CallAt(c, 0x00044850, 0x002A4D85);  // 002A4D80 call 0x00044850
    c.edi = c.eax;  // 002A4D85 mov edi, eax
    if (c.edi == c.ebx) goto loc_002A4E13;  // 002A4D89 jz 0x002A4E13
    c.eax = R32(c.esp + 0x6E8u);  // 002A4D8F mov eax, [esp+0x6E8]
    c.esi = R32(c.eax + 0x1F0u);  // 002A4D96 mov esi, [eax+0x1F0]
    c.eax = R32(c.eax + 0x1F4u);  // 002A4D9C mov eax, [eax+0x1F4]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002A4DA2 movss xmm0, dword ptr [esp+0x24]
    c.edx = R32(c.esp + 0x2Cu);  // 002A4DA8 mov edx, [esp+0x2C]
    W32(c.edi + 0xCu, c.ebx);  // 002A4DAC mov [edi+0x0C], ebx
    W16(c.edi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 002A4DAF mov word ptr [edi+0x2A], bx
    W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 002A4DB3 movss [edi+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 002A4DB8 xorps xmm0, xmm0
    Push(c, 0x10u);  // 002A4DBB push 0x10
    W32(c.edi + 0x8u, c.eax);  // 002A4DBD mov [edi+0x08], eax
    W32(c.edi + 0xCu, c.esi);  // 002A4DC0 mov [edi+0x0C], esi
    W32(c.edi + 0x10u, c.edx);  // 002A4DC3 mov [edi+0x10], edx
    W32(c.edi + 0x14u, c.ebx);  // 002A4DC6 mov [edi+0x14], ebx
    W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 002A4DC9 movss [edi+0x24], xmm0
    W16(c.edi + 0x28u, uint16_t((c.ebx & 0xFFFF)));  // 002A4DCE mov word ptr [edi+0x28], bx
    W32(c.edi + 0x4u, c.ebx);  // 002A4DD2 mov [edi+0x04], ebx
    W16(c.edi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 002A4DD5 mov word ptr [edi+0x2A], bx
    W32(c.edi, 0x8376FCu);  // 002A4DD9 mov dword ptr [edi], 0x8376FC
    CallAt(c, 0x00042C10, 0x002A4DE4);  // 002A4DDF call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002A4DE4 add esp, 0x04
    if (c.eax != c.ebx) {  // 002A4DE9 jz 0x002A4DF2
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 002A4DEB mov byte ptr [eax+0x0C], bl
        c.ebp = c.eax;  // 002A4DEE mov ebp, eax
        goto loc_002A4DF4;  // 002A4DF0 jmp 0x002A4DF4
    }
    c.ebp = 0u;  // 002A4DF2 xor ebp, ebp
loc_002A4DF4:
    Push(c, c.esi);  // 002A4DF4 push esi
    Push(c, c.ebp);  // 002A4DF5 push ebp
    W32(c.esp + 0x18u, c.ebp);  // 002A4DF6 mov [esp+0x18], ebp
    CallAt(c, 0x002462B0, 0x002A4DFF);  // 002A4DFA call 0x002462B0
    c.eax = c.esp + 0x10u;  // 002A4DFF lea eax, [esp+0x10]
    Push(c, c.eax);  // 002A4E03 push eax
    c.esi = 0x988714u;  // 002A4E04 mov esi, 0x988714
    CallAt(c, 0x000138C0, 0x002A4E0E);  // 002A4E09 call 0x000138C0
    W32(c.edi + 0x2Cu, c.ebp);  // 002A4E0E mov [edi+0x2C], ebp
    goto loc_002A4E15;  // 002A4E11 jmp 0x002A4E15
loc_002A4E13:
    c.edi = 0u;  // 002A4E13 xor edi, edi
loc_002A4E15:
    c.ecx = R32(c.esp + 0x6ECu);  // 002A4E15 mov ecx, [esp+0x6EC]
    c.eax = R32(c.ecx);  // 002A4E1C mov eax, [ecx]
    if (int32_t(c.eax) < int32_t(0x10u)) {  // 002A4E21 jnl 0x002A4E29
        W32(c.ecx + c.eax * 4 + 0x4u, c.edi);  // 002A4E23 mov [ecx+eax*4+0x04], edi
        W32(c.ecx, R32(c.ecx) + 1u);  // 002A4E27 inc [ecx]
    }
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 002A4E29 inc [esp+0x14]
loc_002A4E2D:
    c.eax = R32(c.esp + 0x20u);  // 002A4E2D mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x18u);  // 002A4E31 mov edx, [esp+0x18]
    c.ecx = R32(c.esp + 0x178u);  // 002A4E35 mov ecx, [esp+0x178]
    c.eax = c.eax + 1u;  // 002A4E3C inc eax
    c.edx = c.edx + 0x4u;  // 002A4E3D add edx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 002A4E42 mov [esp+0x20], eax
    W32(c.esp + 0x18u, c.edx);  // 002A4E46 mov [esp+0x18], edx
    if (ua < ub) goto loc_002A4CA7;  // 002A4E4A jb 0x002A4CA7
    c.esi = R32(c.esp + 0x1Cu);  // 002A4E50 mov esi, [esp+0x1C]
    c.ebp = R32(c.esp + 0x28u);  // 002A4E54 mov ebp, [esp+0x28]
loc_002A4E58:
    c.eax = c.esp + 0x288u;  // 002A4E58 lea eax, [esp+0x288]
    W32(c.esp + 0x280u, 0x8376B8u);  // 002A4E5F mov dword ptr [esp+0x280], 0x8376B8
    W32(c.esp + 0x6DCu, c.ebx);  // 002A4E6A mov [esp+0x6DC], ebx
    CallAt(c, 0x000237B0, 0x002A4E76);  // 002A4E71 call 0x000237B0
    c.eax = c.esp + 0x288u;  // 002A4E76 lea eax, [esp+0x288]
    W8(c.esp + 0x4D8u, uint8_t((c.ebx & 0xFF)));  // 002A4E7D mov byte ptr [esp+0x4D8], bl
    W32(c.esp + 0x288u, 0x8376C0u);  // 002A4E84 mov dword ptr [esp+0x288], 0x8376C0
    CallAt(c, 0x000237B0, 0x002A4E94);  // 002A4E8F call 0x000237B0
    c.esi = c.esi + 0x4u;  // 002A4E94 add esi, 0x04
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.esi);  // 002A4E99 mov [esp+0x1C], esi
    if (ua != ub) goto loc_002A4C10;  // 002A4E9D jnz 0x002A4C10
loc_002A4EA3:
    c.eax = R32(c.esp + 0x14u);  // 002A4EA3 mov eax, [esp+0x14]
    c.edi = Pop(c);  // 002A4EA7 pop edi
    c.esi = Pop(c);  // 002A4EA8 pop esi
    c.ebp = Pop(c);  // 002A4EA9 pop ebp
    c.ebx = Pop(c);  // 002A4EAA pop ebx
    c.esp = c.esp + 0x6D0u;  // 002A4EAB add esp, 0x6D0
    return Ret(c, 0xC);  // 002A4EB1 ret 0x0C
}
}  // namespace decomp

DECOMP_FUNC(00298810) { decomp::CL_UpdateRumble(ctx); }
DECOMP_FUNC(002A40F0) { decomp::Com_EventLoop(ctx); }
DECOMP_FUNC(002A46D0) { decomp::FxParticleComponent_Update(ctx); }
DECOMP_FUNC(002A4BC0) { decomp::FX_AddLightComponents(ctx); }
