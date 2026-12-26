// cgame/cg_ents: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// CG_PointContents (00281FA0)
// Q3's CG_PointContents: the world's contents at the point, with those of every solid brush-model entity (model
// 0xffffff, its clip model +0xdc, placed at +0x60/+0x70) but the one numbered pass, masked
void CG_PointContents(X86Context& c) {
    Push(c, c.ebp);  // 00281FA0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00281FA1 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00281FA5 push esi
    Push(c, c.edi);  // 00281FA6 push edi
    c.ecx = 0u;  // 00281FA7 xor ecx, ecx
    c.eax = c.ebp;  // 00281FA9 mov eax, ebp
    CallAt(c, 0x002CC480, 0x00281FB0);  // 00281FAB call 0x002CC480
    c.edi = c.eax;  // 00281FB0 mov edi, eax
    c.eax = R32(0x94AF98u);  // 00281FB2 mov eax, [0x0094AF98]
    c.esi = 0u;  // 00281FB7 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0028202C;  // 00281FBB jle 0x0028202C
    Push(c, c.ebx);  // 00281FBD push ebx
    // 00281FBE mov edi, edi (filler)
loc_00281FC0:
    c.ecx = R32(c.esi * 4 + 0x974810u);  // 00281FC0 mov ecx, [esi*4+0x974810]
    c.eax = c.ecx;  // 00281FC7 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00281FC9 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00282021;  // 00281FD3 jnl 0x00282021
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00281FD5 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00281FDC shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00282021;  // 00281FE1 jnz 0x00282021
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00281FE3 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00282021;  // 00281FEC jz 0x00282021
    c.ecx = R32(c.esp + 0x18u);  // 00281FEE mov ecx, [esp+0x18]
    if (R32(c.eax + 0x224u) == c.ecx) goto loc_00282021;  // 00281FF8 jz 0x00282021
    if (R32(c.eax + 0xACu) != 0xFFFFFFu) goto loc_00282021;  // 00282004 jnz 0x00282021
    c.ebx = R32(c.eax + 0xDCu);  // 00282006 mov ebx, [eax+0xDC]
    if (c.ebx == 0) goto loc_00282021;  // 0028200E jz 0x00282021
    c.edx = c.eax + 0x70u;  // 00282010 lea edx, [eax+0x70]
    c.eax = c.eax + 0x60u;  // 00282013 add eax, 0x60
    Push(c, c.ebp);  // 00282016 push ebp
    CallAt(c, 0x002DB500, 0x0028201C);  // 00282017 call 0x002DB500
    c.esp = c.esp + 0x4u;  // 0028201C add esp, 0x04
    c.edi = c.edi | c.eax;  // 0028201F or edi, eax
loc_00282021:
    c.eax = R32(0x94AF98u);  // 00282021 mov eax, [0x0094AF98]
    c.esi = c.esi + 1u;  // 00282026 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00281FC0;  // 00282029 jl 0x00281FC0
    c.ebx = Pop(c);  // 0028202B pop ebx
loc_0028202C:
    c.ecx = R32(c.esp + 0x18u);  // 0028202C mov ecx, [esp+0x18]
    c.eax = c.edi;  // 00282030 mov eax, edi
    c.edi = Pop(c);  // 00282032 pop edi
    c.esi = Pop(c);  // 00282033 pop esi
    c.eax = c.eax & c.ecx;  // 00282034 and eax, ecx
    c.ebp = Pop(c);  // 00282036 pop ebp
    return Ret(c);  // 00282037 ret
}

// CG_AddLocalEntities (00282040)
// Q3's CG_AddLocalEntities: each active local entity (the list at 0x0095f748) that has ended (+0xc) goes back on the
// free list (0x0094c9d8); the others are added by kind (+8): 0 a model (refEntity +0x3c), 1 culled by distance, 2 a
// tracer
void CG_AddLocalEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0] = X86Xmm{};  // 00282040 xorps xmm0, xmm0
    Push(c, c.edi);  // 00282043 push edi
    c.edi = R32(0x95F748u);  // 00282044 mov edi, [0x0095F748]
    ua = c.edi; ub = 0x95F748u;
    W32(0x972F70u, c.xmm[0].u[0]);  // 00282050 movss [0x00972F70], xmm0
    if (ua == ub) goto loc_002820EB;  // 00282058 jz 0x002820EB
    Push(c, c.ebx);  // 0028205E push ebx
    Push(c, c.esi);  // 0028205F push esi
loc_00282060:
    c.eax = R32(0x97253Cu);  // 00282060 mov eax, [0x0097253C]
    ua = c.eax; ub = R32(c.edi + 0xCu);
    c.ebx = R32(c.edi);  // 00282068 mov ebx, [edi]
    if (int32_t(ua) >= int32_t(ub)) {  // 0028206A jl 0x0028209D
        if (c.ebx == 0) {  // 0028206E jnz 0x0028207D
            Push(c, 0x839910u);  // 00282070 push 0x839910
            CallAt(c, 0x00277630, 0x0028207A);  // 00282075 call 0x00277630
            c.esp = c.esp + 0x4u;  // 0028207A add esp, 0x04
        }
        c.edx = R32(c.edi + 0x4u);  // 0028207D mov edx, [edi+0x04]
        c.ecx = R32(c.edi);  // 00282080 mov ecx, [edi]
        W32(c.ecx + 0x4u, c.edx);  // 00282082 mov [ecx+0x04], edx
        c.eax = R32(c.edi + 0x4u);  // 00282085 mov eax, [edi+0x04]
        c.ecx = R32(c.edi);  // 00282088 mov ecx, [edi]
        c.edx = R32(0x94C9D8u);  // 0028208A mov edx, [0x0094C9D8]
        W32(c.eax, c.ecx);  // 00282090 mov [eax], ecx
        W32(c.edi + 0x4u, c.edx);  // 00282092 mov [edi+0x04], edx
        W32(0x94C9D8u, c.edi);  // 00282095 mov [0x0094C9D8], edi
        goto loc_002820DB;  // 0028209B jmp 0x002820DB
    }
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x8u)))));  // 0028209D movsx ecx, word ptr [edi+0x08]
    c.eax = c.ecx;  // 002820A1 mov eax, ecx
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 002820A3 sub eax, 0x00
    if (ua != ub) {  // 002820A6 jz 0x002820CE
        c.eax = c.eax - 1u;  // 002820A8 dec eax
        if (c.eax != 0) {  // 002820A9 jz 0x002820C7
            c.eax = c.eax - 1u;  // 002820AB dec eax
            if (c.eax != 0) {  // 002820AC jz 0x002820BE
                Push(c, c.ecx);  // 002820AE push ecx
                Push(c, 0x839900u);  // 002820AF push 0x839900
                CallAt(c, 0x00277630, 0x002820B9);  // 002820B4 call 0x00277630
                c.esp = c.esp + 0x8u;  // 002820B9 add esp, 0x08
                goto loc_002820DB;  // 002820BC jmp 0x002820DB
            }
            c.eax = c.edi;  // 002820BE mov eax, edi
            CallAt(c, 0x0027EF60, 0x002820C5);  // 002820C0 call 0x0027EF60
            goto loc_002820DB;  // 002820C5 jmp 0x002820DB
        }
        CallAt(c, 0x00279530, 0x002820CC);  // 002820C7 call 0x00279530
        goto loc_002820DB;  // 002820CC jmp 0x002820DB
    }
    Push(c, 0xFFFFFFFFu);  // 002820CE push 0xFFFFFFFF
    c.esi = c.edi + 0x3Cu;  // 002820D0 lea esi, [edi+0x3C]
    CallAt(c, 0x00238820, 0x002820D8);  // 002820D3 call 0x00238820
    c.esp = c.esp + 0x4u;  // 002820D8 add esp, 0x04
loc_002820DB:
    ua = c.ebx; ub = 0x95F748u;
    c.edi = c.ebx;  // 002820E1 mov edi, ebx
    if (ua != ub) goto loc_00282060;  // 002820E3 jnz 0x00282060
    c.esi = Pop(c);  // 002820E9 pop esi
    c.ebx = Pop(c);  // 002820EA pop ebx
loc_002820EB:
    c.edi = Pop(c);  // 002820EB pop edi
    return Ret(c);  // 002820EC ret
}

// CG_CalcEntityLerpPositions (002821E0)
// Q3's CG_CalcEntityLerpPositions: the origin (+0x60) from the position trajectory (+0x14; type 1: the interpolated
// origin +0x140), moved with its mover from the snapshot's time to now (not for the player); the angles (+0x70) from
// the angle trajectory (+0x38; type 1: between the previous +0x44 and next +0x50 angles by cg.frameInterpolation,
// the short way round)
void CG_CalcEntityLerpPositions(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebx);  // 002821E0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002821E1 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx + 0x14u);  // 002821E5 mov eax, [ebx+0x14]
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 002821EB push edi
    c.edi = c.ebx + 0x14u;  // 002821EC lea edi, [ebx+0x14]
    if (ua == ub) {  // 002821EF jnz 0x0028220E
        c.eax = R32(c.ebx + 0x140u);  // 002821F1 mov eax, [ebx+0x140]
        W32(c.ebx + 0x60u, c.eax);  // 002821F7 mov [ebx+0x60], eax
        c.ecx = R32(c.ebx + 0x144u);  // 002821FA mov ecx, [ebx+0x144]
        W32(c.ebx + 0x64u, c.ecx);  // 00282200 mov [ebx+0x64], ecx
        c.edx = R32(c.ebx + 0x148u);  // 00282203 mov edx, [ebx+0x148]
        W32(c.ebx + 0x68u, c.edx);  // 00282209 mov [ebx+0x68], edx
        goto loc_00282249;  // 0028220C jmp 0x00282249
    }
    c.eax = R32(0x97253Cu);  // 0028220E mov eax, [0x0097253C]
    Push(c, c.esi);  // 00282213 push esi
    c.esi = c.ebx + 0x60u;  // 00282214 lea esi, [ebx+0x60]
    c.ecx = c.esi;  // 00282217 mov ecx, esi
    CallAt(c, 0x002D62C0, 0x0028221E);  // 00282219 call 0x002D62C0
    c.eax = R32(0x95F534u);  // 0028221E mov eax, [0x0095F534]
    if (c.ebx != R32(c.eax + 0x4u)) {  // 00282226 jz 0x00282248
        c.ecx = R32(0x97253Cu);  // 00282228 mov ecx, [0x0097253C]
        c.edx = R32(0x971AA8u);  // 0028222E mov edx, [0x00971AA8]
        c.eax = R32(c.edx + 0x4u);  // 00282234 mov eax, [edx+0x04]
        Push(c, 0x0u);  // 00282237 push 0x00
        Push(c, c.ecx);  // 00282239 push ecx
        c.ecx = R32(c.ebx + 0xCu);  // 0028223A mov ecx, [ebx+0x0C]
        Push(c, c.eax);  // 0028223D push eax
        Push(c, c.ecx);  // 0028223E push ecx
        Push(c, c.esi);  // 0028223F push esi
        CallAt(c, 0x0027FAC0, 0x00282245);  // 00282240 call 0x0027FAC0
        c.esp = c.esp + 0x14u;  // 00282245 add esp, 0x14
    }
    c.esi = Pop(c);  // 00282248 pop esi
loc_00282249:
    c.eax = R32(c.ebx + 0x38u);  // 00282249 mov eax, [ebx+0x38]
    ua = c.eax; ub = 0x1u;
    c.edi = c.ebx + 0x38u;  // 0028224F lea edi, [ebx+0x38]
    if (ua == ub) {  // 00282252 jnz 0x0028232C
        LoadSS(c, 0, R32(c.ebx + 0x50u));  // 00282258 movss xmm0, dword ptr [ebx+0x50]
        LoadSS(c, 1, R32(c.ebx + 0x44u));  // 0028225D movss xmm1, dword ptr [ebx+0x44]
        LoadSS(c, 3, R32(0x83EB60u));  // 00282262 movss xmm3, dword ptr [0x0083EB60]
        LoadSS(c, 2, R32(0x972530u));  // 0028226A movss xmm2, dword ptr [0x00972530]
        c.xmm[4] = c.xmm[0];  // 00282272 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00282275 subss xmm4, xmm1
        fa = c.xmm[4].f[0]; fb = c.xmm[3].f[0];
        LoadSS(c, 4, R32(0x83EBCCu));  // 0028227C movss xmm4, dword ptr [0x0083EBCC]
        if (fa > fb) {  // 00282284 jbe 0x0028228A
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00282286 subss xmm0, xmm4
        }
        LoadSS(c, 5, R32(0x83EBD0u));  // 0028228A movss xmm5, dword ptr [0x0083EBD0]
        c.xmm[6] = c.xmm[0];  // 00282292 movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 00282295 subss xmm6, xmm1
        if (c.xmm[5].f[0] > c.xmm[6].f[0]) {  // 0028229C jbe 0x002822A2
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0028229E addss xmm0, xmm4
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002822A2 subss xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002822A6 mulss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002822AA addss xmm0, xmm1
        W32(c.ebx + 0x70u, c.xmm[0].u[0]);  // 002822AE movss [ebx+0x70], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x54u));  // 002822B3 movss xmm0, dword ptr [ebx+0x54]
        LoadSS(c, 1, R32(c.ebx + 0x48u));  // 002822B8 movss xmm1, dword ptr [ebx+0x48]
        c.xmm[6] = c.xmm[0];  // 002822BD movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 002822C0 subss xmm6, xmm1
        if (c.xmm[6].f[0] > c.xmm[3].f[0]) {  // 002822C7 jbe 0x002822CD
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002822C9 subss xmm0, xmm4
        }
        c.xmm[6] = c.xmm[0];  // 002822CD movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 002822D0 subss xmm6, xmm1
        if (c.xmm[5].f[0] > c.xmm[6].f[0]) {  // 002822D7 jbe 0x002822DD
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002822D9 addss xmm0, xmm4
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002822DD subss xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002822E1 mulss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002822E5 addss xmm0, xmm1
        W32(c.ebx + 0x74u, c.xmm[0].u[0]);  // 002822E9 movss [ebx+0x74], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x58u));  // 002822EE movss xmm0, dword ptr [ebx+0x58]
        LoadSS(c, 1, R32(c.ebx + 0x4Cu));  // 002822F3 movss xmm1, dword ptr [ebx+0x4C]
        c.xmm[6] = c.xmm[0];  // 002822F8 movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 002822FB subss xmm6, xmm1
        if (c.xmm[6].f[0] > c.xmm[3].f[0]) {  // 00282302 jbe 0x00282308
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00282304 subss xmm0, xmm4
        }
        c.xmm[3] = c.xmm[0];  // 00282308 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 0028230B subss xmm3, xmm1
        if (c.xmm[5].f[0] > c.xmm[3].f[0]) {  // 00282312 jbe 0x00282318
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00282314 addss xmm0, xmm4
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00282318 subss xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028231C mulss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00282320 addss xmm0, xmm1
        c.edi = Pop(c);  // 00282324 pop edi
        W32(c.ebx + 0x78u, c.xmm[0].u[0]);  // 00282325 movss [ebx+0x78], xmm0
        c.ebx = Pop(c);  // 0028232A pop ebx
        return Ret(c);  // 0028232B ret
    }
    c.eax = R32(0x97253Cu);  // 0028232C mov eax, [0x0097253C]
    c.ecx = c.ebx + 0x70u;  // 00282331 lea ecx, [ebx+0x70]
    CallAt(c, 0x002D62C0, 0x00282339);  // 00282334 call 0x002D62C0
    c.edi = Pop(c);  // 00282339 pop edi
    c.ebx = Pop(c);  // 0028233A pop ebx
    return Ret(c);  // 0028233B ret
}

// CG_Vehicle (00284BF0)
// a vehicle: lit from above its origin, flag 0x10 instead while it has flag 0x100000 but not 0x400
void CG_Vehicle(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 00284BF0 sub esp, 0x10
    Push(c, c.ebp);  // 00284BF3 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00284BF4 mov ebp, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x10u)));  // 00284BF8 mov al, byte ptr [ebp+0x10]
    if (int8_t((c.eax & 0xFF)) < 0) goto loc_00284CF2;  // 00284BFD js 0x00284CF2
    c.eax = R32(c.ebp + 0x22Cu);  // 00284C03 mov eax, [ebp+0x22C]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 00284C0B mov [esp+0x04], eax
    if (ua == 0) goto loc_00284CF2;  // 00284C0F jz 0x00284CF2
    Push(c, c.ebx);  // 00284C15 push ebx
    Push(c, c.esi);  // 00284C16 push esi
    Push(c, c.edi);  // 00284C17 push edi
    c.esi = c.ebp;  // 00284C18 mov esi, ebp
    CallAt(c, 0x002BE200, 0x00284C1F);  // 00284C1A call 0x002BE200
    c.ebx = c.eax;  // 00284C1F mov ebx, eax
    c.eax = R32(c.ebp + 0x60u);  // 00284C21 mov eax, [ebp+0x60]
    c.ebx = c.ebx + 0x80u;  // 00284C24 add ebx, 0x80
    W32(c.ebx + 0x3Cu, c.eax);  // 00284C2A mov [ebx+0x3C], eax
    c.ecx = R32(c.ebp + 0x64u);  // 00284C2D mov ecx, [ebp+0x64]
    W32(c.ebx + 0x40u, c.ecx);  // 00284C30 mov [ebx+0x40], ecx
    c.edx = R32(c.ebp + 0x68u);  // 00284C33 mov edx, [ebp+0x68]
    W32(c.ebx + 0x44u, c.edx);  // 00284C36 mov [ebx+0x44], edx
    c.eax = R32(c.ebp + 0x60u);  // 00284C39 mov eax, [ebp+0x60]
    W32(c.ebx + 0x48u, c.eax);  // 00284C3C mov [ebx+0x48], eax
    c.ecx = R32(c.ebp + 0x64u);  // 00284C3F mov ecx, [ebp+0x64]
    c.eax = c.ebx + 0x14u;  // 00284C42 lea eax, [ebx+0x14]
    Push(c, c.eax);  // 00284C45 push eax
    W32(c.esp + 0x28u, c.eax);  // 00284C46 mov [esp+0x28], eax
    c.esi = c.eax + 0x18u;  // 00284C4A lea esi, [eax+0x18]
    W32(c.ebx + 0x4Cu, c.ecx);  // 00284C4D mov [ebx+0x4C], ecx
    c.edx = R32(c.ebp + 0x68u);  // 00284C50 mov edx, [ebp+0x68]
    c.eax = c.ebp + 0x70u;  // 00284C53 lea eax, [ebp+0x70]
    Push(c, c.eax);  // 00284C56 push eax
    c.edi = c.esp + 0x1Cu;  // 00284C57 lea edi, [esp+0x1C]
    W32(c.ebx + 0x50u, c.edx);  // 00284C5B mov [ebx+0x50], edx
    CallAt(c, 0x002A2AF0, 0x00284C63);  // 00284C5E call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00284C63 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 00284C66 mov eax, [esp+0x2C]
    c.xmm[1] = c.xmm[0];  // 00284C6A movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 00284C6D subss xmm1, [esp+0x1C]
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 00284C73 movss [eax+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 00284C78 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00284C7B subss xmm0, [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 00284C81 subss xmm1, [esp+0x20]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00284C87 movss [eax+0x14], xmm0
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 00284C8C movss [eax+0x10], xmm1
    c.ecx = R32(c.ebp + 0x60u);  // 00284C91 mov ecx, [ebp+0x60]
    c.eax = R32(c.esp + 0x18u);  // 00284C94 mov eax, [esp+0x18]
    W32(c.ebx + 0x8u, c.ecx);  // 00284C98 mov [ebx+0x08], ecx
    c.edx = R32(c.ebp + 0x64u);  // 00284C9B mov edx, [ebp+0x64]
    W32(c.ebx + 0xCu, c.edx);  // 00284C9E mov [ebx+0x0C], edx
    LoadSS(c, 0, R32(c.ebp + 0x68u));  // 00284CA1 movss xmm0, dword ptr [ebp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 00284CA6 addss xmm0, [0x0083EEAC]
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 00284CAE movss [ebx+0x10], xmm0
    W32(c.ebx + 0x4u, 0x80u);  // 00284CB3 mov dword ptr [ebx+0x04], 0x80
    W32(c.ebx + 0x54u, c.eax);  // 00284CBA mov [ebx+0x54], eax
    W32(c.ebx + 0x58u, c.ebp);  // 00284CBD mov [ebx+0x58], ebp
    W32(c.ebx, 0x1u);  // 00284CC0 mov dword ptr [ebx], 0x01
    c.ebp = R32(c.ebp + 0x10u);  // 00284CC6 mov ebp, [ebp+0x10]
    c.esp = c.esp + 0x8u;  // 00284CC9 add esp, 0x08
    if ((c.ebp & 0x100000u) == 0) goto loc_00284CE3;  // 00284CD2 jz 0x00284CE3
    if ((c.ebp & 0x400u) != 0) goto loc_00284CE3;  // 00284CDA jnz 0x00284CE3
    W32(c.ebx + 0x4u, 0x10u);  // 00284CDC mov dword ptr [ebx+0x04], 0x10
loc_00284CE3:
    Push(c, 0xFFFFFFFFu);  // 00284CE3 push 0xFFFFFFFF
    c.esi = c.ebx;  // 00284CE5 mov esi, ebx
    CallAt(c, 0x00238820, 0x00284CEC);  // 00284CE7 call 0x00238820
    c.esp = c.esp + 0x4u;  // 00284CEC add esp, 0x04
    c.edi = Pop(c);  // 00284CEF pop edi
    c.esi = Pop(c);  // 00284CF0 pop esi
    c.ebx = Pop(c);  // 00284CF1 pop ebx
loc_00284CF2:
    c.ebp = Pop(c);  // 00284CF2 pop ebp
    c.esp = c.esp + 0x10u;  // 00284CF3 add esp, 0x10
    return Ret(c);  // 00284CF6 ret
}

// CG_DObjGetWorldTagMatrix (00284D00)
// the world matrix (4 x 3: axis then origin) of a tag (its name's hash) of the cent's DObj: the tag's matrix in the
// model (0x0027fa50, which builds the skeleton when needed) times the cent's placement (axis from its angles +0x70,
// origin +0x60); 0 (and out untouched) when the DObj has no such tag
void CG_DObjGetWorldTagMatrix(X86Context& c) {
    c.esp = c.esp - 0x3Cu;  // 00284D00 sub esp, 0x3C
    Push(c, c.ebx);  // 00284D03 push ebx
    Push(c, c.ebp);  // 00284D04 push ebp
    c.ebp = R32(c.esp + 0x48u);  // 00284D05 mov ebp, [esp+0x48]
    Push(c, c.edi);  // 00284D09 push edi
    c.edi = c.ecx;  // 00284D0A mov edi, ecx
    CallAt(c, 0x0027FA50, 0x00284D11);  // 00284D0C call 0x0027FA50
    c.ebx = c.eax;  // 00284D11 mov ebx, eax
    if (c.ebx == 0) {  // 00284D15 jnz 0x00284D1E
        c.edi = Pop(c);  // 00284D17 pop edi
        c.ebp = Pop(c);  // 00284D18 pop ebp
        c.ebx = Pop(c);  // 00284D19 pop ebx
        c.esp = c.esp + 0x3Cu;  // 00284D1A add esp, 0x3C
        return Ret(c);  // 00284D1D ret
    }
    Push(c, c.esi);  // 00284D1E push esi
    c.eax = c.esp + 0x1Cu;  // 00284D1F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00284D23 push eax
    c.ecx = c.ebp + 0x70u;  // 00284D24 lea ecx, [ebp+0x70]
    Push(c, c.ecx);  // 00284D27 push ecx
    c.esi = c.esp + 0x3Cu;  // 00284D28 lea esi, [esp+0x3C]
    c.edi = c.esp + 0x18u;  // 00284D2C lea edi, [esp+0x18]
    CallAt(c, 0x002A2AF0, 0x00284D35);  // 00284D30 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00284D35 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x5Cu);  // 00284D38 mov edx, [esp+0x5C]
    c.xmm[1] = c.xmm[0];  // 00284D3C movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 00284D3F subss xmm1, [esp+0x18]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00284D45 movss [esp+0x30], xmm1
    c.xmm[1] = c.xmm[0];  // 00284D4B movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 00284D4E subss xmm0, [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 00284D54 subss xmm1, [esp+0x1C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00284D5A movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x60u));  // 00284D60 movss xmm0, dword ptr [ebp+0x60]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00284D65 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x64u));  // 00284D6B movss xmm0, dword ptr [ebp+0x64]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00284D70 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x68u));  // 00284D76 movss xmm0, dword ptr [ebp+0x68]
    c.esp = c.esp + 0x8u;  // 00284D7B add esp, 0x08
    c.eax = c.esp + 0x1Cu;  // 00284D7E lea eax, [esp+0x1C]
    c.ecx = c.ebx;  // 00284D82 mov ecx, ebx
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00284D84 movss [esp+0x2C], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00284D8A movss [esp+0x48], xmm0
    CallAt(c, 0x00295060, 0x00284D95);  // 00284D90 call 0x00295060
    c.esi = Pop(c);  // 00284D95 pop esi
    c.edi = Pop(c);  // 00284D96 pop edi
    c.ebp = Pop(c);  // 00284D97 pop ebp
    c.eax = 0x1u;  // 00284D98 mov eax, 0x01
    c.ebx = Pop(c);  // 00284D9D pop ebx
    c.esp = c.esp + 0x3Cu;  // 00284D9E add esp, 0x3C
    return Ret(c);  // 00284DA1 ret
}

// CG_ScriptMover (00284DB0)
// a script mover (flag 0x40), drawn without a DObj too when its +0xac is 0xffffff; lit by CG_SetLightingOrigin unless
// so
void CG_ScriptMover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00284DB0 sub esp, 0x10
    Push(c, c.ebp);  // 00284DB3 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00284DB4 mov ebp, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x10u)));  // 00284DB8 mov al, byte ptr [ebp+0x10]
    if (int8_t((c.eax & 0xFF)) < 0) goto loc_00284EB7;  // 00284DBD js 0x00284EB7
    ua = R32(c.ebp + 0xACu); ub = 0xFFFFFFu;
    c.eax = R32(c.ebp + 0x22Cu);  // 00284DCD mov eax, [ebp+0x22C]
    W32(c.esp + 0x18u, c.eax);  // 00284DD3 mov [esp+0x18], eax
    if (ua != ub) {  // 00284DD7 jz 0x00284DE1
        if (c.eax == 0) goto loc_00284EB7;  // 00284DDB jz 0x00284EB7
    }
    Push(c, c.ebx);  // 00284DE1 push ebx
    Push(c, c.esi);  // 00284DE2 push esi
    Push(c, c.edi);  // 00284DE3 push edi
    c.esi = c.ebp;  // 00284DE4 mov esi, ebp
    CallAt(c, 0x002BE200, 0x00284DEB);  // 00284DE6 call 0x002BE200
    c.ebx = c.eax;  // 00284DEB mov ebx, eax
    c.eax = R32(c.ebp + 0x60u);  // 00284DED mov eax, [ebp+0x60]
    c.ebx = c.ebx + 0x80u;  // 00284DF0 add ebx, 0x80
    W32(c.ebx + 0x3Cu, c.eax);  // 00284DF6 mov [ebx+0x3C], eax
    c.ecx = R32(c.ebp + 0x64u);  // 00284DF9 mov ecx, [ebp+0x64]
    W32(c.ebx + 0x40u, c.ecx);  // 00284DFC mov [ebx+0x40], ecx
    c.edx = R32(c.ebp + 0x68u);  // 00284DFF mov edx, [ebp+0x68]
    W32(c.ebx + 0x44u, c.edx);  // 00284E02 mov [ebx+0x44], edx
    c.eax = R32(c.ebp + 0x60u);  // 00284E05 mov eax, [ebp+0x60]
    W32(c.ebx + 0x48u, c.eax);  // 00284E08 mov [ebx+0x48], eax
    c.ecx = R32(c.ebp + 0x64u);  // 00284E0B mov ecx, [ebp+0x64]
    c.eax = c.ebx + 0x14u;  // 00284E0E lea eax, [ebx+0x14]
    Push(c, c.eax);  // 00284E11 push eax
    W32(c.esp + 0x14u, c.eax);  // 00284E12 mov [esp+0x14], eax
    c.esi = c.eax + 0x18u;  // 00284E16 lea esi, [eax+0x18]
    W32(c.ebx + 0x4Cu, c.ecx);  // 00284E19 mov [ebx+0x4C], ecx
    c.edx = R32(c.ebp + 0x68u);  // 00284E1C mov edx, [ebp+0x68]
    c.eax = c.ebp + 0x70u;  // 00284E1F lea eax, [ebp+0x70]
    Push(c, c.eax);  // 00284E22 push eax
    c.edi = c.esp + 0x1Cu;  // 00284E23 lea edi, [esp+0x1C]
    W32(c.ebx + 0x50u, c.edx);  // 00284E27 mov [ebx+0x50], edx
    CallAt(c, 0x002A2AF0, 0x00284E2F);  // 00284E2A call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00284E2F xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x18u);  // 00284E32 mov eax, [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 00284E36 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 00284E39 subss xmm1, [esp+0x1C]
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 00284E3F movss [eax+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 00284E44 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 00284E47 subss xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00284E4D subss xmm0, [esp+0x24]
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 00284E53 movss [eax+0x10], xmm1
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00284E58 movss [eax+0x14], xmm0
    W32(c.ebx + 0x4u, 0x40u);  // 00284E5D mov dword ptr [ebx+0x04], 0x40
    c.eax = R32(c.ebp + 0xACu);  // 00284E64 mov eax, [ebp+0xAC]
    c.esp = c.esp + 0x8u;  // 00284E6A add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFu;
    W32(c.ebx, 0x1u);  // 00284E72 mov dword ptr [ebx], 0x01
    W32(c.ebx + 0x58u, c.ebp);  // 00284E78 mov [ebx+0x58], ebp
    if (ua != ub) {  // 00284E7B jz 0x00284EA1
        c.ecx = R32(c.esp + 0x24u);  // 00284E7D mov ecx, [esp+0x24]
        c.edi = c.ebx;  // 00284E81 mov edi, ebx
        c.eax = c.ebp;  // 00284E83 mov eax, ebp
        W32(c.ebx + 0x54u, c.ecx);  // 00284E85 mov [ebx+0x54], ecx
        CallAt(c, 0x0027BC90, 0x00284E8D);  // 00284E88 call 0x0027BC90
        c.esi = c.ebx;  // 00284E8D mov esi, ebx
        Push(c, 0xFFFFFFFFu);  // 00284E8F push 0xFFFFFFFF
        CallAt(c, 0x00238820, 0x00284E96);  // 00284E91 call 0x00238820
        c.esp = c.esp + 0x4u;  // 00284E96 add esp, 0x04
        c.edi = Pop(c);  // 00284E99 pop edi
        c.esi = Pop(c);  // 00284E9A pop esi
        c.ebx = Pop(c);  // 00284E9B pop ebx
        c.ebp = Pop(c);  // 00284E9C pop ebp
        c.esp = c.esp + 0x10u;  // 00284E9D add esp, 0x10
        return Ret(c);  // 00284EA0 ret
    }
    c.edx = R32(c.esp + 0x24u);  // 00284EA1 mov edx, [esp+0x24]
    c.esi = c.ebx;  // 00284EA5 mov esi, ebx
    Push(c, 0xFFFFFFFFu);  // 00284EA7 push 0xFFFFFFFF
    W32(c.ebx + 0x54u, c.edx);  // 00284EA9 mov [ebx+0x54], edx
    CallAt(c, 0x00238820, 0x00284EB1);  // 00284EAC call 0x00238820
    c.esp = c.esp + 0x4u;  // 00284EB1 add esp, 0x04
    c.edi = Pop(c);  // 00284EB4 pop edi
    c.esi = Pop(c);  // 00284EB5 pop esi
    c.ebx = Pop(c);  // 00284EB6 pop ebx
loc_00284EB7:
    c.ebp = Pop(c);  // 00284EB7 pop ebp
    c.esp = c.esp + 0x10u;  // 00284EB8 add esp, 0x10
    return Ret(c);  // 00284EBB ret
}

// CG_Missile (00284FA0)
// a missile: its weapon (+3; one past bg_lastWeaponIndex 0x0095f4d4 is made 0) gives the refEntity's flags (weapon
// info 0x00975fa8 + weapon * 0xc4, +0xb4) | 0x40
void CG_Missile(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 00284FA0 sub esp, 0x10
    Push(c, c.ebp);  // 00284FA3 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00284FA4 mov ebp, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x10u)));  // 00284FA8 mov al, byte ptr [ebp+0x10]
    if (int8_t((c.eax & 0xFF)) >= 0) {  // 00284FAD js 0x0028508C
        c.eax = uint32_t(R8(c.ebp + 0x3u));  // 00284FB3 movzx eax, byte ptr [ebp+0x03]
        if (int32_t(c.eax) > int32_t(R32(0x95F4D4u))) {  // 00284FBD jle 0x00284FC3
            W8(c.ebp + 0x3u, uint8_t(0x0u));  // 00284FBF mov byte ptr [ebp+0x03], 0x00
        }
        c.eax = R32(c.ebp + 0x22Cu);  // 00284FC3 mov eax, [ebp+0x22C]
        Push(c, c.edi);  // 00284FC9 push edi
        c.edi = uint32_t(R8(c.ebp + 0x3u));  // 00284FCA movzx edi, byte ptr [ebp+0x03]
        c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0xC4u));  // 00284FCE imul edi, edi, 0xC4
        c.edi = c.edi + 0x975FA8u;  // 00284FD4 add edi, 0x975FA8
        ua = c.eax;
        W32(c.esp + 0x8u, c.eax);  // 00284FDC mov [esp+0x08], eax
        if (ua != 0) {  // 00284FE0 jz 0x0028508B
            Push(c, c.ebx);  // 00284FE6 push ebx
            Push(c, c.esi);  // 00284FE7 push esi
            c.esi = c.ebp;  // 00284FE8 mov esi, ebp
            CallAt(c, 0x002BE200, 0x00284FEF);  // 00284FEA call 0x002BE200
            c.ecx = R32(c.ebp + 0x60u);  // 00284FEF mov ecx, [ebp+0x60]
            c.ebx = c.eax;  // 00284FF2 mov ebx, eax
            c.ebx = c.ebx + 0x80u;  // 00284FF4 add ebx, 0x80
            W32(c.ebx + 0x3Cu, c.ecx);  // 00284FFA mov [ebx+0x3C], ecx
            c.edx = R32(c.ebp + 0x64u);  // 00284FFD mov edx, [ebp+0x64]
            W32(c.ebx + 0x40u, c.edx);  // 00285000 mov [ebx+0x40], edx
            c.eax = R32(c.ebp + 0x68u);  // 00285003 mov eax, [ebp+0x68]
            W32(c.ebx + 0x44u, c.eax);  // 00285006 mov [ebx+0x44], eax
            c.ecx = R32(c.ebp + 0x60u);  // 00285009 mov ecx, [ebp+0x60]
            W32(c.ebx + 0x48u, c.ecx);  // 0028500C mov [ebx+0x48], ecx
            c.edx = R32(c.ebp + 0x64u);  // 0028500F mov edx, [ebp+0x64]
            W32(c.ebx + 0x4Cu, c.edx);  // 00285012 mov [ebx+0x4C], edx
            c.eax = R32(c.ebp + 0x68u);  // 00285015 mov eax, [ebp+0x68]
            W32(c.ebx + 0x50u, c.eax);  // 00285018 mov [ebx+0x50], eax
            c.ecx = R32(c.edi + 0xB4u);  // 0028501B mov ecx, [edi+0xB4]
            c.eax = c.ebx + 0x14u;  // 00285021 lea eax, [ebx+0x14]
            Push(c, c.eax);  // 00285024 push eax
            c.edx = c.ebp + 0x70u;  // 00285025 lea edx, [ebp+0x70]
            c.ecx = c.ecx | 0x40u;  // 00285028 or ecx, 0x40
            c.esi = c.eax + 0x18u;  // 0028502B lea esi, [eax+0x18]
            Push(c, c.edx);  // 0028502E push edx
            c.edi = c.esp + 0x1Cu;  // 0028502F lea edi, [esp+0x1C]
            W32(c.ebx + 0x4u, c.ecx);  // 00285033 mov [ebx+0x04], ecx
            W32(c.esp + 0x2Cu, c.eax);  // 00285036 mov [esp+0x2C], eax
            CallAt(c, 0x002A2AF0, 0x0028503F);  // 0028503A call 0x002A2AF0
            c.xmm[0] = X86Xmm{};  // 0028503F xorps xmm0, xmm0
            c.eax = R32(c.esp + 0x2Cu);  // 00285042 mov eax, [esp+0x2C]
            c.xmm[1] = c.xmm[0];  // 00285046 movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 00285049 subss xmm1, [esp+0x1C]
            W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 0028504F movss [eax+0x0C], xmm1
            c.xmm[1] = c.xmm[0];  // 00285054 movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 00285057 subss xmm1, [esp+0x20]
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0028505D subss xmm0, [esp+0x24]
            W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 00285063 movss [eax+0x10], xmm1
            W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00285068 movss [eax+0x14], xmm0
            c.eax = R32(c.esp + 0x18u);  // 0028506D mov eax, [esp+0x18]
            Push(c, 0xFFFFFFFFu);  // 00285071 push 0xFFFFFFFF
            c.esi = c.ebx;  // 00285073 mov esi, ebx
            W32(c.ebx + 0x54u, c.eax);  // 00285075 mov [ebx+0x54], eax
            W32(c.ebx + 0x58u, c.ebp);  // 00285078 mov [ebx+0x58], ebp
            W32(c.ebx, 0x1u);  // 0028507B mov dword ptr [ebx], 0x01
            CallAt(c, 0x00238820, 0x00285086);  // 00285081 call 0x00238820
            c.esp = c.esp + 0xCu;  // 00285086 add esp, 0x0C
            c.esi = Pop(c);  // 00285089 pop esi
            c.ebx = Pop(c);  // 0028508A pop ebx
        }
        c.edi = Pop(c);  // 0028508B pop edi
    }
    c.ebp = Pop(c);  // 0028508C pop ebp
    c.esp = c.esp + 0x10u;  // 0028508D add esp, 0x10
    return Ret(c);  // 00285090 ret
}

// CG_MG42 (002850A0)
// a mounted gun: lit from above its origin
void CG_MG42(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 002850A0 sub esp, 0x10
    Push(c, c.ebp);  // 002850A3 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 002850A4 mov ebp, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x10u)));  // 002850A8 mov al, byte ptr [ebp+0x10]
    if (int8_t((c.eax & 0xFF)) < 0) goto loc_00285185;  // 002850AD js 0x00285185
    c.eax = R32(c.ebp + 0x22Cu);  // 002850B3 mov eax, [ebp+0x22C]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 002850BB mov [esp+0x04], eax
    if (ua == 0) goto loc_00285185;  // 002850BF jz 0x00285185
    Push(c, c.ebx);  // 002850C5 push ebx
    Push(c, c.esi);  // 002850C6 push esi
    Push(c, c.edi);  // 002850C7 push edi
    c.esi = c.ebp;  // 002850C8 mov esi, ebp
    CallAt(c, 0x002BE200, 0x002850CF);  // 002850CA call 0x002BE200
    c.ebx = c.eax;  // 002850CF mov ebx, eax
    c.eax = R32(c.ebp + 0x60u);  // 002850D1 mov eax, [ebp+0x60]
    c.ebx = c.ebx + 0x80u;  // 002850D4 add ebx, 0x80
    W32(c.ebx + 0x3Cu, c.eax);  // 002850DA mov [ebx+0x3C], eax
    c.ecx = R32(c.ebp + 0x64u);  // 002850DD mov ecx, [ebp+0x64]
    W32(c.ebx + 0x40u, c.ecx);  // 002850E0 mov [ebx+0x40], ecx
    c.edx = R32(c.ebp + 0x68u);  // 002850E3 mov edx, [ebp+0x68]
    W32(c.ebx + 0x44u, c.edx);  // 002850E6 mov [ebx+0x44], edx
    c.eax = R32(c.ebp + 0x60u);  // 002850E9 mov eax, [ebp+0x60]
    LoadSS(c, 0, R32(c.ebx + 0x44u));  // 002850EC movss xmm0, dword ptr [ebx+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 002850F1 addss xmm0, [0x0083EEAC]
    W32(c.ebx + 0x48u, c.eax);  // 002850F9 mov [ebx+0x48], eax
    c.ecx = R32(c.ebp + 0x64u);  // 002850FC mov ecx, [ebp+0x64]
    c.eax = R32(c.ebx + 0x3Cu);  // 002850FF mov eax, [ebx+0x3C]
    W32(c.ebx + 0x4Cu, c.ecx);  // 00285102 mov [ebx+0x4C], ecx
    c.edx = R32(c.ebp + 0x68u);  // 00285105 mov edx, [ebp+0x68]
    c.ecx = R32(c.ebx + 0x40u);  // 00285108 mov ecx, [ebx+0x40]
    W32(c.ebx + 0x8u, c.eax);  // 0028510B mov [ebx+0x08], eax
    c.eax = c.ebx + 0x14u;  // 0028510E lea eax, [ebx+0x14]
    W32(c.ebx + 0x50u, c.edx);  // 00285111 mov [ebx+0x50], edx
    Push(c, c.eax);  // 00285114 push eax
    c.edx = c.ebp + 0x70u;  // 00285115 lea edx, [ebp+0x70]
    c.esi = c.eax + 0x18u;  // 00285118 lea esi, [eax+0x18]
    Push(c, c.edx);  // 0028511B push edx
    c.edi = c.esp + 0x1Cu;  // 0028511C lea edi, [esp+0x1C]
    W32(c.ebx + 0xCu, c.ecx);  // 00285120 mov [ebx+0x0C], ecx
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 00285123 movss [ebx+0x10], xmm0
    W32(c.ebx + 0x4u, 0x80u);  // 00285128 mov dword ptr [ebx+0x04], 0x80
    W32(c.esp + 0x2Cu, c.eax);  // 0028512F mov [esp+0x2C], eax
    CallAt(c, 0x002A2AF0, 0x00285138);  // 00285133 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00285138 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 0028513B mov eax, [esp+0x2C]
    c.xmm[1] = c.xmm[0];  // 0028513F movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 00285142 subss xmm1, [esp+0x1C]
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 00285148 movss [eax+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 0028514D movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 00285150 subss xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00285156 subss xmm0, [esp+0x24]
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0028515C movss [eax+0x10], xmm1
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00285161 movss [eax+0x14], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00285166 mov eax, [esp+0x18]
    Push(c, 0xFFFFFFFFu);  // 0028516A push 0xFFFFFFFF
    c.esi = c.ebx;  // 0028516C mov esi, ebx
    W32(c.ebx + 0x54u, c.eax);  // 0028516E mov [ebx+0x54], eax
    W32(c.ebx + 0x58u, c.ebp);  // 00285171 mov [ebx+0x58], ebp
    W32(c.ebx, 0x1u);  // 00285174 mov dword ptr [ebx], 0x01
    CallAt(c, 0x00238820, 0x0028517F);  // 0028517A call 0x00238820
    c.esp = c.esp + 0xCu;  // 0028517F add esp, 0x0C
    c.edi = Pop(c);  // 00285182 pop edi
    c.esi = Pop(c);  // 00285183 pop esi
    c.ebx = Pop(c);  // 00285184 pop ebx
loc_00285185:
    c.ebp = Pop(c);  // 00285185 pop ebp
    c.esp = c.esp + 0x10u;  // 00285186 add esp, 0x10
    return Ret(c);  // 00285189 ret
}

// CG_General (00285190)
// any other model entity, lit by CG_SetLightingOrigin
void CG_General(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 00285190 sub esp, 0x10
    Push(c, c.ebp);  // 00285193 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00285194 mov ebp, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x10u)));  // 00285198 mov al, byte ptr [ebp+0x10]
    if (int8_t((c.eax & 0xFF)) < 0) goto loc_00285259;  // 0028519D js 0x00285259
    c.eax = R32(c.ebp + 0x22Cu);  // 002851A3 mov eax, [ebp+0x22C]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 002851AB mov [esp+0x04], eax
    if (ua == 0) goto loc_00285259;  // 002851AF jz 0x00285259
    Push(c, c.ebx);  // 002851B5 push ebx
    Push(c, c.esi);  // 002851B6 push esi
    Push(c, c.edi);  // 002851B7 push edi
    c.esi = c.ebp;  // 002851B8 mov esi, ebp
    CallAt(c, 0x002BE200, 0x002851BF);  // 002851BA call 0x002BE200
    c.ebx = c.eax;  // 002851BF mov ebx, eax
    c.eax = R32(c.ebp + 0x60u);  // 002851C1 mov eax, [ebp+0x60]
    c.ebx = c.ebx + 0x80u;  // 002851C4 add ebx, 0x80
    W32(c.ebx + 0x3Cu, c.eax);  // 002851CA mov [ebx+0x3C], eax
    c.ecx = R32(c.ebp + 0x64u);  // 002851CD mov ecx, [ebp+0x64]
    W32(c.ebx + 0x40u, c.ecx);  // 002851D0 mov [ebx+0x40], ecx
    c.edx = R32(c.ebp + 0x68u);  // 002851D3 mov edx, [ebp+0x68]
    W32(c.ebx + 0x44u, c.edx);  // 002851D6 mov [ebx+0x44], edx
    c.eax = R32(c.ebp + 0x60u);  // 002851D9 mov eax, [ebp+0x60]
    W32(c.ebx + 0x48u, c.eax);  // 002851DC mov [ebx+0x48], eax
    c.ecx = R32(c.ebp + 0x64u);  // 002851DF mov ecx, [ebp+0x64]
    c.eax = c.ebx + 0x14u;  // 002851E2 lea eax, [ebx+0x14]
    Push(c, c.eax);  // 002851E5 push eax
    W32(c.esp + 0x28u, c.eax);  // 002851E6 mov [esp+0x28], eax
    c.esi = c.eax + 0x18u;  // 002851EA lea esi, [eax+0x18]
    W32(c.ebx + 0x4Cu, c.ecx);  // 002851ED mov [ebx+0x4C], ecx
    c.edx = R32(c.ebp + 0x68u);  // 002851F0 mov edx, [ebp+0x68]
    c.eax = c.ebp + 0x70u;  // 002851F3 lea eax, [ebp+0x70]
    Push(c, c.eax);  // 002851F6 push eax
    c.edi = c.esp + 0x1Cu;  // 002851F7 lea edi, [esp+0x1C]
    W32(c.ebx + 0x50u, c.edx);  // 002851FB mov [ebx+0x50], edx
    CallAt(c, 0x002A2AF0, 0x00285203);  // 002851FE call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00285203 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 00285206 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x18u);  // 0028520A mov ecx, [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 0028520E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 00285211 subss xmm1, [esp+0x1C]
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 00285217 movss [eax+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 0028521C movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 0028521F subss xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00285225 subss xmm0, [esp+0x24]
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0028522B movss [eax+0x10], xmm1
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00285230 movss [eax+0x14], xmm0
    c.edi = c.ebx;  // 00285235 mov edi, ebx
    c.eax = c.ebp;  // 00285237 mov eax, ebp
    W32(c.ebx + 0x54u, c.ecx);  // 00285239 mov [ebx+0x54], ecx
    W32(c.ebx + 0x58u, c.ebp);  // 0028523C mov [ebx+0x58], ebp
    W32(c.ebx, 0x1u);  // 0028523F mov dword ptr [ebx], 0x01
    CallAt(c, 0x0027BC90, 0x0028524A);  // 00285245 call 0x0027BC90
    Push(c, 0xFFFFFFFFu);  // 0028524A push 0xFFFFFFFF
    c.esi = c.ebx;  // 0028524C mov esi, ebx
    CallAt(c, 0x00238820, 0x00285253);  // 0028524E call 0x00238820
    c.esp = c.esp + 0xCu;  // 00285253 add esp, 0x0C
    c.edi = Pop(c);  // 00285256 pop edi
    c.esi = Pop(c);  // 00285257 pop esi
    c.ebx = Pop(c);  // 00285258 pop ebx
loc_00285259:
    c.ebp = Pop(c);  // 00285259 pop ebp
    c.esp = c.esp + 0x10u;  // 0028525A add esp, 0x10
    return Ret(c);  // 0028525D ret
}

// CG_SetViewHandsModel (00285E00)
// CG_SetViewHandsModel: every client (1 .. 0x0095f4d4) whose hands model name (0x009760d4, 0xc4 bytes apart) is not
// name gets it set (0x283120, CG_SetClientHandsModel)
void CG_SetViewHandsModel(X86Context& c) {
    bool below = false;
    c.eax = R32(0x95F4D4u);  // 00285E00 mov eax, [0x0095F4D4]
    Push(c, c.edi);  // 00285E05 push edi
    c.edi = 0x1u;  // 00285E06 mov edi, 0x01
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00285E69;  // 00285E0D jl 0x00285E69
    Push(c, c.ebp);  // 00285E0F push ebp
    Push(c, c.esi);  // 00285E10 push esi
    c.ebp = 0x9760D4u;  // 00285E11 mov ebp, 0x9760D4
loc_00285E16:
    c.esi = c.ebx;  // 00285E16 mov esi, ebx
    c.eax = c.ebp;  // 00285E18 mov eax, ebp
    // 00285E1A lea ebx, [ebx] (filler)
loc_00285E20:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00285E20 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00285E22 mov cl, dl
    below = (c.edx & 0xFF) < uint32_t(R8(c.esi));
    if ((c.edx & 0xFF) != uint32_t(R8(c.esi))) goto loc_00285E44;  // 00285E26 jnz 0x00285E44
    if ((c.ecx & 0xFF) != 0) {  // 00285E2A jz 0x00285E40
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 00285E2C mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 00285E2F mov cl, dl
        below = (c.edx & 0xFF) < uint32_t(R8(c.esi + 0x1u));
        if ((c.edx & 0xFF) != uint32_t(R8(c.esi + 0x1u))) goto loc_00285E44;  // 00285E34 jnz 0x00285E44
        c.eax = c.eax + 0x2u;  // 00285E36 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 00285E39 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_00285E20;  // 00285E3E jnz 0x00285E20
    }
    c.eax = 0u;  // 00285E40 xor eax, eax
    goto loc_00285E49;  // 00285E42 jmp 0x00285E49
loc_00285E44:
    c.eax = below ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, -1
loc_00285E49:
    if (c.eax != 0) {  // 00285E4B jz 0x00285E57
        Push(c, c.ebx);  // 00285E4D push ebx
        Push(c, c.edi);  // 00285E4E push edi
        CallAt(c, 0x00283120, 0x00285E54);  // 00285E4F call 0x00283120
        c.esp = c.esp + 0x8u;  // 00285E54 add esp, 0x08
    }
    c.eax = R32(0x95F4D4u);  // 00285E57 mov eax, [0x0095F4D4]
    c.edi = c.edi + 1u;  // 00285E5C inc edi
    c.ebp = c.ebp + 0xC4u;  // 00285E5D add ebp, 0xC4
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_00285E16;  // 00285E65 jle 0x00285E16
    c.esi = Pop(c);  // 00285E67 pop esi
    c.ebp = Pop(c);  // 00285E68 pop ebp
loc_00285E69:
    c.edi = Pop(c);  // 00285E69 pop edi
    return Ret(c);  // 00285E6A ret
}

// CG_Item (00285E70)
// an item (+6, below 0x88; item info 0x0096bd10 + item * 0x34): registered on first sight (0x00949a98 + item * 8
// still 0) instead of drawn; the refEntity's +0x38 is 1 for an item of kind 1 (+0x24), else 0
void CG_Item(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x6u)));  // 00285E70 mov ax, word ptr [edi+0x06]
    if ((c.eax & 0xFFFF) >= 0x88u) {  // 00285E78 jb 0x00285E8B
        c.eax = (c.eax & 0xFFFF);  // 00285E7A movzx eax, ax
        Push(c, c.eax);  // 00285E7D push eax
        Push(c, 0x839A20u);  // 00285E7E push 0x839A20
        CallAt(c, 0x00277630, 0x00285E88);  // 00285E83 call 0x00277630
        c.esp = c.esp + 0x8u;  // 00285E88 add esp, 0x08
    }
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x10u)));  // 00285E8B mov al, byte ptr [edi+0x10]
    if (int8_t((c.eax & 0xFF)) < 0) goto loc_00285F78;  // 00285E90 js 0x00285F78
    c.eax = uint32_t(R16(c.edi + 0x6u));  // 00285E96 movzx eax, word ptr [edi+0x06]
    SetLow8(c.ecx, uint32_t(R8(c.eax * 8 + 0x949A98u)));  // 00285E9A mov cl, byte ptr [eax*8+0x949A98]
    Push(c, c.ebx);  // 00285EA1 push ebx
    c.ebx = c.eax;  // 00285EA2 mov ebx, eax
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0x34u));  // 00285EA4 imul ebx, ebx, 0x34
    c.ebx = c.ebx + 0x96BD10u;  // 00285EA7 add ebx, 0x96BD10
    if ((c.ecx & 0xFF) == 0) {  // 00285EAF jnz 0x00285EC0
        c.ecx = uint32_t(R16(c.edi + 0x6u));  // 00285EB1 movzx ecx, word ptr [edi+0x06]
        Push(c, c.ecx);  // 00285EB5 push ecx
        CallAt(c, 0x00285D50, 0x00285EBB);  // 00285EB6 call 0x00285D50
        c.esp = c.esp + 0x4u;  // 00285EBB add esp, 0x04
        c.ebx = Pop(c);  // 00285EBE pop ebx
        return Ret(c);  // 00285EBF ret
    }
    Push(c, c.ebp);  // 00285EC0 push ebp
    c.ebp = R32(c.edi + 0x22Cu);  // 00285EC1 mov ebp, [edi+0x22C]
    if (c.ebp == 0) goto loc_00285F76;  // 00285EC9 jz 0x00285F76
    Push(c, c.esi);  // 00285ECF push esi
    c.esi = c.edi;  // 00285ED0 mov esi, edi
    CallAt(c, 0x002BE200, 0x00285ED7);  // 00285ED2 call 0x002BE200
    c.xmm[0] = X86Xmm{};  // 00285ED7 xorps xmm0, xmm0
    c.esi = c.eax;  // 00285EDA mov esi, eax
    c.esi = c.esi + 0x80u;  // 00285EDC add esi, 0x80
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 00285EE2 movss [esi+0x38], xmm0
    if (R32(c.ebx + 0x24u) == 0x1u) {  // 00285EEB jnz 0x00285F2C
        c.edx = c.esi + 0x14u;  // 00285EED lea edx, [esi+0x14]
        Push(c, c.edx);  // 00285EF0 push edx
        c.eax = c.edi + 0x70u;  // 00285EF1 lea eax, [edi+0x70]
        CallAt(c, 0x002A4610, 0x00285EF9);  // 00285EF4 call 0x002A4610
        LoadSS(c, 0, R32(0x83EB20u));  // 00285EF9 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 00285F01 movss [esi+0x38], xmm0
        c.eax = R32(c.edi + 0x60u);  // 00285F06 mov eax, [edi+0x60]
        W32(c.esi + 0x3Cu, c.eax);  // 00285F09 mov [esi+0x3C], eax
        c.ecx = R32(c.edi + 0x64u);  // 00285F0C mov ecx, [edi+0x64]
        W32(c.esi + 0x40u, c.ecx);  // 00285F0F mov [esi+0x40], ecx
        c.edx = R32(c.edi + 0x68u);  // 00285F12 mov edx, [edi+0x68]
        W32(c.esi + 0x44u, c.edx);  // 00285F15 mov [esi+0x44], edx
        c.eax = R32(c.edi + 0x60u);  // 00285F18 mov eax, [edi+0x60]
        W32(c.esi + 0x48u, c.eax);  // 00285F1B mov [esi+0x48], eax
        c.ecx = R32(c.edi + 0x64u);  // 00285F1E mov ecx, [edi+0x64]
        W32(c.esi + 0x4Cu, c.ecx);  // 00285F21 mov [esi+0x4C], ecx
        c.edx = R32(c.edi + 0x68u);  // 00285F24 mov edx, [edi+0x68]
        W32(c.esi + 0x50u, c.edx);  // 00285F27 mov [esi+0x50], edx
        goto loc_00285F5C;  // 00285F2A jmp 0x00285F5C
    }
    c.eax = c.esi + 0x14u;  // 00285F2C lea eax, [esi+0x14]
    Push(c, c.eax);  // 00285F2F push eax
    c.eax = c.edi + 0x70u;  // 00285F30 lea eax, [edi+0x70]
    CallAt(c, 0x002A4610, 0x00285F38);  // 00285F33 call 0x002A4610
    c.ecx = R32(c.edi + 0x60u);  // 00285F38 mov ecx, [edi+0x60]
    W32(c.esi + 0x3Cu, c.ecx);  // 00285F3B mov [esi+0x3C], ecx
    c.edx = R32(c.edi + 0x64u);  // 00285F3E mov edx, [edi+0x64]
    W32(c.esi + 0x40u, c.edx);  // 00285F41 mov [esi+0x40], edx
    c.eax = R32(c.edi + 0x68u);  // 00285F44 mov eax, [edi+0x68]
    W32(c.esi + 0x44u, c.eax);  // 00285F47 mov [esi+0x44], eax
    c.ecx = R32(c.edi + 0x60u);  // 00285F4A mov ecx, [edi+0x60]
    W32(c.esi + 0x48u, c.ecx);  // 00285F4D mov [esi+0x48], ecx
    c.edx = R32(c.edi + 0x64u);  // 00285F50 mov edx, [edi+0x64]
    W32(c.esi + 0x4Cu, c.edx);  // 00285F53 mov [esi+0x4C], edx
    c.eax = R32(c.edi + 0x68u);  // 00285F56 mov eax, [edi+0x68]
    W32(c.esi + 0x50u, c.eax);  // 00285F59 mov [esi+0x50], eax
loc_00285F5C:
    c.esp = c.esp + 0x4u;  // 00285F5C add esp, 0x04
    Push(c, 0xFFFFFFFFu);  // 00285F5F push 0xFFFFFFFF
    W32(c.esi + 0x54u, c.ebp);  // 00285F61 mov [esi+0x54], ebp
    W32(c.esi + 0x58u, c.edi);  // 00285F64 mov [esi+0x58], edi
    W32(c.esi, 0x1u);  // 00285F67 mov dword ptr [esi], 0x01
    CallAt(c, 0x00238820, 0x00285F72);  // 00285F6D call 0x00238820
    c.esp = c.esp + 0x4u;  // 00285F72 add esp, 0x04
    c.esi = Pop(c);  // 00285F75 pop esi
loc_00285F76:
    c.ebp = Pop(c);  // 00285F76 pop ebp
    c.ebx = Pop(c);  // 00285F77 pop ebx
loc_00285F78:
    return Ret(c);  // 00285F78 ret
}

// CG_CalcLinkedViewOrigin (00286340)
// CG_CalcLinkedViewOrigin: with the player linked (cg.predictedPlayerState pm_flags 0x00972610 & 0x6000) to a live
// entity (handle 0x009729b8) and 0x009729b4 set, the view origin (0x00972bf0) is that entity's trajectory now (its
// +0x38) moved by its +0x90/+0x94, and the third person origin (0x00972bb0) its "tag_player" bone's origin, z less the
// view height (0x009725fc). A model without the bone stops the game (__break); the game then reads its unwritten
// frame, so that path is not followed here past the break
void CG_CalcLinkedViewOrigin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x972610u);  // 00286340 mov eax, [0x00972610]
    c.esp = c.esp - 0x40u;  // 00286345 sub esp, 0x40
    if ((((c.eax >> 8) & 0xFF) & 0x60u) == 0) goto loc_0028648D;  // 0028634B jz 0x0028648D
    c.ecx = R32(0x9729B8u);  // 00286351 mov ecx, [0x009729B8]
    c.eax = c.ecx;  // 00286357 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00286359 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0028648D;  // 00286363 jnl 0x0028648D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00286369 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00286370 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0028648D;  // 00286375 jnz 0x0028648D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0028637B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0028648D;  // 00286384 jz 0x0028648D
    c.eax = R32(0x9729B4u);  // 0028638A mov eax, [0x009729B4]
    if (c.eax == 0) goto loc_0028648D;  // 00286391 jz 0x0028648D
    Push(c, c.edi);  // 00286397 push edi
    c.eax = 0x9729B8u;  // 00286398 mov eax, 0x9729B8
    CallAt(c, 0x00013860, 0x002863A2);  // 0028639D call 0x00013860
    c.edi = c.eax;  // 002863A2 mov edi, eax
    c.eax = R32(0x97253Cu);  // 002863A4 mov eax, [0x0097253C]
    c.edi = c.edi + 0x38u;  // 002863A9 add edi, 0x38
    c.ecx = 0x972BF0u;  // 002863AC mov ecx, 0x972BF0
    CallAt(c, 0x002D62C0, 0x002863B6);  // 002863B1 call 0x002D62C0
    c.eax = 0x9729B8u;  // 002863B6 mov eax, 0x9729B8
    CallAt(c, 0x00013860, 0x002863C0);  // 002863BB call 0x00013860
    c.edi = c.eax;  // 002863C0 mov edi, eax
    if ((uint32_t(R8(0x98EBE0u)) & 0x1u) == 0) {  // 002863C9 jnz 0x002863E7
        c.eax = R32(0x98EBE0u);  // 002863CB mov eax, [0x0098EBE0]
        c.eax = c.eax | 0x1u;  // 002863D0 or eax, 0x01
        c.edx = 0x838A54u;  // 002863D3 mov edx, 0x838A54
        W32(0x98EBE0u, c.eax);  // 002863D8 mov [0x0098EBE0], eax
        CallAt(c, 0x00292FE0, 0x002863E2);  // 002863DD call 0x00292FE0
        W32(0x98EBDCu, c.eax);  // 002863E2 mov [0x0098EBDC], eax
    }
    c.eax = R32(c.edi + 0x22Cu);  // 002863E7 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_00286413;  // 002863EF jz 0x00286413
    Push(c, c.esi);  // 002863F1 push esi
    c.esi = R32(0x98EBDCu);  // 002863F2 mov esi, [0x0098EBDC]
    CallAt(c, 0x0023AEA0, 0x002863FD);  // 002863F8 call 0x0023AEA0
    ua = c.eax;
    c.esi = Pop(c);  // 002863FF pop esi
    if (int32_t(ua) < 0) goto loc_00286413;  // 00286400 jl 0x00286413
    c.ecx = c.esp + 0x4u;  // 00286402 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00286406 push ecx
    Push(c, c.eax);  // 00286407 push eax
    Push(c, c.edi);  // 00286408 push edi
    CallAt(c, 0x002E3780, 0x0028640E);  // 00286409 call 0x002E3780
    c.esp = c.esp + 0xCu;  // 0028640E add esp, 0x0C
    goto loc_00286422;  // 00286411 jmp 0x00286422
loc_00286413:
    Push(c, 0x838A04u);  // 00286413 push 0x838A04
    Push(c, 0x1u);  // 00286418 push 0x01
    CallAt(c, 0x002938F0, 0x0028641F);  // 0028641A call 0x002938F0
    c.esp = c.esp + 0x8u;  // 0028641F add esp, 0x08
loc_00286422:
    LoadSS(c, 0, R32(c.edi + 0x90u));  // 00286422 movss xmm0, dword ptr [edi+0x90]
    LoadSS(c, 1, R32(c.edi + 0x94u));  // 0028642A movss xmm1, dword ptr [edi+0x94]
    LoadSS(c, 2, R32(0x972BF0u));  // 00286432 movss xmm2, dword ptr [0x00972BF0]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0028643A addss xmm2, xmm0
    LoadSS(c, 0, R32(0x972BF4u));  // 0028643E movss xmm0, dword ptr [0x00972BF4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00286446 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0028644A movss xmm1, dword ptr [esp+0x34]
    W32(0x972BF4u, c.xmm[0].u[0]);  // 00286450 movss [0x00972BF4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00286458 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x9725FCu);  // 0028645E subss xmm0, [0x009725FC]
    W32(0x972BB0u, c.xmm[1].u[0]);  // 00286466 movss [0x00972BB0], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0028646E movss xmm1, dword ptr [esp+0x38]
    W32(0x972BF0u, c.xmm[2].u[0]);  // 00286474 movss [0x00972BF0], xmm2
    W32(0x972BB4u, c.xmm[1].u[0]);  // 0028647C movss [0x00972BB4], xmm1
    W32(0x972BB8u, c.xmm[0].u[0]);  // 00286484 movss [0x00972BB8], xmm0
    c.edi = Pop(c);  // 0028648C pop edi
loc_0028648D:
    c.esp = c.esp + 0x40u;  // 0028648D add esp, 0x40
    return Ret(c);  // 00286490 ret
}

// CG_InterpolatePlayerState (00287D60)
// Q3's CG_InterpolatePlayerState: cg.predictedPlayerState (0x972550) from the next snapshot's player state, with the
// weapon's def (0x972acc); with grab_angles the latest user command's view angles applied (PM_UpdateViewAngles, with
// CG_Trace); then, while the next snapshot is later than the current one, the bob cycle (wrapping at 256), +0x500,
// the origin, velocity, the delta angles (+0x47c..) and, unless grabbed, the view angles (+0xac..) lerped between them
// by how far cg.time is between their server times
void CG_InterpolatePlayerState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x2Cu;  // 00287D60 sub esp, 0x2C
    Push(c, c.ebx);  // 00287D63 push ebx
    c.ebx = R32(0x971AA8u);  // 00287D64 mov ebx, [0x00971AA8]
    Push(c, c.ebp);  // 00287D6A push ebp
    c.ebp = R32(0x971AACu);  // 00287D6B mov ebp, [0x00971AAC]
    Push(c, c.esi);  // 00287D71 push esi
    Push(c, c.edi);  // 00287D72 push edi
    c.esi = c.ebp + 0x10u;  // 00287D73 lea esi, [ebp+0x10]
    c.ecx = 0x148u;  // 00287D76 mov ecx, 0x148
    c.edi = 0x972550u;  // 00287D7B mov edi, 0x972550
    x86_rep_movs(c, kernel::g_base, 4);  // 00287D80 rep movsd
    c.eax = R32(0x9725D0u);  // 00287D82 mov eax, [0x009725D0]
    c.ecx = R32(0x95F4D8u);  // 00287D87 mov ecx, [0x0095F4D8]
    c.esi = R32(c.esp + 0x40u);  // 00287D8D mov esi, [esp+0x40]
    ua = c.esi;
    c.edx = R32(c.ecx + c.eax * 4);  // 00287D93 mov edx, [ecx+eax*4]
    W32(0x972ACCu, c.edx);  // 00287D96 mov [0x00972ACC], edx
    if (ua != 0) {  // 00287D9C jz 0x00287DC4
        c.eax = R32(0x9622ACu);  // 00287D9E mov eax, [0x009622AC]
        c.edx = c.esp + 0x10u;  // 00287DA3 lea edx, [esp+0x10]
        CallAt(c, 0x002AC630, 0x00287DAC);  // 00287DA7 call 0x002AC630
        c.eax = c.edx;  // 00287DAC mov eax, edx
        Push(c, 0x286C60u);  // 00287DAE push 0x286C60
        Push(c, c.eax);  // 00287DB3 push eax
        c.ecx = c.edx;  // 00287DB4 mov ecx, edx
        Push(c, c.ecx);  // 00287DB6 push ecx
        c.eax = 0x972550u;  // 00287DB7 mov eax, 0x972550
        CallAt(c, 0x002E5530, 0x00287DC1);  // 00287DBC call 0x002E5530
        c.esp = c.esp + 0xCu;  // 00287DC1 add esp, 0x0C
    }
    c.eax = R32(c.ebp + 0x4u);  // 00287DC4 mov eax, [ebp+0x04]
    c.ecx = R32(c.ebx + 0x4u);  // 00287DC7 mov ecx, [ebx+0x04]
    if (int32_t(c.eax) > int32_t(c.ecx)) {  // 00287DCC jle 0x00288091
        c.edx = R32(0x97253Cu);  // 00287DD2 mov edx, [0x0097253C]
        c.eax = c.eax - c.ecx;  // 00287DD8 sub eax, ecx
        c.edx = c.edx - c.ecx;  // 00287DDA sub edx, ecx
        c.ecx = R32(c.ebx + 0x38u);  // 00287DDC mov ecx, [ebx+0x38]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00287DDF cvtsi2ss xmm0, eax
        c.eax = R32(c.ebp + 0x38u);  // 00287DE3 mov eax, [ebp+0x38]
        ua = c.eax; ub = c.ecx;
        c.xmm[1].f[0] = float(int32_t(c.edx));  // 00287DE8 cvtsi2ss xmm1, edx
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00287DEC divss xmm1, xmm0
        if (int32_t(ua) < int32_t(ub)) {  // 00287DF0 jnl 0x00287DF7
            c.eax = c.eax + 0x100u;  // 00287DF2 add eax, 0x100
        }
        c.ecx = R32(c.ebx + 0x38u);  // 00287DF7 mov ecx, [ebx+0x38]
        LoadSS(c, 4, R32(0x83EB60u));  // 00287DFA movss xmm4, dword ptr [0x0083EB60]
        LoadSS(c, 3, R32(0x83EBCCu));  // 00287E02 movss xmm3, dword ptr [0x0083EBCC]
        LoadSS(c, 5, R32(0x83EBD0u));  // 00287E0A movss xmm5, dword ptr [0x0083EBD0]
        c.eax = c.eax - c.ecx;  // 00287E12 sub eax, ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00287E14 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287E18 mulss xmm0, xmm1
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00287E1C cvttss2si eax, xmm0
        c.eax = c.eax + c.ecx;  // 00287E20 add eax, ecx
        ua = c.esi;
        W32(0x972578u, c.eax);  // 00287E24 mov [0x00972578], eax
        LoadSS(c, 0, R32(c.ebp + 0x500u));  // 00287E29 movss xmm0, dword ptr [ebp+0x500]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x500u);  // 00287E31 subss xmm0, [ebx+0x500]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287E39 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x500u));  // 00287E3D addss xmm0, [ebx+0x500]
        W32(0x972A40u, c.xmm[0].u[0]);  // 00287E45 movss [0x00972A40], xmm0
        LoadSS(c, 0, R32(c.ebp + 0x10u));  // 00287E4D movss xmm0, dword ptr [ebp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x10u);  // 00287E52 subss xmm0, [ebx+0x10]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287E57 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x10u));  // 00287E5B addss xmm0, [ebx+0x10]
        W32(0x972550u, c.xmm[0].u[0]);  // 00287E60 movss [0x00972550], xmm0
        if (ua == 0) {  // 00287E68 jnz 0x00287EAE
            LoadSS(c, 0, R32(c.ebp + 0xACu));  // 00287E6A movss xmm0, dword ptr [ebp+0xAC]
            LoadSS(c, 2, R32(c.ebx + 0xACu));  // 00287E72 movss xmm2, dword ptr [ebx+0xAC]
            c.xmm[6] = c.xmm[0];  // 00287E7A movaps xmm6, xmm0
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00287E7D subss xmm6, xmm2
            if (c.xmm[6].f[0] > c.xmm[4].f[0]) {  // 00287E84 jbe 0x00287E8A
                c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00287E86 subss xmm0, xmm3
            }
            c.xmm[6] = c.xmm[0];  // 00287E8A movaps xmm6, xmm0
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00287E8D subss xmm6, xmm2
            if (c.xmm[5].f[0] > c.xmm[6].f[0]) {  // 00287E94 jbe 0x00287E9A
                c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00287E96 addss xmm0, xmm3
            }
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00287E9A subss xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287E9E mulss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00287EA2 addss xmm0, xmm2
            W32(0x9725ECu, c.xmm[0].u[0]);  // 00287EA6 movss [0x009725EC], xmm0
        }
        LoadSS(c, 0, R32(c.ebp + 0x20u));  // 00287EAE movss xmm0, dword ptr [ebp+0x20]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x20u);  // 00287EB3 subss xmm0, [ebx+0x20]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287EB8 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x20u));  // 00287EBC addss xmm0, [ebx+0x20]
        W32(0x972560u, c.xmm[0].u[0]);  // 00287EC1 movss [0x00972560], xmm0
        LoadSS(c, 0, R32(c.ebp + 0x47Cu));  // 00287EC9 movss xmm0, dword ptr [ebp+0x47C]
        LoadSS(c, 2, R32(c.ebx + 0x47Cu));  // 00287ED1 movss xmm2, dword ptr [ebx+0x47C]
        c.xmm[6] = c.xmm[0];  // 00287ED9 movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00287EDC subss xmm6, xmm2
        if (c.xmm[6].f[0] > c.xmm[4].f[0]) {  // 00287EE3 jbe 0x00287EE9
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00287EE5 subss xmm0, xmm3
        }
        c.xmm[6] = c.xmm[0];  // 00287EE9 movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00287EEC subss xmm6, xmm2
        if (c.xmm[5].f[0] > c.xmm[6].f[0]) {  // 00287EF3 jbe 0x00287EF9
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00287EF5 addss xmm0, xmm3
        }
        ua = c.esi;
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00287EFB subss xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287EFF mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00287F03 addss xmm0, xmm2
        W32(0x9729BCu, c.xmm[0].u[0]);  // 00287F07 movss [0x009729BC], xmm0
        LoadSS(c, 0, R32(c.ebp + 0x14u));  // 00287F0F movss xmm0, dword ptr [ebp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x14u);  // 00287F14 subss xmm0, [ebx+0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287F19 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x14u));  // 00287F1D addss xmm0, [ebx+0x14]
        W32(0x972554u, c.xmm[0].u[0]);  // 00287F22 movss [0x00972554], xmm0
        if (ua == 0) {  // 00287F2A jnz 0x00287F70
            LoadSS(c, 0, R32(c.ebp + 0xB0u));  // 00287F2C movss xmm0, dword ptr [ebp+0xB0]
            LoadSS(c, 2, R32(c.ebx + 0xB0u));  // 00287F34 movss xmm2, dword ptr [ebx+0xB0]
            c.xmm[6] = c.xmm[0];  // 00287F3C movaps xmm6, xmm0
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00287F3F subss xmm6, xmm2
            if (c.xmm[6].f[0] > c.xmm[4].f[0]) {  // 00287F46 jbe 0x00287F4C
                c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00287F48 subss xmm0, xmm3
            }
            c.xmm[6] = c.xmm[0];  // 00287F4C movaps xmm6, xmm0
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00287F4F subss xmm6, xmm2
            if (c.xmm[5].f[0] > c.xmm[6].f[0]) {  // 00287F56 jbe 0x00287F5C
                c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00287F58 addss xmm0, xmm3
            }
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00287F5C subss xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287F60 mulss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00287F64 addss xmm0, xmm2
            W32(0x9725F0u, c.xmm[0].u[0]);  // 00287F68 movss [0x009725F0], xmm0
        }
        LoadSS(c, 0, R32(c.ebp + 0x24u));  // 00287F70 movss xmm0, dword ptr [ebp+0x24]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x24u);  // 00287F75 subss xmm0, [ebx+0x24]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287F7A mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x24u));  // 00287F7E addss xmm0, [ebx+0x24]
        W32(0x972564u, c.xmm[0].u[0]);  // 00287F83 movss [0x00972564], xmm0
        LoadSS(c, 0, R32(c.ebp + 0x480u));  // 00287F8B movss xmm0, dword ptr [ebp+0x480]
        LoadSS(c, 2, R32(c.ebx + 0x480u));  // 00287F93 movss xmm2, dword ptr [ebx+0x480]
        c.xmm[6] = c.xmm[0];  // 00287F9B movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00287F9E subss xmm6, xmm2
        if (c.xmm[6].f[0] > c.xmm[4].f[0]) {  // 00287FA5 jbe 0x00287FAB
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00287FA7 subss xmm0, xmm3
        }
        c.xmm[6] = c.xmm[0];  // 00287FAB movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00287FAE subss xmm6, xmm2
        if (c.xmm[5].f[0] > c.xmm[6].f[0]) {  // 00287FB5 jbe 0x00287FBB
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00287FB7 addss xmm0, xmm3
        }
        ua = c.esi;
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00287FBD subss xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287FC1 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00287FC5 addss xmm0, xmm2
        W32(0x9729C0u, c.xmm[0].u[0]);  // 00287FC9 movss [0x009729C0], xmm0
        LoadSS(c, 0, R32(c.ebp + 0x18u));  // 00287FD1 movss xmm0, dword ptr [ebp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x18u);  // 00287FD6 subss xmm0, [ebx+0x18]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00287FDB mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x18u));  // 00287FDF addss xmm0, [ebx+0x18]
        W32(0x972558u, c.xmm[0].u[0]);  // 00287FE4 movss [0x00972558], xmm0
        if (ua == 0) {  // 00287FEC jnz 0x00288032
            LoadSS(c, 0, R32(c.ebp + 0xB4u));  // 00287FEE movss xmm0, dword ptr [ebp+0xB4]
            LoadSS(c, 2, R32(c.ebx + 0xB4u));  // 00287FF6 movss xmm2, dword ptr [ebx+0xB4]
            c.xmm[6] = c.xmm[0];  // 00287FFE movaps xmm6, xmm0
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00288001 subss xmm6, xmm2
            if (c.xmm[6].f[0] > c.xmm[4].f[0]) {  // 00288008 jbe 0x0028800E
                c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0028800A subss xmm0, xmm3
            }
            c.xmm[6] = c.xmm[0];  // 0028800E movaps xmm6, xmm0
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00288011 subss xmm6, xmm2
            if (c.xmm[5].f[0] > c.xmm[6].f[0]) {  // 00288018 jbe 0x0028801E
                c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0028801A addss xmm0, xmm3
            }
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0028801E subss xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00288022 mulss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00288026 addss xmm0, xmm2
            W32(0x9725F4u, c.xmm[0].u[0]);  // 0028802A movss [0x009725F4], xmm0
        }
        LoadSS(c, 0, R32(c.ebp + 0x28u));  // 00288032 movss xmm0, dword ptr [ebp+0x28]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x28u);  // 00288037 subss xmm0, [ebx+0x28]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028803C mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x28u));  // 00288040 addss xmm0, [ebx+0x28]
        W32(0x972568u, c.xmm[0].u[0]);  // 00288045 movss [0x00972568], xmm0
        LoadSS(c, 0, R32(c.ebp + 0x484u));  // 0028804D movss xmm0, dword ptr [ebp+0x484]
        LoadSS(c, 2, R32(c.ebx + 0x484u));  // 00288055 movss xmm2, dword ptr [ebx+0x484]
        c.xmm[6] = c.xmm[0];  // 0028805D movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 00288060 subss xmm6, xmm2
        if (c.xmm[6].f[0] > c.xmm[4].f[0]) {  // 00288067 jbe 0x0028806D
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00288069 subss xmm0, xmm3
        }
        c.xmm[4] = c.xmm[0];  // 0028806D movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 00288070 subss xmm4, xmm2
        if (c.xmm[5].f[0] > c.xmm[4].f[0]) {  // 00288077 jbe 0x0028807D
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00288079 addss xmm0, xmm3
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0028807D subss xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00288081 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00288085 addss xmm0, xmm2
        W32(0x9729C4u, c.xmm[0].u[0]);  // 00288089 movss [0x009729C4], xmm0
    }
    c.edi = Pop(c);  // 00288091 pop edi
    c.esi = Pop(c);  // 00288092 pop esi
    c.ebp = Pop(c);  // 00288093 pop ebp
    c.ebx = Pop(c);  // 00288094 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00288095 add esp, 0x2C
    return Ret(c);  // 00288098 ret
}

// CG_UpdateFlashSound (00288510)
// an entity's weapon flash timer (+0x41c, ms) counted down by the frame's time while it runs, with the weapon's
// flash sound (weapon def +8) kept playing at "tag_flash" (its hash kept at 0x0098f1c4 once made): kind 0x0b while
// the timer is still on, 0x0c on its last frame. The tag's place is looked up (the player's view model or the
// cent's DObj, else its trajectory) as the game does, though nothing reads it.
void CG_UpdateFlashSound(X86Context& c) {
    Push(c, c.ebp);  // 00288510 push ebp
    c.ebp = c.esp;  // 00288511 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00288513 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x5Cu;  // 00288516 sub esp, 0x5C
    SetLow8(c.ecx, uint32_t(R8(0x98F1C8u)));  // 00288519 mov cl, byte ptr [0x0098F1C8]
    Push(c, c.edi);  // 0028851F push edi
    c.edi = uint32_t(R8(c.esi + 0x3u));  // 00288520 movzx edi, byte ptr [esi+0x03]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0xC4u));  // 00288524 imul edi, edi, 0xC4
    c.eax = 0x1u;  // 0028852A mov eax, 0x01
    c.edi = c.edi + 0x975FA8u;  // 0028852F add edi, 0x975FA8
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 00288537 jnz 0x00288558
        c.ecx = R32(0x98F1C8u);  // 00288539 mov ecx, [0x0098F1C8]
        c.ecx = c.ecx | c.eax;  // 0028853F or ecx, eax
        c.edx = 0x8389C0u;  // 00288541 mov edx, 0x8389C0
        W32(0x98F1C8u, c.ecx);  // 00288546 mov [0x0098F1C8], ecx
        CallAt(c, 0x00292FE0, 0x00288551);  // 0028854C call 0x00292FE0
        W32(0x98F1C4u, c.eax);  // 00288551 mov [0x0098F1C4], eax
        goto loc_0028855D;  // 00288556 jmp 0x0028855D
    }
    c.eax = R32(0x98F1C4u);  // 00288558 mov eax, [0x0098F1C4]
loc_0028855D:
    c.ecx = R32(c.esi + 0x41Cu);  // 0028855D mov ecx, [esi+0x41C]
    if (int32_t(c.ecx) <= 0) goto loc_00288618;  // 00288565 jle 0x00288618
    c.ecx = c.ecx - R32(0x972534u);  // 0028856B sub ecx, [0x00972534]
    c.edx = R32(c.esi + 0x224u);  // 00288571 mov edx, [esi+0x224]
    W32(c.esi + 0x41Cu, c.ecx);  // 00288577 mov [esi+0x41C], ecx
    c.ecx = R32(0x971AA8u);  // 0028857D mov ecx, [0x00971AA8]
    c.ecx = R32(c.ecx + 0x8Cu);  // 00288583 mov ecx, [ecx+0x8C]
    if (c.edx == c.ecx) {  // 0028858B jnz 0x002885A2
        c.edi = R32(c.edi);  // 0028858D mov edi, [edi]
        if (c.edi == 0) goto loc_002885BE;  // 00288591 jz 0x002885BE
        c.edx = c.esp + 0x20u;  // 00288593 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00288597 push edx
        CallAt(c, 0x0027F920, 0x0028859D);  // 00288598 call 0x0027F920
        c.esp = c.esp + 0x4u;  // 0028859D add esp, 0x04
        goto loc_002885BA;  // 002885A0 jmp 0x002885BA
    }
    c.ecx = R32(c.esi + 0x22Cu);  // 002885A2 mov ecx, [esi+0x22C]
    if (c.ecx == 0) goto loc_002885BE;  // 002885AA jz 0x002885BE
    c.edx = c.esp + 0x20u;  // 002885AC lea edx, [esp+0x20]
    Push(c, c.edx);  // 002885B0 push edx
    Push(c, c.esi);  // 002885B1 push esi
    CallAt(c, 0x00284D00, 0x002885B7);  // 002885B2 call 0x00284D00
    c.esp = c.esp + 0x8u;  // 002885B7 add esp, 0x08
loc_002885BA:
    if (c.eax != 0) goto loc_002885CF;  // 002885BC jnz 0x002885CF
loc_002885BE:
    c.eax = R32(0x97253Cu);  // 002885BE mov eax, [0x0097253C]
    c.edi = c.esi + 0x14u;  // 002885C3 lea edi, [esi+0x14]
    c.ecx = c.esp + 0x10u;  // 002885C6 lea ecx, [esp+0x10]
    CallAt(c, 0x002D62C0, 0x002885CF);  // 002885CA call 0x002D62C0
loc_002885CF:
    c.eax = R32(c.esi + 0x41Cu);  // 002885CF mov eax, [esi+0x41C]
    if (int32_t(c.eax) > 0) {  // 002885D7 jle 0x002885FB
        c.eax = uint32_t(R8(c.esi + 0x3u));  // 002885D9 movzx eax, byte ptr [esi+0x03]
        c.ecx = R32(0x95F4D8u);  // 002885DD mov ecx, [0x0095F4D8]
        c.edx = R32(c.ecx + c.eax * 4);  // 002885E3 mov edx, [ecx+eax*4]
        c.eax = R32(c.edx + 0x8u);  // 002885E6 mov eax, [edx+0x08]
        Push(c, 0xBu);  // 002885E9 push 0x0B
        Push(c, c.eax);  // 002885EB push eax
        c.eax = c.esi;  // 002885EC mov eax, esi
        CallAt(c, 0x002A62D0, 0x002885F3);  // 002885EE call 0x002A62D0
        c.esp = c.esp + 0x8u;  // 002885F3 add esp, 0x08
        c.edi = Pop(c);  // 002885F6 pop edi
        c.esp = c.ebp;  // 002885F7 mov esp, ebp
        c.ebp = Pop(c);  // 002885F9 pop ebp
        return Ret(c);  // 002885FA ret
    }
    c.ecx = uint32_t(R8(c.esi + 0x3u));  // 002885FB movzx ecx, byte ptr [esi+0x03]
    c.edx = R32(0x95F4D8u);  // 002885FF mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 00288605 mov eax, [edx+ecx*4]
    c.ecx = R32(c.eax + 0x8u);  // 00288608 mov ecx, [eax+0x08]
    Push(c, 0xCu);  // 0028860B push 0x0C
    Push(c, c.ecx);  // 0028860D push ecx
    c.eax = c.esi;  // 0028860E mov eax, esi
    CallAt(c, 0x002A62D0, 0x00288615);  // 00288610 call 0x002A62D0
    c.esp = c.esp + 0x8u;  // 00288615 add esp, 0x08
loc_00288618:
    c.edi = Pop(c);  // 00288618 pop edi
    c.esp = c.ebp;  // 00288619 mov esp, ebp
    c.ebp = Pop(c);  // 0028861B pop ebp
    return Ret(c);  // 0028861C ret
}

// CG_BulletWhizBy (00288620)
// the whiz of a bullet passing the view: the view's nearest point on the line from start to end (at least 64 along it
// and no more than 64 past its end), within 140 of the view, plays "WhizBySound" at the shooter (its handle the
// argument)
void CG_BulletWhizBy(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x10u;  // 00288620 sub esp, 0x10
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 00288623 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x8u);  // 00288628 subss xmm2, [esi+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0028862D movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 00288632 subss xmm1, [esi+0x04]
    LoadSS(c, 0, R32(c.eax));  // 00288637 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 0028863B subss xmm0, [esi]
    c.xmm[3] = c.xmm[2];  // 0028863F movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00288642 mulss xmm3, xmm2
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 00288646 movss [esp+0x0C], xmm2
    c.xmm[2] = c.xmm[1];  // 0028864C movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0028864F mulss xmm2, xmm1
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00288653 movss [esp+0x08], xmm1
    c.xmm[1] = c.xmm[0];  // 00288659 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0028865C addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00288660 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00288664 addss xmm3, xmm1
    W32(c.esp, c.xmm[3].u[0]);  // 00288668 movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 0028866D fld [esp]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00288670 movss [esp+0x04], xmm0
    CallAt(c, 0x0033ACF4, 0x0028867B);  // 00288676 call 0x0033ACF4
    FstpF(c, c.esp);  // 0028867B fstp [esp]
    x87_push(c, double(F(c.esp)));  // 0028867E fld [esp]
    FstpF(c, c.esp);  // 00288681 fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 00288684 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 0028868A fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0028868D fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0028868F fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00288691 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00288695 jnp 0x002886C1
        LoadSS(c, 0, R32(0x83EB20u));  // 00288697 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 0028869F divss xmm0, [esp]
        c.xmm[5] = c.xmm[0];  // 002886A4 movaps xmm5, xmm0
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x4u));  // 002886A7 mulss xmm5, [esp+0x04]
        c.xmm[4] = c.xmm[0];  // 002886AD movaps xmm4, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002886B0 mulss xmm0, [esp+0x0C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x8u));  // 002886B6 mulss xmm4, [esp+0x08]
        c.xmm[6] = c.xmm[0];  // 002886BC movaps xmm6, xmm0
        goto loc_002886CA;  // 002886BF jmp 0x002886CA
    }
    c.xmm[4] = X86Xmm{};  // 002886C1 xorps xmm4, xmm4
    c.xmm[6] = c.xmm[4];  // 002886C4 movaps xmm6, xmm4
    c.xmm[5] = c.xmm[4];  // 002886C7 movaps xmm5, xmm4
loc_002886CA:
    LoadSS(c, 7, R32(0x972BB0u));  // 002886CA movss xmm7, dword ptr [0x00972BB0]
    LoadSS(c, 2, R32(0x972BB4u));  // 002886D2 movss xmm2, dword ptr [0x00972BB4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x4u);  // 002886DA subss xmm2, [esi+0x04]
    c.xmm[3] = c.xmm[6];  // 002886DF movaps xmm3, xmm6
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0xCu));  // 002886E2 mulss xmm3, [esp+0x0C]
    c.xmm[0] = c.xmm[4];  // 002886E8 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 002886EB mulss xmm0, [esp+0x08]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002886F1 addss xmm3, xmm0
    c.xmm[0] = c.xmm[5];  // 002886F5 movaps xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 002886F8 mulss xmm0, [esp+0x04]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002886FE addss xmm3, xmm0
    LoadSS(c, 0, R32(0x972BB8u));  // 00288702 movss xmm0, dword ptr [0x00972BB8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x8u);  // 0028870A subss xmm0, [esi+0x08]
    c.xmm[1] = c.xmm[7];  // 0028870F movaps xmm1, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi);  // 00288712 subss xmm1, [esi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 00288716 mulss xmm0, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0028871A mulss xmm2, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0028871E mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00288722 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00288726 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x830C1Cu));  // 0028872A movss xmm1, dword ptr [0x00830C1C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002887E3;  // 00288735 jnbe 0x002887E3
    c.xmm[1] = c.xmm[0];  // 0028873B movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83F1F4u);  // 0028873E subss xmm1, [0x0083F1F4]
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) goto loc_002887E3;  // 00288749 jnbe 0x002887E3
    c.xmm[1] = c.xmm[0];  // 0028874F movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 00288752 movaps xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 00288755 mulss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 00288759 addss xmm0, [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB8u);  // 0028875E subss xmm0, [0x00972BB8]
    c.xmm[3] = c.xmm[0];  // 00288766 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00288769 mulss xmm3, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0028876D mulss xmm2, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi + 0x4u));  // 00288771 addss xmm2, [esi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x972BB4u);  // 00288776 subss xmm2, [0x00972BB4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0028877E mulss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi));  // 00288782 addss xmm1, [esi]
    c.xmm[0] = c.xmm[2];  // 00288786 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00288789 mulss xmm0, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0028878D addss xmm3, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 00288791 subss xmm1, xmm7
    c.xmm[0] = c.xmm[1];  // 00288795 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00288798 mulss xmm0, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0028879C addss xmm3, xmm0
    W32(c.esp, c.xmm[3].u[0]);  // 002887A0 movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 002887A5 fld [esp]
    CallAt(c, 0x0033ACF4, 0x002887AD);  // 002887A8 call 0x0033ACF4
    FstpF(c, c.esp);  // 002887AD fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002887B0 fld [esp]
    FstpF(c, c.esp);  // 002887B3 fstp [esp]
    x87_push(c, double(F(0x83EDCCu)));  // 002887B6 fld [0x0083EDCC]
    x87_push(c, double(F(c.esp)));  // 002887BC fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002887BF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002887C1 fstp st0
    if (da > db) goto loc_002887E3;  // 002887C3 jnbe 0x002887E3
    Push(c, 0x0u);  // 002887C5 push 0x00
    Push(c, 0xFFFFFFFFu);  // 002887C7 push 0xFFFFFFFF
    Push(c, 0x0u);  // 002887C9 push 0x00
    Push(c, 0x838720u);  // 002887CB push 0x838720
    c.eax = c.esp + 0x24u;  // 002887D0 lea eax, [esp+0x24]
    CallAt(c, 0x00013860, 0x002887D9);  // 002887D4 call 0x00013860
    c.ecx = c.eax;  // 002887D9 mov ecx, eax
    CallAt(c, 0x002A6990, 0x002887E0);  // 002887DB call 0x002A6990
    c.esp = c.esp + 0x10u;  // 002887E0 add esp, 0x10
loc_002887E3:
    c.esp = c.esp + 0x10u;  // 002887E3 add esp, 0x10
    return Ret(c);  // 002887E6 ret
}

// CG_FireWeaponEmpty (002887F0)
// a weapon's empty click (weapon def +8, kind 4 for event 0xa6, else 3) for a cent that has its info (+0x23c), below
// type 0x11, with a weapon (+3); a weapon past bg_lastWeaponIndex is an error (the game jumps to CG_Error with its
// own argument slot holding the message: slot)
void CG_FireWeaponEmpty(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x23Cu);  // 002887F0 mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_0028884D;  // 002887F8 jz 0x0028884D
    if (uint32_t(R8(c.eax)) >= 0x11u) goto loc_0028884D;  // 002887FD jnb 0x0028884D
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3u)));  // 002887FF mov cl, byte ptr [eax+0x03]
    if ((c.ecx & 0xFF) == 0) goto loc_0028884D;  // 00288804 jz 0x0028884D
    c.edx = R32(0x95F4D4u);  // 00288806 mov edx, [0x0095F4D4]
    c.ecx = (c.ecx & 0xFF);  // 0028880C movzx ecx, cl
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 00288811 jle 0x00288820
        W32(c.esp + 0x4u, 0x838764u);  // 00288813 mov dword ptr [esp+0x04], 0x838764
        return Jump(c, 0x00277630);  // 0028881B jmp 0x00277630
    }
    ua = R32(c.esp + 0x4u); ub = 0xA6u;
    c.edx = R32(0x95F4D8u);  // 00288828 mov edx, [0x0095F4D8]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0028882E mov ecx, [edx+ecx*4]
    c.edx = R32(c.ecx + 0x8u);  // 00288831 mov edx, [ecx+0x08]
    if (ua == ub) {  // 00288834 jnz 0x00288842
        Push(c, 0x4u);  // 00288836 push 0x04
        Push(c, c.edx);  // 00288838 push edx
        CallAt(c, 0x002A62D0, 0x0028883E);  // 00288839 call 0x002A62D0
        c.esp = c.esp + 0x8u;  // 0028883E add esp, 0x08
        return Ret(c);  // 00288841 ret
    }
    Push(c, 0x3u);  // 00288842 push 0x03
    Push(c, c.edx);  // 00288844 push edx
    CallAt(c, 0x002A62D0, 0x0028884A);  // 00288845 call 0x002A62D0
    c.esp = c.esp + 0x8u;  // 0028884A add esp, 0x08
loc_0028884D:
    return Ret(c);  // 0028884D ret
}

// CG_GetEntityRefEntity (002BE200)
// the cent's render record (+0x250), allocated (0x100 bytes, aligned 16) on first use from the memory context of its
// client (+0x220, 0..0x62: 0x0095f638 +0x38; another client number gives context 0), else (or with no client, -1)
// from the heap; 0 when both fail
void CG_GetEntityRefEntity(X86Context& c) {
    c.eax = R32(c.esi + 0x250u);  // 002BE200 mov eax, [esi+0x250]
    if (c.eax != 0) goto loc_002BE267;  // 002BE208 jnz 0x002BE267
    c.eax = R32(c.esi + 0x220u);  // 002BE20A mov eax, [esi+0x220]
    if (c.eax == 0xFFFFFFFFu) goto loc_002BE23E;  // 002BE213 jz 0x002BE23E
    if (int32_t(c.eax) < 0) goto loc_002BE22A;  // 002BE217 jl 0x002BE22A
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_002BE22A;  // 002BE21C jnl 0x002BE22A
    c.ecx = R32(0x95F638u);  // 002BE21E mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 002BE224 mov eax, [ecx+eax*4+0x38]
    goto loc_002BE22C;  // 002BE228 jmp 0x002BE22C
loc_002BE22A:
    c.eax = 0u;  // 002BE22A xor eax, eax
loc_002BE22C:
    Push(c, 0x100u);  // 002BE22C push 0x100
    Push(c, 0x10u);  // 002BE231 push 0x10
    c.ecx = c.eax;  // 002BE233 mov ecx, eax
    CallAt(c, 0x0028C0F0, 0x002BE23A);  // 002BE235 call 0x0028C0F0
    if (c.eax != 0) goto loc_002BE251;  // 002BE23C jnz 0x002BE251
loc_002BE23E:
    Push(c, 0x100u);  // 002BE23E push 0x100
    Push(c, 0x10u);  // 002BE243 push 0x10
    CallAt(c, 0x00042C50, 0x002BE24A);  // 002BE245 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 002BE24A add esp, 0x08
    if (c.eax == 0) goto loc_002BE25F;  // 002BE24F jz 0x002BE25F
loc_002BE251:
    c.edx = c.eax;  // 002BE251 mov edx, eax
    CallAt(c, 0x0001C210, 0x002BE258);  // 002BE253 call 0x0001C210
    W32(c.esi + 0x250u, c.eax);  // 002BE258 mov [esi+0x250], eax
    return Ret(c);  // 002BE25E ret
loc_002BE25F:
    c.eax = 0u;  // 002BE25F xor eax, eax
    W32(c.esi + 0x250u, c.eax);  // 002BE261 mov [esi+0x250], eax
loc_002BE267:
    c.eax = R32(c.esi + 0x250u);  // 002BE267 mov eax, [esi+0x250]
    return Ret(c);  // 002BE26D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00281FA0) { decomp::exact::CG_PointContents(ctx); }
DECOMP_FUNC(00282040) { decomp::exact::CG_AddLocalEntities(ctx); }
DECOMP_FUNC(002821E0) { decomp::exact::CG_CalcEntityLerpPositions(ctx); }
DECOMP_FUNC(00284BF0) { decomp::exact::CG_Vehicle(ctx); }
DECOMP_FUNC(00284D00) { decomp::exact::CG_DObjGetWorldTagMatrix(ctx); }
DECOMP_FUNC(00284DB0) { decomp::exact::CG_ScriptMover(ctx); }
DECOMP_FUNC(00284FA0) { decomp::exact::CG_Missile(ctx); }
DECOMP_FUNC(002850A0) { decomp::exact::CG_MG42(ctx); }
DECOMP_FUNC(00285190) { decomp::exact::CG_General(ctx); }
DECOMP_FUNC(00285E00) { decomp::exact::CG_SetViewHandsModel(ctx); }
DECOMP_FUNC(00285E70) { decomp::exact::CG_Item(ctx); }
DECOMP_FUNC(00286340) { decomp::exact::CG_CalcLinkedViewOrigin(ctx); }
DECOMP_FUNC(00287D60) { decomp::exact::CG_InterpolatePlayerState(ctx); }
DECOMP_FUNC(00288510) { decomp::exact::CG_UpdateFlashSound(ctx); }
DECOMP_FUNC(00288620) { decomp::exact::CG_BulletWhizBy(ctx); }
DECOMP_FUNC(002887F0) { decomp::exact::CG_FireWeaponEmpty(ctx); }
DECOMP_FUNC(002BE200) { decomp::exact::CG_GetEntityRefEntity(ctx); }
