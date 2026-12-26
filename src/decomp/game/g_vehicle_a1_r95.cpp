// game / g_vehicle, agent 1 round 95: a vehicle type read
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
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

// G_LoadVehicleInfo (0024DF70): (the name, the text) a vehicle type read: a slot allocated and cleared, its name copied, the text's fields read by the table 0x8DAED0, speeds turned into units a second and the missing values set to their defaults
void G_LoadVehicleInfo(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 0024DF70 sub esp, 0x80
    Push(c, c.ebx);  // 0024DF76 push ebx
    c.ebx = R32(c.esp + 0x88u);  // 0024DF77 mov ebx, [esp+0x88]
    c.eax = c.ebx;  // 0024DF7E mov eax, ebx
    Push(c, c.esi);  // 0024DF80 push esi
    c.edx = c.eax + 0x1u;  // 0024DF81 lea edx, [eax+0x01]
loc_0024DF84:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0024DF84 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0024DF86 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0024DF84;  // 0024DF89 jnz 0x0024DF84
    c.eax = c.eax - c.edx;  // 0024DF8B sub eax, edx
    if (c.eax > 0x20u) {  // 0024DF90 jbe 0x0024DFA5
        Push(c, c.ebx);  // 0024DF92 push ebx
        c.eax = c.esp + 0xCu;  // 0024DF93 lea eax, [esp+0x0C]
        Push(c, 0x83A040u);  // 0024DF97 push 0x83A040
        Push(c, c.eax);  // 0024DF9C push eax
        CallAt(c, 0x001EE901, 0x0024DFA2);  // 0024DF9D call 0x001EE901
        c.esp = c.esp + 0xCu;  // 0024DFA2 add esp, 0x0C
    }
    Push(c, c.edi);  // 0024DFA5 push edi
    Push(c, 0x1D0u);  // 0024DFA6 push 0x1D0
    Push(c, 0x10u);  // 0024DFAB push 0x10
    CallAt(c, 0x00042C50, 0x0024DFB2);  // 0024DFAD call 0x00042C50
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(0x95E228u)))));  // 0024DFB2 movsx ecx, word ptr [0x0095E228]
    c.esi = c.eax;  // 0024DFB9 mov esi, eax
    W32(c.ecx * 4 + 0x950A28u, c.esi);  // 0024DFBB mov [ecx*4+0x950A28], esi
    c.eax = 0u;  // 0024DFC2 xor eax, eax
    c.esp = c.esp + 0x8u;  // 0024DFC4 add esp, 0x08
    c.ecx = 0x74u;  // 0024DFC7 mov ecx, 0x74
    c.edi = c.esi;  // 0024DFCC mov edi, esi
    x86_rep_stos(c, kernel::g_base, 4);  // 0024DFCE rep stosd
    c.edx = c.esi;  // 0024DFD0 mov edx, esi
    c.eax = c.ebx;  // 0024DFD2 mov eax, ebx
    c.edx = c.edx - c.ebx;  // 0024DFD4 sub edx, ebx
    c.edi = Pop(c);  // 0024DFD6 pop edi
loc_0024DFD7:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0024DFD7 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 0024DFD9 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 0024DFDC inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0024DFD7;  // 0024DFDF jnz 0x0024DFD7
    c.edx = R32(c.esp + 0x90u);  // 0024DFE1 mov edx, [esp+0x90]
    Push(c, 0x248830u);  // 0024DFE8 push 0x248830
    Push(c, 0x249FD0u);  // 0024DFED push 0x249FD0
    Push(c, 0x9u);  // 0024DFF2 push 0x09
    Push(c, c.edx);  // 0024DFF4 push edx
    Push(c, 0x25u);  // 0024DFF5 push 0x25
    Push(c, c.esi);  // 0024DFF7 push esi
    c.edx = 0x8DAED0u;  // 0024DFF8 mov edx, 0x8DAED0
    CallAt(c, 0x002B8DC0, 0x0024E002);  // 0024DFFD call 0x002B8DC0
    c.esp = c.esp + 0x18u;  // 0024E002 add esp, 0x18
    if (c.eax != 0) {  // 0024E007 jz 0x0024E12B
        LoadSS(c, 1, R32(c.esi + 0x48u));  // 0024E00D movss xmm1, dword ptr [esi+0x48]
        LoadSS(c, 0, R32(0x83EE64u));  // 0024E012 movss xmm0, dword ptr [0x0083EE64]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0024E01A mulss xmm1, xmm0
        W32(c.esi + 0x48u, c.xmm[1].u[0]);  // 0024E01E movss [esi+0x48], xmm1
        LoadSS(c, 1, R32(c.esi + 0x60u));  // 0024E023 movss xmm1, dword ptr [esi+0x60]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0024E028 mulss xmm1, xmm0
        W32(c.esi + 0x60u, c.xmm[1].u[0]);  // 0024E02C movss [esi+0x60], xmm1
        LoadSS(c, 1, R32(c.esi + 0x44u));  // 0024E031 movss xmm1, dword ptr [esi+0x44]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0024E036 mulss xmm1, xmm0
        W32(c.esi + 0x44u, c.xmm[1].u[0]);  // 0024E03A movss [esi+0x44], xmm1
        LoadSS(c, 1, R32(c.esi + 0x194u));  // 0024E03F movss xmm1, dword ptr [esi+0x194]
        c.eax = 0u;  // 0024E047 xor eax, eax
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0024E049 mulss xmm1, xmm0
        W32(c.esi + 0x194u, c.xmm[1].u[0]);  // 0024E04D movss [esi+0x194], xmm1
        W32(c.esi + 0x18Cu, c.eax);  // 0024E055 mov [esi+0x18C], eax
        W16(c.esi + 0x190u, uint16_t((c.eax & 0xFFFF)));  // 0024E05B mov word ptr [esi+0x190], ax
        c.eax = R32(c.esi + 0x74u);  // 0024E062 mov eax, [esi+0x74]
        if (c.eax == 0) {  // 0024E067 jnz 0x0024E070
            W32(c.esi + 0x74u, 0x5DCu);  // 0024E069 mov dword ptr [esi+0x74], 0x5DC
        }
        LoadSS(c, 0, R32(c.esi + 0x68u));  // 0024E070 movss xmm0, dword ptr [esi+0x68]
        c.xmm[1] = X86Xmm{};  // 0024E075 xorps xmm1, xmm1
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0024E07B lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0024E07F jp 0x0024E08E
            LoadSS(c, 0, R32(0x83EF00u));  // 0024E081 movss xmm0, dword ptr [0x0083EF00]
            W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 0024E089 movss [esi+0x68], xmm0
        }
        LoadSS(c, 0, R32(c.esi + 0x70u));  // 0024E08E movss xmm0, dword ptr [esi+0x70]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0024E096 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0024E09A jp 0x0024E0A9
            LoadSS(c, 0, R32(0x83ED04u));  // 0024E09C movss xmm0, dword ptr [0x0083ED04]
            W32(c.esi + 0x70u, c.xmm[0].u[0]);  // 0024E0A4 movss [esi+0x70], xmm0
        }
        LoadSS(c, 0, R32(c.esi + 0x68u));  // 0024E0A9 movss xmm0, dword ptr [esi+0x68]
        if (c.xmm[0].f[0] > F(0x83EB90u)) {  // 0024E0B5 jbe 0x0024E0CF
            Push(c, 0x64u);  // 0024E0B7 push 0x64
            Push(c, c.ebx);  // 0024E0B9 push ebx
            c.ecx = c.esp + 0x10u;  // 0024E0BA lea ecx, [esp+0x10]
            Push(c, 0x83A018u);  // 0024E0BE push 0x83A018
            Push(c, c.ecx);  // 0024E0C3 push ecx
            CallAt(c, 0x001EE901, 0x0024E0C9);  // 0024E0C4 call 0x001EE901
            c.xmm[1] = X86Xmm{};  // 0024E0C9 xorps xmm1, xmm1
            c.esp = c.esp + 0x10u;  // 0024E0CC add esp, 0x10
        }
        LoadSS(c, 0, R32(c.esi + 0x6Cu));  // 0024E0CF movss xmm0, dword ptr [esi+0x6C]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0024E0D7 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0024E0DB jp 0x0024E0EA
            LoadSS(c, 0, R32(0x83EBF0u));  // 0024E0DD movss xmm0, dword ptr [0x0083EBF0]
            W32(c.esi + 0x6Cu, c.xmm[0].u[0]);  // 0024E0E5 movss [esi+0x6C], xmm0
        }
        c.edx = R32(c.esi + 0x68u);  // 0024E0EA mov edx, [esi+0x68]
        c.ecx = R32(c.esi + 0x6Cu);  // 0024E0ED mov ecx, [esi+0x6C]
        W16(0x95E228u, uint16_t(uint32_t(R16(0x95E228u)) + 1u));  // 0024E0F0 inc word ptr [0x0095E228]
        c.xmm[0] = c.xmm[1];  // 0024E0F7 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x68u);  // 0024E0FA subss xmm0, [esi+0x68]
        c.eax = c.edx;  // 0024E0FF mov eax, edx
        W32(c.esi + 0x1A0u, c.xmm[0].u[0]);  // 0024E101 movss [esi+0x1A0], xmm0
        W32(c.esi + 0x1A4u, c.xmm[0].u[0]);  // 0024E109 movss [esi+0x1A4], xmm0
        W32(c.esi + 0x1A8u, c.xmm[1].u[0]);  // 0024E111 movss [esi+0x1A8], xmm1
        W32(c.esi + 0x1B0u, c.edx);  // 0024E119 mov [esi+0x1B0], edx
        W32(c.esi + 0x1B4u, c.eax);  // 0024E11F mov [esi+0x1B4], eax
        W32(c.esi + 0x1B8u, c.ecx);  // 0024E125 mov [esi+0x1B8], ecx
    }
    c.esi = Pop(c);  // 0024E12B pop esi
    c.ebx = Pop(c);  // 0024E12C pop ebx
    c.esp = c.esp + 0x80u;  // 0024E12D add esp, 0x80
    return Ret(c);  // 0024E133 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0024DF70) { decomp::G_LoadVehicleInfo(ctx); }
