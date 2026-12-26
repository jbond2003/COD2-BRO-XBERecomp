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

// NAL_EntropyReader_DecodeFloats (0007CB10)
// NAL_EntropyReader_DecodeFloats (reader in ecx; stdcall: dst, stride, count, scale): count floats, stride bytes
// apart. A fresh reader (mode 0xff) reads its header: five bits of mode (+0x20 when the scale is negative, which is
// then negated in its slot), a base value (a flag bit, then 32 bits or 16 - 0x8000) kept at +8, and a delta to the
// second value at +0xc (with +0x20: the same form; else a 12-bit prefix code); the base is the first float and the
// second the next, or, for a count of 1, kept pending (mode | 0x80) for the next call. The rest are decoded as ints
// by NAL_EntropyReader_Decode and turned into second differences from +8 and +0xc, times the scale. The count slot
// counts what is left; eax as the game leaves it
void NAL_EntropyReader_DecodeFloats(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.esp + 0xCu);  // 0007CB10 mov eax, [esp+0x0C]
    ua = c.eax;
    Push(c, c.ebx);  // 0007CB16 push ebx
    c.ebx = c.ecx;  // 0007CB17 mov ebx, ecx
    if (ua == 0) goto loc_0007CE8D;  // 0007CB19 jz 0x0007CE8D
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x5u)));  // 0007CB1F mov cl, byte ptr [ebx+0x05]
    ua = (c.ecx & 0xFF);
    Push(c, c.ebp);  // 0007CB24 push ebp
    Push(c, c.esi);  // 0007CB25 push esi
    Push(c, c.edi);  // 0007CB26 push edi
    if (int8_t(ua) >= 0) goto loc_0007CE2E;  // 0007CB27 jns 0x0007CE2E
    if ((c.ecx & 0xFF) != 0xFFu) goto loc_0007CDE8;  // 0007CB30 jnz 0x0007CDE8
    c.ebp = R32(c.ebx);  // 0007CB36 mov ebp, [ebx]
    c.ecx = uint32_t(R8(c.ebx + 0x4u));  // 0007CB38 movzx ecx, byte ptr [ebx+0x04]
    c.eax = c.ebp;  // 0007CB3C mov eax, ebp
    c.eax = c.eax & 0x3u;  // 0007CB3E and eax, 0x03
    c.ebp = c.ebp & 0xFFFFFFFCu;  // 0007CB41 and ebp, 0xFFFFFFFC
    c.edi = R32(c.ebp);  // 0007CB44 mov edi, [ebp]
    c.esi = R32(c.ebp + 0x4u);  // 0007CB47 mov esi, [ebp+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 0007CB4A lea ecx, [ecx+eax*8]
    c.ebp = c.ebp + 0x4u;  // 0007CB4D add ebp, 0x04
    c.eax = 0x20u;  // 0007CB50 mov eax, 0x20
    c.eax = c.eax - c.ecx;  // 0007CB55 sub eax, ecx
    c.edi = c.edi >> (c.ecx & 31);  // 0007CB57 shr edi, cl
    c.ebp = c.ebp + 0x4u;  // 0007CB59 add ebp, 0x04
    if (c.eax >= 0x5u) {  // 0007CB5F jb 0x0007CB6E
        c.edx = c.edi;  // 0007CB61 mov edx, edi
        c.edx = c.edx & 0x1Fu;  // 0007CB63 and edx, 0x1F
        c.edi = c.edi >> 5u;  // 0007CB66 shr edi, 0x05
        c.eax = c.eax - 0x5u;  // 0007CB69 sub eax, 0x05
        goto loc_0007CB8D;  // 0007CB6C jmp 0x0007CB8D
    }
    c.edx = c.esi;  // 0007CB6E mov edx, esi
    c.ecx = c.eax;  // 0007CB70 mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0007CB72 shl edx, cl
    c.ecx = 0x5u;  // 0007CB74 mov ecx, 0x05
    c.ecx = c.ecx - c.eax;  // 0007CB79 sub ecx, eax
    c.esi = c.esi >> (c.ecx & 31);  // 0007CB7B shr esi, cl
    c.edx = c.edx | c.edi;  // 0007CB7D or edx, edi
    c.edx = c.edx & 0x1Fu;  // 0007CB7F and edx, 0x1F
    c.ebp = c.ebp + 0x4u;  // 0007CB82 add ebp, 0x04
    c.edi = c.esi;  // 0007CB85 mov edi, esi
    c.esi = R32(c.ebp - 0x4u);  // 0007CB87 mov esi, [ebp-0x04]
    c.eax = c.eax + 0x1Bu;  // 0007CB8A add eax, 0x1B
loc_0007CB8D:
    c.xmm[0] = X86Xmm{};  // 0007CB8D xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0007CB90 movss xmm1, dword ptr [esp+0x20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W8(c.ebx + 0x5u, uint8_t((c.edx & 0xFF)));  // 0007CB99 mov byte ptr [ebx+0x05], dl
    if (fa > fb) {  // 0007CB9C jbe 0x0007CBB1
        SetLow8(c.edx, (c.edx & 0xFF) + 0x20u);  // 0007CB9E add dl, 0x20
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0007CBA1 subss xmm0, xmm1
        W8(c.ebx + 0x5u, uint8_t((c.edx & 0xFF)));  // 0007CBA5 mov byte ptr [ebx+0x05], dl
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0007CBA8 movss [esp+0x20], xmm0
        c.xmm[1] = c.xmm[0];  // 0007CBAE movaps xmm1, xmm0
    }
    if (c.eax >= 0x1u) {  // 0007CBB4 jb 0x0007CBC0
        c.edx = c.edi;  // 0007CBB6 mov edx, edi
        c.edx = c.edx & 0x1u;  // 0007CBB8 and edx, 0x01
        c.edi = c.edi >> 1u;  // 0007CBBB shr edi, 0x01
        c.eax = c.eax - 1u;  // 0007CBBD dec eax
        goto loc_0007CBDF;  // 0007CBBE jmp 0x0007CBDF
    }
    c.edx = c.esi;  // 0007CBC0 mov edx, esi
    c.ecx = c.eax;  // 0007CBC2 mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0007CBC4 shl edx, cl
    c.ecx = 0x1u;  // 0007CBC6 mov ecx, 0x01
    c.ecx = c.ecx - c.eax;  // 0007CBCB sub ecx, eax
    c.esi = c.esi >> (c.ecx & 31);  // 0007CBCD shr esi, cl
    c.edx = c.edx | c.edi;  // 0007CBCF or edx, edi
    c.edx = c.edx & 0x1u;  // 0007CBD1 and edx, 0x01
    c.ebp = c.ebp + 0x4u;  // 0007CBD4 add ebp, 0x04
    c.edi = c.esi;  // 0007CBD7 mov edi, esi
    c.esi = R32(c.ebp - 0x4u);  // 0007CBD9 mov esi, [ebp-0x04]
    c.eax = c.eax + 0x1Fu;  // 0007CBDC add eax, 0x1F
loc_0007CBDF:
    if (c.edx != 0) {  // 0007CBE1 jz 0x0007CC0D
        if (c.eax == 0x20u) {  // 0007CBE6 jnz 0x0007CBF0
            c.edx = c.edi;  // 0007CBE8 mov edx, edi
            c.edi = 0u;  // 0007CBEA xor edi, edi
            c.eax = 0u;  // 0007CBEC xor eax, eax
            goto loc_0007CC4A;  // 0007CBEE jmp 0x0007CC4A
        }
        c.edx = c.esi;  // 0007CBF0 mov edx, esi
        c.ecx = c.eax;  // 0007CBF2 mov ecx, eax
        c.edx = c.edx << (c.ecx & 31);  // 0007CBF4 shl edx, cl
        c.ecx = 0x1Fu;  // 0007CBF6 mov ecx, 0x1F
        c.esi = c.esi >> 1u;  // 0007CBFB shr esi, 0x01
        c.ecx = c.ecx - c.eax;  // 0007CBFD sub ecx, eax
        c.esi = c.esi >> (c.ecx & 31);  // 0007CBFF shr esi, cl
        c.edx = c.edx | c.edi;  // 0007CC01 or edx, edi
        c.ebp = c.ebp + 0x4u;  // 0007CC03 add ebp, 0x04
        c.edi = c.esi;  // 0007CC06 mov edi, esi
        c.esi = R32(c.ebp - 0x4u);  // 0007CC08 mov esi, [ebp-0x04]
        goto loc_0007CC4A;  // 0007CC0B jmp 0x0007CC4A
    }
    if (c.eax >= 0x10u) {  // 0007CC10 jb 0x0007CC22
        c.edx = c.edi;  // 0007CC12 mov edx, edi
        c.edx = c.edx & 0xFFFFu;  // 0007CC14 and edx, 0xFFFF
        c.edi = c.edi >> 16u;  // 0007CC1A shr edi, 0x10
        c.eax = c.eax - 0x10u;  // 0007CC1D sub eax, 0x10
        goto loc_0007CC44;  // 0007CC20 jmp 0x0007CC44
    }
    c.edx = c.esi;  // 0007CC22 mov edx, esi
    c.ecx = c.eax;  // 0007CC24 mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0007CC26 shl edx, cl
    c.ecx = 0x10u;  // 0007CC28 mov ecx, 0x10
    c.ecx = c.ecx - c.eax;  // 0007CC2D sub ecx, eax
    c.esi = c.esi >> (c.ecx & 31);  // 0007CC2F shr esi, cl
    c.edx = c.edx | c.edi;  // 0007CC31 or edx, edi
    c.edx = c.edx & 0xFFFFu;  // 0007CC33 and edx, 0xFFFF
    c.ebp = c.ebp + 0x4u;  // 0007CC39 add ebp, 0x04
    c.edi = c.esi;  // 0007CC3C mov edi, esi
    c.esi = R32(c.ebp - 0x4u);  // 0007CC3E mov esi, [ebp-0x04]
    c.eax = c.eax + 0x10u;  // 0007CC41 add eax, 0x10
loc_0007CC44:
    c.edx = c.edx - 0x8000u;  // 0007CC44 sub edx, 0x8000
loc_0007CC4A:
    ua = uint32_t(R8(c.ebx + 0x5u)); ub = 0x20u;
    W32(c.ebx + 0x8u, c.edx);  // 0007CC4E mov [ebx+0x08], edx
    if ((ua & ub) == 0) goto loc_0007CCE1;  // 0007CC51 jz 0x0007CCE1
    if (c.eax >= 0x1u) {  // 0007CC5A jb 0x0007CC66
        c.edx = c.edi;  // 0007CC5C mov edx, edi
        c.edx = c.edx & 0x1u;  // 0007CC5E and edx, 0x01
        c.edi = c.edi >> 1u;  // 0007CC61 shr edi, 0x01
        c.eax = c.eax - 1u;  // 0007CC63 dec eax
        goto loc_0007CC85;  // 0007CC64 jmp 0x0007CC85
    }
    c.edx = c.esi;  // 0007CC66 mov edx, esi
    c.ecx = c.eax;  // 0007CC68 mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0007CC6A shl edx, cl
    c.ecx = 0x1u;  // 0007CC6C mov ecx, 0x01
    c.ecx = c.ecx - c.eax;  // 0007CC71 sub ecx, eax
    c.esi = c.esi >> (c.ecx & 31);  // 0007CC73 shr esi, cl
    c.edx = c.edx | c.edi;  // 0007CC75 or edx, edi
    c.edx = c.edx & 0x1u;  // 0007CC77 and edx, 0x01
    c.ebp = c.ebp + 0x4u;  // 0007CC7A add ebp, 0x04
    c.edi = c.esi;  // 0007CC7D mov edi, esi
    c.esi = R32(c.ebp - 0x4u);  // 0007CC7F mov esi, [ebp-0x04]
    c.eax = c.eax + 0x1Fu;  // 0007CC82 add eax, 0x1F
loc_0007CC85:
    if (c.edx != 0) {  // 0007CC87 jz 0x0007CCA7
        if (c.eax == 0x20u) {  // 0007CC8C jnz 0x0007CC97
            c.edx = c.edi;  // 0007CC8E mov edx, edi
            c.eax = 0u;  // 0007CC90 xor eax, eax
            goto loc_0007CD76;  // 0007CC92 jmp 0x0007CD76
        }
        c.ecx = c.eax;  // 0007CC97 mov ecx, eax
        c.esi = c.esi << (c.ecx & 31);  // 0007CC99 shl esi, cl
        c.esi = c.esi | c.edi;  // 0007CC9B or esi, edi
        c.edx = c.esi;  // 0007CC9D mov edx, esi
        c.ebp = c.ebp + 0x4u;  // 0007CC9F add ebp, 0x04
        goto loc_0007CD76;  // 0007CCA2 jmp 0x0007CD76
    }
    if (c.eax >= 0x10u) {  // 0007CCAA jb 0x0007CCC2
        c.edi = c.edi & 0xFFFFu;  // 0007CCAC and edi, 0xFFFF
        c.edx = c.edi;  // 0007CCB2 mov edx, edi
        c.eax = c.eax - 0x10u;  // 0007CCB4 sub eax, 0x10
        c.edx = c.edx - 0x8000u;  // 0007CCB7 sub edx, 0x8000
        goto loc_0007CD76;  // 0007CCBD jmp 0x0007CD76
    }
    c.ecx = c.eax;  // 0007CCC2 mov ecx, eax
    c.esi = c.esi << (c.ecx & 31);  // 0007CCC4 shl esi, cl
    c.ebp = c.ebp + 0x4u;  // 0007CCC6 add ebp, 0x04
    c.eax = c.eax + 0x10u;  // 0007CCC9 add eax, 0x10
    c.esi = c.esi | c.edi;  // 0007CCCC or esi, edi
    c.esi = c.esi & 0xFFFFu;  // 0007CCCE and esi, 0xFFFF
    c.edx = c.esi;  // 0007CCD4 mov edx, esi
    c.edx = c.edx - 0x8000u;  // 0007CCD6 sub edx, 0x8000
    goto loc_0007CD76;  // 0007CCDC jmp 0x0007CD76
loc_0007CCE1:
    if (c.eax >= 0xCu) {  // 0007CCE4 jb 0x0007CCF0
        c.edi = c.edi & 0xFFFu;  // 0007CCE6 and edi, 0xFFF
        c.edx = c.edi;  // 0007CCEC mov edx, edi
        goto loc_0007CCFE;  // 0007CCEE jmp 0x0007CCFE
    }
    c.ecx = c.eax;  // 0007CCF0 mov ecx, eax
    c.esi = c.esi << (c.ecx & 31);  // 0007CCF2 shl esi, cl
    c.esi = c.esi | c.edi;  // 0007CCF4 or esi, edi
    c.esi = c.esi & 0xFFFu;  // 0007CCF6 and esi, 0xFFF
    c.edx = c.esi;  // 0007CCFC mov edx, esi
loc_0007CCFE:
    if (((c.edx & 0xFF) & 0x1Fu) == 0) {  // 0007CD01 jnz 0x0007CD2D
        c.ecx = c.edx;  // 0007CD03 mov ecx, edx
        c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0007CD05 sar ecx, 0x05
        c.ecx = c.ecx & 0xFu;  // 0007CD08 and ecx, 0x0F
        c.edx = uint32_t(int32_t(c.edx) >> 9u);  // 0007CD0B sar edx, 0x09
        c.ecx = c.ecx + 0x11u;  // 0007CD0E add ecx, 0x11
        if (((c.edx & 0xFF) & 0x4u) == 0) {  // 0007CD14 jnz 0x0007CD19
            c.edx = c.edx + 0xFFFFFFF9u;  // 0007CD16 add edx, 0xFFFFFFF9
        }
        c.edx = c.edx << (c.ecx & 31);  // 0007CD19 shl edx, cl
        if (c.eax >= 0xCu) {  // 0007CD1E jb 0x0007CD25
            c.eax = c.eax - 0xCu;  // 0007CD20 sub eax, 0x0C
            goto loc_0007CD76;  // 0007CD23 jmp 0x0007CD76
        }
        c.ebp = c.ebp + 0x4u;  // 0007CD25 add ebp, 0x04
        c.eax = c.eax + 0x14u;  // 0007CD28 add eax, 0x14
        goto loc_0007CD76;  // 0007CD2B jmp 0x0007CD76
    }
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 0007CD30 jz 0x0007CD5E
        c.esi = c.edx;  // 0007CD32 mov esi, edx
        c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 0007CD34 sar esi, 0x01
        c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 0007CD36 sar edx, 0x05
        c.esi = c.esi & 0xFu;  // 0007CD39 and esi, 0x0F
        c.edx = c.edx & 0x7u;  // 0007CD3C and edx, 0x07
        c.esi = c.esi + 1u;  // 0007CD3F inc esi
        if (((c.edx & 0xFF) & 0x4u) == 0) {  // 0007CD43 jnz 0x0007CD48
            c.edx = c.edx + 0xFFFFFFF9u;  // 0007CD45 add edx, 0xFFFFFFF9
        }
        c.ecx = c.esi;  // 0007CD48 mov ecx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0007CD4A shl edx, cl
        if (c.eax >= 0x8u) {  // 0007CD4F jb 0x0007CD56
            c.eax = c.eax - 0x8u;  // 0007CD51 sub eax, 0x08
            goto loc_0007CD76;  // 0007CD54 jmp 0x0007CD76
        }
        c.ebp = c.ebp + 0x4u;  // 0007CD56 add ebp, 0x04
        c.eax = c.eax + 0x18u;  // 0007CD59 add eax, 0x18
        goto loc_0007CD76;  // 0007CD5C jmp 0x0007CD76
    }
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 0007CD5E sar edx, 0x01
    c.edx = c.edx & 0xFu;  // 0007CD60 and edx, 0x0F
    c.edx = c.edx - 0x8u;  // 0007CD63 sub edx, 0x08
    if (c.eax >= 0x5u) {  // 0007CD69 jb 0x0007CD70
        c.eax = c.eax - 0x5u;  // 0007CD6B sub eax, 0x05
        goto loc_0007CD76;  // 0007CD6E jmp 0x0007CD76
    }
    c.ebp = c.ebp + 0x4u;  // 0007CD70 add ebp, 0x04
    c.eax = c.eax + 0x1Bu;  // 0007CD73 add eax, 0x1B
loc_0007CD76:
    c.esi = R32(c.ebx + 0x8u);  // 0007CD76 mov esi, [ebx+0x08]
    c.edx = c.edx + c.esi;  // 0007CD79 add edx, esi
    W32(c.ebx + 0xCu, c.edx);  // 0007CD7B mov [ebx+0x0C], edx
    c.edx = 0x20u;  // 0007CD7E mov edx, 0x20
    c.edx = c.edx - c.eax;  // 0007CD83 sub edx, eax
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0007CD85 mov cl, al
    c.edx = c.edx >> 3u;  // 0007CD87 shr edx, 0x03
    c.eax = c.edx + c.ebp * 1 - 0x8u;  // 0007CD8A lea eax, [edx+ebp*1-0x08]
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0007CD8E neg cl
    W32(c.ebx, c.eax);  // 0007CD90 mov [ebx], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0007CD92 mov eax, [esp+0x1C]
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0007CD96 and cl, 0x07
    ua = c.eax; ub = 0x1u;
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0007CD9C cvtsi2ss xmm0, esi
    c.esi = R32(c.esp + 0x14u);  // 0007CDA0 mov esi, [esp+0x14]
    W8(c.ebx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0007CDA4 mov byte ptr [ebx+0x04], cl
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0007CDA7 mulss xmm0, xmm1
    W32(c.esi, c.xmm[0].u[0]);  // 0007CDAB movss [esi], xmm0
    if (ua == ub) {  // 0007CDAF jnz 0x0007CDC0
        SetLow8(c.eax, uint32_t(R8(c.ebx + 0x5u)));  // 0007CDB1 mov al, byte ptr [ebx+0x05]
        c.edi = Pop(c);  // 0007CDB4 pop edi
        c.esi = Pop(c);  // 0007CDB5 pop esi
        SetLow8(c.eax, (c.eax & 0xFF) | 0x80u);  // 0007CDB6 or al, 0x80
        c.ebp = Pop(c);  // 0007CDB8 pop ebp
        W8(c.ebx + 0x5u, uint8_t((c.eax & 0xFF)));  // 0007CDB9 mov byte ptr [ebx+0x05], al
        c.ebx = Pop(c);  // 0007CDBC pop ebx
        return Ret(c, 0x10);  // 0007CDBD ret 0x10
    }
    c.edi = R32(c.esp + 0x18u);  // 0007CDC0 mov edi, [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(R32(c.ebx + 0xCu)));  // 0007CDC4 cvtsi2ss xmm0, [ebx+0x0C]
    c.eax = R32(c.esp + 0x1Cu);  // 0007CDC9 mov eax, [esp+0x1C]
    c.esi = c.esi + c.edi;  // 0007CDCD add esi, edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0007CDCF mulss xmm0, xmm1
    W32(c.esi, c.xmm[0].u[0]);  // 0007CDD3 movss [esi], xmm0
    c.esi = c.esi + c.edi;  // 0007CDD7 add esi, edi
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 0007CDD9 sub eax, 0x02
    W32(c.esp + 0x1Cu, c.eax);  // 0007CDDC mov [esp+0x1C], eax
    if (ua == ub) goto loc_0007CE8A;  // 0007CDE0 jz 0x0007CE8A
    goto loc_0007CE4E;  // 0007CDE6 jmp 0x0007CE4E
loc_0007CDE8:
    c.xmm[0] = X86Xmm{};  // 0007CDE8 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0007CDEB movss xmm1, dword ptr [esp+0x20]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0007CDF4 jbe 0x0007CE03
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0007CDF6 subss xmm0, xmm1
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0007CDFA movss [esp+0x20], xmm0
        c.xmm[1] = c.xmm[0];  // 0007CE00 movaps xmm1, xmm0
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.ebx + 0xCu)));  // 0007CE03 cvtsi2ss xmm0, [ebx+0x0C]
    c.esi = R32(c.esp + 0x14u);  // 0007CE08 mov esi, [esp+0x14]
    c.ebp = R32(c.esp + 0x18u);  // 0007CE0C mov ebp, [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0007CE10 mulss xmm0, xmm1
    W32(c.esi, c.xmm[0].u[0]);  // 0007CE14 movss [esi], xmm0
    SetLow8(c.edx, uint32_t(R8(c.ebx + 0x5u)));  // 0007CE18 mov dl, byte ptr [ebx+0x05]
    c.esi = c.esi + c.ebp;  // 0007CE1B add esi, ebp
    c.eax = c.eax - 1u;  // 0007CE1D dec eax
    SetLow8(c.edx, (c.edx & 0xFF) & 0x7Fu);  // 0007CE1E and dl, 0x7F
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 0007CE23 mov [esp+0x1C], eax
    W8(c.ebx + 0x5u, uint8_t((c.edx & 0xFF)));  // 0007CE27 mov byte ptr [ebx+0x05], dl
    if (ua == 0) goto loc_0007CE8A;  // 0007CE2A jz 0x0007CE8A
    goto loc_0007CE4A;  // 0007CE2C jmp 0x0007CE4A
loc_0007CE2E:
    c.xmm[0] = X86Xmm{};  // 0007CE2E xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0007CE31 movss xmm1, dword ptr [esp+0x20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    c.esi = R32(c.esp + 0x14u);  // 0007CE3A mov esi, [esp+0x14]
    if (!(fa > fb)) goto loc_0007CE4A;  // 0007CE3E jbe 0x0007CE4A
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0007CE40 subss xmm0, xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0007CE44 movss [esp+0x20], xmm0
loc_0007CE4A:
    c.edi = R32(c.esp + 0x18u);  // 0007CE4A mov edi, [esp+0x18]
loc_0007CE4E:
    Push(c, c.eax);  // 0007CE4E push eax
    Push(c, c.edi);  // 0007CE4F push edi
    Push(c, c.esi);  // 0007CE50 push esi
    c.ecx = c.ebx;  // 0007CE51 mov ecx, ebx
    CallAt(c, 0x0007CEA0, 0x0007CE58);  // 0007CE53 call 0x0007CEA0
    c.ebp = R32(c.esp + 0x1Cu);  // 0007CE58 mov ebp, [esp+0x1C]
    ua = c.ebp;
    c.edx = R32(c.ebx + 0x8u);  // 0007CE5E mov edx, [ebx+0x08]
    c.ecx = R32(c.ebx + 0xCu);  // 0007CE61 mov ecx, [ebx+0x0C]
    if (ua == 0) goto loc_0007CE84;  // 0007CE64 jz 0x0007CE84
loc_0007CE66:
    c.eax = c.ecx + c.ecx * 1;  // 0007CE66 lea eax, [ecx+ecx*1]
    c.eax = c.eax - c.edx;  // 0007CE69 sub eax, edx
    c.eax = c.eax + R32(c.esi);  // 0007CE6B add eax, [esi]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0007CE6D cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 0007CE71 mulss xmm0, [esp+0x20]
    W32(c.esi, c.xmm[0].u[0]);  // 0007CE77 movss [esi], xmm0
    c.esi = c.esi + c.edi;  // 0007CE7B add esi, edi
    c.ebp = c.ebp - 1u;  // 0007CE7D dec ebp
    ua = c.ebp;
    c.edx = c.ecx;  // 0007CE7E mov edx, ecx
    c.ecx = c.eax;  // 0007CE80 mov ecx, eax
    if (ua != 0) goto loc_0007CE66;  // 0007CE82 jnz 0x0007CE66
loc_0007CE84:
    W32(c.ebx + 0x8u, c.edx);  // 0007CE84 mov [ebx+0x08], edx
    W32(c.ebx + 0xCu, c.ecx);  // 0007CE87 mov [ebx+0x0C], ecx
loc_0007CE8A:
    c.edi = Pop(c);  // 0007CE8A pop edi
    c.esi = Pop(c);  // 0007CE8B pop esi
    c.ebp = Pop(c);  // 0007CE8C pop ebp
loc_0007CE8D:
    c.ebx = Pop(c);  // 0007CE8D pop ebx
    return Ret(c, 0x10);  // 0007CE8E ret 0x10
}

// NAL_EntropyReader_Decode (0007CEA0)
// NAL_EntropyReader_Decode: count values (words, stride bytes apart) to dst: the reader's pending zero run (+6)
// first, the rest from its mode's decoder (+5, the table at 0x008bb4a0; cdecl: reader, dst, stride, count), which
// returns the new zero run. eax as the game leaves it
void NAL_EntropyReader_Decode(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0xCu);  // 0007CEA0 mov edx, [esp+0x0C]
    Push(c, c.ebx);  // 0007CEA4 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0007CEA5 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 0007CEA9 push esi
    c.esi = c.ecx;  // 0007CEAA mov esi, ecx
    c.eax = 0u;  // 0007CEAC xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x6u)));  // 0007CEAE mov ax, word ptr [esi+0x06]
    if ((c.eax & 0xFFFF) == 0) goto loc_0007CEEF;  // 0007CEB5 jz 0x0007CEEF
    c.ecx = c.eax;  // 0007CEB7 mov ecx, eax
    Push(c, c.edi);  // 0007CEB9 push edi
    c.edi = (c.ecx & 0xFFFF);  // 0007CEBA movzx edi, cx
    if (c.edx < c.edi) {  // 0007CEBF jnb 0x0007CECD
        c.ecx = c.edx;  // 0007CEC1 mov ecx, edx
        c.edx = 0u;  // 0007CEC3 xor edx, edx
        c.eax = c.eax - c.ecx;  // 0007CEC5 sub eax, ecx
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 0007CEC7 mov word ptr [esi+0x06], ax
        goto loc_0007CED5;  // 0007CECB jmp 0x0007CED5
    }
    c.edx = c.edx - c.edi;  // 0007CECD sub edx, edi
    W16(c.esi + 0x6u, uint16_t(0x0u));  // 0007CECF mov word ptr [esi+0x06], 0x00
loc_0007CED5:
    ua = (c.ecx & 0xFFFF);
    c.eax = R32(c.esp + 0x10u);  // 0007CED8 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0007CEDC pop edi
    if (ua == 0) goto loc_0007CEF3;  // 0007CEDD jz 0x0007CEF3
    c.ecx = (c.ecx & 0xFFFF);  // 0007CEDF movzx ecx, cx
loc_0007CEE2:
    W32(c.eax, 0x0u);  // 0007CEE2 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ebx;  // 0007CEE8 add eax, ebx
    c.ecx = c.ecx - 1u;  // 0007CEEA dec ecx
    if (c.ecx != 0) goto loc_0007CEE2;  // 0007CEEB jnz 0x0007CEE2
    goto loc_0007CEF3;  // 0007CEED jmp 0x0007CEF3
loc_0007CEEF:
    c.eax = R32(c.esp + 0xCu);  // 0007CEEF mov eax, [esp+0x0C]
loc_0007CEF3:
    if (c.edx != 0) {  // 0007CEF5 jz 0x0007CF0D
        c.ecx = uint32_t(R8(c.esi + 0x5u));  // 0007CEF7 movzx ecx, byte ptr [esi+0x05]
        Push(c, c.edx);  // 0007CEFB push edx
        Push(c, c.ebx);  // 0007CEFC push ebx
        Push(c, c.eax);  // 0007CEFD push eax
        Push(c, c.esi);  // 0007CEFE push esi
        CallAt(c, R32(c.ecx * 4 + 0x8BB4A0u), 0x0007CF06);  // 0007CEFF call [ecx*4+0x8BB4A0]
        c.esp = c.esp + 0x10u;  // 0007CF06 add esp, 0x10
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 0007CF09 mov word ptr [esi+0x06], ax
    }
    c.esi = Pop(c);  // 0007CF0D pop esi
    c.ebx = Pop(c);  // 0007CF0E pop ebx
    return Ret(c, 0xC);  // 0007CF0F ret 0x0C
}

// NAL_EntropyFloat3_DecodeChannelBlock (0007DE50)
// NAL_EntropyFloat3_DecodeChannelBlock (cdecl: dst, &stream, count, stride, -, block_scale, channel_scale, -; `esp`
// the entry esp): `n` components (dst + 4k, `stride` apart), each from a length-prefixed stream read by an entropy
// reader in the game's frame (k-th at esp - 0x10 * (n - k): {data, 0, 0xff, run 0}, its other bytes left as they are)
// through NAL_EntropyReader_DecodeFloats scaled by *block_scale * *channel_scale; each length kept in the low byte
// of &stream's argument slot. Returns the last length (the Float4 one: the stream)
void NAL_EntropyFloat3_DecodeChannelBlock(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 0007DE50 sub esp, 0x30
    c.edx = R32(c.esp + 0x40u);  // 0007DE53 mov edx, [esp+0x40]
    Push(c, c.ebx);  // 0007DE57 push ebx
    c.ebx = R32(c.esp + 0x40u);  // 0007DE58 mov ebx, [esp+0x40]
    Push(c, c.ebp);  // 0007DE5C push ebp
    c.ebp = R32(c.esp + 0x54u);  // 0007DE5D mov ebp, [esp+0x54]
    Push(c, c.esi);  // 0007DE61 push esi
    c.esi = R32(c.esp + 0x44u);  // 0007DE62 mov esi, [esp+0x44]
    c.eax = R32(c.esi);  // 0007DE66 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007DE68 mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0007DE6A push edi
    c.edi = c.eax;  // 0007DE6B mov edi, eax
    c.edi = c.edi + 1u;  // 0007DE6D inc edi
    W32(c.esi, c.edi);  // 0007DE6E mov [esi], edi
    c.eax = c.edi;  // 0007DE70 mov eax, edi
    c.edi = R32(c.esp + 0x58u);  // 0007DE72 mov edi, [esp+0x58]
    LoadSS(c, 0, R32(c.edi));  // 0007DE76 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp));  // 0007DE7A mulss xmm0, [ebp]
    Push(c, c.ecx);  // 0007DE7F push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0007DE80 movss [esp], xmm0
    Push(c, c.ebx);  // 0007DE85 push ebx
    W32(c.esp + 0x18u, c.eax);  // 0007DE86 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x4Cu);  // 0007DE8A mov eax, [esp+0x4C]
    Push(c, c.edx);  // 0007DE8E push edx
    W8(c.esp + 0x54u, uint8_t((c.ecx & 0xFF)));  // 0007DE8F mov byte ptr [esp+0x54], cl
    Push(c, c.eax);  // 0007DE93 push eax
    c.ecx = c.esp + 0x20u;  // 0007DE94 lea ecx, [esp+0x20]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0007DE98 mov byte ptr [esp+0x24], 0x00
    W8(c.esp + 0x25u, uint8_t(0xFFu));  // 0007DE9D mov byte ptr [esp+0x25], 0xFF
    W16(c.esp + 0x26u, uint16_t(0x0u));  // 0007DEA2 mov word ptr [esp+0x26], 0x00
    CallAt(c, 0x0007CB10, 0x0007DEAE);  // 0007DEA9 call 0x0007CB10
    c.ecx = uint32_t(R8(c.esp + 0x48u));  // 0007DEAE movzx ecx, byte ptr [esp+0x48]
    c.edx = R32(c.esi);  // 0007DEB3 mov edx, [esi]
    c.edx = c.edx + c.ecx;  // 0007DEB5 add edx, ecx
    c.eax = c.edx;  // 0007DEB7 mov eax, edx
    c.ecx = c.eax;  // 0007DEB9 mov ecx, eax
    c.ecx = c.ecx + 1u;  // 0007DEBB inc ecx
    W32(c.esi, c.edx);  // 0007DEBC mov [esi], edx
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0007DEBE mov dl, byte ptr [eax]
    Push(c, c.ecx);  // 0007DEC0 push ecx
    W32(c.esi, c.ecx);  // 0007DEC1 mov [esi], ecx
    LoadSS(c, 0, R32(c.edi));  // 0007DEC3 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp));  // 0007DEC7 mulss xmm0, [ebp]
    c.eax = c.ecx;  // 0007DECC mov eax, ecx
    c.ecx = R32(c.esp + 0x48u);  // 0007DECE mov ecx, [esp+0x48]
    W32(c.esp, c.xmm[0].u[0]);  // 0007DED2 movss [esp], xmm0
    W32(c.esp + 0x24u, c.eax);  // 0007DED7 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x54u);  // 0007DEDB mov eax, [esp+0x54]
    Push(c, c.ebx);  // 0007DEDF push ebx
    c.ecx = c.ecx + 0x4u;  // 0007DEE0 add ecx, 0x04
    Push(c, c.eax);  // 0007DEE3 push eax
    Push(c, c.ecx);  // 0007DEE4 push ecx
    c.ecx = c.esp + 0x30u;  // 0007DEE5 lea ecx, [esp+0x30]
    W8(c.esp + 0x58u, uint8_t((c.edx & 0xFF)));  // 0007DEE9 mov byte ptr [esp+0x58], dl
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0007DEED mov byte ptr [esp+0x34], 0x00
    W8(c.esp + 0x35u, uint8_t(0xFFu));  // 0007DEF2 mov byte ptr [esp+0x35], 0xFF
    W16(c.esp + 0x36u, uint16_t(0x0u));  // 0007DEF7 mov word ptr [esp+0x36], 0x00
    CallAt(c, 0x0007CB10, 0x0007DF03);  // 0007DEFE call 0x0007CB10
    c.edx = uint32_t(R8(c.esp + 0x48u));  // 0007DF03 movzx edx, byte ptr [esp+0x48]
    c.eax = R32(c.esi);  // 0007DF08 mov eax, [esi]
    c.eax = c.eax + c.edx;  // 0007DF0A add eax, edx
    c.edx = R32(c.esp + 0x44u);  // 0007DF0C mov edx, [esp+0x44]
    W32(c.esi, c.eax);  // 0007DF10 mov [esi], eax
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0007DF12 mov al, byte ptr [eax]
    c.ecx = R32(c.esi);  // 0007DF14 mov ecx, [esi]
    c.ecx = c.ecx + 1u;  // 0007DF16 inc ecx
    Push(c, c.ecx);  // 0007DF17 push ecx
    W32(c.esi, c.ecx);  // 0007DF18 mov [esi], ecx
    LoadSS(c, 0, R32(c.edi));  // 0007DF1A movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp));  // 0007DF1E mulss xmm0, [ebp]
    W32(c.esp, c.xmm[0].u[0]);  // 0007DF23 movss [esp], xmm0
    W8(c.esp + 0x4Cu, uint8_t((c.eax & 0xFF)));  // 0007DF28 mov byte ptr [esp+0x4C], al
    c.eax = c.ecx;  // 0007DF2C mov eax, ecx
    c.ecx = R32(c.esp + 0x54u);  // 0007DF2E mov ecx, [esp+0x54]
    Push(c, c.ebx);  // 0007DF32 push ebx
    Push(c, c.ecx);  // 0007DF33 push ecx
    c.edx = c.edx + 0x8u;  // 0007DF34 add edx, 0x08
    W32(c.esp + 0x3Cu, c.eax);  // 0007DF37 mov [esp+0x3C], eax
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0007DF3B mov byte ptr [esp+0x40], 0x00
    W8(c.esp + 0x41u, uint8_t(0xFFu));  // 0007DF40 mov byte ptr [esp+0x41], 0xFF
    W16(c.esp + 0x42u, uint16_t(0x0u));  // 0007DF45 mov word ptr [esp+0x42], 0x00
    Push(c, c.edx);  // 0007DF4C push edx
    c.ecx = c.esp + 0x40u;  // 0007DF4D lea ecx, [esp+0x40]
    CallAt(c, 0x0007CB10, 0x0007DF56);  // 0007DF51 call 0x0007CB10
    c.eax = uint32_t(R8(c.esp + 0x48u));  // 0007DF56 movzx eax, byte ptr [esp+0x48]
    c.ecx = R32(c.esi);  // 0007DF5B mov ecx, [esi]
    c.edi = Pop(c);  // 0007DF5D pop edi
    c.ecx = c.ecx + c.eax;  // 0007DF5E add ecx, eax
    W32(c.esi, c.ecx);  // 0007DF60 mov [esi], ecx
    c.esi = Pop(c);  // 0007DF62 pop esi
    c.ebp = Pop(c);  // 0007DF63 pop ebp
    c.ebx = Pop(c);  // 0007DF64 pop ebx
    c.esp = c.esp + 0x30u;  // 0007DF65 add esp, 0x30
    return Ret(c);  // 0007DF68 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0007CB10) { decomp::exact::NAL_EntropyReader_DecodeFloats(ctx); }
DECOMP_FUNC(0007CEA0) { decomp::exact::NAL_EntropyReader_Decode(ctx); }
DECOMP_FUNC(0007DE50) { decomp::exact::NAL_EntropyFloat3_DecodeChannelBlock(ctx); }
