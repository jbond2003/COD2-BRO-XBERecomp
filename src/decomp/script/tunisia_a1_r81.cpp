// script / TUNISIA mission section, agent 1 round 81: tunisia level script functions (one per code shape; the functions of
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

// BroLvl_tunisia_EngineSmokeTrail_WaitLoop_4B3FD0 (004B3FD0): the texts tag_engine, script_origin, smk_trail_thick_lg_black_a; calls ScriptString_FromText, ScrField_Default_4C9E9556, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x9223C4, 0x92261C, 0x9222F0, 0x9224FC, 0x922B38, 0x922B20, 0x922268, 0x9221DC, 0x922230; a loop; an SEH frame
void BroLvl_tunisia_EngineSmokeTrail_WaitLoop_4B3FD0(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004B3FD0 push 0xFFFFFFFF
    Push(c, 0x34346Bu);  // 004B3FD2 push 0x34346B
    c.eax = R32(c.fs_base);  // 004B3FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B3FDD push eax
    W32(c.fs_base, c.esp);  // 004B3FDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004B3FE5 sub esp, 0x44
    Push(c, c.ebx);  // 004B3FE8 push ebx
    Push(c, c.ebp);  // 004B3FE9 push ebp
    Push(c, c.esi);  // 004B3FEA push esi
    c.esi = R32(c.esp + 0x60u);  // 004B3FEB mov esi, [esp+0x60]
    Push(c, c.edi);  // 004B3FEF push edi
    Push(c, 0x6730AE8u);  // 004B3FF0 push 0x6730AE8
    Push(c, c.esi);  // 004B3FF5 push esi
    CallAt(c, R32(0x922188u), 0x004B3FFC);  // 004B3FF6 call [0x00922188]
    LoadSS(c, 0, R32(0x83ECD8u));  // 004B3FFC movss xmm0, dword ptr [0x0083ECD8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004B4004 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EB4Cu));  // 004B400A movss xmm0, dword ptr [0x0083EB4C]
    c.esp = c.esp + 0x8u;  // 004B4012 add esp, 0x08
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004B4015 movss [esp+0x64], xmm0
    CallAt(c, R32(0x9223C4u), 0x004B4021);  // 004B401B call [0x009223C4]
    Push(c, 0x7FCF20u);  // 004B4021 push 0x7FCF20
    c.ecx = c.esp + 0x18u;  // 004B4026 lea ecx, [esp+0x18]
    c.ebp = c.eax + 0x2710u;  // 004B402A lea ebp, [eax+0x2710]
    CallAt(c, 0x0011EB50, 0x004B4035);  // 004B4030 call 0x0011EB50
    Push(c, 0x83AB88u);  // 004B4035 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 004B403A lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, 0x0u);  // 004B403E mov dword ptr [esp+0x60], 0x00
    CallAt(c, 0x0011EB50, 0x004B404B);  // 004B4046 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004B404B movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 004B4053 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004B4057 push eax
    c.ecx = c.esp + 0x28u;  // 004B4058 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004B405C push ecx
    Push(c, c.esi);  // 004B405D push esi
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 004B405E mov byte ptr [esp+0x68], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004B4063 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004B4069 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004B406F movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x004B407B);  // 004B4075 call [0x0092261C]
    c.edx = R32(c.esp + 0x30u);  // 004B407B mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 004B407F mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 004B4083 mov ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 004B4087 mov [esp+0x3C], edx
    Push(c, 0x0u);  // 004B408B push 0x00
    c.edx = c.esp + 0x40u;  // 004B408D lea edx, [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 004B4091 mov [esp+0x44], eax
    Push(c, c.edx);  // 004B4095 push edx
    c.eax = c.esp + 0x24u;  // 004B4096 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004B409A push eax
    W32(c.esp + 0x50u, c.ecx);  // 004B409B mov [esp+0x50], ecx
    CallAt(c, R32(0x9222F0u), 0x004B40A5);  // 004B409F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004B40A5 add esp, 0x14
    c.edi = c.eax;  // 004B40A8 mov edi, eax
    c.eax = c.esp;  // 004B40AA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004B40AC mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B40B0 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B40B7);  // 004B40B2 call 0x0012A050
    c.esp = c.esp + 0x4u;  // 004B40B7 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 004B40BA lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 004B40BE mov [eax], edi
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 004B40C0 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x004B40CA);  // 004B40C5 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004B40CA or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 004B40CD lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 004B40D1 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x004B40DA);  // 004B40D5 call 0x0011D640
    Push(c, c.ecx);  // 004B40DA push ecx
    c.eax = c.esp;  // 004B40DB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004B40DD mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B40E1 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B40E8);  // 004B40E3 call 0x0012A050
    c.eax = R32(c.eax);  // 004B40E8 mov eax, [eax]
    Push(c, c.esi);  // 004B40EA push esi
    Push(c, c.eax);  // 004B40EB push eax
    CallAt(c, R32(0x9224FCu), 0x004B40F2);  // 004B40EC call [0x009224FC]
    c.esp = c.esp + 0xCu;  // 004B40F2 add esp, 0x0C
    c.edi = 0x2u;  // 004B40F5 mov edi, 0x02
    c.ebx = c.ebx;  // 004B40FA lea ebx, [ebx]
loc_004B4100:
    Push(c, c.esi);  // 004B4100 push esi
    CallAt(c, R32(0x922B38u), 0x004B4107);  // 004B4101 call [0x00922B38]
    x87_push(c, double(F(0x83EB90u)));  // 004B4107 fld [0x0083EB90]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004B410D fxch st1
    c.esp = c.esp + 0x4u;  // 004B410F add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004B4112 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004B4114 fstp st0
    if (da > db) {  // 004B4116 jbe 0x004B411F
        c.eax = 0x1u;  // 004B4118 mov eax, 0x01
        goto loc_004B4121;  // 004B411D jmp 0x004B4121
    }
    c.eax = 0u;  // 004B411F xor eax, eax
loc_004B4121:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B4121 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004B412C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004B42AB;  // 004B4130 jnp 0x004B42AB
    CallAt(c, R32(0x9223C4u), 0x004B413C);  // 004B4136 call [0x009223C4]
    c.ecx = 0u;  // 004B413C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) > int32_t(c.eax)) ? 1u : 0u);  // 004B4140 setnle cl
    c.eax = c.ecx;  // 004B4143 mov eax, ecx
    if (c.eax == 0) goto loc_004B42AB;  // 004B4147 jz 0x004B42AB
    Push(c, c.ecx);  // 004B414D push ecx
    c.eax = c.esp;  // 004B414E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004B4150 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B4154 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B415B);  // 004B4156 call 0x0012A050
    c.edx = R32(c.eax);  // 004B415B mov edx, [eax]
    Push(c, c.edx);  // 004B415D push edx
    c.eax = c.esp + 0x44u;  // 004B415E lea eax, [esp+0x44]
    Push(c, c.eax);  // 004B4162 push eax
    CallAt(c, R32(0x922B20u), 0x004B4169);  // 004B4163 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B4169 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 004B416B mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B416F mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 004B4172 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 004B4176 mov eax, [eax+0x08]
    Push(c, 0x3D4CCCCDu);  // 004B4179 push 0x3D4CCCCD
    W32(c.esp + 0x3Cu, c.eax);  // 004B417E mov [esp+0x3C], eax
    CallAt(c, 0x0011E4F0, 0x004B4187);  // 004B4182 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004B4187 add esp, 0x0C
    c.eax = c.esp;  // 004B418A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004B418C mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B4190 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B4197);  // 004B4192 call 0x0012A050
    c.ecx = R32(c.eax);  // 004B4197 mov ecx, [eax]
    Push(c, c.ecx);  // 004B4199 push ecx
    c.edx = c.esp + 0x50u;  // 004B419A lea edx, [esp+0x50]
    Push(c, c.edx);  // 004B419E push edx
    CallAt(c, R32(0x922B20u), 0x004B41A5);  // 004B419F call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B41A5 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 004B41A7 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B41AB mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 004B41AE mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 004B41B2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 004B41B5 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004B41B9 push ecx
    c.edx = c.esp + 0x34u;  // 004B41BA lea edx, [esp+0x34]
    Push(c, c.edx);  // 004B41BE push edx
    W32(c.esp + 0x4Cu, c.eax);  // 004B41BF mov [esp+0x4C], eax
    CallAt(c, R32(0x922268u), 0x004B41C9);  // 004B41C3 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B41C9 fadd [esp+0x78]
    Push(c, c.esi);  // 004B41CD push esi
    FstpF(c, c.esp + 0x7Cu);  // 004B41CE fstp [esp+0x7C]
    CallAt(c, R32(0x922B38u), 0x004B41D8);  // 004B41D2 call [0x00922B38]
    x87_push(c, double(F(0x83EB20u)));  // 004B41D8 fld [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 004B41DE add esp, 0x18
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004B41E1 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004B41E3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004B41E5 fstp st0
    if (da > db) {  // 004B41E7 jbe 0x004B41F0
        c.eax = 0x1u;  // 004B41E9 mov eax, 0x01
        goto loc_004B41F2;  // 004B41EE jmp 0x004B41F2
    }
    c.eax = 0u;  // 004B41F0 xor eax, eax
loc_004B41F2:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B41F2 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004B41FD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004B4100;  // 004B4201 jnp 0x004B4100
    c.ecx = R32(c.esp + 0x64u);  // 004B4207 mov ecx, [esp+0x64]
    c.eax = R32(c.esp + 0x1Cu);  // 004B420B mov eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 004B420F mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004B4213 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004B4219 mov [esp+0x10], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 004B4222 jbe 0x004B422B
        c.eax = 0x1u;  // 004B4224 mov eax, 0x01
        goto loc_004B422D;  // 004B4229 jmp 0x004B422D
    }
    c.eax = 0u;  // 004B422B xor eax, eax
loc_004B422D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B422D cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004B4238 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004B4100;  // 004B423C jnp 0x004B4100
    Push(c, c.esi);  // 004B4242 push esi
    CallAt(c, R32(0x922B38u), 0x004B4249);  // 004B4243 call [0x00922B38]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004B4249 fstp st0
    c.esp = c.esp + 0x4u;  // 004B424B add esp, 0x04
    Push(c, 0x7FCF04u);  // 004B424E push 0x7FCF04
    c.ecx = c.esp + 0x18u;  // 004B4253 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004B425C);  // 004B4257 call 0x0011EB50
    Push(c, c.ecx);  // 004B425C push ecx
    c.eax = c.esp;  // 004B425D mov eax, esp
    W32(c.esp + 0x60u, c.edi);  // 004B425F mov [esp+0x60], edi
    W32(c.esp + 0x24u, c.esp);  // 004B4263 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B4267 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B426E);  // 004B4269 call 0x0012A050
    c.eax = R32(c.eax);  // 004B426E mov eax, [eax]
    Push(c, 0x0u);  // 004B4270 push 0x00
    Push(c, 0x0u);  // 004B4272 push 0x00
    Push(c, 0x0u);  // 004B4274 push 0x00
    c.edx = c.esp + 0x24u;  // 004B4276 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004B427A push edx
    Push(c, c.eax);  // 004B427B push eax
    CallAt(c, R32(0x9221DCu), 0x004B4282);  // 004B427C call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 004B4282 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004B4285 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 004B4289 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x004B4292);  // 004B428D call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 004B4292 movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECD8u);  // 004B4298 subss xmm0, [0x0083ECD8]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004B42A0 movss [esp+0x64], xmm0
    goto loc_004B4100;  // 004B42A6 jmp 0x004B4100
loc_004B42AB:
    CallAt(c, R32(0x9223C4u), 0x004B42B1);  // 004B42AB call [0x009223C4]
    c.ecx = 0u;  // 004B42B1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) > int32_t(c.eax)) ? 1u : 0u);  // 004B42B5 setnle cl
    c.eax = c.ecx;  // 004B42B8 mov eax, ecx
    if (c.eax == 0) goto loc_004B433A;  // 004B42BC jz 0x004B433A
    c.edi = 0x3u;  // 004B42BE mov edi, 0x03
    goto loc_004B42D0;  // 004B42C3 jmp 0x004B42D0
loc_004B42D0:
    Push(c, 0x7FCF04u);  // 004B42D0 push 0x7FCF04
    c.ecx = c.esp + 0x1Cu;  // 004B42D5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004B42DE);  // 004B42D9 call 0x0011EB50
    Push(c, c.ecx);  // 004B42DE push ecx
    c.eax = c.esp;  // 004B42DF mov eax, esp
    W32(c.esp + 0x60u, c.edi);  // 004B42E1 mov [esp+0x60], edi
    W32(c.esp + 0x68u, c.esp);  // 004B42E5 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 004B42E9 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B42F0);  // 004B42EB call 0x0012A050
    c.eax = R32(c.eax);  // 004B42F0 mov eax, [eax]
    Push(c, 0x0u);  // 004B42F2 push 0x00
    Push(c, 0x0u);  // 004B42F4 push 0x00
    Push(c, 0x0u);  // 004B42F6 push 0x00
    c.edx = c.esp + 0x28u;  // 004B42F8 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004B42FC push edx
    Push(c, c.eax);  // 004B42FD push eax
    CallAt(c, R32(0x9221DCu), 0x004B4304);  // 004B42FE call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 004B4304 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004B4307 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 004B430B mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x004B4314);  // 004B430F call 0x0011D640
    Push(c, 0x3E99999Au);  // 004B4314 push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x004B431F);  // 004B4319 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B431F fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 004B4325 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B432D);  // 004B4328 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004B432D add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x004B4336);  // 004B4330 call [0x009223C4]
    if (int32_t(c.ebp) > int32_t(c.eax)) goto loc_004B42D0;  // 004B4338 jnle 0x004B42D0
loc_004B433A:
    c.ecx = R32(c.esp + 0x54u);  // 004B433A mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 004B433E pop edi
    c.esi = Pop(c);  // 004B433F pop esi
    c.ebp = Pop(c);  // 004B4340 pop ebp
    W32(c.fs_base, c.ecx);  // 004B4341 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B4348 pop ebx
    c.esp = c.esp + 0x50u;  // 004B4349 add esp, 0x50
    return Ret(c);  // 004B434C ret
}

// BroLvl_tunisia_CrossroadsDkramerGuys_WaitLoop_4BFAD0 (004BFAD0): the texts targetname, dkramer_46, dkramer_12, dkramer_47, stopthink; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_HashName; the script interface's 0x9221D0, 0x922214, 0x922210, 0x92297C, 0x9221A4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_tunisia_CrossroadsDkramerGuys_WaitLoop_4BFAD0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BFAD0 push 0xFFFFFFFF
    Push(c, 0x343F24u);  // 004BFAD2 push 0x343F24
    c.eax = R32(c.fs_base);  // 004BFAD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BFADD push eax
    W32(c.fs_base, c.esp);  // 004BFADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004BFAE5 sub esp, 0x0C
    Push(c, c.ebp);  // 004BFAE8 push ebp
    Push(c, c.esi);  // 004BFAE9 push esi
    Push(c, c.edi);  // 004BFAEA push edi
    Push(c, 0x82DDA8u);  // 004BFAEB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004BFAF0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BFAF9);  // 004BFAF4 call 0x0011EB50
    Push(c, 0x7FDFC4u);  // 004BFAF9 push 0x7FDFC4
    c.ecx = c.esp + 0x10u;  // 004BFAFE lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 004BFB02 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x004BFB0F);  // 004BFB0A call 0x0011EB50
    Push(c, 0x0u);  // 004BFB0F push 0x00
    Push(c, 0x0u);  // 004BFB11 push 0x00
    c.eax = c.esp + 0x18u;  // 004BFB13 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004BFB17 push eax
    c.ecx = c.esp + 0x18u;  // 004BFB18 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004BFB1C push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004BFB1D mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221D0u), 0x004BFB28);  // 004BFB22 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004BFB28 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004BFB2B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004BFB2F mov edi, eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 004BFB31 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x004BFB3B);  // 004BFB36 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 004BFB3B or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 004BFB3E lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 004BFB42 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004BFB4B);  // 004BFB46 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004BFB4B push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004BFB50 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BFB59);  // 004BFB54 call 0x0011EB50
    Push(c, 0x7FDFB8u);  // 004BFB59 push 0x7FDFB8
    c.ecx = c.esp + 0x14u;  // 004BFB5E lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x2u);  // 004BFB62 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x004BFB6F);  // 004BFB6A call 0x0011EB50
    Push(c, 0x0u);  // 004BFB6F push 0x00
    Push(c, 0x0u);  // 004BFB71 push 0x00
    c.edx = c.esp + 0x14u;  // 004BFB73 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004BFB77 push edx
    c.eax = c.esp + 0x1Cu;  // 004BFB78 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004BFB7C push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 004BFB7D mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221D0u), 0x004BFB88);  // 004BFB82 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004BFB88 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004BFB8B lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004BFB8F mov ebp, eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 004BFB91 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x004BFB9B);  // 004BFB96 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004BFB9B lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 004BFB9F mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004BFBA8);  // 004BFBA3 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004BFBA8 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004BFBAD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BFBB6);  // 004BFBB1 call 0x0011EB50
    Push(c, 0x7FDFACu);  // 004BFBB6 push 0x7FDFAC
    c.ecx = c.esp + 0x14u;  // 004BFBBB lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x4u);  // 004BFBBF mov dword ptr [esp+0x24], 0x04
    CallAt(c, 0x0011EB50, 0x004BFBCC);  // 004BFBC7 call 0x0011EB50
    Push(c, 0x0u);  // 004BFBCC push 0x00
    Push(c, 0x0u);  // 004BFBCE push 0x00
    c.ecx = c.esp + 0x14u;  // 004BFBD0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004BFBD4 push ecx
    c.edx = c.esp + 0x1Cu;  // 004BFBD5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004BFBD9 push edx
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 004BFBDA mov byte ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9221D0u), 0x004BFBE5);  // 004BFBDF call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004BFBE5 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004BFBE8 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 004BFBEC mov [esp+0x14], eax
    W8(c.esp + 0x20u, uint8_t(0x4u));  // 004BFBF0 mov byte ptr [esp+0x20], 0x04
    CallAt(c, 0x0011D640, 0x004BFBFA);  // 004BFBF5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004BFBFA lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 004BFBFE mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004BFC07);  // 004BFC02 call 0x0011D640
    goto loc_004BFC10;  // 004BFC07 jmp 0x004BFC10
loc_004BFC10:
    c.esi = R32(0x921D6Cu);  // 004BFC10 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFC16 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFC1C add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004BFC24 jnbe 0x004BFC31
        Push(c, 0x4u);  // 004BFC26 push 0x04
        Push(c, 0x1u);  // 004BFC28 push 0x01
        c.ecx = c.esi;  // 004BFC2A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFC31);  // 004BFC2C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004BFC31 mov esi, [esi]
    c.eax = R32(c.esi);  // 004BFC33 mov eax, [esi]
    Push(c, c.eax);  // 004BFC35 push eax
    CallAt(c, R32(0x922214u), 0x004BFC3C);  // 004BFC36 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BFC3C add esp, 0x04
    if (c.eax == 0) goto loc_004BFC85;  // 004BFC41 jz 0x004BFC85
    c.esi = R32(0x921D6Cu);  // 004BFC43 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFC49 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFC4F add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004BFC57 jnbe 0x004BFC64
        Push(c, 0x4u);  // 004BFC59 push 0x04
        Push(c, 0x1u);  // 004BFC5B push 0x01
        c.ecx = c.esi;  // 004BFC5D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFC64);  // 004BFC5F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004BFC64 mov esi, [esi]
    c.esi = R32(c.esi);  // 004BFC66 mov esi, [esi]
    Push(c, c.esi);  // 004BFC68 push esi
    CallAt(c, R32(0x922210u), 0x004BFC6F);  // 004BFC69 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFC6F add esp, 0x04
    if (c.eax == 0) goto loc_004BFC85;  // 004BFC74 jz 0x004BFC85
    Push(c, 0x3F800000u);  // 004BFC76 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004BFC80);  // 004BFC7B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004BFC80 add esp, 0x04
    goto loc_004BFC10;  // 004BFC83 jmp 0x004BFC10
loc_004BFC85:
    Push(c, 0x2u);  // 004BFC85 push 0x02
    Push(c, 0x37FF641Au);  // 004BFC87 push 0x37FF641A
    Push(c, c.edi);  // 004BFC8C push edi
    CallAt(c, R32(0x92297Cu), 0x004BFC93);  // 004BFC8D call [0x0092297C]
    c.esp = c.esp + 0xCu;  // 004BFC93 add esp, 0x0C
    goto loc_004BFCA0;  // 004BFC96 jmp 0x004BFCA0
loc_004BFCA0:
    c.esi = R32(0x921D6Cu);  // 004BFCA0 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFCA6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFCAC add esi, 0x8C8
    c.edi = 0x1u;  // 004BFCB2 mov edi, 0x01
    if (c.eax <= c.edi) {  // 004BFCB9 jnbe 0x004BFCC6
        Push(c, 0x5u);  // 004BFCBB push 0x05
        Push(c, 0x2u);  // 004BFCBD push 0x02
        c.ecx = c.esi;  // 004BFCBF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFCC6);  // 004BFCC1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004BFCC6 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 004BFCC8 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004BFCCB add eax, 0x04
    Push(c, c.ecx);  // 004BFCCE push ecx
    CallAt(c, R32(0x922214u), 0x004BFCD5);  // 004BFCCF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BFCD5 add esp, 0x04
    if (c.eax == 0) goto loc_004BFD24;  // 004BFCDA jz 0x004BFD24
    c.esi = R32(0x921D6Cu);  // 004BFCDC mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFCE2 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFCE8 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004BFCF0 jnbe 0x004BFCFD
        Push(c, 0x5u);  // 004BFCF2 push 0x05
        Push(c, 0x2u);  // 004BFCF4 push 0x02
        c.ecx = c.esi;  // 004BFCF6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFCFD);  // 004BFCF8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004BFCFD mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004BFCFF add eax, 0x04
    c.eax = R32(c.eax);  // 004BFD02 mov eax, [eax]
    Push(c, c.eax);  // 004BFD04 push eax
    CallAt(c, R32(0x922210u), 0x004BFD0B);  // 004BFD05 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFD0B add esp, 0x04
    if (c.eax == 0) goto loc_004BFD24;  // 004BFD10 jz 0x004BFD24
    Push(c, 0x3F800000u);  // 004BFD12 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004BFD1C);  // 004BFD17 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004BFD1C add esp, 0x04
    goto loc_004BFCA0;  // 004BFD1F jmp 0x004BFCA0
loc_004BFD24:
    c.eax = R32(0x921D6Cu);  // 004BFD24 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BFD2B jz 0x004BFD32
        c.eax = c.eax + 0x4u;  // 004BFD2D add eax, 0x04
        goto loc_004BFD34;  // 004BFD30 jmp 0x004BFD34
    }
    c.eax = 0u;  // 004BFD32 xor eax, eax
loc_004BFD34:
    c.edx = R32(c.eax);  // 004BFD34 mov edx, [eax]
    Push(c, 0x4BEBE305u);  // 004BFD36 push 0x4BEBE305
    Push(c, c.edx);  // 004BFD3B push edx
    CallAt(c, R32(0x9221A4u), 0x004BFD42);  // 004BFD3C call [0x009221A4]
    Push(c, 0x2u);  // 004BFD42 push 0x02
    Push(c, 0x37FF641Au);  // 004BFD44 push 0x37FF641A
    Push(c, c.ebp);  // 004BFD49 push ebp
    CallAt(c, R32(0x92297Cu), 0x004BFD50);  // 004BFD4A call [0x0092297C]
    c.eax = R32(c.esp + 0x28u);  // 004BFD50 mov eax, [esp+0x28]
    Push(c, 0x2u);  // 004BFD54 push 0x02
    Push(c, 0x37FF641Au);  // 004BFD56 push 0x37FF641A
    Push(c, c.eax);  // 004BFD5B push eax
    CallAt(c, R32(0x92297Cu), 0x004BFD62);  // 004BFD5C call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004BFD62 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x20u;  // 004BFD67 add esp, 0x20
    if (c.eax != 0) {  // 004BFD6C jz 0x004BFD73
        c.eax = c.eax + 0x4u;  // 004BFD6E add eax, 0x04
        goto loc_004BFD75;  // 004BFD71 jmp 0x004BFD75
    }
    c.eax = 0u;  // 004BFD73 xor eax, eax
loc_004BFD75:
    c.ecx = R32(c.eax);  // 004BFD75 mov ecx, [eax]
    Push(c, 0xAD36D16Du);  // 004BFD77 push 0xAD36D16D
    Push(c, c.ecx);  // 004BFD7C push ecx
    CallAt(c, R32(0x9221A4u), 0x004BFD83);  // 004BFD7D call [0x009221A4]
    c.edx = R32(0x921D6Cu);  // 004BFD83 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x858u);  // 004BFD89 mov eax, [edx+0x858]
    Push(c, c.eax);  // 004BFD8F push eax
    CallAt(c, R32(0x922214u), 0x004BFD96);  // 004BFD90 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004BFD96 add esp, 0x0C
    if (c.eax == 0) goto loc_004BFE24;  // 004BFD9B jz 0x004BFE24
    c.ecx = R32(0x921D6Cu);  // 004BFDA1 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x858u);  // 004BFDA7 mov eax, [ecx+0x858]
    Push(c, c.eax);  // 004BFDAD push eax
    CallAt(c, R32(0x922210u), 0x004BFDB4);  // 004BFDAE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFDB4 add esp, 0x04
    if (c.eax == 0) goto loc_004BFE24;  // 004BFDB9 jz 0x004BFE24
    c.esi = R32(0x921D6Cu);  // 004BFDBB mov esi, [0x00921D6C]
    c.edx = c.esp + 0x14u;  // 004BFDC1 lea edx, [esp+0x14]
    Push(c, 0x7FDFA0u);  // 004BFDC5 push 0x7FDFA0
    Push(c, c.edx);  // 004BFDCA push edx
    c.esi = c.esi + 0x858u;  // 004BFDCB add esi, 0x858
    CallAt(c, 0x0011D890, 0x004BFDD6);  // 004BFDD1 call 0x0011D890
    c.eax = R32(c.eax);  // 004BFDD6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004BFDD8 mov ecx, [esi]
    Push(c, c.eax);  // 004BFDDA push eax
    Push(c, c.ecx);  // 004BFDDB push ecx
    CallAt(c, R32(0x9221A4u), 0x004BFDE2);  // 004BFDDC call [0x009221A4]
    c.edx = R32(0x921D6Cu);  // 004BFDE2 mov edx, [0x00921D6C]
    c.esi = R32(c.edx + 0x858u);  // 004BFDE8 mov esi, [edx+0x858]
    Push(c, 0xCu);  // 004BFDEE push 0x0C
    CallAt(c, R32(0x922928u), 0x004BFDF6);  // 004BFDF0 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004BFDF6 add esp, 0x14
    if (c.eax != 0) {  // 004BFDFB jz 0x004BFE0F
        W32(c.eax, 0x7F5BA0u);  // 004BFDFD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004BFE03 mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004BFE0A mov [eax+0x08], esi
        goto loc_004BFE11;  // 004BFE0D jmp 0x004BFE11
    }
    c.eax = 0u;  // 004BFE0F xor eax, eax
loc_004BFE11:
    Push(c, 0x0u);  // 004BFE11 push 0x00
    Push(c, c.eax);  // 004BFE13 push eax
    Push(c, c.esi);  // 004BFE14 push esi
    Push(c, 0x0u);  // 004BFE15 push 0x00
    Push(c, 0x0u);  // 004BFE17 push 0x00
    Push(c, 0x0u);  // 004BFE19 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004BFE21);  // 004BFE1B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004BFE21 add esp, 0x18
loc_004BFE24:
    c.ecx = R32(c.esp + 0x18u);  // 004BFE24 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004BFE28 pop edi
    c.esi = Pop(c);  // 004BFE29 pop esi
    c.ebp = Pop(c);  // 004BFE2A pop ebp
    W32(c.fs_base, c.ecx);  // 004BFE2B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004BFE32 add esp, 0x18
    return Ret(c);  // 004BFE35 ret
}

// BroLvl_tunisia_CrossroadsIntGoal_WaitTillLoop_4BFE40 (004BFE40): the texts targetname, crossroads_intgoal, dkramer_44; calls DynArray_Resize, Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x922214, 0x922210, 0x9221CC, 0x922618, 0x92268C; a loop; an SEH frame
void BroLvl_tunisia_CrossroadsIntGoal_WaitTillLoop_4BFE40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004BFE40 push 0xFFFFFFFF
    Push(c, 0x343F4Eu);  // 004BFE42 push 0x343F4E
    c.eax = R32(c.fs_base);  // 004BFE47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BFE4D push eax
    W32(c.fs_base, c.esp);  // 004BFE4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004BFE55 sub esp, 0x18
    Push(c, c.ebx);  // 004BFE58 push ebx
    Push(c, c.ebp);  // 004BFE59 push ebp
    Push(c, c.esi);  // 004BFE5A push esi
    c.ebx = 0u;  // 004BFE5B xor ebx, ebx
    Push(c, c.edi);  // 004BFE5D push edi
    W32(c.esp + 0x10u, c.ebx);  // 004BFE5E mov [esp+0x10], ebx
    c.esi = 0x2u;  // 004BFE62 mov esi, 0x02
    goto loc_004BFE70;  // 004BFE67 jmp 0x004BFE70
loc_004BFE70:
    c.ebp = R32(0x921D6Cu);  // 004BFE70 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004BFE76 mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004BFE7C add ebp, 0x85C
    if (c.esi >= c.eax) {  // 004BFE84 jb 0x004BFE95
        c.eax = c.esi + 0x1u;  // 004BFE86 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 004BFE89 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 004BFE8C push ecx
        Push(c, c.eax);  // 004BFE8D push eax
        c.ecx = c.ebp;  // 004BFE8E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004BFE95);  // 004BFE90 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004BFE95 mov eax, [ebp]
    c.edi = c.esi * 4;  // 004BFE98 lea edi, [esi*4]
    c.edx = R32(c.eax + c.edi * 1);  // 004BFE9F mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004BFEA2 add eax, edi
    Push(c, c.edx);  // 004BFEA4 push edx
    CallAt(c, R32(0x922214u), 0x004BFEAB);  // 004BFEA5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BFEAB add esp, 0x04
    if (c.eax == 0) goto loc_004BFEF2;  // 004BFEB0 jz 0x004BFEF2
    c.ebp = R32(0x921D6Cu);  // 004BFEB2 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004BFEB8 mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004BFEBE add ebp, 0x85C
    if (c.esi >= c.eax) {  // 004BFEC6 jb 0x004BFED7
        c.eax = c.esi + 0x1u;  // 004BFEC8 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 004BFECB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 004BFECE push ecx
        Push(c, c.eax);  // 004BFECF push eax
        c.ecx = c.ebp;  // 004BFED0 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004BFED7);  // 004BFED2 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004BFED7 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004BFEDA add eax, edi
    c.eax = R32(c.eax);  // 004BFEDC mov eax, [eax]
    Push(c, c.eax);  // 004BFEDE push eax
    CallAt(c, R32(0x922210u), 0x004BFEE5);  // 004BFEDF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFEE5 add esp, 0x04
    if (c.eax == 0) goto loc_004BFEF2;  // 004BFEEA jz 0x004BFEF2
    W32(c.esp + 0x10u, c.esi);  // 004BFEEC mov [esp+0x10], esi
    c.ebx = c.esi;  // 004BFEF0 mov ebx, esi
loc_004BFEF2:
    c.esi = c.esi + 1u;  // 004BFEF2 inc esi
    c.eax = 0u;  // 004BFEF3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x5u)) ? 1u : 0u);  // 004BFEF8 setl al
    if (c.eax != 0) goto loc_004BFE70;  // 004BFEFD jnz 0x004BFE70
    c.esi = R32(0x921D6Cu);  // 004BFF03 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004BFF09 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004BFF0F add esi, 0x85C
    ua = c.ebx; ub = c.eax;
    c.edi = 0x32304Cu;  // 004BFF17 mov edi, 0x32304C
    if (ua >= ub) {  // 004BFF1C jb 0x004BFF2D
        c.eax = c.ebx + 0x4u;  // 004BFF1E lea eax, [ebx+0x04]
        Push(c, c.eax);  // 004BFF21 push eax
        c.ecx = c.ebx + 0x1u;  // 004BFF22 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 004BFF25 push ecx
        c.ecx = c.esi;  // 004BFF26 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFF2D);  // 004BFF28 call 0x00015A90
    }
    c.edx = R32(c.esi);  // 004BFF2D mov edx, [esi]
    c.ecx = c.edx + c.ebx * 4;  // 004BFF2F lea ecx, [edx+ebx*4]
    Push(c, c.edi);  // 004BFF32 push edi
    Push(c, c.ecx);  // 004BFF33 push ecx
    c.ecx = R32(c.ecx);  // 004BFF34 mov ecx, [ecx]
    c.eax = c.esp;  // 004BFF36 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004BFF38 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004BFF3C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BFF43);  // 004BFF3E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BFF43 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004BFF46 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004BFF4B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004BFF54);  // 004BFF4F call 0x0011EB50
    c.esi = 0u;  // 004BFF54 xor esi, esi
    Push(c, 0x7FDFDCu);  // 004BFF56 push 0x7FDFDC
    c.ecx = c.esp + 0x1Cu;  // 004BFF5B lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.esi);  // 004BFF5F mov [esp+0x34], esi
    CallAt(c, 0x0011EB50, 0x004BFF68);  // 004BFF63 call 0x0011EB50
    Push(c, c.esi);  // 004BFF68 push esi
    Push(c, c.esi);  // 004BFF69 push esi
    c.edx = c.esp + 0x24u;  // 004BFF6A lea edx, [esp+0x24]
    Push(c, c.edx);  // 004BFF6E push edx
    c.eax = c.esp + 0x24u;  // 004BFF6F lea eax, [esp+0x24]
    Push(c, c.eax);  // 004BFF73 push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 004BFF74 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x004BFF7F);  // 004BFF79 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004BFF7F add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 004BFF85 mov [esp+0x14], eax
    if (ua == ub) {  // 004BFF89 jnz 0x004BFF8F
        W32(c.esp + 0x14u, c.esi);  // 004BFF8B mov [esp+0x14], esi
    }
    c.ecx = R32(0x921D6Cu);  // 004BFF8F mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x7F8u);  // 004BFF95 mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x14u;  // 004BFF9B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004BFF9F push edx
    Push(c, c.eax);  // 004BFFA0 push eax
    CallAt(c, R32(0x922618u), 0x004BFFA7);  // 004BFFA1 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 004BFFA7 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004BFFAA lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004BFFAE mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004BFFB8);  // 004BFFB3 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004BFFB8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004BFFBC mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BFFC9);  // 004BFFC4 call 0x0011D640
    c.edi = 0x8u;  // 004BFFC9 mov edi, 0x08
    c.esi = 0x3u;  // 004BFFCE mov esi, 0x03
loc_004BFFD3:
    c.ebp = R32(0x921D6Cu);  // 004BFFD3 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004BFFD9 mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004BFFDF add ebp, 0x85C
    c.ebx = c.esi - 0x1u;  // 004BFFE5 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004BFFEA jb 0x004BFFF8
        c.eax = c.esi + 0x3u;  // 004BFFEC lea eax, [esi+0x03]
        Push(c, c.eax);  // 004BFFEF push eax
        Push(c, c.esi);  // 004BFFF0 push esi
        c.ecx = c.ebp;  // 004BFFF1 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004BFFF8);  // 004BFFF3 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004BFFF8 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 004BFFFB mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004BFFFE add eax, edi
    Push(c, c.ecx);  // 004C0000 push ecx
    CallAt(c, R32(0x922214u), 0x004C0007);  // 004C0001 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0007 add esp, 0x04
    if (c.eax == 0) goto loc_004C0089;  // 004C000C jz 0x004C0089
    c.ebp = R32(0x921D6Cu);  // 004C000E mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004C0014 mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004C001A add ebp, 0x85C
    if (c.ebx >= c.eax) {  // 004C0022 jb 0x004C0030
        c.edx = c.esi + 0x3u;  // 004C0024 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004C0027 push edx
        Push(c, c.esi);  // 004C0028 push esi
        c.ecx = c.ebp;  // 004C0029 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004C0030);  // 004C002B call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004C0030 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004C0033 add eax, edi
    c.eax = R32(c.eax);  // 004C0035 mov eax, [eax]
    Push(c, c.eax);  // 004C0037 push eax
    CallAt(c, R32(0x922210u), 0x004C003E);  // 004C0038 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C003E add esp, 0x04
    if (c.eax == 0) goto loc_004C0089;  // 004C0043 jz 0x004C0089
    c.ebp = R32(0x921D6Cu);  // 004C0045 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004C004B mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004C0051 add ebp, 0x85C
    if (c.ebx >= c.eax) {  // 004C0059 jb 0x004C0067
        c.eax = c.esi + 0x3u;  // 004C005B lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C005E push eax
        Push(c, c.esi);  // 004C005F push esi
        c.ecx = c.ebp;  // 004C0060 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004C0067);  // 004C0062 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004C0067 mov eax, [ebp]
    c.ecx = R32(0x921D6Cu);  // 004C006A mov ecx, [0x00921D6C]
    c.ecx = R32(c.ecx + 0x7F8u);  // 004C0070 mov ecx, [ecx+0x7F8]
    c.eax = c.eax + c.edi;  // 004C0076 add eax, edi
    c.eax = R32(c.eax);  // 004C0078 mov eax, [eax]
    Push(c, c.ecx);  // 004C007A push ecx
    Push(c, c.eax);  // 004C007B push eax
    CallAt(c, R32(0x92268Cu), 0x004C0082);  // 004C007C call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 004C0082 add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 004C0085 mov [esp+0x10], ebx
loc_004C0089:
    c.esi = c.esi + 1u;  // 004C0089 inc esi
    c.eax = 0u;  // 004C008A xor eax, eax
    c.edi = c.edi + 0x4u;  // 004C008C add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004C008F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x5u)) ? 1u : 0u);  // 004C0095 setl al
    if (c.eax != 0) goto loc_004BFFD3;  // 004C009A jnz 0x004BFFD3
    c.esi = R32(0x921D6Cu);  // 004C00A0 mov esi, [0x00921D6C]
    c.edi = R32(c.esp + 0x10u);  // 004C00A6 mov edi, [esp+0x10]
    c.eax = R32(c.esi + 0x864u);  // 004C00AA mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C00B0 add esi, 0x85C
    ua = c.edi; ub = c.eax;
    c.ebx = 0x32304Cu;  // 004C00B8 mov ebx, 0x32304C
    if (ua >= ub) {  // 004C00BD jb 0x004C00CE
        c.ecx = c.edi + 0x4u;  // 004C00BF lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 004C00C2 push ecx
        c.edx = c.edi + 0x1u;  // 004C00C3 lea edx, [edi+0x01]
        Push(c, c.edx);  // 004C00C6 push edx
        c.ecx = c.esi;  // 004C00C7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C00CE);  // 004C00C9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C00CE mov eax, [esi]
    c.ecx = c.eax + c.edi * 4;  // 004C00D0 lea ecx, [eax+edi*4]
    Push(c, c.ebx);  // 004C00D3 push ebx
    Push(c, c.ecx);  // 004C00D4 push ecx
    c.ecx = R32(c.ecx);  // 004C00D5 mov ecx, [ecx]
    c.eax = c.esp;  // 004C00D7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004C00D9 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004C00DD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C00E4);  // 004C00DF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C00E4 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004C00E7 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 004C00EC lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C00F5);  // 004C00F0 call 0x0011EB50
    Push(c, 0x7FDFD0u);  // 004C00F5 push 0x7FDFD0
    c.ecx = c.esp + 0x24u;  // 004C00FA lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, 0x2u);  // 004C00FE mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x004C010B);  // 004C0106 call 0x0011EB50
    Push(c, 0x0u);  // 004C010B push 0x00
    Push(c, 0x0u);  // 004C010D push 0x00
    c.edx = c.esp + 0x2Cu;  // 004C010F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004C0113 push edx
    c.eax = c.esp + 0x2Cu;  // 004C0114 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004C0118 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 004C0119 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221CCu), 0x004C0124);  // 004C011E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C0124 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 004C012A mov [esp+0x10], eax
    if (ua == ub) {  // 004C012E jnz 0x004C0138
        W32(c.esp + 0x10u, 0x0u);  // 004C0130 mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = R32(0x921D6Cu);  // 004C0138 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x7F8u);  // 004C013E mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x10u;  // 004C0144 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C0148 push edx
    Push(c, c.eax);  // 004C0149 push eax
    CallAt(c, R32(0x922618u), 0x004C0150);  // 004C014A call [0x00922618]
    c.esp = c.esp + 0x8u;  // 004C0150 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004C0153 lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 004C0157 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x004C0161);  // 004C015C call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004C0161 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004C0165 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C0172);  // 004C016D call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004C0172 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004C0176 pop edi
    c.esi = Pop(c);  // 004C0177 pop esi
    c.ebp = Pop(c);  // 004C0178 pop ebp
    W32(c.fs_base, c.ecx);  // 004C0179 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C0180 pop ebx
    c.esp = c.esp + 0x24u;  // 004C0181 add esp, 0x24
    return Ret(c);  // 004C0184 ret
}

// BroLvl_tunisia_WaitTill_4C2E30 (004C2E30): a piece of FUN_004c2d40 (+0xF0); the texts TUN_E03L01_TA1_ThatWasAn8, TUN_E03L02_TA2_ThoseRuins, TUN_E03L05_TA1_AllRightFi, TUN_E04L01_TA2_ThosePanze, TUN_E04L02_TA1_WeShouldFi, TUN_E05L01_TA1_WatchOutWe, TUN_E05L02_TA1_TheyreTryi, TUN_E05LAA_TAN_Lookslikew, TUN_E05LAB_TAN_Letsmoveo; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x92220C, 0x922928, 0x92216C; an SEH frame
void BroLvl_tunisia_WaitTill_4C2E30(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004C2E30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004C2E36 push 0xFFFFFFFF
    Push(c, 0x3442DFu);  // 004C2E38 push 0x3442DF
    Push(c, c.eax);  // 004C2E3D push eax
    c.eax = R32(0x921D6Cu);  // 004C2E3E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004C2E43 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004C2E4A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 004C2E4F push esi
    Push(c, c.edi);  // 004C2E50 push edi
    if (ua != 0) {  // 004C2E51 jz 0x004C2E58
        c.ecx = c.eax + 0x4u;  // 004C2E53 lea ecx, [eax+0x04]
        goto loc_004C2E5A;  // 004C2E56 jmp 0x004C2E5A
    }
    c.ecx = 0u;  // 004C2E58 xor ecx, ecx
loc_004C2E5A:
    c.eax = 0x30406B07u;  // 004C2E5A mov eax, 0x30406B07
    Push(c, c.eax);  // 004C2E5F push eax
    Push(c, c.ecx);  // 004C2E60 push ecx
    c.ecx = R32(c.ecx);  // 004C2E61 mov ecx, [ecx]
    c.eax = c.esp;  // 004C2E63 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C2E65 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004C2E69 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C2E70);  // 004C2E6B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C2E70 add esp, 0x08
    Push(c, 0x7FE4C8u);  // 004C2E73 push 0x7FE4C8
    c.ecx = c.esp + 0xCu;  // 004C2E78 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2E81);  // 004C2E7C call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004C2E81 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004C2E86 push 0x00
    Push(c, 0xF8CEA3B2u);  // 004C2E88 push 0xF8CEA3B2
    c.edx = c.esp + 0x10u;  // 004C2E8D lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C2E91 push edx
    Push(c, c.eax);  // 004C2E92 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004C2E93 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x004C2EA1);  // 004C2E9B call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004C2EA1 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 004C2EA4 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2EA7 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004C2EAB mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004C2EB4);  // 004C2EAF call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004C2EB4 mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x890u)));  // 004C2EB9 mov cl, byte ptr [eax+0x890]
    if ((c.ecx & 0xFF) != 0) {  // 004C2EC1 jz 0x004C2F20
        c.eax = 0xF8CEA3B2u;  // 004C2EC3 mov eax, 0xF8CEA3B2
        Push(c, c.eax);  // 004C2EC8 push eax
        Push(c, c.ecx);  // 004C2EC9 push ecx
        c.ecx = R32(0x921D88u);  // 004C2ECA mov ecx, [0x00921D88]
        c.eax = c.esp;  // 004C2ED0 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 004C2ED2 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 004C2ED6 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x004C2EDD);  // 004C2ED8 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004C2EDD add esp, 0x08
        Push(c, 0x7FE4ACu);  // 004C2EE0 push 0x7FE4AC
        c.ecx = c.esp + 0xCu;  // 004C2EE5 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x004C2EEE);  // 004C2EE9 call 0x0011EB50
        c.eax = R32(0x921D88u);  // 004C2EEE mov eax, [0x00921D88]
        Push(c, 0x0u);  // 004C2EF3 push 0x00
        Push(c, 0x0u);  // 004C2EF5 push 0x00
        c.edx = c.esp + 0x10u;  // 004C2EF7 lea edx, [esp+0x10]
        Push(c, c.edx);  // 004C2EFB push edx
        Push(c, c.eax);  // 004C2EFC push eax
        W32(c.esp + 0x28u, 0x1u);  // 004C2EFD mov dword ptr [esp+0x28], 0x01
        CallAt(c, R32(0x92220Cu), 0x004C2F0B);  // 004C2F05 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 004C2F0B add esp, 0x10
        c.ecx = c.esp + 0x8u;  // 004C2F0E lea ecx, [esp+0x08]
        W32(c.esp + 0x18u, c.esi);  // 004C2F12 mov [esp+0x18], esi
        CallAt(c, 0x0011D640, 0x004C2F1B);  // 004C2F16 call 0x0011D640
        c.eax = R32(0x921D6Cu);  // 004C2F1B mov eax, [0x00921D6C]
    }
    if (c.eax != 0) {  // 004C2F22 jz 0x004C2F29
        c.eax = c.eax + 0x4u;  // 004C2F24 add eax, 0x04
        goto loc_004C2F2B;  // 004C2F27 jmp 0x004C2F2B
    }
    c.eax = 0u;  // 004C2F29 xor eax, eax
loc_004C2F2B:
    c.edi = R32(c.eax);  // 004C2F2B mov edi, [eax]
    Push(c, 0xCu);  // 004C2F2D push 0x0C
    CallAt(c, R32(0x922928u), 0x004C2F35);  // 004C2F2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C2F35 add esp, 0x04
    if (c.eax != 0) {  // 004C2F3A jz 0x004C2F4E
        W32(c.eax, 0x7F5BA0u);  // 004C2F3C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4BD540u);  // 004C2F42 mov dword ptr [eax+0x04], 0x4BD540
        W32(c.eax + 0x8u, c.edi);  // 004C2F49 mov [eax+0x08], edi
        goto loc_004C2F50;  // 004C2F4C jmp 0x004C2F50
    }
    c.eax = 0u;  // 004C2F4E xor eax, eax
loc_004C2F50:
    Push(c, 0x0u);  // 004C2F50 push 0x00
    Push(c, c.eax);  // 004C2F52 push eax
    Push(c, c.edi);  // 004C2F53 push edi
    Push(c, 0x0u);  // 004C2F54 push 0x00
    Push(c, 0x0u);  // 004C2F56 push 0x00
    Push(c, 0x0u);  // 004C2F58 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C2F60);  // 004C2F5A call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004C2F60 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004C2F65 add esp, 0x18
    if (c.eax != 0) {  // 004C2F6A jz 0x004C2F71
        c.ecx = c.eax + 0x4u;  // 004C2F6C lea ecx, [eax+0x04]
        goto loc_004C2F73;  // 004C2F6F jmp 0x004C2F73
    }
    c.ecx = 0u;  // 004C2F71 xor ecx, ecx
loc_004C2F73:
    c.eax = 0x37672F24u;  // 004C2F73 mov eax, 0x37672F24
    Push(c, c.eax);  // 004C2F78 push eax
    Push(c, c.ecx);  // 004C2F79 push ecx
    c.ecx = R32(c.ecx);  // 004C2F7A mov ecx, [ecx]
    c.eax = c.esp;  // 004C2F7C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C2F7E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004C2F82 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C2F89);  // 004C2F84 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C2F89 add esp, 0x08
    Push(c, 0x7FE490u);  // 004C2F8C push 0x7FE490
    c.ecx = c.esp + 0xCu;  // 004C2F91 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2F9A);  // 004C2F95 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004C2F9A mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004C2F9F push 0x00
    Push(c, 0x0u);  // 004C2FA1 push 0x00
    c.edx = c.esp + 0x10u;  // 004C2FA3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C2FA7 push edx
    Push(c, c.eax);  // 004C2FA8 push eax
    W32(c.esp + 0x28u, 0x2u);  // 004C2FA9 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x92220Cu), 0x004C2FB7);  // 004C2FB1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004C2FB7 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2FBA lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004C2FBE mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004C2FC7);  // 004C2FC2 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004C2FC7 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004C2FCE jz 0x004C2FD5
        c.ecx = c.eax + 0x4u;  // 004C2FD0 lea ecx, [eax+0x04]
        goto loc_004C2FD7;  // 004C2FD3 jmp 0x004C2FD7
    }
    c.ecx = 0u;  // 004C2FD5 xor ecx, ecx
loc_004C2FD7:
    c.eax = 0xB4CDAB6Du;  // 004C2FD7 mov eax, 0xB4CDAB6D
    Push(c, c.eax);  // 004C2FDC push eax
    Push(c, c.ecx);  // 004C2FDD push ecx
    c.ecx = R32(c.ecx);  // 004C2FDE mov ecx, [ecx]
    c.eax = c.esp;  // 004C2FE0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C2FE2 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004C2FE6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C2FED);  // 004C2FE8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C2FED add esp, 0x08
    Push(c, 0x7FE474u);  // 004C2FF0 push 0x7FE474
    c.ecx = c.esp + 0xCu;  // 004C2FF5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2FFE);  // 004C2FF9 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004C2FFE mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004C3003 push 0x00
    Push(c, 0x3A9434EDu);  // 004C3005 push 0x3A9434ED
    c.edx = c.esp + 0x10u;  // 004C300A lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C300E push edx
    Push(c, c.eax);  // 004C300F push eax
    W32(c.esp + 0x28u, 0x3u);  // 004C3010 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x92220Cu), 0x004C301E);  // 004C3018 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004C301E add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C3021 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004C3025 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004C302E);  // 004C3029 call 0x0011D640
    c.eax = 0x3A9434EDu;  // 004C302E mov eax, 0x3A9434ED
    Push(c, c.eax);  // 004C3033 push eax
    Push(c, c.ecx);  // 004C3034 push ecx
    c.ecx = R32(0x921D88u);  // 004C3035 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004C303B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C303D mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004C3041 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C3048);  // 004C3043 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C3048 add esp, 0x08
    Push(c, 0x7FE458u);  // 004C304B push 0x7FE458
    c.ecx = c.esp + 0xCu;  // 004C3050 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C3059);  // 004C3054 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004C3059 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004C305E push 0x00
    Push(c, 0x0u);  // 004C3060 push 0x00
    c.edx = c.esp + 0x10u;  // 004C3062 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C3066 push edx
    Push(c, c.eax);  // 004C3067 push eax
    W32(c.esp + 0x28u, 0x4u);  // 004C3068 mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x92220Cu), 0x004C3076);  // 004C3070 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004C3076 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C3079 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004C307D mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004C3086);  // 004C3081 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004C3086 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004C308D jz 0x004C3094
        c.ecx = c.eax + 0x4u;  // 004C308F lea ecx, [eax+0x04]
        goto loc_004C3096;  // 004C3092 jmp 0x004C3096
    }
    c.ecx = 0u;  // 004C3094 xor ecx, ecx
loc_004C3096:
    c.eax = 0xEB28455Bu;  // 004C3096 mov eax, 0xEB28455B
    Push(c, c.eax);  // 004C309B push eax
    Push(c, c.ecx);  // 004C309C push ecx
    c.ecx = R32(c.ecx);  // 004C309D mov ecx, [ecx]
    c.eax = c.esp;  // 004C309F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C30A1 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004C30A5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C30AC);  // 004C30A7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C30AC add esp, 0x08
    Push(c, 0x7FE43Cu);  // 004C30AF push 0x7FE43C
    c.ecx = c.esp + 0xCu;  // 004C30B4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C30BD);  // 004C30B8 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004C30BD mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004C30C2 push 0x00
    Push(c, 0x367CD178u);  // 004C30C4 push 0x367CD178
    c.edx = c.esp + 0x10u;  // 004C30C9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C30CD push edx
    Push(c, c.eax);  // 004C30CE push eax
    W32(c.esp + 0x28u, 0x5u);  // 004C30CF mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x92220Cu), 0x004C30DD);  // 004C30D7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004C30DD add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C30E0 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004C30E4 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004C30ED);  // 004C30E8 call 0x0011D640
    c.eax = 0x367CD178u;  // 004C30ED mov eax, 0x367CD178
    Push(c, c.eax);  // 004C30F2 push eax
    Push(c, c.ecx);  // 004C30F3 push ecx
    c.ecx = R32(0x921D88u);  // 004C30F4 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004C30FA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C30FC mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004C3100 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C3107);  // 004C3102 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C3107 add esp, 0x08
    Push(c, 0x7FE420u);  // 004C310A push 0x7FE420
    c.ecx = c.esp + 0xCu;  // 004C310F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C3118);  // 004C3113 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004C3118 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004C311D push 0x00
    Push(c, 0x0u);  // 004C311F push 0x00
    c.edx = c.esp + 0x10u;  // 004C3121 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C3125 push edx
    Push(c, c.eax);  // 004C3126 push eax
    W32(c.esp + 0x28u, 0x6u);  // 004C3127 mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x92220Cu), 0x004C3135);  // 004C312F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004C3135 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C3138 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004C313C mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004C3145);  // 004C3140 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004C3145 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004C314C jz 0x004C3153
        c.ecx = c.eax + 0x4u;  // 004C314E lea ecx, [eax+0x04]
        goto loc_004C3155;  // 004C3151 jmp 0x004C3155
    }
    c.ecx = 0u;  // 004C3153 xor ecx, ecx
loc_004C3155:
    c.eax = 0x5A6E5B2Fu;  // 004C3155 mov eax, 0x5A6E5B2F
    Push(c, c.eax);  // 004C315A push eax
    Push(c, c.ecx);  // 004C315B push ecx
    c.ecx = R32(c.ecx);  // 004C315C mov ecx, [ecx]
    c.eax = c.esp;  // 004C315E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C3160 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004C3164 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C316B);  // 004C3166 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C316B add esp, 0x08
    Push(c, 0x7FE404u);  // 004C316E push 0x7FE404
    c.ecx = c.esp + 0xCu;  // 004C3173 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C317C);  // 004C3177 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004C317C mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004C3181 push 0x00
    Push(c, 0x5B776D13u);  // 004C3183 push 0x5B776D13
    c.edx = c.esp + 0x10u;  // 004C3188 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C318C push edx
    Push(c, c.eax);  // 004C318D push eax
    W32(c.esp + 0x28u, 0x7u);  // 004C318E mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x92220Cu), 0x004C319C);  // 004C3196 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004C319C add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C319F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004C31A3 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004C31AC);  // 004C31A7 call 0x0011D640
    c.eax = 0x5B776D13u;  // 004C31AC mov eax, 0x5B776D13
    Push(c, c.eax);  // 004C31B1 push eax
    Push(c, c.ecx);  // 004C31B2 push ecx
    c.ecx = R32(0x921D88u);  // 004C31B3 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004C31B9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C31BB mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004C31BF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C31C6);  // 004C31C1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C31C6 add esp, 0x08
    Push(c, 0x7FE3E8u);  // 004C31C9 push 0x7FE3E8
    c.ecx = c.esp + 0x10u;  // 004C31CE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C31D7);  // 004C31D2 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004C31D7 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004C31DC push 0x00
    Push(c, 0x0u);  // 004C31DE push 0x00
    c.edx = c.esp + 0x14u;  // 004C31E0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C31E4 push edx
    Push(c, c.eax);  // 004C31E5 push eax
    W32(c.esp + 0x28u, 0x8u);  // 004C31E6 mov dword ptr [esp+0x28], 0x08
    CallAt(c, R32(0x92220Cu), 0x004C31F4);  // 004C31EE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004C31F4 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004C31F7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 004C31FB mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004C3204);  // 004C31FF call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004C3204 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004C3208 pop edi
    W32(c.fs_base, c.ecx);  // 004C3209 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C3210 pop esi
    c.esp = c.esp + 0x14u;  // 004C3211 add esp, 0x14
    return Ret(c);  // 004C3214 ret
}

// BroLvl_tunisia_Event8Truck2Death_Wait_4C4D70 (004C4D70): the texts event8_truck2, flak_burst, vehicle_explode, p_sta_desert_v_opeltruck_d1; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x9221DC, 0x922548; an SEH frame
void BroLvl_tunisia_Event8Truck2Death_Wait_4C4D70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C4D70 push 0xFFFFFFFF
    Push(c, 0x3445DFu);  // 004C4D72 push 0x3445DF
    c.eax = R32(c.fs_base);  // 004C4D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C4D7D push eax
    W32(c.fs_base, c.esp);  // 004C4D7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C4D85 push ecx
    Push(c, c.ebx);  // 004C4D86 push ebx
    Push(c, c.esi);  // 004C4D87 push esi
    Push(c, c.edi);  // 004C4D88 push edi
    c.ebx = 0u;  // 004C4D89 xor ebx, ebx
    Push(c, 0x7FD2B4u);  // 004C4D8B push 0x7FD2B4
    c.ecx = c.esp + 0x10u;  // 004C4D90 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 004C4D94 mov [esp+0x1C], ebx
    CallAt(c, 0x0011EB50, 0x004C4D9D);  // 004C4D98 call 0x0011EB50
    Push(c, c.ebx);  // 004C4D9D push ebx
    Push(c, c.ebx);  // 004C4D9E push ebx
    Push(c, c.ebx);  // 004C4D9F push ebx
    c.eax = c.esp + 0x18u;  // 004C4DA0 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004C4DA4 push 0xD786B4C
    Push(c, c.eax);  // 004C4DA9 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 004C4DAA mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C4DB5);  // 004C4DAF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C4DB5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4DB8 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004C4DBC mov edi, eax
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4DBE mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4DC7);  // 004C4DC2 call 0x0011D640
    Push(c, 0x40E00000u);  // 004C4DC7 push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x004C4DD1);  // 004C4DCC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4DD1 add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4DD4 push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C4DD9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4DE2);  // 004C4DDD call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0x4u;
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 004C4DE7 mov byte ptr [esp+0x18], 0x02
    if (ua <= ub) {  // 004C4DEC jnbe 0x004C4DFB
        Push(c, 0x8u);  // 004C4DEE push 0x08
        Push(c, 0x5u);  // 004C4DF0 push 0x05
        c.ecx = c.esp + 0x2Cu;  // 004C4DF2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4DFB);  // 004C4DF6 call 0x00015A90
    }
    c.esi = R32(c.esp + 0x24u);  // 004C4DFB mov esi, [esp+0x24]
    c.eax = R32(c.esi + 0x10u);  // 004C4DFF mov eax, [esi+0x10]
    Push(c, c.ebx);  // 004C4E02 push ebx
    Push(c, c.ebx);  // 004C4E03 push ebx
    Push(c, c.ebx);  // 004C4E04 push ebx
    c.ecx = c.esp + 0x18u;  // 004C4E05 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C4E09 push ecx
    Push(c, c.eax);  // 004C4E0A push eax
    CallAt(c, R32(0x9221DCu), 0x004C4E11);  // 004C4E0B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4E11 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4E14 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4E18 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4E21);  // 004C4E1C call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 004C4E21 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C4E2B);  // 004C4E26 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4E2B add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4E2E push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C4E33 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4E3C);  // 004C4E37 call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0x6u;
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 004C4E41 mov byte ptr [esp+0x18], 0x03
    if (ua <= ub) {  // 004C4E46 jnbe 0x004C4E59
        Push(c, 0xAu);  // 004C4E48 push 0x0A
        Push(c, 0x7u);  // 004C4E4A push 0x07
        c.ecx = c.esp + 0x2Cu;  // 004C4E4C lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4E55);  // 004C4E50 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C4E55 mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x18u);  // 004C4E59 mov eax, [esi+0x18]
    Push(c, c.ebx);  // 004C4E5C push ebx
    Push(c, c.ebx);  // 004C4E5D push ebx
    Push(c, c.ebx);  // 004C4E5E push ebx
    c.edx = c.esp + 0x18u;  // 004C4E5F lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C4E63 push edx
    Push(c, c.eax);  // 004C4E64 push eax
    CallAt(c, R32(0x9221DCu), 0x004C4E6B);  // 004C4E65 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4E6B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4E6E lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4E72 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4E7B);  // 004C4E76 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 004C4E7B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C4E85);  // 004C4E80 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4E85 add esp, 0x04
    Push(c, 0x7F4E40u);  // 004C4E88 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 004C4E8D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4E96);  // 004C4E91 call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0x4u;
    W8(c.esp + 0x18u, uint8_t(0x4u));  // 004C4E9B mov byte ptr [esp+0x18], 0x04
    if (ua <= ub) {  // 004C4EA0 jnbe 0x004C4EB3
        Push(c, 0x8u);  // 004C4EA2 push 0x08
        Push(c, 0x5u);  // 004C4EA4 push 0x05
        c.ecx = c.esp + 0x2Cu;  // 004C4EA6 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4EAF);  // 004C4EAA call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C4EAF mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x10u);  // 004C4EB3 mov eax, [esi+0x10]
    Push(c, c.ebx);  // 004C4EB6 push ebx
    Push(c, c.ebx);  // 004C4EB7 push ebx
    Push(c, c.ebx);  // 004C4EB8 push ebx
    c.ecx = c.esp + 0x18u;  // 004C4EB9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C4EBD push ecx
    Push(c, c.eax);  // 004C4EBE push eax
    CallAt(c, R32(0x9221DCu), 0x004C4EC5);  // 004C4EBF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4EC5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4EC8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4ECC mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4ED5);  // 004C4ED0 call 0x0011D640
    Push(c, 0x7FD07Cu);  // 004C4ED5 push 0x7FD07C
    c.ecx = c.esp + 0x10u;  // 004C4EDA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4EE3);  // 004C4EDE call 0x0011EB50
    Push(c, c.ebx);  // 004C4EE3 push ebx
    c.edx = c.esp + 0x10u;  // 004C4EE4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C4EE8 push edx
    Push(c, c.edi);  // 004C4EE9 push edi
    W8(c.esp + 0x24u, uint8_t(0x5u));  // 004C4EEA mov byte ptr [esp+0x24], 0x05
    CallAt(c, R32(0x922548u), 0x004C4EF5);  // 004C4EEF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004C4EF5 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004C4EF8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4EFC mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4F05);  // 004C4F00 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 004C4F05 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004C4F0F);  // 004C4F0A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4F0F add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4F12 push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C4F17 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4F20);  // 004C4F1B call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0x5u;
    W8(c.esp + 0x18u, uint8_t(0x6u));  // 004C4F25 mov byte ptr [esp+0x18], 0x06
    if (ua <= ub) {  // 004C4F2A jnbe 0x004C4F3D
        Push(c, 0x9u);  // 004C4F2C push 0x09
        Push(c, 0x6u);  // 004C4F2E push 0x06
        c.ecx = c.esp + 0x2Cu;  // 004C4F30 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4F39);  // 004C4F34 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C4F39 mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x14u);  // 004C4F3D mov eax, [esi+0x14]
    Push(c, c.ebx);  // 004C4F40 push ebx
    Push(c, c.ebx);  // 004C4F41 push ebx
    Push(c, c.ebx);  // 004C4F42 push ebx
    c.ecx = c.esp + 0x18u;  // 004C4F43 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C4F47 push ecx
    Push(c, c.eax);  // 004C4F48 push eax
    CallAt(c, R32(0x9221DCu), 0x004C4F4F);  // 004C4F49 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4F4F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4F52 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4F56 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4F5F);  // 004C4F5A call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 004C4F5F push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004C4F69);  // 004C4F64 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4F69 add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4F6C push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C4F71 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4F7A);  // 004C4F75 call 0x0011EB50
    c.eax = R32(c.esp + 0x2Cu);  // 004C4F7A mov eax, [esp+0x2C]
    c.edi = 0x7u;  // 004C4F7E mov edi, 0x07
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x7u));  // 004C4F85 mov byte ptr [esp+0x18], 0x07
    if (ua <= ub) {  // 004C4F8A jnbe 0x004C4F9D
        Push(c, 0xBu);  // 004C4F8C push 0x0B
        Push(c, 0x8u);  // 004C4F8E push 0x08
        c.ecx = c.esp + 0x2Cu;  // 004C4F90 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4F99);  // 004C4F94 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C4F99 mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x1Cu);  // 004C4F9D mov eax, [esi+0x1C]
    Push(c, c.ebx);  // 004C4FA0 push ebx
    Push(c, c.ebx);  // 004C4FA1 push ebx
    Push(c, c.ebx);  // 004C4FA2 push ebx
    c.edx = c.esp + 0x18u;  // 004C4FA3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C4FA7 push edx
    Push(c, c.eax);  // 004C4FA8 push eax
    CallAt(c, R32(0x9221DCu), 0x004C4FAF);  // 004C4FA9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4FAF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4FB2 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4FB6 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4FBF);  // 004C4FBA call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 004C4FBF push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C4FC9);  // 004C4FC4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4FC9 add esp, 0x04
    Push(c, 0x7F4E40u);  // 004C4FCC push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 004C4FD1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4FDA);  // 004C4FD5 call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0x5u;
    W8(c.esp + 0x18u, uint8_t(0x8u));  // 004C4FDF mov byte ptr [esp+0x18], 0x08
    if (ua <= ub) {  // 004C4FE4 jnbe 0x004C4FF7
        Push(c, 0x9u);  // 004C4FE6 push 0x09
        Push(c, 0x6u);  // 004C4FE8 push 0x06
        c.ecx = c.esp + 0x2Cu;  // 004C4FEA lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4FF3);  // 004C4FEE call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C4FF3 mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x14u);  // 004C4FF7 mov eax, [esi+0x14]
    Push(c, c.ebx);  // 004C4FFA push ebx
    Push(c, c.ebx);  // 004C4FFB push ebx
    Push(c, c.ebx);  // 004C4FFC push ebx
    c.ecx = c.esp + 0x18u;  // 004C4FFD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C5001 push ecx
    Push(c, c.eax);  // 004C5002 push eax
    CallAt(c, R32(0x9221DCu), 0x004C5009);  // 004C5003 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C5009 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C500C lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C5010 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C5019);  // 004C5014 call 0x0011D640
    Push(c, 0x3E99999Au);  // 004C5019 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004C5023);  // 004C501E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C5023 add esp, 0x04
    Push(c, 0x7F4E40u);  // 004C5026 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 004C502B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C5034);  // 004C502F call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x9u));  // 004C5038 mov byte ptr [esp+0x18], 0x09
    if (ua <= ub) {  // 004C503D jnbe 0x004C5050
        Push(c, 0xBu);  // 004C503F push 0x0B
        Push(c, 0x8u);  // 004C5041 push 0x08
        c.ecx = c.esp + 0x2Cu;  // 004C5043 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C504C);  // 004C5047 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C504C mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x1Cu);  // 004C5050 mov eax, [esi+0x1C]
    Push(c, c.ebx);  // 004C5053 push ebx
    Push(c, c.ebx);  // 004C5054 push ebx
    Push(c, c.ebx);  // 004C5055 push ebx
    c.edx = c.esp + 0x18u;  // 004C5056 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C505A push edx
    Push(c, c.eax);  // 004C505B push eax
    CallAt(c, R32(0x9221DCu), 0x004C5062);  // 004C505C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C5062 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C5065 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C5069 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C5072);  // 004C506D call 0x0011D640
    Push(c, 0x7F4E40u);  // 004C5072 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 004C5077 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C5080);  // 004C507B call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0x6u;
    W8(c.esp + 0x18u, uint8_t(0xAu));  // 004C5085 mov byte ptr [esp+0x18], 0x0A
    if (ua <= ub) {  // 004C508A jnbe 0x004C509C
        Push(c, 0xAu);  // 004C508C push 0x0A
        Push(c, c.edi);  // 004C508E push edi
        c.ecx = c.esp + 0x2Cu;  // 004C508F lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C5098);  // 004C5093 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C5098 mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x18u);  // 004C509C mov eax, [esi+0x18]
    Push(c, c.ebx);  // 004C509F push ebx
    Push(c, c.ebx);  // 004C50A0 push ebx
    Push(c, c.ebx);  // 004C50A1 push ebx
    c.ecx = c.esp + 0x18u;  // 004C50A2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C50A6 push ecx
    Push(c, c.eax);  // 004C50A7 push eax
    CallAt(c, R32(0x9221DCu), 0x004C50AE);  // 004C50A8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C50AE add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C50B1 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C50B5 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C50BE);  // 004C50B9 call 0x0011D640
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C50C0 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != ub) {  // 004C50C8 jz 0x004C50D3
        Push(c, c.esi);  // 004C50CA push esi
        CallAt(c, 0x002F5E10, 0x004C50D0);  // 004C50CB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C50D0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C50D3 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004C50D7 pop edi
    c.esi = Pop(c);  // 004C50D8 pop esi
    c.ebx = Pop(c);  // 004C50D9 pop ebx
    W32(c.fs_base, c.ecx);  // 004C50DA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004C50E1 add esp, 0x10
    return Ret(c);  // 004C50E4 ret
}

// BroLvl_tunisia_Event2FriendlyStart_WaitTillLoop_4C6200 (004C6200): the texts triggeredthink, event2_friendlystart, pause5, deathrollon, deathrolloff; calls ScrHandle_GetString2B10, ScriptString_Release, ScriptString_Equals, Scr_WaitTill, Scr_HashName, ScrField_Default_9A652FCD, ScrField_Default_70C2E5BB, BroLvl_tunisia_GetTargetNode; the script interface's 0x922888, 0x9221A4, 0x922928, 0x92216C, 0x922B90; a loop; an SEH frame
void BroLvl_tunisia_Event2FriendlyStart_WaitTillLoop_4C6200(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C6200 push 0xFFFFFFFF
    Push(c, 0x3446B7u);  // 004C6202 push 0x3446B7
    c.eax = R32(c.fs_base);  // 004C6207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C620D push eax
    W32(c.fs_base, c.esp);  // 004C620E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004C6215 sub esp, 0x28
    c.eax = R32(c.esp + 0x3Cu);  // 004C6218 mov eax, [esp+0x3C]
    Push(c, c.ebx);  // 004C621C push ebx
    Push(c, c.esi);  // 004C621D push esi
    Push(c, c.edi);  // 004C621E push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 004C621F or edi, 0xFFFFFFFF
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x48u, c.eax);  // 004C6224 mov [esp+0x48], eax
    if (ua == ub) goto loc_004C653D;  // 004C6228 jz 0x004C653D
    c.esi = R32(c.esp + 0x44u);  // 004C622E mov esi, [esp+0x44]
loc_004C6232:
    c.eax = c.esp + 0xCu;  // 004C6232 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004C6236 push eax
    c.ecx = c.esp + 0x4Cu;  // 004C6237 lea ecx, [esp+0x4C]
    CallAt(c, 0x00119C90, 0x004C6240);  // 004C623B call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 004C6243 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004C6247 setnz bl
    CallAt(c, 0x0011D640, 0x004C624F);  // 004C624A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004C6514;  // 004C6251 jz 0x004C6514
    c.ecx = c.esp + 0x10u;  // 004C6257 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C625B push ecx
    c.ecx = c.esp + 0x4Cu;  // 004C625C lea ecx, [esp+0x4C]
    CallAt(c, 0x00119C90, 0x004C6265);  // 004C6260 call 0x00119C90
    Push(c, 0x7FE754u);  // 004C6265 push 0x7FE754
    Push(c, c.eax);  // 004C626A push eax
    W32(c.esp + 0x44u, 0x0u);  // 004C626B mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D7C0, 0x004C6278);  // 004C6273 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004C6278 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004C627B lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004C627F mov bl, al
    W32(c.esp + 0x3Cu, c.edi);  // 004C6281 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x004C628A);  // 004C6285 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004C628C jz 0x004C62E8
        c.edx = c.esp + 0x48u;  // 004C628E lea edx, [esp+0x48]
        Push(c, c.edx);  // 004C6292 push edx
        Push(c, c.esi);  // 004C6293 push esi
        CallAt(c, R32(0x922888u), 0x004C629A);  // 004C6294 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004C629A add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004C629D mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004C62A2 push eax
        Push(c, c.ecx);  // 004C62A3 push ecx
        c.eax = c.esp;  // 004C62A4 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 004C62A6 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 004C62AA mov [eax], esi
        CallAt(c, 0x0011E570, 0x004C62B1);  // 004C62AC call 0x0011E570
        c.eax = c.esp + 0x34u;  // 004C62B1 lea eax, [esp+0x34]
        Push(c, 0x7FE754u);  // 004C62B5 push 0x7FE754
        Push(c, c.eax);  // 004C62BA push eax
        CallAt(c, 0x0011D890, 0x004C62C0);  // 004C62BB call 0x0011D890
        c.eax = R32(c.eax);  // 004C62C0 mov eax, [eax]
        Push(c, c.eax);  // 004C62C2 push eax
        Push(c, c.esi);  // 004C62C3 push esi
        CallAt(c, R32(0x9221A4u), 0x004C62CA);  // 004C62C4 call [0x009221A4]
        c.esp = c.esp + 0x14u;  // 004C62CA add esp, 0x14
        c.eax = c.esp;  // 004C62CD mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 004C62CF mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 004C62D3 mov [eax], esi
        CallAt(c, 0x001297F0, 0x004C62DA);  // 004C62D5 call 0x001297F0
        c.esp = c.esp + 0x4u;  // 004C62DA add esp, 0x04
        W32(c.eax, 0x0u);  // 004C62DD mov dword ptr [eax], 0x00
        goto loc_004C6514;  // 004C62E3 jmp 0x004C6514
    }
    c.ecx = c.esp + 0x14u;  // 004C62E8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004C62EC push ecx
    c.ecx = c.esp + 0x4Cu;  // 004C62ED lea ecx, [esp+0x4C]
    CallAt(c, 0x00119C90, 0x004C62F6);  // 004C62F1 call 0x00119C90
    Push(c, 0x7FE73Cu);  // 004C62F6 push 0x7FE73C
    Push(c, c.eax);  // 004C62FB push eax
    W32(c.esp + 0x44u, 0x1u);  // 004C62FC mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D7C0, 0x004C6309);  // 004C6304 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004C6309 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004C630C lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004C6310 mov bl, al
    W32(c.esp + 0x3Cu, c.edi);  // 004C6312 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x004C631B);  // 004C6316 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004C636B;  // 004C631D jz 0x004C636B
    c.edx = c.esp + 0x48u;  // 004C631F lea edx, [esp+0x48]
    Push(c, c.edx);  // 004C6323 push edx
    Push(c, c.esi);  // 004C6324 push esi
    CallAt(c, R32(0x922888u), 0x004C632B);  // 004C6325 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004C632B add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004C632E mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004C6333 push eax
    Push(c, c.ecx);  // 004C6334 push ecx
    c.eax = c.esp;  // 004C6335 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004C6337 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004C633B mov [eax], esi
    CallAt(c, 0x0011E570, 0x004C6342);  // 004C633D call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004C6342 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004C6347 add esp, 0x08
    if (c.eax != 0) {  // 004C634C jz 0x004C6353
        c.eax = c.eax + 0x4u;  // 004C634E add eax, 0x04
        goto loc_004C6355;  // 004C6351 jmp 0x004C6355
    }
    c.eax = 0u;  // 004C6353 xor eax, eax
loc_004C6355:
    c.eax = R32(c.eax);  // 004C6355 mov eax, [eax]
    Push(c, 0xF96EEB04u);  // 004C6357 push 0xF96EEB04
    Push(c, c.eax);  // 004C635C push eax
    CallAt(c, R32(0x9221A4u), 0x004C6363);  // 004C635D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004C6363 add esp, 0x08
    goto loc_004C6514;  // 004C6366 jmp 0x004C6514
loc_004C636B:
    c.eax = c.esp + 0x18u;  // 004C636B lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C636F push eax
    c.ecx = c.esp + 0x4Cu;  // 004C6370 lea ecx, [esp+0x4C]
    CallAt(c, 0x00119C90, 0x004C6379);  // 004C6374 call 0x00119C90
    Push(c, 0x7FE734u);  // 004C6379 push 0x7FE734
    Push(c, c.eax);  // 004C637E push eax
    W32(c.esp + 0x44u, 0x2u);  // 004C637F mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D7C0, 0x004C638C);  // 004C6387 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004C638C add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004C638F lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004C6393 mov bl, al
    W32(c.esp + 0x3Cu, c.edi);  // 004C6395 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x004C639E);  // 004C6399 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x48u;  // 004C63A0 lea ecx, [esp+0x48]
    if (ua == 0) goto loc_004C6415;  // 004C63A4 jz 0x004C6415
    Push(c, c.ecx);  // 004C63A6 push ecx
    Push(c, c.esi);  // 004C63A7 push esi
    CallAt(c, R32(0x922888u), 0x004C63AE);  // 004C63A8 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004C63AE add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004C63B1 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004C63B6 push eax
    Push(c, c.ecx);  // 004C63B7 push ecx
    c.eax = c.esp;  // 004C63B8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004C63BA mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004C63BE mov [eax], esi
    CallAt(c, 0x0011E570, 0x004C63C5);  // 004C63C0 call 0x0011E570
    LoadSS(c, 0, R32(0x83ECE8u));  // 004C63C5 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x10u);  // 004C63CD push 0x10
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004C63CF movss [esp+0x28], xmm0
    CallAt(c, R32(0x922928u), 0x004C63DB);  // 004C63D5 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004C63DB add esp, 0x0C
    if (c.eax != 0) {  // 004C63E0 jz 0x004C63FB
        c.edx = R32(c.esp + 0x1Cu);  // 004C63E2 mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A70u);  // 004C63E6 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4BECD0u);  // 004C63EC mov dword ptr [eax+0x04], 0x4BECD0
        W32(c.eax + 0x8u, c.esi);  // 004C63F3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 004C63F6 mov [eax+0x0C], edx
        goto loc_004C63FD;  // 004C63F9 jmp 0x004C63FD
    }
    c.eax = 0u;  // 004C63FB xor eax, eax
loc_004C63FD:
    Push(c, 0x0u);  // 004C63FD push 0x00
    Push(c, c.eax);  // 004C63FF push eax
    Push(c, c.esi);  // 004C6400 push esi
    Push(c, 0x0u);  // 004C6401 push 0x00
    Push(c, 0x0u);  // 004C6403 push 0x00
    Push(c, 0x0u);  // 004C6405 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C640D);  // 004C6407 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C640D add esp, 0x18
    goto loc_004C6514;  // 004C6410 jmp 0x004C6514
loc_004C6415:
    c.eax = c.esp + 0x20u;  // 004C6415 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004C6419 push eax
    CallAt(c, 0x00119C90, 0x004C641F);  // 004C641A call 0x00119C90
    Push(c, 0x7FE728u);  // 004C641F push 0x7FE728
    Push(c, c.eax);  // 004C6424 push eax
    W32(c.esp + 0x44u, 0x3u);  // 004C6425 mov dword ptr [esp+0x44], 0x03
    CallAt(c, 0x0011D7C0, 0x004C6432);  // 004C642D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004C6432 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004C6435 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004C6439 mov bl, al
    W32(c.esp + 0x3Cu, c.edi);  // 004C643B mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x004C6444);  // 004C643F call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x48u;  // 004C6446 lea ecx, [esp+0x48]
    if (ua != 0) {  // 004C644A jz 0x004C649B
        Push(c, c.ecx);  // 004C644C push ecx
        Push(c, c.esi);  // 004C644D push esi
        CallAt(c, R32(0x922888u), 0x004C6454);  // 004C644E call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004C6454 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004C6457 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004C645C push eax
        Push(c, c.ecx);  // 004C645D push ecx
        c.eax = c.esp;  // 004C645E mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 004C6460 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 004C6464 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004C646B);  // 004C6466 call 0x0011E570
        Push(c, c.esi);  // 004C646B push esi
        CallAt(c, R32(0x922B90u), 0x004C6472);  // 004C646C call [0x00922B90]
        c.edx = 0u;  // 004C6472 xor edx, edx
        c.esp = c.esp + 0xCu;  // 004C6474 add esp, 0x0C
        SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004C6479 setnle dl
        c.eax = c.edx;  // 004C647C mov eax, edx
        if (c.eax == 0) goto loc_004C6514;  // 004C6480 jz 0x004C6514
        Push(c, c.ecx);  // 004C6486 push ecx
        c.eax = c.esp;  // 004C6487 mov eax, esp
        W32(c.eax, c.esi);  // 004C6489 mov [eax], esi
        CallAt(c, 0x0012B360, 0x004C6490);  // 004C648B call 0x0012B360
        c.esp = c.esp + 0x4u;  // 004C6490 add esp, 0x04
        W32(c.eax, 0x1u);  // 004C6493 mov dword ptr [eax], 0x01
        goto loc_004C6514;  // 004C6499 jmp 0x004C6514
    }
    c.eax = c.esp + 0x24u;  // 004C649B lea eax, [esp+0x24]
    Push(c, c.eax);  // 004C649F push eax
    CallAt(c, 0x00119C90, 0x004C64A5);  // 004C64A0 call 0x00119C90
    Push(c, 0x7FE718u);  // 004C64A5 push 0x7FE718
    Push(c, c.eax);  // 004C64AA push eax
    W32(c.esp + 0x44u, 0x4u);  // 004C64AB mov dword ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D7C0, 0x004C64B8);  // 004C64B3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004C64B8 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004C64BB lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004C64BF mov bl, al
    W32(c.esp + 0x3Cu, c.edi);  // 004C64C1 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x004C64CA);  // 004C64C5 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004C6514;  // 004C64CC jz 0x004C6514
    c.ecx = c.esp + 0x48u;  // 004C64CE lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004C64D2 push ecx
    Push(c, c.esi);  // 004C64D3 push esi
    CallAt(c, R32(0x922888u), 0x004C64DA);  // 004C64D4 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004C64DA add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004C64DD mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004C64E2 push eax
    Push(c, c.ecx);  // 004C64E3 push ecx
    c.eax = c.esp;  // 004C64E4 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004C64E6 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004C64EA mov [eax], esi
    CallAt(c, 0x0011E570, 0x004C64F1);  // 004C64EC call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004C64F1 add esp, 0x04
    c.eax = c.esp;  // 004C64F4 mov eax, esp
    W32(c.eax, c.esi);  // 004C64F6 mov [eax], esi
    CallAt(c, 0x0012B360, 0x004C64FD);  // 004C64F8 call 0x0012B360
    c.edx = R32(0x922EBCu);  // 004C64FD mov edx, [0x00922EBC]
    Push(c, 0x6B6FE7FAu);  // 004C6503 push 0x6B6FE7FA
    Push(c, c.esi);  // 004C6508 push esi
    W32(c.eax, c.edx);  // 004C6509 mov [eax], edx
    CallAt(c, R32(0x9221A4u), 0x004C6511);  // 004C650B call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 004C6511 add esp, 0x0C
loc_004C6514:
    c.eax = R32(c.esp + 0x48u);  // 004C6514 mov eax, [esp+0x48]
    Push(c, c.eax);  // 004C6518 push eax
    Push(c, c.ecx);  // 004C6519 push ecx
    c.eax = c.esp;  // 004C651A mov eax, esp
    c.ecx = c.esp + 0x38u;  // 004C651C lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.esp);  // 004C6520 mov [esp+0x30], esp
    Push(c, c.ecx);  // 004C6524 push ecx
    W32(c.eax, c.esi);  // 004C6525 mov [eax], esi
    CallAt(c, 0x004B7240, 0x004C652C);  // 004C6527 call 0x004B7240
    c.eax = R32(c.eax);  // 004C652C mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 004C652E add esp, 0x0C
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x48u, c.eax);  // 004C6533 mov [esp+0x48], eax
    if (ua != ub) goto loc_004C6232;  // 004C6537 jnz 0x004C6232
loc_004C653D:
    c.ecx = R32(c.esp + 0x34u);  // 004C653D mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 004C6541 pop edi
    c.esi = Pop(c);  // 004C6542 pop esi
    W32(c.fs_base, c.ecx);  // 004C6543 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C654A pop ebx
    c.esp = c.esp + 0x34u;  // 004C654B add esp, 0x34
    return Ret(c);  // 004C654E ret
}

// BroLvl_tunisia_WaitTillLoop_4D0F09 (004D0F09): a piece of FUN_004cfbe0 (+0x1329); calls DynArray_Resize, ScrField_script_accuracy, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Free; the script interface's 0x922214, 0x922210, 0x922928, 0x92216C, 0x9221A4, 0x922880; a loop
void BroLvl_tunisia_WaitTillLoop_4D0F09(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp;  // 004D0F09 lea esp, [esp]
loc_004D0F10:
    c.edi = c.eax + 0x84Cu;  // 004D0F10 lea edi, [eax+0x84C]
    c.eax = R32(c.edi + 0x8u);  // 004D0F16 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 004D0F19 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004D0F1E jb 0x004D0F2C
        c.eax = c.esi + 0x3u;  // 004D0F20 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D0F23 push eax
        Push(c, c.esi);  // 004D0F24 push esi
        c.ecx = c.edi;  // 004D0F25 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D0F2C);  // 004D0F27 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D0F2C mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004D0F2E mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D0F31 add eax, ebx
    Push(c, c.ecx);  // 004D0F33 push ecx
    CallAt(c, R32(0x922214u), 0x004D0F3A);  // 004D0F34 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D0F3A add esp, 0x04
    if (c.eax == 0) goto loc_004D1083;  // 004D0F3F jz 0x004D1083
    c.edi = R32(0x921D6Cu);  // 004D0F45 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004D0F4B mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004D0F51 add edi, 0x84C
    if (c.ebp >= c.eax) {  // 004D0F59 jb 0x004D0F67
        c.edx = c.esi + 0x3u;  // 004D0F5B lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D0F5E push edx
        Push(c, c.esi);  // 004D0F5F push esi
        c.ecx = c.edi;  // 004D0F60 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D0F67);  // 004D0F62 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D0F67 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004D0F69 add eax, ebx
    c.eax = R32(c.eax);  // 004D0F6B mov eax, [eax]
    Push(c, c.eax);  // 004D0F6D push eax
    CallAt(c, R32(0x922210u), 0x004D0F74);  // 004D0F6E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D0F74 add esp, 0x04
    if (c.eax == 0) goto loc_004D1083;  // 004D0F79 jz 0x004D1083
    c.edi = R32(0x921D6Cu);  // 004D0F7F mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004D0F85 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004D0F8B add edi, 0x84C
    if (c.ebp >= c.eax) {  // 004D0F93 jb 0x004D0FA1
        c.eax = c.esi + 0x3u;  // 004D0F95 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D0F98 push eax
        Push(c, c.esi);  // 004D0F99 push esi
        c.ecx = c.edi;  // 004D0F9A mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D0FA1);  // 004D0F9C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D0FA1 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 004D0FA3 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D0FA6 add eax, ebx
    Push(c, 0xCu);  // 004D0FA8 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D0FB0);  // 004D0FAA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D0FB0 add esp, 0x04
    if (c.eax != 0) {  // 004D0FB5 jz 0x004D0FC9
        W32(c.eax, 0x7F5BA0u);  // 004D0FB7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CED00u);  // 004D0FBD mov dword ptr [eax+0x04], 0x4CED00
        W32(c.eax + 0x8u, c.edi);  // 004D0FC4 mov [eax+0x08], edi
        goto loc_004D0FCB;  // 004D0FC7 jmp 0x004D0FCB
    }
    c.eax = 0u;  // 004D0FC9 xor eax, eax
loc_004D0FCB:
    Push(c, 0x0u);  // 004D0FCB push 0x00
    Push(c, c.eax);  // 004D0FCD push eax
    Push(c, c.edi);  // 004D0FCE push edi
    Push(c, 0x0u);  // 004D0FCF push 0x00
    Push(c, 0x0u);  // 004D0FD1 push 0x00
    Push(c, 0x0u);  // 004D0FD3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D0FDB);  // 004D0FD5 call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004D0FDB mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004D0FE1 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004D0FE7 add edi, 0x84C
    c.esp = c.esp + 0x18u;  // 004D0FED add esp, 0x18
    if (c.ebp >= c.eax) {  // 004D0FF2 jb 0x004D1000
        c.ecx = c.esi + 0x3u;  // 004D0FF4 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D0FF7 push ecx
        Push(c, c.esi);  // 004D0FF8 push esi
        c.ecx = c.edi;  // 004D0FF9 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D1000);  // 004D0FFB call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D1000 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004D1002 mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 004D1005 push ecx
    c.eax = c.eax + c.ebx;  // 004D1006 add eax, ebx
    c.ecx = c.esp;  // 004D1008 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D100A mov [esp+0x3C], esp
    W32(c.ecx, c.edx);  // 004D100E mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D1015);  // 004D1010 call 0x00192770
    LoadSS(c, 0, R32(0x83EB9Cu));  // 004D1015 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D101D movss [eax], xmm0
    c.edi = R32(0x921D6Cu);  // 004D1021 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004D1027 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004D102D add edi, 0x84C
    c.esp = c.esp + 0x4u;  // 004D1033 add esp, 0x04
    if (c.ebp >= c.eax) {  // 004D1038 jb 0x004D1046
        c.eax = c.esi + 0x3u;  // 004D103A lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D103D push eax
        Push(c, c.esi);  // 004D103E push esi
        c.ecx = c.edi;  // 004D103F mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D1046);  // 004D1041 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D1046 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 004D1048 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D104B add eax, ebx
    Push(c, 0xCu);  // 004D104D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D1055);  // 004D104F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D1055 add esp, 0x04
    if (c.eax != 0) {  // 004D105A jz 0x004D106E
        W32(c.eax, 0x7F5BA0u);  // 004D105C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D1062 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.edi);  // 004D1069 mov [eax+0x08], edi
        goto loc_004D1070;  // 004D106C jmp 0x004D1070
    }
    c.eax = 0u;  // 004D106E xor eax, eax
loc_004D1070:
    Push(c, 0x0u);  // 004D1070 push 0x00
    Push(c, c.eax);  // 004D1072 push eax
    Push(c, c.edi);  // 004D1073 push edi
    Push(c, 0x0u);  // 004D1074 push 0x00
    Push(c, 0x0u);  // 004D1076 push 0x00
    Push(c, 0x0u);  // 004D1078 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D1080);  // 004D107A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D1080 add esp, 0x18
loc_004D1083:
    c.eax = R32(0x921D6Cu);  // 004D1083 mov eax, [0x00921D6C]
    c.edi = R32(c.eax + 0x854u);  // 004D1088 mov edi, [eax+0x854]
    c.esi = c.esi + 1u;  // 004D108E inc esi
    c.edx = 0u;  // 004D108F xor edx, edx
    c.ecx = c.esi - 0x1u;  // 004D1091 lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 004D1094 add ebx, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.edi)) ? 1u : 0u);  // 004D1099 setl dl
    c.ecx = c.edx;  // 004D109C mov ecx, edx
    if (c.ecx != 0) goto loc_004D0F10;  // 004D10A0 jnz 0x004D0F10
    W8(c.eax + 0x848u, uint8_t(0x1u));  // 004D10A6 mov byte ptr [eax+0x848], 0x01
    c.eax = R32(0x921D6Cu);  // 004D10AD mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D10B4 jz 0x004D10BB
        c.eax = c.eax + 0x4u;  // 004D10B6 add eax, 0x04
        goto loc_004D10BD;  // 004D10B9 jmp 0x004D10BD
    }
    c.eax = 0u;  // 004D10BB xor eax, eax
loc_004D10BD:
    c.eax = R32(c.eax);  // 004D10BD mov eax, [eax]
    Push(c, 0xE1DF2BE9u);  // 004D10BF push 0xE1DF2BE9
    Push(c, c.eax);  // 004D10C4 push eax
    CallAt(c, R32(0x9221A4u), 0x004D10CB);  // 004D10C5 call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004D10CB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D10D1 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D10D7 add esi, 0x84C
    c.esp = c.esp + 0x8u;  // 004D10DD add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004D10E2 jnbe 0x004D10EF
        Push(c, 0x4u);  // 004D10E4 push 0x04
        Push(c, 0x1u);  // 004D10E6 push 0x01
        c.ecx = c.esi;  // 004D10E8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D10EF);  // 004D10EA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D10EF mov esi, [esi]
    c.eax = R32(c.esi);  // 004D10F1 mov eax, [esi]
    Push(c, c.eax);  // 004D10F3 push eax
    CallAt(c, R32(0x922214u), 0x004D10FA);  // 004D10F4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D10FA add esp, 0x04
    if (c.eax == 0) goto loc_004D1163;  // 004D10FF jz 0x004D1163
    c.esi = R32(0x921D6Cu);  // 004D1101 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D1107 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D110D add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 004D1115 jnbe 0x004D1122
        Push(c, 0x4u);  // 004D1117 push 0x04
        Push(c, 0x1u);  // 004D1119 push 0x01
        c.ecx = c.esi;  // 004D111B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D1122);  // 004D111D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D1122 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D1124 mov esi, [esi]
    Push(c, c.esi);  // 004D1126 push esi
    CallAt(c, R32(0x922210u), 0x004D112D);  // 004D1127 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D112D add esp, 0x04
    if (c.eax == 0) goto loc_004D1163;  // 004D1132 jz 0x004D1163
    c.esi = R32(0x921D6Cu);  // 004D1134 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D113A mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D1140 add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 004D1148 jnbe 0x004D1155
        Push(c, 0x4u);  // 004D114A push 0x04
        Push(c, 0x1u);  // 004D114C push 0x01
        c.ecx = c.esi;  // 004D114E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D1155);  // 004D1150 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D1155 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D1157 mov esi, [esi]
    Push(c, c.esi);  // 004D1159 push esi
    CallAt(c, R32(0x922880u), 0x004D1160);  // 004D115A call [0x00922880]
    c.esp = c.esp + 0x4u;  // 004D1160 add esp, 0x04
loc_004D1163:
    c.esi = R32(0x921D6Cu);  // 004D1163 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004D1169 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004D116F add esi, 0x84C
    if (c.eax <= 0x1u) {  // 004D1178 jnbe 0x004D1185
        Push(c, 0x5u);  // 004D117A push 0x05
        Push(c, 0x2u);  // 004D117C push 0x02
        c.ecx = c.esi;  // 004D117E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D1185);  // 004D1180 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D1185 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D1187 add eax, 0x04
    c.eax = R32(c.eax);  // 004D118A mov eax, [eax]
    Push(c, c.eax);  // 004D118C push eax
    CallAt(c, R32(0x922880u), 0x004D1193);  // 004D118D call [0x00922880]
    c.ecx = R32(0x921D6Cu);  // 004D1193 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D1199 add esp, 0x04
    if (c.ecx != 0) {  // 004D119E jz 0x004D11A5
        c.ecx = c.ecx + 0x4u;  // 004D11A0 add ecx, 0x04
        goto loc_004D11A7;  // 004D11A3 jmp 0x004D11A7
    }
    c.ecx = 0u;  // 004D11A5 xor ecx, ecx
loc_004D11A7:
    c.eax = 0xF96EEB04u;  // 004D11A7 mov eax, 0xF96EEB04
    Push(c, c.eax);  // 004D11AC push eax
    Push(c, c.ecx);  // 004D11AD push ecx
    c.ecx = R32(c.ecx);  // 004D11AE mov ecx, [ecx]
    c.eax = c.esp;  // 004D11B0 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004D11B2 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 004D11B6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D11BD);  // 004D11B8 call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004D11BD mov edx, [0x00921D6C]
    c.esi = R32(c.edx + 0x858u);  // 004D11C3 mov esi, [edx+0x858]
    Push(c, 0xCu);  // 004D11C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D11D1);  // 004D11CB call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004D11D1 add esp, 0x0C
    if (c.eax != 0) {  // 004D11D6 jz 0x004D11EA
        W32(c.eax, 0x7F5BA0u);  // 004D11D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CC5A0u);  // 004D11DE mov dword ptr [eax+0x04], 0x4CC5A0
        W32(c.eax + 0x8u, c.esi);  // 004D11E5 mov [eax+0x08], esi
        goto loc_004D11EC;  // 004D11E8 jmp 0x004D11EC
    }
    c.eax = 0u;  // 004D11EA xor eax, eax
loc_004D11EC:
    Push(c, 0x0u);  // 004D11EC push 0x00
    Push(c, c.eax);  // 004D11EE push eax
    Push(c, c.esi);  // 004D11EF push esi
    Push(c, 0x0u);  // 004D11F0 push 0x00
    Push(c, 0x0u);  // 004D11F2 push 0x00
    Push(c, 0x0u);  // 004D11F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D11FC);  // 004D11F6 call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004D11FC mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x858u);  // 004D1202 mov edx, [ecx+0x858]
    c.esp = c.esp + 0x14u;  // 004D1208 add esp, 0x14
    c.eax = c.esp;  // 004D120B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004D120D mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 004D1211 mov [eax], edx
    CallAt(c, 0x00192770, 0x004D1218);  // 004D1213 call 0x00192770
    LoadSS(c, 0, R32(0x83F11Cu));  // 004D1218 movss xmm0, dword ptr [0x0083F11C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D1220 movss [eax], xmm0
    c.eax = R32(0x921D6Cu);  // 004D1224 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x858u);  // 004D1229 mov eax, [eax+0x858]
    Push(c, c.eax);  // 004D122F push eax
    CallAt(c, 0x0011DB20, 0x004D1235);  // 004D1230 call 0x0011DB20
    c.esi = c.eax;  // 004D1235 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004D1237 add esp, 0x08
    if (c.esi == 0) {  // 004D123C jnz 0x004D1243
        c.esi = 0x922E94u;  // 004D123E mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D1243 push 0xEFB05F93
    c.ecx = c.esi;  // 004D1248 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D124F);  // 004D124A call 0x0011DB70
    if (c.eax == 0) {  // 004D1251 jnz 0x004D1272
        LoadSS(c, 0, R32(0x922EACu));  // 004D1253 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004D125B movss [esp+0x38], xmm0
        c.ecx = R32(c.esp + 0x38u);  // 004D1261 mov ecx, [esp+0x38]
        Push(c, c.ecx);  // 004D1265 push ecx
        Push(c, 0xEFB05F93u);  // 004D1266 push 0xEFB05F93
        c.ecx = c.esi;  // 004D126B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D1272);  // 004D126D call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004D1272 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 004D127A movss [eax], xmm0
    c.edx = R32(0x921D6Cu);  // 004D127E mov edx, [0x00921D6C]
    c.esi = R32(c.edx + 0x858u);  // 004D1284 mov esi, [edx+0x858]
    Push(c, 0xCu);  // 004D128A push 0x0C
    CallAt(c, R32(0x922928u), 0x004D1292);  // 004D128C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D1292 add esp, 0x04
    if (c.eax != 0) {  // 004D1297 jz 0x004D12AB
        W32(c.eax, 0x7F5BA0u);  // 004D1299 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D129F mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.esi);  // 004D12A6 mov [eax+0x08], esi
        goto loc_004D12AD;  // 004D12A9 jmp 0x004D12AD
    }
    c.eax = 0u;  // 004D12AB xor eax, eax
loc_004D12AD:
    Push(c, 0x0u);  // 004D12AD push 0x00
    Push(c, c.eax);  // 004D12AF push eax
    Push(c, c.esi);  // 004D12B0 push esi
    Push(c, 0x0u);  // 004D12B1 push 0x00
    Push(c, 0x0u);  // 004D12B3 push 0x00
    Push(c, 0x0u);  // 004D12B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D12BD);  // 004D12B7 call [0x0092216C]
    c.eax = R32(c.esp + 0x60u);  // 004D12BD mov eax, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 004D12C1 add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0x8Cu, uint8_t(0x11u));  // 004D12C6 mov byte ptr [esp+0x8C], 0x11
    if (ua != 0) {  // 004D12CE jz 0x004D12D9
        Push(c, c.eax);  // 004D12D0 push eax
        CallAt(c, 0x002F5E10, 0x004D12D6);  // 004D12D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004D12D6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x54u);  // 004D12D9 mov eax, [esp+0x54]
    ua = c.eax;
    W8(c.esp + 0x8Cu, uint8_t(0x10u));  // 004D12DF mov byte ptr [esp+0x8C], 0x10
    if (ua != 0) {  // 004D12E7 jz 0x004D12F2
        Push(c, c.eax);  // 004D12E9 push eax
        CallAt(c, 0x002F5E10, 0x004D12EF);  // 004D12EA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004D12EF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 004D12F2 mov eax, [esp+0x3C]
    ua = c.eax;
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 004D12F8 mov dword ptr [esp+0x8C], 0xFFFFFFFF
    if (ua != 0) {  // 004D1303 jz 0x004D130E
        Push(c, c.eax);  // 004D1305 push eax
        CallAt(c, 0x002F5E10, 0x004D130B);  // 004D1306 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004D130B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x84u);  // 004D130E mov ecx, [esp+0x84]
    c.edi = Pop(c);  // 004D1315 pop edi
    c.esi = Pop(c);  // 004D1316 pop esi
    c.ebp = Pop(c);  // 004D1317 pop ebp
    W32(c.fs_base, c.ecx);  // 004D1318 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D131F pop ebx
    c.esp = c.esp + 0x80u;  // 004D1320 add esp, 0x80
    return Ret(c);  // 004D1326 ret
}

// BroLvl_tunisia_WaitTillLoop_4DC94D (004DC94D): a piece of FUN_004dc750 (+0x1FD); calls DynArray_Resize, CRT_ftol2, Scr_WaitTill, ScriptString_Copy, BroLvl_tunisia_MuzzleFlashShot, Scr_Wait, FUN_004dc3f0; the script interface's 0x922214, 0x922210, 0x922B20, 0x922268, 0x9228CC; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitTillLoop_4DC94D(X86Context& c) {
    double da = 0, db = 0;
    goto loc_004DC94D;
loc_004DC8E1:
    c.esp = c.esp + 0x8u;  // 004DC8E1 add esp, 0x08
loc_004DC8E4:
    c.eax = R32(0x921D6Cu);  // 004DC8E4 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x858u);  // 004DC8E9 mov ecx, [eax+0x858]
    c.esi = R32(0x922E84u);  // 004DC8EF mov esi, [0x00922E84]
    Push(c, c.ecx);  // 004DC8F5 push ecx
    W32(c.esp + 0x28u, c.esi);  // 004DC8F6 mov [esp+0x28], esi
    W32(c.esp + 0x14u, 0xF42400u);  // 004DC8FA mov dword ptr [esp+0x14], 0xF42400
    CallAt(c, R32(0x922214u), 0x004DC908);  // 004DC902 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004DC908 add esp, 0x04
    if (c.eax == 0) goto loc_004DCB09;  // 004DC90D jz 0x004DCB09
    c.edx = R32(0x921D6Cu);  // 004DC913 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x858u);  // 004DC919 mov eax, [edx+0x858]
    Push(c, c.eax);  // 004DC91F push eax
    CallAt(c, R32(0x922210u), 0x004DC926);  // 004DC920 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004DC926 add esp, 0x04
    if (c.eax == 0) goto loc_004DCB09;  // 004DC92B jz 0x004DCB09
    c.ecx = R32(c.esp + 0x20u);  // 004DC931 mov ecx, [esp+0x20]
    c.eax = 0u;  // 004DC935 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004DC939 setnle al
    if (c.eax == 0) goto loc_004DCB1C;  // 004DC93E jz 0x004DCB1C
    c.edi = 0u;  // 004DC944 xor edi, edi
    c.esi = 0x1u;  // 004DC946 mov esi, 0x01
    goto loc_004DC950;  // 004DC94B jmp 0x004DC950
loc_004DC94D:
    c.ecx = c.ecx;  // 004DC94D lea ecx, [ecx]
loc_004DC950:
    c.ebp = c.esi - 0x1u;  // 004DC950 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 004DC955 jnb 0x004DC95F
        c.eax = R32(c.esp + 0x18u);  // 004DC957 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004DC95B add eax, edi
        goto loc_004DC974;  // 004DC95D jmp 0x004DC974
    }
    c.ecx = c.esi + 0x3u;  // 004DC95F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004DC962 push ecx
    Push(c, c.esi);  // 004DC963 push esi
    c.ecx = c.esp + 0x20u;  // 004DC964 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004DC96D);  // 004DC968 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004DC96D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004DC971 lea eax, [edi+edx*1]
loc_004DC974:
    c.eax = R32(c.eax);  // 004DC974 mov eax, [eax]
    Push(c, c.eax);  // 004DC976 push eax
    CallAt(c, R32(0x922210u), 0x004DC97D);  // 004DC977 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004DC97D add esp, 0x04
    if (c.eax == 0) goto loc_004DCAED;  // 004DC982 jz 0x004DCAED
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004DC98C jnb 0x004DC996
        c.eax = R32(c.esp + 0x18u);  // 004DC98E mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004DC992 add eax, edi
        goto loc_004DC9AB;  // 004DC994 jmp 0x004DC9AB
    }
    c.ecx = c.esi + 0x3u;  // 004DC996 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004DC999 push ecx
    Push(c, c.esi);  // 004DC99A push esi
    c.ecx = c.esp + 0x20u;  // 004DC99B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004DC9A4);  // 004DC99F call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004DC9A4 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004DC9A8 lea eax, [edi+edx*1]
loc_004DC9AB:
    c.eax = R32(c.eax);  // 004DC9AB mov eax, [eax]
    Push(c, c.eax);  // 004DC9AD push eax
    c.ecx = c.esp + 0x88u;  // 004DC9AE lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 004DC9B5 push ecx
    CallAt(c, R32(0x922B20u), 0x004DC9BC);  // 004DC9B6 call [0x00922B20]
    c.edx = R32(c.eax);  // 004DC9BC mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 004DC9BE mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 004DC9C2 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 004DC9C5 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004DC9C9 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA4u;  // 004DC9CC lea eax, [esp+0xA4]
    Push(c, c.ebx);  // 004DC9D3 push ebx
    Push(c, c.eax);  // 004DC9D4 push eax
    W32(c.esp + 0x78u, c.edx);  // 004DC9D5 mov [esp+0x78], edx
    CallAt(c, R32(0x922B20u), 0x004DC9DF);  // 004DC9D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004DC9DF mov ecx, [eax]
    W32(c.esp + 0x88u, c.ecx);  // 004DC9E1 mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x4u);  // 004DC9E8 mov edx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.edx);  // 004DC9EB mov [esp+0x8C], edx
    c.eax = R32(c.eax + 0x8u);  // 004DC9F2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 004DC9F5 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 004DC9F9 push ecx
    c.edx = c.esp + 0x8Cu;  // 004DC9FA lea edx, [esp+0x8C]
    Push(c, c.edx);  // 004DCA01 push edx
    W32(c.esp + 0x98u, c.eax);  // 004DCA02 mov [esp+0x98], eax
    CallAt(c, R32(0x922268u), 0x004DCA0F);  // 004DCA09 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004DCA0F fild [esp+0x28]
    c.esp = c.esp + 0x18u;  // 004DCA13 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DCA16 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DCA18 fstp st0
    if (da > db) {  // 004DCA1A jbe 0x004DCA23
        c.eax = 0x1u;  // 004DCA1C mov eax, 0x01
        goto loc_004DCA25;  // 004DCA21 jmp 0x004DCA25
    }
    c.eax = 0u;  // 004DCA23 xor eax, eax
loc_004DCA25:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DCA25 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DCA30 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DCAED;  // 004DCA34 jnp 0x004DCAED
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004DCA3E jnb 0x004DCA48
        c.eax = R32(c.esp + 0x18u);  // 004DCA40 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004DCA44 add eax, edi
        goto loc_004DCA5D;  // 004DCA46 jmp 0x004DCA5D
    }
    c.ecx = c.esi + 0x3u;  // 004DCA48 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004DCA4B push ecx
    Push(c, c.esi);  // 004DCA4C push esi
    c.ecx = c.esp + 0x20u;  // 004DCA4D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004DCA56);  // 004DCA51 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004DCA56 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004DCA5A lea eax, [edi+edx*1]
loc_004DCA5D:
    c.eax = R32(c.eax);  // 004DCA5D mov eax, [eax]
    Push(c, c.eax);  // 004DCA5F push eax
    c.ecx = c.esp + 0x94u;  // 004DCA60 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 004DCA67 push ecx
    CallAt(c, R32(0x922B20u), 0x004DCA6E);  // 004DCA68 call [0x00922B20]
    c.edx = R32(c.eax);  // 004DCA6E mov edx, [eax]
    W32(c.esp + 0x74u, c.edx);  // 004DCA70 mov [esp+0x74], edx
    c.ecx = R32(c.eax + 0x4u);  // 004DCA74 mov ecx, [eax+0x04]
    W32(c.esp + 0x78u, c.ecx);  // 004DCA77 mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x8u);  // 004DCA7B mov edx, [eax+0x08]
    c.eax = c.esp + 0xB0u;  // 004DCA7E lea eax, [esp+0xB0]
    Push(c, c.ebx);  // 004DCA85 push ebx
    Push(c, c.eax);  // 004DCA86 push eax
    W32(c.esp + 0x84u, c.edx);  // 004DCA87 mov [esp+0x84], edx
    CallAt(c, R32(0x922B20u), 0x004DCA94);  // 004DCA8E call [0x00922B20]
    c.ecx = R32(c.eax);  // 004DCA94 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 004DCA96 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 004DCA9A mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 004DCA9D mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 004DCAA1 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x7Cu;  // 004DCAA4 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 004DCAA8 push ecx
    c.edx = c.esp + 0x5Cu;  // 004DCAA9 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 004DCAAD push edx
    W32(c.esp + 0x68u, c.eax);  // 004DCAAE mov [esp+0x68], eax
    CallAt(c, R32(0x922268u), 0x004DCAB8);  // 004DCAB2 call [0x00922268]
    c.esp = c.esp + 0x18u;  // 004DCAB8 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x004DCAC0);  // 004DCABB call 0x001F0BF4
    W32(c.esp + 0x10u, c.eax);  // 004DCAC0 mov [esp+0x10], eax
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004DCAC8 jnb 0x004DCAD2
        c.eax = R32(c.esp + 0x18u);  // 004DCACA mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004DCACE add eax, edi
        goto loc_004DCAE7;  // 004DCAD0 jmp 0x004DCAE7
    }
    c.ecx = c.esi + 0x3u;  // 004DCAD2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004DCAD5 push ecx
    Push(c, c.esi);  // 004DCAD6 push esi
    c.ecx = c.esp + 0x20u;  // 004DCAD7 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004DCAE0);  // 004DCADB call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004DCAE0 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004DCAE4 lea eax, [edi+edx*1]
loc_004DCAE7:
    c.eax = R32(c.eax);  // 004DCAE7 mov eax, [eax]
    W32(c.esp + 0x24u, c.eax);  // 004DCAE9 mov [esp+0x24], eax
loc_004DCAED:
    c.ecx = R32(c.esp + 0x20u);  // 004DCAED mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 004DCAF1 inc esi
    c.eax = 0u;  // 004DCAF2 xor eax, eax
    c.edi = c.edi + 0x4u;  // 004DCAF4 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004DCAF7 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004DCAFC setl al
    if (c.eax != 0) goto loc_004DC950;  // 004DCB01 jnz 0x004DC950
    goto loc_004DCB18;  // 004DCB07 jmp 0x004DCB18
loc_004DCB09:
    c.eax = R32(0x921D6Cu);  // 004DCB09 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x6ECu);  // 004DCB0E mov ecx, [eax+0x6EC]
    W32(c.esp + 0x24u, c.ecx);  // 004DCB14 mov [esp+0x24], ecx
loc_004DCB18:
    c.esi = R32(c.esp + 0x24u);  // 004DCB18 mov esi, [esp+0x24]
loc_004DCB1C:
    c.xmm[0] = X86Xmm{};  // 004DCB1C xorps xmm0, xmm0
    c.edx = c.esp + 0x54u;  // 004DCB1F lea edx, [esp+0x54]
    Push(c, c.edx);  // 004DCB23 push edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DCB24 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83F238u));  // 004DCB2A movss xmm0, dword ptr [0x0083F238]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DCB32 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004DCB38 movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.esi);  // 004DCB40 push esi
    Push(c, c.ebx);  // 004DCB41 push ebx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004DCB42 movss [esp+0x68], xmm0
    CallAt(c, R32(0x9228CCu), 0x004DCB4E);  // 004DCB48 call [0x009228CC]
    Push(c, c.esi);  // 004DCB4E push esi
    CallAt(c, R32(0x922214u), 0x004DCB55);  // 004DCB4F call [0x00922214]
    c.esp = c.esp + 0x10u;  // 004DCB55 add esp, 0x10
    if (c.eax == 0) goto loc_004DCCF0;  // 004DCB5A jz 0x004DCCF0
    if (c.esi == R32(c.esp + 0x28u)) goto loc_004DCCF0;  // 004DCB64 jz 0x004DCCF0
    c.eax = 0x3D70A110u;  // 004DCB6A mov eax, 0x3D70A110
    Push(c, c.eax);  // 004DCB6F push eax
    Push(c, c.ecx);  // 004DCB70 push ecx
    c.eax = c.esp;  // 004DCB71 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004DCB73 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 004DCB77 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x004DCB7E);  // 004DCB79 call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 004DCB7E xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004DCB81 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83F238u));  // 004DCB87 movss xmm0, dword ptr [0x0083F238]
    c.edi = R32(c.esp + 0x44u);  // 004DCB8F mov edi, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DCB93 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004DCB99 movss xmm0, dword ptr [0x007E5BF0]
    c.esi = R32(c.esp + 0x48u);  // 004DCBA1 mov esi, [esp+0x48]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004DCBA5 movss [esp+0x4C], xmm0
    c.ebp = R32(c.esp + 0x4Cu);  // 004DCBAB mov ebp, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 004DCBAF add esp, 0x08
    W32(c.esp + 0x10u, 0x5u);  // 004DCBB2 mov dword ptr [esp+0x10], 0x05
    c.ebx = c.ebx;  // 004DCBBA lea ebx, [ebx]
loc_004DCBC0:
    c.esp = c.esp - 0xCu;  // 004DCBC0 sub esp, 0x0C
    c.eax = c.esp;  // 004DCBC3 mov eax, esp
    Push(c, c.ecx);  // 004DCBC5 push ecx
    W32(c.eax, c.edi);  // 004DCBC6 mov [eax], edi
    W32(c.eax + 0x4u, c.esi);  // 004DCBC8 mov [eax+0x04], esi
    c.ecx = c.esp;  // 004DCBCB mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004DCBCD mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 004DCBD1 push 0x922E90
    W32(c.eax + 0x8u, c.ebp);  // 004DCBD6 mov [eax+0x08], ebp
    CallAt(c, 0x0011D5E0, 0x004DCBDE);  // 004DCBD9 call 0x0011D5E0
    Push(c, c.ecx);  // 004DCBDE push ecx
    c.ecx = R32(c.esp + 0x38u);  // 004DCBDF mov ecx, [esp+0x38]
    c.eax = c.esp;  // 004DCBE3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004DCBE5 mov [esp+0x28], esp
    Push(c, c.ecx);  // 004DCBE9 push ecx
    W32(c.eax, c.ecx);  // 004DCBEA mov [eax], ecx
    c.eax = c.esp;  // 004DCBEC mov eax, esp
    c.edx = c.esp + 0x47u;  // 004DCBEE lea edx, [esp+0x47]
    W32(c.esp + 0x2Cu, c.esp);  // 004DCBF2 mov [esp+0x2C], esp
    Push(c, c.edx);  // 004DCBF6 push edx
    W32(c.eax, c.ebx);  // 004DCBF7 mov [eax], ebx
    CallAt(c, 0x004B69F0, 0x004DCBFE);  // 004DCBF9 call 0x004B69F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DCBFE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 004DCC00 add esp, 0x1C
    if ((c.ecx & 0xFF) != 0) goto loc_004DCC2E;  // 004DCC05 jnz 0x004DCC2E
    c.edx = R32(c.esp + 0x10u);  // 004DCC07 mov edx, [esp+0x10]
    c.eax = 0u;  // 004DCC0B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 004DCC0F setnle al
    if (c.eax == 0) goto loc_004DCC2E;  // 004DCC14 jz 0x004DCC2E
    Push(c, 0x3E4CCCCDu);  // 004DCC16 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DCC20);  // 004DCC1B call 0x0011E4F0
    c.eax = R32(c.esp + 0x14u);  // 004DCC20 mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004DCC24 add esp, 0x04
    c.eax = c.eax - 1u;  // 004DCC27 dec eax
    W32(c.esp + 0x10u, c.eax);  // 004DCC28 mov [esp+0x10], eax
    goto loc_004DCBC0;  // 004DCC2C jmp 0x004DCBC0
loc_004DCC2E:
    Push(c, 0x3E4CCCCDu);  // 004DCC2E push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DCC38);  // 004DCC33 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 004DCC38 xorps xmm0, xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004DCC3B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83F238u));  // 004DCC41 movss xmm0, dword ptr [0x0083F238]
    c.ecx = R32(c.esp + 0x34u);  // 004DCC49 mov ecx, [esp+0x34]
    c.esp = c.esp - 0x8u;  // 004DCC4D sub esp, 0x08
    c.eax = c.esp;  // 004DCC50 mov eax, esp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004DCC52 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004DCC58 movss xmm0, dword ptr [0x007E5BF0]
    c.edx = R32(c.esp + 0x40u);  // 004DCC60 mov edx, [esp+0x40]
    W32(c.eax, c.ecx);  // 004DCC64 mov [eax], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004DCC66 movss [esp+0x44], xmm0
    c.ecx = R32(c.esp + 0x44u);  // 004DCC6C mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 004DCC70 push ecx
    W32(c.eax + 0x4u, c.edx);  // 004DCC71 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004DCC74 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 004DCC77 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004DCC79 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 004DCC7D push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004DCC87);  // 004DCC82 call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 004DCC87 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 004DCC8B push ecx
    c.eax = c.esp;  // 004DCC8C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004DCC8E mov [esp+0x28], esp
    Push(c, c.ecx);  // 004DCC92 push ecx
    W32(c.eax, c.edx);  // 004DCC93 mov [eax], edx
    c.eax = c.esp;  // 004DCC95 mov eax, esp
    W32(c.eax, c.ebx);  // 004DCC97 mov [eax], ebx
    c.eax = c.esp + 0x46u;  // 004DCC99 lea eax, [esp+0x46]
    W32(c.esp + 0x2Cu, c.esp);  // 004DCC9D mov [esp+0x2C], esp
    Push(c, c.eax);  // 004DCCA1 push eax
    CallAt(c, 0x004B69F0, 0x004DCCA7);  // 004DCCA2 call 0x004B69F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DCCA7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 004DCCA9 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) goto loc_004DC8E4;  // 004DCCAE jz 0x004DC8E4
    Push(c, c.ecx);  // 004DCCB4 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 004DCCB5 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 004DCCB9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004DCCBB mov [esp+0x18], esp
    Push(c, c.ecx);  // 004DCCBF push ecx
    W32(c.eax, c.ecx);  // 004DCCC0 mov [eax], ecx
    c.eax = c.esp;  // 004DCCC2 mov eax, esp
    c.edx = c.esp + 0x35u;  // 004DCCC4 lea edx, [esp+0x35]
    W32(c.esp + 0x1Cu, c.esp);  // 004DCCC8 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004DCCCC push edx
    W32(c.eax, c.ebx);  // 004DCCCD mov [eax], ebx
    CallAt(c, 0x004DC3F0, 0x004DCCD4);  // 004DCCCF call 0x004DC3F0
    c.esp = c.esp + 0xCu;  // 004DCCD4 add esp, 0x0C
    c.eax = 0x6EE43305u;  // 004DCCD7 mov eax, 0x6EE43305
    Push(c, c.eax);  // 004DCCDC push eax
    Push(c, c.ecx);  // 004DCCDD push ecx
    c.eax = c.esp;  // 004DCCDE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004DCCE0 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 004DCCE4 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x004DCCEB);  // 004DCCE6 call 0x0011E570
    goto loc_004DC8E1;  // 004DCCEB jmp 0x004DC8E1
loc_004DCCF0:
    Push(c, 0x3E4CCCCDu);  // 004DCCF0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DCCFA);  // 004DCCF5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DCCFA add esp, 0x04
    goto loc_004DC8E4;  // 004DCCFD jmp 0x004DC8E4
}

// BroLvl_tunisia_EngineSmokeTrail_WaitLoop_4B6D20 (004B6D20): the texts tag_engine, script_origin, smk_trail_thick_lg_black_a; calls ScriptString_FromText, ScrField_Default_4C9E9556, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x9223C4, 0x92261C, 0x9222F0, 0x9224FC, 0x922B38, 0x922B20, 0x922268, 0x9221DC, 0x922230; a loop; an SEH frame (the same code as BroLvl_tunisia_EngineSmokeTrail_WaitLoop_4B3FD0, 0x004B3FD0, of TUNISIA)
void BroLvl_tunisia_EngineSmokeTrail_WaitLoop_4B6D20(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004B6D20 push 0xFFFFFFFF
    Push(c, 0x343868u);  // 004B6D22 push 0x343868
    c.eax = R32(c.fs_base);  // 004B6D27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B6D2D push eax
    W32(c.fs_base, c.esp);  // 004B6D2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004B6D35 sub esp, 0x44
    Push(c, c.ebx);  // 004B6D38 push ebx
    Push(c, c.ebp);  // 004B6D39 push ebp
    Push(c, c.esi);  // 004B6D3A push esi
    c.esi = R32(c.esp + 0x60u);  // 004B6D3B mov esi, [esp+0x60]
    Push(c, c.edi);  // 004B6D3F push edi
    Push(c, 0x6730AE8u);  // 004B6D40 push 0x6730AE8
    Push(c, c.esi);  // 004B6D45 push esi
    CallAt(c, R32(0x922188u), 0x004B6D4C);  // 004B6D46 call [0x00922188]
    LoadSS(c, 0, R32(0x83ECD8u));  // 004B6D4C movss xmm0, dword ptr [0x0083ECD8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004B6D54 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EB4Cu));  // 004B6D5A movss xmm0, dword ptr [0x0083EB4C]
    c.esp = c.esp + 0x8u;  // 004B6D62 add esp, 0x08
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004B6D65 movss [esp+0x64], xmm0
    CallAt(c, R32(0x9223C4u), 0x004B6D71);  // 004B6D6B call [0x009223C4]
    Push(c, 0x7FCF20u);  // 004B6D71 push 0x7FCF20
    c.ecx = c.esp + 0x18u;  // 004B6D76 lea ecx, [esp+0x18]
    c.ebp = c.eax + 0x2710u;  // 004B6D7A lea ebp, [eax+0x2710]
    CallAt(c, 0x0011EB50, 0x004B6D85);  // 004B6D80 call 0x0011EB50
    Push(c, 0x83AB88u);  // 004B6D85 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 004B6D8A lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, 0x0u);  // 004B6D8E mov dword ptr [esp+0x60], 0x00
    CallAt(c, 0x0011EB50, 0x004B6D9B);  // 004B6D96 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004B6D9B movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 004B6DA3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004B6DA7 push eax
    c.ecx = c.esp + 0x28u;  // 004B6DA8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004B6DAC push ecx
    Push(c, c.esi);  // 004B6DAD push esi
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 004B6DAE mov byte ptr [esp+0x68], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004B6DB3 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004B6DB9 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004B6DBF movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x004B6DCB);  // 004B6DC5 call [0x0092261C]
    c.edx = R32(c.esp + 0x30u);  // 004B6DCB mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 004B6DCF mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 004B6DD3 mov ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 004B6DD7 mov [esp+0x3C], edx
    Push(c, 0x0u);  // 004B6DDB push 0x00
    c.edx = c.esp + 0x40u;  // 004B6DDD lea edx, [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 004B6DE1 mov [esp+0x44], eax
    Push(c, c.edx);  // 004B6DE5 push edx
    c.eax = c.esp + 0x24u;  // 004B6DE6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004B6DEA push eax
    W32(c.esp + 0x50u, c.ecx);  // 004B6DEB mov [esp+0x50], ecx
    CallAt(c, R32(0x9222F0u), 0x004B6DF5);  // 004B6DEF call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004B6DF5 add esp, 0x14
    c.edi = c.eax;  // 004B6DF8 mov edi, eax
    c.eax = c.esp;  // 004B6DFA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004B6DFC mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B6E00 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B6E07);  // 004B6E02 call 0x0012A050
    c.esp = c.esp + 0x4u;  // 004B6E07 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 004B6E0A lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 004B6E0E mov [eax], edi
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 004B6E10 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x004B6E1A);  // 004B6E15 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004B6E1A or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 004B6E1D lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 004B6E21 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x004B6E2A);  // 004B6E25 call 0x0011D640
    Push(c, c.ecx);  // 004B6E2A push ecx
    c.eax = c.esp;  // 004B6E2B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004B6E2D mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B6E31 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B6E38);  // 004B6E33 call 0x0012A050
    c.eax = R32(c.eax);  // 004B6E38 mov eax, [eax]
    Push(c, c.esi);  // 004B6E3A push esi
    Push(c, c.eax);  // 004B6E3B push eax
    CallAt(c, R32(0x9224FCu), 0x004B6E42);  // 004B6E3C call [0x009224FC]
    c.esp = c.esp + 0xCu;  // 004B6E42 add esp, 0x0C
    c.edi = 0x2u;  // 004B6E45 mov edi, 0x02
    c.ebx = c.ebx;  // 004B6E4A lea ebx, [ebx]
loc_004B6E50:
    Push(c, c.esi);  // 004B6E50 push esi
    CallAt(c, R32(0x922B38u), 0x004B6E57);  // 004B6E51 call [0x00922B38]
    x87_push(c, double(F(0x83EB90u)));  // 004B6E57 fld [0x0083EB90]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004B6E5D fxch st1
    c.esp = c.esp + 0x4u;  // 004B6E5F add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004B6E62 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004B6E64 fstp st0
    if (da > db) {  // 004B6E66 jbe 0x004B6E6F
        c.eax = 0x1u;  // 004B6E68 mov eax, 0x01
        goto loc_004B6E71;  // 004B6E6D jmp 0x004B6E71
    }
    c.eax = 0u;  // 004B6E6F xor eax, eax
loc_004B6E71:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B6E71 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004B6E7C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004B6FFB;  // 004B6E80 jnp 0x004B6FFB
    CallAt(c, R32(0x9223C4u), 0x004B6E8C);  // 004B6E86 call [0x009223C4]
    c.ecx = 0u;  // 004B6E8C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) > int32_t(c.eax)) ? 1u : 0u);  // 004B6E90 setnle cl
    c.eax = c.ecx;  // 004B6E93 mov eax, ecx
    if (c.eax == 0) goto loc_004B6FFB;  // 004B6E97 jz 0x004B6FFB
    Push(c, c.ecx);  // 004B6E9D push ecx
    c.eax = c.esp;  // 004B6E9E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004B6EA0 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B6EA4 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B6EAB);  // 004B6EA6 call 0x0012A050
    c.edx = R32(c.eax);  // 004B6EAB mov edx, [eax]
    Push(c, c.edx);  // 004B6EAD push edx
    c.eax = c.esp + 0x44u;  // 004B6EAE lea eax, [esp+0x44]
    Push(c, c.eax);  // 004B6EB2 push eax
    CallAt(c, R32(0x922B20u), 0x004B6EB9);  // 004B6EB3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B6EB9 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 004B6EBB mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B6EBF mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 004B6EC2 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 004B6EC6 mov eax, [eax+0x08]
    Push(c, 0x3D4CCCCDu);  // 004B6EC9 push 0x3D4CCCCD
    W32(c.esp + 0x3Cu, c.eax);  // 004B6ECE mov [esp+0x3C], eax
    CallAt(c, 0x0011E4F0, 0x004B6ED7);  // 004B6ED2 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004B6ED7 add esp, 0x0C
    c.eax = c.esp;  // 004B6EDA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004B6EDC mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B6EE0 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B6EE7);  // 004B6EE2 call 0x0012A050
    c.ecx = R32(c.eax);  // 004B6EE7 mov ecx, [eax]
    Push(c, c.ecx);  // 004B6EE9 push ecx
    c.edx = c.esp + 0x50u;  // 004B6EEA lea edx, [esp+0x50]
    Push(c, c.edx);  // 004B6EEE push edx
    CallAt(c, R32(0x922B20u), 0x004B6EF5);  // 004B6EEF call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B6EF5 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 004B6EF7 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B6EFB mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 004B6EFE mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 004B6F02 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 004B6F05 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004B6F09 push ecx
    c.edx = c.esp + 0x34u;  // 004B6F0A lea edx, [esp+0x34]
    Push(c, c.edx);  // 004B6F0E push edx
    W32(c.esp + 0x4Cu, c.eax);  // 004B6F0F mov [esp+0x4C], eax
    CallAt(c, R32(0x922268u), 0x004B6F19);  // 004B6F13 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B6F19 fadd [esp+0x78]
    Push(c, c.esi);  // 004B6F1D push esi
    FstpF(c, c.esp + 0x7Cu);  // 004B6F1E fstp [esp+0x7C]
    CallAt(c, R32(0x922B38u), 0x004B6F28);  // 004B6F22 call [0x00922B38]
    x87_push(c, double(F(0x83EB20u)));  // 004B6F28 fld [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 004B6F2E add esp, 0x18
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004B6F31 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004B6F33 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004B6F35 fstp st0
    if (da > db) {  // 004B6F37 jbe 0x004B6F40
        c.eax = 0x1u;  // 004B6F39 mov eax, 0x01
        goto loc_004B6F42;  // 004B6F3E jmp 0x004B6F42
    }
    c.eax = 0u;  // 004B6F40 xor eax, eax
loc_004B6F42:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B6F42 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004B6F4D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004B6E50;  // 004B6F51 jnp 0x004B6E50
    c.ecx = R32(c.esp + 0x64u);  // 004B6F57 mov ecx, [esp+0x64]
    c.eax = R32(c.esp + 0x1Cu);  // 004B6F5B mov eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 004B6F5F mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004B6F63 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004B6F69 mov [esp+0x10], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 004B6F72 jbe 0x004B6F7B
        c.eax = 0x1u;  // 004B6F74 mov eax, 0x01
        goto loc_004B6F7D;  // 004B6F79 jmp 0x004B6F7D
    }
    c.eax = 0u;  // 004B6F7B xor eax, eax
loc_004B6F7D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B6F7D cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004B6F88 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004B6E50;  // 004B6F8C jnp 0x004B6E50
    Push(c, c.esi);  // 004B6F92 push esi
    CallAt(c, R32(0x922B38u), 0x004B6F99);  // 004B6F93 call [0x00922B38]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004B6F99 fstp st0
    c.esp = c.esp + 0x4u;  // 004B6F9B add esp, 0x04
    Push(c, 0x7FCF04u);  // 004B6F9E push 0x7FCF04
    c.ecx = c.esp + 0x18u;  // 004B6FA3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004B6FAC);  // 004B6FA7 call 0x0011EB50
    Push(c, c.ecx);  // 004B6FAC push ecx
    c.eax = c.esp;  // 004B6FAD mov eax, esp
    W32(c.esp + 0x60u, c.edi);  // 004B6FAF mov [esp+0x60], edi
    W32(c.esp + 0x24u, c.esp);  // 004B6FB3 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004B6FB7 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B6FBE);  // 004B6FB9 call 0x0012A050
    c.eax = R32(c.eax);  // 004B6FBE mov eax, [eax]
    Push(c, 0x0u);  // 004B6FC0 push 0x00
    Push(c, 0x0u);  // 004B6FC2 push 0x00
    Push(c, 0x0u);  // 004B6FC4 push 0x00
    c.edx = c.esp + 0x24u;  // 004B6FC6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004B6FCA push edx
    Push(c, c.eax);  // 004B6FCB push eax
    CallAt(c, R32(0x9221DCu), 0x004B6FD2);  // 004B6FCC call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 004B6FD2 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004B6FD5 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 004B6FD9 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x004B6FE2);  // 004B6FDD call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 004B6FE2 movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECD8u);  // 004B6FE8 subss xmm0, [0x0083ECD8]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004B6FF0 movss [esp+0x64], xmm0
    goto loc_004B6E50;  // 004B6FF6 jmp 0x004B6E50
loc_004B6FFB:
    CallAt(c, R32(0x9223C4u), 0x004B7001);  // 004B6FFB call [0x009223C4]
    c.ecx = 0u;  // 004B7001 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) > int32_t(c.eax)) ? 1u : 0u);  // 004B7005 setnle cl
    c.eax = c.ecx;  // 004B7008 mov eax, ecx
    if (c.eax == 0) goto loc_004B708A;  // 004B700C jz 0x004B708A
    c.edi = 0x3u;  // 004B700E mov edi, 0x03
    goto loc_004B7020;  // 004B7013 jmp 0x004B7020
loc_004B7020:
    Push(c, 0x7FCF04u);  // 004B7020 push 0x7FCF04
    c.ecx = c.esp + 0x1Cu;  // 004B7025 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004B702E);  // 004B7029 call 0x0011EB50
    Push(c, c.ecx);  // 004B702E push ecx
    c.eax = c.esp;  // 004B702F mov eax, esp
    W32(c.esp + 0x60u, c.edi);  // 004B7031 mov [esp+0x60], edi
    W32(c.esp + 0x68u, c.esp);  // 004B7035 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 004B7039 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B7040);  // 004B703B call 0x0012A050
    c.eax = R32(c.eax);  // 004B7040 mov eax, [eax]
    Push(c, 0x0u);  // 004B7042 push 0x00
    Push(c, 0x0u);  // 004B7044 push 0x00
    Push(c, 0x0u);  // 004B7046 push 0x00
    c.edx = c.esp + 0x28u;  // 004B7048 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004B704C push edx
    Push(c, c.eax);  // 004B704D push eax
    CallAt(c, R32(0x9221DCu), 0x004B7054);  // 004B704E call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 004B7054 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004B7057 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 004B705B mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x004B7064);  // 004B705F call 0x0011D640
    Push(c, 0x3E99999Au);  // 004B7064 push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x004B706F);  // 004B7069 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B706F fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 004B7075 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B707D);  // 004B7078 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004B707D add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x004B7086);  // 004B7080 call [0x009223C4]
    if (int32_t(c.ebp) > int32_t(c.eax)) goto loc_004B7020;  // 004B7088 jnle 0x004B7020
loc_004B708A:
    c.ecx = R32(c.esp + 0x54u);  // 004B708A mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 004B708E pop edi
    c.esi = Pop(c);  // 004B708F pop esi
    c.ebp = Pop(c);  // 004B7090 pop ebp
    W32(c.fs_base, c.ecx);  // 004B7091 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B7098 pop ebx
    c.esp = c.esp + 0x50u;  // 004B7099 add esp, 0x50
    return Ret(c);  // 004B709C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B3FD0) { decomp::BroLvl_tunisia_EngineSmokeTrail_WaitLoop_4B3FD0(ctx); }
DECOMP_FUNC(004BFAD0) { decomp::BroLvl_tunisia_CrossroadsDkramerGuys_WaitLoop_4BFAD0(ctx); }
DECOMP_FUNC(004BFE40) { decomp::BroLvl_tunisia_CrossroadsIntGoal_WaitTillLoop_4BFE40(ctx); }
DECOMP_FUNC(004C2E30) { decomp::BroLvl_tunisia_WaitTill_4C2E30(ctx); }
DECOMP_FUNC(004C4D70) { decomp::BroLvl_tunisia_Event8Truck2Death_Wait_4C4D70(ctx); }
DECOMP_FUNC(004C6200) { decomp::BroLvl_tunisia_Event2FriendlyStart_WaitTillLoop_4C6200(ctx); }
DECOMP_FUNC(004D0F09) { decomp::BroLvl_tunisia_WaitTillLoop_4D0F09(ctx); }
DECOMP_FUNC(004DC94D) { decomp::BroLvl_tunisia_WaitTillLoop_4DC94D(ctx); }
DECOMP_FUNC(004B6D20) { decomp::BroLvl_tunisia_EngineSmokeTrail_WaitLoop_4B6D20(ctx); }
