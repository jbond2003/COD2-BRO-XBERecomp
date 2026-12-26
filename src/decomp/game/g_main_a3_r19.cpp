// game / g_main, agent 3 round 19: small functions (0x2E3D40).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// G_ComputeWeaponBlend (002E3D40): (esi the entity; the mode at [esp+0x74]) 0x2DF3E0 matrix read and the blend computed
// for mode 0, 1 or 2
void G_ComputeWeaponBlend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = c.esp - 0x60u;  // 002E3D40 lea eax, [esp-0x60]
    c.esp = c.esp - 0x6Cu;  // 002E3D44 sub esp, 0x6C
    Push(c, c.eax);  // 002E3D47 push eax
    c.eax = c.esi;  // 002E3D48 mov eax, esi
    CallAt(c, 0x002DF3E0, 0x002E3D4F);  // 002E3D4A call 0x002DF3E0
    c.ecx = R32(c.esp + 0x74u);  // 002E3D4F mov ecx, [esp+0x74]
    c.eax = R32(c.esi + 0x3CCu);  // 002E3D53 mov eax, [esi+0x3CC]
    c.esp = c.esp + 0x4u;  // 002E3D59 add esp, 0x04
    ua = c.ecx; ub = 0x0u;
    c.ecx = c.ecx - 0x0u;  // 002E3D5C sub ecx, 0x00
    if (ua != ub) {  // 002E3D5F jz 0x002E3E6D
        c.ecx = c.ecx - 1u;  // 002E3D65 dec ecx
        if (c.ecx != 0) {  // 002E3D66 jz 0x002E3E1C
            c.ecx = c.ecx - 1u;  // 002E3D6C dec ecx
            if (c.ecx != 0) goto loc_002E3F08;  // 002E3D6D jnz 0x002E3F08
            LoadSS(c, 0, R32(c.eax + 0x34u));  // 002E3D73 movss xmm0, dword ptr [eax+0x34]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002E3D78 mulss xmm0, [esp+0x0C]
            LoadSS(c, 1, R32(c.esp + 0x18u));  // 002E3D7E movss xmm1, dword ptr [esp+0x18]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x38u));  // 002E3D84 mulss xmm1, [eax+0x38]
            LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 002E3D89 movss xmm2, dword ptr [esp+0x1C]
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x38u));  // 002E3D8F mulss xmm2, [eax+0x38]
            LoadSS(c, 3, R32(c.esp + 0x20u));  // 002E3D94 movss xmm3, dword ptr [esp+0x20]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x38u));  // 002E3D9A mulss xmm3, [eax+0x38]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E3D9F addss xmm0, xmm1
            LoadSS(c, 1, R32(c.esp + 0x24u));  // 002E3DA3 movss xmm1, dword ptr [esp+0x24]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x3Cu));  // 002E3DA9 mulss xmm1, [eax+0x3C]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E3DAE addss xmm0, xmm1
            LoadSS(c, 1, R32(c.eax + 0x34u));  // 002E3DB2 movss xmm1, dword ptr [eax+0x34]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 002E3DB7 mulss xmm1, [esp+0x10]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 002E3DBD addss xmm0, [esp+0x30]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002E3DC3 addss xmm1, xmm2
            LoadSS(c, 2, R32(c.esp + 0x28u));  // 002E3DC7 movss xmm2, dword ptr [esp+0x28]
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x3Cu));  // 002E3DCD mulss xmm2, [eax+0x3C]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002E3DD2 addss xmm1, xmm2
            LoadSS(c, 2, R32(c.eax + 0x34u));  // 002E3DD6 movss xmm2, dword ptr [eax+0x34]
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x14u));  // 002E3DDB mulss xmm2, [esp+0x14]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 002E3DE1 addss xmm1, [esp+0x34]
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002E3DE7 addss xmm2, xmm3
            LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 002E3DEB movss xmm3, dword ptr [esp+0x2C]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x3Cu));  // 002E3DF1 mulss xmm3, [eax+0x3C]
            W32(c.esi + 0x140u, c.xmm[0].u[0]);  // 002E3DF6 movss [esi+0x140], xmm0
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002E3DFE addss xmm2, xmm3
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x38u));  // 002E3E02 addss xmm2, [esp+0x38]
            W32(c.esi + 0x144u, c.xmm[1].u[0]);  // 002E3E08 movss [esi+0x144], xmm1
            W32(c.esi + 0x148u, c.xmm[2].u[0]);  // 002E3E10 movss [esi+0x148], xmm2
            c.esp = c.esp + 0x6Cu;  // 002E3E18 add esp, 0x6C
            return Ret(c);  // 002E3E1B ret
        }
        c.eax = c.eax + 0x10u;  // 002E3E1C add eax, 0x10
        Push(c, c.eax);  // 002E3E1F push eax
        c.edx = c.esp + 0x40u;  // 002E3E20 lea edx, [esp+0x40]
        c.eax = c.esp + 0x10u;  // 002E3E24 lea eax, [esp+0x10]
        CallAt(c, 0x002954A0, 0x002E3E2D);  // 002E3E28 call 0x002954A0
        LoadSS(c, 0, R32(c.esp + 0x64u));  // 002E3E2D movss xmm0, dword ptr [esp+0x64]
        W32(c.esi + 0x140u, c.xmm[0].u[0]);  // 002E3E33 movss [esi+0x140], xmm0
        LoadSS(c, 0, R32(c.esp + 0x68u));  // 002E3E3B movss xmm0, dword ptr [esp+0x68]
        W32(c.esi + 0x144u, c.xmm[0].u[0]);  // 002E3E41 movss [esi+0x144], xmm0
        LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 002E3E49 movss xmm0, dword ptr [esp+0x6C]
        c.esp = c.esp + 0x4u;  // 002E3E4F add esp, 0x04
        c.ecx = c.edx;  // 002E3E52 mov ecx, edx
        W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 002E3E54 movss [esi+0x148], xmm0
        CallAt(c, 0x002A1830, 0x002E3E61);  // 002E3E5C call 0x002A1830
        W32(c.esi + 0x154u, c.xmm[0].u[0]);  // 002E3E61 movss [esi+0x154], xmm0
        c.esp = c.esp + 0x6Cu;  // 002E3E69 add esp, 0x6C
        return Ret(c);  // 002E3E6C ret
    }
    c.eax = c.eax + 0x10u;  // 002E3E6D add eax, 0x10
    Push(c, c.eax);  // 002E3E70 push eax
    c.edx = c.esp + 0x40u;  // 002E3E71 lea edx, [esp+0x40]
    c.eax = c.esp + 0x10u;  // 002E3E75 lea eax, [esp+0x10]
    CallAt(c, 0x002954A0, 0x002E3E7E);  // 002E3E79 call 0x002954A0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 002E3E7E movss xmm0, dword ptr [esp+0x64]
    W32(c.esi + 0x140u, c.xmm[0].u[0]);  // 002E3E84 movss [esi+0x140], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 002E3E8C movss xmm0, dword ptr [esp+0x68]
    W32(c.esi + 0x144u, c.xmm[0].u[0]);  // 002E3E92 movss [esi+0x144], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 002E3E9A movss xmm0, dword ptr [esp+0x6C]
    W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 002E3EA0 movss [esi+0x148], xmm0
    LoadSS(c, 0, R32(c.esi + 0x150u));  // 002E3EA8 movss xmm0, dword ptr [esi+0x150]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002E3EB0 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.esi + 0x154u));  // 002E3EB6 movss xmm0, dword ptr [esi+0x154]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002E3EBE movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esi + 0x158u));  // 002E3EC4 movss xmm0, dword ptr [esi+0x158]
    c.esp = c.esp + 0x4u;  // 002E3ECC add esp, 0x04
    c.eax = c.esp;  // 002E3ECF lea eax, [esp]
    c.ecx = c.edx;  // 002E3ED2 mov ecx, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002E3ED4 movss [esp+0x08], xmm0
    CallAt(c, 0x002A27F0, 0x002E3EDF);  // 002E3EDA call 0x002A27F0
    LoadSS(c, 0, R32(c.esp));  // 002E3EDF movss xmm0, dword ptr [esp]
    W32(c.esi + 0x150u, c.xmm[0].u[0]);  // 002E3EE4 movss [esi+0x150], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002E3EEC movss xmm0, dword ptr [esp+0x04]
    W32(c.esi + 0x154u, c.xmm[0].u[0]);  // 002E3EF2 movss [esi+0x154], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002E3EFA movss xmm0, dword ptr [esp+0x08]
    W32(c.esi + 0x158u, c.xmm[0].u[0]);  // 002E3F00 movss [esi+0x158], xmm0
loc_002E3F08:
    c.esp = c.esp + 0x6Cu;  // 002E3F08 add esp, 0x6C
    return Ret(c);  // 002E3F0B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002E3D40) { decomp::G_ComputeWeaponBlend(ctx); }
