// script / LIBEATOR mission section, agent 1 round 82: libeator level script functions (one per code shape; the functions of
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

// BroLvl_liberator_WaitTill_572540 (00572540): a piece of FUN_00572030 (+0x510); the texts lib_plane_explode_a, lib_plane_explode_b; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_Default_EF6522F9, ScrField_Default_EEAD8089, ScriptString_FromText, Scr_StartThread_ent_i_f_LIBEATOR, Scr_WaitTill, Scr_Wait, ScriptString_Release, Scr_WaitFrames; the script interface's 0x922210, 0x9221A4, 0x922BA0, 0x922290, 0x92228C, 0x922230, 0x922B20, 0x9228DC, 0x9221DC, 0x922214, 0x922540; an SEH frame
void BroLvl_liberator_WaitTill_572540(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00572540 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00572546 push 0xFFFFFFFF
    Push(c, 0x34C568u);  // 00572548 push 0x34C568
    Push(c, c.eax);  // 0057254D push eax
    W32(c.fs_base, c.esp);  // 0057254E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00572555 sub esp, 0x48
    Push(c, c.ebx);  // 00572558 push ebx
    Push(c, c.ebp);  // 00572559 push ebp
    Push(c, c.esi);  // 0057255A push esi
    c.esi = R32(c.esp + 0x64u);  // 0057255B mov esi, [esp+0x64]
    Push(c, c.edi);  // 0057255F push edi
    Push(c, c.esi);  // 00572560 push esi
    CallAt(c, 0x0011DB20, 0x00572566);  // 00572561 call 0x0011DB20
    c.edi = c.eax;  // 00572566 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00572568 add esp, 0x04
    if (c.edi == 0) {  // 0057256D jnz 0x00572574
        c.edi = 0x922E94u;  // 0057256F mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 00572574 push 0xA6289AC2
    c.ecx = c.edi;  // 00572579 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00572580);  // 0057257B call 0x0011DB70
    if (c.eax == 0) {  // 00572582 jnz 0x00572591
        Push(c, c.eax);  // 00572584 push eax
        Push(c, 0xA6289AC2u);  // 00572585 push 0xA6289AC2
        c.ecx = c.edi;  // 0057258A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00572591);  // 0057258C call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 00572591 mov edi, [eax]
    Push(c, c.edi);  // 00572593 push edi
    CallAt(c, R32(0x922210u), 0x0057259A);  // 00572594 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0057259A add esp, 0x04
    if (c.eax == 0) goto loc_00572A5F;  // 0057259F jz 0x00572A5F
    Push(c, 0xB6A4530u);  // 005725A5 push 0xB6A4530
    Push(c, c.edi);  // 005725AA push edi
    CallAt(c, R32(0x9221A4u), 0x005725B1);  // 005725AB call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 005725B1 add esp, 0x04
    c.eax = c.esp;  // 005725B4 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 005725B6 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 005725BA mov [eax], esi
    CallAt(c, 0x0012E160, 0x005725C1);  // 005725BC call 0x0012E160
    c.ebx = R32(c.eax);  // 005725C1 mov ebx, [eax]
    c.eax = c.esp;  // 005725C3 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 005725C5 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 005725C9 mov [eax], esi
    CallAt(c, 0x0012ED10, 0x005725D0);  // 005725CB call 0x0012ED10
    c.ebp = R32(c.eax);  // 005725D0 mov ebp, [eax]
    c.eax = c.esp + 0x50u;  // 005725D2 lea eax, [esp+0x50]
    Push(c, c.esi);  // 005725D6 push esi
    Push(c, c.eax);  // 005725D7 push eax
    CallAt(c, R32(0x922BA0u), 0x005725DE);  // 005725D8 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005725DE mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005725E0 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.ecx);  // 005725E8 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 005725EC mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 005725EF mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005725F3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 005725F6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005725FA push ecx
    c.edx = c.esp + 0x38u;  // 005725FB lea edx, [esp+0x38]
    Push(c, c.edx);  // 005725FF push edx
    W32(c.esp + 0x50u, c.eax);  // 00572600 mov [esp+0x50], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00572604 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0057260A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00572610 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922290u), 0x0057261C);  // 00572616 call [0x00922290]
    c.eax = c.esp + 0x60u;  // 0057261C lea eax, [esp+0x60]
    Push(c, c.esi);  // 00572620 push esi
    Push(c, c.eax);  // 00572621 push eax
    CallAt(c, R32(0x922BA0u), 0x00572628);  // 00572622 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00572628 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0057262A movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x44u, c.ecx);  // 00572632 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00572636 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 00572639 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0057263D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 00572640 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00572644 push ecx
    c.edx = c.esp + 0x54u;  // 00572645 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00572649 push edx
    W32(c.esp + 0x54u, c.eax);  // 0057264A mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0057264E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00572654 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0057265A movss [esp+0x60], xmm0
    CallAt(c, R32(0x92228Cu), 0x00572666);  // 00572660 call [0x0092228C]
    c.xmm[0] = X86Xmm{};  // 00572666 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x58u);  // 00572669 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 0057266D mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 00572671 mov edx, [esp+0x60]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00572675 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0057267B movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00572681 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00572689 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0057268F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x4Cu, c.eax);  // 00572697 mov [esp+0x4C], eax
    c.eax = R32(c.esp + 0x58u);  // 0057269B mov eax, [esp+0x58]
    W32(c.esp + 0x50u, c.ecx);  // 0057269F mov [esp+0x50], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 005726A3 mov ecx, [esp+0x5C]
    W32(c.esp + 0x54u, c.edx);  // 005726A7 mov [esp+0x54], edx
    c.edx = R32(c.esp + 0x60u);  // 005726AB mov edx, [esp+0x60]
    Push(c, 0x41200000u);  // 005726AF push 0x41200000
    W32(c.esp + 0x68u, c.eax);  // 005726B4 mov [esp+0x68], eax
    W32(c.esp + 0x6Cu, c.ecx);  // 005726B8 mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 005726BC mov [esp+0x70], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005726C0 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005726C6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005726CC movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922230u), 0x005726D8);  // 005726D2 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005726D8 fadd [0x0083EB98]
    Push(c, 0x3F800000u);  // 005726DE push 0x3F800000
    FstpF(c, c.esp + 0x44u);  // 005726E3 fstp [esp+0x44]
    CallAt(c, R32(0x922230u), 0x005726ED);  // 005726E7 call [0x00922230]
    c.esp = c.esp + 0x2Cu;  // 005726ED add esp, 0x2C
    x87_push(c, double(F(0x83EB24u)));  // 005726F0 fld [0x0083EB24]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 005726F6 movss xmm1, dword ptr [esp+0x30]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005726FC fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005726FE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00572700 fstp st0
    Push(c, c.esi);  // 00572702 push esi
    if (da >= db) {  // 00572703 jb 0x005727AD
        LoadSS(c, 0, R32(0x83F010u));  // 00572709 movss xmm0, dword ptr [0x0083F010]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00572711 mulss xmm1, xmm0
        W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 00572715 movss [esp+0x6C], xmm1
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 0057271B movss xmm1, dword ptr [esp+0x30]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00572721 mulss xmm1, xmm0
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00572725 movss [esp+0x18], xmm1
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0057272B movss xmm1, dword ptr [esp+0x2C]
        c.eax = c.esp + 0x50u;  // 00572731 lea eax, [esp+0x50]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00572735 mulss xmm1, xmm0
        Push(c, c.eax);  // 00572739 push eax
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0057273A movss [esp+0x30], xmm1
        CallAt(c, R32(0x922B20u), 0x00572746);  // 00572740 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00572746 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00572748 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0057274B mov eax, [eax+0x08]
        W32(c.esp + 0x3Cu, c.ecx);  // 0057274E mov [esp+0x3C], ecx
        LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00572752 movss xmm2, dword ptr [esp+0x3C]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 00572758 addss xmm2, [esp+0x30]
        W32(c.esp + 0x40u, c.edx);  // 0057275E mov [esp+0x40], edx
        LoadSS(c, 1, R32(c.esp + 0x40u));  // 00572762 movss xmm1, dword ptr [esp+0x40]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 00572768 addss xmm1, [esp+0x1C]
        W32(c.esp + 0x44u, c.eax);  // 0057276E mov [esp+0x44], eax
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 00572772 movss xmm0, dword ptr [esp+0x44]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x70u));  // 00572778 addss xmm0, [esp+0x70]
        W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0057277E movss [esp+0x3C], xmm2
        c.ecx = R32(c.esp + 0x3Cu);  // 00572784 mov ecx, [esp+0x3C]
        W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00572788 movss [esp+0x40], xmm1
        c.edx = R32(c.esp + 0x40u);  // 0057278E mov edx, [esp+0x40]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00572792 movss [esp+0x44], xmm0
        c.eax = R32(c.esp + 0x44u);  // 00572798 mov eax, [esp+0x44]
        W32(c.esp + 0x24u, c.ecx);  // 0057279C mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 005727A0 mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 005727A4 mov [esp+0x2C], eax
        goto loc_0057284C;  // 005727A8 jmp 0x0057284C
    }
    LoadSS(c, 0, R32(0x7CE2FCu));  // 005727AD movss xmm0, dword ptr [0x007CE2FC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005727B5 mulss xmm1, xmm0
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 005727B9 movss [esp+0x6C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 005727BF movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005727C5 mulss xmm1, xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 005727C9 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 005727CF movss xmm1, dword ptr [esp+0x2C]
    c.ecx = c.esp + 0x50u;  // 005727D5 lea ecx, [esp+0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005727D9 mulss xmm1, xmm0
    Push(c, c.ecx);  // 005727DD push ecx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 005727DE movss [esp+0x30], xmm1
    CallAt(c, R32(0x922B20u), 0x005727EA);  // 005727E4 call [0x00922B20]
    c.edx = R32(c.eax);  // 005727EA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005727EC mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 005727EF mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 005727F3 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 005727F6 movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 005727FC addss xmm2, [esp+0x30]
    W32(c.esp + 0x40u, c.ecx);  // 00572802 mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00572806 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 0057280C addss xmm1, [esp+0x1C]
    W32(c.esp + 0x44u, c.edx);  // 00572812 mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00572816 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x70u));  // 0057281C addss xmm0, [esp+0x70]
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 00572822 movss [esp+0x3C], xmm2
    c.eax = R32(c.esp + 0x3Cu);  // 00572828 mov eax, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0057282C movss [esp+0x40], xmm1
    c.ecx = R32(c.esp + 0x40u);  // 00572832 mov ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00572836 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 0057283C mov edx, [esp+0x44]
    W32(c.esp + 0x24u, c.eax);  // 00572840 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 00572844 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00572848 mov [esp+0x2C], edx
loc_0057284C:
    c.esp = c.esp + 0x8u;  // 0057284C add esp, 0x08
    Push(c, 0x3F800000u);  // 0057284F push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0057285A);  // 00572854 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0057285A fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00572860 fxch st1
    c.esp = c.esp + 0x4u;  // 00572862 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00572865 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00572867 fstp st0
    if (da >= db) {  // 00572869 jb 0x005728C4
        c.eax = c.esp + 0x4Cu;  // 0057286B lea eax, [esp+0x4C]
        Push(c, c.edi);  // 0057286F push edi
        Push(c, c.eax);  // 00572870 push eax
        CallAt(c, R32(0x922BA0u), 0x00572877);  // 00572871 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00572877 mov ecx, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 00572879 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esp + 0x3Cu, c.ecx);  // 00572881 mov [esp+0x3C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00572885 mov edx, [eax+0x04]
        W32(c.esp + 0x40u, c.edx);  // 00572888 mov [esp+0x40], edx
        c.eax = R32(c.eax + 0x8u);  // 0057288C mov eax, [eax+0x08]
        c.ecx = c.esp + 0x3Cu;  // 0057288F lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00572893 push ecx
        c.edx = c.esp + 0x34u;  // 00572894 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00572898 push edx
        W32(c.esp + 0x4Cu, c.eax);  // 00572899 mov [esp+0x4C], eax
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0057289D movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005728A3 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005728A9 movss [esp+0x40], xmm0
        CallAt(c, R32(0x922290u), 0x005728B5);  // 005728AF call [0x00922290]
        c.eax = c.esp + 0x5Cu;  // 005728B5 lea eax, [esp+0x5C]
        Push(c, c.esi);  // 005728B9 push esi
        Push(c, c.eax);  // 005728BA push eax
        CallAt(c, R32(0x922B20u), 0x005728C1);  // 005728BB call [0x00922B20]
        c.esp = c.esp + 0x18u;  // 005728C1 add esp, 0x18
    }
    Push(c, 0x3F800000u);  // 005728C4 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005728CF);  // 005728C9 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 005728CF fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 005728D5 add esp, 0x04
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005728D8 fxch st1
    Push(c, c.ecx);  // 005728DA push ecx
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005728DB fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005728DD fstp st0
    W32(c.esp + 0x6Cu, c.esp);  // 005728DF mov [esp+0x6C], esp
    c.ecx = c.esp;  // 005728E3 mov ecx, esp
    if (da >= db) {  // 005728E5 jb 0x005728FF
        Push(c, 0x805920u);  // 005728E7 push 0x805920
        CallAt(c, 0x0011EB50, 0x005728F1);  // 005728EC call 0x0011EB50
        Push(c, c.ecx);  // 005728F1 push ecx
        c.ecx = c.esp + 0x70u;  // 005728F2 lea ecx, [esp+0x70]
        W32(c.esp + 0x70u, c.esp);  // 005728F6 mov [esp+0x70], esp
        c.eax = c.esp;  // 005728FA mov eax, esp
        Push(c, c.ecx);  // 005728FC push ecx
        goto loc_00572915;  // 005728FD jmp 0x00572915
    }
    Push(c, 0x80590Cu);  // 005728FF push 0x80590C
    CallAt(c, 0x0011EB50, 0x00572909);  // 00572904 call 0x0011EB50
    Push(c, c.ecx);  // 00572909 push ecx
    c.edx = c.esp + 0x70u;  // 0057290A lea edx, [esp+0x70]
    W32(c.esp + 0x70u, c.esp);  // 0057290E mov [esp+0x70], esp
    c.eax = c.esp;  // 00572912 mov eax, esp
    Push(c, c.edx);  // 00572914 push edx
loc_00572915:
    W32(c.eax, c.esi);  // 00572915 mov [eax], esi
    CallAt(c, 0x0056F060, 0x0057291C);  // 00572917 call 0x0056F060
    c.eax = R32(c.esp + 0x24u);  // 0057291C mov eax, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 00572920 add esp, 0x0C
    Push(c, 0x0u);  // 00572923 push 0x00
    Push(c, c.eax);  // 00572925 push eax
    c.ecx = c.esp + 0x48u;  // 00572926 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0057292A push ecx
    c.edx = c.esp + 0x28u;  // 0057292B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0057292F push edx
    Push(c, c.esi);  // 00572930 push esi
    CallAt(c, R32(0x9228DCu), 0x00572937);  // 00572931 call [0x009228DC]
    Push(c, 0x3F800000u);  // 00572937 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00572942);  // 0057293C call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00572942 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00572948 fxch st1
    c.esp = c.esp + 0x18u;  // 0057294A add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057294D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057294F fstp st0
    if (da >= db) {  // 00572951 jb 0x0057296F
        c.eax = 0x80CECB27u;  // 00572953 mov eax, 0x80CECB27
        Push(c, c.eax);  // 00572958 push eax
        Push(c, c.ecx);  // 00572959 push ecx
        c.eax = c.esp;  // 0057295A mov eax, esp
        W32(c.esp + 0x70u, c.esp);  // 0057295C mov [esp+0x70], esp
        W32(c.eax, c.esi);  // 00572960 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00572967);  // 00572962 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00572967 add esp, 0x08
        goto loc_00572A1E;  // 0057296A jmp 0x00572A1E
    }
    Push(c, 0x40800000u);  // 0057296F push 0x40800000
    CallAt(c, R32(0x922230u), 0x0057297A);  // 00572974 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057297A fadd [0x0083EBA8]
    FstpF(c, c.esp);  // 00572980 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00572988);  // 00572983 call 0x0011E4F0
    Push(c, 0x3F800000u);  // 00572988 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00572993);  // 0057298D call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00572993 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00572999 fxch st1
    c.esp = c.esp + 0x8u;  // 0057299B add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057299E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005729A0 fstp st0
    if (da >= db) {  // 005729A2 jb 0x005729D5
        Push(c, 0x805920u);  // 005729A4 push 0x805920
        c.ecx = c.esp + 0x6Cu;  // 005729A9 lea ecx, [esp+0x6C]
        CallAt(c, 0x0011EB50, 0x005729B2);  // 005729AD call 0x0011EB50
        Push(c, 0x0u);  // 005729B2 push 0x00
        Push(c, 0x0u);  // 005729B4 push 0x00
        Push(c, 0xE6F61FF2u);  // 005729B6 push 0xE6F61FF2
        c.eax = c.esp + 0x74u;  // 005729BB lea eax, [esp+0x74]
        Push(c, c.eax);  // 005729BF push eax
        Push(c, c.esi);  // 005729C0 push esi
        W32(c.esp + 0x74u, 0x0u);  // 005729C1 mov dword ptr [esp+0x74], 0x00
        CallAt(c, R32(0x9221DCu), 0x005729CF);  // 005729C9 call [0x009221DC]
        c.ecx = c.esp + 0x7Cu;  // 005729CF lea ecx, [esp+0x7C]
        goto loc_00572A04;  // 005729D3 jmp 0x00572A04
    }
    Push(c, 0x80590Cu);  // 005729D5 push 0x80590C
    c.ecx = c.esp + 0x14u;  // 005729DA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005729E3);  // 005729DE call 0x0011EB50
    Push(c, 0x0u);  // 005729E3 push 0x00
    Push(c, 0x0u);  // 005729E5 push 0x00
    Push(c, 0xE6F61FF2u);  // 005729E7 push 0xE6F61FF2
    c.ecx = c.esp + 0x1Cu;  // 005729EC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005729F0 push ecx
    Push(c, c.esi);  // 005729F1 push esi
    W32(c.esp + 0x74u, 0x1u);  // 005729F2 mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221DCu), 0x00572A00);  // 005729FA call [0x009221DC]
    c.ecx = c.esp + 0x24u;  // 00572A00 lea ecx, [esp+0x24]
loc_00572A04:
    c.esp = c.esp + 0x14u;  // 00572A04 add esp, 0x14
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 00572A07 mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00572A14);  // 00572A0F call 0x0011D640
    Push(c, 0x0u);  // 00572A14 push 0x00
    CallAt(c, 0x0011E540, 0x00572A1B);  // 00572A16 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00572A1B add esp, 0x04
loc_00572A1E:
    Push(c, c.ebx);  // 00572A1E push ebx
    CallAt(c, R32(0x922214u), 0x00572A25);  // 00572A1F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00572A25 add esp, 0x04
    if (c.eax != 0) {  // 00572A2A jz 0x00572A36
        Push(c, c.ebx);  // 00572A2C push ebx
        CallAt(c, R32(0x922540u), 0x00572A33);  // 00572A2D call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00572A33 add esp, 0x04
    }
    Push(c, c.ebp);  // 00572A36 push ebp
    CallAt(c, R32(0x922214u), 0x00572A3D);  // 00572A37 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00572A3D add esp, 0x04
    if (c.eax != 0) {  // 00572A42 jz 0x00572A4E
        Push(c, c.ebp);  // 00572A44 push ebp
        CallAt(c, R32(0x922540u), 0x00572A4B);  // 00572A45 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00572A4B add esp, 0x04
    }
    Push(c, c.esi);  // 00572A4E push esi
    CallAt(c, R32(0x922540u), 0x00572A55);  // 00572A4F call [0x00922540]
    Push(c, c.edi);  // 00572A55 push edi
    CallAt(c, R32(0x922540u), 0x00572A5C);  // 00572A56 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00572A5C add esp, 0x08
loc_00572A5F:
    c.ecx = R32(c.esp + 0x58u);  // 00572A5F mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 00572A63 pop edi
    c.esi = Pop(c);  // 00572A64 pop esi
    c.ebp = Pop(c);  // 00572A65 pop ebp
    W32(c.fs_base, c.ecx);  // 00572A66 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00572A6D pop ebx
    c.esp = c.esp + 0x54u;  // 00572A6E add esp, 0x54
    return Ret(c);  // 00572A71 ret
}

// BroLvl_liberator_WaitLoop_5730B0 (005730B0): a piece of FUN_00572f90 (+0x120); the texts sweeping_flyby_1, sweeping_flyby_2, sweeping_flyby_3, sweeping_flyby_4, Ace_Attack_1, Ace_Attack_2, Ace_Attack_3, P38_By_1, P38_By_2, P38_By_3; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_i_PROLOGUE, Scr_Wait, Scr_WaitTill; the script interface's 0x922188, 0x922B20, 0x922268, 0x9221DC; a loop; an SEH frame
void BroLvl_liberator_WaitLoop_5730B0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005730B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005730B6 push 0xFFFFFFFF
    Push(c, 0x34C62Cu);  // 005730B8 push 0x34C62C
    Push(c, c.eax);  // 005730BD push eax
    W32(c.fs_base, c.esp);  // 005730BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 005730C5 sub esp, 0x74
    Push(c, c.ebp);  // 005730C8 push ebp
    Push(c, c.esi);  // 005730C9 push esi
    c.esi = R32(c.esp + 0x8Cu);  // 005730CA mov esi, [esp+0x8C]
    Push(c, c.edi);  // 005730D1 push edi
    Push(c, 0x6730AE8u);  // 005730D2 push 0x6730AE8
    Push(c, c.esi);  // 005730D7 push esi
    CallAt(c, R32(0x922188u), 0x005730DE);  // 005730D8 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005730DE add esp, 0x08
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005730E1 or ebp, 0xFFFFFFFF
loc_005730E4:
    Push(c, c.esi);  // 005730E4 push esi
    CallAt(c, 0x0011DB20, 0x005730EA);  // 005730E5 call 0x0011DB20
    c.edi = c.eax;  // 005730EA mov edi, eax
    c.esp = c.esp + 0x4u;  // 005730EC add esp, 0x04
    if (c.edi == 0) {  // 005730F1 jnz 0x005730F8
        c.edi = 0x922E94u;  // 005730F3 mov edi, 0x922E94
    }
    Push(c, 0x8ECBBB75u);  // 005730F8 push 0x8ECBBB75
    c.ecx = c.edi;  // 005730FD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00573104);  // 005730FF call 0x0011DB70
    if (c.eax == 0) {  // 00573106 jnz 0x00573122
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00573108 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x38u, uint8_t((c.eax & 0xFF)));  // 0057310D mov byte ptr [esp+0x38], al
        c.ecx = R32(c.esp + 0x38u);  // 00573111 mov ecx, [esp+0x38]
        Push(c, c.ecx);  // 00573115 push ecx
        Push(c, 0x8ECBBB75u);  // 00573116 push 0x8ECBBB75
        c.ecx = c.edi;  // 0057311B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00573122);  // 0057311D call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_005735A4;  // 00573125 jnz 0x005735A4
    c.edx = R32(0x921E68u);  // 0057312B mov edx, [0x00921E68]
    Push(c, c.edx);  // 00573131 push edx
    c.eax = c.esp + 0x6Cu;  // 00573132 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 00573136 push eax
    CallAt(c, R32(0x922B20u), 0x0057313D);  // 00573137 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057313D mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0057313F mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00573143 mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 00573146 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0057314A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x7Cu;  // 0057314D lea ecx, [esp+0x7C]
    Push(c, c.esi);  // 00573151 push esi
    Push(c, c.ecx);  // 00573152 push ecx
    W32(c.esp + 0x68u, c.eax);  // 00573153 mov [esp+0x68], eax
    CallAt(c, R32(0x922B20u), 0x0057315D);  // 00573157 call [0x00922B20]
    c.edx = R32(c.eax);  // 0057315D mov edx, [eax]
    W32(c.esp + 0x6Cu, c.edx);  // 0057315F mov [esp+0x6C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00573163 mov ecx, [eax+0x04]
    W32(c.esp + 0x70u, c.ecx);  // 00573166 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x8u);  // 0057316A mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 0057316D lea eax, [esp+0x60]
    Push(c, c.eax);  // 00573171 push eax
    c.ecx = c.esp + 0x70u;  // 00573172 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00573176 push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 00573177 mov [esp+0x7C], edx
    CallAt(c, R32(0x922268u), 0x00573181);  // 0057317B call [0x00922268]
    FstpF(c, c.esp + 0x58u);  // 00573181 fstp [esp+0x58]
    Push(c, c.esi);  // 00573185 push esi
    CallAt(c, 0x0011DB20, 0x0057318B);  // 00573186 call 0x0011DB20
    c.edi = c.eax;  // 0057318B mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0057318D add esp, 0x1C
    if (c.edi == 0) {  // 00573192 jnz 0x00573199
        c.edi = 0x922E94u;  // 00573194 mov edi, 0x922E94
    }
    Push(c, 0x703296F4u);  // 00573199 push 0x703296F4
    c.ecx = c.edi;  // 0057319E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005731A5);  // 005731A0 call 0x0011DB70
    if (c.eax == 0) {  // 005731A7 jnz 0x005731C8
        LoadSS(c, 0, R32(0x922EACu));  // 005731A9 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005731B1 movss [esp+0x3C], xmm0
        c.edx = R32(c.esp + 0x3Cu);  // 005731B7 mov edx, [esp+0x3C]
        Push(c, c.edx);  // 005731BB push edx
        Push(c, 0x703296F4u);  // 005731BC push 0x703296F4
        c.ecx = c.edi;  // 005731C1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005731C8);  // 005731C3 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005731C8 mov eax, [eax]
    c.ecx = R32(c.esp + 0x40u);  // 005731CA mov ecx, [esp+0x40]
    W32(c.esp + 0xCu, c.eax);  // 005731CE mov [esp+0x0C], eax
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 005731D2 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 005731D8 mov [esp+0x44], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x44u)) {  // 005731E1 jbe 0x005731EA
        c.eax = 0x1u;  // 005731E3 mov eax, 0x01
        goto loc_005731EC;  // 005731E8 jmp 0x005731EC
    }
    c.eax = 0u;  // 005731EA xor eax, eax
loc_005731EC:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005731EC cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005731F7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00573592;  // 005731FB jnp 0x00573592
    Push(c, c.esi);  // 00573201 push esi
    CallAt(c, 0x0011DB20, 0x00573207);  // 00573202 call 0x0011DB20
    c.edi = c.eax;  // 00573207 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00573209 add esp, 0x04
    if (c.edi == 0) {  // 0057320E jnz 0x00573215
        c.edi = 0x922E94u;  // 00573210 mov edi, 0x922E94
    }
    Push(c, 0x8ECBBB75u);  // 00573215 push 0x8ECBBB75
    c.ecx = c.edi;  // 0057321A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00573221);  // 0057321C call 0x0011DB70
    if (c.eax == 0) {  // 00573223 jnz 0x00573240
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00573225 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x48u, uint8_t((c.edx & 0xFF)));  // 0057322B mov byte ptr [esp+0x48], dl
        c.eax = R32(c.esp + 0x48u);  // 0057322F mov eax, [esp+0x48]
        Push(c, c.eax);  // 00573233 push eax
        Push(c, 0x8ECBBB75u);  // 00573234 push 0x8ECBBB75
        c.ecx = c.edi;  // 00573239 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00573240);  // 0057323B call 0x0011EA10
    }
    Push(c, c.esi);  // 00573240 push esi
    W8(c.eax, uint8_t(0x0u));  // 00573241 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00573249);  // 00573244 call 0x0011DB20
    c.edi = c.eax;  // 00573249 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0057324B add esp, 0x04
    if (c.edi == 0) {  // 00573250 jnz 0x00573257
        c.edi = 0x922E94u;  // 00573252 mov edi, 0x922E94
    }
    Push(c, 0x77C745B5u);  // 00573257 push 0x77C745B5
    c.ecx = c.edi;  // 0057325C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00573263);  // 0057325E call 0x0011DB70
    if (c.eax == 0) {  // 00573265 jnz 0x00573279
        c.eax = R32(0x922EC0u);  // 00573267 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0057326C push eax
        Push(c, 0x77C745B5u);  // 0057326D push 0x77C745B5
        c.ecx = c.edi;  // 00573272 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00573279);  // 00573274 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00573279 mov eax, [eax]
    if (c.eax > 0x9u) goto loc_00573551;  // 0057327E jnbe 0x00573551
    switch (R32(c.eax * 4 + 0x5735D4u)) {  // 00573284 jmp [eax*4+0x5735D4]
    case 0x57328Bu: goto loc_0057328B;
    case 0x5732BFu: goto loc_005732BF;
    case 0x57330Bu: goto loc_0057330B;
    case 0x573357u: goto loc_00573357;
    case 0x57338Bu: goto loc_0057338B;
    case 0x5733D7u: goto loc_005733D7;
    case 0x573423u: goto loc_00573423;
    case 0x573457u: goto loc_00573457;
    case 0x5734A3u: goto loc_005734A3;
    case 0x5734ECu: goto loc_005734EC;
    default: return Jump(c, R32(c.eax * 4 + 0x5735D4u));
    }
loc_0057328B:
    Push(c, 0x8059FCu);  // 0057328B push 0x8059FC
    c.ecx = c.esp + 0x14u;  // 00573290 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00573299);  // 00573294 call 0x0011EB50
    Push(c, 0x0u);  // 00573299 push 0x00
    Push(c, 0x0u);  // 0057329B push 0x00
    Push(c, 0x0u);  // 0057329D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0057329F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005732A3 push ecx
    Push(c, c.esi);  // 005732A4 push esi
    W32(c.esp + 0x9Cu, 0x0u);  // 005732A5 mov dword ptr [esp+0x9C], 0x00
    CallAt(c, R32(0x9221DCu), 0x005732B6);  // 005732B0 call [0x009221DC]
    c.ecx = c.esp + 0x24u;  // 005732B6 lea ecx, [esp+0x24]
    goto loc_0057351B;  // 005732BA jmp 0x0057351B
loc_005732BF:
    Push(c, 0x8059E8u);  // 005732BF push 0x8059E8
    c.ecx = c.esp + 0x18u;  // 005732C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005732CD);  // 005732C8 call 0x0011EB50
    Push(c, 0x0u);  // 005732CD push 0x00
    Push(c, 0x0u);  // 005732CF push 0x00
    Push(c, 0x0u);  // 005732D1 push 0x00
    c.eax = c.esp + 0x20u;  // 005732D3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005732D7 push eax
    Push(c, c.esi);  // 005732D8 push esi
    W32(c.esp + 0x9Cu, 0x1u);  // 005732D9 mov dword ptr [esp+0x9C], 0x01
    CallAt(c, R32(0x9221DCu), 0x005732EA);  // 005732E4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005732EA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005732ED lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 005732F1 mov [esp+0x0C], eax
    W32(c.esp + 0x88u, c.ebp);  // 005732F5 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x00573301);  // 005732FC call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00573301 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00573305 push ecx
    goto loc_00573533;  // 00573306 jmp 0x00573533
loc_0057330B:
    Push(c, 0x8059D4u);  // 0057330B push 0x8059D4
    c.ecx = c.esp + 0x1Cu;  // 00573310 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00573319);  // 00573314 call 0x0011EB50
    Push(c, 0x0u);  // 00573319 push 0x00
    Push(c, 0x0u);  // 0057331B push 0x00
    Push(c, 0x0u);  // 0057331D push 0x00
    c.edx = c.esp + 0x24u;  // 0057331F lea edx, [esp+0x24]
    Push(c, c.edx);  // 00573323 push edx
    Push(c, c.esi);  // 00573324 push esi
    W32(c.esp + 0x9Cu, 0x2u);  // 00573325 mov dword ptr [esp+0x9C], 0x02
    CallAt(c, R32(0x9221DCu), 0x00573336);  // 00573330 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00573336 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00573339 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, c.eax);  // 0057333D mov [esp+0x0C], eax
    W32(c.esp + 0x88u, c.ebp);  // 00573341 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x0057334D);  // 00573348 call 0x0011D640
    c.eax = c.esp + 0xCu;  // 0057334D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00573351 push eax
    goto loc_00573533;  // 00573352 jmp 0x00573533
loc_00573357:
    Push(c, 0x8059C0u);  // 00573357 push 0x8059C0
    c.ecx = c.esp + 0x20u;  // 0057335C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00573365);  // 00573360 call 0x0011EB50
    Push(c, 0x0u);  // 00573365 push 0x00
    Push(c, 0x0u);  // 00573367 push 0x00
    Push(c, 0x0u);  // 00573369 push 0x00
    c.ecx = c.esp + 0x28u;  // 0057336B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0057336F push ecx
    Push(c, c.esi);  // 00573370 push esi
    W32(c.esp + 0x9Cu, 0x3u);  // 00573371 mov dword ptr [esp+0x9C], 0x03
    CallAt(c, R32(0x9221DCu), 0x00573382);  // 0057337C call [0x009221DC]
    c.ecx = c.esp + 0x30u;  // 00573382 lea ecx, [esp+0x30]
    goto loc_0057351B;  // 00573386 jmp 0x0057351B
loc_0057338B:
    Push(c, 0x8059B0u);  // 0057338B push 0x8059B0
    c.ecx = c.esp + 0x24u;  // 00573390 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00573399);  // 00573394 call 0x0011EB50
    Push(c, 0x0u);  // 00573399 push 0x00
    Push(c, 0x0u);  // 0057339B push 0x00
    Push(c, 0x0u);  // 0057339D push 0x00
    c.eax = c.esp + 0x2Cu;  // 0057339F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005733A3 push eax
    Push(c, c.esi);  // 005733A4 push esi
    W32(c.esp + 0x9Cu, 0x4u);  // 005733A5 mov dword ptr [esp+0x9C], 0x04
    CallAt(c, R32(0x9221DCu), 0x005733B6);  // 005733B0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005733B6 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 005733B9 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, c.eax);  // 005733BD mov [esp+0x0C], eax
    W32(c.esp + 0x88u, c.ebp);  // 005733C1 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x005733CD);  // 005733C8 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005733CD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005733D1 push ecx
    goto loc_00573533;  // 005733D2 jmp 0x00573533
loc_005733D7:
    Push(c, 0x8059A0u);  // 005733D7 push 0x8059A0
    c.ecx = c.esp + 0x28u;  // 005733DC lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005733E5);  // 005733E0 call 0x0011EB50
    Push(c, 0x0u);  // 005733E5 push 0x00
    Push(c, 0x0u);  // 005733E7 push 0x00
    Push(c, 0x0u);  // 005733E9 push 0x00
    c.edx = c.esp + 0x30u;  // 005733EB lea edx, [esp+0x30]
    Push(c, c.edx);  // 005733EF push edx
    Push(c, c.esi);  // 005733F0 push esi
    W32(c.esp + 0x9Cu, 0x5u);  // 005733F1 mov dword ptr [esp+0x9C], 0x05
    CallAt(c, R32(0x9221DCu), 0x00573402);  // 005733FC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00573402 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00573405 lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, c.eax);  // 00573409 mov [esp+0x0C], eax
    W32(c.esp + 0x88u, c.ebp);  // 0057340D mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x00573419);  // 00573414 call 0x0011D640
    c.eax = c.esp + 0xCu;  // 00573419 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0057341D push eax
    goto loc_00573533;  // 0057341E jmp 0x00573533
loc_00573423:
    Push(c, 0x805990u);  // 00573423 push 0x805990
    c.ecx = c.esp + 0x2Cu;  // 00573428 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00573431);  // 0057342C call 0x0011EB50
    Push(c, 0x0u);  // 00573431 push 0x00
    Push(c, 0x0u);  // 00573433 push 0x00
    Push(c, 0x0u);  // 00573435 push 0x00
    c.ecx = c.esp + 0x34u;  // 00573437 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0057343B push ecx
    Push(c, c.esi);  // 0057343C push esi
    W32(c.esp + 0x9Cu, 0x6u);  // 0057343D mov dword ptr [esp+0x9C], 0x06
    CallAt(c, R32(0x9221DCu), 0x0057344E);  // 00573448 call [0x009221DC]
    c.ecx = c.esp + 0x3Cu;  // 0057344E lea ecx, [esp+0x3C]
    goto loc_0057351B;  // 00573452 jmp 0x0057351B
loc_00573457:
    Push(c, 0x805984u);  // 00573457 push 0x805984
    c.ecx = c.esp + 0x30u;  // 0057345C lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00573465);  // 00573460 call 0x0011EB50
    Push(c, 0x0u);  // 00573465 push 0x00
    Push(c, 0x0u);  // 00573467 push 0x00
    Push(c, 0x0u);  // 00573469 push 0x00
    c.eax = c.esp + 0x38u;  // 0057346B lea eax, [esp+0x38]
    Push(c, c.eax);  // 0057346F push eax
    Push(c, c.esi);  // 00573470 push esi
    W32(c.esp + 0x9Cu, 0x7u);  // 00573471 mov dword ptr [esp+0x9C], 0x07
    CallAt(c, R32(0x9221DCu), 0x00573482);  // 0057347C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00573482 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 00573485 lea ecx, [esp+0x2C]
    W32(c.esp + 0xCu, c.eax);  // 00573489 mov [esp+0x0C], eax
    W32(c.esp + 0x88u, c.ebp);  // 0057348D mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x00573499);  // 00573494 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00573499 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0057349D push ecx
    goto loc_00573533;  // 0057349E jmp 0x00573533
loc_005734A3:
    Push(c, 0x805978u);  // 005734A3 push 0x805978
    c.ecx = c.esp + 0x34u;  // 005734A8 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x005734B1);  // 005734AC call 0x0011EB50
    Push(c, 0x0u);  // 005734B1 push 0x00
    Push(c, 0x0u);  // 005734B3 push 0x00
    Push(c, 0x0u);  // 005734B5 push 0x00
    c.edx = c.esp + 0x3Cu;  // 005734B7 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005734BB push edx
    Push(c, c.esi);  // 005734BC push esi
    W32(c.esp + 0x9Cu, 0x8u);  // 005734BD mov dword ptr [esp+0x9C], 0x08
    CallAt(c, R32(0x9221DCu), 0x005734CE);  // 005734C8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005734CE add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 005734D1 lea ecx, [esp+0x30]
    W32(c.esp + 0xCu, c.eax);  // 005734D5 mov [esp+0x0C], eax
    W32(c.esp + 0x88u, c.ebp);  // 005734D9 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x005734E5);  // 005734E0 call 0x0011D640
    c.eax = c.esp + 0xCu;  // 005734E5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005734E9 push eax
    goto loc_00573533;  // 005734EA jmp 0x00573533
loc_005734EC:
    Push(c, 0x80596Cu);  // 005734EC push 0x80596C
    c.ecx = c.esp + 0x38u;  // 005734F1 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x005734FA);  // 005734F5 call 0x0011EB50
    Push(c, 0x0u);  // 005734FA push 0x00
    Push(c, 0x0u);  // 005734FC push 0x00
    Push(c, 0x0u);  // 005734FE push 0x00
    c.ecx = c.esp + 0x40u;  // 00573500 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00573504 push ecx
    Push(c, c.esi);  // 00573505 push esi
    W32(c.esp + 0x9Cu, 0x9u);  // 00573506 mov dword ptr [esp+0x9C], 0x09
    CallAt(c, R32(0x9221DCu), 0x00573517);  // 00573511 call [0x009221DC]
    c.ecx = c.esp + 0x48u;  // 00573517 lea ecx, [esp+0x48]
loc_0057351B:
    c.esp = c.esp + 0x14u;  // 0057351B add esp, 0x14
    W32(c.esp + 0x88u, c.ebp);  // 0057351E mov [esp+0x88], ebp
    W32(c.esp + 0xCu, c.eax);  // 00573525 mov [esp+0x0C], eax
    CallAt(c, 0x0011D640, 0x0057352E);  // 00573529 call 0x0011D640
    c.edx = c.esp + 0xCu;  // 0057352E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00573532 push edx
loc_00573533:
    Push(c, c.ecx);  // 00573533 push ecx
    c.eax = c.esp;  // 00573534 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00573536 mov [esp+0x4C], esp
    Push(c, 0x567180u);  // 0057353A push 0x567180
    Push(c, 0x0u);  // 0057353F push 0x00
    Push(c, 0x0u);  // 00573541 push 0x00
    Push(c, 0x0u);  // 00573543 push 0x00
    Push(c, 0x0u);  // 00573545 push 0x00
    W32(c.eax, c.esi);  // 00573547 mov [eax], esi
    CallAt(c, 0x0045A680, 0x0057354E);  // 00573549 call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 0057354E add esp, 0x1C
loc_00573551:
    Push(c, c.esi);  // 00573551 push esi
    CallAt(c, 0x0011DB20, 0x00573557);  // 00573552 call 0x0011DB20
    c.edi = c.eax;  // 00573557 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00573559 add esp, 0x04
    if (c.edi == 0) {  // 0057355E jnz 0x00573565
        c.edi = 0x922E94u;  // 00573560 mov edi, 0x922E94
    }
    Push(c, 0x8ECBBB75u);  // 00573565 push 0x8ECBBB75
    c.ecx = c.edi;  // 0057356A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00573571);  // 0057356C call 0x0011DB70
    if (c.eax == 0) {  // 00573573 jnz 0x0057358F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00573575 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x4Cu, uint8_t((c.eax & 0xFF)));  // 0057357A mov byte ptr [esp+0x4C], al
        c.ecx = R32(c.esp + 0x4Cu);  // 0057357E mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 00573582 push ecx
        Push(c, 0x8ECBBB75u);  // 00573583 push 0x8ECBBB75
        c.ecx = c.edi;  // 00573588 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0057358F);  // 0057358A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0057358F mov byte ptr [eax], 0x01
loc_00573592:
    Push(c, 0x3E800000u);  // 00573592 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0057359C);  // 00573597 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0057359C add esp, 0x04
    goto loc_005730E4;  // 0057359F jmp 0x005730E4
loc_005735A4:
    c.eax = 0x9A73C1C0u;  // 005735A4 mov eax, 0x9A73C1C0
    Push(c, c.eax);  // 005735A9 push eax
    Push(c, c.ecx);  // 005735AA push ecx
    c.eax = c.esp;  // 005735AB mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 005735AD mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 005735B1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005735B8);  // 005735B3 call 0x0011E570
    c.ecx = R32(c.esp + 0x88u);  // 005735B8 mov ecx, [esp+0x88]
    c.esp = c.esp + 0x8u;  // 005735BF add esp, 0x08
    c.edi = Pop(c);  // 005735C2 pop edi
    c.esi = Pop(c);  // 005735C3 pop esi
    W32(c.fs_base, c.ecx);  // 005735C4 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005735CB pop ebp
    c.esp = c.esp + 0x80u;  // 005735CC add esp, 0x80
    return Ret(c);  // 005735D2 ret
}

// BroLvl_liberator_WaitLoop_576550 (00576550): the texts BallTurret_Lower; calls BroLvl_liberator_CheckNoLock, Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, Scr_Alloc, KeyTable_Set, Scr_WaitFrames, DynArray_Resize; the script interface's 0x9227FC, 0x92250C, 0x9224FC, 0x922B20, 0x9221DC, 0x922B24, 0x92259C, 0x92252C, 0x922568, 0x922564, 0x922BA0, 0x922BA4, 0x922660, 0x92265C, 0x922668, 0x922928, 0x92216C, 0x922844, 0x9221A4; a loop; an SEH frame
void BroLvl_liberator_WaitLoop_576550(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00576550 push 0xFFFFFFFF
    Push(c, 0x34C783u);  // 00576552 push 0x34C783
    c.eax = R32(c.fs_base);  // 00576557 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057655D push eax
    W32(c.fs_base, c.esp);  // 0057655E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00576565 sub esp, 0x34
    Push(c, c.ebx);  // 00576568 push ebx
    Push(c, c.ebp);  // 00576569 push ebp
    Push(c, c.esi);  // 0057656A push esi
    Push(c, c.edi);  // 0057656B push edi
    Push(c, c.ecx);  // 0057656C push ecx
    c.eax = c.esp;  // 0057656D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0057656F mov [esp+0x14], esp
    Push(c, c.ecx);  // 00576573 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00576574 mov byte ptr [eax], 0x00
    c.ecx = R32(0x921E68u);  // 00576577 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 0057657D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0057657F mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00576583 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x0057658A);  // 00576585 call 0x0056C7F0
    c.edx = R32(0x921E54u);  // 0057658A mov edx, [0x00921E54]
    LoadSS(c, 0, R32(0x83EB64u));  // 00576590 movss xmm0, dword ptr [0x0083EB64]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00576598 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 0057659E movss xmm0, dword ptr [0x0083EB60]
    c.eax = c.esp + 0x28u;  // 005765A6 lea eax, [esp+0x28]
    W32(c.edx + 0x9F8u, 0x2u);  // 005765AA mov dword ptr [edx+0x9F8], 0x02
    c.ecx = R32(0x921E68u);  // 005765B4 mov ecx, [0x00921E68]
    Push(c, c.eax);  // 005765BA push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005765BB movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 005765C1 xorps xmm0, xmm0
    Push(c, c.ecx);  // 005765C4 push ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005765C5 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227FCu), 0x005765D1);  // 005765CB call [0x009227FC]
    Push(c, 0x3F800000u);  // 005765D1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005765DB);  // 005765D6 call 0x0011E4F0
    c.esi = R32(c.esp + 0x68u);  // 005765DB mov esi, [esp+0x68]
    Push(c, c.esi);  // 005765DF push esi
    CallAt(c, R32(0x92250Cu), 0x005765E6);  // 005765E0 call [0x0092250C]
    c.edx = R32(0x921E68u);  // 005765E6 mov edx, [0x00921E68]
    Push(c, c.esi);  // 005765EC push esi
    Push(c, c.edx);  // 005765ED push edx
    CallAt(c, R32(0x9224FCu), 0x005765F4);  // 005765EE call [0x009224FC]
    Push(c, 0x3D4CCCCDu);  // 005765F4 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x005765FE);  // 005765F9 call 0x0011E4F0
    c.eax = c.esp + 0x44u;  // 005765FE lea eax, [esp+0x44]
    Push(c, c.esi);  // 00576602 push esi
    Push(c, c.eax);  // 00576603 push eax
    CallAt(c, R32(0x922B20u), 0x0057660A);  // 00576604 call [0x00922B20]
    c.esp = c.esp + 0x2Cu;  // 0057660A add esp, 0x2C
    Push(c, 0x805B40u);  // 0057660D push 0x805B40
    c.ecx = c.esp + 0x14u;  // 00576612 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0057661B);  // 00576616 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 0057661B mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0x8E8u);  // 00576621 mov eax, [ecx+0x8E8]
    c.edi = 0u;  // 00576627 xor edi, edi
    Push(c, c.edi);  // 00576629 push edi
    Push(c, c.edi);  // 0057662A push edi
    Push(c, c.edi);  // 0057662B push edi
    c.edx = c.esp + 0x1Cu;  // 0057662C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00576630 push edx
    Push(c, c.eax);  // 00576631 push eax
    W32(c.esp + 0x60u, c.edi);  // 00576632 mov [esp+0x60], edi
    CallAt(c, R32(0x9221DCu), 0x0057663C);  // 00576636 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0057663C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0057663F lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00576643 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00576650);  // 0057664B call 0x0011D640
loc_00576650:
    c.eax = c.esp + 0x2Cu;  // 00576650 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 00576654 push esi
    Push(c, c.eax);  // 00576655 push eax
    CallAt(c, R32(0x922B20u), 0x0057665C);  // 00576656 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057665C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0057665E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00576661 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 00576664 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00576668 movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0057666E movss [esp+0x28], xmm0
    Push(c, c.ecx);  // 00576674 push ecx
    W32(c.esp + 0x24u, c.edx);  // 00576675 mov [esp+0x24], edx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00576679 movss xmm0, dword ptr [esp+0x24]
    c.edx = R32(c.esp + 0x2Cu);  // 0057667F mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00576683 movss [esp+0x30], xmm0
    W32(c.esp + 0x28u, c.eax);  // 00576689 mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0057668D movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00576693 subss xmm0, [0x0083EB20]
    c.eax = R32(c.esp + 0x30u);  // 0057669B mov eax, [esp+0x30]
    c.ecx = c.esp;  // 0057669F mov ecx, esp
    W32(c.ecx, c.edx);  // 005766A1 mov [ecx], edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005766A3 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 005766A9 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 005766AD mov [ecx+0x04], eax
    Push(c, c.esi);  // 005766B0 push esi
    W32(c.ecx + 0x8u, c.edx);  // 005766B1 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x005766BA);  // 005766B4 call [0x00922B24]
    Push(c, 0x3D4CCCCDu);  // 005766BA push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x005766C4);  // 005766BF call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 005766C4 add esp, 0x14
    if (c.edi == 0x16u) {  // 005766CA jnz 0x005766DB
        c.eax = R32(0x921E54u);  // 005766CC mov eax, [0x00921E54]
        W32(c.eax + 0x9F8u, 0x3u);  // 005766D1 mov dword ptr [eax+0x9F8], 0x03
    }
    c.edi = c.edi + 1u;  // 005766DB inc edi
    if (int32_t(c.edi) < int32_t(0x2Du)) goto loc_00576650;  // 005766DF jl 0x00576650
    c.ecx = R32(0x921E54u);  // 005766E5 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8E8u);  // 005766EB mov edx, [ecx+0x8E8]
    Push(c, c.edx);  // 005766F1 push edx
    CallAt(c, R32(0x92259Cu), 0x005766F8);  // 005766F2 call [0x0092259C]
    c.eax = R32(0x921E68u);  // 005766F8 mov eax, [0x00921E68]
    Push(c, c.eax);  // 005766FD push eax
    CallAt(c, R32(0x92250Cu), 0x00576704);  // 005766FE call [0x0092250C]
    c.ecx = R32(0x921E68u);  // 00576704 mov ecx, [0x00921E68]
    c.edx = R32(0x921E54u);  // 0057670A mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8E8u);  // 00576710 mov eax, [edx+0x8E8]
    Push(c, c.ecx);  // 00576716 push ecx
    Push(c, c.eax);  // 00576717 push eax
    CallAt(c, R32(0x92252Cu), 0x0057671E);  // 00576718 call [0x0092252C]
    c.ecx = R32(0x921E54u);  // 0057671E mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 00576724 mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 0057672A push edx
    Push(c, c.esi);  // 0057672B push esi
    CallAt(c, R32(0x9224FCu), 0x00576732);  // 0057672C call [0x009224FC]
    Push(c, c.esi);  // 00576732 push esi
    CallAt(c, R32(0x922568u), 0x00576739);  // 00576733 call [0x00922568]
    c.eax = R32(0x921E54u);  // 00576739 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 0057673E mov ecx, [eax+0x8E8]
    Push(c, c.ecx);  // 00576744 push ecx
    CallAt(c, R32(0x92250Cu), 0x0057674B);  // 00576745 call [0x0092250C]
    c.edx = c.esp + 0x4Cu;  // 0057674B lea edx, [esp+0x4C]
    Push(c, c.esi);  // 0057674F push esi
    Push(c, c.edx);  // 00576750 push edx
    CallAt(c, R32(0x922B20u), 0x00576757);  // 00576751 call [0x00922B20]
    c.edx = R32(c.eax);  // 00576757 mov edx, [eax]
    c.esp = c.esp + 0x1Cu;  // 00576759 add esp, 0x1C
    c.ecx = c.esp;  // 0057675C mov ecx, esp
    W32(c.ecx, c.edx);  // 0057675E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00576760 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00576763 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00576766 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00576769 mov [ecx+0x08], eax
    c.ecx = R32(0x921E54u);  // 0057676C mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8E8u);  // 00576772 mov edx, [ecx+0x8E8]
    Push(c, c.edx);  // 00576778 push edx
    CallAt(c, R32(0x922B24u), 0x0057677F);  // 00576779 call [0x00922B24]
    c.eax = R32(0x921E54u);  // 0057677F mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 00576784 mov ecx, [eax+0xA20]
    c.edx = R32(c.eax + 0x8E8u);  // 0057678A mov edx, [eax+0x8E8]
    Push(c, c.ecx);  // 00576790 push ecx
    Push(c, c.edx);  // 00576791 push edx
    CallAt(c, R32(0x9224FCu), 0x00576798);  // 00576792 call [0x009224FC]
    c.eax = R32(0x921E54u);  // 00576798 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 0057679D mov ecx, [eax+0x8E8]
    Push(c, c.ecx);  // 005767A3 push ecx
    CallAt(c, R32(0x922564u), 0x005767AA);  // 005767A4 call [0x00922564]
    c.edx = R32(0x921E54u);  // 005767AA mov edx, [0x00921E54]
    W32(c.edx + 0x9F8u, 0x3u);  // 005767B0 mov dword ptr [edx+0x9F8], 0x03
    c.eax = R32(0x921E68u);  // 005767BA mov eax, [0x00921E68]
    Push(c, c.eax);  // 005767BF push eax
    c.ecx = c.esp + 0x4Cu;  // 005767C0 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005767C4 push ecx
    CallAt(c, R32(0x922B20u), 0x005767CB);  // 005767C5 call [0x00922B20]
    c.edx = R32(0x921E68u);  // 005767CB mov edx, [0x00921E68]
    c.edi = R32(c.eax);  // 005767D1 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 005767D3 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005767D6 mov ebx, [eax+0x08]
    Push(c, c.edx);  // 005767D9 push edx
    CallAt(c, 0x0011DB20, 0x005767DF);  // 005767DA call 0x0011DB20
    c.esi = c.eax;  // 005767DF mov esi, eax
    c.esp = c.esp + 0x28u;  // 005767E1 add esp, 0x28
    if (c.esi == 0) {  // 005767E6 jnz 0x005767ED
        c.esi = 0x922E94u;  // 005767E8 mov esi, 0x922E94
    }
    Push(c, 0xD8F3B227u);  // 005767ED push 0xD8F3B227
    c.ecx = c.esi;  // 005767F2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005767F9);  // 005767F4 call 0x0011DB70
    if (c.eax != 0) goto loc_0057684E;  // 005767FB jnz 0x0057684E
    LoadSS(c, 0, R32(0x922EB8u));  // 005767FD movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 00576805 push 0x04
    Push(c, 0xCu);  // 00576807 push 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00576809 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0057680F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00576815 movss [esp+0x30], xmm0
    CallAt(c, 0x002FB3D0, 0x00576820);  // 0057681B call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00576820 add esp, 0x08
    if (c.eax != 0) {  // 00576825 jz 0x0057683F
        c.edx = R32(c.esp + 0x20u);  // 00576827 mov edx, [esp+0x20]
        c.ecx = c.eax;  // 0057682B mov ecx, eax
        W32(c.ecx, c.edx);  // 0057682D mov [ecx], edx
        c.edx = R32(c.esp + 0x24u);  // 0057682F mov edx, [esp+0x24]
        W32(c.ecx + 0x4u, c.edx);  // 00576833 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x28u);  // 00576836 mov edx, [esp+0x28]
        W32(c.ecx + 0x8u, c.edx);  // 0057683A mov [ecx+0x08], edx
        goto loc_00576841;  // 0057683D jmp 0x00576841
    }
    c.eax = 0u;  // 0057683F xor eax, eax
loc_00576841:
    Push(c, c.eax);  // 00576841 push eax
    Push(c, 0xD8F3B227u);  // 00576842 push 0xD8F3B227
    c.ecx = c.esi;  // 00576847 mov ecx, esi
    CallAt(c, 0x0011EA10, 0x0057684E);  // 00576849 call 0x0011EA10
loc_0057684E:
    c.eax = R32(c.eax);  // 0057684E mov eax, [eax]
    W32(c.eax, c.edi);  // 00576850 mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 00576852 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.ebx);  // 00576855 mov [eax+0x08], ebx
    c.ecx = R32(0x921E54u);  // 00576858 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8E8u);  // 0057685E mov edx, [ecx+0x8E8]
    Push(c, c.edx);  // 00576864 push edx
    c.eax = c.esp + 0x30u;  // 00576865 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00576869 push eax
    CallAt(c, R32(0x922BA0u), 0x00576870);  // 0057686A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00576870 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00576872 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00576875 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 00576878 mov [esp+0x1C], ecx
    c.ecx = R32(0x921E54u);  // 0057687C mov ecx, [0x00921E54]
    W32(c.esp + 0x20u, c.edx);  // 00576882 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8E8u);  // 00576886 mov edx, [ecx+0x8E8]
    W32(c.esp + 0x24u, c.eax);  // 0057688C mov [esp+0x24], eax
    Push(c, c.edx);  // 00576890 push edx
    c.eax = c.esp + 0x44u;  // 00576891 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00576895 push eax
    CallAt(c, R32(0x922BA0u), 0x0057689C);  // 00576896 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0057689C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0057689E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005768A1 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 005768A4 mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 005768A8 movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 005768AE mov [esp+0x34], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005768B2 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 005768B8 movss xmm0, dword ptr [0x0083EB60]
    c.edx = R32(c.esp + 0x30u);  // 005768C0 mov edx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 005768C4 add esp, 0x04
    W32(c.esp + 0x34u, c.eax);  // 005768C7 mov [esp+0x34], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005768CB movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 005768D1 movss xmm0, dword ptr [esp+0x28]
    c.eax = R32(c.esp + 0x30u);  // 005768D7 mov eax, [esp+0x30]
    c.ecx = c.esp;  // 005768DB mov ecx, esp
    W32(c.ecx, c.edx);  // 005768DD mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 005768DF mov [ecx+0x04], eax
    c.eax = R32(0x921E54u);  // 005768E2 mov eax, [0x00921E54]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005768E7 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 005768ED mov edx, [esp+0x34]
    W32(c.ecx + 0x8u, c.edx);  // 005768F1 mov [ecx+0x08], edx
    c.ecx = R32(c.eax + 0x8E8u);  // 005768F4 mov ecx, [eax+0x8E8]
    Push(c, c.ecx);  // 005768FA push ecx
    CallAt(c, R32(0x922BA4u), 0x00576901);  // 005768FB call [0x00922BA4]
    c.edx = R32(0x921E54u);  // 00576901 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8E8u);  // 00576907 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0057690D push 0x00
    Push(c, c.eax);  // 0057690F push eax
    CallAt(c, R32(0x922660u), 0x00576916);  // 00576910 call [0x00922660]
    c.ecx = R32(0x921E54u);  // 00576916 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8E8u);  // 0057691C mov edx, [ecx+0x8E8]
    Push(c, 0x0u);  // 00576922 push 0x00
    Push(c, c.edx);  // 00576924 push edx
    CallAt(c, R32(0x92265Cu), 0x0057692B);  // 00576925 call [0x0092265C]
    c.esp = c.esp + 0x20u;  // 0057692B add esp, 0x20
    c.edi = 0x5Au;  // 0057692E mov edi, 0x5A
    c.ebx = 0x148CE0u;  // 00576933 mov ebx, 0x148CE0
    goto loc_00576940;  // 00576938 jmp 0x00576940
loc_00576940:
    c.eax = R32(0x921E54u);  // 00576940 mov eax, [0x00921E54]
    Push(c, c.ecx);  // 00576945 push ecx
    c.ecx = R32(c.eax + 0x8E8u);  // 00576946 mov ecx, [eax+0x8E8]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0057694C cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 00576950 movss [esp], xmm0
    Push(c, c.ecx);  // 00576955 push ecx
    CallAt(c, R32(0x922668u), 0x0057695C);  // 00576956 call [0x00922668]
    Push(c, 0x0u);  // 0057695C push 0x00
    CallAt(c, 0x0011E540, 0x00576963);  // 0057695E call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00576963 add esp, 0x0C
    if (c.edi != 0x14u) goto loc_005769C8;  // 00576969 jnz 0x005769C8
    c.eax = R32(0x921E54u);  // 0057696B mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00576972 jz 0x00576979
        c.eax = c.eax + 0x4u;  // 00576974 add eax, 0x04
        goto loc_0057697B;  // 00576977 jmp 0x0057697B
    }
    c.eax = 0u;  // 00576979 xor eax, eax
loc_0057697B:
    LoadSS(c, 0, R32(0x83EB24u));  // 0057697B movss xmm0, dword ptr [0x0083EB24]
    c.esi = R32(c.eax);  // 00576983 mov esi, [eax]
    Push(c, 0x14u);  // 00576985 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00576987 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00576993);  // 0057698D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00576993 add esp, 0x04
    if (c.eax != 0) {  // 00576998 jz 0x005769B3
        c.edx = R32(c.esp + 0x10u);  // 0057699A mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 0057699E mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, c.ebx);  // 005769A4 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005769A7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 005769AA mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 005769AD mov byte ptr [eax+0x10], 0x00
        goto loc_005769B5;  // 005769B1 jmp 0x005769B5
    }
    c.eax = 0u;  // 005769B3 xor eax, eax
loc_005769B5:
    Push(c, 0x0u);  // 005769B5 push 0x00
    Push(c, c.eax);  // 005769B7 push eax
    Push(c, c.esi);  // 005769B8 push esi
    Push(c, 0x0u);  // 005769B9 push 0x00
    Push(c, 0x0u);  // 005769BB push 0x00
    Push(c, 0x0u);  // 005769BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005769C5);  // 005769BF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005769C5 add esp, 0x18
loc_005769C8:
    c.edi = c.edi - 1u;  // 005769C8 dec edi
    if (int32_t(c.edi) > 0) goto loc_00576940;  // 005769CB jnle 0x00576940
    c.eax = R32(0x921E54u);  // 005769D1 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 005769D6 mov ecx, [eax+0x8E8]
    Push(c, 0x42B40000u);  // 005769DC push 0x42B40000
    Push(c, c.ecx);  // 005769E1 push ecx
    CallAt(c, R32(0x922668u), 0x005769E8);  // 005769E2 call [0x00922668]
    c.edx = R32(0x921E54u);  // 005769E8 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8E8u);  // 005769EE mov eax, [edx+0x8E8]
    Push(c, 0x43340000u);  // 005769F4 push 0x43340000
    Push(c, c.eax);  // 005769F9 push eax
    CallAt(c, R32(0x922660u), 0x00576A00);  // 005769FA call [0x00922660]
    c.ecx = R32(0x921E54u);  // 00576A00 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8E8u);  // 00576A06 mov edx, [ecx+0x8E8]
    Push(c, 0x43340000u);  // 00576A0C push 0x43340000
    Push(c, c.edx);  // 00576A11 push edx
    CallAt(c, R32(0x92265Cu), 0x00576A18);  // 00576A12 call [0x0092265C]
    c.eax = R32(0x921E68u);  // 00576A18 mov eax, [0x00921E68]
    Push(c, 0x0u);  // 00576A1D push 0x00
    Push(c, c.eax);  // 00576A1F push eax
    CallAt(c, R32(0x922844u), 0x00576A26);  // 00576A20 call [0x00922844]
    c.esp = c.esp + 0x20u;  // 00576A26 add esp, 0x20
    c.esi = 0u;  // 00576A29 xor esi, esi
    goto loc_00576A30;  // 00576A2B jmp 0x00576A30
loc_00576A30:
    if (c.esi != 0x2u) {  // 00576A33 jz 0x00576A3A
        if (c.esi != 0x3u) goto loc_00576A41;  // 00576A38 jnz 0x00576A41
    }
    c.esi = 0x4u;  // 00576A3A mov esi, 0x04
    goto loc_00576A4B;  // 00576A3F jmp 0x00576A4B
loc_00576A41:
    if (c.esi != 0xAu) goto loc_00576A4B;  // 00576A44 jnz 0x00576A4B
    c.esi = 0xBu;  // 00576A46 mov esi, 0x0B
loc_00576A4B:
    c.edi = R32(0x921E54u);  // 00576A4B mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 00576A51 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 00576A57 add edi, 0xAE0
    if (c.esi >= c.eax) {  // 00576A5F jb 0x00576A70
        c.edx = c.esi + 0x4u;  // 00576A61 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00576A64 push edx
        c.eax = c.esi + 0x1u;  // 00576A65 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00576A68 push eax
        c.ecx = c.edi;  // 00576A69 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00576A70);  // 00576A6B call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 00576A70 mov ecx, [edi]
    c.edx = R32(c.ecx + c.esi * 4);  // 00576A72 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 00576A75 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 00576A78 push edx
    CallAt(c, R32(0x922568u), 0x00576A7F);  // 00576A79 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 00576A7F add esp, 0x04
    c.esi = c.esi + 1u;  // 00576A82 inc esi
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_00576A30;  // 00576A86 jl 0x00576A30
    c.eax = R32(0x921E54u);  // 00576A88 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00576A8F jz 0x00576A96
        c.eax = c.eax + 0x4u;  // 00576A91 add eax, 0x04
        goto loc_00576A98;  // 00576A94 jmp 0x00576A98
    }
    c.eax = 0u;  // 00576A96 xor eax, eax
loc_00576A98:
    c.eax = R32(c.eax);  // 00576A98 mov eax, [eax]
    Push(c, 0xBDC1533u);  // 00576A9A push 0xBDC1533
    Push(c, c.eax);  // 00576A9F push eax
    CallAt(c, R32(0x9221A4u), 0x00576AA6);  // 00576AA0 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00576AA6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00576AAB add esp, 0x08
    if (c.eax != 0) {  // 00576AB0 jz 0x00576AB7
        c.eax = c.eax + 0x4u;  // 00576AB2 add eax, 0x04
        goto loc_00576AB9;  // 00576AB5 jmp 0x00576AB9
    }
    c.eax = 0u;  // 00576AB7 xor eax, eax
loc_00576AB9:
    c.ecx = R32(c.eax);  // 00576AB9 mov ecx, [eax]
    Push(c, 0x4BEBC305u);  // 00576ABB push 0x4BEBC305
    Push(c, c.ecx);  // 00576AC0 push ecx
    CallAt(c, R32(0x9221A4u), 0x00576AC7);  // 00576AC1 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00576AC7 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00576ACC add esp, 0x08
    if (c.eax != 0) {  // 00576AD1 jz 0x00576AD8
        c.eax = c.eax + 0x4u;  // 00576AD3 add eax, 0x04
        goto loc_00576ADA;  // 00576AD6 jmp 0x00576ADA
    }
    c.eax = 0u;  // 00576AD8 xor eax, eax
loc_00576ADA:
    c.esi = R32(c.eax);  // 00576ADA mov esi, [eax]
    Push(c, 0xCu);  // 00576ADC push 0x0C
    CallAt(c, R32(0x922928u), 0x00576AE4);  // 00576ADE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00576AE4 add esp, 0x04
    if (c.eax != 0) {  // 00576AE9 jz 0x00576AFD
        W32(c.eax, 0x7F5BA0u);  // 00576AEB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567E50u);  // 00576AF1 mov dword ptr [eax+0x04], 0x567E50
        W32(c.eax + 0x8u, c.esi);  // 00576AF8 mov [eax+0x08], esi
        goto loc_00576AFF;  // 00576AFB jmp 0x00576AFF
    }
    c.eax = 0u;  // 00576AFD xor eax, eax
loc_00576AFF:
    Push(c, 0x0u);  // 00576AFF push 0x00
    Push(c, c.eax);  // 00576B01 push eax
    Push(c, c.esi);  // 00576B02 push esi
    Push(c, 0x0u);  // 00576B03 push 0x00
    Push(c, 0x0u);  // 00576B05 push 0x00
    Push(c, 0x0u);  // 00576B07 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00576B0F);  // 00576B09 call [0x0092216C]
    c.ecx = R32(c.esp + 0x5Cu);  // 00576B0F mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 00576B13 add esp, 0x18
    c.edi = Pop(c);  // 00576B16 pop edi
    c.esi = Pop(c);  // 00576B17 pop esi
    c.ebp = Pop(c);  // 00576B18 pop ebp
    W32(c.fs_base, c.ecx);  // 00576B19 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00576B20 pop ebx
    c.esp = c.esp + 0x40u;  // 00576B21 add esp, 0x40
    return Ret(c);  // 00576B24 ret
}

// BroLvl_liberator_WaitTillLoop_57BDB0 (0057BDB0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, Scr_AddThreadImport, Scr_WaitTill, BroLvl_libeator_EntFlagE6A020C4, ScrField_E6A020C4_LIBEATOR, KeyTable_Set, DynArray_Resize, ScriptKeyTable_GetArray, BroLvl_libeator_EndOn_ScrIface_Jump9E8_5703B0, Scr_Wait, Scr_StartThread_ent_ent_PROLOGUE; the script interface's 0x922188, 0x9228A4, 0x922890, 0x92222C, 0x922214, 0x922590, 0x922580, 0x922230; a loop
void BroLvl_liberator_WaitTillLoop_57BDB0(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 0057BDB0 sub esp, 0x10
    Push(c, c.ebx);  // 0057BDB3 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0057BDB4 mov ebx, [esp+0x1C]
    Push(c, c.ebp);  // 0057BDB8 push ebp
    Push(c, c.esi);  // 0057BDB9 push esi
    Push(c, c.edi);  // 0057BDBA push edi
    Push(c, 0x6730AE8u);  // 0057BDBB push 0x6730AE8
    Push(c, c.ebx);  // 0057BDC0 push ebx
    CallAt(c, R32(0x922188u), 0x0057BDC7);  // 0057BDC1 call [0x00922188]
    Push(c, 0xB6A4530u);  // 0057BDC7 push 0xB6A4530
    Push(c, c.ebx);  // 0057BDCC push ebx
    CallAt(c, R32(0x922188u), 0x0057BDD3);  // 0057BDCD call [0x00922188]
    Push(c, 0xE6F61FF2u);  // 0057BDD3 push 0xE6F61FF2
    Push(c, c.ebx);  // 0057BDD8 push ebx
    CallAt(c, R32(0x922188u), 0x0057BDDF);  // 0057BDD9 call [0x00922188]
    Push(c, c.ebx);  // 0057BDDF push ebx
    CallAt(c, 0x0011DB20, 0x0057BDE5);  // 0057BDE0 call 0x0011DB20
    c.esi = c.eax;  // 0057BDE5 mov esi, eax
    c.edi = 0u;  // 0057BDE7 xor edi, edi
    c.esp = c.esp + 0x1Cu;  // 0057BDE9 add esp, 0x1C
    if (c.esi == c.edi) {  // 0057BDEE jnz 0x0057BDF5
        c.esi = 0x922E94u;  // 0057BDF0 mov esi, 0x922E94
    }
    Push(c, 0xAF656855u);  // 0057BDF5 push 0xAF656855
    c.ecx = c.esi;  // 0057BDFA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057BE01);  // 0057BDFC call 0x0011DB70
    if (c.eax == c.edi) {  // 0057BE03 jnz 0x0057BE1A
        c.eax = c.esp + 0x18u;  // 0057BE05 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0057BE09 push eax
        Push(c, 0xAF656855u);  // 0057BE0A push 0xAF656855
        c.ecx = c.esi;  // 0057BE0F mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0057BE11 mov [esp+0x20], edi
        CallAt(c, 0x00458E10, 0x0057BE1A);  // 0057BE15 call 0x00458E10
    }
    c.ebp = R32(c.eax);  // 0057BE1A mov ebp, [eax]
    c.ecx = R32(0x921E54u);  // 0057BE1C mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB68u)));  // 0057BE22 mov al, byte ptr [ecx+0xB68]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x18u, c.ebp);  // 0057BE2A mov [esp+0x18], ebp
    W32(c.esp + 0x14u, c.edi);  // 0057BE2E mov [esp+0x14], edi
    if (ua != 0) {  // 0057BE32 jz 0x0057BE4E
        Push(c, c.ecx);  // 0057BE34 push ecx
        c.eax = c.esp;  // 0057BE35 mov eax, esp
        Push(c, 0x567110u);  // 0057BE37 push 0x567110
        Push(c, 0x0u);  // 0057BE3C push 0x00
        Push(c, 0x0u);  // 0057BE3E push 0x00
        Push(c, 0x0u);  // 0057BE40 push 0x00
        Push(c, 0x0u);  // 0057BE42 push 0x00
        W32(c.eax, c.ebp);  // 0057BE44 mov [eax], ebp
        CallAt(c, 0x0011A910, 0x0057BE4B);  // 0057BE46 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0057BE4B add esp, 0x18
    }
    c.eax = 0x3357ACA3u;  // 0057BE4E mov eax, 0x3357ACA3
    Push(c, c.eax);  // 0057BE53 push eax
    Push(c, c.ecx);  // 0057BE54 push ecx
    c.eax = c.esp;  // 0057BE55 mov eax, esp
    W32(c.eax, c.ebx);  // 0057BE57 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0057BE5E);  // 0057BE59 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0057BE5E add esp, 0x04
    c.eax = c.esp;  // 0057BE61 mov eax, esp
    c.esi = c.esp + 0x17u;  // 0057BE63 lea esi, [esp+0x17]
    W32(c.eax, c.ebx);  // 0057BE67 mov [eax], ebx
    CallAt(c, 0x0056B250, 0x0057BE6E);  // 0057BE69 call 0x0056B250
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057BE6E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057BE70 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0057BE75 jz 0x0057BE8A
        Push(c, c.ecx);  // 0057BE77 push ecx
        c.eax = c.esp;  // 0057BE78 mov eax, esp
        W32(c.eax, c.ebx);  // 0057BE7A mov [eax], ebx
        CallAt(c, 0x0056B200, 0x0057BE81);  // 0057BE7C call 0x0056B200
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057BE81 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 0057BE83 add esp, 0x04
        if ((c.ecx & 0xFF) != 0) goto loc_0057BEED;  // 0057BE88 jnz 0x0057BEED
    }
    Push(c, c.ebx);  // 0057BE8A push ebx
    CallAt(c, R32(0x9228A4u), 0x0057BE91);  // 0057BE8B call [0x009228A4]
    { uint32_t ea = (uint32_t)(0x83F278u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057BE91 fmul [0x0083F278]
    Push(c, 0x447A0000u);  // 0057BE97 push 0x447A0000
    FstpF(c, c.esp + 0x24u);  // 0057BE9C fstp [esp+0x24]
    c.edx = R32(c.esp + 0x24u);  // 0057BEA0 mov edx, [esp+0x24]
    Push(c, c.edx);  // 0057BEA4 push edx
    Push(c, c.ebx);  // 0057BEA5 push ebx
    CallAt(c, R32(0x922890u), 0x0057BEAC);  // 0057BEA6 call [0x00922890]
    Push(c, c.ebx);  // 0057BEAC push ebx
    CallAt(c, 0x0011DB20, 0x0057BEB2);  // 0057BEAD call 0x0011DB20
    c.esi = c.eax;  // 0057BEB2 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0057BEB4 add esp, 0x14
    if (c.esi == 0) {  // 0057BEB9 jnz 0x0057BEC0
        c.esi = 0x922E94u;  // 0057BEBB mov esi, 0x922E94
    }
    Push(c, 0xE6A020C4u);  // 0057BEC0 push 0xE6A020C4
    c.ecx = c.esi;  // 0057BEC5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057BECC);  // 0057BEC7 call 0x0011DB70
    if (c.eax == 0) {  // 0057BECE jnz 0x0057BEEA
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0057BED0 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 0057BED5 mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 0057BED9 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0057BEDD push ecx
        Push(c, 0xE6A020C4u);  // 0057BEDE push 0xE6A020C4
        c.ecx = c.esi;  // 0057BEE3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057BEEA);  // 0057BEE5 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0057BEEA mov byte ptr [eax], 0x01
loc_0057BEED:
    Push(c, c.ebx);  // 0057BEED push ebx
    CallAt(c, 0x0011DB20, 0x0057BEF3);  // 0057BEEE call 0x0011DB20
    c.esi = c.eax;  // 0057BEF3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057BEF5 add esp, 0x04
    if (c.esi == 0) {  // 0057BEFA jnz 0x0057BF01
        c.esi = 0x922E94u;  // 0057BEFC mov esi, 0x922E94
    }
    Push(c, 0x49AA371Au);  // 0057BF01 push 0x49AA371A
    c.ecx = c.esi;  // 0057BF06 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057BF0D);  // 0057BF08 call 0x0011DB70
    if (c.eax == 0) {  // 0057BF0F jnz 0x0057BF26
        c.edx = c.esp + 0x1Cu;  // 0057BF11 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0057BF15 push edx
        Push(c, 0x49AA371Au);  // 0057BF16 push 0x49AA371A
        c.ecx = c.esi;  // 0057BF1B mov ecx, esi
        W32(c.esp + 0x24u, c.eax);  // 0057BF1D mov [esp+0x24], eax
        CallAt(c, 0x00458E10, 0x0057BF26);  // 0057BF21 call 0x00458E10
    }
    c.eax = R32(c.eax);  // 0057BF26 mov eax, [eax]
    if (c.eax == R32(0x921E68u)) {  // 0057BF2E jnz 0x0057BF70
        Push(c, 0x5u);  // 0057BF30 push 0x05
        CallAt(c, R32(0x92222Cu), 0x0057BF38);  // 0057BF32 call [0x0092222C]
        c.edi = R32(0x921E54u);  // 0057BF38 mov edi, [0x00921E54]
        c.edi = c.edi + 0xDC8u;  // 0057BF3E add edi, 0xDC8
        c.esi = c.eax;  // 0057BF44 mov esi, eax
        c.eax = R32(c.edi + 0x8u);  // 0057BF46 mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0057BF49 add esp, 0x04
        if (c.esi >= c.eax) {  // 0057BF4E jb 0x0057BF5F
            c.ecx = c.esi + 0x4u;  // 0057BF50 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0057BF53 push ecx
            c.edx = c.esi + 0x1u;  // 0057BF54 lea edx, [esi+0x01]
            Push(c, c.edx);  // 0057BF57 push edx
            c.ecx = c.edi;  // 0057BF58 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0057BF5F);  // 0057BF5A call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0057BF5F mov eax, [edi]
        c.ecx = R32(c.eax + c.esi * 4);  // 0057BF61 mov ecx, [eax+esi*4]
        c.esi = c.eax + c.esi * 4;  // 0057BF64 lea esi, [eax+esi*4]
        W32(c.esp + 0x14u, c.ecx);  // 0057BF67 mov [esp+0x14], ecx
        goto loc_0057C0D4;  // 0057BF6B jmp 0x0057C0D4
    }
    Push(c, 0x0u);  // 0057BF70 push 0x00
    CallAt(c, R32(0x922214u), 0x0057BF78);  // 0057BF72 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057BF78 add esp, 0x04
    if (c.eax != 0) goto loc_0057C0D8;  // 0057BF7D jnz 0x0057C0D8
loc_0057BF83:
    Push(c, 0x5u);  // 0057BF83 push 0x05
    CallAt(c, R32(0x92222Cu), 0x0057BF8B);  // 0057BF85 call [0x0092222C]
    c.edi = R32(0x921E54u);  // 0057BF8B mov edi, [0x00921E54]
    c.edi = c.edi + 0xAE0u;  // 0057BF91 add edi, 0xAE0
    c.esi = c.eax;  // 0057BF97 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 0057BF99 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0057BF9C add esp, 0x04
    if (c.esi >= c.eax) {  // 0057BFA1 jb 0x0057BFB2
        c.edx = c.esi + 0x4u;  // 0057BFA3 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0057BFA6 push edx
        c.eax = c.esi + 0x1u;  // 0057BFA7 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0057BFAA push eax
        c.ecx = c.edi;  // 0057BFAB mov ecx, edi
        CallAt(c, 0x00015A90, 0x0057BFB2);  // 0057BFAD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0057BFB2 mov eax, [edi]
    c.ebp = c.esi * 4;  // 0057BFB4 lea ebp, [esi*4]
    c.ecx = R32(c.eax + c.ebp * 1);  // 0057BFBB mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0057BFBE add eax, ebp
    Push(c, c.ecx);  // 0057BFC0 push ecx
    CallAt(c, R32(0x922214u), 0x0057BFC7);  // 0057BFC1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057BFC7 add esp, 0x04
    if (c.eax == 0) goto loc_0057C0BA;  // 0057BFCC jz 0x0057C0BA
    c.edi = R32(0x921E54u);  // 0057BFD2 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 0057BFD8 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 0057BFDE add edi, 0xAE0
    if (c.esi >= c.eax) {  // 0057BFE6 jb 0x0057BFF7
        c.edx = c.esi + 0x4u;  // 0057BFE8 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0057BFEB push edx
        c.eax = c.esi + 0x1u;  // 0057BFEC lea eax, [esi+0x01]
        Push(c, c.eax);  // 0057BFEF push eax
        c.ecx = c.edi;  // 0057BFF0 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0057BFF7);  // 0057BFF2 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0057BFF7 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 0057BFF9 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0057BFFC add eax, ebp
    Push(c, c.ecx);  // 0057BFFE push ecx
    CallAt(c, 0x0011DB20, 0x0057C004);  // 0057BFFF call 0x0011DB20
    c.edi = c.eax;  // 0057C004 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0057C006 add esp, 0x04
    if (c.edi == 0) {  // 0057C00B jnz 0x0057C012
        c.edi = 0x922E94u;  // 0057C00D mov edi, 0x922E94
    }
    Push(c, 0xE6F61FF2u);  // 0057C012 push 0xE6F61FF2
    c.ecx = c.edi;  // 0057C017 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0057C01E);  // 0057C019 call 0x0011DB70
    if (c.eax == 0) {  // 0057C020 jnz 0x0057C03D
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0057C022 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 0057C028 mov byte ptr [esp+0x1C], dl
        c.eax = R32(c.esp + 0x1Cu);  // 0057C02C mov eax, [esp+0x1C]
        Push(c, c.eax);  // 0057C030 push eax
        Push(c, 0xE6F61FF2u);  // 0057C031 push 0xE6F61FF2
        c.ecx = c.edi;  // 0057C036 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0057C03D);  // 0057C038 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0057C0BA;  // 0057C040 jnz 0x0057C0BA
    Push(c, 0x4u);  // 0057C042 push 0x04
    CallAt(c, R32(0x92222Cu), 0x0057C04A);  // 0057C044 call [0x0092222C]
    c.edi = R32(0x921E54u);  // 0057C04A mov edi, [0x00921E54]
    c.edi = c.edi + 0xAE0u;  // 0057C050 add edi, 0xAE0
    c.ebx = c.eax;  // 0057C056 mov ebx, eax
    c.eax = R32(c.edi + 0x8u);  // 0057C058 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0057C05B add esp, 0x04
    if (c.esi >= c.eax) {  // 0057C060 jb 0x0057C06F
        c.ecx = c.esi + 0x4u;  // 0057C062 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0057C065 push ecx
        c.esi = c.esi + 1u;  // 0057C066 inc esi
        Push(c, c.esi);  // 0057C067 push esi
        c.ecx = c.edi;  // 0057C068 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0057C06F);  // 0057C06A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0057C06F mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 0057C071 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0057C074 add eax, ebp
    Push(c, c.edx);  // 0057C076 push edx
    CallAt(c, 0x0011DB20, 0x0057C07C);  // 0057C077 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0057C07C add esp, 0x04
    if (c.eax == 0) {  // 0057C081 jnz 0x0057C088
        c.eax = 0x922E94u;  // 0057C083 mov eax, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 0057C088 push 0xF9364BE7
    c.ecx = c.eax;  // 0057C08D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0057C094);  // 0057C08F call 0x0045CD50
    c.esi = c.eax;  // 0057C094 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0057C099 jb 0x0057C0AA
        c.ecx = c.ebx + 0x4u;  // 0057C09B lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 0057C09E push ecx
        c.edx = c.ebx + 0x1u;  // 0057C09F lea edx, [ebx+0x01]
        Push(c, c.edx);  // 0057C0A2 push edx
        c.ecx = c.esi;  // 0057C0A3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057C0AA);  // 0057C0A5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057C0AA mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 4);  // 0057C0AC mov ecx, [eax+ebx*4]
    c.eax = c.eax + c.ebx * 4;  // 0057C0AF lea eax, [eax+ebx*4]
    c.ebx = R32(c.esp + 0x28u);  // 0057C0B2 mov ebx, [esp+0x28]
    W32(c.esp + 0x14u, c.ecx);  // 0057C0B6 mov [esp+0x14], ecx
loc_0057C0BA:
    c.edx = R32(c.esp + 0x14u);  // 0057C0BA mov edx, [esp+0x14]
    Push(c, c.edx);  // 0057C0BE push edx
    CallAt(c, R32(0x922214u), 0x0057C0C5);  // 0057C0BF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057C0C5 add esp, 0x04
    if (c.eax == 0) goto loc_0057BF83;  // 0057C0CA jz 0x0057BF83
    c.ebp = R32(c.esp + 0x18u);  // 0057C0D0 mov ebp, [esp+0x18]
loc_0057C0D4:
    c.edi = R32(c.esp + 0x14u);  // 0057C0D4 mov edi, [esp+0x14]
loc_0057C0D8:
    c.eax = R32(0x921E54u);  // 0057C0D8 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 0057C0DD mov cl, byte ptr [eax+0xB68]
    if ((c.ecx & 0xFF) != 0) {  // 0057C0E5 jz 0x0057C0F6
        Push(c, c.ecx);  // 0057C0E7 push ecx
        c.eax = c.esp;  // 0057C0E8 mov eax, esp
        W32(c.eax, c.edi);  // 0057C0EA mov [eax], edi
        Push(c, c.ecx);  // 0057C0EC push ecx
        c.eax = c.esp;  // 0057C0ED mov eax, esp
        W32(c.eax, c.ebx);  // 0057C0EF mov [eax], ebx
        CallAt(c, 0x005703B0, 0x0057C0F6);  // 0057C0F1 call 0x005703B0
    }
    Push(c, c.edi);  // 0057C0F6 push edi
    Push(c, c.ebp);  // 0057C0F7 push ebp
    CallAt(c, R32(0x922590u), 0x0057C0FE);  // 0057C0F8 call [0x00922590]
    Push(c, c.edi);  // 0057C0FE push edi
    CallAt(c, R32(0x922214u), 0x0057C105);  // 0057C0FF call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0057C105 add esp, 0x0C
    if (c.eax == 0) goto loc_0057C1B4;  // 0057C10A jz 0x0057C1B4
loc_0057C110:
    Push(c, 0x14u);  // 0057C110 push 0x14
    CallAt(c, R32(0x92222Cu), 0x0057C118);  // 0057C112 call [0x0092222C]
    c.ebp = c.eax;  // 0057C118 mov ebp, eax
    c.ebp = c.ebp + 0x3u;  // 0057C11A add ebp, 0x03
    c.eax = 0u;  // 0057C11D xor eax, eax
    c.esp = c.esp + 0x4u;  // 0057C11F add esp, 0x04
    c.ebx = 0u;  // 0057C122 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 0057C126 setnle al
    if (c.eax == 0) goto loc_0057C19E;  // 0057C12B jz 0x0057C19E
    c.ecx = c.ecx;  // 0057C12D lea ecx, [ecx]
loc_0057C130:
    Push(c, 0x14u);  // 0057C130 push 0x14
    CallAt(c, R32(0x92222Cu), 0x0057C138);  // 0057C132 call [0x0092222C]
    c.esi = c.eax;  // 0057C138 mov esi, eax
    c.esi = c.esi + 0x5u;  // 0057C13A add esi, 0x05
    c.eax = 0u;  // 0057C13D xor eax, eax
    c.esp = c.esp + 0x4u;  // 0057C13F add esp, 0x04
    c.edi = 0u;  // 0057C142 xor edi, edi
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0057C146 setnle al
    if (c.eax == 0) goto loc_0057C176;  // 0057C14B jz 0x0057C176
    c.ecx = c.ecx;  // 0057C14D lea ecx, [ecx]
loc_0057C150:
    c.ecx = R32(c.esp + 0x18u);  // 0057C150 mov ecx, [esp+0x18]
    Push(c, 0x0u);  // 0057C154 push 0x00
    Push(c, c.ecx);  // 0057C156 push ecx
    CallAt(c, R32(0x922580u), 0x0057C15D);  // 0057C157 call [0x00922580]
    Push(c, 0x3E19999Au);  // 0057C15D push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x0057C167);  // 0057C162 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0057C167 add esp, 0x0C
    c.edi = c.edi + 1u;  // 0057C16A inc edi
    c.eax = 0u;  // 0057C16B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.esi)) ? 1u : 0u);  // 0057C16F setl al
    if (c.eax != 0) goto loc_0057C150;  // 0057C174 jnz 0x0057C150
loc_0057C176:
    Push(c, 0x3F800000u);  // 0057C176 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0057C181);  // 0057C17B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057C181 fadd [0x0083EC24]
    FstpF(c, c.esp);  // 0057C187 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0057C18F);  // 0057C18A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0057C18F add esp, 0x04
    c.ebx = c.ebx + 1u;  // 0057C192 inc ebx
    c.eax = 0u;  // 0057C193 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.ebp)) ? 1u : 0u);  // 0057C197 setl al
    if (c.eax != 0) goto loc_0057C130;  // 0057C19C jnz 0x0057C130
loc_0057C19E:
    c.edx = R32(c.esp + 0x14u);  // 0057C19E mov edx, [esp+0x14]
    Push(c, c.edx);  // 0057C1A2 push edx
    CallAt(c, R32(0x922214u), 0x0057C1A9);  // 0057C1A3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057C1A9 add esp, 0x04
    if (c.eax != 0) goto loc_0057C110;  // 0057C1AE jnz 0x0057C110
loc_0057C1B4:
    c.eax = R32(0x921E54u);  // 0057C1B4 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057C1BB jz 0x0057C1C2
        c.eax = c.eax + 0x4u;  // 0057C1BD add eax, 0x04
        goto loc_0057C1C4;  // 0057C1C0 jmp 0x0057C1C4
    }
    c.eax = 0u;  // 0057C1C2 xor eax, eax
loc_0057C1C4:
    c.edx = R32(c.eax);  // 0057C1C4 mov edx, [eax]
    c.ecx = c.esp + 0x28u;  // 0057C1C6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0057C1CA push ecx
    Push(c, c.ecx);  // 0057C1CB push ecx
    c.ecx = c.esp;  // 0057C1CC mov ecx, esp
    Push(c, 0x57BDB0u);  // 0057C1CE push 0x57BDB0
    Push(c, 0x0u);  // 0057C1D3 push 0x00
    Push(c, 0x0u);  // 0057C1D5 push 0x00
    Push(c, 0x0u);  // 0057C1D7 push 0x00
    Push(c, 0x0u);  // 0057C1D9 push 0x00
    W32(c.ecx, c.edx);  // 0057C1DB mov [ecx], edx
    CallAt(c, 0x0045A6D0, 0x0057C1E2);  // 0057C1DD call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0057C1E2 add esp, 0x1C
    c.edi = Pop(c);  // 0057C1E5 pop edi
    c.esi = Pop(c);  // 0057C1E6 pop esi
    c.ebp = Pop(c);  // 0057C1E7 pop ebp
    c.ebx = Pop(c);  // 0057C1E8 pop ebx
    c.esp = c.esp + 0x10u;  // 0057C1E9 add esp, 0x10
    return Ret(c);  // 0057C1EC ret
}

// BroLvl_liberator_RunOn_590A40 (00590A40): calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_prologue_KeyTable_SetFromPtr, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, ScrField_Default_EF6522F9, ScrField_Default_EEAD8089, ScrField_49AA371A_LIBEATOR, ScrField_hefb05f93_LIBEATOR_56B940, ScrField_7827B39E_LIBEATOR, BroLvl_liberator_RandomKeyThread, ScrField_890B89DE_LIBEATOR, BroLvl_liberator_FighterFireTrail, BroLvl_liberator_FighterSmokeTrail, ScrField_9EAB50E1_LIBEATOR, BroLvl_prologue_DynArrayString_At, Scr_AddThreadImport; the script interface's 0x922188, 0x92255C, 0x9221A4, 0x922C30, 0x922548
void BroLvl_liberator_RunOn_590A40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00590A40 sub esp, 0x10
    c.eax = R32(0x922EC0u);  // 00590A43 mov eax, [0x00922EC0]
    Push(c, c.ebx);  // 00590A48 push ebx
    Push(c, c.ebp);  // 00590A49 push ebp
    Push(c, c.esi);  // 00590A4A push esi
    c.esi = R32(c.esp + 0x20u);  // 00590A4B mov esi, [esp+0x20]
    Push(c, c.edi);  // 00590A4F push edi
    c.ebx = 0u;  // 00590A50 xor ebx, ebx
    Push(c, c.esi);  // 00590A52 push esi
    W32(c.esp + 0x18u, c.eax);  // 00590A53 mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.ebx);  // 00590A57 mov [esp+0x14], ebx
    CallAt(c, 0x0011DB20, 0x00590A60);  // 00590A5B call 0x0011DB20
    c.edi = c.eax;  // 00590A60 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00590A62 add esp, 0x04
    if (c.edi == c.ebx) {  // 00590A67 jnz 0x00590A6E
        c.edi = 0x922E94u;  // 00590A69 mov edi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 00590A6E push 0x890B89DE
    c.ecx = c.edi;  // 00590A73 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00590A7A);  // 00590A75 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00590A7C jnz 0x00590A90
        c.eax = R32(0x922EC0u);  // 00590A7E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00590A83 push eax
        Push(c, 0x890B89DEu);  // 00590A84 push 0x890B89DE
        c.ecx = c.edi;  // 00590A89 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00590A90);  // 00590A8B call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 00590A90 mov ecx, [eax]
    Push(c, c.esi);  // 00590A92 push esi
    W32(c.esp + 0x20u, c.ecx);  // 00590A93 mov [esp+0x20], ecx
    CallAt(c, 0x0011DB20, 0x00590A9C);  // 00590A97 call 0x0011DB20
    c.edi = c.eax;  // 00590A9C mov edi, eax
    c.esp = c.esp + 0x4u;  // 00590A9E add esp, 0x04
    if (c.edi == c.ebx) {  // 00590AA3 jnz 0x00590AAA
        c.edi = 0x922E94u;  // 00590AA5 mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 00590AAA push 0xA6289AC2
    c.ecx = c.edi;  // 00590AAF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00590AB6);  // 00590AB1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00590AB8 jnz 0x00590ACF
        c.edx = c.esp + 0x24u;  // 00590ABA lea edx, [esp+0x24]
        Push(c, c.edx);  // 00590ABE push edx
        Push(c, 0xA6289AC2u);  // 00590ABF push 0xA6289AC2
        c.ecx = c.edi;  // 00590AC4 mov ecx, edi
        W32(c.esp + 0x2Cu, c.ebx);  // 00590AC6 mov [esp+0x2C], ebx
        CallAt(c, 0x00458E10, 0x00590ACF);  // 00590ACA call 0x00458E10
    }
    c.edi = R32(c.eax);  // 00590ACF mov edi, [eax]
    Push(c, 0x6730AE8u);  // 00590AD1 push 0x6730AE8
    Push(c, c.esi);  // 00590AD6 push esi
    CallAt(c, R32(0x922188u), 0x00590ADD);  // 00590AD7 call [0x00922188]
    Push(c, 0xE6F61FF2u);  // 00590ADD push 0xE6F61FF2
    Push(c, c.edi);  // 00590AE2 push edi
    CallAt(c, R32(0x922188u), 0x00590AE9);  // 00590AE3 call [0x00922188]
    Push(c, 0xE6F61FF2u);  // 00590AE9 push 0xE6F61FF2
    Push(c, c.esi);  // 00590AEE push esi
    CallAt(c, R32(0x922188u), 0x00590AF5);  // 00590AEF call [0x00922188]
    Push(c, c.edi);  // 00590AF5 push edi
    CallAt(c, 0x0011DB20, 0x00590AFB);  // 00590AF6 call 0x0011DB20
    c.ebp = c.eax;  // 00590AFB mov ebp, eax
    c.esp = c.esp + 0x1Cu;  // 00590AFD add esp, 0x1C
    if (c.ebp == c.ebx) {  // 00590B02 jnz 0x00590B09
        c.ebp = 0x922E94u;  // 00590B04 mov ebp, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 00590B09 push 0x7827B39E
    c.ecx = c.ebp;  // 00590B0E mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00590B15);  // 00590B10 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00590B17 jnz 0x00590B33
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00590B19 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x24u, uint8_t((c.eax & 0xFF)));  // 00590B1E mov byte ptr [esp+0x24], al
        c.ecx = R32(c.esp + 0x24u);  // 00590B22 mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 00590B26 push ecx
        Push(c, 0x7827B39Eu);  // 00590B27 push 0x7827B39E
        c.ecx = c.ebp;  // 00590B2C mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00590B33);  // 00590B2E call 0x0011EA10
    }
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00590B33 mov al, byte ptr [eax]
    if ((c.eax & 0xFF) != 0) {  // 00590B37 jz 0x00590B3C
        Push(c, c.ebx);  // 00590B39 push ebx
        goto loc_00590B3E;  // 00590B3A jmp 0x00590B3E
    }
    Push(c, 0x1u);  // 00590B3C push 0x01
loc_00590B3E:
    Push(c, c.esi);  // 00590B3E push esi
    CallAt(c, R32(0x92255Cu), 0x00590B45);  // 00590B3F call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 00590B45 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 00590B48 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00590B4C push edx
    c.ecx = c.esp + 0x18u;  // 00590B4D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00590B51 push ecx
    c.eax = 0xCE270885u;  // 00590B52 mov eax, 0xCE270885
    Push(c, c.eax);  // 00590B57 push eax
    Push(c, c.ecx);  // 00590B58 push ecx
    c.eax = c.esp;  // 00590B59 mov eax, esp
    W32(c.eax, c.esi);  // 00590B5B mov [eax], esi
    CallAt(c, 0x0045CF40, 0x00590B62);  // 00590B5D call 0x0045CF40
    c.esp = c.esp + 0xCu;  // 00590B62 add esp, 0x0C
    c.eax = c.esp;  // 00590B65 mov eax, esp
    W32(c.eax, c.edi);  // 00590B67 mov [eax], edi
    CallAt(c, 0x0012E160, 0x00590B6E);  // 00590B69 call 0x0012E160
    c.eax = R32(c.eax);  // 00590B6E mov eax, [eax]
    c.ebp = R32(c.esp + 0x14u);  // 00590B70 mov ebp, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00590B74 add esp, 0x04
    if (c.ebp == c.eax) goto loc_00590E90;  // 00590B79 jz 0x00590E90
    Push(c, c.ecx);  // 00590B7F push ecx
    c.eax = c.esp;  // 00590B80 mov eax, esp
    W32(c.eax, c.edi);  // 00590B82 mov [eax], edi
    CallAt(c, 0x0012ED10, 0x00590B89);  // 00590B84 call 0x0012ED10
    c.ecx = R32(c.eax);  // 00590B89 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00590B8B add esp, 0x04
    if (c.ebp == c.ecx) goto loc_00590E90;  // 00590B90 jz 0x00590E90
    if (c.ebp == c.esi) goto loc_00590E90;  // 00590B98 jz 0x00590E90
    Push(c, c.ecx);  // 00590B9E push ecx
    c.eax = c.esp;  // 00590B9F mov eax, esp
    W32(c.eax, c.edi);  // 00590BA1 mov [eax], edi
    CallAt(c, 0x0056A8E0, 0x00590BA8);  // 00590BA3 call 0x0056A8E0
    W32(c.eax, c.ebp);  // 00590BA8 mov [eax], ebp
    c.eax = c.esp;  // 00590BAA mov eax, esp
    W32(c.eax, c.esi);  // 00590BAC mov [eax], esi
    CallAt(c, 0x0056A8E0, 0x00590BB3);  // 00590BAE call 0x0056A8E0
    Push(c, 0x3357ACA3u);  // 00590BB3 push 0x3357ACA3
    Push(c, c.edi);  // 00590BB8 push edi
    W32(c.eax, c.ebp);  // 00590BB9 mov [eax], ebp
    CallAt(c, R32(0x9221A4u), 0x00590BC1);  // 00590BBB call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00590BC1 add esp, 0x08
    c.eax = c.esp;  // 00590BC4 mov eax, esp
    W32(c.eax, c.esi);  // 00590BC6 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00590BCD);  // 00590BC8 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 00590BCD movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 00590BD1 mov eax, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00590BD3 movss [esp+0x28], xmm0
    W32(c.eax, c.esi);  // 00590BD9 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00590BE0);  // 00590BDB call 0x0056B940
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 00590BE0 cvtsi2ss xmm1, [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00590BE6 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00590BEC subss xmm0, xmm1
    Push(c, c.esi);  // 00590BF0 push esi
    W32(c.eax, c.xmm[0].u[0]);  // 00590BF1 movss [eax], xmm0
    CallAt(c, R32(0x922C30u), 0x00590BFB);  // 00590BF5 call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00590BFB cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECA4u));  // 00590BFF mulss xmm0, [0x0083ECA4]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00590C07 movss [esp+0x2C], xmm0
    c.ebp = R32(c.esp + 0x2Cu);  // 00590C0D mov ebp, [esp+0x2C]
    Push(c, c.esi);  // 00590C11 push esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00590C12 mov [esp+0x1C], ebp
    CallAt(c, R32(0x922C30u), 0x00590C1C);  // 00590C16 call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00590C1C cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC3Cu));  // 00590C20 mulss xmm0, [0x0083EC3C]
    c.esp = c.esp + 0x8u;  // 00590C28 add esp, 0x08
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00590C2B movss [esp+0x28], xmm0
    c.ebx = R32(c.esp + 0x28u);  // 00590C31 mov ebx, [esp+0x28]
    c.eax = c.esp;  // 00590C35 mov eax, esp
    W32(c.esp + 0x1Cu, c.ebx);  // 00590C37 mov [esp+0x1C], ebx
    W32(c.eax, c.esi);  // 00590C3B mov [eax], esi
    CallAt(c, 0x0056B940, 0x00590C42);  // 00590C3D call 0x0056B940
    c.edx = R32(c.eax);  // 00590C42 mov edx, [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 00590C44 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 00590C4C add esp, 0x04
    W32(c.esp + 0x24u, c.edx);  // 00590C4F mov [esp+0x24], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 00590C58 jbe 0x00590C61
        c.eax = 0x1u;  // 00590C5A mov eax, 0x01
        goto loc_00590C63;  // 00590C5F jmp 0x00590C63
    }
    c.eax = 0u;  // 00590C61 xor eax, eax
loc_00590C63:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00590C63 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00590C6E lahf
    Push(c, c.ecx);  // 00590C6F push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = c.esp;  // 00590C73 mov eax, esp
    if (!EvenParity(ua & ub)) goto loc_00590CB7;  // 00590C75 jnp 0x00590CB7
    W32(c.eax, c.edi);  // 00590C77 mov [eax], edi
    CallAt(c, 0x0056A930, 0x00590C7E);  // 00590C79 call 0x0056A930
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00590C7E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00590C80 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00590EA6;  // 00590C85 jnz 0x00590EA6
    c.eax = R32(0x921E54u);  // 00590C8B mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00590C92 jz 0x00590C99
        c.ecx = c.eax + 0x4u;  // 00590C94 lea ecx, [eax+0x04]
        goto loc_00590C9B;  // 00590C97 jmp 0x00590C9B
    }
    c.ecx = 0u;  // 00590C99 xor ecx, ecx
loc_00590C9B:
    Push(c, c.ecx);  // 00590C9B push ecx
    c.eax = c.esp;  // 00590C9C mov eax, esp
    W32(c.eax, c.esi);  // 00590C9E mov [eax], esi
    Push(c, c.ecx);  // 00590CA0 push ecx
    c.ecx = R32(c.ecx);  // 00590CA1 mov ecx, [ecx]
    c.eax = c.esp;  // 00590CA3 mov eax, esp
    W32(c.eax, c.ecx);  // 00590CA5 mov [eax], ecx
    CallAt(c, 0x0058E0C0, 0x00590CAC);  // 00590CA7 call 0x0058E0C0
    c.esp = c.esp + 0x8u;  // 00590CAC add esp, 0x08
    c.edi = Pop(c);  // 00590CAF pop edi
    c.esi = Pop(c);  // 00590CB0 pop esi
    c.ebp = Pop(c);  // 00590CB1 pop ebp
    c.ebx = Pop(c);  // 00590CB2 pop ebx
    c.esp = c.esp + 0x10u;  // 00590CB3 add esp, 0x10
    return Ret(c);  // 00590CB6 ret
loc_00590CB7:
    W32(c.eax, c.esi);  // 00590CB7 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00590CBE);  // 00590CB9 call 0x0056B940
    c.edx = R32(c.eax);  // 00590CBE mov edx, [eax]
    W32(c.esp + 0x28u, c.ebp);  // 00590CC0 mov [esp+0x28], ebp
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00590CC4 movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00590CCA add esp, 0x04
    W32(c.esp + 0x14u, c.edx);  // 00590CCD mov [esp+0x14], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00590CD6 jbe 0x00590CDF
        c.eax = 0x1u;  // 00590CD8 mov eax, 0x01
        goto loc_00590CE1;  // 00590CDD jmp 0x00590CE1
    }
    c.eax = 0u;  // 00590CDF xor eax, eax
loc_00590CE1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00590CE1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00590CEC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00590D2A;  // 00590CF0 jnp 0x00590D2A
    Push(c, c.ecx);  // 00590CF2 push ecx
    c.eax = c.esp;  // 00590CF3 mov eax, esp
    W32(c.eax, c.esi);  // 00590CF5 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00590CFC);  // 00590CF7 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 00590CFC movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 00590D00 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(0x83EB20u))) goto loc_00590D2A;  // 00590D0A jb 0x00590D2A
    Push(c, c.ecx);  // 00590D0C push ecx
    c.eax = c.esp;  // 00590D0D mov eax, esp
    W32(c.eax, c.esi);  // 00590D0F mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x00590D16);  // 00590D11 call 0x0056BAF0
    W32(c.eax, 0x2u);  // 00590D16 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 00590D1C mov eax, esp
    W32(c.eax, c.esi);  // 00590D1E mov [eax], esi
    CallAt(c, 0x0056F680, 0x00590D25);  // 00590D20 call 0x0056F680
    goto loc_00590DFD;  // 00590D25 jmp 0x00590DFD
loc_00590D2A:
    Push(c, c.ecx);  // 00590D2A push ecx
    c.eax = c.esp;  // 00590D2B mov eax, esp
    W32(c.eax, c.esi);  // 00590D2D mov [eax], esi
    CallAt(c, 0x0056B940, 0x00590D34);  // 00590D2F call 0x0056B940
    c.eax = R32(c.eax);  // 00590D34 mov eax, [eax]
    W32(c.esp + 0x28u, c.ebx);  // 00590D36 mov [esp+0x28], ebx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00590D3A movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00590D40 add esp, 0x04
    W32(c.esp + 0x14u, c.eax);  // 00590D43 mov [esp+0x14], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00590D4C jbe 0x00590D55
        c.eax = 0x1u;  // 00590D4E mov eax, 0x01
        goto loc_00590D57;  // 00590D53 jmp 0x00590D57
    }
    c.eax = 0u;  // 00590D55 xor eax, eax
loc_00590D57:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00590D57 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00590D62 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00590D9B;  // 00590D66 jnp 0x00590D9B
    Push(c, c.ecx);  // 00590D68 push ecx
    c.eax = c.esp;  // 00590D69 mov eax, esp
    W32(c.eax, c.esi);  // 00590D6B mov [eax], esi
    CallAt(c, 0x0056B940, 0x00590D72);  // 00590D6D call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 00590D72 movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 00590D76 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x10u))) goto loc_00590D9B;  // 00590D7E jb 0x00590D9B
    Push(c, c.ecx);  // 00590D80 push ecx
    c.eax = c.esp;  // 00590D81 mov eax, esp
    W32(c.eax, c.esi);  // 00590D83 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x00590D8A);  // 00590D85 call 0x0056BAF0
    W32(c.eax, 0x1u);  // 00590D8A mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 00590D90 mov eax, esp
    W32(c.eax, c.esi);  // 00590D92 mov [eax], esi
    CallAt(c, 0x0056F680, 0x00590D99);  // 00590D94 call 0x0056F680
    goto loc_00590DFD;  // 00590D99 jmp 0x00590DFD
loc_00590D9B:
    Push(c, c.esi);  // 00590D9B push esi
    CallAt(c, R32(0x922C30u), 0x00590DA2);  // 00590D9C call [0x00922C30]
    c.edi = c.eax;  // 00590DA2 mov edi, eax
    c.eax = c.esp;  // 00590DA4 mov eax, esp
    W32(c.eax, c.esi);  // 00590DA6 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00590DAD);  // 00590DA8 call 0x0056B940
    c.ecx = R32(c.eax);  // 00590DAD mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00590DAF add esp, 0x04
    W32(c.esp + 0x24u, c.ecx);  // 00590DB2 mov [esp+0x24], ecx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00590DB6 cvtsi2ss xmm0, edi
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 00590DBF jbe 0x00590DC8
        c.eax = 0x1u;  // 00590DC1 mov eax, 0x01
        goto loc_00590DCA;  // 00590DC6 jmp 0x00590DCA
    }
    c.eax = 0u;  // 00590DC8 xor eax, eax
loc_00590DCA:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00590DCA cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00590DD5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00590E00;  // 00590DD9 jnp 0x00590E00
    Push(c, c.ecx);  // 00590DDB push ecx
    c.eax = c.esp;  // 00590DDC mov eax, esp
    W32(c.eax, c.esi);  // 00590DDE mov [eax], esi
    CallAt(c, 0x0056B940, 0x00590DE5);  // 00590DE0 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 00590DE5 movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 00590DE9 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x18u))) goto loc_00590E00;  // 00590DF1 jb 0x00590E00
    Push(c, c.ecx);  // 00590DF3 push ecx
    c.eax = c.esp;  // 00590DF4 mov eax, esp
    W32(c.eax, c.esi);  // 00590DF6 mov [eax], esi
    CallAt(c, 0x0056F110, 0x00590DFD);  // 00590DF8 call 0x0056F110
loc_00590DFD:
    c.esp = c.esp + 0x4u;  // 00590DFD add esp, 0x04
loc_00590E00:
    Push(c, c.ecx);  // 00590E00 push ecx
    c.eax = c.esp;  // 00590E01 mov eax, esp
    W32(c.eax, c.esi);  // 00590E03 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x00590E0A);  // 00590E05 call 0x0056BAF0
    c.edx = R32(c.esp + 0x20u);  // 00590E0A mov edx, [esp+0x20]
    c.ecx = R32(c.eax);  // 00590E0E mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00590E10 add esp, 0x04
    if (c.edx == c.ecx) goto loc_00590E6E;  // 00590E15 jz 0x00590E6E
    Push(c, c.ecx);  // 00590E17 push ecx
    c.eax = c.esp;  // 00590E18 mov eax, esp
    W32(c.eax, c.esi);  // 00590E1A mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x00590E21);  // 00590E1C call 0x0056BAF0
    c.eax = R32(c.eax);  // 00590E21 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 00590E23 add esp, 0x04
    c.eax = c.eax - 1u;  // 00590E26 dec eax
    if (c.eax != 0) {  // 00590E27 jz 0x00590E3D
        c.eax = c.eax - 1u;  // 00590E29 dec eax
        if (c.eax != 0) goto loc_00590E6E;  // 00590E2A jnz 0x00590E6E
        Push(c, c.ecx);  // 00590E2C push ecx
        c.eax = c.esp;  // 00590E2D mov eax, esp
        W32(c.eax, c.esi);  // 00590E2F mov [eax], esi
        CallAt(c, 0x0056B770, 0x00590E36);  // 00590E31 call 0x0056B770
        c.eax = R32(c.eax);  // 00590E36 mov eax, [eax]
        c.eax = c.eax + 0x8u;  // 00590E38 add eax, 0x08
        goto loc_00590E4C;  // 00590E3B jmp 0x00590E4C
    }
    Push(c, c.ecx);  // 00590E3D push ecx
    c.eax = c.esp;  // 00590E3E mov eax, esp
    W32(c.eax, c.esi);  // 00590E40 mov [eax], esi
    CallAt(c, 0x0056B770, 0x00590E47);  // 00590E42 call 0x0056B770
    c.eax = R32(c.eax);  // 00590E47 mov eax, [eax]
    c.eax = c.eax + 0x4u;  // 00590E49 add eax, 0x04
loc_00590E4C:
    c.ecx = R32(0x921E54u);  // 00590E4C mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00590E52 add esp, 0x04
    c.ecx = c.ecx + 0xD28u;  // 00590E55 add ecx, 0xD28
    Push(c, c.eax);  // 00590E5B push eax
    CallAt(c, 0x0045CDB0, 0x00590E61);  // 00590E5C call 0x0045CDB0
    Push(c, 0x0u);  // 00590E61 push 0x00
    Push(c, c.eax);  // 00590E63 push eax
    Push(c, c.esi);  // 00590E64 push esi
    CallAt(c, R32(0x922548u), 0x00590E6B);  // 00590E65 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00590E6B add esp, 0x0C
loc_00590E6E:
    Push(c, c.ecx);  // 00590E6E push ecx
    c.eax = c.esp;  // 00590E6F mov eax, esp
    Push(c, 0x590A40u);  // 00590E71 push 0x590A40
    Push(c, 0x0u);  // 00590E76 push 0x00
    Push(c, 0x0u);  // 00590E78 push 0x00
    Push(c, 0x0u);  // 00590E7A push 0x00
    Push(c, 0x0u);  // 00590E7C push 0x00
    W32(c.eax, c.esi);  // 00590E7E mov [eax], esi
    CallAt(c, 0x0011A910, 0x00590E85);  // 00590E80 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00590E85 add esp, 0x18
    c.edi = Pop(c);  // 00590E88 pop edi
    c.esi = Pop(c);  // 00590E89 pop esi
    c.ebp = Pop(c);  // 00590E8A pop ebp
    c.ebx = Pop(c);  // 00590E8B pop ebx
    c.esp = c.esp + 0x10u;  // 00590E8C add esp, 0x10
    return Ret(c);  // 00590E8F ret
loc_00590E90:
    Push(c, c.ecx);  // 00590E90 push ecx
    c.eax = c.esp;  // 00590E91 mov eax, esp
    Push(c, 0x590A40u);  // 00590E93 push 0x590A40
    Push(c, c.ebx);  // 00590E98 push ebx
    Push(c, c.ebx);  // 00590E99 push ebx
    Push(c, c.ebx);  // 00590E9A push ebx
    Push(c, c.ebx);  // 00590E9B push ebx
    W32(c.eax, c.esi);  // 00590E9C mov [eax], esi
    CallAt(c, 0x0011A910, 0x00590EA3);  // 00590E9E call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00590EA3 add esp, 0x18
loc_00590EA6:
    c.edi = Pop(c);  // 00590EA6 pop edi
    c.esi = Pop(c);  // 00590EA7 pop esi
    c.ebp = Pop(c);  // 00590EA8 pop ebp
    c.ebx = Pop(c);  // 00590EA9 pop ebx
    c.esp = c.esp + 0x10u;  // 00590EAA add esp, 0x10
    return Ret(c);  // 00590EAD ret
}

// BroLvl_liberator_WaitLoop_597CC0 (00597CC0): a piece of FUN_00597c30 (+0x90); the texts Flak_Hit; calls DynArray_Resize, BroLvl_liberator_PlayDialogArray, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, DynArray_Resize4_PROLOGUE, ScriptKeyTable_GetString, BroLvl_liberator_PlayBomberDamageSound; the script interface's 0x922928, 0x92216C, 0x922230, 0x9221DC, 0x9221F4, 0x922B20, 0x922558, 0x922214, 0x922548, 0x9221A4; a loop; an SEH frame
void BroLvl_liberator_WaitLoop_597CC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00597CC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00597CC6 push 0xFFFFFFFF
    Push(c, 0x34CEB0u);  // 00597CC8 push 0x34CEB0
    Push(c, c.eax);  // 00597CCD push eax
    W32(c.fs_base, c.esp);  // 00597CCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00597CD5 sub esp, 0x1C
    Push(c, c.ebx);  // 00597CD8 push ebx
    Push(c, c.ebp);  // 00597CD9 push ebp
    Push(c, c.esi);  // 00597CDA push esi
    c.esi = R32(0x921E54u);  // 00597CDB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 00597CE1 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 00597CE7 add esi, 0xC94
    ua = c.eax; ub = 0x2u;
    Push(c, c.edi);  // 00597CF0 push edi
    c.edi = 0xFu;  // 00597CF1 mov edi, 0x0F
    c.ebx = 0x3u;  // 00597CF6 mov ebx, 0x03
    if (ua <= ub) {  // 00597CFB jnbe 0x00597D07
        Push(c, 0x6u);  // 00597CFD push 0x06
        Push(c, c.ebx);  // 00597CFF push ebx
        c.ecx = c.esi;  // 00597D00 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597D07);  // 00597D02 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00597D07 mov eax, [esi]
    Push(c, c.ecx);  // 00597D09 push ecx
    c.ecx = c.esp;  // 00597D0A mov ecx, esp
    Push(c, c.edi);  // 00597D0C push edi
    c.eax = c.eax + 0x8u;  // 00597D0D add eax, 0x08
    c.eax = R32(c.eax);  // 00597D10 mov eax, [eax]
    Push(c, c.ebx);  // 00597D12 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 00597D13 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 00597D16 push ecx
    c.ecx = c.esp;  // 00597D17 mov ecx, esp
    W32(c.ecx, c.eax);  // 00597D19 mov [ecx], eax
    CallAt(c, 0x00593690, 0x00597D20);  // 00597D1B call 0x00593690
    c.esi = R32(0x921E68u);  // 00597D20 mov esi, [0x00921E68]
    Push(c, 0x10u);  // 00597D26 push 0x10
    CallAt(c, R32(0x922928u), 0x00597D2E);  // 00597D28 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00597D2E add esp, 0x14
    ua = c.eax;
    c.edi = 0x576B30u;  // 00597D33 mov edi, 0x576B30
    c.ebx = 0x4u;  // 00597D38 mov ebx, 0x04
    if (ua != 0) {  // 00597D3D jz 0x00597D50
        W32(c.eax, 0x7F4A1Cu);  // 00597D3F mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00597D45 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00597D48 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00597D4B mov [eax+0x0C], ebx
        goto loc_00597D52;  // 00597D4E jmp 0x00597D52
    }
    c.eax = 0u;  // 00597D50 xor eax, eax
loc_00597D52:
    Push(c, 0x0u);  // 00597D52 push 0x00
    Push(c, c.eax);  // 00597D54 push eax
    Push(c, c.esi);  // 00597D55 push esi
    Push(c, 0x0u);  // 00597D56 push 0x00
    Push(c, 0x0u);  // 00597D58 push 0x00
    Push(c, 0x0u);  // 00597D5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00597D62);  // 00597D5C call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 00597D62 push 0x3E4CCCCD
    CallAt(c, R32(0x922230u), 0x00597D6D);  // 00597D67 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00597D6D fadd [0x0083EB58]
    c.esp = c.esp + 0x18u;  // 00597D73 add esp, 0x18
    FstpF(c, c.esp);  // 00597D76 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00597D7E);  // 00597D79 call 0x0011E4F0
    c.esi = R32(0x921E68u);  // 00597D7E mov esi, [0x00921E68]
    Push(c, 0x10u);  // 00597D84 push 0x10
    CallAt(c, R32(0x922928u), 0x00597D8C);  // 00597D86 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00597D8C add esp, 0x08
    if (c.eax != 0) {  // 00597D91 jz 0x00597DA8
        W32(c.eax, 0x7F4A1Cu);  // 00597D93 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00597D99 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00597D9C mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 00597D9F mov dword ptr [eax+0x0C], 0x03
        goto loc_00597DAA;  // 00597DA6 jmp 0x00597DAA
    }
    c.eax = 0u;  // 00597DA8 xor eax, eax
loc_00597DAA:
    Push(c, 0x0u);  // 00597DAA push 0x00
    Push(c, c.eax);  // 00597DAC push eax
    Push(c, c.esi);  // 00597DAD push esi
    Push(c, 0x0u);  // 00597DAE push 0x00
    Push(c, 0x0u);  // 00597DB0 push 0x00
    Push(c, 0x0u);  // 00597DB2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00597DBA);  // 00597DB4 call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 00597DBA push 0x3E4CCCCD
    CallAt(c, R32(0x922230u), 0x00597DC5);  // 00597DBF call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00597DC5 fadd [0x0083EB24]
    c.esp = c.esp + 0x18u;  // 00597DCB add esp, 0x18
    FstpF(c, c.esp);  // 00597DCE fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00597DD6);  // 00597DD1 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 00597DD6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00597DDC mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00597DE2 add esi, 0xDB4
    c.esp = c.esp + 0x4u;  // 00597DE8 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.ebp = 0x5u;  // 00597DED mov ebp, 0x05
    if (ua <= ub) {  // 00597DF2 jnbe 0x00597DFE
        Push(c, 0x8u);  // 00597DF4 push 0x08
        Push(c, c.ebp);  // 00597DF6 push ebp
        c.ecx = c.esi;  // 00597DF7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597DFE);  // 00597DF9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00597DFE mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 00597E00 add eax, 0x10
    c.eax = R32(c.eax);  // 00597E03 mov eax, [eax]
    Push(c, c.eax);  // 00597E05 push eax
    CallAt(c, 0x0011DB20, 0x00597E0B);  // 00597E06 call 0x0011DB20
    c.esi = c.eax;  // 00597E0B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00597E0D add esp, 0x04
    if (c.esi == 0) {  // 00597E12 jnz 0x00597E19
        c.esi = 0x922E94u;  // 00597E14 mov esi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 00597E19 push 0x7827B39E
    c.ecx = c.esi;  // 00597E1E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00597E25);  // 00597E20 call 0x0011DB70
    if (c.eax == 0) {  // 00597E27 jnz 0x00597E43
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00597E29 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00597E2E mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 00597E32 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 00597E36 push ecx
        Push(c, 0x7827B39Eu);  // 00597E37 push 0x7827B39E
        c.ecx = c.esi;  // 00597E3C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00597E43);  // 00597E3E call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00597E43 mov byte ptr [eax], 0x00
    c.esi = R32(0x921E54u);  // 00597E46 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00597E4C mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00597E52 add esi, 0xDB4
    if (c.eax <= c.ebp) {  // 00597E5A jnbe 0x00597E67
        Push(c, 0x9u);  // 00597E5C push 0x09
        Push(c, 0x6u);  // 00597E5E push 0x06
        c.ecx = c.esi;  // 00597E60 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597E67);  // 00597E62 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00597E67 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 00597E69 add eax, 0x14
    c.eax = R32(c.eax);  // 00597E6C mov eax, [eax]
    Push(c, c.eax);  // 00597E6E push eax
    CallAt(c, 0x0011DB20, 0x00597E74);  // 00597E6F call 0x0011DB20
    c.esi = c.eax;  // 00597E74 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00597E76 add esp, 0x04
    if (c.esi == 0) {  // 00597E7B jnz 0x00597E82
        c.esi = 0x922E94u;  // 00597E7D mov esi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 00597E82 push 0x7827B39E
    c.ecx = c.esi;  // 00597E87 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00597E8E);  // 00597E89 call 0x0011DB70
    if (c.eax == 0) {  // 00597E90 jnz 0x00597EAD
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00597E92 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 00597E98 mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 00597E9C mov eax, [esp+0x10]
        Push(c, c.eax);  // 00597EA0 push eax
        Push(c, 0x7827B39Eu);  // 00597EA1 push 0x7827B39E
        c.ecx = c.esi;  // 00597EA6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00597EAD);  // 00597EA8 call 0x0011EA10
    }
    Push(c, 0x80747Cu);  // 00597EAD push 0x80747C
    c.ecx = c.esp + 0x14u;  // 00597EB2 lea ecx, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 00597EB6 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x00597EBE);  // 00597EB9 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00597EBE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00597EC4 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00597ECA add esi, 0xDB4
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0x0u);  // 00597ED2 mov dword ptr [esp+0x34], 0x00
    if (ua <= ub) {  // 00597EDA jnbe 0x00597EE6
        Push(c, 0x8u);  // 00597EDC push 0x08
        Push(c, c.ebp);  // 00597EDE push ebp
        c.ecx = c.esi;  // 00597EDF mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597EE6);  // 00597EE1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00597EE6 mov eax, [esi]
    Push(c, 0x0u);  // 00597EE8 push 0x00
    Push(c, 0x0u);  // 00597EEA push 0x00
    c.eax = c.eax + 0x10u;  // 00597EEC add eax, 0x10
    c.eax = R32(c.eax);  // 00597EEF mov eax, [eax]
    Push(c, 0x0u);  // 00597EF1 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00597EF3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00597EF7 push ecx
    Push(c, c.eax);  // 00597EF8 push eax
    CallAt(c, R32(0x9221DCu), 0x00597EFF);  // 00597EF9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00597EFF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00597F02 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00597F06 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00597F13);  // 00597F0E call 0x0011D640
    c.esi = R32(0x921E54u);  // 00597F13 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00597F19 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00597F1F add esi, 0xCFC
    if (int32_t(c.eax) == 0) {  // 00597F27 jnbe 0x00597F33
        Push(c, c.ebx);  // 00597F29 push ebx
        Push(c, 0x1u);  // 00597F2A push 0x01
        c.ecx = c.esi;  // 00597F2C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597F33);  // 00597F2E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00597F33 mov esi, [esi]
    c.esi = R32(c.esi);  // 00597F35 mov esi, [esi]
    Push(c, c.esi);  // 00597F37 push esi
    CallAt(c, 0x0011DB20, 0x00597F3D);  // 00597F38 call 0x0011DB20
    c.esi = c.eax;  // 00597F3D mov esi, eax
    c.esp = c.esp + 0x4u;  // 00597F3F add esp, 0x04
    if (c.esi == 0) {  // 00597F44 jnz 0x00597F4B
        c.esi = 0x922E94u;  // 00597F46 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 00597F4B push 0x3768B8
    c.ecx = c.esi;  // 00597F50 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00597F57);  // 00597F52 call 0x0011DB70
    if (c.eax == 0) {  // 00597F59 jnz 0x00597F6D
        c.eax = R32(0x922EC0u);  // 00597F5B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00597F60 push eax
        Push(c, 0x3768B8u);  // 00597F61 push 0x3768B8
        c.ecx = c.esi;  // 00597F66 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00597F6D);  // 00597F68 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00597F6D mov eax, [eax]
    Push(c, c.eax);  // 00597F6F push eax
    CallAt(c, R32(0x9221F4u), 0x00597F76);  // 00597F70 call [0x009221F4]
    c.esi = R32(0x921E54u);  // 00597F76 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00597F7C mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00597F82 add esi, 0xDB4
    c.esp = c.esp + 0x4u;  // 00597F88 add esp, 0x04
    if (c.eax <= c.ebx) {  // 00597F8D jnbe 0x00597F99
        Push(c, 0x8u);  // 00597F8F push 0x08
        Push(c, c.ebp);  // 00597F91 push ebp
        c.ecx = c.esi;  // 00597F92 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597F99);  // 00597F94 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00597F99 mov eax, [esi]
    c.edx = R32(c.eax + 0x10u);  // 00597F9B mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 00597F9E add eax, 0x10
    Push(c, c.edx);  // 00597FA1 push edx
    c.eax = c.esp + 0x24u;  // 00597FA2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00597FA6 push eax
    CallAt(c, R32(0x922B20u), 0x00597FAD);  // 00597FA7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00597FAD mov ecx, [eax]
    c.esi = R32(0x921E54u);  // 00597FAF mov esi, [0x00921E54]
    W32(c.esp + 0x1Cu, c.ecx);  // 00597FB5 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00597FB9 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00597FBC mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00597FC0 mov eax, [eax+0x08]
    c.esi = c.esi + 0xBC0u;  // 00597FC3 add esi, 0xBC0
    W32(c.esp + 0x24u, c.eax);  // 00597FC9 mov [esp+0x24], eax
    c.eax = R32(c.esi + 0x8u);  // 00597FCD mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00597FD0 add esp, 0x08
    if (c.eax <= c.ebx) {  // 00597FD5 jnbe 0x00597FE1
        Push(c, 0x8u);  // 00597FD7 push 0x08
        Push(c, c.ebp);  // 00597FD9 push ebp
        c.ecx = c.esi;  // 00597FDA mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00597FE1);  // 00597FDC call 0x0045CAD0
    }
    c.edi = R32(0x921E54u);  // 00597FE1 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00597FE7 mov esi, [esi]
    c.eax = R32(c.edi + 0xDBCu);  // 00597FE9 mov eax, [edi+0xDBC]
    c.edi = c.edi + 0xDB4u;  // 00597FEF add edi, 0xDB4
    c.esi = c.esi + 0x10u;  // 00597FF5 add esi, 0x10
    if (c.eax <= c.ebx) {  // 00597FFA jnbe 0x00598006
        Push(c, 0x8u);  // 00597FFC push 0x08
        Push(c, c.ebp);  // 00597FFE push ebp
        c.ecx = c.edi;  // 00597FFF mov ecx, edi
        CallAt(c, 0x00015A90, 0x00598006);  // 00598001 call 0x00015A90
    }
    { uint32_t ea = (uint32_t)(c.esi); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00598006 fild [esi]
    c.eax = R32(c.edi);  // 00598008 mov eax, [edi]
    c.ecx = c.esp + 0x14u;  // 0059800A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0059800E push ecx
    { uint32_t ea = (uint32_t)(0x83F0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0059800F fmul [0x0083F0C8]
    c.eax = c.eax + 0x10u;  // 00598015 add eax, 0x10
    c.eax = R32(c.eax);  // 00598018 mov eax, [eax]
    FstpF(c, c.esp + 0x14u);  // 0059801A fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 0059801E mov edx, [esp+0x14]
    Push(c, c.edx);  // 00598022 push edx
    Push(c, c.eax);  // 00598023 push eax
    CallAt(c, R32(0x922558u), 0x0059802A);  // 00598024 call [0x00922558]
    c.esi = R32(0x921E54u);  // 0059802A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00598030 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00598036 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 0059803C add esp, 0x0C
    if (c.eax <= c.ebp) {  // 00598041 jnbe 0x0059804E
        Push(c, 0x9u);  // 00598043 push 0x09
        Push(c, 0x6u);  // 00598045 push 0x06
        c.ecx = c.esi;  // 00598047 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059804E);  // 00598049 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0059804E mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 00598050 add eax, 0x14
    c.eax = R32(c.eax);  // 00598053 mov eax, [eax]
    Push(c, c.eax);  // 00598055 push eax
    c.ecx = c.esp + 0x24u;  // 00598056 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0059805A push ecx
    CallAt(c, R32(0x922B20u), 0x00598061);  // 0059805B call [0x00922B20]
    c.edx = R32(c.eax);  // 00598061 mov edx, [eax]
    c.esi = R32(0x921E54u);  // 00598063 mov esi, [0x00921E54]
    W32(c.esp + 0x1Cu, c.edx);  // 00598069 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0059806D mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 00598070 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 00598074 mov edx, [eax+0x08]
    c.esi = c.esi + 0xBC0u;  // 00598077 add esi, 0xBC0
    W32(c.esp + 0x24u, c.edx);  // 0059807D mov [esp+0x24], edx
    c.eax = R32(c.esi + 0x8u);  // 00598081 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00598084 add esp, 0x08
    if (c.eax <= c.ebp) {  // 00598089 jnbe 0x00598096
        Push(c, 0x9u);  // 0059808B push 0x09
        Push(c, 0x6u);  // 0059808D push 0x06
        c.ecx = c.esi;  // 0059808F mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00598096);  // 00598091 call 0x0045CAD0
    }
    c.edi = R32(0x921E54u);  // 00598096 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 0059809C mov esi, [esi]
    c.eax = R32(c.edi + 0xDBCu);  // 0059809E mov eax, [edi+0xDBC]
    c.edi = c.edi + 0xDB4u;  // 005980A4 add edi, 0xDB4
    c.esi = c.esi + 0x14u;  // 005980AA add esi, 0x14
    if (c.eax <= c.ebp) {  // 005980AF jnbe 0x005980BC
        Push(c, 0x9u);  // 005980B1 push 0x09
        Push(c, 0x6u);  // 005980B3 push 0x06
        c.ecx = c.edi;  // 005980B5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005980BC);  // 005980B7 call 0x00015A90
    }
    { uint32_t ea = (uint32_t)(c.esi); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005980BC fild [esi]
    c.eax = R32(c.edi);  // 005980BE mov eax, [edi]
    c.ecx = c.esp + 0x14u;  // 005980C0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005980C4 push ecx
    { uint32_t ea = (uint32_t)(0x83F0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005980C5 fmul [0x0083F0C8]
    c.eax = c.eax + 0x14u;  // 005980CB add eax, 0x14
    c.eax = R32(c.eax);  // 005980CE mov eax, [eax]
    FstpF(c, c.esp + 0x14u);  // 005980D0 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 005980D4 mov edx, [esp+0x14]
    Push(c, c.edx);  // 005980D8 push edx
    Push(c, c.eax);  // 005980D9 push eax
    CallAt(c, R32(0x922558u), 0x005980E0);  // 005980DA call [0x00922558]
    c.edi = R32(0x921E54u);  // 005980E0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAC8u);  // 005980E6 mov eax, [edi+0xAC8]
    c.ecx = 0u;  // 005980EC xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 005980EE add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005980F3 setnle cl
    c.eax = c.ecx;  // 005980F6 mov eax, ecx
    if (c.eax == 0) goto loc_005981EB;  // 005980FA jz 0x005981EB
    c.ebx = 0u;  // 00598100 xor ebx, ebx
    c.esi = 0x1u;  // 00598102 mov esi, 0x01
    goto loc_00598110;  // 00598107 jmp 0x00598110
loc_00598110:
    c.eax = R32(c.edi + 0xAC8u);  // 00598110 mov eax, [edi+0xAC8]
    c.edi = c.edi + 0xAC0u;  // 00598116 add edi, 0xAC0
    c.ebp = c.esi - 0x1u;  // 0059811C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00598121 jb 0x0059812F
        c.edx = c.esi + 0x3u;  // 00598123 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00598126 push edx
        Push(c, c.esi);  // 00598127 push esi
        c.ecx = c.edi;  // 00598128 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0059812F);  // 0059812A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0059812F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00598131 add eax, ebx
    c.eax = R32(c.eax);  // 00598133 mov eax, [eax]
    Push(c, c.eax);  // 00598135 push eax
    CallAt(c, R32(0x922214u), 0x0059813C);  // 00598136 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059813C add esp, 0x04
    if (c.eax != 0) {  // 00598141 jz 0x005981C7
        c.edi = R32(0x921E54u);  // 00598147 mov edi, [0x00921E54]
        c.eax = R32(c.edi + 0xAC8u);  // 0059814D mov eax, [edi+0xAC8]
        c.edi = c.edi + 0xAC0u;  // 00598153 add edi, 0xAC0
        if (c.ebp >= c.eax) {  // 0059815B jb 0x00598169
            c.ecx = c.esi + 0x3u;  // 0059815D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00598160 push ecx
            Push(c, c.esi);  // 00598161 push esi
            c.ecx = c.edi;  // 00598162 mov ecx, edi
            CallAt(c, 0x00015A90, 0x00598169);  // 00598164 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 00598169 mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 0059816B add eax, ebx
        c.eax = R32(c.eax);  // 0059816D mov eax, [eax]
        Push(c, c.eax);  // 0059816F push eax
        CallAt(c, 0x0011DB20, 0x00598175);  // 00598170 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00598175 add esp, 0x04
        if (c.eax == 0) {  // 0059817A jnz 0x00598181
            c.eax = 0x922E94u;  // 0059817C mov eax, 0x922E94
        }
        Push(c, 0xCE67DD8u);  // 00598181 push 0xCE67DD8
        c.ecx = c.eax;  // 00598186 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0059818D);  // 00598188 call 0x00458DA0
        c.edi = R32(0x921E54u);  // 0059818D mov edi, [0x00921E54]
        c.ecx = R32(c.edi + 0xAC8u);  // 00598193 mov ecx, [edi+0xAC8]
        c.edi = c.edi + 0xAC0u;  // 00598199 add edi, 0xAC0
        c.ebp = c.eax;  // 0059819F mov ebp, eax
        c.eax = c.esi - 0x1u;  // 005981A1 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 005981A6 jb 0x005981B4
            c.edx = c.esi + 0x3u;  // 005981A8 lea edx, [esi+0x03]
            Push(c, c.edx);  // 005981AB push edx
            Push(c, c.esi);  // 005981AC push esi
            c.ecx = c.edi;  // 005981AD mov ecx, edi
            CallAt(c, 0x00015A90, 0x005981B4);  // 005981AF call 0x00015A90
        }
        c.eax = R32(c.edi);  // 005981B4 mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 005981B6 add eax, ebx
        c.eax = R32(c.eax);  // 005981B8 mov eax, [eax]
        Push(c, 0x0u);  // 005981BA push 0x00
        Push(c, c.ebp);  // 005981BC push ebp
        Push(c, c.eax);  // 005981BD push eax
        CallAt(c, R32(0x922548u), 0x005981C4);  // 005981BE call [0x00922548]
        c.esp = c.esp + 0xCu;  // 005981C4 add esp, 0x0C
    }
    c.edi = R32(0x921E54u);  // 005981C7 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAC8u);  // 005981CD mov eax, [edi+0xAC8]
    c.esi = c.esi + 1u;  // 005981D3 inc esi
    c.edx = 0u;  // 005981D4 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 005981D6 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 005981D9 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005981DE setl dl
    c.eax = c.edx;  // 005981E1 mov eax, edx
    if (c.eax != 0) goto loc_00598110;  // 005981E5 jnz 0x00598110
loc_005981EB:
    c.edi = R32(c.edi + 0x4u);  // 005981EB mov edi, [edi+0x04]
    Push(c, 0x2465537Du);  // 005981EE push 0x2465537D
    Push(c, c.edi);  // 005981F3 push edi
    CallAt(c, R32(0x9221A4u), 0x005981FA);  // 005981F4 call [0x009221A4]
    c.ecx = R32(0x921E54u);  // 005981FA mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00598200 add esp, 0x08
    if (c.ecx != 0) {  // 00598205 jz 0x0059820C
        c.ecx = c.ecx + 0x4u;  // 00598207 add ecx, 0x04
        goto loc_0059820E;  // 0059820A jmp 0x0059820E
    }
    c.ecx = 0u;  // 0059820C xor ecx, ecx
loc_0059820E:
    Push(c, c.ecx);  // 0059820E push ecx
    c.eax = c.esp;  // 0059820F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00598211 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00598215 push ecx
    W32(c.eax, 0x2u);  // 00598216 mov dword ptr [eax], 0x02
    c.ecx = R32(c.ecx);  // 0059821C mov ecx, [ecx]
    c.eax = c.esp;  // 0059821E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00598220 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00598224 mov [eax], ecx
    CallAt(c, 0x00581A20, 0x0059822B);  // 00598226 call 0x00581A20
    Push(c, 0x3F400000u);  // 0059822B push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x00598235);  // 00598230 call 0x0011E4F0
    c.edx = R32(0x921E68u);  // 00598235 mov edx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 0059823B add esp, 0x08
    c.esi = c.esp;  // 0059823E mov esi, esp
    c.eax = 0x15u;  // 00598240 mov eax, 0x15
    Push(c, c.eax);  // 00598245 push eax
    c.ecx = 0x3u;  // 00598246 mov ecx, 0x03
    Push(c, c.ecx);  // 0059824B push ecx
    Push(c, c.ecx);  // 0059824C push ecx
    c.eax = c.esp;  // 0059824D mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059824F mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 00598252 mov [eax], edx
    CallAt(c, 0x00593690, 0x00598259);  // 00598254 call 0x00593690
    c.edx = R32(0x921E68u);  // 00598259 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059825F add esp, 0x0C
    c.esi = c.esp;  // 00598262 mov esi, esp
    c.eax = 0x16u;  // 00598264 mov eax, 0x16
    Push(c, c.eax);  // 00598269 push eax
    c.ecx = 0x3u;  // 0059826A mov ecx, 0x03
    Push(c, c.ecx);  // 0059826F push ecx
    Push(c, c.ecx);  // 00598270 push ecx
    c.eax = c.esp;  // 00598271 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 00598273 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 00598276 mov [eax], edx
    CallAt(c, 0x00593690, 0x0059827D);  // 00598278 call 0x00593690
    c.ecx = R32(c.esp + 0x3Cu);  // 0059827D mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x10u;  // 00598281 add esp, 0x10
    c.edi = Pop(c);  // 00598284 pop edi
    c.esi = Pop(c);  // 00598285 pop esi
    c.ebp = Pop(c);  // 00598286 pop ebp
    W32(c.fs_base, c.ecx);  // 00598287 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059828E pop ebx
    c.esp = c.esp + 0x28u;  // 0059828F add esp, 0x28
    return Ret(c);  // 00598292 ret
}

// BroLvl_liberator_BombTargetDestroyed_Wait_59C140 (0059C140): the texts script_origin, impact_bomb_ground,  DESTROYED, impact_bomb_lg_hit, flak stopped; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, ScrField_D8D2AA25_LIBEATOR, ScrHandle_GetString2B50, BroLvl_liberator_SendMessageC, DynArray_Resize4_PROLOGUE, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_Wait, ScrField_9EAB50E1_LIBEATOR, DynArray_ReserveString_PROLOGUE, ScrField_C51BB6D1_LIBEATOR, Scr_AddThreadImport; the script interface's 0x922928, 0x92216C, 0x9222F0, 0x9221DC, 0x922374, 0x9221A4, 0x922548; an SEH frame
void BroLvl_liberator_BombTargetDestroyed_Wait_59C140(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0059C140 push 0xFFFFFFFF
    Push(c, 0x34D0B0u);  // 0059C142 push 0x34D0B0
    c.eax = R32(c.fs_base);  // 0059C147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0059C14D push eax
    W32(c.fs_base, c.esp);  // 0059C14E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0059C155 push ecx
    c.eax = R32(0x921E54u);  // 0059C156 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.ebx);  // 0059C15D push ebx
    Push(c, c.esi);  // 0059C15E push esi
    Push(c, c.edi);  // 0059C15F push edi
    if (ua != 0) {  // 0059C160 jz 0x0059C167
        c.eax = c.eax + 0x4u;  // 0059C162 add eax, 0x04
        goto loc_0059C169;  // 0059C165 jmp 0x0059C169
    }
    c.eax = 0u;  // 0059C167 xor eax, eax
loc_0059C169:
    c.esi = R32(c.eax);  // 0059C169 mov esi, [eax]
    Push(c, 0x18u);  // 0059C16B push 0x18
    CallAt(c, R32(0x922928u), 0x0059C173);  // 0059C16D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059C173 add esp, 0x04
    if (c.eax != 0) {  // 0059C178 jz 0x0059C1A3
        W32(c.eax, 0x7F49E0u);  // 0059C17A mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x5670D0u);  // 0059C180 mov dword ptr [eax+0x04], 0x5670D0
        W32(c.eax + 0x8u, c.esi);  // 0059C187 mov [eax+0x08], esi
        c.edx = R32(c.esp + 0x28u);  // 0059C18A mov edx, [esp+0x28]
        c.ecx = c.eax + 0xCu;  // 0059C18E lea ecx, [eax+0x0C]
        W32(c.ecx, c.edx);  // 0059C191 mov [ecx], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0059C193 mov edx, [esp+0x2C]
        W32(c.ecx + 0x4u, c.edx);  // 0059C197 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x30u);  // 0059C19A mov edx, [esp+0x30]
        W32(c.ecx + 0x8u, c.edx);  // 0059C19E mov [ecx+0x08], edx
        goto loc_0059C1A5;  // 0059C1A1 jmp 0x0059C1A5
    }
    c.eax = 0u;  // 0059C1A3 xor eax, eax
loc_0059C1A5:
    Push(c, 0x0u);  // 0059C1A5 push 0x00
    Push(c, c.eax);  // 0059C1A7 push eax
    Push(c, c.esi);  // 0059C1A8 push esi
    Push(c, 0x0u);  // 0059C1A9 push 0x00
    Push(c, 0x0u);  // 0059C1AB push 0x00
    Push(c, 0x0u);  // 0059C1AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059C1B5);  // 0059C1AF call [0x0092216C]
    c.ebx = R32(c.esp + 0x3Cu);  // 0059C1B5 mov ebx, [esp+0x3C]
    Push(c, c.ebx);  // 0059C1B9 push ebx
    CallAt(c, 0x0011DB20, 0x0059C1BF);  // 0059C1BA call 0x0011DB20
    c.esi = c.eax;  // 0059C1BF mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0059C1C1 add esp, 0x1C
    if (c.esi == 0) {  // 0059C1C6 jnz 0x0059C1CD
        c.esi = 0x922E94u;  // 0059C1C8 mov esi, 0x922E94
    }
    Push(c, 0xD8D2AA25u);  // 0059C1CD push 0xD8D2AA25
    c.ecx = c.esi;  // 0059C1D2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059C1D9);  // 0059C1D4 call 0x0011DB70
    if (c.eax == 0) {  // 0059C1DB jnz 0x0059C1F7
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0059C1DD mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0059C1E2 mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 0059C1E6 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0059C1EA push ecx
        Push(c, 0xD8D2AA25u);  // 0059C1EB push 0xD8D2AA25
        c.ecx = c.esi;  // 0059C1F0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059C1F7);  // 0059C1F2 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0059C2BD;  // 0059C1FA jz 0x0059C2BD
    Push(c, 0x83AB88u);  // 0059C200 push 0x83AB88
    c.ecx = c.esp + 0x28u;  // 0059C205 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0059C20E);  // 0059C209 call 0x0011EB50
    Push(c, 0x0u);  // 0059C20E push 0x00
    c.edx = c.esp + 0x2Cu;  // 0059C210 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0059C214 push edx
    c.eax = c.esp + 0x2Cu;  // 0059C215 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0059C219 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0059C21A mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9222F0u), 0x0059C228);  // 0059C222 call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0059C228 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0059C22B add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 0059C22E lea ecx, [esp+0x24]
    c.esi = c.eax;  // 0059C232 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0059C234 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0059C23D);  // 0059C238 call 0x0011D640
    Push(c, 0x8075DCu);  // 0059C23D push 0x8075DC
    c.ecx = c.esp + 0x28u;  // 0059C242 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0059C24B);  // 0059C246 call 0x0011EB50
    Push(c, 0x0u);  // 0059C24B push 0x00
    Push(c, 0x0u);  // 0059C24D push 0x00
    Push(c, 0x0u);  // 0059C24F push 0x00
    c.ecx = c.esp + 0x30u;  // 0059C251 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0059C255 push ecx
    Push(c, c.esi);  // 0059C256 push esi
    W32(c.esp + 0x2Cu, 0x1u);  // 0059C257 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x0059C265);  // 0059C25F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0059C265 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0059C268 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.edi);  // 0059C26C mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0059C275);  // 0059C270 call 0x0011D640
    Push(c, 0xCu);  // 0059C275 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059C27D);  // 0059C277 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059C27D add esp, 0x04
    if (c.eax != 0) {  // 0059C282 jz 0x0059C296
        W32(c.eax, 0x7F5BA0u);  // 0059C284 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569CC0u);  // 0059C28A mov dword ptr [eax+0x04], 0x569CC0
        W32(c.eax + 0x8u, c.esi);  // 0059C291 mov [eax+0x08], esi
        goto loc_0059C298;  // 0059C294 jmp 0x0059C298
    }
    c.eax = 0u;  // 0059C296 xor eax, eax
loc_0059C298:
    Push(c, 0x0u);  // 0059C298 push 0x00
    Push(c, c.eax);  // 0059C29A push eax
    Push(c, c.esi);  // 0059C29B push esi
    Push(c, 0x0u);  // 0059C29C push 0x00
    Push(c, 0x0u);  // 0059C29E push 0x00
    Push(c, 0x0u);  // 0059C2A0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059C2A8);  // 0059C2A2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059C2A8 add esp, 0x18
    c.ecx = R32(c.esp + 0x10u);  // 0059C2AB mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0059C2AF mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0059C2B6 pop edi
    c.esi = Pop(c);  // 0059C2B7 pop esi
    c.ebx = Pop(c);  // 0059C2B8 pop ebx
    c.esp = c.esp + 0x10u;  // 0059C2B9 add esp, 0x10
    return Ret(c);  // 0059C2BC ret
loc_0059C2BD:
    Push(c, c.ecx);  // 0059C2BD push ecx
    c.eax = c.esp;  // 0059C2BE mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0059C2C0 mov [esp+0x10], esp
    W32(c.eax, c.ebx);  // 0059C2C4 mov [eax], ebx
    CallAt(c, 0x0056B7B0, 0x0059C2CB);  // 0059C2C6 call 0x0056B7B0
    W8(c.eax, uint8_t(0x1u));  // 0059C2CB mov byte ptr [eax], 0x01
    c.eax = R32(0x921E54u);  // 0059C2CE mov eax, [0x00921E54]
    c.edx = R32(c.eax + 0xA50u);  // 0059C2D3 mov edx, [eax+0xA50]
    c.esp = c.esp + 0x4u;  // 0059C2D9 add esp, 0x04
    c.edx = c.edx + 1u;  // 0059C2DC inc edx
    W32(c.eax + 0xA50u, c.edx);  // 0059C2DD mov [eax+0xA50], edx
    c.edx = R32(0x921E54u);  // 0059C2E3 mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xB68u)));  // 0059C2E9 mov al, byte ptr [edx+0xB68]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0059C2EF or edi, 0xFFFFFFFF
    if ((c.eax & 0xFF) != 0) {  // 0059C2F4 jz 0x0059C327
        c.eax = c.esp + 0xCu;  // 0059C2F6 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0059C2FA push eax
        c.ecx = c.esp + 0x28u;  // 0059C2FB lea ecx, [esp+0x28]
        CallAt(c, 0x00119EF0, 0x0059C304);  // 0059C2FF call 0x00119EF0
        Push(c, 0x8075D0u);  // 0059C304 push 0x8075D0
        Push(c, c.eax);  // 0059C309 push eax
        W32(c.esp + 0x20u, 0x2u);  // 0059C30A mov dword ptr [esp+0x20], 0x02
        CallAt(c, 0x005B48D0, 0x0059C317);  // 0059C312 call 0x005B48D0
        c.esp = c.esp + 0x8u;  // 0059C317 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 0059C31A lea ecx, [esp+0x0C]
        W32(c.esp + 0x18u, c.edi);  // 0059C31E mov [esp+0x18], edi
        CallAt(c, 0x0011D640, 0x0059C327);  // 0059C322 call 0x0011D640
    }
    Push(c, 0x807590u);  // 0059C327 push 0x807590
    c.ecx = c.esp + 0x28u;  // 0059C32C lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0059C335);  // 0059C330 call 0x0011EB50
    Push(c, 0x0u);  // 0059C335 push 0x00
    Push(c, 0x0u);  // 0059C337 push 0x00
    Push(c, 0x0u);  // 0059C339 push 0x00
    c.ecx = c.esp + 0x30u;  // 0059C33B lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0059C33F push ecx
    Push(c, c.ebx);  // 0059C340 push ebx
    W32(c.esp + 0x2Cu, 0x3u);  // 0059C341 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221DCu), 0x0059C34F);  // 0059C349 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0059C34F add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0059C352 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.edi);  // 0059C356 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0059C35F);  // 0059C35A call 0x0011D640
    Push(c, 0x83AB88u);  // 0059C35F push 0x83AB88
    c.ecx = c.esp + 0x28u;  // 0059C364 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0059C36D);  // 0059C368 call 0x0011EB50
    Push(c, 0x0u);  // 0059C36D push 0x00
    c.edx = c.esp + 0x2Cu;  // 0059C36F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0059C373 push edx
    c.eax = c.esp + 0x2Cu;  // 0059C374 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0059C378 push eax
    W32(c.esp + 0x24u, 0x4u);  // 0059C379 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x9222F0u), 0x0059C387);  // 0059C381 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0059C387 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 0059C38A lea ecx, [esp+0x24]
    c.esi = c.eax;  // 0059C38E mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0059C390 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0059C399);  // 0059C394 call 0x0011D640
    Push(c, 0x8075DCu);  // 0059C399 push 0x8075DC
    c.ecx = c.esp + 0x28u;  // 0059C39E lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0059C3A7);  // 0059C3A2 call 0x0011EB50
    Push(c, 0x0u);  // 0059C3A7 push 0x00
    Push(c, 0x0u);  // 0059C3A9 push 0x00
    Push(c, 0x0u);  // 0059C3AB push 0x00
    c.ecx = c.esp + 0x30u;  // 0059C3AD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0059C3B1 push ecx
    Push(c, c.esi);  // 0059C3B2 push esi
    W32(c.esp + 0x2Cu, 0x5u);  // 0059C3B3 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x9221DCu), 0x0059C3C1);  // 0059C3BB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0059C3C1 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0059C3C4 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.edi);  // 0059C3C8 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0059C3D1);  // 0059C3CC call 0x0011D640
    Push(c, 0xCu);  // 0059C3D1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059C3D9);  // 0059C3D3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059C3D9 add esp, 0x04
    if (c.eax != 0) {  // 0059C3DE jz 0x0059C3F2
        W32(c.eax, 0x7F5BA0u);  // 0059C3E0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569CC0u);  // 0059C3E6 mov dword ptr [eax+0x04], 0x569CC0
        W32(c.eax + 0x8u, c.esi);  // 0059C3ED mov [eax+0x08], esi
        goto loc_0059C3F4;  // 0059C3F0 jmp 0x0059C3F4
    }
    c.eax = 0u;  // 0059C3F2 xor eax, eax
loc_0059C3F4:
    Push(c, 0x0u);  // 0059C3F4 push 0x00
    Push(c, c.eax);  // 0059C3F6 push eax
    Push(c, c.esi);  // 0059C3F7 push esi
    Push(c, 0x0u);  // 0059C3F8 push 0x00
    Push(c, 0x0u);  // 0059C3FA push 0x00
    Push(c, 0x0u);  // 0059C3FC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059C404);  // 0059C3FE call [0x0092216C]
    Push(c, c.ebx);  // 0059C404 push ebx
    CallAt(c, 0x0011DB20, 0x0059C40A);  // 0059C405 call 0x0011DB20
    c.esi = c.eax;  // 0059C40A mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0059C40C add esp, 0x1C
    if (c.esi == 0) {  // 0059C411 jnz 0x0059C418
        c.esi = 0x922E94u;  // 0059C413 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 0059C418 push 0xC51BB6D1
    c.ecx = c.esi;  // 0059C41D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059C424);  // 0059C41F call 0x0011DB70
    if (c.eax == 0) {  // 0059C426 jnz 0x0059C43A
        c.eax = R32(0x922EC0u);  // 0059C428 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059C42D push eax
        Push(c, 0xC51BB6D1u);  // 0059C42E push 0xC51BB6D1
        c.ecx = c.esi;  // 0059C433 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059C43A);  // 0059C435 call 0x0011EA10
    }
    c.edi = R32(0x921E54u);  // 0059C43A mov edi, [0x00921E54]
    c.esi = R32(c.eax);  // 0059C440 mov esi, [eax]
    c.eax = R32(c.edi + 0x90Cu);  // 0059C442 mov eax, [edi+0x90C]
    c.edi = c.edi + 0x904u;  // 0059C448 add edi, 0x904
    if (c.esi >= c.eax) {  // 0059C450 jb 0x0059C461
        c.eax = c.esi + 0x4u;  // 0059C452 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0059C455 push eax
        c.ecx = c.esi + 0x1u;  // 0059C456 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0059C459 push ecx
        c.ecx = c.edi;  // 0059C45A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0059C461);  // 0059C45C call 0x0045CAD0
    }
    c.edx = R32(c.edi);  // 0059C461 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0059C463 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0059C466 mov eax, [eax]
    Push(c, c.eax);  // 0059C468 push eax
    CallAt(c, R32(0x922374u), 0x0059C46F);  // 0059C469 call [0x00922374]
    c.esp = c.esp + 0x4u;  // 0059C46F add esp, 0x04
    if (c.esi == 0x5u) {  // 0059C475 jnz 0x0059C4C6
        c.eax = R32(0x921E54u);  // 0059C477 mov eax, [0x00921E54]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 0059C47C mov cl, byte ptr [eax+0xB68]
        if ((c.ecx & 0xFF) != 0) {  // 0059C484 jz 0x0059C498
            Push(c, 0x8075C0u);  // 0059C486 push 0x8075C0
            CallAt(c, 0x005B45B0, 0x0059C490);  // 0059C48B call 0x005B45B0
            c.eax = R32(0x921E54u);  // 0059C490 mov eax, [0x00921E54]
            c.esp = c.esp + 0x4u;  // 0059C495 add esp, 0x04
        }
        c.esi = R32(c.eax + 0xAA8u);  // 0059C498 mov esi, [eax+0xAA8]
        Push(c, 0x25C2CCF0u);  // 0059C49E push 0x25C2CCF0
        c.esi = c.esi - 1u;  // 0059C4A3 dec esi
        Push(c, c.ebx);  // 0059C4A4 push ebx
        W32(c.eax + 0xAA8u, c.esi);  // 0059C4A5 mov [eax+0xAA8], esi
        CallAt(c, R32(0x9221A4u), 0x0059C4B1);  // 0059C4AB call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0059C4B1 add esp, 0x08
        c.ecx = R32(c.esp + 0x10u);  // 0059C4B4 mov ecx, [esp+0x10]
        W32(c.fs_base, c.ecx);  // 0059C4B8 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0059C4BF pop edi
        c.esi = Pop(c);  // 0059C4C0 pop esi
        c.ebx = Pop(c);  // 0059C4C1 pop ebx
        c.esp = c.esp + 0x10u;  // 0059C4C2 add esp, 0x10
        return Ret(c);  // 0059C4C5 ret
    }
    Push(c, 0x3ECCCCCDu);  // 0059C4C6 push 0x3ECCCCCD
    CallAt(c, 0x0011E4F0, 0x0059C4D0);  // 0059C4CB call 0x0011E4F0
    c.eax = c.esp;  // 0059C4D0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0059C4D2 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 0059C4D6 mov [eax], ebx
    CallAt(c, 0x0056B770, 0x0059C4DD);  // 0059C4D8 call 0x0056B770
    c.edi = R32(0x921E54u);  // 0059C4DD mov edi, [0x00921E54]
    c.esi = R32(c.eax);  // 0059C4E3 mov esi, [eax]
    c.eax = R32(c.edi + 0x854u);  // 0059C4E5 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 0059C4EB add edi, 0x84C
    c.esi = c.esi + 0x7u;  // 0059C4F1 add esi, 0x07
    c.esp = c.esp + 0x4u;  // 0059C4F4 add esp, 0x04
    if (c.esi >= c.eax) {  // 0059C4F9 jb 0x0059C50A
        c.edx = c.esi + 0x4u;  // 0059C4FB lea edx, [esi+0x04]
        Push(c, c.edx);  // 0059C4FE push edx
        c.eax = c.esi + 0x1u;  // 0059C4FF lea eax, [esi+0x01]
        Push(c, c.eax);  // 0059C502 push eax
        c.ecx = c.edi;  // 0059C503 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0059C50A);  // 0059C505 call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 0059C50A mov ecx, [edi]
    c.esi = c.ecx + c.esi * 4;  // 0059C50C lea esi, [ecx+esi*4]
    Push(c, 0x0u);  // 0059C50F push 0x00
    Push(c, c.esi);  // 0059C511 push esi
    Push(c, c.ebx);  // 0059C512 push ebx
    CallAt(c, R32(0x922548u), 0x0059C519);  // 0059C513 call [0x00922548]
    c.esp = c.esp + 0x8u;  // 0059C519 add esp, 0x08
    c.eax = c.esp;  // 0059C51C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0059C51E mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 0059C522 mov [eax], ebx
    CallAt(c, 0x0056AED0, 0x0059C529);  // 0059C524 call 0x0056AED0
    c.ecx = R32(c.eax);  // 0059C529 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0059C52B add esp, 0x04
    if (c.ecx != 0x2u) goto loc_0059C563;  // 0059C531 jnz 0x0059C563
    c.eax = R32(0x921E54u);  // 0059C533 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0059C53A jz 0x0059C541
        c.eax = c.eax + 0x4u;  // 0059C53C add eax, 0x04
        goto loc_0059C543;  // 0059C53F jmp 0x0059C543
    }
    c.eax = 0u;  // 0059C541 xor eax, eax
loc_0059C543:
    c.edx = R32(c.eax);  // 0059C543 mov edx, [eax]
    Push(c, c.ecx);  // 0059C545 push ecx
    c.ecx = c.esp;  // 0059C546 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0059C548 mov [esp+0x28], esp
    Push(c, 0x5996A0u);  // 0059C54C push 0x5996A0
    Push(c, 0x0u);  // 0059C551 push 0x00
    Push(c, 0x0u);  // 0059C553 push 0x00
    Push(c, 0x0u);  // 0059C555 push 0x00
    Push(c, 0x0u);  // 0059C557 push 0x00
    W32(c.ecx, c.edx);  // 0059C559 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0059C560);  // 0059C55B call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059C560 add esp, 0x18
loc_0059C563:
    c.ecx = R32(c.esp + 0x10u);  // 0059C563 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0059C567 pop edi
    c.esi = Pop(c);  // 0059C568 pop esi
    W32(c.fs_base, c.ecx);  // 0059C569 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059C570 pop ebx
    c.esp = c.esp + 0x10u;  // 0059C571 add esp, 0x10
    return Ret(c);  // 0059C574 ret
}

// BroLvl_liberator_BombTargetDamaged_Wait_59C8A0 (0059C8A0): a piece of BroLvl_liberator_BombTargetDamaged (+0x320); the texts cl_run, cl_disable_ads, gela, MX_LIB04_Ending; calls Scr_Wait, BroLvl_libeator_PlayDialogArray_StartThread_ent_ent_ent_KASSPASS, Scr_AddThreadImport, ScriptString_FromText, ScriptString_Release, BroLvl_liberator_PlayDialogArray; the script interface's 0x9221A4, 0x9222E4, 0x9222E8, 0x92250C, 0x9227A8, 0x922434, 0x922308, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_BombTargetDamaged_Wait_59C8A0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0059C8A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0059C8A6 push 0xFFFFFFFF
    Push(c, 0x34D104u);  // 0059C8A8 push 0x34D104
    Push(c, c.eax);  // 0059C8AD push eax
    c.eax = R32(0x921E54u);  // 0059C8AE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 0059C8B3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x95Cu)));  // 0059C8BA mov cl, byte ptr [eax+0x95C]
    c.esp = c.esp - 0x14u;  // 0059C8C0 sub esp, 0x14
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 0059C8C5 push esi
    if (ua != 0) goto loc_0059CDB1;  // 0059C8C6 jnz 0x0059CDB1
    W8(c.eax + 0x95Cu, uint8_t(0x1u));  // 0059C8CC mov byte ptr [eax+0x95C], 0x01
    c.eax = R32(0x921E54u);  // 0059C8D3 mov eax, [0x00921E54]
    c.esi = 0u;  // 0059C8D8 xor esi, esi
    if (c.eax != c.esi) {  // 0059C8DC jz 0x0059C8E3
        c.eax = c.eax + 0x4u;  // 0059C8DE add eax, 0x04
        goto loc_0059C8E5;  // 0059C8E1 jmp 0x0059C8E5
    }
    c.eax = 0u;  // 0059C8E3 xor eax, eax
loc_0059C8E5:
    c.eax = R32(c.eax);  // 0059C8E5 mov eax, [eax]
    Push(c, 0x8FC630C1u);  // 0059C8E7 push 0x8FC630C1
    Push(c, c.eax);  // 0059C8EC push eax
    CallAt(c, R32(0x9221A4u), 0x0059C8F3);  // 0059C8ED call [0x009221A4]
    Push(c, 0x82E058u);  // 0059C8F3 push 0x82E058
    Push(c, 0x82C538u);  // 0059C8F8 push 0x82C538
    CallAt(c, R32(0x9222E4u), 0x0059C903);  // 0059C8FD call [0x009222E4]
    Push(c, c.esi);  // 0059C903 push esi
    Push(c, 0x834394u);  // 0059C904 push 0x834394
    CallAt(c, R32(0x9222E8u), 0x0059C90F);  // 0059C909 call [0x009222E8]
    c.eax = R32(0x921E54u);  // 0059C90F mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059C914 add esp, 0x18
    if (c.eax != c.esi) {  // 0059C919 jz 0x0059C920
        c.eax = c.eax + 0x4u;  // 0059C91B add eax, 0x04
        goto loc_0059C922;  // 0059C91E jmp 0x0059C922
    }
    c.eax = 0u;  // 0059C920 xor eax, eax
loc_0059C922:
    c.eax = R32(c.eax);  // 0059C922 mov eax, [eax]
    Push(c, 0xDADE08F3u);  // 0059C924 push 0xDADE08F3
    Push(c, c.eax);  // 0059C929 push eax
    CallAt(c, R32(0x9221A4u), 0x0059C930);  // 0059C92A call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0059C930 mov eax, [0x00921E54]
    Push(c, 0x3F000000u);  // 0059C935 push 0x3F000000
    W32(c.eax + 0xAA8u, c.esi);  // 0059C93A mov [eax+0xAA8], esi
    CallAt(c, 0x0011E4F0, 0x0059C945);  // 0059C940 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 0059C945 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8A5u)));  // 0059C94A mov cl, byte ptr [eax+0x8A5]
    c.esp = c.esp + 0xCu;  // 0059C950 add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) goto loc_0059CA4A;  // 0059C955 jnz 0x0059CA4A
    if (R32(c.eax + 0xA50u) != c.esi) goto loc_0059CA4A;  // 0059C961 jnz 0x0059CA4A
    c.edx = R32(c.eax + 0x4u);  // 0059C967 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 0059C96A push ecx
    c.ecx = c.esp;  // 0059C96B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0059C96D mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 0059C971 mov [ecx], edx
    CallAt(c, 0x00599720, 0x0059C978);  // 0059C973 call 0x00599720
    c.eax = R32(0x921E54u);  // 0059C978 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0059C97D add esp, 0x04
    if (c.eax != c.esi) {  // 0059C982 jz 0x0059C989
        c.ecx = c.eax + 0x4u;  // 0059C984 lea ecx, [eax+0x04]
        goto loc_0059C98B;  // 0059C987 jmp 0x0059C98B
    }
    c.ecx = 0u;  // 0059C989 xor ecx, ecx
loc_0059C98B:
    Push(c, c.ecx);  // 0059C98B push ecx
    c.ecx = R32(c.ecx);  // 0059C98C mov ecx, [ecx]
    c.eax = c.esp;  // 0059C98E mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0059C990 mov [esp+0x08], esp
    Push(c, 0x569250u);  // 0059C994 push 0x569250
    Push(c, c.esi);  // 0059C999 push esi
    Push(c, c.esi);  // 0059C99A push esi
    Push(c, c.esi);  // 0059C99B push esi
    Push(c, c.esi);  // 0059C99C push esi
    W32(c.eax, c.ecx);  // 0059C99D mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0059C9A4);  // 0059C99F call 0x0011A910
    c.edx = R32(0x921E54u);  // 0059C9A4 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA20u);  // 0059C9AA mov eax, [edx+0xA20]
    Push(c, c.eax);  // 0059C9B0 push eax
    CallAt(c, R32(0x92250Cu), 0x0059C9B7);  // 0059C9B1 call [0x0092250C]
    LoadSS(c, 0, R32(0x83EF18u));  // 0059C9B7 movss xmm0, dword ptr [0x0083EF18]
    c.eax = R32(0x921E54u);  // 0059C9BF mov eax, [0x00921E54]
    Push(c, c.esi);  // 0059C9C4 push esi
    Push(c, 0x40400000u);  // 0059C9C5 push 0x40400000
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0059C9CA movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 0059C9D0 xorps xmm0, xmm0
    Push(c, 0x40E00000u);  // 0059C9D3 push 0x40E00000
    c.ecx = c.esp + 0x34u;  // 0059C9D8 lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0059C9DC movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0059C9E2 movss [esp+0x3C], xmm0
    c.eax = R32(c.eax + 0xA20u);  // 0059C9E8 mov eax, [eax+0xA20]
    Push(c, c.ecx);  // 0059C9EE push ecx
    Push(c, c.eax);  // 0059C9EF push eax
    CallAt(c, R32(0x9227A8u), 0x0059C9F6);  // 0059C9F0 call [0x009227A8]
    c.eax = R32(0x921E54u);  // 0059C9F6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x30u;  // 0059C9FB add esp, 0x30
    if (c.eax != c.esi) {  // 0059CA00 jz 0x0059CA07
        c.eax = c.eax + 0x4u;  // 0059CA02 add eax, 0x04
        goto loc_0059CA09;  // 0059CA05 jmp 0x0059CA09
    }
    c.eax = 0u;  // 0059CA07 xor eax, eax
loc_0059CA09:
    c.eax = R32(c.eax);  // 0059CA09 mov eax, [eax]
    Push(c, 0x25C2CCF0u);  // 0059CA0B push 0x25C2CCF0
    Push(c, c.eax);  // 0059CA10 push eax
    CallAt(c, R32(0x9221A4u), 0x0059CA17);  // 0059CA11 call [0x009221A4]
    Push(c, 0x40000000u);  // 0059CA17 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0059CA21);  // 0059CA1C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0059CA21 add esp, 0x0C
    Push(c, 0x82BC34u);  // 0059CA24 push 0x82BC34
    c.ecx = c.esp + 0x8u;  // 0059CA29 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0059CA32);  // 0059CA2D call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0059CA32 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0059CA36 push edx
    W32(c.esp + 0x24u, c.esi);  // 0059CA37 mov [esp+0x24], esi
    CallAt(c, R32(0x922434u), 0x0059CA41);  // 0059CA3B call [0x00922434]
    c.ecx = c.esp + 0x8u;  // 0059CA41 lea ecx, [esp+0x08]
    goto loc_0059CDA1;  // 0059CA45 jmp 0x0059CDA1
loc_0059CA4A:
    Push(c, 0x807618u);  // 0059CA4A push 0x807618
    c.ecx = c.esp + 0x8u;  // 0059CA4F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0059CA58);  // 0059CA53 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0059CA58 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0059CA5C push eax
    W32(c.esp + 0x24u, 0x1u);  // 0059CA5D mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922308u), 0x0059CA6B);  // 0059CA65 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 0059CA6B add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0059CA6E lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0059CA72 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059CA7F);  // 0059CA7A call 0x0011D640
    c.edx = R32(0x921E68u);  // 0059CA7F mov edx, [0x00921E68]
    c.ecx = 0x4u;  // 0059CA85 mov ecx, 0x04
    Push(c, c.ecx);  // 0059CA8A push ecx
    c.esi = c.esp;  // 0059CA8B mov esi, esp
    c.eax = 0x2u;  // 0059CA8D mov eax, 0x02
    Push(c, c.eax);  // 0059CA92 push eax
    Push(c, c.ecx);  // 0059CA93 push ecx
    Push(c, c.ecx);  // 0059CA94 push ecx
    c.eax = c.esp;  // 0059CA95 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059CA97 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059CA9A mov [eax], edx
    CallAt(c, 0x00593690, 0x0059CAA1);  // 0059CA9C call 0x00593690
    c.edx = R32(0x921E68u);  // 0059CAA1 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059CAA7 add esp, 0x0C
    c.esi = c.esp;  // 0059CAAA mov esi, esp
    c.eax = 0xBu;  // 0059CAAC mov eax, 0x0B
    Push(c, c.eax);  // 0059CAB1 push eax
    c.ecx = 0x7u;  // 0059CAB2 mov ecx, 0x07
    Push(c, c.ecx);  // 0059CAB7 push ecx
    Push(c, c.ecx);  // 0059CAB8 push ecx
    c.eax = c.esp;  // 0059CAB9 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059CABB mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059CABE mov [eax], edx
    CallAt(c, 0x00593690, 0x0059CAC5);  // 0059CAC0 call 0x00593690
    c.edx = R32(0x921E68u);  // 0059CAC5 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059CACB add esp, 0x0C
    c.esi = c.esp;  // 0059CACE mov esi, esp
    c.eax = 0x4u;  // 0059CAD0 mov eax, 0x04
    Push(c, c.eax);  // 0059CAD5 push eax
    c.ecx = 0x8u;  // 0059CAD6 mov ecx, 0x08
    Push(c, c.ecx);  // 0059CADB push ecx
    Push(c, c.ecx);  // 0059CADC push ecx
    c.eax = c.esp;  // 0059CADD mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059CADF mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059CAE2 mov [eax], edx
    CallAt(c, 0x00593690, 0x0059CAE9);  // 0059CAE4 call 0x00593690
    c.edx = R32(0x921E68u);  // 0059CAE9 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059CAEF add esp, 0x0C
    c.esi = c.esp;  // 0059CAF2 mov esi, esp
    c.eax = 0x5u;  // 0059CAF4 mov eax, 0x05
    Push(c, c.eax);  // 0059CAF9 push eax
    c.ecx = 0x8u;  // 0059CAFA mov ecx, 0x08
    Push(c, c.ecx);  // 0059CAFF push ecx
    Push(c, c.ecx);  // 0059CB00 push ecx
    c.eax = c.esp;  // 0059CB01 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059CB03 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059CB06 mov [eax], edx
    CallAt(c, 0x00593690, 0x0059CB0D);  // 0059CB08 call 0x00593690
    c.edx = R32(0x921E68u);  // 0059CB0D mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059CB13 add esp, 0x0C
    c.esi = c.esp;  // 0059CB16 mov esi, esp
    c.eax = 0x6u;  // 0059CB18 mov eax, 0x06
    Push(c, c.eax);  // 0059CB1D push eax
    c.ecx = 0x8u;  // 0059CB1E mov ecx, 0x08
    Push(c, c.ecx);  // 0059CB23 push ecx
    Push(c, c.ecx);  // 0059CB24 push ecx
    c.eax = c.esp;  // 0059CB25 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059CB27 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059CB2A mov [eax], edx
    CallAt(c, 0x00593690, 0x0059CB31);  // 0059CB2C call 0x00593690
    c.edx = R32(0x921E68u);  // 0059CB31 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059CB37 add esp, 0x0C
    c.esi = c.esp;  // 0059CB3A mov esi, esp
    c.eax = 0x7u;  // 0059CB3C mov eax, 0x07
    c.ecx = 0x8u;  // 0059CB41 mov ecx, 0x08
    Push(c, c.eax);  // 0059CB46 push eax
    Push(c, c.ecx);  // 0059CB47 push ecx
    W8(c.esi, uint8_t(0x1u));  // 0059CB48 mov byte ptr [esi], 0x01
    Push(c, c.ecx);  // 0059CB4B push ecx
    c.eax = c.esp;  // 0059CB4C mov eax, esp
    W32(c.eax, c.edx);  // 0059CB4E mov [eax], edx
    CallAt(c, 0x00593690, 0x0059CB55);  // 0059CB50 call 0x00593690
    c.ecx = R32(0x921E54u);  // 0059CB55 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xDD4u);  // 0059CB5B mov eax, [ecx+0xDD4]
    c.edx = 0u;  // 0059CB61 xor edx, edx
    c.esp = c.esp + 0x10u;  // 0059CB63 add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 0059CB69 setnle dl
    c.eax = c.edx;  // 0059CB6C mov eax, edx
    if (c.eax == 0) goto loc_0059CBDE;  // 0059CB70 jz 0x0059CBDE
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8A5u)));  // 0059CB72 mov al, byte ptr [ecx+0x8A5]
    if ((c.eax & 0xFF) == 0) goto loc_0059CBDE;  // 0059CB7A jz 0x0059CBDE
    c.eax = R32(c.ecx + 0xA50u);  // 0059CB7C mov eax, [ecx+0xA50]
    c.edx = 0u;  // 0059CB82 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0059CB86 setnle dl
    c.eax = c.edx;  // 0059CB89 mov eax, edx
    if (c.eax == 0) goto loc_0059CBDE;  // 0059CB8D jz 0x0059CBDE
    c.edx = R32(0x921E68u);  // 0059CB8F mov edx, [0x00921E68]
    c.ecx = 0x7u;  // 0059CB95 mov ecx, 0x07
    Push(c, c.ecx);  // 0059CB9A push ecx
    c.esi = c.esp;  // 0059CB9B mov esi, esp
    c.eax = 0xCu;  // 0059CB9D mov eax, 0x0C
    Push(c, c.eax);  // 0059CBA2 push eax
    Push(c, c.ecx);  // 0059CBA3 push ecx
    Push(c, c.ecx);  // 0059CBA4 push ecx
    c.eax = c.esp;  // 0059CBA5 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059CBA7 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059CBAA mov [eax], edx
    CallAt(c, 0x00593690, 0x0059CBB1);  // 0059CBAC call 0x00593690
    c.edx = R32(0x921E68u);  // 0059CBB1 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059CBB7 add esp, 0x0C
    c.esi = c.esp;  // 0059CBBA mov esi, esp
    c.eax = 0xEu;  // 0059CBBC mov eax, 0x0E
    Push(c, c.eax);  // 0059CBC1 push eax
    c.ecx = 0x7u;  // 0059CBC2 mov ecx, 0x07
    Push(c, c.ecx);  // 0059CBC7 push ecx
    Push(c, c.ecx);  // 0059CBC8 push ecx
    c.eax = c.esp;  // 0059CBC9 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059CBCB mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059CBCE mov [eax], edx
    CallAt(c, 0x00593690, 0x0059CBD5);  // 0059CBD0 call 0x00593690
    c.ecx = R32(0x921E54u);  // 0059CBD5 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0059CBDB add esp, 0x10
loc_0059CBDE:
    c.eax = R32(c.ecx + 0x98Cu);  // 0059CBDE mov eax, [ecx+0x98C]
    c.edx = 0u;  // 0059CBE4 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x18u)) ? 1u : 0u);  // 0059CBE9 setnle dl
    c.eax = c.edx;  // 0059CBEC mov eax, edx
    if (c.eax != 0) {  // 0059CBF0 jz 0x0059CC1D
        c.edx = R32(0x921E68u);  // 0059CBF2 mov edx, [0x00921E68]
        c.ecx = 0x7u;  // 0059CBF8 mov ecx, 0x07
        Push(c, c.ecx);  // 0059CBFD push ecx
        c.esi = c.esp;  // 0059CBFE mov esi, esp
        c.eax = 0xDu;  // 0059CC00 mov eax, 0x0D
        Push(c, c.eax);  // 0059CC05 push eax
        Push(c, c.ecx);  // 0059CC06 push ecx
        Push(c, c.ecx);  // 0059CC07 push ecx
        c.eax = c.esp;  // 0059CC08 mov eax, esp
        W8(c.esi, uint8_t(0x1u));  // 0059CC0A mov byte ptr [esi], 0x01
        W32(c.eax, c.edx);  // 0059CC0D mov [eax], edx
        CallAt(c, 0x00593690, 0x0059CC14);  // 0059CC0F call 0x00593690
        c.ecx = R32(0x921E54u);  // 0059CC14 mov ecx, [0x00921E54]
        c.esp = c.esp + 0x10u;  // 0059CC1A add esp, 0x10
    }
    if (R32(c.ecx + 0xDD4u) == 0x3u) {  // 0059CC24 jnz 0x0059CC30
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8A5u)));  // 0059CC26 mov al, byte ptr [ecx+0x8A5]
        if ((c.eax & 0xFF) != 0) goto loc_0059CC6C;  // 0059CC2E jnz 0x0059CC6C
    }
    c.eax = R32(c.ecx + 0x98Cu);  // 0059CC30 mov eax, [ecx+0x98C]
    c.edx = 0u;  // 0059CC36 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x19u)) ? 1u : 0u);  // 0059CC3B setl dl
    c.eax = c.edx;  // 0059CC3E mov eax, edx
    if (c.eax == 0) goto loc_0059CC6C;  // 0059CC42 jz 0x0059CC6C
    c.edx = R32(0x921E68u);  // 0059CC44 mov edx, [0x00921E68]
    c.eax = 0x8u;  // 0059CC4A mov eax, 0x08
    c.ecx = c.eax;  // 0059CC4F mov ecx, eax
    Push(c, c.ecx);  // 0059CC51 push ecx
    c.esi = c.esp;  // 0059CC52 mov esi, esp
    Push(c, c.eax);  // 0059CC54 push eax
    Push(c, c.ecx);  // 0059CC55 push ecx
    Push(c, c.ecx);  // 0059CC56 push ecx
    c.eax = c.esp;  // 0059CC57 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059CC59 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059CC5C mov [eax], edx
    CallAt(c, 0x00593690, 0x0059CC63);  // 0059CC5E call 0x00593690
    c.ecx = R32(0x921E54u);  // 0059CC63 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0059CC69 add esp, 0x10
loc_0059CC6C:
    if (c.ecx != 0) {  // 0059CC6E jz 0x0059CC75
        c.eax = c.ecx + 0x4u;  // 0059CC70 lea eax, [ecx+0x04]
        goto loc_0059CC77;  // 0059CC73 jmp 0x0059CC77
    }
    c.eax = 0u;  // 0059CC75 xor eax, eax
loc_0059CC77:
    c.eax = R32(c.eax);  // 0059CC77 mov eax, [eax]
    Push(c, 0x25C2CCF0u);  // 0059CC79 push 0x25C2CCF0
    Push(c, c.eax);  // 0059CC7E push eax
    CallAt(c, R32(0x9221A4u), 0x0059CC85);  // 0059CC7F call [0x009221A4]
    c.esi = R32(0x921E68u);  // 0059CC85 mov esi, [0x00921E68]
    Push(c, 0x14u);  // 0059CC8B push 0x14
    CallAt(c, R32(0x922928u), 0x0059CC93);  // 0059CC8D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0059CC93 add esp, 0x0C
    if (c.eax != 0) {  // 0059CC98 jz 0x0059CCBA
        W32(c.eax, 0x7FFB9Cu);  // 0059CC9A mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x597C00u);  // 0059CCA0 mov dword ptr [eax+0x04], 0x597C00
        W32(c.eax + 0x8u, c.esi);  // 0059CCA7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x8u);  // 0059CCAA mov dword ptr [eax+0x0C], 0x08
        W32(c.eax + 0x10u, 0x9u);  // 0059CCB1 mov dword ptr [eax+0x10], 0x09
        goto loc_0059CCBC;  // 0059CCB8 jmp 0x0059CCBC
    }
    c.eax = 0u;  // 0059CCBA xor eax, eax
loc_0059CCBC:
    Push(c, 0x0u);  // 0059CCBC push 0x00
    Push(c, c.eax);  // 0059CCBE push eax
    Push(c, c.esi);  // 0059CCBF push esi
    Push(c, 0x0u);  // 0059CCC0 push 0x00
    Push(c, 0x0u);  // 0059CCC2 push 0x00
    Push(c, 0x0u);  // 0059CCC4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059CCCC);  // 0059CCC6 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 0059CCCC mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059CCD1 add esp, 0x18
    if (c.eax != 0) {  // 0059CCD6 jz 0x0059CCDD
        c.eax = c.eax + 0x4u;  // 0059CCD8 add eax, 0x04
        goto loc_0059CCDF;  // 0059CCDB jmp 0x0059CCDF
    }
    c.eax = 0u;  // 0059CCDD xor eax, eax
loc_0059CCDF:
    c.esi = R32(c.eax);  // 0059CCDF mov esi, [eax]
    Push(c, 0xCu);  // 0059CCE1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059CCE9);  // 0059CCE3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059CCE9 add esp, 0x04
    if (c.eax != 0) {  // 0059CCEE jz 0x0059CD02
        W32(c.eax, 0x7F5BA0u);  // 0059CCF0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569250u);  // 0059CCF6 mov dword ptr [eax+0x04], 0x569250
        W32(c.eax + 0x8u, c.esi);  // 0059CCFD mov [eax+0x08], esi
        goto loc_0059CD04;  // 0059CD00 jmp 0x0059CD04
    }
    c.eax = 0u;  // 0059CD02 xor eax, eax
loc_0059CD04:
    Push(c, 0x0u);  // 0059CD04 push 0x00
    Push(c, c.eax);  // 0059CD06 push eax
    Push(c, c.esi);  // 0059CD07 push esi
    Push(c, 0x0u);  // 0059CD08 push 0x00
    Push(c, 0x0u);  // 0059CD0A push 0x00
    Push(c, 0x0u);  // 0059CD0C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059CD14);  // 0059CD0E call [0x0092216C]
    c.eax = R32(0x921E54u);  // 0059CD14 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA20u);  // 0059CD19 mov eax, [eax+0xA20]
    Push(c, c.eax);  // 0059CD1F push eax
    CallAt(c, R32(0x92250Cu), 0x0059CD26);  // 0059CD20 call [0x0092250C]
    LoadSS(c, 0, R32(0x83EF18u));  // 0059CD26 movss xmm0, dword ptr [0x0083EF18]
    c.ecx = R32(0x921E54u);  // 0059CD2E mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 0059CD34 push 0x00
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0059CD36 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EF1Cu));  // 0059CD3C movss xmm0, dword ptr [0x0083EF1C]
    Push(c, 0x40400000u);  // 0059CD44 push 0x40400000
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0059CD49 movss [esp+0x34], xmm0
    c.xmm[0] = X86Xmm{};  // 0059CD4F xorps xmm0, xmm0
    Push(c, 0x40E00000u);  // 0059CD52 push 0x40E00000
    c.edx = c.esp + 0x34u;  // 0059CD57 lea edx, [esp+0x34]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0059CD5B movss [esp+0x3C], xmm0
    c.eax = R32(c.ecx + 0xA20u);  // 0059CD61 mov eax, [ecx+0xA20]
    Push(c, c.edx);  // 0059CD67 push edx
    Push(c, c.eax);  // 0059CD68 push eax
    CallAt(c, R32(0x9227A8u), 0x0059CD6F);  // 0059CD69 call [0x009227A8]
    Push(c, 0x40000000u);  // 0059CD6F push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0059CD79);  // 0059CD74 call 0x0011E4F0
    c.esp = c.esp + 0x34u;  // 0059CD79 add esp, 0x34
    Push(c, 0x82BC34u);  // 0059CD7C push 0x82BC34
    c.ecx = c.esp + 0xCu;  // 0059CD81 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0059CD8A);  // 0059CD85 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0059CD8A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0059CD8E push eax
    W32(c.esp + 0x24u, 0x2u);  // 0059CD8F mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922434u), 0x0059CD9D);  // 0059CD97 call [0x00922434]
    c.ecx = c.esp + 0xCu;  // 0059CD9D lea ecx, [esp+0x0C]
loc_0059CDA1:
    c.esp = c.esp + 0x4u;  // 0059CDA1 add esp, 0x04
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0059CDA4 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059CDB1);  // 0059CDAC call 0x0011D640
loc_0059CDB1:
    c.ecx = R32(c.esp + 0x18u);  // 0059CDB1 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 0059CDB5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0059CDBC pop esi
    c.esp = c.esp + 0x20u;  // 0059CDBD add esp, 0x20
    return Ret(c);  // 0059CDC0 ret
}

// BroLvl_liberator_WaitTillLoop_59E7BD (0059E7BD): a piece of FUN_0059d0e0 (+0x16DD); calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, KeyTable_Set, Scr_WaitTill; the script interface's 0x922540, 0x922214, 0x9221F4; a loop
void BroLvl_liberator_WaitTillLoop_59E7BD(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0059E7BD lea ecx, [ecx]
loc_0059E7C0:
    Push(c, c.esi);  // 0059E7C0 push esi
    CallAt(c, 0x0011DB20, 0x0059E7C6);  // 0059E7C1 call 0x0011DB20
    c.edi = c.eax;  // 0059E7C6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059E7C8 add esp, 0x04
    if (c.edi == c.ebx) {  // 0059E7CD jnz 0x0059E7D4
        c.edi = 0x922E94u;  // 0059E7CF mov edi, 0x922E94
    }
    Push(c, 0x626BBA27u);  // 0059E7D4 push 0x626BBA27
    c.ecx = c.edi;  // 0059E7D9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059E7E0);  // 0059E7DB call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059E7E2 jnz 0x0059E817
        W32(c.esp + 0x70u, c.ebx);  // 0059E7E4 mov [esp+0x70], ebx
        W32(c.esp + 0x74u, c.ebx);  // 0059E7E8 mov [esp+0x74], ebx
        W32(c.esp + 0x78u, c.ebx);  // 0059E7EC mov [esp+0x78], ebx
        c.ecx = c.esp + 0x70u;  // 0059E7F0 lea ecx, [esp+0x70]
        Push(c, c.ecx);  // 0059E7F4 push ecx
        Push(c, 0x626BBA27u);  // 0059E7F5 push 0x626BBA27
        c.ecx = c.edi;  // 0059E7FA mov ecx, edi
        W32(c.esp + 0xC0u, 0x6u);  // 0059E7FC mov dword ptr [esp+0xC0], 0x06
        CallAt(c, 0x0045CC80, 0x0059E80C);  // 0059E807 call 0x0045CC80
        W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 0059E80C mov dword ptr [esp+0xB8], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 0059E817 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0059E819 mov eax, [eax+0x08]
    c.edx = 0u;  // 0059E81C xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0059E820 setl dl
    Push(c, c.esi);  // 0059E823 push esi
    c.eax = c.edx;  // 0059E824 mov eax, edx
    if (c.eax != c.ebx) {  // 0059E828 jz 0x0059E8D5
        CallAt(c, 0x0011DB20, 0x0059E833);  // 0059E82E call 0x0011DB20
        c.edi = c.eax;  // 0059E833 mov edi, eax
        c.esp = c.esp + 0x4u;  // 0059E835 add esp, 0x04
        if (c.edi == c.ebx) {  // 0059E83A jnz 0x0059E841
            c.edi = 0x922E94u;  // 0059E83C mov edi, 0x922E94
        }
        Push(c, 0x626BBA27u);  // 0059E841 push 0x626BBA27
        c.ecx = c.edi;  // 0059E846 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0059E84D);  // 0059E848 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0059E84F jnz 0x0059E890
            W32(c.esp + 0x80u, c.ebx);  // 0059E851 mov [esp+0x80], ebx
            W32(c.esp + 0x84u, c.ebx);  // 0059E858 mov [esp+0x84], ebx
            W32(c.esp + 0x88u, c.ebx);  // 0059E85F mov [esp+0x88], ebx
            c.eax = c.esp + 0x80u;  // 0059E866 lea eax, [esp+0x80]
            Push(c, c.eax);  // 0059E86D push eax
            Push(c, 0x626BBA27u);  // 0059E86E push 0x626BBA27
            c.ecx = c.edi;  // 0059E873 mov ecx, edi
            W32(c.esp + 0xC0u, 0x7u);  // 0059E875 mov dword ptr [esp+0xC0], 0x07
            CallAt(c, 0x0045CC80, 0x0059E885);  // 0059E880 call 0x0045CC80
            W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 0059E885 mov dword ptr [esp+0xB8], 0xFFFFFFFF
        }
        c.edi = R32(c.eax);  // 0059E890 mov edi, [eax]
        if (c.ebp < R32(c.edi + 0x8u)) {  // 0059E895 jnb 0x0059E8AE
            c.ecx = R32(c.edi);  // 0059E897 mov ecx, [edi]
            c.eax = c.ecx + c.ebp * 4;  // 0059E899 lea eax, [ecx+ebp*4]
            c.ecx = R32(c.eax);  // 0059E89C mov ecx, [eax]
            Push(c, c.ecx);  // 0059E89E push ecx
            CallAt(c, R32(0x922540u), 0x0059E8A5);  // 0059E89F call [0x00922540]
            c.esp = c.esp + 0x4u;  // 0059E8A5 add esp, 0x04
            c.ebp = c.ebp + 1u;  // 0059E8A8 inc ebp
            goto loc_0059E7C0;  // 0059E8A9 jmp 0x0059E7C0
        }
        c.eax = c.ebp + 0x1u;  // 0059E8AE lea eax, [ebp+0x01]
        c.edx = c.eax + 0x3u;  // 0059E8B1 lea edx, [eax+0x03]
        Push(c, c.edx);  // 0059E8B4 push edx
        Push(c, c.eax);  // 0059E8B5 push eax
        c.ecx = c.edi;  // 0059E8B6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0059E8BD);  // 0059E8B8 call 0x00015A90
        c.eax = R32(c.edi);  // 0059E8BD mov eax, [edi]
        c.ecx = R32(c.eax + c.ebp * 4);  // 0059E8BF mov ecx, [eax+ebp*4]
        c.eax = c.eax + c.ebp * 4;  // 0059E8C2 lea eax, [eax+ebp*4]
        Push(c, c.ecx);  // 0059E8C5 push ecx
        CallAt(c, R32(0x922540u), 0x0059E8CC);  // 0059E8C6 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0059E8CC add esp, 0x04
        c.ebp = c.ebp + 1u;  // 0059E8CF inc ebp
        goto loc_0059E7C0;  // 0059E8D0 jmp 0x0059E7C0
    }
    CallAt(c, 0x0011DB20, 0x0059E8DA);  // 0059E8D5 call 0x0011DB20
    c.edi = c.eax;  // 0059E8DA mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059E8DC add esp, 0x04
    if (c.edi == c.ebx) {  // 0059E8E1 jnz 0x0059E8E8
        c.edi = 0x922E94u;  // 0059E8E3 mov edi, 0x922E94
    }
    Push(c, 0xB4730057u);  // 0059E8E8 push 0xB4730057
    c.ecx = c.edi;  // 0059E8ED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059E8F4);  // 0059E8EF call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059E8F6 jnz 0x0059E905
        Push(c, c.ebx);  // 0059E8F8 push ebx
        Push(c, 0xB4730057u);  // 0059E8F9 push 0xB4730057
        c.ecx = c.edi;  // 0059E8FE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059E905);  // 0059E900 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059E905 mov eax, [eax]
    Push(c, c.eax);  // 0059E907 push eax
    CallAt(c, R32(0x922540u), 0x0059E90E);  // 0059E908 call [0x00922540]
    Push(c, c.esi);  // 0059E90E push esi
    CallAt(c, R32(0x922540u), 0x0059E915);  // 0059E90F call [0x00922540]
    c.edx = R32(c.esp + 0x50u);  // 0059E915 mov edx, [esp+0x50]
    c.esp = c.esp + 0x8u;  // 0059E919 add esp, 0x08
    c.eax = 0x80CECB27u;  // 0059E91C mov eax, 0x80CECB27
    Push(c, c.eax);  // 0059E921 push eax
    Push(c, c.ecx);  // 0059E922 push ecx
    c.eax = c.esp;  // 0059E923 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0059E925 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0059E929 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0059E930);  // 0059E92B call 0x0011E570
    Push(c, c.esi);  // 0059E930 push esi
    CallAt(c, R32(0x922214u), 0x0059E937);  // 0059E931 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0059E937 add esp, 0x0C
    if (c.eax == 0) goto loc_0059E9B2;  // 0059E93C jz 0x0059E9B2
    Push(c, c.esi);  // 0059E93E push esi
    CallAt(c, 0x0011DB20, 0x0059E944);  // 0059E93F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059E944 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059E9B2;  // 0059E949 jz 0x0059E9B2
    Push(c, 0x3768B8u);  // 0059E94B push 0x3768B8
    c.ecx = c.eax;  // 0059E950 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059E957);  // 0059E952 call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059E959 mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059E95F jz 0x0059E965
        c.eax = R32(c.eax);  // 0059E961 mov eax, [eax]
        goto loc_0059E967;  // 0059E963 jmp 0x0059E967
    }
    c.eax = c.ecx;  // 0059E965 mov eax, ecx
loc_0059E967:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059E969 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059E9B2;  // 0059E96E jz 0x0059E9B2
    Push(c, c.esi);  // 0059E970 push esi
    CallAt(c, 0x0011DB20, 0x0059E976);  // 0059E971 call 0x0011DB20
    c.esi = c.eax;  // 0059E976 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059E978 add esp, 0x04
    if (c.esi == c.ebx) {  // 0059E97D jnz 0x0059E984
        c.esi = 0x922E94u;  // 0059E97F mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059E984 push 0x3768B8
    c.ecx = c.esi;  // 0059E989 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059E990);  // 0059E98B call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059E992 jnz 0x0059E9A6
        c.eax = R32(0x922EC0u);  // 0059E994 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059E999 push eax
        Push(c, 0x3768B8u);  // 0059E99A push 0x3768B8
        c.ecx = c.esi;  // 0059E99F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059E9A6);  // 0059E9A1 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059E9A6 mov eax, [eax]
    Push(c, c.eax);  // 0059E9A8 push eax
    CallAt(c, R32(0x9221F4u), 0x0059E9AF);  // 0059E9A9 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0059E9AF add esp, 0x04
loc_0059E9B2:
    c.esi = R32(c.esp + 0x44u);  // 0059E9B2 mov esi, [esp+0x44]
    Push(c, c.esi);  // 0059E9B6 push esi
    CallAt(c, R32(0x922214u), 0x0059E9BD);  // 0059E9B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059E9BD add esp, 0x04
    if (c.eax == 0) goto loc_0059EA38;  // 0059E9C2 jz 0x0059EA38
    Push(c, c.esi);  // 0059E9C4 push esi
    CallAt(c, 0x0011DB20, 0x0059E9CA);  // 0059E9C5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059E9CA add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059EA38;  // 0059E9CF jz 0x0059EA38
    Push(c, 0x3768B8u);  // 0059E9D1 push 0x3768B8
    c.ecx = c.eax;  // 0059E9D6 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059E9DD);  // 0059E9D8 call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059E9DF mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059E9E5 jz 0x0059E9EB
        c.eax = R32(c.eax);  // 0059E9E7 mov eax, [eax]
        goto loc_0059E9ED;  // 0059E9E9 jmp 0x0059E9ED
    }
    c.eax = c.ecx;  // 0059E9EB mov eax, ecx
loc_0059E9ED:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059E9EF setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059EA38;  // 0059E9F4 jz 0x0059EA38
    Push(c, c.esi);  // 0059E9F6 push esi
    CallAt(c, 0x0011DB20, 0x0059E9FC);  // 0059E9F7 call 0x0011DB20
    c.esi = c.eax;  // 0059E9FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059E9FE add esp, 0x04
    if (c.esi == c.ebx) {  // 0059EA03 jnz 0x0059EA0A
        c.esi = 0x922E94u;  // 0059EA05 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059EA0A push 0x3768B8
    c.ecx = c.esi;  // 0059EA0F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059EA16);  // 0059EA11 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059EA18 jnz 0x0059EA2C
        c.eax = R32(0x922EC0u);  // 0059EA1A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059EA1F push eax
        Push(c, 0x3768B8u);  // 0059EA20 push 0x3768B8
        c.ecx = c.esi;  // 0059EA25 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059EA2C);  // 0059EA27 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0059EA2C mov ecx, [eax]
    Push(c, c.ecx);  // 0059EA2E push ecx
    CallAt(c, R32(0x9221F4u), 0x0059EA35);  // 0059EA2F call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0059EA35 add esp, 0x04
loc_0059EA38:
    c.ebp = R32(c.esp + 0x60u);  // 0059EA38 mov ebp, [esp+0x60]
    Push(c, c.ebp);  // 0059EA3C push ebp
    CallAt(c, R32(0x922214u), 0x0059EA43);  // 0059EA3D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059EA43 add esp, 0x04
    if (c.eax == 0) goto loc_0059EABE;  // 0059EA48 jz 0x0059EABE
    Push(c, c.ebp);  // 0059EA4A push ebp
    CallAt(c, 0x0011DB20, 0x0059EA50);  // 0059EA4B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059EA50 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059EABE;  // 0059EA55 jz 0x0059EABE
    Push(c, 0x3768B8u);  // 0059EA57 push 0x3768B8
    c.ecx = c.eax;  // 0059EA5C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059EA63);  // 0059EA5E call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059EA65 mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059EA6B jz 0x0059EA71
        c.eax = R32(c.eax);  // 0059EA6D mov eax, [eax]
        goto loc_0059EA73;  // 0059EA6F jmp 0x0059EA73
    }
    c.eax = c.ecx;  // 0059EA71 mov eax, ecx
loc_0059EA73:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059EA75 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059EABE;  // 0059EA7A jz 0x0059EABE
    Push(c, c.ebp);  // 0059EA7C push ebp
    CallAt(c, 0x0011DB20, 0x0059EA82);  // 0059EA7D call 0x0011DB20
    c.esi = c.eax;  // 0059EA82 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059EA84 add esp, 0x04
    if (c.esi == c.ebx) {  // 0059EA89 jnz 0x0059EA90
        c.esi = 0x922E94u;  // 0059EA8B mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059EA90 push 0x3768B8
    c.ecx = c.esi;  // 0059EA95 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059EA9C);  // 0059EA97 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059EA9E jnz 0x0059EAB2
        c.eax = R32(0x922EC0u);  // 0059EAA0 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059EAA5 push eax
        Push(c, 0x3768B8u);  // 0059EAA6 push 0x3768B8
        c.ecx = c.esi;  // 0059EAAB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059EAB2);  // 0059EAAD call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0059EAB2 mov edx, [eax]
    Push(c, c.edx);  // 0059EAB4 push edx
    CallAt(c, R32(0x9221F4u), 0x0059EABB);  // 0059EAB5 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0059EABB add esp, 0x04
loc_0059EABE:
    c.edi = R32(c.esp + 0x50u);  // 0059EABE mov edi, [esp+0x50]
    Push(c, c.edi);  // 0059EAC2 push edi
    CallAt(c, R32(0x922214u), 0x0059EAC9);  // 0059EAC3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059EAC9 add esp, 0x04
    if (c.eax == 0) goto loc_0059EB44;  // 0059EACE jz 0x0059EB44
    Push(c, c.edi);  // 0059EAD0 push edi
    CallAt(c, 0x0011DB20, 0x0059EAD6);  // 0059EAD1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059EAD6 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059EB44;  // 0059EADB jz 0x0059EB44
    Push(c, 0x3768B8u);  // 0059EADD push 0x3768B8
    c.ecx = c.eax;  // 0059EAE2 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059EAE9);  // 0059EAE4 call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059EAEB mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059EAF1 jz 0x0059EAF7
        c.eax = R32(c.eax);  // 0059EAF3 mov eax, [eax]
        goto loc_0059EAF9;  // 0059EAF5 jmp 0x0059EAF9
    }
    c.eax = c.ecx;  // 0059EAF7 mov eax, ecx
loc_0059EAF9:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059EAFB setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059EB44;  // 0059EB00 jz 0x0059EB44
    Push(c, c.edi);  // 0059EB02 push edi
    CallAt(c, 0x0011DB20, 0x0059EB08);  // 0059EB03 call 0x0011DB20
    c.esi = c.eax;  // 0059EB08 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059EB0A add esp, 0x04
    if (c.esi == c.ebx) {  // 0059EB0F jnz 0x0059EB16
        c.esi = 0x922E94u;  // 0059EB11 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059EB16 push 0x3768B8
    c.ecx = c.esi;  // 0059EB1B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059EB22);  // 0059EB1D call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059EB24 jnz 0x0059EB38
        c.eax = R32(0x922EC0u);  // 0059EB26 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059EB2B push eax
        Push(c, 0x3768B8u);  // 0059EB2C push 0x3768B8
        c.ecx = c.esi;  // 0059EB31 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059EB38);  // 0059EB33 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059EB38 mov eax, [eax]
    Push(c, c.eax);  // 0059EB3A push eax
    CallAt(c, R32(0x9221F4u), 0x0059EB41);  // 0059EB3B call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0059EB41 add esp, 0x04
loc_0059EB44:
    c.esi = R32(c.esp + 0x48u);  // 0059EB44 mov esi, [esp+0x48]
    Push(c, c.esi);  // 0059EB48 push esi
    CallAt(c, R32(0x922214u), 0x0059EB4F);  // 0059EB49 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059EB4F add esp, 0x04
    if (c.eax == 0) goto loc_0059EBD6;  // 0059EB54 jz 0x0059EBD6
    Push(c, c.esi);  // 0059EB5A push esi
    CallAt(c, 0x0011DB20, 0x0059EB60);  // 0059EB5B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059EB60 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059EBD6;  // 0059EB65 jz 0x0059EBD6
    Push(c, 0x3768B8u);  // 0059EB67 push 0x3768B8
    c.ecx = c.eax;  // 0059EB6C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059EB73);  // 0059EB6E call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059EB75 mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059EB7B jz 0x0059EB81
        c.eax = R32(c.eax);  // 0059EB7D mov eax, [eax]
        goto loc_0059EB83;  // 0059EB7F jmp 0x0059EB83
    }
    c.eax = c.ecx;  // 0059EB81 mov eax, ecx
loc_0059EB83:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059EB85 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059EBD6;  // 0059EB8A jz 0x0059EBD6
    c.ecx = R32(c.esp + 0x48u);  // 0059EB8C mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 0059EB90 push ecx
    CallAt(c, 0x0011DB20, 0x0059EB96);  // 0059EB91 call 0x0011DB20
    c.esi = c.eax;  // 0059EB96 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059EB98 add esp, 0x04
    if (c.esi == c.ebx) {  // 0059EB9D jnz 0x0059EBA4
        c.esi = 0x922E94u;  // 0059EB9F mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059EBA4 push 0x3768B8
    c.ecx = c.esi;  // 0059EBA9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059EBB0);  // 0059EBAB call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059EBB2 jnz 0x0059EBC6
        c.eax = R32(0x922EC0u);  // 0059EBB4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059EBB9 push eax
        Push(c, 0x3768B8u);  // 0059EBBA push 0x3768B8
        c.ecx = c.esi;  // 0059EBBF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059EBC6);  // 0059EBC1 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0059EBC6 mov edx, [eax]
    Push(c, c.edx);  // 0059EBC8 push edx
    CallAt(c, R32(0x9221F4u), 0x0059EBCF);  // 0059EBC9 call [0x009221F4]
    c.esi = R32(c.esp + 0x4Cu);  // 0059EBCF mov esi, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 0059EBD3 add esp, 0x04
loc_0059EBD6:
    c.eax = R32(c.esp + 0x44u);  // 0059EBD6 mov eax, [esp+0x44]
    Push(c, c.eax);  // 0059EBDA push eax
    CallAt(c, R32(0x922540u), 0x0059EBE1);  // 0059EBDB call [0x00922540]
    Push(c, c.ebp);  // 0059EBE1 push ebp
    CallAt(c, R32(0x922540u), 0x0059EBE8);  // 0059EBE2 call [0x00922540]
    Push(c, c.edi);  // 0059EBE8 push edi
    CallAt(c, R32(0x922540u), 0x0059EBEF);  // 0059EBE9 call [0x00922540]
    Push(c, c.esi);  // 0059EBEF push esi
    CallAt(c, R32(0x922540u), 0x0059EBF6);  // 0059EBF0 call [0x00922540]
    c.ecx = R32(c.esp + 0xC0u);  // 0059EBF6 mov ecx, [esp+0xC0]
    c.esp = c.esp + 0x10u;  // 0059EBFD add esp, 0x10
    c.edi = Pop(c);  // 0059EC00 pop edi
    c.esi = Pop(c);  // 0059EC01 pop esi
    c.ebp = Pop(c);  // 0059EC02 pop ebp
    W32(c.fs_base, c.ecx);  // 0059EC03 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059EC0A pop ebx
    c.esp = c.esp + 0xACu;  // 0059EC0B add esp, 0xAC
    return Ret(c);  // 0059EC11 ret
}

// BroLvl_liberator_SetupBomberModels_WaitTill_5AFAA0 (005AFAA0): a piece of BroLvl_liberator_SetupBomberModels (+0x2390); the texts ^2CHECKPOINT 0, checkpoint3; calls Scr_WaitTill, Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray, BroLvl_liberator_CheckNoLock, ScrCall_SendGameMessageBoldCStr_LIBEATOR, BroLvl_liberator_SaveStats, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221A4, 0x922928, 0x92216C, 0x922320; an SEH frame
void BroLvl_liberator_SetupBomberModels_WaitTill_5AFAA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005AFAA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005AFAA6 push 0xFFFFFFFF
    Push(c, 0x34DE2Bu);  // 005AFAA8 push 0x34DE2B
    Push(c, c.eax);  // 005AFAAD push eax
    c.eax = R32(0x921E54u);  // 005AFAAE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005AFAB3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005AFABA sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebp);  // 005AFABF push ebp
    Push(c, c.esi);  // 005AFAC0 push esi
    Push(c, c.edi);  // 005AFAC1 push edi
    if (ua != 0) {  // 005AFAC2 jz 0x005AFAC9
        c.ecx = c.eax + 0x4u;  // 005AFAC4 lea ecx, [eax+0x04]
        goto loc_005AFACB;  // 005AFAC7 jmp 0x005AFACB
    }
    c.ecx = 0u;  // 005AFAC9 xor ecx, ecx
loc_005AFACB:
    c.eax = 0xBDC1533u;  // 005AFACB mov eax, 0xBDC1533
    Push(c, c.eax);  // 005AFAD0 push eax
    Push(c, c.ecx);  // 005AFAD1 push ecx
    c.ecx = R32(c.ecx);  // 005AFAD2 mov ecx, [ecx]
    c.eax = c.esp;  // 005AFAD4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005AFAD6 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005AFADA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005AFAE1);  // 005AFADC call 0x0011E570
    c.eax = R32(0x921E54u);  // 005AFAE1 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005AFAE6 add esp, 0x08
    if (c.eax != 0) {  // 005AFAEB jz 0x005AFAF2
        c.eax = c.eax + 0x4u;  // 005AFAED add eax, 0x04
        goto loc_005AFAF4;  // 005AFAF0 jmp 0x005AFAF4
    }
    c.eax = 0u;  // 005AFAF2 xor eax, eax
loc_005AFAF4:
    c.eax = R32(c.eax);  // 005AFAF4 mov eax, [eax]
    Push(c, 0x5E498E4Fu);  // 005AFAF6 push 0x5E498E4F
    Push(c, c.eax);  // 005AFAFB push eax
    CallAt(c, R32(0x9221A4u), 0x005AFB02);  // 005AFAFC call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005AFB02 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005AFB07 add esp, 0x08
    if (c.eax != 0) {  // 005AFB0C jz 0x005AFB13
        c.eax = c.eax + 0x4u;  // 005AFB0E add eax, 0x04
        goto loc_005AFB15;  // 005AFB11 jmp 0x005AFB15
    }
    c.eax = 0u;  // 005AFB13 xor eax, eax
loc_005AFB15:
    c.esi = R32(c.eax);  // 005AFB15 mov esi, [eax]
    Push(c, 0xCu);  // 005AFB17 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AFB1F);  // 005AFB19 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AFB1F add esp, 0x04
    if (c.eax != 0) {  // 005AFB24 jz 0x005AFB38
        W32(c.eax, 0x7F5BA0u);  // 005AFB26 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ABBB0u);  // 005AFB2C mov dword ptr [eax+0x04], 0x5ABBB0
        W32(c.eax + 0x8u, c.esi);  // 005AFB33 mov [eax+0x08], esi
        goto loc_005AFB3A;  // 005AFB36 jmp 0x005AFB3A
    }
    c.eax = 0u;  // 005AFB38 xor eax, eax
loc_005AFB3A:
    Push(c, 0x0u);  // 005AFB3A push 0x00
    Push(c, c.eax);  // 005AFB3C push eax
    Push(c, c.esi);  // 005AFB3D push esi
    Push(c, 0x0u);  // 005AFB3E push 0x00
    Push(c, 0x0u);  // 005AFB40 push 0x00
    Push(c, 0x0u);  // 005AFB42 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AFB4A);  // 005AFB44 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005AFB4A mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005AFB4F add esp, 0x18
    if (c.eax != 0) {  // 005AFB54 jz 0x005AFB5B
        c.eax = c.eax + 0x4u;  // 005AFB56 add eax, 0x04
        goto loc_005AFB5D;  // 005AFB59 jmp 0x005AFB5D
    }
    c.eax = 0u;  // 005AFB5B xor eax, eax
loc_005AFB5D:
    c.esi = R32(c.eax);  // 005AFB5D mov esi, [eax]
    Push(c, 0xCu);  // 005AFB5F push 0x0C
    CallAt(c, R32(0x922928u), 0x005AFB67);  // 005AFB61 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AFB67 add esp, 0x04
    if (c.eax != 0) {  // 005AFB6C jz 0x005AFB80
        W32(c.eax, 0x7F5BA0u);  // 005AFB6E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x597C30u);  // 005AFB74 mov dword ptr [eax+0x04], 0x597C30
        W32(c.eax + 0x8u, c.esi);  // 005AFB7B mov [eax+0x08], esi
        goto loc_005AFB82;  // 005AFB7E jmp 0x005AFB82
    }
    c.eax = 0u;  // 005AFB80 xor eax, eax
loc_005AFB82:
    Push(c, 0x0u);  // 005AFB82 push 0x00
    Push(c, c.eax);  // 005AFB84 push eax
    Push(c, c.esi);  // 005AFB85 push esi
    Push(c, 0x0u);  // 005AFB86 push 0x00
    Push(c, 0x0u);  // 005AFB88 push 0x00
    Push(c, 0x0u);  // 005AFB8A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AFB92);  // 005AFB8C call [0x0092216C]
    c.edx = R32(0x921E54u);  // 005AFB92 mov edx, [0x00921E54]
    Push(c, 0x3F000000u);  // 005AFB98 push 0x3F000000
    W32(c.edx + 0x9F8u, 0x1u);  // 005AFB9D mov dword ptr [edx+0x9F8], 0x01
    CallAt(c, 0x0011E4F0, 0x005AFBAC);  // 005AFBA7 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005AFBAC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005AFBB2 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005AFBB8 add esi, 0xC94
    c.esp = c.esp + 0x1Cu;  // 005AFBBE add esp, 0x1C
    ua = c.eax;
    c.edi = 0x6u;  // 005AFBC3 mov edi, 0x06
    c.ebp = 0x1u;  // 005AFBC8 mov ebp, 0x01
    if (int32_t(ua) == 0) {  // 005AFBCD jnbe 0x005AFBD9
        Push(c, 0x4u);  // 005AFBCF push 0x04
        Push(c, c.ebp);  // 005AFBD1 push ebp
        c.ecx = c.esi;  // 005AFBD2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AFBD9);  // 005AFBD4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005AFBD9 mov esi, [esi]
    c.eax = R32(c.esi);  // 005AFBDB mov eax, [esi]
    Push(c, c.ecx);  // 005AFBDD push ecx
    c.ecx = c.esp;  // 005AFBDE mov ecx, esp
    Push(c, c.edi);  // 005AFBE0 push edi
    Push(c, c.ebp);  // 005AFBE1 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005AFBE2 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005AFBE5 push ecx
    c.ecx = c.esp;  // 005AFBE6 mov ecx, esp
    W32(c.ecx, c.eax);  // 005AFBE8 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005AFBEF);  // 005AFBEA call 0x00593690
    Push(c, 0x3F800000u);  // 005AFBEF push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005AFBF9);  // 005AFBF4 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005AFBF9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005AFBFF mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005AFC05 add esi, 0xC94
    c.esp = c.esp + 0x14u;  // 005AFC0B add esp, 0x14
    ua = c.eax; ub = 0x4u;
    c.edi = 0x1u;  // 005AFC11 mov edi, 0x01
    c.ebp = 0x2u;  // 005AFC16 mov ebp, 0x02
    if (ua <= ub) {  // 005AFC1B jnbe 0x005AFC28
        Push(c, 0x8u);  // 005AFC1D push 0x08
        Push(c, 0x5u);  // 005AFC1F push 0x05
        c.ecx = c.esi;  // 005AFC21 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AFC28);  // 005AFC23 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005AFC28 mov esi, [esi]
    Push(c, c.ecx);  // 005AFC2A push ecx
    c.eax = c.esp;  // 005AFC2B mov eax, esp
    Push(c, c.edi);  // 005AFC2D push edi
    c.esi = c.esi + 0x10u;  // 005AFC2E add esi, 0x10
    c.esi = R32(c.esi);  // 005AFC31 mov esi, [esi]
    Push(c, c.ebp);  // 005AFC33 push ebp
    W8(c.eax, uint8_t(0x1u));  // 005AFC34 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 005AFC37 push ecx
    c.eax = c.esp;  // 005AFC38 mov eax, esp
    W32(c.eax, c.esi);  // 005AFC3A mov [eax], esi
    CallAt(c, 0x00593690, 0x005AFC41);  // 005AFC3C call 0x00593690
    Push(c, 0x3E800000u);  // 005AFC41 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005AFC4B);  // 005AFC46 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005AFC4B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005AFC51 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005AFC57 add esi, 0xC94
    c.esp = c.esp + 0x14u;  // 005AFC5D add esp, 0x14
    ua = c.eax;
    c.edi = 0x2u;  // 005AFC62 mov edi, 0x02
    c.ebp = c.edi;  // 005AFC67 mov ebp, edi
    if (int32_t(ua) == 0) {  // 005AFC69 jnbe 0x005AFC76
        Push(c, 0x4u);  // 005AFC6B push 0x04
        Push(c, 0x1u);  // 005AFC6D push 0x01
        c.ecx = c.esi;  // 005AFC6F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AFC76);  // 005AFC71 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005AFC76 mov esi, [esi]
    c.eax = R32(c.esi);  // 005AFC78 mov eax, [esi]
    Push(c, c.ecx);  // 005AFC7A push ecx
    c.ecx = c.esp;  // 005AFC7B mov ecx, esp
    Push(c, c.edi);  // 005AFC7D push edi
    Push(c, c.ebp);  // 005AFC7E push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005AFC7F mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005AFC82 push ecx
    c.ecx = c.esp;  // 005AFC83 mov ecx, esp
    W32(c.ecx, c.eax);  // 005AFC85 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005AFC8C);  // 005AFC87 call 0x00593690
    c.eax = R32(0x921E54u);  // 005AFC8C mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005AFC91 add esp, 0x10
    if (c.eax != 0) {  // 005AFC96 jz 0x005AFC9D
        c.eax = c.eax + 0x4u;  // 005AFC98 add eax, 0x04
        goto loc_005AFC9F;  // 005AFC9B jmp 0x005AFC9F
    }
    c.eax = 0u;  // 005AFC9D xor eax, eax
loc_005AFC9F:
    c.esi = R32(c.eax);  // 005AFC9F mov esi, [eax]
    Push(c, 0xCu);  // 005AFCA1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AFCA9);  // 005AFCA3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AFCA9 add esp, 0x04
    if (c.eax != 0) {  // 005AFCAE jz 0x005AFCC2
        W32(c.eax, 0x7F5BA0u);  // 005AFCB0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x576E40u);  // 005AFCB6 mov dword ptr [eax+0x04], 0x576E40
        W32(c.eax + 0x8u, c.esi);  // 005AFCBD mov [eax+0x08], esi
        goto loc_005AFCC4;  // 005AFCC0 jmp 0x005AFCC4
    }
    c.eax = 0u;  // 005AFCC2 xor eax, eax
loc_005AFCC4:
    Push(c, 0x0u);  // 005AFCC4 push 0x00
    Push(c, c.eax);  // 005AFCC6 push eax
    Push(c, c.esi);  // 005AFCC7 push esi
    Push(c, 0x0u);  // 005AFCC8 push 0x00
    Push(c, 0x0u);  // 005AFCCA push 0x00
    Push(c, 0x0u);  // 005AFCCC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AFCD4);  // 005AFCCE call [0x0092216C]
    Push(c, 0x40800000u);  // 005AFCD4 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005AFCDE);  // 005AFCD9 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005AFCDE mov eax, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 005AFCE3 add esp, 0x1C
    if (c.eax != 0) {  // 005AFCE8 jz 0x005AFCEF
        c.ecx = c.eax + 0x4u;  // 005AFCEA lea ecx, [eax+0x04]
        goto loc_005AFCF1;  // 005AFCED jmp 0x005AFCF1
    }
    c.ecx = 0u;  // 005AFCEF xor ecx, ecx
loc_005AFCF1:
    c.eax = 0xCE9B4905u;  // 005AFCF1 mov eax, 0xCE9B4905
    Push(c, c.eax);  // 005AFCF6 push eax
    Push(c, c.ecx);  // 005AFCF7 push ecx
    c.ecx = R32(c.ecx);  // 005AFCF8 mov ecx, [ecx]
    c.eax = c.esp;  // 005AFCFA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005AFCFC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005AFD00 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005AFD07);  // 005AFD02 call 0x0011E570
    c.edx = R32(0x921E54u);  // 005AFD07 mov edx, [0x00921E54]
    W8(c.edx + 0x9F4u, uint8_t(0x1u));  // 005AFD0D mov byte ptr [edx+0x9F4], 0x01
    c.eax = R32(0x921E54u);  // 005AFD14 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005AFD19 add esp, 0x08
    if (c.eax != 0) {  // 005AFD1E jz 0x005AFD25
        c.eax = c.eax + 0x4u;  // 005AFD20 add eax, 0x04
        goto loc_005AFD27;  // 005AFD23 jmp 0x005AFD27
    }
    c.eax = 0u;  // 005AFD25 xor eax, eax
loc_005AFD27:
    c.esi = R32(c.eax);  // 005AFD27 mov esi, [eax]
    Push(c, 0xCu);  // 005AFD29 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AFD31);  // 005AFD2B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AFD31 add esp, 0x04
    if (c.eax != 0) {  // 005AFD36 jz 0x005AFD4A
        W32(c.eax, 0x7F5BA0u);  // 005AFD38 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59FD60u);  // 005AFD3E mov dword ptr [eax+0x04], 0x59FD60
        W32(c.eax + 0x8u, c.esi);  // 005AFD45 mov [eax+0x08], esi
        goto loc_005AFD4C;  // 005AFD48 jmp 0x005AFD4C
    }
    c.eax = 0u;  // 005AFD4A xor eax, eax
loc_005AFD4C:
    Push(c, 0x0u);  // 005AFD4C push 0x00
    Push(c, c.eax);  // 005AFD4E push eax
    Push(c, c.esi);  // 005AFD4F push esi
    Push(c, 0x0u);  // 005AFD50 push 0x00
    Push(c, 0x0u);  // 005AFD52 push 0x00
    Push(c, 0x0u);  // 005AFD54 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AFD5C);  // 005AFD56 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005AFD5C mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005AFD61 add esp, 0x18
    if (c.eax != 0) {  // 005AFD66 jz 0x005AFD6D
        c.ecx = c.eax + 0x4u;  // 005AFD68 lea ecx, [eax+0x04]
        goto loc_005AFD6F;  // 005AFD6B jmp 0x005AFD6F
    }
    c.ecx = 0u;  // 005AFD6D xor ecx, ecx
loc_005AFD6F:
    c.eax = 0xE0FFAFE0u;  // 005AFD6F mov eax, 0xE0FFAFE0
    Push(c, c.eax);  // 005AFD74 push eax
    Push(c, c.ecx);  // 005AFD75 push ecx
    c.ecx = R32(c.ecx);  // 005AFD76 mov ecx, [ecx]
    c.eax = c.esp;  // 005AFD78 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005AFD7A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005AFD7E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005AFD85);  // 005AFD80 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005AFD85 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005AFD8A add esp, 0x08
    if (c.eax != 0) {  // 005AFD8F jz 0x005AFD96
        c.eax = c.eax + 0x4u;  // 005AFD91 add eax, 0x04
        goto loc_005AFD98;  // 005AFD94 jmp 0x005AFD98
    }
    c.eax = 0u;  // 005AFD96 xor eax, eax
loc_005AFD98:
    c.esi = R32(c.eax);  // 005AFD98 mov esi, [eax]
    Push(c, 0xCu);  // 005AFD9A push 0x0C
    CallAt(c, R32(0x922928u), 0x005AFDA2);  // 005AFD9C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AFDA2 add esp, 0x04
    if (c.eax != 0) {  // 005AFDA7 jz 0x005AFDBB
        W32(c.eax, 0x7F5BA0u);  // 005AFDA9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x577B50u);  // 005AFDAF mov dword ptr [eax+0x04], 0x577B50
        W32(c.eax + 0x8u, c.esi);  // 005AFDB6 mov [eax+0x08], esi
        goto loc_005AFDBD;  // 005AFDB9 jmp 0x005AFDBD
    }
    c.eax = 0u;  // 005AFDBB xor eax, eax
loc_005AFDBD:
    Push(c, 0x0u);  // 005AFDBD push 0x00
    Push(c, c.eax);  // 005AFDBF push eax
    Push(c, c.esi);  // 005AFDC0 push esi
    Push(c, 0x0u);  // 005AFDC1 push 0x00
    Push(c, 0x0u);  // 005AFDC3 push 0x00
    Push(c, 0x0u);  // 005AFDC5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AFDCD);  // 005AFDC7 call [0x0092216C]
    Push(c, 0x3F000000u);  // 005AFDCD push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005AFDD7);  // 005AFDD2 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005AFDD7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005AFDDD mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005AFDE3 add esi, 0xC94
    c.esp = c.esp + 0x1Cu;  // 005AFDE9 add esp, 0x1C
    ua = c.eax; ub = 0x4u;
    c.edi = 0x1u;  // 005AFDEF mov edi, 0x01
    c.ebp = 0x3u;  // 005AFDF4 mov ebp, 0x03
    if (ua <= ub) {  // 005AFDF9 jnbe 0x005AFE06
        Push(c, 0x8u);  // 005AFDFB push 0x08
        Push(c, 0x5u);  // 005AFDFD push 0x05
        c.ecx = c.esi;  // 005AFDFF mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AFE06);  // 005AFE01 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005AFE06 mov eax, [esi]
    Push(c, c.ecx);  // 005AFE08 push ecx
    c.ecx = c.esp;  // 005AFE09 mov ecx, esp
    Push(c, c.edi);  // 005AFE0B push edi
    c.eax = c.eax + 0x10u;  // 005AFE0C add eax, 0x10
    c.eax = R32(c.eax);  // 005AFE0F mov eax, [eax]
    Push(c, c.ebp);  // 005AFE11 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005AFE12 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005AFE15 push ecx
    c.ecx = c.esp;  // 005AFE16 mov ecx, esp
    W32(c.ecx, c.eax);  // 005AFE18 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005AFE1F);  // 005AFE1A call 0x00593690
    c.esi = R32(0x921E54u);  // 005AFE1F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005AFE25 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005AFE2B add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 005AFE31 add esp, 0x10
    ua = c.eax;
    c.edi = 0x2u;  // 005AFE36 mov edi, 0x02
    if (int32_t(ua) == 0) {  // 005AFE3B jnbe 0x005AFE48
        Push(c, 0x4u);  // 005AFE3D push 0x04
        Push(c, 0x1u);  // 005AFE3F push 0x01
        c.ecx = c.esi;  // 005AFE41 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AFE48);  // 005AFE43 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005AFE48 mov esi, [esi]
    c.eax = R32(c.esi);  // 005AFE4A mov eax, [esi]
    Push(c, c.ecx);  // 005AFE4C push ecx
    c.ecx = c.esp;  // 005AFE4D mov ecx, esp
    Push(c, c.edi);  // 005AFE4F push edi
    Push(c, c.ebp);  // 005AFE50 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005AFE51 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005AFE54 push ecx
    c.ecx = c.esp;  // 005AFE55 mov ecx, esp
    W32(c.ecx, c.eax);  // 005AFE57 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005AFE5E);  // 005AFE59 call 0x00593690
    c.edx = R32(0x921E68u);  // 005AFE5E mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 005AFE64 add esp, 0x0C
    c.esi = c.esp;  // 005AFE67 mov esi, esp
    c.eax = 0x4u;  // 005AFE69 mov eax, 0x04
    Push(c, c.eax);  // 005AFE6E push eax
    c.ecx = c.ebp;  // 005AFE6F mov ecx, ebp
    Push(c, c.ecx);  // 005AFE71 push ecx
    Push(c, c.ecx);  // 005AFE72 push ecx
    c.eax = c.esp;  // 005AFE73 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 005AFE75 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 005AFE78 mov [eax], edx
    CallAt(c, 0x00593690, 0x005AFE7F);  // 005AFE7A call 0x00593690
    c.eax = R32(0x921E54u);  // 005AFE7F mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005AFE84 add esp, 0x10
    if (c.eax != 0) {  // 005AFE89 jz 0x005AFE90
        c.eax = c.eax + 0x4u;  // 005AFE8B add eax, 0x04
        goto loc_005AFE92;  // 005AFE8E jmp 0x005AFE92
    }
    c.eax = 0u;  // 005AFE90 xor eax, eax
loc_005AFE92:
    c.esi = R32(c.eax);  // 005AFE92 mov esi, [eax]
    Push(c, 0xCu);  // 005AFE94 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AFE9C);  // 005AFE96 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AFE9C add esp, 0x04
    if (c.eax != 0) {  // 005AFEA1 jz 0x005AFEB5
        W32(c.eax, 0x7F5BA0u);  // 005AFEA3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59EC20u);  // 005AFEA9 mov dword ptr [eax+0x04], 0x59EC20
        W32(c.eax + 0x8u, c.esi);  // 005AFEB0 mov [eax+0x08], esi
        goto loc_005AFEB7;  // 005AFEB3 jmp 0x005AFEB7
    }
    c.eax = 0u;  // 005AFEB5 xor eax, eax
loc_005AFEB7:
    Push(c, 0x0u);  // 005AFEB7 push 0x00
    Push(c, c.eax);  // 005AFEB9 push eax
    Push(c, c.esi);  // 005AFEBA push esi
    Push(c, 0x0u);  // 005AFEBB push 0x00
    Push(c, 0x0u);  // 005AFEBD push 0x00
    Push(c, 0x0u);  // 005AFEBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AFEC7);  // 005AFEC1 call [0x0092216C]
    Push(c, 0x3F800000u);  // 005AFEC7 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005AFED1);  // 005AFECC call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005AFED1 mov eax, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 005AFED6 add esp, 0x1C
    if (c.eax != 0) {  // 005AFEDB jz 0x005AFEE2
        c.eax = c.eax + 0x4u;  // 005AFEDD add eax, 0x04
        goto loc_005AFEE4;  // 005AFEE0 jmp 0x005AFEE4
    }
    c.eax = 0u;  // 005AFEE2 xor eax, eax
loc_005AFEE4:
    c.eax = R32(c.eax);  // 005AFEE4 mov eax, [eax]
    Push(c, 0xE855749Eu);  // 005AFEE6 push 0xE855749E
    Push(c, c.eax);  // 005AFEEB push eax
    CallAt(c, R32(0x9221A4u), 0x005AFEF2);  // 005AFEEC call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005AFEF2 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005AFEF7 add esp, 0x08
    if (c.eax != 0) {  // 005AFEFC jz 0x005AFF03
        c.ecx = c.eax + 0x4u;  // 005AFEFE lea ecx, [eax+0x04]
        goto loc_005AFF05;  // 005AFF01 jmp 0x005AFF05
    }
    c.ecx = 0u;  // 005AFF03 xor ecx, ecx
loc_005AFF05:
    c.edx = R32(c.ecx);  // 005AFF05 mov edx, [ecx]
    c.eax = 0x6DC3B1BDu;  // 005AFF07 mov eax, 0x6DC3B1BD
    Push(c, c.eax);  // 005AFF0C push eax
    Push(c, c.ecx);  // 005AFF0D push ecx
    c.eax = c.esp;  // 005AFF0E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005AFF10 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005AFF14 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005AFF1B);  // 005AFF16 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005AFF1B add esp, 0x04
    c.eax = c.esp;  // 005AFF1E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005AFF20 mov [esp+0x14], esp
    Push(c, c.ecx);  // 005AFF24 push ecx
    W8(c.eax, uint8_t(0x1u));  // 005AFF25 mov byte ptr [eax], 0x01
    c.ecx = R32(0x921E68u);  // 005AFF28 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005AFF2E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005AFF30 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005AFF34 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x005AFF3B);  // 005AFF36 call 0x0056C7F0
    c.edx = R32(0x921E54u);  // 005AFF3B mov edx, [0x00921E54]
    W32(c.edx + 0x9F8u, c.ebp);  // 005AFF41 mov [edx+0x9F8], ebp
    c.eax = R32(0x921E54u);  // 005AFF47 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 005AFF4C mov cl, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x8u;  // 005AFF52 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 005AFF57 jz 0x005AFF6B
        Push(c, 0x808660u);  // 005AFF59 push 0x808660
        CallAt(c, 0x005B45B0, 0x005AFF63);  // 005AFF5E call 0x005B45B0
        c.eax = R32(0x921E54u);  // 005AFF63 mov eax, [0x00921E54]
        c.esp = c.esp + 0x4u;  // 005AFF68 add esp, 0x04
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xDB0u)));  // 005AFF6B mov cl, byte ptr [eax+0xDB0]
    if ((c.ecx & 0xFF) != 0) goto loc_005AFFCE;  // 005AFF73 jnz 0x005AFFCE
    c.eax = R32(c.eax + 0x4u);  // 005AFF75 mov eax, [eax+0x04]
    Push(c, c.ecx);  // 005AFF78 push ecx
    c.ecx = c.esp;  // 005AFF79 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005AFF7B mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 005AFF7F mov [ecx], eax
    CallAt(c, 0x0057F850, 0x005AFF86);  // 005AFF81 call 0x0057F850
    c.esp = c.esp + 0x4u;  // 005AFF86 add esp, 0x04
    Push(c, 0x808654u);  // 005AFF89 push 0x808654
    c.ecx = c.esp + 0x10u;  // 005AFF8E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005AFF97);  // 005AFF92 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 005AFF97 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x0u);  // 005AFF9D mov dword ptr [esp+0x1C], 0x00
    if (ua != 0) {  // 005AFFA5 jz 0x005AFFAC
        c.eax = c.eax + 0x6u;  // 005AFFA7 add eax, 0x06
        goto loc_005AFFAE;  // 005AFFAA jmp 0x005AFFAE
    }
    c.eax = 0u;  // 005AFFAC xor eax, eax
loc_005AFFAE:
    Push(c, c.eax);  // 005AFFAE push eax
    CallAt(c, R32(0x922320u), 0x005AFFB5);  // 005AFFAF call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005AFFB5 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 005AFFB8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005AFFBC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005AFFC9);  // 005AFFC4 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005AFFC9 mov eax, [0x00921E54]
loc_005AFFCE:
    if (c.eax != 0) {  // 005AFFD0 jz 0x005AFFD7
        c.eax = c.eax + 0x4u;  // 005AFFD2 add eax, 0x04
        goto loc_005AFFD9;  // 005AFFD5 jmp 0x005AFFD9
    }
    c.eax = 0u;  // 005AFFD7 xor eax, eax
loc_005AFFD9:
    c.ecx = R32(c.eax);  // 005AFFD9 mov ecx, [eax]
    Push(c, 0x92977C12u);  // 005AFFDB push 0x92977C12
    Push(c, c.ecx);  // 005AFFE0 push ecx
    CallAt(c, R32(0x9221A4u), 0x005AFFE7);  // 005AFFE1 call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 005AFFE7 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 005AFFEB add esp, 0x08
    c.edi = Pop(c);  // 005AFFEE pop edi
    c.esi = Pop(c);  // 005AFFEF pop esi
    W32(c.fs_base, c.ecx);  // 005AFFF0 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005AFFF7 pop ebp
    c.esp = c.esp + 0x14u;  // 005AFFF8 add esp, 0x14
    return Ret(c);  // 005AFFFB ret
}

// BroLvl_liberator_GeneratorUse_WaitLoop_5B280D (005B280D): a piece of BroLvl_liberator_GeneratorUse (+0x54D); the texts Flak_Hit; calls DynArray_Resize, Scr_Wait, BroLvl_liberator_PlayDialogArray, ScriptString_FromText, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x9227FC, 0x922188, 0x9221DC; a loop
void BroLvl_liberator_GeneratorUse_WaitLoop_5B280D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005B280D lea ecx, [ecx]
loc_005B2810:
    c.edi = c.eax + 0xDE8u;  // 005B2810 lea edi, [eax+0xDE8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005B2819 jnb 0x005B2822
        c.eax = R32(c.edi);  // 005B281B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005B281D lea eax, [eax+esi*4]
        goto loc_005B2836;  // 005B2820 jmp 0x005B2836
    }
    c.eax = c.esi + 0x1u;  // 005B2822 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005B2825 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005B2828 push ecx
    Push(c, c.eax);  // 005B2829 push eax
    c.ecx = c.edi;  // 005B282A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005B2831);  // 005B282C call 0x00015A90
    c.edx = R32(c.edi);  // 005B2831 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005B2833 lea eax, [edx+esi*4]
loc_005B2836:
    c.edi = R32(c.eax);  // 005B2836 mov edi, [eax]
    Push(c, 0xCu);  // 005B2838 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B2840);  // 005B283A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B2840 add esp, 0x04
    if (c.eax != 0) {  // 005B2845 jz 0x005B2855
        W32(c.eax, 0x7F5BA0u);  // 005B2847 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 005B284D mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 005B2850 mov [eax+0x08], edi
        goto loc_005B2857;  // 005B2853 jmp 0x005B2857
    }
    c.eax = 0u;  // 005B2855 xor eax, eax
loc_005B2857:
    Push(c, 0x0u);  // 005B2857 push 0x00
    Push(c, c.eax);  // 005B2859 push eax
    Push(c, c.edi);  // 005B285A push edi
    Push(c, 0x0u);  // 005B285B push 0x00
    Push(c, 0x0u);  // 005B285D push 0x00
    Push(c, 0x0u);  // 005B285F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B2867);  // 005B2861 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B2867 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDF0u);  // 005B286C mov ecx, [eax+0xDF0]
    c.esp = c.esp + 0x18u;  // 005B2872 add esp, 0x18
    c.edx = 0u;  // 005B2875 xor edx, edx
    c.esi = c.esi + 1u;  // 005B2877 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005B287A setl dl
    c.ecx = c.edx;  // 005B287D mov ecx, edx
    if (c.ecx != 0) goto loc_005B2810;  // 005B2881 jnz 0x005B2810
    c.esi = R32(c.eax + 0x4u);  // 005B2883 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005B2886 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B288E);  // 005B2888 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B288E add esp, 0x04
    if (c.eax != 0) {  // 005B2893 jz 0x005B28A7
        W32(c.eax, 0x7F5BA0u);  // 005B2895 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56DEB0u);  // 005B289B mov dword ptr [eax+0x04], 0x56DEB0
        W32(c.eax + 0x8u, c.esi);  // 005B28A2 mov [eax+0x08], esi
        goto loc_005B28A9;  // 005B28A5 jmp 0x005B28A9
    }
    c.eax = 0u;  // 005B28A7 xor eax, eax
loc_005B28A9:
    Push(c, 0x0u);  // 005B28A9 push 0x00
    Push(c, c.eax);  // 005B28AB push eax
    Push(c, c.esi);  // 005B28AC push esi
    Push(c, 0x0u);  // 005B28AD push 0x00
    Push(c, 0x0u);  // 005B28AF push 0x00
    Push(c, 0x0u);  // 005B28B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B28B9);  // 005B28B3 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B28B9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B28BE add esp, 0x18
    if (c.eax != 0) {  // 005B28C3 jz 0x005B28CA
        c.eax = c.eax + 0x4u;  // 005B28C5 add eax, 0x04
        goto loc_005B28CC;  // 005B28C8 jmp 0x005B28CC
    }
    c.eax = 0u;  // 005B28CA xor eax, eax
loc_005B28CC:
    c.esi = R32(c.eax);  // 005B28CC mov esi, [eax]
    Push(c, 0xCu);  // 005B28CE push 0x0C
    CallAt(c, R32(0x922928u), 0x005B28D6);  // 005B28D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B28D6 add esp, 0x04
    if (c.eax != 0) {  // 005B28DB jz 0x005B28EF
        W32(c.eax, 0x7F5BA0u);  // 005B28DD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56E120u);  // 005B28E3 mov dword ptr [eax+0x04], 0x56E120
        W32(c.eax + 0x8u, c.esi);  // 005B28EA mov [eax+0x08], esi
        goto loc_005B28F1;  // 005B28ED jmp 0x005B28F1
    }
    c.eax = 0u;  // 005B28EF xor eax, eax
loc_005B28F1:
    Push(c, 0x0u);  // 005B28F1 push 0x00
    Push(c, c.eax);  // 005B28F3 push eax
    Push(c, c.esi);  // 005B28F4 push esi
    Push(c, 0x0u);  // 005B28F5 push 0x00
    Push(c, 0x0u);  // 005B28F7 push 0x00
    Push(c, 0x0u);  // 005B28F9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B2901);  // 005B28FB call [0x0092216C]
    LoadSS(c, 0, R32(0x8086ACu));  // 005B2901 movss xmm0, dword ptr [0x008086AC]
    c.ecx = R32(0x921E68u);  // 005B2909 mov ecx, [0x00921E68]
    c.eax = c.esp + 0x28u;  // 005B290F lea eax, [esp+0x28]
    Push(c, c.eax);  // 005B2913 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005B2914 movss [esp+0x2C], xmm0
    c.xmm[0] = X86Xmm{};  // 005B291A xorps xmm0, xmm0
    Push(c, c.ecx);  // 005B291D push ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005B291E movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005B2924 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227FCu), 0x005B2930);  // 005B292A call [0x009227FC]
    c.eax = R32(0x921E54u);  // 005B2930 mov eax, [0x00921E54]
    c.esp = c.esp + 0x20u;  // 005B2935 add esp, 0x20
    if (c.eax != 0) {  // 005B293A jz 0x005B2941
        c.eax = c.eax + 0x4u;  // 005B293C add eax, 0x04
        goto loc_005B2943;  // 005B293F jmp 0x005B2943
    }
    c.eax = 0u;  // 005B2941 xor eax, eax
loc_005B2943:
    c.esi = R32(c.eax);  // 005B2943 mov esi, [eax]
    Push(c, 0xCu);  // 005B2945 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B294D);  // 005B2947 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B294D add esp, 0x04
    if (c.eax != 0) {  // 005B2952 jz 0x005B2966
        W32(c.eax, 0x7F5BA0u);  // 005B2954 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B1870u);  // 005B295A mov dword ptr [eax+0x04], 0x5B1870
        W32(c.eax + 0x8u, c.esi);  // 005B2961 mov [eax+0x08], esi
        goto loc_005B2968;  // 005B2964 jmp 0x005B2968
    }
    c.eax = 0u;  // 005B2966 xor eax, eax
loc_005B2968:
    Push(c, 0x0u);  // 005B2968 push 0x00
    Push(c, c.eax);  // 005B296A push eax
    Push(c, c.esi);  // 005B296B push esi
    Push(c, 0x0u);  // 005B296C push 0x00
    Push(c, 0x0u);  // 005B296E push 0x00
    Push(c, 0x0u);  // 005B2970 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B2978);  // 005B2972 call [0x0092216C]
    c.edx = R32(0x921E54u);  // 005B2978 mov edx, [0x00921E54]
    Push(c, 0x40400000u);  // 005B297E push 0x40400000
    W8(c.edx + 0xA14u, uint8_t(0x1u));  // 005B2983 mov byte ptr [edx+0xA14], 0x01
    CallAt(c, 0x0011E4F0, 0x005B298F);  // 005B298A call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B298F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2995 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B299B add esi, 0xC94
    c.esp = c.esp + 0x1Cu;  // 005B29A1 add esp, 0x1C
    if (int32_t(c.eax) == 0) {  // 005B29A6 jnbe 0x005B29B3
        Push(c, 0x4u);  // 005B29A8 push 0x04
        Push(c, 0x1u);  // 005B29AA push 0x01
        c.ecx = c.esi;  // 005B29AC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B29B3);  // 005B29AE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B29B3 mov esi, [esi]
    c.esi = R32(c.esi);  // 005B29B5 mov esi, [esi]
    Push(c, 0x14u);  // 005B29B7 push 0x14
    CallAt(c, R32(0x922928u), 0x005B29BF);  // 005B29B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B29BF add esp, 0x04
    if (c.eax != 0) {  // 005B29C4 jz 0x005B29E6
        W32(c.eax, 0x7FFB9Cu);  // 005B29C6 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x597C00u);  // 005B29CC mov dword ptr [eax+0x04], 0x597C00
        W32(c.eax + 0x8u, c.esi);  // 005B29D3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x7u);  // 005B29D6 mov dword ptr [eax+0x0C], 0x07
        W32(c.eax + 0x10u, 0x3u);  // 005B29DD mov dword ptr [eax+0x10], 0x03
        goto loc_005B29E8;  // 005B29E4 jmp 0x005B29E8
    }
    c.eax = 0u;  // 005B29E6 xor eax, eax
loc_005B29E8:
    Push(c, 0x0u);  // 005B29E8 push 0x00
    Push(c, c.eax);  // 005B29EA push eax
    Push(c, c.esi);  // 005B29EB push esi
    Push(c, 0x0u);  // 005B29EC push 0x00
    Push(c, 0x0u);  // 005B29EE push 0x00
    Push(c, 0x0u);  // 005B29F0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B29F8);  // 005B29F2 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B29F8 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B29FD add esp, 0x18
    if (c.eax != 0) {  // 005B2A02 jz 0x005B2A09
        c.eax = c.eax + 0x4u;  // 005B2A04 add eax, 0x04
        goto loc_005B2A0B;  // 005B2A07 jmp 0x005B2A0B
    }
    c.eax = 0u;  // 005B2A09 xor eax, eax
loc_005B2A0B:
    c.eax = R32(c.eax);  // 005B2A0B mov eax, [eax]
    Push(c, 0x8FC630C1u);  // 005B2A0D push 0x8FC630C1
    Push(c, c.eax);  // 005B2A12 push eax
    CallAt(c, R32(0x922188u), 0x005B2A19);  // 005B2A13 call [0x00922188]
    Push(c, 0x41A00000u);  // 005B2A19 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x005B2A23);  // 005B2A1E call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B2A23 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2A29 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2A2F add esi, 0xC94
    c.esp = c.esp + 0xCu;  // 005B2A35 add esp, 0x0C
    ua = c.eax;
    c.edi = 0x7u;  // 005B2A3A mov edi, 0x07
    c.ebp = c.edi;  // 005B2A3F mov ebp, edi
    if (int32_t(ua) == 0) {  // 005B2A41 jnbe 0x005B2A4E
        Push(c, 0x4u);  // 005B2A43 push 0x04
        Push(c, 0x1u);  // 005B2A45 push 0x01
        c.ecx = c.esi;  // 005B2A47 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2A4E);  // 005B2A49 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2A4E mov esi, [esi]
    c.eax = R32(c.esi);  // 005B2A50 mov eax, [esi]
    Push(c, c.ecx);  // 005B2A52 push ecx
    c.ecx = c.esp;  // 005B2A53 mov ecx, esp
    Push(c, c.edi);  // 005B2A55 push edi
    Push(c, c.ebp);  // 005B2A56 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B2A57 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B2A5A push ecx
    c.ecx = c.esp;  // 005B2A5B mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2A5D mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B2A64);  // 005B2A5F call 0x00593690
    Push(c, 0x40C00000u);  // 005B2A64 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x005B2A6E);  // 005B2A69 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 005B2A6E add esp, 0x14
    Push(c, 0x80747Cu);  // 005B2A71 push 0x80747C
    c.ecx = c.esp + 0x10u;  // 005B2A76 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B2A7F);  // 005B2A7A call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005B2A7F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005B2A85 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005B2A8B add esi, 0xCFC
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x24u, 0x6u);  // 005B2A94 mov dword ptr [esp+0x24], 0x06
    if (ua <= ub) {  // 005B2A9C jnbe 0x005B2AA9
        Push(c, 0x6u);  // 005B2A9E push 0x06
        Push(c, 0x3u);  // 005B2AA0 push 0x03
        c.ecx = c.esi;  // 005B2AA2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2AA9);  // 005B2AA4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2AA9 mov esi, [esi]
    Push(c, 0x0u);  // 005B2AAB push 0x00
    Push(c, 0x0u);  // 005B2AAD push 0x00
    Push(c, 0x0u);  // 005B2AAF push 0x00
    c.eax = c.esp + 0x18u;  // 005B2AB1 lea eax, [esp+0x18]
    c.esi = c.esi + 0x8u;  // 005B2AB5 add esi, 0x08
    c.esi = R32(c.esi);  // 005B2AB8 mov esi, [esi]
    Push(c, c.eax);  // 005B2ABA push eax
    Push(c, c.esi);  // 005B2ABB push esi
    CallAt(c, R32(0x9221DCu), 0x005B2AC2);  // 005B2ABC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B2AC2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005B2AC5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005B2AC9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B2AD6);  // 005B2AD1 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B2AD6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005B2AE0);  // 005B2ADB call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B2AE0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2AE6 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2AEC add esi, 0xC94
    c.esp = c.esp + 0x4u;  // 005B2AF2 add esp, 0x04
    ua = c.eax;
    c.edi = 0x10u;  // 005B2AF7 mov edi, 0x10
    c.ebp = 0x3u;  // 005B2AFC mov ebp, 0x03
    if (int32_t(ua) == 0) {  // 005B2B01 jnbe 0x005B2B0E
        Push(c, 0x4u);  // 005B2B03 push 0x04
        Push(c, 0x1u);  // 005B2B05 push 0x01
        c.ecx = c.esi;  // 005B2B07 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2B0E);  // 005B2B09 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2B0E mov esi, [esi]
    c.eax = R32(c.esi);  // 005B2B10 mov eax, [esi]
    Push(c, c.ecx);  // 005B2B12 push ecx
    c.ecx = c.esp;  // 005B2B13 mov ecx, esp
    Push(c, c.edi);  // 005B2B15 push edi
    Push(c, c.ebp);  // 005B2B16 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B2B17 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B2B1A push ecx
    c.ecx = c.esp;  // 005B2B1B mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2B1D mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B2B24);  // 005B2B1F call 0x00593690
    Push(c, 0x40800000u);  // 005B2B24 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005B2B2E);  // 005B2B29 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 005B2B2E add esp, 0x14
    Push(c, 0x80747Cu);  // 005B2B31 push 0x80747C
    c.ecx = c.esp + 0x10u;  // 005B2B36 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B2B3F);  // 005B2B3A call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005B2B3F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005B2B45 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005B2B4B add esi, 0xCFC
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x24u, 0x7u);  // 005B2B54 mov dword ptr [esp+0x24], 0x07
    if (ua <= ub) {  // 005B2B5C jnbe 0x005B2B69
        Push(c, 0x6u);  // 005B2B5E push 0x06
        Push(c, 0x3u);  // 005B2B60 push 0x03
        c.ecx = c.esi;  // 005B2B62 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2B69);  // 005B2B64 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005B2B69 mov eax, [esi]
    Push(c, 0x0u);  // 005B2B6B push 0x00
    Push(c, 0x0u);  // 005B2B6D push 0x00
    c.eax = c.eax + 0x8u;  // 005B2B6F add eax, 0x08
    c.eax = R32(c.eax);  // 005B2B72 mov eax, [eax]
    Push(c, 0x0u);  // 005B2B74 push 0x00
    c.ecx = c.esp + 0x18u;  // 005B2B76 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005B2B7A push ecx
    Push(c, c.eax);  // 005B2B7B push eax
    CallAt(c, R32(0x9221DCu), 0x005B2B82);  // 005B2B7C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B2B82 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005B2B85 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005B2B89 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B2B96);  // 005B2B91 call 0x0011D640
    Push(c, 0x3F000000u);  // 005B2B96 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005B2BA0);  // 005B2B9B call 0x0011E4F0
    c.eax = c.esp;  // 005B2BA0 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005B2BA2 mov byte ptr [eax], 0x01
    W32(c.esp + 0x10u, c.esp);  // 005B2BA5 mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B2BA9 push ecx
    c.eax = c.esp;  // 005B2BAA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B2BAC mov [esp+0x14], esp
    W32(c.eax, 0x4u);  // 005B2BB0 mov dword ptr [eax], 0x04
    Push(c, c.ecx);  // 005B2BB6 push ecx
    c.eax = c.esp;  // 005B2BB7 mov eax, esp
    W32(c.eax, 0x7u);  // 005B2BB9 mov dword ptr [eax], 0x07
    c.esi = R32(0x921E54u);  // 005B2BBF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2BC5 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2BCB add esi, 0xC94
    ua = c.eax;
    W32(c.esp + 0x18u, c.esp);  // 005B2BD3 mov [esp+0x18], esp
    if (int32_t(ua) == 0) {  // 005B2BD7 jnbe 0x005B2BE4
        Push(c, 0x4u);  // 005B2BD9 push 0x04
        Push(c, 0x1u);  // 005B2BDB push 0x01
        c.ecx = c.esi;  // 005B2BDD mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2BE4);  // 005B2BDF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2BE4 mov esi, [esi]
    c.edx = R32(c.esi);  // 005B2BE6 mov edx, [esi]
    Push(c, c.ecx);  // 005B2BE8 push ecx
    c.eax = c.esp;  // 005B2BE9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005B2BEB mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005B2BEF mov [eax], edx
    CallAt(c, 0x00593690, 0x005B2BF6);  // 005B2BF1 call 0x00593690
    Push(c, 0x3F800000u);  // 005B2BF6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005B2C00);  // 005B2BFB call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B2C00 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2C06 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2C0C add esi, 0xC94
    c.edi = 0x5u;  // 005B2C12 mov edi, 0x05
    c.esp = c.esp + 0x14u;  // 005B2C17 add esp, 0x14
    ua = c.eax; ub = c.edi;
    c.ebp = 0x7u;  // 005B2C1C mov ebp, 0x07
    if (ua <= ub) {  // 005B2C21 jnbe 0x005B2C2E
        Push(c, 0x9u);  // 005B2C23 push 0x09
        Push(c, 0x6u);  // 005B2C25 push 0x06
        c.ecx = c.esi;  // 005B2C27 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2C2E);  // 005B2C29 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005B2C2E mov eax, [esi]
    Push(c, c.ecx);  // 005B2C30 push ecx
    c.ecx = c.esp;  // 005B2C31 mov ecx, esp
    Push(c, c.edi);  // 005B2C33 push edi
    c.eax = c.eax + 0x14u;  // 005B2C34 add eax, 0x14
    c.eax = R32(c.eax);  // 005B2C37 mov eax, [eax]
    Push(c, c.ebp);  // 005B2C39 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B2C3A mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B2C3D push ecx
    c.ecx = c.esp;  // 005B2C3E mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2C40 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B2C47);  // 005B2C42 call 0x00593690
    c.esi = R32(0x921E54u);  // 005B2C47 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2C4D mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2C53 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 005B2C59 add esp, 0x10
    ua = c.eax;
    c.edi = 0x6u;  // 005B2C5E mov edi, 0x06
    c.ebp = 0x7u;  // 005B2C63 mov ebp, 0x07
    if (int32_t(ua) == 0) {  // 005B2C68 jnbe 0x005B2C75
        Push(c, 0x4u);  // 005B2C6A push 0x04
        Push(c, 0x1u);  // 005B2C6C push 0x01
        c.ecx = c.esi;  // 005B2C6E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2C75);  // 005B2C70 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2C75 mov esi, [esi]
    c.eax = R32(c.esi);  // 005B2C77 mov eax, [esi]
    Push(c, c.ecx);  // 005B2C79 push ecx
    c.ecx = c.esp;  // 005B2C7A mov ecx, esp
    Push(c, c.edi);  // 005B2C7C push edi
    Push(c, c.ebp);  // 005B2C7D push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B2C7E mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B2C81 push ecx
    c.ecx = c.esp;  // 005B2C82 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2C84 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B2C8B);  // 005B2C86 call 0x00593690
    c.esp = c.esp + 0x10u;  // 005B2C8B add esp, 0x10
    c.ecx = R32(c.esp + 0x1Cu);  // 005B2C8E mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 005B2C92 pop edi
    c.esi = Pop(c);  // 005B2C93 pop esi
    W32(c.fs_base, c.ecx);  // 005B2C94 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005B2C9B pop ebp
    c.esp = c.esp + 0x1Cu;  // 005B2C9C add esp, 0x1C
    return Ret(c);  // 005B2C9F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00572540) { decomp::BroLvl_liberator_WaitTill_572540(ctx); }
DECOMP_FUNC(005730B0) { decomp::BroLvl_liberator_WaitLoop_5730B0(ctx); }
DECOMP_FUNC(00576550) { decomp::BroLvl_liberator_WaitLoop_576550(ctx); }
DECOMP_FUNC(0057BDB0) { decomp::BroLvl_liberator_WaitTillLoop_57BDB0(ctx); }
DECOMP_FUNC(00590A40) { decomp::BroLvl_liberator_RunOn_590A40(ctx); }
DECOMP_FUNC(00597CC0) { decomp::BroLvl_liberator_WaitLoop_597CC0(ctx); }
DECOMP_FUNC(0059C140) { decomp::BroLvl_liberator_BombTargetDestroyed_Wait_59C140(ctx); }
DECOMP_FUNC(0059C8A0) { decomp::BroLvl_liberator_BombTargetDamaged_Wait_59C8A0(ctx); }
DECOMP_FUNC(0059E7BD) { decomp::BroLvl_liberator_WaitTillLoop_59E7BD(ctx); }
DECOMP_FUNC(005AFAA0) { decomp::BroLvl_liberator_SetupBomberModels_WaitTill_5AFAA0(ctx); }
DECOMP_FUNC(005B280D) { decomp::BroLvl_liberator_GeneratorUse_WaitLoop_5B280D(ctx); }
