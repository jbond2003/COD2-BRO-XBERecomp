// Small ragdoll, memory pool, game entity, trigger, turret and command helpers in 0x225000-0x26FFFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small4.h) and in play.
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

// G_DObjGetTagLocalOrigin (0022D580): a tag's local origin: its index in the entity's DObj and the skeleton built to
// read it (in: EAX, ECX)
void G_DObjGetTagLocalOrigin(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x18u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) {
        c.esi = R32(c.ecx * 4 + 0x98A490u);
        CallAt(c, 0x0023AEA0, 0x0022D5A3);
        c.esi = c.eax;
        goto loc_0022D5AA;
    }
    c.esi = c.esi | 0xFFFFFFFFu;
loc_0022D5AA:
    CallAt(c, 0x002D7210, 0x0022D5AF);
    c.eax = R32(c.edi + 0x22Cu);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) {
        c.eax = 0u;
        goto loc_0022D5CB;
    }
    c.edx = uint32_t(R8(c.eax + 0x60u));
    c.edx = c.edx << 6u;
    c.eax = c.edx + c.ecx * 1 + 0x30u;
loc_0022D5CB:
    c.esi = c.esi << 6u;
    c.esi = c.esi + c.eax;
    c.eax = c.esi;
    LoadSS(c, 0, R32(c.eax + 0x30u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x34u));
    c.ecx = R32(c.esp + 0x10u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x38u));
    c.edx = R32(c.esp + 0x14u);
    c.eax = c.ebx;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    c.ecx = R32(c.esp + 0x18u);
    W32(c.eax + 0x8u, c.ecx);
    c.edi = Pop(c);
    W32(c.eax + 0xCu, c.edx);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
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

// Mem_InitLargeBlockPools (00234A00): the FX pools cleared and the large block pools added, one per size
void Mem_InitLargeBlockPools(X86Context& c) {
    CallAt(c, 0x0009C180, 0x00234A05);
    Push(c, 0x40u);
    Push(c, 0x1F4u);
    CallAt(c, 0x0009C050, 0x00234A11);
    Push(c, 0x80u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00234A20);
    Push(c, 0x100u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00234A2F);
    Push(c, 0x200u);
    Push(c, 0x12Cu);
    CallAt(c, 0x0009C050, 0x00234A3E);
    Push(c, 0x400u);
    Push(c, 0xC8u);
    CallAt(c, 0x0009C050, 0x00234A4D);
    Push(c, 0x800u);
    Push(c, 0x64u);
    CallAt(c, 0x0009C050, 0x00234A59);
    Push(c, 0xC00u);
    Push(c, 0x3Cu);
    CallAt(c, 0x0009C050, 0x00234A65);
    Push(c, 0x1000u);
    Push(c, 0x32u);
    CallAt(c, 0x0009C050, 0x00234A71);
    c.esp = c.esp + 0x40u;
    Push(c, 0x1400u);
    Push(c, 0x32u);
    CallAt(c, 0x0009C050, 0x00234A80);
    Push(c, 0x1800u);
    Push(c, 0x1Eu);
    CallAt(c, 0x0009C050, 0x00234A8C);
    Push(c, 0x1C00u);
    Push(c, 0x1Eu);
    CallAt(c, 0x0009C050, 0x00234A98);
    Push(c, 0x2000u);
    Push(c, 0x32u);
    CallAt(c, 0x0009C050, 0x00234AA4);
    Push(c, 0x4000u);
    Push(c, 0xFu);
    CallAt(c, 0x0009C050, 0x00234AB0);
    c.esp = c.esp + 0x28u;
    return Ret(c);
}

// GScr_EmptyStub174 (00234AD0): an empty script function
void GScr_EmptyStub174(X86Context& c) {
    return Ret(c);
}

// GScr_EmptyStub173 (00234AE0): an empty script function
void GScr_EmptyStub173(X86Context& c) {
    return Ret(c);
}

// RE_EmptyStub_236550 (00236550): an empty renderer function (ret 4)
void RE_EmptyStub_236550(X86Context& c) {
    return Ret(c, 0x4);
}

// Mem_InitSmallBlockPools (00236C80): the FX particle library set up and the small block pools added, then the large
// ones; the pool heap made from a zone block (in: EBX)
void Mem_InitSmallBlockPools(X86Context& c) {
    uint32_t ua = 0;
    ua = (c.ebx & 0xFF);
    W8(0x95F6DCu, uint8_t((c.ebx & 0xFF)));
    if (ua != 0) {
        c.eax = 0x400000u;
    }
    Push(c, c.eax);
    CallAt(c, 0x0009B680, 0x00236C95);
    Push(c, 0x1F4u);
    CallAt(c, 0x0009B690, 0x00236C9F);
    Push(c, 0xFAu);
    CallAt(c, 0x0009B6A0, 0x00236CA9);
    Push(c, 0xC8u);
    CallAt(c, 0x0009B6B0, 0x00236CB3);
    c.esp = c.esp + 0x10u;
    CallAt(c, 0x0009C070, 0x00236CBB);
    if ((c.ebx & 0xFF) != 0) {
        CallAt(c, 0x00234A00, 0x00236CC4);
        goto loc_00236CFC;
    }
    Push(c, 0x10u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00236CD2);
    Push(c, 0x20u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00236CDE);
    Push(c, 0x40u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00236CEA);
    Push(c, 0x80u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00236CF9);
    c.esp = c.esp + 0x20u;
loc_00236CFC:
    Push(c, 0x494u);
    CallAt(c, 0x00042C10, 0x00236D06);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        Push(c, 0x40000u);
        c.ecx = c.eax;
        CallAt(c, 0x00042DA0, 0x00236D19);
        W32(0x95F6D8u, c.eax);
        return Ret(c);
    }
    W32(0x95F6D8u, 0x0u);
    return Ret(c);
}

// SpawnVars_Copy (00248080): (ESI to, EDI from): two script strings assigned, the fields copied and the bit fields of
// the word at +0x3C merged (in: EDI, ESI)
void SpawnVars_Copy(X86Context& c) {
    Push(c, c.edi);
    c.ecx = c.esi;
    CallAt(c, 0x0011D600, 0x00248088);
    c.eax = c.edi + 0x4u;
    Push(c, c.eax);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D600, 0x00248094);
    c.ecx = R32(c.edi + 0x3Cu);
    c.edx = R32(c.esi + 0x3Cu);
    c.ecx = c.ecx << 2u;
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);
    c.ecx = c.ecx ^ c.edx;
    c.ecx = c.ecx & 0x30000000u;
    c.edx = c.edx ^ c.ecx;
    W32(c.esi + 0x3Cu, c.edx);
    c.edx = R32(c.edi + 0x8u);
    W32(c.esi + 0x8u, c.edx);
    c.eax = R32(c.edi + 0xCu);
    W32(c.esi + 0xCu, c.eax);
    c.ecx = R32(c.edi + 0x14u);
    W32(c.esi + 0x14u, c.ecx);
    c.edx = R32(c.edi + 0x18u);
    W32(c.esi + 0x18u, c.edx);
    c.eax = R32(c.edi + 0x1Cu);
    W32(c.esi + 0x1Cu, c.eax);
    c.ecx = R32(c.edi + 0x20u);
    W32(c.esi + 0x20u, c.ecx);
    c.edx = R32(c.edi + 0x24u);
    W32(c.esi + 0x24u, c.edx);
    c.eax = R32(c.edi + 0x28u);
    W32(c.esi + 0x28u, c.eax);
    c.ecx = R32(c.edi + 0x2Cu);
    W32(c.esi + 0x2Cu, c.ecx);
    c.edx = R32(c.edi + 0x30u);
    W32(c.esi + 0x30u, c.edx);
    c.eax = R32(c.edi + 0x34u);
    W32(c.esi + 0x34u, c.eax);
    c.ecx = R32(c.edi + 0x38u);
    c.eax = R32(c.esi + 0x3Cu);
    W32(c.esi + 0x38u, c.ecx);
    c.edx = R32(c.edi + 0x3Cu);
    c.edx = c.edx << 18u;
    c.edx = uint32_t(int32_t(c.edx) >> 18u);
    c.edx = c.edx ^ c.eax;
    c.edx = c.edx & 0x3FFFu;
    c.eax = c.eax ^ c.edx;
    W32(c.esi + 0x3Cu, c.eax);
    c.ecx = R32(c.edi + 0x3Cu);
    c.ecx = c.ecx << 4u;
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);
    c.ecx = c.ecx ^ c.eax;
    c.ecx = c.ecx & 0xFFFC000u;
    c.ecx = c.ecx ^ c.eax;
    W32(c.esi + 0x3Cu, c.ecx);
    return Ret(c);
}

// G_EmptyStub_248410 (00248410): does nothing
void G_EmptyStub_248410(X86Context& c) {
    return Ret(c);
}

// Ent_Callback348Stub2 (00248A30): an empty entity callback
void Ent_Callback348Stub2(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyStub_248C10 (00248C10): an empty console command
void Cmd_EmptyStub_248C10(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyStub_248C40 (00248C40): an empty console command
void Cmd_EmptyStub_248C40(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyStub_248C50 (00248C50): an empty console command
void Cmd_EmptyStub_248C50(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyStub_248CA0 (00248CA0): an empty console command
void Cmd_EmptyStub_248CA0(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyStub_248CB0 (00248CB0): an empty console command
void Cmd_EmptyStub_248CB0(X86Context& c) {
    return Ret(c);
}

// Cmd_ToggleDebugView5_f (00248CC0): the renderer's debug view mode toggled between 5 and 0
void Cmd_ToggleDebugView5_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248CC5);
    if (c.eax == 0x5u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248CD1);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x5u);
    CallAt(c, 0x00045610, 0x00248CDC);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleDebugView4_f (00248CE0): the renderer's debug view mode toggled between 4 and 0
void Cmd_ToggleDebugView4_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248CE5);
    if (c.eax == 0x4u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248CF1);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x4u);
    CallAt(c, 0x00045610, 0x00248CFC);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleDebugView3_f (00248D00): the renderer's debug view mode toggled between 3 and 0
void Cmd_ToggleDebugView3_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248D05);
    if (c.eax == 0x3u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248D11);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x3u);
    CallAt(c, 0x00045610, 0x00248D1C);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleDebugView1_f (00248D20): the renderer's debug view mode toggled between 1 and 0
void Cmd_ToggleDebugView1_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248D25);
    if (c.eax == 0x1u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248D31);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x1u);
    CallAt(c, 0x00045610, 0x00248D3C);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleDebugView2_f (00248D40): the renderer's debug view mode toggled between 2 and 0
void Cmd_ToggleDebugView2_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248D45);
    if (c.eax == 0x2u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248D51);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x2u);
    CallAt(c, 0x00045610, 0x00248D5C);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleFlag902B68To2_f (00248D60): the byte 0x902B68 toggled between 2 and 0 (in: EAX)
void Cmd_ToggleFlag902B68To2_f(X86Context& c) {
    SetLow8(c.eax, (uint32_t(R8(0x902B68u)) == 0x2u) ? 1u : 0u);
    SetLow8(c.eax, (c.eax & 0xFF) - 1u);
    c.eax = c.eax & 0x2u;
    W8(0x902B68u, uint8_t((c.eax & 0xFF)));
    return Ret(c);
}

// Cmd_EmptyStub_248D80 (00248D80): an empty console command
void Cmd_EmptyStub_248D80(X86Context& c) {
    return Ret(c);
}

// Cmd_ToggleFlag902B68To1_f (00248DA0): the byte 0x902B68 set to 1 unless it is 1, else 0 (in: EAX)
void Cmd_ToggleFlag902B68To1_f(X86Context& c) {
    SetLow8(c.eax, (uint32_t(R8(0x902B68u)) != 0x1u) ? 1u : 0u);
    W8(0x902B68u, uint8_t((c.eax & 0xFF)));
    return Ret(c);
}

// Cmd_EmptyStub_248DC0 (00248DC0): an empty console command
void Cmd_EmptyStub_248DC0(X86Context& c) {
    return Ret(c);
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

// Actor_ExitProne (0024AFE0): (EDI actor, EAX blend time): the actor's prone transition timers (+0x198..+0x1A0) ended
// or restarted at its current prone blend (in: EDI, EAX)
void Actor_ExitProne(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.edi + 0x198u;
    c.ebx = c.eax;
    c.eax = R32(c.esi + 0x4u);
    c.edx = 0u;
    if (c.eax == c.edx) goto loc_0024B06F;
    if (R32(c.esi) != c.edx) goto loc_0024B06F;
    c.ecx = R32(c.esi + 0x8u);
    if (c.ecx == c.edx) goto loc_0024B01D;
    if (int32_t(c.ecx) < int32_t(c.edx)) {
        c.eax = c.eax - c.ecx;
        if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_0024B01D;
        W32(c.esi + 0x4u, c.edx);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.ecx = c.ecx + c.eax;
    if (int32_t(c.ecx) >= int32_t(R32(0x98540Cu))) goto loc_0024B01D;
    W32(c.esi + 0x8u, c.edx);
loc_0024B01D:
    c.eax = R32(c.edi + 0x1A0u);
    if (c.eax == c.edx) goto loc_0024B05B;
    if (c.ebx == c.eax) goto loc_0024B05B;
    c.ecx = R32(0x98540Cu);
    CallAt(c, 0x002AD770, 0x0024B036);
    c.ecx = R32(0x98540Cu);
    c.xmm[1].f[0] = float(int32_t(c.ebx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    c.ecx = c.ecx - c.eax;
    c.ebx = 0u - c.ebx;
    c.esi = Pop(c);
    W32(c.edi + 0x1A0u, c.ebx);
    W32(c.edi + 0x19Cu, c.ecx);
    c.ebx = Pop(c);
    return Ret(c);
loc_0024B05B:
    c.edx = R32(0x98540Cu);
    c.ebx = 0u - c.ebx;
    W32(c.edi + 0x19Cu, c.edx);
    W32(c.edi + 0x1A0u, c.ebx);
loc_0024B06F:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Vehicle_ResetMotionState (0024BFD0): the vehicle's motion fields reset (in: ECX)
void Vehicle_ResetMotionState(X86Context& c) {
    c.eax = R32(c.ecx + 0x248u);
    c.edx = R32(c.ecx + 0x140u);
    W32(c.eax + 0xC0u, c.edx);
    c.edx = R32(c.ecx + 0x144u);
    c.eax = c.eax + 0xC0u;
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.ecx + 0x148u);
    W32(c.eax + 0x8u, c.edx);
    c.edx = R32(c.ecx + 0x140u);
    W32(c.eax + 0x10u, c.edx);
    c.edx = R32(c.ecx + 0x144u);
    W32(c.eax + 0x14u, c.edx);
    c.edx = R32(c.ecx + 0x148u);
    W32(c.eax + 0x18u, c.edx);
    c.edx = R32(c.ecx + 0x150u);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x20u, c.edx);
    c.edx = R32(c.ecx + 0x154u);
    W32(c.eax + 0x24u, c.edx);
    c.edx = R32(c.ecx + 0x158u);
    W32(c.eax + 0x28u, c.edx);
    c.edx = R32(c.ecx + 0x150u);
    W32(c.eax + 0x30u, c.edx);
    c.edx = R32(c.ecx + 0x154u);
    W32(c.eax + 0x34u, c.edx);
    c.ecx = R32(c.ecx + 0x158u);
    W32(c.eax + 0x38u, c.ecx);
    W32(c.eax + 0x48u, c.xmm[0].u[0]);
    W32(c.eax + 0x44u, c.xmm[0].u[0]);
    W32(c.eax + 0x40u, c.xmm[0].u[0]);
    W32(c.eax + 0x58u, c.xmm[0].u[0]);
    W32(c.eax + 0x54u, c.xmm[0].u[0]);
    W32(c.eax + 0x50u, c.xmm[0].u[0]);
    c.ecx = 0u;
    W32(c.eax + 0x60u, c.xmm[0].u[0]);
    W32(c.eax + 0x78u, c.xmm[0].u[0]);
    W32(c.eax + 0x90u, c.ecx);
    W32(c.eax + 0x64u, c.xmm[0].u[0]);
    W32(c.eax + 0x7Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x94u, c.ecx);
    W32(c.eax + 0x68u, c.xmm[0].u[0]);
    W32(c.eax + 0x80u, c.xmm[0].u[0]);
    W32(c.eax + 0x98u, c.ecx);
    W32(c.eax + 0x6Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x84u, c.xmm[0].u[0]);
    W32(c.eax + 0x9Cu, c.ecx);
    W32(c.eax + 0x70u, c.xmm[0].u[0]);
    W32(c.eax + 0x88u, c.xmm[0].u[0]);
    W32(c.eax + 0xA0u, c.ecx);
    W32(c.eax + 0x74u, c.xmm[0].u[0]);
    W32(c.eax + 0x8Cu, c.xmm[0].u[0]);
    W32(c.eax + 0xA4u, c.ecx);
    return Ret(c);
}

// Cmd_NglToggleShader_f (0024D160): with two arguments, the second (copied to a local buffer) names an ngl shader to
// toggle
void Cmd_NglToggleShader_f(X86Context& c) {
    c.eax = R32(0x934248u);
    c.esp = c.esp - 0x100u;
    if (c.eax == 0x2u) {
        c.eax = R32(0x92DF94u);
        Push(c, 0xFFu);
        Push(c, c.eax);
        c.ecx = c.esp + 0x8u;
        Push(c, c.ecx);
        CallAt(c, 0x001EED80, 0x0024D185);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        W8(c.esp + 0x10Fu, uint8_t(0x0u));
        CallAt(c, 0x00045F40, 0x0024D197);
        c.esp = c.esp + 0x10u;
    }
    c.esp = c.esp + 0x100u;
    return Ret(c);
}

// Cmd_SetTextureMip_f (0024D1B0): with two arguments, the second (a number) is set as the texture mip
void Cmd_SetTextureMip_f(X86Context& c) {
    c.eax = R32(0x934248u);
    c.esp = c.esp - 0x100u;
    if (c.eax == 0x2u) {
        c.eax = R32(0x92DF94u);
        Push(c, 0xFFu);
        Push(c, c.eax);
        c.ecx = c.esp + 0x8u;
        Push(c, c.ecx);
        CallAt(c, 0x001EED80, 0x0024D1D5);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        W8(c.esp + 0x10Fu, uint8_t(0x0u));
        CallAt(c, 0x001EEB81, 0x0024D1E7);
        Push(c, c.eax);
        CallAt(c, 0x00045630, 0x0024D1ED);
        c.esp = c.esp + 0x14u;
    }
    c.esp = c.esp + 0x100u;
    return Ret(c);
}

// Veh_GetEntTankInfo (0024DB50): (stack: entity handle, ESI out, EDI out): whether the entity is a tank vehicle with
// a turret; its index and a flag written out (in: ESI, EDI)
void Veh_GetEntTankInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x986008u);
    if (c.eax == 0) {
        SetLow8(c.eax, 0u);
        return Ret(c);
    }
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);
    if (int32_t(ua) >= int32_t(ub)) goto loc_0024DB86;
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.ebx) goto loc_0024DB86;
    c.edx = R32(c.eax * 8 + 0x97A968u);
loc_0024DB86:
    c.ecx = R32(c.edx + 0x248u);
    if (c.ecx == 0) goto loc_0024DC0C;
    c.eax = R32(c.edx + 0x350u);
    if (int32_t(c.eax) <= 0) goto loc_0024DC0C;
    c.eax = R32(c.edx + 0x1A0u);
    if (c.eax != 0) goto loc_0024DC0C;
    c.eax = R32(c.ecx + 0x170u);
    if (c.eax == 0) goto loc_0024DC0C;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x178u)))));
    c.eax = R32(c.eax * 4 + 0x950A28u);
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x20u)));
    if ((c.eax & 0xFFFF) != 0x2u) {
        if ((c.eax & 0xFFFF) != 0x1u) goto loc_0024DC0C;
    }
    c.eax = R32(c.ecx + 0x190u);
    if (c.eax == 0) goto loc_0024DC0C;
    if (c.esi != 0) {
        c.ebx = R32(0x98537Cu);
        c.edx = c.ecx;
        c.edx = c.edx - c.ebx;
        c.eax = 0x4EC4EC4Fu;
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
        c.edx = uint32_t(int32_t(c.edx) >> 8u);
        c.eax = c.edx;
        c.eax = c.eax >> 31u;
        c.eax = c.eax + c.edx;
        W32(c.esi, c.eax);
    }
    if (c.edi != 0) {
        c.eax = R32(c.ecx + 0x194u);
        SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);
        W8(c.edi, uint8_t((c.ecx & 0xFF)));
    }
    SetLow8(c.eax, 0x1u);
    c.ebx = Pop(c);
    return Ret(c);
loc_0024DC0C:
    SetLow8(c.eax, 0u);
    c.ebx = Pop(c);
    return Ret(c);
}

// Cmd_MenuResponse_f (0024EA60): a menu response command: the menu and response strings sent to the player entity as
// a script notify
void Cmd_MenuResponse_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);
    c.esp = c.esp - 0x108u;
    ua = c.eax; ub = 0x3u;
    Push(c, c.ebx);
    if (ua != ub) {
        W8(c.esp + 0xCu, uint8_t(0x0u));
        W32(c.esp + 0x8Cu, 0x646162u);
        goto loc_0024EAF8;
    }
    c.eax = R32(0x92DF94u);
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    CallAt(c, 0x001EED80, 0x0024EA95);
    c.edx = c.esp + 0x18u;
    c.ebx = 0u;
    Push(c, c.edx);
    W8(c.esp + 0x9Bu, uint8_t((c.ebx & 0xFF)));
    CallAt(c, 0x001EEB81, 0x0024EAA8);
    c.esp = c.esp + 0x10u;
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0024EACB;
    if (int32_t(c.eax) >= int32_t(0x1u)) goto loc_0024EACB;
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = c.eax + 0x272u;
    c.esi = 0x80u;
    c.edi = c.esp + 0x14u;
    CallAt(c, 0x002B8390, 0x0024EAC9);
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_0024EACB:
    ua = R32(0x934248u); ub = 0x2u;
    c.eax = 0x82DFEBu;
    if (ua > ub) {
        c.eax = R32(0x92DF98u);
    }
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.eax = c.esp + 0x94u;
    Push(c, c.eax);
    CallAt(c, 0x001EED80, 0x0024EAEE);
    c.esp = c.esp + 0xCu;
    W8(c.esp + 0x10Bu, uint8_t((c.ebx & 0xFF)));
loc_0024EAF8:
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.ecx = c.esp + 0x8u;
    CallAt(c, 0x0011EB50, 0x0024EB06);
    Push(c, c.eax);
    c.edx = c.esp + 0x90u;
    Push(c, c.edx);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011EB50, 0x0024EB18);
    c.ebx = R32(c.esp + 0x114u);
    Push(c, c.eax);
    c.eax = R32(0x97A71Cu);
    Push(c, c.eax);
    CallAt(c, 0x00029000, 0x0024EB2B);
    c.ecx = c.esp + 0x8u;
    CallAt(c, 0x0011D640, 0x0024EB34);
    c.ecx = c.esp + 0x4u;
    CallAt(c, 0x0011D640, 0x0024EB3D);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x108u;
    return Ret(c);
}

// G_SetFog (00250A70): (ESI fog string): the fog cleared with a server command, then seven fog values parsed from the
// string and the fog globals (0x985FCC, 0x985FD0) set from them (in: ESI)
void G_SetFog(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    Push(c, c.esi);
    Push(c, 0x83BD50u);
    CallAt(c, 0x002A93D0, 0x00250A7E);
    c.esp = c.esp + 0x4u;
    c.ecx = c.esp;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x00250A8E);
    LoadSS(c, 0, R32(0x82EED0u));
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edx);
    c.eax = c.esp + 0x24u;
    Push(c, c.eax);
    Push(c, 0x83BD38u);
    Push(c, c.esi);
    W32(0x985FCCu, c.xmm[0].u[0]);
    W32(0x985FD0u, c.xmm[0].u[0]);
    CallAt(c, 0x001F07E1, 0x00250AD4);
    c.esp = c.esp + 0x28u;
    if (c.eax != 0x7u) goto loc_00250B1D;
    LoadSS(c, 0, R32(c.esp));
    if (!(c.xmm[0].f[0] >= F(0x83EB20u))) goto loc_00250B1D;
    LoadSS(c, 1, R32(c.esp + 0x8u));
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EF80u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(0x985FCCu, c.xmm[0].u[0]);
    W32(0x985FD0u, c.xmm[1].u[0]);
loc_00250B1D:
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// G_AnimHasFlag1 (00250E00): (stack: anim handle) whether the anim's flags (+0x34) have bit 0, its data loaded first
// when needed
void G_AnimHasFlag1(X86Context& c) {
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
        c.eax = 0u;
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));
        c.edi = Pop(c);
        c.eax = c.eax & 0x1u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x00250E54);
    }
    c.edi = R32(c.edi + 0x24u);
    if (c.edi != 0) {
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));
        SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);
        c.eax = (c.eax & 0xFF);
        c.edi = Pop(c);
        return Ret(c);
    }
    SetLow8(c.eax, 0u);
    c.eax = (c.eax & 0xFF);
    c.edi = Pop(c);
    return Ret(c);
}

// G_StartMissionEndFade (002512D0): the mission end fade: server commands to the client and the cvars set
void G_StartMissionEndFade(X86Context& c) {
    c.eax = R32(0x97A75Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.eax);
    c.edi = 0x260u;
    c.esi = 0x97A8C0u;
    CallAt(c, 0x0024D700, 0x002512E7);
    c.ecx = R32(c.eax + 0x350u);
    if (int32_t(c.ecx) <= 0) goto loc_002513B4;
    c.eax = R32(0x95BF9Cu);
    if (c.eax != 0) goto loc_002513B4;
    c.ecx = R32(0x985EC8u);
    c.edx = R32(0x98540Cu);
    c.ecx = c.ecx + 0x2EEu;
    Push(c, c.ecx);
    c.edx = c.edx + 0xFAu;
    Push(c, c.edx);
    Push(c, 0x83B37Cu);
    CallAt(c, 0x002A93D0, 0x00251326);
    c.esp = c.esp + 0x8u;
    c.ecx = c.esp;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x00251336);
    c.eax = R32(0x985EC8u);
    c.eax = c.eax + 0x3E8u;
    Push(c, c.eax);
    Push(c, 0x83BDB4u);
    CallAt(c, 0x002A93D0, 0x0025134B);
    c.esp = c.esp + 0x8u;
    c.ecx = c.esp;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x0025135B);
    c.ecx = R32(0x985EC8u);
    c.edx = R32(0x98540Cu);
    c.eax = c.edx + c.ecx * 1 + 0x3E8u;
    Push(c, 0x4u);
    Push(c, 0x8325B8u);
    W32(0x985E28u, c.eax);
    CallAt(c, 0x002A93D0, 0x0025137F);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, 0x82C89Cu);
    CallAt(c, 0x0029C030, 0x0025138C);
    c.eax = R32(0x985EB4u);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) goto loc_002513B4;
    Push(c, 0x10u);
    Push(c, 0x8325B8u);
    CallAt(c, 0x002A93D0, 0x002513A4);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, 0x82C89Cu);
    CallAt(c, 0x0029C030, 0x002513B1);
    c.esp = c.esp + 0x14u;
loc_002513B4:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_StopAllSounds (00251440): all sounds stopped (EBX the level's sound state)
void G_StopAllSounds(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(0x95F4C4u);
    CallAt(c, 0x002C8D60, 0x0025144C);
    c.ebx = Pop(c);
    return Ret(c);
}

// Cmd_Fog_f (002516E0): the fog command: its arguments concatenated and given to G_SetFog
void Cmd_Fog_f(X86Context& c) {
    Push(c, c.esi);
    c.ecx = 0x1u;
    CallAt(c, 0x0024D250, 0x002516EB);
    c.esi = c.eax;
    CallAt(c, 0x00250A70, 0x002516F2);
    c.esi = Pop(c);
    return Ret(c);
}

// ClientConnect (00251730): a client connects: its client cleared and its sentient allocated (an error when there is
// none)
void ClientConnect(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.eax = c.ecx;
    Push(c, c.edi);
    c.eax = c.eax & 0xFFFu;
    c.edi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025175C;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0025175C;
    c.edi = R32(c.eax * 8 + 0x97A968u);
loc_0025175C:
    c.esi = R32(c.edi + 0x23Cu);
    CallAt(c, 0x00026B60, 0x00251767);
    W32(c.esi + 0x520u, 0x1u);
    LoadSS(c, 0, R32(0x950CE8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.esi + 0x580u, c.eax);
    W32(c.esi + 0x108u, c.eax);
    c.eax = R32(c.edi + 0x224u);
    W32(c.esi + 0x7Cu, c.eax);
    W32(c.edi + 0x338u, 0x2u);
    W32(c.edi + 0x340u, 0x0u);
    W32(c.edi + 0x23Cu, c.esi);
    CallAt(c, 0x001FC2F0, 0x002517B9);
    c.ebx = c.eax;
    if (c.ebx == 0) {
        Push(c, 0x83BD98u);
        CallAt(c, 0x00248AF0, 0x002517C9);
        c.esp = c.esp + 0x4u;
    }
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.edi + 0x244u, c.ebx);
    W32(c.ebx, c.edi);
    W32(c.ebx + 0x4u, 0x2u);
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);
    W32(c.esi + 0xC0u, 0x10u);
    W32(c.edi + 0xD4u, 0x200u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Activate_trigger_damage (002522A0): a damage trigger hit: the means of death checked, the trigger fired, a random
// delay (in: ESI, EDI)
void Activate_trigger_damage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x328u);
    ua = c.eax;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (ua != 0) {
        if (R32(c.esi + 0x32Cu) != 0x1Cu) goto loc_002523C6;
    }
    c.eax = R32(c.esi + 0x3B4u);
    if (int32_t(c.eax) > 0) {
        if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002523C6;
    }
    c.eax = c.ebx;
    c.ecx = c.esi;
    CallAt(c, 0x002481D0, 0x002522DC);
    if (c.eax == 0) goto loc_002523C6;
    c.eax = R32(c.esi + 0x350u);
    c.eax = c.eax - c.edi;
    W32(c.esi + 0x350u, c.eax);
    c.ecx = c.eax;
    c.eax = R32(c.esi + 0x370u);
    if (c.eax != 0) {
        c.edx = 0x7D00u;
        c.edx = c.edx - c.ecx;
        if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002523C6;
    }
    ua = c.ebx; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x378u, c.ebp);
    if (ua != ub) {
        Push(c, c.ebp);
        c.eax = c.esi;
        CallAt(c, 0x00250CF0, 0x00252320);
        c.esp = c.esp + 0x4u;
    }
    if (R32(c.esi + 0x32Cu) != 0x1Cu) {
        LoadSS(c, 0, R32(c.esi + 0x384u));
        if (c.xmm[0].f[0] > F(0x83EAFCu)) {
            W32(c.esi + 0x32Cu, 0x12u);
            CallAt(c, 0x001EFCC0, 0x00252350);
            c.ecx = R32(0x98540Cu);
            c.xmm[0].f[0] = float(int32_t(c.eax));
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECF8u);
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x388u);
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x384u);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC74u);
            c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
            c.ecx = c.ecx - c.eax;
            c.ebp = Pop(c);
            W32(c.esi + 0x328u, c.ecx);
            W32(c.esi + 0x350u, 0x7D00u);
            c.ebx = Pop(c);
            return Ret(c);
        }
        W32(c.esi + 0x338u, 0x0u);
        c.edx = R32(0x98540Cu);
        c.edx = c.edx + 1u;
        W32(c.esi + 0x328u, c.edx);
        W32(c.esi + 0x32Cu, 0xCu);
    }
    W32(c.esi + 0x350u, 0x7D00u);
loc_002523C6:
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// hurt_touch (002523D0): a hurt trigger touched: triggered and the damage dealt
void hurt_touch(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.eax = R32(c.edi + 0x29Cu);
    if (c.eax == 0) goto loc_00252480;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x2u) != 0) {
        c.eax = R32(c.edi + 0x240u);
        if (c.eax != 0) goto loc_0025247F;
    }
    c.eax = R32(c.esi + 0x2F0u);
    if (int32_t(c.eax) > int32_t(R32(0x98540Cu))) goto loc_0025247F;
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x00250CF0, 0x00252415);
    c.eax = R32(c.esi + 0x2A0u);
    c.esp = c.esp + 0x4u;
    if (((c.eax & 0xFF) & 0x10u) != 0) {
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x3E8u;
        W32(c.esi + 0x2F0u, c.ecx);
        goto loc_00252445;
    }
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x64u;
    W32(c.esi + 0x2F0u, c.edx);
loc_00252445:
    Push(c, 0xFFFFFFFFu);
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));
    Push(c, 0x0u);
    c.eax = c.eax & 0x8u;
    Push(c, 0x16u);
    c.eax = c.eax << 2u;
    Push(c, c.eax);
    c.eax = R32(c.esi + 0x358u);
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, c.esi);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = 0u;
    CallAt(c, 0x00250340, 0x00252468);
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2A0u)));
    c.esp = c.esp + 0x24u;
    if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_0025247F;
    W32(c.esi + 0x338u, 0x0u);
loc_0025247F:
    c.esi = Pop(c);
loc_00252480:
    c.edi = Pop(c);
    return Ret(c);
}

// Player_Touch (002538F0): the player touches a sentient: an actor's claimed node taken when it is at it
void Player_Touch(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x10u);
    c.edx = c.ebp;
    CallAt(c, 0x0024D3C0, 0x00253902);
    if (c.eax == 0) {
        c.eax = R32(c.edi + 0x23Cu);
        c.ecx = R32(0x98540Cu);
        W32(c.eax + 0x620u, c.ecx);
    }
    c.edx = R32(c.edi + 0x23Cu);
    c.eax = R32(0x98540Cu);
    W32(c.edx + 0x624u, c.eax);
    c.esi = R32(c.ebp + 0x240u);
    if (c.esi == 0) goto loc_002539FE;
    c.eax = R32(c.esi + 0x1390u);
    if (c.eax != 0) goto loc_002539FE;
    c.eax = R32(c.esi + 0x7D8u);
    if (c.eax != 0) goto loc_002539FE;
    if ((R32(c.esi + 0x310u) & 0x2000000u) == 0) goto loc_002539FE;
    Push(c, c.ebx);
    c.edx = c.esi;
    CallAt(c, 0x00201D40, 0x0025396B);
    if (c.eax != 0) {
        c.eax = R32(c.edi + 0x23Cu);
        LoadSS(c, 1, R32(c.eax + 0x5B4u));
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x144u);
        LoadSS(c, 0, R32(c.eax + 0x5B0u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x140u);
        c.eax = c.eax + 0x5B0u;
        c.xmm[2] = c.xmm[1];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
        c.xmm[1] = c.xmm[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
        if (c.xmm[2].f[0] >= F(0x83EB94u)) goto loc_002539FD;
        c.eax = R32(c.ebp + 0x244u);
        c.ebx = R32(c.edi + 0x244u);
        CallAt(c, 0x002048C0, 0x002539C6);
    }
    c.ecx = R32(c.edi + 0x244u);
    c.edx = R32(c.ecx + 0x4u);
    Push(c, c.edx);
    CallAt(c, 0x000123D0, 0x002539D5);
    c.ecx = c.eax;
    c.eax = R32(c.ebp + 0x244u);
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    c.ecx = R32(c.eax + 0x4u);
    c.ebx = 0x1u;
    c.ebx = c.ebx << (c.ecx & 31);
    c.edx = ~c.edx;
    c.esp = c.esp + 0x4u;
    if ((c.ebx & c.edx) == 0) goto loc_002539FD;
    W32(c.esi + 0x1390u, c.edi);
loc_002539FD:
    c.ebx = Pop(c);
loc_002539FE:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// G_InitSkillCvars (00254E70): the skill cvars registered and set from the difficulty
void G_InitSkillCvars(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0u;
    c.edi = 0u;
    if (c.ebx != 0) {
        c.esi = R32(0x950B3Cu);
        Push(c, c.edi);
        Push(c, 0x82E058u);
        Push(c, 0x832FF8u);
        CallAt(c, 0x0029C2D0, 0x00254E95);
        c.edi = R32(c.eax + 0x20u);
        c.esp = c.esp + 0xCu;
    }
    CallAt(c, 0x002530A0, 0x00254EA0);
    if (c.ebx != 0) {
        Push(c, c.ecx);
        c.xmm[0].f[0] = float(int32_t(c.esi));
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, 0x832FECu);
        CallAt(c, 0x0029FDD0, 0x00254EB8);
        c.xmm[0].f[0] = float(int32_t(c.edi));
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        c.eax = R32(c.esp + 0x18u);
        Push(c, c.eax);
        Push(c, 0x832FF8u);
        W32(0x950B3Cu, c.esi);
        CallAt(c, 0x0029FDD0, 0x00254ED7);
        LoadSS(c, 0, R32(c.esp + 0x20u));
        c.esp = c.esp + 0x10u;
        W32(0x950CECu, c.edi);
        W32(0x950CE8u, c.xmm[0].u[0]);
    }
    Push(c, 0x0u);
    Push(c, 0x82DED4u);
    CallAt(c, 0x002A93D0, 0x00254EFA);
    c.ecx = R32(0x947F98u);
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x2Cu));
    c.edx = R32(c.ecx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x0029C030, 0x00254F12);
    c.ebx = 0x947F98u;
    CallAt(c, 0x00296EC0, 0x00254F1C);
    c.eax = R32(0x94C230u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x2Cu));
    c.ecx = R32(c.eax + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, c.ecx);
    CallAt(c, 0x0029C030, 0x00254F37);
    c.ebx = 0x94C230u;
    CallAt(c, 0x00296EC0, 0x00254F41);
    c.edx = R32(0x948778u);
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x2Cu));
    c.eax = R32(c.edx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, c.eax);
    CallAt(c, 0x0029C030, 0x00254F5D);
    c.ebx = 0x948778u;
    CallAt(c, 0x00296EC0, 0x00254F67);
    c.ecx = R32(0x94A3B8u);
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x2Cu));
    c.edx = R32(c.ecx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, c.edx);
    CallAt(c, 0x0029C030, 0x00254F83);
    c.esp = c.esp + 0x38u;
    c.ebx = 0x94A3B8u;
    CallAt(c, 0x00296EC0, 0x00254F90);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_UpdateScriptedAnimEnd (00255050): a scripted anim's end: its anim tree made, the end checked and the goal weights
// set, the tree freed (in: EDI)
void G_UpdateScriptedAnimEnd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = R32(c.edi + 0x3D4u);
    if (c.esi == 0) goto loc_00255140;
    c.eax = uint32_t(R8(c.edi));
    ua = c.eax; ub = 0xBu;
    c.eax = c.eax - 0xBu;
    Push(c, c.ebx);
    if (ua != ub) {
        c.ebx = R32(c.edi + 0x254u);
        goto loc_002550A2;
    }
    c.ebx = R32(c.edi + 0x240u);
    c.eax = R32(c.ebx);
    c.ecx = R32(c.eax + 0x254u);
    if (c.ecx == 0) {
        c.ecx = R32(0x987A90u);
        Push(c, c.ecx);
        Push(c, c.eax);
        CallAt(c, 0x002C4A00, 0x0025508F);
        c.edx = R32(c.ebx);
        c.esp = c.esp + 0x8u;
        W32(c.edx + 0x254u, c.eax);
    }
    c.eax = R32(c.ebx);
    c.ebx = R32(c.eax + 0x254u);
loc_002550A2:
    if (c.ebx == 0) goto loc_0025512C;
    if (uint32_t(R16(c.esi + 0x40u)) == 0x0u) goto loc_0025512C;
    c.eax = R32(c.esi + 0x48u);
    if (c.eax == 0) {
        c.ebx = Pop(c);
        W32(c.esi + 0x48u, 0x1u);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(c.esi + 0x40u);
    Push(c, c.ecx);
    c.ecx = c.ebx;
    CallAt(c, 0x00249AE0, 0x002550CD);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_0025513F;
    c.eax = R32(c.edi + 0x2A4u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    c.eax = c.eax & 0xFEFFFFFFu;
    Push(c, 0x0u);
    W32(c.edi + 0x2A4u, c.eax);
    c.eax = uint32_t(R16(c.esi + 0x40u));
    Push(c, 0x3F800000u);
    Push(c, c.ebx);
    CallAt(c, 0x002CF090, 0x00255101);
    c.eax = uint32_t(R16(c.esi + 0x40u));
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.ebx);
    CallAt(c, 0x002CF090, 0x0025511A);
    c.esp = c.esp + 0x38u;
    c.ebx = Pop(c);
    W16(c.esi + 0x40u, uint16_t(0x0u));
    W16(c.esi + 0x42u, uint16_t(0x0u));
    c.esi = Pop(c);
    return Ret(c);
loc_0025512C:
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x00255132);
    c.esp = c.esp + 0x4u;
    W32(c.edi + 0x3D4u, 0x0u);
loc_0025513F:
    c.ebx = Pop(c);
loc_00255140:
    c.esi = Pop(c);
    return Ret(c);
}

// Turret_PlacePlayerBehind (00258A70): the player placed behind the turret from its yaw and linked again (in: ESI,
// ECX, EAX)
void Turret_PlacePlayerBehind(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    LoadSS(c, 0, R32(c.esi + 0x150u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x90u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x154u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x94u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    Push(c, c.edi);
    Push(c, c.ecx);
    c.edi = c.eax;
    c.ecx = c.esp + 0xCu;
    c.eax = c.esp + 0x10u;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000110F0, 0x00258AB7);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    c.ecx = c.esp + 0x8u;
    c.eax = c.esp + 0x14u;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000110F0, 0x00258AD7);
    LoadSS(c, 1, R32(c.esp + 0x8u));
    LoadSS(c, 3, R32(0x830660u));
    LoadSS(c, 2, R32(c.esi + 0x140u));
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esi + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.eax = c.edi + 0xD0u;
    c.esp = c.esp + 0x4u;
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.edi + 0x148u));
    W32(c.eax, 0x0u);
    CallAt(c, 0x002AACB0, 0x00258B30);
    c.eax = R32(c.edi + 0x23Cu);
    W32(c.eax, c.xmm[2].u[0]);
    c.ecx = R32(c.edi + 0x23Cu);
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    c.edx = R32(c.edi + 0x23Cu);
    W32(c.edx + 0x8u, c.xmm[1].u[0]);
    c.ecx = R32(c.edi + 0x23Cu);
    c.eax = c.edi;
    CallAt(c, 0x002BCF90, 0x00258B5D);
    c.eax = R32(c.edi + 0x23Cu);
    c.ecx = R32(c.eax);
    W32(c.edi + 0x140u, c.ecx);
    c.edx = R32(c.edi + 0x23Cu);
    c.eax = R32(c.edx + 0x4u);
    W32(c.edi + 0x144u, c.eax);
    c.ecx = R32(c.edi + 0x23Cu);
    c.edx = R32(c.ecx + 0x8u);
    W32(c.edi + 0x148u, c.edx);
    CallAt(c, 0x002D7FE0, 0x00258B8E);
    c.edi = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// Cmd_JumpToNode_f (00258D90): the jumptonode command: the player teleported to a path node by number
void Cmd_JumpToNode_f(X86Context& c) {
    c.eax = R32(0x954F34u);
    c.esp = c.esp - 0x90u;
    if (c.eax == 0) {
        c.eax = R32(c.esp + 0x94u);
        c.eax = R32(c.eax + 0x224u);
        Push(c, c.eax);
        c.eax = 0x83BD78u;
        CallAt(c, 0x002BFFD0, 0x00258DB7);
        c.esp = c.esp + 0x4u;
        c.esp = c.esp + 0x90u;
        return Ret(c);
    }
    if (R32(0x934248u) != 0x2u) {
        c.ecx = R32(c.esp + 0x94u);
        c.eax = R32(c.ecx + 0x224u);
        Push(c, c.eax);
        c.eax = 0x83BC64u;
        CallAt(c, 0x002BFFD0, 0x00258DE2);
        c.esp = c.esp + 0x4u;
        c.esp = c.esp + 0x90u;
        return Ret(c);
    }
    c.edx = R32(0x92DF94u);
    Push(c, c.esi);
    Push(c, 0x7Fu);
    Push(c, c.edx);
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    CallAt(c, 0x001EED80, 0x00258E00);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    W8(c.esp + 0xA3u, uint8_t(0x0u));
    CallAt(c, 0x001EEB81, 0x00258E12);
    c.edx = R32(0x95F4F4u);
    c.esp = c.esp + 0x10u;
    if (int32_t(c.eax) < 0) goto loc_00258E7D;
    c.ecx = R32(c.edx + 0x194u);
    if (int32_t(c.eax) >= int32_t(R32(c.ecx + 0x4u))) goto loc_00258E7D;
    W16(c.esp + 0x6u, uint16_t((c.eax & 0xFFFF)));
    Push(c, c.edi);
    c.eax = c.esp + 0xAu;
    CallAt(c, 0x000145D0, 0x00258E39);
    LoadSS(c, 1, R32(c.eax + 0x50u));
    c.xmm[0] = X86Xmm{};
    c.edi = R32(c.esp + 0x9Cu);
    c.ecx = c.eax + 0x44u;
    c.eax = c.edi;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x0024EEC0, 0x00258E64);
    c.eax = c.esp + 0xCu;
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x00258E6F);
    CallAt(c, 0x002D7FE0, 0x00258E74);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x90u;
    return Ret(c);
loc_00258E7D:
    c.edx = R32(c.edx + 0x194u);
    c.eax = R32(c.edx + 0x4u);
    c.ecx = R32(c.esp + 0x98u);
    c.esi = R32(c.ecx + 0x224u);
    Push(c, c.eax);
    Push(c, 0x83BC3Cu);
    CallAt(c, 0x002A93D0, 0x00258E9E);
    Push(c, c.esi);
    CallAt(c, 0x002BFFD0, 0x00258EA4);
    c.esp = c.esp + 0xCu;
    c.esi = Pop(c);
    c.esp = c.esp + 0x90u;
    return Ret(c);
}

// SP_trigger_damage (00259260): spawn of trigger_damage: its keys read and the trigger linked
void SP_trigger_damage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = R32(0x98E8E4u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x833C88u;
        W32(0x98E8E4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00259281);
        W32(0x98E8E0u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B648u;
        W32(0x98E8E4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025929E);
        W32(0x98E8DCu, c.eax);
    }
    c.esi = R32(c.esp + 0x10u);
    c.edx = R32(0x98E8E0u);
    c.edi = c.esi + 0x384u;
    Push(c, c.edi);
    Push(c, 0x3F000000u);
    CallAt(c, 0x00249DA0, 0x002592BE);
    c.edx = R32(0x98E8DCu);
    c.ebx = c.esi + 0x388u;
    Push(c, c.ebx);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x002592D2);
    LoadSS(c, 0, R32(c.ebx));
    c.esp = c.esp + 0x10u;
    if (!(c.xmm[0].f[0] >= F(c.edi))) goto loc_002592F7;
    LoadSS(c, 0, R32(c.edi));
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_002592F7;
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB90u);
    W32(c.ebx, c.xmm[0].u[0]);
loc_002592F7:
    c.ebx = R32(0x98E8E4u);
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x839C9Cu;
        W32(0x98E8E4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00259315);
        W32(0x98E8D8u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {
        c.ebx = c.ebx | 0x8u;
        c.edx = 0x839C90u;
        W32(0x98E8E4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00259332);
        W32(0x98E8D4u, c.eax);
    }
    c.edx = R32(0x98E8D8u);
    c.edi = c.esi + 0x370u;
    Push(c, 0x0u);
    CallAt(c, 0x00249D40, 0x0025934A);
    c.edx = R32(0x98E8D4u);
    c.edi = c.esi + 0x3B4u;
    Push(c, 0x0u);
    CallAt(c, 0x00249D40, 0x0025935D);
    c.eax = 0x5u;
    c.esp = c.esp + 0x8u;
    c.ebx = c.esi;
    W32(c.esi + 0x350u, 0x7D00u);
    W32(c.esi + 0x29Cu, 0x1u);
    W32(c.esi + 0x33Cu, 0xAu);
    W32(c.esi + 0x340u, c.eax);
    W32(c.esi + 0x344u, c.eax);
    CallAt(c, 0x00255150, 0x00259396);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x0025939D);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_trigger_hurt (002593F0): spawn of trigger_hurt: trigger made, its sound and damage keys read
void SP_trigger_hurt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    Push(c, c.edi);
    c.ebx = c.esi;
    CallAt(c, 0x00255150, 0x002593FE);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, 0xA0u);
    Push(c, 0x839CB0u);
    c.ebx = 0x40u;
    CallAt(c, 0x002C39A0, 0x00259416);
    W8(c.esi + 0x295u, uint8_t((c.eax & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(0x98E8F0u)));
    c.ebx = 0x1u;
    c.esp = c.esp + 0x10u;
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) == 0) {
        c.eax = R32(0x98E8F0u);
        c.eax = c.eax | c.ebx;
        c.edx = 0x83B060u;
        W32(0x98E8F0u, c.eax);
        CallAt(c, 0x00292FE0, 0x00259443);
        W32(0x98E8ECu, c.eax);
    }
    c.edx = R32(0x98E8ECu);
    c.edi = c.esi + 0x358u;
    Push(c, 0x32u);
    CallAt(c, 0x00249D40, 0x0025945B);
    c.eax = R32(c.edi);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) {
        W32(c.edi, 0x32u);
    }
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = (c.ebx & 0xFF);
    W32(c.esi + 0x134u, 0x405C0008u);
    W32(c.esi + 0x33Cu, c.ebx);
    if ((ua & ub) == 0) {
        W32(c.esi + 0x338u, 0x3u);
    }
    SetLow8(c.ecx, uint32_t(R8(0x98E8F0u)));
    c.eax = 0x2u;
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {
        c.ecx = R32(0x98E8F0u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x839CA8u;
        W32(0x98E8F0u, c.ecx);
        CallAt(c, 0x00292FE0, 0x002594B3);
        W32(0x98E8E8u, c.eax);
    }
    c.edx = R32(0x98E8E8u);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x002594CA);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    W32(c.esi + 0x38Cu, c.xmm[0].u[0]);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_trigger_multiple (00259530): spawn of trigger_multiple: wait and random keys read, trigger made and linked
void SP_trigger_multiple(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = R32(0x98E8FCu);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x833C88u;
        W32(0x98E8FCu, c.ebx);
        CallAt(c, 0x00292FE0, 0x00259551);
        W32(0x98E8F8u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B648u;
        W32(0x98E8FCu, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025956E);
        W32(0x98E8F4u, c.eax);
    }
    c.edi = R32(c.esp + 0x10u);
    c.edx = R32(0x98E8F8u);
    c.esi = c.edi + 0x384u;
    Push(c, c.esi);
    Push(c, 0x3F000000u);
    CallAt(c, 0x00249DA0, 0x0025958E);
    c.edx = R32(0x98E8F4u);
    c.ebx = c.edi + 0x388u;
    Push(c, c.ebx);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x002595A2);
    LoadSS(c, 0, R32(c.ebx));
    c.esp = c.esp + 0x10u;
    if (!(c.xmm[0].f[0] >= F(c.esi))) goto loc_002595C7;
    LoadSS(c, 0, R32(c.esi));
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_002595C7;
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB90u);
    W32(c.ebx, c.xmm[0].u[0]);
loc_002595C7:
    c.eax = 0x9u;
    c.ebx = c.edi;
    W32(c.edi + 0x338u, c.eax);
    W32(c.edi + 0x33Cu, c.eax);
    CallAt(c, 0x00255150, 0x002595DF);
    c.eax = c.edi;
    CallAt(c, 0x002482F0, 0x002595E6);
    CallAt(c, 0x002D7FE0, 0x002595EB);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_ClientStopUsingTurret (0025B3F0): the player leaves a turret: event, teleport back, view angles, relink and
// notify (in: EAX)
void G_ClientStopUsingTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.eax;
    c.ecx = R32(c.esi + 0x1A0u);
    c.ebp = R32(c.esi + 0x24Cu);
    c.eax = c.ecx;
    Push(c, c.edi);
    c.eax = c.eax & 0xFFFu;
    c.ebx = 0u;
    c.edi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025B429;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0025B429;
    c.edi = R32(c.eax * 8 + 0x97A968u);
loc_0025B429:
    W8(c.esi + 0x1u, uint8_t((c.ebx & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x51u)));
    if ((c.eax & 0xFF) == 0xFFu) goto loc_0025B45D;
    ua = (c.eax & 0xFF); ub = 0x2u;
    Push(c, c.ebx);
    if (ua == ub) {
        Push(c, 0x90u);
        goto loc_0025B44F;
    }
    if ((c.eax & 0xFF) == 0x1u) {
        Push(c, 0x8Fu);
        goto loc_0025B44F;
    }
    Push(c, 0x8Eu);
loc_0025B44F:
    c.eax = c.edi;
    CallAt(c, 0x002A80B0, 0x0025B456);
    c.esp = c.esp + 0x8u;
    W8(c.ebp + 0x51u, uint8_t(0xFFu));
loc_0025B45D:
    c.ecx = c.ebp + 0x58u;
    c.eax = c.edi;
    CallAt(c, 0x0024EEC0, 0x0025B467);
    c.eax = c.edi + 0x150u;
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x0025B474);
    CallAt(c, 0x002D7FE0, 0x0025B479);
    c.eax = R32(c.edi + 0x23Cu);
    W32(c.eax + 0xC0u, R32(c.eax + 0xC0u) & 0xFFFF9FFFu);
    c.eax = R32(c.edi + 0x23Cu);
    W32(c.eax + 0x464u, c.ebx);
    c.ecx = R32(c.edi + 0x23Cu);
    W32(c.ecx + 0x468u, c.ebx);
    W8(c.edi + 0x297u, uint8_t((c.ebx & 0xFF)));
    W8(c.esi + 0x297u, uint8_t((c.ebx & 0xFF)));
    W32(c.esi + 0x1A0u, c.ebx);
    W8(c.ebp + 0x3u, uint8_t(uint32_t(R8(c.ebp + 0x3u)) & 0xF7u));
    c.edx = R32(0x97A864u);
    Push(c, c.edx);
    CallAt(c, 0x002B75C0, 0x0025B4C3);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_UpdatePlayerHeadEnt (0025B530): the player's head entity spawned when needed and moved to the eye position with
// lean (in: EAX)
void G_UpdatePlayerHeadEnt(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = c.eax;
    LoadSS(c, 0, R32(c.ebx + 0x140u));
    c.eax = R32(c.ebx + 0x23Cu);
    c.ecx = R32(c.eax + 0xA0u);
    LoadSS(c, 1, R32(c.eax + 0x4Cu));
    Push(c, c.edi);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ebx + 0x144u));
    Push(c, 0x41A00000u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xACu));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x148u);
    Push(c, 0x41800000u);
    Push(c, c.ecx);
    c.esi = c.esp + 0x18u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    CallAt(c, 0x002D9CC0, 0x0025B58F);
    c.edx = R32(c.ebx + 0x23Cu);
    c.edi = R32(c.edx + 0x5F0u);
    c.esi = 0u;
    c.esp = c.esp + 0xCu;
    if (c.edi == c.esi) {
        c.eax = c.eax | 0xFFFFFFFFu;
        CallAt(c, 0x002D7030, 0x0025B5B0);
        c.ecx = R32(c.ebx + 0x23Cu);
        LoadSS(c, 0, R32(0x3F48ACu));
        W32(c.ecx + 0x5F0u, c.eax);
        c.edx = R32(c.ebx + 0x23Cu);
        c.edi = R32(c.edx + 0x5F0u);
        W32(c.edi + 0xE0u, c.xmm[0].u[0]);
        W32(c.edi + 0xE4u, c.xmm[0].u[0]);
        W32(c.edi + 0xE8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(0x83ED78u));
        W32(c.edi + 0xF0u, c.xmm[0].u[0]);
        W32(c.edi + 0xF4u, c.xmm[0].u[0]);
        W32(c.edi + 0xF8u, c.xmm[0].u[0]);
        W32(c.edi + 0x134u, 0x2080u);
        c.ebx = R32(c.ebx + 0x224u);
        c.eax = 0x2u;
        W32(c.edi + 0x1A0u, c.ebx);
        W32(c.edi + 0x340u, c.eax);
        W32(c.edi + 0x344u, c.eax);
        W32(c.edi + 0x350u, 0x1869Fu);
        W32(c.edi + 0x29Cu, 0x1u);
    }
    c.xmm[0] = X86Xmm{};
    LoadSS(c, 1, R32(c.esp + 0xCu));
    LoadSS(c, 2, R32(c.esp + 0x10u));
    LoadSS(c, 3, R32(c.esp + 0x14u));
    W32(c.edi + 0x20u, c.xmm[1].u[0]);
    W32(c.edi + 0x24u, c.xmm[2].u[0]);
    W32(c.edi + 0x28u, c.xmm[3].u[0]);
    W32(c.edi + 0x14u, c.esi);
    W32(c.edi + 0x18u, c.esi);
    W32(c.edi + 0x1Cu, c.esi);
    W32(c.edi + 0x34u, c.xmm[0].u[0]);
    W32(c.edi + 0x30u, c.xmm[0].u[0]);
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);
    W32(c.edi + 0x140u, c.xmm[1].u[0]);
    W32(c.edi + 0x144u, c.xmm[2].u[0]);
    W32(c.edi + 0x148u, c.xmm[3].u[0]);
    CallAt(c, 0x002D7FE0, 0x0025B69C);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_GetFlashTagMatrix (0025CED0): the world matrix of an entity's flash tag, or of its origin and angles when it has
// none (in: EAX, ECX)
void G_GetFlashTagMatrix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x4Cu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x54u);
    Push(c, c.esi);
    c.esi = c.eax;
    ua = c.esi; ub = 0x2u;
    Push(c, c.edi);
    c.edi = c.ecx;
    if (int32_t(ua) >= int32_t(ub)) goto loc_0025CFF0;
    if ((uint32_t(R8(0x98EBD0u)) & 0x1u) == 0) {
        c.eax = R32(0x98EBD0u);
        c.eax = c.eax | 0x1u;
        c.edx = 0x8389C0u;
        W32(0x98EBD0u, c.eax);
        CallAt(c, 0x00292FE0, 0x0025CF07);
        c.edx = 0x8389A4u;
        W32(0x98AD5Cu, c.eax);
        CallAt(c, 0x00292FE0, 0x0025CF16);
        W32(0x98AD60u, c.eax);
    }
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025CFF0;
    c.esi = R32(c.esi * 4 + 0x98AD5Cu);
    CallAt(c, 0x0023AEA0, 0x0025CF35);
    if (int32_t(c.eax) < 0) goto loc_0025CFF0;
    c.ecx = c.esp + 0x18u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x002E3780, 0x0025CF49);
    LoadSS(c, 0, R32(c.edi + 0x154u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x94u);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x158u));
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x150u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x98u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x90u);
    c.esp = c.esp + 0xCu;
    c.edx = c.esp + 0xCu;
    Push(c, c.ebx);
    c.esi = c.ebx + 0x18u;
    c.edi = c.ebx + 0xCu;
    Push(c, c.edx);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x002A2AF0, 0x0025CF9F);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.ebx + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    W32(c.ebx + 0x34u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x28u));
    W32(c.ebx + 0x38u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x50u));
    c.esp = c.esp + 0x8u;
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4Cu));
    c.edi = Pop(c);
    W32(c.ebx + 0x28u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4Cu));
    c.esi = Pop(c);
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x4Cu;
    return Ret(c);
loc_0025CFF0:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x4Cu;
    return Ret(c);
}

// SP_script_model (0025DEB0): spawn of script_model: DObj updated, made a script mover, brush model set, linked,
// paths cut
void SP_script_model(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.esi);
    CallAt(c, 0x002E8BE0, 0x0025DEBB);
    c.esp = c.esp + 0x4u;
    CallAt(c, 0x0024C3B0, 0x0025DEC3);
    c.ecx = R32(c.esi + 0xD4u);
    c.ecx = c.ecx | 0x10u;
    ua = uint32_t(R16(c.esi + 0x6u)); ub = 0x0u;
    W32(c.esi + 0xD4u, c.ecx);
    W32(c.esi + 0x134u, 0x2080u);
    if (ua > ub) {
        c.eax = c.esi;
        CallAt(c, 0x002D87A0, 0x0025DEEA);
        c.eax = R32(c.esi + 0x2A0u);
        c.eax = c.eax | 0x1u;
        W32(c.esi + 0x134u, 0x1u);
        W32(c.esi + 0x2A0u, c.eax);
    }
    Push(c, c.edi);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x0025DF0B);
    c.edx = R32(c.esi + 0x2A4u);
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2A0u)));
    c.edx = c.edx | 0x20000u;
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esi + 0x2A4u, c.edx);
    c.eax = c.edx;
    c.edi = Pop(c);
    if ((ua & ub) == 0) goto loc_0025DF4B;
    c.eax = c.eax | 0x3000u;
    W32(c.esi + 0x2A4u, c.eax);
    c.eax = R32(0x95BF0Cu);
    if (c.eax != 0) goto loc_0025DF4B;
    c.eax = R32(0x95F4F4u);
    Push(c, c.esi);
    Push(c, c.eax);
    CallAt(c, 0x002E8EF0, 0x0025DF4B);
loc_0025DF4B:
    W32(c.esi + 0x348u, 0x2u);
    c.esi = Pop(c);
    return Ret(c);
}

// Turret_TrackTargetEnt (0025F290): the turret tracks its target entity when it can target its point (in: EAX, ECX)
void Turret_TrackTargetEnt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x24Cu);
    ua = R32(c.eax + 0xCu); ub = c.ecx;
    Push(c, c.edi);
    if (ua != ub) {
        W32(c.eax + 0xCu, c.ecx);
        c.edx = R32(0x98540Cu);
        W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xF7u));
        W32(c.eax + 0x1Cu, c.edx);
    }
    c.edi = c.ecx + 0x140u;
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    Push(c, c.edi);
    Push(c, c.esi);
    CallAt(c, 0x0025CCD0, 0x0025F2C9);
    c.esp = c.esp + 0x10u;
    if (c.eax == 0) {
        c.esi = R32(c.esi + 0x24Cu);
        W8(c.esi + 0x2u, uint8_t(uint32_t(R8(c.esi + 0x2u)) & 0xBFu));
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.esp = c.esp + 0x14u;
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x20u);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    Push(c, c.edi);
    c.ecx = c.esi;
    CallAt(c, 0x0024FB10, 0x0025F2F1);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, c.esi);
    c.edx = 0x1u;
    CallAt(c, 0x0024E300, 0x0025F301);
    c.esp = c.esp + 0x10u;
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// Drop_Item (00264F60): an item dropped from an entity with a random throw direction and launched (in: ESI, EAX, ECX)
void Drop_Item(X86Context& c) {
    LoadSS(c, 0, R32(c.esi + 0x154u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x8u);
    c.esp = c.esp - 0x24u;
    if (c.eax != 0) {
        c.xmm[0] = X86Xmm{};
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        goto loc_0026503D;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    Push(c, c.ecx);
    c.ecx = c.esp + 0x4u;
    c.eax = c.esp + 0x8u;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000110F0, 0x00264FAA);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x34u;
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x000110F0, 0x00264FB9);
    LoadSS(c, 1, R32(c.esp + 0x34u));
    c.xmm[2] = X86Xmm{};
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x10u);
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0xCu);
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(0x83EBF0u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.esp = c.esp + 0x8u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    CallAt(c, 0x001EFCC0, 0x00265001);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBF0u);
    c.xmm[1].f[0] = float(int32_t(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ECF8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB20u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EC30u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EF08u);
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
loc_0026503D:
    LoadSS(c, 0, R32(c.esi + 0x140u));
    c.eax = R32(0x95F638u);
    c.edx = R32(c.esp + 0x28u);
    c.eax = R32(c.eax + 0x34u);
    Push(c, c.ebx);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x144u));
    Push(c, 0xFFFFFFFFu);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0xF8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0xE8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x148u);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = 0u;
    c.ebx = c.esp + 0x2Cu;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    CallAt(c, 0x0025FB20, 0x002650A0);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x24u;
    return Ret(c);
}

// TossClientItems (00265500): the player's items dropped (in: EAX)
void TossClientItems(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.eax;
    c.edx = R32(c.esi + 0x23Cu);
    ua = R32(c.edx + 0x84u); ub = 0x2u;
    c.eax = uint32_t(R8(c.esi + 0x3u));
    Push(c, c.edi);
    if (ua == ub) {
        c.eax = uint32_t(R8(c.edx + 0x52Au));
    }
    c.ecx = c.eax;
    c.ecx = c.ecx & 0x1Fu;
    c.edi = 0x1u;
    c.edi = c.edi << (c.ecx & 31);
    c.ecx = c.eax;
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);
    if ((R32(c.edx + c.ecx * 4 + 0x3F0u) & c.edi) == 0) goto loc_0026559E;
    if (int32_t(c.eax) <= 0) goto loc_0026559E;
    if (int32_t(c.eax) > int32_t(R32(0x95F4D4u))) goto loc_0026559E;
    c.ecx = R32(0x95F4D8u);
    c.ecx = R32(c.ecx + c.eax * 4);
    c.edi = R32(c.ecx + 0x598u);
    c.ebx = R32(c.edx + c.edi * 4 + 0x110u);
    if (c.ebx == 0) {
        c.ecx = R32(c.ecx + 0x5A0u);
        c.edi = R32(c.edx + c.ecx * 4 + 0x280u);
        if (c.edi == 0) goto loc_0026559E;
    }
    c.ecx = R32(c.edx + 0xC0u);
    if ((((c.ecx >> 8) & 0xFF) & 0x60u) != 0) goto loc_0026559E;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x34u));
    c.eax = c.eax + 0x96BD10u;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = 0u;
    CallAt(c, 0x00264F60, 0x0026558D);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_0026559E;
    W32(c.eax + 0x328u, 0x0u);
loc_0026559E:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_PlayerMelee (00269700): the player's melee: view axis and origin, then the melee trace (in: EBX, ECX)
void G_PlayerMelee(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x58u;
    c.eax = R32(c.ebx + 0x23Cu);
    ua = R32(c.eax + 0xC0u); ub = 0x106000u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) != 0) {
        SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x297u)));
        if ((c.ecx & 0xFF) != 0) goto loc_002697B3;
    }
    c.ecx = uint32_t(R8(c.ebx + 0x3u));
    c.edx = R32(0x95F4D8u);
    c.ecx = R32(c.edx + c.ecx * 4);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    c.eax = c.eax + 0x9Cu;
    Push(c, c.eax);
    c.esi = c.esp + 0x40u;
    c.edi = c.esp + 0x34u;
    W32(c.esp + 0x64u, c.ecx);
    CallAt(c, 0x002A2AF0, 0x00269754);
    LoadSS(c, 0, R32(c.esp + 0x4Cu));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x50u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x54u));
    Push(c, c.ebx);
    c.edi = c.esp + 0x1Cu;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    CallAt(c, 0x00259090, 0x00269782);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.esp + 0x50u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.esp + 0x54u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    Push(c, c.ebx);
    c.eax = c.esp + 0x30u;
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);
    CallAt(c, 0x00265C10, 0x002697B0);
    c.esp = c.esp + 0x10u;
loc_002697B3:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Turret_ThinkAutoTarget (0026CD70): an automatic turret picks a sentient target, aims at it or tracks its target
// entity (in: EAX)
void Turret_ThinkAutoTarget(X86Context& c) {
    c.esp = c.esp - 0x8u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.ebx = R32(c.edi + 0x24Cu);
    Push(c, c.edi);
    CallAt(c, 0x00267AC0, 0x0026CD85);
    c.ebp = R32(c.ebx + 0x8u);
    c.esi = c.eax;
    c.esp = c.esp + 0x4u;
    if (c.esi != 0) {
        c.ecx = R32(c.ebx + 0x44u);
        Push(c, c.esi);
        c.edx = 0x1u;
        CallAt(c, 0x00267C30, 0x0026CD9F);
        c.esp = c.esp + 0x4u;
        if (c.eax != 0) goto loc_0026CE3F;
        if (c.ebp == R32(c.esi)) goto loc_0026CDEE;
    }
    if (c.ebp == 0) goto loc_0026CDEE;
    Push(c, 0x0u);
    Push(c, c.ebp);
    Push(c, c.edi);
    CallAt(c, 0x002635C0, 0x0026CDBB);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_0026CDEE;
    c.eax = R32(c.ebp + 0x244u);
    if (c.eax != 0) {
        c.ecx = R32(c.ebx + 0x44u);
        Push(c, c.eax);
        c.edx = 0x1u;
        CallAt(c, 0x00267C30, 0x0026CDDA);
        goto loc_0026CDE7;
    }
    Push(c, 0x1u);
    c.ecx = c.ebp;
    c.eax = c.edi;
    CallAt(c, 0x0025F290, 0x0026CDE7);
loc_0026CDE7:
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) goto loc_0026CE3F;
loc_0026CDEE:
    c.eax = R32(c.edi + 0x24Cu);
    W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xB7u));
    W32(c.eax + 0xCu, 0x0u);
    c.ebx = R32(c.edi + 0x24Cu);
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x1u)));
    if ((c.eax & 0xFF) != 0) {
        c.eax = R32(0x97A860u);
        Push(c, c.eax);
        c.esi = c.edi;
        CallAt(c, 0x002B75C0, 0x0026CE19);
    }
    c.xmm[0] = X86Xmm{};
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    Push(c, c.edi);
    c.edx = 0x1u;
    W8(c.ebx + 0x1u, uint8_t(0x0u));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    CallAt(c, 0x0024E300, 0x0026CE3C);
    c.esp = c.esp + 0x8u;
loc_0026CE3F:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00225000) { decomp::Ragdoll_StorePointer(ctx); }
DECOMP_FUNC(00225370) { decomp::Ragdoll_NoOpCallback(ctx); }
DECOMP_FUNC(002256B0) { decomp::Ragdoll_SetJointDamping(ctx); }
DECOMP_FUNC(00226220) { decomp::Ragdoll_CacheBip01Bones(ctx); }
DECOMP_FUNC(0022D580) { decomp::G_DObjGetTagLocalOrigin(ctx); }
DECOMP_FUNC(002301F0) { decomp::Ragdoll_Update(ctx); }
DECOMP_FUNC(00234380) { decomp::Ragdoll_StartPhysics(ctx); }
DECOMP_FUNC(00234A00) { decomp::Mem_InitLargeBlockPools(ctx); }
DECOMP_FUNC(00234AD0) { decomp::GScr_EmptyStub174(ctx); }
DECOMP_FUNC(00234AE0) { decomp::GScr_EmptyStub173(ctx); }
DECOMP_FUNC(00236550) { decomp::RE_EmptyStub_236550(ctx); }
DECOMP_FUNC(00236C80) { decomp::Mem_InitSmallBlockPools(ctx); }
DECOMP_FUNC(00248080) { decomp::SpawnVars_Copy(ctx); }
DECOMP_FUNC(00248410) { decomp::G_EmptyStub_248410(ctx); }
DECOMP_FUNC(00248A30) { decomp::Ent_Callback348Stub2(ctx); }
DECOMP_FUNC(00248C10) { decomp::Cmd_EmptyStub_248C10(ctx); }
DECOMP_FUNC(00248C40) { decomp::Cmd_EmptyStub_248C40(ctx); }
DECOMP_FUNC(00248C50) { decomp::Cmd_EmptyStub_248C50(ctx); }
DECOMP_FUNC(00248CA0) { decomp::Cmd_EmptyStub_248CA0(ctx); }
DECOMP_FUNC(00248CB0) { decomp::Cmd_EmptyStub_248CB0(ctx); }
DECOMP_FUNC(00248CC0) { decomp::Cmd_ToggleDebugView5_f(ctx); }
DECOMP_FUNC(00248CE0) { decomp::Cmd_ToggleDebugView4_f(ctx); }
DECOMP_FUNC(00248D00) { decomp::Cmd_ToggleDebugView3_f(ctx); }
DECOMP_FUNC(00248D20) { decomp::Cmd_ToggleDebugView1_f(ctx); }
DECOMP_FUNC(00248D40) { decomp::Cmd_ToggleDebugView2_f(ctx); }
DECOMP_FUNC(00248D60) { decomp::Cmd_ToggleFlag902B68To2_f(ctx); }
DECOMP_FUNC(00248D80) { decomp::Cmd_EmptyStub_248D80(ctx); }
DECOMP_FUNC(00248DA0) { decomp::Cmd_ToggleFlag902B68To1_f(ctx); }
DECOMP_FUNC(00248DC0) { decomp::Cmd_EmptyStub_248DC0(ctx); }
DECOMP_FUNC(002492F0) { decomp::PhysBody_Clear(ctx); }
DECOMP_FUNC(0024AFE0) { decomp::Actor_ExitProne(ctx); }
DECOMP_FUNC(0024BFD0) { decomp::Vehicle_ResetMotionState(ctx); }
DECOMP_FUNC(0024D160) { decomp::Cmd_NglToggleShader_f(ctx); }
DECOMP_FUNC(0024D1B0) { decomp::Cmd_SetTextureMip_f(ctx); }
DECOMP_FUNC(0024DB50) { decomp::Veh_GetEntTankInfo(ctx); }
DECOMP_FUNC(0024EA60) { decomp::Cmd_MenuResponse_f(ctx); }
DECOMP_FUNC(00250A70) { decomp::G_SetFog(ctx); }
DECOMP_FUNC(00250E00) { decomp::G_AnimHasFlag1(ctx); }
DECOMP_FUNC(002512D0) { decomp::G_StartMissionEndFade(ctx); }
DECOMP_FUNC(00251440) { decomp::G_StopAllSounds(ctx); }
DECOMP_FUNC(002516E0) { decomp::Cmd_Fog_f(ctx); }
DECOMP_FUNC(00251730) { decomp::ClientConnect(ctx); }
DECOMP_FUNC(002522A0) { decomp::Activate_trigger_damage(ctx); }
DECOMP_FUNC(002523D0) { decomp::hurt_touch(ctx); }
DECOMP_FUNC(002538F0) { decomp::Player_Touch(ctx); }
DECOMP_FUNC(00254E70) { decomp::G_InitSkillCvars(ctx); }
DECOMP_FUNC(00255050) { decomp::G_UpdateScriptedAnimEnd(ctx); }
DECOMP_FUNC(00258A70) { decomp::Turret_PlacePlayerBehind(ctx); }
DECOMP_FUNC(00258D90) { decomp::Cmd_JumpToNode_f(ctx); }
DECOMP_FUNC(00259260) { decomp::SP_trigger_damage(ctx); }
DECOMP_FUNC(002593F0) { decomp::SP_trigger_hurt(ctx); }
DECOMP_FUNC(00259530) { decomp::SP_trigger_multiple(ctx); }
DECOMP_FUNC(0025B3F0) { decomp::G_ClientStopUsingTurret(ctx); }
DECOMP_FUNC(0025B530) { decomp::G_UpdatePlayerHeadEnt(ctx); }
DECOMP_FUNC(0025CED0) { decomp::G_GetFlashTagMatrix(ctx); }
DECOMP_FUNC(0025DEB0) { decomp::SP_script_model(ctx); }
DECOMP_FUNC(0025F290) { decomp::Turret_TrackTargetEnt(ctx); }
DECOMP_FUNC(00264F60) { decomp::Drop_Item(ctx); }
DECOMP_FUNC(00265500) { decomp::TossClientItems(ctx); }
DECOMP_FUNC(00269700) { decomp::G_PlayerMelee(ctx); }
DECOMP_FUNC(0026CD70) { decomp::Turret_ThinkAutoTarget(ctx); }
