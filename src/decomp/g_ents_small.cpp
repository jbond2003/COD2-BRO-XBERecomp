// Small game entity and renderer command helpers: trigger touch and use callbacks passed on, damage forwarded to an
// owner, artillery and hurt thinks, turret idle and use checks, anim tree handles, string table and screenshot
// commands, fog values set by script, and a few renderer entry points passed on.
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
void W16(uint32_t a, uint16_t v) { kernel::G<uint16_t>(a) = v; }
float F(uint32_t a) { return kernel::G<float>(a); }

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

constexpr uint32_t kLevelTime = 0x0098540C;  // level.time

// Cmd_ScreenshotHigh_f: unless a screenshot is pending (0x95f6c0), the high one asked for (0x95f6bc and the
// renderer's +0x20 set, 0x897954 zero)
void Cmd_ScreenshotHigh_f(X86Context& c) {
    c.eax = R32(0x0095F6C0);
    if (c.eax == 0) {
        c.ecx = R32(0x0093FCD8);
        c.xmm[0] = X86Xmm{};
        c.eax = 1;
        W32(0x0095F6BC, c.eax);
        W32(c.ecx + 0x20, c.eax);
        W32(0x00897954, c.xmm[0].u[0]);
    }
    Ret(c);
}

// floats from the stack arguments into globals (GScr_SetFogColor, GScr_SetFogDistances)
void ArgsToGlobals(X86Context& c, std::initializer_list<uint32_t> dsts) {
    uint32_t i = 0;
    for (const uint32_t d : dsts) {
        LoadSS(c, 0, R32(c.esp + 4 + i++ * 4));
        W32(d, c.xmm[0].u[0]);
    }
    Ret(c);
}

// Cmd_Screenshot_f: the next screenshot number (0x98ad64) formatted (0x29680, format 0x83c3d8) into a stack buffer,
// then the shot taken (0x634d0) under that name
void Cmd_Screenshot_f(X86Context& c) {
    c.eax = R32(0x0098AD64);
    c.esp -= 0x40;
    Push(c, c.esi);
    c.eax += 1;
    Push(c, c.eax);
    Push(c, 0x0083C3D8);
    c.esi = c.esp + 0x0C;
    W32(0x0098AD64, c.eax);
    CallAt(c, 0x00029680, 0x0023740E);
    c.eax = c.esi;
    Push(c, c.eax);
    CallAt(c, 0x000634D0, 0x00237416);
    c.esp += 0x0C;
    c.esi = Pop(c);
    c.esp += 0x40;
    Ret(c);
}

// Stream_LoadXmbInto (eax file, esi slot, table; ret 4): the file's +0x18 made absolute, 0x55b00 and 0x23cfb0 on
// it, then the file put in the table's slot
void Stream_LoadXmbInto(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.edx = R32(c.ebx + 0x18);
    c.edx += c.ebx;
    Push(c, c.ebx);
    c.ecx = c.edx;
    W32(c.ebx + 0x18, c.edx);
    CallAt(c, 0x00055B00, 0x0023D053);
    Push(c, c.esi);
    CallAt(c, 0x0023CFB0, 0x0023D059);
    c.eax = R32(c.esp + 8);
    W32(c.eax + c.esi * 4 + 4, c.ebx);
    c.ebx = Pop(c);
    Ret(c, 4);
}

// RE_RegisterModel (out, name, flags): 0x241f40 (eax the name) with the model list (0x95f6ac), out and flags; eax
// out
void RE_RegisterModel(X86Context& c) {
    c.eax = R32(c.esp + 0x0C);
    c.ecx = R32(0x0095F6AC);
    Push(c, c.esi);
    c.esi = R32(c.esp + 8);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10);
    Push(c, c.esi);
    Push(c, c.ecx);
    CallAt(c, 0x00241F40, 0x00243FCB);
    c.eax = c.esi;
    c.esi = Pop(c);
    Ret(c);
}

// UseList_CompareScore (a, b): their scores' (+4) difference, truncated to an integer
void UseList_CompareScore(X86Context& c) {
    c.eax = R32(c.esp + 4);
    LoadSS(c, 0, R32(c.eax + 4));
    c.ecx = R32(c.esp + 8);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 4);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    Ret(c);
}

// G_AnimTreeAlloc (size): the hunk allocation (0x42c20) under the anim tree's names and tag 0x304
void G_AnimTreeAlloc(X86Context& c) {
    c.eax = R32(c.esp + 4);
    Push(c, 0x304);
    Push(c, 0x0083A484);
    Push(c, 0x0083534C);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x0024A069);
    c.esp += 0x10;
    Ret(c);
}

// G_EndGame: command 5 sent with its text (0x2938f0)
void G_EndGame(X86Context& c) {
    Push(c, 0x0083B39C);
    Push(c, 5);
    CallAt(c, 0x002938F0, 0x0024ACBC);
    c.esp += 8;
    Ret(c);
}

// G_ActorClampLethalDamage (eax damage, ecx entity): with damage, 0x1fd7f0 on the entity's actor (+0x240 in edi), 0
// without one
void G_ActorClampLethalDamage(X86Context& c) {
    if (c.eax == 0) return Ret(c);
    Push(c, c.edi);
    c.edi = R32(c.ecx + 0x240);
    if (c.edi != 0) {
        CallAt(c, 0x001FD7F0, 0x0024ADE5);
        c.edi = Pop(c);
        return Ret(c);
    }
    c.eax = 0;
    c.edi = Pop(c);
    Ret(c);
}

// Use_Multi (self, other, activator): multi_trigger (0x249a40: esi self, eax activator)
void Use_Multi(X86Context& c) {
    c.eax = R32(c.esp + 0x0C);
    Push(c, c.esi);
    c.esi = R32(c.esp + 8);
    CallAt(c, 0x00249A40, 0x0024B61E);
    c.esi = Pop(c);
    Ret(c);
}

// G_FreeStringTable (keep): when the table is up (0x95f5a0 = 1), its memory (0x95f59c) freed (0x428d0) unless
// kept, and the table marked down
void G_FreeStringTable(X86Context& c) {
    if (R32(0x0095F5A0) == 1) {
        c.eax = R32(c.esp + 4);
        if (c.eax == 0) {
            c.eax = R32(0x0095F59C);
            Push(c, c.eax);
            CallAt(c, 0x000428D0, 0x0024B63C);
            c.esp += 4;
            W32(0x0095F59C, 0);
        }
        W32(0x0095F5A0, 0);
    }
    Ret(c);
}

// AnimTree_RootHandle (eax tree): a word pair, 0 below and above the tree's index in the anim list ((+8 minus the
// list's base) / 12)
void AnimTree_RootHandle(X86Context& c) {
    Push(c, c.ecx);
    c.eax = R32(c.eax + 8);
    c.ecx = R32(0x0095F524);
    c.ecx = R32(c.ecx + 4);
    c.eax -= R32(c.ecx + 4);
    c.ecx = c.eax;
    const int64_t p = int64_t(int32_t(0x2AAAAAAB)) * int64_t(int32_t(c.ecx));
    c.eax = uint32_t(uint64_t(p));
    c.edx = uint32_t(uint64_t(p) >> 32);
    c.edx = uint32_t(int32_t(c.edx) >> 1);
    c.eax = c.edx >> 31;
    c.eax += c.edx;
    W16(c.esp, 0);
    W16(c.esp + 2, uint16_t(c.eax));
    c.eax = R32(c.esp);
    c.ecx = Pop(c);
    Ret(c);
}

// Artillery_Drop (entity): thinks again in 30 s with event 8, its origin raised (0x83eb9c) and copied to the
// trajectory base (+0x20), trajectory type 2 from 50 ms ago
void Artillery_Drop(X86Context& c) {
    c.eax = R32(kLevelTime);
    c.ecx = c.eax + 0x7530;
    c.eax = R32(c.esp + 4);
    W32(c.eax + 0x328, c.ecx);
    W32(c.eax + 0x32C, 8);
    LoadSS(c, 0, R32(c.eax + 0x148));
    LoadSS(c, 1, R32(c.eax + 0x140));
    LoadSS(c, 2, R32(c.eax + 0x144));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x0083EB9C);
    W32(c.eax + 0x20, c.xmm[1].u[0]);
    W32(c.eax + 0x24, c.xmm[2].u[0]);
    W32(c.eax + 0x28, c.xmm[0].u[0]);
    W32(c.eax + 0x140, c.xmm[1].u[0]);
    W32(c.eax + 0x144, c.xmm[2].u[0]);
    W32(c.eax + 0x148, c.xmm[0].u[0]);
    W32(c.eax + 0x14, 2);
    c.edx = R32(kLevelTime);
    c.edx += 0xFFFFFFCEu;
    W32(c.eax + 0x18, c.edx);
    Ret(c);
}

// G_PlayerCanUseTurret (ecx turret, edx player): 1 when the turret is free (its +0x23c part without flag 0x100000
// in +0xc0, no user at +0x1a0), the player holds nothing (+0x1a0), is not above 0x83eb20 at +0x2fc, has health
// (+0x350) and flag bit 21 of +0x134
void G_PlayerCanUseTurret(X86Context& c) {
    c.eax = R32(c.ecx + 0x23C);
    if (c.eax != 0 && (R32(c.eax + 0xC0) & 0x100000) == 0) {
        c.eax = R32(c.ecx + 0x1A0);
        if (c.eax == 0) {
            c.eax = R32(c.edx + 0x1A0);
            if (c.eax == 0) {
                LoadSS(c, 0, R32(c.edx + 0x2FC));
                if (!(c.xmm[0].f[0] > F(0x0083EB20))) {
                    c.eax = R32(c.edx + 0x350);
                    if (int32_t(c.eax) > 0) {
                        c.eax = R32(c.edx + 0x134);
                        c.eax >>= 0x15;
                        c.eax &= 1;
                        return Ret(c);
                    }
                }
            }
        }
    }
    c.eax = 0;
    Ret(c);
}

// hurt_think (entity): thinks next frame; on into 0x2be420 once the level time is past its +0x384
void hurt_think(X86Context& c) {
    c.eax = R32(kLevelTime);
    c.ecx = c.eax + 1;
    c.eax = R32(c.esp + 4);
    W32(c.eax + 0x328, c.ecx);
    c.xmm[0].f[0] = float(int32_t(R32(kLevelTime)));
    if (c.xmm[0].f[0] > F(c.eax + 0x384)) {
        W32(c.esp + 4, c.eax);
        return Jump(c, 0x002BE420);
    }
    Ret(c);
}

// Turret_SetIdle (eax turret entity): its turret info (+0x24c) flags 0x48 cleared and +0xc zeroed; when it had a
// user (+1), 0x2b75c0 with 0x97a860 and the user flag cleared
void Turret_SetIdle(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x24C);
    W8(c.eax + 2, R8(c.eax + 2) & 0xB7);
    W32(c.eax + 0x0C, 0);
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x24C);
    c.eax = (c.eax & 0xFFFFFF00u) | R8(c.edi + 1);
    if ((c.eax & 0xFF) != 0) {
        c.eax = R32(0x0097A860);
        Push(c, c.eax);
        CallAt(c, 0x002B75C0, 0x0024FDBD);
    }
    W8(c.edi + 1, 0);
    c.edi = Pop(c);
    c.esi = Pop(c);
    Ret(c);
}

// G_SyncRegisteredItems: 0x985414 the level time; on into 0x250010 when 0x986004 is set
void G_SyncRegisteredItems(X86Context& c) {
    c.eax = R32(kLevelTime);
    W32(0x00985414, c.eax);
    c.eax = R32(0x00986004);
    if (c.eax != 0) return Jump(c, 0x00250010);
    Ret(c);
}

// Die_ForwardToOwner (self, inflictor, attacker, damage, mod, weapon, dir, hitloc, ...): Pain_ForwardToOwner
// (0x250b70) with the self, attacker, inflictor, the self's origin (+0x140), the damage and two later arguments
void Die_ForwardToOwner(X86Context& c) {
    c.eax = R32(c.esp + 0x24);
    c.ecx = R32(c.esp + 0x20);
    c.edx = R32(c.esp + 0x14);
    Push(c, c.eax);
    c.eax = R32(c.esp + 8);
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x1C);
    c.ecx = c.eax + 0x140;
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x1C);
    Push(c, c.edx);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x00250B70, 0x0025172A);
    c.esp += 0x1C;
    Ret(c);
}

// Touch_TriggerNotify (self, other): 0x250cf0 (eax self) with the other
void Touch_TriggerNotify(X86Context& c) {
    c.eax = R32(c.esp + 8);
    Push(c, c.eax);
    c.eax = R32(c.esp + 8);
    CallAt(c, 0x00250CF0, 0x0025229E);
    c.ecx = Pop(c);
    Ret(c);
}

// Touch_FriendlyChain (self, other): 0x2c0480 (ecx the other's sentient +0x244) with the path nodes (0x95f4f4) and
// the self's +0x26c, then the trigger notify (0x250cf0)
void Touch_FriendlyChain(X86Context& c) {
    c.ecx = R32(0x0095F4F4);
    Push(c, c.esi);
    c.esi = R32(c.esp + 8);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x10);
    c.eax = c.esi + 0x26C;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = R32(c.edi + 0x244);
    CallAt(c, 0x002C0480, 0x002524B3);
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x00250CF0, 0x002524BB);
    c.esp += 4;
    c.edi = Pop(c);
    c.esi = Pop(c);
    Ret(c);
}

// Touch_Multi (self, other): the trigger notify (0x250cf0), then multi_trigger (0x249a40: esi self, eax other)
void Touch_Multi(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.esp + 8);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x10);
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x00250CF0, 0x002524E2);
    c.esp += 4;
    c.eax = c.edi;
    CallAt(c, 0x00249A40, 0x002524EC);
    c.edi = Pop(c);
    c.esi = Pop(c);
    Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00235C20) { decomp::Cmd_ScreenshotHigh_f(ctx); }
// RE_EndFrame: nglEndFrame (0x64ec0), then on into 0x234cf0
DECOMP_FUNC(00235FE0) {
    decomp::CallAt(ctx, 0x00064EC0, 0x00235FE5);
    decomp::Jump(ctx, 0x00234CF0);
}
// ResourceManager_ClearSlot (ecx manager, slot; ret 4): the slot's entry (+4) cleared
DECOMP_FUNC(002368B0) {
    ctx.eax = decomp::R32(ctx.esp + 4);
    decomp::W32(ctx.ecx + ctx.eax * 4 + 4, 0);
    decomp::Ret(ctx, 4);
}
// GScr_SetFogColor (r, g, b), GScr_SetFogDistances (start, end)
DECOMP_FUNC(00236A20) { decomp::ArgsToGlobals(ctx, {0x008DB10C, 0x008DB110, 0x008DB114}); }
DECOMP_FUNC(00236A70) { decomp::ArgsToGlobals(ctx, {0x0095F698, 0x008DB104}); }
DECOMP_FUNC(002373F0) { decomp::Cmd_Screenshot_f(ctx); }
DECOMP_FUNC(0023D040) { decomp::Stream_LoadXmbInto(ctx); }
DECOMP_FUNC(00243FB0) { decomp::RE_RegisterModel(ctx); }
DECOMP_FUNC(00248AA0) { decomp::UseList_CompareScore(ctx); }
DECOMP_FUNC(0024A050) { decomp::G_AnimTreeAlloc(ctx); }
DECOMP_FUNC(0024ACB0) { decomp::G_EndGame(ctx); }
DECOMP_FUNC(0024ADD0) { decomp::G_ActorClampLethalDamage(ctx); }
DECOMP_FUNC(0024B610) { decomp::Use_Multi(ctx); }
DECOMP_FUNC(0024B620) { decomp::G_FreeStringTable(ctx); }
DECOMP_FUNC(0024B860) { decomp::AnimTree_RootHandle(ctx); }
DECOMP_FUNC(0024C800) { decomp::Artillery_Drop(ctx); }
DECOMP_FUNC(0024DC10) { decomp::G_PlayerCanUseTurret(ctx); }
DECOMP_FUNC(0024F520) { decomp::hurt_think(ctx); }
DECOMP_FUNC(0024FD90) { decomp::Turret_SetIdle(ctx); }
DECOMP_FUNC(002512B0) { decomp::G_SyncRegisteredItems(ctx); }
DECOMP_FUNC(00251700) { decomp::Die_ForwardToOwner(ctx); }
DECOMP_FUNC(00252290) { decomp::Touch_TriggerNotify(ctx); }
DECOMP_FUNC(00252490) { decomp::Touch_FriendlyChain(ctx); }
DECOMP_FUNC(002524D0) { decomp::Touch_Multi(ctx); }
