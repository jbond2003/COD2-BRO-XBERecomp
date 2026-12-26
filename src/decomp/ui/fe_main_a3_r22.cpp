// ui / fe_main, agent 3 round 22: small functions (0x31A710, 0x31B880, 0x31B8B0, 0x31BA90, 0x31C1B0, 0x31C1E0,
// 0x31CFA0, 0x31CFD0, 0x31D110, 0x322D30).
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

// st(i) of the x87 stack
inline double& ST_a3_r22(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r22(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r22(c, 0));
    x87_pop(c);
}

// FE_ShowSelected (0031A710): (esi the screen) the +0x38 item given its text, +0x40 set and 0x31A490 tail-called
void FE_ShowSelected(X86Context& c) {
    c.ecx = R32(c.esi + 0x38u);  // 0031A710 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0031A713 mov eax, [ecx]
    Push(c, 0x82B854u);  // 0031A715 push 0x82B854
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031A71D);  // 0031A71A call [eax+0x6C]
    W8(c.esi + 0x40u, uint8_t(0x1u));  // 0031A71D mov byte ptr [esi+0x40], 0x01
    c.eax = c.esi;  // 0031A721 mov eax, esi
    return Jump(c, 0x0031A490);  // 0031A723 jmp 0x0031A490
}

// FE_BonusConceptClose (0031B880): (eax the screen) the +0x38 item reset, +0xC0 cleared, FE_BonusConceptFreeImage and
// the refresh run
void FE_BonusConceptClose(X86Context& c) {
    Push(c, c.esi);  // 0031B880 push esi
    c.esi = c.eax;  // 0031B881 mov esi, eax
    c.ecx = R32(c.esi + 0x38u);  // 0031B883 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0031B886 mov eax, [ecx]
    Push(c, 0x82B618u);  // 0031B888 push 0x82B618
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031B890);  // 0031B88D call [eax+0x6C]
    c.ecx = R32(c.esi + 0x38u);  // 0031B890 mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 0031B893 mov edx, [ecx]
    Push(c, 0x0u);  // 0031B895 push 0x00
    Push(c, 0x0u);  // 0031B897 push 0x00
    CallAt(c, R32(c.edx + 0x70u), 0x0031B89C);  // 0031B899 call [edx+0x70]
    W8(c.esi + 0xC0u, uint8_t(0x0u));  // 0031B89C mov byte ptr [esi+0xC0], 0x00
    CallAt(c, 0x0030DAA0, 0x0031B8A8);  // 0031B8A3 call 0x0030DAA0
    c.eax = c.esi;  // 0031B8A8 mov eax, esi
    c.esi = Pop(c);  // 0031B8AA pop esi
    return Jump(c, 0x0031B730);  // 0031B8AB jmp 0x0031B730
}

// FE_BonusConceptOpen (0031B8B0): (esi the screen) the +0x38 item given its text and moved, +0xC0 set and 0x31B730
// tail-called
void FE_BonusConceptOpen(X86Context& c) {
    c.ecx = R32(c.esi + 0x38u);  // 0031B8B0 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0031B8B3 mov eax, [ecx]
    Push(c, 0x82B854u);  // 0031B8B5 push 0x82B854
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031B8BD);  // 0031B8BA call [eax+0x6C]
    c.ecx = R32(c.esi + 0x38u);  // 0031B8BD mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 0031B8C0 mov edx, [ecx]
    Push(c, 0x0u);  // 0031B8C2 push 0x00
    Push(c, 0x43480000u);  // 0031B8C4 push 0x43480000
    CallAt(c, R32(c.edx + 0x70u), 0x0031B8CC);  // 0031B8C9 call [edx+0x70]
    W8(c.esi + 0xC0u, uint8_t(0x1u));  // 0031B8CC mov byte ptr [esi+0xC0], 0x01
    c.eax = c.esi;  // 0031B8D3 mov eax, esi
    return Jump(c, 0x0031B730);  // 0031B8D5 jmp 0x0031B730
}

// FE_BonusConceptUpdate (0031BA90): (ecx the screen; ret 4) 0x314BA0, then the open image faded in by the time step
// (method 0x7C)
void FE_BonusConceptUpdate(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x4u);  // 0031BA90 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 0031BA94 push ebx
    Push(c, c.ebp);  // 0031BA95 push ebp
    Push(c, c.esi);  // 0031BA96 push esi
    Push(c, c.edi);  // 0031BA97 push edi
    Push(c, c.eax);  // 0031BA98 push eax
    c.esi = c.ecx;  // 0031BA99 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0031BAA0);  // 0031BA9B call 0x00314BA0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 0031BAA0 mov al, byte ptr [esi+0x44]
    if ((c.eax & 0xFF) != 0) {  // 0031BAA5 jz 0x0031BAE0
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 0031BAA7 movss xmm0, dword ptr [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 0031BAAD fld [0x0083EB10]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x40u));  // 0031BAB3 addss xmm0, [esi+0x40]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0031BAB8 movss [esp+0x14], xmm0
        x87_push(c, double(F(c.esp + 0x14u)));  // 0031BABE fld [esp+0x14]
        W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0031BAC2 movss [esi+0x40], xmm0
        da = ST_a3_r22(c, 0); db = ST_a3_r22(c, 1); x87_pop(c);  // 0031BAC7 fcomip st0, st1
        { ST_a3_r22(c, 0) = ST_a3_r22(c, 0); x87_pop(c); }  // 0031BAC9 fstp st0
        if (!(da >= db)) goto loc_0031BB01;  // 0031BACB jb 0x0031BB01
        LoadSS(c, 0, R32(0x83EB20u));  // 0031BACD movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0031BAD5 movss [esi+0x40], xmm0
        W8(c.esi + 0x44u, uint8_t(0x0u));  // 0031BADA mov byte ptr [esi+0x44], 0x00
        goto loc_0031BB01;  // 0031BADE jmp 0x0031BB01
    }
    LoadSS(c, 0, R32(c.esi + 0x40u));  // 0031BAE0 movss xmm0, dword ptr [esi+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0031BAE5 subss xmm0, [esp+0x14]
    c.xmm[1] = X86Xmm{};  // 0031BAEB xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0031BAF1 movss [esi+0x40], xmm0
    if (!(fa >= fb)) goto loc_0031BB01;  // 0031BAF6 jb 0x0031BB01
    W32(c.esi + 0x40u, c.xmm[1].u[0]);  // 0031BAF8 movss [esi+0x40], xmm1
    W8(c.esi + 0x44u, uint8_t(0x1u));  // 0031BAFD mov byte ptr [esi+0x44], 0x01
loc_0031BB01:
    c.ebx = c.esi + 0x48u;  // 0031BB01 lea ebx, [esi+0x48]
    c.edi = c.ebx;  // 0031BB04 mov edi, ebx
    c.ebp = 0xDu;  // 0031BB06 mov ebp, 0x0D
    goto loc_0031BB10;  // 0031BB0B jmp 0x0031BB10
loc_0031BB10:
    c.ecx = R32(c.edi);  // 0031BB10 mov ecx, [edi]
    c.eax = R32(c.esi + 0x40u);  // 0031BB12 mov eax, [esi+0x40]
    c.edx = R32(c.ecx);  // 0031BB15 mov edx, [ecx]
    Push(c, c.eax);  // 0031BB17 push eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0031BB1B);  // 0031BB18 call [edx+0x7C]
    c.edi = c.edi + 0x4u;  // 0031BB1B add edi, 0x04
    c.ebp = c.ebp - 1u;  // 0031BB1E dec ebp
    if (c.ebp != 0) goto loc_0031BB10;  // 0031BB1F jnz 0x0031BB10
    c.edi = 0u;  // 0031BB21 xor edi, edi
loc_0031BB23:
    SetLow8(c.eax, uint32_t(R8(c.esi + c.edi * 1 + 0x7Cu)));  // 0031BB23 mov al, byte ptr [esi+edi*1+0x7C]
    if ((c.eax & 0xFF) == 0) {  // 0031BB29 jnz 0x0031BB34
        c.ecx = R32(c.ebx);  // 0031BB2B mov ecx, [ebx]
        c.edx = R32(c.ecx);  // 0031BB2D mov edx, [ecx]
        Push(c, 0x0u);  // 0031BB2F push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x0031BB34);  // 0031BB31 call [edx+0x7C]
    }
    c.edi = c.edi + 1u;  // 0031BB34 inc edi
    c.ebx = c.ebx + 0x4u;  // 0031BB35 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(0xDu)) goto loc_0031BB23;  // 0031BB3B jl 0x0031BB23
    c.edi = Pop(c);  // 0031BB3D pop edi
    c.esi = Pop(c);  // 0031BB3E pop esi
    c.ebp = Pop(c);  // 0031BB3F pop ebp
    c.ebx = Pop(c);  // 0031BB40 pop ebx
    return Ret(c, 0x4);  // 0031BB41 ret 0x04
}

// FE_BonusVehicleClose (0031C1B0): (eax the screen) the +0x38 item reset, +0x88 cleared, FE_BonusVehicleFreeImage and
// the refresh run
void FE_BonusVehicleClose(X86Context& c) {
    Push(c, c.esi);  // 0031C1B0 push esi
    c.esi = c.eax;  // 0031C1B1 mov esi, eax
    c.ecx = R32(c.esi + 0x38u);  // 0031C1B3 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0031C1B6 mov eax, [ecx]
    Push(c, 0x82B618u);  // 0031C1B8 push 0x82B618
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031C1C0);  // 0031C1BD call [eax+0x6C]
    c.ecx = R32(c.esi + 0x38u);  // 0031C1C0 mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 0031C1C3 mov edx, [ecx]
    Push(c, 0x0u);  // 0031C1C5 push 0x00
    Push(c, 0x0u);  // 0031C1C7 push 0x00
    CallAt(c, R32(c.edx + 0x70u), 0x0031C1CC);  // 0031C1C9 call [edx+0x70]
    W8(c.esi + 0x88u, uint8_t(0x0u));  // 0031C1CC mov byte ptr [esi+0x88], 0x00
    CallAt(c, 0x0030DB00, 0x0031C1D8);  // 0031C1D3 call 0x0030DB00
    c.eax = c.esi;  // 0031C1D8 mov eax, esi
    c.esi = Pop(c);  // 0031C1DA pop esi
    return Jump(c, 0x0031BF70);  // 0031C1DB jmp 0x0031BF70
}

// FE_BonusVehicleOpen (0031C1E0): (esi the screen) the +0x38 item given its text and moved, +0x88 set and 0x31BF70
// tail-called
void FE_BonusVehicleOpen(X86Context& c) {
    c.ecx = R32(c.esi + 0x38u);  // 0031C1E0 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0031C1E3 mov eax, [ecx]
    Push(c, 0x82B854u);  // 0031C1E5 push 0x82B854
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031C1ED);  // 0031C1EA call [eax+0x6C]
    c.ecx = R32(c.esi + 0x38u);  // 0031C1ED mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 0031C1F0 mov edx, [ecx]
    Push(c, 0x0u);  // 0031C1F2 push 0x00
    Push(c, 0x43480000u);  // 0031C1F4 push 0x43480000
    CallAt(c, R32(c.edx + 0x70u), 0x0031C1FC);  // 0031C1F9 call [edx+0x70]
    W8(c.esi + 0x88u, uint8_t(0x1u));  // 0031C1FC mov byte ptr [esi+0x88], 0x01
    c.eax = c.esi;  // 0031C203 mov eax, esi
    return Jump(c, 0x0031BF70);  // 0031C205 jmp 0x0031BF70
}

// FE_BonusWeaponClose (0031CFA0): (eax the screen) the +0x38 item reset, +0xAC cleared, FE_BonusWeaponFreeImage and
// 0x31CD50 tail-called
void FE_BonusWeaponClose(X86Context& c) {
    Push(c, c.esi);  // 0031CFA0 push esi
    c.esi = c.eax;  // 0031CFA1 mov esi, eax
    c.ecx = R32(c.esi + 0x38u);  // 0031CFA3 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0031CFA6 mov eax, [ecx]
    Push(c, 0x82B618u);  // 0031CFA8 push 0x82B618
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031CFB0);  // 0031CFAD call [eax+0x6C]
    W8(c.esi + 0xACu, uint8_t(0x0u));  // 0031CFB0 mov byte ptr [esi+0xAC], 0x00
    CallAt(c, 0x0030DB60, 0x0031CFBC);  // 0031CFB7 call 0x0030DB60
    c.eax = c.esi;  // 0031CFBC mov eax, esi
    c.esi = Pop(c);  // 0031CFBE pop esi
    return Jump(c, 0x0031CD50);  // 0031CFBF jmp 0x0031CD50
}

// FE_BonusWeaponOpen (0031CFD0): (esi the screen) the +0x38 item given its text, +0xAC set and 0x31CD50 tail-called
void FE_BonusWeaponOpen(X86Context& c) {
    c.ecx = R32(c.esi + 0x38u);  // 0031CFD0 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0031CFD3 mov eax, [ecx]
    Push(c, 0x82B854u);  // 0031CFD5 push 0x82B854
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031CFDD);  // 0031CFDA call [eax+0x6C]
    W8(c.esi + 0xACu, uint8_t(0x1u));  // 0031CFDD mov byte ptr [esi+0xAC], 0x01
    c.eax = c.esi;  // 0031CFE4 mov eax, esi
    return Jump(c, 0x0031CD50);  // 0031CFE6 jmp 0x0031CD50
}

// FE_BonusWeaponUpdate (0031D110): (ecx the screen; ret 4) 0x314BA0, then the open image faded in by the time step
// (method 0x7C)
void FE_BonusWeaponUpdate(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x4u);  // 0031D110 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 0031D114 push ebx
    Push(c, c.ebp);  // 0031D115 push ebp
    Push(c, c.esi);  // 0031D116 push esi
    Push(c, c.edi);  // 0031D117 push edi
    Push(c, c.eax);  // 0031D118 push eax
    c.esi = c.ecx;  // 0031D119 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0031D120);  // 0031D11B call 0x00314BA0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4Cu)));  // 0031D120 mov al, byte ptr [esi+0x4C]
    if ((c.eax & 0xFF) != 0) {  // 0031D125 jz 0x0031D160
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 0031D127 movss xmm0, dword ptr [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 0031D12D fld [0x0083EB10]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x48u));  // 0031D133 addss xmm0, [esi+0x48]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0031D138 movss [esp+0x14], xmm0
        x87_push(c, double(F(c.esp + 0x14u)));  // 0031D13E fld [esp+0x14]
        W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0031D142 movss [esi+0x48], xmm0
        da = ST_a3_r22(c, 0); db = ST_a3_r22(c, 1); x87_pop(c);  // 0031D147 fcomip st0, st1
        { ST_a3_r22(c, 0) = ST_a3_r22(c, 0); x87_pop(c); }  // 0031D149 fstp st0
        if (!(da >= db)) goto loc_0031D181;  // 0031D14B jb 0x0031D181
        LoadSS(c, 0, R32(0x83EB20u));  // 0031D14D movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0031D155 movss [esi+0x48], xmm0
        W8(c.esi + 0x4Cu, uint8_t(0x0u));  // 0031D15A mov byte ptr [esi+0x4C], 0x00
        goto loc_0031D181;  // 0031D15E jmp 0x0031D181
    }
    LoadSS(c, 0, R32(c.esi + 0x48u));  // 0031D160 movss xmm0, dword ptr [esi+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0031D165 subss xmm0, [esp+0x14]
    c.xmm[1] = X86Xmm{};  // 0031D16B xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0031D171 movss [esi+0x48], xmm0
    if (!(fa >= fb)) goto loc_0031D181;  // 0031D176 jb 0x0031D181
    W32(c.esi + 0x48u, c.xmm[1].u[0]);  // 0031D178 movss [esi+0x48], xmm1
    W8(c.esi + 0x4Cu, uint8_t(0x1u));  // 0031D17D mov byte ptr [esi+0x4C], 0x01
loc_0031D181:
    c.ebx = c.esi + 0x50u;  // 0031D181 lea ebx, [esi+0x50]
    c.edi = c.ebx;  // 0031D184 mov edi, ebx
    c.ebp = 0xAu;  // 0031D186 mov ebp, 0x0A
    goto loc_0031D190;  // 0031D18B jmp 0x0031D190
loc_0031D190:
    c.ecx = R32(c.edi);  // 0031D190 mov ecx, [edi]
    c.eax = R32(c.esi + 0x48u);  // 0031D192 mov eax, [esi+0x48]
    c.edx = R32(c.ecx);  // 0031D195 mov edx, [ecx]
    Push(c, c.eax);  // 0031D197 push eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0031D19B);  // 0031D198 call [edx+0x7C]
    c.edi = c.edi + 0x4u;  // 0031D19B add edi, 0x04
    c.ebp = c.ebp - 1u;  // 0031D19E dec ebp
    if (c.ebp != 0) goto loc_0031D190;  // 0031D19F jnz 0x0031D190
    c.edi = 0u;  // 0031D1A1 xor edi, edi
loc_0031D1A3:
    SetLow8(c.eax, uint32_t(R8(c.esi + c.edi * 1 + 0x78u)));  // 0031D1A3 mov al, byte ptr [esi+edi*1+0x78]
    if ((c.eax & 0xFF) == 0) {  // 0031D1A9 jnz 0x0031D1B4
        c.ecx = R32(c.ebx);  // 0031D1AB mov ecx, [ebx]
        c.edx = R32(c.ecx);  // 0031D1AD mov edx, [ecx]
        Push(c, 0x0u);  // 0031D1AF push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x0031D1B4);  // 0031D1B1 call [edx+0x7C]
    }
    c.edi = c.edi + 1u;  // 0031D1B4 inc edi
    c.ebx = c.ebx + 0x4u;  // 0031D1B5 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(0xAu)) goto loc_0031D1A3;  // 0031D1BB jl 0x0031D1A3
    c.edi = Pop(c);  // 0031D1BD pop edi
    c.esi = Pop(c);  // 0031D1BE pop esi
    c.ebp = Pop(c);  // 0031D1BF pop ebp
    c.ebx = Pop(c);  // 0031D1C0 pop ebx
    return Ret(c, 0x4);  // 0031D1C1 ret 0x04
}

// FE_OptionsBuild (00322D30): (ecx the screen) its items found by name (0x321650), panels allocated and set up
void FE_OptionsBuild(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x88u;  // 00322D30 sub esp, 0x88
    Push(c, c.ebx);  // 00322D36 push ebx
    Push(c, c.ebp);  // 00322D37 push ebp
    Push(c, c.esi);  // 00322D38 push esi
    c.esi = R32(c.esp + 0x98u);  // 00322D39 mov esi, [esp+0x98]
    Push(c, c.edi);  // 00322D40 push edi
    Push(c, 0x82D8F4u);  // 00322D41 push 0x82D8F4
    c.eax = c.esi;  // 00322D46 mov eax, esi
    c.edi = c.ecx;  // 00322D48 mov edi, ecx
    CallAt(c, 0x00321650, 0x00322D4F);  // 00322D4A call 0x00321650
    W32(c.edi + 0x30u, c.eax);  // 00322D4F mov [edi+0x30], eax
    Push(c, 0x82D8ECu);  // 00322D52 push 0x82D8EC
    c.eax = c.esi;  // 00322D57 mov eax, esi
    c.ebp = c.edi + 0x8u;  // 00322D59 lea ebp, [edi+0x08]
    CallAt(c, 0x00321650, 0x00322D61);  // 00322D5C call 0x00321650
    W32(c.ebp, c.eax);  // 00322D61 mov [ebp], eax
    Push(c, 0x82D8E4u);  // 00322D64 push 0x82D8E4
    c.eax = c.esi;  // 00322D69 mov eax, esi
    CallAt(c, 0x00321650, 0x00322D70);  // 00322D6B call 0x00321650
    W32(c.edi + 0xCu, c.eax);  // 00322D70 mov [edi+0x0C], eax
    Push(c, 0x82D8DCu);  // 00322D73 push 0x82D8DC
    c.eax = c.esi;  // 00322D78 mov eax, esi
    CallAt(c, 0x00321650, 0x00322D7F);  // 00322D7A call 0x00321650
    W32(c.edi + 0x10u, c.eax);  // 00322D7F mov [edi+0x10], eax
    Push(c, 0x82D8D4u);  // 00322D82 push 0x82D8D4
    c.eax = c.esi;  // 00322D87 mov eax, esi
    CallAt(c, 0x00321650, 0x00322D8E);  // 00322D89 call 0x00321650
    W32(c.edi + 0x14u, c.eax);  // 00322D8E mov [edi+0x14], eax
    Push(c, 0x82D8CCu);  // 00322D91 push 0x82D8CC
    c.eax = c.esi;  // 00322D96 mov eax, esi
    CallAt(c, 0x00321650, 0x00322D9D);  // 00322D98 call 0x00321650
    W32(c.edi + 0x18u, c.eax);  // 00322D9D mov [edi+0x18], eax
    Push(c, 0x82D8C4u);  // 00322DA0 push 0x82D8C4
    c.eax = c.esi;  // 00322DA5 mov eax, esi
    CallAt(c, 0x00321650, 0x00322DAC);  // 00322DA7 call 0x00321650
    W32(c.edi + 0x1Cu, c.eax);  // 00322DAC mov [edi+0x1C], eax
    Push(c, 0x82D8BCu);  // 00322DAF push 0x82D8BC
    c.eax = c.esi;  // 00322DB4 mov eax, esi
    CallAt(c, 0x00321650, 0x00322DBB);  // 00322DB6 call 0x00321650
    W32(c.edi + 0x20u, c.eax);  // 00322DBB mov [edi+0x20], eax
    Push(c, 0x82D8B4u);  // 00322DBE push 0x82D8B4
    c.eax = c.esi;  // 00322DC3 mov eax, esi
    CallAt(c, 0x00321650, 0x00322DCA);  // 00322DC5 call 0x00321650
    W32(c.edi + 0x24u, c.eax);  // 00322DCA mov [edi+0x24], eax
    Push(c, 0x82D8ACu);  // 00322DCD push 0x82D8AC
    c.eax = c.esi;  // 00322DD2 mov eax, esi
    CallAt(c, 0x00321650, 0x00322DD9);  // 00322DD4 call 0x00321650
    W32(c.edi + 0x28u, c.eax);  // 00322DD9 mov [edi+0x28], eax
    Push(c, 0x82D8A4u);  // 00322DDC push 0x82D8A4
    c.eax = c.esi;  // 00322DE1 mov eax, esi
    CallAt(c, 0x00321650, 0x00322DE8);  // 00322DE3 call 0x00321650
    W32(c.edi + 0x2Cu, c.eax);  // 00322DE8 mov [edi+0x2C], eax
    c.eax = c.ebp;  // 00322DEB mov eax, ebp
    W32(c.esp + 0x24u, c.eax);  // 00322DED mov [esp+0x24], eax
    W32(c.esp + 0x20u, 0xAu);  // 00322DF1 mov dword ptr [esp+0x20], 0x0A
    SetLow8(c.ebx, 0xFFu);  // 00322DF9 mov bl, 0xFF
    goto loc_00322E00;  // 00322DFB jmp 0x00322E00
loc_00322E00:
    c.ecx = R32(c.eax);  // 00322E00 mov ecx, [eax]
    ua = c.ecx;
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00322E04 mov byte ptr [esp+0x28], 0x00
    W8(c.esp + 0x29u, uint8_t((c.ebx & 0xFF)));  // 00322E09 mov byte ptr [esp+0x29], bl
    W8(c.esp + 0x2Au, uint8_t(0x0u));  // 00322E0D mov byte ptr [esp+0x2A], 0x00
    W8(c.esp + 0x2Bu, uint8_t((c.ebx & 0xFF)));  // 00322E12 mov byte ptr [esp+0x2B], bl
    if (ua != 0) {  // 00322E16 jz 0x00322E2A
        c.eax = c.ecx;  // 00322E18 mov eax, ecx
        c.ecx = R32(c.esp + 0x28u);  // 00322E1A mov ecx, [esp+0x28]
        c.edx = R32(c.eax);  // 00322E1E mov edx, [eax]
        Push(c, c.ecx);  // 00322E20 push ecx
        c.ecx = c.eax;  // 00322E21 mov ecx, eax
        CallAt(c, R32(c.edx + 0x70u), 0x00322E26);  // 00322E23 call [edx+0x70]
        c.eax = R32(c.esp + 0x24u);  // 00322E26 mov eax, [esp+0x24]
    }
    c.ecx = R32(c.esp + 0x20u);  // 00322E2A mov ecx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 00322E2E add eax, 0x04
    c.ecx = c.ecx - 1u;  // 00322E31 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x24u, c.eax);  // 00322E32 mov [esp+0x24], eax
    W32(c.esp + 0x20u, c.ecx);  // 00322E36 mov [esp+0x20], ecx
    if (ua != 0) goto loc_00322E00;  // 00322E3A jnz 0x00322E00
    Push(c, 0x82D89Cu);  // 00322E3C push 0x82D89C
    c.eax = c.esi;  // 00322E41 mov eax, esi
    CallAt(c, 0x00321650, 0x00322E48);  // 00322E43 call 0x00321650
    c.edx = R32(c.eax);  // 00322E48 mov edx, [eax]
    Push(c, 0x0u);  // 00322E4A push 0x00
    c.ecx = c.eax;  // 00322E4C mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x00322E51);  // 00322E4E call [edx+0x34]
    Push(c, 0x82D894u);  // 00322E51 push 0x82D894
    c.eax = c.esi;  // 00322E56 mov eax, esi
    CallAt(c, 0x00321650, 0x00322E5D);  // 00322E58 call 0x00321650
    c.edx = R32(c.eax);  // 00322E5D mov edx, [eax]
    Push(c, 0x0u);  // 00322E5F push 0x00
    c.ecx = c.eax;  // 00322E61 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x00322E66);  // 00322E63 call [edx+0x34]
    Push(c, 0x82D88Cu);  // 00322E66 push 0x82D88C
    c.eax = c.esi;  // 00322E6B mov eax, esi
    CallAt(c, 0x00321650, 0x00322E72);  // 00322E6D call 0x00321650
    c.edx = R32(c.eax);  // 00322E72 mov edx, [eax]
    Push(c, 0x0u);  // 00322E74 push 0x00
    c.ecx = c.eax;  // 00322E76 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x00322E7B);  // 00322E78 call [edx+0x34]
    Push(c, 0x82D884u);  // 00322E7B push 0x82D884
    c.eax = c.esi;  // 00322E80 mov eax, esi
    CallAt(c, 0x00321650, 0x00322E87);  // 00322E82 call 0x00321650
    c.edx = R32(c.eax);  // 00322E87 mov edx, [eax]
    Push(c, 0x0u);  // 00322E89 push 0x00
    c.ecx = c.eax;  // 00322E8B mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x00322E90);  // 00322E8D call [edx+0x34]
    c.ecx = R32(c.ebp);  // 00322E90 mov ecx, [ebp]
    c.eax = R32(c.ecx);  // 00322E93 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x9Cu), 0x00322E9B);  // 00322E95 call [eax+0x9C]
    FstpF_a3_r22(c, c.edi + 0x58u);  // 00322E9B fstp [edi+0x58]
    c.ecx = R32(c.ebp);  // 00322E9E mov ecx, [ebp]
    c.edx = R32(c.ecx);  // 00322EA1 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xA0u), 0x00322EA9);  // 00322EA3 call [edx+0xA0]
    FstpF_a3_r22(c, c.edi + 0x5Cu);  // 00322EA9 fstp [edi+0x5C]
    LoadSS(c, 0, R32(0x83EEB4u));  // 00322EAC movss xmm0, dword ptr [0x0083EEB4]
    LoadSS(c, 1, R32(0x83EEB0u));  // 00322EB4 movss xmm1, dword ptr [0x0083EEB0]
    W32(c.edi + 0x48u, c.xmm[0].u[0]);  // 00322EBC movss [edi+0x48], xmm0
    c.xmm[0] = X86Xmm{};  // 00322EC1 xorps xmm0, xmm0
    W32(c.edi + 0x50u, c.xmm[1].u[0]);  // 00322EC4 movss [edi+0x50], xmm1
    LoadSS(c, 1, R32(0x83EEACu));  // 00322EC9 movss xmm1, dword ptr [0x0083EEAC]
    Push(c, 0x40u);  // 00322ED1 push 0x40
    W32(c.edi + 0x4Cu, c.xmm[0].u[0]);  // 00322ED3 movss [edi+0x4C], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00322ED8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00322EDE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00322EE4 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00322EEA movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00322EF0 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00322EF6 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00322EFC movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00322F02 movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00322F08 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00322F0E movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00322F14 movss [esp+0x64], xmm1
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00322F1A movss [esp+0x68], xmm0
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00322F20 mov byte ptr [esp+0x14], bl
    W8(c.esp + 0x15u, uint8_t((c.ebx & 0xFF)));  // 00322F24 mov byte ptr [esp+0x15], bl
    W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 00322F28 mov byte ptr [esp+0x16], bl
    W8(c.esp + 0x17u, uint8_t((c.ebx & 0xFF)));  // 00322F2C mov byte ptr [esp+0x17], bl
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00322F30 mov byte ptr [esp+0x18], bl
    W8(c.esp + 0x19u, uint8_t((c.ebx & 0xFF)));  // 00322F34 mov byte ptr [esp+0x19], bl
    W8(c.esp + 0x1Au, uint8_t((c.ebx & 0xFF)));  // 00322F38 mov byte ptr [esp+0x1A], bl
    W8(c.esp + 0x1Bu, uint8_t((c.ebx & 0xFF)));  // 00322F3C mov byte ptr [esp+0x1B], bl
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00322F40 mov byte ptr [esp+0x1C], bl
    W8(c.esp + 0x1Du, uint8_t((c.ebx & 0xFF)));  // 00322F44 mov byte ptr [esp+0x1D], bl
    W8(c.esp + 0x1Eu, uint8_t((c.ebx & 0xFF)));  // 00322F48 mov byte ptr [esp+0x1E], bl
    W8(c.esp + 0x1Fu, uint8_t((c.ebx & 0xFF)));  // 00322F4C mov byte ptr [esp+0x1F], bl
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00322F50 mov byte ptr [esp+0x20], bl
    W8(c.esp + 0x21u, uint8_t((c.ebx & 0xFF)));  // 00322F54 mov byte ptr [esp+0x21], bl
    W8(c.esp + 0x22u, uint8_t((c.ebx & 0xFF)));  // 00322F58 mov byte ptr [esp+0x22], bl
    W8(c.esp + 0x23u, uint8_t((c.ebx & 0xFF)));  // 00322F5C mov byte ptr [esp+0x23], bl
    CallAt(c, 0x00042C10, 0x00322F65);  // 00322F60 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00322F65 add esp, 0x04
    if (c.eax != 0) {  // 00322F6A jz 0x00322F7A
        Push(c, 0x82D878u);  // 00322F6C push 0x82D878
        c.esi = c.eax;  // 00322F71 mov esi, eax
        CallAt(c, 0x00317050, 0x00322F78);  // 00322F73 call 0x00317050
        goto loc_00322F7C;  // 00322F78 jmp 0x00322F7C
    }
    c.eax = 0u;  // 00322F7A xor eax, eax
loc_00322F7C:
    Push(c, 0x82DC78u);  // 00322F7C push 0x82DC78
    Push(c, 0x0u);  // 00322F81 push 0x00
    Push(c, 0x7u);  // 00322F83 push 0x07
    c.ecx = c.esp + 0x1Cu;  // 00322F85 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00322F89 push ecx
    c.ecx = c.esp + 0x48u;  // 00322F8A lea ecx, [esp+0x48]
    W32(c.edi + 0x34u, c.eax);  // 00322F8E mov [edi+0x34], eax
    c.edx = R32(c.eax);  // 00322F91 mov edx, [eax]
    Push(c, c.ecx);  // 00322F93 push ecx
    c.ecx = c.eax;  // 00322F94 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00322F99);  // 00322F96 call [edx+0x3C]
    Push(c, 0x40u);  // 00322F99 push 0x40
    CallAt(c, 0x00042C10, 0x00322FA0);  // 00322F9B call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00322FA0 add esp, 0x04
    if (c.eax != 0) {  // 00322FA5 jz 0x00322FB5
        Push(c, 0x82D86Cu);  // 00322FA7 push 0x82D86C
        c.esi = c.eax;  // 00322FAC mov esi, eax
        CallAt(c, 0x00317050, 0x00322FB3);  // 00322FAE call 0x00317050
        goto loc_00322FB7;  // 00322FB3 jmp 0x00322FB7
    }
    c.eax = 0u;  // 00322FB5 xor eax, eax
loc_00322FB7:
    Push(c, 0x82DC78u);  // 00322FB7 push 0x82DC78
    Push(c, 0x0u);  // 00322FBC push 0x00
    Push(c, 0x7u);  // 00322FBE push 0x07
    c.ecx = c.esp + 0x1Cu;  // 00322FC0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00322FC4 push ecx
    c.ecx = c.esp + 0x48u;  // 00322FC5 lea ecx, [esp+0x48]
    W32(c.edi + 0x38u, c.eax);  // 00322FC9 mov [edi+0x38], eax
    c.edx = R32(c.eax);  // 00322FCC mov edx, [eax]
    Push(c, c.ecx);  // 00322FCE push ecx
    c.ecx = c.eax;  // 00322FCF mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00322FD4);  // 00322FD1 call [edx+0x3C]
    Push(c, 0x40u);  // 00322FD4 push 0x40
    CallAt(c, 0x00042C10, 0x00322FDB);  // 00322FD6 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00322FDB add esp, 0x04
    if (c.eax != 0) {  // 00322FE0 jz 0x00322FF0
        Push(c, 0x82D860u);  // 00322FE2 push 0x82D860
        c.esi = c.eax;  // 00322FE7 mov esi, eax
        CallAt(c, 0x00317050, 0x00322FEE);  // 00322FE9 call 0x00317050
        goto loc_00322FF2;  // 00322FEE jmp 0x00322FF2
    }
    c.eax = 0u;  // 00322FF0 xor eax, eax
loc_00322FF2:
    Push(c, 0x82DC78u);  // 00322FF2 push 0x82DC78
    Push(c, 0x0u);  // 00322FF7 push 0x00
    Push(c, 0x7u);  // 00322FF9 push 0x07
    c.ecx = c.esp + 0x1Cu;  // 00322FFB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00322FFF push ecx
    c.ecx = c.esp + 0x48u;  // 00323000 lea ecx, [esp+0x48]
    W32(c.edi + 0x3Cu, c.eax);  // 00323004 mov [edi+0x3C], eax
    c.edx = R32(c.eax);  // 00323007 mov edx, [eax]
    Push(c, c.ecx);  // 00323009 push ecx
    c.ecx = c.eax;  // 0032300A mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x0032300F);  // 0032300C call [edx+0x3C]
    c.xmm[0] = X86Xmm{};  // 0032300F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x830C1Cu));  // 00323012 movss xmm1, dword ptr [0x00830C1C]
    Push(c, 0x40u);  // 0032301A push 0x40
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0032301C movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00323022 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00323028 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0032302E movss [esp+0x78], xmm1
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00323034 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0032303A movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00323043 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 0032304C movss [esp+0x88], xmm1
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00323055 movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0032305E movss [esp+0x90], xmm1
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 00323067 movss [esp+0x94], xmm1
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00323070 movss [esp+0x98], xmm0
    CallAt(c, 0x00042C10, 0x0032307E);  // 00323079 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032307E add esp, 0x04
    if (c.eax != 0) {  // 00323083 jz 0x00323093
        Push(c, 0x82D854u);  // 00323085 push 0x82D854
        c.esi = c.eax;  // 0032308A mov esi, eax
        CallAt(c, 0x00317050, 0x00323091);  // 0032308C call 0x00317050
        goto loc_00323095;  // 00323091 jmp 0x00323095
    }
    c.eax = 0u;  // 00323093 xor eax, eax
loc_00323095:
    Push(c, 0x82DC58u);  // 00323095 push 0x82DC58
    Push(c, 0x0u);  // 0032309A push 0x00
    Push(c, 0x7u);  // 0032309C push 0x07
    c.ecx = c.esp + 0x1Cu;  // 0032309E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 003230A2 push ecx
    c.ecx = c.esp + 0x78u;  // 003230A3 lea ecx, [esp+0x78]
    W32(c.edi + 0x40u, c.eax);  // 003230A7 mov [edi+0x40], eax
    c.edx = R32(c.eax);  // 003230AA mov edx, [eax]
    Push(c, c.ecx);  // 003230AC push ecx
    c.ecx = c.eax;  // 003230AD mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x003230B2);  // 003230AF call [edx+0x3C]
    c.ecx = R32(c.edi + 0x34u);  // 003230B2 mov ecx, [edi+0x34]
    LoadSS(c, 0, R32(c.edi + 0x5Cu));  // 003230B5 movss xmm0, dword ptr [edi+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x48u);  // 003230BA subss xmm0, [edi+0x48]
    c.eax = R32(c.edi + 0x58u);  // 003230BF mov eax, [edi+0x58]
    c.edx = R32(c.ecx);  // 003230C2 mov edx, [ecx]
    Push(c, c.ecx);  // 003230C4 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 003230C5 movss [esp], xmm0
    Push(c, c.eax);  // 003230CA push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x003230D1);  // 003230CB call [edx+0x8C]
    c.ecx = R32(c.edi + 0x38u);  // 003230D1 mov ecx, [edi+0x38]
    LoadSS(c, 0, R32(c.edi + 0x5Cu));  // 003230D4 movss xmm0, dword ptr [edi+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x4Cu);  // 003230D9 subss xmm0, [edi+0x4C]
    c.eax = R32(c.edi + 0x58u);  // 003230DE mov eax, [edi+0x58]
    c.edx = R32(c.ecx);  // 003230E1 mov edx, [ecx]
    Push(c, c.ecx);  // 003230E3 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 003230E4 movss [esp], xmm0
    Push(c, c.eax);  // 003230E9 push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x003230F0);  // 003230EA call [edx+0x8C]
    c.ecx = R32(c.edi + 0x3Cu);  // 003230F0 mov ecx, [edi+0x3C]
    LoadSS(c, 0, R32(c.edi + 0x5Cu));  // 003230F3 movss xmm0, dword ptr [edi+0x5C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x50u));  // 003230F8 addss xmm0, [edi+0x50]
    c.eax = R32(c.edi + 0x58u);  // 003230FD mov eax, [edi+0x58]
    c.edx = R32(c.ecx);  // 00323100 mov edx, [ecx]
    Push(c, c.ecx);  // 00323102 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00323103 movss [esp], xmm0
    Push(c, c.eax);  // 00323108 push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x0032310F);  // 00323109 call [edx+0x8C]
    c.ecx = R32(c.edi + 0x34u);  // 0032310F mov ecx, [edi+0x34]
    c.edx = R32(c.ecx);  // 00323112 mov edx, [ecx]
    Push(c, 0x0u);  // 00323114 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x00323119);  // 00323116 call [edx+0x7C]
    c.ecx = R32(c.edi + 0x38u);  // 00323119 mov ecx, [edi+0x38]
    c.eax = R32(c.ecx);  // 0032311C mov eax, [ecx]
    Push(c, 0x0u);  // 0032311E push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x00323123);  // 00323120 call [eax+0x7C]
    c.ecx = R32(c.edi + 0x3Cu);  // 00323123 mov ecx, [edi+0x3C]
    c.edx = R32(c.ecx);  // 00323126 mov edx, [ecx]
    Push(c, 0x0u);  // 00323128 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0032312D);  // 0032312A call [edx+0x7C]
    c.ecx = R32(c.edi + 0x40u);  // 0032312D mov ecx, [edi+0x40]
    c.eax = R32(c.ecx);  // 00323130 mov eax, [ecx]
    Push(c, 0x0u);  // 00323132 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x00323137);  // 00323134 call [eax+0x7C]
    c.xmm[0] = X86Xmm{};  // 00323137 xorps xmm0, xmm0
    W32(c.edi + 0x44u, 0xFFFFFFFFu);  // 0032313A mov dword ptr [edi+0x44], 0xFFFFFFFF
    W32(c.edi + 0x54u, c.xmm[0].u[0]);  // 00323141 movss [edi+0x54], xmm0
    c.edi = Pop(c);  // 00323146 pop edi
    c.esi = Pop(c);  // 00323147 pop esi
    c.ebp = Pop(c);  // 00323148 pop ebp
    c.ebx = Pop(c);  // 00323149 pop ebx
    c.esp = c.esp + 0x88u;  // 0032314A add esp, 0x88
    return Ret(c, 0x4);  // 00323150 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0031A710) { decomp::FE_ShowSelected(ctx); }
DECOMP_FUNC(0031B880) { decomp::FE_BonusConceptClose(ctx); }
DECOMP_FUNC(0031B8B0) { decomp::FE_BonusConceptOpen(ctx); }
DECOMP_FUNC(0031BA90) { decomp::FE_BonusConceptUpdate(ctx); }
DECOMP_FUNC(0031C1B0) { decomp::FE_BonusVehicleClose(ctx); }
DECOMP_FUNC(0031C1E0) { decomp::FE_BonusVehicleOpen(ctx); }
DECOMP_FUNC(0031CFA0) { decomp::FE_BonusWeaponClose(ctx); }
DECOMP_FUNC(0031CFD0) { decomp::FE_BonusWeaponOpen(ctx); }
DECOMP_FUNC(0031D110) { decomp::FE_BonusWeaponUpdate(ctx); }
DECOMP_FUNC(00322D30) { decomp::FE_OptionsBuild(ctx); }
