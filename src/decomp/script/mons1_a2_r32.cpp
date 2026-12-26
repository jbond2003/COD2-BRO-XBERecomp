// script / MONS1 mission section, agent 2 round 32: mons1 level script functions that do not reach a script wait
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

// BroLvl_mons1_DynArray_Reserve12_PROLOGUE_Distance (006E68A0): calls DynArray_Reserve12_PROLOGUE (2 times), the script interface's Scr_Distance, DynArray_Reserve12_PROLOGUE (2 times), BroLvl_mons1_TraceSurfaceType, BroLvl_liberator_AssignVec3Array, DynArray_Reserve12_PROLOGUE (4 times), the script interface's Scr_Length, DynArray_Reserve12_PROLOGUE (2 times), the script interface's Scr_VectorNormalize, the script interface's Scr_Length, BroLvl_mons1_TraceSurfaceType, DynArray_Reserve12_PROLOGUE, the script interface's Scr_DistanceSquared, BroLvl_liberator_AssignVec3Array, DynArray_Reserve12_PROLOGUE, BroLvl_mons1_TraceSurfaceType, BroLvl_liberator_AssignVec3Array, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_DynArray_Reserve12_PROLOGUE_Distance(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006E68A0 push 0xFFFFFFFF
    Push(c, 0x360A15u);  // 006E68A2 push 0x360A15
    c.eax = R32(c.fs_base);  // 006E68A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E68AD push eax
    W32(c.fs_base, c.esp);  // 006E68AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xF0u;  // 006E68B5 sub esp, 0xF0
    Push(c, c.ebx);  // 006E68BB push ebx
    Push(c, c.ebp);  // 006E68BC push ebp
    Push(c, c.esi);  // 006E68BD push esi
    Push(c, c.edi);  // 006E68BE push edi
    c.edi = R32(c.esp + 0x11Cu);  // 006E68BF mov edi, [esp+0x11C]
    ua = c.edi; ub = 0x1u;
    W32(c.esp + 0x108u, 0x0u);  // 006E68C9 mov dword ptr [esp+0x108], 0x00
    if (ua <= ub) {  // 006E68D4 jnbe 0x006E68ED
        Push(c, 0x5u);  // 006E68D6 push 0x05
        Push(c, 0x2u);  // 006E68D8 push 0x02
        c.ecx = c.esp + 0x11Cu;  // 006E68DA lea ecx, [esp+0x11C]
        CallAt(c, 0x0045CDE0, 0x006E68E6);  // 006E68E1 call 0x0045CDE0
        c.edi = R32(c.esp + 0x11Cu);  // 006E68E6 mov edi, [esp+0x11C]
    }
    ua = c.edi;
    c.ebp = R32(c.esp + 0x114u);  // 006E68EF mov ebp, [esp+0x114]
    c.esi = c.ebp + 0xCu;  // 006E68F6 lea esi, [ebp+0x0C]
    if (int32_t(ua) == 0) {  // 006E68F9 jnbe 0x006E6919
        Push(c, 0x4u);  // 006E68FB push 0x04
        Push(c, 0x1u);  // 006E68FD push 0x01
        c.ecx = c.esp + 0x11Cu;  // 006E68FF lea ecx, [esp+0x11C]
        CallAt(c, 0x0045CDE0, 0x006E690B);  // 006E6906 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x114u);  // 006E690B mov ebp, [esp+0x114]
        c.edi = R32(c.esp + 0x11Cu);  // 006E6912 mov edi, [esp+0x11C]
    }
    Push(c, c.esi);  // 006E6919 push esi
    Push(c, c.ebp);  // 006E691A push ebp
    CallAt(c, R32(0x922268u), 0x006E6921);  // 006E691B call [0x00922268]
    c.esp = c.esp + 0x8u;  // 006E6921 add esp, 0x08
    ua = c.edi;
    FstpF(c, c.esp + 0xA0u);  // 006E6926 fstp [esp+0xA0]
    if (int32_t(ua) == 0) {  // 006E692D jnbe 0x006E694D
        Push(c, 0x4u);  // 006E692F push 0x04
        Push(c, 0x1u);  // 006E6931 push 0x01
        c.ecx = c.esp + 0x11Cu;  // 006E6933 lea ecx, [esp+0x11C]
        CallAt(c, 0x0045CDE0, 0x006E693F);  // 006E693A call 0x0045CDE0
        c.ebp = R32(c.esp + 0x114u);  // 006E693F mov ebp, [esp+0x114]
        c.edi = R32(c.esp + 0x11Cu);  // 006E6946 mov edi, [esp+0x11C]
    }
    ua = c.edi;
    LoadSS(c, 0, R32(0x922EB8u));  // 006E694F movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.ebp;  // 006E6957 mov eax, ebp
    c.ecx = R32(c.eax);  // 006E6959 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006E695B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E695E mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006E6961 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 006E6965 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 006E6969 mov [esp+0x34], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006E696D movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006E6973 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006E6979 movss [esp+0x4C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006E697F movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006E6985 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006E698B movss [esp+0x1C], xmm0
    if (int32_t(ua) == 0) {  // 006E6991 jnbe 0x006E69B1
        Push(c, 0x4u);  // 006E6993 push 0x04
        Push(c, 0x1u);  // 006E6995 push 0x01
        c.ecx = c.esp + 0x11Cu;  // 006E6997 lea ecx, [esp+0x11C]
        CallAt(c, 0x0045CDE0, 0x006E69A3);  // 006E699E call 0x0045CDE0
        c.ebp = R32(c.esp + 0x114u);  // 006E69A3 mov ebp, [esp+0x114]
        c.edi = R32(c.esp + 0x11Cu);  // 006E69AA mov edi, [esp+0x11C]
    }
    c.ecx = c.ebp;  // 006E69B1 mov ecx, ebp
    c.edx = R32(c.ecx);  // 006E69B3 mov edx, [ecx]
    W32(c.esp + 0x14u, c.edx);  // 006E69B5 mov [esp+0x14], edx
    c.eax = R32(c.ecx + 0x4u);  // 006E69B9 mov eax, [ecx+0x04]
    W32(c.esp + 0x18u, c.eax);  // 006E69BC mov [esp+0x18], eax
    c.ecx = R32(c.ecx + 0x8u);  // 006E69C0 mov ecx, [ecx+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 006E69C3 mov [esp+0x1C], ecx
    c.esp = c.esp - 0xCu;  // 006E69C7 sub esp, 0x0C
    c.edx = c.ebp;  // 006E69CA mov edx, ebp
    c.ecx = R32(c.edx);  // 006E69CC mov ecx, [edx]
    c.eax = c.esp;  // 006E69CE mov eax, esp
    W32(c.eax, c.ecx);  // 006E69D0 mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 006E69D2 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 006E69D5 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 006E69D8 mov [eax+0x04], ecx
    Push(c, c.ecx);  // 006E69DB push ecx
    c.ecx = R32(c.esp + 0x120u);  // 006E69DC mov ecx, [esp+0x120]
    W32(c.eax + 0x8u, c.edx);  // 006E69E3 mov [eax+0x08], edx
    c.eax = c.esp;  // 006E69E6 mov eax, esp
    c.edx = c.esp + 0xECu;  // 006E69E8 lea edx, [esp+0xEC]
    W32(c.esp + 0x60u, c.esp);  // 006E69EF mov [esp+0x60], esp
    Push(c, c.edx);  // 006E69F3 push edx
    W32(c.eax, c.ecx);  // 006E69F4 mov [eax], ecx
    CallAt(c, 0x006DAE00, 0x006E69FB);  // 006E69F6 call 0x006DAE00
    c.ecx = R32(c.eax);  // 006E69FB mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006E69FD mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E6A01 mov edx, [eax+0x04]
    c.esp = c.esp + 0x14u;  // 006E6A04 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006E6A07 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 006E6A0B mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 006E6A0F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006E6A12 push ecx
    c.ecx = R32(c.esp + 0x128u);  // 006E6A13 mov ecx, [esp+0x128]
    W32(c.esp + 0x20u, c.eax);  // 006E6A1A mov [esp+0x20], eax
    CallAt(c, 0x005B4CD0, 0x006E6A23);  // 006E6A1E call 0x005B4CD0
    c.eax = 0u;  // 006E6A23 xor eax, eax
    c.esi = 0x1u;  // 006E6A25 mov esi, 0x01
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 006E6A2C setnle al
    if (c.eax == 0) goto loc_006E7040;  // 006E6A31 jz 0x006E7040
    c.eax = R32(c.esp + 0x120u);  // 006E6A37 mov eax, [esp+0x120]
    LoadSS(c, 0, R32(0x83EB20u));  // 006E6A3E movss xmm0, dword ptr [0x0083EB20]
    c.edx = 0u;  // 006E6A46 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006E6A4A setnle dl
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006E6A4D cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 006E6A51 divss xmm0, xmm1
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 006E6A55 movss [esp+0xC0], xmm0
    W32(c.esp + 0x90u, c.edx);  // 006E6A5E mov [esp+0x90], edx
loc_006E6A65:
    c.eax = c.edi - 0x1u;  // 006E6A65 lea eax, [edi-0x01]
    if (c.esi != c.eax) goto loc_006E6B30;  // 006E6A6A jnz 0x006E6B30
    if (c.esi < c.edi) {  // 006E6A72 jnb 0x006E6A83
        c.ebx = c.esi + c.esi * 2;  // 006E6A74 lea ebx, [esi+esi*2]
        c.ebx = c.ebx << 2u;  // 006E6A77 shl ebx, 0x02
        c.ecx = c.ebx + c.ebp * 1;  // 006E6A7A lea ecx, [ebx+ebp*1]
        W32(c.esp + 0x10u, c.ecx);  // 006E6A7D mov [esp+0x10], ecx
        goto loc_006E6AAD;  // 006E6A81 jmp 0x006E6AAD
    }
    c.ecx = c.esi + 0x4u;  // 006E6A83 lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 006E6A86 push ecx
    c.edx = c.esi + 0x1u;  // 006E6A87 lea edx, [esi+0x01]
    Push(c, c.edx);  // 006E6A8A push edx
    c.ecx = c.esp + 0x11Cu;  // 006E6A8B lea ecx, [esp+0x11C]
    CallAt(c, 0x0045CDE0, 0x006E6A97);  // 006E6A92 call 0x0045CDE0
    c.ebp = R32(c.esp + 0x114u);  // 006E6A97 mov ebp, [esp+0x114]
    c.ebx = c.esi + c.esi * 2;  // 006E6A9E lea ebx, [esi+esi*2]
    c.ebx = c.ebx << 2u;  // 006E6AA1 shl ebx, 0x02
    c.eax = c.ebx + c.ebp * 1;  // 006E6AA4 lea eax, [ebx+ebp*1]
    W32(c.esp + 0x10u, c.eax);  // 006E6AA7 mov [esp+0x10], eax
    c.ecx = c.eax;  // 006E6AAB mov ecx, eax
loc_006E6AAD:
    c.eax = R32(c.esp + 0x11Cu);  // 006E6AAD mov eax, [esp+0x11C]
    c.edi = c.esi - 0x1u;  // 006E6AB4 lea edi, [esi-0x01]
    if (c.edi >= c.eax) {  // 006E6AB9 jb 0x006E6ADA
        c.eax = c.edi + 0x4u;  // 006E6ABB lea eax, [edi+0x04]
        Push(c, c.eax);  // 006E6ABE push eax
        c.ecx = c.edi + 0x1u;  // 006E6ABF lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 006E6AC2 push ecx
        c.ecx = c.esp + 0x11Cu;  // 006E6AC3 lea ecx, [esp+0x11C]
        CallAt(c, 0x0045CDE0, 0x006E6ACF);  // 006E6ACA call 0x0045CDE0
        c.ebp = R32(c.esp + 0x114u);  // 006E6ACF mov ebp, [esp+0x114]
        c.ecx = R32(c.esp + 0x10u);  // 006E6AD6 mov ecx, [esp+0x10]
    }
    c.edx = c.edi + c.edi * 2;  // 006E6ADA lea edx, [edi+edi*2]
    LoadSS(c, 0, R32(c.ebp + c.edx * 4 + 0x8u));  // 006E6ADD movss xmm0, dword ptr [ebp+edx*4+0x08]
    LoadSS(c, 1, R32(c.ebp + c.edx * 4 + 0x4u));  // 006E6AE3 movss xmm1, dword ptr [ebp+edx*4+0x04]
    LoadSS(c, 2, R32(c.ebp + c.edx * 4));  // 006E6AE9 movss xmm2, dword ptr [ebp+edx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 006E6AEF subss xmm0, [ecx+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x4u);  // 006E6AF4 subss xmm1, [ecx+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 006E6AF9 subss xmm2, [ecx]
    c.eax = c.ebp + c.edx * 4;  // 006E6AFD lea eax, [ebp+edx*4]
    W32(c.esp + 0x74u, c.xmm[2].u[0]);  // 006E6B01 movss [esp+0x74], xmm2
    c.eax = R32(c.esp + 0x74u);  // 006E6B07 mov eax, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 006E6B0B movss [esp+0x78], xmm1
    c.ecx = R32(c.esp + 0x78u);  // 006E6B11 mov ecx, [esp+0x78]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 006E6B15 movss [esp+0x7C], xmm0
    c.edx = R32(c.esp + 0x7Cu);  // 006E6B1B mov edx, [esp+0x7C]
    W32(c.esp + 0x54u, c.eax);  // 006E6B1F mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.ecx);  // 006E6B23 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 006E6B27 mov [esp+0x5C], edx
    goto loc_006E6BFD;  // 006E6B2B jmp 0x006E6BFD
loc_006E6B30:
    if (c.esi < c.edi) {  // 006E6B32 jnb 0x006E6B43
        c.ebx = c.esi + c.esi * 2;  // 006E6B34 lea ebx, [esi+esi*2]
        c.ebx = c.ebx << 2u;  // 006E6B37 shl ebx, 0x02
        c.ecx = c.ebx + c.ebp * 1;  // 006E6B3A lea ecx, [ebx+ebp*1]
        W32(c.esp + 0x10u, c.ecx);  // 006E6B3D mov [esp+0x10], ecx
        goto loc_006E6B6D;  // 006E6B41 jmp 0x006E6B6D
    }
    c.eax = c.esi + 0x4u;  // 006E6B43 lea eax, [esi+0x04]
    Push(c, c.eax);  // 006E6B46 push eax
    c.ecx = c.esi + 0x1u;  // 006E6B47 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 006E6B4A push ecx
    c.ecx = c.esp + 0x11Cu;  // 006E6B4B lea ecx, [esp+0x11C]
    CallAt(c, 0x0045CDE0, 0x006E6B57);  // 006E6B52 call 0x0045CDE0
    c.ebp = R32(c.esp + 0x114u);  // 006E6B57 mov ebp, [esp+0x114]
    c.ebx = c.esi + c.esi * 2;  // 006E6B5E lea ebx, [esi+esi*2]
    c.ebx = c.ebx << 2u;  // 006E6B61 shl ebx, 0x02
    c.edx = c.ebx + c.ebp * 1;  // 006E6B64 lea edx, [ebx+ebp*1]
    W32(c.esp + 0x10u, c.edx);  // 006E6B67 mov [esp+0x10], edx
    c.ecx = c.edx;  // 006E6B6B mov ecx, edx
loc_006E6B6D:
    c.eax = R32(c.esp + 0x11Cu);  // 006E6B6D mov eax, [esp+0x11C]
    c.edi = c.esi + 0x1u;  // 006E6B74 lea edi, [esi+0x01]
    if (c.edi >= c.eax) {  // 006E6B79 jb 0x006E6B9A
        c.ecx = c.edi + 0x4u;  // 006E6B7B lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 006E6B7E push ecx
        c.edx = c.edi + 0x1u;  // 006E6B7F lea edx, [edi+0x01]
        Push(c, c.edx);  // 006E6B82 push edx
        c.ecx = c.esp + 0x11Cu;  // 006E6B83 lea ecx, [esp+0x11C]
        CallAt(c, 0x0045CDE0, 0x006E6B8F);  // 006E6B8A call 0x0045CDE0
        c.ebp = R32(c.esp + 0x114u);  // 006E6B8F mov ebp, [esp+0x114]
        c.ecx = R32(c.esp + 0x10u);  // 006E6B96 mov ecx, [esp+0x10]
    }
    c.eax = c.edi + c.edi * 2;  // 006E6B9A lea eax, [edi+edi*2]
    LoadSS(c, 0, R32(c.ebp + c.eax * 4 + 0x8u));  // 006E6B9D movss xmm0, dword ptr [ebp+eax*4+0x08]
    LoadSS(c, 1, R32(c.ebp + c.eax * 4 + 0x4u));  // 006E6BA3 movss xmm1, dword ptr [ebp+eax*4+0x04]
    LoadSS(c, 2, R32(c.ebp + c.eax * 4));  // 006E6BA9 movss xmm2, dword ptr [ebp+eax*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 006E6BAF subss xmm0, [ecx+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x4u);  // 006E6BB4 subss xmm1, [ecx+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 006E6BB9 subss xmm2, [ecx]
    c.eax = c.ebp + c.eax * 4;  // 006E6BBD lea eax, [ebp+eax*4]
    W32(c.esp + 0x84u, c.xmm[2].u[0]);  // 006E6BC1 movss [esp+0x84], xmm2
    c.ecx = R32(c.esp + 0x84u);  // 006E6BCA mov ecx, [esp+0x84]
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 006E6BD1 movss [esp+0x88], xmm1
    c.edx = R32(c.esp + 0x88u);  // 006E6BDA mov edx, [esp+0x88]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 006E6BE1 movss [esp+0x8C], xmm0
    c.eax = R32(c.esp + 0x8Cu);  // 006E6BEA mov eax, [esp+0x8C]
    W32(c.esp + 0x54u, c.ecx);  // 006E6BF1 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 006E6BF5 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 006E6BF9 mov [esp+0x5C], eax
loc_006E6BFD:
    LoadSS(c, 2, R32(c.esp + 0xC0u));  // 006E6BFD movss xmm2, dword ptr [esp+0xC0]
    c.xmm[0] = c.xmm[2];  // 006E6C06 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x5Cu));  // 006E6C09 mulss xmm0, [esp+0x5C]
    c.xmm[1] = c.xmm[2];  // 006E6C0F movaps xmm1, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x54u));  // 006E6C12 mulss xmm2, [esp+0x54]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x58u));  // 006E6C18 mulss xmm1, [esp+0x58]
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 006E6C1E movss [esp+0x94], xmm2
    c.ecx = R32(c.esp + 0x94u);  // 006E6C27 mov ecx, [esp+0x94]
    W32(c.esp + 0x44u, c.ecx);  // 006E6C2E mov [esp+0x44], ecx
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 006E6C32 movss [esp+0x98], xmm1
    c.edx = R32(c.esp + 0x98u);  // 006E6C3B mov edx, [esp+0x98]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 006E6C42 movss [esp+0x9C], xmm0
    c.eax = R32(c.esp + 0x9Cu);  // 006E6C4B mov eax, [esp+0x9C]
    c.ecx = c.esp + 0x44u;  // 006E6C52 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006E6C56 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 006E6C57 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 006E6C5B mov [esp+0x50], eax
    CallAt(c, R32(0x922270u), 0x006E6C65);  // 006E6C5F call [0x00922270]
    c.ecx = R32(c.esp + 0x120u);  // 006E6C65 mov ecx, [esp+0x120]
    c.esp = c.esp + 0x4u;  // 006E6C6C add esp, 0x04
    ua = c.esi; ub = c.ecx;
    FstpF(c, c.esp + 0x6Cu);  // 006E6C71 fstp [esp+0x6C]
    if (ua >= ub) {  // 006E6C75 jb 0x006E6C99
        c.edx = c.esi + 0x4u;  // 006E6C77 lea edx, [esi+0x04]
        Push(c, c.edx);  // 006E6C7A push edx
        c.eax = c.esi + 0x1u;  // 006E6C7B lea eax, [esi+0x01]
        Push(c, c.eax);  // 006E6C7E push eax
        c.ecx = c.esp + 0x11Cu;  // 006E6C7F lea ecx, [esp+0x11C]
        CallAt(c, 0x0045CDE0, 0x006E6C8B);  // 006E6C86 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x114u);  // 006E6C8B mov ebp, [esp+0x114]
        c.ecx = R32(c.esp + 0x11Cu);  // 006E6C92 mov ecx, [esp+0x11C]
    }
    c.edx = R32(c.ebx + c.ebp * 1);  // 006E6C99 mov edx, [ebx+ebp*1]
    c.eax = c.ebx + c.ebp * 1;  // 006E6C9C lea eax, [ebx+ebp*1]
    W32(c.esp + 0x20u, c.edx);  // 006E6C9F mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 006E6CA3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E6CA6 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 006E6CA9 mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x90u);  // 006E6CAD mov eax, [esp+0x90]
    ua = c.eax;
    W32(c.esp + 0x24u, c.edx);  // 006E6CB6 mov [esp+0x24], edx
    W32(c.esp + 0x10u, 0x0u);  // 006E6CBA mov dword ptr [esp+0x10], 0x00
    if (ua == 0) goto loc_006E7029;  // 006E6CC2 jz 0x006E7029
    c.edx = R32(c.esp + 0x6Cu);  // 006E6CC8 mov edx, [esp+0x6C]
    LoadSS(c, 0, R32(0x83EB20u));  // 006E6CCC movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xA0u);  // 006E6CD4 divss xmm0, [esp+0xA0]
    W32(c.esp + 0x50u, c.edx);  // 006E6CDD mov [esp+0x50], edx
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 006E6CE1 movss [esp+0xB0], xmm0
    c.ebx = c.ebx;  // 006E6CEA lea ebx, [ebx]
loc_006E6CF0:
    c.eax = c.ecx - 0x1u;  // 006E6CF0 lea eax, [ecx-0x01]
    if (c.esi == c.eax) {  // 006E6CF5 jnz 0x006E6D25
        if (c.esi >= c.ecx) {  // 006E6CF9 jb 0x006E6D16
            c.ecx = c.esi + 0x4u;  // 006E6CFB lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 006E6CFE push ecx
            c.edx = c.esi + 0x1u;  // 006E6CFF lea edx, [esi+0x01]
            Push(c, c.edx);  // 006E6D02 push edx
            c.ecx = c.esp + 0x11Cu;  // 006E6D03 lea ecx, [esp+0x11C]
            CallAt(c, 0x0045CDE0, 0x006E6D0F);  // 006E6D0A call 0x0045CDE0
            c.ebp = R32(c.esp + 0x114u);  // 006E6D0F mov ebp, [esp+0x114]
        }
        c.ecx = R32(c.ebx + c.ebp * 1);  // 006E6D16 mov ecx, [ebx+ebp*1]
        c.edx = R32(c.ebx + c.ebp * 1 + 0x4u);  // 006E6D19 mov edx, [ebx+ebp*1+0x04]
        c.eax = c.ebx + c.ebp * 1;  // 006E6D1D lea eax, [ebx+ebp*1]
        c.eax = R32(c.eax + 0x8u);  // 006E6D20 mov eax, [eax+0x08]
        goto loc_006E6D79;  // 006E6D23 jmp 0x006E6D79
    }
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006E6D25 movss xmm0, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 006E6D2B movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 006E6D31 movss xmm2, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 006E6D37 addss xmm0, [esp+0x4C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 006E6D3D addss xmm1, [esp+0x48]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 006E6D43 addss xmm2, [esp+0x44]
    W32(c.esp + 0xA4u, c.xmm[2].u[0]);  // 006E6D49 movss [esp+0xA4], xmm2
    c.ecx = R32(c.esp + 0xA4u);  // 006E6D52 mov ecx, [esp+0xA4]
    W32(c.esp + 0xA8u, c.xmm[1].u[0]);  // 006E6D59 movss [esp+0xA8], xmm1
    c.edx = R32(c.esp + 0xA8u);  // 006E6D62 mov edx, [esp+0xA8]
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 006E6D69 movss [esp+0xAC], xmm0
    c.eax = R32(c.esp + 0xACu);  // 006E6D72 mov eax, [esp+0xAC]
loc_006E6D79:
    W32(c.esp + 0x20u, c.ecx);  // 006E6D79 mov [esp+0x20], ecx
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 006E6D7D movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x2Cu);  // 006E6D83 subss xmm2, [esp+0x2C]
    W32(c.esp + 0x24u, c.edx);  // 006E6D89 mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 006E6D8D movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 006E6D93 subss xmm1, [esp+0x30]
    W32(c.esp + 0x28u, c.eax);  // 006E6D99 mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006E6D9D movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 006E6DA3 subss xmm0, [esp+0x34]
    c.ecx = c.esp + 0xE8u;  // 006E6DA9 lea ecx, [esp+0xE8]
    Push(c, c.ecx);  // 006E6DB0 push ecx
    c.edx = c.esp + 0x64u;  // 006E6DB1 lea edx, [esp+0x64]
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 006E6DB5 movss [esp+0xD8], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 006E6DBE movss [esp+0xF4], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006E6DC7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006E6DCF push edx
    W32(c.esp + 0xE0u, c.xmm[1].u[0]);  // 006E6DD0 movss [esp+0xE0], xmm1
    W32(c.esp + 0xD8u, c.xmm[2].u[0]);  // 006E6DD9 movss [esp+0xD8], xmm2
    W32(c.esp + 0xF0u, c.xmm[2].u[0]);  // 006E6DE2 movss [esp+0xF0], xmm2
    W32(c.esp + 0xF4u, c.xmm[1].u[0]);  // 006E6DEB movss [esp+0xF4], xmm1
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006E6DF4 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006E6DFA movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 006E6E00 movss [esp+0x70], xmm0
    CallAt(c, R32(0x922280u), 0x006E6E0C);  // 006E6E06 call [0x00922280]
    c.eax = R32(c.esp + 0x68u);  // 006E6E0C mov eax, [esp+0x68]
    c.ecx = R32(c.esp + 0x6Cu);  // 006E6E10 mov ecx, [esp+0x6C]
    c.edx = R32(c.esp + 0x70u);  // 006E6E14 mov edx, [esp+0x70]
    LoadSS(c, 0, R32(c.esp + 0xDCu));  // 006E6E18 movss xmm0, dword ptr [esp+0xDC]
    LoadSS(c, 1, R32(c.esp + 0xE0u));  // 006E6E21 movss xmm1, dword ptr [esp+0xE0]
    LoadSS(c, 2, R32(c.esp + 0xD8u));  // 006E6E2A movss xmm2, dword ptr [esp+0xD8]
    W32(c.esp + 0x40u, c.eax);  // 006E6E33 mov [esp+0x40], eax
    c.eax = c.esp + 0xE4u;  // 006E6E37 lea eax, [esp+0xE4]
    Push(c, c.eax);  // 006E6E3E push eax
    W32(c.esp + 0x48u, c.ecx);  // 006E6E3F mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 006E6E43 mov [esp+0x4C], edx
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 006E6E47 movss [esp+0xE8], xmm2
    W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 006E6E50 movss [esp+0xEC], xmm1
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 006E6E59 movss [esp+0xF0], xmm0
    CallAt(c, R32(0x922270u), 0x006E6E68);  // 006E6E62 call [0x00922270]
    LoadSS(c, 0, R32(c.esp + 0xBCu));  // 006E6E68 movss xmm0, dword ptr [esp+0xBC]
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 006E6E71 movss xmm1, dword ptr [esp+0x4C]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 006E6E77 movss xmm2, dword ptr [esp+0x48]
    FstpF(c, c.esp + 0x7Cu);  // 006E6E7D fstp [esp+0x7C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x7Cu));  // 006E6E81 mulss xmm0, [esp+0x7C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x5Cu));  // 006E6E87 mulss xmm0, [esp+0x5C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 006E6E8D mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 006E6E91 mulss xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 006E6E95 mulss xmm0, [esp+0x44]
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 006E6E9B movss [esp+0xC0], xmm0
    c.ecx = R32(c.esp + 0xC0u);  // 006E6EA4 mov ecx, [esp+0xC0]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 006E6EAB movss xmm0, dword ptr [esp+0x40]
    W32(c.esp + 0xC4u, c.xmm[2].u[0]);  // 006E6EB1 movss [esp+0xC4], xmm2
    c.edx = R32(c.esp + 0xC4u);  // 006E6EBA mov edx, [esp+0xC4]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 006E6EC1 movss xmm2, dword ptr [esp+0x38]
    W32(c.esp + 0xC8u, c.xmm[1].u[0]);  // 006E6EC7 movss [esp+0xC8], xmm1
    c.eax = R32(c.esp + 0xC8u);  // 006E6ED0 mov eax, [esp+0xC8]
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006E6ED7 movss xmm1, dword ptr [esp+0x3C]
    W32(c.esp + 0x44u, c.ecx);  // 006E6EDD mov [esp+0x44], ecx
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 006E6EE1 addss xmm2, [esp+0x44]
    W32(c.esp + 0x48u, c.edx);  // 006E6EE7 mov [esp+0x48], edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 006E6EEB addss xmm1, [esp+0x48]
    W32(c.esp + 0x4Cu, c.eax);  // 006E6EF1 mov [esp+0x4C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 006E6EF5 addss xmm0, [esp+0x4C]
    W32(c.esp + 0xD0u, c.xmm[2].u[0]);  // 006E6EFB movss [esp+0xD0], xmm2
    c.eax = R32(c.esp + 0xD0u);  // 006E6F04 mov eax, [esp+0xD0]
    c.edi = c.esp;  // 006E6F0B mov edi, esp
    W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 006E6F0D movss [esp+0xD4], xmm1
    c.ecx = R32(c.esp + 0xD4u);  // 006E6F16 mov ecx, [esp+0xD4]
    W32(c.edi, c.eax);  // 006E6F1D mov [edi], eax
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 006E6F1F movss [esp+0xD8], xmm0
    c.edx = R32(c.esp + 0xD8u);  // 006E6F28 mov edx, [esp+0xD8]
    W32(c.edi + 0x4u, c.ecx);  // 006E6F2F mov [edi+0x04], ecx
    W32(c.esp + 0x38u, c.eax);  // 006E6F32 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 006E6F36 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 006E6F3A mov [esp+0x40], edx
    W32(c.esp + 0x20u, c.eax);  // 006E6F3E mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.ecx);  // 006E6F42 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 006E6F46 mov [esp+0x28], edx
    W32(c.edi + 0x8u, c.edx);  // 006E6F4A mov [edi+0x08], edx
    Push(c, c.ecx);  // 006E6F4D push ecx
    c.ecx = R32(c.esp + 0x120u);  // 006E6F4E mov ecx, [esp+0x120]
    c.eax = c.esp;  // 006E6F55 mov eax, esp
    c.edx = c.esp + 0x104u;  // 006E6F57 lea edx, [esp+0x104]
    W32(c.esp + 0x90u, c.esp);  // 006E6F5E mov [esp+0x90], esp
    Push(c, c.edx);  // 006E6F65 push edx
    W32(c.eax, c.ecx);  // 006E6F66 mov [eax], ecx
    CallAt(c, 0x006DAE00, 0x006E6F6D);  // 006E6F68 call 0x006DAE00
    c.ecx = R32(c.eax);  // 006E6F6D mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006E6F6F mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E6F73 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x138u);  // 006E6F76 mov ecx, [esp+0x138]
    W32(c.esp + 0x2Cu, c.edx);  // 006E6F7D mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006E6F81 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 006E6F84 mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x8u);  // 006E6F88 mov eax, [ecx+0x08]
    c.edi = c.eax - 0x1u;  // 006E6F8B lea edi, [eax-0x01]
    c.esp = c.esp + 0x14u;  // 006E6F8E add esp, 0x14
    if (c.edi < c.eax) {  // 006E6F93 jnb 0x006E6F9F
        c.eax = R32(c.ecx);  // 006E6F95 mov eax, [ecx]
        c.edx = c.edi + c.edi * 2;  // 006E6F97 lea edx, [edi+edi*2]
        c.eax = c.eax + c.edx * 4;  // 006E6F9A lea eax, [eax+edx*4]
        goto loc_006E6FBB;  // 006E6F9D jmp 0x006E6FBB
    }
    c.edx = c.edi + 0x4u;  // 006E6F9F lea edx, [edi+0x04]
    Push(c, c.edx);  // 006E6FA2 push edx
    c.eax = c.edi + 0x1u;  // 006E6FA3 lea eax, [edi+0x01]
    Push(c, c.eax);  // 006E6FA6 push eax
    CallAt(c, 0x0045CDE0, 0x006E6FAC);  // 006E6FA7 call 0x0045CDE0
    c.edx = R32(c.esp + 0x124u);  // 006E6FAC mov edx, [esp+0x124]
    c.eax = R32(c.edx);  // 006E6FB3 mov eax, [edx]
    c.ecx = c.edi + c.edi * 2;  // 006E6FB5 lea ecx, [edi+edi*2]
    c.eax = c.eax + c.ecx * 4;  // 006E6FB8 lea eax, [eax+ecx*4]
loc_006E6FBB:
    c.ecx = c.esp + 0x14u;  // 006E6FBB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006E6FBF push ecx
    Push(c, c.eax);  // 006E6FC0 push eax
    CallAt(c, R32(0x92226Cu), 0x006E6FC7);  // 006E6FC1 call [0x0092226C]
    x87_push(c, double(F(0x83ECF4u)));  // 006E6FC7 fld [0x0083ECF4]
    c.esp = c.esp + 0x8u;  // 006E6FCD add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006E6FD0 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006E6FD2 fstp st0
    if (da > db) {  // 006E6FD4 jbe 0x006E6FDD
        c.eax = 0x1u;  // 006E6FD6 mov eax, 0x01
        goto loc_006E6FDF;  // 006E6FDB jmp 0x006E6FDF
    }
    c.eax = 0u;  // 006E6FDD xor eax, eax
loc_006E6FDF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006E6FDF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006E6FEA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006E6FEE jp 0x006E7001
        c.ecx = R32(c.esp + 0x124u);  // 006E6FF0 mov ecx, [esp+0x124]
        c.edx = c.esp + 0x14u;  // 006E6FF7 lea edx, [esp+0x14]
        Push(c, c.edx);  // 006E6FFB push edx
        CallAt(c, 0x005B4CD0, 0x006E7001);  // 006E6FFC call 0x005B4CD0
    }
    c.eax = R32(c.esp + 0x10u);  // 006E7001 mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x120u);  // 006E7005 mov edx, [esp+0x120]
    c.eax = c.eax + 1u;  // 006E700C inc eax
    c.ecx = 0u;  // 006E700D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006E7011 setl cl
    W32(c.esp + 0x10u, c.eax);  // 006E7014 mov [esp+0x10], eax
    c.eax = c.ecx;  // 006E7018 mov eax, ecx
    ua = c.eax;
    c.ecx = R32(c.esp + 0x11Cu);  // 006E701C mov ecx, [esp+0x11C]
    if (ua != 0) goto loc_006E6CF0;  // 006E7023 jnz 0x006E6CF0
loc_006E7029:
    c.edi = R32(c.esp + 0x11Cu);  // 006E7029 mov edi, [esp+0x11C]
    c.esi = c.esi + 1u;  // 006E7030 inc esi
    c.eax = 0u;  // 006E7031 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006E7035 setl al
    if (c.eax != 0) goto loc_006E6A65;  // 006E703A jnz 0x006E6A65
loc_006E7040:
    c.esi = c.edi - 0x1u;  // 006E7040 lea esi, [edi-0x01]
    if (c.esi >= c.edi) {  // 006E7045 jb 0x006E7062
        c.eax = c.esi + 0x4u;  // 006E7047 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006E704A push eax
        c.ecx = c.esi + 0x1u;  // 006E704B lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006E704E push ecx
        c.ecx = c.esp + 0x11Cu;  // 006E704F lea ecx, [esp+0x11C]
        CallAt(c, 0x0045CDE0, 0x006E705B);  // 006E7056 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x114u);  // 006E705B mov ebp, [esp+0x114]
    }
    c.edx = c.esi + c.esi * 2;  // 006E7062 lea edx, [esi+esi*2]
    c.eax = c.ebp + c.edx * 4;  // 006E7065 lea eax, [ebp+edx*4]
    c.ecx = c.eax;  // 006E7069 mov ecx, eax
    c.edx = R32(c.ecx);  // 006E706B mov edx, [ecx]
    W32(c.esp + 0x14u, c.edx);  // 006E706D mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x4u);  // 006E7071 mov edx, [ecx+0x04]
    W32(c.esp + 0x18u, c.edx);  // 006E7074 mov [esp+0x18], edx
    c.ecx = R32(c.ecx + 0x8u);  // 006E7078 mov ecx, [ecx+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 006E707B mov [esp+0x1C], ecx
    c.ecx = R32(c.eax);  // 006E707F mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 006E7081 sub esp, 0x0C
    c.edx = c.esp;  // 006E7084 mov edx, esp
    W32(c.edx, c.ecx);  // 006E7086 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006E7088 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E708B mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006E708E mov [edx+0x04], ecx
    Push(c, c.ecx);  // 006E7091 push ecx
    c.ecx = R32(c.esp + 0x120u);  // 006E7092 mov ecx, [esp+0x120]
    W32(c.edx + 0x8u, c.eax);  // 006E7099 mov [edx+0x08], eax
    c.eax = c.esp;  // 006E709C mov eax, esp
    c.edx = c.esp + 0x104u;  // 006E709E lea edx, [esp+0x104]
    W32(c.esp + 0x90u, c.esp);  // 006E70A5 mov [esp+0x90], esp
    Push(c, c.edx);  // 006E70AC push edx
    W32(c.eax, c.ecx);  // 006E70AD mov [eax], ecx
    CallAt(c, 0x006DAE00, 0x006E70B4);  // 006E70AF call 0x006DAE00
    c.ecx = R32(c.eax);  // 006E70B4 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006E70B6 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E70BA mov edx, [eax+0x04]
    c.esp = c.esp + 0x14u;  // 006E70BD add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006E70C0 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 006E70C4 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 006E70C8 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006E70CB push ecx
    c.ecx = R32(c.esp + 0x128u);  // 006E70CC mov ecx, [esp+0x128]
    W32(c.esp + 0x20u, c.eax);  // 006E70D3 mov [esp+0x20], eax
    CallAt(c, 0x005B4CD0, 0x006E70DC);  // 006E70D7 call 0x005B4CD0
    ua = c.ebp;
    W32(c.esp + 0x108u, 0xFFFFFFFFu);  // 006E70DE mov dword ptr [esp+0x108], 0xFFFFFFFF
    if (ua != 0) {  // 006E70E9 jz 0x006E70F4
        Push(c, c.ebp);  // 006E70EB push ebp
        CallAt(c, 0x002F5E10, 0x006E70F1);  // 006E70EC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E70F1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x100u);  // 006E70F4 mov ecx, [esp+0x100]
    c.edi = Pop(c);  // 006E70FB pop edi
    c.esi = Pop(c);  // 006E70FC pop esi
    c.ebp = Pop(c);  // 006E70FD pop ebp
    W32(c.fs_base, c.ecx);  // 006E70FE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E7105 pop ebx
    c.esp = c.esp + 0xFCu;  // 006E7106 add esp, 0xFC
    return Ret(c);  // 006E710C ret
}

// BroLvl_mons1_Start_JeepCrashFlash (006FE240): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetHealth, the script interface's GScr_GetEntArray ("jeep1_driver"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_GetEntArray ("jeep1_gunner"), ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_SetTargetname ("haxor"), ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_SetAnimname ("ai_driver"), the script interface's GScr_GetTagOrigin ("tag_driver"), the script interface's GScr_GetTagAngles ("tag_driver"), the script interface's GScr_LinkToTagWithOffset ("tag_driver"), the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M"), the script interface's ScrEnt_SetAnimname ("passenger"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_GetTagOrigin ("tag_passenger"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_LinkToTagWithOffset ("tag_passenger"), the script interface's ScrEnt_SetTargetname ("jeep1_front_passenger"), the script interface's ScrEnt_SetAnimname ("ai_gunner"), the script interface's GScr_GetTagOrigin ("tag_passenger2"), the script interface's GScr_GetTagAngles ("tag_passenger2"), the script interface's GScr_LinkToTagWithOffset ("tag_passenger2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_mons1_JeepCrashFlash; in an SEH frame, its script strings released
void BroLvl_mons1_Start_JeepCrashFlash(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006FE240 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006FE246 push 0xFFFFFFFF
    Push(c, 0x362256u);  // 006FE248 push 0x362256
    Push(c, c.eax);  // 006FE24D push eax
    c.eax = R32(0x921FDCu);  // 006FE24E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006FE253 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006FE25A sub esp, 0x30
    Push(c, c.ebx);  // 006FE25D push ebx
    Push(c, c.ebp);  // 006FE25E push ebp
    Push(c, c.esi);  // 006FE25F push esi
    c.esi = R32(c.eax + 0xA3Cu);  // 006FE260 mov esi, [eax+0xA3C]
    Push(c, c.edi);  // 006FE266 push edi
    Push(c, 0xCu);  // 006FE267 push 0x0C
    CallAt(c, R32(0x922928u), 0x006FE26F);  // 006FE269 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FE26F add esp, 0x04
    if (c.eax != 0) {  // 006FE274 jz 0x006FE288
        W32(c.eax, 0x7F5BA0u);  // 006FE276 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D4220u);  // 006FE27C mov dword ptr [eax+0x04], 0x6D4220
        W32(c.eax + 0x8u, c.esi);  // 006FE283 mov [eax+0x08], esi
        goto loc_006FE28A;  // 006FE286 jmp 0x006FE28A
    }
    c.eax = 0u;  // 006FE288 xor eax, eax
loc_006FE28A:
    Push(c, 0x0u);  // 006FE28A push 0x00
    Push(c, c.eax);  // 006FE28C push eax
    Push(c, c.esi);  // 006FE28D push esi
    Push(c, 0x0u);  // 006FE28E push 0x00
    Push(c, 0x0u);  // 006FE290 push 0x00
    Push(c, 0x0u);  // 006FE292 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FE29A);  // 006FE294 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 006FE29A mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA3Cu);  // 006FE2A0 mov edx, [ecx+0xA3C]
    Push(c, 0x989680u);  // 006FE2A6 push 0x989680
    Push(c, c.edx);  // 006FE2AB push edx
    CallAt(c, R32(0x922B94u), 0x006FE2B2);  // 006FE2AC call [0x00922B94]
    c.esp = c.esp + 0x20u;  // 006FE2B2 add esp, 0x20
    Push(c, 0x81A9ECu);  // 006FE2B5 push 0x81A9EC
    c.ecx = c.esp + 0x14u;  // 006FE2BA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE2C3);  // 006FE2BE call 0x0011EB50
    Push(c, 0x0u);  // 006FE2C3 push 0x00
    Push(c, 0x0u);  // 006FE2C5 push 0x00
    Push(c, 0x0u);  // 006FE2C7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006FE2C9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006FE2CD push 0xD786B4C
    Push(c, c.eax);  // 006FE2D2 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 006FE2D3 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006FE2E1);  // 006FE2DB call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006FE2E1 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006FE2E4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006FE2E7 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE2EB mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE2F4);  // 006FE2EF call 0x0011D640
    Push(c, 0x83AB98u);  // 006FE2F4 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 006FE2F9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE302);  // 006FE2FD call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006FE302 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA3Cu);  // 006FE308 mov edx, [ecx+0xA3C]
    Push(c, c.edx);  // 006FE30E push edx
    c.eax = c.esp + 0x38u;  // 006FE30F lea eax, [esp+0x38]
    c.ebx = 0x1u;  // 006FE313 mov ebx, 0x01
    Push(c, c.eax);  // 006FE318 push eax
    W32(c.esp + 0x50u, c.ebx);  // 006FE319 mov [esp+0x50], ebx
    CallAt(c, R32(0x922B20u), 0x006FE323);  // 006FE31D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006FE323 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006FE325 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 006FE329 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 006FE32C mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 006FE330 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006FE333 push 0x00
    c.ecx = c.esp + 0x28u;  // 006FE335 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006FE339 push ecx
    c.edx = c.esp + 0x20u;  // 006FE33A lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FE33E push edx
    W32(c.esp + 0x38u, c.eax);  // 006FE33F mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x006FE349);  // 006FE343 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006FE349 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006FE34C lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE350 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE359);  // 006FE354 call 0x0011D640
    Push(c, 0x81A9C4u);  // 006FE359 push 0x81A9C4
    c.ecx = c.esp + 0x14u;  // 006FE35E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE367);  // 006FE362 call 0x0011EB50
    Push(c, 0x0u);  // 006FE367 push 0x00
    Push(c, 0x0u);  // 006FE369 push 0x00
    Push(c, 0x0u);  // 006FE36B push 0x00
    c.eax = c.esp + 0x1Cu;  // 006FE36D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006FE371 push 0xD786B4C
    Push(c, c.eax);  // 006FE376 push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 006FE377 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006FE385);  // 006FE37F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006FE385 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006FE388 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE38C mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE395);  // 006FE390 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006FE395 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 006FE39B mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 006FE3A1 push eax
    CallAt(c, 0x0011DB20, 0x006FE3A7);  // 006FE3A2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006FE3A7 add esp, 0x04
    if (c.eax == 0) {  // 006FE3AC jnz 0x006FE3B3
        c.eax = 0x922E94u;  // 006FE3AE mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006FE3B3 push 0x2D315AF3
    c.ecx = c.eax;  // 006FE3B8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006FE3BF);  // 006FE3BA call 0x0045CD50
    c.esi = c.eax;  // 006FE3BF mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006FE3C1 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006FE3C6 jnbe 0x006FE3D2
        Push(c, 0x4u);  // 006FE3C8 push 0x04
        Push(c, c.ebx);  // 006FE3CA push ebx
        c.ecx = c.esi;  // 006FE3CB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006FE3D2);  // 006FE3CD call 0x00015A90
    }
    c.edx = R32(0x921FDCu);  // 006FE3D2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006FE3D8 mov eax, [edx+0xA3C]
    c.esi = R32(c.esi);  // 006FE3DE mov esi, [esi]
    c.ebp = R32(c.esi);  // 006FE3E0 mov ebp, [esi]
    Push(c, c.eax);  // 006FE3E2 push eax
    CallAt(c, 0x0011DB20, 0x006FE3E8);  // 006FE3E3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006FE3E8 add esp, 0x04
    if (c.eax == 0) {  // 006FE3ED jnz 0x006FE3F4
        c.eax = 0x922E94u;  // 006FE3EF mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006FE3F4 push 0x2D315AF3
    c.ecx = c.eax;  // 006FE3F9 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006FE400);  // 006FE3FB call 0x0045CD50
    c.esi = c.eax;  // 006FE400 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 006FE405 jnbe 0x006FE412
        Push(c, 0x5u);  // 006FE407 push 0x05
        Push(c, 0x2u);  // 006FE409 push 0x02
        c.ecx = c.esi;  // 006FE40B mov ecx, esi
        CallAt(c, 0x00015A90, 0x006FE412);  // 006FE40D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006FE412 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 006FE414 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006FE417 add eax, 0x04
    Push(c, 0x81BE74u);  // 006FE41A push 0x81BE74
    c.ecx = c.esp + 0x14u;  // 006FE41F lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.esi);  // 006FE423 mov [esp+0x18], esi
    CallAt(c, 0x0011EB50, 0x006FE42C);  // 006FE427 call 0x0011EB50
    Push(c, c.ecx);  // 006FE42C push ecx
    c.eax = c.esp + 0x14u;  // 006FE42D lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006FE431 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FE433 mov [esp+0x1C], esp
    Push(c, c.eax);  // 006FE437 push eax
    W32(c.esp + 0x50u, 0x3u);  // 006FE438 mov dword ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D5E0, 0x006FE445);  // 006FE440 call 0x0011D5E0
    Push(c, c.esi);  // 006FE445 push esi
    CallAt(c, R32(0x922B54u), 0x006FE44C);  // 006FE446 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006FE44C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FE44F lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE453 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE45C);  // 006FE457 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006FE45C mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 006FE462 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 006FE468 push eax
    CallAt(c, 0x0011DB20, 0x006FE46E);  // 006FE469 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006FE46E add esp, 0x04
    if (c.eax == 0) {  // 006FE473 jnz 0x006FE47A
        c.eax = 0x922E94u;  // 006FE475 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006FE47A push 0x2D315AF3
    c.ecx = c.eax;  // 006FE47F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006FE486);  // 006FE481 call 0x0045CD50
    c.ebx = c.eax;  // 006FE486 mov ebx, eax
    if (R32(c.ebx + 0x8u) <= 0x2u) {  // 006FE48C jnbe 0x006FE499
        Push(c, 0x6u);  // 006FE48E push 0x06
        Push(c, 0x3u);  // 006FE490 push 0x03
        c.ecx = c.ebx;  // 006FE492 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006FE499);  // 006FE494 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 006FE499 mov eax, [ebx]
    c.ebx = R32(c.eax + 0x8u);  // 006FE49B mov ebx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006FE49E add eax, 0x08
    Push(c, 0x812E74u);  // 006FE4A1 push 0x812E74
    c.ecx = c.esp + 0x14u;  // 006FE4A6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE4AF);  // 006FE4AA call 0x0011EB50
    Push(c, c.ecx);  // 006FE4AF push ecx
    c.edx = c.esp + 0x14u;  // 006FE4B0 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006FE4B4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FE4B6 mov [esp+0x1C], esp
    Push(c, c.edx);  // 006FE4BA push edx
    W32(c.esp + 0x50u, 0x4u);  // 006FE4BB mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011D5E0, 0x006FE4C8);  // 006FE4C3 call 0x0011D5E0
    Push(c, c.ebp);  // 006FE4C8 push ebp
    CallAt(c, R32(0x922C44u), 0x006FE4CF);  // 006FE4C9 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FE4CF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FE4D2 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE4D6 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE4DF);  // 006FE4DA call 0x0011D640
    Push(c, 0x7F5C28u);  // 006FE4DF push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 006FE4E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE4ED);  // 006FE4E8 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006FE4ED mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 006FE4F2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0xA3Cu);  // 006FE4FA mov eax, [eax+0xA3C]
    c.ecx = c.esp + 0x10u;  // 006FE500 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FE504 push ecx
    c.edx = c.esp + 0x20u;  // 006FE505 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FE509 push edx
    Push(c, c.eax);  // 006FE50A push eax
    W32(c.esp + 0x54u, 0x5u);  // 006FE50B mov dword ptr [esp+0x54], 0x05
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006FE513 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006FE519 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FE51F movss [esp+0x30], xmm0
    CallAt(c, R32(0x92261Cu), 0x006FE52B);  // 006FE525 call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 006FE52B add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006FE52E lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE532 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE53B);  // 006FE536 call 0x0011D640
    Push(c, 0x7F5C28u);  // 006FE53B push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 006FE540 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE549);  // 006FE544 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006FE549 mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 006FE54E movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0xA3Cu);  // 006FE556 mov eax, [eax+0xA3C]
    c.ecx = c.esp + 0x10u;  // 006FE55C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FE560 push ecx
    c.edx = c.esp + 0x20u;  // 006FE561 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FE565 push edx
    Push(c, c.eax);  // 006FE566 push eax
    W32(c.esp + 0x54u, 0x6u);  // 006FE567 mov dword ptr [esp+0x54], 0x06
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006FE56F movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006FE575 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FE57B movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x006FE587);  // 006FE581 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 006FE587 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006FE58A lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE58E mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE597);  // 006FE592 call 0x0011D640
    Push(c, 0x7F5C28u);  // 006FE597 push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 006FE59C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE5A5);  // 006FE5A0 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FE5A5 xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 006FE5A8 mov eax, [0x00921FDC]
    Push(c, 0x0u);  // 006FE5AD push 0x00
    c.ecx = c.esp + 0x2Cu;  // 006FE5AF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006FE5B3 push ecx
    c.edx = c.esp + 0x3Cu;  // 006FE5B4 lea edx, [esp+0x3C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FE5B8 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FE5BE movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FE5C4 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FE5CA movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FE5D0 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006FE5D6 movss [esp+0x44], xmm0
    c.eax = R32(c.eax + 0xA3Cu);  // 006FE5DC mov eax, [eax+0xA3C]
    W32(c.esp + 0x50u, 0x7u);  // 006FE5E2 mov dword ptr [esp+0x50], 0x07
    Push(c, c.edx);  // 006FE5EA push edx
    c.ecx = c.esp + 0x1Cu;  // 006FE5EB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FE5EF push ecx
    Push(c, c.eax);  // 006FE5F0 push eax
    Push(c, c.ebp);  // 006FE5F1 push ebp
    CallAt(c, R32(0x9224F4u), 0x006FE5F8);  // 006FE5F2 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006FE5F8 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006FE5FB lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE5FF mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE608);  // 006FE603 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 006FE608 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 006FE60C mov ecx, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 006FE610 sub esp, 0x0C
    c.edx = c.esp;  // 006FE613 mov edx, esp
    W32(c.edx, c.eax);  // 006FE615 mov [edx], eax
    c.eax = R32(c.esp + 0x30u);  // 006FE617 mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.ecx);  // 006FE61B mov [edx+0x04], ecx
    Push(c, c.esi);  // 006FE61E push esi
    W32(c.edx + 0x8u, c.eax);  // 006FE61F mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006FE628);  // 006FE622 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 006FE628 add esp, 0x10
    Push(c, 0x81BE5Cu);  // 006FE62B push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 006FE630 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE639);  // 006FE634 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006FE639 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FE63D push ecx
    Push(c, c.esi);  // 006FE63E push esi
    W32(c.esp + 0x50u, 0x8u);  // 006FE63F mov dword ptr [esp+0x50], 0x08
    CallAt(c, R32(0x922674u), 0x006FE64D);  // 006FE647 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006FE64D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FE650 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE654 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE65D);  // 006FE658 call 0x0011D640
    Push(c, 0x7FB8B4u);  // 006FE65D push 0x7FB8B4
    c.ecx = c.esp + 0x14u;  // 006FE662 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE66B);  // 006FE666 call 0x0011EB50
    Push(c, c.ecx);  // 006FE66B push ecx
    c.edx = c.esp + 0x14u;  // 006FE66C lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006FE670 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FE672 mov [esp+0x1C], esp
    Push(c, c.edx);  // 006FE676 push edx
    W32(c.esp + 0x50u, 0x9u);  // 006FE677 mov dword ptr [esp+0x50], 0x09
    CallAt(c, 0x0011D5E0, 0x006FE684);  // 006FE67F call 0x0011D5E0
    Push(c, c.esi);  // 006FE684 push esi
    CallAt(c, R32(0x922C44u), 0x006FE68B);  // 006FE685 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FE68B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FE68E lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE692 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE69B);  // 006FE696 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 006FE69B lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FE69F push eax
    c.ecx = c.esp + 0x18u;  // 006FE6A0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x006FE6A9);  // 006FE6A4 call 0x0011A170
    Push(c, c.eax);  // 006FE6A9 push eax
    c.ecx = c.esp + 0x1Cu;  // 006FE6AA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FE6AE push ecx
    W32(c.esp + 0x50u, 0xAu);  // 006FE6AF mov dword ptr [esp+0x50], 0x0A
    CallAt(c, 0x0011D8B0, 0x006FE6BC);  // 006FE6B7 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 006FE6BC mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FE6C2 add esp, 0x08
    Push(c, c.eax);  // 006FE6C5 push eax
    c.ecx = c.ecx + 0x238u;  // 006FE6C6 add ecx, 0x238
    CallAt(c, 0x00461120, 0x006FE6D1);  // 006FE6CC call 0x00461120
    Push(c, c.eax);  // 006FE6D1 push eax
    Push(c, c.esi);  // 006FE6D2 push esi
    CallAt(c, R32(0x9225F0u), 0x006FE6D9);  // 006FE6D3 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006FE6D9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FE6DC lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE6E0 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE6E9);  // 006FE6E4 call 0x0011D640
    Push(c, 0x7F5C18u);  // 006FE6E9 push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 006FE6EE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE6F7);  // 006FE6F2 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006FE6F7 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x48u, 0xBu);  // 006FE6FF mov dword ptr [esp+0x48], 0x0B
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006FE707 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006FE70D movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006FE713 movss [esp+0x24], xmm0
    c.edx = R32(0x921FDCu);  // 006FE719 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006FE71F mov eax, [edx+0xA3C]
    c.ecx = c.esp + 0x10u;  // 006FE725 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FE729 push ecx
    c.edx = c.esp + 0x20u;  // 006FE72A lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FE72E push edx
    Push(c, c.eax);  // 006FE72F push eax
    CallAt(c, R32(0x92261Cu), 0x006FE736);  // 006FE730 call [0x0092261C]
    c.ecx = R32(c.esp + 0x28u);  // 006FE736 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 006FE73A mov edx, [esp+0x2C]
    c.eax = c.esp;  // 006FE73E mov eax, esp
    W32(c.eax, c.ecx);  // 006FE740 mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 006FE742 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 006FE746 mov [eax+0x04], edx
    Push(c, c.esi);  // 006FE749 push esi
    W32(c.eax + 0x8u, c.ecx);  // 006FE74A mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x006FE753);  // 006FE74D call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 006FE753 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006FE756 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE75A mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE763);  // 006FE75E call 0x0011D640
    Push(c, 0x7F5C18u);  // 006FE763 push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 006FE768 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE771);  // 006FE76C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FE771 xorps xmm0, xmm0
    c.edx = R32(0x921FDCu);  // 006FE774 mov edx, [0x00921FDC]
    Push(c, 0x0u);  // 006FE77A push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FE77C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FE782 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FE788 movss [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006FE78E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FE794 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FE79A movss [esp+0x34], xmm0
    c.eax = R32(c.edx + 0xA3Cu);  // 006FE7A0 mov eax, [edx+0xA3C]
    c.ecx = c.esp + 0x38u;  // 006FE7A6 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006FE7AA push ecx
    c.edx = c.esp + 0x30u;  // 006FE7AB lea edx, [esp+0x30]
    Push(c, c.edx);  // 006FE7AF push edx
    c.ecx = c.esp + 0x1Cu;  // 006FE7B0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FE7B4 push ecx
    Push(c, c.eax);  // 006FE7B5 push eax
    Push(c, c.esi);  // 006FE7B6 push esi
    W32(c.esp + 0x60u, 0xCu);  // 006FE7B7 mov dword ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x9224F4u), 0x006FE7C5);  // 006FE7BF call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006FE7C5 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006FE7C8 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE7CC mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE7D5);  // 006FE7D0 call 0x0011D640
    Push(c, 0x81BE44u);  // 006FE7D5 push 0x81BE44
    c.ecx = c.esp + 0x14u;  // 006FE7DA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE7E3);  // 006FE7DE call 0x0011EB50
    Push(c, c.ecx);  // 006FE7E3 push ecx
    c.edx = c.esp + 0x14u;  // 006FE7E4 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006FE7E8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FE7EA mov [esp+0x1C], esp
    Push(c, c.edx);  // 006FE7EE push edx
    W32(c.esp + 0x50u, 0xDu);  // 006FE7EF mov dword ptr [esp+0x50], 0x0D
    CallAt(c, 0x0011D5E0, 0x006FE7FC);  // 006FE7F7 call 0x0011D5E0
    Push(c, c.esi);  // 006FE7FC push esi
    CallAt(c, R32(0x922B54u), 0x006FE803);  // 006FE7FD call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006FE803 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FE806 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE80A mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE813);  // 006FE80E call 0x0011D640
    Push(c, 0x81BE38u);  // 006FE813 push 0x81BE38
    c.ecx = c.esp + 0x14u;  // 006FE818 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE821);  // 006FE81C call 0x0011EB50
    Push(c, c.ecx);  // 006FE821 push ecx
    c.eax = c.esp + 0x14u;  // 006FE822 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006FE826 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FE828 mov [esp+0x1C], esp
    Push(c, c.eax);  // 006FE82C push eax
    W32(c.esp + 0x50u, 0xEu);  // 006FE82D mov dword ptr [esp+0x50], 0x0E
    CallAt(c, 0x0011D5E0, 0x006FE83A);  // 006FE835 call 0x0011D5E0
    Push(c, c.ebx);  // 006FE83A push ebx
    CallAt(c, R32(0x922C44u), 0x006FE841);  // 006FE83B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FE841 add esp, 0x08
    W32(c.esp + 0x48u, c.edi);  // 006FE844 mov [esp+0x48], edi
    c.ecx = c.esp + 0x10u;  // 006FE848 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x006FE851);  // 006FE84C call 0x0011D640
    Push(c, 0x7F5C08u);  // 006FE851 push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 006FE856 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE85F);  // 006FE85A call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006FE85F mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 006FE865 mov eax, [ecx+0xA3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 006FE86B movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 006FE873 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FE877 push edx
    c.ecx = c.esp + 0x38u;  // 006FE878 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006FE87C push ecx
    Push(c, c.eax);  // 006FE87D push eax
    W32(c.esp + 0x54u, 0xFu);  // 006FE87E mov dword ptr [esp+0x54], 0x0F
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FE886 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006FE88C movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006FE892 movss [esp+0x48], xmm0
    CallAt(c, R32(0x92261Cu), 0x006FE89E);  // 006FE898 call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 006FE89E add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006FE8A1 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE8A5 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE8AE);  // 006FE8A9 call 0x0011D640
    Push(c, 0x7F5C08u);  // 006FE8AE push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 006FE8B3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE8BC);  // 006FE8B7 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006FE8BC mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006FE8C2 mov eax, [edx+0xA3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 006FE8C8 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 006FE8D0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FE8D4 push ecx
    c.edx = c.esp + 0x38u;  // 006FE8D5 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006FE8D9 push edx
    Push(c, c.eax);  // 006FE8DA push eax
    W32(c.esp + 0x54u, 0x10u);  // 006FE8DB mov dword ptr [esp+0x54], 0x10
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FE8E3 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006FE8E9 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006FE8EF movss [esp+0x48], xmm0
    CallAt(c, R32(0x922620u), 0x006FE8FB);  // 006FE8F5 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 006FE8FB add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006FE8FE lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE902 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE90B);  // 006FE906 call 0x0011D640
    Push(c, 0x7F5C08u);  // 006FE90B push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 006FE910 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FE919);  // 006FE914 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FE919 xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 006FE91C mov eax, [0x00921FDC]
    Push(c, 0x0u);  // 006FE921 push 0x00
    c.ecx = c.esp + 0x38u;  // 006FE923 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006FE927 push ecx
    c.edx = c.esp + 0x30u;  // 006FE928 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006FE92C push edx
    c.ecx = c.esp + 0x1Cu;  // 006FE92D lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FE931 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006FE937 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006FE93D movss [esp+0x48], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FE943 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FE949 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FE94F movss [esp+0x3C], xmm0
    c.eax = R32(c.eax + 0xA3Cu);  // 006FE955 mov eax, [eax+0xA3C]
    Push(c, c.ecx);  // 006FE95B push ecx
    Push(c, c.eax);  // 006FE95C push eax
    Push(c, c.ebx);  // 006FE95D push ebx
    W32(c.esp + 0x60u, 0x11u);  // 006FE95E mov dword ptr [esp+0x60], 0x11
    CallAt(c, R32(0x9224F4u), 0x006FE96C);  // 006FE966 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006FE96C add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006FE96F lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 006FE973 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006FE97C);  // 006FE977 call 0x0011D640
    Push(c, 0xCu);  // 006FE97C push 0x0C
    CallAt(c, R32(0x922928u), 0x006FE984);  // 006FE97E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FE984 add esp, 0x04
    if (c.eax != 0) {  // 006FE989 jz 0x006FE99D
        W32(c.eax, 0x7F5BA0u);  // 006FE98B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EB7B0u);  // 006FE991 mov dword ptr [eax+0x04], 0x6EB7B0
        W32(c.eax + 0x8u, c.ebx);  // 006FE998 mov [eax+0x08], ebx
        goto loc_006FE99F;  // 006FE99B jmp 0x006FE99F
    }
    c.eax = 0u;  // 006FE99D xor eax, eax
loc_006FE99F:
    Push(c, 0x0u);  // 006FE99F push 0x00
    Push(c, c.eax);  // 006FE9A1 push eax
    Push(c, c.ebx);  // 006FE9A2 push ebx
    Push(c, 0x0u);  // 006FE9A3 push 0x00
    Push(c, 0x0u);  // 006FE9A5 push 0x00
    Push(c, 0x0u);  // 006FE9A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FE9AF);  // 006FE9A9 call [0x0092216C]
    c.ecx = R32(c.esp + 0x58u);  // 006FE9AF mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 006FE9B3 add esp, 0x18
    c.edi = Pop(c);  // 006FE9B6 pop edi
    c.esi = Pop(c);  // 006FE9B7 pop esi
    c.ebp = Pop(c);  // 006FE9B8 pop ebp
    W32(c.fs_base, c.ecx);  // 006FE9B9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FE9C0 pop ebx
    c.esp = c.esp + 0x3Cu;  // 006FE9C1 add esp, 0x3C
    return Ret(c);  // 006FE9C4 ret
}

// BroLvl_mons1_GetFunctionByHash (00700930): looks a script function up by its name hash ([esp+4], a tree of compares): writes its four handler words (function and wrapper pointers or 0) through the out pointers [esp+8]..[esp+0x14] that are not null; an unknown hash writes nothing
void BroLvl_mons1_GetFunctionByHash(X86Context& c) {
    bool zf = false;  // the zero flag of the compares that the shared jz/jnz below read
    c.eax = R32(c.esp + 0x4u);  // 00700930 mov eax, [esp+0x04]
    if (c.eax > 0x8109A0A9u) goto loc_0070198D;  // 00700939 jnbe 0x0070198D
    if (c.eax == 0x8109A0A9u) goto loc_00700B9A;  // 0070093F jz 0x00700B9A
    if (c.eax > 0x34314719u) goto loc_0070127E;  // 0070094A jnbe 0x0070127E
    if (c.eax == 0x34314719u) goto loc_00700D41;  // 00700950 jz 0x00700D41
    if (c.eax > 0x185DADCAu) goto loc_00700F3F;  // 0070095B jnbe 0x00700F3F
    if (c.eax == 0x185DADCAu) goto loc_00700D41;  // 00700961 jz 0x00700D41
    if (c.eax > 0x95A5675u) goto loc_00700CF0;  // 0070096C jnbe 0x00700CF0
    if (c.eax == 0x95A5675u) goto loc_0070130B;  // 00700972 jz 0x0070130B
    if (c.eax > 0x5374CC6u) goto loc_00700C0C;  // 0070097D jnbe 0x00700C0C
    if (c.eax == 0x5374CC6u) goto loc_00700BD3;  // 00700983 jz 0x00700BD3
    if (c.eax > 0x382B25u) goto loc_00700A9E;  // 0070098E jnbe 0x00700A9E
    if (c.eax == 0x382B25u) goto loc_00700B9A;  // 00700994 jz 0x00700B9A
    if (c.eax > 0x325B53u) goto loc_00700A01;  // 0070099F jnbe 0x00700A01
    if (c.eax == 0x325B53u) goto loc_007009C4;  // 007009A1 jz 0x007009C4
    if (c.eax == 0x1B227u) goto loc_007017AF;  // 007009A8 jz 0x007017AF
    if (c.eax == 0x1CD93u) goto loc_00701443;  // 007009B3 jz 0x00701443
    zf = c.eax == 0x30B1C2u;  // 007009B9 cmp eax, 0x30B1C2
loc_007009BE:
    if (!zf) goto loc_00700BD2;  // 007009BE jnz 0x00700BD2
loc_007009C4:
    c.eax = R32(c.esp + 0x8u);  // 007009C4 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007009CA jz 0x007009D2
        W32(c.eax, 0x0u);  // 007009CC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007009D2 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007009D8 jz 0x007009E0
        W32(c.eax, 0x45CFD0u);  // 007009DA mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 007009E0 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007009E6 jz 0x007009EE
        W32(c.eax, 0x0u);  // 007009E8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007009EE mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 007009F4 jz 0x00700BD2
    W32(c.eax, 0x45E330u);  // 007009FA mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00700A00 ret
loc_00700A01:
    if (c.eax == 0x32BC4Bu) goto loc_00700A61;  // 00700A06 jz 0x00700A61
    if (c.eax == 0x339844u) goto loc_00700D41;  // 00700A0D jz 0x00700D41
    zf = c.eax == 0x33B192u;  // 00700A13 cmp eax, 0x33B192
loc_00700A18:
    if (!zf) goto loc_00700BD2;  // 00700A18 jnz 0x00700BD2
loc_00700A1E:
    c.eax = R32(c.esp + 0x8u);  // 00700A1E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700A24 jz 0x00700A2C
        W32(c.eax, 0x11EFC0u);  // 00700A26 mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 00700A2C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700A32 jz 0x00700A3A
        W32(c.eax, 0x458E70u);  // 00700A34 mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 00700A3A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700A40 jz 0x00700A48
        W32(c.eax, 0x11DAC0u);  // 00700A42 mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 00700A48 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700A4E jz 0x00700BD2
    W32(c.eax, 0x45BC10u);  // 00700A54 mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 00700A5A ret
loc_00700A5B:
    if (!zf) goto loc_00700BD2;  // 00700A5B jnz 0x00700BD2
loc_00700A61:
    c.eax = R32(c.esp + 0x8u);  // 00700A61 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700A67 jz 0x00700A6F
        W32(c.eax, 0x0u);  // 00700A69 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00700A6F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700A75 jz 0x00700A7D
        W32(c.eax, 0x458F30u);  // 00700A77 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00700A7D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700A83 jz 0x00700A8B
        W32(c.eax, 0x0u);  // 00700A85 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00700A8B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700A91 jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 00700A97 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00700A9D ret
loc_00700A9E:
    if (c.eax > 0x26E8E55u) goto loc_00700B85;  // 00700AA3 jnbe 0x00700B85
    if (c.eax == 0x26E8E55u) goto loc_00700B9A;  // 00700AA9 jz 0x00700B9A
    if (c.eax == 0x38B194u) goto loc_00700B4C;  // 00700AB4 jz 0x00700B4C
    if (c.eax == 0x398AE8u) goto loc_00700B09;  // 00700ABF jz 0x00700B09
    zf = c.eax == 0x1757A0Eu;  // 00700AC1 cmp eax, 0x1757A0E
loc_00700AC6:
    if (!zf) goto loc_00700BD2;  // 00700AC6 jnz 0x00700BD2
loc_00700ACC:
    c.eax = R32(c.esp + 0x8u);  // 00700ACC mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700AD2 jz 0x00700ADA
        W32(c.eax, 0x11DA40u);  // 00700AD4 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 00700ADA mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700AE0 jz 0x00700AE8
        W32(c.eax, 0x458ED0u);  // 00700AE2 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 00700AE8 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700AEE jz 0x00700AF6
        W32(c.eax, 0x11DA90u);  // 00700AF0 mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 00700AF6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700AFC jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 00700B02 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00700B08 ret
loc_00700B09:
    c.eax = R32(c.esp + 0x8u);  // 00700B09 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700B0F jz 0x00700B17
        W32(c.eax, 0x0u);  // 00700B11 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00700B17 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700B1D jz 0x00700B25
        W32(c.eax, 0x458F30u);  // 00700B1F mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00700B25 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700B2B jz 0x00700B33
        W32(c.eax, 0x0u);  // 00700B2D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00700B33 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700B39 jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 00700B3F mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00700B45 ret
loc_00700B46:
    if (!zf) goto loc_00700BD2;  // 00700B46 jnz 0x00700BD2
loc_00700B4C:
    c.eax = R32(c.esp + 0x8u);  // 00700B4C mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700B52 jz 0x00700B5A
        W32(c.eax, 0x0u);  // 00700B54 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00700B5A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700B60 jz 0x00700B68
        W32(c.eax, 0x458F30u);  // 00700B62 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00700B68 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700B6E jz 0x00700B76
        W32(c.eax, 0x0u);  // 00700B70 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00700B76 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700B7C jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 00700B7E mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00700B84 ret
loc_00700B85:
    if (c.eax == 0x2D62A20u) goto loc_00700B9A;  // 00700B8A jz 0x00700B9A
    if (c.eax == 0x2F1DFC6u) goto loc_00700B9A;  // 00700B91 jz 0x00700B9A
    zf = c.eax == 0x3375C37u;  // 00700B93 cmp eax, 0x3375C37
loc_00700B98:
    if (!zf) goto loc_00700BD2;  // 00700B98 jnz 0x00700BD2
loc_00700B9A:
    c.eax = R32(c.esp + 0x8u);  // 00700B9A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700BA0 jz 0x00700BA8
        W32(c.eax, 0x11DA60u);  // 00700BA2 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 00700BA8 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700BAE jz 0x00700BB6
        W32(c.eax, 0x458F30u);  // 00700BB0 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00700BB6 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700BBC jz 0x00700BC4
        W32(c.eax, 0x11DA70u);  // 00700BBE mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 00700BC4 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700BCA jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 00700BCC mov dword ptr [eax], 0x458EC0
loc_00700BD2:
    return Ret(c);  // 00700BD2 ret
loc_00700BD3:
    c.eax = R32(c.esp + 0x8u);  // 00700BD3 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700BD9 jz 0x00700BE1
        W32(c.eax, 0x0u);  // 00700BDB mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00700BE1 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700BE7 jz 0x00700BEF
        W32(c.eax, 0x458F30u);  // 00700BE9 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00700BEF mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700BF5 jz 0x00700BFD
        W32(c.eax, 0x0u);  // 00700BF7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00700BFD mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700C03 jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 00700C05 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00700C0B ret
loc_00700C0C:
    if (c.eax <= 0x62BEA65u) {  // 00700C11 jnbe 0x00700CA3
        if (c.eax == 0x62BEA65u) goto loc_00700A1E;  // 00700C17 jz 0x00700A1E
        if (c.eax <= 0x5A82FEDu) {  // 00700C22 jnbe 0x00700C83
            if (c.eax == 0x5A82FEDu) goto loc_00700B9A;  // 00700C24 jz 0x00700B9A
            if (c.eax != 0x53FE992u) {  // 00700C2F jz 0x00700C46
                if (c.eax == 0x57BFB2Fu) goto loc_00700D41;  // 00700C36 jz 0x00700D41
                zf = c.eax == 0x5903940u;  // 00700C3C cmp eax, 0x5903940
                goto loc_00700B98;  // 00700C41 jmp 0x00700B98
            }
            c.eax = R32(c.esp + 0x8u);  // 00700C46 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00700C4C jz 0x00700C54
                W32(c.eax, 0x0u);  // 00700C4E mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00700C54 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00700C5A jz 0x00700C62
                W32(c.eax, 0x45E600u);  // 00700C5C mov dword ptr [eax], 0x45E600
            }
            c.eax = R32(c.esp + 0x10u);  // 00700C62 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00700C68 jz 0x00700C70
                W32(c.eax, 0x0u);  // 00700C6A mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00700C70 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00700BD2;  // 00700C76 jz 0x00700BD2
            W32(c.eax, 0x45E660u);  // 00700C7C mov dword ptr [eax], 0x45E660
            return Ret(c);  // 00700C82 ret
        }
        if (c.eax == 0x5C4CEB7u) goto loc_007009C4;  // 00700C88 jz 0x007009C4
        if (c.eax == 0x5D2529Au) goto loc_00700A1E;  // 00700C93 jz 0x00700A1E
        zf = c.eax == 0x605894Eu;  // 00700C99 cmp eax, 0x605894E
        goto loc_007009BE;  // 00700C9E jmp 0x007009BE
    }
    if (c.eax <= 0x718B2C3u) {  // 00700CA8 jnbe 0x00700CD0
        if (c.eax == 0x718B2C3u) goto loc_00700D41;  // 00700CAA jz 0x00700D41
        if (c.eax == 0x6F63273u) goto loc_00700B9A;  // 00700CB5 jz 0x00700B9A
        if (c.eax == 0x70009E5u) goto loc_00700ACC;  // 00700CC0 jz 0x00700ACC
        zf = c.eax == 0x70B8A34u;  // 00700CC6 cmp eax, 0x70B8A34
        goto loc_00700B98;  // 00700CCB jmp 0x00700B98
    }
    if (c.eax == 0x7355C08u) goto loc_00700ACC;  // 00700CD5 jz 0x00700ACC
    if (c.eax == 0x86550BEu) goto loc_00700B9A;  // 00700CE0 jz 0x00700B9A
    zf = c.eax == 0x881AAD6u;  // 00700CE6 cmp eax, 0x881AAD6
    goto loc_00700B98;  // 00700CEB jmp 0x00700B98
loc_00700CF0:
    if (c.eax > 0x12993A44u) goto loc_00700E28;  // 00700CF5 jnbe 0x00700E28
    if (c.eax == 0x12993A44u) goto loc_00700DEB;  // 00700CFB jz 0x00700DEB
    if (c.eax > 0xD2773E1u) goto loc_00700D9E;  // 00700D06 jnbe 0x00700D9E
    if (c.eax == 0xD2773E1u) goto loc_00700B09;  // 00700D0C jz 0x00700B09
    if (c.eax > 0xBFD0E20u) goto loc_00700D7E;  // 00700D17 jnbe 0x00700D7E
    if (c.eax == 0xBFD0E20u) goto loc_00700B9A;  // 00700D19 jz 0x00700B9A
    if (c.eax == 0xAA8C328u) goto loc_00700D41;  // 00700D24 jz 0x00700D41
    if (c.eax == 0xAEDCB08u) goto loc_00700A1E;  // 00700D2B jz 0x00700A1E
    zf = c.eax == 0xBC3EFC4u;  // 00700D31 cmp eax, 0xBC3EFC4
    goto loc_00700B98;  // 00700D36 jmp 0x00700B98
loc_00700D3B:
    if (!zf) goto loc_00700BD2;  // 00700D3B jnz 0x00700BD2
loc_00700D41:
    c.eax = R32(c.esp + 0x8u);  // 00700D41 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700D47 jz 0x00700D4F
        W32(c.eax, 0x0u);  // 00700D49 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00700D4F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700D55 jz 0x00700D5D
        W32(c.eax, 0x458E20u);  // 00700D57 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 00700D5D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700D63 jz 0x00700D6B
        W32(c.eax, 0x0u);  // 00700D65 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00700D6B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700D71 jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 00700D77 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00700D7D ret
loc_00700D7E:
    if (c.eax == 0xC4D3FA0u) goto loc_00700A1E;  // 00700D83 jz 0x00700A1E
    if (c.eax == 0xCA29C7Fu) goto loc_00700EB0;  // 00700D8E jz 0x00700EB0
    zf = c.eax == 0xCCEE5C1u;  // 00700D94 cmp eax, 0xCCEE5C1
    goto loc_00700EAA;  // 00700D99 jmp 0x00700EAA
loc_00700D9E:
    if (c.eax <= 0xE625B35u) {  // 00700DA3 jnbe 0x00700DCB
        if (c.eax == 0xE625B35u) goto loc_00700B9A;  // 00700DA5 jz 0x00700B9A
        if (c.eax == 0xD60FB3Du) goto loc_00700A61;  // 00700DB0 jz 0x00700A61
        if (c.eax == 0xE22C955u) goto loc_00700B9A;  // 00700DBB jz 0x00700B9A
        zf = c.eax == 0xE297820u;  // 00700DC1 cmp eax, 0xE297820
        goto loc_00700B98;  // 00700DC6 jmp 0x00700B98
    }
    if (c.eax == 0xF865995u) goto loc_00700B9A;  // 00700DD0 jz 0x00700B9A
    if (c.eax == 0xFC14A52u) goto loc_00700D41;  // 00700DDB jz 0x00700D41
    zf = c.eax == 0xFEDDBEAu;  // 00700DE1 cmp eax, 0xFEDDBEA
    goto loc_00700B98;  // 00700DE6 jmp 0x00700B98
loc_00700DEB:
    c.eax = R32(c.esp + 0x8u);  // 00700DEB mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700DF1 jz 0x00700DF9
        W32(c.eax, 0x0u);  // 00700DF3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00700DF9 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700DFF jz 0x00700E07
        W32(c.eax, 0x45BC20u);  // 00700E01 mov dword ptr [eax], 0x45BC20
    }
    c.eax = R32(c.esp + 0x10u);  // 00700E07 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700E0D jz 0x00700E15
        W32(c.eax, 0x0u);  // 00700E0F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00700E15 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700E1B jz 0x00700BD2
    W32(c.eax, 0x45BC80u);  // 00700E21 mov dword ptr [eax], 0x45BC80
    return Ret(c);  // 00700E27 ret
loc_00700E28:
    if (c.eax <= 0x16E6CF7Eu) {  // 00700E2D jnbe 0x00700E82
        if (c.eax == 0x16E6CF7Eu) goto loc_00700A1E;  // 00700E2F jz 0x00700A1E
        if (c.eax <= 0x14B95ADAu) {  // 00700E3A jnbe 0x00700E62
            if (c.eax == 0x14B95ADAu) goto loc_00700D41;  // 00700E3C jz 0x00700D41
            if (c.eax == 0x14264808u) goto loc_00700ACC;  // 00700E47 jz 0x00700ACC
            if (c.eax == 0x142A3D9Eu) goto loc_00700A1E;  // 00700E52 jz 0x00700A1E
            zf = c.eax == 0x147BEB00u;  // 00700E58 cmp eax, 0x147BEB00
            goto loc_00700B98;  // 00700E5D jmp 0x00700B98
        }
        if (c.eax == 0x16246D58u) goto loc_00700B9A;  // 00700E67 jz 0x00700B9A
        if (c.eax == 0x1666E7CFu) goto loc_00700ACC;  // 00700E72 jz 0x00700ACC
        zf = c.eax == 0x166FE566u;  // 00700E78 cmp eax, 0x166FE566
        goto loc_00700AC6;  // 00700E7D jmp 0x00700AC6
    }
    if (c.eax > 0x1791F035u) goto loc_00700F2A;  // 00700E87 jnbe 0x00700F2A
    if (c.eax == 0x1791F035u) goto loc_00700EED;  // 00700E8D jz 0x00700EED
    if (c.eax == 0x17138232u) goto loc_00700A1E;  // 00700E94 jz 0x00700A1E
    if (c.eax == 0x1751689Cu) goto loc_00700B9A;  // 00700E9F jz 0x00700B9A
    zf = c.eax == 0x175567A8u;  // 00700EA5 cmp eax, 0x175567A8
loc_00700EAA:
    if (!zf) goto loc_00700BD2;  // 00700EAA jnz 0x00700BD2
loc_00700EB0:
    c.eax = R32(c.esp + 0x8u);  // 00700EB0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700EB6 jz 0x00700EBE
        W32(c.eax, 0x0u);  // 00700EB8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00700EBE mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700EC4 jz 0x00700ECC
        W32(c.eax, 0x458F30u);  // 00700EC6 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00700ECC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700ED2 jz 0x00700EDA
        W32(c.eax, 0x0u);  // 00700ED4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00700EDA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700EE0 jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 00700EE6 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00700EEC ret
loc_00700EED:
    c.eax = R32(c.esp + 0x8u);  // 00700EED mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00700EF3 jz 0x00700EFB
        W32(c.eax, 0x0u);  // 00700EF5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00700EFB mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00700F01 jz 0x00700F09
        W32(c.eax, 0x45E150u);  // 00700F03 mov dword ptr [eax], 0x45E150
    }
    c.eax = R32(c.esp + 0x10u);  // 00700F09 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00700F0F jz 0x00700F17
        W32(c.eax, 0x0u);  // 00700F11 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00700F17 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00700F1D jz 0x00700BD2
    W32(c.eax, 0x45E330u);  // 00700F23 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00700F29 ret
loc_00700F2A:
    if (c.eax == 0x185C2BEBu) goto loc_007017AF;  // 00700F2F jz 0x007017AF
    zf = c.eax == 0x185CAC5Bu;  // 00700F35 cmp eax, 0x185CAC5B
    goto loc_00700B98;  // 00700F3A jmp 0x00700B98
loc_00700F3F:
    if (c.eax <= 0x25BF26C6u) {  // 00700F44 jnbe 0x007010AF
        if (c.eax == 0x25BF26C6u) goto loc_00700ACC;  // 00700F4A jz 0x00700ACC
        if (c.eax <= 0x1FBF2135u) {  // 00700F55 jnbe 0x00701008
            if (c.eax == 0x1FBF2135u) goto loc_00700A1E;  // 00700F5B jz 0x00700A1E
            if (c.eax <= 0x1CC418A4u) {  // 00700F66 jnbe 0x00700FBB
                if (c.eax == 0x1CC418A4u) goto loc_00700A1E;  // 00700F68 jz 0x00700A1E
                if (c.eax <= 0x19A3D654u) {  // 00700F73 jnbe 0x00700F9B
                    if (c.eax == 0x19A3D654u) goto loc_00700D41;  // 00700F75 jz 0x00700D41
                    if (c.eax == 0x18B0887Bu) goto loc_00700D41;  // 00700F80 jz 0x00700D41
                    if (c.eax == 0x18CD6AF8u) goto loc_00700B9A;  // 00700F8B jz 0x00700B9A
                    zf = c.eax == 0x19738AF8u;  // 00700F91 cmp eax, 0x19738AF8
                    goto loc_00700D3B;  // 00700F96 jmp 0x00700D3B
                }
                if (c.eax == 0x1A7E7545u) goto loc_00700A1E;  // 00700FA0 jz 0x00700A1E
                if (c.eax == 0x1AA720D8u) goto loc_00700B9A;  // 00700FAB jz 0x00700B9A
                zf = c.eax == 0x1B231515u;  // 00700FB1 cmp eax, 0x1B231515
                goto loc_00700A18;  // 00700FB6 jmp 0x00700A18
            }
            if (c.eax <= 0x1E0D2E88u) {  // 00700FC0 jnbe 0x00700FE8
                if (c.eax == 0x1E0D2E88u) goto loc_00700A1E;  // 00700FC2 jz 0x00700A1E
                if (c.eax == 0x1CC76848u) goto loc_00700A1E;  // 00700FCD jz 0x00700A1E
                if (c.eax == 0x1CCAAAF3u) goto loc_00700B9A;  // 00700FD8 jz 0x00700B9A
                zf = c.eax == 0x1DE0C645u;  // 00700FDE cmp eax, 0x1DE0C645
                goto loc_00700EAA;  // 00700FE3 jmp 0x00700EAA
            }
            if (c.eax == 0x1E46F957u) goto loc_00700D41;  // 00700FED jz 0x00700D41
            if (c.eax == 0x1EA97196u) goto loc_00700D41;  // 00700FF8 jz 0x00700D41
            zf = c.eax == 0x1EE3F374u;  // 00700FFE cmp eax, 0x1EE3F374
            goto loc_00700B98;  // 00701003 jmp 0x00700B98
        }
        if (c.eax <= 0x2266F963u) {  // 0070100D jnbe 0x00701062
            if (c.eax == 0x2266F963u) goto loc_00700B9A;  // 0070100F jz 0x00700B9A
            if (c.eax <= 0x217D7784u) {  // 0070101A jnbe 0x00701042
                if (c.eax == 0x217D7784u) goto loc_00700D41;  // 0070101C jz 0x00700D41
                if (c.eax == 0x20B11EFCu) goto loc_00700B9A;  // 00701027 jz 0x00700B9A
                if (c.eax == 0x20D326C6u) goto loc_00700ACC;  // 00701032 jz 0x00700ACC
                zf = c.eax == 0x210B183Cu;  // 00701038 cmp eax, 0x210B183C
                goto loc_00700A18;  // 0070103D jmp 0x00700A18
            }
            if (c.eax == 0x2181000Bu) goto loc_00700EB0;  // 00701047 jz 0x00700EB0
            if (c.eax == 0x22282CA0u) goto loc_00700A1E;  // 00701052 jz 0x00700A1E
            zf = c.eax == 0x2263CE3Du;  // 00701058 cmp eax, 0x2263CE3D
            goto loc_00700B98;  // 0070105D jmp 0x00700B98
        }
        if (c.eax <= 0x22CB4CDDu) {  // 00701067 jnbe 0x0070108F
            if (c.eax == 0x22CB4CDDu) goto loc_00700A1E;  // 00701069 jz 0x00700A1E
            if (c.eax == 0x227464A0u) goto loc_00700B9A;  // 00701074 jz 0x00700B9A
            if (c.eax == 0x22950D34u) goto loc_00700A1E;  // 0070107F jz 0x00700A1E
            zf = c.eax == 0x2297B461u;  // 00701085 cmp eax, 0x2297B461
            goto loc_00700AC6;  // 0070108A jmp 0x00700AC6
        }
        if (c.eax == 0x230139DEu) goto loc_00700B4C;  // 00701094 jz 0x00700B4C
        if (c.eax == 0x236FC839u) goto loc_00700A61;  // 0070109F jz 0x00700A61
        zf = c.eax == 0x257ACBA4u;  // 007010A5 cmp eax, 0x257ACBA4
        goto loc_00700B98;  // 007010AA jmp 0x00700B98
    }
    if (c.eax <= 0x2DAE9972u) {  // 007010B4 jnbe 0x007011A5
        if (c.eax == 0x2DAE9972u) goto loc_00700A1E;  // 007010BA jz 0x00700A1E
        if (c.eax <= 0x28CE30A6u) {  // 007010C5 jnbe 0x0070111A
            if (c.eax == 0x28CE30A6u) goto loc_00700A1E;  // 007010C7 jz 0x00700A1E
            if (c.eax <= 0x27ED5A85u) {  // 007010D2 jnbe 0x007010FA
                if (c.eax == 0x27ED5A85u) goto loc_00700B9A;  // 007010D4 jz 0x00700B9A
                if (c.eax == 0x262B2A4Bu) goto loc_00700D41;  // 007010DF jz 0x00700D41
                if (c.eax == 0x2663B762u) goto loc_00700B9A;  // 007010EA jz 0x00700B9A
                zf = c.eax == 0x27CC2178u;  // 007010F0 cmp eax, 0x27CC2178
                goto loc_00700A5B;  // 007010F5 jmp 0x00700A5B
            }
            if (c.eax == 0x27F6BBD8u) goto loc_00700B9A;  // 007010FF jz 0x00700B9A
            if (c.eax == 0x2861269Au) goto loc_00700B9A;  // 0070110A jz 0x00700B9A
            zf = c.eax == 0x28667A5Bu;  // 00701110 cmp eax, 0x28667A5B
            goto loc_00700A5B;  // 00701115 jmp 0x00700A5B
        }
        if (c.eax <= 0x2CDBAAD4u) {  // 0070111F jnbe 0x00701185
            if (c.eax == 0x2CDBAAD4u) goto loc_00700D41;  // 00701121 jz 0x00700D41
            if (c.eax == 0x2A11980Eu) goto loc_00700A1E;  // 0070112C jz 0x00700A1E
            if (c.eax == 0x2AFA5406u) goto loc_00700EB0;  // 00701137 jz 0x00700EB0
            if (c.eax != 0x2CD69A2Au) goto loc_00700BD2;  // 00701142 jnz 0x00700BD2
            c.eax = R32(c.esp + 0x8u);  // 00701148 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 0070114E jz 0x00701156
                W32(c.eax, 0x0u);  // 00701150 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00701156 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 0070115C jz 0x00701164
                W32(c.eax, 0x45E270u);  // 0070115E mov dword ptr [eax], 0x45E270
            }
            c.eax = R32(c.esp + 0x10u);  // 00701164 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 0070116A jz 0x00701172
                W32(c.eax, 0x0u);  // 0070116C mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00701172 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00700BD2;  // 00701178 jz 0x00700BD2
            W32(c.eax, 0x45E330u);  // 0070117E mov dword ptr [eax], 0x45E330
            return Ret(c);  // 00701184 ret
        }
        if (c.eax == 0x2D315AF3u) goto loc_007009C4;  // 0070118A jz 0x007009C4
        if (c.eax == 0x2D4A70B5u) goto loc_00700ACC;  // 00701195 jz 0x00700ACC
        zf = c.eax == 0x2D7DB3F6u;  // 0070119B cmp eax, 0x2D7DB3F6
        goto loc_00700B46;  // 007011A0 jmp 0x00700B46
    }
    if (c.eax <= 0x2F68C7A5u) {  // 007011AA jnbe 0x0070123C
        if (c.eax == 0x2F68C7A5u) goto loc_00700A61;  // 007011B0 jz 0x00700A61
        if (c.eax <= 0x2EECEFB8u) {  // 007011BB jnbe 0x007011E3
            if (c.eax == 0x2EECEFB8u) goto loc_00700D41;  // 007011BD jz 0x00700D41
            if (c.eax == 0x2DF5BA35u) goto loc_00700B9A;  // 007011C8 jz 0x00700B9A
            if (c.eax == 0x2E267BEBu) goto loc_00700A61;  // 007011D3 jz 0x00700A61
            zf = c.eax == 0x2EBDBC24u;  // 007011D9 cmp eax, 0x2EBDBC24
            goto loc_00700B98;  // 007011DE jmp 0x00700B98
        }
        if (c.eax == 0x2F2D9764u) goto loc_00700B9A;  // 007011E8 jz 0x00700B9A
        if (c.eax != 0x2F31323Bu) {  // 007011F3 jz 0x007011FF
            zf = c.eax == 0x2F66B4D8u;  // 007011F5 cmp eax, 0x2F66B4D8
            goto loc_00700B98;  // 007011FA jmp 0x00700B98
        }
        c.eax = R32(c.esp + 0x8u);  // 007011FF mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00701205 jz 0x0070120D
            W32(c.eax, 0x0u);  // 00701207 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 0070120D mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00701213 jz 0x0070121B
            W32(c.eax, 0x458F30u);  // 00701215 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 0070121B mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00701221 jz 0x00701229
            W32(c.eax, 0x0u);  // 00701223 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00701229 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_00700BD2;  // 0070122F jz 0x00700BD2
        W32(c.eax, 0x458EC0u);  // 00701235 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 0070123B ret
    }
    if (c.eax <= 0x32292CF8u) {  // 00701241 jnbe 0x00701269
        if (c.eax == 0x32292CF8u) goto loc_00700B9A;  // 00701243 jz 0x00700B9A
        if (c.eax == 0x30248704u) goto loc_00700B4C;  // 0070124E jz 0x00700B4C
        if (c.eax == 0x31AAF853u) goto loc_00700A61;  // 00701259 jz 0x00700A61
        zf = c.eax == 0x32222D6Eu;  // 0070125F cmp eax, 0x32222D6E
        goto loc_00700B98;  // 00701264 jmp 0x00700B98
    }
    if (c.eax == 0x33197128u) goto loc_00700A1E;  // 0070126E jz 0x00700A1E
    zf = c.eax == 0x33A4EA6Cu;  // 00701274 cmp eax, 0x33A4EA6C
    goto loc_00700B98;  // 00701279 jmp 0x00700B98
loc_0070127E:
    if (c.eax > 0x64D387A6u) goto loc_0070164E;  // 00701283 jnbe 0x0070164E
    if (c.eax == 0x64D387A6u) goto loc_00700A1E;  // 00701289 jz 0x00700A1E
    if (c.eax > 0x4FCDC42Eu) goto loc_00701480;  // 00701294 jnbe 0x00701480
    if (c.eax == 0x4FCDC42Eu) goto loc_007021B0;  // 0070129A jz 0x007021B0
    if (c.eax > 0x460BF109u) goto loc_0070139B;  // 007012A5 jnbe 0x0070139B
    if (c.eax == 0x460BF109u) goto loc_00700B9A;  // 007012AB jz 0x00700B9A
    if (c.eax > 0x3D130364u) goto loc_00701348;  // 007012B6 jnbe 0x00701348
    if (c.eax == 0x3D130364u) goto loc_00700B4C;  // 007012BC jz 0x00700B4C
    if (c.eax <= 0x380A75C4u) {  // 007012C7 jnbe 0x007012EF
        if (c.eax == 0x380A75C4u) goto loc_00700B9A;  // 007012C9 jz 0x00700B9A
        if (c.eax == 0x358AD77Bu) goto loc_00700EB0;  // 007012D4 jz 0x00700EB0
        if (c.eax == 0x35EE66AFu) goto loc_00700ACC;  // 007012DF jz 0x00700ACC
        zf = c.eax == 0x35F3ABC6u;  // 007012E5 cmp eax, 0x35F3ABC6
        goto loc_00700A18;  // 007012EA jmp 0x00700A18
    }
    if (c.eax == 0x384AD510u) goto loc_0070130B;  // 007012F4 jz 0x0070130B
    if (c.eax == 0x3873520Au) goto loc_00700ACC;  // 007012FB jz 0x00700ACC
    zf = c.eax == 0x3BFCF651u;  // 00701301 cmp eax, 0x3BFCF651
    goto loc_00700A18;  // 00701306 jmp 0x00700A18
loc_0070130B:
    c.eax = R32(c.esp + 0x8u);  // 0070130B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00701311 jz 0x00701319
        W32(c.eax, 0x0u);  // 00701313 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00701319 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0070131F jz 0x00701327
        W32(c.eax, 0x458F30u);  // 00701321 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00701327 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0070132D jz 0x00701335
        W32(c.eax, 0x0u);  // 0070132F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00701335 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 0070133B jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 00701341 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00701347 ret
loc_00701348:
    if (c.eax <= 0x41A849D7u) {  // 0070134D jnbe 0x00701375
        if (c.eax == 0x41A849D7u) goto loc_00700A1E;  // 0070134F jz 0x00700A1E
        if (c.eax == 0x3DBA7DEAu) goto loc_00700ACC;  // 0070135A jz 0x00700ACC
        if (c.eax == 0x3FD9BE84u) goto loc_00700EB0;  // 00701365 jz 0x00700EB0
        zf = c.eax == 0x41A569D7u;  // 0070136B cmp eax, 0x41A569D7
        goto loc_00700AC6;  // 00701370 jmp 0x00700AC6
    }
    if (c.eax == 0x4225D5C5u) goto loc_00700A61;  // 0070137A jz 0x00700A61
    if (c.eax == 0x42F377F3u) goto loc_00700EB0;  // 00701385 jz 0x00700EB0
    zf = c.eax == 0x434381BDu;  // 0070138B cmp eax, 0x434381BD
loc_00701390:
    if (!zf) goto loc_00700BD2;  // 00701390 jnz 0x00700BD2
    goto loc_00700B09;  // 00701396 jmp 0x00700B09
loc_0070139B:
    if (c.eax <= 0x4C5A47B9u) {  // 007013A0 jnbe 0x007013F5
        if (c.eax == 0x4C5A47B9u) goto loc_00700B9A;  // 007013A2 jz 0x00700B9A
        if (c.eax <= 0x4A3B5A6Cu) {  // 007013AD jnbe 0x007013D5
            if (c.eax == 0x4A3B5A6Cu) goto loc_00700B9A;  // 007013AF jz 0x00700B9A
            if (c.eax == 0x46861906u) goto loc_00700A1E;  // 007013BA jz 0x00700A1E
            if (c.eax == 0x474F5086u) goto loc_00700BD3;  // 007013C5 jz 0x00700BD3
            zf = c.eax == 0x484FD687u;  // 007013CB cmp eax, 0x484FD687
            goto loc_00700B98;  // 007013D0 jmp 0x00700B98
        }
        if (c.eax == 0x4AF51227u) goto loc_00700B9A;  // 007013DA jz 0x00700B9A
        if (c.eax == 0x4B1FAFE5u) goto loc_00700B9A;  // 007013E5 jz 0x00700B9A
        zf = c.eax == 0x4C202FDEu;  // 007013EB cmp eax, 0x4C202FDE
        goto loc_00700D3B;  // 007013F0 jmp 0x00700D3B
    }
    if (c.eax <= 0x4CED49F6u) {  // 007013FA jnbe 0x00701422
        if (c.eax == 0x4CED49F6u) goto loc_007009C4;  // 007013FC jz 0x007009C4
        if (c.eax == 0x4C7E3571u) goto loc_00700B9A;  // 00701407 jz 0x00700B9A
        if (c.eax == 0x4C9E9556u) goto loc_00700A61;  // 00701412 jz 0x00700A61
        zf = c.eax == 0x4CDB7271u;  // 00701418 cmp eax, 0x4CDB7271
        goto loc_00700A18;  // 0070141D jmp 0x00700A18
    }
    if (c.eax == 0x4D917BA7u) goto loc_00700B9A;  // 00701427 jz 0x00700B9A
    if (c.eax == 0x4DE32B74u) goto loc_00700EB0;  // 00701432 jz 0x00700EB0
    if (c.eax != 0x4F7C0A56u) goto loc_00700BD2;  // 0070143D jnz 0x00700BD2
loc_00701443:
    c.eax = R32(c.esp + 0x8u);  // 00701443 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00701449 jz 0x00701451
        W32(c.eax, 0x0u);  // 0070144B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00701451 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00701457 jz 0x0070145F
        W32(c.eax, 0x45D030u);  // 00701459 mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 0070145F mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00701465 jz 0x0070146D
        W32(c.eax, 0x0u);  // 00701467 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0070146D mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00701473 jz 0x00700BD2
    W32(c.eax, 0x45E330u);  // 00701479 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0070147F ret
loc_00701480:
    if (c.eax > 0x5D927CA7u) goto loc_007015B2;  // 00701485 jnbe 0x007015B2
    if (c.eax == 0x5D927CA7u) goto loc_00700B9A;  // 0070148B jz 0x00700B9A
    if (c.eax > 0x555635D6u) goto loc_00701565;  // 00701496 jnbe 0x00701565
    if (c.eax == 0x555635D6u) goto loc_00700A1E;  // 0070149C jz 0x00700A1E
    if (c.eax > 0x521B4BF0u) goto loc_00701545;  // 007014A7 jnbe 0x00701545
    if (c.eax == 0x521B4BF0u) goto loc_00700B9A;  // 007014AD jz 0x00700B9A
    if (c.eax == 0x4FCF92F3u) goto loc_00701508;  // 007014B8 jz 0x00701508
    if (c.eax == 0x512D9463u) goto loc_007014CB;  // 007014BF jz 0x007014CB
    zf = c.eax == 0x515816FAu;  // 007014C1 cmp eax, 0x515816FA
    goto loc_00700AC6;  // 007014C6 jmp 0x00700AC6
loc_007014CB:
    c.eax = R32(c.esp + 0x8u);  // 007014CB mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007014D1 jz 0x007014D9
        W32(c.eax, 0x0u);  // 007014D3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007014D9 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007014DF jz 0x007014E7
        W32(c.eax, 0x45E1B0u);  // 007014E1 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 007014E7 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007014ED jz 0x007014F5
        W32(c.eax, 0x0u);  // 007014EF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007014F5 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 007014FB jz 0x00700BD2
    W32(c.eax, 0x45E330u);  // 00701501 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00701507 ret
loc_00701508:
    c.eax = R32(c.esp + 0x8u);  // 00701508 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0070150E jz 0x00701516
        W32(c.eax, 0x0u);  // 00701510 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00701516 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0070151C jz 0x00701524
        W32(c.eax, 0x458F30u);  // 0070151E mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00701524 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0070152A jz 0x00701532
        W32(c.eax, 0x0u);  // 0070152C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00701532 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 00701538 jz 0x00700BD2
    W32(c.eax, 0x458EC0u);  // 0070153E mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00701544 ret
loc_00701545:
    if (c.eax == 0x54E90118u) goto loc_00700B9A;  // 0070154A jz 0x00700B9A
    if (c.eax == 0x552CFCABu) goto loc_00700D41;  // 00701555 jz 0x00700D41
    zf = c.eax == 0x5553515Du;  // 0070155B cmp eax, 0x5553515D
    goto loc_00700A5B;  // 00701560 jmp 0x00700A5B
loc_00701565:
    if (c.eax <= 0x599FDCF6u) {  // 0070156A jnbe 0x00701592
        if (c.eax == 0x599FDCF6u) goto loc_00700B9A;  // 0070156C jz 0x00700B9A
        if (c.eax == 0x55576ED6u) goto loc_00700A1E;  // 00701577 jz 0x00700A1E
        if (c.eax == 0x56AED3DAu) goto loc_00700B9A;  // 00701582 jz 0x00700B9A
        zf = c.eax == 0x58489939u;  // 00701588 cmp eax, 0x58489939
        goto loc_00700A18;  // 0070158D jmp 0x00700A18
    }
    if (c.eax == 0x59CB9DD1u) goto loc_00700EB0;  // 00701597 jz 0x00700EB0
    if (c.eax == 0x5C91D92Fu) goto loc_00701508;  // 007015A2 jz 0x00701508
    zf = c.eax == 0x5CD3D8B8u;  // 007015A8 cmp eax, 0x5CD3D8B8
    goto loc_00700B98;  // 007015AD jmp 0x00700B98
loc_007015B2:
    if (c.eax <= 0x6067ECE3u) {  // 007015B7 jnbe 0x0070160C
        if (c.eax == 0x6067ECE3u) goto loc_00700B9A;  // 007015B9 jz 0x00700B9A
        if (c.eax <= 0x5F01D656u) {  // 007015C4 jnbe 0x007015EC
            if (c.eax == 0x5F01D656u) goto loc_00700B9A;  // 007015C6 jz 0x00700B9A
            if (c.eax == 0x5E1A2A0Cu) goto loc_00700B9A;  // 007015D1 jz 0x00700B9A
            if (c.eax == 0x5E241A2Au) goto loc_007009C4;  // 007015DC jz 0x007009C4
            zf = c.eax == 0x5EA40E0Eu;  // 007015E2 cmp eax, 0x5EA40E0E
            goto loc_00701D53;  // 007015E7 jmp 0x00701D53
        }
        if (c.eax == 0x5F27F1A7u) goto loc_00700ACC;  // 007015F1 jz 0x00700ACC
        if (c.eax == 0x60046515u) goto loc_00700B9A;  // 007015FC jz 0x00700B9A
        zf = c.eax == 0x602384D4u;  // 00701602 cmp eax, 0x602384D4
        goto loc_00700D3B;  // 00701607 jmp 0x00700D3B
    }
    if (c.eax <= 0x629AFC27u) {  // 00701611 jnbe 0x00701639
        if (c.eax == 0x629AFC27u) goto loc_00700B9A;  // 00701613 jz 0x00700B9A
        if (c.eax == 0x60A41C54u) goto loc_00700B9A;  // 0070161E jz 0x00700B9A
        if (c.eax == 0x60D7DF22u) goto loc_00700B9A;  // 00701629 jz 0x00700B9A
        zf = c.eax == 0x62271501u;  // 0070162F cmp eax, 0x62271501
        goto loc_00700B98;  // 00701634 jmp 0x00700B98
    }
    if (c.eax == 0x62DA55D6u) goto loc_00700A1E;  // 0070163E jz 0x00700A1E
    zf = c.eax == 0x644536D0u;  // 00701644 cmp eax, 0x644536D0
    goto loc_00700B98;  // 00701649 jmp 0x00700B98
loc_0070164E:
    if (c.eax > 0x764918AEu) goto loc_00701839;  // 00701653 jnbe 0x00701839
    if (c.eax == 0x764918AEu) goto loc_00700EB0;  // 00701659 jz 0x00700EB0
    if (c.eax <= 0x6DCB7C56u) {  // 00701664 jnbe 0x00701755
        if (c.eax == 0x6DCB7C56u) goto loc_00700BD3;  // 0070166A jz 0x00700BD3
        if (c.eax <= 0x68F160B3u) {  // 00701675 jnbe 0x007016CA
            if (c.eax == 0x68F160B3u) goto loc_00700ACC;  // 00701677 jz 0x00700ACC
            if (c.eax <= 0x66A44409u) {  // 00701682 jnbe 0x007016AA
                if (c.eax == 0x66A44409u) goto loc_00700B4C;  // 00701684 jz 0x00700B4C
                if (c.eax == 0x65637EE2u) goto loc_00701508;  // 0070168F jz 0x00701508
                if (c.eax == 0x6671D055u) goto loc_00700A61;  // 0070169A jz 0x00700A61
                zf = c.eax == 0x66973BEEu;  // 007016A0 cmp eax, 0x66973BEE
                goto loc_00700B46;  // 007016A5 jmp 0x00700B46
            }
            if (c.eax == 0x66DB43F0u) goto loc_00700ACC;  // 007016AF jz 0x00700ACC
            if (c.eax == 0x677E856Bu) goto loc_007014CB;  // 007016BA jz 0x007014CB
            zf = c.eax == 0x682EA6E9u;  // 007016C0 cmp eax, 0x682EA6E9
            goto loc_00700B46;  // 007016C5 jmp 0x00700B46
        }
        if (c.eax <= 0x6C663E5Fu) {  // 007016CF jnbe 0x00701735
            if (c.eax == 0x6C663E5Fu) goto loc_00700ACC;  // 007016D1 jz 0x00700ACC
            if (c.eax == 0x6937C3B9u) goto loc_00700ACC;  // 007016DC jz 0x00700ACC
            if (c.eax == 0x6A80EC39u) goto loc_00700ACC;  // 007016E7 jz 0x00700ACC
            if (c.eax != 0x6BD99ABBu) goto loc_00700BD2;  // 007016F2 jnz 0x00700BD2
            c.eax = R32(c.esp + 0x8u);  // 007016F8 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 007016FE jz 0x00701706
                W32(c.eax, 0x0u);  // 00701700 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00701706 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 0070170C jz 0x00701714
                W32(c.eax, 0x458F30u);  // 0070170E mov dword ptr [eax], 0x458F30
            }
            c.eax = R32(c.esp + 0x10u);  // 00701714 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 0070171A jz 0x00701722
                W32(c.eax, 0x0u);  // 0070171C mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00701722 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00700BD2;  // 00701728 jz 0x00700BD2
            W32(c.eax, 0x458EC0u);  // 0070172E mov dword ptr [eax], 0x458EC0
            return Ret(c);  // 00701734 ret
        }
        if (c.eax == 0x6C663F49u) goto loc_00700ACC;  // 0070173A jz 0x00700ACC
        if (c.eax == 0x6CFAD87Au) goto loc_00700A1E;  // 00701745 jz 0x00700A1E
        zf = c.eax == 0x6D482943u;  // 0070174B cmp eax, 0x6D482943
        goto loc_00700A18;  // 00701750 jmp 0x00700A18
    }
    if (c.eax > 0x7212D513u) goto loc_007017EC;  // 0070175A jnbe 0x007017EC
    if (c.eax == 0x7212D513u) goto loc_00700B9A;  // 00701760 jz 0x00700B9A
    if (c.eax <= 0x6F631B0Eu) {  // 0070176B jnbe 0x00701793
        if (c.eax == 0x6F631B0Eu) goto loc_00700EB0;  // 0070176D jz 0x00700EB0
        if (c.eax == 0x6DCBAFF1u) goto loc_00700A1E;  // 00701778 jz 0x00700A1E
        if (c.eax == 0x6E62EEDDu) goto loc_00700ACC;  // 00701783 jz 0x00700ACC
        zf = c.eax == 0x6E688ECDu;  // 00701789 cmp eax, 0x6E688ECD
        goto loc_00700A5B;  // 0070178E jmp 0x00700A5B
    }
    if (c.eax == 0x6FF72745u) goto loc_007017AF;  // 00701798 jz 0x007017AF
    if (c.eax == 0x70C2E5BBu) goto loc_00700B9A;  // 0070179F jz 0x00700B9A
    zf = c.eax == 0x7212D405u;  // 007017A5 cmp eax, 0x7212D405
    goto loc_00700B98;  // 007017AA jmp 0x00700B98
loc_007017AF:
    c.eax = R32(c.esp + 0x8u);  // 007017AF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007017B5 jz 0x007017BD
        W32(c.eax, 0x0u);  // 007017B7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007017BD mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007017C3 jz 0x007017CB
        W32(c.eax, 0x458E40u);  // 007017C5 mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 007017CB mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007017D1 jz 0x007017D9
        W32(c.eax, 0x0u);  // 007017D3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007017D9 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 007017DF jz 0x00700BD2
    W32(c.eax, 0x458F20u);  // 007017E5 mov dword ptr [eax], 0x458F20
    return Ret(c);  // 007017EB ret
loc_007017EC:
    if (c.eax <= 0x75545F54u) {  // 007017F1 jnbe 0x00701819
        if (c.eax == 0x75545F54u) goto loc_00700A1E;  // 007017F3 jz 0x00700A1E
        if (c.eax == 0x72E59FFDu) goto loc_00700EB0;  // 007017FE jz 0x00700EB0
        if (c.eax == 0x73623F0Du) goto loc_00700B9A;  // 00701809 jz 0x00700B9A
        zf = c.eax == 0x747CDE6Cu;  // 0070180F cmp eax, 0x747CDE6C
        goto loc_00700B98;  // 00701814 jmp 0x00700B98
    }
    if (c.eax == 0x7599373Du) goto loc_00700B9A;  // 0070181E jz 0x00700B9A
    if (c.eax == 0x75C85F71u) goto loc_00700D41;  // 00701829 jz 0x00700D41
    zf = c.eax == 0x75F8CAEAu;  // 0070182F cmp eax, 0x75F8CAEA
    goto loc_00700A18;  // 00701834 jmp 0x00700A18
loc_00701839:
    if (c.eax <= 0x7B74EA2Fu) {  // 0070183E jnbe 0x007018F1
        if (c.eax == 0x7B74EA2Fu) goto loc_00700B9A;  // 00701844 jz 0x00700B9A
        if (c.eax <= 0x788065EBu) {  // 0070184F jnbe 0x007018A4
            if (c.eax == 0x788065EBu) goto loc_00700D41;  // 00701851 jz 0x00700D41
            if (c.eax <= 0x77749BE9u) {  // 0070185C jnbe 0x00701884
                if (c.eax == 0x77749BE9u) goto loc_00700B9A;  // 0070185E jz 0x00700B9A
                if (c.eax == 0x766FE577u) goto loc_00700ACC;  // 00701869 jz 0x00700ACC
                if (c.eax == 0x77123C0Fu) goto loc_00700B9A;  // 00701874 jz 0x00700B9A
                zf = c.eax == 0x77123D19u;  // 0070187A cmp eax, 0x77123D19
                goto loc_00700B98;  // 0070187F jmp 0x00700B98
            }
            if (c.eax == 0x7790B9A1u) goto loc_00700B9A;  // 00701889 jz 0x00700B9A
            if (c.eax == 0x77F1E6FAu) goto loc_00700B9A;  // 00701894 jz 0x00700B9A
            zf = c.eax == 0x78063481u;  // 0070189A cmp eax, 0x78063481
            goto loc_00700B98;  // 0070189F jmp 0x00700B98
        }
        if (c.eax <= 0x7AB1FDF4u) {  // 007018A9 jnbe 0x007018D1
            if (c.eax == 0x7AB1FDF4u) goto loc_00700B9A;  // 007018AB jz 0x00700B9A
            if (c.eax == 0x7954A99Eu) goto loc_00700B9A;  // 007018B6 jz 0x00700B9A
            if (c.eax == 0x79C08CA6u) goto loc_00700ACC;  // 007018C1 jz 0x00700ACC
            zf = c.eax == 0x7A6BF1DDu;  // 007018C7 cmp eax, 0x7A6BF1DD
            goto loc_00700A18;  // 007018CC jmp 0x00700A18
        }
        if (c.eax == 0x7AEB941Au) goto loc_007017AF;  // 007018D6 jz 0x007017AF
        if (c.eax == 0x7B1E85BAu) goto loc_00700B9A;  // 007018E1 jz 0x00700B9A
        zf = c.eax == 0x7B6F1CB4u;  // 007018E7 cmp eax, 0x7B6F1CB4
        goto loc_00700D3B;  // 007018EC jmp 0x00700D3B
    }
    if (c.eax <= 0x8035694Du) {  // 007018F6 jnbe 0x0070194B
        if (c.eax == 0x8035694Du) goto loc_00700A1E;  // 007018F8 jz 0x00700A1E
        if (c.eax <= 0x7F382E03u) {  // 00701903 jnbe 0x0070192B
            if (c.eax == 0x7F382E03u) goto loc_00700A1E;  // 00701905 jz 0x00700A1E
            if (c.eax == 0x7BC62F6Eu) goto loc_00700EB0;  // 00701910 jz 0x00700EB0
            if (c.eax == 0x7C52AC8Eu) goto loc_00700A1E;  // 0070191B jz 0x00700A1E
            zf = c.eax == 0x7D9F2C49u;  // 00701921 cmp eax, 0x7D9F2C49
            goto loc_00700A5B;  // 00701926 jmp 0x00700A5B
        }
        if (c.eax == 0x7F3C9F90u) goto loc_00700B9A;  // 00701930 jz 0x00700B9A
        if (c.eax == 0x7FA1FC35u) goto loc_00700B9A;  // 0070193B jz 0x00700B9A
        zf = c.eax == 0x8007A3D3u;  // 00701941 cmp eax, 0x8007A3D3
        goto loc_00700A18;  // 00701946 jmp 0x00700A18
    }
    if (c.eax <= 0x80BDB846u) {  // 00701950 jnbe 0x00701978
        if (c.eax == 0x80BDB846u) goto loc_00700D41;  // 00701952 jz 0x00700D41
        if (c.eax == 0x8064B64Fu) goto loc_00700A1E;  // 0070195D jz 0x00700A1E
        if (c.eax == 0x80658B23u) goto loc_00700B9A;  // 00701968 jz 0x00700B9A
        zf = c.eax == 0x807116C4u;  // 0070196E cmp eax, 0x807116C4
        goto loc_00700AC6;  // 00701973 jmp 0x00700AC6
    }
    if (c.eax == 0x80CAB64Fu) goto loc_00700B9A;  // 0070197D jz 0x00700B9A
    zf = c.eax == 0x81047339u;  // 00701983 cmp eax, 0x81047339
    goto loc_00700A18;  // 00701988 jmp 0x00700A18
loc_0070198D:
    if (c.eax > 0xBE5F9A9Fu) goto loc_00701FB2;  // 00701992 jnbe 0x00701FB2
    if (c.eax == 0xBE5F9A9Fu) goto loc_00700B9A;  // 00701998 jz 0x00700B9A
    if (c.eax > 0xA0A79061u) goto loc_00701CAF;  // 007019A3 jnbe 0x00701CAF
    if (c.eax == 0xA0A79061u) goto loc_00700B9A;  // 007019A9 jz 0x00700B9A
    if (c.eax > 0x93655872u) goto loc_00701B22;  // 007019B4 jnbe 0x00701B22
    if (c.eax == 0x93655872u) goto loc_00700ACC;  // 007019BA jz 0x00700ACC
    if (c.eax <= 0x88C31FB5u) {  // 007019C5 jnbe 0x00701A75
        if (c.eax == 0x88C31FB5u) goto loc_00700B9A;  // 007019CB jz 0x00700B9A
        if (c.eax <= 0x838D6A89u) {  // 007019D6 jnbe 0x00701A2B
            if (c.eax == 0x838D6A89u) goto loc_00700ACC;  // 007019D8 jz 0x00700ACC
            if (c.eax <= 0x8177124Fu) {  // 007019E3 jnbe 0x00701A0B
                if (c.eax == 0x8177124Fu) goto loc_00700B9A;  // 007019E5 jz 0x00700B9A
                if (c.eax == 0x810BB259u) goto loc_00700B9A;  // 007019F0 jz 0x00700B9A
                if (c.eax == 0x8135A338u) goto loc_00700B9A;  // 007019FB jz 0x00700B9A
                zf = c.eax == 0x8166D37Cu;  // 00701A01 cmp eax, 0x8166D37C
                goto loc_00700AC6;  // 00701A06 jmp 0x00700AC6
            }
            if (c.eax == 0x81EA0DD3u) goto loc_00700A1E;  // 00701A10 jz 0x00700A1E
            if (c.eax == 0x81F1FDCBu) goto loc_00700EB0;  // 00701A1B jz 0x00700EB0
            zf = c.eax == 0x83048760u;  // 00701A21 cmp eax, 0x83048760
            goto loc_00700A18;  // 00701A26 jmp 0x00700A18
        }
        if (c.eax <= 0x8473DD9Du) {  // 00701A30 jnbe 0x00701A55
            if (c.eax == 0x8473DD9Du) goto loc_00700B9A;  // 00701A32 jz 0x00700B9A
            if (c.eax == 0x83CCAF2Au) goto loc_00700D41;  // 00701A3D jz 0x00700D41
            if (c.eax == 0x846E35F4u) goto loc_00700B9A;  // 00701A48 jz 0x00700B9A
            zf = c.eax == 0x846E4EEAu;  // 00701A4E cmp eax, 0x846E4EEA
            goto loc_00701AAA;  // 00701A53 jmp 0x00701AAA
        }
        if (c.eax == 0x85644AAAu) goto loc_00701443;  // 00701A5A jz 0x00701443
        if (c.eax == 0x872C50BFu) goto loc_00700B9A;  // 00701A65 jz 0x00700B9A
        zf = c.eax == 0x88260B0Du;  // 00701A6B cmp eax, 0x88260B0D
        goto loc_00700D3B;  // 00701A70 jmp 0x00700D3B
    }
    if (c.eax > 0x8D368A8Cu) goto loc_00701AD5;  // 00701A7A jnbe 0x00701AD5
    if (c.eax == 0x8D368A8Cu) goto loc_00700A1E;  // 00701A7C jz 0x00700A1E
    if (c.eax > 0x8BBE4822u) goto loc_00701AB5;  // 00701A87 jnbe 0x00701AB5
    if (c.eax == 0x8BBE4822u) goto loc_00700B9A;  // 00701A89 jz 0x00700B9A
    if (c.eax == 0x8903EF3Cu) goto loc_00700D41;  // 00701A94 jz 0x00700D41
    if (c.eax == 0x8969D6D6u) goto loc_007009C4;  // 00701A9F jz 0x007009C4
    zf = c.eax == 0x8B05303Fu;  // 00701AA5 cmp eax, 0x8B05303F
loc_00701AAA:
    if (!zf) goto loc_00700BD2;  // 00701AAA jnz 0x00700BD2
    goto loc_007017AF;  // 00701AB0 jmp 0x007017AF
loc_00701AB5:
    if (c.eax == 0x8BBF13FEu) goto loc_00700B9A;  // 00701ABA jz 0x00700B9A
    if (c.eax == 0x8C05EF86u) goto loc_00700B9A;  // 00701AC5 jz 0x00700B9A
    zf = c.eax == 0x8CB5047Au;  // 00701ACB cmp eax, 0x8CB5047A
    goto loc_00700EAA;  // 00701AD0 jmp 0x00700EAA
loc_00701AD5:
    if (c.eax <= 0x90E6CDC7u) {  // 00701ADA jnbe 0x00701B02
        if (c.eax == 0x90E6CDC7u) goto loc_00700A61;  // 00701ADC jz 0x00700A61
        if (c.eax == 0x8DC89B75u) goto loc_00700A1E;  // 00701AE7 jz 0x00700A1E
        if (c.eax == 0x8EF2AD7Cu) goto loc_00700B9A;  // 00701AF2 jz 0x00700B9A
        zf = c.eax == 0x900ED884u;  // 00701AF8 cmp eax, 0x900ED884
        goto loc_00700B98;  // 00701AFD jmp 0x00700B98
    }
    if (c.eax == 0x916AA46Cu) goto loc_00700B9A;  // 00701B07 jz 0x00700B9A
    if (c.eax == 0x93348A05u) goto loc_00700B4C;  // 00701B12 jz 0x00700B4C
    zf = c.eax == 0x93572AC3u;  // 00701B18 cmp eax, 0x93572AC3
    goto loc_00700A18;  // 00701B1D jmp 0x00700A18
loc_00701B22:
    if (c.eax <= 0x9A7145F5u) {  // 00701B27 jnbe 0x00701BDA
        if (c.eax == 0x9A7145F5u) goto loc_00700B4C;  // 00701B2D jz 0x00700B4C
        if (c.eax <= 0x97C82B3Du) {  // 00701B38 jnbe 0x00701B8D
            if (c.eax == 0x97C82B3Du) goto loc_00700B9A;  // 00701B3A jz 0x00700B9A
            if (c.eax <= 0x95EC6A8Du) {  // 00701B45 jnbe 0x00701B6D
                if (c.eax == 0x95EC6A8Du) goto loc_00700B9A;  // 00701B47 jz 0x00700B9A
                if (c.eax == 0x93C3CF6Cu) goto loc_00700B9A;  // 00701B52 jz 0x00700B9A
                if (c.eax == 0x94CE2DCBu) goto loc_00700B9A;  // 00701B5D jz 0x00700B9A
                zf = c.eax == 0x95B9EDC3u;  // 00701B63 cmp eax, 0x95B9EDC3
                goto loc_00700B98;  // 00701B68 jmp 0x00700B98
            }
            if (c.eax == 0x96F9883Fu) goto loc_00700B9A;  // 00701B72 jz 0x00700B9A
            if (c.eax == 0x976440C4u) goto loc_00700A1E;  // 00701B7D jz 0x00700A1E
            zf = c.eax == 0x97C730FDu;  // 00701B83 cmp eax, 0x97C730FD
            goto loc_00700EAA;  // 00701B88 jmp 0x00700EAA
        }
        if (c.eax <= 0x99CB8902u) {  // 00701B92 jnbe 0x00701BBA
            if (c.eax == 0x99CB8902u) goto loc_00700B9A;  // 00701B94 jz 0x00700B9A
            if (c.eax == 0x98B54D9Fu) goto loc_00700ACC;  // 00701B9F jz 0x00700ACC
            if (c.eax == 0x98D8D171u) goto loc_00700D41;  // 00701BAA jz 0x00700D41
            zf = c.eax == 0x99CA82D7u;  // 00701BB0 cmp eax, 0x99CA82D7
            goto loc_00700A18;  // 00701BB5 jmp 0x00700A18
        }
        if (c.eax == 0x99CCF0CCu) goto loc_00700B9A;  // 00701BBF jz 0x00700B9A
        if (c.eax == 0x9A44DF1Eu) goto loc_00700ACC;  // 00701BCA jz 0x00700ACC
        zf = c.eax == 0x9A652FCDu;  // 00701BD0 cmp eax, 0x9A652FCD
        goto loc_00700B98;  // 00701BD5 jmp 0x00700B98
    }
    if (c.eax <= 0x9EA0B5F9u) {  // 00701BDF jnbe 0x00701C34
        if (c.eax == 0x9EA0B5F9u) goto loc_00700ACC;  // 00701BE1 jz 0x00700ACC
        if (c.eax <= 0x9C1519ACu) {  // 00701BEC jnbe 0x00701C14
            if (c.eax == 0x9C1519ACu) goto loc_00700A1E;  // 00701BEE jz 0x00700A1E
            if (c.eax == 0x9AEC9C1Au) goto loc_00700B9A;  // 00701BF9 jz 0x00700B9A
            if (c.eax == 0x9AF3E4C4u) goto loc_00700B4C;  // 00701C04 jz 0x00700B4C
            zf = c.eax == 0x9C0E3C3Du;  // 00701C0A cmp eax, 0x9C0E3C3D
            goto loc_00700B98;  // 00701C0F jmp 0x00700B98
        }
        if (c.eax == 0x9CAD0B77u) goto loc_00700B9A;  // 00701C19 jz 0x00700B9A
        if (c.eax == 0x9DC74345u) goto loc_00700B4C;  // 00701C24 jz 0x00700B4C
        zf = c.eax == 0x9E8B61C4u;  // 00701C2A cmp eax, 0x9E8B61C4
        goto loc_00700A18;  // 00701C2F jmp 0x00700A18
    }
    if (c.eax <= 0x9FCB880Fu) {  // 00701C39 jnbe 0x00701C9A
        if (c.eax == 0x9FCB880Fu) goto loc_00700A1E;  // 00701C3B jz 0x00700A1E
        if (c.eax == 0x9ECCE58Au) goto loc_007009C4;  // 00701C46 jz 0x007009C4
        if (c.eax != 0x9EF08B23u) {  // 00701C51 jz 0x00701C5D
            zf = c.eax == 0x9F19950Cu;  // 00701C53 cmp eax, 0x9F19950C
            goto loc_00700A18;  // 00701C58 jmp 0x00700A18
        }
        c.eax = R32(c.esp + 0x8u);  // 00701C5D mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00701C63 jz 0x00701C6B
            W32(c.eax, 0x0u);  // 00701C65 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00701C6B mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00701C71 jz 0x00701C79
            W32(c.eax, 0x45E1B0u);  // 00701C73 mov dword ptr [eax], 0x45E1B0
        }
        c.eax = R32(c.esp + 0x10u);  // 00701C79 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00701C7F jz 0x00701C87
            W32(c.eax, 0x0u);  // 00701C81 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00701C87 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_00700BD2;  // 00701C8D jz 0x00700BD2
        W32(c.eax, 0x45E330u);  // 00701C93 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 00701C99 ret
    }
    if (c.eax == 0xA027AABFu) goto loc_00700B9A;  // 00701C9F jz 0x00700B9A
    zf = c.eax == 0xA066A2F6u;  // 00701CA5 cmp eax, 0xA066A2F6
    goto loc_00700A18;  // 00701CAA jmp 0x00700A18
loc_00701CAF:
    if (c.eax > 0xAFF9C3B8u) goto loc_00701E5E;  // 00701CB4 jnbe 0x00701E5E
    if (c.eax == 0xAFF9C3B8u) goto loc_00700ACC;  // 00701CBA jz 0x00700ACC
    if (c.eax > 0xA8CE4655u) goto loc_00701D7E;  // 00701CC5 jnbe 0x00701D7E
    if (c.eax == 0xA8CE4655u) goto loc_00700B9A;  // 00701CCB jz 0x00700B9A
    if (c.eax <= 0xA33A251Du) {  // 00701CD6 jnbe 0x00701D2B
        if (c.eax == 0xA33A251Du) goto loc_00700BD3;  // 00701CD8 jz 0x00700BD3
        if (c.eax <= 0xA22FA6BAu) {  // 00701CE3 jnbe 0x00701D0B
            if (c.eax == 0xA22FA6BAu) goto loc_00700ACC;  // 00701CE5 jz 0x00700ACC
            if (c.eax == 0xA171373Fu) goto loc_00700ACC;  // 00701CF0 jz 0x00700ACC
            if (c.eax == 0xA1763CC1u) goto loc_00700A1E;  // 00701CFB jz 0x00700A1E
            zf = c.eax == 0xA1930943u;  // 00701D01 cmp eax, 0xA1930943
            goto loc_00700B98;  // 00701D06 jmp 0x00700B98
        }
        if (c.eax == 0xA264FBF5u) goto loc_00700A1E;  // 00701D10 jz 0x00700A1E
        if (c.eax == 0xA287DC52u) goto loc_00700D41;  // 00701D1B jz 0x00700D41
        zf = c.eax == 0xA31C116Eu;  // 00701D21 cmp eax, 0xA31C116E
        goto loc_00700B98;  // 00701D26 jmp 0x00700B98
    }
    if (c.eax > 0xA58909FBu) goto loc_00701D5E;  // 00701D30 jnbe 0x00701D5E
    if (c.eax == 0xA58909FBu) goto loc_00700B9A;  // 00701D32 jz 0x00700B9A
    if (c.eax == 0xA3B8E90Eu) goto loc_00700ACC;  // 00701D3D jz 0x00700ACC
    if (c.eax == 0xA3D681E3u) goto loc_00700A1E;  // 00701D48 jz 0x00700A1E
    zf = c.eax == 0xA587F48Au;  // 00701D4E cmp eax, 0xA587F48A
loc_00701D53:
    if (!zf) goto loc_00700BD2;  // 00701D53 jnz 0x00700BD2
    goto loc_00700BD3;  // 00701D59 jmp 0x00700BD3
loc_00701D5E:
    if (c.eax == 0xA78B2C24u) goto loc_00701508;  // 00701D63 jz 0x00701508
    if (c.eax == 0xA7AD4A18u) goto loc_00700B9A;  // 00701D6E jz 0x00700B9A
    zf = c.eax == 0xA8CD6CB7u;  // 00701D74 cmp eax, 0xA8CD6CB7
    goto loc_00700B98;  // 00701D79 jmp 0x00700B98
loc_00701D7E:
    if (c.eax <= 0xAD6D6FD5u) {  // 00701D83 jnbe 0x00701DD8
        if (c.eax == 0xAD6D6FD5u) goto loc_00700B9A;  // 00701D85 jz 0x00700B9A
        if (c.eax <= 0xABC1DF0Au) {  // 00701D90 jnbe 0x00701DB8
            if (c.eax == 0xABC1DF0Au) goto loc_00700B9A;  // 00701D92 jz 0x00700B9A
            if (c.eax == 0xAA35A0B5u) goto loc_00700B9A;  // 00701D9D jz 0x00700B9A
            if (c.eax == 0xAA3CDDDEu) goto loc_00700D41;  // 00701DA8 jz 0x00700D41
            zf = c.eax == 0xAA7E54B7u;  // 00701DAE cmp eax, 0xAA7E54B7
            goto loc_00700B98;  // 00701DB3 jmp 0x00700B98
        }
        if (c.eax == 0xAC835695u) goto loc_00700D41;  // 00701DBD jz 0x00700D41
        if (c.eax == 0xAC91E5FBu) goto loc_00700B9A;  // 00701DC8 jz 0x00700B9A
        zf = c.eax == 0xAC9B3DFBu;  // 00701DCE cmp eax, 0xAC9B3DFB
        goto loc_00700B98;  // 00701DD3 jmp 0x00700B98
    }
    if (c.eax <= 0xAEE44119u) {  // 00701DDD jnbe 0x00701E3E
        if (c.eax == 0xAEE44119u) goto loc_00701508;  // 00701DDF jz 0x00701508
        if (c.eax == 0xAD8F34A0u) goto loc_00700B9A;  // 00701DEA jz 0x00700B9A
        if (c.eax != 0xAEAE4E0Bu) {  // 00701DF5 jz 0x00701E01
            zf = c.eax == 0xAEB1527Du;  // 00701DF7 cmp eax, 0xAEB1527D
            goto loc_00700B46;  // 00701DFC jmp 0x00700B46
        }
        c.eax = R32(c.esp + 0x8u);  // 00701E01 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00701E07 jz 0x00701E0F
            W32(c.eax, 0x0u);  // 00701E09 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00701E0F mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00701E15 jz 0x00701E1D
            W32(c.eax, 0x45E2D0u);  // 00701E17 mov dword ptr [eax], 0x45E2D0
        }
        c.eax = R32(c.esp + 0x10u);  // 00701E1D mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00701E23 jz 0x00701E2B
            W32(c.eax, 0x0u);  // 00701E25 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00701E2B mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_00700BD2;  // 00701E31 jz 0x00700BD2
        W32(c.eax, 0x45E330u);  // 00701E37 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 00701E3D ret
    }
    if (c.eax == 0xAEE61F94u) goto loc_00700A1E;  // 00701E43 jz 0x00700A1E
    if (c.eax == 0xAF6FD78Fu) goto loc_00700A61;  // 00701E4E jz 0x00700A61
    zf = c.eax == 0xAFF32D79u;  // 00701E54 cmp eax, 0xAFF32D79
    goto loc_00700A18;  // 00701E59 jmp 0x00700A18
loc_00701E5E:
    if (c.eax <= 0xB7C14635u) {  // 00701E63 jnbe 0x00701F16
        if (c.eax == 0xB7C14635u) goto loc_00700B4C;  // 00701E69 jz 0x00700B4C
        if (c.eax <= 0xB3845CC4u) {  // 00701E74 jnbe 0x00701EC9
            if (c.eax == 0xB3845CC4u) goto loc_00700ACC;  // 00701E76 jz 0x00700ACC
            if (c.eax <= 0xB217897Fu) {  // 00701E81 jnbe 0x00701EA9
                if (c.eax == 0xB217897Fu) goto loc_007017AF;  // 00701E83 jz 0x007017AF
                if (c.eax == 0xB0996BDCu) goto loc_007009C4;  // 00701E8E jz 0x007009C4
                if (c.eax == 0xB13F0C5Eu) goto loc_00700A1E;  // 00701E99 jz 0x00700A1E
                zf = c.eax == 0xB1812439u;  // 00701E9F cmp eax, 0xB1812439
                goto loc_00700B46;  // 00701EA4 jmp 0x00700B46
            }
            if (c.eax == 0xB2F8556Fu) goto loc_00700D41;  // 00701EAE jz 0x00700D41
            if (c.eax == 0xB31E91B0u) goto loc_00700B9A;  // 00701EB9 jz 0x00700B9A
            zf = c.eax == 0xB330B301u;  // 00701EBF cmp eax, 0xB330B301
            goto loc_00700B98;  // 00701EC4 jmp 0x00700B98
        }
        if (c.eax <= 0xB5EF42C3u) {  // 00701ECE jnbe 0x00701EF6
            if (c.eax == 0xB5EF42C3u) goto loc_00700B9A;  // 00701ED0 jz 0x00700B9A
            if (c.eax == 0xB42C3B83u) goto loc_00700B9A;  // 00701EDB jz 0x00700B9A
            if (c.eax == 0xB5B3A1F8u) goto loc_00700B9A;  // 00701EE6 jz 0x00700B9A
            zf = c.eax == 0xB5EA7CDFu;  // 00701EEC cmp eax, 0xB5EA7CDF
            goto loc_00700B98;  // 00701EF1 jmp 0x00700B98
        }
        if (c.eax == 0xB61A7388u) goto loc_00700B9A;  // 00701EFB jz 0x00700B9A
        if (c.eax == 0xB66101F1u) goto loc_00700B9A;  // 00701F06 jz 0x00700B9A
        zf = c.eax == 0xB6ABDC5Eu;  // 00701F0C cmp eax, 0xB6ABDC5E
        goto loc_00700A18;  // 00701F11 jmp 0x00700A18
    }
    if (c.eax <= 0xB8E86881u) {  // 00701F1B jnbe 0x00701F70
        if (c.eax == 0xB8E86881u) goto loc_00700B4C;  // 00701F1D jz 0x00700B4C
        if (c.eax <= 0xB8847B26u) {  // 00701F28 jnbe 0x00701F50
            if (c.eax == 0xB8847B26u) goto loc_00700A1E;  // 00701F2A jz 0x00700A1E
            if (c.eax == 0xB7F3F874u) goto loc_00700EB0;  // 00701F35 jz 0x00700EB0
            if (c.eax == 0xB873524Fu) goto loc_00700ACC;  // 00701F40 jz 0x00700ACC
            zf = c.eax == 0xB8826C68u;  // 00701F46 cmp eax, 0xB8826C68
            goto loc_00700B98;  // 00701F4B jmp 0x00700B98
        }
        if (c.eax == 0xB89AEC99u) goto loc_00701443;  // 00701F55 jz 0x00701443
        if (c.eax == 0xB8B83CDCu) goto loc_00701508;  // 00701F60 jz 0x00701508
        zf = c.eax == 0xB8CA1C8Cu;  // 00701F66 cmp eax, 0xB8CA1C8C
        goto loc_00700B98;  // 00701F6B jmp 0x00700B98
    }
    if (c.eax <= 0xBB50E708u) {  // 00701F75 jnbe 0x00701F9D
        if (c.eax == 0xBB50E708u) goto loc_00700EB0;  // 00701F77 jz 0x00700EB0
        if (c.eax == 0xB8EAFADDu) goto loc_00700A1E;  // 00701F82 jz 0x00700A1E
        if (c.eax == 0xB9766E80u) goto loc_007017AF;  // 00701F8D jz 0x007017AF
        zf = c.eax == 0xBAD1EF6Du;  // 00701F93 cmp eax, 0xBAD1EF6D
        goto loc_00700EAA;  // 00701F98 jmp 0x00700EAA
    }
    if (c.eax == 0xBB86CAB1u) goto loc_00700B9A;  // 00701FA2 jz 0x00700B9A
    zf = c.eax == 0xBE149B8Cu;  // 00701FA8 cmp eax, 0xBE149B8C
    goto loc_00700AC6;  // 00701FAD jmp 0x00700AC6
loc_00701FB2:
    if (c.eax > 0xDD7E1820u) goto loc_00702341;  // 00701FB7 jnbe 0x00702341
    if (c.eax == 0xDD7E1820u) goto loc_00700B9A;  // 00701FBD jz 0x00700B9A
    if (c.eax > 0xCC043125u) goto loc_007021ED;  // 00701FC8 jnbe 0x007021ED
    if (c.eax == 0xCC043125u) goto loc_00700A61;  // 00701FCE jz 0x00700A61
    if (c.eax > 0xC4A03F16u) goto loc_007020D0;  // 00701FD9 jnbe 0x007020D0
    if (c.eax == 0xC4A03F16u) goto loc_007009C4;  // 00701FDF jz 0x007009C4
    if (c.eax <= 0xC0F54BD2u) {  // 00701FEA jnbe 0x0070203F
        if (c.eax == 0xC0F54BD2u) goto loc_00700D41;  // 00701FEC jz 0x00700D41
        if (c.eax <= 0xBFC60F36u) {  // 00701FF7 jnbe 0x0070201F
            if (c.eax == 0xBFC60F36u) goto loc_00700EB0;  // 00701FF9 jz 0x00700EB0
            if (c.eax == 0xBE944753u) goto loc_00700D41;  // 00702004 jz 0x00700D41
            if (c.eax == 0xBF1ECAAAu) goto loc_00700A1E;  // 0070200F jz 0x00700A1E
            zf = c.eax == 0xBF9DC6E4u;  // 00702015 cmp eax, 0xBF9DC6E4
            goto loc_00700B98;  // 0070201A jmp 0x00700B98
        }
        if (c.eax == 0xC07C63AAu) goto loc_00700B9A;  // 00702024 jz 0x00700B9A
        if (c.eax == 0xC0BB2676u) goto loc_00700D41;  // 0070202F jz 0x00700D41
        zf = c.eax == 0xC0F54BD1u;  // 00702035 cmp eax, 0xC0F54BD1
        goto loc_00700D3B;  // 0070203A jmp 0x00700D3B
    }
    if (c.eax > 0xC25F482Cu) goto loc_00702072;  // 00702044 jnbe 0x00702072
    if (c.eax == 0xC25F482Cu) goto loc_00700A1E;  // 00702046 jz 0x00700A1E
    if (c.eax == 0xC0F54BD3u) goto loc_00700D41;  // 00702051 jz 0x00700D41
    if (c.eax == 0xC0F54BD4u) goto loc_00700D41;  // 0070205C jz 0x00700D41
    zf = c.eax == 0xC17829FBu;  // 00702062 cmp eax, 0xC17829FB
loc_00702067:
    if (!zf) goto loc_00700BD2;  // 00702067 jnz 0x00700BD2
    goto loc_00701508;  // 0070206D jmp 0x00701508
loc_00702072:
    if (c.eax == 0xC271A9CFu) goto loc_00700A1E;  // 00702077 jz 0x00700A1E
    if (c.eax == 0xC3F4BDFCu) goto loc_00701508;  // 00702082 jz 0x00701508
    if (c.eax != 0xC4813666u) goto loc_00700BD2;  // 0070208D jnz 0x00700BD2
    c.eax = R32(c.esp + 0x8u);  // 00702093 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00702099 jz 0x007020A1
        W32(c.eax, 0x0u);  // 0070209B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007020A1 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007020A7 jz 0x007020AF
        W32(c.eax, 0x458EF0u);  // 007020A9 mov dword ptr [eax], 0x458EF0
    }
    c.eax = R32(c.esp + 0x10u);  // 007020AF mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007020B5 jz 0x007020BD
        W32(c.eax, 0x0u);  // 007020B7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007020BD mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 007020C3 jz 0x00700BD2
    W32(c.eax, 0x458F20u);  // 007020C9 mov dword ptr [eax], 0x458F20
    return Ret(c);  // 007020CF ret
loc_007020D0:
    if (c.eax <= 0xC8B638D8u) {  // 007020D5 jnbe 0x00702167
        if (c.eax == 0xC8B638D8u) goto loc_00700ACC;  // 007020DB jz 0x00700ACC
        if (c.eax <= 0xC548BCB7u) {  // 007020E6 jnbe 0x00702147
            if (c.eax == 0xC548BCB7u) goto loc_007009C4;  // 007020E8 jz 0x007009C4
            if (c.eax != 0xC511E266u) {  // 007020F3 jz 0x0070210A
                if (c.eax == 0xC51219A9u) goto loc_00700A61;  // 007020FA jz 0x00700A61
                zf = c.eax == 0xC5121AEEu;  // 00702100 cmp eax, 0xC5121AEE
                goto loc_007009BE;  // 00702105 jmp 0x007009BE
            }
            c.eax = R32(c.esp + 0x8u);  // 0070210A mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00702110 jz 0x00702118
                W32(c.eax, 0x0u);  // 00702112 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00702118 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 0070211E jz 0x00702126
                W32(c.eax, 0x458F30u);  // 00702120 mov dword ptr [eax], 0x458F30
            }
            c.eax = R32(c.esp + 0x10u);  // 00702126 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 0070212C jz 0x00702134
                W32(c.eax, 0x0u);  // 0070212E mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00702134 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00700BD2;  // 0070213A jz 0x00700BD2
            W32(c.eax, 0x458EC0u);  // 00702140 mov dword ptr [eax], 0x458EC0
            return Ret(c);  // 00702146 ret
        }
        if (c.eax == 0xC54B0523u) goto loc_00700D41;  // 0070214C jz 0x00700D41
        if (c.eax == 0xC6C08C3Fu) goto loc_00700B9A;  // 00702157 jz 0x00700B9A
        zf = c.eax == 0xC786FA48u;  // 0070215D cmp eax, 0xC786FA48
        goto loc_00700B98;  // 00702162 jmp 0x00700B98
    }
    if (c.eax <= 0xCAEBA6A6u) {  // 0070216C jnbe 0x00702194
        if (c.eax == 0xCAEBA6A6u) goto loc_00700EB0;  // 0070216E jz 0x00700EB0
        if (c.eax == 0xC8B639CEu) goto loc_00700ACC;  // 00702179 jz 0x00700ACC
        if (c.eax == 0xC8CE86D6u) goto loc_00700D41;  // 00702184 jz 0x00700D41
        zf = c.eax == 0xC904BB71u;  // 0070218A cmp eax, 0xC904BB71
        goto loc_00700B98;  // 0070218F jmp 0x00700B98
    }
    if (c.eax == 0xCBA2ABE2u) goto loc_007021B0;  // 00702199 jz 0x007021B0
    if (c.eax == 0xCBFBA6D8u) goto loc_00700B9A;  // 007021A0 jz 0x00700B9A
    zf = c.eax == 0xCBFFAC0Du;  // 007021A6 cmp eax, 0xCBFFAC0D
    goto loc_00700EAA;  // 007021AB jmp 0x00700EAA
loc_007021B0:
    c.eax = R32(c.esp + 0x8u);  // 007021B0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007021B6 jz 0x007021BE
        W32(c.eax, 0x0u);  // 007021B8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007021BE mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007021C4 jz 0x007021CC
        W32(c.eax, 0x4E9BC0u);  // 007021C6 mov dword ptr [eax], 0x4E9BC0
    }
    c.eax = R32(c.esp + 0x10u);  // 007021CC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007021D2 jz 0x007021DA
        W32(c.eax, 0x0u);  // 007021D4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007021DA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00700BD2;  // 007021E0 jz 0x00700BD2
    W32(c.eax, 0x4E9AA0u);  // 007021E6 mov dword ptr [eax], 0x4E9AA0
    return Ret(c);  // 007021EC ret
loc_007021ED:
    if (c.eax <= 0xD57E151Du) {  // 007021F2 jnbe 0x007022A5
        if (c.eax == 0xD57E151Du) goto loc_00700D41;  // 007021F8 jz 0x00700D41
        if (c.eax <= 0xCF1E52A5u) {  // 00702203 jnbe 0x00702258
            if (c.eax == 0xCF1E52A5u) goto loc_00700A61;  // 00702205 jz 0x00700A61
            if (c.eax <= 0xCD84C908u) {  // 00702210 jnbe 0x00702238
                if (c.eax == 0xCD84C908u) goto loc_00700B9A;  // 00702212 jz 0x00700B9A
                if (c.eax == 0xCC045C84u) goto loc_007017AF;  // 0070221D jz 0x007017AF
                if (c.eax == 0xCC2BACA1u) goto loc_00700A1E;  // 00702228 jz 0x00700A1E
                zf = c.eax == 0xCC9734DCu;  // 0070222E cmp eax, 0xCC9734DC
                goto loc_00700A5B;  // 00702233 jmp 0x00700A5B
            }
            if (c.eax == 0xCE29C482u) goto loc_00700B9A;  // 0070223D jz 0x00700B9A
            if (c.eax == 0xCE8A66F4u) goto loc_00700ACC;  // 00702248 jz 0x00700ACC
            zf = c.eax == 0xCF1554D2u;  // 0070224E cmp eax, 0xCF1554D2
            goto loc_00700A5B;  // 00702253 jmp 0x00700A5B
        }
        if (c.eax <= 0xD4D42A1Du) {  // 0070225D jnbe 0x00702285
            if (c.eax == 0xD4D42A1Du) goto loc_00700D41;  // 0070225F jz 0x00700D41
            if (c.eax == 0xCF846B4Au) goto loc_00700A1E;  // 0070226A jz 0x00700A1E
            if (c.eax == 0xD1C52A4Fu) goto loc_00700A1E;  // 00702275 jz 0x00700A1E
            zf = c.eax == 0xD4133AF2u;  // 0070227B cmp eax, 0xD4133AF2
            goto loc_00700B98;  // 00702280 jmp 0x00700B98
        }
        if (c.eax == 0xD5039844u) goto loc_00700D41;  // 0070228A jz 0x00700D41
        if (c.eax == 0xD50635C7u) goto loc_00700D41;  // 00702295 jz 0x00700D41
        zf = c.eax == 0xD553F35Au;  // 0070229B cmp eax, 0xD553F35A
        goto loc_00700B98;  // 007022A0 jmp 0x00700B98
    }
    if (c.eax <= 0xD91B375Du) {  // 007022AA jnbe 0x007022FF
        if (c.eax == 0xD91B375Du) goto loc_007017AF;  // 007022AC jz 0x007017AF
        if (c.eax <= 0xD82F7174u) {  // 007022B7 jnbe 0x007022DF
            if (c.eax == 0xD82F7174u) goto loc_00700EB0;  // 007022B9 jz 0x00700EB0
            if (c.eax == 0xD66DCF8Cu) goto loc_00700B9A;  // 007022C4 jz 0x00700B9A
            if (c.eax == 0xD6EAFAD9u) goto loc_00700A1E;  // 007022CF jz 0x00700A1E
            zf = c.eax == 0xD70ABFB1u;  // 007022D5 cmp eax, 0xD70ABFB1
            goto loc_00700A18;  // 007022DA jmp 0x00700A18
        }
        if (c.eax == 0xD850F89Eu) goto loc_00701508;  // 007022E4 jz 0x00701508
        if (c.eax == 0xD8DBB2BBu) goto loc_00700A1E;  // 007022EF jz 0x00700A1E
        zf = c.eax == 0xD8E13E71u;  // 007022F5 cmp eax, 0xD8E13E71
        goto loc_00700D3B;  // 007022FA jmp 0x00700D3B
    }
    if (c.eax <= 0xDBCF23C0u) {  // 00702304 jnbe 0x0070232C
        if (c.eax == 0xDBCF23C0u) goto loc_00700D41;  // 00702306 jz 0x00700D41
        if (c.eax == 0xD91E5C5Bu) goto loc_00700A1E;  // 00702311 jz 0x00700A1E
        if (c.eax == 0xD952B5CFu) goto loc_00700A61;  // 0070231C jz 0x00700A61
        zf = c.eax == 0xDA24DBE7u;  // 00702322 cmp eax, 0xDA24DBE7
        goto loc_00700A5B;  // 00702327 jmp 0x00700A5B
    }
    if (c.eax == 0xDC26B4C4u) goto loc_00700D41;  // 00702331 jz 0x00700D41
    zf = c.eax == 0xDCE273FBu;  // 00702337 cmp eax, 0xDCE273FB
    goto loc_00700EAA;  // 0070233C jmp 0x00700EAA
loc_00702341:
    if (c.eax <= 0xEC05B8E0u) {  // 00702346 jnbe 0x00702535
        if (c.eax == 0xEC05B8E0u) goto loc_00700A1E;  // 0070234C jz 0x00700A1E
        if (c.eax <= 0xE2A39A33u) {  // 00702357 jnbe 0x0070244C
            if (c.eax == 0xE2A39A33u) goto loc_007009C4;  // 0070235D jz 0x007009C4
            if (c.eax <= 0xE0854EEFu) {  // 00702368 jnbe 0x007023FF
                if (c.eax == 0xE0854EEFu) goto loc_00700B9A;  // 0070236E jz 0x00700B9A
                if (c.eax <= 0xDEDBF624u) {  // 00702379 jnbe 0x007023A1
                    if (c.eax == 0xDEDBF624u) goto loc_00700D41;  // 0070237B jz 0x00700D41
                    if (c.eax == 0xDDFA2C42u) goto loc_00700D41;  // 00702386 jz 0x00700D41
                    if (c.eax == 0xDE065107u) goto loc_00700B9A;  // 00702391 jz 0x00700B9A
                    zf = c.eax == 0xDECA7F50u;  // 00702397 cmp eax, 0xDECA7F50
                    goto loc_007009BE;  // 0070239C jmp 0x007009BE
                }
                if (c.eax == 0xDF09FD77u) goto loc_00700ACC;  // 007023A6 jz 0x00700ACC
                if (c.eax == 0xDFE2186Cu) goto loc_00700A1E;  // 007023B1 jz 0x00700A1E
                if (c.eax != 0xE057503Bu) goto loc_00700BD2;  // 007023BC jnz 0x00700BD2
                c.eax = R32(c.esp + 0x8u);  // 007023C2 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 007023C8 jz 0x007023D0
                    W32(c.eax, 0x0u);  // 007023CA mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 007023D0 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 007023D6 jz 0x007023DE
                    W32(c.eax, 0x458F30u);  // 007023D8 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 007023DE mov eax, [esp+0x10]
                if (c.eax != 0) {  // 007023E4 jz 0x007023EC
                    W32(c.eax, 0x0u);  // 007023E6 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 007023EC mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_00700BD2;  // 007023F2 jz 0x00700BD2
                W32(c.eax, 0x458EC0u);  // 007023F8 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 007023FE ret
            }
            if (c.eax <= 0xE104FD5Cu) {  // 00702404 jnbe 0x0070242C
                if (c.eax == 0xE104FD5Cu) goto loc_007009C4;  // 00702406 jz 0x007009C4
                if (c.eax == 0xE0B632E1u) goto loc_00700B4C;  // 00702411 jz 0x00700B4C
                if (c.eax == 0xE0B632E2u) goto loc_00700B4C;  // 0070241C jz 0x00700B4C
                zf = c.eax == 0xE0E46B1Du;  // 00702422 cmp eax, 0xE0E46B1D
                goto loc_00700A18;  // 00702427 jmp 0x00700A18
            }
            if (c.eax == 0xE223AAD3u) goto loc_00700B9A;  // 00702431 jz 0x00700B9A
            if (c.eax == 0xE223C6AAu) goto loc_00700ACC;  // 0070243C jz 0x00700ACC
            zf = c.eax == 0xE29137E5u;  // 00702442 cmp eax, 0xE29137E5
            goto loc_00700D3B;  // 00702447 jmp 0x00700D3B
        }
        if (c.eax <= 0xE5F891D2u) {  // 00702451 jnbe 0x007024E8
            if (c.eax == 0xE5F891D2u) goto loc_00700B9A;  // 00702457 jz 0x00700B9A
            if (c.eax <= 0xE33CB884u) {  // 00702462 jnbe 0x007024C8
                if (c.eax == 0xE33CB884u) goto loc_00700A1E;  // 00702464 jz 0x00700A1E
                if (c.eax == 0xE2C9CCDDu) goto loc_00700B9A;  // 0070246F jz 0x00700B9A
                if (c.eax == 0xE2E8D8A5u) goto loc_007017AF;  // 0070247A jz 0x007017AF
                if (c.eax != 0xE337F297u) goto loc_00700BD2;  // 00702485 jnz 0x00700BD2
                c.eax = R32(c.esp + 0x8u);  // 0070248B mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00702491 jz 0x00702499
                    W32(c.eax, 0x0u);  // 00702493 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00702499 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0070249F jz 0x007024A7
                    W32(c.eax, 0x45E210u);  // 007024A1 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 007024A7 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 007024AD jz 0x007024B5
                    W32(c.eax, 0x0u);  // 007024AF mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 007024B5 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_00700BD2;  // 007024BB jz 0x00700BD2
                W32(c.eax, 0x45E330u);  // 007024C1 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 007024C7 ret
            }
            if (c.eax == 0xE5A4FA17u) goto loc_00700B9A;  // 007024CD jz 0x00700B9A
            if (c.eax == 0xE5D3774Fu) goto loc_00700A1E;  // 007024D8 jz 0x00700A1E
            zf = c.eax == 0xE5D3A68Du;  // 007024DE cmp eax, 0xE5D3A68D
            goto loc_00700A18;  // 007024E3 jmp 0x00700A18
        }
        if (c.eax <= 0xE86F599Au) {  // 007024ED jnbe 0x00702515
            if (c.eax == 0xE86F599Au) goto loc_00700A1E;  // 007024EF jz 0x00700A1E
            if (c.eax == 0xE64E2D54u) goto loc_00700D41;  // 007024FA jz 0x00700D41
            if (c.eax == 0xE6F61FA4u) goto loc_00700A1E;  // 00702505 jz 0x00700A1E
            zf = c.eax == 0xE6F61FA7u;  // 0070250B cmp eax, 0xE6F61FA7
            goto loc_00700A18;  // 00702510 jmp 0x00700A18
        }
        if (c.eax == 0xEA4A313Au) goto loc_00700B9A;  // 0070251A jz 0x00700B9A
        if (c.eax == 0xEC02FC10u) goto loc_00700A1E;  // 00702525 jz 0x00700A1E
        zf = c.eax == 0xEC03A0C6u;  // 0070252B cmp eax, 0xEC03A0C6
        goto loc_00700A18;  // 00702530 jmp 0x00700A18
    }
    if (c.eax <= 0xEF260D98u) {  // 0070253A jnbe 0x007025ED
        if (c.eax == 0xEF260D98u) goto loc_007009C4;  // 00702540 jz 0x007009C4
        if (c.eax <= 0xEC5D0F65u) {  // 0070254B jnbe 0x007025A0
            if (c.eax == 0xEC5D0F65u) goto loc_00700B9A;  // 0070254D jz 0x00700B9A
            if (c.eax <= 0xEC0B8919u) {  // 00702558 jnbe 0x00702580
                if (c.eax == 0xEC0B8919u) goto loc_00700A1E;  // 0070255A jz 0x00700A1E
                if (c.eax == 0xEC070BE6u) goto loc_00700B9A;  // 00702565 jz 0x00700B9A
                if (c.eax == 0xEC099BBCu) goto loc_00700A1E;  // 00702570 jz 0x00700A1E
                zf = c.eax == 0xEC0A1800u;  // 00702576 cmp eax, 0xEC0A1800
                goto loc_00700AC6;  // 0070257B jmp 0x00700AC6
            }
            if (c.eax == 0xEC0BD591u) goto loc_00700A1E;  // 00702585 jz 0x00700A1E
            if (c.eax == 0xEC299128u) goto loc_00700D41;  // 00702590 jz 0x00700D41
            zf = c.eax == 0xEC2BCFDDu;  // 00702596 cmp eax, 0xEC2BCFDD
            goto loc_00700A18;  // 0070259B jmp 0x00700A18
        }
        if (c.eax <= 0xEE367AFAu) {  // 007025A5 jnbe 0x007025CD
            if (c.eax == 0xEE367AFAu) goto loc_00700B9A;  // 007025A7 jz 0x00700B9A
            if (c.eax == 0xED4F70C4u) goto loc_00700D41;  // 007025B2 jz 0x00700D41
            if (c.eax == 0xED6F4CCCu) goto loc_00700D41;  // 007025BD jz 0x00700D41
            zf = c.eax == 0xEDC6DDD3u;  // 007025C3 cmp eax, 0xEDC6DDD3
            goto loc_00701390;  // 007025C8 jmp 0x00701390
        }
        if (c.eax == 0xEE885A52u) goto loc_00700B9A;  // 007025D2 jz 0x00700B9A
        if (c.eax == 0xEEAD8089u) goto loc_00700A61;  // 007025DD jz 0x00700A61
        zf = c.eax == 0xEEADF3F2u;  // 007025E3 cmp eax, 0xEEADF3F2
        goto loc_00700A5B;  // 007025E8 jmp 0x00700A5B
    }
    if (c.eax <= 0xF8CB7452u) {  // 007025F2 jnbe 0x00702647
        if (c.eax == 0xF8CB7452u) goto loc_00700A1E;  // 007025F4 jz 0x00700A1E
        if (c.eax <= 0xF56955A1u) {  // 007025FF jnbe 0x00702627
            if (c.eax == 0xF56955A1u) goto loc_00700B9A;  // 00702601 jz 0x00700B9A
            if (c.eax == 0xEF6522F9u) goto loc_00700A61;  // 0070260C jz 0x00700A61
            if (c.eax == 0xF203DF5Eu) goto loc_00700A1E;  // 00702617 jz 0x00700A1E
            zf = c.eax == 0xF3B8DCE5u;  // 0070261D cmp eax, 0xF3B8DCE5
            goto loc_00700B98;  // 00702622 jmp 0x00700B98
        }
        if (c.eax == 0xF866EE80u) goto loc_00700A61;  // 0070262C jz 0x00700A61
        if (c.eax == 0xF895A04Cu) goto loc_00700B9A;  // 00702637 jz 0x00700B9A
        zf = c.eax == 0xF8B8E073u;  // 0070263D cmp eax, 0xF8B8E073
        goto loc_00702067;  // 00702642 jmp 0x00702067
    }
    if (c.eax <= 0xFD2768EAu) {  // 0070264C jnbe 0x00702674
        if (c.eax == 0xFD2768EAu) goto loc_00700B09;  // 0070264E jz 0x00700B09
        if (c.eax == 0xFA79D674u) goto loc_00700EB0;  // 00702659 jz 0x00700EB0
        if (c.eax == 0xFA9A8384u) goto loc_00700B9A;  // 00702664 jz 0x00700B9A
        zf = c.eax == 0xFBAC8485u;  // 0070266A cmp eax, 0xFBAC8485
        goto loc_00700B98;  // 0070266F jmp 0x00700B98
    }
    if (c.eax == 0xFD6181BDu) goto loc_00700B9A;  // 00702679 jz 0x00700B9A
    zf = c.eax == 0xFF7C2A57u;  // 0070267F cmp eax, 0xFF7C2A57
    goto loc_00700A18;  // 00702684 jmp 0x00700A18
}

// BroLvl_mons1_ScrEnt_GetTarget_script_sound_IsDefined (007064B0): calls ScrCall_ScrEnt_GetTarget, ScrField_script_sound_IsDefined, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_mons1_ScrEnt_GetTarget_script_sound_IsDefined(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 007064B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007064B6 push 0xFFFFFFFF
    Push(c, 0x36279Au);  // 007064B8 push 0x36279A
    Push(c, c.eax);  // 007064BD push eax
    W32(c.fs_base, c.esp);  // 007064BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xD4u;  // 007064C5 sub esp, 0xD4
    Push(c, c.ebx);  // 007064CB push ebx
    Push(c, c.ebp);  // 007064CC push ebp
    Push(c, c.esi);  // 007064CD push esi
    Push(c, c.edi);  // 007064CE push edi
    c.eax = c.esp + 0x10u;  // 007064CF lea eax, [esp+0x10]
    Push(c, c.eax);  // 007064D3 push eax
    c.ecx = c.esp + 0xF8u;  // 007064D4 lea ecx, [esp+0xF8]
    CallAt(c, 0x00119E50, 0x007064E0);  // 007064DB call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 007064E3 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 007064E7 setz bl
    CallAt(c, 0x0011D640, 0x007064EF);  // 007064EA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00706C19;  // 007064F1 jnz 0x00706C19
    c.ebp = R32(c.esp + 0xF4u);  // 007064F7 mov ebp, [esp+0xF4]
    Push(c, c.ecx);  // 007064FE push ecx
    c.eax = c.esp;  // 007064FF mov eax, esp
    c.ecx = c.esp + 0x2Bu;  // 00706501 lea ecx, [esp+0x2B]
    W32(c.esp + 0x40u, c.esp);  // 00706505 mov [esp+0x40], esp
    Push(c, c.ecx);  // 00706509 push ecx
    W32(c.eax, c.ebp);  // 0070650A mov [eax], ebp
    CallAt(c, 0x00190730, 0x00706511);  // 0070650C call 0x00190730
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00706511 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00706513 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00706C19;  // 00706518 jz 0x00706C19
    c.edx = c.esp + 0x80u;  // 0070651E lea edx, [esp+0x80]
    Push(c, c.ebp);  // 00706525 push ebp
    Push(c, c.edx);  // 00706526 push edx
    CallAt(c, R32(0x922B20u), 0x0070652D);  // 00706527 call [0x00922B20]
    c.edi = R32(c.eax);  // 0070652D mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0070652F mov ebx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00706532 mov eax, [eax+0x08]
    Push(c, c.ebp);  // 00706535 push ebp
    W32(c.esp + 0x88u, c.eax);  // 00706536 mov [esp+0x88], eax
    CallAt(c, 0x0011DB20, 0x00706542);  // 0070653D call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 00706542 add esp, 0x0C
    if (c.eax == 0) {  // 00706547 jnz 0x0070654E
        c.eax = 0x922E94u;  // 00706549 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0070654E push 0x1CD93
    c.ecx = c.eax;  // 00706553 mov ecx, eax
    CallAt(c, 0x00602A40, 0x0070655A);  // 00706555 call 0x00602A40
    c.esi = c.eax;  // 0070655A mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0070655C mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00706561 jnbe 0x0070656E
        Push(c, 0x4u);  // 00706563 push 0x04
        Push(c, 0x1u);  // 00706565 push 0x01
        c.ecx = c.esi;  // 00706567 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x0070656E);  // 00706569 call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 0070656E mov eax, [esi]
    c.ecx = R32(c.esp + 0x7Cu);  // 00706570 mov ecx, [esp+0x7C]
    W32(c.eax, c.edi);  // 00706574 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 00706576 mov [eax+0x04], ebx
    c.edx = c.esp + 0x10u;  // 00706579 lea edx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 0070657D mov [eax+0x08], ecx
    Push(c, c.edx);  // 00706580 push edx
    c.ecx = c.esp + 0xF8u;  // 00706581 lea ecx, [esp+0xF8]
    CallAt(c, 0x00119E50, 0x0070658D);  // 00706588 call 0x00119E50
    Push(c, 0x0u);  // 0070658D push 0x00
    Push(c, 0x0u);  // 0070658F push 0x00
    Push(c, 0x0u);  // 00706591 push 0x00
    Push(c, 0xD786B4Cu);  // 00706593 push 0xD786B4C
    Push(c, c.eax);  // 00706598 push eax
    W32(c.esp + 0x100u, 0x0u);  // 00706599 mov dword ptr [esp+0x100], 0x00
    CallAt(c, R32(0x9221C4u), 0x007065AA);  // 007065A4 call [0x009221C4]
    c.ebx = c.eax;  // 007065AA mov ebx, eax
    c.esp = c.esp + 0x14u;  // 007065AC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007065AF lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.ebx);  // 007065B3 mov [esp+0x14], ebx
    W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007065B7 mov dword ptr [esp+0xEC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007065C7);  // 007065C2 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 007065C7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 007065CF push ebx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007065D0 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007065D6 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007065DC movss [esp+0x24], xmm0
    CallAt(c, R32(0x922214u), 0x007065E8);  // 007065E2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007065E8 add esp, 0x04
    if (c.eax == 0) goto loc_00706BE3;  // 007065ED jz 0x00706BE3
    goto loc_00706600;  // 007065F3 jmp 0x00706600
loc_007065F5:
    c.ebx = R32(c.esp + 0x14u);  // 007065F5 mov ebx, [esp+0x14]
    c.esp = c.esp;  // 007065F9 lea esp, [esp]
loc_00706600:
    Push(c, c.ebp);  // 00706600 push ebp
    CallAt(c, 0x0011DB20, 0x00706606);  // 00706601 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00706606 add esp, 0x04
    if (c.eax == 0) {  // 0070660B jnz 0x00706612
        c.eax = 0x922E94u;  // 0070660D mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00706612 push 0x1CD93
    c.ecx = c.eax;  // 00706617 mov ecx, eax
    CallAt(c, 0x00602A40, 0x0070661E);  // 00706619 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 0070661E mov esi, [eax+0x08]
    Push(c, c.ebp);  // 00706621 push ebp
    CallAt(c, 0x0011DB20, 0x00706627);  // 00706622 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00706627 add esp, 0x04
    if (c.eax == 0) {  // 0070662C jnz 0x00706633
        c.eax = 0x922E94u;  // 0070662E mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00706633 push 0x1CD93
    c.ecx = c.eax;  // 00706638 mov ecx, eax
    CallAt(c, 0x00602A40, 0x0070663F);  // 0070663A call 0x00602A40
    c.edi = c.eax;  // 0070663F mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 00706641 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 00706644 dec esi
    if (c.esi < c.eax) {  // 00706647 jnb 0x00706653
        c.ecx = R32(c.edi);  // 00706649 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 0070664B lea eax, [esi+esi*2]
        c.esi = c.ecx + c.eax * 4;  // 0070664E lea esi, [ecx+eax*4]
        goto loc_0070666A;  // 00706651 jmp 0x0070666A
    }
    c.edx = c.esi + 0x4u;  // 00706653 lea edx, [esi+0x04]
    Push(c, c.edx);  // 00706656 push edx
    c.eax = c.esi + 0x1u;  // 00706657 lea eax, [esi+0x01]
    Push(c, c.eax);  // 0070665A push eax
    c.ecx = c.edi;  // 0070665B mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x00706662);  // 0070665D call 0x0045CDE0
    c.edx = R32(c.edi);  // 00706662 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 00706664 lea ecx, [esi+esi*2]
    c.esi = c.edx + c.ecx * 4;  // 00706667 lea esi, [edx+ecx*4]
loc_0070666A:
    c.eax = c.esp + 0xB4u;  // 0070666A lea eax, [esp+0xB4]
    Push(c, c.ebx);  // 00706671 push ebx
    Push(c, c.eax);  // 00706672 push eax
    CallAt(c, R32(0x922B20u), 0x00706679);  // 00706673 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00706679 mov ecx, [eax]
    W32(c.esp + 0xA0u, c.ecx);  // 0070667B mov [esp+0xA0], ecx
    c.edx = R32(c.eax + 0x4u);  // 00706682 mov edx, [eax+0x04]
    W32(c.esp + 0xA4u, c.edx);  // 00706685 mov [esp+0xA4], edx
    c.eax = R32(c.eax + 0x8u);  // 0070668C mov eax, [eax+0x08]
    c.ecx = c.esp + 0xA0u;  // 0070668F lea ecx, [esp+0xA0]
    Push(c, c.esi);  // 00706696 push esi
    Push(c, c.ecx);  // 00706697 push ecx
    W32(c.esp + 0xB0u, c.eax);  // 00706698 mov [esp+0xB0], eax
    CallAt(c, R32(0x922268u), 0x007066A5);  // 0070669F call [0x00922268]
    FstpF(c, c.esp + 0x48u);  // 007066A5 fstp [esp+0x48]
    Push(c, c.ebp);  // 007066A9 push ebp
    CallAt(c, 0x0011DB20, 0x007066AF);  // 007066AA call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 007066AF add esp, 0x14
    if (c.eax == 0) {  // 007066B4 jnz 0x007066BB
        c.eax = 0x922E94u;  // 007066B6 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007066BB push 0x1CD93
    c.ecx = c.eax;  // 007066C0 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007066C7);  // 007066C2 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007066C7 mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007066CA push ebp
    CallAt(c, 0x0011DB20, 0x007066D0);  // 007066CB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007066D0 add esp, 0x04
    if (c.eax == 0) {  // 007066D5 jnz 0x007066DC
        c.eax = 0x922E94u;  // 007066D7 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007066DC push 0x1CD93
    c.ecx = c.eax;  // 007066E1 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007066E8);  // 007066E3 call 0x00602A40
    c.edi = c.eax;  // 007066E8 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007066EA mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007066ED dec esi
    if (c.esi < c.eax) {  // 007066F0 jnb 0x007066FC
        c.eax = R32(c.edi);  // 007066F2 mov eax, [edi]
        c.edx = c.esi + c.esi * 2;  // 007066F4 lea edx, [esi+esi*2]
        c.eax = c.eax + c.edx * 4;  // 007066F7 lea eax, [eax+edx*4]
        goto loc_00706713;  // 007066FA jmp 0x00706713
    }
    c.ecx = c.esi + 0x4u;  // 007066FC lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 007066FF push ecx
    c.edx = c.esi + 0x1u;  // 00706700 lea edx, [esi+0x01]
    Push(c, c.edx);  // 00706703 push edx
    c.ecx = c.edi;  // 00706704 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0070670B);  // 00706706 call 0x0045CDE0
    c.ecx = R32(c.edi);  // 0070670B mov ecx, [edi]
    c.eax = c.esi + c.esi * 2;  // 0070670D lea eax, [esi+esi*2]
    c.eax = c.ecx + c.eax * 4;  // 00706710 lea eax, [ecx+eax*4]
loc_00706713:
    c.edx = R32(c.eax);  // 00706713 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00706715 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00706718 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 0070671C mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x38u);  // 0070671F mov eax, [esp+0x38]
    W32(c.esp + 0x10u, c.eax);  // 00706723 mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00706727 movss xmm0, dword ptr [esp+0x10]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x2Cu, c.ecx);  // 00706734 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 00706738 mov [esp+0x30], edx
    if (fa > fb) {  // 0070673C jbe 0x00706745
        c.eax = 0x1u;  // 0070673E mov eax, 0x01
        goto loc_00706747;  // 00706743 jmp 0x00706747
    }
    c.eax = 0u;  // 00706745 xor eax, eax
loc_00706747:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00706747 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00706752 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00706A24;  // 00706756 jnp 0x00706A24
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0070675C movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 00706762 mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 0070676A mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00706770 cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00706776 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 0070677A jnz 0x00706784
        LoadSS(c, 0, R32(0x922EACu));  // 0070677C movss xmm0, dword ptr [0x00922EAC]
    }
    c.ecx = c.esp + 0xCCu;  // 00706784 lea ecx, [esp+0xCC]
    Push(c, c.ebx);  // 0070678B push ebx
    Push(c, c.ecx);  // 0070678C push ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0070678D movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B20u), 0x00706799);  // 00706793 call [0x00922B20]
    c.edx = R32(c.eax);  // 00706799 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0070679B mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 0070679E mov [esp+0x64], edx
    c.edx = R32(c.eax + 0x8u);  // 007067A2 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 007067A5 movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 007067AB subss xmm2, [esp+0x30]
    W32(c.esp + 0x68u, c.ecx);  // 007067B1 mov [esp+0x68], ecx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 007067B5 movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 007067BB subss xmm1, [esp+0x34]
    W32(c.esp + 0x6Cu, c.edx);  // 007067C1 mov [esp+0x6C], edx
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 007067C5 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 007067CB subss xmm0, [esp+0x38]
    c.eax = c.esp + 0x94u;  // 007067D1 lea eax, [esp+0x94]
    Push(c, c.eax);  // 007067D8 push eax
    c.ecx = c.esp + 0x58u;  // 007067D9 lea ecx, [esp+0x58]
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 007067DD movss [esp+0xA0], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 007067E6 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 007067EE push ecx
    W32(c.esp + 0x9Cu, c.xmm[2].u[0]);  // 007067EF movss [esp+0x9C], xmm2
    W32(c.esp + 0xA0u, c.xmm[1].u[0]);  // 007067F8 movss [esp+0xA0], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00706801 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00706807 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0070680D movss [esp+0x64], xmm0
    CallAt(c, R32(0x922284u), 0x00706819);  // 00706813 call [0x00922284]
    c.edx = R32(c.esp + 0x5Cu);  // 00706819 mov edx, [esp+0x5C]
    c.eax = R32(c.esp + 0x60u);  // 0070681D mov eax, [esp+0x60]
    LoadSS(c, 0, R32(0x922EB8u));  // 00706821 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x64u);  // 00706829 mov ecx, [esp+0x64]
    W32(c.esp + 0x28u, c.edx);  // 0070682D mov [esp+0x28], edx
    c.edx = c.esp + 0x28u;  // 00706831 lea edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 00706835 mov [esp+0x2C], eax
    Push(c, c.edx);  // 00706839 push edx
    c.eax = c.esp + 0x54u;  // 0070683A lea eax, [esp+0x54]
    Push(c, c.eax);  // 0070683E push eax
    W32(c.esp + 0x38u, c.ecx);  // 0070683F mov [esp+0x38], ecx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00706843 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00706849 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0070684F movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x0070685B);  // 00706855 call [0x00922290]
    c.ecx = R32(c.esp + 0x58u);  // 0070685B mov ecx, [esp+0x58]
    c.edx = R32(c.esp + 0x5Cu);  // 0070685F mov edx, [esp+0x5C]
    c.eax = R32(c.esp + 0x60u);  // 00706863 mov eax, [esp+0x60]
    W32(c.esp + 0x30u, c.ecx);  // 00706867 mov [esp+0x30], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0070686B mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 0070686F add esp, 0x18
    W32(c.esp + 0x1Cu, c.edx);  // 00706872 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 00706876 mov [esp+0x20], eax
    c.ebx = 0u;  // 0070687A xor ebx, ebx
    W32(c.esp + 0x10u, c.ecx);  // 0070687C mov [esp+0x10], ecx
loc_00706880:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00706880 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00706886 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0070688D jbe 0x00706896
        c.eax = 0x1u;  // 0070688F mov eax, 0x01
        goto loc_00706898;  // 00706894 jmp 0x00706898
    }
    c.eax = 0u;  // 00706896 xor eax, eax
loc_00706898:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00706898 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007068A3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00706A20;  // 007068A7 jnp 0x00706A20
    Push(c, c.ebp);  // 007068AD push ebp
    CallAt(c, 0x0011DB20, 0x007068B3);  // 007068AE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007068B3 add esp, 0x04
    if (c.eax == 0) {  // 007068B8 jnz 0x007068BF
        c.eax = 0x922E94u;  // 007068BA mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007068BF push 0x1CD93
    c.ecx = c.eax;  // 007068C4 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007068CB);  // 007068C6 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007068CB mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007068CE push ebp
    CallAt(c, 0x0011DB20, 0x007068D4);  // 007068CF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007068D4 add esp, 0x04
    if (c.eax == 0) {  // 007068D9 jnz 0x007068E0
        c.eax = 0x922E94u;  // 007068DB mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007068E0 push 0x1CD93
    c.ecx = c.eax;  // 007068E5 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007068EC);  // 007068E7 call 0x00602A40
    c.edi = c.eax;  // 007068EC mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007068EE mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007068F1 dec esi
    if (c.esi < c.eax) {  // 007068F4 jnb 0x00706900
        c.eax = R32(c.edi);  // 007068F6 mov eax, [edi]
        c.edx = c.esi + c.esi * 2;  // 007068F8 lea edx, [esi+esi*2]
        c.eax = c.eax + c.edx * 4;  // 007068FB lea eax, [eax+edx*4]
        goto loc_00706917;  // 007068FE jmp 0x00706917
    }
    c.ecx = c.esi + 0x4u;  // 00706900 lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 00706903 push ecx
    c.edx = c.esi + 0x1u;  // 00706904 lea edx, [esi+0x01]
    Push(c, c.edx);  // 00706907 push edx
    c.ecx = c.edi;  // 00706908 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0070690F);  // 0070690A call 0x0045CDE0
    c.ecx = R32(c.edi);  // 0070690F mov ecx, [edi]
    c.eax = c.esi + c.esi * 2;  // 00706911 lea eax, [esi+esi*2]
    c.eax = c.ecx + c.eax * 4;  // 00706914 lea eax, [ecx+eax*4]
loc_00706917:
    c.ecx = R32(c.eax + 0x4u);  // 00706917 mov ecx, [eax+0x04]
    c.edx = R32(c.eax);  // 0070691A mov edx, [eax]
    LoadSS(c, 0, R32(0x83EBB8u));  // 0070691C movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 00706924 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00706925 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 00706929 mov edx, [eax+0x08]
    c.eax = c.esp;  // 0070692C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0070692E movss [eax], xmm0
    W32(c.esp + 0xB4u, c.esp);  // 00706932 mov [esp+0xB4], esp
    W32(c.esp + 0x30u, c.ecx);  // 00706939 mov [esp+0x30], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0070693D mov ecx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 00706941 sub esp, 0x0C
    W32(c.esp + 0x40u, c.edx);  // 00706944 mov [esp+0x40], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00706948 mov edx, [esp+0x2C]
    c.eax = c.esp;  // 0070694C mov eax, esp
    W32(c.eax, c.ecx);  // 0070694E mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 00706950 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 00706954 mov [eax+0x04], edx
    c.edx = c.esp + 0xD0u;  // 00706957 lea edx, [esp+0xD0]
    Push(c, c.edx);  // 0070695E push edx
    W32(c.eax + 0x8u, c.ecx);  // 0070695F mov [eax+0x08], ecx
    CallAt(c, 0x00182090, 0x00706967);  // 00706962 call 0x00182090
    LoadSS(c, 0, R32(c.eax));  // 00706967 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0070696B addss xmm0, [esp+0x3C]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00706971 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00706977 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 0070697C addss xmm0, [esp+0x40]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00706982 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0070698B movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 00706990 addss xmm0, [esp+0x44]
    Push(c, c.ebp);  // 00706996 push ebp
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00706997 movss [esp+0x88], xmm0
    CallAt(c, 0x0011DB20, 0x007069A5);  // 007069A0 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 007069A5 add esp, 0x18
    if (c.eax == 0) {  // 007069AA jnz 0x007069B1
        c.eax = 0x922E94u;  // 007069AC mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007069B1 push 0x1CD93
    c.ecx = c.eax;  // 007069B6 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007069BD);  // 007069B8 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007069BD mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007069C0 push ebp
    CallAt(c, 0x0011DB20, 0x007069C6);  // 007069C1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007069C6 add esp, 0x04
    if (c.eax == 0) {  // 007069CB jnz 0x007069D2
        c.eax = 0x922E94u;  // 007069CD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007069D2 push 0x1CD93
    c.ecx = c.eax;  // 007069D7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007069DE);  // 007069D9 call 0x00602A40
    c.edi = c.eax;  // 007069DE mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 007069E3 jnb 0x007069EF
        c.ecx = R32(c.edi);  // 007069E5 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 007069E7 lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 007069EA lea eax, [ecx+eax*4]
        goto loc_00706A06;  // 007069ED jmp 0x00706A06
    }
    c.edx = c.esi + 0x4u;  // 007069EF lea edx, [esi+0x04]
    Push(c, c.edx);  // 007069F2 push edx
    c.eax = c.esi + 0x1u;  // 007069F3 lea eax, [esi+0x01]
    Push(c, c.eax);  // 007069F6 push eax
    c.ecx = c.edi;  // 007069F7 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007069FE);  // 007069F9 call 0x0045CDE0
    c.edx = R32(c.edi);  // 007069FE mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 00706A00 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 00706A03 lea eax, [edx+ecx*4]
loc_00706A06:
    c.ecx = R32(c.esp + 0x68u);  // 00706A06 mov ecx, [esp+0x68]
    c.edx = R32(c.esp + 0x6Cu);  // 00706A0A mov edx, [esp+0x6C]
    W32(c.eax, c.ecx);  // 00706A0E mov [eax], ecx
    c.ecx = R32(c.esp + 0x70u);  // 00706A10 mov ecx, [esp+0x70]
    W32(c.eax + 0x4u, c.edx);  // 00706A14 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00706A17 mov [eax+0x08], ecx
    c.ebx = c.ebx + 1u;  // 00706A1A inc ebx
    goto loc_00706880;  // 00706A1B jmp 0x00706880
loc_00706A20:
    c.ebx = R32(c.esp + 0x14u);  // 00706A20 mov ebx, [esp+0x14]
loc_00706A24:
    c.edx = c.esp + 0xD8u;  // 00706A24 lea edx, [esp+0xD8]
    Push(c, c.ebx);  // 00706A2B push ebx
    Push(c, c.edx);  // 00706A2C push edx
    CallAt(c, R32(0x922B20u), 0x00706A33);  // 00706A2D call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 00706A33 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 00706A36 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 00706A39 mov ebx, [eax]
    Push(c, c.ebp);  // 00706A3B push ebp
    W32(c.esp + 0x84u, c.ecx);  // 00706A3C mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 00706A43 mov [esp+0x88], edx
    CallAt(c, 0x0011DB20, 0x00706A4F);  // 00706A4A call 0x0011DB20
    c.esi = c.eax;  // 00706A4F mov esi, eax
    c.edi = 0u;  // 00706A51 xor edi, edi
    c.esp = c.esp + 0xCu;  // 00706A53 add esp, 0x0C
    if (c.esi == c.edi) {  // 00706A58 jnz 0x00706A5F
        c.esi = 0x922E94u;  // 00706A5A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00706A5F push 0x1CD93
    c.ecx = c.esi;  // 00706A64 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00706A6B);  // 00706A66 call 0x0011DB70
    if (c.eax == c.edi) {  // 00706A6D jnz 0x00706AB0
        W32(c.esp + 0xA4u, c.edi);  // 00706A6F mov [esp+0xA4], edi
        W32(c.esp + 0xA8u, c.edi);  // 00706A76 mov [esp+0xA8], edi
        W32(c.esp + 0xACu, c.edi);  // 00706A7D mov [esp+0xAC], edi
        c.eax = c.esp + 0xA4u;  // 00706A84 lea eax, [esp+0xA4]
        Push(c, c.eax);  // 00706A8B push eax
        Push(c, 0x1CD93u);  // 00706A8C push 0x1CD93
        c.ecx = c.esi;  // 00706A91 mov ecx, esi
        W32(c.esp + 0xF4u, 0x1u);  // 00706A93 mov dword ptr [esp+0xF4], 0x01
        CallAt(c, 0x006029C0, 0x00706AA3);  // 00706A9E call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 00706AA3 mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.edi = c.edi;  // 00706AAE mov edi, edi
    }
    c.eax = R32(c.eax);  // 00706AB0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 00706AB2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 00706AB5 push ebp
    CallAt(c, 0x0011DB20, 0x00706ABB);  // 00706AB6 call 0x0011DB20
    c.esi = c.eax;  // 00706ABB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00706ABD add esp, 0x04
    if (c.esi == 0) {  // 00706AC2 jnz 0x00706AC9
        c.esi = 0x922E94u;  // 00706AC4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00706AC9 push 0x1CD93
    c.ecx = c.esi;  // 00706ACE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00706AD5);  // 00706AD0 call 0x0011DB70
    c.ecx = 0u;  // 00706AD5 xor ecx, ecx
    if (c.eax == c.ecx) {  // 00706AD9 jnz 0x00706B20
        W32(c.esp + 0x80u, c.ecx);  // 00706ADB mov [esp+0x80], ecx
        W32(c.esp + 0x84u, c.ecx);  // 00706AE2 mov [esp+0x84], ecx
        W32(c.esp + 0x88u, c.ecx);  // 00706AE9 mov [esp+0x88], ecx
        c.ecx = c.esp + 0x80u;  // 00706AF0 lea ecx, [esp+0x80]
        Push(c, c.ecx);  // 00706AF7 push ecx
        Push(c, 0x1CD93u);  // 00706AF8 push 0x1CD93
        c.ecx = c.esi;  // 00706AFD mov ecx, esi
        W32(c.esp + 0xF4u, 0x2u);  // 00706AFF mov dword ptr [esp+0xF4], 0x02
        CallAt(c, 0x006029C0, 0x00706B0F);  // 00706B0A call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 00706B0F mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.ecx = 0u;  // 00706B1A xor ecx, ecx
        c.esp = c.esp;  // 00706B1C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 00706B20 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 00706B25 jnb 0x00706B31
        c.eax = R32(c.esi);  // 00706B27 mov eax, [esi]
        c.edx = c.edi + c.edi * 2;  // 00706B29 lea edx, [edi+edi*2]
        c.eax = c.eax + c.edx * 4;  // 00706B2C lea eax, [eax+edx*4]
        goto loc_00706B4A;  // 00706B2F jmp 0x00706B4A
    }
    c.ecx = c.edi + 0x4u;  // 00706B31 lea ecx, [edi+0x04]
    Push(c, c.ecx);  // 00706B34 push ecx
    c.edx = c.edi + 0x1u;  // 00706B35 lea edx, [edi+0x01]
    Push(c, c.edx);  // 00706B38 push edx
    c.ecx = c.esi;  // 00706B39 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x00706B40);  // 00706B3B call 0x0045CDE0
    c.ecx = R32(c.esi);  // 00706B40 mov ecx, [esi]
    c.eax = c.edi + c.edi * 2;  // 00706B42 lea eax, [edi+edi*2]
    c.eax = c.ecx + c.eax * 4;  // 00706B45 lea eax, [ecx+eax*4]
    c.ecx = 0u;  // 00706B48 xor ecx, ecx
loc_00706B4A:
    c.edx = R32(c.esp + 0x78u);  // 00706B4A mov edx, [esp+0x78]
    W32(c.eax, c.ebx);  // 00706B4E mov [eax], ebx
    W32(c.eax + 0x4u, c.edx);  // 00706B50 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x7Cu);  // 00706B53 mov edx, [esp+0x7C]
    W32(c.eax + 0x8u, c.edx);  // 00706B57 mov [eax+0x08], edx
    c.eax = R32(c.esp + 0x14u);  // 00706B5A mov eax, [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 00706B5E mov [esp+0x14], ecx
    c.ecx = c.esp + 0x58u;  // 00706B62 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00706B66 push ecx
    c.ecx = c.esp + 0x14u;  // 00706B67 lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.eax);  // 00706B6B mov [esp+0x14], eax
    CallAt(c, 0x00119E50, 0x00706B74);  // 00706B6F call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x58u;  // 00706B77 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00706B7B setnz bl
    CallAt(c, 0x0011D640, 0x00706B83);  // 00706B7E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00706B85 jz 0x00706BCD
        c.edx = c.esp + 0x3Cu;  // 00706B87 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 00706B8B push edx
        c.ecx = c.esp + 0x14u;  // 00706B8C lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x00706B95);  // 00706B90 call 0x00119E50
        Push(c, 0x0u);  // 00706B95 push 0x00
        Push(c, 0x0u);  // 00706B97 push 0x00
        Push(c, 0x0u);  // 00706B99 push 0x00
        Push(c, 0xD786B4Cu);  // 00706B9B push 0xD786B4C
        Push(c, c.eax);  // 00706BA0 push eax
        W32(c.esp + 0x100u, 0x3u);  // 00706BA1 mov dword ptr [esp+0x100], 0x03
        CallAt(c, R32(0x9221C4u), 0x00706BB2);  // 00706BAC call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00706BB2 add esp, 0x14
        c.ecx = c.esp + 0x3Cu;  // 00706BB5 lea ecx, [esp+0x3C]
        W32(c.esp + 0x14u, c.eax);  // 00706BB9 mov [esp+0x14], eax
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 00706BBD mov dword ptr [esp+0xEC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00706BCD);  // 00706BC8 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x14u);  // 00706BCD mov eax, [esp+0x14]
    Push(c, c.eax);  // 00706BD1 push eax
    CallAt(c, R32(0x922214u), 0x00706BD8);  // 00706BD2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00706BD8 add esp, 0x04
    if (c.eax != 0) goto loc_007065F5;  // 00706BDD jnz 0x007065F5
loc_00706BE3:
    Push(c, 0xCu);  // 00706BE3 push 0x0C
    CallAt(c, R32(0x922928u), 0x00706BEB);  // 00706BE5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00706BEB add esp, 0x04
    if (c.eax != 0) {  // 00706BF0 jz 0x00706C04
        W32(c.eax, 0x7F5BA0u);  // 00706BF2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x703EA0u);  // 00706BF8 mov dword ptr [eax+0x04], 0x703EA0
        W32(c.eax + 0x8u, c.ebp);  // 00706BFF mov [eax+0x08], ebp
        goto loc_00706C06;  // 00706C02 jmp 0x00706C06
    }
    c.eax = 0u;  // 00706C04 xor eax, eax
loc_00706C06:
    Push(c, 0x0u);  // 00706C06 push 0x00
    Push(c, c.eax);  // 00706C08 push eax
    Push(c, c.ebp);  // 00706C09 push ebp
    Push(c, 0x0u);  // 00706C0A push 0x00
    Push(c, 0x0u);  // 00706C0C push 0x00
    Push(c, 0x0u);  // 00706C0E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00706C16);  // 00706C10 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00706C16 add esp, 0x18
loc_00706C19:
    c.ecx = R32(c.esp + 0xE4u);  // 00706C19 mov ecx, [esp+0xE4]
    c.edi = Pop(c);  // 00706C20 pop edi
    c.esi = Pop(c);  // 00706C21 pop esi
    c.ebp = Pop(c);  // 00706C22 pop ebp
    W32(c.fs_base, c.ecx);  // 00706C23 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00706C2A pop ebx
    c.esp = c.esp + 0xE0u;  // 00706C2B add esp, 0xE0
    return Ret(c);  // 00706C31 ret
}

// BroLvl_mons1_JeepDriverGunnerDummies (00709C20): calls StringMap_Index_PROLOGUE_461120 ("mons1_jeep_drivergunner_dummies"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_mons1_JeepDriverGunnerDummies(X86Context& c) {
    Push(c, c.ebp);  // 00709C20 push ebp
    c.ebp = c.esp;  // 00709C21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00709C23 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00709C26 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 00709C29 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 00709C2F push ebx
    Push(c, c.ebp);  // 00709C30 push ebp
    Push(c, c.esi);  // 00709C31 push esi
    Push(c, c.edi);  // 00709C32 push edi
    Push(c, 0x81A308u);  // 00709C33 push 0x81A308
    c.eax = c.esp + 0x14u;  // 00709C38 lea eax, [esp+0x14]
    c.edi = 0xCF1554D2u;  // 00709C3C mov edi, 0xCF1554D2
    Push(c, c.eax);  // 00709C41 push eax
    c.ecx = c.ecx + 0x238u;  // 00709C42 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 00709C48 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00709C51);  // 00709C4C call 0x00461120
    c.ecx = c.eax;  // 00709C51 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00709C58);  // 00709C53 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 00709C58 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00709C5C push ecx
    c.ecx = R32(0x921FDCu);  // 00709C5D mov ecx, [0x00921FDC]
    c.ebx = 0x7D37213Cu;  // 00709C63 mov ebx, 0x7D37213C
    c.ecx = c.ecx + 0x19Cu;  // 00709C68 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 00709C6E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 00709C72 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x00709C7B);  // 00709C76 call 0x004641E0
    c.esi = c.eax;  // 00709C7B mov esi, eax
    c.edx = c.esp + 0x18u;  // 00709C7D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00709C81 push edx
    c.eax = c.esp + 0x14u;  // 00709C82 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00709C86 push eax
    c.ecx = c.esi;  // 00709C87 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709C8E);  // 00709C89 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00709C8E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00709C92 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00709C95 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00709C99 jnz 0x00709CB6
        c.ecx = c.esp + 0x18u;  // 00709C9B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00709C9F push ecx
        c.edx = c.esp + 0x14u;  // 00709CA0 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00709CA4 push edx
        c.ecx = c.esi;  // 00709CA5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709CA7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709CAB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709CB4);  // 00709CAF call 0x004608A0
        c.eax = R32(c.eax);  // 00709CB4 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF54u);  // 00709CB6 mov ecx, [0x008CBF54]
    W32(c.eax + 0xCu, c.ecx);  // 00709CBC mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709CBF mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00709CC5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00709CC9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709CCA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709CD0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709CD4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709CDD);  // 00709CD8 call 0x004641E0
    c.esi = c.eax;  // 00709CDD mov esi, eax
    c.eax = c.esp + 0x10u;  // 00709CDF lea eax, [esp+0x10]
    Push(c, c.eax);  // 00709CE3 push eax
    c.ecx = c.esp + 0x1Cu;  // 00709CE4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709CE8 push ecx
    c.ecx = c.esi;  // 00709CE9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709CF0);  // 00709CEB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709CF0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709CF7 jnz 0x00709D14
        c.edx = c.esp + 0x18u;  // 00709CF9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00709CFD push edx
        c.eax = c.esp + 0x14u;  // 00709CFE lea eax, [esp+0x14]
        Push(c, c.eax);  // 00709D02 push eax
        c.ecx = c.esi;  // 00709D03 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709D05 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709D09 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709D12);  // 00709D0D call 0x004608A0
        c.eax = R32(c.eax);  // 00709D12 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF54u);  // 00709D14 mov ecx, [0x008CBF54]
    W32(c.eax + 0xCu, c.ecx);  // 00709D1A mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709D1D mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00709D23 lea edx, [esp+0x18]
    c.ebx = 0xDC84FCBAu;  // 00709D27 mov ebx, 0xDC84FCBA
    Push(c, c.edx);  // 00709D2C push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709D2D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709D33 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709D37 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709D40);  // 00709D3B call 0x004641E0
    c.esi = c.eax;  // 00709D40 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00709D42 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00709D46 push eax
    c.ecx = c.esp + 0x1Cu;  // 00709D47 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709D4B push ecx
    c.ecx = c.esi;  // 00709D4C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709D53);  // 00709D4E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709D53 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709D5A jnz 0x00709D77
        c.edx = c.esp + 0x18u;  // 00709D5C lea edx, [esp+0x18]
        Push(c, c.edx);  // 00709D60 push edx
        c.eax = c.esp + 0x14u;  // 00709D61 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00709D65 push eax
        c.ecx = c.esi;  // 00709D66 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709D68 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709D6C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709D75);  // 00709D70 call 0x004608A0
        c.eax = R32(c.eax);  // 00709D75 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF60u);  // 00709D77 mov ecx, [0x008CBF60]
    W32(c.eax + 0xCu, c.ecx);  // 00709D7D mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709D80 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00709D86 lea edx, [esp+0x18]
    c.ebx = 0x909F8C4Fu;  // 00709D8A mov ebx, 0x909F8C4F
    Push(c, c.edx);  // 00709D8F push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709D90 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709D96 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709D9A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709DA3);  // 00709D9E call 0x004641E0
    c.esi = c.eax;  // 00709DA3 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00709DA5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00709DA9 push eax
    c.ecx = c.esp + 0x1Cu;  // 00709DAA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709DAE push ecx
    c.ecx = c.esi;  // 00709DAF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709DB6);  // 00709DB1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709DB6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709DBD jnz 0x00709DDA
        c.edx = c.esp + 0x18u;  // 00709DBF lea edx, [esp+0x18]
        Push(c, c.edx);  // 00709DC3 push edx
        c.eax = c.esp + 0x14u;  // 00709DC4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00709DC8 push eax
        c.ecx = c.esi;  // 00709DC9 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709DCB mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709DCF mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709DD8);  // 00709DD3 call 0x004608A0
        c.eax = R32(c.eax);  // 00709DD8 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF6Cu);  // 00709DDA mov ecx, [0x008CBF6C]
    W32(c.eax + 0xCu, c.ecx);  // 00709DE0 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709DE3 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00709DE9 lea edx, [esp+0x18]
    c.ebx = 0x7D372122u;  // 00709DED mov ebx, 0x7D372122
    Push(c, c.edx);  // 00709DF2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709DF3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709DF9 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709DFD mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709E06);  // 00709E01 call 0x004641E0
    c.esi = c.eax;  // 00709E06 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00709E08 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00709E0C push eax
    c.ecx = c.esp + 0x1Cu;  // 00709E0D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709E11 push ecx
    c.ecx = c.esi;  // 00709E12 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709E19);  // 00709E14 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709E19 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709E20 jnz 0x00709E3D
        c.edx = c.esp + 0x18u;  // 00709E22 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00709E26 push edx
        c.eax = c.esp + 0x14u;  // 00709E27 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00709E2B push eax
        c.ecx = c.esi;  // 00709E2C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709E2E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709E32 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709E3B);  // 00709E36 call 0x004608A0
        c.eax = R32(c.eax);  // 00709E3B mov eax, [eax]
    }
    c.ecx = R32(0x8CBF78u);  // 00709E3D mov ecx, [0x008CBF78]
    W32(c.eax + 0xCu, c.ecx);  // 00709E43 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709E46 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00709E4C lea edx, [esp+0x18]
    c.ebx = 0xDC8484BAu;  // 00709E50 mov ebx, 0xDC8484BA
    Push(c, c.edx);  // 00709E55 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709E56 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709E5C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709E60 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709E69);  // 00709E64 call 0x004641E0
    c.esi = c.eax;  // 00709E69 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00709E6B lea eax, [esp+0x10]
    Push(c, c.eax);  // 00709E6F push eax
    c.ecx = c.esp + 0x1Cu;  // 00709E70 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709E74 push ecx
    c.ecx = c.esi;  // 00709E75 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709E7C);  // 00709E77 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709E7C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709E83 jnz 0x00709EA0
        c.edx = c.esp + 0x18u;  // 00709E85 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00709E89 push edx
        c.eax = c.esp + 0x14u;  // 00709E8A lea eax, [esp+0x14]
        Push(c, c.eax);  // 00709E8E push eax
        c.ecx = c.esi;  // 00709E8F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709E91 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709E95 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709E9E);  // 00709E99 call 0x004608A0
        c.eax = R32(c.eax);  // 00709E9E mov eax, [eax]
    }
    c.ecx = R32(0x8CBF84u);  // 00709EA0 mov ecx, [0x008CBF84]
    W32(c.eax + 0xCu, c.ecx);  // 00709EA6 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709EA9 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00709EAF lea edx, [esp+0x18]
    c.ebx = 0x90908C4Fu;  // 00709EB3 mov ebx, 0x90908C4F
    Push(c, c.edx);  // 00709EB8 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709EB9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709EBF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709EC3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709ECC);  // 00709EC7 call 0x004641E0
    c.esi = c.eax;  // 00709ECC mov esi, eax
    c.eax = c.esp + 0x10u;  // 00709ECE lea eax, [esp+0x10]
    Push(c, c.eax);  // 00709ED2 push eax
    c.ecx = c.esp + 0x1Cu;  // 00709ED3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709ED7 push ecx
    c.ecx = c.esi;  // 00709ED8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709EDF);  // 00709EDA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709EDF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709EE6 jnz 0x00709F03
        c.edx = c.esp + 0x18u;  // 00709EE8 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00709EEC push edx
        c.eax = c.esp + 0x14u;  // 00709EED lea eax, [esp+0x14]
        Push(c, c.eax);  // 00709EF1 push eax
        c.ecx = c.esi;  // 00709EF2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709EF4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709EF8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709F01);  // 00709EFC call 0x004608A0
        c.eax = R32(c.eax);  // 00709F01 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF90u);  // 00709F03 mov ecx, [0x008CBF90]
    W32(c.eax + 0xCu, c.ecx);  // 00709F09 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709F0C mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00709F12 lea edx, [esp+0x18]
    c.ebx = 0x671D0A9Bu;  // 00709F16 mov ebx, 0x671D0A9B
    Push(c, c.edx);  // 00709F1B push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709F1C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709F22 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709F26 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709F2F);  // 00709F2A call 0x004641E0
    c.esi = c.eax;  // 00709F2F mov esi, eax
    c.eax = c.esp + 0x10u;  // 00709F31 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00709F35 push eax
    c.ecx = c.esp + 0x1Cu;  // 00709F36 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709F3A push ecx
    c.ecx = c.esi;  // 00709F3B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709F42);  // 00709F3D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709F42 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709F49 jnz 0x00709F66
        c.edx = c.esp + 0x18u;  // 00709F4B lea edx, [esp+0x18]
        Push(c, c.edx);  // 00709F4F push edx
        c.eax = c.esp + 0x14u;  // 00709F50 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00709F54 push eax
        c.ecx = c.esi;  // 00709F55 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709F57 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709F5B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709F64);  // 00709F5F call 0x004608A0
        c.eax = R32(c.eax);  // 00709F64 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF18u);  // 00709F66 mov ecx, [0x008CBF18]
    W32(c.eax + 0xCu, c.ecx);  // 00709F6C mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709F6F mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00709F75 lea edx, [esp+0x18]
    c.ebx = 0x671D0A98u;  // 00709F79 mov ebx, 0x671D0A98
    Push(c, c.edx);  // 00709F7E push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709F7F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709F85 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709F89 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709F92);  // 00709F8D call 0x004641E0
    c.esi = c.eax;  // 00709F92 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00709F94 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00709F98 push eax
    c.ecx = c.esp + 0x1Cu;  // 00709F99 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709F9D push ecx
    c.ecx = c.esi;  // 00709F9E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709FA5);  // 00709FA0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709FA5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709FAC jnz 0x00709FC9
        c.edx = c.esp + 0x18u;  // 00709FAE lea edx, [esp+0x18]
        Push(c, c.edx);  // 00709FB2 push edx
        c.eax = c.esp + 0x14u;  // 00709FB3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00709FB7 push eax
        c.ecx = c.esi;  // 00709FB8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709FBA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709FBE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709FC7);  // 00709FC2 call 0x004608A0
        c.eax = R32(c.eax);  // 00709FC7 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF24u);  // 00709FC9 mov ecx, [0x008CBF24]
    W32(c.eax + 0xCu, c.ecx);  // 00709FCF mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709FD2 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00709FD8 lea edx, [esp+0x18]
    c.ebx = 0x671D0A99u;  // 00709FDC mov ebx, 0x671D0A99
    Push(c, c.edx);  // 00709FE1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709FE2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709FE8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709FEC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709FF5);  // 00709FF0 call 0x004641E0
    c.esi = c.eax;  // 00709FF5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00709FF7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00709FFB push eax
    c.ecx = c.esp + 0x1Cu;  // 00709FFC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A000 push ecx
    c.ecx = c.esi;  // 0070A001 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A008);  // 0070A003 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A008 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A00F jnz 0x0070A02C
        c.edx = c.esp + 0x18u;  // 0070A011 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A015 push edx
        c.eax = c.esp + 0x14u;  // 0070A016 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A01A push eax
        c.ecx = c.esi;  // 0070A01B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A01D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A021 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A02A);  // 0070A025 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A02A mov eax, [eax]
    }
    c.ecx = R32(0x8CBF30u);  // 0070A02C mov ecx, [0x008CBF30]
    W32(c.eax + 0xCu, c.ecx);  // 0070A032 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A035 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A03B lea edx, [esp+0x18]
    c.ebx = 0x8BACB341u;  // 0070A03F mov ebx, 0x8BACB341
    Push(c, c.edx);  // 0070A044 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A045 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A04B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A04F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A058);  // 0070A053 call 0x004641E0
    c.esi = c.eax;  // 0070A058 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A05A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A05E push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A05F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A063 push ecx
    c.ecx = c.esi;  // 0070A064 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A06B);  // 0070A066 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A06B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A072 jnz 0x0070A08F
        c.edx = c.esp + 0x18u;  // 0070A074 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A078 push edx
        c.eax = c.esp + 0x14u;  // 0070A079 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A07D push eax
        c.ecx = c.esi;  // 0070A07E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A080 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A084 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A08D);  // 0070A088 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A08D mov eax, [eax]
    }
    c.ecx = R32(0x8CBEDCu);  // 0070A08F mov ecx, [0x008CBEDC]
    W32(c.eax + 0xCu, c.ecx);  // 0070A095 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A098 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A09E lea edx, [esp+0x18]
    c.ebx = 0x83E2EB2Fu;  // 0070A0A2 mov ebx, 0x83E2EB2F
    Push(c, c.edx);  // 0070A0A7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A0A8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A0AE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A0B2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A0BB);  // 0070A0B6 call 0x004641E0
    c.esi = c.eax;  // 0070A0BB mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A0BD lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A0C1 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A0C2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A0C6 push ecx
    c.ecx = c.esi;  // 0070A0C7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A0CE);  // 0070A0C9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A0CE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A0D5 jnz 0x0070A0F2
        c.edx = c.esp + 0x18u;  // 0070A0D7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A0DB push edx
        c.eax = c.esp + 0x14u;  // 0070A0DC lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A0E0 push eax
        c.ecx = c.esi;  // 0070A0E1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A0E3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A0E7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A0F0);  // 0070A0EB call 0x004608A0
        c.eax = R32(c.eax);  // 0070A0F0 mov eax, [eax]
    }
    c.ecx = R32(0x8CBED0u);  // 0070A0F2 mov ecx, [0x008CBED0]
    W32(c.eax + 0xCu, c.ecx);  // 0070A0F8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A0FB mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A101 lea edx, [esp+0x18]
    c.ebx = 0x75967325u;  // 0070A105 mov ebx, 0x75967325
    Push(c, c.edx);  // 0070A10A push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A10B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A111 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A115 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A11E);  // 0070A119 call 0x004641E0
    c.esi = c.eax;  // 0070A11E mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A120 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A124 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A125 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A129 push ecx
    c.ecx = c.esi;  // 0070A12A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A131);  // 0070A12C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A131 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A138 jnz 0x0070A155
        c.edx = c.esp + 0x18u;  // 0070A13A lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A13E push edx
        c.eax = c.esp + 0x14u;  // 0070A13F lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A143 push eax
        c.ecx = c.esi;  // 0070A144 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A146 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A14A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A153);  // 0070A14E call 0x004608A0
        c.eax = R32(c.eax);  // 0070A153 mov eax, [eax]
    }
    c.ecx = R32(0x8CBEE8u);  // 0070A155 mov ecx, [0x008CBEE8]
    W32(c.eax + 0xCu, c.ecx);  // 0070A15B mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A15E mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A164 lea edx, [esp+0x18]
    c.ebx = 0x7C3F6E78u;  // 0070A168 mov ebx, 0x7C3F6E78
    Push(c, c.edx);  // 0070A16D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A16E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A174 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A178 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A181);  // 0070A17C call 0x004641E0
    c.esi = c.eax;  // 0070A181 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A183 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A187 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A188 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A18C push ecx
    c.ecx = c.esi;  // 0070A18D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A194);  // 0070A18F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A194 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A19B jnz 0x0070A1B8
        c.edx = c.esp + 0x18u;  // 0070A19D lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A1A1 push edx
        c.eax = c.esp + 0x14u;  // 0070A1A2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A1A6 push eax
        c.ecx = c.esi;  // 0070A1A7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A1A9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A1AD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A1B6);  // 0070A1B1 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A1B6 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF0Cu);  // 0070A1B8 mov ecx, [0x008CBF0C]
    W32(c.eax + 0xCu, c.ecx);  // 0070A1BE mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A1C1 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A1C7 lea edx, [esp+0x18]
    c.ebx = 0xC4C2DE13u;  // 0070A1CB mov ebx, 0xC4C2DE13
    Push(c, c.edx);  // 0070A1D0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A1D1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A1D7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A1DB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A1E4);  // 0070A1DF call 0x004641E0
    c.esi = c.eax;  // 0070A1E4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A1E6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A1EA push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A1EB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A1EF push ecx
    c.ecx = c.esi;  // 0070A1F0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A1F7);  // 0070A1F2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A1F7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A1FE jnz 0x0070A21B
        c.edx = c.esp + 0x18u;  // 0070A200 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A204 push edx
        c.eax = c.esp + 0x14u;  // 0070A205 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A209 push eax
        c.ecx = c.esi;  // 0070A20A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A20C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A210 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A219);  // 0070A214 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A219 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF00u);  // 0070A21B mov ecx, [0x008CBF00]
    W32(c.eax + 0xCu, c.ecx);  // 0070A221 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A224 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A22A lea edx, [esp+0x18]
    c.ebx = 0x7D47EEA4u;  // 0070A22E mov ebx, 0x7D47EEA4
    Push(c, c.edx);  // 0070A233 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A234 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A23A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A23E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A247);  // 0070A242 call 0x004641E0
    c.esi = c.eax;  // 0070A247 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A249 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A24D push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A24E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A252 push ecx
    c.ecx = c.esi;  // 0070A253 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A25A);  // 0070A255 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A25A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A261 jnz 0x0070A27E
        c.edx = c.esp + 0x18u;  // 0070A263 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A267 push edx
        c.eax = c.esp + 0x14u;  // 0070A268 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A26C push eax
        c.ecx = c.esi;  // 0070A26D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A26F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A273 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A27C);  // 0070A277 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A27C mov eax, [eax]
    }
    c.ecx = R32(0x8CBF48u);  // 0070A27E mov ecx, [0x008CBF48]
    W32(c.eax + 0xCu, c.ecx);  // 0070A284 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A287 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A28D lea edx, [esp+0x18]
    c.ebx = 0x2F3544BFu;  // 0070A291 mov ebx, 0x2F3544BF
    Push(c, c.edx);  // 0070A296 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A297 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A29D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A2A1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A2AA);  // 0070A2A5 call 0x004641E0
    c.esi = c.eax;  // 0070A2AA mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A2AC lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A2B0 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A2B1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A2B5 push ecx
    c.ecx = c.esi;  // 0070A2B6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A2BD);  // 0070A2B8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A2BD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A2C4 jnz 0x0070A2E1
        c.edx = c.esp + 0x18u;  // 0070A2C6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A2CA push edx
        c.eax = c.esp + 0x14u;  // 0070A2CB lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A2CF push eax
        c.ecx = c.esi;  // 0070A2D0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A2D2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A2D6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A2DF);  // 0070A2DA call 0x004608A0
        c.eax = R32(c.eax);  // 0070A2DF mov eax, [eax]
    }
    c.ecx = R32(0x8CBEF4u);  // 0070A2E1 mov ecx, [0x008CBEF4]
    W32(c.eax + 0xCu, c.ecx);  // 0070A2E7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A2EA mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A2F0 lea edx, [esp+0x18]
    c.ebx = 0x28CD8C53u;  // 0070A2F4 mov ebx, 0x28CD8C53
    Push(c, c.edx);  // 0070A2F9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A2FA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A300 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A304 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A30D);  // 0070A308 call 0x004641E0
    c.esi = c.eax;  // 0070A30D mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A30F lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A313 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A314 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A318 push ecx
    c.ecx = c.esi;  // 0070A319 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A320);  // 0070A31B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A320 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A327 jnz 0x0070A344
        c.edx = c.esp + 0x18u;  // 0070A329 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A32D push edx
        c.eax = c.esp + 0x14u;  // 0070A32E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A332 push eax
        c.ecx = c.esi;  // 0070A333 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A335 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A339 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A342);  // 0070A33D call 0x004608A0
        c.eax = R32(c.eax);  // 0070A342 mov eax, [eax]
    }
    c.ecx = R32(0x8CBF3Cu);  // 0070A344 mov ecx, [0x008CBF3C]
    W32(c.eax + 0xCu, c.ecx);  // 0070A34A mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A34D mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A353 lea edx, [esp+0x18]
    c.ebx = 0xB57F62F1u;  // 0070A357 mov ebx, 0xB57F62F1
    Push(c, c.edx);  // 0070A35C push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A35D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A363 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A367 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A370);  // 0070A36B call 0x004641E0
    c.esi = c.eax;  // 0070A370 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A372 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A376 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A377 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A37B push ecx
    c.ecx = c.esi;  // 0070A37C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A383);  // 0070A37E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A383 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A38A jnz 0x0070A3B8
        c.edx = c.esp + 0x18u;  // 0070A38C lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A390 push edx
        c.eax = c.esp + 0x14u;  // 0070A391 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A395 push eax
        c.ecx = c.esi;  // 0070A396 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A398 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A39C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A3A5);  // 0070A3A0 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A3A5 mov eax, [eax]
        c.ecx = R32(0x8CBF9Cu);  // 0070A3A7 mov ecx, [0x008CBF9C]
        W32(c.eax + 0xCu, c.ecx);  // 0070A3AD mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 0070A3B0 pop edi
        c.esi = Pop(c);  // 0070A3B1 pop esi
        c.ebp = Pop(c);  // 0070A3B2 pop ebp
        c.ebx = Pop(c);  // 0070A3B3 pop ebx
        c.esp = c.ebp;  // 0070A3B4 mov esp, ebp
        c.ebp = Pop(c);  // 0070A3B6 pop ebp
        return Ret(c);  // 0070A3B7 ret
    }
    c.edx = R32(0x8CBF9Cu);  // 0070A3B8 mov edx, [0x008CBF9C]
    c.edi = Pop(c);  // 0070A3BE pop edi
    W32(c.eax + 0xCu, c.edx);  // 0070A3BF mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0070A3C2 pop esi
    c.ebp = Pop(c);  // 0070A3C3 pop ebp
    c.ebx = Pop(c);  // 0070A3C4 pop ebx
    c.esp = c.ebp;  // 0070A3C5 mov esp, ebp
    c.ebp = Pop(c);  // 0070A3C7 pop ebp
    return Ret(c);  // 0070A3C8 ret
}

// BroLvl_mons1_BuildHashMaps (0070C990): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_mons1_BuildHashMaps(X86Context& c) {
    Push(c, c.ebp);  // 0070C990 push ebp
    c.ebp = c.esp;  // 0070C991 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0070C993 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0070C996 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070C999 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070C99F push ebx
    Push(c, c.ebp);  // 0070C9A0 push ebp
    Push(c, c.esi);  // 0070C9A1 push esi
    Push(c, c.edi);  // 0070C9A2 push edi
    c.eax = c.esp + 0x10u;  // 0070C9A3 lea eax, [esp+0x10]
    c.ebx = 0x66022405u;  // 0070C9A7 mov ebx, 0x66022405
    c.edi = 0x966D68Du;  // 0070C9AC mov edi, 0x966D68D
    Push(c, c.eax);  // 0070C9B1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C9B2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0070C9B8 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0070C9BC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0070C9C5);  // 0070C9C0 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 0070C9C5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070C9C9 push ecx
    c.esi = c.eax;  // 0070C9CA mov esi, eax
    c.edx = c.esp + 0x14u;  // 0070C9CC lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070C9D0 push edx
    c.ecx = c.esi;  // 0070C9D1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C9D8);  // 0070C9D3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070C9D8 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0070C9DC mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070C9DF xor ebp, ebp
    if (c.eax == c.ecx) {  // 0070C9E3 jnz 0x0070CA00
        c.eax = c.esp + 0x18u;  // 0070C9E5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C9E9 push eax
        c.ecx = c.esp + 0x14u;  // 0070C9EA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C9EE push ecx
        c.ecx = c.esi;  // 0070C9EF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C9F1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C9F5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C9FE);  // 0070C9F9 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C9FE mov eax, [eax]
    }
    c.edx = R32(0x8CBAF8u);  // 0070CA00 mov edx, [0x008CBAF8]
    W32(c.eax + 0xCu, c.edx);  // 0070CA06 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CA09 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CA0F lea eax, [esp+0x18]
    c.ebx = 0x66022406u;  // 0070CA13 mov ebx, 0x66022406
    Push(c, c.eax);  // 0070CA18 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CA19 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CA1F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CA23 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CA2C);  // 0070CA27 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CA2C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CA30 push ecx
    c.esi = c.eax;  // 0070CA31 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CA33 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CA37 push edx
    c.ecx = c.esi;  // 0070CA38 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CA3F);  // 0070CA3A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CA3F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CA46 jnz 0x0070CA63
        c.eax = c.esp + 0x18u;  // 0070CA48 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CA4C push eax
        c.ecx = c.esp + 0x14u;  // 0070CA4D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CA51 push ecx
        c.ecx = c.esi;  // 0070CA52 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CA54 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CA58 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CA61);  // 0070CA5C call 0x004608A0
        c.eax = R32(c.eax);  // 0070CA61 mov eax, [eax]
    }
    c.edx = R32(0x8CBB04u);  // 0070CA63 mov edx, [0x008CBB04]
    W32(c.eax + 0xCu, c.edx);  // 0070CA69 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CA6C mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CA72 lea eax, [esp+0x18]
    c.ebx = 0x66022407u;  // 0070CA76 mov ebx, 0x66022407
    Push(c, c.eax);  // 0070CA7B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CA7C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CA82 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CA86 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CA8F);  // 0070CA8A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CA8F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CA93 push ecx
    c.esi = c.eax;  // 0070CA94 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CA96 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CA9A push edx
    c.ecx = c.esi;  // 0070CA9B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CAA2);  // 0070CA9D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CAA2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CAA9 jnz 0x0070CAC6
        c.eax = c.esp + 0x18u;  // 0070CAAB lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CAAF push eax
        c.ecx = c.esp + 0x14u;  // 0070CAB0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CAB4 push ecx
        c.ecx = c.esi;  // 0070CAB5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CAB7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CABB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CAC4);  // 0070CABF call 0x004608A0
        c.eax = R32(c.eax);  // 0070CAC4 mov eax, [eax]
    }
    c.edx = R32(0x8CBB10u);  // 0070CAC6 mov edx, [0x008CBB10]
    W32(c.eax + 0xCu, c.edx);  // 0070CACC mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CACF mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CAD5 lea eax, [esp+0x18]
    c.ebx = 0x200B231Cu;  // 0070CAD9 mov ebx, 0x200B231C
    Push(c, c.eax);  // 0070CADE push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CADF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CAE5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CAE9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CAF2);  // 0070CAED call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CAF2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CAF6 push ecx
    c.esi = c.eax;  // 0070CAF7 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CAF9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CAFD push edx
    c.ecx = c.esi;  // 0070CAFE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CB05);  // 0070CB00 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CB05 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CB0C jnz 0x0070CB29
        c.eax = c.esp + 0x18u;  // 0070CB0E lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CB12 push eax
        c.ecx = c.esp + 0x14u;  // 0070CB13 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CB17 push ecx
        c.ecx = c.esi;  // 0070CB18 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CB1A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CB1E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CB27);  // 0070CB22 call 0x004608A0
        c.eax = R32(c.eax);  // 0070CB27 mov eax, [eax]
    }
    c.edx = R32(0x8CBC00u);  // 0070CB29 mov edx, [0x008CBC00]
    W32(c.eax + 0xCu, c.edx);  // 0070CB2F mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CB32 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CB38 lea eax, [esp+0x18]
    c.ebx = 0x200B2302u;  // 0070CB3C mov ebx, 0x200B2302
    Push(c, c.eax);  // 0070CB41 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CB42 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CB48 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CB4C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CB55);  // 0070CB50 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CB55 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CB59 push ecx
    c.esi = c.eax;  // 0070CB5A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CB5C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CB60 push edx
    c.ecx = c.esi;  // 0070CB61 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CB68);  // 0070CB63 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CB68 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CB6F jnz 0x0070CB8C
        c.eax = c.esp + 0x18u;  // 0070CB71 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CB75 push eax
        c.ecx = c.esp + 0x14u;  // 0070CB76 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CB7A push ecx
        c.ecx = c.esi;  // 0070CB7B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CB7D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CB81 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CB8A);  // 0070CB85 call 0x004608A0
        c.eax = R32(c.eax);  // 0070CB8A mov eax, [eax]
    }
    c.edx = R32(0x8CBBF4u);  // 0070CB8C mov edx, [0x008CBBF4]
    W32(c.eax + 0xCu, c.edx);  // 0070CB92 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CB95 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CB9B lea eax, [esp+0x18]
    c.ebx = 0xDF3DBDCBu;  // 0070CB9F mov ebx, 0xDF3DBDCB
    Push(c, c.eax);  // 0070CBA4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CBA5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CBAB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CBAF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CBB8);  // 0070CBB3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CBB8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CBBC push ecx
    c.esi = c.eax;  // 0070CBBD mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CBBF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CBC3 push edx
    c.ecx = c.esi;  // 0070CBC4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CBCB);  // 0070CBC6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CBCB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CBD2 jnz 0x0070CBEF
        c.eax = c.esp + 0x18u;  // 0070CBD4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CBD8 push eax
        c.ecx = c.esp + 0x14u;  // 0070CBD9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CBDD push ecx
        c.ecx = c.esi;  // 0070CBDE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CBE0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CBE4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CBED);  // 0070CBE8 call 0x004608A0
        c.eax = R32(c.eax);  // 0070CBED mov eax, [eax]
    }
    c.edx = R32(0x8CBAECu);  // 0070CBEF mov edx, [0x008CBAEC]
    W32(c.eax + 0xCu, c.edx);  // 0070CBF5 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CBF8 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CBFE lea eax, [esp+0x18]
    c.ebx = 0x3E30571Cu;  // 0070CC02 mov ebx, 0x3E30571C
    Push(c, c.eax);  // 0070CC07 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CC08 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CC0E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CC12 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CC1B);  // 0070CC16 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CC1B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CC1F push ecx
    c.esi = c.eax;  // 0070CC20 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CC22 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CC26 push edx
    c.ecx = c.esi;  // 0070CC27 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CC2E);  // 0070CC29 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CC2E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CC35 jnz 0x0070CC52
        c.eax = c.esp + 0x18u;  // 0070CC37 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CC3B push eax
        c.ecx = c.esp + 0x14u;  // 0070CC3C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CC40 push ecx
        c.ecx = c.esi;  // 0070CC41 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CC43 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CC47 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CC50);  // 0070CC4B call 0x004608A0
        c.eax = R32(c.eax);  // 0070CC50 mov eax, [eax]
    }
    c.edx = R32(0x8CBBB8u);  // 0070CC52 mov edx, [0x008CBBB8]
    W32(c.eax + 0xCu, c.edx);  // 0070CC58 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CC5B mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CC61 lea eax, [esp+0x18]
    c.ebx = 0x948F8C16u;  // 0070CC65 mov ebx, 0x948F8C16
    Push(c, c.eax);  // 0070CC6A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CC6B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CC71 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CC75 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CC7E);  // 0070CC79 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CC7E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CC82 push ecx
    c.esi = c.eax;  // 0070CC83 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CC85 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CC89 push edx
    c.ecx = c.esi;  // 0070CC8A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CC91);  // 0070CC8C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CC91 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CC98 jnz 0x0070CCB5
        c.eax = c.esp + 0x18u;  // 0070CC9A lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CC9E push eax
        c.ecx = c.esp + 0x14u;  // 0070CC9F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CCA3 push ecx
        c.ecx = c.esi;  // 0070CCA4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CCA6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CCAA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CCB3);  // 0070CCAE call 0x004608A0
        c.eax = R32(c.eax);  // 0070CCB3 mov eax, [eax]
    }
    c.edx = R32(0x8CBBACu);  // 0070CCB5 mov edx, [0x008CBBAC]
    W32(c.eax + 0xCu, c.edx);  // 0070CCBB mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CCBE mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CCC4 lea eax, [esp+0x18]
    c.ebx = 0x2A3A17E1u;  // 0070CCC8 mov ebx, 0x2A3A17E1
    Push(c, c.eax);  // 0070CCCD push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CCCE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CCD4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CCD8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CCE1);  // 0070CCDC call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CCE1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CCE5 push ecx
    c.esi = c.eax;  // 0070CCE6 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CCE8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CCEC push edx
    c.ecx = c.esi;  // 0070CCED mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CCF4);  // 0070CCEF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CCF4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CCFB jnz 0x0070CD18
        c.eax = c.esp + 0x18u;  // 0070CCFD lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CD01 push eax
        c.ecx = c.esp + 0x14u;  // 0070CD02 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CD06 push ecx
        c.ecx = c.esi;  // 0070CD07 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CD09 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CD0D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CD16);  // 0070CD11 call 0x004608A0
        c.eax = R32(c.eax);  // 0070CD16 mov eax, [eax]
    }
    c.edx = R32(0x8CBBD0u);  // 0070CD18 mov edx, [0x008CBBD0]
    W32(c.eax + 0xCu, c.edx);  // 0070CD1E mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CD21 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CD27 lea eax, [esp+0x18]
    c.ebx = 0xC60AF893u;  // 0070CD2B mov ebx, 0xC60AF893
    Push(c, c.eax);  // 0070CD30 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CD31 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CD37 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CD3B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CD44);  // 0070CD3F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CD44 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CD48 push ecx
    c.esi = c.eax;  // 0070CD49 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CD4B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CD4F push edx
    c.ecx = c.esi;  // 0070CD50 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CD57);  // 0070CD52 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CD57 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CD5E jnz 0x0070CD7B
        c.eax = c.esp + 0x18u;  // 0070CD60 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CD64 push eax
        c.ecx = c.esp + 0x14u;  // 0070CD65 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CD69 push ecx
        c.ecx = c.esi;  // 0070CD6A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CD6C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CD70 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CD79);  // 0070CD74 call 0x004608A0
        c.eax = R32(c.eax);  // 0070CD79 mov eax, [eax]
    }
    c.edx = R32(0x8CBBC4u);  // 0070CD7B mov edx, [0x008CBBC4]
    W32(c.eax + 0xCu, c.edx);  // 0070CD81 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CD84 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CD8A lea eax, [esp+0x18]
    c.ebx = 0x3E302F1Cu;  // 0070CD8E mov ebx, 0x3E302F1C
    Push(c, c.eax);  // 0070CD93 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CD94 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CD9A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CD9E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CDA7);  // 0070CDA2 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CDA7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CDAB push ecx
    c.esi = c.eax;  // 0070CDAC mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CDAE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CDB2 push edx
    c.ecx = c.esi;  // 0070CDB3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CDBA);  // 0070CDB5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CDBA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CDC1 jnz 0x0070CDDE
        c.eax = c.esp + 0x18u;  // 0070CDC3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CDC7 push eax
        c.ecx = c.esp + 0x14u;  // 0070CDC8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CDCC push ecx
        c.ecx = c.esi;  // 0070CDCD mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CDCF mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CDD3 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CDDC);  // 0070CDD7 call 0x004608A0
        c.eax = R32(c.eax);  // 0070CDDC mov eax, [eax]
    }
    c.edx = R32(0x8CBB88u);  // 0070CDDE mov edx, [0x008CBB88]
    W32(c.eax + 0xCu, c.edx);  // 0070CDE4 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CDE7 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CDED lea eax, [esp+0x18]
    c.ebx = 0x948F8C08u;  // 0070CDF1 mov ebx, 0x948F8C08
    Push(c, c.eax);  // 0070CDF6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CDF7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CDFD mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CE01 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CE0A);  // 0070CE05 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CE0A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CE0E push ecx
    c.esi = c.eax;  // 0070CE0F mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CE11 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CE15 push edx
    c.ecx = c.esi;  // 0070CE16 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CE1D);  // 0070CE18 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CE1D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CE24 jnz 0x0070CE41
        c.eax = c.esp + 0x18u;  // 0070CE26 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CE2A push eax
        c.ecx = c.esp + 0x14u;  // 0070CE2B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CE2F push ecx
        c.ecx = c.esi;  // 0070CE30 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CE32 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CE36 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CE3F);  // 0070CE3A call 0x004608A0
        c.eax = R32(c.eax);  // 0070CE3F mov eax, [eax]
    }
    c.edx = R32(0x8CBB7Cu);  // 0070CE41 mov edx, [0x008CBB7C]
    W32(c.eax + 0xCu, c.edx);  // 0070CE47 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CE4A mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CE50 lea eax, [esp+0x18]
    c.ebx = 0x163A17E1u;  // 0070CE54 mov ebx, 0x163A17E1
    Push(c, c.eax);  // 0070CE59 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CE5A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CE60 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CE64 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CE6D);  // 0070CE68 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CE6D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CE71 push ecx
    c.esi = c.eax;  // 0070CE72 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CE74 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CE78 push edx
    c.ecx = c.esi;  // 0070CE79 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CE80);  // 0070CE7B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CE80 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CE87 jnz 0x0070CEA4
        c.eax = c.esp + 0x18u;  // 0070CE89 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CE8D push eax
        c.ecx = c.esp + 0x14u;  // 0070CE8E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CE92 push ecx
        c.ecx = c.esi;  // 0070CE93 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CE95 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CE99 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CEA2);  // 0070CE9D call 0x004608A0
        c.eax = R32(c.eax);  // 0070CEA2 mov eax, [eax]
    }
    c.edx = R32(0x8CBBA0u);  // 0070CEA4 mov edx, [0x008CBBA0]
    W32(c.eax + 0xCu, c.edx);  // 0070CEAA mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CEAD mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CEB3 lea eax, [esp+0x18]
    c.ebx = 0xC605F893u;  // 0070CEB7 mov ebx, 0xC605F893
    Push(c, c.eax);  // 0070CEBC push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CEBD add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CEC3 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CEC7 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CED0);  // 0070CECB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CED0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CED4 push ecx
    c.esi = c.eax;  // 0070CED5 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CED7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CEDB push edx
    c.ecx = c.esi;  // 0070CEDC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CEE3);  // 0070CEDE call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CEE3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CEEA jnz 0x0070CF07
        c.eax = c.esp + 0x18u;  // 0070CEEC lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CEF0 push eax
        c.ecx = c.esp + 0x14u;  // 0070CEF1 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CEF5 push ecx
        c.ecx = c.esi;  // 0070CEF6 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CEF8 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CEFC mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CF05);  // 0070CF00 call 0x004608A0
        c.eax = R32(c.eax);  // 0070CF05 mov eax, [eax]
    }
    c.edx = R32(0x8CBB94u);  // 0070CF07 mov edx, [0x008CBB94]
    W32(c.eax + 0xCu, c.edx);  // 0070CF0D mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CF10 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CF16 lea eax, [esp+0x18]
    c.ebx = 0x2618256u;  // 0070CF1A mov ebx, 0x2618256
    Push(c, c.eax);  // 0070CF1F push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CF20 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CF26 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CF2A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CF33);  // 0070CF2E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CF33 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CF37 push ecx
    c.esi = c.eax;  // 0070CF38 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CF3A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CF3E push edx
    c.ecx = c.esi;  // 0070CF3F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CF46);  // 0070CF41 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CF46 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CF4D jnz 0x0070CF6A
        c.eax = c.esp + 0x18u;  // 0070CF4F lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CF53 push eax
        c.ecx = c.esp + 0x14u;  // 0070CF54 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CF58 push ecx
        c.ecx = c.esi;  // 0070CF59 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CF5B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CF5F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CF68);  // 0070CF63 call 0x004608A0
        c.eax = R32(c.eax);  // 0070CF68 mov eax, [eax]
    }
    c.edx = R32(0x8CBB58u);  // 0070CF6A mov edx, [0x008CBB58]
    W32(c.eax + 0xCu, c.edx);  // 0070CF70 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CF73 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CF79 lea eax, [esp+0x18]
    c.ebx = 0xC6009863u;  // 0070CF7D mov ebx, 0xC6009863
    Push(c, c.eax);  // 0070CF82 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CF83 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CF89 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CF8D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CF96);  // 0070CF91 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CF96 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CF9A push ecx
    c.esi = c.eax;  // 0070CF9B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070CF9D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070CFA1 push edx
    c.ecx = c.esi;  // 0070CFA2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070CFA9);  // 0070CFA4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070CFA9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070CFB0 jnz 0x0070CFCD
        c.eax = c.esp + 0x18u;  // 0070CFB2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070CFB6 push eax
        c.ecx = c.esp + 0x14u;  // 0070CFB7 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070CFBB push ecx
        c.ecx = c.esi;  // 0070CFBC mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070CFBE mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070CFC2 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070CFCB);  // 0070CFC6 call 0x004608A0
        c.eax = R32(c.eax);  // 0070CFCB mov eax, [eax]
    }
    c.edx = R32(0x8CBB4Cu);  // 0070CFCD mov edx, [0x008CBB4C]
    W32(c.eax + 0xCu, c.edx);  // 0070CFD3 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070CFD6 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070CFDC lea eax, [esp+0x18]
    c.ebx = 0xC09F09C9u;  // 0070CFE0 mov ebx, 0xC09F09C9
    Push(c, c.eax);  // 0070CFE5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070CFE6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070CFEC mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070CFF0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070CFF9);  // 0070CFF4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070CFF9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070CFFD push ecx
    c.esi = c.eax;  // 0070CFFE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070D000 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070D004 push edx
    c.ecx = c.esi;  // 0070D005 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D00C);  // 0070D007 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D00C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D013 jnz 0x0070D030
        c.eax = c.esp + 0x18u;  // 0070D015 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070D019 push eax
        c.ecx = c.esp + 0x14u;  // 0070D01A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D01E push ecx
        c.ecx = c.esi;  // 0070D01F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D021 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D025 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D02E);  // 0070D029 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D02E mov eax, [eax]
    }
    c.edx = R32(0x8CBB70u);  // 0070D030 mov edx, [0x008CBB70]
    W32(c.eax + 0xCu, c.edx);  // 0070D036 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070D039 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070D03F lea eax, [esp+0x18]
    c.ebx = 0x4C3051D4u;  // 0070D043 mov ebx, 0x4C3051D4
    Push(c, c.eax);  // 0070D048 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070D049 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D04F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D053 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D05C);  // 0070D057 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070D05C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070D060 push ecx
    c.esi = c.eax;  // 0070D061 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070D063 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070D067 push edx
    c.ecx = c.esi;  // 0070D068 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D06F);  // 0070D06A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D06F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D076 jnz 0x0070D093
        c.eax = c.esp + 0x18u;  // 0070D078 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070D07C push eax
        c.ecx = c.esp + 0x14u;  // 0070D07D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D081 push ecx
        c.ecx = c.esi;  // 0070D082 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D084 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D088 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D091);  // 0070D08C call 0x004608A0
        c.eax = R32(c.eax);  // 0070D091 mov eax, [eax]
    }
    c.edx = R32(0x8CBB64u);  // 0070D093 mov edx, [0x008CBB64]
    W32(c.eax + 0xCu, c.edx);  // 0070D099 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070D09C mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070D0A2 lea eax, [esp+0x18]
    c.ebx = 0xC602EB09u;  // 0070D0A6 mov ebx, 0xC602EB09
    Push(c, c.eax);  // 0070D0AB push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070D0AC add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D0B2 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D0B6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D0BF);  // 0070D0BA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070D0BF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070D0C3 push ecx
    c.esi = c.eax;  // 0070D0C4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070D0C6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070D0CA push edx
    c.ecx = c.esi;  // 0070D0CB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D0D2);  // 0070D0CD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D0D2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D0D9 jnz 0x0070D0F6
        c.eax = c.esp + 0x18u;  // 0070D0DB lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070D0DF push eax
        c.ecx = c.esp + 0x14u;  // 0070D0E0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D0E4 push ecx
        c.ecx = c.esi;  // 0070D0E5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D0E7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D0EB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D0F4);  // 0070D0EF call 0x004608A0
        c.eax = R32(c.eax);  // 0070D0F4 mov eax, [eax]
    }
    c.edx = R32(0x8CBB28u);  // 0070D0F6 mov edx, [0x008CBB28]
    W32(c.eax + 0xCu, c.edx);  // 0070D0FC mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070D0FF mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070D105 lea eax, [esp+0x18]
    c.ebx = 0x91F180B9u;  // 0070D109 mov ebx, 0x91F180B9
    Push(c, c.eax);  // 0070D10E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070D10F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D115 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D119 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D122);  // 0070D11D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070D122 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070D126 push ecx
    c.esi = c.eax;  // 0070D127 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070D129 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070D12D push edx
    c.ecx = c.esi;  // 0070D12E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D135);  // 0070D130 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D135 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D13C jnz 0x0070D159
        c.eax = c.esp + 0x18u;  // 0070D13E lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070D142 push eax
        c.ecx = c.esp + 0x14u;  // 0070D143 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D147 push ecx
        c.ecx = c.esi;  // 0070D148 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D14A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D14E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D157);  // 0070D152 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D157 mov eax, [eax]
    }
    c.edx = R32(0x8CBB1Cu);  // 0070D159 mov edx, [0x008CBB1C]
    W32(c.eax + 0xCu, c.edx);  // 0070D15F mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070D162 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070D168 lea eax, [esp+0x18]
    c.ebx = 0xC05D7A2Cu;  // 0070D16C mov ebx, 0xC05D7A2C
    Push(c, c.eax);  // 0070D171 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070D172 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D178 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D17C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D185);  // 0070D180 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070D185 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070D189 push ecx
    c.esi = c.eax;  // 0070D18A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070D18C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070D190 push edx
    c.ecx = c.esi;  // 0070D191 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D198);  // 0070D193 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D198 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D19F jnz 0x0070D1BC
        c.eax = c.esp + 0x18u;  // 0070D1A1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070D1A5 push eax
        c.ecx = c.esp + 0x14u;  // 0070D1A6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D1AA push ecx
        c.ecx = c.esi;  // 0070D1AB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D1AD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D1B1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D1BA);  // 0070D1B5 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D1BA mov eax, [eax]
    }
    c.edx = R32(0x8CBB34u);  // 0070D1BC mov edx, [0x008CBB34]
    W32(c.eax + 0xCu, c.edx);  // 0070D1C2 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070D1C5 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070D1CB lea eax, [esp+0x18]
    c.ebx = 0x7430EBF8u;  // 0070D1CF mov ebx, 0x7430EBF8
    Push(c, c.eax);  // 0070D1D4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070D1D5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D1DB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D1DF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D1E8);  // 0070D1E3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070D1E8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070D1EC push ecx
    c.esi = c.eax;  // 0070D1ED mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070D1EF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070D1F3 push edx
    c.ecx = c.esi;  // 0070D1F4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D1FB);  // 0070D1F6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D1FB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D202 jnz 0x0070D21F
        c.eax = c.esp + 0x18u;  // 0070D204 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070D208 push eax
        c.ecx = c.esp + 0x14u;  // 0070D209 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D20D push ecx
        c.ecx = c.esi;  // 0070D20E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D210 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D214 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D21D);  // 0070D218 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D21D mov eax, [eax]
    }
    c.edx = R32(0x8CBB40u);  // 0070D21F mov edx, [0x008CBB40]
    W32(c.eax + 0xCu, c.edx);  // 0070D225 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070D228 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070D22E lea eax, [esp+0x18]
    c.ebx = 0xB72934DCu;  // 0070D232 mov ebx, 0xB72934DC
    Push(c, c.eax);  // 0070D237 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070D238 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D23E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D242 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D24B);  // 0070D246 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070D24B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070D24F push ecx
    c.esi = c.eax;  // 0070D250 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070D252 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070D256 push edx
    c.ecx = c.esi;  // 0070D257 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D25E);  // 0070D259 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D25E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D265 jnz 0x0070D282
        c.eax = c.esp + 0x18u;  // 0070D267 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070D26B push eax
        c.ecx = c.esp + 0x14u;  // 0070D26C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D270 push ecx
        c.ecx = c.esi;  // 0070D271 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D273 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D277 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D280);  // 0070D27B call 0x004608A0
        c.eax = R32(c.eax);  // 0070D280 mov eax, [eax]
    }
    c.edx = R32(0x8CBBE8u);  // 0070D282 mov edx, [0x008CBBE8]
    W32(c.eax + 0xCu, c.edx);  // 0070D288 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070D28B mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070D291 lea eax, [esp+0x18]
    c.ebx = 0x20636EAFu;  // 0070D295 mov ebx, 0x20636EAF
    Push(c, c.eax);  // 0070D29A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070D29B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D2A1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D2A5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D2AE);  // 0070D2A9 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070D2AE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070D2B2 push ecx
    c.esi = c.eax;  // 0070D2B3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070D2B5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070D2B9 push edx
    c.ecx = c.esi;  // 0070D2BA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D2C1);  // 0070D2BC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D2C1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D2C8 jnz 0x0070D2F6
        c.eax = c.esp + 0x18u;  // 0070D2CA lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070D2CE push eax
        c.ecx = c.esp + 0x14u;  // 0070D2CF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D2D3 push ecx
        c.ecx = c.esi;  // 0070D2D4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D2D6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D2DA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D2E3);  // 0070D2DE call 0x004608A0
        c.eax = R32(c.eax);  // 0070D2E3 mov eax, [eax]
        c.edx = R32(0x8CBBDCu);  // 0070D2E5 mov edx, [0x008CBBDC]
        W32(c.eax + 0xCu, c.edx);  // 0070D2EB mov [eax+0x0C], edx
        c.edi = Pop(c);  // 0070D2EE pop edi
        c.esi = Pop(c);  // 0070D2EF pop esi
        c.ebp = Pop(c);  // 0070D2F0 pop ebp
        c.ebx = Pop(c);  // 0070D2F1 pop ebx
        c.esp = c.ebp;  // 0070D2F2 mov esp, ebp
        c.ebp = Pop(c);  // 0070D2F4 pop ebp
        return Ret(c);  // 0070D2F5 ret
    }
    c.ecx = R32(0x8CBBDCu);  // 0070D2F6 mov ecx, [0x008CBBDC]
    c.edi = Pop(c);  // 0070D2FC pop edi
    W32(c.eax + 0xCu, c.ecx);  // 0070D2FD mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 0070D300 pop esi
    c.ebp = Pop(c);  // 0070D301 pop ebp
    c.ebx = Pop(c);  // 0070D302 pop ebx
    c.esp = c.ebp;  // 0070D303 mov esp, ebp
    c.ebp = Pop(c);  // 0070D305 pop ebp
    return Ret(c);  // 0070D306 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006E68A0) { decomp::BroLvl_mons1_DynArray_Reserve12_PROLOGUE_Distance(ctx); }
DECOMP_FUNC(006FE240) { decomp::BroLvl_mons1_Start_JeepCrashFlash(ctx); }
DECOMP_FUNC(00700930) { decomp::BroLvl_mons1_GetFunctionByHash(ctx); }
DECOMP_FUNC(007064B0) { decomp::BroLvl_mons1_ScrEnt_GetTarget_script_sound_IsDefined(ctx); }
DECOMP_FUNC(00709C20) { decomp::BroLvl_mons1_JeepDriverGunnerDummies(ctx); }
DECOMP_FUNC(0070C990) { decomp::BroLvl_mons1_BuildHashMaps(ctx); }
