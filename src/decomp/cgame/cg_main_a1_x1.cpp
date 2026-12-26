// cgame/cg_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// HudElem_ClearAll (0024AD30)
// every client HUD element freed and cleared
void HudElem_ClearAll(X86Context& c) {
    c.ecx = 0u;  // 0024AD30 xor ecx, ecx
    c.eax = 0u;  // 0024AD32 xor eax, eax
    Push(c, c.edi);  // 0024AD34 push edi
loc_0024AD35:
    if (R32(c.eax + 0x94CC88u) != c.ecx) {  // 0024AD3B jz 0x0024AD43
        W32(c.eax + 0x94CC88u, c.ecx);  // 0024AD3D mov [eax+0x94CC88], ecx
    }
    c.eax = c.eax + 0x7Cu;  // 0024AD43 add eax, 0x7C
    if (c.eax < 0x7C0u) goto loc_0024AD35;  // 0024AD4B jb 0x0024AD35
    c.ecx = 0x1F0u;  // 0024AD4D mov ecx, 0x1F0
    c.eax = 0u;  // 0024AD52 xor eax, eax
    c.edi = 0x94CC88u;  // 0024AD54 mov edi, 0x94CC88
    x86_rep_stos(c, kernel::g_base, 4);  // 0024AD59 rep stosd
    c.edi = Pop(c);  // 0024AD5B pop edi
    return Ret(c);  // 0024AD5C ret
}

// Loc_CountChars (002C0120)
// Loc_CountChars: the characters of a string (edx) drawn: with double-byte text on (0x93e750) and the language
// (0x93f7fc's +0x20) 8 to 11 (GB2312, Big5, Shift-JIS, KS X 1001), a lead and trail byte in that encoding's ranges
// count as one; "^" and a digit (a colour code) and line ends are not counted. ecx the last character (or the
// colour digit), edx the string's end
void Loc_CountChars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0u;  // 002C0120 xor eax, eax
    if (c.edx == 0) goto loc_002C0281;  // 002C0124 jz 0x002C0281
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002C0281;  // 002C012D jz 0x002C0281
    Push(c, c.ebx);  // 002C0133 push ebx
    Push(c, c.esi);  // 002C0134 push esi
    c.esi = R32(0x93F7FCu);  // 002C0135 mov esi, [0x0093F7FC]
    Push(c, c.edi);  // 002C013B push edi
    c.edi = R32(0x93E750u);  // 002C013C mov edi, [0x0093E750]
loc_002C0142:
    if (c.edi == 0) goto loc_002C0249;  // 002C0144 jz 0x002C0249
    c.ecx = R32(c.esi + 0x20u);  // 002C014A mov ecx, [esi+0x20]
    c.ecx = c.ecx + 0xFFFFFFF8u;  // 002C014D add ecx, 0xFFFFFFF8
    if (c.ecx > 0x3u) goto loc_002C0249;  // 002C0153 jnbe 0x002C0249
    switch (R32(c.ecx * 4 + 0x2C0284u)) {  // 002C0159 jmp [ecx*4+0x2C0284]
    case 0x2C0160u: goto loc_002C0160;
    case 0x2C019Cu: goto loc_002C019C;
    case 0x2C01E2u: goto loc_002C01E2;
    case 0x2C021Fu: goto loc_002C021F;
    default: return Jump(c, R32(c.ecx * 4 + 0x2C0284u));
    }
loc_002C0160:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 002C0160 mov cl, byte ptr [edx]
    ua = (c.ecx & 0xFF); ub = 0xB0u;
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x1u)));  // 002C0165 mov bl, byte ptr [edx+0x01]
    if (ua < ub) goto loc_002C0249;  // 002C0168 jb 0x002C0249
    if ((c.ecx & 0xFF) > 0xC8u) goto loc_002C0249;  // 002C0171 jnbe 0x002C0249
    if ((c.ebx & 0xFF) <= 0xA0u) goto loc_002C0249;  // 002C017A jbe 0x002C0249
    if ((c.ebx & 0xFF) >= 0xFFu) goto loc_002C0249;  // 002C0183 jnb 0x002C0249
    c.ecx = (c.ecx & 0xFF);  // 002C0189 movzx ecx, cl
    c.ebx = (c.ebx & 0xFF);  // 002C018C movzx ebx, bl
    c.ecx = c.ecx << 8u;  // 002C018F shl ecx, 0x08
    c.ecx = c.ecx + c.ebx;  // 002C0192 add ecx, ebx
    c.edx = c.edx + 0x2u;  // 002C0194 add edx, 0x02
    goto loc_002C024D;  // 002C0197 jmp 0x002C024D
loc_002C019C:
    c.ecx = uint32_t(R8(c.edx));  // 002C019C movzx ecx, byte ptr [edx]
    c.ebx = uint32_t(R8(c.edx + 0x1u));  // 002C019F movzx ebx, byte ptr [edx+0x01]
    c.ecx = c.ecx << 8u;  // 002C01A3 shl ecx, 0x08
    c.ecx = c.ecx + c.ebx;  // 002C01A6 add ecx, ebx
    c.ebx = c.ecx;  // 002C01A8 mov ebx, ecx
    c.ebx = c.ebx >> 8u;  // 002C01AA shr ebx, 0x08
    if ((c.ebx & 0xFF) >= 0xA1u) {  // 002C01B0 jb 0x002C01B7
        if ((c.ebx & 0xFF) <= 0xC6u) goto loc_002C01C9;  // 002C01B5 jbe 0x002C01C9
    }
    if ((c.ebx & 0xFF) < 0xC9u) goto loc_002C0249;  // 002C01BA jb 0x002C0249
    if ((c.ebx & 0xFF) > 0xF9u) goto loc_002C0249;  // 002C01C3 jnbe 0x002C0249
loc_002C01C9:
    if ((c.ecx & 0xFF) >= 0x40u) {  // 002C01CC jb 0x002C01D3
        if ((c.ecx & 0xFF) <= 0x7Eu) goto loc_002C01DD;  // 002C01D1 jbe 0x002C01DD
    }
    if ((c.ecx & 0xFF) < 0xA1u) goto loc_002C0249;  // 002C01D6 jb 0x002C0249
    if ((c.ecx & 0xFF) > 0xFEu) goto loc_002C0249;  // 002C01DB jnbe 0x002C0249
loc_002C01DD:
    c.edx = c.edx + 0x2u;  // 002C01DD add edx, 0x02
    goto loc_002C024D;  // 002C01E0 jmp 0x002C024D
loc_002C01E2:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 002C01E2 mov cl, byte ptr [edx]
    ua = (c.ecx & 0xFF); ub = 0x81u;
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x1u)));  // 002C01E7 mov bl, byte ptr [edx+0x01]
    if (ua >= ub) {  // 002C01EA jb 0x002C01F1
        if ((c.ecx & 0xFF) <= 0x9Fu) goto loc_002C01FB;  // 002C01EF jbe 0x002C01FB
    }
    if ((c.ecx & 0xFF) < 0xE0u) goto loc_002C0249;  // 002C01F4 jb 0x002C0249
    if ((c.ecx & 0xFF) > 0xEFu) goto loc_002C0249;  // 002C01F9 jnbe 0x002C0249
loc_002C01FB:
    if ((c.ebx & 0xFF) >= 0x40u) {  // 002C01FE jb 0x002C0205
        if ((c.ebx & 0xFF) <= 0x7Eu) goto loc_002C020F;  // 002C0203 jbe 0x002C020F
    }
    if ((c.ebx & 0xFF) < 0x80u) goto loc_002C0249;  // 002C0208 jb 0x002C0249
    if ((c.ebx & 0xFF) > 0xFCu) goto loc_002C0249;  // 002C020D jnbe 0x002C0249
loc_002C020F:
    c.ecx = (c.ecx & 0xFF);  // 002C020F movzx ecx, cl
    c.ebx = (c.ebx & 0xFF);  // 002C0212 movzx ebx, bl
    c.ecx = c.ecx << 8u;  // 002C0215 shl ecx, 0x08
    c.ecx = c.ecx + c.ebx;  // 002C0218 add ecx, ebx
    c.edx = c.edx + 0x2u;  // 002C021A add edx, 0x02
    goto loc_002C024D;  // 002C021D jmp 0x002C024D
loc_002C021F:
    c.ecx = uint32_t(R8(c.edx));  // 002C021F movzx ecx, byte ptr [edx]
    c.ebx = uint32_t(R8(c.edx + 0x1u));  // 002C0222 movzx ebx, byte ptr [edx+0x01]
    c.ecx = c.ecx << 8u;  // 002C0226 shl ecx, 0x08
    c.ecx = c.ecx + c.ebx;  // 002C0229 add ecx, ebx
    c.ebx = c.ecx;  // 002C022B mov ebx, ecx
    c.ebx = c.ebx >> 8u;  // 002C022D shr ebx, 0x08
    if ((c.ebx & 0xFF) < 0xA1u) goto loc_002C0249;  // 002C0233 jb 0x002C0249
    if ((c.ebx & 0xFF) > 0xF7u) goto loc_002C0249;  // 002C0238 jnbe 0x002C0249
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002C0249;  // 002C023D jbe 0x002C0249
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002C0249;  // 002C0242 jnb 0x002C0249
    c.edx = c.edx + 0x2u;  // 002C0244 add edx, 0x02
    goto loc_002C024D;  // 002C0247 jmp 0x002C024D
loc_002C0249:
    c.ecx = uint32_t(R8(c.edx));  // 002C0249 movzx ecx, byte ptr [edx]
    c.edx = c.edx + 1u;  // 002C024C inc edx
loc_002C024D:
    if (c.ecx == 0x5Eu) {  // 002C0250 jnz 0x002C026A
        if (c.edx == 0) goto loc_002C0274;  // 002C0254 jz 0x002C0274
        SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 002C0256 mov cl, byte ptr [edx]
        if ((c.ecx & 0xFF) == 0x5Eu) goto loc_002C0274;  // 002C025B jz 0x002C0274
        if (int8_t((c.ecx & 0xFF)) < int8_t(0x30u)) goto loc_002C0274;  // 002C0260 jl 0x002C0274
        if (int8_t((c.ecx & 0xFF)) > int8_t(0x39u)) goto loc_002C0274;  // 002C0265 jnle 0x002C0274
        c.edx = c.edx + 1u;  // 002C0267 inc edx
        goto loc_002C0275;  // 002C0268 jmp 0x002C0275
    }
    if (c.ecx == 0xAu) goto loc_002C0275;  // 002C026D jz 0x002C0275
    if (c.ecx == 0xDu) goto loc_002C0275;  // 002C0272 jz 0x002C0275
loc_002C0274:
    c.eax = c.eax + 1u;  // 002C0274 inc eax
loc_002C0275:
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_002C0142;  // 002C0278 jnz 0x002C0142
    c.edi = Pop(c);  // 002C027E pop edi
    c.esi = Pop(c);  // 002C027F pop esi
    c.ebx = Pop(c);  // 002C0280 pop ebx
loc_002C0281:
    return Ret(c);  // 002C0281 ret
}

// HudElem_SetTimerKind (002FB500)
// HudElem_SetTimerKind: hud element index (0x94cc88, 0x7c bytes each) becomes a timer of a kind running for seconds:
// its fields cleared, the kind at +0, its time (+0x5c) cg.time 0x98540c plus the milliseconds. A time not above 0
// formats "time %g should be > 0" (unless kind 5) and goes on. The game keeps the milliseconds in its kind argument's
// slot (kind_slot). eax the time, ecx and edx as the calls leave them
void HudElem_SetTimerKind(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    x87_push(c, double(F(c.esp + 0x8u)));  // 002FB500 fld [esp+0x08]
    Push(c, c.ebx);  // 002FB504 push ebx
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002FB505 fmul [0x0083EB9C]
    Push(c, c.ebp);  // 002FB50B push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002FB50C mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002FB510 push esi
    c.esi = c.eax;  // 002FB511 mov esi, eax
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x7Cu));  // 002FB513 imul esi, esi, 0x7C
    Push(c, c.edi);  // 002FB516 push edi
    c.esp = c.esp - 0x8u;  // 002FB517 sub esp, 0x08
    c.esi = c.esi + 0x94CC88u;  // 002FB51A add esi, 0x94CC88
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002FB520 fstp [esp]
    CallAt(c, 0x001EF3FD, 0x002FB528);  // 002FB523 call 0x001EF3FD
    c.esp = c.esp + 0x8u;  // 002FB528 add esp, 0x08
    CallAt(c, 0x001F0BF4, 0x002FB530);  // 002FB52B call 0x001F0BF4
    c.ebx = c.eax;  // 002FB530 mov ebx, eax
    c.edi = 0u;  // 002FB532 xor edi, edi
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0x14u, c.ebx);  // 002FB536 mov [esp+0x14], ebx
    if (int32_t(ua) > int32_t(ub)) goto loc_002FB55E;  // 002FB53A jnle 0x002FB55E
    if (c.ebp == 0x5u) goto loc_002FB55E;  // 002FB53F jz 0x002FB55E
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002FB541 fild [esp+0x14]
    c.esp = c.esp - 0x8u;  // 002FB545 sub esp, 0x08
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002FB548 fmul [0x0083EB4C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002FB54E fstp [esp]
    Push(c, 0x8323F4u);  // 002FB551 push 0x8323F4
    CallAt(c, 0x002A93D0, 0x002FB55B);  // 002FB556 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FB55B add esp, 0x0C
loc_002FB55E:
    c.eax = R32(0x98540Cu);  // 002FB55E mov eax, [0x0098540C]
    c.xmm[0] = X86Xmm{};  // 002FB563 xorps xmm0, xmm0
    W32(c.esi + 0x30u, c.edi);  // 002FB566 mov [esi+0x30], edi
    W32(c.esi + 0x34u, c.edi);  // 002FB569 mov [esi+0x34], edi
    W32(c.esi + 0x38u, c.edi);  // 002FB56C mov [esi+0x38], edi
    W32(c.esi + 0x3Cu, c.edi);  // 002FB56F mov [esi+0x3C], edi
    W32(c.esi + 0x40u, c.edi);  // 002FB572 mov [esi+0x40], edi
    W32(c.esi + 0x44u, c.edi);  // 002FB575 mov [esi+0x44], edi
    W32(c.esi + 0x48u, c.edi);  // 002FB578 mov [esi+0x48], edi
    W32(c.esi + 0x60u, c.edi);  // 002FB57B mov [esi+0x60], edi
    W32(c.esi + 0x68u, c.edi);  // 002FB57E mov [esi+0x68], edi
    c.eax = c.eax + c.ebx;  // 002FB581 add eax, ebx
    c.edi = Pop(c);  // 002FB583 pop edi
    W32(c.esi, c.ebp);  // 002FB584 mov [esi], ebp
    W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 002FB586 movss [esi+0x64], xmm0
    W32(c.esi + 0x5Cu, c.eax);  // 002FB58B mov [esi+0x5C], eax
    c.esi = Pop(c);  // 002FB58E pop esi
    c.ebp = Pop(c);  // 002FB58F pop ebp
    c.ebx = Pop(c);  // 002FB590 pop ebx
    return Ret(c);  // 002FB591 ret
}

// CallLeave (00379B20)
// a call that leaves eax, ecx and edx as the callee leaves them (the caller reads them on); the regs set first
void CallLeave(X86Context& c) {
    c.ecx = 0x975810u;  // 00379B20 mov ecx, 0x975810
    return Jump(c, 0x0011D640);  // 00379B25 jmp 0x0011D640
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0024AD30) { decomp::exact::HudElem_ClearAll(ctx); }
DECOMP_FUNC(002C0120) { decomp::exact::Loc_CountChars(ctx); }
DECOMP_FUNC(002FB500) { decomp::exact::HudElem_SetTimerKind(ctx); }
DECOMP_FUNC(00379B20) { decomp::exact::CallLeave(ctx); }
