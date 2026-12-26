// anim/nal_codec: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// NAL_PackedEntropyFloat3_DecodeFrames (00080E20)
// NAL_Packed8EntropyFloat3_DecodeFrames: the readers' cursor aligned to 4, the static streams aligned (B + 4, its
// first float the block scale; stream A's unaligned start kept); per active channel NAL_Packed8EntropyFloat3_
// DecodeChannelFrames (`channel`: reader, dst, buffer, arg5, count, stride, A's start, block scale, A, B), the readers'
// cursor on by `reader_step` and dst by `dst_step`; stream A 12 per channel. The channel index in the readers' argument slot.
// The int16 ones align dst to `dst_align` first and keep the block scale in dst's argument slot; the IK spin one
// aligns the readers to 16, moves stream B on by `b_step` per active channel and A by `a_step`. The group
void NAL_PackedEntropyFloat3_DecodeFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00080E20 sub esp, 0x08
    Push(c, c.ebx);  // 00080E23 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00080E24 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 00080E28 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00080E29 mov ebp, [esp+0x14]
    c.ecx = R32(c.ebp + 0xCu);  // 00080E2D mov ecx, [ebp+0x0C]
    Push(c, c.esi);  // 00080E30 push esi
    c.esi = R32(c.ebp + 0x8u);  // 00080E31 mov esi, [ebp+0x08]
    Push(c, c.edi);  // 00080E34 push edi
    c.edi = R32(c.esp + 0x24u);  // 00080E35 mov edi, [esp+0x24]
    c.eax = R32(c.edi);  // 00080E39 mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 00080E3B add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00080E3E and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 00080E41 mov [edi], eax
    c.edx = R32(c.ebx);  // 00080E43 mov edx, [ebx]
    c.edx = c.edx + 1u;  // 00080E45 inc edx
    c.edx = c.edx & 0xFFFFFFFEu;  // 00080E46 and edx, 0xFFFFFFFE
    W32(c.ebx, c.edx);  // 00080E49 mov [ebx], edx
    c.eax = R32(c.ecx);  // 00080E4B mov eax, [ecx]
    c.eax = c.eax + 0x3u;  // 00080E4D add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00080E50 and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 00080E53 mov [ecx], eax
    c.edx = R32(c.esi);  // 00080E55 mov edx, [esi]
    W32(c.esp + 0x20u, c.eax);  // 00080E57 mov [esp+0x20], eax
    c.eax = c.eax + 0x4u;  // 00080E5B add eax, 0x04
    W32(c.ecx, c.eax);  // 00080E5E mov [ecx], eax
    c.eax = R32(c.esi);  // 00080E60 mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 00080E62 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00080E65 and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 00080E68 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00080E6A mov eax, [ebp+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00080E6D mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x28u);  // 00080E71 mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 00080E74 mov [esp+0x14], edx
    c.edx = 0u;  // 00080E78 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 00080E7C mov [esp+0x24], edx
    if (int32_t(ua) <= 0) goto loc_00080F0D;  // 00080E80 jle 0x00080F0D
loc_00080E86:
    c.ecx = R32(c.eax + 0x24u);  // 00080E86 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00080E89 add ecx, edx
    c.eax = c.ecx;  // 00080E8B mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00080E8D cdq
    c.edx = c.edx & 0x1Fu;  // 00080E8E and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00080E91 add eax, edx
    c.edx = R32(c.ebp);  // 00080E93 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00080E96 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00080E99 and ecx, 0x1F
    c.ebp = 0x1u;  // 00080E9C mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00080EA1 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00080EA3 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00080EA9 jz 0x00080EEB
        c.eax = R32(c.esp + 0x10u);  // 00080EAB mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 00080EAF mov ecx, [eax]
        c.edx = R32(c.esi);  // 00080EB1 mov edx, [esi]
        c.eax = R32(c.esp + 0x20u);  // 00080EB3 mov eax, [esp+0x20]
        Push(c, c.ecx);  // 00080EB7 push ecx
        c.ecx = R32(c.esp + 0x18u);  // 00080EB8 mov ecx, [esp+0x18]
        Push(c, c.edx);  // 00080EBC push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00080EBD mov edx, [esp+0x3C]
        Push(c, c.eax);  // 00080EC1 push eax
        c.eax = R32(c.esp + 0x3Cu);  // 00080EC2 mov eax, [esp+0x3C]
        Push(c, c.ecx);  // 00080EC6 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00080EC7 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 00080ECB push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00080ECC mov edx, [esp+0x3C]
        Push(c, c.eax);  // 00080ED0 push eax
        c.eax = R32(c.ebx);  // 00080ED1 mov eax, [ebx]
        Push(c, c.ecx);  // 00080ED3 push ecx
        c.ecx = R32(c.edi);  // 00080ED4 mov ecx, [edi]
        Push(c, c.edx);  // 00080ED6 push edx
        Push(c, c.eax);  // 00080ED7 push eax
        Push(c, c.ecx);  // 00080ED8 push ecx
        CallAt(c, 0x00080F20, 0x00080EDE);  // 00080ED9 call 0x00080F20
        W32(c.edi, R32(c.edi) + 0x40u);  // 00080EDE add dword ptr [edi], 0x40
        c.eax = R32(c.ebx);  // 00080EE1 mov eax, [ebx]
        c.esp = c.esp + 0x28u;  // 00080EE3 add esp, 0x28
        c.eax = c.eax + 0x8u;  // 00080EE6 add eax, 0x08
        W32(c.ebx, c.eax);  // 00080EE9 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 00080EEB mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 00080EED mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 00080EF1 mov edx, [esp+0x24]
    c.eax = c.eax + 0xCu;  // 00080EF5 add eax, 0x0C
    W32(c.esi, c.eax);  // 00080EF8 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00080EFA mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00080EFD mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00080F00 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 00080F03 mov [esp+0x24], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00080E86;  // 00080F07 jl 0x00080E86
loc_00080F0D:
    c.edi = Pop(c);  // 00080F0D pop edi
    c.esi = Pop(c);  // 00080F0E pop esi
    c.ebp = Pop(c);  // 00080F0F pop ebp
    c.ebx = Pop(c);  // 00080F10 pop ebx
    c.esp = c.esp + 0x8u;  // 00080F11 add esp, 0x08
    return Ret(c, 0x1C);  // 00080F14 ret 0x1C
}

// NAL_PackedEntropyFloat_DecodeChannelFrames (00080F20)
// NAL_Packed8/16EntropyFloat3/4_DecodeChannelFrames (cdecl: readers, out, buffer, -, count, stride, -, &block scale,
// ranges, -; `esp` the entry esp): per component k (`n` of them) count floats decoded to the buffer by the k-th
// entropy reader (NAL_EntropyReader_DecodeFloats, 4 apart, scale *block scale * ranges[0]), each then
// (v + ranges[1]) * ranges[2] clamped to the `wide` (int16) or int8 range and truncated to out + k (+ 2k), `stride`
// apart. The original keeps ranges[1], ranges[2] and the buffer cursor in its buffer, count and ranges argument
// slots; those writes are reproduced. eax as the game leaves it (the last decoder's)
void NAL_PackedEntropyFloat_DecodeChannelFrames(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00080F20 sub esp, 0x08
    c.eax = R32(c.esp + 0x28u);  // 00080F23 mov eax, [esp+0x28]
    Push(c, c.ebx);  // 00080F27 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00080F28 mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 00080F2C push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00080F2D mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00080F31 push esi
    c.esi = R32(c.esp + 0x38u);  // 00080F32 mov esi, [esp+0x38]
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00080F36 movss xmm0, dword ptr [esi+0x04]
    Push(c, c.edi);  // 00080F3B push edi
    c.edi = R32(c.esp + 0x2Cu);  // 00080F3C mov edi, [esp+0x2C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00080F40 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00080F46 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 00080F4B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00080F4C mov ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00080F50 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00080F56 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 00080F5A mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 00080F5E movss [esp], xmm0
    Push(c, c.edi);  // 00080F63 push edi
    Push(c, 0x4u);  // 00080F64 push 0x04
    Push(c, c.ebx);  // 00080F66 push ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 00080F67 mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x00080F70);  // 00080F6B call 0x0007CB10
    if (c.edi == 0) goto loc_00080FD6;  // 00080F72 jz 0x00080FD6
    c.eax = c.edi;  // 00080F74 mov eax, edi
    goto loc_00080F80;  // 00080F76 jmp 0x00080F80
loc_00080F80:
    c.ecx = R32(c.esp + 0x3Cu);  // 00080F80 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 00080F84 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00080F88 addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00080F8E mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x7C240Cu));  // 00080F94 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00080F9F jbe 0x00080FA9
        W16(c.ebp, uint16_t(0x8001u));  // 00080FA1 mov word ptr [ebp], 0x8001
        goto loc_00080FC2;  // 00080FA7 jmp 0x00080FC2
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 00080FB0 jbe 0x00080FBA
        W16(c.ebp, uint16_t(0x7FFFu));  // 00080FB2 mov word ptr [ebp], 0x7FFF
        goto loc_00080FC2;  // 00080FB8 jmp 0x00080FC2
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00080FBA cvttss2si edx, xmm0
    W16(c.ebp, uint16_t((c.edx & 0xFFFF)));  // 00080FBE mov word ptr [ebp], dx
loc_00080FC2:
    c.ecx = R32(c.esp + 0x3Cu);  // 00080FC2 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 00080FC6 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 00080FCA add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 00080FCD add ebp, edx
    c.eax = c.eax - 1u;  // 00080FCF dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 00080FD0 mov [esp+0x3C], ecx
    if (ua != 0) goto loc_00080F80;  // 00080FD4 jnz 0x00080F80
loc_00080FD6:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00080FD6 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 00080FDB mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 00080FDF mov ebp, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00080FE3 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00080FE9 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 00080FEE push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00080FEF mov ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00080FF3 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00080FF9 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 00080FFD mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 00081001 movss [esp], xmm0
    Push(c, c.edi);  // 00081006 push edi
    Push(c, 0x4u);  // 00081007 push 0x04
    Push(c, c.ebx);  // 00081009 push ebx
    c.ecx = c.ecx + 0x10u;  // 0008100A add ecx, 0x10
    c.ebp = c.ebp + 0x2u;  // 0008100D add ebp, 0x02
    W32(c.esp + 0x4Cu, c.ebx);  // 00081010 mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x00081019);  // 00081014 call 0x0007CB10
    if (c.edi == 0) goto loc_00081076;  // 0008101B jz 0x00081076
    c.eax = c.edi;  // 0008101D mov eax, edi
loc_00081020:
    c.ecx = R32(c.esp + 0x3Cu);  // 00081020 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 00081024 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00081028 addss xmm0, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0008102E mulss xmm0, [esp+0x2C]
    LoadSS(c, 1, R32(0x7C240Cu));  // 00081034 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0008103F jbe 0x00081049
        W16(c.ebp, uint16_t(0x8001u));  // 00081041 mov word ptr [ebp], 0x8001
        goto loc_00081062;  // 00081047 jmp 0x00081062
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 00081050 jbe 0x0008105A
        W16(c.ebp, uint16_t(0x7FFFu));  // 00081052 mov word ptr [ebp], 0x7FFF
        goto loc_00081062;  // 00081058 jmp 0x00081062
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0008105A cvttss2si edx, xmm0
    W16(c.ebp, uint16_t((c.edx & 0xFFFF)));  // 0008105E mov word ptr [ebp], dx
loc_00081062:
    c.ecx = R32(c.esp + 0x3Cu);  // 00081062 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 00081066 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 0008106A add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 0008106D add ebp, edx
    c.eax = c.eax - 1u;  // 0008106F dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 00081070 mov [esp+0x3C], ecx
    if (ua != 0) goto loc_00081020;  // 00081074 jnz 0x00081020
loc_00081076:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00081076 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 0008107B mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 0008107F mov ebp, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00081083 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00081089 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 0008108E push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0008108F mov ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00081093 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00081099 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0008109D mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 000810A1 movss [esp], xmm0
    Push(c, c.edi);  // 000810A6 push edi
    Push(c, 0x4u);  // 000810A7 push 0x04
    Push(c, c.ebx);  // 000810A9 push ebx
    c.ecx = c.ecx + 0x20u;  // 000810AA add ecx, 0x20
    c.ebp = c.ebp + 0x4u;  // 000810AD add ebp, 0x04
    W32(c.esp + 0x4Cu, c.ebx);  // 000810B0 mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x000810B9);  // 000810B4 call 0x0007CB10
    if (c.edi == 0) goto loc_00081116;  // 000810BB jz 0x00081116
    c.eax = c.edi;  // 000810BD mov eax, edi
loc_000810C0:
    c.ecx = R32(c.esp + 0x3Cu);  // 000810C0 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 000810C4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 000810C8 addss xmm0, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 000810CE mulss xmm0, [esp+0x2C]
    LoadSS(c, 1, R32(0x7C240Cu));  // 000810D4 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000810DF jbe 0x000810E9
        W16(c.ebp, uint16_t(0x8001u));  // 000810E1 mov word ptr [ebp], 0x8001
        goto loc_00081102;  // 000810E7 jmp 0x00081102
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 000810F0 jbe 0x000810FA
        W16(c.ebp, uint16_t(0x7FFFu));  // 000810F2 mov word ptr [ebp], 0x7FFF
        goto loc_00081102;  // 000810F8 jmp 0x00081102
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000810FA cvttss2si edx, xmm0
    W16(c.ebp, uint16_t((c.edx & 0xFFFF)));  // 000810FE mov word ptr [ebp], dx
loc_00081102:
    c.ecx = R32(c.esp + 0x3Cu);  // 00081102 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 00081106 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 0008110A add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 0008110D add ebp, edx
    c.eax = c.eax - 1u;  // 0008110F dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 00081110 mov [esp+0x3C], ecx
    if (ua != 0) goto loc_000810C0;  // 00081114 jnz 0x000810C0
loc_00081116:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00081116 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 0008111B mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 0008111F mov ebp, [esp+0x20]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00081123 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00081129 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 0008112E push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0008112F mov ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00081133 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00081139 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0008113D mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 00081141 movss [esp], xmm0
    Push(c, c.edi);  // 00081146 push edi
    Push(c, 0x4u);  // 00081147 push 0x04
    Push(c, c.ebx);  // 00081149 push ebx
    c.ecx = c.ecx + 0x30u;  // 0008114A add ecx, 0x30
    c.ebp = c.ebp + 0x6u;  // 0008114D add ebp, 0x06
    CallAt(c, 0x0007CB10, 0x00081155);  // 00081150 call 0x0007CB10
    if (c.edi == 0) goto loc_000811AA;  // 00081157 jz 0x000811AA
    // 00081159 lea esp, [esp] (filler)
loc_00081160:
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00081160 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx));  // 00081166 addss xmm0, [ebx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0008116A mulss xmm0, [esp+0x24]
    LoadSS(c, 1, R32(0x7C240Cu));  // 00081170 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0008117B jbe 0x00081185
        W16(c.ebp, uint16_t(0x8001u));  // 0008117D mov word ptr [ebp], 0x8001
        goto loc_0008119E;  // 00081183 jmp 0x0008119E
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 0008118C jbe 0x00081196
        W16(c.ebp, uint16_t(0x7FFFu));  // 0008118E mov word ptr [ebp], 0x7FFF
        goto loc_0008119E;  // 00081194 jmp 0x0008119E
    }
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00081196 cvttss2si ecx, xmm0
    W16(c.ebp, uint16_t((c.ecx & 0xFFFF)));  // 0008119A mov word ptr [ebp], cx
loc_0008119E:
    c.ecx = R32(c.esp + 0x30u);  // 0008119E mov ecx, [esp+0x30]
    c.ebx = c.ebx + 0x4u;  // 000811A2 add ebx, 0x04
    c.ebp = c.ebp + c.ecx;  // 000811A5 add ebp, ecx
    c.edi = c.edi - 1u;  // 000811A7 dec edi
    if (c.edi != 0) goto loc_00081160;  // 000811A8 jnz 0x00081160
loc_000811AA:
    c.edi = Pop(c);  // 000811AA pop edi
    c.esi = Pop(c);  // 000811AB pop esi
    c.ebp = Pop(c);  // 000811AC pop ebp
    c.ebx = Pop(c);  // 000811AD pop ebx
    c.esp = c.esp + 0x8u;  // 000811AE add esp, 0x08
    return Ret(c);  // 000811B1 ret
}

// NAL_PackedEntropyFloat_DecodeChannelBlock (00081290)
// NAL_Packed8EntropyFloat3/4_DecodeChannelBlock, NAL_Packed16EntropyFloat4_DecodeChannelBlock (cdecl: out, &stream,
// count, stride, -, &scale, ranges; `esp` the entry esp): per component a byte-length-prefixed entropy stream at the
// stream cursor, read by a reader on the game's frame (0x10 each, the last just below the entry esp) with
// NAL_EntropyReader_DecodeFloats (into the buffer at 0x906820, count values, scale times ranges[0]); each value
// (v + ranges[1]) * ranges[2] saturated to a byte or short (`width`) at out + component, stride apart. The game keeps
// the length in the &stream slot's low byte, the buffer cursor in the ranges slot (the out slot for the last
// component) and later components' bias and scale in the count and ranges slots. eax the cursor, or the last length
// for count 0
void NAL_PackedEntropyFloat_DecodeChannelBlock(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x48u;  // 00081290 sub esp, 0x48
    Push(c, c.ebx);  // 00081293 push ebx
    c.ebx = R32(c.esp + 0x50u);  // 00081294 mov ebx, [esp+0x50]
    Push(c, c.ebp);  // 00081298 push ebp
    c.ebp = R32(c.esp + 0x5Cu);  // 00081299 mov ebp, [esp+0x5C]
    Push(c, c.esi);  // 0008129D push esi
    c.esi = R32(c.esp + 0x5Cu);  // 0008129E mov esi, [esp+0x5C]
    c.eax = R32(c.esi);  // 000812A2 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000812A4 mov cl, byte ptr [eax]
    Push(c, c.edi);  // 000812A6 push edi
    c.edi = R32(c.esp + 0x74u);  // 000812A7 mov edi, [esp+0x74]
    c.edx = c.eax;  // 000812AB mov edx, eax
    c.edx = c.edx + 1u;  // 000812AD inc edx
    W32(c.esi, c.edx);  // 000812AE mov [esi], edx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 000812B0 movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000812B5 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 000812BB movss xmm0, dword ptr [edi+0x08]
    c.eax = c.edx;  // 000812C0 mov eax, edx
    c.edx = R32(c.esp + 0x70u);  // 000812C2 mov edx, [esp+0x70]
    Push(c, c.ecx);  // 000812C6 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000812C7 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edx));  // 000812CD movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000812D1 mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 000812D5 movss [esp], xmm0
    Push(c, c.ebp);  // 000812DA push ebp
    Push(c, 0x4u);  // 000812DB push 0x04
    W8(c.esp + 0x6Cu, uint8_t((c.ecx & 0xFF)));  // 000812DD mov byte ptr [esp+0x6C], cl
    Push(c, 0x906820u);  // 000812E1 push 0x906820
    c.ecx = c.esp + 0x28u;  // 000812E6 lea ecx, [esp+0x28]
    W32(c.esp + 0x28u, c.eax);  // 000812EA mov [esp+0x28], eax
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 000812EE mov byte ptr [esp+0x2C], 0x00
    W8(c.esp + 0x2Du, uint8_t(0xFFu));  // 000812F3 mov byte ptr [esp+0x2D], 0xFF
    W16(c.esp + 0x2Eu, uint16_t(0x0u));  // 000812F8 mov word ptr [esp+0x2E], 0x00
    W32(c.esp + 0x84u, 0x906820u);  // 000812FF mov dword ptr [esp+0x84], 0x906820
    CallAt(c, 0x0007CB10, 0x0008130F);  // 0008130A call 0x0007CB10
    if (c.ebp == 0) goto loc_00081373;  // 00081311 jz 0x00081373
    c.eax = c.ebp;  // 00081313 mov eax, ebp
    goto loc_00081320;  // 00081315 jmp 0x00081320
loc_00081320:
    c.ecx = R32(c.esp + 0x74u);  // 00081320 mov ecx, [esp+0x74]
    LoadSS(c, 0, R32(c.ecx));  // 00081324 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00081328 addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0008132E mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x7C240Cu));  // 00081334 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0008133F jbe 0x00081348
        W16(c.ebx, uint16_t(0x8001u));  // 00081341 mov word ptr [ebx], 0x8001
        goto loc_0008135F;  // 00081346 jmp 0x0008135F
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 0008134F jbe 0x00081358
        W16(c.ebx, uint16_t(0x7FFFu));  // 00081351 mov word ptr [ebx], 0x7FFF
        goto loc_0008135F;  // 00081356 jmp 0x0008135F
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00081358 cvttss2si edx, xmm0
    W16(c.ebx, uint16_t((c.edx & 0xFFFF)));  // 0008135C mov word ptr [ebx], dx
loc_0008135F:
    c.ecx = R32(c.esp + 0x74u);  // 0008135F mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x68u);  // 00081363 mov edx, [esp+0x68]
    c.ecx = c.ecx + 0x4u;  // 00081367 add ecx, 0x04
    c.ebx = c.ebx + c.edx;  // 0008136A add ebx, edx
    c.eax = c.eax - 1u;  // 0008136C dec eax
    ua = c.eax;
    W32(c.esp + 0x74u, c.ecx);  // 0008136D mov [esp+0x74], ecx
    if (ua != 0) goto loc_00081320;  // 00081371 jnz 0x00081320
loc_00081373:
    c.eax = uint32_t(R8(c.esp + 0x60u));  // 00081373 movzx eax, byte ptr [esp+0x60]
    c.ebx = R32(c.esi);  // 00081378 mov ebx, [esi]
    c.ebx = c.ebx + c.eax;  // 0008137A add ebx, eax
    W32(c.esi, c.ebx);  // 0008137C mov [esi], ebx
    c.eax = c.ebx;  // 0008137E mov eax, ebx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00081380 mov cl, byte ptr [eax]
    c.edx = c.ebx;  // 00081382 mov edx, ebx
    c.ebx = R32(c.esp + 0x5Cu);  // 00081384 mov ebx, [esp+0x5C]
    c.edx = c.edx + 1u;  // 00081388 inc edx
    W32(c.esi, c.edx);  // 00081389 mov [esi], edx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0008138B movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00081390 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00081396 movss xmm0, dword ptr [edi+0x08]
    c.eax = c.edx;  // 0008139B mov eax, edx
    c.edx = R32(c.esp + 0x70u);  // 0008139D mov edx, [esp+0x70]
    Push(c, c.ecx);  // 000813A1 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000813A2 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edx));  // 000813A8 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000813AC mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 000813B0 movss [esp], xmm0
    Push(c, c.ebp);  // 000813B5 push ebp
    Push(c, 0x4u);  // 000813B6 push 0x04
    W8(c.esp + 0x6Cu, uint8_t((c.ecx & 0xFF)));  // 000813B8 mov byte ptr [esp+0x6C], cl
    Push(c, 0x906820u);  // 000813BC push 0x906820
    c.ecx = c.esp + 0x38u;  // 000813C1 lea ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.eax);  // 000813C5 mov [esp+0x38], eax
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 000813C9 mov byte ptr [esp+0x3C], 0x00
    W8(c.esp + 0x3Du, uint8_t(0xFFu));  // 000813CE mov byte ptr [esp+0x3D], 0xFF
    W16(c.esp + 0x3Eu, uint16_t(0x0u));  // 000813D3 mov word ptr [esp+0x3E], 0x00
    c.ebx = c.ebx + 0x2u;  // 000813DA add ebx, 0x02
    W32(c.esp + 0x84u, 0x906820u);  // 000813DD mov dword ptr [esp+0x84], 0x906820
    CallAt(c, 0x0007CB10, 0x000813ED);  // 000813E8 call 0x0007CB10
    if (c.ebp == 0) goto loc_00081453;  // 000813EF jz 0x00081453
    c.eax = c.ebp;  // 000813F1 mov eax, ebp
    goto loc_00081400;  // 000813F3 jmp 0x00081400
loc_00081400:
    c.ecx = R32(c.esp + 0x74u);  // 00081400 mov ecx, [esp+0x74]
    LoadSS(c, 0, R32(c.ecx));  // 00081404 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 00081408 addss xmm0, [esp+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0008140E mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x7C240Cu));  // 00081414 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0008141F jbe 0x00081428
        W16(c.ebx, uint16_t(0x8001u));  // 00081421 mov word ptr [ebx], 0x8001
        goto loc_0008143F;  // 00081426 jmp 0x0008143F
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 0008142F jbe 0x00081438
        W16(c.ebx, uint16_t(0x7FFFu));  // 00081431 mov word ptr [ebx], 0x7FFF
        goto loc_0008143F;  // 00081436 jmp 0x0008143F
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00081438 cvttss2si edx, xmm0
    W16(c.ebx, uint16_t((c.edx & 0xFFFF)));  // 0008143C mov word ptr [ebx], dx
loc_0008143F:
    c.ecx = R32(c.esp + 0x74u);  // 0008143F mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x68u);  // 00081443 mov edx, [esp+0x68]
    c.ecx = c.ecx + 0x4u;  // 00081447 add ecx, 0x04
    c.ebx = c.ebx + c.edx;  // 0008144A add ebx, edx
    c.eax = c.eax - 1u;  // 0008144C dec eax
    ua = c.eax;
    W32(c.esp + 0x74u, c.ecx);  // 0008144D mov [esp+0x74], ecx
    if (ua != 0) goto loc_00081400;  // 00081451 jnz 0x00081400
loc_00081453:
    c.eax = uint32_t(R8(c.esp + 0x60u));  // 00081453 movzx eax, byte ptr [esp+0x60]
    c.ebx = R32(c.esi);  // 00081458 mov ebx, [esi]
    c.ebx = c.ebx + c.eax;  // 0008145A add ebx, eax
    W32(c.esi, c.ebx);  // 0008145C mov [esi], ebx
    c.eax = c.ebx;  // 0008145E mov eax, ebx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00081460 mov cl, byte ptr [eax]
    c.edx = c.ebx;  // 00081462 mov edx, ebx
    c.ebx = R32(c.esp + 0x5Cu);  // 00081464 mov ebx, [esp+0x5C]
    c.edx = c.edx + 1u;  // 00081468 inc edx
    W32(c.esi, c.edx);  // 00081469 mov [esi], edx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0008146B movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00081470 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00081476 movss xmm0, dword ptr [edi+0x08]
    c.eax = c.edx;  // 0008147B mov eax, edx
    c.edx = R32(c.esp + 0x70u);  // 0008147D mov edx, [esp+0x70]
    Push(c, c.ecx);  // 00081481 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00081482 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edx));  // 00081488 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0008148C mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 00081490 movss [esp], xmm0
    Push(c, c.ebp);  // 00081495 push ebp
    Push(c, 0x4u);  // 00081496 push 0x04
    W8(c.esp + 0x6Cu, uint8_t((c.ecx & 0xFF)));  // 00081498 mov byte ptr [esp+0x6C], cl
    Push(c, 0x906820u);  // 0008149C push 0x906820
    c.ecx = c.esp + 0x48u;  // 000814A1 lea ecx, [esp+0x48]
    W32(c.esp + 0x48u, c.eax);  // 000814A5 mov [esp+0x48], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 000814A9 mov byte ptr [esp+0x4C], 0x00
    W8(c.esp + 0x4Du, uint8_t(0xFFu));  // 000814AE mov byte ptr [esp+0x4D], 0xFF
    W16(c.esp + 0x4Eu, uint16_t(0x0u));  // 000814B3 mov word ptr [esp+0x4E], 0x00
    c.ebx = c.ebx + 0x4u;  // 000814BA add ebx, 0x04
    W32(c.esp + 0x84u, 0x906820u);  // 000814BD mov dword ptr [esp+0x84], 0x906820
    CallAt(c, 0x0007CB10, 0x000814CD);  // 000814C8 call 0x0007CB10
    if (c.ebp == 0) goto loc_00081533;  // 000814CF jz 0x00081533
    c.eax = c.ebp;  // 000814D1 mov eax, ebp
    goto loc_000814E0;  // 000814D3 jmp 0x000814E0
loc_000814E0:
    c.ecx = R32(c.esp + 0x74u);  // 000814E0 mov ecx, [esp+0x74]
    LoadSS(c, 0, R32(c.ecx));  // 000814E4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 000814E8 addss xmm0, [esp+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 000814EE mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x7C240Cu));  // 000814F4 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000814FF jbe 0x00081508
        W16(c.ebx, uint16_t(0x8001u));  // 00081501 mov word ptr [ebx], 0x8001
        goto loc_0008151F;  // 00081506 jmp 0x0008151F
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 0008150F jbe 0x00081518
        W16(c.ebx, uint16_t(0x7FFFu));  // 00081511 mov word ptr [ebx], 0x7FFF
        goto loc_0008151F;  // 00081516 jmp 0x0008151F
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00081518 cvttss2si edx, xmm0
    W16(c.ebx, uint16_t((c.edx & 0xFFFF)));  // 0008151C mov word ptr [ebx], dx
loc_0008151F:
    c.ecx = R32(c.esp + 0x74u);  // 0008151F mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x68u);  // 00081523 mov edx, [esp+0x68]
    c.ecx = c.ecx + 0x4u;  // 00081527 add ecx, 0x04
    c.ebx = c.ebx + c.edx;  // 0008152A add ebx, edx
    c.eax = c.eax - 1u;  // 0008152C dec eax
    ua = c.eax;
    W32(c.esp + 0x74u, c.ecx);  // 0008152D mov [esp+0x74], ecx
    if (ua != 0) goto loc_000814E0;  // 00081531 jnz 0x000814E0
loc_00081533:
    c.eax = uint32_t(R8(c.esp + 0x60u));  // 00081533 movzx eax, byte ptr [esp+0x60]
    c.edx = R32(c.esi);  // 00081538 mov edx, [esi]
    c.ebx = R32(c.esp + 0x5Cu);  // 0008153A mov ebx, [esp+0x5C]
    c.edx = c.edx + c.eax;  // 0008153E add edx, eax
    W32(c.esi, c.edx);  // 00081540 mov [esi], edx
    c.eax = c.edx;  // 00081542 mov eax, edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00081544 mov cl, byte ptr [eax]
    W8(c.esp + 0x60u, uint8_t((c.ecx & 0xFF)));  // 00081546 mov byte ptr [esp+0x60], cl
    c.ecx = c.edx;  // 0008154A mov ecx, edx
    c.edx = R32(c.esp + 0x70u);  // 0008154C mov edx, [esp+0x70]
    c.ecx = c.ecx + 1u;  // 00081550 inc ecx
    W32(c.esi, c.ecx);  // 00081551 mov [esi], ecx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00081553 movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00081558 movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0008155E movss xmm0, dword ptr [edi+0x08]
    Push(c, c.ecx);  // 00081563 push ecx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00081564 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(c.edx));  // 0008156A movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0008156E mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 00081572 movss [esp], xmm0
    Push(c, c.ebp);  // 00081577 push ebp
    c.edi = 0x4u;  // 00081578 mov edi, 0x04
    c.eax = c.ecx;  // 0008157D mov eax, ecx
    Push(c, c.edi);  // 0008157F push edi
    Push(c, 0x906820u);  // 00081580 push 0x906820
    c.ecx = c.esp + 0x58u;  // 00081585 lea ecx, [esp+0x58]
    W32(c.esp + 0x58u, c.eax);  // 00081589 mov [esp+0x58], eax
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 0008158D mov byte ptr [esp+0x5C], 0x00
    W8(c.esp + 0x5Du, uint8_t(0xFFu));  // 00081592 mov byte ptr [esp+0x5D], 0xFF
    W16(c.esp + 0x5Eu, uint16_t(0x0u));  // 00081597 mov word ptr [esp+0x5E], 0x00
    c.ebx = c.ebx + 0x6u;  // 0008159E add ebx, 0x06
    W32(c.esp + 0x6Cu, 0x906820u);  // 000815A1 mov dword ptr [esp+0x6C], 0x906820
    CallAt(c, 0x0007CB10, 0x000815AE);  // 000815A9 call 0x0007CB10
    if (c.ebp == 0) goto loc_00081617;  // 000815B0 jz 0x00081617
loc_000815B2:
    c.eax = R32(c.esp + 0x5Cu);  // 000815B2 mov eax, [esp+0x5C]
    LoadSS(c, 0, R32(c.eax));  // 000815B6 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x74u));  // 000815BA addss xmm0, [esp+0x74]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 000815C0 mulss xmm0, [esp+0x64]
    LoadSS(c, 1, R32(0x7C240Cu));  // 000815C6 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000815D1 jbe 0x000815DA
        W16(c.ebx, uint16_t(0x8001u));  // 000815D3 mov word ptr [ebx], 0x8001
        goto loc_000815F1;  // 000815D8 jmp 0x000815F1
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 000815E1 jbe 0x000815EA
        W16(c.ebx, uint16_t(0x7FFFu));  // 000815E3 mov word ptr [ebx], 0x7FFF
        goto loc_000815F1;  // 000815E8 jmp 0x000815F1
    }
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000815EA cvttss2si ecx, xmm0
    W16(c.ebx, uint16_t((c.ecx & 0xFFFF)));  // 000815EE mov word ptr [ebx], cx
loc_000815F1:
    c.edx = R32(c.esp + 0x5Cu);  // 000815F1 mov edx, [esp+0x5C]
    c.ecx = R32(c.esp + 0x68u);  // 000815F5 mov ecx, [esp+0x68]
    c.edx = c.edx + c.edi;  // 000815F9 add edx, edi
    c.ebx = c.ebx + c.ecx;  // 000815FB add ebx, ecx
    c.ebp = c.ebp - 1u;  // 000815FD dec ebp
    ua = c.ebp;
    W32(c.esp + 0x5Cu, c.edx);  // 000815FE mov [esp+0x5C], edx
    if (ua != 0) goto loc_000815B2;  // 00081602 jnz 0x000815B2
    c.edx = uint32_t(R8(c.esp + 0x60u));  // 00081604 movzx edx, byte ptr [esp+0x60]
    c.eax = R32(c.esi);  // 00081609 mov eax, [esi]
    c.edi = Pop(c);  // 0008160B pop edi
    c.eax = c.eax + c.edx;  // 0008160C add eax, edx
    W32(c.esi, c.eax);  // 0008160E mov [esi], eax
    c.esi = Pop(c);  // 00081610 pop esi
    c.ebp = Pop(c);  // 00081611 pop ebp
    c.ebx = Pop(c);  // 00081612 pop ebx
    c.esp = c.esp + 0x48u;  // 00081613 add esp, 0x48
    return Ret(c);  // 00081616 ret
loc_00081617:
    c.eax = uint32_t(R8(c.esp + 0x60u));  // 00081617 movzx eax, byte ptr [esp+0x60]
    c.ecx = R32(c.esi);  // 0008161C mov ecx, [esi]
    c.edi = Pop(c);  // 0008161E pop edi
    c.ecx = c.ecx + c.eax;  // 0008161F add ecx, eax
    W32(c.esi, c.ecx);  // 00081621 mov [esi], ecx
    c.esi = Pop(c);  // 00081623 pop esi
    c.ebp = Pop(c);  // 00081624 pop ebp
    c.ebx = Pop(c);  // 00081625 pop ebx
    c.esp = c.esp + 0x48u;  // 00081626 add esp, 0x48
    return Ret(c);  // 00081629 ret
}

// NAL_EntropyStreams4_SkipBlock (00081630)
// NAL_Packed8EntropyFloat4_SkipBlock / NAL_Packed16EntropyFloat4_SkipBlock / NAL_EntropyPosOri_SkipBlock: the
// cursor aligned (align 1: not at all), the static streams aligned (B + 4); per active channel four prefixed streams
// skipped at the stream cursor and the cursor on by `step`; stream A `a_step` per channel. The group
void NAL_EntropyStreams4_SkipBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00081630 sub esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 00081633 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 00081637 mov ecx, [eax]
    Push(c, c.ebx);  // 00081639 push ebx
    c.ecx = c.ecx + 1u;  // 0008163A inc ecx
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 0008163B and ecx, 0xFFFFFFFE
    Push(c, c.ebp);  // 0008163E push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008163F mov ebp, [esp+0x14]
    c.ebx = R32(c.ebp + 0xCu);  // 00081643 mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 00081646 push esi
    c.esi = R32(c.ebp + 0x8u);  // 00081647 mov esi, [ebp+0x08]
    W32(c.eax, c.ecx);  // 0008164A mov [eax], ecx
    Push(c, c.edi);  // 0008164C push edi
    c.edi = R32(c.ebx);  // 0008164D mov edi, [ebx]
    c.edi = c.edi + 0x3u;  // 0008164F add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00081652 and edi, 0xFFFFFFFC
    W32(c.ebx, c.edi);  // 00081655 mov [ebx], edi
    c.edx = R32(c.esi);  // 00081657 mov edx, [esi]
    c.eax = c.edi + 0x4u;  // 00081659 lea eax, [edi+0x04]
    W32(c.ebx, c.eax);  // 0008165C mov [ebx], eax
    c.ecx = R32(c.esi);  // 0008165E mov ecx, [esi]
    c.ecx = c.ecx + 0x3u;  // 00081660 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00081663 and ecx, 0xFFFFFFFC
    W32(c.esi, c.ecx);  // 00081666 mov [esi], ecx
    c.eax = R32(c.ebp + 0x4u);  // 00081668 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008166B mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 0008166E mov [esp+0x14], edx
    c.edx = 0u;  // 00081672 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00081676 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_000816EC;  // 0008167A jle 0x000816EC
    // 0008167C lea esp, [esp] (filler)
loc_00081680:
    c.ecx = R32(c.eax + 0x24u);  // 00081680 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00081683 add ecx, edx
    c.eax = c.ecx;  // 00081685 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081687 cdq
    c.edx = c.edx & 0x1Fu;  // 00081688 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008168B add eax, edx
    c.edx = R32(c.ebp);  // 0008168D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00081690 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081693 and ecx, 0x1F
    c.ebp = 0x1u;  // 00081696 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008169B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008169D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000816A3 jz 0x000816CE
        c.eax = R32(c.ebx);  // 000816A5 mov eax, [ebx]
        c.ecx = R32(c.esi);  // 000816A7 mov ecx, [esi]
        c.edx = R32(c.esp + 0x14u);  // 000816A9 mov edx, [esp+0x14]
        Push(c, c.eax);  // 000816AD push eax
        c.eax = R32(c.esp + 0x2Cu);  // 000816AE mov eax, [esp+0x2C]
        Push(c, c.ecx);  // 000816B2 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 000816B3 mov ecx, [esp+0x2C]
        Push(c, c.edi);  // 000816B7 push edi
        Push(c, c.edx);  // 000816B8 push edx
        Push(c, c.eax);  // 000816B9 push eax
        Push(c, c.ecx);  // 000816BA push ecx
        CallAt(c, 0x000809D0, 0x000816C0);  // 000816BB call 0x000809D0
        c.eax = R32(c.esp + 0x38u);  // 000816C0 mov eax, [esp+0x38]
        c.ecx = R32(c.eax);  // 000816C4 mov ecx, [eax]
        c.esp = c.esp + 0x18u;  // 000816C6 add esp, 0x18
        c.ecx = c.ecx + 0x8u;  // 000816C9 add ecx, 0x08
        W32(c.eax, c.ecx);  // 000816CC mov [eax], ecx
    }
    c.eax = R32(c.esi);  // 000816CE mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 000816D0 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 000816D4 mov edx, [esp+0x10]
    c.eax = c.eax + 0xCu;  // 000816D8 add eax, 0x0C
    W32(c.esi, c.eax);  // 000816DB mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 000816DD mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000816E0 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 000816E3 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 000816E6 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00081680;  // 000816EA jl 0x00081680
loc_000816EC:
    c.edi = Pop(c);  // 000816EC pop edi
    c.esi = Pop(c);  // 000816ED pop esi
    c.ebp = Pop(c);  // 000816EE pop ebp
    c.ebx = Pop(c);  // 000816EF pop ebx
    c.esp = c.esp + 0x8u;  // 000816F0 add esp, 0x08
    return Ret(c, 0x10);  // 000816F3 ret 0x10
}

// NAL_PackedEntropyFloat_Evaluate (00081700)
// NAL_Packed8/16EntropyFloat3/4_Evaluate (stdcall: context, pose, &cursor, defaults, offsets; `esp` the entry esp):
// the cursor aligned to `align` (1: not at all), the static streams aligned (B + 4, its first float the block
// scale; stream A's start kept); for each channel with an offset (>= 0) the cached value at the cursor (active:
// `decoder` (pose + offset, cursor, A's start, block scale, A, B), the cursor on by `step`) or the `size`-byte
// default at that offset copied to the pose at it; an active channel without one only moves the cursor; stream A 12
// per channel. The channel index (+ 1 after each) in the context's argument slot. The group
void NAL_PackedEntropyFloat_Evaluate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00081700 sub esp, 0x10
    Push(c, c.ebx);  // 00081703 push ebx
    Push(c, c.ebp);  // 00081704 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 00081705 mov ebp, [esp+0x24]
    c.eax = R32(c.ebp);  // 00081709 mov eax, [ebp]
    c.eax = c.eax + 1u;  // 0008170C inc eax
    c.eax = c.eax & 0xFFFFFFFEu;  // 0008170D and eax, 0xFFFFFFFE
    Push(c, c.esi);  // 00081710 push esi
    c.esi = R32(c.esp + 0x20u);  // 00081711 mov esi, [esp+0x20]
    c.ecx = R32(c.esi + 0xCu);  // 00081715 mov ecx, [esi+0x0C]
    c.ebx = R32(c.esi + 0x8u);  // 00081718 mov ebx, [esi+0x08]
    W32(c.ebp, c.eax);  // 0008171B mov [ebp], eax
    c.eax = R32(c.ecx);  // 0008171E mov eax, [ecx]
    c.eax = c.eax + 0x3u;  // 00081720 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00081723 and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 00081726 mov [ecx], eax
    c.edx = R32(c.ebx);  // 00081728 mov edx, [ebx]
    W32(c.esp + 0x10u, c.eax);  // 0008172A mov [esp+0x10], eax
    c.eax = c.eax + 0x4u;  // 0008172E add eax, 0x04
    W32(c.ecx, c.eax);  // 00081731 mov [ecx], eax
    c.eax = R32(c.ebx);  // 00081733 mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 00081735 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00081738 and eax, 0xFFFFFFFC
    W32(c.ebx, c.eax);  // 0008173B mov [ebx], eax
    c.eax = R32(c.esi + 0x4u);  // 0008173D mov eax, [esi+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 00081740 mov [esp+0x0C], ecx
    c.ecx = R32(c.eax + 0x28u);  // 00081744 mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 00081747 mov [esp+0x14], edx
    c.edx = 0u;  // 0008174B xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0008174F mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_00081829;  // 00081753 jle 0x00081829
    Push(c, c.edi);  // 00081759 push edi
loc_0008175A:
    c.ecx = R32(c.eax + 0x24u);  // 0008175A mov ecx, [eax+0x24]
    c.edi = R32(c.esp + 0x34u);  // 0008175D mov edi, [esp+0x34]
    c.ecx = c.ecx + c.edx;  // 00081761 add ecx, edx
    if (int32_t(R32(c.edi + c.ecx * 4)) >= int32_t(0x0u)) {  // 00081767 jl 0x000817E7
        c.eax = R32(c.esi + 0x4u);  // 00081769 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 0008176C mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.edx;  // 0008176F add ecx, edx
        c.eax = R32(c.edi + c.ecx * 4);  // 00081771 mov eax, [edi+ecx*4]
        c.edx = R32(c.esp + 0x30u);  // 00081774 mov edx, [esp+0x30]
        c.edx = c.edx + c.eax;  // 00081778 add edx, eax
        W32(c.esp + 0x1Cu, c.edx);  // 0008177A mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0x28u);  // 0008177E mov edx, [esp+0x28]
        c.edi = c.eax + c.edx * 1;  // 00081782 lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 00081785 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081787 cdq
        c.edx = c.edx & 0x1Fu;  // 00081788 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0008178B add eax, edx
        c.edx = R32(c.esi);  // 0008178D mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 0008178F mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 00081792 and ecx, 0x1F
        c.ebp = 0x1u;  // 00081795 mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0008179A shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008179C sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebp;
        c.ebp = R32(c.esp + 0x2Cu);  // 000817A2 mov ebp, [esp+0x2C]
        if ((ua & ub) != 0) {  // 000817A6 jz 0x000817CB
            c.eax = R32(c.esp + 0x10u);  // 000817A8 mov eax, [esp+0x10]
            c.ecx = R32(c.eax);  // 000817AC mov ecx, [eax]
            c.edx = R32(c.ebx);  // 000817AE mov edx, [ebx]
            c.eax = R32(c.esp + 0x14u);  // 000817B0 mov eax, [esp+0x14]
            Push(c, c.ecx);  // 000817B4 push ecx
            c.ecx = R32(c.esp + 0x1Cu);  // 000817B5 mov ecx, [esp+0x1C]
            Push(c, c.edx);  // 000817B9 push edx
            c.edx = R32(c.ebp);  // 000817BA mov edx, [ebp]
            Push(c, c.eax);  // 000817BD push eax
            Push(c, c.ecx);  // 000817BE push ecx
            Push(c, c.edx);  // 000817BF push edx
            Push(c, c.edi);  // 000817C0 push edi
            CallAt(c, 0x00081840, 0x000817C6);  // 000817C1 call 0x00081840
            c.esp = c.esp + 0x18u;  // 000817C6 add esp, 0x18
            goto loc_00081806;  // 000817C9 jmp 0x00081806
        }
        c.eax = R32(c.esp + 0x1Cu);  // 000817CB mov eax, [esp+0x1C]
        c.ecx = R32(c.eax);  // 000817CF mov ecx, [eax]
        W32(c.edi, c.ecx);  // 000817D1 mov [edi], ecx
        c.edx = R32(c.eax + 0x4u);  // 000817D3 mov edx, [eax+0x04]
        W32(c.edi + 0x4u, c.edx);  // 000817D6 mov [edi+0x04], edx
        c.ecx = R32(c.eax + 0x8u);  // 000817D9 mov ecx, [eax+0x08]
        W32(c.edi + 0x8u, c.ecx);  // 000817DC mov [edi+0x08], ecx
        c.edx = R32(c.eax + 0xCu);  // 000817DF mov edx, [eax+0x0C]
        W32(c.edi + 0xCu, c.edx);  // 000817E2 mov [edi+0x0C], edx
        goto loc_0008180A;  // 000817E5 jmp 0x0008180A
    }
    c.eax = c.ecx;  // 000817E7 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000817E9 cdq
    c.edx = c.edx & 0x1Fu;  // 000817EA and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000817ED add eax, edx
    c.edx = R32(c.esi);  // 000817EF mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 000817F1 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000817F4 and ecx, 0x1F
    c.edi = 0x1u;  // 000817F7 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 000817FC shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000817FE sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_0008180A;  // 00081804 jz 0x0008180A
loc_00081806:
    W32(c.ebp, R32(c.ebp) + 0x8u);  // 00081806 add dword ptr [ebp], 0x08
loc_0008180A:
    c.eax = R32(c.ebx);  // 0008180A mov eax, [ebx]
    c.edx = R32(c.esp + 0x24u);  // 0008180C mov edx, [esp+0x24]
    c.eax = c.eax + 0xCu;  // 00081810 add eax, 0x0C
    W32(c.ebx, c.eax);  // 00081813 mov [ebx], eax
    c.eax = R32(c.esi + 0x4u);  // 00081815 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081818 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0008181B inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 0008181E mov [esp+0x24], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0008175A;  // 00081822 jl 0x0008175A
    c.edi = Pop(c);  // 00081828 pop edi
loc_00081829:
    c.esi = Pop(c);  // 00081829 pop esi
    c.ebp = Pop(c);  // 0008182A pop ebp
    c.ebx = Pop(c);  // 0008182B pop ebx
    c.esp = c.esp + 0x10u;  // 0008182C add esp, 0x10
    return Ret(c, 0x14);  // 0008182F ret 0x14
}

// NAL_Packed16_DequantizeFloat4 (00081840)
// NAL_Packed16_DequantizeFloat4 / NAL_Packed8_DequantizeFloat4 (int16 here): four shorts times the scale plus the
// bias (the parameters' +8 and +4) into out; xmm0-xmm7 as the game leaves them
void NAL_Packed16_DequantizeFloat4(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00081840 sub esp, 0x10
    c.ecx = R32(c.esp + 0x18u);  // 00081843 mov ecx, [esp+0x18]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx)))));  // 00081847 movsx edx, word ptr [ecx]
    c.eax = R32(c.esp + 0x24u);  // 0008184A mov eax, [esp+0x24]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0008184E movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 5, R32(c.eax + 0x4u));  // 00081853 movss xmm5, dword ptr [eax+0x04]
    c.xmm[7].f[0] = float(int32_t(c.edx));  // 00081858 cvtsi2ss xmm7, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x2u)))));  // 0008185C movsx edx, word ptr [ecx+0x02]
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 00081860 cvtsi2ss xmm2, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x4u)))));  // 00081864 movsx edx, word ptr [ecx+0x04]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 00081868 movsx ecx, word ptr [ecx+0x06]
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 0008186C cvtsi2ss xmm3, edx
    c.edx = R32(c.esp + 0x14u);  // 00081870 mov edx, [esp+0x14]
    c.xmm[0] = c.xmm[1];  // 00081874 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 00081877 mulss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0008187B addss xmm0, xmm5
    W32(c.esp, c.xmm[0].u[0]);  // 0008187F movss [esp], xmm0
    c.eax = R32(c.esp);  // 00081884 mov eax, [esp]
    c.xmm[6] = c.xmm[5];  // 00081887 movaps xmm6, xmm5
    c.xmm[4].f[0] = float(int32_t(c.ecx));  // 0008188A cvtsi2ss xmm4, ecx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008188E mulss xmm2, xmm1
    W32(c.edx, c.eax);  // 00081892 mov [edx], eax
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 00081894 addss xmm2, xmm6
    c.xmm[0] = c.xmm[5];  // 00081898 movaps xmm0, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0008189B mulss xmm3, xmm1
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 0008189F movss [esp+0x04], xmm2
    c.ecx = R32(c.esp + 0x4u);  // 000818A5 mov ecx, [esp+0x04]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000818A9 addss xmm3, xmm0
    W32(c.edx + 0x4u, c.ecx);  // 000818AD mov [edx+0x04], ecx
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000818B0 mulss xmm4, xmm1
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 000818B4 movss [esp+0x08], xmm3
    c.eax = R32(c.esp + 0x8u);  // 000818BA mov eax, [esp+0x08]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000818BE addss xmm4, xmm0
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 000818C2 movss [esp+0x0C], xmm4
    c.ecx = R32(c.esp + 0xCu);  // 000818C8 mov ecx, [esp+0x0C]
    W32(c.edx + 0x8u, c.eax);  // 000818CC mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 000818CF mov [edx+0x0C], ecx
    c.esp = c.esp + 0x10u;  // 000818D2 add esp, 0x10
    return Ret(c);  // 000818D5 ret
}

// NAL_Raw_Evaluate (00081B90)
// NAL_Float3_Evaluate / NAL_Quat_Evaluate / NAL_PositionOrientation_Evaluate: the cursor aligned to `align`; for each channel with an
// offset (>= 0, from the group's first channel) the cached `size` bytes (active: at the cursor, which moves on) or
// the defaults' at that offset copied to the pose at it (defaults + offset left in the context's argument slot, when
// given); an
// active channel without one only moves the cursor. With `a_step`, the static streams aligned first (B + 4; stream
// A's slot left in `a_slot`, when given) and stream A on by a_step per channel; with `b_step` too, B then aligned
// to 16 and on by b_step per active channel. The channel index (+ 1 after each) at `counter`, when given. The group
void NAL_Raw_Evaluate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00081B90 push ecx
    Push(c, c.ebx);  // 00081B91 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00081B92 mov ebx, [esp+0x14]
    c.eax = R32(c.ebx);  // 00081B96 mov eax, [ebx]
    c.eax = c.eax + 0xFu;  // 00081B98 add eax, 0x0F
    Push(c, c.esi);  // 00081B9B push esi
    c.eax = c.eax & 0xFFFFFFF0u;  // 00081B9C and eax, 0xFFFFFFF0
    Push(c, c.edi);  // 00081B9F push edi
    c.edi = R32(c.esp + 0x14u);  // 00081BA0 mov edi, [esp+0x14]
    W32(c.ebx, c.eax);  // 00081BA4 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 00081BA6 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081BA9 mov ecx, [eax+0x28]
    c.esi = 0u;  // 00081BAC xor esi, esi
    ua = c.ecx;
    W32(c.esp + 0xCu, c.esi);  // 00081BB0 mov [esp+0x0C], esi
    if (int32_t(ua) <= 0) goto loc_00081C75;  // 00081BB4 jle 0x00081C75
    Push(c, c.ebp);  // 00081BBA push ebp
loc_00081BBB:
    c.ecx = R32(c.eax + 0x24u);  // 00081BBB mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00081BBE mov edx, [esp+0x28]
    c.ecx = c.ecx + c.esi;  // 00081BC2 add ecx, esi
    ua = R32(c.edx + c.ecx * 4); ub = 0x0u;
    c.ebp = 0x1u;  // 00081BC8 mov ebp, 0x01
    if (int32_t(ua) >= int32_t(ub)) {  // 00081BCD jl 0x00081C44
        c.eax = R32(c.edi + 0x4u);  // 00081BCF mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 00081BD2 mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.esi;  // 00081BD5 add ecx, esi
        c.eax = R32(c.edx + c.ecx * 4);  // 00081BD7 mov eax, [edx+ecx*4]
        c.edx = R32(c.esp + 0x24u);  // 00081BDA mov edx, [esp+0x24]
        c.ebx = c.eax + c.edx * 1;  // 00081BDE lea ebx, [eax+edx*1]
        c.edx = R32(c.esp + 0x1Cu);  // 00081BE1 mov edx, [esp+0x1C]
        c.esi = c.eax + c.edx * 1;  // 00081BE5 lea esi, [eax+edx*1]
        c.eax = c.ecx;  // 00081BE8 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081BEA cdq
        c.edx = c.edx & 0x1Fu;  // 00081BEB and edx, 0x1F
        c.eax = c.eax + c.edx;  // 00081BEE add eax, edx
        c.edx = R32(c.edi);  // 00081BF0 mov edx, [edi]
        c.edx = R32(c.edx + 0x54u);  // 00081BF2 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 00081BF5 and ecx, 0x1F
        c.ebp = c.ebp << (c.ecx & 31);  // 00081BF8 shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00081BFA sar eax, 0x05
        if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00081C00 jz 0x00081C24
            c.ebx = R32(c.esp + 0x20u);  // 00081C02 mov ebx, [esp+0x20]
            c.eax = R32(c.ebx);  // 00081C06 mov eax, [ebx]
            c.ecx = R32(c.eax);  // 00081C08 mov ecx, [eax]
            W32(c.esi, c.ecx);  // 00081C0A mov [esi], ecx
            c.edx = R32(c.eax + 0x4u);  // 00081C0C mov edx, [eax+0x04]
            W32(c.esi + 0x4u, c.edx);  // 00081C0F mov [esi+0x04], edx
            c.ecx = R32(c.eax + 0x8u);  // 00081C12 mov ecx, [eax+0x08]
            W32(c.esi + 0x8u, c.ecx);  // 00081C15 mov [esi+0x08], ecx
            c.edx = R32(c.eax + 0xCu);  // 00081C18 mov edx, [eax+0x0C]
            W32(c.esi + 0xCu, c.edx);  // 00081C1B mov [esi+0x0C], edx
            c.esi = R32(c.esp + 0x10u);  // 00081C1E mov esi, [esp+0x10]
            goto loc_00081C5E;  // 00081C22 jmp 0x00081C5E
        }
        c.eax = R32(c.ebx);  // 00081C24 mov eax, [ebx]
        W32(c.esi, c.eax);  // 00081C26 mov [esi], eax
        c.ecx = R32(c.ebx + 0x4u);  // 00081C28 mov ecx, [ebx+0x04]
        W32(c.esi + 0x4u, c.ecx);  // 00081C2B mov [esi+0x04], ecx
        c.edx = R32(c.ebx + 0x8u);  // 00081C2E mov edx, [ebx+0x08]
        W32(c.esi + 0x8u, c.edx);  // 00081C31 mov [esi+0x08], edx
        c.eax = R32(c.ebx + 0xCu);  // 00081C34 mov eax, [ebx+0x0C]
        c.ebx = R32(c.esp + 0x20u);  // 00081C37 mov ebx, [esp+0x20]
        W32(c.esi + 0xCu, c.eax);  // 00081C3B mov [esi+0x0C], eax
        c.esi = R32(c.esp + 0x10u);  // 00081C3E mov esi, [esp+0x10]
        goto loc_00081C61;  // 00081C42 jmp 0x00081C61
    }
    c.eax = c.ecx;  // 00081C44 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081C46 cdq
    c.edx = c.edx & 0x1Fu;  // 00081C47 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00081C4A add eax, edx
    c.edx = R32(c.edi);  // 00081C4C mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 00081C4E mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081C51 and ecx, 0x1F
    c.ebp = c.ebp << (c.ecx & 31);  // 00081C54 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00081C56 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_00081C61;  // 00081C5C jz 0x00081C61
loc_00081C5E:
    W32(c.ebx, R32(c.ebx) + 0x10u);  // 00081C5E add dword ptr [ebx], 0x10
loc_00081C61:
    c.eax = R32(c.edi + 0x4u);  // 00081C61 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081C64 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 00081C67 inc esi
    ua = c.esi; ub = c.ecx;
    W32(c.esp + 0x10u, c.esi);  // 00081C6A mov [esp+0x10], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_00081BBB;  // 00081C6E jl 0x00081BBB
    c.ebp = Pop(c);  // 00081C74 pop ebp
loc_00081C75:
    c.edi = Pop(c);  // 00081C75 pop edi
    c.esi = Pop(c);  // 00081C76 pop esi
    c.ebx = Pop(c);  // 00081C77 pop ebx
    c.ecx = Pop(c);  // 00081C78 pop ecx
    return Ret(c, 0x14);  // 00081C79 ret 0x14
}

// NAL_QuatStream_SkipBlock (00081CB0)
// NAL_Packed8Quat_SkipBlock / NAL_EntropyQuat_SkipBlock / NAL_Packed16Quat_SkipBlock: the cursor aligned (align
// 1: not at all), the static streams aligned (B + 4); per active channel one byte-length-prefixed stream skipped at
// the stream cursor, the cursor on by `step`; stream A 4 per channel. The group
void NAL_QuatStream_SkipBlock(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00081CB0 mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 00081CB4 mov edx, [ecx]
    Push(c, c.ebx);  // 00081CB6 push ebx
    c.edx = c.edx + 0xFu;  // 00081CB7 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00081CBA and edx, 0xFFFFFFF0
    Push(c, c.esi);  // 00081CBD push esi
    c.esi = R32(c.esp + 0xCu);  // 00081CBE mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 00081CC2 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00081CC5 push edi
    c.edi = R32(c.esi + 0x8u);  // 00081CC6 mov edi, [esi+0x08]
    W32(c.ecx, c.edx);  // 00081CC9 mov [ecx], edx
    c.ecx = R32(c.eax);  // 00081CCB mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 00081CCD add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00081CD0 and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 00081CD3 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00081CD6 mov [eax], ecx
    c.edx = R32(c.edi);  // 00081CD8 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 00081CDA add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00081CDD and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 00081CE0 mov [edi], edx
    c.eax = R32(c.esi + 0x4u);  // 00081CE2 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081CE5 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 00081CE8 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_00081D39;  // 00081CEC jle 0x00081D39
    Push(c, c.ebp);  // 00081CEE push ebp
loc_00081CF0:
    c.ecx = R32(c.eax + 0x24u);  // 00081CF0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 00081CF3 add ecx, ebx
    c.eax = c.ecx;  // 00081CF5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081CF7 cdq
    c.edx = c.edx & 0x1Fu;  // 00081CF8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00081CFB add eax, edx
    c.edx = R32(c.esi);  // 00081CFD mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00081CFF mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081D02 and ecx, 0x1F
    c.ebp = 0x1u;  // 00081D05 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00081D0A shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00081D0C sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00081D12 jz 0x00081D2A
        c.ecx = R32(c.esp + 0x1Cu);  // 00081D14 mov ecx, [esp+0x1C]
        c.eax = R32(c.ecx);  // 00081D18 mov eax, [ecx]
        c.edx = uint32_t(R8(c.eax));  // 00081D1A movzx edx, byte ptr [eax]
        c.eax = c.edx + c.eax * 1 + 0x1u;  // 00081D1D lea eax, [edx+eax*1+0x01]
        W32(c.ecx, c.eax);  // 00081D21 mov [ecx], eax
        c.eax = R32(c.esp + 0x18u);  // 00081D23 mov eax, [esp+0x18]
        W32(c.eax, R32(c.eax) + 0x10u);  // 00081D27 add dword ptr [eax], 0x10
    }
    W32(c.edi, R32(c.edi) + 0x4u);  // 00081D2A add dword ptr [edi], 0x04
    c.eax = R32(c.esi + 0x4u);  // 00081D2D mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081D30 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 00081D33 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_00081CF0;  // 00081D36 jl 0x00081CF0
    c.ebp = Pop(c);  // 00081D38 pop ebp
loc_00081D39:
    c.edi = Pop(c);  // 00081D39 pop edi
    c.esi = Pop(c);  // 00081D3A pop esi
    c.ebx = Pop(c);  // 00081D3B pop ebx
    return Ret(c, 0x10);  // 00081D3C ret 0x10
}

// NAL_QuatStream_SkipBlock_00081FB0 (00081FB0)
// NAL_Packed8Quat_SkipBlock / NAL_EntropyQuat_SkipBlock / NAL_Packed16Quat_SkipBlock: the cursor aligned (align
// 1: not at all), the static streams aligned (B + 4); per active channel one byte-length-prefixed stream skipped at
// the stream cursor, the cursor on by `step`; stream A 4 per channel. The group
void NAL_QuatStream_SkipBlock_00081FB0(X86Context& c) {
    Push(c, c.ebx);  // 00081FB0 push ebx
    Push(c, c.esi);  // 00081FB1 push esi
    c.esi = R32(c.esp + 0xCu);  // 00081FB2 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 00081FB6 mov eax, [esi+0x0C]
    c.ecx = R32(c.eax);  // 00081FB9 mov ecx, [eax]
    c.ebx = R32(c.esi + 0x8u);  // 00081FBB mov ebx, [esi+0x08]
    c.ecx = c.ecx + 0x3u;  // 00081FBE add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00081FC1 and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 00081FC4 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00081FC7 mov [eax], ecx
    c.edx = R32(c.ebx);  // 00081FC9 mov edx, [ebx]
    c.edx = c.edx + 0x3u;  // 00081FCB add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00081FCE and edx, 0xFFFFFFFC
    W32(c.ebx, c.edx);  // 00081FD1 mov [ebx], edx
    c.eax = R32(c.esi + 0x4u);  // 00081FD3 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081FD6 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 00081FD9 push edi
    c.edi = 0u;  // 00081FDA xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_0008202A;  // 00081FDE jle 0x0008202A
    Push(c, c.ebp);  // 00081FE0 push ebp
loc_00081FE1:
    c.ecx = R32(c.eax + 0x24u);  // 00081FE1 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 00081FE4 add ecx, edi
    c.eax = c.ecx;  // 00081FE6 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081FE8 cdq
    c.edx = c.edx & 0x1Fu;  // 00081FE9 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00081FEC add eax, edx
    c.edx = R32(c.esi);  // 00081FEE mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00081FF0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081FF3 and ecx, 0x1F
    c.ebp = 0x1u;  // 00081FF6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00081FFB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00081FFD sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00082003 jz 0x0008201B
        c.ecx = R32(c.esp + 0x1Cu);  // 00082005 mov ecx, [esp+0x1C]
        c.eax = R32(c.ecx);  // 00082009 mov eax, [ecx]
        c.edx = uint32_t(R8(c.eax));  // 0008200B movzx edx, byte ptr [eax]
        c.eax = c.edx + c.eax * 1 + 0x1u;  // 0008200E lea eax, [edx+eax*1+0x01]
        W32(c.ecx, c.eax);  // 00082012 mov [ecx], eax
        c.eax = R32(c.esp + 0x18u);  // 00082014 mov eax, [esp+0x18]
        W32(c.eax, R32(c.eax) + 0x3u);  // 00082018 add dword ptr [eax], 0x03
    }
    W32(c.ebx, R32(c.ebx) + 0x4u);  // 0008201B add dword ptr [ebx], 0x04
    c.eax = R32(c.esi + 0x4u);  // 0008201E mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082021 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 00082024 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00081FE1;  // 00082027 jl 0x00081FE1
    c.ebp = Pop(c);  // 00082029 pop ebp
loc_0008202A:
    c.edi = Pop(c);  // 0008202A pop edi
    c.esi = Pop(c);  // 0008202B pop esi
    c.ebx = Pop(c);  // 0008202C pop ebx
    return Ret(c, 0x10);  // 0008202D ret 0x10
}

// NAL_Raw_Evaluate_00082580 (00082580)
// NAL_Float3_Evaluate / NAL_Quat_Evaluate / NAL_PositionOrientation_Evaluate: the cursor aligned to `align`; for each channel with an
// offset (>= 0, from the group's first channel) the cached `size` bytes (active: at the cursor, which moves on) or
// the defaults' at that offset copied to the pose at it (defaults + offset left in the context's argument slot, when
// given); an
// active channel without one only moves the cursor. With `a_step`, the static streams aligned first (B + 4; stream
// A's slot left in `a_slot`, when given) and stream A on by a_step per channel; with `b_step` too, B then aligned
// to 16 and on by b_step per active channel. The channel index (+ 1 after each) at `counter`, when given. The group
void NAL_Raw_Evaluate_00082580(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00082580 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00082581 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 00082585 push ebp
    Push(c, c.esi);  // 00082586 push esi
    c.esi = R32(c.esp + 0x18u);  // 00082587 mov esi, [esp+0x18]
    c.eax = R32(c.esi);  // 0008258B mov eax, [esi]
    c.eax = c.eax + 0xFu;  // 0008258D add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00082590 and eax, 0xFFFFFFF0
    W32(c.esi, c.eax);  // 00082593 mov [esi], eax
    c.eax = R32(c.ebx + 0x4u);  // 00082595 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082598 mov ecx, [eax+0x28]
    c.ebp = 0u;  // 0008259B xor ebp, ebp
    if (int32_t(c.ecx) <= 0) goto loc_00082642;  // 0008259F jle 0x00082642
    Push(c, c.edi);  // 000825A5 push edi
loc_000825A6:
    c.ecx = R32(c.eax + 0x24u);  // 000825A6 mov ecx, [eax+0x24]
    c.eax = R32(c.esp + 0x24u);  // 000825A9 mov eax, [esp+0x24]
    c.ecx = c.ecx + c.ebp;  // 000825AD add ecx, ebp
    if (int32_t(R32(c.eax + c.ecx * 4)) >= int32_t(0x0u)) {  // 000825B3 jl 0x00082610
        c.edx = R32(c.ebx + 0x4u);  // 000825B5 mov edx, [ebx+0x04]
        c.ecx = R32(c.edx + 0x24u);  // 000825B8 mov ecx, [edx+0x24]
        c.edx = R32(c.esp + 0x20u);  // 000825BB mov edx, [esp+0x20]
        c.ecx = c.ecx + c.ebp;  // 000825BF add ecx, ebp
        c.eax = R32(c.eax + c.ecx * 4);  // 000825C1 mov eax, [eax+ecx*4]
        c.edx = c.edx + c.eax;  // 000825C4 add edx, eax
        W32(c.esp + 0x14u, c.edx);  // 000825C6 mov [esp+0x14], edx
        c.edx = R32(c.esp + 0x18u);  // 000825CA mov edx, [esp+0x18]
        c.edi = c.eax + c.edx * 1;  // 000825CE lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 000825D1 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000825D3 cdq
        c.edx = c.edx & 0x1Fu;  // 000825D4 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 000825D7 add eax, edx
        c.edx = R32(c.ebx);  // 000825D9 mov edx, [ebx]
        c.edx = R32(c.edx + 0x54u);  // 000825DB mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 000825DE and ecx, 0x1F
        c.esi = 0x1u;  // 000825E1 mov esi, 0x01
        c.esi = c.esi << (c.ecx & 31);  // 000825E6 shl esi, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000825E8 sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.esi;
        c.ecx = 0x8u;  // 000825EE mov ecx, 0x08
        if ((ua & ub) != 0) {  // 000825F3 jz 0x00082604
            c.eax = R32(c.esp + 0x1Cu);  // 000825F5 mov eax, [esp+0x1C]
            c.esi = R32(c.eax);  // 000825F9 mov esi, [eax]
            x86_rep_movs(c, kernel::g_base, 4);  // 000825FB rep movsd
            W32(c.eax, R32(c.eax) + 0x20u);  // 000825FD add dword ptr [eax], 0x20
            c.esi = c.eax;  // 00082600 mov esi, eax
            goto loc_00082632;  // 00082602 jmp 0x00082632
        }
        c.esi = R32(c.esp + 0x14u);  // 00082604 mov esi, [esp+0x14]
        x86_rep_movs(c, kernel::g_base, 4);  // 00082608 rep movsd
        c.esi = R32(c.esp + 0x1Cu);  // 0008260A mov esi, [esp+0x1C]
        goto loc_00082632;  // 0008260E jmp 0x00082632
    }
    c.eax = c.ecx;  // 00082610 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082612 cdq
    c.edx = c.edx & 0x1Fu;  // 00082613 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082616 add eax, edx
    c.edx = R32(c.ebx);  // 00082618 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0008261A mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0008261D and ecx, 0x1F
    c.edi = 0x1u;  // 00082620 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00082625 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082627 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_00082632;  // 0008262D jz 0x00082632
    W32(c.esi, R32(c.esi) + 0x20u);  // 0008262F add dword ptr [esi], 0x20
loc_00082632:
    c.eax = R32(c.ebx + 0x4u);  // 00082632 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082635 mov ecx, [eax+0x28]
    c.ebp = c.ebp + 1u;  // 00082638 inc ebp
    if (int32_t(c.ebp) < int32_t(c.ecx)) goto loc_000825A6;  // 0008263B jl 0x000825A6
    c.edi = Pop(c);  // 00082641 pop edi
loc_00082642:
    c.esi = Pop(c);  // 00082642 pop esi
    c.ebp = Pop(c);  // 00082643 pop ebp
    c.ebx = Pop(c);  // 00082644 pop ebx
    return Ret(c, 0x14);  // 00082645 ret 0x14
}

// NAL_EntropyStreams4_SkipBlock_00082680 (00082680)
// NAL_Packed8EntropyFloat4_SkipBlock / NAL_Packed16EntropyFloat4_SkipBlock / NAL_EntropyPosOri_SkipBlock: the
// cursor aligned (align 1: not at all), the static streams aligned (B + 4); per active channel four prefixed streams
// skipped at the stream cursor and the cursor on by `step`; stream A `a_step` per channel. The group
void NAL_EntropyStreams4_SkipBlock_00082680(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00082680 sub esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 00082683 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 00082687 mov ecx, [eax]
    Push(c, c.ebx);  // 00082689 push ebx
    c.ecx = c.ecx + 0xFu;  // 0008268A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 0008268D and ecx, 0xFFFFFFF0
    Push(c, c.ebp);  // 00082690 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00082691 mov ebp, [esp+0x14]
    c.ebx = R32(c.ebp + 0xCu);  // 00082695 mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 00082698 push esi
    c.esi = R32(c.ebp + 0x8u);  // 00082699 mov esi, [ebp+0x08]
    W32(c.eax, c.ecx);  // 0008269C mov [eax], ecx
    Push(c, c.edi);  // 0008269E push edi
    c.edi = R32(c.ebx);  // 0008269F mov edi, [ebx]
    c.edi = c.edi + 0x3u;  // 000826A1 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 000826A4 and edi, 0xFFFFFFFC
    W32(c.ebx, c.edi);  // 000826A7 mov [ebx], edi
    c.edx = R32(c.esi);  // 000826A9 mov edx, [esi]
    c.eax = c.edi + 0x4u;  // 000826AB lea eax, [edi+0x04]
    W32(c.ebx, c.eax);  // 000826AE mov [ebx], eax
    c.ecx = R32(c.esi);  // 000826B0 mov ecx, [esi]
    c.ecx = c.ecx + 0x3u;  // 000826B2 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000826B5 and ecx, 0xFFFFFFFC
    W32(c.esi, c.ecx);  // 000826B8 mov [esi], ecx
    c.eax = R32(c.ebp + 0x4u);  // 000826BA mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000826BD mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 000826C0 mov [esp+0x14], edx
    c.edx = 0u;  // 000826C4 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 000826C8 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_0008273C;  // 000826CC jle 0x0008273C
    // 000826CE mov edi, edi (filler)
loc_000826D0:
    c.ecx = R32(c.eax + 0x24u);  // 000826D0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 000826D3 add ecx, edx
    c.eax = c.ecx;  // 000826D5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000826D7 cdq
    c.edx = c.edx & 0x1Fu;  // 000826D8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000826DB add eax, edx
    c.edx = R32(c.ebp);  // 000826DD mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 000826E0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000826E3 and ecx, 0x1F
    c.ebp = 0x1u;  // 000826E6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000826EB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000826ED sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000826F3 jz 0x0008271E
        c.eax = R32(c.ebx);  // 000826F5 mov eax, [ebx]
        c.ecx = R32(c.esi);  // 000826F7 mov ecx, [esi]
        c.edx = R32(c.esp + 0x14u);  // 000826F9 mov edx, [esp+0x14]
        Push(c, c.eax);  // 000826FD push eax
        c.eax = R32(c.esp + 0x2Cu);  // 000826FE mov eax, [esp+0x2C]
        Push(c, c.ecx);  // 00082702 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 00082703 mov ecx, [esp+0x2C]
        Push(c, c.edi);  // 00082707 push edi
        Push(c, c.edx);  // 00082708 push edx
        Push(c, c.eax);  // 00082709 push eax
        Push(c, c.ecx);  // 0008270A push ecx
        CallAt(c, 0x000809D0, 0x00082710);  // 0008270B call 0x000809D0
        c.eax = R32(c.esp + 0x38u);  // 00082710 mov eax, [esp+0x38]
        c.ecx = R32(c.eax);  // 00082714 mov ecx, [eax]
        c.esp = c.esp + 0x18u;  // 00082716 add esp, 0x18
        c.ecx = c.ecx + 0x20u;  // 00082719 add ecx, 0x20
        W32(c.eax, c.ecx);  // 0008271C mov [eax], ecx
    }
    c.eax = R32(c.esi);  // 0008271E mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 00082720 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 00082724 mov edx, [esp+0x10]
    c.eax = c.eax + 0x8u;  // 00082728 add eax, 0x08
    W32(c.esi, c.eax);  // 0008272B mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0008272D mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082730 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00082733 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00082736 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000826D0;  // 0008273A jl 0x000826D0
loc_0008273C:
    c.edi = Pop(c);  // 0008273C pop edi
    c.esi = Pop(c);  // 0008273D pop esi
    c.ebp = Pop(c);  // 0008273E pop ebp
    c.ebx = Pop(c);  // 0008273F pop ebx
    c.esp = c.esp + 0x8u;  // 00082740 add esp, 0x08
    return Ret(c, 0x10);  // 00082743 ret 0x10
}

// NAL_Raw_Evaluate_00082750 (00082750)
// NAL_Float3_Evaluate / NAL_Quat_Evaluate / NAL_PositionOrientation_Evaluate: the cursor aligned to `align`; for each channel with an
// offset (>= 0, from the group's first channel) the cached `size` bytes (active: at the cursor, which moves on) or
// the defaults' at that offset copied to the pose at it (defaults + offset left in the context's argument slot, when
// given); an
// active channel without one only moves the cursor. With `a_step`, the static streams aligned first (B + 4; stream
// A's slot left in `a_slot`, when given) and stream A on by a_step per channel; with `b_step` too, B then aligned
// to 16 and on by b_step per active channel. The channel index (+ 1 after each) at `counter`, when given. The group
void NAL_Raw_Evaluate_00082750(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00082750 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00082751 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx);  // 00082755 mov edx, [ecx]
    Push(c, c.ebx);  // 00082757 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00082758 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 0008275C mov eax, [ebx+0x0C]
    c.edx = c.edx + 0xFu;  // 0008275F add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00082762 and edx, 0xFFFFFFF0
    Push(c, c.ebp);  // 00082765 push ebp
    Push(c, c.esi);  // 00082766 push esi
    c.esi = R32(c.ebx + 0x8u);  // 00082767 mov esi, [ebx+0x08]
    W32(c.ecx, c.edx);  // 0008276A mov [ecx], edx
    c.ecx = R32(c.eax);  // 0008276C mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0008276E add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00082771 and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 00082774 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00082777 mov [eax], ecx
    c.edx = R32(c.esi);  // 00082779 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0008277B add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0008277E and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 00082781 mov [esi], edx
    c.eax = R32(c.ebx + 0x4u);  // 00082783 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082786 mov ecx, [eax+0x28]
    c.ebp = 0u;  // 00082789 xor ebp, ebp
    ua = c.ecx;
    W32(c.esp + 0x14u, c.esi);  // 0008278D mov [esp+0x14], esi
    if (int32_t(ua) <= 0) goto loc_00082844;  // 00082791 jle 0x00082844
    Push(c, c.edi);  // 00082797 push edi
    goto loc_000827A0;  // 00082798 jmp 0x000827A0
loc_000827A0:
    c.eax = R32(c.eax + 0x24u);  // 000827A0 mov eax, [eax+0x24]
    c.ecx = c.eax + c.ebp * 1;  // 000827A3 lea ecx, [eax+ebp*1]
    c.eax = R32(c.esp + 0x28u);  // 000827A6 mov eax, [esp+0x28]
    if (int32_t(R32(c.eax + c.ecx * 4)) >= int32_t(0x0u)) {  // 000827AE jl 0x0008280B
        c.ecx = R32(c.ebx + 0x4u);  // 000827B0 mov ecx, [ebx+0x04]
        c.edx = R32(c.ecx + 0x24u);  // 000827B3 mov edx, [ecx+0x24]
        c.ecx = c.edx + c.ebp * 1;  // 000827B6 lea ecx, [edx+ebp*1]
        c.eax = R32(c.eax + c.ecx * 4);  // 000827B9 mov eax, [eax+ecx*4]
        c.edx = R32(c.esp + 0x24u);  // 000827BC mov edx, [esp+0x24]
        c.edx = c.edx + c.eax;  // 000827C0 add edx, eax
        W32(c.esp + 0x10u, c.edx);  // 000827C2 mov [esp+0x10], edx
        c.edx = R32(c.esp + 0x1Cu);  // 000827C6 mov edx, [esp+0x1C]
        c.edi = c.eax + c.edx * 1;  // 000827CA lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 000827CD mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000827CF cdq
        c.edx = c.edx & 0x1Fu;  // 000827D0 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 000827D3 add eax, edx
        c.edx = R32(c.ebx);  // 000827D5 mov edx, [ebx]
        c.edx = R32(c.edx + 0x54u);  // 000827D7 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 000827DA and ecx, 0x1F
        c.esi = 0x1u;  // 000827DD mov esi, 0x01
        c.esi = c.esi << (c.ecx & 31);  // 000827E2 shl esi, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000827E4 sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.esi;
        c.ecx = 0x8u;  // 000827EA mov ecx, 0x08
        if ((ua & ub) != 0) {  // 000827EF jz 0x000827FF
            c.eax = R32(c.esp + 0x20u);  // 000827F1 mov eax, [esp+0x20]
            c.esi = R32(c.eax);  // 000827F5 mov esi, [eax]
            x86_rep_movs(c, kernel::g_base, 4);  // 000827F7 rep movsd
            c.esi = R32(c.esp + 0x18u);  // 000827F9 mov esi, [esp+0x18]
            goto loc_0008282A;  // 000827FD jmp 0x0008282A
        }
        c.esi = R32(c.esp + 0x10u);  // 000827FF mov esi, [esp+0x10]
        x86_rep_movs(c, kernel::g_base, 4);  // 00082803 rep movsd
        c.esi = R32(c.esp + 0x18u);  // 00082805 mov esi, [esp+0x18]
        goto loc_00082831;  // 00082809 jmp 0x00082831
    }
    c.eax = c.ecx;  // 0008280B mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008280D cdq
    c.edx = c.edx & 0x1Fu;  // 0008280E and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082811 add eax, edx
    c.edx = R32(c.ebx);  // 00082813 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 00082815 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082818 and ecx, 0x1F
    c.edi = 0x1u;  // 0008281B mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00082820 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082822 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_00082831;  // 00082828 jz 0x00082831
loc_0008282A:
    c.eax = R32(c.esp + 0x20u);  // 0008282A mov eax, [esp+0x20]
    W32(c.eax, R32(c.eax) + 0x20u);  // 0008282E add dword ptr [eax], 0x20
loc_00082831:
    W32(c.esi, R32(c.esi) + 0x8u);  // 00082831 add dword ptr [esi], 0x08
    c.eax = R32(c.ebx + 0x4u);  // 00082834 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082837 mov ecx, [eax+0x28]
    c.ebp = c.ebp + 1u;  // 0008283A inc ebp
    if (int32_t(c.ebp) < int32_t(c.ecx)) goto loc_000827A0;  // 0008283D jl 0x000827A0
    c.edi = Pop(c);  // 00082843 pop edi
loc_00082844:
    c.esi = Pop(c);  // 00082844 pop esi
    c.ebp = Pop(c);  // 00082845 pop ebp
    c.ebx = Pop(c);  // 00082846 pop ebx
    c.ecx = Pop(c);  // 00082847 pop ecx
    return Ret(c, 0x14);  // 00082848 ret 0x14
}

// SkipStaticAB (000828D0)
// the static data skip of the context {-, group, &stream A, &stream B}: B aligned to 4 plus 4, then A as
// AlignAndStep. &stream A
void SkipStaticAB(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000828D0 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + 0xCu);  // 000828D4 mov edx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x8u);  // 000828D7 mov eax, [ecx+0x08]
    Push(c, c.esi);  // 000828DA push esi
    c.esi = R32(c.edx);  // 000828DB mov esi, [edx]
    c.esi = c.esi + 0x3u;  // 000828DD add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 000828E0 and esi, 0xFFFFFFFC
    c.esi = c.esi + 0x4u;  // 000828E3 add esi, 0x04
    W32(c.edx, c.esi);  // 000828E6 mov [edx], esi
    c.edx = R32(c.eax);  // 000828E8 mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 000828EA add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000828ED and edx, 0xFFFFFFFC
    W32(c.eax, c.edx);  // 000828F0 mov [eax], edx
    c.esi = R32(c.ecx + 0x4u);  // 000828F2 mov esi, [ecx+0x04]
    Push(c, c.edi);  // 000828F5 push edi
    c.edi = R32(c.esi + 0x28u);  // 000828F6 mov edi, [esi+0x28]
    c.edx = 0u;  // 000828F9 xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_0008290E;  // 000828FD jle 0x0008290E
loc_00082900:
    W32(c.eax, R32(c.eax) + 0x8u);  // 00082900 add dword ptr [eax], 0x08
    c.esi = R32(c.ecx + 0x4u);  // 00082903 mov esi, [ecx+0x04]
    c.edi = R32(c.esi + 0x28u);  // 00082906 mov edi, [esi+0x28]
    c.edx = c.edx + 1u;  // 00082909 inc edx
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00082900;  // 0008290C jl 0x00082900
loc_0008290E:
    c.edi = Pop(c);  // 0008290E pop edi
    c.esi = Pop(c);  // 0008290F pop esi
    return Ret(c);  // 00082910 ret
}

// NAL_PosOriB_SkipBlock (00082C30)
// the trajectory position+orientation SkipBlock: as NAL_SkipBlock (16, 16, 0x20, 0x20) with stream B
// aligned to 16 after the cursor and moved by 0x20 with it; the channel index kept in the context's argument slot
void NAL_PosOriB_SkipBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00082C30 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00082C31 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00082C35 push esi
    c.esi = R32(c.ebx + 0xCu);  // 00082C36 mov esi, [ebx+0x0C]
    Push(c, c.edi);  // 00082C39 push edi
    c.edi = R32(c.esp + 0x14u);  // 00082C3A mov edi, [esp+0x14]
    c.eax = R32(c.edi);  // 00082C3E mov eax, [edi]
    c.eax = c.eax + 0xFu;  // 00082C40 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00082C43 and eax, 0xFFFFFFF0
    W32(c.edi, c.eax);  // 00082C46 mov [edi], eax
    c.ecx = R32(c.esi);  // 00082C48 mov ecx, [esi]
    c.ecx = c.ecx + 0xFu;  // 00082C4A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00082C4D and ecx, 0xFFFFFFF0
    W32(c.esi, c.ecx);  // 00082C50 mov [esi], ecx
    c.eax = R32(c.ebx + 0x4u);  // 00082C52 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082C55 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00082C58 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00082C5C mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_00082CB8;  // 00082C60 jle 0x00082CB8
    Push(c, c.ebp);  // 00082C62 push ebp
loc_00082C63:
    c.ecx = R32(c.eax + 0x24u);  // 00082C63 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00082C66 add ecx, edx
    c.eax = c.ecx;  // 00082C68 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082C6A cdq
    c.edx = c.edx & 0x1Fu;  // 00082C6B and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082C6E add eax, edx
    c.edx = R32(c.ebx);  // 00082C70 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 00082C72 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082C75 and ecx, 0x1F
    c.ebp = 0x1u;  // 00082C78 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00082C7D shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082C7F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00082C85 jz 0x00082CA4
        c.eax = R32(c.esp + 0x1Cu);  // 00082C87 mov eax, [esp+0x1C]
        c.ecx = R32(c.eax);  // 00082C8B mov ecx, [eax]
        c.edx = R32(c.esp + 0x20u);  // 00082C8D mov edx, [esp+0x20]
        c.ecx = c.ecx + 0xFu;  // 00082C91 add ecx, 0x0F
        c.ecx = c.ecx & 0xFFFFFFF0u;  // 00082C94 and ecx, 0xFFFFFFF0
        c.edx = c.edx << 5u;  // 00082C97 shl edx, 0x05
        c.ecx = c.ecx + c.edx;  // 00082C9A add ecx, edx
        W32(c.eax, c.ecx);  // 00082C9C mov [eax], ecx
        W32(c.edi, R32(c.edi) + 0x20u);  // 00082C9E add dword ptr [edi], 0x20
        W32(c.esi, R32(c.esi) + 0x20u);  // 00082CA1 add dword ptr [esi], 0x20
    }
    c.edx = R32(c.esp + 0x14u);  // 00082CA4 mov edx, [esp+0x14]
    c.eax = R32(c.ebx + 0x4u);  // 00082CA8 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082CAB mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00082CAE inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 00082CB1 mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00082C63;  // 00082CB5 jl 0x00082C63
    c.ebp = Pop(c);  // 00082CB7 pop ebp
loc_00082CB8:
    c.edi = Pop(c);  // 00082CB8 pop edi
    c.esi = Pop(c);  // 00082CB9 pop esi
    c.ebx = Pop(c);  // 00082CBA pop ebx
    return Ret(c, 0x10);  // 00082CBB ret 0x10
}

// NAL_TrajPosOri_ApplyWraps (00082EE0)
// NAL_TrajPosOri_ApplyWraps (cdecl: context, dst, current, wraps, skip, offsets; `esp` the entry esp): stream B
// aligned to 16 (its and A's old cursors kept); per active channel with an offset (>= 0) NAL_Trajectory_
// AccumulateRoot2 (dst + offset, current + offset, wraps, A's start, B's start, A, B, skip), then B on by 0x20 per
// active channel. Stream A's slot left in the context's argument slot. The entropy one (NAL_EntropyTrajPosOri_
// ApplyWraps) first aligns the static streams (B + 4: its aligned start passed for B's; A's start before its
// alignment), calls NAL_Trajectory_AccumulateRoot and moves A on by 8 per channel. The group
void NAL_TrajPosOri_ApplyWraps(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00082EE0 sub esp, 0x08
    Push(c, c.ebx);  // 00082EE3 push ebx
    Push(c, c.esi);  // 00082EE4 push esi
    c.esi = R32(c.esp + 0x14u);  // 00082EE5 mov esi, [esp+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00082EE9 mov eax, [esi+0x08]
    c.ebx = R32(c.esi + 0xCu);  // 00082EEC mov ebx, [esi+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 00082EEF mov [esp+0x14], eax
    c.eax = R32(c.eax);  // 00082EF3 mov eax, [eax]
    W32(c.esp + 0xCu, c.eax);  // 00082EF5 mov [esp+0x0C], eax
    c.eax = R32(c.ebx);  // 00082EF9 mov eax, [ebx]
    W32(c.esp + 0x8u, c.eax);  // 00082EFB mov [esp+0x08], eax
    c.eax = c.eax + 0xFu;  // 00082EFF add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00082F02 and eax, 0xFFFFFFF0
    W32(c.ebx, c.eax);  // 00082F05 mov [ebx], eax
    c.eax = R32(c.esi + 0x4u);  // 00082F07 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082F0A mov ecx, [eax+0x28]
    Push(c, c.edi);  // 00082F0D push edi
    c.edi = 0u;  // 00082F0E xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_00082FCC;  // 00082F12 jle 0x00082FCC
    Push(c, c.ebp);  // 00082F18 push ebp
    // 00082F19 lea esp, [esp] (filler)
loc_00082F20:
    c.ecx = R32(c.eax + 0x24u);  // 00082F20 mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x30u);  // 00082F23 mov edx, [esp+0x30]
    c.ecx = c.ecx + c.edi;  // 00082F27 add ecx, edi
    if (int32_t(R32(c.edx + c.ecx * 4)) < int32_t(0x0u)) goto loc_00082F92;  // 00082F2D jl 0x00082F92
    c.eax = c.ecx;  // 00082F2F mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082F31 cdq
    c.edx = c.edx & 0x1Fu;  // 00082F32 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082F35 add eax, edx
    c.edx = R32(c.esi);  // 00082F37 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00082F39 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082F3C and ecx, 0x1F
    c.ebp = 0x1u;  // 00082F3F mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00082F44 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082F46 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_00082F92;  // 00082F4C jz 0x00082F92
    c.eax = R32(c.esi + 0x4u);  // 00082F4E mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 00082F51 mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x30u);  // 00082F54 mov edx, [esp+0x30]
    c.ecx = c.ecx + c.edi;  // 00082F58 add ecx, edi
    c.eax = R32(c.edx + c.ecx * 4);  // 00082F5A mov eax, [edx+ecx*4]
    c.ecx = R32(c.esp + 0x2Cu);  // 00082F5D mov ecx, [esp+0x2C]
    c.edx = R32(c.ebx);  // 00082F61 mov edx, [ebx]
    Push(c, c.ecx);  // 00082F63 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00082F64 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 00082F68 push edx
    c.edx = R32(c.ecx);  // 00082F69 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x18u);  // 00082F6B mov ecx, [esp+0x18]
    Push(c, c.edx);  // 00082F6F push edx
    c.edx = R32(c.esp + 0x20u);  // 00082F70 mov edx, [esp+0x20]
    Push(c, c.ecx);  // 00082F74 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 00082F75 mov ecx, [esp+0x38]
    Push(c, c.edx);  // 00082F79 push edx
    c.edx = R32(c.esp + 0x38u);  // 00082F7A mov edx, [esp+0x38]
    Push(c, c.ecx);  // 00082F7E push ecx
    c.ecx = c.eax + c.edx * 1;  // 00082F7F lea ecx, [eax+edx*1]
    c.edx = R32(c.esp + 0x38u);  // 00082F82 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 00082F86 push ecx
    c.eax = c.eax + c.edx;  // 00082F87 add eax, edx
    Push(c, c.eax);  // 00082F89 push eax
    CallAt(c, 0x0008D2D0, 0x00082F8F);  // 00082F8A call 0x0008D2D0
    c.esp = c.esp + 0x20u;  // 00082F8F add esp, 0x20
loc_00082F92:
    c.eax = R32(c.esi + 0x4u);  // 00082F92 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 00082F95 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 00082F98 add ecx, edi
    c.eax = c.ecx;  // 00082F9A mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082F9C cdq
    c.edx = c.edx & 0x1Fu;  // 00082F9D and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082FA0 add eax, edx
    c.edx = R32(c.esi);  // 00082FA2 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00082FA4 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082FA7 and ecx, 0x1F
    c.ebp = 0x1u;  // 00082FAA mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00082FAF shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082FB1 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00082FB7 jz 0x00082FBC
        W32(c.ebx, R32(c.ebx) + 0x20u);  // 00082FB9 add dword ptr [ebx], 0x20
    }
    c.eax = R32(c.esi + 0x4u);  // 00082FBC mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082FBF mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 00082FC2 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00082F20;  // 00082FC5 jl 0x00082F20
    c.ebp = Pop(c);  // 00082FCB pop ebp
loc_00082FCC:
    c.edi = Pop(c);  // 00082FCC pop edi
    c.esi = Pop(c);  // 00082FCD pop esi
    c.ebx = Pop(c);  // 00082FCE pop ebx
    c.esp = c.esp + 0x8u;  // 00082FCF add esp, 0x08
    return Ret(c);  // 00082FD2 ret
}

// AlignAndStep (000834D0)
// a cursor (in its slot) aligned up to `align`, then moved by `step` for each of the group's channels (+0x28, read
// again each time). The slot
void AlignAndStep(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000834D0 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 000834D4 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 000834D6 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0xFu;  // 000834DA add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000834DD and ecx, 0xFFFFFFF0
    W32(c.eax, c.ecx);  // 000834E0 mov [eax], ecx
    Push(c, c.esi);  // 000834E2 push esi
    c.esi = R32(c.edx + 0x28u);  // 000834E3 mov esi, [edx+0x28]
    c.ecx = 0u;  // 000834E6 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_000834FB;  // 000834EA jle 0x000834FB
    // 000834EC lea esp, [esp] (filler)
loc_000834F0:
    W32(c.eax, R32(c.eax) + 0x50u);  // 000834F0 add dword ptr [eax], 0x50
    c.esi = R32(c.edx + 0x28u);  // 000834F3 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 000834F6 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_000834F0;  // 000834F9 jl 0x000834F0
loc_000834FB:
    c.esi = Pop(c);  // 000834FB pop esi
    return Ret(c, 0xC);  // 000834FC ret 0x0C
}

// NAL_PackedEntropyFloat3_DecodeFrames_00083500 (00083500)
// NAL_Packed8EntropyFloat3_DecodeFrames: the readers' cursor aligned to 4, the static streams aligned (B + 4, its
// first float the block scale; stream A's unaligned start kept); per active channel NAL_Packed8EntropyFloat3_
// DecodeChannelFrames (`channel`: reader, dst, buffer, arg5, count, stride, A's start, block scale, A, B), the readers'
// cursor on by `reader_step` and dst by `dst_step`; stream A 12 per channel. The channel index in the readers' argument slot.
// The int16 ones align dst to `dst_align` first and keep the block scale in dst's argument slot; the IK spin one
// aligns the readers to 16, moves stream B on by `b_step` per active channel and A by `a_step`. The group
void NAL_PackedEntropyFloat3_DecodeFrames_00083500(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00083500 sub esp, 0x08
    Push(c, c.ebx);  // 00083503 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00083504 mov ebx, [esp+0x18]
    c.eax = R32(c.ebx);  // 00083508 mov eax, [ebx]
    c.eax = c.eax + 0xFu;  // 0008350A add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0008350D and eax, 0xFFFFFFF0
    Push(c, c.ebp);  // 00083510 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00083511 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 00083515 push esi
    c.esi = R32(c.ebp + 0xCu);  // 00083516 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 00083519 push edi
    c.edi = R32(c.ebp + 0x8u);  // 0008351A mov edi, [ebp+0x08]
    W32(c.ebx, c.eax);  // 0008351D mov [ebx], eax
    c.eax = R32(c.esp + 0x20u);  // 0008351F mov eax, [esp+0x20]
    c.ecx = R32(c.eax);  // 00083523 mov ecx, [eax]
    c.ecx = c.ecx + 1u;  // 00083525 inc ecx
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 00083526 and ecx, 0xFFFFFFFE
    W32(c.eax, c.ecx);  // 00083529 mov [eax], ecx
    c.eax = R32(c.esi);  // 0008352B mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 0008352D add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00083530 and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 00083533 mov [esi], eax
    c.edx = R32(c.edi);  // 00083535 mov edx, [edi]
    W32(c.esp + 0x10u, c.eax);  // 00083537 mov [esp+0x10], eax
    c.eax = c.eax + 0x4u;  // 0008353B add eax, 0x04
    W32(c.esi, c.eax);  // 0008353E mov [esi], eax
    c.eax = R32(c.edi);  // 00083540 mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 00083542 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00083545 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 00083548 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0008354A mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008354D mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 00083550 mov [esp+0x14], edx
    c.edx = 0u;  // 00083554 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 00083558 mov [esp+0x24], edx
    if (int32_t(ua) <= 0) goto loc_000835EF;  // 0008355C jle 0x000835EF
loc_00083562:
    c.ecx = R32(c.eax + 0x24u);  // 00083562 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00083565 add ecx, edx
    c.eax = c.ecx;  // 00083567 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00083569 cdq
    c.edx = c.edx & 0x1Fu;  // 0008356A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008356D add eax, edx
    c.edx = R32(c.ebp);  // 0008356F mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00083572 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00083575 and ecx, 0x1F
    c.ebp = 0x1u;  // 00083578 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008357D shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008357F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00083585 jz 0x000835CD
        c.eax = R32(c.esi);  // 00083587 mov eax, [esi]
        c.ecx = R32(c.edi);  // 00083589 mov ecx, [edi]
        c.edx = R32(c.esp + 0x10u);  // 0008358B mov edx, [esp+0x10]
        c.ebp = R32(c.esp + 0x20u);  // 0008358F mov ebp, [esp+0x20]
        Push(c, c.eax);  // 00083593 push eax
        c.eax = R32(c.esp + 0x18u);  // 00083594 mov eax, [esp+0x18]
        Push(c, c.ecx);  // 00083598 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00083599 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0008359D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0008359E mov edx, [esp+0x3C]
        Push(c, c.eax);  // 000835A2 push eax
        c.eax = R32(c.esp + 0x3Cu);  // 000835A3 mov eax, [esp+0x3C]
        Push(c, c.ecx);  // 000835A7 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 000835A8 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 000835AC push edx
        c.edx = R32(c.ebp);  // 000835AD mov edx, [ebp]
        Push(c, c.eax);  // 000835B0 push eax
        c.eax = R32(c.ebx);  // 000835B1 mov eax, [ebx]
        Push(c, c.ecx);  // 000835B3 push ecx
        Push(c, c.edx);  // 000835B4 push edx
        Push(c, c.eax);  // 000835B5 push eax
        CallAt(c, 0x0008D510, 0x000835BB);  // 000835B6 call 0x0008D510
        W32(c.ebx, R32(c.ebx) + 0xC0u);  // 000835BB add dword ptr [ebx], 0xC0
        W32(c.ebp, R32(c.ebp) + 0x1Au);  // 000835C1 add dword ptr [ebp], 0x1A
        c.eax = R32(c.esi);  // 000835C5 mov eax, [esi]
        c.esp = c.esp + 0x28u;  // 000835C7 add esp, 0x28
        c.eax = c.eax + 1u;  // 000835CA inc eax
        W32(c.esi, c.eax);  // 000835CB mov [esi], eax
    }
    c.eax = R32(c.edi);  // 000835CD mov eax, [edi]
    c.ebp = R32(c.esp + 0x1Cu);  // 000835CF mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 000835D3 mov edx, [esp+0x24]
    c.eax = c.eax + 0x14u;  // 000835D7 add eax, 0x14
    W32(c.edi, c.eax);  // 000835DA mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 000835DC mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000835DF mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 000835E2 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 000835E5 mov [esp+0x24], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00083562;  // 000835E9 jl 0x00083562
loc_000835EF:
    c.edi = Pop(c);  // 000835EF pop edi
    c.esi = Pop(c);  // 000835F0 pop esi
    c.ebp = Pop(c);  // 000835F1 pop ebp
    c.ebx = Pop(c);  // 000835F2 pop ebx
    c.esp = c.esp + 0x8u;  // 000835F3 add esp, 0x08
    return Ret(c, 0x1C);  // 000835F6 ret 0x1C
}

// NAL_Packed16EntropyIKSpin_SkipStatic (00083600)
// NAL_Packed16EntropyIKSpin_ApplyStatic / ApplyWraps / SkipBlock (with a cursor): the static streams aligned (B +
// 4; the cursor aligned to 2 before them), the context's argument slot set to &stream B; per active channel the
// cursor on by 0x1a and stream B by one; stream A 0x14 per channel. The group
void NAL_Packed16EntropyIKSpin_SkipStatic(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00083600 mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 00083604 mov edx, [ecx]
    Push(c, c.ebx);  // 00083606 push ebx
    c.edx = c.edx + 1u;  // 00083607 inc edx
    c.edx = c.edx & 0xFFFFFFFEu;  // 00083608 and edx, 0xFFFFFFFE
    Push(c, c.esi);  // 0008360B push esi
    c.esi = R32(c.esp + 0xCu);  // 0008360C mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 00083610 mov eax, [esi+0x0C]
    c.ebx = R32(c.esi + 0x8u);  // 00083613 mov ebx, [esi+0x08]
    W32(c.ecx, c.edx);  // 00083616 mov [ecx], edx
    c.ecx = R32(c.eax);  // 00083618 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0008361A add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0008361D and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 00083620 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00083623 mov [eax], ecx
    c.edx = R32(c.ebx);  // 00083625 mov edx, [ebx]
    c.edx = c.edx + 0x3u;  // 00083627 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0008362A and edx, 0xFFFFFFFC
    W32(c.ebx, c.edx);  // 0008362D mov [ebx], edx
    W32(c.esp + 0xCu, c.eax);  // 0008362F mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x4u);  // 00083633 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083636 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 00083639 push edi
    c.edi = 0u;  // 0008363A xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_00083681;  // 0008363E jle 0x00083681
    Push(c, c.ebp);  // 00083640 push ebp
loc_00083641:
    c.ecx = R32(c.eax + 0x24u);  // 00083641 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 00083644 add ecx, edi
    c.eax = c.ecx;  // 00083646 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00083648 cdq
    c.edx = c.edx & 0x1Fu;  // 00083649 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008364C add eax, edx
    c.edx = R32(c.esi);  // 0008364E mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00083650 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00083653 and ecx, 0x1F
    c.ebp = 0x1u;  // 00083656 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008365B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008365D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00083663 jz 0x00083672
        c.eax = R32(c.esp + 0x18u);  // 00083665 mov eax, [esp+0x18]
        W32(c.eax, R32(c.eax) + 0x1Au);  // 00083669 add dword ptr [eax], 0x1A
        c.eax = R32(c.esp + 0x14u);  // 0008366C mov eax, [esp+0x14]
        W32(c.eax, R32(c.eax) + 1u);  // 00083670 inc [eax]
    }
    W32(c.ebx, R32(c.ebx) + 0x14u);  // 00083672 add dword ptr [ebx], 0x14
    c.eax = R32(c.esi + 0x4u);  // 00083675 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083678 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0008367B inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00083641;  // 0008367E jl 0x00083641
    c.ebp = Pop(c);  // 00083680 pop ebp
loc_00083681:
    c.edi = Pop(c);  // 00083681 pop edi
    c.esi = Pop(c);  // 00083682 pop esi
    c.ebx = Pop(c);  // 00083683 pop ebx
    return Ret(c, 0x14);  // 00083684 ret 0x14
}

// NAL_Packed16EntropyIKSpin_SkipStatic_00083690 (00083690)
// NAL_Packed16EntropyIKSpin_ApplyStatic / ApplyWraps / SkipBlock (with a cursor): the static streams aligned (B +
// 4; the cursor aligned to 2 before them), the context's argument slot set to &stream B; per active channel the
// cursor on by 0x1a and stream B by one; stream A 0x14 per channel. The group
void NAL_Packed16EntropyIKSpin_SkipStatic_00083690(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00083690 mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 00083694 mov edx, [ecx]
    Push(c, c.ebx);  // 00083696 push ebx
    c.edx = c.edx + 1u;  // 00083697 inc edx
    c.edx = c.edx & 0xFFFFFFFEu;  // 00083698 and edx, 0xFFFFFFFE
    Push(c, c.esi);  // 0008369B push esi
    c.esi = R32(c.esp + 0xCu);  // 0008369C mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 000836A0 mov eax, [esi+0x0C]
    c.ebx = R32(c.esi + 0x8u);  // 000836A3 mov ebx, [esi+0x08]
    W32(c.ecx, c.edx);  // 000836A6 mov [ecx], edx
    c.ecx = R32(c.eax);  // 000836A8 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 000836AA add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000836AD and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 000836B0 add ecx, 0x04
    W32(c.eax, c.ecx);  // 000836B3 mov [eax], ecx
    c.edx = R32(c.ebx);  // 000836B5 mov edx, [ebx]
    c.edx = c.edx + 0x3u;  // 000836B7 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000836BA and edx, 0xFFFFFFFC
    W32(c.ebx, c.edx);  // 000836BD mov [ebx], edx
    W32(c.esp + 0xCu, c.eax);  // 000836BF mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x4u);  // 000836C3 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000836C6 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 000836C9 push edi
    c.edi = 0u;  // 000836CA xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_00083711;  // 000836CE jle 0x00083711
    Push(c, c.ebp);  // 000836D0 push ebp
loc_000836D1:
    c.ecx = R32(c.eax + 0x24u);  // 000836D1 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 000836D4 add ecx, edi
    c.eax = c.ecx;  // 000836D6 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000836D8 cdq
    c.edx = c.edx & 0x1Fu;  // 000836D9 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000836DC add eax, edx
    c.edx = R32(c.esi);  // 000836DE mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 000836E0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000836E3 and ecx, 0x1F
    c.ebp = 0x1u;  // 000836E6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000836EB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000836ED sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000836F3 jz 0x00083702
        c.eax = R32(c.esp + 0x18u);  // 000836F5 mov eax, [esp+0x18]
        W32(c.eax, R32(c.eax) + 0x1Au);  // 000836F9 add dword ptr [eax], 0x1A
        c.eax = R32(c.esp + 0x14u);  // 000836FC mov eax, [esp+0x14]
        W32(c.eax, R32(c.eax) + 1u);  // 00083700 inc [eax]
    }
    W32(c.ebx, R32(c.ebx) + 0x14u);  // 00083702 add dword ptr [ebx], 0x14
    c.eax = R32(c.esi + 0x4u);  // 00083705 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083708 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0008370B inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_000836D1;  // 0008370E jl 0x000836D1
    c.ebp = Pop(c);  // 00083710 pop ebp
loc_00083711:
    c.edi = Pop(c);  // 00083711 pop edi
    c.esi = Pop(c);  // 00083712 pop esi
    c.ebx = Pop(c);  // 00083713 pop ebx
    return Ret(c, 0x10);  // 00083714 ret 0x10
}

// NAL_Packed16EntropyIKSpin_SkipStatic_00083A30 (00083A30)
// NAL_Packed16EntropyIKSpin_ApplyStatic / ApplyWraps / SkipBlock (with a cursor): the static streams aligned (B +
// 4; the cursor aligned to 2 before them), the context's argument slot set to &stream B; per active channel the
// cursor on by 0x1a and stream B by one; stream A 0x14 per channel. The group
void NAL_Packed16EntropyIKSpin_SkipStatic_00083A30(X86Context& c) {
    Push(c, c.ebx);  // 00083A30 push ebx
    Push(c, c.esi);  // 00083A31 push esi
    c.esi = R32(c.esp + 0xCu);  // 00083A32 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 00083A36 mov eax, [esi+0x0C]
    c.ecx = R32(c.eax);  // 00083A39 mov ecx, [eax]
    c.ebx = R32(c.esi + 0x8u);  // 00083A3B mov ebx, [esi+0x08]
    c.ecx = c.ecx + 0x3u;  // 00083A3E add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00083A41 and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 00083A44 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00083A47 mov [eax], ecx
    c.edx = R32(c.ebx);  // 00083A49 mov edx, [ebx]
    c.edx = c.edx + 0x3u;  // 00083A4B add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00083A4E and edx, 0xFFFFFFFC
    W32(c.ebx, c.edx);  // 00083A51 mov [ebx], edx
    W32(c.esp + 0xCu, c.eax);  // 00083A53 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x4u);  // 00083A57 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083A5A mov ecx, [eax+0x28]
    Push(c, c.edi);  // 00083A5D push edi
    c.edi = 0u;  // 00083A5E xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_00083A9E;  // 00083A62 jle 0x00083A9E
    Push(c, c.ebp);  // 00083A64 push ebp
loc_00083A65:
    c.ecx = R32(c.eax + 0x24u);  // 00083A65 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 00083A68 add ecx, edi
    c.eax = c.ecx;  // 00083A6A mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00083A6C cdq
    c.edx = c.edx & 0x1Fu;  // 00083A6D and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00083A70 add eax, edx
    c.edx = R32(c.esi);  // 00083A72 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00083A74 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00083A77 and ecx, 0x1F
    c.ebp = 0x1u;  // 00083A7A mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00083A7F shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00083A81 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00083A87 jz 0x00083A8F
        c.eax = R32(c.esp + 0x14u);  // 00083A89 mov eax, [esp+0x14]
        W32(c.eax, R32(c.eax) + 1u);  // 00083A8D inc [eax]
    }
    W32(c.ebx, R32(c.ebx) + 0x14u);  // 00083A8F add dword ptr [ebx], 0x14
    c.eax = R32(c.esi + 0x4u);  // 00083A92 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083A95 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 00083A98 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00083A65;  // 00083A9B jl 0x00083A65
    c.ebp = Pop(c);  // 00083A9D pop ebp
loc_00083A9E:
    c.edi = Pop(c);  // 00083A9E pop edi
    c.esi = Pop(c);  // 00083A9F pop esi
    c.ebx = Pop(c);  // 00083AA0 pop ebx
    return Ret(c, 0x10);  // 00083AA1 ret 0x10
}

// Func_00083AB0 (00083AB0)
void Func_00083AB0(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00083AB0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 00083AB4 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00083AB8 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00083ABC push eax
    c.eax = R32(c.esp + 0x10u);  // 00083ABD mov eax, [esp+0x10]
    Push(c, c.ecx);  // 00083AC1 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00083AC2 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 00083AC6 push edx
    c.edx = R32(c.esp + 0x10u);  // 00083AC7 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00083ACB push eax
    Push(c, c.ecx);  // 00083ACC push ecx
    Push(c, c.edx);  // 00083ACD push edx
    CallAt(c, 0x00083AE0, 0x00083AD3);  // 00083ACE call 0x00083AE0
    c.esp = c.esp + 0x18u;  // 00083AD3 add esp, 0x18
    return Ret(c, 0x18);  // 00083AD6 ret 0x18
}

// NAL_Packed16EntropyIKSpin_SkipStatic_00083AE0 (00083AE0)
// NAL_Packed16EntropyIKSpin_ApplyStatic / ApplyWraps / SkipBlock (with a cursor): the static streams aligned (B +
// 4; the cursor aligned to 2 before them), the context's argument slot set to &stream B; per active channel the
// cursor on by 0x1a and stream B by one; stream A 0x14 per channel. The group
void NAL_Packed16EntropyIKSpin_SkipStatic_00083AE0(X86Context& c) {
    Push(c, c.ebx);  // 00083AE0 push ebx
    Push(c, c.esi);  // 00083AE1 push esi
    c.esi = R32(c.esp + 0xCu);  // 00083AE2 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 00083AE6 mov eax, [esi+0x0C]
    c.ecx = R32(c.eax);  // 00083AE9 mov ecx, [eax]
    c.ebx = R32(c.esi + 0x8u);  // 00083AEB mov ebx, [esi+0x08]
    c.ecx = c.ecx + 0x3u;  // 00083AEE add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00083AF1 and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 00083AF4 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00083AF7 mov [eax], ecx
    c.edx = R32(c.ebx);  // 00083AF9 mov edx, [ebx]
    c.edx = c.edx + 0x3u;  // 00083AFB add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00083AFE and edx, 0xFFFFFFFC
    W32(c.ebx, c.edx);  // 00083B01 mov [ebx], edx
    W32(c.esp + 0xCu, c.eax);  // 00083B03 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x4u);  // 00083B07 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083B0A mov ecx, [eax+0x28]
    Push(c, c.edi);  // 00083B0D push edi
    c.edi = 0u;  // 00083B0E xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_00083B4E;  // 00083B12 jle 0x00083B4E
    Push(c, c.ebp);  // 00083B14 push ebp
loc_00083B15:
    c.ecx = R32(c.eax + 0x24u);  // 00083B15 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 00083B18 add ecx, edi
    c.eax = c.ecx;  // 00083B1A mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00083B1C cdq
    c.edx = c.edx & 0x1Fu;  // 00083B1D and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00083B20 add eax, edx
    c.edx = R32(c.esi);  // 00083B22 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00083B24 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00083B27 and ecx, 0x1F
    c.ebp = 0x1u;  // 00083B2A mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00083B2F shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00083B31 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00083B37 jz 0x00083B3F
        c.eax = R32(c.esp + 0x14u);  // 00083B39 mov eax, [esp+0x14]
        W32(c.eax, R32(c.eax) + 1u);  // 00083B3D inc [eax]
    }
    W32(c.ebx, R32(c.ebx) + 0x14u);  // 00083B3F add dword ptr [ebx], 0x14
    c.eax = R32(c.esi + 0x4u);  // 00083B42 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083B45 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 00083B48 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00083B15;  // 00083B4B jl 0x00083B15
    c.ebp = Pop(c);  // 00083B4D pop ebp
loc_00083B4E:
    c.edi = Pop(c);  // 00083B4E pop edi
    c.esi = Pop(c);  // 00083B4F pop esi
    c.ebx = Pop(c);  // 00083B50 pop ebx
    return Ret(c);  // 00083B51 ret
}

// AlignAndStep_00083B60 (00083B60)
// a cursor (in its slot) aligned up to `align`, then moved by `step` for each of the group's channels (+0x28, read
// again each time). The slot
void AlignAndStep_00083B60(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00083B60 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 00083B64 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 00083B66 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0xFu;  // 00083B6A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00083B6D and ecx, 0xFFFFFFF0
    W32(c.eax, c.ecx);  // 00083B70 mov [eax], ecx
    Push(c, c.esi);  // 00083B72 push esi
    c.esi = R32(c.edx + 0x28u);  // 00083B73 mov esi, [edx+0x28]
    c.ecx = 0u;  // 00083B76 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_00083B8B;  // 00083B7A jle 0x00083B8B
    // 00083B7C lea esp, [esp] (filler)
loc_00083B80:
    W32(c.eax, R32(c.eax) + 0x50u);  // 00083B80 add dword ptr [eax], 0x50
    c.esi = R32(c.edx + 0x28u);  // 00083B83 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 00083B86 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_00083B80;  // 00083B89 jl 0x00083B80
loc_00083B8B:
    c.esi = Pop(c);  // 00083B8B pop esi
    return Ret(c, 0x8);  // 00083B8C ret 0x08
}

// Func_00083B90 (00083B90)
void Func_00083B90(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00083B90 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 00083B94 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00083B98 mov edx, [esp+0x04]
    Push(c, c.eax);  // 00083B9C push eax
    Push(c, c.ecx);  // 00083B9D push ecx
    Push(c, c.edx);  // 00083B9E push edx
    CallAt(c, 0x00083BB0, 0x00083BA4);  // 00083B9F call 0x00083BB0
    c.esp = c.esp + 0xCu;  // 00083BA4 add esp, 0x0C
    return Ret(c, 0xC);  // 00083BA7 ret 0x0C
}

// NAL_CopyChannelState (00083BB0)
// a channel state copy: the destination cursor (dst_slot) and then the source cursor (src_slot) aligned up to
// `align`, the group's (+0x28) channels times `size` bytes copied (dwords, then the rest), both cursors moved past
// them. The byte count
void NAL_CopyChannelState(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00083BB0 mov edx, [esp+0x08]
    c.eax = R32(c.edx);  // 00083BB4 mov eax, [edx]
    c.ecx = R32(c.esp + 0x4u);  // 00083BB6 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 00083BBA push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00083BBB mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00083BBF push ebp
    Push(c, c.esi);  // 00083BC0 push esi
    c.eax = c.eax + 0xFu;  // 00083BC1 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00083BC4 and eax, 0xFFFFFFF0
    W32(c.edx, c.eax);  // 00083BC7 mov [edx], eax
    c.esi = R32(c.ebx);  // 00083BC9 mov esi, [ebx]
    c.esi = c.esi + 0xFu;  // 00083BCB add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 00083BCE and esi, 0xFFFFFFF0
    W32(c.ebx, c.esi);  // 00083BD1 mov [ebx], esi
    c.eax = R32(c.ecx + 0x28u);  // 00083BD3 mov eax, [ecx+0x28]
    c.eax = c.eax + c.eax * 4;  // 00083BD6 lea eax, [eax+eax*4]
    c.eax = c.eax << 4u;  // 00083BD9 shl eax, 0x04
    Push(c, c.edi);  // 00083BDC push edi
    c.edi = R32(c.edx);  // 00083BDD mov edi, [edx]
    c.ecx = c.eax;  // 00083BDF mov ecx, eax
    c.ebp = c.ecx;  // 00083BE1 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00083BE3 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00083BE6 rep movsd
    c.ecx = c.ebp;  // 00083BE8 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00083BEA and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00083BED rep movsb
    W32(c.edx, R32(c.edx) + c.eax);  // 00083BEF add [edx], eax
    c.ecx = R32(c.ebx);  // 00083BF1 mov ecx, [ebx]
    c.edi = Pop(c);  // 00083BF3 pop edi
    c.esi = Pop(c);  // 00083BF4 pop esi
    c.ecx = c.ecx + c.eax;  // 00083BF5 add ecx, eax
    c.ebp = Pop(c);  // 00083BF7 pop ebp
    W32(c.ebx, c.ecx);  // 00083BF8 mov [ebx], ecx
    c.ebx = Pop(c);  // 00083BFA pop ebx
    return Ret(c);  // 00083BFB ret
}

// Func_00083CE0 (00083CE0)
void Func_00083CE0(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00083CE0 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx);  // 00083CE4 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 00083CE6 mov edx, [esp+0x04]
    c.eax = c.eax + 0xFu;  // 00083CEA add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00083CED and eax, 0xFFFFFFF0
    W32(c.ecx, c.eax);  // 00083CF0 mov [ecx], eax
    c.edx = R32(c.edx + 0x28u);  // 00083CF2 mov edx, [edx+0x28]
    c.edx = c.edx + c.edx * 4;  // 00083CF5 lea edx, [edx+edx*4]
    c.edx = c.edx << 4u;  // 00083CF8 shl edx, 0x04
    c.edx = c.edx + c.eax;  // 00083CFB add edx, eax
    W32(c.ecx, c.edx);  // 00083CFD mov [ecx], edx
    return Ret(c, 0x8);  // 00083CFF ret 0x08
}

// NAL_EntropyQuat_BeginBlock (000842E0)
// NAL_EntropyQuat_BeginBlock: the readers' cursor aligned to 16, the static streams aligned (B + 4, its first float
// the scale); per active channel the byte-length-prefixed stream given to the reader at the cursor (when not null:
// NAL_QuatReader_Init with frames, stream A's value times B's scale, the data and 0), the stream moved past it and
// the cursor on by 0x40; stream A 4 per channel. The channel index at `counter`. The group
void NAL_EntropyQuat_BeginBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000842E0 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 000842E1 mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx);  // 000842E5 mov edx, [ecx]
    c.edx = c.edx + 0xFu;  // 000842E7 add edx, 0x0F
    Push(c, c.ebx);  // 000842EA push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000842EB mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 000842EF mov eax, [ebx+0x0C]
    Push(c, c.ebp);  // 000842F2 push ebp
    c.edx = c.edx & 0xFFFFFFF0u;  // 000842F3 and edx, 0xFFFFFFF0
    Push(c, c.esi);  // 000842F6 push esi
    c.esi = R32(c.ebx + 0x8u);  // 000842F7 mov esi, [ebx+0x08]
    W32(c.ecx, c.edx);  // 000842FA mov [ecx], edx
    c.ebp = R32(c.eax);  // 000842FC mov ebp, [eax]
    c.ebp = c.ebp + 0x3u;  // 000842FE add ebp, 0x03
    c.ebp = c.ebp & 0xFFFFFFFCu;  // 00084301 and ebp, 0xFFFFFFFC
    c.ecx = c.ebp + 0x4u;  // 00084304 lea ecx, [ebp+0x04]
    W32(c.eax, c.ecx);  // 00084307 mov [eax], ecx
    c.edx = R32(c.esi);  // 00084309 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0008430B add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0008430E and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 00084311 mov [esi], edx
    c.eax = R32(c.ebx + 0x4u);  // 00084313 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00084316 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00084319 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0xCu, c.edx);  // 0008431D mov [esp+0x0C], edx
    if (int32_t(ua) <= 0) goto loc_000843B6;  // 00084321 jle 0x000843B6
    Push(c, c.edi);  // 00084327 push edi
    c.edi = R32(c.esp + 0x20u);  // 00084328 mov edi, [esp+0x20]
    // 0008432C lea esp, [esp] (filler)
loc_00084330:
    c.ecx = R32(c.eax + 0x24u);  // 00084330 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00084333 add ecx, edx
    c.eax = c.ecx;  // 00084335 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00084337 cdq
    c.edx = c.edx & 0x1Fu;  // 00084338 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008433B add eax, edx
    c.edx = R32(c.ebx);  // 0008433D mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0008433F mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00084342 and ecx, 0x1F
    c.ebx = 0x1u;  // 00084345 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0008434A shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008434C sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) != 0) {  // 00084352 jz 0x00084393
        c.eax = R32(c.esp + 0x1Cu);  // 00084354 mov eax, [esp+0x1C]
        c.ecx = R32(c.eax);  // 00084358 mov ecx, [eax]
        c.eax = R32(c.edi);  // 0008435A mov eax, [edi]
        SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 0008435C mov bl, byte ptr [eax]
        c.edx = R32(c.esi);  // 0008435E mov edx, [esi]
        c.eax = c.eax + 1u;  // 00084360 inc eax
        ua = c.ecx;
        W32(c.edi, c.eax);  // 00084363 mov [edi], eax
        if (ua != 0) {  // 00084365 jz 0x00084383
            LoadSS(c, 0, R32(c.edx));  // 00084367 movss xmm0, dword ptr [edx]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp));  // 0008436B mulss xmm0, [ebp]
            c.edx = R32(c.esp + 0x24u);  // 00084370 mov edx, [esp+0x24]
            Push(c, 0x0u);  // 00084374 push 0x00
            Push(c, c.eax);  // 00084376 push eax
            Push(c, c.ecx);  // 00084377 push ecx
            W32(c.esp, c.xmm[0].u[0]);  // 00084378 movss [esp], xmm0
            Push(c, c.edx);  // 0008437D push edx
            CallAt(c, 0x000843C0, 0x00084383);  // 0008437E call 0x000843C0
        }
        c.edx = R32(c.edi);  // 00084383 mov edx, [edi]
        c.eax = (c.ebx & 0xFF);  // 00084385 movzx eax, bl
        c.edx = c.edx + c.eax;  // 00084388 add edx, eax
        c.eax = R32(c.esp + 0x1Cu);  // 0008438A mov eax, [esp+0x1C]
        W32(c.edi, c.edx);  // 0008438E mov [edi], edx
        W32(c.eax, R32(c.eax) + 0x40u);  // 00084390 add dword ptr [eax], 0x40
    }
    c.eax = R32(c.esi);  // 00084393 mov eax, [esi]
    c.ebx = R32(c.esp + 0x18u);  // 00084395 mov ebx, [esp+0x18]
    c.edx = R32(c.esp + 0x10u);  // 00084399 mov edx, [esp+0x10]
    c.eax = c.eax + 0x4u;  // 0008439D add eax, 0x04
    W32(c.esi, c.eax);  // 000843A0 mov [esi], eax
    c.eax = R32(c.ebx + 0x4u);  // 000843A2 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000843A5 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 000843A8 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 000843AB mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00084330;  // 000843AF jl 0x00084330
    c.edi = Pop(c);  // 000843B5 pop edi
loc_000843B6:
    c.esi = Pop(c);  // 000843B6 pop esi
    c.ebp = Pop(c);  // 000843B7 pop ebp
    c.ebx = Pop(c);  // 000843B8 pop ebx
    c.ecx = Pop(c);  // 000843B9 pop ecx
    return Ret(c, 0x10);  // 000843BA ret 0x10
}

// NAL_EntropyFloat1_DecodeFrames (000848A0)
// NAL_EntropyFloat1_DecodeFrames / NAL_EntropyQuat_DecodeFrames: the readers' and dst cursors aligned to 4 (16), the static streams aligned (B + 4,
// its first float the scale); per active channel `count` floats decoded by the reader at the readers' cursor
// (`decoder`, NAL_EntropyReader_DecodeFloats or NAL_QuatReader_DecodeFloatFrames, scaled by stream A's value times
// B's scale) to dst, `stride` apart, the readers' and dst cursors on; stream A 4 per channel. The channel index in the readers' argument slot. The group
void NAL_EntropyFloat1_DecodeFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000848A0 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000848A1 mov ebx, [esp+0x10]
    c.ecx = R32(c.ebx);  // 000848A5 mov ecx, [ebx]
    Push(c, c.ebp);  // 000848A7 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 000848A8 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 000848AC mov eax, [ebp+0x0C]
    c.ecx = c.ecx + 0xFu;  // 000848AF add ecx, 0x0F
    Push(c, c.esi);  // 000848B2 push esi
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000848B3 and ecx, 0xFFFFFFF0
    Push(c, c.edi);  // 000848B6 push edi
    c.edi = R32(c.ebp + 0x8u);  // 000848B7 mov edi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 000848BA mov [ebx], ecx
    c.ecx = R32(c.esp + 0x18u);  // 000848BC mov ecx, [esp+0x18]
    c.edx = R32(c.ecx);  // 000848C0 mov edx, [ecx]
    c.edx = c.edx + 0xFu;  // 000848C2 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 000848C5 and edx, 0xFFFFFFF0
    W32(c.ecx, c.edx);  // 000848C8 mov [ecx], edx
    c.esi = R32(c.eax);  // 000848CA mov esi, [eax]
    c.esi = c.esi + 0x3u;  // 000848CC add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 000848CF and esi, 0xFFFFFFFC
    c.ecx = c.esi + 0x4u;  // 000848D2 lea ecx, [esi+0x04]
    W32(c.eax, c.ecx);  // 000848D5 mov [eax], ecx
    c.edx = R32(c.edi);  // 000848D7 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 000848D9 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000848DC and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 000848DF mov [edi], edx
    c.eax = R32(c.ebp + 0x4u);  // 000848E1 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000848E4 mov ecx, [eax+0x28]
    c.edx = 0u;  // 000848E7 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 000848EB mov [esp+0x1C], edx
    if (int32_t(ua) <= 0) goto loc_00084964;  // 000848EF jle 0x00084964
loc_000848F1:
    c.ecx = R32(c.eax + 0x24u);  // 000848F1 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 000848F4 add ecx, edx
    c.eax = c.ecx;  // 000848F6 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000848F8 cdq
    c.edx = c.edx & 0x1Fu;  // 000848F9 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000848FC add eax, edx
    c.edx = R32(c.ebp);  // 000848FE mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00084901 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00084904 and ecx, 0x1F
    c.ebp = 0x1u;  // 00084907 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008490C shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008490E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00084914 jz 0x00084946
        c.eax = R32(c.edi);  // 00084916 mov eax, [edi]
        LoadSS(c, 0, R32(c.eax));  // 00084918 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0008491C mulss xmm0, [esi]
        c.edx = R32(c.esp + 0x2Cu);  // 00084920 mov edx, [esp+0x2C]
        c.ebp = R32(c.esp + 0x18u);  // 00084924 mov ebp, [esp+0x18]
        c.eax = R32(c.ebp);  // 00084928 mov eax, [ebp]
        Push(c, c.ecx);  // 0008492B push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0008492C mov ecx, [esp+0x2C]
        W32(c.esp, c.xmm[0].u[0]);  // 00084930 movss [esp], xmm0
        Push(c, c.ecx);  // 00084935 push ecx
        c.ecx = R32(c.ebx);  // 00084936 mov ecx, [ebx]
        Push(c, c.edx);  // 00084938 push edx
        Push(c, c.eax);  // 00084939 push eax
        CallAt(c, 0x00084970, 0x0008493F);  // 0008493A call 0x00084970
        W32(c.ebx, R32(c.ebx) + 0x40u);  // 0008493F add dword ptr [ebx], 0x40
        W32(c.ebp, R32(c.ebp) + 0x10u);  // 00084942 add dword ptr [ebp], 0x10
    }
    c.eax = R32(c.edi);  // 00084946 mov eax, [edi]
    c.ebp = R32(c.esp + 0x14u);  // 00084948 mov ebp, [esp+0x14]
    c.edx = R32(c.esp + 0x1Cu);  // 0008494C mov edx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 00084950 add eax, 0x04
    W32(c.edi, c.eax);  // 00084953 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00084955 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00084958 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0008495B inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 0008495E mov [esp+0x1C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000848F1;  // 00084962 jl 0x000848F1
loc_00084964:
    c.edi = Pop(c);  // 00084964 pop edi
    c.esi = Pop(c);  // 00084965 pop esi
    c.ebp = Pop(c);  // 00084966 pop ebp
    c.ebx = Pop(c);  // 00084967 pop ebx
    return Ret(c, 0x1C);  // 00084968 ret 0x1C
}

// NAL_Packed8Quat_Evaluate (00084F30)
// NAL_Packed8Quat_Evaluate / NAL_Packed16Quat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets; `esp`
// the entry esp): the cursor aligned to `align` (1: not at all), the static streams aligned (B + 4); for each channel with an offset (>= 0) the cached three bytes at the cursor (active:
// `decoder`, Byte3_ToQuat or Short4_ToQuat, into the game's frame, 16 aligned, 0x10 below the saved ebp, the
// cursor on by `step`) or the default
// quaternion at that offset copied to the pose at it; an active channel without one only moves the cursor; stream A
// 4 per channel. The group
void NAL_Packed8Quat_Evaluate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00084F30 push ebp
    c.ebp = c.esp;  // 00084F31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00084F33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00084F36 sub esp, 0x24
    Push(c, c.ebx);  // 00084F39 push ebx
    Push(c, c.esi);  // 00084F3A push esi
    c.esi = R32(c.ebp + 0x8u);  // 00084F3B mov esi, [ebp+0x08]
    c.ecx = R32(c.esi + 0xCu);  // 00084F3E mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 00084F41 mov edx, [ecx]
    c.eax = R32(c.esi + 0x8u);  // 00084F43 mov eax, [esi+0x08]
    c.edx = c.edx + 0x3u;  // 00084F46 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00084F49 and edx, 0xFFFFFFFC
    c.edx = c.edx + 0x4u;  // 00084F4C add edx, 0x04
    W32(c.ecx, c.edx);  // 00084F4F mov [ecx], edx
    c.ecx = R32(c.eax);  // 00084F51 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 00084F53 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00084F56 and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 00084F59 mov [eax], ecx
    W32(c.esp + 0x18u, c.eax);  // 00084F5B mov [esp+0x18], eax
    c.eax = R32(c.esi + 0x4u);  // 00084F5F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00084F62 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00084F65 xor edx, edx
    ua = c.ecx;
    Push(c, c.edi);  // 00084F69 push edi
    W32(c.esp + 0x14u, c.edx);  // 00084F6A mov [esp+0x14], edx
    if (int32_t(ua) <= 0) goto loc_00085050;  // 00084F6E jle 0x00085050
    c.ebx = R32(c.ebp + 0x10u);  // 00084F74 mov ebx, [ebp+0x10]
loc_00084F77:
    c.eax = R32(c.eax + 0x24u);  // 00084F77 mov eax, [eax+0x24]
    c.edi = R32(c.ebp + 0x18u);  // 00084F7A mov edi, [ebp+0x18]
    c.ecx = c.eax + c.edx * 1;  // 00084F7D lea ecx, [eax+edx*1]
    if (int32_t(R32(c.edi + c.ecx * 4)) >= int32_t(0x0u)) {  // 00084F84 jl 0x0008500C
        c.ecx = R32(c.esi + 0x4u);  // 00084F8A mov ecx, [esi+0x04]
        c.eax = R32(c.ecx + 0x24u);  // 00084F8D mov eax, [ecx+0x24]
        c.ecx = c.eax + c.edx * 1;  // 00084F90 lea ecx, [eax+edx*1]
        c.eax = R32(c.edi + c.ecx * 4);  // 00084F93 mov eax, [edi+ecx*4]
        c.edx = R32(c.ebp + 0x14u);  // 00084F96 mov edx, [ebp+0x14]
        c.edx = c.edx + c.eax;  // 00084F99 add edx, eax
        W32(c.esp + 0x18u, c.edx);  // 00084F9B mov [esp+0x18], edx
        c.edx = R32(c.ebp + 0xCu);  // 00084F9F mov edx, [ebp+0x0C]
        c.edi = c.eax + c.edx * 1;  // 00084FA2 lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 00084FA5 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00084FA7 cdq
        c.edx = c.edx & 0x1Fu;  // 00084FA8 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 00084FAB add eax, edx
        c.edx = R32(c.esi);  // 00084FAD mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 00084FAF mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 00084FB2 and ecx, 0x1F
        c.ebx = 0x1u;  // 00084FB5 mov ebx, 0x01
        c.ebx = c.ebx << (c.ecx & 31);  // 00084FBA shl ebx, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00084FBC sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebx;
        c.ebx = R32(c.ebp + 0x10u);  // 00084FC2 mov ebx, [ebp+0x10]
        if ((ua & ub) != 0) {  // 00084FC5 jz 0x00084FF0
            c.ecx = R32(c.ebx);  // 00084FC7 mov ecx, [ebx]
            c.eax = c.esp + 0x20u;  // 00084FC9 lea eax, [esp+0x20]
            Push(c, c.eax);  // 00084FCD push eax
            CallAt(c, 0x00085060, 0x00084FD3);  // 00084FCE call 0x00085060
            c.ecx = R32(c.esp + 0x20u);  // 00084FD3 mov ecx, [esp+0x20]
            c.edx = R32(c.esp + 0x24u);  // 00084FD7 mov edx, [esp+0x24]
            c.eax = R32(c.esp + 0x28u);  // 00084FDB mov eax, [esp+0x28]
            W32(c.edi, c.ecx);  // 00084FDF mov [edi], ecx
            c.ecx = R32(c.esp + 0x2Cu);  // 00084FE1 mov ecx, [esp+0x2C]
            W32(c.edi + 0x4u, c.edx);  // 00084FE5 mov [edi+0x04], edx
            W32(c.edi + 0x8u, c.eax);  // 00084FE8 mov [edi+0x08], eax
            W32(c.edi + 0xCu, c.ecx);  // 00084FEB mov [edi+0x0C], ecx
            goto loc_0008502B;  // 00084FEE jmp 0x0008502B
        }
        c.eax = R32(c.esp + 0x18u);  // 00084FF0 mov eax, [esp+0x18]
        c.edx = R32(c.eax);  // 00084FF4 mov edx, [eax]
        W32(c.edi, c.edx);  // 00084FF6 mov [edi], edx
        c.ecx = R32(c.eax + 0x4u);  // 00084FF8 mov ecx, [eax+0x04]
        W32(c.edi + 0x4u, c.ecx);  // 00084FFB mov [edi+0x04], ecx
        c.edx = R32(c.eax + 0x8u);  // 00084FFE mov edx, [eax+0x08]
        W32(c.edi + 0x8u, c.edx);  // 00085001 mov [edi+0x08], edx
        c.eax = R32(c.eax + 0xCu);  // 00085004 mov eax, [eax+0x0C]
        W32(c.edi + 0xCu, c.eax);  // 00085007 mov [edi+0x0C], eax
        goto loc_0008502E;  // 0008500A jmp 0x0008502E
    }
    c.eax = c.ecx;  // 0008500C mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008500E cdq
    c.edx = c.edx & 0x1Fu;  // 0008500F and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00085012 add eax, edx
    c.edx = R32(c.esi);  // 00085014 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00085016 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00085019 and ecx, 0x1F
    c.edi = 0x1u;  // 0008501C mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00085021 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00085023 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_0008502E;  // 00085029 jz 0x0008502E
loc_0008502B:
    W32(c.ebx, R32(c.ebx) + 0x3u);  // 0008502B add dword ptr [ebx], 0x03
loc_0008502E:
    c.eax = R32(c.esp + 0x1Cu);  // 0008502E mov eax, [esp+0x1C]
    c.ecx = R32(c.eax);  // 00085032 mov ecx, [eax]
    c.edx = R32(c.esp + 0x14u);  // 00085034 mov edx, [esp+0x14]
    c.ecx = c.ecx + 0x4u;  // 00085038 add ecx, 0x04
    W32(c.eax, c.ecx);  // 0008503B mov [eax], ecx
    c.eax = R32(c.esi + 0x4u);  // 0008503D mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00085040 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00085043 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 00085046 mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00084F77;  // 0008504A jl 0x00084F77
loc_00085050:
    c.edi = Pop(c);  // 00085050 pop edi
    c.esi = Pop(c);  // 00085051 pop esi
    c.ebx = Pop(c);  // 00085052 pop ebx
    c.esp = c.ebp;  // 00085053 mov esp, ebp
    c.ebp = Pop(c);  // 00085055 pop ebp
    return Ret(c, 0x14);  // 00085056 ret 0x14
}

// Byte3_ToQuat (00085060)
// Byte3_ToQuat: x, y, z = the signed bytes (ecx) times [0x0083ec60], w = sqrt(|[0x007c2190] - x*x - y*y - z*z|)
// (exactly 1 when that is [0x007c2160]: the value itself, else through 1/sqrt and one Newton step with [0x007c2140]
// and [0x007c2150]), written aligned to out; `frame` is the game's 16-aligned frame (two vectors). xmm0-xmm4 as the
// game leaves them
void Byte3_ToQuat(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00085060 push ebp
    c.ebp = c.esp;  // 00085061 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00085063 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 00085066 sub esp, 0x20
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 00085069 movsx eax, byte ptr [ecx]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x2u)))));  // 0008506C movsx edx, byte ptr [ecx+0x02]
    LoadSS(c, 0, R32(0x83EC60u));  // 00085070 movss xmm0, dword ptr [0x0083EC60]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00085078 cvtsi2ss xmm1, eax
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x1u)))));  // 0008507C movsx eax, byte ptr [ecx+0x01]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00085080 shufps xmm0, xmm0, 0x00
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 00085084 cvtsi2ss xmm2, edx
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00085088 movss [esp+0x08], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0008508E movss [esp+0x0C], xmm1
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00085094 cvtsi2ss xmm2, eax
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00085098 movss [esp+0x04], xmm2
    W32(c.esp, c.xmm[1].u[0]);  // 0008509E movss [esp], xmm1
    c.xmm[1] = M128(c.esp);  // 000850A3 movaps xmm1, [esp]
    MulPs(c.xmm[1], c.xmm[0]);  // 000850A7 mulps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000850AA movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000850AD mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000850B0 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000850B3 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000850B7 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000850BA shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000850BE addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000850C2 addss xmm0, xmm2
    c.xmm[2] = M128(0x7C2190u);  // 000850C6 movaps xmm2, [0x007C2190]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000850CD subss xmm2, xmm0
    c.xmm[0] = M128(0x7C2100u);  // 000850D1 movaps xmm0, [0x007C2100]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 000850D8 andnps xmm0, xmm2
    c.xmm[2] = M128(0x7C2160u);  // 000850DB movaps xmm2, [0x007C2160]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp) = c.xmm[0];  // 000850E5 movaps [esp], xmm0
    if (!((fa < fb || fa > fb))) {  // 000850E9 jnz 0x00085111
        c.ecx = R32(c.esp);  // 000850EB mov ecx, [esp]
        c.edx = R32(c.esp + 0x4u);  // 000850EE mov edx, [esp+0x04]
        c.eax = R32(c.esp + 0x8u);  // 000850F2 mov eax, [esp+0x08]
        W32(c.esp + 0x10u, c.ecx);  // 000850F6 mov [esp+0x10], ecx
        c.ecx = R32(c.esp + 0xCu);  // 000850FA mov ecx, [esp+0x0C]
        W32(c.esp + 0x14u, c.edx);  // 000850FE mov [esp+0x14], edx
        W32(c.esp + 0x18u, c.eax);  // 00085102 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.ecx);  // 00085106 mov [esp+0x1C], ecx
        c.xmm[0] = M128(c.esp + 0x10u);  // 0008510A movaps xmm0, [esp+0x10]
        goto loc_0008514D;  // 0008510F jmp 0x0008514D
    }
    c.xmm[3] = M128(0x7C2150u);  // 00085111 movaps xmm3, [0x007C2150]
    M128(c.esp + 0x10u) = c.xmm[0];  // 00085118 movaps [esp+0x10], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 0008511D rsqrtss xmm2, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00085121 movss [esp+0x10], xmm2
    c.xmm[2] = M128(c.esp + 0x10u);  // 00085127 movaps xmm2, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0008512C mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 00085130 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00085133 mulss xmm4, xmm2
    c.xmm[2] = M128(0x7C2140u);  // 00085137 movaps xmm2, [0x007C2140]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 0008513E subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00085142 mulss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 00085146 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00085149 mulss xmm0, xmm3
loc_0008514D:
    c.eax = R32(c.ebp + 0x8u);  // 0008514D mov eax, [ebp+0x08]
    c.xmm[2] = c.xmm[1];  // 00085150 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[0], 0x02u);  // 00085153 shufps xmm2, xmm0, 0x02
    c.xmm[0] = c.xmm[1];  // 00085157 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0x10u);  // 0008515A shufps xmm0, xmm1, 0x10
    ShufPs(c.xmm[0], c.xmm[2], 0x88u);  // 0008515E shufps xmm0, xmm2, 0x88
    M128(c.eax) = c.xmm[0];  // 00085162 movaps [eax], xmm0
    c.esp = c.ebp;  // 00085165 mov esp, ebp
    c.ebp = Pop(c);  // 00085167 pop ebp
    return Ret(c, 0x4);  // 00085168 ret 0x04
}

// NAL_EntropyPosOri_BeginBlock (00085170)
// NAL_EntropyPosOri_BeginBlock / NAL_EntropyTrajPosOri_BeginBlock / NAL_Packed16EntropyIKSpin_BeginBlock: the
// readers' cursor aligned to 16, the static streams aligned (B + 4, stream A's old cursor kept, then B aligned to
// `b_align`); per active channel the class's BeginChannel (the readers at the cursor, stream, frames, A's old cursor,
// B's aligned start, A, B), the cursor on by `step` and B by `b_step`; stream A `a_step` per channel. The channel
// index at `counter`. The group
void NAL_EntropyPosOri_BeginBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00085170 sub esp, 0x08
    Push(c, c.ebx);  // 00085173 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00085174 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 00085178 mov ecx, [ebx]
    c.ecx = c.ecx + 0xFu;  // 0008517A add ecx, 0x0F
    Push(c, c.ebp);  // 0008517D push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008517E mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 00085182 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00085185 and ecx, 0xFFFFFFF0
    Push(c, c.esi);  // 00085188 push esi
    c.esi = R32(c.ebp + 0x8u);  // 00085189 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 0008518C mov [ebx], ecx
    Push(c, c.edi);  // 0008518E push edi
    c.edi = R32(c.eax);  // 0008518F mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 00085191 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00085194 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 00085197 mov [eax], edi
    c.edx = R32(c.esi);  // 00085199 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 0008519B mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 0008519F lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 000851A2 mov [eax], ecx
    c.edx = R32(c.esi);  // 000851A4 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 000851A6 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000851A9 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 000851AC mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 000851AE mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 000851B2 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000851B5 mov ecx, [eax+0x28]
    c.edx = 0u;  // 000851B8 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 000851BC mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_00085231;  // 000851C0 jle 0x00085231
loc_000851C2:
    c.ecx = R32(c.eax + 0x24u);  // 000851C2 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 000851C5 add ecx, edx
    c.eax = c.ecx;  // 000851C7 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000851C9 cdq
    c.edx = c.edx & 0x1Fu;  // 000851CA and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000851CD add eax, edx
    c.edx = R32(c.ebp);  // 000851CF mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 000851D2 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000851D5 and ecx, 0x1F
    c.ebp = 0x1u;  // 000851D8 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000851DD shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000851DF sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000851E5 jz 0x00085213
        c.eax = R32(c.esp + 0x10u);  // 000851E7 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 000851EB mov ecx, [eax]
        c.edx = R32(c.esi);  // 000851ED mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 000851EF mov eax, [esp+0x14]
        Push(c, c.ecx);  // 000851F3 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 000851F4 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 000851F8 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 000851F9 mov edx, [esp+0x2C]
        Push(c, c.edi);  // 000851FD push edi
        Push(c, c.eax);  // 000851FE push eax
        c.eax = R32(c.ebx);  // 000851FF mov eax, [ebx]
        Push(c, c.ecx);  // 00085201 push ecx
        Push(c, c.edx);  // 00085202 push edx
        Push(c, c.eax);  // 00085203 push eax
        CallAt(c, 0x000856E0, 0x00085209);  // 00085204 call 0x000856E0
        c.eax = R32(c.ebx);  // 00085209 mov eax, [ebx]
        c.esp = c.esp + 0x1Cu;  // 0008520B add esp, 0x1C
        c.eax = c.eax + 0x70u;  // 0008520E add eax, 0x70
        W32(c.ebx, c.eax);  // 00085211 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 00085213 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 00085215 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 00085219 mov edx, [esp+0x20]
    c.eax = c.eax + 0x8u;  // 0008521D add eax, 0x08
    W32(c.esi, c.eax);  // 00085220 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00085222 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00085225 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00085228 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0008522B mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000851C2;  // 0008522F jl 0x000851C2
loc_00085231:
    c.edi = Pop(c);  // 00085231 pop edi
    c.esi = Pop(c);  // 00085232 pop esi
    c.ebp = Pop(c);  // 00085233 pop ebp
    c.ebx = Pop(c);  // 00085234 pop ebx
    c.esp = c.esp + 0x8u;  // 00085235 add esp, 0x08
    return Ret(c, 0x10);  // 00085238 ret 0x10
}

// NAL_EntropyPosOri_DecodeFrames (00085240)
// NAL_EntropyPosOri_DecodeFrames: the readers' and dst cursors aligned to 16, the static streams aligned (B + 4, its
// first float the block scale); per active channel the position (dst + 0x10/0x14/0x18) from the entropy readers at
// the readers' cursor + 0x40/0x50/0x60 (NAL_EntropyReader_DecodeFloats, scaled by B's scale times stream A's first
// value) and the quaternion (dst) from the quaternion reader at the cursor (NAL_QuatReader_DecodeFloatFrames, scaled
// by A's second value times B's scale), count values `stride` apart; the readers' cursor on by 0x70 and dst by 0x20;
// stream A 8 per channel. The trajectory one (NAL_EntropyTrajPosOri_DecodeFrames) then aligns B to 16 and moves it
// on by 0x20 per active channel. The group
void NAL_EntropyPosOri_DecodeFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00085240 sub esp, 0x08
    c.ecx = R32(c.esp + 0x14u);  // 00085243 mov ecx, [esp+0x14]
    c.edx = R32(c.ecx);  // 00085247 mov edx, [ecx]
    c.edx = c.edx + 0xFu;  // 00085249 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 0008524C and edx, 0xFFFFFFF0
    Push(c, c.ebx);  // 0008524F push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00085250 mov ebx, [esp+0x10]
    c.eax = R32(c.ebx + 0xCu);  // 00085254 mov eax, [ebx+0x0C]
    Push(c, c.esi);  // 00085257 push esi
    Push(c, c.edi);  // 00085258 push edi
    c.edi = R32(c.ebx + 0x8u);  // 00085259 mov edi, [ebx+0x08]
    W32(c.ecx, c.edx);  // 0008525C mov [ecx], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 0008525E mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 00085262 mov edx, [ecx]
    c.edx = c.edx + 0xFu;  // 00085264 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00085267 and edx, 0xFFFFFFF0
    W32(c.ecx, c.edx);  // 0008526A mov [ecx], edx
    c.esi = R32(c.eax);  // 0008526C mov esi, [eax]
    c.esi = c.esi + 0x3u;  // 0008526E add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 00085271 and esi, 0xFFFFFFFC
    c.ecx = c.esi + 0x4u;  // 00085274 lea ecx, [esi+0x04]
    W32(c.eax, c.ecx);  // 00085277 mov [eax], ecx
    c.edx = R32(c.edi);  // 00085279 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 0008527B add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0008527E and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 00085281 mov [edi], edx
    c.eax = R32(c.ebx + 0x4u);  // 00085283 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00085286 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00085289 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edi);  // 0008528D mov [esp+0x10], edi
    W32(c.esp + 0xCu, c.edx);  // 00085291 mov [esp+0x0C], edx
    if (int32_t(ua) <= 0) goto loc_0008539C;  // 00085295 jle 0x0008539C
    Push(c, c.ebp);  // 0008529B push ebp
    // 0008529C lea esp, [esp] (filler)
loc_000852A0:
    c.ecx = R32(c.eax + 0x24u);  // 000852A0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 000852A3 add ecx, edx
    c.eax = c.ecx;  // 000852A5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000852A7 cdq
    c.edx = c.edx & 0x1Fu;  // 000852A8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000852AB add eax, edx
    c.edx = R32(c.ebx);  // 000852AD mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 000852AF mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000852B2 and ecx, 0x1F
    c.ebp = 0x1u;  // 000852B5 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000852BA shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000852BC sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000852C2 jz 0x0008537D
        c.ecx = R32(c.esp + 0x24u);  // 000852C8 mov ecx, [esp+0x24]
        c.edi = R32(c.edi);  // 000852CC mov edi, [edi]
        c.eax = R32(c.esp + 0x20u);  // 000852CE mov eax, [esp+0x20]
        LoadSS(c, 0, R32(c.esi));  // 000852D2 movss xmm0, dword ptr [esi]
        c.ebx = R32(c.eax);  // 000852D6 mov ebx, [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000852D8 mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x30u);  // 000852DC mov edx, [esp+0x30]
        c.ebp = R32(c.ecx);  // 000852E0 mov ebp, [ecx]
        c.eax = R32(c.esp + 0x34u);  // 000852E2 mov eax, [esp+0x34]
        Push(c, c.ecx);  // 000852E6 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 000852E7 movss [esp], xmm0
        Push(c, c.edx);  // 000852EC push edx
        Push(c, c.eax);  // 000852ED push eax
        c.ecx = c.ebx + 0x10u;  // 000852EE lea ecx, [ebx+0x10]
        Push(c, c.ecx);  // 000852F1 push ecx
        c.ecx = c.ebp + 0x40u;  // 000852F2 lea ecx, [ebp+0x40]
        CallAt(c, 0x0007CB10, 0x000852FA);  // 000852F5 call 0x0007CB10
        LoadSS(c, 0, R32(c.esi));  // 000852FA movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000852FE mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x30u);  // 00085302 mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 00085306 mov eax, [esp+0x34]
        Push(c, c.ecx);  // 0008530A push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 0008530B movss [esp], xmm0
        Push(c, c.edx);  // 00085310 push edx
        Push(c, c.eax);  // 00085311 push eax
        c.ecx = c.ebx + 0x14u;  // 00085312 lea ecx, [ebx+0x14]
        Push(c, c.ecx);  // 00085315 push ecx
        c.ecx = c.ebp + 0x50u;  // 00085316 lea ecx, [ebp+0x50]
        CallAt(c, 0x0007CB10, 0x0008531E);  // 00085319 call 0x0007CB10
        LoadSS(c, 0, R32(c.esi));  // 0008531E movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00085322 mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x30u);  // 00085326 mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 0008532A mov eax, [esp+0x34]
        Push(c, c.ecx);  // 0008532E push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 0008532F movss [esp], xmm0
        Push(c, c.edx);  // 00085334 push edx
        Push(c, c.eax);  // 00085335 push eax
        c.ecx = c.ebx + 0x18u;  // 00085336 lea ecx, [ebx+0x18]
        Push(c, c.ecx);  // 00085339 push ecx
        c.ecx = c.ebp + 0x60u;  // 0008533A lea ecx, [ebp+0x60]
        CallAt(c, 0x0007CB10, 0x00085342);  // 0008533D call 0x0007CB10
        LoadSS(c, 0, R32(c.edi + 0x4u));  // 00085342 movss xmm0, dword ptr [edi+0x04]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 00085347 mulss xmm0, [esi]
        c.edx = R32(c.esp + 0x30u);  // 0008534B mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 0008534F mov eax, [esp+0x34]
        Push(c, c.ecx);  // 00085353 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00085354 movss [esp], xmm0
        Push(c, c.edx);  // 00085359 push edx
        Push(c, c.eax);  // 0008535A push eax
        Push(c, c.ebx);  // 0008535B push ebx
        c.ecx = c.ebp;  // 0008535C mov ecx, ebp
        CallAt(c, 0x00084970, 0x00085363);  // 0008535E call 0x00084970
        c.eax = R32(c.esp + 0x24u);  // 00085363 mov eax, [esp+0x24]
        c.edx = R32(c.eax);  // 00085367 mov edx, [eax]
        c.edi = R32(c.esp + 0x14u);  // 00085369 mov edi, [esp+0x14]
        c.ebx = R32(c.esp + 0x1Cu);  // 0008536D mov ebx, [esp+0x1C]
        c.edx = c.edx + 0x70u;  // 00085371 add edx, 0x70
        W32(c.eax, c.edx);  // 00085374 mov [eax], edx
        c.eax = R32(c.esp + 0x20u);  // 00085376 mov eax, [esp+0x20]
        W32(c.eax, R32(c.eax) + 0x20u);  // 0008537A add dword ptr [eax], 0x20
    }
    c.eax = R32(c.edi);  // 0008537D mov eax, [edi]
    c.edx = R32(c.esp + 0x10u);  // 0008537F mov edx, [esp+0x10]
    c.eax = c.eax + 0x8u;  // 00085383 add eax, 0x08
    W32(c.edi, c.eax);  // 00085386 mov [edi], eax
    c.eax = R32(c.ebx + 0x4u);  // 00085388 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008538B mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0008538E inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00085391 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000852A0;  // 00085395 jl 0x000852A0
    c.ebp = Pop(c);  // 0008539B pop ebp
loc_0008539C:
    c.edi = Pop(c);  // 0008539C pop edi
    c.esi = Pop(c);  // 0008539D pop esi
    c.ebx = Pop(c);  // 0008539E pop ebx
    c.esp = c.esp + 0x8u;  // 0008539F add esp, 0x08
    return Ret(c, 0x1C);  // 000853A2 ret 0x1C
}

// NAL_EntropyPosOri_BeginBlock_00085600 (00085600)
// NAL_EntropyPosOri_BeginBlock / NAL_EntropyTrajPosOri_BeginBlock / NAL_Packed16EntropyIKSpin_BeginBlock: the
// readers' cursor aligned to 16, the static streams aligned (B + 4, stream A's old cursor kept, then B aligned to
// `b_align`); per active channel the class's BeginChannel (the readers at the cursor, stream, frames, A's old cursor,
// B's aligned start, A, B), the cursor on by `step` and B by `b_step`; stream A `a_step` per channel. The channel
// index at `counter`. The group
void NAL_EntropyPosOri_BeginBlock_00085600(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00085600 sub esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 00085603 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 00085607 mov ecx, [eax]
    Push(c, c.ebx);  // 00085609 push ebx
    c.ecx = c.ecx + 0xFu;  // 0008560A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 0008560D and ecx, 0xFFFFFFF0
    Push(c, c.ebp);  // 00085610 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00085611 mov ebp, [esp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 00085615 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 00085618 push esi
    c.esi = R32(c.ebp + 0xCu);  // 00085619 mov esi, [ebp+0x0C]
    W32(c.eax, c.ecx);  // 0008561C mov [eax], ecx
    Push(c, c.edi);  // 0008561E push edi
    c.edi = R32(c.esi);  // 0008561F mov edi, [esi]
    c.edi = c.edi + 0x3u;  // 00085621 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00085624 and edi, 0xFFFFFFFC
    W32(c.esi, c.edi);  // 00085627 mov [esi], edi
    c.edx = R32(c.ebx);  // 00085629 mov edx, [ebx]
    c.eax = c.edi + 0x4u;  // 0008562B lea eax, [edi+0x04]
    W32(c.esi, c.eax);  // 0008562E mov [esi], eax
    c.ecx = R32(c.ebx);  // 00085630 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 00085632 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00085635 and ecx, 0xFFFFFFFC
    W32(c.esp + 0x14u, c.edx);  // 00085638 mov [esp+0x14], edx
    W32(c.ebx, c.ecx);  // 0008563C mov [ebx], ecx
    c.edx = R32(c.esi);  // 0008563E mov edx, [esi]
    c.edx = c.edx + 0xFu;  // 00085640 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00085643 and edx, 0xFFFFFFF0
    W32(c.esi, c.edx);  // 00085646 mov [esi], edx
    c.eax = R32(c.ebp + 0x4u);  // 00085648 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008564B mov ecx, [eax+0x28]
    c.edx = 0u;  // 0008564E xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00085652 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_000856CC;  // 00085656 jle 0x000856CC
loc_00085658:
    c.ecx = R32(c.eax + 0x24u);  // 00085658 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0008565B add ecx, edx
    c.eax = c.ecx;  // 0008565D mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008565F cdq
    c.edx = c.edx & 0x1Fu;  // 00085660 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00085663 add eax, edx
    c.edx = R32(c.ebp);  // 00085665 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00085668 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0008566B and ecx, 0x1F
    c.ebp = 0x1u;  // 0008566E mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00085673 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00085675 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0008567B jz 0x000856AE
        c.eax = R32(c.esi);  // 0008567D mov eax, [esi]
        c.ecx = R32(c.ebx);  // 0008567F mov ecx, [ebx]
        c.edx = R32(c.esp + 0x14u);  // 00085681 mov edx, [esp+0x14]
        c.ebp = R32(c.esp + 0x20u);  // 00085685 mov ebp, [esp+0x20]
        Push(c, c.eax);  // 00085689 push eax
        c.eax = R32(c.esp + 0x2Cu);  // 0008568A mov eax, [esp+0x2C]
        Push(c, c.ecx);  // 0008568E push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0008568F mov ecx, [esp+0x2C]
        Push(c, c.edi);  // 00085693 push edi
        Push(c, c.edx);  // 00085694 push edx
        c.edx = R32(c.ebp);  // 00085695 mov edx, [ebp]
        Push(c, c.eax);  // 00085698 push eax
        Push(c, c.ecx);  // 00085699 push ecx
        Push(c, c.edx);  // 0008569A push edx
        CallAt(c, 0x000856E0, 0x000856A0);  // 0008569B call 0x000856E0
        W32(c.ebp, R32(c.ebp) + 0x70u);  // 000856A0 add dword ptr [ebp], 0x70
        c.eax = R32(c.esi);  // 000856A4 mov eax, [esi]
        c.esp = c.esp + 0x1Cu;  // 000856A6 add esp, 0x1C
        c.eax = c.eax + 0x20u;  // 000856A9 add eax, 0x20
        W32(c.esi, c.eax);  // 000856AC mov [esi], eax
    }
    c.eax = R32(c.ebx);  // 000856AE mov eax, [ebx]
    c.ebp = R32(c.esp + 0x1Cu);  // 000856B0 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 000856B4 mov edx, [esp+0x10]
    c.eax = c.eax + 0x8u;  // 000856B8 add eax, 0x08
    W32(c.ebx, c.eax);  // 000856BB mov [ebx], eax
    c.eax = R32(c.ebp + 0x4u);  // 000856BD mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000856C0 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 000856C3 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 000856C6 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00085658;  // 000856CA jl 0x00085658
loc_000856CC:
    c.edi = Pop(c);  // 000856CC pop edi
    c.esi = Pop(c);  // 000856CD pop esi
    c.ebp = Pop(c);  // 000856CE pop ebp
    c.ebx = Pop(c);  // 000856CF pop ebx
    c.esp = c.esp + 0x8u;  // 000856D0 add esp, 0x08
    return Ret(c, 0x10);  // 000856D3 ret 0x10
}

// NAL_EntropyPosOri_BeginChannel (000856E0)
// NAL_EntropyPosOri_BeginChannel: three entropy readers at r + 0x40 set up at the stream's first three prefixed
// streams, then the quaternion reader at r (when r is not null) at the fourth (NAL_QuatReader_Init: frames, the
// scale (*A + 4) * *B, the data, 0), the stream moved past it. eax as the game leaves it (the fourth length, or the
// stream when r is null)
void NAL_EntropyPosOri_BeginChannel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000856E0 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 000856E4 push ebx
    Push(c, c.esi);  // 000856E5 push esi
    c.esi = R32(c.esp + 0x10u);  // 000856E6 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 000856EA mov eax, [esi]
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 000856EC mov bl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 000856EE inc eax
    Push(c, c.edi);  // 000856EF push edi
    W32(c.esi, c.eax);  // 000856F0 mov [esi], eax
    c.edi = c.eax;  // 000856F2 mov edi, eax
    c.eax = c.ecx + 0x40u;  // 000856F4 lea eax, [ecx+0x40]
    c.edx = 0u;  // 000856F7 xor edx, edx
    if (c.eax != c.edx) {  // 000856FB jz 0x0008570A
        W32(c.eax, c.edi);  // 000856FD mov [eax], edi
        W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 000856FF mov byte ptr [eax+0x04], dl
        W8(c.eax + 0x5u, uint8_t(0xFFu));  // 00085702 mov byte ptr [eax+0x05], 0xFF
        W16(c.eax + 0x6u, uint16_t((c.edx & 0xFFFF)));  // 00085706 mov word ptr [eax+0x06], dx
    }
    c.edi = R32(c.esi);  // 0008570A mov edi, [esi]
    c.eax = (c.ebx & 0xFF);  // 0008570C movzx eax, bl
    c.edi = c.edi + c.eax;  // 0008570F add edi, eax
    c.eax = c.edi;  // 00085711 mov eax, edi
    W32(c.esi, c.edi);  // 00085713 mov [esi], edi
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 00085715 mov bl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00085717 inc eax
    W32(c.esi, c.eax);  // 00085718 mov [esi], eax
    c.edi = c.eax;  // 0008571A mov edi, eax
    c.eax = c.ecx + 0x50u;  // 0008571C lea eax, [ecx+0x50]
    if (c.eax != c.edx) {  // 00085721 jz 0x00085730
        W32(c.eax, c.edi);  // 00085723 mov [eax], edi
        W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 00085725 mov byte ptr [eax+0x04], dl
        W8(c.eax + 0x5u, uint8_t(0xFFu));  // 00085728 mov byte ptr [eax+0x05], 0xFF
        W16(c.eax + 0x6u, uint16_t((c.edx & 0xFFFF)));  // 0008572C mov word ptr [eax+0x06], dx
    }
    c.edi = R32(c.esi);  // 00085730 mov edi, [esi]
    c.eax = (c.ebx & 0xFF);  // 00085732 movzx eax, bl
    c.edi = c.edi + c.eax;  // 00085735 add edi, eax
    c.eax = c.edi;  // 00085737 mov eax, edi
    W32(c.esi, c.edi);  // 00085739 mov [esi], edi
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 0008573B mov bl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0008573D inc eax
    W32(c.esi, c.eax);  // 0008573E mov [esi], eax
    c.edi = c.eax;  // 00085740 mov edi, eax
    c.eax = c.ecx + 0x60u;  // 00085742 lea eax, [ecx+0x60]
    if (c.eax != c.edx) {  // 00085747 jz 0x00085756
        W32(c.eax, c.edi);  // 00085749 mov [eax], edi
        W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 0008574B mov byte ptr [eax+0x04], dl
        W8(c.eax + 0x5u, uint8_t(0xFFu));  // 0008574E mov byte ptr [eax+0x05], 0xFF
        W16(c.eax + 0x6u, uint16_t((c.edx & 0xFFFF)));  // 00085752 mov word ptr [eax+0x06], dx
    }
    c.edi = R32(c.esi);  // 00085756 mov edi, [esi]
    c.eax = (c.ebx & 0xFF);  // 00085758 movzx eax, bl
    c.edi = c.edi + c.eax;  // 0008575B add edi, eax
    c.eax = c.edi;  // 0008575D mov eax, edi
    W32(c.esi, c.edi);  // 0008575F mov [esi], edi
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 00085761 mov bl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00085763 inc eax
    ua = c.ecx; ub = c.edx;
    W32(c.esi, c.eax);  // 00085766 mov [esi], eax
    if (ua != ub) {  // 00085768 jz 0x0008579A
        Push(c, c.edx);  // 0008576A push edx
        c.edx = R32(c.esp + 0x28u);  // 0008576B mov edx, [esp+0x28]
        LoadSS(c, 0, R32(c.edx + 0x4u));  // 0008576F movss xmm0, dword ptr [edx+0x04]
        c.edx = R32(c.esp + 0x1Cu);  // 00085774 mov edx, [esp+0x1C]
        Push(c, c.eax);  // 00085778 push eax
        c.eax = R32(c.esp + 0x28u);  // 00085779 mov eax, [esp+0x28]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 0008577D mulss xmm0, [eax]
        Push(c, c.ecx);  // 00085781 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00085782 movss [esp], xmm0
        Push(c, c.edx);  // 00085787 push edx
        CallAt(c, 0x000843C0, 0x0008578D);  // 00085788 call 0x000843C0
        c.ecx = R32(c.esi);  // 0008578D mov ecx, [esi]
        c.eax = (c.ebx & 0xFF);  // 0008578F movzx eax, bl
        c.ecx = c.ecx + c.eax;  // 00085792 add ecx, eax
        c.edi = Pop(c);  // 00085794 pop edi
        W32(c.esi, c.ecx);  // 00085795 mov [esi], ecx
        c.esi = Pop(c);  // 00085797 pop esi
        c.ebx = Pop(c);  // 00085798 pop ebx
        return Ret(c);  // 00085799 ret
    }
    c.eax = R32(c.esi);  // 0008579A mov eax, [esi]
    c.ecx = (c.ebx & 0xFF);  // 0008579C movzx ecx, bl
    c.eax = c.eax + c.ecx;  // 0008579F add eax, ecx
    c.edi = Pop(c);  // 000857A1 pop edi
    W32(c.esi, c.eax);  // 000857A2 mov [esi], eax
    c.esi = Pop(c);  // 000857A4 pop esi
    c.ebx = Pop(c);  // 000857A5 pop ebx
    return Ret(c);  // 000857A6 ret
}

// NAL_EntropyPosOri_DecodeFrames_000857B0 (000857B0)
// NAL_EntropyPosOri_DecodeFrames: the readers' and dst cursors aligned to 16, the static streams aligned (B + 4, its
// first float the block scale); per active channel the position (dst + 0x10/0x14/0x18) from the entropy readers at
// the readers' cursor + 0x40/0x50/0x60 (NAL_EntropyReader_DecodeFloats, scaled by B's scale times stream A's first
// value) and the quaternion (dst) from the quaternion reader at the cursor (NAL_QuatReader_DecodeFloatFrames, scaled
// by A's second value times B's scale), count values `stride` apart; the readers' cursor on by 0x70 and dst by 0x20;
// stream A 8 per channel. The trajectory one (NAL_EntropyTrajPosOri_DecodeFrames) then aligns B to 16 and moves it
// on by 0x20 per active channel. The group
void NAL_EntropyPosOri_DecodeFrames_000857B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 000857B0 sub esp, 0x0C
    c.ecx = R32(c.esp + 0x18u);  // 000857B3 mov ecx, [esp+0x18]
    c.edx = R32(c.ecx);  // 000857B7 mov edx, [ecx]
    c.edx = c.edx + 0xFu;  // 000857B9 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 000857BC and edx, 0xFFFFFFF0
    Push(c, c.ebx);  // 000857BF push ebx
    c.ebx = R32(c.esp + 0x14u);  // 000857C0 mov ebx, [esp+0x14]
    c.eax = R32(c.ebx + 0xCu);  // 000857C4 mov eax, [ebx+0x0C]
    Push(c, c.esi);  // 000857C7 push esi
    Push(c, c.edi);  // 000857C8 push edi
    c.edi = R32(c.ebx + 0x8u);  // 000857C9 mov edi, [ebx+0x08]
    W32(c.ecx, c.edx);  // 000857CC mov [ecx], edx
    c.ecx = R32(c.esp + 0x20u);  // 000857CE mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 000857D2 mov edx, [ecx]
    c.edx = c.edx + 0xFu;  // 000857D4 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 000857D7 and edx, 0xFFFFFFF0
    W32(c.ecx, c.edx);  // 000857DA mov [ecx], edx
    c.esi = R32(c.eax);  // 000857DC mov esi, [eax]
    c.esi = c.esi + 0x3u;  // 000857DE add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 000857E1 and esi, 0xFFFFFFFC
    c.ecx = c.esi + 0x4u;  // 000857E4 lea ecx, [esi+0x04]
    W32(c.eax, c.ecx);  // 000857E7 mov [eax], ecx
    c.edx = R32(c.edi);  // 000857E9 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 000857EB add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000857EE and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 000857F1 mov [edi], edx
    c.ecx = R32(c.eax);  // 000857F3 mov ecx, [eax]
    c.ecx = c.ecx + 0xFu;  // 000857F5 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000857F8 and ecx, 0xFFFFFFF0
    W32(c.eax, c.ecx);  // 000857FB mov [eax], ecx
    W32(c.esp + 0x10u, c.eax);  // 000857FD mov [esp+0x10], eax
    c.eax = R32(c.ebx + 0x4u);  // 00085801 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00085804 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00085807 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edi);  // 0008580B mov [esp+0x14], edi
    W32(c.esp + 0xCu, c.edx);  // 0008580F mov [esp+0x0C], edx
    if (int32_t(ua) <= 0) goto loc_00085927;  // 00085813 jle 0x00085927
    Push(c, c.ebp);  // 00085819 push ebp
    // 0008581A lea ebx, [ebx] (filler)
loc_00085820:
    c.ecx = R32(c.eax + 0x24u);  // 00085820 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00085823 add ecx, edx
    c.eax = c.ecx;  // 00085825 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00085827 cdq
    c.edx = c.edx & 0x1Fu;  // 00085828 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008582B add eax, edx
    c.edx = R32(c.ebx);  // 0008582D mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0008582F mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00085832 and ecx, 0x1F
    c.ebp = 0x1u;  // 00085835 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008583A shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008583C sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00085842 jz 0x00085908
        c.ecx = R32(c.esp + 0x28u);  // 00085848 mov ecx, [esp+0x28]
        c.edi = R32(c.edi);  // 0008584C mov edi, [edi]
        c.eax = R32(c.esp + 0x24u);  // 0008584E mov eax, [esp+0x24]
        LoadSS(c, 0, R32(c.esi));  // 00085852 movss xmm0, dword ptr [esi]
        c.ebx = R32(c.eax);  // 00085856 mov ebx, [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00085858 mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x34u);  // 0008585C mov edx, [esp+0x34]
        c.ebp = R32(c.ecx);  // 00085860 mov ebp, [ecx]
        c.eax = R32(c.esp + 0x38u);  // 00085862 mov eax, [esp+0x38]
        Push(c, c.ecx);  // 00085866 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00085867 movss [esp], xmm0
        Push(c, c.edx);  // 0008586C push edx
        Push(c, c.eax);  // 0008586D push eax
        c.ecx = c.ebx + 0x10u;  // 0008586E lea ecx, [ebx+0x10]
        Push(c, c.ecx);  // 00085871 push ecx
        c.ecx = c.ebp + 0x40u;  // 00085872 lea ecx, [ebp+0x40]
        CallAt(c, 0x0007CB10, 0x0008587A);  // 00085875 call 0x0007CB10
        LoadSS(c, 0, R32(c.esi));  // 0008587A movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0008587E mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x34u);  // 00085882 mov edx, [esp+0x34]
        c.eax = R32(c.esp + 0x38u);  // 00085886 mov eax, [esp+0x38]
        Push(c, c.ecx);  // 0008588A push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 0008588B movss [esp], xmm0
        Push(c, c.edx);  // 00085890 push edx
        Push(c, c.eax);  // 00085891 push eax
        c.ecx = c.ebx + 0x14u;  // 00085892 lea ecx, [ebx+0x14]
        Push(c, c.ecx);  // 00085895 push ecx
        c.ecx = c.ebp + 0x50u;  // 00085896 lea ecx, [ebp+0x50]
        CallAt(c, 0x0007CB10, 0x0008589E);  // 00085899 call 0x0007CB10
        LoadSS(c, 0, R32(c.esi));  // 0008589E movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000858A2 mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x34u);  // 000858A6 mov edx, [esp+0x34]
        c.eax = R32(c.esp + 0x38u);  // 000858AA mov eax, [esp+0x38]
        Push(c, c.ecx);  // 000858AE push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 000858AF movss [esp], xmm0
        Push(c, c.edx);  // 000858B4 push edx
        Push(c, c.eax);  // 000858B5 push eax
        c.ecx = c.ebx + 0x18u;  // 000858B6 lea ecx, [ebx+0x18]
        Push(c, c.ecx);  // 000858B9 push ecx
        c.ecx = c.ebp + 0x60u;  // 000858BA lea ecx, [ebp+0x60]
        CallAt(c, 0x0007CB10, 0x000858C2);  // 000858BD call 0x0007CB10
        LoadSS(c, 0, R32(c.edi + 0x4u));  // 000858C2 movss xmm0, dword ptr [edi+0x04]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 000858C7 mulss xmm0, [esi]
        c.edx = R32(c.esp + 0x34u);  // 000858CB mov edx, [esp+0x34]
        c.eax = R32(c.esp + 0x38u);  // 000858CF mov eax, [esp+0x38]
        Push(c, c.ecx);  // 000858D3 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 000858D4 movss [esp], xmm0
        Push(c, c.edx);  // 000858D9 push edx
        Push(c, c.eax);  // 000858DA push eax
        Push(c, c.ebx);  // 000858DB push ebx
        c.ecx = c.ebp;  // 000858DC mov ecx, ebp
        CallAt(c, 0x00084970, 0x000858E3);  // 000858DE call 0x00084970
        c.eax = R32(c.esp + 0x28u);  // 000858E3 mov eax, [esp+0x28]
        c.edi = R32(c.eax);  // 000858E7 mov edi, [eax]
        c.ebx = R32(c.esp + 0x20u);  // 000858E9 mov ebx, [esp+0x20]
        c.edi = c.edi + 0x70u;  // 000858ED add edi, 0x70
        W32(c.eax, c.edi);  // 000858F0 mov [eax], edi
        c.eax = R32(c.esp + 0x24u);  // 000858F2 mov eax, [esp+0x24]
        c.edx = R32(c.eax);  // 000858F6 mov edx, [eax]
        c.edi = R32(c.esp + 0x18u);  // 000858F8 mov edi, [esp+0x18]
        c.edx = c.edx + 0x20u;  // 000858FC add edx, 0x20
        W32(c.eax, c.edx);  // 000858FF mov [eax], edx
        c.eax = R32(c.esp + 0x14u);  // 00085901 mov eax, [esp+0x14]
        W32(c.eax, R32(c.eax) + 0x20u);  // 00085905 add dword ptr [eax], 0x20
    }
    c.eax = R32(c.edi);  // 00085908 mov eax, [edi]
    c.edx = R32(c.esp + 0x10u);  // 0008590A mov edx, [esp+0x10]
    c.eax = c.eax + 0x8u;  // 0008590E add eax, 0x08
    W32(c.edi, c.eax);  // 00085911 mov [edi], eax
    c.eax = R32(c.ebx + 0x4u);  // 00085913 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00085916 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00085919 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0008591C mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00085820;  // 00085920 jl 0x00085820
    c.ebp = Pop(c);  // 00085926 pop ebp
loc_00085927:
    c.edi = Pop(c);  // 00085927 pop edi
    c.esi = Pop(c);  // 00085928 pop esi
    c.ebx = Pop(c);  // 00085929 pop ebx
    c.esp = c.esp + 0xCu;  // 0008592A add esp, 0x0C
    return Ret(c, 0x1C);  // 0008592D ret 0x1C
}

// NAL_Packed16Quat_DecodeFrames (00085AD0)
// NAL_Packed16Quat_DecodeFrames / NAL_Packed8Quat_DecodeFrames: the readers' cursor aligned to 16, dst to 2 (the
// byte one: not at all), the static streams aligned (B + 4, its first float the scale; the Packed16 one leaves the
// start in dst's argument slot); the decoder NAL_QuatReader_DecodeFrames (DecodeByteFrames, dst on by 3); per active channel `count` quaternions decoded
// by the reader at the readers' cursor (NAL_QuatReader_DecodeFrames, scaled by stream A's value times B's scale,
// with the deltas) to dst, `stride` apart, the readers' cursor on by 0x40 and dst by 8; stream A 4 per channel. The
// channel index in the readers' argument slot. The group
void NAL_Packed16Quat_DecodeFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00085AD0 push ebx
    Push(c, c.ebp);  // 00085AD1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00085AD2 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 00085AD6 mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 00085AD9 push esi
    c.esi = R32(c.esp + 0x18u);  // 00085ADA mov esi, [esp+0x18]
    c.ecx = R32(c.esi);  // 00085ADE mov ecx, [esi]
    c.ecx = c.ecx + 0xFu;  // 00085AE0 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00085AE3 and ecx, 0xFFFFFFF0
    Push(c, c.edi);  // 00085AE6 push edi
    c.edi = R32(c.ebp + 0x8u);  // 00085AE7 mov edi, [ebp+0x08]
    W32(c.esi, c.ecx);  // 00085AEA mov [esi], ecx
    c.ebx = R32(c.eax);  // 00085AEC mov ebx, [eax]
    c.ebx = c.ebx + 0x3u;  // 00085AEE add ebx, 0x03
    c.ebx = c.ebx & 0xFFFFFFFCu;  // 00085AF1 and ebx, 0xFFFFFFFC
    c.edx = c.ebx + 0x4u;  // 00085AF4 lea edx, [ebx+0x04]
    W32(c.eax, c.edx);  // 00085AF7 mov [eax], edx
    c.eax = R32(c.edi);  // 00085AF9 mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 00085AFB add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00085AFE and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 00085B01 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00085B03 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00085B06 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00085B09 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 00085B0D mov [esp+0x1C], edx
    if (int32_t(ua) <= 0) goto loc_00085B8B;  // 00085B11 jle 0x00085B8B
loc_00085B13:
    c.ecx = R32(c.eax + 0x24u);  // 00085B13 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00085B16 add ecx, edx
    c.eax = c.ecx;  // 00085B18 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00085B1A cdq
    c.edx = c.edx & 0x1Fu;  // 00085B1B and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00085B1E add eax, edx
    c.edx = R32(c.ebp);  // 00085B20 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00085B23 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00085B26 and ecx, 0x1F
    c.ebp = 0x1u;  // 00085B29 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00085B2E shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00085B30 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00085B36 jz 0x00085B6D
        c.eax = R32(c.esp + 0x20u);  // 00085B38 mov eax, [esp+0x20]
        c.ecx = R32(c.edi);  // 00085B3C mov ecx, [edi]
        LoadSS(c, 0, R32(c.ecx));  // 00085B3E movss xmm0, dword ptr [ecx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx));  // 00085B42 mulss xmm0, [ebx]
        c.edx = R32(c.esp + 0x28u);  // 00085B46 mov edx, [esp+0x28]
        c.ebp = R32(c.esp + 0x18u);  // 00085B4A mov ebp, [esp+0x18]
        Push(c, c.eax);  // 00085B4E push eax
        c.eax = R32(c.esp + 0x30u);  // 00085B4F mov eax, [esp+0x30]
        Push(c, c.ecx);  // 00085B53 push ecx
        c.ecx = R32(c.ebp);  // 00085B54 mov ecx, [ebp]
        W32(c.esp, c.xmm[0].u[0]);  // 00085B57 movss [esp], xmm0
        Push(c, c.edx);  // 00085B5C push edx
        Push(c, c.eax);  // 00085B5D push eax
        Push(c, c.ecx);  // 00085B5E push ecx
        c.ecx = R32(c.esi);  // 00085B5F mov ecx, [esi]
        CallAt(c, 0x00085BA0, 0x00085B66);  // 00085B61 call 0x00085BA0
        W32(c.esi, R32(c.esi) + 0x40u);  // 00085B66 add dword ptr [esi], 0x40
        W32(c.ebp, R32(c.ebp) + 0x3u);  // 00085B69 add dword ptr [ebp], 0x03
    }
    c.eax = R32(c.edi);  // 00085B6D mov eax, [edi]
    c.ebp = R32(c.esp + 0x14u);  // 00085B6F mov ebp, [esp+0x14]
    c.edx = R32(c.esp + 0x1Cu);  // 00085B73 mov edx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 00085B77 add eax, 0x04
    W32(c.edi, c.eax);  // 00085B7A mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00085B7C mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00085B7F mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00085B82 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 00085B85 mov [esp+0x1C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00085B13;  // 00085B89 jl 0x00085B13
loc_00085B8B:
    c.edi = Pop(c);  // 00085B8B pop edi
    c.esi = Pop(c);  // 00085B8C pop esi
    c.ebp = Pop(c);  // 00085B8D pop ebp
    c.ebx = Pop(c);  // 00085B8E pop ebx
    return Ret(c, 0x1C);  // 00085B8F ret 0x1C
}

// NAL_QuatReader_DecodeFixedFrames (00085BA0)
// NAL_QuatReader_DecodeFrames / DecodeByteFrames (reader in ecx; stdcall: dst, stride, count, scale, buffer; `esp` the
// entry esp): count quaternions converted (Quat_ToShort4: 8 bytes, Quat_ToByte3: 3) to dst, stride apart (dst kept
// in its argument slot). The reader's pending frames first (as NAL_QuatReader_DecodeFloatFrames, its quaternion
// rotated in place); then its three entropy readers decode the frames' int deltas into the buffer (12 bytes a frame),
// each summed into +0x28..+0x30, made a unit quaternion (scaled by |scale|) and multiplied with the running one (not
// renormalized), which is converted. The game's locals and xmm0..xmm7 as it leaves them; eax as the game leaves it
void NAL_QuatReader_DecodeFixedFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00085BA0 push ebp
    c.ebp = c.esp;  // 00085BA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00085BA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 00085BA6 sub esp, 0x74
    Push(c, c.ebx);  // 00085BA9 push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 00085BAA mov ebx, [ebp+0x10]
    ua = c.ebx;
    Push(c, c.esi);  // 00085BAF push esi
    Push(c, c.edi);  // 00085BB0 push edi
    c.esi = c.ecx;  // 00085BB1 mov esi, ecx
    if (ua == 0) goto loc_00086006;  // 00085BB3 jz 0x00086006
    c.xmm[0] = X86Xmm{};  // 00085BB9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.ebp + 0x14u));  // 00085BBC movss xmm1, dword ptr [ebp+0x14]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00085BC4 jbe 0x00085BCD
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00085BC6 subss xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 00085BCA movaps xmm1, xmm0
    }
    ua = uint32_t(R8(c.esi + 0x15u)); ub = 0xC0u;
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 00085BD1 movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 00085BD5 shufps xmm1, xmm1, 0x00
    M128(c.esp + 0x70u) = c.xmm[1];  // 00085BD9 movaps [esp+0x70], xmm1
    if ((ua & ub) == 0) goto loc_00085D9C;  // 00085BDE jz 0x00085D9C
    goto loc_00085BF0;  // 00085BE4 jmp 0x00085BF0
loc_00085BE6:
    c.xmm[1] = M128(c.esp + 0x70u);  // 00085BE6 movaps xmm1, [esp+0x70]
    goto loc_00085BF0;  // 00085BEB jmp 0x00085BF0
loc_00085BF0:
    if ((uint32_t(R8(c.esi + 0x15u)) & 0x40u) == 0) goto loc_00085D5D;  // 00085BF4 jz 0x00085D5D
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x28u)));  // 00085BFA cvtsi2ss xmm0, [esi+0x28]
    c.xmm[2] = c.xmm[1];  // 00085BFF movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 00085C02 shufps xmm2, xmm1, 0x00
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x30u)));  // 00085C06 cvtsi2ss xmm1, [esi+0x30]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00085C0B movss [esp+0x4C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00085C11 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00085C17 movss [esp+0x48], xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x2Cu)));  // 00085C1D cvtsi2ss xmm1, [esi+0x2C]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00085C22 movss [esp+0x44], xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 00085C28 movaps xmm1, [esp+0x40]
    MulPs(c.xmm[1], c.xmm[2]);  // 00085C2D mulps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 00085C30 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 00085C33 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 00085C36 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00085C39 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 00085C3D movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 00085C40 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00085C44 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00085C48 addss xmm0, xmm2
    c.xmm[2] = M128(0x7C2190u);  // 00085C4C movaps xmm2, [0x007C2190]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00085C53 subss xmm2, xmm0
    c.xmm[0] = M128(0x7C2100u);  // 00085C57 movaps xmm0, [0x007C2100]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 00085C5E andnps xmm0, xmm2
    c.xmm[2] = M128(0x7C2160u);  // 00085C61 movaps xmm2, [0x007C2160]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x50u) = c.xmm[0];  // 00085C6B movaps [esp+0x50], xmm0
    if (!((fa < fb || fa > fb))) {  // 00085C70 jnz 0x00085C99
        c.eax = R32(c.esp + 0x50u);  // 00085C72 mov eax, [esp+0x50]
        c.ecx = R32(c.esp + 0x54u);  // 00085C76 mov ecx, [esp+0x54]
        c.edx = R32(c.esp + 0x58u);  // 00085C7A mov edx, [esp+0x58]
        W32(c.esp + 0x30u, c.eax);  // 00085C7E mov [esp+0x30], eax
        c.eax = R32(c.esp + 0x5Cu);  // 00085C82 mov eax, [esp+0x5C]
        W32(c.esp + 0x34u, c.ecx);  // 00085C86 mov [esp+0x34], ecx
        W32(c.esp + 0x38u, c.edx);  // 00085C8A mov [esp+0x38], edx
        W32(c.esp + 0x3Cu, c.eax);  // 00085C8E mov [esp+0x3C], eax
        c.xmm[0] = M128(c.esp + 0x30u);  // 00085C92 movaps xmm0, [esp+0x30]
        goto loc_00085CDA;  // 00085C97 jmp 0x00085CDA
    }
    c.xmm[3] = M128(0x7C2150u);  // 00085C99 movaps xmm3, [0x007C2150]
    M128(c.esp + 0x60u) = c.xmm[0];  // 00085CA0 movaps [esp+0x60], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 00085CA5 rsqrtss xmm2, xmm0
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 00085CA9 movss [esp+0x60], xmm2
    c.xmm[2] = M128(c.esp + 0x60u);  // 00085CAF movaps xmm2, [esp+0x60]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00085CB4 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 00085CB8 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00085CBB mulss xmm4, xmm2
    c.xmm[2] = M128(0x7C2140u);  // 00085CBF movaps xmm2, [0x007C2140]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 00085CC6 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00085CCA mulss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 00085CCE movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00085CD1 mulss xmm0, xmm3
    M128(c.esp + 0x30u) = c.xmm[0];  // 00085CD5 movaps [esp+0x30], xmm0
loc_00085CDA:
    c.xmm[2] = c.xmm[1];  // 00085CDA movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[0], 0x02u);  // 00085CDD shufps xmm2, xmm0, 0x02
    c.xmm[0] = c.xmm[1];  // 00085CE1 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0x10u);  // 00085CE4 shufps xmm0, xmm1, 0x10
    c.xmm[1] = M128(c.esi);  // 00085CE8 movaps xmm1, [esi]
    ShufPs(c.xmm[0], c.xmm[2], 0x88u);  // 00085CEB shufps xmm0, xmm2, 0x88
    c.xmm[2] = c.xmm[0];  // 00085CEF movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[1]);  // 00085CF2 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[2];  // 00085CF5 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x4Eu);  // 00085CF8 shufps xmm3, xmm2, 0x4E
    AddPs(c.xmm[3], c.xmm[2]);  // 00085CFC addps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00085CFF movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 00085D02 shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 00085D06 mulps xmm2, xmm1
    c.xmm[4] = c.xmm[2];  // 00085D09 movaps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 00085D0C movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xC9u);  // 00085D0F shufps xmm2, xmm1, 0xC9
    c.xmm[5] = c.xmm[0];  // 00085D13 movaps xmm5, xmm0
    MulPs(c.xmm[5], c.xmm[2]);  // 00085D16 mulps xmm5, xmm2
    c.xmm[2] = c.xmm[5];  // 00085D19 movaps xmm2, xmm5
    SubPs(c.xmm[2], c.xmm[4]);  // 00085D1C subps xmm2, xmm4
    c.xmm[4] = M128(0x8375D0u);  // 00085D1F movaps xmm4, [0x008375D0]
    c.xmm[5] = c.xmm[3];  // 00085D26 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x11u);  // 00085D29 shufps xmm5, xmm3, 0x11
    AddPs(c.xmm[5], c.xmm[3]);  // 00085D2D addps xmm5, xmm3
    c.xmm[3] = c.xmm[2];  // 00085D30 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 00085D33 shufps xmm3, xmm2, 0xC9
    c.xmm[2] = c.xmm[1];  // 00085D37 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 00085D3A shufps xmm2, xmm1, 0xFF
    MulPs(c.xmm[5], c.xmm[4]);  // 00085D3E mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 00085D41 movaps xmm4, xmm0
    MulPs(c.xmm[4], c.xmm[2]);  // 00085D44 mulps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 00085D47 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00085D4A shufps xmm2, xmm0, 0xFF
    MulPs(c.xmm[1], c.xmm[2]);  // 00085D4E mulps xmm1, xmm2
    AddPs(c.xmm[1], c.xmm[4]);  // 00085D51 addps xmm1, xmm4
    AddPs(c.xmm[1], c.xmm[3]);  // 00085D54 addps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[5]);  // 00085D57 subps xmm1, xmm5
    M128(c.esi) = c.xmm[1];  // 00085D5A movups [esi], xmm1
loc_00085D5D:
    Push(c, c.esi);  // 00085D5D push esi
    c.ecx = c.esp + 0x11u;  // 00085D5E lea ecx, [esp+0x11]
    CallAt(c, 0x00086010, 0x00085D67);  // 00085D62 call 0x00086010
    c.ecx = R32(c.ebp + 0x8u);  // 00085D67 mov ecx, [ebp+0x08]
    SetLow16(c.edi, uint32_t(R16(c.eax)));  // 00085D6A mov di, word ptr [eax]
    c.edx = c.ecx;  // 00085D6D mov edx, ecx
    W16(c.edx, uint16_t((c.edi & 0xFFFF)));  // 00085D6F mov word ptr [edx], di
    c.edi = R32(c.ebp + 0xCu);  // 00085D72 mov edi, [ebp+0x0C]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x2u)));  // 00085D75 mov al, byte ptr [eax+0x02]
    c.ecx = c.ecx + c.edi;  // 00085D78 add ecx, edi
    W8(c.edx + 0x2u, uint8_t((c.eax & 0xFF)));  // 00085D7A mov byte ptr [edx+0x02], al
    W32(c.ebp + 0x8u, c.ecx);  // 00085D7D mov [ebp+0x08], ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x15u)));  // 00085D80 mov cl, byte ptr [esi+0x15]
    c.ebx = c.ebx - 1u;  // 00085D83 dec ebx
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0xC0u);  // 00085D84 add cl, 0xC0
    ua = c.ebx;
    W8(c.esi + 0x15u, uint8_t((c.ecx & 0xFF)));  // 00085D89 mov byte ptr [esi+0x15], cl
    if (ua == 0) goto loc_00086006;  // 00085D8C jz 0x00086006
    SetLow8(c.eax, (c.ecx & 0xFF));  // 00085D92 mov al, cl
    if (((c.eax & 0xFF) & 0xC0u) != 0) goto loc_00085BE6;  // 00085D96 jnz 0x00085BE6
loc_00085D9C:
    c.edi = R32(c.ebp + 0x18u);  // 00085D9C mov edi, [ebp+0x18]
    Push(c, c.ebx);  // 00085D9F push ebx
    Push(c, 0xCu);  // 00085DA0 push 0x0C
    Push(c, c.edi);  // 00085DA2 push edi
    c.ecx = c.esi + 0x10u;  // 00085DA3 lea ecx, [esi+0x10]
    CallAt(c, 0x0007CEA0, 0x00085DAB);  // 00085DA6 call 0x0007CEA0
    Push(c, c.ebx);  // 00085DAB push ebx
    c.ecx = c.edi;  // 00085DAC mov ecx, edi
    c.ecx = c.ecx + 0x4u;  // 00085DAE add ecx, 0x04
    Push(c, 0xCu);  // 00085DB1 push 0x0C
    Push(c, c.ecx);  // 00085DB3 push ecx
    c.ecx = c.esi + 0x18u;  // 00085DB4 lea ecx, [esi+0x18]
    CallAt(c, 0x0007CEA0, 0x00085DBC);  // 00085DB7 call 0x0007CEA0
    Push(c, c.ebx);  // 00085DBC push ebx
    c.edx = c.edi;  // 00085DBD mov edx, edi
    Push(c, 0xCu);  // 00085DBF push 0x0C
    c.edx = c.edx + 0x8u;  // 00085DC1 add edx, 0x08
    Push(c, c.edx);  // 00085DC4 push edx
    c.ecx = c.esi + 0x20u;  // 00085DC5 lea ecx, [esi+0x20]
    CallAt(c, 0x0007CEA0, 0x00085DCD);  // 00085DC8 call 0x0007CEA0
    c.ecx = R32(c.esi + 0x2Cu);  // 00085DCD mov ecx, [esi+0x2C]
    c.edx = R32(c.esi + 0x30u);  // 00085DD0 mov edx, [esi+0x30]
    c.xmm[2] = M128(c.esp + 0x70u);  // 00085DD3 movaps xmm2, [esp+0x70]
    c.eax = R32(c.esi + 0x28u);  // 00085DD8 mov eax, [esi+0x28]
    W32(c.esp + 0x10u, c.ecx);  // 00085DDB mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 00085DDF mov [esp+0x14], edx
    c.ecx = c.esi;  // 00085DE3 mov ecx, esi
    c.edx = R32(c.ecx);  // 00085DE5 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 00085DE7 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 00085DEB mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00085DEE mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 00085DF2 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00085DF5 mov ecx, [ecx+0x0C]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 00085DF8 shufps xmm2, xmm2, 0x00
    W32(c.esp + 0x28u, c.edx);  // 00085DFC mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 00085E00 mov [esp+0x2C], ecx
    M128(c.esp + 0x60u) = c.xmm[2];  // 00085E04 movaps [esp+0x60], xmm2
    W32(c.esp + 0x18u, c.ebx);  // 00085E09 mov [esp+0x18], ebx
    goto loc_00085E18;  // 00085E0D jmp 0x00085E18
loc_00085E0F:
    c.xmm[2] = M128(c.esp + 0x60u);  // 00085E0F movaps xmm2, [esp+0x60]
    c.eax = R32(c.esp + 0x1Cu);  // 00085E14 mov eax, [esp+0x1C]
loc_00085E18:
    c.ebx = R32(c.edi);  // 00085E18 mov ebx, [edi]
    c.ecx = R32(c.esp + 0x10u);  // 00085E1A mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00085E1E mov edx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 00085E22 add eax, ebx
    c.ebx = R32(c.edi + 0x4u);  // 00085E24 mov ebx, [edi+0x04]
    c.edi = c.edi + 0x4u;  // 00085E27 add edi, 0x04
    c.ecx = c.ecx + c.ebx;  // 00085E2A add ecx, ebx
    c.ebx = R32(c.edi + 0x4u);  // 00085E2C mov ebx, [edi+0x04]
    c.edi = c.edi + 0x4u;  // 00085E2F add edi, 0x04
    c.edx = c.edx + c.ebx;  // 00085E32 add edx, ebx
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00085E34 cvtsi2ss xmm1, edx
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00085E38 movss [esp+0x58], xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00085E3E cvtsi2ss xmm0, eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00085E42 movss [esp+0x5C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00085E48 movss [esp+0x50], xmm0
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00085E4E cvtsi2ss xmm1, ecx
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00085E52 movss [esp+0x54], xmm1
    c.xmm[1] = M128(c.esp + 0x50u);  // 00085E58 movaps xmm1, [esp+0x50]
    MulPs(c.xmm[1], c.xmm[2]);  // 00085E5D mulps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 00085E60 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 00085E63 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 00085E66 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00085E69 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 00085E6D movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 00085E70 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00085E74 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00085E78 addss xmm0, xmm2
    c.xmm[2] = M128(0x7C2190u);  // 00085E7C movaps xmm2, [0x007C2190]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00085E83 subss xmm2, xmm0
    c.xmm[0] = M128(0x7C2100u);  // 00085E87 movaps xmm0, [0x007C2100]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 00085E8E andnps xmm0, xmm2
    c.xmm[2] = M128(0x7C2160u);  // 00085E91 movaps xmm2, [0x007C2160]
    c.edi = c.edi + 0x4u;  // 00085E98 add edi, 0x04
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x1Cu, c.eax);  // 00085E9E mov [esp+0x1C], eax
    W32(c.esp + 0x10u, c.ecx);  // 00085EA2 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 00085EA6 mov [esp+0x14], edx
    M128(c.esp + 0x40u) = c.xmm[0];  // 00085EAA movaps [esp+0x40], xmm0
    if (!((fa < fb || fa > fb))) {  // 00085EAF jnz 0x00085ED8
        c.edx = R32(c.esp + 0x40u);  // 00085EB1 mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 00085EB5 mov eax, [esp+0x44]
        c.ecx = R32(c.esp + 0x48u);  // 00085EB9 mov ecx, [esp+0x48]
        W32(c.esp + 0x30u, c.edx);  // 00085EBD mov [esp+0x30], edx
        c.edx = R32(c.esp + 0x4Cu);  // 00085EC1 mov edx, [esp+0x4C]
        W32(c.esp + 0x34u, c.eax);  // 00085EC5 mov [esp+0x34], eax
        W32(c.esp + 0x38u, c.ecx);  // 00085EC9 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 00085ECD mov [esp+0x3C], edx
        c.xmm[0] = M128(c.esp + 0x30u);  // 00085ED1 movaps xmm0, [esp+0x30]
        goto loc_00085F19;  // 00085ED6 jmp 0x00085F19
    }
    c.xmm[3] = M128(0x7C2150u);  // 00085ED8 movaps xmm3, [0x007C2150]
    M128(c.esp + 0x70u) = c.xmm[0];  // 00085EDF movaps [esp+0x70], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 00085EE4 rsqrtss xmm2, xmm0
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 00085EE8 movss [esp+0x70], xmm2
    c.xmm[2] = M128(c.esp + 0x70u);  // 00085EEE movaps xmm2, [esp+0x70]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00085EF3 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 00085EF7 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00085EFA mulss xmm4, xmm2
    c.xmm[2] = M128(0x7C2140u);  // 00085EFE movaps xmm2, [0x007C2140]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 00085F05 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00085F09 mulss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 00085F0D movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00085F10 mulss xmm0, xmm3
    M128(c.esp + 0x30u) = c.xmm[0];  // 00085F14 movaps [esp+0x30], xmm0
loc_00085F19:
    c.xmm[2] = c.xmm[1];  // 00085F19 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[0], 0x02u);  // 00085F1C shufps xmm2, xmm0, 0x02
    c.xmm[0] = c.xmm[1];  // 00085F20 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0x10u);  // 00085F23 shufps xmm0, xmm1, 0x10
    c.xmm[1] = M128(c.esp + 0x20u);  // 00085F27 movaps xmm1, [esp+0x20]
    ShufPs(c.xmm[0], c.xmm[2], 0x88u);  // 00085F2C shufps xmm0, xmm2, 0x88
    c.xmm[2] = c.xmm[0];  // 00085F30 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[1]);  // 00085F33 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[2];  // 00085F36 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x4Eu);  // 00085F39 shufps xmm3, xmm2, 0x4E
    AddPs(c.xmm[3], c.xmm[2]);  // 00085F3D addps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00085F40 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 00085F43 shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 00085F47 mulps xmm2, xmm1
    c.xmm[4] = c.xmm[2];  // 00085F4A movaps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 00085F4D movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xC9u);  // 00085F50 shufps xmm2, xmm1, 0xC9
    c.xmm[5] = c.xmm[0];  // 00085F54 movaps xmm5, xmm0
    MulPs(c.xmm[5], c.xmm[2]);  // 00085F57 mulps xmm5, xmm2
    c.xmm[2] = c.xmm[5];  // 00085F5A movaps xmm2, xmm5
    SubPs(c.xmm[2], c.xmm[4]);  // 00085F5D subps xmm2, xmm4
    c.xmm[4] = M128(0x8375D0u);  // 00085F60 movaps xmm4, [0x008375D0]
    c.xmm[5] = c.xmm[3];  // 00085F67 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x11u);  // 00085F6A shufps xmm5, xmm3, 0x11
    AddPs(c.xmm[5], c.xmm[3]);  // 00085F6E addps xmm5, xmm3
    c.xmm[3] = c.xmm[2];  // 00085F71 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 00085F74 shufps xmm3, xmm2, 0xC9
    c.xmm[2] = c.xmm[1];  // 00085F78 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 00085F7B shufps xmm2, xmm1, 0xFF
    MulPs(c.xmm[5], c.xmm[4]);  // 00085F7F mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 00085F82 movaps xmm4, xmm0
    MulPs(c.xmm[4], c.xmm[2]);  // 00085F85 mulps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 00085F88 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00085F8B shufps xmm2, xmm0, 0xFF
    MulPs(c.xmm[1], c.xmm[2]);  // 00085F8F mulps xmm1, xmm2
    AddPs(c.xmm[1], c.xmm[4]);  // 00085F92 addps xmm1, xmm4
    c.eax = c.esp + 0x20u;  // 00085F95 lea eax, [esp+0x20]
    AddPs(c.xmm[1], c.xmm[3]);  // 00085F99 addps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[5]);  // 00085F9C subps xmm1, xmm5
    Push(c, c.eax);  // 00085F9F push eax
    c.ecx = c.esp + 0x11u;  // 00085FA0 lea ecx, [esp+0x11]
    M128(c.esp + 0x24u) = c.xmm[1];  // 00085FA4 movaps [esp+0x24], xmm1
    CallAt(c, 0x00086010, 0x00085FAE);  // 00085FA9 call 0x00086010
    c.ecx = R32(c.ebp + 0x8u);  // 00085FAE mov ecx, [ebp+0x08]
    SetLow16(c.ebx, uint32_t(R16(c.eax)));  // 00085FB1 mov bx, word ptr [eax]
    c.edx = c.ecx;  // 00085FB4 mov edx, ecx
    W16(c.edx, uint16_t((c.ebx & 0xFFFF)));  // 00085FB6 mov word ptr [edx], bx
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x2u)));  // 00085FB9 mov al, byte ptr [eax+0x02]
    W8(c.edx + 0x2u, uint8_t((c.eax & 0xFF)));  // 00085FBC mov byte ptr [edx+0x02], al
    c.edx = R32(c.ebp + 0xCu);  // 00085FBF mov edx, [ebp+0x0C]
    c.eax = R32(c.esp + 0x18u);  // 00085FC2 mov eax, [esp+0x18]
    c.ecx = c.ecx + c.edx;  // 00085FC6 add ecx, edx
    c.eax = c.eax - 1u;  // 00085FC8 dec eax
    ua = c.eax;
    W32(c.ebp + 0x8u, c.ecx);  // 00085FC9 mov [ebp+0x08], ecx
    W32(c.esp + 0x18u, c.eax);  // 00085FCC mov [esp+0x18], eax
    if (ua != 0) goto loc_00085E0F;  // 00085FD0 jnz 0x00085E0F
    c.ecx = R32(c.esp + 0x1Cu);  // 00085FD6 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 00085FDA mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 00085FDE mov eax, [esp+0x14]
    W32(c.esi + 0x28u, c.ecx);  // 00085FE2 mov [esi+0x28], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00085FE5 mov ecx, [esp+0x20]
    W32(c.esi, c.ecx);  // 00085FE9 mov [esi], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00085FEB mov ecx, [esp+0x2C]
    W32(c.esi + 0x2Cu, c.edx);  // 00085FEF mov [esi+0x2C], edx
    c.edx = R32(c.esp + 0x24u);  // 00085FF2 mov edx, [esp+0x24]
    W32(c.esi + 0x30u, c.eax);  // 00085FF6 mov [esi+0x30], eax
    c.eax = R32(c.esp + 0x28u);  // 00085FF9 mov eax, [esp+0x28]
    W32(c.esi + 0x4u, c.edx);  // 00085FFD mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 00086000 mov [esi+0x08], eax
    W32(c.esi + 0xCu, c.ecx);  // 00086003 mov [esi+0x0C], ecx
loc_00086006:
    c.edi = Pop(c);  // 00086006 pop edi
    c.esi = Pop(c);  // 00086007 pop esi
    c.ebx = Pop(c);  // 00086008 pop ebx
    c.esp = c.ebp;  // 00086009 mov esp, ebp
    c.ebp = Pop(c);  // 0008600B pop ebp
    return Ret(c, 0x14);  // 0008600C ret 0x14
}

// Quat_ToByte3 (00086010)
// Quat_ToByte3: the quaternion (the argument, aligned; negated through the sign mask [0x007c2100] when its w is
// below [0x0083eafc]) times [0x0083ed88], its x, y and z truncated to bytes at out (ecx)
void Quat_ToByte3(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00086010 push ebp
    c.ebp = c.esp;  // 00086011 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00086013 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 00086016 sub esp, 0x20
    c.edx = R32(c.ebp + 0x8u);  // 00086019 mov edx, [ebp+0x08]
    LoadSS(c, 0, R32(c.edx + 0xCu));  // 0008601C movss xmm0, dword ptr [edx+0x0C]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    c.eax = c.ecx;  // 00086028 mov eax, ecx
    if (!(fa >= fb)) {  // 0008602A jnb 0x00086042
        c.xmm[0] = M128(c.edx);  // 0008602C movaps xmm0, [edx]
        c.xmm[1] = M128(0x7C2100u);  // 0008602F movaps xmm1, [0x007C2100]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00086036 xorps xmm1, xmm0
        M128(c.esp + 0x10u) = c.xmm[1];  // 00086039 movaps [esp+0x10], xmm1
        c.edx = c.esp + 0x10u;  // 0008603E lea edx, [esp+0x10]
    }
    c.ecx = R32(c.edx);  // 00086042 mov ecx, [edx]
    LoadSS(c, 0, R32(0x83ED88u));  // 00086044 movss xmm0, dword ptr [0x0083ED88]
    W32(c.esp, c.ecx);  // 0008604C mov [esp], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0008604F mov ecx, [edx+0x04]
    W32(c.esp + 0x4u, c.ecx);  // 00086052 mov [esp+0x04], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00086056 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00086059 mov edx, [edx+0x0C]
    W32(c.esp + 0x8u, c.ecx);  // 0008605C mov [esp+0x08], ecx
    W32(c.esp + 0xCu, c.edx);  // 00086060 mov [esp+0x0C], edx
    c.xmm[1] = M128(c.esp);  // 00086064 movaps xmm1, [esp]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00086068 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 0008606C mulps xmm1, xmm0
    M128(c.esp) = c.xmm[1];  // 0008606F movaps [esp], xmm1
    c.ecx = uint32_t(sse_cvtt(F(c.esp)));  // 00086073 cvttss2si ecx, [esp]
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x4u)));  // 00086078 cvttss2si edx, [esp+0x04]
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0008607E mov byte ptr [eax], cl
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x8u)));  // 00086080 cvttss2si ecx, [esp+0x08]
    W8(c.eax + 0x1u, uint8_t((c.edx & 0xFF)));  // 00086086 mov byte ptr [eax+0x01], dl
    W8(c.eax + 0x2u, uint8_t((c.ecx & 0xFF)));  // 00086089 mov byte ptr [eax+0x02], cl
    c.esp = c.ebp;  // 0008608C mov esp, ebp
    c.ebp = Pop(c);  // 0008608E pop ebp
    return Ret(c, 0x4);  // 0008608F ret 0x04
}

// NAL_PackedQuat_DecodeBlock (000860A0)
// NAL_Packed16Quat_DecodeBlock / NAL_Packed8Quat_DecodeBlock (stdcall: context, &data, &stream, frames, stride; `esp`
// the entry esp): the data cursor aligned to `dst_align` (1: not at all), the static streams aligned (B + 4, its first
// float the scale); per active channel a quaternion reader in the game's frame (16 aligned, 0x40 below the saved
// ebp) set up on the byte-length-prefixed stream (NAL_QuatReader_Init: frames, stream A's value times B's scale, the
// data, 0) and decoded to the data cursor (`decoder`: frames quaternions, stride apart, the same scale, the shared
// deltas at 0x00906820; NAL_EntropyQuat_DecodeBlock's float decoder takes none), the stream moved past it and the data cursor on by `dst_step`; stream A 4 per channel. The
// group
void NAL_PackedQuat_DecodeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000860A0 push ebp
    c.ebp = c.esp;  // 000860A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000860A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000860A6 sub esp, 0x54
    Push(c, c.ebx);  // 000860A9 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 000860AA mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebx + 0xCu);  // 000860AD mov ecx, [ebx+0x0C]
    c.eax = R32(c.ebx + 0x8u);  // 000860B0 mov eax, [ebx+0x08]
    Push(c, c.esi);  // 000860B3 push esi
    Push(c, c.edi);  // 000860B4 push edi
    c.edi = R32(c.ecx);  // 000860B5 mov edi, [ecx]
    c.edi = c.edi + 0x3u;  // 000860B7 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 000860BA and edi, 0xFFFFFFFC
    c.edx = c.edi + 0x4u;  // 000860BD lea edx, [edi+0x04]
    W32(c.ecx, c.edx);  // 000860C0 mov [ecx], edx
    c.ecx = R32(c.eax);  // 000860C2 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 000860C4 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000860C7 and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 000860CA mov [eax], ecx
    W32(c.esp + 0x14u, c.eax);  // 000860CC mov [esp+0x14], eax
    c.eax = R32(c.ebx + 0x4u);  // 000860D0 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000860D3 mov ecx, [eax+0x28]
    c.edx = 0u;  // 000860D6 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 000860DA mov [esp+0x18], edx
    if (int32_t(ua) <= 0) goto loc_000861A2;  // 000860DE jle 0x000861A2
    c.esi = R32(c.ebp + 0x10u);  // 000860E4 mov esi, [ebp+0x10]
loc_000860E7:
    c.ecx = R32(c.eax + 0x24u);  // 000860E7 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 000860EA add ecx, edx
    c.eax = c.ecx;  // 000860EC mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000860EE cdq
    c.edx = c.edx & 0x1Fu;  // 000860EF and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000860F2 add eax, edx
    c.edx = R32(c.ebx);  // 000860F4 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 000860F6 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000860F9 and ecx, 0x1F
    c.ebx = 0x1u;  // 000860FC mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 00086101 shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00086103 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) != 0) {  // 00086109 jz 0x0008617D
        c.eax = R32(c.esp + 0x14u);  // 0008610B mov eax, [esp+0x14]
        c.ebx = R32(c.eax);  // 0008610F mov ebx, [eax]
        c.ecx = R32(c.ebp + 0xCu);  // 00086111 mov ecx, [ebp+0x0C]
        c.edx = R32(c.ecx);  // 00086114 mov edx, [ecx]
        c.eax = R32(c.esi);  // 00086116 mov eax, [esi]
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00086118 mov cl, byte ptr [eax]
        Push(c, 0x0u);  // 0008611A push 0x00
        c.eax = c.eax + 1u;  // 0008611C inc eax
        Push(c, c.eax);  // 0008611D push eax
        W32(c.esi, c.eax);  // 0008611E mov [esi], eax
        LoadSS(c, 0, R32(c.ebx));  // 00086120 movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00086124 mulss xmm0, [edi]
        Push(c, c.ecx);  // 00086128 push ecx
        W32(c.esp + 0x28u, c.edx);  // 00086129 mov [esp+0x28], edx
        c.edx = R32(c.ebp + 0x14u);  // 0008612D mov edx, [ebp+0x14]
        W8(c.esp + 0x1Fu, uint8_t((c.ecx & 0xFF)));  // 00086130 mov byte ptr [esp+0x1F], cl
        W32(c.esp, c.xmm[0].u[0]);  // 00086134 movss [esp], xmm0
        Push(c, c.edx);  // 00086139 push edx
        c.ecx = c.esp + 0x30u;  // 0008613A lea ecx, [esp+0x30]
        CallAt(c, 0x000843C0, 0x00086143);  // 0008613E call 0x000843C0
        LoadSS(c, 0, R32(c.ebx));  // 00086143 movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00086147 mulss xmm0, [edi]
        c.eax = R32(c.ebp + 0x14u);  // 0008614B mov eax, [ebp+0x14]
        c.edx = R32(c.esp + 0x1Cu);  // 0008614E mov edx, [esp+0x1C]
        Push(c, 0x906820u);  // 00086152 push 0x906820
        Push(c, c.ecx);  // 00086157 push ecx
        c.ecx = R32(c.ebp + 0x18u);  // 00086158 mov ecx, [ebp+0x18]
        W32(c.esp, c.xmm[0].u[0]);  // 0008615B movss [esp], xmm0
        Push(c, c.eax);  // 00086160 push eax
        Push(c, c.ecx);  // 00086161 push ecx
        Push(c, c.edx);  // 00086162 push edx
        c.ecx = c.esp + 0x34u;  // 00086163 lea ecx, [esp+0x34]
        CallAt(c, 0x00085BA0, 0x0008616C);  // 00086167 call 0x00085BA0
        c.eax = uint32_t(R8(c.esp + 0x13u));  // 0008616C movzx eax, byte ptr [esp+0x13]
        c.edx = R32(c.esi);  // 00086171 mov edx, [esi]
        c.edx = c.edx + c.eax;  // 00086173 add edx, eax
        c.eax = R32(c.ebp + 0xCu);  // 00086175 mov eax, [ebp+0x0C]
        W32(c.esi, c.edx);  // 00086178 mov [esi], edx
        W32(c.eax, R32(c.eax) + 0x3u);  // 0008617A add dword ptr [eax], 0x03
    }
    c.eax = R32(c.esp + 0x14u);  // 0008617D mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 00086181 mov ecx, [eax]
    c.ebx = R32(c.ebp + 0x8u);  // 00086183 mov ebx, [ebp+0x08]
    c.edx = R32(c.esp + 0x18u);  // 00086186 mov edx, [esp+0x18]
    c.ecx = c.ecx + 0x4u;  // 0008618A add ecx, 0x04
    W32(c.eax, c.ecx);  // 0008618D mov [eax], ecx
    c.eax = R32(c.ebx + 0x4u);  // 0008618F mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00086192 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00086195 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 00086198 mov [esp+0x18], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000860E7;  // 0008619C jl 0x000860E7
loc_000861A2:
    c.edi = Pop(c);  // 000861A2 pop edi
    c.esi = Pop(c);  // 000861A3 pop esi
    c.ebx = Pop(c);  // 000861A4 pop ebx
    c.esp = c.ebp;  // 000861A5 mov esp, ebp
    c.ebp = Pop(c);  // 000861A7 pop ebp
    return Ret(c, 0x14);  // 000861A8 ret 0x14
}

// NAL_Packed16Quat_DecodeFrames_000861B0 (000861B0)
// NAL_Packed16Quat_DecodeFrames / NAL_Packed8Quat_DecodeFrames: the readers' cursor aligned to 16, dst to 2 (the
// byte one: not at all), the static streams aligned (B + 4, its first float the scale; the Packed16 one leaves the
// start in dst's argument slot); the decoder NAL_QuatReader_DecodeFrames (DecodeByteFrames, dst on by 3); per active channel `count` quaternions decoded
// by the reader at the readers' cursor (NAL_QuatReader_DecodeFrames, scaled by stream A's value times B's scale,
// with the deltas) to dst, `stride` apart, the readers' cursor on by 0x40 and dst by 8; stream A 4 per channel. The
// channel index in the readers' argument slot. The group
void NAL_Packed16Quat_DecodeFrames_000861B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000861B0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000861B1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 000861B5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 000861B6 mov ebp, [esp+0x0C]
    c.ecx = R32(c.ebp + 0xCu);  // 000861BA mov ecx, [ebp+0x0C]
    Push(c, c.esi);  // 000861BD push esi
    c.esi = R32(c.ebp + 0x8u);  // 000861BE mov esi, [ebp+0x08]
    Push(c, c.edi);  // 000861C1 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 000861C2 mov edi, [esp+0x1C]
    c.eax = R32(c.edi);  // 000861C6 mov eax, [edi]
    c.eax = c.eax + 0xFu;  // 000861C8 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000861CB and eax, 0xFFFFFFF0
    W32(c.edi, c.eax);  // 000861CE mov [edi], eax
    c.edx = R32(c.ebx);  // 000861D0 mov edx, [ebx]
    c.edx = c.edx + 1u;  // 000861D2 inc edx
    c.edx = c.edx & 0xFFFFFFFEu;  // 000861D3 and edx, 0xFFFFFFFE
    W32(c.ebx, c.edx);  // 000861D6 mov [ebx], edx
    c.eax = R32(c.ecx);  // 000861D8 mov eax, [ecx]
    c.eax = c.eax + 0x3u;  // 000861DA add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000861DD and eax, 0xFFFFFFFC
    W32(c.esp + 0x18u, c.eax);  // 000861E0 mov [esp+0x18], eax
    c.eax = c.eax + 0x4u;  // 000861E4 add eax, 0x04
    W32(c.ecx, c.eax);  // 000861E7 mov [ecx], eax
    c.eax = R32(c.esi);  // 000861E9 mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 000861EB add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000861EE and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 000861F1 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 000861F3 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000861F6 mov ecx, [eax+0x28]
    c.edx = 0u;  // 000861F9 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 000861FD mov [esp+0x1C], edx
    if (int32_t(ua) <= 0) goto loc_00086279;  // 00086201 jle 0x00086279
loc_00086203:
    c.ecx = R32(c.eax + 0x24u);  // 00086203 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00086206 add ecx, edx
    c.eax = c.ecx;  // 00086208 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008620A cdq
    c.edx = c.edx & 0x1Fu;  // 0008620B and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008620E add eax, edx
    c.edx = R32(c.ebp);  // 00086210 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00086213 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00086216 and ecx, 0x1F
    c.ebp = 0x1u;  // 00086219 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008621E shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00086220 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00086226 jz 0x0008625B
        c.eax = R32(c.esp + 0x20u);  // 00086228 mov eax, [esp+0x20]
        c.ecx = R32(c.esi);  // 0008622C mov ecx, [esi]
        LoadSS(c, 0, R32(c.ecx));  // 0008622E movss xmm0, dword ptr [ecx]
        c.edx = R32(c.esp + 0x18u);  // 00086232 mov edx, [esp+0x18]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx));  // 00086236 mulss xmm0, [edx]
        c.edx = R32(c.ebx);  // 0008623A mov edx, [ebx]
        Push(c, c.eax);  // 0008623C push eax
        c.eax = R32(c.esp + 0x2Cu);  // 0008623D mov eax, [esp+0x2C]
        Push(c, c.ecx);  // 00086241 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 00086242 mov ecx, [esp+0x34]
        W32(c.esp, c.xmm[0].u[0]);  // 00086246 movss [esp], xmm0
        Push(c, c.eax);  // 0008624B push eax
        Push(c, c.ecx);  // 0008624C push ecx
        c.ecx = R32(c.edi);  // 0008624D mov ecx, [edi]
        Push(c, c.edx);  // 0008624F push edx
        CallAt(c, 0x00086280, 0x00086255);  // 00086250 call 0x00086280
        W32(c.edi, R32(c.edi) + 0x40u);  // 00086255 add dword ptr [edi], 0x40
        W32(c.ebx, R32(c.ebx) + 0x8u);  // 00086258 add dword ptr [ebx], 0x08
    }
    c.eax = R32(c.esi);  // 0008625B mov eax, [esi]
    c.ebp = R32(c.esp + 0x14u);  // 0008625D mov ebp, [esp+0x14]
    c.edx = R32(c.esp + 0x1Cu);  // 00086261 mov edx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 00086265 add eax, 0x04
    W32(c.esi, c.eax);  // 00086268 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0008626A mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008626D mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00086270 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 00086273 mov [esp+0x1C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00086203;  // 00086277 jl 0x00086203
loc_00086279:
    c.edi = Pop(c);  // 00086279 pop edi
    c.esi = Pop(c);  // 0008627A pop esi
    c.ebp = Pop(c);  // 0008627B pop ebp
    c.ebx = Pop(c);  // 0008627C pop ebx
    return Ret(c, 0x1C);  // 0008627D ret 0x1C
}

// NAL_EntropyPosOri_BeginBlock_00086850 (00086850)
// NAL_EntropyPosOri_BeginBlock / NAL_EntropyTrajPosOri_BeginBlock / NAL_Packed16EntropyIKSpin_BeginBlock: the
// readers' cursor aligned to 16, the static streams aligned (B + 4, stream A's old cursor kept, then B aligned to
// `b_align`); per active channel the class's BeginChannel (the readers at the cursor, stream, frames, A's old cursor,
// B's aligned start, A, B), the cursor on by `step` and B by `b_step`; stream A `a_step` per channel. The channel
// index at `counter`. The group
void NAL_EntropyPosOri_BeginBlock_00086850(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00086850 sub esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 00086853 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 00086857 mov ecx, [eax]
    Push(c, c.ebx);  // 00086859 push ebx
    c.ecx = c.ecx + 0xFu;  // 0008685A add ecx, 0x0F
    Push(c, c.ebp);  // 0008685D push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008685E mov ebp, [esp+0x14]
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00086862 and ecx, 0xFFFFFFF0
    Push(c, c.esi);  // 00086865 push esi
    c.esi = R32(c.ebp + 0xCu);  // 00086866 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 00086869 push edi
    c.edi = R32(c.ebp + 0x8u);  // 0008686A mov edi, [ebp+0x08]
    W32(c.eax, c.ecx);  // 0008686D mov [eax], ecx
    c.ebx = R32(c.esi);  // 0008686F mov ebx, [esi]
    c.ebx = c.ebx + 0x3u;  // 00086871 add ebx, 0x03
    c.ebx = c.ebx & 0xFFFFFFFCu;  // 00086874 and ebx, 0xFFFFFFFC
    W32(c.esi, c.ebx);  // 00086877 mov [esi], ebx
    c.edx = R32(c.edi);  // 00086879 mov edx, [edi]
    c.eax = c.ebx + 0x4u;  // 0008687B lea eax, [ebx+0x04]
    W32(c.esi, c.eax);  // 0008687E mov [esi], eax
    c.ecx = R32(c.edi);  // 00086880 mov ecx, [edi]
    c.ecx = c.ecx + 0x3u;  // 00086882 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00086885 and ecx, 0xFFFFFFFC
    W32(c.edi, c.ecx);  // 00086888 mov [edi], ecx
    c.eax = R32(c.ebp + 0x4u);  // 0008688A mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008688D mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 00086890 mov [esp+0x14], edx
    c.edx = 0u;  // 00086894 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00086898 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_00086915;  // 0008689C jle 0x00086915
    // 0008689E mov edi, edi (filler)
loc_000868A0:
    c.ecx = R32(c.eax + 0x24u);  // 000868A0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 000868A3 add ecx, edx
    c.eax = c.ecx;  // 000868A5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000868A7 cdq
    c.edx = c.edx & 0x1Fu;  // 000868A8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000868AB add eax, edx
    c.edx = R32(c.ebp);  // 000868AD mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 000868B0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000868B3 and ecx, 0x1F
    c.ebp = 0x1u;  // 000868B6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000868BB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000868BD sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000868C3 jz 0x000868F7
        c.eax = R32(c.esi);  // 000868C5 mov eax, [esi]
        c.ecx = R32(c.edi);  // 000868C7 mov ecx, [edi]
        c.edx = R32(c.esp + 0x14u);  // 000868C9 mov edx, [esp+0x14]
        c.ebp = R32(c.esp + 0x20u);  // 000868CD mov ebp, [esp+0x20]
        Push(c, c.eax);  // 000868D1 push eax
        c.eax = R32(c.esp + 0x2Cu);  // 000868D2 mov eax, [esp+0x2C]
        Push(c, c.ecx);  // 000868D6 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 000868D7 mov ecx, [esp+0x2C]
        Push(c, c.ebx);  // 000868DB push ebx
        Push(c, c.edx);  // 000868DC push edx
        c.edx = R32(c.ebp);  // 000868DD mov edx, [ebp]
        Push(c, c.eax);  // 000868E0 push eax
        Push(c, c.ecx);  // 000868E1 push ecx
        Push(c, c.edx);  // 000868E2 push edx
        CallAt(c, 0x00086920, 0x000868E8);  // 000868E3 call 0x00086920
        W32(c.ebp, R32(c.ebp) + 0xC0u);  // 000868E8 add dword ptr [ebp], 0xC0
        c.eax = R32(c.esi);  // 000868EF mov eax, [esi]
        c.esp = c.esp + 0x1Cu;  // 000868F1 add esp, 0x1C
        c.eax = c.eax + 1u;  // 000868F4 inc eax
        W32(c.esi, c.eax);  // 000868F5 mov [esi], eax
    }
    c.eax = R32(c.edi);  // 000868F7 mov eax, [edi]
    c.ebp = R32(c.esp + 0x1Cu);  // 000868F9 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 000868FD mov edx, [esp+0x10]
    c.eax = c.eax + 0x14u;  // 00086901 add eax, 0x14
    W32(c.edi, c.eax);  // 00086904 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00086906 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00086909 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0008690C inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0008690F mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000868A0;  // 00086913 jl 0x000868A0
loc_00086915:
    c.edi = Pop(c);  // 00086915 pop edi
    c.esi = Pop(c);  // 00086916 pop esi
    c.ebp = Pop(c);  // 00086917 pop ebp
    c.ebx = Pop(c);  // 00086918 pop ebx
    c.esp = c.esp + 0x8u;  // 00086919 add esp, 0x08
    return Ret(c, 0x10);  // 0008691C ret 0x10
}

// NAL_Packed16EntropyIKSpin_BeginChannel (00086920)
// NAL_Packed16EntropyIKSpin_BeginChannel (cdecl: reader, &stream, frames, -, &scale, block, &flag): byte-length-prefixed
// streams at the stream cursor, each length kept in the flag's argument slot. The first goes to NAL_QuatReader_Init
// (when the reader is not null: frames, the block's +0x10 times the scale, the data and 0); with the flag set, four
// entropy readers at +0x80..+0xB0 get the next four, else a second quaternion reader at +0x40 and one entropy reader
// at +0x80. The callees run at the game's esp. Returns the cursor
void NAL_Packed16EntropyIKSpin_BeginChannel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x1Cu);  // 00086920 mov eax, [esp+0x1C]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00086924 mov cl, byte ptr [eax]
    Push(c, c.ebx);  // 00086926 push ebx
    Push(c, c.ebp);  // 00086927 push ebp
    Push(c, c.esi);  // 00086928 push esi
    c.esi = R32(c.esp + 0x14u);  // 00086929 mov esi, [esp+0x14]
    c.ebx = 0u;  // 0008692D xor ebx, ebx
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.edi);  // 00086931 push edi
    c.edi = R32(c.esp + 0x14u);  // 00086932 mov edi, [esp+0x14]
    if (ua != ub) {  // 00086936 jz 0x00086A26
        c.ecx = R32(c.esi);  // 0008693C mov ecx, [esi]
        SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0008693E mov dl, byte ptr [ecx]
        W8(c.esp + 0x2Cu, uint8_t((c.edx & 0xFF)));  // 00086940 mov byte ptr [esp+0x2C], dl
        c.edx = c.ecx;  // 00086944 mov edx, ecx
        c.edx = c.edx + 1u;  // 00086946 inc edx
        ua = c.edi; ub = c.ebx;
        W32(c.esi, c.edx);  // 00086949 mov [esi], edx
        c.eax = c.edx;  // 0008694B mov eax, edx
        if (ua != ub) {  // 0008694D jz 0x00086974
            c.ecx = R32(c.esp + 0x24u);  // 0008694F mov ecx, [esp+0x24]
            c.edx = R32(c.esp + 0x1Cu);  // 00086953 mov edx, [esp+0x1C]
            Push(c, c.ebx);  // 00086957 push ebx
            Push(c, c.eax);  // 00086958 push eax
            c.eax = R32(c.esp + 0x30u);  // 00086959 mov eax, [esp+0x30]
            LoadSS(c, 0, R32(c.eax + 0x10u));  // 0008695D movss xmm0, dword ptr [eax+0x10]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 00086962 mulss xmm0, [ecx]
            Push(c, c.ecx);  // 00086966 push ecx
            W32(c.esp, c.xmm[0].u[0]);  // 00086967 movss [esp], xmm0
            Push(c, c.edx);  // 0008696C push edx
            c.ecx = c.edi;  // 0008696D mov ecx, edi
            CallAt(c, 0x000843C0, 0x00086974);  // 0008696F call 0x000843C0
        }
        c.eax = uint32_t(R8(c.esp + 0x2Cu));  // 00086974 movzx eax, byte ptr [esp+0x2C]
        c.ecx = R32(c.esi);  // 00086979 mov ecx, [esi]
        c.ecx = c.ecx + c.eax;  // 0008697B add ecx, eax
        c.eax = c.ecx;  // 0008697D mov eax, ecx
        W32(c.esi, c.ecx);  // 0008697F mov [esi], ecx
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00086981 mov cl, byte ptr [eax]
        c.ebp = c.eax;  // 00086983 mov ebp, eax
        c.ebp = c.ebp + 1u;  // 00086985 inc ebp
        c.eax = c.edi + 0x80u;  // 00086986 lea eax, [edi+0x80]
        ua = c.eax; ub = c.ebx;
        W32(c.esi, c.ebp);  // 0008698E mov [esi], ebp
        if (ua != ub) {  // 00086990 jz 0x0008699F
            W32(c.eax, c.ebp);  // 00086992 mov [eax], ebp
            W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00086994 mov byte ptr [eax+0x04], bl
            W8(c.eax + 0x5u, uint8_t(0xFFu));  // 00086997 mov byte ptr [eax+0x05], 0xFF
            W16(c.eax + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 0008699B mov word ptr [eax+0x06], bx
        }
        c.eax = R32(c.esi);  // 0008699F mov eax, [esi]
        c.ecx = (c.ecx & 0xFF);  // 000869A1 movzx ecx, cl
        c.eax = c.eax + c.ecx;  // 000869A4 add eax, ecx
        W32(c.esi, c.eax);  // 000869A6 mov [esi], eax
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000869A8 mov cl, byte ptr [eax]
        c.ebp = c.eax;  // 000869AA mov ebp, eax
        c.ebp = c.ebp + 1u;  // 000869AC inc ebp
        c.eax = c.edi + 0x90u;  // 000869AD lea eax, [edi+0x90]
        ua = c.eax; ub = c.ebx;
        W32(c.esi, c.ebp);  // 000869B5 mov [esi], ebp
        if (ua != ub) {  // 000869B7 jz 0x000869C6
            W32(c.eax, c.ebp);  // 000869B9 mov [eax], ebp
            W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 000869BB mov byte ptr [eax+0x04], bl
            W8(c.eax + 0x5u, uint8_t(0xFFu));  // 000869BE mov byte ptr [eax+0x05], 0xFF
            W16(c.eax + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 000869C2 mov word ptr [eax+0x06], bx
        }
        c.eax = R32(c.esi);  // 000869C6 mov eax, [esi]
        c.edx = (c.ecx & 0xFF);  // 000869C8 movzx edx, cl
        c.eax = c.eax + c.edx;  // 000869CB add eax, edx
        W32(c.esi, c.eax);  // 000869CD mov [esi], eax
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000869CF mov cl, byte ptr [eax]
        c.ebp = c.eax;  // 000869D1 mov ebp, eax
        c.ebp = c.ebp + 1u;  // 000869D3 inc ebp
        c.eax = c.edi + 0xA0u;  // 000869D4 lea eax, [edi+0xA0]
        ua = c.eax; ub = c.ebx;
        W32(c.esi, c.ebp);  // 000869DC mov [esi], ebp
        if (ua != ub) {  // 000869DE jz 0x000869ED
            W32(c.eax, c.ebp);  // 000869E0 mov [eax], ebp
            W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 000869E2 mov byte ptr [eax+0x04], bl
            W8(c.eax + 0x5u, uint8_t(0xFFu));  // 000869E5 mov byte ptr [eax+0x05], 0xFF
            W16(c.eax + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 000869E9 mov word ptr [eax+0x06], bx
        }
        c.eax = (c.ecx & 0xFF);  // 000869ED movzx eax, cl
        c.ecx = R32(c.esi);  // 000869F0 mov ecx, [esi]
        c.ecx = c.ecx + c.eax;  // 000869F2 add ecx, eax
        c.eax = c.ecx;  // 000869F4 mov eax, ecx
        W32(c.esi, c.ecx);  // 000869F6 mov [esi], ecx
        SetLow8(c.edx, uint32_t(R8(c.eax)));  // 000869F8 mov dl, byte ptr [eax]
        c.ebp = c.ecx;  // 000869FA mov ebp, ecx
        c.ebp = c.ebp + 1u;  // 000869FC inc ebp
        c.eax = c.edi + 0xB0u;  // 000869FD lea eax, [edi+0xB0]
        ua = c.eax; ub = c.ebx;
        W32(c.esi, c.ebp);  // 00086A05 mov [esi], ebp
        c.ecx = c.ebp;  // 00086A07 mov ecx, ebp
        if (ua != ub) {  // 00086A09 jz 0x00086A18
            W32(c.eax, c.ecx);  // 00086A0B mov [eax], ecx
            W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00086A0D mov byte ptr [eax+0x04], bl
            W8(c.eax + 0x5u, uint8_t(0xFFu));  // 00086A10 mov byte ptr [eax+0x05], 0xFF
            W16(c.eax + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 00086A14 mov word ptr [eax+0x06], bx
        }
        c.eax = R32(c.esi);  // 00086A18 mov eax, [esi]
        c.ecx = (c.edx & 0xFF);  // 00086A1A movzx ecx, dl
        c.edi = Pop(c);  // 00086A1D pop edi
        c.eax = c.eax + c.ecx;  // 00086A1E add eax, ecx
        W32(c.esi, c.eax);  // 00086A20 mov [esi], eax
        c.esi = Pop(c);  // 00086A22 pop esi
        c.ebp = Pop(c);  // 00086A23 pop ebp
        c.ebx = Pop(c);  // 00086A24 pop ebx
        return Ret(c);  // 00086A25 ret
    }
    c.edx = R32(c.esi);  // 00086A26 mov edx, [esi]
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 00086A28 mov al, byte ptr [edx]
    c.ebp = R32(c.esp + 0x28u);  // 00086A2A mov ebp, [esp+0x28]
    c.edx = c.edx + 1u;  // 00086A2E inc edx
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 00086A31 mov byte ptr [esp+0x2C], al
    W32(c.esi, c.edx);  // 00086A35 mov [esi], edx
    c.eax = c.edx;  // 00086A37 mov eax, edx
    if (ua != ub) {  // 00086A39 jz 0x00086A5C
        c.ecx = R32(c.esp + 0x24u);  // 00086A3B mov ecx, [esp+0x24]
        LoadSS(c, 0, R32(c.ebp + 0x10u));  // 00086A3F movss xmm0, dword ptr [ebp+0x10]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 00086A44 mulss xmm0, [ecx]
        c.edx = R32(c.esp + 0x1Cu);  // 00086A48 mov edx, [esp+0x1C]
        Push(c, c.ebx);  // 00086A4C push ebx
        Push(c, c.eax);  // 00086A4D push eax
        Push(c, c.ecx);  // 00086A4E push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00086A4F movss [esp], xmm0
        Push(c, c.edx);  // 00086A54 push edx
        c.ecx = c.edi;  // 00086A55 mov ecx, edi
        CallAt(c, 0x000843C0, 0x00086A5C);  // 00086A57 call 0x000843C0
    }
    c.eax = uint32_t(R8(c.esp + 0x2Cu));  // 00086A5C movzx eax, byte ptr [esp+0x2C]
    c.ecx = R32(c.esi);  // 00086A61 mov ecx, [esi]
    c.ecx = c.ecx + c.eax;  // 00086A63 add ecx, eax
    c.eax = c.ecx;  // 00086A65 mov eax, ecx
    W32(c.esi, c.ecx);  // 00086A67 mov [esi], ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00086A69 mov cl, byte ptr [eax]
    W8(c.esp + 0x2Cu, uint8_t((c.ecx & 0xFF)));  // 00086A6B mov byte ptr [esp+0x2C], cl
    c.eax = c.eax + 1u;  // 00086A6F inc eax
    c.ecx = c.edi + 0x40u;  // 00086A70 lea ecx, [edi+0x40]
    ua = c.ecx; ub = c.ebx;
    W32(c.esi, c.eax);  // 00086A75 mov [esi], eax
    if (ua != ub) {  // 00086A77 jz 0x00086A98
        c.edx = R32(c.esp + 0x24u);  // 00086A79 mov edx, [esp+0x24]
        LoadSS(c, 0, R32(c.ebp + 0x10u));  // 00086A7D movss xmm0, dword ptr [ebp+0x10]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx));  // 00086A82 mulss xmm0, [edx]
        Push(c, c.ebx);  // 00086A86 push ebx
        Push(c, c.eax);  // 00086A87 push eax
        c.eax = R32(c.esp + 0x24u);  // 00086A88 mov eax, [esp+0x24]
        Push(c, c.ecx);  // 00086A8C push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00086A8D movss [esp], xmm0
        Push(c, c.eax);  // 00086A92 push eax
        CallAt(c, 0x000843C0, 0x00086A98);  // 00086A93 call 0x000843C0
    }
    c.ecx = uint32_t(R8(c.esp + 0x2Cu));  // 00086A98 movzx ecx, byte ptr [esp+0x2C]
    c.eax = R32(c.esi);  // 00086A9D mov eax, [esi]
    c.eax = c.eax + c.ecx;  // 00086A9F add eax, ecx
    W32(c.esi, c.eax);  // 00086AA1 mov [esi], eax
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00086AA3 mov dl, byte ptr [eax]
    c.ebp = c.eax;  // 00086AA5 mov ebp, eax
    c.ebp = c.ebp + 1u;  // 00086AA7 inc ebp
    c.eax = c.edi + 0x80u;  // 00086AA8 lea eax, [edi+0x80]
    ua = c.eax; ub = c.ebx;
    W32(c.esi, c.ebp);  // 00086AB0 mov [esi], ebp
    c.ecx = c.ebp;  // 00086AB2 mov ecx, ebp
    if (ua != ub) {  // 00086AB4 jz 0x00086AC3
        W32(c.eax, c.ecx);  // 00086AB6 mov [eax], ecx
        W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00086AB8 mov byte ptr [eax+0x04], bl
        W8(c.eax + 0x5u, uint8_t(0xFFu));  // 00086ABB mov byte ptr [eax+0x05], 0xFF
        W16(c.eax + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 00086ABF mov word ptr [eax+0x06], bx
    }
    c.eax = R32(c.esi);  // 00086AC3 mov eax, [esi]
    c.edx = (c.edx & 0xFF);  // 00086AC5 movzx edx, dl
    c.edi = Pop(c);  // 00086AC8 pop edi
    c.eax = c.eax + c.edx;  // 00086AC9 add eax, edx
    W32(c.esi, c.eax);  // 00086ACB mov [esi], eax
    c.esi = Pop(c);  // 00086ACD pop esi
    c.ebp = Pop(c);  // 00086ACE pop ebp
    c.ebx = Pop(c);  // 00086ACF pop ebx
    return Ret(c);  // 00086AD0 ret
}

// NAL_Float1_Blend (0008B830)
// NAL_Float1_Blend / NAL_Float1_BlendWeighted (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count
// floats a * (1 - t) + b * t (SSE) into dst, t from the weights' cursor (on by 4 per float) for the weighted one.
// From four on the game unrolls by four, its loop state in the argument slots. xmm0 1 - t (weighted: 1), xmm1 t
// (weighted: the last sum), then the last sum and term in xmm2 and xmm3 as the game leaves them. eax as the game
// leaves it
void NAL_Float1_Blend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 0, R32(0x83EB20u));  // 0008B830 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0008B838 movss xmm1, dword ptr [esp+0x14]
    c.ecx = R32(c.esp + 0x8u);  // 0008B83E mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 0008B842 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 0008B846 mov eax, [esp+0x10]
    Push(c, c.esi);  // 0008B84A push esi
    c.esi = R32(c.esp + 0x8u);  // 0008B84B mov esi, [esp+0x08]
    Push(c, c.edi);  // 0008B84F push edi
    c.edi = 0u;  // 0008B850 xor edi, edi
    ua = c.esi; ub = 0x4u;
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0008B855 subss xmm0, xmm1
    if (int32_t(ua) < int32_t(ub)) goto loc_0008B911;  // 0008B859 jl 0x0008B911
    Push(c, c.ebx);  // 0008B85F push ebx
    c.esi = c.eax;  // 0008B860 mov esi, eax
    c.ebx = c.ecx;  // 0008B862 mov ebx, ecx
    c.ebx = c.ebx - c.esi;  // 0008B864 sub ebx, esi
    c.esi = c.edx;  // 0008B866 mov esi, edx
    c.esi = c.esi - c.ecx;  // 0008B868 sub esi, ecx
    W32(c.esp + 0x1Cu, c.esi);  // 0008B86A mov [esp+0x1C], esi
    c.esi = R32(c.esp + 0x10u);  // 0008B86E mov esi, [esp+0x10]
    c.esi = c.esi + 0xFFFFFFFCu;  // 0008B872 add esi, 0xFFFFFFFC
    c.edi = c.edx;  // 0008B875 mov edi, edx
    c.esi = c.esi >> 2u;  // 0008B877 shr esi, 0x02
    c.edi = c.edi - c.eax;  // 0008B87A sub edi, eax
    Push(c, c.ebp);  // 0008B87C push ebp
    c.esi = c.esi + 1u;  // 0008B87D inc esi
    c.ebp = c.esi * 4;  // 0008B87E lea ebp, [esi*4]
    W32(c.esp + 0x18u, c.ebp);  // 0008B885 mov [esp+0x18], ebp
    c.ebp = R32(c.esp + 0x20u);  // 0008B889 mov ebp, [esp+0x20]
    // 0008B88D lea ecx, [ecx] (filler)
loc_0008B890:
    LoadSS(c, 2, R32(c.eax));  // 0008B890 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008B894 mulss xmm2, xmm1
    c.xmm[3] = c.xmm[0];  // 0008B898 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.edx));  // 0008B89B mulss xmm3, [edx]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0008B89F addss xmm2, xmm3
    W32(c.ecx, c.xmm[2].u[0]);  // 0008B8A3 movss [ecx], xmm2
    LoadSS(c, 2, R32(c.edi + c.eax * 1 + 0x4u));  // 0008B8A7 movss xmm2, dword ptr [edi+eax*1+0x04]
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 0008B8AD movss xmm3, dword ptr [eax+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008B8B2 mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0008B8B6 mulss xmm3, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0008B8BA addss xmm2, xmm3
    W32(c.ebx + c.eax * 1 + 0x4u, c.xmm[2].u[0]);  // 0008B8BE movss [ebx+eax*1+0x04], xmm2
    LoadSS(c, 2, R32(c.ecx + c.ebp * 1 + 0x8u));  // 0008B8C4 movss xmm2, dword ptr [ecx+ebp*1+0x08]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 0008B8CA movss xmm3, dword ptr [eax+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008B8CF mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0008B8D3 mulss xmm3, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0008B8D7 addss xmm2, xmm3
    W32(c.ecx + 0x8u, c.xmm[2].u[0]);  // 0008B8DB movss [ecx+0x08], xmm2
    LoadSS(c, 2, R32(c.edx + 0xCu));  // 0008B8E0 movss xmm2, dword ptr [edx+0x0C]
    LoadSS(c, 3, R32(c.eax + 0xCu));  // 0008B8E5 movss xmm3, dword ptr [eax+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008B8EA mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0008B8EE mulss xmm3, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0008B8F2 addss xmm2, xmm3
    W32(c.ecx + 0xCu, c.xmm[2].u[0]);  // 0008B8F6 movss [ecx+0x0C], xmm2
    c.ecx = c.ecx + 0x10u;  // 0008B8FB add ecx, 0x10
    c.edx = c.edx + 0x10u;  // 0008B8FE add edx, 0x10
    c.eax = c.eax + 0x10u;  // 0008B901 add eax, 0x10
    c.esi = c.esi - 1u;  // 0008B904 dec esi
    if (c.esi != 0) goto loc_0008B890;  // 0008B905 jnz 0x0008B890
    c.esi = R32(c.esp + 0x14u);  // 0008B907 mov esi, [esp+0x14]
    c.edi = R32(c.esp + 0x18u);  // 0008B90B mov edi, [esp+0x18]
    c.ebp = Pop(c);  // 0008B90F pop ebp
    c.ebx = Pop(c);  // 0008B910 pop ebx
loc_0008B911:
    if (int32_t(c.edi) >= int32_t(c.esi)) goto loc_0008B943;  // 0008B913 jnl 0x0008B943
    c.esi = c.esi - c.edi;  // 0008B915 sub esi, edi
    goto loc_0008B920;  // 0008B917 jmp 0x0008B920
loc_0008B920:
    LoadSS(c, 2, R32(c.eax));  // 0008B920 movss xmm2, dword ptr [eax]
    c.xmm[3] = c.xmm[0];  // 0008B924 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.edx));  // 0008B927 mulss xmm3, [edx]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008B92B mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0008B92F addss xmm2, xmm3
    W32(c.ecx, c.xmm[2].u[0]);  // 0008B933 movss [ecx], xmm2
    c.ecx = c.ecx + 0x4u;  // 0008B937 add ecx, 0x04
    c.edx = c.edx + 0x4u;  // 0008B93A add edx, 0x04
    c.eax = c.eax + 0x4u;  // 0008B93D add eax, 0x04
    c.esi = c.esi - 1u;  // 0008B940 dec esi
    if (c.esi != 0) goto loc_0008B920;  // 0008B941 jnz 0x0008B920
loc_0008B943:
    c.edi = Pop(c);  // 0008B943 pop edi
    c.esi = Pop(c);  // 0008B944 pop esi
    return Ret(c, 0x14);  // 0008B945 ret 0x14
}

// NAL_Float1_Blend_0008B950 (0008B950)
// NAL_Float1_Blend / NAL_Float1_BlendWeighted (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count
// floats a * (1 - t) + b * t (SSE) into dst, t from the weights' cursor (on by 4 per float) for the weighted one.
// From four on the game unrolls by four, its loop state in the argument slots. xmm0 1 - t (weighted: 1), xmm1 t
// (weighted: the last sum), then the last sum and term in xmm2 and xmm3 as the game leaves them. eax as the game
// leaves it
void NAL_Float1_Blend_0008B950(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x8u);  // 0008B950 mov edx, [esp+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 0008B954 mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 0008B958 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x83EB20u));  // 0008B95C movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 0008B964 push ebx
    Push(c, c.esi);  // 0008B965 push esi
    c.esi = R32(c.esp + 0x14u);  // 0008B966 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0008B96A push edi
    c.edi = R32(c.esp + 0x10u);  // 0008B96B mov edi, [esp+0x10]
    c.ebx = 0u;  // 0008B96F xor ebx, ebx
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_0008BA6A;  // 0008B974 jl 0x0008BA6A
    c.edi = c.edx;  // 0008B97A mov edi, edx
    c.edi = c.edi - c.ecx;  // 0008B97C sub edi, ecx
    W32(c.esp + 0x20u, c.edi);  // 0008B97E mov [esp+0x20], edi
    c.ebx = c.edx;  // 0008B982 mov ebx, edx
    c.edi = c.esi;  // 0008B984 mov edi, esi
    c.edi = c.edi - c.ebx;  // 0008B986 sub edi, ebx
    c.ebx = R32(c.esp + 0x10u);  // 0008B988 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 0008B98C push ebp
    c.ebx = c.ebx + 0xFFFFFFFCu;  // 0008B98D add ebx, 0xFFFFFFFC
    c.ebp = c.esi;  // 0008B990 mov ebp, esi
    c.ebp = c.ebp - c.ecx;  // 0008B992 sub ebp, ecx
    c.ebx = c.ebx >> 2u;  // 0008B994 shr ebx, 0x02
    c.ebx = c.ebx + 1u;  // 0008B997 inc ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0008B998 mov [esp+0x1C], edi
    c.edi = c.ebx * 4;  // 0008B99C lea edi, [ebx*4]
    W32(c.esp + 0x20u, c.ebp);  // 0008B9A3 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.edi);  // 0008B9A7 mov [esp+0x18], edi
    goto loc_0008B9B1;  // 0008B9AB jmp 0x0008B9B1
loc_0008B9AD:
    c.ebp = R32(c.esp + 0x20u);  // 0008B9AD mov ebp, [esp+0x20]
loc_0008B9B1:
    c.edi = R32(c.eax);  // 0008B9B1 mov edi, [eax]
    LoadSS(c, 2, R32(c.edi));  // 0008B9B3 movss xmm2, dword ptr [edi]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx));  // 0008B9B7 mulss xmm2, [ecx]
    c.xmm[1] = c.xmm[0];  // 0008B9BB movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 0008B9BE subss xmm1, [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 0008B9C2 mulss xmm1, [esi]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008B9C6 addss xmm1, xmm2
    W32(c.edx, c.xmm[1].u[0]);  // 0008B9CA movss [edx], xmm1
    c.edi = R32(c.eax);  // 0008B9CE mov edi, [eax]
    c.edi = c.edi + 0x4u;  // 0008B9D0 add edi, 0x04
    W32(c.eax, c.edi);  // 0008B9D3 mov [eax], edi
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0008B9D5 movss xmm2, dword ptr [ecx+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edi));  // 0008B9DA mulss xmm2, [edi]
    c.xmm[1] = c.xmm[0];  // 0008B9DE movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 0008B9E1 subss xmm1, [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + c.ebp * 1 + 0x4u));  // 0008B9E5 mulss xmm1, [ecx+ebp*1+0x04]
    c.edi = R32(c.esp + 0x24u);  // 0008B9EB mov edi, [esp+0x24]
    c.ebp = R32(c.esp + 0x1Cu);  // 0008B9EF mov ebp, [esp+0x1C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008B9F3 addss xmm1, xmm2
    W32(c.edi + c.ecx * 1 + 0x4u, c.xmm[1].u[0]);  // 0008B9F7 movss [edi+ecx*1+0x04], xmm1
    c.edi = R32(c.eax);  // 0008B9FD mov edi, [eax]
    c.edi = c.edi + 0x4u;  // 0008B9FF add edi, 0x04
    W32(c.eax, c.edi);  // 0008BA02 mov [eax], edi
    LoadSS(c, 2, R32(c.ecx + 0x8u));  // 0008BA04 movss xmm2, dword ptr [ecx+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edi));  // 0008BA09 mulss xmm2, [edi]
    c.xmm[1] = c.xmm[0];  // 0008BA0D movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 0008BA10 subss xmm1, [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + c.ebp * 1 + 0x8u));  // 0008BA14 mulss xmm1, [edx+ebp*1+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008BA1A addss xmm1, xmm2
    W32(c.edx + 0x8u, c.xmm[1].u[0]);  // 0008BA1E movss [edx+0x08], xmm1
    c.ebp = R32(c.eax);  // 0008BA23 mov ebp, [eax]
    c.ebp = c.ebp + 0x4u;  // 0008BA25 add ebp, 0x04
    W32(c.eax, c.ebp);  // 0008BA28 mov [eax], ebp
    LoadSS(c, 2, R32(c.ecx + 0xCu));  // 0008BA2A movss xmm2, dword ptr [ecx+0x0C]
    c.edi = c.ebp;  // 0008BA2F mov edi, ebp
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edi));  // 0008BA31 mulss xmm2, [edi]
    c.xmm[1] = c.xmm[0];  // 0008BA35 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 0008BA38 subss xmm1, [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0xCu));  // 0008BA3C mulss xmm1, [esi+0x0C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008BA41 addss xmm1, xmm2
    W32(c.edx + 0xCu, c.xmm[1].u[0]);  // 0008BA45 movss [edx+0x0C], xmm1
    c.edi = R32(c.eax);  // 0008BA4A mov edi, [eax]
    c.edi = c.edi + 0x4u;  // 0008BA4C add edi, 0x04
    c.edx = c.edx + 0x10u;  // 0008BA4F add edx, 0x10
    c.esi = c.esi + 0x10u;  // 0008BA52 add esi, 0x10
    c.ecx = c.ecx + 0x10u;  // 0008BA55 add ecx, 0x10
    c.ebx = c.ebx - 1u;  // 0008BA58 dec ebx
    ua = c.ebx;
    W32(c.eax, c.edi);  // 0008BA59 mov [eax], edi
    if (ua != 0) goto loc_0008B9AD;  // 0008BA5B jnz 0x0008B9AD
    c.edi = R32(c.esp + 0x14u);  // 0008BA61 mov edi, [esp+0x14]
    c.ebx = R32(c.esp + 0x18u);  // 0008BA65 mov ebx, [esp+0x18]
    c.ebp = Pop(c);  // 0008BA69 pop ebp
loc_0008BA6A:
    if (int32_t(c.ebx) >= int32_t(c.edi)) goto loc_0008BAA2;  // 0008BA6C jnl 0x0008BAA2
    c.edi = c.edi - c.ebx;  // 0008BA6E sub edi, ebx
    c.ebx = c.edi;  // 0008BA70 mov ebx, edi
loc_0008BA72:
    c.edi = R32(c.eax);  // 0008BA72 mov edi, [eax]
    LoadSS(c, 2, R32(c.edi));  // 0008BA74 movss xmm2, dword ptr [edi]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx));  // 0008BA78 mulss xmm2, [ecx]
    c.xmm[1] = c.xmm[0];  // 0008BA7C movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 0008BA7F subss xmm1, [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 0008BA83 mulss xmm1, [esi]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008BA87 addss xmm1, xmm2
    W32(c.edx, c.xmm[1].u[0]);  // 0008BA8B movss [edx], xmm1
    c.edi = R32(c.eax);  // 0008BA8F mov edi, [eax]
    c.edi = c.edi + 0x4u;  // 0008BA91 add edi, 0x04
    c.edx = c.edx + 0x4u;  // 0008BA94 add edx, 0x04
    c.esi = c.esi + 0x4u;  // 0008BA97 add esi, 0x04
    c.ecx = c.ecx + 0x4u;  // 0008BA9A add ecx, 0x04
    c.ebx = c.ebx - 1u;  // 0008BA9D dec ebx
    ua = c.ebx;
    W32(c.eax, c.edi);  // 0008BA9E mov [eax], edi
    if (ua != 0) goto loc_0008BA72;  // 0008BAA0 jnz 0x0008BA72
loc_0008BAA2:
    c.edi = Pop(c);  // 0008BAA2 pop edi
    c.esi = Pop(c);  // 0008BAA3 pop esi
    c.ebx = Pop(c);  // 0008BAA4 pop ebx
    return Ret(c, 0x14);  // 0008BAA5 ret 0x14
}

// NAL_Float_Blend (0008C0C0)
// NAL_Float3_Blend / NAL_Float4_Blend (stdcall: count, dst, a, b, t; `esp` the entry esp): count vectors of n floats
// a * (1 - t) + b * t into dst. From four on the game unrolls by four and keeps its loop state in the argument slots
// (dst on by four vectors a pass, the pass count down to 0, a - b, and the vectors done). xmm0 1 - t, xmm1 t, xmm2..
// the last vector's sums, then its b * t terms; eax as the game leaves it
void NAL_Float_Blend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;  // 0008C0C0 sub esp, 0x20
    c.eax = R32(c.esp + 0x24u);  // 0008C0C3 mov eax, [esp+0x24]
    LoadSS(c, 0, R32(0x83EB20u));  // 0008C0C7 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0008C0CF movss xmm1, dword ptr [esp+0x34]
    c.edx = R32(c.esp + 0x2Cu);  // 0008C0D5 mov edx, [esp+0x2C]
    Push(c, c.ebx);  // 0008C0D9 push ebx
    Push(c, c.esi);  // 0008C0DA push esi
    c.esi = R32(c.esp + 0x38u);  // 0008C0DB mov esi, [esp+0x38]
    Push(c, c.edi);  // 0008C0DF push edi
    c.edi = R32(c.esp + 0x34u);  // 0008C0E0 mov edi, [esp+0x34]
    c.ebx = c.edi;  // 0008C0E4 mov ebx, edi
    c.ecx = 0u;  // 0008C0E6 xor ecx, ecx
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x34u, c.ebx);  // 0008C0EB mov [esp+0x34], ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0008C0EF subss xmm0, xmm1
    if (int32_t(ua) < int32_t(ub)) goto loc_0008C3D3;  // 0008C0F3 jl 0x0008C3D3
    c.ebx = c.edx;  // 0008C0F9 mov ebx, edx
    c.ebx = c.ebx - c.esi;  // 0008C0FB sub ebx, esi
    W32(c.esp + 0x3Cu, c.ebx);  // 0008C0FD mov [esp+0x3C], ebx
    c.ebx = R32(c.esp + 0x30u);  // 0008C101 mov ebx, [esp+0x30]
    c.ebx = c.ebx + 0xFFFFFFFCu;  // 0008C105 add ebx, 0xFFFFFFFC
    c.ebx = c.ebx >> 2u;  // 0008C108 shr ebx, 0x02
    c.edi = c.edi + 0x20u;  // 0008C10B add edi, 0x20
    c.ebx = c.ebx + 1u;  // 0008C10E inc ebx
    W32(c.esp + 0x38u, c.ebx);  // 0008C10F mov [esp+0x38], ebx
    c.ebx = c.ebx << 2u;  // 0008C113 shl ebx, 0x02
    W32(c.esp + 0x40u, c.ebx);  // 0008C116 mov [esp+0x40], ebx
    c.ebx = R32(c.esp + 0x34u);  // 0008C11A mov ebx, [esp+0x34]
    c.ecx = c.edx + 0x1Cu;  // 0008C11E lea ecx, [edx+0x1C]
    c.eax = c.esi + 0x18u;  // 0008C121 lea eax, [esi+0x18]
    Push(c, c.ebp);  // 0008C124 push ebp
    goto loc_0008C130;  // 0008C125 jmp 0x0008C130
loc_0008C130:
    LoadSS(c, 2, R32(c.eax - 0x10u));  // 0008C130 movss xmm2, dword ptr [eax-0x10]
    LoadSS(c, 6, R32(c.esi));  // 0008C135 movss xmm6, dword ptr [esi]
    LoadSS(c, 7, R32(c.eax - 0x14u));  // 0008C139 movss xmm7, dword ptr [eax-0x14]
    LoadSS(c, 3, R32(c.ecx - 0x18u));  // 0008C13E movss xmm3, dword ptr [ecx-0x18]
    LoadSS(c, 4, R32(c.ecx - 0x14u));  // 0008C143 movss xmm4, dword ptr [ecx-0x14]
    LoadSS(c, 5, R32(c.ecx - 0x10u));  // 0008C148 movss xmm5, dword ptr [ecx-0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008C14D mulss xmm2, xmm1
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0008C151 movss [esp+0x28], xmm2
    LoadSS(c, 2, R32(c.eax - 0xCu));  // 0008C157 movss xmm2, dword ptr [eax-0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008C15C mulss xmm2, xmm1
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0008C160 movss [esp+0x2C], xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008C166 mulss xmm6, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008C16A mulss xmm7, xmm1
    c.xmm[2] = c.xmm[0];  // 0008C16E movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edx));  // 0008C171 mulss xmm2, [edx]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008C175 addss xmm2, xmm6
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0008C179 movss [esp+0x10], xmm2
    c.ebp = R32(c.esp + 0x10u);  // 0008C17F mov ebp, [esp+0x10]
    W32(c.ebx, c.ebp);  // 0008C183 mov [ebx], ebp
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C185 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008C189 addss xmm3, xmm7
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0008C18D movss [esp+0x14], xmm3
    c.ebp = R32(c.esp + 0x14u);  // 0008C193 mov ebp, [esp+0x14]
    W32(c.ebx + 0x4u, c.ebp);  // 0008C197 mov [ebx+0x04], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C19A mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x28u));  // 0008C19E addss xmm4, [esp+0x28]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0008C1A4 movss [esp+0x18], xmm4
    c.ebp = R32(c.esp + 0x18u);  // 0008C1AA mov ebp, [esp+0x18]
    W32(c.ebx + 0x8u, c.ebp);  // 0008C1AE mov [ebx+0x08], ebp
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0008C1B1 mulss xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.esp + 0x2Cu));  // 0008C1B5 addss xmm5, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0008C1BB movss [esp+0x1C], xmm5
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C1C1 mov ebp, [esp+0x1C]
    W32(c.ebx + 0xCu, c.ebp);  // 0008C1C5 mov [ebx+0x0C], ebp
    LoadSS(c, 6, R32(c.eax - 0x8u));  // 0008C1C8 movss xmm6, dword ptr [eax-0x08]
    LoadSS(c, 7, R32(c.eax - 0x4u));  // 0008C1CD movss xmm7, dword ptr [eax-0x04]
    LoadSS(c, 3, R32(c.ecx - 0x8u));  // 0008C1D2 movss xmm3, dword ptr [ecx-0x08]
    c.ebx = R32(c.esp + 0x40u);  // 0008C1D7 mov ebx, [esp+0x40]
    LoadSS(c, 4, R32(c.ebx + c.eax * 1));  // 0008C1DB movss xmm4, dword ptr [ebx+eax*1]
    c.xmm[2] = c.xmm[1];  // 0008C1E0 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax));  // 0008C1E3 mulss xmm2, [eax]
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0008C1E7 movss [esp+0x28], xmm2
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0008C1ED movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008C1F2 mulss xmm2, xmm1
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0008C1F6 movss [esp+0x2C], xmm2
    LoadSS(c, 2, R32(c.ecx - 0xCu));  // 0008C1FC movss xmm2, dword ptr [ecx-0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008C201 mulss xmm2, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008C205 mulss xmm6, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008C209 addss xmm2, xmm6
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0008C20D movss [esp+0x10], xmm2
    c.ebp = R32(c.esp + 0x10u);  // 0008C213 mov ebp, [esp+0x10]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008C217 mulss xmm7, xmm1
    c.ebx = c.edi - 0x10u;  // 0008C21B lea ebx, [edi-0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C21E mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008C222 addss xmm3, xmm7
    c.xmm[5] = c.xmm[0];  // 0008C226 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.ecx));  // 0008C229 mulss xmm5, [ecx]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.esp + 0x2Cu));  // 0008C22D addss xmm5, [esp+0x2C]
    W32(c.ebx, c.ebp);  // 0008C233 mov [ebx], ebp
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0008C235 movss [esp+0x14], xmm3
    c.ebp = R32(c.esp + 0x14u);  // 0008C23B mov ebp, [esp+0x14]
    W32(c.ebx + 0x4u, c.ebp);  // 0008C23F mov [ebx+0x04], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C242 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x28u));  // 0008C246 addss xmm4, [esp+0x28]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0008C24C movss [esp+0x18], xmm4
    c.ebp = R32(c.esp + 0x18u);  // 0008C252 mov ebp, [esp+0x18]
    W32(c.ebx + 0x8u, c.ebp);  // 0008C256 mov [ebx+0x08], ebp
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0008C259 movss [esp+0x1C], xmm5
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C25F mov ebp, [esp+0x1C]
    W32(c.ebx + 0xCu, c.ebp);  // 0008C263 mov [ebx+0x0C], ebp
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 0008C266 movss xmm2, dword ptr [eax+0x10]
    LoadSS(c, 6, R32(c.eax + 0x8u));  // 0008C26B movss xmm6, dword ptr [eax+0x08]
    LoadSS(c, 7, R32(c.eax + 0xCu));  // 0008C270 movss xmm7, dword ptr [eax+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008C275 mulss xmm2, xmm1
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0008C279 movss [esp+0x28], xmm2
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 0008C27F movss xmm2, dword ptr [eax+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008C284 mulss xmm2, xmm1
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0008C288 movss [esp+0x2C], xmm2
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0008C28E movss xmm2, dword ptr [ecx+0x04]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008C293 mulss xmm6, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008C297 mulss xmm7, xmm1
    LoadSS(c, 3, R32(c.ecx + 0x8u));  // 0008C29B movss xmm3, dword ptr [ecx+0x08]
    LoadSS(c, 4, R32(c.ecx + 0xCu));  // 0008C2A0 movss xmm4, dword ptr [ecx+0x0C]
    LoadSS(c, 5, R32(c.ecx + 0x10u));  // 0008C2A5 movss xmm5, dword ptr [ecx+0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008C2AA mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008C2AE addss xmm2, xmm6
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0008C2B2 movss [esp+0x10], xmm2
    c.ebp = R32(c.esp + 0x10u);  // 0008C2B8 mov ebp, [esp+0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C2BC mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008C2C0 addss xmm3, xmm7
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0008C2C4 movss [esp+0x14], xmm3
    c.ebx = c.edi;  // 0008C2CA mov ebx, edi
    W32(c.ebx, c.ebp);  // 0008C2CC mov [ebx], ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008C2CE mov ebp, [esp+0x14]
    W32(c.ebx + 0x4u, c.ebp);  // 0008C2D2 mov [ebx+0x04], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C2D5 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x28u));  // 0008C2D9 addss xmm4, [esp+0x28]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0008C2DF movss [esp+0x18], xmm4
    c.ebp = R32(c.esp + 0x18u);  // 0008C2E5 mov ebp, [esp+0x18]
    W32(c.ebx + 0x8u, c.ebp);  // 0008C2E9 mov [ebx+0x08], ebp
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0008C2EC mulss xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.esp + 0x2Cu));  // 0008C2F0 addss xmm5, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0008C2F6 movss [esp+0x1C], xmm5
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C2FC mov ebp, [esp+0x1C]
    W32(c.ebx + 0xCu, c.ebp);  // 0008C300 mov [ebx+0x0C], ebp
    LoadSS(c, 2, R32(c.eax + 0x20u));  // 0008C303 movss xmm2, dword ptr [eax+0x20]
    LoadSS(c, 6, R32(c.eax + 0x18u));  // 0008C308 movss xmm6, dword ptr [eax+0x18]
    LoadSS(c, 7, R32(c.eax + 0x1Cu));  // 0008C30D movss xmm7, dword ptr [eax+0x1C]
    LoadSS(c, 3, R32(c.ecx + 0x18u));  // 0008C312 movss xmm3, dword ptr [ecx+0x18]
    LoadSS(c, 4, R32(c.ecx + 0x1Cu));  // 0008C317 movss xmm4, dword ptr [ecx+0x1C]
    LoadSS(c, 5, R32(c.ecx + 0x20u));  // 0008C31C movss xmm5, dword ptr [ecx+0x20]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008C321 mulss xmm2, xmm1
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0008C325 movss [esp+0x28], xmm2
    LoadSS(c, 2, R32(c.eax + 0x24u));  // 0008C32B movss xmm2, dword ptr [eax+0x24]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008C330 mulss xmm2, xmm1
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0008C334 movss [esp+0x2C], xmm2
    LoadSS(c, 2, R32(c.ecx + 0x14u));  // 0008C33A movss xmm2, dword ptr [ecx+0x14]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008C33F mulss xmm6, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008C343 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008C347 addss xmm2, xmm6
    c.ebx = c.edi + 0x10u;  // 0008C34B lea ebx, [edi+0x10]
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0008C34E movss [esp+0x10], xmm2
    c.ebp = R32(c.esp + 0x10u);  // 0008C354 mov ebp, [esp+0x10]
    W32(c.ebx, c.ebp);  // 0008C358 mov [ebx], ebp
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008C35A mulss xmm7, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C35E mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008C362 addss xmm3, xmm7
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0008C366 movss [esp+0x14], xmm3
    c.ebp = R32(c.esp + 0x14u);  // 0008C36C mov ebp, [esp+0x14]
    W32(c.ebx + 0x4u, c.ebp);  // 0008C370 mov [ebx+0x04], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C373 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x28u));  // 0008C377 addss xmm4, [esp+0x28]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0008C37D movss [esp+0x18], xmm4
    c.ebp = R32(c.esp + 0x18u);  // 0008C383 mov ebp, [esp+0x18]
    W32(c.ebx + 0x8u, c.ebp);  // 0008C387 mov [ebx+0x08], ebp
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0008C38A mulss xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.esp + 0x2Cu));  // 0008C38E addss xmm5, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0008C394 movss [esp+0x1C], xmm5
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C39A mov ebp, [esp+0x1C]
    W32(c.ebx + 0xCu, c.ebp);  // 0008C39E mov [ebx+0x0C], ebp
    c.ebx = R32(c.esp + 0x38u);  // 0008C3A1 mov ebx, [esp+0x38]
    c.ebp = R32(c.esp + 0x3Cu);  // 0008C3A5 mov ebp, [esp+0x3C]
    c.ebx = c.ebx + 0x40u;  // 0008C3A9 add ebx, 0x40
    c.edi = c.edi + 0x40u;  // 0008C3AC add edi, 0x40
    c.edx = c.edx + 0x40u;  // 0008C3AF add edx, 0x40
    c.ecx = c.ecx + 0x40u;  // 0008C3B2 add ecx, 0x40
    c.esi = c.esi + 0x40u;  // 0008C3B5 add esi, 0x40
    c.eax = c.eax + 0x40u;  // 0008C3B8 add eax, 0x40
    c.ebp = c.ebp - 1u;  // 0008C3BB dec ebp
    ua = c.ebp;
    W32(c.esp + 0x38u, c.ebx);  // 0008C3BC mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebp);  // 0008C3C0 mov [esp+0x3C], ebp
    if (ua != 0) goto loc_0008C130;  // 0008C3C4 jnz 0x0008C130
    c.eax = R32(c.esp + 0x34u);  // 0008C3CA mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x44u);  // 0008C3CE mov ecx, [esp+0x44]
    c.ebp = Pop(c);  // 0008C3D2 pop ebp
loc_0008C3D3:
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_0008C48A;  // 0008C3D5 jnl 0x0008C48A
    c.eax = c.eax - c.ecx;  // 0008C3DB sub eax, ecx
    // 0008C3DD lea ecx, [ecx] (filler)
loc_0008C3E0:
    LoadSS(c, 2, R32(c.esi + 0x8u));  // 0008C3E0 movss xmm2, dword ptr [esi+0x08]
    LoadSS(c, 6, R32(c.esi));  // 0008C3E5 movss xmm6, dword ptr [esi]
    LoadSS(c, 7, R32(c.esi + 0x4u));  // 0008C3E9 movss xmm7, dword ptr [esi+0x04]
    LoadSS(c, 3, R32(c.edx + 0x4u));  // 0008C3EE movss xmm3, dword ptr [edx+0x04]
    LoadSS(c, 4, R32(c.edx + 0x8u));  // 0008C3F3 movss xmm4, dword ptr [edx+0x08]
    LoadSS(c, 5, R32(c.edx + 0xCu));  // 0008C3F8 movss xmm5, dword ptr [edx+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008C3FD mulss xmm2, xmm1
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0008C401 movss [esp+0x24], xmm2
    LoadSS(c, 2, R32(c.esi + 0xCu));  // 0008C407 movss xmm2, dword ptr [esi+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008C40C mulss xmm2, xmm1
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0008C410 movss [esp+0x28], xmm2
    c.xmm[2] = c.xmm[0];  // 0008C416 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edx));  // 0008C419 mulss xmm2, [edx]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008C41D mulss xmm6, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008C421 addss xmm2, xmm6
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0008C425 movss [esp+0x0C], xmm2
    c.edi = R32(c.esp + 0xCu);  // 0008C42B mov edi, [esp+0x0C]
    c.ecx = c.ebx;  // 0008C42F mov ecx, ebx
    W32(c.ecx, c.edi);  // 0008C431 mov [ecx], edi
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008C433 mulss xmm7, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C437 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008C43B addss xmm3, xmm7
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 0008C43F movss [esp+0x10], xmm3
    c.edi = R32(c.esp + 0x10u);  // 0008C445 mov edi, [esp+0x10]
    W32(c.ecx + 0x4u, c.edi);  // 0008C449 mov [ecx+0x04], edi
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C44C mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x24u));  // 0008C450 addss xmm4, [esp+0x24]
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0008C456 movss [esp+0x14], xmm4
    c.edi = R32(c.esp + 0x14u);  // 0008C45C mov edi, [esp+0x14]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0008C460 mulss xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.esp + 0x28u));  // 0008C464 addss xmm5, [esp+0x28]
    W32(c.ecx + 0x8u, c.edi);  // 0008C46A mov [ecx+0x08], edi
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0008C46D movss [esp+0x18], xmm5
    c.edi = R32(c.esp + 0x18u);  // 0008C473 mov edi, [esp+0x18]
    c.ebx = c.ebx + 0x10u;  // 0008C477 add ebx, 0x10
    c.edx = c.edx + 0x10u;  // 0008C47A add edx, 0x10
    c.esi = c.esi + 0x10u;  // 0008C47D add esi, 0x10
    c.eax = c.eax - 1u;  // 0008C480 dec eax
    ua = c.eax;
    W32(c.ecx + 0xCu, c.edi);  // 0008C481 mov [ecx+0x0C], edi
    if (ua != 0) goto loc_0008C3E0;  // 0008C484 jnz 0x0008C3E0
loc_0008C48A:
    c.edi = Pop(c);  // 0008C48A pop edi
    c.esi = Pop(c);  // 0008C48B pop esi
    c.ebx = Pop(c);  // 0008C48C pop ebx
    c.esp = c.esp + 0x20u;  // 0008C48D add esp, 0x20
    return Ret(c, 0x14);  // 0008C490 ret 0x14
}

// NAL_Float_BlendWeighted (0008C4A0)
// NAL_Float3_BlendWeighted / NAL_Float4_BlendWeighted (stdcall: count, dst, a, b, &weights; `esp` the entry esp):
// count vectors of n floats a * (1 - w) + b * w into dst, w the float at the weights' cursor, which moves on by 4 per
// vector. From four on the game unrolls by four with its loop state in the argument slots. xmm0 1 - w, xmm1.. the
// last vector's sums, then its b * w terms (xmm5 1). eax the cursor after a vector outside the unrolled passes, else
// the count
void NAL_Float_BlendWeighted(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x24u;  // 0008C4A0 sub esp, 0x24
    c.eax = R32(c.esp + 0x28u);  // 0008C4A3 mov eax, [esp+0x28]
    c.edx = R32(c.esp + 0x38u);  // 0008C4A7 mov edx, [esp+0x38]
    LoadSS(c, 5, R32(0x83EB20u));  // 0008C4AB movss xmm5, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 0008C4B3 push ebx
    c.ebx = R32(c.esp + 0x30u);  // 0008C4B4 mov ebx, [esp+0x30]
    Push(c, c.ebp);  // 0008C4B8 push ebp
    Push(c, c.esi);  // 0008C4B9 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0008C4BA mov esi, [esp+0x3C]
    c.ecx = 0u;  // 0008C4BE xor ecx, ecx
    ua = c.eax; ub = 0x4u;
    Push(c, c.edi);  // 0008C4C3 push edi
    c.edi = R32(c.esp + 0x44u);  // 0008C4C4 mov edi, [esp+0x44]
    W32(c.esp + 0x10u, c.ebx);  // 0008C4C8 mov [esp+0x10], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0008C807;  // 0008C4CC jl 0x0008C807
    c.ebx = c.ebx + 0x20u;  // 0008C4D2 add ebx, 0x20
    W32(c.esp + 0x3Cu, c.ebx);  // 0008C4D5 mov [esp+0x3C], ebx
    c.ebx = c.esi;  // 0008C4D9 mov ebx, esi
    c.ebx = c.ebx - c.edi;  // 0008C4DB sub ebx, edi
    W32(c.esp + 0x44u, c.ebx);  // 0008C4DD mov [esp+0x44], ebx
    c.ebx = R32(c.esp + 0x38u);  // 0008C4E1 mov ebx, [esp+0x38]
    c.ebx = c.ebx + 0xFFFFFFFCu;  // 0008C4E5 add ebx, 0xFFFFFFFC
    c.ebx = c.ebx >> 2u;  // 0008C4E8 shr ebx, 0x02
    c.ebx = c.ebx + 1u;  // 0008C4EB inc ebx
    W32(c.esp + 0x40u, c.ebx);  // 0008C4EC mov [esp+0x40], ebx
    c.ebx = c.ebx << 2u;  // 0008C4F0 shl ebx, 0x02
    W32(c.esp + 0x48u, c.ebx);  // 0008C4F3 mov [esp+0x48], ebx
    c.ebx = R32(c.esp + 0x10u);  // 0008C4F7 mov ebx, [esp+0x10]
    c.ecx = c.esi + 0x1Cu;  // 0008C4FB lea ecx, [esi+0x1C]
    c.eax = c.edi + 0x18u;  // 0008C4FE lea eax, [edi+0x18]
loc_0008C501:
    c.ebp = R32(c.edx);  // 0008C501 mov ebp, [edx]
    LoadSS(c, 0, R32(c.ebp));  // 0008C503 movss xmm0, dword ptr [ebp]
    LoadSS(c, 1, R32(c.eax - 0x10u));  // 0008C508 movss xmm1, dword ptr [eax-0x10]
    LoadSS(c, 6, R32(c.edi));  // 0008C50D movss xmm6, dword ptr [edi]
    LoadSS(c, 7, R32(c.eax - 0x14u));  // 0008C511 movss xmm7, dword ptr [eax-0x14]
    LoadSS(c, 2, R32(c.ecx - 0x18u));  // 0008C516 movss xmm2, dword ptr [ecx-0x18]
    LoadSS(c, 3, R32(c.ecx - 0x14u));  // 0008C51B movss xmm3, dword ptr [ecx-0x14]
    LoadSS(c, 4, R32(c.ecx - 0x10u));  // 0008C520 movss xmm4, dword ptr [ecx-0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C525 mulss xmm1, xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0008C529 movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.eax - 0xCu));  // 0008C52F movss xmm1, dword ptr [eax-0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C534 mulss xmm1, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0008C538 movss [esp+0x30], xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008C53E mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008C542 mulss xmm7, xmm0
    c.xmm[0] = c.xmm[5];  // 0008C546 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp);  // 0008C549 subss xmm0, [ebp]
    c.xmm[1] = c.xmm[0];  // 0008C54E movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 0008C551 mulss xmm1, [esi]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0008C555 addss xmm1, xmm6
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008C559 movss [esp+0x14], xmm1
    c.ebp = R32(c.esp + 0x14u);  // 0008C55F mov ebp, [esp+0x14]
    W32(c.ebx, c.ebp);  // 0008C563 mov [ebx], ebp
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008C565 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0008C569 addss xmm2, xmm7
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C56D mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 0008C571 addss xmm3, [esp+0x2C]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0008C577 movss [esp+0x18], xmm2
    c.ebp = R32(c.esp + 0x18u);  // 0008C57D mov ebp, [esp+0x18]
    W32(c.ebx + 0x4u, c.ebp);  // 0008C581 mov [ebx+0x04], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C584 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x30u));  // 0008C588 addss xmm4, [esp+0x30]
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0008C58E movss [esp+0x1C], xmm3
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C594 mov ebp, [esp+0x1C]
    W32(c.ebx + 0x8u, c.ebp);  // 0008C598 mov [ebx+0x08], ebp
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0008C59B movss [esp+0x20], xmm4
    c.ebp = R32(c.esp + 0x20u);  // 0008C5A1 mov ebp, [esp+0x20]
    W32(c.ebx + 0xCu, c.ebp);  // 0008C5A5 mov [ebx+0x0C], ebp
    c.ebp = R32(c.edx);  // 0008C5A8 mov ebp, [edx]
    c.ebp = c.ebp + 0x4u;  // 0008C5AA add ebp, 0x04
    W32(c.edx, c.ebp);  // 0008C5AD mov [edx], ebp
    LoadSS(c, 1, R32(c.eax));  // 0008C5AF movss xmm1, dword ptr [eax]
    LoadSS(c, 6, R32(c.eax - 0x8u));  // 0008C5B3 movss xmm6, dword ptr [eax-0x08]
    LoadSS(c, 7, R32(c.eax - 0x4u));  // 0008C5B8 movss xmm7, dword ptr [eax-0x04]
    LoadSS(c, 2, R32(c.ecx - 0x8u));  // 0008C5BD movss xmm2, dword ptr [ecx-0x08]
    LoadSS(c, 4, R32(c.ecx));  // 0008C5C2 movss xmm4, dword ptr [ecx]
    c.ebx = c.ebp;  // 0008C5C6 mov ebx, ebp
    LoadSS(c, 0, R32(c.ebx));  // 0008C5C8 movss xmm0, dword ptr [ebx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C5CC mulss xmm1, xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0008C5D0 movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0008C5D6 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C5DB mulss xmm1, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008C5DF mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008C5E3 mulss xmm7, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0008C5E7 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.ecx - 0xCu));  // 0008C5ED movss xmm1, dword ptr [ecx-0x0C]
    c.xmm[0] = c.xmm[5];  // 0008C5F2 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx);  // 0008C5F5 subss xmm0, [ebx]
    c.ebx = R32(c.esp + 0x44u);  // 0008C5F9 mov ebx, [esp+0x44]
    LoadSS(c, 3, R32(c.ebx + c.eax * 1));  // 0008C5FD movss xmm3, dword ptr [ebx+eax*1]
    c.ebx = R32(c.esp + 0x3Cu);  // 0008C602 mov ebx, [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C606 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0008C60A addss xmm1, xmm6
    c.ebx = c.ebx + 0xFFFFFFF0u;  // 0008C60E add ebx, 0xFFFFFFF0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008C611 movss [esp+0x14], xmm1
    c.ebp = R32(c.esp + 0x14u);  // 0008C617 mov ebp, [esp+0x14]
    W32(c.ebx, c.ebp);  // 0008C61B mov [ebx], ebp
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008C61D mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0008C621 addss xmm2, xmm7
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0008C625 movss [esp+0x18], xmm2
    c.ebp = R32(c.esp + 0x18u);  // 0008C62B mov ebp, [esp+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C62F mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 0008C633 addss xmm3, [esp+0x2C]
    W32(c.ebx + 0x4u, c.ebp);  // 0008C639 mov [ebx+0x04], ebp
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0008C63C movss [esp+0x1C], xmm3
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C642 mov ebp, [esp+0x1C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C646 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x30u));  // 0008C64A addss xmm4, [esp+0x30]
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0008C650 movss [esp+0x20], xmm4
    W32(c.ebx + 0x8u, c.ebp);  // 0008C656 mov [ebx+0x08], ebp
    c.ebp = R32(c.esp + 0x20u);  // 0008C659 mov ebp, [esp+0x20]
    W32(c.ebx + 0xCu, c.ebp);  // 0008C65D mov [ebx+0x0C], ebp
    c.ebx = R32(c.edx);  // 0008C660 mov ebx, [edx]
    c.ebx = c.ebx + 0x4u;  // 0008C662 add ebx, 0x04
    W32(c.edx, c.ebx);  // 0008C665 mov [edx], ebx
    LoadSS(c, 0, R32(c.ebx));  // 0008C667 movss xmm0, dword ptr [ebx]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 0008C66B movss xmm1, dword ptr [eax+0x10]
    LoadSS(c, 6, R32(c.eax + 0x8u));  // 0008C670 movss xmm6, dword ptr [eax+0x08]
    LoadSS(c, 7, R32(c.eax + 0xCu));  // 0008C675 movss xmm7, dword ptr [eax+0x0C]
    LoadSS(c, 2, R32(c.ecx + 0x8u));  // 0008C67A movss xmm2, dword ptr [ecx+0x08]
    LoadSS(c, 3, R32(c.ecx + 0xCu));  // 0008C67F movss xmm3, dword ptr [ecx+0x0C]
    LoadSS(c, 4, R32(c.ecx + 0x10u));  // 0008C684 movss xmm4, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C689 mulss xmm1, xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0008C68D movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 0008C693 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C698 mulss xmm1, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0008C69C movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 0008C6A2 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008C6A7 mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008C6AB mulss xmm7, xmm0
    c.xmm[0] = c.xmm[5];  // 0008C6AF movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx);  // 0008C6B2 subss xmm0, [ebx]
    c.ebx = R32(c.esp + 0x3Cu);  // 0008C6B6 mov ebx, [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C6BA mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0008C6BE addss xmm1, xmm6
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008C6C2 movss [esp+0x14], xmm1
    c.ebp = R32(c.esp + 0x14u);  // 0008C6C8 mov ebp, [esp+0x14]
    W32(c.ebx, c.ebp);  // 0008C6CC mov [ebx], ebp
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008C6CE mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0008C6D2 addss xmm2, xmm7
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C6D6 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 0008C6DA addss xmm3, [esp+0x2C]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0008C6E0 movss [esp+0x18], xmm2
    c.ebp = R32(c.esp + 0x18u);  // 0008C6E6 mov ebp, [esp+0x18]
    W32(c.ebx + 0x4u, c.ebp);  // 0008C6EA mov [ebx+0x04], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C6ED mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x30u));  // 0008C6F1 addss xmm4, [esp+0x30]
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0008C6F7 movss [esp+0x1C], xmm3
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C6FD mov ebp, [esp+0x1C]
    W32(c.ebx + 0x8u, c.ebp);  // 0008C701 mov [ebx+0x08], ebp
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0008C704 movss [esp+0x20], xmm4
    c.ebp = R32(c.esp + 0x20u);  // 0008C70A mov ebp, [esp+0x20]
    W32(c.ebx + 0xCu, c.ebp);  // 0008C70E mov [ebx+0x0C], ebp
    c.ebp = R32(c.edx);  // 0008C711 mov ebp, [edx]
    c.ebp = c.ebp + 0x4u;  // 0008C713 add ebp, 0x04
    W32(c.edx, c.ebp);  // 0008C716 mov [edx], ebp
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 0008C718 movss xmm1, dword ptr [eax+0x20]
    LoadSS(c, 6, R32(c.eax + 0x18u));  // 0008C71D movss xmm6, dword ptr [eax+0x18]
    LoadSS(c, 7, R32(c.eax + 0x1Cu));  // 0008C722 movss xmm7, dword ptr [eax+0x1C]
    LoadSS(c, 2, R32(c.ecx + 0x18u));  // 0008C727 movss xmm2, dword ptr [ecx+0x18]
    LoadSS(c, 3, R32(c.ecx + 0x1Cu));  // 0008C72C movss xmm3, dword ptr [ecx+0x1C]
    LoadSS(c, 4, R32(c.ecx + 0x20u));  // 0008C731 movss xmm4, dword ptr [ecx+0x20]
    c.ebx = c.ebp;  // 0008C736 mov ebx, ebp
    LoadSS(c, 0, R32(c.ebx));  // 0008C738 movss xmm0, dword ptr [ebx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C73C mulss xmm1, xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0008C740 movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x24u));  // 0008C746 movss xmm1, dword ptr [eax+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C74B mulss xmm1, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008C74F mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008C753 mulss xmm7, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0008C757 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 0008C75D movss xmm1, dword ptr [ecx+0x14]
    c.xmm[0] = c.xmm[5];  // 0008C762 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx);  // 0008C765 subss xmm0, [ebx]
    c.ebx = R32(c.esp + 0x3Cu);  // 0008C769 mov ebx, [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C76D mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0008C771 addss xmm1, xmm6
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008C775 movss [esp+0x14], xmm1
    c.ebp = R32(c.esp + 0x14u);  // 0008C77B mov ebp, [esp+0x14]
    c.ebx = c.ebx + 0x10u;  // 0008C77F add ebx, 0x10
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008C782 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0008C786 addss xmm2, xmm7
    W32(c.ebx, c.ebp);  // 0008C78A mov [ebx], ebp
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0008C78C movss [esp+0x18], xmm2
    c.ebp = R32(c.esp + 0x18u);  // 0008C792 mov ebp, [esp+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C796 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 0008C79A addss xmm3, [esp+0x2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C7A0 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x30u));  // 0008C7A4 addss xmm4, [esp+0x30]
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0008C7AA movss [esp+0x1C], xmm3
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0008C7B0 movss [esp+0x20], xmm4
    W32(c.ebx + 0x4u, c.ebp);  // 0008C7B6 mov [ebx+0x04], ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C7B9 mov ebp, [esp+0x1C]
    W32(c.ebx + 0x8u, c.ebp);  // 0008C7BD mov [ebx+0x08], ebp
    c.ebp = R32(c.esp + 0x20u);  // 0008C7C0 mov ebp, [esp+0x20]
    W32(c.ebx + 0xCu, c.ebp);  // 0008C7C4 mov [ebx+0x0C], ebp
    c.ebx = R32(c.edx);  // 0008C7C7 mov ebx, [edx]
    c.ebp = R32(c.esp + 0x3Cu);  // 0008C7C9 mov ebp, [esp+0x3C]
    c.ebx = c.ebx + 0x4u;  // 0008C7CD add ebx, 0x04
    c.ebp = c.ebp + 0x40u;  // 0008C7D0 add ebp, 0x40
    W32(c.edx, c.ebx);  // 0008C7D3 mov [edx], ebx
    c.ebx = R32(c.esp + 0x10u);  // 0008C7D5 mov ebx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 0008C7D9 mov [esp+0x3C], ebp
    c.ebp = R32(c.esp + 0x40u);  // 0008C7DD mov ebp, [esp+0x40]
    c.ebx = c.ebx + 0x40u;  // 0008C7E1 add ebx, 0x40
    c.esi = c.esi + 0x40u;  // 0008C7E4 add esi, 0x40
    c.ecx = c.ecx + 0x40u;  // 0008C7E7 add ecx, 0x40
    c.edi = c.edi + 0x40u;  // 0008C7EA add edi, 0x40
    c.eax = c.eax + 0x40u;  // 0008C7ED add eax, 0x40
    c.ebp = c.ebp - 1u;  // 0008C7F0 dec ebp
    ua = c.ebp;
    W32(c.esp + 0x10u, c.ebx);  // 0008C7F1 mov [esp+0x10], ebx
    W32(c.esp + 0x40u, c.ebp);  // 0008C7F5 mov [esp+0x40], ebp
    if (ua != 0) goto loc_0008C501;  // 0008C7F9 jnz 0x0008C501
    c.eax = R32(c.esp + 0x38u);  // 0008C7FF mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x48u);  // 0008C803 mov ecx, [esp+0x48]
loc_0008C807:
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_0008C8D1;  // 0008C809 jnl 0x0008C8D1
    c.eax = c.eax - c.ecx;  // 0008C80F sub eax, ecx
    c.ecx = c.eax;  // 0008C811 mov ecx, eax
loc_0008C813:
    c.eax = R32(c.edx);  // 0008C813 mov eax, [edx]
    LoadSS(c, 0, R32(c.eax));  // 0008C815 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.edi + 0x8u));  // 0008C819 movss xmm1, dword ptr [edi+0x08]
    LoadSS(c, 6, R32(c.edi));  // 0008C81E movss xmm6, dword ptr [edi]
    LoadSS(c, 7, R32(c.edi + 0x4u));  // 0008C822 movss xmm7, dword ptr [edi+0x04]
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 0008C827 movss xmm2, dword ptr [esi+0x04]
    LoadSS(c, 3, R32(c.esi + 0x8u));  // 0008C82C movss xmm3, dword ptr [esi+0x08]
    LoadSS(c, 4, R32(c.esi + 0xCu));  // 0008C831 movss xmm4, dword ptr [esi+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C836 mulss xmm1, xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0008C83A movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.edi + 0xCu));  // 0008C840 movss xmm1, dword ptr [edi+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008C845 mulss xmm1, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008C849 mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008C84D mulss xmm7, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0008C851 movss [esp+0x30], xmm1
    c.xmm[0] = c.xmm[5];  // 0008C857 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 0008C85A subss xmm0, [eax]
    c.xmm[1] = c.xmm[0];  // 0008C85E movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 0008C861 mulss xmm1, [esi]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0008C865 addss xmm1, xmm6
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008C869 movss [esp+0x14], xmm1
    c.ebp = R32(c.esp + 0x14u);  // 0008C86F mov ebp, [esp+0x14]
    c.eax = c.ebx;  // 0008C873 mov eax, ebx
    W32(c.eax, c.ebp);  // 0008C875 mov [eax], ebp
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008C877 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0008C87B addss xmm2, xmm7
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0008C87F movss [esp+0x18], xmm2
    c.ebp = R32(c.esp + 0x18u);  // 0008C885 mov ebp, [esp+0x18]
    W32(c.eax + 0x4u, c.ebp);  // 0008C889 mov [eax+0x04], ebp
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C88C mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 0008C890 addss xmm3, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0008C896 movss [esp+0x1C], xmm3
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C89C mov ebp, [esp+0x1C]
    W32(c.eax + 0x8u, c.ebp);  // 0008C8A0 mov [eax+0x08], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C8A3 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x30u));  // 0008C8A7 addss xmm4, [esp+0x30]
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0008C8AD movss [esp+0x20], xmm4
    c.ebp = R32(c.esp + 0x20u);  // 0008C8B3 mov ebp, [esp+0x20]
    W32(c.eax + 0xCu, c.ebp);  // 0008C8B7 mov [eax+0x0C], ebp
    c.eax = R32(c.edx);  // 0008C8BA mov eax, [edx]
    c.eax = c.eax + 0x4u;  // 0008C8BC add eax, 0x04
    c.ebx = c.ebx + 0x10u;  // 0008C8BF add ebx, 0x10
    c.esi = c.esi + 0x10u;  // 0008C8C2 add esi, 0x10
    c.edi = c.edi + 0x10u;  // 0008C8C5 add edi, 0x10
    c.ecx = c.ecx - 1u;  // 0008C8C8 dec ecx
    ua = c.ecx;
    W32(c.edx, c.eax);  // 0008C8C9 mov [edx], eax
    if (ua != 0) goto loc_0008C813;  // 0008C8CB jnz 0x0008C813
loc_0008C8D1:
    c.edi = Pop(c);  // 0008C8D1 pop edi
    c.esi = Pop(c);  // 0008C8D2 pop esi
    c.ebp = Pop(c);  // 0008C8D3 pop ebp
    c.ebx = Pop(c);  // 0008C8D4 pop ebx
    c.esp = c.esp + 0x24u;  // 0008C8D5 add esp, 0x24
    return Ret(c, 0x14);  // 0008C8D8 ret 0x14
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00080E20) { decomp::exact::NAL_PackedEntropyFloat3_DecodeFrames(ctx); }
DECOMP_FUNC(00080F20) { decomp::exact::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx); }
DECOMP_FUNC(00081290) { decomp::exact::NAL_PackedEntropyFloat_DecodeChannelBlock(ctx); }
DECOMP_FUNC(00081630) { decomp::exact::NAL_EntropyStreams4_SkipBlock(ctx); }
DECOMP_FUNC(00081700) { decomp::exact::NAL_PackedEntropyFloat_Evaluate(ctx); }
DECOMP_FUNC(00081840) { decomp::exact::NAL_Packed16_DequantizeFloat4(ctx); }
DECOMP_FUNC(00081B90) { decomp::exact::NAL_Raw_Evaluate(ctx); }
DECOMP_FUNC(00081CB0) { decomp::exact::NAL_QuatStream_SkipBlock(ctx); }
DECOMP_FUNC(00081FB0) { decomp::exact::NAL_QuatStream_SkipBlock_00081FB0(ctx); }
DECOMP_FUNC(00082580) { decomp::exact::NAL_Raw_Evaluate_00082580(ctx); }
DECOMP_FUNC(00082680) { decomp::exact::NAL_EntropyStreams4_SkipBlock_00082680(ctx); }
DECOMP_FUNC(00082750) { decomp::exact::NAL_Raw_Evaluate_00082750(ctx); }
DECOMP_FUNC(000828D0) { decomp::exact::SkipStaticAB(ctx); }
DECOMP_FUNC(00082C30) { decomp::exact::NAL_PosOriB_SkipBlock(ctx); }
DECOMP_FUNC(00082EE0) { decomp::exact::NAL_TrajPosOri_ApplyWraps(ctx); }
DECOMP_FUNC(000834D0) { decomp::exact::AlignAndStep(ctx); }
DECOMP_FUNC(00083500) { decomp::exact::NAL_PackedEntropyFloat3_DecodeFrames_00083500(ctx); }
DECOMP_FUNC(00083600) { decomp::exact::NAL_Packed16EntropyIKSpin_SkipStatic(ctx); }
DECOMP_FUNC(00083690) { decomp::exact::NAL_Packed16EntropyIKSpin_SkipStatic_00083690(ctx); }
DECOMP_FUNC(00083A30) { decomp::exact::NAL_Packed16EntropyIKSpin_SkipStatic_00083A30(ctx); }
DECOMP_FUNC(00083AB0) { decomp::exact::Func_00083AB0(ctx); }
DECOMP_FUNC(00083AE0) { decomp::exact::NAL_Packed16EntropyIKSpin_SkipStatic_00083AE0(ctx); }
DECOMP_FUNC(00083B60) { decomp::exact::AlignAndStep_00083B60(ctx); }
DECOMP_FUNC(00083B90) { decomp::exact::Func_00083B90(ctx); }
DECOMP_FUNC(00083BB0) { decomp::exact::NAL_CopyChannelState(ctx); }
DECOMP_FUNC(00083CE0) { decomp::exact::Func_00083CE0(ctx); }
DECOMP_FUNC(000842E0) { decomp::exact::NAL_EntropyQuat_BeginBlock(ctx); }
DECOMP_FUNC(000848A0) { decomp::exact::NAL_EntropyFloat1_DecodeFrames(ctx); }
DECOMP_FUNC(00084F30) { decomp::exact::NAL_Packed8Quat_Evaluate(ctx); }
DECOMP_FUNC(00085060) { decomp::exact::Byte3_ToQuat(ctx); }
DECOMP_FUNC(00085170) { decomp::exact::NAL_EntropyPosOri_BeginBlock(ctx); }
DECOMP_FUNC(00085240) { decomp::exact::NAL_EntropyPosOri_DecodeFrames(ctx); }
DECOMP_FUNC(00085600) { decomp::exact::NAL_EntropyPosOri_BeginBlock_00085600(ctx); }
DECOMP_FUNC(000856E0) { decomp::exact::NAL_EntropyPosOri_BeginChannel(ctx); }
DECOMP_FUNC(000857B0) { decomp::exact::NAL_EntropyPosOri_DecodeFrames_000857B0(ctx); }
DECOMP_FUNC(00085AD0) { decomp::exact::NAL_Packed16Quat_DecodeFrames(ctx); }
DECOMP_FUNC(00085BA0) { decomp::exact::NAL_QuatReader_DecodeFixedFrames(ctx); }
DECOMP_FUNC(00086010) { decomp::exact::Quat_ToByte3(ctx); }
DECOMP_FUNC(000860A0) { decomp::exact::NAL_PackedQuat_DecodeBlock(ctx); }
DECOMP_FUNC(000861B0) { decomp::exact::NAL_Packed16Quat_DecodeFrames_000861B0(ctx); }
DECOMP_FUNC(00086850) { decomp::exact::NAL_EntropyPosOri_BeginBlock_00086850(ctx); }
DECOMP_FUNC(00086920) { decomp::exact::NAL_Packed16EntropyIKSpin_BeginChannel(ctx); }
DECOMP_FUNC(0008B830) { decomp::exact::NAL_Float1_Blend(ctx); }
DECOMP_FUNC(0008B950) { decomp::exact::NAL_Float1_Blend_0008B950(ctx); }
DECOMP_FUNC(0008C0C0) { decomp::exact::NAL_Float_Blend(ctx); }
DECOMP_FUNC(0008C4A0) { decomp::exact::NAL_Float_BlendWeighted(ctx); }
