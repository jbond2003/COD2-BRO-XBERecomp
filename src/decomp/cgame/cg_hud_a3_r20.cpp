// cgame / cg_hud, agent 3 round 20: small functions (0x317B40, 0x317BA0, 0x317D20, 0x317D70, 0x3187F0, 0x318AB0,
// 0x318DF0, 0x318F70, 0x319010, 0x3192F0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r20(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// HUD_MeterInit (00317B40): (eax the meter) the vtable 0x82908C, enabled, the fields cleared
void HUD_MeterInit(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00317B40 xorps xmm0, xmm0
    c.ecx = 0u;  // 00317B43 xor ecx, ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00317B45 mov byte ptr [eax+0x04], 0x01
    W32(c.eax, 0x82908Cu);  // 00317B49 mov dword ptr [eax], 0x82908C
    W32(c.eax + 0x30u, c.ecx);  // 00317B4F mov [eax+0x30], ecx
    W32(c.eax + 0x8u, c.ecx);  // 00317B52 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00317B55 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00317B58 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00317B5B mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 00317B5E mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 00317B61 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 00317B64 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 00317B67 mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 00317B6A mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 00317B6D mov [eax+0x2C], ecx
    W32(c.eax + 0x34u, c.ecx);  // 00317B70 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 00317B73 mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 00317B76 mov [eax+0x3C], ecx
    W32(c.eax + 0x48u, c.xmm[0].u[0]);  // 00317B79 movss [eax+0x48], xmm0
    W32(c.eax + 0x4Cu, c.xmm[0].u[0]);  // 00317B7E movss [eax+0x4C], xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 00317B83 movss [eax+0x50], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 00317B88 movss [eax+0x54], xmm0
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 00317B8D movss [eax+0x58], xmm0
    W32(c.eax + 0x5Cu, c.xmm[0].u[0]);  // 00317B92 movss [eax+0x5C], xmm0
    W32(c.eax + 0x44u, 0xFFFFFFFFu);  // 00317B97 mov dword ptr [eax+0x44], 0xFFFFFFFF
    return Ret(c);  // 00317B9E ret
}

// HUD_MeterReset (00317BA0): (esi the meter) +0xE4, +0xE8 cleared, +0xE0 set, HudCompMeter_SetCount(0) and +0xEC zero
void HUD_MeterReset(X86Context& c) {
    c.eax = 0u;  // 00317BA0 xor eax, eax
    W32(c.esi + 0xE4u, c.eax);  // 00317BA2 mov [esi+0xE4], eax
    W32(c.esi + 0xE8u, c.eax);  // 00317BA8 mov [esi+0xE8], eax
    Push(c, c.eax);  // 00317BAE push eax
    c.eax = c.esi;  // 00317BAF mov eax, esi
    W8(c.esi + 0xE0u, uint8_t(0x1u));  // 00317BB1 mov byte ptr [esi+0xE0], 0x01
    CallAt(c, 0x00311090, 0x00317BBD);  // 00317BB8 call 0x00311090
    c.xmm[0] = X86Xmm{};  // 00317BBD xorps xmm0, xmm0
    W32(c.esi + 0xECu, c.xmm[0].u[0]);  // 00317BC0 movss [esi+0xEC], xmm0
    return Ret(c);  // 00317BC8 ret
}

// HUD_ListInit (00317D20): (edx the list) the vtable 0x829D0C, enabled, the 0x84 words cleared and the tail fields set
void HUD_ListInit(X86Context& c) {
    c.eax = 0u;  // 00317D20 xor eax, eax
    Push(c, c.edi);  // 00317D22 push edi
    c.edi = c.edx + 0x8u;  // 00317D23 lea edi, [edx+0x08]
    c.ecx = 0x84u;  // 00317D26 mov ecx, 0x84
    W8(c.edx + 0x4u, uint8_t(0x1u));  // 00317D2B mov byte ptr [edx+0x04], 0x01
    W32(c.edx, 0x829D0Cu);  // 00317D2F mov dword ptr [edx], 0x829D0C
    x86_rep_stos(c, kernel::g_base, 4);  // 00317D35 rep stosd
    W32(c.edx + 0x218u, c.eax);  // 00317D37 mov [edx+0x218], eax
    W8(c.edx + 0x224u, uint8_t((c.eax & 0xFF)));  // 00317D3D mov byte ptr [edx+0x224], al
    W8(c.edx + 0x225u, uint8_t((c.eax & 0xFF)));  // 00317D43 mov byte ptr [edx+0x225], al
    W32(c.edx + 0x21Cu, 0xFFFFFFFFu);  // 00317D49 mov dword ptr [edx+0x21C], 0xFFFFFFFF
    W32(c.edx + 0x220u, 0xFFFFFFFEu);  // 00317D53 mov dword ptr [edx+0x220], 0xFFFFFFFE
    c.eax = c.edx;  // 00317D5D mov eax, edx
    c.edi = Pop(c);  // 00317D5F pop edi
    return Ret(c);  // 00317D60 ret
}

// HUD_ClearHandleAndSlot (00317D70): (eax the HUD) +0x13D0..+0x13D8 cleared
void HUD_ClearHandleAndSlot(X86Context& c) {
    c.ecx = 0u;  // 00317D70 xor ecx, ecx
    W16(c.eax + 0x13D0u, uint16_t((c.ecx & 0xFFFF)));  // 00317D72 mov word ptr [eax+0x13D0], cx
    W16(c.eax + 0x13D2u, uint16_t((c.ecx & 0xFFFF)));  // 00317D79 mov word ptr [eax+0x13D2], cx
    W32(c.eax + 0x13D4u, c.ecx);  // 00317D80 mov [eax+0x13D4], ecx
    W32(c.eax + 0x13D8u, c.ecx);  // 00317D86 mov [eax+0x13D8], ecx
    return Ret(c);  // 00317D8C ret
}

// HUD_ItemInit (003187F0): (eax the item) the vtable 0x829664, the fields cleared and +0x10 set
void HUD_ItemInit(X86Context& c) {
    c.ecx = 0u;  // 003187F0 xor ecx, ecx
    W32(c.eax, 0x829664u);  // 003187F2 mov dword ptr [eax], 0x829664
    W32(c.eax + 0x8u, c.ecx);  // 003187F8 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 003187FB mov [eax+0x0C], ecx
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 003187FE mov byte ptr [eax+0x04], cl
    W8(c.eax + 0x10u, uint8_t(0x1u));  // 00318801 mov byte ptr [eax+0x10], 0x01
    return Ret(c);  // 00318805 ret
}

// HUD_TimerInit (00318AB0): (eax the timer) the vtable 0x8299D4, the fields cleared, +0x14 zero and +0x18 the default
void HUD_TimerInit(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB34u));  // 00318AB0 movss xmm0, dword ptr [0x0083EB34]
    c.ecx = 0u;  // 00318AB8 xor ecx, ecx
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 00318ABA movss [eax+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 00318ABF xorps xmm0, xmm0
    W32(c.eax, 0x8299D4u);  // 00318AC2 mov dword ptr [eax], 0x8299D4
    W32(c.eax + 0x8u, c.ecx);  // 00318AC8 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00318ACB mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00318ACE mov [eax+0x10], ecx
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00318AD1 mov byte ptr [eax+0x04], cl
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00318AD4 movss [eax+0x14], xmm0
    return Ret(c);  // 00318AD9 ret
}

// HUD_DrawAmmo (00318DF0): (ecx the item; ret 4) when shown and the game is running, its six children faded (method
// 0x7C) and drawn
void HUD_DrawAmmo(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;  // 00318DF0 sub esp, 0x08
    Push(c, c.edi);  // 00318DF3 push edi
    c.edi = c.ecx;  // 00318DF4 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 00318DF6 mov al, byte ptr [edi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00318F24;  // 00318DFB jz 0x00318F24
    c.xmm[0] = X86Xmm{};  // 00318E01 xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.edi + 0x24u)) goto loc_00318F20;  // 00318E08 jnbe 0x00318F20
    if (c.xmm[0].f[0] > F(c.edi + 0x28u)) goto loc_00318F20;  // 00318E12 jnbe 0x00318F20
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_00318F20;  // 00318E22 jnz 0x00318F20
    c.eax = R32(0x971AA8u);  // 00318E28 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_00318F20;  // 00318E2F jz 0x00318F20
    Push(c, c.ebx);  // 00318E35 push ebx
    Push(c, c.ebp);  // 00318E36 push ebp
    Push(c, c.esi);  // 00318E37 push esi
    c.esi = c.edi + 0x8u;  // 00318E38 lea esi, [edi+0x08]
    c.ebp = 0x6u;  // 00318E3B mov ebp, 0x06
loc_00318E40:
    c.ecx = R32(c.esi);  // 00318E40 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 00318E42 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 00318E44 push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x00318E4C);  // 00318E49 call [eax+0x7C]
    c.esi = c.esi + 0x4u;  // 00318E4C add esi, 0x04
    c.ebp = c.ebp - 1u;  // 00318E4F dec ebp
    if (c.ebp != 0) goto loc_00318E40;  // 00318E50 jnz 0x00318E40
    LoadSS(c, 0, R32(c.edi + 0x24u));  // 00318E52 movss xmm0, dword ptr [edi+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.edi + 0x28u);  // 00318E57 divss xmm0, [edi+0x28]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00318E5C mov byte ptr [esp+0x14], 0x00
    W8(c.esp + 0x15u, uint8_t(0x0u));  // 00318E61 mov byte ptr [esp+0x15], 0x00
    W8(c.esp + 0x16u, uint8_t(0xFFu));  // 00318E66 mov byte ptr [esp+0x16], 0xFF
    W8(c.esp + 0x17u, uint8_t(0x64u));  // 00318E6B mov byte ptr [esp+0x17], 0x64
    c.ebx = R32(c.esp + 0x14u);  // 00318E70 mov ebx, [esp+0x14]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00318E74 movss [esp+0x10], xmm0
    c.esi = c.edi + 0x8u;  // 00318E7A lea esi, [edi+0x08]
    c.ebp = 0x6u;  // 00318E7D mov ebp, 0x06
loc_00318E82:
    c.ecx = R32(c.esi);  // 00318E82 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 00318E84 mov edx, [ecx]
    Push(c, c.ebx);  // 00318E86 push ebx
    CallAt(c, R32(c.edx + 0x70u), 0x00318E8A);  // 00318E87 call [edx+0x70]
    c.esi = c.esi + 0x4u;  // 00318E8A add esi, 0x04
    c.ebp = c.ebp - 1u;  // 00318E8D dec ebp
    if (c.ebp != 0) goto loc_00318E82;  // 00318E8E jnz 0x00318E82
    x87_push(c, double(F(c.esp + 0x10u)));  // 00318E90 fld [esp+0x10]
    c.esi = Pop(c);  // 00318E94 pop esi
    { uint32_t ea = (uint32_t)(0x83EE00u); x87_push(c, kernel::G<double>(ea)); }  // 00318E95 fld [0x0083EE00]
    c.ebp = Pop(c);  // 00318E9B pop ebp
    da = ST_a3_r20(c, 0); db = ST_a3_r20(c, 1); x87_pop(c);  // 00318E9C fcomip st0, st1
    { ST_a3_r20(c, 0) = ST_a3_r20(c, 0); x87_pop(c); }  // 00318E9E fstp st0
    c.ebx = Pop(c);  // 00318EA0 pop ebx
    if (da > db) {  // 00318EA1 jbe 0x00318EAD
        c.ecx = R32(c.edi + 0x8u);  // 00318EA3 mov ecx, [edi+0x08]
        c.eax = R32(c.ecx);  // 00318EA6 mov eax, [ecx]
        Push(c, 0x0u);  // 00318EA8 push 0x00
        CallAt(c, R32(c.eax + 0x7Cu), 0x00318EAD);  // 00318EAA call [eax+0x7C]
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 00318EAD fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EDF8u); x87_push(c, kernel::G<double>(ea)); }  // 00318EB1 fld [0x0083EDF8]
    da = ST_a3_r20(c, 0); db = ST_a3_r20(c, 1); x87_pop(c);  // 00318EB7 fcomip st0, st1
    { ST_a3_r20(c, 0) = ST_a3_r20(c, 0); x87_pop(c); }  // 00318EB9 fstp st0
    if (da > db) {  // 00318EBB jbe 0x00318EC7
        c.ecx = R32(c.edi + 0xCu);  // 00318EBD mov ecx, [edi+0x0C]
        c.edx = R32(c.ecx);  // 00318EC0 mov edx, [ecx]
        Push(c, 0x0u);  // 00318EC2 push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x00318EC7);  // 00318EC4 call [edx+0x7C]
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 00318EC7 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }  // 00318ECB fld [0x0083ECB0]
    da = ST_a3_r20(c, 0); db = ST_a3_r20(c, 1); x87_pop(c);  // 00318ED1 fcomip st0, st1
    { ST_a3_r20(c, 0) = ST_a3_r20(c, 0); x87_pop(c); }  // 00318ED3 fstp st0
    if (da > db) {  // 00318ED5 jbe 0x00318EE1
        c.ecx = R32(c.edi + 0x10u);  // 00318ED7 mov ecx, [edi+0x10]
        c.eax = R32(c.ecx);  // 00318EDA mov eax, [ecx]
        Push(c, 0x0u);  // 00318EDC push 0x00
        CallAt(c, R32(c.eax + 0x7Cu), 0x00318EE1);  // 00318EDE call [eax+0x7C]
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 00318EE1 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EDF0u); x87_push(c, kernel::G<double>(ea)); }  // 00318EE5 fld [0x0083EDF0]
    da = ST_a3_r20(c, 0); db = ST_a3_r20(c, 1); x87_pop(c);  // 00318EEB fcomip st0, st1
    { ST_a3_r20(c, 0) = ST_a3_r20(c, 0); x87_pop(c); }  // 00318EED fstp st0
    if (da > db) {  // 00318EEF jbe 0x00318EFB
        c.ecx = R32(c.edi + 0x14u);  // 00318EF1 mov ecx, [edi+0x14]
        c.edx = R32(c.ecx);  // 00318EF4 mov edx, [ecx]
        Push(c, 0x0u);  // 00318EF6 push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x00318EFB);  // 00318EF8 call [edx+0x7C]
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 00318EFB fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EDE8u); x87_push(c, kernel::G<double>(ea)); }  // 00318EFF fld [0x0083EDE8]
    da = ST_a3_r20(c, 0); db = ST_a3_r20(c, 1); x87_pop(c);  // 00318F05 fcomip st0, st1
    { ST_a3_r20(c, 0) = ST_a3_r20(c, 0); x87_pop(c); }  // 00318F07 fstp st0
    if (da > db) {  // 00318F09 jbe 0x00318F15
        c.ecx = R32(c.edi + 0x18u);  // 00318F0B mov ecx, [edi+0x18]
        c.eax = R32(c.ecx);  // 00318F0E mov eax, [ecx]
        Push(c, 0x0u);  // 00318F10 push 0x00
        CallAt(c, R32(c.eax + 0x7Cu), 0x00318F15);  // 00318F12 call [eax+0x7C]
    }
    W8(c.edi + 0x2Du, uint8_t(0x0u));  // 00318F15 mov byte ptr [edi+0x2D], 0x00
    c.edi = Pop(c);  // 00318F19 pop edi
    c.esp = c.esp + 0x8u;  // 00318F1A add esp, 0x08
    return Ret(c, 0x4);  // 00318F1D ret 0x04
loc_00318F20:
    W8(c.edi + 0x2Du, uint8_t(0x1u));  // 00318F20 mov byte ptr [edi+0x2D], 0x01
loc_00318F24:
    c.edi = Pop(c);  // 00318F24 pop edi
    c.esp = c.esp + 0x8u;  // 00318F25 add esp, 0x08
    return Ret(c, 0x4);  // 00318F28 ret 0x04
}

// HUD_CompassInit (00318F70): (eax the compass) the vtable 0x82A5BC, enabled, the fields cleared and +0x24 the default
void HUD_CompassInit(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB34u));  // 00318F70 movss xmm0, dword ptr [0x0083EB34]
    c.ecx = 0u;  // 00318F78 xor ecx, ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00318F7A mov byte ptr [eax+0x04], 0x01
    W32(c.eax, 0x82A5BCu);  // 00318F7E mov dword ptr [eax], 0x82A5BC
    W32(c.eax + 0x8u, c.ecx);  // 00318F84 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00318F87 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00318F8A mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00318F8D mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 00318F90 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 00318F93 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 00318F96 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 00318F99 movss [eax+0x24], xmm0
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 00318F9E movss [eax+0x28], xmm0
    SetLow8(c.ecx, uint32_t(R8(0x8DCE69u)));  // 00318FA3 mov cl, byte ptr [0x008DCE69]
    W8(c.eax + 0x2Cu, uint8_t((c.ecx & 0xFF)));  // 00318FA9 mov byte ptr [eax+0x2C], cl
    return Ret(c);  // 00318FAC ret
}

// HUD_IconInit (00319010): (eax the icon) the vtable 0x8287E4, enabled, the fields cleared
void HUD_IconInit(X86Context& c) {
    c.ecx = 0u;  // 00319010 xor ecx, ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00319012 mov byte ptr [eax+0x04], 0x01
    W32(c.eax, 0x8287E4u);  // 00319016 mov dword ptr [eax], 0x8287E4
    W32(c.eax + 0x8u, c.ecx);  // 0031901C mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 0031901F mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00319022 mov [eax+0x10], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 00319025 mov [eax+0x1C], ecx
    return Ret(c);  // 00319028 ret
}

// HUD_TextInit (003192F0): (eax the text) the vtable 0x828DDC, enabled, the fields cleared
void HUD_TextInit(X86Context& c) {
    c.ecx = 0u;  // 003192F0 xor ecx, ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 003192F2 mov byte ptr [eax+0x04], 0x01
    W32(c.eax, 0x828DDCu);  // 003192F6 mov dword ptr [eax], 0x828DDC
    W32(c.eax + 0x8u, c.ecx);  // 003192FC mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 003192FF mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00319302 mov [eax+0x10], ecx
    return Ret(c);  // 00319305 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00317B40) { decomp::HUD_MeterInit(ctx); }
DECOMP_FUNC(00317BA0) { decomp::HUD_MeterReset(ctx); }
DECOMP_FUNC(00317D20) { decomp::HUD_ListInit(ctx); }
DECOMP_FUNC(00317D70) { decomp::HUD_ClearHandleAndSlot(ctx); }
DECOMP_FUNC(003187F0) { decomp::HUD_ItemInit(ctx); }
DECOMP_FUNC(00318AB0) { decomp::HUD_TimerInit(ctx); }
DECOMP_FUNC(00318DF0) { decomp::HUD_DrawAmmo(ctx); }
DECOMP_FUNC(00318F70) { decomp::HUD_CompassInit(ctx); }
DECOMP_FUNC(00319010) { decomp::HUD_IconInit(ctx); }
DECOMP_FUNC(003192F0) { decomp::HUD_TextInit(ctx); }
