// script/g_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// R_SetFogColor (00238350)
// R_SetFogColor: the fog's colour (0x008db10c..0x008db114) from three bytes as integers, each times 1/255
// (0x0083eb30)
void R_SetFogColor(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB30u));  // 00238350 movss xmm0, dword ptr [0x0083EB30]
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x4u)));  // 00238358 cvtsi2ss xmm1, [esp+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023835E mulss xmm1, xmm0
    W32(0x8DB10Cu, c.xmm[1].u[0]);  // 00238362 movss [0x008DB10C], xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x8u)));  // 0023836A cvtsi2ss xmm1, [esp+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00238370 mulss xmm1, xmm0
    W32(0x8DB110u, c.xmm[1].u[0]);  // 00238374 movss [0x008DB110], xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0xCu)));  // 0023837C cvtsi2ss xmm1, [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00238382 mulss xmm1, xmm0
    W32(0x8DB114u, c.xmm[1].u[0]);  // 00238386 movss [0x008DB114], xmm1
    return Ret(c);  // 0023838E ret
}

// HandleTable_CopyC (000148A0)
// HandleTable256_CopyNext (dst): dst's +0xc set to this one's
void HandleTable_CopyC(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 000148A0 mov eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x4u);  // 000148A3 mov ecx, [esp+0x04]
    W32(c.ecx + 0xCu, c.eax);  // 000148A7 mov [ecx+0x0C], eax
    return Ret(c, 0x4);  // 000148AA ret 0x04
}

// HandleTable_CopyString (00014B70)
// the script string +0xc of the argument set from this one's (ScriptString_Copy; ret 4)
void HandleTable_CopyString(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 00014B70 add ecx, 0x0C
    Push(c, c.ecx);  // 00014B73 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00014B74 mov ecx, [esp+0x08]
    c.ecx = c.ecx + 0xCu;  // 00014B78 add ecx, 0x0C
    CallAt(c, 0x0011D600, 0x00014B80);  // 00014B7B call 0x0011D600
    return Ret(c, 0x4);  // 00014B80 ret 0x04
}

// ScrField_Compare (002FAF10)
// ScrField_Compare (a, b, c): 0x2b9a30 (stdcall, a and c; eax 1 when a's or b's first word is 0, else 0)
void ScrField_Compare(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 002FAF10 mov edx, [esp+0x04]
    c.ecx = R32(c.edx);  // 002FAF14 mov ecx, [edx]
    c.eax = 0u;  // 002FAF16 xor eax, eax
    ua = c.ecx;
    c.ecx = R32(c.esp + 0x8u);  // 002FAF1A mov ecx, [esp+0x08]
    Push(c, c.esi);  // 002FAF1E push esi
    if (ua != 0) {  // 002FAF1F jz 0x002FAF26
        if (R32(c.ecx) != 0x0u) goto loc_002FAF2B;  // 002FAF24 jnz 0x002FAF2B
    }
    c.eax = 0x1u;  // 002FAF26 mov eax, 0x01
loc_002FAF2B:
    c.esi = R32(c.esp + 0x10u);  // 002FAF2B mov esi, [esp+0x10]
    Push(c, c.esi);  // 002FAF2F push esi
    Push(c, c.edx);  // 002FAF30 push edx
    CallAt(c, 0x002B9A30, 0x002FAF36);  // 002FAF31 call 0x002B9A30
    c.esi = Pop(c);  // 002FAF36 pop esi
    return Ret(c);  // 002FAF37 ret
}

// ScrField_SetNameAt_002FB0E0 (002FB0E0)
// ScrField_SetName (entity, _, value holder): the script string at off set from the holder, and its name index
// (0x292fe0 of the text past its 6-byte header, or of none) stored next to it
void ScrField_SetNameAt_002FB0E0(X86Context& c) {
    Push(c, c.esi);  // 002FB0E0 push esi
    c.esi = R32(c.esp + 0x10u);  // 002FB0E1 mov esi, [esp+0x10]
    Push(c, c.edi);  // 002FB0E5 push edi
    c.edi = R32(c.esp + 0xCu);  // 002FB0E6 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 002FB0EA push esi
    c.ecx = c.edi + 0x264u;  // 002FB0EB lea ecx, [edi+0x264]
    CallAt(c, 0x0011D600, 0x002FB0F6);  // 002FB0F1 call 0x0011D600
    c.eax = R32(c.esi);  // 002FB0F6 mov eax, [esi]
    if (c.eax != 0) {  // 002FB0FA jz 0x002FB10D
        c.edx = c.eax + 0x6u;  // 002FB0FC lea edx, [eax+0x06]
        CallAt(c, 0x00292FE0, 0x002FB104);  // 002FB0FF call 0x00292FE0
        W32(c.edi + 0x268u, c.eax);  // 002FB104 mov [edi+0x268], eax
        c.edi = Pop(c);  // 002FB10A pop edi
        c.esi = Pop(c);  // 002FB10B pop esi
        return Ret(c);  // 002FB10C ret
    }
    c.edx = 0u;  // 002FB10D xor edx, edx
    CallAt(c, 0x00292FE0, 0x002FB114);  // 002FB10F call 0x00292FE0
    W32(c.edi + 0x268u, c.eax);  // 002FB114 mov [edi+0x268], eax
    c.edi = Pop(c);  // 002FB11A pop edi
    c.esi = Pop(c);  // 002FB11B pop esi
    return Ret(c);  // 002FB11C ret
}

// ScrField_SetNameAt_002FB120 (002FB120)
// ScrField_SetName (entity, _, value holder): the script string at off set from the holder, and its name index
// (0x292fe0 of the text past its 6-byte header, or of none) stored next to it
void ScrField_SetNameAt_002FB120(X86Context& c) {
    Push(c, c.esi);  // 002FB120 push esi
    c.esi = R32(c.esp + 0x10u);  // 002FB121 mov esi, [esp+0x10]
    Push(c, c.edi);  // 002FB125 push edi
    c.edi = R32(c.esp + 0xCu);  // 002FB126 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 002FB12A push esi
    c.ecx = c.edi + 0x274u;  // 002FB12B lea ecx, [edi+0x274]
    CallAt(c, 0x0011D600, 0x002FB136);  // 002FB131 call 0x0011D600
    c.eax = R32(c.esi);  // 002FB136 mov eax, [esi]
    if (c.eax != 0) {  // 002FB13A jz 0x002FB14D
        c.edx = c.eax + 0x6u;  // 002FB13C lea edx, [eax+0x06]
        CallAt(c, 0x00292FE0, 0x002FB144);  // 002FB13F call 0x00292FE0
        W32(c.edi + 0x278u, c.eax);  // 002FB144 mov [edi+0x278], eax
        c.edi = Pop(c);  // 002FB14A pop edi
        c.esi = Pop(c);  // 002FB14B pop esi
        return Ret(c);  // 002FB14C ret
    }
    c.edx = 0u;  // 002FB14D xor edx, edx
    CallAt(c, 0x00292FE0, 0x002FB154);  // 002FB14F call 0x00292FE0
    W32(c.edi + 0x278u, c.eax);  // 002FB154 mov [edi+0x278], eax
    c.edi = Pop(c);  // 002FB15A pop edi
    c.esi = Pop(c);  // 002FB15B pop esi
    return Ret(c);  // 002FB15C ret
}

// ScrField_SetHealth (002FB1C0)
// ScrField_SetHealth (entity, _, value holder): a value of 0 or less warned about (0x2a93d0 with the entity's number
// +0x224 and its name +0x264); the health and max health (+0x350, +0x354) set when the health is above 0 or the max
// is 0
void ScrField_SetHealth(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002FB1C0 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 002FB1C4 push esi
    c.esi = R32(c.esp + 0x8u);  // 002FB1C5 mov esi, [esp+0x08]
    Push(c, c.edi);  // 002FB1C9 push edi
    c.edi = R32(c.eax);  // 002FB1CA mov edi, [eax]
    if (int32_t(c.edi) > 0) goto loc_002FB20D;  // 002FB1CE jnle 0x002FB20D
    c.eax = R32(c.esi + 0x264u);  // 002FB1D0 mov eax, [esi+0x264]
    if (c.eax == 0) goto loc_002FB1F2;  // 002FB1D8 jz 0x002FB1F2
    c.eax = c.eax + 0x6u;  // 002FB1DA add eax, 0x06
    if (c.eax == 0) goto loc_002FB1F2;  // 002FB1DD jz 0x002FB1F2
    c.eax = R32(c.esi + 0x264u);  // 002FB1DF mov eax, [esi+0x264]
    if (c.eax != 0) {  // 002FB1E7 jz 0x002FB1EE
        c.eax = c.eax + 0x6u;  // 002FB1E9 add eax, 0x06
        goto loc_002FB1F7;  // 002FB1EC jmp 0x002FB1F7
    }
    c.eax = 0u;  // 002FB1EE xor eax, eax
    goto loc_002FB1F7;  // 002FB1F0 jmp 0x002FB1F7
loc_002FB1F2:
    c.eax = 0x832314u;  // 002FB1F2 mov eax, 0x832314
loc_002FB1F7:
    c.ecx = R32(c.esi + 0x224u);  // 002FB1F7 mov ecx, [esi+0x224]
    Push(c, c.eax);  // 002FB1FD push eax
    Push(c, c.ecx);  // 002FB1FE push ecx
    Push(c, c.edi);  // 002FB1FF push edi
    Push(c, 0x8322C8u);  // 002FB200 push 0x8322C8
    CallAt(c, 0x002A93D0, 0x002FB20A);  // 002FB205 call 0x002A93D0
    c.esp = c.esp + 0x10u;  // 002FB20A add esp, 0x10
loc_002FB20D:
    c.eax = R32(c.esi + 0x350u);  // 002FB20D mov eax, [esi+0x350]
    if (int32_t(c.eax) <= 0) {  // 002FB215 jnle 0x002FB221
        c.eax = R32(c.esi + 0x354u);  // 002FB217 mov eax, [esi+0x354]
        if (c.eax != 0) goto loc_002FB22D;  // 002FB21F jnz 0x002FB22D
    }
    W32(c.esi + 0x354u, c.edi);  // 002FB221 mov [esi+0x354], edi
    W32(c.esi + 0x350u, c.edi);  // 002FB227 mov [esi+0x350], edi
loc_002FB22D:
    c.edi = Pop(c);  // 002FB22D pop edi
    c.esi = Pop(c);  // 002FB22E pop esi
    return Ret(c);  // 002FB22F ret
}

// G_UpdateEntityStringHashes (002FB310)
// the six script-string fields' name hashes (each hash in the word after it, its text at the string + 6); the last
// in eax
void G_UpdateEntityStringHashes(X86Context& c) {
    c.eax = R32(c.esi + 0x25Cu);  // 002FB310 mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 002FB318 jz 0x002FB31F
        c.edx = c.eax + 0x6u;  // 002FB31A lea edx, [eax+0x06]
        goto loc_002FB321;  // 002FB31D jmp 0x002FB321
    }
    c.edx = 0u;  // 002FB31F xor edx, edx
loc_002FB321:
    CallAt(c, 0x00292FE0, 0x002FB326);  // 002FB321 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 002FB326 mov [esi+0x260], eax
    c.eax = R32(c.esi + 0x274u);  // 002FB32C mov eax, [esi+0x274]
    if (c.eax != 0) {  // 002FB334 jz 0x002FB33B
        c.edx = c.eax + 0x6u;  // 002FB336 lea edx, [eax+0x06]
        goto loc_002FB33D;  // 002FB339 jmp 0x002FB33D
    }
    c.edx = 0u;  // 002FB33B xor edx, edx
loc_002FB33D:
    CallAt(c, 0x00292FE0, 0x002FB342);  // 002FB33D call 0x00292FE0
    W32(c.esi + 0x278u, c.eax);  // 002FB342 mov [esi+0x278], eax
    c.eax = R32(c.esi + 0x264u);  // 002FB348 mov eax, [esi+0x264]
    if (c.eax != 0) {  // 002FB350 jz 0x002FB357
        c.edx = c.eax + 0x6u;  // 002FB352 lea edx, [eax+0x06]
        goto loc_002FB359;  // 002FB355 jmp 0x002FB359
    }
    c.edx = 0u;  // 002FB357 xor edx, edx
loc_002FB359:
    CallAt(c, 0x00292FE0, 0x002FB35E);  // 002FB359 call 0x00292FE0
    W32(c.esi + 0x268u, c.eax);  // 002FB35E mov [esi+0x268], eax
    c.eax = R32(c.esi + 0x26Cu);  // 002FB364 mov eax, [esi+0x26C]
    if (c.eax != 0) {  // 002FB36C jz 0x002FB373
        c.edx = c.eax + 0x6u;  // 002FB36E lea edx, [eax+0x06]
        goto loc_002FB375;  // 002FB371 jmp 0x002FB375
    }
    c.edx = 0u;  // 002FB373 xor edx, edx
loc_002FB375:
    CallAt(c, 0x00292FE0, 0x002FB37A);  // 002FB375 call 0x00292FE0
    W32(c.esi + 0x270u, c.eax);  // 002FB37A mov [esi+0x270], eax
    c.eax = R32(c.esi + 0x27Cu);  // 002FB380 mov eax, [esi+0x27C]
    if (c.eax != 0) {  // 002FB388 jz 0x002FB38F
        c.edx = c.eax + 0x6u;  // 002FB38A lea edx, [eax+0x06]
        goto loc_002FB391;  // 002FB38D jmp 0x002FB391
    }
    c.edx = 0u;  // 002FB38F xor edx, edx
loc_002FB391:
    CallAt(c, 0x00292FE0, 0x002FB396);  // 002FB391 call 0x00292FE0
    W32(c.esi + 0x280u, c.eax);  // 002FB396 mov [esi+0x280], eax
    c.eax = R32(c.esi + 0x284u);  // 002FB39C mov eax, [esi+0x284]
    if (c.eax != 0) {  // 002FB3A4 jz 0x002FB3B5
        c.edx = c.eax + 0x6u;  // 002FB3A6 lea edx, [eax+0x06]
        CallAt(c, 0x00292FE0, 0x002FB3AE);  // 002FB3A9 call 0x00292FE0
        W32(c.esi + 0x288u, c.eax);  // 002FB3AE mov [esi+0x288], eax
        return Ret(c);  // 002FB3B4 ret
    }
    c.edx = 0u;  // 002FB3B5 xor edx, edx
    CallAt(c, 0x00292FE0, 0x002FB3BC);  // 002FB3B7 call 0x00292FE0
    W32(c.esi + 0x288u, c.eax);  // 002FB3BC mov [esi+0x288], eax
    return Ret(c);  // 002FB3C2 ret
}

// ScrField_GetIndexOrDefault (002FB600)
// ScrField_GetIndexOrDefault (out): 0x2f6160's value, or 0x8dda38's when it gives -1
void ScrField_GetIndexOrDefault(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    CallAt(c, 0x002F6160, 0x002FB605);  // 002FB600 call 0x002F6160
    c.ecx = c.eax;  // 002FB605 mov ecx, eax
    ua = c.ecx; ub = 0xFFFFFFFFu;
    c.eax = R32(c.esp + 0x4u);  // 002FB60A mov eax, [esp+0x04]
    if (ua == ub) {  // 002FB60E jnz 0x002FB616
        c.ecx = R32(0x8DDA38u);  // 002FB610 mov ecx, [0x008DDA38]
    }
    W32(c.eax, c.ecx);  // 002FB616 mov [eax], ecx
    return Ret(c);  // 002FB618 ret
}

// ScrField_GetWeaponName (002FBAD0)
// ScrField_GetWeaponName (string, weapon id): the weapon def (0x95f4d8, 0x95f4d4 the last index) whose id (+4)
// matches; its name (+0x57c) set into the string, or 0x82dfeb when none. The game keeps only the index's low byte,
// so the first def counts as none. Returns the string
void ScrField_GetWeaponName(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4D4u);  // 002FBAD0 mov ecx, [0x0095F4D4]
    Push(c, c.esi);  // 002FBAD6 push esi
    c.esi = R32(0x95F4D8u);  // 002FBAD7 mov esi, [0x0095F4D8]
    c.eax = 0u;  // 002FBADD xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 002FBAE1 push edi
    if (int32_t(ua) < 0) goto loc_002FBAF5;  // 002FBAE2 jl 0x002FBAF5
    c.edx = R32(c.esp + 0x10u);  // 002FBAE4 mov edx, [esp+0x10]
loc_002FBAE8:
    c.edi = R32(c.esi + c.eax * 4);  // 002FBAE8 mov edi, [esi+eax*4]
    if (c.edx == R32(c.edi + 0x4u)) goto loc_002FBAF7;  // 002FBAEE jz 0x002FBAF7
    c.eax = c.eax + 1u;  // 002FBAF0 inc eax
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002FBAE8;  // 002FBAF3 jle 0x002FBAE8
loc_002FBAF5:
    SetLow8(c.eax, 0u);  // 002FBAF5 xor al, al
loc_002FBAF7:
    c.eax = (c.eax & 0xFF);  // 002FBAF7 movzx eax, al
    if (c.eax == 0) {  // 002FBAFC jnz 0x002FBB13
        c.esi = R32(c.esp + 0xCu);  // 002FBAFE mov esi, [esp+0x0C]
        Push(c, 0x82DFEBu);  // 002FBB02 push 0x82DFEB
        c.ecx = c.esi;  // 002FBB07 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x002FBB0E);  // 002FBB09 call 0x0011EB50
        c.edi = Pop(c);  // 002FBB0E pop edi
        c.eax = c.esi;  // 002FBB0F mov eax, esi
        c.esi = Pop(c);  // 002FBB11 pop esi
        return Ret(c);  // 002FBB12 ret
    }
    c.eax = R32(c.esi + c.eax * 4);  // 002FBB13 mov eax, [esi+eax*4]
    c.ecx = R32(c.eax + 0x57Cu);  // 002FBB16 mov ecx, [eax+0x57C]
    c.esi = R32(c.esp + 0xCu);  // 002FBB1C mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 002FBB20 push ecx
    c.ecx = c.esi;  // 002FBB21 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FBB28);  // 002FBB23 call 0x0011EB50
    c.edi = Pop(c);  // 002FBB28 pop edi
    c.eax = c.esi;  // 002FBB29 mov eax, esi
    c.esi = Pop(c);  // 002FBB2B pop esi
    return Ret(c);  // 002FBB2C ret
}

// FE_ClearSplitTimes (0030CFB0)
// the two texts of a split play time (esi +0x40, +0x44) set to the empty string 0x82dfeb (their vtable +0x78)
void FE_ClearSplitTimes(X86Context& c) {
    c.ecx = R32(c.esi + 0x40u);  // 0030CFB0 mov ecx, [esi+0x40]
    c.eax = R32(c.ecx);  // 0030CFB3 mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0030CFB5 push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0030CFBD);  // 0030CFBA call [eax+0x78]
    c.ecx = R32(c.esi + 0x44u);  // 0030CFBD mov ecx, [esi+0x44]
    c.edx = R32(c.ecx);  // 0030CFC0 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0030CFC2 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0030CFCA);  // 0030CFC7 call [edx+0x78]
    return Ret(c);  // 0030CFCA ret
}

// Nop (0030E770)
// an empty method
void Nop(X86Context& c) {
    return Ret(c);  // 0030E770 ret
}

// UIMenuItem_SetByteAndRefresh (0030F090)
// UIMenuItem_SetVisible (on): the byte +0x14 set, then vtable +0x94 (ret 4)
void UIMenuItem_SetByteAndRefresh(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0030F090 mov al, byte ptr [esp+0x04]
    c.edx = R32(c.ecx);  // 0030F094 mov edx, [ecx]
    W8(c.ecx + 0x16u, uint8_t((c.eax & 0xFF)));  // 0030F096 mov byte ptr [ecx+0x16], al
    CallAt(c, R32(c.edx + 0x94u), 0x0030F09F);  // 0030F099 call [edx+0x94]
    return Ret(c, 0x4);  // 0030F09F ret 0x04
}

// UIMenu_SetActive (0030F0B0)
// UIMenu_SetSelectable (on, arg): the byte +0x15 set, vtable +0x94, then when it is set vtable +0x98 with arg (ret 8)
void UIMenu_SetActive(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0030F0B0 mov al, byte ptr [esp+0x04]
    Push(c, c.esi);  // 0030F0B4 push esi
    c.esi = c.ecx;  // 0030F0B5 mov esi, ecx
    c.edx = R32(c.esi);  // 0030F0B7 mov edx, [esi]
    W8(c.esi + 0x15u, uint8_t((c.eax & 0xFF)));  // 0030F0B9 mov byte ptr [esi+0x15], al
    CallAt(c, R32(c.edx + 0x94u), 0x0030F0C2);  // 0030F0BC call [edx+0x94]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x15u)));  // 0030F0C2 mov al, byte ptr [esi+0x15]
    if ((c.eax & 0xFF) != 0) {  // 0030F0C7 jz 0x0030F0D8
        c.ecx = R32(c.esp + 0xCu);  // 0030F0C9 mov ecx, [esp+0x0C]
        c.eax = R32(c.esi);  // 0030F0CD mov eax, [esi]
        Push(c, c.ecx);  // 0030F0CF push ecx
        c.ecx = c.esi;  // 0030F0D0 mov ecx, esi
        CallAt(c, R32(c.eax + 0x98u), 0x0030F0D8);  // 0030F0D2 call [eax+0x98]
    }
    c.esi = Pop(c);  // 0030F0D8 pop esi
    return Ret(c, 0x8);  // 0030F0D9 ret 0x08
}

// PauseMenu_Select (00329FA0)
// PauseMenu_Select (i): when the HUD's fade (+0x40 of 0x95f900's +0x1c) is at least 0x83eafc and i is below the
// count (+0x34), the handler +0x38[i] runs (eax i) and, when it returns true, the pause menu closes (0x31f6e0, eax
// 0x95f900) (ret 4)
void PauseMenu_Select(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00329FA0 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0x1Cu);  // 00329FA5 mov edx, [eax+0x1C]
    LoadSS(c, 0, R32(c.edx + 0x40u));  // 00329FA8 movss xmm0, dword ptr [edx+0x40]
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_00329FD1;  // 00329FB4 jb 0x00329FD1
    c.eax = R32(c.esp + 0x4u);  // 00329FB6 mov eax, [esp+0x04]
    if (int32_t(c.eax) >= int32_t(R32(c.ecx + 0x34u))) goto loc_00329FD1;  // 00329FBD jnl 0x00329FD1
    CallAt(c, R32(c.ecx + c.eax * 4 + 0x38u), 0x00329FC3);  // 00329FBF call [ecx+eax*4+0x38]
    if ((c.eax & 0xFF) == 0) goto loc_00329FD1;  // 00329FC5 jz 0x00329FD1
    c.eax = R32(0x95F900u);  // 00329FC7 mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x00329FD1);  // 00329FCC call 0x0031F6E0
loc_00329FD1:
    return Ret(c, 0x4);  // 00329FD1 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00238350) { decomp::exact::R_SetFogColor(ctx); }
DECOMP_FUNC(000148A0) { decomp::exact::HandleTable_CopyC(ctx); }
DECOMP_FUNC(00014B70) { decomp::exact::HandleTable_CopyString(ctx); }
DECOMP_FUNC(002FAF10) { decomp::exact::ScrField_Compare(ctx); }
DECOMP_FUNC(002FB0E0) { decomp::exact::ScrField_SetNameAt_002FB0E0(ctx); }
DECOMP_FUNC(002FB120) { decomp::exact::ScrField_SetNameAt_002FB120(ctx); }
DECOMP_FUNC(002FB1C0) { decomp::exact::ScrField_SetHealth(ctx); }
DECOMP_FUNC(002FB310) { decomp::exact::G_UpdateEntityStringHashes(ctx); }
DECOMP_FUNC(002FB600) { decomp::exact::ScrField_GetIndexOrDefault(ctx); }
DECOMP_FUNC(002FBAD0) { decomp::exact::ScrField_GetWeaponName(ctx); }
DECOMP_FUNC(0030CFB0) { decomp::exact::FE_ClearSplitTimes(ctx); }
DECOMP_FUNC(0030E770) { decomp::exact::Nop(ctx); }
DECOMP_FUNC(0030F090) { decomp::exact::UIMenuItem_SetByteAndRefresh(ctx); }
DECOMP_FUNC(0030F0B0) { decomp::exact::UIMenu_SetActive(ctx); }
DECOMP_FUNC(00329FA0) { decomp::exact::PauseMenu_Select(ctx); }
