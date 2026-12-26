// renderer / shaders, agent 1 round 88: the draws of the glass, sky, alpha, world and blended world shaders, the
// ocean's constants, the fog pass and the shader switches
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// packed SSE: a op= b lane by lane, and shufps (the low two lanes picked from a, the high two from b)
inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }
inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }
inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }
inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[(k >> 2) & 3], r.u[2] = b.u[(k >> 4) & 3], r.u[3] = b.u[(k >> 6) & 3];
}
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// R_DrawFogPass (00045850): a full screen glow or haze pass: the back buffer copied into a small texture, blurred 0x897960 times between two of them (0x901E7C), each time as four quads moved a little further out (DrawVerticesUP), and the result laid over the frame with the strength at 0x897954; nothing when the pass is off (0x897950) or its count is 0
void R_DrawFogPass(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x897950u);  // 00045850 mov eax, [0x00897950]
    c.esp = c.esp - 0x14Cu;  // 00045855 sub esp, 0x14C
    Push(c, c.esi);  // 0004585B push esi
    c.esi = 0u;  // 0004585C xor esi, esi
    if (c.eax == c.esi) goto loc_00045EE0;  // 00045860 jz 0x00045EE0
    if (R32(0x897960u) == c.esi) goto loc_00045EE0;  // 0004586C jz 0x00045EE0
    Push(c, c.ebx);  // 00045872 push ebx
    Push(c, c.ebp);  // 00045873 push ebp
    Push(c, c.edi);  // 00045874 push edi
    CallAt(c, 0x00072B10, 0x0004587A);  // 00045875 call 0x00072B10
    c.eax = R32(0x902E64u);  // 0004587A mov eax, [0x00902E64]
    c.ecx = R32(0x902E68u);  // 0004587F mov ecx, [0x00902E68]
    W32(0x901E7Cu, c.eax);  // 00045885 mov [0x00901E7C], eax
    W32(0x901E80u, c.ecx);  // 0004588A mov [0x00901E80], ecx
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00045890 fild [eax+0x10]
    c.edx = R32(c.eax + 0x10u);  // 00045893 mov edx, [eax+0x10]
    if (int32_t(c.edx) < 0) {  // 00045898 jnl 0x000458A0
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0004589A fadd [0x0083EB2C]
    }
    c.eax = R32(0x902FB0u);  // 000458A0 mov eax, [0x00902FB0]
    FstpF(c, c.esp + 0x18u);  // 000458A5 fstp [esp+0x18]
    c.edi = 0x1B02u;  // 000458A9 mov edi, 0x1B02
    if (c.eax != c.edi) {  // 000458B0 jz 0x000458BE
        Push(c, c.edi);  // 000458B2 push edi
        CallAt(c, 0x003E88A0, 0x000458B8);  // 000458B3 call 0x003E88A0
        W32(0x902FB0u, c.edi);  // 000458B8 mov [0x00902FB0], edi
    }
    if (R32(0x902FACu) != c.esi) {  // 000458C4 jz 0x000458D2
        Push(c, c.esi);  // 000458C6 push esi
        CallAt(c, 0x003E80F0, 0x000458CC);  // 000458C7 call 0x003E80F0
        W32(0x902FACu, c.esi);  // 000458CC mov [0x00902FAC], esi
    }
    CallAt(c, 0x0006AAE0, 0x000458D7);  // 000458D2 call 0x0006AAE0
    c.ecx = R32(0x3F8320u);  // 000458D7 mov ecx, [0x003F8320]
    c.edi = 0x3u;  // 000458DD mov edi, 0x03
    Push(c, c.esi);  // 000458E2 push esi
    c.ecx = c.ecx | 0xFu;  // 000458E3 or ecx, 0x0F
    Push(c, c.esi);  // 000458E6 push esi
    W32(0x3F8320u, c.ecx);  // 000458E7 mov [0x003F8320], ecx
    Push(c, c.esi);  // 000458ED push esi
    c.ecx = 0x902F08u;  // 000458EE mov ecx, 0x902F08
    c.ebp = c.eax;  // 000458F3 mov ebp, eax
    W32(0x3F5C68u, c.edi);  // 000458F5 mov [0x003F5C68], edi
    W32(0x3F5C6Cu, c.edi);  // 000458FB mov [0x003F5C6C], edi
    W32(0x3F5CE8u, c.edi);  // 00045901 mov [0x003F5CE8], edi
    W32(0x3F5CECu, c.edi);  // 00045907 mov [0x003F5CEC], edi
    W32(0x3F5D68u, c.edi);  // 0004590D mov [0x003F5D68], edi
    W32(0x3F5D6Cu, c.edi);  // 00045913 mov [0x003F5D6C], edi
    W32(0x3F5DE8u, c.edi);  // 00045919 mov [0x003F5DE8], edi
    W32(0x3F5DECu, c.edi);  // 0004591F mov [0x003F5DEC], edi
    CallAt(c, 0x00075AC0, 0x0004592A);  // 00045925 call 0x00075AC0
    Push(c, 0x903C9Cu);  // 0004592A push 0x903C9C
    CallAt(c, 0x000760C0, 0x00045934);  // 0004592F call 0x000760C0
    Push(c, 0x901E70u);  // 00045934 push 0x901E70
    CallAt(c, 0x000760A0, 0x0004593E);  // 00045939 call 0x000760A0
    Push(c, c.edi);  // 0004593E push edi
    Push(c, 0x2u);  // 0004593F push 0x02
    Push(c, c.ebp);  // 00045941 push ebp
    Push(c, c.esi);  // 00045942 push esi
    CallAt(c, 0x0006A760, 0x00045948);  // 00045943 call 0x0006A760
    c.eax = R32(0x901E7Cu);  // 00045948 mov eax, [0x00901E7C]
    Push(c, 0x6u);  // 0004594D push 0x06
    Push(c, c.esi);  // 0004594F push esi
    Push(c, c.esi);  // 00045950 push esi
    Push(c, c.eax);  // 00045951 push eax
    CallAt(c, 0x00078810, 0x00045957);  // 00045952 call 0x00078810
    { uint32_t ea = (uint32_t)(c.ebp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00045957 fild [ebp+0x10]
    c.ecx = R32(c.ebp + 0x10u);  // 0004595A mov ecx, [ebp+0x10]
    c.esp = c.esp + 0x28u;  // 0004595D add esp, 0x28
    if (int32_t(c.ecx) < 0) {  // 00045962 jnl 0x0004596A
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00045964 fadd [0x0083EB2C]
    }
    c.edx = R32(c.ebp + 0x14u);  // 0004596A mov edx, [ebp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0004596D fst [esp+0x14]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.ebp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00045973 fild [ebp+0x14]
    if (int32_t(ua) < 0) {  // 00045976 jnl 0x0004597E
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00045978 fadd [0x0083EB2C]
    }
    c.xmm[0] = X86Xmm{};  // 0004597E xorps xmm0, xmm0
    FstpF(c, c.esp + 0x10u);  // 00045981 fstp [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00045985 movss xmm1, dword ptr [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0004598B movss xmm2, dword ptr [esp+0x14]
    FstpF(c, c.esp + 0x44u);  // 00045991 fstp [esp+0x44]
    Push(c, c.esi);  // 00045995 push esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00045996 or eax, 0xFFFFFFFF
    Push(c, c.esi);  // 00045999 push esi
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0004599A movss [esp+0x64], xmm2
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 000459A0 movss xmm2, dword ptr [esp+0x18]
    Push(c, c.esi);  // 000459A6 push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000459A7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000459AD movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000459B3 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.eax);  // 000459B9 mov [esp+0x34], eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 000459BD movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000459C3 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 000459C9 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 000459CF movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000459D5 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.eax);  // 000459DB mov [esp+0x4C], eax
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 000459DF movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 000459E5 movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 000459EB movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 000459F1 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.eax);  // 000459F7 mov [esp+0x64], eax
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 000459FB movss [esp+0x6C], xmm2
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00045A01 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 00045A07 movss [esp+0x74], xmm1
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00045A0D movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.eax);  // 00045A13 mov [esp+0x7C], eax
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00045A17 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[2].u[0]);  // 00045A20 movss [esp+0x84], xmm2
    W32(0x903C88u, c.esi);  // 00045A29 mov [0x00903C88], esi
    W32(0x903C8Cu, c.esi);  // 00045A2F mov [0x00903C8C], esi
    W32(0x903C90u, c.esi);  // 00045A35 mov [0x00903C90], esi
    CallAt(c, 0x003E75E0, 0x00045A40);  // 00045A3B call 0x003E75E0
    Push(c, 0x18u);  // 00045A40 push 0x18
    c.eax = c.esp + 0x20u;  // 00045A42 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00045A46 push eax
    Push(c, 0x4u);  // 00045A47 push 0x04
    Push(c, 0x8u);  // 00045A49 push 0x08
    CallAt(c, 0x003E9710, 0x00045A50);  // 00045A4B call 0x003E9710
    Push(c, 0x901E84u);  // 00045A50 push 0x901E84
    CallAt(c, 0x000760C0, 0x00045A5A);  // 00045A55 call 0x000760C0
    Push(c, 0x901E74u);  // 00045A5A push 0x901E74
    CallAt(c, 0x000760A0, 0x00045A64);  // 00045A5F call 0x000760A0
    c.xmm[0] = X86Xmm{};  // 00045A64 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00045A67 movss xmm1, dword ptr [esp+0x20]
    c.ecx = 0u;  // 00045A6D xor ecx, ecx
    c.edx = 0u;  // 00045A6F xor edx, edx
    W32(c.esp + 0xB0u, c.ecx);  // 00045A71 mov [esp+0xB0], ecx
    W32(c.esp + 0xE0u, c.edx);  // 00045A78 mov [esp+0xE0], edx
    W32(c.esp + 0xB4u, c.ecx);  // 00045A7F mov [esp+0xB4], ecx
    W32(c.esp + 0xE4u, c.edx);  // 00045A86 mov [esp+0xE4], edx
    W32(c.esp + 0xB8u, c.ecx);  // 00045A8D mov [esp+0xB8], ecx
    W32(c.esp + 0xE8u, c.edx);  // 00045A94 mov [esp+0xE8], edx
    W32(c.esp + 0xBCu, c.ecx);  // 00045A9B mov [esp+0xBC], ecx
    W32(c.esp + 0xECu, c.edx);  // 00045AA2 mov [esp+0xEC], edx
    W32(c.esp + 0xC0u, c.ecx);  // 00045AA9 mov [esp+0xC0], ecx
    W32(c.esp + 0xF0u, c.edx);  // 00045AB0 mov [esp+0xF0], edx
    W32(c.esp + 0xC4u, c.ecx);  // 00045AB7 mov [esp+0xC4], ecx
    W32(c.esp + 0xF4u, c.edx);  // 00045ABE mov [esp+0xF4], edx
    W32(c.esp + 0xC8u, c.ecx);  // 00045AC5 mov [esp+0xC8], ecx
    W32(c.esp + 0xF8u, c.edx);  // 00045ACC mov [esp+0xF8], edx
    c.esp = c.esp + 0x8u;  // 00045AD3 add esp, 0x08
    W32(c.esp + 0xC4u, c.ecx);  // 00045AD6 mov [esp+0xC4], ecx
    W32(c.esp + 0xF4u, c.edx);  // 00045ADD mov [esp+0xF4], edx
    c.eax = 0u;  // 00045AE4 xor eax, eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00045AE6 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00045AEF movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00045AF8 movss [esp+0xA4], xmm0
    W32(c.esp + 0xC8u, c.ecx);  // 00045B01 mov [esp+0xC8], ecx
    W32(c.esp + 0xCCu, c.xmm[1].u[0]);  // 00045B08 movss [esp+0xCC], xmm1
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 00045B11 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 00045B1A movss [esp+0xD4], xmm0
    W32(c.esp + 0xF8u, c.edx);  // 00045B23 mov [esp+0xF8], edx
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 00045B2A movss [esp+0xFC], xmm0
    W32(c.esp + 0x100u, c.xmm[1].u[0]);  // 00045B33 movss [esp+0x100], xmm1
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 00045B3C movss [esp+0x104], xmm0
    W32(c.esp + 0x108u, c.eax);  // 00045B45 mov [esp+0x108], eax
    W32(c.esp + 0x10Cu, c.eax);  // 00045B4C mov [esp+0x10C], eax
    W32(c.esp + 0x138u, c.ecx);  // 00045B53 mov [esp+0x138], ecx
    W32(c.esp + 0x110u, c.eax);  // 00045B5A mov [esp+0x110], eax
    W32(c.esp + 0x13Cu, c.ecx);  // 00045B61 mov [esp+0x13C], ecx
    W32(c.esp + 0x114u, c.eax);  // 00045B68 mov [esp+0x114], eax
    W32(c.esp + 0x140u, c.ecx);  // 00045B6F mov [esp+0x140], ecx
    W32(c.esp + 0x118u, c.eax);  // 00045B76 mov [esp+0x118], eax
    W32(c.esp + 0x144u, c.ecx);  // 00045B7D mov [esp+0x144], ecx
    W32(c.esp + 0x11Cu, c.eax);  // 00045B84 mov [esp+0x11C], eax
    W32(c.esp + 0x148u, c.ecx);  // 00045B8B mov [esp+0x148], ecx
    W32(c.esp + 0x120u, c.eax);  // 00045B92 mov [esp+0x120], eax
    W32(c.esp + 0x124u, c.eax);  // 00045B99 mov [esp+0x124], eax
    W32(c.esp + 0x14Cu, c.ecx);  // 00045BA0 mov [esp+0x14C], ecx
    W32(c.esp + 0x128u, c.eax);  // 00045BA7 mov [esp+0x128], eax
    c.eax = R32(0x897960u);  // 00045BAE mov eax, [0x00897960]
    W32(c.esp + 0x150u, c.ecx);  // 00045BB3 mov [esp+0x150], ecx
    W32(c.esp + 0x154u, c.ecx);  // 00045BBA mov [esp+0x154], ecx
    c.ebx = 0u;  // 00045BC1 xor ebx, ebx
    ua = c.eax;
    W32(c.esp + 0x12Cu, c.xmm[1].u[0]);  // 00045BC5 movss [esp+0x12C], xmm1
    W32(c.esp + 0x130u, c.xmm[1].u[0]);  // 00045BCE movss [esp+0x130], xmm1
    W32(c.esp + 0x134u, c.xmm[0].u[0]);  // 00045BD7 movss [esp+0x134], xmm0
    W32(c.esp + 0x158u, c.ecx);  // 00045BE0 mov [esp+0x158], ecx
    if (int32_t(ua) <= 0) goto loc_00045D8B;  // 00045BE7 jle 0x00045D8B
    // 00045BED lea ecx, [ecx] (filler)
loc_00045BF0:
    c.edi = c.ebx + 0x1u;  // 00045BF0 lea edi, [ebx+0x01]
    Push(c, 0x6u);  // 00045BF3 push 0x06
    c.edx = c.edi;  // 00045BF5 mov edx, edi
    c.edx = c.edx & 0x1u;  // 00045BF7 and edx, 0x01
    c.eax = R32(c.edx * 4 + 0x901E7Cu);  // 00045BFA mov eax, [edx*4+0x901E7C]
    Push(c, 0x0u);  // 00045C01 push 0x00
    Push(c, 0x0u);  // 00045C03 push 0x00
    Push(c, c.eax);  // 00045C05 push eax
    W32(c.esp + 0x20u, c.edi);  // 00045C06 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.eax);  // 00045C0A mov [esp+0x24], eax
    CallAt(c, 0x00078810, 0x00045C13);  // 00045C0E call 0x00078810
    c.xmm[1] = X86Xmm{};  // 00045C13 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00045C16 cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x897958u));  // 00045C1A mulss xmm0, [0x00897958]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00045C22 subss xmm1, xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00045C26 movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00045C2F movss [esp+0x98], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00045C38 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 00045C41 movss [esp+0xA8], xmm0
    LoadSS(c, 0, R32(0x89795Cu));  // 00045C4A movss xmm0, dword ptr [0x0089795C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBE8u));  // 00045C52 mulss xmm0, [0x0083EBE8]
    c.esp = c.esp + 0x10u;  // 00045C5A add esp, 0x10
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00045C5D cvttss2si edi, xmm0
    ua = c.edi; ub = 0xFFu;
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 00045C67 movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 00045C6D movss [esp+0x80], xmm1
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 00045C76 movss [esp+0x8C], xmm1
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 00045C7F movss [esp+0x94], xmm1
    if (int32_t(ua) > int32_t(ub)) {  // 00045C88 jle 0x00045C8F
        c.edi = 0xFFu;  // 00045C8A mov edi, 0xFF
    }
    c.edi = c.edi << 24u;  // 00045C8F shl edi, 0x18
    c.esi = 0u;  // 00045C92 xor esi, esi
    c.ebx = c.ebx & 0x1u;  // 00045C94 and ebx, 0x01
    c.ebx = c.ebx * 4 + 0x901E7Cu;  // 00045C97 lea ebx, [ebx*4+0x901E7C]
    // 00045C9E mov edi, edi (filler)
loc_00045CA0:
    c.eax = R32(c.ebx);  // 00045CA0 mov eax, [ebx]
    Push(c, 0x3u);  // 00045CA2 push 0x03
    Push(c, 0x2u);  // 00045CA4 push 0x02
    Push(c, c.eax);  // 00045CA6 push eax
    Push(c, c.esi);  // 00045CA7 push esi
    CallAt(c, 0x0006A760, 0x00045CAD);  // 00045CA8 call 0x0006A760
    c.edx = R32(c.esp + c.esi * 4 + 0x9Cu);  // 00045CAD mov edx, [esp+esi*4+0x9C]
    c.ecx = R32(c.esp + c.esi * 4 + 0x8Cu);  // 00045CB4 mov ecx, [esp+esi*4+0x8C]
    LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x8Cu));  // 00045CBB movss xmm0, dword ptr [esp+esi*4+0x8C]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00045CC4 movss xmm2, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + c.esi * 4 + 0x9Cu));  // 00045CCA movss xmm1, dword ptr [esp+esi*4+0x9C]
    W32(c.esp + 0xB8u, c.edi);  // 00045CD3 mov [esp+0xB8], edi
    W32(c.esp + 0xE8u, c.edi);  // 00045CDA mov [esp+0xE8], edi
    W32(c.esp + 0x118u, c.edi);  // 00045CE1 mov [esp+0x118], edi
    W32(c.esp + 0x148u, c.edi);  // 00045CE8 mov [esp+0x148], edi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00045CEF addss xmm0, xmm2
    c.eax = c.edx;  // 00045CF3 mov eax, edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00045CF5 addss xmm1, xmm2
    c.esp = c.esp + 0x10u;  // 00045CF9 add esp, 0x10
    W32(c.esp + c.esi * 8 + 0xACu, c.ecx);  // 00045CFC mov [esp+esi*8+0xAC], ecx
    W32(c.esp + c.esi * 8 + 0xB0u, c.edx);  // 00045D03 mov [esp+esi*8+0xB0], edx
    W32(c.esp + c.esi * 8 + 0xDCu, c.xmm[0].u[0]);  // 00045D0A movss [esp+esi*8+0xDC], xmm0
    W32(c.esp + c.esi * 8 + 0xE0u, c.eax);  // 00045D13 mov [esp+esi*8+0xE0], eax
    W32(c.esp + c.esi * 8 + 0x10Cu, c.ecx);  // 00045D1A mov [esp+esi*8+0x10C], ecx
    W32(c.esp + c.esi * 8 + 0x110u, c.xmm[1].u[0]);  // 00045D21 movss [esp+esi*8+0x110], xmm1
    W32(c.esp + c.esi * 8 + 0x13Cu, c.xmm[0].u[0]);  // 00045D2A movss [esp+esi*8+0x13C], xmm0
    W32(c.esp + c.esi * 8 + 0x140u, c.xmm[1].u[0]);  // 00045D33 movss [esp+esi*8+0x140], xmm1
    c.esi = c.esi + 1u;  // 00045D3C inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00045CA0;  // 00045D40 jl 0x00045CA0
    c.eax = 0u;  // 00045D46 xor eax, eax
    Push(c, c.eax);  // 00045D48 push eax
    Push(c, c.eax);  // 00045D49 push eax
    Push(c, c.eax);  // 00045D4A push eax
    W32(0x903C88u, c.eax);  // 00045D4B mov [0x00903C88], eax
    W32(0x903C8Cu, c.eax);  // 00045D50 mov [0x00903C8C], eax
    W32(0x903C90u, c.eax);  // 00045D55 mov [0x00903C90], eax
    CallAt(c, 0x003E75E0, 0x00045D5F);  // 00045D5A call 0x003E75E0
    Push(c, 0x30u);  // 00045D5F push 0x30
    c.edx = c.esp + 0xA0u;  // 00045D61 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 00045D68 push edx
    Push(c, 0x4u);  // 00045D69 push 0x04
    Push(c, 0x6u);  // 00045D6B push 0x06
    CallAt(c, 0x003E9710, 0x00045D72);  // 00045D6D call 0x003E9710
    c.ebx = R32(c.esp + 0x10u);  // 00045D72 mov ebx, [esp+0x10]
    if (int32_t(c.ebx) < int32_t(R32(0x897960u))) goto loc_00045BF0;  // 00045D7C jl 0x00045BF0
    c.esi = R32(c.esp + 0x14u);  // 00045D82 mov esi, [esp+0x14]
    c.edi = 0x3u;  // 00045D86 mov edi, 0x03
loc_00045D8B:
    Push(c, 0x0u);  // 00045D8B push 0x00
    Push(c, 0xFFu);  // 00045D8D push 0xFF
    Push(c, 0x6u);  // 00045D92 push 0x06
    c.ecx = 0x902F08u;  // 00045D94 mov ecx, 0x902F08
    CallAt(c, 0x00075AC0, 0x00045D9E);  // 00045D99 call 0x00075AC0
    Push(c, 0x903C9Cu);  // 00045D9E push 0x903C9C
    CallAt(c, 0x000760C0, 0x00045DA8);  // 00045DA3 call 0x000760C0
    Push(c, 0x901E78u);  // 00045DA8 push 0x901E78
    CallAt(c, 0x000760A0, 0x00045DB2);  // 00045DAD call 0x000760A0
    Push(c, c.edi);  // 00045DB2 push edi
    Push(c, 0x2u);  // 00045DB3 push 0x02
    Push(c, c.esi);  // 00045DB5 push esi
    c.esi = 0u;  // 00045DB6 xor esi, esi
    Push(c, c.esi);  // 00045DB8 push esi
    CallAt(c, 0x0006A760, 0x00045DBE);  // 00045DB9 call 0x0006A760
    Push(c, 0x6u);  // 00045DBE push 0x06
    Push(c, c.esi);  // 00045DC0 push esi
    Push(c, c.esi);  // 00045DC1 push esi
    Push(c, c.ebp);  // 00045DC2 push ebp
    CallAt(c, 0x00078810, 0x00045DC8);  // 00045DC3 call 0x00078810
    { uint32_t ea = (uint32_t)(c.ebp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00045DC8 fild [ebp+0x10]
    c.eax = R32(c.ebp + 0x10u);  // 00045DCB mov eax, [ebp+0x10]
    c.esp = c.esp + 0x28u;  // 00045DCE add esp, 0x28
    if (int32_t(c.eax) < 0) {  // 00045DD3 jnl 0x00045DDB
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00045DD5 fadd [0x0083EB2C]
    }
    c.ecx = R32(c.ebp + 0x14u);  // 00045DDB mov ecx, [ebp+0x14]
    FstpF(c, c.esp + 0x10u);  // 00045DDE fstp [esp+0x10]
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.ebp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00045DE4 fild [ebp+0x14]
    if (int32_t(ua) < 0) {  // 00045DE7 jnl 0x00045DEF
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00045DE9 fadd [0x0083EB2C]
    }
    LoadSS(c, 0, R32(0x897954u));  // 00045DEF movss xmm0, dword ptr [0x00897954]
    FstpF(c, c.esp + 0x14u);  // 00045DF7 fstp [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBE8u));  // 00045DFB mulss xmm0, [0x0083EBE8]
    c.edi = Pop(c);  // 00045E03 pop edi
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00045E04 cvttss2si eax, xmm0
    ua = c.eax; ub = 0xFFu;
    c.ebp = Pop(c);  // 00045E0D pop ebp
    c.ebx = Pop(c);  // 00045E0E pop ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00045E0F jle 0x00045E16
        c.eax = 0xFFu;  // 00045E11 mov eax, 0xFF
    }
    c.xmm[0] = X86Xmm{};  // 00045E16 xorps xmm0, xmm0
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 00045E19 movss xmm2, dword ptr [esp+0x04]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00045E1F movss xmm1, dword ptr [esp+0x0C]
    Push(c, c.esi);  // 00045E25 push esi
    c.eax = c.eax << 24u;  // 00045E26 shl eax, 0x18
    Push(c, c.esi);  // 00045E29 push esi
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00045E2A movss [esp+0x30], xmm2
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00045E30 movss [esp+0x48], xmm2
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00045E36 movss xmm2, dword ptr [esp+0x10]
    Push(c, c.esi);  // 00045E3C push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00045E3D movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00045E43 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00045E49 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.eax);  // 00045E4F mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00045E53 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00045E59 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00045E5F movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00045E65 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.eax);  // 00045E6B mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00045E6F movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00045E75 movss [esp+0x48], xmm0
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00045E7B movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00045E81 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.eax);  // 00045E87 mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00045E8B movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00045E91 movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00045E97 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 00045E9D movss [esp+0x68], xmm2
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00045EA3 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.eax);  // 00045EA9 mov [esp+0x70], eax
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00045EAD movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00045EB3 movss [esp+0x78], xmm1
    W32(0x903C88u, c.esi);  // 00045EB9 mov [0x00903C88], esi
    W32(0x903C8Cu, c.esi);  // 00045EBF mov [0x00903C8C], esi
    W32(0x903C90u, c.esi);  // 00045EC5 mov [0x00903C90], esi
    CallAt(c, 0x003E75E0, 0x00045ED0);  // 00045ECB call 0x003E75E0
    Push(c, 0x18u);  // 00045ED0 push 0x18
    c.edx = c.esp + 0x14u;  // 00045ED2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00045ED6 push edx
    Push(c, 0x4u);  // 00045ED7 push 0x04
    Push(c, 0x8u);  // 00045ED9 push 0x08
    CallAt(c, 0x003E9710, 0x00045EE0);  // 00045EDB call 0x003E9710
loc_00045EE0:
    c.esi = Pop(c);  // 00045EE0 pop esi
    c.esp = c.esp + 0x14Cu;  // 00045EE1 add esp, 0x14C
    return Ret(c);  // 00045EE7 ret
}

// nglToggleShaderByName (00045F40): (a shader's name) the name lowered (CRT_strlwr) and compared with the 22 cd shader names in turn (Str_EqualN), the one that matches switched on or off by its own toggle function
void nglToggleShaderByName(X86Context& c) {
    c.esp = c.esp - 0x24u;  // 00045F40 sub esp, 0x24
    c.eax = R32(c.esp + 0x28u);  // 00045F43 mov eax, [esp+0x28]
    Push(c, c.eax);  // 00045F47 push eax
    Push(c, 0x1Fu);  // 00045F48 push 0x1F
    c.ecx = c.esp + 0x8u;  // 00045F4A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00045F4E push ecx
    c.edx = c.esp + 0x10u;  // 00045F4F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00045F53 push edx
    CallAt(c, 0x000442E0, 0x00045F59);  // 00045F54 call 0x000442E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 00045F59 mov al, byte ptr [esp+0x10]
    c.ecx = c.esp + 0x14u;  // 00045F5D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00045F61 push ecx
    W8(c.esp + 0x37u, uint8_t((c.eax & 0xFF)));  // 00045F62 mov byte ptr [esp+0x37], al
    CallAt(c, 0x001FA3B2, 0x00045F6B);  // 00045F66 call 0x001FA3B2
    c.edx = uint32_t(R8(c.esp + 0x37u));  // 00045F6B movzx edx, byte ptr [esp+0x37]
    Push(c, 0xFFFFFFFFu);  // 00045F70 push 0xFFFFFFFF
    Push(c, 0x7B3A18u);  // 00045F72 push 0x7B3A18
    Push(c, c.edx);  // 00045F77 push edx
    c.eax = c.esp + 0x24u;  // 00045F78 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00045F7C push eax
    CallAt(c, 0x000442A0, 0x00045F82);  // 00045F7D call 0x000442A0
    c.esp = c.esp + 0x24u;  // 00045F82 add esp, 0x24
    if ((c.eax & 0xFF) != 0) {  // 00045F87 jz 0x00045F92
        CallAt(c, 0x000531A0, 0x00045F8E);  // 00045F89 call 0x000531A0
        c.esp = c.esp + 0x24u;  // 00045F8E add esp, 0x24
        return Ret(c);  // 00045F91 ret
    }
    c.ecx = uint32_t(R8(c.esp + 0x23u));  // 00045F92 movzx ecx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00045F97 push 0xFFFFFFFF
    Push(c, 0x7B3A04u);  // 00045F99 push 0x7B3A04
    Push(c, c.ecx);  // 00045F9E push ecx
    c.edx = c.esp + 0x10u;  // 00045F9F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00045FA3 push edx
    CallAt(c, 0x000442A0, 0x00045FA9);  // 00045FA4 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00045FA9 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00045FAE jz 0x00045FB9
        CallAt(c, 0x00052AF0, 0x00045FB5);  // 00045FB0 call 0x00052AF0
        c.esp = c.esp + 0x24u;  // 00045FB5 add esp, 0x24
        return Ret(c);  // 00045FB8 ret
    }
    c.eax = uint32_t(R8(c.esp + 0x23u));  // 00045FB9 movzx eax, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00045FBE push 0xFFFFFFFF
    Push(c, 0x7B39F4u);  // 00045FC0 push 0x7B39F4
    Push(c, c.eax);  // 00045FC5 push eax
    c.ecx = c.esp + 0x10u;  // 00045FC6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00045FCA push ecx
    CallAt(c, 0x000442A0, 0x00045FD0);  // 00045FCB call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00045FD0 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00045FD5 jz 0x00045FE0
        CallAt(c, 0x00051870, 0x00045FDC);  // 00045FD7 call 0x00051870
        c.esp = c.esp + 0x24u;  // 00045FDC add esp, 0x24
        return Ret(c);  // 00045FDF ret
    }
    c.edx = uint32_t(R8(c.esp + 0x23u));  // 00045FE0 movzx edx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00045FE5 push 0xFFFFFFFF
    Push(c, 0x7B39ECu);  // 00045FE7 push 0x7B39EC
    Push(c, c.edx);  // 00045FEC push edx
    c.eax = c.esp + 0x10u;  // 00045FED lea eax, [esp+0x10]
    Push(c, c.eax);  // 00045FF1 push eax
    CallAt(c, 0x000442A0, 0x00045FF7);  // 00045FF2 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00045FF7 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00045FFC jz 0x00046007
        CallAt(c, 0x000510E0, 0x00046003);  // 00045FFE call 0x000510E0
        c.esp = c.esp + 0x24u;  // 00046003 add esp, 0x24
        return Ret(c);  // 00046006 ret
    }
    c.ecx = uint32_t(R8(c.esp + 0x23u));  // 00046007 movzx ecx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 0004600C push 0xFFFFFFFF
    Push(c, 0x7B39E4u);  // 0004600E push 0x7B39E4
    Push(c, c.ecx);  // 00046013 push ecx
    c.edx = c.esp + 0x10u;  // 00046014 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00046018 push edx
    CallAt(c, 0x000442A0, 0x0004601E);  // 00046019 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 0004601E add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00046023 jz 0x0004602E
        CallAt(c, 0x0004EF60, 0x0004602A);  // 00046025 call 0x0004EF60
        c.esp = c.esp + 0x24u;  // 0004602A add esp, 0x24
        return Ret(c);  // 0004602D ret
    }
    c.eax = uint32_t(R8(c.esp + 0x23u));  // 0004602E movzx eax, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00046033 push 0xFFFFFFFF
    Push(c, 0x7B39DCu);  // 00046035 push 0x7B39DC
    Push(c, c.eax);  // 0004603A push eax
    c.ecx = c.esp + 0x10u;  // 0004603B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0004603F push ecx
    CallAt(c, 0x000442A0, 0x00046045);  // 00046040 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00046045 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0004604A jz 0x00046055
        CallAt(c, 0x0004E880, 0x00046051);  // 0004604C call 0x0004E880
        c.esp = c.esp + 0x24u;  // 00046051 add esp, 0x24
        return Ret(c);  // 00046054 ret
    }
    c.edx = uint32_t(R8(c.esp + 0x23u));  // 00046055 movzx edx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 0004605A push 0xFFFFFFFF
    Push(c, 0x7B39D0u);  // 0004605C push 0x7B39D0
    Push(c, c.edx);  // 00046061 push edx
    c.eax = c.esp + 0x10u;  // 00046062 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00046066 push eax
    CallAt(c, 0x000442A0, 0x0004606C);  // 00046067 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 0004606C add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00046071 jz 0x0004607C
        CallAt(c, 0x0004E2F0, 0x00046078);  // 00046073 call 0x0004E2F0
        c.esp = c.esp + 0x24u;  // 00046078 add esp, 0x24
        return Ret(c);  // 0004607B ret
    }
    c.ecx = uint32_t(R8(c.esp + 0x23u));  // 0004607C movzx ecx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00046081 push 0xFFFFFFFF
    Push(c, 0x7B39BCu);  // 00046083 push 0x7B39BC
    Push(c, c.ecx);  // 00046088 push ecx
    c.edx = c.esp + 0x10u;  // 00046089 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0004608D push edx
    CallAt(c, 0x000442A0, 0x00046093);  // 0004608E call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00046093 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_000460A3;  // 00046098 jz 0x000460A3
loc_0004609A:
    CallAt(c, 0x00046300, 0x0004609F);  // 0004609A call 0x00046300
    c.esp = c.esp + 0x24u;  // 0004609F add esp, 0x24
    return Ret(c);  // 000460A2 ret
loc_000460A3:
    c.eax = uint32_t(R8(c.esp + 0x23u));  // 000460A3 movzx eax, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 000460A8 push 0xFFFFFFFF
    Push(c, 0x7B39ACu);  // 000460AA push 0x7B39AC
    Push(c, c.eax);  // 000460AF push eax
    c.ecx = c.esp + 0x10u;  // 000460B0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 000460B4 push ecx
    CallAt(c, 0x000442A0, 0x000460BA);  // 000460B5 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 000460BA add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 000460BF jz 0x000460CA
        CallAt(c, 0x0004DC00, 0x000460C6);  // 000460C1 call 0x0004DC00
        c.esp = c.esp + 0x24u;  // 000460C6 add esp, 0x24
        return Ret(c);  // 000460C9 ret
    }
    c.edx = uint32_t(R8(c.esp + 0x23u));  // 000460CA movzx edx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 000460CF push 0xFFFFFFFF
    Push(c, 0x7B399Cu);  // 000460D1 push 0x7B399C
    Push(c, c.edx);  // 000460D6 push edx
    c.eax = c.esp + 0x10u;  // 000460D7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 000460DB push eax
    CallAt(c, 0x000442A0, 0x000460E1);  // 000460DC call 0x000442A0
    c.esp = c.esp + 0x10u;  // 000460E1 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 000460E6 jz 0x000460F1
        CallAt(c, 0x0004D3E0, 0x000460ED);  // 000460E8 call 0x0004D3E0
        c.esp = c.esp + 0x24u;  // 000460ED add esp, 0x24
        return Ret(c);  // 000460F0 ret
    }
    c.ecx = uint32_t(R8(c.esp + 0x23u));  // 000460F1 movzx ecx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 000460F6 push 0xFFFFFFFF
    Push(c, 0x7B398Cu);  // 000460F8 push 0x7B398C
    Push(c, c.ecx);  // 000460FD push ecx
    c.edx = c.esp + 0x10u;  // 000460FE lea edx, [esp+0x10]
    Push(c, c.edx);  // 00046102 push edx
    CallAt(c, 0x000442A0, 0x00046108);  // 00046103 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00046108 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0004610D jz 0x00046118
        CallAt(c, 0x00049B70, 0x00046114);  // 0004610F call 0x00049B70
        c.esp = c.esp + 0x24u;  // 00046114 add esp, 0x24
        return Ret(c);  // 00046117 ret
    }
    c.eax = uint32_t(R8(c.esp + 0x23u));  // 00046118 movzx eax, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 0004611D push 0xFFFFFFFF
    Push(c, 0x7B39BCu);  // 0004611F push 0x7B39BC
    Push(c, c.eax);  // 00046124 push eax
    c.ecx = c.esp + 0x10u;  // 00046125 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00046129 push ecx
    CallAt(c, 0x000442A0, 0x0004612F);  // 0004612A call 0x000442A0
    c.esp = c.esp + 0x10u;  // 0004612F add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_0004609A;  // 00046134 jnz 0x0004609A
    c.edx = uint32_t(R8(c.esp + 0x23u));  // 0004613A movzx edx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 0004613F push 0xFFFFFFFF
    Push(c, 0x7B3984u);  // 00046141 push 0x7B3984
    Push(c, c.edx);  // 00046146 push edx
    c.eax = c.esp + 0x10u;  // 00046147 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0004614B push eax
    CallAt(c, 0x000442A0, 0x00046151);  // 0004614C call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00046151 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00046156 jz 0x00046161
        CallAt(c, 0x0004BBA0, 0x0004615D);  // 00046158 call 0x0004BBA0
        c.esp = c.esp + 0x24u;  // 0004615D add esp, 0x24
        return Ret(c);  // 00046160 ret
    }
    c.ecx = uint32_t(R8(c.esp + 0x23u));  // 00046161 movzx ecx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00046166 push 0xFFFFFFFF
    Push(c, 0x7B397Cu);  // 00046168 push 0x7B397C
    Push(c, c.ecx);  // 0004616D push ecx
    c.edx = c.esp + 0x10u;  // 0004616E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00046172 push edx
    CallAt(c, 0x000442A0, 0x00046178);  // 00046173 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00046178 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0004617D jz 0x00046188
        CallAt(c, 0x00046890, 0x00046184);  // 0004617F call 0x00046890
        c.esp = c.esp + 0x24u;  // 00046184 add esp, 0x24
        return Ret(c);  // 00046187 ret
    }
    c.eax = uint32_t(R8(c.esp + 0x23u));  // 00046188 movzx eax, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 0004618D push 0xFFFFFFFF
    Push(c, 0x7B3974u);  // 0004618F push 0x7B3974
    Push(c, c.eax);  // 00046194 push eax
    c.ecx = c.esp + 0x10u;  // 00046195 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00046199 push ecx
    CallAt(c, 0x000442A0, 0x0004619F);  // 0004619A call 0x000442A0
    c.esp = c.esp + 0x10u;  // 0004619F add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 000461A4 jz 0x000461AF
        CallAt(c, 0x00054A00, 0x000461AB);  // 000461A6 call 0x00054A00
        c.esp = c.esp + 0x24u;  // 000461AB add esp, 0x24
        return Ret(c);  // 000461AE ret
    }
    c.edx = uint32_t(R8(c.esp + 0x23u));  // 000461AF movzx edx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 000461B4 push 0xFFFFFFFF
    Push(c, 0x7B396Cu);  // 000461B6 push 0x7B396C
    Push(c, c.edx);  // 000461BB push edx
    c.eax = c.esp + 0x10u;  // 000461BC lea eax, [esp+0x10]
    Push(c, c.eax);  // 000461C0 push eax
    CallAt(c, 0x000442A0, 0x000461C6);  // 000461C1 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 000461C6 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 000461CB jz 0x000461D6
        CallAt(c, 0x0004B400, 0x000461D2);  // 000461CD call 0x0004B400
        c.esp = c.esp + 0x24u;  // 000461D2 add esp, 0x24
        return Ret(c);  // 000461D5 ret
    }
    c.ecx = uint32_t(R8(c.esp + 0x23u));  // 000461D6 movzx ecx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 000461DB push 0xFFFFFFFF
    Push(c, 0x7B395Cu);  // 000461DD push 0x7B395C
    Push(c, c.ecx);  // 000461E2 push ecx
    c.edx = c.esp + 0x10u;  // 000461E3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 000461E7 push edx
    CallAt(c, 0x000442A0, 0x000461ED);  // 000461E8 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 000461ED add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 000461F2 jz 0x000461FD
        CallAt(c, 0x00054340, 0x000461F9);  // 000461F4 call 0x00054340
        c.esp = c.esp + 0x24u;  // 000461F9 add esp, 0x24
        return Ret(c);  // 000461FC ret
    }
    c.eax = uint32_t(R8(c.esp + 0x23u));  // 000461FD movzx eax, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00046202 push 0xFFFFFFFF
    Push(c, 0x7B3950u);  // 00046204 push 0x7B3950
    Push(c, c.eax);  // 00046209 push eax
    c.ecx = c.esp + 0x10u;  // 0004620A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0004620E push ecx
    CallAt(c, 0x000442A0, 0x00046214);  // 0004620F call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00046214 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00046219 jz 0x00046224
        CallAt(c, 0x0004AC80, 0x00046220);  // 0004621B call 0x0004AC80
        c.esp = c.esp + 0x24u;  // 00046220 add esp, 0x24
        return Ret(c);  // 00046223 ret
    }
    c.edx = uint32_t(R8(c.esp + 0x23u));  // 00046224 movzx edx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00046229 push 0xFFFFFFFF
    Push(c, 0x7B3940u);  // 0004622B push 0x7B3940
    Push(c, c.edx);  // 00046230 push edx
    c.eax = c.esp + 0x10u;  // 00046231 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00046235 push eax
    CallAt(c, 0x000442A0, 0x0004623B);  // 00046236 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 0004623B add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00046240 jz 0x0004624B
        CallAt(c, 0x0004CA50, 0x00046247);  // 00046242 call 0x0004CA50
        c.esp = c.esp + 0x24u;  // 00046247 add esp, 0x24
        return Ret(c);  // 0004624A ret
    }
    c.ecx = uint32_t(R8(c.esp + 0x23u));  // 0004624B movzx ecx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00046250 push 0xFFFFFFFF
    Push(c, 0x7B3934u);  // 00046252 push 0x7B3934
    Push(c, c.ecx);  // 00046257 push ecx
    c.edx = c.esp + 0x10u;  // 00046258 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0004625C push edx
    CallAt(c, 0x000442A0, 0x00046262);  // 0004625D call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00046262 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00046267 jz 0x00046272
        CallAt(c, 0x0004C2E0, 0x0004626E);  // 00046269 call 0x0004C2E0
        c.esp = c.esp + 0x24u;  // 0004626E add esp, 0x24
        return Ret(c);  // 00046271 ret
    }
    c.eax = uint32_t(R8(c.esp + 0x23u));  // 00046272 movzx eax, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 00046277 push 0xFFFFFFFF
    Push(c, 0x7B392Cu);  // 00046279 push 0x7B392C
    Push(c, c.eax);  // 0004627E push eax
    c.ecx = c.esp + 0x10u;  // 0004627F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00046283 push ecx
    CallAt(c, 0x000442A0, 0x00046289);  // 00046284 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 00046289 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0004628E jz 0x00046299
        CallAt(c, 0x00048240, 0x00046295);  // 00046290 call 0x00048240
        c.esp = c.esp + 0x24u;  // 00046295 add esp, 0x24
        return Ret(c);  // 00046298 ret
    }
    c.edx = uint32_t(R8(c.esp + 0x23u));  // 00046299 movzx edx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 0004629E push 0xFFFFFFFF
    Push(c, 0x7B3920u);  // 000462A0 push 0x7B3920
    Push(c, c.edx);  // 000462A5 push edx
    c.eax = c.esp + 0x10u;  // 000462A6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 000462AA push eax
    CallAt(c, 0x000442A0, 0x000462B0);  // 000462AB call 0x000442A0
    c.esp = c.esp + 0x10u;  // 000462B0 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 000462B5 jz 0x000462C0
        CallAt(c, 0x00047A30, 0x000462BC);  // 000462B7 call 0x00047A30
        c.esp = c.esp + 0x24u;  // 000462BC add esp, 0x24
        return Ret(c);  // 000462BF ret
    }
    c.ecx = uint32_t(R8(c.esp + 0x23u));  // 000462C0 movzx ecx, byte ptr [esp+0x23]
    Push(c, 0xFFFFFFFFu);  // 000462C5 push 0xFFFFFFFF
    Push(c, 0x7B3918u);  // 000462C7 push 0x7B3918
    Push(c, c.ecx);  // 000462CC push ecx
    c.edx = c.esp + 0x10u;  // 000462CD lea edx, [esp+0x10]
    Push(c, c.edx);  // 000462D1 push edx
    CallAt(c, 0x000442A0, 0x000462D7);  // 000462D2 call 0x000442A0
    c.esp = c.esp + 0x10u;  // 000462D7 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 000462DC jz 0x000462E3
        CallAt(c, 0x00048900, 0x000462E3);  // 000462DE call 0x00048900
    }
    c.esp = c.esp + 0x24u;  // 000462E3 add esp, 0x24
    return Ret(c);  // 000462E6 ret
}

// cdGlass_Draw (00048A10): (ecx the draw node) a mesh section drawn with the glass shader: blend and cull states, its textures, the first light and the view rotation as constants, the fog colour by the distance, and the section drawn (nglDrawMeshSection)
void cdGlass_Draw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00048A10 push ebp
    c.ebp = c.esp;  // 00048A11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00048A13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x174u;  // 00048A16 sub esp, 0x174
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 00048A1C mov al, byte ptr [0x00902F58]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 00048A23 push ebx
    Push(c, c.esi);  // 00048A24 push esi
    Push(c, c.edi);  // 00048A25 push edi
    c.ebx = c.ecx;  // 00048A26 mov ebx, ecx
    if (ua != 0) {  // 00048A28 jz 0x00048A3D
        c.edx = 0u;  // 00048A2A xor edx, edx
        c.ecx = 0x40300u;  // 00048A2C mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00048A36);  // 00048A31 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x0u));  // 00048A36 mov byte ptr [0x00902F58], 0x00
    }
    if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 00048A44 jz 0x00048A5C
        c.edx = 0x1u;  // 00048A46 mov edx, 0x01
        c.ecx = 0x40304u;  // 00048A4B mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00048A55);  // 00048A50 call 0x003E89F0
        W8(0x902F64u, uint8_t(0x1u));  // 00048A55 mov byte ptr [0x00902F64], 0x01
    }
    c.eax = R32(0x902F78u);  // 00048A5C mov eax, [0x00902F78]
    c.esi = 0x8006u;  // 00048A61 mov esi, 0x8006
    if (c.eax != c.esi) {  // 00048A68 jz 0x00048A7C
        c.edx = c.esi;  // 00048A6A mov edx, esi
        c.ecx = 0x40350u;  // 00048A6C mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x00048A76);  // 00048A71 call 0x003E89F0
        W32(0x902F78u, c.esi);  // 00048A76 mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 00048A7C mov eax, [0x00902F68]
    c.edi = 0x1u;  // 00048A81 mov edi, 0x01
    if (c.eax != c.edi) {  // 00048A88 jz 0x00048A9C
        c.edx = c.edi;  // 00048A8A mov edx, edi
        c.ecx = 0x40344u;  // 00048A8C mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x00048A96);  // 00048A91 call 0x003E89F0
        W32(0x902F68u, c.edi);  // 00048A96 mov [0x00902F68], edi
    }
    c.eax = R32(0x902F6Cu);  // 00048A9C mov eax, [0x00902F6C]
    c.esi = 0x303u;  // 00048AA1 mov esi, 0x303
    if (c.eax != c.esi) {  // 00048AA8 jz 0x00048ABC
        c.edx = c.esi;  // 00048AAA mov edx, esi
        c.ecx = 0x40348u;  // 00048AAC mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x00048AB6);  // 00048AB1 call 0x003E89F0
        W32(0x902F6Cu, c.esi);  // 00048AB6 mov [0x00902F6C], esi
    }
    c.eax = R32(c.ebx + 0x14u);  // 00048ABC mov eax, [ebx+0x14]
    c.edx = R32(c.eax + 0x28u);  // 00048ABF mov edx, [eax+0x28]
    c.eax = R32(0x902FACu);  // 00048AC2 mov eax, [0x00902FAC]
    c.ecx = 0u;  // 00048AC7 xor ecx, ecx
    SetLow8(c.ecx, (c.edx == 0x2u) ? 1u : 0u);  // 00048ACC setz cl
    c.ecx = c.ecx - 1u;  // 00048ACF dec ecx
    c.ecx = c.ecx & 0x900u;  // 00048AD0 and ecx, 0x900
    c.esi = c.ecx;  // 00048AD6 mov esi, ecx
    if (c.eax != c.esi) {  // 00048ADA jz 0x00048AE8
        Push(c, c.esi);  // 00048ADC push esi
        CallAt(c, 0x003E80F0, 0x00048AE2);  // 00048ADD call 0x003E80F0
        W32(0x902FACu, c.esi);  // 00048AE2 mov [0x00902FAC], esi
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00048AE8 or eax, 0xFFFFFFFF
    W32(0x902FF4u, c.eax);  // 00048AEB mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00048AF0 mov [0x00902FF8], eax
    W32(0x902FF0u, 0x9u);  // 00048AF5 mov dword ptr [0x00902FF0], 0x09
    c.ecx = R32(c.ebx + 0x14u);  // 00048AFF mov ecx, [ebx+0x14]
    c.eax = R32(c.ecx + 0x30u);  // 00048B02 mov eax, [ecx+0x30]
    c.ecx = R32(c.ecx + 0x1Cu);  // 00048B05 mov ecx, [ecx+0x1C]
    c.esi = c.eax;  // 00048B08 mov esi, eax
    c.eax = c.eax >> 1u;  // 00048B0A shr eax, 0x01
    c.eax = c.eax & c.edi;  // 00048B0C and eax, edi
    Push(c, 0x3u);  // 00048B0E push 0x03
    c.esi = c.esi & c.edi;  // 00048B10 and esi, edi
    if (c.ecx == 0) c.ecx = R32(0x902700u);  // 00048B14 cmovz ecx, [0x00902700]
    Push(c, 0x2u);  // 00048B1B push 0x02
    Push(c, c.ecx);  // 00048B1D push ecx
    Push(c, 0x0u);  // 00048B1E push 0x00
    c.edi = c.eax;  // 00048B20 mov edi, eax
    CallAt(c, 0x0006A760, 0x00048B27);  // 00048B22 call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00048B27 mov eax, [0x003F8320]
    c.ecx = 0x1u;  // 00048B2C mov ecx, 0x01
    c.eax = c.eax | c.ecx;  // 00048B31 or eax, ecx
    W32(0x3F5C68u, c.ecx);  // 00048B33 mov [0x003F5C68], ecx
    W32(0x3F8320u, c.eax);  // 00048B39 mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.ecx);  // 00048B3E mov [0x003F5C6C], ecx
    c.edx = R32(c.ebx + 0x14u);  // 00048B44 mov edx, [ebx+0x14]
    c.eax = R32(c.edx + 0x24u);  // 00048B47 mov eax, [edx+0x24]
    c.esp = c.esp + 0x10u;  // 00048B4A add esp, 0x10
    if (c.eax != 0) {  // 00048B4F jz 0x00048B7D
        Push(c, 0x3u);  // 00048B51 push 0x03
        Push(c, 0x2u);  // 00048B53 push 0x02
        Push(c, c.eax);  // 00048B55 push eax
        Push(c, c.ecx);  // 00048B56 push ecx
        CallAt(c, 0x0006A760, 0x00048B5C);  // 00048B57 call 0x0006A760
        c.ecx = R32(0x3F8320u);  // 00048B5C mov ecx, [0x003F8320]
        c.esp = c.esp + 0x10u;  // 00048B62 add esp, 0x10
        c.eax = 0x1u;  // 00048B65 mov eax, 0x01
        c.ecx = c.ecx | 0x2u;  // 00048B6A or ecx, 0x02
        W32(0x3F5CE8u, c.eax);  // 00048B6D mov [0x003F5CE8], eax
        W32(0x3F8320u, c.ecx);  // 00048B72 mov [0x003F8320], ecx
        W32(0x3F5CECu, c.eax);  // 00048B78 mov [0x003F5CEC], eax
    }
    c.eax = c.edi + c.esi * 2;  // 00048B7D lea eax, [edi+esi*2]
    c.ecx = c.eax * 8 + 0x901FD8u;  // 00048B80 lea ecx, [eax*8+0x901FD8]
    Push(c, c.ecx);  // 00048B87 push ecx
    CallAt(c, 0x000760C0, 0x00048B8D);  // 00048B88 call 0x000760C0
    c.edx = c.edi * 4 + 0x901FD0u;  // 00048B8D lea edx, [edi*4+0x901FD0]
    Push(c, c.edx);  // 00048B94 push edx
    CallAt(c, 0x000760A0, 0x00048B9A);  // 00048B95 call 0x000760A0
    c.eax = R32(c.ebx + 0xCu);  // 00048B9A mov eax, [ebx+0x0C]
    Push(c, c.eax);  // 00048B9D push eax
    CallAt(c, 0x0006FE00, 0x00048BA3);  // 00048B9E call 0x0006FE00
    c.esp = c.esp + 0xCu;  // 00048BA3 add esp, 0x0C
    if (c.esi != 0) {  // 00048BA8 jz 0x00048BB8
        c.ecx = R32(c.ebx + 0xCu);  // 00048BAA mov ecx, [ebx+0x0C]
        Push(c, c.ecx);  // 00048BAD push ecx
        Push(c, 0xFFFFFFB1u);  // 00048BAE push 0xFFFFFFB1
        CallAt(c, 0x000765C0, 0x00048BB5);  // 00048BB0 call 0x000765C0
        c.esp = c.esp + 0x8u;  // 00048BB5 add esp, 0x08
    }
    c.eax = R32(c.ebx + 0xCu);  // 00048BB8 mov eax, [ebx+0x0C]
    c.esi = c.eax + 0x40u;  // 00048BBB lea esi, [eax+0x40]
    c.ecx = 0x10u;  // 00048BBE mov ecx, 0x10
    c.edi = c.esp + 0x70u;  // 00048BC3 lea edi, [esp+0x70]
    c.edx = c.esp + 0x120u;  // 00048BC7 lea edx, [esp+0x120]
    x86_rep_movs(c, kernel::g_base, 4);  // 00048BCE rep movsd
    Push(c, c.edx);  // 00048BD0 push edx
    c.ecx = c.eax;  // 00048BD1 mov ecx, eax
    CallAt(c, 0x00049280, 0x00048BD8);  // 00048BD3 call 0x00049280
    c.ecx = c.eax + 0x10u;  // 00048BD8 lea ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 00048BDB mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 00048BDD mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 00048BE1 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00048BE4 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00048BE8 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00048BEB mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00048BEE mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 00048BF2 mov [esp+0x3C], ecx
    c.xmm[1] = M128(0x7B47C0u);  // 00048BF6 movaps xmm1, [0x007B47C0]
    c.edx = c.eax + 0x20u;  // 00048BFD lea edx, [eax+0x20]
    c.ecx = R32(c.edx);  // 00048C00 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 00048C02 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00048C06 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00048C09 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00048C0D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00048C10 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 00048C13 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00048C17 mov [esp+0x2C], edx
    c.ecx = c.eax + 0x30u;  // 00048C1B lea ecx, [eax+0x30]
    c.edx = R32(c.ecx);  // 00048C1E mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 00048C20 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 00048C24 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00048C27 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 00048C2B mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00048C2E mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 00048C31 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 00048C35 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00048C37 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00048C3B mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00048C3E mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 00048C42 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00048C45 mov eax, [eax+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 00048C48 mov [esp+0x44], ecx
    c.ecx = R32(c.ebx + 0xCu);  // 00048C4C mov ecx, [ebx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 00048C4F mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 00048C53 mov [esp+0x4C], eax
    c.xmm[0] = M128(c.esp + 0x40u);  // 00048C57 movaps xmm0, [esp+0x40]
    c.xmm[2] = c.xmm[0];  // 00048C5C movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00048C5F shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00048C63 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0xB0u) = c.xmm[0];  // 00048C67 movaps [esp+0xB0], xmm0
    c.xmm[0] = M128(c.esp + 0x30u);  // 00048C6F movaps xmm0, [esp+0x30]
    c.xmm[2] = c.xmm[0];  // 00048C74 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00048C77 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00048C7B shufps xmm0, xmm2, 0x84
    M128(c.esp + 0xC0u) = c.xmm[0];  // 00048C7F movaps [esp+0xC0], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 00048C87 movaps xmm0, [esp+0x20]
    c.xmm[2] = c.xmm[0];  // 00048C8C movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00048C8F shufps xmm2, xmm1, 0x0A
    c.xmm[1] = M128(0x7B47D0u);  // 00048C93 movaps xmm1, [0x007B47D0]
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00048C9A shufps xmm0, xmm2, 0x84
    M128(c.esp + 0xD0u) = c.xmm[0];  // 00048C9E movaps [esp+0xD0], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00048CA6 movaps xmm0, [esp+0x10]
    c.ecx = c.ecx + 0x30u;  // 00048CAB add ecx, 0x30
    c.xmm[2] = c.xmm[0];  // 00048CAE movaps xmm2, xmm0
    Push(c, c.ecx);  // 00048CB1 push ecx
    c.edx = c.esp + 0x164u;  // 00048CB2 lea edx, [esp+0x164]
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00048CB9 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00048CBD shufps xmm0, xmm2, 0x84
    Push(c, c.edx);  // 00048CC1 push edx
    M128(c.esp + 0xE8u) = c.xmm[0];  // 00048CC2 movaps [esp+0xE8], xmm0
    CallAt(c, 0x00070160, 0x00048CCF);  // 00048CCA call 0x00070160
    c.ecx = R32(c.ebx + 0xCu);  // 00048CCF mov ecx, [ebx+0x0C]
    c.esi = c.eax;  // 00048CD2 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00048CD4 add esp, 0x08
    c.eax = c.esp + 0x120u;  // 00048CD7 lea eax, [esp+0x120]
    Push(c, c.eax);  // 00048CDE push eax
    CallAt(c, 0x00049750, 0x00048CE4);  // 00048CDF call 0x00049750
    c.ecx = c.eax;  // 00048CE4 mov ecx, eax
    c.edx = R32(c.ecx);  // 00048CE6 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 00048CE8 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 00048CEC mov edx, [ecx+0x04]
    c.xmm[0] = M128(c.esi);  // 00048CEF movaps xmm0, [esi]
    W32(c.esp + 0x34u, c.edx);  // 00048CF2 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00048CF6 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00048CF9 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00048CFC mov [esp+0x38], edx
    c.edx = c.eax + 0x10u;  // 00048D00 lea edx, [eax+0x10]
    W32(c.esp + 0x3Cu, c.ecx);  // 00048D03 mov [esp+0x3C], ecx
    c.ecx = R32(c.edx);  // 00048D07 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 00048D09 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00048D0D mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00048D10 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00048D14 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00048D17 mov edx, [edx+0x0C]
    c.eax = c.eax + 0x20u;  // 00048D1A add eax, 0x20
    W32(c.esp + 0x28u, c.ecx);  // 00048D1D mov [esp+0x28], ecx
    c.ecx = R32(c.eax);  // 00048D21 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00048D23 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 00048D27 mov edx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x20u);  // 00048D2A movaps xmm3, [esp+0x20]
    W32(c.esp + 0x10u, c.ecx);  // 00048D2F mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00048D33 mov ecx, [eax+0x08]
    c.xmm[1] = c.xmm[0];  // 00048D36 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00048D39 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x14u, c.edx);  // 00048D3D mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 00048D41 mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 00048D44 mov [esp+0x18], ecx
    c.ecx = R32(c.ebx + 0xCu);  // 00048D48 mov ecx, [ebx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 00048D4B mov [esp+0x1C], edx
    c.xmm[2] = M128(c.esp + 0x10u);  // 00048D4F movaps xmm2, [esp+0x10]
    MulPs(c.xmm[2], c.xmm[1]);  // 00048D54 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00048D57 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00048D5A shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[1]);  // 00048D5E mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00048D61 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00048D64 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x30u);  // 00048D68 movaps xmm0, [esp+0x30]
    MulPs(c.xmm[0], c.xmm[1]);  // 00048D6D mulps xmm0, xmm1
    c.xmm[1] = M128(0x7B47C0u);  // 00048D70 movaps xmm1, [0x007B47C0]
    AddPs(c.xmm[0], c.xmm[3]);  // 00048D77 addps xmm0, xmm3
    AddPs(c.xmm[0], c.xmm[2]);  // 00048D7A addps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 00048D7D movaps xmm2, xmm0
    c.eax = c.esp + 0x120u;  // 00048D80 lea eax, [esp+0x120]
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00048D87 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00048D8B shufps xmm0, xmm2, 0x84
    Push(c, c.eax);  // 00048D8F push eax
    M128(c.esp + 0xF4u) = c.xmm[0];  // 00048D90 movaps [esp+0xF4], xmm0
    CallAt(c, 0x00049750, 0x00048D9D);  // 00048D98 call 0x00049750
    c.ecx = c.eax;  // 00048D9D mov ecx, eax
    c.edx = R32(c.ecx);  // 00048D9F mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 00048DA1 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 00048DA5 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00048DA8 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00048DAC mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00048DAF mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00048DB2 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 00048DB6 mov [esp+0x3C], ecx
    c.edx = c.eax + 0x10u;  // 00048DBA lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00048DBD mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 00048DBF mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00048DC3 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00048DC6 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00048DCA mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00048DCD mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 00048DD0 mov [esp+0x28], ecx
    c.ecx = c.eax + 0x20u;  // 00048DD4 lea ecx, [eax+0x20]
    W32(c.esp + 0x2Cu, c.edx);  // 00048DD7 mov [esp+0x2C], edx
    c.edx = R32(c.ecx);  // 00048DDB mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 00048DDD mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 00048DE1 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00048DE4 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 00048DE8 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00048DEB mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x30u;  // 00048DEE add eax, 0x30
    W32(c.esp + 0x18u, c.edx);  // 00048DF1 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 00048DF5 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00048DF7 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00048DFB mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00048DFE mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 00048E02 mov edx, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 00048E05 mov [esp+0x44], ecx
    c.ecx = R32(0x90259Cu);  // 00048E09 mov ecx, [0x0090259C]
    c.xmm[0] = M128(c.ecx + 0x250u);  // 00048E0F movaps xmm0, [ecx+0x250]
    c.xmm[2] = M128(c.esp + 0x10u);  // 00048E16 movaps xmm2, [esp+0x10]
    c.eax = R32(c.eax + 0xCu);  // 00048E1B mov eax, [eax+0x0C]
    c.xmm[3] = M128(c.esp + 0x20u);  // 00048E1E movaps xmm3, [esp+0x20]
    c.xmm[1] = c.xmm[0];  // 00048E23 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00048E26 shufps xmm1, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 00048E2A mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00048E2D movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00048E30 shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[1]);  // 00048E34 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00048E37 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00048E3A shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x30u);  // 00048E3E movaps xmm0, [esp+0x30]
    MulPs(c.xmm[0], c.xmm[1]);  // 00048E43 mulps xmm0, xmm1
    W32(c.esp + 0x48u, c.edx);  // 00048E46 mov [esp+0x48], edx
    c.edx = R32(c.ebx + 0x14u);  // 00048E4A mov edx, [ebx+0x14]
    W32(c.esp + 0x4Cu, c.eax);  // 00048E4D mov [esp+0x4C], eax
    c.xmm[1] = M128(c.esp + 0x40u);  // 00048E51 movaps xmm1, [esp+0x40]
    AddPs(c.xmm[1], c.xmm[0]);  // 00048E56 addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00048E59 movaps xmm0, xmm1
    c.xmm[1] = M128(0x7B47D0u);  // 00048E5C movaps xmm1, [0x007B47D0]
    AddPs(c.xmm[0], c.xmm[3]);  // 00048E63 addps xmm0, xmm3
    AddPs(c.xmm[0], c.xmm[2]);  // 00048E66 addps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 00048E69 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00048E6C shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00048E70 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x100u) = c.xmm[0];  // 00048E74 movaps [esp+0x100], xmm0
    LoadSS(c, 0, R32(c.edx + 0x2Cu));  // 00048E7C movss xmm0, dword ptr [edx+0x2C]
    Push(c, 0x2Cu);  // 00048E81 push 0x2C
    c.edx = c.esp + 0x74u;  // 00048E83 lea edx, [esp+0x74]
    c.ecx = 0x6u;  // 00048E87 mov ecx, 0x06
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 00048E8C movss [esp+0x114], xmm0
    CallAt(c, 0x003E7490, 0x00048E9A);  // 00048E95 call 0x003E7490
    c.xmm[0] = X86Xmm{};  // 00048E9A xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00048E9D movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00048EA3 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00048EA9 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00048EAF movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00048EB5 movaps xmm0, [esp+0x10]
    Push(c, 0x2u);  // 00048EBA push 0x02
    M128(c.esp + 0x54u) = c.xmm[0];  // 00048EBC movaps [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00048EC1 movss xmm0, dword ptr [0x0083EB24]
    c.eax = c.esp + 0x54u;  // 00048EC9 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00048ECD push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00048ECE movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00048ED4 movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00048EDA movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00048EE0 movss [esp+0x18], xmm0
    c.xmm[0] = M128(c.esp + 0x18u);  // 00048EE6 movaps xmm0, [esp+0x18]
    Push(c, 0x0u);  // 00048EEB push 0x00
    M128(c.esp + 0x6Cu) = c.xmm[0];  // 00048EED movaps [esp+0x6C], xmm0
    CallAt(c, 0x003E7A50, 0x00048EF7);  // 00048EF2 call 0x003E7A50
    c.eax = R32(0x90259Cu);  // 00048EF7 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 00048EFC mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 00048F02 mov edx, [eax+0x390]
    Push(c, c.ecx);  // 00048F08 push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 00048F09 mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 00048F0F push edx
    c.edx = R32(c.eax + 0x388u);  // 00048F10 mov edx, [eax+0x388]
    c.eax = R32(c.ebx + 0xCu);  // 00048F16 mov eax, [ebx+0x0C]
    Push(c, c.ecx);  // 00048F19 push ecx
    Push(c, c.edx);  // 00048F1A push edx
    Push(c, c.eax);  // 00048F1B push eax
    Push(c, 0xFFFFFFB9u);  // 00048F1C push 0xFFFFFFB9
    CallAt(c, 0x000776F0, 0x00048F23);  // 00048F1E call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 00048F23 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 00048F29 movss xmm0, dword ptr [0x0083EB8C]
    c.xmm[1] = M128(c.ecx + 0x3A0u);  // 00048F31 movaps xmm1, [ecx+0x3A0]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00048F38 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 00048F3C mulps xmm1, xmm0
    M128(c.esp + 0x28u) = c.xmm[1];  // 00048F3F movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 00048F44 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00048F48 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x00048F50);  // 00048F4B call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 00048F50 fld [esp+0x10]
    c.esi = c.eax;  // 00048F54 mov esi, eax
    c.esi = c.esi << 8u;  // 00048F56 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00048F5E);  // 00048F59 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 00048F5E or esi, eax
    c.esi = c.esi << 8u;  // 00048F60 shl esi, 0x08
    x87_push(c, double(F(c.esp + 0x14u)));  // 00048F63 fld [esp+0x14]
    CallAt(c, 0x001F0BF4, 0x00048F6C);  // 00048F67 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 00048F6C fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 00048F70 or esi, eax
    c.esi = c.esi << 8u;  // 00048F72 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00048F7A);  // 00048F75 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 00048F7A or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 00048F82 jz 0x00048F90
        Push(c, c.esi);  // 00048F84 push esi
        CallAt(c, 0x003E8090, 0x00048F8A);  // 00048F85 call 0x003E8090
        W32(0x902F94u, c.esi);  // 00048F8A mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 00048F97 jz 0x00048FB4
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 00048F99 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x1u);  // 00048FA3 mov dword ptr [0x003F8498], 0x01
        W8(0x902F93u, uint8_t(0x1u));  // 00048FAD mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.ebx + 0x10u);  // 00048FB4 mov edx, [ebx+0x10]
    Push(c, c.edx);  // 00048FB7 push edx
    CallAt(c, 0x00078890, 0x00048FBD);  // 00048FB8 call 0x00078890
    c.esp = c.esp + 0x4u;  // 00048FBD add esp, 0x04
    c.edi = Pop(c);  // 00048FC0 pop edi
    c.esi = Pop(c);  // 00048FC1 pop esi
    c.ebx = Pop(c);  // 00048FC2 pop ebx
    c.esp = c.ebp;  // 00048FC3 mov esp, ebp
    c.ebp = Pop(c);  // 00048FC5 pop ebp
    return Ret(c);  // 00048FC6 ret
}

// cdSimpleAlpha_Draw (00049E40): (ecx the draw node) a mesh section drawn with the alpha shader: the colour with its pulse (cdSimpleAlpha_PulseColor), the lights, the blend mode by the material's flags, the fog, the shader pair, and the section drawn, twice when both sides are wanted
void cdSimpleAlpha_Draw(X86Context& c) {
    bool f_4A43C = false;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00049E40 push ebp
    c.ebp = c.esp;  // 00049E41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00049E43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 00049E46 sub esp, 0x124
    LoadSS(c, 0, R32(0x901E90u));  // 00049E4C movss xmm0, dword ptr [0x00901E90]
    Push(c, c.ebx);  // 00049E54 push ebx
    Push(c, c.esi);  // 00049E55 push esi
    c.ebx = c.ecx;  // 00049E56 mov ebx, ecx
    Push(c, c.edi);  // 00049E58 push edi
    W32(c.esp + 0x44u, c.ebx);  // 00049E59 mov [esp+0x44], ebx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00049E5D movss [esp+0x10], xmm0
    c.esi = c.esp + 0xA0u;  // 00049E63 lea esi, [esp+0xA0]
    c.edi = 0x2u;  // 00049E6A mov edi, 0x02
loc_00049E70:
    Push(c, 0x1B920u);  // 00049E70 push 0x1B920
    Push(c, 0x4u);  // 00049E75 push 0x04
    Push(c, 0x10u);  // 00049E77 push 0x10
    Push(c, c.esi);  // 00049E79 push esi
    CallAt(c, 0x00011240, 0x00049E7F);  // 00049E7A call 0x00011240
    c.esi = c.esi + 0x40u;  // 00049E7F add esi, 0x40
    c.edi = c.edi - 1u;  // 00049E82 dec edi
    if (c.edi != 0) goto loc_00049E70;  // 00049E83 jnz 0x00049E70
    c.eax = R32(c.ebx + 0xCu);  // 00049E85 mov eax, [ebx+0x0C]
    Push(c, c.eax);  // 00049E88 push eax
    CallAt(c, 0x0006FE00, 0x00049E8E);  // 00049E89 call 0x0006FE00
    c.eax = R32(c.ebx + 0xCu);  // 00049E8E mov eax, [ebx+0x0C]
    c.ecx = c.esp + 0xE4u;  // 00049E91 lea ecx, [esp+0xE4]
    Push(c, c.ecx);  // 00049E98 push ecx
    c.edx = c.esp + 0xA8u;  // 00049E99 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 00049EA0 push edx
    Push(c, c.eax);  // 00049EA1 push eax
    CallAt(c, 0x00070200, 0x00049EA7);  // 00049EA2 call 0x00070200
    c.esi = R32(c.ebx + 0xCu);  // 00049EA7 mov esi, [ebx+0x0C]
    LoadSS(c, 7, R32(0x7B4C68u));  // 00049EAA movss xmm7, dword ptr [0x007B4C68]
    c.eax = R32(0x89AFF0u);  // 00049EB2 mov eax, [0x0089AFF0]
    c.esi = c.esi + 0x40u;  // 00049EB7 add esi, 0x40
    c.esp = c.esp + 0x10u;  // 00049EBA add esp, 0x10
    ua = c.eax;
    c.ecx = 0x10u;  // 00049EBF mov ecx, 0x10
    c.edi = c.esp + 0x60u;  // 00049EC4 lea edi, [esp+0x60]
    c.xmm[0].u[0] = c.xmm[7].u[0];  // 00049EC8 movss xmm0, xmm7
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00049ECC shufps xmm0, xmm0, 0x00
    x86_rep_movs(c, kernel::g_base, 4);  // 00049ED0 rep movsd
    M128(c.esp + 0x20u) = c.xmm[0];  // 00049ED2 movaps [esp+0x20], xmm0
    if (ua == 0) goto loc_0004A065;  // 00049ED7 jz 0x0004A065
    c.esi = R32(0x89B000u);  // 00049EDD mov esi, [0x0089B000]
    c.ecx = R32(0x89AFFCu);  // 00049EE3 mov ecx, [0x0089AFFC]
    c.ebx = R32(0x89AFF8u);  // 00049EE9 mov ebx, [0x0089AFF8]
    c.eax = c.esi + c.esi * 1;  // 00049EEF lea eax, [esi+esi*1]
    c.eax = c.eax | c.ecx;  // 00049EF2 or eax, ecx
    c.ecx = 0u;  // 00049EF4 xor ecx, ecx
    SetLow8(c.ecx, (c.ebx != 0) ? 1u : 0u);  // 00049EF8 setnz cl
    W32(c.esp + 0x3Cu, c.eax);  // 00049EFB mov [esp+0x3C], eax
    c.ecx = c.ecx - 1u;  // 00049EFF dec ecx
    c.ecx = c.ecx & 0x2u;  // 00049F00 and ecx, 0x02
    W32(c.esp + 0x18u, c.ecx);  // 00049F03 mov [esp+0x18], ecx
    c.ecx = R32(0x89AFF4u);  // 00049F07 mov ecx, [0x0089AFF4]
    if (int32_t(c.ecx) >= int32_t(0x28u)) {  // 00049F10 jl 0x00049F1D
        c.ecx = 0x1Eu;  // 00049F12 mov ecx, 0x1E
        W32(0x89AFF4u, c.ecx);  // 00049F17 mov [0x0089AFF4], ecx
    }
    c.xmm[1] = X86Xmm{};  // 00049F1D xorps xmm1, xmm1
    c.eax = 0x66666667u;  // 00049F20 mov eax, 0x66666667
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00049F25 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00049F27 sar edx, 0x02
    c.eax = c.edx;  // 00049F2A mov eax, edx
    c.eax = c.eax >> 31u;  // 00049F2C shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 00049F2F add eax, edx
    ua = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 00049F33 mov [esp+0x14], eax
    if (ua == 0) goto loc_00049FC0;  // 00049F37 jz 0x00049FC0
    LoadSS(c, 0, R32(0x89B008u));  // 00049F3D movss xmm0, dword ptr [0x0089B008]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 3, R32(0x7B4C64u));  // 00049F48 movss xmm3, dword ptr [0x007B4C64]
    if (fa > fb) {  // 00049F50 jbe 0x00049F57
        c.xmm[4] = c.xmm[1];  // 00049F52 movaps xmm4, xmm1
        goto loc_00049F62;  // 00049F55 jmp 0x00049F62
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.xmm[4] = c.xmm[3];  // 00049F5A movaps xmm4, xmm3
    if (fa > fb) goto loc_00049F62;  // 00049F5D jnbe 0x00049F62
    c.xmm[4] = c.xmm[0];  // 00049F5F movaps xmm4, xmm0
loc_00049F62:
    LoadSS(c, 2, R32(0x89B00Cu));  // 00049F62 movss xmm2, dword ptr [0x0089B00C]
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    W32(0x89B008u, c.xmm[4].u[0]);  // 00049F6D movss [0x0089B008], xmm4
    if (fa > fb) {  // 00049F75 jbe 0x00049F7C
        c.xmm[2] = c.xmm[1];  // 00049F77 movaps xmm2, xmm1
        goto loc_00049F84;  // 00049F7A jmp 0x00049F84
    }
    if (!(c.xmm[2].f[0] > c.xmm[3].f[0])) goto loc_00049F84;  // 00049F7F jbe 0x00049F84
    c.xmm[2] = c.xmm[3];  // 00049F81 movaps xmm2, xmm3
loc_00049F84:
    LoadSS(c, 0, R32(0x89B010u));  // 00049F84 movss xmm0, dword ptr [0x0089B010]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(0x89B00Cu, c.xmm[2].u[0]);  // 00049F8F movss [0x0089B00C], xmm2
    if (fa > fb) {  // 00049F97 jbe 0x00049F9E
        c.xmm[0] = c.xmm[1];  // 00049F99 movaps xmm0, xmm1
        goto loc_00049FA6;  // 00049F9C jmp 0x00049FA6
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_00049FA6;  // 00049FA1 jbe 0x00049FA6
    c.xmm[0] = c.xmm[3];  // 00049FA3 movaps xmm0, xmm3
loc_00049FA6:
    W32(0x89B010u, c.xmm[0].u[0]);  // 00049FA6 movss [0x0089B010], xmm0
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 00049FAE movss [esp+0x20], xmm4
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 00049FB4 movss [esp+0x24], xmm2
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00049FBA movss [esp+0x28], xmm0
loc_00049FC0:
    LoadSS(c, 0, R32(0x89B014u));  // 00049FC0 movss xmm0, dword ptr [0x0089B014]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00049FCB jbe 0x00049FD2
        c.xmm[0] = c.xmm[1];  // 00049FCD movaps xmm0, xmm1
        goto loc_00049FDA;  // 00049FD0 jmp 0x00049FDA
    }
    if (!(c.xmm[0].f[0] > c.xmm[7].f[0])) goto loc_00049FDA;  // 00049FD5 jbe 0x00049FDA
    c.xmm[0] = c.xmm[7];  // 00049FD7 movaps xmm0, xmm7
loc_00049FDA:
    c.eax = R32(0x89B004u);  // 00049FDA mov eax, [0x0089B004]
    ua = c.eax;
    W32(0x89B014u, c.xmm[0].u[0]);  // 00049FE1 movss [0x0089B014], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00049FE9 movss [esp+0x2C], xmm0
    if (ua != 0) {  // 00049FEF jz 0x0004A048
        CallAt(c, 0x00049C30, 0x00049FF6);  // 00049FF1 call 0x00049C30
        c.edx = R32(c.esp + 0x10u);  // 00049FF6 mov edx, [esp+0x10]
        c.eax = R32(0x89B02Cu);  // 00049FFA mov eax, [0x0089B02C]
        c.ecx = R32(0x89B028u);  // 00049FFF mov ecx, [0x0089B028]
        LoadSS(c, 1, R32(0x89B01Cu));  // 0004A005 movss xmm1, dword ptr [0x0089B01C]
        Push(c, c.edx);  // 0004A00D push edx
        c.edx = R32(0x89B024u);  // 0004A00E mov edx, [0x0089B024]
        Push(c, c.eax);  // 0004A014 push eax
        c.eax = R32(0x89B020u);  // 0004A015 mov eax, [0x0089B020]
        Push(c, c.ecx);  // 0004A01A push ecx
        Push(c, c.edx);  // 0004A01B push edx
        Push(c, c.eax);  // 0004A01C push eax
        c.ecx = c.esp + 0x34u;  // 0004A01D lea ecx, [esp+0x34]
        c.eax = c.esp + 0x64u;  // 0004A021 lea eax, [esp+0x64]
        CallAt(c, 0x00049CD0, 0x0004A02A);  // 0004A025 call 0x00049CD0
        c.ecx = R32(c.eax);  // 0004A02A mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0004A02C mov edx, [eax+0x04]
        W32(c.esp + 0x34u, c.ecx);  // 0004A02F mov [esp+0x34], ecx
        c.ecx = R32(c.eax + 0x8u);  // 0004A033 mov ecx, [eax+0x08]
        W32(c.esp + 0x38u, c.edx);  // 0004A036 mov [esp+0x38], edx
        c.edx = R32(c.eax + 0xCu);  // 0004A03A mov edx, [eax+0x0C]
        c.esp = c.esp + 0x14u;  // 0004A03D add esp, 0x14
        W32(c.esp + 0x28u, c.ecx);  // 0004A040 mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 0004A044 mov [esp+0x2C], edx
    }
    LoadSS(c, 0, R32(0x89B018u));  // 0004A048 movss xmm0, dword ptr [0x0089B018]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB8Cu));  // 0004A050 mulss xmm0, [0x0083EB8C]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0004A058 cvttss2si eax, xmm0
    W32(c.esp + 0x10u, c.eax);  // 0004A05C mov [esp+0x10], eax
    goto loc_0004A1C2;  // 0004A060 jmp 0x0004A1C2
loc_0004A065:
    c.eax = R32(c.ebx + 0x14u);  // 0004A065 mov eax, [ebx+0x14]
    c.ecx = R32(c.eax + 0x28u);  // 0004A068 mov ecx, [eax+0x28]
    ua = (c.ecx & 0xFF); ub = 0x2u;
    c.edx = R32(c.eax + 0x24u);  // 0004A06E mov edx, [eax+0x24]
    c.eax = R32(c.eax + 0x20u);  // 0004A071 mov eax, [eax+0x20]
    W32(c.esp + 0x3Cu, c.ecx);  // 0004A074 mov [esp+0x3C], ecx
    W32(c.esp + 0x14u, c.edx);  // 0004A078 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 0004A07C mov [esp+0x18], eax
    if ((ua & ub) != 0) {  // 0004A080 jz 0x0004A0A6
        c.eax = R32(c.ebx + 0x14u);  // 0004A082 mov eax, [ebx+0x14]
        LoadSS(c, 0, R32(c.eax + 0x2Cu));  // 0004A085 movss xmm0, dword ptr [eax+0x2C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0004A08A movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.eax + 0x30u));  // 0004A090 movss xmm0, dword ptr [eax+0x30]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0004A095 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.eax + 0x34u));  // 0004A09B movss xmm0, dword ptr [eax+0x34]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0004A0A0 movss [esp+0x28], xmm0
    }
    ua = (c.ecx & 0xFF); ub = 0x4u;
    c.edx = R32(c.ebx + 0x14u);  // 0004A0A9 mov edx, [ebx+0x14]
    LoadSS(c, 0, R32(c.edx + 0x38u));  // 0004A0AC movss xmm0, dword ptr [edx+0x38]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0004A0B1 movss [esp+0x2C], xmm0
    if ((ua & ub) == 0) goto loc_0004A1AD;  // 0004A0B7 jz 0x0004A1AD
    c.xmm[0] = X86Xmm{};  // 0004A0BD xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.edx + 0x44u)) {  // 0004A0C4 jbe 0x0004A0CE
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0004A0C6 movss [esp+0x1C], xmm0
        goto loc_0004A0EB;  // 0004A0CC jmp 0x0004A0EB
    }
    LoadSS(c, 1, R32(c.edx + 0x44u));  // 0004A0CE movss xmm1, dword ptr [edx+0x44]
    if (c.xmm[1].f[0] > c.xmm[7].f[0]) {  // 0004A0D6 jbe 0x0004A0E0
        W32(c.esp + 0x1Cu, c.xmm[7].u[0]);  // 0004A0D8 movss [esp+0x1C], xmm7
        goto loc_0004A0EB;  // 0004A0DE jmp 0x0004A0EB
    }
    LoadSS(c, 1, R32(c.edx + 0x44u));  // 0004A0E0 movss xmm1, dword ptr [edx+0x44]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0004A0E5 movss [esp+0x1C], xmm1
loc_0004A0EB:
    if (c.xmm[0].f[0] > F(c.edx + 0x48u)) {  // 0004A0EF jbe 0x0004A0F9
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0004A0F1 movss [esp+0x40], xmm0
        goto loc_0004A116;  // 0004A0F7 jmp 0x0004A116
    }
    LoadSS(c, 1, R32(c.edx + 0x48u));  // 0004A0F9 movss xmm1, dword ptr [edx+0x48]
    if (c.xmm[1].f[0] > c.xmm[7].f[0]) {  // 0004A101 jbe 0x0004A10B
        W32(c.esp + 0x40u, c.xmm[7].u[0]);  // 0004A103 movss [esp+0x40], xmm7
        goto loc_0004A116;  // 0004A109 jmp 0x0004A116
    }
    LoadSS(c, 1, R32(c.edx + 0x48u));  // 0004A10B movss xmm1, dword ptr [edx+0x48]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0004A110 movss [esp+0x40], xmm1
loc_0004A116:
    if (c.xmm[0].f[0] > F(c.edx + 0x4Cu)) {  // 0004A11A jbe 0x0004A124
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0004A11C movss [esp+0x4C], xmm0
        goto loc_0004A141;  // 0004A122 jmp 0x0004A141
    }
    LoadSS(c, 1, R32(c.edx + 0x4Cu));  // 0004A124 movss xmm1, dword ptr [edx+0x4C]
    if (c.xmm[1].f[0] > c.xmm[7].f[0]) {  // 0004A12C jbe 0x0004A136
        W32(c.esp + 0x4Cu, c.xmm[7].u[0]);  // 0004A12E movss [esp+0x4C], xmm7
        goto loc_0004A141;  // 0004A134 jmp 0x0004A141
    }
    LoadSS(c, 1, R32(c.edx + 0x4Cu));  // 0004A136 movss xmm1, dword ptr [edx+0x4C]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0004A13B movss [esp+0x4C], xmm1
loc_0004A141:
    if (!(c.xmm[0].f[0] > F(c.edx + 0x50u))) {  // 0004A145 jnbe 0x0004A15E
        LoadSS(c, 0, R32(c.edx + 0x50u));  // 0004A147 movss xmm0, dword ptr [edx+0x50]
        if (c.xmm[0].f[0] > c.xmm[7].f[0]) {  // 0004A14F jbe 0x0004A159
            W32(c.esp + 0x48u, c.xmm[7].u[0]);  // 0004A151 movss [esp+0x48], xmm7
            goto loc_0004A164;  // 0004A157 jmp 0x0004A164
        }
        LoadSS(c, 0, R32(c.edx + 0x50u));  // 0004A159 movss xmm0, dword ptr [edx+0x50]
    }
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0004A15E movss [esp+0x48], xmm0
loc_0004A164:
    c.ecx = R32(c.esp + 0x10u);  // 0004A164 mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x48u);  // 0004A168 mov eax, [esp+0x48]
    LoadSS(c, 1, R32(c.edx + 0x40u));  // 0004A16C movss xmm1, dword ptr [edx+0x40]
    Push(c, c.ecx);  // 0004A171 push ecx
    c.ecx = R32(c.esp + 0x50u);  // 0004A172 mov ecx, [esp+0x50]
    Push(c, c.eax);  // 0004A176 push eax
    c.eax = R32(c.esp + 0x48u);  // 0004A177 mov eax, [esp+0x48]
    Push(c, c.ecx);  // 0004A17B push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0004A17C mov ecx, [esp+0x28]
    Push(c, c.eax);  // 0004A180 push eax
    Push(c, c.ecx);  // 0004A181 push ecx
    c.ecx = c.esp + 0x34u;  // 0004A182 lea ecx, [esp+0x34]
    c.eax = c.esp + 0x64u;  // 0004A186 lea eax, [esp+0x64]
    CallAt(c, 0x00049CD0, 0x0004A18F);  // 0004A18A call 0x00049CD0
    c.ecx = R32(c.eax);  // 0004A18F mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0004A191 mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0004A195 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0004A198 mov [esp+0x38], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0004A19C mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0004A19F mov eax, [eax+0x0C]
    c.esp = c.esp + 0x14u;  // 0004A1A2 add esp, 0x14
    W32(c.esp + 0x28u, c.ecx);  // 0004A1A5 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.eax);  // 0004A1A9 mov [esp+0x2C], eax
loc_0004A1AD:
    LoadSS(c, 0, R32(c.edx + 0x3Cu));  // 0004A1AD movss xmm0, dword ptr [edx+0x3C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB8Cu));  // 0004A1B2 mulss xmm0, [0x0083EB8C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0004A1BA cvttss2si ecx, xmm0
    W32(c.esp + 0x10u, c.ecx);  // 0004A1BE mov [esp+0x10], ecx
loc_0004A1C2:
    c.ecx = R32(0x902908u);  // 0004A1C2 mov ecx, [0x00902908]
    c.edi = R32(c.esp + 0x44u);  // 0004A1C8 mov edi, [esp+0x44]
    c.ebx = R32(c.edi + 0xCu);  // 0004A1CC mov ebx, [edi+0x0C]
    c.eax = 0x1u;  // 0004A1CF mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0004A1D4 shl eax, cl
    c.ecx = R32(c.ebx + 0x8Cu);  // 0004A1D6 mov ecx, [ebx+0x8C]
    c.esi = R32(c.ecx);  // 0004A1DC mov esi, [ecx]
    c.ecx = R32(c.ecx + 0x4u);  // 0004A1DE mov ecx, [ecx+0x04]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0004A1E1 cdq
    c.esi = c.esi & c.eax;  // 0004A1E2 and esi, eax
    c.ecx = c.ecx & c.edx;  // 0004A1E4 and ecx, edx
    if (c.esi != c.eax) goto loc_0004A260;  // 0004A1E8 jnz 0x0004A260
    if (c.ecx != c.edx) goto loc_0004A260;  // 0004A1EC jnz 0x0004A260
    c.ebx = R32(c.ebx + 0x8Cu);  // 0004A1EE mov ebx, [ebx+0x8C]
    c.esi = R32(c.ebx);  // 0004A1F4 mov esi, [ebx]
    c.ecx = c.eax;  // 0004A1F6 mov ecx, eax
    c.ecx = c.ecx & c.esi;  // 0004A1F8 and ecx, esi
    c.esi = c.edx;  // 0004A1FA mov esi, edx
    c.esi = c.esi & R32(c.ebx + 0x4u);  // 0004A1FC and esi, [ebx+0x04]
    if (c.ecx != c.eax) goto loc_0004A213;  // 0004A201 jnz 0x0004A213
    if (c.esi != c.edx) goto loc_0004A213;  // 0004A205 jnz 0x0004A213
    c.edx = R32(0x902908u);  // 0004A207 mov edx, [0x00902908]
    c.eax = c.ebx + c.edx * 4 + 0x8u;  // 0004A20D lea eax, [ebx+edx*4+0x08]
    goto loc_0004A217;  // 0004A211 jmp 0x0004A217
loc_0004A213:
    c.eax = c.esp + 0x18u;  // 0004A213 lea eax, [esp+0x18]
loc_0004A217:
    c.eax = R32(c.eax);  // 0004A217 mov eax, [eax]
    W32(c.esp + 0x1Cu, c.eax);  // 0004A219 mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0004A21D movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[7].f[0], c.xmm[0].f[0]));  // 0004A226 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0004A23C;  // 0004A22A jp 0x0004A23C
    c.eax = R32(c.esp + 0x14u);  // 0004A22C mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0004A23C;  // 0004A232 jz 0x0004A23C
    W32(c.esp + 0x14u, 0x0u);  // 0004A234 mov dword ptr [esp+0x14], 0x00
loc_0004A23C:
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0004A23C movss [esp+0x5C], xmm0
    W32(c.esp + 0x58u, c.xmm[7].u[0]);  // 0004A242 movss [esp+0x58], xmm7
    W32(c.esp + 0x54u, c.xmm[7].u[0]);  // 0004A248 movss [esp+0x54], xmm7
    W32(c.esp + 0x50u, c.xmm[7].u[0]);  // 0004A24E movss [esp+0x50], xmm7
    c.xmm[1] = M128(c.esp + 0x50u);  // 0004A254 movaps xmm1, [esp+0x50]
    M128(c.esp + 0x20u) = c.xmm[1];  // 0004A259 movaps [esp+0x20], xmm1
    goto loc_0004A265;  // 0004A25E jmp 0x0004A265
loc_0004A260:
    c.xmm[1] = M128(c.esp + 0x20u);  // 0004A260 movaps xmm1, [esp+0x20]
loc_0004A265:
    SetHigh8(c.eax, LahfOf(c.xmm[7].f[0], F(c.esp + 0x2Cu)));  // 0004A26A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0004A285;  // 0004A26E jp 0x0004A285
    c.eax = R32(c.esp + 0x14u);  // 0004A270 mov eax, [esp+0x14]
    if (c.eax != 0) goto loc_0004A285;  // 0004A276 jnz 0x0004A285
    W32(c.esp + 0x3Cu, R32(c.esp + 0x3Cu) & 0xFFFFFFFEu);  // 0004A278 and dword ptr [esp+0x3C], 0xFFFFFFFE
    W32(c.esp + 0x14u, 0x3u);  // 0004A27D mov dword ptr [esp+0x14], 0x03
loc_0004A285:
    LoadSS(c, 0, R32(0x83EB24u));  // 0004A285 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = R32(c.edi + 0x14u);  // 0004A28D mov ecx, [edi+0x14]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0004A290 shufps xmm0, xmm0, 0x00
    Push(c, 0x3u);  // 0004A294 push 0x03
    MulPs(c.xmm[1], c.xmm[0]);  // 0004A296 mulps xmm1, xmm0
    M128(c.esp + 0x124u) = c.xmm[1];  // 0004A299 movaps [esp+0x124], xmm1
    c.edx = R32(c.ecx + 0x1Cu);  // 0004A2A1 mov edx, [ecx+0x1C]
    Push(c, 0x2u);  // 0004A2A4 push 0x02
    Push(c, c.edx);  // 0004A2A6 push edx
    Push(c, 0x0u);  // 0004A2A7 push 0x00
    CallAt(c, 0x0006A760, 0x0004A2AE);  // 0004A2A9 call 0x0006A760
    c.esi = R32(0x3F8320u);  // 0004A2AE mov esi, [0x003F8320]
    c.eax = R32(0x90259Cu);  // 0004A2B4 mov eax, [0x0090259C]
    c.ebx = 0x1u;  // 0004A2B9 mov ebx, 0x01
    W32(0x3F5C68u, c.ebx);  // 0004A2BE mov [0x003F5C68], ebx
    W32(0x3F5C6Cu, c.ebx);  // 0004A2C4 mov [0x003F5C6C], ebx
    c.esi = c.esi | c.ebx;  // 0004A2CA or esi, ebx
    W32(0x3F8320u, c.esi);  // 0004A2CC mov [0x003F8320], esi
    c.ecx = R32(c.eax + 0x394u);  // 0004A2D2 mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 0004A2D8 mov edx, [eax+0x390]
    Push(c, c.ecx);  // 0004A2DE push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 0004A2DF mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 0004A2E5 push edx
    c.edx = R32(c.eax + 0x388u);  // 0004A2E6 mov edx, [eax+0x388]
    c.eax = R32(c.edi + 0xCu);  // 0004A2EC mov eax, [edi+0x0C]
    Push(c, c.ecx);  // 0004A2EF push ecx
    Push(c, c.edx);  // 0004A2F0 push edx
    Push(c, c.eax);  // 0004A2F1 push eax
    Push(c, 0xFFFFFFA6u);  // 0004A2F2 push 0xFFFFFFA6
    CallAt(c, 0x000776F0, 0x0004A2F9);  // 0004A2F4 call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 0004A2F9 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0004A2FF movss xmm0, dword ptr [0x0083EB8C]
    c.xmm[1] = M128(c.ecx + 0x3A0u);  // 0004A307 movaps xmm1, [ecx+0x3A0]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0004A30E shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 0004A312 mulps xmm1, xmm0
    M128(c.esp + 0x78u) = c.xmm[1];  // 0004A315 movaps [esp+0x78], xmm1
    x87_push(c, double(F(c.esp + 0x84u)));  // 0004A31A fld [esp+0x84]
    c.esp = c.esp + 0x28u;  // 0004A321 add esp, 0x28
    CallAt(c, 0x001F0BF4, 0x0004A329);  // 0004A324 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x50u)));  // 0004A329 fld [esp+0x50]
    c.esi = c.eax;  // 0004A32D mov esi, eax
    c.esi = c.esi << 8u;  // 0004A32F shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004A337);  // 0004A332 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x54u)));  // 0004A337 fld [esp+0x54]
    c.esi = c.esi | c.eax;  // 0004A33B or esi, eax
    c.esi = c.esi << 8u;  // 0004A33D shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004A345);  // 0004A340 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x58u)));  // 0004A345 fld [esp+0x58]
    c.esi = c.esi | c.eax;  // 0004A349 or esi, eax
    c.esi = c.esi << 8u;  // 0004A34B shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004A353);  // 0004A34E call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004A353 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0004A35B jz 0x0004A369
        Push(c, c.esi);  // 0004A35D push esi
        CallAt(c, 0x003E8090, 0x0004A363);  // 0004A35E call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004A363 mov [0x00902F94], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F93u)));  // 0004A369 mov al, byte ptr [0x00902F93]
    if ((c.eax & 0xFF) != 0) {  // 0004A370 jz 0x0004A38D
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004A372 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x0u);  // 0004A37C mov dword ptr [0x003F8498], 0x00
        W8(0x902F93u, uint8_t(0x0u));  // 0004A386 mov byte ptr [0x00902F93], 0x00
    }
    c.edi = R32(c.esp + 0x18u);  // 0004A38D mov edi, [esp+0x18]
    c.eax = R32(0x902FACu);  // 0004A391 mov eax, [0x00902FAC]
    c.edx = 0u;  // 0004A396 xor edx, edx
    SetLow8(c.edx, (c.edi == 0x2u) ? 1u : 0u);  // 0004A39B setz dl
    c.edx = c.edx - 1u;  // 0004A39E dec edx
    c.edx = c.edx & 0x900u;  // 0004A39F and edx, 0x900
    c.esi = c.edx;  // 0004A3A5 mov esi, edx
    if (c.eax != c.esi) {  // 0004A3A9 jz 0x0004A3B7
        Push(c, c.esi);  // 0004A3AB push esi
        CallAt(c, 0x003E80F0, 0x0004A3B1);  // 0004A3AC call 0x003E80F0
        W32(0x902FACu, c.esi);  // 0004A3B1 mov [0x00902FAC], esi
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 0004A3BE jz 0x0004A3D3
        c.edx = c.ebx;  // 0004A3C0 mov edx, ebx
        c.ecx = 0x40300u;  // 0004A3C2 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004A3CC);  // 0004A3C7 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 0004A3CC mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 0004A3D3 mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 0004A3D8 mov esi, 0x204
    if (c.eax != c.esi) {  // 0004A3DF jz 0x0004A3F3
        c.edx = c.esi;  // 0004A3E1 mov edx, esi
        c.ecx = 0x4033Cu;  // 0004A3E3 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0004A3ED);  // 0004A3E8 call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 0004A3ED mov [0x00902F5C], esi
    }
    c.esi = R32(c.esp + 0x10u);  // 0004A3F3 mov esi, [esp+0x10]
    if (R32(0x902F60u) != c.esi) {  // 0004A3FD jz 0x0004A411
        c.edx = c.esi;  // 0004A3FF mov edx, esi
        c.ecx = 0x40340u;  // 0004A401 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004A40B);  // 0004A406 call 0x003E89F0
        W32(0x902F60u, c.esi);  // 0004A40B mov [0x00902F60], esi
    }
    c.eax = R32(0x902FA8u);  // 0004A411 mov eax, [0x00902FA8]
    c.ecx = R32(0x902F84u);  // 0004A416 mov ecx, [0x00902F84]
    SetLow8(c.edx, uint32_t(R8(0x902F7Cu)));  // 0004A41C mov dl, byte ptr [0x00902F7C]
    W32(c.esp + 0x18u, c.eax);  // 0004A422 mov [esp+0x18], eax
    W32(c.esp + 0x10u, c.ecx);  // 0004A426 mov [esp+0x10], ecx
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 0004A42A mov byte ptr [esp+0x0F], dl
    CallAt(c, 0x00045620, 0x0004A433);  // 0004A42E call 0x00045620
    c.ebx = c.eax;  // 0004A433 mov ebx, eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0004A435 mov al, byte ptr [esp+0x3C]
    c.ebx = c.ebx - 1u;  // 0004A439 dec ebx
    f_4A43C = c.ebx != 0;  // 0004A43A neg ebx (the flags 0004A43C uses)
    c.ebx = 0u - c.ebx;  // 0004A43A neg ebx
    SetLow8(c.ebx, (c.ebx & 0xFF) - (c.ebx & 0xFF) - ((f_4A43C) ? 1u : 0u));  // 0004A43C sbb bl, bl
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0004A43E inc bl
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.edi = 0x1u;  // 0004A442 mov edi, 0x01
    if ((ua & ub) == 0) goto loc_0004A55C;  // 0004A447 jz 0x0004A55C
    if (uint32_t(R8(0x902F7Cu)) != 0x1u) {  // 0004A454 jz 0x0004A469
        c.edx = c.edi;  // 0004A456 mov edx, edi
        c.ecx = 0x4035Cu;  // 0004A458 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x0004A462);  // 0004A45D call 0x003E89F0
        W8(0x902F7Cu, uint8_t(0x1u));  // 0004A462 mov byte ptr [0x00902F7C], 0x01
    }
    c.eax = R32(0x902FA8u);  // 0004A469 mov eax, [0x00902FA8]
    if (c.eax != 0) {  // 0004A470 jz 0x0004A488
        c.edx = 0u;  // 0004A472 xor edx, edx
        c.ecx = 0x40358u;  // 0004A474 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x0004A47E);  // 0004A479 call 0x003E89F0
        W32(0x902FA8u, 0x0u);  // 0004A47E mov dword ptr [0x00902FA8], 0x00
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0004A488 mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 0004A48F jz 0x0004A4A4
        c.edx = 0u;  // 0004A491 xor edx, edx
        c.ecx = 0x40304u;  // 0004A493 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004A49D);  // 0004A498 call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 0004A49D mov byte ptr [0x00902F64], 0x00
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0004A4A4 or eax, 0xFFFFFFFF
    Push(c, 0x902000u);  // 0004A4A7 push 0x902000
    W32(0x902FF0u, 0x9u);  // 0004A4AC mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004A4B6 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004A4BB mov [0x00902FF8], eax
    CallAt(c, 0x000760C0, 0x0004A4C5);  // 0004A4C0 call 0x000760C0
    c.esp = c.esp + 0x4u;  // 0004A4C5 add esp, 0x04
    if ((c.ebx & 0xFF) != 0) {  // 0004A4CA jz 0x0004A4D3
        Push(c, 0x902018u);  // 0004A4CC push 0x902018
        goto loc_0004A4D8;  // 0004A4D1 jmp 0x0004A4D8
    }
    Push(c, 0x902010u);  // 0004A4D3 push 0x902010
loc_0004A4D8:
    CallAt(c, 0x000760A0, 0x0004A4DD);  // 0004A4D8 call 0x000760A0
    c.esp = c.esp + 0x4u;  // 0004A4DD add esp, 0x04
    Push(c, 0x34u);  // 0004A4E0 push 0x34
    c.edx = c.esp + 0x64u;  // 0004A4E2 lea edx, [esp+0x64]
    c.ecx = 0x8u;  // 0004A4E6 mov ecx, 0x08
    CallAt(c, 0x003E7490, 0x0004A4F0);  // 0004A4EB call 0x003E7490
    c.eax = R32(c.esp + 0x44u);  // 0004A4F0 mov eax, [esp+0x44]
    c.ecx = R32(c.eax + 0x10u);  // 0004A4F4 mov ecx, [eax+0x10]
    Push(c, c.ecx);  // 0004A4F7 push ecx
    CallAt(c, 0x00078890, 0x0004A4FD);  // 0004A4F8 call 0x00078890
    c.eax = R32(0x902F84u);  // 0004A4FD mov eax, [0x00902F84]
    c.esi = 0x203u;  // 0004A502 mov esi, 0x203
    c.esp = c.esp + 0x4u;  // 0004A507 add esp, 0x04
    if (c.eax != c.esi) {  // 0004A50C jz 0x0004A520
        c.edx = c.esi;  // 0004A50E mov edx, esi
        c.ecx = 0x40354u;  // 0004A510 mov ecx, 0x40354
        CallAt(c, 0x003E89F0, 0x0004A51A);  // 0004A515 call 0x003E89F0
        W32(0x902F84u, c.esi);  // 0004A51A mov [0x00902F84], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F7Cu)));  // 0004A520 mov al, byte ptr [0x00902F7C]
    if ((c.eax & 0xFF) != 0) {  // 0004A527 jz 0x0004A53C
        c.edx = 0u;  // 0004A529 xor edx, edx
        c.ecx = 0x4035Cu;  // 0004A52B mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x0004A535);  // 0004A530 call 0x003E89F0
        W8(0x902F7Cu, uint8_t(0x0u));  // 0004A535 mov byte ptr [0x00902F7C], 0x00
    }
    c.eax = R32(0x902FA8u);  // 0004A53C mov eax, [0x00902FA8]
    c.esi = 0x1010101u;  // 0004A541 mov esi, 0x1010101
    if (c.eax == c.esi) goto loc_0004A55C;  // 0004A548 jz 0x0004A55C
    c.edx = c.esi;  // 0004A54A mov edx, esi
    c.ecx = 0x40358u;  // 0004A54C mov ecx, 0x40358
    CallAt(c, 0x003E89F0, 0x0004A556);  // 0004A551 call 0x003E89F0
    W32(0x902FA8u, c.esi);  // 0004A556 mov [0x00902FA8], esi
loc_0004A55C:
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 0004A55C mov al, byte ptr [0x00902F58]
    if ((c.eax & 0xFF) != 0) {  // 0004A563 jz 0x0004A578
        c.edx = 0u;  // 0004A565 xor edx, edx
        c.ecx = 0x40300u;  // 0004A567 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004A571);  // 0004A56C call 0x003E89F0
        W8(0x902F58u, uint8_t(0x0u));  // 0004A571 mov byte ptr [0x00902F58], 0x00
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0004A57F jz 0x0004A598
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004A581 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 0004A58B mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 0004A591 mov byte ptr [0x00902F93], 0x01
    }
    c.eax = R32(0x902F60u);  // 0004A598 mov eax, [0x00902F60]
    if (c.eax != 0) {  // 0004A59F jz 0x0004A5B7
        c.edx = 0u;  // 0004A5A1 xor edx, edx
        c.ecx = 0x40340u;  // 0004A5A3 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004A5AD);  // 0004A5A8 call 0x003E89F0
        W32(0x902F60u, 0x0u);  // 0004A5AD mov dword ptr [0x00902F60], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0004A5B7 mov eax, [esp+0x14]
    c.eax = c.eax - 1u;  // 0004A5BB dec eax
    ua = c.eax;
    W8(c.esp + 0xEu, uint8_t(0x1u));  // 0004A5BC mov byte ptr [esp+0x0E], 0x01
    if (ua != 0) {  // 0004A5C1 jz 0x0004A69A
        c.eax = c.eax - 1u;  // 0004A5C7 dec eax
        if (c.eax != 0) {  // 0004A5C8 jz 0x0004A693
            c.eax = c.eax - 1u;  // 0004A5CE dec eax
            if (c.eax != 0) {  // 0004A5CF jz 0x0004A63A
                c.eax = R32(0x902F78u);  // 0004A5D1 mov eax, [0x00902F78]
                c.esi = 0x8006u;  // 0004A5D6 mov esi, 0x8006
                if (c.eax != c.esi) {  // 0004A5DD jz 0x0004A5F1
                    c.edx = c.esi;  // 0004A5DF mov edx, esi
                    c.ecx = 0x40350u;  // 0004A5E1 mov ecx, 0x40350
                    CallAt(c, 0x003E89F0, 0x0004A5EB);  // 0004A5E6 call 0x003E89F0
                    W32(0x902F78u, c.esi);  // 0004A5EB mov [0x00902F78], esi
                }
                c.eax = R32(0x902F68u);  // 0004A5F1 mov eax, [0x00902F68]
                c.esi = 0x302u;  // 0004A5F6 mov esi, 0x302
                if (c.eax != c.esi) {  // 0004A5FD jz 0x0004A611
                    c.edx = c.esi;  // 0004A5FF mov edx, esi
                    c.ecx = 0x40344u;  // 0004A601 mov ecx, 0x40344
                    CallAt(c, 0x003E89F0, 0x0004A60B);  // 0004A606 call 0x003E89F0
                    W32(0x902F68u, c.esi);  // 0004A60B mov [0x00902F68], esi
                }
                c.eax = R32(0x902F6Cu);  // 0004A611 mov eax, [0x00902F6C]
                c.esi = 0x303u;  // 0004A616 mov esi, 0x303
                if (c.eax == c.esi) goto loc_0004A6F3;  // 0004A61D jz 0x0004A6F3
                c.edx = c.esi;  // 0004A623 mov edx, esi
                c.ecx = 0x40348u;  // 0004A625 mov ecx, 0x40348
                CallAt(c, 0x003E89F0, 0x0004A62F);  // 0004A62A call 0x003E89F0
                W32(0x902F6Cu, c.esi);  // 0004A62F mov [0x00902F6C], esi
                goto loc_0004A6F3;  // 0004A635 jmp 0x0004A6F3
            }
            ua = uint32_t(R8(0x902F7Cu)); ub = 0x1u;
            W8(c.esp + 0xEu, uint8_t(0x0u));  // 0004A641 mov byte ptr [esp+0x0E], 0x00
            if (ua != ub) {  // 0004A646 jz 0x0004A65B
                c.edx = c.edi;  // 0004A648 mov edx, edi
                c.ecx = 0x4035Cu;  // 0004A64A mov ecx, 0x4035C
                CallAt(c, 0x003E89F0, 0x0004A654);  // 0004A64F call 0x003E89F0
                W8(0x902F7Cu, uint8_t(0x1u));  // 0004A654 mov byte ptr [0x00902F7C], 0x01
            }
            if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 0004A662 jz 0x0004A677
                c.edx = c.edi;  // 0004A664 mov edx, edi
                c.ecx = 0x40300u;  // 0004A666 mov ecx, 0x40300
                CallAt(c, 0x003E89F0, 0x0004A670);  // 0004A66B call 0x003E89F0
                W8(0x902F58u, uint8_t(0x1u));  // 0004A670 mov byte ptr [0x00902F58], 0x01
            }
            Push(c, c.edi);  // 0004A677 push edi
            c.ecx = 0x902F08u;  // 0004A678 mov ecx, 0x902F08
            CallAt(c, 0x00046D50, 0x0004A682);  // 0004A67D call 0x00046D50
            Push(c, 0x80u);  // 0004A682 push 0x80
            c.ecx = 0x902F08u;  // 0004A687 mov ecx, 0x902F08
            CallAt(c, 0x00047E20, 0x0004A691);  // 0004A68C call 0x00047E20
            goto loc_0004A6F3;  // 0004A691 jmp 0x0004A6F3
        }
        c.esi = 0x800Bu;  // 0004A693 mov esi, 0x800B
        goto loc_0004A69F;  // 0004A698 jmp 0x0004A69F
    }
    c.esi = 0x8006u;  // 0004A69A mov esi, 0x8006
loc_0004A69F:
    if (R32(0x902F78u) != c.esi) {  // 0004A6A5 jz 0x0004A6B9
        c.ecx = 0x40350u;  // 0004A6A7 mov ecx, 0x40350
        c.edx = c.esi;  // 0004A6AC mov edx, esi
        CallAt(c, 0x003E89F0, 0x0004A6B3);  // 0004A6AE call 0x003E89F0
        W32(0x902F78u, c.esi);  // 0004A6B3 mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 0004A6B9 mov eax, [0x00902F68]
    c.esi = 0x302u;  // 0004A6BE mov esi, 0x302
    if (c.eax != c.esi) {  // 0004A6C5 jz 0x0004A6D9
        c.ecx = 0x40344u;  // 0004A6C7 mov ecx, 0x40344
        c.edx = c.esi;  // 0004A6CC mov edx, esi
        CallAt(c, 0x003E89F0, 0x0004A6D3);  // 0004A6CE call 0x003E89F0
        W32(0x902F68u, c.esi);  // 0004A6D3 mov [0x00902F68], esi
    }
    if (R32(0x902F6Cu) == c.edi) goto loc_0004A6F3;  // 0004A6DF jz 0x0004A6F3
    c.ecx = 0x40348u;  // 0004A6E1 mov ecx, 0x40348
    c.edx = c.edi;  // 0004A6E6 mov edx, edi
    CallAt(c, 0x003E89F0, 0x0004A6ED);  // 0004A6E8 call 0x003E89F0
    W32(0x902F6Cu, c.edi);  // 0004A6ED mov [0x00902F6C], edi
loc_0004A6F3:
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xEu)));  // 0004A6F3 mov dl, byte ptr [esp+0x0E]
    if (uint32_t(R8(0x902F64u)) != (c.edx & 0xFF)) {  // 0004A6FD jz 0x0004A715
        c.edx = (c.edx & 0xFF);  // 0004A6FF movzx edx, dl
        c.ecx = 0x40304u;  // 0004A702 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004A70C);  // 0004A707 call 0x003E89F0
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xEu)));  // 0004A70C mov al, byte ptr [esp+0x0E]
        W8(0x902F64u, uint8_t((c.eax & 0xFF)));  // 0004A710 mov byte ptr [0x00902F64], al
    }
    c.eax = 0xFFFFFFFFu;  // 0004A715 mov eax, 0xFFFFFFFF
    Push(c, 0x902008u);  // 0004A71A push 0x902008
    W32(0x902FF0u, 0x9u);  // 0004A71F mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004A729 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004A72E mov [0x00902FF8], eax
    CallAt(c, 0x000760C0, 0x0004A738);  // 0004A733 call 0x000760C0
    c.esp = c.esp + 0x4u;  // 0004A738 add esp, 0x04
    if ((c.ebx & 0xFF) != 0) {  // 0004A73D jz 0x0004A746
        Push(c, 0x90201Cu);  // 0004A73F push 0x90201C
        goto loc_0004A74B;  // 0004A744 jmp 0x0004A74B
    }
    Push(c, 0x902014u);  // 0004A746 push 0x902014
loc_0004A74B:
    CallAt(c, 0x000760A0, 0x0004A750);  // 0004A74B call 0x000760A0
    c.esp = c.esp + 0x4u;  // 0004A750 add esp, 0x04
    Push(c, 0x34u);  // 0004A753 push 0x34
    c.edx = c.esp + 0x64u;  // 0004A755 lea edx, [esp+0x64]
    c.ecx = 0x8u;  // 0004A759 mov ecx, 0x08
    CallAt(c, 0x003E7490, 0x0004A763);  // 0004A75E call 0x003E7490
    c.ecx = R32(c.esp + 0x44u);  // 0004A763 mov ecx, [esp+0x44]
    c.edx = R32(c.ecx + 0x10u);  // 0004A767 mov edx, [ecx+0x10]
    Push(c, c.edx);  // 0004A76A push edx
    CallAt(c, 0x00078890, 0x0004A770);  // 0004A76B call 0x00078890
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x13u)));  // 0004A770 mov bl, byte ptr [esp+0x13]
    SetLow8(c.eax, uint32_t(R8(0x902F7Cu)));  // 0004A774 mov al, byte ptr [0x00902F7C]
    c.esp = c.esp + 0x4u;  // 0004A779 add esp, 0x04
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 0004A77E jz 0x0004A793
        c.edx = (c.ebx & 0xFF);  // 0004A780 movzx edx, bl
        c.ecx = 0x4035Cu;  // 0004A783 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x0004A78D);  // 0004A788 call 0x003E89F0
        W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 0004A78D mov byte ptr [0x00902F7C], bl
    }
    c.esi = R32(c.esp + 0x18u);  // 0004A793 mov esi, [esp+0x18]
    if (R32(0x902FA8u) != c.esi) {  // 0004A79D jz 0x0004A7B1
        c.edx = c.esi;  // 0004A79F mov edx, esi
        c.ecx = 0x40358u;  // 0004A7A1 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x0004A7AB);  // 0004A7A6 call 0x003E89F0
        W32(0x902FA8u, c.esi);  // 0004A7AB mov [0x00902FA8], esi
    }
    c.esi = R32(c.esp + 0x10u);  // 0004A7B1 mov esi, [esp+0x10]
    if (R32(0x902F84u) != c.esi) {  // 0004A7BB jz 0x0004A7CF
        c.edx = c.esi;  // 0004A7BD mov edx, esi
        c.ecx = 0x40354u;  // 0004A7BF mov ecx, 0x40354
        CallAt(c, 0x003E89F0, 0x0004A7C9);  // 0004A7C4 call 0x003E89F0
        W32(0x902F84u, c.esi);  // 0004A7C9 mov [0x00902F84], esi
    }
    c.edi = Pop(c);  // 0004A7CF pop edi
    c.esi = Pop(c);  // 0004A7D0 pop esi
    c.ebx = Pop(c);  // 0004A7D1 pop ebx
    c.esp = c.ebp;  // 0004A7D2 mov esp, ebp
    c.ebp = Pop(c);  // 0004A7D4 pop ebp
    return Ret(c);  // 0004A7D5 ret
}

// cdOcean_SetWaveConstants (0004F810): (ecx the draw node) the ocean shader's constants: the wave set of the time blended between two kept ones (cdOcean_LoadWaveSet, cdOcean_StoreWaveSet), the four waves' directions, phases, heights and steepness, the camera in the ocean's space and the colours, to the vertex and pixel shaders
void cdOcean_SetWaveConstants(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0004F810 push ebp
    c.ebp = c.esp;  // 0004F811 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004F813 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x344u;  // 0004F816 sub esp, 0x344
    c.xmm[4] = X86Xmm{};  // 0004F81C xorps xmm4, xmm4
    LoadSS(c, 2, R32(0x83EB20u));  // 0004F81F movss xmm2, dword ptr [0x0083EB20]
    c.eax = R32(0x902128u);  // 0004F827 mov eax, [0x00902128]
    ua = c.eax; ub = 0x4u;
    LoadSS(c, 3, R32(0x901E90u));  // 0004F82F movss xmm3, dword ptr [0x00901E90]
    Push(c, c.ebx);  // 0004F837 push ebx
    c.xmm[0].u[0] = c.xmm[4].u[0];  // 0004F838 movss xmm0, xmm4
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0004F83C shufps xmm0, xmm0, 0x00
    M128(c.esp + 0x168u) = c.xmm[0];  // 0004F840 movaps [esp+0x168], xmm0
    M128(c.esp + 0xF8u) = c.xmm[0];  // 0004F848 movaps [esp+0xF8], xmm0
    M128(c.esp + 0xE8u) = c.xmm[0];  // 0004F850 movaps [esp+0xE8], xmm0
    M128(c.esp + 0xD8u) = c.xmm[0];  // 0004F858 movaps [esp+0xD8], xmm0
    Push(c, c.esi);  // 0004F860 push esi
    c.xmm[0].u[0] = c.xmm[2].u[0];  // 0004F861 movss xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0004F865 shufps xmm0, xmm0, 0x00
    Push(c, c.edi);  // 0004F869 push edi
    c.ebx = c.ecx;  // 0004F86A mov ebx, ecx
    W32(c.esp + 0x11Cu, c.xmm[3].u[0]);  // 0004F86C movss [esp+0x11C], xmm3
    M128(c.esp + 0x150u) = c.xmm[0];  // 0004F875 movaps [esp+0x150], xmm0
    M128(c.esp + 0xC0u) = c.xmm[0];  // 0004F87D movaps [esp+0xC0], xmm0
    if (int32_t(ua) >= int32_t(ub)) {  // 0004F885 jl 0x0004F891
        c.eax = 0x3u;  // 0004F887 mov eax, 0x03
        W32(0x902128u, c.eax);  // 0004F88C mov [0x00902128], eax
    }
    c.ecx = R32(0x902124u);  // 0004F891 mov ecx, [0x00902124]
    if (c.ecx == 0) goto loc_0004FC3A;  // 0004F899 jz 0x0004FC3A
    c.ecx = R32(c.ebx + 0x14u);  // 0004F89F mov ecx, [ebx+0x14]
    if (c.eax != R32(c.ecx + 0x3Cu)) goto loc_0004FC3A;  // 0004F8A5 jnz 0x0004FC3A
    if (c.eax != R32(0x89E6D0u)) {  // 0004F8B1 jz 0x0004F8BF
        W32(0x89E6D0u, c.eax);  // 0004F8B3 mov [0x0089E6D0], eax
        CallAt(c, 0x0004EF90, 0x0004F8BD);  // 0004F8B8 call 0x0004EF90
        goto loc_0004F8C4;  // 0004F8BD jmp 0x0004F8C4
    }
    CallAt(c, 0x0004F370, 0x0004F8C4);  // 0004F8BF call 0x0004F370
loc_0004F8C4:
    c.eax = R32(0x90212Cu);  // 0004F8C4 mov eax, [0x0090212C]
    if (c.eax != 0) {  // 0004F8CB jz 0x0004F8D7
        W32(0x90212Cu, 0x0u);  // 0004F8CD mov dword ptr [0x0090212C], 0x00
    }
    LoadSS(c, 1, R32(0x89E6E0u));  // 0004F8D7 movss xmm1, dword ptr [0x0089E6E0]
    LoadSS(c, 5, R32(0x902134u));  // 0004F8DF movss xmm5, dword ptr [0x00902134]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0004F8E7 movss [esp+0x10], xmm5
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0004F8ED movss [esp+0x1C], xmm3
    LoadSS(c, 3, R32(0x89E6DCu));  // 0004F8F3 movss xmm3, dword ptr [0x0089E6DC]
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0004F8FB movss [esp+0x14], xmm3
    c.xmm[0] = c.xmm[1];  // 0004F901 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 0004F904 mulss xmm0, [0x0083EC24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0004F90C movss [esp+0x18], xmm0
    c.xmm[5] = M128(c.esp + 0x10u);  // 0004F912 movaps xmm5, [esp+0x10]
    M128(c.esp + 0x60u) = c.xmm[5];  // 0004F917 movaps [esp+0x60], xmm5
    LoadSS(c, 5, R32(0x902138u));  // 0004F91C movss xmm5, dword ptr [0x00902138]
    W32(c.esp + 0x100u, c.xmm[5].u[0]);  // 0004F924 movss [esp+0x100], xmm5
    LoadSS(c, 5, R32(0x90213Cu));  // 0004F92D movss xmm5, dword ptr [0x0090213C]
    W32(c.esp + 0x104u, c.xmm[5].u[0]);  // 0004F935 movss [esp+0x104], xmm5
    LoadSS(c, 5, R32(0x902140u));  // 0004F93E movss xmm5, dword ptr [0x00902140]
    W32(c.esp + 0xF0u, c.xmm[5].u[0]);  // 0004F946 movss [esp+0xF0], xmm5
    LoadSS(c, 5, R32(0x902144u));  // 0004F94F movss xmm5, dword ptr [0x00902144]
    W32(c.esp + 0xF4u, c.xmm[5].u[0]);  // 0004F957 movss [esp+0xF4], xmm5
    LoadSS(c, 5, R32(0x902148u));  // 0004F960 movss xmm5, dword ptr [0x00902148]
    W32(c.esp + 0xE0u, c.xmm[5].u[0]);  // 0004F968 movss [esp+0xE0], xmm5
    LoadSS(c, 5, R32(0x90214Cu));  // 0004F971 movss xmm5, dword ptr [0x0090214C]
    W32(c.esp + 0xE4u, c.xmm[5].u[0]);  // 0004F979 movss [esp+0xE4], xmm5
    LoadSS(c, 5, R32(0x89E6F0u));  // 0004F982 movss xmm5, dword ptr [0x0089E6F0]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0004F98A movss [esp+0x1C], xmm5
    LoadSS(c, 5, R32(0x89E6ECu));  // 0004F990 movss xmm5, dword ptr [0x0089E6EC]
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0004F998 movss [esp+0x18], xmm5
    LoadSS(c, 5, R32(0x89E6E8u));  // 0004F99E movss xmm5, dword ptr [0x0089E6E8]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0004F9A6 movss [esp+0x14], xmm5
    LoadSS(c, 5, R32(0x89E6E4u));  // 0004F9AC movss xmm5, dword ptr [0x0089E6E4]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0004F9B4 movss [esp+0x10], xmm5
    c.xmm[5] = M128(c.esp + 0x10u);  // 0004F9BA movaps xmm5, [esp+0x10]
    M128(c.esp + 0x40u) = c.xmm[5];  // 0004F9BF movaps [esp+0x40], xmm5
    LoadSS(c, 5, R32(0x89E6F4u));  // 0004F9C4 movss xmm5, dword ptr [0x0089E6F4]
    W32(c.esp + 0xC0u, c.xmm[5].u[0]);  // 0004F9CC movss [esp+0xC0], xmm5
    LoadSS(c, 5, R32(0x89E6F8u));  // 0004F9D5 movss xmm5, dword ptr [0x0089E6F8]
    W32(c.esp + 0xC4u, c.xmm[5].u[0]);  // 0004F9DD movss [esp+0xC4], xmm5
    LoadSS(c, 5, R32(0x90215Cu));  // 0004F9E6 movss xmm5, dword ptr [0x0090215C]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0004F9EE movss [esp+0x1C], xmm5
    LoadSS(c, 5, R32(0x902158u));  // 0004F9F4 movss xmm5, dword ptr [0x00902158]
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0004F9FC movss [esp+0x18], xmm5
    LoadSS(c, 5, R32(0x902154u));  // 0004FA02 movss xmm5, dword ptr [0x00902154]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0004FA0A movss [esp+0x14], xmm5
    LoadSS(c, 5, R32(0x902150u));  // 0004FA10 movss xmm5, dword ptr [0x00902150]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0004FA18 movss [esp+0x10], xmm5
    c.xmm[5] = M128(c.esp + 0x10u);  // 0004FA1E movaps xmm5, [esp+0x10]
    M128(c.esp + 0xB0u) = c.xmm[5];  // 0004FA23 movaps [esp+0xB0], xmm5
    LoadSS(c, 5, R32(0x90216Cu));  // 0004FA2B movss xmm5, dword ptr [0x0090216C]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0004FA33 movss [esp+0x1C], xmm5
    LoadSS(c, 5, R32(0x902168u));  // 0004FA39 movss xmm5, dword ptr [0x00902168]
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0004FA41 movss [esp+0x18], xmm5
    LoadSS(c, 5, R32(0x902164u));  // 0004FA47 movss xmm5, dword ptr [0x00902164]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0004FA4F movss [esp+0x14], xmm5
    LoadSS(c, 5, R32(0x902160u));  // 0004FA55 movss xmm5, dword ptr [0x00902160]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0004FA5D movss [esp+0x10], xmm5
    c.xmm[5] = M128(c.esp + 0x10u);  // 0004FA63 movaps xmm5, [esp+0x10]
    M128(c.esp + 0xA0u) = c.xmm[5];  // 0004FA68 movaps [esp+0xA0], xmm5
    LoadSS(c, 5, R32(0x90217Cu));  // 0004FA70 movss xmm5, dword ptr [0x0090217C]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0004FA78 movss [esp+0x1C], xmm5
    LoadSS(c, 5, R32(0x902178u));  // 0004FA7E movss xmm5, dword ptr [0x00902178]
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0004FA86 movss [esp+0x18], xmm5
    LoadSS(c, 5, R32(0x902174u));  // 0004FA8C movss xmm5, dword ptr [0x00902174]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0004FA94 movss [esp+0x14], xmm5
    LoadSS(c, 5, R32(0x902170u));  // 0004FA9A movss xmm5, dword ptr [0x00902170]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0004FAA2 movss [esp+0x10], xmm5
    c.xmm[5] = M128(c.esp + 0x10u);  // 0004FAA8 movaps xmm5, [esp+0x10]
    M128(c.esp + 0xD0u) = c.xmm[5];  // 0004FAAD movaps [esp+0xD0], xmm5
    LoadSS(c, 5, R32(0x89E708u));  // 0004FAB5 movss xmm5, dword ptr [0x0089E708]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0004FABD movss [esp+0x1C], xmm5
    LoadSS(c, 5, R32(0x89E704u));  // 0004FAC3 movss xmm5, dword ptr [0x0089E704]
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0004FACB movss [esp+0x18], xmm5
    LoadSS(c, 5, R32(0x89E700u));  // 0004FAD1 movss xmm5, dword ptr [0x0089E700]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0004FAD9 movss [esp+0x14], xmm5
    LoadSS(c, 5, R32(0x89E6FCu));  // 0004FADF movss xmm5, dword ptr [0x0089E6FC]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0004FAE7 movss [esp+0x10], xmm5
    c.xmm[5] = M128(c.esp + 0x10u);  // 0004FAED movaps xmm5, [esp+0x10]
    M128(c.esp + 0x130u) = c.xmm[5];  // 0004FAF2 movaps [esp+0x130], xmm5
    LoadSS(c, 5, R32(0x89E718u));  // 0004FAFA movss xmm5, dword ptr [0x0089E718]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0004FB02 movss [esp+0x1C], xmm5
    LoadSS(c, 5, R32(0x89E714u));  // 0004FB08 movss xmm5, dword ptr [0x0089E714]
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0004FB10 movss [esp+0x18], xmm5
    LoadSS(c, 5, R32(0x89E710u));  // 0004FB16 movss xmm5, dword ptr [0x0089E710]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0004FB1E movss [esp+0x14], xmm5
    LoadSS(c, 5, R32(0x89E70Cu));  // 0004FB24 movss xmm5, dword ptr [0x0089E70C]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0004FB2C movss [esp+0x10], xmm5
    c.xmm[5] = M128(c.esp + 0x10u);  // 0004FB32 movaps xmm5, [esp+0x10]
    M128(c.esp + 0x120u) = c.xmm[5];  // 0004FB37 movaps [esp+0x120], xmm5
    LoadSS(c, 5, R32(0x90218Cu));  // 0004FB3F movss xmm5, dword ptr [0x0090218C]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0004FB47 movss [esp+0x1C], xmm5
    LoadSS(c, 5, R32(0x902188u));  // 0004FB4D movss xmm5, dword ptr [0x00902188]
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0004FB55 movss [esp+0x18], xmm5
    LoadSS(c, 5, R32(0x902184u));  // 0004FB5B movss xmm5, dword ptr [0x00902184]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0004FB63 movss [esp+0x14], xmm5
    LoadSS(c, 5, R32(0x902180u));  // 0004FB69 movss xmm5, dword ptr [0x00902180]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0004FB71 movss [esp+0x10], xmm5
    c.xmm[5] = M128(c.esp + 0x10u);  // 0004FB77 movaps xmm5, [esp+0x10]
    M128(c.esp + 0x90u) = c.xmm[5];  // 0004FB7C movaps [esp+0x90], xmm5
    LoadSS(c, 5, R32(0x90219Cu));  // 0004FB84 movss xmm5, dword ptr [0x0090219C]
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0004FB8C movss [esp+0x1C], xmm5
    LoadSS(c, 5, R32(0x902198u));  // 0004FB92 movss xmm5, dword ptr [0x00902198]
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0004FB9A movss [esp+0x18], xmm5
    LoadSS(c, 5, R32(0x902194u));  // 0004FBA0 movss xmm5, dword ptr [0x00902194]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0004FBA8 movss [esp+0x14], xmm5
    LoadSS(c, 5, R32(0x902190u));  // 0004FBAE movss xmm5, dword ptr [0x00902190]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0004FBB6 movss [esp+0x10], xmm5
    c.xmm[5] = M128(c.esp + 0x10u);  // 0004FBBC movaps xmm5, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[5];  // 0004FBC1 movaps [esp+0x10], xmm5
    LoadSS(c, 5, R32(0x89E728u));  // 0004FBC6 movss xmm5, dword ptr [0x0089E728]
    W32(c.esp + 0x5Cu, c.xmm[5].u[0]);  // 0004FBCE movss [esp+0x5C], xmm5
    LoadSS(c, 5, R32(0x89E724u));  // 0004FBD4 movss xmm5, dword ptr [0x0089E724]
    W32(c.esp + 0x58u, c.xmm[5].u[0]);  // 0004FBDC movss [esp+0x58], xmm5
    LoadSS(c, 5, R32(0x89E720u));  // 0004FBE2 movss xmm5, dword ptr [0x0089E720]
    W32(c.esp + 0x54u, c.xmm[5].u[0]);  // 0004FBEA movss [esp+0x54], xmm5
    LoadSS(c, 5, R32(0x89E71Cu));  // 0004FBF0 movss xmm5, dword ptr [0x0089E71C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0004FBF8 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0004FBFE movss [esp+0x2C], xmm3
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0004FC04 movss [esp+0x24], xmm2
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0004FC0A movss [esp+0x20], xmm4
    c.xmm[0] = M128(c.esp + 0x20u);  // 0004FC10 movaps xmm0, [esp+0x20]
    W32(c.esp + 0x50u, c.xmm[5].u[0]);  // 0004FC15 movss [esp+0x50], xmm5
    c.xmm[5] = M128(c.esp + 0x50u);  // 0004FC1B movaps xmm5, [esp+0x50]
    M128(c.esp + 0x140u) = c.xmm[0];  // 0004FC20 movaps [esp+0x140], xmm0
    c.xmm[0].u[0] = c.xmm[1].u[0];  // 0004FC28 movss xmm0, xmm1
    M128(c.esp + 0x50u) = c.xmm[5];  // 0004FC2C movaps [esp+0x50], xmm5
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0004FC31 shufps xmm0, xmm0, 0x00
    goto loc_0004FEDF;  // 0004FC35 jmp 0x0004FEDF
loc_0004FC3A:
    c.edx = R32(c.ebx + 0x14u);  // 0004FC3A mov edx, [ebx+0x14]
    if (c.eax == R32(c.edx + 0x3Cu)) {  // 0004FC40 jnz 0x0004FC4C
        W32(0x89E6D0u, 0xFFFFFFFFu);  // 0004FC42 mov dword ptr [0x0089E6D0], 0xFFFFFFFF
    }
    c.eax = R32(c.ebx + 0x14u);  // 0004FC4C mov eax, [ebx+0x14]
    c.eax = R32(c.eax + 0x3Cu);  // 0004FC4F mov eax, [eax+0x3C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 0004FC52 imul eax, eax, 0xD0
    c.eax = c.eax + 0x901B30u;  // 0004FC58 add eax, 0x901B30
    c.ecx = c.eax;  // 0004FC5D mov ecx, eax
    c.edx = R32(c.ecx);  // 0004FC5F mov edx, [ecx]
    W32(c.esp + 0x60u, c.edx);  // 0004FC61 mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004FC65 mov edx, [ecx+0x04]
    W32(c.esp + 0x64u, c.edx);  // 0004FC68 mov [esp+0x64], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004FC6C mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004FC6F mov ecx, [ecx+0x0C]
    W32(c.esp + 0x68u, c.edx);  // 0004FC72 mov [esp+0x68], edx
    W32(c.esp + 0x6Cu, c.ecx);  // 0004FC76 mov [esp+0x6C], ecx
    c.ecx = c.eax + 0x20u;  // 0004FC7A lea ecx, [eax+0x20]
    c.edx = c.ecx;  // 0004FC7D mov edx, ecx
    c.esi = R32(c.edx);  // 0004FC7F mov esi, [edx]
    W32(c.esp + 0xE0u, c.esi);  // 0004FC81 mov [esp+0xE0], esi
    c.esi = R32(c.edx + 0x4u);  // 0004FC88 mov esi, [edx+0x04]
    W32(c.esp + 0xE4u, c.esi);  // 0004FC8B mov [esp+0xE4], esi
    c.esi = R32(c.edx + 0x8u);  // 0004FC92 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004FC95 mov edx, [edx+0x0C]
    W32(c.esp + 0xECu, c.edx);  // 0004FC98 mov [esp+0xEC], edx
    W32(c.esp + 0xE8u, c.esi);  // 0004FC9F mov [esp+0xE8], esi
    c.edx = c.eax + 0x10u;  // 0004FCA6 lea edx, [eax+0x10]
    c.esi = R32(c.edx);  // 0004FCA9 mov esi, [edx]
    W32(c.esp + 0x100u, c.esi);  // 0004FCAB mov [esp+0x100], esi
    c.esi = R32(c.edx + 0x4u);  // 0004FCB2 mov esi, [edx+0x04]
    W32(c.esp + 0x104u, c.esi);  // 0004FCB5 mov [esp+0x104], esi
    c.esi = R32(c.edx + 0x8u);  // 0004FCBC mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004FCBF mov edx, [edx+0x0C]
    W32(c.esp + 0x10Cu, c.edx);  // 0004FCC2 mov [esp+0x10C], edx
    c.edx = R32(c.ecx);  // 0004FCC9 mov edx, [ecx]
    W32(c.esp + 0xF0u, c.edx);  // 0004FCCB mov [esp+0xF0], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004FCD2 mov edx, [ecx+0x04]
    W32(c.esp + 0xF4u, c.edx);  // 0004FCD5 mov [esp+0xF4], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004FCDC mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004FCDF mov ecx, [ecx+0x0C]
    W32(c.esp + 0xF8u, c.edx);  // 0004FCE2 mov [esp+0xF8], edx
    W32(c.esp + 0xFCu, c.ecx);  // 0004FCE9 mov [esp+0xFC], ecx
    c.edx = c.eax + 0x30u;  // 0004FCF0 lea edx, [eax+0x30]
    c.ecx = R32(c.edx);  // 0004FCF3 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 0004FCF5 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004FCF9 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0004FCFC mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004FD00 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004FD03 mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 0004FD06 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0004FD0A mov [esp+0x4C], edx
    c.ecx = c.eax + 0x40u;  // 0004FD0E lea ecx, [eax+0x40]
    c.edx = R32(c.ecx);  // 0004FD11 mov edx, [ecx]
    W32(c.esp + 0xC0u, c.edx);  // 0004FD13 mov [esp+0xC0], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004FD1A mov edx, [ecx+0x04]
    W32(c.esp + 0xC4u, c.edx);  // 0004FD1D mov [esp+0xC4], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004FD24 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004FD27 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xC8u, c.edx);  // 0004FD2A mov [esp+0xC8], edx
    W32(c.esp + 0xCCu, c.ecx);  // 0004FD31 mov [esp+0xCC], ecx
    c.edx = c.eax + 0x50u;  // 0004FD38 lea edx, [eax+0x50]
    c.ecx = R32(c.edx);  // 0004FD3B mov ecx, [edx]
    W32(c.esp + 0xB0u, c.ecx);  // 0004FD3D mov [esp+0xB0], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004FD44 mov ecx, [edx+0x04]
    W32(c.esp + 0xB4u, c.ecx);  // 0004FD47 mov [esp+0xB4], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004FD4E mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004FD51 mov edx, [edx+0x0C]
    W32(c.esp + 0xB8u, c.ecx);  // 0004FD54 mov [esp+0xB8], ecx
    W32(c.esp + 0xBCu, c.edx);  // 0004FD5B mov [esp+0xBC], edx
    c.ecx = c.eax + 0x60u;  // 0004FD62 lea ecx, [eax+0x60]
    c.edx = R32(c.ecx);  // 0004FD65 mov edx, [ecx]
    W32(c.esp + 0xA0u, c.edx);  // 0004FD67 mov [esp+0xA0], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004FD6E mov edx, [ecx+0x04]
    W32(c.esp + 0xA4u, c.edx);  // 0004FD71 mov [esp+0xA4], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004FD78 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004FD7B mov ecx, [ecx+0x0C]
    W32(c.esp + 0xA8u, c.edx);  // 0004FD7E mov [esp+0xA8], edx
    c.edx = c.eax + 0x70u;  // 0004FD85 lea edx, [eax+0x70]
    W32(c.esp + 0xACu, c.ecx);  // 0004FD88 mov [esp+0xAC], ecx
    c.ecx = R32(c.edx);  // 0004FD8F mov ecx, [edx]
    W32(c.esp + 0xD0u, c.ecx);  // 0004FD91 mov [esp+0xD0], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004FD98 mov ecx, [edx+0x04]
    W32(c.esp + 0x108u, c.esi);  // 0004FD9B mov [esp+0x108], esi
    W32(c.esp + 0xD4u, c.ecx);  // 0004FDA2 mov [esp+0xD4], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004FDA9 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004FDAC mov edx, [edx+0x0C]
    W32(c.esp + 0xD8u, c.ecx);  // 0004FDAF mov [esp+0xD8], ecx
    W32(c.esp + 0xDCu, c.edx);  // 0004FDB6 mov [esp+0xDC], edx
    c.ecx = c.eax + 0x80u;  // 0004FDBD lea ecx, [eax+0x80]
    c.edx = R32(c.ecx);  // 0004FDC3 mov edx, [ecx]
    W32(c.esp + 0x130u, c.edx);  // 0004FDC5 mov [esp+0x130], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004FDCC mov edx, [ecx+0x04]
    W32(c.esp + 0x134u, c.edx);  // 0004FDCF mov [esp+0x134], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004FDD6 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004FDD9 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x138u, c.edx);  // 0004FDDC mov [esp+0x138], edx
    W32(c.esp + 0x13Cu, c.ecx);  // 0004FDE3 mov [esp+0x13C], ecx
    c.edx = c.eax + 0x90u;  // 0004FDEA lea edx, [eax+0x90]
    c.ecx = R32(c.edx);  // 0004FDF0 mov ecx, [edx]
    W32(c.esp + 0x120u, c.ecx);  // 0004FDF2 mov [esp+0x120], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004FDF9 mov ecx, [edx+0x04]
    W32(c.esp + 0x124u, c.ecx);  // 0004FDFC mov [esp+0x124], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004FE03 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004FE06 mov edx, [edx+0x0C]
    c.xmm[1] = M128(c.esp + 0x60u);  // 0004FE09 movaps xmm1, [esp+0x60]
    LoadSS(c, 0, R32(0x83EC24u));  // 0004FE0E movss xmm0, dword ptr [0x0083EC24]
    W32(c.esp + 0x128u, c.ecx);  // 0004FE16 mov [esp+0x128], ecx
    W32(c.esp + 0x12Cu, c.edx);  // 0004FE1D mov [esp+0x12C], edx
    c.ecx = c.eax + 0xA0u;  // 0004FE24 lea ecx, [eax+0xA0]
    c.edx = R32(c.ecx);  // 0004FE2A mov edx, [ecx]
    W32(c.esp + 0x90u, c.edx);  // 0004FE2C mov [esp+0x90], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004FE33 mov edx, [ecx+0x04]
    W32(c.esp + 0x94u, c.edx);  // 0004FE36 mov [esp+0x94], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004FE3D mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004FE40 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x98u, c.edx);  // 0004FE43 mov [esp+0x98], edx
    c.edx = c.eax + 0xB0u;  // 0004FE4A lea edx, [eax+0xB0]
    W32(c.esp + 0x9Cu, c.ecx);  // 0004FE50 mov [esp+0x9C], ecx
    c.ecx = R32(c.edx);  // 0004FE57 mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 0004FE59 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004FE5D mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0004FE60 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004FE64 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004FE67 mov edx, [edx+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0004FE6A shufps xmm0, xmm0, 0x00
    c.eax = c.eax + 0xC0u;  // 0004FE6E add eax, 0xC0
    W32(c.esp + 0x18u, c.ecx);  // 0004FE73 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 0004FE77 mov ecx, [eax]
    c.xmm[3] = c.xmm[1];  // 0004FE79 movaps xmm3, xmm1
    MulPs(c.xmm[3], c.xmm[0]);  // 0004FE7C mulps xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0004FE7F movss xmm0, dword ptr [esp+0x64]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0004FE85 movss [esp+0x2C], xmm0
    W32(c.esp + 0x1Cu, c.edx);  // 0004FE8B mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0004FE8F mov edx, [eax+0x04]
    M128(c.esp + 0x140u) = c.xmm[3];  // 0004FE92 movaps [esp+0x140], xmm3
    LoadSS(c, 0, R32(c.esp + 0x148u));  // 0004FE9A movss xmm0, dword ptr [esp+0x148]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0004FEA3 movss [esp+0x28], xmm0
    W32(c.esp + 0x50u, c.ecx);  // 0004FEA9 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0004FEAD mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0004FEB0 movss [esp+0x24], xmm2
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0004FEB6 movss [esp+0x20], xmm4
    c.xmm[0] = M128(c.esp + 0x20u);  // 0004FEBC movaps xmm0, [esp+0x20]
    W32(c.esp + 0x54u, c.edx);  // 0004FEC1 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0xCu);  // 0004FEC5 mov edx, [eax+0x0C]
    M128(c.esp + 0x140u) = c.xmm[0];  // 0004FEC8 movaps [esp+0x140], xmm0
    c.xmm[0] = c.xmm[1];  // 0004FED0 movaps xmm0, xmm1
    W32(c.esp + 0x58u, c.ecx);  // 0004FED3 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0004FED7 mov [esp+0x5C], edx
    ShufPs(c.xmm[0], c.xmm[1], 0xAAu);  // 0004FEDB shufps xmm0, xmm1, 0xAA
loc_0004FEDF:
    c.eax = R32(c.ebx + 0xCu);  // 0004FEDF mov eax, [ebx+0x0C]
    c.esi = c.eax + 0x40u;  // 0004FEE2 lea esi, [eax+0x40]
    c.ecx = 0x10u;  // 0004FEE5 mov ecx, 0x10
    c.edi = c.esp + 0x180u;  // 0004FEEA lea edi, [esp+0x180]
    x86_rep_movs(c, kernel::g_base, 4);  // 0004FEF1 rep movsd
    c.ecx = c.eax + 0x10u;  // 0004FEF3 lea ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0004FEF6 mov edx, [ecx]
    W32(c.esp + 0x80u, c.edx);  // 0004FEF8 mov [esp+0x80], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004FEFF mov edx, [ecx+0x04]
    W32(c.esp + 0x84u, c.edx);  // 0004FF02 mov [esp+0x84], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004FF09 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004FF0C mov ecx, [ecx+0x0C]
    W32(c.esp + 0x88u, c.edx);  // 0004FF0F mov [esp+0x88], edx
    W32(c.esp + 0x8Cu, c.ecx);  // 0004FF16 mov [esp+0x8C], ecx
    c.edx = c.eax + 0x20u;  // 0004FF1D lea edx, [eax+0x20]
    c.ecx = R32(c.edx);  // 0004FF20 mov ecx, [edx]
    W32(c.esp + 0x70u, c.ecx);  // 0004FF22 mov [esp+0x70], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004FF26 mov ecx, [edx+0x04]
    W32(c.esp + 0x74u, c.ecx);  // 0004FF29 mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004FF2D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004FF30 mov edx, [edx+0x0C]
    W32(c.esp + 0x78u, c.ecx);  // 0004FF33 mov [esp+0x78], ecx
    c.xmm[1] = M128(0x7B6760u);  // 0004FF37 movaps xmm1, [0x007B6760]
    W32(c.esp + 0x7Cu, c.edx);  // 0004FF3E mov [esp+0x7C], edx
    c.ecx = c.eax + 0x30u;  // 0004FF42 lea ecx, [eax+0x30]
    c.edx = R32(c.ecx);  // 0004FF45 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0004FF47 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004FF4B mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0004FF4E mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004FF52 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004FF55 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 0004FF58 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0004FF5C mov [esp+0x3C], ecx
    c.edx = c.eax;  // 0004FF60 mov edx, eax
    c.ecx = R32(c.edx);  // 0004FF62 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 0004FF64 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004FF68 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0004FF6B mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004FF6F mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004FF72 mov edx, [edx+0x0C]
    M128(c.esp + 0x160u) = c.xmm[0];  // 0004FF75 movaps [esp+0x160], xmm0
    W32(c.esp + 0x28u, c.ecx);  // 0004FF7D mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0004FF81 mov [esp+0x2C], edx
    c.xmm[0] = M128(c.esp + 0x20u);  // 0004FF85 movaps xmm0, [esp+0x20]
    c.xmm[2] = c.xmm[0];  // 0004FF8A movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0004FF8D shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0004FF91 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x1C0u) = c.xmm[0];  // 0004FF95 movaps [esp+0x1C0], xmm0
    c.xmm[0] = M128(c.esp + 0x80u);  // 0004FF9D movaps xmm0, [esp+0x80]
    c.xmm[2] = c.xmm[0];  // 0004FFA5 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0004FFA8 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0004FFAC shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x1D0u) = c.xmm[0];  // 0004FFB0 movaps [esp+0x1D0], xmm0
    c.xmm[0] = M128(c.esp + 0x70u);  // 0004FFB8 movaps xmm0, [esp+0x70]
    c.xmm[2] = c.xmm[0];  // 0004FFBD movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0004FFC0 shufps xmm2, xmm1, 0x0A
    c.xmm[1] = M128(0x7B6770u);  // 0004FFC4 movaps xmm1, [0x007B6770]
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0004FFCB shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x1E0u) = c.xmm[0];  // 0004FFCF movaps [esp+0x1E0], xmm0
    c.xmm[0] = M128(c.esp + 0x30u);  // 0004FFD7 movaps xmm0, [esp+0x30]
    c.xmm[2] = c.xmm[0];  // 0004FFDC movaps xmm2, xmm0
    c.ecx = c.esp + 0x310u;  // 0004FFDF lea ecx, [esp+0x310]
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0004FFE6 shufps xmm2, xmm1, 0x0A
    Push(c, c.ecx);  // 0004FFEA push ecx
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0004FFEB shufps xmm0, xmm2, 0x84
    c.ecx = c.eax;  // 0004FFEF mov ecx, eax
    M128(c.esp + 0x1F4u) = c.xmm[0];  // 0004FFF1 movaps [esp+0x1F4], xmm0
    CallAt(c, 0x00050910, 0x0004FFFE);  // 0004FFF9 call 0x00050910
    c.edx = c.eax + 0x10u;  // 0004FFFE lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00050001 mov ecx, [edx]
    W32(c.esp + 0x70u, c.ecx);  // 00050003 mov [esp+0x70], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00050007 mov ecx, [edx+0x04]
    W32(c.esp + 0x74u, c.ecx);  // 0005000A mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0005000E mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00050011 mov edx, [edx+0x0C]
    W32(c.esp + 0x78u, c.ecx);  // 00050014 mov [esp+0x78], ecx
    c.ecx = c.eax + 0x20u;  // 00050018 lea ecx, [eax+0x20]
    W32(c.esp + 0x7Cu, c.edx);  // 0005001B mov [esp+0x7C], edx
    c.edx = R32(c.ecx);  // 0005001F mov edx, [ecx]
    W32(c.esp + 0x80u, c.edx);  // 00050021 mov [esp+0x80], edx
    c.edx = R32(c.ecx + 0x4u);  // 00050028 mov edx, [ecx+0x04]
    c.xmm[1] = M128(0x7B6760u);  // 0005002B movaps xmm1, [0x007B6760]
    W32(c.esp + 0x84u, c.edx);  // 00050032 mov [esp+0x84], edx
    c.edx = R32(c.ecx + 0x8u);  // 00050039 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0005003C mov ecx, [ecx+0x0C]
    W32(c.esp + 0x88u, c.edx);  // 0005003F mov [esp+0x88], edx
    W32(c.esp + 0x8Cu, c.ecx);  // 00050046 mov [esp+0x8C], ecx
    c.edx = c.eax + 0x30u;  // 0005004D lea edx, [eax+0x30]
    c.ecx = R32(c.edx);  // 00050050 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 00050052 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00050056 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00050059 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0005005D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00050060 mov edx, [edx+0x0C]
    c.xmm[3] = M128(c.esp + 0x100u);  // 00050063 movaps xmm3, [esp+0x100]
    W32(c.esp + 0x28u, c.ecx);  // 0005006B mov [esp+0x28], ecx
    c.ecx = R32(c.eax);  // 0005006F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00050071 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 00050075 mov edx, [eax+0x04]
    c.xmm[4] = M128(c.esp + 0xF0u);  // 00050078 movaps xmm4, [esp+0xF0]
    W32(c.esp + 0x30u, c.ecx);  // 00050080 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00050084 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 00050087 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 0005008B mov edx, [eax+0x0C]
    c.xmm[5] = M128(c.esp + 0xE0u);  // 0005008E movaps xmm5, [esp+0xE0]
    W32(c.esp + 0x38u, c.ecx);  // 00050096 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0005009A mov [esp+0x3C], edx
    c.xmm[0] = M128(c.esp + 0x30u);  // 0005009E movaps xmm0, [esp+0x30]
    c.xmm[2] = c.xmm[0];  // 000500A3 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 000500A6 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 000500AA shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x200u) = c.xmm[0];  // 000500AE movaps [esp+0x200], xmm0
    c.xmm[0] = M128(c.esp + 0x70u);  // 000500B6 movaps xmm0, [esp+0x70]
    c.xmm[2] = c.xmm[0];  // 000500BB movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 000500BE shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 000500C2 shufps xmm0, xmm2, 0x84
    c.eax = R32(c.esp + 0x60u);  // 000500C6 mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x64u);  // 000500CA mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x68u);  // 000500CE mov edx, [esp+0x68]
    M128(c.esp + 0x210u) = c.xmm[0];  // 000500D2 movaps [esp+0x210], xmm0
    c.xmm[0] = M128(c.esp + 0x80u);  // 000500DA movaps xmm0, [esp+0x80]
    c.xmm[2] = c.xmm[0];  // 000500E2 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 000500E5 shufps xmm2, xmm1, 0x0A
    c.xmm[1] = M128(0x7B6770u);  // 000500E9 movaps xmm1, [0x007B6770]
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 000500F0 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x220u) = c.xmm[0];  // 000500F4 movaps [esp+0x220], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 000500FC movaps xmm0, [esp+0x20]
    c.xmm[2] = c.xmm[0];  // 00050101 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00050104 shufps xmm2, xmm1, 0x0A
    LoadSS(c, 1, R32(c.esp + 0x11Cu));  // 00050108 movss xmm1, dword ptr [esp+0x11C]
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00050111 shufps xmm0, xmm2, 0x84
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 00050115 shufps xmm1, xmm1, 0x00
    c.xmm[2] = c.xmm[3];  // 00050119 movaps xmm2, xmm3
    M128(c.esp + 0x230u) = c.xmm[0];  // 0005011C movaps [esp+0x230], xmm0
    c.xmm[0] = M128(0x898EA0u);  // 00050124 movaps xmm0, [0x00898EA0]
    AddPs(c.xmm[2], c.xmm[0]);  // 0005012B addps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[0]);  // 0005012E subps xmm2, xmm0
    MulPs(c.xmm[3], c.xmm[1]);  // 00050131 mulps xmm3, xmm1
    SubPs(c.xmm[3], c.xmm[2]);  // 00050134 subps xmm3, xmm2
    c.xmm[2] = c.xmm[4];  // 00050137 movaps xmm2, xmm4
    AddPs(c.xmm[2], c.xmm[0]);  // 0005013A addps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[0]);  // 0005013D subps xmm2, xmm0
    MulPs(c.xmm[4], c.xmm[1]);  // 00050140 mulps xmm4, xmm1
    SubPs(c.xmm[4], c.xmm[2]);  // 00050143 subps xmm4, xmm2
    c.xmm[2] = c.xmm[5];  // 00050146 movaps xmm2, xmm5
    MulPs(c.xmm[5], c.xmm[1]);  // 00050149 mulps xmm5, xmm1
    AddPs(c.xmm[2], c.xmm[0]);  // 0005014C addps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[0]);  // 0005014F subps xmm2, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 00050152 movaps [esp+0x30], xmm1
    SubPs(c.xmm[5], c.xmm[2]);  // 00050157 subps xmm5, xmm2
    c.xmm[2] = M128(c.esp + 0x150u);  // 0005015A movaps xmm2, [esp+0x150]
    c.xmm[1] = c.xmm[2];  // 00050162 movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[2], 0x00u);  // 00050165 shufps xmm1, xmm2, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 00050169 maxps xmm1, [esp+0x40]
    W32(c.esp + 0x240u, c.eax);  // 0005016E mov [esp+0x240], eax
    c.eax = R32(c.esp + 0x6Cu);  // 00050175 mov eax, [esp+0x6C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = 1.0f / b; } }  // 00050179 rcpps xmm6, xmm1
    c.xmm[7] = c.xmm[6];  // 0005017C movaps xmm7, xmm6
    W32(c.esp + 0x244u, c.ecx);  // 0005017F mov [esp+0x244], ecx
    W32(c.esp + 0x248u, c.edx);  // 00050186 mov [esp+0x248], edx
    W32(c.esp + 0x24Cu, c.eax);  // 0005018D mov [esp+0x24C], eax
    MulPs(c.xmm[7], c.xmm[1]);  // 00050194 mulps xmm7, xmm1
    c.xmm[1] = M128(0x7B6710u);  // 00050197 movaps xmm1, [0x007B6710]
    c.ecx = R32(c.ebx + 0x10u);  // 0005019E mov ecx, [ebx+0x10]
    SubPs(c.xmm[1], c.xmm[7]);  // 000501A1 subps xmm1, xmm7
    c.xmm[7] = M128(c.esp + 0xC0u);  // 000501A4 movaps xmm7, [esp+0xC0]
    MulPs(c.xmm[1], c.xmm[6]);  // 000501AC mulps xmm1, xmm6
    c.xmm[6] = c.xmm[2];  // 000501AF movaps xmm6, xmm2
    ShufPs(c.xmm[6], c.xmm[2], 0x00u);  // 000501B2 shufps xmm6, xmm2, 0x00
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = sse_max(a, b); } }  // 000501B6 maxps xmm6, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = 1.0f / b; } }  // 000501B9 rcpps xmm7, xmm6
    c.edx = R32(c.esp + 0xB0u);  // 000501BC mov edx, [esp+0xB0]
    c.eax = R32(c.esp + 0xB4u);  // 000501C3 mov eax, [esp+0xB4]
    M128(c.esp + 0x150u) = c.xmm[7];  // 000501CA movaps [esp+0x150], xmm7
    MulPs(c.xmm[7], c.xmm[6]);  // 000501D2 mulps xmm7, xmm6
    c.xmm[6] = M128(0x7B6710u);  // 000501D5 movaps xmm6, [0x007B6710]
    SubPs(c.xmm[6], c.xmm[7]);  // 000501DC subps xmm6, xmm7
    c.xmm[7] = c.xmm[6];  // 000501DF movaps xmm7, xmm6
    c.xmm[6] = M128(c.ecx + 0x10u);  // 000501E2 movaps xmm6, [ecx+0x10]
    MulPs(c.xmm[7], M128(c.esp + 0x150u));  // 000501E6 mulps xmm7, [esp+0x150]
    c.ecx = R32(c.esp + 0xB8u);  // 000501EE mov ecx, [esp+0xB8]
    AddPs(c.xmm[6], c.xmm[0]);  // 000501F5 addps xmm6, xmm0
    SubPs(c.xmm[6], c.xmm[0]);  // 000501F8 subps xmm6, xmm0
    SubPs(c.xmm[3], c.xmm[6]);  // 000501FB subps xmm3, xmm6
    SubPs(c.xmm[4], c.xmm[6]);  // 000501FE subps xmm4, xmm6
    SubPs(c.xmm[5], c.xmm[6]);  // 00050201 subps xmm5, xmm6
    c.xmm[6] = c.xmm[3];  // 00050204 movaps xmm6, xmm3
    ShufPs(c.xmm[6], c.xmm[3], 0x10u);  // 00050207 shufps xmm6, xmm3, 0x10
    c.xmm[3] = c.xmm[1];  // 0005020B movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x10u);  // 0005020E shufps xmm3, xmm1, 0x10
    ShufPs(c.xmm[3], c.xmm[6], 0x88u);  // 00050212 shufps xmm3, xmm6, 0x88
    M128(c.esp + 0x250u) = c.xmm[3];  // 00050216 movaps [esp+0x250], xmm3
    c.xmm[3] = c.xmm[4];  // 0005021E movaps xmm3, xmm4
    ShufPs(c.xmm[3], c.xmm[4], 0x10u);  // 00050221 shufps xmm3, xmm4, 0x10
    c.xmm[4] = c.xmm[1];  // 00050225 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0x32u);  // 00050228 shufps xmm4, xmm1, 0x32
    ShufPs(c.xmm[4], c.xmm[3], 0x88u);  // 0005022C shufps xmm4, xmm3, 0x88
    c.xmm[1] = c.xmm[5];  // 00050230 movaps xmm1, xmm5
    ShufPs(c.xmm[1], c.xmm[5], 0x10u);  // 00050233 shufps xmm1, xmm5, 0x10
    M128(c.esp + 0x260u) = c.xmm[4];  // 00050237 movaps [esp+0x260], xmm4
    c.xmm[4] = X86Xmm{};  // 0005023F xorps xmm4, xmm4
    c.xmm[3] = c.xmm[7];  // 00050242 movaps xmm3, xmm7
    ShufPs(c.xmm[3], c.xmm[7], 0x10u);  // 00050245 shufps xmm3, xmm7, 0x10
    ShufPs(c.xmm[3], c.xmm[1], 0x88u);  // 00050249 shufps xmm3, xmm1, 0x88
    c.xmm[1] = M128(c.esp + 0xD0u);  // 0005024D movaps xmm1, [esp+0xD0]
    M128(c.esp + 0x270u) = c.xmm[3];  // 00050255 movaps [esp+0x270], xmm3
    LoadSS(c, 3, R32(0x83EDD8u));  // 0005025D movss xmm3, dword ptr [0x0083EDD8]
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 00050265 shufps xmm3, xmm3, 0x00
    MulPs(c.xmm[1], c.xmm[3]);  // 00050269 mulps xmm1, xmm3
    LoadSS(c, 3, R32(0x83EFE0u));  // 0005026C movss xmm3, dword ptr [0x0083EFE0]
    W32(c.esp + 0x4Cu, c.xmm[4].u[0]);  // 00050274 movss [esp+0x4C], xmm4
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 0005027A movss [esp+0x44], xmm4
    c.xmm[4] = c.xmm[1];  // 00050280 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0x11u);  // 00050283 shufps xmm4, xmm1, 0x11
    c.xmm[5] = c.xmm[1];  // 00050287 movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0x00u);  // 0005028A shufps xmm5, xmm1, 0x00
    M128(c.esp + 0xD0u) = c.xmm[1];  // 0005028E movaps [esp+0xD0], xmm1
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 00050296 movss [esp+0x48], xmm3
    W32(c.esp + 0x40u, c.xmm[3].u[0]);  // 0005029C movss [esp+0x40], xmm3
    c.xmm[3] = M128(c.esp + 0x40u);  // 000502A2 movaps xmm3, [esp+0x40]
    ShufPs(c.xmm[5], c.xmm[4], 0x88u);  // 000502A7 shufps xmm5, xmm4, 0x88
    AddPs(c.xmm[5], c.xmm[3]);  // 000502AB addps xmm5, xmm3
    c.xmm[3] = M128(0x7B66E0u);  // 000502AE movaps xmm3, [0x007B66E0]
    W32(c.esp + 0x280u, c.edx);  // 000502B5 mov [esp+0x280], edx
    c.edx = R32(c.esp + 0xBCu);  // 000502BC mov edx, [esp+0xBC]
    W32(c.esp + 0x284u, c.eax);  // 000502C3 mov [esp+0x284], eax
    c.eax = R32(c.esp + 0xA0u);  // 000502CA mov eax, [esp+0xA0]
    c.xmm[1] = c.xmm[3];  // 000502D1 movaps xmm1, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 000502D4 andnps xmm1, xmm5
    c.xmm[4] = c.xmm[1];  // 000502D7 movaps xmm4, xmm1
    W32(c.esp + 0x288u, c.ecx);  // 000502DA mov [esp+0x288], ecx
    c.ecx = R32(c.esp + 0xA4u);  // 000502E1 mov ecx, [esp+0xA4]
    W32(c.esp + 0x28Cu, c.edx);  // 000502E8 mov [esp+0x28C], edx
    c.edx = R32(c.esp + 0xA8u);  // 000502EF mov edx, [esp+0xA8]
    W32(c.esp + 0x290u, c.eax);  // 000502F6 mov [esp+0x290], eax
    c.eax = R32(c.esp + 0xACu);  // 000502FD mov eax, [esp+0xAC]
    c.xmm[1] = c.xmm[3];  // 00050304 movaps xmm1, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00050307 xorps xmm1, xmm4
    MulPs(c.xmm[1], M128(0x7B6810u));  // 0005030A mulps xmm1, [0x007B6810]
    W32(c.esp + 0x294u, c.ecx);  // 00050311 mov [esp+0x294], ecx
    W32(c.esp + 0x298u, c.edx);  // 00050318 mov [esp+0x298], edx
    W32(c.esp + 0x29Cu, c.eax);  // 0005031F mov [esp+0x29C], eax
    c.xmm[4] = c.xmm[1];  // 00050326 movaps xmm4, xmm1
    SubPs(c.xmm[4], c.xmm[0]);  // 00050329 subps xmm4, xmm0
    AddPs(c.xmm[4], c.xmm[0]);  // 0005032C addps xmm4, xmm0
    SubPs(c.xmm[4], c.xmm[1]);  // 0005032F subps xmm4, xmm1
    SubPs(c.xmm[4], M128(0x7B6820u));  // 00050332 subps xmm4, [0x007B6820]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 00050339 andnps xmm3, xmm4
    c.xmm[1] = c.xmm[3];  // 0005033C movaps xmm1, xmm3
    SubPs(c.xmm[1], M128(0x7B6830u));  // 0005033F subps xmm1, [0x007B6830]
    c.xmm[4] = c.xmm[1];  // 00050346 movaps xmm4, xmm1
    MulPs(c.xmm[4], c.xmm[1]);  // 00050349 mulps xmm4, xmm1
    c.xmm[5] = c.xmm[4];  // 0005034C movaps xmm5, xmm4
    MulPs(c.xmm[5], c.xmm[4]);  // 0005034F mulps xmm5, xmm4
    c.xmm[3] = c.xmm[1];  // 00050352 movaps xmm3, xmm1
    MulPs(c.xmm[3], c.xmm[4]);  // 00050355 mulps xmm3, xmm4
    c.xmm[6] = c.xmm[3];  // 00050358 movaps xmm6, xmm3
    MulPs(c.xmm[6], M128(0x7B6850u));  // 0005035B mulps xmm6, [0x007B6850]
    MulPs(c.xmm[3], c.xmm[5]);  // 00050362 mulps xmm3, xmm5
    MulPs(c.xmm[3], M128(0x7B6870u));  // 00050365 mulps xmm3, [0x007B6870]
    c.xmm[4] = c.xmm[1];  // 0005036C movaps xmm4, xmm1
    MulPs(c.xmm[1], M128(0x7B6840u));  // 0005036F mulps xmm1, [0x007B6840]
    MulPs(c.xmm[4], c.xmm[5]);  // 00050376 mulps xmm4, xmm5
    c.xmm[7] = c.xmm[4];  // 00050379 movaps xmm7, xmm4
    MulPs(c.xmm[7], M128(0x7B6860u));  // 0005037C mulps xmm7, [0x007B6860]
    MulPs(c.xmm[4], c.xmm[5]);  // 00050383 mulps xmm4, xmm5
    MulPs(c.xmm[4], M128(0x7B6880u));  // 00050386 mulps xmm4, [0x007B6880]
    AddPs(c.xmm[4], c.xmm[3]);  // 0005038D addps xmm4, xmm3
    AddPs(c.xmm[4], c.xmm[7]);  // 00050390 addps xmm4, xmm7
    AddPs(c.xmm[4], c.xmm[6]);  // 00050393 addps xmm4, xmm6
    AddPs(c.xmm[4], c.xmm[1]);  // 00050396 addps xmm4, xmm1
    c.xmm[1] = M128(c.esp + 0xD0u);  // 00050399 movaps xmm1, [esp+0xD0]
    M128(c.esp + 0x2A0u) = c.xmm[4];  // 000503A1 movaps [esp+0x2A0], xmm4
    c.xmm[3] = c.xmm[1];  // 000503A9 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x33u);  // 000503AC shufps xmm3, xmm1, 0x33
    c.xmm[4] = c.xmm[1];  // 000503B0 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0x22u);  // 000503B3 shufps xmm4, xmm1, 0x22
    c.xmm[1] = M128(c.esp + 0x40u);  // 000503B7 movaps xmm1, [esp+0x40]
    ShufPs(c.xmm[4], c.xmm[3], 0x88u);  // 000503BC shufps xmm4, xmm3, 0x88
    AddPs(c.xmm[4], c.xmm[1]);  // 000503C0 addps xmm4, xmm1
    c.xmm[1] = M128(0x7B66E0u);  // 000503C3 movaps xmm1, [0x007B66E0]
    c.xmm[3] = c.xmm[1];  // 000503CA movaps xmm3, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000503CD andnps xmm3, xmm4
    c.xmm[4] = c.xmm[3];  // 000503D0 movaps xmm4, xmm3
    c.xmm[3] = c.xmm[1];  // 000503D3 movaps xmm3, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 000503D6 xorps xmm3, xmm4
    MulPs(c.xmm[3], M128(0x7B6810u));  // 000503D9 mulps xmm3, [0x007B6810]
    c.xmm[4] = c.xmm[3];  // 000503E0 movaps xmm4, xmm3
    SubPs(c.xmm[4], c.xmm[0]);  // 000503E3 subps xmm4, xmm0
    AddPs(c.xmm[4], c.xmm[0]);  // 000503E6 addps xmm4, xmm0
    SubPs(c.xmm[4], c.xmm[3]);  // 000503E9 subps xmm4, xmm3
    SubPs(c.xmm[4], M128(0x7B6820u));  // 000503EC subps xmm4, [0x007B6820]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 000503F3 andnps xmm1, xmm4
    SubPs(c.xmm[1], M128(0x7B6830u));  // 000503F6 subps xmm1, [0x007B6830]
    c.xmm[4] = c.xmm[1];  // 000503FD movaps xmm4, xmm1
    MulPs(c.xmm[4], c.xmm[1]);  // 00050400 mulps xmm4, xmm1
    c.xmm[5] = c.xmm[4];  // 00050403 movaps xmm5, xmm4
    MulPs(c.xmm[5], c.xmm[4]);  // 00050406 mulps xmm5, xmm4
    c.xmm[3] = c.xmm[1];  // 00050409 movaps xmm3, xmm1
    MulPs(c.xmm[3], c.xmm[4]);  // 0005040C mulps xmm3, xmm4
    c.xmm[4] = c.xmm[1];  // 0005040F movaps xmm4, xmm1
    MulPs(c.xmm[1], M128(0x7B6840u));  // 00050412 mulps xmm1, [0x007B6840]
    MulPs(c.xmm[4], c.xmm[5]);  // 00050419 mulps xmm4, xmm5
    c.xmm[7] = c.xmm[4];  // 0005041C movaps xmm7, xmm4
    MulPs(c.xmm[7], M128(0x7B6860u));  // 0005041F mulps xmm7, [0x007B6860]
    c.xmm[6] = c.xmm[3];  // 00050426 movaps xmm6, xmm3
    MulPs(c.xmm[6], M128(0x7B6850u));  // 00050429 mulps xmm6, [0x007B6850]
    MulPs(c.xmm[4], c.xmm[5]);  // 00050430 mulps xmm4, xmm5
    MulPs(c.xmm[4], M128(0x7B6880u));  // 00050433 mulps xmm4, [0x007B6880]
    MulPs(c.xmm[3], c.xmm[5]);  // 0005043A mulps xmm3, xmm5
    MulPs(c.xmm[3], M128(0x7B6870u));  // 0005043D mulps xmm3, [0x007B6870]
    AddPs(c.xmm[4], c.xmm[3]);  // 00050444 addps xmm4, xmm3
    AddPs(c.xmm[4], c.xmm[7]);  // 00050447 addps xmm4, xmm7
    AddPs(c.xmm[4], c.xmm[6]);  // 0005044A addps xmm4, xmm6
    AddPs(c.xmm[4], c.xmm[1]);  // 0005044D addps xmm4, xmm1
    c.xmm[1] = c.xmm[2];  // 00050450 movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[2], 0x00u);  // 00050453 shufps xmm1, xmm2, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 00050457 maxps xmm1, [esp+0x130]
    M128(c.esp + 0x2B0u) = c.xmm[4];  // 0005045F movaps [esp+0x2B0], xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = 1.0f / b; } }  // 00050467 rcpps xmm4, xmm1
    c.xmm[3] = c.xmm[4];  // 0005046A movaps xmm3, xmm4
    MulPs(c.xmm[3], c.xmm[1]);  // 0005046D mulps xmm3, xmm1
    c.xmm[1] = c.xmm[3];  // 00050470 movaps xmm1, xmm3
    c.xmm[3] = M128(0x7B6710u);  // 00050473 movaps xmm3, [0x007B6710]
    c.ecx = R32(c.esp + 0x90u);  // 0005047A mov ecx, [esp+0x90]
    c.xmm[5] = c.xmm[3];  // 00050481 movaps xmm5, xmm3
    SubPs(c.xmm[5], c.xmm[1]);  // 00050484 subps xmm5, xmm1
    c.edx = R32(c.esp + 0x94u);  // 00050487 mov edx, [esp+0x94]
    c.xmm[1] = c.xmm[2];  // 0005048E movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[2], 0x00u);  // 00050491 shufps xmm1, xmm2, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 00050495 maxps xmm1, [esp+0x120]
    c.eax = R32(c.esp + 0x98u);  // 0005049D mov eax, [esp+0x98]
    MulPs(c.xmm[5], c.xmm[4]);  // 000504A4 mulps xmm5, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = 1.0f / b; } }  // 000504A7 rcpps xmm4, xmm1
    M128(c.esp + 0x2C0u) = c.xmm[5];  // 000504AA movaps [esp+0x2C0], xmm5
    c.xmm[5] = c.xmm[4];  // 000504B2 movaps xmm5, xmm4
    MulPs(c.xmm[5], c.xmm[1]);  // 000504B5 mulps xmm5, xmm1
    LoadSS(c, 1, R32(0x83EDACu));  // 000504B8 movss xmm1, dword ptr [0x0083EDAC]
    SubPs(c.xmm[3], c.xmm[5]);  // 000504C0 subps xmm3, xmm5
    MulPs(c.xmm[3], c.xmm[4]);  // 000504C3 mulps xmm3, xmm4
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000504C6 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[1], c.xmm[3]);  // 000504CA mulps xmm1, xmm3
    c.xmm[3] = M128(c.esp + 0x90u);  // 000504CD movaps xmm3, [esp+0x90]
    AddPs(c.xmm[3], c.xmm[0]);  // 000504D5 addps xmm3, xmm0
    SubPs(c.xmm[3], c.xmm[0]);  // 000504D8 subps xmm3, xmm0
    c.xmm[0] = M128(c.esp + 0x170u);  // 000504DB movaps xmm0, [esp+0x170]
    c.xmm[4] = c.xmm[0];  // 000504E3 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000504E6 shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[2];  // 000504EA movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 000504ED shufps xmm0, xmm2, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = sse_max(a, b); } }  // 000504F1 maxps xmm4, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 000504F4 minps xmm0, xmm4
    c.xmm[2] = c.xmm[0];  // 000504F7 movaps xmm2, xmm0
    c.xmm[0] = M128(c.esp + 0x160u);  // 000504FA movaps xmm0, [esp+0x160]
    MulPs(c.xmm[0], c.xmm[2]);  // 00050502 mulps xmm0, xmm2
    c.xmm[2] = M128(c.esp + 0x50u);  // 00050505 movaps xmm2, [esp+0x50]
    MulPs(c.xmm[2], M128(c.esp + 0x30u));  // 0005050A mulps xmm2, [esp+0x30]
    M128(c.esp + 0x2D0u) = c.xmm[1];  // 0005050F movaps [esp+0x2D0], xmm1
    LoadSS(c, 1, R32(0x83EC24u));  // 00050517 movss xmm1, dword ptr [0x0083EC24]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0005051F shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 00050523 mulps xmm0, xmm1
    LoadSS(c, 1, R32(0x83EBA8u));  // 00050526 movss xmm1, dword ptr [0x0083EBA8]
    c.xmm[3] = c.xmm[2];  // 0005052E movaps xmm3, xmm2
    c.xmm[2] = M128(c.esp + 0x10u);  // 00050531 movaps xmm2, [esp+0x10]
    W32(c.esp + 0x2E0u, c.ecx);  // 00050536 mov [esp+0x2E0], ecx
    c.ecx = R32(c.esp + 0x9Cu);  // 0005053D mov ecx, [esp+0x9C]
    M128(c.esp + 0x300u) = c.xmm[0];  // 00050544 movaps [esp+0x300], xmm0
    LoadSS(c, 0, R32(0x7B6800u));  // 0005054C movss xmm0, dword ptr [0x007B6800]
    AddPs(c.xmm[2], c.xmm[3]);  // 00050554 addps xmm2, xmm3
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 00050557 shufps xmm1, xmm1, 0x00
    W32(c.esp + 0x2E4u, c.edx);  // 0005055B mov [esp+0x2E4], edx
    c.edx = R32(c.ebx);  // 00050562 mov edx, [ebx]
    W32(c.esp + 0x2ECu, c.ecx);  // 00050564 mov [esp+0x2EC], ecx
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0005056B shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 0005056F mulps xmm2, xmm1
    MulPs(c.xmm[2], c.xmm[0]);  // 00050572 mulps xmm2, xmm0
    c.ecx = c.ebx;  // 00050575 mov ecx, ebx
    W32(c.esp + 0x2E8u, c.eax);  // 00050577 mov [esp+0x2E8], eax
    M128(c.esp + 0x2F0u) = c.xmm[2];  // 0005057E movaps [esp+0x2F0], xmm2
    CallAt(c, R32(c.edx + 0x18u), 0x00050589);  // 00050586 call [edx+0x18]
    Push(c, 0x64u);  // 00050589 push 0x64
    c.ecx = c.eax + 0x60u;  // 0005058B lea ecx, [eax+0x60]
    c.edx = c.esp + 0x184u;  // 0005058E lea edx, [esp+0x184]
    CallAt(c, 0x003E7490, 0x0005059A);  // 00050595 call 0x003E7490
    Push(c, 0x1u);  // 0005059A push 0x01
    c.eax = c.esp + 0x144u;  // 0005059C lea eax, [esp+0x144]
    Push(c, c.eax);  // 000505A3 push eax
    Push(c, 0x0u);  // 000505A4 push 0x00
    CallAt(c, 0x003E7A50, 0x000505AB);  // 000505A6 call 0x003E7A50
    c.edi = Pop(c);  // 000505AB pop edi
    c.esi = Pop(c);  // 000505AC pop esi
    c.ebx = Pop(c);  // 000505AD pop ebx
    c.esp = c.ebp;  // 000505AE mov esp, ebp
    c.ebp = Pop(c);  // 000505B0 pop ebp
    return Ret(c);  // 000505B1 ret
}

// cdWorldBlend_Draw (00051B10): (ecx the draw node) a mesh section drawn with the blended world shader: the light map and layer textures bound, the dynamic light texture (dynamiclight) found once, the lights that reach the mesh taken to its space, the shader pair chosen by the layers and lights, the fog colour, and the section drawn (nglDrawMeshSection)
void cdWorldBlend_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00051B10 push ebp
    c.ebp = c.esp;  // 00051B11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00051B13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1D4u;  // 00051B16 sub esp, 0x1D4
    c.eax = R32(0x901F54u);  // 00051B1C mov eax, [0x00901F54]
    ua = c.eax;
    Push(c, c.ebx);  // 00051B23 push ebx
    Push(c, c.esi);  // 00051B24 push esi
    c.ebx = c.ecx;  // 00051B25 mov ebx, ecx
    Push(c, c.edi);  // 00051B27 push edi
    W32(c.esp + 0x68u, c.ebx);  // 00051B28 mov [esp+0x68], ebx
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 00051B2C mov byte ptr [esp+0x0F], 0x00
    W8(c.esp + 0x2Fu, uint8_t(0x0u));  // 00051B31 mov byte ptr [esp+0x2F], 0x00
    if (ua == 0) {  // 00051B36 jnz 0x00051B5E
        Push(c, 0x7B6F24u);  // 00051B38 push 0x7B6F24
        c.ecx = c.esp + 0x84u;  // 00051B3D lea ecx, [esp+0x84]
        CallAt(c, 0x00011060, 0x00051B49);  // 00051B44 call 0x00011060
        c.eax = c.esp + 0x80u;  // 00051B49 lea eax, [esp+0x80]
        Push(c, c.eax);  // 00051B50 push eax
        CallAt(c, 0x00063570, 0x00051B56);  // 00051B51 call 0x00063570
        c.esp = c.esp + 0x4u;  // 00051B56 add esp, 0x04
        W32(0x901F54u, c.eax);  // 00051B59 mov [0x00901F54], eax
    }
    c.ecx = R32(c.ebx + 0xCu);  // 00051B5E mov ecx, [ebx+0x0C]
    c.eax = R32(c.ecx + 0x88u);  // 00051B61 mov eax, [ecx+0x88]
    W32(c.eax + 0x4u, R32(c.eax + 0x4u) | 0x7000000u);  // 00051B67 or dword ptr [eax+0x04], 0x7000000
    c.edx = R32(c.ebx + 0xCu);  // 00051B6E mov edx, [ebx+0x0C]
    Push(c, c.edx);  // 00051B71 push edx
    CallAt(c, 0x0006FE00, 0x00051B77);  // 00051B72 call 0x0006FE00
    c.eax = R32(0x902E44u);  // 00051B77 mov eax, [0x00902E44]
    c.esi = R32(c.eax + 0x20u);  // 00051B7C mov esi, [eax+0x20]
    c.xmm[2] = M128(0x7B6CE0u);  // 00051B7F movaps xmm2, [0x007B6CE0]
    c.esp = c.esp + 0x4u;  // 00051B86 add esp, 0x04
    W32(c.esp + 0x6Cu, 0x0u);  // 00051B89 mov dword ptr [esp+0x6C], 0x00
    c.edi = c.esp + 0x16Cu;  // 00051B91 lea edi, [esp+0x16C]
    goto loc_00051BA0;  // 00051B98 jmp 0x00051BA0
loc_00051BA0:
    if (c.esi != R32(0x902E44u)) {  // 00051BA6 jz 0x00051CE8
        c.eax = R32(c.ebx + 0xCu);  // 00051BAC mov eax, [ebx+0x0C]
        c.edx = c.eax;  // 00051BAF mov edx, eax
        c.ebx = R32(c.edx);  // 00051BB1 mov ebx, [edx]
        c.ecx = R32(c.eax + 0x88u);  // 00051BB3 mov ecx, [eax+0x88]
        W32(c.esp + 0x30u, c.ebx);  // 00051BB9 mov [esp+0x30], ebx
        c.ebx = R32(c.edx + 0x4u);  // 00051BBD mov ebx, [edx+0x04]
        c.xmm[0] = M128(c.ecx + 0x20u);  // 00051BC0 movaps xmm0, [ecx+0x20]
        W32(c.esp + 0x34u, c.ebx);  // 00051BC4 mov [esp+0x34], ebx
        c.ebx = R32(c.edx + 0x8u);  // 00051BC8 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00051BCB mov edx, [edx+0x0C]
        W32(c.esp + 0x3Cu, c.edx);  // 00051BCE mov [esp+0x3C], edx
        c.edx = c.eax + 0x10u;  // 00051BD2 lea edx, [eax+0x10]
        W32(c.esp + 0x38u, c.ebx);  // 00051BD5 mov [esp+0x38], ebx
        c.ebx = R32(c.edx);  // 00051BD9 mov ebx, [edx]
        W32(c.esp + 0x50u, c.ebx);  // 00051BDB mov [esp+0x50], ebx
        c.ebx = R32(c.edx + 0x4u);  // 00051BDF mov ebx, [edx+0x04]
        W32(c.esp + 0x54u, c.ebx);  // 00051BE2 mov [esp+0x54], ebx
        c.ebx = R32(c.edx + 0x8u);  // 00051BE6 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00051BE9 mov edx, [edx+0x0C]
        W32(c.esp + 0x5Cu, c.edx);  // 00051BEC mov [esp+0x5C], edx
        c.edx = c.eax + 0x20u;  // 00051BF0 lea edx, [eax+0x20]
        W32(c.esp + 0x58u, c.ebx);  // 00051BF3 mov [esp+0x58], ebx
        c.ebx = R32(c.edx);  // 00051BF7 mov ebx, [edx]
        c.xmm[3] = M128(c.esp + 0x50u);  // 00051BF9 movaps xmm3, [esp+0x50]
        W32(c.esp + 0x70u, c.ebx);  // 00051BFE mov [esp+0x70], ebx
        c.ebx = R32(c.edx + 0x4u);  // 00051C02 mov ebx, [edx+0x04]
        W32(c.esp + 0x74u, c.ebx);  // 00051C05 mov [esp+0x74], ebx
        c.ebx = R32(c.edx + 0x8u);  // 00051C09 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00051C0C mov edx, [edx+0x0C]
        W32(c.esp + 0x7Cu, c.edx);  // 00051C0F mov [esp+0x7C], edx
        c.eax = c.eax + 0x30u;  // 00051C13 add eax, 0x30
        c.edx = R32(c.eax);  // 00051C16 mov edx, [eax]
        c.ecx = c.ecx + 0x20u;  // 00051C18 add ecx, 0x20
        W32(c.esp + 0x40u, c.edx);  // 00051C1B mov [esp+0x40], edx
        c.edx = R32(c.eax + 0x4u);  // 00051C1F mov edx, [eax+0x04]
        c.xmm[1] = c.xmm[0];  // 00051C22 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00051C25 shufps xmm1, xmm0, 0xAA
        W32(c.esp + 0x78u, c.ebx);  // 00051C29 mov [esp+0x78], ebx
        c.xmm[2] = M128(c.esp + 0x70u);  // 00051C2D movaps xmm2, [esp+0x70]
        MulPs(c.xmm[2], c.xmm[1]);  // 00051C32 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 00051C35 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00051C38 shufps xmm1, xmm0, 0x55
        MulPs(c.xmm[3], c.xmm[1]);  // 00051C3C mulps xmm3, xmm1
        W32(c.esp + 0x44u, c.edx);  // 00051C3F mov [esp+0x44], edx
        c.edx = R32(c.eax + 0x8u);  // 00051C43 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 00051C46 mov eax, [eax+0x0C]
        c.xmm[1] = c.xmm[0];  // 00051C49 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00051C4C shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(c.esp + 0x30u);  // 00051C50 movaps xmm0, [esp+0x30]
        MulPs(c.xmm[0], c.xmm[1]);  // 00051C55 mulps xmm0, xmm1
        c.ecx = c.esp + 0x80u;  // 00051C58 lea ecx, [esp+0x80]
        W32(c.esp + 0x48u, c.edx);  // 00051C5F mov [esp+0x48], edx
        Push(c, c.ecx);  // 00051C63 push ecx
        W32(c.esp + 0x50u, c.eax);  // 00051C64 mov [esp+0x50], eax
        c.xmm[1] = M128(c.esp + 0x44u);  // 00051C68 movaps xmm1, [esp+0x44]
        AddPs(c.xmm[1], c.xmm[0]);  // 00051C6D addps xmm1, xmm0
        c.edx = c.esp + 0x1A4u;  // 00051C70 lea edx, [esp+0x1A4]
        AddPs(c.xmm[1], c.xmm[3]);  // 00051C77 addps xmm1, xmm3
        Push(c, c.esi);  // 00051C7A push esi
        AddPs(c.xmm[1], c.xmm[2]);  // 00051C7B addps xmm1, xmm2
        Push(c, c.edx);  // 00051C7E push edx
        M128(c.esp + 0x8Cu) = c.xmm[1];  // 00051C7F movaps [esp+0x8C], xmm1
        CallAt(c, 0x0006F850, 0x00051C8C);  // 00051C87 call 0x0006F850
        c.xmm[2] = M128(0x7B6CE0u);  // 00051C8C movaps xmm2, [0x007B6CE0]
        c.ecx = c.eax;  // 00051C93 mov ecx, eax
        c.edx = R32(c.ecx);  // 00051C95 mov edx, [ecx]
        W32(c.esp + 0x1Cu, c.edx);  // 00051C97 mov [esp+0x1C], edx
        c.edx = R32(c.ecx + 0x4u);  // 00051C9B mov edx, [ecx+0x04]
        W32(c.esp + 0x20u, c.edx);  // 00051C9E mov [esp+0x20], edx
        c.edx = R32(c.ecx + 0x8u);  // 00051CA2 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 00051CA5 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x24u, c.edx);  // 00051CA8 mov [esp+0x24], edx
        W32(c.esp + 0x28u, c.ecx);  // 00051CAC mov [esp+0x28], ecx
        c.xmm[0] = M128(c.esp + 0x1Cu);  // 00051CB0 movaps xmm0, [esp+0x1C]
        c.xmm[1] = c.xmm[0];  // 00051CB5 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[2], 0x0Au);  // 00051CB8 shufps xmm1, xmm2, 0x0A
        ShufPs(c.xmm[0], c.xmm[1], 0x84u);  // 00051CBC shufps xmm0, xmm1, 0x84
        M128(c.edi + 0xFFFFFFF4u) = c.xmm[0];  // 00051CC0 movups [edi-0x0C], xmm0
        c.edx = R32(c.eax + 0x24u);  // 00051CC4 mov edx, [eax+0x24]
        c.esp = c.esp + 0xCu;  // 00051CC7 add esp, 0x0C
        W32(c.edi, c.edx);  // 00051CCA mov [edi], edx
        c.eax = R32(c.esp + 0x6Cu);  // 00051CCC mov eax, [esp+0x6C]
        c.esi = R32(c.esi + 0x20u);  // 00051CD0 mov esi, [esi+0x20]
        c.ebx = R32(c.esp + 0x68u);  // 00051CD3 mov ebx, [esp+0x68]
        c.eax = c.eax + 1u;  // 00051CD7 inc eax
        c.edi = c.edi + 0x10u;  // 00051CD8 add edi, 0x10
        ua = c.eax; ub = 0x4u;
        W32(c.esp + 0x6Cu, c.eax);  // 00051CDE mov [esp+0x6C], eax
        if (int32_t(ua) < int32_t(ub)) goto loc_00051BA0;  // 00051CE2 jl 0x00051BA0
    }
    c.ecx = R32(0x902E44u);  // 00051CE8 mov ecx, [0x00902E44]
    c.eax = R32(c.ecx + 0x30u);  // 00051CEE mov eax, [ecx+0x30]
    c.ecx = c.ecx + 0x30u;  // 00051CF1 add ecx, 0x30
    c.edi = 0u;  // 00051CF4 xor edi, edi
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x68u, c.edi);  // 00051CF8 mov [esp+0x68], edi
    if (ua == ub) goto loc_00051FD1;  // 00051CFC jz 0x00051FD1
    c.ecx = R32(c.eax + 0x2Cu);  // 00051D02 mov ecx, [eax+0x2C]
    c.eax = R32(c.ebx + 0xCu);  // 00051D05 mov eax, [ebx+0x0C]
    c.esi = c.eax;  // 00051D08 mov esi, eax
    c.edi = R32(c.esi);  // 00051D0A mov edi, [esi]
    c.edx = R32(c.eax + 0x88u);  // 00051D0C mov edx, [eax+0x88]
    W32(c.esp + 0x30u, c.edi);  // 00051D12 mov [esp+0x30], edi
    c.edi = R32(c.esi + 0x4u);  // 00051D16 mov edi, [esi+0x04]
    W32(c.esp + 0x34u, c.edi);  // 00051D19 mov [esp+0x34], edi
    c.edi = R32(c.esi + 0x8u);  // 00051D1D mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00051D20 mov esi, [esi+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 00051D23 mov [esp+0x3C], esi
    c.esi = c.eax + 0x10u;  // 00051D27 lea esi, [eax+0x10]
    W32(c.esp + 0x38u, c.edi);  // 00051D2A mov [esp+0x38], edi
    c.edi = R32(c.esi);  // 00051D2E mov edi, [esi]
    c.xmm[0] = M128(c.edx + 0x20u);  // 00051D30 movaps xmm0, [edx+0x20]
    W32(c.esp + 0x40u, c.edi);  // 00051D34 mov [esp+0x40], edi
    c.edi = R32(c.esi + 0x4u);  // 00051D38 mov edi, [esi+0x04]
    W32(c.esp + 0x44u, c.edi);  // 00051D3B mov [esp+0x44], edi
    c.edi = R32(c.esi + 0x8u);  // 00051D3F mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00051D42 mov esi, [esi+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 00051D45 mov [esp+0x4C], esi
    c.esi = c.eax + 0x20u;  // 00051D49 lea esi, [eax+0x20]
    W32(c.esp + 0x48u, c.edi);  // 00051D4C mov [esp+0x48], edi
    c.edi = R32(c.esi);  // 00051D50 mov edi, [esi]
    c.xmm[4] = M128(c.esp + 0x40u);  // 00051D52 movaps xmm4, [esp+0x40]
    W32(c.esp + 0x10u, c.edi);  // 00051D57 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 00051D5B mov edi, [esi+0x04]
    c.eax = c.eax + 0x30u;  // 00051D5E add eax, 0x30
    W32(c.esp + 0x14u, c.edi);  // 00051D61 mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 00051D65 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00051D68 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00051D6B mov [esp+0x1C], esi
    c.esi = R32(c.eax);  // 00051D6F mov esi, [eax]
    W32(c.esp + 0x50u, c.esi);  // 00051D71 mov [esp+0x50], esi
    c.esi = R32(c.eax + 0x4u);  // 00051D75 mov esi, [eax+0x04]
    W32(c.esp + 0x54u, c.esi);  // 00051D78 mov [esp+0x54], esi
    c.esi = R32(c.eax + 0x8u);  // 00051D7C mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00051D7F mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 00051D82 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00051D85 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x5Cu, c.eax);  // 00051D89 mov [esp+0x5C], eax
    W32(c.esp + 0x18u, c.edi);  // 00051D8D mov [esp+0x18], edi
    c.xmm[3] = M128(c.esp + 0x10u);  // 00051D91 movaps xmm3, [esp+0x10]
    MulPs(c.xmm[3], c.xmm[1]);  // 00051D96 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00051D99 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00051D9C shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[4], c.xmm[1]);  // 00051DA0 mulps xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 00051DA3 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00051DA6 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x30u);  // 00051DAA movaps xmm0, [esp+0x30]
    MulPs(c.xmm[0], c.xmm[1]);  // 00051DAF mulps xmm0, xmm1
    W32(c.esp + 0x58u, c.esi);  // 00051DB2 mov [esp+0x58], esi
    c.xmm[1] = M128(c.esp + 0x50u);  // 00051DB6 movaps xmm1, [esp+0x50]
    c.eax = c.ecx + 0xA0u;  // 00051DBB lea eax, [ecx+0xA0]
    c.esi = R32(c.eax);  // 00051DC1 mov esi, [eax]
    AddPs(c.xmm[1], c.xmm[0]);  // 00051DC3 addps xmm1, xmm0
    W32(c.esp + 0x10u, c.esi);  // 00051DC6 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 00051DCA mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00051DCD mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 00051DD1 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00051DD4 mov eax, [eax+0x0C]
    c.xmm[0] = c.xmm[1];  // 00051DD7 movaps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[4]);  // 00051DDA addps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[3]);  // 00051DDD addps xmm0, xmm3
    W32(c.esp + 0x1Cu, c.eax);  // 00051DE0 mov [esp+0x1C], eax
    SetLow8(c.eax, uint32_t(R8(0x95F6D1u)));  // 00051DE4 mov al, byte ptr [0x0095F6D1]
    W32(c.esp + 0x18u, c.esi);  // 00051DE9 mov [esp+0x18], esi
    c.xmm[1] = M128(c.esp + 0x10u);  // 00051DED movaps xmm1, [esp+0x10]
    c.xmm[3] = c.xmm[1];  // 00051DF2 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[2], 0x0Au);  // 00051DF5 shufps xmm3, xmm2, 0x0A
    ShufPs(c.xmm[1], c.xmm[3], 0x84u);  // 00051DF9 shufps xmm1, xmm3, 0x84
    c.xmm[3] = c.xmm[0];  // 00051DFD movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[2], 0x0Au);  // 00051E00 shufps xmm3, xmm2, 0x0A
    ShufPs(c.xmm[0], c.xmm[3], 0x84u);  // 00051E04 shufps xmm0, xmm3, 0x84
    SubPs(c.xmm[0], c.xmm[1]);  // 00051E08 subps xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x30u));  // 00051E0B movss xmm1, dword ptr [edx+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x8DB19Cu));  // 00051E10 addss xmm1, [0x008DB19C]
    M128(c.esp + 0x10u) = c.xmm[0];  // 00051E18 movaps [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 00051E1D xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00051E20 movss [esp+0x18], xmm0
    if ((c.eax & 0xFF) == 0) {  // 00051E28 jnz 0x00051E69
        c.xmm[0] = M128(c.esp + 0x10u);  // 00051E2A movaps xmm0, [esp+0x10]
        MulPs(c.xmm[0], c.xmm[0]);  // 00051E2F mulps xmm0, xmm0
        c.xmm[3] = c.xmm[0];  // 00051E32 movaps xmm3, xmm0
        c.xmm[4] = c.xmm[0];  // 00051E35 movaps xmm4, xmm0
        ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 00051E38 shufps xmm3, xmm0, 0xAA
        ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 00051E3C shufps xmm4, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00051E40 addss xmm0, xmm4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00051E44 addss xmm0, xmm3
        M128(c.esp + 0x80u) = c.xmm[0];  // 00051E48 movaps [esp+0x80], xmm0
        c.xmm[0] = c.xmm[1];  // 00051E50 movaps xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00051E53 mulss xmm0, xmm1
        LoadSS(c, 1, R32(c.esp + 0x80u));  // 00051E57 movss xmm1, dword ptr [esp+0x80]
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00051FCD;  // 00051E63 jnbe 0x00051FCD
    }
    c.edi = R32(c.ecx + 0x88u);  // 00051E69 mov edi, [ecx+0x88]
    c.edx = c.ecx;  // 00051E6F mov edx, ecx
    c.eax = R32(c.edx);  // 00051E71 mov eax, [edx]
    W32(c.esp + 0x40u, c.eax);  // 00051E73 mov [esp+0x40], eax
    c.eax = R32(c.edx + 0x4u);  // 00051E77 mov eax, [edx+0x04]
    W32(c.esp + 0x44u, c.eax);  // 00051E7A mov [esp+0x44], eax
    c.eax = R32(c.edx + 0x8u);  // 00051E7E mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00051E81 mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.eax);  // 00051E84 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.edx);  // 00051E88 mov [esp+0x4C], edx
    c.eax = c.ecx + 0x10u;  // 00051E8C lea eax, [ecx+0x10]
    c.edx = R32(c.eax);  // 00051E8F mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00051E91 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 00051E95 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00051E98 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 00051E9C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00051E9F mov eax, [eax+0x0C]
    c.xmm[3] = M128(c.esp + 0x40u);  // 00051EA2 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x18u, c.edx);  // 00051EA7 mov [esp+0x18], edx
    c.edx = c.ecx + 0x20u;  // 00051EAB lea edx, [ecx+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 00051EAE mov [esp+0x1C], eax
    c.eax = R32(c.edx);  // 00051EB2 mov eax, [edx]
    c.xmm[5] = M128(c.esp + 0x10u);  // 00051EB4 movaps xmm5, [esp+0x10]
    W32(c.esp + 0x50u, c.eax);  // 00051EB9 mov [esp+0x50], eax
    c.eax = R32(c.edx + 0x4u);  // 00051EBD mov eax, [edx+0x04]
    W32(c.esp + 0x54u, c.eax);  // 00051EC0 mov [esp+0x54], eax
    c.eax = R32(c.edx + 0x8u);  // 00051EC4 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00051EC7 mov edx, [edx+0x0C]
    c.ecx = c.ecx + 0x30u;  // 00051ECA add ecx, 0x30
    W32(c.esp + 0x58u, c.eax);  // 00051ECD mov [esp+0x58], eax
    c.eax = R32(c.ecx);  // 00051ED1 mov eax, [ecx]
    W32(c.esp + 0x5Cu, c.edx);  // 00051ED3 mov [esp+0x5C], edx
    c.edx = R32(c.ecx + 0x4u);  // 00051ED7 mov edx, [ecx+0x04]
    c.xmm[4] = M128(c.esp + 0x50u);  // 00051EDA movaps xmm4, [esp+0x50]
    W32(c.esp + 0x30u, c.eax);  // 00051EDF mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x8u);  // 00051EE3 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00051EE6 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x34u, c.edx);  // 00051EE9 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 00051EED mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 00051EF1 mov [esp+0x3C], ecx
    c.xmm[6] = M128(c.esp + 0x30u);  // 00051EF5 movaps xmm6, [esp+0x30]
    c.xmm[0] = c.xmm[3];  // 00051EFA movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[5], 0x44u);  // 00051EFD shufps xmm0, xmm5, 0x44
    c.xmm[7] = c.xmm[0];  // 00051F01 movaps xmm7, xmm0
    c.xmm[1] = c.xmm[4];  // 00051F04 movaps xmm1, xmm4
    ShufPs(c.xmm[1], c.xmm[6], 0x44u);  // 00051F07 shufps xmm1, xmm6, 0x44
    ShufPs(c.xmm[7], c.xmm[1], 0x88u);  // 00051F0B shufps xmm7, xmm1, 0x88
    M128(c.esp + 0x10u) = c.xmm[7];  // 00051F0F movaps [esp+0x10], xmm7
    c.edx = R32(c.esp + 0x10u);  // 00051F14 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 00051F18 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 00051F1C mov ecx, [esp+0x18]
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 00051F20 shufps xmm0, xmm1, 0xDD
    c.xmm[1] = M128(0x7B6D30u);  // 00051F24 movaps xmm1, [0x007B6D30]
    M128(c.esp + 0x40u) = c.xmm[0];  // 00051F2B movaps [esp+0x40], xmm0
    W32(c.esp + 0xF0u, c.edx);  // 00051F30 mov [esp+0xF0], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00051F37 mov edx, [esp+0x1C]
    W32(c.esp + 0xF4u, c.eax);  // 00051F3B mov [esp+0xF4], eax
    c.eax = R32(c.esp + 0x40u);  // 00051F42 mov eax, [esp+0x40]
    W32(c.esp + 0xF8u, c.ecx);  // 00051F46 mov [esp+0xF8], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00051F4D mov ecx, [esp+0x44]
    ShufPs(c.xmm[4], c.xmm[6], 0xAAu);  // 00051F51 shufps xmm4, xmm6, 0xAA
    ShufPs(c.xmm[3], c.xmm[5], 0xAAu);  // 00051F55 shufps xmm3, xmm5, 0xAA
    ShufPs(c.xmm[3], c.xmm[4], 0x88u);  // 00051F59 shufps xmm3, xmm4, 0x88
    M128(c.esp + 0x30u) = c.xmm[3];  // 00051F5D movaps [esp+0x30], xmm3
    W32(c.esp + 0xFCu, c.edx);  // 00051F62 mov [esp+0xFC], edx
    c.edx = R32(c.esp + 0x48u);  // 00051F69 mov edx, [esp+0x48]
    W32(c.esp + 0x100u, c.eax);  // 00051F6D mov [esp+0x100], eax
    c.eax = R32(c.esp + 0x4Cu);  // 00051F74 mov eax, [esp+0x4C]
    W32(c.esp + 0x104u, c.ecx);  // 00051F78 mov [esp+0x104], ecx
    c.ecx = R32(c.esp + 0x30u);  // 00051F7F mov ecx, [esp+0x30]
    W32(c.esp + 0x108u, c.edx);  // 00051F83 mov [esp+0x108], edx
    c.edx = R32(c.esp + 0x34u);  // 00051F8A mov edx, [esp+0x34]
    W32(c.esp + 0x10Cu, c.eax);  // 00051F8E mov [esp+0x10C], eax
    c.eax = R32(c.esp + 0x38u);  // 00051F95 mov eax, [esp+0x38]
    W32(c.esp + 0x110u, c.ecx);  // 00051F99 mov [esp+0x110], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00051FA0 mov ecx, [esp+0x3C]
    c.xmm[0] = c.xmm[2];  // 00051FA4 movaps xmm0, xmm2
    W32(c.esp + 0x114u, c.edx);  // 00051FA7 mov [esp+0x114], edx
    W32(c.esp + 0x118u, c.eax);  // 00051FAE mov [esp+0x118], eax
    W32(c.esp + 0x11Cu, c.ecx);  // 00051FB5 mov [esp+0x11C], ecx
    ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 00051FBC shufps xmm0, xmm2, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 00051FC0 mulps xmm1, xmm0
    M128(c.esp + 0x120u) = c.xmm[1];  // 00051FC3 movaps [esp+0x120], xmm1
    goto loc_00051FD1;  // 00051FCB jmp 0x00051FD1
loc_00051FCD:
    c.edi = R32(c.esp + 0x68u);  // 00051FCD mov edi, [esp+0x68]
loc_00051FD1:
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 00051FD1 mov al, byte ptr [0x00902F58]
    if ((c.eax & 0xFF) != 0) {  // 00051FD8 jz 0x00051FED
        c.edx = 0u;  // 00051FDA xor edx, edx
        c.ecx = 0x40300u;  // 00051FDC mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00051FE6);  // 00051FE1 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x0u));  // 00051FE6 mov byte ptr [0x00902F58], 0x00
    }
    c.eax = R32(0x902F60u);  // 00051FED mov eax, [0x00902F60]
    if (c.eax != 0) {  // 00051FF4 jz 0x0005200C
        c.edx = 0u;  // 00051FF6 xor edx, edx
        c.ecx = 0x40340u;  // 00051FF8 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x00052002);  // 00051FFD call 0x003E89F0
        W32(0x902F60u, 0x0u);  // 00052002 mov dword ptr [0x00902F60], 0x00
    }
    c.eax = R32(0x902F5Cu);  // 0005200C mov eax, [0x00902F5C]
    c.esi = 0x206u;  // 00052011 mov esi, 0x206
    if (c.eax != c.esi) {  // 00052018 jz 0x0005202C
        c.edx = c.esi;  // 0005201A mov edx, esi
        c.ecx = 0x4033Cu;  // 0005201C mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x00052026);  // 00052021 call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 00052026 mov [0x00902F5C], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0005202C mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 00052033 jz 0x00052048
        c.edx = 0u;  // 00052035 xor edx, edx
        c.ecx = 0x40304u;  // 00052037 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00052041);  // 0005203C call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 00052041 mov byte ptr [0x00902F64], 0x00
    }
    c.eax = R32(0x902FACu);  // 00052048 mov eax, [0x00902FAC]
    if (c.eax != 0) {  // 0005204F jz 0x00052062
        Push(c, 0x0u);  // 00052051 push 0x00
        CallAt(c, 0x003E80F0, 0x00052058);  // 00052053 call 0x003E80F0
        W32(0x902FACu, 0x0u);  // 00052058 mov dword ptr [0x00902FAC], 0x00
    }
    c.edx = R32(c.ebx + 0x14u);  // 00052062 mov edx, [ebx+0x14]
    c.eax = R32(c.edx + 0x1Cu);  // 00052065 mov eax, [edx+0x1C]
    Push(c, 0x3u);  // 00052068 push 0x03
    Push(c, 0x2u);  // 0005206A push 0x02
    Push(c, c.eax);  // 0005206C push eax
    Push(c, 0x0u);  // 0005206D push 0x00
    CallAt(c, 0x0006A760, 0x00052074);  // 0005206F call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00052074 mov eax, [0x003F8320]
    c.esi = 0x1u;  // 00052079 mov esi, 0x01
    c.eax = c.eax | c.esi;  // 0005207E or eax, esi
    W32(0x3F5C68u, c.esi);  // 00052080 mov [0x003F5C68], esi
    W32(0x3F8320u, c.eax);  // 00052086 mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.esi);  // 0005208B mov [0x003F5C6C], esi
    c.ecx = R32(c.ebx + 0x14u);  // 00052091 mov ecx, [ebx+0x14]
    c.edx = R32(c.ecx + 0x24u);  // 00052094 mov edx, [ecx+0x24]
    Push(c, 0x3u);  // 00052097 push 0x03
    Push(c, 0x2u);  // 00052099 push 0x02
    Push(c, c.edx);  // 0005209B push edx
    Push(c, c.esi);  // 0005209C push esi
    CallAt(c, 0x0006A760, 0x000520A2);  // 0005209D call 0x0006A760
    c.edx = R32(0x3F8320u);  // 000520A2 mov edx, [0x003F8320]
    c.edx = c.edx | 0x2u;  // 000520A8 or edx, 0x02
    W32(0x3F5CE8u, c.esi);  // 000520AB mov [0x003F5CE8], esi
    W32(0x3F8320u, c.edx);  // 000520B1 mov [0x003F8320], edx
    W32(0x3F5CECu, c.esi);  // 000520B7 mov [0x003F5CEC], esi
    c.eax = R32(c.ebx + 0x14u);  // 000520BD mov eax, [ebx+0x14]
    c.eax = R32(c.eax + 0x2Cu);  // 000520C0 mov eax, [eax+0x2C]
    c.esp = c.esp + 0x20u;  // 000520C3 add esp, 0x20
    if (c.eax != 0) {  // 000520C8 jz 0x000520FC
        Push(c, 0x3u);  // 000520CA push 0x03
        Push(c, 0x2u);  // 000520CC push 0x02
        Push(c, c.eax);  // 000520CE push eax
        Push(c, 0x2u);  // 000520CF push 0x02
        CallAt(c, 0x0006A760, 0x000520D6);  // 000520D1 call 0x0006A760
        c.ecx = R32(0x3F8320u);  // 000520D6 mov ecx, [0x003F8320]
        c.esp = c.esp + 0x10u;  // 000520DC add esp, 0x10
        c.eax = 0x3u;  // 000520DF mov eax, 0x03
        c.ecx = c.ecx | 0x4u;  // 000520E4 or ecx, 0x04
        W32(0x3F5D68u, c.eax);  // 000520E7 mov [0x003F5D68], eax
        W32(0x3F8320u, c.ecx);  // 000520EC mov [0x003F8320], ecx
        W32(0x3F5D6Cu, c.eax);  // 000520F2 mov [0x003F5D6C], eax
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 000520F7 mov byte ptr [esp+0x0F], 0x01
    }
    if (c.edi != 0) {  // 000520FE jz 0x0005213B
        Push(c, 0x3u);  // 00052100 push 0x03
        Push(c, 0x2u);  // 00052102 push 0x02
        Push(c, c.edi);  // 00052104 push edi
        Push(c, 0x3u);  // 00052105 push 0x03
        CallAt(c, 0x0006A760, 0x0005210C);  // 00052107 call 0x0006A760
        c.edx = R32(0x3F8320u);  // 0005210C mov edx, [0x003F8320]
        c.esp = c.esp + 0x10u;  // 00052112 add esp, 0x10
        c.eax = 0x4u;  // 00052115 mov eax, 0x04
        Push(c, 0x0u);  // 0005211A push 0x00
        c.edx = c.edx | 0x8u;  // 0005211C or edx, 0x08
        Push(c, 0x3u);  // 0005211F push 0x03
        W32(0x3F5DE8u, c.eax);  // 00052121 mov [0x003F5DE8], eax
        W32(0x3F8320u, c.edx);  // 00052126 mov [0x003F8320], edx
        W32(0x3F5DECu, c.eax);  // 0005212C mov [0x003F5DEC], eax
        CallAt(c, 0x003E8BA0, 0x00052136);  // 00052131 call 0x003E8BA0
        W8(c.esp + 0x2Fu, uint8_t(0x1u));  // 00052136 mov byte ptr [esp+0x2F], 0x01
    }
    CallAt(c, 0x00045620, 0x00052140);  // 0005213B call 0x00045620
    if (c.eax == c.esi) {  // 00052142 jnz 0x00052149
        W8(c.esp + 0xFu, uint8_t(0x0u));  // 00052144 mov byte ptr [esp+0x0F], 0x00
    }
    c.esi = uint32_t(R8(c.esp + 0x2Fu));  // 00052149 movzx esi, byte ptr [esp+0x2F]
    c.ecx = c.esi * 8 + 0x9021B4u;  // 0005214E lea ecx, [esi*8+0x9021B4]
    Push(c, c.ecx);  // 00052155 push ecx
    CallAt(c, 0x000760C0, 0x0005215B);  // 00052156 call 0x000760C0
    c.edx = uint32_t(R8(c.esp + 0x13u));  // 0005215B movzx edx, byte ptr [esp+0x13]
    c.eax = c.esi + c.edx * 2;  // 00052160 lea eax, [esi+edx*2]
    c.ecx = c.eax * 4 + 0x9021D4u;  // 00052163 lea ecx, [eax*4+0x9021D4]
    Push(c, c.ecx);  // 0005216A push ecx
    CallAt(c, 0x000760A0, 0x00052170);  // 0005216B call 0x000760A0
    c.edx = R32(c.ebx + 0xCu);  // 00052170 mov edx, [ebx+0x0C]
    c.eax = R32(0x90259Cu);  // 00052173 mov eax, [0x0090259C]
    LoadSS(c, 0, R32(0x8DB198u));  // 00052178 movss xmm0, dword ptr [0x008DB198]
    LoadSS(c, 3, R32(0x83EB20u));  // 00052180 movss xmm3, dword ptr [0x0083EB20]
    c.esi = c.edx + 0x40u;  // 00052188 lea esi, [edx+0x40]
    c.ecx = 0x10u;  // 0005218B mov ecx, 0x10
    c.edi = c.esp + 0xB8u;  // 00052190 lea edi, [esp+0xB8]
    x86_rep_movs(c, kernel::g_base, 4);  // 00052197 rep movsd
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 00052199 movss [esp+0x138], xmm0
    LoadSS(c, 0, R32(c.eax + 0x390u));  // 000521A2 movss xmm0, dword ptr [eax+0x390]
    LoadSS(c, 2, R32(c.eax + 0x394u));  // 000521AA movss xmm2, dword ptr [eax+0x394]
    LoadSS(c, 1, R32(c.eax + 0x388u));  // 000521B2 movss xmm1, dword ptr [eax+0x388]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000521BA subss xmm2, xmm0
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 000521BE movss [esp+0x24], xmm2
    LoadSS(c, 2, R32(c.eax + 0x38Cu));  // 000521C4 movss xmm2, dword ptr [eax+0x38C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 000521CC subss xmm2, xmm1
    c.esi = c.eax + 0x100u;  // 000521D0 lea esi, [eax+0x100]
    c.esp = c.esp + 0x8u;  // 000521D6 add esp, 0x08
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[2].f[0];  // 000521D9 divss xmm3, xmm2
    c.eax = c.esp + 0x1A0u;  // 000521DD lea eax, [esp+0x1A0]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 000521E4 movss [esp+0x18], xmm3
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 000521EA movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000521F0 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 000521F6 movaps xmm0, [esp+0x10]
    Push(c, c.eax);  // 000521FB push eax
    c.ecx = c.edx;  // 000521FC mov ecx, edx
    M128(c.esp + 0x144u) = c.xmm[0];  // 000521FE movaps [esp+0x144], xmm0
    CallAt(c, 0x00049750, 0x0005220B);  // 00052206 call 0x00049750
    c.ecx = c.eax;  // 0005220B mov ecx, eax
    c.edx = R32(c.ecx);  // 0005220D mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0005220F mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 00052213 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00052216 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0005221A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0005221D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00052220 mov [esp+0x38], edx
    c.xmm[0] = M128(c.esi);  // 00052224 movaps xmm0, [esi]
    W32(c.esp + 0x3Cu, c.ecx);  // 00052227 mov [esp+0x3C], ecx
    c.edx = c.eax + 0x10u;  // 0005222B lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 0005222E mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 00052230 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00052234 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00052237 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0005223B mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0005223E mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 00052241 mov [esp+0x48], ecx
    c.ecx = c.eax + 0x20u;  // 00052245 lea ecx, [eax+0x20]
    W32(c.esp + 0x4Cu, c.edx);  // 00052248 mov [esp+0x4C], edx
    c.edx = R32(c.ecx);  // 0005224C mov edx, [ecx]
    c.xmm[3] = M128(c.esp + 0x40u);  // 0005224E movaps xmm3, [esp+0x40]
    W32(c.esp + 0x10u, c.edx);  // 00052253 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 00052257 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0005225A mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0005225E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00052261 mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x30u;  // 00052264 add eax, 0x30
    W32(c.esp + 0x18u, c.edx);  // 00052267 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 0005226B mov edx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0005226D mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00052271 mov ecx, [eax+0x04]
    c.xmm[2] = M128(c.esp + 0x10u);  // 00052274 movaps xmm2, [esp+0x10]
    W32(c.esp + 0x50u, c.edx);  // 00052279 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 0005227D mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00052280 mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 00052283 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00052286 shufps xmm1, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 0005228A mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0005228D movaps xmm1, xmm0
    W32(c.esp + 0x54u, c.ecx);  // 00052290 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 00052294 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 00052298 mov [esp+0x5C], eax
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 0005229C shufps xmm1, xmm0, 0x55
    c.esi = R32(c.ebx + 0xCu);  // 000522A0 mov esi, [ebx+0x0C]
    MulPs(c.xmm[3], c.xmm[1]);  // 000522A3 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000522A6 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000522A9 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x30u);  // 000522AD movaps xmm0, [esp+0x30]
    MulPs(c.xmm[0], c.xmm[1]);  // 000522B2 mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x50u);  // 000522B5 movaps xmm1, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[0]);  // 000522BA addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000522BD movaps xmm0, xmm1
    c.xmm[1] = M128(0x7B6CE0u);  // 000522C0 movaps xmm1, [0x007B6CE0]
    AddPs(c.xmm[0], c.xmm[3]);  // 000522C7 addps xmm0, xmm3
    AddPs(c.xmm[0], c.xmm[2]);  // 000522CA addps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000522CD movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 000522D0 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 000522D4 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x150u) = c.xmm[0];  // 000522D8 movaps [esp+0x150], xmm0
    c.xmm[0] = X86Xmm{};  // 000522E0 xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000522E3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000522E9 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 000522EF movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000522F7 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 000522FD movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00052305 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0005230B movaps xmm0, [esp+0x10]
    M128(c.esp + 0xA0u) = c.xmm[0];  // 00052310 movaps [esp+0xA0], xmm0
    c.esi = c.esi + 0x40u;  // 00052318 add esi, 0x40
    c.ecx = 0x10u;  // 0005231B mov ecx, 0x10
    c.edi = c.esp + 0xB0u;  // 00052320 lea edi, [esp+0xB0]
    x86_rep_movs(c, kernel::g_base, 4);  // 00052327 rep movsd
    Push(c, 0x40u);  // 00052329 push 0x40
    c.edx = c.esp + 0xA4u;  // 0005232B lea edx, [esp+0xA4]
    c.ecx = 0x6u;  // 00052332 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0005233C);  // 00052337 call 0x003E7490
    c.ecx = R32(0x90259Cu);  // 0005233C mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 00052342 movss xmm0, dword ptr [0x0083EB8C]
    c.xmm[1] = M128(c.ecx + 0x3A0u);  // 0005234A movaps xmm1, [ecx+0x3A0]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00052351 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 00052355 mulps xmm1, xmm0
    M128(c.esp + 0x10u) = c.xmm[1];  // 00052358 movaps [esp+0x10], xmm1
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0005235D fld [esp+0x1C]
    CallAt(c, 0x001F0BF4, 0x00052366);  // 00052361 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 00052366 fld [esp+0x10]
    c.esi = c.eax;  // 0005236A mov esi, eax
    c.esi = c.esi << 8u;  // 0005236C shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00052374);  // 0005236F call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 00052374 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 00052378 or esi, eax
    c.esi = c.esi << 8u;  // 0005237A shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00052382);  // 0005237D call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 00052382 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 00052386 or esi, eax
    c.esi = c.esi << 8u;  // 00052388 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00052390);  // 0005238B call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 00052390 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 00052398 jz 0x000523A6
        Push(c, c.esi);  // 0005239A push esi
        CallAt(c, 0x003E8090, 0x000523A0);  // 0005239B call 0x003E8090
        W32(0x902F94u, c.esi);  // 000523A0 mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 000523AD jz 0x000523CA
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 000523AF or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x1u);  // 000523B9 mov dword ptr [0x003F8498], 0x01
        W8(0x902F93u, uint8_t(0x1u));  // 000523C3 mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.ebx + 0x10u);  // 000523CA mov edx, [ebx+0x10]
    Push(c, c.edx);  // 000523CD push edx
    CallAt(c, 0x00078890, 0x000523D3);  // 000523CE call 0x00078890
    c.edi = R32(c.esp + 0x70u);  // 000523D3 mov edi, [esp+0x70]
    c.esp = c.esp + 0x4u;  // 000523D7 add esp, 0x04
    if (int32_t(c.edi) > 0) {  // 000523DC jle 0x000525E0
        if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 000523E9 jz 0x00052401
            c.edx = 0x1u;  // 000523EB mov edx, 0x01
            c.ecx = 0x40300u;  // 000523F0 mov ecx, 0x40300
            CallAt(c, 0x003E89F0, 0x000523FA);  // 000523F5 call 0x003E89F0
            W8(0x902F58u, uint8_t(0x1u));  // 000523FA mov byte ptr [0x00902F58], 0x01
        }
        c.eax = R32(0x902F5Cu);  // 00052401 mov eax, [0x00902F5C]
        c.esi = 0x204u;  // 00052406 mov esi, 0x204
        if (c.eax != c.esi) {  // 0005240D jz 0x00052421
            c.edx = c.esi;  // 0005240F mov edx, esi
            c.ecx = 0x4033Cu;  // 00052411 mov ecx, 0x4033C
            CallAt(c, 0x003E89F0, 0x0005241B);  // 00052416 call 0x003E89F0
            W32(0x902F5Cu, c.esi);  // 0005241B mov [0x00902F5C], esi
        }
        c.eax = R32(0x902F60u);  // 00052421 mov eax, [0x00902F60]
        if (c.eax != 0) {  // 00052428 jz 0x00052440
            c.edx = 0u;  // 0005242A xor edx, edx
            c.ecx = 0x40340u;  // 0005242C mov ecx, 0x40340
            CallAt(c, 0x003E89F0, 0x00052436);  // 00052431 call 0x003E89F0
            W32(0x902F60u, 0x0u);  // 00052436 mov dword ptr [0x00902F60], 0x00
        }
        if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 00052447 jz 0x0005245F
            c.edx = 0x1u;  // 00052449 mov edx, 0x01
            c.ecx = 0x40304u;  // 0005244E mov ecx, 0x40304
            CallAt(c, 0x003E89F0, 0x00052458);  // 00052453 call 0x003E89F0
            W8(0x902F64u, uint8_t(0x1u));  // 00052458 mov byte ptr [0x00902F64], 0x01
        }
        c.eax = R32(0x902F78u);  // 0005245F mov eax, [0x00902F78]
        c.esi = 0x8006u;  // 00052464 mov esi, 0x8006
        if (c.eax != c.esi) {  // 0005246B jz 0x0005247F
            c.edx = c.esi;  // 0005246D mov edx, esi
            c.ecx = 0x40350u;  // 0005246F mov ecx, 0x40350
            CallAt(c, 0x003E89F0, 0x00052479);  // 00052474 call 0x003E89F0
            W32(0x902F78u, c.esi);  // 00052479 mov [0x00902F78], esi
        }
        c.eax = R32(0x902F68u);  // 0005247F mov eax, [0x00902F68]
        c.esi = 0x302u;  // 00052484 mov esi, 0x302
        if (c.eax != c.esi) {  // 0005248B jz 0x0005249F
            c.edx = c.esi;  // 0005248D mov edx, esi
            c.ecx = 0x40344u;  // 0005248F mov ecx, 0x40344
            CallAt(c, 0x003E89F0, 0x00052499);  // 00052494 call 0x003E89F0
            W32(0x902F68u, c.esi);  // 00052499 mov [0x00902F68], esi
        }
        c.eax = R32(0x902F6Cu);  // 0005249F mov eax, [0x00902F6C]
        c.esi = 0x1u;  // 000524A4 mov esi, 0x01
        if (c.eax != c.esi) {  // 000524AB jz 0x000524BF
            c.edx = c.esi;  // 000524AD mov edx, esi
            c.ecx = 0x40348u;  // 000524AF mov ecx, 0x40348
            CallAt(c, 0x003E89F0, 0x000524B9);  // 000524B4 call 0x003E89F0
            W32(0x902F6Cu, c.esi);  // 000524B9 mov [0x00902F6C], esi
        }
        c.eax = R32(0x901F54u);  // 000524BF mov eax, [0x00901F54]
        c.esi = 0x3u;  // 000524C4 mov esi, 0x03
        Push(c, c.esi);  // 000524C9 push esi
        Push(c, 0x2u);  // 000524CA push 0x02
        Push(c, c.eax);  // 000524CC push eax
        Push(c, 0x0u);  // 000524CD push 0x00
        CallAt(c, 0x0006A760, 0x000524D4);  // 000524CF call 0x0006A760
        c.edx = R32(0x3F8320u);  // 000524D4 mov edx, [0x003F8320]
        c.ecx = R32(0x901F54u);  // 000524DA mov ecx, [0x00901F54]
        Push(c, c.esi);  // 000524E0 push esi
        Push(c, 0x2u);  // 000524E1 push 0x02
        Push(c, c.ecx);  // 000524E3 push ecx
        c.edx = c.edx | 0x1u;  // 000524E4 or edx, 0x01
        Push(c, 0x1u);  // 000524E7 push 0x01
        W32(0x3F5C68u, c.esi);  // 000524E9 mov [0x003F5C68], esi
        W32(0x3F5C6Cu, c.esi);  // 000524EF mov [0x003F5C6C], esi
        W32(0x3F8320u, c.edx);  // 000524F5 mov [0x003F8320], edx
        W32(0x3F5C70u, c.esi);  // 000524FB mov [0x003F5C70], esi
        CallAt(c, 0x0006A760, 0x00052506);  // 00052501 call 0x0006A760
        c.ecx = R32(0x3F8320u);  // 00052506 mov ecx, [0x003F8320]
        c.edx = R32(0x901F54u);  // 0005250C mov edx, [0x00901F54]
        Push(c, c.esi);  // 00052512 push esi
        Push(c, 0x2u);  // 00052513 push 0x02
        Push(c, c.edx);  // 00052515 push edx
        c.ecx = c.ecx | 0x2u;  // 00052516 or ecx, 0x02
        Push(c, 0x2u);  // 00052519 push 0x02
        W32(0x3F5CE8u, c.esi);  // 0005251B mov [0x003F5CE8], esi
        W32(0x3F5CECu, c.esi);  // 00052521 mov [0x003F5CEC], esi
        W32(0x3F8320u, c.ecx);  // 00052527 mov [0x003F8320], ecx
        W32(0x3F5CF0u, c.esi);  // 0005252D mov [0x003F5CF0], esi
        CallAt(c, 0x0006A760, 0x00052538);  // 00052533 call 0x0006A760
        c.ecx = R32(0x3F8320u);  // 00052538 mov ecx, [0x003F8320]
        c.eax = R32(0x901F54u);  // 0005253E mov eax, [0x00901F54]
        Push(c, c.esi);  // 00052543 push esi
        Push(c, 0x2u);  // 00052544 push 0x02
        Push(c, c.eax);  // 00052546 push eax
        c.ecx = c.ecx | 0x4u;  // 00052547 or ecx, 0x04
        Push(c, c.esi);  // 0005254A push esi
        W32(0x3F5D68u, c.esi);  // 0005254B mov [0x003F5D68], esi
        W32(0x3F5D6Cu, c.esi);  // 00052551 mov [0x003F5D6C], esi
        W32(0x3F8320u, c.ecx);  // 00052557 mov [0x003F8320], ecx
        W32(0x3F5D70u, c.esi);  // 0005255D mov [0x003F5D70], esi
        CallAt(c, 0x0006A760, 0x00052568);  // 00052563 call 0x0006A760
        c.ecx = R32(0x3F8320u);  // 00052568 mov ecx, [0x003F8320]
        c.ecx = c.ecx | 0x8u;  // 0005256E or ecx, 0x08
        c.esp = c.esp + 0x40u;  // 00052571 add esp, 0x40
        ua = c.edi; ub = 0x2u;
        W32(0x3F5DE8u, c.esi);  // 00052577 mov [0x003F5DE8], esi
        W32(0x3F5DECu, c.esi);  // 0005257D mov [0x003F5DEC], esi
        W32(0x3F8320u, c.ecx);  // 00052583 mov [0x003F8320], ecx
        W32(0x3F5DF0u, c.esi);  // 00052589 mov [0x003F5DF0], esi
        if (int32_t(ua) > int32_t(ub)) {  // 0005258F jle 0x000525BA
            c.ecx = c.edi * 8 + 0x9021ACu;  // 00052591 lea ecx, [edi*8+0x9021AC]
            Push(c, c.ecx);  // 00052598 push ecx
            CallAt(c, 0x000760C0, 0x0005259E);  // 00052599 call 0x000760C0
            c.edx = c.edi * 4 + 0x9021D8u;  // 0005259E lea edx, [edi*4+0x9021D8]
            Push(c, c.edx);  // 000525A5 push edx
            CallAt(c, 0x000760A0, 0x000525AB);  // 000525A6 call 0x000760A0
            c.eax = R32(c.ebx + 0x10u);  // 000525AB mov eax, [ebx+0x10]
            Push(c, c.eax);  // 000525AE push eax
            CallAt(c, 0x00078890, 0x000525B4);  // 000525AF call 0x00078890
            c.esp = c.esp + 0xCu;  // 000525B4 add esp, 0x0C
            c.edi = c.edi - 0x2u;  // 000525B7 sub edi, 0x02
        }
        c.ecx = c.edi * 8 + 0x9021BCu;  // 000525BA lea ecx, [edi*8+0x9021BC]
        Push(c, c.ecx);  // 000525C1 push ecx
        CallAt(c, 0x000760C0, 0x000525C7);  // 000525C2 call 0x000760C0
        c.edx = c.edi * 4 + 0x9021E0u;  // 000525C7 lea edx, [edi*4+0x9021E0]
        Push(c, c.edx);  // 000525CE push edx
        CallAt(c, 0x000760A0, 0x000525D4);  // 000525CF call 0x000760A0
        c.eax = R32(c.ebx + 0x10u);  // 000525D4 mov eax, [ebx+0x10]
        Push(c, c.eax);  // 000525D7 push eax
        CallAt(c, 0x00078890, 0x000525DD);  // 000525D8 call 0x00078890
        c.esp = c.esp + 0xCu;  // 000525DD add esp, 0x0C
    }
    c.edi = Pop(c);  // 000525E0 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000525E1 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000525E4 pop esi
    W32(0x902FF0u, 0x9u);  // 000525E5 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 000525EF mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 000525F4 mov [0x00902FF8], eax
    c.ebx = Pop(c);  // 000525F9 pop ebx
    c.esp = c.ebp;  // 000525FA mov esp, ebp
    c.ebp = Pop(c);  // 000525FC pop ebp
    return Ret(c);  // 000525FD ret
}

// cdWorld_Draw (00053440): (ecx the draw node) a mesh section drawn with the world shader: the light map and texture layers bound, the dynamic light texture (dynamiclight) found once, up to the shader's count of lights taken to the mesh's space, the shader pair chosen by the layers and lights, the fog colour, and the section drawn (nglDrawMeshSection)
void cdWorld_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00053440 push ebp
    c.ebp = c.esp;  // 00053441 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00053443 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1D4u;  // 00053446 sub esp, 0x1D4
    c.eax = R32(0x901F6Cu);  // 0005344C mov eax, [0x00901F6C]
    ua = c.eax;
    Push(c, c.ebx);  // 00053453 push ebx
    Push(c, c.esi);  // 00053454 push esi
    c.ebx = c.ecx;  // 00053455 mov ebx, ecx
    Push(c, c.edi);  // 00053457 push edi
    W32(c.esp + 0x2Cu, c.ebx);  // 00053458 mov [esp+0x2C], ebx
    W8(c.esp + 0xEu, uint8_t(0x0u));  // 0005345C mov byte ptr [esp+0x0E], 0x00
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 00053461 mov byte ptr [esp+0x0F], 0x00
    if (ua == 0) {  // 00053466 jnz 0x0005348E
        Push(c, 0x7B6F24u);  // 00053468 push 0x7B6F24
        c.ecx = c.esp + 0x84u;  // 0005346D lea ecx, [esp+0x84]
        CallAt(c, 0x00011060, 0x00053479);  // 00053474 call 0x00011060
        c.eax = c.esp + 0x80u;  // 00053479 lea eax, [esp+0x80]
        Push(c, c.eax);  // 00053480 push eax
        CallAt(c, 0x00063570, 0x00053486);  // 00053481 call 0x00063570
        c.esp = c.esp + 0x4u;  // 00053486 add esp, 0x04
        W32(0x901F6Cu, c.eax);  // 00053489 mov [0x00901F6C], eax
    }
    c.ecx = R32(c.ebx + 0xCu);  // 0005348E mov ecx, [ebx+0x0C]
    c.eax = R32(c.ecx + 0x88u);  // 00053491 mov eax, [ecx+0x88]
    W32(c.eax + 0x4u, R32(c.eax + 0x4u) | 0x7000000u);  // 00053497 or dword ptr [eax+0x04], 0x7000000
    c.edx = R32(c.ebx + 0xCu);  // 0005349E mov edx, [ebx+0x0C]
    Push(c, c.edx);  // 000534A1 push edx
    CallAt(c, 0x0006FE00, 0x000534A7);  // 000534A2 call 0x0006FE00
    c.eax = R32(0x902E44u);  // 000534A7 mov eax, [0x00902E44]
    c.esi = R32(c.eax + 0x20u);  // 000534AC mov esi, [eax+0x20]
    c.xmm[2] = M128(0x7B72B0u);  // 000534AF movaps xmm2, [0x007B72B0]
    c.esp = c.esp + 0x4u;  // 000534B6 add esp, 0x04
    W32(c.esp + 0x68u, 0x0u);  // 000534B9 mov dword ptr [esp+0x68], 0x00
    c.edi = c.esp + 0x16Cu;  // 000534C1 lea edi, [esp+0x16C]
    goto loc_000534D0;  // 000534C8 jmp 0x000534D0
loc_000534D0:
    if (c.esi != R32(0x902E44u)) {  // 000534D6 jz 0x00053618
        c.eax = R32(c.ebx + 0xCu);  // 000534DC mov eax, [ebx+0x0C]
        c.edx = c.eax;  // 000534DF mov edx, eax
        c.ebx = R32(c.edx);  // 000534E1 mov ebx, [edx]
        c.ecx = R32(c.eax + 0x88u);  // 000534E3 mov ecx, [eax+0x88]
        W32(c.esp + 0x30u, c.ebx);  // 000534E9 mov [esp+0x30], ebx
        c.ebx = R32(c.edx + 0x4u);  // 000534ED mov ebx, [edx+0x04]
        c.xmm[0] = M128(c.ecx + 0x20u);  // 000534F0 movaps xmm0, [ecx+0x20]
        W32(c.esp + 0x34u, c.ebx);  // 000534F4 mov [esp+0x34], ebx
        c.ebx = R32(c.edx + 0x8u);  // 000534F8 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000534FB mov edx, [edx+0x0C]
        W32(c.esp + 0x3Cu, c.edx);  // 000534FE mov [esp+0x3C], edx
        c.edx = c.eax + 0x10u;  // 00053502 lea edx, [eax+0x10]
        W32(c.esp + 0x38u, c.ebx);  // 00053505 mov [esp+0x38], ebx
        c.ebx = R32(c.edx);  // 00053509 mov ebx, [edx]
        W32(c.esp + 0x50u, c.ebx);  // 0005350B mov [esp+0x50], ebx
        c.ebx = R32(c.edx + 0x4u);  // 0005350F mov ebx, [edx+0x04]
        W32(c.esp + 0x54u, c.ebx);  // 00053512 mov [esp+0x54], ebx
        c.ebx = R32(c.edx + 0x8u);  // 00053516 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00053519 mov edx, [edx+0x0C]
        W32(c.esp + 0x5Cu, c.edx);  // 0005351C mov [esp+0x5C], edx
        c.edx = c.eax + 0x20u;  // 00053520 lea edx, [eax+0x20]
        W32(c.esp + 0x58u, c.ebx);  // 00053523 mov [esp+0x58], ebx
        c.ebx = R32(c.edx);  // 00053527 mov ebx, [edx]
        c.xmm[3] = M128(c.esp + 0x50u);  // 00053529 movaps xmm3, [esp+0x50]
        W32(c.esp + 0x70u, c.ebx);  // 0005352E mov [esp+0x70], ebx
        c.ebx = R32(c.edx + 0x4u);  // 00053532 mov ebx, [edx+0x04]
        W32(c.esp + 0x74u, c.ebx);  // 00053535 mov [esp+0x74], ebx
        c.ebx = R32(c.edx + 0x8u);  // 00053539 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0005353C mov edx, [edx+0x0C]
        W32(c.esp + 0x7Cu, c.edx);  // 0005353F mov [esp+0x7C], edx
        c.eax = c.eax + 0x30u;  // 00053543 add eax, 0x30
        c.edx = R32(c.eax);  // 00053546 mov edx, [eax]
        c.ecx = c.ecx + 0x20u;  // 00053548 add ecx, 0x20
        W32(c.esp + 0x40u, c.edx);  // 0005354B mov [esp+0x40], edx
        c.edx = R32(c.eax + 0x4u);  // 0005354F mov edx, [eax+0x04]
        c.xmm[1] = c.xmm[0];  // 00053552 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00053555 shufps xmm1, xmm0, 0xAA
        W32(c.esp + 0x78u, c.ebx);  // 00053559 mov [esp+0x78], ebx
        c.xmm[2] = M128(c.esp + 0x70u);  // 0005355D movaps xmm2, [esp+0x70]
        MulPs(c.xmm[2], c.xmm[1]);  // 00053562 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 00053565 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00053568 shufps xmm1, xmm0, 0x55
        MulPs(c.xmm[3], c.xmm[1]);  // 0005356C mulps xmm3, xmm1
        W32(c.esp + 0x44u, c.edx);  // 0005356F mov [esp+0x44], edx
        c.edx = R32(c.eax + 0x8u);  // 00053573 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 00053576 mov eax, [eax+0x0C]
        c.xmm[1] = c.xmm[0];  // 00053579 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0005357C shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(c.esp + 0x30u);  // 00053580 movaps xmm0, [esp+0x30]
        MulPs(c.xmm[0], c.xmm[1]);  // 00053585 mulps xmm0, xmm1
        c.ecx = c.esp + 0x80u;  // 00053588 lea ecx, [esp+0x80]
        W32(c.esp + 0x48u, c.edx);  // 0005358F mov [esp+0x48], edx
        Push(c, c.ecx);  // 00053593 push ecx
        W32(c.esp + 0x50u, c.eax);  // 00053594 mov [esp+0x50], eax
        c.xmm[1] = M128(c.esp + 0x44u);  // 00053598 movaps xmm1, [esp+0x44]
        AddPs(c.xmm[1], c.xmm[0]);  // 0005359D addps xmm1, xmm0
        c.edx = c.esp + 0x1A4u;  // 000535A0 lea edx, [esp+0x1A4]
        AddPs(c.xmm[1], c.xmm[3]);  // 000535A7 addps xmm1, xmm3
        Push(c, c.esi);  // 000535AA push esi
        AddPs(c.xmm[1], c.xmm[2]);  // 000535AB addps xmm1, xmm2
        Push(c, c.edx);  // 000535AE push edx
        M128(c.esp + 0x8Cu) = c.xmm[1];  // 000535AF movaps [esp+0x8C], xmm1
        CallAt(c, 0x0006F850, 0x000535BC);  // 000535B7 call 0x0006F850
        c.xmm[2] = M128(0x7B72B0u);  // 000535BC movaps xmm2, [0x007B72B0]
        c.ecx = c.eax;  // 000535C3 mov ecx, eax
        c.edx = R32(c.ecx);  // 000535C5 mov edx, [ecx]
        W32(c.esp + 0x1Cu, c.edx);  // 000535C7 mov [esp+0x1C], edx
        c.edx = R32(c.ecx + 0x4u);  // 000535CB mov edx, [ecx+0x04]
        W32(c.esp + 0x20u, c.edx);  // 000535CE mov [esp+0x20], edx
        c.edx = R32(c.ecx + 0x8u);  // 000535D2 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000535D5 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x24u, c.edx);  // 000535D8 mov [esp+0x24], edx
        W32(c.esp + 0x28u, c.ecx);  // 000535DC mov [esp+0x28], ecx
        c.xmm[0] = M128(c.esp + 0x1Cu);  // 000535E0 movaps xmm0, [esp+0x1C]
        c.xmm[1] = c.xmm[0];  // 000535E5 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[2], 0x0Au);  // 000535E8 shufps xmm1, xmm2, 0x0A
        ShufPs(c.xmm[0], c.xmm[1], 0x84u);  // 000535EC shufps xmm0, xmm1, 0x84
        M128(c.edi + 0xFFFFFFF4u) = c.xmm[0];  // 000535F0 movups [edi-0x0C], xmm0
        c.edx = R32(c.eax + 0x24u);  // 000535F4 mov edx, [eax+0x24]
        c.esp = c.esp + 0xCu;  // 000535F7 add esp, 0x0C
        W32(c.edi, c.edx);  // 000535FA mov [edi], edx
        c.eax = R32(c.esp + 0x68u);  // 000535FC mov eax, [esp+0x68]
        c.esi = R32(c.esi + 0x20u);  // 00053600 mov esi, [esi+0x20]
        c.ebx = R32(c.esp + 0x2Cu);  // 00053603 mov ebx, [esp+0x2C]
        c.eax = c.eax + 1u;  // 00053607 inc eax
        c.edi = c.edi + 0x10u;  // 00053608 add edi, 0x10
        ua = c.eax; ub = 0x4u;
        W32(c.esp + 0x68u, c.eax);  // 0005360E mov [esp+0x68], eax
        if (int32_t(ua) < int32_t(ub)) goto loc_000534D0;  // 00053612 jl 0x000534D0
    }
    c.ecx = R32(0x902E44u);  // 00053618 mov ecx, [0x00902E44]
    c.eax = R32(c.ecx + 0x30u);  // 0005361E mov eax, [ecx+0x30]
    c.ecx = c.ecx + 0x30u;  // 00053621 add ecx, 0x30
    c.edi = 0u;  // 00053624 xor edi, edi
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x6Cu, c.edi);  // 00053628 mov [esp+0x6C], edi
    if (ua == ub) goto loc_000538FF;  // 0005362C jz 0x000538FF
    c.ecx = R32(c.eax + 0x2Cu);  // 00053632 mov ecx, [eax+0x2C]
    c.eax = R32(c.ebx + 0xCu);  // 00053635 mov eax, [ebx+0x0C]
    c.esi = c.eax;  // 00053638 mov esi, eax
    c.ebx = R32(c.esi);  // 0005363A mov ebx, [esi]
    c.edx = R32(c.eax + 0x88u);  // 0005363C mov edx, [eax+0x88]
    W32(c.esp + 0x30u, c.ebx);  // 00053642 mov [esp+0x30], ebx
    c.ebx = R32(c.esi + 0x4u);  // 00053646 mov ebx, [esi+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 00053649 mov [esp+0x34], ebx
    c.ebx = R32(c.esi + 0x8u);  // 0005364D mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00053650 mov esi, [esi+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 00053653 mov [esp+0x3C], esi
    c.esi = c.eax + 0x10u;  // 00053657 lea esi, [eax+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 0005365A mov [esp+0x38], ebx
    c.ebx = R32(c.esi);  // 0005365E mov ebx, [esi]
    c.xmm[0] = M128(c.edx + 0x20u);  // 00053660 movaps xmm0, [edx+0x20]
    W32(c.esp + 0x40u, c.ebx);  // 00053664 mov [esp+0x40], ebx
    c.ebx = R32(c.esi + 0x4u);  // 00053668 mov ebx, [esi+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 0005366B mov [esp+0x44], ebx
    c.ebx = R32(c.esi + 0x8u);  // 0005366F mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00053672 mov esi, [esi+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 00053675 mov [esp+0x4C], esi
    c.esi = c.eax + 0x20u;  // 00053679 lea esi, [eax+0x20]
    W32(c.esp + 0x48u, c.ebx);  // 0005367C mov [esp+0x48], ebx
    c.ebx = R32(c.esi);  // 00053680 mov ebx, [esi]
    c.xmm[4] = M128(c.esp + 0x40u);  // 00053682 movaps xmm4, [esp+0x40]
    W32(c.esp + 0x10u, c.ebx);  // 00053687 mov [esp+0x10], ebx
    c.ebx = R32(c.esi + 0x4u);  // 0005368B mov ebx, [esi+0x04]
    c.eax = c.eax + 0x30u;  // 0005368E add eax, 0x30
    W32(c.esp + 0x14u, c.ebx);  // 00053691 mov [esp+0x14], ebx
    c.ebx = R32(c.esi + 0x8u);  // 00053695 mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00053698 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0005369B mov [esp+0x1C], esi
    c.esi = R32(c.eax);  // 0005369F mov esi, [eax]
    W32(c.esp + 0x50u, c.esi);  // 000536A1 mov [esp+0x50], esi
    c.esi = R32(c.eax + 0x4u);  // 000536A5 mov esi, [eax+0x04]
    W32(c.esp + 0x54u, c.esi);  // 000536A8 mov [esp+0x54], esi
    c.esi = R32(c.eax + 0x8u);  // 000536AC mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000536AF mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 000536B2 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000536B5 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x5Cu, c.eax);  // 000536B9 mov [esp+0x5C], eax
    W32(c.esp + 0x18u, c.ebx);  // 000536BD mov [esp+0x18], ebx
    c.xmm[3] = M128(c.esp + 0x10u);  // 000536C1 movaps xmm3, [esp+0x10]
    MulPs(c.xmm[3], c.xmm[1]);  // 000536C6 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000536C9 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 000536CC shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[4], c.xmm[1]);  // 000536D0 mulps xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 000536D3 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000536D6 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x30u);  // 000536DA movaps xmm0, [esp+0x30]
    MulPs(c.xmm[0], c.xmm[1]);  // 000536DF mulps xmm0, xmm1
    W32(c.esp + 0x58u, c.esi);  // 000536E2 mov [esp+0x58], esi
    c.xmm[1] = M128(c.esp + 0x50u);  // 000536E6 movaps xmm1, [esp+0x50]
    c.eax = c.ecx + 0xA0u;  // 000536EB lea eax, [ecx+0xA0]
    c.esi = R32(c.eax);  // 000536F1 mov esi, [eax]
    AddPs(c.xmm[1], c.xmm[0]);  // 000536F3 addps xmm1, xmm0
    W32(c.esp + 0x10u, c.esi);  // 000536F6 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 000536FA mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000536FD mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 00053701 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00053704 mov eax, [eax+0x0C]
    c.xmm[0] = c.xmm[1];  // 00053707 movaps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[4]);  // 0005370A addps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[3]);  // 0005370D addps xmm0, xmm3
    W32(c.esp + 0x1Cu, c.eax);  // 00053710 mov [esp+0x1C], eax
    SetLow8(c.eax, uint32_t(R8(0x95F6D1u)));  // 00053714 mov al, byte ptr [0x0095F6D1]
    W32(c.esp + 0x18u, c.esi);  // 00053719 mov [esp+0x18], esi
    c.xmm[1] = M128(c.esp + 0x10u);  // 0005371D movaps xmm1, [esp+0x10]
    c.xmm[3] = c.xmm[1];  // 00053722 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[2], 0x0Au);  // 00053725 shufps xmm3, xmm2, 0x0A
    ShufPs(c.xmm[1], c.xmm[3], 0x84u);  // 00053729 shufps xmm1, xmm3, 0x84
    c.xmm[3] = c.xmm[0];  // 0005372D movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[2], 0x0Au);  // 00053730 shufps xmm3, xmm2, 0x0A
    ShufPs(c.xmm[0], c.xmm[3], 0x84u);  // 00053734 shufps xmm0, xmm3, 0x84
    SubPs(c.xmm[0], c.xmm[1]);  // 00053738 subps xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x30u));  // 0005373B movss xmm1, dword ptr [edx+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x8DB19Cu));  // 00053740 addss xmm1, [0x008DB19C]
    M128(c.esp + 0x10u) = c.xmm[0];  // 00053748 movaps [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 0005374D xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00053750 movss [esp+0x18], xmm0
    if ((c.eax & 0xFF) == 0) {  // 00053758 jnz 0x00053799
        c.xmm[0] = M128(c.esp + 0x10u);  // 0005375A movaps xmm0, [esp+0x10]
        MulPs(c.xmm[0], c.xmm[0]);  // 0005375F mulps xmm0, xmm0
        c.xmm[3] = c.xmm[0];  // 00053762 movaps xmm3, xmm0
        c.xmm[4] = c.xmm[0];  // 00053765 movaps xmm4, xmm0
        ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 00053768 shufps xmm3, xmm0, 0xAA
        ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0005376C shufps xmm4, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00053770 addss xmm0, xmm4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00053774 addss xmm0, xmm3
        M128(c.esp + 0x80u) = c.xmm[0];  // 00053778 movaps [esp+0x80], xmm0
        c.xmm[0] = c.xmm[1];  // 00053780 movaps xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00053783 mulss xmm0, xmm1
        LoadSS(c, 1, R32(c.esp + 0x80u));  // 00053787 movss xmm1, dword ptr [esp+0x80]
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_000538FF;  // 00053793 jnbe 0x000538FF
    }
    c.edx = R32(c.ecx + 0x88u);  // 00053799 mov edx, [ecx+0x88]
    W32(c.esp + 0x6Cu, c.edx);  // 0005379F mov [esp+0x6C], edx
    c.eax = c.ecx;  // 000537A3 mov eax, ecx
    c.edx = R32(c.eax);  // 000537A5 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 000537A7 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000537AB mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000537AE mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000537B2 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000537B5 mov eax, [eax+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 000537B8 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 000537BC mov [esp+0x4C], eax
    c.edx = c.ecx + 0x10u;  // 000537C0 lea edx, [ecx+0x10]
    c.eax = R32(c.edx);  // 000537C3 mov eax, [edx]
    W32(c.esp + 0x10u, c.eax);  // 000537C5 mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x4u);  // 000537C9 mov eax, [edx+0x04]
    W32(c.esp + 0x14u, c.eax);  // 000537CC mov [esp+0x14], eax
    c.eax = R32(c.edx + 0x8u);  // 000537D0 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000537D3 mov edx, [edx+0x0C]
    c.xmm[3] = M128(c.esp + 0x40u);  // 000537D6 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x18u, c.eax);  // 000537DB mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.edx);  // 000537DF mov [esp+0x1C], edx
    c.xmm[5] = M128(c.esp + 0x10u);  // 000537E3 movaps xmm5, [esp+0x10]
    c.eax = c.ecx + 0x20u;  // 000537E8 lea eax, [ecx+0x20]
    c.edx = R32(c.eax);  // 000537EB mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 000537ED mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x4u);  // 000537F1 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 000537F4 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 000537F8 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000537FB mov eax, [eax+0x0C]
    c.ecx = c.ecx + 0x30u;  // 000537FE add ecx, 0x30
    W32(c.esp + 0x58u, c.edx);  // 00053801 mov [esp+0x58], edx
    c.edx = R32(c.ecx);  // 00053805 mov edx, [ecx]
    W32(c.esp + 0x5Cu, c.eax);  // 00053807 mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0005380B mov eax, [ecx+0x04]
    c.xmm[4] = M128(c.esp + 0x50u);  // 0005380E movaps xmm4, [esp+0x50]
    W32(c.esp + 0x30u, c.edx);  // 00053813 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x8u);  // 00053817 mov edx, [ecx+0x08]
    W32(c.esp + 0x34u, c.eax);  // 0005381A mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xCu);  // 0005381E mov eax, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00053821 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 00053825 mov [esp+0x3C], eax
    c.xmm[6] = M128(c.esp + 0x30u);  // 00053829 movaps xmm6, [esp+0x30]
    c.xmm[0] = c.xmm[3];  // 0005382E movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[5], 0x44u);  // 00053831 shufps xmm0, xmm5, 0x44
    c.xmm[7] = c.xmm[0];  // 00053835 movaps xmm7, xmm0
    c.xmm[1] = c.xmm[4];  // 00053838 movaps xmm1, xmm4
    ShufPs(c.xmm[1], c.xmm[6], 0x44u);  // 0005383B shufps xmm1, xmm6, 0x44
    ShufPs(c.xmm[7], c.xmm[1], 0x88u);  // 0005383F shufps xmm7, xmm1, 0x88
    M128(c.esp + 0x10u) = c.xmm[7];  // 00053843 movaps [esp+0x10], xmm7
    c.ecx = R32(c.esp + 0x10u);  // 00053848 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 0005384C mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 00053850 mov eax, [esp+0x18]
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 00053854 shufps xmm0, xmm1, 0xDD
    M128(c.esp + 0x40u) = c.xmm[0];  // 00053858 movaps [esp+0x40], xmm0
    W32(c.esp + 0xF0u, c.ecx);  // 0005385D mov [esp+0xF0], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00053864 mov ecx, [esp+0x1C]
    W32(c.esp + 0xF4u, c.edx);  // 00053868 mov [esp+0xF4], edx
    c.edx = R32(c.esp + 0x40u);  // 0005386F mov edx, [esp+0x40]
    W32(c.esp + 0xF8u, c.eax);  // 00053873 mov [esp+0xF8], eax
    c.eax = R32(c.esp + 0x44u);  // 0005387A mov eax, [esp+0x44]
    ShufPs(c.xmm[4], c.xmm[6], 0xAAu);  // 0005387E shufps xmm4, xmm6, 0xAA
    ShufPs(c.xmm[3], c.xmm[5], 0xAAu);  // 00053882 shufps xmm3, xmm5, 0xAA
    ShufPs(c.xmm[3], c.xmm[4], 0x88u);  // 00053886 shufps xmm3, xmm4, 0x88
    M128(c.esp + 0x30u) = c.xmm[3];  // 0005388A movaps [esp+0x30], xmm3
    W32(c.esp + 0xFCu, c.ecx);  // 0005388F mov [esp+0xFC], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00053896 mov ecx, [esp+0x48]
    W32(c.esp + 0x100u, c.edx);  // 0005389A mov [esp+0x100], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000538A1 mov edx, [esp+0x4C]
    W32(c.esp + 0x104u, c.eax);  // 000538A5 mov [esp+0x104], eax
    c.eax = R32(c.esp + 0x30u);  // 000538AC mov eax, [esp+0x30]
    W32(c.esp + 0x108u, c.ecx);  // 000538B0 mov [esp+0x108], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000538B7 mov ecx, [esp+0x34]
    W32(c.esp + 0x10Cu, c.edx);  // 000538BB mov [esp+0x10C], edx
    c.edx = R32(c.esp + 0x38u);  // 000538C2 mov edx, [esp+0x38]
    W32(c.esp + 0x110u, c.eax);  // 000538C6 mov [esp+0x110], eax
    c.eax = R32(c.esp + 0x3Cu);  // 000538CD mov eax, [esp+0x3C]
    c.xmm[0] = c.xmm[2];  // 000538D1 movaps xmm0, xmm2
    W32(c.esp + 0x114u, c.ecx);  // 000538D4 mov [esp+0x114], ecx
    W32(c.esp + 0x118u, c.edx);  // 000538DB mov [esp+0x118], edx
    W32(c.esp + 0x11Cu, c.eax);  // 000538E2 mov [esp+0x11C], eax
    ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 000538E9 shufps xmm0, xmm2, 0x00
    c.xmm[1] = M128(0x7B7300u);  // 000538ED movaps xmm1, [0x007B7300]
    MulPs(c.xmm[1], c.xmm[0]);  // 000538F4 mulps xmm1, xmm0
    M128(c.esp + 0x120u) = c.xmm[1];  // 000538F7 movaps [esp+0x120], xmm1
loc_000538FF:
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 000538FF mov al, byte ptr [0x00902F58]
    if ((c.eax & 0xFF) != 0) {  // 00053906 jz 0x0005391B
        c.edx = 0u;  // 00053908 xor edx, edx
        c.ecx = 0x40300u;  // 0005390A mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00053914);  // 0005390F call 0x003E89F0
        W8(0x902F58u, uint8_t(0x0u));  // 00053914 mov byte ptr [0x00902F58], 0x00
    }
    if (R32(0x902F60u) != c.edi) {  // 00053921 jz 0x00053935
        c.edx = 0u;  // 00053923 xor edx, edx
        c.ecx = 0x40340u;  // 00053925 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0005392F);  // 0005392A call 0x003E89F0
        W32(0x902F60u, c.edi);  // 0005392F mov [0x00902F60], edi
    }
    c.eax = R32(0x902F5Cu);  // 00053935 mov eax, [0x00902F5C]
    c.esi = 0x206u;  // 0005393A mov esi, 0x206
    if (c.eax != c.esi) {  // 00053941 jz 0x00053955
        c.edx = c.esi;  // 00053943 mov edx, esi
        c.ecx = 0x4033Cu;  // 00053945 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0005394F);  // 0005394A call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 0005394F mov [0x00902F5C], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 00053955 mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 0005395C jz 0x00053971
        c.edx = 0u;  // 0005395E xor edx, edx
        c.ecx = 0x40304u;  // 00053960 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0005396A);  // 00053965 call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 0005396A mov byte ptr [0x00902F64], 0x00
    }
    if (R32(0x902FACu) != c.edi) {  // 00053977 jz 0x00053985
        Push(c, c.edi);  // 00053979 push edi
        CallAt(c, 0x003E80F0, 0x0005397F);  // 0005397A call 0x003E80F0
        W32(0x902FACu, c.edi);  // 0005397F mov [0x00902FAC], edi
    }
    c.edi = R32(c.esp + 0x2Cu);  // 00053985 mov edi, [esp+0x2C]
    c.ecx = R32(c.edi + 0x14u);  // 00053989 mov ecx, [edi+0x14]
    c.edx = R32(c.ecx + 0x1Cu);  // 0005398C mov edx, [ecx+0x1C]
    c.ebx = 0x3u;  // 0005398F mov ebx, 0x03
    Push(c, c.ebx);  // 00053994 push ebx
    Push(c, 0x2u);  // 00053995 push 0x02
    Push(c, c.edx);  // 00053997 push edx
    Push(c, 0x0u);  // 00053998 push 0x00
    CallAt(c, 0x0006A760, 0x0005399F);  // 0005399A call 0x0006A760
    c.edx = R32(0x3F8320u);  // 0005399F mov edx, [0x003F8320]
    c.esi = 0x1u;  // 000539A5 mov esi, 0x01
    c.edx = c.edx | c.esi;  // 000539AA or edx, esi
    W32(0x3F5C68u, c.esi);  // 000539AC mov [0x003F5C68], esi
    W32(0x3F8320u, c.edx);  // 000539B2 mov [0x003F8320], edx
    W32(0x3F5C6Cu, c.esi);  // 000539B8 mov [0x003F5C6C], esi
    c.eax = R32(c.edi + 0x14u);  // 000539BE mov eax, [edi+0x14]
    c.eax = R32(c.eax + 0x24u);  // 000539C1 mov eax, [eax+0x24]
    c.esp = c.esp + 0x10u;  // 000539C4 add esp, 0x10
    if (c.eax != 0) {  // 000539C9 jz 0x000539FA
        Push(c, c.ebx);  // 000539CB push ebx
        Push(c, 0x2u);  // 000539CC push 0x02
        Push(c, c.eax);  // 000539CE push eax
        Push(c, c.esi);  // 000539CF push esi
        CallAt(c, 0x0006A760, 0x000539D5);  // 000539D0 call 0x0006A760
        c.eax = R32(0x3F8320u);  // 000539D5 mov eax, [0x003F8320]
        c.esi = 0x2u;  // 000539DA mov esi, 0x02
        c.esp = c.esp + 0x10u;  // 000539DF add esp, 0x10
        c.eax = c.eax | c.esi;  // 000539E2 or eax, esi
        W32(0x3F5CE8u, c.ebx);  // 000539E4 mov [0x003F5CE8], ebx
        W32(0x3F8320u, c.eax);  // 000539EA mov [0x003F8320], eax
        W32(0x3F5CECu, c.ebx);  // 000539EF mov [0x003F5CEC], ebx
        W8(c.esp + 0xEu, uint8_t(0x1u));  // 000539F5 mov byte ptr [esp+0x0E], 0x01
    }
    c.eax = R32(c.esp + 0x6Cu);  // 000539FA mov eax, [esp+0x6C]
    if (c.eax != 0) {  // 00053A00 jz 0x00053A4C
        Push(c, c.ebx);  // 00053A02 push ebx
        Push(c, 0x2u);  // 00053A03 push 0x02
        Push(c, c.eax);  // 00053A05 push eax
        Push(c, c.esi);  // 00053A06 push esi
        CallAt(c, 0x0006A760, 0x00053A0C);  // 00053A07 call 0x0006A760
        c.ecx = c.esi;  // 00053A0C mov ecx, esi
        c.edx = 0x1u;  // 00053A0E mov edx, 0x01
        c.edx = c.edx << (c.ecx & 31);  // 00053A13 shl edx, cl
        c.ecx = R32(0x3F8320u);  // 00053A15 mov ecx, [0x003F8320]
        c.esp = c.esp + 0x10u;  // 00053A1B add esp, 0x10
        c.eax = c.esi;  // 00053A1E mov eax, esi
        c.eax = c.eax << 7u;  // 00053A20 shl eax, 0x07
        Push(c, 0x0u);  // 00053A23 push 0x00
        c.ecx = c.ecx | c.edx;  // 00053A25 or ecx, edx
        W32(c.eax + 0x3F5C68u, 0x4u);  // 00053A27 mov dword ptr [eax+0x3F5C68], 0x04
        Push(c, c.esi);  // 00053A31 push esi
        W32(0x3F8320u, c.ecx);  // 00053A32 mov [0x003F8320], ecx
        W32(c.eax + 0x3F5C6Cu, 0x4u);  // 00053A38 mov dword ptr [eax+0x3F5C6C], 0x04
        CallAt(c, 0x003E8BA0, 0x00053A47);  // 00053A42 call 0x003E8BA0
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 00053A47 mov byte ptr [esp+0x0F], 0x01
    }
    CallAt(c, 0x00045620, 0x00053A51);  // 00053A4C call 0x00045620
    if (c.eax == 0x1u) {  // 00053A54 jnz 0x00053A5B
        W8(c.esp + 0xEu, uint8_t(0x0u));  // 00053A56 mov byte ptr [esp+0x0E], 0x00
    }
    c.esi = uint32_t(R8(c.esp + 0xFu));  // 00053A5B movzx esi, byte ptr [esp+0x0F]
    c.eax = c.esi * 8 + 0x902208u;  // 00053A60 lea eax, [esi*8+0x902208]
    Push(c, c.eax);  // 00053A67 push eax
    CallAt(c, 0x000760C0, 0x00053A6D);  // 00053A68 call 0x000760C0
    c.ecx = uint32_t(R8(c.esp + 0x12u));  // 00053A6D movzx ecx, byte ptr [esp+0x12]
    c.edx = c.esi + c.ecx * 2;  // 00053A72 lea edx, [esi+ecx*2]
    c.eax = c.edx * 4 + 0x90222Cu;  // 00053A75 lea eax, [edx*4+0x90222C]
    Push(c, c.eax);  // 00053A7C push eax
    CallAt(c, 0x000760A0, 0x00053A82);  // 00053A7D call 0x000760A0
    c.edx = R32(c.edi + 0xCu);  // 00053A82 mov edx, [edi+0x0C]
    c.eax = R32(0x90259Cu);  // 00053A85 mov eax, [0x0090259C]
    LoadSS(c, 0, R32(0x8DB198u));  // 00053A8A movss xmm0, dword ptr [0x008DB198]
    LoadSS(c, 3, R32(0x83EB20u));  // 00053A92 movss xmm3, dword ptr [0x0083EB20]
    c.esi = c.edx + 0x40u;  // 00053A9A lea esi, [edx+0x40]
    c.ecx = 0x10u;  // 00053A9D mov ecx, 0x10
    c.edi = c.esp + 0xB8u;  // 00053AA2 lea edi, [esp+0xB8]
    x86_rep_movs(c, kernel::g_base, 4);  // 00053AA9 rep movsd
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 00053AAB movss [esp+0x138], xmm0
    LoadSS(c, 0, R32(c.eax + 0x390u));  // 00053AB4 movss xmm0, dword ptr [eax+0x390]
    LoadSS(c, 2, R32(c.eax + 0x394u));  // 00053ABC movss xmm2, dword ptr [eax+0x394]
    LoadSS(c, 1, R32(c.eax + 0x388u));  // 00053AC4 movss xmm1, dword ptr [eax+0x388]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00053ACC subss xmm2, xmm0
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 00053AD0 movss [esp+0x24], xmm2
    LoadSS(c, 2, R32(c.eax + 0x38Cu));  // 00053AD6 movss xmm2, dword ptr [eax+0x38C]
    c.esp = c.esp + 0x8u;  // 00053ADE add esp, 0x08
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00053AE1 subss xmm2, xmm1
    c.ecx = c.esp + 0x1A0u;  // 00053AE5 lea ecx, [esp+0x1A0]
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[2].f[0];  // 00053AEC divss xmm3, xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00053AF0 movss [esp+0x18], xmm3
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00053AF6 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00053AFC movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00053B02 movaps xmm0, [esp+0x10]
    Push(c, c.ecx);  // 00053B07 push ecx
    c.ecx = c.edx;  // 00053B08 mov ecx, edx
    M128(c.esp + 0x144u) = c.xmm[0];  // 00053B0A movaps [esp+0x144], xmm0
    c.esi = c.eax + 0x100u;  // 00053B12 lea esi, [eax+0x100]
    CallAt(c, 0x00049750, 0x00053B1D);  // 00053B18 call 0x00049750
    c.edx = c.eax;  // 00053B1D mov edx, eax
    c.ecx = R32(c.edx);  // 00053B1F mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 00053B21 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00053B25 mov ecx, [edx+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00053B28 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00053B2C mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00053B2F mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 00053B32 mov [esp+0x38], ecx
    c.xmm[0] = M128(c.esi);  // 00053B36 movaps xmm0, [esi]
    W32(c.esp + 0x3Cu, c.edx);  // 00053B39 mov [esp+0x3C], edx
    c.ecx = c.eax + 0x10u;  // 00053B3D lea ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 00053B40 mov edx, [ecx]
    W32(c.esp + 0x40u, c.edx);  // 00053B42 mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 00053B46 mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00053B49 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 00053B4D mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00053B50 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 00053B53 mov [esp+0x48], edx
    c.edx = c.eax + 0x20u;  // 00053B57 lea edx, [eax+0x20]
    W32(c.esp + 0x4Cu, c.ecx);  // 00053B5A mov [esp+0x4C], ecx
    c.ecx = R32(c.edx);  // 00053B5E mov ecx, [edx]
    c.xmm[3] = M128(c.esp + 0x40u);  // 00053B60 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x10u, c.ecx);  // 00053B65 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00053B69 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00053B6C mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00053B70 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00053B73 mov edx, [edx+0x0C]
    c.eax = c.eax + 0x30u;  // 00053B76 add eax, 0x30
    W32(c.esp + 0x18u, c.ecx);  // 00053B79 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 00053B7D mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 00053B7F mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 00053B83 mov edx, [eax+0x04]
    c.xmm[2] = M128(c.esp + 0x10u);  // 00053B86 movaps xmm2, [esp+0x10]
    W32(c.esp + 0x50u, c.ecx);  // 00053B8B mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00053B8F mov ecx, [eax+0x08]
    c.xmm[1] = c.xmm[0];  // 00053B92 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00053B95 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x54u, c.edx);  // 00053B99 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0xCu);  // 00053B9D mov edx, [eax+0x0C]
    MulPs(c.xmm[2], c.xmm[1]);  // 00053BA0 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00053BA3 movaps xmm1, xmm0
    W32(c.esp + 0x58u, c.ecx);  // 00053BA6 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00053BAA mov [esp+0x5C], edx
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00053BAE shufps xmm1, xmm0, 0x55
    c.eax = R32(c.esp + 0x2Cu);  // 00053BB2 mov eax, [esp+0x2C]
    c.esi = R32(c.eax + 0xCu);  // 00053BB6 mov esi, [eax+0x0C]
    MulPs(c.xmm[3], c.xmm[1]);  // 00053BB9 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00053BBC movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00053BBF shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x30u);  // 00053BC3 movaps xmm0, [esp+0x30]
    MulPs(c.xmm[0], c.xmm[1]);  // 00053BC8 mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x50u);  // 00053BCB movaps xmm1, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[0]);  // 00053BD0 addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00053BD3 movaps xmm0, xmm1
    c.xmm[1] = M128(0x7B72B0u);  // 00053BD6 movaps xmm1, [0x007B72B0]
    AddPs(c.xmm[0], c.xmm[3]);  // 00053BDD addps xmm0, xmm3
    AddPs(c.xmm[0], c.xmm[2]);  // 00053BE0 addps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 00053BE3 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00053BE6 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00053BEA shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x150u) = c.xmm[0];  // 00053BEE movaps [esp+0x150], xmm0
    c.xmm[0] = X86Xmm{};  // 00053BF6 xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00053BF9 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00053BFF movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00053C05 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00053C0D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00053C13 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00053C1B movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00053C21 movaps xmm0, [esp+0x10]
    M128(c.esp + 0xA0u) = c.xmm[0];  // 00053C26 movaps [esp+0xA0], xmm0
    c.esi = c.esi + 0x40u;  // 00053C2E add esi, 0x40
    c.ecx = 0x10u;  // 00053C31 mov ecx, 0x10
    c.edi = c.esp + 0xB0u;  // 00053C36 lea edi, [esp+0xB0]
    x86_rep_movs(c, kernel::g_base, 4);  // 00053C3D rep movsd
    Push(c, 0x40u);  // 00053C3F push 0x40
    c.edx = c.esp + 0xA4u;  // 00053C41 lea edx, [esp+0xA4]
    c.ecx = 0x6u;  // 00053C48 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x00053C52);  // 00053C4D call 0x003E7490
    c.ecx = R32(0x90259Cu);  // 00053C52 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 00053C58 movss xmm0, dword ptr [0x0083EB8C]
    c.xmm[1] = M128(c.ecx + 0x3A0u);  // 00053C60 movaps xmm1, [ecx+0x3A0]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00053C67 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 00053C6B mulps xmm1, xmm0
    M128(c.esp + 0x10u) = c.xmm[1];  // 00053C6E movaps [esp+0x10], xmm1
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00053C73 fld [esp+0x1C]
    CallAt(c, 0x001F0BF4, 0x00053C7C);  // 00053C77 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 00053C7C fld [esp+0x10]
    c.esi = c.eax;  // 00053C80 mov esi, eax
    c.esi = c.esi << 8u;  // 00053C82 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00053C8A);  // 00053C85 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 00053C8A fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 00053C8E or esi, eax
    c.esi = c.esi << 8u;  // 00053C90 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00053C98);  // 00053C93 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 00053C98 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 00053C9C or esi, eax
    c.esi = c.esi << 8u;  // 00053C9E shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00053CA6);  // 00053CA1 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 00053CA6 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 00053CAE jz 0x00053CBC
        Push(c, c.esi);  // 00053CB0 push esi
        CallAt(c, 0x003E8090, 0x00053CB6);  // 00053CB1 call 0x003E8090
        W32(0x902F94u, c.esi);  // 00053CB6 mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 00053CC3 jz 0x00053CE0
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 00053CC5 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x1u);  // 00053CCF mov dword ptr [0x003F8498], 0x01
        W8(0x902F93u, uint8_t(0x1u));  // 00053CD9 mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00053CE0 mov edx, [esp+0x2C]
    c.eax = R32(c.edx + 0x10u);  // 00053CE4 mov eax, [edx+0x10]
    Push(c, c.eax);  // 00053CE7 push eax
    CallAt(c, 0x00078890, 0x00053CED);  // 00053CE8 call 0x00078890
    c.esi = R32(c.esp + 0x6Cu);  // 00053CED mov esi, [esp+0x6C]
    c.esp = c.esp + 0x4u;  // 00053CF1 add esp, 0x04
    if (int32_t(c.esi) > 0) {  // 00053CF6 jle 0x00053EFC
        if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 00053D03 jz 0x00053D1B
            c.edx = 0x1u;  // 00053D05 mov edx, 0x01
            c.ecx = 0x40300u;  // 00053D0A mov ecx, 0x40300
            CallAt(c, 0x003E89F0, 0x00053D14);  // 00053D0F call 0x003E89F0
            W8(0x902F58u, uint8_t(0x1u));  // 00053D14 mov byte ptr [0x00902F58], 0x01
        }
        c.eax = R32(0x902F5Cu);  // 00053D1B mov eax, [0x00902F5C]
        c.edi = 0x204u;  // 00053D20 mov edi, 0x204
        if (c.eax != c.edi) {  // 00053D27 jz 0x00053D3B
            c.edx = c.edi;  // 00053D29 mov edx, edi
            c.ecx = 0x4033Cu;  // 00053D2B mov ecx, 0x4033C
            CallAt(c, 0x003E89F0, 0x00053D35);  // 00053D30 call 0x003E89F0
            W32(0x902F5Cu, c.edi);  // 00053D35 mov [0x00902F5C], edi
        }
        c.eax = R32(0x902F60u);  // 00053D3B mov eax, [0x00902F60]
        if (c.eax != 0) {  // 00053D42 jz 0x00053D5A
            c.edx = 0u;  // 00053D44 xor edx, edx
            c.ecx = 0x40340u;  // 00053D46 mov ecx, 0x40340
            CallAt(c, 0x003E89F0, 0x00053D50);  // 00053D4B call 0x003E89F0
            W32(0x902F60u, 0x0u);  // 00053D50 mov dword ptr [0x00902F60], 0x00
        }
        if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 00053D61 jz 0x00053D79
            c.edx = 0x1u;  // 00053D63 mov edx, 0x01
            c.ecx = 0x40304u;  // 00053D68 mov ecx, 0x40304
            CallAt(c, 0x003E89F0, 0x00053D72);  // 00053D6D call 0x003E89F0
            W8(0x902F64u, uint8_t(0x1u));  // 00053D72 mov byte ptr [0x00902F64], 0x01
        }
        c.eax = R32(0x902F78u);  // 00053D79 mov eax, [0x00902F78]
        c.edi = 0x8006u;  // 00053D7E mov edi, 0x8006
        if (c.eax != c.edi) {  // 00053D85 jz 0x00053D99
            c.edx = c.edi;  // 00053D87 mov edx, edi
            c.ecx = 0x40350u;  // 00053D89 mov ecx, 0x40350
            CallAt(c, 0x003E89F0, 0x00053D93);  // 00053D8E call 0x003E89F0
            W32(0x902F78u, c.edi);  // 00053D93 mov [0x00902F78], edi
        }
        c.eax = R32(0x902F68u);  // 00053D99 mov eax, [0x00902F68]
        c.edi = 0x302u;  // 00053D9E mov edi, 0x302
        if (c.eax != c.edi) {  // 00053DA5 jz 0x00053DB9
            c.edx = c.edi;  // 00053DA7 mov edx, edi
            c.ecx = 0x40344u;  // 00053DA9 mov ecx, 0x40344
            CallAt(c, 0x003E89F0, 0x00053DB3);  // 00053DAE call 0x003E89F0
            W32(0x902F68u, c.edi);  // 00053DB3 mov [0x00902F68], edi
        }
        c.eax = R32(0x902F6Cu);  // 00053DB9 mov eax, [0x00902F6C]
        c.edi = 0x1u;  // 00053DBE mov edi, 0x01
        if (c.eax != c.edi) {  // 00053DC5 jz 0x00053DD9
            c.edx = c.edi;  // 00053DC7 mov edx, edi
            c.ecx = 0x40348u;  // 00053DC9 mov ecx, 0x40348
            CallAt(c, 0x003E89F0, 0x00053DD3);  // 00053DCE call 0x003E89F0
            W32(0x902F6Cu, c.edi);  // 00053DD3 mov [0x00902F6C], edi
        }
        c.ecx = R32(0x901F6Cu);  // 00053DD9 mov ecx, [0x00901F6C]
        Push(c, c.ebx);  // 00053DDF push ebx
        Push(c, 0x2u);  // 00053DE0 push 0x02
        Push(c, c.ecx);  // 00053DE2 push ecx
        Push(c, 0x0u);  // 00053DE3 push 0x00
        CallAt(c, 0x0006A760, 0x00053DEA);  // 00053DE5 call 0x0006A760
        c.ecx = R32(0x3F8320u);  // 00053DEA mov ecx, [0x003F8320]
        c.edx = R32(0x901F6Cu);  // 00053DF0 mov edx, [0x00901F6C]
        Push(c, c.ebx);  // 00053DF6 push ebx
        Push(c, 0x2u);  // 00053DF7 push 0x02
        Push(c, c.edx);  // 00053DF9 push edx
        c.ecx = c.ecx | c.edi;  // 00053DFA or ecx, edi
        Push(c, c.edi);  // 00053DFC push edi
        W32(0x3F5C68u, c.ebx);  // 00053DFD mov [0x003F5C68], ebx
        W32(0x3F5C6Cu, c.ebx);  // 00053E03 mov [0x003F5C6C], ebx
        W32(0x3F8320u, c.ecx);  // 00053E09 mov [0x003F8320], ecx
        W32(0x3F5C70u, c.ebx);  // 00053E0F mov [0x003F5C70], ebx
        CallAt(c, 0x0006A760, 0x00053E1A);  // 00053E15 call 0x0006A760
        c.ecx = R32(0x3F8320u);  // 00053E1A mov ecx, [0x003F8320]
        c.eax = R32(0x901F6Cu);  // 00053E20 mov eax, [0x00901F6C]
        Push(c, c.ebx);  // 00053E25 push ebx
        Push(c, 0x2u);  // 00053E26 push 0x02
        Push(c, c.eax);  // 00053E28 push eax
        c.ecx = c.ecx | 0x2u;  // 00053E29 or ecx, 0x02
        Push(c, 0x2u);  // 00053E2C push 0x02
        W32(0x3F5CE8u, c.ebx);  // 00053E2E mov [0x003F5CE8], ebx
        W32(0x3F5CECu, c.ebx);  // 00053E34 mov [0x003F5CEC], ebx
        W32(0x3F8320u, c.ecx);  // 00053E3A mov [0x003F8320], ecx
        W32(0x3F5CF0u, c.ebx);  // 00053E40 mov [0x003F5CF0], ebx
        CallAt(c, 0x0006A760, 0x00053E4B);  // 00053E46 call 0x0006A760
        c.edi = R32(0x3F8320u);  // 00053E4B mov edi, [0x003F8320]
        c.ecx = R32(0x901F6Cu);  // 00053E51 mov ecx, [0x00901F6C]
        Push(c, c.ebx);  // 00053E57 push ebx
        Push(c, 0x2u);  // 00053E58 push 0x02
        Push(c, c.ecx);  // 00053E5A push ecx
        c.edi = c.edi | 0x4u;  // 00053E5B or edi, 0x04
        Push(c, c.ebx);  // 00053E5E push ebx
        W32(0x3F5D68u, c.ebx);  // 00053E5F mov [0x003F5D68], ebx
        W32(0x3F5D6Cu, c.ebx);  // 00053E65 mov [0x003F5D6C], ebx
        W32(0x3F8320u, c.edi);  // 00053E6B mov [0x003F8320], edi
        W32(0x3F5D70u, c.ebx);  // 00053E71 mov [0x003F5D70], ebx
        CallAt(c, 0x0006A760, 0x00053E7C);  // 00053E77 call 0x0006A760
        c.ecx = R32(0x3F8320u);  // 00053E7C mov ecx, [0x003F8320]
        c.ecx = c.ecx | 0x8u;  // 00053E82 or ecx, 0x08
        c.esp = c.esp + 0x40u;  // 00053E85 add esp, 0x40
        ua = c.esi; ub = 0x2u;
        W32(0x3F5DE8u, c.ebx);  // 00053E8B mov [0x003F5DE8], ebx
        W32(0x3F5DECu, c.ebx);  // 00053E91 mov [0x003F5DEC], ebx
        W32(0x3F8320u, c.ecx);  // 00053E97 mov [0x003F8320], ecx
        W32(0x3F5DF0u, c.ebx);  // 00053E9D mov [0x003F5DF0], ebx
        if (int32_t(ua) > int32_t(ub)) {  // 00053EA3 jle 0x00053ED2
            c.edx = c.esi * 8 + 0x902204u;  // 00053EA5 lea edx, [esi*8+0x902204]
            Push(c, c.edx);  // 00053EAC push edx
            CallAt(c, 0x000760C0, 0x00053EB2);  // 00053EAD call 0x000760C0
            c.eax = c.esi * 4 + 0x902230u;  // 00053EB2 lea eax, [esi*4+0x902230]
            Push(c, c.eax);  // 00053EB9 push eax
            CallAt(c, 0x000760A0, 0x00053EBF);  // 00053EBA call 0x000760A0
            c.ecx = R32(c.esp + 0x34u);  // 00053EBF mov ecx, [esp+0x34]
            c.edx = R32(c.ecx + 0x10u);  // 00053EC3 mov edx, [ecx+0x10]
            Push(c, c.edx);  // 00053EC6 push edx
            CallAt(c, 0x00078890, 0x00053ECC);  // 00053EC7 call 0x00078890
            c.esp = c.esp + 0xCu;  // 00053ECC add esp, 0x0C
            c.esi = c.esi - 0x2u;  // 00053ECF sub esi, 0x02
        }
        c.eax = c.esi * 8 + 0x902214u;  // 00053ED2 lea eax, [esi*8+0x902214]
        Push(c, c.eax);  // 00053ED9 push eax
        CallAt(c, 0x000760C0, 0x00053EDF);  // 00053EDA call 0x000760C0
        c.ecx = c.esi * 4 + 0x902238u;  // 00053EDF lea ecx, [esi*4+0x902238]
        Push(c, c.ecx);  // 00053EE6 push ecx
        CallAt(c, 0x000760A0, 0x00053EEC);  // 00053EE7 call 0x000760A0
        c.edx = R32(c.esp + 0x34u);  // 00053EEC mov edx, [esp+0x34]
        c.eax = R32(c.edx + 0x10u);  // 00053EF0 mov eax, [edx+0x10]
        Push(c, c.eax);  // 00053EF3 push eax
        CallAt(c, 0x00078890, 0x00053EF9);  // 00053EF4 call 0x00078890
        c.esp = c.esp + 0xCu;  // 00053EF9 add esp, 0x0C
    }
    c.edi = Pop(c);  // 00053EFC pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00053EFD or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 00053F00 pop esi
    W32(0x902FF0u, 0x9u);  // 00053F01 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 00053F0B mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00053F10 mov [0x00902FF8], eax
    c.ebx = Pop(c);  // 00053F15 pop ebx
    c.esp = c.ebp;  // 00053F16 mov esp, ebp
    c.ebp = Pop(c);  // 00053F18 pop ebp
    return Ret(c);  // 00053F19 ret
}

// cdSky_Draw (00054AD0): (ecx the draw node) a mesh section drawn with the sky shader: no depth writes or culling, the matrix without the camera's place, the sky's colours and texture, and the section drawn (nglDrawMeshSection)
void cdSky_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00054AD0 push ebp
    c.ebp = c.esp;  // 00054AD1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00054AD3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x184u;  // 00054AD6 sub esp, 0x184
    c.eax = R32(0x902FACu);  // 00054ADC mov eax, [0x00902FAC]
    Push(c, c.ebx);  // 00054AE1 push ebx
    Push(c, c.esi);  // 00054AE2 push esi
    Push(c, c.edi);  // 00054AE3 push edi
    c.edi = 0u;  // 00054AE4 xor edi, edi
    ua = c.eax; ub = c.edi;
    c.ebx = c.ecx;  // 00054AE8 mov ebx, ecx
    if (ua != ub) {  // 00054AEA jz 0x00054AF8
        Push(c, c.edi);  // 00054AEC push edi
        CallAt(c, 0x003E80F0, 0x00054AF2);  // 00054AED call 0x003E80F0
        W32(0x902FACu, c.edi);  // 00054AF2 mov [0x00902FAC], edi
    }
    c.eax = R32(c.ebx + 0x14u);  // 00054AF8 mov eax, [ebx+0x14]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x20u)));  // 00054AFB mov cl, byte ptr [eax+0x20]
    ua = (c.ecx & 0xFF);
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 00054B00 mov al, byte ptr [0x00902F58]
    if (ua != 0) {  // 00054B05 jz 0x00054BE0
        if ((c.eax & 0xFF) != 0x1u) {  // 00054B0D jz 0x00054B25
            c.edx = 0x1u;  // 00054B0F mov edx, 0x01
            c.ecx = 0x40300u;  // 00054B14 mov ecx, 0x40300
            CallAt(c, 0x003E89F0, 0x00054B1E);  // 00054B19 call 0x003E89F0
            W8(0x902F58u, uint8_t(0x1u));  // 00054B1E mov byte ptr [0x00902F58], 0x01
        }
        c.eax = R32(0x902F5Cu);  // 00054B25 mov eax, [0x00902F5C]
        c.esi = 0x204u;  // 00054B2A mov esi, 0x204
        if (c.eax != c.esi) {  // 00054B31 jz 0x00054B45
            c.edx = c.esi;  // 00054B33 mov edx, esi
            c.ecx = 0x4033Cu;  // 00054B35 mov ecx, 0x4033C
            CallAt(c, 0x003E89F0, 0x00054B3F);  // 00054B3A call 0x003E89F0
            W32(0x902F5Cu, c.esi);  // 00054B3F mov [0x00902F5C], esi
        }
        if (R32(0x902F60u) != c.edi) {  // 00054B4B jz 0x00054B5F
            c.edx = 0u;  // 00054B4D xor edx, edx
            c.ecx = 0x40340u;  // 00054B4F mov ecx, 0x40340
            CallAt(c, 0x003E89F0, 0x00054B59);  // 00054B54 call 0x003E89F0
            W32(0x902F60u, c.edi);  // 00054B59 mov [0x00902F60], edi
        }
        if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 00054B66 jz 0x00054B7E
            c.edx = 0x1u;  // 00054B68 mov edx, 0x01
            c.ecx = 0x40304u;  // 00054B6D mov ecx, 0x40304
            CallAt(c, 0x003E89F0, 0x00054B77);  // 00054B72 call 0x003E89F0
            W8(0x902F64u, uint8_t(0x1u));  // 00054B77 mov byte ptr [0x00902F64], 0x01
        }
        c.eax = R32(0x902F78u);  // 00054B7E mov eax, [0x00902F78]
        c.esi = 0x8006u;  // 00054B83 mov esi, 0x8006
        if (c.eax != c.esi) {  // 00054B8A jz 0x00054B9E
            c.edx = c.esi;  // 00054B8C mov edx, esi
            c.ecx = 0x40350u;  // 00054B8E mov ecx, 0x40350
            CallAt(c, 0x003E89F0, 0x00054B98);  // 00054B93 call 0x003E89F0
            W32(0x902F78u, c.esi);  // 00054B98 mov [0x00902F78], esi
        }
        c.eax = R32(0x902F68u);  // 00054B9E mov eax, [0x00902F68]
        c.esi = 0x302u;  // 00054BA3 mov esi, 0x302
        if (c.eax != c.esi) {  // 00054BAA jz 0x00054BBE
            c.edx = c.esi;  // 00054BAC mov edx, esi
            c.ecx = 0x40344u;  // 00054BAE mov ecx, 0x40344
            CallAt(c, 0x003E89F0, 0x00054BB8);  // 00054BB3 call 0x003E89F0
            W32(0x902F68u, c.esi);  // 00054BB8 mov [0x00902F68], esi
        }
        c.eax = R32(0x902F6Cu);  // 00054BBE mov eax, [0x00902F6C]
        c.esi = 0x303u;  // 00054BC3 mov esi, 0x303
        if (c.eax == c.esi) goto loc_00054C13;  // 00054BCA jz 0x00054C13
        c.edx = c.esi;  // 00054BCC mov edx, esi
        c.ecx = 0x40348u;  // 00054BCE mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x00054BD8);  // 00054BD3 call 0x003E89F0
        W32(0x902F6Cu, c.esi);  // 00054BD8 mov [0x00902F6C], esi
        goto loc_00054C13;  // 00054BDE jmp 0x00054C13
    }
    if ((c.eax & 0xFF) != 0) {  // 00054BE2 jz 0x00054BF7
        c.edx = 0u;  // 00054BE4 xor edx, edx
        c.ecx = 0x40300u;  // 00054BE6 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00054BF0);  // 00054BEB call 0x003E89F0
        W8(0x902F58u, uint8_t(0x0u));  // 00054BF0 mov byte ptr [0x00902F58], 0x00
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 00054BF7 mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) == 0) goto loc_00054C13;  // 00054BFE jz 0x00054C13
    c.edx = 0u;  // 00054C00 xor edx, edx
    c.ecx = 0x40304u;  // 00054C02 mov ecx, 0x40304
    CallAt(c, 0x003E89F0, 0x00054C0C);  // 00054C07 call 0x003E89F0
    W8(0x902F64u, uint8_t(0x0u));  // 00054C0C mov byte ptr [0x00902F64], 0x00
loc_00054C13:
    SetLow8(c.eax, uint32_t(R8(0x902F93u)));  // 00054C13 mov al, byte ptr [0x00902F93]
    if ((c.eax & 0xFF) != 0) {  // 00054C1A jz 0x00054C33
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 00054C1C or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 00054C26 mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x0u));  // 00054C2C mov byte ptr [0x00902F93], 0x00
    }
    c.eax = R32(0x902F80u);  // 00054C33 mov eax, [0x00902F80]
    ua = c.eax; ub = c.edi;
    SetLow8(c.ecx, uint32_t(R8(0x902F7Cu)));  // 00054C3A mov cl, byte ptr [0x00902F7C]
    W32(c.esp + 0x7Cu, c.eax);  // 00054C40 mov [esp+0x7C], eax
    W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 00054C44 mov byte ptr [esp+0x0F], cl
    if (ua != ub) {  // 00054C48 jz 0x00054C56
        Push(c, c.edi);  // 00054C4A push edi
        CallAt(c, 0x003E8210, 0x00054C50);  // 00054C4B call 0x003E8210
        W32(0x902F80u, c.edi);  // 00054C50 mov [0x00902F80], edi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F7Cu)));  // 00054C56 mov al, byte ptr [0x00902F7C]
    if ((c.eax & 0xFF) != 0) {  // 00054C5D jz 0x00054C72
        c.edx = 0u;  // 00054C5F xor edx, edx
        c.ecx = 0x4035Cu;  // 00054C61 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x00054C6B);  // 00054C66 call 0x003E89F0
        W8(0x902F7Cu, uint8_t(0x0u));  // 00054C6B mov byte ptr [0x00902F7C], 0x00
    }
    c.edx = R32(c.ebx + 0x14u);  // 00054C72 mov edx, [ebx+0x14]
    x87_push(c, double(F(0x901E90u)));  // 00054C75 fld [0x00901E90]
    { uint32_t ea = (uint32_t)(c.edx + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00054C7B fmul [edx+0x2C]
    c.xmm[0] = X86Xmm{};  // 00054C7E xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 00054C81 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00054C89 movss [esp+0x2C], xmm0
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00054C8F fmul [0x0083EDD8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00054C95 movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00054C9B movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00054CA1 movss [esp+0x20], xmm0
    { double v = ST(c, 0); x87_push(c, v); }  // 00054CA7 fld st0
    c.xmm[2] = M128(c.esp + 0x20u);  // 00054CA9 movaps xmm2, [esp+0x20]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 00054CAE fcos
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00054CB0 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00054CB6 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00054CBC movss [esp+0x20], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00054CC2 movss [esp+0x28], xmm1
    c.xmm[3] = M128(c.esp + 0x20u);  // 00054CC8 movaps xmm3, [esp+0x20]
    M128(c.esp + 0x50u) = c.xmm[3];  // 00054CCD movaps [esp+0x50], xmm3
    M128(c.esp + 0x40u) = c.xmm[2];  // 00054CD2 movaps [esp+0x40], xmm2
    FstpF(c, c.esp + 0x78u);  // 00054CD7 fstp [esp+0x78]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00054CDB fsin
    FstpF(c, c.esp + 0x3Cu);  // 00054CDD fstp [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00054CE1 movss xmm0, dword ptr [esp+0x3C]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 00054CE7 fld [esp+0x3C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00054CEB movss [esp+0x2C], xmm0
    { ST(c, 0) = -ST(c, 0); }  // 00054CF1 fchs
    LoadSS(c, 0, R32(0x83EAFCu));  // 00054CF3 movss xmm0, dword ptr [0x0083EAFC]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00054CFB movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00054D01 movss xmm0, dword ptr [esp+0x78]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00054D07 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00054D0D movss xmm0, dword ptr [esp+0x3C]
    FstpF(c, c.esp + 0x3Cu);  // 00054D13 fstp [esp+0x3C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00054D17 movss [esp+0x20], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 00054D1D movaps xmm0, [esp+0x20]
    M128(c.esp + 0x20u) = c.xmm[0];  // 00054D22 movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00054D27 movss xmm0, dword ptr [esp+0x78]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00054D2D movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EAFCu));  // 00054D33 movss xmm0, dword ptr [0x0083EAFC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00054D3B movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00054D41 movss xmm0, dword ptr [esp+0x3C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00054D47 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00054D4D movss xmm0, dword ptr [esp+0x78]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00054D53 movss [esp+0x10], xmm0
    c.xmm[4] = M128(c.esp + 0x10u);  // 00054D59 movaps xmm4, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[4];  // 00054D5E movaps [esp+0x10], xmm4
    c.eax = R32(c.esp + 0x10u);  // 00054D63 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 00054D67 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00054D6B mov edx, [esp+0x18]
    W32(c.esp + 0x100u, c.eax);  // 00054D6F mov [esp+0x100], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00054D76 mov eax, [esp+0x1C]
    W32(c.esp + 0x10Cu, c.eax);  // 00054D7A mov [esp+0x10C], eax
    c.eax = R32(c.esp + 0x28u);  // 00054D81 mov eax, [esp+0x28]
    W32(c.esp + 0x104u, c.ecx);  // 00054D85 mov [esp+0x104], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00054D8C mov ecx, [esp+0x20]
    W32(c.esp + 0x108u, c.edx);  // 00054D90 mov [esp+0x108], edx
    c.edx = R32(c.esp + 0x24u);  // 00054D97 mov edx, [esp+0x24]
    W32(c.esp + 0x118u, c.eax);  // 00054D9B mov [esp+0x118], eax
    c.eax = R32(c.esp + 0x54u);  // 00054DA2 mov eax, [esp+0x54]
    W32(c.esp + 0x110u, c.ecx);  // 00054DA6 mov [esp+0x110], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00054DAD mov ecx, [esp+0x2C]
    W32(c.esp + 0x114u, c.edx);  // 00054DB1 mov [esp+0x114], edx
    c.edx = R32(c.esp + 0x50u);  // 00054DB8 mov edx, [esp+0x50]
    W32(c.esp + 0x124u, c.eax);  // 00054DBC mov [esp+0x124], eax
    c.eax = R32(c.esp + 0x40u);  // 00054DC3 mov eax, [esp+0x40]
    W32(c.esp + 0x11Cu, c.ecx);  // 00054DC7 mov [esp+0x11C], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00054DCE mov ecx, [esp+0x58]
    W32(c.esp + 0x120u, c.edx);  // 00054DD2 mov [esp+0x120], edx
    c.edx = R32(c.esp + 0x5Cu);  // 00054DD9 mov edx, [esp+0x5C]
    W32(c.esp + 0x130u, c.eax);  // 00054DDD mov [esp+0x130], eax
    c.eax = R32(c.esp + 0x4Cu);  // 00054DE4 mov eax, [esp+0x4C]
    W32(c.esp + 0x128u, c.ecx);  // 00054DE8 mov [esp+0x128], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00054DEF mov ecx, [esp+0x44]
    W32(c.esp + 0x12Cu, c.edx);  // 00054DF3 mov [esp+0x12C], edx
    c.edx = R32(c.esp + 0x48u);  // 00054DFA mov edx, [esp+0x48]
    W32(c.esp + 0x13Cu, c.eax);  // 00054DFE mov [esp+0x13C], eax
    c.eax = R32(c.ebx + 0xCu);  // 00054E05 mov eax, [ebx+0x0C]
    W32(c.esp + 0x134u, c.ecx);  // 00054E08 mov [esp+0x134], ecx
    W32(c.esp + 0x138u, c.edx);  // 00054E0F mov [esp+0x138], edx
    c.eax = c.eax + 0x40u;  // 00054E16 add eax, 0x40
    c.ecx = c.eax;  // 00054E19 mov ecx, eax
    c.edx = R32(c.ecx);  // 00054E1B mov edx, [ecx]
    W32(c.esp + 0x40u, c.edx);  // 00054E1D mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 00054E21 mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00054E24 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 00054E28 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00054E2B mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 00054E2E mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.ecx);  // 00054E32 mov [esp+0x4C], ecx
    c.edx = c.eax + 0x10u;  // 00054E36 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00054E39 mov ecx, [edx]
    W32(c.esp + 0x50u, c.ecx);  // 00054E3B mov [esp+0x50], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00054E3F mov ecx, [edx+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00054E42 mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00054E46 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00054E49 mov edx, [edx+0x0C]
    c.xmm[6] = M128(c.esp + 0x40u);  // 00054E4C movaps xmm6, [esp+0x40]
    W32(c.esp + 0x58u, c.ecx);  // 00054E51 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00054E55 mov [esp+0x5C], edx
    c.ecx = c.eax + 0x20u;  // 00054E59 lea ecx, [eax+0x20]
    c.edx = R32(c.ecx);  // 00054E5C mov edx, [ecx]
    W32(c.esp + 0x60u, c.edx);  // 00054E5E mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x4u);  // 00054E62 mov edx, [ecx+0x04]
    W32(c.esp + 0x64u, c.edx);  // 00054E65 mov [esp+0x64], edx
    c.edx = R32(c.ecx + 0x8u);  // 00054E69 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00054E6C mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x30u;  // 00054E6F add eax, 0x30
    W32(c.esp + 0x68u, c.edx);  // 00054E72 mov [esp+0x68], edx
    c.edx = R32(c.eax);  // 00054E76 mov edx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 00054E78 mov [esp+0x6C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00054E7C mov ecx, [eax+0x04]
    c.xmm[0] = M128(c.esp + 0x60u);  // 00054E7F movaps xmm0, [esp+0x60]
    W32(c.esp + 0x10u, c.edx);  // 00054E84 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 00054E88 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00054E8B mov eax, [eax+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 00054E8E mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 00054E92 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 00054E96 mov [esp+0x1C], eax
    c.xmm[5] = c.xmm[0];  // 00054E9A movaps xmm5, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); X86Xmm a = c.xmm[0], b = kernel::G<X86Xmm>(ea); c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[3]; }  // 00054E9D shufps xmm0, [esp+0x10], 0xEE
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); X86Xmm a = c.xmm[5], b = kernel::G<X86Xmm>(ea); c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[1]; }  // 00054EA3 shufps xmm5, [esp+0x10], 0x44
    c.xmm[1] = c.xmm[6];  // 00054EA9 movaps xmm1, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); X86Xmm a = c.xmm[1], b = kernel::G<X86Xmm>(ea); c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[1]; }  // 00054EAC shufps xmm1, [esp+0x50], 0x44
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); X86Xmm a = c.xmm[6], b = kernel::G<X86Xmm>(ea); c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[3]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[3]; }  // 00054EB2 shufps xmm6, [esp+0x50], 0xEE
    c.xmm[7] = c.xmm[0];  // 00054EB8 movaps xmm7, xmm0
    c.xmm[0] = c.xmm[1];  // 00054EBB movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[5], 0x88u);  // 00054EBE shufps xmm0, xmm5, 0x88
    M128(c.esp + 0x60u) = c.xmm[0];  // 00054EC2 movaps [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 00054EC7 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 00054ECB mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 00054ECF mov eax, [esp+0x68]
    ShufPs(c.xmm[1], c.xmm[5], 0xDDu);  // 00054ED3 shufps xmm1, xmm5, 0xDD
    c.xmm[5] = c.xmm[1];  // 00054ED7 movaps xmm5, xmm1
    M128(c.esp + 0x50u) = c.xmm[5];  // 00054EDA movaps [esp+0x50], xmm5
    W32(c.esp + 0xC0u, c.ecx);  // 00054EDF mov [esp+0xC0], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00054EE6 mov ecx, [esp+0x6C]
    W32(c.esp + 0xC4u, c.edx);  // 00054EEA mov [esp+0xC4], edx
    c.edx = R32(c.esp + 0x50u);  // 00054EF1 mov edx, [esp+0x50]
    W32(c.esp + 0xC8u, c.eax);  // 00054EF5 mov [esp+0xC8], eax
    c.eax = R32(c.esp + 0x54u);  // 00054EFC mov eax, [esp+0x54]
    c.xmm[1] = c.xmm[6];  // 00054F00 movaps xmm1, xmm6
    ShufPs(c.xmm[1], c.xmm[7], 0x88u);  // 00054F03 shufps xmm1, xmm7, 0x88
    M128(c.esp + 0x40u) = c.xmm[1];  // 00054F07 movaps [esp+0x40], xmm1
    W32(c.esp + 0xCCu, c.ecx);  // 00054F0C mov [esp+0xCC], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00054F13 mov ecx, [esp+0x58]
    W32(c.esp + 0xD0u, c.edx);  // 00054F17 mov [esp+0xD0], edx
    c.edx = R32(c.esp + 0x5Cu);  // 00054F1E mov edx, [esp+0x5C]
    W32(c.esp + 0xD4u, c.eax);  // 00054F22 mov [esp+0xD4], eax
    c.eax = R32(c.esp + 0x40u);  // 00054F29 mov eax, [esp+0x40]
    W32(c.esp + 0xD8u, c.ecx);  // 00054F2D mov [esp+0xD8], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00054F34 mov ecx, [esp+0x44]
    W32(c.esp + 0xDCu, c.edx);  // 00054F38 mov [esp+0xDC], edx
    c.edx = R32(c.esp + 0x48u);  // 00054F3F mov edx, [esp+0x48]
    W32(c.esp + 0xE0u, c.eax);  // 00054F43 mov [esp+0xE0], eax
    c.eax = R32(c.esp + 0x4Cu);  // 00054F4A mov eax, [esp+0x4C]
    ShufPs(c.xmm[6], c.xmm[7], 0xDDu);  // 00054F4E shufps xmm6, xmm7, 0xDD
    M128(c.esp + 0x10u) = c.xmm[6];  // 00054F52 movaps [esp+0x10], xmm6
    W32(c.esp + 0xE4u, c.ecx);  // 00054F57 mov [esp+0xE4], ecx
    W32(c.esp + 0xE8u, c.edx);  // 00054F5E mov [esp+0xE8], edx
    W32(c.esp + 0xECu, c.eax);  // 00054F65 mov [esp+0xEC], eax
    c.xmm[6] = c.xmm[4];  // 00054F6C movaps xmm6, xmm4
    ShufPs(c.xmm[6], c.xmm[4], 0xAAu);  // 00054F6F shufps xmm6, xmm4, 0xAA
    c.xmm[7] = c.xmm[1];  // 00054F73 movaps xmm7, xmm1
    MulPs(c.xmm[7], c.xmm[6]);  // 00054F76 mulps xmm7, xmm6
    c.xmm[6] = c.xmm[4];  // 00054F79 movaps xmm6, xmm4
    ShufPs(c.xmm[6], c.xmm[4], 0x55u);  // 00054F7C shufps xmm6, xmm4, 0x55
    MulPs(c.xmm[5], c.xmm[6]);  // 00054F80 mulps xmm5, xmm6
    c.xmm[6] = c.xmm[4];  // 00054F83 movaps xmm6, xmm4
    ShufPs(c.xmm[6], c.xmm[4], 0x00u);  // 00054F86 shufps xmm6, xmm4, 0x00
    c.xmm[4] = c.xmm[0];  // 00054F8A movaps xmm4, xmm0
    MulPs(c.xmm[4], c.xmm[6]);  // 00054F8D mulps xmm4, xmm6
    AddPs(c.xmm[4], c.xmm[5]);  // 00054F90 addps xmm4, xmm5
    AddPs(c.xmm[4], c.xmm[7]);  // 00054F93 addps xmm4, xmm7
    c.xmm[7] = M128(c.esp + 0x50u);  // 00054F96 movaps xmm7, [esp+0x50]
    M128(c.esp + 0x60u) = c.xmm[4];  // 00054F9B movaps [esp+0x60], xmm4
    c.xmm[4] = M128(c.esp + 0x20u);  // 00054FA0 movaps xmm4, [esp+0x20]
    c.xmm[6] = c.xmm[1];  // 00054FA5 movaps xmm6, xmm1
    c.xmm[5] = c.xmm[4];  // 00054FA8 movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[4], 0xAAu);  // 00054FAB shufps xmm5, xmm4, 0xAA
    MulPs(c.xmm[6], c.xmm[5]);  // 00054FAF mulps xmm6, xmm5
    c.xmm[5] = c.xmm[4];  // 00054FB2 movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[4], 0x55u);  // 00054FB5 shufps xmm5, xmm4, 0x55
    MulPs(c.xmm[7], c.xmm[5]);  // 00054FB9 mulps xmm7, xmm5
    c.xmm[5] = c.xmm[4];  // 00054FBC movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[4], 0x00u);  // 00054FBF shufps xmm5, xmm4, 0x00
    c.xmm[4] = c.xmm[0];  // 00054FC3 movaps xmm4, xmm0
    MulPs(c.xmm[4], c.xmm[5]);  // 00054FC6 mulps xmm4, xmm5
    c.ecx = R32(c.esp + 0x10u);  // 00054FC9 mov ecx, [esp+0x10]
    c.xmm[5] = c.xmm[3];  // 00054FCD movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0xAAu);  // 00054FD0 shufps xmm5, xmm3, 0xAA
    AddPs(c.xmm[4], c.xmm[7]);  // 00054FD4 addps xmm4, xmm7
    c.xmm[7] = M128(c.esp + 0x50u);  // 00054FD7 movaps xmm7, [esp+0x50]
    AddPs(c.xmm[4], c.xmm[6]);  // 00054FDC addps xmm4, xmm6
    c.xmm[6] = c.xmm[1];  // 00054FDF movaps xmm6, xmm1
    MulPs(c.xmm[6], c.xmm[5]);  // 00054FE2 mulps xmm6, xmm5
    c.xmm[5] = c.xmm[3];  // 00054FE5 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x55u);  // 00054FE8 shufps xmm5, xmm3, 0x55
    MulPs(c.xmm[7], c.xmm[5]);  // 00054FEC mulps xmm7, xmm5
    c.edx = R32(c.esp + 0x14u);  // 00054FEF mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 00054FF3 mov eax, [esp+0x18]
    c.xmm[5] = c.xmm[3];  // 00054FF7 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x00u);  // 00054FFA shufps xmm5, xmm3, 0x00
    c.xmm[3] = c.xmm[0];  // 00054FFE movaps xmm3, xmm0
    MulPs(c.xmm[3], c.xmm[5]);  // 00055001 mulps xmm3, xmm5
    c.xmm[5] = c.xmm[2];  // 00055004 movaps xmm5, xmm2
    ShufPs(c.xmm[5], c.xmm[2], 0xAAu);  // 00055007 shufps xmm5, xmm2, 0xAA
    MulPs(c.xmm[1], c.xmm[5]);  // 0005500B mulps xmm1, xmm5
    c.xmm[5] = c.xmm[1];  // 0005500E movaps xmm5, xmm1
    c.xmm[1] = c.xmm[2];  // 00055011 movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[2], 0x55u);  // 00055014 shufps xmm1, xmm2, 0x55
    AddPs(c.xmm[3], c.xmm[7]);  // 00055018 addps xmm3, xmm7
    AddPs(c.xmm[3], c.xmm[6]);  // 0005501B addps xmm3, xmm6
    c.xmm[6] = c.xmm[1];  // 0005501E movaps xmm6, xmm1
    c.xmm[1] = M128(c.esp + 0x50u);  // 00055021 movaps xmm1, [esp+0x50]
    MulPs(c.xmm[1], c.xmm[6]);  // 00055026 mulps xmm1, xmm6
    c.xmm[6] = c.xmm[2];  // 00055029 movaps xmm6, xmm2
    ShufPs(c.xmm[6], c.xmm[2], 0x00u);  // 0005502C shufps xmm6, xmm2, 0x00
    MulPs(c.xmm[0], c.xmm[6]);  // 00055030 mulps xmm0, xmm6
    c.xmm[2] = c.xmm[0];  // 00055033 movaps xmm2, xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00055036 movaps xmm0, [esp+0x10]
    AddPs(c.xmm[0], c.xmm[2]);  // 0005503B addps xmm0, xmm2
    AddPs(c.xmm[0], c.xmm[1]);  // 0005503E addps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 00055041 movaps xmm1, xmm0
    AddPs(c.xmm[1], c.xmm[5]);  // 00055044 addps xmm1, xmm5
    c.xmm[5] = M128(c.esp + 0x60u);  // 00055047 movaps xmm5, [esp+0x60]
    c.xmm[0] = c.xmm[5];  // 0005504C movaps xmm0, xmm5
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 0005504F shufps xmm0, xmm4, 0x44
    c.xmm[2] = c.xmm[3];  // 00055053 movaps xmm2, xmm3
    ShufPs(c.xmm[2], c.xmm[1], 0x44u);  // 00055056 shufps xmm2, xmm1, 0x44
    ShufPs(c.xmm[3], c.xmm[1], 0xEEu);  // 0005505A shufps xmm3, xmm1, 0xEE
    W32(c.esp + 0xF0u, c.ecx);  // 0005505E mov [esp+0xF0], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00055065 mov ecx, [esp+0x1C]
    c.xmm[1] = c.xmm[0];  // 00055069 movaps xmm1, xmm0
    ShufPs(c.xmm[5], c.xmm[4], 0xEEu);  // 0005506C shufps xmm5, xmm4, 0xEE
    ShufPs(c.xmm[1], c.xmm[2], 0x88u);  // 00055070 shufps xmm1, xmm2, 0x88
    W32(c.esp + 0xF4u, c.edx);  // 00055074 mov [esp+0xF4], edx
    W32(c.esp + 0xF8u, c.eax);  // 0005507B mov [esp+0xF8], eax
    W32(c.esp + 0xFCu, c.ecx);  // 00055082 mov [esp+0xFC], ecx
    c.xmm[4] = c.xmm[5];  // 00055089 movaps xmm4, xmm5
    M128(c.esp + 0x60u) = c.xmm[1];  // 0005508C movaps [esp+0x60], xmm1
    ShufPs(c.xmm[0], c.xmm[2], 0xDDu);  // 00055091 shufps xmm0, xmm2, 0xDD
    Push(c, 0x1B920u);  // 00055095 push 0x1B920
    Push(c, 0x4u);  // 0005509A push 0x04
    M128(c.esp + 0x48u) = c.xmm[0];  // 0005509C movaps [esp+0x48], xmm0
    c.xmm[0] = c.xmm[4];  // 000550A1 movaps xmm0, xmm4
    Push(c, 0x10u);  // 000550A4 push 0x10
    c.edx = c.esp + 0x8Cu;  // 000550A6 lea edx, [esp+0x8C]
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000550AD shufps xmm0, xmm3, 0x88
    ShufPs(c.xmm[4], c.xmm[3], 0xDDu);  // 000550B1 shufps xmm4, xmm3, 0xDD
    Push(c, c.edx);  // 000550B5 push edx
    M128(c.esp + 0x30u) = c.xmm[0];  // 000550B6 movaps [esp+0x30], xmm0
    M128(c.esp + 0x20u) = c.xmm[4];  // 000550BB movaps [esp+0x20], xmm4
    CallAt(c, 0x00011240, 0x000550C5);  // 000550C0 call 0x00011240
    c.eax = R32(c.esp + 0x60u);  // 000550C5 mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x64u);  // 000550C9 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x68u);  // 000550CD mov edx, [esp+0x68]
    LoadSS(c, 2, R32(0x901E90u));  // 000550D1 movss xmm2, dword ptr [0x00901E90]
    LoadSS(c, 3, R32(0x83EBF8u));  // 000550D9 movss xmm3, dword ptr [0x0083EBF8]
    W32(c.esp + 0x80u, c.eax);  // 000550E1 mov [esp+0x80], eax
    c.eax = R32(c.esp + 0x6Cu);  // 000550E8 mov eax, [esp+0x6C]
    W32(c.esp + 0x84u, c.ecx);  // 000550EC mov [esp+0x84], ecx
    c.ecx = R32(c.esp + 0x40u);  // 000550F3 mov ecx, [esp+0x40]
    W32(c.esp + 0x88u, c.edx);  // 000550F7 mov [esp+0x88], edx
    c.edx = R32(c.esp + 0x44u);  // 000550FE mov edx, [esp+0x44]
    W32(c.esp + 0x8Cu, c.eax);  // 00055102 mov [esp+0x8C], eax
    c.eax = R32(c.esp + 0x48u);  // 00055109 mov eax, [esp+0x48]
    W32(c.esp + 0x90u, c.ecx);  // 0005510D mov [esp+0x90], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00055114 mov ecx, [esp+0x4C]
    W32(c.esp + 0x94u, c.edx);  // 00055118 mov [esp+0x94], edx
    c.edx = R32(c.esp + 0x20u);  // 0005511F mov edx, [esp+0x20]
    W32(c.esp + 0x98u, c.eax);  // 00055123 mov [esp+0x98], eax
    c.eax = R32(c.esp + 0x24u);  // 0005512A mov eax, [esp+0x24]
    W32(c.esp + 0x9Cu, c.ecx);  // 0005512E mov [esp+0x9C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00055135 mov ecx, [esp+0x28]
    W32(c.esp + 0xA0u, c.edx);  // 00055139 mov [esp+0xA0], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00055140 mov edx, [esp+0x2C]
    W32(c.esp + 0xA4u, c.eax);  // 00055144 mov [esp+0xA4], eax
    c.eax = R32(c.esp + 0x10u);  // 0005514B mov eax, [esp+0x10]
    W32(c.esp + 0xA8u, c.ecx);  // 0005514F mov [esp+0xA8], ecx
    c.ecx = R32(c.esp + 0x14u);  // 00055156 mov ecx, [esp+0x14]
    W32(c.esp + 0xACu, c.edx);  // 0005515A mov [esp+0xAC], edx
    c.edx = R32(c.esp + 0x18u);  // 00055161 mov edx, [esp+0x18]
    W32(c.esp + 0xB0u, c.eax);  // 00055165 mov [esp+0xB0], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0005516C mov eax, [esp+0x1C]
    W32(c.esp + 0xB4u, c.ecx);  // 00055170 mov [esp+0xB4], ecx
    W32(c.esp + 0xB8u, c.edx);  // 00055177 mov [esp+0xB8], edx
    W32(c.esp + 0xBCu, c.eax);  // 0005517E mov [esp+0xBC], eax
    c.eax = R32(c.ebx + 0x14u);  // 00055185 mov eax, [ebx+0x14]
    c.ecx = 0x10u;  // 00055188 mov ecx, 0x10
    c.esi = c.esp + 0x80u;  // 0005518D lea esi, [esp+0x80]
    c.edi = c.esp + 0x140u;  // 00055194 lea edi, [esp+0x140]
    x86_rep_movs(c, kernel::g_base, 4);  // 0005519B rep movsd
    LoadSS(c, 0, R32(c.eax + 0x24u));  // 0005519D movss xmm0, dword ptr [eax+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000551A2 mulss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000551A6 mulss xmm0, xmm3
    W32(c.esp + 0x180u, c.xmm[0].u[0]);  // 000551AA movss [esp+0x180], xmm0
    LoadSS(c, 1, R32(c.eax + 0x28u));  // 000551B3 movss xmm1, dword ptr [eax+0x28]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000551B8 cvttss2si ecx, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000551BC mulss xmm1, xmm2
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 000551C0 cvtsi2ss xmm2, ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000551C4 mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000551C8 subss xmm0, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 000551CC cvttss2si edx, xmm1
    W32(c.esp + 0x180u, c.xmm[0].u[0]);  // 000551D0 movss [esp+0x180], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000551D9 cvtsi2ss xmm0, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000551DD subss xmm1, xmm0
    Push(c, 0x14u);  // 000551E1 push 0x14
    c.edx = c.esp + 0x144u;  // 000551E3 lea edx, [esp+0x144]
    c.ecx = 0x6u;  // 000551EA mov ecx, 0x06
    W32(c.esp + 0x188u, c.xmm[1].u[0]);  // 000551EF movss [esp+0x188], xmm1
    CallAt(c, 0x003E7490, 0x000551FD);  // 000551F8 call 0x003E7490
    Push(c, 0x90225Cu);  // 000551FD push 0x90225C
    CallAt(c, 0x000760C0, 0x00055207);  // 00055202 call 0x000760C0
    c.eax = R32(c.ebx + 0x14u);  // 00055207 mov eax, [ebx+0x14]
    c.ecx = R32(c.eax + 0x1Cu);  // 0005520A mov ecx, [eax+0x1C]
    Push(c, 0x3u);  // 0005520D push 0x03
    Push(c, 0x2u);  // 0005520F push 0x02
    Push(c, c.ecx);  // 00055211 push ecx
    Push(c, 0x0u);  // 00055212 push 0x00
    CallAt(c, 0x0006A760, 0x00055219);  // 00055214 call 0x0006A760
    c.eax = 0x1u;  // 00055219 mov eax, 0x01
    W32(0x3F5C68u, c.eax);  // 0005521E mov [0x003F5C68], eax
    c.esi = R32(0x3F8320u);  // 00055223 mov esi, [0x003F8320]
    c.esi = c.esi | c.eax;  // 00055229 or esi, eax
    Push(c, 0x902264u);  // 0005522B push 0x902264
    W32(0x3F8320u, c.esi);  // 00055230 mov [0x003F8320], esi
    W32(0x3F5C6Cu, c.eax);  // 00055236 mov [0x003F5C6C], eax
    CallAt(c, 0x000760A0, 0x00055240);  // 0005523B call 0x000760A0
    SetLow8(c.eax, uint32_t(R8(0x902F93u)));  // 00055240 mov al, byte ptr [0x00902F93]
    c.esp = c.esp + 0x18u;  // 00055245 add esp, 0x18
    if ((c.eax & 0xFF) != 0) {  // 0005524A jz 0x00055267
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0005524C or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x0u);  // 00055256 mov dword ptr [0x003F8498], 0x00
        W8(0x902F93u, uint8_t(0x0u));  // 00055260 mov byte ptr [0x00902F93], 0x00
    }
    c.edx = R32(c.ebx + 0x10u);  // 00055267 mov edx, [ebx+0x10]
    Push(c, c.edx);  // 0005526A push edx
    CallAt(c, 0x00078890, 0x00055270);  // 0005526B call 0x00078890
    c.esi = R32(c.esp + 0x80u);  // 00055270 mov esi, [esp+0x80]
    c.eax = R32(0x902F80u);  // 00055277 mov eax, [0x00902F80]
    c.esp = c.esp + 0x4u;  // 0005527C add esp, 0x04
    if (c.eax != c.esi) {  // 00055281 jz 0x0005528F
        Push(c, c.esi);  // 00055283 push esi
        CallAt(c, 0x003E8210, 0x00055289);  // 00055284 call 0x003E8210
        W32(0x902F80u, c.esi);  // 00055289 mov [0x00902F80], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xFu)));  // 0005528F mov bl, byte ptr [esp+0x0F]
    if (uint32_t(R8(0x902F7Cu)) != (c.ebx & 0xFF)) {  // 00055299 jz 0x000552AE
        c.edx = (c.ebx & 0xFF);  // 0005529B movzx edx, bl
        c.ecx = 0x4035Cu;  // 0005529E mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000552A8);  // 000552A3 call 0x003E89F0
        W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000552A8 mov byte ptr [0x00902F7C], bl
    }
    c.edi = Pop(c);  // 000552AE pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000552AF or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000552B2 pop esi
    W32(0x902FF0u, 0x9u);  // 000552B3 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 000552BD mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 000552C2 mov [0x00902FF8], eax
    c.ebx = Pop(c);  // 000552C7 pop ebx
    c.esp = c.ebp;  // 000552C8 mov esp, ebp
    c.ebp = Pop(c);  // 000552CA pop ebp
    return Ret(c);  // 000552CB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00045850) { decomp::R_DrawFogPass(ctx); }
DECOMP_FUNC(00045F40) { decomp::nglToggleShaderByName(ctx); }
DECOMP_FUNC(00048A10) { decomp::cdGlass_Draw(ctx); }
DECOMP_FUNC(00049E40) { decomp::cdSimpleAlpha_Draw(ctx); }
DECOMP_FUNC(0004F810) { decomp::cdOcean_SetWaveConstants(ctx); }
DECOMP_FUNC(00051B10) { decomp::cdWorldBlend_Draw(ctx); }
DECOMP_FUNC(00053440) { decomp::cdWorld_Draw(ctx); }
DECOMP_FUNC(00054AD0) { decomp::cdSky_Draw(ctx); }
