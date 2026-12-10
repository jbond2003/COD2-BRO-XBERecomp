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
#include <cmath>

#include "decomp/regs.h"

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

}  // namespace

// FE_BonusChapterImageIndex (0030BE60): maps a chapter number to its bonus image index (FE_BonusCELoadImage)
void FE_BonusChapterImageIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.ecx, uint32_t(R16(c.edx + 0x22u)));  // 0030BE60 mov cx, word ptr [edx+0x22]
    ua = (c.ecx & 0xFFFF); ub = 0x3u;
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0030BE68 movsx eax, cx
    c.eax = R32(c.edx + c.eax * 4 + 0x130u);  // 0030BE6B mov eax, [edx+eax*4+0x130]
    if (ua == ub) goto loc_0030BF86;  // 0030BE72 jz 0x0030BF86
    if ((c.ecx & 0xFFFF) == 0x4u) goto loc_0030BF86;  // 0030BE7C jz 0x0030BF86
    if ((c.ecx & 0xFFFF) == 0x5u) goto loc_0030BF86;  // 0030BE86 jz 0x0030BF86
    if ((c.ecx & 0xFFFF) != 0) goto loc_0030BEE7;  // 0030BE8F jnz 0x0030BEE7
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_0030BEA1;  // 0030BE94 jl 0x0030BEA1
    if (int32_t(c.eax) > int32_t(0x3u)) goto loc_0030BEA1;  // 0030BE99 jnle 0x0030BEA1
loc_0030BE9B:
    c.eax = 0x1u;  // 0030BE9B mov eax, 0x01
    return Ret(c);  // 0030BEA0 ret
loc_0030BEA1:
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_0030BEB1;  // 0030BEA4 jl 0x0030BEB1
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_0030BEB1;  // 0030BEA9 jnle 0x0030BEB1
loc_0030BEAB:
    c.eax = 0x2u;  // 0030BEAB mov eax, 0x02
    return Ret(c);  // 0030BEB0 ret
loc_0030BEB1:
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_0030BEC1;  // 0030BEB4 jl 0x0030BEC1
    if (int32_t(c.eax) > int32_t(0x12u)) goto loc_0030BEC1;  // 0030BEB9 jnle 0x0030BEC1
loc_0030BEBB:
    c.eax = 0x3u;  // 0030BEBB mov eax, 0x03
    return Ret(c);  // 0030BEC0 ret
loc_0030BEC1:
    if (int32_t(c.eax) < int32_t(0x13u)) goto loc_0030BED1;  // 0030BEC4 jl 0x0030BED1
    if (int32_t(c.eax) > int32_t(0x1Au)) goto loc_0030BED1;  // 0030BEC9 jnle 0x0030BED1
loc_0030BECB:
    c.eax = 0x4u;  // 0030BECB mov eax, 0x04
    return Ret(c);  // 0030BED0 ret
loc_0030BED1:
    if (int32_t(c.eax) < int32_t(0x1Bu)) goto loc_0030BEE1;  // 0030BED4 jl 0x0030BEE1
    if (int32_t(c.eax) > int32_t(0x21u)) goto loc_0030BEE1;  // 0030BED9 jnle 0x0030BEE1
loc_0030BEDB:
    c.eax = 0x5u;  // 0030BEDB mov eax, 0x05
    return Ret(c);  // 0030BEE0 ret
loc_0030BEE1:
    c.eax = 0x6u;  // 0030BEE1 mov eax, 0x06
    return Ret(c);  // 0030BEE6 ret
loc_0030BEE7:
    if ((c.ecx & 0xFFFF) == 0x1u) {  // 0030BEEB jnz 0x0030BF37
        if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BEF0 jl 0x0030BEF7
            if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0030BE9B;  // 0030BEF5 jle 0x0030BE9B
        }
        if (int32_t(c.eax) >= int32_t(0x3u)) {  // 0030BEFA jl 0x0030BF01
            if (int32_t(c.eax) <= int32_t(0x4u)) goto loc_0030BEAB;  // 0030BEFF jle 0x0030BEAB
        }
        if (int32_t(c.eax) >= int32_t(0x5u)) {  // 0030BF04 jl 0x0030BF0B
            if (int32_t(c.eax) <= int32_t(0x7u)) goto loc_0030BEBB;  // 0030BF09 jle 0x0030BEBB
        }
        if (int32_t(c.eax) >= int32_t(0x8u)) {  // 0030BF0E jl 0x0030BF15
            if (int32_t(c.eax) <= int32_t(0x9u)) goto loc_0030BECB;  // 0030BF13 jle 0x0030BECB
        }
        if (int32_t(c.eax) >= int32_t(0xAu)) {  // 0030BF18 jl 0x0030BF1F
            if (int32_t(c.eax) <= int32_t(0xBu)) goto loc_0030BEDB;  // 0030BF1D jle 0x0030BEDB
        }
        if (int32_t(c.eax) >= int32_t(0xCu)) {  // 0030BF22 jl 0x0030BF29
            if (int32_t(c.eax) <= int32_t(0xDu)) goto loc_0030BEE1;  // 0030BF27 jle 0x0030BEE1
        }
        c.ecx = 0u;  // 0030BF29 xor ecx, ecx
        SetLow8(c.ecx, (c.eax != 0xEu) ? 1u : 0u);  // 0030BF2E setnz cl
        c.ecx = c.ecx + 0x7u;  // 0030BF31 add ecx, 0x07
        c.eax = c.ecx;  // 0030BF34 mov eax, ecx
        return Ret(c);  // 0030BF36 ret
    }
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BF3A jl 0x0030BF45
        if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0030BE9B;  // 0030BF3F jle 0x0030BE9B
    }
    if (c.eax == 0x3u) goto loc_0030BEAB;  // 0030BF48 jz 0x0030BEAB
    if (c.eax == 0x4u) goto loc_0030BEBB;  // 0030BF51 jz 0x0030BEBB
    if (int32_t(c.eax) >= int32_t(0x5u)) {  // 0030BF5A jl 0x0030BF65
        if (int32_t(c.eax) <= int32_t(0x8u)) goto loc_0030BECB;  // 0030BF5F jle 0x0030BECB
    }
    if (int32_t(c.eax) >= int32_t(0x9u)) {  // 0030BF68 jl 0x0030BF73
        if (int32_t(c.eax) <= int32_t(0xBu)) goto loc_0030BEDB;  // 0030BF6D jle 0x0030BEDB
    }
    if (int32_t(c.eax) >= int32_t(0xCu)) {  // 0030BF76 jl 0x0030BF81
        if (int32_t(c.eax) <= int32_t(0xDu)) goto loc_0030BEE1;  // 0030BF7B jle 0x0030BEE1
    }
    c.eax = 0x7u;  // 0030BF81 mov eax, 0x07
loc_0030BF86:
    return Ret(c);  // 0030BF86 ret
}

// Profile_StoreMissionStats (0030C1A0): sums the four mission counters, keeps the remainder of fifty, copies the 0xE9-dword stats block into the current profile record
void Profile_StoreMissionStats(X86Context& c) {
    c.edx = R32(0x8DCE64u);  // 0030C1A0 mov edx, [0x008DCE64]
    c.eax = R32(0x8DCE60u);  // 0030C1A6 mov eax, [0x008DCE60]
    Push(c, c.esi);  // 0030C1AB push esi
    c.esi = R32(0x8DCE5Cu);  // 0030C1AC mov esi, [0x008DCE5C]
    c.eax = c.eax + c.edx;  // 0030C1B2 add eax, edx
    c.edx = R32(0x8DCE58u);  // 0030C1B4 mov edx, [0x008DCE58]
    c.eax = c.eax + c.esi;  // 0030C1BA add eax, esi
    c.eax = c.eax + c.edx;  // 0030C1BC add eax, edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0030C1BE cdq
    c.esi = 0x32u;  // 0030C1BF mov esi, 0x32
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x30C1C4, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x30C1C4, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x30C1C4, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0030C1C4 idiv esi
    W8(0x8DCF10u, uint8_t(0x1u));  // 0030C1C6 mov byte ptr [0x008DCF10], 0x01
    Push(c, c.edi);  // 0030C1CD push edi
    c.esi = 0x8DCE30u;  // 0030C1CE mov esi, 0x8DCE30
    W32(0x8DCF14u, c.edx);  // 0030C1D3 mov [0x008DCF14], edx
    c.eax = R32(c.ecx + 0x11ECu);  // 0030C1D9 mov eax, [ecx+0x11EC]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x3CCu));  // 0030C1DF imul eax, eax, 0x3CC
    c.edi = c.eax + c.ecx * 1 + 0x2A8u;  // 0030C1E5 lea edi, [eax+ecx*1+0x2A8]
    c.ecx = 0xE9u;  // 0030C1EC mov ecx, 0xE9
    x86_rep_movs(c, kernel::g_base, 4);  // 0030C1F1 rep movsd
    c.edi = Pop(c);  // 0030C1F3 pop edi
    c.esi = Pop(c);  // 0030C1F4 pop esi
    return Ret(c);  // 0030C1F5 ret
}

// ChapterMenu_AdvanceCheatStepB (0030C690): while +0x1B0 is set, steps the +0x1B4 sequence on from 2 or 3
void ChapterMenu_AdvanceCheatStepB(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1B0u)));  // 0030C690 mov al, byte ptr [ecx+0x1B0]
    if ((c.eax & 0xFF) == 0) goto loc_0030C6B1;  // 0030C698 jz 0x0030C6B1
    c.eax = R32(c.ecx + 0x1B4u);  // 0030C69A mov eax, [ecx+0x1B4]
    if (c.eax != 0x2u) {  // 0030C6A3 jz 0x0030C6AA
        if (c.eax != 0x3u) goto loc_0030C6B1;  // 0030C6A8 jnz 0x0030C6B1
    }
    c.eax = c.eax + 1u;  // 0030C6AA inc eax
    W32(c.ecx + 0x1B4u, c.eax);  // 0030C6AB mov [ecx+0x1B4], eax
loc_0030C6B1:
    return Ret(c, 0x4);  // 0030C6B1 ret 0x04
}

// ChapterMenu_AdvanceCheatStepA (0030C6C0): while +0x1B0 is set, steps the +0x1B4 sequence on from 0 or 1
void ChapterMenu_AdvanceCheatStepA(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1B0u)));  // 0030C6C0 mov al, byte ptr [ecx+0x1B0]
    if ((c.eax & 0xFF) == 0) goto loc_0030C6E0;  // 0030C6C8 jz 0x0030C6E0
    c.eax = R32(c.ecx + 0x1B4u);  // 0030C6CA mov eax, [ecx+0x1B4]
    if (c.eax != 0) {  // 0030C6D2 jz 0x0030C6D9
        if (c.eax != 0x1u) goto loc_0030C6E0;  // 0030C6D7 jnz 0x0030C6E0
    }
    c.eax = c.eax + 1u;  // 0030C6D9 inc eax
    W32(c.ecx + 0x1B4u, c.eax);  // 0030C6DA mov [ecx+0x1B4], eax
loc_0030C6E0:
    return Ret(c, 0x4);  // 0030C6E0 ret 0x04
}

// AutosaveDlg_ReturnFalse_30CEE0 (0030CEE0): dialog button callback that returns false
void AutosaveDlg_ReturnFalse_30CEE0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0030CEE0 xor al, al
    return Ret(c);  // 0030CEE2 ret
}

// AutosaveMenu_ResetSlotsAndRefresh (0030CF70): marks the four save slots dirty and refreshes the autosave slot texts
void AutosaveMenu_ResetSlotsAndRefresh(X86Context& c) {
    Push(c, c.esi);  // 0030CF70 push esi
    c.esi = c.eax;  // 0030CF71 mov esi, eax
    c.eax = c.esi + 0x5Cu;  // 0030CF73 lea eax, [esi+0x5C]
    c.ecx = 0x4u;  // 0030CF76 mov ecx, 0x04
    goto loc_0030CF80;  // 0030CF7B jmp 0x0030CF80
loc_0030CF80:
    W8(c.eax, uint8_t(0x1u));  // 0030CF80 mov byte ptr [eax], 0x01
    c.eax = c.eax + 0xCu;  // 0030CF83 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 0030CF86 dec ecx
    if (c.ecx != 0) goto loc_0030CF80;  // 0030CF87 jnz 0x0030CF80
    CallAt(c, 0x0030CCB0, 0x0030CF8E);  // 0030CF89 call 0x0030CCB0
    c.esi = Pop(c);  // 0030CF8E pop esi
    return Ret(c);  // 0030CF8F ret
}

// MissionDlg_ReturnTrue_30CF90 (0030CF90): dialog button callback that returns true
void MissionDlg_ReturnTrue_30CF90(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030CF90 mov al, 0x01
    return Ret(c);  // 0030CF92 ret
}

// StorageDlg_ReturnTrue_30D040 (0030D040): dialog button callback that returns true
void StorageDlg_ReturnTrue_30D040(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030D040 mov al, 0x01
    return Ret(c);  // 0030D042 ret
}

// ProfileDlg_ReturnTrue_30D130 (0030D130): dialog button callback that returns true
void ProfileDlg_ReturnTrue_30D130(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030D130 mov al, 0x01
    return Ret(c);  // 0030D132 ret
}

// ProfileDlg_ReturnFalse_30D2E0 (0030D2E0): dialog button callback that returns false
void ProfileDlg_ReturnFalse_30D2E0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0030D2E0 xor al, al
    return Ret(c);  // 0030D2E2 ret
}

// OptionsDlg_ReturnTrue_30E6A0 (0030E6A0): dialog button callback that returns true
void OptionsDlg_ReturnTrue_30E6A0(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030E6A0 mov al, 0x01
    return Ret(c);  // 0030E6A2 ret
}

// UIScreenMgr_PushScreen (0030EF00): appends a screen to the manager's array and bumps its count
void UIScreenMgr_PushScreen(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 0030EF00 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x4u);  // 0030EF03 mov edx, [ecx+0x04]
    Push(c, c.esi);  // 0030EF06 push esi
    c.esi = R32(c.esp + 0x8u);  // 0030EF07 mov esi, [esp+0x08]
    W32(c.edx + c.eax * 4, c.esi);  // 0030EF0B mov [edx+eax*4], esi
    W32(c.ecx + 0x14u, R32(c.ecx + 0x14u) + 1u);  // 0030EF0E inc [ecx+0x14]
    c.esi = Pop(c);  // 0030EF11 pop esi
    return Ret(c, 0x4);  // 0030EF12 ret 0x04
}

// UIMenu_EmptyHook_30F000 (0030F000): empty menu virtual
void UIMenu_EmptyHook_30F000(X86Context& c) {
    return Ret(c);  // 0030F000 ret
}

// UIMenu_EmptyHook_30F010 (0030F010): empty menu virtual
void UIMenu_EmptyHook_30F010(X86Context& c) {
    return Ret(c);  // 0030F010 ret
}

// UIProgress_GetFraction (0030F620): returns the progress bar's filled fraction on st0
void UIProgress_GetFraction(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 0030F620 push ecx
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x94u)));  // 0030F621 mov al, byte ptr [ecx+0x94]
    ua = (c.eax & 0xFF);
    c.xmm[1] = X86Xmm{};  // 0030F629 xorps xmm1, xmm1
    W32(c.esp, c.xmm[1].u[0]);  // 0030F62C movss [esp], xmm1
    if (ua == 0) goto loc_0030F6A3;  // 0030F631 jz 0x0030F6A3
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x95u)));  // 0030F633 mov al, byte ptr [ecx+0x95]
    ua = (c.eax & 0xFF);
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x78u)));  // 0030F63B cvtsi2ss xmm0, [ecx+0x78]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x6Cu);  // 0030F640 mulss xmm0, [ecx+0x6C]
    if (ua == 0) {  // 0030F645 jnz 0x0030F653
        c.xmm[2].f[0] = float(int32_t(R32(c.ecx + 0x84u)));  // 0030F647 cvtsi2ss xmm2, [ecx+0x84]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0030F64F subss xmm0, xmm2
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0030F656 jbe 0x0030F687
        LoadSS(c, 2, R32(c.ecx + 0x90u));  // 0030F658 movss xmm2, dword ptr [ecx+0x90]
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 0030F660 divss xmm2, xmm0
        c.xmm[0] = c.xmm[1];  // 0030F664 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0030F667 subss xmm0, xmm2
        LoadSS(c, 2, R32(0x83EB20u));  // 0030F66B movss xmm2, dword ptr [0x0083EB20]
        fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
        W32(c.esp, c.xmm[0].u[0]);  // 0030F676 movss [esp], xmm0
        if (!(fa > fb)) goto loc_0030F699;  // 0030F67B jbe 0x0030F699
        W32(c.esp, c.xmm[2].u[0]);  // 0030F67D movss [esp], xmm2
        x87_push(c, double(F(c.esp)));  // 0030F682 fld [esp]
        c.ecx = Pop(c);  // 0030F685 pop ecx
        return Ret(c);  // 0030F686 ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0030F687 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp, c.xmm[0].u[0]);  // 0030F68F movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 0030F694 fld [esp]
    c.ecx = Pop(c);  // 0030F697 pop ecx
    return Ret(c);  // 0030F698 ret
loc_0030F699:
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0030F6A3;  // 0030F69C jbe 0x0030F6A3
    W32(c.esp, c.xmm[1].u[0]);  // 0030F69E movss [esp], xmm1
loc_0030F6A3:
    x87_push(c, double(F(c.esp)));  // 0030F6A3 fld [esp]
    c.ecx = Pop(c);  // 0030F6A6 pop ecx
    return Ret(c);  // 0030F6A7 ret
}

// UIText_SetAllLineColors (0030F830): stores a color and copies it into every text line
void UIText_SetAllLineColors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0030F830 mov eax, [esp+0x04]
    c.edx = R32(c.ecx + 0x78u);  // 0030F834 mov edx, [ecx+0x78]
    W32(c.ecx + 0x18u, c.eax);  // 0030F837 mov [ecx+0x18], eax
    c.eax = 0u;  // 0030F83A xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_0030F85D;  // 0030F83E jle 0x0030F85D
    Push(c, c.esi);  // 0030F840 push esi
    c.edx = 0u;  // 0030F841 xor edx, edx
    Push(c, c.edi);  // 0030F843 push edi
loc_0030F844:
    c.esi = R32(c.ecx + 0x80u);  // 0030F844 mov esi, [ecx+0x80]
    c.edi = R32(c.ecx + 0x18u);  // 0030F84A mov edi, [ecx+0x18]
    W32(c.edx + c.esi * 1, c.edi);  // 0030F84D mov [edx+esi*1], edi
    c.esi = R32(c.ecx + 0x78u);  // 0030F850 mov esi, [ecx+0x78]
    c.eax = c.eax + 1u;  // 0030F853 inc eax
    c.edx = c.edx + 0x20u;  // 0030F854 add edx, 0x20
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_0030F844;  // 0030F859 jl 0x0030F844
    c.edi = Pop(c);  // 0030F85B pop edi
    c.esi = Pop(c);  // 0030F85C pop esi
loc_0030F85D:
    return Ret(c, 0x4);  // 0030F85D ret 0x04
}

// UIText_SetLineColor (0030F860): stores a color into one text line
void UIText_SetLineColor(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0030F860 mov eax, [esp+0x04]
    c.ecx = R32(c.ecx + 0x80u);  // 0030F864 mov ecx, [ecx+0x80]
    c.edx = R32(c.esp + 0x8u);  // 0030F86A mov edx, [esp+0x08]
    c.eax = c.eax << 5u;  // 0030F86E shl eax, 0x05
    W32(c.eax + c.ecx * 1, c.edx);  // 0030F871 mov [eax+ecx*1], edx
    return Ret(c, 0x8);  // 0030F874 ret 0x08
}

// UIElement_ClearTweenFlags (0030FB50): clears flags 0x01 and 0x08 of the element's +0x5C byte
void UIElement_ClearTweenFlags(X86Context& c) {
    W8(c.ecx + 0x5Cu, uint8_t(uint32_t(R8(c.ecx + 0x5Cu)) & 0xF6u));  // 0030FB50 and byte ptr [ecx+0x5C], 0xF6
    return Ret(c);  // 0030FB54 ret
}

// UIElement_CopyRect (0030FC50): copies the rect fields +4..+0xC and the +0x10 byte from another element
void UIElement_CopyRect(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0030FC50 mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x4u);  // 0030FC54 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0030FC57 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0030FC5A mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0030FC5D mov [ecx+0x08], edx
    c.edx = R32(c.eax + 0xCu);  // 0030FC60 mov edx, [eax+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 0030FC63 mov [ecx+0x0C], edx
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x10u)));  // 0030FC66 mov al, byte ptr [eax+0x10]
    W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 0030FC69 mov byte ptr [ecx+0x10], al
    return Ret(c, 0x4);  // 0030FC6C ret 0x04
}

// UI_SetFullscreenQuadRect (0030FDC0): sets the shared fullscreen quad's rectangle
void UI_SetFullscreenQuadRect(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 0030FDC0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0030FDC4 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0030FDC8 mov edx, [esp+0x08]
    Push(c, c.eax);  // 0030FDCC push eax
    c.eax = R32(c.esp + 0x8u);  // 0030FDCD mov eax, [esp+0x08]
    Push(c, c.ecx);  // 0030FDD1 push ecx
    c.ecx = R32(0x95F458u);  // 0030FDD2 mov ecx, [0x0095F458]
    Push(c, c.edx);  // 0030FDD8 push edx
    Push(c, c.eax);  // 0030FDD9 push eax
    Push(c, c.ecx);  // 0030FDDA push ecx
    CallAt(c, 0x0005DED0, 0x0030FDE0);  // 0030FDDB call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 0030FDE0 add esp, 0x14
    return Ret(c);  // 0030FDE3 ret
}

// HudManager_EmptyHook (00311AD0): empty HudManager virtual
void HudManager_EmptyHook(X86Context& c) {
    return Ret(c);  // 00311AD0 ret
}

// ProfileDlg_ConfirmReboot (00312580): records whether the dialog state is 4 and runs the "reboot" command
void ProfileDlg_ConfirmReboot(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 00312580 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00312585 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00312588 mov edx, [ecx+0x1C]
    SetLow8(c.eax, (R32(c.edx + 0x48u) == 0x4u) ? 1u : 0u);  // 0031258F setz al
    W8(0x95EE08u, uint8_t((c.eax & 0xFF)));  // 00312592 mov byte ptr [0x0095EE08], al
    c.eax = 0x82C894u;  // 00312597 mov eax, 0x82C894
    CallAt(c, 0x002B1EB0, 0x003125A1);  // 0031259C call 0x002B1EB0
    SetLow8(c.eax, 0x1u);  // 003125A1 mov al, 0x01
    return Ret(c);  // 003125A3 ret
}

// AutosaveDlg_ConfirmReboot (003125D0): records whether the dialog state is 4 and runs the "reboot" command
void AutosaveDlg_ConfirmReboot(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 003125D0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003125D5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 003125D8 mov edx, [ecx+0x1C]
    SetLow8(c.eax, (R32(c.edx + 0x48u) == 0x4u) ? 1u : 0u);  // 003125DF setz al
    W8(0x95EE08u, uint8_t((c.eax & 0xFF)));  // 003125E2 mov byte ptr [0x0095EE08], al
    c.eax = 0x82C894u;  // 003125E7 mov eax, 0x82C894
    CallAt(c, 0x002B1EB0, 0x003125F1);  // 003125EC call 0x002B1EB0
    SetLow8(c.eax, 0x1u);  // 003125F1 mov al, 0x01
    return Ret(c);  // 003125F3 ret
}

// SaveMenu_OnDialogButton (00312620): sets the save or profile menu's yes/no result flags from a dialog button
void SaveMenu_OnDialogButton(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F8F8u);  // 00312620 mov eax, [0x0095F8F8]
    c.edx = 0u;  // 00312625 xor edx, edx
    if (c.eax != c.edx) {  // 00312629 jz 0x0031265D
        if (R32(c.eax + 0xCu) != 0xFu) goto loc_0031268C;  // 0031262F jnz 0x0031268C
        c.ecx = R32(c.esp + 0x4u);  // 00312631 mov ecx, [esp+0x04]
        ua = c.ecx; ub = c.edx;
        c.ecx = c.ecx - c.edx;  // 00312635 sub ecx, edx
        c.eax = R32(c.eax + 0x4u);  // 00312637 mov eax, [eax+0x04]
        c.eax = R32(c.eax + 0x3Cu);  // 0031263A mov eax, [eax+0x3C]
        if (ua != ub) {  // 0031263D jz 0x00312650
            c.ecx = c.ecx - 1u;  // 0031263F dec ecx
            if (c.ecx != 0) goto loc_0031268C;  // 00312640 jnz 0x0031268C
            SetLow8(c.ecx, 0x1u);  // 00312642 mov cl, 0x01
            W8(c.eax + 0x95u, uint8_t((c.ecx & 0xFF)));  // 00312644 mov byte ptr [eax+0x95], cl
            W8(c.eax + 0x61u, uint8_t((c.ecx & 0xFF)));  // 0031264A mov byte ptr [eax+0x61], cl
            return Ret(c, 0x8);  // 0031264D ret 0x08
        }
        W8(c.eax + 0x96u, uint8_t(0x1u));  // 00312650 mov byte ptr [eax+0x96], 0x01
        W8(c.eax + 0x61u, uint8_t((c.edx & 0xFF)));  // 00312657 mov byte ptr [eax+0x61], dl
        return Ret(c, 0x8);  // 0031265A ret 0x08
    }
    c.ecx = R32(0x95F8FCu);  // 0031265D mov ecx, [0x0095F8FC]
    c.eax = R32(c.ecx + 0x4u);  // 00312663 mov eax, [ecx+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 00312666 mov ecx, [esp+0x04]
    ua = c.ecx; ub = c.edx;
    c.ecx = c.ecx - c.edx;  // 0031266A sub ecx, edx
    c.eax = R32(c.eax + 0x1Cu);  // 0031266C mov eax, [eax+0x1C]
    if (ua != ub) {  // 0031266F jz 0x00312682
        c.ecx = c.ecx - 1u;  // 00312671 dec ecx
        if (c.ecx != 0) goto loc_0031268C;  // 00312672 jnz 0x0031268C
        SetLow8(c.ecx, 0x1u);  // 00312674 mov cl, 0x01
        W8(c.eax + 0x84u, uint8_t((c.ecx & 0xFF)));  // 00312676 mov byte ptr [eax+0x84], cl
        W8(c.eax + 0x52u, uint8_t((c.ecx & 0xFF)));  // 0031267C mov byte ptr [eax+0x52], cl
        return Ret(c, 0x8);  // 0031267F ret 0x08
    }
    W8(c.eax + 0x85u, uint8_t(0x1u));  // 00312682 mov byte ptr [eax+0x85], 0x01
    W8(c.eax + 0x52u, uint8_t((c.edx & 0xFF)));  // 00312689 mov byte ptr [eax+0x52], dl
loc_0031268C:
    return Ret(c, 0x8);  // 0031268C ret 0x08
}

// ProfileMenu_ResetSlotsAndRefresh (00312850): marks the four profile slots dirty and refreshes the save slot texts
void ProfileMenu_ResetSlotsAndRefresh(X86Context& c) {
    Push(c, c.esi);  // 00312850 push esi
    c.esi = c.eax;  // 00312851 mov esi, eax
    c.eax = c.esi + 0x6Cu;  // 00312853 lea eax, [esi+0x6C]
    c.ecx = 0x4u;  // 00312856 mov ecx, 0x04
    goto loc_00312860;  // 0031285B jmp 0x00312860
loc_00312860:
    W8(c.eax, uint8_t(0x1u));  // 00312860 mov byte ptr [eax], 0x01
    c.eax = c.eax + 0xCu;  // 00312863 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 00312866 dec ecx
    if (c.ecx != 0) goto loc_00312860;  // 00312867 jnz 0x00312860
    CallAt(c, 0x00312690, 0x0031286E);  // 00312869 call 0x00312690
    c.esi = Pop(c);  // 0031286E pop esi
    return Ret(c);  // 0031286F ret
}

// BonusConcepts_UpdateUnlockCount (003129E0): recounts the unlocked bonus concepts
void BonusConcepts_UpdateUnlockCount(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0x1u;
    Push(c, c.ebp);  // 003129E3 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 003129E4 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 003129E8 push esi
    if (ua != ub) goto loc_00312A4F;  // 003129E9 jnz 0x00312A4F
    Push(c, c.ebx);  // 003129EB push ebx
    Push(c, c.edi);  // 003129EC push edi
    c.ebx = 0x8DCE4Cu;  // 003129ED mov ebx, 0x8DCE4C
    c.edi = 0u;  // 003129F2 xor edi, edi
    c.eax = c.ebp + 0x8Cu;  // 003129F4 lea eax, [ebp+0x8C]
    c.esi = 0x95F9B0u;  // 003129FA mov esi, 0x95F9B0
    c.ebx = c.ebx - c.ebp;  // 003129FF sub ebx, ebp
loc_00312A01:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x22u)))));  // 00312A01 movsx ecx, word ptr [ebp+0x22]
    if (c.edi != c.ecx) goto loc_00312A2F;  // 00312A07 jnz 0x00312A2F
    SetLow8(c.ecx, uint32_t(R8(0x8DCE54u)));  // 00312A09 mov cl, byte ptr [0x008DCE54]
    if ((c.ecx & 0xFF) != 0) goto loc_00312A24;  // 00312A11 jnz 0x00312A24
    c.ecx = R32(0x8DCE44u);  // 00312A13 mov ecx, [0x008DCE44]
    c.edx = c.edi + 0x1u;  // 00312A19 lea edx, [edi+0x01]
    if (int32_t(c.ecx) > int32_t(c.edx)) goto loc_00312A24;  // 00312A1E jnle 0x00312A24
    c.edx = 0u;  // 00312A20 xor edx, edx
    goto loc_00312A26;  // 00312A22 jmp 0x00312A26
loc_00312A24:
    c.edx = R32(c.esi);  // 00312A24 mov edx, [esi]
loc_00312A26:
    c.ecx = R32(c.eax);  // 00312A26 mov ecx, [eax]
    if (int32_t(c.edx) <= int32_t(c.ecx)) goto loc_00312A2F;  // 00312A2A jle 0x00312A2F
    c.ecx = c.ecx + 1u;  // 00312A2C inc ecx
    W32(c.eax, c.ecx);  // 00312A2D mov [eax], ecx
loc_00312A2F:
    c.ecx = R32(c.eax);  // 00312A2F mov ecx, [eax]
    if (int32_t(R32(c.ebx + c.eax * 1)) < int32_t(c.ecx)) {  // 00312A34 jnl 0x00312A39
        W32(c.ebx + c.eax * 1, c.ecx);  // 00312A36 mov [ebx+eax*1], ecx
    }
    c.esi = c.esi + 0x48u;  // 00312A39 add esi, 0x48
    c.edi = c.edi + 1u;  // 00312A3C inc edi
    c.eax = c.eax + 0x4u;  // 00312A3D add eax, 0x04
    if (int32_t(c.esi) < int32_t(0x95FD58u)) goto loc_00312A01;  // 00312A46 jl 0x00312A01
    c.edi = Pop(c);  // 00312A48 pop edi
    c.ebx = Pop(c);  // 00312A49 pop ebx
    c.esi = Pop(c);  // 00312A4A pop esi
    c.ebp = Pop(c);  // 00312A4B pop ebp
    return Ret(c, 0x4);  // 00312A4C ret 0x04
loc_00312A4F:
    if (c.eax != 0x2u) goto loc_00312A80;  // 00312A52 jnz 0x00312A80
    c.ecx = 0u;  // 00312A54 xor ecx, ecx
    c.eax = c.ebp + 0x8Cu;  // 00312A56 lea eax, [ebp+0x8C]
    c.esp = c.esp;  // 00312A5C lea esp, [esp]
loc_00312A60:
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x22u)))));  // 00312A60 movsx edx, word ptr [ebp+0x22]
    if (c.ecx != c.edx) goto loc_00312A72;  // 00312A66 jnz 0x00312A72
    c.edx = R32(c.eax);  // 00312A68 mov edx, [eax]
    if (int32_t(c.edx) <= int32_t(0x1u)) goto loc_00312A72;  // 00312A6D jle 0x00312A72
    c.edx = c.edx - 1u;  // 00312A6F dec edx
    W32(c.eax, c.edx);  // 00312A70 mov [eax], edx
loc_00312A72:
    c.ecx = c.ecx + 1u;  // 00312A72 inc ecx
    c.eax = c.eax + 0x4u;  // 00312A73 add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0xDu)) goto loc_00312A60;  // 00312A79 jl 0x00312A60
    c.esi = Pop(c);  // 00312A7B pop esi
    c.ebp = Pop(c);  // 00312A7C pop ebp
    return Ret(c, 0x4);  // 00312A7D ret 0x04
loc_00312A80:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x22u)))));  // 00312A80 movsx eax, word ptr [ebp+0x22]
    c.ecx = R32(c.ebp + c.eax * 4 + 0x8Cu);  // 00312A84 mov ecx, [ebp+eax*4+0x8C]
    ua = c.ecx;
    c.eax = c.ebp + c.eax * 4 + 0x8Cu;  // 00312A8D lea eax, [ebp+eax*4+0x8C]
    if (ua == 0) {  // 00312A94 jnz 0x00312A9C
        W32(c.eax, 0x1u);  // 00312A96 mov dword ptr [eax], 0x01
    }
    c.eax = 0x8DCED8u;  // 00312A9C mov eax, 0x8DCED8
    c.edx = c.ebp + 0x8Cu;  // 00312AA1 lea edx, [ebp+0x8C]
loc_00312AA7:
    c.ecx = R32(c.edx);  // 00312AA7 mov ecx, [edx]
    if (int32_t(R32(c.eax)) < int32_t(c.ecx)) {  // 00312AAB jnl 0x00312AAF
        W32(c.eax, c.ecx);  // 00312AAD mov [eax], ecx
    }
    c.eax = c.eax + 0x4u;  // 00312AAF add eax, 0x04
    c.edx = c.edx + 0x4u;  // 00312AB2 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8DCF0Cu)) goto loc_00312AA7;  // 00312ABA jl 0x00312AA7
    c.esi = Pop(c);  // 00312ABC pop esi
    c.ebp = Pop(c);  // 00312ABD pop ebp
    return Ret(c, 0x4);  // 00312ABE ret 0x04
}

// DialogMgr_ClearFlag8 (00313DB0): clears flag 8 on the dialog manager and returns true
void DialogMgr_ClearFlag8(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00313DB0 mov eax, [0x0095F900]
    W8(c.eax + 0x20u, uint8_t(uint32_t(R8(c.eax + 0x20u)) & 0xF7u));  // 00313DB5 and byte ptr [eax+0x20], 0xF7
    SetLow8(c.eax, 0x1u);  // 00313DB9 mov al, 0x01
    return Ret(c);  // 00313DBB ret
}

// DialogMgr_SetFlag8 (00313DC0): sets flag 8 on the dialog manager and returns true
void DialogMgr_SetFlag8(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00313DC0 mov eax, [0x0095F900]
    W8(c.eax + 0x20u, uint8_t(uint32_t(R8(c.eax + 0x20u)) | 0x8u));  // 00313DC5 or byte ptr [eax+0x20], 0x08
    SetLow8(c.eax, 0x1u);  // 00313DC9 mov al, 0x01
    return Ret(c);  // 00313DCB ret
}

// UIMenu_ClearRepeatDirection (00314AA0): clears the held direction when a matching direction key is released
void UIMenu_ClearRepeatDirection(X86Context& c) {
    c.eax = 0u;  // 00314AA0 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 00314AA2 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 00314AA5 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00314AD0;  // 00314AAA jz 0x00314AD0
    c.eax = R32(c.esp + 0x8u);  // 00314AAC mov eax, [esp+0x08]
    if (c.eax == 0x4u) goto loc_00314AC4;  // 00314AB3 jz 0x00314AC4
    if (c.eax == 0x8u) goto loc_00314AC4;  // 00314AB8 jz 0x00314AC4
    if (c.eax == 0x10u) goto loc_00314AC4;  // 00314ABD jz 0x00314AC4
    if (c.eax != 0x20u) goto loc_00314AD0;  // 00314AC2 jnz 0x00314AD0
loc_00314AC4:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x32u)))));  // 00314AC4 movsx edx, byte ptr [ecx+0x32]
    if (c.eax != c.edx) goto loc_00314AD0;  // 00314ACA jnz 0x00314AD0
    W8(c.ecx + 0x32u, uint8_t(0xFFu));  // 00314ACC mov byte ptr [ecx+0x32], 0xFF
loc_00314AD0:
    return Ret(c, 0x8);  // 00314AD0 ret 0x08
}

// UIMenu_SetScrollFlags (00314E30): clears the scroll flags and sets 0x400 or 0x800 from the arguments
void UIMenu_SetScrollFlags(X86Context& c) {
    uint32_t ua = 0;
    W8(c.ecx + 0x2Bu, uint8_t(uint32_t(R8(c.ecx + 0x2Bu)) & 0xF3u));  // 00314E30 and byte ptr [ecx+0x2B], 0xF3
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));  // 00314E34 mov dl, byte ptr [esp+0x04]
    c.eax = 0u;  // 00314E38 xor eax, eax
    ua = (c.edx & 0xFF);
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2Au)));  // 00314E3C mov ax, word ptr [ecx+0x2A]
    if (ua != 0) {  // 00314E40 jz 0x00314E4E
        c.eax = c.eax | 0x400u;  // 00314E42 or eax, 0x400
        W16(c.ecx + 0x2Au, uint16_t((c.eax & 0xFFFF)));  // 00314E47 mov word ptr [ecx+0x2A], ax
        return Ret(c, 0x8);  // 00314E4B ret 0x08
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 00314E4E mov dl, byte ptr [esp+0x08]
    if ((c.edx & 0xFF) != 0) {  // 00314E54 jz 0x00314E5F
        c.eax = c.eax | 0x800u;  // 00314E56 or eax, 0x800
        W16(c.ecx + 0x2Au, uint16_t((c.eax & 0xFFFF)));  // 00314E5B mov word ptr [ecx+0x2A], ax
    }
    return Ret(c, 0x8);  // 00314E5F ret 0x08
}

// UIText_GetMaxLineWidth (003155E0): largest line width as an integer, returned on st0
void UIText_GetMaxLineWidth(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 003155E0 push ecx
    c.edx = R32(c.ecx + 0x78u);  // 003155E1 mov edx, [ecx+0x78]
    Push(c, c.esi);  // 003155E4 push esi
    c.esi = 0u;  // 003155E5 xor esi, esi
    ua = c.edx;
    W32(c.esp + 0x4u, c.esi);  // 003155E9 mov [esp+0x04], esi
    if (int32_t(ua) <= 0) goto loc_0031560C;  // 003155ED jle 0x0031560C
    c.eax = R32(c.ecx + 0x80u);  // 003155EF mov eax, [ecx+0x80]
    c.eax = c.eax + 0x10u;  // 003155F5 add eax, 0x10
loc_003155F8:
    c.ecx = uint32_t(sse_cvtt(F(c.eax)));  // 003155F8 cvttss2si ecx, [eax]
    if (int32_t(c.ecx) > int32_t(c.esi)) {  // 003155FE jle 0x00315606
        c.esi = c.ecx;  // 00315600 mov esi, ecx
        W32(c.esp + 0x4u, c.esi);  // 00315602 mov [esp+0x04], esi
    }
    c.eax = c.eax + 0x20u;  // 00315606 add eax, 0x20
    c.edx = c.edx - 1u;  // 00315609 dec edx
    if (c.edx != 0) goto loc_003155F8;  // 0031560A jnz 0x003155F8
loc_0031560C:
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0031560C fild [esp+0x04]
    c.esi = Pop(c);  // 00315610 pop esi
    c.ecx = Pop(c);  // 00315611 pop ecx
    return Ret(c);  // 00315612 ret
}

// Color_Lerp (00315CD0): blends two packed colors by a fraction
void Color_Lerp(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00315CD0 sub esp, 0x10
    c.edx = R32(c.esp + 0x14u);  // 00315CD3 mov edx, [esp+0x14]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00315CD7 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 00315CDC addss xmm0, [0x0083EB24]
    c.edx = c.edx >> 16u;  // 00315CE4 shr edx, 0x10
    c.ecx = (c.edx & 0xFF);  // 00315CE7 movzx ecx, dl
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 00315CEA cvtsi2ss xmm2, ecx
    Push(c, c.ebx);  // 00315CEE push ebx
    Push(c, c.edi);  // 00315CEF push edi
    c.edi = uint32_t(R8(c.eax + 0x2u));  // 00315CF0 movzx edi, byte ptr [eax+0x02]
    c.edi = c.edi - c.ecx;  // 00315CF4 sub edi, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00315CF6 mov ecx, [esp+0x1C]
    c.ecx = c.ecx >> 8u;  // 00315CFA shr ecx, 0x08
    c.ecx = (c.ecx & 0xFF);  // 00315CFD movzx ecx, cl
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 00315D00 cvtsi2ss xmm1, edi
    c.edi = uint32_t(R8(c.eax + 0x1u));  // 00315D04 movzx edi, byte ptr [eax+0x01]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00315D08 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00315D0C addss xmm1, xmm2
    c.ebx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00315D10 cvttss2si ebx, xmm1
    c.edi = c.edi - c.ecx;  // 00315D14 sub edi, ecx
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 00315D16 cvtsi2ss xmm2, ecx
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 00315D1A cvtsi2ss xmm1, edi
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00315D1E mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00315D22 addss xmm1, xmm2
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00315D26 cvttss2si ecx, xmm1
    W32(c.esp + 0x10u, c.ecx);  // 00315D2A mov [esp+0x10], ecx
    c.ecx = ((c.edx >> 8) & 0xFF);  // 00315D2E movzx ecx, dh
    c.edx = uint32_t(R8(c.eax + 0x3u));  // 00315D31 movzx edx, byte ptr [eax+0x03]
    c.edx = c.edx - c.ecx;  // 00315D35 sub edx, ecx
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00315D37 cvtsi2ss xmm1, edx
    c.edx = uint32_t(R8(c.eax));  // 00315D3B movzx edx, byte ptr [eax]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00315D3E movss [esp+0x08], xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00315D44 mulss xmm1, xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00315D48 cvtsi2ss xmm0, ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00315D4C addss xmm1, xmm0
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00315D50 cvttss2si ecx, xmm1
    W32(c.esp + 0x14u, c.ecx);  // 00315D54 mov [esp+0x14], ecx
    c.ecx = uint32_t(R8(c.esp + 0x1Cu));  // 00315D58 movzx ecx, byte ptr [esp+0x1C]
    c.edx = c.edx - c.ecx;  // 00315D5D sub edx, ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00315D5F mov [esp+0x1C], edx
    W32(c.esp + 0xCu, c.ecx);  // 00315D63 mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00315D67 fild [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00315D6B fmul [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00315D6F fiadd [esp+0x0C]
    CallAt(c, 0x001F0BF4, 0x00315D78);  // 00315D73 call 0x001F0BF4
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x14u)));  // 00315D78 mov cl, byte ptr [esp+0x14]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00315D7C mov byte ptr [esi], al
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 00315D7E mov al, byte ptr [esp+0x10]
    c.edi = Pop(c);  // 00315D82 pop edi
    W8(c.esi + 0x1u, uint8_t((c.eax & 0xFF)));  // 00315D83 mov byte ptr [esi+0x01], al
    W8(c.esi + 0x2u, uint8_t((c.ebx & 0xFF)));  // 00315D86 mov byte ptr [esi+0x02], bl
    W8(c.esi + 0x3u, uint8_t((c.ecx & 0xFF)));  // 00315D89 mov byte ptr [esi+0x03], cl
    c.eax = c.esi;  // 00315D8C mov eax, esi
    c.ebx = Pop(c);  // 00315D8E pop ebx
    c.esp = c.esp + 0x10u;  // 00315D8F add esp, 0x10
    return Ret(c, 0x4);  // 00315D92 ret 0x04
}

// UIElement_SetFade (00315DF0): starts a fade in or out with a duration and updates the fade flags
void UIElement_SetFade(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00315DF0 mov al, byte ptr [esp+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00315E62;  // 00315DF6 jz 0x00315E62
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00315DF8 mov al, byte ptr [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00315DFC movss xmm0, dword ptr [esp+0x0C]
    ua = (c.eax & 0xFF);
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 00315E04 mov al, byte ptr [ecx+0x10]
    W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 00315E07 movss [ecx+0x0C], xmm0
    if (ua == 0) goto loc_00315E41;  // 00315E0C jz 0x00315E41
    Push(c, c.esi);  // 00315E0E push esi
    c.esi = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00315E0F movsx esi, al
    c.edx = c.esi;  // 00315E12 mov edx, esi
    c.edx = c.edx >> 4u;  // 00315E14 shr edx, 0x04
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_00315E3D;  // 00315E1A jnz 0x00315E3D
    c.edx = c.esi;  // 00315E1C mov edx, esi
    c.edx = c.edx >> 2u;  // 00315E1E shr edx, 0x02
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00315E24 jz 0x00315E30
        c.edx = c.esi;  // 00315E26 mov edx, esi
        c.edx = c.edx >> 5u;  // 00315E28 shr edx, 0x05
        if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_00315E3D;  // 00315E2E jz 0x00315E3D
    }
    c.xmm[0] = X86Xmm{};  // 00315E30 xorps xmm0, xmm0
    SetLow8(c.eax, (c.eax & 0xFF) | 0x14u);  // 00315E33 or al, 0x14
    W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 00315E35 mov byte ptr [ecx+0x10], al
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00315E38 movss [ecx+0x04], xmm0
loc_00315E3D:
    c.esi = Pop(c);  // 00315E3D pop esi
loc_00315E3E:
    return Ret(c, 0xC);  // 00315E3E ret 0x0C
loc_00315E41:
    c.edx = 0u;  // 00315E41 xor edx, edx
    SetLow8(c.edx, (c.eax & 0xFF));  // 00315E43 mov dl, al
    c.edx = c.edx >> 5u;  // 00315E45 shr edx, 0x05
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_00315E3E;  // 00315E4B jnz 0x00315E3E
    LoadSS(c, 0, R32(0x83EB20u));  // 00315E4D movss xmm0, dword ptr [0x0083EB20]
    SetLow8(c.eax, (c.eax & 0xFF) | 0x20u);  // 00315E55 or al, 0x20
    W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 00315E57 mov byte ptr [ecx+0x10], al
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00315E5A movss [ecx+0x04], xmm0
    return Ret(c, 0xC);  // 00315E5F ret 0x0C
loc_00315E62:
    W8(c.ecx + 0x10u, uint8_t(uint32_t(R8(c.ecx + 0x10u)) & 0xCFu));  // 00315E62 and byte ptr [ecx+0x10], 0xCF
    return Ret(c, 0xC);  // 00315E66 ret 0x0C
}

// UIPicture_SetQuadColor (003167A0): sets the color of the picture's quad
void UIPicture_SetQuadColor(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 003167A0 mov eax, [ecx+0x28]
    c.edx = 0u;  // 003167A3 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_003167D0;  // 003167A7 jbe 0x003167D0
    Push(c, c.esi);  // 003167A9 push esi
    c.esi = R32(c.esp + 0x8u);  // 003167AA mov esi, [esp+0x08]
    Push(c, c.edi);  // 003167AE push edi
loc_003167B0:
    c.eax = R32(c.ecx + 0x20u);  // 003167B0 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 003167B3 mov eax, [eax+edx*4]
    c.eax = c.eax + 0x30u;  // 003167B6 add eax, 0x30
    c.edi = c.esi;  // 003167B9 mov edi, esi
    W32(c.eax, c.edi);  // 003167BB mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 003167BD mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 003167C0 mov [eax+0x08], edi
    W32(c.eax + 0xCu, c.edi);  // 003167C3 mov [eax+0x0C], edi
    c.eax = R32(c.ecx + 0x28u);  // 003167C6 mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 003167C9 inc edx
    if (c.edx < c.eax) goto loc_003167B0;  // 003167CC jb 0x003167B0
    c.edi = Pop(c);  // 003167CE pop edi
    c.esi = Pop(c);  // 003167CF pop esi
loc_003167D0:
    return Ret(c, 0x4);  // 003167D0 ret 0x04
}

// UIPicture_MoveQuadBy (003167E0): moves the picture's quad by an offset
void UIPicture_MoveQuadBy(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 003167E0 mov eax, [ecx+0x28]
    c.edx = 0u;  // 003167E3 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_00316877;  // 003167E7 jbe 0x00316877
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003167ED movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 003167F3 movss xmm1, dword ptr [esp+0x04]
    c.esp = c.esp;  // 003167F9 lea esp, [esp]
loc_00316800:
    c.eax = R32(c.ecx + 0x20u);  // 00316800 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00316803 mov eax, [eax+edx*4]
    LoadSS(c, 2, R32(c.eax));  // 00316806 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0031680A addss xmm2, xmm1
    W32(c.eax, c.xmm[2].u[0]);  // 0031680E movss [eax], xmm2
    c.xmm[2] = c.xmm[0];  // 00316812 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x4u);  // 00316815 addss xmm2, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 0031681A movss [eax+0x04], xmm2
    c.xmm[2] = c.xmm[1];  // 0031681F movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0xCu);  // 00316822 addss xmm2, [eax+0x0C]
    W32(c.eax + 0xCu, c.xmm[2].u[0]);  // 00316827 movss [eax+0x0C], xmm2
    c.xmm[2] = c.xmm[0];  // 0031682C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x10u);  // 0031682F addss xmm2, [eax+0x10]
    W32(c.eax + 0x10u, c.xmm[2].u[0]);  // 00316834 movss [eax+0x10], xmm2
    LoadSS(c, 2, R32(c.eax + 0x18u));  // 00316839 movss xmm2, dword ptr [eax+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0031683E addss xmm2, xmm1
    W32(c.eax + 0x18u, c.xmm[2].u[0]);  // 00316842 movss [eax+0x18], xmm2
    LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 00316847 movss xmm2, dword ptr [eax+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0031684C addss xmm2, xmm0
    W32(c.eax + 0x1Cu, c.xmm[2].u[0]);  // 00316850 movss [eax+0x1C], xmm2
    c.xmm[2] = c.xmm[1];  // 00316855 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x24u);  // 00316858 addss xmm2, [eax+0x24]
    W32(c.eax + 0x24u, c.xmm[2].u[0]);  // 0031685D movss [eax+0x24], xmm2
    c.xmm[2] = c.xmm[0];  // 00316862 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x28u);  // 00316865 addss xmm2, [eax+0x28]
    W32(c.eax + 0x28u, c.xmm[2].u[0]);  // 0031686A movss [eax+0x28], xmm2
    c.eax = R32(c.ecx + 0x28u);  // 0031686F mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 00316872 inc edx
    if (c.edx < c.eax) goto loc_00316800;  // 00316875 jb 0x00316800
loc_00316877:
    return Ret(c, 0x8);  // 00316877 ret 0x08
}

// UIPicture_GetQuadCorners (00316950): reads the picture's quad corners
void UIPicture_GetQuadCorners(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 00316950 mov eax, [ecx+0x20]
    c.edx = R32(c.eax);  // 00316953 mov edx, [eax]
    c.edx = R32(c.edx + 0x40u);  // 00316955 mov edx, [edx+0x40]
    c.eax = R32(c.esp + 0x4u);  // 00316958 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 0031695C mov [eax], edx
    c.edx = R32(c.ecx + 0x20u);  // 0031695E mov edx, [ecx+0x20]
    c.edx = R32(c.edx);  // 00316961 mov edx, [edx]
    Push(c, c.esi);  // 00316963 push esi
    c.esi = R32(c.edx + 0x44u);  // 00316964 mov esi, [edx+0x44]
    c.edx = R32(c.esp + 0xCu);  // 00316967 mov edx, [esp+0x0C]
    W32(c.edx, c.esi);  // 0031696B mov [edx], esi
    c.esi = R32(c.ecx + 0x20u);  // 0031696D mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 00316970 mov esi, [esi]
    c.esi = R32(c.esi + 0x54u);  // 00316972 mov esi, [esi+0x54]
    W32(c.eax + 0x4u, c.esi);  // 00316975 mov [eax+0x04], esi
    c.esi = R32(c.ecx + 0x20u);  // 00316978 mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 0031697B mov esi, [esi]
    c.esi = R32(c.esi + 0x58u);  // 0031697D mov esi, [esi+0x58]
    W32(c.edx + 0x4u, c.esi);  // 00316980 mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x20u);  // 00316983 mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 00316986 mov esi, [esi]
    c.esi = R32(c.esi + 0x68u);  // 00316988 mov esi, [esi+0x68]
    W32(c.eax + 0x8u, c.esi);  // 0031698B mov [eax+0x08], esi
    c.esi = R32(c.ecx + 0x20u);  // 0031698E mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 00316991 mov esi, [esi]
    c.esi = R32(c.esi + 0x6Cu);  // 00316993 mov esi, [esi+0x6C]
    W32(c.edx + 0x8u, c.esi);  // 00316996 mov [edx+0x08], esi
    c.esi = R32(c.ecx + 0x20u);  // 00316999 mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 0031699C mov esi, [esi]
    c.esi = R32(c.esi + 0x7Cu);  // 0031699E mov esi, [esi+0x7C]
    W32(c.eax + 0xCu, c.esi);  // 003169A1 mov [eax+0x0C], esi
    c.eax = R32(c.ecx + 0x20u);  // 003169A4 mov eax, [ecx+0x20]
    c.ecx = R32(c.eax);  // 003169A7 mov ecx, [eax]
    c.eax = R32(c.ecx + 0x80u);  // 003169A9 mov eax, [ecx+0x80]
    W32(c.edx + 0xCu, c.eax);  // 003169AF mov [edx+0x0C], eax
    c.esi = Pop(c);  // 003169B2 pop esi
    return Ret(c, 0x8);  // 003169B3 ret 0x08
}

// UIPicture_ScaleQuad (00316A90): scales the picture's quad
void UIPicture_ScaleQuad(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 3, R32(c.esp + 0x4u));  // 00316A90 movss xmm3, dword ptr [esp+0x04]
    c.xmm[4] = X86Xmm{};  // 00316A96 xorps xmm4, xmm4
    LoadSS(c, 0, R32(0x83EB94u));  // 00316A99 movss xmm0, dword ptr [0x0083EB94]
    c.esp = c.esp - 0x8u;  // 00316AA1 sub esp, 0x08
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[4].f[0]));  // 00316AA7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00316AAB jp 0x00316AB6
        c.xmm[3] = c.xmm[0];  // 00316AAD movaps xmm3, xmm0
        W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00316AB0 movss [esp+0x0C], xmm3
    }
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00316AB6 movss xmm2, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 00316ABF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00316AC3 jp 0x00316ACE
        c.xmm[2] = c.xmm[0];  // 00316AC5 movaps xmm2, xmm0
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00316AC8 movss [esp+0x10], xmm2
    }
    c.eax = R32(c.ecx + 0x28u);  // 00316ACE mov eax, [ecx+0x28]
    c.xmm[0] = c.xmm[3];  // 00316AD1 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0x34u);  // 00316AD4 divss xmm0, [ecx+0x34]
    c.xmm[1] = c.xmm[2];  // 00316AD9 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.ecx + 0x38u);  // 00316ADC divss xmm1, [ecx+0x38]
    c.edx = 0u;  // 00316AE1 xor edx, edx
    ua = c.eax;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00316AE5 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 00316AEB movss [esp], xmm1
    W32(c.ecx + 0x34u, c.xmm[3].u[0]);  // 00316AF0 movss [ecx+0x34], xmm3
    W32(c.ecx + 0x38u, c.xmm[2].u[0]);  // 00316AF5 movss [ecx+0x38], xmm2
    if (int32_t(ua) == 0) goto loc_00316B34;  // 00316AFA jbe 0x00316B34
    Push(c, c.esi);  // 00316AFC push esi
    c.esi = R32(c.esp + 0x14u);  // 00316AFD mov esi, [esp+0x14]
    Push(c, c.edi);  // 00316B01 push edi
    c.edi = R32(c.esp + 0x14u);  // 00316B02 mov edi, [esp+0x14]
loc_00316B06:
    c.eax = R32(c.ecx + 0x18u);  // 00316B06 mov eax, [ecx+0x18]
    Push(c, c.esi);  // 00316B09 push esi
    Push(c, c.edi);  // 00316B0A push edi
    Push(c, c.eax);  // 00316B0B push eax
    c.eax = R32(c.ecx + 0x14u);  // 00316B0C mov eax, [ecx+0x14]
    Push(c, c.eax);  // 00316B0F push eax
    c.eax = R32(c.ecx + 0x20u);  // 00316B10 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00316B13 mov eax, [eax+edx*4]
    CallAt(c, 0x00310560, 0x00316B1B);  // 00316B16 call 0x00310560
    c.eax = R32(c.ecx + 0x28u);  // 00316B1B mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 00316B1E inc edx
    if (c.edx < c.eax) goto loc_00316B06;  // 00316B21 jb 0x00316B06
    c.xmm[4] = X86Xmm{};  // 00316B23 xorps xmm4, xmm4
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00316B26 movss xmm1, dword ptr [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00316B2C movss xmm0, dword ptr [esp+0x0C]
    c.edi = Pop(c);  // 00316B32 pop edi
    c.esi = Pop(c);  // 00316B33 pop esi
loc_00316B34:
    c.eax = R32(c.ecx + 0x2Cu);  // 00316B34 mov eax, [ecx+0x2C]
    if (c.eax != 0) {  // 00316B39 jz 0x00316B5A
        LoadSS(c, 2, R32(c.eax + 0x18u));  // 00316B3B movss xmm2, dword ptr [eax+0x18]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00316B40 mulss xmm2, xmm0
        W32(c.eax + 0x18u, c.xmm[2].u[0]);  // 00316B44 movss [eax+0x18], xmm2
        c.eax = R32(c.ecx + 0x2Cu);  // 00316B49 mov eax, [ecx+0x2C]
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 00316B4C movss xmm0, dword ptr [eax+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00316B51 mulss xmm0, xmm1
        W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 00316B55 movss [eax+0x1C], xmm0
    }
    W32(c.ecx + 0x30u, c.xmm[4].u[0]);  // 00316B5A movss [ecx+0x30], xmm4
    c.esp = c.esp + 0x8u;  // 00316B5F add esp, 0x08
    return Ret(c, 0x8);  // 00316B62 ret 0x08
}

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

// HudComponent_SetEnabled (00317590): sets the enabled byte and resets the timer fields when enabled
void HudComponent_SetEnabled(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00317590 mov al, byte ptr [esp+0x04]
    c.edx = 0u;  // 00317594 xor edx, edx
    ua = (c.eax & 0xFF); ub = (c.edx & 0xFF);
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 00317598 mov byte ptr [ecx+0x04], al
    if (ua != ub) {  // 0031759B jz 0x003175A3
        W8(c.ecx + 0x14u, uint8_t((c.edx & 0xFF)));  // 0031759D mov byte ptr [ecx+0x14], dl
        W32(c.ecx + 0x10u, c.edx);  // 003175A0 mov [ecx+0x10], edx
    }
    return Ret(c, 0x4);  // 003175A3 ret 0x04
}

// HudManager_ScaleComponents (00318C90): applies a scale to the six HUD components
void HudManager_ScaleComponents(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00318C90 movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 2, R32(0x83EB58u));  // 00318C96 movss xmm2, dword ptr [0x0083EB58]
    LoadSS(c, 3, R32(0x83EB80u));  // 00318C9E movss xmm3, dword ptr [0x0083EB80]
    Push(c, c.ebx);  // 00318CA6 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00318CA7 mov bl, byte ptr [esp+0x08]
    Push(c, c.ebp);  // 00318CAB push ebp
    Push(c, c.esi);  // 00318CAC push esi
    Push(c, c.edi);  // 00318CAD push edi
    c.edi = c.ecx + 0x8u;  // 00318CAE lea edi, [ecx+0x08]
    c.ebp = 0x6u;  // 00318CB1 mov ebp, 0x06
loc_00318CB6:
    ua = (c.ebx & 0xFF);
    c.edx = R32(c.edi);  // 00318CB8 mov edx, [edi]
    c.xmm[1] = c.xmm[2];  // 00318CBA movaps xmm1, xmm2
    if (ua == 0) {  // 00318CBD jnz 0x00318CC2
        c.xmm[1] = c.xmm[3];  // 00318CBF movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 00318CC2 mov eax, [edx+0x28]
    c.esi = 0u;  // 00318CC5 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00318D36;  // 00318CC9 jbe 0x00318D36
    goto loc_00318CD0;  // 00318CCB jmp 0x00318CD0
loc_00318CD0:
    c.eax = R32(c.edx + 0x20u);  // 00318CD0 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00318CD3 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00318CD6 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318CDB subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318CDF mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318CE3 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00318CE7 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 00318CEC movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318CF1 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318CF5 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318CF9 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 00318CFD movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00318D02 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318D07 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318D0B mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318D0F addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00318D13 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00318D18 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318D1D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318D21 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318D25 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00318D29 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 00318D2E mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00318D31 inc esi
    if (c.esi < c.eax) goto loc_00318CD0;  // 00318D34 jb 0x00318CD0
loc_00318D36:
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 00318D36 movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318D3B subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318D3F mulss xmm4, xmm1
    c.edi = c.edi + 0x4u;  // 00318D43 add edi, 0x04
    c.ebp = c.ebp - 1u;  // 00318D46 dec ebp
    ua = c.ebp;
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318D47 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 00318D4B movss [edx+0x14], xmm4
    if (ua != 0) goto loc_00318CB6;  // 00318D50 jnz 0x00318CB6
    c.edx = R32(c.ecx + 0x20u);  // 00318D56 mov edx, [ecx+0x20]
    c.edi = Pop(c);  // 00318D59 pop edi
    c.esi = Pop(c);  // 00318D5A pop esi
    c.ebp = Pop(c);  // 00318D5B pop ebp
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00318D5E pop ebx
    c.xmm[1] = c.xmm[2];  // 00318D5F movaps xmm1, xmm2
    if (ua == 0) {  // 00318D62 jnz 0x00318D67
        c.xmm[1] = c.xmm[3];  // 00318D64 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 00318D67 mov eax, [edx+0x28]
    c.ecx = 0u;  // 00318D6A xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_00318DD6;  // 00318D6E jbe 0x00318DD6
loc_00318D70:
    c.eax = R32(c.edx + 0x20u);  // 00318D70 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.ecx * 4);  // 00318D73 mov eax, [eax+ecx*4]
    LoadSS(c, 2, R32(c.eax + 0x40u));  // 00318D76 movss xmm2, dword ptr [eax+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318D7B subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318D7F mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318D83 addss xmm2, xmm0
    W32(c.eax + 0x40u, c.xmm[2].u[0]);  // 00318D87 movss [eax+0x40], xmm2
    LoadSS(c, 2, R32(c.eax + 0x54u));  // 00318D8C movss xmm2, dword ptr [eax+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318D91 subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318D95 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318D99 addss xmm2, xmm0
    W32(c.eax + 0x54u, c.xmm[2].u[0]);  // 00318D9D movss [eax+0x54], xmm2
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 00318DA2 movss xmm2, dword ptr [eax+0x68]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318DA7 subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318DAB mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318DAF addss xmm2, xmm0
    W32(c.eax + 0x68u, c.xmm[2].u[0]);  // 00318DB3 movss [eax+0x68], xmm2
    LoadSS(c, 2, R32(c.eax + 0x7Cu));  // 00318DB8 movss xmm2, dword ptr [eax+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318DBD subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318DC1 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318DC5 addss xmm2, xmm0
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 00318DC9 movss [eax+0x7C], xmm2
    c.eax = R32(c.edx + 0x28u);  // 00318DCE mov eax, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 00318DD1 inc ecx
    if (c.ecx < c.eax) goto loc_00318D70;  // 00318DD4 jb 0x00318D70
loc_00318DD6:
    LoadSS(c, 2, R32(c.edx + 0x14u));  // 00318DD6 movss xmm2, dword ptr [edx+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318DDB subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318DDF mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318DE3 addss xmm2, xmm0
    W32(c.edx + 0x14u, c.xmm[2].u[0]);  // 00318DE7 movss [edx+0x14], xmm2
    return Ret(c, 0x8);  // 00318DEC ret 0x08
}

// SpecialMaterialsMenu_Update (0031A850): tail jump to UIMenu_Update
void SpecialMaterialsMenu_Update(X86Context& c) {
    return Jump(c, 0x00314BA0);  // 0031A850 jmp 0x00314BA0
}

// FE_BonusCEMainLoadImage (0031A900): loads the selected special materials image into the menu quad
void FE_BonusCEMainLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031A900 sub esp, 0x40
    Push(c, c.esi);  // 0031A903 push esi
    c.esi = c.eax;  // 0031A904 mov esi, eax
    c.eax = R32(c.esi + 0x60u);  // 0031A906 mov eax, [esi+0x60]
    if (c.eax == 0) goto loc_0031A94A;  // 0031A90B jz 0x0031A94A
    CallAt(c, 0x00064660, 0x0031A912);  // 0031A90D call 0x00064660
    c.eax = R32(c.esi + 0x64u);  // 0031A912 mov eax, [esi+0x64]
    if (c.eax != 0) {  // 0031A917 jz 0x0031A922
        Push(c, c.eax);  // 0031A919 push eax
        CallAt(c, 0x00063630, 0x0031A91F);  // 0031A91A call 0x00063630
        c.esp = c.esp + 0x4u;  // 0031A91F add esp, 0x04
    }
    c.eax = R32(c.esi + 0x5Cu);  // 0031A922 mov eax, [esi+0x5C]
    if (c.eax == 0xFFFFFFFFu) goto loc_0031A943;  // 0031A928 jz 0x0031A943
    Push(c, c.eax);  // 0031A92A push eax
    CallAt(c, 0x000CAC90, 0x0031A930);  // 0031A92B call 0x000CAC90
    c.eax = R32(c.esi + 0x60u);  // 0031A930 mov eax, [esi+0x60]
    c.esp = c.esp + 0x4u;  // 0031A933 add esp, 0x04
    if (c.eax == 0) goto loc_0031A943;  // 0031A938 jz 0x0031A943
    Push(c, c.eax);  // 0031A93A push eax
    CallAt(c, 0x000939B0, 0x0031A940);  // 0031A93B call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0031A940 add esp, 0x04
loc_0031A943:
    W32(c.esi + 0x60u, 0x0u);  // 0031A943 mov dword ptr [esi+0x60], 0x00
loc_0031A94A:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031A94A mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) == 0x2u) {  // 0031A952 jnz 0x0031A96F
        c.eax = R32(c.esi + 0x48u);  // 0031A954 mov eax, [esi+0x48]
        c.eax = c.eax + 1u;  // 0031A957 inc eax
        Push(c, c.eax);  // 0031A958 push eax
        Push(c, 0x3u);  // 0031A959 push 0x03
        c.ecx = c.esp + 0xCu;  // 0031A95B lea ecx, [esp+0x0C]
        Push(c, 0x82A950u);  // 0031A95F push 0x82A950
        Push(c, c.ecx);  // 0031A964 push ecx
        CallAt(c, 0x001EE901, 0x0031A96A);  // 0031A965 call 0x001EE901
        c.esp = c.esp + 0x10u;  // 0031A96A add esp, 0x10
        goto loc_0031A986;  // 0031A96D jmp 0x0031A986
    }
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031A96F movsx edx, ax
    c.edx = c.edx + 1u;  // 0031A972 inc edx
    Push(c, c.edx);  // 0031A973 push edx
    c.eax = c.esp + 0x8u;  // 0031A974 lea eax, [esp+0x08]
    Push(c, 0x82A938u);  // 0031A978 push 0x82A938
    Push(c, c.eax);  // 0031A97D push eax
    CallAt(c, 0x001EE901, 0x0031A983);  // 0031A97E call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0031A983 add esp, 0x0C
loc_0031A986:
    c.edx = R32(0x95F6F4u);  // 0031A986 mov edx, [0x0095F6F4]
    c.ecx = c.esp + 0x4u;  // 0031A98C lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0031A990 push ecx
    Push(c, c.edx);  // 0031A991 push edx
    CallAt(c, 0x000C9D40, 0x0031A997);  // 0031A992 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031A997 add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x5Cu, c.eax);  // 0031A99D mov [esi+0x5C], eax
    if (ua != ub) {  // 0031A9A0 jz 0x0031AA0C
        Push(c, c.ebx);  // 0031A9A2 push ebx
        Push(c, c.edi);  // 0031A9A3 push edi
        Push(c, c.eax);  // 0031A9A4 push eax
        CallAt(c, 0x000C9D10, 0x0031A9AA);  // 0031A9A5 call 0x000C9D10
        c.ebx = c.eax;  // 0031A9AA mov ebx, eax
        Push(c, 0x30000u);  // 0031A9AC push 0x30000
        c.edi = c.ebx + 0x7FFFu;  // 0031A9B1 lea edi, [ebx+0x7FFF]
        c.edi = c.edi & 0xFFFF8000u;  // 0031A9B7 and edi, 0xFFFF8000
        Push(c, 0x80u);  // 0031A9BD push 0x80
        Push(c, c.edi);  // 0031A9C2 push edi
        CallAt(c, 0x00093950, 0x0031A9C8);  // 0031A9C3 call 0x00093950
        Push(c, c.edi);  // 0031A9C8 push edi
        Push(c, c.eax);  // 0031A9C9 push eax
        W32(c.esi + 0x60u, c.eax);  // 0031A9CA mov [esi+0x60], eax
        c.eax = R32(c.esi + 0x5Cu);  // 0031A9CD mov eax, [esi+0x5C]
        Push(c, 0x0u);  // 0031A9D0 push 0x00
        Push(c, c.eax);  // 0031A9D2 push eax
        CallAt(c, 0x000CAFF0, 0x0031A9D8);  // 0031A9D3 call 0x000CAFF0
        c.esp = c.esp + 0x20u;  // 0031A9D8 add esp, 0x20
        c.ecx = c.esp + 0xCu;  // 0031A9DB lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0031A9DF push ecx
        c.ecx = c.esp + 0x30u;  // 0031A9E0 lea ecx, [esp+0x30]
        CallAt(c, 0x00011060, 0x0031A9E9);  // 0031A9E4 call 0x00011060
        c.edx = R32(c.esi + 0x60u);  // 0031A9E9 mov edx, [esi+0x60]
        Push(c, c.ebx);  // 0031A9EC push ebx
        Push(c, c.edx);  // 0031A9ED push edx
        c.eax = c.esp + 0x34u;  // 0031A9EE lea eax, [esp+0x34]
        Push(c, 0x0u);  // 0031A9F2 push 0x00
        Push(c, c.eax);  // 0031A9F4 push eax
        CallAt(c, 0x000635A0, 0x0031A9FA);  // 0031A9F5 call 0x000635A0
        W32(c.esi + 0x64u, c.eax);  // 0031A9FA mov [esi+0x64], eax
        Push(c, c.eax);  // 0031A9FD push eax
        c.esi = c.esi + 0x68u;  // 0031A9FE add esi, 0x68
        Push(c, c.esi);  // 0031AA01 push esi
        CallAt(c, 0x0005DE20, 0x0031AA07);  // 0031AA02 call 0x0005DE20
        c.esp = c.esp + 0x18u;  // 0031AA07 add esp, 0x18
        c.edi = Pop(c);  // 0031AA0A pop edi
        c.ebx = Pop(c);  // 0031AA0B pop ebx
    }
    c.esi = Pop(c);  // 0031AA0C pop esi
    c.esp = c.esp + 0x40u;  // 0031AA0D add esp, 0x40
    return Ret(c);  // 0031AA10 ret
}

// Save_HasEnoughSpace (0031AC60): checks the free blocks against the size a save needs
void Save_HasEnoughSpace(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0031AC60 sub esp, 0x20
    Push(c, c.esi);  // 0031AC63 push esi
    c.eax = c.esp + 0x4u;  // 0031AC64 lea eax, [esp+0x04]
    Push(c, c.edi);  // 0031AC68 push edi
    Push(c, c.eax);  // 0031AC69 push eax
    CallAt(c, 0x000D1B40, 0x0031AC6F);  // 0031AC6A call 0x000D1B40
    Push(c, 0x400u);  // 0031AC6F push 0x400
    c.edi = c.eax;  // 0031AC74 mov edi, eax
    CallAt(c, 0x000D1E10, 0x0031AC7B);  // 0031AC76 call 0x000D1E10
    c.esi = c.eax;  // 0031AC7B mov esi, eax
    c.esi = c.esi << 2u;  // 0031AC7D shl esi, 0x02
    CallAt(c, 0x000D1EC0, 0x0031AC85);  // 0031AC80 call 0x000D1EC0
    c.esi = c.esi + c.eax * 2;  // 0031AC85 lea esi, [esi+eax*2]
    CallAt(c, 0x000D1EC0, 0x0031AC8D);  // 0031AC88 call 0x000D1EC0
    c.ecx = c.eax + c.esi * 1;  // 0031AC8D lea ecx, [eax+esi*1]
    c.eax = c.ecx + c.eax * 4;  // 0031AC90 lea eax, [ecx+eax*4]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0031AC93 cdq
    Push(c, c.edx);  // 0031AC94 push edx
    Push(c, c.eax);  // 0031AC95 push eax
    CallAt(c, 0x000D1610, 0x0031AC9B);  // 0031AC96 call 0x000D1610
    c.edx = R32(c.esp + 0x1Cu);  // 0031AC9B mov edx, [esp+0x1C]
    c.esi = c.eax;  // 0031AC9F mov esi, eax
    c.eax = R32(c.esp + 0x18u);  // 0031ACA1 mov eax, [esp+0x18]
    Push(c, c.edx);  // 0031ACA5 push edx
    Push(c, c.eax);  // 0031ACA6 push eax
    CallAt(c, 0x000D1610, 0x0031ACAC);  // 0031ACA7 call 0x000D1610
    c.esp = c.esp + 0x18u;  // 0031ACAC add esp, 0x18
    if (c.edi != 0) goto loc_0031ACBF;  // 0031ACB1 jnz 0x0031ACBF
    if (int32_t(c.esi) > int32_t(c.eax)) goto loc_0031ACC4;  // 0031ACB5 jnle 0x0031ACC4
loc_0031ACB7:
    c.edi = Pop(c);  // 0031ACB7 pop edi
    SetLow8(c.eax, 0x1u);  // 0031ACB8 mov al, 0x01
    c.esi = Pop(c);  // 0031ACBA pop esi
    c.esp = c.esp + 0x20u;  // 0031ACBB add esp, 0x20
    return Ret(c);  // 0031ACBE ret
loc_0031ACBF:
    if (c.edi == 0xFFFFFFF6u) goto loc_0031ACB7;  // 0031ACC2 jz 0x0031ACB7
loc_0031ACC4:
    c.edi = Pop(c);  // 0031ACC4 pop edi
    SetLow8(c.eax, 0u);  // 0031ACC5 xor al, al
    c.esi = Pop(c);  // 0031ACC7 pop esi
    c.esp = c.esp + 0x20u;  // 0031ACC8 add esp, 0x20
    return Ret(c);  // 0031ACCB ret
}

// Save_SetupRequest (0031ACF0): fills the save request with the four save files
void Save_SetupRequest(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10Cu;  // 0031ACF0 sub esp, 0x10C
    Push(c, c.ebx);  // 0031ACF6 push ebx
    Push(c, c.ebp);  // 0031ACF7 push ebp
    Push(c, c.esi);  // 0031ACF8 push esi
    c.esi = c.eax;  // 0031ACF9 mov esi, eax
    Push(c, c.edi);  // 0031ACFB push edi
    c.ecx = c.esi + 0x4u;  // 0031ACFC lea ecx, [esi+0x04]
    Push(c, 0x82AAECu);  // 0031ACFF push 0x82AAEC
    W32(c.esp + 0x1Cu, c.ecx);  // 0031AD04 mov [esp+0x1C], ecx
    CallAt(c, 0x000D0D10, 0x0031AD0D);  // 0031AD08 call 0x000D0D10
    Push(c, 0x400u);  // 0031AD0D push 0x400
    CallAt(c, 0x000D1E10, 0x0031AD17);  // 0031AD12 call 0x000D1E10
    c.esp = c.esp + 0x4u;  // 0031AD17 add esp, 0x04
    Push(c, 0x82AAECu);  // 0031AD1A push 0x82AAEC
    c.ebp = c.eax;  // 0031AD1F mov ebp, eax
    CallAt(c, 0x000D0C80, 0x0031AD26);  // 0031AD21 call 0x000D0C80
    Push(c, c.eax);  // 0031AD26 push eax
    c.ecx = c.esp + 0x18u;  // 0031AD27 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0031AD30);  // 0031AD2B call 0x0011EB50
    Push(c, c.eax);  // 0031AD30 push eax
    c.eax = c.esp + 0x1Cu;  // 0031AD31 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0031AD35 push eax
    CallAt(c, 0x0011EEC0, 0x0031AD3B);  // 0031AD36 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 0031AD3B add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0031AD3E lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0031AD47);  // 0031AD42 call 0x0011D640
    c.ebx = 0u;  // 0031AD47 xor ebx, ebx
    W32(c.esi + 0x11E7u, c.ebx);  // 0031AD49 mov [esi+0x11E7], ebx
    c.esi = c.esi + 0x11C0u;  // 0031AD4F add esi, 0x11C0
    W32(c.esp + 0x10u, c.esi);  // 0031AD55 mov [esp+0x10], esi
    goto loc_0031AD60;  // 0031AD59 jmp 0x0031AD60
loc_0031AD5B:
    c.esi = R32(c.esp + 0x10u);  // 0031AD5B mov esi, [esp+0x10]
loc_0031AD60:
    if (R32(c.esi) == 0x0u) {  // 0031AD63 jnz 0x0031AD72
        Push(c, c.ebp);  // 0031AD65 push ebp
        Push(c, 0x20u);  // 0031AD66 push 0x20
        CallAt(c, 0x00042C50, 0x0031AD6D);  // 0031AD68 call 0x00042C50
        c.esp = c.esp + 0x8u;  // 0031AD6D add esp, 0x08
        W32(c.esi, c.eax);  // 0031AD70 mov [esi], eax
    }
    c.edi = R32(c.esi);  // 0031AD72 mov edi, [esi]
    c.ecx = c.ebp;  // 0031AD74 mov ecx, ebp
    c.edx = c.ecx;  // 0031AD76 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0031AD78 shr ecx, 0x02
    c.eax = 0u;  // 0031AD7B xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 0031AD7D rep stosd
    c.ecx = c.edx;  // 0031AD7F mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0031AD81 and ecx, 0x03
    ua = c.ebx;
    x86_rep_stos(c, kernel::g_base, 1);  // 0031AD86 rep stosb
    c.eax = R32(c.esp + 0x14u);  // 0031AD88 mov eax, [esp+0x14]
    c.edi = R32(c.esi);  // 0031AD8C mov edi, [esi]
    if (int32_t(ua) > 0) {  // 0031AD8E jle 0x0031ADB3
        if (c.eax != 0) {  // 0031AD92 jz 0x0031ADA4
            Push(c, c.ebx);  // 0031AD94 push ebx
            c.eax = c.eax + 0x6u;  // 0031AD95 add eax, 0x06
            Push(c, c.eax);  // 0031AD98 push eax
            Push(c, 0x82AAE4u);  // 0031AD99 push 0x82AAE4
            c.esi = c.esp + 0x28u;  // 0031AD9E lea esi, [esp+0x28]
            goto loc_0031ADCC;  // 0031ADA2 jmp 0x0031ADCC
        }
        Push(c, c.ebx);  // 0031ADA4 push ebx
        c.eax = 0u;  // 0031ADA5 xor eax, eax
        Push(c, c.eax);  // 0031ADA7 push eax
        Push(c, 0x82AAE4u);  // 0031ADA8 push 0x82AAE4
        c.esi = c.esp + 0x28u;  // 0031ADAD lea esi, [esp+0x28]
        goto loc_0031ADCC;  // 0031ADB1 jmp 0x0031ADCC
    }
    if (c.eax != 0) {  // 0031ADB5 jz 0x0031ADBC
        c.eax = c.eax + 0x6u;  // 0031ADB7 add eax, 0x06
        goto loc_0031ADBE;  // 0031ADBA jmp 0x0031ADBE
    }
    c.eax = 0u;  // 0031ADBC xor eax, eax
loc_0031ADBE:
    Push(c, c.ebx);  // 0031ADBE push ebx
    Push(c, c.eax);  // 0031ADBF push eax
    Push(c, 0x82DDD4u);  // 0031ADC0 push 0x82DDD4
    c.esi = c.esp + 0xA8u;  // 0031ADC5 lea esi, [esp+0xA8]
loc_0031ADCC:
    CallAt(c, 0x00013940, 0x0031ADD1);  // 0031ADCC call 0x00013940
    c.ecx = R32(c.esp + 0x24u);  // 0031ADD1 mov ecx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0031ADD5 add esp, 0x0C
    Push(c, c.ebp);  // 0031ADD8 push ebp
    Push(c, c.edi);  // 0031ADD9 push edi
    Push(c, c.eax);  // 0031ADDA push eax
    CallAt(c, 0x000D0D50, 0x0031ADE0);  // 0031ADDB call 0x000D0D50
    c.ecx = R32(c.esp + 0x10u);  // 0031ADE0 mov ecx, [esp+0x10]
    c.ebx = c.ebx + 1u;  // 0031ADE4 inc ebx
    c.ecx = c.ecx + 0x4u;  // 0031ADE5 add ecx, 0x04
    ua = c.ebx; ub = 0x4u;
    W32(c.esp + 0x10u, c.ecx);  // 0031ADEB mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0031AD5B;  // 0031ADEF jl 0x0031AD5B
    c.ecx = c.esp + 0x14u;  // 0031ADF5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0031ADFE);  // 0031ADF9 call 0x0011D640
    c.edi = Pop(c);  // 0031ADFE pop edi
    c.esi = Pop(c);  // 0031ADFF pop esi
    c.ebp = Pop(c);  // 0031AE00 pop ebp
    c.ebx = Pop(c);  // 0031AE01 pop ebx
    c.esp = c.esp + 0x10Cu;  // 0031AE02 add esp, 0x10C
    return Ret(c);  // 0031AE08 ret
}

// ChapterMenu_StopMovieIfIdle (0031B0C0): stops the movie unless one is being kept
void ChapterMenu_StopMovieIfIdle(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 0031B0C0 mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) == 0) {  // 0031B0C7 jnz 0x0031B0D1
        Push(c, 0x0u);  // 0031B0C9 push 0x00
        CallAt(c, 0x00316320, 0x0031B0D0);  // 0031B0CB call 0x00316320
        c.ecx = Pop(c);  // 0031B0D0 pop ecx
    }
    return Ret(c, 0x4);  // 0031B0D1 ret 0x04
}

// ProfileMenu_StopMovieIfIdle (0031B680): stops the movie unless one is being kept
void ProfileMenu_StopMovieIfIdle(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 0031B680 mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) == 0) {  // 0031B687 jnz 0x0031B691
        Push(c, 0x0u);  // 0031B689 push 0x00
        CallAt(c, 0x00316320, 0x0031B690);  // 0031B68B call 0x00316320
        c.ecx = Pop(c);  // 0031B690 pop ecx
    }
    return Ret(c, 0x4);  // 0031B691 ret 0x04
}

// LevelMenu_RestoreSelection (0031B6A0): tail jump to UIMenu_RestoreSelection
void LevelMenu_RestoreSelection(X86Context& c) {
    return Jump(c, 0x00314B20);  // 0031B6A0 jmp 0x00314B20
}

// FE_BonusConceptLoadImage (0031B730): loads the selected concept art image into the menu quad
void FE_BonusConceptLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031B730 sub esp, 0x40
    Push(c, c.ebx);  // 0031B733 push ebx
    Push(c, c.esi);  // 0031B734 push esi
    c.esi = c.eax;  // 0031B735 mov esi, eax
    c.eax = R32(c.esi + 0xC8u);  // 0031B737 mov eax, [esi+0xC8]
    if (c.eax != 0) {  // 0031B73F jz 0x0031B746
        CallAt(c, 0x0030DAA0, 0x0031B746);  // 0031B741 call 0x0030DAA0
    }
    CallAt(c, 0x00312AD0, 0x0031B74B);  // 0031B746 call 0x00312AD0
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B74B movsx eax, word ptr [esi+0x22]
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0xC0u)));  // 0031B74F mov bl, byte ptr [esi+0xC0]
    c.ecx = c.eax + 0x1u;  // 0031B755 lea ecx, [eax+0x01]
    c.eax = R32(c.esi + c.eax * 4 + 0x8Cu);  // 0031B758 mov eax, [esi+eax*4+0x8C]
    c.edx = 0u;  // 0031B75F xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x7u)) ? 1u : 0u);  // 0031B764 setnle dl
    Push(c, c.eax);  // 0031B767 push eax
    Push(c, c.ecx);  // 0031B768 push ecx
    c.ecx = c.esp + 0x10u;  // 0031B769 lea ecx, [esp+0x10]
    c.edx = c.edx + 1u;  // 0031B76D inc edx
    ua = (c.ebx & 0xFF);
    Push(c, c.edx);  // 0031B770 push edx
    if (ua != 0) {  // 0031B771 jz 0x0031B77A
        Push(c, 0x82B28Cu);  // 0031B773 push 0x82B28C
        goto loc_0031B77F;  // 0031B778 jmp 0x0031B77F
    }
    Push(c, 0x82B270u);  // 0031B77A push 0x82B270
loc_0031B77F:
    Push(c, c.ecx);  // 0031B77F push ecx
    CallAt(c, 0x001EE901, 0x0031B785);  // 0031B780 call 0x001EE901
    c.eax = R32(0x95F6F4u);  // 0031B785 mov eax, [0x0095F6F4]
    c.esp = c.esp + 0x14u;  // 0031B78A add esp, 0x14
    c.edx = c.esp + 0x8u;  // 0031B78D lea edx, [esp+0x08]
    Push(c, c.edx);  // 0031B791 push edx
    Push(c, c.eax);  // 0031B792 push eax
    CallAt(c, 0x000C9D40, 0x0031B798);  // 0031B793 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031B798 add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0xC4u, c.eax);  // 0031B79E mov [esi+0xC4], eax
    if (ua == ub) goto loc_0031B875;  // 0031B7A4 jz 0x0031B875
    Push(c, c.edi);  // 0031B7AA push edi
    Push(c, c.eax);  // 0031B7AB push eax
    CallAt(c, 0x000C9D10, 0x0031B7B1);  // 0031B7AC call 0x000C9D10
    c.ebx = c.eax;  // 0031B7B1 mov ebx, eax
    Push(c, 0x30000u);  // 0031B7B3 push 0x30000
    c.edi = c.ebx + 0x7FFFu;  // 0031B7B8 lea edi, [ebx+0x7FFF]
    c.edi = c.edi & 0xFFFF8000u;  // 0031B7BE and edi, 0xFFFF8000
    Push(c, 0x80u);  // 0031B7C4 push 0x80
    Push(c, c.edi);  // 0031B7C9 push edi
    CallAt(c, 0x00093950, 0x0031B7CF);  // 0031B7CA call 0x00093950
    c.ecx = R32(c.esi + 0xC4u);  // 0031B7CF mov ecx, [esi+0xC4]
    Push(c, c.edi);  // 0031B7D5 push edi
    Push(c, c.eax);  // 0031B7D6 push eax
    Push(c, 0x0u);  // 0031B7D7 push 0x00
    Push(c, c.ecx);  // 0031B7D9 push ecx
    W32(c.esi + 0xC8u, c.eax);  // 0031B7DA mov [esi+0xC8], eax
    CallAt(c, 0x000CAFF0, 0x0031B7E5);  // 0031B7E0 call 0x000CAFF0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031B7E5 mov al, byte ptr [esi+0xC0]
    c.esp = c.esp + 0x20u;  // 0031B7EB add esp, 0x20
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031B7F0 pop edi
    c.ecx = c.esp + 0x28u;  // 0031B7F1 lea ecx, [esp+0x28]
    if (ua != 0) {  // 0031B7F5 jz 0x0031B812
        Push(c, 0x82B264u);  // 0031B7F7 push 0x82B264
        CallAt(c, 0x00011060, 0x0031B801);  // 0031B7FC call 0x00011060
        c.edx = R32(c.esi + 0xC8u);  // 0031B801 mov edx, [esi+0xC8]
        Push(c, c.ebx);  // 0031B807 push ebx
        Push(c, c.edx);  // 0031B808 push edx
        Push(c, 0x0u);  // 0031B809 push 0x00
        c.eax = c.esp + 0x34u;  // 0031B80B lea eax, [esp+0x34]
        Push(c, c.eax);  // 0031B80F push eax
        goto loc_0031B82B;  // 0031B810 jmp 0x0031B82B
    }
    Push(c, 0x82B25Cu);  // 0031B812 push 0x82B25C
    CallAt(c, 0x00011060, 0x0031B81C);  // 0031B817 call 0x00011060
    c.ecx = R32(c.esi + 0xC8u);  // 0031B81C mov ecx, [esi+0xC8]
    Push(c, c.ebx);  // 0031B822 push ebx
    Push(c, c.ecx);  // 0031B823 push ecx
    Push(c, 0x0u);  // 0031B824 push 0x00
    c.edx = c.esp + 0x34u;  // 0031B826 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0031B82A push edx
loc_0031B82B:
    CallAt(c, 0x000635A0, 0x0031B830);  // 0031B82B call 0x000635A0
    W32(c.esi + 0xCCu, c.eax);  // 0031B830 mov [esi+0xCC], eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031B836 mov al, byte ptr [esi+0xC0]
    c.esp = c.esp + 0x10u;  // 0031B83C add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0031B841 jz 0x0031B85F
        c.eax = R32(c.esi + 0xCCu);  // 0031B843 mov eax, [esi+0xCC]
        Push(c, c.eax);  // 0031B849 push eax
        c.esi = c.esi + 0x134u;  // 0031B84A add esi, 0x134
        Push(c, c.esi);  // 0031B850 push esi
        CallAt(c, 0x0005DE20, 0x0031B856);  // 0031B851 call 0x0005DE20
        c.esp = c.esp + 0x8u;  // 0031B856 add esp, 0x08
        c.esi = Pop(c);  // 0031B859 pop esi
        c.ebx = Pop(c);  // 0031B85A pop ebx
        c.esp = c.esp + 0x40u;  // 0031B85B add esp, 0x40
        return Ret(c);  // 0031B85E ret
    }
    c.ecx = R32(c.esi + 0xCCu);  // 0031B85F mov ecx, [esi+0xCC]
    Push(c, c.ecx);  // 0031B865 push ecx
    c.esi = c.esi + 0xD0u;  // 0031B866 add esi, 0xD0
    Push(c, c.esi);  // 0031B86C push esi
    CallAt(c, 0x0005DE20, 0x0031B872);  // 0031B86D call 0x0005DE20
    c.esp = c.esp + 0x8u;  // 0031B872 add esp, 0x08
loc_0031B875:
    c.esi = Pop(c);  // 0031B875 pop esi
    c.ebx = Pop(c);  // 0031B876 pop ebx
    c.esp = c.esp + 0x40u;  // 0031B877 add esp, 0x40
    return Ret(c);  // 0031B87A ret
}

// FE_BonusWeaponLoadImage (0031CD50): loads the selected weapon image into the menu quad
void FE_BonusWeaponLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031CD50 sub esp, 0x40
    Push(c, c.ebx);  // 0031CD53 push ebx
    Push(c, c.esi);  // 0031CD54 push esi
    c.esi = c.eax;  // 0031CD55 mov esi, eax
    c.eax = R32(c.esi + 0xB4u);  // 0031CD57 mov eax, [esi+0xB4]
    if (c.eax != 0) {  // 0031CD5F jz 0x0031CD66
        CallAt(c, 0x0030DB60, 0x0031CD66);  // 0031CD61 call 0x0030DB60
    }
    CallAt(c, 0x0031CC30, 0x0031CD6B);  // 0031CD66 call 0x0031CC30
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031CD6B movsx ecx, word ptr [esi+0x22]
    c.eax = c.ecx + 0x1u;  // 0031CD6F lea eax, [ecx+0x01]
    if (int32_t(c.eax) <= int32_t(0x2u)) {  // 0031CD75 jnle 0x0031CD7E
        c.edx = 0x1u;  // 0031CD77 mov edx, 0x01
        goto loc_0031CD89;  // 0031CD7C jmp 0x0031CD89
    }
    c.edx = 0u;  // 0031CD7E xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x5u)) ? 1u : 0u);  // 0031CD83 setnle dl
    c.edx = c.edx + 0x2u;  // 0031CD86 add edx, 0x02
loc_0031CD89:
    c.ecx = R32(c.esi + c.ecx * 4 + 0x84u);  // 0031CD89 mov ecx, [esi+ecx*4+0x84]
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0xACu)));  // 0031CD90 mov bl, byte ptr [esi+0xAC]
    ua = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 0031CD98 push ecx
    Push(c, c.eax);  // 0031CD99 push eax
    Push(c, c.edx);  // 0031CD9A push edx
    c.edx = c.esp + 0x14u;  // 0031CD9B lea edx, [esp+0x14]
    if (ua != 0) {  // 0031CD9F jz 0x0031CDA8
        Push(c, 0x82B5B4u);  // 0031CDA1 push 0x82B5B4
        goto loc_0031CDAD;  // 0031CDA6 jmp 0x0031CDAD
    }
    Push(c, 0x82B598u);  // 0031CDA8 push 0x82B598
loc_0031CDAD:
    Push(c, c.edx);  // 0031CDAD push edx
    CallAt(c, 0x001EE901, 0x0031CDB3);  // 0031CDAE call 0x001EE901
    c.ecx = R32(0x95F6F4u);  // 0031CDB3 mov ecx, [0x0095F6F4]
    c.esp = c.esp + 0x14u;  // 0031CDB9 add esp, 0x14
    c.eax = c.esp + 0x8u;  // 0031CDBC lea eax, [esp+0x08]
    Push(c, c.eax);  // 0031CDC0 push eax
    Push(c, c.ecx);  // 0031CDC1 push ecx
    CallAt(c, 0x000C9D40, 0x0031CDC7);  // 0031CDC2 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031CDC7 add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0xB0u, c.eax);  // 0031CDCD mov [esi+0xB0], eax
    if (ua == ub) goto loc_0031CEA4;  // 0031CDD3 jz 0x0031CEA4
    Push(c, c.edi);  // 0031CDD9 push edi
    Push(c, c.eax);  // 0031CDDA push eax
    CallAt(c, 0x000C9D10, 0x0031CDE0);  // 0031CDDB call 0x000C9D10
    c.ebx = c.eax;  // 0031CDE0 mov ebx, eax
    Push(c, 0x30000u);  // 0031CDE2 push 0x30000
    c.edi = c.ebx + 0x7FFFu;  // 0031CDE7 lea edi, [ebx+0x7FFF]
    c.edi = c.edi & 0xFFFF8000u;  // 0031CDED and edi, 0xFFFF8000
    Push(c, 0x80u);  // 0031CDF3 push 0x80
    Push(c, c.edi);  // 0031CDF8 push edi
    CallAt(c, 0x00093950, 0x0031CDFE);  // 0031CDF9 call 0x00093950
    c.edx = R32(c.esi + 0xB0u);  // 0031CDFE mov edx, [esi+0xB0]
    Push(c, c.edi);  // 0031CE04 push edi
    Push(c, c.eax);  // 0031CE05 push eax
    Push(c, 0x0u);  // 0031CE06 push 0x00
    Push(c, c.edx);  // 0031CE08 push edx
    W32(c.esi + 0xB4u, c.eax);  // 0031CE09 mov [esi+0xB4], eax
    CallAt(c, 0x000CAFF0, 0x0031CE14);  // 0031CE0F call 0x000CAFF0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031CE14 mov al, byte ptr [esi+0xAC]
    c.esp = c.esp + 0x20u;  // 0031CE1A add esp, 0x20
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031CE1F pop edi
    c.ecx = c.esp + 0x28u;  // 0031CE20 lea ecx, [esp+0x28]
    if (ua != 0) {  // 0031CE24 jz 0x0031CE41
        Push(c, 0x82B588u);  // 0031CE26 push 0x82B588
        CallAt(c, 0x00011060, 0x0031CE30);  // 0031CE2B call 0x00011060
        c.eax = R32(c.esi + 0xB4u);  // 0031CE30 mov eax, [esi+0xB4]
        Push(c, c.ebx);  // 0031CE36 push ebx
        Push(c, c.eax);  // 0031CE37 push eax
        Push(c, 0x0u);  // 0031CE38 push 0x00
        c.ecx = c.esp + 0x34u;  // 0031CE3A lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0031CE3E push ecx
        goto loc_0031CE5A;  // 0031CE3F jmp 0x0031CE5A
    }
    Push(c, 0x82B57Cu);  // 0031CE41 push 0x82B57C
    CallAt(c, 0x00011060, 0x0031CE4B);  // 0031CE46 call 0x00011060
    c.edx = R32(c.esi + 0xB4u);  // 0031CE4B mov edx, [esi+0xB4]
    Push(c, c.ebx);  // 0031CE51 push ebx
    Push(c, c.edx);  // 0031CE52 push edx
    Push(c, 0x0u);  // 0031CE53 push 0x00
    c.eax = c.esp + 0x34u;  // 0031CE55 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0031CE59 push eax
loc_0031CE5A:
    CallAt(c, 0x000635A0, 0x0031CE5F);  // 0031CE5A call 0x000635A0
    W32(c.esi + 0xB8u, c.eax);  // 0031CE5F mov [esi+0xB8], eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031CE65 mov al, byte ptr [esi+0xAC]
    c.esp = c.esp + 0x10u;  // 0031CE6B add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0031CE70 jz 0x0031CE8E
        c.ecx = R32(c.esi + 0xB8u);  // 0031CE72 mov ecx, [esi+0xB8]
        Push(c, c.ecx);  // 0031CE78 push ecx
        c.esi = c.esi + 0x120u;  // 0031CE79 add esi, 0x120
        Push(c, c.esi);  // 0031CE7F push esi
        CallAt(c, 0x0005DE20, 0x0031CE85);  // 0031CE80 call 0x0005DE20
        c.esp = c.esp + 0x8u;  // 0031CE85 add esp, 0x08
        c.esi = Pop(c);  // 0031CE88 pop esi
        c.ebx = Pop(c);  // 0031CE89 pop ebx
        c.esp = c.esp + 0x40u;  // 0031CE8A add esp, 0x40
        return Ret(c);  // 0031CE8D ret
    }
    c.edx = R32(c.esi + 0xB8u);  // 0031CE8E mov edx, [esi+0xB8]
    Push(c, c.edx);  // 0031CE94 push edx
    c.esi = c.esi + 0xBCu;  // 0031CE95 add esi, 0xBC
    Push(c, c.esi);  // 0031CE9B push esi
    CallAt(c, 0x0005DE20, 0x0031CEA1);  // 0031CE9C call 0x0005DE20
    c.esp = c.esp + 0x8u;  // 0031CEA1 add esp, 0x08
loc_0031CEA4:
    c.esi = Pop(c);  // 0031CEA4 pop esi
    c.ebx = Pop(c);  // 0031CEA5 pop ebx
    c.esp = c.esp + 0x40u;  // 0031CEA6 add esp, 0x40
    return Ret(c);  // 0031CEA9 ret
}

// FE_BonusCharacterLoadImage (0031D5B0): loads the selected character image into the menu quad
void FE_BonusCharacterLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031D5B0 sub esp, 0x40
    Push(c, c.esi);  // 0031D5B3 push esi
    c.esi = c.eax;  // 0031D5B4 mov esi, eax
    c.eax = R32(c.esi + 0x78u);  // 0031D5B6 mov eax, [esi+0x78]
    if (c.eax == 0) goto loc_0031D5FA;  // 0031D5BB jz 0x0031D5FA
    CallAt(c, 0x00064660, 0x0031D5C2);  // 0031D5BD call 0x00064660
    c.eax = R32(c.esi + 0x7Cu);  // 0031D5C2 mov eax, [esi+0x7C]
    if (c.eax != 0) {  // 0031D5C7 jz 0x0031D5D2
        Push(c, c.eax);  // 0031D5C9 push eax
        CallAt(c, 0x00063630, 0x0031D5CF);  // 0031D5CA call 0x00063630
        c.esp = c.esp + 0x4u;  // 0031D5CF add esp, 0x04
    }
    c.eax = R32(c.esi + 0x74u);  // 0031D5D2 mov eax, [esi+0x74]
    if (c.eax == 0xFFFFFFFFu) goto loc_0031D5F3;  // 0031D5D8 jz 0x0031D5F3
    Push(c, c.eax);  // 0031D5DA push eax
    CallAt(c, 0x000CAC90, 0x0031D5E0);  // 0031D5DB call 0x000CAC90
    c.eax = R32(c.esi + 0x78u);  // 0031D5E0 mov eax, [esi+0x78]
    c.esp = c.esp + 0x4u;  // 0031D5E3 add esp, 0x04
    if (c.eax == 0) goto loc_0031D5F3;  // 0031D5E8 jz 0x0031D5F3
    Push(c, c.eax);  // 0031D5EA push eax
    CallAt(c, 0x000939B0, 0x0031D5F0);  // 0031D5EB call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0031D5F0 add esp, 0x04
loc_0031D5F3:
    W32(c.esi + 0x78u, 0x0u);  // 0031D5F3 mov dword ptr [esi+0x78], 0x00
loc_0031D5FA:
    CallAt(c, 0x0030DBC0, 0x0031D5FF);  // 0031D5FA call 0x0030DBC0
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031D5FF movsx eax, word ptr [esi+0x22]
    c.eax = c.eax + 1u;  // 0031D603 inc eax
    Push(c, c.eax);  // 0031D604 push eax
    c.ecx = c.esp + 0x8u;  // 0031D605 lea ecx, [esp+0x08]
    Push(c, 0x82B7D0u);  // 0031D609 push 0x82B7D0
    Push(c, c.ecx);  // 0031D60E push ecx
    CallAt(c, 0x001EE901, 0x0031D614);  // 0031D60F call 0x001EE901
    c.eax = R32(0x95F6F4u);  // 0031D614 mov eax, [0x0095F6F4]
    c.edx = c.esp + 0x10u;  // 0031D619 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0031D61D push edx
    Push(c, c.eax);  // 0031D61E push eax
    CallAt(c, 0x000C9D40, 0x0031D624);  // 0031D61F call 0x000C9D40
    c.esp = c.esp + 0x14u;  // 0031D624 add esp, 0x14
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x74u, c.eax);  // 0031D62A mov [esi+0x74], eax
    if (ua != ub) {  // 0031D62D jz 0x0031D69C
        Push(c, c.ebx);  // 0031D62F push ebx
        Push(c, c.edi);  // 0031D630 push edi
        Push(c, c.eax);  // 0031D631 push eax
        CallAt(c, 0x000C9D10, 0x0031D637);  // 0031D632 call 0x000C9D10
        c.ebx = c.eax;  // 0031D637 mov ebx, eax
        Push(c, 0x30000u);  // 0031D639 push 0x30000
        c.edi = c.ebx + 0x7FFFu;  // 0031D63E lea edi, [ebx+0x7FFF]
        c.edi = c.edi & 0xFFFF8000u;  // 0031D644 and edi, 0xFFFF8000
        Push(c, 0x80u);  // 0031D64A push 0x80
        Push(c, c.edi);  // 0031D64F push edi
        CallAt(c, 0x00093950, 0x0031D655);  // 0031D650 call 0x00093950
        c.ecx = R32(c.esi + 0x74u);  // 0031D655 mov ecx, [esi+0x74]
        Push(c, c.edi);  // 0031D658 push edi
        Push(c, c.eax);  // 0031D659 push eax
        Push(c, 0x0u);  // 0031D65A push 0x00
        Push(c, c.ecx);  // 0031D65C push ecx
        W32(c.esi + 0x78u, c.eax);  // 0031D65D mov [esi+0x78], eax
        CallAt(c, 0x000CAFF0, 0x0031D665);  // 0031D660 call 0x000CAFF0
        c.esp = c.esp + 0x20u;  // 0031D665 add esp, 0x20
        Push(c, 0x82B7C8u);  // 0031D668 push 0x82B7C8
        c.ecx = c.esp + 0x30u;  // 0031D66D lea ecx, [esp+0x30]
        CallAt(c, 0x00011060, 0x0031D676);  // 0031D671 call 0x00011060
        c.edx = R32(c.esi + 0x78u);  // 0031D676 mov edx, [esi+0x78]
        Push(c, c.ebx);  // 0031D679 push ebx
        Push(c, c.edx);  // 0031D67A push edx
        c.eax = c.esp + 0x34u;  // 0031D67B lea eax, [esp+0x34]
        Push(c, 0x0u);  // 0031D67F push 0x00
        Push(c, c.eax);  // 0031D681 push eax
        CallAt(c, 0x000635A0, 0x0031D687);  // 0031D682 call 0x000635A0
        W32(c.esi + 0x7Cu, c.eax);  // 0031D687 mov [esi+0x7C], eax
        Push(c, c.eax);  // 0031D68A push eax
        c.esi = c.esi + 0x80u;  // 0031D68B add esi, 0x80
        Push(c, c.esi);  // 0031D691 push esi
        CallAt(c, 0x0005DE20, 0x0031D697);  // 0031D692 call 0x0005DE20
        c.esp = c.esp + 0x18u;  // 0031D697 add esp, 0x18
        c.edi = Pop(c);  // 0031D69A pop edi
        c.ebx = Pop(c);  // 0031D69B pop ebx
    }
    c.esi = Pop(c);  // 0031D69C pop esi
    c.esp = c.esp + 0x40u;  // 0031D69D add esp, 0x40
    return Ret(c);  // 0031D6A0 ret
}

// FE_BonusMainLoadImage (0031D9D0): loads the selected bonus materials image into the menu quad
void FE_BonusMainLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031D9D0 sub esp, 0x40
    Push(c, c.esi);  // 0031D9D3 push esi
    c.esi = c.eax;  // 0031D9D4 mov esi, eax
    c.eax = R32(c.esi + 0x8Cu);  // 0031D9D6 mov eax, [esi+0x8C]
    if (c.eax != 0) {  // 0031D9DE jz 0x0031D9E5
        CallAt(c, 0x0030DCC0, 0x0031D9E5);  // 0031D9E0 call 0x0030DCC0
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031D9E5 mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) != 0x1u) goto loc_0031DA55;  // 0031D9ED jnz 0x0031DA55
    c.ecx = R32(0x95F5DCu);  // 0031D9EF mov ecx, [0x0095F5DC]
    if (c.ecx == 0) {  // 0031D9F7 jnz 0x0031DA02
        SetLow8(c.eax, uint32_t(R8(0x95EE00u)));  // 0031D9F9 mov al, byte ptr [0x0095EE00]
        if ((c.eax & 0xFF) == 0) goto loc_0031DA23;  // 0031DA00 jz 0x0031DA23
    }
    ua = c.ecx; ub = 0x1u;
    c.eax = 0x2u;  // 0031DA05 mov eax, 0x02
    if (ua == ub) {  // 0031DA0A jnz 0x0031DA11
        c.eax = 0x3u;  // 0031DA0C mov eax, 0x03
    }
    c.ecx = R32(c.esi + 0x7Cu);  // 0031DA11 mov ecx, [esi+0x7C]
    c.ecx = c.ecx + c.eax;  // 0031DA14 add ecx, eax
    Push(c, c.ecx);  // 0031DA16 push ecx
    Push(c, 0x82B9DCu);  // 0031DA17 push 0x82B9DC
    c.edx = c.esp + 0xCu;  // 0031DA1C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0031DA20 push edx
    goto loc_0031DA64;  // 0031DA21 jmp 0x0031DA64
loc_0031DA23:
    c.eax = R32(c.esi + 0x7Cu);  // 0031DA23 mov eax, [esi+0x7C]
    c.eax = c.eax + 1u;  // 0031DA26 inc eax
    if (c.eax == 0x1u) {  // 0031DA2A jnz 0x0031DA3E
        c.eax = 0x2u;  // 0031DA2C mov eax, 0x02
        Push(c, c.eax);  // 0031DA31 push eax
        Push(c, 0x82B9DCu);  // 0031DA32 push 0x82B9DC
        c.eax = c.esp + 0xCu;  // 0031DA37 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0031DA3B push eax
        goto loc_0031DA64;  // 0031DA3C jmp 0x0031DA64
    }
    if (c.eax == 0x2u) {  // 0031DA41 jnz 0x0031DA48
        c.eax = 0x1u;  // 0031DA43 mov eax, 0x01
    }
    Push(c, c.eax);  // 0031DA48 push eax
    Push(c, 0x82B9DCu);  // 0031DA49 push 0x82B9DC
    c.eax = c.esp + 0xCu;  // 0031DA4E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0031DA52 push eax
    goto loc_0031DA64;  // 0031DA53 jmp 0x0031DA64
loc_0031DA55:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031DA55 movsx eax, ax
    c.eax = c.eax + 1u;  // 0031DA58 inc eax
    Push(c, c.eax);  // 0031DA59 push eax
    Push(c, 0x82B9C4u);  // 0031DA5A push 0x82B9C4
    c.ecx = c.esp + 0xCu;  // 0031DA5F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0031DA63 push ecx
loc_0031DA64:
    CallAt(c, 0x001EE901, 0x0031DA69);  // 0031DA64 call 0x001EE901
    c.eax = R32(0x95F6F4u);  // 0031DA69 mov eax, [0x0095F6F4]
    c.esp = c.esp + 0xCu;  // 0031DA6E add esp, 0x0C
    c.edx = c.esp + 0x4u;  // 0031DA71 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0031DA75 push edx
    Push(c, c.eax);  // 0031DA76 push eax
    CallAt(c, 0x000C9D40, 0x0031DA7C);  // 0031DA77 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031DA7C add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x88u, c.eax);  // 0031DA82 mov [esi+0x88], eax
    if (ua != ub) {  // 0031DA88 jz 0x0031DB03
        Push(c, c.ebx);  // 0031DA8A push ebx
        Push(c, c.edi);  // 0031DA8B push edi
        Push(c, c.eax);  // 0031DA8C push eax
        CallAt(c, 0x000C9D10, 0x0031DA92);  // 0031DA8D call 0x000C9D10
        c.ebx = c.eax;  // 0031DA92 mov ebx, eax
        Push(c, 0x30000u);  // 0031DA94 push 0x30000
        c.edi = c.ebx + 0x7FFFu;  // 0031DA99 lea edi, [ebx+0x7FFF]
        c.edi = c.edi & 0xFFFF8000u;  // 0031DA9F and edi, 0xFFFF8000
        Push(c, 0x80u);  // 0031DAA5 push 0x80
        Push(c, c.edi);  // 0031DAAA push edi
        CallAt(c, 0x00093950, 0x0031DAB0);  // 0031DAAB call 0x00093950
        c.ecx = R32(c.esi + 0x88u);  // 0031DAB0 mov ecx, [esi+0x88]
        Push(c, c.edi);  // 0031DAB6 push edi
        Push(c, c.eax);  // 0031DAB7 push eax
        Push(c, 0x0u);  // 0031DAB8 push 0x00
        Push(c, c.ecx);  // 0031DABA push ecx
        W32(c.esi + 0x8Cu, c.eax);  // 0031DABB mov [esi+0x8C], eax
        CallAt(c, 0x000CAFF0, 0x0031DAC6);  // 0031DAC1 call 0x000CAFF0
        c.esp = c.esp + 0x20u;  // 0031DAC6 add esp, 0x20
        Push(c, 0x82B9BCu);  // 0031DAC9 push 0x82B9BC
        c.ecx = c.esp + 0x30u;  // 0031DACE lea ecx, [esp+0x30]
        CallAt(c, 0x00011060, 0x0031DAD7);  // 0031DAD2 call 0x00011060
        c.edx = R32(c.esi + 0x8Cu);  // 0031DAD7 mov edx, [esi+0x8C]
        Push(c, c.ebx);  // 0031DADD push ebx
        Push(c, c.edx);  // 0031DADE push edx
        c.eax = c.esp + 0x34u;  // 0031DADF lea eax, [esp+0x34]
        Push(c, 0x0u);  // 0031DAE3 push 0x00
        Push(c, c.eax);  // 0031DAE5 push eax
        CallAt(c, 0x000635A0, 0x0031DAEB);  // 0031DAE6 call 0x000635A0
        W32(c.esi + 0x90u, c.eax);  // 0031DAEB mov [esi+0x90], eax
        Push(c, c.eax);  // 0031DAF1 push eax
        c.esi = c.esi + 0x94u;  // 0031DAF2 add esi, 0x94
        Push(c, c.esi);  // 0031DAF8 push esi
        CallAt(c, 0x0005DE20, 0x0031DAFE);  // 0031DAF9 call 0x0005DE20
        c.esp = c.esp + 0x18u;  // 0031DAFE add esp, 0x18
        c.edi = Pop(c);  // 0031DB01 pop edi
        c.ebx = Pop(c);  // 0031DB02 pop ebx
    }
    c.esi = Pop(c);  // 0031DB03 pop esi
    c.esp = c.esp + 0x40u;  // 0031DB04 add esp, 0x40
    return Ret(c);  // 0031DB07 ret
}

// UIText_MoveLinesBy (00320510): moves every text line by an offset
void UIText_MoveLinesBy(X86Context& c) {
    c.eax = R32(c.ecx + 0x78u);  // 00320510 mov eax, [ecx+0x78]
    c.edx = 0u;  // 00320513 xor edx, edx
    if (int32_t(c.eax) <= 0) goto loc_0032056A;  // 00320517 jle 0x0032056A
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00320519 movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0032051F movss xmm1, dword ptr [esp+0x04]
    Push(c, c.esi);  // 00320525 push esi
    Push(c, c.edi);  // 00320526 push edi
    c.esi = 0u;  // 00320527 xor esi, esi
    c.esp = c.esp;  // 00320529 lea esp, [esp]
loc_00320530:
    c.eax = R32(c.ecx + 0x80u);  // 00320530 mov eax, [ecx+0x80]
    LoadSS(c, 2, R32(c.esi + c.eax * 1 + 0x4u));  // 00320536 movss xmm2, dword ptr [esi+eax*1+0x04]
    c.edi = R32(c.esi + c.eax * 1 + 0xCu);  // 0032053C mov edi, [esi+eax*1+0x0C]
    c.eax = c.esi + c.eax * 1 + 0x4u;  // 00320540 lea eax, [esi+eax*1+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 00320544 addss xmm2, xmm1
    W32(c.eax, c.xmm[2].u[0]);  // 00320548 movss [eax], xmm2
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0032054C movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00320551 addss xmm2, xmm0
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 00320555 movss [eax+0x04], xmm2
    W32(c.eax + 0x8u, c.edi);  // 0032055A mov [eax+0x08], edi
    c.eax = R32(c.ecx + 0x78u);  // 0032055D mov eax, [ecx+0x78]
    c.edx = c.edx + 1u;  // 00320560 inc edx
    c.esi = c.esi + 0x20u;  // 00320561 add esi, 0x20
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00320530;  // 00320566 jl 0x00320530
    c.edi = Pop(c);  // 00320568 pop edi
    c.esi = Pop(c);  // 00320569 pop esi
loc_0032056A:
    return Ret(c, 0x8);  // 0032056A ret 0x08
}

// UIText_SetScale (003205C0): sets the text scale, rescales every glyph advance and lays the lines out again
void UIText_SetScale(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.ecx + 0x38u));  // 003205C0 movss xmm0, dword ptr [ecx+0x38]
    c.xmm[2] = X86Xmm{};  // 003205C5 xorps xmm2, xmm2
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 003205C8 movss xmm1, dword ptr [esp+0x04]
    c.esp = c.esp - 0xCu;  // 003205CE sub esp, 0x0C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 003205D4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 003205D8 jp 0x003205E4
        LoadSS(c, 0, R32(0x83EB20u));  // 003205DA movss xmm0, dword ptr [0x0083EB20]
        goto loc_003205EC;  // 003205E2 jmp 0x003205EC
    }
    c.xmm[0] = c.xmm[1];  // 003205E4 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0x38u);  // 003205E7 divss xmm0, [ecx+0x38]
loc_003205EC:
    W32(c.esp, c.xmm[1].u[0]);  // 003205EC movss [esp], xmm1
    c.eax = R32(c.esp);  // 003205F1 mov eax, [esp]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 003205F4 movss xmm1, dword ptr [esp+0x14]
    W32(c.ecx + 0x38u, c.eax);  // 003205FA mov [ecx+0x38], eax
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003205FD movss [esp+0x04], xmm1
    c.edx = R32(c.esp + 0x4u);  // 00320603 mov edx, [esp+0x04]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00320607 movss [esp+0x08], xmm2
    c.eax = R32(c.esp + 0x8u);  // 0032060D mov eax, [esp+0x08]
    W32(c.ecx + 0x3Cu, c.edx);  // 00320611 mov [ecx+0x3C], edx
    Push(c, c.ebx);  // 00320614 push ebx
    W32(c.ecx + 0x40u, c.eax);  // 00320615 mov [ecx+0x40], eax
    c.eax = R32(c.ecx + 0x78u);  // 00320618 mov eax, [ecx+0x78]
    c.ebx = 0u;  // 0032061B xor ebx, ebx
    ua = c.eax;
    Push(c, c.esi);  // 0032061F push esi
    if (int32_t(ua) <= 0) goto loc_00320672;  // 00320620 jle 0x00320672
    Push(c, c.ebp);  // 00320622 push ebp
    c.esi = 0u;  // 00320623 xor esi, esi
    Push(c, c.edi);  // 00320625 push edi
    goto loc_00320630;  // 00320626 jmp 0x00320630
loc_00320630:
    c.eax = R32(c.ecx + 0x80u);  // 00320630 mov eax, [ecx+0x80]
    c.edi = R32(c.eax + c.esi * 1 + 0x1Cu);  // 00320636 mov edi, [eax+esi*1+0x1C]
    c.eax = c.eax + c.esi;  // 0032063A add eax, esi
    c.edx = 0u;  // 0032063C xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_00320665;  // 00320640 jle 0x00320665
loc_00320642:
    c.edi = R32(c.eax + 0x18u);  // 00320642 mov edi, [eax+0x18]
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + c.edx * 4 + 0x2u)))));  // 00320645 movsx ebp, word ptr [edi+edx*4+0x02]
    c.edi = c.edi + c.edx * 4 + 0x2u;  // 0032064A lea edi, [edi+edx*4+0x02]
    c.xmm[1].f[0] = float(int32_t(c.ebp));  // 0032064E cvtsi2ss xmm1, ebp
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00320652 mulss xmm1, xmm0
    c.ebp = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00320656 cvttss2si ebp, xmm1
    W16(c.edi, uint16_t((c.ebp & 0xFFFF)));  // 0032065A mov word ptr [edi], bp
    c.edi = R32(c.eax + 0x1Cu);  // 0032065D mov edi, [eax+0x1C]
    c.edx = c.edx + 1u;  // 00320660 inc edx
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00320642;  // 00320663 jl 0x00320642
loc_00320665:
    c.eax = R32(c.ecx + 0x78u);  // 00320665 mov eax, [ecx+0x78]
    c.ebx = c.ebx + 1u;  // 00320668 inc ebx
    c.esi = c.esi + 0x20u;  // 00320669 add esi, 0x20
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00320630;  // 0032066E jl 0x00320630
    c.edi = Pop(c);  // 00320670 pop edi
    c.ebp = Pop(c);  // 00320671 pop ebp
loc_00320672:
    c.esi = c.ecx;  // 00320672 mov esi, ecx
    CallAt(c, 0x003202E0, 0x00320679);  // 00320674 call 0x003202E0
    c.esi = Pop(c);  // 00320679 pop esi
    c.ebx = Pop(c);  // 0032067A pop ebx
    c.esp = c.esp + 0xCu;  // 0032067B add esp, 0x0C
    return Ret(c, 0x8);  // 0032067E ret 0x08
}

// ProfileMenu_RetrySaveAfterError (00325870): closes the dialog, marks the profile slots dirty and refreshes them
void ProfileMenu_RetrySaveAfterError(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00325870 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00325875 push esi
    CallAt(c, 0x0031F6E0, 0x0032587B);  // 00325876 call 0x0031F6E0
    c.eax = R32(0x95F8F8u);  // 0032587B mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00325880 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00325883 mov edx, [ecx+0x3C]
    W32(c.edx + 0x48u, 0x1u);  // 00325886 mov dword ptr [edx+0x48], 0x01
    c.eax = R32(0x95F8F8u);  // 0032588D mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00325892 mov ecx, [eax+0x04]
    c.esi = R32(c.ecx + 0x3Cu);  // 00325895 mov esi, [ecx+0x3C]
    c.eax = c.esi + 0x6Cu;  // 00325898 lea eax, [esi+0x6C]
    c.ecx = 0x4u;  // 0032589B mov ecx, 0x04
loc_003258A0:
    W8(c.eax, uint8_t(0x1u));  // 003258A0 mov byte ptr [eax], 0x01
    c.eax = c.eax + 0xCu;  // 003258A3 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 003258A6 dec ecx
    if (c.ecx != 0) goto loc_003258A0;  // 003258A7 jnz 0x003258A0
    CallAt(c, 0x00312690, 0x003258AE);  // 003258A9 call 0x00312690
    SetLow8(c.eax, 0x1u);  // 003258AE mov al, 0x01
    c.esi = Pop(c);  // 003258B0 pop esi
    return Ret(c);  // 003258B1 ret
}

// FE_SetDifficulty (0032D800): sets the skill level from the difficulty menu choice, stops sounds and the movie, stores the chosen chapter
void FE_SetDifficulty(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0032D800 sub eax, 0x00
    Push(c, c.ebx);  // 0032D803 push ebx
    c.ebx = 0x1u;  // 0032D804 mov ebx, 0x01
    if (ua != ub) {  // 0032D809 jz 0x0032D82F
        c.eax = c.eax - 1u;  // 0032D80B dec eax
        if (c.eax != 0) {  // 0032D80C jz 0x0032D822
            c.eax = c.eax - 1u;  // 0032D80E dec eax
            if (c.eax != 0) goto loc_0032D881;  // 0032D80F jnz 0x0032D881
            CallAt(c, 0x002C5140, 0x0032D816);  // 0032D811 call 0x002C5140
            W32(0x8DCE50u, 0x2u);  // 0032D816 mov dword ptr [0x008DCE50], 0x02
            goto loc_0032D83E;  // 0032D820 jmp 0x0032D83E
        }
        CallAt(c, 0x002C51A0, 0x0032D827);  // 0032D822 call 0x002C51A0
        W32(0x8DCE50u, c.ebx);  // 0032D827 mov [0x008DCE50], ebx
        goto loc_0032D83E;  // 0032D82D jmp 0x0032D83E
    }
    CallAt(c, 0x002C5200, 0x0032D834);  // 0032D82F call 0x002C5200
    W32(0x8DCE50u, 0x0u);  // 0032D834 mov dword ptr [0x008DCE50], 0x00
loc_0032D83E:
    W8(0x940178u, uint8_t((c.ebx & 0xFF)));  // 0032D83E mov byte ptr [0x00940178], bl
    c.ebx = R32(0x95F4C4u);  // 0032D844 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x0032D84F);  // 0032D84A call 0x002C8D60
    Push(c, 0x0u);  // 0032D84F push 0x00
    CallAt(c, 0x00316320, 0x0032D856);  // 0032D851 call 0x00316320
    c.eax = R32(c.esi + 0x48u);  // 0032D856 mov eax, [esi+0x48]
    W32(0x95F920u, c.eax);  // 0032D859 mov [0x0095F920], eax
    c.eax = R32(c.esi + 0x48u);  // 0032D85E mov eax, [esi+0x48]
    c.esp = c.esp + 0x4u;  // 0032D861 add esp, 0x04
    ua = c.eax;
    W32(0x8DCE48u, c.eax);  // 0032D866 mov [0x008DCE48], eax
    if (int32_t(ua) < 0) {  // 0032D86B jnl 0x0032D874
        c.eax = 0u;  // 0032D86D xor eax, eax
        W32(0x8DCE48u, c.eax);  // 0032D86F mov [0x008DCE48], eax
    }
    if (int32_t(R32(0x8DCE44u)) >= int32_t(c.eax)) goto loc_0032D881;  // 0032D87A jnl 0x0032D881
    W32(0x8DCE44u, c.eax);  // 0032D87C mov [0x008DCE44], eax
loc_0032D881:
    c.ebx = Pop(c);  // 0032D881 pop ebx
    return Ret(c);  // 0032D882 ret
}

// SCR_DrawLaunchLoadingScreen (0032ED10): draws INGAME_LOADING centred over a faded quad for two frames
void SCR_DrawLaunchLoadingScreen(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x74u;  // 0032ED10 sub esp, 0x74
    Push(c, c.ebx);  // 0032ED13 push ebx
    c.ebx = R32(0x95F5D8u);  // 0032ED14 mov ebx, [0x0095F5D8]
    Push(c, c.esi);  // 0032ED1A push esi
    Push(c, c.edi);  // 0032ED1B push edi
    c.edi = c.eax;  // 0032ED1C mov edi, eax
    c.esi = 0x82D06Cu;  // 0032ED1E mov esi, 0x82D06C
    c.eax = c.esi;  // 0032ED23 mov eax, esi
    CallAt(c, 0x00024440, 0x0032ED2A);  // 0032ED25 call 0x00024440
    Push(c, c.eax);  // 0032ED2A push eax
    c.eax = c.ebx;  // 0032ED2B mov eax, ebx
    CallAt(c, 0x002984F0, 0x0032ED32);  // 0032ED2D call 0x002984F0
    if (c.eax == 0) goto loc_0032ED42;  // 0032ED34 jz 0x0032ED42
    c.esi = R32(c.eax + 0x8u);  // 0032ED36 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032ED42;  // 0032ED3B jnz 0x0032ED42
    c.esi = 0x8379B4u;  // 0032ED3D mov esi, 0x8379B4
loc_0032ED42:
    c.eax = R32(0x95F8E0u);  // 0032ED42 mov eax, [0x0095F8E0]
    Push(c, c.esi);  // 0032ED47 push esi
    c.ecx = c.esp + 0x1Cu;  // 0032ED48 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0032ED4C push ecx
    c.edx = c.esp + 0x14u;  // 0032ED4D lea edx, [esp+0x14]
    Push(c, c.edx);  // 0032ED51 push edx
    Push(c, c.eax);  // 0032ED52 push eax
    CallAt(c, 0x000662C0, 0x0032ED58);  // 0032ED53 call 0x000662C0
    c.ebx = R32(c.esp + 0x1Cu);  // 0032ED58 mov ebx, [esp+0x1C]
    c.eax = 0x280u;  // 0032ED5C mov eax, 0x280
    c.eax = c.eax - c.ebx;  // 0032ED61 sub eax, ebx
    ua = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 0032ED65 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032ED69 fild [esp+0x20]
    if (int32_t(ua) < 0) {  // 0032ED6D jnl 0x0032ED75
        { uint32_t ea = (uint32_t)(0x83ECC0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032ED6F fadd [0x0083ECC0]
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0032ED75 fstp [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, kernel::G<double>(ea)); }  // 0032ED79 fld [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0032ED7D fmul [0x0083ECB0]
    CallAt(c, 0x001F0BF4, 0x0032ED88);  // 0032ED83 call 0x001F0BF4
    c.ecx = c.esp + 0x2Cu;  // 0032ED88 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0032ED8C push ecx
    W32(c.esp + 0x20u, c.eax);  // 0032ED8D mov [esp+0x20], eax
    CallAt(c, 0x0005DDB0, 0x0032ED96);  // 0032ED91 call 0x0005DDB0
    Push(c, 0x43F00000u);  // 0032ED96 push 0x43F00000
    Push(c, 0x44200000u);  // 0032ED9B push 0x44200000
    Push(c, 0x0u);  // 0032EDA0 push 0x00
    c.edx = c.esp + 0x3Cu;  // 0032EDA2 lea edx, [esp+0x3C]
    Push(c, 0x0u);  // 0032EDA6 push 0x00
    Push(c, c.edx);  // 0032EDA8 push edx
    CallAt(c, 0x0005DED0, 0x0032EDAE);  // 0032EDA9 call 0x0005DED0
    c.edi = c.edi << 24u;  // 0032EDAE shl edi, 0x18
    c.eax = c.esp + 0x44u;  // 0032EDB1 lea eax, [esp+0x44]
    Push(c, c.edi);  // 0032EDB5 push edi
    Push(c, c.eax);  // 0032EDB6 push eax
    CallAt(c, 0x0005DEB0, 0x0032EDBC);  // 0032EDB7 call 0x0005DEB0
    c.ecx = c.esp + 0x4Cu;  // 0032EDBC lea ecx, [esp+0x4C]
    Push(c, 0x43960000u);  // 0032EDC0 push 0x43960000
    Push(c, c.ecx);  // 0032EDC5 push ecx
    CallAt(c, 0x0005DF20, 0x0032EDCB);  // 0032EDC6 call 0x0005DF20
    Push(c, 0x0u);  // 0032EDCB push 0x00
    c.edx = c.esp + 0x58u;  // 0032EDCD lea edx, [esp+0x58]
    Push(c, 0x2u);  // 0032EDD1 push 0x02
    Push(c, c.edx);  // 0032EDD3 push edx
    CallAt(c, 0x0005DE40, 0x0032EDD9);  // 0032EDD4 call 0x0005DE40
    c.esp = c.esp + 0x44u;  // 0032EDD9 add esp, 0x44
    c.edi = 0x2u;  // 0032EDDC mov edi, 0x02
loc_0032EDE1:
    CallAt(c, 0x00064690, 0x0032EDE6);  // 0032EDE1 call 0x00064690
    Push(c, 0x3u);  // 0032EDE6 push 0x03
    CallAt(c, 0x0005E430, 0x0032EDED);  // 0032EDE8 call 0x0005E430
    c.eax = c.esp + 0x20u;  // 0032EDED lea eax, [esp+0x20]
    Push(c, c.eax);  // 0032EDF1 push eax
    CallAt(c, 0x0005E270, 0x0032EDF7);  // 0032EDF2 call 0x0005E270
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032EDF7 fild [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0032EDFB mov ecx, [esp+0x14]
    ua = c.ecx;
    c.eax = R32(0x95F8D4u);  // 0032EE01 mov eax, [0x0095F8D4]
    Push(c, c.esi);  // 0032EE06 push esi
    Push(c, 0x3F800000u);  // 0032EE07 push 0x3F800000
    Push(c, 0x3F800000u);  // 0032EE0C push 0x3F800000
    Push(c, 0xE0FFFFFFu);  // 0032EE11 push 0xE0FFFFFF
    Push(c, 0x0u);  // 0032EE16 push 0x00
    Push(c, 0x435C0000u);  // 0032EE18 push 0x435C0000
    if (int32_t(ua) < 0) {  // 0032EE1D jnl 0x0032EE25
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032EE1F fadd [0x0083EB2C]
    }
    FstpF(c, c.esp + 0x30u);  // 0032EE25 fstp [esp+0x30]
    c.edx = R32(c.esp + 0x30u);  // 0032EE29 mov edx, [esp+0x30]
    Push(c, c.edx);  // 0032EE2D push edx
    Push(c, c.eax);  // 0032EE2E push eax
    CallAt(c, 0x00066490, 0x0032EE34);  // 0032EE2F call 0x00066490
    c.esp = c.esp + 0x28u;  // 0032EE34 add esp, 0x28
    CallAt(c, 0x00064EC0, 0x0032EE3C);  // 0032EE37 call 0x00064EC0
    c.edi = c.edi - 1u;  // 0032EE3C dec edi
    if (c.edi != 0) goto loc_0032EDE1;  // 0032EE3D jnz 0x0032EDE1
    c.edi = Pop(c);  // 0032EE3F pop edi
    c.esi = Pop(c);  // 0032EE40 pop esi
    c.ebx = Pop(c);  // 0032EE41 pop ebx
    c.esp = c.esp + 0x74u;  // 0032EE42 add esp, 0x74
    return Ret(c);  // 0032EE45 ret
}

// FrontEnd_Construct (00330640): constructs the front end save state: four profiles, save listener, default name "Alex"
void FrontEnd_Construct(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00330640 push ecx
    Push(c, c.ebx);  // 00330641 push ebx
    Push(c, c.ebp);  // 00330642 push ebp
    Push(c, c.esi);  // 00330643 push esi
    Push(c, 0x82DFEBu);  // 00330644 push 0x82DFEB
    c.ecx = c.edi + 0x4u;  // 00330649 lea ecx, [edi+0x04]
    W32(c.edi, 0x8287DCu);  // 0033064C mov dword ptr [edi], 0x8287DC
    CallAt(c, 0x000D11D0, 0x00330657);  // 00330652 call 0x000D11D0
    c.esi = c.edi + 0x2A8u;  // 00330657 lea esi, [edi+0x2A8]
    c.ebp = 0x4u;  // 0033065D mov ebp, 0x04
    c.ebx = 0u;  // 00330662 xor ebx, ebx
loc_00330664:
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 00330664 mov byte ptr [esi], bl
    W32(c.esi + 0xE8u, 0xFFFFFFFFu);  // 00330666 mov dword ptr [esi+0xE8], 0xFFFFFFFF
    CallAt(c, 0x0032CF50, 0x00330675);  // 00330670 call 0x0032CF50
    CallAt(c, 0x0032CF50, 0x0033067A);  // 00330675 call 0x0032CF50
    c.eax = 0u;  // 0033067A xor eax, eax
    c.ecx = c.esi + 0x3A4u;  // 0033067C lea ecx, [esi+0x3A4]
    W32(c.ecx, c.eax);  // 00330682 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00330684 mov [ecx+0x04], eax
    c.esi = c.esi + 0x3CCu;  // 00330687 add esi, 0x3CC
    c.ebp = c.ebp - 1u;  // 0033068D dec ebp
    ua = c.ebp;
    W32(c.ecx + 0x8u, c.eax);  // 0033068E mov [ecx+0x08], eax
    if (ua != 0) goto loc_00330664;  // 00330691 jnz 0x00330664
    W8(c.edi + 0x11E5u, uint8_t((c.ebx & 0xFF)));  // 00330693 mov byte ptr [edi+0x11E5], bl
    W32(c.edi + 0x11BCu, c.ebx);  // 00330699 mov [edi+0x11BC], ebx
    c.ecx = c.edi + 0x11C0u;  // 0033069F lea ecx, [edi+0x11C0]
loc_003306A5:
    W8(c.edi + c.eax * 1 + 0x11E7u, uint8_t((c.ebx & 0xFF)));  // 003306A5 mov byte ptr [edi+eax*1+0x11E7], bl
    W32(c.ecx, c.ebx);  // 003306AC mov [ecx], ebx
    c.eax = c.eax + 1u;  // 003306AE inc eax
    c.ecx = c.ecx + 0x4u;  // 003306AF add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_003306A5;  // 003306B5 jl 0x003306A5
    Push(c, c.ebx);  // 003306B7 push ebx
    CallAt(c, 0x000D1410, 0x003306BD);  // 003306B8 call 0x000D1410
    c.esp = c.esp + 0x4u;  // 003306BD add esp, 0x04
    Push(c, 0x82DFEBu);  // 003306C0 push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 003306C5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x003306CE);  // 003306C9 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 003306CE mov eax, [esp+0x0C]
    if (c.eax != c.ebx) {  // 003306D4 jz 0x003306DB
        c.eax = c.eax + 0x6u;  // 003306D6 add eax, 0x06
        goto loc_003306DD;  // 003306D9 jmp 0x003306DD
    }
    c.eax = 0u;  // 003306DB xor eax, eax
loc_003306DD:
    Push(c, c.eax);  // 003306DD push eax
    CallAt(c, 0x000D0C60, 0x003306E3);  // 003306DE call 0x000D0C60
    Push(c, c.edi);  // 003306E3 push edi
    CallAt(c, 0x000D0CB0, 0x003306E9);  // 003306E4 call 0x000D0CB0
    Push(c, 0xCu);  // 003306E9 push 0x0C
    c.edx = c.edi + 0x11D0u;  // 003306EB lea edx, [edi+0x11D0]
    Push(c, 0x82AB0Cu);  // 003306F1 push 0x82AB0C
    Push(c, c.edx);  // 003306F6 push edx
    CallAt(c, 0x001EED80, 0x003306FC);  // 003306F7 call 0x001EED80
    c.esp = c.esp + 0x14u;  // 003306FC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 003306FF lea ecx, [esp+0x0C]
    W8(c.edi + 0x11DBu, uint8_t((c.ebx & 0xFF)));  // 00330703 mov byte ptr [edi+0x11DB], bl
    W8(c.edi + 0x11E4u, uint8_t((c.ebx & 0xFF)));  // 00330709 mov byte ptr [edi+0x11E4], bl
    W32(c.edi + 0x11E0u, c.ebx);  // 0033070F mov [edi+0x11E0], ebx
    W32(c.edi + 0x11ECu, c.ebx);  // 00330715 mov [edi+0x11EC], ebx
    CallAt(c, 0x0011D640, 0x00330720);  // 0033071B call 0x0011D640
    c.esi = Pop(c);  // 00330720 pop esi
    c.ebp = Pop(c);  // 00330721 pop ebp
    c.eax = c.edi;  // 00330722 mov eax, edi
    c.ebx = Pop(c);  // 00330724 pop ebx
    c.ecx = Pop(c);  // 00330725 pop ecx
    return Ret(c);  // 00330726 ret
}

// MainScreen_SetActive (00331C30): resets the fade state when no dialog is up, then makes the screen active
void MainScreen_SetActive(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 00331C30 mov eax, [ecx+0x0C]
    if (int32_t(c.eax) < 0) {  // 00331C35 jnl 0x00331C46
        c.eax = R32(c.ecx + 0x1Cu);  // 00331C37 mov eax, [ecx+0x1C]
        c.xmm[0] = X86Xmm{};  // 00331C3A xorps xmm0, xmm0
        W8(c.eax + 0x45u, uint8_t(0x0u));  // 00331C3D mov byte ptr [eax+0x45], 0x00
        W32(c.eax + 0x40u, c.xmm[0].u[0]);  // 00331C41 movss [eax+0x40], xmm0
    }
    return Jump(c, 0x0032E6A0);  // 00331C46 jmp 0x0032E6A0
}

// SpecialMaterialsMenu_PlayMovie (00333060): stops audio and the old movie, frees the image, plays a movie, reloads the image
void SpecialMaterialsMenu_PlayMovie(X86Context& c) {
    Push(c, c.esi);  // 00333060 push esi
    c.esi = R32(0x95F4CCu);  // 00333061 mov esi, [0x0095F4CC]
    CallAt(c, 0x002C8BC0, 0x0033306C);  // 00333067 call 0x002C8BC0
    CallAt(c, 0x000C3700, 0x00333071);  // 0033306C call 0x000C3700
    Push(c, 0x1u);  // 00333071 push 0x01
    CallAt(c, 0x00316320, 0x00333078);  // 00333073 call 0x00316320
    c.esp = c.esp + 0x4u;  // 00333078 add esp, 0x04
    CallAt(c, 0x00064660, 0x00333080);  // 0033307B call 0x00064660
    c.eax = R32(c.edi + 0x64u);  // 00333080 mov eax, [edi+0x64]
    if (c.eax != 0) {  // 00333085 jz 0x00333090
        Push(c, c.eax);  // 00333087 push eax
        CallAt(c, 0x00063630, 0x0033308D);  // 00333088 call 0x00063630
        c.esp = c.esp + 0x4u;  // 0033308D add esp, 0x04
    }
    c.eax = R32(c.edi + 0x5Cu);  // 00333090 mov eax, [edi+0x5C]
    if (c.eax == 0xFFFFFFFFu) goto loc_003330B1;  // 00333096 jz 0x003330B1
    Push(c, c.eax);  // 00333098 push eax
    CallAt(c, 0x000CAC90, 0x0033309E);  // 00333099 call 0x000CAC90
    c.eax = R32(c.edi + 0x60u);  // 0033309E mov eax, [edi+0x60]
    c.esp = c.esp + 0x4u;  // 003330A1 add esp, 0x04
    if (c.eax == 0) goto loc_003330B1;  // 003330A6 jz 0x003330B1
    Push(c, c.eax);  // 003330A8 push eax
    CallAt(c, 0x000939B0, 0x003330AE);  // 003330A9 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 003330AE add esp, 0x04
loc_003330B1:
    c.esi = R32(c.esp + 0x8u);  // 003330B1 mov esi, [esp+0x08]
    W32(c.edi + 0x60u, 0x0u);  // 003330B5 mov dword ptr [edi+0x60], 0x00
    W8(c.edi + 0x3Cu, uint8_t(0x1u));  // 003330BC mov byte ptr [edi+0x3C], 0x01
    Push(c, 0x82DFEBu);  // 003330C0 push 0x82DFEB
    W8(0x8DCE8Du, uint8_t(0x1u));  // 003330C5 mov byte ptr [0x008DCE8D], 0x01
    CallAt(c, 0x00332230, 0x003330D1);  // 003330CC call 0x00332230
    c.esp = c.esp + 0x4u;  // 003330D1 add esp, 0x04
    c.eax = c.edi;  // 003330D4 mov eax, edi
    W32(c.edi + 0x44u, 0x5u);  // 003330D6 mov dword ptr [edi+0x44], 0x05
    W8(c.edi + 0x3Cu, uint8_t(0x0u));  // 003330DD mov byte ptr [edi+0x3C], 0x00
    CallAt(c, 0x0031A900, 0x003330E6);  // 003330E1 call 0x0031A900
    c.esi = Pop(c);  // 003330E6 pop esi
    return Ret(c, 0x4);  // 003330E7 ret 0x04
}

// ChapterMenu_UpdateWithCheat (003332F0): updates the menu and tracks the two-button cheat chord
void ChapterMenu_UpdateWithCheat(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003332F0 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 003332F7 push edi
    c.edi = c.ecx;  // 003332F8 mov edi, ecx
    if (ua != 0) goto loc_0033331C;  // 003332FA jnz 0x0033331C
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1A8u)));  // 003332FC mov al, byte ptr [edi+0x1A8]
    if ((c.eax & 0xFF) == 0) {  // 00333304 jnz 0x00333312
        c.eax = R32(c.esp + 0x8u);  // 00333306 mov eax, [esp+0x08]
        Push(c, c.eax);  // 0033330A push eax
        CallAt(c, 0x00314BA0, 0x00333310);  // 0033330B call 0x00314BA0
        goto loc_0033331C;  // 00333310 jmp 0x0033331C
    }
    c.ecx = R32(c.esp + 0x8u);  // 00333312 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00333316 push ecx
    CallAt(c, 0x0030C6F0, 0x0033331C);  // 00333317 call 0x0030C6F0
loc_0033331C:
    c.edx = R32(0x8D50D8u);  // 0033331C mov edx, [0x008D50D8]
    Push(c, 0x9u);  // 00333322 push 0x09
    Push(c, c.edx);  // 00333324 push edx
    CallAt(c, 0x00055E40, 0x0033332A);  // 00333325 call 0x00055E40
    c.ecx = c.eax;  // 0033332A mov ecx, eax
    CallAt(c, 0x00056100, 0x00333331);  // 0033332C call 0x00056100
    if (c.eax == 0) goto loc_0033335D;  // 00333333 jz 0x0033335D
    c.eax = R32(0x8D50D8u);  // 00333335 mov eax, [0x008D50D8]
    Push(c, 0x8u);  // 0033333A push 0x08
    Push(c, c.eax);  // 0033333C push eax
    CallAt(c, 0x00055E40, 0x00333342);  // 0033333D call 0x00055E40
    c.ecx = c.eax;  // 00333342 mov ecx, eax
    CallAt(c, 0x00056100, 0x00333349);  // 00333344 call 0x00056100
    if (c.eax == 0) goto loc_0033335D;  // 0033334B jz 0x0033335D
    W8(c.edi + 0x1B0u, uint8_t(0x1u));  // 0033334D mov byte ptr [edi+0x1B0], 0x01
    CallAt(c, 0x00331FB0, 0x00333359);  // 00333354 call 0x00331FB0
    c.edi = Pop(c);  // 00333359 pop edi
    return Ret(c, 0x4);  // 0033335A ret 0x04
loc_0033335D:
    W8(c.edi + 0x1B0u, uint8_t(0x0u));  // 0033335D mov byte ptr [edi+0x1B0], 0x00
    W32(c.edi + 0x1B4u, 0x0u);  // 00333364 mov dword ptr [edi+0x1B4], 0x00
    CallAt(c, 0x00331FB0, 0x00333373);  // 0033336E call 0x00331FB0
    c.edi = Pop(c);  // 00333373 pop edi
    return Ret(c, 0x4);  // 00333374 ret 0x04
}

// AutosaveDlg_ShowSaveWarning (003335A0): clears the autosave menu's busy flag and shows the save warning
void AutosaveDlg_ShowSaveWarning(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 003335A0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003335A5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 003335A8 mov edx, [ecx+0x1C]
    W8(c.edx + 0x50u, uint8_t(0x0u));  // 003335AB mov byte ptr [edx+0x50], 0x00
    c.eax = R32(0x95F8FCu);  // 003335AF mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003335B4 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 003335B7 push esi
    c.esi = R32(c.ecx + 0x1Cu);  // 003335B8 mov esi, [ecx+0x1C]
    CallAt(c, 0x003334B0, 0x003335C0);  // 003335BB call 0x003334B0
    SetLow8(c.eax, 0u);  // 003335C0 xor al, al
    c.esi = Pop(c);  // 003335C2 pop esi
    return Ret(c);  // 003335C3 ret
}

// AutosaveDlg_ShowDeleteWarning (003335D0): shows MEM_XBOX_DELETE_WARNING and rescans the save slots for the autosave menu
void AutosaveDlg_ShowDeleteWarning(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 003335D0 mov eax, [0x0095F900]
    Push(c, c.edi);  // 003335D5 push edi
    Push(c, 0x1u);  // 003335D6 push 0x01
    Push(c, 0x82DFEBu);  // 003335D8 push 0x82DFEB
    Push(c, 0x0u);  // 003335DD push 0x00
    Push(c, 0x0u);  // 003335DF push 0x00
    Push(c, c.eax);  // 003335E1 push eax
    c.eax = 0x82ADC4u;  // 003335E2 mov eax, 0x82ADC4
    CallAt(c, 0x003319E0, 0x003335EC);  // 003335E7 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003335EC mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003335F1 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003335F4 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003335F8 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003335FB setnz cl
    SetLow8(c.eax, 0x1u);  // 003335FE mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333600 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333608);  // 00333603 call 0x0031F4B0
    c.eax = R32(0x95F8FCu);  // 00333608 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0033360D mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00333610 mov edx, [ecx+0x1C]
    W8(c.edx + 0x39u, uint8_t(0x1u));  // 00333613 mov byte ptr [edx+0x39], 0x01
    c.eax = R32(0x95F8FCu);  // 00333617 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0033361C mov ecx, [eax+0x04]
    c.eax = R32(0x95F480u);  // 0033361F mov eax, [0x0095F480]
    c.edx = R32(c.ecx + 0x1Cu);  // 00333624 mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 00333627 push eax
    W32(c.edx + 0x44u, 0x2u);  // 00333628 mov dword ptr [edx+0x44], 0x02
    CallAt(c, 0x0032D200, 0x00333634);  // 0033362F call 0x0032D200
    SetLow8(c.eax, 0u);  // 00333634 xor al, al
    c.edi = Pop(c);  // 00333636 pop edi
    return Ret(c);  // 00333637 ret
}

// ProfileDlg_ShowDeleteWarning (003348F0): shows MEM_XBOX_DELETE_WARNING and rescans the save slots for the profile menu
void ProfileDlg_ShowDeleteWarning(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 003348F0 mov eax, [0x0095F900]
    Push(c, c.edi);  // 003348F5 push edi
    Push(c, 0x1u);  // 003348F6 push 0x01
    Push(c, 0x82DFEBu);  // 003348F8 push 0x82DFEB
    Push(c, 0x0u);  // 003348FD push 0x00
    Push(c, 0x0u);  // 003348FF push 0x00
    Push(c, c.eax);  // 00334901 push eax
    c.eax = 0x82ADC4u;  // 00334902 mov eax, 0x82ADC4
    CallAt(c, 0x003319E0, 0x0033490C);  // 00334907 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033490C mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334911 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334914 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334918 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033491B setnz cl
    SetLow8(c.eax, 0x1u);  // 0033491E mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00334920 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00334928);  // 00334923 call 0x0031F4B0
    c.eax = R32(0x95F8F8u);  // 00334928 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033492D mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00334930 mov edx, [ecx+0x3C]
    W32(c.edx + 0x48u, 0x2u);  // 00334933 mov dword ptr [edx+0x48], 0x02
    c.eax = R32(0x95F8F8u);  // 0033493A mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033493F mov ecx, [eax+0x04]
    c.eax = R32(0x95F480u);  // 00334942 mov eax, [0x0095F480]
    c.edx = R32(c.ecx + 0x3Cu);  // 00334947 mov edx, [ecx+0x3C]
    Push(c, c.eax);  // 0033494A push eax
    W8(c.edx + 0x34u, uint8_t(0x1u));  // 0033494B mov byte ptr [edx+0x34], 0x01
    CallAt(c, 0x0032D200, 0x00334954);  // 0033494F call 0x0032D200
    SetLow8(c.eax, 0u);  // 00334954 xor al, al
    c.edi = Pop(c);  // 00334956 pop edi
    return Ret(c);  // 00334957 ret
}

// FE_CheckLoadStorage (00334B10): sets up the save request and shows MEM_XBOX_LOAD_WARNING when the storage check fails
void FE_CheckLoadStorage(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F480u);  // 00334B10 mov eax, [0x0095F480]
    Push(c, c.esi);  // 00334B15 push esi
    c.esi = c.eax;  // 00334B16 mov esi, eax
    W8(0x8D50DDu, uint8_t(0x0u));  // 00334B18 mov byte ptr [0x008D50DD], 0x00
    CallAt(c, 0x0031ACF0, 0x00334B24);  // 00334B1F call 0x0031ACF0
    c.esi = c.esi + 0x4u;  // 00334B24 add esi, 0x04
    Push(c, c.esi);  // 00334B27 push esi
    CallAt(c, 0x000D26F0, 0x00334B2D);  // 00334B28 call 0x000D26F0
    c.esp = c.esp + 0x4u;  // 00334B2D add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 00334B32 pop esi
    if (ua == 0) {  // 00334B33 jnz 0x00334B6C
        Push(c, c.edi);  // 00334B35 push edi
        Push(c, 0x1u);  // 00334B36 push 0x01
        Push(c, 0x82DFEBu);  // 00334B38 push 0x82DFEB
        Push(c, c.eax);  // 00334B3D push eax
        Push(c, c.eax);  // 00334B3E push eax
        c.eax = R32(0x95F900u);  // 00334B3F mov eax, [0x0095F900]
        Push(c, c.eax);  // 00334B44 push eax
        c.eax = 0x82ADF4u;  // 00334B45 mov eax, 0x82ADF4
        CallAt(c, 0x003319E0, 0x00334B4F);  // 00334B4A call 0x003319E0
        c.eax = R32(0x95F900u);  // 00334B4F mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 00334B54 mov edx, [eax+0x0C]
        c.ecx = 0u;  // 00334B57 xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 00334B5B mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334B5E setnz cl
        SetLow8(c.eax, 0x1u);  // 00334B61 mov al, 0x01
        c.edi = R32(c.edx + c.ecx * 4);  // 00334B63 mov edi, [edx+ecx*4]
        CallAt(c, 0x0031F4B0, 0x00334B6B);  // 00334B66 call 0x0031F4B0
        c.edi = Pop(c);  // 00334B6B pop edi
    }
    return Ret(c);  // 00334B6C ret
}

// ProfileDlg_ShowSaveWarning (00334C70): clears the profile menu's busy flag and shows the save warning
void ProfileDlg_ShowSaveWarning(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 00334C70 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00334C75 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00334C78 mov edx, [ecx+0x3C]
    W8(c.edx + 0x54u, uint8_t(0x0u));  // 00334C7B mov byte ptr [edx+0x54], 0x00
    c.eax = R32(0x95F8F8u);  // 00334C7F mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00334C84 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 00334C87 push esi
    c.esi = R32(c.ecx + 0x3Cu);  // 00334C88 mov esi, [ecx+0x3C]
    CallAt(c, 0x00334B70, 0x00334C90);  // 00334C8B call 0x00334B70
    SetLow8(c.eax, 0u);  // 00334C90 xor al, al
    c.esi = Pop(c);  // 00334C92 pop esi
    return Ret(c);  // 00334C93 ret
}

// ProfileScreen_Update (00335550): updates the menu, pumps the loading screen and polls the storage
void ProfileScreen_Update(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00335550 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00335554 push esi
    Push(c, c.eax);  // 00335555 push eax
    c.esi = c.ecx;  // 00335556 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0033555D);  // 00335558 call 0x00314BA0
    CallAt(c, 0x00331FB0, 0x00335562);  // 0033555D call 0x00331FB0
    CallAt(c, 0x0030D3E0, 0x00335567);  // 00335562 call 0x0030D3E0
    c.esi = Pop(c);  // 00335567 pop esi
    return Ret(c, 0x4);  // 00335568 ret 0x04
}

// PauseMenu_UnpauseA (00335B10): unpauses from a pause screen: fade in, cl_paused and cg_norender to 0, resume sounds, clear keys
void PauseMenu_UnpauseA(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x38u)));  // 00335B10 mov al, byte ptr [ecx+0x38]
    if ((c.eax & 0xFF) != 0) {  // 00335B15 jz 0x00335B79
        W8(0x9403F4u, uint8_t(0x0u));  // 00335B17 mov byte ptr [0x009403F4], 0x00
        CallAt(c, 0x0032D890, 0x00335B23);  // 00335B1E call 0x0032D890
        Push(c, 0x1u);  // 00335B23 push 0x01
        Push(c, 0x82E098u);  // 00335B25 push 0x82E098
        Push(c, 0x82CA00u);  // 00335B2A push 0x82CA00
        CallAt(c, 0x0029C030, 0x00335B34);  // 00335B2F call 0x0029C030
        c.eax = 0x82BC74u;  // 00335B34 mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x00335B3E);  // 00335B39 call 0x002AABB0
        Push(c, 0x1u);  // 00335B3E push 0x01
        Push(c, 0x82E098u);  // 00335B40 push 0x82E098
        Push(c, 0x82BC68u);  // 00335B45 push 0x82BC68
        CallAt(c, 0x0029C030, 0x00335B4F);  // 00335B4A call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00335B4F mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 00335B54 add esp, 0x18
        W8(0x95F919u, uint8_t(0x0u));  // 00335B57 mov byte ptr [0x0095F919], 0x00
        CallAt(c, 0x002C8D30, 0x00335B63);  // 00335B5E call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 00335B63 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x00335B6D);  // 00335B68 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 00335B6D and dword ptr [0x0092BDF4], 0xFFFFFFFD
        CallAt(c, 0x002D57C0, 0x00335B79);  // 00335B74 call 0x002D57C0
    }
    return Ret(c, 0x4);  // 00335B79 ret 0x04
}

// PauseMenu_UnpauseB (00335B80): unpauses from a pause screen: fade in, cl_paused and cg_norender to 0, resume sounds, clear keys
void PauseMenu_UnpauseB(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x38u)));  // 00335B80 mov al, byte ptr [ecx+0x38]
    if ((c.eax & 0xFF) != 0) {  // 00335B85 jz 0x00335BE9
        W8(0x9403F4u, uint8_t(0x0u));  // 00335B87 mov byte ptr [0x009403F4], 0x00
        CallAt(c, 0x0032D890, 0x00335B93);  // 00335B8E call 0x0032D890
        Push(c, 0x1u);  // 00335B93 push 0x01
        Push(c, 0x82E098u);  // 00335B95 push 0x82E098
        Push(c, 0x82CA00u);  // 00335B9A push 0x82CA00
        CallAt(c, 0x0029C030, 0x00335BA4);  // 00335B9F call 0x0029C030
        c.eax = 0x82BC74u;  // 00335BA4 mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x00335BAE);  // 00335BA9 call 0x002AABB0
        Push(c, 0x1u);  // 00335BAE push 0x01
        Push(c, 0x82E098u);  // 00335BB0 push 0x82E098
        Push(c, 0x82BC68u);  // 00335BB5 push 0x82BC68
        CallAt(c, 0x0029C030, 0x00335BBF);  // 00335BBA call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00335BBF mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 00335BC4 add esp, 0x18
        W8(0x95F919u, uint8_t(0x0u));  // 00335BC7 mov byte ptr [0x0095F919], 0x00
        CallAt(c, 0x002C8D30, 0x00335BD3);  // 00335BCE call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 00335BD3 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x00335BDD);  // 00335BD8 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 00335BDD and dword ptr [0x0092BDF4], 0xFFFFFFFD
        CallAt(c, 0x002D57C0, 0x00335BE9);  // 00335BE4 call 0x002D57C0
    }
    return Ret(c, 0x4);  // 00335BE9 ret 0x04
}

// PauseMenu_UnpauseC (00335BF0): unpauses from a pause screen: fade in, cl_paused and cg_norender to 0, resume sounds, clear keys
void PauseMenu_UnpauseC(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x38u)));  // 00335BF0 mov al, byte ptr [ecx+0x38]
    if ((c.eax & 0xFF) != 0) {  // 00335BF5 jz 0x00335C59
        W8(0x9403F4u, uint8_t(0x0u));  // 00335BF7 mov byte ptr [0x009403F4], 0x00
        CallAt(c, 0x0032D890, 0x00335C03);  // 00335BFE call 0x0032D890
        Push(c, 0x1u);  // 00335C03 push 0x01
        Push(c, 0x82E098u);  // 00335C05 push 0x82E098
        Push(c, 0x82CA00u);  // 00335C0A push 0x82CA00
        CallAt(c, 0x0029C030, 0x00335C14);  // 00335C0F call 0x0029C030
        c.eax = 0x82BC74u;  // 00335C14 mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x00335C1E);  // 00335C19 call 0x002AABB0
        Push(c, 0x1u);  // 00335C1E push 0x01
        Push(c, 0x82E098u);  // 00335C20 push 0x82E098
        Push(c, 0x82BC68u);  // 00335C25 push 0x82BC68
        CallAt(c, 0x0029C030, 0x00335C2F);  // 00335C2A call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00335C2F mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 00335C34 add esp, 0x18
        W8(0x95F919u, uint8_t(0x0u));  // 00335C37 mov byte ptr [0x0095F919], 0x00
        CallAt(c, 0x002C8D30, 0x00335C43);  // 00335C3E call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 00335C43 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x00335C4D);  // 00335C48 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 00335C4D and dword ptr [0x0092BDF4], 0xFFFFFFFD
        CallAt(c, 0x002D57C0, 0x00335C59);  // 00335C54 call 0x002D57C0
    }
    return Ret(c, 0x4);  // 00335C59 ret 0x04
}

// PauseMenu_UnpauseD (00335C60): unpauses from a pause screen: fade in, cl_paused and cg_norender to 0, resume sounds, clear keys
void PauseMenu_UnpauseD(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x38u)));  // 00335C60 mov al, byte ptr [ecx+0x38]
    if ((c.eax & 0xFF) != 0) {  // 00335C65 jz 0x00335CC9
        W8(0x9403F4u, uint8_t(0x0u));  // 00335C67 mov byte ptr [0x009403F4], 0x00
        CallAt(c, 0x0032D890, 0x00335C73);  // 00335C6E call 0x0032D890
        Push(c, 0x1u);  // 00335C73 push 0x01
        Push(c, 0x82E098u);  // 00335C75 push 0x82E098
        Push(c, 0x82CA00u);  // 00335C7A push 0x82CA00
        CallAt(c, 0x0029C030, 0x00335C84);  // 00335C7F call 0x0029C030
        c.eax = 0x82BC74u;  // 00335C84 mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x00335C8E);  // 00335C89 call 0x002AABB0
        Push(c, 0x1u);  // 00335C8E push 0x01
        Push(c, 0x82E098u);  // 00335C90 push 0x82E098
        Push(c, 0x82BC68u);  // 00335C95 push 0x82BC68
        CallAt(c, 0x0029C030, 0x00335C9F);  // 00335C9A call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00335C9F mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 00335CA4 add esp, 0x18
        W8(0x95F919u, uint8_t(0x0u));  // 00335CA7 mov byte ptr [0x0095F919], 0x00
        CallAt(c, 0x002C8D30, 0x00335CB3);  // 00335CAE call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 00335CB3 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x00335CBD);  // 00335CB8 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 00335CBD and dword ptr [0x0092BDF4], 0xFFFFFFFD
        CallAt(c, 0x002D57C0, 0x00335CC9);  // 00335CC4 call 0x002D57C0
    }
    return Ret(c, 0x4);  // 00335CC9 ret 0x04
}

// LoadMenu_Update (00335CD0): updates the menu unless a load is pending, then pumps the loading screen
void LoadMenu_Update(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00335CD0 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) == 0) {  // 00335CD7 jnz 0x00335CE3
        c.eax = R32(c.esp + 0x4u);  // 00335CD9 mov eax, [esp+0x04]
        Push(c, c.eax);  // 00335CDD push eax
        CallAt(c, 0x00314BA0, 0x00335CE3);  // 00335CDE call 0x00314BA0
    }
    CallAt(c, 0x00331FB0, 0x00335CE8);  // 00335CE3 call 0x00331FB0
    return Ret(c, 0x4);  // 00335CE8 ret 0x04
}

// ExitMenu_Update (00336440): updates the menu unless a load is pending, then pumps the loading screen
void ExitMenu_Update(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00336440 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) == 0) {  // 00336447 jnz 0x00336453
        c.eax = R32(c.esp + 0x4u);  // 00336449 mov eax, [esp+0x04]
        Push(c, c.eax);  // 0033644D push eax
        CallAt(c, 0x00314BA0, 0x00336453);  // 0033644E call 0x00314BA0
    }
    CallAt(c, 0x00331FB0, 0x00336458);  // 00336453 call 0x00331FB0
    return Ret(c, 0x4);  // 00336458 ret 0x04
}

// MainMenu_UpdateAttract (00336FC0): counts down to the Attract movie and restarts music_mainmenu, or stops the sound after the idle timeout
void MainMenu_UpdateAttract(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00336FC0 push edi
    c.edi = c.ecx;  // 00336FC1 mov edi, ecx
    W8(c.edi + 0x3Cu, uint8_t(0x0u));  // 00336FC3 mov byte ptr [edi+0x3C], 0x00
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00336FC7 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) != 0) goto loc_00337048;  // 00336FCE jnz 0x00337048
    c.eax = R32(c.edi + 0x40u);  // 00336FD0 mov eax, [edi+0x40]
    ua = c.eax;
    Push(c, c.esi);  // 00336FD5 push esi
    if (int32_t(ua) > 0) {  // 00336FD6 jle 0x0033701B
        c.eax = c.eax - 1u;  // 00336FD8 dec eax
        ua = c.eax;
        W32(c.edi + 0x40u, c.eax);  // 00336FD9 mov [edi+0x40], eax
        if (ua != 0) goto loc_00337047;  // 00336FDC jnz 0x00337047
        SetLow8(c.eax, 0x1u);  // 00336FDE mov al, 0x01
        Push(c, 0x82DFEBu);  // 00336FE0 push 0x82DFEB
        c.esi = 0x82CBD8u;  // 00336FE5 mov esi, 0x82CBD8
        W8(c.edi + 0x3Cu, uint8_t((c.eax & 0xFF)));  // 00336FEA mov byte ptr [edi+0x3C], al
        W8(0x95F46Du, uint8_t((c.eax & 0xFF)));  // 00336FED mov byte ptr [0x0095F46D], al
        CallAt(c, 0x00332230, 0x00336FF7);  // 00336FF2 call 0x00332230
        c.eax = R32(0x95F4CCu);  // 00336FF7 mov eax, [0x0095F4CC]
        c.esp = c.esp + 0x4u;  // 00336FFC add esp, 0x04
        Push(c, 0x82CBE0u);  // 00336FFF push 0x82CBE0
        CallAt(c, 0x002CE520, 0x00337009);  // 00337004 call 0x002CE520
        LoadSS(c, 0, R32(0x8DDAA8u));  // 00337009 movss xmm0, dword ptr [0x008DDAA8]
        c.esi = Pop(c);  // 00337011 pop esi
        W32(c.edi + 0x38u, c.xmm[0].u[0]);  // 00337012 movss [edi+0x38], xmm0
        c.edi = Pop(c);  // 00337017 pop edi
        return Ret(c, 0x4);  // 00337018 ret 0x04
    }
    LoadSS(c, 0, R32(c.edi + 0x38u));  // 0033701B movss xmm0, dword ptr [edi+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EE38u);  // 00337020 addss xmm0, [0x0083EE38]
    LoadSS(c, 1, R32(0x8DDAA8u));  // 00337028 movss xmm1, dword ptr [0x008DDAA8]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00337047;  // 00337033 jbe 0x00337047
    c.esi = R32(0x95F4CCu);  // 00337035 mov esi, [0x0095F4CC]
    W32(c.edi + 0x40u, 0x5u);  // 0033703B mov dword ptr [edi+0x40], 0x05
    CallAt(c, 0x002C8BC0, 0x00337047);  // 00337042 call 0x002C8BC0
loc_00337047:
    c.esi = Pop(c);  // 00337047 pop esi
loc_00337048:
    c.edi = Pop(c);  // 00337048 pop edi
    return Ret(c, 0x4);  // 00337049 ret 0x04
}

// AutosaveMenu_OnSelect (00337FD0): picks the save slot when no dialog is up
void AutosaveMenu_OnSelect(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00337FD0 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00337FD5 mov edx, [eax+0x0C]
    if (int32_t(c.edx) < 0) {  // 00337FDA jnl 0x00337FF3
        c.eax = R32(c.esp + 0x4u);  // 00337FDC mov eax, [esp+0x04]
        W8(c.ecx + 0x37u, uint8_t(0x1u));  // 00337FE0 mov byte ptr [ecx+0x37], 0x01
        W32(c.ecx + 0x44u, 0x2u);  // 00337FE4 mov dword ptr [ecx+0x44], 0x02
        W32(c.ecx + 0x4Cu, c.eax);  // 00337FEB mov [ecx+0x4C], eax
        CallAt(c, 0x00337F00, 0x00337FF3);  // 00337FEE call 0x00337F00
    }
    return Ret(c, 0x4);  // 00337FF3 ret 0x04
}

// AutosaveDlg_SelectSlotNo (003380D0): answers no and picks the remembered slot
void AutosaveDlg_SelectSlotNo(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 003380D0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003380D5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 003380D8 mov edx, [ecx+0x1C]
    W32(c.edx + 0x48u, 0x0u);  // 003380DB mov dword ptr [edx+0x48], 0x00
    c.eax = R32(0x95F8FCu);  // 003380E2 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003380E7 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x1Cu);  // 003380EA mov ecx, [ecx+0x1C]
    c.eax = R32(c.ecx + 0x4Cu);  // 003380ED mov eax, [ecx+0x4C]
    CallAt(c, 0x00337F00, 0x003380F5);  // 003380F0 call 0x00337F00
    SetLow8(c.eax, 0u);  // 003380F5 xor al, al
    return Ret(c);  // 003380F7 ret
}

// AutosaveDlg_SelectCurrentSlot (00338190): answers yes and picks the current slot
void AutosaveDlg_SelectCurrentSlot(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 00338190 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00338195 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00338198 mov edx, [ecx+0x1C]
    W32(c.edx + 0x44u, 0x2u);  // 0033819B mov dword ptr [edx+0x44], 0x02
    c.eax = R32(0x95F8FCu);  // 003381A2 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003381A7 mov ecx, [eax+0x04]
    c.eax = R32(0x8DCE40u);  // 003381AA mov eax, [0x008DCE40]
    c.ecx = R32(c.ecx + 0x1Cu);  // 003381AF mov ecx, [ecx+0x1C]
    CallAt(c, 0x00337F00, 0x003381B7);  // 003381B2 call 0x00337F00
    SetLow8(c.eax, 0u);  // 003381B7 xor al, al
    return Ret(c);  // 003381B9 ret
}

// AutosaveDlg_CheckStorage (00338300): clears the result and checks the storage again
void AutosaveDlg_CheckStorage(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 00338300 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00338305 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00338308 mov edx, [ecx+0x1C]
    W32(c.edx + 0x44u, 0x0u);  // 0033830B mov dword ptr [edx+0x44], 0x00
    c.eax = R32(0x95F8FCu);  // 00338312 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00338317 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 0033831A push esi
    c.esi = R32(c.ecx + 0x1Cu);  // 0033831B mov esi, [ecx+0x1C]
    CallAt(c, 0x00333EE0, 0x00338323);  // 0033831E call 0x00333EE0
    SetLow8(c.eax, 0u);  // 00338323 xor al, al
    c.esi = Pop(c);  // 00338325 pop esi
    return Ret(c);  // 00338326 ret
}

// SaveDlg_ShowCheckWarningAndRetry (00338470): shows MEM_PS2_CHECK_WARNING and checks the startup storage again
void SaveDlg_ShowCheckWarningAndRetry(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F8F8u);  // 00338470 mov eax, [0x0095F8F8]
    if (c.eax != 0) {  // 00338477 jz 0x00338481
        c.eax = R32(c.eax + 0x4u);  // 00338479 mov eax, [eax+0x04]
        c.eax = R32(c.eax + 0x40u);  // 0033847C mov eax, [eax+0x40]
        goto loc_0033848D;  // 0033847F jmp 0x0033848D
    }
    c.ecx = R32(0x95F8FCu);  // 00338481 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 00338487 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x1Cu);  // 0033848A mov eax, [edx+0x1C]
loc_0033848D:
    Push(c, c.edi);  // 0033848D push edi
    Push(c, 0x1u);  // 0033848E push 0x01
    Push(c, 0x82DFEBu);  // 00338490 push 0x82DFEB
    Push(c, 0x0u);  // 00338495 push 0x00
    W8(c.eax + 0x41u, uint8_t(0x0u));  // 00338497 mov byte ptr [eax+0x41], 0x00
    c.eax = R32(0x95F900u);  // 0033849B mov eax, [0x0095F900]
    Push(c, 0x0u);  // 003384A0 push 0x00
    Push(c, c.eax);  // 003384A2 push eax
    c.eax = 0x82AD30u;  // 003384A3 mov eax, 0x82AD30
    CallAt(c, 0x003319E0, 0x003384AD);  // 003384A8 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003384AD mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003384B2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003384B5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003384B9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003384BC setnz cl
    SetLow8(c.eax, 0x1u);  // 003384BF mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003384C1 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x003384C9);  // 003384C4 call 0x0031F4B0
    c.eax = R32(0x95F8F8u);  // 003384C9 mov eax, [0x0095F8F8]
    ua = c.eax;
    c.edi = Pop(c);  // 003384D0 pop edi
    if (ua != 0) {  // 003384D1 jz 0x003384DB
        c.eax = R32(c.eax + 0x4u);  // 003384D3 mov eax, [eax+0x04]
        c.eax = R32(c.eax + 0x40u);  // 003384D6 mov eax, [eax+0x40]
        goto loc_003384E7;  // 003384D9 jmp 0x003384E7
    }
    c.ecx = R32(0x95F8FCu);  // 003384DB mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 003384E1 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x1Cu);  // 003384E4 mov eax, [edx+0x1C]
loc_003384E7:
    Push(c, c.eax);  // 003384E7 push eax
    CallAt(c, 0x003346E0, 0x003384ED);  // 003384E8 call 0x003346E0
    c.eax = R32(0x95F8F8u);  // 003384ED mov eax, [0x0095F8F8]
    if (c.eax != 0) {  // 003384F4 jz 0x00338503
        c.eax = R32(c.eax + 0x4u);  // 003384F6 mov eax, [eax+0x04]
        c.eax = R32(c.eax + 0x40u);  // 003384F9 mov eax, [eax+0x40]
        W8(c.eax + 0x3Cu, uint8_t(0x0u));  // 003384FC mov byte ptr [eax+0x3C], 0x00
        SetLow8(c.eax, 0u);  // 00338500 xor al, al
        return Ret(c);  // 00338502 ret
    }
    c.ecx = R32(0x95F8FCu);  // 00338503 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 00338509 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x1Cu);  // 0033850C mov eax, [edx+0x1C]
    W8(c.eax + 0x3Cu, uint8_t(0x0u));  // 0033850F mov byte ptr [eax+0x3C], 0x00
    SetLow8(c.eax, 0u);  // 00338513 xor al, al
    return Ret(c);  // 00338515 ret
}

// ProfileDlg_SelectProfile (003388C0): clears the result and selects the remembered profile
void ProfileDlg_SelectProfile(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 003388C0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 003388C5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 003388C8 mov edx, [ecx+0x3C]
    W32(c.edx + 0x4Cu, 0x0u);  // 003388CB mov dword ptr [edx+0x4C], 0x00
    c.eax = R32(0x95F8F8u);  // 003388D2 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 003388D7 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 003388DA mov eax, [ecx+0x3C]
    Push(c, c.eax);  // 003388DD push eax
    c.eax = R32(c.eax + 0x50u);  // 003388DE mov eax, [eax+0x50]
    CallAt(c, 0x00338710, 0x003388E6);  // 003388E1 call 0x00338710
    return Ret(c);  // 003388E6 ret
}

// ProfileMenu_CheckStorage (00338960): checks the storage device and moves the profile menu to its next step
void ProfileMenu_CheckStorage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F480u);  // 00338960 mov eax, [0x0095F480]
    c.esp = c.esp - 0x20u;  // 00338965 sub esp, 0x20
    Push(c, c.ebx);  // 00338968 push ebx
    CallAt(c, 0x0031ACF0, 0x0033896E);  // 00338969 call 0x0031ACF0
    c.ebx = 0u;  // 0033896E xor ebx, ebx
    Push(c, 0x8u);  // 00338970 push 0x08
    W8(c.esi + 0x95u, uint8_t((c.ebx & 0xFF)));  // 00338972 mov byte ptr [esi+0x95], bl
    W8(c.esi + 0x96u, uint8_t((c.ebx & 0xFF)));  // 00338978 mov byte ptr [esi+0x96], bl
    W8(c.esi + 0x37u, uint8_t((c.ebx & 0xFF)));  // 0033897E mov byte ptr [esi+0x37], bl
    CallAt(c, 0x000D0C90, 0x00338986);  // 00338981 call 0x000D0C90
    c.eax = c.esp + 0x8u;  // 00338986 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0033898A push eax
    W8(c.esi + 0x61u, uint8_t((c.ebx & 0xFF)));  // 0033898B mov byte ptr [esi+0x61], bl
    CallAt(c, 0x000D1B40, 0x00338993);  // 0033898E call 0x000D1B40
    c.esp = c.esp + 0x8u;  // 00338993 add esp, 0x08
    if (c.eax != 0xFFFFFFFEu) {  // 00338999 jz 0x003389A5
        if (c.eax != c.ebx) goto loc_003389DC;  // 0033899D jnz 0x003389DC
        if (R32(c.esp + 0x1Cu) != c.ebx) goto loc_003389DC;  // 003389A3 jnz 0x003389DC
    }
    c.eax = R32(c.esi + 0x4Cu);  // 003389A5 mov eax, [esi+0x4C]
    if (c.eax != 0x1u) goto loc_003389C0;  // 003389AB jnz 0x003389C0
loc_003389AD:
    c.eax = c.esi;  // 003389AD mov eax, esi
    CallAt(c, 0x00312850, 0x003389B4);  // 003389AF call 0x00312850
    W32(c.esi + 0x48u, 0x1u);  // 003389B4 mov dword ptr [esi+0x48], 0x01
    c.ebx = Pop(c);  // 003389BB pop ebx
    c.esp = c.esp + 0x20u;  // 003389BC add esp, 0x20
    return Ret(c);  // 003389BF ret
loc_003389C0:
    if (c.eax == 0x2u) goto loc_00338A2C;  // 003389C3 jz 0x00338A2C
    if (c.eax != c.ebx) {  // 003389C7 jz 0x003389CE
        if (c.eax != 0x3u) goto loc_00338A3B;  // 003389CC jnz 0x00338A3B
    }
    W8(c.esi + 0x37u, uint8_t(0x1u));  // 003389CE mov byte ptr [esi+0x37], 0x01
    CallAt(c, 0x003351E0, 0x003389D7);  // 003389D2 call 0x003351E0
    c.ebx = Pop(c);  // 003389D7 pop ebx
    c.esp = c.esp + 0x20u;  // 003389D8 add esp, 0x20
    return Ret(c);  // 003389DB ret
loc_003389DC:
    if (uint32_t(R8(0x8DD1D0u)) == (c.ebx & 0xFF)) {  // 003389E2 jnz 0x003389ED
        CallAt(c, 0x00335460, 0x003389E9);  // 003389E4 call 0x00335460
        if ((c.eax & 0xFF) == 0) goto loc_00338A3B;  // 003389EB jz 0x00338A3B
    }
    CallAt(c, 0x0030C300, 0x003389F2);  // 003389ED call 0x0030C300
    if ((c.eax & 0xFF) != 0) goto loc_00338A36;  // 003389F4 jnz 0x00338A36
    ua = R32(c.esi + 0x48u); ub = 0x2u;
    W8(c.esi + 0x39u, uint8_t((c.ebx & 0xFF)));  // 003389FA mov byte ptr [esi+0x39], bl
    if (ua != ub) goto loc_00338A16;  // 003389FD jnz 0x00338A16
    if (R32(c.esi + 0x4Cu) != 0x3u) goto loc_00338A16;  // 00338A03 jnz 0x00338A16
    c.eax = R32(c.esi + 0x50u);  // 00338A05 mov eax, [esi+0x50]
    Push(c, c.esi);  // 00338A08 push esi
    W8(c.esi + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00338A09 mov byte ptr [esi+0x34], bl
    CallAt(c, 0x00338710, 0x00338A11);  // 00338A0C call 0x00338710
    c.ebx = Pop(c);  // 00338A11 pop ebx
    c.esp = c.esp + 0x20u;  // 00338A12 add esp, 0x20
    return Ret(c);  // 00338A15 ret
loc_00338A16:
    c.eax = R32(c.esi + 0x4Cu);  // 00338A16 mov eax, [esi+0x4C]
    if (c.eax == c.ebx) goto loc_003389AD;  // 00338A1B jz 0x003389AD
    if (c.eax == 0x3u) goto loc_003389AD;  // 00338A20 jz 0x003389AD
    if (c.eax == 0x1u) goto loc_003389AD;  // 00338A25 jz 0x003389AD
    if (c.eax != 0x2u) goto loc_00338A3B;  // 00338A2A jnz 0x00338A3B
loc_00338A2C:
    CallAt(c, 0x003352D0, 0x00338A31);  // 00338A2C call 0x003352D0
    c.ebx = Pop(c);  // 00338A31 pop ebx
    c.esp = c.esp + 0x20u;  // 00338A32 add esp, 0x20
    return Ret(c);  // 00338A35 ret
loc_00338A36:
    CallAt(c, 0x00335180, 0x00338A3B);  // 00338A36 call 0x00335180
loc_00338A3B:
    c.ebx = Pop(c);  // 00338A3B pop ebx
    c.esp = c.esp + 0x20u;  // 00338A3C add esp, 0x20
    return Ret(c);  // 00338A3F ret
}

}  // namespace decomp

DECOMP_FUNC(0030BE60) { decomp::FE_BonusChapterImageIndex(ctx); }
DECOMP_FUNC(0030C1A0) { decomp::Profile_StoreMissionStats(ctx); }
DECOMP_FUNC(0030C690) { decomp::ChapterMenu_AdvanceCheatStepB(ctx); }
DECOMP_FUNC(0030C6C0) { decomp::ChapterMenu_AdvanceCheatStepA(ctx); }
DECOMP_FUNC(0030CEE0) { decomp::AutosaveDlg_ReturnFalse_30CEE0(ctx); }
DECOMP_FUNC(0030CF70) { decomp::AutosaveMenu_ResetSlotsAndRefresh(ctx); }
DECOMP_FUNC(0030CF90) { decomp::MissionDlg_ReturnTrue_30CF90(ctx); }
DECOMP_FUNC(0030D040) { decomp::StorageDlg_ReturnTrue_30D040(ctx); }
DECOMP_FUNC(0030D130) { decomp::ProfileDlg_ReturnTrue_30D130(ctx); }
DECOMP_FUNC(0030D2E0) { decomp::ProfileDlg_ReturnFalse_30D2E0(ctx); }
DECOMP_FUNC(0030E6A0) { decomp::OptionsDlg_ReturnTrue_30E6A0(ctx); }
DECOMP_FUNC(0030EF00) { decomp::UIScreenMgr_PushScreen(ctx); }
DECOMP_FUNC(0030F000) { decomp::UIMenu_EmptyHook_30F000(ctx); }
DECOMP_FUNC(0030F010) { decomp::UIMenu_EmptyHook_30F010(ctx); }
DECOMP_FUNC(0030F620) { decomp::UIProgress_GetFraction(ctx); }
DECOMP_FUNC(0030F830) { decomp::UIText_SetAllLineColors(ctx); }
DECOMP_FUNC(0030F860) { decomp::UIText_SetLineColor(ctx); }
DECOMP_FUNC(0030FB50) { decomp::UIElement_ClearTweenFlags(ctx); }
DECOMP_FUNC(0030FC50) { decomp::UIElement_CopyRect(ctx); }
DECOMP_FUNC(0030FDC0) { decomp::UI_SetFullscreenQuadRect(ctx); }
DECOMP_FUNC(00311AD0) { decomp::HudManager_EmptyHook(ctx); }
DECOMP_FUNC(00312580) { decomp::ProfileDlg_ConfirmReboot(ctx); }
DECOMP_FUNC(003125D0) { decomp::AutosaveDlg_ConfirmReboot(ctx); }
DECOMP_FUNC(00312620) { decomp::SaveMenu_OnDialogButton(ctx); }
DECOMP_FUNC(00312850) { decomp::ProfileMenu_ResetSlotsAndRefresh(ctx); }
DECOMP_FUNC(003129E0) { decomp::BonusConcepts_UpdateUnlockCount(ctx); }
DECOMP_FUNC(00313DB0) { decomp::DialogMgr_ClearFlag8(ctx); }
DECOMP_FUNC(00313DC0) { decomp::DialogMgr_SetFlag8(ctx); }
DECOMP_FUNC(00314AA0) { decomp::UIMenu_ClearRepeatDirection(ctx); }
DECOMP_FUNC(00314E30) { decomp::UIMenu_SetScrollFlags(ctx); }
DECOMP_FUNC(003155E0) { decomp::UIText_GetMaxLineWidth(ctx); }
DECOMP_FUNC(00315CD0) { decomp::Color_Lerp(ctx); }
DECOMP_FUNC(00315DF0) { decomp::UIElement_SetFade(ctx); }
DECOMP_FUNC(003167A0) { decomp::UIPicture_SetQuadColor(ctx); }
DECOMP_FUNC(003167E0) { decomp::UIPicture_MoveQuadBy(ctx); }
DECOMP_FUNC(00316950) { decomp::UIPicture_GetQuadCorners(ctx); }
DECOMP_FUNC(00316A90) { decomp::UIPicture_ScaleQuad(ctx); }
DECOMP_FUNC(00317190) { decomp::Vec2_ClampToBounds(ctx); }
DECOMP_FUNC(00317590) { decomp::HudComponent_SetEnabled(ctx); }
DECOMP_FUNC(00318C90) { decomp::HudManager_ScaleComponents(ctx); }
DECOMP_FUNC(0031A850) { decomp::SpecialMaterialsMenu_Update(ctx); }
DECOMP_FUNC(0031A900) { decomp::FE_BonusCEMainLoadImage(ctx); }
DECOMP_FUNC(0031AC60) { decomp::Save_HasEnoughSpace(ctx); }
DECOMP_FUNC(0031ACF0) { decomp::Save_SetupRequest(ctx); }
DECOMP_FUNC(0031B0C0) { decomp::ChapterMenu_StopMovieIfIdle(ctx); }
DECOMP_FUNC(0031B680) { decomp::ProfileMenu_StopMovieIfIdle(ctx); }
DECOMP_FUNC(0031B6A0) { decomp::LevelMenu_RestoreSelection(ctx); }
DECOMP_FUNC(0031B730) { decomp::FE_BonusConceptLoadImage(ctx); }
DECOMP_FUNC(0031CD50) { decomp::FE_BonusWeaponLoadImage(ctx); }
DECOMP_FUNC(0031D5B0) { decomp::FE_BonusCharacterLoadImage(ctx); }
DECOMP_FUNC(0031D9D0) { decomp::FE_BonusMainLoadImage(ctx); }
DECOMP_FUNC(00320510) { decomp::UIText_MoveLinesBy(ctx); }
DECOMP_FUNC(003205C0) { decomp::UIText_SetScale(ctx); }
DECOMP_FUNC(00325870) { decomp::ProfileMenu_RetrySaveAfterError(ctx); }
DECOMP_FUNC(0032D800) { decomp::FE_SetDifficulty(ctx); }
DECOMP_FUNC(0032ED10) { decomp::SCR_DrawLaunchLoadingScreen(ctx); }
DECOMP_FUNC(00330640) { decomp::FrontEnd_Construct(ctx); }
DECOMP_FUNC(00331C30) { decomp::MainScreen_SetActive(ctx); }
DECOMP_FUNC(00333060) { decomp::SpecialMaterialsMenu_PlayMovie(ctx); }
DECOMP_FUNC(003332F0) { decomp::ChapterMenu_UpdateWithCheat(ctx); }
DECOMP_FUNC(003335A0) { decomp::AutosaveDlg_ShowSaveWarning(ctx); }
DECOMP_FUNC(003335D0) { decomp::AutosaveDlg_ShowDeleteWarning(ctx); }
DECOMP_FUNC(003348F0) { decomp::ProfileDlg_ShowDeleteWarning(ctx); }
DECOMP_FUNC(00334B10) { decomp::FE_CheckLoadStorage(ctx); }
DECOMP_FUNC(00334C70) { decomp::ProfileDlg_ShowSaveWarning(ctx); }
DECOMP_FUNC(00335550) { decomp::ProfileScreen_Update(ctx); }
DECOMP_FUNC(00335B10) { decomp::PauseMenu_UnpauseA(ctx); }
DECOMP_FUNC(00335B80) { decomp::PauseMenu_UnpauseB(ctx); }
DECOMP_FUNC(00335BF0) { decomp::PauseMenu_UnpauseC(ctx); }
DECOMP_FUNC(00335C60) { decomp::PauseMenu_UnpauseD(ctx); }
DECOMP_FUNC(00335CD0) { decomp::LoadMenu_Update(ctx); }
DECOMP_FUNC(00336440) { decomp::ExitMenu_Update(ctx); }
DECOMP_FUNC(00336FC0) { decomp::MainMenu_UpdateAttract(ctx); }
DECOMP_FUNC(00337FD0) { decomp::AutosaveMenu_OnSelect(ctx); }
DECOMP_FUNC(003380D0) { decomp::AutosaveDlg_SelectSlotNo(ctx); }
DECOMP_FUNC(00338190) { decomp::AutosaveDlg_SelectCurrentSlot(ctx); }
DECOMP_FUNC(00338300) { decomp::AutosaveDlg_CheckStorage(ctx); }
DECOMP_FUNC(00338470) { decomp::SaveDlg_ShowCheckWarningAndRetry(ctx); }
DECOMP_FUNC(003388C0) { decomp::ProfileDlg_SelectProfile(ctx); }
DECOMP_FUNC(00338960) { decomp::ProfileMenu_CheckStorage(ctx); }
