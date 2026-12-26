// renderer/ngl_debug: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// DebugDraw_AddLine (002B2F20)
// DebugDraw_AddLine: a line from a to b (ebx) in a colour with a width, living `life` frames (fading over them when
// fade is set and life is not 0), up to 0x400 lines, the arrays made on first use. eax the life (or the count/0 when
// not added)
void DebugDraw_AddLine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002B2F20 push ecx
    Push(c, c.ebx);  // 002B2F21 push ebx
    c.ebx = c.eax;  // 002B2F22 mov ebx, eax
    c.eax = R32(0x92BE80u);  // 002B2F24 mov eax, [0x0092BE80]
    ua = c.eax;
    Push(c, c.ebp);  // 002B2F2B push ebp
    c.ebp = R32(c.esp + 0x14u);  // 002B2F2C mov ebp, [esp+0x14]
    if (ua == 0) goto loc_002B30C4;  // 002B2F30 jz 0x002B30C4
    c.eax = R32(0x92BF74u);  // 002B2F36 mov eax, [0x0092BF74]
    c.ecx = c.eax + 0x1u;  // 002B2F3B lea ecx, [eax+0x01]
    ua = c.ecx; ub = 0x400u;
    W32(0x92BF70u, 0x400u);  // 002B2F44 mov dword ptr [0x0092BF70], 0x400
    if (int32_t(ua) > int32_t(ub)) goto loc_002B30C4;  // 002B2F4E jnle 0x002B30C4
    c.ecx = R32(c.esp + 0x20u);  // 002B2F54 mov ecx, [esp+0x20]
    if (c.ecx != 0) {  // 002B2F5A jz 0x002B2F68
        SetLow8(c.edx, uint32_t(R8(0x92BF88u)));  // 002B2F5C mov dl, byte ptr [0x0092BF88]
        W8(c.esp + 0xBu, uint8_t((c.edx & 0xFF)));  // 002B2F62 mov byte ptr [esp+0x0B], dl
        goto loc_002B2F6D;  // 002B2F66 jmp 0x002B2F6D
    }
    W8(c.esp + 0xBu, uint8_t(0x2u));  // 002B2F68 mov byte ptr [esp+0x0B], 0x02
loc_002B2F6D:
    c.ecx = R32(0x92BF78u);  // 002B2F6D mov ecx, [0x0092BF78]
    if (c.ecx == 0) {  // 002B2F75 jnz 0x002B3006
        Push(c, c.esi);  // 002B2F7B push esi
        Push(c, c.edi);  // 002B2F7C push edi
        Push(c, 0xB000u);  // 002B2F7D push 0xB000
        CallAt(c, 0x00042C10, 0x002B2F87);  // 002B2F82 call 0x00042C10
        Push(c, 0xB000u);  // 002B2F87 push 0xB000
        c.esi = c.eax;  // 002B2F8C mov esi, eax
        Push(c, 0x0u);  // 002B2F8E push 0x00
        Push(c, c.esi);  // 002B2F90 push esi
        CallAt(c, 0x002971A0, 0x002B2F96);  // 002B2F91 call 0x002971A0
        c.eax = R32(0x92BF70u);  // 002B2F96 mov eax, [0x0092BF70]
        Push(c, c.eax);  // 002B2F9B push eax
        W32(0x92BF78u, c.esi);  // 002B2F9C mov [0x0092BF78], esi
        c.edi = c.eax;  // 002B2FA2 mov edi, eax
        CallAt(c, 0x00042C10, 0x002B2FA9);  // 002B2FA4 call 0x00042C10
        Push(c, c.edi);  // 002B2FA9 push edi
        c.esi = c.eax;  // 002B2FAA mov esi, eax
        Push(c, 0x0u);  // 002B2FAC push 0x00
        Push(c, c.esi);  // 002B2FAE push esi
        CallAt(c, 0x002971A0, 0x002B2FB4);  // 002B2FAF call 0x002971A0
        W32(0x92BF7Cu, c.esi);  // 002B2FB4 mov [0x0092BF7C], esi
        c.esi = R32(0x92BF70u);  // 002B2FBA mov esi, [0x0092BF70]
        c.esi = c.esi << 2u;  // 002B2FC0 shl esi, 0x02
        Push(c, c.esi);  // 002B2FC3 push esi
        CallAt(c, 0x00042C10, 0x002B2FC9);  // 002B2FC4 call 0x00042C10
        Push(c, c.esi);  // 002B2FC9 push esi
        c.edi = c.eax;  // 002B2FCA mov edi, eax
        Push(c, 0x0u);  // 002B2FCC push 0x00
        Push(c, c.edi);  // 002B2FCE push edi
        CallAt(c, 0x002971A0, 0x002B2FD4);  // 002B2FCF call 0x002971A0
        c.esi = R32(0x92BF70u);  // 002B2FD4 mov esi, [0x0092BF70]
        c.esi = c.esi << 2u;  // 002B2FDA shl esi, 0x02
        Push(c, c.esi);  // 002B2FDD push esi
        W32(0x92BF80u, c.edi);  // 002B2FDE mov [0x0092BF80], edi
        CallAt(c, 0x00042C10, 0x002B2FE9);  // 002B2FE4 call 0x00042C10
        Push(c, c.esi);  // 002B2FE9 push esi
        c.edi = c.eax;  // 002B2FEA mov edi, eax
        Push(c, 0x0u);  // 002B2FEC push 0x00
        Push(c, c.edi);  // 002B2FEE push edi
        CallAt(c, 0x002971A0, 0x002B2FF4);  // 002B2FEF call 0x002971A0
        c.esp = c.esp + 0x40u;  // 002B2FF4 add esp, 0x40
        W32(0x92BF84u, c.edi);  // 002B2FF7 mov [0x0092BF84], edi
        c.eax = 0u;  // 002B2FFD xor eax, eax
        c.edi = Pop(c);  // 002B2FFF pop edi
        W32(0x92BF74u, c.eax);  // 002B3000 mov [0x0092BF74], eax
        c.esi = Pop(c);  // 002B3005 pop esi
    }
    c.ecx = R32(0x92BF78u);  // 002B3006 mov ecx, [0x0092BF78]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 002B300C imul eax, eax, 0x2C
    c.eax = c.eax + c.ecx;  // 002B300F add eax, ecx
    c.ecx = R32(c.esp + 0x10u);  // 002B3011 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx);  // 002B3015 mov edx, [ecx]
    W32(c.eax, c.edx);  // 002B3017 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 002B3019 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 002B301C mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002B301F mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 002B3022 mov [eax+0x08], ecx
    c.edx = R32(c.ebx);  // 002B3025 mov edx, [ebx]
    W32(c.eax + 0xCu, c.edx);  // 002B3027 mov [eax+0x0C], edx
    c.ecx = R32(c.ebx + 0x4u);  // 002B302A mov ecx, [ebx+0x04]
    W32(c.eax + 0x10u, c.ecx);  // 002B302D mov [eax+0x10], ecx
    c.edx = R32(c.ebx + 0x8u);  // 002B3030 mov edx, [ebx+0x08]
    W32(c.eax + 0x14u, c.edx);  // 002B3033 mov [eax+0x14], edx
    c.ecx = R32(c.ebp);  // 002B3036 mov ecx, [ebp]
    W32(c.eax + 0x18u, c.ecx);  // 002B3039 mov [eax+0x18], ecx
    c.edx = R32(c.ebp + 0x4u);  // 002B303C mov edx, [ebp+0x04]
    W32(c.eax + 0x1Cu, c.edx);  // 002B303F mov [eax+0x1C], edx
    c.ecx = R32(c.ebp + 0x8u);  // 002B3042 mov ecx, [ebp+0x08]
    W32(c.eax + 0x20u, c.ecx);  // 002B3045 mov [eax+0x20], ecx
    c.edx = R32(c.ebp + 0xCu);  // 002B3048 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esp + 0x18u);  // 002B304B mov ecx, [esp+0x18]
    W32(c.eax + 0x24u, c.edx);  // 002B304F mov [eax+0x24], edx
    W32(c.eax + 0x28u, c.ecx);  // 002B3052 mov [eax+0x28], ecx
    c.eax = R32(c.esp + 0x24u);  // 002B3055 mov eax, [esp+0x24]
    ua = c.eax;
    c.eax = R32(c.esp + 0x1Cu);  // 002B305B mov eax, [esp+0x1C]
    if (ua == 0) goto loc_002B3088;  // 002B305F jz 0x002B3088
    if (c.eax == 0) goto loc_002B3088;  // 002B3063 jz 0x002B3088
    LoadSS(c, 1, R32(0x83EB20u));  // 002B3065 movss xmm1, dword ptr [0x0083EB20]
    c.edx = R32(0x92BF84u);  // 002B306D mov edx, [0x0092BF84]
    c.ecx = R32(0x92BF74u);  // 002B3073 mov ecx, [0x0092BF74]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002B3079 cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002B307D divss xmm1, xmm0
    W32(c.edx + c.ecx * 4, c.xmm[1].u[0]);  // 002B3081 movss [edx+ecx*4], xmm1
    goto loc_002B309C;  // 002B3086 jmp 0x002B309C
loc_002B3088:
    c.edx = R32(0x92BF84u);  // 002B3088 mov edx, [0x0092BF84]
    c.ecx = R32(0x92BF74u);  // 002B308E mov ecx, [0x0092BF74]
    c.xmm[0] = X86Xmm{};  // 002B3094 xorps xmm0, xmm0
    W32(c.edx + c.ecx * 4, c.xmm[0].u[0]);  // 002B3097 movss [edx+ecx*4], xmm0
loc_002B309C:
    c.edx = R32(0x92BF74u);  // 002B309C mov edx, [0x0092BF74]
    c.ecx = R32(0x92BF7Cu);  // 002B30A2 mov ecx, [0x0092BF7C]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xBu)));  // 002B30A8 mov bl, byte ptr [esp+0x0B]
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 002B30AC mov byte ptr [ecx+edx*1], bl
    c.edx = R32(0x92BF74u);  // 002B30AF mov edx, [0x0092BF74]
    c.ecx = R32(0x92BF80u);  // 002B30B5 mov ecx, [0x0092BF80]
    W32(c.ecx + c.edx * 4, c.eax);  // 002B30BB mov [ecx+edx*4], eax
    W32(0x92BF74u, R32(0x92BF74u) + 1u);  // 002B30BE inc [0x0092BF74]
loc_002B30C4:
    c.ebp = Pop(c);  // 002B30C4 pop ebp
    c.ebx = Pop(c);  // 002B30C5 pop ebx
    c.ecx = Pop(c);  // 002B30C6 pop ecx
    return Ret(c);  // 002B30C7 ret
}

// DebugDraw_AddString (002B30D0)
// DebugDraw_AddString: a string at a position in a colour (edi) and scale, up to 0x100 strings, the arrays made on
// first use. eax the new count (the count + 1 when full, 0 when off)
void DebugDraw_AddString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002B30D0 push ecx
    c.eax = R32(0x92BE80u);  // 002B30D1 mov eax, [0x0092BE80]
    ua = c.eax;
    Push(c, c.ebp);  // 002B30D8 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002B30D9 mov ebp, [esp+0x0C]
    if (ua == 0) goto loc_002B31ED;  // 002B30DD jz 0x002B31ED
    Push(c, c.esi);  // 002B30E3 push esi
    c.esi = R32(0x92BF64u);  // 002B30E4 mov esi, [0x0092BF64]
    c.eax = c.esi + 0x1u;  // 002B30EA lea eax, [esi+0x01]
    ua = c.eax; ub = 0x100u;
    W32(0x92BF60u, 0x100u);  // 002B30F2 mov dword ptr [0x0092BF60], 0x100
    if (int32_t(ua) > int32_t(ub)) goto loc_002B31EC;  // 002B30FC jnle 0x002B31EC
    c.eax = R32(c.esp + 0x1Cu);  // 002B3102 mov eax, [esp+0x1C]
    if (c.eax != 0) {  // 002B3108 jz 0x002B3116
        SetLow8(c.ecx, uint32_t(R8(0x92BF88u)));  // 002B310A mov cl, byte ptr [0x0092BF88]
        W8(c.esp + 0xBu, uint8_t((c.ecx & 0xFF)));  // 002B3110 mov byte ptr [esp+0x0B], cl
        goto loc_002B311B;  // 002B3114 jmp 0x002B311B
    }
    W8(c.esp + 0xBu, uint8_t(0x2u));  // 002B3116 mov byte ptr [esp+0x0B], 0x02
loc_002B311B:
    c.eax = R32(0x92BF68u);  // 002B311B mov eax, [0x0092BF68]
    if (c.eax == 0) {  // 002B3122 jnz 0x002B316E
        Push(c, c.ebx);  // 002B3124 push ebx
        Push(c, 0x8400u);  // 002B3125 push 0x8400
        CallAt(c, 0x00042C10, 0x002B312F);  // 002B312A call 0x00042C10
        Push(c, 0x8400u);  // 002B312F push 0x8400
        c.esi = c.eax;  // 002B3134 mov esi, eax
        Push(c, 0x0u);  // 002B3136 push 0x00
        Push(c, c.esi);  // 002B3138 push esi
        CallAt(c, 0x002971A0, 0x002B313E);  // 002B3139 call 0x002971A0
        c.eax = R32(0x92BF60u);  // 002B313E mov eax, [0x0092BF60]
        Push(c, c.eax);  // 002B3143 push eax
        W32(0x92BF68u, c.esi);  // 002B3144 mov [0x0092BF68], esi
        c.ebx = c.eax;  // 002B314A mov ebx, eax
        CallAt(c, 0x00042C10, 0x002B3151);  // 002B314C call 0x00042C10
        Push(c, c.ebx);  // 002B3151 push ebx
        c.esi = c.eax;  // 002B3152 mov esi, eax
        Push(c, 0x0u);  // 002B3154 push 0x00
        Push(c, c.esi);  // 002B3156 push esi
        CallAt(c, 0x002971A0, 0x002B315C);  // 002B3157 call 0x002971A0
        c.esp = c.esp + 0x20u;  // 002B315C add esp, 0x20
        W32(0x92BF6Cu, c.esi);  // 002B315F mov [0x0092BF6C], esi
        c.esi = 0u;  // 002B3165 xor esi, esi
        W32(0x92BF64u, c.esi);  // 002B3167 mov [0x0092BF64], esi
        c.ebx = Pop(c);  // 002B316D pop ebx
    }
    c.eax = R32(0x92BF68u);  // 002B316E mov eax, [0x0092BF68]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x84u));  // 002B3173 imul esi, esi, 0x84
    c.edx = R32(c.ebp);  // 002B3179 mov edx, [ebp]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002B317C movss xmm0, dword ptr [esp+0x14]
    c.esi = c.esi + c.eax;  // 002B3182 add esi, eax
    W32(c.esi, c.edx);  // 002B3184 mov [esi], edx
    c.eax = R32(c.ebp + 0x4u);  // 002B3186 mov eax, [ebp+0x04]
    W32(c.esi + 0x4u, c.eax);  // 002B3189 mov [esi+0x04], eax
    c.ecx = R32(c.ebp + 0x8u);  // 002B318C mov ecx, [ebp+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 002B318F mov [esi+0x08], ecx
    c.edx = R32(c.edi);  // 002B3192 mov edx, [edi]
    W32(c.esi + 0xCu, c.edx);  // 002B3194 mov [esi+0x0C], edx
    c.eax = R32(c.edi + 0x4u);  // 002B3197 mov eax, [edi+0x04]
    W32(c.esi + 0x10u, c.eax);  // 002B319A mov [esi+0x10], eax
    c.ecx = R32(c.edi + 0x8u);  // 002B319D mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x18u);  // 002B31A0 mov eax, [esp+0x18]
    W32(c.esi + 0x14u, c.ecx);  // 002B31A4 mov [esi+0x14], ecx
    c.edx = R32(c.edi + 0xCu);  // 002B31A7 mov edx, [edi+0x0C]
    Push(c, 0x5Fu);  // 002B31AA push 0x5F
    Push(c, c.eax);  // 002B31AC push eax
    c.ecx = c.esi + 0x20u;  // 002B31AD lea ecx, [esi+0x20]
    Push(c, c.ecx);  // 002B31B0 push ecx
    W32(c.esi + 0x18u, c.edx);  // 002B31B1 mov [esi+0x18], edx
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 002B31B4 movss [esi+0x1C], xmm0
    CallAt(c, 0x001EED80, 0x002B31BE);  // 002B31B9 call 0x001EED80
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x17u)));  // 002B31BE mov cl, byte ptr [esp+0x17]
    W8(c.esi + 0x7Fu, uint8_t(0x0u));  // 002B31C2 mov byte ptr [esi+0x7F], 0x00
    W32(c.esi + 0x80u, 0x0u);  // 002B31C6 mov dword ptr [esi+0x80], 0x00
    c.edx = R32(0x92BF64u);  // 002B31D0 mov edx, [0x0092BF64]
    c.eax = R32(0x92BF6Cu);  // 002B31D6 mov eax, [0x0092BF6C]
    W8(c.eax + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 002B31DB mov byte ptr [eax+edx*1], cl
    c.eax = R32(0x92BF64u);  // 002B31DE mov eax, [0x0092BF64]
    c.esp = c.esp + 0xCu;  // 002B31E3 add esp, 0x0C
    c.eax = c.eax + 1u;  // 002B31E6 inc eax
    W32(0x92BF64u, c.eax);  // 002B31E7 mov [0x0092BF64], eax
loc_002B31EC:
    c.esi = Pop(c);  // 002B31EC pop esi
loc_002B31ED:
    c.ebp = Pop(c);  // 002B31ED pop ebp
    c.ecx = Pop(c);  // 002B31EE pop ecx
    return Ret(c);  // 002B31EF ret
}

// DebugDraw_Flush (002AB560)
// DebugDraw_Flush: with flip set the frame parity flipped and this frame's tag the new parity, else the one-frame
// tag 2. Strings with the tag removed (the last moved into the gap) and the rest handed to the renderer
// (0x928568); lines with the tag lose a frame of life and fade their alpha (+0x24), those dead removed the same way,
// and the rest handed to the renderer (0x92856c). eax the line call's result, else 0
void DebugDraw_Flush(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x92BE80u);  // 002AB560 mov eax, [0x0092BE80]
    if (c.eax == 0) goto loc_002AB6F1;  // 002AB567 jz 0x002AB6F1
    c.eax = R32(c.esp + 0x4u);  // 002AB56D mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 002AB573 push ebx
    if (ua != 0) {  // 002AB574 jz 0x002AB589
        SetLow8(c.eax, uint32_t(R8(0x92BF88u)));  // 002AB576 mov al, byte ptr [0x0092BF88]
        SetLow8(c.eax, ((c.eax & 0xFF) == 0) ? 1u : 0u);  // 002AB57D setz al
        W8(0x92BF88u, uint8_t((c.eax & 0xFF)));  // 002AB580 mov byte ptr [0x0092BF88], al
        SetLow8(c.ebx, (c.eax & 0xFF));  // 002AB585 mov bl, al
        goto loc_002AB58B;  // 002AB587 jmp 0x002AB58B
    }
    SetLow8(c.ebx, 0x2u);  // 002AB589 mov bl, 0x02
loc_002AB58B:
    c.eax = R32(0x92BF68u);  // 002AB58B mov eax, [0x0092BF68]
    ua = c.eax;
    Push(c, c.ebp);  // 002AB592 push ebp
    Push(c, c.esi);  // 002AB593 push esi
    Push(c, c.edi);  // 002AB594 push edi
    if (ua == 0) goto loc_002AB609;  // 002AB595 jz 0x002AB609
    c.esi = R32(0x92BF64u);  // 002AB597 mov esi, [0x0092BF64]
    c.eax = 0u;  // 002AB59D xor eax, eax
    if (int32_t(c.esi) <= 0) goto loc_002AB5F9;  // 002AB5A1 jle 0x002AB5F9
    c.ecx = R32(0x92BF6Cu);  // 002AB5A3 mov ecx, [0x0092BF6C]
    c.ebp = 0u;  // 002AB5A9 xor ebp, ebp
    goto loc_002AB5B0;  // 002AB5AB jmp 0x002AB5B0
loc_002AB5B0:
    if (uint32_t(R8(c.ecx + c.eax * 1)) == (c.ebx & 0xFF)) {  // 002AB5B3 jnz 0x002AB5EE
        c.esi = c.esi - 1u;  // 002AB5B5 dec esi
        W32(0x92BF64u, c.esi);  // 002AB5B6 mov [0x0092BF64], esi
        SetLow8(c.edx, uint32_t(R8(c.ecx + c.esi * 1)));  // 002AB5BC mov dl, byte ptr [ecx+esi*1]
        W8(c.ecx + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 002AB5BF mov byte ptr [ecx+eax*1], dl
        c.esi = R32(0x92BF64u);  // 002AB5C2 mov esi, [0x0092BF64]
        c.ecx = R32(0x92BF68u);  // 002AB5C8 mov ecx, [0x0092BF68]
        c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x84u));  // 002AB5CE imul esi, esi, 0x84
        c.esi = c.esi + c.ecx;  // 002AB5D4 add esi, ecx
        c.edi = c.ecx + c.ebp * 1;  // 002AB5D6 lea edi, [ecx+ebp*1]
        c.ecx = 0x21u;  // 002AB5D9 mov ecx, 0x21
        x86_rep_movs(c, kernel::g_base, 4);  // 002AB5DE rep movsd
        c.ecx = R32(0x92BF6Cu);  // 002AB5E0 mov ecx, [0x0092BF6C]
        c.esi = R32(0x92BF64u);  // 002AB5E6 mov esi, [0x0092BF64]
        goto loc_002AB5F5;  // 002AB5EC jmp 0x002AB5F5
    }
    c.eax = c.eax + 1u;  // 002AB5EE inc eax
    c.ebp = c.ebp + 0x84u;  // 002AB5EF add ebp, 0x84
loc_002AB5F5:
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002AB5B0;  // 002AB5F7 jl 0x002AB5B0
loc_002AB5F9:
    c.eax = R32(0x92BF68u);  // 002AB5F9 mov eax, [0x0092BF68]
    Push(c, c.esi);  // 002AB5FE push esi
    Push(c, c.eax);  // 002AB5FF push eax
    CallAt(c, R32(0x928568u), 0x002AB606);  // 002AB600 call [0x00928568]
    c.esp = c.esp + 0x8u;  // 002AB606 add esp, 0x08
loc_002AB609:
    c.eax = R32(0x92BF78u);  // 002AB609 mov eax, [0x0092BF78]
    if (c.eax == 0) goto loc_002AB6ED;  // 002AB610 jz 0x002AB6ED
    c.edx = R32(0x92BF74u);  // 002AB616 mov edx, [0x0092BF74]
    c.eax = 0u;  // 002AB61C xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_002AB6DD;  // 002AB620 jle 0x002AB6DD
    c.ecx = R32(0x92BF80u);  // 002AB626 mov ecx, [0x0092BF80]
    c.ebp = 0u;  // 002AB62C xor ebp, ebp
    // 002AB62E mov edi, edi (filler)
loc_002AB630:
    c.edx = R32(0x92BF7Cu);  // 002AB630 mov edx, [0x0092BF7C]
    if (uint32_t(R8(c.edx + c.eax * 1)) != (c.ebx & 0xFF)) goto loc_002AB6CB;  // 002AB639 jnz 0x002AB6CB
    W32(c.ecx + c.eax * 4, R32(c.ecx + c.eax * 4) - 1u);  // 002AB63F dec [ecx+eax*4]
    c.ecx = R32(0x92BF78u);  // 002AB642 mov ecx, [0x0092BF78]
    c.edx = R32(0x92BF84u);  // 002AB648 mov edx, [0x0092BF84]
    LoadSS(c, 0, R32(c.ecx + c.ebp * 1 + 0x24u));  // 002AB64E movss xmm0, dword ptr [ecx+ebp*1+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + c.eax * 4);  // 002AB654 subss xmm0, [edx+eax*4]
    W32(c.ecx + c.ebp * 1 + 0x24u, c.xmm[0].u[0]);  // 002AB659 movss [ecx+ebp*1+0x24], xmm0
    c.ecx = R32(0x92BF80u);  // 002AB65F mov ecx, [0x0092BF80]
    if (int32_t(R32(c.ecx + c.eax * 4)) > int32_t(0x0u)) goto loc_002AB6CB;  // 002AB669 jnle 0x002AB6CB
    c.ecx = R32(0x92BF74u);  // 002AB66B mov ecx, [0x0092BF74]
    c.edx = R32(0x92BF7Cu);  // 002AB671 mov edx, [0x0092BF7C]
    c.ecx = c.ecx - 1u;  // 002AB677 dec ecx
    W32(0x92BF74u, c.ecx);  // 002AB678 mov [0x0092BF74], ecx
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.ecx * 1)));  // 002AB67E mov cl, byte ptr [edx+ecx*1]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002AB681 mov byte ptr [edx+eax*1], cl
    c.ecx = R32(0x92BF80u);  // 002AB684 mov ecx, [0x0092BF80]
    c.edx = R32(0x92BF74u);  // 002AB68A mov edx, [0x0092BF74]
    c.edx = R32(c.ecx + c.edx * 4);  // 002AB690 mov edx, [ecx+edx*4]
    W32(c.ecx + c.eax * 4, c.edx);  // 002AB693 mov [ecx+eax*4], edx
    c.ecx = R32(0x92BF84u);  // 002AB696 mov ecx, [0x0092BF84]
    c.edx = R32(0x92BF74u);  // 002AB69C mov edx, [0x0092BF74]
    c.edx = R32(c.ecx + c.edx * 4);  // 002AB6A2 mov edx, [ecx+edx*4]
    W32(c.ecx + c.eax * 4, c.edx);  // 002AB6A5 mov [ecx+eax*4], edx
    c.esi = R32(0x92BF74u);  // 002AB6A8 mov esi, [0x0092BF74]
    c.ecx = R32(0x92BF78u);  // 002AB6AE mov ecx, [0x0092BF78]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x2Cu));  // 002AB6B4 imul esi, esi, 0x2C
    c.esi = c.esi + c.ecx;  // 002AB6B7 add esi, ecx
    c.edi = c.ecx + c.ebp * 1;  // 002AB6B9 lea edi, [ecx+ebp*1]
    c.ecx = 0xBu;  // 002AB6BC mov ecx, 0x0B
    x86_rep_movs(c, kernel::g_base, 4);  // 002AB6C1 rep movsd
    c.ecx = R32(0x92BF80u);  // 002AB6C3 mov ecx, [0x0092BF80]
    goto loc_002AB6CF;  // 002AB6C9 jmp 0x002AB6CF
loc_002AB6CB:
    c.eax = c.eax + 1u;  // 002AB6CB inc eax
    c.ebp = c.ebp + 0x2Cu;  // 002AB6CC add ebp, 0x2C
loc_002AB6CF:
    c.edx = R32(0x92BF74u);  // 002AB6CF mov edx, [0x0092BF74]
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002AB630;  // 002AB6D7 jl 0x002AB630
loc_002AB6DD:
    c.eax = R32(0x92BF78u);  // 002AB6DD mov eax, [0x0092BF78]
    Push(c, c.edx);  // 002AB6E2 push edx
    Push(c, c.eax);  // 002AB6E3 push eax
    CallAt(c, R32(0x92856Cu), 0x002AB6EA);  // 002AB6E4 call [0x0092856C]
    c.esp = c.esp + 0x8u;  // 002AB6EA add esp, 0x08
loc_002AB6ED:
    c.edi = Pop(c);  // 002AB6ED pop edi
    c.esi = Pop(c);  // 002AB6EE pop esi
    c.ebp = Pop(c);  // 002AB6EF pop ebp
    c.ebx = Pop(c);  // 002AB6F0 pop ebx
loc_002AB6F1:
    return Ret(c);  // 002AB6F1 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002B2F20) { decomp::exact::DebugDraw_AddLine(ctx); }
DECOMP_FUNC(002B30D0) { decomp::exact::DebugDraw_AddString(ctx); }
DECOMP_FUNC(002AB560) { decomp::exact::DebugDraw_Flush(ctx); }
