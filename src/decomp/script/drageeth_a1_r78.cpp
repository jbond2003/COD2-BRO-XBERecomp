// script / DRAGEETH mission section, agent 1 round 78: drageeth level script functions (one per code shape; the functions of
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

// BroLvl_drageeth_WaitLoop_78FC50 (0078FC50): the texts script_origin, flak_generic; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x922B20, 0x922268, 0x922230, 0x9222F0, 0x9221DC, 0x922540; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_drageeth_WaitLoop_78FC50(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0078FC50 push 0xFFFFFFFF
    Push(c, 0x369BD3u);  // 0078FC52 push 0x369BD3
    c.eax = R32(c.fs_base);  // 0078FC57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078FC5D push eax
    W32(c.fs_base, c.esp);  // 0078FC5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x80u;  // 0078FC65 sub esp, 0x80
    LoadSS(c, 0, R32(0x922EB8u));  // 0078FC6B movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 0078FC73 push ebx
    c.ebx = R32(c.esp + 0x94u);  // 0078FC74 mov ebx, [esp+0x94]
    Push(c, c.esi);  // 0078FC7B push esi
    Push(c, c.edi);  // 0078FC7C push edi
    Push(c, 0x485DE552u);  // 0078FC7D push 0x485DE552
    Push(c, c.ebx);  // 0078FC82 push ebx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0078FC83 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0078FC89 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0078FC8F movss [esp+0x30], xmm0
    c.esi = 0u;  // 0078FC95 xor esi, esi
    CallAt(c, R32(0x922188u), 0x0078FC9D);  // 0078FC97 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0078FC9D add esp, 0x08
    c.edi = c.edi | 0xFFFFFFFFu;  // 0078FCA0 or edi, 0xFFFFFFFF
loc_0078FCA3:
    c.eax = R32(0x9220D8u);  // 0078FCA3 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x860u);  // 0078FCA8 mov ecx, [eax+0x860]
    Push(c, c.ecx);  // 0078FCAE push ecx
    c.edx = c.esp + 0x6Cu;  // 0078FCAF lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0078FCB3 push edx
    CallAt(c, R32(0x922B20u), 0x0078FCBA);  // 0078FCB4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0078FCBA mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0078FCBC mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0078FCC0 mov edx, [eax+0x04]
    c.ecx = R32(0x9220D8u);  // 0078FCC3 mov ecx, [0x009220D8]
    W32(c.esp + 0x50u, c.edx);  // 0078FCC9 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0078FCCD mov eax, [eax+0x08]
    W32(c.esp + 0x54u, c.eax);  // 0078FCD0 mov [esp+0x54], eax
    c.edx = R32(c.ecx + 0x858u);  // 0078FCD4 mov edx, [ecx+0x858]
    Push(c, c.edx);  // 0078FCDA push edx
    c.eax = c.esp + 0x80u;  // 0078FCDB lea eax, [esp+0x80]
    Push(c, c.eax);  // 0078FCE2 push eax
    CallAt(c, R32(0x922B20u), 0x0078FCE9);  // 0078FCE3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0078FCE9 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0078FCEB mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0078FCEF mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 0078FCF2 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 0078FCF6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 0078FCF9 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0078FCFD push ecx
    c.edx = c.esp + 0x64u;  // 0078FCFE lea edx, [esp+0x64]
    Push(c, c.edx);  // 0078FD02 push edx
    W32(c.esp + 0x70u, c.eax);  // 0078FD03 mov [esp+0x70], eax
    CallAt(c, R32(0x922268u), 0x0078FD0D);  // 0078FD07 call [0x00922268]
    x87_push(c, double(F(0x83ECD4u)));  // 0078FD0D fld [0x0083ECD4]
    c.esp = c.esp + 0x18u;  // 0078FD13 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0078FD16 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0078FD18 fstp st0
    if (da > db) {  // 0078FD1A jbe 0x0078FD23
        c.eax = 0x1u;  // 0078FD1C mov eax, 0x01
        goto loc_0078FD25;  // 0078FD21 jmp 0x0078FD25
    }
    c.eax = 0u;  // 0078FD23 xor eax, eax
loc_0078FD25:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0078FD25 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0078FD30 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0078FD34 jnp 0x0078FE81
        Push(c, 0x44FA0000u);  // 0078FD3A push 0x44FA0000
        CallAt(c, R32(0x922230u), 0x0078FD45);  // 0078FD3F call [0x00922230]
        FstpF(c, c.esp + 0x18u);  // 0078FD45 fstp [esp+0x18]
        Push(c, 0x44FA0000u);  // 0078FD49 push 0x44FA0000
        CallAt(c, R32(0x922230u), 0x0078FD54);  // 0078FD4E call [0x00922230]
        FstpF(c, c.esp + 0x18u);  // 0078FD54 fstp [esp+0x18]
        Push(c, 0x44FA0000u);  // 0078FD58 push 0x44FA0000
        CallAt(c, R32(0x922230u), 0x0078FD63);  // 0078FD5D call [0x00922230]
        LoadSS(c, 1, R32(0x83EB9Cu));  // 0078FD63 movss xmm1, dword ptr [0x0083EB9C]
        { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0078FD6B fsubr [0x0083EB9C]
        c.xmm[0] = c.xmm[1];  // 0078FD71 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 0078FD74 subss xmm0, [esp+0x1C]
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0078FD7A movss [esp+0x68], xmm0
        c.eax = c.esp + 0x8Cu;  // 0078FD80 lea eax, [esp+0x8C]
        c.xmm[0] = c.xmm[1];  // 0078FD87 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 0078FD8A subss xmm0, [esp+0x20]
        Push(c, c.ebx);  // 0078FD90 push ebx
        FstpF(c, c.esp + 0x28u);  // 0078FD91 fstp [esp+0x28]
        Push(c, c.eax);  // 0078FD95 push eax
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0078FD96 movss [esp+0x74], xmm0
        CallAt(c, R32(0x922B20u), 0x0078FDA2);  // 0078FD9C call [0x00922B20]
        c.ecx = R32(c.eax);  // 0078FDA2 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0078FDA4 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0078FDA7 mov eax, [eax+0x08]
        W32(c.esp + 0x40u, c.ecx);  // 0078FDAA mov [esp+0x40], ecx
        LoadSS(c, 2, R32(c.esp + 0x40u));  // 0078FDAE movss xmm2, dword ptr [esp+0x40]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x70u));  // 0078FDB4 addss xmm2, [esp+0x70]
        W32(c.esp + 0x44u, c.edx);  // 0078FDBA mov [esp+0x44], edx
        LoadSS(c, 1, R32(c.esp + 0x44u));  // 0078FDBE movss xmm1, dword ptr [esp+0x44]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x74u));  // 0078FDC4 addss xmm1, [esp+0x74]
        W32(c.esp + 0x48u, c.eax);  // 0078FDCA mov [esp+0x48], eax
        LoadSS(c, 0, R32(c.esp + 0x48u));  // 0078FDCE movss xmm0, dword ptr [esp+0x48]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0078FDD4 addss xmm0, [esp+0x2C]
        W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0078FDDA movss [esp+0x4C], xmm2
        c.ecx = R32(c.esp + 0x4Cu);  // 0078FDE0 mov ecx, [esp+0x4C]
        c.esp = c.esp + 0x14u;  // 0078FDE4 add esp, 0x14
        W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0078FDE7 movss [esp+0x3C], xmm1
        c.edx = R32(c.esp + 0x3Cu);  // 0078FDED mov edx, [esp+0x3C]
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0078FDF1 movss [esp+0x40], xmm0
        c.eax = R32(c.esp + 0x40u);  // 0078FDF7 mov eax, [esp+0x40]
        W32(c.esp + 0x20u, c.ecx);  // 0078FDFB mov [esp+0x20], ecx
        Push(c, 0x83AB88u);  // 0078FDFF push 0x83AB88
        c.ecx = c.esp + 0x20u;  // 0078FE04 lea ecx, [esp+0x20]
        W32(c.esp + 0x28u, c.edx);  // 0078FE08 mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 0078FE0C mov [esp+0x2C], eax
        CallAt(c, 0x0011EB50, 0x0078FE15);  // 0078FE10 call 0x0011EB50
        Push(c, 0x0u);  // 0078FE15 push 0x00
        c.ecx = c.esp + 0x24u;  // 0078FE17 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0078FE1B push ecx
        Push(c, c.eax);  // 0078FE1C push eax
        W32(c.esp + 0xA0u, 0x0u);  // 0078FE1D mov dword ptr [esp+0xA0], 0x00
        CallAt(c, R32(0x9222F0u), 0x0078FE2E);  // 0078FE28 call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 0078FE2E add esp, 0x0C
        c.ecx = c.esp + 0x1Cu;  // 0078FE31 lea ecx, [esp+0x1C]
        c.esi = c.eax;  // 0078FE35 mov esi, eax
        W32(c.esp + 0x94u, c.edi);  // 0078FE37 mov [esp+0x94], edi
        CallAt(c, 0x0011D640, 0x0078FE43);  // 0078FE3E call 0x0011D640
        Push(c, 0x80A530u);  // 0078FE43 push 0x80A530
        c.ecx = c.esp + 0x10u;  // 0078FE48 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0078FE51);  // 0078FE4C call 0x0011EB50
        Push(c, 0x0u);  // 0078FE51 push 0x00
        Push(c, 0x0u);  // 0078FE53 push 0x00
        Push(c, 0x0u);  // 0078FE55 push 0x00
        c.edx = c.esp + 0x18u;  // 0078FE57 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0078FE5B push edx
        Push(c, c.esi);  // 0078FE5C push esi
        W32(c.esp + 0xA8u, 0x1u);  // 0078FE5D mov dword ptr [esp+0xA8], 0x01
        CallAt(c, R32(0x9221DCu), 0x0078FE6E);  // 0078FE68 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0078FE6E add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0078FE71 lea ecx, [esp+0x0C]
        W32(c.esp + 0x94u, c.edi);  // 0078FE75 mov [esp+0x94], edi
        CallAt(c, 0x0011D640, 0x0078FE81);  // 0078FE7C call 0x0011D640
    }
    Push(c, 0x3F000000u);  // 0078FE81 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x0078FE8C);  // 0078FE86 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0078FE8C fadd [0x0083EB24]
    FstpF(c, c.esp);  // 0078FE92 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0078FE9A);  // 0078FE95 call 0x0011E4F0
    Push(c, c.esi);  // 0078FE9A push esi
    CallAt(c, R32(0x922540u), 0x0078FEA1);  // 0078FE9B call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0078FEA1 add esp, 0x08
    goto loc_0078FCA3;  // 0078FEA4 jmp 0x0078FCA3
}

// BroLvl_drageeth_teeth_Event17Drones_WaitNotify_798DB0 (00798DB0): the texts Event17_drones_start, event15_drones, objective_17_complete; calls ScriptString_FromText, Scr_GetArgStrings, Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS, ScrWait_NotifyName, ScriptString_Copy, Scr_SetArgFlags, ScriptString_Release, Scr_Free; an SEH frame
void BroLvl_drageeth_teeth_Event17Drones_WaitNotify_798DB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00798DB0 push 0xFFFFFFFF
    Push(c, 0x36A665u);  // 00798DB2 push 0x36A665
    c.eax = R32(c.fs_base);  // 00798DB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00798DBD push eax
    W32(c.fs_base, c.esp);  // 00798DBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00798DC5 sub esp, 0x30
    Push(c, c.ebx);  // 00798DC8 push ebx
    c.ebx = 0u;  // 00798DC9 xor ebx, ebx
    Push(c, c.esi);  // 00798DCB push esi
    W32(c.esp + 0x2Cu, c.ebx);  // 00798DCC mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00798DD0 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00798DD4 mov [esp+0x34], ebx
    Push(c, 0x82289Cu);  // 00798DD8 push 0x82289C
    c.ecx = c.esp + 0x10u;  // 00798DDD lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00798DE1 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x00798DEA);  // 00798DE5 call 0x0011EB50
    Push(c, 0x822844u);  // 00798DEA push 0x822844
    c.ecx = c.esp + 0x14u;  // 00798DEF lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00798DF3 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x00798DFD);  // 00798DF8 call 0x0011EB50
    Push(c, c.ebx);  // 00798DFD push ebx
    c.ecx = c.esp + 0x30u;  // 00798DFE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00798E02 push ecx
    c.eax = 0xD786B4Cu;  // 00798E03 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00798E08 push eax
    c.edx = c.esp + 0x18u;  // 00798E09 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00798E0D push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00798E0E mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011F5D0, 0x00798E18);  // 00798E13 call 0x0011F5D0
    c.eax = R32(0x9220D8u);  // 00798E18 mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 00798E1D add esp, 0x10
    if (c.eax != c.ebx) {  // 00798E22 jz 0x00798E29
        c.ecx = c.eax + 0x4u;  // 00798E24 lea ecx, [eax+0x04]
        goto loc_00798E2B;  // 00798E27 jmp 0x00798E2B
    }
    c.ecx = 0u;  // 00798E29 xor ecx, ecx
loc_00798E2B:
    LoadSS(c, 0, R32(0x83EB64u));  // 00798E2B movss xmm0, dword ptr [0x0083EB64]
    c.eax = c.esp + 0xBu;  // 00798E33 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 00798E37 push eax
    c.edx = c.esp + 0x18u;  // 00798E38 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00798E3C push edx
    c.eax = c.esp + 0x20u;  // 00798E3D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00798E41 push eax
    c.edx = c.esp + 0x28u;  // 00798E42 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00798E46 push edx
    c.eax = c.esp + 0x30u;  // 00798E47 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00798E4B push eax
    c.edx = c.esp + 0x38u;  // 00798E4C lea edx, [esp+0x38]
    Push(c, c.edx);  // 00798E50 push edx
    c.eax = c.esp + 0x28u;  // 00798E51 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00798E55 push eax
    c.edx = c.esp + 0x48u;  // 00798E56 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00798E5A push edx
    Push(c, c.ecx);  // 00798E5B push ecx
    c.ecx = R32(c.ecx);  // 00798E5C mov ecx, [ecx]
    c.eax = c.esp;  // 00798E5E mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00798E60 mov [esp+0x4C], esp
    Push(c, 0x171F80u);  // 00798E64 push 0x171F80
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00798E69 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EC84u));  // 00798E6F movss xmm0, dword ptr [0x0083EC84]
    Push(c, c.ebx);  // 00798E77 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00798E78 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EF10u));  // 00798E7E movss xmm0, dword ptr [0x0083EF10]
    Push(c, c.ebx);  // 00798E86 push ebx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00798E87 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83ECD0u));  // 00798E8D movss xmm0, dword ptr [0x0083ECD0]
    Push(c, c.ebx);  // 00798E95 push ebx
    Push(c, c.ebx);  // 00798E96 push ebx
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 00798E97 mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00798E9B movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 00798EA1 mov [esp+0x5C], ebx
    W32(c.eax, c.ecx);  // 00798EA5 mov [eax], ecx
    CallAt(c, 0x0052DCA0, 0x00798EAC);  // 00798EA7 call 0x0052DCA0
    c.eax = R32(0x9220D8u);  // 00798EAC mov eax, [0x009220D8]
    c.esp = c.esp + 0x38u;  // 00798EB1 add esp, 0x38
    if (c.eax != c.ebx) {  // 00798EB6 jz 0x00798EBD
        c.ecx = c.eax + 0x4u;  // 00798EB8 lea ecx, [eax+0x04]
        goto loc_00798EBF;  // 00798EBB jmp 0x00798EBF
    }
    c.ecx = 0u;  // 00798EBD xor ecx, ecx
loc_00798EBF:
    c.edx = R32(c.ecx);  // 00798EBF mov edx, [ecx]
    Push(c, 0x8225DCu);  // 00798EC1 push 0x8225DC
    Push(c, c.ecx);  // 00798EC6 push ecx
    c.eax = c.esp;  // 00798EC7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00798EC9 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 00798ECD mov [eax], edx
    CallAt(c, 0x0011E750, 0x00798ED4);  // 00798ECF call 0x0011E750
    c.eax = R32(0x9220D8u);  // 00798ED4 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00798ED9 add esp, 0x08
    if (c.eax != c.ebx) {  // 00798EDE jz 0x00798EE5
        c.esi = c.eax + 0x4u;  // 00798EE0 lea esi, [eax+0x04]
        goto loc_00798EE7;  // 00798EE3 jmp 0x00798EE7
    }
    c.esi = 0u;  // 00798EE5 xor esi, esi
loc_00798EE7:
    Push(c, c.ecx);  // 00798EE7 push ecx
    c.eax = c.esp + 0x10u;  // 00798EE8 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 00798EEC mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00798EEE mov [esp+0x2C], esp
    Push(c, c.eax);  // 00798EF2 push eax
    CallAt(c, 0x0011D5E0, 0x00798EF8);  // 00798EF3 call 0x0011D5E0
    Push(c, c.ecx);  // 00798EF8 push ecx
    c.ecx = R32(c.esi);  // 00798EF9 mov ecx, [esi]
    c.eax = c.esp;  // 00798EFB mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00798EFD mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00798F01 mov [eax], ecx
    CallAt(c, 0x00135ED0, 0x00798F08);  // 00798F03 call 0x00135ED0
    c.esp = c.esp + 0x8u;  // 00798F08 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00798F0B lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00798F0F mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00798F19);  // 00798F14 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00798F19 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00798F1D mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x00798F26);  // 00798F21 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 00798F26 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00798F2C mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 00798F34 jz 0x00798F3F
        Push(c, c.eax);  // 00798F36 push eax
        CallAt(c, 0x002F5E10, 0x00798F3C);  // 00798F37 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00798F3C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 00798F3F mov ecx, [esp+0x38]
    c.esi = Pop(c);  // 00798F43 pop esi
    W32(c.fs_base, c.ecx);  // 00798F44 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00798F4B pop ebx
    c.esp = c.esp + 0x3Cu;  // 00798F4C add esp, 0x3C
    return Ret(c);  // 00798F4F ret
}

// BroLvl_drageeth_teeth_ObjectivesThrough16_Wait_7A6C00 (007A6C00): the texts objective_13_complete, objective_14_complete, objective_14a_complete, objective_15a_complete, objective_15_complete, objective_16_complete; calls Scr_HashName, Scr_Wait, Scr_AddThreadImport; the script interface's 0x9221A4
void BroLvl_drageeth_teeth_ObjectivesThrough16_Wait_7A6C00(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 007A6C00 push ecx
    c.eax = R32(0x9220D8u);  // 007A6C01 mov eax, [0x009220D8]
    ua = c.eax;
    Push(c, c.esi);  // 007A6C08 push esi
    if (ua != 0) {  // 007A6C09 jz 0x007A6C10
        c.esi = c.eax + 0x4u;  // 007A6C0B lea esi, [eax+0x04]
        goto loc_007A6C12;  // 007A6C0E jmp 0x007A6C12
    }
    c.esi = 0u;  // 007A6C10 xor esi, esi
loc_007A6C12:
    c.eax = c.esp + 0x4u;  // 007A6C12 lea eax, [esp+0x04]
    Push(c, 0x82281Cu);  // 007A6C16 push 0x82281C
    Push(c, c.eax);  // 007A6C1B push eax
    CallAt(c, 0x0011D890, 0x007A6C21);  // 007A6C1C call 0x0011D890
    c.ecx = R32(c.eax);  // 007A6C21 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A6C23 mov edx, [esi]
    Push(c, c.ecx);  // 007A6C25 push ecx
    Push(c, c.edx);  // 007A6C26 push edx
    CallAt(c, R32(0x9221A4u), 0x007A6C2D);  // 007A6C27 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A6C2D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A6C37);  // 007A6C32 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A6C37 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A6C3C add esp, 0x14
    if (c.eax != 0) {  // 007A6C41 jz 0x007A6C48
        c.esi = c.eax + 0x4u;  // 007A6C43 lea esi, [eax+0x04]
        goto loc_007A6C4A;  // 007A6C46 jmp 0x007A6C4A
    }
    c.esi = 0u;  // 007A6C48 xor esi, esi
loc_007A6C4A:
    c.eax = c.esp + 0x4u;  // 007A6C4A lea eax, [esp+0x04]
    Push(c, 0x823090u);  // 007A6C4E push 0x823090
    Push(c, c.eax);  // 007A6C53 push eax
    CallAt(c, 0x0011D890, 0x007A6C59);  // 007A6C54 call 0x0011D890
    c.ecx = R32(c.eax);  // 007A6C59 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A6C5B mov edx, [esi]
    Push(c, c.ecx);  // 007A6C5D push ecx
    Push(c, c.edx);  // 007A6C5E push edx
    CallAt(c, R32(0x9221A4u), 0x007A6C65);  // 007A6C5F call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A6C65 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A6C6F);  // 007A6C6A call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A6C6F mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A6C74 add esp, 0x14
    if (c.eax != 0) {  // 007A6C79 jz 0x007A6C80
        c.esi = c.eax + 0x4u;  // 007A6C7B lea esi, [eax+0x04]
        goto loc_007A6C82;  // 007A6C7E jmp 0x007A6C82
    }
    c.esi = 0u;  // 007A6C80 xor esi, esi
loc_007A6C82:
    c.eax = c.esp + 0x4u;  // 007A6C82 lea eax, [esp+0x04]
    Push(c, 0x823078u);  // 007A6C86 push 0x823078
    Push(c, c.eax);  // 007A6C8B push eax
    CallAt(c, 0x0011D890, 0x007A6C91);  // 007A6C8C call 0x0011D890
    c.ecx = R32(c.eax);  // 007A6C91 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A6C93 mov edx, [esi]
    Push(c, c.ecx);  // 007A6C95 push ecx
    Push(c, c.edx);  // 007A6C96 push edx
    CallAt(c, R32(0x9221A4u), 0x007A6C9D);  // 007A6C97 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A6C9D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A6CA7);  // 007A6CA2 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A6CA7 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A6CAC add esp, 0x14
    if (c.eax != 0) {  // 007A6CB1 jz 0x007A6CB8
        c.esi = c.eax + 0x4u;  // 007A6CB3 lea esi, [eax+0x04]
        goto loc_007A6CBA;  // 007A6CB6 jmp 0x007A6CBA
    }
    c.esi = 0u;  // 007A6CB8 xor esi, esi
loc_007A6CBA:
    c.eax = c.esp + 0x4u;  // 007A6CBA lea eax, [esp+0x04]
    Push(c, 0x822214u);  // 007A6CBE push 0x822214
    Push(c, c.eax);  // 007A6CC3 push eax
    CallAt(c, 0x0011D890, 0x007A6CC9);  // 007A6CC4 call 0x0011D890
    c.ecx = R32(c.eax);  // 007A6CC9 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A6CCB mov edx, [esi]
    Push(c, c.ecx);  // 007A6CCD push ecx
    Push(c, c.edx);  // 007A6CCE push edx
    CallAt(c, R32(0x9221A4u), 0x007A6CD5);  // 007A6CCF call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A6CD5 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A6CDF);  // 007A6CDA call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A6CDF mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A6CE4 add esp, 0x14
    if (c.eax != 0) {  // 007A6CE9 jz 0x007A6CF0
        c.esi = c.eax + 0x4u;  // 007A6CEB lea esi, [eax+0x04]
        goto loc_007A6CF2;  // 007A6CEE jmp 0x007A6CF2
    }
    c.esi = 0u;  // 007A6CF0 xor esi, esi
loc_007A6CF2:
    c.eax = c.esp + 0x4u;  // 007A6CF2 lea eax, [esp+0x04]
    Push(c, 0x82222Cu);  // 007A6CF6 push 0x82222C
    Push(c, c.eax);  // 007A6CFB push eax
    CallAt(c, 0x0011D890, 0x007A6D01);  // 007A6CFC call 0x0011D890
    c.ecx = R32(c.eax);  // 007A6D01 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A6D03 mov edx, [esi]
    Push(c, c.ecx);  // 007A6D05 push ecx
    Push(c, c.edx);  // 007A6D06 push edx
    CallAt(c, R32(0x9221A4u), 0x007A6D0D);  // 007A6D07 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A6D0D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A6D17);  // 007A6D12 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A6D17 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A6D1C add esp, 0x14
    if (c.eax != 0) {  // 007A6D21 jz 0x007A6D28
        c.esi = c.eax + 0x4u;  // 007A6D23 lea esi, [eax+0x04]
        goto loc_007A6D2A;  // 007A6D26 jmp 0x007A6D2A
    }
    c.esi = 0u;  // 007A6D28 xor esi, esi
loc_007A6D2A:
    c.eax = c.esp + 0x4u;  // 007A6D2A lea eax, [esp+0x04]
    Push(c, 0x8227F4u);  // 007A6D2E push 0x8227F4
    Push(c, c.eax);  // 007A6D33 push eax
    CallAt(c, 0x0011D890, 0x007A6D39);  // 007A6D34 call 0x0011D890
    c.ecx = R32(c.eax);  // 007A6D39 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A6D3B mov edx, [esi]
    Push(c, c.ecx);  // 007A6D3D push ecx
    Push(c, c.edx);  // 007A6D3E push edx
    CallAt(c, R32(0x9221A4u), 0x007A6D45);  // 007A6D3F call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 007A6D45 mov eax, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 007A6D4A add esp, 0x0C
    W32(c.eax + 0x944u, 0x1u);  // 007A6D4D mov dword ptr [eax+0x944], 0x01
    c.ecx = R32(0x9220D8u);  // 007A6D57 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x4u);  // 007A6D5D mov edx, [ecx+0x04]
    c.eax = c.esp;  // 007A6D60 mov eax, esp
    Push(c, 0x7A5A60u);  // 007A6D62 push 0x7A5A60
    Push(c, 0x0u);  // 007A6D67 push 0x00
    Push(c, 0x0u);  // 007A6D69 push 0x00
    Push(c, 0x0u);  // 007A6D6B push 0x00
    Push(c, 0x0u);  // 007A6D6D push 0x00
    W32(c.eax, c.edx);  // 007A6D6F mov [eax], edx
    CallAt(c, 0x0011A910, 0x007A6D76);  // 007A6D71 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007A6D76 add esp, 0x18
    c.esi = Pop(c);  // 007A6D79 pop esi
    c.ecx = Pop(c);  // 007A6D7A pop ecx
    return Ret(c);  // 007A6D7B ret
}

// BroLvl_drageeth_WaitTill_797A90 (00797A90): the texts fake_target; calls Scr_WaitTill, ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrField_7B6F1CB4_TUNISIA; the script interface's 0x922188; an SEH frame (the same code as BroLvl_tunisia_WaitTill_4BE880, 0x004BE880, of TUNISIA)
void BroLvl_drageeth_WaitTill_797A90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00797A90 push 0xFFFFFFFF
    Push(c, 0x36A4D4u);  // 00797A92 push 0x36A4D4
    c.eax = R32(c.fs_base);  // 00797A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00797A9D push eax
    W32(c.fs_base, c.esp);  // 00797A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00797AA5 sub esp, 0x0C
    Push(c, c.ebx);  // 00797AA8 push ebx
    Push(c, c.esi);  // 00797AA9 push esi
    Push(c, c.edi);  // 00797AAA push edi
    W32(c.esp + 0xCu, 0x0u);  // 00797AAB mov dword ptr [esp+0x0C], 0x00
    c.edi = R32(c.esp + 0x28u);  // 00797AB3 mov edi, [esp+0x28]
    Push(c, 0x2F9D0580u);  // 00797AB7 push 0x2F9D0580
    Push(c, c.edi);  // 00797ABC push edi
    CallAt(c, R32(0x922188u), 0x00797AC3);  // 00797ABD call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00797AC3 add esp, 0x08
    c.eax = 0x3D70A110u;  // 00797AC6 mov eax, 0x3D70A110
    Push(c, c.eax);  // 00797ACB push eax
    Push(c, c.ecx);  // 00797ACC push ecx
    c.eax = c.esp;  // 00797ACD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00797ACF mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00797AD3 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00797ADA);  // 00797AD5 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00797ADA add esp, 0x04
    c.eax = c.esp;  // 00797ADD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00797ADF mov [esp+0x2C], esp
    c.esi = c.esp + 0x2Cu;  // 00797AE3 lea esi, [esp+0x2C]
    W32(c.eax, c.edi);  // 00797AE7 mov [eax], edi
    CallAt(c, 0x00794F20, 0x00797AEE);  // 00797AE9 call 0x00794F20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00797AEE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00797AF0 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00797BFA;  // 00797AF5 jz 0x00797BFA
    c.eax = c.esp + 0x14u;  // 00797AFB lea eax, [esp+0x14]
    Push(c, c.eax);  // 00797AFF push eax
    Push(c, c.edi);  // 00797B00 push edi
    CallAt(c, 0x0011DB20, 0x00797B06);  // 00797B01 call 0x0011DB20
    c.esi = c.eax;  // 00797B06 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00797B08 add esp, 0x04
    if (c.esi == 0) {  // 00797B0D jnz 0x00797B14
        c.esi = 0x922E94u;  // 00797B0F mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 00797B14 push 0x2E267BEB
    c.ecx = c.esi;  // 00797B19 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00797B20);  // 00797B1B call 0x0011DB70
    if (c.eax == 0) {  // 00797B22 jnz 0x00797B31
        Push(c, c.eax);  // 00797B24 push eax
        Push(c, 0x2E267BEBu);  // 00797B25 push 0x2E267BEB
        c.ecx = c.esi;  // 00797B2A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00797B31);  // 00797B2C call 0x0011EA10
    }
    c.ecx = c.eax;  // 00797B31 mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x00797B38);  // 00797B33 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 00797B3B mov ebx, 0x01
    W32(c.esp + 0x20u, 0x0u);  // 00797B40 mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0xCu, c.ebx);  // 00797B48 mov [esp+0x0C], ebx
    if (ua != ub) {  // 00797B4C jz 0x00797B8F
        c.ecx = c.esp + 0x10u;  // 00797B4E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00797B52 push ecx
        Push(c, c.ecx);  // 00797B53 push ecx
        c.eax = c.esp;  // 00797B54 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00797B56 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 00797B5A mov [eax], edi
        CallAt(c, 0x00792820, 0x00797B61);  // 00797B5C call 0x00792820
        c.esp = c.esp + 0x4u;  // 00797B61 add esp, 0x04
        c.ecx = c.eax;  // 00797B64 mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x00797B6B);  // 00797B66 call 0x0011A0D0
        W32(c.esp + 0x20u, c.ebx);  // 00797B6B mov [esp+0x20], ebx
        Push(c, 0x7F7958u);  // 00797B6F push 0x7F7958
        c.ebx = 0x3u;  // 00797B74 mov ebx, 0x03
        Push(c, c.eax);  // 00797B79 push eax
        W32(c.esp + 0x14u, c.ebx);  // 00797B7A mov [esp+0x14], ebx
        CallAt(c, 0x0011D7C0, 0x00797B83);  // 00797B7E call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00797B83 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 00797B88 mov byte ptr [esp+0x28], 0x01
        if (ua == 0) goto loc_00797B94;  // 00797B8D jz 0x00797B94
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00797B8F mov byte ptr [esp+0x28], 0x00
loc_00797B94:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x20u, 0x0u);  // 00797B97 mov dword ptr [esp+0x20], 0x00
    if ((ua & ub) != 0) {  // 00797B9F jz 0x00797BB1
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00797BA1 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x10u;  // 00797BA4 lea ecx, [esp+0x10]
        W32(c.esp + 0xCu, c.ebx);  // 00797BA8 mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x00797BB1);  // 00797BAC call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00797BB4 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 00797BBC jz 0x00797BC7
        c.ecx = c.esp + 0x14u;  // 00797BBE lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x00797BC7);  // 00797BC2 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 00797BC7 mov al, byte ptr [esp+0x28]
    if ((c.eax & 0xFF) != 0) {  // 00797BCD jz 0x00797BE6
        c.eax = 0x36CA8C2Cu;  // 00797BCF mov eax, 0x36CA8C2C
        Push(c, c.eax);  // 00797BD4 push eax
        Push(c, c.ecx);  // 00797BD5 push ecx
        c.eax = c.esp;  // 00797BD6 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00797BD8 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 00797BDC mov [eax], edi
        CallAt(c, 0x0011E570, 0x00797BE3);  // 00797BDE call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00797BE3 add esp, 0x08
    }
    Push(c, c.ecx);  // 00797BE6 push ecx
    c.eax = c.esp;  // 00797BE7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00797BE9 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 00797BED mov [eax], edi
    CallAt(c, 0x007928F0, 0x00797BF4);  // 00797BEF call 0x007928F0
    c.esp = c.esp + 0x4u;  // 00797BF4 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 00797BF7 mov byte ptr [eax], 0x01
loc_00797BFA:
    c.ecx = R32(c.esp + 0x18u);  // 00797BFA mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00797BFE pop edi
    c.esi = Pop(c);  // 00797BFF pop esi
    W32(c.fs_base, c.ecx);  // 00797C00 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00797C07 pop ebx
    c.esp = c.esp + 0x18u;  // 00797C08 add esp, 0x18
    return Ret(c);  // 00797C0B ret
}

// BroLvl_drageeth_WaitTill_794140 (00794140): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_buchholz_WaitOnObject_761990, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922794, 0x92250C, 0x922540; an SEH frame (the same code as BroLvl_buchholz_WaitTill_764C30, 0x00764C30, of BUCHHOLZ)
void BroLvl_drageeth_WaitTill_794140(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00794140 push 0xFFFFFFFF
    Push(c, 0x36A089u);  // 00794142 push 0x36A089
    c.eax = R32(c.fs_base);  // 00794147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079414D push eax
    W32(c.fs_base, c.esp);  // 0079414E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00794155 sub esp, 0x44
    c.eax = R32(c.esp + 0x70u);  // 00794158 mov eax, [esp+0x70]
    c.eax = c.eax + 1u;  // 0079415C inc eax
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0079415D cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 00794161 mulss xmm0, [esp+0x6C]
    W32(c.esp, c.xmm[0].u[0]);  // 00794167 movss [esp], xmm0
    Push(c, c.esi);  // 0079416C push esi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0079416D cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 00794171 mulss xmm0, [esp+0x6C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00794177 movss [esp+0x08], xmm0
    Push(c, c.edi);  // 0079417D push edi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0079417E cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 00794182 mulss xmm0, [esp+0x6C]
    Push(c, 0x83AB88u);  // 00794188 push 0x83AB88
    c.ecx = c.esp + 0x7Cu;  // 0079418D lea ecx, [esp+0x7C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00794191 movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x0079419C);  // 00794197 call 0x0011EB50
    c.edi = R32(c.esp + 0x5Cu);  // 0079419C mov edi, [esp+0x5C]
    c.eax = c.esp + 0x34u;  // 007941A0 lea eax, [esp+0x34]
    Push(c, c.edi);  // 007941A4 push edi
    Push(c, c.eax);  // 007941A5 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 007941A6 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x922B20u), 0x007941B4);  // 007941AE call [0x00922B20]
    c.ecx = R32(c.eax);  // 007941B4 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 007941B6 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 007941BA mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 007941BD mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 007941C1 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 007941C4 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 007941C6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007941CA push ecx
    c.edx = c.esp + 0x88u;  // 007941CB lea edx, [esp+0x88]
    Push(c, c.edx);  // 007941D2 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 007941D3 mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x007941DD);  // 007941D7 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 007941DD add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 007941E0 lea ecx, [esp+0x78]
    c.esi = c.eax;  // 007941E4 mov esi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 007941E6 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007941F3);  // 007941EE call 0x0011D640
    Push(c, c.esi);  // 007941F3 push esi
    Push(c, c.edi);  // 007941F4 push edi
    CallAt(c, R32(0x9224FCu), 0x007941FB);  // 007941F5 call [0x009224FC]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 007941FB movss xmm0, dword ptr [esp+0x70]
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 00794201 movss xmm1, dword ptr [esp+0x6C]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 00794207 movss xmm2, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0079420D addss xmm0, [esp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 00794213 addss xmm1, [esp+0x14]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x68u));  // 00794219 addss xmm2, [esp+0x68]
    Push(c, 0x0u);  // 0079421F push 0x00
    Push(c, 0x0u);  // 00794221 push 0x00
    Push(c, 0x3F000000u);  // 00794223 push 0x3F000000
    c.eax = c.esp + 0x74u;  // 00794228 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0079422C push eax
    Push(c, c.esi);  // 0079422D push esi
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 0079422E movss [esp+0x7C], xmm2
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 00794234 movss [esp+0x80], xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0079423D movss [esp+0x84], xmm0
    CallAt(c, R32(0x922794u), 0x0079424C);  // 00794246 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 0079424C add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 0079424F mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00794254 push eax
    Push(c, c.ecx);  // 00794255 push ecx
    c.eax = c.esp;  // 00794256 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00794258 mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 0079425F mov [eax], esi
    CallAt(c, 0x0011E570, 0x00794266);  // 00794261 call 0x0011E570
    c.ecx = c.esp + 0x48u;  // 00794266 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 0079426A push esi
    Push(c, c.ecx);  // 0079426B push ecx
    CallAt(c, R32(0x922B20u), 0x00794272);  // 0079426C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00794272 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00794274 add esp, 0x04
    c.edx = c.esp;  // 00794277 mov edx, esp
    W32(c.edx, c.ecx);  // 00794279 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0079427B mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079427E mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00794281 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x34u;  // 00794284 lea ecx, [esp+0x34]
    W32(c.edx + 0x8u, c.eax);  // 00794288 mov [edx+0x08], eax
    Push(c, c.ecx);  // 0079428B push ecx
    CallAt(c, 0x00791320, 0x00794291);  // 0079428C call 0x00791320
    Push(c, 0x0u);  // 00794291 push 0x00
    Push(c, 0x0u);  // 00794293 push 0x00
    Push(c, 0x3F000000u);  // 00794295 push 0x3F000000
    c.edx = c.esp + 0x44u;  // 0079429A lea edx, [esp+0x44]
    Push(c, c.edx);  // 0079429E push edx
    Push(c, c.esi);  // 0079429F push esi
    CallAt(c, R32(0x922794u), 0x007942A6);  // 007942A0 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 007942A6 add esp, 0x24
    c.eax = 0x2A63B2D6u;  // 007942A9 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 007942AE push eax
    Push(c, c.ecx);  // 007942AF push ecx
    c.eax = c.esp;  // 007942B0 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 007942B2 mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 007942B9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007942C0);  // 007942BB call 0x0011E570
    Push(c, c.edi);  // 007942C0 push edi
    CallAt(c, R32(0x92250Cu), 0x007942C7);  // 007942C1 call [0x0092250C]
    Push(c, 0x3DCCCCCDu);  // 007942C7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x007942D1);  // 007942CC call 0x0011E4F0
    Push(c, c.esi);  // 007942D1 push esi
    CallAt(c, R32(0x922540u), 0x007942D8);  // 007942D2 call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 007942D8 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x14u;  // 007942DC add esp, 0x14
    c.edi = Pop(c);  // 007942DF pop edi
    W32(c.fs_base, c.ecx);  // 007942E0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007942E7 pop esi
    c.esp = c.esp + 0x50u;  // 007942E8 add esp, 0x50
    return Ret(c);  // 007942EB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0078FC50) { decomp::BroLvl_drageeth_WaitLoop_78FC50(ctx); }
DECOMP_FUNC(00798DB0) { decomp::BroLvl_drageeth_teeth_Event17Drones_WaitNotify_798DB0(ctx); }
DECOMP_FUNC(007A6C00) { decomp::BroLvl_drageeth_teeth_ObjectivesThrough16_Wait_7A6C00(ctx); }
DECOMP_FUNC(00797A90) { decomp::BroLvl_drageeth_WaitTill_797A90(ctx); }
DECOMP_FUNC(00794140) { decomp::BroLvl_drageeth_WaitTill_794140(ctx); }
