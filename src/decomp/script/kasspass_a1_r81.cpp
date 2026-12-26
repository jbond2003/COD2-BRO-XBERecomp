// script / KASSPASS mission section, agent 1 round 81: kasspass level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_pass_WaitTillLoop_4F35C0 (004F35C0): the texts fire_trail_rocket_p38; calls ScriptString_FromRep, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922BA0, 0x922290, 0x922B20, 0x922414, 0x922214, 0x922268, 0x92250C, 0x9221DC, 0x922794, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitTillLoop_4F35C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F35C0 push 0xFFFFFFFF
    Push(c, 0x3464AAu);  // 004F35C2 push 0x3464AA
    c.eax = R32(c.fs_base);  // 004F35C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F35CD push eax
    W32(c.fs_base, c.esp);  // 004F35CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 004F35D5 sub esp, 0x6C
    LoadSS(c, 0, R32(0x922EB8u));  // 004F35D8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 004F35E0 push esi
    Push(c, c.edi);  // 004F35E1 push edi
    Push(c, 0x0u);  // 004F35E2 push 0x00
    c.ecx = c.esp + 0x74u;  // 004F35E4 lea ecx, [esp+0x74]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004F35E8 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004F35EE movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004F35F4 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, 0x0u);  // 004F35FA mov dword ptr [esp+0x64], 0x00
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004F3602 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004F3608 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004F360E movss [esp+0x70], xmm0
    CallAt(c, 0x0011D5D0, 0x004F3619);  // 004F3614 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 004F3619 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x84u);  // 004F3621 mov esi, [esp+0x84]
    c.eax = c.esp + 0x38u;  // 004F3628 lea eax, [esp+0x38]
    Push(c, c.esi);  // 004F362C push esi
    Push(c, c.eax);  // 004F362D push eax
    W32(c.esp + 0x84u, 0x0u);  // 004F362E mov dword ptr [esp+0x84], 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F3639 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F363F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F3645 movss [esp+0x30], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004F364B movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004F3651 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004F3657 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922BA0u), 0x004F3663);  // 004F365D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004F3663 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F3665 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x1Cu, c.ecx);  // 004F366D mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F3671 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 004F3674 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 004F3678 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 004F367B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004F367F push ecx
    c.edx = c.esp + 0x38u;  // 004F3680 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004F3684 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 004F3685 mov [esp+0x2C], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004F3689 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004F368F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004F3695 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922290u), 0x004F36A1);  // 004F369B call [0x00922290]
    c.eax = R32(c.esp + 0x3Cu);  // 004F36A1 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 004F36A5 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004F36A9 mov edx, [esp+0x44]
    W32(c.esp + 0x24u, c.eax);  // 004F36AD mov [esp+0x24], eax
    c.eax = c.esp + 0x48u;  // 004F36B1 lea eax, [esp+0x48]
    Push(c, c.esi);  // 004F36B5 push esi
    Push(c, c.eax);  // 004F36B6 push eax
    W32(c.esp + 0x30u, c.ecx);  // 004F36B7 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 004F36BB mov [esp+0x34], edx
    CallAt(c, R32(0x922B20u), 0x004F36C5);  // 004F36BF call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F36C5 mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0xACu));  // 004F36C7 movss xmm0, dword ptr [esp+0xAC]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 004F36D0 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004F36D6 mulss xmm1, xmm0
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 004F36DA movss [esp+0x9C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 004F36E3 movss xmm1, dword ptr [esp+0x30]
    W32(c.esp + 0x38u, c.ecx);  // 004F36E9 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F36ED mov edx, [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004F36F0 mulss xmm1, xmm0
    W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 004F36F4 movss [esp+0xAC], xmm1
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 004F36FD movss xmm1, dword ptr [esp+0x2C]
    W32(c.esp + 0x3Cu, c.edx);  // 004F3703 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 004F3707 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 004F370A lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 004F370E push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004F370F mulss xmm1, xmm0
    Push(c, c.ecx);  // 004F3713 push ecx
    W32(c.esp + 0x48u, c.eax);  // 004F3714 mov [esp+0x48], eax
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 004F3718 movss [esp+0x58], xmm1
    CallAt(c, R32(0x922B20u), 0x004F3724);  // 004F371E call [0x00922B20]
    c.edx = R32(c.eax);  // 004F3724 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004F3726 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 004F3729 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x8u);  // 004F372D mov edx, [eax+0x08]
    W32(c.esp + 0x54u, c.edx);  // 004F3730 mov [esp+0x54], edx
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 004F3734 movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xA4u));  // 004F373A addss xmm0, [esp+0xA4]
    W32(c.esp + 0x50u, c.ecx);  // 004F3743 mov [esp+0x50], ecx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 004F3747 movss xmm1, dword ptr [esp+0x50]
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 004F374D movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x58u));  // 004F3753 addss xmm2, [esp+0x58]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xB4u));  // 004F3759 addss xmm1, [esp+0xB4]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 004F3762 movss [esp+0x4C], xmm2
    c.eax = R32(c.esp + 0x4Cu);  // 004F3768 mov eax, [esp+0x4C]
    Push(c, c.esi);  // 004F376C push esi
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 004F376D movss [esp+0x54], xmm1
    c.ecx = R32(c.esp + 0x54u);  // 004F3773 mov ecx, [esp+0x54]
    W32(c.esp + 0x2Cu, c.eax);  // 004F3777 mov [esp+0x2C], eax
    Push(c, 0x0u);  // 004F377B push 0x00
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004F377D movss [esp+0x5C], xmm0
    c.edx = R32(c.esp + 0x5Cu);  // 004F3783 mov edx, [esp+0x5C]
    c.eax = c.esp + 0x30u;  // 004F3787 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 004F378B mov [esp+0x34], ecx
    Push(c, c.eax);  // 004F378F push eax
    c.ecx = c.esp + 0x4Cu;  // 004F3790 lea ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.edx);  // 004F3794 mov [esp+0x3C], edx
    Push(c, c.ecx);  // 004F3798 push ecx
    c.edx = c.esp + 0x80u;  // 004F3799 lea edx, [esp+0x80]
    Push(c, c.edx);  // 004F37A0 push edx
    CallAt(c, R32(0x922414u), 0x004F37A7);  // 004F37A1 call [0x00922414]
    c.eax = R32(c.esp + 0x94u);  // 004F37A7 mov eax, [esp+0x94]
    Push(c, c.eax);  // 004F37AE push eax
    CallAt(c, R32(0x922214u), 0x004F37B5);  // 004F37AF call [0x00922214]
    c.esp = c.esp + 0x38u;  // 004F37B5 add esp, 0x38
    if (c.eax == 0) goto loc_004F385A;  // 004F37BA jz 0x004F385A
    c.edi = R32(c.esp + 0x88u);  // 004F37C0 mov edi, [esp+0x88]
    goto loc_004F37D0;  // 004F37C7 jmp 0x004F37D0
loc_004F37D0:
    if (R32(c.esp + 0x60u) != c.edi) goto loc_004F385A;  // 004F37D4 jnz 0x004F385A
    LoadSS(c, 3, R32(0x83EB98u));  // 004F37DA movss xmm3, dword ptr [0x0083EB98]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 004F37E2 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 004F37E8 movss xmm2, dword ptr [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004F37EE movss xmm0, dword ptr [esp+0x14]
    Push(c, c.esi);  // 004F37F4 push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 004F37F5 mulss xmm1, xmm3
    Push(c, 0x0u);  // 004F37F9 push 0x00
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 004F37FB mulss xmm2, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 004F37FF mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x64u));  // 004F3803 movss xmm3, dword ptr [esp+0x64]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x5Cu));  // 004F3809 addss xmm0, [esp+0x5C]
    c.ecx = c.esp + 0x10u;  // 004F380F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004F3813 push ecx
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 004F3814 addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 004F3818 movss xmm1, dword ptr [esp+0x64]
    c.edx = c.esp + 0x38u;  // 004F381E lea edx, [esp+0x38]
    Push(c, c.edx);  // 004F3822 push edx
    c.eax = c.esp + 0x60u;  // 004F3823 lea eax, [esp+0x60]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 004F3827 addss xmm1, xmm2
    Push(c, c.eax);  // 004F382B push eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004F382C movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 004F3832 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 004F3838 movss [esp+0x48], xmm3
    CallAt(c, R32(0x922414u), 0x004F3844);  // 004F383E call [0x00922414]
    c.ecx = R32(c.esp + 0x74u);  // 004F3844 mov ecx, [esp+0x74]
    Push(c, c.ecx);  // 004F3848 push ecx
    CallAt(c, R32(0x922214u), 0x004F384F);  // 004F3849 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004F384F add esp, 0x18
    if (c.eax != 0) goto loc_004F37D0;  // 004F3854 jnz 0x004F37D0
loc_004F385A:
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 004F385A movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F3860 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004F386B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004F388F;  // 004F386F jp 0x004F388F
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 004F3871 movss xmm1, dword ptr [esp+0x58]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004F387A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004F388F;  // 004F387E jp 0x004F388F
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 004F3880 movss xmm1, dword ptr [esp+0x5C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004F3889 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004F38A7;  // 004F388D jnp 0x004F38A7
loc_004F388F:
    c.edx = R32(c.esp + 0x54u);  // 004F388F mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 004F3893 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 004F3897 mov ecx, [esp+0x5C]
    W32(c.esp + 0x8u, c.edx);  // 004F389B mov [esp+0x08], edx
    W32(c.esp + 0xCu, c.eax);  // 004F389F mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.ecx);  // 004F38A3 mov [esp+0x10], ecx
loc_004F38A7:
    c.edx = c.esp + 0x8u;  // 004F38A7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004F38AB push edx
    c.eax = c.esp + 0x24u;  // 004F38AC lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F38B0 push eax
    CallAt(c, R32(0x922268u), 0x004F38B7);  // 004F38B1 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x94u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F38B7 fdiv [esp+0x94]
    Push(c, c.esi);  // 004F38BE push esi
    FstpF(c, c.esp + 0xA0u);  // 004F38BF fstp [esp+0xA0]
    CallAt(c, R32(0x92250Cu), 0x004F38CC);  // 004F38C6 call [0x0092250C]
    c.esp = c.esp + 0xCu;  // 004F38CC add esp, 0x0C
    Push(c, 0x8000E4u);  // 004F38CF push 0x8000E4
    c.ecx = c.esp + 0x88u;  // 004F38D4 lea ecx, [esp+0x88]
    CallAt(c, 0x0011EB50, 0x004F38E0);  // 004F38DB call 0x0011EB50
    Push(c, 0x0u);  // 004F38E0 push 0x00
    Push(c, 0x0u);  // 004F38E2 push 0x00
    Push(c, 0x0u);  // 004F38E4 push 0x00
    c.ecx = c.esp + 0x90u;  // 004F38E6 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 004F38ED push ecx
    Push(c, c.esi);  // 004F38EE push esi
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 004F38EF mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221DCu), 0x004F38FD);  // 004F38F7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004F38FD add esp, 0x14
    c.ecx = c.esp + 0x84u;  // 004F3900 lea ecx, [esp+0x84]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 004F3907 mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x004F3911);  // 004F390C call 0x0011D640
    c.edx = R32(c.esp + 0x90u);  // 004F3911 mov edx, [esp+0x90]
    c.eax = R32(c.esp + 0x94u);  // 004F3918 mov eax, [esp+0x94]
    Push(c, 0x0u);  // 004F391F push 0x00
    Push(c, c.edx);  // 004F3921 push edx
    Push(c, c.eax);  // 004F3922 push eax
    c.ecx = c.esp + 0x14u;  // 004F3923 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F3927 push ecx
    Push(c, c.esi);  // 004F3928 push esi
    CallAt(c, R32(0x922794u), 0x004F392F);  // 004F3929 call [0x00922794]
    c.esp = c.esp + 0x14u;  // 004F392F add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 004F3932 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 004F3937 push eax
    Push(c, c.ecx);  // 004F3938 push ecx
    c.eax = c.esp;  // 004F3939 mov eax, esp
    W32(c.esp + 0x8Cu, c.esp);  // 004F393B mov [esp+0x8C], esp
    W32(c.eax, c.esi);  // 004F3942 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F3949);  // 004F3944 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F3949 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F394E add esp, 0x08
    if (c.eax != 0) {  // 004F3953 jz 0x004F395A
        c.eax = c.eax + 0x4u;  // 004F3955 add eax, 0x04
        goto loc_004F395C;  // 004F3958 jmp 0x004F395C
    }
    c.eax = 0u;  // 004F395A xor eax, eax
loc_004F395C:
    c.edi = R32(c.eax);  // 004F395C mov edi, [eax]
    Push(c, 0x1Cu);  // 004F395E push 0x1C
    CallAt(c, R32(0x922928u), 0x004F3966);  // 004F3960 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004F3966 add esp, 0x04
    if (c.eax != 0) {  // 004F396B jz 0x004F39A0
        c.edx = R32(c.esp + 0x98u);  // 004F396D mov edx, [esp+0x98]
        c.ecx = R32(c.esp + 0x9Cu);  // 004F3974 mov ecx, [esp+0x9C]
        W32(c.eax, 0x7FFB24u);  // 004F397B mov dword ptr [eax], 0x7FFB24
        W32(c.eax + 0x4u, 0x4ED870u);  // 004F3981 mov dword ptr [eax+0x04], 0x4ED870
        W32(c.eax + 0x8u, c.edi);  // 004F3988 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004F398B mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edx);  // 004F398E mov [eax+0x10], edx
        c.edx = R32(c.esp + 0xA0u);  // 004F3991 mov edx, [esp+0xA0]
        W32(c.eax + 0x14u, c.ecx);  // 004F3998 mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.edx);  // 004F399B mov [eax+0x18], edx
        goto loc_004F39A2;  // 004F399E jmp 0x004F39A2
    }
    c.eax = 0u;  // 004F39A0 xor eax, eax
loc_004F39A2:
    Push(c, 0x0u);  // 004F39A2 push 0x00
    Push(c, c.eax);  // 004F39A4 push eax
    Push(c, c.edi);  // 004F39A5 push edi
    Push(c, 0x0u);  // 004F39A6 push 0x00
    Push(c, 0x0u);  // 004F39A8 push 0x00
    Push(c, 0x0u);  // 004F39AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F39B2);  // 004F39AC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F39B2 add esp, 0x18
    c.ecx = c.esp + 0x70u;  // 004F39B5 lea ecx, [esp+0x70]
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 004F39B9 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F39C6);  // 004F39C1 call 0x0011D640
    c.ecx = R32(c.esp + 0x74u);  // 004F39C6 mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 004F39CA pop edi
    W32(c.fs_base, c.ecx);  // 004F39CB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F39D2 pop esi
    c.esp = c.esp + 0x78u;  // 004F39D3 add esp, 0x78
    return Ret(c);  // 004F39D6 ret
}

// BroLvl_kasserine_pass_WaitLoop_4F95E0 (004F95E0): calls ScrField_Default_70C2E5BB, Scr_Wait, ScrField_Default_4D917BA7, Scr_StartThread_ent_b_PROLOGUE, Scr_AddThreadImport; the script interface's 0x922188, 0x922890, 0x9228A4, 0x922B20, 0x922268, 0x922260, 0x922230, 0x9228CC, 0x9221A4, 0x9228D4, 0x922894; a loop
void BroLvl_kasserine_pass_WaitLoop_4F95E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x4Cu;  // 004F95E0 sub esp, 0x4C
    Push(c, c.ebx);  // 004F95E3 push ebx
    Push(c, c.ebp);  // 004F95E4 push ebp
    Push(c, c.esi);  // 004F95E5 push esi
    c.esi = R32(c.esp + 0x5Cu);  // 004F95E6 mov esi, [esp+0x5C]
    Push(c, c.edi);  // 004F95EA push edi
    Push(c, 0x6730AE8u);  // 004F95EB push 0x6730AE8
    Push(c, c.esi);  // 004F95F0 push esi
    CallAt(c, R32(0x922188u), 0x004F95F7);  // 004F95F1 call [0x00922188]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7Cu)));  // 004F95F7 mov al, byte ptr [esp+0x7C]
    LoadSS(c, 0, R32(0x922EACu));  // 004F95FB movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x8u;  // 004F9603 add esp, 0x08
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004F9608 movss [esp+0x60], xmm0
    if (ua == 0) goto loc_004F9666;  // 004F960E jz 0x004F9666
    Push(c, c.ecx);  // 004F9610 push ecx
    c.eax = c.esp;  // 004F9611 mov eax, esp
    W32(c.eax, c.esi);  // 004F9613 mov [eax], esi
    CallAt(c, 0x0012B360, 0x004F961A);  // 004F9615 call 0x0012B360
    c.ecx = R32(c.eax);  // 004F961A mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F961C add esp, 0x04
    if (c.ecx != 0) goto loc_004F9666;  // 004F9621 jnz 0x004F9666
    Push(c, 0x0u);  // 004F9623 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F962A);  // 004F9625 call 0x0011E4F0
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x7Cu)));  // 004F962A cvtsi2ss xmm0, [esp+0x7C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004F9630 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 004F9636 mov eax, [esp+0x18]
    Push(c, c.eax);  // 004F963A push eax
    Push(c, 0x0u);  // 004F963B push 0x00
    Push(c, c.esi);  // 004F963D push esi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004F963E movss [esp+0x20], xmm0
    CallAt(c, R32(0x922890u), 0x004F964A);  // 004F9644 call [0x00922890]
    Push(c, c.esi);  // 004F964A push esi
    CallAt(c, R32(0x9228A4u), 0x004F9651);  // 004F964B call [0x009228A4]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F9651 fdiv [esp+0x24]
    FstpF(c, c.esp + 0x74u);  // 004F9655 fstp [esp+0x74]
    c.ecx = R32(c.esp + 0x74u);  // 004F9659 mov ecx, [esp+0x74]
    Push(c, c.ecx);  // 004F965D push ecx
    CallAt(c, 0x0011E4F0, 0x004F9663);  // 004F965E call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 004F9663 add esp, 0x18
loc_004F9666:
    c.xmm[0] = X86Xmm{};  // 004F9666 xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x70u);  // 004F9669 mov edi, [esp+0x70]
    c.ebp = R32(c.esp + 0x64u);  // 004F966D mov ebp, [esp+0x64]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F9671 movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 004F9677 mov eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F967B movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 004F9681 mov edx, [esp+0x2C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004F9685 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 004F968B mov ecx, [esp+0x34]
    W32(c.esp + 0x70u, c.edi);  // 004F968F mov [esp+0x70], edi
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 004F9693 movss xmm0, dword ptr [esp+0x70]
    fa = c.xmm[0].f[0]; fb = F(0x922EACu);
    W32(c.esp + 0x24u, c.eax);  // 004F96A0 mov [esp+0x24], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 004F96A4 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x20u, c.edx);  // 004F96A8 mov [esp+0x20], edx
    W32(c.esp + 0x28u, c.ecx);  // 004F96AC mov [esp+0x28], ecx
    if (EvenParity(ua & ub)) {  // 004F96B0 jnp 0x004F98C5
        c.edx = c.esp + 0x44u;  // 004F96B6 lea edx, [esp+0x44]
        Push(c, c.ebp);  // 004F96BA push ebp
        Push(c, c.edx);  // 004F96BB push edx
        CallAt(c, R32(0x922B20u), 0x004F96C2);  // 004F96BC call [0x00922B20]
        c.ecx = R32(c.eax);  // 004F96C2 mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 004F96C4 mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 004F96C8 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 004F96CB mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 004F96CF mov eax, [eax+0x08]
        c.ecx = c.esp + 0x58u;  // 004F96D2 lea ecx, [esp+0x58]
        Push(c, c.esi);  // 004F96D6 push esi
        Push(c, c.ecx);  // 004F96D7 push ecx
        W32(c.esp + 0x44u, c.eax);  // 004F96D8 mov [esp+0x44], eax
        CallAt(c, R32(0x922B20u), 0x004F96E2);  // 004F96DC call [0x00922B20]
        c.edx = R32(c.eax);  // 004F96E2 mov edx, [eax]
        W32(c.esp + 0x48u, c.edx);  // 004F96E4 mov [esp+0x48], edx
        c.ecx = R32(c.eax + 0x4u);  // 004F96E8 mov ecx, [eax+0x04]
        W32(c.esp + 0x4Cu, c.ecx);  // 004F96EB mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x8u);  // 004F96EF mov edx, [eax+0x08]
        c.eax = c.esp + 0x3Cu;  // 004F96F2 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 004F96F6 push eax
        c.ecx = c.esp + 0x4Cu;  // 004F96F7 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 004F96FB push ecx
        W32(c.esp + 0x58u, c.edx);  // 004F96FC mov [esp+0x58], edx
        CallAt(c, R32(0x922268u), 0x004F9706);  // 004F9700 call [0x00922268]
        FstpF(c, c.esp + 0x88u);  // 004F9706 fstp [esp+0x88]
        LoadSS(c, 0, R32(c.esp + 0x88u));  // 004F970D movss xmm0, dword ptr [esp+0x88]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FEC48u));  // 004F9716 mulss xmm0, [0x007FEC48]
        W32(c.esp + 0x2Cu, c.edi);  // 004F971E mov [esp+0x2C], edi
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 004F9722 mulss xmm0, [esp+0x2C]
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004F9728 movss [esp+0x88], xmm0
        c.edx = R32(c.esp + 0x88u);  // 004F9731 mov edx, [esp+0x88]
        Push(c, c.edx);  // 004F9738 push edx
        CallAt(c, R32(0x922260u), 0x004F973F);  // 004F9739 call [0x00922260]
        FstpF(c, c.esp + 0x2Cu);  // 004F973F fstp [esp+0x2C]
        LoadSS(c, 0, R32(0x922EACu));  // 004F9743 movss xmm0, dword ptr [0x00922EAC]
        c.esp = c.esp + 0x1Cu;  // 004F974B add esp, 0x1C
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004F974E movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.esp + 0x70u));  // 004F9754 movss xmm0, dword ptr [esp+0x70]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004F9761 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004F9765 jnp 0x004F9773
            c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x10u);  // 004F9767 divss xmm0, [esp+0x10]
            W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004F976D movss [esp+0x14], xmm0
        }
        c.edi = R32(c.esp + 0x10u);  // 004F9773 mov edi, [esp+0x10]
        W32(c.esp + 0x70u, c.edi);  // 004F9777 mov [esp+0x70], edi
        LoadSS(c, 0, R32(c.esp + 0x70u));  // 004F977B movss xmm0, dword ptr [esp+0x70]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 004F9781 mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x70u, c.edi);  // 004F9789 mov [esp+0x70], edi
        x87_push(c, double(F(c.esp + 0x70u)));  // 004F978D fld [esp+0x70]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F9791 fmul [0x0083F008]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004F9797 movss [esp+0x10], xmm0
        FstpF(c, c.esp + 0x70u);  // 004F979D fstp [esp+0x70]
        c.eax = R32(c.esp + 0x70u);  // 004F97A1 mov eax, [esp+0x70]
        Push(c, c.eax);  // 004F97A5 push eax
        CallAt(c, R32(0x922230u), 0x004F97AC);  // 004F97A6 call [0x00922230]
        c.ecx = R32(c.esp + 0x14u);  // 004F97AC mov ecx, [esp+0x14]
        c.ebx = R32(c.esp + 0x18u);  // 004F97B0 mov ebx, [esp+0x18]
        W32(c.esp + 0x74u, c.ecx);  // 004F97B4 mov [esp+0x74], ecx
        LoadSS(c, 0, R32(c.esp + 0x74u));  // 004F97B8 movss xmm0, dword ptr [esp+0x74]
        FstpF(c, c.esp + 0x1Cu);  // 004F97BE fstp [esp+0x1C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004F97C2 addss xmm0, [esp+0x1C]
        W32(c.esp + 0x74u, c.ebx);  // 004F97C8 mov [esp+0x74], ebx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x74u));  // 004F97CC mulss xmm0, [esp+0x74]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004F97D2 movss [esp+0x14], xmm0
        W32(c.esp + 0x74u, c.edi);  // 004F97D8 mov [esp+0x74], edi
        LoadSS(c, 0, R32(c.esp + 0x74u));  // 004F97DC movss xmm0, dword ptr [esp+0x74]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 004F97E2 mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x74u, c.edi);  // 004F97EA mov [esp+0x74], edi
        x87_push(c, double(F(c.esp + 0x74u)));  // 004F97EE fld [esp+0x74]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F97F2 fmul [0x0083F008]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004F97F8 movss [esp+0x1C], xmm0
        FstpF(c, c.esp + 0x74u);  // 004F97FE fstp [esp+0x74]
        c.edx = R32(c.esp + 0x74u);  // 004F9802 mov edx, [esp+0x74]
        Push(c, c.edx);  // 004F9806 push edx
        CallAt(c, R32(0x922230u), 0x004F980D);  // 004F9807 call [0x00922230]
        c.eax = R32(c.esp + 0x20u);  // 004F980D mov eax, [esp+0x20]
        W32(c.esp + 0x78u, c.eax);  // 004F9811 mov [esp+0x78], eax
        LoadSS(c, 0, R32(c.esp + 0x78u));  // 004F9815 movss xmm0, dword ptr [esp+0x78]
        FstpF(c, c.esp + 0x1Cu);  // 004F981B fstp [esp+0x1C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004F981F addss xmm0, [esp+0x1C]
        W32(c.esp + 0x78u, c.ebx);  // 004F9825 mov [esp+0x78], ebx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x78u));  // 004F9829 mulss xmm0, [esp+0x78]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F982F movss [esp+0x24], xmm0
        W32(c.esp + 0x78u, c.edi);  // 004F9835 mov [esp+0x78], edi
        LoadSS(c, 0, R32(c.esp + 0x78u));  // 004F9839 movss xmm0, dword ptr [esp+0x78]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 004F983F mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x78u, c.edi);  // 004F9847 mov [esp+0x78], edi
        x87_push(c, double(F(c.esp + 0x78u)));  // 004F984B fld [esp+0x78]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F984F fmul [0x0083F008]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004F9855 movss [esp+0x20], xmm0
        FstpF(c, c.esp + 0x78u);  // 004F985B fstp [esp+0x78]
        c.ecx = R32(c.esp + 0x78u);  // 004F985F mov ecx, [esp+0x78]
        Push(c, c.ecx);  // 004F9863 push ecx
        CallAt(c, R32(0x922230u), 0x004F986A);  // 004F9864 call [0x00922230]
        c.edx = R32(c.esp + 0x24u);  // 004F986A mov edx, [esp+0x24]
        LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 004F986E movss xmm1, dword ptr [esp+0x1C]
        W32(c.esp + 0x7Cu, c.edx);  // 004F9874 mov [esp+0x7C], edx
        LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 004F9878 movss xmm0, dword ptr [esp+0x7C]
        FstpF(c, c.esp + 0x20u);  // 004F987E fstp [esp+0x20]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 004F9882 addss xmm0, [esp+0x20]
        W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 004F9888 movss [esp+0x38], xmm1
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 004F988E movss xmm1, dword ptr [esp+0x28]
        c.eax = R32(c.esp + 0x38u);  // 004F9894 mov eax, [esp+0x38]
        W32(c.esp + 0x7Cu, c.ebx);  // 004F9898 mov [esp+0x7C], ebx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x7Cu));  // 004F989C mulss xmm0, [esp+0x7C]
        W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 004F98A2 movss [esp+0x3C], xmm1
        c.ecx = R32(c.esp + 0x3Cu);  // 004F98A8 mov ecx, [esp+0x3C]
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004F98AC movss [esp+0x40], xmm0
        c.edx = R32(c.esp + 0x40u);  // 004F98B2 mov edx, [esp+0x40]
        c.esp = c.esp + 0xCu;  // 004F98B6 add esp, 0x0C
        W32(c.esp + 0x20u, c.eax);  // 004F98B9 mov [esp+0x20], eax
        W32(c.esp + 0x24u, c.ecx);  // 004F98BD mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 004F98C1 mov [esp+0x28], edx
    }
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 004F98C5 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 004F98CB addss xmm0, [0x007E5BF0]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 004F98D3 movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 004F98D9 movss xmm2, dword ptr [esp+0x20]
    c.eax = c.esp + 0x38u;  // 004F98DF lea eax, [esp+0x38]
    Push(c, c.eax);  // 004F98E3 push eax
    Push(c, c.ebp);  // 004F98E4 push ebp
    Push(c, c.esi);  // 004F98E5 push esi
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 004F98E6 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 004F98EC movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004F98F2 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9228CCu), 0x004F98FE);  // 004F98F8 call [0x009228CC]
    c.esp = c.esp + 0x8u;  // 004F98FE add esp, 0x08
    c.eax = c.esp;  // 004F9901 mov eax, esp
    W32(c.eax, c.esi);  // 004F9903 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004F990A);  // 004F9905 call 0x0012DAB0
    c.esp = c.esp + 0x4u;  // 004F990A add esp, 0x04
    c.ecx = c.esp + 0x6Cu;  // 004F990D lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 004F9911 push ecx
    Push(c, c.ecx);  // 004F9912 push ecx
    W32(c.eax, 0x0u);  // 004F9913 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004F9919 mov eax, esp
    Push(c, 0x4EBF10u);  // 004F991B push 0x4EBF10
    Push(c, 0x0u);  // 004F9920 push 0x00
    Push(c, 0x0u);  // 004F9922 push 0x00
    Push(c, 0x0u);  // 004F9924 push 0x00
    Push(c, 0x0u);  // 004F9926 push 0x00
    W32(c.eax, c.esi);  // 004F9928 mov [eax], esi
    CallAt(c, 0x0045B810, 0x004F992F);  // 004F992A call 0x0045B810
    c.esp = c.esp + 0x18u;  // 004F992F add esp, 0x18
    c.eax = c.esp;  // 004F9932 mov eax, esp
    Push(c, 0x4EBED0u);  // 004F9934 push 0x4EBED0
    Push(c, 0x0u);  // 004F9939 push 0x00
    Push(c, 0x0u);  // 004F993B push 0x00
    Push(c, 0x0u);  // 004F993D push 0x00
    Push(c, 0x0u);  // 004F993F push 0x00
    W32(c.eax, c.esi);  // 004F9941 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004F9948);  // 004F9943 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004F9948 add esp, 0x18
    goto loc_004F9950;  // 004F994B jmp 0x004F9950
loc_004F9950:
    Push(c, c.ecx);  // 004F9950 push ecx
    c.eax = c.esp;  // 004F9951 mov eax, esp
    W32(c.eax, c.esi);  // 004F9953 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004F995A);  // 004F9955 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004F995A mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F995C add esp, 0x04
    if (c.ecx == 0) {  // 004F9961 jnz 0x004F996F
        Push(c, 0x0u);  // 004F9963 push 0x00
        CallAt(c, 0x0011E4F0, 0x004F996A);  // 004F9965 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004F996A add esp, 0x04
        goto loc_004F9950;  // 004F996D jmp 0x004F9950
    }
    Push(c, 0x2F9D0580u);  // 004F996F push 0x2F9D0580
    Push(c, c.esi);  // 004F9974 push esi
    CallAt(c, R32(0x9221A4u), 0x004F997B);  // 004F9975 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004F997B add esp, 0x04
    c.eax = c.esp;  // 004F997E mov eax, esp
    W32(c.eax, c.esi);  // 004F9980 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004F9987);  // 004F9982 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004F9987 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F9989 add esp, 0x04
    if (c.ecx == 0x1u) {  // 004F998F jnz 0x004F999B
        Push(c, c.esi);  // 004F9991 push esi
        CallAt(c, R32(0x9228D4u), 0x004F9998);  // 004F9992 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 004F9998 add esp, 0x04
    }
    Push(c, 0x65544C4u);  // 004F999B push 0x65544C4
    Push(c, c.esi);  // 004F99A0 push esi
    CallAt(c, R32(0x9221A4u), 0x004F99A7);  // 004F99A1 call [0x009221A4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7Cu)));  // 004F99A7 mov al, byte ptr [esp+0x7C]
    c.esp = c.esp + 0x8u;  // 004F99AB add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004F99E5;  // 004F99B0 jz 0x004F99E5
    Push(c, c.ecx);  // 004F99B2 push ecx
    c.eax = c.esp;  // 004F99B3 mov eax, esp
    W32(c.eax, c.esi);  // 004F99B5 mov [eax], esi
    CallAt(c, 0x0012B360, 0x004F99BC);  // 004F99B7 call 0x0012B360
    c.ecx = R32(c.eax);  // 004F99BC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F99BE add esp, 0x04
    if (c.ecx != 0) goto loc_004F99E5;  // 004F99C3 jnz 0x004F99E5
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x78u)));  // 004F99C5 cvtsi2ss xmm0, [esp+0x78]
    Push(c, c.ecx);  // 004F99CB push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 004F99CC movss [esp], xmm0
    Push(c, c.esi);  // 004F99D1 push esi
    CallAt(c, R32(0x922894u), 0x004F99D8);  // 004F99D2 call [0x00922894]
    c.edx = R32(c.esp + 0x68u);  // 004F99D8 mov edx, [esp+0x68]
    Push(c, c.edx);  // 004F99DC push edx
    CallAt(c, 0x0011E4F0, 0x004F99E2);  // 004F99DD call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F99E2 add esp, 0x0C
loc_004F99E5:
    c.edi = Pop(c);  // 004F99E5 pop edi
    c.esi = Pop(c);  // 004F99E6 pop esi
    c.ebp = Pop(c);  // 004F99E7 pop ebp
    c.ebx = Pop(c);  // 004F99E8 pop ebx
    c.esp = c.esp + 0x4Cu;  // 004F99E9 add esp, 0x4C
    return Ret(c);  // 004F99EC ret
}

// BroLvl_kasserine_pass_ForceKillOnDeath_WaitLoop_4F99F0 (004F99F0): the texts death, force_kill; calls Scr_EndOnString, Scr_Wait, ScrField_Default_4D917BA7, ScrHandle_GetString2C28, ScriptString_Release, ScriptString_Equals, ScrVec_Call22B20; the script interface's 0x922890, 0x922B20, 0x922268, 0x922260, 0x922230, 0x9228CC, 0x922928, 0x92216C, 0x9221A4, 0x9228D4, 0x922428, 0x9228D0, 0x922894; a loop; an SEH frame
void BroLvl_kasserine_pass_ForceKillOnDeath_WaitLoop_4F99F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004F99F0 push 0xFFFFFFFF
    Push(c, 0x3469B5u);  // 004F99F2 push 0x3469B5
    c.eax = R32(c.fs_base);  // 004F99F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F99FD push eax
    W32(c.fs_base, c.esp);  // 004F99FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 004F9A05 sub esp, 0x54
    Push(c, c.ebx);  // 004F9A08 push ebx
    Push(c, c.ebp);  // 004F9A09 push ebp
    Push(c, c.esi);  // 004F9A0A push esi
    c.esi = R32(c.esp + 0x70u);  // 004F9A0B mov esi, [esp+0x70]
    Push(c, c.edi);  // 004F9A0F push edi
    Push(c, 0x831F60u);  // 004F9A10 push 0x831F60
    Push(c, c.ecx);  // 004F9A15 push ecx
    c.eax = c.esp;  // 004F9A16 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004F9A18 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004F9A1C mov [eax], esi
    CallAt(c, 0x0011D930, 0x004F9A23);  // 004F9A1E call 0x0011D930
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8Cu)));  // 004F9A23 mov al, byte ptr [esp+0x8C]
    c.esp = c.esp + 0x8u;  // 004F9A2A add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004F9A2F jz 0x004F9A4C
        Push(c, 0x3F800000u);  // 004F9A31 push 0x3F800000
        Push(c, 0x0u);  // 004F9A36 push 0x00
        Push(c, c.esi);  // 004F9A38 push esi
        CallAt(c, R32(0x922890u), 0x004F9A3F);  // 004F9A39 call [0x00922890]
        Push(c, 0x3F800000u);  // 004F9A3F push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x004F9A49);  // 004F9A44 call 0x0011E4F0
        c.esp = c.esp + 0x10u;  // 004F9A49 add esp, 0x10
    }
    c.edi = R32(c.esp + 0x80u);  // 004F9A4C mov edi, [esp+0x80]
    c.xmm[0] = X86Xmm{};  // 004F9A53 xorps xmm0, xmm0
    c.ebp = R32(c.esp + 0x78u);  // 004F9A56 mov ebp, [esp+0x78]
    W32(c.esp + 0x74u, c.edi);  // 004F9A5A mov [esp+0x74], edi
    LoadSS(c, 3, R32(c.esp + 0x74u));  // 004F9A5E movss xmm3, dword ptr [esp+0x74]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], F(0x922EACu)));  // 004F9A6B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.xmm[2] = c.xmm[0];  // 004F9A6F movaps xmm2, xmm0
    c.xmm[1] = c.xmm[0];  // 004F9A72 movaps xmm1, xmm0
    if (EvenParity(ua & ub)) {  // 004F9A75 jnp 0x004F9CC9
        c.eax = c.esp + 0x40u;  // 004F9A7B lea eax, [esp+0x40]
        Push(c, c.ebp);  // 004F9A7F push ebp
        Push(c, c.eax);  // 004F9A80 push eax
        CallAt(c, R32(0x922B20u), 0x004F9A87);  // 004F9A81 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004F9A87 mov ecx, [eax]
        W32(c.esp + 0x30u, c.ecx);  // 004F9A89 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x4u);  // 004F9A8D mov edx, [eax+0x04]
        W32(c.esp + 0x34u, c.edx);  // 004F9A90 mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x8u);  // 004F9A94 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x54u;  // 004F9A97 lea ecx, [esp+0x54]
        Push(c, c.esi);  // 004F9A9B push esi
        Push(c, c.ecx);  // 004F9A9C push ecx
        W32(c.esp + 0x40u, c.eax);  // 004F9A9D mov [esp+0x40], eax
        CallAt(c, R32(0x922B20u), 0x004F9AA7);  // 004F9AA1 call [0x00922B20]
        c.edx = R32(c.eax);  // 004F9AA7 mov edx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 004F9AA9 mov [esp+0x2C], edx
        c.ecx = R32(c.eax + 0x4u);  // 004F9AAD mov ecx, [eax+0x04]
        W32(c.esp + 0x30u, c.ecx);  // 004F9AB0 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x8u);  // 004F9AB4 mov edx, [eax+0x08]
        c.eax = c.esp + 0x38u;  // 004F9AB7 lea eax, [esp+0x38]
        Push(c, c.eax);  // 004F9ABB push eax
        c.ecx = c.esp + 0x30u;  // 004F9ABC lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 004F9AC0 push ecx
        W32(c.esp + 0x3Cu, c.edx);  // 004F9AC1 mov [esp+0x3C], edx
        CallAt(c, R32(0x922268u), 0x004F9ACB);  // 004F9AC5 call [0x00922268]
        FstpF(c, c.esp + 0x8Cu);  // 004F9ACB fstp [esp+0x8C]
        LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 004F9AD2 movss xmm0, dword ptr [esp+0x8C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FEC48u));  // 004F9ADB mulss xmm0, [0x007FEC48]
        W32(c.esp + 0x98u, c.edi);  // 004F9AE3 mov [esp+0x98], edi
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x98u));  // 004F9AEA mulss xmm0, [esp+0x98]
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004F9AF3 movss [esp+0x8C], xmm0
        c.edx = R32(c.esp + 0x8Cu);  // 004F9AFC mov edx, [esp+0x8C]
        Push(c, c.edx);  // 004F9B03 push edx
        CallAt(c, R32(0x922260u), 0x004F9B0A);  // 004F9B04 call [0x00922260]
        FstpF(c, c.esp + 0x9Cu);  // 004F9B0A fstp [esp+0x9C]
        LoadSS(c, 0, R32(0x922EACu));  // 004F9B11 movss xmm0, dword ptr [0x00922EAC]
        c.esp = c.esp + 0x1Cu;  // 004F9B19 add esp, 0x1C
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004F9B1C movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(c.esp + 0x74u));  // 004F9B22 movss xmm0, dword ptr [esp+0x74]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004F9B2F lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004F9B33 jnp 0x004F9B44
            c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x80u);  // 004F9B35 divss xmm0, [esp+0x80]
            W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004F9B3E movss [esp+0x10], xmm0
        }
        c.edi = R32(c.esp + 0x80u);  // 004F9B44 mov edi, [esp+0x80]
        W32(c.esp + 0x74u, c.edi);  // 004F9B4B mov [esp+0x74], edi
        LoadSS(c, 0, R32(c.esp + 0x74u));  // 004F9B4F movss xmm0, dword ptr [esp+0x74]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 004F9B55 mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x74u, c.edi);  // 004F9B5D mov [esp+0x74], edi
        x87_push(c, double(F(c.esp + 0x74u)));  // 004F9B61 fld [esp+0x74]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F9B65 fmul [0x0083F008]
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004F9B6B movss [esp+0x80], xmm0
        FstpF(c, c.esp + 0x74u);  // 004F9B74 fstp [esp+0x74]
        c.eax = R32(c.esp + 0x74u);  // 004F9B78 mov eax, [esp+0x74]
        Push(c, c.eax);  // 004F9B7C push eax
        CallAt(c, R32(0x922230u), 0x004F9B83);  // 004F9B7D call [0x00922230]
        c.ecx = R32(c.esp + 0x84u);  // 004F9B83 mov ecx, [esp+0x84]
        c.ebx = R32(c.esp + 0x14u);  // 004F9B8A mov ebx, [esp+0x14]
        FstpF(c, c.esp + 0x18u);  // 004F9B8E fstp [esp+0x18]
        W32(c.esp + 0x78u, c.ecx);  // 004F9B92 mov [esp+0x78], ecx
        LoadSS(c, 0, R32(c.esp + 0x78u));  // 004F9B96 movss xmm0, dword ptr [esp+0x78]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 004F9B9C addss xmm0, [esp+0x18]
        W32(c.esp + 0x78u, c.ebx);  // 004F9BA2 mov [esp+0x78], ebx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x78u));  // 004F9BA6 mulss xmm0, [esp+0x78]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004F9BAC movss [esp+0x14], xmm0
        W32(c.esp + 0x78u, c.edi);  // 004F9BB2 mov [esp+0x78], edi
        LoadSS(c, 0, R32(c.esp + 0x78u));  // 004F9BB6 movss xmm0, dword ptr [esp+0x78]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 004F9BBC mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x78u, c.edi);  // 004F9BC4 mov [esp+0x78], edi
        x87_push(c, double(F(c.esp + 0x78u)));  // 004F9BC8 fld [esp+0x78]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F9BCC fmul [0x0083F008]
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004F9BD2 movss [esp+0x84], xmm0
        FstpF(c, c.esp + 0x78u);  // 004F9BDB fstp [esp+0x78]
        c.edx = R32(c.esp + 0x78u);  // 004F9BDF mov edx, [esp+0x78]
        Push(c, c.edx);  // 004F9BE3 push edx
        CallAt(c, R32(0x922230u), 0x004F9BEA);  // 004F9BE4 call [0x00922230]
        c.eax = R32(c.esp + 0x88u);  // 004F9BEA mov eax, [esp+0x88]
        FstpF(c, c.esp + 0x1Cu);  // 004F9BF1 fstp [esp+0x1C]
        W32(c.esp + 0x7Cu, c.eax);  // 004F9BF5 mov [esp+0x7C], eax
        LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 004F9BF9 movss xmm0, dword ptr [esp+0x7C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004F9BFF addss xmm0, [esp+0x1C]
        W32(c.esp + 0x7Cu, c.ebx);  // 004F9C05 mov [esp+0x7C], ebx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x7Cu));  // 004F9C09 mulss xmm0, [esp+0x7C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004F9C0F movss [esp+0x20], xmm0
        W32(c.esp + 0x7Cu, c.edi);  // 004F9C15 mov [esp+0x7C], edi
        LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 004F9C19 movss xmm0, dword ptr [esp+0x7C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 004F9C1F mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x7Cu, c.edi);  // 004F9C27 mov [esp+0x7C], edi
        x87_push(c, double(F(c.esp + 0x7Cu)));  // 004F9C2B fld [esp+0x7C]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F9C2F fmul [0x0083F008]
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004F9C35 movss [esp+0x88], xmm0
        FstpF(c, c.esp + 0x7Cu);  // 004F9C3E fstp [esp+0x7C]
        c.ecx = R32(c.esp + 0x7Cu);  // 004F9C42 mov ecx, [esp+0x7C]
        Push(c, c.ecx);  // 004F9C46 push ecx
        CallAt(c, R32(0x922230u), 0x004F9C4D);  // 004F9C47 call [0x00922230]
        c.edx = R32(c.esp + 0x8Cu);  // 004F9C4D mov edx, [esp+0x8C]
        LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 004F9C54 movss xmm1, dword ptr [esp+0x1C]
        W32(c.esp + 0x80u, c.edx);  // 004F9C5A mov [esp+0x80], edx
        LoadSS(c, 0, R32(c.esp + 0x80u));  // 004F9C61 movss xmm0, dword ptr [esp+0x80]
        FstpF(c, c.esp + 0x20u);  // 004F9C6A fstp [esp+0x20]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 004F9C6E addss xmm0, [esp+0x20]
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 004F9C74 movss [esp+0x28], xmm1
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 004F9C7A movss xmm1, dword ptr [esp+0x24]
        c.eax = R32(c.esp + 0x28u);  // 004F9C80 mov eax, [esp+0x28]
        W32(c.esp + 0x80u, c.ebx);  // 004F9C84 mov [esp+0x80], ebx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x80u));  // 004F9C8B mulss xmm0, [esp+0x80]
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 004F9C94 movss [esp+0x2C], xmm1
        c.ecx = R32(c.esp + 0x2Cu);  // 004F9C9A mov ecx, [esp+0x2C]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F9C9E movss [esp+0x30], xmm0
        c.edx = R32(c.esp + 0x30u);  // 004F9CA4 mov edx, [esp+0x30]
        W32(c.esp + 0x34u, c.eax);  // 004F9CA8 mov [esp+0x34], eax
        LoadSS(c, 2, R32(c.esp + 0x34u));  // 004F9CAC movss xmm2, dword ptr [esp+0x34]
        W32(c.esp + 0x38u, c.ecx);  // 004F9CB2 mov [esp+0x38], ecx
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 004F9CB6 movss xmm1, dword ptr [esp+0x38]
        W32(c.esp + 0x3Cu, c.edx);  // 004F9CBC mov [esp+0x3C], edx
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 004F9CC0 movss xmm0, dword ptr [esp+0x3C]
        c.esp = c.esp + 0xCu;  // 004F9CC6 add esp, 0x0C
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 004F9CC9 addss xmm0, [0x007E5BF0]
    c.eax = c.esp + 0x28u;  // 004F9CD1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004F9CD5 push eax
    Push(c, c.ebp);  // 004F9CD6 push ebp
    Push(c, c.esi);  // 004F9CD7 push esi
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 004F9CD8 movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 004F9CDE movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004F9CE4 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9228CCu), 0x004F9CF0);  // 004F9CEA call [0x009228CC]
    c.esp = c.esp + 0x8u;  // 004F9CF0 add esp, 0x08
    c.eax = c.esp;  // 004F9CF3 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 004F9CF5 mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 004F9CF9 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004F9D00);  // 004F9CFB call 0x0012DAB0
    Push(c, 0x10u);  // 004F9D00 push 0x10
    W32(c.eax, 0x0u);  // 004F9D02 mov dword ptr [eax], 0x00
    CallAt(c, R32(0x922928u), 0x004F9D0E);  // 004F9D08 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004F9D0E add esp, 0x08
    if (c.eax != 0) {  // 004F9D13 jz 0x004F9D2E
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x7Cu)));  // 004F9D15 mov cl, byte ptr [esp+0x7C]
        W32(c.eax, 0x7F4ADCu);  // 004F9D19 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x4EBF10u);  // 004F9D1F mov dword ptr [eax+0x04], 0x4EBF10
        W32(c.eax + 0x8u, c.esi);  // 004F9D26 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 004F9D29 mov byte ptr [eax+0x0C], cl
        goto loc_004F9D30;  // 004F9D2C jmp 0x004F9D30
    }
    c.eax = 0u;  // 004F9D2E xor eax, eax
loc_004F9D30:
    Push(c, 0x0u);  // 004F9D30 push 0x00
    Push(c, c.eax);  // 004F9D32 push eax
    Push(c, c.esi);  // 004F9D33 push esi
    Push(c, 0x0u);  // 004F9D34 push 0x00
    Push(c, 0x0u);  // 004F9D36 push 0x00
    Push(c, 0x0u);  // 004F9D38 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F9D40);  // 004F9D3A call [0x0092216C]
    Push(c, 0xCu);  // 004F9D40 push 0x0C
    CallAt(c, R32(0x922928u), 0x004F9D48);  // 004F9D42 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004F9D48 add esp, 0x1C
    if (c.eax != 0) {  // 004F9D4D jz 0x004F9D61
        W32(c.eax, 0x7F5BA0u);  // 004F9D4F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EBED0u);  // 004F9D55 mov dword ptr [eax+0x04], 0x4EBED0
        W32(c.eax + 0x8u, c.esi);  // 004F9D5C mov [eax+0x08], esi
        goto loc_004F9D63;  // 004F9D5F jmp 0x004F9D63
    }
    c.eax = 0u;  // 004F9D61 xor eax, eax
loc_004F9D63:
    Push(c, 0x0u);  // 004F9D63 push 0x00
    Push(c, c.eax);  // 004F9D65 push eax
    Push(c, c.esi);  // 004F9D66 push esi
    Push(c, 0x0u);  // 004F9D67 push 0x00
    Push(c, 0x0u);  // 004F9D69 push 0x00
    Push(c, 0x0u);  // 004F9D6B push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F9D73);  // 004F9D6D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F9D73 add esp, 0x18
loc_004F9D76:
    Push(c, c.ecx);  // 004F9D76 push ecx
    c.eax = c.esp;  // 004F9D77 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 004F9D79 mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 004F9D7D mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004F9D84);  // 004F9D7F call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004F9D84 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F9D86 add esp, 0x04
    if (c.ecx == 0) {  // 004F9D8B jnz 0x004F9D99
        Push(c, 0x0u);  // 004F9D8D push 0x00
        CallAt(c, 0x0011E4F0, 0x004F9D94);  // 004F9D8F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004F9D94 add esp, 0x04
        goto loc_004F9D76;  // 004F9D97 jmp 0x004F9D76
    }
    Push(c, 0x2F9D0580u);  // 004F9D99 push 0x2F9D0580
    Push(c, c.esi);  // 004F9D9E push esi
    CallAt(c, R32(0x9221A4u), 0x004F9DA5);  // 004F9D9F call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004F9DA5 add esp, 0x04
    c.eax = c.esp;  // 004F9DA8 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 004F9DAA mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 004F9DAE mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004F9DB5);  // 004F9DB0 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004F9DB5 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F9DB7 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_004F9E80;  // 004F9DBD jnz 0x004F9E80
    Push(c, c.esi);  // 004F9DC3 push esi
    CallAt(c, R32(0x9228D4u), 0x004F9DCA);  // 004F9DC4 call [0x009228D4]
    c.esp = c.esp + 0x4u;  // 004F9DCA add esp, 0x04
    c.edx = c.esp + 0x74u;  // 004F9DCD lea edx, [esp+0x74]
    Push(c, c.edx);  // 004F9DD1 push edx
    c.ecx = c.esp + 0x7Cu;  // 004F9DD2 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x004F9DDB);  // 004F9DD6 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x74u;  // 004F9DDE lea ecx, [esp+0x74]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004F9DE2 setnz bl
    CallAt(c, 0x0011D640, 0x004F9DEA);  // 004F9DE5 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004F9E80;  // 004F9DEC jz 0x004F9E80
    c.eax = c.esp + 0x74u;  // 004F9DF2 lea eax, [esp+0x74]
    Push(c, c.eax);  // 004F9DF6 push eax
    c.ecx = c.esp + 0x7Cu;  // 004F9DF7 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x004F9E00);  // 004F9DFB call 0x0011A0D0
    Push(c, 0x800794u);  // 004F9E00 push 0x800794
    Push(c, c.eax);  // 004F9E05 push eax
    W32(c.esp + 0x74u, 0x0u);  // 004F9E06 mov dword ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D7C0, 0x004F9E13);  // 004F9E0E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004F9E13 add esp, 0x08
    c.ecx = c.esp + 0x74u;  // 004F9E16 lea ecx, [esp+0x74]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004F9E1A mov bl, al
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 004F9E1C mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F9E29);  // 004F9E24 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004F9E80;  // 004F9E2B jz 0x004F9E80
    c.ecx = c.esp + 0x58u;  // 004F9E2D lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 004F9E31 push ecx
    c.ecx = c.esp + 0x7Cu;  // 004F9E32 lea ecx, [esp+0x7C]
    CallAt(c, 0x00119DA0, 0x004F9E3B);  // 004F9E36 call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 004F9E3B movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 004F9E40 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 004F9E45 movss xmm2, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 004F9E49 addss xmm0, [0x0083EB98]
    Push(c, 0x41C80000u);  // 004F9E51 push 0x41C80000
    Push(c, 0x43C80000u);  // 004F9E56 push 0x43C80000
    c.edx = c.esp + 0x3Cu;  // 004F9E5B lea edx, [esp+0x3C]
    Push(c, 0x43960000u);  // 004F9E5F push 0x43960000
    Push(c, c.edx);  // 004F9E64 push edx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 004F9E65 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 004F9E6B movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004F9E71 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922428u), 0x004F9E7D);  // 004F9E77 call [0x00922428]
    c.esp = c.esp + 0x10u;  // 004F9E7D add esp, 0x10
loc_004F9E80:
    Push(c, c.esi);  // 004F9E80 push esi
    CallAt(c, R32(0x9228D0u), 0x004F9E87);  // 004F9E81 call [0x009228D0]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x88u)));  // 004F9E87 mov al, byte ptr [esp+0x88]
    c.esp = c.esp + 0x4u;  // 004F9E8E add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 004F9E93 jz 0x004F9EAE
        Push(c, 0x3F800000u);  // 004F9E95 push 0x3F800000
        Push(c, c.esi);  // 004F9E9A push esi
        CallAt(c, R32(0x922894u), 0x004F9EA1);  // 004F9E9B call [0x00922894]
        Push(c, 0x40000000u);  // 004F9EA1 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x004F9EAB);  // 004F9EA6 call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 004F9EAB add esp, 0x0C
    }
    c.ecx = R32(c.esp + 0x64u);  // 004F9EAE mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 004F9EB2 pop edi
    c.esi = Pop(c);  // 004F9EB3 pop esi
    c.ebp = Pop(c);  // 004F9EB4 pop ebp
    W32(c.fs_base, c.ecx);  // 004F9EB5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F9EBC pop ebx
    c.esp = c.esp + 0x60u;  // 004F9EBD add esp, 0x60
    return Ret(c);  // 004F9EC0 ret
}

// BroLvl_kasserine_pass_SpawnSniperJeep_Wait_4FD090 (004FD090): the texts willyjeep, sniper_jeep, v_willysjeep_desert, tag_driver, driver, kasspass_jeep_sniped; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, BroScr_SpawnDrone, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922328, 0x9222FC, 0x922928, 0x92216C, 0x9228B4, 0x9228B0, 0x92261C, 0x9224E0, 0x922BA0, 0x922BA4, 0x9225F0, 0x922620, 0x9224C0; an SEH frame
void BroLvl_kasserine_pass_SpawnSniperJeep_Wait_4FD090(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FD090 push 0xFFFFFFFF
    Push(c, 0x346D40u);  // 004FD092 push 0x346D40
    c.eax = R32(c.fs_base);  // 004FD097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FD09D push eax
    W32(c.fs_base, c.esp);  // 004FD09E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 004FD0A5 sub esp, 0x6C
    LoadSS(c, 0, R32(0x922EB8u));  // 004FD0A8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 004FD0B0 push ebx
    Push(c, c.ebp);  // 004FD0B1 push ebp
    Push(c, c.esi);  // 004FD0B2 push esi
    Push(c, c.edi);  // 004FD0B3 push edi
    c.eax = c.esp + 0x40u;  // 004FD0B4 lea eax, [esp+0x40]
    Push(c, 0x193C8314u);  // 004FD0B8 push 0x193C8314
    Push(c, c.eax);  // 004FD0BD push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004FD0BE movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004FD0C4 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004FD0CA movss [esp+0x44], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004FD0D0 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004FD0D6 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004FD0DC movss [esp+0x38], xmm0
    CallAt(c, R32(0x922328u), 0x004FD0E8);  // 004FD0E2 call [0x00922328]
    c.ecx = R32(c.eax);  // 004FD0E8 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 004FD0EA mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FD0EE mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 004FD0F1 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 004FD0F5 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 004FD0F8 lea ecx, [esp+0x48]
    Push(c, 0x4FBAE89u);  // 004FD0FC push 0x4FBAE89
    Push(c, c.ecx);  // 004FD101 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 004FD102 mov [esp+0x4C], eax
    CallAt(c, R32(0x922328u), 0x004FD10C);  // 004FD106 call [0x00922328]
    c.edx = R32(c.eax);  // 004FD10C mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 004FD10E mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FD112 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 004FD115 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FD119 mov edx, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 004FD11C add esp, 0x10
    Push(c, 0x7F4948u);  // 004FD11F push 0x7F4948
    c.ecx = c.esp + 0x20u;  // 004FD124 lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.edx);  // 004FD128 mov [esp+0x34], edx
    CallAt(c, 0x0011EB50, 0x004FD131);  // 004FD12C call 0x0011EB50
    Push(c, 0x8009B0u);  // 004FD131 push 0x8009B0
    c.ecx = c.esp + 0x1Cu;  // 004FD136 lea ecx, [esp+0x1C]
    W32(c.esp + 0x88u, 0x0u);  // 004FD13A mov dword ptr [esp+0x88], 0x00
    CallAt(c, 0x0011EB50, 0x004FD14A);  // 004FD145 call 0x0011EB50
    SetLow8(c.ebx, 0x1u);  // 004FD14A mov bl, 0x01
    Push(c, 0x80099Cu);  // 004FD14C push 0x80099C
    c.ecx = c.esp + 0x18u;  // 004FD151 lea ecx, [esp+0x18]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 004FD155 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x004FD161);  // 004FD15C call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004FD161 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x844u);  // 004FD166 mov eax, [eax+0x844]
    Push(c, c.eax);  // 004FD16C push eax
    c.ecx = c.esp + 0x2Cu;  // 004FD16D lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004FD171 push ecx
    c.edx = c.esp + 0x3Cu;  // 004FD172 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004FD176 push edx
    c.eax = c.esp + 0x28u;  // 004FD177 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004FD17B push eax
    c.ecx = c.esp + 0x28u;  // 004FD17C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004FD180 push ecx
    c.edx = c.esp + 0x28u;  // 004FD181 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004FD185 push edx
    W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 004FD186 mov byte ptr [esp+0x9C], 0x02
    CallAt(c, R32(0x9222FCu), 0x004FD194);  // 004FD18E call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 004FD194 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004FD197 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004FD19B mov esi, eax
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FD19D mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x004FD1A9);  // 004FD1A4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FD1A9 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x0u));  // 004FD1AD mov byte ptr [esp+0x84], 0x00
    CallAt(c, 0x0011D640, 0x004FD1BA);  // 004FD1B5 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004FD1BA or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 004FD1BD lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.ebp);  // 004FD1C1 mov [esp+0x84], ebp
    CallAt(c, 0x0011D640, 0x004FD1CD);  // 004FD1C8 call 0x0011D640
    Push(c, 0x0u);  // 004FD1CD push 0x00
    CallAt(c, 0x0011E4F0, 0x004FD1D4);  // 004FD1CF call 0x0011E4F0
    Push(c, 0xCu);  // 004FD1D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x004FD1DC);  // 004FD1D6 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004FD1DC add esp, 0x08
    if (c.eax != 0) {  // 004FD1E1 jz 0x004FD1F5
        W32(c.eax, 0x7F5BA0u);  // 004FD1E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x145D60u);  // 004FD1E9 mov dword ptr [eax+0x04], 0x145D60
        W32(c.eax + 0x8u, c.esi);  // 004FD1F0 mov [eax+0x08], esi
        goto loc_004FD1F7;  // 004FD1F3 jmp 0x004FD1F7
    }
    c.eax = 0u;  // 004FD1F5 xor eax, eax
loc_004FD1F7:
    Push(c, 0x0u);  // 004FD1F7 push 0x00
    Push(c, c.eax);  // 004FD1F9 push eax
    Push(c, c.esi);  // 004FD1FA push esi
    Push(c, 0x0u);  // 004FD1FB push 0x00
    Push(c, 0x0u);  // 004FD1FD push 0x00
    Push(c, 0x0u);  // 004FD1FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FD207);  // 004FD201 call [0x0092216C]
    Push(c, 0x0u);  // 004FD207 push 0x00
    CallAt(c, 0x0011E4F0, 0x004FD20E);  // 004FD209 call 0x0011E4F0
    Push(c, c.esi);  // 004FD20E push esi
    CallAt(c, R32(0x9228B4u), 0x004FD215);  // 004FD20F call [0x009228B4]
    Push(c, c.esi);  // 004FD215 push esi
    CallAt(c, R32(0x9228B0u), 0x004FD21C);  // 004FD216 call [0x009228B0]
    c.eax = R32(0x921DBCu);  // 004FD21C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x24u;  // 004FD221 add esp, 0x24
    Push(c, 0x7F5C28u);  // 004FD224 push 0x7F5C28
    c.ecx = c.esp + 0x20u;  // 004FD229 lea ecx, [esp+0x20]
    W32(c.eax + 0x884u, c.esi);  // 004FD22D mov [eax+0x884], esi
    CallAt(c, 0x0011EB50, 0x004FD238);  // 004FD233 call 0x0011EB50
    c.ecx = R32(0x922EC0u);  // 004FD238 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 004FD23E push ecx
    Push(c, c.ecx);  // 004FD23F push ecx
    c.ecx = c.esp;  // 004FD240 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004FD242 mov [esp+0x20], esp
    c.ebx = 0x3u;  // 004FD246 mov ebx, 0x03
    Push(c, 0x7FC068u);  // 004FD24B push 0x7FC068
    W32(c.esp + 0x90u, c.ebx);  // 004FD250 mov [esp+0x90], ebx
    CallAt(c, 0x0011EB50, 0x004FD25C);  // 004FD257 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004FD25C movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x24u;  // 004FD264 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004FD268 push edx
    c.eax = c.esp + 0x4Cu;  // 004FD269 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004FD26D push eax
    Push(c, c.esi);  // 004FD26E push esi
    W8(c.esp + 0x98u, uint8_t(0x4u));  // 004FD26F mov byte ptr [esp+0x98], 0x04
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004FD277 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004FD27D movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004FD283 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x92261Cu), 0x004FD28F);  // 004FD289 call [0x0092261C]
    c.edx = R32(c.esp + 0x54u);  // 004FD28F mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 004FD293 mov eax, [esp+0x58]
    c.ecx = c.esp;  // 004FD297 mov ecx, esp
    W32(c.ecx, c.edx);  // 004FD299 mov [ecx], edx
    c.edx = R32(c.esp + 0x5Cu);  // 004FD29B mov edx, [esp+0x5C]
    W32(c.ecx + 0x4u, c.eax);  // 004FD29F mov [ecx+0x04], eax
    c.eax = c.esp + 0x24u;  // 004FD2A2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004FD2A6 push eax
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 004FD2A7 mov byte ptr [esp+0x9C], bl
    W32(c.ecx + 0x8u, c.edx);  // 004FD2AE mov [ecx+0x08], edx
    CallAt(c, 0x00169810, 0x004FD2B6);  // 004FD2B1 call 0x00169810
    c.esp = c.esp + 0x18u;  // 004FD2B6 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 004FD2B9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.ebp);  // 004FD2BD mov [esp+0x84], ebp
    CallAt(c, 0x0011D640, 0x004FD2C9);  // 004FD2C4 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004FD2C9 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 004FD2CD push ecx
    CallAt(c, 0x0011DB20, 0x004FD2D3);  // 004FD2CE call 0x0011DB20
    c.edi = c.eax;  // 004FD2D3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004FD2D5 add esp, 0x04
    if (c.edi == 0) {  // 004FD2DA jnz 0x004FD2E1
        c.edi = 0x922E94u;  // 004FD2DC mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 004FD2E1 push 0x65A4B507
    c.ecx = c.edi;  // 004FD2E6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004FD2ED);  // 004FD2E8 call 0x0011DB70
    if (c.eax == 0) {  // 004FD2EF jnz 0x004FD303
        c.eax = R32(0x922EB4u);  // 004FD2F1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 004FD2F6 push eax
        Push(c, 0x65A4B507u);  // 004FD2F7 push 0x65A4B507
        c.ecx = c.edi;  // 004FD2FC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004FD303);  // 004FD2FE call 0x0011EA10
    }
    W32(c.eax, 0xCF1554D2u);  // 004FD303 mov dword ptr [eax], 0xCF1554D2
    c.edx = R32(c.esp + 0x10u);  // 004FD309 mov edx, [esp+0x10]
    Push(c, c.edx);  // 004FD30D push edx
    CallAt(c, R32(0x9224E0u), 0x004FD314);  // 004FD30E call [0x009224E0]
    c.eax = c.esp + 0x44u;  // 004FD314 lea eax, [esp+0x44]
    Push(c, c.esi);  // 004FD318 push esi
    Push(c, c.eax);  // 004FD319 push eax
    CallAt(c, R32(0x922BA0u), 0x004FD320);  // 004FD31A call [0x00922BA0]
    c.edx = R32(c.eax);  // 004FD320 mov edx, [eax]
    c.ecx = c.esp;  // 004FD322 mov ecx, esp
    W32(c.ecx, c.edx);  // 004FD324 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004FD326 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004FD329 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004FD32C mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 004FD32F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x1Cu);  // 004FD332 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004FD336 push ecx
    CallAt(c, R32(0x922BA4u), 0x004FD33D);  // 004FD337 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004FD33D add esp, 0x10
    Push(c, 0x7FFA88u);  // 004FD340 push 0x7FFA88
    c.ecx = c.esp + 0x20u;  // 004FD345 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004FD34E);  // 004FD349 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 004FD34E mov eax, [esp+0x10]
    c.edx = c.esp + 0x1Cu;  // 004FD352 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004FD356 push edx
    Push(c, c.eax);  // 004FD357 push eax
    W32(c.esp + 0x8Cu, 0x5u);  // 004FD358 mov dword ptr [esp+0x8C], 0x05
    CallAt(c, R32(0x9225F0u), 0x004FD369);  // 004FD363 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 004FD369 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004FD36C lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.ebp);  // 004FD370 mov [esp+0x84], ebp
    CallAt(c, 0x0011D640, 0x004FD37C);  // 004FD377 call 0x0011D640
    Push(c, 0x7F5C28u);  // 004FD37C push 0x7F5C28
    c.ecx = c.esp + 0x28u;  // 004FD381 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004FD38A);  // 004FD385 call 0x0011EB50
    c.ebx = 0x6u;  // 004FD38A mov ebx, 0x06
    Push(c, 0x7F5C28u);  // 004FD38F push 0x7F5C28
    c.ecx = c.esp + 0x24u;  // 004FD394 lea ecx, [esp+0x24]
    W32(c.esp + 0x88u, c.ebx);  // 004FD398 mov [esp+0x88], ebx
    CallAt(c, 0x0011EB50, 0x004FD3A4);  // 004FD39F call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004FD3A4 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x24u;  // 004FD3AC lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FD3B0 push ecx
    c.edx = c.esp + 0x50u;  // 004FD3B1 lea edx, [esp+0x50]
    Push(c, c.edx);  // 004FD3B5 push edx
    Push(c, c.esi);  // 004FD3B6 push esi
    W8(c.esp + 0x90u, uint8_t(0x7u));  // 004FD3B7 mov byte ptr [esp+0x90], 0x07
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004FD3BF movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004FD3C5 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004FD3CB movss [esp+0x60], xmm0
    CallAt(c, R32(0x922620u), 0x004FD3D7);  // 004FD3D1 call [0x00922620]
    c.eax = R32(c.esp + 0x58u);  // 004FD3D7 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 004FD3DB mov ecx, [esp+0x5C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004FD3DF movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x60u);  // 004FD3E7 mov edx, [esp+0x60]
    W32(c.esp + 0x70u, c.eax);  // 004FD3EB mov [esp+0x70], eax
    c.eax = c.esp + 0x2Cu;  // 004FD3EF lea eax, [esp+0x2C]
    W32(c.esp + 0x74u, c.ecx);  // 004FD3F3 mov [esp+0x74], ecx
    Push(c, c.eax);  // 004FD3F7 push eax
    c.ecx = c.esp + 0x68u;  // 004FD3F8 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004FD3FC push ecx
    Push(c, c.esi);  // 004FD3FD push esi
    W32(c.esp + 0x84u, c.edx);  // 004FD3FE mov [esp+0x84], edx
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004FD405 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004FD40B movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004FD411 movss [esp+0x78], xmm0
    CallAt(c, R32(0x92261Cu), 0x004FD41D);  // 004FD417 call [0x0092261C]
    c.edx = R32(c.esp + 0x70u);  // 004FD41D mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x74u);  // 004FD421 mov eax, [esp+0x74]
    c.ecx = R32(c.esp + 0x78u);  // 004FD425 mov ecx, [esp+0x78]
    W32(c.esp + 0x88u, c.edx);  // 004FD429 mov [esp+0x88], edx
    c.edx = R32(0x8C8204u);  // 004FD430 mov edx, [0x008C8204]
    W32(c.esp + 0x8Cu, c.eax);  // 004FD436 mov [esp+0x8C], eax
    Push(c, c.edx);  // 004FD43D push edx
    c.eax = c.esp + 0x80u;  // 004FD43E lea eax, [esp+0x80]
    W32(c.esp + 0x94u, c.ecx);  // 004FD445 mov [esp+0x94], ecx
    Push(c, c.eax);  // 004FD44C push eax
    c.ecx = c.esp + 0x90u;  // 004FD44D lea ecx, [esp+0x90]
    c.edx = R32(c.esp + 0x30u);  // 004FD454 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 004FD458 push ecx
    Push(c, 0x54E3B2B6u);  // 004FD459 push 0x54E3B2B6
    Push(c, c.edx);  // 004FD45E push edx
    CallAt(c, R32(0x9224C0u), 0x004FD465);  // 004FD45F call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 004FD465 add esp, 0x2C
    c.ecx = c.esp + 0x20u;  // 004FD468 lea ecx, [esp+0x20]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FD46C mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x004FD478);  // 004FD473 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004FD478 lea ecx, [esp+0x24]
    W32(c.esp + 0x84u, c.ebp);  // 004FD47C mov [esp+0x84], ebp
    CallAt(c, 0x0011D640, 0x004FD488);  // 004FD483 call 0x0011D640
    c.ecx = R32(c.esp + 0x7Cu);  // 004FD488 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 004FD48C pop edi
    c.esi = Pop(c);  // 004FD48D pop esi
    c.ebp = Pop(c);  // 004FD48E pop ebp
    W32(c.fs_base, c.ecx);  // 004FD48F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FD496 pop ebx
    c.esp = c.esp + 0x78u;  // 004FD497 add esp, 0x78
    return Ret(c);  // 004FD49A ret
}

// BroLvl_kasserine_pass_Event1P38s_WaitLoop_4FEC00 (004FEC00): the texts targetname, e1_p38_path, p38, v_p-38, e1_p38_, noturrets; calls DynArray_Resize4_PROLOGUE, ScriptString_FromText, ScrArray_AppendList, ScriptString_Release, ScrString_AppendInt, DynArray_ReserveIntNeg1_PROLOGUE, Scr_Wait, ScriptString_Copy, BroScr_PlaneSpawnWingTurrets_50cal, Scr_Free; the script interface's 0x922AF8, 0x922AF0, 0x9222FC, 0x922C2C, 0x92287C, 0x922880, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasserine_pass_Event1P38s_WaitLoop_4FEC00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FEC00 push 0xFFFFFFFF
    Push(c, 0x346FB4u);  // 004FEC02 push 0x346FB4
    c.eax = R32(c.fs_base);  // 004FEC07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FEC0D push eax
    W32(c.fs_base, c.esp);  // 004FEC0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 004FEC15 sub esp, 0x60
    Push(c, c.ebx);  // 004FEC18 push ebx
    Push(c, c.ebp);  // 004FEC19 push ebp
    c.ebp = 0u;  // 004FEC1A xor ebp, ebp
    Push(c, c.esi);  // 004FEC1C push esi
    Push(c, c.edi);  // 004FEC1D push edi
    W32(c.esp + 0x28u, c.ebp);  // 004FEC1E mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 004FEC22 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 004FEC26 mov [esp+0x30], ebp
    W32(c.esp + 0x78u, c.ebp);  // 004FEC2A mov [esp+0x78], ebp
    W32(c.esp + 0x34u, c.ebp);  // 004FEC2E mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 004FEC32 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 004FEC36 mov [esp+0x3C], ebp
    Push(c, 0x4u);  // 004FEC3A push 0x04
    Push(c, 0x1u);  // 004FEC3C push 0x01
    c.ecx = c.esp + 0x3Cu;  // 004FEC3E lea ecx, [esp+0x3C]
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 004FEC42 mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0045CAD0, 0x004FEC4F);  // 004FEC4A call 0x0045CAD0
    ua = R32(c.esp + 0x3Cu); ub = 0x1u;
    c.edi = R32(c.esp + 0x34u);  // 004FEC54 mov edi, [esp+0x34]
    LoadSS(c, 0, R32(0x83ECD0u));  // 004FEC58 movss xmm0, dword ptr [0x0083ECD0]
    W32(c.edi, c.xmm[0].u[0]);  // 004FEC60 movss [edi], xmm0
    c.ebx = 0x2u;  // 004FEC64 mov ebx, 0x02
    if (ua > ub) {  // 004FEC69 jbe 0x004FEC70
        c.eax = c.edi + 0x4u;  // 004FEC6B lea eax, [edi+0x04]
        goto loc_004FEC87;  // 004FEC6E jmp 0x004FEC87
    }
    Push(c, 0x5u);  // 004FEC70 push 0x05
    Push(c, c.ebx);  // 004FEC72 push ebx
    c.ecx = c.esp + 0x3Cu;  // 004FEC73 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CAD0, 0x004FEC7C);  // 004FEC77 call 0x0045CAD0
    c.eax = R32(c.esp + 0x34u);  // 004FEC7C mov eax, [esp+0x34]
    c.edi = R32(c.esp + 0x34u);  // 004FEC80 mov edi, [esp+0x34]
    c.eax = c.eax + 0x4u;  // 004FEC84 add eax, 0x04
loc_004FEC87:
    LoadSS(c, 0, R32(0x800B10u));  // 004FEC87 movss xmm0, dword ptr [0x00800B10]
    W32(c.eax, c.xmm[0].u[0]);  // 004FEC8F movss [eax], xmm0
    if (R32(c.esp + 0x3Cu) > c.ebx) {  // 004FEC97 jbe 0x004FEC9E
        c.eax = c.edi + 0x8u;  // 004FEC99 lea eax, [edi+0x08]
        goto loc_004FECB6;  // 004FEC9C jmp 0x004FECB6
    }
    Push(c, 0x6u);  // 004FEC9E push 0x06
    Push(c, 0x3u);  // 004FECA0 push 0x03
    c.ecx = c.esp + 0x3Cu;  // 004FECA2 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CAD0, 0x004FECAB);  // 004FECA6 call 0x0045CAD0
    c.eax = R32(c.esp + 0x34u);  // 004FECAB mov eax, [esp+0x34]
    c.edi = R32(c.esp + 0x34u);  // 004FECAF mov edi, [esp+0x34]
    c.eax = c.eax + 0x8u;  // 004FECB3 add eax, 0x08
loc_004FECB6:
    LoadSS(c, 0, R32(0x800B10u));  // 004FECB6 movss xmm0, dword ptr [0x00800B10]
    Push(c, 0x82DDA8u);  // 004FECBE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004FECC3 lea ecx, [esp+0x18]
    W32(c.eax, c.xmm[0].u[0]);  // 004FECC7 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004FECD0);  // 004FECCB call 0x0011EB50
    Push(c, 0x800B04u);  // 004FECD0 push 0x800B04
    c.ecx = c.esp + 0x14u;  // 004FECD5 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 004FECD9 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011EB50, 0x004FECE2);  // 004FECDD call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 004FECE2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004FECE6 push eax
    c.ecx = c.esp + 0x18u;  // 004FECE7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004FECEB push ecx
    c.edx = c.esp + 0x18u;  // 004FECEC lea edx, [esp+0x18]
    Push(c, c.edx);  // 004FECF0 push edx
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 004FECF1 mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011F320, 0x004FECFE);  // 004FECF9 call 0x0011F320
    c.esp = c.esp + 0xCu;  // 004FECFE add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004FED01 lea ecx, [esp+0x10]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 004FED05 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x004FED0E);  // 004FED09 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FED0E lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 004FED12 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x004FED1C);  // 004FED17 call 0x0011D640
    c.edx = R32(c.esp + 0x30u);  // 004FED1C mov edx, [esp+0x30]
    c.eax = 0u;  // 004FED20 xor eax, eax
    c.esi = 0u;  // 004FED22 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 004FED26 setnle al
    if (c.eax == c.ebp) goto loc_004FEFB3;  // 004FED2B jz 0x004FEFB3
    SetLow8(c.ebx, 0x7u);  // 004FED31 mov bl, 0x07
    goto loc_004FED40;  // 004FED33 jmp 0x004FED40
loc_004FED40:
    Push(c, 0x800B00u);  // 004FED40 push 0x800B00
    c.ecx = c.esp + 0x14u;  // 004FED45 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FED4E);  // 004FED49 call 0x0011EB50
    Push(c, 0x800AF8u);  // 004FED4E push 0x800AF8
    c.ecx = c.esp + 0x18u;  // 004FED53 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 004FED57 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011EB50, 0x004FED61);  // 004FED5C call 0x0011EB50
    Push(c, c.esi);  // 004FED61 push esi
    c.eax = c.esp + 0x20u;  // 004FED62 lea eax, [esp+0x20]
    Push(c, 0x800AF0u);  // 004FED66 push 0x800AF0
    Push(c, c.eax);  // 004FED6B push eax
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 004FED6C mov byte ptr [esp+0x84], 0x05
    CallAt(c, 0x0011A7D0, 0x004FED79);  // 004FED74 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004FED79 add esp, 0x0C
    c.edi = c.eax;  // 004FED7C mov edi, eax
    ua = c.esi; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 004FED82 mov byte ptr [esp+0x78], 0x06
    if (ua >= ub) {  // 004FED87 jb 0x004FED9A
        c.edx = c.esi + 0x4u;  // 004FED89 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004FED8C push edx
        c.eax = c.esi + 0x1u;  // 004FED8D lea eax, [esi+0x01]
        Push(c, c.eax);  // 004FED90 push eax
        c.ecx = c.esp + 0x30u;  // 004FED91 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C4A0, 0x004FED9A);  // 004FED95 call 0x0045C4A0
    }
    c.ecx = R32(c.esp + 0x28u);  // 004FED9A mov ecx, [esp+0x28]
    c.edx = R32(c.ecx + c.esi * 4);  // 004FED9E mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 004FEDA1 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 004FEDA4 push edx
    c.eax = c.esp + 0x5Cu;  // 004FEDA5 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004FEDA9 push eax
    CallAt(c, R32(0x922AF8u), 0x004FEDB0);  // 004FEDAA call [0x00922AF8]
    c.ecx = R32(c.eax);  // 004FEDB0 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 004FEDB2 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FEDB6 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 004FEDB9 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 004FEDBD mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 004FEDC0 mov [esp+0x50], eax
    c.eax = R32(c.esp + 0x38u);  // 004FEDC4 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 004FEDC8 add esp, 0x08
    if (c.esi >= c.eax) {  // 004FEDCD jb 0x004FEDE0
        c.edx = c.esi + 0x4u;  // 004FEDCF lea edx, [esi+0x04]
        Push(c, c.edx);  // 004FEDD2 push edx
        c.eax = c.esi + 0x1u;  // 004FEDD3 lea eax, [esi+0x01]
        Push(c, c.eax);  // 004FEDD6 push eax
        c.ecx = c.esp + 0x30u;  // 004FEDD7 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C4A0, 0x004FEDE0);  // 004FEDDB call 0x0045C4A0
    }
    c.ecx = R32(c.esp + 0x28u);  // 004FEDE0 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx + c.esi * 4);  // 004FEDE4 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 004FEDE7 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 004FEDEA push edx
    c.eax = c.esp + 0x68u;  // 004FEDEB lea eax, [esp+0x68]
    Push(c, c.eax);  // 004FEDEF push eax
    CallAt(c, R32(0x922AF0u), 0x004FEDF6);  // 004FEDF0 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004FEDF6 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 004FEDF8 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FEDFC mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 004FEDFF mov ecx, [0x00921DBC]
    W32(c.esp + 0x58u, c.edx);  // 004FEE05 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 004FEE09 mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.eax);  // 004FEE0C mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x844u);  // 004FEE10 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 004FEE16 push eax
    c.edx = c.esp + 0x4Cu;  // 004FEE17 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004FEE1B push edx
    c.eax = c.esp + 0x5Cu;  // 004FEE1C lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004FEE20 push eax
    c.ecx = c.esp + 0x24u;  // 004FEE21 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FEE25 push ecx
    c.edx = c.esp + 0x2Cu;  // 004FEE26 lea edx, [esp+0x2C]
    Push(c, c.edi);  // 004FEE2A push edi
    Push(c, c.edx);  // 004FEE2B push edx
    CallAt(c, R32(0x9222FCu), 0x004FEE32);  // 004FEE2C call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004FEE32 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 004FEE35 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 004FEE39 mov edi, eax
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 004FEE3B mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011D640, 0x004FEE45);  // 004FEE40 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FEE45 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 004FEE49 mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D640, 0x004FEE53);  // 004FEE4E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004FEE53 lea ecx, [esp+0x10]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 004FEE57 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x004FEE61);  // 004FEE5C call 0x0011D640
    Push(c, c.ebp);  // 004FEE61 push ebp
    CallAt(c, 0x0011E4F0, 0x004FEE67);  // 004FEE62 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004FEE67 add esp, 0x04
    Push(c, 0x7F60B4u);  // 004FEE6A push 0x7F60B4
    c.ecx = c.esp + 0x1Cu;  // 004FEE6F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FEE78);  // 004FEE73 call 0x0011EB50
    Push(c, c.ecx);  // 004FEE78 push ecx
    c.eax = c.esp + 0x1Cu;  // 004FEE79 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 004FEE7D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004FEE7F mov [esp+0x28], esp
    Push(c, c.eax);  // 004FEE83 push eax
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FEE84 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D5E0, 0x004FEE90);  // 004FEE8B call 0x0011D5E0
    Push(c, c.edi);  // 004FEE90 push edi
    CallAt(c, R32(0x922C2Cu), 0x004FEE97);  // 004FEE91 call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 004FEE97 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004FEE9A lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 004FEE9E mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x004FEEA8);  // 004FEEA3 call 0x0011D640
    Push(c, c.ecx);  // 004FEEA8 push ecx
    c.eax = c.esp;  // 004FEEA9 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004FEEAB mov [esp+0x28], esp
    Push(c, c.ecx);  // 004FEEAF push ecx
    W32(c.eax, c.ebp);  // 004FEEB0 mov [eax], ebp
    c.eax = c.esp;  // 004FEEB2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004FEEB4 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 004FEEB8 mov [eax], edi
    CallAt(c, 0x00155610, 0x004FEEBF);  // 004FEEBA call 0x00155610
    c.eax = R32(c.esp + 0x38u);  // 004FEEBF mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 004FEEC3 add esp, 0x08
    if (c.esi >= c.eax) {  // 004FEEC8 jb 0x004FEEDB
        c.edx = c.esi + 0x4u;  // 004FEECA lea edx, [esi+0x04]
        Push(c, c.edx);  // 004FEECD push edx
        c.eax = c.esi + 0x1u;  // 004FEECE lea eax, [esi+0x01]
        Push(c, c.eax);  // 004FEED1 push eax
        c.ecx = c.esp + 0x30u;  // 004FEED2 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C4A0, 0x004FEEDB);  // 004FEED6 call 0x0045C4A0
    }
    c.ecx = R32(c.esp + 0x28u);  // 004FEEDB mov ecx, [esp+0x28]
    c.eax = c.ecx + c.esi * 4;  // 004FEEDF lea eax, [ecx+esi*4]
    Push(c, c.eax);  // 004FEEE2 push eax
    Push(c, c.edi);  // 004FEEE3 push edi
    CallAt(c, R32(0x92287Cu), 0x004FEEEA);  // 004FEEE4 call [0x0092287C]
    Push(c, 0x3DCCCCCDu);  // 004FEEEA push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004FEEF4);  // 004FEEEF call 0x0011E4F0
    Push(c, c.edi);  // 004FEEF4 push edi
    CallAt(c, R32(0x922880u), 0x004FEEFB);  // 004FEEF5 call [0x00922880]
    Push(c, 0xCu);  // 004FEEFB push 0x0C
    CallAt(c, R32(0x922928u), 0x004FEF03);  // 004FEEFD call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004FEF03 add esp, 0x14
    if (c.eax != c.ebp) {  // 004FEF08 jz 0x004FEF1C
        W32(c.eax, 0x7F5BA0u);  // 004FEF0A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE80u);  // 004FEF10 mov dword ptr [eax+0x04], 0x4EDE80
        W32(c.eax + 0x8u, c.edi);  // 004FEF17 mov [eax+0x08], edi
        goto loc_004FEF1E;  // 004FEF1A jmp 0x004FEF1E
    }
    c.eax = 0u;  // 004FEF1C xor eax, eax
loc_004FEF1E:
    Push(c, c.ebp);  // 004FEF1E push ebp
    Push(c, c.eax);  // 004FEF1F push eax
    Push(c, c.edi);  // 004FEF20 push edi
    Push(c, c.ebp);  // 004FEF21 push ebp
    Push(c, c.ebp);  // 004FEF22 push ebp
    Push(c, c.ebp);  // 004FEF23 push ebp
    CallAt(c, R32(0x92216Cu), 0x004FEF2A);  // 004FEF24 call [0x0092216C]
    c.eax = R32(c.esp + 0x54u);  // 004FEF2A mov eax, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 004FEF2E add esp, 0x18
    if (c.esi >= c.eax) {  // 004FEF33 jb 0x004FEF46
        c.eax = c.esi + 0x4u;  // 004FEF35 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004FEF38 push eax
        c.ecx = c.esi + 0x1u;  // 004FEF39 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004FEF3C push ecx
        c.ecx = c.esp + 0x3Cu;  // 004FEF3D lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CAD0, 0x004FEF46);  // 004FEF41 call 0x0045CAD0
    }
    c.edx = R32(c.esp + 0x34u);  // 004FEF46 mov edx, [esp+0x34]
    LoadSS(c, 0, R32(c.edx + c.esi * 4));  // 004FEF4A movss xmm0, dword ptr [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 004FEF4F lea eax, [edx+esi*4]
    Push(c, 0x10u);  // 004FEF52 push 0x10
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004FEF54 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x004FEF60);  // 004FEF5A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FEF60 add esp, 0x04
    if (c.eax != c.ebp) {  // 004FEF65 jz 0x004FEF80
        c.ecx = R32(c.esp + 0x20u);  // 004FEF67 mov ecx, [esp+0x20]
        W32(c.eax, 0x7F4A70u);  // 004FEF6B mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4EFA40u);  // 004FEF71 mov dword ptr [eax+0x04], 0x4EFA40
        W32(c.eax + 0x8u, c.edi);  // 004FEF78 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 004FEF7B mov [eax+0x0C], ecx
        goto loc_004FEF82;  // 004FEF7E jmp 0x004FEF82
    }
    c.eax = 0u;  // 004FEF80 xor eax, eax
loc_004FEF82:
    Push(c, c.ebp);  // 004FEF82 push ebp
    Push(c, c.eax);  // 004FEF83 push eax
    Push(c, c.edi);  // 004FEF84 push edi
    Push(c, c.ebp);  // 004FEF85 push ebp
    Push(c, c.ebp);  // 004FEF86 push ebp
    Push(c, c.ebp);  // 004FEF87 push ebp
    CallAt(c, R32(0x92216Cu), 0x004FEF8E);  // 004FEF88 call [0x0092216C]
    Push(c, 0x40A00000u);  // 004FEF8E push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004FEF98);  // 004FEF93 call 0x0011E4F0
    c.edx = R32(c.esp + 0x4Cu);  // 004FEF98 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x1Cu;  // 004FEF9C add esp, 0x1C
    c.esi = c.esi + 1u;  // 004FEF9F inc esi
    c.eax = 0u;  // 004FEFA0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 004FEFA4 setl al
    if (c.eax != c.ebp) goto loc_004FED40;  // 004FEFA9 jnz 0x004FED40
    c.edi = R32(c.esp + 0x34u);  // 004FEFAF mov edi, [esp+0x34]
loc_004FEFB3:
    ua = c.edi; ub = c.ebp;
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FEFB5 mov byte ptr [esp+0x78], 0x00
    if (ua != ub) {  // 004FEFBA jz 0x004FEFC5
        Push(c, c.edi);  // 004FEFBC push edi
        CallAt(c, 0x002F5E10, 0x004FEFC2);  // 004FEFBD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FEFC2 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 004FEFC5 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 004FEFCB mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != ub) {  // 004FEFD3 jz 0x004FEFDE
        Push(c, c.eax);  // 004FEFD5 push eax
        CallAt(c, 0x002F5E10, 0x004FEFDB);  // 004FEFD6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FEFDB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 004FEFDE mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 004FEFE2 pop edi
    c.esi = Pop(c);  // 004FEFE3 pop esi
    c.ebp = Pop(c);  // 004FEFE4 pop ebp
    W32(c.fs_base, c.ecx);  // 004FEFE5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FEFEC pop ebx
    c.esp = c.esp + 0x6Cu;  // 004FEFED add esp, 0x6C
    return Ret(c);  // 004FEFF0 ret
}

// BroLvl_kasserine_pass_Event4SpawnEngineers_WaitNotifyLoop_501DD0 (00501DD0): the texts Pvt. Wheeler, Pvt. Hurst, e4_engineer_spawn, targetname, e4_engineer_start_node, finished spawning, e4_Engineer_, done_spawning_engineers; calls BroLvl_kasserine_pass_Event4SpawnHassler, ScriptString_FromRep, DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScriptString_Copy, ScrBuffer_AppendInt, DynArray_PushBack, Scr_Wait, Scr_HashName, Scr_Free; the script interface's 0x9221C4, 0x9221CC, 0x922B88, 0x922520, 0x922D2C, 0x922B54, 0x92268C, 0x922D14, 0x922E0C, 0x922928, 0x92216C, 0x922B94, 0x922CA4, 0x922CAC, 0x922DF4, 0x9221A4; a loop; an SEH frame
void BroLvl_kasserine_pass_Event4SpawnEngineers_WaitNotifyLoop_501DD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00501DD0 push 0xFFFFFFFF
    Push(c, 0x34726Au);  // 00501DD2 push 0x34726A
    c.eax = R32(c.fs_base);  // 00501DD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00501DDD push eax
    W32(c.fs_base, c.esp);  // 00501DDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00501DE5 sub esp, 0x1C
    c.eax = R32(0x921DBCu);  // 00501DE8 mov eax, [0x00921DBC]
    Push(c, c.ebx);  // 00501DED push ebx
    Push(c, c.ebp);  // 00501DEE push ebp
    Push(c, c.esi);  // 00501DEF push esi
    Push(c, c.edi);  // 00501DF0 push edi
    Push(c, c.ecx);  // 00501DF1 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 00501DF2 mov ecx, [esp+0x40]
    c.edi = 0u;  // 00501DF6 xor edi, edi
    W32(c.eax + 0x8F4u, c.edi);  // 00501DF8 mov [eax+0x8F4], edi
    c.eax = c.esp;  // 00501DFE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00501E00 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00501E04 mov [eax], ecx
    CallAt(c, 0x00501B10, 0x00501E0B);  // 00501E06 call 0x00501B10
    c.esp = c.esp + 0x4u;  // 00501E0B add esp, 0x04
    Push(c, c.edi);  // 00501E0E push edi
    c.ecx = c.esp + 0x14u;  // 00501E0F lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x00501E18);  // 00501E13 call 0x0011D5D0
    W32(c.esp + 0x34u, c.edi);  // 00501E18 mov [esp+0x34], edi
    W32(c.esp + 0x20u, c.edi);  // 00501E1C mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 00501E20 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 00501E24 mov [esp+0x28], edi
    Push(c, 0x4u);  // 00501E28 push 0x04
    Push(c, 0x1u);  // 00501E2A push 0x01
    c.ecx = c.esp + 0x28u;  // 00501E2C lea ecx, [esp+0x28]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00501E30 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0045C2E0, 0x00501E3A);  // 00501E35 call 0x0045C2E0
    c.ebp = R32(c.esp + 0x20u);  // 00501E3A mov ebp, [esp+0x20]
    Push(c, 0x800DC0u);  // 00501E3E push 0x800DC0
    c.ecx = c.ebp;  // 00501E43 mov ecx, ebp
    CallAt(c, 0x0011DD20, 0x00501E4A);  // 00501E45 call 0x0011DD20
    if (R32(c.esp + 0x28u) > 0x1u) {  // 00501E4F jbe 0x00501E56
        c.ecx = c.ebp + 0x4u;  // 00501E51 lea ecx, [ebp+0x04]
        goto loc_00501E6E;  // 00501E54 jmp 0x00501E6E
    }
    Push(c, 0x5u);  // 00501E56 push 0x05
    Push(c, 0x2u);  // 00501E58 push 0x02
    c.ecx = c.esp + 0x28u;  // 00501E5A lea ecx, [esp+0x28]
    CallAt(c, 0x0045C2E0, 0x00501E63);  // 00501E5E call 0x0045C2E0
    c.ecx = R32(c.esp + 0x20u);  // 00501E63 mov ecx, [esp+0x20]
    c.ebp = R32(c.esp + 0x20u);  // 00501E67 mov ebp, [esp+0x20]
    c.ecx = c.ecx + 0x4u;  // 00501E6B add ecx, 0x04
loc_00501E6E:
    Push(c, 0x800DB4u);  // 00501E6E push 0x800DB4
    CallAt(c, 0x0011DD20, 0x00501E78);  // 00501E73 call 0x0011DD20
    Push(c, 0x800D60u);  // 00501E78 push 0x800D60
    c.ecx = c.esp + 0x40u;  // 00501E7D lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x00501E86);  // 00501E81 call 0x0011EB50
    Push(c, c.edi);  // 00501E86 push edi
    Push(c, c.edi);  // 00501E87 push edi
    Push(c, c.edi);  // 00501E88 push edi
    c.edx = c.esp + 0x48u;  // 00501E89 lea edx, [esp+0x48]
    Push(c, 0xD786B4Cu);  // 00501E8D push 0xD786B4C
    Push(c, c.edx);  // 00501E92 push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00501E93 mov byte ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9221C4u), 0x00501E9E);  // 00501E98 call [0x009221C4]
    c.esi = c.eax;  // 00501E9E mov esi, eax
    c.esp = c.esp + 0x14u;  // 00501EA0 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 00501EA3 lea ecx, [esp+0x3C]
    W32(c.esp + 0x18u, c.esi);  // 00501EA7 mov [esp+0x18], esi
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00501EAB mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00501EB5);  // 00501EB0 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00501EB5 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00501EBA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00501EC3);  // 00501EBE call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 00501EC3 mov bl, 0x03
    Push(c, 0x800D9Cu);  // 00501EC5 push 0x800D9C
    c.ecx = c.esp + 0x40u;  // 00501ECA lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00501ECE mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011EB50, 0x00501ED7);  // 00501ED2 call 0x0011EB50
    Push(c, c.edi);  // 00501ED7 push edi
    Push(c, c.edi);  // 00501ED8 push edi
    c.eax = c.esp + 0x1Cu;  // 00501ED9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00501EDD push eax
    c.ecx = c.esp + 0x48u;  // 00501EDE lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00501EE2 push ecx
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 00501EE3 mov byte ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221CCu), 0x00501EEE);  // 00501EE8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00501EEE add esp, 0x10
    c.ecx = c.esp + 0x3Cu;  // 00501EF1 lea ecx, [esp+0x3C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00501EF5 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00501EFE);  // 00501EF9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00501EFE lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00501F02 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00501F0C);  // 00501F07 call 0x0011D640
    Push(c, c.esi);  // 00501F0C push esi
    c.ebx = 0x1u;  // 00501F0D mov ebx, 0x01
    CallAt(c, R32(0x922B88u), 0x00501F18);  // 00501F12 call [0x00922B88]
    c.edx = 0u;  // 00501F18 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00501F1A add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00501F1F setnle dl
    c.eax = c.edx;  // 00501F22 mov eax, edx
    if (c.eax == c.edi) goto loc_00502105;  // 00501F26 jz 0x00502105
    W32(c.esp + 0x3Cu, c.edi);  // 00501F2C mov [esp+0x3C], edi
    c.ebp = c.ebx;  // 00501F30 mov ebp, ebx
    goto loc_00501F38;  // 00501F32 jmp 0x00501F38
loc_00501F34:
    c.esi = R32(c.esp + 0x18u);  // 00501F34 mov esi, [esp+0x18]
loc_00501F38:
    Push(c, c.edi);  // 00501F38 push edi
    Push(c, c.esi);  // 00501F39 push esi
    c.ebx = c.ebx + 1u;  // 00501F3A inc ebx
    CallAt(c, R32(0x922520u), 0x00501F41);  // 00501F3B call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00501F41 add esp, 0x08
    c.esi = c.eax;  // 00501F44 mov esi, eax
    Push(c, 0x7F6000u);  // 00501F46 push 0x7F6000
    Push(c, c.ecx);  // 00501F4B push ecx
    c.eax = c.esp;  // 00501F4C mov eax, esp
    W32(c.esp + 0x1Cu, c.esi);  // 00501F4E mov [esp+0x1C], esi
    W32(c.esp + 0x24u, c.esp);  // 00501F52 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00501F56 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00501F5D);  // 00501F58 call 0x0011E750
    c.eax = R32(c.esp + 0x30u);  // 00501F5D mov eax, [esp+0x30]
    c.edi = c.ebp - 0x1u;  // 00501F61 lea edi, [ebp-0x01]
    c.esp = c.esp + 0x8u;  // 00501F64 add esp, 0x08
    if (c.edi >= c.eax) {  // 00501F69 jb 0x00501F79
        c.edx = c.ebp + 0x3u;  // 00501F6B lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00501F6E push edx
        Push(c, c.ebp);  // 00501F6F push ebp
        c.ecx = c.esp + 0x28u;  // 00501F70 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x00501F79);  // 00501F74 call 0x0045C2E0
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 00501F79 mov ecx, [esp+0x3C]
    c.eax = R32(c.esp + 0x20u);  // 00501F7D mov eax, [esp+0x20]
    c.eax = c.eax + c.ecx;  // 00501F81 add eax, ecx
    if (R32(c.eax) != 0x0u) {  // 00501F86 jz 0x00501FC9
        if (c.edi >= R32(c.esp + 0x28u)) {  // 00501F8C jb 0x00501FA6
            c.edx = c.ebp + 0x3u;  // 00501F8E lea edx, [ebp+0x03]
            Push(c, c.edx);  // 00501F91 push edx
            Push(c, c.ebp);  // 00501F92 push ebp
            c.ecx = c.esp + 0x28u;  // 00501F93 lea ecx, [esp+0x28]
            CallAt(c, 0x0045C2E0, 0x00501F9C);  // 00501F97 call 0x0045C2E0
            c.eax = R32(c.esp + 0x20u);  // 00501F9C mov eax, [esp+0x20]
            c.ecx = R32(c.esp + 0x3Cu);  // 00501FA0 mov ecx, [esp+0x3C]
            c.eax = c.eax + c.ecx;  // 00501FA4 add eax, ecx
        }
        Push(c, c.ecx);  // 00501FA6 push ecx
        c.ecx = c.esp;  // 00501FA7 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00501FA9 mov [esp+0x20], esp
        Push(c, c.eax);  // 00501FAD push eax
        CallAt(c, 0x0011D5E0, 0x00501FB3);  // 00501FAE call 0x0011D5E0
        Push(c, c.esi);  // 00501FB3 push esi
        CallAt(c, R32(0x922D2Cu), 0x00501FBA);  // 00501FB4 call [0x00922D2C]
        c.eax = R32(c.esp + 0x44u);  // 00501FBA mov eax, [esp+0x44]
        c.esp = c.esp + 0x8u;  // 00501FBE add esp, 0x08
        c.ebp = c.ebp + 1u;  // 00501FC1 inc ebp
        c.eax = c.eax + 0x4u;  // 00501FC2 add eax, 0x04
        W32(c.esp + 0x3Cu, c.eax);  // 00501FC5 mov [esp+0x3C], eax
    }
    Push(c, 0x800D8Cu);  // 00501FC9 push 0x800D8C
    c.ecx = c.esp + 0x14u;  // 00501FCE lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x00501FD7);  // 00501FD2 call 0x0011DD20
    Push(c, c.ebx);  // 00501FD7 push ebx
    c.ecx = c.esp + 0x14u;  // 00501FD8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EC30, 0x00501FE1);  // 00501FDC call 0x0011EC30
    Push(c, c.ecx);  // 00501FE1 push ecx
    c.edx = c.esp + 0x14u;  // 00501FE2 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00501FE6 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00501FE8 mov [esp+0x20], esp
    Push(c, c.edx);  // 00501FEC push edx
    CallAt(c, 0x0011D5E0, 0x00501FF2);  // 00501FED call 0x0011D5E0
    Push(c, c.esi);  // 00501FF2 push esi
    CallAt(c, R32(0x922B54u), 0x00501FF9);  // 00501FF3 call [0x00922B54]
    c.eax = R32(0x921DBCu);  // 00501FF9 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x848u);  // 00501FFE mov eax, [eax+0x848]
    Push(c, c.eax);  // 00502004 push eax
    Push(c, c.esi);  // 00502005 push esi
    CallAt(c, R32(0x92268Cu), 0x0050200C);  // 00502006 call [0x0092268C]
    Push(c, 0x1u);  // 0050200C push 0x01
    Push(c, c.esi);  // 0050200E push esi
    CallAt(c, R32(0x922D14u), 0x00502015);  // 0050200F call [0x00922D14]
    Push(c, 0x1u);  // 00502015 push 0x01
    Push(c, c.esi);  // 00502017 push esi
    CallAt(c, R32(0x922E0Cu), 0x0050201E);  // 00502018 call [0x00922E0C]
    Push(c, 0xCu);  // 0050201E push 0x0C
    CallAt(c, R32(0x922928u), 0x00502026);  // 00502020 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00502026 add esp, 0x24
    if (c.eax != 0) {  // 0050202B jz 0x0050203F
        W32(c.eax, 0x7F5BA0u);  // 0050202D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE40u);  // 00502033 mov dword ptr [eax+0x04], 0x4EDE40
        W32(c.eax + 0x8u, c.esi);  // 0050203A mov [eax+0x08], esi
        goto loc_00502041;  // 0050203D jmp 0x00502041
    }
    c.eax = 0u;  // 0050203F xor eax, eax
loc_00502041:
    Push(c, 0x0u);  // 00502041 push 0x00
    Push(c, c.eax);  // 00502043 push eax
    Push(c, c.esi);  // 00502044 push esi
    Push(c, 0x0u);  // 00502045 push 0x00
    Push(c, 0x0u);  // 00502047 push 0x00
    Push(c, 0x0u);  // 00502049 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00502051);  // 0050204B call [0x0092216C]
    Push(c, 0xC8u);  // 00502051 push 0xC8
    Push(c, c.esi);  // 00502056 push esi
    CallAt(c, R32(0x922B94u), 0x0050205D);  // 00502057 call [0x00922B94]
    Push(c, 0x1u);  // 0050205D push 0x01
    Push(c, c.esi);  // 0050205F push esi
    CallAt(c, R32(0x922CA4u), 0x00502066);  // 00502060 call [0x00922CA4]
    Push(c, 0x2u);  // 00502066 push 0x02
    Push(c, c.esi);  // 00502068 push esi
    CallAt(c, R32(0x922CACu), 0x0050206F);  // 00502069 call [0x00922CAC]
    Push(c, 0x3F800000u);  // 0050206F push 0x3F800000
    Push(c, c.esi);  // 00502074 push esi
    CallAt(c, R32(0x922DF4u), 0x0050207B);  // 00502075 call [0x00922DF4]
    c.ecx = R32(0x921DBCu);  // 0050207B mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x38u;  // 00502081 add esp, 0x38
    c.edx = c.esp + 0x14u;  // 00502084 lea edx, [esp+0x14]
    c.ecx = c.ecx + 0x860u;  // 00502088 add ecx, 0x860
    Push(c, c.edx);  // 0050208E push edx
    CallAt(c, 0x00015B50, 0x00502094);  // 0050208F call 0x00015B50
    c.eax = R32(0x921DBCu);  // 00502094 mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x8F4u);  // 00502099 mov edx, [eax+0x8F4]
    c.edx = c.edx + 1u;  // 0050209F inc edx
    Push(c, 0x0u);  // 005020A0 push 0x00
    W32(c.eax + 0x8F4u, c.edx);  // 005020A2 mov [eax+0x8F4], edx
    CallAt(c, 0x0011E4F0, 0x005020AD);  // 005020A8 call 0x0011E4F0
    Push(c, 0xCu);  // 005020AD push 0x0C
    CallAt(c, R32(0x922928u), 0x005020B5);  // 005020AF call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005020B5 add esp, 0x08
    if (c.eax != 0) {  // 005020BA jz 0x005020CE
        W32(c.eax, 0x7F5BA0u);  // 005020BC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F0CC0u);  // 005020C2 mov dword ptr [eax+0x04], 0x4F0CC0
        W32(c.eax + 0x8u, c.esi);  // 005020C9 mov [eax+0x08], esi
        goto loc_005020D0;  // 005020CC jmp 0x005020D0
    }
    c.eax = 0u;  // 005020CE xor eax, eax
loc_005020D0:
    Push(c, 0x0u);  // 005020D0 push 0x00
    Push(c, c.eax);  // 005020D2 push eax
    Push(c, c.esi);  // 005020D3 push esi
    Push(c, 0x0u);  // 005020D4 push 0x00
    Push(c, 0x0u);  // 005020D6 push 0x00
    Push(c, 0x0u);  // 005020D8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005020E0);  // 005020DA call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 005020E0 mov eax, [esp+0x30]
    Push(c, c.eax);  // 005020E4 push eax
    CallAt(c, R32(0x922B88u), 0x005020EB);  // 005020E5 call [0x00922B88]
    c.ecx = 0u;  // 005020EB xor ecx, ecx
    c.esp = c.esp + 0x1Cu;  // 005020ED add esp, 0x1C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005020F2 setnle cl
    c.edi = 0u;  // 005020F5 xor edi, edi
    c.eax = c.ecx;  // 005020F7 mov eax, ecx
    if (c.eax != 0) goto loc_00501F34;  // 005020FB jnz 0x00501F34
    c.ebp = R32(c.esp + 0x20u);  // 00502101 mov ebp, [esp+0x20]
loc_00502105:
    c.edx = R32(0x921DBCu);  // 00502105 mov edx, [0x00921DBC]
    W32(c.edx + 0x8F4u, c.ebx);  // 0050210B mov [edx+0x8F4], ebx
    c.eax = R32(0x921DBCu);  // 00502111 mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x4u);  // 00502116 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00502119 push 0x0C
    CallAt(c, R32(0x922928u), 0x00502121);  // 0050211B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00502121 add esp, 0x04
    if (c.eax != c.edi) {  // 00502126 jz 0x0050213A
        W32(c.eax, 0x7F5BA0u);  // 00502128 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F5A90u);  // 0050212E mov dword ptr [eax+0x04], 0x4F5A90
        W32(c.eax + 0x8u, c.esi);  // 00502135 mov [eax+0x08], esi
        goto loc_0050213C;  // 00502138 jmp 0x0050213C
    }
    c.eax = 0u;  // 0050213A xor eax, eax
loc_0050213C:
    Push(c, c.edi);  // 0050213C push edi
    Push(c, c.eax);  // 0050213D push eax
    Push(c, c.esi);  // 0050213E push esi
    Push(c, c.edi);  // 0050213F push edi
    Push(c, c.edi);  // 00502140 push edi
    Push(c, c.edi);  // 00502141 push edi
    CallAt(c, R32(0x92216Cu), 0x00502148);  // 00502142 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00502148 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050214D add esp, 0x18
    if (c.eax != c.edi) {  // 00502152 jz 0x00502159
        c.esi = c.eax + 0x4u;  // 00502154 lea esi, [eax+0x04]
        goto loc_0050215B;  // 00502157 jmp 0x0050215B
    }
    c.esi = 0u;  // 00502159 xor esi, esi
loc_0050215B:
    c.ecx = c.esp + 0x3Cu;  // 0050215B lea ecx, [esp+0x3C]
    Push(c, 0x800D74u);  // 0050215F push 0x800D74
    Push(c, c.ecx);  // 00502164 push ecx
    CallAt(c, 0x0011D890, 0x0050216A);  // 00502165 call 0x0011D890
    c.eax = R32(c.eax);  // 0050216A mov eax, [eax]
    c.ecx = R32(c.esi);  // 0050216C mov ecx, [esi]
    Push(c, c.eax);  // 0050216E push eax
    Push(c, c.ecx);  // 0050216F push ecx
    CallAt(c, R32(0x9221A4u), 0x00502176);  // 00502170 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00502176 add esp, 0x10
    ua = c.ebp; ub = c.edi;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0050217B mov byte ptr [esp+0x34], 0x00
    if (ua == ub) goto loc_005021AB;  // 00502180 jz 0x005021AB
    c.edx = R32(c.esp + 0x28u);  // 00502182 mov edx, [esp+0x28]
    c.ebx = R32(c.esp + 0x20u);  // 00502186 mov ebx, [esp+0x20]
    c.edi = c.ebp + c.edx * 4;  // 0050218A lea edi, [ebp+edx*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebp;  // 00502190 mov esi, ebp
    if (ua == ub) goto loc_005021A2;  // 00502192 jz 0x005021A2
loc_00502194:
    c.ecx = c.esi;  // 00502194 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0050219B);  // 00502196 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0050219B add esi, 0x04
    if (c.esi != c.edi) goto loc_00502194;  // 005021A0 jnz 0x00502194
loc_005021A2:
    Push(c, c.ebx);  // 005021A2 push ebx
    CallAt(c, 0x002F5E10, 0x005021A8);  // 005021A3 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005021A8 add esp, 0x04
loc_005021AB:
    c.ecx = c.esp + 0x10u;  // 005021AB lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005021AF mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005021BC);  // 005021B7 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005021BC mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005021C0 pop edi
    c.esi = Pop(c);  // 005021C1 pop esi
    c.ebp = Pop(c);  // 005021C2 pop ebp
    W32(c.fs_base, c.ecx);  // 005021C3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005021CA pop ebx
    c.esp = c.esp + 0x28u;  // 005021CB add esp, 0x28
    return Ret(c);  // 005021CE ret
}

// BroLvl_kasserine_pass_ev8_FlankLeft_WaitLoop_5051A0 (005051A0): the texts kasserine_pass_ev8::FlankLeft, axis, targetname; calls Scr_HashName, ScriptString_FromText, ScriptString_Release, DynArray_Resize, ScrHandle_GetString2B48, ScrHandle_GetString2AA0, ScrObj_GetString_AB0, Scr_Wait, Scr_Free; the script interface's 0x9221C0, 0x9223D0, 0x922210, 0x9221CC, 0x922688, 0x9221BC; a loop; an SEH frame
void BroLvl_kasserine_pass_ev8_FlankLeft_WaitLoop_5051A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005051A0 push 0xFFFFFFFF
    Push(c, 0x3475CCu);  // 005051A2 push 0x3475CC
    c.eax = R32(c.fs_base);  // 005051A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005051AD push eax
    W32(c.fs_base, c.esp);  // 005051AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 005051B5 sub esp, 0x38
    Push(c, c.edi);  // 005051B8 push edi
    c.eax = c.esp + 0x2Cu;  // 005051B9 lea eax, [esp+0x2C]
    Push(c, 0x801154u);  // 005051BD push 0x801154
    c.edi = 0u;  // 005051C2 xor edi, edi
    Push(c, c.eax);  // 005051C4 push eax
    W32(c.esp + 0xCu, c.edi);  // 005051C5 mov [esp+0x0C], edi
    CallAt(c, 0x0011D890, 0x005051CE);  // 005051C9 call 0x0011D890
    c.eax = R32(c.eax);  // 005051CE mov eax, [eax]
    c.ecx = R32(c.esp + 0x54u);  // 005051D0 mov ecx, [esp+0x54]
    Push(c, c.eax);  // 005051D4 push eax
    Push(c, 0xE2A210CFu);  // 005051D5 push 0xE2A210CF
    Push(c, c.ecx);  // 005051DA push ecx
    CallAt(c, R32(0x9221C0u), 0x005051E1);  // 005051DB call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 005051E1 add esp, 0x14
    W32(c.esp + 0x30u, c.edi);  // 005051E4 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 005051E8 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 005051EC mov [esp+0x38], edi
    Push(c, 0x83208Cu);  // 005051F0 push 0x83208C
    c.ecx = c.esp + 0x10u;  // 005051F5 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 005051F9 mov [esp+0x48], edi
    CallAt(c, 0x0011EB50, 0x00505202);  // 005051FD call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00505202 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00505206 push edx
    c.eax = c.esp + 0x34u;  // 00505207 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0050520B push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0050520C mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9223D0u), 0x00505217);  // 00505211 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00505217 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0050521A lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0050521E mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x00505228);  // 00505223 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 00505228 mov eax, [esp+0x38]
    c.ecx = 0u;  // 0050522C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00505230 setnle cl
    if (c.ecx == c.edi) goto loc_0050548E;  // 00505235 jz 0x0050548E
    Push(c, c.ebx);  // 0050523B push ebx
    Push(c, c.ebp);  // 0050523C push ebp
    Push(c, c.esi);  // 0050523D push esi
    c.ebp = 0u;  // 0050523E xor ebp, ebp
    c.esi = 0x1u;  // 00505240 mov esi, 0x01
loc_00505245:
    c.ebx = c.esi - 0x1u;  // 00505245 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x14u, c.edi);  // 0050524A mov [esp+0x14], edi
    if (ua < ub) {  // 0050524E jnb 0x00505259
        c.ecx = R32(c.esp + 0x3Cu);  // 00505250 mov ecx, [esp+0x3C]
        c.eax = c.ecx + c.ebp * 1;  // 00505254 lea eax, [ecx+ebp*1]
        goto loc_0050526D;  // 00505257 jmp 0x0050526D
    }
    c.edx = c.esi + 0x3u;  // 00505259 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0050525C push edx
    Push(c, c.esi);  // 0050525D push esi
    c.ecx = c.esp + 0x44u;  // 0050525E lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00505267);  // 00505262 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 00505267 mov eax, [esp+0x3C]
    c.eax = c.eax + c.ebp;  // 0050526B add eax, ebp
loc_0050526D:
    c.eax = R32(c.eax);  // 0050526D mov eax, [eax]
    Push(c, c.eax);  // 0050526F push eax
    CallAt(c, R32(0x922210u), 0x00505276);  // 00505270 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00505276 add esp, 0x04
    if (c.eax == 0) goto loc_0050546F;  // 0050527B jz 0x0050546F
    Push(c, 0x82DDA8u);  // 00505281 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00505286 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0050528F);  // 0050528A call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x44u);
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00505293 mov byte ptr [esp+0x50], 0x02
    if (ua < ub) {  // 00505298 jnb 0x005052A2
        c.ecx = R32(c.esp + 0x3Cu);  // 0050529A mov ecx, [esp+0x3C]
        c.ecx = c.ecx + c.ebp;  // 0050529E add ecx, ebp
        goto loc_005052B7;  // 005052A0 jmp 0x005052B7
    }
    c.edx = c.esi + 0x3u;  // 005052A2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005052A5 push edx
    Push(c, c.esi);  // 005052A6 push esi
    c.ecx = c.esp + 0x44u;  // 005052A7 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x005052B0);  // 005052AB call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 005052B0 mov eax, [esp+0x3C]
    c.ecx = c.eax + c.ebp * 1;  // 005052B4 lea ecx, [eax+ebp*1]
loc_005052B7:
    c.edx = c.esp + 0x28u;  // 005052B7 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005052BB push edx
    CallAt(c, 0x00119E50, 0x005052C1);  // 005052BC call 0x00119E50
    Push(c, c.edi);  // 005052C1 push edi
    Push(c, c.edi);  // 005052C2 push edi
    c.ecx = c.esp + 0x24u;  // 005052C3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005052C7 push ecx
    Push(c, c.eax);  // 005052C8 push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 005052C9 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221CCu), 0x005052D4);  // 005052CE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005052D4 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.edi;  // 005052DA cmovz eax, edi (flags of 005052D7 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x28u;  // 005052DD lea ecx, [esp+0x28]
    W32(c.esp + 0x18u, c.eax);  // 005052E1 mov [esp+0x18], eax
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 005052E5 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x005052EF);  // 005052EA call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005052EF lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005052F3 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x005052FD);  // 005052F8 call 0x0011D640
    c.edx = c.esp + 0x2Cu;  // 005052FD lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00505301 push edx
    c.ecx = c.esp + 0x1Cu;  // 00505302 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119A80, 0x0050530B);  // 00505306 call 0x00119A80
    ua = R32(c.eax); ub = c.edi;
    c.ecx = c.esp + 0x2Cu;  // 0050530D lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00505311 setnz bl
    CallAt(c, 0x0011D640, 0x00505319);  // 00505314 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0050531B jz 0x0050537A
        Push(c, 0x82DDA8u);  // 0050531D push 0x82DDA8
        c.ecx = c.esp + 0x24u;  // 00505322 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x0050532B);  // 00505326 call 0x0011EB50
        c.eax = c.esp + 0x30u;  // 0050532B lea eax, [esp+0x30]
        Push(c, c.eax);  // 0050532F push eax
        c.ecx = c.esp + 0x1Cu;  // 00505330 lea ecx, [esp+0x1C]
        W8(c.esp + 0x54u, uint8_t(0x4u));  // 00505334 mov byte ptr [esp+0x54], 0x04
        CallAt(c, 0x00119A80, 0x0050533E);  // 00505339 call 0x00119A80
        Push(c, c.edi);  // 0050533E push edi
        Push(c, c.edi);  // 0050533F push edi
        c.ecx = c.esp + 0x28u;  // 00505340 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00505344 push ecx
        Push(c, c.eax);  // 00505345 push eax
        W8(c.esp + 0x60u, uint8_t(0x5u));  // 00505346 mov byte ptr [esp+0x60], 0x05
        CallAt(c, R32(0x9221CCu), 0x00505351);  // 0050534B call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 00505351 add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) c.eax = c.edi;  // 00505357 cmovz eax, edi (flags of 00505354 cmp eax, 0xFFFFFFFF)
        c.ecx = c.esp + 0x30u;  // 0050535A lea ecx, [esp+0x30]
        W32(c.esp + 0x14u, c.eax);  // 0050535E mov [esp+0x14], eax
        W8(c.esp + 0x50u, uint8_t(0x4u));  // 00505362 mov byte ptr [esp+0x50], 0x04
        CallAt(c, 0x0011D640, 0x0050536C);  // 00505367 call 0x0011D640
        c.ecx = c.esp + 0x20u;  // 0050536C lea ecx, [esp+0x20]
        W8(c.esp + 0x50u, uint8_t(0x0u));  // 00505370 mov byte ptr [esp+0x50], 0x00
        CallAt(c, 0x0011D640, 0x0050537A);  // 00505375 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x14u);  // 0050537A mov eax, [esp+0x14]
    if (c.eax != c.edi) {  // 00505380 jz 0x00505387
        if (c.eax != 0xFFFFFFFFu) goto loc_005053AA;  // 00505385 jnz 0x005053AA
    }
    c.edx = c.esp + 0x34u;  // 00505387 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0050538B push edx
    c.ecx = c.esp + 0x1Cu;  // 0050538C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011B9A0, 0x00505395);  // 00505390 call 0x0011B9A0
    c.edx = R32(c.esp + 0x10u);  // 00505395 mov edx, [esp+0x10]
    c.ecx = R32(c.eax);  // 00505399 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 0050539B or edx, 0x01
    ua = c.ecx; ub = c.edi;
    W32(c.esp + 0x10u, c.edx);  // 005053A0 mov [esp+0x10], edx
    if (ua == ub) goto loc_005053AA;  // 005053A4 jz 0x005053AA
    SetLow8(c.ebx, 0x1u);  // 005053A6 mov bl, 0x01
    goto loc_005053AC;  // 005053A8 jmp 0x005053AC
loc_005053AA:
    SetLow8(c.ebx, 0u);  // 005053AA xor bl, bl
loc_005053AC:
    if ((uint32_t(R8(c.esp + 0x10u)) & 0x1u) != 0) {  // 005053B1 jz 0x005053C7
        c.eax = R32(c.esp + 0x10u);  // 005053B3 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFEu;  // 005053B7 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x34u;  // 005053BA lea ecx, [esp+0x34]
        W32(c.esp + 0x10u, c.eax);  // 005053BE mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x005053C7);  // 005053C2 call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 005053C9 jz 0x00505428
        Push(c, 0x82DDA8u);  // 005053CB push 0x82DDA8
        c.ecx = c.esp + 0x28u;  // 005053D0 lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x005053D9);  // 005053D4 call 0x0011EB50
        c.eax = c.esp + 0x38u;  // 005053D9 lea eax, [esp+0x38]
        Push(c, c.eax);  // 005053DD push eax
        c.ecx = c.esp + 0x1Cu;  // 005053DE lea ecx, [esp+0x1C]
        W8(c.esp + 0x54u, uint8_t(0x6u));  // 005053E2 mov byte ptr [esp+0x54], 0x06
        CallAt(c, 0x0011B9A0, 0x005053EC);  // 005053E7 call 0x0011B9A0
        Push(c, c.edi);  // 005053EC push edi
        Push(c, c.edi);  // 005053ED push edi
        c.ecx = c.esp + 0x2Cu;  // 005053EE lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 005053F2 push ecx
        Push(c, c.eax);  // 005053F3 push eax
        W8(c.esp + 0x60u, uint8_t(0x7u));  // 005053F4 mov byte ptr [esp+0x60], 0x07
        CallAt(c, R32(0x9221CCu), 0x005053FF);  // 005053F9 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 005053FF add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) c.eax = c.edi;  // 00505405 cmovz eax, edi (flags of 00505402 cmp eax, 0xFFFFFFFF)
        c.ecx = c.esp + 0x38u;  // 00505408 lea ecx, [esp+0x38]
        W32(c.esp + 0x14u, c.eax);  // 0050540C mov [esp+0x14], eax
        W8(c.esp + 0x50u, uint8_t(0x6u));  // 00505410 mov byte ptr [esp+0x50], 0x06
        CallAt(c, 0x0011D640, 0x0050541A);  // 00505415 call 0x0011D640
        c.ecx = c.esp + 0x24u;  // 0050541A lea ecx, [esp+0x24]
        W8(c.esp + 0x50u, uint8_t(0x0u));  // 0050541E mov byte ptr [esp+0x50], 0x00
        CallAt(c, 0x0011D640, 0x00505428);  // 00505423 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x14u);  // 00505428 mov eax, [esp+0x14]
    if (c.eax == c.edi) goto loc_0050546F;  // 0050542E jz 0x0050546F
    if (c.eax == 0xFFFFFFFFu) goto loc_0050546F;  // 00505433 jz 0x0050546F
    c.ecx = R32(c.esp + 0x44u);  // 00505435 mov ecx, [esp+0x44]
    c.eax = c.esi - 0x1u;  // 00505439 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0050543E jnb 0x00505449
        c.edx = R32(c.esp + 0x3Cu);  // 00505440 mov edx, [esp+0x3C]
        c.eax = c.edx + c.ebp * 1;  // 00505444 lea eax, [edx+ebp*1]
        goto loc_0050545E;  // 00505447 jmp 0x0050545E
    }
    c.eax = c.esi + 0x3u;  // 00505449 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0050544C push eax
    Push(c, c.esi);  // 0050544D push esi
    c.ecx = c.esp + 0x44u;  // 0050544E lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00505457);  // 00505452 call 0x00015A90
    c.ecx = R32(c.esp + 0x3Cu);  // 00505457 mov ecx, [esp+0x3C]
    c.eax = c.ecx + c.ebp * 1;  // 0050545B lea eax, [ecx+ebp*1]
loc_0050545E:
    c.eax = R32(c.eax);  // 0050545E mov eax, [eax]
    c.edx = c.esp + 0x14u;  // 00505460 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00505464 push edx
    Push(c, c.eax);  // 00505465 push eax
    CallAt(c, R32(0x922688u), 0x0050546C);  // 00505466 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0050546C add esp, 0x08
loc_0050546F:
    c.eax = R32(c.esp + 0x44u);  // 0050546F mov eax, [esp+0x44]
    c.esi = c.esi + 1u;  // 00505473 inc esi
    c.edx = 0u;  // 00505474 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 00505476 lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00505479 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0050547E setl dl
    c.ecx = c.edx;  // 00505481 mov ecx, edx
    if (c.ecx != c.edi) goto loc_00505245;  // 00505485 jnz 0x00505245
    c.esi = Pop(c);  // 0050548B pop esi
    c.ebp = Pop(c);  // 0050548C pop ebp
    c.ebx = Pop(c);  // 0050548D pop ebx
loc_0050548E:
    Push(c, 0x40A00000u);  // 0050548E push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00505498);  // 00505493 call 0x0011E4F0
    c.eax = c.esp + 0x2Cu;  // 00505498 lea eax, [esp+0x2C]
    Push(c, 0x801154u);  // 0050549C push 0x801154
    Push(c, c.eax);  // 005054A1 push eax
    CallAt(c, 0x0011D890, 0x005054A7);  // 005054A2 call 0x0011D890
    c.eax = R32(c.eax);  // 005054A7 mov eax, [eax]
    c.ecx = R32(c.esp + 0x58u);  // 005054A9 mov ecx, [esp+0x58]
    Push(c, c.eax);  // 005054AD push eax
    Push(c, 0xE2A210CFu);  // 005054AE push 0xE2A210CF
    Push(c, c.ecx);  // 005054B3 push ecx
    CallAt(c, R32(0x9221BCu), 0x005054BA);  // 005054B4 call [0x009221BC]
    c.eax = R32(c.esp + 0x48u);  // 005054BA mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 005054BE add esp, 0x18
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005054C3 mov dword ptr [esp+0x44], 0xFFFFFFFF
    c.edi = Pop(c);  // 005054CB pop edi
    if (ua != ub) {  // 005054CC jz 0x005054D7
        Push(c, c.eax);  // 005054CE push eax
        CallAt(c, 0x002F5E10, 0x005054D4);  // 005054CF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005054D4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 005054D7 mov ecx, [esp+0x38]
    W32(c.fs_base, c.ecx);  // 005054DB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x44u;  // 005054E2 add esp, 0x44
    return Ret(c);  // 005054E5 ret
}

// BroLvl_kasserine_pass_DestroyTanksPanzerschreckDone_WaitLoop_50D490 (0050D490): a piece of BroLvl_kasserine_pass_DestroyTanksPanzerschreckDone (+0x200); the texts targetname, e5_sdk_start, Sdkfz222_kpass, sdk, v_Sdkfz222_desert, SDKFZ222_arrive, axis, tag_guncoax, mg34_german_tank; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrField_h147beb00, Scr_WaitTill, BroScr_NormalizeTeamName, Scr_StartThread_ent_str_str_PROLOGUE; the script interface's 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x922928, 0x92216C, 0x9221E4, 0x9221EC, 0x92287C, 0x922880; a loop; an SEH frame
void BroLvl_kasserine_pass_DestroyTanksPanzerschreckDone_WaitLoop_50D490(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0050D490 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0050D496 push 0xFFFFFFFF
    Push(c, 0x347C7Bu);  // 0050D498 push 0x347C7B
    Push(c, c.eax);  // 0050D49D push eax
    c.eax = R32(0x921DBCu);  // 0050D49E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 0050D4A3 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x930u);  // 0050D4AA mov eax, [eax+0x930]
    c.esp = c.esp - 0x40u;  // 0050D4B0 sub esp, 0x40
    c.ecx = 0u;  // 0050D4B3 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050D4B7 setnle cl
    Push(c, c.ebp);  // 0050D4BA push ebp
    Push(c, c.esi);  // 0050D4BB push esi
    Push(c, c.edi);  // 0050D4BC push edi
    c.eax = c.ecx;  // 0050D4BD mov eax, ecx
    if (c.eax == 0) goto loc_0050D4E6;  // 0050D4C1 jz 0x0050D4E6
loc_0050D4C3:
    Push(c, 0x0u);  // 0050D4C3 push 0x00
    CallAt(c, 0x0011E4F0, 0x0050D4CA);  // 0050D4C5 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 0050D4CA mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 0050D4D0 mov eax, [edx+0x930]
    c.ecx = 0u;  // 0050D4D6 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0050D4D8 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050D4DD setnle cl
    c.eax = c.ecx;  // 0050D4E0 mov eax, ecx
    if (c.eax != 0) goto loc_0050D4C3;  // 0050D4E4 jnz 0x0050D4C3
loc_0050D4E6:
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0050D4E6 or ebp, 0xFFFFFFFF
    Push(c, 0x82DDA8u);  // 0050D4E9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0050D4EE lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.ebp);  // 0050D4F2 mov [esp+0x10], ebp
    CallAt(c, 0x0011EB50, 0x0050D4FB);  // 0050D4F6 call 0x0011EB50
    Push(c, 0x80097Cu);  // 0050D4FB push 0x80097C
    c.ecx = c.esp + 0x14u;  // 0050D500 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0x0u);  // 0050D504 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011EB50, 0x0050D511);  // 0050D50C call 0x0011EB50
    Push(c, 0x0u);  // 0050D511 push 0x00
    Push(c, 0x0u);  // 0050D513 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0050D515 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0050D519 push edx
    c.eax = c.esp + 0x1Cu;  // 0050D51A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0050D51E push eax
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0050D51F mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221D0u), 0x0050D52A);  // 0050D524 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0050D52A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0050D52D lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.eax);  // 0050D531 mov [esp+0x0C], eax
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 0050D535 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x0050D53F);  // 0050D53A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0050D53F lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 0050D543 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0050D54C);  // 0050D547 call 0x0011D640
    Push(c, 0x80096Cu);  // 0050D54C push 0x80096C
    c.ecx = c.esp + 0x1Cu;  // 0050D551 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0050D55A);  // 0050D555 call 0x0011EB50
    Push(c, 0x800968u);  // 0050D55A push 0x800968
    c.ecx = c.esp + 0x14u;  // 0050D55F lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0x2u);  // 0050D563 mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x0050D570);  // 0050D56B call 0x0011EB50
    Push(c, 0x800954u);  // 0050D570 push 0x800954
    c.ecx = c.esp + 0x18u;  // 0050D575 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0050D579 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x0050D583);  // 0050D57E call 0x0011EB50
    c.ecx = R32(c.esp + 0xCu);  // 0050D583 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0050D587 push ecx
    c.edx = c.esp + 0x38u;  // 0050D588 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0050D58C push edx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0050D58D mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x922AF8u), 0x0050D598);  // 0050D592 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0050D598 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0050D59A mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050D59E mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 0050D5A1 mov ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edx);  // 0050D5A5 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0050D5A9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0050D5AC push ecx
    c.edx = c.esp + 0x4Cu;  // 0050D5AD lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0050D5B1 push edx
    W32(c.esp + 0x34u, c.eax);  // 0050D5B2 mov [esp+0x34], eax
    CallAt(c, R32(0x922AF0u), 0x0050D5BC);  // 0050D5B6 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0050D5BC mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0050D5BE mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050D5C2 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 0050D5C5 mov ecx, [0x00921DBC]
    W32(c.esp + 0x3Cu, c.edx);  // 0050D5CB mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0050D5CF mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 0050D5D2 mov [esp+0x40], eax
    c.eax = R32(c.ecx + 0x844u);  // 0050D5D6 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 0050D5DC push eax
    c.edx = c.esp + 0x30u;  // 0050D5DD lea edx, [esp+0x30]
    Push(c, c.edx);  // 0050D5E1 push edx
    c.eax = c.esp + 0x40u;  // 0050D5E2 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0050D5E6 push eax
    c.ecx = c.esp + 0x34u;  // 0050D5E7 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0050D5EB push ecx
    c.edx = c.esp + 0x30u;  // 0050D5EC lea edx, [esp+0x30]
    Push(c, c.edx);  // 0050D5F0 push edx
    c.eax = c.esp + 0x38u;  // 0050D5F1 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0050D5F5 push eax
    CallAt(c, R32(0x9222FCu), 0x0050D5FC);  // 0050D5F6 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 0050D5FC add esp, 0x28
    c.esi = c.eax;  // 0050D5FF mov esi, eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0050D601 mov byte ptr [esp+0x54], 0x03
    c.ecx = c.esp + 0x14u;  // 0050D606 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0050D60F);  // 0050D60A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0050D60F lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0050D613 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0050D61D);  // 0050D618 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0050D61D lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebp);  // 0050D621 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0050D62A);  // 0050D625 call 0x0011D640
    Push(c, c.ecx);  // 0050D62A push ecx
    c.eax = c.esp;  // 0050D62B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0050D62D mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0050D631 mov [eax], esi
    CallAt(c, 0x0012DA10, 0x0050D638);  // 0050D633 call 0x0012DA10
    Push(c, 0x10u);  // 0050D638 push 0x10
    W32(c.eax, 0x1u);  // 0050D63A mov dword ptr [eax], 0x01
    CallAt(c, R32(0x922928u), 0x0050D646);  // 0050D640 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0050D646 add esp, 0x08
    if (c.eax != 0) {  // 0050D64B jz 0x0050D666
        W32(c.eax, 0x7F4A1Cu);  // 0050D64D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x167340u);  // 0050D653 mov dword ptr [eax+0x04], 0x167340
        W32(c.eax + 0x8u, c.esi);  // 0050D65A mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x989680u);  // 0050D65D mov dword ptr [eax+0x0C], 0x989680
        goto loc_0050D668;  // 0050D664 jmp 0x0050D668
    }
    c.eax = 0u;  // 0050D666 xor eax, eax
loc_0050D668:
    Push(c, 0x0u);  // 0050D668 push 0x00
    Push(c, c.eax);  // 0050D66A push eax
    Push(c, c.esi);  // 0050D66B push esi
    Push(c, 0x0u);  // 0050D66C push 0x00
    Push(c, 0x0u);  // 0050D66E push 0x00
    Push(c, 0x0u);  // 0050D670 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050D678);  // 0050D672 call [0x0092216C]
    Push(c, 0x0u);  // 0050D678 push 0x00
    CallAt(c, 0x0011E4F0, 0x0050D67F);  // 0050D67A call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0050D67F add esp, 0x1C
    Push(c, 0x801684u);  // 0050D682 push 0x801684
    c.ecx = c.esp + 0x1Cu;  // 0050D687 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0050D690);  // 0050D68B call 0x0011EB50
    Push(c, 0x0u);  // 0050D690 push 0x00
    Push(c, 0x0u);  // 0050D692 push 0x00
    Push(c, 0xAC6B7235u);  // 0050D694 push 0xAC6B7235
    c.ecx = c.esp + 0x24u;  // 0050D699 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0050D69D push ecx
    Push(c, c.esi);  // 0050D69E push esi
    W32(c.esp + 0x68u, 0x5u);  // 0050D69F mov dword ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221E4u), 0x0050D6AD);  // 0050D6A7 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0050D6AD add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0050D6B0 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0050D6B4 mov edi, eax
    W32(c.esp + 0x54u, c.ebp);  // 0050D6B6 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0050D6BF);  // 0050D6BA call 0x0011D640
    c.eax = 0xAC6B7235u;  // 0050D6BF mov eax, 0xAC6B7235
    Push(c, c.eax);  // 0050D6C4 push eax
    Push(c, c.ecx);  // 0050D6C5 push ecx
    c.eax = c.esp;  // 0050D6C6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0050D6C8 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0050D6CC mov [eax], esi
    CallAt(c, 0x0011E570, 0x0050D6D3);  // 0050D6CE call 0x0011E570
    Push(c, c.edi);  // 0050D6D3 push edi
    CallAt(c, R32(0x9221ECu), 0x0050D6DA);  // 0050D6D4 call [0x009221EC]
    c.eax = R32(0x921DBCu);  // 0050D6DA mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 0050D6DF add esp, 0x0C
    if (c.eax != 0) {  // 0050D6E4 jz 0x0050D6EB
        c.eax = c.eax + 0x4u;  // 0050D6E6 add eax, 0x04
        goto loc_0050D6ED;  // 0050D6E9 jmp 0x0050D6ED
    }
    c.eax = 0u;  // 0050D6EB xor eax, eax
loc_0050D6ED:
    c.edi = R32(c.eax);  // 0050D6ED mov edi, [eax]
    Push(c, 0xCu);  // 0050D6EF push 0x0C
    CallAt(c, R32(0x922928u), 0x0050D6F7);  // 0050D6F1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050D6F7 add esp, 0x04
    if (c.eax != 0) {  // 0050D6FC jz 0x0050D710
        W32(c.eax, 0x7F5BA0u);  // 0050D6FE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50D290u);  // 0050D704 mov dword ptr [eax+0x04], 0x50D290
        W32(c.eax + 0x8u, c.edi);  // 0050D70B mov [eax+0x08], edi
        goto loc_0050D712;  // 0050D70E jmp 0x0050D712
    }
    c.eax = 0u;  // 0050D710 xor eax, eax
loc_0050D712:
    Push(c, 0x0u);  // 0050D712 push 0x00
    Push(c, c.eax);  // 0050D714 push eax
    Push(c, c.edi);  // 0050D715 push edi
    Push(c, 0x0u);  // 0050D716 push 0x00
    Push(c, 0x0u);  // 0050D718 push 0x00
    Push(c, 0x0u);  // 0050D71A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050D722);  // 0050D71C call [0x0092216C]
    Push(c, 0xCu);  // 0050D722 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050D72A);  // 0050D724 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0050D72A add esp, 0x1C
    if (c.eax != 0) {  // 0050D72F jz 0x0050D743
        W32(c.eax, 0x7F5BA0u);  // 0050D731 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F1700u);  // 0050D737 mov dword ptr [eax+0x04], 0x4F1700
        W32(c.eax + 0x8u, c.esi);  // 0050D73E mov [eax+0x08], esi
        goto loc_0050D745;  // 0050D741 jmp 0x0050D745
    }
    c.eax = 0u;  // 0050D743 xor eax, eax
loc_0050D745:
    Push(c, 0x0u);  // 0050D745 push 0x00
    Push(c, c.eax);  // 0050D747 push eax
    Push(c, c.esi);  // 0050D748 push esi
    Push(c, 0x0u);  // 0050D749 push 0x00
    Push(c, 0x0u);  // 0050D74B push 0x00
    Push(c, 0x0u);  // 0050D74D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050D755);  // 0050D74F call [0x0092216C]
    Push(c, 0xCu);  // 0050D755 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050D75D);  // 0050D757 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0050D75D add esp, 0x1C
    if (c.eax != 0) {  // 0050D762 jz 0x0050D776
        W32(c.eax, 0x7F5BA0u);  // 0050D764 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F5DC0u);  // 0050D76A mov dword ptr [eax+0x04], 0x4F5DC0
        W32(c.eax + 0x8u, c.esi);  // 0050D771 mov [eax+0x08], esi
        goto loc_0050D778;  // 0050D774 jmp 0x0050D778
    }
    c.eax = 0u;  // 0050D776 xor eax, eax
loc_0050D778:
    Push(c, 0x0u);  // 0050D778 push 0x00
    Push(c, c.eax);  // 0050D77A push eax
    Push(c, c.esi);  // 0050D77B push esi
    Push(c, 0x0u);  // 0050D77C push 0x00
    Push(c, 0x0u);  // 0050D77E push 0x00
    Push(c, 0x0u);  // 0050D780 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050D788);  // 0050D782 call [0x0092216C]
    Push(c, 0xCu);  // 0050D788 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050D790);  // 0050D78A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0050D790 add esp, 0x1C
    if (c.eax != 0) {  // 0050D795 jz 0x0050D7A9
        W32(c.eax, 0x7F5BA0u);  // 0050D797 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F10D0u);  // 0050D79D mov dword ptr [eax+0x04], 0x4F10D0
        W32(c.eax + 0x8u, c.esi);  // 0050D7A4 mov [eax+0x08], esi
        goto loc_0050D7AB;  // 0050D7A7 jmp 0x0050D7AB
    }
    c.eax = 0u;  // 0050D7A9 xor eax, eax
loc_0050D7AB:
    Push(c, 0x0u);  // 0050D7AB push 0x00
    Push(c, c.eax);  // 0050D7AD push eax
    Push(c, c.esi);  // 0050D7AE push esi
    Push(c, 0x0u);  // 0050D7AF push 0x00
    Push(c, 0x0u);  // 0050D7B1 push 0x00
    Push(c, 0x0u);  // 0050D7B3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050D7BB);  // 0050D7B5 call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 0050D7BB mov edx, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 0050D7C1 add esp, 0x14
    c.ecx = c.esp;  // 0050D7C4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0050D7C6 mov [esp+0x1C], esp
    Push(c, 0x83208Cu);  // 0050D7CA push 0x83208C
    W32(c.edx + 0x8BCu, c.esi);  // 0050D7CF mov [edx+0x8BC], esi
    CallAt(c, 0x0011EB50, 0x0050D7DA);  // 0050D7D5 call 0x0011EB50
    Push(c, c.ecx);  // 0050D7DA push ecx
    c.eax = c.esp;  // 0050D7DB mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0050D7DD mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0050D7E1 mov [eax], esi
    CallAt(c, 0x00123470, 0x0050D7E8);  // 0050D7E3 call 0x00123470
    c.eax = c.esp + 0x14u;  // 0050D7E8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0050D7EC push eax
    Push(c, c.esi);  // 0050D7ED push esi
    CallAt(c, R32(0x92287Cu), 0x0050D7F4);  // 0050D7EE call [0x0092287C]
    Push(c, 0x0u);  // 0050D7F4 push 0x00
    CallAt(c, 0x0011E4F0, 0x0050D7FB);  // 0050D7F6 call 0x0011E4F0
    Push(c, c.esi);  // 0050D7FB push esi
    CallAt(c, R32(0x922880u), 0x0050D802);  // 0050D7FC call [0x00922880]
    Push(c, 0x40A00000u);  // 0050D802 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0050D80C);  // 0050D807 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0050D80C add esp, 0x1C
    Push(c, 0x838714u);  // 0050D80F push 0x838714
    c.ecx = c.esp + 0x18u;  // 0050D814 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0050D81D);  // 0050D818 call 0x0011EB50
    c.edi = c.eax;  // 0050D81D mov edi, eax
    Push(c, 0x801670u);  // 0050D81F push 0x801670
    c.ecx = c.esp + 0x1Cu;  // 0050D824 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0x6u);  // 0050D828 mov dword ptr [esp+0x58], 0x06
    CallAt(c, 0x0011EB50, 0x0050D835);  // 0050D830 call 0x0011EB50
    Push(c, c.edi);  // 0050D835 push edi
    Push(c, c.eax);  // 0050D836 push eax
    Push(c, c.ecx);  // 0050D837 push ecx
    c.eax = c.esp;  // 0050D838 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0050D83A mov [esp+0x1C], esp
    Push(c, 0x13F190u);  // 0050D83E push 0x13F190
    Push(c, 0x0u);  // 0050D843 push 0x00
    Push(c, 0x0u);  // 0050D845 push 0x00
    Push(c, 0x0u);  // 0050D847 push 0x00
    Push(c, 0x0u);  // 0050D849 push 0x00
    W8(c.esp + 0x74u, uint8_t(0x7u));  // 0050D84B mov byte ptr [esp+0x74], 0x07
    W32(c.eax, c.esi);  // 0050D850 mov [eax], esi
    CallAt(c, 0x0045AFF0, 0x0050D857);  // 0050D852 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 0050D857 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 0050D85A lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 0050D85E mov byte ptr [esp+0x54], 0x06
    CallAt(c, 0x0011D640, 0x0050D868);  // 0050D863 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0050D868 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 0050D86C mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0050D875);  // 0050D870 call 0x0011D640
    c.eax = 0x485DE552u;  // 0050D875 mov eax, 0x485DE552
    Push(c, c.eax);  // 0050D87A push eax
    Push(c, c.ecx);  // 0050D87B push ecx
    c.eax = c.esp;  // 0050D87C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0050D87E mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0050D882 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0050D889);  // 0050D884 call 0x0011E570
    Push(c, 0xCu);  // 0050D889 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050D891);  // 0050D88B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0050D891 add esp, 0x0C
    if (c.eax != 0) {  // 0050D896 jz 0x0050D8AA
        W32(c.eax, 0x7F5BA0u);  // 0050D898 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x502F30u);  // 0050D89E mov dword ptr [eax+0x04], 0x502F30
        W32(c.eax + 0x8u, c.esi);  // 0050D8A5 mov [eax+0x08], esi
        goto loc_0050D8AC;  // 0050D8A8 jmp 0x0050D8AC
    }
    c.eax = 0u;  // 0050D8AA xor eax, eax
loc_0050D8AC:
    Push(c, 0x0u);  // 0050D8AC push 0x00
    Push(c, c.eax);  // 0050D8AE push eax
    Push(c, c.esi);  // 0050D8AF push esi
    Push(c, 0x0u);  // 0050D8B0 push 0x00
    Push(c, 0x0u);  // 0050D8B2 push 0x00
    Push(c, 0x0u);  // 0050D8B4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050D8BC);  // 0050D8B6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x64u);  // 0050D8BC mov ecx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 0050D8C0 add esp, 0x18
    c.edi = Pop(c);  // 0050D8C3 pop edi
    c.esi = Pop(c);  // 0050D8C4 pop esi
    W32(c.fs_base, c.ecx);  // 0050D8C5 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0050D8CC pop ebp
    c.esp = c.esp + 0x4Cu;  // 0050D8CD add esp, 0x4C
    return Ret(c);  // 0050D8D0 ret
}

// BroLvl_kasserine_pass_Event9Stuarts_WaitLoop_50EB10 (0050EB10): the texts targetname, e9_stuart_start_, stuart, e9_stuart_poo, v_stuart_lean; calls ScriptString_FromText, ScrString_AppendInt, ScriptString_Release, Scr_Wait, ScrField_Slot_D6EAFAD9, ScriptString_SetText, DynArray_PushBack, DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; the script interface's 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x922928, 0x92216C, 0x922B94, 0x92287C, 0x922880; a loop; an SEH frame
void BroLvl_kasserine_pass_Event9Stuarts_WaitLoop_50EB10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0050EB10 push 0xFFFFFFFF
    Push(c, 0x347DD9u);  // 0050EB12 push 0x347DD9
    c.eax = R32(c.fs_base);  // 0050EB17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050EB1D push eax
    W32(c.fs_base, c.esp);  // 0050EB1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0050EB25 sub esp, 0x5C
    Push(c, c.ebx);  // 0050EB28 push ebx
    Push(c, c.ebp);  // 0050EB29 push ebp
    c.ebx = 0u;  // 0050EB2A xor ebx, ebx
    Push(c, c.esi);  // 0050EB2C push esi
    Push(c, c.edi);  // 0050EB2D push edi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0050EB2E mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(c.esp + 0x30u, c.ebx);  // 0050EB36 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0050EB3A mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0050EB3E mov [esp+0x38], ebx
    W32(c.esp + 0x74u, c.ebx);  // 0050EB42 mov [esp+0x74], ebx
    c.edi = 0u;  // 0050EB46 xor edi, edi
    c.ebp = 0x1679B0u;  // 0050EB48 mov ebp, 0x1679B0
    c.ecx = c.ecx;  // 0050EB4D lea ecx, [ecx]
loc_0050EB50:
    Push(c, 0x82DDA8u);  // 0050EB50 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0050EB55 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0050EB5E);  // 0050EB59 call 0x0011EB50
    Push(c, c.edi);  // 0050EB5E push edi
    c.eax = c.esp + 0x28u;  // 0050EB5F lea eax, [esp+0x28]
    Push(c, 0x801734u);  // 0050EB63 push 0x801734
    Push(c, c.eax);  // 0050EB68 push eax
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 0050EB69 mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0011A7D0, 0x0050EB76);  // 0050EB71 call 0x0011A7D0
    Push(c, c.ebx);  // 0050EB76 push ebx
    Push(c, c.ebx);  // 0050EB77 push ebx
    c.ecx = c.esp + 0x28u;  // 0050EB78 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0050EB7C push ecx
    Push(c, c.eax);  // 0050EB7D push eax
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 0050EB7E mov byte ptr [esp+0x90], 0x02
    CallAt(c, R32(0x9221D0u), 0x0050EB8C);  // 0050EB86 call [0x009221D0]
    c.esp = c.esp + 0x1Cu;  // 0050EB8C add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 0050EB8F lea ecx, [esp+0x24]
    W32(c.esp + 0x10u, c.eax);  // 0050EB93 mov [esp+0x10], eax
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 0050EB97 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D640, 0x0050EBA1);  // 0050EB9C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0050EBA1 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0050EBA5 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0050EBAE);  // 0050EBA9 call 0x0011D640
    Push(c, 0x800940u);  // 0050EBAE push 0x800940
    c.ecx = c.esp + 0x24u;  // 0050EBB3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0050EBBC);  // 0050EBB7 call 0x0011EB50
    Push(c, 0x801724u);  // 0050EBBC push 0x801724
    c.ecx = c.esp + 0x20u;  // 0050EBC1 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0050EBC5 mov byte ptr [esp+0x78], 0x03
    CallAt(c, 0x0011EB50, 0x0050EBCF);  // 0050EBCA call 0x0011EB50
    Push(c, 0x801714u);  // 0050EBCF push 0x801714
    c.ecx = c.esp + 0x1Cu;  // 0050EBD4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 0050EBD8 mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011EB50, 0x0050EBE2);  // 0050EBDD call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 0050EBE2 mov edx, [esp+0x10]
    Push(c, c.edx);  // 0050EBE6 push edx
    c.eax = c.esp + 0x58u;  // 0050EBE7 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0050EBEB push eax
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 0050EBEC mov byte ptr [esp+0x7C], 0x05
    CallAt(c, R32(0x922AF8u), 0x0050EBF7);  // 0050EBF1 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0050EBF7 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0050EBF9 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050EBFD mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 0050EC00 mov ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edx);  // 0050EC04 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0050EC08 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0050EC0B push ecx
    c.edx = c.esp + 0x6Cu;  // 0050EC0C lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0050EC10 push edx
    W32(c.esp + 0x54u, c.eax);  // 0050EC11 mov [esp+0x54], eax
    CallAt(c, R32(0x922AF0u), 0x0050EC1B);  // 0050EC15 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0050EC1B mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0050EC1D mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050EC21 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 0050EC24 mov ecx, [0x00921DBC]
    W32(c.esp + 0x5Cu, c.edx);  // 0050EC2A mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0050EC2E mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.eax);  // 0050EC31 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x844u);  // 0050EC35 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 0050EC3B push eax
    c.edx = c.esp + 0x50u;  // 0050EC3C lea edx, [esp+0x50]
    Push(c, c.edx);  // 0050EC40 push edx
    c.eax = c.esp + 0x60u;  // 0050EC41 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0050EC45 push eax
    c.ecx = c.esp + 0x3Cu;  // 0050EC46 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0050EC4A push ecx
    c.edx = c.esp + 0x3Cu;  // 0050EC4B lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0050EC4F push edx
    c.eax = c.esp + 0x3Cu;  // 0050EC50 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0050EC54 push eax
    CallAt(c, R32(0x9222FCu), 0x0050EC5B);  // 0050EC55 call [0x009222FC]
    c.esi = c.eax;  // 0050EC5B mov esi, eax
    c.esp = c.esp + 0x28u;  // 0050EC5D add esp, 0x28
    W32(c.esp + 0x28u, c.esi);  // 0050EC60 mov [esp+0x28], esi
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 0050EC64 mov byte ptr [esp+0x74], 0x04
    c.ecx = c.esp + 0x18u;  // 0050EC69 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x0050EC72);  // 0050EC6D call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0050EC72 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 0050EC76 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011D640, 0x0050EC80);  // 0050EC7B call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0050EC80 lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0050EC84 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0050EC8D);  // 0050EC88 call 0x0011D640
    Push(c, c.ebx);  // 0050EC8D push ebx
    CallAt(c, 0x0011E4F0, 0x0050EC93);  // 0050EC8E call 0x0011E4F0
    Push(c, 0xCu);  // 0050EC93 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050EC9B);  // 0050EC95 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0050EC9B add esp, 0x08
    if (c.eax != c.ebx) {  // 0050ECA0 jz 0x0050ECB0
        W32(c.eax, 0x7F5BA0u);  // 0050ECA2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0050ECA8 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0050ECAB mov [eax+0x08], esi
        goto loc_0050ECB2;  // 0050ECAE jmp 0x0050ECB2
    }
    c.eax = 0u;  // 0050ECB0 xor eax, eax
loc_0050ECB2:
    Push(c, c.ebx);  // 0050ECB2 push ebx
    Push(c, c.eax);  // 0050ECB3 push eax
    Push(c, c.esi);  // 0050ECB4 push esi
    Push(c, c.ebx);  // 0050ECB5 push ebx
    Push(c, c.ebx);  // 0050ECB6 push ebx
    Push(c, c.ebx);  // 0050ECB7 push ebx
    CallAt(c, R32(0x92216Cu), 0x0050ECBE);  // 0050ECB8 call [0x0092216C]
    Push(c, c.ebx);  // 0050ECBE push ebx
    CallAt(c, 0x0011E4F0, 0x0050ECC4);  // 0050ECBF call 0x0011E4F0
    Push(c, 0x5F5E100u);  // 0050ECC4 push 0x5F5E100
    Push(c, c.esi);  // 0050ECC9 push esi
    CallAt(c, R32(0x922B94u), 0x0050ECD0);  // 0050ECCA call [0x00922B94]
    c.esp = c.esp + 0x24u;  // 0050ECD0 add esp, 0x24
    Push(c, 0x801714u);  // 0050ECD3 push 0x801714
    Push(c, c.ecx);  // 0050ECD8 push ecx
    c.eax = c.esp;  // 0050ECD9 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0050ECDB mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0050ECDF mov [eax], esi
    CallAt(c, 0x0012CF80, 0x0050ECE6);  // 0050ECE1 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 0050ECE6 add esp, 0x04
    c.ecx = c.eax;  // 0050ECE9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0050ECF0);  // 0050ECEB call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0050ECF0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0050ECF4 push ecx
    Push(c, c.esi);  // 0050ECF5 push esi
    CallAt(c, R32(0x92287Cu), 0x0050ECFC);  // 0050ECF6 call [0x0092287C]
    Push(c, 0x3DCCCCCDu);  // 0050ECFC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0050ED06);  // 0050ED01 call 0x0011E4F0
    Push(c, c.esi);  // 0050ED06 push esi
    CallAt(c, R32(0x922880u), 0x0050ED0D);  // 0050ED07 call [0x00922880]
    c.esp = c.esp + 0x10u;  // 0050ED0D add esp, 0x10
    c.edx = c.esp + 0x28u;  // 0050ED10 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0050ED14 push edx
    c.ecx = c.esp + 0x34u;  // 0050ED15 lea ecx, [esp+0x34]
    CallAt(c, 0x00015B50, 0x0050ED1E);  // 0050ED19 call 0x00015B50
    Push(c, 0x41700000u);  // 0050ED1E push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0050ED28);  // 0050ED23 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0050ED28 add esp, 0x04
    c.edi = c.edi + 1u;  // 0050ED2B inc edi
    c.eax = 0u;  // 0050ED2C xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 0050ED31 setl al
    if (c.eax != c.ebx) goto loc_0050EB50;  // 0050ED36 jnz 0x0050EB50
    c.edx = R32(c.esp + 0x38u);  // 0050ED3C mov edx, [esp+0x38]
    c.eax = 0u;  // 0050ED40 xor eax, eax
    c.edi = 0u;  // 0050ED42 xor edi, edi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0050ED46 setnle al
    if (c.eax == c.ebx) goto loc_0050EDF5;  // 0050ED4B jz 0x0050EDF5
loc_0050ED51:
    if (c.edi < R32(c.esp + 0x38u)) {  // 0050ED55 jnb 0x0050ED60
        c.eax = R32(c.esp + 0x30u);  // 0050ED57 mov eax, [esp+0x30]
        c.eax = c.eax + c.edi * 4;  // 0050ED5B lea eax, [eax+edi*4]
        goto loc_0050ED78;  // 0050ED5E jmp 0x0050ED78
    }
    c.eax = c.edi + 0x1u;  // 0050ED60 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0050ED63 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0050ED66 push ecx
    Push(c, c.eax);  // 0050ED67 push eax
    c.ecx = c.esp + 0x38u;  // 0050ED68 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0050ED71);  // 0050ED6C call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 0050ED71 mov edx, [esp+0x30]
    c.eax = c.edx + c.edi * 4;  // 0050ED75 lea eax, [edx+edi*4]
loc_0050ED78:
    c.ebp = R32(c.eax);  // 0050ED78 mov ebp, [eax]
    c.eax = R32(0x921DBCu);  // 0050ED7A mov eax, [0x00921DBC]
    c.eax = c.eax + 0x89Cu;  // 0050ED7F add eax, 0x89C
    Push(c, 0x18u);  // 0050ED84 push 0x18
    W32(c.esp + 0x2Cu, c.eax);  // 0050ED86 mov [esp+0x2C], eax
    CallAt(c, R32(0x922928u), 0x0050ED90);  // 0050ED8A call [0x00922928]
    c.esi = c.eax;  // 0050ED90 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050ED92 add esp, 0x04
    W32(c.esp + 0x2Cu, c.esi);  // 0050ED95 mov [esp+0x2C], esi
    if (c.esi != c.ebx) {  // 0050ED9B jz 0x0050EDC9
        c.edx = R32(c.esp + 0x28u);  // 0050ED9D mov edx, [esp+0x28]
        W32(c.esi, 0x7F9A78u);  // 0050EDA1 mov dword ptr [esi], 0x7F9A78
        W32(c.esi + 0x4u, 0x50DA70u);  // 0050EDA7 mov dword ptr [esi+0x04], 0x50DA70
        c.ecx = c.esi + 0xCu;  // 0050EDAE lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.ebp);  // 0050EDB1 mov [esi+0x08], ebp
        Push(c, c.edx);  // 0050EDB4 push edx
        W8(c.esp + 0x78u, uint8_t(0x7u));  // 0050EDB5 mov byte ptr [esp+0x78], 0x07
        W32(c.ecx, c.ebx);  // 0050EDBA mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 0050EDBC mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 0050EDBF mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x0050EDC7);  // 0050EDC2 call 0x0045C270
        goto loc_0050EDCB;  // 0050EDC7 jmp 0x0050EDCB
    }
    c.esi = 0u;  // 0050EDC9 xor esi, esi
loc_0050EDCB:
    Push(c, c.ebx);  // 0050EDCB push ebx
    Push(c, c.esi);  // 0050EDCC push esi
    Push(c, c.ebp);  // 0050EDCD push ebp
    Push(c, c.ebx);  // 0050EDCE push ebx
    Push(c, c.ebx);  // 0050EDCF push ebx
    Push(c, c.ebx);  // 0050EDD0 push ebx
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0050EDD1 mov byte ptr [esp+0x8C], bl
    CallAt(c, R32(0x92216Cu), 0x0050EDDE);  // 0050EDD8 call [0x0092216C]
    c.edx = R32(c.esp + 0x50u);  // 0050EDDE mov edx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 0050EDE2 add esp, 0x18
    c.edi = c.edi + 1u;  // 0050EDE5 inc edi
    c.eax = 0u;  // 0050EDE6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 0050EDEA setl al
    if (c.eax != c.ebx) goto loc_0050ED51;  // 0050EDEF jnz 0x0050ED51
loc_0050EDF5:
    c.esi = R32(0x921DBCu);  // 0050EDF5 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x8A4u);  // 0050EDFB mov eax, [esi+0x8A4]
    c.ecx = 0u;  // 0050EE01 xor ecx, ecx
    c.edi = 0u;  // 0050EE03 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0050EE07 setnle cl
    c.eax = c.ecx;  // 0050EE0A mov eax, ecx
    if (c.eax == c.ebx) goto loc_0050EEBE;  // 0050EE0E jz 0x0050EEBE
    goto loc_0050EE20;  // 0050EE14 jmp 0x0050EE20
loc_0050EE20:
    c.eax = R32(c.esi + 0x8A4u);  // 0050EE20 mov eax, [esi+0x8A4]
    c.esi = c.esi + 0x89Cu;  // 0050EE26 add esi, 0x89C
    if (c.edi >= c.eax) {  // 0050EE2E jb 0x0050EE3F
        c.eax = c.edi + 0x1u;  // 0050EE30 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 0050EE33 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0050EE36 push ecx
        Push(c, c.eax);  // 0050EE37 push eax
        c.ecx = c.esi;  // 0050EE38 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050EE3F);  // 0050EE3A call 0x00015A90
    }
    c.edx = R32(c.esi);  // 0050EE3F mov edx, [esi]
    c.ebp = R32(c.edx + c.edi * 4);  // 0050EE41 mov ebp, [edx+edi*4]
    c.eax = c.edx + c.edi * 4;  // 0050EE44 lea eax, [edx+edi*4]
    Push(c, 0x18u);  // 0050EE47 push 0x18
    CallAt(c, R32(0x922928u), 0x0050EE4F);  // 0050EE49 call [0x00922928]
    c.esi = c.eax;  // 0050EE4F mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050EE51 add esp, 0x04
    W32(c.esp + 0x2Cu, c.esi);  // 0050EE54 mov [esp+0x2C], esi
    if (c.esi != c.ebx) {  // 0050EE5A jz 0x0050EE88
        W32(c.esi, 0x7F9A78u);  // 0050EE5C mov dword ptr [esi], 0x7F9A78
        W32(c.esi + 0x4u, 0x50DA70u);  // 0050EE62 mov dword ptr [esi+0x04], 0x50DA70
        c.ecx = c.esi + 0xCu;  // 0050EE69 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.ebp);  // 0050EE6C mov [esi+0x08], ebp
        c.eax = c.esp + 0x30u;  // 0050EE6F lea eax, [esp+0x30]
        Push(c, c.eax);  // 0050EE73 push eax
        W8(c.esp + 0x78u, uint8_t(0x9u));  // 0050EE74 mov byte ptr [esp+0x78], 0x09
        W32(c.ecx, c.ebx);  // 0050EE79 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 0050EE7B mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 0050EE7E mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x0050EE86);  // 0050EE81 call 0x0045C270
        goto loc_0050EE8A;  // 0050EE86 jmp 0x0050EE8A
    }
    c.esi = 0u;  // 0050EE88 xor esi, esi
loc_0050EE8A:
    Push(c, c.ebx);  // 0050EE8A push ebx
    Push(c, c.esi);  // 0050EE8B push esi
    Push(c, c.ebp);  // 0050EE8C push ebp
    Push(c, c.ebx);  // 0050EE8D push ebx
    Push(c, c.ebx);  // 0050EE8E push ebx
    Push(c, c.ebx);  // 0050EE8F push ebx
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0050EE90 mov byte ptr [esp+0x8C], bl
    CallAt(c, R32(0x92216Cu), 0x0050EE9D);  // 0050EE97 call [0x0092216C]
    c.esi = R32(0x921DBCu);  // 0050EE9D mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x8A4u);  // 0050EEA3 mov eax, [esi+0x8A4]
    c.esp = c.esp + 0x18u;  // 0050EEA9 add esp, 0x18
    c.ecx = 0u;  // 0050EEAC xor ecx, ecx
    c.edi = c.edi + 1u;  // 0050EEAE inc edi
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 0050EEB1 setl cl
    c.eax = c.ecx;  // 0050EEB4 mov eax, ecx
    if (c.eax != c.ebx) goto loc_0050EE20;  // 0050EEB8 jnz 0x0050EE20
loc_0050EEBE:
    c.eax = R32(c.esp + 0x30u);  // 0050EEBE mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0050EEC4 mov dword ptr [esp+0x74], 0xFFFFFFFF
    if (ua != ub) {  // 0050EECC jz 0x0050EED7
        Push(c, c.eax);  // 0050EECE push eax
        CallAt(c, 0x002F5E10, 0x0050EED4);  // 0050EECF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050EED4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 0050EED7 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 0050EEDB pop edi
    c.esi = Pop(c);  // 0050EEDC pop esi
    c.ebp = Pop(c);  // 0050EEDD pop ebp
    W32(c.fs_base, c.ecx);  // 0050EEDE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050EEE5 pop ebx
    c.esp = c.esp + 0x68u;  // 0050EEE6 add esp, 0x68
    return Ret(c);  // 0050EEE9 ret
}

// BroLvl_kasserine_pass_Event9Mortars_WaitTill_511160 (00511160): the texts artillery_dirt, e9_mortars, e9_start_drones, e9_german_drones_a, event9_german_drones; calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_WaitTill, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_StartThread_ent_str_PROLOGUE, Scr_Free; the script interface's 0x9221C4; an SEH frame
void BroLvl_kasserine_pass_Event9Mortars_WaitTill_511160(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00511160 push 0xFFFFFFFF
    Push(c, 0x348016u);  // 00511162 push 0x348016
    c.eax = R32(c.fs_base);  // 00511167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051116D push eax
    W32(c.fs_base, c.esp);  // 0051116E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00511175 sub esp, 0x40
    Push(c, c.ebx);  // 00511178 push ebx
    Push(c, c.esi);  // 00511179 push esi
    Push(c, c.edi);  // 0051117A push edi
    c.edi = R32(0x921DBCu);  // 0051117B mov edi, [0x00921DBC]
    c.eax = c.esp + 0x14u;  // 00511181 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00511185 push eax
    c.ecx = c.esp + 0x20u;  // 00511186 lea ecx, [esp+0x20]
    c.edi = c.edi + 0x2E8u;  // 0051118A add edi, 0x2E8
    Push(c, c.ecx);  // 00511190 push ecx
    c.esi = 0xD4F7F8B4u;  // 00511191 mov esi, 0xD4F7F8B4
    c.ecx = c.edi;  // 00511196 mov ecx, edi
    W32(c.esp + 0x1Cu, c.esi);  // 00511198 mov [esp+0x1C], esi
    CallAt(c, 0x0045E6D0, 0x005111A1);  // 0051119C call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005111A1 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 005111A4 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 005111AA jnz 0x005111CD
        c.edx = R32(0x922EC0u);  // 005111AC mov edx, [0x00922EC0]
        c.eax = c.esp + 0x2Cu;  // 005111B2 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 005111B6 push eax
        c.ecx = c.esp + 0x24u;  // 005111B7 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 005111BB push ecx
        c.ecx = c.edi;  // 005111BC mov ecx, edi
        W32(c.esp + 0x34u, c.esi);  // 005111BE mov [esp+0x34], esi
        W32(c.esp + 0x38u, c.edx);  // 005111C2 mov [esp+0x38], edx
        CallAt(c, 0x004608A0, 0x005111CB);  // 005111C6 call 0x004608A0
        c.eax = R32(c.eax);  // 005111CB mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 005111CD mov dword ptr [eax+0x0C], 0x02
    c.edi = R32(0x921DBCu);  // 005111D4 mov edi, [0x00921DBC]
    c.edx = c.esp + 0x1Cu;  // 005111DA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005111DE push edx
    c.eax = c.esp + 0x18u;  // 005111DF lea eax, [esp+0x18]
    c.edi = c.edi + 0x208u;  // 005111E3 add edi, 0x208
    Push(c, c.eax);  // 005111E9 push eax
    c.ecx = c.edi;  // 005111EA mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 005111EC mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x005111F5);  // 005111F0 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005111F5 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 005111F8 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 005111FE jnz 0x00511221
        c.ecx = R32(0x922EC0u);  // 00511200 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x2Cu;  // 00511206 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0051120A push edx
        c.eax = c.esp + 0x24u;  // 0051120B lea eax, [esp+0x24]
        W32(c.esp + 0x34u, c.ecx);  // 0051120F mov [esp+0x34], ecx
        Push(c, c.eax);  // 00511213 push eax
        c.ecx = c.edi;  // 00511214 mov ecx, edi
        W32(c.esp + 0x34u, c.esi);  // 00511216 mov [esp+0x34], esi
        CallAt(c, 0x004608A0, 0x0051121F);  // 0051121A call 0x004608A0
        c.eax = R32(c.eax);  // 0051121F mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x4u);  // 00511221 mov dword ptr [eax+0x0C], 0x04
    c.edi = R32(0x921DBCu);  // 00511228 mov edi, [0x00921DBC]
    c.ecx = c.esp + 0x1Cu;  // 0051122E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00511232 push ecx
    c.edx = c.esp + 0x18u;  // 00511233 lea edx, [esp+0x18]
    c.edi = c.edi + 0x71Cu;  // 00511237 add edi, 0x71C
    Push(c, c.edx);  // 0051123D push edx
    c.ecx = c.edi;  // 0051123E mov ecx, edi
    W32(c.esp + 0x24u, c.esi);  // 00511240 mov [esp+0x24], esi
    CallAt(c, 0x0045E6D0, 0x00511249);  // 00511244 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00511249 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0051124C mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00511252 jnz 0x00511274
        c.eax = R32(0x922EC0u);  // 00511254 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x2Cu;  // 00511259 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0051125D push ecx
        c.edx = c.esp + 0x24u;  // 0051125E lea edx, [esp+0x24]
        Push(c, c.edx);  // 00511262 push edx
        c.ecx = c.edi;  // 00511263 mov ecx, edi
        W32(c.esp + 0x34u, c.esi);  // 00511265 mov [esp+0x34], esi
        W32(c.esp + 0x38u, c.eax);  // 00511269 mov [esp+0x38], eax
        CallAt(c, 0x004608A0, 0x00511272);  // 0051126D call 0x004608A0
        c.eax = R32(c.eax);  // 00511272 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 00511274 mov dword ptr [eax+0x0C], 0x05
    c.ecx = R32(0x921DBCu);  // 0051127B mov ecx, [0x00921DBC]
    Push(c, 0x7F7C7Cu);  // 00511281 push 0x7F7C7C
    c.eax = c.esp + 0x20u;  // 00511286 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0051128A push eax
    c.ecx = c.ecx + 0x488u;  // 0051128B add ecx, 0x488
    W32(c.esp + 0x24u, c.esi);  // 00511291 mov [esp+0x24], esi
    CallAt(c, 0x00461120, 0x0051129A);  // 00511295 call 0x00461120
    c.ecx = c.eax;  // 0051129A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005112A1);  // 0051129C call 0x0011DD20
    c.ebx = 0u;  // 005112A1 xor ebx, ebx
    W32(c.esp + 0x40u, c.ebx);  // 005112A3 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 005112A7 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 005112AB mov [esp+0x48], ebx
    Push(c, 0x80184Cu);  // 005112AF push 0x80184C
    c.ecx = c.esp + 0x18u;  // 005112B4 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 005112B8 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x005112C1);  // 005112BC call 0x0011EB50
    Push(c, c.ebx);  // 005112C1 push ebx
    c.ecx = c.esp + 0x44u;  // 005112C2 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005112C6 push ecx
    c.eax = 0xD786B4Cu;  // 005112C7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005112CC push eax
    c.edx = c.esp + 0x20u;  // 005112CD lea edx, [esp+0x20]
    Push(c, c.edx);  // 005112D1 push edx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005112D2 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011F5D0, 0x005112DC);  // 005112D7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005112DC add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005112DF lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005112E3 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005112EC);  // 005112E7 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 005112EC mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 005112F3 jz 0x005112FA
        c.ecx = c.eax + 0x4u;  // 005112F5 lea ecx, [eax+0x04]
        goto loc_005112FC;  // 005112F8 jmp 0x005112FC
    }
    c.ecx = 0u;  // 005112FA xor ecx, ecx
loc_005112FC:
    c.eax = c.esp + 0x1Cu;  // 005112FC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00511300 push eax
    c.edx = c.esp + 0x18u;  // 00511301 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00511305 push edx
    c.eax = c.esp + 0x48u;  // 00511306 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0051130A push eax
    Push(c, c.ecx);  // 0051130B push ecx
    c.ecx = R32(c.ecx);  // 0051130C mov ecx, [ecx]
    c.eax = c.esp;  // 0051130E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00511310 mov [esp+0x30], esp
    Push(c, 0x170A90u);  // 00511314 push 0x170A90
    Push(c, c.ebx);  // 00511319 push ebx
    Push(c, c.ebx);  // 0051131A push ebx
    Push(c, c.ebx);  // 0051131B push ebx
    Push(c, c.ebx);  // 0051131C push ebx
    W32(c.esp + 0x40u, c.esi);  // 0051131D mov [esp+0x40], esi
    W32(c.esp + 0x38u, 0xA2A7881Cu);  // 00511321 mov dword ptr [esp+0x38], 0xA2A7881C
    W32(c.eax, c.ecx);  // 00511329 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00511330);  // 0051132B call 0x0045DEF0
    c.esp = c.esp + 0x24u;  // 00511330 add esp, 0x24
    Push(c, 0x80183Cu);  // 00511333 push 0x80183C
    c.ecx = c.esp + 0x18u;  // 00511338 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00511341);  // 0051133C call 0x0011EB50
    Push(c, c.ebx);  // 00511341 push ebx
    Push(c, c.ebx);  // 00511342 push ebx
    Push(c, c.ebx);  // 00511343 push ebx
    c.edx = c.esp + 0x20u;  // 00511344 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00511348 push 0xD786B4C
    Push(c, c.edx);  // 0051134D push edx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 0051134E mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x00511359);  // 00511353 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00511359 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0051135C lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00511360 mov esi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00511362 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0051136B);  // 00511366 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0051136B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00511370 push eax
    Push(c, c.ecx);  // 00511371 push ecx
    c.eax = c.esp;  // 00511372 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00511374 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00511378 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051137F);  // 0051137A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051137F add esp, 0x08
    Push(c, 0x801828u);  // 00511382 push 0x801828
    c.ecx = c.esp + 0x14u;  // 00511387 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00511390);  // 0051138B call 0x0011EB50
    Push(c, 0x801810u);  // 00511390 push 0x801810
    c.ecx = c.esp + 0x1Cu;  // 00511395 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00511399 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x005113A3);  // 0051139E call 0x0011EB50
    Push(c, 0x80184Cu);  // 005113A3 push 0x80184C
    c.ecx = c.esp + 0x2Cu;  // 005113A8 lea ecx, [esp+0x2C]
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 005113AC mov byte ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EB50, 0x005113B6);  // 005113B1 call 0x0011EB50
    c.esi = 0xA2A7881Cu;  // 005113B6 mov esi, 0xA2A7881C
    W32(c.esp + 0x34u, c.ebx);  // 005113BB mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 005113BF mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 005113C3 mov [esp+0x3C], ebx
    Push(c, c.ebx);  // 005113C7 push ebx
    c.ecx = c.esp + 0x38u;  // 005113C8 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005113CC push ecx
    c.eax = 0xD786B4Cu;  // 005113CD mov eax, 0xD786B4C
    Push(c, c.eax);  // 005113D2 push eax
    c.edx = c.esp + 0x1Cu;  // 005113D3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005113D7 push edx
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 005113D8 mov byte ptr [esp+0x64], 0x06
    CallAt(c, 0x0011F5D0, 0x005113E2);  // 005113DD call 0x0011F5D0
    c.eax = R32(0x921DBCu);  // 005113E2 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 005113E7 add esp, 0x10
    if (c.eax != c.ebx) {  // 005113EC jz 0x005113F3
        c.ecx = c.eax + 0x4u;  // 005113EE lea ecx, [eax+0x04]
        goto loc_005113F5;  // 005113F1 jmp 0x005113F5
    }
    c.ecx = 0u;  // 005113F3 xor ecx, ecx
loc_005113F5:
    LoadSS(c, 0, R32(0x83EEF8u));  // 005113F5 movss xmm0, dword ptr [0x0083EEF8]
    c.eax = c.esp + 0xFu;  // 005113FD lea eax, [esp+0x0F]
    Push(c, c.eax);  // 00511401 push eax
    c.edx = c.esp + 0x20u;  // 00511402 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00511406 push edx
    c.eax = c.esp + 0x1Cu;  // 00511407 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0051140B push eax
    c.edx = c.esp + 0x2Cu;  // 0051140C lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00511410 push edx
    c.eax = c.esp + 0x28u;  // 00511411 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00511415 push eax
    c.edx = c.esp + 0x48u;  // 00511416 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0051141A push edx
    Push(c, c.ecx);  // 0051141B push ecx
    c.ecx = R32(c.ecx);  // 0051141C mov ecx, [ecx]
    c.eax = c.esp;  // 0051141E mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00511420 mov [esp+0x48], esp
    Push(c, 0x173710u);  // 00511424 push 0x173710
    Push(c, c.ebx);  // 00511429 push ebx
    Push(c, c.ebx);  // 0051142A push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0051142B movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00511431 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 00511439 push ebx
    Push(c, c.ebx);  // 0051143A push ebx
    W8(c.esp + 0x3Fu, uint8_t((c.ebx & 0xFF)));  // 0051143B mov byte ptr [esp+0x3F], bl
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0051143F movss [esp+0x44], xmm0
    W32(c.esp + 0x50u, c.ebx);  // 00511445 mov [esp+0x50], ebx
    W32(c.eax, c.ecx);  // 00511449 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00511450);  // 0051144B call 0x0045DDC0
    c.eax = R32(0x921DBCu);  // 00511450 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x30u;  // 00511455 add esp, 0x30
    if (c.eax != c.ebx) {  // 0051145A jz 0x00511461
        c.ecx = c.eax + 0x4u;  // 0051145C lea ecx, [eax+0x04]
        goto loc_00511463;  // 0051145F jmp 0x00511463
    }
    c.ecx = 0u;  // 00511461 xor ecx, ecx
loc_00511463:
    c.edx = R32(c.ecx);  // 00511463 mov edx, [ecx]
    Push(c, c.esi);  // 00511465 push esi
    Push(c, c.ecx);  // 00511466 push ecx
    c.eax = c.esp;  // 00511467 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00511469 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0051146D mov [eax], edx
    CallAt(c, 0x0011E570, 0x00511474);  // 0051146F call 0x0011E570
    c.eax = R32(0x921DBCu);  // 00511474 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00511479 add esp, 0x08
    if (c.eax != c.ebx) {  // 0051147E jz 0x00511485
        c.ecx = c.eax + 0x4u;  // 00511480 lea ecx, [eax+0x04]
        goto loc_00511487;  // 00511483 jmp 0x00511487
    }
    c.ecx = 0u;  // 00511485 xor ecx, ecx
loc_00511487:
    c.eax = c.esp + 0x10u;  // 00511487 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0051148B push eax
    Push(c, c.ecx);  // 0051148C push ecx
    c.ecx = R32(c.ecx);  // 0051148D mov ecx, [ecx]
    c.eax = c.esp;  // 0051148F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00511491 mov [esp+0x34], esp
    Push(c, 0x135ED0u);  // 00511495 push 0x135ED0
    Push(c, c.ebx);  // 0051149A push ebx
    Push(c, c.ebx);  // 0051149B push ebx
    Push(c, c.ebx);  // 0051149C push ebx
    Push(c, c.ebx);  // 0051149D push ebx
    W32(c.eax, c.ecx);  // 0051149E mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x005114A5);  // 005114A0 call 0x0045A7C0
    c.eax = R32(c.esp + 0x50u);  // 005114A5 mov eax, [esp+0x50]
    c.esp = c.esp + 0x1Cu;  // 005114A9 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 005114AE mov byte ptr [esp+0x54], 0x05
    if (ua != ub) {  // 005114B3 jz 0x005114BE
        Push(c, c.eax);  // 005114B5 push eax
        CallAt(c, 0x002F5E10, 0x005114BB);  // 005114B6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005114BB add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 005114BE lea ecx, [esp+0x28]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 005114C2 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x005114CC);  // 005114C7 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005114CC lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005114D0 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x005114DA);  // 005114D5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005114DA lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005114DE mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005114E7);  // 005114E2 call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 005114E7 mov eax, [esp+0x40]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005114ED mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 005114F5 jz 0x00511500
        Push(c, c.eax);  // 005114F7 push eax
        CallAt(c, 0x002F5E10, 0x005114FD);  // 005114F8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005114FD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00511500 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00511504 pop edi
    c.esi = Pop(c);  // 00511505 pop esi
    W32(c.fs_base, c.ecx);  // 00511506 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051150D pop ebx
    c.esp = c.esp + 0x4Cu;  // 0051150E add esp, 0x4C
    return Ret(c);  // 00511511 ret
}

// BroLvl_kasserine_pass_Event9Mortars_WaitOnObject_511520 (00511520): a piece of BroLvl_kasserine_pass_Event9Mortars (+0x3C0); the texts e1_passenger_outofjeep, targetname, e3_hawkins_talknode, e3_denley_talknode; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922B20, 0x9227F4, 0x92249C, 0x9221CC, 0x922AC0, 0x922AB8, 0x9226F8, 0x922688, 0x922E0C; an SEH frame
void BroLvl_kasserine_pass_Event9Mortars_WaitOnObject_511520(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00511520 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00511526 push 0xFFFFFFFF
    Push(c, 0x348048u);  // 00511528 push 0x348048
    Push(c, c.eax);  // 0051152D push eax
    c.eax = R32(0x921DBCu);  // 0051152E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00511533 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0051153A sub esp, 0x3C
    if (c.eax != 0) {  // 0051153F jz 0x00511546
        c.eax = c.eax + 0x4u;  // 00511541 add eax, 0x04
        goto loc_00511548;  // 00511544 jmp 0x00511548
    }
    c.eax = 0u;  // 00511546 xor eax, eax
loc_00511548:
    Push(c, c.esi);  // 00511548 push esi
    c.esi = R32(c.eax);  // 00511549 mov esi, [eax]
    Push(c, 0xCu);  // 0051154B push 0x0C
    CallAt(c, R32(0x922928u), 0x00511553);  // 0051154D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00511553 add esp, 0x04
    if (c.eax != 0) {  // 00511558 jz 0x0051156C
        W32(c.eax, 0x7F5BA0u);  // 0051155A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F3EB0u);  // 00511560 mov dword ptr [eax+0x04], 0x4F3EB0
        W32(c.eax + 0x8u, c.esi);  // 00511567 mov [eax+0x08], esi
        goto loc_0051156E;  // 0051156A jmp 0x0051156E
    }
    c.eax = 0u;  // 0051156C xor eax, eax
loc_0051156E:
    Push(c, 0x0u);  // 0051156E push 0x00
    Push(c, c.eax);  // 00511570 push eax
    Push(c, c.esi);  // 00511571 push esi
    Push(c, 0x0u);  // 00511572 push 0x00
    Push(c, 0x0u);  // 00511574 push 0x00
    Push(c, 0x0u);  // 00511576 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051157E);  // 00511578 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0051157E add esp, 0x18
    Push(c, 0x7FF800u);  // 00511581 push 0x7FF800
    c.ecx = c.esp + 0xCu;  // 00511586 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0051158F);  // 0051158A call 0x0011EB50
    Push(c, 0x0u);  // 0051158F push 0x00
    Push(c, 0x0u);  // 00511591 push 0x00
    Push(c, 0x0u);  // 00511593 push 0x00
    c.eax = c.esp + 0x14u;  // 00511595 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00511599 push 0xD786B4C
    Push(c, c.eax);  // 0051159E push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 0051159F mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005115AD);  // 005115A7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005115AD add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005115B0 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005115B4 mov esi, eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 005115B6 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005115C3);  // 005115BE call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005115C3 lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 005115C7 push esi
    Push(c, c.ecx);  // 005115C8 push ecx
    CallAt(c, R32(0x922B20u), 0x005115CF);  // 005115C9 call [0x00922B20]
    c.edx = R32(c.eax);  // 005115CF mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 005115D1 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 005115D5 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 005115D8 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005115DC mov edx, [eax+0x08]
    c.ecx = R32(0x921DD0u);  // 005115DF mov ecx, [0x00921DD0]
    c.eax = c.esp + 0x18u;  // 005115E5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005115E9 push eax
    Push(c, c.ecx);  // 005115EA push ecx
    W32(c.esp + 0x28u, c.edx);  // 005115EB mov [esp+0x28], edx
    CallAt(c, R32(0x9227F4u), 0x005115F5);  // 005115EF call [0x009227F4]
    c.edx = c.esp + 0x2Cu;  // 005115F5 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 005115F9 push esi
    Push(c, c.edx);  // 005115FA push edx
    CallAt(c, R32(0x922B20u), 0x00511601);  // 005115FB call [0x00922B20]
    c.ecx = R32(c.eax);  // 00511601 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00511603 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00511606 mov eax, [eax+0x08]
    Push(c, c.eax);  // 00511609 push eax
    Push(c, c.edx);  // 0051160A push edx
    Push(c, c.ecx);  // 0051160B push ecx
    CallAt(c, R32(0x92249Cu), 0x00511612);  // 0051160C call [0x0092249C]
    Push(c, c.eax);  // 00511612 push eax
    CallAt(c, 0x0011E780, 0x00511618);  // 00511613 call 0x0011E780
    c.esp = c.esp + 0x28u;  // 00511618 add esp, 0x28
    Push(c, 0x82DDA8u);  // 0051161B push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00511620 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, 0x0u);  // 00511624 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011EB50, 0x00511631);  // 0051162C call 0x0011EB50
    Push(c, 0x80186Cu);  // 00511631 push 0x80186C
    c.ecx = c.esp + 0xCu;  // 00511636 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0x1u);  // 0051163A mov dword ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x00511647);  // 00511642 call 0x0011EB50
    Push(c, 0x0u);  // 00511647 push 0x00
    Push(c, 0x0u);  // 00511649 push 0x00
    c.eax = c.esp + 0x14u;  // 0051164B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051164F push eax
    c.ecx = c.esp + 0x14u;  // 00511650 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00511654 push ecx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 00511655 mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221CCu), 0x00511660);  // 0051165A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00511660 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00511666 jnz 0x0051166A
        c.eax = 0u;  // 00511668 xor eax, eax
    }
    c.ecx = c.esp + 0x8u;  // 0051166A lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, c.eax);  // 0051166E mov [esp+0x04], eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00511672 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0051167C);  // 00511677 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0051167C lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00511680 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051168D);  // 00511688 call 0x0011D640
    c.edx = R32(c.esp + 0x4u);  // 0051168D mov edx, [esp+0x04]
    Push(c, c.edx);  // 00511691 push edx
    c.eax = c.esp + 0x2Cu;  // 00511692 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00511696 push eax
    CallAt(c, R32(0x922AC0u), 0x0051169D);  // 00511697 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0051169D mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0051169F mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 005116A3 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0xCu);  // 005116A6 mov ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 005116AA mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 005116AE mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005116B1 push ecx
    c.edx = c.esp + 0x40u;  // 005116B2 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005116B6 push edx
    W32(c.esp + 0x28u, c.eax);  // 005116B7 mov [esp+0x28], eax
    CallAt(c, R32(0x922AB8u), 0x005116C1);  // 005116BB call [0x00922AB8]
    c.ecx = R32(c.eax);  // 005116C1 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 005116C3 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005116C7 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 005116CA mov ecx, [0x00921DBC]
    W32(c.esp + 0x30u, c.edx);  // 005116D0 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 005116D4 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 005116D7 push 0x01
    W32(c.esp + 0x38u, c.eax);  // 005116D9 mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x880u);  // 005116DD mov eax, [ecx+0x880]
    c.edx = c.esp + 0x24u;  // 005116E3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005116E7 push edx
    c.ecx = c.esp + 0x34u;  // 005116E8 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005116EC push ecx
    Push(c, c.eax);  // 005116ED push eax
    CallAt(c, R32(0x9226F8u), 0x005116F4);  // 005116EE call [0x009226F8]
    c.edx = R32(0x921DBCu);  // 005116F4 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 005116FA mov eax, [edx+0x880]
    c.ecx = c.esp + 0x24u;  // 00511700 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00511704 push ecx
    Push(c, c.eax);  // 00511705 push eax
    CallAt(c, R32(0x922688u), 0x0051170C);  // 00511706 call [0x00922688]
    c.esp = c.esp + 0x28u;  // 0051170C add esp, 0x28
    Push(c, 0x82DDA8u);  // 0051170F push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00511714 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0051171D);  // 00511718 call 0x0011EB50
    Push(c, 0x801858u);  // 0051171D push 0x801858
    c.ecx = c.esp + 0x10u;  // 00511722 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0x3u);  // 00511726 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011EB50, 0x00511733);  // 0051172E call 0x0011EB50
    Push(c, 0x0u);  // 00511733 push 0x00
    Push(c, 0x0u);  // 00511735 push 0x00
    c.edx = c.esp + 0x10u;  // 00511737 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0051173B push edx
    c.eax = c.esp + 0x18u;  // 0051173C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00511740 push eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 00511741 mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221CCu), 0x0051174C);  // 00511746 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0051174C add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00511752 jnz 0x00511756
        c.eax = 0u;  // 00511754 xor eax, eax
    }
    c.ecx = c.esp + 0xCu;  // 00511756 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4u, c.eax);  // 0051175A mov [esp+0x04], eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0051175E mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D640, 0x00511768);  // 00511763 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00511768 lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0051176C mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00511779);  // 00511774 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00511779 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0051177D push ecx
    c.edx = c.esp + 0x38u;  // 0051177E lea edx, [esp+0x38]
    Push(c, c.edx);  // 00511782 push edx
    CallAt(c, R32(0x922AC0u), 0x00511789);  // 00511783 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00511789 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0051178B mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051178F mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0xCu);  // 00511792 mov ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 00511796 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0051179A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0051179D push ecx
    c.edx = c.esp + 0x34u;  // 0051179E lea edx, [esp+0x34]
    Push(c, c.edx);  // 005117A2 push edx
    W32(c.esp + 0x34u, c.eax);  // 005117A3 mov [esp+0x34], eax
    CallAt(c, R32(0x922AB8u), 0x005117AD);  // 005117A7 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 005117AD mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 005117AF mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 005117B3 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 005117B6 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 005117BA mov eax, [eax+0x08]
    Push(c, 0x1u);  // 005117BD push 0x01
    W32(c.esp + 0x2Cu, c.eax);  // 005117BF mov [esp+0x2C], eax
    c.eax = R32(0x921DBCu);  // 005117C3 mov eax, [0x00921DBC]
    c.ecx = c.esp + 0x30u;  // 005117C8 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005117CC push ecx
    c.ecx = R32(c.eax + 0x974u);  // 005117CD mov ecx, [eax+0x974]
    c.edx = c.esp + 0x28u;  // 005117D3 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005117D7 push edx
    Push(c, c.ecx);  // 005117D8 push ecx
    CallAt(c, R32(0x9226F8u), 0x005117DF);  // 005117D9 call [0x009226F8]
    c.eax = R32(0x921DBCu);  // 005117DF mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 005117E4 mov ecx, [eax+0x974]
    c.edx = c.esp + 0x24u;  // 005117EA lea edx, [esp+0x24]
    Push(c, c.edx);  // 005117EE push edx
    Push(c, c.ecx);  // 005117EF push ecx
    CallAt(c, R32(0x922688u), 0x005117F6);  // 005117F0 call [0x00922688]
    c.eax = R32(0x921DBCu);  // 005117F6 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x28u;  // 005117FB add esp, 0x28
    if (c.eax != 0) {  // 00511800 jz 0x00511807
        c.eax = c.eax + 0x4u;  // 00511802 add eax, 0x04
        goto loc_00511809;  // 00511805 jmp 0x00511809
    }
    c.eax = 0u;  // 00511807 xor eax, eax
loc_00511809:
    c.esi = R32(c.eax);  // 00511809 mov esi, [eax]
    Push(c, 0xCu);  // 0051180B push 0x0C
    CallAt(c, R32(0x922928u), 0x00511813);  // 0051180D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00511813 add esp, 0x04
    if (c.eax != 0) {  // 00511818 jz 0x0051182C
        W32(c.eax, 0x7F5BA0u);  // 0051181A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5107F0u);  // 00511820 mov dword ptr [eax+0x04], 0x5107F0
        W32(c.eax + 0x8u, c.esi);  // 00511827 mov [eax+0x08], esi
        goto loc_0051182E;  // 0051182A jmp 0x0051182E
    }
    c.eax = 0u;  // 0051182C xor eax, eax
loc_0051182E:
    Push(c, 0x0u);  // 0051182E push 0x00
    Push(c, c.eax);  // 00511830 push eax
    Push(c, c.esi);  // 00511831 push esi
    Push(c, 0x0u);  // 00511832 push 0x00
    Push(c, 0x0u);  // 00511834 push 0x00
    Push(c, 0x0u);  // 00511836 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051183E);  // 00511838 call [0x0092216C]
    c.edx = R32(0x921DD0u);  // 0051183E mov edx, [0x00921DD0]
    Push(c, 0x1u);  // 00511844 push 0x01
    Push(c, c.edx);  // 00511846 push edx
    CallAt(c, R32(0x922E0Cu), 0x0051184D);  // 00511847 call [0x00922E0C]
    c.ecx = R32(c.esp + 0x60u);  // 0051184D mov ecx, [esp+0x60]
    c.esp = c.esp + 0x20u;  // 00511851 add esp, 0x20
    c.esi = Pop(c);  // 00511854 pop esi
    W32(c.fs_base, c.ecx);  // 00511855 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 0051185C add esp, 0x48
    return Ret(c);  // 0051185F ret
}

// BroLvl_kasserine_pass_WaitLoop_513E30 (00513E30): calls Scr_HashScriptString, Scr_GetArgStrings, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, DynArray_Resize, Scr_Wait, Scr_Free, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x922210; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitLoop_513E30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00513E30 push 0xFFFFFFFF
    Push(c, 0x348126u);  // 00513E32 push 0x348126
    c.eax = R32(c.fs_base);  // 00513E37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00513E3D push eax
    W32(c.fs_base, c.esp);  // 00513E3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00513E45 sub esp, 0x20
    Push(c, c.ebx);  // 00513E48 push ebx
    Push(c, c.ebp);  // 00513E49 push ebp
    Push(c, c.esi);  // 00513E4A push esi
    Push(c, c.edi);  // 00513E4B push edi
    c.ebp = 0u;  // 00513E4C xor ebp, ebp
    W32(c.esp + 0x38u, c.ebp);  // 00513E4E mov [esp+0x38], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00513E52 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00513E56 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00513E5A mov [esp+0x2C], ebp
    c.eax = c.esp + 0x44u;  // 00513E5E lea eax, [esp+0x44]
    Push(c, c.eax);  // 00513E62 push eax
    c.ecx = c.esp + 0x14u;  // 00513E63 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00513E67 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00513E68 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D8B0, 0x00513E72);  // 00513E6D call 0x0011D8B0
    c.edi = R32(c.eax);  // 00513E72 mov edi, [eax]
    c.esi = R32(c.esp + 0x50u);  // 00513E74 mov esi, [esp+0x50]
    c.eax = R32(0x922EC0u);  // 00513E78 mov eax, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 00513E7D add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 00513E82 mov [esp+0x10], edi
    if (ua == ub) goto loc_00513EC8;  // 00513E86 jz 0x00513EC8
    Push(c, 0x14u);  // 00513E88 push 0x14
    CallAt(c, R32(0x922928u), 0x00513E90);  // 00513E8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00513E90 add esp, 0x04
    if (c.eax != c.ebp) {  // 00513E95 jz 0x00513EB3
        c.edx = R32(c.esp + 0x40u);  // 00513E97 mov edx, [esp+0x40]
        W32(c.eax, 0x7F4B90u);  // 00513E9B mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, 0x510500u);  // 00513EA1 mov dword ptr [eax+0x04], 0x510500
        W32(c.eax + 0x8u, c.edx);  // 00513EA8 mov [eax+0x08], edx
        W32(c.eax + 0xCu, c.edi);  // 00513EAB mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.esi);  // 00513EAE mov [eax+0x10], esi
        goto loc_00513EB5;  // 00513EB1 jmp 0x00513EB5
    }
    c.eax = 0u;  // 00513EB3 xor eax, eax
loc_00513EB5:
    Push(c, c.ebp);  // 00513EB5 push ebp
    Push(c, c.eax);  // 00513EB6 push eax
    c.eax = R32(c.esp + 0x48u);  // 00513EB7 mov eax, [esp+0x48]
    Push(c, c.eax);  // 00513EBB push eax
    Push(c, c.ebp);  // 00513EBC push ebp
    Push(c, c.ebp);  // 00513EBD push ebp
    Push(c, c.ebp);  // 00513EBE push ebp
    CallAt(c, R32(0x92216Cu), 0x00513EC5);  // 00513EBF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00513EC5 add esp, 0x18
loc_00513EC8:
    c.edx = R32(c.esp + 0x4Cu);  // 00513EC8 mov edx, [esp+0x4C]
    Push(c, c.ebp);  // 00513ECC push ebp
    c.ecx = c.esp + 0x28u;  // 00513ECD lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00513ED1 push ecx
    Push(c, c.edx);  // 00513ED2 push edx
    c.eax = c.esp + 0x50u;  // 00513ED3 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00513ED7 push eax
    CallAt(c, 0x0011F5D0, 0x00513EDD);  // 00513ED8 call 0x0011F5D0
    c.esi = R32(0x921DBCu);  // 00513EDD mov esi, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 00513EE3 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00513EE6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00513EEA push ecx
    c.edx = c.esp + 0x4Cu;  // 00513EEB lea edx, [esp+0x4C]
    c.esi = c.esi + 0x8F8u;  // 00513EEF add esi, 0x8F8
    Push(c, c.edx);  // 00513EF5 push edx
    c.ecx = c.esi;  // 00513EF6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00513EFD);  // 00513EF8 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00513EFD mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x48u);  // 00513F00 mov eax, [esp+0x48]
    if (c.eax == c.ecx) {  // 00513F06 jnz 0x00513F28
        c.eax = R32(0x922EC0u);  // 00513F08 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 00513F0D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00513F11 push ecx
        c.edx = c.esp + 0x20u;  // 00513F12 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00513F16 push edx
        c.ecx = c.esi;  // 00513F17 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 00513F19 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.eax);  // 00513F1D mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x00513F26);  // 00513F21 call 0x004608A0
        c.eax = R32(c.eax);  // 00513F26 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 00513F28 mov [eax+0x0C], ebp
    c.ecx = R32(c.esp + 0x2Cu);  // 00513F2B mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00513F2F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00513F33 setnle al
    if (c.eax == c.ebp) goto loc_00514060;  // 00513F38 jz 0x00514060
    c.edi = 0x1u;  // 00513F3E mov edi, 0x01
loc_00513F43:
    c.ebx = c.edi - 0x1u;  // 00513F43 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 00513F48 jnb 0x00513F52
        c.eax = R32(c.esp + 0x24u);  // 00513F4A mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 00513F4E add eax, ebp
        goto loc_00513F67;  // 00513F50 jmp 0x00513F67
    }
    c.ecx = c.edi + 0x3u;  // 00513F52 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00513F55 push ecx
    Push(c, c.edi);  // 00513F56 push edi
    c.ecx = c.esp + 0x2Cu;  // 00513F57 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00513F60);  // 00513F5B call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00513F60 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 00513F64 lea eax, [edx+ebp*1]
loc_00513F67:
    c.eax = R32(c.eax);  // 00513F67 mov eax, [eax]
    Push(c, c.eax);  // 00513F69 push eax
    CallAt(c, R32(0x922210u), 0x00513F70);  // 00513F6A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00513F70 add esp, 0x04
    if (c.eax == 0) goto loc_0051403C;  // 00513F75 jz 0x0051403C
    c.esi = R32(0x921DBCu);  // 00513F7B mov esi, [0x00921DBC]
    c.eax = c.esp + 0x10u;  // 00513F81 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00513F85 push eax
    c.ecx = c.esp + 0x4Cu;  // 00513F86 lea ecx, [esp+0x4C]
    c.esi = c.esi + 0x8F8u;  // 00513F8A add esi, 0x8F8
    Push(c, c.ecx);  // 00513F90 push ecx
    c.ecx = c.esi;  // 00513F91 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00513F98);  // 00513F93 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00513F98 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x48u);  // 00513F9B mov eax, [esp+0x48]
    if (c.eax == c.ecx) {  // 00513FA1 jnz 0x00513FCB
        c.edx = R32(c.esp + 0x10u);  // 00513FA3 mov edx, [esp+0x10]
        c.eax = R32(0x922EC0u);  // 00513FA7 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 00513FAC lea ecx, [esp+0x14]
        W32(c.esp + 0x14u, c.edx);  // 00513FB0 mov [esp+0x14], edx
        Push(c, c.ecx);  // 00513FB4 push ecx
        c.edx = c.esp + 0x20u;  // 00513FB5 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00513FB9 push edx
        c.ecx = c.esi;  // 00513FBA mov ecx, esi
        W32(c.esp + 0x20u, c.eax);  // 00513FBC mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x00513FC5);  // 00513FC0 call 0x004608A0
        c.eax = R32(c.eax);  // 00513FC5 mov eax, [eax]
        W32(c.esp + 0x48u, c.eax);  // 00513FC7 mov [esp+0x48], eax
    }
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);  // 00513FCB inc [eax+0x0C]
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00513FD2 jnb 0x00513FDD
        c.eax = R32(c.esp + 0x24u);  // 00513FD4 mov eax, [esp+0x24]
        c.esi = c.eax + c.ebp * 1;  // 00513FD8 lea esi, [eax+ebp*1]
        goto loc_00513FF2;  // 00513FDB jmp 0x00513FF2
    }
    c.ecx = c.edi + 0x3u;  // 00513FDD lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00513FE0 push ecx
    Push(c, c.edi);  // 00513FE1 push edi
    c.ecx = c.esp + 0x2Cu;  // 00513FE2 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00513FEB);  // 00513FE6 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00513FEB mov edx, [esp+0x24]
    c.esi = c.edx + c.ebp * 1;  // 00513FEF lea esi, [edx+ebp*1]
loc_00513FF2:
    Push(c, 0x14u);  // 00513FF2 push 0x14
    CallAt(c, R32(0x922928u), 0x00513FFA);  // 00513FF4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00513FFA add esp, 0x04
    if (c.eax != 0) {  // 00513FFF jz 0x00514023
        c.ecx = R32(c.esp + 0x40u);  // 00514001 mov ecx, [esp+0x40]
        W32(c.eax, 0x7F4A88u);  // 00514005 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x510570u);  // 0051400B mov dword ptr [eax+0x04], 0x510570
        W32(c.eax + 0x8u, c.ecx);  // 00514012 mov [eax+0x08], ecx
        c.edx = R32(c.esi);  // 00514015 mov edx, [esi]
        c.ecx = R32(c.esp + 0x10u);  // 00514017 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.edx);  // 0051401B mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ecx);  // 0051401E mov [eax+0x10], ecx
        goto loc_00514025;  // 00514021 jmp 0x00514025
    }
    c.eax = 0u;  // 00514023 xor eax, eax
loc_00514025:
    c.edx = R32(c.esp + 0x40u);  // 00514025 mov edx, [esp+0x40]
    Push(c, 0x0u);  // 00514029 push 0x00
    Push(c, c.eax);  // 0051402B push eax
    Push(c, c.edx);  // 0051402C push edx
    Push(c, 0x0u);  // 0051402D push 0x00
    Push(c, 0x0u);  // 0051402F push 0x00
    Push(c, 0x0u);  // 00514031 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00514039);  // 00514033 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00514039 add esp, 0x18
loc_0051403C:
    c.ecx = R32(c.esp + 0x2Cu);  // 0051403C mov ecx, [esp+0x2C]
    c.edi = c.edi + 1u;  // 00514040 inc edi
    c.edx = 0u;  // 00514041 xor edx, edx
    c.eax = c.edi - 0x1u;  // 00514043 lea eax, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00514046 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0051404B setl dl
    c.eax = c.edx;  // 0051404E mov eax, edx
    if (c.eax != 0) goto loc_00513F43;  // 00514052 jnz 0x00513F43
    c.edi = R32(c.esp + 0x10u);  // 00514058 mov edi, [esp+0x10]
    c.ebp = 0u;  // 0051405C xor ebp, ebp
    c.edi = c.edi;  // 0051405E mov edi, edi
loc_00514060:
    Push(c, 0x3DCCCCCDu);  // 00514060 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0051406A);  // 00514065 call 0x0011E4F0
    c.esi = R32(0x921DBCu);  // 0051406A mov esi, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00514070 add esp, 0x04
    c.eax = c.esp + 0x10u;  // 00514073 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00514077 push eax
    c.ecx = c.esp + 0x4Cu;  // 00514078 lea ecx, [esp+0x4C]
    c.esi = c.esi + 0x8F8u;  // 0051407C add esi, 0x8F8
    Push(c, c.ecx);  // 00514082 push ecx
    c.ecx = c.esi;  // 00514083 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051408A);  // 00514085 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0051408A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x48u);  // 0051408D mov eax, [esp+0x48]
    if (c.eax == c.ecx) {  // 00514093 jnz 0x005140BA
        c.edx = R32(0x922EC0u);  // 00514095 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x14u;  // 0051409B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0051409F push eax
        c.ecx = c.esp + 0x20u;  // 005140A0 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005140A4 push ecx
        c.ecx = c.esi;  // 005140A5 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 005140A7 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.edx);  // 005140AB mov [esp+0x20], edx
        CallAt(c, 0x004608A0, 0x005140B4);  // 005140AF call 0x004608A0
        c.eax = R32(c.eax);  // 005140B4 mov eax, [eax]
        W32(c.esp + 0x48u, c.eax);  // 005140B6 mov [esp+0x48], eax
    }
    if (int32_t(R32(c.eax + 0xCu)) > int32_t(c.ebp)) goto loc_00514060;  // 005140BD jnle 0x00514060
    Push(c, c.ebp);  // 005140BF push ebp
    c.edx = c.esp + 0x28u;  // 005140C0 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005140C4 push edx
    c.eax = 0xD786B4Cu;  // 005140C5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005140CA push eax
    c.eax = c.esp + 0x50u;  // 005140CB lea eax, [esp+0x50]
    Push(c, c.eax);  // 005140CF push eax
    CallAt(c, 0x0011F5D0, 0x005140D5);  // 005140D0 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x3Cu);  // 005140D5 mov ecx, [esp+0x3C]
    c.eax = 0u;  // 005140D9 xor eax, eax
    c.esp = c.esp + 0x10u;  // 005140DB add esp, 0x10
    c.esi = 0u;  // 005140DE xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005140E2 setnle al
    if (c.eax == c.ebp) goto loc_00514170;  // 005140E7 jz 0x00514170
    LoadSS(c, 0, R32(0x83EC9Cu));  // 005140ED movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005140F5 movss [esp+0x48], xmm0
    c.ebx = R32(c.esp + 0x48u);  // 005140FB mov ebx, [esp+0x48]
loc_00514100:
    if (c.esi < c.ecx) {  // 00514102 jnb 0x0051410D
        c.ecx = R32(c.esp + 0x24u);  // 00514104 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.esi * 4;  // 00514108 lea eax, [ecx+esi*4]
        goto loc_00514125;  // 0051410B jmp 0x00514125
    }
    c.eax = c.esi + 0x1u;  // 0051410D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00514110 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00514113 push edx
    Push(c, c.eax);  // 00514114 push eax
    c.ecx = c.esp + 0x2Cu;  // 00514115 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0051411E);  // 00514119 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0051411E mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 00514122 lea eax, [eax+esi*4]
loc_00514125:
    c.edi = R32(c.eax);  // 00514125 mov edi, [eax]
    Push(c, 0x14u);  // 00514127 push 0x14
    CallAt(c, R32(0x922928u), 0x0051412F);  // 00514129 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051412F add esp, 0x04
    if (c.eax != c.ebp) {  // 00514134 jz 0x0051414F
        W32(c.eax, 0x7F8FA0u);  // 00514136 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x4F4250u);  // 0051413C mov dword ptr [eax+0x04], 0x4F4250
        W32(c.eax + 0x8u, c.edi);  // 00514143 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00514146 mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ebx);  // 0051414A mov [eax+0x10], ebx
        goto loc_00514151;  // 0051414D jmp 0x00514151
    }
    c.eax = 0u;  // 0051414F xor eax, eax
loc_00514151:
    Push(c, c.ebp);  // 00514151 push ebp
    Push(c, c.eax);  // 00514152 push eax
    Push(c, c.edi);  // 00514153 push edi
    Push(c, c.ebp);  // 00514154 push ebp
    Push(c, c.ebp);  // 00514155 push ebp
    Push(c, c.ebp);  // 00514156 push ebp
    CallAt(c, R32(0x92216Cu), 0x0051415D);  // 00514157 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 0051415D mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00514161 add esp, 0x18
    c.esi = c.esi + 1u;  // 00514164 inc esi
    c.eax = 0u;  // 00514165 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00514169 setl al
    if (c.eax != c.ebp) goto loc_00514100;  // 0051416E jnz 0x00514100
loc_00514170:
    c.eax = R32(c.esp + 0x24u);  // 00514170 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00514176 mov byte ptr [esp+0x38], 0x00
    if (ua != ub) {  // 0051417B jz 0x00514186
        Push(c, c.eax);  // 0051417D push eax
        CallAt(c, 0x002F5E10, 0x00514183);  // 0051417E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00514183 add esp, 0x04
    }
    c.ecx = c.esp + 0x44u;  // 00514186 lea ecx, [esp+0x44]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0051418A mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00514197);  // 00514192 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00514197 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0051419B pop edi
    c.esi = Pop(c);  // 0051419C pop esi
    c.ebp = Pop(c);  // 0051419D pop ebp
    W32(c.fs_base, c.ecx);  // 0051419E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005141A5 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005141A6 add esp, 0x2C
    return Ret(c);  // 005141A9 ret
}

// BroLvl_kasserine_pass_Event3GermansRetreat_RunOnLoop_515AE0 (00515AE0): the texts targetname, e3_germans_retreat_node, e3_bigbattle_spawners_ai, eradicate german infantry with halftrack objective complete; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, BroLvl_kasserine_pass_RunOn_5158C0, Scr_HashName, Scr_Free; the script interface's 0x9221CC, 0x922210, 0x922D0C, 0x922D24, 0x922D14, 0x922928, 0x92216C, 0x922688, 0x9221A4; a loop; an SEH frame
void BroLvl_kasserine_pass_Event3GermansRetreat_RunOnLoop_515AE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00515AE0 push 0xFFFFFFFF
    Push(c, 0x348354u);  // 00515AE2 push 0x348354
    c.eax = R32(c.fs_base);  // 00515AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00515AED push eax
    W32(c.fs_base, c.esp);  // 00515AEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00515AF5 sub esp, 0x18
    Push(c, c.ebx);  // 00515AF8 push ebx
    Push(c, c.ebp);  // 00515AF9 push ebp
    Push(c, c.esi);  // 00515AFA push esi
    Push(c, c.edi);  // 00515AFB push edi
    Push(c, 0x82DDA8u);  // 00515AFC push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00515B01 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00515B0A);  // 00515B05 call 0x0011EB50
    c.ebp = 0u;  // 00515B0A xor ebp, ebp
    Push(c, 0x8019CCu);  // 00515B0C push 0x8019CC
    c.ecx = c.esp + 0x14u;  // 00515B11 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebp);  // 00515B15 mov [esp+0x34], ebp
    CallAt(c, 0x0011EB50, 0x00515B1E);  // 00515B19 call 0x0011EB50
    Push(c, c.ebp);  // 00515B1E push ebp
    Push(c, c.ebp);  // 00515B1F push ebp
    c.eax = c.esp + 0x1Cu;  // 00515B20 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00515B24 push eax
    c.ecx = c.esp + 0x1Cu;  // 00515B25 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00515B29 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00515B2A mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x00515B35);  // 00515B2F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00515B35 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00515B3B mov [esp+0x18], eax
    if (ua == ub) {  // 00515B3F jnz 0x00515B45
        W32(c.esp + 0x18u, c.ebp);  // 00515B41 mov [esp+0x18], ebp
    }
    c.ecx = c.esp + 0x10u;  // 00515B45 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00515B49 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00515B53);  // 00515B4E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00515B53 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00515B57 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00515B64);  // 00515B5F call 0x0011D640
    W32(c.esp + 0x1Cu, c.ebp);  // 00515B64 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00515B68 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00515B6C mov [esp+0x24], ebp
    c.ebx = 0x2u;  // 00515B70 mov ebx, 0x02
    Push(c, 0x8019B0u);  // 00515B75 push 0x8019B0
    c.ecx = c.esp + 0x18u;  // 00515B7A lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00515B7E mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00515B87);  // 00515B82 call 0x0011EB50
    Push(c, c.ebp);  // 00515B87 push ebp
    c.edx = c.esp + 0x20u;  // 00515B88 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00515B8C push edx
    c.eax = 0xD786B4Cu;  // 00515B8D mov eax, 0xD786B4C
    Push(c, c.eax);  // 00515B92 push eax
    c.eax = c.esp + 0x20u;  // 00515B93 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00515B97 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00515B98 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011F5D0, 0x00515BA2);  // 00515B9D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00515BA2 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00515BA5 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00515BA9 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00515BB2);  // 00515BAD call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00515BB2 mov ecx, [esp+0x24]
    c.eax = 0u;  // 00515BB6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00515BBA setnle al
    if (c.eax == c.ebp) goto loc_00515D4D;  // 00515BBF jz 0x00515D4D
    c.edi = 0u;  // 00515BC5 xor edi, edi
    c.esi = 0x1u;  // 00515BC7 mov esi, 0x01
    c.esp = c.esp;  // 00515BCC lea esp, [esp]
loc_00515BD0:
    c.ebx = c.esi - 0x1u;  // 00515BD0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00515BD5 jnb 0x00515BE0
        c.ecx = R32(c.esp + 0x1Cu);  // 00515BD7 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00515BDB lea eax, [edi+ecx*1]
        goto loc_00515BF4;  // 00515BDE jmp 0x00515BF4
    }
    c.edx = c.esi + 0x3u;  // 00515BE0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00515BE3 push edx
    Push(c, c.esi);  // 00515BE4 push esi
    c.ecx = c.esp + 0x24u;  // 00515BE5 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00515BEE);  // 00515BE9 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00515BEE mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00515BF2 add eax, edi
loc_00515BF4:
    c.eax = R32(c.eax);  // 00515BF4 mov eax, [eax]
    Push(c, c.eax);  // 00515BF6 push eax
    CallAt(c, R32(0x922210u), 0x00515BFD);  // 00515BF7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00515BFD add esp, 0x04
    if (c.eax == 0) goto loc_00515D33;  // 00515C02 jz 0x00515D33
    if (c.ebx < R32(c.esp + 0x24u)) {  // 00515C0C jnb 0x00515C17
        c.ecx = R32(c.esp + 0x1Cu);  // 00515C0E mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00515C12 lea eax, [edi+ecx*1]
        goto loc_00515C2B;  // 00515C15 jmp 0x00515C2B
    }
    c.edx = c.esi + 0x3u;  // 00515C17 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00515C1A push edx
    Push(c, c.esi);  // 00515C1B push esi
    c.ecx = c.esp + 0x24u;  // 00515C1C lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00515C25);  // 00515C20 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00515C25 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00515C29 add eax, edi
loc_00515C2B:
    c.ecx = R32(c.eax);  // 00515C2B mov ecx, [eax]
    Push(c, c.ebp);  // 00515C2D push ebp
    Push(c, c.ecx);  // 00515C2E push ecx
    CallAt(c, R32(0x922D0Cu), 0x00515C35);  // 00515C2F call [0x00922D0C]
    c.eax = R32(c.esp + 0x2Cu);  // 00515C35 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00515C39 add esp, 0x08
    if (c.ebx < c.eax) {  // 00515C3E jnb 0x00515C49
        c.edx = R32(c.esp + 0x1Cu);  // 00515C40 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00515C44 lea eax, [edi+edx*1]
        goto loc_00515C5E;  // 00515C47 jmp 0x00515C5E
    }
    c.eax = c.esi + 0x3u;  // 00515C49 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00515C4C push eax
    Push(c, c.esi);  // 00515C4D push esi
    c.ecx = c.esp + 0x24u;  // 00515C4E lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00515C57);  // 00515C52 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00515C57 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 00515C5B lea eax, [edi+ecx*1]
loc_00515C5E:
    c.edx = R32(c.eax);  // 00515C5E mov edx, [eax]
    Push(c, c.ebp);  // 00515C60 push ebp
    Push(c, c.edx);  // 00515C61 push edx
    CallAt(c, R32(0x922D24u), 0x00515C68);  // 00515C62 call [0x00922D24]
    c.eax = R32(c.esp + 0x2Cu);  // 00515C68 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00515C6C add esp, 0x08
    if (c.ebx < c.eax) {  // 00515C71 jnb 0x00515C7B
        c.eax = R32(c.esp + 0x1Cu);  // 00515C73 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 00515C77 add eax, edi
        goto loc_00515C90;  // 00515C79 jmp 0x00515C90
    }
    c.ecx = c.esi + 0x3u;  // 00515C7B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00515C7E push ecx
    Push(c, c.esi);  // 00515C7F push esi
    c.ecx = c.esp + 0x24u;  // 00515C80 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00515C89);  // 00515C84 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00515C89 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 00515C8D lea eax, [edi+edx*1]
loc_00515C90:
    c.eax = R32(c.eax);  // 00515C90 mov eax, [eax]
    Push(c, 0x1u);  // 00515C92 push 0x01
    Push(c, c.eax);  // 00515C94 push eax
    CallAt(c, R32(0x922D14u), 0x00515C9B);  // 00515C95 call [0x00922D14]
    c.eax = R32(c.esp + 0x2Cu);  // 00515C9B mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00515C9F add esp, 0x08
    if (c.ebx < c.eax) {  // 00515CA4 jnb 0x00515CAF
        c.ecx = R32(c.esp + 0x1Cu);  // 00515CA6 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00515CAA lea eax, [edi+ecx*1]
        goto loc_00515CC3;  // 00515CAD jmp 0x00515CC3
    }
    c.edx = c.esi + 0x3u;  // 00515CAF lea edx, [esi+0x03]
    Push(c, c.edx);  // 00515CB2 push edx
    Push(c, c.esi);  // 00515CB3 push esi
    c.ecx = c.esp + 0x24u;  // 00515CB4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00515CBD);  // 00515CB8 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00515CBD mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00515CC1 add eax, edi
loc_00515CC3:
    c.ebp = R32(c.eax);  // 00515CC3 mov ebp, [eax]
    Push(c, 0xCu);  // 00515CC5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00515CCD);  // 00515CC7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00515CCD add esp, 0x04
    if (c.eax != 0) {  // 00515CD2 jz 0x00515CE6
        W32(c.eax, 0x7F5BA0u);  // 00515CD4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE40u);  // 00515CDA mov dword ptr [eax+0x04], 0x4EDE40
        W32(c.eax + 0x8u, c.ebp);  // 00515CE1 mov [eax+0x08], ebp
        goto loc_00515CE8;  // 00515CE4 jmp 0x00515CE8
    }
    c.eax = 0u;  // 00515CE6 xor eax, eax
loc_00515CE8:
    Push(c, 0x0u);  // 00515CE8 push 0x00
    Push(c, c.eax);  // 00515CEA push eax
    Push(c, c.ebp);  // 00515CEB push ebp
    Push(c, 0x0u);  // 00515CEC push 0x00
    Push(c, 0x0u);  // 00515CEE push 0x00
    Push(c, 0x0u);  // 00515CF0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00515CF8);  // 00515CF2 call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 00515CF8 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00515CFC add esp, 0x18
    if (c.ebx < c.eax) {  // 00515D01 jnb 0x00515D0C
        c.ecx = R32(c.esp + 0x1Cu);  // 00515D03 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00515D07 lea eax, [edi+ecx*1]
        goto loc_00515D20;  // 00515D0A jmp 0x00515D20
    }
    c.edx = c.esi + 0x3u;  // 00515D0C lea edx, [esi+0x03]
    Push(c, c.edx);  // 00515D0F push edx
    Push(c, c.esi);  // 00515D10 push esi
    c.ecx = c.esp + 0x24u;  // 00515D11 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00515D1A);  // 00515D15 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00515D1A mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00515D1E add eax, edi
loc_00515D20:
    c.eax = R32(c.eax);  // 00515D20 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 00515D22 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00515D26 push ecx
    Push(c, c.eax);  // 00515D27 push eax
    CallAt(c, R32(0x922688u), 0x00515D2E);  // 00515D28 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00515D2E add esp, 0x08
    c.ebp = 0u;  // 00515D31 xor ebp, ebp
loc_00515D33:
    c.ecx = R32(c.esp + 0x24u);  // 00515D33 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 00515D37 inc esi
    c.eax = 0u;  // 00515D38 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00515D3A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00515D3D lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00515D42 setl al
    if (c.eax != c.ebp) goto loc_00515BD0;  // 00515D47 jnz 0x00515BD0
loc_00515D4D:
    Push(c, c.ecx);  // 00515D4D push ecx
    W32(c.esp + 0x18u, c.esp);  // 00515D4E mov [esp+0x18], esp
    c.eax = c.esp;  // 00515D52 mov eax, esp
    Push(c, c.ecx);  // 00515D54 push ecx
    c.ecx = c.esp;  // 00515D55 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00515D57 mov [esp+0x1C], esp
    Push(c, 0x8019B0u);  // 00515D5B push 0x8019B0
    W32(c.eax, 0x5u);  // 00515D60 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00515D6B);  // 00515D66 call 0x0011EB50
    Push(c, c.ecx);  // 00515D6B push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00515D6C mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00515D70 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00515D72 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00515D76 mov [eax], ecx
    CallAt(c, 0x005158C0, 0x00515D7D);  // 00515D78 call 0x005158C0
    c.eax = R32(0x921DBCu);  // 00515D7D mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 00515D82 add esp, 0x0C
    if (c.eax != c.ebp) {  // 00515D87 jz 0x00515D8E
        c.esi = c.eax + 0x4u;  // 00515D89 lea esi, [eax+0x04]
        goto loc_00515D90;  // 00515D8C jmp 0x00515D90
    }
    c.esi = 0u;  // 00515D8E xor esi, esi
loc_00515D90:
    c.edx = c.esp + 0x38u;  // 00515D90 lea edx, [esp+0x38]
    Push(c, 0x801974u);  // 00515D94 push 0x801974
    Push(c, c.edx);  // 00515D99 push edx
    CallAt(c, 0x0011D890, 0x00515D9F);  // 00515D9A call 0x0011D890
    c.eax = R32(c.eax);  // 00515D9F mov eax, [eax]
    c.ecx = R32(c.esi);  // 00515DA1 mov ecx, [esi]
    Push(c, c.eax);  // 00515DA3 push eax
    Push(c, c.ecx);  // 00515DA4 push ecx
    CallAt(c, R32(0x9221A4u), 0x00515DAB);  // 00515DA5 call [0x009221A4]
    c.eax = R32(c.esp + 0x2Cu);  // 00515DAB mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 00515DAF add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00515DB4 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 00515DBC jz 0x00515DC7
        Push(c, c.eax);  // 00515DBE push eax
        CallAt(c, 0x002F5E10, 0x00515DC4);  // 00515DBF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00515DC4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00515DC7 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00515DCB pop edi
    c.esi = Pop(c);  // 00515DCC pop esi
    c.ebp = Pop(c);  // 00515DCD pop ebp
    W32(c.fs_base, c.ecx);  // 00515DCE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00515DD5 pop ebx
    c.esp = c.esp + 0x24u;  // 00515DD6 add esp, 0x24
    return Ret(c);  // 00515DD9 ret
}

// BroLvl_kasserine_pass_SetupEvent9Drones_Wait_51C390 (0051C390): a piece of BroLvl_kasserine_pass_SetupEvent9Drones (+0xBE0); the texts script_model, wounded_drones, kasspass_wounded; calls ScriptString_FromText, ScriptString_Release, DynArray_PushBack, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, ScriptString_Copy, Scr_Wait, Scr_StartThread_ent_ent_i_PROLOGUE; the script interface's 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x92222C, 0x922548, 0x922B54, 0x9225F0, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_kasserine_pass_SetupEvent9Drones_Wait_51C390(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0051C390 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0051C396 push 0xFFFFFFFF
    Push(c, 0x34860Cu);  // 0051C398 push 0x34860C
    Push(c, c.eax);  // 0051C39D push eax
    W32(c.fs_base, c.esp);  // 0051C39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0051C3A5 sub esp, 0x24
    Push(c, c.ebx);  // 0051C3A8 push ebx
    Push(c, c.ebp);  // 0051C3A9 push ebp
    Push(c, c.esi);  // 0051C3AA push esi
    Push(c, c.edi);  // 0051C3AB push edi
    c.edi = R32(c.esp + 0x48u);  // 0051C3AC mov edi, [esp+0x48]
    if (c.edi == 0x1u) goto loc_0051C760;  // 0051C3B3 jz 0x0051C760
    Push(c, 0x83AB98u);  // 0051C3B9 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0051C3BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051C3C7);  // 0051C3C2 call 0x0011EB50
    c.ebx = R32(c.esp + 0x44u);  // 0051C3C7 mov ebx, [esp+0x44]
    c.eax = c.esp + 0x28u;  // 0051C3CB lea eax, [esp+0x28]
    Push(c, c.ebx);  // 0051C3CF push ebx
    Push(c, c.eax);  // 0051C3D0 push eax
    W32(c.esp + 0x44u, 0x0u);  // 0051C3D1 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x922B20u), 0x0051C3DF);  // 0051C3D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0051C3DF mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0051C3E1 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051C3E5 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0051C3E8 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0051C3EC mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0051C3EF push 0x00
    c.ecx = c.esp + 0x28u;  // 0051C3F1 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0051C3F5 push ecx
    c.edx = c.esp + 0x20u;  // 0051C3F6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0051C3FA push edx
    W32(c.esp + 0x38u, c.eax);  // 0051C3FB mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x0051C405);  // 0051C3FF call [0x009222F0]
    c.esi = c.eax;  // 0051C405 mov esi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0051C407 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0051C40A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0051C40D lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 0051C411 mov [esp+0x14], esi
    W32(c.esp + 0x3Cu, c.ebp);  // 0051C415 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0051C41E);  // 0051C419 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 0051C41E lea eax, [esp+0x28]
    Push(c, c.ebx);  // 0051C422 push ebx
    Push(c, c.eax);  // 0051C423 push eax
    CallAt(c, R32(0x922BA0u), 0x0051C42A);  // 0051C424 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0051C42A mov edx, [eax]
    Push(c, c.ecx);  // 0051C42C push ecx
    c.ecx = c.esp;  // 0051C42D mov ecx, esp
    W32(c.ecx, c.edx);  // 0051C42F mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0051C431 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0051C434 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0051C437 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0051C43A push esi
    W32(c.ecx + 0x8u, c.eax);  // 0051C43B mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0051C444);  // 0051C43E call [0x00922BA4]
    c.ecx = R32(0x921DBCu);  // 0051C444 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 0051C44A add esp, 0x10
    c.edx = c.esp + 0x14u;  // 0051C44D lea edx, [esp+0x14]
    c.ecx = c.ecx + 0x9B8u;  // 0051C451 add ecx, 0x9B8
    Push(c, c.edx);  // 0051C457 push edx
    CallAt(c, 0x00015B50, 0x0051C45D);  // 0051C458 call 0x00015B50
    c.ecx = R32(0x921DBCu);  // 0051C45D mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x14u;  // 0051C463 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051C467 push eax
    c.ecx = c.ecx + 0x814u;  // 0051C468 add ecx, 0x814
    W32(c.esp + 0x18u, 0x658F814Au);  // 0051C46E mov dword ptr [esp+0x18], 0x658F814A
    CallAt(c, 0x004642B0, 0x0051C47B);  // 0051C476 call 0x004642B0
    c.eax = R32(c.eax + 0xCu);  // 0051C47B mov eax, [eax+0x0C]
    Push(c, c.eax);  // 0051C47E push eax
    CallAt(c, R32(0x92222Cu), 0x0051C485);  // 0051C47F call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0051C485 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0051C488 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051C48C push ecx
    c.ecx = R32(0x921DBCu);  // 0051C48D mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051C493 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051C497 push edx
    c.ecx = c.ecx + 0x814u;  // 0051C498 add ecx, 0x814
    W32(c.esp + 0x18u, c.eax);  // 0051C49E mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, 0x658F814Au);  // 0051C4A2 mov dword ptr [esp+0x1C], 0x658F814A
    CallAt(c, 0x004642B0, 0x0051C4AF);  // 0051C4AA call 0x004642B0
    c.ecx = c.eax;  // 0051C4AF mov ecx, eax
    CallAt(c, 0x00461230, 0x0051C4B6);  // 0051C4B1 call 0x00461230
    Push(c, 0x0u);  // 0051C4B6 push 0x00
    Push(c, c.eax);  // 0051C4B8 push eax
    Push(c, c.esi);  // 0051C4B9 push esi
    CallAt(c, R32(0x922548u), 0x0051C4C0);  // 0051C4BA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0051C4C0 add esp, 0x0C
    Push(c, 0x7F60ECu);  // 0051C4C3 push 0x7F60EC
    c.ecx = c.esp + 0x14u;  // 0051C4C8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051C4D1);  // 0051C4CC call 0x0011EB50
    W32(c.esp + 0x3Cu, 0x1u);  // 0051C4D1 mov dword ptr [esp+0x3C], 0x01
    Push(c, c.ecx);  // 0051C4D9 push ecx
    c.eax = c.esp + 0x14u;  // 0051C4DA lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0051C4DE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0051C4E0 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0051C4E4 push eax
    CallAt(c, 0x0011D5E0, 0x0051C4EA);  // 0051C4E5 call 0x0011D5E0
    Push(c, c.esi);  // 0051C4EA push esi
    CallAt(c, R32(0x922B54u), 0x0051C4F1);  // 0051C4EB call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0051C4F1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0051C4F4 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 0051C4F8 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0051C501);  // 0051C4FC call 0x0011D640
    Push(c, 0x7FFA10u);  // 0051C501 push 0x7FFA10
    c.ecx = c.esp + 0x14u;  // 0051C506 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051C50F);  // 0051C50A call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0051C50F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051C513 push ecx
    Push(c, c.esi);  // 0051C514 push esi
    W32(c.esp + 0x44u, 0x2u);  // 0051C515 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9225F0u), 0x0051C523);  // 0051C51D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0051C523 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0051C526 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 0051C52A mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0051C533);  // 0051C52E call 0x0011D640
    c.eax = 0u;  // 0051C533 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 0051C538 setl al
    if (c.eax != 0) {  // 0051C53D jz 0x0051C6ED
        Push(c, 0x83AB98u);  // 0051C543 push 0x83AB98
        c.ecx = c.esp + 0x14u;  // 0051C548 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0051C551);  // 0051C54C call 0x0011EB50
        c.edx = c.esp + 0x28u;  // 0051C551 lea edx, [esp+0x28]
        Push(c, c.ebx);  // 0051C555 push ebx
        Push(c, c.edx);  // 0051C556 push edx
        W32(c.esp + 0x44u, 0x3u);  // 0051C557 mov dword ptr [esp+0x44], 0x03
        CallAt(c, R32(0x922B20u), 0x0051C565);  // 0051C55F call [0x00922B20]
        c.ecx = R32(c.eax);  // 0051C565 mov ecx, [eax]
        W32(c.esp + 0x24u, c.ecx);  // 0051C567 mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0x4u);  // 0051C56B mov edx, [eax+0x04]
        W32(c.esp + 0x28u, c.edx);  // 0051C56E mov [esp+0x28], edx
        c.eax = R32(c.eax + 0x8u);  // 0051C572 mov eax, [eax+0x08]
        Push(c, 0x0u);  // 0051C575 push 0x00
        c.ecx = c.esp + 0x28u;  // 0051C577 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0051C57B push ecx
        c.edx = c.esp + 0x20u;  // 0051C57C lea edx, [esp+0x20]
        Push(c, c.edx);  // 0051C580 push edx
        W32(c.esp + 0x38u, c.eax);  // 0051C581 mov [esp+0x38], eax
        CallAt(c, R32(0x9222F0u), 0x0051C58B);  // 0051C585 call [0x009222F0]
        c.edi = c.eax;  // 0051C58B mov edi, eax
        c.esp = c.esp + 0x14u;  // 0051C58D add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 0051C590 lea ecx, [esp+0x10]
        W32(c.esp + 0x14u, c.edi);  // 0051C594 mov [esp+0x14], edi
        W32(c.esp + 0x3Cu, c.ebp);  // 0051C598 mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x0051C5A1);  // 0051C59C call 0x0011D640
        c.eax = c.esp + 0x28u;  // 0051C5A1 lea eax, [esp+0x28]
        Push(c, c.ebx);  // 0051C5A5 push ebx
        Push(c, c.eax);  // 0051C5A6 push eax
        CallAt(c, R32(0x922BA0u), 0x0051C5AD);  // 0051C5A7 call [0x00922BA0]
        c.edx = R32(c.eax);  // 0051C5AD mov edx, [eax]
        Push(c, c.ecx);  // 0051C5AF push ecx
        c.ecx = c.esp;  // 0051C5B0 mov ecx, esp
        W32(c.ecx, c.edx);  // 0051C5B2 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 0051C5B4 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0051C5B7 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 0051C5BA mov [ecx+0x04], edx
        Push(c, c.edi);  // 0051C5BD push edi
        W32(c.ecx + 0x8u, c.eax);  // 0051C5BE mov [ecx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x0051C5C7);  // 0051C5C1 call [0x00922BA4]
        c.ecx = R32(0x921DBCu);  // 0051C5C7 mov ecx, [0x00921DBC]
        c.esp = c.esp + 0x10u;  // 0051C5CD add esp, 0x10
        c.edx = c.esp + 0x14u;  // 0051C5D0 lea edx, [esp+0x14]
        c.ecx = c.ecx + 0x9B8u;  // 0051C5D4 add ecx, 0x9B8
        Push(c, c.edx);  // 0051C5DA push edx
        CallAt(c, 0x00015B50, 0x0051C5E0);  // 0051C5DB call 0x00015B50
        c.ecx = R32(0x921DBCu);  // 0051C5E0 mov ecx, [0x00921DBC]
        c.eax = c.esp + 0x10u;  // 0051C5E6 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0051C5EA push eax
        c.ecx = c.ecx + 0x814u;  // 0051C5EB add ecx, 0x814
        W32(c.esp + 0x14u, 0x658F814Au);  // 0051C5F1 mov dword ptr [esp+0x14], 0x658F814A
        CallAt(c, 0x004642B0, 0x0051C5FE);  // 0051C5F9 call 0x004642B0
        c.eax = R32(c.eax + 0xCu);  // 0051C5FE mov eax, [eax+0x0C]
        Push(c, c.eax);  // 0051C601 push eax
        CallAt(c, R32(0x92222Cu), 0x0051C608);  // 0051C602 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 0051C608 add esp, 0x04
        c.ecx = c.esp + 0x10u;  // 0051C60B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0051C60F push ecx
        c.ecx = R32(0x921DBCu);  // 0051C610 mov ecx, [0x00921DBC]
        c.edx = c.esp + 0x1Cu;  // 0051C616 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0051C61A push edx
        c.ecx = c.ecx + 0x814u;  // 0051C61B add ecx, 0x814
        W32(c.esp + 0x18u, c.eax);  // 0051C621 mov [esp+0x18], eax
        W32(c.esp + 0x20u, 0x658F814Au);  // 0051C625 mov dword ptr [esp+0x20], 0x658F814A
        CallAt(c, 0x004642B0, 0x0051C632);  // 0051C62D call 0x004642B0
        c.ecx = c.eax;  // 0051C632 mov ecx, eax
        CallAt(c, 0x00461230, 0x0051C639);  // 0051C634 call 0x00461230
        Push(c, 0x0u);  // 0051C639 push 0x00
        Push(c, c.eax);  // 0051C63B push eax
        Push(c, c.edi);  // 0051C63C push edi
        CallAt(c, R32(0x922548u), 0x0051C643);  // 0051C63D call [0x00922548]
        c.esp = c.esp + 0xCu;  // 0051C643 add esp, 0x0C
        Push(c, 0x7F60ECu);  // 0051C646 push 0x7F60EC
        c.ecx = c.esp + 0x14u;  // 0051C64B lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0051C654);  // 0051C64F call 0x0011EB50
        Push(c, c.ecx);  // 0051C654 push ecx
        W32(c.esp + 0x40u, 0x4u);  // 0051C655 mov dword ptr [esp+0x40], 0x04
        c.ecx = c.esp;  // 0051C65D mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0051C65F mov [esp+0x1C], esp
        c.eax = c.esp + 0x14u;  // 0051C663 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0051C667 push eax
        CallAt(c, 0x0011D5E0, 0x0051C66D);  // 0051C668 call 0x0011D5E0
        Push(c, c.edi);  // 0051C66D push edi
        CallAt(c, R32(0x922B54u), 0x0051C674);  // 0051C66E call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 0051C674 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 0051C677 lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, c.ebp);  // 0051C67B mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x0051C684);  // 0051C67F call 0x0011D640
        Push(c, 0x7FFA10u);  // 0051C684 push 0x7FFA10
        c.ecx = c.esp + 0x14u;  // 0051C689 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0051C692);  // 0051C68D call 0x0011EB50
        c.ecx = c.esp + 0x10u;  // 0051C692 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0051C696 push ecx
        Push(c, c.edi);  // 0051C697 push edi
        W32(c.esp + 0x44u, 0x5u);  // 0051C698 mov dword ptr [esp+0x44], 0x05
        CallAt(c, R32(0x9225F0u), 0x0051C6A6);  // 0051C6A0 call [0x009225F0]
        c.esp = c.esp + 0x8u;  // 0051C6A6 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 0051C6A9 lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, c.ebp);  // 0051C6AD mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x0051C6B6);  // 0051C6B1 call 0x0011D640
        Push(c, 0x3F000000u);  // 0051C6B6 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x0051C6C0);  // 0051C6BB call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0051C6C0 add esp, 0x04
        c.edx = c.esp + 0x48u;  // 0051C6C3 lea edx, [esp+0x48]
        Push(c, c.edx);  // 0051C6C7 push edx
        c.eax = c.esp + 0x18u;  // 0051C6C8 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051C6CC push eax
        Push(c, c.ecx);  // 0051C6CD push ecx
        c.eax = c.esp;  // 0051C6CE mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0051C6D0 mov [esp+0x24], esp
        Push(c, 0x4EFC20u);  // 0051C6D4 push 0x4EFC20
        Push(c, 0x0u);  // 0051C6D9 push 0x00
        Push(c, 0x0u);  // 0051C6DB push 0x00
        Push(c, 0x0u);  // 0051C6DD push 0x00
        Push(c, 0x0u);  // 0051C6DF push 0x00
        W32(c.eax, c.esi);  // 0051C6E1 mov [eax], esi
        CallAt(c, 0x0045AD90, 0x0051C6E8);  // 0051C6E3 call 0x0045AD90
        c.esp = c.esp + 0x20u;  // 0051C6E8 add esp, 0x20
        goto loc_0051C74C;  // 0051C6EB jmp 0x0051C74C
    }
    if (c.edi == 0x3u) {  // 0051C6F0 jnz 0x0051C6F9
        c.edi = 0x2CD39B10u;  // 0051C6F2 mov edi, 0x2CD39B10
        goto loc_0051C709;  // 0051C6F7 jmp 0x0051C709
    }
    c.ecx = 0u;  // 0051C6F9 xor ecx, ecx
    SetLow8(c.ecx, (c.edi == 0x4u) ? 1u : 0u);  // 0051C6FE setz cl
    c.ecx = c.ecx + 0x2CD39B16u;  // 0051C701 add ecx, 0x2CD39B16
    c.edi = c.ecx;  // 0051C707 mov edi, ecx
loc_0051C709:
    Push(c, 0x3F000000u);  // 0051C709 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0051C713);  // 0051C70E call 0x0011E4F0
    Push(c, 0x10u);  // 0051C713 push 0x10
    CallAt(c, R32(0x922928u), 0x0051C71B);  // 0051C715 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0051C71B add esp, 0x08
    if (c.eax != 0) {  // 0051C720 jz 0x0051C737
        W32(c.eax, 0x7F4B00u);  // 0051C722 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x4EFD00u);  // 0051C728 mov dword ptr [eax+0x04], 0x4EFD00
        W32(c.eax + 0x8u, c.esi);  // 0051C72F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0051C732 mov [eax+0x0C], edi
        goto loc_0051C739;  // 0051C735 jmp 0x0051C739
    }
    c.eax = 0u;  // 0051C737 xor eax, eax
loc_0051C739:
    Push(c, 0x0u);  // 0051C739 push 0x00
    Push(c, c.eax);  // 0051C73B push eax
    Push(c, c.esi);  // 0051C73C push esi
    Push(c, 0x0u);  // 0051C73D push 0x00
    Push(c, 0x0u);  // 0051C73F push 0x00
    Push(c, 0x0u);  // 0051C741 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051C749);  // 0051C743 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0051C749 add esp, 0x18
loc_0051C74C:
    Push(c, 0x3DCCCCCDu);  // 0051C74C push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0051C756);  // 0051C751 call 0x0011E4F0
    Push(c, c.ebx);  // 0051C756 push ebx
    CallAt(c, R32(0x922540u), 0x0051C75D);  // 0051C757 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0051C75D add esp, 0x08
loc_0051C760:
    c.ecx = R32(c.esp + 0x34u);  // 0051C760 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0051C764 pop edi
    c.esi = Pop(c);  // 0051C765 pop esi
    c.ebp = Pop(c);  // 0051C766 pop ebp
    W32(c.fs_base, c.ecx);  // 0051C767 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051C76E pop ebx
    c.esp = c.esp + 0x30u;  // 0051C76F add esp, 0x30
    return Ret(c);  // 0051C772 ret
}

// BroLvl_kasserine_pass_Event3TigerBattlePals_WaitTillLoop_51C780 (0051C780): the texts tiger_battle_pals, e3_tigerbattle_spawners, e3_tigerbattle_spawners_ai, allies, axis, KPA_ADDL14_DEN_WhooweeTha, KPA_ADDL15_HAW_Youretelli; calls Scr_WaitTill, Scr_Wait, ScriptString_FromText, Mission_Call13BE00_Level, BroLvl_kasserine_pass_RunOn_5158C0, ScriptString_Release, DynArray_Resize, Scr_StartThread_ent_b_u_ORAN, BroLvl_kasserine_pass_FrontGateWarn, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900, Scr_Free; the script interface's 0x9221A4, 0x9223D0, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasserine_pass_Event3TigerBattlePals_WaitTillLoop_51C780(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0051C780 push 0xFFFFFFFF
    Push(c, 0x34862Eu);  // 0051C782 push 0x34862E
    c.eax = R32(c.fs_base);  // 0051C787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051C78D push eax
    W32(c.fs_base, c.esp);  // 0051C78E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0051C795 sub esp, 0x14
    Push(c, c.ebx);  // 0051C798 push ebx
    Push(c, c.ebp);  // 0051C799 push ebp
    Push(c, c.esi);  // 0051C79A push esi
    Push(c, c.edi);  // 0051C79B push edi
    c.eax = 0x6730AE8u;  // 0051C79C mov eax, 0x6730AE8
    Push(c, c.eax);  // 0051C7A1 push eax
    Push(c, c.ecx);  // 0051C7A2 push ecx
    c.ecx = R32(0x921DBCu);  // 0051C7A3 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9B4u);  // 0051C7A9 mov edx, [ecx+0x9B4]
    c.eax = c.esp;  // 0051C7AF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0051C7B1 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0051C7B5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0051C7BC);  // 0051C7B7 call 0x0011E570
    Push(c, 0x41400000u);  // 0051C7BC push 0x41400000
    CallAt(c, 0x0011E4F0, 0x0051C7C6);  // 0051C7C1 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0051C7C6 add esp, 0x08
    c.ecx = c.esp;  // 0051C7C9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0051C7CB mov [esp+0x14], esp
    Push(c, 0x800258u);  // 0051C7CF push 0x800258
    CallAt(c, 0x0011EB50, 0x0051C7D9);  // 0051C7D4 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0051C7DE);  // 0051C7D9 call 0x0013BFC0
    c.ecx = c.esp;  // 0051C7DE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0051C7E0 mov [esp+0x14], esp
    Push(c, 0x80026Cu);  // 0051C7E4 push 0x80026C
    CallAt(c, 0x0011EB50, 0x0051C7EE);  // 0051C7E9 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0051C7F3);  // 0051C7EE call 0x0013BFC0
    W32(c.esp + 0x14u, c.esp);  // 0051C7F3 mov [esp+0x14], esp
    c.eax = c.esp;  // 0051C7F7 mov eax, esp
    Push(c, c.ecx);  // 0051C7F9 push ecx
    c.ecx = c.esp;  // 0051C7FA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0051C7FC mov [esp+0x18], esp
    c.ebx = 0u;  // 0051C800 xor ebx, ebx
    Push(c, 0x801C2Cu);  // 0051C802 push 0x801C2C
    W32(c.eax, c.ebx);  // 0051C807 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x0051C80E);  // 0051C809 call 0x0011EB50
    Push(c, c.ecx);  // 0051C80E push ecx
    c.ecx = R32(c.esp + 0x40u);  // 0051C80F mov ecx, [esp+0x40]
    c.eax = c.esp;  // 0051C813 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0051C815 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0051C819 mov [eax], ecx
    CallAt(c, 0x005158C0, 0x0051C820);  // 0051C81B call 0x005158C0
    c.eax = R32(0x921DBCu);  // 0051C820 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 0051C825 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0051C82A jz 0x0051C831
        c.eax = c.eax + 0x4u;  // 0051C82C add eax, 0x04
        goto loc_0051C833;  // 0051C82F jmp 0x0051C833
    }
    c.eax = 0u;  // 0051C831 xor eax, eax
loc_0051C833:
    c.eax = R32(c.eax);  // 0051C833 mov eax, [eax]
    Push(c, 0x7CA07B73u);  // 0051C835 push 0x7CA07B73
    Push(c, c.eax);  // 0051C83A push eax
    CallAt(c, R32(0x9221A4u), 0x0051C841);  // 0051C83B call [0x009221A4]
    Push(c, 0x40400000u);  // 0051C841 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0051C84B);  // 0051C846 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0051C84B add esp, 0x0C
    W32(c.esp + 0x18u, c.ebx);  // 0051C84E mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0051C852 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0051C856 mov [esp+0x20], ebx
    Push(c, 0x832084u);  // 0051C85A push 0x832084
    c.ecx = c.esp + 0x38u;  // 0051C85F lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.ebx);  // 0051C863 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0051C86C);  // 0051C867 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 0051C86C lea edx, [esp+0x34]
    Push(c, c.edx);  // 0051C870 push edx
    c.eax = c.esp + 0x1Cu;  // 0051C871 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0051C875 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0051C876 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9223D0u), 0x0051C881);  // 0051C87B call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0051C881 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0051C884 lea ecx, [esp+0x34]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0051C888 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0051C891);  // 0051C88C call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0051C891 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0051C895 xor eax, eax
    c.esi = 0u;  // 0051C897 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0051C89B setnle al
    if (c.eax == c.ebx) goto loc_0051C936;  // 0051C8A0 jz 0x0051C936
loc_0051C8A6:
    if (c.esi < c.ecx) {  // 0051C8A8 jnb 0x0051C8B3
        c.ecx = R32(c.esp + 0x18u);  // 0051C8AA mov ecx, [esp+0x18]
        c.eax = c.ecx + c.esi * 4;  // 0051C8AE lea eax, [ecx+esi*4]
        goto loc_0051C8CB;  // 0051C8B1 jmp 0x0051C8CB
    }
    c.eax = c.esi + 0x1u;  // 0051C8B3 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0051C8B6 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0051C8B9 push edx
    Push(c, c.eax);  // 0051C8BA push eax
    c.ecx = c.esp + 0x20u;  // 0051C8BB lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0051C8C4);  // 0051C8BF call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0051C8C4 mov eax, [esp+0x18]
    c.eax = c.eax + c.esi * 4;  // 0051C8C8 lea eax, [eax+esi*4]
loc_0051C8CB:
    c.ecx = R32(0x921DBCu);  // 0051C8CB mov ecx, [0x00921DBC]
    c.eax = R32(c.eax);  // 0051C8D1 mov eax, [eax]
    if (c.eax == R32(c.ecx + 0x974u)) goto loc_0051C922;  // 0051C8D9 jz 0x0051C922
    if (c.eax == R32(c.ecx + 0x880u)) goto loc_0051C922;  // 0051C8E1 jz 0x0051C922
    if (c.eax == R32(0x921DD0u)) goto loc_0051C922;  // 0051C8E9 jz 0x0051C922
    LoadSS(c, 0, R32(0x83EBA8u));  // 0051C8EB movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x10u;  // 0051C8F3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051C8F7 push ecx
    c.edx = c.esp + 0x38u;  // 0051C8F8 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0051C8FC push edx
    Push(c, c.ecx);  // 0051C8FD push ecx
    c.ecx = c.esp;  // 0051C8FE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0051C900 mov [esp+0x20], esp
    Push(c, 0x4F4250u);  // 0051C904 push 0x4F4250
    Push(c, c.ebx);  // 0051C909 push ebx
    Push(c, c.ebx);  // 0051C90A push ebx
    Push(c, c.ebx);  // 0051C90B push ebx
    Push(c, c.ebx);  // 0051C90C push ebx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0051C90D movss [esp+0x30], xmm0
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0051C913 mov byte ptr [esp+0x54], 0x01
    W32(c.ecx, c.eax);  // 0051C918 mov [ecx], eax
    CallAt(c, 0x004B0B70, 0x0051C91F);  // 0051C91A call 0x004B0B70
    c.esp = c.esp + 0x20u;  // 0051C91F add esp, 0x20
loc_0051C922:
    c.ecx = R32(c.esp + 0x20u);  // 0051C922 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 0051C926 inc esi
    c.eax = 0u;  // 0051C927 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0051C92B setl al
    if (c.eax != c.ebx) goto loc_0051C8A6;  // 0051C930 jnz 0x0051C8A6
loc_0051C936:
    Push(c, 0x83208Cu);  // 0051C936 push 0x83208C
    c.ecx = c.esp + 0x38u;  // 0051C93B lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0051C944);  // 0051C93F call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 0051C944 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0051C948 push eax
    c.ecx = c.esp + 0x1Cu;  // 0051C949 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0051C94D push ecx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0051C94E mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9223D0u), 0x0051C959);  // 0051C953 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0051C959 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0051C95C lea ecx, [esp+0x34]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0051C960 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0051C969);  // 0051C964 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0051C969 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0051C96D xor eax, eax
    c.esi = 0u;  // 0051C96F xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0051C973 setnle al
    if (c.eax == c.ebx) goto loc_0051C9F8;  // 0051C978 jz 0x0051C9F8
    LoadSS(c, 0, R32(0x83ECE8u));  // 0051C97A movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0051C982 movss [esp+0x34], xmm0
    c.ebp = R32(c.esp + 0x34u);  // 0051C988 mov ebp, [esp+0x34]
    c.esp = c.esp;  // 0051C98C lea esp, [esp]
loc_0051C990:
    if (c.esi >= c.ecx) {  // 0051C992 jb 0x0051C9A5
        c.eax = c.esi + 0x1u;  // 0051C994 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0051C997 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0051C99A push ecx
        Push(c, c.eax);  // 0051C99B push eax
        c.ecx = c.esp + 0x20u;  // 0051C99C lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0051C9A5);  // 0051C9A0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 0051C9A5 mov edx, [esp+0x18]
    c.edi = R32(c.edx + c.esi * 4);  // 0051C9A9 mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 0051C9AC lea eax, [edx+esi*4]
    Push(c, 0x14u);  // 0051C9AF push 0x14
    CallAt(c, R32(0x922928u), 0x0051C9B7);  // 0051C9B1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051C9B7 add esp, 0x04
    if (c.eax != c.ebx) {  // 0051C9BC jz 0x0051C9D7
        W32(c.eax, 0x7F8FA0u);  // 0051C9BE mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x4F4250u);  // 0051C9C4 mov dword ptr [eax+0x04], 0x4F4250
        W32(c.eax + 0x8u, c.edi);  // 0051C9CB mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 0051C9CE mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ebp);  // 0051C9D2 mov [eax+0x10], ebp
        goto loc_0051C9D9;  // 0051C9D5 jmp 0x0051C9D9
    }
    c.eax = 0u;  // 0051C9D7 xor eax, eax
loc_0051C9D9:
    Push(c, c.ebx);  // 0051C9D9 push ebx
    Push(c, c.eax);  // 0051C9DA push eax
    Push(c, c.edi);  // 0051C9DB push edi
    Push(c, c.ebx);  // 0051C9DC push ebx
    Push(c, c.ebx);  // 0051C9DD push ebx
    Push(c, c.ebx);  // 0051C9DE push ebx
    CallAt(c, R32(0x92216Cu), 0x0051C9E5);  // 0051C9DF call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 0051C9E5 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0051C9E9 add esp, 0x18
    c.esi = c.esi + 1u;  // 0051C9EC inc esi
    c.eax = 0u;  // 0051C9ED xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0051C9F1 setl al
    if (c.eax != c.ebx) goto loc_0051C990;  // 0051C9F6 jnz 0x0051C990
loc_0051C9F8:
    Push(c, 0x40400000u);  // 0051C9F8 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0051CA02);  // 0051C9FD call 0x0011E4F0
    CallAt(c, 0x004F03E0, 0x0051CA07);  // 0051CA02 call 0x004F03E0
    W32(c.esp + 0x38u, c.esp);  // 0051CA07 mov [esp+0x38], esp
    c.eax = c.esp;  // 0051CA0B mov eax, esp
    Push(c, c.ecx);  // 0051CA0D push ecx
    c.ecx = c.esp;  // 0051CA0E mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051CA10 mov [esp+0x3C], esp
    Push(c, 0x801C10u);  // 0051CA14 push 0x801C10
    W8(c.eax, uint8_t(0x1u));  // 0051CA19 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0051CA21);  // 0051CA1C call 0x0011EB50
    Push(c, c.ecx);  // 0051CA21 push ecx
    c.ecx = R32(0x921DBCu);  // 0051CA22 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0051CA28 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 0051CA2E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0051CA30 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0051CA34 mov [eax], edx
    CallAt(c, 0x004F4900, 0x0051CA3B);  // 0051CA36 call 0x004F4900
    Push(c, 0x3DCCCCCDu);  // 0051CA3B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0051CA45);  // 0051CA40 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0051CA45 add esp, 0x0C
    W32(c.esp + 0x38u, c.esp);  // 0051CA48 mov [esp+0x38], esp
    c.eax = c.esp;  // 0051CA4C mov eax, esp
    Push(c, c.ecx);  // 0051CA4E push ecx
    c.ecx = c.esp;  // 0051CA4F mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051CA51 mov [esp+0x3C], esp
    Push(c, 0x801BF4u);  // 0051CA55 push 0x801BF4
    W8(c.eax, uint8_t(0x1u));  // 0051CA5A mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0051CA62);  // 0051CA5D call 0x0011EB50
    Push(c, c.ecx);  // 0051CA62 push ecx
    c.ecx = R32(0x921DBCu);  // 0051CA63 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 0051CA69 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0051CA6F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0051CA71 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0051CA75 mov [eax], edx
    CallAt(c, 0x004F4900, 0x0051CA7C);  // 0051CA77 call 0x004F4900
    Push(c, 0x3F400000u);  // 0051CA7C push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0051CA86);  // 0051CA81 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0051CA86 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 0051CA8B add esp, 0x10
    if (c.eax != c.ebx) {  // 0051CA90 jz 0x0051CA97
        c.eax = c.eax + 0x4u;  // 0051CA92 add eax, 0x04
        goto loc_0051CA99;  // 0051CA95 jmp 0x0051CA99
    }
    c.eax = 0u;  // 0051CA97 xor eax, eax
loc_0051CA99:
    c.esi = R32(c.eax);  // 0051CA99 mov esi, [eax]
    Push(c, 0xCu);  // 0051CA9B push 0x0C
    CallAt(c, R32(0x922928u), 0x0051CAA3);  // 0051CA9D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051CAA3 add esp, 0x04
    if (c.eax != c.ebx) {  // 0051CAA8 jz 0x0051CABC
        W32(c.eax, 0x7F5BA0u);  // 0051CAAA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x517060u);  // 0051CAB0 mov dword ptr [eax+0x04], 0x517060
        W32(c.eax + 0x8u, c.esi);  // 0051CAB7 mov [eax+0x08], esi
        goto loc_0051CABE;  // 0051CABA jmp 0x0051CABE
    }
    c.eax = 0u;  // 0051CABC xor eax, eax
loc_0051CABE:
    Push(c, c.ebx);  // 0051CABE push ebx
    Push(c, c.eax);  // 0051CABF push eax
    Push(c, c.esi);  // 0051CAC0 push esi
    Push(c, c.ebx);  // 0051CAC1 push ebx
    Push(c, c.ebx);  // 0051CAC2 push ebx
    Push(c, c.ebx);  // 0051CAC3 push ebx
    CallAt(c, R32(0x92216Cu), 0x0051CACA);  // 0051CAC4 call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 0051CACA mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0051CACE add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0051CAD3 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 0051CADB jz 0x0051CAE6
        Push(c, c.eax);  // 0051CADD push eax
        CallAt(c, 0x002F5E10, 0x0051CAE3);  // 0051CADE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0051CAE3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 0051CAE6 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0051CAEA pop edi
    c.esi = Pop(c);  // 0051CAEB pop esi
    c.ebp = Pop(c);  // 0051CAEC pop ebp
    W32(c.fs_base, c.ecx);  // 0051CAED mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051CAF4 pop ebx
    c.esp = c.esp + 0x20u;  // 0051CAF5 add esp, 0x20
    return Ret(c);  // 0051CAF8 ret
}

// BroLvl_kasserine_pass_WaitTillLoop_51E570 (0051E570): a piece of FUN_0051e400 (+0x170); calls Scr_AddThreadImport, DynArray_Resize, FUN_004f95e0, Scr_WaitTill, Scr_Wait, Scr_StartThread_ent_ent_PROLOGUE; the script interface's 0x9228CC, 0x922B94, 0x922890, 0x922570, 0x92255C, 0x922B90, 0x922B20, 0x922558; a loop
void BroLvl_kasserine_pass_WaitTillLoop_51E570(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x921DBCu);  // 0051E570 mov ecx, [0x00921DBC]
    c.esp = c.esp - 0x1Cu;  // 0051E576 sub esp, 0x1C
    ua = c.ecx;
    Push(c, c.ebx);  // 0051E57B push ebx
    Push(c, c.ebp);  // 0051E57C push ebp
    Push(c, c.esi);  // 0051E57D push esi
    Push(c, c.edi);  // 0051E57E push edi
    if (ua != 0) {  // 0051E57F jz 0x0051E586
        c.ecx = c.ecx + 0x4u;  // 0051E581 add ecx, 0x04
        goto loc_0051E588;  // 0051E584 jmp 0x0051E588
    }
    c.ecx = 0u;  // 0051E586 xor ecx, ecx
loc_0051E588:
    Push(c, c.ecx);  // 0051E588 push ecx
    c.ecx = R32(c.ecx);  // 0051E589 mov ecx, [ecx]
    c.eax = c.esp;  // 0051E58B mov eax, esp
    Push(c, 0x51C780u);  // 0051E58D push 0x51C780
    Push(c, 0x0u);  // 0051E592 push 0x00
    Push(c, 0x0u);  // 0051E594 push 0x00
    Push(c, 0x0u);  // 0051E596 push 0x00
    Push(c, 0x0u);  // 0051E598 push 0x00
    W32(c.eax, c.ecx);  // 0051E59A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0051E5A1);  // 0051E59C call 0x0011A910
    c.edx = R32(0x922EC0u);  // 0051E5A1 mov edx, [0x00922EC0]
    c.esp = c.esp + 0x18u;  // 0051E5A7 add esp, 0x18
    Push(c, c.edx);  // 0051E5AA push edx
    Push(c, c.ecx);  // 0051E5AB push ecx
    c.eax = c.esp;  // 0051E5AC mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0051E5AE mov byte ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 0051E5B1 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0051E5B9 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 0051E5BF mov eax, [esp+0x18]
    Push(c, c.eax);  // 0051E5C3 push eax
    Push(c, c.ecx);  // 0051E5C4 push ecx
    c.eax = c.esp;  // 0051E5C5 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0051E5C7 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 0051E5CA push ecx
    c.eax = c.esp;  // 0051E5CB mov eax, esp
    c.ebx = 0x1u;  // 0051E5CD mov ebx, 0x01
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0051E5D2 mov byte ptr [eax], bl
    Push(c, c.ecx);  // 0051E5D4 push ecx
    c.ecx = R32(0x921DBCu);  // 0051E5D5 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9B4u);  // 0051E5DB mov edx, [ecx+0x9B4]
    c.eax = c.esp;  // 0051E5E1 mov eax, esp
    W32(c.eax, c.edx);  // 0051E5E3 mov [eax], edx
    c.esi = R32(0x921DBCu);  // 0051E5E5 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x968u);  // 0051E5EB mov eax, [esi+0x968]
    c.esi = c.esi + 0x960u;  // 0051E5F1 add esi, 0x960
    if (int32_t(c.eax) == 0) {  // 0051E5F9 jnbe 0x0051E605
        Push(c, 0x4u);  // 0051E5FB push 0x04
        Push(c, c.ebx);  // 0051E5FD push ebx
        c.ecx = c.esi;  // 0051E5FE mov ecx, esi
        CallAt(c, 0x00015A90, 0x0051E605);  // 0051E600 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0051E605 mov esi, [esi]
    Push(c, c.ecx);  // 0051E607 push ecx
    c.ecx = R32(c.esi);  // 0051E608 mov ecx, [esi]
    c.eax = c.esp;  // 0051E60A mov eax, esp
    W32(c.eax, c.ecx);  // 0051E60C mov [eax], ecx
    CallAt(c, 0x004F95E0, 0x0051E613);  // 0051E60E call 0x004F95E0
    c.esi = R32(0x921DBCu);  // 0051E613 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x968u);  // 0051E619 mov eax, [esi+0x968]
    c.esi = c.esi + 0x960u;  // 0051E61F add esi, 0x960
    c.esp = c.esp + 0x1Cu;  // 0051E625 add esp, 0x1C
    ua = c.eax;
    c.edi = 0x65544C4u;  // 0051E62A mov edi, 0x65544C4
    if (int32_t(ua) == 0) {  // 0051E62F jnbe 0x0051E63B
        Push(c, 0x4u);  // 0051E631 push 0x04
        Push(c, c.ebx);  // 0051E633 push ebx
        c.ecx = c.esi;  // 0051E634 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0051E63B);  // 0051E636 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0051E63B mov esi, [esi]
    c.edx = R32(c.esi);  // 0051E63D mov edx, [esi]
    Push(c, c.edi);  // 0051E63F push edi
    Push(c, c.ecx);  // 0051E640 push ecx
    c.eax = c.esp;  // 0051E641 mov eax, esp
    W32(c.eax, c.edx);  // 0051E643 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0051E64A);  // 0051E645 call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 0051E64A xorps xmm0, xmm0
    c.esi = R32(0x921DBCu);  // 0051E64D mov esi, [0x00921DBC]
    c.esi = c.esi + 0x960u;  // 0051E653 add esi, 0x960
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0051E659 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0051E65F movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0051E665 movss [esp+0x24], xmm0
    c.eax = R32(c.esi + 0x8u);  // 0051E66B mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 0051E66E add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 0051E673 jnbe 0x0051E67F
        Push(c, 0x4u);  // 0051E675 push 0x04
        Push(c, c.ebx);  // 0051E677 push ebx
        c.ecx = c.esi;  // 0051E678 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0051E67F);  // 0051E67A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0051E67F mov esi, [esi]
    c.eax = R32(c.esi);  // 0051E681 mov eax, [esi]
    c.ecx = R32(0x921DBCu);  // 0051E683 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9B4u);  // 0051E689 mov ecx, [ecx+0x9B4]
    c.edx = c.esp + 0x14u;  // 0051E68F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051E693 push edx
    Push(c, c.eax);  // 0051E694 push eax
    Push(c, c.ecx);  // 0051E695 push ecx
    CallAt(c, R32(0x9228CCu), 0x0051E69C);  // 0051E696 call [0x009228CC]
    Push(c, 0x40200000u);  // 0051E69C push 0x40200000
    CallAt(c, 0x0011E4F0, 0x0051E6A6);  // 0051E6A1 call 0x0011E4F0
    c.esi = R32(0x921DBCu);  // 0051E6A6 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x968u);  // 0051E6AC mov eax, [esi+0x968]
    c.esi = c.esi + 0x960u;  // 0051E6B2 add esi, 0x960
    c.esp = c.esp + 0x10u;  // 0051E6B8 add esp, 0x10
    if (c.eax <= c.ebx) {  // 0051E6BD jnbe 0x0051E6CA
        Push(c, 0x5u);  // 0051E6BF push 0x05
        Push(c, 0x2u);  // 0051E6C1 push 0x02
        c.ecx = c.esi;  // 0051E6C3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0051E6CA);  // 0051E6C5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0051E6CA mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0051E6CC add eax, 0x04
    c.eax = R32(c.eax);  // 0051E6CF mov eax, [eax]
    Push(c, 0xAu);  // 0051E6D1 push 0x0A
    Push(c, c.eax);  // 0051E6D3 push eax
    CallAt(c, R32(0x922B94u), 0x0051E6DA);  // 0051E6D4 call [0x00922B94]
    c.ecx = R32(0x922EC0u);  // 0051E6DA mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 0051E6E0 add esp, 0x08
    Push(c, c.ecx);  // 0051E6E3 push ecx
    Push(c, c.ecx);  // 0051E6E4 push ecx
    c.eax = c.esp;  // 0051E6E5 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0051E6E7 mov byte ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 0051E6EA movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0051E6F2 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 0051E6F8 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0051E6FC push edx
    Push(c, c.ecx);  // 0051E6FD push ecx
    c.eax = c.esp;  // 0051E6FE mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0051E700 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 0051E703 push ecx
    c.eax = c.esp;  // 0051E704 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0051E706 mov byte ptr [eax], bl
    c.esi = R32(0x921DBCu);  // 0051E708 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x968u);  // 0051E70E mov eax, [esi+0x968]
    c.esi = c.esi + 0x960u;  // 0051E714 add esi, 0x960
    if (c.eax <= c.ebx) {  // 0051E71C jnbe 0x0051E729
        Push(c, 0x5u);  // 0051E71E push 0x05
        Push(c, 0x2u);  // 0051E720 push 0x02
        c.ecx = c.esi;  // 0051E722 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0051E729);  // 0051E724 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0051E729 mov eax, [esi]
    Push(c, c.ecx);  // 0051E72B push ecx
    c.eax = c.eax + 0x4u;  // 0051E72C add eax, 0x04
    c.eax = R32(c.eax);  // 0051E72F mov eax, [eax]
    c.ecx = c.esp;  // 0051E731 mov ecx, esp
    W32(c.ecx, c.eax);  // 0051E733 mov [ecx], eax
    Push(c, c.ecx);  // 0051E735 push ecx
    c.ecx = R32(0x921DBCu);  // 0051E736 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9B4u);  // 0051E73C mov edx, [ecx+0x9B4]
    c.eax = c.esp;  // 0051E742 mov eax, esp
    W32(c.eax, c.edx);  // 0051E744 mov [eax], edx
    CallAt(c, 0x004F95E0, 0x0051E74B);  // 0051E746 call 0x004F95E0
    Push(c, 0x40000000u);  // 0051E74B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0051E755);  // 0051E750 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0051E755 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9B4u);  // 0051E75A mov eax, [eax+0x9B4]
    Push(c, 0x447A0000u);  // 0051E760 push 0x447A0000
    Push(c, 0x0u);  // 0051E765 push 0x00
    Push(c, c.eax);  // 0051E767 push eax
    CallAt(c, R32(0x922890u), 0x0051E76E);  // 0051E768 call [0x00922890]
    Push(c, 0x0u);  // 0051E76E push 0x00
    CallAt(c, 0x0011E4F0, 0x0051E775);  // 0051E770 call 0x0011E4F0
    c.ecx = R32(0x921DBCu);  // 0051E775 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9B4u);  // 0051E77B mov eax, [ecx+0x9B4]
    Push(c, c.eax);  // 0051E781 push eax
    CallAt(c, R32(0x922570u), 0x0051E788);  // 0051E782 call [0x00922570]
    c.edx = R32(0x921DBCu);  // 0051E788 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9B4u);  // 0051E78E mov eax, [edx+0x9B4]
    Push(c, c.ebx);  // 0051E794 push ebx
    Push(c, c.eax);  // 0051E795 push eax
    CallAt(c, R32(0x92255Cu), 0x0051E79C);  // 0051E796 call [0x0092255C]
    Push(c, 0x0u);  // 0051E79C push 0x00
    CallAt(c, 0x0011E4F0, 0x0051E7A3);  // 0051E79E call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0051E7A3 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9B4u);  // 0051E7A8 mov ecx, [eax+0x9B4]
    c.esp = c.esp + 0x40u;  // 0051E7AE add esp, 0x40
    Push(c, 0x2BCu);  // 0051E7B1 push 0x2BC
    Push(c, c.ecx);  // 0051E7B6 push ecx
    CallAt(c, R32(0x922B94u), 0x0051E7BD);  // 0051E7B7 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0051E7BD add esp, 0x08
    c.edi = 0u;  // 0051E7C0 xor edi, edi
    c.esi = c.ebx;  // 0051E7C2 mov esi, ebx
    W32(c.esp + 0x10u, 0x4u);  // 0051E7C4 mov dword ptr [esp+0x10], 0x04
    c.esp = c.esp;  // 0051E7CC lea esp, [esp]
loc_0051E7D0:
    c.ebx = R32(0x921DBCu);  // 0051E7D0 mov ebx, [0x00921DBC]
    c.eax = R32(c.ebx + 0x968u);  // 0051E7D6 mov eax, [ebx+0x968]
    c.ebx = c.ebx + 0x960u;  // 0051E7DC add ebx, 0x960
    c.ebp = c.esi - 0x1u;  // 0051E7E2 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 0051E7E7 jb 0x0051E7F5
        c.edx = c.esi + 0x3u;  // 0051E7E9 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0051E7EC push edx
        Push(c, c.esi);  // 0051E7ED push esi
        c.ecx = c.ebx;  // 0051E7EE mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0051E7F5);  // 0051E7F0 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0051E7F5 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0051E7F7 add eax, edi
    c.eax = R32(c.eax);  // 0051E7F9 mov eax, [eax]
    Push(c, c.eax);  // 0051E7FB push eax
    CallAt(c, R32(0x922B90u), 0x0051E802);  // 0051E7FC call [0x00922B90]
    c.ecx = 0u;  // 0051E802 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0051E804 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0051E809 setnle cl
    c.eax = c.ecx;  // 0051E80C mov eax, ecx
    if (c.eax != 0) {  // 0051E810 jz 0x0051E862
        c.ebx = R32(0x921DBCu);  // 0051E812 mov ebx, [0x00921DBC]
        c.eax = R32(c.ebx + 0x968u);  // 0051E818 mov eax, [ebx+0x968]
        c.ebx = c.ebx + 0x960u;  // 0051E81E add ebx, 0x960
        if (c.ebp >= c.eax) {  // 0051E826 jb 0x0051E834
            c.edx = c.esi + 0x3u;  // 0051E828 lea edx, [esi+0x03]
            Push(c, c.edx);  // 0051E82B push edx
            Push(c, c.esi);  // 0051E82C push esi
            c.ecx = c.ebx;  // 0051E82D mov ecx, ebx
            CallAt(c, 0x00015A90, 0x0051E834);  // 0051E82F call 0x00015A90
        }
        c.ecx = R32(0x921DBCu);  // 0051E834 mov ecx, [0x00921DBC]
        c.eax = R32(c.ebx);  // 0051E83A mov eax, [ebx]
        c.edx = R32(c.eax + c.edi * 1);  // 0051E83C mov edx, [eax+edi*1]
        c.ecx = c.ecx + 0x9B4u;  // 0051E83F add ecx, 0x9B4
        Push(c, c.ecx);  // 0051E845 push ecx
        Push(c, c.ecx);  // 0051E846 push ecx
        c.ecx = c.esp;  // 0051E847 mov ecx, esp
        Push(c, 0x500000u);  // 0051E849 push 0x500000
        Push(c, 0x0u);  // 0051E84E push 0x00
        Push(c, 0x0u);  // 0051E850 push 0x00
        c.eax = c.eax + c.edi;  // 0051E852 add eax, edi
        Push(c, 0x0u);  // 0051E854 push 0x00
        Push(c, 0x0u);  // 0051E856 push 0x00
        W32(c.ecx, c.edx);  // 0051E858 mov [ecx], edx
        CallAt(c, 0x0045A6D0, 0x0051E85F);  // 0051E85A call 0x0045A6D0
        c.esp = c.esp + 0x1Cu;  // 0051E85F add esp, 0x1C
    }
    c.eax = R32(c.esp + 0x10u);  // 0051E862 mov eax, [esp+0x10]
    c.esi = c.esi + 1u;  // 0051E866 inc esi
    c.edi = c.edi + 0x4u;  // 0051E867 add edi, 0x04
    c.eax = c.eax - 1u;  // 0051E86A dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 0051E86B mov [esp+0x10], eax
    if (ua != 0) goto loc_0051E7D0;  // 0051E86F jnz 0x0051E7D0
    Push(c, 0x3FC00000u);  // 0051E875 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0051E87F);  // 0051E87A call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0051E87F mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9B4u);  // 0051E884 mov ecx, [eax+0x9B4]
    Push(c, c.ecx);  // 0051E88A push ecx
    CallAt(c, R32(0x922B90u), 0x0051E891);  // 0051E88B call [0x00922B90]
    c.esp = c.esp + 0x8u;  // 0051E891 add esp, 0x08
    if (int32_t(c.eax) > 0) {  // 0051E896 jle 0x0051E900
        c.edx = R32(0x921DBCu);  // 0051E898 mov edx, [0x00921DBC]
        c.eax = R32(c.edx + 0x9B4u);  // 0051E89E mov eax, [edx+0x9B4]
        Push(c, c.eax);  // 0051E8A4 push eax
        c.ecx = c.esp + 0x24u;  // 0051E8A5 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0051E8A9 push ecx
        CallAt(c, R32(0x922B20u), 0x0051E8B0);  // 0051E8AA call [0x00922B20]
        c.edx = R32(c.eax);  // 0051E8B0 mov edx, [eax]
        W32(c.esp + 0x1Cu, c.edx);  // 0051E8B2 mov [esp+0x1C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0051E8B6 mov ecx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 0051E8B9 mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x8u);  // 0051E8BD mov edx, [eax+0x08]
        c.eax = R32(0x921DBCu);  // 0051E8C0 mov eax, [0x00921DBC]
        W32(c.esp + 0x24u, c.edx);  // 0051E8C5 mov [esp+0x24], edx
        c.ecx = R32(c.eax + 0x9B4u);  // 0051E8C9 mov ecx, [eax+0x9B4]
        Push(c, c.ecx);  // 0051E8CF push ecx
        CallAt(c, R32(0x922B90u), 0x0051E8D6);  // 0051E8D0 call [0x00922B90]
        c.esp = c.esp + 0xCu;  // 0051E8D6 add esp, 0x0C
        c.eax = c.eax + 0x64u;  // 0051E8D9 add eax, 0x64
        c.edx = c.esp + 0x14u;  // 0051E8DC lea edx, [esp+0x14]
        Push(c, c.edx);  // 0051E8E0 push edx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0051E8E1 cvtsi2ss xmm0, eax
        c.eax = R32(0x921DBCu);  // 0051E8E5 mov eax, [0x00921DBC]
        Push(c, c.ecx);  // 0051E8EA push ecx
        c.ecx = R32(c.eax + 0x9B4u);  // 0051E8EB mov ecx, [eax+0x9B4]
        W32(c.esp, c.xmm[0].u[0]);  // 0051E8F1 movss [esp], xmm0
        Push(c, c.ecx);  // 0051E8F6 push ecx
        CallAt(c, R32(0x922558u), 0x0051E8FD);  // 0051E8F7 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0051E8FD add esp, 0x0C
    }
    c.edi = Pop(c);  // 0051E900 pop edi
    c.esi = Pop(c);  // 0051E901 pop esi
    c.ebp = Pop(c);  // 0051E902 pop ebp
    c.ebx = Pop(c);  // 0051E903 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0051E904 add esp, 0x1C
    return Ret(c);  // 0051E907 ret
}

// BroLvl_kasserine_pass_TigerAltPath_WaitTillLoop_5223E0 (005223E0): the texts targetname, tiger_alt_path, tiger_return_path, tiger_wait_node, tiger_alt_path_end, e3_panzeriv_blocking_tiger; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, DynArray_Resize, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitFrames; the script interface's 0x9221D0, 0x9221C4, 0x922888, 0x922530, 0x922884, 0x922928, 0x922168, 0x92218C; a loop; an SEH frame
void BroLvl_kasserine_pass_TigerAltPath_WaitTillLoop_5223E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005223E0 push 0xFFFFFFFF
    Push(c, 0x348A02u);  // 005223E2 push 0x348A02
    c.eax = R32(c.fs_base);  // 005223E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005223ED push eax
    W32(c.fs_base, c.esp);  // 005223EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005223F5 sub esp, 0x18
    Push(c, c.ebx);  // 005223F8 push ebx
    Push(c, c.ebp);  // 005223F9 push ebp
    Push(c, c.esi);  // 005223FA push esi
    Push(c, c.edi);  // 005223FB push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 005223FC or edi, 0xFFFFFFFF
    Push(c, 0x82DDA8u);  // 005223FF push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00522404 lea ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.edi);  // 00522408 mov [esp+0x24], edi
    W32(c.esp + 0x18u, c.edi);  // 0052240C mov [esp+0x18], edi
    W32(c.esp + 0x14u, c.edi);  // 00522410 mov [esp+0x14], edi
    W32(c.esp + 0x28u, c.edi);  // 00522414 mov [esp+0x28], edi
    CallAt(c, 0x0011EB50, 0x0052241D);  // 00522418 call 0x0011EB50
    c.esi = 0u;  // 0052241D xor esi, esi
    Push(c, 0x801F68u);  // 0052241F push 0x801F68
    c.ecx = c.esp + 0x1Cu;  // 00522424 lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.esi);  // 00522428 mov [esp+0x34], esi
    CallAt(c, 0x0011EB50, 0x00522431);  // 0052242C call 0x0011EB50
    Push(c, c.esi);  // 00522431 push esi
    Push(c, c.esi);  // 00522432 push esi
    c.eax = c.esp + 0x24u;  // 00522433 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00522437 push eax
    c.ecx = c.esp + 0x24u;  // 00522438 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0052243C push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0052243D mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221D0u), 0x00522448);  // 00522442 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00522448 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0052244B lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 0052244F mov [esp+0x20], eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00522453 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x0052245D);  // 00522458 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0052245D lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.edi);  // 00522461 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0052246A);  // 00522465 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0052246A push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0052246F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00522478);  // 00522473 call 0x0011EB50
    c.ebx = 0x2u;  // 00522478 mov ebx, 0x02
    Push(c, 0x801F54u);  // 0052247D push 0x801F54
    c.ecx = c.esp + 0x20u;  // 00522482 lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.ebx);  // 00522486 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0052248F);  // 0052248A call 0x0011EB50
    Push(c, c.esi);  // 0052248F push esi
    Push(c, c.esi);  // 00522490 push esi
    c.edx = c.esp + 0x20u;  // 00522491 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00522495 push edx
    c.eax = c.esp + 0x28u;  // 00522496 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0052249A push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0052249B mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221D0u), 0x005224A6);  // 005224A0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005224A6 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 005224A9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 005224AD mov [esp+0x14], eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005224B1 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005224BA);  // 005224B5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005224BA lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 005224BE mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005224C7);  // 005224C2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005224C7 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005224CC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005224D5);  // 005224D0 call 0x0011EB50
    c.ebx = 0x4u;  // 005224D5 mov ebx, 0x04
    Push(c, 0x801F44u);  // 005224DA push 0x801F44
    c.ecx = c.esp + 0x20u;  // 005224DF lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.ebx);  // 005224E3 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x005224EC);  // 005224E7 call 0x0011EB50
    Push(c, c.esi);  // 005224EC push esi
    Push(c, c.esi);  // 005224ED push esi
    c.ecx = c.esp + 0x20u;  // 005224EE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005224F2 push ecx
    c.edx = c.esp + 0x28u;  // 005224F3 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005224F7 push edx
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 005224F8 mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x9221D0u), 0x00522503);  // 005224FD call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00522503 add esp, 0x10
    W32(c.esp + 0x10u, c.eax);  // 00522506 mov [esp+0x10], eax
    c.ecx = c.esp + 0x1Cu;  // 0052250A lea ecx, [esp+0x1C]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0052250E mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00522517);  // 00522512 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00522517 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 0052251B mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00522524);  // 0052251F call 0x0011D640
    Push(c, 0x82DDA8u);  // 00522524 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00522529 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00522532);  // 0052252D call 0x0011EB50
    c.ebx = 0x6u;  // 00522532 mov ebx, 0x06
    Push(c, 0x801F30u);  // 00522537 push 0x801F30
    c.ecx = c.esp + 0x20u;  // 0052253C lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.ebx);  // 00522540 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00522549);  // 00522544 call 0x0011EB50
    Push(c, c.esi);  // 00522549 push esi
    Push(c, c.esi);  // 0052254A push esi
    c.eax = c.esp + 0x20u;  // 0052254B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0052254F push eax
    c.ecx = c.esp + 0x28u;  // 00522550 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00522554 push ecx
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 00522555 mov byte ptr [esp+0x40], 0x07
    CallAt(c, R32(0x9221D0u), 0x00522560);  // 0052255A call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00522560 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00522563 lea ecx, [esp+0x1C]
    W32(c.esp + 0x24u, c.eax);  // 00522567 mov [esp+0x24], eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0052256B mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00522574);  // 0052256F call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00522574 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 00522578 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00522581);  // 0052257C call 0x0011D640
    Push(c, 0x801F14u);  // 00522581 push 0x801F14
    c.ecx = c.esp + 0x20u;  // 00522586 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0052258F);  // 0052258A call 0x0011EB50
    Push(c, c.esi);  // 0052258F push esi
    Push(c, c.esi);  // 00522590 push esi
    Push(c, c.esi);  // 00522591 push esi
    c.edx = c.esp + 0x28u;  // 00522592 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00522596 push 0xD786B4C
    Push(c, c.edx);  // 0052259B push edx
    W32(c.esp + 0x44u, 0x8u);  // 0052259C mov dword ptr [esp+0x44], 0x08
    CallAt(c, R32(0x9221C4u), 0x005225AA);  // 005225A4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005225AA add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005225AD lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 005225B1 mov [esp+0x18], eax
    W32(c.esp + 0x30u, c.edi);  // 005225B5 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005225BE);  // 005225B9 call 0x0011D640
    c.ebx = R32(c.esp + 0x38u);  // 005225BE mov ebx, [esp+0x38]
    c.eax = c.esp + 0x10u;  // 005225C2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005225C6 push eax
    Push(c, c.ebx);  // 005225C7 push ebx
    CallAt(c, R32(0x922888u), 0x005225CE);  // 005225C8 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 005225CE add esp, 0x08
    c.eax = 0x1EAC1477u;  // 005225D1 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 005225D6 push eax
    Push(c, c.ecx);  // 005225D7 push ecx
    c.eax = c.esp;  // 005225D8 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005225DA mov [esp+0x40], esp
    W32(c.eax, c.ebx);  // 005225DE mov [eax], ebx
    CallAt(c, 0x0011E570, 0x005225E5);  // 005225E0 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 005225E5 mov eax, [0x00921DBC]
    c.ebp = R32(c.eax + 0x890u);  // 005225EA mov ebp, [eax+0x890]
    c.ecx = 0u;  // 005225F0 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005225F2 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 005225F7 setnle cl
    if (c.ecx == 0) goto loc_005226AA;  // 005225FC jz 0x005226AA
loc_00522602:
    c.ebp = c.eax + 0x888u;  // 00522602 lea ebp, [eax+0x888]
    if (c.esi < R32(c.ebp + 0x8u)) {  // 0052260B jnb 0x00522615
        c.ecx = R32(c.ebp);  // 0052260D mov ecx, [ebp]
        c.eax = c.ecx + c.esi * 4;  // 00522610 lea eax, [ecx+esi*4]
        goto loc_0052262A;  // 00522613 jmp 0x0052262A
    }
    c.eax = c.esi + 0x1u;  // 00522615 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00522618 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0052261B push edx
    Push(c, c.eax);  // 0052261C push eax
    c.ecx = c.ebp;  // 0052261D mov ecx, ebp
    CallAt(c, 0x00015A90, 0x00522624);  // 0052261F call 0x00015A90
    c.eax = R32(c.ebp);  // 00522624 mov eax, [ebp]
    c.eax = c.eax + c.esi * 4;  // 00522627 lea eax, [eax+esi*4]
loc_0052262A:
    c.ecx = R32(c.esp + 0x18u);  // 0052262A mov ecx, [esp+0x18]
    c.eax = R32(c.eax);  // 0052262E mov eax, [eax]
    Push(c, c.ecx);  // 00522630 push ecx
    Push(c, c.eax);  // 00522631 push eax
    CallAt(c, R32(0x922530u), 0x00522638);  // 00522632 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00522638 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0052263D jnz 0x00522658
        c.eax = R32(0x921DBCu);  // 0052263F mov eax, [0x00921DBC]
        c.ebp = R32(c.eax + 0x890u);  // 00522644 mov ebp, [eax+0x890]
        c.esi = c.esi + 1u;  // 0052264A inc esi
        c.ecx = 0u;  // 0052264B xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0052264F setl cl
        if (c.ecx != 0) goto loc_00522602;  // 00522654 jnz 0x00522602
        goto loc_005226AA;  // 00522656 jmp 0x005226AA
    }
    c.edx = c.esp + 0x20u;  // 00522658 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0052265C push edx
    c.eax = c.esp + 0x14u;  // 0052265D lea eax, [esp+0x14]
    Push(c, c.eax);  // 00522661 push eax
    Push(c, c.ebx);  // 00522662 push ebx
    CallAt(c, R32(0x922884u), 0x00522669);  // 00522663 call [0x00922884]
    c.ecx = c.esp + 0x1Cu;  // 00522669 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0052266D push ecx
    Push(c, c.ebx);  // 0052266E push ebx
    CallAt(c, R32(0x922888u), 0x00522675);  // 0052266F call [0x00922888]
    c.esp = c.esp + 0x14u;  // 00522675 add esp, 0x14
    c.eax = 0x1EAC1477u;  // 00522678 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0052267D push eax
    Push(c, c.ecx);  // 0052267E push ecx
    c.eax = c.esp;  // 0052267F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00522681 mov [esp+0x40], esp
    W32(c.eax, c.ebx);  // 00522685 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0052268C);  // 00522687 call 0x0011E570
    Push(c, 0x3F800000u);  // 0052268C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00522696);  // 00522691 call 0x0011E4F0
    c.edx = c.esp + 0x20u;  // 00522696 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0052269A push edx
    c.eax = c.esp + 0x34u;  // 0052269B lea eax, [esp+0x34]
    Push(c, c.eax);  // 0052269F push eax
    Push(c, c.ebx);  // 005226A0 push ebx
    CallAt(c, R32(0x922884u), 0x005226A7);  // 005226A1 call [0x00922884]
    c.esp = c.esp + 0x18u;  // 005226A7 add esp, 0x18
loc_005226AA:
    Push(c, 0x40400000u);  // 005226AA push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005226B4);  // 005226AF call 0x0011E4F0
    Push(c, c.ebx);  // 005226B4 push ebx
    CallAt(c, 0x0011DB20, 0x005226BA);  // 005226B5 call 0x0011DB20
    c.esi = c.eax;  // 005226BA mov esi, eax
    c.esp = c.esp + 0x8u;  // 005226BC add esp, 0x08
    if (c.esi == 0) {  // 005226C1 jnz 0x005226C8
        c.esi = 0x922E94u;  // 005226C3 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 005226C8 push 0xFD2768EA
    c.ecx = c.esi;  // 005226CD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005226D4);  // 005226CF call 0x0011DB70
    if (c.eax == 0) {  // 005226D6 jnz 0x005226E5
        Push(c, c.edi);  // 005226D8 push edi
        Push(c, 0xFD2768EAu);  // 005226D9 push 0xFD2768EA
        c.ecx = c.esi;  // 005226DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005226E5);  // 005226E0 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x14u);  // 005226E5 mov ecx, [esp+0x14]
    Push(c, 0x10u);  // 005226E9 push 0x10
    W32(c.eax, c.ecx);  // 005226EB mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x005226F3);  // 005226ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005226F3 add esp, 0x04
    if (c.eax != 0) {  // 005226F8 jz 0x00522710
        W32(c.eax, 0x7F4ADCu);  // 005226FA mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x5211B0u);  // 00522700 mov dword ptr [eax+0x04], 0x5211B0
        W32(c.eax + 0x8u, c.ebx);  // 00522707 mov [eax+0x08], ebx
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0052270A mov byte ptr [eax+0x0C], 0x00
        goto loc_00522712;  // 0052270E jmp 0x00522712
    }
    c.eax = 0u;  // 00522710 xor eax, eax
loc_00522712:
    Push(c, 0x0u);  // 00522712 push 0x00
    Push(c, c.eax);  // 00522714 push eax
    Push(c, c.ebx);  // 00522715 push ebx
    Push(c, 0x0u);  // 00522716 push 0x00
    Push(c, 0x0u);  // 00522718 push 0x00
    Push(c, 0x0u);  // 0052271A push 0x00
    CallAt(c, R32(0x922168u), 0x00522722);  // 0052271C call [0x00922168]
    c.esp = c.esp + 0x18u;  // 00522722 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0052272B);  // 00522725 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052272D jz 0x00522739
        Push(c, 0x0u);  // 0052272F push 0x00
        CallAt(c, 0x0011E540, 0x00522736);  // 00522731 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 00522736 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00522739 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0052273D pop edi
    c.esi = Pop(c);  // 0052273E pop esi
    c.ebp = Pop(c);  // 0052273F pop ebp
    W32(c.fs_base, c.ecx);  // 00522740 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00522747 pop ebx
    c.esp = c.esp + 0x24u;  // 00522748 add esp, 0x24
    return Ret(c);  // 0052274B ret
}

// BroLvl_kasserine_pass_WaitLoop_5279C0 (005279C0): the texts targetname, e6_mine_node; calls Scr_Wait, ScriptString_FromText, ScrArray_AppendEntityList, ScriptString_Release, DynArray_Resize; the script interface's 0x922928, 0x92216C, 0x922210, 0x922DF4, 0x922D0C, 0x922D24, 0x922B94; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitLoop_5279C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005279C0 push 0xFFFFFFFF
    Push(c, 0x348E45u);  // 005279C2 push 0x348E45
    c.eax = R32(c.fs_base);  // 005279C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005279CD push eax
    W32(c.fs_base, c.esp);  // 005279CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005279D5 sub esp, 0x08
    Push(c, c.ebx);  // 005279D8 push ebx
    Push(c, c.ebp);  // 005279D9 push ebp
    Push(c, c.esi);  // 005279DA push esi
    Push(c, c.edi);  // 005279DB push edi
    Push(c, 0x40400000u);  // 005279DC push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005279E6);  // 005279E1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005279E6 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005279E9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005279EE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005279F7);  // 005279F2 call 0x0011EB50
    c.ebp = 0u;  // 005279F7 xor ebp, ebp
    Push(c, 0x802198u);  // 005279F9 push 0x802198
    c.ecx = c.esp + 0x14u;  // 005279FE lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 00527A02 mov [esp+0x24], ebp
    CallAt(c, 0x0011EB50, 0x00527A0B);  // 00527A06 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 00527A0B mov eax, [0x00921DBC]
    c.eax = c.eax + 0x988u;  // 00527A10 add eax, 0x988
    Push(c, c.eax);  // 00527A15 push eax
    c.ecx = c.esp + 0x18u;  // 00527A16 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00527A1A push ecx
    c.edx = c.esp + 0x18u;  // 00527A1B lea edx, [esp+0x18]
    Push(c, c.edx);  // 00527A1F push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00527A20 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F1B0, 0x00527A2A);  // 00527A25 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 00527A2A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00527A2D lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00527A31 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00527A3B);  // 00527A36 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00527A3B lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00527A3F mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00527A4C);  // 00527A47 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00527A4C mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x990u);  // 00527A51 mov ecx, [eax+0x990]
    W32(c.eax + 0x9ECu, c.ecx);  // 00527A57 mov [eax+0x9EC], ecx
    c.eax = R32(0x921DBCu);  // 00527A5D mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x9ECu);  // 00527A62 mov edx, [eax+0x9EC]
    W32(c.eax + 0x9A4u, c.edx);  // 00527A68 mov [eax+0x9A4], edx
    c.eax = R32(0x921DBCu);  // 00527A6E mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x868u);  // 00527A73 mov ecx, [eax+0x868]
    W32(c.eax + 0x920u, c.ecx);  // 00527A79 mov [eax+0x920], ecx
    c.edx = R32(0x921DBCu);  // 00527A7F mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x4u);  // 00527A85 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 00527A88 push 0x0C
    CallAt(c, R32(0x922928u), 0x00527A90);  // 00527A8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527A90 add esp, 0x04
    if (c.eax != c.ebp) {  // 00527A95 jz 0x00527AA9
        W32(c.eax, 0x7F5BA0u);  // 00527A97 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F6780u);  // 00527A9D mov dword ptr [eax+0x04], 0x4F6780
        W32(c.eax + 0x8u, c.esi);  // 00527AA4 mov [eax+0x08], esi
        goto loc_00527AAB;  // 00527AA7 jmp 0x00527AAB
    }
    c.eax = 0u;  // 00527AA9 xor eax, eax
loc_00527AAB:
    Push(c, c.ebp);  // 00527AAB push ebp
    Push(c, c.eax);  // 00527AAC push eax
    Push(c, c.esi);  // 00527AAD push esi
    Push(c, c.ebp);  // 00527AAE push ebp
    Push(c, c.ebp);  // 00527AAF push ebp
    Push(c, c.ebp);  // 00527AB0 push ebp
    CallAt(c, R32(0x92216Cu), 0x00527AB7);  // 00527AB1 call [0x0092216C]
    c.edi = R32(0x921DBCu);  // 00527AB7 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527ABD mov eax, [edi+0x868]
    c.esp = c.esp + 0x18u;  // 00527AC3 add esp, 0x18
    if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_00527D49;  // 00527AC8 jle 0x00527D49
    c.esi = 0x1u;  // 00527ACE mov esi, 0x01
    goto loc_00527AE0;  // 00527AD3 jmp 0x00527AE0
loc_00527AE0:
    c.eax = R32(c.edi + 0x868u);  // 00527AE0 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527AE6 add edi, 0x860
    c.ebx = c.esi - 0x1u;  // 00527AEC lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 00527AF1 jb 0x00527AFF
        c.eax = c.esi + 0x3u;  // 00527AF3 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00527AF6 push eax
        Push(c, c.esi);  // 00527AF7 push esi
        c.ecx = c.edi;  // 00527AF8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527AFF);  // 00527AFA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527AFF mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 00527B01 add eax, ebp
    c.eax = R32(c.eax);  // 00527B03 mov eax, [eax]
    Push(c, c.eax);  // 00527B05 push eax
    CallAt(c, R32(0x922210u), 0x00527B0C);  // 00527B06 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00527B0C add esp, 0x04
    if (c.eax == 0) goto loc_00527D2E;  // 00527B11 jz 0x00527D2E
    c.edi = R32(0x921DBCu);  // 00527B17 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527B1D mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527B23 add edi, 0x860
    if (c.ebx >= c.eax) {  // 00527B2B jb 0x00527B39
        c.ecx = c.esi + 0x3u;  // 00527B2D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00527B30 push ecx
        Push(c, c.esi);  // 00527B31 push esi
        c.ecx = c.edi;  // 00527B32 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527B39);  // 00527B34 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527B39 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00527B3B mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527B3E add eax, ebp
    Push(c, 0x3F800000u);  // 00527B40 push 0x3F800000
    Push(c, c.edx);  // 00527B45 push edx
    CallAt(c, R32(0x922DF4u), 0x00527B4C);  // 00527B46 call [0x00922DF4]
    c.edi = R32(0x921DBCu);  // 00527B4C mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527B52 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527B58 add edi, 0x860
    c.esp = c.esp + 0x8u;  // 00527B5E add esp, 0x08
    if (c.ebx >= c.eax) {  // 00527B63 jb 0x00527B71
        c.eax = c.esi + 0x3u;  // 00527B65 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00527B68 push eax
        Push(c, c.esi);  // 00527B69 push esi
        c.ecx = c.edi;  // 00527B6A mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527B71);  // 00527B6C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527B71 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 00527B73 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527B76 add eax, ebp
    Push(c, 0x49742400u);  // 00527B78 push 0x49742400
    Push(c, c.ecx);  // 00527B7D push ecx
    CallAt(c, R32(0x922D0Cu), 0x00527B84);  // 00527B7E call [0x00922D0C]
    c.edi = R32(0x921DBCu);  // 00527B84 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527B8A mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527B90 add edi, 0x860
    c.esp = c.esp + 0x8u;  // 00527B96 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00527B9B jb 0x00527BA9
        c.edx = c.esi + 0x3u;  // 00527B9D lea edx, [esi+0x03]
        Push(c, c.edx);  // 00527BA0 push edx
        Push(c, c.esi);  // 00527BA1 push esi
        c.ecx = c.edi;  // 00527BA2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527BA9);  // 00527BA4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527BA9 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 00527BAB add eax, ebp
    c.eax = R32(c.eax);  // 00527BAD mov eax, [eax]
    Push(c, 0x0u);  // 00527BAF push 0x00
    Push(c, c.eax);  // 00527BB1 push eax
    CallAt(c, R32(0x922D24u), 0x00527BB8);  // 00527BB2 call [0x00922D24]
    c.edi = R32(0x921DBCu);  // 00527BB8 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527BBE mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527BC4 add edi, 0x860
    c.esp = c.esp + 0x8u;  // 00527BCA add esp, 0x08
    if (c.ebx >= c.eax) {  // 00527BCF jb 0x00527BDD
        c.ecx = c.esi + 0x3u;  // 00527BD1 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00527BD4 push ecx
        Push(c, c.esi);  // 00527BD5 push esi
        c.ecx = c.edi;  // 00527BD6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527BDD);  // 00527BD8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527BDD mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00527BDF mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527BE2 add eax, ebp
    Push(c, 0x7D0u);  // 00527BE4 push 0x7D0
    Push(c, c.edx);  // 00527BE9 push edx
    CallAt(c, R32(0x922B94u), 0x00527BF0);  // 00527BEA call [0x00922B94]
    c.edi = R32(0x921DBCu);  // 00527BF0 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527BF6 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527BFC add edi, 0x860
    c.esp = c.esp + 0x8u;  // 00527C02 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00527C07 jb 0x00527C15
        c.eax = c.esi + 0x3u;  // 00527C09 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00527C0C push eax
        Push(c, c.esi);  // 00527C0D push esi
        c.ecx = c.edi;  // 00527C0E mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527C15);  // 00527C10 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527C15 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 00527C17 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527C1A add eax, ebp
    Push(c, 0xCu);  // 00527C1C push 0x0C
    CallAt(c, R32(0x922928u), 0x00527C24);  // 00527C1E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527C24 add esp, 0x04
    if (c.eax != 0) {  // 00527C29 jz 0x00527C3D
        W32(c.eax, 0x7F5BA0u);  // 00527C2B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE40u);  // 00527C31 mov dword ptr [eax+0x04], 0x4EDE40
        W32(c.eax + 0x8u, c.edi);  // 00527C38 mov [eax+0x08], edi
        goto loc_00527C3F;  // 00527C3B jmp 0x00527C3F
    }
    c.eax = 0u;  // 00527C3D xor eax, eax
loc_00527C3F:
    Push(c, 0x0u);  // 00527C3F push 0x00
    Push(c, c.eax);  // 00527C41 push eax
    Push(c, c.edi);  // 00527C42 push edi
    Push(c, 0x0u);  // 00527C43 push 0x00
    Push(c, 0x0u);  // 00527C45 push 0x00
    Push(c, 0x0u);  // 00527C47 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527C4F);  // 00527C49 call [0x0092216C]
    c.edi = R32(0x921DBCu);  // 00527C4F mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527C55 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00527C5B add edi, 0x860
    c.esp = c.esp + 0x18u;  // 00527C61 add esp, 0x18
    if (c.ebx >= c.eax) {  // 00527C66 jb 0x00527C74
        c.ecx = c.esi + 0x3u;  // 00527C68 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00527C6B push ecx
        Push(c, c.esi);  // 00527C6C push esi
        c.ecx = c.edi;  // 00527C6D mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527C74);  // 00527C6F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00527C74 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 00527C76 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00527C79 add eax, ebp
    Push(c, 0x10u);  // 00527C7B push 0x10
    CallAt(c, R32(0x922928u), 0x00527C83);  // 00527C7D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527C83 add esp, 0x04
    if (c.eax != 0) {  // 00527C88 jz 0x00527C9F
        W32(c.eax, 0x7F4A1Cu);  // 00527C8A mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5272D0u);  // 00527C90 mov dword ptr [eax+0x04], 0x5272D0
        W32(c.eax + 0x8u, c.edi);  // 00527C97 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00527C9A mov [eax+0x0C], esi
        goto loc_00527CA1;  // 00527C9D jmp 0x00527CA1
    }
    c.eax = 0u;  // 00527C9F xor eax, eax
loc_00527CA1:
    Push(c, 0x0u);  // 00527CA1 push 0x00
    Push(c, c.eax);  // 00527CA3 push eax
    Push(c, c.edi);  // 00527CA4 push edi
    Push(c, 0x0u);  // 00527CA5 push 0x00
    Push(c, 0x0u);  // 00527CA7 push 0x00
    Push(c, 0x0u);  // 00527CA9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527CB1);  // 00527CAB call [0x0092216C]
    Push(c, 0x3F800000u);  // 00527CB1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00527CBB);  // 00527CB6 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00527CBB mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 00527CC0 add esp, 0x1C
    if (c.eax != 0) {  // 00527CC5 jz 0x00527CCC
        c.ebx = c.eax + 0x4u;  // 00527CC7 lea ebx, [eax+0x04]
        goto loc_00527CCE;  // 00527CCA jmp 0x00527CCE
    }
    c.ebx = 0u;  // 00527CCC xor ebx, ebx
loc_00527CCE:
    c.ecx = R32(c.eax + 0x868u);  // 00527CCE mov ecx, [eax+0x868]
    c.edi = c.eax + 0x860u;  // 00527CD4 lea edi, [eax+0x860]
    c.eax = c.esi - 0x1u;  // 00527CDA lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00527CDF jb 0x00527CED
        c.edx = c.esi + 0x3u;  // 00527CE1 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00527CE4 push edx
        Push(c, c.esi);  // 00527CE5 push esi
        c.ecx = c.edi;  // 00527CE6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00527CED);  // 00527CE8 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00527CED mov edi, [edi]
    c.ebx = R32(c.ebx);  // 00527CEF mov ebx, [ebx]
    Push(c, 0x10u);  // 00527CF1 push 0x10
    c.edi = c.edi + c.ebp;  // 00527CF3 add edi, ebp
    CallAt(c, R32(0x922928u), 0x00527CFB);  // 00527CF5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527CFB add esp, 0x04
    if (c.eax != 0) {  // 00527D00 jz 0x00527D19
        W32(c.eax, 0x7F4A28u);  // 00527D02 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F2190u);  // 00527D08 mov dword ptr [eax+0x04], 0x4F2190
        W32(c.eax + 0x8u, c.ebx);  // 00527D0F mov [eax+0x08], ebx
        c.ecx = R32(c.edi);  // 00527D12 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00527D14 mov [eax+0x0C], ecx
        goto loc_00527D1B;  // 00527D17 jmp 0x00527D1B
    }
    c.eax = 0u;  // 00527D19 xor eax, eax
loc_00527D1B:
    Push(c, 0x0u);  // 00527D1B push 0x00
    Push(c, c.eax);  // 00527D1D push eax
    Push(c, c.ebx);  // 00527D1E push ebx
    Push(c, 0x0u);  // 00527D1F push 0x00
    Push(c, 0x0u);  // 00527D21 push 0x00
    Push(c, 0x0u);  // 00527D23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527D2B);  // 00527D25 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00527D2B add esp, 0x18
loc_00527D2E:
    c.edi = R32(0x921DBCu);  // 00527D2E mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00527D34 mov eax, [edi+0x868]
    c.esi = c.esi + 1u;  // 00527D3A inc esi
    c.edx = c.esi - 0x1u;  // 00527D3B lea edx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00527D3E add ebp, 0x04
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00527AE0;  // 00527D43 jl 0x00527AE0
loc_00527D49:
    c.ecx = R32(c.esp + 0x18u);  // 00527D49 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00527D4D pop edi
    c.esi = Pop(c);  // 00527D4E pop esi
    c.ebp = Pop(c);  // 00527D4F pop ebp
    W32(c.fs_base, c.ecx);  // 00527D50 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00527D57 pop ebx
    c.esp = c.esp + 0x14u;  // 00527D58 add esp, 0x14
    return Ret(c);  // 00527D5B ret
}

// BroLvl_kasserine_pass_Event6GermanSnipers_WaitLoop_528E40 (00528E40): the texts e6_german_snipers, e6_sniper_targets, finished spawning; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, BroLvl_kasspass_RandomArrayPick, BroLvl_kasserine_pass_Wait_503560, Scr_Wait, DynArray_Resize, ScrWait_NotifyName, Scr_WaitTillTimeout, Scr_WaitTillArgsNoFlag, Scr_WaitTill, Scr_Free; the script interface's 0x92222C, 0x922520, 0x922D14, 0x922210, 0x922928, 0x92216C, 0x9221A4; a loop; an SEH frame
void BroLvl_kasserine_pass_Event6GermanSnipers_WaitLoop_528E40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00528E40 push 0xFFFFFFFF
    Push(c, 0x348F75u);  // 00528E42 push 0x348F75
    c.eax = R32(c.fs_base);  // 00528E47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00528E4D push eax
    W32(c.fs_base, c.esp);  // 00528E4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00528E55 sub esp, 0x20
    Push(c, c.ebx);  // 00528E58 push ebx
    Push(c, c.ebp);  // 00528E59 push ebp
    c.ebp = 0u;  // 00528E5A xor ebp, ebp
    Push(c, c.esi);  // 00528E5C push esi
    Push(c, c.edi);  // 00528E5D push edi
    W32(c.esp + 0x18u, c.ebp);  // 00528E5E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00528E62 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00528E66 mov [esp+0x20], ebp
    Push(c, 0x8021DCu);  // 00528E6A push 0x8021DC
    c.ecx = c.esp + 0x14u;  // 00528E6F lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 00528E73 mov [esp+0x3C], ebp
    CallAt(c, 0x0011EB50, 0x00528E7C);  // 00528E77 call 0x0011EB50
    Push(c, c.ebp);  // 00528E7C push ebp
    c.ecx = c.esp + 0x1Cu;  // 00528E7D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00528E81 push ecx
    c.eax = 0x2D36ED4Eu;  // 00528E82 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00528E87 push eax
    c.edx = c.esp + 0x1Cu;  // 00528E88 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00528E8C push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00528E8D mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x00528E97);  // 00528E92 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00528E97 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00528E9A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00528E9E mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00528EA8);  // 00528EA3 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 00528EA8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00528EAC push eax
    CallAt(c, 0x00503470, 0x00528EB2);  // 00528EAD call 0x00503470
    c.ecx = R32(0x921DBCu);  // 00528EB2 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00528EB8 add esp, 0x04
    if (c.ecx != c.ebp) {  // 00528EBD jz 0x00528EC4
        c.ecx = c.ecx + 0x4u;  // 00528EBF add ecx, 0x04
        goto loc_00528EC6;  // 00528EC2 jmp 0x00528EC6
    }
    c.ecx = 0u;  // 00528EC4 xor ecx, ecx
loc_00528EC6:
    Push(c, c.ecx);  // 00528EC6 push ecx
    c.ecx = R32(c.ecx);  // 00528EC7 mov ecx, [ecx]
    c.eax = c.esp;  // 00528EC9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00528ECB mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00528ECF mov [eax], ecx
    CallAt(c, 0x00503560, 0x00528ED6);  // 00528ED1 call 0x00503560
    Push(c, 0x40000000u);  // 00528ED6 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00528EE0);  // 00528EDB call 0x0011E4F0
    Push(c, 0x1u);  // 00528EE0 push 0x01
    CallAt(c, R32(0x92222Cu), 0x00528EE8);  // 00528EE2 call [0x0092222C]
    c.edi = c.eax;  // 00528EE8 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00528EEA add esp, 0x0C
    c.edi = c.edi + 1u;  // 00528EED inc edi
    W32(c.esp + 0x14u, c.edi);  // 00528EEE mov [esp+0x14], edi
    W32(c.esp + 0x24u, c.ebp);  // 00528EF2 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00528EF6 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00528EFA mov [esp+0x2C], ebp
    SetLow8(c.ebx, 0x2u);  // 00528EFE mov bl, 0x02
    Push(c, 0x802238u);  // 00528F00 push 0x802238
    c.ecx = c.esp + 0x14u;  // 00528F05 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00528F09 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00528F12);  // 00528F0D call 0x0011EB50
    Push(c, c.ebp);  // 00528F12 push ebp
    c.edx = c.esp + 0x28u;  // 00528F13 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00528F17 push edx
    c.eax = 0xD786B4Cu;  // 00528F18 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00528F1D push eax
    c.eax = c.esp + 0x1Cu;  // 00528F1E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00528F22 push eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00528F23 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x00528F2D);  // 00528F28 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00528F2D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00528F30 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00528F34 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00528F3D);  // 00528F38 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00528F3D mov ecx, [esp+0x20]
    c.eax = 0u;  // 00528F41 xor eax, eax
    c.ebx = 0u;  // 00528F43 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00528F47 setnle al
    if (c.eax == c.ebp) goto loc_00529163;  // 00528F4C jz 0x00529163
loc_00528F52:
    if (c.ebx < c.ecx) {  // 00528F54 jnb 0x00528F5F
        c.ecx = R32(c.esp + 0x18u);  // 00528F56 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.ebx * 4;  // 00528F5A lea eax, [ecx+ebx*4]
        goto loc_00528F77;  // 00528F5D jmp 0x00528F77
    }
    c.eax = c.ebx + 0x1u;  // 00528F5F lea eax, [ebx+0x01]
    c.edx = c.eax + 0x3u;  // 00528F62 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00528F65 push edx
    Push(c, c.eax);  // 00528F66 push eax
    c.ecx = c.esp + 0x20u;  // 00528F67 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00528F70);  // 00528F6B call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00528F70 mov eax, [esp+0x18]
    c.eax = c.eax + c.ebx * 4;  // 00528F74 lea eax, [eax+ebx*4]
loc_00528F77:
    c.eax = R32(c.eax);  // 00528F77 mov eax, [eax]
    Push(c, c.ebp);  // 00528F79 push ebp
    Push(c, c.eax);  // 00528F7A push eax
    CallAt(c, R32(0x922520u), 0x00528F81);  // 00528F7B call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00528F81 add esp, 0x08
    Push(c, 0x7F6000u);  // 00528F84 push 0x7F6000
    Push(c, c.ecx);  // 00528F89 push ecx
    c.esi = c.eax;  // 00528F8A mov esi, eax
    c.eax = c.esp;  // 00528F8C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00528F8E mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00528F92 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00528F99);  // 00528F94 call 0x0011E750
    Push(c, 0x1u);  // 00528F99 push 0x01
    Push(c, c.esi);  // 00528F9B push esi
    CallAt(c, R32(0x922D14u), 0x00528FA2);  // 00528F9C call [0x00922D14]
    c.esp = c.esp + 0x10u;  // 00528FA2 add esp, 0x10
    Push(c, 0x40A00000u);  // 00528FA5 push 0x40A00000
    c.eax = 0x32304Cu;  // 00528FAA mov eax, 0x32304C
    Push(c, c.eax);  // 00528FAF push eax
    Push(c, c.ecx);  // 00528FB0 push ecx
    c.eax = c.esp;  // 00528FB1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00528FB3 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00528FB7 mov [eax], esi
    CallAt(c, 0x0011E5E0, 0x00528FBE);  // 00528FB9 call 0x0011E5E0
    Push(c, c.esi);  // 00528FBE push esi
    CallAt(c, R32(0x922210u), 0x00528FC5);  // 00528FBF call [0x00922210]
    c.esp = c.esp + 0x10u;  // 00528FC5 add esp, 0x10
    if (c.eax == 0) goto loc_00529060;  // 00528FCA jz 0x00529060
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00528FD4 jnb 0x00528FDF
        c.ecx = R32(c.esp + 0x24u);  // 00528FD6 mov ecx, [esp+0x24]
        c.edi = c.ecx + c.ebx * 4;  // 00528FDA lea edi, [ecx+ebx*4]
        goto loc_00528FF7;  // 00528FDD jmp 0x00528FF7
    }
    c.eax = c.ebx + 0x1u;  // 00528FDF lea eax, [ebx+0x01]
    c.edx = c.eax + 0x3u;  // 00528FE2 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00528FE5 push edx
    Push(c, c.eax);  // 00528FE6 push eax
    c.ecx = c.esp + 0x2Cu;  // 00528FE7 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00528FF0);  // 00528FEB call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00528FF0 mov eax, [esp+0x24]
    c.edi = c.eax + c.ebx * 4;  // 00528FF4 lea edi, [eax+ebx*4]
loc_00528FF7:
    Push(c, 0x10u);  // 00528FF7 push 0x10
    CallAt(c, R32(0x922928u), 0x00528FFF);  // 00528FF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528FFF add esp, 0x04
    if (c.eax != c.ebp) {  // 00529004 jz 0x0052901D
        W32(c.eax, 0x7F4A28u);  // 00529006 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F6220u);  // 0052900C mov dword ptr [eax+0x04], 0x4F6220
        W32(c.eax + 0x8u, c.esi);  // 00529013 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00529016 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00529018 mov [eax+0x0C], ecx
        goto loc_0052901F;  // 0052901B jmp 0x0052901F
    }
    c.eax = 0u;  // 0052901D xor eax, eax
loc_0052901F:
    Push(c, c.ebp);  // 0052901F push ebp
    Push(c, c.eax);  // 00529020 push eax
    Push(c, c.esi);  // 00529021 push esi
    Push(c, c.ebp);  // 00529022 push ebp
    Push(c, c.ebp);  // 00529023 push ebp
    Push(c, c.ebp);  // 00529024 push ebp
    CallAt(c, R32(0x92216Cu), 0x0052902B);  // 00529025 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0052902B add esp, 0x14
    c.eax = c.esp;  // 0052902E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00529030 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00529034 push ecx
    W32(c.eax, c.ebp);  // 00529035 mov [eax], ebp
    c.eax = c.esp;  // 00529037 mov eax, esp
    W32(c.eax, c.ebp);  // 00529039 mov [eax], ebp
    W32(c.esp + 0x18u, c.esp);  // 0052903B mov [esp+0x18], esp
    c.eax = 0xBC433EB7u;  // 0052903F mov eax, 0xBC433EB7
    Push(c, c.eax);  // 00529044 push eax
    c.ecx = 0x6730AE8u;  // 00529045 mov ecx, 0x6730AE8
    Push(c, c.ecx);  // 0052904A push ecx
    Push(c, c.ecx);  // 0052904B push ecx
    c.eax = c.esp;  // 0052904C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0052904E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00529052 mov [eax], esi
    CallAt(c, 0x0011E6D0, 0x00529059);  // 00529054 call 0x0011E6D0
    c.edi = R32(c.esp + 0x28u);  // 00529059 mov edi, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 0052905D add esp, 0x14
loc_00529060:
    Push(c, c.esi);  // 00529060 push esi
    CallAt(c, R32(0x922210u), 0x00529067);  // 00529061 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00529067 add esp, 0x04
    if (c.eax == 0) goto loc_005290E6;  // 0052906C jz 0x005290E6
    Push(c, 0xCu);  // 0052906E push 0x0C
    CallAt(c, R32(0x922928u), 0x00529076);  // 00529070 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00529076 add esp, 0x04
    if (c.eax != c.ebp) {  // 0052907B jz 0x0052908F
        W32(c.eax, 0x7F5BA0u);  // 0052907D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F6400u);  // 00529083 mov dword ptr [eax+0x04], 0x4F6400
        W32(c.eax + 0x8u, c.esi);  // 0052908A mov [eax+0x08], esi
        goto loc_00529091;  // 0052908D jmp 0x00529091
    }
    c.eax = 0u;  // 0052908F xor eax, eax
loc_00529091:
    Push(c, c.ebp);  // 00529091 push ebp
    Push(c, c.eax);  // 00529092 push eax
    Push(c, c.esi);  // 00529093 push esi
    Push(c, c.ebp);  // 00529094 push ebp
    Push(c, c.ebp);  // 00529095 push ebp
    Push(c, c.ebp);  // 00529096 push ebp
    CallAt(c, R32(0x92216Cu), 0x0052909D);  // 00529097 call [0x0092216C]
    Push(c, 0xCu);  // 0052909D push 0x0C
    CallAt(c, R32(0x922928u), 0x005290A5);  // 0052909F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005290A5 add esp, 0x1C
    if (c.eax != c.ebp) {  // 005290AA jz 0x005290BE
        W32(c.eax, 0x7F5BA0u);  // 005290AC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F6380u);  // 005290B2 mov dword ptr [eax+0x04], 0x4F6380
        W32(c.eax + 0x8u, c.esi);  // 005290B9 mov [eax+0x08], esi
        goto loc_005290C0;  // 005290BC jmp 0x005290C0
    }
    c.eax = 0u;  // 005290BE xor eax, eax
loc_005290C0:
    Push(c, c.ebp);  // 005290C0 push ebp
    Push(c, c.eax);  // 005290C1 push eax
    Push(c, c.esi);  // 005290C2 push esi
    Push(c, c.ebp);  // 005290C3 push ebp
    Push(c, c.ebp);  // 005290C4 push ebp
    Push(c, c.ebp);  // 005290C5 push ebp
    CallAt(c, R32(0x92216Cu), 0x005290CC);  // 005290C6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005290CC add esp, 0x18
    c.eax = 0x6730AE8u;  // 005290CF mov eax, 0x6730AE8
    Push(c, c.eax);  // 005290D4 push eax
    Push(c, c.ecx);  // 005290D5 push ecx
    c.eax = c.esp;  // 005290D6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005290D8 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005290DC mov [eax], esi
    CallAt(c, 0x0011E570, 0x005290E3);  // 005290DE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005290E3 add esp, 0x08
loc_005290E6:
    c.eax = R32(0x921DBCu);  // 005290E6 mov eax, [0x00921DBC]
    if (c.eax != c.ebp) {  // 005290ED jz 0x005290F4
        c.eax = c.eax + 0x4u;  // 005290EF add eax, 0x04
        goto loc_005290F6;  // 005290F2 jmp 0x005290F6
    }
    c.eax = 0u;  // 005290F4 xor eax, eax
loc_005290F6:
    c.eax = R32(c.eax);  // 005290F6 mov eax, [eax]
    Push(c, 0x160DDA44u);  // 005290F8 push 0x160DDA44
    Push(c, c.eax);  // 005290FD push eax
    CallAt(c, R32(0x9221A4u), 0x00529104);  // 005290FE call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00529104 add esp, 0x08
    if (c.ebx != c.edi) goto loc_0052914F;  // 00529109 jnz 0x0052914F
    c.eax = R32(0x921DBCu);  // 0052910B mov eax, [0x00921DBC]
    if (c.eax != c.ebp) {  // 00529112 jz 0x00529119
        c.eax = c.eax + 0x4u;  // 00529114 add eax, 0x04
        goto loc_0052911B;  // 00529117 jmp 0x0052911B
    }
    c.eax = 0u;  // 00529119 xor eax, eax
loc_0052911B:
    c.esi = R32(c.eax);  // 0052911B mov esi, [eax]
    Push(c, 0xCu);  // 0052911D push 0x0C
    CallAt(c, R32(0x922928u), 0x00529125);  // 0052911F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00529125 add esp, 0x04
    if (c.eax != c.ebp) {  // 0052912A jz 0x0052913E
        W32(c.eax, 0x7F5BA0u);  // 0052912C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5035D0u);  // 00529132 mov dword ptr [eax+0x04], 0x5035D0
        W32(c.eax + 0x8u, c.esi);  // 00529139 mov [eax+0x08], esi
        goto loc_00529140;  // 0052913C jmp 0x00529140
    }
    c.eax = 0u;  // 0052913E xor eax, eax
loc_00529140:
    Push(c, c.ebp);  // 00529140 push ebp
    Push(c, c.eax);  // 00529141 push eax
    Push(c, c.esi);  // 00529142 push esi
    Push(c, c.ebp);  // 00529143 push ebp
    Push(c, c.ebp);  // 00529144 push ebp
    Push(c, c.ebp);  // 00529145 push ebp
    CallAt(c, R32(0x92216Cu), 0x0052914C);  // 00529146 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052914C add esp, 0x18
loc_0052914F:
    c.ecx = R32(c.esp + 0x20u);  // 0052914F mov ecx, [esp+0x20]
    c.ebx = c.ebx + 1u;  // 00529153 inc ebx
    c.eax = 0u;  // 00529154 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.ecx)) ? 1u : 0u);  // 00529158 setl al
    if (c.eax != c.ebp) goto loc_00528F52;  // 0052915D jnz 0x00528F52
loc_00529163:
    c.eax = R32(0x921DBCu);  // 00529163 mov eax, [0x00921DBC]
    if (c.eax != c.ebp) {  // 0052916A jz 0x00529171
        c.eax = c.eax + 0x4u;  // 0052916C add eax, 0x04
        goto loc_00529173;  // 0052916F jmp 0x00529173
    }
    c.eax = 0u;  // 00529171 xor eax, eax
loc_00529173:
    c.esi = R32(c.eax);  // 00529173 mov esi, [eax]
    Push(c, 0xCu);  // 00529175 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052917D);  // 00529177 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052917D add esp, 0x04
    if (c.eax != c.ebp) {  // 00529182 jz 0x00529196
        W32(c.eax, 0x7F5BA0u);  // 00529184 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5284C0u);  // 0052918A mov dword ptr [eax+0x04], 0x5284C0
        W32(c.eax + 0x8u, c.esi);  // 00529191 mov [eax+0x08], esi
        goto loc_00529198;  // 00529194 jmp 0x00529198
    }
    c.eax = 0u;  // 00529196 xor eax, eax
loc_00529198:
    Push(c, c.ebp);  // 00529198 push ebp
    Push(c, c.eax);  // 00529199 push eax
    Push(c, c.esi);  // 0052919A push esi
    Push(c, c.ebp);  // 0052919B push ebp
    Push(c, c.ebp);  // 0052919C push ebp
    Push(c, c.ebp);  // 0052919D push ebp
    CallAt(c, R32(0x92216Cu), 0x005291A4);  // 0052919E call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 005291A4 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 005291A8 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005291AD mov byte ptr [esp+0x38], 0x00
    if (ua != ub) {  // 005291B2 jz 0x005291BD
        Push(c, c.eax);  // 005291B4 push eax
        CallAt(c, 0x002F5E10, 0x005291BA);  // 005291B5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005291BA add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005291BD mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005291C3 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005291CB jz 0x005291D6
        Push(c, c.eax);  // 005291CD push eax
        CallAt(c, 0x002F5E10, 0x005291D3);  // 005291CE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005291D3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005291D6 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005291DA pop edi
    c.esi = Pop(c);  // 005291DB pop esi
    c.ebp = Pop(c);  // 005291DC pop ebp
    W32(c.fs_base, c.ecx);  // 005291DD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005291E4 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005291E5 add esp, 0x2C
    return Ret(c);  // 005291E8 ret
}

// BroLvl_kasserine_pass_LevelScript_kasserine_pass_InternalMain_WaitLoop_52AFE0 (0052AFE0): the texts create_spline_files, event1_drones1, event1_drones2, event1_drones3, e1_guy_on_the_damn_road, e9_german_drones_a, e9_us_drones, ^3Spl files generated. Please restart and set spl_files to 0., kasserine_pass_Veh_1, kasserine_pass_Veh_2, kasserine_pass_Veh_3, artist, day; calls BroLvl_kasspass_BuildHashMaps2, BroLvl_kasspass_BuildHashMaps, BroLvl_kasserine_pass_InitLevelHashTable, BroLvl_kasserine_pass_SetupJeepDrones_1, BroLvl_kasserine_pass_SetupJeepDrones_1_KASSPASS, BroLvl_kasserine_pass_SetupJeepDrones_1_KASSPASS_51B3C0, BroLvl_kasserine_pass_SetupWalkDrones, BroLvl_kasserine_pass_SetupWoundedDrones, BroLvl_kasserine_pass_SetupTruckLoaderDrones, BroLvl_kasserine_pass_SetupStuartDrones, BroLvl_kasspass_RegisterKey519480, BroLvl_kasserine_pass_SetupEvent9Drones, BroLvl_kasserine_pass_SetupJeepSnipedDrones, BroLvl_kasspass_SetSunSettings, Scr_Wait, DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScriptString_Copy, ScriptString_Release, ScriptString_FromText, ScrCall_SendGameMessageBoldCStr_KASSPASS, Scr_Free, BroLvl_kasserine_pass_SetupVehicleDrones, Bro__load_gmi__main, Nop_0011FF70, Scr_SetMenuStrings, BroLvl_kasserine_pass_SetupSquad, BroLvl_kasspass_GetCvar_HashScriptString_checkpoint, BroLvl_kasserine_pass_HandleSkipto, Scr_AddThreadImport, BroLvl_kasspass_SetAmbientTrack; the script interface's 0x922360, 0x92244C, 0x922200, 0x9222DC, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasserine_pass_LevelScript_kasserine_pass_InternalMain_WaitLoop_52AFE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0052AFE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0052AFE6 push 0xFFFFFFFF
    Push(c, 0x34909Du);  // 0052AFE8 push 0x34909D
    Push(c, c.eax);  // 0052AFED push eax
    W32(c.fs_base, c.esp);  // 0052AFEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0052AFF5 sub esp, 0x10
    Push(c, c.ebx);  // 0052AFF8 push ebx
    Push(c, c.ebp);  // 0052AFF9 push ebp
    Push(c, c.esi);  // 0052AFFA push esi
    Push(c, c.edi);  // 0052AFFB push edi
    c.ebx = 0u;  // 0052AFFC xor ebx, ebx
    Push(c, c.ebx);  // 0052AFFE push ebx
    CallAt(c, R32(0x922360u), 0x0052B005);  // 0052AFFF call [0x00922360]
    CallAt(c, 0x005195E0, 0x0052B00A);  // 0052B005 call 0x005195E0
    CallAt(c, 0x00519FC0, 0x0052B00F);  // 0052B00A call 0x00519FC0
    CallAt(c, 0x0051A830, 0x0052B014);  // 0052B00F call 0x0051A830
    CallAt(c, 0x0051B060, 0x0052B019);  // 0052B014 call 0x0051B060
    CallAt(c, 0x0051B210, 0x0052B01E);  // 0052B019 call 0x0051B210
    CallAt(c, 0x0051B3C0, 0x0052B023);  // 0052B01E call 0x0051B3C0
    CallAt(c, 0x00518F50, 0x0052B028);  // 0052B023 call 0x00518F50
    CallAt(c, 0x00518DD0, 0x0052B02D);  // 0052B028 call 0x00518DD0
    CallAt(c, 0x0051B570, 0x0052B032);  // 0052B02D call 0x0051B570
    CallAt(c, 0x0051AC40, 0x0052B037);  // 0052B032 call 0x0051AC40
    CallAt(c, 0x00519480, 0x0052B03C);  // 0052B037 call 0x00519480
    CallAt(c, 0x0051B7B0, 0x0052B041);  // 0052B03C call 0x0051B7B0
    CallAt(c, 0x0051B700, 0x0052B046);  // 0052B041 call 0x0051B700
    Push(c, 0x19u);  // 0052B046 push 0x19
    CallAt(c, R32(0x92244Cu), 0x0052B04E);  // 0052B048 call [0x0092244C]
    CallAt(c, 0x004EDC60, 0x0052B053);  // 0052B04E call 0x004EDC60
    Push(c, 0xBF834F76u);  // 0052B053 push 0xBF834F76
    CallAt(c, R32(0x922200u), 0x0052B05E);  // 0052B058 call [0x00922200]
    Push(c, 0x802344u);  // 0052B05E push 0x802344
    CallAt(c, R32(0x9222DCu), 0x0052B069);  // 0052B063 call [0x009222DC]
    c.esp = c.esp + 0x10u;  // 0052B069 add esp, 0x10
    if (c.eax != 0x1u) goto loc_0052B1E1;  // 0052B06F jnz 0x0052B1E1
    Push(c, 0x3F800000u);  // 0052B075 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0052B07F);  // 0052B07A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0052B07F add esp, 0x04
    W32(c.esp + 0x14u, c.ebx);  // 0052B082 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0052B086 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0052B08A mov [esp+0x1C], ebx
    Push(c, 0x4u);  // 0052B08E push 0x04
    Push(c, 0x1u);  // 0052B090 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 0052B092 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0052B096 mov [esp+0x30], ebx
    CallAt(c, 0x0045C2E0, 0x0052B09F);  // 0052B09A call 0x0045C2E0
    c.edi = R32(c.esp + 0x14u);  // 0052B09F mov edi, [esp+0x14]
    Push(c, 0x7F754Cu);  // 0052B0A3 push 0x7F754C
    c.ecx = c.edi;  // 0052B0A8 mov ecx, edi
    CallAt(c, 0x0011DD20, 0x0052B0AF);  // 0052B0AA call 0x0011DD20
    c.ebp = R32(c.esp + 0x1Cu);  // 0052B0AF mov ebp, [esp+0x1C]
    if (c.ebp <= 0x1u) {  // 0052B0B6 jnbe 0x0052B0CD
        Push(c, 0x5u);  // 0052B0B8 push 0x05
        Push(c, 0x2u);  // 0052B0BA push 0x02
        c.ecx = c.esp + 0x1Cu;  // 0052B0BC lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0052B0C5);  // 0052B0C0 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 0052B0C5 mov edi, [esp+0x14]
        c.ebp = R32(c.esp + 0x1Cu);  // 0052B0C9 mov ebp, [esp+0x1C]
    }
    c.ecx = c.edi + 0x4u;  // 0052B0CD lea ecx, [edi+0x04]
    Push(c, 0x7F753Cu);  // 0052B0D0 push 0x7F753C
    CallAt(c, 0x0011DD20, 0x0052B0DA);  // 0052B0D5 call 0x0011DD20
    if (c.ebp <= 0x2u) {  // 0052B0DD jnbe 0x0052B0F4
        Push(c, 0x6u);  // 0052B0DF push 0x06
        Push(c, 0x3u);  // 0052B0E1 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 0052B0E3 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0052B0EC);  // 0052B0E7 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 0052B0EC mov edi, [esp+0x14]
        c.ebp = R32(c.esp + 0x1Cu);  // 0052B0F0 mov ebp, [esp+0x1C]
    }
    c.ecx = c.edi + 0x8u;  // 0052B0F4 lea ecx, [edi+0x08]
    Push(c, 0x7F751Cu);  // 0052B0F7 push 0x7F751C
    CallAt(c, 0x0011DD20, 0x0052B101);  // 0052B0FC call 0x0011DD20
    if (c.ebp <= 0x3u) {  // 0052B104 jnbe 0x0052B11B
        Push(c, 0x7u);  // 0052B106 push 0x07
        Push(c, 0x4u);  // 0052B108 push 0x04
        c.ecx = c.esp + 0x1Cu;  // 0052B10A lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0052B113);  // 0052B10E call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 0052B113 mov edi, [esp+0x14]
        c.ebp = R32(c.esp + 0x1Cu);  // 0052B117 mov ebp, [esp+0x1C]
    }
    c.ecx = c.edi + 0xCu;  // 0052B11B lea ecx, [edi+0x0C]
    Push(c, 0x801580u);  // 0052B11E push 0x801580
    CallAt(c, 0x0011DD20, 0x0052B128);  // 0052B123 call 0x0011DD20
    c.eax = 0u;  // 0052B128 xor eax, eax
    c.esi = 0u;  // 0052B12A xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0052B12E setnle al
    if (c.eax == c.ebx) goto loc_0052B174;  // 0052B133 jz 0x0052B174
loc_0052B135:
    if (c.esi >= c.ebp) {  // 0052B137 jb 0x0052B152
        c.eax = c.esi + 0x1u;  // 0052B139 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0052B13C lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0052B13F push ecx
        Push(c, c.eax);  // 0052B140 push eax
        c.ecx = c.esp + 0x1Cu;  // 0052B141 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0052B14A);  // 0052B145 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 0052B14A mov edi, [esp+0x14]
        c.ebp = R32(c.esp + 0x1Cu);  // 0052B14E mov ebp, [esp+0x1C]
    }
    c.eax = c.edi + c.esi * 4;  // 0052B152 lea eax, [edi+esi*4]
    Push(c, c.eax);  // 0052B155 push eax
    c.ecx = c.esp + 0x14u;  // 0052B156 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5E0, 0x0052B15F);  // 0052B15A call 0x0011D5E0
    c.ecx = c.esp + 0x10u;  // 0052B15F lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0052B168);  // 0052B163 call 0x0011D640
    c.esi = c.esi + 1u;  // 0052B168 inc esi
    c.eax = 0u;  // 0052B169 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0052B16D setl al
    if (c.eax != c.ebx) goto loc_0052B135;  // 0052B172 jnz 0x0052B135
loc_0052B174:
    Push(c, 0x801828u);  // 0052B174 push 0x801828
    c.ecx = c.esp + 0x14u;  // 0052B179 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0052B182);  // 0052B17D call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0052B182 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0052B18B);  // 0052B186 call 0x0011D640
    Push(c, 0x802334u);  // 0052B18B push 0x802334
    c.ecx = c.esp + 0x14u;  // 0052B190 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0052B199);  // 0052B194 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0052B199 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0052B1A2);  // 0052B19D call 0x0011D640
    Push(c, 0x8022F4u);  // 0052B1A2 push 0x8022F4
    CallAt(c, 0x0052CD50, 0x0052B1AC);  // 0052B1A7 call 0x0052CD50
    c.esp = c.esp + 0x4u;  // 0052B1AC add esp, 0x04
    ua = c.edi; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0052B1B1 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua == ub) goto loc_0052B411;  // 0052B1B9 jz 0x0052B411
    c.ebx = c.edi + c.ebp * 4;  // 0052B1BF lea ebx, [edi+ebp*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 0052B1C4 mov esi, edi
    if (ua == ub) goto loc_0052B1D6;  // 0052B1C6 jz 0x0052B1D6
loc_0052B1C8:
    c.ecx = c.esi;  // 0052B1C8 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0052B1CF);  // 0052B1CA call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0052B1CF add esi, 0x04
    if (c.esi != c.ebx) goto loc_0052B1C8;  // 0052B1D4 jnz 0x0052B1C8
loc_0052B1D6:
    Push(c, c.edi);  // 0052B1D6 push edi
    CallAt(c, 0x002F5E10, 0x0052B1DC);  // 0052B1D7 call 0x002F5E10
    goto loc_0052B40E;  // 0052B1DC jmp 0x0052B40E
loc_0052B1E1:
    c.esi = R32(0x921DBCu);  // 0052B1E1 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x9B0u);  // 0052B1E7 mov eax, [esi+0x9B0]
    c.esi = c.esi + 0x9A8u;  // 0052B1ED add esi, 0x9A8
    if (c.eax <= 0x1u) {  // 0052B1F6 jnbe 0x0052B203
        Push(c, 0x5u);  // 0052B1F8 push 0x05
        Push(c, 0x2u);  // 0052B1FA push 0x02
        c.ecx = c.esi;  // 0052B1FC mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0052B203);  // 0052B1FE call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0052B203 mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 0052B205 add ecx, 0x04
    Push(c, 0x8022DCu);  // 0052B208 push 0x8022DC
    CallAt(c, 0x0011DD20, 0x0052B212);  // 0052B20D call 0x0011DD20
    c.esi = R32(0x921DBCu);  // 0052B212 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x9B0u);  // 0052B218 mov eax, [esi+0x9B0]
    c.esi = c.esi + 0x9A8u;  // 0052B21E add esi, 0x9A8
    if (c.eax <= 0x2u) {  // 0052B227 jnbe 0x0052B234
        Push(c, 0x6u);  // 0052B229 push 0x06
        Push(c, 0x3u);  // 0052B22B push 0x03
        c.ecx = c.esi;  // 0052B22D mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0052B234);  // 0052B22F call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0052B234 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0052B236 add ecx, 0x08
    Push(c, 0x8022C4u);  // 0052B239 push 0x8022C4
    CallAt(c, 0x0011DD20, 0x0052B243);  // 0052B23E call 0x0011DD20
    c.esi = R32(0x921DBCu);  // 0052B243 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x9B0u);  // 0052B249 mov eax, [esi+0x9B0]
    c.esi = c.esi + 0x9A8u;  // 0052B24F add esi, 0x9A8
    if (c.eax <= 0x3u) {  // 0052B258 jnbe 0x0052B265
        Push(c, 0x7u);  // 0052B25A push 0x07
        Push(c, 0x4u);  // 0052B25C push 0x04
        c.ecx = c.esi;  // 0052B25E mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0052B265);  // 0052B260 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0052B265 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 0052B267 add ecx, 0x0C
    Push(c, 0x8022ACu);  // 0052B26A push 0x8022AC
    CallAt(c, 0x0011DD20, 0x0052B274);  // 0052B26F call 0x0011DD20
    CallAt(c, 0x00518900, 0x0052B279);  // 0052B274 call 0x00518900
    Push(c, 0x7F4CC4u);  // 0052B279 push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x0052B284);  // 0052B27E call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 0052B284 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_0052B411;  // 0052B289 jnle 0x0052B411
    c.eax = R32(0x921DBCu);  // 0052B28F mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 0052B296 jz 0x0052B29D
        c.eax = c.eax + 0x4u;  // 0052B298 add eax, 0x04
        goto loc_0052B29F;  // 0052B29B jmp 0x0052B29F
    }
    c.eax = 0u;  // 0052B29D xor eax, eax
loc_0052B29F:
    c.esi = R32(c.eax);  // 0052B29F mov esi, [eax]
    Push(c, 0xCu);  // 0052B2A1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052B2A9);  // 0052B2A3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052B2A9 add esp, 0x04
    if (c.eax != c.ebx) {  // 0052B2AE jz 0x0052B2C2
        W32(c.eax, 0x7F5BA0u);  // 0052B2B0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDCC0u);  // 0052B2B6 mov dword ptr [eax+0x04], 0x4EDCC0
        W32(c.eax + 0x8u, c.esi);  // 0052B2BD mov [eax+0x08], esi
        goto loc_0052B2C4;  // 0052B2C0 jmp 0x0052B2C4
    }
    c.eax = 0u;  // 0052B2C2 xor eax, eax
loc_0052B2C4:
    Push(c, c.ebx);  // 0052B2C4 push ebx
    Push(c, c.eax);  // 0052B2C5 push eax
    Push(c, c.esi);  // 0052B2C6 push esi
    Push(c, c.ebx);  // 0052B2C7 push ebx
    Push(c, c.ebx);  // 0052B2C8 push ebx
    Push(c, c.ebx);  // 0052B2C9 push ebx
    CallAt(c, R32(0x92216Cu), 0x0052B2D0);  // 0052B2CA call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 0052B2D0 mov edx, [0x00921DBC]
    LoadSS(c, 0, R32(0x83EAF8u));  // 0052B2D6 movss xmm0, dword ptr [0x0083EAF8]
    c.esp = c.esp + 0x18u;  // 0052B2DE add esp, 0x18
    W32(c.edx + 0x5ACu, c.xmm[0].u[0]);  // 0052B2E1 movss [edx+0x5AC], xmm0
    CallAt(c, 0x00148D10, 0x0052B2EE);  // 0052B2E9 call 0x00148D10
    CallAt(c, 0x0011FF70, 0x0052B2F3);  // 0052B2EE call 0x0011FF70
    c.eax = R32(0x921DBCu);  // 0052B2F3 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 0052B2FA jz 0x0052B301
        c.esi = c.eax + 0x4u;  // 0052B2FC lea esi, [eax+0x04]
        goto loc_0052B303;  // 0052B2FF jmp 0x0052B303
    }
    c.esi = 0u;  // 0052B301 xor esi, esi
loc_0052B303:
    Push(c, c.ecx);  // 0052B303 push ecx
    c.ecx = c.esp;  // 0052B304 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0052B306 mov [esp+0x14], esp
    Push(c, 0x7FF364u);  // 0052B30A push 0x7FF364
    CallAt(c, 0x0011EB50, 0x0052B314);  // 0052B30F call 0x0011EB50
    Push(c, c.ecx);  // 0052B314 push ecx
    c.ecx = R32(c.esi);  // 0052B315 mov ecx, [esi]
    c.eax = c.esp;  // 0052B317 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0052B319 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0052B31D mov [eax], ecx
    CallAt(c, 0x0015D170, 0x0052B324);  // 0052B31F call 0x0015D170
    c.eax = R32(0x921DBCu);  // 0052B324 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0052B329 add esp, 0x08
    if (c.eax != c.ebx) {  // 0052B32E jz 0x0052B335
        c.eax = c.eax + 0x4u;  // 0052B330 add eax, 0x04
        goto loc_0052B337;  // 0052B333 jmp 0x0052B337
    }
    c.eax = 0u;  // 0052B335 xor eax, eax
loc_0052B337:
    c.esi = R32(c.eax);  // 0052B337 mov esi, [eax]
    Push(c, 0xCu);  // 0052B339 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052B341);  // 0052B33B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052B341 add esp, 0x04
    if (c.eax != c.ebx) {  // 0052B346 jz 0x0052B35A
        W32(c.eax, 0x7F5BA0u);  // 0052B348 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EAFD0u);  // 0052B34E mov dword ptr [eax+0x04], 0x4EAFD0
        W32(c.eax + 0x8u, c.esi);  // 0052B355 mov [eax+0x08], esi
        goto loc_0052B35C;  // 0052B358 jmp 0x0052B35C
    }
    c.eax = 0u;  // 0052B35A xor eax, eax
loc_0052B35C:
    Push(c, c.ebx);  // 0052B35C push ebx
    Push(c, c.eax);  // 0052B35D push eax
    Push(c, c.esi);  // 0052B35E push esi
    Push(c, c.ebx);  // 0052B35F push ebx
    Push(c, c.ebx);  // 0052B360 push ebx
    Push(c, c.ebx);  // 0052B361 push ebx
    CallAt(c, R32(0x92216Cu), 0x0052B368);  // 0052B362 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052B368 add esp, 0x18
    CallAt(c, 0x0050E460, 0x0052B370);  // 0052B36B call 0x0050E460
    c.eax = R32(0x921DBCu);  // 0052B370 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 0052B377 jz 0x0052B37E
        c.eax = c.eax + 0x4u;  // 0052B379 add eax, 0x04
        goto loc_0052B380;  // 0052B37C jmp 0x0052B380
    }
    c.eax = 0u;  // 0052B37E xor eax, eax
loc_0052B380:
    c.esi = R32(c.eax);  // 0052B380 mov esi, [eax]
    Push(c, 0xCu);  // 0052B382 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052B38A);  // 0052B384 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052B38A add esp, 0x04
    if (c.eax != c.ebx) {  // 0052B38F jz 0x0052B3A3
        W32(c.eax, 0x7F5BA0u);  // 0052B391 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F7AF0u);  // 0052B397 mov dword ptr [eax+0x04], 0x4F7AF0
        W32(c.eax + 0x8u, c.esi);  // 0052B39E mov [eax+0x08], esi
        goto loc_0052B3A5;  // 0052B3A1 jmp 0x0052B3A5
    }
    c.eax = 0u;  // 0052B3A3 xor eax, eax
loc_0052B3A5:
    Push(c, c.ebx);  // 0052B3A5 push ebx
    Push(c, c.eax);  // 0052B3A6 push eax
    Push(c, c.esi);  // 0052B3A7 push esi
    Push(c, c.ebx);  // 0052B3A8 push ebx
    Push(c, c.ebx);  // 0052B3A9 push ebx
    Push(c, c.ebx);  // 0052B3AA push ebx
    CallAt(c, R32(0x92216Cu), 0x0052B3B1);  // 0052B3AB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052B3B1 add esp, 0x18
    CallAt(c, 0x0052ADE0, 0x0052B3B9);  // 0052B3B4 call 0x0052ADE0
    c.eax = R32(0x921DBCu);  // 0052B3B9 mov eax, [0x00921DBC]
    if (uint32_t(R8(c.eax + 0x84Cu)) == (c.ebx & 0xFF)) {  // 0052B3C4 jnz 0x0052B3D0
        CallAt(c, 0x005286E0, 0x0052B3CB);  // 0052B3C6 call 0x005286E0
        c.eax = R32(0x921DBCu);  // 0052B3CB mov eax, [0x00921DBC]
    }
    if (uint32_t(R8(c.eax + 0x9D4u)) != (c.ebx & 0xFF)) goto loc_0052B3FF;  // 0052B3D6 jnz 0x0052B3FF
    if (uint32_t(R8(c.eax + 0x84Cu)) != (c.ebx & 0xFF)) goto loc_0052B3FF;  // 0052B3DE jnz 0x0052B3FF
    c.edx = R32(c.eax + 0x4u);  // 0052B3E0 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 0052B3E3 push ecx
    c.ecx = c.esp;  // 0052B3E4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0052B3E6 mov [esp+0x14], esp
    Push(c, 0x5278D0u);  // 0052B3EA push 0x5278D0
    Push(c, c.ebx);  // 0052B3EF push ebx
    Push(c, c.ebx);  // 0052B3F0 push ebx
    Push(c, c.ebx);  // 0052B3F1 push ebx
    Push(c, c.ebx);  // 0052B3F2 push ebx
    W32(c.ecx, c.edx);  // 0052B3F3 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0052B3FA);  // 0052B3F5 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0052B3FA add esp, 0x18
    goto loc_0052B404;  // 0052B3FD jmp 0x0052B404
loc_0052B3FF:
    CallAt(c, 0x004EDD30, 0x0052B404);  // 0052B3FF call 0x004EDD30
loc_0052B404:
    Push(c, 0x40A00000u);  // 0052B404 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0052B40E);  // 0052B409 call 0x0011E4F0
loc_0052B40E:
    c.esp = c.esp + 0x4u;  // 0052B40E add esp, 0x04
loc_0052B411:
    c.ecx = R32(c.esp + 0x20u);  // 0052B411 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0052B415 pop edi
    c.esi = Pop(c);  // 0052B416 pop esi
    c.ebp = Pop(c);  // 0052B417 pop ebp
    W32(c.fs_base, c.ecx);  // 0052B418 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052B41F pop ebx
    c.esp = c.esp + 0x1Cu;  // 0052B420 add esp, 0x1C
    return Ret(c);  // 0052B423 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004F35C0) { decomp::BroLvl_kasserine_pass_WaitTillLoop_4F35C0(ctx); }
DECOMP_FUNC(004F95E0) { decomp::BroLvl_kasserine_pass_WaitLoop_4F95E0(ctx); }
DECOMP_FUNC(004F99F0) { decomp::BroLvl_kasserine_pass_ForceKillOnDeath_WaitLoop_4F99F0(ctx); }
DECOMP_FUNC(004FD090) { decomp::BroLvl_kasserine_pass_SpawnSniperJeep_Wait_4FD090(ctx); }
DECOMP_FUNC(004FEC00) { decomp::BroLvl_kasserine_pass_Event1P38s_WaitLoop_4FEC00(ctx); }
DECOMP_FUNC(00501DD0) { decomp::BroLvl_kasserine_pass_Event4SpawnEngineers_WaitNotifyLoop_501DD0(ctx); }
DECOMP_FUNC(005051A0) { decomp::BroLvl_kasserine_pass_ev8_FlankLeft_WaitLoop_5051A0(ctx); }
DECOMP_FUNC(0050D490) { decomp::BroLvl_kasserine_pass_DestroyTanksPanzerschreckDone_WaitLoop_50D490(ctx); }
DECOMP_FUNC(0050EB10) { decomp::BroLvl_kasserine_pass_Event9Stuarts_WaitLoop_50EB10(ctx); }
DECOMP_FUNC(00511160) { decomp::BroLvl_kasserine_pass_Event9Mortars_WaitTill_511160(ctx); }
DECOMP_FUNC(00511520) { decomp::BroLvl_kasserine_pass_Event9Mortars_WaitOnObject_511520(ctx); }
DECOMP_FUNC(00513E30) { decomp::BroLvl_kasserine_pass_WaitLoop_513E30(ctx); }
DECOMP_FUNC(00515AE0) { decomp::BroLvl_kasserine_pass_Event3GermansRetreat_RunOnLoop_515AE0(ctx); }
DECOMP_FUNC(0051C390) { decomp::BroLvl_kasserine_pass_SetupEvent9Drones_Wait_51C390(ctx); }
DECOMP_FUNC(0051C780) { decomp::BroLvl_kasserine_pass_Event3TigerBattlePals_WaitTillLoop_51C780(ctx); }
DECOMP_FUNC(0051E570) { decomp::BroLvl_kasserine_pass_WaitTillLoop_51E570(ctx); }
DECOMP_FUNC(005223E0) { decomp::BroLvl_kasserine_pass_TigerAltPath_WaitTillLoop_5223E0(ctx); }
DECOMP_FUNC(005279C0) { decomp::BroLvl_kasserine_pass_WaitLoop_5279C0(ctx); }
DECOMP_FUNC(00528E40) { decomp::BroLvl_kasserine_pass_Event6GermanSnipers_WaitLoop_528E40(ctx); }
DECOMP_FUNC(0052AFE0) { decomp::BroLvl_kasserine_pass_LevelScript_kasserine_pass_InternalMain_WaitLoop_52AFE0(ctx); }
