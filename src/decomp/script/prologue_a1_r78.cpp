// script / PROLOGUE mission section, agent 1 round 78: prologue level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_prologue_WaitLoop_41A800 (0041A800): a piece of FUN_0041a700 (+0x100); calls Scr_Wait; the script interface's 0x922B20, 0x92226C, 0x922558, 0x922230; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitLoop_41A800(X86Context& c) {
    c.esp = c.esp - 0x94u;  // 0041A800 sub esp, 0x94
    LoadSS(c, 0, R32(0x83ED4Cu));  // 0041A806 movss xmm0, dword ptr [0x0083ED4C]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0041A80E movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0041A814 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0041A818 push esi
    c.esi = R32(c.esp + 0x9Cu);  // 0041A819 mov esi, [esp+0x9C]
    W32(c.esp + 0x10u, c.eax);  // 0041A820 mov [esp+0x10], eax
loc_0041A824:
    c.ecx = c.esp + 0x5Cu;  // 0041A824 lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 0041A828 push esi
    Push(c, c.ecx);  // 0041A829 push ecx
    CallAt(c, R32(0x922B20u), 0x0041A830);  // 0041A82A call [0x00922B20]
    c.edx = R32(c.eax);  // 0041A830 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0041A832 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 0041A835 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x8u);  // 0041A839 mov edx, [eax+0x08]
    c.eax = R32(0x921CD0u);  // 0041A83C mov eax, [0x00921CD0]
    W32(c.esp + 0x50u, c.ecx);  // 0041A841 mov [esp+0x50], ecx
    Push(c, c.eax);  // 0041A845 push eax
    c.ecx = c.esp + 0x8Cu;  // 0041A846 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0041A84D push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0041A84E mov [esp+0x5C], edx
    CallAt(c, R32(0x922B20u), 0x0041A858);  // 0041A852 call [0x00922B20]
    c.edx = R32(c.eax);  // 0041A858 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0041A85A mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0041A85D mov [esp+0x60], edx
    c.edx = R32(c.eax + 0x8u);  // 0041A861 mov edx, [eax+0x08]
    c.eax = R32(0x921CD0u);  // 0041A864 mov eax, [0x00921CD0]
    W32(c.esp + 0x64u, c.ecx);  // 0041A869 mov [esp+0x64], ecx
    Push(c, c.eax);  // 0041A86D push eax
    c.ecx = c.esp + 0x7Cu;  // 0041A86E lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0041A872 push ecx
    W32(c.esp + 0x70u, c.edx);  // 0041A873 mov [esp+0x70], edx
    CallAt(c, R32(0x922B20u), 0x0041A87D);  // 0041A877 call [0x00922B20]
    c.edx = R32(c.eax);  // 0041A87D mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0041A87F mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0041A882 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 0041A886 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0041A889 movss xmm0, dword ptr [esp+0x44]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0041A88F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0041A895 movss xmm0, dword ptr [esp+0x6C]
    c.eax = c.esp + 0x8Cu;  // 0041A89B lea eax, [esp+0x8C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0041A8A2 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0041A8A8 movss xmm0, dword ptr [esp+0x64]
    Push(c, c.esi);  // 0041A8AE push esi
    Push(c, c.eax);  // 0041A8AF push eax
    W32(c.esp + 0x50u, c.ecx);  // 0041A8B0 mov [esp+0x50], ecx
    W32(c.esp + 0x54u, c.edx);  // 0041A8B4 mov [esp+0x54], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0041A8B8 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B20u), 0x0041A8C4);  // 0041A8BE call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041A8C4 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0041A8C6 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041A8CA mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0041A8CD mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0041A8D1 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 0041A8D4 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0041A8D8 push ecx
    c.edx = c.esp + 0x5Cu;  // 0041A8D9 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0041A8DD push edx
    W32(c.esp + 0x68u, c.eax);  // 0041A8DE mov [esp+0x68], eax
    CallAt(c, R32(0x92226Cu), 0x0041A8E8);  // 0041A8E2 call [0x0092226C]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0041A8E8 movss xmm0, dword ptr [esp+0x38]
    FstpF(c, c.esp + 0x30u);  // 0041A8EE fstp [esp+0x30]
    c.eax = R32(c.esp + 0x30u);  // 0041A8F2 mov eax, [esp+0x30]
    c.esp = c.esp + 0x28u;  // 0041A8F6 add esp, 0x28
    W32(c.esp + 0x4u, c.eax);  // 0041A8F9 mov [esp+0x04], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x4u)) {  // 0041A902 jbe 0x0041A90B
        c.eax = 0x1u;  // 0041A904 mov eax, 0x01
        goto loc_0041A90D;  // 0041A909 jmp 0x0041A90D
    }
    c.eax = 0u;  // 0041A90B xor eax, eax
loc_0041A90D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041A90D cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0041A918 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041A91C jnp 0x0041A9A2
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 0041A922 movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7F48E8u));  // 0041A928 mulss xmm0, [0x007F48E8]
        LoadSS(c, 1, R32(0x83EB20u));  // 0041A930 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0041A938 subss xmm1, xmm0
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0041A93C movss [esp+0x0C], xmm1
        c.ecx = R32(c.esp + 0xCu);  // 0041A942 mov ecx, [esp+0x0C]
        c.edx = c.esp + 0x8Cu;  // 0041A946 lea edx, [esp+0x8C]
        Push(c, c.esi);  // 0041A94D push esi
        Push(c, c.edx);  // 0041A94E push edx
        W32(c.esp + 0xCu, c.ecx);  // 0041A94F mov [esp+0x0C], ecx
        CallAt(c, R32(0x922B20u), 0x0041A959);  // 0041A953 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0041A959 mov ecx, [eax]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 0041A95B movss xmm0, dword ptr [esp+0x0C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC30u));  // 0041A961 mulss xmm0, [0x0083EC30]
        W32(c.esp + 0x28u, c.ecx);  // 0041A969 mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x4u);  // 0041A96D mov edx, [eax+0x04]
        c.esp = c.esp + 0x8u;  // 0041A970 add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 0041A973 lea ecx, [esp+0x20]
        W32(c.esp + 0x24u, c.edx);  // 0041A977 mov [esp+0x24], edx
        c.eax = R32(c.eax + 0x8u);  // 0041A97B mov eax, [eax+0x08]
        Push(c, c.ecx);  // 0041A97E push ecx
        Push(c, c.ecx);  // 0041A97F push ecx
        W32(c.esp + 0x30u, c.eax);  // 0041A980 mov [esp+0x30], eax
        c.eax = R32(0x921CD0u);  // 0041A984 mov eax, [0x00921CD0]
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0041A989 cvttss2si edx, xmm0
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 0041A98D cvtsi2ss xmm0, edx
        W32(c.esp, c.xmm[0].u[0]);  // 0041A991 movss [esp], xmm0
        Push(c, c.eax);  // 0041A996 push eax
        CallAt(c, R32(0x922558u), 0x0041A99D);  // 0041A997 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0041A99D add esp, 0x0C
        goto loc_0041A9B0;  // 0041A9A0 jmp 0x0041A9B0
    }
    LoadSS(c, 0, R32(0x83EB24u));  // 0041A9A2 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0041A9AA movss [esp+0x0C], xmm0
loc_0041A9B0:
    Push(c, 0x3E800000u);  // 0041A9B0 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x0041A9BB);  // 0041A9B5 call [0x00922230]
    c.ecx = R32(c.esp + 0x10u);  // 0041A9BB mov ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.ecx);  // 0041A9BF mov [esp+0x08], ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 0041A9C3 fld [esp+0x08]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0041A9C7 fadd st0, st1
    FstpF(c, c.esp);  // 0041A9C9 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0041A9CC fstp st0
    CallAt(c, 0x0011E4F0, 0x0041A9D3);  // 0041A9CE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041A9D3 add esp, 0x04
    goto loc_0041A824;  // 0041A9D6 jmp 0x0041A824
}

// BroLvl_prologue_WaitTillLoop_41D950 (0041D950): calls Scr_WaitTill; the script interface's 0x922238, 0x922B20, 0x922268, 0x92222C, 0x922794; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitTillLoop_41D950(X86Context& c) {
    c.esp = c.esp - 0x6Cu;  // 0041D950 sub esp, 0x6C
    LoadSS(c, 0, R32(0x7F4EF8u));  // 0041D953 movss xmm0, dword ptr [0x007F4EF8]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0041D95B movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F4EF4u));  // 0041D961 movss xmm0, dword ptr [0x007F4EF4]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0041D969 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x7F4EF0u));  // 0041D96F movss xmm0, dword ptr [0x007F4EF0]
    Push(c, c.ebx);  // 0041D977 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0041D978 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F4EECu));  // 0041D97E movss xmm0, dword ptr [0x007F4EEC]
    c.ebx = R32(c.esp + 0x34u);  // 0041D986 mov ebx, [esp+0x34]
    Push(c, c.ebp);  // 0041D98A push ebp
    c.ebp = R32(c.esp + 0x54u);  // 0041D98B mov ebp, [esp+0x54]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0041D98F movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0041D995 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 0041D99D push esi
    c.esi = R32(c.esp + 0x7Cu);  // 0041D99E mov esi, [esp+0x7C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041D9A2 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041D9A8 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041D9AE movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EF04u));  // 0041D9B4 movss xmm0, dword ptr [0x0083EF04]
    Push(c, c.edi);  // 0041D9BC push edi
    c.edi = R32(c.esp + 0x58u);  // 0041D9BD mov edi, [esp+0x58]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0041D9C1 mov byte ptr [esp+0x10], 0x00
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0041D9C6 movss [esp+0x54], xmm0
    c.esp = c.esp;  // 0041D9CC lea esp, [esp]
loc_0041D9D0:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0041D9D0 mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) != 0) goto loc_0041DA60;  // 0041D9D6 jnz 0x0041DA60
    c.eax = R32(0x921CBCu);  // 0041D9DC mov eax, [0x00921CBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x860u)));  // 0041D9E1 mov cl, byte ptr [eax+0x860]
    if ((c.ecx & 0xFF) == 0) goto loc_0041DA60;  // 0041D9E9 jz 0x0041DA60
    LoadSS(c, 0, R32(0x7F4EE8u));  // 0041D9EB movss xmm0, dword ptr [0x007F4EE8]
    LoadSS(c, 1, R32(0x7F4EF0u));  // 0041D9F3 movss xmm1, dword ptr [0x007F4EF0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041D9FB movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F4EF4u));  // 0041DA01 movss xmm0, dword ptr [0x007F4EF4]
    c.edi = R32(c.esp + 0x28u);  // 0041DA09 mov edi, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0041DA0D movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 0041DA13 movss xmm0, dword ptr [0x007E5BF0]
    c.ebp = R32(c.esp + 0x2Cu);  // 0041DA1B mov ebp, [esp+0x2C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0041DA1F movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(0x7F4EA4u));  // 0041DA25 movss xmm1, dword ptr [0x007F4EA4]
    c.ebx = R32(c.esp + 0x34u);  // 0041DA2D mov ebx, [esp+0x34]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0041DA31 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 0041DA37 mov ecx, [esp+0x30]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0041DA3B movss [esp+0x38], xmm1
    c.edx = R32(c.esp + 0x38u);  // 0041DA41 mov edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0041DA45 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 0041DA4B mov eax, [esp+0x3C]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0041DA4F mov byte ptr [esp+0x10], 0x01
    W32(c.esp + 0x60u, c.ecx);  // 0041DA54 mov [esp+0x60], ecx
    W32(c.esp + 0x44u, c.edx);  // 0041DA58 mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 0041DA5C mov [esp+0x48], eax
loc_0041DA60:
    Push(c, c.ebx);  // 0041DA60 push ebx
    Push(c, c.edi);  // 0041DA61 push edi
    CallAt(c, R32(0x922238u), 0x0041DA68);  // 0041DA62 call [0x00922238]
    c.ecx = R32(c.esp + 0x4Cu);  // 0041DA68 mov ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0041DA6C push ecx
    FstpF(c, c.esp + 0x20u);  // 0041DA6D fstp [esp+0x20]
    Push(c, c.ebp);  // 0041DA71 push ebp
    CallAt(c, R32(0x922238u), 0x0041DA78);  // 0041DA72 call [0x00922238]
    c.edx = R32(c.esp + 0x24u);  // 0041DA78 mov edx, [esp+0x24]
    c.eax = c.edx;  // 0041DA7C mov eax, edx
    W32(c.esp + 0x2Cu, c.eax);  // 0041DA7E mov [esp+0x2C], eax
    FstpF(c, c.esp + 0x60u);  // 0041DA82 fstp [esp+0x60]
    c.ecx = R32(c.esp + 0x60u);  // 0041DA86 mov ecx, [esp+0x60]
    W32(c.esp + 0x5Cu, c.edx);  // 0041DA8A mov [esp+0x5C], edx
    c.edx = R32(c.esp + 0x64u);  // 0041DA8E mov edx, [esp+0x64]
    c.eax = c.esp + 0x80u;  // 0041DA92 lea eax, [esp+0x80]
    Push(c, c.esi);  // 0041DA99 push esi
    Push(c, c.eax);  // 0041DA9A push eax
    W32(c.esp + 0x38u, c.ecx);  // 0041DA9B mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0041DA9F mov [esp+0x3C], edx
    CallAt(c, R32(0x922B20u), 0x0041DAA9);  // 0041DAA3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041DAA9 mov ecx, [eax]
    W32(c.esp + 0x7Cu, c.ecx);  // 0041DAAB mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041DAAF mov edx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 0041DAB2 mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 0041DAB9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 0041DABC lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0041DAC0 push ecx
    c.edx = c.esp + 0x80u;  // 0041DAC1 lea edx, [esp+0x80]
    Push(c, c.edx);  // 0041DAC8 push edx
    W32(c.esp + 0x8Cu, c.eax);  // 0041DAC9 mov [esp+0x8C], eax
    CallAt(c, R32(0x922268u), 0x0041DAD6);  // 0041DAD0 call [0x00922268]
    FstpF(c, c.esp + 0x38u);  // 0041DAD6 fstp [esp+0x38]
    Push(c, 0x64u);  // 0041DADA push 0x64
    CallAt(c, R32(0x92222Cu), 0x0041DAE2);  // 0041DADC call [0x0092222C]
    c.eax = c.eax + 0x96u;  // 0041DAE2 add eax, 0x96
    W32(c.esp + 0x38u, c.eax);  // 0041DAE7 mov [esp+0x38], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0041DAEB fild [esp+0x38]
    LoadSS(c, 0, R32(0x83EBF8u));  // 0041DAEF movss xmm0, dword ptr [0x0083EBF8]
    c.esp = c.esp + 0x24u;  // 0041DAF7 add esp, 0x24
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041DAFA fdivr [esp+0x18]
    FstpF(c, c.esp + 0x80u);  // 0041DAFE fstp [esp+0x80]
    c.eax = R32(c.esp + 0x80u);  // 0041DB05 mov eax, [esp+0x80]
    W32(c.esp + 0x18u, c.eax);  // 0041DB0C mov [esp+0x18], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 0041DB15 jbe 0x0041DB1E
        c.eax = 0x1u;  // 0041DB17 mov eax, 0x01
        goto loc_0041DB20;  // 0041DB1C jmp 0x0041DB20
    }
    c.eax = 0u;  // 0041DB1E xor eax, eax
loc_0041DB20:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041DB20 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0041DB2B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041DB2F jnp 0x0041DB42
        LoadSS(c, 0, R32(0x83EC24u));  // 0041DB31 movss xmm0, dword ptr [0x0083EC24]
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0041DB39 movss [esp+0x80], xmm0
    }
    c.ecx = R32(c.esp + 0x80u);  // 0041DB42 mov ecx, [esp+0x80]
    Push(c, 0x0u);  // 0041DB49 push 0x00
    Push(c, 0x0u);  // 0041DB4B push 0x00
    Push(c, c.ecx);  // 0041DB4D push ecx
    c.edx = c.esp + 0x28u;  // 0041DB4E lea edx, [esp+0x28]
    Push(c, c.edx);  // 0041DB52 push edx
    Push(c, c.esi);  // 0041DB53 push esi
    CallAt(c, R32(0x922794u), 0x0041DB5A);  // 0041DB54 call [0x00922794]
    c.esp = c.esp + 0x14u;  // 0041DB5A add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 0041DB5D mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0041DB62 push eax
    Push(c, c.ecx);  // 0041DB63 push ecx
    c.eax = c.esp;  // 0041DB64 mov eax, esp
    W32(c.eax, c.esi);  // 0041DB66 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041DB6D);  // 0041DB68 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0041DB6D add esp, 0x08
    goto loc_0041D9D0;  // 0041DB70 jmp 0x0041D9D0
}

// BroLvl_prologue_Event5RedSmoke_WaitTillLoop_41E8B0 (0041E8B0): the texts script_origin, event5_red_smoke, Smoke_Grenade; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9221DC, 0x9223C4, 0x922230, 0x9227A8, 0x9221F4, 0x922540; a loop; an SEH frame
void BroLvl_prologue_Event5RedSmoke_WaitTillLoop_41E8B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041E8B0 push 0xFFFFFFFF
    Push(c, 0x33B412u);  // 0041E8B2 push 0x33B412
    c.eax = R32(c.fs_base);  // 0041E8B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041E8BD push eax
    W32(c.fs_base, c.esp);  // 0041E8BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0041E8C5 sub esp, 0x2C
    Push(c, c.ebx);  // 0041E8C8 push ebx
    Push(c, c.ebp);  // 0041E8C9 push ebp
    Push(c, c.esi);  // 0041E8CA push esi
    Push(c, c.edi);  // 0041E8CB push edi
    Push(c, 0x83AB88u);  // 0041E8CC push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0041E8D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0041E8DA);  // 0041E8D5 call 0x0011EB50
    c.ebx = R32(c.esp + 0x50u);  // 0041E8DA mov ebx, [esp+0x50]
    c.eax = c.esp + 0x30u;  // 0041E8DE lea eax, [esp+0x30]
    Push(c, c.ebx);  // 0041E8E2 push ebx
    Push(c, c.eax);  // 0041E8E3 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 0041E8E4 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x922B20u), 0x0041E8F2);  // 0041E8EC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041E8F2 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0041E8F4 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041E8F8 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0041E8FB mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0041E8FF mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0041E902 push 0x00
    c.ecx = c.esp + 0x30u;  // 0041E904 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0041E908 push ecx
    c.edx = c.esp + 0x20u;  // 0041E909 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0041E90D push edx
    W32(c.esp + 0x40u, c.eax);  // 0041E90E mov [esp+0x40], eax
    CallAt(c, R32(0x9222F0u), 0x0041E918);  // 0041E912 call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0041E918 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0041E91B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0041E91E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0041E922 mov esi, eax
    W32(c.esp + 0x44u, c.edi);  // 0041E924 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0041E92D);  // 0041E928 call 0x0011D640
    Push(c, 0x7F50DCu);  // 0041E92D push 0x7F50DC
    c.ecx = c.esp + 0x14u;  // 0041E932 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0041E93B);  // 0041E936 call 0x0011EB50
    Push(c, 0x0u);  // 0041E93B push 0x00
    Push(c, 0x1u);  // 0041E93D push 0x01
    Push(c, 0x75C3B1BCu);  // 0041E93F push 0x75C3B1BC
    c.eax = c.esp + 0x1Cu;  // 0041E944 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0041E948 push eax
    Push(c, c.esi);  // 0041E949 push esi
    W32(c.esp + 0x58u, 0x1u);  // 0041E94A mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221DCu), 0x0041E958);  // 0041E952 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E958 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0041E95B lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 0041E95F mov [esp+0x14], eax
    W32(c.esp + 0x44u, c.edi);  // 0041E963 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0041E96C);  // 0041E967 call 0x0011D640
    Push(c, 0x7F50CCu);  // 0041E96C push 0x7F50CC
    c.ecx = c.esp + 0x14u;  // 0041E971 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0041E97A);  // 0041E975 call 0x0011EB50
    Push(c, 0x0u);  // 0041E97A push 0x00
    Push(c, 0x0u);  // 0041E97C push 0x00
    Push(c, 0x0u);  // 0041E97E push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0041E980 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0041E984 push ecx
    Push(c, c.ebx);  // 0041E985 push ebx
    W32(c.esp + 0x58u, 0x2u);  // 0041E986 mov dword ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221DCu), 0x0041E994);  // 0041E98E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041E994 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0041E997 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 0041E99B mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0041E9A4);  // 0041E99F call 0x0011D640
    CallAt(c, R32(0x9223C4u), 0x0041E9AA);  // 0041E9A4 call [0x009223C4]
    LoadSS(c, 0, R32(0x922EB8u));  // 0041E9AA movss xmm0, dword ptr [0x00922EB8]
    c.edi = c.eax + 0x7530u;  // 0041E9B2 lea edi, [eax+0x7530]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041E9B8 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041E9BE movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041E9C4 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9223C4u), 0x0041E9D0);  // 0041E9CA call [0x009223C4]
    c.edx = 0u;  // 0041E9D0 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 0041E9D4 setl dl
    c.eax = c.edx;  // 0041E9D7 mov eax, edx
    if (c.eax == 0) goto loc_0041EA82;  // 0041E9DB jz 0x0041EA82
    c.xmm[0] = X86Xmm{};  // 0041E9E1 xorps xmm0, xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0041E9E4 movss [esp+0x2C], xmm0
    c.ebx = R32(c.esp + 0x2Cu);  // 0041E9EA mov ebx, [esp+0x2C]
    c.ebp = 0xAE6D9D1Du;  // 0041E9EE mov ebp, 0xAE6D9D1D
loc_0041E9F3:
    Push(c, 0x42340000u);  // 0041E9F3 push 0x42340000
    CallAt(c, R32(0x922230u), 0x0041E9FE);  // 0041E9F8 call [0x00922230]
    FstpF(c, c.esp + 0x14u);  // 0041E9FE fstp [esp+0x14]
    Push(c, 0x43B40000u);  // 0041EA02 push 0x43B40000
    CallAt(c, R32(0x922230u), 0x0041EA0D);  // 0041EA07 call [0x00922230]
    c.eax = R32(c.esp + 0x18u);  // 0041EA0D mov eax, [esp+0x18]
    FstpF(c, c.esp + 0x30u);  // 0041EA11 fstp [esp+0x30]
    c.edx = R32(c.esp + 0x30u);  // 0041EA15 mov edx, [esp+0x30]
    c.ecx = c.eax;  // 0041EA19 mov ecx, eax
    Push(c, 0x40400000u);  // 0041EA1B push 0x40400000
    W32(c.esp + 0x30u, c.eax);  // 0041EA20 mov [esp+0x30], eax
    W32(c.esp + 0x24u, c.ecx);  // 0041EA24 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 0041EA28 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ebx);  // 0041EA2C mov [esp+0x2C], ebx
    CallAt(c, R32(0x922230u), 0x0041EA36);  // 0041EA30 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041EA36 fadd [0x0083EB20]
    Push(c, 0x3F000000u);  // 0041EA3C push 0x3F000000
    Push(c, 0x3F000000u);  // 0041EA41 push 0x3F000000
    FstpF(c, c.esp + 0x24u);  // 0041EA46 fstp [esp+0x24]
    c.eax = R32(c.esp + 0x24u);  // 0041EA4A mov eax, [esp+0x24]
    Push(c, c.eax);  // 0041EA4E push eax
    c.ecx = c.esp + 0x30u;  // 0041EA4F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0041EA53 push ecx
    Push(c, c.esi);  // 0041EA54 push esi
    CallAt(c, R32(0x9227A8u), 0x0041EA5B);  // 0041EA55 call [0x009227A8]
    c.esp = c.esp + 0x20u;  // 0041EA5B add esp, 0x20
    Push(c, c.ebp);  // 0041EA5E push ebp
    Push(c, c.ecx);  // 0041EA5F push ecx
    c.eax = c.esp;  // 0041EA60 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0041EA62 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0041EA66 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041EA6D);  // 0041EA68 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0041EA6D add esp, 0x08
    CallAt(c, R32(0x9223C4u), 0x0041EA76);  // 0041EA70 call [0x009223C4]
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_0041E9F3;  // 0041EA78 jl 0x0041E9F3
    c.ebx = R32(c.esp + 0x50u);  // 0041EA7E mov ebx, [esp+0x50]
loc_0041EA82:
    c.edx = R32(c.esp + 0x14u);  // 0041EA82 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0041EA86 push edx
    CallAt(c, R32(0x9221F4u), 0x0041EA8D);  // 0041EA87 call [0x009221F4]
    Push(c, 0x40A00000u);  // 0041EA8D push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0041EA97);  // 0041EA92 call 0x0011E4F0
    Push(c, c.ebx);  // 0041EA97 push ebx
    CallAt(c, R32(0x922540u), 0x0041EA9E);  // 0041EA98 call [0x00922540]
    Push(c, c.esi);  // 0041EA9E push esi
    CallAt(c, R32(0x922540u), 0x0041EAA5);  // 0041EA9F call [0x00922540]
    c.ecx = R32(c.esp + 0x4Cu);  // 0041EAA5 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x10u;  // 0041EAA9 add esp, 0x10
    c.edi = Pop(c);  // 0041EAAC pop edi
    c.esi = Pop(c);  // 0041EAAD pop esi
    c.ebp = Pop(c);  // 0041EAAE pop ebp
    W32(c.fs_base, c.ecx);  // 0041EAAF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0041EAB6 pop ebx
    c.esp = c.esp + 0x38u;  // 0041EAB7 add esp, 0x38
    return Ret(c);  // 0041EABA ret
}

// BroLvl_prologue_RunOn_41EF60 (0041EF60): the texts Body_Land; calls Ent_Call123900, ScriptString_FromText, ScriptString_Release; the script interface's 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x922BA0, 0x922B20, 0x922444, 0x9221DC, 0x922844; an SEH frame
void BroLvl_prologue_RunOn_41EF60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041EF60 push 0xFFFFFFFF
    Push(c, 0x33B46Au);  // 0041EF62 push 0x33B46A
    c.eax = R32(c.fs_base);  // 0041EF67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041EF6D push eax
    W32(c.fs_base, c.esp);  // 0041EF6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0041EF75 sub esp, 0x24
    Push(c, c.esi);  // 0041EF78 push esi
    Push(c, 0x3FA00000u);  // 0041EF79 push 0x3FA00000
    CallAt(c, R32(0x922A14u), 0x0041EF84);  // 0041EF7E call [0x00922A14]
    Push(c, 0x3F8CCCCDu);  // 0041EF84 push 0x3F8CCCCD
    CallAt(c, R32(0x922A18u), 0x0041EF8F);  // 0041EF89 call [0x00922A18]
    Push(c, 0x3F933333u);  // 0041EF8F push 0x3F933333
    CallAt(c, R32(0x922A1Cu), 0x0041EF9A);  // 0041EF94 call [0x00922A1C]
    Push(c, 0x4u);  // 0041EF9A push 0x04
    CallAt(c, R32(0x922A20u), 0x0041EFA2);  // 0041EF9C call [0x00922A20]
    c.eax = R32(c.esp + 0x4Cu);  // 0041EFA2 mov eax, [esp+0x4C]
    c.ecx = R32(0x921CD0u);  // 0041EFA6 mov ecx, [0x00921CD0]
    W32(c.esp + 0x4Cu, c.eax);  // 0041EFAC mov [esp+0x4C], eax
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0041EFB0 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0041EFB6 mulss xmm0, [0x0083EB24]
    Push(c, c.ecx);  // 0041EFBE push ecx
    c.edx = c.esp + 0x30u;  // 0041EFBF lea edx, [esp+0x30]
    Push(c, c.edx);  // 0041EFC3 push edx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0041EFC4 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922BA0u), 0x0041EFD0);  // 0041EFCA call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0041EFD0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0041EFD2 mov edx, [eax+0x04]
    c.esi = R32(c.esp + 0x54u);  // 0041EFD5 mov esi, [esp+0x54]
    c.eax = R32(c.eax + 0x8u);  // 0041EFD9 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EC84u));  // 0041EFDC movss xmm0, dword ptr [0x0083EC84]
    c.esp = c.esp + 0x18u;  // 0041EFE4 add esp, 0x18
    W32(c.esp + 0x10u, c.ecx);  // 0041EFE7 mov [esp+0x10], ecx
    Push(c, c.esi);  // 0041EFEB push esi
    W32(c.esp + 0x18u, c.edx);  // 0041EFEC mov [esp+0x18], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0041EFF0 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0041EFF6 movss xmm0, dword ptr [esp+0x18]
    c.edx = R32(c.esp + 0x8u);  // 0041EFFC mov edx, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 0041F000 sub esp, 0x0C
    W32(c.esp + 0x28u, c.eax);  // 0041F003 mov [esp+0x28], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041F007 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 0041F00D mov eax, [esp+0x18]
    LoadSS(c, 0, R32(0x83EF1Cu));  // 0041F011 movss xmm0, dword ptr [0x0083EF1C]
    c.ecx = c.esp;  // 0041F019 mov ecx, esp
    W32(c.ecx, c.edx);  // 0041F01B mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 0041F01D mov [ecx+0x04], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041F020 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0041F026 mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0041F02A push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0041F02B mov [ecx+0x08], edx
    c.ecx = R32(0x921CD0u);  // 0041F02E mov ecx, [0x00921CD0]
    c.eax = c.esp;  // 0041F034 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0041F036 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 0041F03A mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x0041F041);  // 0041F03C call 0x00128EF0
    LoadSS(c, 0, R32(0x83ED04u));  // 0041F041 movss xmm0, dword ptr [0x0083ED04]
    c.esp = c.esp + 0x14u;  // 0041F049 add esp, 0x14
    Push(c, c.esi);  // 0041F04C push esi
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0041F04D movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EED4u));  // 0041F053 movss xmm0, dword ptr [0x0083EED4]
    c.eax = R32(c.esp + 0x8u);  // 0041F05B mov eax, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 0041F05F sub esp, 0x0C
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041F062 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 0041F068 mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EF18u));  // 0041F06C movss xmm0, dword ptr [0x0083EF18]
    c.edx = c.esp;  // 0041F074 mov edx, esp
    W32(c.edx, c.eax);  // 0041F076 mov [edx], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041F078 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 0041F07E mov eax, [esp+0x1C]
    W32(c.edx + 0x4u, c.ecx);  // 0041F082 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0041F085 push ecx
    c.ecx = R32(0x921CD0u);  // 0041F086 mov ecx, [0x00921CD0]
    W32(c.edx + 0x8u, c.eax);  // 0041F08C mov [edx+0x08], eax
    c.eax = c.esp;  // 0041F08F mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0041F091 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 0041F095 mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x0041F09C);  // 0041F097 call 0x00128EF0
    c.edx = R32(0x921CD0u);  // 0041F09C mov edx, [0x00921CD0]
    Push(c, c.edx);  // 0041F0A2 push edx
    c.eax = c.esp + 0x34u;  // 0041F0A3 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0041F0A7 push eax
    CallAt(c, R32(0x922B20u), 0x0041F0AE);  // 0041F0A8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041F0AE mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0041F0B0 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041F0B4 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0041F0B7 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0041F0BB mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 0041F0BE mov [esp+0x34], eax
    Push(c, 0x43960000u);  // 0041F0C2 push 0x43960000
    c.ecx = c.esp + 0x30u;  // 0041F0C7 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0041F0CB push ecx
    Push(c, 0x3E800000u);  // 0041F0CC push 0x3E800000
    Push(c, 0x3F800000u);  // 0041F0D1 push 0x3F800000
    CallAt(c, R32(0x922444u), 0x0041F0DC);  // 0041F0D6 call [0x00922444]
    c.esp = c.esp + 0x2Cu;  // 0041F0DC add esp, 0x2C
    Push(c, 0x7F5118u);  // 0041F0DF push 0x7F5118
    c.ecx = c.esp + 0x40u;  // 0041F0E4 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0041F0ED);  // 0041F0E8 call 0x0011EB50
    c.eax = R32(0x921CD0u);  // 0041F0ED mov eax, [0x00921CD0]
    Push(c, 0x0u);  // 0041F0F2 push 0x00
    Push(c, 0x0u);  // 0041F0F4 push 0x00
    Push(c, 0x0u);  // 0041F0F6 push 0x00
    c.edx = c.esp + 0x48u;  // 0041F0F8 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0041F0FC push edx
    Push(c, c.eax);  // 0041F0FD push eax
    W32(c.esp + 0x44u, 0x0u);  // 0041F0FE mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221DCu), 0x0041F10C);  // 0041F106 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041F10C add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 0041F10F lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0041F113 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041F120);  // 0041F11B call 0x0011D640
    LoadSS(c, 0, R32(0x7F5114u));  // 0041F120 movss xmm0, dword ptr [0x007F5114]
    Push(c, c.esi);  // 0041F128 push esi
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0041F129 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 0041F12F movss xmm0, dword ptr [0x0083EB60]
    c.edx = R32(c.esp + 0x8u);  // 0041F137 mov edx, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 0041F13B sub esp, 0x0C
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041F13E movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 0041F144 mov eax, [esp+0x18]
    LoadSS(c, 0, R32(0x83F298u));  // 0041F148 movss xmm0, dword ptr [0x0083F298]
    c.ecx = c.esp;  // 0041F150 mov ecx, esp
    W32(c.ecx, c.edx);  // 0041F152 mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 0041F154 mov [ecx+0x04], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041F157 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0041F15D mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0041F161 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0041F162 mov [ecx+0x08], edx
    c.ecx = R32(0x921CD0u);  // 0041F165 mov ecx, [0x00921CD0]
    c.eax = c.esp;  // 0041F16B mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0041F16D mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 0041F171 mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x0041F178);  // 0041F173 call 0x00128EF0
    c.edx = R32(0x921CD0u);  // 0041F178 mov edx, [0x00921CD0]
    Push(c, 0x1u);  // 0041F17E push 0x01
    Push(c, c.edx);  // 0041F180 push edx
    CallAt(c, R32(0x922844u), 0x0041F187);  // 0041F181 call [0x00922844]
    c.ecx = R32(c.esp + 0x44u);  // 0041F187 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x1Cu;  // 0041F18B add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 0041F18E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041F195 pop esi
    c.esp = c.esp + 0x30u;  // 0041F196 add esp, 0x30
    return Ret(c);  // 0041F199 ret
}

// BroLvl_prologue_StukaImpactFx_WaitTill_4219E0 (004219E0): the texts script_origin, stuka_impact_dirt, stuka_impact_grass, stuka_impact_water; calls ScriptString_FromText, ScriptString_Release, BroScr_StartDronesNearEnt, Scr_WaitTill, Scr_Wait; the script interface's 0x9222F0, 0x9221DC, 0x922B20, 0x922428, 0x922540; an SEH frame
void BroLvl_prologue_StukaImpactFx_WaitTill_4219E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004219E0 push 0xFFFFFFFF
    Push(c, 0x33B66Au);  // 004219E2 push 0x33B66A
    c.eax = R32(c.fs_base);  // 004219E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004219ED push eax
    W32(c.fs_base, c.esp);  // 004219EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004219F5 sub esp, 0x1C
    Push(c, c.esi);  // 004219F8 push esi
    Push(c, c.edi);  // 004219F9 push edi
    Push(c, 0x83AB88u);  // 004219FA push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 004219FF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00421A08);  // 00421A03 call 0x0011EB50
    Push(c, 0x0u);  // 00421A08 push 0x00
    c.eax = c.esp + 0x3Cu;  // 00421A0A lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00421A0E push eax
    c.ecx = c.esp + 0x10u;  // 00421A0F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00421A13 push ecx
    W32(c.esp + 0x38u, 0x0u);  // 00421A14 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9222F0u), 0x00421A22);  // 00421A1C call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00421A22 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00421A25 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00421A28 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00421A2C mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00421A2E mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00421A37);  // 00421A32 call 0x0011D640
    c.eax = R32(c.esp + 0x44u);  // 00421A37 mov eax, [esp+0x44]
    ua = c.eax; ub = 0x33AA34u;
    c.ecx = c.esp + 0x44u;  // 00421A40 lea ecx, [esp+0x44]
    if (ua == ub) {  // 00421A44 jnz 0x00421A5A
        Push(c, 0x7F5228u);  // 00421A46 push 0x7F5228
        CallAt(c, 0x0011EB50, 0x00421A50);  // 00421A4B call 0x0011EB50
        W32(c.esp + 0x2Cu, 0x1u);  // 00421A50 mov dword ptr [esp+0x2C], 0x01
        goto loc_00421ABE;  // 00421A58 jmp 0x00421ABE
    }
    if (c.eax == 0x6488A13u) {  // 00421A5F jnz 0x00421A83
        Push(c, 0x7F5214u);  // 00421A61 push 0x7F5214
        CallAt(c, 0x0011EB50, 0x00421A6B);  // 00421A66 call 0x0011EB50
        Push(c, 0x0u);  // 00421A6B push 0x00
        Push(c, 0x0u);  // 00421A6D push 0x00
        Push(c, 0x75C3B1BCu);  // 00421A6F push 0x75C3B1BC
        c.eax = c.esp + 0x50u;  // 00421A74 lea eax, [esp+0x50]
        W32(c.esp + 0x38u, 0x2u);  // 00421A78 mov dword ptr [esp+0x38], 0x02
        Push(c, c.eax);  // 00421A80 push eax
        goto loc_00421ACC;  // 00421A81 jmp 0x00421ACC
    }
    if (c.eax == 0x7415CD2u) {  // 00421A88 jnz 0x00421AAC
        Push(c, 0x7F5200u);  // 00421A8A push 0x7F5200
        CallAt(c, 0x0011EB50, 0x00421A94);  // 00421A8F call 0x0011EB50
        Push(c, 0x0u);  // 00421A94 push 0x00
        Push(c, 0x0u);  // 00421A96 push 0x00
        Push(c, 0x75C3B1BCu);  // 00421A98 push 0x75C3B1BC
        c.ecx = c.esp + 0x50u;  // 00421A9D lea ecx, [esp+0x50]
        W32(c.esp + 0x38u, 0x3u);  // 00421AA1 mov dword ptr [esp+0x38], 0x03
        Push(c, c.ecx);  // 00421AA9 push ecx
        goto loc_00421ACC;  // 00421AAA jmp 0x00421ACC
    }
    Push(c, 0x7F5228u);  // 00421AAC push 0x7F5228
    CallAt(c, 0x0011EB50, 0x00421AB6);  // 00421AB1 call 0x0011EB50
    W32(c.esp + 0x2Cu, 0x4u);  // 00421AB6 mov dword ptr [esp+0x2C], 0x04
loc_00421ABE:
    Push(c, 0x0u);  // 00421ABE push 0x00
    Push(c, 0x0u);  // 00421AC0 push 0x00
    c.edx = c.esp + 0x4Cu;  // 00421AC2 lea edx, [esp+0x4C]
    Push(c, 0x75C3B1BCu);  // 00421AC6 push 0x75C3B1BC
    Push(c, c.edx);  // 00421ACB push edx
loc_00421ACC:
    Push(c, c.esi);  // 00421ACC push esi
    CallAt(c, R32(0x9221DCu), 0x00421AD3);  // 00421ACD call [0x009221DC]
    c.ecx = c.esp + 0x58u;  // 00421AD3 lea ecx, [esp+0x58]
    c.esp = c.esp + 0x14u;  // 00421AD7 add esp, 0x14
    W32(c.esp + 0x2Cu, c.edi);  // 00421ADA mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00421AE3);  // 00421ADE call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x48u)));  // 00421AE3 mov al, byte ptr [esp+0x48]
    if ((c.eax & 0xFF) != 0) {  // 00421AE9 jz 0x00421B28
        c.eax = c.esp + 0x18u;  // 00421AEB lea eax, [esp+0x18]
        Push(c, c.esi);  // 00421AEF push esi
        Push(c, c.eax);  // 00421AF0 push eax
        CallAt(c, R32(0x922B20u), 0x00421AF7);  // 00421AF1 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00421AF7 mov ecx, [eax]
        W32(c.esp + 0x14u, c.ecx);  // 00421AF9 mov [esp+0x14], ecx
        c.edx = R32(c.eax + 0x4u);  // 00421AFD mov edx, [eax+0x04]
        Push(c, 0x41100000u);  // 00421B00 push 0x41100000
        Push(c, 0x41200000u);  // 00421B05 push 0x41200000
        W32(c.esp + 0x20u, c.edx);  // 00421B0A mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 00421B0E mov eax, [eax+0x08]
        c.ecx = c.esp + 0x1Cu;  // 00421B11 lea ecx, [esp+0x1C]
        Push(c, 0x42800000u);  // 00421B15 push 0x42800000
        Push(c, c.ecx);  // 00421B1A push ecx
        W32(c.esp + 0x2Cu, c.eax);  // 00421B1B mov [esp+0x2C], eax
        CallAt(c, R32(0x922428u), 0x00421B25);  // 00421B1F call [0x00922428]
        c.esp = c.esp + 0x18u;  // 00421B25 add esp, 0x18
    }
    Push(c, c.ecx);  // 00421B28 push ecx
    c.eax = c.esp;  // 00421B29 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00421B2B mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00421B2F mov [eax], esi
    CallAt(c, 0x0016A920, 0x00421B36);  // 00421B31 call 0x0016A920
    c.esp = c.esp + 0x4u;  // 00421B36 add esp, 0x04
    c.eax = 0x75C3B1BCu;  // 00421B39 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 00421B3E push eax
    Push(c, c.ecx);  // 00421B3F push ecx
    c.eax = c.esp;  // 00421B40 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00421B42 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 00421B46 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00421B4D);  // 00421B48 call 0x0011E570
    Push(c, 0x3F800000u);  // 00421B4D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00421B57);  // 00421B52 call 0x0011E4F0
    Push(c, c.esi);  // 00421B57 push esi
    CallAt(c, R32(0x922540u), 0x00421B5E);  // 00421B58 call [0x00922540]
    c.ecx = R32(c.esp + 0x34u);  // 00421B5E mov ecx, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 00421B62 add esp, 0x10
    c.edi = Pop(c);  // 00421B65 pop edi
    W32(c.fs_base, c.ecx);  // 00421B66 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00421B6D pop esi
    c.esp = c.esp + 0x28u;  // 00421B6E add esp, 0x28
    return Ret(c);  // 00421B71 ret
}

// BroLvl_prologue_WaitTillLoop_4244E0 (004244E0): a piece of FUN_00423f80 (+0x560); the texts crouch; calls ScrHandle_GetString2C28, ScriptString_Release, ScriptString_Equals, Scr_WaitTill, BroLvl_prologue_StanceAtMost, Scr_Wait; the script interface's 0x922188, 0x922530; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitTillLoop_4244E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004244E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004244E6 push 0xFFFFFFFF
    Push(c, 0x33B719u);  // 004244E8 push 0x33B719
    Push(c, c.eax);  // 004244ED push eax
    c.eax = R32(0x921CBCu);  // 004244EE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 004244F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004244FA sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 004244FF push ebx
    Push(c, c.ebp);  // 00424500 push ebp
    Push(c, c.esi);  // 00424501 push esi
    Push(c, c.edi);  // 00424502 push edi
    if (ua != 0) {  // 00424503 jz 0x0042450A
        c.eax = c.eax + 0x4u;  // 00424505 add eax, 0x04
        goto loc_0042450C;  // 00424508 jmp 0x0042450C
    }
    c.eax = 0u;  // 0042450A xor eax, eax
loc_0042450C:
    c.eax = R32(c.eax);  // 0042450C mov eax, [eax]
    Push(c, 0x8D4BAC3u);  // 0042450E push 0x8D4BAC3
    Push(c, c.eax);  // 00424513 push eax
    CallAt(c, R32(0x922188u), 0x0042451A);  // 00424514 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0042451A add esp, 0x08
    c.eax = c.esp + 0x14u;  // 0042451D lea eax, [esp+0x14]
    Push(c, c.eax);  // 00424521 push eax
    c.ecx = c.esp + 0x2Cu;  // 00424522 lea ecx, [esp+0x2C]
    c.esi = 0x3u;  // 00424526 mov esi, 0x03
    CallAt(c, 0x0011A0D0, 0x00424530);  // 0042452B call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 00424533 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00424537 setnz bl
    CallAt(c, 0x0011D640, 0x0042453F);  // 0042453A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00424583;  // 00424541 jz 0x00424583
    c.ecx = c.esp + 0x14u;  // 00424543 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00424547 push ecx
    c.ecx = c.esp + 0x2Cu;  // 00424548 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011A0D0, 0x00424551);  // 0042454C call 0x0011A0D0
    Push(c, 0x83AE7Cu);  // 00424551 push 0x83AE7C
    Push(c, c.eax);  // 00424556 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00424557 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D7C0, 0x00424564);  // 0042455F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00424564 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00424567 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0042456B mov bl, al
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0042456D mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042457A);  // 00424575 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00424583;  // 0042457C jz 0x00424583
    c.esi = 0x2u;  // 0042457E mov esi, 0x02
loc_00424583:
    c.edi = R32(c.esp + 0x28u);  // 00424583 mov edi, [esp+0x28]
    c.ebp = 0xE2A210CFu;  // 00424587 mov ebp, 0xE2A210CF
    SetLow8(c.ebx, 0x1u);  // 0042458C mov bl, 0x01
    c.edi = c.edi;  // 0042458E mov edi, edi
loc_00424590:
    Push(c, c.ebp);  // 00424590 push ebp
    Push(c, c.ecx);  // 00424591 push ecx
    c.eax = c.esp;  // 00424592 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00424594 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00424598 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0042459F);  // 0042459A call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0042459F mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004245A4 add esp, 0x08
    if (c.eax != 0) {  // 004245A9 jz 0x004245B0
        c.ecx = c.eax + 0x4u;  // 004245AB lea ecx, [eax+0x04]
        goto loc_004245B2;  // 004245AE jmp 0x004245B2
    }
    c.ecx = 0u;  // 004245B0 xor ecx, ecx
loc_004245B2:
    c.edx = R32(c.ecx);  // 004245B2 mov edx, [ecx]
    Push(c, c.esi);  // 004245B4 push esi
    Push(c, c.ecx);  // 004245B5 push ecx
    c.eax = c.esp;  // 004245B6 mov eax, esp
    W32(c.eax, c.edx);  // 004245B8 mov [eax], edx
    c.eax = c.esp + 0x30u;  // 004245BA lea eax, [esp+0x30]
    W32(c.esp + 0x1Cu, c.esp);  // 004245BE mov [esp+0x1C], esp
    Push(c, c.eax);  // 004245C2 push eax
    CallAt(c, 0x0041D850, 0x004245C8);  // 004245C3 call 0x0041D850
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004245C8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004245CA add esp, 0x0C
    ua = (c.ecx & 0xFF);
    Push(c, 0x3DCCCCCDu);  // 004245CF push 0x3DCCCCCD
    if (ua == 0) {  // 004245D4 jnz 0x004245E0
        CallAt(c, 0x0011E4F0, 0x004245DB);  // 004245D6 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004245DB add esp, 0x04
        goto loc_00424590;  // 004245DE jmp 0x00424590
    }
    c.ecx = R32(0x921CBCu);  // 004245E0 mov ecx, [0x00921CBC]
    W8(c.ecx + 0x869u, uint8_t((c.ebx & 0xFF)));  // 004245E6 mov byte ptr [ecx+0x869], bl
    CallAt(c, 0x0011E4F0, 0x004245F1);  // 004245EC call 0x0011E4F0
    c.edx = R32(0x921CD0u);  // 004245F1 mov edx, [0x00921CD0]
    Push(c, c.edi);  // 004245F7 push edi
    Push(c, c.edx);  // 004245F8 push edx
    CallAt(c, R32(0x922530u), 0x004245FF);  // 004245F9 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 004245FF add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_0042465F;  // 00424604 jz 0x0042465F
loc_00424606:
    c.eax = R32(0x921CBCu);  // 00424606 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0042460D jz 0x00424614
        c.ecx = c.eax + 0x4u;  // 0042460F lea ecx, [eax+0x04]
        goto loc_00424616;  // 00424612 jmp 0x00424616
    }
    c.ecx = 0u;  // 00424614 xor ecx, ecx
loc_00424616:
    Push(c, c.esi);  // 00424616 push esi
    Push(c, c.ecx);  // 00424617 push ecx
    c.ecx = R32(c.ecx);  // 00424618 mov ecx, [ecx]
    c.eax = c.esp;  // 0042461A mov eax, esp
    c.edx = c.esp + 0x1Bu;  // 0042461C lea edx, [esp+0x1B]
    W32(c.esp + 0x1Cu, c.esp);  // 00424620 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00424624 push edx
    W32(c.eax, c.ecx);  // 00424625 mov [eax], ecx
    CallAt(c, 0x0041D850, 0x0042462C);  // 00424627 call 0x0041D850
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0042462C mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 0042462E add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_0042465F;  // 00424633 jz 0x0042465F
    c.eax = R32(0x921CBCu);  // 00424635 mov eax, [0x00921CBC]
    Push(c, 0x3DCCCCCDu);  // 0042463A push 0x3DCCCCCD
    W8(c.eax + 0x869u, uint8_t((c.ebx & 0xFF)));  // 0042463F mov byte ptr [eax+0x869], bl
    CallAt(c, 0x0011E4F0, 0x0042464A);  // 00424645 call 0x0011E4F0
    c.ecx = R32(0x921CD0u);  // 0042464A mov ecx, [0x00921CD0]
    Push(c, c.edi);  // 00424650 push edi
    Push(c, c.ecx);  // 00424651 push ecx
    CallAt(c, R32(0x922530u), 0x00424658);  // 00424652 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 00424658 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_00424606;  // 0042465D jnz 0x00424606
loc_0042465F:
    c.edx = R32(0x921CBCu);  // 0042465F mov edx, [0x00921CBC]
    W8(c.edx + 0x869u, uint8_t(0x0u));  // 00424665 mov byte ptr [edx+0x869], 0x00
    goto loc_00424590;  // 0042466C jmp 0x00424590
}

// BroLvl_prologue_WaitTill_425170 (00425170): a piece of FUN_00424fc0 (+0x1B0); calls Scr_StartThread_ent_vec_PROLOGUE, Scr_WaitTill; the script interface's 0x922B20, 0x922230, 0x922794, 0x92222C, 0x9227A8, 0x922540
void BroLvl_prologue_WaitTill_425170(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921CBCu);  // 00425170 mov eax, [0x00921CBC]
    c.esp = c.esp - 0x58u;  // 00425175 sub esp, 0x58
    ua = c.eax;
    Push(c, c.ebx);  // 0042517A push ebx
    Push(c, c.esi);  // 0042517B push esi
    Push(c, c.edi);  // 0042517C push edi
    if (ua != 0) {  // 0042517D jz 0x00425184
        c.edi = c.eax + 0x4u;  // 0042517F lea edi, [eax+0x04]
        goto loc_00425186;  // 00425182 jmp 0x00425186
    }
    c.edi = 0u;  // 00425184 xor edi, edi
loc_00425186:
    c.esi = R32(c.esp + 0x6Cu);  // 00425186 mov esi, [esp+0x6C]
    c.eax = c.esp + 0x34u;  // 0042518A lea eax, [esp+0x34]
    Push(c, c.esi);  // 0042518E push esi
    Push(c, c.eax);  // 0042518F push eax
    CallAt(c, R32(0x922B20u), 0x00425196);  // 00425190 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00425196 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00425198 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042519B mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0042519E add esp, 0x08
    W32(c.esp + 0x10u, c.ecx);  // 004251A1 mov [esp+0x10], ecx
    c.ecx = c.esp + 0x10u;  // 004251A5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004251A9 push ecx
    Push(c, c.ecx);  // 004251AA push ecx
    W32(c.esp + 0x20u, c.eax);  // 004251AB mov [esp+0x20], eax
    c.eax = c.esp;  // 004251AF mov eax, esp
    Push(c, 0x41EDB0u);  // 004251B1 push 0x41EDB0
    Push(c, 0x0u);  // 004251B6 push 0x00
    Push(c, 0x0u);  // 004251B8 push 0x00
    W32(c.esp + 0x28u, c.edx);  // 004251BA mov [esp+0x28], edx
    c.edx = R32(c.edi);  // 004251BE mov edx, [edi]
    Push(c, 0x0u);  // 004251C0 push 0x00
    Push(c, 0x0u);  // 004251C2 push 0x00
    W32(c.eax, c.edx);  // 004251C4 mov [eax], edx
    CallAt(c, 0x0045A540, 0x004251CB);  // 004251C6 call 0x0045A540
    Push(c, 0x40400000u);  // 004251CB push 0x40400000
    CallAt(c, R32(0x922230u), 0x004251D6);  // 004251D0 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EEF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004251D6 fadd [0x0083EEF8]
    c.eax = c.esp + 0x60u;  // 004251DC lea eax, [esp+0x60]
    Push(c, c.esi);  // 004251E0 push esi
    Push(c, c.eax);  // 004251E1 push eax
    FstpF(c, c.esp + 0x94u);  // 004251E2 fstp [esp+0x94]
    CallAt(c, R32(0x922B20u), 0x004251EF);  // 004251E9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004251EF mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004251F1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004251F4 mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.ecx);  // 004251F7 mov [esp+0x50], ecx
    c.ecx = c.esp + 0x74u;  // 004251FB lea ecx, [esp+0x74]
    Push(c, c.esi);  // 004251FF push esi
    Push(c, c.ecx);  // 00425200 push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00425201 mov [esp+0x5C], edx
    W32(c.esp + 0x60u, c.eax);  // 00425205 mov [esp+0x60], eax
    CallAt(c, R32(0x922B20u), 0x0042520F);  // 00425209 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042520F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00425211 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 00425214 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x8u);  // 00425218 mov edx, [eax+0x08]
    c.eax = c.esp + 0x88u;  // 0042521B lea eax, [esp+0x88]
    Push(c, c.esi);  // 00425222 push esi
    Push(c, c.eax);  // 00425223 push eax
    W32(c.esp + 0x58u, c.ecx);  // 00425224 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00425228 mov [esp+0x5C], edx
    CallAt(c, R32(0x922B20u), 0x00425232);  // 0042522C call [0x00922B20]
    x87_push(c, double(F(c.esp + 0xA4u)));  // 00425232 fld [esp+0xA4]
    c.ecx = R32(c.eax);  // 00425239 mov ecx, [eax]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042523B fsub [0x0083EB20]
    c.edx = R32(c.eax + 0x4u);  // 00425241 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00425244 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00425247 mov [esp+0x48], ecx
    FstpF(c, c.esp + 0x44u);  // 0042524B fstp [esp+0x44]
    c.ecx = R32(c.esp + 0x44u);  // 0042524F mov ecx, [esp+0x44]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00425253 movss xmm0, dword ptr [esp+0x48]
    Push(c, 0x0u);  // 00425259 push 0x00
    Push(c, c.ecx);  // 0042525B push ecx
    W32(c.esp + 0x54u, c.edx);  // 0042525C mov [esp+0x54], edx
    c.edx = R32(c.esp + 0xACu);  // 00425260 mov edx, [esp+0xAC]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00425267 movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0042526D movss xmm0, dword ptr [esp+0x60]
    W32(c.esp + 0x58u, c.eax);  // 00425273 mov [esp+0x58], eax
    Push(c, c.edx);  // 00425277 push edx
    c.eax = c.esp + 0x78u;  // 00425278 lea eax, [esp+0x78]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0042527C movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 00425282 movss xmm0, dword ptr [esp+0x74]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC28u);  // 00425288 subss xmm0, [0x0083EC28]
    Push(c, c.eax);  // 00425290 push eax
    Push(c, c.esi);  // 00425291 push esi
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00425292 movss [esp+0x88], xmm0
    CallAt(c, R32(0x922794u), 0x004252A1);  // 0042529B call [0x00922794]
    c.esp = c.esp + 0x4Cu;  // 004252A1 add esp, 0x4C
    Push(c, 0x2Du);  // 004252A4 push 0x2D
    CallAt(c, R32(0x92222Cu), 0x004252AC);  // 004252A6 call [0x0092222C]
    Push(c, 0x3Cu);  // 004252AC push 0x3C
    c.edi = c.eax;  // 004252AE mov edi, eax
    CallAt(c, R32(0x92222Cu), 0x004252B6);  // 004252B0 call [0x0092222C]
    Push(c, 0x14u);  // 004252B6 push 0x14
    c.ebx = c.eax;  // 004252B8 mov ebx, eax
    CallAt(c, R32(0x92222Cu), 0x004252C0);  // 004252BA call [0x0092222C]
    Push(c, 0x0u);  // 004252C0 push 0x00
    c.ecx = 0x14u;  // 004252C2 mov ecx, 0x14
    c.ecx = c.ecx - c.eax;  // 004252C7 sub ecx, eax
    Push(c, 0x40800000u);  // 004252C9 push 0x40800000
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 004252CE cvtsi2ss xmm0, ecx
    c.edx = 0x3Cu;  // 004252D2 mov edx, 0x3C
    c.edx = c.edx - c.ebx;  // 004252D7 sub edx, ebx
    Push(c, 0x40A00000u);  // 004252D9 push 0x40A00000
    c.ecx = c.esp + 0x4Cu;  // 004252DE lea ecx, [esp+0x4C]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 004252E2 cvtsi2ss xmm1, edx
    c.eax = 0x2Du;  // 004252E6 mov eax, 0x2D
    c.eax = c.eax - c.edi;  // 004252EB sub eax, edi
    Push(c, c.ecx);  // 004252ED push ecx
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 004252EE movss [esp+0x50], xmm1
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 004252F4 cvtsi2ss xmm1, eax
    Push(c, c.esi);  // 004252F8 push esi
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 004252F9 movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004252FF movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9227A8u), 0x0042530B);  // 00425305 call [0x009227A8]
    c.esp = c.esp + 0x20u;  // 0042530B add esp, 0x20
    c.eax = 0x2A63B2D6u;  // 0042530E mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00425313 push eax
    Push(c, c.ecx);  // 00425314 push ecx
    c.eax = c.esp;  // 00425315 mov eax, esp
    W32(c.eax, c.esi);  // 00425317 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0042531E);  // 00425319 call 0x0011E570
    Push(c, c.esi);  // 0042531E push esi
    CallAt(c, R32(0x922540u), 0x00425325);  // 0042531F call [0x00922540]
    c.esp = c.esp + 0xCu;  // 00425325 add esp, 0x0C
    c.edi = Pop(c);  // 00425328 pop edi
    c.esi = Pop(c);  // 00425329 pop esi
    c.ebx = Pop(c);  // 0042532A pop ebx
    c.esp = c.esp + 0x58u;  // 0042532B add esp, 0x58
    return Ret(c);  // 0042532E ret
}

// BroLvl_prologue_WaitTillLoop_427840 (00427840): a piece of FUN_00427710 (+0x130); calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, Scr_WaitTill; the script interface's 0x922188, 0x92222C, 0x922B20, 0x922794, 0x922284, 0x9227A8; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitTillLoop_427840(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921CBCu);  // 00427840 mov eax, [0x00921CBC]
    c.esp = c.esp - 0x80u;  // 00427845 sub esp, 0x80
    ua = c.eax;
    Push(c, c.ebx);  // 0042784D push ebx
    Push(c, c.ebp);  // 0042784E push ebp
    Push(c, c.esi);  // 0042784F push esi
    Push(c, c.edi);  // 00427850 push edi
    if (ua != 0) {  // 00427851 jz 0x00427858
        c.eax = c.eax + 0x4u;  // 00427853 add eax, 0x04
        goto loc_0042785A;  // 00427856 jmp 0x0042785A
    }
    c.eax = 0u;  // 00427858 xor eax, eax
loc_0042785A:
    c.ecx = R32(c.esp + 0x9Cu);  // 0042785A mov ecx, [esp+0x9C]
    c.eax = R32(c.eax);  // 00427861 mov eax, [eax]
    Push(c, c.ecx);  // 00427863 push ecx
    Push(c, c.eax);  // 00427864 push eax
    CallAt(c, R32(0x922188u), 0x0042786B);  // 00427865 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 0042786B movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.esp + 0xA0u);  // 00427873 mov ebp, [esp+0xA0]
    c.edi = R32(c.esp + 0x9Cu);  // 0042787A mov edi, [esp+0x9C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00427881 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00427887 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0042788D movss [esp+0x28], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00427893 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00427899 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042789F movss [esp+0x40], xmm0
loc_004278A5:
    c.esp = c.esp + 0x8u;  // 004278A5 add esp, 0x08
    Push(c, 0x1388u);  // 004278A8 push 0x1388
    CallAt(c, R32(0x92222Cu), 0x004278B3);  // 004278AD call [0x0092222C]
    Push(c, 0x2710u);  // 004278B3 push 0x2710
    c.esi = c.eax;  // 004278B8 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x004278C0);  // 004278BA call [0x0092222C]
    Push(c, 0x3E8u);  // 004278C0 push 0x3E8
    c.ebx = c.eax;  // 004278C5 mov ebx, eax
    CallAt(c, R32(0x92222Cu), 0x004278CD);  // 004278C7 call [0x0092222C]
    c.eax = c.eax - 0x1F4u;  // 004278CD sub eax, 0x1F4
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004278D2 cvtsi2ss xmm0, eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004278D6 movss [esp+0x1C], xmm0
    c.ebx = c.ebx + 0xFFFFEC78u;  // 004278DC add ebx, 0xFFFFEC78
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 004278E2 cvtsi2ss xmm0, ebx
    c.edx = c.esp + 0x84u;  // 004278E6 lea edx, [esp+0x84]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004278ED movss [esp+0x6C], xmm0
    c.esi = c.esi + 0xFFFFF63Cu;  // 004278F3 add esi, 0xFFFFF63C
    Push(c, c.ebp);  // 004278F9 push ebp
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 004278FA cvtsi2ss xmm0, esi
    Push(c, c.edx);  // 004278FE push edx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004278FF movss [esp+0x78], xmm0
    CallAt(c, R32(0x922B20u), 0x0042790B);  // 00427905 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042790B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0042790D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00427910 mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.ecx);  // 00427913 mov [esp+0x50], ecx
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 00427917 movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x74u));  // 0042791D addss xmm2, [esp+0x74]
    W32(c.esp + 0x54u, c.edx);  // 00427923 mov [esp+0x54], edx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00427927 movss xmm1, dword ptr [esp+0x54]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x78u));  // 0042792D addss xmm1, [esp+0x78]
    W32(c.esp + 0x58u, c.eax);  // 00427933 mov [esp+0x58], eax
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00427937 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0042793D addss xmm0, [esp+0x24]
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 00427943 movss [esp+0x5C], xmm2
    c.ecx = R32(c.esp + 0x5Cu);  // 00427949 mov ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0042794D movss [esp+0x60], xmm1
    c.edx = R32(c.esp + 0x60u);  // 00427953 mov edx, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00427957 movss [esp+0x64], xmm0
    c.eax = R32(c.esp + 0x64u);  // 0042795D mov eax, [esp+0x64]
    Push(c, c.edi);  // 00427961 push edi
    W32(c.esp + 0x30u, c.ecx);  // 00427962 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 00427966 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 0042796A mov [esp+0x38], eax
    CallAt(c, 0x0011DB20, 0x00427973);  // 0042796E call 0x0011DB20
    c.esi = c.eax;  // 00427973 mov esi, eax
    c.esp = c.esp + 0x18u;  // 00427975 add esp, 0x18
    if (c.esi == 0) {  // 0042797A jnz 0x00427981
        c.esi = 0x922E94u;  // 0042797C mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 00427981 push 0xD60D0AE
    c.ecx = c.esi;  // 00427986 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0042798D);  // 00427988 call 0x0011DB70
    if (c.eax == 0) {  // 0042798F jnz 0x004279A6
        c.ecx = c.esp + 0x14u;  // 00427991 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00427995 push ecx
        Push(c, 0xD60D0AEu);  // 00427996 push 0xD60D0AE
        c.ecx = c.esi;  // 0042799B mov ecx, esi
        W32(c.esp + 0x1Cu, c.eax);  // 0042799D mov [esp+0x1C], eax
        CallAt(c, 0x00458E10, 0x004279A6);  // 004279A1 call 0x00458E10
    }
    c.eax = R32(c.eax);  // 004279A6 mov eax, [eax]
    Push(c, 0x3F000000u);  // 004279A8 push 0x3F000000
    Push(c, 0x3F000000u);  // 004279AD push 0x3F000000
    Push(c, 0x3F800000u);  // 004279B2 push 0x3F800000
    c.edx = c.esp + 0x24u;  // 004279B7 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004279BB push edx
    Push(c, c.eax);  // 004279BC push eax
    CallAt(c, R32(0x922794u), 0x004279C3);  // 004279BD call [0x00922794]
    c.eax = c.esp + 0x98u;  // 004279C3 lea eax, [esp+0x98]
    Push(c, c.edi);  // 004279CA push edi
    Push(c, c.eax);  // 004279CB push eax
    CallAt(c, R32(0x922B20u), 0x004279D2);  // 004279CC call [0x00922B20]
    c.ecx = R32(c.eax);  // 004279D2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004279D4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004279D7 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 004279DA movss xmm0, dword ptr [esp+0x3C]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 004279E0 movss xmm1, dword ptr [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 004279E6 movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x70u, c.ecx);  // 004279EC mov [esp+0x70], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x70u);  // 004279F0 subss xmm2, [esp+0x70]
    W32(c.esp + 0x74u, c.edx);  // 004279F6 mov [esp+0x74], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x74u);  // 004279FA subss xmm1, [esp+0x74]
    c.ecx = c.esp + 0x88u;  // 00427A00 lea ecx, [esp+0x88]
    W32(c.esp + 0x78u, c.eax);  // 00427A07 mov [esp+0x78], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x78u);  // 00427A0B subss xmm0, [esp+0x78]
    Push(c, c.ecx);  // 00427A11 push ecx
    c.edx = c.esp + 0x44u;  // 00427A12 lea edx, [esp+0x44]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00427A16 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00427A1F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00427A27 push edx
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 00427A28 movss [esp+0x90], xmm2
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 00427A31 movss [esp+0x94], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00427A3A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00427A40 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00427A46 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922284u), 0x00427A52);  // 00427A4C call [0x00922284]
    c.eax = R32(c.esp + 0x48u);  // 00427A52 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x4Cu);  // 00427A56 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 00427A5A mov edx, [esp+0x50]
    Push(c, 0x3F000000u);  // 00427A5E push 0x3F000000
    Push(c, 0x3F000000u);  // 00427A63 push 0x3F000000
    W32(c.esp + 0x5Cu, c.eax);  // 00427A68 mov [esp+0x5C], eax
    Push(c, 0x3F800000u);  // 00427A6C push 0x3F800000
    c.eax = c.esp + 0x60u;  // 00427A71 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00427A75 push eax
    Push(c, c.edi);  // 00427A76 push edi
    W32(c.esp + 0x6Cu, c.ecx);  // 00427A77 mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 00427A7B mov [esp+0x70], edx
    CallAt(c, R32(0x9227A8u), 0x00427A85);  // 00427A7F call [0x009227A8]
    c.esp = c.esp + 0x38u;  // 00427A85 add esp, 0x38
    c.eax = 0xAE6D9D1Du;  // 00427A88 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00427A8D push eax
    Push(c, c.ecx);  // 00427A8E push ecx
    c.eax = c.esp;  // 00427A8F mov eax, esp
    W32(c.eax, c.edi);  // 00427A91 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00427A98);  // 00427A93 call 0x0011E570
    goto loc_004278A5;  // 00427A98 jmp 0x004278A5
}

// BroLvl_prologue_RunOn_427BD0 (00427BD0): calls ScriptString_FromRep, ScrField_haa35a0b5, ScrHandle_GetString2B50, Scr_HashScriptString, ScriptString_Release, BroLvl_prologue_BloomfieldGrenadeLines, BroLvl_prologue_AllenCallLines, BroLvl_prologue_KellyAllClearLines, BroLvl_prologue_RedshirtCallLines, ScriptString_Assign, ScriptString_Copy, BroLvl_prologue_Call_425640; the script interface's 0x922188, 0x92222C; an SEH frame
void BroLvl_prologue_RunOn_427BD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00427BD0 push 0xFFFFFFFF
    Push(c, 0x33B95Eu);  // 00427BD2 push 0x33B95E
    c.eax = R32(c.fs_base);  // 00427BD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00427BDD push eax
    W32(c.fs_base, c.esp);  // 00427BDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00427BE5 sub esp, 0x0C
    Push(c, c.ebx);  // 00427BE8 push ebx
    Push(c, c.esi);  // 00427BE9 push esi
    c.esi = R32(c.esp + 0x24u);  // 00427BEA mov esi, [esp+0x24]
    Push(c, 0x44B20772u);  // 00427BEE push 0x44B20772
    Push(c, c.esi);  // 00427BF3 push esi
    CallAt(c, R32(0x922188u), 0x00427BFA);  // 00427BF4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00427BFA add esp, 0x08
    c.ebx = 0u;  // 00427BFD xor ebx, ebx
    Push(c, c.ebx);  // 00427BFF push ebx
    c.ecx = c.esp + 0xCu;  // 00427C00 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00427C09);  // 00427C04 call 0x0011D5D0
    Push(c, 0x3u);  // 00427C09 push 0x03
    W32(c.esp + 0x20u, c.ebx);  // 00427C0B mov [esp+0x20], ebx
    CallAt(c, R32(0x92222Cu), 0x00427C15);  // 00427C0F call [0x0092222C]
    c.eax = c.esp;  // 00427C15 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00427C17 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00427C1B mov [eax], esi
    CallAt(c, 0x001947B0, 0x00427C22);  // 00427C1D call 0x001947B0
    c.ecx = R32(c.eax);  // 00427C22 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00427C24 add esp, 0x04
    if (c.ecx == c.ebx) goto loc_00427D2D;  // 00427C29 jz 0x00427D2D
    c.eax = c.esp + 0xCu;  // 00427C2F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00427C33 push eax
    c.ecx = c.esp + 0x28u;  // 00427C34 lea ecx, [esp+0x28]
    CallAt(c, 0x00119EF0, 0x00427C3D);  // 00427C38 call 0x00119EF0
    Push(c, c.eax);  // 00427C3D push eax
    c.ecx = c.esp + 0x14u;  // 00427C3E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00427C42 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00427C43 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D8B0, 0x00427C4D);  // 00427C48 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 00427C4D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00427C50 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00427C54 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00427C5D);  // 00427C58 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 00427C5D mov eax, [esp+0x10]
    ua = c.eax; ub = 0x1C593687u;
    c.edx = R32(c.esp + 0x2Cu);  // 00427C66 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 00427C6A push edx
    if (ua == ub) {  // 00427C6B jnz 0x00427C8F
        c.eax = R32(c.esp + 0x2Cu);  // 00427C6D mov eax, [esp+0x2C]
        Push(c, c.eax);  // 00427C71 push eax
        Push(c, c.ecx);  // 00427C72 push ecx
        W32(c.esp + 0x30u, c.esp);  // 00427C73 mov [esp+0x30], esp
        c.eax = c.esp;  // 00427C77 mov eax, esp
        c.ecx = c.esp + 0x30u;  // 00427C79 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00427C7D push ecx
        W32(c.eax, c.esi);  // 00427C7E mov [eax], esi
        CallAt(c, 0x00422580, 0x00427C85);  // 00427C80 call 0x00422580
        c.esp = c.esp + 0x10u;  // 00427C85 add esp, 0x10
        W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 00427C88 mov byte ptr [esp+0x1C], 0x02
        goto loc_00427CEE;  // 00427C8D jmp 0x00427CEE
    }
    if (c.eax == 0x627BCCEu) {  // 00427C94 jnz 0x00427CB8
        c.eax = R32(c.esp + 0x2Cu);  // 00427C96 mov eax, [esp+0x2C]
        Push(c, c.eax);  // 00427C9A push eax
        Push(c, c.ecx);  // 00427C9B push ecx
        W32(c.esp + 0x30u, c.esp);  // 00427C9C mov [esp+0x30], esp
        c.eax = c.esp;  // 00427CA0 mov eax, esp
        c.ecx = c.esp + 0x30u;  // 00427CA2 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00427CA6 push ecx
        W32(c.eax, c.esi);  // 00427CA7 mov [eax], esi
        CallAt(c, 0x00422490, 0x00427CAE);  // 00427CA9 call 0x00422490
        c.esp = c.esp + 0x10u;  // 00427CAE add esp, 0x10
        W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 00427CB1 mov byte ptr [esp+0x1C], 0x03
        goto loc_00427CEE;  // 00427CB6 jmp 0x00427CEE
    }
    ua = c.eax; ub = 0x6833DF9u;
    c.eax = R32(c.esp + 0x2Cu);  // 00427CBD mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00427CC1 push eax
    Push(c, c.ecx);  // 00427CC2 push ecx
    c.eax = c.esp;  // 00427CC3 mov eax, esp
    c.ecx = c.esp + 0x30u;  // 00427CC5 lea ecx, [esp+0x30]
    W32(c.esp + 0x30u, c.esp);  // 00427CC9 mov [esp+0x30], esp
    Push(c, c.ecx);  // 00427CCD push ecx
    W32(c.eax, c.esi);  // 00427CCE mov [eax], esi
    if (ua == ub) {  // 00427CD0 jnz 0x00427CE1
        CallAt(c, 0x00422250, 0x00427CD7);  // 00427CD2 call 0x00422250
        c.esp = c.esp + 0x10u;  // 00427CD7 add esp, 0x10
        W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 00427CDA mov byte ptr [esp+0x1C], 0x04
        goto loc_00427CEE;  // 00427CDF jmp 0x00427CEE
    }
    CallAt(c, 0x00421CE0, 0x00427CE6);  // 00427CE1 call 0x00421CE0
    c.esp = c.esp + 0x10u;  // 00427CE6 add esp, 0x10
    W8(c.esp + 0x1Cu, uint8_t(0x5u));  // 00427CE9 mov byte ptr [esp+0x1C], 0x05
loc_00427CEE:
    c.ecx = c.esp + 0x8u;  // 00427CEE lea ecx, [esp+0x08]
    Push(c, c.eax);  // 00427CF2 push eax
    CallAt(c, 0x0011D600, 0x00427CF8);  // 00427CF3 call 0x0011D600
    c.ecx = c.esp + 0x24u;  // 00427CF8 lea ecx, [esp+0x24]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00427CFC mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00427D05);  // 00427D00 call 0x0011D640
    if (R32(c.esp + 0x8u) == c.ebx) goto loc_00427D2D;  // 00427D09 jz 0x00427D2D
    Push(c, c.ecx);  // 00427D0B push ecx
    c.edx = c.esp + 0xCu;  // 00427D0C lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00427D10 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00427D12 mov [esp+0x10], esp
    Push(c, c.edx);  // 00427D16 push edx
    CallAt(c, 0x0011D5E0, 0x00427D1C);  // 00427D17 call 0x0011D5E0
    Push(c, c.ecx);  // 00427D1C push ecx
    c.eax = c.esp;  // 00427D1D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00427D1F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00427D23 mov [eax], esi
    CallAt(c, 0x00425640, 0x00427D2A);  // 00427D25 call 0x00425640
    c.esp = c.esp + 0x8u;  // 00427D2A add esp, 0x08
loc_00427D2D:
    c.ecx = c.esp + 0x8u;  // 00427D2D lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00427D31 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00427D3E);  // 00427D39 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00427D3E mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00427D42 pop esi
    W32(c.fs_base, c.ecx);  // 00427D43 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00427D4A pop ebx
    c.esp = c.esp + 0x18u;  // 00427D4B add esp, 0x18
    return Ret(c);  // 00427D4E ret
}

// BroLvl_prologue_ArtilleryFireLoop_WaitLoop_4297B0 (004297B0): a piece of BroLvl_prologue_ArtilleryFireLoop (+0x4A0); calls DynArray_Resize, Scr_StartThread_ent_b_b_PROLOGUE, Scr_Wait; the script interface's 0x922188, 0x922214, 0x922B20, 0x92226C; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_ArtilleryFireLoop_WaitLoop_4297B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x4u);  // 004297B0 mov eax, [esp+0x04]
    c.esp = c.esp - 0x34u;  // 004297B4 sub esp, 0x34
    Push(c, c.ebx);  // 004297B7 push ebx
    Push(c, c.ebp);  // 004297B8 push ebp
    Push(c, c.esi);  // 004297B9 push esi
    Push(c, c.edi);  // 004297BA push edi
    Push(c, 0x485DE552u);  // 004297BB push 0x485DE552
    Push(c, c.eax);  // 004297C0 push eax
    CallAt(c, R32(0x922188u), 0x004297C7);  // 004297C1 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004297C7 add esp, 0x08
    c.ebx = c.ebx;  // 004297CA lea ebx, [ebx]
loc_004297D0:
    c.eax = R32(0x921CBCu);  // 004297D0 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x778u);  // 004297D5 mov ecx, [eax+0x778]
    c.edx = 0u;  // 004297DB xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004297DF setnle dl
    c.ecx = c.edx;  // 004297E2 mov ecx, edx
    if (c.ecx == 0) goto loc_00429924;  // 004297E6 jz 0x00429924
    c.ebp = 0u;  // 004297EC xor ebp, ebp
    c.esi = 0x1u;  // 004297EE mov esi, 0x01
loc_004297F3:
    c.edi = c.eax + 0x770u;  // 004297F3 lea edi, [eax+0x770]
    c.eax = R32(c.edi + 0x8u);  // 004297F9 mov eax, [edi+0x08]
    c.ebx = c.esi - 0x1u;  // 004297FC lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 00429801 jb 0x0042980F
        c.eax = c.esi + 0x3u;  // 00429803 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00429806 push eax
        Push(c, c.esi);  // 00429807 push esi
        c.ecx = c.edi;  // 00429808 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0042980F);  // 0042980A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0042980F mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 00429811 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00429814 add eax, ebp
    Push(c, c.ecx);  // 00429816 push ecx
    CallAt(c, R32(0x922214u), 0x0042981D);  // 00429817 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0042981D add esp, 0x04
    if (c.eax == 0) goto loc_0042990A;  // 00429822 jz 0x0042990A
    c.edx = R32(c.esp + 0x48u);  // 00429828 mov edx, [esp+0x48]
    Push(c, c.edx);  // 0042982C push edx
    c.eax = c.esp + 0x30u;  // 0042982D lea eax, [esp+0x30]
    Push(c, c.eax);  // 00429831 push eax
    CallAt(c, R32(0x922B20u), 0x00429838);  // 00429832 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00429838 mov ecx, [eax]
    c.edi = R32(0x921CBCu);  // 0042983A mov edi, [0x00921CBC]
    W32(c.esp + 0x1Cu, c.ecx);  // 00429840 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00429844 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00429847 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0042984B mov eax, [eax+0x08]
    c.edi = c.edi + 0x770u;  // 0042984E add edi, 0x770
    W32(c.esp + 0x24u, c.eax);  // 00429854 mov [esp+0x24], eax
    c.eax = R32(c.edi + 0x8u);  // 00429858 mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 0042985B add esp, 0x08
    if (c.ebx >= c.eax) {  // 00429860 jb 0x0042986E
        c.ecx = c.esi + 0x3u;  // 00429862 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00429865 push ecx
        Push(c, c.esi);  // 00429866 push esi
        c.ecx = c.edi;  // 00429867 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0042986E);  // 00429869 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0042986E mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00429870 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00429873 add eax, ebp
    Push(c, c.edx);  // 00429875 push edx
    c.eax = c.esp + 0x3Cu;  // 00429876 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0042987A push eax
    CallAt(c, R32(0x922B20u), 0x00429881);  // 0042987B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00429881 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00429883 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00429887 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0042988A mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0042988E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 00429891 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00429895 push ecx
    c.edx = c.esp + 0x2Cu;  // 00429896 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0042989A push edx
    W32(c.esp + 0x38u, c.eax);  // 0042989B mov [esp+0x38], eax
    CallAt(c, R32(0x92226Cu), 0x004298A5);  // 0042989F call [0x0092226C]
    x87_push(c, double(F(0x83F010u)));  // 004298A5 fld [0x0083F010]
    c.esp = c.esp + 0x10u;  // 004298AB add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004298AE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004298B0 fstp st0
    if (!(da >= db)) goto loc_0042990A;  // 004298B2 jb 0x0042990A
    c.edi = R32(0x921CBCu);  // 004298B4 mov edi, [0x00921CBC]
    c.eax = R32(c.edi + 0x778u);  // 004298BA mov eax, [edi+0x778]
    c.edi = c.edi + 0x770u;  // 004298C0 add edi, 0x770
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x12u, uint8_t(0x1u));  // 004298C8 mov byte ptr [esp+0x12], 0x01
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 004298CD mov byte ptr [esp+0x13], 0x00
    if (ua >= ub) {  // 004298D2 jb 0x004298E0
        c.eax = c.esi + 0x3u;  // 004298D4 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004298D7 push eax
        Push(c, c.esi);  // 004298D8 push esi
        c.ecx = c.edi;  // 004298D9 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004298E0);  // 004298DB call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004298E0 mov eax, [edi]
    c.ecx = c.esp + 0x12u;  // 004298E2 lea ecx, [esp+0x12]
    Push(c, c.ecx);  // 004298E6 push ecx
    c.edx = c.esp + 0x17u;  // 004298E7 lea edx, [esp+0x17]
    Push(c, c.edx);  // 004298EB push edx
    Push(c, c.ecx);  // 004298EC push ecx
    c.ecx = c.esp;  // 004298ED mov ecx, esp
    Push(c, 0x169E50u);  // 004298EF push 0x169E50
    Push(c, 0x0u);  // 004298F4 push 0x00
    Push(c, 0x0u);  // 004298F6 push 0x00
    c.eax = c.eax + c.ebp;  // 004298F8 add eax, ebp
    c.eax = R32(c.eax);  // 004298FA mov eax, [eax]
    Push(c, 0x0u);  // 004298FC push 0x00
    Push(c, 0x0u);  // 004298FE push 0x00
    W32(c.ecx, c.eax);  // 00429900 mov [ecx], eax
    CallAt(c, 0x0045A970, 0x00429907);  // 00429902 call 0x0045A970
    c.esp = c.esp + 0x20u;  // 00429907 add esp, 0x20
loc_0042990A:
    c.eax = R32(0x921CBCu);  // 0042990A mov eax, [0x00921CBC]
    c.edx = R32(c.eax + 0x778u);  // 0042990F mov edx, [eax+0x778]
    c.esi = c.esi + 1u;  // 00429915 inc esi
    c.ecx = c.esi - 0x1u;  // 00429916 lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00429919 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_004297F3;  // 0042991E jl 0x004297F3
loc_00429924:
    Push(c, 0x3E800000u);  // 00429924 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0042992E);  // 00429929 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0042992E add esp, 0x04
    goto loc_004297D0;  // 00429931 jmp 0x004297D0
}

// BroLvl_prologue_RagdollFromBones_RunOnLoop_42E300 (0042E300): a piece of BroLvl_prologue_RagdollFromBones (+0x5C0); the texts collision_for_flak, vehicle_explode; calls ScriptString_FromText, ScriptString_Release, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922B20, 0x922428, 0x9221DC, 0x922540; a loop; an SEH frame
void BroLvl_prologue_RagdollFromBones_RunOnLoop_42E300(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0042E300 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0042E306 push 0xFFFFFFFF
    Push(c, 0x33BEBCu);  // 0042E308 push 0x33BEBC
    Push(c, c.eax);  // 0042E30D push eax
    c.eax = R32(0x921CBCu);  // 0042E30E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0042E313 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0042E31A sub esp, 0x28
    ua = c.eax;
    Push(c, c.ebx);  // 0042E31F push ebx
    Push(c, c.esi);  // 0042E320 push esi
    Push(c, c.edi);  // 0042E321 push edi
    if (ua != 0) {  // 0042E322 jz 0x0042E329
        c.eax = c.eax + 0x4u;  // 0042E324 add eax, 0x04
        goto loc_0042E32B;  // 0042E327 jmp 0x0042E32B
    }
    c.eax = 0u;  // 0042E329 xor eax, eax
loc_0042E32B:
    c.esi = R32(c.eax);  // 0042E32B mov esi, [eax]
    Push(c, 0xCu);  // 0042E32D push 0x0C
    CallAt(c, R32(0x922928u), 0x0042E335);  // 0042E32F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042E335 add esp, 0x04
    if (c.eax != 0) {  // 0042E33A jz 0x0042E34E
        W32(c.eax, 0x7F5BA0u);  // 0042E33C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41E4A0u);  // 0042E342 mov dword ptr [eax+0x04], 0x41E4A0
        W32(c.eax + 0x8u, c.esi);  // 0042E349 mov [eax+0x08], esi
        goto loc_0042E350;  // 0042E34C jmp 0x0042E350
    }
    c.eax = 0u;  // 0042E34E xor eax, eax
loc_0042E350:
    Push(c, 0x0u);  // 0042E350 push 0x00
    Push(c, c.eax);  // 0042E352 push eax
    Push(c, c.esi);  // 0042E353 push esi
    Push(c, 0x0u);  // 0042E354 push 0x00
    Push(c, 0x0u);  // 0042E356 push 0x00
    Push(c, 0x0u);  // 0042E358 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042E360);  // 0042E35A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0042E360 add esp, 0x18
    Push(c, 0x7F5068u);  // 0042E363 push 0x7F5068
    c.ecx = c.esp + 0x10u;  // 0042E368 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0042E371);  // 0042E36C call 0x0011EB50
    Push(c, 0x0u);  // 0042E371 push 0x00
    Push(c, 0x0u);  // 0042E373 push 0x00
    Push(c, 0x0u);  // 0042E375 push 0x00
    c.eax = c.esp + 0x18u;  // 0042E377 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0042E37B push 0xD786B4C
    Push(c, c.eax);  // 0042E380 push eax
    W32(c.esp + 0x50u, 0x0u);  // 0042E381 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x0042E38F);  // 0042E389 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0042E38F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0042E392 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0042E396 mov edi, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0042E398 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042E3A5);  // 0042E3A0 call 0x0011D640
    c.ecx = R32(0x922EC0u);  // 0042E3A5 mov ecx, [0x00922EC0]
    W32(c.esp + 0xCu, 0x0u);  // 0042E3AB mov dword ptr [esp+0x0C], 0x00
    c.esi = 0u;  // 0042E3B3 xor esi, esi
    W32(c.esp + 0x10u, c.ecx);  // 0042E3B5 mov [esp+0x10], ecx
    c.ebx = 0xCE270885u;  // 0042E3B9 mov ebx, 0xCE270885
    c.edi = c.edi;  // 0042E3BE mov edi, edi
loc_0042E3C0:
    c.edx = c.esp + 0xCu;  // 0042E3C0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0042E3C4 push edx
    c.eax = c.esp + 0x14u;  // 0042E3C5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0042E3C9 push eax
    Push(c, c.ebx);  // 0042E3CA push ebx
    Push(c, c.ecx);  // 0042E3CB push ecx
    c.eax = c.esp;  // 0042E3CC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0042E3CE mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0042E3D2 mov [eax], edi
    CallAt(c, 0x0045CF40, 0x0042E3D9);  // 0042E3D4 call 0x0045CF40
    c.ecx = R32(c.esp + 0x1Cu);  // 0042E3D9 mov ecx, [esp+0x1C]
    c.eax = R32(0x921CD0u);  // 0042E3DD mov eax, [0x00921CD0]
    c.esp = c.esp + 0x10u;  // 0042E3E2 add esp, 0x10
    if (c.ecx == c.eax) {  // 0042E3E7 jnz 0x0042E3ED
        c.esi = c.esi + R32(c.esp + 0x10u);  // 0042E3E9 add esi, [esp+0x10]
    }
    c.eax = 0u;  // 0042E3ED xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(0x1F4u)) ? 1u : 0u);  // 0042E3F5 setnle al
    if (c.eax == 0) goto loc_0042E3C0;  // 0042E3FA jz 0x0042E3C0
    c.esi = R32(c.esp + 0x44u);  // 0042E3FC mov esi, [esp+0x44]
    c.edx = c.esp + 0x28u;  // 0042E400 lea edx, [esp+0x28]
    Push(c, c.esi);  // 0042E404 push esi
    Push(c, c.edx);  // 0042E405 push edx
    CallAt(c, R32(0x922B20u), 0x0042E40C);  // 0042E406 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042E40C mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0042E40E mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042E412 mov edx, [eax+0x04]
    Push(c, 0x447A0000u);  // 0042E415 push 0x447A0000
    Push(c, 0x447A0000u);  // 0042E41A push 0x447A0000
    W32(c.esp + 0x30u, c.edx);  // 0042E41F mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0042E423 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 0042E426 lea ecx, [esp+0x2C]
    Push(c, 0x43000000u);  // 0042E42A push 0x43000000
    Push(c, c.ecx);  // 0042E42F push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 0042E430 mov [esp+0x3C], eax
    CallAt(c, R32(0x922428u), 0x0042E43A);  // 0042E434 call [0x00922428]
    c.esp = c.esp + 0x18u;  // 0042E43A add esp, 0x18
    Push(c, 0x7F4E40u);  // 0042E43D push 0x7F4E40
    c.ecx = c.esp + 0x18u;  // 0042E442 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0042E44B);  // 0042E446 call 0x0011EB50
    Push(c, 0x0u);  // 0042E44B push 0x00
    Push(c, 0x0u);  // 0042E44D push 0x00
    Push(c, 0x0u);  // 0042E44F push 0x00
    c.edx = c.esp + 0x20u;  // 0042E451 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0042E455 push edx
    Push(c, c.esi);  // 0042E456 push esi
    W32(c.esp + 0x50u, 0x1u);  // 0042E457 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221DCu), 0x0042E465);  // 0042E45F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0042E465 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0042E468 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0042E46C mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042E479);  // 0042E474 call 0x0011D640
    Push(c, c.edi);  // 0042E479 push edi
    CallAt(c, R32(0x922540u), 0x0042E480);  // 0042E47A call [0x00922540]
    c.ecx = R32(c.esp + 0x38u);  // 0042E480 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0042E484 add esp, 0x04
    c.edi = Pop(c);  // 0042E487 pop edi
    c.esi = Pop(c);  // 0042E488 pop esi
    W32(c.fs_base, c.ecx);  // 0042E489 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042E490 pop ebx
    c.esp = c.esp + 0x34u;  // 0042E491 add esp, 0x34
    return Ret(c);  // 0042E494 ret
}

// BroLvl_prologue_Event5PopSmoke_WaitTill_42E820 (0042E820): the texts PRO_E05LAA_BLO_Laysomesmo, targetname, event5_pop_smoke; calls ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922DF4, 0x9221CC, 0x922688, 0x922928, 0x92216C; an SEH frame
void BroLvl_prologue_Event5PopSmoke_WaitTill_42E820(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042E820 push 0xFFFFFFFF
    Push(c, 0x33BF00u);  // 0042E822 push 0x33BF00
    c.eax = R32(c.fs_base);  // 0042E827 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042E82D push eax
    W32(c.fs_base, c.esp);  // 0042E82E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0042E835 sub esp, 0x18
    Push(c, c.esi);  // 0042E838 push esi
    Push(c, 0x7F64A8u);  // 0042E839 push 0x7F64A8
    c.ecx = c.esp + 0xCu;  // 0042E83E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0042E847);  // 0042E842 call 0x0011EB50
    Push(c, c.eax);  // 0042E847 push eax
    Push(c, c.ecx);  // 0042E848 push ecx
    c.ecx = R32(0x921CBCu);  // 0042E849 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 0042E84F mov edx, [ecx+0x848]
    c.eax = c.esp;  // 0042E855 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0042E857 mov [esp+0x0C], esp
    Push(c, 0x425640u);  // 0042E85B push 0x425640
    Push(c, 0x0u);  // 0042E860 push 0x00
    Push(c, 0x0u);  // 0042E862 push 0x00
    Push(c, 0x0u);  // 0042E864 push 0x00
    Push(c, 0x0u);  // 0042E866 push 0x00
    W32(c.esp + 0x40u, 0x0u);  // 0042E868 mov dword ptr [esp+0x40], 0x00
    W32(c.eax, c.edx);  // 0042E870 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0042E877);  // 0042E872 call 0x0045A7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0042E877 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 0042E87A add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 0042E87D lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 0042E881 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0042E88A);  // 0042E885 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0042E88A mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x840u);  // 0042E88F mov ecx, [eax+0x840]
    Push(c, 0x40800000u);  // 0042E895 push 0x40800000
    Push(c, c.ecx);  // 0042E89A push ecx
    CallAt(c, R32(0x922DF4u), 0x0042E8A1);  // 0042E89B call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0042E8A1 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0042E8A4 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0042E8A9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0042E8B2);  // 0042E8AD call 0x0011EB50
    Push(c, 0x7F6494u);  // 0042E8B2 push 0x7F6494
    c.ecx = c.esp + 0x8u;  // 0042E8B7 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, 0x1u);  // 0042E8BB mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011EB50, 0x0042E8C8);  // 0042E8C3 call 0x0011EB50
    Push(c, 0x0u);  // 0042E8C8 push 0x00
    Push(c, 0x0u);  // 0042E8CA push 0x00
    c.edx = c.esp + 0x10u;  // 0042E8CC lea edx, [esp+0x10]
    Push(c, c.edx);  // 0042E8D0 push edx
    c.eax = c.esp + 0x10u;  // 0042E8D1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0042E8D5 push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0042E8D6 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221CCu), 0x0042E8E1);  // 0042E8DB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0042E8E1 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 0042E8E6 mov [esp+0x0C], eax
    if (ua == ub) {  // 0042E8EA jnz 0x0042E8F4
        W32(c.esp + 0xCu, 0x0u);  // 0042E8EC mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 0042E8F4 lea ecx, [esp+0x04]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0042E8F8 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D640, 0x0042E902);  // 0042E8FD call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0042E902 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 0042E906 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0042E90F);  // 0042E90A call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 0042E90F mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x840u);  // 0042E915 mov eax, [ecx+0x840]
    c.edx = c.esp + 0xCu;  // 0042E91B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0042E91F push edx
    Push(c, c.eax);  // 0042E920 push eax
    CallAt(c, R32(0x922688u), 0x0042E927);  // 0042E921 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0042E927 add esp, 0x08
    c.eax = 0x32304Cu;  // 0042E92A mov eax, 0x32304C
    Push(c, c.eax);  // 0042E92F push eax
    Push(c, c.ecx);  // 0042E930 push ecx
    c.ecx = R32(0x921CBCu);  // 0042E931 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 0042E937 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0042E93D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042E93F mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0042E943 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0042E94A);  // 0042E945 call 0x0011E570
    LoadSS(c, 0, R32(0x7F4D5Cu));  // 0042E94A movss xmm0, dword ptr [0x007F4D5C]
    c.eax = R32(0x921CBCu);  // 0042E952 mov eax, [0x00921CBC]
    c.esi = R32(c.eax + 0x840u);  // 0042E957 mov esi, [eax+0x840]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0042E95D movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x7F6490u));  // 0042E963 movss xmm0, dword ptr [0x007F6490]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0042E96B movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ED78u));  // 0042E971 movss xmm0, dword ptr [0x0083ED78]
    Push(c, 0x18u);  // 0042E979 push 0x18
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0042E97B movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x0042E987);  // 0042E981 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0042E987 add esp, 0x0C
    if (c.eax != 0) {  // 0042E98C jz 0x0042E9B7
        c.edx = R32(c.esp + 0x10u);  // 0042E98E mov edx, [esp+0x10]
        c.ecx = c.eax + 0xCu;  // 0042E992 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0042E995 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x424AC0u);  // 0042E99B mov dword ptr [eax+0x04], 0x424AC0
        W32(c.eax + 0x8u, c.esi);  // 0042E9A2 mov [eax+0x08], esi
        W32(c.ecx, c.edx);  // 0042E9A5 mov [ecx], edx
        c.edx = R32(c.esp + 0x14u);  // 0042E9A7 mov edx, [esp+0x14]
        W32(c.ecx + 0x4u, c.edx);  // 0042E9AB mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x18u);  // 0042E9AE mov edx, [esp+0x18]
        W32(c.ecx + 0x8u, c.edx);  // 0042E9B2 mov [ecx+0x08], edx
        goto loc_0042E9B9;  // 0042E9B5 jmp 0x0042E9B9
    }
    c.eax = 0u;  // 0042E9B7 xor eax, eax
loc_0042E9B9:
    Push(c, 0x0u);  // 0042E9B9 push 0x00
    Push(c, c.eax);  // 0042E9BB push eax
    Push(c, c.esi);  // 0042E9BC push esi
    Push(c, 0x0u);  // 0042E9BD push 0x00
    Push(c, 0x0u);  // 0042E9BF push 0x00
    Push(c, 0x0u);  // 0042E9C1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042E9C9);  // 0042E9C3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0042E9C9 add esp, 0x18
    c.eax = 0x3D8CF578u;  // 0042E9CC mov eax, 0x3D8CF578
    Push(c, c.eax);  // 0042E9D1 push eax
    Push(c, c.ecx);  // 0042E9D2 push ecx
    c.ecx = R32(0x921CBCu);  // 0042E9D3 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 0042E9D9 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0042E9DF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042E9E1 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0042E9E5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0042E9EC);  // 0042E9E7 call 0x0011E570
    Push(c, 0x40900000u);  // 0042E9EC push 0x40900000
    CallAt(c, 0x0011E4F0, 0x0042E9F6);  // 0042E9F1 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x28u);  // 0042E9F6 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0042E9FA add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0042E9FD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0042EA04 pop esi
    c.esp = c.esp + 0x24u;  // 0042EA05 add esp, 0x24
    return Ret(c);  // 0042EA08 ret
}

// BroLvl_prologue_WaitLoop_42EA9D (0042EA9D): a piece of FUN_0042ea10 (+0x8D); calls DynArray_Resize, ScrField_hce29c482, ScrField_script_fxid, Scr_Wait, Scr_Free; the script interface's 0x9221DC, 0x922230; a loop
void BroLvl_prologue_WaitLoop_42EA9D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0042EA9D lea ecx, [ecx]
loc_0042EAA0:
    c.eax = R32(c.esp + 0x2Cu);  // 0042EAA0 mov eax, [esp+0x2C]
    c.edi = c.esi - 0x1u;  // 0042EAA4 lea edi, [esi-0x01]
    if (c.edi < c.eax) {  // 0042EAA9 jnb 0x0042EAB3
        c.eax = R32(c.esp + 0x24u);  // 0042EAAB mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 0042EAAF add eax, ebp
        goto loc_0042EAC8;  // 0042EAB1 jmp 0x0042EAC8
    }
    c.ecx = c.esi + 0x3u;  // 0042EAB3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042EAB6 push ecx
    Push(c, c.esi);  // 0042EAB7 push esi
    c.ecx = c.esp + 0x2Cu;  // 0042EAB8 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042EAC1);  // 0042EABC call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0042EAC1 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 0042EAC5 lea eax, [edx+ebp*1]
loc_0042EAC8:
    ua = c.edi; ub = R32(c.esp + 0x2Cu);
    c.ebx = c.eax;  // 0042EACC mov ebx, eax
    if (ua >= ub) {  // 0042EACE jb 0x0042EAE5
        c.eax = c.esi + 0x3u;  // 0042EAD0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0042EAD3 push eax
        Push(c, c.esi);  // 0042EAD4 push esi
        c.ecx = c.esp + 0x2Cu;  // 0042EAD5 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0042EADE);  // 0042EAD9 call 0x00015A90
        c.ecx = R32(c.esp + 0x24u);  // 0042EADE mov ecx, [esp+0x24]
        c.eax = c.ecx + c.ebp * 1;  // 0042EAE2 lea eax, [ecx+ebp*1]
    }
    c.edx = R32(c.eax);  // 0042EAE5 mov edx, [eax]
    Push(c, c.ecx);  // 0042EAE7 push ecx
    c.ecx = c.esp;  // 0042EAE8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0042EAEA mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0042EAEE mov [ecx], edx
    CallAt(c, 0x0018F890, 0x0042EAF5);  // 0042EAF0 call 0x0018F890
    c.eax = R32(c.eax);  // 0042EAF5 mov eax, [eax]
    c.edi = c.eax - 0x1u;  // 0042EAF7 lea edi, [eax-0x01]
    c.eax = R32(c.esp + 0x24u);  // 0042EAFA mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0042EAFE add esp, 0x04
    if (c.edi >= c.eax) {  // 0042EB03 jb 0x0042EB16
        c.ecx = c.edi + 0x4u;  // 0042EB05 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0042EB08 push ecx
        c.edx = c.edi + 0x1u;  // 0042EB09 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0042EB0C push edx
        c.ecx = c.esp + 0x20u;  // 0042EB0D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0042EB16);  // 0042EB11 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 0042EB16 mov eax, [esp+0x18]
    c.ecx = R32(c.ebx);  // 0042EB1A mov ecx, [ebx]
    c.eax = c.eax + c.edi * 4;  // 0042EB1C lea eax, [eax+edi*4]
    c.esi = c.esi + 1u;  // 0042EB1F inc esi
    W32(c.eax, c.ecx);  // 0042EB20 mov [eax], ecx
    c.eax = 0u;  // 0042EB22 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0042EB24 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0042EB27 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x4u)) ? 1u : 0u);  // 0042EB2D setl al
    if (c.eax != 0) goto loc_0042EAA0;  // 0042EB32 jnz 0x0042EAA0
    c.edi = 0u;  // 0042EB38 xor edi, edi
    c.esi = 0x1u;  // 0042EB3A mov esi, 0x01
loc_0042EB40:
    c.ecx = R32(c.esp + 0x20u);  // 0042EB40 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 0042EB44 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0042EB49 jnb 0x0042EB54
        c.eax = R32(c.esp + 0x18u);  // 0042EB4B mov eax, [esp+0x18]
        c.ebp = c.edi + c.eax * 1;  // 0042EB4F lea ebp, [edi+eax*1]
        goto loc_0042EB69;  // 0042EB52 jmp 0x0042EB69
    }
    c.ecx = c.esi + 0x3u;  // 0042EB54 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042EB57 push ecx
    Push(c, c.esi);  // 0042EB58 push esi
    c.ecx = c.esp + 0x20u;  // 0042EB59 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0042EB62);  // 0042EB5D call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0042EB62 mov edx, [esp+0x18]
    c.ebp = c.edi + c.edx * 1;  // 0042EB66 lea ebp, [edi+edx*1]
loc_0042EB69:
    Push(c, c.ecx);  // 0042EB69 push ecx
    c.eax = c.ebp;  // 0042EB6A mov eax, ebp
    c.eax = R32(c.eax);  // 0042EB6C mov eax, [eax]
    c.ecx = c.esp;  // 0042EB6E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0042EB70 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0042EB74 mov [ecx], eax
    CallAt(c, 0x00197520, 0x0042EB7B);  // 0042EB76 call 0x00197520
    c.ecx = R32(c.esp + 0x24u);  // 0042EB7B mov ecx, [esp+0x24]
    c.ebx = c.eax;  // 0042EB7F mov ebx, eax
    c.eax = c.esi - 0x1u;  // 0042EB81 lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 0042EB84 add esp, 0x04
    if (c.eax >= c.ecx) {  // 0042EB89 jb 0x0042EBA0
        c.ecx = c.esi + 0x3u;  // 0042EB8B lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0042EB8E push ecx
        Push(c, c.esi);  // 0042EB8F push esi
        c.ecx = c.esp + 0x20u;  // 0042EB90 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0042EB99);  // 0042EB94 call 0x00015A90
        c.edx = R32(c.esp + 0x18u);  // 0042EB99 mov edx, [esp+0x18]
        c.ebp = c.edi + c.edx * 1;  // 0042EB9D lea ebp, [edi+edx*1]
    }
    c.eax = R32(c.ebp);  // 0042EBA0 mov eax, [ebp]
    Push(c, 0x0u);  // 0042EBA3 push 0x00
    Push(c, 0x0u);  // 0042EBA5 push 0x00
    Push(c, 0x0u);  // 0042EBA7 push 0x00
    Push(c, c.ebx);  // 0042EBA9 push ebx
    Push(c, c.eax);  // 0042EBAA push eax
    CallAt(c, R32(0x9221DCu), 0x0042EBB1);  // 0042EBAB call [0x009221DC]
    Push(c, 0x40000000u);  // 0042EBB1 push 0x40000000
    CallAt(c, R32(0x922230u), 0x0042EBBC);  // 0042EBB6 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042EBBC fadd [0x0083EB20]
    c.esp = c.esp + 0x14u;  // 0042EBC2 add esp, 0x14
    FstpF(c, c.esp);  // 0042EBC5 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0042EBCD);  // 0042EBC8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0042EBCD add esp, 0x04
    c.esi = c.esi + 1u;  // 0042EBD0 inc esi
    c.ecx = 0u;  // 0042EBD1 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0042EBD3 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0042EBD6 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 0042EBDC setl cl
    c.eax = c.ecx;  // 0042EBDF mov eax, ecx
    if (c.eax != 0) goto loc_0042EB40;  // 0042EBE3 jnz 0x0042EB40
    c.eax = R32(c.esp + 0x18u);  // 0042EBE9 mov eax, [esp+0x18]
    ua = c.eax;
    W8(c.esp + 0x38u, uint8_t((c.ecx & 0xFF)));  // 0042EBEF mov byte ptr [esp+0x38], cl
    if (ua != 0) {  // 0042EBF3 jz 0x0042EBFE
        Push(c, c.eax);  // 0042EBF5 push eax
        CallAt(c, 0x002F5E10, 0x0042EBFB);  // 0042EBF6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042EBFB add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 0042EBFE mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0042EC04 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != 0) {  // 0042EC0C jz 0x0042EC17
        Push(c, c.eax);  // 0042EC0E push eax
        CallAt(c, 0x002F5E10, 0x0042EC14);  // 0042EC0F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042EC14 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0042EC17 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0042EC1B pop edi
    c.esi = Pop(c);  // 0042EC1C pop esi
    c.ebp = Pop(c);  // 0042EC1D pop ebp
    W32(c.fs_base, c.ecx);  // 0042EC1E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042EC25 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0042EC26 add esp, 0x2C
    return Ret(c);  // 0042EC29 ret
}

// BroLvl_prologue_WaitLoop_434380 (00434380): a piece of FUN_004340f0 (+0x290); the texts g_player_maxhealth; calls ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, Scr_AddThreadImport, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, Scr_Wait; the script interface's 0x922188, 0x9222DC, 0x922B20, 0x922B90; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitLoop_434380(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x921CBCu);  // 00434380 mov eax, [0x00921CBC]
    c.esp = c.esp - 0x30u;  // 00434385 sub esp, 0x30
    Push(c, c.ebx);  // 00434388 push ebx
    Push(c, c.ebp);  // 00434389 push ebp
    c.ebx = 0u;  // 0043438A xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0043438E push esi
    Push(c, c.edi);  // 0043438F push edi
    if (ua != ub) {  // 00434390 jz 0x00434397
        c.eax = c.eax + 0x4u;  // 00434392 add eax, 0x04
        goto loc_00434399;  // 00434395 jmp 0x00434399
    }
    c.eax = 0u;  // 00434397 xor eax, eax
loc_00434399:
    c.eax = R32(c.eax);  // 00434399 mov eax, [eax]
    Push(c, 0x8D4BAC3u);  // 0043439B push 0x8D4BAC3
    Push(c, c.eax);  // 004343A0 push eax
    CallAt(c, R32(0x922188u), 0x004343A7);  // 004343A1 call [0x00922188]
    c.esi = R32(c.esp + 0x50u);  // 004343A7 mov esi, [esp+0x50]
    c.esp = c.esp + 0x4u;  // 004343AB add esp, 0x04
    c.eax = c.esp;  // 004343AE mov eax, esp
    W32(c.eax, c.esi);  // 004343B0 mov [eax], esi
    CallAt(c, 0x001904F0, 0x004343B7);  // 004343B2 call 0x001904F0
    LoadSS(c, 0, R32(0x83EB24u));  // 004343B7 movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 004343BF movss [eax], xmm0
    c.eax = c.esp;  // 004343C3 mov eax, esp
    W32(c.eax, c.esi);  // 004343C5 mov [eax], esi
    CallAt(c, 0x0018FB10, 0x004343CC);  // 004343C7 call 0x0018FB10
    LoadSS(c, 0, R32(0x83EBA8u));  // 004343CC movss xmm0, dword ptr [0x0083EBA8]
    W32(c.eax, c.xmm[0].u[0]);  // 004343D4 movss [eax], xmm0
    c.eax = c.esp;  // 004343D8 mov eax, esp
    W32(c.eax, c.esi);  // 004343DA mov [eax], esi
    CallAt(c, 0x00194630, 0x004343E1);  // 004343DC call 0x00194630
    LoadSS(c, 0, R32(0x83EBA8u));  // 004343E1 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.eax, c.xmm[0].u[0]);  // 004343E9 movss [eax], xmm0
    c.eax = c.esp;  // 004343ED mov eax, esp
    W32(c.eax, c.esi);  // 004343EF mov [eax], esi
    CallAt(c, 0x00193310, 0x004343F6);  // 004343F1 call 0x00193310
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004343F6 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 004343FE movss [eax], xmm0
    c.eax = c.esp;  // 00434402 mov eax, esp
    Push(c, 0x42C870u);  // 00434404 push 0x42C870
    Push(c, c.ebx);  // 00434409 push ebx
    Push(c, c.ebx);  // 0043440A push ebx
    Push(c, c.ebx);  // 0043440B push ebx
    Push(c, c.ebx);  // 0043440C push ebx
    W32(c.eax, c.esi);  // 0043440D mov [eax], esi
    CallAt(c, 0x0011A910, 0x00434414);  // 0043440F call 0x0011A910
    Push(c, 0x832FF8u);  // 00434414 push 0x832FF8
    CallAt(c, R32(0x9222DCu), 0x0043441F);  // 00434419 call [0x009222DC]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0043441F cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 00434423 mulss xmm0, [0x0083EC24]
    c.esp = c.esp + 0x1Cu;  // 0043442B add esp, 0x1C
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0043442E cvttss2si ebp, xmm0
loc_00434432:
    c.eax = R32(0x921CD0u);  // 00434432 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00434437 push eax
    c.ecx = c.esp + 0x2Cu;  // 00434438 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0043443C push ecx
    CallAt(c, R32(0x922B20u), 0x00434443);  // 0043443D call [0x00922B20]
    c.edx = R32(c.eax);  // 00434443 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00434445 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x7F4EF0u));  // 00434448 movss xmm0, dword ptr [0x007F4EF0]
    W32(c.esp + 0x18u, c.edx);  // 00434450 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 00434454 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00434457 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x10u);
    W32(c.esp + 0x14u, c.ecx);  // 0043445F mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 00434463 mov [esp+0x18], edx
    if (!(fa > fb)) goto loc_00434518;  // 00434467 jbe 0x00434518
    c.eax = R32(0x921CD0u);  // 0043446D mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00434472 push eax
    c.ecx = c.esp + 0x38u;  // 00434473 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00434477 push ecx
    CallAt(c, R32(0x922B20u), 0x0043447E);  // 00434478 call [0x00922B20]
    c.edx = R32(c.eax);  // 0043447E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00434480 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x7F6764u));  // 00434483 movss xmm0, dword ptr [0x007F6764]
    W32(c.esp + 0x24u, c.edx);  // 0043448B mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0043448F mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00434492 add esp, 0x08
    W32(c.esp + 0x20u, c.ecx);  // 00434495 mov [esp+0x20], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x20u);
    W32(c.esp + 0x24u, c.edx);  // 0043449E mov [esp+0x24], edx
    if (!(fa > fb)) goto loc_00434518;  // 004344A2 jbe 0x00434518
    c.eax = R32(0x921CD0u);  // 004344A4 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 004344A9 push eax
    CallAt(c, R32(0x922B90u), 0x004344B0);  // 004344AA call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004344B0 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_00434518;  // 004344B5 jle 0x00434518
    c.ecx = R32(0x921CBCu);  // 004344B7 mov ecx, [0x00921CBC]
    if (uint32_t(R8(c.ecx + 0x869u)) != (c.ebx & 0xFF)) goto loc_00434518;  // 004344C3 jnz 0x00434518
    Push(c, c.esi);  // 004344C5 push esi
    CallAt(c, 0x0011DB20, 0x004344CB);  // 004344C6 call 0x0011DB20
    c.edi = c.eax;  // 004344CB mov edi, eax
    c.esp = c.esp + 0x4u;  // 004344CD add esp, 0x04
    if (c.edi == c.ebx) {  // 004344D2 jnz 0x004344D9
        c.edi = 0x922E94u;  // 004344D4 mov edi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 004344D9 push 0xD60D0AE
    c.ecx = c.edi;  // 004344DE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004344E5);  // 004344E0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004344E7 jnz 0x004344FE
        c.edx = c.esp + 0x48u;  // 004344E9 lea edx, [esp+0x48]
        Push(c, c.edx);  // 004344ED push edx
        Push(c, 0xD60D0AEu);  // 004344EE push 0xD60D0AE
        c.ecx = c.edi;  // 004344F3 mov ecx, edi
        W32(c.esp + 0x50u, c.ebx);  // 004344F5 mov [esp+0x50], ebx
        CallAt(c, 0x00458E10, 0x004344FE);  // 004344F9 call 0x00458E10
    }
    c.ecx = R32(0x921CD0u);  // 004344FE mov ecx, [0x00921CD0]
    Push(c, 0x3F000000u);  // 00434504 push 0x3F000000
    W32(c.eax, c.ecx);  // 00434509 mov [eax], ecx
    CallAt(c, 0x0011E4F0, 0x00434510);  // 0043450B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00434510 add esp, 0x04
    goto loc_00434432;  // 00434513 jmp 0x00434432
loc_00434518:
    Push(c, c.esi);  // 00434518 push esi
    CallAt(c, 0x0011DB20, 0x0043451E);  // 00434519 call 0x0011DB20
    c.edi = c.eax;  // 0043451E mov edi, eax
    c.esp = c.esp + 0x4u;  // 00434520 add esp, 0x04
    if (c.edi == c.ebx) {  // 00434525 jnz 0x0043452C
        c.edi = 0x922E94u;  // 00434527 mov edi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 0043452C push 0xD60D0AE
    c.ecx = c.edi;  // 00434531 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00434538);  // 00434533 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0043453A jnz 0x00434551
        c.edx = c.esp + 0x48u;  // 0043453C lea edx, [esp+0x48]
        Push(c, c.edx);  // 00434540 push edx
        Push(c, 0xD60D0AEu);  // 00434541 push 0xD60D0AE
        c.ecx = c.edi;  // 00434546 mov ecx, edi
        W32(c.esp + 0x50u, c.ebx);  // 00434548 mov [esp+0x50], ebx
        CallAt(c, 0x00458E10, 0x00434551);  // 0043454C call 0x00458E10
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00434551 mov ecx, [esp+0x4C]
    Push(c, 0x3F000000u);  // 00434555 push 0x3F000000
    W32(c.eax, c.ecx);  // 0043455A mov [eax], ecx
    CallAt(c, 0x0011E4F0, 0x00434561);  // 0043455C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00434561 add esp, 0x04
    goto loc_00434432;  // 00434564 jmp 0x00434432
}

// BroLvl_prologue_Event4Chains_WaitTill_434CB0 (00434CB0): a piece of BroLvl_prologue_Event4Chains (+0x420); the texts sometimes, event4_tiger_support, event4_tiger_support_ai; calls ScriptString_FromText, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, ScriptString_Release, Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE, BroLvl_prologue_StartThreadsOnArgs; an SEH frame
void BroLvl_prologue_Event4Chains_WaitTill_434CB0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00434CB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00434CB6 push 0xFFFFFFFF
    Push(c, 0x33C510u);  // 00434CB8 push 0x33C510
    Push(c, c.eax);  // 00434CBD push eax
    c.eax = R32(0x921CBCu);  // 00434CBE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00434CC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00434CCA sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 00434CCF push esi
    Push(c, c.edi);  // 00434CD0 push edi
    if (ua != 0) {  // 00434CD1 jz 0x00434CD8
        c.edi = c.eax + 0x4u;  // 00434CD3 lea edi, [eax+0x04]
        goto loc_00434CDA;  // 00434CD6 jmp 0x00434CDA
    }
    c.edi = 0u;  // 00434CD8 xor edi, edi
loc_00434CDA:
    Push(c, 0x7F5CD0u);  // 00434CDA push 0x7F5CD0
    c.ecx = c.esp + 0x10u;  // 00434CDF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00434CE8);  // 00434CE3 call 0x0011EB50
    c.esi = c.eax;  // 00434CE8 mov esi, eax
    Push(c, 0x7F682Cu);  // 00434CEA push 0x7F682C
    c.ecx = c.esp + 0xCu;  // 00434CEF lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x0u);  // 00434CF3 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x00434D00);  // 00434CFB call 0x0011EB50
    Push(c, c.esi);  // 00434D00 push esi
    Push(c, 0x922E90u);  // 00434D01 push 0x922E90
    Push(c, 0x922EBCu);  // 00434D06 push 0x922EBC
    Push(c, 0x922E90u);  // 00434D0B push 0x922E90
    Push(c, c.eax);  // 00434D10 push eax
    Push(c, c.ecx);  // 00434D11 push ecx
    c.ecx = R32(c.edi);  // 00434D12 mov ecx, [edi]
    c.eax = c.esp;  // 00434D14 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00434D16 mov [esp+0x2C], esp
    Push(c, 0x159530u);  // 00434D1A push 0x159530
    Push(c, 0x0u);  // 00434D1F push 0x00
    Push(c, 0x0u);  // 00434D21 push 0x00
    Push(c, 0x0u);  // 00434D23 push 0x00
    Push(c, 0x0u);  // 00434D25 push 0x00
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00434D27 mov byte ptr [esp+0x4C], 0x01
    W32(c.eax, c.ecx);  // 00434D2C mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x00434D33);  // 00434D2E call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 00434D33 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 00434D36 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00434D3A mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00434D44);  // 00434D3F call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00434D44 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 00434D47 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 00434D4B mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x00434D54);  // 00434D4F call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00434D54 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00434D5B jz 0x00434D62
        c.ecx = c.eax + 0x4u;  // 00434D5D lea ecx, [eax+0x04]
        goto loc_00434D64;  // 00434D60 jmp 0x00434D64
    }
    c.ecx = 0u;  // 00434D62 xor ecx, ecx
loc_00434D64:
    c.edx = R32(c.ecx);  // 00434D64 mov edx, [ecx]
    c.eax = 0x4C979D32u;  // 00434D66 mov eax, 0x4C979D32
    Push(c, c.eax);  // 00434D6B push eax
    Push(c, c.ecx);  // 00434D6C push ecx
    c.eax = c.esp;  // 00434D6D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00434D6F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00434D73 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00434D7A);  // 00434D75 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00434D7A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00434D7F add esp, 0x08
    if (c.eax != 0) {  // 00434D84 jz 0x00434D8B
        c.esi = c.eax + 0x4u;  // 00434D86 lea esi, [eax+0x04]
        goto loc_00434D8D;  // 00434D89 jmp 0x00434D8D
    }
    c.esi = 0u;  // 00434D8B xor esi, esi
loc_00434D8D:
    Push(c, 0x7F682Cu);  // 00434D8D push 0x7F682C
    c.ecx = c.esp + 0x14u;  // 00434D92 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00434D9B);  // 00434D96 call 0x0011EB50
    Push(c, c.eax);  // 00434D9B push eax
    Push(c, c.ecx);  // 00434D9C push ecx
    c.ecx = R32(c.esi);  // 00434D9D mov ecx, [esi]
    c.eax = c.esp;  // 00434D9F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00434DA1 mov [esp+0x1C], esp
    Push(c, 0x13C0D0u);  // 00434DA5 push 0x13C0D0
    Push(c, 0x0u);  // 00434DAA push 0x00
    Push(c, 0x0u);  // 00434DAC push 0x00
    Push(c, 0x0u);  // 00434DAE push 0x00
    Push(c, 0x0u);  // 00434DB0 push 0x00
    W32(c.esp + 0x3Cu, 0x2u);  // 00434DB2 mov dword ptr [esp+0x3C], 0x02
    W32(c.eax, c.ecx);  // 00434DBA mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00434DC1);  // 00434DBC call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00434DC1 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00434DC4 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 00434DC8 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x00434DD1);  // 00434DCC call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00434DD1 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00434DD8 jz 0x00434DDF
        c.esi = c.eax + 0x4u;  // 00434DDA lea esi, [eax+0x04]
        goto loc_00434DE1;  // 00434DDD jmp 0x00434DE1
    }
    c.esi = 0u;  // 00434DDF xor esi, esi
loc_00434DE1:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00434DE1 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 00434DE9 push ecx
    c.eax = c.esp;  // 00434DEA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00434DEC mov [esp+0x18], esp
    Push(c, c.ecx);  // 00434DF0 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00434DF1 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00434DF5 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x1Cu, c.esp);  // 00434DFD mov [esp+0x1C], esp
    c.eax = c.esp;  // 00434E01 mov eax, esp
    Push(c, c.ecx);  // 00434E03 push ecx
    c.ecx = c.esp;  // 00434E04 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00434E06 mov [esp+0x20], esp
    Push(c, 0x7F6814u);  // 00434E0A push 0x7F6814
    W32(c.eax, c.xmm[0].u[0]);  // 00434E0F movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00434E18);  // 00434E13 call 0x0011EB50
    c.edx = R32(c.esi);  // 00434E18 mov edx, [esi]
    Push(c, c.ecx);  // 00434E1A push ecx
    c.eax = c.esp;  // 00434E1B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00434E1D mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00434E21 mov [eax], edx
    CallAt(c, 0x004309B0, 0x00434E28);  // 00434E23 call 0x004309B0
    c.ecx = R32(c.esp + 0x28u);  // 00434E28 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00434E2C add esp, 0x10
    c.edi = Pop(c);  // 00434E2F pop edi
    W32(c.fs_base, c.ecx);  // 00434E30 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00434E37 pop esi
    c.esp = c.esp + 0x1Cu;  // 00434E38 add esp, 0x1C
    return Ret(c);  // 00434E3B ret
}

// BroLvl_prologue_WaitLoop_43D148 (0043D148): a piece of FUN_0043c390 (+0xDB8); the texts grenade; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Wait, DynArray_Resize, BroLvl_prologue_RunOnLoop_431E90; the script interface's 0x922B20, 0x92226C, 0x922230; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitLoop_43D148(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp;  // 0043D148 lea esp, [esp]
loc_0043D150:
    Push(c, 0x82B690u);  // 0043D150 push 0x82B690
    c.ecx = c.esp + 0x14u;  // 0043D155 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0043D15E);  // 0043D159 call 0x0011EB50
    Push(c, c.ebx);  // 0043D15E push ebx
    c.eax = c.esp + 0x1Cu;  // 0043D15F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0043D163 push eax
    c.ecx = c.esp + 0x18u;  // 0043D164 lea ecx, [esp+0x18]
    Push(c, c.edi);  // 0043D168 push edi
    Push(c, c.ecx);  // 0043D169 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0043D16A mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011F5D0, 0x0043D174);  // 0043D16F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0043D174 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0043D177 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0043D17B mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0043D184);  // 0043D17F call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0043D184 mov eax, [esp+0x20]
    if (c.eax == c.ebx) {  // 0043D18A jnz 0x0043D19B
        Push(c, 0x3F000000u);  // 0043D18C push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x0043D196);  // 0043D191 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0043D196 add esp, 0x04
        goto loc_0043D150;  // 0043D199 jmp 0x0043D150
    }
    c.edx = 0u;  // 0043D19B xor edx, edx
    c.esi = 0u;  // 0043D19D xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0043D1A1 setnle dl
    c.eax = c.edx;  // 0043D1A4 mov eax, edx
    if (c.eax == c.ebx) goto loc_0043D295;  // 0043D1A8 jz 0x0043D295
    W32(c.esp + 0x14u, c.ebp);  // 0043D1AE mov [esp+0x14], ebp
loc_0043D1B2:
    c.eax = R32(0x921CD0u);  // 0043D1B2 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0043D1B7 push eax
    c.ecx = c.esp + 0x40u;  // 0043D1B8 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0043D1BC push ecx
    CallAt(c, R32(0x922B20u), 0x0043D1C3);  // 0043D1BD call [0x00922B20]
    c.edx = R32(c.eax);  // 0043D1C3 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0043D1C5 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0043D1C9 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0043D1CC mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043D1D0 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0043D1D3 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0043D1D7 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x2Cu, c.edx);  // 0043D1DC mov [esp+0x2C], edx
    if (ua < ub) {  // 0043D1E0 jnb 0x0043D1EB
        c.eax = R32(c.esp + 0x18u);  // 0043D1E2 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0043D1E6 lea eax, [eax+esi*4]
        goto loc_0043D203;  // 0043D1E9 jmp 0x0043D203
    }
    c.eax = c.esi + 0x1u;  // 0043D1EB lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0043D1EE lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0043D1F1 push ecx
    Push(c, c.eax);  // 0043D1F2 push eax
    c.ecx = c.esp + 0x20u;  // 0043D1F3 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0043D1FC);  // 0043D1F7 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0043D1FC mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 0043D200 lea eax, [edx+esi*4]
loc_0043D203:
    c.eax = R32(c.eax);  // 0043D203 mov eax, [eax]
    Push(c, c.eax);  // 0043D205 push eax
    c.ecx = c.esp + 0x4Cu;  // 0043D206 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0043D20A push ecx
    CallAt(c, R32(0x922B20u), 0x0043D211);  // 0043D20B call [0x00922B20]
    c.edx = R32(c.eax);  // 0043D211 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0043D213 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0043D217 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0043D21A mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043D21E mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 0043D221 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0043D225 push eax
    c.ecx = c.esp + 0x3Cu;  // 0043D226 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0043D22A push ecx
    W32(c.esp + 0x48u, c.edx);  // 0043D22B mov [esp+0x48], edx
    CallAt(c, R32(0x92226Cu), 0x0043D235);  // 0043D22F call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x24u)));  // 0043D235 fld [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0043D239 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0043D23C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0043D23E fstp st0
    if (da > db) {  // 0043D240 jbe 0x0043D249
        c.eax = 0x1u;  // 0043D242 mov eax, 0x01
        goto loc_0043D24B;  // 0043D247 jmp 0x0043D24B
    }
    c.eax = 0u;  // 0043D249 xor eax, eax
loc_0043D24B:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0043D24B cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0043D256 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043D288;  // 0043D25A jnp 0x0043D288
    c.eax = R32(0x921CBCu);  // 0043D25C mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0043D263 jz 0x0043D26A
        c.eax = c.eax + 0x4u;  // 0043D265 add eax, 0x04
        goto loc_0043D26C;  // 0043D268 jmp 0x0043D26C
    }
    c.eax = 0u;  // 0043D26A xor eax, eax
loc_0043D26C:
    c.edx = R32(0x922EBCu);  // 0043D26C mov edx, [0x00922EBC]
    c.eax = R32(c.eax);  // 0043D272 mov eax, [eax]
    c.ecx = 0x226688FCu;  // 0043D274 mov ecx, 0x226688FC
    Push(c, c.edx);  // 0043D279 push edx
    Push(c, c.ecx);  // 0043D27A push ecx
    Push(c, c.ecx);  // 0043D27B push ecx
    c.ecx = c.esp;  // 0043D27C mov ecx, esp
    W32(c.ecx, c.eax);  // 0043D27E mov [ecx], eax
    CallAt(c, 0x00431E90, 0x0043D285);  // 0043D280 call 0x00431E90
    c.esp = c.esp + 0xCu;  // 0043D285 add esp, 0x0C
loc_0043D288:
    c.eax = R32(c.esp + 0x20u);  // 0043D288 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0043D28C inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0043D1B2;  // 0043D28F jl 0x0043D1B2
loc_0043D295:
    Push(c, 0x40400000u);  // 0043D295 push 0x40400000
    CallAt(c, R32(0x922230u), 0x0043D2A0);  // 0043D29A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0043D2A0 fadd [0x0083EC9C]
    FstpF(c, c.esp);  // 0043D2A6 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0043D2AE);  // 0043D2A9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0043D2AE add esp, 0x04
    goto loc_0043D150;  // 0043D2B1 jmp 0x0043D150
}

// BroLvl_prologue_Event1StukaCrash_WaitTill_454854 (00454854): a piece of BroLvl_prologue_Event1StukaCrash (+0xE64); the texts targetname, event2_chain2; calls Scr_WaitTill, Scr_Wait, BroLvl_prologue_Event2KickDoor, ScriptString_FromText, ScriptString_Release, HashMap_Find_PROLOGUE; the script interface's 0x922928, 0x92216C, 0x9221A4, 0x9221CC, 0x922618; no return of its own (runs on or jumps on)
void BroLvl_prologue_Event1StukaCrash_WaitTill_454854(X86Context& c) {
    W32(c.esp + 0x20u, c.esp);  // 00454854 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00454858 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x0045485F);  // 0045485A call 0x0011E570
    Push(c, 0x3F800000u);  // 0045485F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00454869);  // 00454864 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00454869 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0045486E add esp, 0x0C
    if (c.eax != c.ebx) {  // 00454873 jz 0x0045487A
        c.eax = c.eax + 0x4u;  // 00454875 add eax, 0x04
        goto loc_0045487C;  // 00454878 jmp 0x0045487C
    }
    c.eax = 0u;  // 0045487A xor eax, eax
loc_0045487C:
    c.esi = R32(c.eax);  // 0045487C mov esi, [eax]
    Push(c, 0xCu);  // 0045487E push 0x0C
    CallAt(c, R32(0x922928u), 0x00454886);  // 00454880 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454886 add esp, 0x04
    if (c.eax != c.ebx) {  // 0045488B jz 0x0045489F
        W32(c.eax, 0x7F5BA0u);  // 0045488D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42A820u);  // 00454893 mov dword ptr [eax+0x04], 0x42A820
        W32(c.eax + 0x8u, c.esi);  // 0045489A mov [eax+0x08], esi
        goto loc_004548A1;  // 0045489D jmp 0x004548A1
    }
    c.eax = 0u;  // 0045489F xor eax, eax
loc_004548A1:
    Push(c, c.ebx);  // 004548A1 push ebx
    Push(c, c.eax);  // 004548A2 push eax
    Push(c, c.esi);  // 004548A3 push esi
    Push(c, c.ebx);  // 004548A4 push ebx
    Push(c, c.ebx);  // 004548A5 push ebx
    Push(c, c.ebx);  // 004548A6 push ebx
    CallAt(c, R32(0x92216Cu), 0x004548AD);  // 004548A7 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004548AD mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004548B2 add esp, 0x18
    if (c.eax != c.ebx) {  // 004548B7 jz 0x004548BE
        c.ecx = c.eax + 0x4u;  // 004548B9 lea ecx, [eax+0x04]
        goto loc_004548C0;  // 004548BC jmp 0x004548C0
    }
    c.ecx = 0u;  // 004548BE xor ecx, ecx
loc_004548C0:
    Push(c, c.ecx);  // 004548C0 push ecx
    c.ecx = R32(c.ecx);  // 004548C1 mov ecx, [ecx]
    c.eax = c.esp;  // 004548C3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004548C5 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004548C9 mov [eax], ecx
    CallAt(c, 0x00433C30, 0x004548D0);  // 004548CB call 0x00433C30
    c.eax = R32(0x921CBCu);  // 004548D0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 004548D5 add esp, 0x04
    if (c.eax != c.ebx) {  // 004548DA jz 0x004548E1
        c.eax = c.eax + 0x4u;  // 004548DC add eax, 0x04
        goto loc_004548E3;  // 004548DF jmp 0x004548E3
    }
    c.eax = 0u;  // 004548E1 xor eax, eax
loc_004548E3:
    c.eax = R32(c.eax);  // 004548E3 mov eax, [eax]
    Push(c, 0x9DD1EAE1u);  // 004548E5 push 0x9DD1EAE1
    Push(c, c.eax);  // 004548EA push eax
    CallAt(c, R32(0x9221A4u), 0x004548F1);  // 004548EB call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004548F1 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004548F4 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004548F9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00454902);  // 004548FD call 0x0011EB50
    Push(c, 0x7F89B0u);  // 00454902 push 0x7F89B0
    c.ecx = c.esp + 0x1Cu;  // 00454907 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0x4u);  // 0045490B mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00454918);  // 00454913 call 0x0011EB50
    Push(c, c.ebx);  // 00454918 push ebx
    Push(c, c.ebx);  // 00454919 push ebx
    c.edx = c.esp + 0x1Cu;  // 0045491A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0045491E push edx
    c.eax = c.esp + 0x24u;  // 0045491F lea eax, [esp+0x24]
    Push(c, c.eax);  // 00454923 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00454924 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0045492F);  // 00454929 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0045492F add esp, 0x10
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00454932 or ebp, 0xFFFFFFFF
    if (c.eax == c.ebp) c.eax = c.ebx;  // 00454937 cmovz eax, ebx (flags of 00454935 cmp eax, ebp)
    c.ecx = c.esp + 0x18u;  // 0045493A lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0045493E mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00454942 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x0045494C);  // 00454947 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0045494C lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebp);  // 00454950 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x00454959);  // 00454954 call 0x0011D640
    c.edx = R32(0x921CD0u);  // 00454959 mov edx, [0x00921CD0]
    c.ecx = c.esp + 0x10u;  // 0045495F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00454963 push ecx
    Push(c, c.edx);  // 00454964 push edx
    CallAt(c, R32(0x922618u), 0x0045496B);  // 00454965 call [0x00922618]
    c.eax = R32(0x921CBCu);  // 0045496B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00454970 add esp, 0x08
    if (c.eax != c.ebx) {  // 00454975 jz 0x0045497C
        c.eax = c.eax + 0x4u;  // 00454977 add eax, 0x04
        goto loc_0045497E;  // 0045497A jmp 0x0045497E
    }
    c.eax = 0u;  // 0045497C xor eax, eax
loc_0045497E:
    c.esi = R32(c.eax);  // 0045497E mov esi, [eax]
    Push(c, 0xCu);  // 00454980 push 0x0C
    CallAt(c, R32(0x922928u), 0x00454988);  // 00454982 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454988 add esp, 0x04
    if (c.eax != c.ebx) {  // 0045498D jz 0x004549A1
        W32(c.eax, 0x7F5BA0u);  // 0045498F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42AF40u);  // 00454995 mov dword ptr [eax+0x04], 0x42AF40
        W32(c.eax + 0x8u, c.esi);  // 0045499C mov [eax+0x08], esi
        goto loc_004549A3;  // 0045499F jmp 0x004549A3
    }
    c.eax = 0u;  // 004549A1 xor eax, eax
loc_004549A3:
    Push(c, c.ebx);  // 004549A3 push ebx
    Push(c, c.eax);  // 004549A4 push eax
    Push(c, c.esi);  // 004549A5 push esi
    Push(c, c.ebx);  // 004549A6 push ebx
    Push(c, c.ebx);  // 004549A7 push ebx
    Push(c, c.ebx);  // 004549A8 push ebx
    CallAt(c, R32(0x92216Cu), 0x004549AF);  // 004549A9 call [0x0092216C]
    c.esi = R32(0x921CBCu);  // 004549AF mov esi, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004549B5 add esp, 0x18
    c.eax = c.esp + 0x18u;  // 004549B8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004549BC push eax
    c.ecx = c.esp + 0x18u;  // 004549BD lea ecx, [esp+0x18]
    c.esi = c.esi + 0x2E8u;  // 004549C1 add esi, 0x2E8
    Push(c, c.ecx);  // 004549C7 push ecx
    c.ecx = c.esi;  // 004549C8 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 004549CA mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x004549D3);  // 004549CE call 0x0045E6D0
    return Jump(c, 0x004549D3);  // 004549CE runs on into 004549D3 (its return address)
    return Jump(c, 0x004549D3);  // 004549CE runs on into 004549D3
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041A800) { decomp::BroLvl_prologue_WaitLoop_41A800(ctx); }
DECOMP_FUNC(0041D950) { decomp::BroLvl_prologue_WaitTillLoop_41D950(ctx); }
DECOMP_FUNC(0041E8B0) { decomp::BroLvl_prologue_Event5RedSmoke_WaitTillLoop_41E8B0(ctx); }
DECOMP_FUNC(0041EF60) { decomp::BroLvl_prologue_RunOn_41EF60(ctx); }
DECOMP_FUNC(004219E0) { decomp::BroLvl_prologue_StukaImpactFx_WaitTill_4219E0(ctx); }
DECOMP_FUNC(004244E0) { decomp::BroLvl_prologue_WaitTillLoop_4244E0(ctx); }
DECOMP_FUNC(00425170) { decomp::BroLvl_prologue_WaitTill_425170(ctx); }
DECOMP_FUNC(00427840) { decomp::BroLvl_prologue_WaitTillLoop_427840(ctx); }
DECOMP_FUNC(00427BD0) { decomp::BroLvl_prologue_RunOn_427BD0(ctx); }
DECOMP_FUNC(004297B0) { decomp::BroLvl_prologue_ArtilleryFireLoop_WaitLoop_4297B0(ctx); }
DECOMP_FUNC(0042E300) { decomp::BroLvl_prologue_RagdollFromBones_RunOnLoop_42E300(ctx); }
DECOMP_FUNC(0042E820) { decomp::BroLvl_prologue_Event5PopSmoke_WaitTill_42E820(ctx); }
DECOMP_FUNC(0042EA9D) { decomp::BroLvl_prologue_WaitLoop_42EA9D(ctx); }
DECOMP_FUNC(00434380) { decomp::BroLvl_prologue_WaitLoop_434380(ctx); }
DECOMP_FUNC(00434CB0) { decomp::BroLvl_prologue_Event4Chains_WaitTill_434CB0(ctx); }
DECOMP_FUNC(0043D148) { decomp::BroLvl_prologue_WaitLoop_43D148(ctx); }
DECOMP_FUNC(00454854) { decomp::BroLvl_prologue_Event1StukaCrash_WaitTill_454854(ctx); }
