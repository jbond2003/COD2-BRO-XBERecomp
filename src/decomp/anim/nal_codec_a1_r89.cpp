// anim / nal_codec, agent 1 round 89: the packed 16 bit rotation and spin channel
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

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

// NAL_Packed16EntropyIKSpin_Lerp (0008CC40): (eax, ecx the channel's state, stack the frame, the fraction, the result) an animation channel's packed 16 bit entropy coded rotation and spin decoded: the deltas of the wanted frame read from the bit stream with their code lengths, the two frames' rotations unpacked and blended (Quat_Slerp), the spin beside them
void NAL_Packed16EntropyIKSpin_Lerp(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0008CC40 push ebp
    c.ebp = c.esp;  // 0008CC41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008CC43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 0008CC46 sub esp, 0x64
    c.xmm[3] = X86Xmm{};  // 0008CC49 xorps xmm3, xmm3
    Push(c, c.ebx);  // 0008CC4C push ebx
    Push(c, c.esi);  // 0008CC4D push esi
    c.esi = c.ecx;  // 0008CC4E mov esi, ecx
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0008CC50 movss xmm0, dword ptr [esi+0x3C]
    Push(c, c.edi);  // 0008CC55 push edi
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.edi = c.eax;  // 0008CC59 mov edi, eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0008CC5B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0008CD0F;  // 0008CC5F jp 0x0008CD0F
    LoadSS(c, 0, R32(c.edi + 0x3Cu));  // 0008CC65 movss xmm0, dword ptr [edi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 0008CC6D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0008CD0F;  // 0008CC71 jp 0x0008CD0F
    c.ebx = R32(c.ebp + 0xCu);  // 0008CC77 mov ebx, [ebp+0x0C]
    Push(c, c.ebx);  // 0008CC7A push ebx
    Push(c, c.edi);  // 0008CC7B push edi
    c.eax = c.esp + 0x18u;  // 0008CC7C lea eax, [esp+0x18]
    Push(c, c.esi);  // 0008CC80 push esi
    Push(c, c.eax);  // 0008CC81 push eax
    W32(c.esp + 0x6Cu, c.xmm[3].u[0]);  // 0008CC82 movss [esp+0x6C], xmm3
    CallAt(c, 0x0001C3B0, 0x0008CC8D);  // 0008CC88 call 0x0001C3B0
    c.ecx = R32(c.eax);  // 0008CC8D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0008CC8F mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0008CC92 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008CC96 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 0008CC99 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 0008CC9D mov edx, [eax+0x0C]
    Push(c, c.ebx);  // 0008CCA0 push ebx
    c.eax = c.edi + 0x10u;  // 0008CCA1 lea eax, [edi+0x10]
    W32(c.esp + 0x3Cu, c.ecx);  // 0008CCA4 mov [esp+0x3C], ecx
    Push(c, c.eax);  // 0008CCA8 push eax
    c.ecx = c.esi + 0x10u;  // 0008CCA9 lea ecx, [esi+0x10]
    W32(c.esp + 0x44u, c.edx);  // 0008CCAC mov [esp+0x44], edx
    Push(c, c.ecx);  // 0008CCB0 push ecx
    c.edx = c.esp + 0x2Cu;  // 0008CCB1 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0008CCB5 push edx
    CallAt(c, 0x0001C3B0, 0x0008CCBB);  // 0008CCB6 call 0x0001C3B0
    c.ecx = R32(c.eax);  // 0008CCBB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0008CCBD mov edx, [eax+0x04]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x40u)))));  // 0008CCC0 movsx esi, word ptr [esi+0x40]
    W32(c.esp + 0x50u, c.ecx);  // 0008CCC4 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008CCC8 mov ecx, [eax+0x08]
    W32(c.esp + 0x54u, c.edx);  // 0008CCCB mov [esp+0x54], edx
    c.edx = R32(c.eax + 0xCu);  // 0008CCCF mov edx, [eax+0x0C]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x40u)))));  // 0008CCD2 movsx eax, word ptr [edi+0x40]
    c.edi = R32(c.ebp + 0x8u);  // 0008CCD6 mov edi, [ebp+0x08]
    W32(c.esp + 0x58u, c.ecx);  // 0008CCD9 mov [esp+0x58], ecx
    c.ecx = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 0008CCDD movsx ecx, si
    c.eax = c.eax - c.ecx;  // 0008CCE0 sub eax, ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0008CCE2 mov [esp+0x5C], edx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0008CCE6 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp + 0xCu));  // 0008CCEA mulss xmm0, [ebp+0x0C]
    c.esp = c.esp + 0x20u;  // 0008CCEF add esp, 0x20
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0008CCF2 cvttss2si edx, xmm0
    c.edx = c.edx + c.esi;  // 0008CCF6 add edx, esi
    c.ecx = 0x14u;  // 0008CCF8 mov ecx, 0x14
    c.esi = c.esp + 0x20u;  // 0008CCFD lea esi, [esp+0x20]
    W16(c.esp + 0x60u, uint16_t((c.edx & 0xFFFF)));  // 0008CD01 mov word ptr [esp+0x60], dx
    x86_rep_movs(c, kernel::g_base, 4);  // 0008CD06 rep movsd
    c.edi = Pop(c);  // 0008CD08 pop edi
    c.esi = Pop(c);  // 0008CD09 pop esi
    c.ebx = Pop(c);  // 0008CD0A pop ebx
    c.esp = c.ebp;  // 0008CD0B mov esp, ebp
    c.ebp = Pop(c);  // 0008CD0D pop ebp
    return Ret(c);  // 0008CD0E ret
loc_0008CD0F:
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0008CD0F movss xmm0, dword ptr [esi+0x3C]
    LoadSS(c, 2, R32(0x83EB20u));  // 0008CD14 movss xmm2, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0008CD1F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0008CD5E;  // 0008CD23 jp 0x0008CD5E
    LoadSS(c, 0, R32(c.edi + 0x3Cu));  // 0008CD25 movss xmm0, dword ptr [edi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0008CD2D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0008CD5E;  // 0008CD31 jp 0x0008CD5E
    c.eax = R32(c.ebp + 0xCu);  // 0008CD33 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0008CD36 push eax
    c.ecx = c.edi + 0x20u;  // 0008CD37 lea ecx, [edi+0x20]
    Push(c, c.ecx);  // 0008CD3A push ecx
    c.edx = c.esi + 0x20u;  // 0008CD3B lea edx, [esi+0x20]
    Push(c, c.edx);  // 0008CD3E push edx
    c.eax = c.esp + 0x1Cu;  // 0008CD3F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0008CD43 push eax
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 0008CD44 movss [esp+0x6C], xmm2
    CallAt(c, 0x0001C3B0, 0x0008CD4F);  // 0008CD4A call 0x0001C3B0
    LoadSS(c, 3, R32(c.ebp + 0xCu));  // 0008CD4F movss xmm3, dword ptr [ebp+0x0C]
    LoadSS(c, 7, R32(c.ebp + 0x10u));  // 0008CD54 movss xmm7, dword ptr [ebp+0x10]
    goto loc_0008D115;  // 0008CD59 jmp 0x0008D115
loc_0008CD5E:
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0008CD5E movss xmm0, dword ptr [esi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 0008CD66 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0008CE0F;  // 0008CD6A jp 0x0008CE0F
    LoadSS(c, 0, R32(c.edi + 0x3Cu));  // 0008CD70 movss xmm0, dword ptr [edi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0008CD78 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0008CE0F;  // 0008CD7C jp 0x0008CE0F
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 0008CD82 movss xmm0, dword ptr [ebp+0x0C]
    c.eax = c.esi;  // 0008CD87 mov eax, esi
    c.ecx = R32(c.eax);  // 0008CD89 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0008CD8B mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0008CD8E mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008CD92 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 0008CD95 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 0008CD99 mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 0008CD9C mov [esp+0x28], ecx
    c.eax = c.esi + 0x10u;  // 0008CDA0 lea eax, [esi+0x10]
    c.ecx = R32(c.eax);  // 0008CDA3 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0008CDA5 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 0008CDA9 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0008CDAC mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008CDB0 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 0008CDB3 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 0008CDB7 mov edx, [eax+0x0C]
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 0008CDBA mov ax, word ptr [esi+0x40]
    W32(c.esp + 0x38u, c.ecx);  // 0008CDBE mov [esp+0x38], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0008CDC2 movss [esp+0x5C], xmm0
    W32(c.esp + 0x3Cu, c.edx);  // 0008CDC8 mov [esp+0x3C], edx
    W16(c.esp + 0x60u, uint16_t((c.eax & 0xFFFF)));  // 0008CDCC mov word ptr [esp+0x60], ax
    c.ecx = c.edi + 0x20u;  // 0008CDD1 lea ecx, [edi+0x20]
loc_0008CDD4:
    c.edx = R32(c.ecx);  // 0008CDD4 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0008CDD6 mov eax, [ecx+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0008CDD9 mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x8u);  // 0008CDDD mov edx, [ecx+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0008CDE0 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0xCu);  // 0008CDE4 mov eax, [ecx+0x0C]
    c.ecx = c.edi + 0x30u;  // 0008CDE7 lea ecx, [edi+0x30]
    W32(c.esp + 0x48u, c.edx);  // 0008CDEA mov [esp+0x48], edx
    c.edx = R32(c.ecx);  // 0008CDEE mov edx, [ecx]
    W32(c.esp + 0x4Cu, c.eax);  // 0008CDF0 mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0008CDF4 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0008CDF7 mov ecx, [ecx+0x08]
    W32(c.esp + 0x50u, c.edx);  // 0008CDFA mov [esp+0x50], edx
    SetLow16(c.edx, uint32_t(R16(c.edi + 0x42u)));  // 0008CDFE mov dx, word ptr [edi+0x42]
    W32(c.esp + 0x54u, c.eax);  // 0008CE02 mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.ecx);  // 0008CE06 mov [esp+0x58], ecx
    goto loc_0008D1BA;  // 0008CE0A jmp 0x0008D1BA
loc_0008CE0F:
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0008CE0F movss xmm0, dword ptr [esi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0008CE17 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0008CEC0;  // 0008CE1B jp 0x0008CEC0
    LoadSS(c, 0, R32(c.edi + 0x3Cu));  // 0008CE21 movss xmm0, dword ptr [edi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 0008CE29 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0008CEC0;  // 0008CE2D jp 0x0008CEC0
    c.eax = c.edi;  // 0008CE33 mov eax, edi
    c.ecx = R32(c.eax);  // 0008CE35 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0008CE37 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0008CE3A mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008CE3E mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 0008CE41 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 0008CE45 mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 0008CE48 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0008CE4C movss xmm0, dword ptr [ebp+0x10]
    W32(c.esp + 0x2Cu, c.edx);  // 0008CE51 mov [esp+0x2C], edx
    c.eax = c.edi + 0x10u;  // 0008CE55 lea eax, [edi+0x10]
    c.ecx = R32(c.eax);  // 0008CE58 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0008CE5A mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0008CE5D mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008CE61 mov ecx, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 0008CE64 mov [esp+0x38], ecx
    W32(c.esp + 0x34u, c.edx);  // 0008CE68 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 0008CE6C mov edx, [eax+0x0C]
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x40u)));  // 0008CE6F mov ax, word ptr [edi+0x40]
    W32(c.esp + 0x3Cu, c.edx);  // 0008CE73 mov [esp+0x3C], edx
    c.ecx = c.esi + 0x20u;  // 0008CE77 lea ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 0008CE7A mov edx, [ecx]
    W16(c.esp + 0x60u, uint16_t((c.eax & 0xFFFF)));  // 0008CE7C mov word ptr [esp+0x60], ax
    c.eax = R32(c.ecx + 0x4u);  // 0008CE81 mov eax, [ecx+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0008CE84 mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x8u);  // 0008CE88 mov edx, [ecx+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0008CE8B mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0xCu);  // 0008CE8F mov eax, [ecx+0x0C]
    c.ecx = c.esi + 0x30u;  // 0008CE92 lea ecx, [esi+0x30]
    W32(c.esp + 0x48u, c.edx);  // 0008CE95 mov [esp+0x48], edx
    c.edx = R32(c.ecx);  // 0008CE99 mov edx, [ecx]
    W32(c.esp + 0x4Cu, c.eax);  // 0008CE9B mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0008CE9F mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0008CEA2 mov ecx, [ecx+0x08]
    W32(c.esp + 0x50u, c.edx);  // 0008CEA5 mov [esp+0x50], edx
    SetLow16(c.edx, uint32_t(R16(c.esi + 0x42u)));  // 0008CEA9 mov dx, word ptr [esi+0x42]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0008CEAD movss [esp+0x5C], xmm0
    W32(c.esp + 0x54u, c.eax);  // 0008CEB3 mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.ecx);  // 0008CEB7 mov [esp+0x58], ecx
    goto loc_0008D1BA;  // 0008CEBB jmp 0x0008D1BA
loc_0008CEC0:
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 0008CEC0 movss xmm1, dword ptr [ebp+0x0C]
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0008CEC5 movss xmm0, dword ptr [ebp+0x10]
    c.xmm[4] = c.xmm[1];  // 0008CECA movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.edi + 0x3Cu));  // 0008CECD mulss xmm4, [edi+0x3C]
    c.xmm[5] = c.xmm[0];  // 0008CED2 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esi + 0x3Cu));  // 0008CED5 mulss xmm5, [esi+0x3C]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0008CEDA addss xmm4, xmm5
    W32(c.esp + 0x5Cu, c.xmm[4].u[0]);  // 0008CEDE movss [esp+0x5C], xmm4
    LoadSS(c, 4, R32(c.edi + 0x3Cu));  // 0008CEE4 movss xmm4, dword ptr [edi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[2].f[0]));  // 0008CEEC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0008CEF0 jp 0x0008CF3B
        c.eax = c.esi;  // 0008CEF2 mov eax, esi
        c.ecx = R32(c.eax);  // 0008CEF4 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0008CEF6 mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 0008CEF9 mov [esp+0x20], ecx
        c.ecx = R32(c.eax + 0x8u);  // 0008CEFD mov ecx, [eax+0x08]
        W32(c.esp + 0x24u, c.edx);  // 0008CF00 mov [esp+0x24], edx
        c.edx = R32(c.eax + 0xCu);  // 0008CF04 mov edx, [eax+0x0C]
        c.eax = c.esi + 0x10u;  // 0008CF07 lea eax, [esi+0x10]
        W32(c.esp + 0x28u, c.ecx);  // 0008CF0A mov [esp+0x28], ecx
        c.ecx = R32(c.eax);  // 0008CF0E mov ecx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 0008CF10 mov [esp+0x2C], edx
        c.edx = R32(c.eax + 0x4u);  // 0008CF14 mov edx, [eax+0x04]
        W32(c.esp + 0x30u, c.ecx);  // 0008CF17 mov [esp+0x30], ecx
        c.ecx = R32(c.eax + 0x8u);  // 0008CF1B mov ecx, [eax+0x08]
        W32(c.esp + 0x34u, c.edx);  // 0008CF1E mov [esp+0x34], edx
        c.edx = R32(c.eax + 0xCu);  // 0008CF22 mov edx, [eax+0x0C]
        SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 0008CF25 mov ax, word ptr [esi+0x40]
        W32(c.esp + 0x38u, c.ecx);  // 0008CF29 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 0008CF2D mov [esp+0x3C], edx
        W16(c.esp + 0x60u, uint16_t((c.eax & 0xFFFF)));  // 0008CF31 mov word ptr [esp+0x60], ax
        goto loc_0008D05B;  // 0008CF36 jmp 0x0008D05B
    }
    LoadSS(c, 4, R32(c.esi + 0x3Cu));  // 0008CF3B movss xmm4, dword ptr [esi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[2].f[0]));  // 0008CF43 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0008CF47 jp 0x0008CF8D
        c.ecx = c.edi;  // 0008CF49 mov ecx, edi
        c.edx = R32(c.ecx);  // 0008CF4B mov edx, [ecx]
        c.eax = R32(c.ecx + 0x4u);  // 0008CF4D mov eax, [ecx+0x04]
        W32(c.esp + 0x20u, c.edx);  // 0008CF50 mov [esp+0x20], edx
        c.edx = R32(c.ecx + 0x8u);  // 0008CF54 mov edx, [ecx+0x08]
        W32(c.esp + 0x24u, c.eax);  // 0008CF57 mov [esp+0x24], eax
        c.eax = R32(c.ecx + 0xCu);  // 0008CF5B mov eax, [ecx+0x0C]
        c.ecx = c.edi + 0x10u;  // 0008CF5E lea ecx, [edi+0x10]
        W32(c.esp + 0x28u, c.edx);  // 0008CF61 mov [esp+0x28], edx
        c.edx = R32(c.ecx);  // 0008CF65 mov edx, [ecx]
        W32(c.esp + 0x2Cu, c.eax);  // 0008CF67 mov [esp+0x2C], eax
        c.eax = R32(c.ecx + 0x4u);  // 0008CF6B mov eax, [ecx+0x04]
        W32(c.esp + 0x30u, c.edx);  // 0008CF6E mov [esp+0x30], edx
        c.edx = R32(c.ecx + 0x8u);  // 0008CF72 mov edx, [ecx+0x08]
        W32(c.esp + 0x34u, c.eax);  // 0008CF75 mov [esp+0x34], eax
        c.eax = R32(c.ecx + 0xCu);  // 0008CF79 mov eax, [ecx+0x0C]
        SetLow16(c.ecx, uint32_t(R16(c.edi + 0x40u)));  // 0008CF7C mov cx, word ptr [edi+0x40]
        W32(c.esp + 0x38u, c.edx);  // 0008CF80 mov [esp+0x38], edx
        W32(c.esp + 0x3Cu, c.eax);  // 0008CF84 mov [esp+0x3C], eax
        goto loc_0008D056;  // 0008CF88 jmp 0x0008D056
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0x3Cu));  // 0008CF8D mulss xmm0, [edi+0x3C]
    c.xmm[2] = c.xmm[1];  // 0008CF92 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi + 0x3Cu));  // 0008CF95 mulss xmm2, [esi+0x3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008CF9A addss xmm2, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[3].f[0]));  // 0008CFA1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0008CFA5 jp 0x0008CFAF
        W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 0008CFA7 movss [esp+0x0C], xmm3
        goto loc_0008CFC5;  // 0008CFAD jmp 0x0008CFC5
    }
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x3Cu));  // 0008CFAF mulss xmm1, [esi+0x3C]
    c.xmm[2] = c.xmm[1];  // 0008CFB4 movaps xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008CFB7 addss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 0008CFBB divss xmm1, xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0008CFBF movss [esp+0x0C], xmm1
loc_0008CFC5:
    c.ebx = R32(c.esp + 0xCu);  // 0008CFC5 mov ebx, [esp+0x0C]
    Push(c, c.ebx);  // 0008CFC9 push ebx
    Push(c, c.edi);  // 0008CFCA push edi
    c.edx = c.esp + 0x18u;  // 0008CFCB lea edx, [esp+0x18]
    Push(c, c.esi);  // 0008CFCF push esi
    Push(c, c.edx);  // 0008CFD0 push edx
    CallAt(c, 0x0001C3B0, 0x0008CFD6);  // 0008CFD1 call 0x0001C3B0
    c.ecx = R32(c.eax);  // 0008CFD6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0008CFD8 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0008CFDB mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008CFDF mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 0008CFE2 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 0008CFE6 mov edx, [eax+0x0C]
    Push(c, c.ebx);  // 0008CFE9 push ebx
    c.eax = c.edi + 0x10u;  // 0008CFEA lea eax, [edi+0x10]
    W32(c.esp + 0x3Cu, c.ecx);  // 0008CFED mov [esp+0x3C], ecx
    Push(c, c.eax);  // 0008CFF1 push eax
    c.ecx = c.esi + 0x10u;  // 0008CFF2 lea ecx, [esi+0x10]
    W32(c.esp + 0x44u, c.edx);  // 0008CFF5 mov [esp+0x44], edx
    Push(c, c.ecx);  // 0008CFF9 push ecx
    c.edx = c.esp + 0x2Cu;  // 0008CFFA lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0008CFFE push edx
    CallAt(c, 0x0001C3B0, 0x0008D004);  // 0008CFFF call 0x0001C3B0
    c.ecx = R32(c.eax);  // 0008D004 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0008D006 mov edx, [eax+0x04]
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 0008D009 movss xmm1, dword ptr [ebp+0x0C]
    LoadSS(c, 2, R32(0x83EB20u));  // 0008D00E movss xmm2, dword ptr [0x0083EB20]
    c.xmm[3] = X86Xmm{};  // 0008D016 xorps xmm3, xmm3
    W32(c.esp + 0x50u, c.ecx);  // 0008D019 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008D01D mov ecx, [eax+0x08]
    W32(c.esp + 0x54u, c.edx);  // 0008D020 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0xCu);  // 0008D024 mov edx, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 0008D027 mov [esp+0x58], ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x40u)))));  // 0008D02B movsx ecx, word ptr [edi+0x40]
    c.eax = 0u;  // 0008D02F xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 0008D031 mov ax, word ptr [esi+0x40]
    W32(c.esp + 0x5Cu, c.edx);  // 0008D035 mov [esp+0x5C], edx
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0008D039 movsx edx, ax
    c.ecx = c.ecx - c.edx;  // 0008D03C sub ecx, edx
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0008D03E cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0008D042 mulss xmm0, [esp+0x2C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0008D048 cvttss2si ecx, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0008D04C movss xmm0, dword ptr [ebp+0x10]
    c.esp = c.esp + 0x20u;  // 0008D051 add esp, 0x20
    c.ecx = c.ecx + c.eax;  // 0008D054 add ecx, eax
loc_0008D056:
    W16(c.esp + 0x60u, uint16_t((c.ecx & 0xFFFF)));  // 0008D056 mov word ptr [esp+0x60], cx
loc_0008D05B:
    LoadSS(c, 4, R32(c.edi + 0x3Cu));  // 0008D05B movss xmm4, dword ptr [edi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 0008D063 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0008D067 jp 0x0008D0BC
        c.edi = R32(c.ebp + 0x8u);  // 0008D069 mov edi, [ebp+0x08]
        c.edx = c.esi + 0x20u;  // 0008D06C lea edx, [esi+0x20]
        c.eax = R32(c.edx);  // 0008D06F mov eax, [edx]
        c.ecx = R32(c.edx + 0x4u);  // 0008D071 mov ecx, [edx+0x04]
        W32(c.esp + 0x40u, c.eax);  // 0008D074 mov [esp+0x40], eax
        c.eax = R32(c.edx + 0x8u);  // 0008D078 mov eax, [edx+0x08]
        W32(c.esp + 0x44u, c.ecx);  // 0008D07B mov [esp+0x44], ecx
        c.ecx = R32(c.edx + 0xCu);  // 0008D07F mov ecx, [edx+0x0C]
        c.edx = c.esi + 0x30u;  // 0008D082 lea edx, [esi+0x30]
        W32(c.esp + 0x48u, c.eax);  // 0008D085 mov [esp+0x48], eax
        c.eax = R32(c.edx);  // 0008D089 mov eax, [edx]
        W32(c.esp + 0x4Cu, c.ecx);  // 0008D08B mov [esp+0x4C], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0008D08F mov ecx, [edx+0x04]
        c.edx = R32(c.edx + 0x8u);  // 0008D092 mov edx, [edx+0x08]
        W32(c.esp + 0x50u, c.eax);  // 0008D095 mov [esp+0x50], eax
        SetLow16(c.eax, uint32_t(R16(c.esi + 0x42u)));  // 0008D099 mov ax, word ptr [esi+0x42]
        W32(c.esp + 0x54u, c.ecx);  // 0008D09D mov [esp+0x54], ecx
        c.ecx = 0x14u;  // 0008D0A1 mov ecx, 0x14
        c.esi = c.esp + 0x20u;  // 0008D0A6 lea esi, [esp+0x20]
        W32(c.esp + 0x58u, c.edx);  // 0008D0AA mov [esp+0x58], edx
        W16(c.esp + 0x62u, uint16_t((c.eax & 0xFFFF)));  // 0008D0AE mov word ptr [esp+0x62], ax
        x86_rep_movs(c, kernel::g_base, 4);  // 0008D0B3 rep movsd
        c.edi = Pop(c);  // 0008D0B5 pop edi
        c.esi = Pop(c);  // 0008D0B6 pop esi
        c.ebx = Pop(c);  // 0008D0B7 pop ebx
        c.esp = c.ebp;  // 0008D0B8 mov esp, ebp
        c.ebp = Pop(c);  // 0008D0BA pop ebp
        return Ret(c);  // 0008D0BB ret
    }
    LoadSS(c, 4, R32(c.esi + 0x3Cu));  // 0008D0BC movss xmm4, dword ptr [esi+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 0008D0C4 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.edi + 0x20u;  // 0008D0C8 lea ecx, [edi+0x20]
    if (!EvenParity(ua & ub)) goto loc_0008CDD4;  // 0008D0CB jnp 0x0008CDD4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0x3Cu));  // 0008D0D1 mulss xmm0, [edi+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0008D0D6 mulss xmm1, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0008D0DA addss xmm0, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0008D0DE divss xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 0008D0E2 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0008D0E5 subss xmm0, xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0008D0E9 movss [esp+0x0C], xmm0
    c.eax = R32(c.esp + 0xCu);  // 0008D0EF mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0008D0F3 push eax
    Push(c, c.ecx);  // 0008D0F4 push ecx
    c.edx = c.esi + 0x20u;  // 0008D0F5 lea edx, [esi+0x20]
    Push(c, c.edx);  // 0008D0F8 push edx
    c.eax = c.esp + 0x1Cu;  // 0008D0F9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0008D0FD push eax
    CallAt(c, 0x0001C3B0, 0x0008D103);  // 0008D0FE call 0x0001C3B0
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 0008D103 movss xmm3, dword ptr [esp+0x1C]
    LoadSS(c, 7, R32(0x83EB20u));  // 0008D109 movss xmm7, dword ptr [0x0083EB20]
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[3].f[0];  // 0008D111 subss xmm7, xmm3
loc_0008D115:
    c.ecx = R32(c.eax);  // 0008D115 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0008D117 mov edx, [eax+0x04]
    LoadSS(c, 0, R32(c.esi + 0x30u));  // 0008D11A movss xmm0, dword ptr [esi+0x30]
    LoadSS(c, 1, R32(c.esi + 0x34u));  // 0008D11F movss xmm1, dword ptr [esi+0x34]
    LoadSS(c, 4, R32(c.edi + 0x30u));  // 0008D124 movss xmm4, dword ptr [edi+0x30]
    LoadSS(c, 5, R32(c.edi + 0x34u));  // 0008D129 movss xmm5, dword ptr [edi+0x34]
    LoadSS(c, 2, R32(c.esi + 0x38u));  // 0008D12E movss xmm2, dword ptr [esi+0x38]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x42u)))));  // 0008D133 movsx esi, word ptr [esi+0x42]
    LoadSS(c, 6, R32(c.edi + 0x38u));  // 0008D137 movss xmm6, dword ptr [edi+0x38]
    W32(c.esp + 0x50u, c.ecx);  // 0008D13C mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008D140 mov ecx, [eax+0x08]
    W32(c.esp + 0x54u, c.edx);  // 0008D143 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0xCu);  // 0008D147 mov edx, [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0008D14A mulss xmm0, xmm7
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0008D14E mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0008D152 addss xmm0, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 0008D156 mulss xmm5, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 0008D15A mulss xmm1, xmm7
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0008D15E movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 0008D164 mov eax, [esp+0x20]
    W32(c.esp + 0x58u, c.ecx);  // 0008D168 mov [esp+0x58], ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0008D16C addss xmm1, xmm5
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0008D170 movss [esp+0x24], xmm1
    c.ecx = R32(c.esp + 0x24u);  // 0008D176 mov ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.eax);  // 0008D17A mov [esp+0x60], eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x42u)))));  // 0008D17E movsx eax, word ptr [edi+0x42]
    W32(c.esp + 0x64u, c.ecx);  // 0008D182 mov [esp+0x64], ecx
    c.ecx = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 0008D186 movsx ecx, si
    W32(c.esp + 0x5Cu, c.edx);  // 0008D189 mov [esp+0x5C], edx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0008D18D mulss xmm2, xmm7
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 0008D191 mulss xmm6, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008D195 addss xmm2, xmm6
    c.eax = c.eax - c.ecx;  // 0008D199 sub eax, ecx
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0008D19B movss [esp+0x28], xmm2
    c.edx = R32(c.esp + 0x28u);  // 0008D1A1 mov edx, [esp+0x28]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0008D1A5 cvtsi2ss xmm0, eax
    W32(c.esp + 0x68u, c.edx);  // 0008D1A9 mov [esp+0x68], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0008D1AD mulss xmm0, xmm3
    c.esp = c.esp + 0x10u;  // 0008D1B1 add esp, 0x10
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0008D1B4 cvttss2si edx, xmm0
    c.edx = c.edx + c.esi;  // 0008D1B8 add edx, esi
loc_0008D1BA:
    c.edi = R32(c.ebp + 0x8u);  // 0008D1BA mov edi, [ebp+0x08]
    c.ecx = 0x14u;  // 0008D1BD mov ecx, 0x14
    c.esi = c.esp + 0x20u;  // 0008D1C2 lea esi, [esp+0x20]
    W16(c.esp + 0x62u, uint16_t((c.edx & 0xFFFF)));  // 0008D1C6 mov word ptr [esp+0x62], dx
    x86_rep_movs(c, kernel::g_base, 4);  // 0008D1CB rep movsd
    c.edi = Pop(c);  // 0008D1CD pop edi
    c.esi = Pop(c);  // 0008D1CE pop esi
    c.ebx = Pop(c);  // 0008D1CF pop ebx
    c.esp = c.ebp;  // 0008D1D0 mov esp, ebp
    c.ebp = Pop(c);  // 0008D1D2 pop ebp
    return Ret(c);  // 0008D1D3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0008CC40) { decomp::NAL_Packed16EntropyIKSpin_Lerp(ctx); }
