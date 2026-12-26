// ui/ui_panel: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Panel_ReadString (00316580)
// a string read from a panel file (the data at base, the read offset at *cursor): a 16-bit length, then that many
// characters appended one by one to out, the offset moved past each before its append. Each character goes out as
// the game's local holds it: its low byte over the ecx the function was given (pushed there). The appends run at
// the game's depth (3 registers pushed). eax the last append's, or the length
void Panel_ReadString(X86Context& c) {
    Push(c, c.ecx);  // 00316580 push ecx
    c.eax = R32(c.esi);  // 00316581 mov eax, [esi]
    c.ecx = 0u;  // 00316583 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.edi * 1 + 0x1u)));  // 00316585 mov ch, byte ptr [eax+edi*1+0x01]
    c.eax = c.eax + 0x2u;  // 00316589 add eax, 0x02
    Push(c, c.ebp);  // 0031658C push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0031658D mov ebp, [esp+0x0C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1 - 0x2u)));  // 00316591 mov cl, byte ptr [eax+edi*1-0x02]
    W32(c.esi, c.eax);  // 00316595 mov [esi], eax
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 00316597 movsx eax, cx
    if (int32_t(c.eax) <= 0) goto loc_003165BD;  // 0031659C jle 0x003165BD
    Push(c, c.ebx);  // 0031659E push ebx
    c.ebx = c.eax;  // 0031659F mov ebx, eax
loc_003165A1:
    c.eax = R32(c.esi);  // 003165A1 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1)));  // 003165A3 mov cl, byte ptr [eax+edi*1]
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 003165A6 mov byte ptr [esp+0x08], cl
    c.edx = R32(c.esp + 0x8u);  // 003165AA mov edx, [esp+0x08]
    c.eax = c.eax + 1u;  // 003165AE inc eax
    Push(c, c.edx);  // 003165AF push edx
    c.ecx = c.ebp;  // 003165B0 mov ecx, ebp
    W32(c.esi, c.eax);  // 003165B2 mov [esi], eax
    CallAt(c, 0x0011EB90, 0x003165B9);  // 003165B4 call 0x0011EB90
    c.ebx = c.ebx - 1u;  // 003165B9 dec ebx
    if (c.ebx != 0) goto loc_003165A1;  // 003165BA jnz 0x003165A1
    c.ebx = Pop(c);  // 003165BC pop ebx
loc_003165BD:
    c.ebp = Pop(c);  // 003165BD pop ebp
    c.ecx = Pop(c);  // 003165BE pop ecx
    return Ret(c);  // 003165BF ret
}

// Panel_Load (00337380)
// Panel_Load (esi the panel file's data, edi the panel; the name, ret 4): false (al 0) without data; else the name
// copied into the panel (+0x1d, 0x40 bytes), the element defaults made in the 16-aligned frame (the three vectors
// 0x82e160, 0x82e170, 0x82e180 scaled by 0x82e140, the colour words 0x82e290..0x82e29c) and each element of the file
// (a little-endian count first) read by Panel_ParseElement (0x3370d0: ecx the panel; the data, the read offset, the
// defaults); true (al 1)
void Panel_Load(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00337380 push ebp
    c.ebp = c.esp;  // 00337381 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00337383 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x4Cu;  // 00337386 sub esp, 0x4C
    ua = c.esi;
    Push(c, c.ebx);  // 0033738B push ebx
    W32(c.esp + 0xCu, 0x0u);  // 0033738C mov dword ptr [esp+0x0C], 0x00
    if (ua == 0) {  // 00337394 jnz 0x0033739F
        SetLow8(c.eax, 0u);  // 00337396 xor al, al
        c.ebx = Pop(c);  // 00337398 pop ebx
        c.esp = c.ebp;  // 00337399 mov esp, ebp
        c.ebp = Pop(c);  // 0033739B pop ebp
        return Ret(c, 0x4);  // 0033739C ret 0x04
    }
    c.eax = R32(c.ebp + 0x8u);  // 0033739F mov eax, [ebp+0x08]
    Push(c, 0x40u);  // 003373A2 push 0x40
    Push(c, c.eax);  // 003373A4 push eax
    c.ecx = c.edi + 0x1Du;  // 003373A5 lea ecx, [edi+0x1D]
    Push(c, c.ecx);  // 003373A8 push ecx
    CallAt(c, 0x001EED80, 0x003373AE);  // 003373A9 call 0x001EED80
    c.xmm[0] = M128(0x82E140u);  // 003373AE movaps xmm0, [0x0082E140]
    c.xmm[1] = M128(0x82E160u);  // 003373B5 movaps xmm1, [0x0082E160]
    c.edx = R32(0x82E290u);  // 003373BC mov edx, [0x0082E290]
    c.eax = R32(0x82E294u);  // 003373C2 mov eax, [0x0082E294]
    c.ecx = R32(0x82E298u);  // 003373C7 mov ecx, [0x0082E298]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 003373CD shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 003373D1 mulps xmm1, xmm0
    M128(c.esp + 0x1Cu) = c.xmm[1];  // 003373D4 movaps [esp+0x1C], xmm1
    c.xmm[1] = M128(0x82E170u);  // 003373D9 movaps xmm1, [0x0082E170]
    W32(c.esp + 0x54u, c.ecx);  // 003373E0 mov [esp+0x54], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 003373E4 mov [esp+0x4C], edx
    c.edx = R32(0x82E29Cu);  // 003373E8 mov edx, [0x0082E29C]
    W32(c.esp + 0x50u, c.eax);  // 003373EE mov [esp+0x50], eax
    c.eax = R32(c.esp + 0x18u);  // 003373F2 mov eax, [esp+0x18]
    c.ecx = 0u;  // 003373F6 xor ecx, ecx
    MulPs(c.xmm[1], c.xmm[0]);  // 003373F8 mulps xmm1, xmm0
    M128(c.esp + 0x2Cu) = c.xmm[1];  // 003373FB movaps [esp+0x2C], xmm1
    c.xmm[1] = M128(0x82E180u);  // 00337400 movaps xmm1, [0x0082E180]
    W32(c.esp + 0x58u, c.edx);  // 00337407 mov [esp+0x58], edx
    MulPs(c.xmm[1], c.xmm[0]);  // 0033740B mulps xmm1, xmm0
    M128(c.esp + 0x3Cu) = c.xmm[1];  // 0033740E movaps [esp+0x3C], xmm1
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 + 0x3u)));  // 00337413 mov ch, byte ptr [eax+esi*1+0x03]
    c.edx = uint32_t(R8(c.eax + c.esi * 1 + 0x1u));  // 00337417 movzx edx, byte ptr [eax+esi*1+0x01]
    c.eax = c.eax + 0x4u;  // 0033741C add eax, 0x04
    c.esp = c.esp + 0xCu;  // 0033741F add esp, 0x0C
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 - 0x2u)));  // 00337422 mov cl, byte ptr [eax+esi*1-0x02]
    c.ecx = c.ecx << 8u;  // 00337426 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 00337429 or ecx, edx
    c.edx = uint32_t(R8(c.eax + c.esi * 1 - 0x4u));  // 0033742B movzx edx, byte ptr [eax+esi*1-0x04]
    c.ecx = c.ecx << 8u;  // 00337430 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 00337433 or ecx, edx
    ua = c.ecx;
    W32(c.esp + 0xCu, c.eax);  // 00337437 mov [esp+0x0C], eax
    if (int32_t(ua) <= 0) goto loc_00337455;  // 0033743B jle 0x00337455
    c.ebx = c.ecx;  // 0033743D mov ebx, ecx
loc_00337440:
    c.eax = c.esp + 0x10u;  // 00337440 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00337444 push eax
    c.ecx = c.esp + 0x10u;  // 00337445 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00337449 push ecx
    Push(c, c.esi);  // 0033744A push esi
    c.ecx = c.edi;  // 0033744B mov ecx, edi
    CallAt(c, 0x003370D0, 0x00337452);  // 0033744D call 0x003370D0
    c.ebx = c.ebx - 1u;  // 00337452 dec ebx
    if (c.ebx != 0) goto loc_00337440;  // 00337453 jnz 0x00337440
loc_00337455:
    SetLow8(c.eax, 0x1u);  // 00337455 mov al, 0x01
    c.ebx = Pop(c);  // 00337457 pop ebx
    c.esp = c.ebp;  // 00337458 mov esp, ebp
    c.ebp = Pop(c);  // 0033745A pop ebp
    return Ret(c, 0x4);  // 0033745B ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00316580) { decomp::exact::Panel_ReadString(ctx); }
DECOMP_FUNC(00337380) { decomp::exact::Panel_Load(ctx); }
