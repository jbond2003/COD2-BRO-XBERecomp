// renderer / ngl, agent 1 round 88: the end of a frame, DDS textures and the per frame memory
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// packed SSE: a op= b lane by lane
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// nglEndFrame (00064EC0): the end of a rendered frame: the debug lines and the counters drawn, the scene tree rendered, the before and after swap callbacks (0x9025B8 to 0x9025CC) called, the frame timed with rdtsc and its times kept, a fence put in and the buffers swapped, the render states restored, and the screenshot saved when one was asked for
void nglEndFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00064EC0 push ebp
    c.ebp = c.esp;  // 00064EC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00064EC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 00064EC6 sub esp, 0x14
    Push(c, c.ebx);  // 00064EC9 push ebx
    Push(c, c.esi);  // 00064ECA push esi
    Push(c, c.edi);  // 00064ECB push edi
    CallAt(c, 0x0006BF70, 0x00064ED1);  // 00064ECC call 0x0006BF70
    LoadSS(c, 0, R32(0x903C74u));  // 00064ED1 movss xmm0, dword ptr [0x00903C74]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00064ED9 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x903C70u));  // 00064EDF movss xmm0, dword ptr [0x00903C70]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00064EE7 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 00064EED xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00064EF0 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00064EF6 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00064EFC movaps xmm0, [esp+0x10]
    c.edx = c.esp + 0x10u;  // 00064F01 lea edx, [esp+0x10]
    c.ecx = 0u;  // 00064F05 xor ecx, ecx
    M128(c.esp + 0x10u) = c.xmm[0];  // 00064F07 movaps [esp+0x10], xmm0
    CallAt(c, 0x003E7440, 0x00064F11);  // 00064F0C call 0x003E7440
    SetLow8(c.eax, uint32_t(R8(0x902C00u)));  // 00064F11 mov al, byte ptr [0x00902C00]
    c.ebx = 0u;  // 00064F16 xor ebx, ebx
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 00064F1A jz 0x00064F21
        CallAt(c, 0x00064780, 0x00064F21);  // 00064F1C call 0x00064780
    }
    if (uint32_t(R8(0x902C01u)) != (c.ebx & 0xFF)) {  // 00064F27 jz 0x00064F2E
        CallAt(c, 0x0006BB50, 0x00064F2E);  // 00064F29 call 0x0006BB50
    }
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 00064F2E rdtsc
    W32(c.esp + 0x10u, c.eax);  // 00064F30 mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.edx);  // 00064F34 mov [esp+0x0C], edx
    c.edx = R32(c.esp + 0x10u);  // 00064F38 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00064F3C mov ecx, [esp+0x0C]
    c.edi = R32(0x902BA8u);  // 00064F40 mov edi, [0x00902BA8]
    c.eax = 0u;  // 00064F46 xor eax, eax
    c.esi = 0u;  // 00064F48 xor esi, esi
    c.eax = c.eax | c.edx;  // 00064F4A or eax, edx
    c.ecx = c.ecx | c.esi;  // 00064F4C or ecx, esi
    c.esi = R32(0x902BACu);  // 00064F4E mov esi, [0x00902BAC]
    ua = c.eax; ub = c.edi;
    c.eax = c.eax - c.edi;  // 00064F54 sub eax, edi
    c.ecx = c.ecx - c.esi - ((ua < ub) ? 1u : 0u);  // 00064F56 sbb ecx, esi
    W32(c.esp + 0x10u, c.eax);  // 00064F58 mov [esp+0x10], eax
    W32(0x902BA8u, c.eax);  // 00064F5C mov [0x00902BA8], eax
    c.eax = c.ecx;  // 00064F61 mov eax, ecx
    W32(0x902BACu, c.ecx);  // 00064F63 mov [0x00902BAC], ecx
    c.ecx = c.ecx & 0x7FFFFFFFu;  // 00064F69 and ecx, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.ecx);  // 00064F6F mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 00064F73 fild [esp+0x10]
    c.eax = c.eax & 0x80000000u;  // 00064F77 and eax, 0x80000000
    W32(c.esp + 0x14u, c.eax);  // 00064F7C mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.ebx);  // 00064F80 mov [esp+0x10], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 00064F84 fild [esp+0x10]
    { ST(c, 0) = -ST(c, 0); }  // 00064F88 fchs
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00064F8A faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00064F8C fmul [0x0083ED64]
    FstpF(c, 0x902BE4u);  // 00064F92 fstp [0x00902BE4]
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 00064F98 rdtsc
    W32(c.esp + 0xCu, c.eax);  // 00064F9A mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.edx);  // 00064F9E mov [esp+0x10], edx
    c.ecx = R32(c.esp + 0x10u);  // 00064FA2 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00064FA6 mov edx, [esp+0x0C]
    c.esi = 0u;  // 00064FAA xor esi, esi
    c.ecx = c.ecx | c.esi;  // 00064FAC or ecx, esi
    c.eax = 0u;  // 00064FAE xor eax, eax
    c.eax = c.eax | c.edx;  // 00064FB0 or eax, edx
    W32(0x902BB4u, c.ecx);  // 00064FB2 mov [0x00902BB4], ecx
    c.ecx = 0x902938u;  // 00064FB8 mov ecx, 0x902938
    W32(0x902BB0u, c.eax);  // 00064FBD mov [0x00902BB0], eax
    CallAt(c, 0x00066F20, 0x00064FC7);  // 00064FC2 call 0x00066F20
    c.eax = R32(0x9025A0u);  // 00064FC7 mov eax, [0x009025A0]
    W32(0x90259Cu, c.eax);  // 00064FCC mov [0x0090259C], eax
    CallAt(c, 0x00074330, 0x00064FD6);  // 00064FD1 call 0x00074330
    Push(c, c.ebx);  // 00064FD6 push ebx
    Push(c, 0x64580u);  // 00064FD7 push 0x64580
    Push(c, 0x1u);  // 00064FDC push 0x01
    CallAt(c, 0x003EB9C0, 0x00064FE3);  // 00064FDE call 0x003EB9C0
    CallAt(c, 0x00073340, 0x00064FE8);  // 00064FE3 call 0x00073340
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 00064FE8 rdtsc
    W32(c.esp + 0xCu, c.eax);  // 00064FEA mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.edx);  // 00064FEE mov [esp+0x10], edx
    c.ecx = R32(c.esp + 0x10u);  // 00064FF2 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00064FF6 mov edx, [esp+0x0C]
    c.eax = 0u;  // 00064FFA xor eax, eax
    c.ecx = c.ecx | c.esi;  // 00064FFC or ecx, esi
    c.esi = R32(0x902BB0u);  // 00064FFE mov esi, [0x00902BB0]
    c.eax = c.eax | c.edx;  // 00065004 or eax, edx
    c.edx = R32(0x902BB4u);  // 00065006 mov edx, [0x00902BB4]
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 0006500C sub eax, esi
    c.ecx = c.ecx - c.edx - ((ua < ub) ? 1u : 0u);  // 0006500E sbb ecx, edx
    W32(c.esp + 0x10u, c.eax);  // 00065010 mov [esp+0x10], eax
    W32(0x902BB0u, c.eax);  // 00065014 mov [0x00902BB0], eax
    c.eax = c.ecx;  // 00065019 mov eax, ecx
    W32(0x902BB4u, c.ecx);  // 0006501B mov [0x00902BB4], ecx
    c.ecx = c.ecx & 0x7FFFFFFFu;  // 00065021 and ecx, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.ecx);  // 00065027 mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 0006502B fild [esp+0x10]
    c.ecx = R32(0x902BB8u);  // 0006502F mov ecx, [0x00902BB8]
    c.eax = c.eax & 0x80000000u;  // 00065035 and eax, 0x80000000
    W32(c.esp + 0x14u, c.eax);  // 0006503A mov [esp+0x14], eax
    c.eax = R32(0x902BBCu);  // 0006503E mov eax, [0x00902BBC]
    W32(c.esp + 0x10u, c.ebx);  // 00065043 mov [esp+0x10], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 00065047 fild [esp+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 0006504B mov [esp+0x10], ecx
    c.ecx = c.eax;  // 0006504F mov ecx, eax
    { ST(c, 0) = -ST(c, 0); }  // 00065051 fchs
    c.eax = c.eax & 0x7FFFFFFFu;  // 00065053 and eax, 0x7FFFFFFF
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00065058 faddp st1, st0
    W32(c.esp + 0x14u, c.eax);  // 0006505A mov [esp+0x14], eax
    c.ecx = c.ecx & 0x80000000u;  // 0006505E and ecx, 0x80000000
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00065064 fmul [0x0083ED64]
    FstpF(c, 0x902BE0u);  // 0006506A fstp [0x00902BE0]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 00065070 fild [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 00065074 mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.ebx);  // 00065078 mov [esp+0x10], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 0006507C fild [esp+0x10]
    c.eax = R32(0x902BC4u);  // 00065080 mov eax, [0x00902BC4]
    { ST(c, 0) = -ST(c, 0); }  // 00065085 fchs
    c.edx = R32(0x902BC0u);  // 00065087 mov edx, [0x00902BC0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0006508D faddp st1, st0
    c.ecx = c.eax;  // 0006508F mov ecx, eax
    c.eax = c.eax & 0x7FFFFFFFu;  // 00065091 and eax, 0x7FFFFFFF
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00065096 fmul [0x0083ED64]
    W32(c.esp + 0x14u, c.eax);  // 0006509C mov [esp+0x14], eax
    c.eax = R32(0x903C48u);  // 000650A0 mov eax, [0x00903C48]
    W32(c.esp + 0x10u, c.edx);  // 000650A5 mov [esp+0x10], edx
    FstpF(c, 0x902B84u);  // 000650A9 fstp [0x00902B84]
    c.ecx = c.ecx & 0x80000000u;  // 000650AF and ecx, 0x80000000
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 000650B5 fild [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 000650B9 mov [esp+0x14], ecx
    ua = R32(0x903C54u); ub = c.eax;
    W32(c.esp + 0x10u, c.ebx);  // 000650C3 mov [esp+0x10], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 000650C7 fild [esp+0x10]
    { ST(c, 0) = -ST(c, 0); }  // 000650CB fchs
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000650CD faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000650CF fmul [0x0083ED64]
    FstpF(c, 0x902B88u);  // 000650D5 fstp [0x00902B88]
    if (ua == ub) {  // 000650DB jnz 0x000650E2
        c.eax = R32(0x903C4Cu);  // 000650DD mov eax, [0x00903C4C]
    }
    Push(c, c.ebx);  // 000650E2 push ebx
    W32(0x903C54u, c.eax);  // 000650E3 mov [0x00903C54], eax
    W32(0x903C50u, c.eax);  // 000650E8 mov [0x00903C50], eax
    CallAt(c, 0x003E72B0, 0x000650F2);  // 000650ED call 0x003E72B0
    Push(c, c.ebx);  // 000650F2 push ebx
    CallAt(c, 0x003E7820, 0x000650F8);  // 000650F3 call 0x003E7820
    Push(c, c.ebx);  // 000650F8 push ebx
    Push(c, c.ebx);  // 000650F9 push ebx
    Push(c, c.ebx);  // 000650FA push ebx
    W32(0x903C08u, c.ebx);  // 000650FB mov [0x00903C08], ebx
    W32(0x903C0Cu, c.ebx);  // 00065101 mov [0x00903C0C], ebx
    W32(0x903C10u, c.ebx);  // 00065107 mov [0x00903C10], ebx
    W32(0x903C88u, c.ebx);  // 0006510D mov [0x00903C88], ebx
    W32(0x903C8Cu, c.ebx);  // 00065113 mov [0x00903C8C], ebx
    W32(0x903C90u, c.ebx);  // 00065119 mov [0x00903C90], ebx
    CallAt(c, 0x003E75E0, 0x00065124);  // 0006511F call 0x003E75E0
    c.eax = R32(0x9025C0u);  // 00065124 mov eax, [0x009025C0]
    if (c.eax != c.ebx) {  // 0006512B jz 0x00065139
        c.ecx = R32(0x9025C4u);  // 0006512D mov ecx, [0x009025C4]
        Push(c, c.ecx);  // 00065133 push ecx
        CallAt(c, c.eax, 0x00065136);  // 00065134 call eax
        c.esp = c.esp + 0x4u;  // 00065136 add esp, 0x04
    }
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 00065139 rdtsc
    W32(c.esp + 0xCu, c.eax);  // 0006513B mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.edx);  // 0006513F mov [esp+0x10], edx
    c.eax = R32(c.esp + 0x10u);  // 00065143 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00065147 mov ecx, [esp+0x0C]
    c.edi = R32(0x902B90u);  // 0006514B mov edi, [0x00902B90]
    c.edx = 0u;  // 00065151 xor edx, edx
    c.edx = c.edx | c.ecx;  // 00065153 or edx, ecx
    c.esi = 0u;  // 00065155 xor esi, esi
    c.eax = c.eax | c.esi;  // 00065157 or eax, esi
    c.esi = R32(0x902B94u);  // 00065159 mov esi, [0x00902B94]
    ua = c.edx; ub = c.edi;
    c.edx = c.edx - c.edi;  // 0006515F sub edx, edi
    c.eax = c.eax - c.esi - ((ua < ub) ? 1u : 0u);  // 00065161 sbb eax, esi
    c.ecx = c.eax;  // 00065163 mov ecx, eax
    W32(c.esp + 0x10u, c.edx);  // 00065165 mov [esp+0x10], edx
    c.edx = R32(0x90286Cu);  // 00065169 mov edx, [0x0090286C]
    c.eax = c.eax & 0x7FFFFFFFu;  // 0006516F and eax, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.eax);  // 00065174 mov [esp+0x14], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 00065178 fild [esp+0x10]
    c.ecx = c.ecx & 0x80000000u;  // 0006517C and ecx, 0x80000000
    W32(c.esp + 0x14u, c.ecx);  // 00065182 mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.ebx);  // 00065186 mov [esp+0x10], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 0006518A fild [esp+0x10]
    Push(c, c.edx);  // 0006518E push edx
    { ST(c, 0) = -ST(c, 0); }  // 0006518F fchs
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00065191 faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00065193 fmul [0x0083ED64]
    FstpF(c, 0x902BD8u);  // 00065199 fstp [0x00902BD8]
    CallAt(c, 0x003E6210, 0x000651A4);  // 0006519F call 0x003E6210
    CallAt(c, 0x003E68F0, 0x000651A9);  // 000651A4 call 0x003E68F0
    W32(0x90286Cu, c.eax);  // 000651A9 mov [0x0090286C], eax
    c.eax = R32(0x9025B8u);  // 000651AE mov eax, [0x009025B8]
    if (c.eax == c.ebx) goto loc_000651C3;  // 000651B5 jz 0x000651C3
    c.ecx = R32(0x9025BCu);  // 000651B7 mov ecx, [0x009025BC]
    Push(c, c.ecx);  // 000651BD push ecx
    CallAt(c, c.eax, 0x000651C0);  // 000651BE call eax
    c.esp = c.esp + 0x4u;  // 000651C0 add esp, 0x04
loc_000651C3:
    if (uint32_t(R8(0x90288Cu)) != (c.ebx & 0xFF)) goto loc_000651C3;  // 000651C9 jnz 0x000651C3
    Push(c, c.ebx);  // 000651CB push ebx
    CallAt(c, 0x003EABE0, 0x000651D1);  // 000651CC call 0x003EABE0
    if (R32(0x8A3518u) != 0x11u) {  // 000651D8 jz 0x000651E4
        c.ecx = 0x902F08u;  // 000651DA mov ecx, 0x902F08
        CallAt(c, 0x00075D90, 0x000651E4);  // 000651DF call 0x00075D90
    }
    W32(0x9028E0u, R32(0x9028E0u) + 1u);  // 000651E4 inc [0x009028E0]
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 000651EA rdtsc
    W32(c.esp + 0xCu, c.eax);  // 000651EC mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.edx);  // 000651F0 mov [esp+0x10], edx
    c.eax = R32(c.esp + 0x10u);  // 000651F4 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 000651F8 mov ecx, [esp+0x0C]
    c.edi = R32(0x902B9Cu);  // 000651FC mov edi, [0x00902B9C]
    c.edx = 0u;  // 00065202 xor edx, edx
    c.edx = c.edx | c.ecx;  // 00065204 or edx, ecx
    c.ecx = R32(0x902B98u);  // 00065206 mov ecx, [0x00902B98]
    c.esi = 0u;  // 0006520C xor esi, esi
    c.eax = c.eax | c.esi;  // 0006520E or eax, esi
    W32(0x902B94u, c.eax);  // 00065210 mov [0x00902B94], eax
    W32(0x902B90u, c.edx);  // 00065215 mov [0x00902B90], edx
    c.edx = R32(0x902BA0u);  // 0006521B mov edx, [0x00902BA0]
    c.eax = R32(0x902BA4u);  // 00065221 mov eax, [0x00902BA4]
    ua = c.edx; ub = c.ecx;
    c.edx = c.edx - c.ecx;  // 00065226 sub edx, ecx
    c.eax = c.eax - c.edi - ((ua < ub) ? 1u : 0u);  // 00065228 sbb eax, edi
    c.ecx = c.eax;  // 0006522A mov ecx, eax
    c.eax = c.eax & 0x7FFFFFFFu;  // 0006522C and eax, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.eax);  // 00065231 mov [esp+0x14], eax
    c.eax = R32(0x902884u);  // 00065235 mov eax, [0x00902884]
    W32(c.esp + 0x10u, c.edx);  // 0006523A mov [esp+0x10], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 0006523E fild [esp+0x10]
    c.ecx = c.ecx & 0x80000000u;  // 00065242 and ecx, 0x80000000
    W32(c.esp + 0x14u, c.ecx);  // 00065248 mov [esp+0x14], ecx
    c.ecx = R32(0x902888u);  // 0006524C mov ecx, [0x00902888]
    W32(c.esp + 0x10u, c.ebx);  // 00065252 mov [esp+0x10], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 00065256 fild [esp+0x10]
    c.eax = c.eax - c.ecx;  // 0006525A sub eax, ecx
    ua = c.eax;
    { ST(c, 0) = -ST(c, 0); }  // 0006525E fchs
    W32(c.esp + 0x10u, c.eax);  // 00065260 mov [esp+0x10], eax
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00065264 faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00065266 fmul [0x0083ED64]
    FstpF(c, 0x902BD4u);  // 0006526C fstp [0x00902BD4]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00065272 fild [esp+0x10]
    if (int32_t(ua) < 0) {  // 00065276 jnl 0x0006527E
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00065278 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0006527E fmul [0x0083ED64]
    LoadSS(c, 0, R32(0x902BCCu));  // 00065284 movss xmm0, dword ptr [0x00902BCC]
    ua = uint32_t(R8(0x902B6Au)); ub = (c.ebx & 0xFF);
    FstpF(c, 0x902BDCu);  // 00065292 fstp [0x00902BDC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x902BDCu));  // 00065298 addss xmm0, [0x00902BDC]
    x87_push(c, double(F(0x83EB9Cu)));  // 000652A0 fld [0x0083EB9C]
    W32(0x902BCCu, c.xmm[0].u[0]);  // 000652A6 movss [0x00902BCC], xmm0
    { uint32_t ea = (uint32_t)(0x902BDCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000652AE fdiv [0x00902BDC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 000652B4 mulss xmm0, [0x0083EB4C]
    W32(0x902BD0u, c.xmm[0].u[0]);  // 000652BC movss [0x00902BD0], xmm0
    FstpF(c, 0x902BC8u);  // 000652C4 fstp [0x00902BC8]
    if (ua != ub) {  // 000652CA jz 0x000652DB
        Push(c, c.ebx);  // 000652CC push ebx
        CallAt(c, 0x000634D0, 0x000652D2);  // 000652CD call 0x000634D0
        c.esp = c.esp + 0x4u;  // 000652D2 add esp, 0x04
        W8(0x902B6Au, uint8_t((c.ebx & 0xFF)));  // 000652D5 mov byte ptr [0x00902B6A], bl
    }
    c.xmm[0] = X86Xmm{};  // 000652DB xorps xmm0, xmm0
    c.ecx = 0x20u;  // 000652DE mov ecx, 0x20
    c.esi = 0x902B78u;  // 000652E3 mov esi, 0x902B78
    c.edi = 0x902C10u;  // 000652E8 mov edi, 0x902C10
    x86_rep_movs(c, kernel::g_base, 4);  // 000652ED rep movsd
    W32(0x902BF0u, c.ebx);  // 000652EF mov [0x00902BF0], ebx
    W32(0x902B84u, c.xmm[0].u[0]);  // 000652F5 movss [0x00902B84], xmm0
    W32(0x902B88u, c.xmm[0].u[0]);  // 000652FD movss [0x00902B88], xmm0
    W32(0x902BECu, c.ebx);  // 00065305 mov [0x00902BEC], ebx
    W32(0x902BE8u, c.ebx);  // 0006530B mov [0x00902BE8], ebx
    W32(0x902BB8u, c.ebx);  // 00065311 mov [0x00902BB8], ebx
    W32(0x902BBCu, c.ebx);  // 00065317 mov [0x00902BBC], ebx
    W32(0x902BC0u, c.ebx);  // 0006531D mov [0x00902BC0], ebx
    W32(0x902BC4u, c.ebx);  // 00065323 mov [0x00902BC4], ebx
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 00065329 rdtsc
    W32(c.esp + 0xCu, c.eax);  // 0006532B mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.edx);  // 0006532F mov [esp+0x10], edx
    c.eax = R32(c.esp + 0xCu);  // 00065333 mov eax, [esp+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 00065337 mov edx, [esp+0x10]
    c.ecx = 0u;  // 0006533B xor ecx, ecx
    c.ecx = c.ecx | c.eax;  // 0006533D or ecx, eax
    c.eax = R32(0x9025C8u);  // 0006533F mov eax, [0x009025C8]
    c.esi = 0u;  // 00065344 xor esi, esi
    c.edx = c.edx | c.esi;  // 00065346 or edx, esi
    ua = c.eax; ub = c.ebx;
    W32(0x902B98u, c.ecx);  // 0006534A mov [0x00902B98], ecx
    W32(0x902B9Cu, c.edx);  // 00065350 mov [0x00902B9C], edx
    if (ua != ub) {  // 00065356 jz 0x00065364
        c.ecx = R32(0x9025CCu);  // 00065358 mov ecx, [0x009025CC]
        Push(c, c.ecx);  // 0006535E push ecx
        CallAt(c, c.eax, 0x00065361);  // 0006535F call eax
        c.esp = c.esp + 0x4u;  // 00065361 add esp, 0x04
    }
    c.edi = Pop(c);  // 00065364 pop edi
    c.esi = Pop(c);  // 00065365 pop esi
    W32(0x90259Cu, c.ebx);  // 00065366 mov [0x0090259C], ebx
    c.ebx = Pop(c);  // 0006536C pop ebx
    c.esp = c.ebp;  // 0006536D mov esp, ebp
    c.ebp = Pop(c);  // 0006536F pop ebp
    return Ret(c);  // 00065370 ret
}

// nglLoadDDS (0006B070): (the file's name record, its bytes, flags) a DDS file made a texture: the FourCC or the bit masks give the format, the levels' sizes added up, the levels swizzled or copied (nglSwizzleTextureLevels), a palette made for 8 bit ones (nglCreatePalette), and the texture registered (nglRegisterTexture)
void nglLoadDDS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 0006B070 sub esp, 0x18
    Push(c, c.esi);  // 0006B073 push esi
    c.esi = R32(c.esp + 0x24u);  // 0006B074 mov esi, [esp+0x24]
    c.eax = R32(c.esi);  // 0006B078 mov eax, [esi]
    SetLow8(c.ecx, (c.eax == 0x4D534444u) ? 1u : 0u);  // 0006B07F setz cl
    ua = c.eax; ub = 0x20534444u;
    W8(c.esp + 0x7u, uint8_t((c.ecx & 0xFF)));  // 0006B087 mov byte ptr [esp+0x07], cl
    if (ua != ub) {  // 0006B08B jz 0x0006B091
        if ((c.ecx & 0xFF) == 0) goto loc_0006B097;  // 0006B08F jz 0x0006B097
    }
    if (R32(c.esi + 0x4u) == 0x7Cu) goto loc_0006B09E;  // 0006B095 jz 0x0006B09E
loc_0006B097:
    SetLow8(c.eax, 0u);  // 0006B097 xor al, al
    c.esi = Pop(c);  // 0006B099 pop esi
    c.esp = c.esp + 0x18u;  // 0006B09A add esp, 0x18
    return Ret(c);  // 0006B09D ret
loc_0006B09E:
    c.edx = R32(c.esi + 0x70u);  // 0006B09E mov edx, [esi+0x70]
    Push(c, c.ebx);  // 0006B0A1 push ebx
    c.ebx = R32(c.esp + 0x24u);  // 0006B0A2 mov ebx, [esp+0x24]
    c.eax = 0xFE00u;  // 0006B0A6 mov eax, 0xFE00
    ua = c.eax; ub = c.edx;
    Push(c, c.edi);  // 0006B0AD push edi
    if ((ua & ub) == 0) goto loc_0006B0C5;  // 0006B0AE jz 0x0006B0C5
    W32(c.ebx + 0x4u, R32(c.ebx + 0x4u) | 0x10000000u);  // 0006B0B0 or dword ptr [ebx+0x04], 0x10000000
    if (R32(c.esi + 0x70u) == c.eax) goto loc_0006B0C5;  // 0006B0BA jz 0x0006B0C5
    c.edi = Pop(c);  // 0006B0BC pop edi
    c.ebx = Pop(c);  // 0006B0BD pop ebx
    SetLow8(c.eax, 0u);  // 0006B0BE xor al, al
    c.esi = Pop(c);  // 0006B0C0 pop esi
    c.esp = c.esp + 0x18u;  // 0006B0C1 add esp, 0x18
    return Ret(c);  // 0006B0C4 ret
loc_0006B0C5:
    c.edx = 0u;  // 0006B0C5 xor edx, edx
    ua = (c.ecx & 0xFF);
    c.eax = c.esi + 0x80u;  // 0006B0C9 lea eax, [esi+0x80]
    Push(c, c.ebp);  // 0006B0CF push ebp
    W32(c.esp + 0x14u, c.eax);  // 0006B0D0 mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.edx);  // 0006B0D4 mov [esp+0x1C], edx
    if (ua == 0) goto loc_0006B214;  // 0006B0D8 jz 0x0006B214
    c.ecx = 0u;  // 0006B0DE xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.eax)));  // 0006B0E0 mov cx, word ptr [eax]
    c.eax = c.eax + 0x2u;  // 0006B0E3 add eax, 0x02
    c.edx = c.eax;  // 0006B0E6 mov edx, eax
    c.edx = c.edx - c.esi;  // 0006B0E8 sub edx, esi
    c.edx = c.edx & 0x7u;  // 0006B0EA and edx, 0x07
    c.edi = 0x8u;  // 0006B0ED mov edi, 0x08
    c.edi = c.edi - c.edx;  // 0006B0F2 sub edi, edx
    c.eax = c.eax + c.edi;  // 0006B0F4 add eax, edi
    c.edi = (c.ecx & 0xFFFF);  // 0006B0F6 movzx edi, cx
    W32(c.esp + 0x1Cu, c.ecx);  // 0006B0F9 mov [esp+0x1C], ecx
    c.ecx = c.edi;  // 0006B0FD mov ecx, edi
    c.ecx = c.ecx << 5u;  // 0006B0FF shl ecx, 0x05
    c.ebp = c.eax;  // 0006B102 mov ebp, eax
    c.eax = c.eax + c.ecx;  // 0006B104 add eax, ecx
    c.edx = c.eax;  // 0006B106 mov edx, eax
    c.edx = c.edx - c.esi;  // 0006B108 sub edx, esi
    c.edx = c.edx & 0x7Fu;  // 0006B10A and edx, 0x7F
    c.ecx = 0x80u;  // 0006B10D mov ecx, 0x80
    c.ecx = c.ecx - c.edx;  // 0006B112 sub ecx, edx
    c.edx = c.edi;  // 0006B114 mov edx, edi
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x74u));  // 0006B116 imul edx, edx, 0x74
    Push(c, 0x0u);  // 0006B119 push 0x00
    c.eax = c.eax + c.ecx;  // 0006B11B add eax, ecx
    Push(c, 0x4u);  // 0006B11D push 0x04
    Push(c, c.edx);  // 0006B11F push edx
    W32(c.esp + 0x20u, c.eax);  // 0006B120 mov [esp+0x20], eax
    CallAt(c, 0x00093950, 0x0006B129);  // 0006B124 call 0x00093950
    W32(c.ebx + 0x50u, c.eax);  // 0006B129 mov [ebx+0x50], eax
    c.eax = 0u;  // 0006B12C xor eax, eax
    c.esp = c.esp + 0xCu;  // 0006B12E add esp, 0x0C
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 0006B133 mov [esp+0x20], eax
    if (ua <= ub) goto loc_0006B21C;  // 0006B137 jbe 0x0006B21C
    c.ebp = c.ebp + 0x8u;  // 0006B13D add ebp, 0x08
    W32(c.esp + 0x18u, c.eax);  // 0006B140 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x14u);  // 0006B144 mov eax, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 0006B148 mov [esp+0x24], ebp
    // 0006B14C lea esp, [esp] (filler)
loc_0006B150:
    if (uint32_t(R8(c.esi + 0x7Fu)) != 0x4Du) {  // 0006B154 jz 0x0006B164
        Push(c, 0x100u);  // 0006B156 push 0x100
        Push(c, c.eax);  // 0006B15B push eax
        CallAt(c, 0x0007B220, 0x0006B161);  // 0006B15C call 0x0007B220
        c.esp = c.esp + 0x8u;  // 0006B161 add esp, 0x08
    }
    c.ebp = R32(c.ebx + 0x50u);  // 0006B164 mov ebp, [ebx+0x50]
    c.ebp = c.ebp + R32(c.esp + 0x18u);  // 0006B167 add ebp, [esp+0x18]
    c.ecx = 0x1Du;  // 0006B16B mov ecx, 0x1D
    c.esi = c.ebx;  // 0006B170 mov esi, ebx
    c.edi = c.ebp;  // 0006B172 mov edi, ebp
    x86_rep_movs(c, kernel::g_base, 4);  // 0006B174 rep movsd
    c.esi = R32(c.esp + 0x24u);  // 0006B176 mov esi, [esp+0x24]
    W32(c.ebp + 0x4u, 0x10u);  // 0006B17A mov dword ptr [ebp+0x04], 0x10
    c.eax = R32(c.esi - 0x8u);  // 0006B181 mov eax, [esi-0x08]
    c.edi = R32(c.esp + 0x20u);  // 0006B184 mov edi, [esp+0x20]
    W32(c.ebp + 0x54u, c.eax);  // 0006B188 mov [ebp+0x54], eax
    c.ecx = R32(c.esi - 0x4u);  // 0006B18B mov ecx, [esi-0x04]
    W32(c.ebp + 0x58u, c.ecx);  // 0006B18E mov [ebp+0x58], ecx
    c.edx = R32(c.esi);  // 0006B191 mov edx, [esi]
    W32(c.ebp + 0x5Cu, c.edx);  // 0006B193 mov [ebp+0x5C], edx
    c.eax = R32(c.esi + 0x4u);  // 0006B196 mov eax, [esi+0x04]
    W32(c.ebp + 0x60u, c.eax);  // 0006B199 mov [ebp+0x60], eax
    c.ecx = R32(c.esi + 0x8u);  // 0006B19C mov ecx, [esi+0x08]
    W32(c.ebp + 0x64u, c.ecx);  // 0006B19F mov [ebp+0x64], ecx
    c.edx = R32(c.esi + 0xCu);  // 0006B1A2 mov edx, [esi+0x0C]
    W32(c.ebp + 0x68u, c.edx);  // 0006B1A5 mov [ebp+0x68], edx
    c.eax = R32(c.esi + 0x10u);  // 0006B1A8 mov eax, [esi+0x10]
    W32(c.ebp + 0x6Cu, c.eax);  // 0006B1AB mov [ebp+0x6C], eax
    c.ecx = R32(c.esi + 0x14u);  // 0006B1AE mov ecx, [esi+0x14]
    W32(c.ebp + 0x70u, c.ecx);  // 0006B1B1 mov [ebp+0x70], ecx
    W32(c.ebp + 0x4Cu, c.ebx);  // 0006B1B4 mov [ebp+0x4C], ebx
    W32(c.ebp + 0x50u, c.edi);  // 0006B1B7 mov [ebp+0x50], edi
    c.edx = R32(c.esp + 0x14u);  // 0006B1BA mov edx, [esp+0x14]
    Push(c, c.edx);  // 0006B1BE push edx
    Push(c, 0x100u);  // 0006B1BF push 0x100
    Push(c, 0x0u);  // 0006B1C4 push 0x00
    CallAt(c, 0x0007AF70, 0x0006B1CB);  // 0006B1C6 call 0x0007AF70
    W32(c.ebp + 0x3Cu, c.eax);  // 0006B1CB mov [ebp+0x3C], eax
    c.ecx = R32(0x9025F0u);  // 0006B1CE mov ecx, [0x009025F0]
    c.eax = R32(c.ecx);  // 0006B1D4 mov eax, [ecx]
    c.esp = c.esp + 0xCu;  // 0006B1D6 add esp, 0x0C
    Push(c, c.ebp);  // 0006B1D9 push ebp
    CallAt(c, R32(c.eax + 0xCu), 0x0006B1DD);  // 0006B1DA call [eax+0x0C]
    c.ecx = R32(c.esp + 0x18u);  // 0006B1DD mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x14u);  // 0006B1E1 mov eax, [esp+0x14]
    c.ecx = c.ecx + 0x74u;  // 0006B1E5 add ecx, 0x74
    c.eax = c.eax + 0x400u;  // 0006B1E8 add eax, 0x400
    W32(c.esp + 0x18u, c.ecx);  // 0006B1ED mov [esp+0x18], ecx
    c.ecx = uint32_t(R16(c.esp + 0x1Cu));  // 0006B1F1 movzx ecx, word ptr [esp+0x1C]
    c.esi = c.esi + 0x20u;  // 0006B1F6 add esi, 0x20
    c.edi = c.edi + 1u;  // 0006B1F9 inc edi
    ua = c.edi; ub = c.ecx;
    W32(c.esp + 0x24u, c.esi);  // 0006B1FC mov [esp+0x24], esi
    c.esi = R32(c.esp + 0x30u);  // 0006B200 mov esi, [esp+0x30]
    W32(c.esp + 0x14u, c.eax);  // 0006B204 mov [esp+0x14], eax
    W32(c.esp + 0x20u, c.edi);  // 0006B208 mov [esp+0x20], edi
    if (ua < ub) goto loc_0006B150;  // 0006B20C jb 0x0006B150
    goto loc_0006B220;  // 0006B212 jmp 0x0006B220
loc_0006B214:
    W32(c.ebx + 0x4Cu, c.edx);  // 0006B214 mov [ebx+0x4C], edx
    W32(c.ebx + 0x50u, c.edx);  // 0006B217 mov [ebx+0x50], edx
    goto loc_0006B220;  // 0006B21A jmp 0x0006B220
loc_0006B21C:
    c.eax = R32(c.esp + 0x14u);  // 0006B21C mov eax, [esp+0x14]
loc_0006B220:
    c.ecx = R32(c.esi + 0x10u);  // 0006B220 mov ecx, [esi+0x10]
    c.ebp = R32(c.ebx + 0x28u);  // 0006B223 mov ebp, [ebx+0x28]
    W32(c.ebx + 0x10u, c.ecx);  // 0006B226 mov [ebx+0x10], ecx
    c.edx = R32(c.esi + 0xCu);  // 0006B229 mov edx, [esi+0x0C]
    W32(c.ebx + 0x14u, c.edx);  // 0006B22C mov [ebx+0x14], edx
    c.ecx = R32(c.esi + 0x1Cu);  // 0006B22F mov ecx, [esi+0x1C]
    c.edx = uint32_t(R16(c.esp + 0x1Cu));  // 0006B232 movzx edx, word ptr [esp+0x1C]
    W32(c.ebx + 0x18u, c.ecx);  // 0006B237 mov [ebx+0x18], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 0006B23A mov ecx, [ebx+0x04]
    W32(c.ebx + 0x4Cu, c.edx);  // 0006B23D mov [ebx+0x4C], edx
    c.edx = R32(c.ebx + 0x28u);  // 0006B240 mov edx, [ebx+0x28]
    c.ecx = c.ecx | 0x100u;  // 0006B243 or ecx, 0x100
    W32(c.ebx + 0x8u, 0xFFFFFFFFu);  // 0006B249 mov dword ptr [ebx+0x08], 0xFFFFFFFF
    W32(c.ebx + 0x4u, c.ecx);  // 0006B250 mov [ebx+0x04], ecx
    c.edi = R32(c.esi + 0x20u);  // 0006B253 mov edi, [esi+0x20]
    c.edi = c.edi << 4u;  // 0006B256 shl edi, 0x04
    c.edi = c.edi ^ c.edx;  // 0006B259 xor edi, edx
    c.edx = 0x10u;  // 0006B25B mov edx, 0x10
    c.edi = c.edi & c.edx;  // 0006B260 and edi, edx
    c.ebp = c.ebp ^ c.edi;  // 0006B262 xor ebp, edi
    W32(c.ebx + 0x28u, c.ebp);  // 0006B264 mov [ebx+0x28], ebp
    c.edi = c.ebp;  // 0006B267 mov edi, ebp
    c.ebp = R32(c.esi + 0x20u);  // 0006B269 mov ebp, [esi+0x20]
    c.ebp = c.ebp << 4u;  // 0006B26C shl ebp, 0x04
    c.ebp = c.ebp ^ c.edi;  // 0006B26F xor ebp, edi
    c.ebp = c.ebp & 0x20u;  // 0006B271 and ebp, 0x20
    c.ebp = c.ebp ^ c.edi;  // 0006B274 xor ebp, edi
    c.edi = R32(c.ebx + 0x18u);  // 0006B276 mov edi, [ebx+0x18]
    ua = c.edi;
    W32(c.ebx + 0x28u, c.ebp);  // 0006B27B mov [ebx+0x28], ebp
    if (ua == 0) {  // 0006B27E jnz 0x0006B287
        W32(c.ebx + 0x18u, 0x1u);  // 0006B280 mov dword ptr [ebx+0x18], 0x01
    }
    if ((R32(c.esi + 0x8u) & 0x800000u) == 0) goto loc_0006B2B8;  // 0006B28E jz 0x0006B2B8
    c.ebp = R32(c.esi + 0x18u);  // 0006B290 mov ebp, [esi+0x18]
    if (c.ebp != 0) goto loc_0006B324;  // 0006B295 jnz 0x0006B324
loc_0006B29B:
    c.edi = R32(c.esi + 0x54u);  // 0006B29B mov edi, [esi+0x54]
    if (c.edi != 0x31545844u) goto loc_0006B2BC;  // 0006B2A4 jnz 0x0006B2BC
    c.ecx = c.ecx | 0x1u;  // 0006B2A6 or ecx, 0x01
    W32(c.ebx + 0x8u, 0xCu);  // 0006B2A9 mov dword ptr [ebx+0x08], 0x0C
    W32(c.ebx + 0x4u, c.ecx);  // 0006B2B0 mov [ebx+0x04], ecx
    goto loc_0006B45D;  // 0006B2B3 jmp 0x0006B45D
loc_0006B2B8:
    c.ebp = 0u;  // 0006B2B8 xor ebp, ebp
    goto loc_0006B29B;  // 0006B2BA jmp 0x0006B29B
loc_0006B2BC:
    if (c.edi == 0x32545844u) {  // 0006B2C2 jnz 0x0006B2D6
        c.ecx = c.ecx | 0x1u;  // 0006B2C4 or ecx, 0x01
        W32(c.ebx + 0x8u, 0xEu);  // 0006B2C7 mov dword ptr [ebx+0x08], 0x0E
        W32(c.ebx + 0x4u, c.ecx);  // 0006B2CE mov [ebx+0x04], ecx
        goto loc_0006B45D;  // 0006B2D1 jmp 0x0006B45D
    }
    if (c.edi == 0x33545844u) {  // 0006B2DC jnz 0x0006B2F0
        c.ecx = c.ecx | 0x1u;  // 0006B2DE or ecx, 0x01
        W32(c.ebx + 0x8u, 0xEu);  // 0006B2E1 mov dword ptr [ebx+0x08], 0x0E
        W32(c.ebx + 0x4u, c.ecx);  // 0006B2E8 mov [ebx+0x04], ecx
        goto loc_0006B45D;  // 0006B2EB jmp 0x0006B45D
    }
    if (c.edi == 0x34545844u) {  // 0006B2F6 jnz 0x0006B30A
        c.ecx = c.ecx | 0x1u;  // 0006B2F8 or ecx, 0x01
        W32(c.ebx + 0x8u, 0xFu);  // 0006B2FB mov dword ptr [ebx+0x08], 0x0F
        W32(c.ebx + 0x4u, c.ecx);  // 0006B302 mov [ebx+0x04], ecx
        goto loc_0006B45D;  // 0006B305 jmp 0x0006B45D
    }
    if (c.edi != 0x35545844u) goto loc_0006B324;  // 0006B310 jnz 0x0006B324
    c.ecx = c.ecx | 0x1u;  // 0006B312 or ecx, 0x01
    W32(c.ebx + 0x8u, 0xFu);  // 0006B315 mov dword ptr [ebx+0x08], 0x0F
    W32(c.ebx + 0x4u, c.ecx);  // 0006B31C mov [ebx+0x04], ecx
    goto loc_0006B45D;  // 0006B31F jmp 0x0006B45D
loc_0006B324:
    c.edi = R32(c.esi + 0x50u);  // 0006B324 mov edi, [esi+0x50]
    if (c.edi != 0x41u) goto loc_0006B34D;  // 0006B32A jnz 0x0006B34D
    if (R32(c.esi + 0x58u) != 0x20u) goto loc_0006B34D;  // 0006B330 jnz 0x0006B34D
    if (R32(c.esi + 0x68u) != 0xFF000000u) goto loc_0006B34D;  // 0006B339 jnz 0x0006B34D
    c.ecx = c.ecx | 0x1u;  // 0006B33B or ecx, 0x01
    W32(c.ebx + 0x8u, 0x6u);  // 0006B33E mov dword ptr [ebx+0x08], 0x06
    W32(c.ebx + 0x4u, c.ecx);  // 0006B345 mov [ebx+0x04], ecx
    goto loc_0006B455;  // 0006B348 jmp 0x0006B455
loc_0006B34D:
    if (c.edi != 0x40u) goto loc_0006B372;  // 0006B350 jnz 0x0006B372
    if (R32(c.esi + 0x58u) != c.edx) goto loc_0006B372;  // 0006B355 jnz 0x0006B372
    if (R32(c.esi + 0x60u) != 0x7E0u) goto loc_0006B372;  // 0006B35E jnz 0x0006B372
    c.ecx = c.ecx | 0x5u;  // 0006B360 or ecx, 0x05
    W32(c.ebx + 0x8u, 0x5u);  // 0006B363 mov dword ptr [ebx+0x08], 0x05
    W32(c.ebx + 0x4u, c.ecx);  // 0006B36A mov [ebx+0x04], ecx
    goto loc_0006B455;  // 0006B36D jmp 0x0006B455
loc_0006B372:
    if (c.edi != 0x41u) goto loc_0006B3BC;  // 0006B375 jnz 0x0006B3BC
    if (R32(c.esi + 0x58u) != c.edx) goto loc_0006B397;  // 0006B37A jnz 0x0006B397
    if (R32(c.esi + 0x68u) != 0x8000u) goto loc_0006B397;  // 0006B383 jnz 0x0006B397
    c.ecx = c.ecx | 0x3u;  // 0006B385 or ecx, 0x03
    W32(c.ebx + 0x8u, 0x2u);  // 0006B388 mov dword ptr [ebx+0x08], 0x02
    W32(c.ebx + 0x4u, c.ecx);  // 0006B38F mov [ebx+0x04], ecx
    goto loc_0006B455;  // 0006B392 jmp 0x0006B455
loc_0006B397:
    if (c.edi != 0x41u) goto loc_0006B3BC;  // 0006B39A jnz 0x0006B3BC
    if (R32(c.esi + 0x58u) != c.edx) goto loc_0006B3BC;  // 0006B39F jnz 0x0006B3BC
    if (R32(c.esi + 0x68u) != 0xF000u) goto loc_0006B3BC;  // 0006B3A8 jnz 0x0006B3BC
    c.ecx = c.ecx | 0x2u;  // 0006B3AA or ecx, 0x02
    W32(c.ebx + 0x8u, 0x4u);  // 0006B3AD mov dword ptr [ebx+0x08], 0x04
    W32(c.ebx + 0x4u, c.ecx);  // 0006B3B4 mov [ebx+0x04], ecx
    goto loc_0006B455;  // 0006B3B7 jmp 0x0006B455
loc_0006B3BC:
    if (R32(c.esi + 0x58u) != 0x8u) goto loc_0006B4E5;  // 0006B3C0 jnz 0x0006B4E5
    if (c.edi == 0x20000u) {  // 0006B3CC jnz 0x0006B3DD
        c.ecx = c.ecx | 0x9u;  // 0006B3CE or ecx, 0x09
        W32(c.ebx + 0x8u, 0x0u);  // 0006B3D1 mov dword ptr [ebx+0x08], 0x00
        W32(c.ebx + 0x4u, c.ecx);  // 0006B3D8 mov [ebx+0x04], ecx
        goto loc_0006B455;  // 0006B3DB jmp 0x0006B455
    }
    if (c.edi == 0x2u) {  // 0006B3E0 jnz 0x0006B3F1
        c.ecx = c.ecx | 0xAu;  // 0006B3E2 or ecx, 0x0A
        W32(c.ebx + 0x8u, 0x19u);  // 0006B3E5 mov dword ptr [ebx+0x08], 0x19
        W32(c.ebx + 0x4u, c.ecx);  // 0006B3EC mov [ebx+0x04], ecx
        goto loc_0006B455;  // 0006B3EF jmp 0x0006B455
    }
    if (c.edi == 0x20001u) {  // 0006B3F7 jnz 0x0006B408
        c.ecx = c.ecx | 0xBu;  // 0006B3F9 or ecx, 0x0B
        W32(c.ebx + 0x8u, 0x1u);  // 0006B3FC mov dword ptr [ebx+0x08], 0x01
        W32(c.ebx + 0x4u, c.ecx);  // 0006B403 mov [ebx+0x04], ecx
        goto loc_0006B455;  // 0006B406 jmp 0x0006B455
    }
    c.ecx = c.ecx | 0x7u;  // 0006B408 or ecx, 0x07
    W32(c.ebx + 0x4u, c.ecx);  // 0006B40B mov [ebx+0x04], ecx
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0006B40E mov cl, byte ptr [esp+0x13]
    ua = (c.ecx & 0xFF);
    W32(c.ebx + 0x8u, 0xBu);  // 0006B414 mov dword ptr [ebx+0x08], 0x0B
    if (ua != 0) goto loc_0006B455;  // 0006B41B jnz 0x0006B455
    if (uint32_t(R8(c.esi + 0x7Fu)) != 0x4Du) {  // 0006B421 jz 0x0006B435
        Push(c, 0x100u);  // 0006B423 push 0x100
        Push(c, c.eax);  // 0006B428 push eax
        CallAt(c, 0x0007B220, 0x0006B42E);  // 0006B429 call 0x0007B220
        c.eax = R32(c.esp + 0x1Cu);  // 0006B42E mov eax, [esp+0x1C]
        c.esp = c.esp + 0x8u;  // 0006B432 add esp, 0x08
    }
    Push(c, c.eax);  // 0006B435 push eax
    Push(c, 0x100u);  // 0006B436 push 0x100
    Push(c, 0x0u);  // 0006B43B push 0x00
    CallAt(c, 0x0007AF70, 0x0006B442);  // 0006B43D call 0x0007AF70
    W32(c.ebx + 0x3Cu, c.eax);  // 0006B442 mov [ebx+0x3C], eax
    c.eax = R32(c.esp + 0x20u);  // 0006B445 mov eax, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0006B449 add esp, 0x0C
    c.eax = c.eax + 0x400u;  // 0006B44C add eax, 0x400
    W32(c.esp + 0x14u, c.eax);  // 0006B451 mov [esp+0x14], eax
loc_0006B455:
    if (c.ebp != 0) goto loc_0006B4E5;  // 0006B457 jnz 0x0006B4E5
loc_0006B45D:
    ua = R32(c.ebx + 0x4u); ub = 0x10000000u;
    c.ecx = c.ebx;  // 0006B464 mov ecx, ebx
    if ((ua & ub) == 0) goto loc_0006B4B2;  // 0006B466 jz 0x0006B4B2
    CallAt(c, 0x0006A410, 0x0006B46D);  // 0006B468 call 0x0006A410
    c.eax = R32(c.esp + 0x14u);  // 0006B46D mov eax, [esp+0x14]
    Push(c, c.eax);  // 0006B471 push eax
    c.ecx = c.ebx;  // 0006B472 mov ecx, ebx
    CallAt(c, 0x0006A560, 0x0006B479);  // 0006B474 call 0x0006A560
    if (uint32_t(R8(c.esi + 0x7Fu)) == 0x4Du) goto loc_0006B4D7;  // 0006B47D jz 0x0006B4D7
    c.edi = 0x6u;  // 0006B47F mov edi, 0x06
loc_0006B484:
    c.ecx = c.esp + 0x14u;  // 0006B484 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0006B488 push ecx
    Push(c, c.ebx);  // 0006B489 push ebx
    CallAt(c, 0x0007B2A0, 0x0006B48F);  // 0006B48A call 0x0007B2A0
    c.eax = R32(c.esp + 0x1Cu);  // 0006B48F mov eax, [esp+0x1C]
    c.edx = c.eax;  // 0006B493 mov edx, eax
    c.edx = c.edx & 0x7Fu;  // 0006B495 and edx, 0x7F
    c.eax = c.eax + c.edx;  // 0006B498 add eax, edx
    c.esp = c.esp + 0x8u;  // 0006B49A add esp, 0x08
    c.edi = c.edi - 1u;  // 0006B49D dec edi
    ua = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0006B49E mov [esp+0x14], eax
    if (ua != 0) goto loc_0006B484;  // 0006B4A2 jnz 0x0006B484
    c.ebp = Pop(c);  // 0006B4A4 pop ebp
    c.edi = Pop(c);  // 0006B4A5 pop edi
    c.ebx = Pop(c);  // 0006B4A6 pop ebx
    W8(c.esi + 0x7Fu, uint8_t(0x4Du));  // 0006B4A7 mov byte ptr [esi+0x7F], 0x4D
    SetLow8(c.eax, 0x1u);  // 0006B4AB mov al, 0x01
    c.esi = Pop(c);  // 0006B4AD pop esi
    c.esp = c.esp + 0x18u;  // 0006B4AE add esp, 0x18
    return Ret(c);  // 0006B4B1 ret
loc_0006B4B2:
    CallAt(c, 0x0006A410, 0x0006B4B7);  // 0006B4B2 call 0x0006A410
    c.eax = R32(c.esp + 0x14u);  // 0006B4B7 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0006B4BB push eax
    c.ecx = c.ebx;  // 0006B4BC mov ecx, ebx
    CallAt(c, 0x0006A560, 0x0006B4C3);  // 0006B4BE call 0x0006A560
    if (uint32_t(R8(c.esi + 0x7Fu)) == 0x4Du) goto loc_0006B4D7;  // 0006B4C7 jz 0x0006B4D7
    c.ecx = c.esp + 0x14u;  // 0006B4C9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0006B4CD push ecx
    Push(c, c.ebx);  // 0006B4CE push ebx
    CallAt(c, 0x0007B2A0, 0x0006B4D4);  // 0006B4CF call 0x0007B2A0
    c.esp = c.esp + 0x8u;  // 0006B4D4 add esp, 0x08
loc_0006B4D7:
    c.ebp = Pop(c);  // 0006B4D7 pop ebp
    c.edi = Pop(c);  // 0006B4D8 pop edi
    c.ebx = Pop(c);  // 0006B4D9 pop ebx
    W8(c.esi + 0x7Fu, uint8_t(0x4Du));  // 0006B4DA mov byte ptr [esi+0x7F], 0x4D
    SetLow8(c.eax, 0x1u);  // 0006B4DE mov al, 0x01
    c.esi = Pop(c);  // 0006B4E0 pop esi
    c.esp = c.esp + 0x18u;  // 0006B4E1 add esp, 0x18
    return Ret(c);  // 0006B4E4 ret
loc_0006B4E5:
    c.ebp = Pop(c);  // 0006B4E5 pop ebp
    c.edi = Pop(c);  // 0006B4E6 pop edi
    c.ebx = Pop(c);  // 0006B4E7 pop ebx
    SetLow8(c.eax, 0u);  // 0006B4E8 xor al, al
    c.esi = Pop(c);  // 0006B4EA pop esi
    c.esp = c.esp + 0x18u;  // 0006B4EB add esp, 0x18
    return Ret(c);  // 0006B4EE ret
}

// nglAllocFrameMemory (00077B50): the renderer's per frame memory made or grown: the two halves of the scene memory and the push buffer area in one block (Mem_AlignedAlloc), the two dynamic index buffers in another, and the dynamic vertex buffers; the device idled and the textures unbound before an old block is freed
void nglAllocFrameMemory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9025A4u);  // 00077B50 mov eax, [0x009025A4]
    Push(c, c.ebx);  // 00077B55 push ebx
    Push(c, c.ebp);  // 00077B56 push ebp
    c.ebp = 0u;  // 00077B57 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 00077B5B push esi
    Push(c, c.edi);  // 00077B5C push edi
    if (ua != ub) goto loc_00077CD1;  // 00077B5D jnz 0x00077CD1
    if (R32(0x902874u) != c.ebp) {  // 00077B69 jz 0x00077B8F
        Push(c, c.ebp);  // 00077B6B push ebp
        Push(c, c.ebp);  // 00077B6C push ebp
        Push(c, c.ebp);  // 00077B6D push ebp
        W32(0x903C88u, c.ebp);  // 00077B6E mov [0x00903C88], ebp
        W32(0x903C8Cu, c.ebp);  // 00077B74 mov [0x00903C8C], ebp
        W32(0x903C90u, c.ebp);  // 00077B7A mov [0x00903C90], ebp
        CallAt(c, 0x003E75E0, 0x00077B85);  // 00077B80 call 0x003E75E0
        CallAt(c, 0x0006A6C0, 0x00077B8A);  // 00077B85 call 0x0006A6C0
        CallAt(c, 0x003E6200, 0x00077B8F);  // 00077B8A call 0x003E6200
    }
    c.ecx = R32(0x903C44u);  // 00077B8F mov ecx, [0x00903C44]
    c.eax = R32(0x903C14u);  // 00077B95 mov eax, [0x00903C14]
    c.eax = c.eax + c.ecx;  // 00077B9A add eax, ecx
    c.ecx = R32(0x903C38u);  // 00077B9C mov ecx, [0x00903C38]
    ua = c.ecx; ub = c.ebp;
    c.eax = c.eax + c.eax * 1 + 0x40000u;  // 00077BA4 lea eax, [eax+eax*1+0x40000]
    W32(0x9025ACu, 0x40000u);  // 00077BAB mov dword ptr [0x009025AC], 0x40000
    W32(0x903C40u, c.eax);  // 00077BB5 mov [0x00903C40], eax
    if (ua != ub) {  // 00077BBA jz 0x00077BD8
        if (c.eax == R32(0x903C3Cu)) goto loc_00077C43;  // 00077BC2 jz 0x00077C43
        Push(c, c.ecx);  // 00077BC4 push ecx
        CallAt(c, 0x000939B0, 0x00077BCA);  // 00077BC5 call 0x000939B0
        c.eax = R32(0x903C40u);  // 00077BCA mov eax, [0x00903C40]
        c.esp = c.esp + 0x4u;  // 00077BCF add esp, 0x04
        W32(0x903C38u, c.ebp);  // 00077BD2 mov [0x00903C38], ebp
    }
    if (c.eax == c.ebp) goto loc_00077C43;  // 00077BDA jz 0x00077C43
    Push(c, c.ebp);  // 00077BDC push ebp
    Push(c, 0x4u);  // 00077BDD push 0x04
    Push(c, c.eax);  // 00077BDF push eax
    W32(0x903C3Cu, c.eax);  // 00077BE0 mov [0x00903C3C], eax
    CallAt(c, 0x00093950, 0x00077BEA);  // 00077BE5 call 0x00093950
    c.esi = R32(0x9025ACu);  // 00077BEA mov esi, [0x009025AC]
    c.ecx = R32(0x903C44u);  // 00077BF0 mov ecx, [0x00903C44]
    c.edi = R32(0x903C14u);  // 00077BF6 mov edi, [0x00903C14]
    W32(0x903C38u, c.eax);  // 00077BFC mov [0x00903C38], eax
    W32(0x9025A4u, c.eax);  // 00077C01 mov [0x009025A4], eax
    c.eax = c.eax + c.esi;  // 00077C06 add eax, esi
    c.esp = c.esp + 0xCu;  // 00077C08 add esp, 0x0C
    W32(0x903C48u, c.eax);  // 00077C0B mov [0x00903C48], eax
    c.eax = c.eax + c.ecx;  // 00077C10 add eax, ecx
    c.esi = c.ecx + c.eax * 1;  // 00077C12 lea esi, [ecx+eax*1]
    Push(c, c.edi);  // 00077C15 push edi
    Push(c, c.esi);  // 00077C16 push esi
    c.ecx = 0x902950u;  // 00077C17 mov ecx, 0x902950
    W32(0x903C4Cu, c.eax);  // 00077C1C mov [0x00903C4C], eax
    CallAt(c, 0x0007A3C0, 0x00077C26);  // 00077C21 call 0x0007A3C0
    Push(c, c.edi);  // 00077C26 push edi
    c.edi = c.edi + c.esi;  // 00077C27 add edi, esi
    Push(c, c.edi);  // 00077C29 push edi
    c.ecx = 0x902954u;  // 00077C2A mov ecx, 0x902954
    CallAt(c, 0x0007A3C0, 0x00077C34);  // 00077C2F call 0x0007A3C0
    c.eax = R32(0x903C48u);  // 00077C34 mov eax, [0x00903C48]
    W32(0x903C54u, c.eax);  // 00077C39 mov [0x00903C54], eax
    W32(0x903C50u, c.eax);  // 00077C3E mov [0x00903C50], eax
loc_00077C43:
    c.edx = R32(0x903C2Cu);  // 00077C43 mov edx, [0x00903C2C]
    c.eax = R32(0x903C1Cu);  // 00077C49 mov eax, [0x00903C1C]
    c.ecx = R32(0x903C20u);  // 00077C4E mov ecx, [0x00903C20]
    ua = c.ecx; ub = c.ebp;
    c.eax = c.edx + c.eax * 2;  // 00077C56 lea eax, [edx+eax*2]
    W32(0x903C28u, c.eax);  // 00077C59 mov [0x00903C28], eax
    if (ua != ub) {  // 00077C5E jz 0x00077C7C
        if (c.eax == R32(0x903C24u)) goto loc_00077CD1;  // 00077C66 jz 0x00077CD1
        Push(c, c.ecx);  // 00077C68 push ecx
        CallAt(c, 0x000939B0, 0x00077C6E);  // 00077C69 call 0x000939B0
        c.eax = R32(0x903C28u);  // 00077C6E mov eax, [0x00903C28]
        c.esp = c.esp + 0x4u;  // 00077C73 add esp, 0x04
        W32(0x903C20u, c.ebp);  // 00077C76 mov [0x00903C20], ebp
    }
    if (c.eax == c.ebp) goto loc_00077CD1;  // 00077C7E jz 0x00077CD1
    Push(c, 0x30000u);  // 00077C80 push 0x30000
    Push(c, 0x80u);  // 00077C85 push 0x80
    Push(c, c.eax);  // 00077C8A push eax
    W32(0x903C24u, c.eax);  // 00077C8B mov [0x00903C24], eax
    CallAt(c, 0x00093950, 0x00077C95);  // 00077C90 call 0x00093950
    c.ecx = R32(0x903C1Cu);  // 00077C95 mov ecx, [0x00903C1C]
    c.esp = c.esp + 0xCu;  // 00077C9B add esp, 0x0C
    Push(c, c.ebp);  // 00077C9E push ebp
    Push(c, c.ecx);  // 00077C9F push ecx
    c.edi = c.eax + c.ecx * 2;  // 00077CA0 lea edi, [eax+ecx*2]
    c.esi = c.ecx;  // 00077CA3 mov esi, ecx
    Push(c, c.eax);  // 00077CA5 push eax
    c.ecx = 0x902938u;  // 00077CA6 mov ecx, 0x902938
    W32(0x903C20u, c.eax);  // 00077CAB mov [0x00903C20], eax
    W32(0x903C18u, c.eax);  // 00077CB0 mov [0x00903C18], eax
    c.ebx = c.eax;  // 00077CB5 mov ebx, eax
    CallAt(c, 0x000668D0, 0x00077CBC);  // 00077CB7 call 0x000668D0
    Push(c, c.ebp);  // 00077CBC push ebp
    Push(c, c.esi);  // 00077CBD push esi
    c.ebx = c.ebx + c.esi;  // 00077CBE add ebx, esi
    Push(c, c.ebx);  // 00077CC0 push ebx
    c.ecx = 0x902944u;  // 00077CC1 mov ecx, 0x902944
    CallAt(c, 0x000668D0, 0x00077CCB);  // 00077CC6 call 0x000668D0
    W32(0x903C30u, c.edi);  // 00077CCB mov [0x00903C30], edi
loc_00077CD1:
    if (R32(0x903C44u) != c.ebp) goto loc_00077E4A;  // 00077CD7 jnz 0x00077E4A
    if (R32(0x902874u) != c.ebp) {  // 00077CE3 jz 0x00077D09
        Push(c, c.ebp);  // 00077CE5 push ebp
        Push(c, c.ebp);  // 00077CE6 push ebp
        Push(c, c.ebp);  // 00077CE7 push ebp
        W32(0x903C88u, c.ebp);  // 00077CE8 mov [0x00903C88], ebp
        W32(0x903C8Cu, c.ebp);  // 00077CEE mov [0x00903C8C], ebp
        W32(0x903C90u, c.ebp);  // 00077CF4 mov [0x00903C90], ebp
        CallAt(c, 0x003E75E0, 0x00077CFF);  // 00077CFA call 0x003E75E0
        CallAt(c, 0x0006A6C0, 0x00077D04);  // 00077CFF call 0x0006A6C0
        CallAt(c, 0x003E6200, 0x00077D09);  // 00077D04 call 0x003E6200
    }
    c.ecx = R32(0x9025ACu);  // 00077D09 mov ecx, [0x009025AC]
    c.edx = R32(0x903C14u);  // 00077D0F mov edx, [0x00903C14]
    c.eax = c.ecx + c.edx * 2 + 0x4000u;  // 00077D15 lea eax, [ecx+edx*2+0x4000]
    c.ecx = R32(0x903C38u);  // 00077D1C mov ecx, [0x00903C38]
    ua = c.ecx; ub = c.ebp;
    W32(0x903C44u, 0x2000u);  // 00077D24 mov dword ptr [0x00903C44], 0x2000
    W32(0x903C40u, c.eax);  // 00077D2E mov [0x00903C40], eax
    if (ua != ub) {  // 00077D33 jz 0x00077D51
        if (c.eax == R32(0x903C3Cu)) goto loc_00077DBC;  // 00077D3B jz 0x00077DBC
        Push(c, c.ecx);  // 00077D3D push ecx
        CallAt(c, 0x000939B0, 0x00077D43);  // 00077D3E call 0x000939B0
        c.eax = R32(0x903C40u);  // 00077D43 mov eax, [0x00903C40]
        c.esp = c.esp + 0x4u;  // 00077D48 add esp, 0x04
        W32(0x903C38u, c.ebp);  // 00077D4B mov [0x00903C38], ebp
    }
    if (c.eax == c.ebp) goto loc_00077DBC;  // 00077D53 jz 0x00077DBC
    Push(c, c.ebp);  // 00077D55 push ebp
    Push(c, 0x4u);  // 00077D56 push 0x04
    Push(c, c.eax);  // 00077D58 push eax
    W32(0x903C3Cu, c.eax);  // 00077D59 mov [0x00903C3C], eax
    CallAt(c, 0x00093950, 0x00077D63);  // 00077D5E call 0x00093950
    c.esi = R32(0x9025ACu);  // 00077D63 mov esi, [0x009025AC]
    c.ecx = R32(0x903C44u);  // 00077D69 mov ecx, [0x00903C44]
    c.edi = R32(0x903C14u);  // 00077D6F mov edi, [0x00903C14]
    W32(0x903C38u, c.eax);  // 00077D75 mov [0x00903C38], eax
    W32(0x9025A4u, c.eax);  // 00077D7A mov [0x009025A4], eax
    c.eax = c.eax + c.esi;  // 00077D7F add eax, esi
    c.esp = c.esp + 0xCu;  // 00077D81 add esp, 0x0C
    W32(0x903C48u, c.eax);  // 00077D84 mov [0x00903C48], eax
    c.eax = c.eax + c.ecx;  // 00077D89 add eax, ecx
    c.esi = c.ecx + c.eax * 1;  // 00077D8B lea esi, [ecx+eax*1]
    Push(c, c.edi);  // 00077D8E push edi
    Push(c, c.esi);  // 00077D8F push esi
    c.ecx = 0x902950u;  // 00077D90 mov ecx, 0x902950
    W32(0x903C4Cu, c.eax);  // 00077D95 mov [0x00903C4C], eax
    CallAt(c, 0x0007A3C0, 0x00077D9F);  // 00077D9A call 0x0007A3C0
    Push(c, c.edi);  // 00077D9F push edi
    c.edi = c.edi + c.esi;  // 00077DA0 add edi, esi
    Push(c, c.edi);  // 00077DA2 push edi
    c.ecx = 0x902954u;  // 00077DA3 mov ecx, 0x902954
    CallAt(c, 0x0007A3C0, 0x00077DAD);  // 00077DA8 call 0x0007A3C0
    c.eax = R32(0x903C48u);  // 00077DAD mov eax, [0x00903C48]
    W32(0x903C54u, c.eax);  // 00077DB2 mov [0x00903C54], eax
    W32(0x903C50u, c.eax);  // 00077DB7 mov [0x00903C50], eax
loc_00077DBC:
    c.ecx = R32(0x903C1Cu);  // 00077DBC mov ecx, [0x00903C1C]
    c.eax = R32(0x903C2Cu);  // 00077DC2 mov eax, [0x00903C2C]
    c.eax = c.eax + c.ecx * 2;  // 00077DC7 lea eax, [eax+ecx*2]
    c.ecx = R32(0x903C20u);  // 00077DCA mov ecx, [0x00903C20]
    ua = c.ecx; ub = c.ebp;
    W32(0x903C28u, c.eax);  // 00077DD2 mov [0x00903C28], eax
    if (ua != ub) {  // 00077DD7 jz 0x00077DF5
        if (c.eax == R32(0x903C24u)) goto loc_00077E4A;  // 00077DDF jz 0x00077E4A
        Push(c, c.ecx);  // 00077DE1 push ecx
        CallAt(c, 0x000939B0, 0x00077DE7);  // 00077DE2 call 0x000939B0
        c.eax = R32(0x903C28u);  // 00077DE7 mov eax, [0x00903C28]
        c.esp = c.esp + 0x4u;  // 00077DEC add esp, 0x04
        W32(0x903C20u, c.ebp);  // 00077DEF mov [0x00903C20], ebp
    }
    if (c.eax == c.ebp) goto loc_00077E4A;  // 00077DF7 jz 0x00077E4A
    Push(c, 0x30000u);  // 00077DF9 push 0x30000
    Push(c, 0x80u);  // 00077DFE push 0x80
    Push(c, c.eax);  // 00077E03 push eax
    W32(0x903C24u, c.eax);  // 00077E04 mov [0x00903C24], eax
    CallAt(c, 0x00093950, 0x00077E0E);  // 00077E09 call 0x00093950
    c.ecx = R32(0x903C1Cu);  // 00077E0E mov ecx, [0x00903C1C]
    c.esp = c.esp + 0xCu;  // 00077E14 add esp, 0x0C
    Push(c, c.ebp);  // 00077E17 push ebp
    Push(c, c.ecx);  // 00077E18 push ecx
    c.edi = c.eax + c.ecx * 2;  // 00077E19 lea edi, [eax+ecx*2]
    c.esi = c.ecx;  // 00077E1C mov esi, ecx
    Push(c, c.eax);  // 00077E1E push eax
    c.ecx = 0x902938u;  // 00077E1F mov ecx, 0x902938
    W32(0x903C20u, c.eax);  // 00077E24 mov [0x00903C20], eax
    W32(0x903C18u, c.eax);  // 00077E29 mov [0x00903C18], eax
    c.ebx = c.eax;  // 00077E2E mov ebx, eax
    CallAt(c, 0x000668D0, 0x00077E35);  // 00077E30 call 0x000668D0
    Push(c, c.ebp);  // 00077E35 push ebp
    Push(c, c.esi);  // 00077E36 push esi
    c.ebx = c.ebx + c.esi;  // 00077E37 add ebx, esi
    Push(c, c.ebx);  // 00077E39 push ebx
    c.ecx = 0x902944u;  // 00077E3A mov ecx, 0x902944
    CallAt(c, 0x000668D0, 0x00077E44);  // 00077E3F call 0x000668D0
    W32(0x903C30u, c.edi);  // 00077E44 mov [0x00903C30], edi
loc_00077E4A:
    if (R32(0x903C18u) != c.ebp) goto loc_00077FE4;  // 00077E50 jnz 0x00077FE4
    if (R32(0x902874u) != c.ebp) {  // 00077E5C jz 0x00077E82
        Push(c, c.ebp);  // 00077E5E push ebp
        Push(c, c.ebp);  // 00077E5F push ebp
        Push(c, c.ebp);  // 00077E60 push ebp
        W32(0x903C88u, c.ebp);  // 00077E61 mov [0x00903C88], ebp
        W32(0x903C8Cu, c.ebp);  // 00077E67 mov [0x00903C8C], ebp
        W32(0x903C90u, c.ebp);  // 00077E6D mov [0x00903C90], ebp
        CallAt(c, 0x003E75E0, 0x00077E78);  // 00077E73 call 0x003E75E0
        CallAt(c, 0x0006A6C0, 0x00077E7D);  // 00077E78 call 0x0006A6C0
        CallAt(c, 0x003E6200, 0x00077E82);  // 00077E7D call 0x003E6200
    }
    if (R32(0x903C1Cu) != c.ebp) {  // 00077E88 jz 0x00077EA0
        Push(c, c.ebp);  // 00077E8A push ebp
        c.ecx = 0x902938u;  // 00077E8B mov ecx, 0x902938
        CallAt(c, 0x000669A0, 0x00077E95);  // 00077E90 call 0x000669A0
        Push(c, c.ebp);  // 00077E95 push ebp
        c.ecx = 0x902944u;  // 00077E96 mov ecx, 0x902944
        CallAt(c, 0x000669A0, 0x00077EA0);  // 00077E9B call 0x000669A0
    }
    c.eax = R32(0x903C44u);  // 00077EA0 mov eax, [0x00903C44]
    c.edx = R32(0x903C14u);  // 00077EA5 mov edx, [0x00903C14]
    c.ecx = R32(0x9025ACu);  // 00077EAB mov ecx, [0x009025AC]
    c.edx = c.edx + c.eax;  // 00077EB1 add edx, eax
    c.eax = c.ecx + c.edx * 2;  // 00077EB3 lea eax, [ecx+edx*2]
    c.ecx = R32(0x903C38u);  // 00077EB6 mov ecx, [0x00903C38]
    ua = c.ecx; ub = c.ebp;
    W32(0x903C1Cu, 0x20000u);  // 00077EBE mov dword ptr [0x00903C1C], 0x20000
    W32(0x903C40u, c.eax);  // 00077EC8 mov [0x00903C40], eax
    if (ua != ub) {  // 00077ECD jz 0x00077EEB
        if (c.eax == R32(0x903C3Cu)) goto loc_00077F56;  // 00077ED5 jz 0x00077F56
        Push(c, c.ecx);  // 00077ED7 push ecx
        CallAt(c, 0x000939B0, 0x00077EDD);  // 00077ED8 call 0x000939B0
        c.eax = R32(0x903C40u);  // 00077EDD mov eax, [0x00903C40]
        c.esp = c.esp + 0x4u;  // 00077EE2 add esp, 0x04
        W32(0x903C38u, c.ebp);  // 00077EE5 mov [0x00903C38], ebp
    }
    if (c.eax == c.ebp) goto loc_00077F56;  // 00077EED jz 0x00077F56
    Push(c, c.ebp);  // 00077EEF push ebp
    Push(c, 0x4u);  // 00077EF0 push 0x04
    Push(c, c.eax);  // 00077EF2 push eax
    W32(0x903C3Cu, c.eax);  // 00077EF3 mov [0x00903C3C], eax
    CallAt(c, 0x00093950, 0x00077EFD);  // 00077EF8 call 0x00093950
    c.esi = R32(0x9025ACu);  // 00077EFD mov esi, [0x009025AC]
    c.ecx = R32(0x903C44u);  // 00077F03 mov ecx, [0x00903C44]
    c.edi = R32(0x903C14u);  // 00077F09 mov edi, [0x00903C14]
    W32(0x903C38u, c.eax);  // 00077F0F mov [0x00903C38], eax
    W32(0x9025A4u, c.eax);  // 00077F14 mov [0x009025A4], eax
    c.eax = c.eax + c.esi;  // 00077F19 add eax, esi
    c.esp = c.esp + 0xCu;  // 00077F1B add esp, 0x0C
    W32(0x903C48u, c.eax);  // 00077F1E mov [0x00903C48], eax
    c.eax = c.eax + c.ecx;  // 00077F23 add eax, ecx
    c.esi = c.ecx + c.eax * 1;  // 00077F25 lea esi, [ecx+eax*1]
    Push(c, c.edi);  // 00077F28 push edi
    Push(c, c.esi);  // 00077F29 push esi
    c.ecx = 0x902950u;  // 00077F2A mov ecx, 0x902950
    W32(0x903C4Cu, c.eax);  // 00077F2F mov [0x00903C4C], eax
    CallAt(c, 0x0007A3C0, 0x00077F39);  // 00077F34 call 0x0007A3C0
    Push(c, c.edi);  // 00077F39 push edi
    c.edi = c.edi + c.esi;  // 00077F3A add edi, esi
    Push(c, c.edi);  // 00077F3C push edi
    c.ecx = 0x902954u;  // 00077F3D mov ecx, 0x902954
    CallAt(c, 0x0007A3C0, 0x00077F47);  // 00077F42 call 0x0007A3C0
    c.eax = R32(0x903C48u);  // 00077F47 mov eax, [0x00903C48]
    W32(0x903C54u, c.eax);  // 00077F4C mov [0x00903C54], eax
    W32(0x903C50u, c.eax);  // 00077F51 mov [0x00903C50], eax
loc_00077F56:
    c.edx = R32(0x903C2Cu);  // 00077F56 mov edx, [0x00903C2C]
    c.eax = R32(0x903C1Cu);  // 00077F5C mov eax, [0x00903C1C]
    c.ecx = R32(0x903C20u);  // 00077F61 mov ecx, [0x00903C20]
    ua = c.ecx; ub = c.ebp;
    c.eax = c.edx + c.eax * 2;  // 00077F69 lea eax, [edx+eax*2]
    W32(0x903C28u, c.eax);  // 00077F6C mov [0x00903C28], eax
    if (ua != ub) {  // 00077F71 jz 0x00077F8F
        if (c.eax == R32(0x903C24u)) goto loc_00077FE4;  // 00077F79 jz 0x00077FE4
        Push(c, c.ecx);  // 00077F7B push ecx
        CallAt(c, 0x000939B0, 0x00077F81);  // 00077F7C call 0x000939B0
        c.eax = R32(0x903C28u);  // 00077F81 mov eax, [0x00903C28]
        c.esp = c.esp + 0x4u;  // 00077F86 add esp, 0x04
        W32(0x903C20u, c.ebp);  // 00077F89 mov [0x00903C20], ebp
    }
    if (c.eax == c.ebp) goto loc_00077FE4;  // 00077F91 jz 0x00077FE4
    Push(c, 0x30000u);  // 00077F93 push 0x30000
    Push(c, 0x80u);  // 00077F98 push 0x80
    Push(c, c.eax);  // 00077F9D push eax
    W32(0x903C24u, c.eax);  // 00077F9E mov [0x00903C24], eax
    CallAt(c, 0x00093950, 0x00077FA8);  // 00077FA3 call 0x00093950
    c.ecx = R32(0x903C1Cu);  // 00077FA8 mov ecx, [0x00903C1C]
    c.esp = c.esp + 0xCu;  // 00077FAE add esp, 0x0C
    Push(c, c.ebp);  // 00077FB1 push ebp
    Push(c, c.ecx);  // 00077FB2 push ecx
    c.edi = c.eax + c.ecx * 2;  // 00077FB3 lea edi, [eax+ecx*2]
    c.esi = c.ecx;  // 00077FB6 mov esi, ecx
    Push(c, c.eax);  // 00077FB8 push eax
    c.ecx = 0x902938u;  // 00077FB9 mov ecx, 0x902938
    W32(0x903C20u, c.eax);  // 00077FBE mov [0x00903C20], eax
    W32(0x903C18u, c.eax);  // 00077FC3 mov [0x00903C18], eax
    c.ebx = c.eax;  // 00077FC8 mov ebx, eax
    CallAt(c, 0x000668D0, 0x00077FCF);  // 00077FCA call 0x000668D0
    Push(c, c.ebp);  // 00077FCF push ebp
    Push(c, c.esi);  // 00077FD0 push esi
    c.ebx = c.ebx + c.esi;  // 00077FD1 add ebx, esi
    Push(c, c.ebx);  // 00077FD3 push ebx
    c.ecx = 0x902944u;  // 00077FD4 mov ecx, 0x902944
    CallAt(c, 0x000668D0, 0x00077FDE);  // 00077FD9 call 0x000668D0
    W32(0x903C30u, c.edi);  // 00077FDE mov [0x00903C30], edi
loc_00077FE4:
    if (R32(0x903C14u) != c.ebp) goto loc_00078179;  // 00077FEA jnz 0x00078179
    if (R32(0x902874u) == c.ebp) goto loc_00078038;  // 00077FF6 jz 0x00078038
    Push(c, c.ebp);  // 00077FF8 push ebp
    Push(c, c.ebp);  // 00077FF9 push ebp
    Push(c, c.ebp);  // 00077FFA push ebp
    W32(0x903C88u, c.ebp);  // 00077FFB mov [0x00903C88], ebp
    W32(0x903C8Cu, c.ebp);  // 00078001 mov [0x00903C8C], ebp
    W32(0x903C90u, c.ebp);  // 00078007 mov [0x00903C90], ebp
    CallAt(c, 0x003E75E0, 0x00078012);  // 0007800D call 0x003E75E0
    CallAt(c, 0x0006A6C0, 0x00078017);  // 00078012 call 0x0006A6C0
    CallAt(c, 0x003E6200, 0x0007801C);  // 00078017 call 0x003E6200
    if (R32(0x903C14u) == c.ebp) goto loc_00078038;  // 00078022 jz 0x00078038
    c.ecx = 0x902950u;  // 00078024 mov ecx, 0x902950
    CallAt(c, 0x0007A3F0, 0x0007802E);  // 00078029 call 0x0007A3F0
    c.ecx = 0x902954u;  // 0007802E mov ecx, 0x902954
    CallAt(c, 0x0007A3F0, 0x00078038);  // 00078033 call 0x0007A3F0
loc_00078038:
    c.ecx = R32(0x9025ACu);  // 00078038 mov ecx, [0x009025AC]
    c.edx = R32(0x903C44u);  // 0007803E mov edx, [0x00903C44]
    c.eax = c.ecx + c.edx * 2 + 0x20000u;  // 00078044 lea eax, [ecx+edx*2+0x20000]
    c.ecx = R32(0x903C38u);  // 0007804B mov ecx, [0x00903C38]
    ua = c.ecx; ub = c.ebp;
    W32(0x903C14u, 0x10000u);  // 00078053 mov dword ptr [0x00903C14], 0x10000
    W32(0x903C40u, c.eax);  // 0007805D mov [0x00903C40], eax
    if (ua != ub) {  // 00078062 jz 0x00078080
        if (c.eax == R32(0x903C3Cu)) goto loc_000780EB;  // 0007806A jz 0x000780EB
        Push(c, c.ecx);  // 0007806C push ecx
        CallAt(c, 0x000939B0, 0x00078072);  // 0007806D call 0x000939B0
        c.eax = R32(0x903C40u);  // 00078072 mov eax, [0x00903C40]
        c.esp = c.esp + 0x4u;  // 00078077 add esp, 0x04
        W32(0x903C38u, c.ebp);  // 0007807A mov [0x00903C38], ebp
    }
    if (c.eax == c.ebp) goto loc_000780EB;  // 00078082 jz 0x000780EB
    Push(c, c.ebp);  // 00078084 push ebp
    Push(c, 0x4u);  // 00078085 push 0x04
    Push(c, c.eax);  // 00078087 push eax
    W32(0x903C3Cu, c.eax);  // 00078088 mov [0x00903C3C], eax
    CallAt(c, 0x00093950, 0x00078092);  // 0007808D call 0x00093950
    c.esi = R32(0x9025ACu);  // 00078092 mov esi, [0x009025AC]
    c.ecx = R32(0x903C44u);  // 00078098 mov ecx, [0x00903C44]
    c.edi = R32(0x903C14u);  // 0007809E mov edi, [0x00903C14]
    W32(0x903C38u, c.eax);  // 000780A4 mov [0x00903C38], eax
    W32(0x9025A4u, c.eax);  // 000780A9 mov [0x009025A4], eax
    c.eax = c.eax + c.esi;  // 000780AE add eax, esi
    c.esp = c.esp + 0xCu;  // 000780B0 add esp, 0x0C
    W32(0x903C48u, c.eax);  // 000780B3 mov [0x00903C48], eax
    c.eax = c.eax + c.ecx;  // 000780B8 add eax, ecx
    c.esi = c.ecx + c.eax * 1;  // 000780BA lea esi, [ecx+eax*1]
    Push(c, c.edi);  // 000780BD push edi
    Push(c, c.esi);  // 000780BE push esi
    c.ecx = 0x902950u;  // 000780BF mov ecx, 0x902950
    W32(0x903C4Cu, c.eax);  // 000780C4 mov [0x00903C4C], eax
    CallAt(c, 0x0007A3C0, 0x000780CE);  // 000780C9 call 0x0007A3C0
    Push(c, c.edi);  // 000780CE push edi
    c.edi = c.edi + c.esi;  // 000780CF add edi, esi
    Push(c, c.edi);  // 000780D1 push edi
    c.ecx = 0x902954u;  // 000780D2 mov ecx, 0x902954
    CallAt(c, 0x0007A3C0, 0x000780DC);  // 000780D7 call 0x0007A3C0
    c.eax = R32(0x903C48u);  // 000780DC mov eax, [0x00903C48]
    W32(0x903C54u, c.eax);  // 000780E1 mov [0x00903C54], eax
    W32(0x903C50u, c.eax);  // 000780E6 mov [0x00903C50], eax
loc_000780EB:
    c.ecx = R32(0x903C1Cu);  // 000780EB mov ecx, [0x00903C1C]
    c.eax = R32(0x903C2Cu);  // 000780F1 mov eax, [0x00903C2C]
    c.eax = c.eax + c.ecx * 2;  // 000780F6 lea eax, [eax+ecx*2]
    c.ecx = R32(0x903C20u);  // 000780F9 mov ecx, [0x00903C20]
    ua = c.ecx; ub = c.ebp;
    W32(0x903C28u, c.eax);  // 00078101 mov [0x00903C28], eax
    if (ua != ub) {  // 00078106 jz 0x00078124
        if (c.eax == R32(0x903C24u)) goto loc_00078179;  // 0007810E jz 0x00078179
        Push(c, c.ecx);  // 00078110 push ecx
        CallAt(c, 0x000939B0, 0x00078116);  // 00078111 call 0x000939B0
        c.eax = R32(0x903C28u);  // 00078116 mov eax, [0x00903C28]
        c.esp = c.esp + 0x4u;  // 0007811B add esp, 0x04
        W32(0x903C20u, c.ebp);  // 0007811E mov [0x00903C20], ebp
    }
    if (c.eax == c.ebp) goto loc_00078179;  // 00078126 jz 0x00078179
    Push(c, 0x30000u);  // 00078128 push 0x30000
    Push(c, 0x80u);  // 0007812D push 0x80
    Push(c, c.eax);  // 00078132 push eax
    W32(0x903C24u, c.eax);  // 00078133 mov [0x00903C24], eax
    CallAt(c, 0x00093950, 0x0007813D);  // 00078138 call 0x00093950
    c.ecx = R32(0x903C1Cu);  // 0007813D mov ecx, [0x00903C1C]
    c.esp = c.esp + 0xCu;  // 00078143 add esp, 0x0C
    Push(c, c.ebp);  // 00078146 push ebp
    Push(c, c.ecx);  // 00078147 push ecx
    c.edi = c.eax + c.ecx * 2;  // 00078148 lea edi, [eax+ecx*2]
    c.esi = c.ecx;  // 0007814B mov esi, ecx
    Push(c, c.eax);  // 0007814D push eax
    c.ecx = 0x902938u;  // 0007814E mov ecx, 0x902938
    W32(0x903C20u, c.eax);  // 00078153 mov [0x00903C20], eax
    W32(0x903C18u, c.eax);  // 00078158 mov [0x00903C18], eax
    c.ebx = c.eax;  // 0007815D mov ebx, eax
    CallAt(c, 0x000668D0, 0x00078164);  // 0007815F call 0x000668D0
    Push(c, c.ebp);  // 00078164 push ebp
    Push(c, c.esi);  // 00078165 push esi
    c.ebx = c.ebx + c.esi;  // 00078166 add ebx, esi
    Push(c, c.ebx);  // 00078168 push ebx
    c.ecx = 0x902944u;  // 00078169 mov ecx, 0x902944
    CallAt(c, 0x000668D0, 0x00078173);  // 0007816E call 0x000668D0
    W32(0x903C30u, c.edi);  // 00078173 mov [0x00903C30], edi
loc_00078179:
    if (R32(0x903C2Cu) != c.ebp) goto loc_000782F5;  // 0007817F jnz 0x000782F5
    if (R32(0x902874u) != c.ebp) {  // 0007818B jz 0x000781B1
        Push(c, c.ebp);  // 0007818D push ebp
        Push(c, c.ebp);  // 0007818E push ebp
        Push(c, c.ebp);  // 0007818F push ebp
        W32(0x903C88u, c.ebp);  // 00078190 mov [0x00903C88], ebp
        W32(0x903C8Cu, c.ebp);  // 00078196 mov [0x00903C8C], ebp
        W32(0x903C90u, c.ebp);  // 0007819C mov [0x00903C90], ebp
        CallAt(c, 0x003E75E0, 0x000781A7);  // 000781A2 call 0x003E75E0
        CallAt(c, 0x0006A6C0, 0x000781AC);  // 000781A7 call 0x0006A6C0
        CallAt(c, 0x003E6200, 0x000781B1);  // 000781AC call 0x003E6200
    }
    c.eax = R32(0x903C44u);  // 000781B1 mov eax, [0x00903C44]
    c.edx = R32(0x903C14u);  // 000781B6 mov edx, [0x00903C14]
    c.ecx = R32(0x9025ACu);  // 000781BC mov ecx, [0x009025AC]
    c.edx = c.edx + c.eax;  // 000781C2 add edx, eax
    c.eax = c.ecx + c.edx * 2;  // 000781C4 lea eax, [ecx+edx*2]
    c.ecx = R32(0x903C38u);  // 000781C7 mov ecx, [0x00903C38]
    ua = c.ecx; ub = c.ebp;
    W32(0x903C2Cu, 0x180000u);  // 000781CF mov dword ptr [0x00903C2C], 0x180000
    W32(0x903C40u, c.eax);  // 000781D9 mov [0x00903C40], eax
    if (ua != ub) {  // 000781DE jz 0x000781FC
        if (c.eax == R32(0x903C3Cu)) goto loc_00078267;  // 000781E6 jz 0x00078267
        Push(c, c.ecx);  // 000781E8 push ecx
        CallAt(c, 0x000939B0, 0x000781EE);  // 000781E9 call 0x000939B0
        c.eax = R32(0x903C40u);  // 000781EE mov eax, [0x00903C40]
        c.esp = c.esp + 0x4u;  // 000781F3 add esp, 0x04
        W32(0x903C38u, c.ebp);  // 000781F6 mov [0x00903C38], ebp
    }
    if (c.eax == c.ebp) goto loc_00078267;  // 000781FE jz 0x00078267
    Push(c, c.ebp);  // 00078200 push ebp
    Push(c, 0x4u);  // 00078201 push 0x04
    Push(c, c.eax);  // 00078203 push eax
    W32(0x903C3Cu, c.eax);  // 00078204 mov [0x00903C3C], eax
    CallAt(c, 0x00093950, 0x0007820E);  // 00078209 call 0x00093950
    c.esi = R32(0x9025ACu);  // 0007820E mov esi, [0x009025AC]
    c.ecx = R32(0x903C44u);  // 00078214 mov ecx, [0x00903C44]
    c.edi = R32(0x903C14u);  // 0007821A mov edi, [0x00903C14]
    W32(0x903C38u, c.eax);  // 00078220 mov [0x00903C38], eax
    W32(0x9025A4u, c.eax);  // 00078225 mov [0x009025A4], eax
    c.eax = c.eax + c.esi;  // 0007822A add eax, esi
    c.esp = c.esp + 0xCu;  // 0007822C add esp, 0x0C
    W32(0x903C48u, c.eax);  // 0007822F mov [0x00903C48], eax
    c.eax = c.eax + c.ecx;  // 00078234 add eax, ecx
    c.esi = c.eax + c.ecx * 1;  // 00078236 lea esi, [eax+ecx*1]
    Push(c, c.edi);  // 00078239 push edi
    Push(c, c.esi);  // 0007823A push esi
    c.ecx = 0x902950u;  // 0007823B mov ecx, 0x902950
    W32(0x903C4Cu, c.eax);  // 00078240 mov [0x00903C4C], eax
    CallAt(c, 0x0007A3C0, 0x0007824A);  // 00078245 call 0x0007A3C0
    Push(c, c.edi);  // 0007824A push edi
    c.edi = c.edi + c.esi;  // 0007824B add edi, esi
    Push(c, c.edi);  // 0007824D push edi
    c.ecx = 0x902954u;  // 0007824E mov ecx, 0x902954
    CallAt(c, 0x0007A3C0, 0x00078258);  // 00078253 call 0x0007A3C0
    c.eax = R32(0x903C48u);  // 00078258 mov eax, [0x00903C48]
    W32(0x903C54u, c.eax);  // 0007825D mov [0x00903C54], eax
    W32(0x903C50u, c.eax);  // 00078262 mov [0x00903C50], eax
loc_00078267:
    c.edx = R32(0x903C2Cu);  // 00078267 mov edx, [0x00903C2C]
    c.eax = R32(0x903C1Cu);  // 0007826D mov eax, [0x00903C1C]
    c.ecx = R32(0x903C20u);  // 00078272 mov ecx, [0x00903C20]
    ua = c.ecx; ub = c.ebp;
    c.eax = c.edx + c.eax * 2;  // 0007827A lea eax, [edx+eax*2]
    W32(0x903C28u, c.eax);  // 0007827D mov [0x00903C28], eax
    if (ua != ub) {  // 00078282 jz 0x000782A0
        if (c.eax == R32(0x903C24u)) goto loc_000782F5;  // 0007828A jz 0x000782F5
        Push(c, c.ecx);  // 0007828C push ecx
        CallAt(c, 0x000939B0, 0x00078292);  // 0007828D call 0x000939B0
        c.eax = R32(0x903C28u);  // 00078292 mov eax, [0x00903C28]
        c.esp = c.esp + 0x4u;  // 00078297 add esp, 0x04
        W32(0x903C20u, c.ebp);  // 0007829A mov [0x00903C20], ebp
    }
    if (c.eax == c.ebp) goto loc_000782F5;  // 000782A2 jz 0x000782F5
    Push(c, 0x30000u);  // 000782A4 push 0x30000
    Push(c, 0x80u);  // 000782A9 push 0x80
    Push(c, c.eax);  // 000782AE push eax
    W32(0x903C24u, c.eax);  // 000782AF mov [0x00903C24], eax
    CallAt(c, 0x00093950, 0x000782B9);  // 000782B4 call 0x00093950
    c.ecx = R32(0x903C1Cu);  // 000782B9 mov ecx, [0x00903C1C]
    c.esp = c.esp + 0xCu;  // 000782BF add esp, 0x0C
    Push(c, c.ebp);  // 000782C2 push ebp
    Push(c, c.ecx);  // 000782C3 push ecx
    c.edi = c.eax + c.ecx * 2;  // 000782C4 lea edi, [eax+ecx*2]
    c.esi = c.ecx;  // 000782C7 mov esi, ecx
    Push(c, c.eax);  // 000782C9 push eax
    c.ecx = 0x902938u;  // 000782CA mov ecx, 0x902938
    W32(0x903C20u, c.eax);  // 000782CF mov [0x00903C20], eax
    W32(0x903C18u, c.eax);  // 000782D4 mov [0x00903C18], eax
    c.ebx = c.eax;  // 000782D9 mov ebx, eax
    CallAt(c, 0x000668D0, 0x000782E0);  // 000782DB call 0x000668D0
    Push(c, c.ebp);  // 000782E0 push ebp
    Push(c, c.esi);  // 000782E1 push esi
    c.ebx = c.ebx + c.esi;  // 000782E2 add ebx, esi
    Push(c, c.ebx);  // 000782E4 push ebx
    c.ecx = 0x902944u;  // 000782E5 mov ecx, 0x902944
    CallAt(c, 0x000668D0, 0x000782EF);  // 000782EA call 0x000668D0
    W32(0x903C30u, c.edi);  // 000782EF mov [0x00903C30], edi
loc_000782F5:
    c.edi = Pop(c);  // 000782F5 pop edi
    c.esi = Pop(c);  // 000782F6 pop esi
    c.ebp = Pop(c);  // 000782F7 pop ebp
    c.ebx = Pop(c);  // 000782F8 pop ebx
    return Ret(c);  // 000782F9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00064EC0) { decomp::nglEndFrame(ctx); }
DECOMP_FUNC(0006B070) { decomp::nglLoadDDS(ctx); }
DECOMP_FUNC(00077B50) { decomp::nglAllocFrameMemory(ctx); }
