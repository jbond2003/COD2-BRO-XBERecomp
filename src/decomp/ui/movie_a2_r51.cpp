// ui / movie, agent 2 round 51: movie header, sound buffer and its start
// (functions dropped in earlier rounds because they drive the host's sound, device, files or memory; checked with every
// such call stood in). Drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line
// keeps the instruction it comes from): the same registers, pushes and return addresses as the game.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// Movie_ReadHeader (000CBCE0): (ecx the movie, file, a flag kept at +0x74, offset, unused; ret 0x10) the 0x400-byte header read (File_ReadAt): size, width, height, rate, block kind and the two 64-byte tables, the read block halved until four fit in the file, the frame size by block kind (1, 3 or 7) and the open call (vtable +0xC); 0, or -1 for a short read or an unknown kind
void Movie_ReadHeader(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000CBCE0 push ebx
    Push(c, c.ebp);  // 000CBCE1 push ebp
    Push(c, c.esi);  // 000CBCE2 push esi
    Push(c, c.edi);  // 000CBCE3 push edi
    Push(c, 0x0u);  // 000CBCE4 push 0x00
    c.ebx = c.ecx;  // 000CBCE6 mov ebx, ecx
    Push(c, 0x40u);  // 000CBCE8 push 0x40
    Push(c, 0x400u);  // 000CBCEA push 0x400
    W32(c.ebx + 0x44u, 0xFFFFFFFFu);  // 000CBCEF mov dword ptr [ebx+0x44], 0xFFFFFFFF
    CallAt(c, 0x00093950, 0x000CBCFB);  // 000CBCF6 call 0x00093950
    c.esi = R32(c.esp + 0x28u);  // 000CBCFB mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0x20u);  // 000CBCFF mov edi, [esp+0x20]
    Push(c, 0x400u);  // 000CBD03 push 0x400
    c.ebp = c.eax;  // 000CBD08 mov ebp, eax
    Push(c, c.ebp);  // 000CBD0A push ebp
    Push(c, c.esi);  // 000CBD0B push esi
    Push(c, c.edi);  // 000CBD0C push edi
    CallAt(c, 0x000CAFF0, 0x000CBD12);  // 000CBD0D call 0x000CAFF0
    c.esp = c.esp + 0x1Cu;  // 000CBD12 add esp, 0x1C
    if (c.eax != 0x400u) goto loc_000CBDBB;  // 000CBD1A jnz 0x000CBDBB
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 000CBD20 mov al, byte ptr [esp+0x18]
    W32(c.ebx + 0x54u, c.edi);  // 000CBD24 mov [ebx+0x54], edi
    W32(c.ebx + 0x50u, c.esi);  // 000CBD27 mov [ebx+0x50], esi
    W8(c.ebx + 0x74u, uint8_t((c.eax & 0xFF)));  // 000CBD2A mov byte ptr [ebx+0x74], al
    c.ecx = R32(c.ebp + 0x4u);  // 000CBD2D mov ecx, [ebp+0x04]
    W32(c.ebx + 0x78u, c.ecx);  // 000CBD30 mov [ebx+0x78], ecx
    c.edx = uint32_t(R16(c.ebp + 0x8u));  // 000CBD33 movzx edx, word ptr [ebp+0x08]
    W32(c.ebx + 0x4u, c.edx);  // 000CBD37 mov [ebx+0x04], edx
    c.eax = uint32_t(R16(c.ebp + 0xAu));  // 000CBD3A movzx eax, word ptr [ebp+0x0A]
    W32(c.ebx + 0x8u, c.eax);  // 000CBD3E mov [ebx+0x08], eax
    c.ecx = uint32_t(R16(c.ebp + 0xCu));  // 000CBD41 movzx ecx, word ptr [ebp+0x0C]
    W32(c.ebx + 0x3Cu, c.ecx);  // 000CBD45 mov [ebx+0x3C], ecx
    c.edx = uint32_t(R8(c.ebp + 0xEu));  // 000CBD48 movzx edx, byte ptr [ebp+0x0E]
    W32(c.ebx + 0x70u, c.edx);  // 000CBD4C mov [ebx+0x70], edx
    c.esi = c.ebp + 0x10u;  // 000CBD4F lea esi, [ebp+0x10]
    c.edi = c.ebx + 0x98u;  // 000CBD52 lea edi, [ebx+0x98]
    c.ecx = 0x10u;  // 000CBD58 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 000CBD5D rep movsd
    c.esi = c.ebp + 0x50u;  // 000CBD5F lea esi, [ebp+0x50]
    c.edi = c.ebx + 0xD8u;  // 000CBD62 lea edi, [ebx+0xD8]
    c.ecx = 0x10u;  // 000CBD68 mov ecx, 0x10
    Push(c, c.ebp);  // 000CBD6D push ebp
    x86_rep_movs(c, kernel::g_base, 4);  // 000CBD6E rep movsd
    CallAt(c, 0x000939B0, 0x000CBD75);  // 000CBD70 call 0x000939B0
    c.eax = R32(c.ebx + 0x78u);  // 000CBD75 mov eax, [ebx+0x78]
    c.esp = c.esp + 0x4u;  // 000CBD78 add esp, 0x04
    ua = c.eax; ub = 0x100000u;
    W32(c.ebx + 0x14u, 0x40000u);  // 000CBD80 mov dword ptr [ebx+0x14], 0x40000
    if (int32_t(ua) >= int32_t(ub)) goto loc_000CBDA4;  // 000CBD87 jnl 0x000CBDA4
loc_000CBD90:
    c.esi = R32(c.ebx + 0x14u);  // 000CBD90 mov esi, [ebx+0x14]
    c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 000CBD93 sar esi, 0x01
    c.eax = c.esi;  // 000CBD95 mov eax, esi
    W32(c.ebx + 0x14u, c.esi);  // 000CBD97 mov [ebx+0x14], esi
    c.ecx = R32(c.ebx + 0x78u);  // 000CBD9A mov ecx, [ebx+0x78]
    c.eax = c.eax << 2u;  // 000CBD9D shl eax, 0x02
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_000CBD90;  // 000CBDA2 jl 0x000CBD90
loc_000CBDA4:
    c.eax = R32(c.ebx + 0x70u);  // 000CBDA4 mov eax, [ebx+0x70]
    c.eax = c.eax - 1u;  // 000CBDA7 dec eax
    ua = c.eax;
    W32(c.ebx + 0xCu, 0x0u);  // 000CBDA8 mov dword ptr [ebx+0x0C], 0x00
    if (ua == 0) goto loc_000CBDE7;  // 000CBDAF jz 0x000CBDE7
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 000CBDB1 sub eax, 0x02
    if (ua == ub) goto loc_000CBDD6;  // 000CBDB4 jz 0x000CBDD6
    ua = c.eax; ub = 0x4u;
    c.eax = c.eax - 0x4u;  // 000CBDB6 sub eax, 0x04
    if (ua == ub) goto loc_000CBDC5;  // 000CBDB9 jz 0x000CBDC5
loc_000CBDBB:
    c.edi = Pop(c);  // 000CBDBB pop edi
    c.esi = Pop(c);  // 000CBDBC pop esi
    c.ebp = Pop(c);  // 000CBDBD pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CBDBE or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000CBDC1 pop ebx
    return Ret(c, 0x10);  // 000CBDC2 ret 0x10
loc_000CBDC5:
    c.ecx = R32(c.ebx + 0x8u);  // 000CBDC5 mov ecx, [ebx+0x08]
    c.eax = R32(c.ebx + 0x4u);  // 000CBDC8 mov eax, [ebx+0x04]
    c.ecx = c.ecx + 0x8u;  // 000CBDCB add ecx, 0x08
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.eax));  // 000CBDCE imul ecx, eax
    c.ecx = c.ecx + c.ecx * 2;  // 000CBDD1 lea ecx, [ecx+ecx*2]
    goto loc_000CBDF0;  // 000CBDD4 jmp 0x000CBDF0
loc_000CBDD6:
    c.eax = R32(c.ebx + 0x4u);  // 000CBDD6 mov eax, [ebx+0x04]
    c.ecx = R32(c.ebx + 0x8u);  // 000CBDD9 mov ecx, [ebx+0x08]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.eax));  // 000CBDDC imul ecx, eax
    c.edx = c.ecx + c.ecx * 2;  // 000CBDDF lea edx, [ecx+ecx*2]
    W32(c.ebx + 0xCu, c.edx);  // 000CBDE2 mov [ebx+0x0C], edx
    goto loc_000CBDF3;  // 000CBDE5 jmp 0x000CBDF3
loc_000CBDE7:
    c.eax = R32(c.ebx + 0x4u);  // 000CBDE7 mov eax, [ebx+0x04]
    c.ecx = c.eax + c.eax * 2;  // 000CBDEA lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 3u;  // 000CBDED shl ecx, 0x03
loc_000CBDF0:
    W32(c.ebx + 0xCu, c.ecx);  // 000CBDF0 mov [ebx+0x0C], ecx
loc_000CBDF3:
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x74u)));  // 000CBDF3 mov cl, byte ptr [ebx+0x74]
    if ((c.ecx & 0xFF) != 0) {  // 000CBDF8 jz 0x000CBE05
        c.ecx = R32(c.ebx + 0xCu);  // 000CBDFA mov ecx, [ebx+0x0C]
        c.eax = c.eax << 6u;  // 000CBDFD shl eax, 0x06
        c.ecx = c.ecx + c.eax;  // 000CBE00 add ecx, eax
        W32(c.ebx + 0xCu, c.ecx);  // 000CBE02 mov [ebx+0x0C], ecx
    }
    c.edx = R32(c.ebx);  // 000CBE05 mov edx, [ebx]
    c.ecx = c.ebx;  // 000CBE07 mov ecx, ebx
    CallAt(c, R32(c.edx + 0xCu), 0x000CBE0C);  // 000CBE09 call [edx+0x0C]
    c.edi = Pop(c);  // 000CBE0C pop edi
    c.esi = Pop(c);  // 000CBE0D pop esi
    c.ebp = Pop(c);  // 000CBE0E pop ebp
    c.eax = 0u;  // 000CBE0F xor eax, eax
    c.ebx = Pop(c);  // 000CBE11 pop ebx
    return Ret(c, 0x10);  // 000CBE12 ret 0x10
}

// Movie_StartAudio (000CBE80): (ecx the movie) with sound on (+0x148): the buffer 0x920850's volume from the master group volume (clamped to 0x83ED50..1, log10 times 0x83ECC8), and when it is not playing yet, its position set (0x92084C) and played looped
void Movie_StartAudio(X86Context& c) {
    double da = 0, db = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x148u)));  // 000CBE80 mov al, byte ptr [ecx+0x148]
    c.esp = c.esp - 0x8u;  // 000CBE86 sub esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_000CBF22;  // 000CBE8B jz 0x000CBF22
    CallAt(c, 0x000C64D0, 0x000CBE96);  // 000CBE91 call 0x000C64D0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000CBE96 fst [esp]
    x87_push(c, double(F(0x83ED50u)));  // 000CBE99 fld [0x0083ED50]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000CBE9F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000CBEA1 fstp st0
    if (da > db) {  // 000CBEA3 jbe 0x000CBEAF
        LoadSS(c, 0, R32(0x83ED50u));  // 000CBEA5 movss xmm0, dword ptr [0x0083ED50]
        goto loc_000CBEC1;  // 000CBEAD jmp 0x000CBEC1
    }
    LoadSS(c, 1, R32(c.esp));  // 000CBEAF movss xmm1, dword ptr [esp]
    LoadSS(c, 0, R32(0x83EB20u));  // 000CBEB4 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_000CBEC6;  // 000CBEBF jbe 0x000CBEC6
loc_000CBEC1:
    W32(c.esp, c.xmm[0].u[0]);  // 000CBEC1 movss [esp], xmm0
loc_000CBEC6:
    x87_push(c, double(F(c.esp)));  // 000CBEC6 fld [esp]
    { x87_push(c, 0.301029995663981195214); }  // 000CBEC9 fldlg2
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 000CBECB fxch st1
    { double v = ST(c, 1) * std::log2(ST(c, 0)); x87_pop(c); ST(c, 0) = v; }  // 000CBECD fyl2x
    { uint32_t ea = (uint32_t)(0x83ECC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000CBECF fmul [0x0083ECC8]
    CallAt(c, 0x001F0BF4, 0x000CBEDA);  // 000CBED5 call 0x001F0BF4
    Push(c, c.eax);  // 000CBEDA push eax
    c.eax = R32(0x920850u);  // 000CBEDB mov eax, [0x00920850]
    Push(c, c.eax);  // 000CBEE0 push eax
    CallAt(c, 0x003C76DB, 0x000CBEE6);  // 000CBEE1 call 0x003C76DB
    c.edx = R32(0x920850u);  // 000CBEE6 mov edx, [0x00920850]
    c.ecx = c.esp + 0x4u;  // 000CBEEC lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 000CBEF0 push ecx
    Push(c, c.edx);  // 000CBEF1 push edx
    CallAt(c, 0x003C77EF, 0x000CBEF7);  // 000CBEF2 call 0x003C77EF
    if ((uint32_t(R8(c.esp + 0x4u)) & 0x1u) != 0) goto loc_000CBF22;  // 000CBEFC jnz 0x000CBF22
    c.eax = R32(0x92084Cu);  // 000CBEFE mov eax, [0x0092084C]
    c.ecx = R32(0x920850u);  // 000CBF03 mov ecx, [0x00920850]
    Push(c, c.eax);  // 000CBF09 push eax
    Push(c, c.ecx);  // 000CBF0A push ecx
    CallAt(c, 0x003C780B, 0x000CBF10);  // 000CBF0B call 0x003C780B
    c.edx = R32(0x920850u);  // 000CBF10 mov edx, [0x00920850]
    Push(c, 0x1u);  // 000CBF16 push 0x01
    Push(c, 0x0u);  // 000CBF18 push 0x00
    Push(c, 0x0u);  // 000CBF1A push 0x00
    Push(c, c.edx);  // 000CBF1C push edx
    CallAt(c, 0x003C7753, 0x000CBF22);  // 000CBF1D call 0x003C7753
loc_000CBF22:
    c.esp = c.esp + 0x8u;  // 000CBF22 add esp, 0x08
    return Ret(c);  // 000CBF25 ret
}

// SndSys_InitDevice (000CE070): the movie sound buffer: DirectSound made, an Xbox ADPCM stereo 48000 Hz buffer of 0x12000 bytes (0x920850) over its own zeroed memory (0x920848), its play and loop regions, and on a PAL console (XGetVideoStandard 3) late frames dropped; al 1, or 0 when DirectSound or the buffer cannot be made
void SndSys_InitDevice(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 000CE070 sub esp, 0x30
    c.eax = 0u;  // 000CE073 xor eax, eax
    W32(c.esp + 0x4u, c.eax);  // 000CE075 mov [esp+0x04], eax
    c.ecx = 0u;  // 000CE079 xor ecx, ecx
    W32(c.esp + 0x8u, c.eax);  // 000CE07B mov [esp+0x08], eax
    W32(c.esp + 0x18u, c.ecx);  // 000CE07F mov [esp+0x18], ecx
    W32(c.esp + 0xCu, c.eax);  // 000CE083 mov [esp+0x0C], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 000CE087 mov [esp+0x1C], ecx
    W32(c.esp + 0x10u, c.eax);  // 000CE08B mov [esp+0x10], eax
    W32(c.esp + 0x20u, c.ecx);  // 000CE08F mov [esp+0x20], ecx
    W32(c.esp + 0x14u, c.eax);  // 000CE093 mov [esp+0x14], eax
    W32(c.esp + 0x24u, c.ecx);  // 000CE097 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.ecx);  // 000CE09B mov [esp+0x28], ecx
    c.eax = 0x2u;  // 000CE09F mov eax, 0x02
    W16(c.esp + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 000CE0A4 mov word ptr [esp+0x06], ax
    W16(c.esp + 0x14u, uint16_t((c.eax & 0xFFFF)));  // 000CE0A9 mov word ptr [esp+0x14], ax
    Push(c, c.ecx);  // 000CE0AE push ecx
    c.eax = c.esp + 0x4u;  // 000CE0AF lea eax, [esp+0x04]
    Push(c, c.eax);  // 000CE0B3 push eax
    c.edx = c.esp + 0xCu;  // 000CE0B4 lea edx, [esp+0x0C]
    Push(c, c.ecx);  // 000CE0B8 push ecx
    W16(c.esp + 0x10u, uint16_t(0x69u));  // 000CE0B9 mov word ptr [esp+0x10], 0x69
    W16(c.esp + 0x22u, uint16_t(0x40u));  // 000CE0C0 mov word ptr [esp+0x22], 0x40
    W16(c.esp + 0x1Eu, uint16_t(0x4u));  // 000CE0C7 mov word ptr [esp+0x1E], 0x04
    W32(c.esp + 0x14u, 0xBB80u);  // 000CE0CE mov dword ptr [esp+0x14], 0xBB80
    W16(c.esp + 0x1Cu, uint16_t(0x48u));  // 000CE0D6 mov word ptr [esp+0x1C], 0x48
    W32(c.esp + 0x18u, 0xD2F0u);  // 000CE0DD mov dword ptr [esp+0x18], 0xD2F0
    W32(c.esp + 0x38u, c.ecx);  // 000CE0E5 mov [esp+0x38], ecx
    W32(c.esp + 0x24u, 0x18u);  // 000CE0E9 mov dword ptr [esp+0x24], 0x18
    W32(c.esp + 0x28u, c.ecx);  // 000CE0F1 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, 0x12000u);  // 000CE0F5 mov dword ptr [esp+0x2C], 0x12000
    W32(c.esp + 0x30u, c.edx);  // 000CE0FD mov [esp+0x30], edx
    CallAt(c, 0x003C955D, 0x000CE106);  // 000CE101 call 0x003C955D
    if (int32_t(c.eax) >= 0) {  // 000CE108 jl 0x000CE123
        c.edx = R32(c.esp);  // 000CE10A mov edx, [esp]
        Push(c, 0x0u);  // 000CE10D push 0x00
        Push(c, 0x920850u);  // 000CE10F push 0x920850
        c.ecx = c.esp + 0x20u;  // 000CE114 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 000CE118 push ecx
        Push(c, c.edx);  // 000CE119 push edx
        CallAt(c, 0x003C92BB, 0x000CE11F);  // 000CE11A call 0x003C92BB
        if (int32_t(c.eax) >= 0) goto loc_000CE129;  // 000CE121 jnl 0x000CE129
    }
    SetLow8(c.eax, 0u);  // 000CE123 xor al, al
    c.esp = c.esp + 0x30u;  // 000CE125 add esp, 0x30
    return Ret(c);  // 000CE128 ret
loc_000CE129:
    Push(c, c.edi);  // 000CE129 push edi
    Push(c, 0x0u);  // 000CE12A push 0x00
    Push(c, 0x1000u);  // 000CE12C push 0x1000
    Push(c, 0x12000u);  // 000CE131 push 0x12000
    CallAt(c, 0x00093950, 0x000CE13B);  // 000CE136 call 0x00093950
    c.edi = c.eax;  // 000CE13B mov edi, eax
    c.esp = c.esp + 0xCu;  // 000CE13D add esp, 0x0C
    c.eax = 0u;  // 000CE140 xor eax, eax
    W32(0x920848u, c.edi);  // 000CE142 mov [0x00920848], edi
    c.ecx = 0x4800u;  // 000CE148 mov ecx, 0x4800
    x86_rep_stos(c, kernel::g_base, 4);  // 000CE14D rep stosd
    c.eax = R32(0x920848u);  // 000CE14F mov eax, [0x00920848]
    c.ecx = R32(0x920850u);  // 000CE154 mov ecx, [0x00920850]
    Push(c, 0x12000u);  // 000CE15A push 0x12000
    Push(c, c.eax);  // 000CE15F push eax
    Push(c, c.ecx);  // 000CE160 push ecx
    CallAt(c, 0x003C8AA9, 0x000CE166);  // 000CE161 call 0x003C8AA9
    c.edx = R32(0x920850u);  // 000CE166 mov edx, [0x00920850]
    Push(c, 0x12000u);  // 000CE16C push 0x12000
    Push(c, 0x0u);  // 000CE171 push 0x00
    Push(c, c.edx);  // 000CE173 push edx
    CallAt(c, 0x003C8435, 0x000CE179);  // 000CE174 call 0x003C8435
    c.eax = R32(0x920850u);  // 000CE179 mov eax, [0x00920850]
    Push(c, 0x0u);  // 000CE17E push 0x00
    Push(c, 0x0u);  // 000CE180 push 0x00
    Push(c, c.eax);  // 000CE182 push eax
    CallAt(c, 0x003C77CF, 0x000CE188);  // 000CE183 call 0x003C77CF
    CallAt(c, 0x001E75DF, 0x000CE18D);  // 000CE188 call 0x001E75DF
    ua = c.eax; ub = 0x3u;
    c.edi = Pop(c);  // 000CE190 pop edi
    if (ua == ub) {  // 000CE191 jnz 0x000CE19D
        Push(c, 0x1u);  // 000CE193 push 0x01
        CallAt(c, 0x000CF120, 0x000CE19A);  // 000CE195 call 0x000CF120
        c.esp = c.esp + 0x4u;  // 000CE19A add esp, 0x04
    }
    SetLow8(c.eax, 0x1u);  // 000CE19D mov al, 0x01
    c.esp = c.esp + 0x30u;  // 000CE19F add esp, 0x30
    return Ret(c);  // 000CE1A2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000CBCE0) { decomp::Movie_ReadHeader(ctx); }
DECOMP_FUNC(000CBE80) { decomp::Movie_StartAudio(ctx); }
DECOMP_FUNC(000CE070) { decomp::SndSys_InitDevice(ctx); }
