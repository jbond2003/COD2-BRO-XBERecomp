// script / DRAGEETH mission section, agent 2 round 31: drageeth level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_drageeth_ScrIface_Alloc_ScrIface_Jump9E8_7A2179 (007A2179): calls the script interface's ScrIface_Alloc, a tail jump to 0x7A1EF0, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, a tail jump to 0x7A1F61, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, a tail jump to 0x7A200A, DynArray_Reserve12_PROLOGUE, a tail jump to 0x7A203E, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's GScr_Delete, a tail jump to 0x7A1EB8, the script interface's Scr_CreateThread; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_ScrIface_Alloc_ScrIface_Jump9E8, 0x00645689, of PIANLUPO)
void BroLvl_drageeth_ScrIface_Alloc_ScrIface_Jump9E8_7A2179(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    goto loc_007A2179;
loc_007A1EB8:
    Push(c, 0xCu);  // 007A1EB8 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A1EC0);  // 007A1EBA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A1EC0 add esp, 0x04
    if (c.eax == 0) goto loc_007A24EF;  // 007A1EC5 jz 0x007A24EF
    W32(c.eax, 0x7F5BA0u);  // 007A1ECB mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x79FAE0u);  // 007A1ED1 mov dword ptr [eax+0x04], 0x79FAE0
    W32(c.eax + 0x8u, c.ebp);  // 007A1ED8 mov [eax+0x08], ebp
    goto loc_007A24F1;  // 007A1EDB jmp 0x007A24F1
loc_007A1EE0:
    c.ebx = R32(c.esp + 0x14u);  // 007A1EE0 mov ebx, [esp+0x14]
    goto loc_007A1EF0;  // 007A1EE4 jmp 0x007A1EF0
loc_007A1EF0:
    c.ebp = R32(c.esp + 0xF4u);  // 007A1EF0 mov ebp, [esp+0xF4]
    Push(c, c.ebp);  // 007A1EF7 push ebp
    CallAt(c, 0x0011DB20, 0x007A1EFD);  // 007A1EF8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1EFD add esp, 0x04
    if (c.eax == 0) {  // 007A1F02 jnz 0x007A1F09
        c.eax = 0x922E94u;  // 007A1F04 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1F09 push 0x1CD93
    c.ecx = c.eax;  // 007A1F0E mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1F15);  // 007A1F10 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A1F15 mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A1F18 push ebp
    CallAt(c, 0x0011DB20, 0x007A1F1E);  // 007A1F19 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1F1E add esp, 0x04
    if (c.eax == 0) {  // 007A1F23 jnz 0x007A1F2A
        c.eax = 0x922E94u;  // 007A1F25 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1F2A push 0x1CD93
    c.ecx = c.eax;  // 007A1F2F mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1F36);  // 007A1F31 call 0x00602A40
    c.edi = c.eax;  // 007A1F36 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007A1F38 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007A1F3B dec esi
    if (c.esi < c.eax) {  // 007A1F3E jnb 0x007A1F4A
        c.edx = R32(c.edi);  // 007A1F40 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 007A1F42 lea ecx, [esi+esi*2]
        c.esi = c.edx + c.ecx * 4;  // 007A1F45 lea esi, [edx+ecx*4]
        goto loc_007A1F61;  // 007A1F48 jmp 0x007A1F61
    }
    c.eax = c.esi + 0x4u;  // 007A1F4A lea eax, [esi+0x04]
    Push(c, c.eax);  // 007A1F4D push eax
    c.ecx = c.esi + 0x1u;  // 007A1F4E lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007A1F51 push ecx
    c.ecx = c.edi;  // 007A1F52 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A1F59);  // 007A1F54 call 0x0045CDE0
    c.eax = R32(c.edi);  // 007A1F59 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 007A1F5B lea edx, [esi+esi*2]
    c.esi = c.eax + c.edx * 4;  // 007A1F5E lea esi, [eax+edx*4]
loc_007A1F61:
    c.ecx = c.esp + 0xB4u;  // 007A1F61 lea ecx, [esp+0xB4]
    Push(c, c.ebx);  // 007A1F68 push ebx
    Push(c, c.ecx);  // 007A1F69 push ecx
    CallAt(c, R32(0x922B20u), 0x007A1F70);  // 007A1F6A call [0x00922B20]
    c.edx = R32(c.eax);  // 007A1F70 mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 007A1F72 mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 007A1F79 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 007A1F7C mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 007A1F83 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 007A1F86 lea eax, [esp+0x94]
    Push(c, c.esi);  // 007A1F8D push esi
    Push(c, c.eax);  // 007A1F8E push eax
    W32(c.esp + 0xA4u, c.edx);  // 007A1F8F mov [esp+0xA4], edx
    CallAt(c, R32(0x922268u), 0x007A1F9C);  // 007A1F96 call [0x00922268]
    FstpF(c, c.esp + 0x48u);  // 007A1F9C fstp [esp+0x48]
    Push(c, c.ebp);  // 007A1FA0 push ebp
    CallAt(c, 0x0011DB20, 0x007A1FA6);  // 007A1FA1 call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 007A1FA6 add esp, 0x14
    if (c.eax == 0) {  // 007A1FAB jnz 0x007A1FB2
        c.eax = 0x922E94u;  // 007A1FAD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1FB2 push 0x1CD93
    c.ecx = c.eax;  // 007A1FB7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1FBE);  // 007A1FB9 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A1FBE mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A1FC1 push ebp
    CallAt(c, 0x0011DB20, 0x007A1FC7);  // 007A1FC2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1FC7 add esp, 0x04
    if (c.eax == 0) {  // 007A1FCC jnz 0x007A1FD3
        c.eax = 0x922E94u;  // 007A1FCE mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1FD3 push 0x1CD93
    c.ecx = c.eax;  // 007A1FD8 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1FDF);  // 007A1FDA call 0x00602A40
    c.edi = c.eax;  // 007A1FDF mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007A1FE1 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007A1FE4 dec esi
    if (c.esi < c.eax) {  // 007A1FE7 jnb 0x007A1FF3
        c.edx = R32(c.edi);  // 007A1FE9 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 007A1FEB lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 007A1FEE lea eax, [edx+ecx*4]
        goto loc_007A200A;  // 007A1FF1 jmp 0x007A200A
    }
    c.eax = c.esi + 0x4u;  // 007A1FF3 lea eax, [esi+0x04]
    Push(c, c.eax);  // 007A1FF6 push eax
    c.ecx = c.esi + 0x1u;  // 007A1FF7 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007A1FFA push ecx
    c.ecx = c.edi;  // 007A1FFB mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A2002);  // 007A1FFD call 0x0045CDE0
    c.eax = R32(c.edi);  // 007A2002 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 007A2004 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 007A2007 lea eax, [eax+edx*4]
loc_007A200A:
    c.ecx = R32(c.eax);  // 007A200A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007A200C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007A200F mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 007A2012 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x38u);  // 007A2016 mov ecx, [esp+0x38]
    W32(c.esp + 0x10u, c.ecx);  // 007A201A mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 007A201E movss xmm0, dword ptr [esp+0x10]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x2Cu, c.edx);  // 007A202B mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 007A202F mov [esp+0x30], eax
    if (fa > fb) {  // 007A2033 jbe 0x007A203C
        c.eax = 0x1u;  // 007A2035 mov eax, 0x01
        goto loc_007A203E;  // 007A203A jmp 0x007A203E
    }
    c.eax = 0u;  // 007A203C xor eax, eax
loc_007A203E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007A203E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007A2049 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007A2324;  // 007A204D jnp 0x007A2324
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 007A2053 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 007A2059 mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 007A2061 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 007A2067 cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007A206D cvtsi2ss xmm0, eax
    if (ua == ub) {  // 007A2071 jnz 0x007A207B
        LoadSS(c, 0, R32(0x922EACu));  // 007A2073 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = c.esp + 0xCCu;  // 007A207B lea edx, [esp+0xCC]
    Push(c, c.ebx);  // 007A2082 push ebx
    Push(c, c.edx);  // 007A2083 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007A2084 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B20u), 0x007A2090);  // 007A208A call [0x00922B20]
    c.ecx = R32(c.eax);  // 007A2090 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007A2092 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007A2095 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 007A2098 mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 007A209C movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 007A20A2 subss xmm2, [esp+0x30]
    W32(c.esp + 0x68u, c.edx);  // 007A20A8 mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 007A20AC movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 007A20B2 subss xmm1, [esp+0x34]
    W32(c.esp + 0x6Cu, c.eax);  // 007A20B8 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 007A20BC movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 007A20C2 subss xmm0, [esp+0x38]
    c.ecx = c.esp + 0x88u;  // 007A20C8 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 007A20CF push ecx
    c.edx = c.esp + 0x58u;  // 007A20D0 lea edx, [esp+0x58]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 007A20D4 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 007A20DD movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 007A20E5 push edx
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 007A20E6 movss [esp+0x90], xmm2
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 007A20EF movss [esp+0x94], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007A20F8 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007A20FE movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 007A2104 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922284u), 0x007A2110);  // 007A210A call [0x00922284]
    c.eax = R32(c.esp + 0x5Cu);  // 007A2110 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 007A2114 mov ecx, [esp+0x60]
    LoadSS(c, 0, R32(0x922EB8u));  // 007A2118 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x64u);  // 007A2120 mov edx, [esp+0x64]
    W32(c.esp + 0x28u, c.eax);  // 007A2124 mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 007A2128 lea eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.ecx);  // 007A212C mov [esp+0x2C], ecx
    Push(c, c.eax);  // 007A2130 push eax
    c.ecx = c.esp + 0x54u;  // 007A2131 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 007A2135 push ecx
    W32(c.esp + 0x38u, c.edx);  // 007A2136 mov [esp+0x38], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007A213A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007A2140 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007A2146 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x007A2152);  // 007A214C call [0x00922290]
    c.edx = R32(c.esp + 0x58u);  // 007A2152 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 007A2156 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 007A215A mov ecx, [esp+0x60]
    W32(c.esp + 0x30u, c.edx);  // 007A215E mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x4Cu);  // 007A2162 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 007A2166 add esp, 0x18
    W32(c.esp + 0x1Cu, c.eax);  // 007A2169 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 007A216D mov [esp+0x20], ecx
    c.ebx = 0u;  // 007A2171 xor ebx, ebx
    W32(c.esp + 0x10u, c.edx);  // 007A2173 mov [esp+0x10], edx
    goto loc_007A2180;  // 007A2177 jmp 0x007A2180
loc_007A2179:
    c.esp = c.esp;  // 007A2179 lea esp, [esp]
loc_007A2180:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 007A2180 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 007A2186 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 007A218D jbe 0x007A2196
        c.eax = 0x1u;  // 007A218F mov eax, 0x01
        goto loc_007A2198;  // 007A2194 jmp 0x007A2198
    }
    c.eax = 0u;  // 007A2196 xor eax, eax
loc_007A2198:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007A2198 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007A21A3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007A2320;  // 007A21A7 jnp 0x007A2320
    Push(c, c.ebp);  // 007A21AD push ebp
    CallAt(c, 0x0011DB20, 0x007A21B3);  // 007A21AE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A21B3 add esp, 0x04
    if (c.eax == 0) {  // 007A21B8 jnz 0x007A21BF
        c.eax = 0x922E94u;  // 007A21BA mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A21BF push 0x1CD93
    c.ecx = c.eax;  // 007A21C4 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A21CB);  // 007A21C6 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A21CB mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A21CE push ebp
    CallAt(c, 0x0011DB20, 0x007A21D4);  // 007A21CF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A21D4 add esp, 0x04
    if (c.eax == 0) {  // 007A21D9 jnz 0x007A21E0
        c.eax = 0x922E94u;  // 007A21DB mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A21E0 push 0x1CD93
    c.ecx = c.eax;  // 007A21E5 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A21EC);  // 007A21E7 call 0x00602A40
    c.edi = c.eax;  // 007A21EC mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007A21EE mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007A21F1 dec esi
    if (c.esi < c.eax) {  // 007A21F4 jnb 0x007A2200
        c.ecx = R32(c.edi);  // 007A21F6 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 007A21F8 lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 007A21FB lea eax, [ecx+eax*4]
        goto loc_007A2217;  // 007A21FE jmp 0x007A2217
    }
    c.edx = c.esi + 0x4u;  // 007A2200 lea edx, [esi+0x04]
    Push(c, c.edx);  // 007A2203 push edx
    c.eax = c.esi + 0x1u;  // 007A2204 lea eax, [esi+0x01]
    Push(c, c.eax);  // 007A2207 push eax
    c.ecx = c.edi;  // 007A2208 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A220F);  // 007A220A call 0x0045CDE0
    c.edx = R32(c.edi);  // 007A220F mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 007A2211 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 007A2214 lea eax, [edx+ecx*4]
loc_007A2217:
    c.ecx = R32(c.eax);  // 007A2217 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007A2219 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007A221C mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 007A221F movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 007A2227 push ecx
    W32(c.esp + 0x34u, c.eax);  // 007A2228 mov [esp+0x34], eax
    c.eax = c.esp;  // 007A222C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 007A222E movss [eax], xmm0
    c.eax = R32(c.esp + 0x20u);  // 007A2232 mov eax, [esp+0x20]
    W32(c.esp + 0x2Cu, c.ecx);  // 007A2236 mov [esp+0x2C], ecx
    W32(c.esp + 0xB4u, c.esp);  // 007A223A mov [esp+0xB4], esp
    W32(c.esp + 0x30u, c.edx);  // 007A2241 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x1Cu);  // 007A2245 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 007A2249 sub esp, 0x0C
    c.ecx = c.esp;  // 007A224C mov ecx, esp
    W32(c.ecx, c.edx);  // 007A224E mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 007A2250 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 007A2254 mov [ecx+0x04], eax
    c.eax = c.esp + 0xD0u;  // 007A2257 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 007A225E push eax
    W32(c.ecx + 0x8u, c.edx);  // 007A225F mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x007A2267);  // 007A2262 call 0x00182090
    LoadSS(c, 0, R32(c.eax));  // 007A2267 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 007A226B addss xmm0, [esp+0x3C]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 007A2271 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 007A2277 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 007A227C addss xmm0, [esp+0x40]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 007A2282 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 007A228B movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 007A2290 addss xmm0, [esp+0x44]
    Push(c, c.ebp);  // 007A2296 push ebp
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 007A2297 movss [esp+0x88], xmm0
    CallAt(c, 0x0011DB20, 0x007A22A5);  // 007A22A0 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 007A22A5 add esp, 0x18
    if (c.eax == 0) {  // 007A22AA jnz 0x007A22B1
        c.eax = 0x922E94u;  // 007A22AC mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A22B1 push 0x1CD93
    c.ecx = c.eax;  // 007A22B6 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A22BD);  // 007A22B8 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A22BD mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A22C0 push ebp
    CallAt(c, 0x0011DB20, 0x007A22C6);  // 007A22C1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A22C6 add esp, 0x04
    if (c.eax == 0) {  // 007A22CB jnz 0x007A22D2
        c.eax = 0x922E94u;  // 007A22CD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A22D2 push 0x1CD93
    c.ecx = c.eax;  // 007A22D7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A22DE);  // 007A22D9 call 0x00602A40
    c.edi = c.eax;  // 007A22DE mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 007A22E3 jnb 0x007A22EF
        c.edx = R32(c.edi);  // 007A22E5 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 007A22E7 lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 007A22EA lea eax, [edx+ecx*4]
        goto loc_007A2306;  // 007A22ED jmp 0x007A2306
    }
    c.eax = c.esi + 0x4u;  // 007A22EF lea eax, [esi+0x04]
    Push(c, c.eax);  // 007A22F2 push eax
    c.ecx = c.esi + 0x1u;  // 007A22F3 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007A22F6 push ecx
    c.ecx = c.edi;  // 007A22F7 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A22FE);  // 007A22F9 call 0x0045CDE0
    c.eax = R32(c.edi);  // 007A22FE mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 007A2300 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 007A2303 lea eax, [eax+edx*4]
loc_007A2306:
    c.ecx = R32(c.esp + 0x68u);  // 007A2306 mov ecx, [esp+0x68]
    c.edx = R32(c.esp + 0x6Cu);  // 007A230A mov edx, [esp+0x6C]
    W32(c.eax, c.ecx);  // 007A230E mov [eax], ecx
    c.ecx = R32(c.esp + 0x70u);  // 007A2310 mov ecx, [esp+0x70]
    W32(c.eax + 0x4u, c.edx);  // 007A2314 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 007A2317 mov [eax+0x08], ecx
    c.ebx = c.ebx + 1u;  // 007A231A inc ebx
    goto loc_007A2180;  // 007A231B jmp 0x007A2180
loc_007A2320:
    c.ebx = R32(c.esp + 0x14u);  // 007A2320 mov ebx, [esp+0x14]
loc_007A2324:
    c.edx = c.esp + 0xD8u;  // 007A2324 lea edx, [esp+0xD8]
    Push(c, c.ebx);  // 007A232B push ebx
    Push(c, c.edx);  // 007A232C push edx
    CallAt(c, R32(0x922B20u), 0x007A2333);  // 007A232D call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 007A2333 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 007A2336 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 007A2339 mov ebx, [eax]
    Push(c, c.ebp);  // 007A233B push ebp
    W32(c.esp + 0x84u, c.ecx);  // 007A233C mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 007A2343 mov [esp+0x88], edx
    CallAt(c, 0x0011DB20, 0x007A234F);  // 007A234A call 0x0011DB20
    c.esi = c.eax;  // 007A234F mov esi, eax
    c.edi = 0u;  // 007A2351 xor edi, edi
    c.esp = c.esp + 0xCu;  // 007A2353 add esp, 0x0C
    if (c.esi == c.edi) {  // 007A2358 jnz 0x007A235F
        c.esi = 0x922E94u;  // 007A235A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A235F push 0x1CD93
    c.ecx = c.esi;  // 007A2364 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007A236B);  // 007A2366 call 0x0011DB70
    if (c.eax == c.edi) {  // 007A236D jnz 0x007A23B0
        W32(c.esp + 0xA4u, c.edi);  // 007A236F mov [esp+0xA4], edi
        W32(c.esp + 0xA8u, c.edi);  // 007A2376 mov [esp+0xA8], edi
        W32(c.esp + 0xACu, c.edi);  // 007A237D mov [esp+0xAC], edi
        c.eax = c.esp + 0xA4u;  // 007A2384 lea eax, [esp+0xA4]
        Push(c, c.eax);  // 007A238B push eax
        Push(c, 0x1CD93u);  // 007A238C push 0x1CD93
        c.ecx = c.esi;  // 007A2391 mov ecx, esi
        W32(c.esp + 0xF4u, 0x1u);  // 007A2393 mov dword ptr [esp+0xF4], 0x01
        CallAt(c, 0x006029C0, 0x007A23A3);  // 007A239E call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A23A3 mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.edi = c.edi;  // 007A23AE mov edi, edi
    }
    c.eax = R32(c.eax);  // 007A23B0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 007A23B2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 007A23B5 push ebp
    CallAt(c, 0x0011DB20, 0x007A23BB);  // 007A23B6 call 0x0011DB20
    c.esi = c.eax;  // 007A23BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 007A23BD add esp, 0x04
    if (c.esi == 0) {  // 007A23C2 jnz 0x007A23C9
        c.esi = 0x922E94u;  // 007A23C4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A23C9 push 0x1CD93
    c.ecx = c.esi;  // 007A23CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007A23D5);  // 007A23D0 call 0x0011DB70
    c.ecx = 0u;  // 007A23D5 xor ecx, ecx
    if (c.eax == c.ecx) {  // 007A23D9 jnz 0x007A2420
        W32(c.esp + 0x98u, c.ecx);  // 007A23DB mov [esp+0x98], ecx
        W32(c.esp + 0x9Cu, c.ecx);  // 007A23E2 mov [esp+0x9C], ecx
        W32(c.esp + 0xA0u, c.ecx);  // 007A23E9 mov [esp+0xA0], ecx
        c.ecx = c.esp + 0x98u;  // 007A23F0 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 007A23F7 push ecx
        Push(c, 0x1CD93u);  // 007A23F8 push 0x1CD93
        c.ecx = c.esi;  // 007A23FD mov ecx, esi
        W32(c.esp + 0xF4u, 0x2u);  // 007A23FF mov dword ptr [esp+0xF4], 0x02
        CallAt(c, 0x006029C0, 0x007A240F);  // 007A240A call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A240F mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.ecx = 0u;  // 007A241A xor ecx, ecx
        c.esp = c.esp;  // 007A241C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 007A2420 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 007A2425 jnb 0x007A2431
        c.eax = R32(c.esi);  // 007A2427 mov eax, [esi]
        c.edx = c.edi + c.edi * 2;  // 007A2429 lea edx, [edi+edi*2]
        c.eax = c.eax + c.edx * 4;  // 007A242C lea eax, [eax+edx*4]
        goto loc_007A244A;  // 007A242F jmp 0x007A244A
    }
    c.ecx = c.edi + 0x4u;  // 007A2431 lea ecx, [edi+0x04]
    Push(c, c.ecx);  // 007A2434 push ecx
    c.edx = c.edi + 0x1u;  // 007A2435 lea edx, [edi+0x01]
    Push(c, c.edx);  // 007A2438 push edx
    c.ecx = c.esi;  // 007A2439 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x007A2440);  // 007A243B call 0x0045CDE0
    c.ecx = R32(c.esi);  // 007A2440 mov ecx, [esi]
    c.eax = c.edi + c.edi * 2;  // 007A2442 lea eax, [edi+edi*2]
    c.eax = c.ecx + c.eax * 4;  // 007A2445 lea eax, [ecx+eax*4]
    c.ecx = 0u;  // 007A2448 xor ecx, ecx
loc_007A244A:
    c.edx = R32(c.esp + 0x78u);  // 007A244A mov edx, [esp+0x78]
    c.esi = R32(c.esp + 0x14u);  // 007A244E mov esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 007A2452 mov [eax], ebx
    W32(c.eax + 0x4u, c.edx);  // 007A2454 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x7Cu);  // 007A2457 mov edx, [esp+0x7C]
    W32(c.eax + 0x8u, c.edx);  // 007A245B mov [eax+0x08], edx
    c.eax = c.esp + 0x58u;  // 007A245E lea eax, [esp+0x58]
    W32(c.esp + 0x14u, c.ecx);  // 007A2462 mov [esp+0x14], ecx
    Push(c, c.eax);  // 007A2466 push eax
    c.ecx = c.esp + 0x14u;  // 007A2467 lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.esi);  // 007A246B mov [esp+0x14], esi
    CallAt(c, 0x00119E50, 0x007A2474);  // 007A246F call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x58u;  // 007A2477 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 007A247B setnz bl
    CallAt(c, 0x0011D640, 0x007A2483);  // 007A247E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 007A2485 jz 0x007A24CD
        c.ecx = c.esp + 0x3Cu;  // 007A2487 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 007A248B push ecx
        c.ecx = c.esp + 0x14u;  // 007A248C lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x007A2495);  // 007A2490 call 0x00119E50
        Push(c, 0x0u);  // 007A2495 push 0x00
        Push(c, 0x0u);  // 007A2497 push 0x00
        Push(c, 0x0u);  // 007A2499 push 0x00
        Push(c, 0xD786B4Cu);  // 007A249B push 0xD786B4C
        Push(c, c.eax);  // 007A24A0 push eax
        W32(c.esp + 0x100u, 0x3u);  // 007A24A1 mov dword ptr [esp+0x100], 0x03
        CallAt(c, R32(0x9221C4u), 0x007A24B2);  // 007A24AC call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 007A24B2 add esp, 0x14
        c.ecx = c.esp + 0x3Cu;  // 007A24B5 lea ecx, [esp+0x3C]
        W32(c.esp + 0x14u, c.eax);  // 007A24B9 mov [esp+0x14], eax
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A24BD mov dword ptr [esp+0xEC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x007A24CD);  // 007A24C8 call 0x0011D640
    }
    Push(c, c.esi);  // 007A24CD push esi
    CallAt(c, R32(0x922540u), 0x007A24D4);  // 007A24CE call [0x00922540]
    c.edx = R32(c.esp + 0x18u);  // 007A24D4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 007A24D8 push edx
    CallAt(c, R32(0x922214u), 0x007A24DF);  // 007A24D9 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 007A24DF add esp, 0x08
    if (c.eax != 0) goto loc_007A1EE0;  // 007A24E4 jnz 0x007A1EE0
    goto loc_007A1EB8;  // 007A24EA jmp 0x007A1EB8
loc_007A24EF:
    c.eax = 0u;  // 007A24EF xor eax, eax
loc_007A24F1:
    Push(c, 0x0u);  // 007A24F1 push 0x00
    Push(c, c.eax);  // 007A24F3 push eax
    Push(c, c.ebp);  // 007A24F4 push ebp
    Push(c, 0x0u);  // 007A24F5 push 0x00
    Push(c, 0x0u);  // 007A24F7 push 0x00
    Push(c, 0x0u);  // 007A24F9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A2501);  // 007A24FB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A2501 add esp, 0x18
    c.ecx = R32(c.esp + 0xE4u);  // 007A2504 mov ecx, [esp+0xE4]
    c.edi = Pop(c);  // 007A250B pop edi
    c.esi = Pop(c);  // 007A250C pop esi
    c.ebp = Pop(c);  // 007A250D pop ebp
    W32(c.fs_base, c.ecx);  // 007A250E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A2515 pop ebx
    c.esp = c.esp + 0xE0u;  // 007A2516 add esp, 0xE0
    return Ret(c);  // 007A251C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007A2179) { decomp::BroLvl_drageeth_ScrIface_Alloc_ScrIface_Jump9E8_7A2179(ctx); }
