// client/cl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// AnimScriptState_Clear (0001D1B0)
// clears the script state (esi): its counts and the 0x400 script references from +0x558; this in eax
void AnimScriptState_Clear(X86Context& c) {
    Push(c, c.ebx);  // 0001D1B0 push ebx
    Push(c, c.ebp);  // 0001D1B1 push ebp
    Push(c, c.edi);  // 0001D1B2 push edi
    c.edi = 0u;  // 0001D1B3 xor edi, edi
    W32(c.esi + 0x80u, c.edi);  // 0001D1B5 mov [esi+0x80], edi
    W32(c.esi + 0x9Cu, c.edi);  // 0001D1BB mov [esi+0x9C], edi
    W32(c.esi + 0xB8u, c.edi);  // 0001D1C1 mov [esi+0xB8], edi
    W32(c.esi + 0x488u, c.edi);  // 0001D1C7 mov [esi+0x488], edi
    W32(c.esi + 0x4E0u, c.edi);  // 0001D1CD mov [esi+0x4E0], edi
    W32(c.esi + 0x4E4u, c.edi);  // 0001D1D3 mov [esi+0x4E4], edi
    W32(c.esi + 0x524u, c.edi);  // 0001D1D9 mov [esi+0x524], edi
    c.ebx = c.esi + 0x558u;  // 0001D1DF lea ebx, [esi+0x558]
    c.ebp = 0x400u;  // 0001D1E5 mov ebp, 0x400
    // 0001D1EA lea ebx, [ebx] (filler)
loc_0001D1F0:
    Push(c, c.edi);  // 0001D1F0 push edi
    c.ecx = c.ebx;  // 0001D1F1 mov ecx, ebx
    CallAt(c, 0x0011D5D0, 0x0001D1F8);  // 0001D1F3 call 0x0011D5D0
    c.ebx = c.ebx + 0x4u;  // 0001D1F8 add ebx, 0x04
    c.ebp = c.ebp - 1u;  // 0001D1FB dec ebp
    if (c.ebp != 0) goto loc_0001D1F0;  // 0001D1FC jnz 0x0001D1F0
    W32(c.esi + 0x21F0u, c.edi);  // 0001D1FE mov [esi+0x21F0], edi
    W32(c.esi + 0x220Cu, c.edi);  // 0001D204 mov [esi+0x220C], edi
    W32(c.esi + 0x2228u, c.edi);  // 0001D20A mov [esi+0x2228], edi
    W32(c.esi + 0x25F8u, c.edi);  // 0001D210 mov [esi+0x25F8], edi
    W32(c.esi + 0x2650u, c.edi);  // 0001D216 mov [esi+0x2650], edi
    W32(c.esi + 0x2654u, c.edi);  // 0001D21C mov [esi+0x2654], edi
    W32(c.esi + 0x2694u, c.edi);  // 0001D222 mov [esi+0x2694], edi
    c.edi = Pop(c);  // 0001D228 pop edi
    c.ebp = Pop(c);  // 0001D229 pop ebp
    c.eax = c.esi;  // 0001D22A mov eax, esi
    c.ebx = Pop(c);  // 0001D22C pop ebx
    return Ret(c);  // 0001D22D ret
}

// PadRumble_Construct (0001ECC0)
// PadRumble_Construct (ecx the state): motors at +0xc, 0x10 bytes each. Returns the state
void PadRumble_Construct(X86Context& c) {
    Push(c, c.ebp);  // 0001ECC0 push ebp
    Push(c, c.esi);  // 0001ECC1 push esi
    c.ebp = c.ecx;  // 0001ECC2 mov ebp, ecx
    Push(c, c.edi);  // 0001ECC4 push edi
    c.esi = c.ebp + 0xCu;  // 0001ECC5 lea esi, [ebp+0x0C]
    c.edi = 0x2u;  // 0001ECC8 mov edi, 0x02
    // 0001ECCD lea ecx, [ecx] (filler)
loc_0001ECD0:
    CallAt(c, 0x001EFCC0, 0x0001ECD5);  // 0001ECD0 call 0x001EFCC0
    c.eax = c.eax & 0x80003FFFu;  // 0001ECD5 and eax, 0x80003FFF
    if (int32_t(c.eax) < 0) {  // 0001ECDA jns 0x0001ECE3
        c.eax = c.eax - 1u;  // 0001ECDC dec eax
        c.eax = c.eax | 0xFFFFC000u;  // 0001ECDD or eax, 0xFFFFC000
        c.eax = c.eax + 1u;  // 0001ECE2 inc eax
    }
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0001ECE3 cvtsi2ss xmm0, eax
    W32(c.esi, c.xmm[0].u[0]);  // 0001ECE7 movss [esi], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0001ECEB movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0001ECF3 movss [esi+0x08], xmm0
    c.xmm[0] = X86Xmm{};  // 0001ECF8 xorps xmm0, xmm0
    W32(c.esi + 0x4u, 0x3u);  // 0001ECFB mov dword ptr [esi+0x04], 0x03
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 0001ED02 movss [esi+0x0C], xmm0
    c.esi = c.esi + 0x10u;  // 0001ED07 add esi, 0x10
    c.edi = c.edi - 1u;  // 0001ED0A dec edi
    if (c.edi != 0) goto loc_0001ECD0;  // 0001ED0B jnz 0x0001ECD0
    c.edi = Pop(c);  // 0001ED0D pop edi
    c.esi = Pop(c);  // 0001ED0E pop esi
    c.eax = c.ebp;  // 0001ED0F mov eax, ebp
    c.ebp = Pop(c);  // 0001ED11 pop ebp
    return Ret(c);  // 0001ED12 ret
}

// IN_SetRumbleMotor (00056A30)
// IN_SetRumbleMotor (stdcall: pad, motor, level): a motor's target speed (level times [0x0083eeec]; motor 1 the
// first word pair, any other the second) set; when the port's feedback is not pending, its current speeds are read
// back and, when this motor's differs from its target, the feedback is sent with both targets
void IN_SetRumbleMotor(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00056A30 mov ecx, [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00056A34 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EEECu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00056A38 fmul [0x0083EEEC]
    c.eax = 0u;  // 00056A3E xor eax, eax
    SetLow8(c.eax, (c.ecx != 0x1u) ? 1u : 0u);  // 00056A43 setnz al
    Push(c, c.ebx);  // 00056A46 push ebx
    Push(c, c.esi);  // 00056A47 push esi
    c.esi = R32(c.esp + 0xCu);  // 00056A48 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00056A4C push edi
    c.edi = c.eax + c.esi * 2;  // 00056A4D lea edi, [eax+esi*2]
    c.edi = c.edi * 4 + 0x902568u;  // 00056A50 lea edi, [edi*4+0x902568]
    CallAt(c, 0x001F0BF4, 0x00056A5C);  // 00056A57 call 0x001F0BF4
    c.edx = c.esi;  // 00056A5C mov edx, esi
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x46u));  // 00056A5E imul edx, edx, 0x46
    c.ebx = c.edx + 0x9022E8u;  // 00056A61 lea ebx, [edx+0x9022E8]
    W16(c.edi + 0x2u, uint16_t((c.eax & 0xFFFF)));  // 00056A67 mov word ptr [edi+0x02], ax
    if (R32(c.ebx) != 0x0u) goto loc_00056AD6;  // 00056A6E jnz 0x00056AD6
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x90232Au)));  // 00056A70 mov ax, word ptr [edx+0x90232A]
    SetLow16(c.ecx, uint32_t(R16(c.edx + 0x90232Cu)));  // 00056A77 mov cx, word ptr [edx+0x90232C]
    W16(c.esi * 8 + 0x902568u, uint16_t((c.eax & 0xFFFF)));  // 00056A7E mov word ptr [esi*8+0x902568], ax
    W16(c.esi * 8 + 0x90256Cu, uint16_t((c.ecx & 0xFFFF)));  // 00056A86 mov word ptr [esi*8+0x90256C], cx
    SetLow16(c.eax, uint32_t(R16(c.edi)));  // 00056A8E mov ax, word ptr [edi]
    if ((c.eax & 0xFFFF) == uint32_t(R16(c.edi + 0x2u))) goto loc_00056AD6;  // 00056A95 jz 0x00056AD6
    c.eax = 0u;  // 00056A97 xor eax, eax
    c.ecx = 0x11u;  // 00056A99 mov ecx, 0x11
    c.edi = c.ebx;  // 00056A9E mov edi, ebx
    x86_rep_stos(c, kernel::g_base, 4);  // 00056AA0 rep stosd
    SetLow16(c.ecx, uint32_t(R16(c.esi * 8 + 0x90256Au)));  // 00056AA2 mov cx, word ptr [esi*8+0x90256A]
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = (uint16_t)c.eax; c.edi += d; }  // 00056AAA stosw
    SetLow16(c.eax, uint32_t(R16(c.esi * 8 + 0x90256Eu)));  // 00056AAC mov ax, word ptr [esi*8+0x90256E]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x58u));  // 00056AB4 imul esi, esi, 0x58
    c.esi = R32(c.esi + 0x90244Cu);  // 00056AB7 mov esi, [esi+0x90244C]
    ua = c.esi;
    W16(c.edx + 0x90232Au, uint16_t((c.ecx & 0xFFFF)));  // 00056ABF mov word ptr [edx+0x90232A], cx
    W16(c.edx + 0x90232Cu, uint16_t((c.eax & 0xFFFF)));  // 00056AC6 mov word ptr [edx+0x90232C], ax
    if (ua == 0) goto loc_00056AD6;  // 00056ACD jz 0x00056AD6
    Push(c, c.ebx);  // 00056ACF push ebx
    Push(c, c.esi);  // 00056AD0 push esi
    CallAt(c, 0x007AC1BA, 0x00056AD6);  // 00056AD1 call 0x007AC1BA
loc_00056AD6:
    c.edi = Pop(c);  // 00056AD6 pop edi
    c.esi = Pop(c);  // 00056AD7 pop esi
    c.ebx = Pop(c);  // 00056AD8 pop ebx
    return Ret(c, 0xC);  // 00056AD9 ret 0x0C
}

// CL_DObjCreateSkeleton (0027F8E0)
// a model's client skeleton (+0x20) made when it has none: (bone count +0x2f) * 64 + 0x30 bytes of hunk (0x42c20,
// tagged for cl_cgame.cpp line 0x236) given to the object (0x240c00); eax the skeleton or the call's result
void CL_DObjCreateSkeleton(X86Context& c) {
    Push(c, c.esi);  // 0027F8E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0027F8E1 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x20u);  // 0027F8E5 mov eax, [esi+0x20]
    if (c.eax == 0) {  // 0027F8EA jnz 0x0027F915
        c.eax = uint32_t(R8(c.esi + 0x2Fu));  // 0027F8EC movzx eax, byte ptr [esi+0x2F]
        Push(c, 0x236u);  // 0027F8F0 push 0x236
        c.eax = c.eax << 6u;  // 0027F8F5 shl eax, 0x06
        Push(c, 0x835354u);  // 0027F8F8 push 0x835354
        c.eax = c.eax + 0x30u;  // 0027F8FD add eax, 0x30
        Push(c, 0x83534Cu);  // 0027F900 push 0x83534C
        Push(c, c.eax);  // 0027F905 push eax
        CallAt(c, 0x00042C20, 0x0027F90B);  // 0027F906 call 0x00042C20
        Push(c, c.eax);  // 0027F90B push eax
        Push(c, c.esi);  // 0027F90C push esi
        CallAt(c, 0x00240C00, 0x0027F912);  // 0027F90D call 0x00240C00
        c.esp = c.esp + 0x18u;  // 0027F912 add esp, 0x18
    }
    c.esi = Pop(c);  // 0027F915 pop esi
    return Ret(c);  // 0027F916 ret
}

// CL_DObjGetBoneMatrix (0027FA50)
// the bone matrix of the bone `name` (esi) of `obj` (edi): its index (0x23aea0), 0 when not found; the object's
// skeleton made when it has none (as CL_DObjCreateSkeleton, line 0x21c); the matrix at skeleton + 0x30 + (the
// object's bone base +0x60 + index) * 64, or index * 64 with no skeleton
void CL_DObjGetBoneMatrix(X86Context& c) {
    Push(c, c.esi);  // 0027FA50 push esi
    c.esi = c.eax;  // 0027FA51 mov esi, eax
    c.eax = c.edi;  // 0027FA53 mov eax, edi
    CallAt(c, 0x0023AEA0, 0x0027FA5A);  // 0027FA55 call 0x0023AEA0
    c.esi = c.eax;  // 0027FA5A mov esi, eax
    if (int32_t(c.esi) < 0) {  // 0027FA5E jnl 0x0027FA64
        c.eax = 0u;  // 0027FA60 xor eax, eax
        c.esi = Pop(c);  // 0027FA62 pop esi
        return Ret(c);  // 0027FA63 ret
    }
    c.eax = R32(c.edi + 0x20u);  // 0027FA64 mov eax, [edi+0x20]
    if (c.eax == 0) {  // 0027FA69 jnz 0x0027FA94
        c.eax = uint32_t(R8(c.edi + 0x2Fu));  // 0027FA6B movzx eax, byte ptr [edi+0x2F]
        Push(c, 0x21Cu);  // 0027FA6F push 0x21C
        c.eax = c.eax << 6u;  // 0027FA74 shl eax, 0x06
        Push(c, 0x835354u);  // 0027FA77 push 0x835354
        c.eax = c.eax + 0x30u;  // 0027FA7C add eax, 0x30
        Push(c, 0x83534Cu);  // 0027FA7F push 0x83534C
        Push(c, c.eax);  // 0027FA84 push eax
        CallAt(c, 0x00042C20, 0x0027FA8A);  // 0027FA85 call 0x00042C20
        Push(c, c.eax);  // 0027FA8A push eax
        Push(c, c.edi);  // 0027FA8B push edi
        CallAt(c, 0x00240C00, 0x0027FA91);  // 0027FA8C call 0x00240C00
        c.esp = c.esp + 0x18u;  // 0027FA91 add esp, 0x18
    }
    c.eax = R32(c.edi + 0x20u);  // 0027FA94 mov eax, [edi+0x20]
    if (c.eax == 0) {  // 0027FA99 jnz 0x0027FAA6
        c.eax = c.esi;  // 0027FA9B mov eax, esi
        c.ecx = 0u;  // 0027FA9D xor ecx, ecx
        c.eax = c.eax << 6u;  // 0027FA9F shl eax, 0x06
        c.eax = c.eax + c.ecx;  // 0027FAA2 add eax, ecx
        c.esi = Pop(c);  // 0027FAA4 pop esi
        return Ret(c);  // 0027FAA5 ret
    }
    c.ecx = uint32_t(R8(c.edi + 0x60u));  // 0027FAA6 movzx ecx, byte ptr [edi+0x60]
    c.ecx = c.ecx << 6u;  // 0027FAAA shl ecx, 0x06
    c.ecx = c.ecx + c.eax * 1 + 0x30u;  // 0027FAAD lea ecx, [ecx+eax*1+0x30]
    c.eax = c.esi;  // 0027FAB1 mov eax, esi
    c.eax = c.eax << 6u;  // 0027FAB3 shl eax, 0x06
    c.eax = c.eax + c.ecx;  // 0027FAB6 add eax, ecx
    c.esi = Pop(c);  // 0027FAB8 pop esi
    return Ret(c);  // 0027FAB9 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001D1B0) { decomp::exact::AnimScriptState_Clear(ctx); }
DECOMP_FUNC(0001ECC0) { decomp::exact::PadRumble_Construct(ctx); }
DECOMP_FUNC(00056A30) { decomp::exact::IN_SetRumbleMotor(ctx); }
DECOMP_FUNC(0027F8E0) { decomp::exact::CL_DObjCreateSkeleton(ctx); }
DECOMP_FUNC(0027FA50) { decomp::exact::CL_DObjGetBoneMatrix(ctx); }
