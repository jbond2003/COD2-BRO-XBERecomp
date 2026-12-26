// cgame / cg_hud, agent 3 round 19: small functions (0x310C50, 0x310C60, 0x310C80, 0x310CA0, 0x310CC0, 0x310D30,
// 0x311120, 0x311150, 0x311160, 0x311180, 0x3115F0, 0x3117A0, 0x3117B0, 0x3117C0, 0x3117D0, 0x3117E0, 0x311B10,
// 0x311D70).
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

// HUD_ResetFade (00310C50): (eax the item) +0x44 set to -1 and +0x54 to 0
void HUD_ResetFade(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00310C50 xorps xmm0, xmm0
    W32(c.eax + 0x44u, 0xFFFFFFFFu);  // 00310C53 mov dword ptr [eax+0x44], 0xFFFFFFFF
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 00310C5A movss [eax+0x54], xmm0
    return Ret(c);  // 00310C5F ret
}

// HUD_SetFade2 (00310C60): (eax the item) +0x44 set to 2 and +0x54 to 1
void HUD_SetFade2(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 00310C60 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x44u, 0x2u);  // 00310C68 mov dword ptr [eax+0x44], 0x02
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 00310C6F movss [eax+0x54], xmm0
    return Ret(c);  // 00310C74 ret
}

// HUD_SetFade1 (00310C80): (eax the item) +0x44 set to 1 and +0x54 to 1
void HUD_SetFade1(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 00310C80 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x44u, 0x1u);  // 00310C88 mov dword ptr [eax+0x44], 0x01
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 00310C8F movss [eax+0x54], xmm0
    return Ret(c);  // 00310C94 ret
}

// HUD_SetFade0 (00310CA0): (eax the item) +0x44 set to 0 and +0x54 to 1
void HUD_SetFade0(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 00310CA0 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x44u, 0x0u);  // 00310CA8 mov dword ptr [eax+0x44], 0x00
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 00310CAF movss [eax+0x54], xmm0
    return Ret(c);  // 00310CB4 ret
}

// HUD_BroadcastToItems (00310CC0): (edi the HUD; ret 4) method 0x34 of the ten items at +8 and the +0x30.. items called
// with the argument
void HUD_BroadcastToItems(X86Context& c) {
    Push(c, c.edi);  // 00310CC0 push edi
    c.edi = c.ecx;  // 00310CC1 mov edi, ecx
    c.eax = R32(c.edi + 0x30u);  // 00310CC3 mov eax, [edi+0x30]
    if (c.eax == 0) goto loc_00310D1E;  // 00310CC8 jz 0x00310D1E
    Push(c, c.ebx);  // 00310CCA push ebx
    Push(c, c.ebp);  // 00310CCB push ebp
    Push(c, c.esi);  // 00310CCC push esi
    c.esi = R32(c.esp + 0x14u);  // 00310CCD mov esi, [esp+0x14]
    c.ebx = c.edi + 0x8u;  // 00310CD1 lea ebx, [edi+0x08]
    c.ebp = 0xAu;  // 00310CD4 mov ebp, 0x0A
    c.esp = c.esp;  // 00310CD9 lea esp, [esp]
loc_00310CE0:
    c.ecx = R32(c.ebx);  // 00310CE0 mov ecx, [ebx]
    c.eax = R32(c.ecx);  // 00310CE2 mov eax, [ecx]
    Push(c, c.esi);  // 00310CE4 push esi
    CallAt(c, R32(c.eax + 0x34u), 0x00310CE8);  // 00310CE5 call [eax+0x34]
    c.ebx = c.ebx + 0x4u;  // 00310CE8 add ebx, 0x04
    c.ebp = c.ebp - 1u;  // 00310CEB dec ebp
    if (c.ebp != 0) goto loc_00310CE0;  // 00310CEC jnz 0x00310CE0
    c.ecx = R32(c.edi + 0x30u);  // 00310CEE mov ecx, [edi+0x30]
    c.edx = R32(c.ecx);  // 00310CF1 mov edx, [ecx]
    Push(c, c.esi);  // 00310CF3 push esi
    CallAt(c, R32(c.edx + 0x34u), 0x00310CF7);  // 00310CF4 call [edx+0x34]
    c.ecx = R32(c.edi + 0x34u);  // 00310CF7 mov ecx, [edi+0x34]
    c.eax = R32(c.ecx);  // 00310CFA mov eax, [ecx]
    Push(c, c.esi);  // 00310CFC push esi
    CallAt(c, R32(c.eax + 0x34u), 0x00310D00);  // 00310CFD call [eax+0x34]
    c.ecx = R32(c.edi + 0x38u);  // 00310D00 mov ecx, [edi+0x38]
    c.edx = R32(c.ecx);  // 00310D03 mov edx, [ecx]
    Push(c, c.esi);  // 00310D05 push esi
    CallAt(c, R32(c.edx + 0x34u), 0x00310D09);  // 00310D06 call [edx+0x34]
    c.ecx = R32(c.edi + 0x3Cu);  // 00310D09 mov ecx, [edi+0x3C]
    c.eax = R32(c.ecx);  // 00310D0C mov eax, [ecx]
    Push(c, c.esi);  // 00310D0E push esi
    CallAt(c, R32(c.eax + 0x34u), 0x00310D12);  // 00310D0F call [eax+0x34]
    c.ecx = R32(c.edi + 0x40u);  // 00310D12 mov ecx, [edi+0x40]
    c.edx = R32(c.ecx);  // 00310D15 mov edx, [ecx]
    Push(c, c.esi);  // 00310D17 push esi
    CallAt(c, R32(c.edx + 0x34u), 0x00310D1B);  // 00310D18 call [edx+0x34]
    c.esi = Pop(c);  // 00310D1B pop esi
    c.ebp = Pop(c);  // 00310D1C pop ebp
    c.ebx = Pop(c);  // 00310D1D pop ebx
loc_00310D1E:
    c.edi = Pop(c);  // 00310D1E pop edi
    return Ret(c, 0x4);  // 00310D1F ret 0x04
}

// HUD_ClearCounters (00310D30): (eax the record) +8..+0x40 cleared
void HUD_ClearCounters(X86Context& c) {
    c.ecx = 0u;  // 00310D30 xor ecx, ecx
    W32(c.eax + 0x8u, c.ecx);  // 00310D32 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00310D35 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00310D38 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00310D3B mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 00310D3E mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 00310D41 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 00310D44 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 00310D47 mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 00310D4A mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 00310D4D mov [eax+0x2C], ecx
    W32(c.eax + 0x30u, c.ecx);  // 00310D50 mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 00310D53 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 00310D56 mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 00310D59 mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 00310D5C mov [eax+0x40], ecx
    return Ret(c);  // 00310D5F ret
}

// HUD_IsHandleActive (00311120): (ret 4) 1 when +0x13D4 is set and +0x13D8 matches
void HUD_IsHandleActive(X86Context& c) {
    c.ecx = R32(c.eax + 0x13D4u);  // 00311120 mov ecx, [eax+0x13D4]
    if (c.ecx == 0) goto loc_0031113E;  // 00311128 jz 0x0031113E
    c.eax = R32(c.eax + 0x13D8u);  // 0031112A mov eax, [eax+0x13D8]
    if (c.eax != R32(c.esp + 0x4u)) goto loc_0031113E;  // 00311134 jnz 0x0031113E
    c.eax = 0x1u;  // 00311136 mov eax, 0x01
    return Ret(c, 0x4);  // 0031113B ret 0x04
loc_0031113E:
    c.eax = 0u;  // 0031113E xor eax, eax
    return Ret(c, 0x4);  // 00311140 ret 0x04
}

// HUD_SetHandle (00311150): (eax the HUD) +0x13D4 and +0x13D8 set
void HUD_SetHandle(X86Context& c) {
    W32(c.eax + 0x13D4u, c.ecx);  // 00311150 mov [eax+0x13D4], ecx
    W32(c.eax + 0x13D8u, c.edx);  // 00311156 mov [eax+0x13D8], edx
    return Ret(c);  // 0031115C ret
}

// HUD_SetSlot (00311180): (eax the HUD; ret 8) +0x13D0 and +0x13D2 set
void HUD_SetSlot(X86Context& c) {
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x4u)));  // 00311180 mov cx, word ptr [esp+0x04]
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x8u)));  // 00311185 mov dx, word ptr [esp+0x08]
    W16(c.eax + 0x13D0u, uint16_t((c.ecx & 0xFFFF)));  // 0031118A mov word ptr [eax+0x13D0], cx
    W16(c.eax + 0x13D2u, uint16_t((c.edx & 0xFFFF)));  // 00311191 mov word ptr [eax+0x13D2], dx
    return Ret(c, 0x8);  // 00311198 ret 0x08
}

// HUD_SetPosition (003115F0): (eax the item; ret 4) +0x24 and +0x28 set
void HUD_SetPosition(X86Context& c) {
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 003115F0 movss [eax+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 003115F5 movss xmm0, dword ptr [esp+0x04]
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 003115FB movss [eax+0x28], xmm0
    return Ret(c, 0x4);  // 00311600 ret 0x04
}

// HUD_GetScaleA (003117A0): the float at 0x83EC80
void HUD_GetScaleA(X86Context& c) {
    LoadSS(c, 0, R32(0x83EC80u));  // 003117A0 movss xmm0, dword ptr [0x0083EC80]
    return Ret(c);  // 003117A8 ret
}

// HUD_GetScaleB (003117B0): the float at 0x83EC84
void HUD_GetScaleB(X86Context& c) {
    LoadSS(c, 0, R32(0x83EC84u));  // 003117B0 movss xmm0, dword ptr [0x0083EC84]
    return Ret(c);  // 003117B8 ret
}

// HUD_GetScaleC (003117C0): the float at 0x83EC88
void HUD_GetScaleC(X86Context& c) {
    LoadSS(c, 0, R32(0x83EC88u));  // 003117C0 movss xmm0, dword ptr [0x0083EC88]
    return Ret(c);  // 003117C8 ret
}

// HUD_GetScaleD (003117D0): the float at 0x83EC30
void HUD_GetScaleD(X86Context& c) {
    LoadSS(c, 0, R32(0x83EC30u));  // 003117D0 movss xmm0, dword ptr [0x0083EC30]
    return Ret(c);  // 003117D8 ret
}

// HUD_SetChildPosition (003117E0): (eax the item; ret 4) its +0x34 child's +0x24 and +0x28 set when it exists
void HUD_SetChildPosition(X86Context& c) {
    c.eax = R32(c.eax + 0x34u);  // 003117E0 mov eax, [eax+0x34]
    if (c.eax != 0) {  // 003117E5 jz 0x003117F7
        W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 003117E7 movss [eax+0x24], xmm0
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 003117EC movss xmm0, dword ptr [esp+0x04]
        W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 003117F2 movss [eax+0x28], xmm0
    }
    return Ret(c, 0x4);  // 003117F7 ret 0x04
}

// HUD_DecodeProfile (00311B10): (eax the encoded string, ecx the record) the characters decoded (minus 0x21) into the
// fields
void HUD_DecodeProfile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00311B10 push esi
    Push(c, c.edi);  // 00311B11 push edi
    c.esi = 0u;  // 00311B12 xor esi, esi
loc_00311B14:
    SetLow8(c.edx, uint32_t(R8(c.eax + c.esi * 1 + 0x6u)));  // 00311B14 mov dl, byte ptr [eax+esi*1+0x06]
    SetLow8(c.edx, (c.edx & 0xFF) - 0x21u);  // 00311B18 sub dl, 0x21
    W8(c.esi + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 00311B1B mov byte ptr [esi+ecx*1], dl
    c.esi = c.esi + 1u;  // 00311B1E inc esi
    if (int32_t(c.esi) < int32_t(0x10u)) goto loc_00311B14;  // 00311B22 jl 0x00311B14
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x16u)))));  // 00311B24 movsx edx, byte ptr [eax+0x16]
    c.edx = c.edx - 0x21u;  // 00311B28 sub edx, 0x21
    W32(c.ecx + 0x10u, c.edx);  // 00311B2B mov [ecx+0x10], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x17u)))));  // 00311B2E movsx edx, byte ptr [eax+0x17]
    c.edx = c.edx - 0x21u;  // 00311B32 sub edx, 0x21
    W32(c.ecx + 0x14u, c.edx);  // 00311B35 mov [ecx+0x14], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x18u)))));  // 00311B38 movsx edx, byte ptr [eax+0x18]
    c.edx = c.edx - 0x21u;  // 00311B3C sub edx, 0x21
    W32(c.ecx + 0x18u, c.edx);  // 00311B3F mov [ecx+0x18], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x19u)))));  // 00311B42 movsx edx, byte ptr [eax+0x19]
    c.edx = c.edx - 0x21u;  // 00311B46 sub edx, 0x21
    W32(c.ecx + 0x1Cu, c.edx);  // 00311B49 mov [ecx+0x1C], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x1Au)))));  // 00311B4C movsx edx, byte ptr [eax+0x1A]
    c.edx = c.edx - 0x21u;  // 00311B50 sub edx, 0x21
    W32(c.ecx + 0x20u, c.edx);  // 00311B53 mov [ecx+0x20], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x1Bu)))));  // 00311B56 movsx edx, byte ptr [eax+0x1B]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311B5A sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311B5D setnz dl
    W8(c.ecx + 0x24u, uint8_t((c.edx & 0xFF)));  // 00311B60 mov byte ptr [ecx+0x24], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x1Cu)))));  // 00311B63 movsx edx, byte ptr [eax+0x1C]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311B67 sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311B6A setnz dl
    W8(c.ecx + 0x25u, uint8_t((c.edx & 0xFF)));  // 00311B6D mov byte ptr [ecx+0x25], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x1Du)))));  // 00311B70 movsx edx, byte ptr [eax+0x1D]
    c.edx = c.edx - 0x21u;  // 00311B74 sub edx, 0x21
    W32(c.ecx + 0x28u, c.edx);  // 00311B77 mov [ecx+0x28], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x1Eu)))));  // 00311B7A movsx edx, byte ptr [eax+0x1E]
    c.edx = c.edx - 0x21u;  // 00311B7E sub edx, 0x21
    W32(c.ecx + 0x2Cu, c.edx);  // 00311B81 mov [ecx+0x2C], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x1Fu)))));  // 00311B84 movsx edx, byte ptr [eax+0x1F]
    c.edx = c.edx - 0x21u;  // 00311B88 sub edx, 0x21
    W32(c.ecx + 0x30u, c.edx);  // 00311B8B mov [ecx+0x30], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x20u)))));  // 00311B8E movsx edx, byte ptr [eax+0x20]
    c.edx = c.edx - 0x21u;  // 00311B92 sub edx, 0x21
    W32(c.ecx + 0x34u, c.edx);  // 00311B95 mov [ecx+0x34], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x21u)))));  // 00311B98 movsx edx, byte ptr [eax+0x21]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311B9C sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311B9F setnz dl
    W8(c.ecx + 0x38u, uint8_t((c.edx & 0xFF)));  // 00311BA2 mov byte ptr [ecx+0x38], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x22u)))));  // 00311BA5 movsx edx, byte ptr [eax+0x22]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311BA9 sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311BAC setnz dl
    W8(c.ecx + 0x39u, uint8_t((c.edx & 0xFF)));  // 00311BAF mov byte ptr [ecx+0x39], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x23u)))));  // 00311BB2 movsx edx, byte ptr [eax+0x23]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311BB6 sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311BB9 setnz dl
    W8(c.ecx + 0x3Au, uint8_t((c.edx & 0xFF)));  // 00311BBC mov byte ptr [ecx+0x3A], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x24u)))));  // 00311BBF movsx edx, byte ptr [eax+0x24]
    c.edx = c.edx - 0x21u;  // 00311BC3 sub edx, 0x21
    W32(c.ecx + 0x3Cu, c.edx);  // 00311BC6 mov [ecx+0x3C], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x25u)))));  // 00311BC9 movsx edx, byte ptr [eax+0x25]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311BCD sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311BD0 setnz dl
    W8(c.ecx + 0x40u, uint8_t((c.edx & 0xFF)));  // 00311BD3 mov byte ptr [ecx+0x40], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x26u)))));  // 00311BD6 movsx edx, byte ptr [eax+0x26]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311BDA sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311BDD setnz dl
    W8(c.ecx + 0x41u, uint8_t((c.edx & 0xFF)));  // 00311BE0 mov byte ptr [ecx+0x41], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x27u)))));  // 00311BE3 movsx edx, byte ptr [eax+0x27]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311BE7 sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311BEA setnz dl
    W8(c.ecx + 0x42u, uint8_t((c.edx & 0xFF)));  // 00311BED mov byte ptr [ecx+0x42], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x28u)))));  // 00311BF0 movsx edx, byte ptr [eax+0x28]
    c.edx = c.edx - 0x21u;  // 00311BF4 sub edx, 0x21
    W32(c.ecx + 0x44u, c.edx);  // 00311BF7 mov [ecx+0x44], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x29u)))));  // 00311BFA movsx edx, byte ptr [eax+0x29]
    c.edx = c.edx - 0x21u;  // 00311BFE sub edx, 0x21
    W32(c.ecx + 0x48u, c.edx);  // 00311C01 mov [ecx+0x48], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x2Au)))));  // 00311C04 movsx edx, byte ptr [eax+0x2A]
    c.edx = c.edx - 0x21u;  // 00311C08 sub edx, 0x21
    W32(c.ecx + 0x4Cu, c.edx);  // 00311C0B mov [ecx+0x4C], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x2Bu)))));  // 00311C0E movsx edx, byte ptr [eax+0x2B]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311C12 sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311C15 setnz dl
    W8(c.ecx + 0x50u, uint8_t((c.edx & 0xFF)));  // 00311C18 mov byte ptr [ecx+0x50], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x2Cu)))));  // 00311C1B movsx edx, byte ptr [eax+0x2C]
    c.edx = c.edx - 0x21u;  // 00311C1F sub edx, 0x21
    W32(c.ecx + 0x54u, c.edx);  // 00311C22 mov [ecx+0x54], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x2Du)))));  // 00311C25 movsx edx, byte ptr [eax+0x2D]
    c.edx = c.edx - 0x21u;  // 00311C29 sub edx, 0x21
    W32(c.ecx + 0x58u, c.edx);  // 00311C2C mov [ecx+0x58], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x2Eu)))));  // 00311C2F movsx edx, byte ptr [eax+0x2E]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311C33 sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311C36 setnz dl
    W8(c.ecx + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 00311C39 mov byte ptr [ecx+0x5C], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x2Fu)))));  // 00311C3C movsx edx, byte ptr [eax+0x2F]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311C40 sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311C43 setnz dl
    W8(c.ecx + 0x5Du, uint8_t((c.edx & 0xFF)));  // 00311C46 mov byte ptr [ecx+0x5D], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x30u)))));  // 00311C49 movsx edx, byte ptr [eax+0x30]
    c.edx = c.edx - 0x22u;  // 00311C4D sub edx, 0x22
    W32(c.ecx + 0x60u, c.edx);  // 00311C50 mov [ecx+0x60], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x31u)))));  // 00311C53 movsx edx, byte ptr [eax+0x31]
    c.edx = c.edx - 0x22u;  // 00311C57 sub edx, 0x22
    W32(c.ecx + 0x64u, c.edx);  // 00311C5A mov [ecx+0x64], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x32u)))));  // 00311C5D movsx edx, byte ptr [eax+0x32]
    c.edx = c.edx - 0x22u;  // 00311C61 sub edx, 0x22
    W32(c.ecx + 0x68u, c.edx);  // 00311C64 mov [ecx+0x68], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x33u)))));  // 00311C67 movsx edx, byte ptr [eax+0x33]
    c.edx = c.edx - 0x22u;  // 00311C6B sub edx, 0x22
    W32(c.ecx + 0x6Cu, c.edx);  // 00311C6E mov [ecx+0x6C], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x34u)))));  // 00311C71 movsx edx, byte ptr [eax+0x34]
    c.edx = c.edx - 0x22u;  // 00311C75 sub edx, 0x22
    W32(c.ecx + 0x70u, c.edx);  // 00311C78 mov [ecx+0x70], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x35u)))));  // 00311C7B movsx edx, byte ptr [eax+0x35]
    c.edx = c.edx - 0x22u;  // 00311C7F sub edx, 0x22
    W32(c.ecx + 0x74u, c.edx);  // 00311C82 mov [ecx+0x74], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x36u)))));  // 00311C85 movsx edx, byte ptr [eax+0x36]
    c.edx = c.edx - 0x22u;  // 00311C89 sub edx, 0x22
    W32(c.ecx + 0x78u, c.edx);  // 00311C8C mov [ecx+0x78], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x37u)))));  // 00311C8F movsx edx, byte ptr [eax+0x37]
    c.edx = c.edx - 0x22u;  // 00311C93 sub edx, 0x22
    W32(c.ecx + 0x7Cu, c.edx);  // 00311C96 mov [ecx+0x7C], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x38u)))));  // 00311C99 movsx edx, byte ptr [eax+0x38]
    c.edx = c.edx - 0x22u;  // 00311C9D sub edx, 0x22
    W32(c.ecx + 0x80u, c.edx);  // 00311CA0 mov [ecx+0x80], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x39u)))));  // 00311CA6 movsx edx, byte ptr [eax+0x39]
    c.edx = c.edx - 0x22u;  // 00311CAA sub edx, 0x22
    W32(c.ecx + 0x84u, c.edx);  // 00311CAD mov [ecx+0x84], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x3Au)))));  // 00311CB3 movsx edx, byte ptr [eax+0x3A]
    c.edx = c.edx - 0x22u;  // 00311CB7 sub edx, 0x22
    W32(c.ecx + 0x88u, c.edx);  // 00311CBA mov [ecx+0x88], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x3Bu)))));  // 00311CC0 movsx edx, byte ptr [eax+0x3B]
    c.edx = c.edx - 0x22u;  // 00311CC4 sub edx, 0x22
    W32(c.ecx + 0x8Cu, c.edx);  // 00311CC7 mov [ecx+0x8C], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x3Cu)))));  // 00311CCD movsx edx, byte ptr [eax+0x3C]
    c.edx = c.edx - 0x22u;  // 00311CD1 sub edx, 0x22
    W32(c.ecx + 0x90u, c.edx);  // 00311CD4 mov [ecx+0x90], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x3Du)))));  // 00311CDA movsx edx, byte ptr [eax+0x3D]
    c.edx = c.edx - 0x22u;  // 00311CDE sub edx, 0x22
    W32(c.ecx + 0x94u, c.edx);  // 00311CE1 mov [ecx+0x94], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x3Eu)))));  // 00311CE7 movsx edx, byte ptr [eax+0x3E]
    c.edx = c.edx - 0x22u;  // 00311CEB sub edx, 0x22
    W32(c.ecx + 0x98u, c.edx);  // 00311CEE mov [ecx+0x98], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x3Fu)))));  // 00311CF4 movsx edx, byte ptr [eax+0x3F]
    c.edx = c.edx - 0x22u;  // 00311CF8 sub edx, 0x22
    W32(c.ecx + 0x9Cu, c.edx);  // 00311CFB mov [ecx+0x9C], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x40u)))));  // 00311D01 movsx edx, byte ptr [eax+0x40]
    c.edx = c.edx - 0x22u;  // 00311D05 sub edx, 0x22
    W32(c.ecx + 0xA0u, c.edx);  // 00311D08 mov [ecx+0xA0], edx
    c.edx = 0u;  // 00311D0E xor edx, edx
    c.esi = c.ecx + 0xA4u;  // 00311D10 lea esi, [ecx+0xA4]
loc_00311D16:
    c.edi = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.edx * 1 + 0x41u)))));  // 00311D16 movsx edi, byte ptr [eax+edx*1+0x41]
    c.edi = c.edi - 0x22u;  // 00311D1B sub edi, 0x22
    W32(c.esi, c.edi);  // 00311D1E mov [esi], edi
    c.edx = c.edx + 1u;  // 00311D20 inc edx
    c.esi = c.esi + 0x4u;  // 00311D21 add esi, 0x04
    if (int32_t(c.edx) < int32_t(0xEu)) goto loc_00311D16;  // 00311D27 jl 0x00311D16
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x4Fu)))));  // 00311D29 movsx edx, byte ptr [eax+0x4F]
    c.edx = c.edx - 0x22u;  // 00311D2D sub edx, 0x22
    W32(c.ecx + 0xDCu, c.edx);  // 00311D30 mov [ecx+0xDC], edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x50u)))));  // 00311D36 movsx edx, byte ptr [eax+0x50]
    ua = c.edx; ub = 0x21u;
    c.edx = c.edx - 0x21u;  // 00311D3A sub edx, 0x21
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00311D3D setnz dl
    W8(c.ecx + 0xE0u, uint8_t((c.edx & 0xFF)));  // 00311D40 mov byte ptr [ecx+0xE0], dl
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x51u)))));  // 00311D46 movsx edx, byte ptr [eax+0x51]
    c.edx = c.edx - 0x21u;  // 00311D4A sub edx, 0x21
    W32(c.ecx + 0xE4u, c.edx);  // 00311D4D mov [ecx+0xE4], edx
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x52u)))));  // 00311D53 movsx eax, byte ptr [eax+0x52]
    c.eax = c.eax - 0x22u;  // 00311D57 sub eax, 0x22
    c.edi = Pop(c);  // 00311D5A pop edi
    W32(c.ecx + 0xE8u, c.eax);  // 00311D5B mov [ecx+0xE8], eax
    c.esi = Pop(c);  // 00311D61 pop esi
    return Ret(c);  // 00311D62 ret
}

// HUD_EncodeProfile (00311D70): (ecx the record, eax the output) a header copied and the fields encoded (plus 0x21)
void HUD_EncodeProfile(X86Context& c) {
    Push(c, c.esi);  // 00311D70 push esi
    c.esi = R32(0x82DFECu);  // 00311D71 mov esi, [0x0082DFEC]
    c.edx = c.eax;  // 00311D77 mov edx, eax
    W32(c.edx, c.esi);  // 00311D79 mov [edx], esi
    SetLow16(c.esi, uint32_t(R16(0x82DFF0u)));  // 00311D7B mov si, word ptr [0x0082DFF0]
    W16(c.edx + 0x4u, uint16_t((c.esi & 0xFFFF)));  // 00311D82 mov word ptr [edx+0x04], si
    Push(c, c.edi);  // 00311D86 push edi
    W8(c.eax + 0x5u, uint8_t(0x20u));  // 00311D87 mov byte ptr [eax+0x05], 0x20
    c.esi = 0u;  // 00311D8B xor esi, esi
    c.ecx = c.ecx;  // 00311D8D lea ecx, [ecx]
loc_00311D90:
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));  // 00311D90 mov dl, byte ptr [esi+ecx*1]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311D93 add dl, 0x21
    W8(c.eax + c.esi * 1 + 0x6u, uint8_t((c.edx & 0xFF)));  // 00311D96 mov byte ptr [eax+esi*1+0x06], dl
    c.esi = c.esi + 1u;  // 00311D9A inc esi
    if (int32_t(c.esi) < int32_t(0x10u)) goto loc_00311D90;  // 00311D9E jl 0x00311D90
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x10u)));  // 00311DA0 mov dl, byte ptr [ecx+0x10]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DA3 add dl, 0x21
    W8(c.eax + 0x16u, uint8_t((c.edx & 0xFF)));  // 00311DA6 mov byte ptr [eax+0x16], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x14u)));  // 00311DA9 mov dl, byte ptr [ecx+0x14]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DAC add dl, 0x21
    W8(c.eax + 0x17u, uint8_t((c.edx & 0xFF)));  // 00311DAF mov byte ptr [eax+0x17], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x18u)));  // 00311DB2 mov dl, byte ptr [ecx+0x18]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DB5 add dl, 0x21
    W8(c.eax + 0x18u, uint8_t((c.edx & 0xFF)));  // 00311DB8 mov byte ptr [eax+0x18], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1Cu)));  // 00311DBB mov dl, byte ptr [ecx+0x1C]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DBE add dl, 0x21
    W8(c.eax + 0x19u, uint8_t((c.edx & 0xFF)));  // 00311DC1 mov byte ptr [eax+0x19], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x20u)));  // 00311DC4 mov dl, byte ptr [ecx+0x20]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DC7 add dl, 0x21
    W8(c.eax + 0x1Au, uint8_t((c.edx & 0xFF)));  // 00311DCA mov byte ptr [eax+0x1A], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x24u)));  // 00311DCD mov dl, byte ptr [ecx+0x24]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DD0 add dl, 0x21
    W8(c.eax + 0x1Bu, uint8_t((c.edx & 0xFF)));  // 00311DD3 mov byte ptr [eax+0x1B], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x25u)));  // 00311DD6 mov dl, byte ptr [ecx+0x25]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DD9 add dl, 0x21
    W8(c.eax + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 00311DDC mov byte ptr [eax+0x1C], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x28u)));  // 00311DDF mov dl, byte ptr [ecx+0x28]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DE2 add dl, 0x21
    W8(c.eax + 0x1Du, uint8_t((c.edx & 0xFF)));  // 00311DE5 mov byte ptr [eax+0x1D], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2Cu)));  // 00311DE8 mov dl, byte ptr [ecx+0x2C]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DEB add dl, 0x21
    W8(c.eax + 0x1Eu, uint8_t((c.edx & 0xFF)));  // 00311DEE mov byte ptr [eax+0x1E], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x30u)));  // 00311DF1 mov dl, byte ptr [ecx+0x30]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DF4 add dl, 0x21
    W8(c.eax + 0x1Fu, uint8_t((c.edx & 0xFF)));  // 00311DF7 mov byte ptr [eax+0x1F], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x34u)));  // 00311DFA mov dl, byte ptr [ecx+0x34]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311DFD add dl, 0x21
    W8(c.eax + 0x20u, uint8_t((c.edx & 0xFF)));  // 00311E00 mov byte ptr [eax+0x20], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x38u)));  // 00311E03 mov dl, byte ptr [ecx+0x38]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E06 add dl, 0x21
    W8(c.eax + 0x21u, uint8_t((c.edx & 0xFF)));  // 00311E09 mov byte ptr [eax+0x21], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x39u)));  // 00311E0C mov dl, byte ptr [ecx+0x39]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E0F add dl, 0x21
    W8(c.eax + 0x22u, uint8_t((c.edx & 0xFF)));  // 00311E12 mov byte ptr [eax+0x22], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x3Au)));  // 00311E15 mov dl, byte ptr [ecx+0x3A]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E18 add dl, 0x21
    W8(c.eax + 0x23u, uint8_t((c.edx & 0xFF)));  // 00311E1B mov byte ptr [eax+0x23], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x3Cu)));  // 00311E1E mov dl, byte ptr [ecx+0x3C]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E21 add dl, 0x21
    W8(c.eax + 0x24u, uint8_t((c.edx & 0xFF)));  // 00311E24 mov byte ptr [eax+0x24], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x40u)));  // 00311E27 mov dl, byte ptr [ecx+0x40]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E2A add dl, 0x21
    W8(c.eax + 0x25u, uint8_t((c.edx & 0xFF)));  // 00311E2D mov byte ptr [eax+0x25], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x41u)));  // 00311E30 mov dl, byte ptr [ecx+0x41]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E33 add dl, 0x21
    W8(c.eax + 0x26u, uint8_t((c.edx & 0xFF)));  // 00311E36 mov byte ptr [eax+0x26], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x42u)));  // 00311E39 mov dl, byte ptr [ecx+0x42]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E3C add dl, 0x21
    W8(c.eax + 0x27u, uint8_t((c.edx & 0xFF)));  // 00311E3F mov byte ptr [eax+0x27], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x44u)));  // 00311E42 mov dl, byte ptr [ecx+0x44]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E45 add dl, 0x21
    W8(c.eax + 0x28u, uint8_t((c.edx & 0xFF)));  // 00311E48 mov byte ptr [eax+0x28], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x48u)));  // 00311E4B mov dl, byte ptr [ecx+0x48]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E4E add dl, 0x21
    W8(c.eax + 0x29u, uint8_t((c.edx & 0xFF)));  // 00311E51 mov byte ptr [eax+0x29], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x4Cu)));  // 00311E54 mov dl, byte ptr [ecx+0x4C]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E57 add dl, 0x21
    W8(c.eax + 0x2Au, uint8_t((c.edx & 0xFF)));  // 00311E5A mov byte ptr [eax+0x2A], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x50u)));  // 00311E5D mov dl, byte ptr [ecx+0x50]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E60 add dl, 0x21
    W8(c.eax + 0x2Bu, uint8_t((c.edx & 0xFF)));  // 00311E63 mov byte ptr [eax+0x2B], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x54u)));  // 00311E66 mov dl, byte ptr [ecx+0x54]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E69 add dl, 0x21
    W8(c.eax + 0x2Cu, uint8_t((c.edx & 0xFF)));  // 00311E6C mov byte ptr [eax+0x2C], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x58u)));  // 00311E6F mov dl, byte ptr [ecx+0x58]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E72 add dl, 0x21
    W8(c.eax + 0x2Du, uint8_t((c.edx & 0xFF)));  // 00311E75 mov byte ptr [eax+0x2D], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Cu)));  // 00311E78 mov dl, byte ptr [ecx+0x5C]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E7B add dl, 0x21
    W8(c.eax + 0x2Eu, uint8_t((c.edx & 0xFF)));  // 00311E7E mov byte ptr [eax+0x2E], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Du)));  // 00311E81 mov dl, byte ptr [ecx+0x5D]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311E84 add dl, 0x21
    W8(c.eax + 0x2Fu, uint8_t((c.edx & 0xFF)));  // 00311E87 mov byte ptr [eax+0x2F], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x60u)));  // 00311E8A mov dl, byte ptr [ecx+0x60]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311E8D add dl, 0x22
    W8(c.eax + 0x30u, uint8_t((c.edx & 0xFF)));  // 00311E90 mov byte ptr [eax+0x30], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x64u)));  // 00311E93 mov dl, byte ptr [ecx+0x64]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311E96 add dl, 0x22
    W8(c.eax + 0x31u, uint8_t((c.edx & 0xFF)));  // 00311E99 mov byte ptr [eax+0x31], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x68u)));  // 00311E9C mov dl, byte ptr [ecx+0x68]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311E9F add dl, 0x22
    W8(c.eax + 0x32u, uint8_t((c.edx & 0xFF)));  // 00311EA2 mov byte ptr [eax+0x32], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x6Cu)));  // 00311EA5 mov dl, byte ptr [ecx+0x6C]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311EA8 add dl, 0x22
    W8(c.eax + 0x33u, uint8_t((c.edx & 0xFF)));  // 00311EAB mov byte ptr [eax+0x33], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x70u)));  // 00311EAE mov dl, byte ptr [ecx+0x70]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311EB1 add dl, 0x22
    W8(c.eax + 0x34u, uint8_t((c.edx & 0xFF)));  // 00311EB4 mov byte ptr [eax+0x34], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x74u)));  // 00311EB7 mov dl, byte ptr [ecx+0x74]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311EBA add dl, 0x22
    W8(c.eax + 0x35u, uint8_t((c.edx & 0xFF)));  // 00311EBD mov byte ptr [eax+0x35], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x78u)));  // 00311EC0 mov dl, byte ptr [ecx+0x78]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311EC3 add dl, 0x22
    W8(c.eax + 0x36u, uint8_t((c.edx & 0xFF)));  // 00311EC6 mov byte ptr [eax+0x36], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x7Cu)));  // 00311EC9 mov dl, byte ptr [ecx+0x7C]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311ECC add dl, 0x22
    W8(c.eax + 0x37u, uint8_t((c.edx & 0xFF)));  // 00311ECF mov byte ptr [eax+0x37], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x80u)));  // 00311ED2 mov dl, byte ptr [ecx+0x80]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311ED8 add dl, 0x22
    W8(c.eax + 0x38u, uint8_t((c.edx & 0xFF)));  // 00311EDB mov byte ptr [eax+0x38], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x84u)));  // 00311EDE mov dl, byte ptr [ecx+0x84]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311EE4 add dl, 0x22
    W8(c.eax + 0x39u, uint8_t((c.edx & 0xFF)));  // 00311EE7 mov byte ptr [eax+0x39], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x88u)));  // 00311EEA mov dl, byte ptr [ecx+0x88]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311EF0 add dl, 0x22
    W8(c.eax + 0x3Au, uint8_t((c.edx & 0xFF)));  // 00311EF3 mov byte ptr [eax+0x3A], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x8Cu)));  // 00311EF6 mov dl, byte ptr [ecx+0x8C]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311EFC add dl, 0x22
    W8(c.eax + 0x3Bu, uint8_t((c.edx & 0xFF)));  // 00311EFF mov byte ptr [eax+0x3B], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x90u)));  // 00311F02 mov dl, byte ptr [ecx+0x90]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311F08 add dl, 0x22
    W8(c.eax + 0x3Cu, uint8_t((c.edx & 0xFF)));  // 00311F0B mov byte ptr [eax+0x3C], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x94u)));  // 00311F0E mov dl, byte ptr [ecx+0x94]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311F14 add dl, 0x22
    W8(c.eax + 0x3Du, uint8_t((c.edx & 0xFF)));  // 00311F17 mov byte ptr [eax+0x3D], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x98u)));  // 00311F1A mov dl, byte ptr [ecx+0x98]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311F20 add dl, 0x22
    W8(c.eax + 0x3Eu, uint8_t((c.edx & 0xFF)));  // 00311F23 mov byte ptr [eax+0x3E], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x9Cu)));  // 00311F26 mov dl, byte ptr [ecx+0x9C]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311F2C add dl, 0x22
    W8(c.eax + 0x3Fu, uint8_t((c.edx & 0xFF)));  // 00311F2F mov byte ptr [eax+0x3F], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xA0u)));  // 00311F32 mov dl, byte ptr [ecx+0xA0]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311F38 add dl, 0x22
    W8(c.eax + 0x40u, uint8_t((c.edx & 0xFF)));  // 00311F3B mov byte ptr [eax+0x40], dl
    c.esi = 0u;  // 00311F3E xor esi, esi
    c.edi = c.ecx + 0xA4u;  // 00311F40 lea edi, [ecx+0xA4]
loc_00311F46:
    SetLow8(c.edx, uint32_t(R8(c.edi)));  // 00311F46 mov dl, byte ptr [edi]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311F48 add dl, 0x22
    W8(c.eax + c.esi * 1 + 0x41u, uint8_t((c.edx & 0xFF)));  // 00311F4B mov byte ptr [eax+esi*1+0x41], dl
    c.esi = c.esi + 1u;  // 00311F4F inc esi
    c.edi = c.edi + 0x4u;  // 00311F50 add edi, 0x04
    if (int32_t(c.esi) < int32_t(0xEu)) goto loc_00311F46;  // 00311F56 jl 0x00311F46
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xDCu)));  // 00311F58 mov dl, byte ptr [ecx+0xDC]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x22u);  // 00311F5E add dl, 0x22
    W8(c.eax + 0x4Fu, uint8_t((c.edx & 0xFF)));  // 00311F61 mov byte ptr [eax+0x4F], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xE0u)));  // 00311F64 mov dl, byte ptr [ecx+0xE0]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311F6A add dl, 0x21
    W8(c.eax + 0x50u, uint8_t((c.edx & 0xFF)));  // 00311F6D mov byte ptr [eax+0x50], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xE4u)));  // 00311F70 mov dl, byte ptr [ecx+0xE4]
    SetLow8(c.edx, (c.edx & 0xFF) + 0x21u);  // 00311F76 add dl, 0x21
    W8(c.eax + 0x51u, uint8_t((c.edx & 0xFF)));  // 00311F79 mov byte ptr [eax+0x51], dl
    SetLow8(c.ecx, uint32_t(R8(c.ecx + 0xE8u)));  // 00311F7C mov cl, byte ptr [ecx+0xE8]
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x22u);  // 00311F82 add cl, 0x22
    c.edi = Pop(c);  // 00311F85 pop edi
    W8(c.eax + 0x52u, uint8_t((c.ecx & 0xFF)));  // 00311F86 mov byte ptr [eax+0x52], cl
    c.esi = Pop(c);  // 00311F89 pop esi
    return Ret(c);  // 00311F8A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00310C50) { decomp::HUD_ResetFade(ctx); }
DECOMP_FUNC(00310C60) { decomp::HUD_SetFade2(ctx); }
DECOMP_FUNC(00310C80) { decomp::HUD_SetFade1(ctx); }
DECOMP_FUNC(00310CA0) { decomp::HUD_SetFade0(ctx); }
DECOMP_FUNC(00310CC0) { decomp::HUD_BroadcastToItems(ctx); }
DECOMP_FUNC(00310D30) { decomp::HUD_ClearCounters(ctx); }
DECOMP_FUNC(00311120) { decomp::HUD_IsHandleActive(ctx); }
DECOMP_FUNC(00311150) { decomp::HUD_SetHandle(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// HUD_IsSlotActive (00311160): 1 when the HUD's +0x13D2 matches
static void HUD_IsSlotActive(X86Context& c) {
    if (uint32_t(R16(c.eax + 0x13D0u)) == 0x0u) goto loc_0031117B;  // 00311168 jz 0x0031117B
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x13D2u)))));  // 0031116A movsx eax, word ptr [eax+0x13D2]
    if (c.eax != c.ecx) goto loc_0031117B;  // 00311173 jnz 0x0031117B
    c.eax = 0x1u;  // 00311175 mov eax, 0x01
    return Ret(c);  // 0031117A ret
loc_0031117B:
    c.eax = 0u;  // 0031117B xor eax, eax
    return Ret(c);  // 0031117D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00311160) { decomp::exact::HUD_IsSlotActive(ctx); }
DECOMP_FUNC(00311180) { decomp::HUD_SetSlot(ctx); }
DECOMP_FUNC(003115F0) { decomp::HUD_SetPosition(ctx); }
DECOMP_FUNC(003117A0) { decomp::HUD_GetScaleA(ctx); }
DECOMP_FUNC(003117B0) { decomp::HUD_GetScaleB(ctx); }
DECOMP_FUNC(003117C0) { decomp::HUD_GetScaleC(ctx); }
DECOMP_FUNC(003117D0) { decomp::HUD_GetScaleD(ctx); }
DECOMP_FUNC(003117E0) { decomp::HUD_SetChildPosition(ctx); }
DECOMP_FUNC(00311B10) { decomp::HUD_DecodeProfile(ctx); }
DECOMP_FUNC(00311D70) { decomp::HUD_EncodeProfile(ctx); }
