// game / bg_pmove, agent 1 round 94: the prone check and the stances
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
// packed SSE: a op= b lane by lane
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// BG_CheckProne (002DCC60): (the client, the origin, the size, the height, the yaw, the outs, the trace functions and flags on the stack; ecx whether the player is already prone) whether a prone body fits: the box traced at the place, the legs traced back along the yaw and down to the ground, the slope's pitches and their difference checked, and the debug lines drawn when asked for
void BG_CheckProne(X86Context& c) {
    bool f_2DCCBB = false;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002DCC60 push ebp
    c.ebp = c.esp;  // 002DCC61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DCC63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xE4u;  // 002DCC66 sub esp, 0xE4
    c.xmm[1] = X86Xmm{};  // 002DCC6C xorps xmm1, xmm1
    LoadSS(c, 2, R32(c.ebp + 0x10u));  // 002DCC6F movss xmm2, dword ptr [ebp+0x10]
    c.eax = R32(c.ebp + 0x38u);  // 002DCC74 mov eax, [ebp+0x38]
    Push(c, c.ebx);  // 002DCC77 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 002DCC78 mov ebx, [ebp+0x0C]
    LoadSS(c, 4, R32(c.ebx));  // 002DCC7B movss xmm4, dword ptr [ebx]
    c.xmm[0] = c.xmm[1];  // 002DCC7F movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002DCC82 subss xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 002DCC86 movaps xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.ebx + 0x4u));  // 002DCC89 addss xmm3, [ebx+0x04]
    W32(c.esp + 0x6Cu, c.xmm[3].u[0]);  // 002DCC8E movss [esp+0x6C], xmm3
    LoadSS(c, 3, R32(c.ebx + 0x8u));  // 002DCC94 movss xmm3, dword ptr [ebx+0x08]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002DCC99 addss xmm3, xmm1
    W32(c.esp + 0x70u, c.xmm[3].u[0]);  // 002DCC9D movss [esp+0x70], xmm3
    LoadSS(c, 3, R32(c.ebx));  // 002DCCA3 movss xmm3, dword ptr [ebx]
    Push(c, c.esi);  // 002DCCA7 push esi
    c.esi = 0u;  // 002DCCA8 xor esi, esi
    f_2DCCBB = c.eax != 0;  // 002DCCAA neg eax (the flags 002DCCBB uses)
    c.eax = 0u - c.eax;  // 002DCCAA neg eax
    ua = c.eax;
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002DCCAC addss xmm3, xmm2
    W32(c.esp + 0x7Cu, c.xmm[3].u[0]);  // 002DCCB0 movss [esp+0x7C], xmm3
    LoadSS(c, 3, R32(c.ebx + 0x4u));  // 002DCCB6 movss xmm3, dword ptr [ebx+0x04]
    c.eax = c.eax - c.eax - ((f_2DCCBB) ? 1u : 0u);  // 002DCCBB sbb eax, eax
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002DCCBD addss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002DCCC1 addss xmm3, xmm2
    c.eax = c.eax & 0xFF00FFE0u;  // 002DCCC5 and eax, 0xFF00FFE0
    W32(c.esp + 0x6Cu, c.xmm[4].u[0]);  // 002DCCCA movss [esp+0x6C], xmm4
    LoadSS(c, 4, R32(c.ebx + 0x8u));  // 002DCCD0 movss xmm4, dword ptr [ebx+0x08]
    W32(c.esp + 0x80u, c.xmm[3].u[0]);  // 002DCCD5 movss [esp+0x80], xmm3
    LoadSS(c, 3, R32(c.ebp + 0x14u));  // 002DCCDE movss xmm3, dword ptr [ebp+0x14]
    c.eax = c.eax + 0x1810031u;  // 002DCCE3 add eax, 0x1810031
    ua = c.ecx; ub = c.esi;
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002DCCEA addss xmm4, xmm3
    Push(c, c.edi);  // 002DCCEE push edi
    W32(c.esp + 0xD0u, c.esi);  // 002DCCEF mov [esp+0xD0], esi
    W32(c.esp + 0xD4u, c.esi);  // 002DCCF6 mov [esp+0xD4], esi
    W32(c.esp + 0x90u, c.esi);  // 002DCCFD mov [esp+0x90], esi
    W32(c.esp + 0x88u, c.xmm[4].u[0]);  // 002DCD04 movss [esp+0x88], xmm4
    W32(c.esp + 0x5Cu, c.eax);  // 002DCD0D mov [esp+0x5C], eax
    if (ua == ub) {  // 002DCD11 jnz 0x002DCDCE
        Push(c, c.eax);  // 002DCD17 push eax
        c.eax = R32(c.ebp + 0x8u);  // 002DCD18 mov eax, [ebp+0x08]
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 002DCD1B movss [esp+0x74], xmm0
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 002DCD21 movss [esp+0x78], xmm0
        LoadSS(c, 0, R32(c.ebx));  // 002DCD27 movss xmm0, dword ptr [ebx]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002DCD2B movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x4u));  // 002DCD31 movss xmm0, dword ptr [ebx+0x04]
        Push(c, c.eax);  // 002DCD36 push eax
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DCD37 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002DCD3D movss xmm0, dword ptr [ebx+0x08]
        c.ecx = c.esp + 0x28u;  // 002DCD42 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 002DCD46 push ecx
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DCD47 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.ebx));  // 002DCD4D movss xmm0, dword ptr [ebx]
        c.edx = c.esp + 0x8Cu;  // 002DCD51 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 002DCD58 push edx
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DCD59 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x4u));  // 002DCD5F movss xmm0, dword ptr [ebx+0x04]
        c.eax = c.esp + 0x80u;  // 002DCD64 lea eax, [esp+0x80]
        Push(c, c.eax);  // 002DCD6B push eax
        c.ecx = c.esp + 0x24u;  // 002DCD6C lea ecx, [esp+0x24]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002DCD70 movss [esp+0x38], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002DCD76 movss xmm0, dword ptr [ebx+0x08]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 002DCD7B addss xmm0, [0x0083EB98]
        Push(c, c.ecx);  // 002DCD83 push ecx
        c.edx = c.esp + 0xB8u;  // 002DCD84 lea edx, [esp+0xB8]
        Push(c, c.edx);  // 002DCD8B push edx
        W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 002DCD8C movss [esp+0x94], xmm1
        W32(c.esp + 0x9Cu, c.xmm[2].u[0]);  // 002DCD95 movss [esp+0x9C], xmm2
        W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 002DCD9E movss [esp+0xA0], xmm2
        W32(c.esp + 0xA4u, c.xmm[3].u[0]);  // 002DCDA7 movss [esp+0xA4], xmm3
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DCDB0 movss [esp+0x44], xmm0
        CallAt(c, R32(c.ebp + 0x34u), 0x002DCDB9);  // 002DCDB6 call [ebp+0x34]
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xF8u)));  // 002DCDB9 mov al, byte ptr [esp+0xF8]
        c.esp = c.esp + 0x1Cu;  // 002DCDC0 add esp, 0x1C
        if ((c.eax & 0xFF) != 0) goto loc_002DCF6B;  // 002DCDC5 jnz 0x002DCF6B
        c.xmm[1] = X86Xmm{};  // 002DCDCB xorps xmm1, xmm1
    }
    if (R32(c.ebp + 0x28u) != c.esi) {  // 002DCDD1 jz 0x002DCDE8
        c.eax = R32(c.ebp + 0x2Cu);  // 002DCDD3 mov eax, [ebp+0x2C]
        LoadSS(c, 0, R32(0x83ED28u));  // 002DCDD6 movss xmm0, dword ptr [0x0083ED28]
        if (c.xmm[0].f[0] > F(c.eax + 0x8u)) goto loc_002DCF6B;  // 002DCDE2 jnbe 0x002DCF6B
    }
    LoadSS(c, 0, R32(0x83F0ACu));  // 002DCDE8 movss xmm0, dword ptr [0x0083F0AC]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 002DCDF0 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 002DCDF6 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 002DCDFC movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x83ECD0u));  // 002DCE02 movss xmm0, dword ptr [0x0083ECD0]
    c.ecx = c.esp + 0x60u;  // 002DCE0A lea ecx, [esp+0x60]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 002DCE0E movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 002DCE17 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 002DCE20 movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x18u));  // 002DCE29 movss xmm0, dword ptr [ebp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB60u);  // 002DCE2E subss xmm0, [0x0083EB60]
    Push(c, c.ecx);  // 002DCE36 push ecx
    c.edx = c.esp + 0x24u;  // 002DCE37 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002DCE3B push edx
    c.esi = c.esp + 0x58u;  // 002DCE3C lea esi, [esp+0x58]
    c.edi = c.esp + 0x4Cu;  // 002DCE40 lea edi, [esp+0x4C]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002DCE44 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DCE4A movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002DCE50 movss [esp+0x30], xmm1
    CallAt(c, 0x002A2AF0, 0x002DCE5B);  // 002DCE56 call 0x002A2AF0
    LoadSS(c, 4, R32(0x83ECD0u));  // 002DCE5B movss xmm4, dword ptr [0x0083ECD0]
    c.eax = R32(c.esp + 0x64u);  // 002DCE63 mov eax, [esp+0x64]
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 002DCE67 movss xmm0, dword ptr [ebp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 002DCE6C mov ecx, [ebp+0x08]
    LoadSS(c, 2, R32(c.ebx));  // 002DCE6F movss xmm2, dword ptr [ebx]
    LoadSS(c, 3, R32(c.ebx + 0x4u));  // 002DCE73 movss xmm3, dword ptr [ebx+0x04]
    Push(c, c.eax);  // 002DCE78 push eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002DCE79 subss xmm0, xmm4
    Push(c, c.ecx);  // 002DCE7D push ecx
    c.xmm[1] = c.xmm[0];  // 002DCE7E movaps xmm1, xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002DCE81 movss xmm0, dword ptr [ebx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DCE86 addss xmm0, xmm1
    W32(c.esp + 0xA8u, c.xmm[1].u[0]);  // 002DCE8A movss [esp+0xA8], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x3Cu));  // 002DCE93 movss xmm1, dword ptr [ebp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002DCE98 subss xmm1, xmm4
    c.edx = c.esp + 0x30u;  // 002DCE9C lea edx, [esp+0x30]
    Push(c, c.edx);  // 002DCEA0 push edx
    c.eax = c.esp + 0x94u;  // 002DCEA1 lea eax, [esp+0x94]
    Push(c, c.eax);  // 002DCEA8 push eax
    c.xmm[4] = c.xmm[1];  // 002DCEA9 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x78u));  // 002DCEAC mulss xmm4, [esp+0x78]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002DCEB2 addss xmm4, xmm2
    c.ecx = c.esp + 0x88u;  // 002DCEB6 lea ecx, [esp+0x88]
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002DCEBD movss [esp+0x28], xmm2
    Push(c, c.ecx);  // 002DCEC3 push ecx
    c.xmm[2] = c.xmm[1];  // 002DCEC4 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x80u));  // 002DCEC7 mulss xmm2, [esp+0x80]
    c.edx = c.esp + 0x2Cu;  // 002DCED0 lea edx, [esp+0x2C]
    W32(c.esp + 0x108u, c.xmm[1].u[0]);  // 002DCED4 movss [esp+0x108], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x84u));  // 002DCEDD mulss xmm1, [esp+0x84]
    Push(c, c.edx);  // 002DCEE6 push edx
    c.eax = c.esp + 0xC0u;  // 002DCEE7 lea eax, [esp+0xC0]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002DCEEE addss xmm2, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002DCEF2 addss xmm1, xmm0
    Push(c, c.eax);  // 002DCEF6 push eax
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 002DCEF7 movss [esp+0x38], xmm3
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002DCEFD movss [esp+0x3C], xmm0
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 002DCF03 movss [esp+0x44], xmm4
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 002DCF09 movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 002DCF0F movss [esp+0x4C], xmm1
    CallAt(c, R32(c.ebp + 0x30u), 0x002DCF18);  // 002DCF15 call [ebp+0x30]
    LoadSS(c, 1, R32(c.esp + 0xE4u));  // 002DCF18 movss xmm1, dword ptr [esp+0xE4]
    LoadSS(c, 0, R32(0x83EB20u));  // 002DCF21 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x24u;  // 002DCF29 add esp, 0x24
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002DD1CE;  // 002DCF2F jbe 0x002DD1CE
    c.eax = R32(c.ebp + 0x28u);  // 002DCF35 mov eax, [ebp+0x28]
    ua = c.eax;
    c.eax = R32(0x950BCCu);  // 002DCF3A mov eax, [0x00950BCC]
    if (ua != 0) goto loc_002DCF74;  // 002DCF3F jnz 0x002DCF74
    if (c.eax == 0) goto loc_002DCF6B;  // 002DCF43 jz 0x002DCF6B
    c.ecx = R32(0x9509A4u);  // 002DCF45 mov ecx, [0x009509A4]
    Push(c, 0x0u);  // 002DCF4B push 0x00
    Push(c, 0x1u);  // 002DCF4D push 0x01
    Push(c, 0x1u);  // 002DCF4F push 0x01
    Push(c, c.ecx);  // 002DCF51 push ecx
    c.edx = c.esp + 0x20u;  // 002DCF52 lea edx, [esp+0x20]
    Push(c, 0x82EADCu);  // 002DCF56 push 0x82EADC
    Push(c, c.edx);  // 002DCF5B push edx
    c.eax = c.esp + 0xB8u;  // 002DCF5C lea eax, [esp+0xB8]
    CallAt(c, 0x002B2F20, 0x002DCF68);  // 002DCF63 call 0x002B2F20
    c.esp = c.esp + 0x18u;  // 002DCF68 add esp, 0x18
loc_002DCF6B:
    c.eax = 0u;  // 002DCF6B xor eax, eax
    c.edi = Pop(c);  // 002DCF6D pop edi
    c.esi = Pop(c);  // 002DCF6E pop esi
    c.ebx = Pop(c);  // 002DCF6F pop ebx
    c.esp = c.ebp;  // 002DCF70 mov esp, ebp
    c.ebp = Pop(c);  // 002DCF72 pop ebp
    return Ret(c);  // 002DCF73 ret
loc_002DCF74:
    LoadSS(c, 0, R32(c.esp + 0xECu));  // 002DCF74 movss xmm0, dword ptr [esp+0xEC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DCF7D mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECD0u));  // 002DCF81 addss xmm0, [0x0083ECD0]
    LoadSS(c, 1, R32(c.ebp + 0x10u));  // 002DCF89 movss xmm1, dword ptr [ebp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EBA8u));  // 002DCF8E addss xmm1, [0x0083EBA8]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x90u, 0x1u);  // 002DCF99 mov dword ptr [esp+0x90], 0x01
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 002DCFA4 movss [esp+0x94], xmm0
    if (fa > fb) {  // 002DCFAD jbe 0x002DCFE1
        if (c.eax == 0) goto loc_002DCF6B;  // 002DCFB1 jz 0x002DCF6B
        c.eax = R32(0x9509A4u);  // 002DCFB3 mov eax, [0x009509A4]
        Push(c, 0x0u);  // 002DCFB8 push 0x00
        Push(c, 0x1u);  // 002DCFBA push 0x01
        Push(c, 0x1u);  // 002DCFBC push 0x01
        Push(c, c.eax);  // 002DCFBE push eax
        c.ecx = c.esp + 0x20u;  // 002DCFBF lea ecx, [esp+0x20]
        Push(c, 0x82EADCu);  // 002DCFC3 push 0x82EADC
        Push(c, c.ecx);  // 002DCFC8 push ecx
        c.eax = c.esp + 0xB8u;  // 002DCFC9 lea eax, [esp+0xB8]
        CallAt(c, 0x002B2F20, 0x002DCFD5);  // 002DCFD0 call 0x002B2F20
        c.esp = c.esp + 0x18u;  // 002DCFD5 add esp, 0x18
        c.eax = 0u;  // 002DCFD8 xor eax, eax
        c.edi = Pop(c);  // 002DCFDA pop edi
        c.esi = Pop(c);  // 002DCFDB pop esi
        c.ebx = Pop(c);  // 002DCFDC pop ebx
        c.esp = c.ebp;  // 002DCFDD mov esp, ebp
        c.ebp = Pop(c);  // 002DCFDF pop ebp
        return Ret(c);  // 002DCFE0 ret
    }
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 002DCFE1 movss xmm1, dword ptr [esp+0x98]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED28u));  // 002DCFEA mulss xmm1, [0x0083ED28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EF04u));  // 002DCFF2 addss xmm1, [0x0083EF04]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 002DCFFD movss [esp+0x6C], xmm1
    if (fa > fb) {  // 002DD003 jbe 0x002DD1A2
        if (c.eax != 0) {  // 002DD00B jz 0x002DD033
            c.edx = R32(0x9509A4u);  // 002DD00D mov edx, [0x009509A4]
            Push(c, 0x0u);  // 002DD013 push 0x00
            Push(c, 0x1u);  // 002DD015 push 0x01
            Push(c, 0x1u);  // 002DD017 push 0x01
            Push(c, c.edx);  // 002DD019 push edx
            c.eax = c.esp + 0x20u;  // 002DD01A lea eax, [esp+0x20]
            Push(c, 0x82EADCu);  // 002DD01E push 0x82EADC
            Push(c, c.eax);  // 002DD023 push eax
            c.eax = c.esp + 0xB8u;  // 002DD024 lea eax, [esp+0xB8]
            CallAt(c, 0x002B2F20, 0x002DD030);  // 002DD02B call 0x002B2F20
            c.esp = c.esp + 0x18u;  // 002DD030 add esp, 0x18
        }
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 002DD033 movss xmm1, dword ptr [esp+0x20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x10u);  // 002DD039 subss xmm1, [esp+0x10]
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 002DD03F movss xmm0, dword ptr [esp+0x28]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EDD4u));  // 002DD045 addss xmm0, [0x0083EDD4]
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 002DD04D movss [esp+0x44], xmm1
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 002DD053 movss xmm1, dword ptr [esp+0x24]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 002DD059 subss xmm1, [esp+0x14]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002DD05F movss [esp+0x28], xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 002DD065 subss xmm0, [esp+0x18]
        c.edi = c.esp + 0x60u;  // 002DD06B lea edi, [esp+0x60]
        c.esi = c.esp + 0x44u;  // 002DD06F lea esi, [esp+0x44]
        W32(c.esp + 0x90u, 0x0u);  // 002DD073 mov dword ptr [esp+0x90], 0x00
        W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 002DD07E movss [esp+0x48], xmm1
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DD084 movss [esp+0x4C], xmm0
        CallAt(c, 0x002975C0, 0x002DD08F);  // 002DD08A call 0x002975C0
        c.ecx = R32(c.esp + 0x5Cu);  // 002DD08F mov ecx, [esp+0x5C]
        c.edx = R32(c.ebp + 0x8u);  // 002DD093 mov edx, [ebp+0x08]
        Push(c, c.ecx);  // 002DD096 push ecx
        Push(c, c.edx);  // 002DD097 push edx
        c.eax = c.esp + 0x28u;  // 002DD098 lea eax, [esp+0x28]
        Push(c, c.eax);  // 002DD09C push eax
        c.ecx = c.esp + 0x8Cu;  // 002DD09D lea ecx, [esp+0x8C]
        Push(c, c.ecx);  // 002DD0A4 push ecx
        c.edx = c.esp + 0x80u;  // 002DD0A5 lea edx, [esp+0x80]
        Push(c, c.edx);  // 002DD0AC push edx
        c.eax = c.esp + 0x24u;  // 002DD0AD lea eax, [esp+0x24]
        Push(c, c.eax);  // 002DD0B1 push eax
        c.ecx = c.esp + 0xB8u;  // 002DD0B2 lea ecx, [esp+0xB8]
        Push(c, c.ecx);  // 002DD0B9 push ecx
        W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 002DD0BA movss [esp+0xB8], xmm0
        CallAt(c, R32(c.ebp + 0x30u), 0x002DD0C6);  // 002DD0C3 call [ebp+0x30]
        LoadSS(c, 1, R32(c.esp + 0xDCu));  // 002DD0C6 movss xmm1, dword ptr [esp+0xDC]
        LoadSS(c, 0, R32(0x83EB20u));  // 002DD0CF movss xmm0, dword ptr [0x0083EB20]
        c.eax = R32(0x950BCCu);  // 002DD0D7 mov eax, [0x00950BCC]
        c.esp = c.esp + 0x1Cu;  // 002DD0DC add esp, 0x1C
        if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002DD0E2 jbe 0x002DD186
            LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 002DD0E8 movss xmm0, dword ptr [esp+0x9C]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DD0F1 mulss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECD0u));  // 002DD0F5 addss xmm0, [0x0083ECD0]
            LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 002DD0FD movss xmm1, dword ptr [esp+0x6C]
            fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
            W32(c.esp + 0x90u, 0x1u);  // 002DD106 mov dword ptr [esp+0x90], 0x01
            W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 002DD111 movss [esp+0x94], xmm0
            if (fa > fb) {  // 002DD11A jbe 0x002DD153
                if (c.eax == 0) goto loc_002DCF6B;  // 002DD11E jz 0x002DCF6B
                c.edx = R32(0x9509A4u);  // 002DD124 mov edx, [0x009509A4]
                Push(c, 0x0u);  // 002DD12A push 0x00
                Push(c, 0x1u);  // 002DD12C push 0x01
                Push(c, 0x1u);  // 002DD12E push 0x01
                Push(c, c.edx);  // 002DD130 push edx
                c.eax = c.esp + 0x20u;  // 002DD131 lea eax, [esp+0x20]
                Push(c, 0x82EADCu);  // 002DD135 push 0x82EADC
                Push(c, c.eax);  // 002DD13A push eax
                c.eax = c.esp + 0xB8u;  // 002DD13B lea eax, [esp+0xB8]
                CallAt(c, 0x002B2F20, 0x002DD147);  // 002DD142 call 0x002B2F20
                c.esp = c.esp + 0x18u;  // 002DD147 add esp, 0x18
                c.eax = 0u;  // 002DD14A xor eax, eax
                c.edi = Pop(c);  // 002DD14C pop edi
                c.esi = Pop(c);  // 002DD14D pop esi
                c.ebx = Pop(c);  // 002DD14E pop ebx
                c.esp = c.ebp;  // 002DD14F mov esp, ebp
                c.ebp = Pop(c);  // 002DD151 pop ebp
                return Ret(c);  // 002DD152 ret
            }
            if (c.eax == 0) goto loc_002DD20B;  // 002DD155 jz 0x002DD20B
            c.ecx = R32(0x9509A4u);  // 002DD15B mov ecx, [0x009509A4]
            Push(c, 0x0u);  // 002DD161 push 0x00
            Push(c, 0x1u);  // 002DD163 push 0x01
            Push(c, 0x1u);  // 002DD165 push 0x01
            Push(c, c.ecx);  // 002DD167 push ecx
            c.edx = c.esp + 0x20u;  // 002DD168 lea edx, [esp+0x20]
            Push(c, 0x82EB1Cu);  // 002DD16C push 0x82EB1C
            Push(c, c.edx);  // 002DD171 push edx
            c.eax = c.esp + 0xB8u;  // 002DD172 lea eax, [esp+0xB8]
            CallAt(c, 0x002B2F20, 0x002DD17E);  // 002DD179 call 0x002B2F20
            c.esp = c.esp + 0x18u;  // 002DD17E add esp, 0x18
            goto loc_002DD20B;  // 002DD181 jmp 0x002DD20B
        }
        if (c.eax == 0) goto loc_002DD1FD;  // 002DD188 jz 0x002DD1FD
        c.eax = R32(0x9509A4u);  // 002DD18A mov eax, [0x009509A4]
        Push(c, 0x0u);  // 002DD18F push 0x00
        Push(c, 0x1u);  // 002DD191 push 0x01
        Push(c, 0x1u);  // 002DD193 push 0x01
        Push(c, c.eax);  // 002DD195 push eax
        Push(c, 0x82EAECu);  // 002DD196 push 0x82EAEC
        c.ecx = c.esp + 0x24u;  // 002DD19B lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 002DD19F push ecx
        goto loc_002DD1EE;  // 002DD1A0 jmp 0x002DD1EE
    }
    if (c.eax == 0) goto loc_002DD20B;  // 002DD1A4 jz 0x002DD20B
    c.edx = R32(0x9509A4u);  // 002DD1A6 mov edx, [0x009509A4]
    Push(c, 0x0u);  // 002DD1AC push 0x00
    Push(c, 0x1u);  // 002DD1AE push 0x01
    Push(c, 0x1u);  // 002DD1B0 push 0x01
    Push(c, c.edx);  // 002DD1B2 push edx
    c.eax = c.esp + 0x20u;  // 002DD1B3 lea eax, [esp+0x20]
    Push(c, 0x82EB1Cu);  // 002DD1B7 push 0x82EB1C
    Push(c, c.eax);  // 002DD1BC push eax
    c.eax = c.esp + 0xB8u;  // 002DD1BD lea eax, [esp+0xB8]
    CallAt(c, 0x002B2F20, 0x002DD1C9);  // 002DD1C4 call 0x002B2F20
    c.esp = c.esp + 0x18u;  // 002DD1C9 add esp, 0x18
    goto loc_002DD20B;  // 002DD1CC jmp 0x002DD20B
loc_002DD1CE:
    c.eax = R32(0x950BCCu);  // 002DD1CE mov eax, [0x00950BCC]
    if (c.eax == 0) goto loc_002DD1FD;  // 002DD1D5 jz 0x002DD1FD
    c.ecx = R32(0x9509A4u);  // 002DD1D7 mov ecx, [0x009509A4]
    Push(c, 0x0u);  // 002DD1DD push 0x00
    Push(c, 0x1u);  // 002DD1DF push 0x01
    Push(c, 0x1u);  // 002DD1E1 push 0x01
    Push(c, c.ecx);  // 002DD1E3 push ecx
    Push(c, 0x82EAECu);  // 002DD1E4 push 0x82EAEC
    c.edx = c.esp + 0x24u;  // 002DD1E9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002DD1ED push edx
loc_002DD1EE:
    c.eax = c.esp + 0xB8u;  // 002DD1EE lea eax, [esp+0xB8]
    CallAt(c, 0x002B2F20, 0x002DD1FA);  // 002DD1F5 call 0x002B2F20
    c.esp = c.esp + 0x18u;  // 002DD1FA add esp, 0x18
loc_002DD1FD:
    LoadSS(c, 0, R32(c.ebp + 0x3Cu));  // 002DD1FD movss xmm0, dword ptr [ebp+0x3C]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 002DD202 movss [esp+0x94], xmm0
loc_002DD20B:
    c.esi = R32(c.esp + 0x5Cu);  // 002DD20B mov esi, [esp+0x5C]
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002DD20F movss xmm0, dword ptr [esp+0xA0]
    c.eax = R32(c.ebp + 0x8u);  // 002DD218 mov eax, [ebp+0x08]
    LoadSS(c, 3, R32(0x83EF04u));  // 002DD21B movss xmm3, dword ptr [0x0083EF04]
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 002DD223 movss xmm1, dword ptr [esp+0x60]
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 002DD229 movss xmm2, dword ptr [esp+0x64]
    c.edi = R32(c.ebp + 0x30u);  // 002DD22F mov edi, [ebp+0x30]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002DD232 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 002DD238 movss xmm0, dword ptr [esp+0xA4]
    Push(c, c.esi);  // 002DD241 push esi
    Push(c, c.eax);  // 002DD242 push eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002DD243 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 002DD249 movss xmm0, dword ptr [esp+0xB0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002DD252 mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx));  // 002DD256 addss xmm1, [ebx]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002DD25A movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 002DD260 movss xmm0, dword ptr [esp+0x70]
    c.ecx = c.esp + 0x28u;  // 002DD266 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 002DD26A push ecx
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002DD26B movss [esp+0x1C], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002DD271 movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x10u));  // 002DD277 movss xmm1, dword ptr [ebp+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EAF8u));  // 002DD27C mulss xmm1, [0x0083EAF8]
    c.edx = c.esp + 0x8Cu;  // 002DD284 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 002DD28B push edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002DD28C mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x8u));  // 002DD290 addss xmm0, [ebx+0x08]
    c.eax = c.esp + 0x80u;  // 002DD295 lea eax, [esp+0x80]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002DD29C mulss xmm2, xmm3
    LoadSS(c, 3, R32(c.esp + 0xA8u));  // 002DD2A0 movss xmm3, dword ptr [esp+0xA8]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebx + 0x4u));  // 002DD2A9 addss xmm2, [ebx+0x04]
    Push(c, c.eax);  // 002DD2AE push eax
    c.ecx = c.esp + 0x24u;  // 002DD2AF lea ecx, [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002DD2B3 addss xmm0, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002DD2B7 addss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83ECD0u);  // 002DD2BB subss xmm1, [0x0083ECD0]
    Push(c, c.ecx);  // 002DD2C3 push ecx
    c.edx = c.esp + 0xB8u;  // 002DD2C4 lea edx, [esp+0xB8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DD2CB movss [esp+0x30], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DD2D1 subss xmm0, xmm1
    Push(c, c.edx);  // 002DD2D5 push edx
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 002DD2D6 movss [esp+0x30], xmm2
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 002DD2DC movss [esp+0x40], xmm2
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 002DD2E2 movss [esp+0x88], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DD2EB movss [esp+0x44], xmm0
    CallAt(c, c.edi, 0x002DD2F3);  // 002DD2F1 call edi
    LoadSS(c, 0, R32(c.esp + 0xDCu));  // 002DD2F3 movss xmm0, dword ptr [esp+0xDC]
    c.esp = c.esp + 0x1Cu;  // 002DD2FC add esp, 0x1C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002DD306 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002DD30A jnp 0x002DD60C
        LoadSS(c, 0, R32(0x83ED28u));  // 002DD310 movss xmm0, dword ptr [0x0083ED28]
        if (c.xmm[0].f[0] > F(c.esp + 0xB8u)) goto loc_002DCF6B;  // 002DD320 jnbe 0x002DCF6B
        c.eax = R32(0x950BCCu);  // 002DD326 mov eax, [0x00950BCC]
        if (c.eax != 0) {  // 002DD32D jz 0x002DD35A
            c.edx = R32(0x9509A4u);  // 002DD32F mov edx, [0x009509A4]
            Push(c, 0x0u);  // 002DD335 push 0x00
            Push(c, 0x1u);  // 002DD337 push 0x01
            Push(c, 0x1u);  // 002DD339 push 0x01
            Push(c, c.edx);  // 002DD33B push edx
            c.eax = c.esp + 0x20u;  // 002DD33C lea eax, [esp+0x20]
            Push(c, 0x82EAECu);  // 002DD340 push 0x82EAEC
            Push(c, c.eax);  // 002DD345 push eax
            c.eax = c.esp + 0xB8u;  // 002DD346 lea eax, [esp+0xB8]
            CallAt(c, 0x002B2F20, 0x002DD352);  // 002DD34D call 0x002B2F20
            c.eax = R32(0x950BCCu);  // 002DD352 mov eax, [0x00950BCC]
            c.esp = c.esp + 0x18u;  // 002DD357 add esp, 0x18
        }
        LoadSS(c, 2, R32(c.esp + 0xA0u));  // 002DD35A movss xmm2, dword ptr [esp+0xA0]
        c.ecx = R32(c.esp + 0x90u);  // 002DD363 mov ecx, [esp+0x90]
        ua = c.ecx;
        LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 002DD36C movss xmm0, dword ptr [esp+0x6C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xC0u));  // 002DD372 mulss xmm0, [esp+0xC0]
        LoadSS(c, 1, R32(0x83ECD0u));  // 002DD37B movss xmm1, dword ptr [0x0083ECD0]
        W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 002DD383 movss [esp+0x38], xmm2
        LoadSS(c, 2, R32(c.esp + 0xA4u));  // 002DD389 movss xmm2, dword ptr [esp+0xA4]
        W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 002DD392 movss [esp+0x3C], xmm2
        LoadSS(c, 2, R32(c.esp + 0xA8u));  // 002DD398 movss xmm2, dword ptr [esp+0xA8]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DD3A1 addss xmm0, xmm1
        W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 002DD3A5 movss [esp+0x40], xmm2
        if (ua == 0) goto loc_002DD68B;  // 002DD3AB jz 0x002DD68B
        LoadSS(c, 2, R32(c.esp + 0x94u));  // 002DD3B1 movss xmm2, dword ptr [esp+0x94]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002DD3BA subss xmm2, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F0B0u));  // 002DD3BE mulss xmm0, [0x0083F0B0]
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002DD3C9 jbe 0x002DD3F2
            if (c.eax == 0) goto loc_002DDD2D;  // 002DD3CD jz 0x002DDD2D
            c.ecx = R32(0x9509A4u);  // 002DD3D3 mov ecx, [0x009509A4]
            Push(c, 0x0u);  // 002DD3D9 push 0x00
            Push(c, 0x1u);  // 002DD3DB push 0x01
            Push(c, 0x1u);  // 002DD3DD push 0x01
            Push(c, c.ecx);  // 002DD3DF push ecx
            Push(c, 0x82EADCu);  // 002DD3E0 push 0x82EADC
            c.edx = c.esp + 0x64u;  // 002DD3E5 lea edx, [esp+0x64]
            c.eax = c.esp + 0x4Cu;  // 002DD3E9 lea eax, [esp+0x4C]
            goto loc_002DDD24;  // 002DD3ED jmp 0x002DDD24
        }
        if (c.eax != 0) {  // 002DD3F4 jz 0x002DD420
            c.eax = R32(0x9509A4u);  // 002DD3F6 mov eax, [0x009509A4]
            Push(c, 0x0u);  // 002DD3FB push 0x00
            Push(c, 0x1u);  // 002DD3FD push 0x01
            Push(c, 0x1u);  // 002DD3FF push 0x01
            Push(c, c.eax);  // 002DD401 push eax
            c.ecx = c.esp + 0x60u;  // 002DD402 lea ecx, [esp+0x60]
            Push(c, 0x82EB7Cu);  // 002DD406 push 0x82EB7C
            Push(c, c.ecx);  // 002DD40B push ecx
            c.eax = c.esp + 0x50u;  // 002DD40C lea eax, [esp+0x50]
            CallAt(c, 0x002B2F20, 0x002DD415);  // 002DD410 call 0x002B2F20
            LoadSS(c, 1, R32(0x83ECD0u));  // 002DD415 movss xmm1, dword ptr [0x0083ECD0]
            c.esp = c.esp + 0x18u;  // 002DD41D add esp, 0x18
        }
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 002DD420 movss xmm0, dword ptr [esp+0x50]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 002DD426 subss xmm0, [esp+0x38]
        LoadSS(c, 4, R32(c.esp + 0x60u));  // 002DD42C movss xmm4, dword ptr [esp+0x60]
        LoadSS(c, 2, R32(c.esp + 0x54u));  // 002DD432 movss xmm2, dword ptr [esp+0x54]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x3Cu);  // 002DD438 subss xmm2, [esp+0x3C]
        LoadSS(c, 3, R32(c.esp + 0x58u));  // 002DD43E movss xmm3, dword ptr [esp+0x58]
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x40u);  // 002DD444 subss xmm3, [esp+0x40]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002DD44A mulss xmm4, xmm1
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002DD44E addss xmm4, xmm0
        LoadSS(c, 0, R32(c.esp + 0x64u));  // 002DD452 movss xmm0, dword ptr [esp+0x64]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DD458 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002DD45C addss xmm0, xmm2
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002DD460 movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(c.esp + 0x68u));  // 002DD466 movss xmm0, dword ptr [esp+0x68]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DD46C mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002DD470 addss xmm0, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DD474 addss xmm0, xmm1
        c.esi = c.esp + 0x44u;  // 002DD478 lea esi, [esp+0x44]
        W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 002DD47C movss [esp+0x44], xmm4
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DD482 movss [esp+0x4C], xmm0
        CallAt(c, 0x00297770, 0x002DD48D);  // 002DD488 call 0x00297770
        c.edx = R32(c.esp + 0x5Cu);  // 002DD48D mov edx, [esp+0x5C]
        c.eax = R32(c.ebp + 0x8u);  // 002DD491 mov eax, [ebp+0x08]
        LoadSS(c, 1, R32(c.esp + 0xECu));  // 002DD494 movss xmm1, dword ptr [esp+0xEC]
        Push(c, c.edx);  // 002DD49D push edx
        Push(c, c.eax);  // 002DD49E push eax
        c.xmm[0] = c.xmm[1];  // 002DD49F movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EF04u);  // 002DD4A2 subss xmm0, [0x0083EF04]
        c.ecx = c.esp + 0x28u;  // 002DD4AA lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 002DD4AE push ecx
        c.xmm[2] = c.xmm[0];  // 002DD4AF movaps xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x50u));  // 002DD4B2 mulss xmm2, [esp+0x50]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x1Cu));  // 002DD4B8 addss xmm2, [esp+0x1C]
        c.xmm[3] = c.xmm[0];  // 002DD4BE movaps xmm3, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x58u));  // 002DD4C1 mulss xmm0, [esp+0x58]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 002DD4C7 addss xmm0, [esp+0x24]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x54u));  // 002DD4CD mulss xmm3, [esp+0x54]
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x20u));  // 002DD4D3 addss xmm3, [esp+0x20]
        c.xmm[4] = c.xmm[1];  // 002DD4D9 movaps xmm4, xmm1
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x6Cu));  // 002DD4DC mulss xmm4, [esp+0x6C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x70u));  // 002DD4E2 mulss xmm1, [esp+0x70]
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.ebx));  // 002DD4E8 addss xmm4, [ebx]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx + 0x4u));  // 002DD4EC addss xmm1, [ebx+0x04]
        c.edx = c.esp + 0x8Cu;  // 002DD4F1 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 002DD4F8 push edx
        c.eax = c.esp + 0x80u;  // 002DD4F9 lea eax, [esp+0x80]
        Push(c, c.eax);  // 002DD500 push eax
        c.ecx = c.esp + 0x24u;  // 002DD501 lea ecx, [esp+0x24]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002DD505 movss [esp+0x3C], xmm0
        LoadSS(c, 0, R32(0x83EB24u));  // 002DD50B movss xmm0, dword ptr [0x0083EB24]
        Push(c, c.ecx);  // 002DD513 push ecx
        c.edx = c.esp + 0xB8u;  // 002DD514 lea edx, [esp+0xB8]
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002DD51B addss xmm4, xmm2
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002DD51F addss xmm1, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002DD523 mulss xmm4, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002DD527 mulss xmm1, xmm0
        Push(c, c.edx);  // 002DD52B push edx
        W32(c.esp + 0x3Cu, c.xmm[4].u[0]);  // 002DD52C movss [esp+0x3C], xmm4
        W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 002DD532 movss [esp+0x40], xmm1
        CallAt(c, c.edi, 0x002DD53A);  // 002DD538 call edi
        LoadSS(c, 0, R32(0x83EB20u));  // 002DD53A movss xmm0, dword ptr [0x0083EB20]
        c.esp = c.esp + 0x1Cu;  // 002DD542 add esp, 0x1C
        if (!(c.xmm[0].f[0] > F(c.esp + 0xC0u))) goto loc_002DD63B;  // 002DD54D jbe 0x002DD63B
        c.eax = R32(0x950BCCu);  // 002DD553 mov eax, [0x00950BCC]
        if (c.eax != 0) {  // 002DD55A jz 0x002DD581
            c.eax = R32(0x9509A4u);  // 002DD55C mov eax, [0x009509A4]
            Push(c, 0x0u);  // 002DD561 push 0x00
            Push(c, 0x1u);  // 002DD563 push 0x01
            Push(c, 0x1u);  // 002DD565 push 0x01
            Push(c, c.eax);  // 002DD567 push eax
            c.ecx = c.esp + 0x20u;  // 002DD568 lea ecx, [esp+0x20]
            Push(c, 0x82EADCu);  // 002DD56C push 0x82EADC
            Push(c, c.ecx);  // 002DD571 push ecx
            c.eax = c.esp + 0xB8u;  // 002DD572 lea eax, [esp+0xB8]
            CallAt(c, 0x002B2F20, 0x002DD57E);  // 002DD579 call 0x002B2F20
            c.esp = c.esp + 0x18u;  // 002DD57E add esp, 0x18
        }
        c.edx = R32(c.esp + 0x5Cu);  // 002DD581 mov edx, [esp+0x5C]
        c.eax = R32(c.ebp + 0x8u);  // 002DD585 mov eax, [ebp+0x08]
        LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002DD588 movss xmm0, dword ptr [esp+0xA0]
        LoadSS(c, 1, R32(c.esp + 0xA8u));  // 002DD591 movss xmm1, dword ptr [esp+0xA8]
        Push(c, c.edx);  // 002DD59A push edx
        Push(c, c.eax);  // 002DD59B push eax
        c.ecx = c.esp + 0x28u;  // 002DD59C lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 002DD5A0 push ecx
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DD5A1 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.esp + 0xB0u));  // 002DD5A7 movss xmm0, dword ptr [esp+0xB0]
        c.edx = c.esp + 0x8Cu;  // 002DD5B0 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 002DD5B7 push edx
        c.eax = c.esp + 0x80u;  // 002DD5B8 lea eax, [esp+0x80]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DD5BF movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x83EB00u));  // 002DD5C5 movss xmm0, dword ptr [0x0083EB00]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002DD5CD addss xmm1, xmm0
        Push(c, c.eax);  // 002DD5D1 push eax
        c.ecx = c.esp + 0x24u;  // 002DD5D2 lea ecx, [esp+0x24]
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002DD5D6 movss [esp+0x2C], xmm1
        LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 002DD5DC movss xmm1, dword ptr [esp+0x3C]
        Push(c, c.ecx);  // 002DD5E2 push ecx
        c.edx = c.esp + 0xB8u;  // 002DD5E3 lea edx, [esp+0xB8]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002DD5EA addss xmm1, xmm0
        Push(c, c.edx);  // 002DD5EE push edx
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 002DD5EF movss [esp+0x44], xmm1
        CallAt(c, c.edi, 0x002DD5F7);  // 002DD5F5 call edi
        LoadSS(c, 0, R32(0x83EB20u));  // 002DD5F7 movss xmm0, dword ptr [0x0083EB20]
        c.esp = c.esp + 0x1Cu;  // 002DD5FF add esp, 0x1C
        if (!(c.xmm[0].f[0] > F(c.esp + 0xC0u))) goto loc_002DD63B;  // 002DD60A jbe 0x002DD63B
    }
    c.eax = R32(0x950BCCu);  // 002DD60C mov eax, [0x00950BCC]
    if (c.eax == 0) goto loc_002DDD2D;  // 002DD613 jz 0x002DDD2D
    c.eax = R32(0x9509A4u);  // 002DD619 mov eax, [0x009509A4]
    Push(c, 0x0u);  // 002DD61E push 0x00
    Push(c, 0x1u);  // 002DD620 push 0x01
    Push(c, 0x1u);  // 002DD622 push 0x01
    Push(c, c.eax);  // 002DD624 push eax
    Push(c, 0x82EADCu);  // 002DD625 push 0x82EADC
    c.ecx = c.esp + 0x24u;  // 002DD62A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 002DD62E push ecx
    c.eax = c.esp + 0xB8u;  // 002DD62F lea eax, [esp+0xB8]
    goto loc_002DDD25;  // 002DD636 jmp 0x002DDD25
loc_002DD63B:
    c.eax = R32(0x950BCCu);  // 002DD63B mov eax, [0x00950BCC]
    if (c.eax != 0) {  // 002DD642 jz 0x002DD66A
        c.edx = R32(0x9509A4u);  // 002DD644 mov edx, [0x009509A4]
        Push(c, 0x0u);  // 002DD64A push 0x00
        Push(c, 0x1u);  // 002DD64C push 0x01
        Push(c, 0x1u);  // 002DD64E push 0x01
        Push(c, c.edx);  // 002DD650 push edx
        c.eax = c.esp + 0x20u;  // 002DD651 lea eax, [esp+0x20]
        Push(c, 0x82EAECu);  // 002DD655 push 0x82EAEC
        Push(c, c.eax);  // 002DD65A push eax
        c.eax = c.esp + 0xB8u;  // 002DD65B lea eax, [esp+0xB8]
        CallAt(c, 0x002B2F20, 0x002DD667);  // 002DD662 call 0x002B2F20
        c.esp = c.esp + 0x18u;  // 002DD667 add esp, 0x18
    }
    LoadSS(c, 1, R32(c.esp + 0xA0u));  // 002DD66A movss xmm1, dword ptr [esp+0xA0]
    LoadSS(c, 2, R32(c.esp + 0xA4u));  // 002DD673 movss xmm2, dword ptr [esp+0xA4]
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 002DD67C movss xmm0, dword ptr [esp+0xA8]
    c.esi = R32(c.esp + 0x5Cu);  // 002DD685 mov esi, [esp+0x5C]
    goto loc_002DD69D;  // 002DD689 jmp 0x002DD69D
loc_002DD68B:
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 002DD68B movss xmm1, dword ptr [esp+0x50]
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 002DD691 movss xmm2, dword ptr [esp+0x54]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 002DD697 movss xmm0, dword ptr [esp+0x58]
loc_002DD69D:
    c.ecx = R32(c.ebp + 0x8u);  // 002DD69D mov ecx, [ebp+0x08]
    Push(c, c.esi);  // 002DD6A0 push esi
    Push(c, c.ecx);  // 002DD6A1 push ecx
    c.edx = c.esp + 0x28u;  // 002DD6A2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 002DD6A6 push edx
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002DD6A7 movss [esp+0x1C], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002DD6AD movss [esp+0x2C], xmm1
    c.eax = c.esp + 0x8Cu;  // 002DD6B3 lea eax, [esp+0x8C]
    Push(c, c.eax);  // 002DD6BA push eax
    c.ecx = c.esp + 0x80u;  // 002DD6BB lea ecx, [esp+0x80]
    c.xmm[1] = c.xmm[0];  // 002DD6C2 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x50u);  // 002DD6C5 subss xmm1, [esp+0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBA8u));  // 002DD6CB mulss xmm1, [0x0083EBA8]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebp + 0x10u));  // 002DD6D3 addss xmm1, [ebp+0x10]
    Push(c, c.ecx);  // 002DD6D8 push ecx
    c.edx = c.esp + 0x24u;  // 002DD6D9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002DD6DD push edx
    c.eax = c.esp + 0xB8u;  // 002DD6DE lea eax, [esp+0xB8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DD6E5 movss [esp+0x30], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DD6EB subss xmm0, xmm1
    Push(c, c.eax);  // 002DD6EF push eax
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 002DD6F0 movss [esp+0x30], xmm2
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 002DD6F6 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DD6FC movss [esp+0x44], xmm0
    CallAt(c, c.edi, 0x002DD704);  // 002DD702 call edi
    LoadSS(c, 0, R32(c.esp + 0xDCu));  // 002DD704 movss xmm0, dword ptr [esp+0xDC]
    c.esp = c.esp + 0x1Cu;  // 002DD70D add esp, 0x1C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002DD717 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002DD71B jp 0x002DD74C
        c.eax = R32(0x950BCCu);  // 002DD71D mov eax, [0x00950BCC]
        if (c.eax == 0) goto loc_002DDD2D;  // 002DD724 jz 0x002DDD2D
        c.ecx = R32(0x9509A4u);  // 002DD72A mov ecx, [0x009509A4]
        Push(c, 0x0u);  // 002DD730 push 0x00
        Push(c, 0x1u);  // 002DD732 push 0x01
        Push(c, 0x1u);  // 002DD734 push 0x01
        Push(c, c.ecx);  // 002DD736 push ecx
        Push(c, 0x82EADCu);  // 002DD737 push 0x82EADC
        c.edx = c.esp + 0x24u;  // 002DD73C lea edx, [esp+0x24]
        c.eax = c.esp + 0xB4u;  // 002DD740 lea eax, [esp+0xB4]
        goto loc_002DDD24;  // 002DD747 jmp 0x002DDD24
    }
    LoadSS(c, 0, R32(0x83ED28u));  // 002DD74C movss xmm0, dword ptr [0x0083ED28]
    if (c.xmm[0].f[0] > F(c.esp + 0xB8u)) goto loc_002DCF6B;  // 002DD75C jnbe 0x002DCF6B
    c.eax = R32(0x950BCCu);  // 002DD762 mov eax, [0x00950BCC]
    if (c.eax != 0) {  // 002DD769 jz 0x002DD790
        c.eax = R32(0x9509A4u);  // 002DD76B mov eax, [0x009509A4]
        Push(c, 0x0u);  // 002DD770 push 0x00
        Push(c, 0x1u);  // 002DD772 push 0x01
        Push(c, 0x1u);  // 002DD774 push 0x01
        Push(c, c.eax);  // 002DD776 push eax
        c.ecx = c.esp + 0x20u;  // 002DD777 lea ecx, [esp+0x20]
        Push(c, 0x82EAECu);  // 002DD77B push 0x82EAEC
        Push(c, c.ecx);  // 002DD780 push ecx
        c.eax = c.esp + 0xB8u;  // 002DD781 lea eax, [esp+0xB8]
        CallAt(c, 0x002B2F20, 0x002DD78D);  // 002DD788 call 0x002B2F20
        c.esp = c.esp + 0x18u;  // 002DD78D add esp, 0x18
    }
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002DD790 movss xmm0, dword ptr [esp+0xA0]
    c.edx = R32(c.ebp + 0x8u);  // 002DD799 mov edx, [ebp+0x08]
    LoadSS(c, 1, R32(c.ebp + 0x10u));  // 002DD79C movss xmm1, dword ptr [ebp+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EAF4u));  // 002DD7A1 mulss xmm1, [0x0083EAF4]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002DD7A9 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 002DD7AF movss xmm0, dword ptr [esp+0xA4]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002DD7B8 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 002DD7BE movss xmm0, dword ptr [esp+0xA8]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002DD7C7 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.ebx));  // 002DD7CD movss xmm0, dword ptr [ebx]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002DD7D1 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 002DD7D7 movss xmm0, dword ptr [ebx+0x04]
    Push(c, c.esi);  // 002DD7DC push esi
    Push(c, c.edx);  // 002DD7DD push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DD7DE movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002DD7E4 movss xmm0, dword ptr [ebx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xA0u));  // 002DD7E9 addss xmm0, [esp+0xA0]
    c.eax = c.esp + 0x28u;  // 002DD7F2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 002DD7F6 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DD7F7 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.ebx));  // 002DD7FD movss xmm0, dword ptr [ebx]
    c.ecx = c.esp + 0x8Cu;  // 002DD801 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 002DD808 push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DD809 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 002DD80F movss xmm0, dword ptr [ebx+0x04]
    c.edx = c.esp + 0x80u;  // 002DD814 lea edx, [esp+0x80]
    Push(c, c.edx);  // 002DD81B push edx
    c.eax = c.esp + 0x24u;  // 002DD81C lea eax, [esp+0x24]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002DD820 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002DD826 movss xmm0, dword ptr [ebx+0x08]
    Push(c, c.eax);  // 002DD82B push eax
    c.ecx = c.esp + 0xB8u;  // 002DD82C lea ecx, [esp+0xB8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DD833 subss xmm0, xmm1
    Push(c, c.ecx);  // 002DD837 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DD838 movss [esp+0x44], xmm0
    CallAt(c, c.edi, 0x002DD840);  // 002DD83E call edi
    LoadSS(c, 0, R32(c.esp + 0xDCu));  // 002DD840 movss xmm0, dword ptr [esp+0xDC]
    c.esp = c.esp + 0x1Cu;  // 002DD849 add esp, 0x1C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002DD853 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002DD857 jp 0x002DD889
        c.eax = R32(0x950BCCu);  // 002DD859 mov eax, [0x00950BCC]
        if (c.eax == 0) goto loc_002DDD2D;  // 002DD860 jz 0x002DDD2D
        c.edx = R32(0x9509A4u);  // 002DD866 mov edx, [0x009509A4]
        Push(c, 0x0u);  // 002DD86C push 0x00
        Push(c, 0x1u);  // 002DD86E push 0x01
        Push(c, 0x1u);  // 002DD870 push 0x01
        Push(c, c.edx);  // 002DD872 push edx
        c.eax = c.esp + 0x20u;  // 002DD873 lea eax, [esp+0x20]
        Push(c, 0x82EADCu);  // 002DD877 push 0x82EADC
        Push(c, c.eax);  // 002DD87C push eax
        c.eax = c.esp + 0xB8u;  // 002DD87D lea eax, [esp+0xB8]
        goto loc_002DDD25;  // 002DD884 jmp 0x002DDD25
    }
    LoadSS(c, 0, R32(0x83ED28u));  // 002DD889 movss xmm0, dword ptr [0x0083ED28]
    if (c.xmm[0].f[0] > F(c.esp + 0xB8u)) goto loc_002DCF6B;  // 002DD899 jnbe 0x002DCF6B
    c.eax = R32(0x950BCCu);  // 002DD89F mov eax, [0x00950BCC]
    if (c.eax != 0) {  // 002DD8A6 jz 0x002DD8CE
        c.ecx = R32(0x9509A4u);  // 002DD8A8 mov ecx, [0x009509A4]
        Push(c, 0x0u);  // 002DD8AE push 0x00
        Push(c, 0x1u);  // 002DD8B0 push 0x01
        Push(c, 0x1u);  // 002DD8B2 push 0x01
        Push(c, c.ecx);  // 002DD8B4 push ecx
        c.edx = c.esp + 0x20u;  // 002DD8B5 lea edx, [esp+0x20]
        Push(c, 0x82EAECu);  // 002DD8B9 push 0x82EAEC
        Push(c, c.edx);  // 002DD8BE push edx
        c.eax = c.esp + 0xB8u;  // 002DD8BF lea eax, [esp+0xB8]
        CallAt(c, 0x002B2F20, 0x002DD8CB);  // 002DD8C6 call 0x002B2F20
        c.esp = c.esp + 0x18u;  // 002DD8CB add esp, 0x18
    }
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002DD8CE movss xmm0, dword ptr [esp+0xA0]
    LoadSS(c, 3, R32(c.esp + 0x38u));  // 002DD8D7 movss xmm3, dword ptr [esp+0x38]
    LoadSS(c, 1, R32(c.esp + 0xA4u));  // 002DD8DD movss xmm1, dword ptr [esp+0xA4]
    LoadSS(c, 2, R32(c.esp + 0xA8u));  // 002DD8E6 movss xmm2, dword ptr [esp+0xA8]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002DD8EF subss xmm3, xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002DD8F3 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002DD8F9 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DD8FF subss xmm0, xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002DD903 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002DD909 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002DD90F subss xmm0, xmm2
    c.esi = c.esp + 0x44u;  // 002DD913 lea esi, [esp+0x44]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 002DD917 movss [esp+0x64], xmm1
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 002DD91D movss [esp+0x68], xmm2
    W32(c.esp + 0x44u, c.xmm[3].u[0]);  // 002DD923 movss [esp+0x44], xmm3
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DD929 movss [esp+0x4C], xmm0
    CallAt(c, 0x002A11F0, 0x002DD934);  // 002DD92F call 0x002A11F0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 002DD934 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002DD93A movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 002DD940 subss xmm0, [esp+0x38]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DD946 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 002DD94C movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 002DD952 subss xmm0, [esp+0x3C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002DD958 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 002DD95E movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 002DD964 subss xmm0, [esp+0x40]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DD96A movss [esp+0x4C], xmm0
    CallAt(c, 0x002A11F0, 0x002DD975);  // 002DD970 call 0x002A11F0
    c.eax = R32(c.esp + 0x6Cu);  // 002DD975 mov eax, [esp+0x6C]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 002DD979 movss [esp+0x9C], xmm0
    c.ecx = R32(c.esp + 0x9Cu);  // 002DD982 mov ecx, [esp+0x9C]
    Push(c, c.eax);  // 002DD989 push eax
    Push(c, c.ecx);  // 002DD98A push ecx
    CallAt(c, 0x002974A0, 0x002DD990);  // 002DD98B call 0x002974A0
    LoadSS(c, 1, R32(0x83F0A8u));  // 002DD990 movss xmm1, dword ptr [0x0083F0A8]
    c.esp = c.esp + 0x8u;  // 002DD998 add esp, 0x08
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002DDCD5;  // 002DD99E jnbe 0x002DDCD5
    if (c.xmm[0].f[0] > F(0x83EDA0u)) goto loc_002DDCD5;  // 002DD9AB jnbe 0x002DDCD5
    c.xmm[0] = X86Xmm{};  // 002DD9B1 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x5Cu);  // 002DD9B4 mov esi, [esp+0x5C]
    c.edx = R32(c.ebp + 0x8u);  // 002DD9B8 mov edx, [ebp+0x08]
    LoadSS(c, 1, R32(0x83ECE8u));  // 002DD9BB movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 002DD9C3 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 002DD9C9 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 002DD9CF movss [esp+0x78], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 002DD9D5 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 002DD9DE movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 002DD9E7 movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002DD9F0 movss xmm0, dword ptr [esp+0xA0]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002DD9F9 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 002DD9FF movss xmm0, dword ptr [esp+0xA4]
    Push(c, c.esi);  // 002DDA08 push esi
    Push(c, c.edx);  // 002DDA09 push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DDA0A movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 002DDA10 movss xmm0, dword ptr [esp+0xB0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DDA19 addss xmm0, xmm1
    c.eax = c.esp + 0x28u;  // 002DDA1D lea eax, [esp+0x28]
    Push(c, c.eax);  // 002DDA21 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DDA22 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 002DDA28 movss xmm0, dword ptr [esp+0x44]
    c.ecx = c.esp + 0x8Cu;  // 002DDA2E lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 002DDA35 push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DDA36 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 002DDA3C movss xmm0, dword ptr [esp+0x4C]
    c.edx = c.esp + 0x80u;  // 002DDA42 lea edx, [esp+0x80]
    Push(c, c.edx);  // 002DDA49 push edx
    c.eax = c.esp + 0x24u;  // 002DDA4A lea eax, [esp+0x24]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002DDA4E movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 002DDA54 movss xmm0, dword ptr [esp+0x54]
    Push(c, c.eax);  // 002DDA5A push eax
    c.ecx = c.esp + 0xB8u;  // 002DDA5B lea ecx, [esp+0xB8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DDA62 addss xmm0, xmm1
    Push(c, c.ecx);  // 002DDA66 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DDA67 movss [esp+0x44], xmm0
    CallAt(c, c.edi, 0x002DDA6F);  // 002DDA6D call edi
    LoadSS(c, 0, R32(0x83EB20u));  // 002DDA6F movss xmm0, dword ptr [0x0083EB20]
    c.eax = R32(0x950BCCu);  // 002DDA77 mov eax, [0x00950BCC]
    c.esp = c.esp + 0x1Cu;  // 002DDA7C add esp, 0x1C
    if (c.xmm[0].f[0] > F(c.esp + 0xC0u)) {  // 002DDA87 jbe 0x002DDAB1
        if (c.eax == 0) goto loc_002DDD2D;  // 002DDA8B jz 0x002DDD2D
        c.edx = R32(0x9509A4u);  // 002DDA91 mov edx, [0x009509A4]
        Push(c, 0x0u);  // 002DDA97 push 0x00
        Push(c, 0x1u);  // 002DDA99 push 0x01
        Push(c, 0x1u);  // 002DDA9B push 0x01
        Push(c, c.edx);  // 002DDA9D push edx
        c.eax = c.esp + 0x20u;  // 002DDA9E lea eax, [esp+0x20]
        Push(c, 0x82EADCu);  // 002DDAA2 push 0x82EADC
        Push(c, c.eax);  // 002DDAA7 push eax
        c.eax = c.esp + 0x38u;  // 002DDAA8 lea eax, [esp+0x38]
        goto loc_002DDD25;  // 002DDAAC jmp 0x002DDD25
    }
    if (c.eax != 0) {  // 002DDAB3 jz 0x002DDAD8
        c.ecx = R32(0x9509A4u);  // 002DDAB5 mov ecx, [0x009509A4]
        Push(c, 0x0u);  // 002DDABB push 0x00
        Push(c, 0x1u);  // 002DDABD push 0x01
        Push(c, 0x1u);  // 002DDABF push 0x01
        Push(c, c.ecx);  // 002DDAC1 push ecx
        c.edx = c.esp + 0x20u;  // 002DDAC2 lea edx, [esp+0x20]
        Push(c, 0x82EAECu);  // 002DDAC6 push 0x82EAEC
        Push(c, c.edx);  // 002DDACB push edx
        c.eax = c.esp + 0x38u;  // 002DDACC lea eax, [esp+0x38]
        CallAt(c, 0x002B2F20, 0x002DDAD5);  // 002DDAD0 call 0x002B2F20
        c.esp = c.esp + 0x18u;  // 002DDAD5 add esp, 0x18
    }
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002DDAD8 movss xmm0, dword ptr [esp+0x20]
    c.eax = R32(c.ebp + 0x8u);  // 002DDADE mov eax, [ebp+0x08]
    Push(c, c.esi);  // 002DDAE1 push esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002DDAE2 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002DDAE8 movss xmm0, dword ptr [esp+0x28]
    Push(c, c.eax);  // 002DDAEE push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DDAEF movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002DDAF5 movss xmm0, dword ptr [esp+0x30]
    c.ecx = c.esp + 0x28u;  // 002DDAFB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 002DDAFF push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DDB00 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 002DDB06 movss xmm0, dword ptr [esp+0x5C]
    c.edx = c.esp + 0x8Cu;  // 002DDB0C lea edx, [esp+0x8C]
    Push(c, c.edx);  // 002DDB13 push edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DDB14 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 002DDB1A movss xmm0, dword ptr [esp+0x64]
    c.eax = c.esp + 0x80u;  // 002DDB20 lea eax, [esp+0x80]
    Push(c, c.eax);  // 002DDB27 push eax
    c.ecx = c.esp + 0x24u;  // 002DDB28 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002DDB2C movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 002DDB32 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECE8u));  // 002DDB38 addss xmm0, [0x0083ECE8]
    Push(c, c.ecx);  // 002DDB40 push ecx
    c.edx = c.esp + 0xB8u;  // 002DDB41 lea edx, [esp+0xB8]
    Push(c, c.edx);  // 002DDB48 push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DDB49 movss [esp+0x44], xmm0
    CallAt(c, c.edi, 0x002DDB51);  // 002DDB4F call edi
    LoadSS(c, 0, R32(0x83EB20u));  // 002DDB51 movss xmm0, dword ptr [0x0083EB20]
    c.eax = R32(0x950BCCu);  // 002DDB59 mov eax, [0x00950BCC]
    c.esp = c.esp + 0x1Cu;  // 002DDB5E add esp, 0x1C
    if (c.xmm[0].f[0] > F(c.esp + 0xC0u)) {  // 002DDB69 jbe 0x002DDB92
        if (c.eax == 0) goto loc_002DDD2D;  // 002DDB6D jz 0x002DDD2D
        c.eax = R32(0x9509A4u);  // 002DDB73 mov eax, [0x009509A4]
        Push(c, 0x0u);  // 002DDB78 push 0x00
        Push(c, 0x1u);  // 002DDB7A push 0x01
        Push(c, 0x1u);  // 002DDB7C push 0x01
        Push(c, c.eax);  // 002DDB7E push eax
        Push(c, 0x82EADCu);  // 002DDB7F push 0x82EADC
        c.ecx = c.esp + 0x24u;  // 002DDB84 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 002DDB88 push ecx
        c.eax = c.esp + 0x38u;  // 002DDB89 lea eax, [esp+0x38]
        goto loc_002DDD25;  // 002DDB8D jmp 0x002DDD25
    }
    if (c.eax == 0) goto loc_002DDC10;  // 002DDB94 jz 0x002DDC10
    c.edx = R32(0x9509A4u);  // 002DDB96 mov edx, [0x009509A4]
    Push(c, 0x0u);  // 002DDB9C push 0x00
    Push(c, 0x1u);  // 002DDB9E push 0x01
    Push(c, 0x1u);  // 002DDBA0 push 0x01
    Push(c, c.edx);  // 002DDBA2 push edx
    c.eax = c.esp + 0x20u;  // 002DDBA3 lea eax, [esp+0x20]
    Push(c, 0x82EAECu);  // 002DDBA7 push 0x82EAEC
    Push(c, c.eax);  // 002DDBAC push eax
    c.eax = c.esp + 0x38u;  // 002DDBAD lea eax, [esp+0x38]
    CallAt(c, 0x002B2F20, 0x002DDBB6);  // 002DDBB1 call 0x002B2F20
    c.eax = R32(0x950BCCu);  // 002DDBB6 mov eax, [0x00950BCC]
    c.esp = c.esp + 0x18u;  // 002DDBBB add esp, 0x18
    if (c.eax == 0) goto loc_002DDC10;  // 002DDBC0 jz 0x002DDC10
    c.ecx = R32(0x9509A4u);  // 002DDBC2 mov ecx, [0x009509A4]
    Push(c, 0x0u);  // 002DDBC8 push 0x00
    Push(c, 0x1u);  // 002DDBCA push 0x01
    Push(c, 0x1u);  // 002DDBCC push 0x01
    Push(c, c.ecx);  // 002DDBCE push ecx
    c.edx = c.esp + 0x70u;  // 002DDBCF lea edx, [esp+0x70]
    Push(c, 0x82EB5Cu);  // 002DDBD3 push 0x82EB5C
    Push(c, c.edx);  // 002DDBD8 push edx
    c.eax = c.esp + 0x50u;  // 002DDBD9 lea eax, [esp+0x50]
    CallAt(c, 0x002B2F20, 0x002DDBE2);  // 002DDBDD call 0x002B2F20
    c.eax = R32(0x950BCCu);  // 002DDBE2 mov eax, [0x00950BCC]
    c.esp = c.esp + 0x18u;  // 002DDBE7 add esp, 0x18
    if (c.eax == 0) goto loc_002DDC10;  // 002DDBEC jz 0x002DDC10
    c.eax = R32(0x9509A4u);  // 002DDBEE mov eax, [0x009509A4]
    Push(c, 0x0u);  // 002DDBF3 push 0x00
    Push(c, 0x1u);  // 002DDBF5 push 0x01
    Push(c, 0x1u);  // 002DDBF7 push 0x01
    Push(c, c.eax);  // 002DDBF9 push eax
    c.ecx = c.esp + 0x48u;  // 002DDBFA lea ecx, [esp+0x48]
    Push(c, 0x82EB5Cu);  // 002DDBFE push 0x82EB5C
    Push(c, c.ecx);  // 002DDC03 push ecx
    c.eax = c.esp + 0x68u;  // 002DDC04 lea eax, [esp+0x68]
    CallAt(c, 0x002B2F20, 0x002DDC0D);  // 002DDC08 call 0x002B2F20
    c.esp = c.esp + 0x18u;  // 002DDC0D add esp, 0x18
loc_002DDC10:
    c.eax = R32(c.ebp + 0x1Cu);  // 002DDC10 mov eax, [ebp+0x1C]
    ua = c.eax;
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 002DDC15 movss xmm0, dword ptr [esp+0x68]
    if (ua != 0) {  // 002DDC1B jz 0x002DDC31
        c.xmm[1] = c.xmm[0];  // 002DDC1D movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x8u);  // 002DDC20 subss xmm1, [ebx+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83ECD0u);  // 002DDC25 subss xmm1, [0x0083ECD0]
        W32(c.eax, c.xmm[1].u[0]);  // 002DDC2D movss [eax], xmm1
    }
    c.edi = R32(c.ebp + 0x20u);  // 002DDC31 mov edi, [ebp+0x20]
    if (c.edi != 0) {  // 002DDC36 jz 0x002DDC7A
        LoadSS(c, 1, R32(c.esp + 0x60u));  // 002DDC38 movss xmm1, dword ptr [esp+0x60]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 002DDC3E subss xmm1, [esp+0x38]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 002DDC44 subss xmm0, [esp+0x40]
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 002DDC4A movss [esp+0x44], xmm1
        LoadSS(c, 1, R32(c.esp + 0x64u));  // 002DDC50 movss xmm1, dword ptr [esp+0x64]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 002DDC56 subss xmm1, [esp+0x3C]
        c.esi = c.esp + 0x44u;  // 002DDC5C lea esi, [esp+0x44]
        W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 002DDC60 movss [esp+0x48], xmm1
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DDC66 movss [esp+0x4C], xmm0
        CallAt(c, 0x002A11F0, 0x002DDC71);  // 002DDC6C call 0x002A11F0
        CallAt(c, 0x00297470, 0x002DDC76);  // 002DDC71 call 0x00297470
        W32(c.edi, c.xmm[0].u[0]);  // 002DDC76 movss [edi], xmm0
    }
    c.edi = R32(c.ebp + 0x24u);  // 002DDC7A mov edi, [ebp+0x24]
    if (c.edi != 0) {  // 002DDC7F jz 0x002DDCC9
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 002DDC81 movss xmm0, dword ptr [esp+0x38]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x50u);  // 002DDC87 subss xmm0, [esp+0x50]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DDC8D movss [esp+0x44], xmm0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002DDC93 movss xmm0, dword ptr [esp+0x3C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 002DDC99 subss xmm0, [esp+0x54]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002DDC9F movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 002DDCA5 movss xmm0, dword ptr [esp+0x40]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x58u);  // 002DDCAB subss xmm0, [esp+0x58]
        c.esi = c.esp + 0x44u;  // 002DDCB1 lea esi, [esp+0x44]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DDCB5 movss [esp+0x4C], xmm0
        CallAt(c, 0x002A11F0, 0x002DDCC0);  // 002DDCBB call 0x002A11F0
        CallAt(c, 0x00297470, 0x002DDCC5);  // 002DDCC0 call 0x00297470
        W32(c.edi, c.xmm[0].u[0]);  // 002DDCC5 movss [edi], xmm0
    }
    c.eax = 0x1u;  // 002DDCC9 mov eax, 0x01
    c.edi = Pop(c);  // 002DDCCE pop edi
    c.esi = Pop(c);  // 002DDCCF pop esi
    c.ebx = Pop(c);  // 002DDCD0 pop ebx
    c.esp = c.ebp;  // 002DDCD1 mov esp, ebp
    c.ebp = Pop(c);  // 002DDCD3 pop ebp
    return Ret(c);  // 002DDCD4 ret
loc_002DDCD5:
    c.eax = R32(0x950BCCu);  // 002DDCD5 mov eax, [0x00950BCC]
    if (c.eax == 0) goto loc_002DDD2D;  // 002DDCDC jz 0x002DDD2D
    c.edx = R32(0x9509A4u);  // 002DDCDE mov edx, [0x009509A4]
    Push(c, 0x0u);  // 002DDCE4 push 0x00
    Push(c, 0x1u);  // 002DDCE6 push 0x01
    Push(c, 0x1u);  // 002DDCE8 push 0x01
    Push(c, c.edx);  // 002DDCEA push edx
    c.eax = c.esp + 0x70u;  // 002DDCEB lea eax, [esp+0x70]
    Push(c, 0x82EB4Cu);  // 002DDCEF push 0x82EB4C
    Push(c, c.eax);  // 002DDCF4 push eax
    c.eax = c.esp + 0x50u;  // 002DDCF5 lea eax, [esp+0x50]
    CallAt(c, 0x002B2F20, 0x002DDCFE);  // 002DDCF9 call 0x002B2F20
    c.eax = R32(0x950BCCu);  // 002DDCFE mov eax, [0x00950BCC]
    c.esp = c.esp + 0x18u;  // 002DDD03 add esp, 0x18
    if (c.eax == 0) goto loc_002DDD2D;  // 002DDD08 jz 0x002DDD2D
    c.ecx = R32(0x9509A4u);  // 002DDD0A mov ecx, [0x009509A4]
    Push(c, 0x0u);  // 002DDD10 push 0x00
    Push(c, 0x1u);  // 002DDD12 push 0x01
    Push(c, 0x1u);  // 002DDD14 push 0x01
    Push(c, c.ecx);  // 002DDD16 push ecx
    Push(c, 0x82EB4Cu);  // 002DDD17 push 0x82EB4C
    c.edx = c.esp + 0x4Cu;  // 002DDD1C lea edx, [esp+0x4C]
    c.eax = c.esp + 0x64u;  // 002DDD20 lea eax, [esp+0x64]
loc_002DDD24:
    Push(c, c.edx);  // 002DDD24 push edx
loc_002DDD25:
    CallAt(c, 0x002B2F20, 0x002DDD2A);  // 002DDD25 call 0x002B2F20
    c.esp = c.esp + 0x18u;  // 002DDD2A add esp, 0x18
loc_002DDD2D:
    c.eax = R32(c.ebp + 0x28u);  // 002DDD2D mov eax, [ebp+0x28]
    if (c.eax != 0) goto loc_002DCF6B;  // 002DDD32 jnz 0x002DCF6B
    c.eax = R32(c.ebp + 0x1Cu);  // 002DDD38 mov eax, [ebp+0x1C]
    ua = c.eax;
    c.xmm[0] = X86Xmm{};  // 002DDD3D xorps xmm0, xmm0
    if (ua != 0) {  // 002DDD40 jz 0x002DDD46
        W32(c.eax, c.xmm[0].u[0]);  // 002DDD42 movss [eax], xmm0
    }
    c.eax = R32(c.ebp + 0x20u);  // 002DDD46 mov eax, [ebp+0x20]
    if (c.eax != 0) {  // 002DDD4B jz 0x002DDD51
        W32(c.eax, c.xmm[0].u[0]);  // 002DDD4D movss [eax], xmm0
    }
    c.eax = R32(c.ebp + 0x24u);  // 002DDD51 mov eax, [ebp+0x24]
    if (c.eax != 0) {  // 002DDD56 jz 0x002DDD5C
        W32(c.eax, c.xmm[0].u[0]);  // 002DDD58 movss [eax], xmm0
    }
    c.edi = Pop(c);  // 002DDD5C pop edi
    c.esi = Pop(c);  // 002DDD5D pop esi
    c.eax = 0x1u;  // 002DDD5E mov eax, 0x01
    c.ebx = Pop(c);  // 002DDD63 pop ebx
    c.esp = c.ebp;  // 002DDD64 mov esp, ebp
    c.ebp = Pop(c);  // 002DDD66 pop ebp
    return Ret(c);  // 002DDD67 ret
}

// PM_CheckDuck (002EF090): () the player's stance: the bounds and view height taken from the stance settings, death and mounted cases first, then prone, crouch and stand asked for by the buttons, each tried by a trace or BG_CheckProneValid and refused with an event when there is no room, and the view height moved on (PM_ViewHeightAdjust)
void PM_CheckDuck(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002EF090 push ebp
    c.ebp = c.esp;  // 002EF091 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EF093 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 002EF096 sub esp, 0x84
    Push(c, c.ebx);  // 002EF09C push ebx
    Push(c, c.esi);  // 002EF09D push esi
    c.esi = R32(0x92EFF4u);  // 002EF09E mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002EF0A4 mov eax, [esi]
    Push(c, c.edi);  // 002EF0A6 push edi
    c.edi = 0u;  // 002EF0A7 xor edi, edi
    W32(c.esp + 0x80u, c.edi);  // 002EF0A9 mov [esp+0x80], edi
    W32(c.esp + 0x84u, c.edi);  // 002EF0B0 mov [esp+0x84], edi
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF0B7 mov ecx, [eax+0x2C]
    c.eax = R32(c.eax + 0x408u);  // 002EF0BA mov eax, [eax+0x408]
    W32(c.esi + 0x100u, c.eax);  // 002EF0C0 mov [esi+0x100], eax
    c.ecx = c.ecx & 0x1u;  // 002EF0C6 and ecx, 0x01
    W32(c.esp + 0x18u, c.ecx);  // 002EF0C9 mov [esp+0x18], ecx
    c.ecx = R32(c.esi);  // 002EF0CD mov ecx, [esi]
    c.edx = R32(c.ecx + 0x40Cu);  // 002EF0CF mov edx, [ecx+0x40C]
    W32(c.esi + 0x104u, c.edx);  // 002EF0D5 mov [esi+0x104], edx
    c.eax = R32(c.esi);  // 002EF0DB mov eax, [esi]
    c.ecx = R32(c.eax + 0x414u);  // 002EF0DD mov ecx, [eax+0x414]
    W32(c.esi + 0x110u, c.ecx);  // 002EF0E3 mov [esi+0x110], ecx
    c.edx = R32(c.esi);  // 002EF0E9 mov edx, [esi]
    c.eax = R32(c.edx + 0x418u);  // 002EF0EB mov eax, [edx+0x418]
    W32(c.esi + 0x114u, c.eax);  // 002EF0F1 mov [esi+0x114], eax
    c.ecx = R32(c.esi);  // 002EF0F7 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x410u);  // 002EF0F9 mov edx, [ecx+0x410]
    W32(c.esi + 0x108u, c.edx);  // 002EF0FF mov [esi+0x108], edx
    c.eax = R32(c.esi);  // 002EF105 mov eax, [esi]
    if (int32_t(R32(c.eax + 0x24u)) < int32_t(0x4u)) goto loc_002EF15C;  // 002EF10B jl 0x002EF15C
    c.eax = R32(c.eax + 0x41Cu);  // 002EF10D mov eax, [eax+0x41C]
    W32(c.esi + 0x118u, c.eax);  // 002EF113 mov [esi+0x118], eax
    c.eax = R32(c.esi);  // 002EF119 mov eax, [esi]
    c.ecx = R32(c.eax + 0x42Cu);  // 002EF11B mov ecx, [eax+0x42C]
    W32(c.eax + 0xA8u, c.ecx);  // 002EF121 mov [eax+0xA8], ecx
    c.eax = R32(c.esi);  // 002EF127 mov eax, [esi]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) != 0) {  // 002EF12D jz 0x002EF13D
        c.edx = R32(c.esi + 0x134u);  // 002EF12F mov edx, [esi+0x134]
        W32(c.esi + 0x130u, c.edx);  // 002EF135 mov [esi+0x130], edx
        goto loc_002EF149;  // 002EF13B jmp 0x002EF149
    }
    c.ecx = R32(c.esi + 0x138u);  // 002EF13D mov ecx, [esi+0x138]
    W32(c.esi + 0x130u, c.ecx);  // 002EF143 mov [esi+0x130], ecx
loc_002EF149:
    W32(c.eax + 0xC0u, R32(c.eax + 0xC0u) | 0x10u);  // 002EF149 or dword ptr [eax+0xC0], 0x10
    CallAt(c, 0x002ED090, 0x002EF155);  // 002EF150 call 0x002ED090
    c.edi = Pop(c);  // 002EF155 pop edi
    c.esi = Pop(c);  // 002EF156 pop esi
    c.ebx = Pop(c);  // 002EF157 pop ebx
    c.esp = c.ebp;  // 002EF158 mov esp, ebp
    c.ebp = Pop(c);  // 002EF15A pop ebp
    return Ret(c);  // 002EF15B ret
loc_002EF15C:
    c.ecx = R32(c.eax + 0xC0u);  // 002EF15C mov ecx, [eax+0xC0]
    if ((c.ecx & 0x100000u) == 0) goto loc_002EF1E8;  // 002EF168 jz 0x002EF1E8
    if ((c.ecx & 0x400000u) != 0) goto loc_002EF1E8;  // 002EF170 jnz 0x002EF1E8
    c.edx = R32(c.eax + 0x41Cu);  // 002EF172 mov edx, [eax+0x41C]
    W32(c.esi + 0x118u, c.edx);  // 002EF178 mov [esi+0x118], edx
    c.eax = R32(c.esi);  // 002EF17E mov eax, [esi]
    c.ecx = R32(c.eax + 0x428u);  // 002EF180 mov ecx, [eax+0x428]
    W32(c.eax + 0xA8u, c.ecx);  // 002EF186 mov [eax+0xA8], ecx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x9u)));  // 002EF18C mov dl, byte ptr [esi+0x09]
    c.eax = R32(c.esi);  // 002EF18F mov eax, [esi]
    SetLow8(c.edx, (c.edx & 0xFF) & 0xBFu);  // 002EF191 and dl, 0xBF
    W8(c.esi + 0x9u, uint8_t((c.edx & 0xFF)));  // 002EF194 mov byte ptr [esi+0x09], dl
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFFCu);  // 002EF197 and dword ptr [eax+0x2C], 0xFFFFFFFC
    c.eax = R32(c.esi);  // 002EF19B mov eax, [esi]
    c.edx = R32(c.eax + 0xC4u);  // 002EF19D mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002EF1A3 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xC8u, 0x8Eu);  // 002EF1A6 mov dword ptr [eax+edx*4+0xC8], 0x8E
    c.ecx = R32(c.eax + 0xC4u);  // 002EF1B1 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002EF1B7 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xD8u, c.edi);  // 002EF1BA mov [eax+ecx*4+0xD8], edi
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002EF1C1 inc [eax+0xC4]
    c.edx = R32(c.esi + 0x138u);  // 002EF1C7 mov edx, [esi+0x138]
    W32(c.esi + 0x130u, c.edx);  // 002EF1CD mov [esi+0x130], edx
    c.esi = R32(c.esi);  // 002EF1D3 mov esi, [esi]
    W32(c.esi + 0xC0u, R32(c.esi + 0xC0u) | 0x10u);  // 002EF1D5 or dword ptr [esi+0xC0], 0x10
    CallAt(c, 0x002ED090, 0x002EF1E1);  // 002EF1DC call 0x002ED090
    c.edi = Pop(c);  // 002EF1E1 pop edi
    c.esi = Pop(c);  // 002EF1E2 pop esi
    c.ebx = Pop(c);  // 002EF1E3 pop ebx
    c.esp = c.ebp;  // 002EF1E4 mov esp, ebp
    c.ebp = Pop(c);  // 002EF1E6 pop ebp
    return Ret(c);  // 002EF1E7 ret
loc_002EF1E8:
    if ((c.ecx & 0x106000u) == 0) goto loc_002EF226;  // 002EF1EE jz 0x002EF226
    c.edx = c.ecx;  // 002EF1F0 mov edx, ecx
    c.edx = c.edx & 0x2000u;  // 002EF1F2 and edx, 0x2000
    if (c.edx != 0) {  // 002EF1F8 jz 0x002EF204
        if ((((c.ecx >> 8) & 0xFF) & 0x40u) != 0) goto loc_002EF20D;  // 002EF1FD jnz 0x002EF20D
        goto loc_002EF472;  // 002EF1FF jmp 0x002EF472
    }
    if ((((c.ecx >> 8) & 0xFF) & 0x40u) == 0) goto loc_002EF57B;  // 002EF207 jz 0x002EF57B
loc_002EF20D:
    if (c.edx != c.edi) goto loc_002EF57B;  // 002EF20F jnz 0x002EF57B
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x2u);  // 002EF215 or dword ptr [eax+0x2C], 0x02
    c.eax = R32(c.esi);  // 002EF219 mov eax, [esi]
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF21B mov ecx, [eax+0x2C]
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 002EF21E and ecx, 0xFFFFFFFE
    goto loc_002EF581;  // 002EF221 jmp 0x002EF581
loc_002EF226:
    c.edx = R32(c.eax + 0x2Cu);  // 002EF226 mov edx, [eax+0x2C]
    if ((((c.edx >> 8) & 0xFF) & 0x40u) != 0) goto loc_002EF584;  // 002EF22C jnz 0x002EF584
    if (((c.edx & 0xFF) & 0x20u) != 0) {  // 002EF235 jz 0x002EF255
        c.ebx = R32(0x95F4D8u);  // 002EF237 mov ebx, [0x0095F4D8]
        c.edi = R32(c.eax + 0x80u);  // 002EF23D mov edi, [eax+0x80]
        c.edi = R32(c.ebx + c.edi * 4);  // 002EF243 mov edi, [ebx+edi*4]
        if (R32(c.edi + 0x98u) == 0x3u) goto loc_002EF584;  // 002EF24D jz 0x002EF584
        c.edi = 0u;  // 002EF253 xor edi, edi
    }
    if (R32(c.eax + 0x24u) == 0x1u) goto loc_002EF6F6;  // 002EF259 jz 0x002EF6F6
    if ((c.ecx & 0x400000u) != 0) goto loc_002EF6F6;  // 002EF265 jnz 0x002EF6F6
    ua = (c.edx & 0xFF); ub = 0x10u;
    c.ebx = 0x8Eu;  // 002EF26E mov ebx, 0x8E
    if ((ua & ub) == 0) goto loc_002EF2A9;  // 002EF273 jz 0x002EF2A9
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x9u)));  // 002EF275 mov cl, byte ptr [esi+0x09]
    if (((c.ecx & 0xFF) & 0xC0u) == 0) goto loc_002EF2A9;  // 002EF27B jz 0x002EF2A9
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x3Fu);  // 002EF27D and cl, 0x3F
    W8(c.esi + 0x9u, uint8_t((c.ecx & 0xFF)));  // 002EF280 mov byte ptr [esi+0x09], cl
    c.ecx = R32(c.eax + 0xC4u);  // 002EF283 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002EF289 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, c.ebx);  // 002EF28C mov [eax+ecx*4+0xC8], ebx
    c.edx = R32(c.eax + 0xC4u);  // 002EF293 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002EF299 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, c.edi);  // 002EF29C mov [eax+edx*4+0xD8], edi
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002EF2A3 inc [eax+0xC4]
loc_002EF2A9:
    c.eax = R32(c.esi);  // 002EF2A9 mov eax, [esi]
    c.eax = R32(c.eax + 0x2Cu);  // 002EF2AB mov eax, [eax+0x2C]
    c.eax = c.eax & 0x380000u;  // 002EF2AE and eax, 0x380000
    ua = c.eax;
    c.edi = 0x90u;  // 002EF2B3 mov edi, 0x90
    if (ua == 0) goto loc_002EF378;  // 002EF2B8 jz 0x002EF378
    if (c.eax == 0x380000u) {  // 002EF2C3 jnz 0x002EF2D4
        Push(c, 0x836898u);  // 002EF2C5 push 0x836898
        Push(c, 0x1u);  // 002EF2CA push 0x01
        CallAt(c, 0x002938F0, 0x002EF2D1);  // 002EF2CC call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002EF2D1 add esp, 0x08
    }
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x9u)));  // 002EF2D4 mov dl, byte ptr [esi+0x09]
    ua = (c.edx & 0xFF); ub = 0x40u;
    c.eax = R32(c.esi);  // 002EF2DA mov eax, [esi]
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF2DC mov ecx, [eax+0x2C]
    if ((ua & ub) == 0) goto loc_002EF306;  // 002EF2DF jz 0x002EF306
    if ((c.ecx & 0x200000u) == 0) goto loc_002EF378;  // 002EF2E7 jz 0x002EF378
    if (((c.ecx & 0xFF) & 0x3u) == 0) {  // 002EF2F0 jnz 0x002EF2FA
        if ((c.ecx & 0x80000u) == 0) goto loc_002EF302;  // 002EF2F8 jz 0x002EF302
    }
    if ((c.ecx & 0x100000u) == 0) goto loc_002EF34C;  // 002EF300 jz 0x002EF34C
loc_002EF302:
    c.ecx = c.ebx;  // 002EF302 mov ecx, ebx
    goto loc_002EF351;  // 002EF304 jmp 0x002EF351
loc_002EF306:
    if (int8_t((c.edx & 0xFF)) >= 0) goto loc_002EF32B;  // 002EF308 jns 0x002EF32B
    if ((c.ecx & 0x100000u) == 0) goto loc_002EF378;  // 002EF310 jz 0x002EF378
    if (((c.ecx & 0xFF) & 0x3u) == 0) {  // 002EF315 jnz 0x002EF31F
        if ((c.ecx & 0x200000u) == 0) goto loc_002EF327;  // 002EF31D jz 0x002EF327
    }
    if ((c.ecx & 0x80000u) == 0) goto loc_002EF302;  // 002EF325 jz 0x002EF302
loc_002EF327:
    c.ecx = c.edi;  // 002EF327 mov ecx, edi
    goto loc_002EF351;  // 002EF329 jmp 0x002EF351
loc_002EF32B:
    if ((c.ecx & 0x80000u) == 0) goto loc_002EF378;  // 002EF331 jz 0x002EF378
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 002EF336 jz 0x002EF340
        if ((c.ecx & 0x200000u) == 0) goto loc_002EF348;  // 002EF33E jz 0x002EF348
    }
    if ((c.ecx & 0x100000u) == 0) goto loc_002EF34C;  // 002EF346 jz 0x002EF34C
loc_002EF348:
    c.ecx = c.edi;  // 002EF348 mov ecx, edi
    goto loc_002EF351;  // 002EF34A jmp 0x002EF351
loc_002EF34C:
    c.ecx = 0x8Fu;  // 002EF34C mov ecx, 0x8F
loc_002EF351:
    SetLow8(c.edx, (c.edx & 0xFF) & 0x3Fu);  // 002EF351 and dl, 0x3F
    ua = c.ecx; ub = c.edi;
    W8(c.esi + 0x9u, uint8_t((c.edx & 0xFF)));  // 002EF356 mov byte ptr [esi+0x09], dl
    if (ua == ub) {  // 002EF359 jnz 0x002EF360
        SetLow8(c.edx, (c.edx & 0xFF) | 0x40u);  // 002EF35B or dl, 0x40
        goto loc_002EF36B;  // 002EF35E jmp 0x002EF36B
    }
    if (c.ecx != 0x8Fu) goto loc_002EF36E;  // 002EF366 jnz 0x002EF36E
    SetLow8(c.edx, (c.edx & 0xFF) | 0x80u);  // 002EF368 or dl, 0x80
loc_002EF36B:
    W8(c.esi + 0x9u, uint8_t((c.edx & 0xFF)));  // 002EF36B mov byte ptr [esi+0x09], dl
loc_002EF36E:
    Push(c, 0x0u);  // 002EF36E push 0x00
    CallAt(c, 0x002AD700, 0x002EF375);  // 002EF370 call 0x002AD700
    c.esp = c.esp + 0x4u;  // 002EF375 add esp, 0x04
loc_002EF378:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x9u)));  // 002EF378 mov al, byte ptr [esi+0x09]
    if (((c.eax & 0xFF) & 0x40u) == 0) goto loc_002EF483;  // 002EF37D jz 0x002EF483
    c.eax = R32(c.esi);  // 002EF383 mov eax, [esi]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) != 0) goto loc_002EF470;  // 002EF389 jnz 0x002EF470
    c.ecx = R32(c.eax + 0x60u);  // 002EF38F mov ecx, [eax+0x60]
    if (c.ecx == 0) goto loc_002EF3EE;  // 002EF394 jz 0x002EF3EE
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x121u)));  // 002EF396 mov dl, byte ptr [esi+0x121]
    if ((c.edx & 0xFF) != 0) goto loc_002EF3EE;  // 002EF39E jnz 0x002EF3EE
    Push(c, 0x42700000u);  // 002EF3A0 push 0x42700000
    W32(c.esp + 0x20u, c.ecx);  // 002EF3A5 mov [esp+0x20], ecx
    c.ecx = R32(c.esi + 0x138u);  // 002EF3A9 mov ecx, [esi+0x138]
    Push(c, c.ecx);  // 002EF3AF push ecx
    c.edx = c.eax + 0x4E0u;  // 002EF3B0 lea edx, [eax+0x4E0]
    Push(c, c.edx);  // 002EF3B6 push edx
    c.ecx = c.eax + 0x4DCu;  // 002EF3B7 lea ecx, [eax+0x4DC]
    Push(c, c.ecx);  // 002EF3BD push ecx
    c.ecx = R32(c.eax + 0xA0u);  // 002EF3BE mov ecx, [eax+0xA0]
    c.edx = c.eax + 0x4D8u;  // 002EF3C4 lea edx, [eax+0x4D8]
    Push(c, c.edx);  // 002EF3CA push edx
    c.edx = R32(c.eax + 0x7Cu);  // 002EF3CB mov edx, [eax+0x7C]
    Push(c, c.ecx);  // 002EF3CE push ecx
    Push(c, 0x41F00000u);  // 002EF3CF push 0x41F00000
    Push(c, c.eax);  // 002EF3D4 push eax
    Push(c, c.edx);  // 002EF3D5 push edx
    c.eax = 0u;  // 002EF3D6 xor eax, eax
    CallAt(c, 0x002DC6F0, 0x002EF3DD);  // 002EF3D8 call 0x002DC6F0
    c.esi = R32(0x92EFF4u);  // 002EF3DD mov esi, [0x0092EFF4]
    c.esp = c.esp + 0x24u;  // 002EF3E3 add esp, 0x24
    if (c.eax != 0) goto loc_002EF470;  // 002EF3E8 jnz 0x002EF470
loc_002EF3EE:
    c.eax = R32(c.esi);  // 002EF3EE mov eax, [esi]
    c.ecx = R32(c.eax + 0x60u);  // 002EF3F0 mov ecx, [eax+0x60]
    if (c.ecx == 0) goto loc_002EF584;  // 002EF3F5 jz 0x002EF584
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x8000u);  // 002EF3FB or dword ptr [eax+0x2C], 0x8000
    if ((uint32_t(R8(c.esi + 0x9u)) & 0x2u) != 0) goto loc_002EF584;  // 002EF406 jnz 0x002EF584
    c.eax = R32(c.esi);  // 002EF40C mov eax, [esi]
    ua = uint32_t(R8(c.eax + 0x2Cu)); ub = 0x2u;
    c.ecx = R32(c.eax + 0xC4u);  // 002EF412 mov ecx, [eax+0xC4]
    if ((ua & ub) != 0) {  // 002EF418 jz 0x002EF447
        c.ecx = c.ecx & 0x3u;  // 002EF41A and ecx, 0x03
        W32(c.eax + c.ecx * 4 + 0xC8u, 0x8Fu);  // 002EF41D mov dword ptr [eax+ecx*4+0xC8], 0x8F
        c.edx = R32(c.eax + 0xC4u);  // 002EF428 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002EF42E and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002EF431 mov dword ptr [eax+edx*4+0xD8], 0x00
        W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002EF43C inc [eax+0xC4]
        goto loc_002EF584;  // 002EF442 jmp 0x002EF584
    }
    c.ecx = c.ecx & 0x3u;  // 002EF447 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, c.ebx);  // 002EF44A mov [eax+ecx*4+0xC8], ebx
    c.edx = R32(c.eax + 0xC4u);  // 002EF451 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002EF457 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002EF45A mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002EF465 inc [eax+0xC4]
    goto loc_002EF584;  // 002EF46B jmp 0x002EF584
loc_002EF470:
    c.eax = R32(c.esi);  // 002EF470 mov eax, [esi]
loc_002EF472:
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x1u);  // 002EF472 or dword ptr [eax+0x2C], 0x01
    c.eax = R32(c.esi);  // 002EF476 mov eax, [esi]
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF478 mov ecx, [eax+0x2C]
    c.ecx = c.ecx & 0xFFFFFFFDu;  // 002EF47B and ecx, 0xFFFFFFFD
    goto loc_002EF581;  // 002EF47E jmp 0x002EF581
loc_002EF483:
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esi);  // 002EF485 mov eax, [esi]
    if (int8_t(ua) < 0) {  // 002EF487 jns 0x002EF522
        if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) == 0) goto loc_002EF79A;  // 002EF491 jz 0x002EF79A
        LoadSS(c, 0, R32(0x83EC30u));  // 002EF497 movss xmm0, dword ptr [0x0083EC30]
        W32(c.esi + 0x118u, c.xmm[0].u[0]);  // 002EF49F movss [esi+0x118], xmm0
        c.eax = R32(c.esi);  // 002EF4A7 mov eax, [esi]
        c.ecx = R32(c.esi + 0x5Cu);  // 002EF4A9 mov ecx, [esi+0x5C]
        c.edx = R32(c.eax + 0x7Cu);  // 002EF4AC mov edx, [eax+0x7C]
        c.ecx = c.ecx & 0xFDFF3FFFu;  // 002EF4AF and ecx, 0xFDFF3FFF
        Push(c, c.ecx);  // 002EF4B5 push ecx
        Push(c, c.edx);  // 002EF4B6 push edx
        Push(c, c.eax);  // 002EF4B7 push eax
        c.ecx = c.esi + 0x110u;  // 002EF4B8 lea ecx, [esi+0x110]
        Push(c, c.ecx);  // 002EF4BE push ecx
        c.ecx = c.esi + 0x100u;  // 002EF4BF lea ecx, [esi+0x100]
        Push(c, c.ecx);  // 002EF4C5 push ecx
        Push(c, c.eax);  // 002EF4C6 push eax
        c.eax = c.esp + 0x68u;  // 002EF4C7 lea eax, [esp+0x68]
        Push(c, c.eax);  // 002EF4CB push eax
        CallAt(c, R32(c.esi + 0x138u), 0x002EF4D2);  // 002EF4CC call [esi+0x138]
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xA8u)));  // 002EF4D2 mov al, byte ptr [esp+0xA8]
        c.esi = R32(0x92EFF4u);  // 002EF4D9 mov esi, [0x0092EFF4]
        c.esp = c.esp + 0x1Cu;  // 002EF4DF add esp, 0x1C
        if ((c.eax & 0xFF) == 0) goto loc_002EF792;  // 002EF4E4 jz 0x002EF792
        if ((uint32_t(R8(c.esi + 0x9u)) & 0x2u) != 0) goto loc_002EF584;  // 002EF4EE jnz 0x002EF584
        c.eax = R32(c.esi);  // 002EF4F4 mov eax, [esi]
        c.ecx = R32(c.eax + 0xC4u);  // 002EF4F6 mov ecx, [eax+0xC4]
        c.ecx = c.ecx & 0x3u;  // 002EF4FC and ecx, 0x03
        W32(c.eax + c.ecx * 4 + 0xC8u, c.edi);  // 002EF4FF mov [eax+ecx*4+0xC8], edi
        c.edx = R32(c.eax + 0xC4u);  // 002EF506 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002EF50C and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002EF50F mov dword ptr [eax+edx*4+0xD8], 0x00
        W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002EF51A inc [eax+0xC4]
        goto loc_002EF584;  // 002EF520 jmp 0x002EF584
    }
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF522 mov ecx, [eax+0x2C]
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_002EF656;  // 002EF528 jz 0x002EF656
    c.eax = R32(c.eax + 0x41Cu);  // 002EF52E mov eax, [eax+0x41C]
    W32(c.esi + 0x118u, c.eax);  // 002EF534 mov [esi+0x118], eax
    c.eax = R32(c.esi);  // 002EF53A mov eax, [esi]
    c.ecx = R32(c.esi + 0x5Cu);  // 002EF53C mov ecx, [esi+0x5C]
    c.edx = R32(c.eax + 0x7Cu);  // 002EF53F mov edx, [eax+0x7C]
    c.ecx = c.ecx & 0xFDFF3FFFu;  // 002EF542 and ecx, 0xFDFF3FFF
    Push(c, c.ecx);  // 002EF548 push ecx
    Push(c, c.edx);  // 002EF549 push edx
    Push(c, c.eax);  // 002EF54A push eax
    c.ecx = c.esi + 0x110u;  // 002EF54B lea ecx, [esi+0x110]
    Push(c, c.ecx);  // 002EF551 push ecx
    c.ecx = c.esi + 0x100u;  // 002EF552 lea ecx, [esi+0x100]
    Push(c, c.ecx);  // 002EF558 push ecx
    Push(c, c.eax);  // 002EF559 push eax
    c.eax = c.esp + 0x68u;  // 002EF55A lea eax, [esp+0x68]
    Push(c, c.eax);  // 002EF55E push eax
    CallAt(c, R32(c.esi + 0x138u), 0x002EF565);  // 002EF55F call [esi+0x138]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA8u)));  // 002EF565 mov al, byte ptr [esp+0xA8]
    c.esp = c.esp + 0x1Cu;  // 002EF56C add esp, 0x1C
    if ((c.eax & 0xFF) != 0) goto loc_002EF5C3;  // 002EF571 jnz 0x002EF5C3
    c.esi = R32(0x92EFF4u);  // 002EF573 mov esi, [0x0092EFF4]
loc_002EF579:
    c.eax = R32(c.esi);  // 002EF579 mov eax, [esi]
loc_002EF57B:
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF57B mov ecx, [eax+0x2C]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 002EF57E and ecx, 0xFFFFFFFC
loc_002EF581:
    W32(c.eax + 0x2Cu, c.ecx);  // 002EF581 mov [eax+0x2C], ecx
loc_002EF584:
    c.eax = R32(c.esi);  // 002EF584 mov eax, [esi]
    c.ecx = R32(c.eax + 0xB0u);  // 002EF586 mov ecx, [eax+0xB0]
    if (c.ecx != 0) goto loc_002EF847;  // 002EF58E jnz 0x002EF847
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF594 mov ecx, [eax+0x2C]
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_002EF812;  // 002EF59A jz 0x002EF812
    c.ecx = R32(c.eax + 0xA8u);  // 002EF5A0 mov ecx, [eax+0xA8]
    if (c.ecx != R32(c.eax + 0x428u)) goto loc_002EF7A5;  // 002EF5AC jnz 0x002EF7A5
    c.edx = R32(c.eax + 0x424u);  // 002EF5B2 mov edx, [eax+0x424]
    W32(c.eax + 0xA8u, c.edx);  // 002EF5B8 mov [eax+0xA8], edx
    goto loc_002EF847;  // 002EF5BE jmp 0x002EF847
loc_002EF5C3:
    c.eax = R32(0x92EFF4u);  // 002EF5C3 mov eax, [0x0092EFF4]
    LoadSS(c, 0, R32(0x83EC30u));  // 002EF5C8 movss xmm0, dword ptr [0x0083EC30]
    W32(c.eax + 0x118u, c.xmm[0].u[0]);  // 002EF5D0 movss [eax+0x118], xmm0
    c.ecx = R32(c.eax);  // 002EF5D8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x5Cu);  // 002EF5DA mov edx, [eax+0x5C]
    c.edx = c.edx & 0xFDFF3FFFu;  // 002EF5DD and edx, 0xFDFF3FFF
    Push(c, c.edx);  // 002EF5E3 push edx
    c.edx = R32(c.ecx + 0x7Cu);  // 002EF5E4 mov edx, [ecx+0x7C]
    Push(c, c.edx);  // 002EF5E7 push edx
    Push(c, c.ecx);  // 002EF5E8 push ecx
    c.edx = c.eax + 0x110u;  // 002EF5E9 lea edx, [eax+0x110]
    Push(c, c.edx);  // 002EF5EF push edx
    c.edx = c.eax + 0x100u;  // 002EF5F0 lea edx, [eax+0x100]
    Push(c, c.edx);  // 002EF5F6 push edx
    Push(c, c.ecx);  // 002EF5F7 push ecx
    c.ecx = c.esp + 0x68u;  // 002EF5F8 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 002EF5FC push ecx
    CallAt(c, R32(c.eax + 0x138u), 0x002EF603);  // 002EF5FD call [eax+0x138]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA8u)));  // 002EF603 mov al, byte ptr [esp+0xA8]
    c.esi = R32(0x92EFF4u);  // 002EF60A mov esi, [0x0092EFF4]
    c.esp = c.esp + 0x1Cu;  // 002EF610 add esp, 0x1C
    if ((c.eax & 0xFF) == 0) goto loc_002EF792;  // 002EF615 jz 0x002EF792
    if ((uint32_t(R8(c.esi + 0x9u)) & 0x2u) != 0) goto loc_002EF584;  // 002EF61F jnz 0x002EF584
    c.eax = R32(c.esi);  // 002EF625 mov eax, [esi]
    c.edx = R32(c.eax + 0xC4u);  // 002EF627 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002EF62D and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xC8u, c.edi);  // 002EF630 mov [eax+edx*4+0xC8], edi
    c.ecx = R32(c.eax + 0xC4u);  // 002EF637 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002EF63D and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xD8u, 0x0u);  // 002EF640 mov dword ptr [eax+ecx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002EF64B inc [eax+0xC4]
    goto loc_002EF584;  // 002EF651 jmp 0x002EF584
loc_002EF656:
    if (((c.ecx & 0xFF) & 0x2u) == 0) goto loc_002EF584;  // 002EF659 jz 0x002EF584
    c.edx = R32(c.eax + 0x41Cu);  // 002EF65F mov edx, [eax+0x41C]
    W32(c.esi + 0x118u, c.edx);  // 002EF665 mov [esi+0x118], edx
    c.eax = R32(c.esi);  // 002EF66B mov eax, [esi]
    c.ecx = R32(c.esi + 0x5Cu);  // 002EF66D mov ecx, [esi+0x5C]
    c.edx = R32(c.eax + 0x7Cu);  // 002EF670 mov edx, [eax+0x7C]
    c.ecx = c.ecx & 0xFDFF3FFFu;  // 002EF673 and ecx, 0xFDFF3FFF
    Push(c, c.ecx);  // 002EF679 push ecx
    Push(c, c.edx);  // 002EF67A push edx
    Push(c, c.eax);  // 002EF67B push eax
    c.ecx = c.esi + 0x110u;  // 002EF67C lea ecx, [esi+0x110]
    Push(c, c.ecx);  // 002EF682 push ecx
    c.ecx = c.esi + 0x100u;  // 002EF683 lea ecx, [esi+0x100]
    Push(c, c.ecx);  // 002EF689 push ecx
    Push(c, c.eax);  // 002EF68A push eax
    c.eax = c.esp + 0x68u;  // 002EF68B lea eax, [esp+0x68]
    Push(c, c.eax);  // 002EF68F push eax
    CallAt(c, R32(c.esi + 0x138u), 0x002EF696);  // 002EF690 call [esi+0x138]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA8u)));  // 002EF696 mov al, byte ptr [esp+0xA8]
    c.esi = R32(0x92EFF4u);  // 002EF69D mov esi, [0x0092EFF4]
    c.esp = c.esp + 0x1Cu;  // 002EF6A3 add esp, 0x1C
    if ((c.eax & 0xFF) == 0) {  // 002EF6A8 jnz 0x002EF6B7
        c.eax = R32(c.esi);  // 002EF6AA mov eax, [esi]
        c.ecx = R32(c.eax + 0x2Cu);  // 002EF6AC mov ecx, [eax+0x2C]
        c.ecx = c.ecx & 0xFFFFFFFDu;  // 002EF6AF and ecx, 0xFFFFFFFD
        goto loc_002EF581;  // 002EF6B2 jmp 0x002EF581
    }
    if ((uint32_t(R8(c.esi + 0x9u)) & 0x2u) != 0) goto loc_002EF584;  // 002EF6BB jnz 0x002EF584
    c.eax = R32(c.esi);  // 002EF6C1 mov eax, [esi]
    c.ecx = R32(c.eax + 0xC4u);  // 002EF6C3 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002EF6C9 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0x8Fu);  // 002EF6CC mov dword ptr [eax+ecx*4+0xC8], 0x8F
    c.edx = R32(c.eax + 0xC4u);  // 002EF6D7 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002EF6DD and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002EF6E0 mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002EF6EB inc [eax+0xC4]
    goto loc_002EF584;  // 002EF6F1 jmp 0x002EF584
loc_002EF6F6:
    c.edx = c.edx & 0x180000u;  // 002EF6F6 and edx, 0x180000
    if (c.edx == 0) {  // 002EF6FC jnz 0x002EF708
        if ((uint32_t(R8(c.esi + 0x9u)) & 0x40u) == 0) goto loc_002EF788;  // 002EF702 jz 0x002EF788
    }
    if (c.edx == 0x180000u) {  // 002EF70E jnz 0x002EF71F
        Push(c, 0x8368C0u);  // 002EF710 push 0x8368C0
        Push(c, 0x1u);  // 002EF715 push 0x01
        CallAt(c, 0x002938F0, 0x002EF71C);  // 002EF717 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002EF71C add esp, 0x08
    }
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x9u)));  // 002EF71F mov dl, byte ptr [esi+0x09]
    ua = (c.edx & 0xFF); ub = 0x40u;
    c.eax = R32(c.esi);  // 002EF725 mov eax, [esi]
    if ((ua & ub) == 0) goto loc_002EF748;  // 002EF727 jz 0x002EF748
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF729 mov ecx, [eax+0x2C]
    if (((c.ecx & 0xFF) & 0x3u) == 0) {  // 002EF72F jnz 0x002EF739
        if ((c.ecx & 0x80000u) == 0) goto loc_002EF741;  // 002EF737 jz 0x002EF741
    }
    if ((c.ecx & 0x100000u) == 0) goto loc_002EF766;  // 002EF73F jz 0x002EF766
loc_002EF741:
    c.ecx = 0x8Eu;  // 002EF741 mov ecx, 0x8E
    goto loc_002EF76B;  // 002EF746 jmp 0x002EF76B
loc_002EF748:
    ua = (c.edx & 0xFF);
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF74A mov ecx, [eax+0x2C]
    if (int8_t(ua) < 0) {  // 002EF74D jns 0x002EF75E
        if ((c.ecx & 0x100000u) == 0) goto loc_002EF788;  // 002EF755 jz 0x002EF788
        c.ecx = 0x8Eu;  // 002EF757 mov ecx, 0x8E
        goto loc_002EF76B;  // 002EF75C jmp 0x002EF76B
    }
    if ((c.ecx & 0x80000u) == 0) goto loc_002EF788;  // 002EF764 jz 0x002EF788
loc_002EF766:
    c.ecx = 0x8Fu;  // 002EF766 mov ecx, 0x8F
loc_002EF76B:
    SetLow8(c.edx, (c.edx & 0xFF) & 0x3Fu);  // 002EF76B and dl, 0x3F
    ua = c.ecx; ub = 0x8Fu;
    W8(c.esi + 0x9u, uint8_t((c.edx & 0xFF)));  // 002EF774 mov byte ptr [esi+0x09], dl
    if (ua == ub) {  // 002EF777 jnz 0x002EF77F
        SetLow8(c.edx, (c.edx & 0xFF) | 0x80u);  // 002EF779 or dl, 0x80
        W8(c.esi + 0x9u, uint8_t((c.edx & 0xFF)));  // 002EF77C mov byte ptr [esi+0x09], dl
    }
    Push(c, c.edi);  // 002EF77F push edi
    CallAt(c, 0x002AD700, 0x002EF785);  // 002EF780 call 0x002AD700
    c.esp = c.esp + 0x4u;  // 002EF785 add esp, 0x04
loc_002EF788:
    if ((uint32_t(R8(c.esi + 0x9u)) & 0xC0u) == 0) goto loc_002EF579;  // 002EF78C jz 0x002EF579
loc_002EF792:
    c.eax = R32(c.esi);  // 002EF792 mov eax, [esi]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFFEu);  // 002EF794 and dword ptr [eax+0x2C], 0xFFFFFFFE
    c.eax = R32(c.esi);  // 002EF798 mov eax, [esi]
loc_002EF79A:
    c.ecx = R32(c.eax + 0x2Cu);  // 002EF79A mov ecx, [eax+0x2C]
    c.ecx = c.ecx | 0x2u;  // 002EF79D or ecx, 0x02
    goto loc_002EF581;  // 002EF7A0 jmp 0x002EF581
loc_002EF7A5:
    if (R32(0x950BCCu) == 0x2u) {  // 002EF7AC jnz 0x002EF7E8
        c.edx = R32(c.esi + 0x138u);  // 002EF7AE mov edx, [esi+0x138]
        c.ecx = R32(c.eax + 0x60u);  // 002EF7B4 mov ecx, [eax+0x60]
        Push(c, 0x42700000u);  // 002EF7B7 push 0x42700000
        Push(c, c.edx);  // 002EF7BC push edx
        c.edx = R32(c.eax + 0x7Cu);  // 002EF7BD mov edx, [eax+0x7C]
        Push(c, 0x0u);  // 002EF7C0 push 0x00
        Push(c, 0x0u);  // 002EF7C2 push 0x00
        Push(c, 0x0u);  // 002EF7C4 push 0x00
        W32(c.esp + 0x30u, c.ecx);  // 002EF7C6 mov [esp+0x30], ecx
        c.ecx = R32(c.eax + 0xA0u);  // 002EF7CA mov ecx, [eax+0xA0]
        Push(c, c.ecx);  // 002EF7D0 push ecx
        Push(c, 0x41F00000u);  // 002EF7D1 push 0x41F00000
        Push(c, c.eax);  // 002EF7D6 push eax
        Push(c, c.edx);  // 002EF7D7 push edx
        c.eax = 0u;  // 002EF7D8 xor eax, eax
        CallAt(c, 0x002DC6F0, 0x002EF7DF);  // 002EF7DA call 0x002DC6F0
        c.esi = R32(0x92EFF4u);  // 002EF7DF mov esi, [0x0092EFF4]
        c.esp = c.esp + 0x24u;  // 002EF7E5 add esp, 0x24
    }
    c.eax = R32(c.esi);  // 002EF7E8 mov eax, [esi]
    c.ecx = R32(c.eax + 0x420u);  // 002EF7EA mov ecx, [eax+0x420]
    if (R32(c.eax + 0xA8u) == c.ecx) goto loc_002EF847;  // 002EF7F6 jz 0x002EF847
    W32(c.eax + 0xA8u, c.ecx);  // 002EF7F8 mov [eax+0xA8], ecx
    c.eax = R32(c.esi);  // 002EF7FE mov eax, [esi]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x2000u);  // 002EF800 or dword ptr [eax+0x2C], 0x2000
    c.eax = R32(c.esi);  // 002EF807 mov eax, [esi]
    W32(c.eax + 0x30u, 0x708u);  // 002EF809 mov dword ptr [eax+0x30], 0x708
    goto loc_002EF847;  // 002EF810 jmp 0x002EF847
loc_002EF812:
    c.edx = R32(c.eax + 0xA8u);  // 002EF812 mov edx, [eax+0xA8]
    if (c.edx == R32(c.eax + 0x420u)) {  // 002EF81E jnz 0x002EF828
        c.ecx = R32(c.eax + 0x424u);  // 002EF820 mov ecx, [eax+0x424]
        goto loc_002EF841;  // 002EF826 jmp 0x002EF841
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 002EF82B jz 0x002EF83B
        c.edx = R32(c.eax + 0x424u);  // 002EF82D mov edx, [eax+0x424]
        W32(c.eax + 0xA8u, c.edx);  // 002EF833 mov [eax+0xA8], edx
        goto loc_002EF847;  // 002EF839 jmp 0x002EF847
    }
    c.ecx = R32(c.eax + 0x428u);  // 002EF83B mov ecx, [eax+0x428]
loc_002EF841:
    W32(c.eax + 0xA8u, c.ecx);  // 002EF841 mov [eax+0xA8], ecx
loc_002EF847:
    CallAt(c, 0x002ED090, 0x002EF84C);  // 002EF847 call 0x002ED090
    c.eax = R32(0x92EFF4u);  // 002EF84C mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002EF851 mov ecx, [eax]
    c.edx = R32(c.ecx + 0xA8u);  // 002EF853 mov edx, [ecx+0xA8]
    ua = c.edx; ub = R32(c.ecx + 0x424u);
    c.esi = 0xFFFFFFDFu;  // 002EF85F mov esi, 0xFFFFFFDF
    if (ua == ub) goto loc_002EF8A7;  // 002EF864 jz 0x002EF8A7
    if (c.edx != R32(c.ecx + 0x420u)) goto loc_002EF8E1;  // 002EF86C jnz 0x002EF8E1
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x3u) == 0) {  // 002EF872 jnz 0x002EF882
        c.edx = R32(c.ecx + 0x41Cu);  // 002EF874 mov edx, [ecx+0x41C]
        W32(c.eax + 0x118u, c.edx);  // 002EF87A mov [eax+0x118], edx
        goto loc_002EF892;  // 002EF880 jmp 0x002EF892
    }
    LoadSS(c, 0, R32(0x83EE38u));  // 002EF882 movss xmm0, dword ptr [0x0083EE38]
    W32(c.eax + 0x118u, c.xmm[0].u[0]);  // 002EF88A movss [eax+0x118], xmm0
loc_002EF892:
    c.ecx = R32(c.eax);  // 002EF892 mov ecx, [eax]
    W32(c.ecx + 0xC0u, R32(c.ecx + 0xC0u) | 0x40u);  // 002EF894 or dword ptr [ecx+0xC0], 0x40
    c.ecx = R32(c.eax);  // 002EF89B mov ecx, [eax]
    c.edx = R32(c.ecx + 0xC0u);  // 002EF89D mov edx, [ecx+0xC0]
    c.edx = c.edx & c.esi;  // 002EF8A3 and edx, esi
    goto loc_002EF8F8;  // 002EF8A5 jmp 0x002EF8F8
loc_002EF8A7:
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x3u) == 0) {  // 002EF8AB jnz 0x002EF8BB
        c.ecx = R32(c.ecx + 0x41Cu);  // 002EF8AD mov ecx, [ecx+0x41C]
        W32(c.eax + 0x118u, c.ecx);  // 002EF8B3 mov [eax+0x118], ecx
        goto loc_002EF8CB;  // 002EF8B9 jmp 0x002EF8CB
    }
    LoadSS(c, 0, R32(0x83EC30u));  // 002EF8BB movss xmm0, dword ptr [0x0083EC30]
    W32(c.eax + 0x118u, c.xmm[0].u[0]);  // 002EF8C3 movss [eax+0x118], xmm0
loc_002EF8CB:
    c.ecx = R32(c.eax);  // 002EF8CB mov ecx, [eax]
    W32(c.ecx + 0xC0u, R32(c.ecx + 0xC0u) | 0x20u);  // 002EF8CD or dword ptr [ecx+0xC0], 0x20
    c.ecx = R32(c.eax);  // 002EF8D4 mov ecx, [eax]
    c.edx = R32(c.ecx + 0xC0u);  // 002EF8D6 mov edx, [ecx+0xC0]
    c.edx = c.edx & 0xFFFFFFBFu;  // 002EF8DC and edx, 0xFFFFFFBF
    goto loc_002EF8F8;  // 002EF8DF jmp 0x002EF8F8
loc_002EF8E1:
    c.edx = R32(c.ecx + 0x41Cu);  // 002EF8E1 mov edx, [ecx+0x41C]
    W32(c.eax + 0x118u, c.edx);  // 002EF8E7 mov [eax+0x118], edx
    c.ecx = R32(c.eax);  // 002EF8ED mov ecx, [eax]
    c.edx = R32(c.ecx + 0xC0u);  // 002EF8EF mov edx, [ecx+0xC0]
    c.edx = c.edx & 0xFFFFFF9Fu;  // 002EF8F5 and edx, 0xFFFFFF9F
loc_002EF8F8:
    W32(c.ecx + 0xC0u, c.edx);  // 002EF8F8 mov [ecx+0xC0], edx
    c.ecx = R32(c.eax);  // 002EF8FE mov ecx, [eax]
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x1u) == 0) goto loc_002EFBC2;  // 002EF904 jz 0x002EFBC2
    c.edx = R32(c.eax + 0x134u);  // 002EF90A mov edx, [eax+0x134]
    W32(c.eax + 0x130u, c.edx);  // 002EF910 mov [eax+0x130], edx
    W32(c.ecx + 0xC0u, R32(c.ecx + 0xC0u) | 0x10u);  // 002EF916 or dword ptr [ecx+0xC0], 0x10
    c.ecx = R32(c.esp + 0x18u);  // 002EF91D mov ecx, [esp+0x18]
    if (c.ecx != 0) goto loc_002EFBD5;  // 002EF923 jnz 0x002EFBD5
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x18u)));  // 002EF929 mov cl, byte ptr [eax+0x18]
    if ((c.ecx & 0xFF) == 0) {  // 002EF92E jnz 0x002EF937
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x19u)));  // 002EF930 mov cl, byte ptr [eax+0x19]
        if ((c.ecx & 0xFF) == 0) goto loc_002EF945;  // 002EF935 jz 0x002EF945
    }
    c.ecx = R32(c.eax);  // 002EF937 mov ecx, [eax]
    W32(c.ecx + 0x2Cu, R32(c.ecx + 0x2Cu) & 0xFFFFFBFFu);  // 002EF939 and dword ptr [ecx+0x2C], 0xFFFFFBFF
    c.ecx = R32(c.eax);  // 002EF940 mov ecx, [eax]
    W32(c.ecx + 0x2Cu, R32(c.ecx + 0x2Cu) & c.esi);  // 002EF942 and [ecx+0x2C], esi
loc_002EF945:
    c.ecx = R32(c.eax);  // 002EF945 mov ecx, [eax]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002EF947 movss xmm0, dword ptr [ecx+0x08]
    LoadSS(c, 1, R32(c.ecx));  // 002EF94C movss xmm1, dword ptr [ecx]
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 002EF950 movss xmm2, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 002EF955 addss xmm0, [0x0083EB98]
    c.edx = R32(c.eax + 0x5Cu);  // 002EF95D mov edx, [eax+0x5C]
    c.edx = c.edx & 0xFDFF3FFFu;  // 002EF960 and edx, 0xFDFF3FFF
    Push(c, c.edx);  // 002EF966 push edx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002EF967 movss [esp+0x30], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002EF96D movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002EF973 movss [esp+0x28], xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002EF979 movss [esp+0x24], xmm1
    c.xmm[0] = M128(c.esp + 0x24u);  // 002EF97F movaps xmm0, [esp+0x24]
    M128(c.esp + 0x34u) = c.xmm[0];  // 002EF984 movaps [esp+0x34], xmm0
    c.edx = R32(c.ecx + 0x7Cu);  // 002EF989 mov edx, [ecx+0x7C]
    Push(c, c.edx);  // 002EF98C push edx
    c.edx = c.esp + 0x38u;  // 002EF98D lea edx, [esp+0x38]
    Push(c, c.edx);  // 002EF991 push edx
    c.edx = c.eax + 0x110u;  // 002EF992 lea edx, [eax+0x110]
    Push(c, c.edx);  // 002EF998 push edx
    c.edx = c.eax + 0x100u;  // 002EF999 lea edx, [eax+0x100]
    Push(c, c.edx);  // 002EF99F push edx
    Push(c, c.ecx);  // 002EF9A0 push ecx
    c.ecx = c.esp + 0x68u;  // 002EF9A1 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 002EF9A5 push ecx
    CallAt(c, R32(c.eax + 0x134u), 0x002EF9AC);  // 002EF9A6 call [eax+0x134]
    c.eax = R32(0x92EFF4u);  // 002EF9AC mov eax, [0x0092EFF4]
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 002EF9B1 movss xmm1, dword ptr [esp+0x74]
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 002EF9B7 movss xmm0, dword ptr [esp+0x6C]
    c.edx = R32(c.eax + 0x5Cu);  // 002EF9BD mov edx, [eax+0x5C]
    c.ecx = R32(c.eax);  // 002EF9C0 mov ecx, [eax]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 002EF9C2 movss [esp+0x44], xmm1
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 002EF9C8 movss xmm1, dword ptr [esp+0x70]
    c.edx = c.edx & 0xFDFF3FFFu;  // 002EF9CE and edx, 0xFDFF3FFF
    Push(c, c.edx);  // 002EF9D4 push edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002EF9D5 movss [esp+0x4C], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 002EF9DB movss [esp+0x44], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002EF9E1 movss [esp+0x40], xmm0
    c.xmm[0] = M128(c.esp + 0x40u);  // 002EF9E7 movaps xmm0, [esp+0x40]
    M128(c.esp + 0x60u) = c.xmm[0];  // 002EF9EC movaps [esp+0x60], xmm0
    c.edx = R32(c.ecx + 0x7Cu);  // 002EF9F1 mov edx, [ecx+0x7C]
    Push(c, c.edx);  // 002EF9F4 push edx
    Push(c, c.ecx);  // 002EF9F5 push ecx
    c.ecx = c.eax + 0x110u;  // 002EF9F6 lea ecx, [eax+0x110]
    Push(c, c.ecx);  // 002EF9FC push ecx
    c.edx = c.eax + 0x100u;  // 002EF9FD lea edx, [eax+0x100]
    Push(c, c.edx);  // 002EFA03 push edx
    c.ecx = c.esp + 0x70u;  // 002EFA04 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 002EFA08 push ecx
    c.edx = c.esp + 0x84u;  // 002EFA09 lea edx, [esp+0x84]
    Push(c, c.edx);  // 002EFA10 push edx
    CallAt(c, R32(c.eax + 0x134u), 0x002EFA17);  // 002EFA11 call [eax+0x134]
    c.eax = R32(0x92EFF4u);  // 002EFA17 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002EFA1C mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 002EFA1E movss xmm0, dword ptr [esp+0x88]
    W32(c.ecx, c.xmm[0].u[0]);  // 002EFA27 movss [ecx], xmm0
    c.edx = R32(c.eax);  // 002EFA2B mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 002EFA2D movss xmm0, dword ptr [esp+0x8C]
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 002EFA36 movss [edx+0x04], xmm0
    c.ecx = R32(c.eax);  // 002EFA3B mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 002EFA3D movss xmm0, dword ptr [esp+0x90]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002EFA46 movss [ecx+0x08], xmm0
    c.ecx = R32(c.eax);  // 002EFA4B mov ecx, [eax]
    c.edx = R32(c.ecx + 0xA0u);  // 002EFA4D mov edx, [ecx+0xA0]
    W32(c.ecx + 0x450u, c.edx);  // 002EFA53 mov [ecx+0x450], edx
    c.ecx = R32(c.eax);  // 002EFA59 mov ecx, [eax]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002EFA5B movss xmm0, dword ptr [ecx+0x08]
    LoadSS(c, 1, R32(c.ecx));  // 002EFA60 movss xmm1, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC24u);  // 002EFA64 subss xmm0, [0x0083EC24]
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 002EFA6C movss xmm2, dword ptr [ecx+0x04]
    c.edx = R32(c.eax + 0x5Cu);  // 002EFA71 mov edx, [eax+0x5C]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 002EFA74 movss [esp+0x64], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002EFA7A movss [esp+0x60], xmm0
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 002EFA80 movss [esp+0x5C], xmm2
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 002EFA86 movss [esp+0x58], xmm1
    c.xmm[0] = M128(c.esp + 0x58u);  // 002EFA8C movaps xmm0, [esp+0x58]
    c.edx = c.edx & 0xFDFF3FFFu;  // 002EFA91 and edx, 0xFDFF3FFF
    Push(c, c.edx);  // 002EFA97 push edx
    M128(c.esp + 0x6Cu) = c.xmm[0];  // 002EFA98 movaps [esp+0x6C], xmm0
    c.edx = R32(c.ecx + 0x7Cu);  // 002EFA9D mov edx, [ecx+0x7C]
    Push(c, c.edx);  // 002EFAA0 push edx
    c.edx = c.esp + 0x70u;  // 002EFAA1 lea edx, [esp+0x70]
    Push(c, c.edx);  // 002EFAA5 push edx
    c.edx = c.eax + 0x110u;  // 002EFAA6 lea edx, [eax+0x110]
    Push(c, c.edx);  // 002EFAAC push edx
    c.edx = c.eax + 0x100u;  // 002EFAAD lea edx, [eax+0x100]
    Push(c, c.edx);  // 002EFAB3 push edx
    Push(c, c.ecx);  // 002EFAB4 push ecx
    c.ecx = c.esp + 0xA0u;  // 002EFAB5 lea ecx, [esp+0xA0]
    Push(c, c.ecx);  // 002EFABC push ecx
    CallAt(c, R32(c.eax + 0x134u), 0x002EFAC3);  // 002EFABD call [eax+0x134]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xE1u)));  // 002EFAC3 mov al, byte ptr [esp+0xE1]
    c.esp = c.esp + 0x54u;  // 002EFACA add esp, 0x54
    if ((c.eax & 0xFF) != 0) goto loc_002EFB07;  // 002EFACF jnz 0x002EFB07
    LoadSS(c, 0, R32(0x83EB20u));  // 002EFAD1 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x70u))) goto loc_002EFB07;  // 002EFADE jbe 0x002EFB07
    c.esi = R32(0x92EFF4u);  // 002EFAE0 mov esi, [0x0092EFF4]
    c.edx = R32(c.esi);  // 002EFAE6 mov edx, [esi]
    c.eax = R32(c.edx + 0x450u);  // 002EFAE8 mov eax, [edx+0x450]
    Push(c, c.eax);  // 002EFAEE push eax
    c.eax = c.esp + 0x64u;  // 002EFAEF lea eax, [esp+0x64]
    CallAt(c, 0x002A4440, 0x002EFAF8);  // 002EFAF3 call 0x002A4440
    c.ecx = R32(c.esi);  // 002EFAF8 mov ecx, [esi]
    c.esp = c.esp + 0x4u;  // 002EFAFA add esp, 0x04
    W32(c.ecx + 0x454u, c.xmm[0].u[0]);  // 002EFAFD movss [ecx+0x454], xmm0
    goto loc_002EFB1A;  // 002EFB05 jmp 0x002EFB1A
loc_002EFB07:
    c.esi = R32(0x92EFF4u);  // 002EFB07 mov esi, [0x0092EFF4]
    c.edx = R32(c.esi);  // 002EFB0D mov edx, [esi]
    c.xmm[0] = X86Xmm{};  // 002EFB0F xorps xmm0, xmm0
    W32(c.edx + 0x454u, c.xmm[0].u[0]);  // 002EFB12 movss [edx+0x454], xmm0
loc_002EFB1A:
    c.eax = R32(c.esi);  // 002EFB1A mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x454u));  // 002EFB1C movss xmm0, dword ptr [eax+0x454]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x9Cu);  // 002EFB24 subss xmm0, [eax+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002EFB2C mulss xmm0, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002EFB34 cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 002EFB38 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002EFB3E cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002EFB42 mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > F(0x83EB60u)) {  // 002EFB51 jbe 0x002EFB5B
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 002EFB53 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EF18u));  // 002EFB5B movss xmm1, dword ptr [0x0083EF18]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002EFB66 jbe 0x002EFB87
        LoadSS(c, 0, R32(c.eax + 0x9Cu));  // 002EFB68 movss xmm0, dword ptr [eax+0x9C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EF1Cu);  // 002EFB70 subss xmm0, [0x0083EF1C]
        W32(c.eax + 0x458u, c.xmm[0].u[0]);  // 002EFB78 movss [eax+0x458], xmm0
        c.edi = Pop(c);  // 002EFB80 pop edi
        c.esi = Pop(c);  // 002EFB81 pop esi
        c.ebx = Pop(c);  // 002EFB82 pop ebx
        c.esp = c.ebp;  // 002EFB83 mov esp, ebp
        c.ebp = Pop(c);  // 002EFB85 pop ebp
        return Ret(c);  // 002EFB86 ret
    }
    LoadSS(c, 1, R32(0x83EF1Cu));  // 002EFB87 movss xmm1, dword ptr [0x0083EF1C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002EFB92 jbe 0x002EFBAF
        LoadSS(c, 0, R32(c.eax + 0x9Cu));  // 002EFB94 movss xmm0, dword ptr [eax+0x9C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EFB9C addss xmm0, xmm1
        W32(c.eax + 0x458u, c.xmm[0].u[0]);  // 002EFBA0 movss [eax+0x458], xmm0
        c.edi = Pop(c);  // 002EFBA8 pop edi
        c.esi = Pop(c);  // 002EFBA9 pop esi
        c.ebx = Pop(c);  // 002EFBAA pop ebx
        c.esp = c.ebp;  // 002EFBAB mov esp, ebp
        c.ebp = Pop(c);  // 002EFBAD pop ebp
        return Ret(c);  // 002EFBAE ret
    }
    c.edx = R32(c.eax + 0x454u);  // 002EFBAF mov edx, [eax+0x454]
    W32(c.eax + 0x458u, c.edx);  // 002EFBB5 mov [eax+0x458], edx
    c.edi = Pop(c);  // 002EFBBB pop edi
    c.esi = Pop(c);  // 002EFBBC pop esi
    c.ebx = Pop(c);  // 002EFBBD pop ebx
    c.esp = c.ebp;  // 002EFBBE mov esp, ebp
    c.ebp = Pop(c);  // 002EFBC0 pop ebp
    return Ret(c);  // 002EFBC1 ret
loc_002EFBC2:
    c.edx = R32(c.eax + 0x138u);  // 002EFBC2 mov edx, [eax+0x138]
    W32(c.eax + 0x130u, c.edx);  // 002EFBC8 mov [eax+0x130], edx
    W32(c.ecx + 0xC0u, R32(c.ecx + 0xC0u) | 0x10u);  // 002EFBCE or dword ptr [ecx+0xC0], 0x10
loc_002EFBD5:
    c.edi = Pop(c);  // 002EFBD5 pop edi
    c.esi = Pop(c);  // 002EFBD6 pop esi
    c.ebx = Pop(c);  // 002EFBD7 pop ebx
    c.esp = c.ebp;  // 002EFBD8 mov esp, ebp
    c.ebp = Pop(c);  // 002EFBDA pop ebp
    return Ret(c);  // 002EFBDB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002DCC60) { decomp::BG_CheckProne(ctx); }
DECOMP_FUNC(002EF090) { decomp::PM_CheckDuck(ctx); }
