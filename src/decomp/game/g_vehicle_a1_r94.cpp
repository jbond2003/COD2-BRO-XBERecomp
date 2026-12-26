// game / g_vehicle, agent 1 round 94: the ragdoll's body definitions and the mounted guns
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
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
// packed SSE: a op= b lane by lane, and shufps (the low two lanes picked from a, the high two from b)
inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }
inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }
inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[(k >> 2) & 3], r.u[2] = b.u[(k >> 4) & 3], r.u[3] = b.u[(k >> 6) & 3];
}
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// PhysRagdoll_BuildBodyDefs (0022EBE0): (the ragdoll and its tables) the ragdoll's body definitions, one for each limb, set from fixed sizes and masses (RagdollBodyDef_Set) and fitted to the model's bones (RagdollBodyDef_FitToBones) once the bone indexes are looked up
void PhysRagdoll_BuildBodyDefs(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0022EBE0 push ebp
    c.ebp = c.esp;  // 0022EBE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022EBE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 0022EBE6 sub esp, 0x84
    Push(c, c.ebx);  // 0022EBEC push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0022EBED mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0022EBF0 push esi
    Push(c, c.edi);  // 0022EBF1 push edi
    c.eax = c.ebx;  // 0022EBF2 mov eax, ebx
    CallAt(c, 0x00226220, 0x0022EBF9);  // 0022EBF4 call 0x00226220
    c.eax = 0u;  // 0022EBF9 xor eax, eax
    c.ecx = 0x488u;  // 0022EBFB mov ecx, 0x488
    c.edi = 0x989250u;  // 0022EC00 mov edi, 0x989250
    x86_rep_stos(c, kernel::g_base, 4);  // 0022EC05 rep stosd
    c.xmm[1] = X86Xmm{};  // 0022EC07 xorps xmm1, xmm1
    c.eax = c.esp + 0x80u;  // 0022EC0A lea eax, [esp+0x80]
    Push(c, c.eax);  // 0022EC11 push eax
    c.esi = R32(0x8DB3DCu);  // 0022EC12 mov esi, [0x008DB3DC]
    c.ecx = c.esp + 0x74u;  // 0022EC18 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0022EC1C push ecx
    c.edx = c.esp + 0x68u;  // 0022EC1D lea edx, [esp+0x68]
    Push(c, c.edx);  // 0022EC21 push edx
    c.edx = R32(0x8DB3D8u);  // 0022EC22 mov edx, [0x008DB3D8]
    c.eax = c.esp + 0x5Cu;  // 0022EC28 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0022EC2C push eax
    Push(c, 0x0u);  // 0022EC2D push 0x00
    Push(c, 0x0u);  // 0022EC2F push 0x00
    Push(c, 0x0u);  // 0022EC31 push 0x00
    LoadSS(c, 0, R32(0x83ECA0u));  // 0022EC33 movss xmm0, dword ptr [0x0083ECA0]
    Push(c, 0xFFFFFFFFu);  // 0022EC3B push 0xFFFFFFFF
    Push(c, 0x0u);  // 0022EC3D push 0x00
    Push(c, 0x3F800000u);  // 0022EC3F push 0x3F800000
    Push(c, 0x3E99999Au);  // 0022EC44 push 0x3E99999A
    Push(c, 0x43960000u);  // 0022EC49 push 0x43960000
    Push(c, 0x2u);  // 0022EC4E push 0x02
    c.ecx = c.esp + 0x74u;  // 0022EC50 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0022EC54 push ecx
    Push(c, 0x3F000000u);  // 0022EC55 push 0x3F000000
    Push(c, 0x3E666666u);  // 0022EC5A push 0x3E666666
    Push(c, c.esi);  // 0022EC5F push esi
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 0022EC60 movss [esp+0x70], xmm1
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 0022EC66 movss [esp+0x6C], xmm1
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0022EC6C movss [esp+0x68], xmm1
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 0022EC72 movss [esp+0x64], xmm1
    c.xmm[4] = M128(c.esp + 0x64u);  // 0022EC78 movaps xmm4, [esp+0x64]
    Push(c, c.edx);  // 0022EC7D push edx
    c.eax = 0x989250u;  // 0022EC7E mov eax, 0x989250
    M128(c.esp + 0xC8u) = c.xmm[4];  // 0022EC83 movaps [esp+0xC8], xmm4
    M128(c.esp + 0xB8u) = c.xmm[4];  // 0022EC8B movaps [esp+0xB8], xmm4
    M128(c.esp + 0xA8u) = c.xmm[4];  // 0022EC93 movaps [esp+0xA8], xmm4
    M128(c.esp + 0x98u) = c.xmm[4];  // 0022EC9B movaps [esp+0x98], xmm4
    M128(c.esp + 0x88u) = c.xmm[4];  // 0022ECA3 movaps [esp+0x88], xmm4
    CallAt(c, 0x00225100, 0x0022ECB0);  // 0022ECAB call 0x00225100
    LoadSS(c, 0, R32(0x83F108u));  // 0022ECB0 movss xmm0, dword ptr [0x0083F108]
    LoadSS(c, 6, R32(0x83EB20u));  // 0022ECB8 movss xmm6, dword ptr [0x0083EB20]
    LoadSS(c, 5, R32(0x83EB34u));  // 0022ECC0 movss xmm5, dword ptr [0x0083EB34]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0022ECC8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0022ECCE movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83F104u));  // 0022ECD4 movss xmm0, dword ptr [0x0083F104]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0022ECDC movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0022ECE2 movss [esp+0x24], xmm1
    c.xmm[7] = M128(c.esp + 0x20u);  // 0022ECE8 movaps xmm7, [esp+0x20]
    M128(c.esp + 0x20u) = c.xmm[7];  // 0022ECED movaps [esp+0x20], xmm7
    c.eax = R32(c.esp + 0x20u);  // 0022ECF2 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0022ECF6 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0022ECFA mov edx, [esp+0x28]
    W32(0x9892F0u, c.eax);  // 0022ECFE mov [0x009892F0], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0022ED03 mov eax, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0022ED07 movss [esp+0x2C], xmm1
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0022ED0D movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[6].u[0]);  // 0022ED13 movss [esp+0x24], xmm6
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0022ED19 movss [esp+0x20], xmm1
    c.xmm[2] = M128(c.esp + 0x20u);  // 0022ED1F movaps xmm2, [esp+0x20]
    W32(c.esp + 0x2Cu, c.xmm[5].u[0]);  // 0022ED24 movss [esp+0x2C], xmm5
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0022ED2A movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0022ED30 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[5].u[0]);  // 0022ED36 movss [esp+0x20], xmm5
    c.xmm[3] = M128(c.esp + 0x20u);  // 0022ED3C movaps xmm3, [esp+0x20]
    W32(0x9892E0u, c.xmm[0].u[0]);  // 0022ED41 movss [0x009892E0], xmm0
    W32(0x9892F4u, c.ecx);  // 0022ED49 mov [0x009892F4], ecx
    W32(0x9892F8u, c.edx);  // 0022ED4F mov [0x009892F8], edx
    W32(0x9892FCu, c.eax);  // 0022ED55 mov [0x009892FC], eax
    M128(c.esp + 0x80u) = c.xmm[2];  // 0022ED5A movaps [esp+0x80], xmm2
    M128(c.esp + 0x70u) = c.xmm[2];  // 0022ED62 movaps [esp+0x70], xmm2
    M128(c.esp + 0x60u) = c.xmm[3];  // 0022ED67 movaps [esp+0x60], xmm3
    LoadSS(c, 0, R32(0x83F100u));  // 0022ED6C movss xmm0, dword ptr [0x0083F100]
    c.ecx = c.esp + 0x80u;  // 0022ED74 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0022ED7B push ecx
    c.edx = c.esp + 0x74u;  // 0022ED7C lea edx, [esp+0x74]
    Push(c, c.edx);  // 0022ED80 push edx
    c.eax = c.esp + 0x68u;  // 0022ED81 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0022ED85 push eax
    c.ecx = c.esp + 0x5Cu;  // 0022ED86 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0022ED8A push ecx
    Push(c, 0x3F400000u);  // 0022ED8B push 0x3F400000
    Push(c, 0xBF400000u);  // 0022ED90 push 0xBF400000
    Push(c, 0x2u);  // 0022ED95 push 0x02
    Push(c, 0x0u);  // 0022ED97 push 0x00
    Push(c, 0x1u);  // 0022ED99 push 0x01
    Push(c, 0x3E800000u);  // 0022ED9B push 0x3E800000
    Push(c, 0x3E99999Au);  // 0022EDA0 push 0x3E99999A
    Push(c, 0x42480000u);  // 0022EDA5 push 0x42480000
    Push(c, 0x1u);  // 0022EDAA push 0x01
    c.edx = c.esp + 0x74u;  // 0022EDAC lea edx, [esp+0x74]
    Push(c, c.edx);  // 0022EDB0 push edx
    Push(c, 0x3F000000u);  // 0022EDB1 push 0x3F000000
    Push(c, 0x3E19999Au);  // 0022EDB6 push 0x3E19999A
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0022EDBB movss [esp+0x6C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0022EDC1 movss [esp+0x60], xmm0
    Push(c, c.esi);  // 0022EDC7 push esi
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 0022EDC8 movss [esp+0x6C], xmm1
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0022EDCE movss [esp+0x68], xmm1
    c.xmm[0] = M128(c.esp + 0x64u);  // 0022EDD4 movaps xmm0, [esp+0x64]
    M128(c.esp + 0x84u) = c.xmm[0];  // 0022EDD9 movaps [esp+0x84], xmm0
    LoadSS(c, 0, R32(0x83ED2Cu));  // 0022EDE1 movss xmm0, dword ptr [0x0083ED2C]
    Push(c, c.esi);  // 0022EDE9 push esi
    c.eax = 0x989420u;  // 0022EDEA mov eax, 0x989420
    M128(c.esp + 0x98u) = c.xmm[3];  // 0022EDEF movaps [esp+0x98], xmm3
    CallAt(c, 0x00225100, 0x0022EDFC);  // 0022EDF7 call 0x00225100
    c.eax = R32(0x989580u);  // 0022EDFC mov eax, [0x00989580]
    LoadSS(c, 0, R32(0x83EB24u));  // 0022EE01 movss xmm0, dword ptr [0x0083EB24]
    c.eax = c.eax << 4u;  // 0022EE09 shl eax, 0x04
    c.eax = c.eax + 0x989590u;  // 0022EE0C add eax, 0x989590
    M128(c.esp + 0x20u) = c.xmm[3];  // 0022EE11 movaps [esp+0x20], xmm3
    c.ecx = R32(c.esp + 0x20u);  // 0022EE16 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0022EE1A mov edx, [esp+0x24]
    W32(0x9894F8u, c.xmm[0].u[0]);  // 0022EE1E movss [0x009894F8], xmm0
    LoadSS(c, 0, R32(0x83F0FCu));  // 0022EE26 movss xmm0, dword ptr [0x0083F0FC]
    W32(c.eax, c.ecx);  // 0022EE2E mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0022EE30 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0022EE34 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0022EE37 mov edx, [esp+0x2C]
    W32(c.eax + 0x8u, c.ecx);  // 0022EE3B mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0022EE3E mov [eax+0x0C], edx
    c.eax = R32(0x989580u);  // 0022EE41 mov eax, [0x00989580]
    W32(c.eax * 4 + 0x9895D0u, c.xmm[0].u[0]);  // 0022EE46 movss [eax*4+0x9895D0], xmm0
    c.edi = R32(0x989580u);  // 0022EE4F mov edi, [0x00989580]
    M128(c.esp + 0x20u) = c.xmm[4];  // 0022EE55 movaps [esp+0x20], xmm4
    c.edx = R32(c.esp + 0x24u);  // 0022EE5A mov edx, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0022EE5E mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x28u);  // 0022EE62 mov eax, [esp+0x28]
    W32(0x9894C4u, c.edx);  // 0022EE66 mov [0x009894C4], edx
    W32(0x9894C0u, c.ecx);  // 0022EE6C mov [0x009894C0], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0022EE72 mov ecx, [esp+0x2C]
    c.edx = c.esp + 0x80u;  // 0022EE76 lea edx, [esp+0x80]
    Push(c, c.edx);  // 0022EE7D push edx
    W32(0x9894C8u, c.eax);  // 0022EE7E mov [0x009894C8], eax
    c.eax = c.esp + 0x74u;  // 0022EE83 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0022EE87 push eax
    W32(0x9894CCu, c.ecx);  // 0022EE88 mov [0x009894CC], ecx
    c.ecx = c.esp + 0x68u;  // 0022EE8E lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0022EE92 push ecx
    c.edx = c.esp + 0x5Cu;  // 0022EE93 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0022EE97 push edx
    Push(c, 0xBE4CCCCDu);  // 0022EE98 push 0xBE4CCCCD
    Push(c, 0xBFCCCCCDu);  // 0022EE9D push 0xBFCCCCCD
    c.edi = c.edi + 1u;  // 0022EEA2 inc edi
    Push(c, 0x2u);  // 0022EEA3 push 0x02
    W32(0x989580u, c.edi);  // 0022EEA5 mov [0x00989580], edi
    W32(0x9894B0u, c.xmm[1].u[0]);  // 0022EEAB movss [0x009894B0], xmm1
    M128(c.esp + 0x9Cu) = c.xmm[2];  // 0022EEB3 movaps [esp+0x9C], xmm2
    M128(c.esp + 0x8Cu) = c.xmm[2];  // 0022EEBB movaps [esp+0x8C], xmm2
    M128(c.esp + 0x7Cu) = c.xmm[3];  // 0022EEC3 movaps [esp+0x7C], xmm3
    M128(c.esp + 0x6Cu) = c.xmm[3];  // 0022EEC8 movaps [esp+0x6C], xmm3
    M128(c.esp + 0x5Cu) = c.xmm[4];  // 0022EECD movaps [esp+0x5C], xmm4
    Push(c, 0x0u);  // 0022EED2 push 0x00
    c.esi = R32(0x8DB3E4u);  // 0022EED4 mov esi, [0x008DB3E4]
    c.ecx = R32(0x8DB3E0u);  // 0022EEDA mov ecx, [0x008DB3E0]
    LoadSS(c, 0, R32(0x83EBF8u));  // 0022EEE0 movss xmm0, dword ptr [0x0083EBF8]
    Push(c, 0x2u);  // 0022EEE8 push 0x02
    Push(c, 0x3F800000u);  // 0022EEEA push 0x3F800000
    Push(c, 0x3E99999Au);  // 0022EEEF push 0x3E99999A
    Push(c, 0x42480000u);  // 0022EEF4 push 0x42480000
    Push(c, 0x2u);  // 0022EEF9 push 0x02
    c.eax = c.esp + 0x74u;  // 0022EEFB lea eax, [esp+0x74]
    Push(c, c.eax);  // 0022EEFF push eax
    Push(c, 0x3F000000u);  // 0022EF00 push 0x3F000000
    Push(c, 0x3DCCCCCDu);  // 0022EF05 push 0x3DCCCCCD
    Push(c, c.esi);  // 0022EF0A push esi
    Push(c, c.ecx);  // 0022EF0B push ecx
    c.eax = 0x9895F0u;  // 0022EF0C mov eax, 0x9895F0
    CallAt(c, 0x00225100, 0x0022EF16);  // 0022EF11 call 0x00225100
    c.edx = R32(0x989750u);  // 0022EF16 mov edx, [0x00989750]
    LoadSS(c, 0, R32(0x83ED0Cu));  // 0022EF1C movss xmm0, dword ptr [0x0083ED0C]
    c.edx = c.edx << 4u;  // 0022EF24 shl edx, 0x04
    M128(c.esp + 0x20u) = c.xmm[3];  // 0022EF27 movaps [esp+0x20], xmm3
    c.eax = R32(c.esp + 0x20u);  // 0022EF2C mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0022EF30 mov ecx, [esp+0x24]
    c.edx = c.edx + 0x989760u;  // 0022EF34 add edx, 0x989760
    W32(c.edx, c.eax);  // 0022EF3A mov [edx], eax
    c.eax = R32(c.esp + 0x28u);  // 0022EF3C mov eax, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 0022EF40 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0022EF43 mov ecx, [esp+0x2C]
    W32(c.edx + 0x8u, c.eax);  // 0022EF47 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 0022EF4A mov [edx+0x0C], ecx
    c.edx = R32(0x989750u);  // 0022EF4D mov edx, [0x00989750]
    W32(c.edx * 4 + 0x9897A0u, c.xmm[0].u[0]);  // 0022EF53 movss [edx*4+0x9897A0], xmm0
    c.eax = R32(0x989750u);  // 0022EF5C mov eax, [0x00989750]
    c.eax = c.eax + 1u;  // 0022EF61 inc eax
    W32(0x989750u, c.eax);  // 0022EF62 mov [0x00989750], eax
    c.eax = c.eax << 4u;  // 0022EF67 shl eax, 0x04
    c.eax = c.eax + 0x989760u;  // 0022EF6A add eax, 0x989760
    W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 0022EF6F movss [esp+0x28], xmm5
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0022EF75 movss [esp+0x2C], xmm1
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0022EF7B movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0022EF81 movss [esp+0x20], xmm1
    c.xmm[0] = M128(c.esp + 0x20u);  // 0022EF87 movaps xmm0, [esp+0x20]
    M128(c.esp + 0x10u) = c.xmm[0];  // 0022EF8C movaps [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 0022EF91 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 0022EF95 mov edx, [esp+0x14]
    LoadSS(c, 0, R32(0x83F0F8u));  // 0022EF99 movss xmm0, dword ptr [0x0083F0F8]
    W32(c.eax, c.ecx);  // 0022EFA1 mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0022EFA3 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 0022EFA7 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0022EFAA mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 0022EFAE mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0022EFB1 mov [eax+0x0C], edx
    c.eax = R32(0x989750u);  // 0022EFB4 mov eax, [0x00989750]
    W32(c.eax * 4 + 0x9897A0u, c.xmm[0].u[0]);  // 0022EFB9 movss [eax*4+0x9897A0], xmm0
    c.ecx = R32(0x989750u);  // 0022EFC2 mov ecx, [0x00989750]
    M128(c.esp + 0x10u) = c.xmm[4];  // 0022EFC8 movaps [esp+0x10], xmm4
    c.edx = R32(c.esp + 0x14u);  // 0022EFCD mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0022EFD1 mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 0022EFD5 inc ecx
    W32(0x989750u, c.ecx);  // 0022EFD6 mov [0x00989750], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0022EFDC mov ecx, [esp+0x10]
    W32(0x989690u, c.ecx);  // 0022EFE0 mov [0x00989690], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0022EFE6 mov ecx, [esp+0x1C]
    W32(0x989694u, c.edx);  // 0022EFEA mov [0x00989694], edx
    c.edx = c.esp + 0x80u;  // 0022EFF0 lea edx, [esp+0x80]
    W32(0x989698u, c.eax);  // 0022EFF7 mov [0x00989698], eax
    W32(c.esp + 0x1Cu, c.xmm[6].u[0]);  // 0022EFFC movss [esp+0x1C], xmm6
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0022F002 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0022F008 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 0022F00E movss [esp+0x10], xmm6
    c.xmm[5] = M128(c.esp + 0x10u);  // 0022F014 movaps xmm5, [esp+0x10]
    Push(c, c.edx);  // 0022F019 push edx
    c.eax = c.esp + 0x74u;  // 0022F01A lea eax, [esp+0x74]
    W32(0x98969Cu, c.ecx);  // 0022F01E mov [0x0098969C], ecx
    W32(0x989680u, c.xmm[1].u[0]);  // 0022F024 movss [0x00989680], xmm1
    M128(c.esp + 0x84u) = c.xmm[5];  // 0022F02C movaps [esp+0x84], xmm5
    M128(c.esp + 0x74u) = c.xmm[5];  // 0022F034 movaps [esp+0x74], xmm5
    M128(c.esp + 0x64u) = c.xmm[2];  // 0022F039 movaps [esp+0x64], xmm2
    M128(c.esp + 0x54u) = c.xmm[2];  // 0022F03E movaps [esp+0x54], xmm2
    M128(c.esp + 0x44u) = c.xmm[7];  // 0022F043 movaps [esp+0x44], xmm7
    Push(c, c.eax);  // 0022F048 push eax
    c.ecx = c.esp + 0x68u;  // 0022F049 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0022F04D push ecx
    c.ecx = R32(0x8DB3E8u);  // 0022F04E mov ecx, [0x008DB3E8]
    c.edx = c.esp + 0x5Cu;  // 0022F054 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0022F058 push edx
    Push(c, 0xBDB2B8C3u);  // 0022F059 push 0xBDB2B8C3
    Push(c, 0xC0060A92u);  // 0022F05E push 0xC0060A92
    Push(c, 0x1u);  // 0022F063 push 0x01
    LoadSS(c, 0, R32(0x83EBF8u));  // 0022F065 movss xmm0, dword ptr [0x0083EBF8]
    Push(c, 0x2u);  // 0022F06D push 0x02
    Push(c, 0x3u);  // 0022F06F push 0x03
    Push(c, 0x3F000000u);  // 0022F071 push 0x3F000000
    Push(c, 0x3E99999Au);  // 0022F076 push 0x3E99999A
    Push(c, 0x42480000u);  // 0022F07B push 0x42480000
    Push(c, 0x2u);  // 0022F080 push 0x02
    c.eax = c.esp + 0x74u;  // 0022F082 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0022F086 push eax
    Push(c, 0x3F000000u);  // 0022F087 push 0x3F000000
    Push(c, 0x3DCCCCCDu);  // 0022F08C push 0x3DCCCCCD
    Push(c, c.ecx);  // 0022F091 push ecx
    Push(c, c.esi);  // 0022F092 push esi
    c.eax = 0x9897C0u;  // 0022F093 mov eax, 0x9897C0
    CallAt(c, 0x00225100, 0x0022F09D);  // 0022F098 call 0x00225100
    LoadSS(c, 0, R32(0x83F0F4u));  // 0022F09D movss xmm0, dword ptr [0x0083F0F4]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0022F0A5 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0022F0AB movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0022F0B1 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0022F0B7 movss [esp+0x14], xmm1
    c.xmm[0] = M128(c.esp + 0x10u);  // 0022F0BD movaps xmm0, [esp+0x10]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0022F0C2 movaps [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x34u);  // 0022F0C7 mov eax, [esp+0x34]
    c.edx = R32(c.esp + 0x30u);  // 0022F0CB mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x38u);  // 0022F0CF mov ecx, [esp+0x38]
    W32(0x989864u, c.eax);  // 0022F0D3 mov [0x00989864], eax
    W32(0x989860u, c.edx);  // 0022F0D8 mov [0x00989860], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F0DE mov edx, [esp+0x3C]
    W32(0x989868u, c.ecx);  // 0022F0E2 mov [0x00989868], ecx
    c.eax = c.esp + 0x80u;  // 0022F0E8 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0022F0EF push eax
    c.esi = R32(0x8DB3F0u);  // 0022F0F0 mov esi, [0x008DB3F0]
    LoadSS(c, 0, R32(0x83EE98u));  // 0022F0F6 movss xmm0, dword ptr [0x0083EE98]
    W32(0x98986Cu, c.edx);  // 0022F0FE mov [0x0098986C], edx
    c.ecx = c.esp + 0x74u;  // 0022F104 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0022F108 push ecx
    c.edx = c.esp + 0x68u;  // 0022F109 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0022F10D push edx
    c.edx = R32(0x8DB3ECu);  // 0022F10E mov edx, [0x008DB3EC]
    c.eax = c.esp + 0x5Cu;  // 0022F114 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0022F118 push eax
    Push(c, 0x3FCCCCCDu);  // 0022F119 push 0x3FCCCCCD
    Push(c, 0x3E4CCCCDu);  // 0022F11E push 0x3E4CCCCD
    Push(c, 0x2u);  // 0022F123 push 0x02
    Push(c, 0x0u);  // 0022F125 push 0x00
    Push(c, 0x4u);  // 0022F127 push 0x04
    Push(c, 0x3F800000u);  // 0022F129 push 0x3F800000
    Push(c, 0x3E99999Au);  // 0022F12E push 0x3E99999A
    Push(c, 0x42480000u);  // 0022F133 push 0x42480000
    Push(c, 0x2u);  // 0022F138 push 0x02
    c.ecx = c.esp + 0x74u;  // 0022F13A lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0022F13E push ecx
    Push(c, 0x3F000000u);  // 0022F13F push 0x3F000000
    Push(c, 0x3DCCCCCDu);  // 0022F144 push 0x3DCCCCCD
    Push(c, c.esi);  // 0022F149 push esi
    W32(0x989850u, c.xmm[0].u[0]);  // 0022F14A movss [0x00989850], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 0022F152 movss xmm0, dword ptr [0x0083EBF8]
    Push(c, c.edx);  // 0022F15A push edx
    c.eax = 0x989990u;  // 0022F15B mov eax, 0x989990
    M128(c.esp + 0xC8u) = c.xmm[2];  // 0022F160 movaps [esp+0xC8], xmm2
    M128(c.esp + 0xB8u) = c.xmm[2];  // 0022F168 movaps [esp+0xB8], xmm2
    M128(c.esp + 0xA8u) = c.xmm[3];  // 0022F170 movaps [esp+0xA8], xmm3
    M128(c.esp + 0x98u) = c.xmm[3];  // 0022F178 movaps [esp+0x98], xmm3
    M128(c.esp + 0x88u) = c.xmm[4];  // 0022F180 movaps [esp+0x88], xmm4
    CallAt(c, 0x00225100, 0x0022F18D);  // 0022F188 call 0x00225100
    c.eax = R32(0x989AF0u);  // 0022F18D mov eax, [0x00989AF0]
    c.eax = c.eax << 4u;  // 0022F192 shl eax, 0x04
    M128(c.esp + 0x30u) = c.xmm[3];  // 0022F195 movaps [esp+0x30], xmm3
    c.ecx = R32(c.esp + 0x30u);  // 0022F19A mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0022F19E mov edx, [esp+0x34]
    c.eax = c.eax + 0x989B00u;  // 0022F1A2 add eax, 0x989B00
    W32(c.eax, c.ecx);  // 0022F1A7 mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0022F1A9 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 0022F1AD mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F1B0 mov edx, [esp+0x3C]
    W32(c.eax + 0x8u, c.ecx);  // 0022F1B4 mov [eax+0x08], ecx
    LoadSS(c, 0, R32(0x83ED0Cu));  // 0022F1B7 movss xmm0, dword ptr [0x0083ED0C]
    W32(c.eax + 0xCu, c.edx);  // 0022F1BF mov [eax+0x0C], edx
    c.eax = R32(0x989AF0u);  // 0022F1C2 mov eax, [0x00989AF0]
    W32(c.eax * 4 + 0x989B40u, c.xmm[0].u[0]);  // 0022F1C7 movss [eax*4+0x989B40], xmm0
    c.eax = R32(0x989AF0u);  // 0022F1D0 mov eax, [0x00989AF0]
    c.xmm[0] = M128(c.esp + 0x20u);  // 0022F1D5 movaps xmm0, [esp+0x20]
    c.eax = c.eax + 1u;  // 0022F1DA inc eax
    W32(0x989AF0u, c.eax);  // 0022F1DB mov [0x00989AF0], eax
    c.eax = c.eax << 4u;  // 0022F1E0 shl eax, 0x04
    c.eax = c.eax + 0x989B00u;  // 0022F1E3 add eax, 0x989B00
    M128(c.esp + 0x30u) = c.xmm[0];  // 0022F1E8 movaps [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 0022F1ED mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0022F1F1 mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x83F0F8u));  // 0022F1F5 movss xmm0, dword ptr [0x0083F0F8]
    W32(c.eax, c.ecx);  // 0022F1FD mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0022F1FF mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 0022F203 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F206 mov edx, [esp+0x3C]
    W32(c.eax + 0x8u, c.ecx);  // 0022F20A mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0022F20D mov [eax+0x0C], edx
    c.eax = R32(0x989AF0u);  // 0022F210 mov eax, [0x00989AF0]
    W32(c.eax * 4 + 0x989B40u, c.xmm[0].u[0]);  // 0022F215 movss [eax*4+0x989B40], xmm0
    W32(0x989AF0u, R32(0x989AF0u) + 1u);  // 0022F21E inc [0x00989AF0]
    M128(c.esp + 0x30u) = c.xmm[4];  // 0022F224 movaps [esp+0x30], xmm4
    c.edx = R32(c.esp + 0x34u);  // 0022F229 mov edx, [esp+0x34]
    c.ecx = R32(c.esp + 0x30u);  // 0022F22D mov ecx, [esp+0x30]
    c.eax = R32(c.esp + 0x38u);  // 0022F231 mov eax, [esp+0x38]
    W32(0x989A30u, c.ecx);  // 0022F235 mov [0x00989A30], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0022F23B mov ecx, [esp+0x3C]
    W32(0x989A34u, c.edx);  // 0022F23F mov [0x00989A34], edx
    W32(0x989A38u, c.eax);  // 0022F245 mov [0x00989A38], eax
    c.edx = c.esp + 0x80u;  // 0022F24A lea edx, [esp+0x80]
    Push(c, c.edx);  // 0022F251 push edx
    W32(0x989A3Cu, c.ecx);  // 0022F252 mov [0x00989A3C], ecx
    c.eax = c.esp + 0x74u;  // 0022F258 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0022F25C push eax
    c.ecx = c.esp + 0x68u;  // 0022F25D lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0022F261 push ecx
    c.ecx = R32(0x8DB3F4u);  // 0022F262 mov ecx, [0x008DB3F4]
    c.edx = c.esp + 0x5Cu;  // 0022F268 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0022F26C push edx
    Push(c, 0xBDB2B8C3u);  // 0022F26D push 0xBDB2B8C3
    Push(c, 0xC0060A92u);  // 0022F272 push 0xC0060A92
    Push(c, 0x1u);  // 0022F277 push 0x01
    LoadSS(c, 0, R32(0x83EBF8u));  // 0022F279 movss xmm0, dword ptr [0x0083EBF8]
    Push(c, 0x4u);  // 0022F281 push 0x04
    Push(c, 0x5u);  // 0022F283 push 0x05
    Push(c, 0x3F000000u);  // 0022F285 push 0x3F000000
    Push(c, 0x3E99999Au);  // 0022F28A push 0x3E99999A
    Push(c, 0x42480000u);  // 0022F28F push 0x42480000
    Push(c, 0x2u);  // 0022F294 push 0x02
    c.eax = c.esp + 0x74u;  // 0022F296 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0022F29A push eax
    Push(c, 0x3F000000u);  // 0022F29B push 0x3F000000
    Push(c, 0x3DCCCCCDu);  // 0022F2A0 push 0x3DCCCCCD
    Push(c, c.ecx);  // 0022F2A5 push ecx
    Push(c, c.esi);  // 0022F2A6 push esi
    c.eax = 0x989B60u;  // 0022F2A7 mov eax, 0x989B60
    W32(0x989A20u, c.xmm[1].u[0]);  // 0022F2AC movss [0x00989A20], xmm1
    M128(c.esp + 0xC8u) = c.xmm[5];  // 0022F2B4 movaps [esp+0xC8], xmm5
    M128(c.esp + 0xB8u) = c.xmm[5];  // 0022F2BC movaps [esp+0xB8], xmm5
    M128(c.esp + 0xA8u) = c.xmm[2];  // 0022F2C4 movaps [esp+0xA8], xmm2
    M128(c.esp + 0x98u) = c.xmm[2];  // 0022F2CC movaps [esp+0x98], xmm2
    M128(c.esp + 0x88u) = c.xmm[7];  // 0022F2D4 movaps [esp+0x88], xmm7
    CallAt(c, 0x00225100, 0x0022F2E1);  // 0022F2DC call 0x00225100
    c.xmm[0] = M128(c.esp + 0x10u);  // 0022F2E1 movaps xmm0, [esp+0x10]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0022F2E6 movaps [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0022F2EB mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 0022F2EF mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0022F2F3 mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x83EE98u));  // 0022F2F7 movss xmm0, dword ptr [0x0083EE98]
    W32(0x989C00u, c.edx);  // 0022F2FF mov [0x00989C00], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F305 mov edx, [esp+0x3C]
    W32(0x989BF0u, c.xmm[0].u[0]);  // 0022F309 movss [0x00989BF0], xmm0
    W32(0x989C04u, c.eax);  // 0022F311 mov [0x00989C04], eax
    W32(0x989C08u, c.ecx);  // 0022F316 mov [0x00989C08], ecx
    W32(0x989C0Cu, c.edx);  // 0022F31C mov [0x00989C0C], edx
    c.eax = c.esp + 0x80u;  // 0022F322 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0022F329 push eax
    c.esi = R32(0x8DB3FCu);  // 0022F32A mov esi, [0x008DB3FC]
    c.ecx = c.esp + 0x74u;  // 0022F330 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0022F334 push ecx
    c.edx = c.esp + 0x68u;  // 0022F335 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0022F339 push edx
    c.edx = R32(0x8DB3F8u);  // 0022F33A mov edx, [0x008DB3F8]
    c.eax = c.esp + 0x5Cu;  // 0022F340 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0022F344 push eax
    Push(c, 0x3F19999Au);  // 0022F345 push 0x3F19999A
    Push(c, 0xBF19999Au);  // 0022F34A push 0xBF19999A
    Push(c, 0x2u);  // 0022F34F push 0x02
    LoadSS(c, 0, R32(0x83ED2Cu));  // 0022F351 movss xmm0, dword ptr [0x0083ED2C]
    Push(c, 0x0u);  // 0022F359 push 0x00
    Push(c, 0x6u);  // 0022F35B push 0x06
    Push(c, 0x3F800000u);  // 0022F35D push 0x3F800000
    Push(c, 0x3E99999Au);  // 0022F362 push 0x3E99999A
    Push(c, 0x42480000u);  // 0022F367 push 0x42480000
    Push(c, 0x2u);  // 0022F36C push 0x02
    c.ecx = c.esp + 0x74u;  // 0022F36E lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0022F372 push ecx
    Push(c, 0x3F000000u);  // 0022F373 push 0x3F000000
    Push(c, 0x3E19999Au);  // 0022F378 push 0x3E19999A
    Push(c, c.esi);  // 0022F37D push esi
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 0022F37E movss [esp+0x80], xmm1
    W32(c.esp + 0x7Cu, c.xmm[6].u[0]);  // 0022F387 movss [esp+0x7C], xmm6
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0022F38D movss [esp+0x78], xmm1
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0022F393 movss [esp+0x74], xmm1
    c.xmm[6] = M128(c.esp + 0x74u);  // 0022F399 movaps xmm6, [esp+0x74]
    Push(c, c.edx);  // 0022F39E push edx
    c.eax = 0x989D30u;  // 0022F39F mov eax, 0x989D30
    M128(c.esp + 0xC8u) = c.xmm[6];  // 0022F3A4 movaps [esp+0xC8], xmm6
    M128(c.esp + 0xB8u) = c.xmm[6];  // 0022F3AC movaps [esp+0xB8], xmm6
    M128(c.esp + 0xA8u) = c.xmm[3];  // 0022F3B4 movaps [esp+0xA8], xmm3
    M128(c.esp + 0x98u) = c.xmm[5];  // 0022F3BC movaps [esp+0x98], xmm5
    M128(c.esp + 0x88u) = c.xmm[4];  // 0022F3C4 movaps [esp+0x88], xmm4
    CallAt(c, 0x00225100, 0x0022F3D1);  // 0022F3CC call 0x00225100
    c.eax = R32(0x989E90u);  // 0022F3D1 mov eax, [0x00989E90]
    LoadSS(c, 0, R32(0x83F0FCu));  // 0022F3D6 movss xmm0, dword ptr [0x0083F0FC]
    c.eax = c.eax << 4u;  // 0022F3DE shl eax, 0x04
    c.eax = c.eax + 0x989EA0u;  // 0022F3E1 add eax, 0x989EA0
    M128(c.esp + 0x30u) = c.xmm[5];  // 0022F3E6 movaps [esp+0x30], xmm5
    c.ecx = R32(c.esp + 0x30u);  // 0022F3EB mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0022F3EF mov edx, [esp+0x34]
    W32(c.eax, c.ecx);  // 0022F3F3 mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0022F3F5 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 0022F3F9 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F3FC mov edx, [esp+0x3C]
    W32(c.eax + 0x8u, c.ecx);  // 0022F400 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0022F403 mov [eax+0x0C], edx
    c.eax = R32(0x989E90u);  // 0022F406 mov eax, [0x00989E90]
    W32(c.eax * 4 + 0x989EE0u, c.xmm[0].u[0]);  // 0022F40B movss [eax*4+0x989EE0], xmm0
    c.eax = R32(0x989E90u);  // 0022F414 mov eax, [0x00989E90]
    LoadSS(c, 0, R32(0x83ED0Cu));  // 0022F419 movss xmm0, dword ptr [0x0083ED0C]
    c.eax = c.eax + 1u;  // 0022F421 inc eax
    W32(0x989E90u, c.eax);  // 0022F422 mov [0x00989E90], eax
    c.eax = c.eax << 4u;  // 0022F427 shl eax, 0x04
    M128(c.esp + 0x30u) = c.xmm[2];  // 0022F42A movaps [esp+0x30], xmm2
    c.ecx = R32(c.esp + 0x30u);  // 0022F42F mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0022F433 mov edx, [esp+0x34]
    c.eax = c.eax + 0x989EA0u;  // 0022F437 add eax, 0x989EA0
    W32(c.eax, c.ecx);  // 0022F43C mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0022F43E mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 0022F442 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F445 mov edx, [esp+0x3C]
    W32(c.eax + 0x8u, c.ecx);  // 0022F449 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0022F44C mov [eax+0x0C], edx
    c.eax = R32(0x989E90u);  // 0022F44F mov eax, [0x00989E90]
    W32(c.eax * 4 + 0x989EE0u, c.xmm[0].u[0]);  // 0022F454 movss [eax*4+0x989EE0], xmm0
    c.ecx = R32(0x989E90u);  // 0022F45D mov ecx, [0x00989E90]
    LoadSS(c, 0, R32(0x83F0F0u));  // 0022F463 movss xmm0, dword ptr [0x0083F0F0]
    c.ecx = c.ecx + 1u;  // 0022F46B inc ecx
    M128(c.esp + 0x30u) = c.xmm[4];  // 0022F46C movaps [esp+0x30], xmm4
    c.edx = R32(c.esp + 0x34u);  // 0022F471 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 0022F475 mov eax, [esp+0x38]
    W32(0x989E90u, c.ecx);  // 0022F479 mov [0x00989E90], ecx
    c.ecx = R32(c.esp + 0x30u);  // 0022F47F mov ecx, [esp+0x30]
    W32(0x989DC0u, c.xmm[0].u[0]);  // 0022F483 movss [0x00989DC0], xmm0
    W32(0x989DD0u, c.ecx);  // 0022F48B mov [0x00989DD0], ecx
    W32(0x989DD4u, c.edx);  // 0022F491 mov [0x00989DD4], edx
    c.ecx = R32(c.esp + 0x3Cu);  // 0022F497 mov ecx, [esp+0x3C]
    W32(0x989DD8u, c.eax);  // 0022F49B mov [0x00989DD8], eax
    c.edx = c.esp + 0x80u;  // 0022F4A0 lea edx, [esp+0x80]
    Push(c, c.edx);  // 0022F4A7 push edx
    W32(0x989DDCu, c.ecx);  // 0022F4A8 mov [0x00989DDC], ecx
    c.eax = c.esp + 0x74u;  // 0022F4AE lea eax, [esp+0x74]
    Push(c, c.eax);  // 0022F4B2 push eax
    c.ecx = c.esp + 0x68u;  // 0022F4B3 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0022F4B7 push ecx
    c.ecx = R32(0x8DB400u);  // 0022F4B8 mov ecx, [0x008DB400]
    c.edx = c.esp + 0x5Cu;  // 0022F4BE lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0022F4C2 push edx
    Push(c, 0xBDB2B8C3u);  // 0022F4C3 push 0xBDB2B8C3
    Push(c, 0xC0060A92u);  // 0022F4C8 push 0xC0060A92
    Push(c, 0x1u);  // 0022F4CD push 0x01
    LoadSS(c, 0, R32(0x83ED2Cu));  // 0022F4CF movss xmm0, dword ptr [0x0083ED2C]
    Push(c, 0x6u);  // 0022F4D7 push 0x06
    Push(c, 0x7u);  // 0022F4D9 push 0x07
    Push(c, 0x3E800000u);  // 0022F4DB push 0x3E800000
    Push(c, 0x3E99999Au);  // 0022F4E0 push 0x3E99999A
    Push(c, 0x42480000u);  // 0022F4E5 push 0x42480000
    Push(c, 0x2u);  // 0022F4EA push 0x02
    c.eax = c.esp + 0x74u;  // 0022F4EC lea eax, [esp+0x74]
    Push(c, c.eax);  // 0022F4F0 push eax
    Push(c, 0x3F000000u);  // 0022F4F1 push 0x3F000000
    Push(c, 0x3E19999Au);  // 0022F4F6 push 0x3E19999A
    Push(c, c.ecx);  // 0022F4FB push ecx
    Push(c, c.esi);  // 0022F4FC push esi
    c.eax = 0x989F00u;  // 0022F4FD mov eax, 0x989F00
    M128(c.esp + 0xC8u) = c.xmm[5];  // 0022F502 movaps [esp+0xC8], xmm5
    M128(c.esp + 0xB8u) = c.xmm[5];  // 0022F50A movaps [esp+0xB8], xmm5
    M128(c.esp + 0xA8u) = c.xmm[2];  // 0022F512 movaps [esp+0xA8], xmm2
    M128(c.esp + 0x98u) = c.xmm[2];  // 0022F51A movaps [esp+0x98], xmm2
    M128(c.esp + 0x88u) = c.xmm[7];  // 0022F522 movaps [esp+0x88], xmm7
    CallAt(c, 0x00225100, 0x0022F52F);  // 0022F52A call 0x00225100
    c.xmm[0] = M128(c.esp + 0x10u);  // 0022F52F movaps xmm0, [esp+0x10]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0022F534 movaps [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x34u);  // 0022F539 mov eax, [esp+0x34]
    c.edx = R32(c.esp + 0x30u);  // 0022F53D mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x38u);  // 0022F541 mov ecx, [esp+0x38]
    W32(0x989FA4u, c.eax);  // 0022F545 mov [0x00989FA4], eax
    W32(0x989FA0u, c.edx);  // 0022F54A mov [0x00989FA0], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F550 mov edx, [esp+0x3C]
    W32(0x989FA8u, c.ecx);  // 0022F554 mov [0x00989FA8], ecx
    c.eax = c.esp + 0x80u;  // 0022F55A lea eax, [esp+0x80]
    Push(c, c.eax);  // 0022F561 push eax
    c.esi = R32(0x8DB408u);  // 0022F562 mov esi, [0x008DB408]
    LoadSS(c, 0, R32(0x83EBF8u));  // 0022F568 movss xmm0, dword ptr [0x0083EBF8]
    W32(0x989FACu, c.edx);  // 0022F570 mov [0x00989FAC], edx
    c.ecx = c.esp + 0x74u;  // 0022F576 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0022F57A push ecx
    c.edx = c.esp + 0x68u;  // 0022F57B lea edx, [esp+0x68]
    Push(c, c.edx);  // 0022F57F push edx
    c.edx = R32(0x8DB404u);  // 0022F580 mov edx, [0x008DB404]
    c.eax = c.esp + 0x5Cu;  // 0022F586 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0022F58A push eax
    Push(c, 0x3F19999Au);  // 0022F58B push 0x3F19999A
    Push(c, 0xBF19999Au);  // 0022F590 push 0xBF19999A
    Push(c, 0x2u);  // 0022F595 push 0x02
    Push(c, 0x0u);  // 0022F597 push 0x00
    Push(c, 0x8u);  // 0022F599 push 0x08
    Push(c, 0x3F800000u);  // 0022F59B push 0x3F800000
    Push(c, 0x3E99999Au);  // 0022F5A0 push 0x3E99999A
    Push(c, 0x42480000u);  // 0022F5A5 push 0x42480000
    Push(c, 0x2u);  // 0022F5AA push 0x02
    c.ecx = c.esp + 0x74u;  // 0022F5AC lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0022F5B0 push ecx
    Push(c, 0x3F000000u);  // 0022F5B1 push 0x3F000000
    Push(c, 0x3E19999Au);  // 0022F5B6 push 0x3E19999A
    Push(c, c.esi);  // 0022F5BB push esi
    W32(0x989F90u, c.xmm[0].u[0]);  // 0022F5BC movss [0x00989F90], xmm0
    LoadSS(c, 0, R32(0x83ED2Cu));  // 0022F5C4 movss xmm0, dword ptr [0x0083ED2C]
    Push(c, c.edx);  // 0022F5CC push edx
    c.eax = 0x98A0D0u;  // 0022F5CD mov eax, 0x98A0D0
    M128(c.esp + 0xC8u) = c.xmm[6];  // 0022F5D2 movaps [esp+0xC8], xmm6
    M128(c.esp + 0xB8u) = c.xmm[6];  // 0022F5DA movaps [esp+0xB8], xmm6
    M128(c.esp + 0xA8u) = c.xmm[3];  // 0022F5E2 movaps [esp+0xA8], xmm3
    M128(c.esp + 0x98u) = c.xmm[5];  // 0022F5EA movaps [esp+0x98], xmm5
    M128(c.esp + 0x88u) = c.xmm[4];  // 0022F5F2 movaps [esp+0x88], xmm4
    CallAt(c, 0x00225100, 0x0022F5FF);  // 0022F5FA call 0x00225100
    M128(c.esp + 0x30u) = c.xmm[5];  // 0022F5FF movaps [esp+0x30], xmm5
    c.eax = R32(0x98A230u);  // 0022F604 mov eax, [0x0098A230]
    c.ecx = R32(c.esp + 0x30u);  // 0022F609 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0022F60D mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x83F0FCu));  // 0022F611 movss xmm0, dword ptr [0x0083F0FC]
    c.eax = c.eax << 4u;  // 0022F619 shl eax, 0x04
    c.eax = c.eax + 0x98A240u;  // 0022F61C add eax, 0x98A240
    W32(c.eax, c.ecx);  // 0022F621 mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0022F623 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 0022F627 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F62A mov edx, [esp+0x3C]
    W32(c.eax + 0x8u, c.ecx);  // 0022F62E mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0022F631 mov [eax+0x0C], edx
    c.eax = R32(0x98A230u);  // 0022F634 mov eax, [0x0098A230]
    W32(c.eax * 4 + 0x98A280u, c.xmm[0].u[0]);  // 0022F639 movss [eax*4+0x98A280], xmm0
    c.eax = R32(0x98A230u);  // 0022F642 mov eax, [0x0098A230]
    LoadSS(c, 0, R32(0x83EB34u));  // 0022F647 movss xmm0, dword ptr [0x0083EB34]
    c.eax = c.eax + 1u;  // 0022F64F inc eax
    W32(0x98A230u, c.eax);  // 0022F650 mov [0x0098A230], eax
    c.eax = c.eax << 4u;  // 0022F655 shl eax, 0x04
    c.eax = c.eax + 0x98A240u;  // 0022F658 add eax, 0x98A240
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0022F65D movss [esp+0x34], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0022F663 movss [esp+0x3C], xmm1
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0022F669 movss [esp+0x38], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0022F66F movss [esp+0x30], xmm1
    c.xmm[0] = M128(c.esp + 0x30u);  // 0022F675 movaps xmm0, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0022F67A movaps [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 0022F67F mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0022F683 mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x83ED0Cu));  // 0022F687 movss xmm0, dword ptr [0x0083ED0C]
    W32(c.eax, c.ecx);  // 0022F68F mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0022F691 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 0022F695 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F698 mov edx, [esp+0x3C]
    W32(c.eax + 0x8u, c.ecx);  // 0022F69C mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0022F69F mov [eax+0x0C], edx
    c.eax = R32(0x98A230u);  // 0022F6A2 mov eax, [0x0098A230]
    W32(c.eax * 4 + 0x98A280u, c.xmm[0].u[0]);  // 0022F6A7 movss [eax*4+0x98A280], xmm0
    c.eax = R32(0x98A230u);  // 0022F6B0 mov eax, [0x0098A230]
    c.eax = c.eax + 1u;  // 0022F6B5 inc eax
    M128(c.esp + 0x30u) = c.xmm[4];  // 0022F6B6 movaps [esp+0x30], xmm4
    c.edx = R32(c.esp + 0x34u);  // 0022F6BB mov edx, [esp+0x34]
    c.ecx = R32(c.esp + 0x30u);  // 0022F6BF mov ecx, [esp+0x30]
    W32(0x98A230u, c.eax);  // 0022F6C3 mov [0x0098A230], eax
    c.eax = R32(c.esp + 0x38u);  // 0022F6C8 mov eax, [esp+0x38]
    W32(0x98A170u, c.ecx);  // 0022F6CC mov [0x0098A170], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0022F6D2 mov ecx, [esp+0x3C]
    W32(0x98A174u, c.edx);  // 0022F6D6 mov [0x0098A174], edx
    c.edx = c.esp + 0x80u;  // 0022F6DC lea edx, [esp+0x80]
    Push(c, c.edx);  // 0022F6E3 push edx
    W32(0x98A178u, c.eax);  // 0022F6E4 mov [0x0098A178], eax
    LoadSS(c, 0, R32(0x83F0F0u));  // 0022F6E9 movss xmm0, dword ptr [0x0083F0F0]
    c.eax = c.esp + 0x74u;  // 0022F6F1 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0022F6F5 push eax
    W32(0x98A17Cu, c.ecx);  // 0022F6F6 mov [0x0098A17C], ecx
    c.ecx = c.esp + 0x68u;  // 0022F6FC lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0022F700 push ecx
    c.ecx = R32(0x8DB40Cu);  // 0022F701 mov ecx, [0x008DB40C]
    c.edx = c.esp + 0x5Cu;  // 0022F707 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0022F70B push edx
    Push(c, 0xBDB2B8C3u);  // 0022F70C push 0xBDB2B8C3
    Push(c, 0xC0060A92u);  // 0022F711 push 0xC0060A92
    Push(c, 0x1u);  // 0022F716 push 0x01
    Push(c, 0x8u);  // 0022F718 push 0x08
    Push(c, 0x9u);  // 0022F71A push 0x09
    Push(c, 0x3E800000u);  // 0022F71C push 0x3E800000
    Push(c, 0x3E99999Au);  // 0022F721 push 0x3E99999A
    Push(c, 0x42480000u);  // 0022F726 push 0x42480000
    Push(c, 0x2u);  // 0022F72B push 0x02
    c.eax = c.esp + 0x74u;  // 0022F72D lea eax, [esp+0x74]
    Push(c, c.eax);  // 0022F731 push eax
    Push(c, 0x3F000000u);  // 0022F732 push 0x3F000000
    Push(c, 0x3E19999Au);  // 0022F737 push 0x3E19999A
    Push(c, c.ecx);  // 0022F73C push ecx
    W32(0x98A160u, c.xmm[0].u[0]);  // 0022F73D movss [0x0098A160], xmm0
    LoadSS(c, 0, R32(0x83ED2Cu));  // 0022F745 movss xmm0, dword ptr [0x0083ED2C]
    M128(c.esp + 0xC4u) = c.xmm[5];  // 0022F74D movaps [esp+0xC4], xmm5
    M128(c.esp + 0xB4u) = c.xmm[5];  // 0022F755 movaps [esp+0xB4], xmm5
    M128(c.esp + 0xA4u) = c.xmm[2];  // 0022F75D movaps [esp+0xA4], xmm2
    M128(c.esp + 0x94u) = c.xmm[2];  // 0022F765 movaps [esp+0x94], xmm2
    M128(c.esp + 0x84u) = c.xmm[7];  // 0022F76D movaps [esp+0x84], xmm7
    Push(c, c.esi);  // 0022F775 push esi
    c.eax = 0x98A2A0u;  // 0022F776 mov eax, 0x98A2A0
    CallAt(c, 0x00225100, 0x0022F780);  // 0022F77B call 0x00225100
    c.xmm[0] = M128(c.esp + 0x10u);  // 0022F780 movaps xmm0, [esp+0x10]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0022F785 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 0022F78A movss xmm0, dword ptr [0x0083EBF8]
    c.edx = R32(c.esp + 0x30u);  // 0022F792 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 0022F796 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0022F79A mov ecx, [esp+0x38]
    W32(0x98A330u, c.xmm[0].u[0]);  // 0022F79E movss [0x0098A330], xmm0
    LoadSS(c, 0, R32(0x830660u));  // 0022F7A6 movss xmm0, dword ptr [0x00830660]
    W32(0x98A340u, c.edx);  // 0022F7AE mov [0x0098A340], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0022F7B4 mov edx, [esp+0x3C]
    c.xmm[4].u[0] = c.xmm[0].u[0];  // 0022F7B8 movss xmm4, xmm0
    W32(0x98A344u, c.eax);  // 0022F7BC mov [0x0098A344], eax
    ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 0022F7C1 shufps xmm4, xmm4, 0x00
    W32(0x98A348u, c.ecx);  // 0022F7C5 mov [0x0098A348], ecx
    W32(0x98A34Cu, c.edx);  // 0022F7CB mov [0x0098A34C], edx
    M128(c.esp + 0x80u) = c.xmm[4];  // 0022F7D1 movaps [esp+0x80], xmm4
    c.eax = 0x989320u;  // 0022F7D9 mov eax, 0x989320
    goto loc_0022F7F0;  // 0022F7DE jmp 0x0022F7F0
loc_0022F7E0:
    LoadSS(c, 0, R32(0x830660u));  // 0022F7E0 movss xmm0, dword ptr [0x00830660]
    goto loc_0022F7F0;  // 0022F7E8 jmp 0x0022F7F0
loc_0022F7F0:
    LoadSS(c, 4, R32(c.eax - 0x1Cu));  // 0022F7F0 movss xmm4, dword ptr [eax-0x1C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EB4Cu));  // 0022F7F5 mulss xmm4, [0x0083EB4C]
    W32(c.eax - 0x1Cu, c.xmm[4].u[0]);  // 0022F7FD movss [eax-0x1C], xmm4
    LoadSS(c, 4, R32(c.eax));  // 0022F802 movss xmm4, dword ptr [eax]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0022F806 mulss xmm4, xmm0
    W32(c.eax, c.xmm[4].u[0]);  // 0022F80A movss [eax], xmm4
    LoadSS(c, 4, R32(c.eax - 0xA0u));  // 0022F80E movss xmm4, dword ptr [eax-0xA0]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0022F816 mulss xmm4, xmm0
    W32(c.eax - 0xA0u, c.xmm[4].u[0]);  // 0022F81A movss [eax-0xA0], xmm4
    LoadSS(c, 4, R32(c.eax - 0x9Cu));  // 0022F822 movss xmm4, dword ptr [eax-0x9C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0022F82A mulss xmm4, xmm0
    c.ecx = c.eax - 0xC0u;  // 0022F82E lea ecx, [eax-0xC0]
    W32(c.eax - 0x9Cu, c.xmm[4].u[0]);  // 0022F834 movss [eax-0x9C], xmm4
    c.edx = c.ecx;  // 0022F83C mov edx, ecx
    c.esi = R32(c.edx);  // 0022F83E mov esi, [edx]
    W32(c.esp + 0x30u, c.esi);  // 0022F840 mov [esp+0x30], esi
    c.esi = R32(c.edx + 0x4u);  // 0022F844 mov esi, [edx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 0022F847 mov [esp+0x34], esi
    c.esi = R32(c.edx + 0x8u);  // 0022F84B mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022F84E mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 0022F851 mov [esp+0x3C], edx
    W32(c.esp + 0x38u, c.esi);  // 0022F855 mov [esp+0x38], esi
    c.xmm[0] = M128(c.esp + 0x30u);  // 0022F859 movaps xmm0, [esp+0x30]
    c.xmm[4] = c.xmm[0];  // 0022F85E movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 0022F861 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[2];  // 0022F865 movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[4]);  // 0022F868 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F86B movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0022F86E shufps xmm4, xmm0, 0x55
    c.xmm[7] = c.xmm[6];  // 0022F872 movaps xmm7, xmm6
    MulPs(c.xmm[7], c.xmm[4]);  // 0022F875 mulps xmm7, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F878 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 0022F87B shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 0022F87F movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 0022F882 mulps xmm0, xmm4
    c.xmm[4] = M128(c.esp + 0x80u);  // 0022F885 movaps xmm4, [esp+0x80]
    AddPs(c.xmm[0], c.xmm[7]);  // 0022F88D addps xmm0, xmm7
    AddPs(c.xmm[0], c.xmm[5]);  // 0022F890 addps xmm0, xmm5
    MulPs(c.xmm[4], c.xmm[0]);  // 0022F893 mulps xmm4, xmm0
    M128(c.ecx) = c.xmm[4];  // 0022F896 movups [ecx], xmm4
    c.ecx = c.eax - 0x30u;  // 0022F899 lea ecx, [eax-0x30]
    c.edx = c.ecx;  // 0022F89C mov edx, ecx
    c.esi = R32(c.edx);  // 0022F89E mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 0022F8A0 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 0022F8A4 mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 0022F8A7 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 0022F8AB mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022F8AE mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 0022F8B1 mov [esp+0x2C], edx
    W32(c.esp + 0x28u, c.esi);  // 0022F8B5 mov [esp+0x28], esi
    c.xmm[0] = M128(c.esp + 0x20u);  // 0022F8B9 movaps xmm0, [esp+0x20]
    c.xmm[4] = c.xmm[0];  // 0022F8BE movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 0022F8C1 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[2];  // 0022F8C5 movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[4]);  // 0022F8C8 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F8CB movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0022F8CE shufps xmm4, xmm0, 0x55
    c.xmm[7] = c.xmm[6];  // 0022F8D2 movaps xmm7, xmm6
    MulPs(c.xmm[7], c.xmm[4]);  // 0022F8D5 mulps xmm7, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F8D8 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 0022F8DB shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 0022F8DF movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 0022F8E2 mulps xmm0, xmm4
    c.xmm[4] = M128(c.esp + 0x80u);  // 0022F8E5 movaps xmm4, [esp+0x80]
    AddPs(c.xmm[0], c.xmm[7]);  // 0022F8ED addps xmm0, xmm7
    AddPs(c.xmm[0], c.xmm[5]);  // 0022F8F0 addps xmm0, xmm5
    MulPs(c.xmm[4], c.xmm[0]);  // 0022F8F3 mulps xmm4, xmm0
    LoadSS(c, 0, R32(c.eax - 0x40u));  // 0022F8F6 movss xmm0, dword ptr [eax-0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x830660u));  // 0022F8FB mulss xmm0, [0x00830660]
    M128(c.ecx) = c.xmm[4];  // 0022F903 movups [ecx], xmm4
    c.ecx = c.eax + 0x50u;  // 0022F906 lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0022F909 mov edx, ecx
    c.esi = R32(c.edx);  // 0022F90B mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 0022F90D mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 0022F911 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0022F914 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 0022F918 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022F91B mov edx, [edx+0x0C]
    W32(c.eax - 0x40u, c.xmm[0].u[0]);  // 0022F91E movss [eax-0x40], xmm0
    W32(c.esp + 0x18u, c.esi);  // 0022F923 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.edx);  // 0022F927 mov [esp+0x1C], edx
    c.xmm[0] = M128(c.esp + 0x10u);  // 0022F92B movaps xmm0, [esp+0x10]
    c.xmm[4] = c.xmm[0];  // 0022F930 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 0022F933 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[2];  // 0022F937 movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[4]);  // 0022F93A mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F93D movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0022F940 shufps xmm4, xmm0, 0x55
    c.xmm[7] = c.xmm[6];  // 0022F944 movaps xmm7, xmm6
    MulPs(c.xmm[7], c.xmm[4]);  // 0022F947 mulps xmm7, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F94A movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 0022F94D shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 0022F951 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 0022F954 mulps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[7]);  // 0022F957 addps xmm0, xmm7
    AddPs(c.xmm[0], c.xmm[5]);  // 0022F95A addps xmm0, xmm5
    M128(c.ecx) = c.xmm[0];  // 0022F95D movups [ecx], xmm0
    c.ecx = c.eax + 0x60u;  // 0022F960 lea ecx, [eax+0x60]
    c.edx = c.ecx;  // 0022F963 mov edx, ecx
    c.esi = R32(c.edx);  // 0022F965 mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 0022F967 mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 0022F96B mov esi, [edx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 0022F96E mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 0022F972 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022F975 mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 0022F978 mov [esp+0x4C], edx
    W32(c.esp + 0x48u, c.esi);  // 0022F97C mov [esp+0x48], esi
    c.xmm[0] = M128(c.esp + 0x40u);  // 0022F980 movaps xmm0, [esp+0x40]
    c.xmm[4] = c.xmm[0];  // 0022F985 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 0022F988 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[2];  // 0022F98C movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[4]);  // 0022F98F mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F992 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0022F995 shufps xmm4, xmm0, 0x55
    c.xmm[7] = c.xmm[6];  // 0022F999 movaps xmm7, xmm6
    MulPs(c.xmm[7], c.xmm[4]);  // 0022F99C mulps xmm7, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F99F movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 0022F9A2 shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 0022F9A6 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 0022F9A9 mulps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[7]);  // 0022F9AC addps xmm0, xmm7
    AddPs(c.xmm[0], c.xmm[5]);  // 0022F9AF addps xmm0, xmm5
    M128(c.ecx) = c.xmm[0];  // 0022F9B2 movups [ecx], xmm0
    c.ecx = c.eax + 0x70u;  // 0022F9B5 lea ecx, [eax+0x70]
    c.edx = c.ecx;  // 0022F9B8 mov edx, ecx
    c.esi = R32(c.edx);  // 0022F9BA mov esi, [edx]
    W32(c.esp + 0x50u, c.esi);  // 0022F9BC mov [esp+0x50], esi
    c.esi = R32(c.edx + 0x4u);  // 0022F9C0 mov esi, [edx+0x04]
    W32(c.esp + 0x54u, c.esi);  // 0022F9C3 mov [esp+0x54], esi
    c.esi = R32(c.edx + 0x8u);  // 0022F9C7 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022F9CA mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 0022F9CD mov [esp+0x5C], edx
    W32(c.esp + 0x58u, c.esi);  // 0022F9D1 mov [esp+0x58], esi
    c.xmm[0] = M128(c.esp + 0x50u);  // 0022F9D5 movaps xmm0, [esp+0x50]
    c.xmm[4] = c.xmm[0];  // 0022F9DA movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 0022F9DD shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[2];  // 0022F9E1 movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[4]);  // 0022F9E4 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F9E7 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0022F9EA shufps xmm4, xmm0, 0x55
    c.xmm[7] = c.xmm[6];  // 0022F9EE movaps xmm7, xmm6
    MulPs(c.xmm[7], c.xmm[4]);  // 0022F9F1 mulps xmm7, xmm4
    c.xmm[4] = c.xmm[0];  // 0022F9F4 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 0022F9F7 shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 0022F9FB movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 0022F9FE mulps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[7]);  // 0022FA01 addps xmm0, xmm7
    AddPs(c.xmm[0], c.xmm[5]);  // 0022FA04 addps xmm0, xmm5
    M128(c.ecx) = c.xmm[0];  // 0022FA07 movups [ecx], xmm0
    c.ecx = c.eax + 0x80u;  // 0022FA0A lea ecx, [eax+0x80]
    c.edx = c.ecx;  // 0022FA10 mov edx, ecx
    c.esi = R32(c.edx);  // 0022FA12 mov esi, [edx]
    W32(c.esp + 0x60u, c.esi);  // 0022FA14 mov [esp+0x60], esi
    c.esi = R32(c.edx + 0x4u);  // 0022FA18 mov esi, [edx+0x04]
    W32(c.esp + 0x64u, c.esi);  // 0022FA1B mov [esp+0x64], esi
    c.esi = R32(c.edx + 0x8u);  // 0022FA1F mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022FA22 mov edx, [edx+0x0C]
    W32(c.esp + 0x68u, c.esi);  // 0022FA25 mov [esp+0x68], esi
    W32(c.esp + 0x6Cu, c.edx);  // 0022FA29 mov [esp+0x6C], edx
    c.xmm[0] = M128(c.esp + 0x60u);  // 0022FA2D movaps xmm0, [esp+0x60]
    c.xmm[4] = c.xmm[0];  // 0022FA32 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 0022FA35 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[2];  // 0022FA39 movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[4]);  // 0022FA3C mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 0022FA3F movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0022FA42 shufps xmm4, xmm0, 0x55
    c.xmm[7] = c.xmm[6];  // 0022FA46 movaps xmm7, xmm6
    MulPs(c.xmm[7], c.xmm[4]);  // 0022FA49 mulps xmm7, xmm4
    c.xmm[4] = c.xmm[0];  // 0022FA4C movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 0022FA4F shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 0022FA53 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 0022FA56 mulps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[7]);  // 0022FA59 addps xmm0, xmm7
    AddPs(c.xmm[0], c.xmm[5]);  // 0022FA5C addps xmm0, xmm5
    M128(c.ecx) = c.xmm[0];  // 0022FA5F movups [ecx], xmm0
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 0022FA62 movss xmm0, dword ptr [eax+0x20]
    c.ecx = R32(c.eax + 0x90u);  // 0022FA67 mov ecx, [eax+0x90]
    c.xmm[4] = c.xmm[1];  // 0022FA6D movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.eax + 0x24u);  // 0022FA70 subss xmm4, [eax+0x24]
    W32(c.eax + 0x20u, c.xmm[4].u[0]);  // 0022FA75 movss [eax+0x20], xmm4
    c.xmm[4] = c.xmm[1];  // 0022FA7A movaps xmm4, xmm1
    c.edx = 0u;  // 0022FA7D xor edx, edx
    ua = c.ecx;
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0022FA81 subss xmm4, xmm0
    W32(c.eax + 0x24u, c.xmm[4].u[0]);  // 0022FA85 movss [eax+0x24], xmm4
    if (int32_t(ua) <= 0) goto loc_0022FAF2;  // 0022FA8A jle 0x0022FAF2
    c.ecx = c.eax + 0xA0u;  // 0022FA8C lea ecx, [eax+0xA0]
loc_0022FA92:
    c.esi = c.ecx;  // 0022FA92 mov esi, ecx
    c.edi = R32(c.esi);  // 0022FA94 mov edi, [esi]
    W32(c.esp + 0x70u, c.edi);  // 0022FA96 mov [esp+0x70], edi
    c.edi = R32(c.esi + 0x4u);  // 0022FA9A mov edi, [esi+0x04]
    W32(c.esp + 0x74u, c.edi);  // 0022FA9D mov [esp+0x74], edi
    c.edi = R32(c.esi + 0x8u);  // 0022FAA1 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0022FAA4 mov esi, [esi+0x0C]
    W32(c.esp + 0x7Cu, c.esi);  // 0022FAA7 mov [esp+0x7C], esi
    W32(c.esp + 0x78u, c.edi);  // 0022FAAB mov [esp+0x78], edi
    c.xmm[0] = M128(c.esp + 0x70u);  // 0022FAAF movaps xmm0, [esp+0x70]
    c.xmm[4] = c.xmm[0];  // 0022FAB4 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 0022FAB7 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[2];  // 0022FABB movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[4]);  // 0022FABE mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 0022FAC1 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0022FAC4 shufps xmm4, xmm0, 0x55
    c.xmm[7] = c.xmm[6];  // 0022FAC8 movaps xmm7, xmm6
    MulPs(c.xmm[7], c.xmm[4]);  // 0022FACB mulps xmm7, xmm4
    c.xmm[4] = c.xmm[0];  // 0022FACE movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 0022FAD1 shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 0022FAD5 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 0022FAD8 mulps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[7]);  // 0022FADB addps xmm0, xmm7
    AddPs(c.xmm[0], c.xmm[5]);  // 0022FADE addps xmm0, xmm5
    M128(c.ecx) = c.xmm[0];  // 0022FAE1 movups [ecx], xmm0
    c.esi = R32(c.eax + 0x90u);  // 0022FAE4 mov esi, [eax+0x90]
    c.edx = c.edx + 1u;  // 0022FAEA inc edx
    c.ecx = c.ecx + 0x10u;  // 0022FAEB add ecx, 0x10
    if (int32_t(c.edx) < int32_t(c.esi)) goto loc_0022FA92;  // 0022FAF0 jl 0x0022FA92
loc_0022FAF2:
    c.eax = c.eax + 0x1D0u;  // 0022FAF2 add eax, 0x1D0
    if (int32_t(c.eax) < int32_t(0x98A540u)) goto loc_0022F7E0;  // 0022FAFC jl 0x0022F7E0
    c.esi = 0x989250u;  // 0022FB02 mov esi, 0x989250
loc_0022FB07:
    Push(c, c.ebx);  // 0022FB07 push ebx
    c.ecx = c.esi;  // 0022FB08 mov ecx, esi
    CallAt(c, 0x0022B0D0, 0x0022FB0F);  // 0022FB0A call 0x0022B0D0
    c.esi = c.esi + 0x1D0u;  // 0022FB0F add esi, 0x1D0
    if (int32_t(c.esi) < int32_t(0x98A470u)) goto loc_0022FB07;  // 0022FB1B jl 0x0022FB07
    c.edi = Pop(c);  // 0022FB1D pop edi
    c.esi = Pop(c);  // 0022FB1E pop esi
    c.ebx = Pop(c);  // 0022FB1F pop ebx
    c.esp = c.ebp;  // 0022FB20 mov esp, ebp
    c.ebp = Pop(c);  // 0022FB22 pop ebp
    return Ret(c);  // 0022FB23 ret
}

// G_SpawnTurret (0025E9B0): (the entity, its weapon's name) a mounted gun set up: the weapon registered, a turret slot taken, the arcs, convergence time, range, damage and accuracy read from the spawn values or their defaults, the entity's bounds, flags and model set
void G_SpawnTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 0025E9B0 push ecx
    Push(c, c.ebx);  // 0025E9B1 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0025E9B2 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0025E9B6 push ebp
    Push(c, c.edi);  // 0025E9B7 push edi
    c.ecx = 0u;  // 0025E9B8 xor ecx, ecx
    c.eax = 0x94D8E8u;  // 0025E9BA mov eax, 0x94D8E8
loc_0025E9C0:
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edx = c.eax;  // 0025E9C3 mov edx, eax
    W32(c.esp + 0xCu, c.edx);  // 0025E9C5 mov [esp+0x0C], edx
    if (ua != ub) {  // 0025E9C9 jz 0x0025E9D8
        c.eax = c.eax + 0x84u;  // 0025E9CB add eax, 0x84
        c.ecx = c.ecx + 1u;  // 0025E9D0 inc ecx
        if (int32_t(c.eax) < int32_t(0x950228u)) goto loc_0025E9C0;  // 0025E9D6 jl 0x0025E9C0
    }
    if (c.ecx == 0x50u) {  // 0025E9DB jnz 0x0025E9EC
        Push(c, 0x83B1F8u);  // 0025E9DD push 0x83B1F8
        Push(c, 0x1u);  // 0025E9E2 push 0x01
        CallAt(c, 0x002938F0, 0x0025E9E9);  // 0025E9E4 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 0025E9E9 add esp, 0x08
    }
    c.eax = 0u;  // 0025E9EC xor eax, eax
    ua = c.ebx;
    c.ecx = 0x21u;  // 0025E9F0 mov ecx, 0x21
    c.edi = c.edx;  // 0025E9F5 mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 0025E9F7 rep stosd
    c.edi = R32(0x95F4D8u);  // 0025E9F9 mov edi, [0x0095F4D8]
    W32(c.esi + 0x24Cu, c.edx);  // 0025E9FF mov [esi+0x24C], edx
    W8(c.edx, uint8_t(0x1u));  // 0025EA05 mov byte ptr [edx], 0x01
    W32(c.edx + 0x74u, c.eax);  // 0025EA08 mov [edx+0x74], eax
    if (ua == 0) goto loc_0025EA3C;  // 0025EA0B jz 0x0025EA3C
    if (uint32_t(R8(c.ebx)) == 0x0u) goto loc_0025EA3C;  // 0025EA10 jz 0x0025EA3C
    c.ebp = R32(0x95F4D4u);  // 0025EA12 mov ebp, [0x0095F4D4]
    c.ebx = 0u;  // 0025EA18 xor ebx, ebx
    if (int32_t(c.ebp) < 0) goto loc_0025EA36;  // 0025EA1C jl 0x0025EA36
    // 0025EA1E mov edi, edi (filler)
loc_0025EA20:
    c.edx = R32(c.esp + 0x14u);  // 0025EA20 mov edx, [esp+0x14]
    CallAt(c, 0x00292FE0, 0x0025EA29);  // 0025EA24 call 0x00292FE0
    c.ecx = R32(c.edi + c.ebx * 4);  // 0025EA29 mov ecx, [edi+ebx*4]
    if (c.eax == R32(c.ecx + 0x4u)) goto loc_0025EA38;  // 0025EA2F jz 0x0025EA38
    c.ebx = c.ebx + 1u;  // 0025EA31 inc ebx
    if (int32_t(c.ebx) <= int32_t(c.ebp)) goto loc_0025EA20;  // 0025EA34 jle 0x0025EA20
loc_0025EA36:
    SetLow8(c.ebx, 0u);  // 0025EA36 xor bl, bl
loc_0025EA38:
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0025EA38 mov al, bl
    goto loc_0025EA3E;  // 0025EA3A jmp 0x0025EA3E
loc_0025EA3C:
    SetLow8(c.eax, 0u);  // 0025EA3C xor al, al
loc_0025EA3E:
    ua = (c.eax & 0xFF);
    W8(c.esi + 0x3u, uint8_t((c.eax & 0xFF)));  // 0025EA40 mov byte ptr [esi+0x03], al
    if (ua == 0) {  // 0025EA43 jnz 0x0025EA59
        c.edx = R32(c.esp + 0x14u);  // 0025EA45 mov edx, [esp+0x14]
        Push(c, c.edx);  // 0025EA49 push edx
        Push(c, 0x83B1CCu);  // 0025EA4A push 0x83B1CC
        Push(c, 0x1u);  // 0025EA4F push 0x01
        CallAt(c, 0x002938F0, 0x0025EA56);  // 0025EA51 call 0x002938F0
        c.esp = c.esp + 0xCu;  // 0025EA56 add esp, 0x0C
    }
    c.ecx = uint32_t(R8(c.esi + 0x3u));  // 0025EA59 movzx ecx, byte ptr [esi+0x03]
    c.edi = R32(c.edi + c.ecx * 4);  // 0025EA5D mov edi, [edi+ecx*4]
    Push(c, 0x1u);  // 0025EA60 push 0x01
    W32(c.esp + 0x18u, c.edi);  // 0025EA62 mov [esp+0x18], edi
    CallAt(c, 0x0024ACC0, 0x0025EA6B);  // 0025EA66 call 0x0024ACC0
    c.ebp = R32(c.esp + 0x10u);  // 0025EA6B mov ebp, [esp+0x10]
    c.ecx = 0u;  // 0025EA6F xor ecx, ecx
    W16(c.ebp + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 0025EA71 mov word ptr [ebp+0x04], cx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0xA4u)));  // 0025EA75 mov al, byte ptr [edi+0xA4]
    W8(c.ebp + 0x50u, uint8_t((c.eax & 0xFF)));  // 0025EA7B mov byte ptr [ebp+0x50], al
    SetLow8(c.eax, uint32_t(R8(0x98EE44u)));  // 0025EA7E mov al, byte ptr [0x0098EE44]
    c.esp = c.esp + 0x4u;  // 0025EA83 add esp, 0x04
    ua = (c.eax & 0xFF); ub = 0x1u;
    W8(c.ebp + 0x51u, uint8_t(0xFFu));  // 0025EA88 mov byte ptr [ebp+0x51], 0xFF
    if ((ua & ub) != 0) goto loc_0025EAC9;  // 0025EA8C jnz 0x0025EAC9
    W32(0x98EE44u, R32(0x98EE44u) | 0x1u);  // 0025EA8E or dword ptr [0x0098EE44], 0x01
    c.edx = 0x83B1C0u;  // 0025EA95 mov edx, 0x83B1C0
    SetLow8(c.eax, 0x72u);  // 0025EA9A mov al, 0x72
    // 0025EA9C lea esp, [esp] (filler)
loc_0025EAA0:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0025EAAA;  // 0025EAA2 jl 0x0025EAAA
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0025EAAA;  // 0025EAA6 jnle 0x0025EAAA
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0025EAA8 add al, 0x20
loc_0025EAAA:
    c.edi = c.ecx;  // 0025EAAA mov edi, ecx
    c.ecx = c.ecx << 5u;  // 0025EAAC shl ecx, 0x05
    c.edi = c.edi >> 27u;  // 0025EAAF shr edi, 0x1B
    c.edi = c.edi | c.ecx;  // 0025EAB2 or edi, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0025EAB4 movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0025EAB7 mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.edi;  // 0025EABA xor ecx, edi
    c.edx = c.edx + 1u;  // 0025EABC inc edx
    if ((c.eax & 0xFF) != 0) goto loc_0025EAA0;  // 0025EABF jnz 0x0025EAA0
    W32(0x98EE40u, c.ecx);  // 0025EAC1 mov [0x0098EE40], ecx
    goto loc_0025EACF;  // 0025EAC7 jmp 0x0025EACF
loc_0025EAC9:
    c.ecx = R32(0x98EE40u);  // 0025EAC9 mov ecx, [0x0098EE40]
loc_0025EACF:
    c.ebx = R32(0x985420u);  // 0025EACF mov ebx, [0x00985420]
    c.eax = 0u;  // 0025EAD5 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_0025EAEE;  // 0025EAD9 jle 0x0025EAEE
    goto loc_0025EAE0;  // 0025EADB jmp 0x0025EAE0
loc_0025EAE0:
    if (c.ecx == R32(c.eax * 8 + 0x985424u)) goto loc_0025EB19;  // 0025EAE7 jz 0x0025EB19
    c.eax = c.eax + 1u;  // 0025EAE9 inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0025EAE0;  // 0025EAEC jl 0x0025EAE0
loc_0025EAEE:
    c.eax = R32(c.esp + 0x14u);  // 0025EAEE mov eax, [esp+0x14]
    SetLow8(c.ecx, 0u);  // 0025EAF2 xor cl, cl
loc_0025EAF4:
    c.edi = (c.ecx & 0xFF);  // 0025EAF4 movzx edi, cl
    if (c.edi == 0) goto loc_0025EB24;  // 0025EAF9 jz 0x0025EB24
    Push(c, c.eax);  // 0025EAFB push eax
    CallAt(c, 0x001EF056, 0x0025EB01);  // 0025EAFC call 0x001EF056
    FstpF(c, c.esp + 0x10u);  // 0025EB01 fstp [esp+0x10]
    c.ebx = R32(0x985420u);  // 0025EB05 mov ebx, [0x00985420]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0025EB0B movss xmm1, dword ptr [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0025EB11 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 0025EB14 add esp, 0x04
    goto loc_0025EB2A;  // 0025EB17 jmp 0x0025EB2A
loc_0025EB19:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 0025EB19 mov eax, [eax*8+0x985428]
    SetLow8(c.ecx, 0x1u);  // 0025EB20 mov cl, 0x01
    goto loc_0025EAF4;  // 0025EB22 jmp 0x0025EAF4
loc_0025EB24:
    c.xmm[0] = X86Xmm{};  // 0025EB24 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0025EB27 movaps xmm1, xmm0
loc_0025EB2A:
    ua = c.edi;
    W32(c.ebp + 0x30u, c.xmm[1].u[0]);  // 0025EB2C movss [ebp+0x30], xmm1
    if (ua == 0) {  // 0025EB31 jnz 0x0025EB40
        c.edx = R32(c.esp + 0x14u);  // 0025EB33 mov edx, [esp+0x14]
        c.eax = R32(c.edx + 0x818u);  // 0025EB37 mov eax, [edx+0x818]
        W32(c.ebp + 0x30u, c.eax);  // 0025EB3D mov [ebp+0x30], eax
    }
    LoadSS(c, 1, R32(c.ebp + 0x30u));  // 0025EB40 movss xmm1, dword ptr [ebp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB34u));  // 0025EB45 mulss xmm1, [0x0083EB34]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.ebp + 0x30u, c.xmm[1].u[0]);  // 0025EB50 movss [ebp+0x30], xmm1
    if (fa > fb) {  // 0025EB55 jbe 0x0025EB5C
        W32(c.ebp + 0x30u, c.xmm[0].u[0]);  // 0025EB57 movss [ebp+0x30], xmm0
    }
    if ((uint32_t(R8(0x98EE44u)) & 0x2u) != 0) goto loc_0025EB9E;  // 0025EB63 jnz 0x0025EB9E
    W32(0x98EE44u, R32(0x98EE44u) | 0x2u);  // 0025EB65 or dword ptr [0x0098EE44], 0x02
    c.ecx = 0u;  // 0025EB6C xor ecx, ecx
    c.edx = 0x83B1B8u;  // 0025EB6E mov edx, 0x83B1B8
    SetLow8(c.eax, 0x6Cu);  // 0025EB73 mov al, 0x6C
loc_0025EB75:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0025EB7F;  // 0025EB77 jl 0x0025EB7F
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0025EB7F;  // 0025EB7B jnle 0x0025EB7F
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0025EB7D add al, 0x20
loc_0025EB7F:
    c.edi = c.ecx;  // 0025EB7F mov edi, ecx
    c.ecx = c.ecx << 5u;  // 0025EB81 shl ecx, 0x05
    c.edi = c.edi >> 27u;  // 0025EB84 shr edi, 0x1B
    c.edi = c.edi | c.ecx;  // 0025EB87 or edi, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0025EB89 movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0025EB8C mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.edi;  // 0025EB8F xor ecx, edi
    c.edx = c.edx + 1u;  // 0025EB91 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_0025EB75;  // 0025EB94 jnz 0x0025EB75
    W32(0x98EE3Cu, c.ecx);  // 0025EB96 mov [0x0098EE3C], ecx
    goto loc_0025EBA4;  // 0025EB9C jmp 0x0025EBA4
loc_0025EB9E:
    c.ecx = R32(0x98EE3Cu);  // 0025EB9E mov ecx, [0x0098EE3C]
loc_0025EBA4:
    c.eax = 0u;  // 0025EBA4 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_0025EBBE;  // 0025EBA8 jle 0x0025EBBE
    // 0025EBAA lea ebx, [ebx] (filler)
loc_0025EBB0:
    if (c.ecx == R32(c.eax * 8 + 0x985424u)) goto loc_0025EBE9;  // 0025EBB7 jz 0x0025EBE9
    c.eax = c.eax + 1u;  // 0025EBB9 inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0025EBB0;  // 0025EBBC jl 0x0025EBB0
loc_0025EBBE:
    c.eax = R32(c.esp + 0x14u);  // 0025EBBE mov eax, [esp+0x14]
    SetLow8(c.ecx, 0u);  // 0025EBC2 xor cl, cl
loc_0025EBC4:
    c.edi = (c.ecx & 0xFF);  // 0025EBC4 movzx edi, cl
    if (c.edi == 0) goto loc_0025EBF4;  // 0025EBC9 jz 0x0025EBF4
    Push(c, c.eax);  // 0025EBCB push eax
    CallAt(c, 0x001EF056, 0x0025EBD1);  // 0025EBCC call 0x001EF056
    FstpF(c, c.esp + 0x10u);  // 0025EBD1 fstp [esp+0x10]
    c.ebx = R32(0x985420u);  // 0025EBD5 mov ebx, [0x00985420]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0025EBDB movss xmm1, dword ptr [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0025EBE1 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 0025EBE4 add esp, 0x04
    goto loc_0025EBF7;  // 0025EBE7 jmp 0x0025EBF7
loc_0025EBE9:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 0025EBE9 mov eax, [eax*8+0x985428]
    SetLow8(c.ecx, 0x1u);  // 0025EBF0 mov cl, 0x01
    goto loc_0025EBC4;  // 0025EBF2 jmp 0x0025EBC4
loc_0025EBF4:
    c.xmm[1] = c.xmm[0];  // 0025EBF4 movaps xmm1, xmm0
loc_0025EBF7:
    ua = c.edi;
    W32(c.ebp + 0x38u, c.xmm[1].u[0]);  // 0025EBF9 movss [ebp+0x38], xmm1
    if (ua == 0) {  // 0025EBFE jnz 0x0025EC0D
        c.edx = R32(c.esp + 0x14u);  // 0025EC00 mov edx, [esp+0x14]
        c.eax = R32(c.edx + 0x814u);  // 0025EC04 mov eax, [edx+0x814]
        W32(c.ebp + 0x38u, c.eax);  // 0025EC0A mov [ebp+0x38], eax
    }
    if (c.xmm[0].f[0] > F(c.ebp + 0x38u)) {  // 0025EC11 jbe 0x0025EC18
        W32(c.ebp + 0x38u, c.xmm[0].u[0]);  // 0025EC13 movss [ebp+0x38], xmm0
    }
    if ((uint32_t(R8(0x98EE44u)) & 0x4u) != 0) goto loc_0025EC5A;  // 0025EC1F jnz 0x0025EC5A
    W32(0x98EE44u, R32(0x98EE44u) | 0x4u);  // 0025EC21 or dword ptr [0x0098EE44], 0x04
    c.ecx = 0u;  // 0025EC28 xor ecx, ecx
    c.edx = 0x83B1B0u;  // 0025EC2A mov edx, 0x83B1B0
    SetLow8(c.eax, 0x74u);  // 0025EC2F mov al, 0x74
loc_0025EC31:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0025EC3B;  // 0025EC33 jl 0x0025EC3B
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0025EC3B;  // 0025EC37 jnle 0x0025EC3B
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0025EC39 add al, 0x20
loc_0025EC3B:
    c.edi = c.ecx;  // 0025EC3B mov edi, ecx
    c.ecx = c.ecx << 5u;  // 0025EC3D shl ecx, 0x05
    c.edi = c.edi >> 27u;  // 0025EC40 shr edi, 0x1B
    c.edi = c.edi | c.ecx;  // 0025EC43 or edi, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0025EC45 movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0025EC48 mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.edi;  // 0025EC4B xor ecx, edi
    c.edx = c.edx + 1u;  // 0025EC4D inc edx
    if ((c.eax & 0xFF) != 0) goto loc_0025EC31;  // 0025EC50 jnz 0x0025EC31
    W32(0x98EE38u, c.ecx);  // 0025EC52 mov [0x0098EE38], ecx
    goto loc_0025EC60;  // 0025EC58 jmp 0x0025EC60
loc_0025EC5A:
    c.ecx = R32(0x98EE38u);  // 0025EC5A mov ecx, [0x0098EE38]
loc_0025EC60:
    c.eax = 0u;  // 0025EC60 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_0025EC74;  // 0025EC64 jle 0x0025EC74
loc_0025EC66:
    if (c.ecx == R32(c.eax * 8 + 0x985424u)) goto loc_0025EC9F;  // 0025EC6D jz 0x0025EC9F
    c.eax = c.eax + 1u;  // 0025EC6F inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0025EC66;  // 0025EC72 jl 0x0025EC66
loc_0025EC74:
    c.eax = R32(c.esp + 0x14u);  // 0025EC74 mov eax, [esp+0x14]
    SetLow8(c.ecx, 0u);  // 0025EC78 xor cl, cl
loc_0025EC7A:
    c.edi = (c.ecx & 0xFF);  // 0025EC7A movzx edi, cl
    if (c.edi == 0) goto loc_0025ECAA;  // 0025EC7F jz 0x0025ECAA
    Push(c, c.eax);  // 0025EC81 push eax
    CallAt(c, 0x001EF056, 0x0025EC87);  // 0025EC82 call 0x001EF056
    FstpF(c, c.esp + 0x10u);  // 0025EC87 fstp [esp+0x10]
    c.ebx = R32(0x985420u);  // 0025EC8B mov ebx, [0x00985420]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0025EC91 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0025EC97 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 0025EC9A add esp, 0x04
    goto loc_0025ECAD;  // 0025EC9D jmp 0x0025ECAD
loc_0025EC9F:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 0025EC9F mov eax, [eax*8+0x985428]
    SetLow8(c.ecx, 0x1u);  // 0025ECA6 mov cl, 0x01
    goto loc_0025EC7A;  // 0025ECA8 jmp 0x0025EC7A
loc_0025ECAA:
    c.xmm[1] = c.xmm[0];  // 0025ECAA movaps xmm1, xmm0
loc_0025ECAD:
    ua = c.edi;
    W32(c.ebp + 0x2Cu, c.xmm[1].u[0]);  // 0025ECAF movss [ebp+0x2C], xmm1
    if (ua == 0) {  // 0025ECB4 jnz 0x0025ECC3
        c.edx = R32(c.esp + 0x14u);  // 0025ECB6 mov edx, [esp+0x14]
        c.eax = R32(c.edx + 0x81Cu);  // 0025ECBA mov eax, [edx+0x81C]
        W32(c.ebp + 0x2Cu, c.eax);  // 0025ECC0 mov [ebp+0x2C], eax
    }
    LoadSS(c, 1, R32(c.ebp + 0x2Cu));  // 0025ECC3 movss xmm1, dword ptr [ebp+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB34u));  // 0025ECC8 mulss xmm1, [0x0083EB34]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.ebp + 0x2Cu, c.xmm[1].u[0]);  // 0025ECD3 movss [ebp+0x2C], xmm1
    if (fa > fb) {  // 0025ECD8 jbe 0x0025ECDF
        W32(c.ebp + 0x2Cu, c.xmm[0].u[0]);  // 0025ECDA movss [ebp+0x2C], xmm0
    }
    SetLow8(c.ecx, uint32_t(R8(0x98EE44u)));  // 0025ECDF mov cl, byte ptr [0x0098EE44]
    c.eax = 0x8u;  // 0025ECE5 mov eax, 0x08
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) != 0) goto loc_0025ED29;  // 0025ECEC jnz 0x0025ED29
    W32(0x98EE44u, R32(0x98EE44u) | c.eax);  // 0025ECEE or [0x0098EE44], eax
    c.ecx = 0u;  // 0025ECF4 xor ecx, ecx
    c.edx = 0x83B1A4u;  // 0025ECF6 mov edx, 0x83B1A4
    SetLow8(c.eax, 0x62u);  // 0025ECFB mov al, 0x62
    // 0025ECFD lea ecx, [ecx] (filler)
loc_0025ED00:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0025ED0A;  // 0025ED02 jl 0x0025ED0A
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0025ED0A;  // 0025ED06 jnle 0x0025ED0A
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0025ED08 add al, 0x20
loc_0025ED0A:
    c.edi = c.ecx;  // 0025ED0A mov edi, ecx
    c.ecx = c.ecx << 5u;  // 0025ED0C shl ecx, 0x05
    c.edi = c.edi >> 27u;  // 0025ED0F shr edi, 0x1B
    c.edi = c.edi | c.ecx;  // 0025ED12 or edi, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0025ED14 movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0025ED17 mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.edi;  // 0025ED1A xor ecx, edi
    c.edx = c.edx + 1u;  // 0025ED1C inc edx
    if ((c.eax & 0xFF) != 0) goto loc_0025ED00;  // 0025ED1F jnz 0x0025ED00
    W32(0x98EE34u, c.ecx);  // 0025ED21 mov [0x0098EE34], ecx
    goto loc_0025ED2F;  // 0025ED27 jmp 0x0025ED2F
loc_0025ED29:
    c.ecx = R32(0x98EE34u);  // 0025ED29 mov ecx, [0x0098EE34]
loc_0025ED2F:
    c.eax = 0u;  // 0025ED2F xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_0025ED43;  // 0025ED33 jle 0x0025ED43
loc_0025ED35:
    if (c.ecx == R32(c.eax * 8 + 0x985424u)) goto loc_0025ED6E;  // 0025ED3C jz 0x0025ED6E
    c.eax = c.eax + 1u;  // 0025ED3E inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0025ED35;  // 0025ED41 jl 0x0025ED35
loc_0025ED43:
    c.eax = R32(c.esp + 0x14u);  // 0025ED43 mov eax, [esp+0x14]
    SetLow8(c.ecx, 0u);  // 0025ED47 xor cl, cl
loc_0025ED49:
    c.edi = (c.ecx & 0xFF);  // 0025ED49 movzx edi, cl
    if (c.edi == 0) goto loc_0025ED79;  // 0025ED4E jz 0x0025ED79
    Push(c, c.eax);  // 0025ED50 push eax
    CallAt(c, 0x001EF056, 0x0025ED56);  // 0025ED51 call 0x001EF056
    FstpF(c, c.esp + 0x10u);  // 0025ED56 fstp [esp+0x10]
    c.ebx = R32(0x985420u);  // 0025ED5A mov ebx, [0x00985420]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0025ED60 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0025ED66 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 0025ED69 add esp, 0x04
    goto loc_0025ED7C;  // 0025ED6C jmp 0x0025ED7C
loc_0025ED6E:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 0025ED6E mov eax, [eax*8+0x985428]
    SetLow8(c.ecx, 0x1u);  // 0025ED75 mov cl, 0x01
    goto loc_0025ED49;  // 0025ED77 jmp 0x0025ED49
loc_0025ED79:
    c.xmm[1] = c.xmm[0];  // 0025ED79 movaps xmm1, xmm0
loc_0025ED7C:
    ua = c.edi;
    W32(c.ebp + 0x34u, c.xmm[1].u[0]);  // 0025ED7E movss [ebp+0x34], xmm1
    if (ua == 0) {  // 0025ED83 jnz 0x0025ED92
        c.edx = R32(c.esp + 0x14u);  // 0025ED85 mov edx, [esp+0x14]
        c.eax = R32(c.edx + 0x820u);  // 0025ED89 mov eax, [edx+0x820]
        W32(c.ebp + 0x34u, c.eax);  // 0025ED8F mov [ebp+0x34], eax
    }
    if (c.xmm[0].f[0] > F(c.ebp + 0x34u)) {  // 0025ED96 jbe 0x0025ED9D
        W32(c.ebp + 0x34u, c.xmm[0].u[0]);  // 0025ED98 movss [ebp+0x34], xmm0
    }
    if ((uint32_t(R8(0x98EE44u)) & 0x10u) != 0) goto loc_0025EDDF;  // 0025EDA4 jnz 0x0025EDDF
    W32(0x98EE44u, R32(0x98EE44u) | 0x10u);  // 0025EDA6 or dword ptr [0x0098EE44], 0x10
    c.ecx = 0u;  // 0025EDAD xor ecx, ecx
    c.edx = 0x83B194u;  // 0025EDAF mov edx, 0x83B194
    SetLow8(c.eax, 0x63u);  // 0025EDB4 mov al, 0x63
loc_0025EDB6:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0025EDC0;  // 0025EDB8 jl 0x0025EDC0
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0025EDC0;  // 0025EDBC jnle 0x0025EDC0
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0025EDBE add al, 0x20
loc_0025EDC0:
    c.edi = c.ecx;  // 0025EDC0 mov edi, ecx
    c.ecx = c.ecx << 5u;  // 0025EDC2 shl ecx, 0x05
    c.edi = c.edi >> 27u;  // 0025EDC5 shr edi, 0x1B
    c.edi = c.edi | c.ecx;  // 0025EDC8 or edi, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0025EDCA movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0025EDCD mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.edi;  // 0025EDD0 xor ecx, edi
    c.edx = c.edx + 1u;  // 0025EDD2 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_0025EDB6;  // 0025EDD5 jnz 0x0025EDB6
    W32(0x98EE30u, c.ecx);  // 0025EDD7 mov [0x0098EE30], ecx
    goto loc_0025EDE5;  // 0025EDDD jmp 0x0025EDE5
loc_0025EDDF:
    c.ecx = R32(0x98EE30u);  // 0025EDDF mov ecx, [0x0098EE30]
loc_0025EDE5:
    c.eax = 0u;  // 0025EDE5 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_0025EDFE;  // 0025EDE9 jle 0x0025EDFE
    goto loc_0025EDF0;  // 0025EDEB jmp 0x0025EDF0
loc_0025EDF0:
    if (c.ecx == R32(c.eax * 8 + 0x985424u)) goto loc_0025EE29;  // 0025EDF7 jz 0x0025EE29
    c.eax = c.eax + 1u;  // 0025EDF9 inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0025EDF0;  // 0025EDFC jl 0x0025EDF0
loc_0025EDFE:
    c.eax = R32(c.esp + 0x14u);  // 0025EDFE mov eax, [esp+0x14]
    SetLow8(c.ecx, 0u);  // 0025EE02 xor cl, cl
loc_0025EE04:
    c.ecx = (c.ecx & 0xFF);  // 0025EE04 movzx ecx, cl
    if (c.ecx == 0) goto loc_0025EE34;  // 0025EE09 jz 0x0025EE34
    Push(c, c.eax);  // 0025EE0B push eax
    CallAt(c, 0x001EF056, 0x0025EE11);  // 0025EE0C call 0x001EF056
    FstpF(c, c.esp + 0x10u);  // 0025EE11 fstp [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0025EE15 movss xmm1, dword ptr [esp+0x10]
    c.ebx = R32(0x985420u);  // 0025EE1B mov ebx, [0x00985420]
    c.xmm[0] = X86Xmm{};  // 0025EE21 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 0025EE24 add esp, 0x04
    goto loc_0025EE40;  // 0025EE27 jmp 0x0025EE40
loc_0025EE29:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 0025EE29 mov eax, [eax*8+0x985428]
    SetLow8(c.ecx, 0x1u);  // 0025EE30 mov cl, 0x01
    goto loc_0025EE04;  // 0025EE32 jmp 0x0025EE04
loc_0025EE34:
    c.edx = R32(c.esp + 0x14u);  // 0025EE34 mov edx, [esp+0x14]
    LoadSS(c, 1, R32(c.edx + 0x830u));  // 0025EE38 movss xmm1, dword ptr [edx+0x830]
loc_0025EE40:
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0025EE43 jbe 0x0025EE48
        c.xmm[1] = c.xmm[0];  // 0025EE45 movaps xmm1, xmm0
    }
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB9Cu));  // 0025EE48 mulss xmm1, [0x0083EB9C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB24u));  // 0025EE50 addss xmm1, [0x0083EB24]
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0025EE58 cvttss2si eax, xmm1
    W32(c.ebp + 0x44u, c.eax);  // 0025EE5C mov [ebp+0x44], eax
    if ((uint32_t(R8(0x98EE44u)) & 0x20u) != 0) goto loc_0025EEA1;  // 0025EE66 jnz 0x0025EEA1
    W32(0x98EE44u, R32(0x98EE44u) | 0x20u);  // 0025EE68 or dword ptr [0x0098EE44], 0x20
    c.ecx = 0u;  // 0025EE6F xor ecx, ecx
    c.edx = 0x83B188u;  // 0025EE71 mov edx, 0x83B188
    SetLow8(c.eax, 0x6Du);  // 0025EE76 mov al, 0x6D
loc_0025EE78:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0025EE82;  // 0025EE7A jl 0x0025EE82
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0025EE82;  // 0025EE7E jnle 0x0025EE82
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0025EE80 add al, 0x20
loc_0025EE82:
    c.edi = c.ecx;  // 0025EE82 mov edi, ecx
    c.ecx = c.ecx << 5u;  // 0025EE84 shl ecx, 0x05
    c.edi = c.edi >> 27u;  // 0025EE87 shr edi, 0x1B
    c.edi = c.edi | c.ecx;  // 0025EE8A or edi, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0025EE8C movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0025EE8F mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.edi;  // 0025EE92 xor ecx, edi
    c.edx = c.edx + 1u;  // 0025EE94 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_0025EE78;  // 0025EE97 jnz 0x0025EE78
    W32(0x98EE2Cu, c.ecx);  // 0025EE99 mov [0x0098EE2C], ecx
    goto loc_0025EEA7;  // 0025EE9F jmp 0x0025EEA7
loc_0025EEA1:
    c.ecx = R32(0x98EE2Cu);  // 0025EEA1 mov ecx, [0x0098EE2C]
loc_0025EEA7:
    c.eax = 0u;  // 0025EEA7 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_0025EEBE;  // 0025EEAB jle 0x0025EEBE
    // 0025EEAD lea ecx, [ecx] (filler)
loc_0025EEB0:
    if (c.ecx == R32(c.eax * 8 + 0x985424u)) goto loc_0025EEE9;  // 0025EEB7 jz 0x0025EEE9
    c.eax = c.eax + 1u;  // 0025EEB9 inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0025EEB0;  // 0025EEBC jl 0x0025EEB0
loc_0025EEBE:
    c.eax = R32(c.esp + 0x14u);  // 0025EEBE mov eax, [esp+0x14]
    SetLow8(c.ecx, 0u);  // 0025EEC2 xor cl, cl
loc_0025EEC4:
    c.ecx = (c.ecx & 0xFF);  // 0025EEC4 movzx ecx, cl
    if (c.ecx == 0) goto loc_0025EEF4;  // 0025EEC9 jz 0x0025EEF4
    Push(c, c.eax);  // 0025EECB push eax
    CallAt(c, 0x001EF056, 0x0025EED1);  // 0025EECC call 0x001EF056
    FstpF(c, c.esp + 0x10u);  // 0025EED1 fstp [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0025EED5 movss xmm1, dword ptr [esp+0x10]
    c.ebx = R32(0x985420u);  // 0025EEDB mov ebx, [0x00985420]
    c.xmm[0] = X86Xmm{};  // 0025EEE1 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 0025EEE4 add esp, 0x04
    goto loc_0025EF00;  // 0025EEE7 jmp 0x0025EF00
loc_0025EEE9:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 0025EEE9 mov eax, [eax*8+0x985428]
    SetLow8(c.ecx, 0x1u);  // 0025EEF0 mov cl, 0x01
    goto loc_0025EEC4;  // 0025EEF2 jmp 0x0025EEC4
loc_0025EEF4:
    c.edx = R32(c.esp + 0x14u);  // 0025EEF4 mov edx, [esp+0x14]
    LoadSS(c, 1, R32(c.edx + 0x834u));  // 0025EEF8 movss xmm1, dword ptr [edx+0x834]
loc_0025EF00:
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 0025EF03 mulss xmm1, xmm1
    if (!(fa > fb)) {  // 0025EF07 jnbe 0x0025EF11
        LoadSS(c, 1, R32(0x82EED0u));  // 0025EF09 movss xmm1, dword ptr [0x0082EED0]
    }
    W32(c.ebp + 0x48u, c.xmm[1].u[0]);  // 0025EF11 movss [ebp+0x48], xmm1
    W32(c.ebp + 0x3Cu, c.xmm[0].u[0]);  // 0025EF16 movss [ebp+0x3C], xmm0
    c.eax = R32(c.esi + 0x350u);  // 0025EF1B mov eax, [esi+0x350]
    if (c.eax == 0) {  // 0025EF23 jnz 0x0025EF35
        W32(c.esi + 0x350u, 0x64u);  // 0025EF25 mov dword ptr [esi+0x350], 0x64
        c.ebx = R32(0x985420u);  // 0025EF2F mov ebx, [0x00985420]
    }
    SetLow8(c.ecx, uint32_t(R8(0x98EE44u)));  // 0025EF35 mov cl, byte ptr [0x0098EE44]
    c.eax = 0x40u;  // 0025EF3B mov eax, 0x40
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) != 0) goto loc_0025EF8B;  // 0025EF42 jnz 0x0025EF8B
    W32(0x98EE44u, R32(0x98EE44u) | c.eax);  // 0025EF44 or [0x0098EE44], eax
    SetLow8(c.ecx, uint32_t(R8(0x836254u)));  // 0025EF4A mov cl, byte ptr [0x00836254]
    c.eax = 0u;  // 0025EF50 xor eax, eax
    ua = (c.ecx & 0xFF);
    c.edx = 0x836254u;  // 0025EF54 mov edx, 0x836254
    if (ua == 0) goto loc_0025EF84;  // 0025EF59 jz 0x0025EF84
    goto loc_0025EF60;  // 0025EF5B jmp 0x0025EF60
loc_0025EF60:
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_0025EF6D;  // 0025EF63 jl 0x0025EF6D
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_0025EF6D;  // 0025EF68 jnle 0x0025EF6D
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 0025EF6A add cl, 0x20
loc_0025EF6D:
    c.edi = c.eax;  // 0025EF6D mov edi, eax
    c.eax = c.eax << 5u;  // 0025EF6F shl eax, 0x05
    c.edi = c.edi >> 27u;  // 0025EF72 shr edi, 0x1B
    c.edi = c.edi | c.eax;  // 0025EF75 or edi, eax
    c.eax = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 0025EF77 movsx eax, cl
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 0025EF7A mov cl, byte ptr [edx+0x01]
    c.eax = c.eax ^ c.edi;  // 0025EF7D xor eax, edi
    c.edx = c.edx + 1u;  // 0025EF7F inc edx
    if ((c.ecx & 0xFF) != 0) goto loc_0025EF60;  // 0025EF82 jnz 0x0025EF60
loc_0025EF84:
    W32(0x98EE28u, c.eax);  // 0025EF84 mov [0x0098EE28], eax
    goto loc_0025EF90;  // 0025EF89 jmp 0x0025EF90
loc_0025EF8B:
    c.eax = R32(0x98EE28u);  // 0025EF8B mov eax, [0x0098EE28]
loc_0025EF90:
    c.ecx = 0u;  // 0025EF90 xor ecx, ecx
    if (int32_t(c.ebx) <= 0) goto loc_0025EFA4;  // 0025EF94 jle 0x0025EFA4
loc_0025EF96:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_0025EFC1;  // 0025EF9D jz 0x0025EFC1
    c.ecx = c.ecx + 1u;  // 0025EF9F inc ecx
    if (int32_t(c.ecx) < int32_t(c.ebx)) goto loc_0025EF96;  // 0025EFA2 jl 0x0025EF96
loc_0025EFA4:
    c.ecx = R32(c.esp + 0x14u);  // 0025EFA4 mov ecx, [esp+0x14]
    SetLow8(c.eax, 0u);  // 0025EFA8 xor al, al
loc_0025EFAA:
    c.edi = (c.eax & 0xFF);  // 0025EFAA movzx edi, al
    c.ebx = 0u;  // 0025EFAD xor ebx, ebx
    if (c.edi == c.ebx) goto loc_0025EFCC;  // 0025EFB1 jz 0x0025EFCC
    Push(c, c.ecx);  // 0025EFB3 push ecx
    CallAt(c, 0x001EEB81, 0x0025EFB9);  // 0025EFB4 call 0x001EEB81
    c.xmm[0] = X86Xmm{};  // 0025EFB9 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 0025EFBC add esp, 0x04
    goto loc_0025EFCE;  // 0025EFBF jmp 0x0025EFCE
loc_0025EFC1:
    c.ecx = R32(c.ecx * 8 + 0x985428u);  // 0025EFC1 mov ecx, [ecx*8+0x985428]
    SetLow8(c.eax, 0x1u);  // 0025EFC8 mov al, 0x01
    goto loc_0025EFAA;  // 0025EFCA jmp 0x0025EFAA
loc_0025EFCC:
    c.eax = 0u;  // 0025EFCC xor eax, eax
loc_0025EFCE:
    ua = c.edi; ub = c.ebx;
    W32(c.esi + 0x358u, c.eax);  // 0025EFD0 mov [esi+0x358], eax
    if (ua == ub) {  // 0025EFD6 jnz 0x0025EFE8
        c.ecx = R32(c.esp + 0x14u);  // 0025EFD8 mov ecx, [esp+0x14]
        c.edx = R32(c.ecx + 0x5B8u);  // 0025EFDC mov edx, [ecx+0x5B8]
        W32(c.esi + 0x358u, c.edx);  // 0025EFE2 mov [esi+0x358], edx
    }
    if (int32_t(R32(c.esi + 0x358u)) < int32_t(c.ebx)) {  // 0025EFEE jnl 0x0025EFF6
        W32(c.esi + 0x358u, c.ebx);  // 0025EFF0 mov [esi+0x358], ebx
    }
    SetLow8(c.eax, uint32_t(R8(0x98EE44u)));  // 0025EFF6 mov al, byte ptr [0x0098EE44]
    if (int8_t((c.eax & 0xFF)) < 0) goto loc_0025F04B;  // 0025EFFD js 0x0025F04B
    c.eax = R32(0x98EE44u);  // 0025EFFF mov eax, [0x0098EE44]
    SetLow8(c.ecx, uint32_t(R8(0x835898u)));  // 0025F004 mov cl, byte ptr [0x00835898]
    c.eax = c.eax | 0x80u;  // 0025F00A or eax, 0x80
    W32(0x98EE44u, c.eax);  // 0025F00F mov [0x0098EE44], eax
    c.eax = 0u;  // 0025F014 xor eax, eax
    ua = (c.ecx & 0xFF);
    c.edx = 0x835898u;  // 0025F018 mov edx, 0x835898
    if (ua == 0) goto loc_0025F044;  // 0025F01D jz 0x0025F044
loc_0025F020:
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_0025F02D;  // 0025F023 jl 0x0025F02D
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_0025F02D;  // 0025F028 jnle 0x0025F02D
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 0025F02A add cl, 0x20
loc_0025F02D:
    c.edi = c.eax;  // 0025F02D mov edi, eax
    c.eax = c.eax << 5u;  // 0025F02F shl eax, 0x05
    c.edi = c.edi >> 27u;  // 0025F032 shr edi, 0x1B
    c.edi = c.edi | c.eax;  // 0025F035 or edi, eax
    c.eax = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 0025F037 movsx eax, cl
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 0025F03A mov cl, byte ptr [edx+0x01]
    c.eax = c.eax ^ c.edi;  // 0025F03D xor eax, edi
    c.edx = c.edx + 1u;  // 0025F03F inc edx
    if ((c.ecx & 0xFF) != 0) goto loc_0025F020;  // 0025F042 jnz 0x0025F020
loc_0025F044:
    W32(0x98EE24u, c.eax);  // 0025F044 mov [0x0098EE24], eax
    goto loc_0025F050;  // 0025F049 jmp 0x0025F050
loc_0025F04B:
    c.eax = R32(0x98EE24u);  // 0025F04B mov eax, [0x0098EE24]
loc_0025F050:
    c.edx = R32(0x985420u);  // 0025F050 mov edx, [0x00985420]
    c.ecx = 0u;  // 0025F056 xor ecx, ecx
    if (int32_t(c.edx) <= int32_t(c.ebx)) goto loc_0025F06E;  // 0025F05A jle 0x0025F06E
    // 0025F05C lea esp, [esp] (filler)
loc_0025F060:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_0025F09B;  // 0025F067 jz 0x0025F09B
    c.ecx = c.ecx + 1u;  // 0025F069 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0025F060;  // 0025F06C jl 0x0025F060
loc_0025F06E:
    c.ecx = R32(c.esp + 0x14u);  // 0025F06E mov ecx, [esp+0x14]
    SetLow8(c.eax, 0u);  // 0025F072 xor al, al
loc_0025F074:
    c.edi = (c.eax & 0xFF);  // 0025F074 movzx edi, al
    if (c.edi == c.ebx) goto loc_0025F0A6;  // 0025F079 jz 0x0025F0A6
    Push(c, c.ecx);  // 0025F07B push ecx
    CallAt(c, 0x001EF056, 0x0025F081);  // 0025F07C call 0x001EF056
    FstpF(c, c.esp + 0x10u);  // 0025F081 fstp [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0025F085 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0025F08B xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EB20u));  // 0025F08E movss xmm2, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 0025F096 add esp, 0x04
    goto loc_0025F0B1;  // 0025F099 jmp 0x0025F0B1
loc_0025F09B:
    c.ecx = R32(c.ecx * 8 + 0x985428u);  // 0025F09B mov ecx, [ecx*8+0x985428]
    SetLow8(c.eax, 0x1u);  // 0025F0A2 mov al, 0x01
    goto loc_0025F074;  // 0025F0A4 jmp 0x0025F074
loc_0025F0A6:
    LoadSS(c, 2, R32(0x83EB20u));  // 0025F0A6 movss xmm2, dword ptr [0x0083EB20]
    c.xmm[1] = c.xmm[2];  // 0025F0AE movaps xmm1, xmm2
loc_0025F0B1:
    ua = c.edi; ub = c.ebx;
    W32(c.ebp + 0x54u, c.xmm[1].u[0]);  // 0025F0B3 movss [ebp+0x54], xmm1
    if (ua == ub) {  // 0025F0B8 jnz 0x0025F0C7
        c.ecx = R32(c.esp + 0x14u);  // 0025F0BA mov ecx, [esp+0x14]
        c.edx = R32(c.ecx + 0x824u);  // 0025F0BE mov edx, [ecx+0x824]
        W32(c.ebp + 0x54u, c.edx);  // 0025F0C4 mov [ebp+0x54], edx
    }
    if (c.xmm[0].f[0] > F(c.ebp + 0x54u)) {  // 0025F0CB jbe 0x0025F0D4
        W32(c.ebp + 0x54u, c.xmm[0].u[0]);  // 0025F0CD movss [ebp+0x54], xmm0
        goto loc_0025F0E3;  // 0025F0D2 jmp 0x0025F0E3
    }
    LoadSS(c, 0, R32(c.ebp + 0x54u));  // 0025F0D4 movss xmm0, dword ptr [ebp+0x54]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0025F0E3;  // 0025F0DC jbe 0x0025F0E3
    W32(c.ebp + 0x54u, c.xmm[2].u[0]);  // 0025F0DE movss [ebp+0x54], xmm2
loc_0025F0E3:
    W16(c.ebp + 0x2u, uint16_t(0x1003u));  // 0025F0E3 mov word ptr [ebp+0x02], 0x1003
    W8(c.ebp + 0x1u, uint8_t(0x0u));  // 0025F0E9 mov byte ptr [ebp+0x01], 0x00
    W16(c.ebp + 0x52u, uint16_t(0xFFFFu));  // 0025F0ED mov word ptr [ebp+0x52], 0xFFFF
    c.edi = 0x3u;  // 0025F0F3 mov edi, 0x03
    W32(c.ebp + 0x64u, c.edi);  // 0025F0F8 mov [ebp+0x64], edi
    c.edx = R32(c.esi + 0x2A4u);  // 0025F0FB mov edx, [esi+0x2A4]
    c.edx = c.edx | 0x8000u;  // 0025F101 or edx, 0x8000
    c.ebp = 0x1u;  // 0025F107 mov ebp, 0x01
    Push(c, c.esi);  // 0025F10C push esi
    W32(c.esi + 0x2A8u, c.ebp);  // 0025F10D mov [esi+0x2A8], ebp
    W32(c.esi + 0x134u, 0x200004u);  // 0025F113 mov dword ptr [esi+0x134], 0x200004
    W32(c.esi + 0xD4u, 0x80u);  // 0025F11D mov dword ptr [esi+0xD4], 0x80
    W8(c.esi, uint8_t(0xAu));  // 0025F127 mov byte ptr [esi], 0x0A
    W32(c.esi + 0x2A4u, c.edx);  // 0025F12A mov [esi+0x2A4], edx
    CallAt(c, 0x002E8BE0, 0x0025F135);  // 0025F130 call 0x002E8BE0
    LoadSS(c, 0, R32(0x83F180u));  // 0025F135 movss xmm0, dword ptr [0x0083F180]
    W32(c.esi + 0xE0u, c.xmm[0].u[0]);  // 0025F13D movss [esi+0xE0], xmm0
    W32(c.esi + 0xE4u, c.xmm[0].u[0]);  // 0025F145 movss [esi+0xE4], xmm0
    c.xmm[0] = X86Xmm{};  // 0025F14D xorps xmm0, xmm0
    W32(c.esi + 0xE8u, c.xmm[0].u[0]);  // 0025F150 movss [esi+0xE8], xmm0
    LoadSS(c, 1, R32(0x83EEACu));  // 0025F158 movss xmm1, dword ptr [0x0083EEAC]
    W32(c.esi + 0xF0u, c.xmm[1].u[0]);  // 0025F160 movss [esi+0xF0], xmm1
    W32(c.esi + 0xF4u, c.xmm[1].u[0]);  // 0025F168 movss [esi+0xF4], xmm1
    LoadSS(c, 1, R32(0x83F17Cu));  // 0025F170 movss xmm1, dword ptr [0x0083F17C]
    W32(c.esi + 0xF8u, c.xmm[1].u[0]);  // 0025F178 movss [esi+0xF8], xmm1
    c.eax = R32(c.esi + 0x140u);  // 0025F180 mov eax, [esi+0x140]
    W32(c.esi + 0x20u, c.eax);  // 0025F186 mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x144u);  // 0025F189 mov ecx, [esi+0x144]
    W32(c.esi + 0x24u, c.ecx);  // 0025F18F mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x148u);  // 0025F192 mov edx, [esi+0x148]
    W32(c.esi + 0x28u, c.edx);  // 0025F198 mov [esi+0x28], edx
    W32(c.esi + 0x14u, c.ebx);  // 0025F19B mov [esi+0x14], ebx
    W32(c.esi + 0x18u, c.ebx);  // 0025F19E mov [esi+0x18], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 0025F1A1 mov [esi+0x1C], ebx
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 0025F1A4 movss [esi+0x34], xmm0
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 0025F1A9 movss [esi+0x30], xmm0
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 0025F1AE movss [esi+0x2C], xmm0
    c.eax = R32(c.esi + 0x140u);  // 0025F1B3 mov eax, [esi+0x140]
    W32(c.esi + 0x140u, c.eax);  // 0025F1B9 mov [esi+0x140], eax
    c.ecx = R32(c.esi + 0x144u);  // 0025F1BF mov ecx, [esi+0x144]
    W32(c.esi + 0x144u, c.ecx);  // 0025F1C5 mov [esi+0x144], ecx
    c.edx = R32(c.esi + 0x148u);  // 0025F1CB mov edx, [esi+0x148]
    W32(c.esi + 0x148u, c.edx);  // 0025F1D1 mov [esi+0x148], edx
    c.eax = R32(c.esi + 0x150u);  // 0025F1D7 mov eax, [esi+0x150]
    W32(c.esi + 0x44u, c.eax);  // 0025F1DD mov [esi+0x44], eax
    c.ecx = R32(c.esi + 0x154u);  // 0025F1E0 mov ecx, [esi+0x154]
    W32(c.esi + 0x48u, c.ecx);  // 0025F1E6 mov [esi+0x48], ecx
    c.edx = R32(c.esi + 0x158u);  // 0025F1E9 mov edx, [esi+0x158]
    W32(c.esi + 0x38u, c.ebx);  // 0025F1EF mov [esi+0x38], ebx
    W32(c.esi + 0x4Cu, c.edx);  // 0025F1F2 mov [esi+0x4C], edx
    W32(c.esi + 0x3Cu, c.ebx);  // 0025F1F5 mov [esi+0x3C], ebx
    W32(c.esi + 0x40u, c.ebx);  // 0025F1F8 mov [esi+0x40], ebx
    W32(c.esi + 0x58u, c.xmm[0].u[0]);  // 0025F1FB movss [esi+0x58], xmm0
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 0025F200 movss [esi+0x54], xmm0
    W32(c.esi + 0x50u, c.xmm[0].u[0]);  // 0025F205 movss [esi+0x50], xmm0
    c.eax = R32(c.esi + 0x150u);  // 0025F20A mov eax, [esi+0x150]
    W32(c.esi + 0x150u, c.eax);  // 0025F210 mov [esi+0x150], eax
    c.ecx = R32(c.esi + 0x154u);  // 0025F216 mov ecx, [esi+0x154]
    W32(c.esi + 0x154u, c.ecx);  // 0025F21C mov [esi+0x154], ecx
    c.edx = R32(c.esi + 0x158u);  // 0025F222 mov edx, [esi+0x158]
    W32(c.esi + 0x158u, c.edx);  // 0025F228 mov [esi+0x158], edx
    W32(c.esi + 0x98u, c.xmm[0].u[0]);  // 0025F22E movss [esi+0x98], xmm0
    W32(c.esi + 0x94u, c.xmm[0].u[0]);  // 0025F236 movss [esi+0x94], xmm0
    W32(c.esi + 0x90u, c.xmm[0].u[0]);  // 0025F23E movss [esi+0x90], xmm0
    W32(c.esi + 0x32Cu, 0x10u);  // 0025F246 mov dword ptr [esi+0x32C], 0x10
    c.eax = R32(0x98540Cu);  // 0025F250 mov eax, [0x0098540C]
    c.esp = c.esp + 0x4u;  // 0025F255 add esp, 0x04
    c.eax = c.eax + 1u;  // 0025F258 inc eax
    W32(c.esi + 0x38u, c.edi);  // 0025F259 mov [esi+0x38], edi
    c.edi = c.esi;  // 0025F25C mov edi, esi
    W32(c.esi + 0x328u, c.eax);  // 0025F25E mov [esi+0x328], eax
    W32(c.esi + 0x34Cu, c.ebp);  // 0025F264 mov [esi+0x34C], ebp
    W32(c.esi + 0x33Cu, 0x4u);  // 0025F26A mov dword ptr [esi+0x33C], 0x04
    W32(c.esi + 0x29Cu, c.ebp);  // 0025F274 mov [esi+0x29C], ebp
    W32(c.esi + 0x348u, 0x2u);  // 0025F27A mov dword ptr [esi+0x348], 0x02
    CallAt(c, 0x002D7FE0, 0x0025F289);  // 0025F284 call 0x002D7FE0
    c.edi = Pop(c);  // 0025F289 pop edi
    c.ebp = Pop(c);  // 0025F28A pop ebp
    c.ebx = Pop(c);  // 0025F28B pop ebx
    c.ecx = Pop(c);  // 0025F28C pop ecx
    return Ret(c);  // 0025F28D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0022EBE0) { decomp::PhysRagdoll_BuildBodyDefs(ctx); }
DECOMP_FUNC(0025E9B0) { decomp::G_SpawnTurret(ctx); }
