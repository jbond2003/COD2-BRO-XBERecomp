// ui / fe_menus, agent 3 round 20: small functions (0x313DE0, 0x313E30, 0x31D760, 0x32D5E0, 0x32D600, 0x32D630).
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
inline double& ST_a3_r20(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// FE_CountListLines (00313DE0): (edi the list) the +0x2C and +0x28 children's counts (method 0xC4) added, plus one when
// the second is positive
void FE_CountListLines(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.edi + 0x2Cu);  // 00313DE0 mov ecx, [edi+0x2C]
    c.eax = R32(c.ecx);  // 00313DE3 mov eax, [ecx]
    Push(c, c.ebx);  // 00313DE5 push ebx
    Push(c, c.esi);  // 00313DE6 push esi
    CallAt(c, R32(c.eax + 0xC4u), 0x00313DED);  // 00313DE7 call [eax+0xC4]
    c.ecx = R32(c.edi + 0x28u);  // 00313DED mov ecx, [edi+0x28]
    c.edx = R32(c.ecx);  // 00313DF0 mov edx, [ecx]
    c.ebx = c.eax;  // 00313DF2 mov ebx, eax
    c.esi = 0u;  // 00313DF4 xor esi, esi
    CallAt(c, R32(c.edx + 0xC4u), 0x00313DFC);  // 00313DF6 call [edx+0xC4]
    if (int32_t(c.eax) > 0) {  // 00313DFE jle 0x00313E0E
        c.ecx = R32(c.edi + 0x28u);  // 00313E00 mov ecx, [edi+0x28]
        c.eax = R32(c.ecx);  // 00313E03 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0xC4u), 0x00313E0B);  // 00313E05 call [eax+0xC4]
        c.esi = c.eax;  // 00313E0B mov esi, eax
        c.esi = c.esi + 1u;  // 00313E0D inc esi
    }
    c.eax = c.esi + c.ebx * 1;  // 00313E0E lea eax, [esi+ebx*1]
    ua = c.eax; ub = 0xAu;
    c.esi = Pop(c);  // 00313E14 pop esi
    c.ebx = Pop(c);  // 00313E15 pop ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00313E16 jle 0x00313E1D
        c.eax = 0xAu;  // 00313E18 mov eax, 0x0A
    }
    c.ecx = R32(c.esp + 0x4u);  // 00313E1D mov ecx, [esp+0x04]
    c.eax = c.eax + c.ecx * 2 + 0x19u;  // 00313E21 lea eax, [eax+ecx*2+0x19]
    c.eax = c.eax + c.eax * 4;  // 00313E25 lea eax, [eax+eax*4]
    c.eax = c.eax << 1u;  // 00313E28 shl eax, 0x01
    return Ret(c, 0x4);  // 00313E2A ret 0x04
}

// UI_SetItemFlagBit3 (00313E30): (eax the item) bit 3 (0x08) of the +0x44 byte set
void UI_SetItemFlagBit3(X86Context& c) {
    W8(c.eax + 0x44u, uint8_t(uint32_t(R8(c.eax + 0x44u)) | 0x8u));  // 00313E30 or byte ptr [eax+0x44], 0x08
    return Ret(c);  // 00313E34 ret
}

// FE_BonusMenuUpdate (0031D760): (ecx the screen; ret 4) 0x314BA0, then the open image faded in by the time step
// (method 0x7C)
void FE_BonusMenuUpdate(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x4u);  // 0031D760 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 0031D764 push ebx
    Push(c, c.ebp);  // 0031D765 push ebp
    Push(c, c.esi);  // 0031D766 push esi
    Push(c, c.edi);  // 0031D767 push edi
    Push(c, c.eax);  // 0031D768 push eax
    c.esi = c.ecx;  // 0031D769 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0031D770);  // 0031D76B call 0x00314BA0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0031D770 mov al, byte ptr [esi+0x40]
    if ((c.eax & 0xFF) != 0) {  // 0031D775 jz 0x0031D7B0
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 0031D777 movss xmm0, dword ptr [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 0031D77D fld [0x0083EB10]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x3Cu));  // 0031D783 addss xmm0, [esi+0x3C]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0031D788 movss [esp+0x14], xmm0
        x87_push(c, double(F(c.esp + 0x14u)));  // 0031D78E fld [esp+0x14]
        W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 0031D792 movss [esi+0x3C], xmm0
        da = ST_a3_r20(c, 0); db = ST_a3_r20(c, 1); x87_pop(c);  // 0031D797 fcomip st0, st1
        { ST_a3_r20(c, 0) = ST_a3_r20(c, 0); x87_pop(c); }  // 0031D799 fstp st0
        if (!(da >= db)) goto loc_0031D7D1;  // 0031D79B jb 0x0031D7D1
        LoadSS(c, 0, R32(0x83EB20u));  // 0031D79D movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 0031D7A5 movss [esi+0x3C], xmm0
        W8(c.esi + 0x40u, uint8_t(0x0u));  // 0031D7AA mov byte ptr [esi+0x40], 0x00
        goto loc_0031D7D1;  // 0031D7AE jmp 0x0031D7D1
    }
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0031D7B0 movss xmm0, dword ptr [esi+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0031D7B5 subss xmm0, [esp+0x14]
    c.xmm[1] = X86Xmm{};  // 0031D7BB xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 0031D7C1 movss [esi+0x3C], xmm0
    if (!(fa >= fb)) goto loc_0031D7D1;  // 0031D7C6 jb 0x0031D7D1
    W32(c.esi + 0x3Cu, c.xmm[1].u[0]);  // 0031D7C8 movss [esi+0x3C], xmm1
    W8(c.esi + 0x40u, uint8_t(0x1u));  // 0031D7CD mov byte ptr [esi+0x40], 0x01
loc_0031D7D1:
    c.ebx = c.esi + 0x44u;  // 0031D7D1 lea ebx, [esi+0x44]
    c.edi = c.ebx;  // 0031D7D4 mov edi, ebx
    c.ebp = 0x7u;  // 0031D7D6 mov ebp, 0x07
    goto loc_0031D7E0;  // 0031D7DB jmp 0x0031D7E0
loc_0031D7E0:
    c.ecx = R32(c.edi);  // 0031D7E0 mov ecx, [edi]
    c.eax = R32(c.esi + 0x3Cu);  // 0031D7E2 mov eax, [esi+0x3C]
    c.edx = R32(c.ecx);  // 0031D7E5 mov edx, [ecx]
    Push(c, c.eax);  // 0031D7E7 push eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0031D7EB);  // 0031D7E8 call [edx+0x7C]
    c.edi = c.edi + 0x4u;  // 0031D7EB add edi, 0x04
    c.ebp = c.ebp - 1u;  // 0031D7EE dec ebp
    if (c.ebp != 0) goto loc_0031D7E0;  // 0031D7EF jnz 0x0031D7E0
    c.edi = 0u;  // 0031D7F1 xor edi, edi
loc_0031D7F3:
    SetLow8(c.eax, uint32_t(R8(c.esi + c.edi * 1 + 0x60u)));  // 0031D7F3 mov al, byte ptr [esi+edi*1+0x60]
    if ((c.eax & 0xFF) == 0) {  // 0031D7F9 jnz 0x0031D804
        c.ecx = R32(c.ebx);  // 0031D7FB mov ecx, [ebx]
        c.edx = R32(c.ecx);  // 0031D7FD mov edx, [ecx]
        Push(c, 0x0u);  // 0031D7FF push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x0031D804);  // 0031D801 call [edx+0x7C]
    }
    c.edi = c.edi + 1u;  // 0031D804 inc edi
    c.ebx = c.ebx + 0x4u;  // 0031D805 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(0x7u)) goto loc_0031D7F3;  // 0031D80B jl 0x0031D7F3
    c.edi = Pop(c);  // 0031D80D pop edi
    c.esi = Pop(c);  // 0031D80E pop esi
    c.ebp = Pop(c);  // 0031D80F pop ebp
    c.ebx = Pop(c);  // 0031D810 pop ebx
    return Ret(c, 0x4);  // 0031D811 ret 0x04
}

// FE_ProfileBack0 (0032D5E0): 0x31F6E0 on the 0x95F900 profile and the menu manager sent 0; returns 0
void FE_ProfileBack0(X86Context& c) {
    c.eax = R32(0x95F900u);  // 0032D5E0 mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x0032D5EA);  // 0032D5E5 call 0x0031F6E0
    c.ecx = R32(0x95F8F8u);  // 0032D5EA mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0032D5F0 mov eax, [ecx]
    Push(c, 0x0u);  // 0032D5F2 push 0x00
    CallAt(c, R32(c.eax + 0xCu), 0x0032D5F7);  // 0032D5F4 call [eax+0x0C]
    SetLow8(c.eax, 0u);  // 0032D5F7 xor al, al
    return Ret(c);  // 0032D5F9 ret
}

// FE_ProfileNoSave (0032D600): the 0x95F480 save's +0x11E4 cleared, 0x31F6E0 and the menu manager sent 0; returns 1
void FE_ProfileNoSave(X86Context& c) {
    c.eax = R32(0x95F480u);  // 0032D600 mov eax, [0x0095F480]
    W8(c.eax + 0x11E4u, uint8_t(0x0u));  // 0032D605 mov byte ptr [eax+0x11E4], 0x00
    c.eax = R32(0x95F900u);  // 0032D60C mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x0032D616);  // 0032D611 call 0x0031F6E0
    c.ecx = R32(0x95F8F8u);  // 0032D616 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx);  // 0032D61C mov edx, [ecx]
    Push(c, 0x0u);  // 0032D61E push 0x00
    CallAt(c, R32(c.edx + 0xCu), 0x0032D623);  // 0032D620 call [edx+0x0C]
    SetLow8(c.eax, 0x1u);  // 0032D623 mov al, 0x01
    return Ret(c);  // 0032D625 ret
}

// FE_ProfileSave (0032D630): the 0x95F480 save's +0x11E4 set, 0x31F6E0 and the menu manager sent 0; returns 1
void FE_ProfileSave(X86Context& c) {
    c.eax = R32(0x95F480u);  // 0032D630 mov eax, [0x0095F480]
    W8(c.eax + 0x11E4u, uint8_t(0x1u));  // 0032D635 mov byte ptr [eax+0x11E4], 0x01
    c.eax = R32(0x95F900u);  // 0032D63C mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x0032D646);  // 0032D641 call 0x0031F6E0
    c.ecx = R32(0x95F8F8u);  // 0032D646 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx);  // 0032D64C mov edx, [ecx]
    Push(c, 0x0u);  // 0032D64E push 0x00
    CallAt(c, R32(c.edx + 0xCu), 0x0032D653);  // 0032D650 call [edx+0x0C]
    SetLow8(c.eax, 0x1u);  // 0032D653 mov al, 0x01
    return Ret(c);  // 0032D655 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00313DE0) { decomp::FE_CountListLines(ctx); }
DECOMP_FUNC(00313E30) { decomp::UI_SetItemFlagBit3(ctx); }
DECOMP_FUNC(0031D760) { decomp::FE_BonusMenuUpdate(ctx); }
DECOMP_FUNC(0032D5E0) { decomp::FE_ProfileBack0(ctx); }
DECOMP_FUNC(0032D600) { decomp::FE_ProfileNoSave(ctx); }
DECOMP_FUNC(0032D630) { decomp::FE_ProfileSave(ctx); }
