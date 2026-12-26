// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// VehNode_FillUnsetValue08 (00247F70): each vehicle node without its value (+0x8) given the next set one's (in: EDI)
void VehNode_FillUnsetValue08(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.xmm[0] = X86Xmm{};  // 00247F70 xorps xmm0, xmm0
    c.edi = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));  // 00247F73 movsx edi, di
    c.ecx = R32(c.edi * 4 + 0x95C228u);  // 00247F76 mov ecx, [edi*4+0x95C228]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00247F7D movss xmm1, dword ptr [ecx+0x08]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 00247F85 jb 0x00247F8B
        c.xmm[0] = c.xmm[1];  // 00247F87 movaps xmm0, xmm1
        return Ret(c);  // 00247F8A ret
    }
    c.eax = R32(c.ecx + 0x3Cu);  // 00247F8B mov eax, [ecx+0x3C]
    LoadSS(c, 2, R32(0x83EB34u));  // 00247F8E movss xmm2, dword ptr [0x0083EB34]
    c.eax = c.eax << 4u;  // 00247F96 shl eax, 0x04
    c.eax = uint32_t(int32_t(c.eax) >> 18u);  // 00247F99 sar eax, 0x12
    ua = c.eax;
    Push(c, c.esi);  // 00247F9E push esi
    c.esi = R32(0x94D4D8u);  // 00247F9F mov esi, [0x0094D4D8]
    c.xmm[3] = c.xmm[0];  // 00247FA5 movaps xmm3, xmm0
    c.xmm[1] = c.xmm[0];  // 00247FA8 movaps xmm1, xmm0
    c.xmm[4] = c.xmm[2];  // 00247FAB movaps xmm4, xmm2
    if (int32_t(ua) < 0) goto loc_00247FFE;  // 00247FAE jl 0x00247FFE
    c.eax = R32(c.eax * 4 + 0x95C228u);  // 00247FB0 mov eax, [eax*4+0x95C228]
    c.edx = 0u;  // 00247FB7 xor edx, edx
    if (int32_t(c.esi) <= 0) goto loc_00247FFE;  // 00247FBB jle 0x00247FFE
    Push(c, c.ebx);  // 00247FBD push ebx
    // 00247FBE mov edi, edi (filler)
loc_00247FC0:
    LoadSS(c, 5, R32(c.eax + 0x38u));  // 00247FC0 movss xmm5, dword ptr [eax+0x38]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 00247FC5 addss xmm5, xmm1
    c.xmm[1] = c.xmm[5];  // 00247FC9 movaps xmm1, xmm5
    LoadSS(c, 5, R32(c.eax + 0x8u));  // 00247FCC movss xmm5, dword ptr [eax+0x08]
    c.edx = c.edx + 1u;  // 00247FD1 inc edx
    if (!(c.xmm[5].f[0] >= c.xmm[0].f[0])) {  // 00247FD5 jnb 0x00247FF8
        c.eax = R32(c.eax + 0x3Cu);  // 00247FD7 mov eax, [eax+0x3C]
        c.eax = c.eax << 4u;  // 00247FDA shl eax, 0x04
        c.eax = uint32_t(int32_t(c.eax) >> 18u);  // 00247FDD sar eax, 0x12
        if (int32_t(c.eax) < 0) goto loc_00247FFD;  // 00247FE2 jl 0x00247FFD
        if (c.eax == c.edi) goto loc_00247FFD;  // 00247FE6 jz 0x00247FFD
        c.eax = R32(c.eax * 4 + 0x95C228u);  // 00247FE8 mov eax, [eax*4+0x95C228]
        c.ebx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));  // 00247FEF movsx ebx, dx
        if (int32_t(c.ebx) < int32_t(c.esi)) goto loc_00247FC0;  // 00247FF4 jl 0x00247FC0
        goto loc_00247FFD;  // 00247FF6 jmp 0x00247FFD
    }
    LoadSS(c, 4, R32(c.eax + 0x8u));  // 00247FF8 movss xmm4, dword ptr [eax+0x08]
loc_00247FFD:
    c.ebx = Pop(c);  // 00247FFD pop ebx
loc_00247FFE:
    c.edx = 0u;  // 00247FFE xor edx, edx
    if (int32_t(c.esi) <= 0) goto loc_00248041;  // 00248002 jle 0x00248041
loc_00248004:
    LoadSS(c, 5, R32(c.ecx + 0x8u));  // 00248004 movss xmm5, dword ptr [ecx+0x08]
    c.edx = c.edx + 1u;  // 00248009 inc edx
    if (!(c.xmm[5].f[0] >= c.xmm[0].f[0])) {  // 0024800D jnb 0x0024803C
        c.eax = R32(c.ecx + 0x3Cu);  // 0024800F mov eax, [ecx+0x3C]
        c.eax = c.eax << 18u;  // 00248012 shl eax, 0x12
        c.eax = uint32_t(int32_t(c.eax) >> 18u);  // 00248015 sar eax, 0x12
        if (int32_t(c.eax) < 0) goto loc_00248041;  // 0024801A jl 0x00248041
        if (c.eax == c.edi) goto loc_00248041;  // 0024801E jz 0x00248041
        LoadSS(c, 5, R32(c.ecx + 0x38u));  // 00248020 movss xmm5, dword ptr [ecx+0x38]
        c.ecx = R32(c.eax * 4 + 0x95C228u);  // 00248025 mov ecx, [eax*4+0x95C228]
        c.eax = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));  // 0024802C movsx eax, dx
        ua = c.eax; ub = c.esi;
        c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 00248031 addss xmm5, xmm3
        c.xmm[3] = c.xmm[5];  // 00248035 movaps xmm3, xmm5
        if (int32_t(ua) < int32_t(ub)) goto loc_00248004;  // 00248038 jl 0x00248004
        goto loc_00248041;  // 0024803A jmp 0x00248041
    }
    LoadSS(c, 2, R32(c.ecx + 0x8u));  // 0024803C movss xmm2, dword ptr [ecx+0x08]
loc_00248041:
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    c.esi = Pop(c);  // 00248044 pop esi
    if (fa > fb) {  // 00248045 jbe 0x00248050
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_00248075;  // 0024804A jnbe 0x00248075
        c.xmm[0] = c.xmm[2];  // 0024804C movaps xmm0, xmm2
        return Ret(c);  // 0024804F ret
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 00248053 jbe 0x00248059
        c.xmm[0] = c.xmm[4];  // 00248055 movaps xmm0, xmm4
        return Ret(c);  // 00248058 ret
    }
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00248059 addss xmm3, xmm1
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_00248075;  // 00248060 jnb 0x00248075
    c.xmm[0] = c.xmm[1];  // 00248062 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 00248065 divss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 00248069 subss xmm2, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0024806D mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00248071 addss xmm0, xmm4
loc_00248075:
    return Ret(c);  // 00248075 ret
}

// hurt_use (00248270)
// trigger_hurt's use: turns the hurt on (3) or off (0) (+0x338); with a wait (+0x38c), the next think 50 ms on
// (+0x328, think 0xe at +0x32c) and the next use wait seconds from now (+0x384)
void hurt_use(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00248270 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + 0x338u);  // 00248274 mov edx, [ecx+0x338]
    LoadSS(c, 0, R32(c.ecx + 0x38Cu));  // 0024827A movss xmm0, dword ptr [ecx+0x38C]
    c.eax = 0u;  // 00248282 xor eax, eax
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);  // 00248286 setnz al
    c.eax = c.eax - 1u;  // 00248289 dec eax
    c.eax = c.eax & 0x3u;  // 0024828A and eax, 0x03
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.ecx + 0x338u, c.eax);  // 00248294 mov [ecx+0x338], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0024829A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0024829E jnp 0x002482D5
        c.edx = R32(0x98540Cu);  // 002482A0 mov edx, [0x0098540C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 002482A6 mulss xmm0, [0x0083EB9C]
        c.edx = c.edx + 0x32u;  // 002482AE add edx, 0x32
        W32(c.ecx + 0x328u, c.edx);  // 002482B1 mov [ecx+0x328], edx
        W32(c.ecx + 0x32Cu, 0xEu);  // 002482B7 mov dword ptr [ecx+0x32C], 0x0E
        c.xmm[1].f[0] = float(int32_t(R32(0x98540Cu)));  // 002482C1 cvtsi2ss xmm1, [0x0098540C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002482C9 addss xmm0, xmm1
        W32(c.ecx + 0x384u, c.xmm[0].u[0]);  // 002482CD movss [ecx+0x384], xmm0
    }
    return Ret(c);  // 002482D5 ret
}

// Use_trigger_use (002488D0)
// trigger_use's use: once the level time passes +0x384, the next use wait (+0x38c) ms on, and unless other is a
// player (+0x23c), the spawnflags' bit 0 flipped
void Use_trigger_use(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002488D0 mov ecx, [esp+0x04]
    c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));  // 002488D4 cvtsi2ss xmm0, [0x0098540C]
    if (!(c.xmm[0].f[0] > F(c.ecx + 0x384u))) goto loc_00248924;  // 002488E3 jbe 0x00248924
    LoadSS(c, 1, R32(c.ecx + 0x38Cu));  // 002488E5 movss xmm1, dword ptr [ecx+0x38C]
    c.eax = R32(c.esp + 0x8u);  // 002488ED mov eax, [esp+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002488F1 addss xmm1, xmm0
    W32(c.ecx + 0x384u, c.xmm[1].u[0]);  // 002488F5 movss [ecx+0x384], xmm1
    c.edx = R32(c.eax + 0x23Cu);  // 002488FD mov edx, [eax+0x23C]
    if (c.edx != 0) goto loc_00248924;  // 00248905 jnz 0x00248924
    c.eax = R32(c.ecx + 0x2A0u);  // 00248907 mov eax, [ecx+0x2A0]
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 0024890F jz 0x0024891B
        c.eax = c.eax & 0xFFFFFFFEu;  // 00248911 and eax, 0xFFFFFFFE
        W32(c.ecx + 0x2A0u, c.eax);  // 00248914 mov [ecx+0x2A0], eax
        return Ret(c);  // 0024891A ret
    }
    c.eax = c.eax | 0x1u;  // 0024891B or eax, 0x01
    W32(c.ecx + 0x2A0u, c.eax);  // 0024891E mov [ecx+0x2A0], eax
loc_00248924:
    return Ret(c);  // 00248924 ret
}

// SP_sound_blend (002489F0)
// sound_blend: type 8, no contents, stationary trajectories, flag 0x20 at +0xd4
void SP_sound_blend(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002489F0 mov eax, [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 002489F4 xorps xmm0, xmm0
    c.ecx = 0u;  // 002489F7 xor ecx, ecx
    W32(c.eax + 0x134u, c.ecx);  // 002489F9 mov [eax+0x134], ecx
    W32(c.eax + 0x14u, c.ecx);  // 002489FF mov [eax+0x14], ecx
    W32(c.eax + 0x38u, c.ecx);  // 00248A02 mov [eax+0x38], ecx
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00248A05 mov byte ptr [eax+0x04], cl
    W8(c.eax + 0x5u, uint8_t((c.ecx & 0xFF)));  // 00248A08 mov byte ptr [eax+0x05], cl
    c.ecx = R32(c.eax + 0xD4u);  // 00248A0B mov ecx, [eax+0xD4]
    c.ecx = c.ecx | 0x20u;  // 00248A11 or ecx, 0x20
    W8(c.eax, uint8_t(0x8u));  // 00248A14 mov byte ptr [eax], 0x08
    W32(c.eax + 0xBCu, c.xmm[0].u[0]);  // 00248A17 movss [eax+0xBC], xmm0
    W32(c.eax + 0xD4u, c.ecx);  // 00248A1F mov [eax+0xD4], ecx
    return Ret(c);  // 00248A25 ret
}

// MemContext_FindOwner (0028C380): (stack context, EBX owner): the first object of the context's list owned by EBX,
// else 0 (ret 4) (in: EBX)
void MemContext_FindOwner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0028C380 mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x1CCu);  // 0028C384 mov edx, [eax+0x1CC]
    ua = c.edx; ub = 0xFFFFFFFFu;
    Push(c, c.ebp);  // 0028C38D push ebp
    Push(c, c.esi);  // 0028C38E push esi
    Push(c, c.edi);  // 0028C38F push edi
    if (ua == ub) goto loc_0028C3C9;  // 0028C390 jz 0x0028C3C9
loc_0028C392:
    c.ecx = R32(c.esp + 0x10u);  // 0028C392 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx + c.edx * 4 + 0x4u);  // 0028C396 mov edx, [ecx+edx*4+0x04]
    c.esi = R32(c.edx + 0x10u);  // 0028C39A mov esi, [edx+0x10]
    c.ecx = 0u;  // 0028C39D xor ecx, ecx
    if (int32_t(c.esi) == 0) goto loc_0028C3C1;  // 0028C3A1 jbe 0x0028C3C1
    c.edi = c.esi;  // 0028C3A3 mov edi, esi
loc_0028C3A5:
    ua = c.ecx; ub = c.edi;
    c.eax = c.ecx;  // 0028C3A7 mov eax, ecx
    if (ua >= ub) {  // 0028C3A9 jb 0x0028C3AD
        c.eax = 0u;  // 0028C3AB xor eax, eax
    }
    c.ebp = R32(c.edx + 0x14u);  // 0028C3AD mov ebp, [edx+0x14]
    c.eax = R32(c.ebp + c.eax * 4);  // 0028C3B0 mov eax, [ebp+eax*4]
    c.ebp = R32(c.eax + 0x24u);  // 0028C3B4 mov ebp, [eax+0x24]
    if (R32(c.ebp + 0x28u) == c.ebx) goto loc_0028C3CB;  // 0028C3BA jz 0x0028C3CB
    c.ecx = c.ecx + 1u;  // 0028C3BC inc ecx
    if (c.ecx < c.esi) goto loc_0028C3A5;  // 0028C3BF jb 0x0028C3A5
loc_0028C3C1:
    c.edx = R32(c.edx + 0x3Cu);  // 0028C3C1 mov edx, [edx+0x3C]
    if (c.edx != 0xFFFFFFFFu) goto loc_0028C392;  // 0028C3C7 jnz 0x0028C392
loc_0028C3C9:
    c.eax = 0u;  // 0028C3C9 xor eax, eax
loc_0028C3CB:
    c.edi = Pop(c);  // 0028C3CB pop edi
    c.esi = Pop(c);  // 0028C3CC pop esi
    c.ebp = Pop(c);  // 0028C3CD pop ebp
    return Ret(c, 0x4);  // 0028C3CE ret 0x04
}

// Ent_HasBlockingPart (002AFC00): (ESI entity): whether any of its parts is set, when the level asks for it (in: ESI,
// EDX)
void Ent_HasBlockingPart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x194u);  // 002AFC00 mov eax, [esi+0x194]
    if (c.eax == 0) goto loc_002AFC7D;  // 002AFC08 jz 0x002AFC7D
    c.ecx = R32(0x95F4E0u);  // 002AFC0A mov ecx, [0x0095F4E0]
    ua = uint32_t(R8(c.ecx)); ub = 0x0u;
    Push(c, c.edi);  // 002AFC13 push edi
    if (ua == ub) goto loc_002AFC57;  // 002AFC14 jz 0x002AFC57
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x390u)));  // 002AFC16 mov dl, byte ptr [ecx+0x390]
    if ((c.edx & 0xFF) == 0) goto loc_002AFC57;  // 002AFC1E jz 0x002AFC57
    c.edx = R32(c.eax);  // 002AFC20 mov edx, [eax]
    c.ecx = 0u;  // 002AFC22 xor ecx, ecx
    if (int32_t(c.edx) == 0) goto loc_002AFC7C;  // 002AFC26 jbe 0x002AFC7C
loc_002AFC28:
    ua = c.ecx; ub = R32(c.eax);
    c.edx = c.ecx;  // 002AFC2A mov edx, ecx
    if (ua >= ub) {  // 002AFC2C jb 0x002AFC30
        c.edx = 0u;  // 002AFC2E xor edx, edx
    }
    c.edi = R32(c.eax + 0x4u);  // 002AFC30 mov edi, [eax+0x04]
    if (uint32_t(R8(c.edx + c.edi * 1)) == 0x1u) {  // 002AFC37 jnz 0x002AFC48
        ua = c.ecx; ub = R32(c.eax);
        c.edx = c.ecx;  // 002AFC3B mov edx, ecx
        if (ua >= ub) {  // 002AFC3D jb 0x002AFC41
            c.edx = 0u;  // 002AFC3F xor edx, edx
        }
        c.eax = R32(c.eax + 0x4u);  // 002AFC41 mov eax, [eax+0x04]
        W8(c.edx + c.eax * 1, uint8_t(0x0u));  // 002AFC44 mov byte ptr [edx+eax*1], 0x00
    }
    c.eax = R32(c.esi + 0x194u);  // 002AFC48 mov eax, [esi+0x194]
    c.edx = R32(c.eax);  // 002AFC4E mov edx, [eax]
    c.ecx = c.ecx + 1u;  // 002AFC50 inc ecx
    if (c.ecx < c.edx) goto loc_002AFC28;  // 002AFC53 jb 0x002AFC28
    c.edi = Pop(c);  // 002AFC55 pop edi
    return Ret(c);  // 002AFC56 ret
loc_002AFC57:
    c.edx = R32(c.eax);  // 002AFC57 mov edx, [eax]
    c.ecx = 0u;  // 002AFC59 xor ecx, ecx
    if (int32_t(c.edx) == 0) goto loc_002AFC7C;  // 002AFC5D jbe 0x002AFC7C
loc_002AFC60:
    ua = c.ecx; ub = R32(c.eax);
    c.edx = c.ecx;  // 002AFC62 mov edx, ecx
    if (ua >= ub) {  // 002AFC64 jb 0x002AFC68
        c.edx = 0u;  // 002AFC66 xor edx, edx
    }
    c.eax = R32(c.eax + 0x4u);  // 002AFC68 mov eax, [eax+0x04]
    W8(c.edx + c.eax * 1, uint8_t(0x0u));  // 002AFC6B mov byte ptr [edx+eax*1], 0x00
    c.eax = R32(c.esi + 0x194u);  // 002AFC6F mov eax, [esi+0x194]
    c.edx = R32(c.eax);  // 002AFC75 mov edx, [eax]
    c.ecx = c.ecx + 1u;  // 002AFC77 inc ecx
    if (c.ecx < c.edx) goto loc_002AFC60;  // 002AFC7A jb 0x002AFC60
loc_002AFC7C:
    c.edi = Pop(c);  // 002AFC7C pop edi
loc_002AFC7D:
    return Ret(c);  // 002AFC7D ret
}

// XModel_GetLodParts_000142A0 (000142A0)
// XModel_GetLodParts (eax the model): +0x220, or when it is -1 the default model's (+0x34 of 0x95f638)
void XModel_GetLodParts_000142A0(X86Context& c) {
    c.eax = R32(c.eax + 0x220u);  // 000142A0 mov eax, [eax+0x220]
    if (c.eax == 0xFFFFFFFFu) {  // 000142A9 jnz 0x000142B4
        c.ecx = R32(0x95F638u);  // 000142AB mov ecx, [0x0095F638]
        c.eax = R32(c.ecx + 0x34u);  // 000142B1 mov eax, [ecx+0x34]
    }
    return Ret(c);  // 000142B4 ret
}

// AnimObject_Release (000231B0)
// releases an anim object (edi) with its slot index (esi): 0x0023cea0, then back to its pool (0x0028bfc0, the pool
// of slot esi below 0x63 at 0x0095f638 +0x38) or, when that refuses or there is no slot, freed; eax as the last
// call leaves it
void AnimObject_Release(X86Context& c) {
    if (c.edi == 0) goto loc_000231E6;  // 000231B2 jz 0x000231E6
    Push(c, c.edi);  // 000231B4 push edi
    CallAt(c, 0x0023CEA0, 0x000231BA);  // 000231B5 call 0x0023CEA0
    if (c.esi == 0xFFFFFFFFu) goto loc_000231DF;  // 000231BD jz 0x000231DF
    if (int32_t(c.esi) < 0) goto loc_000231D3;  // 000231C1 jl 0x000231D3
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_000231D3;  // 000231C6 jnl 0x000231D3
    c.eax = R32(0x95F638u);  // 000231C8 mov eax, [0x0095F638]
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);  // 000231CD mov ecx, [eax+esi*4+0x38]
    goto loc_000231D5;  // 000231D1 jmp 0x000231D5
loc_000231D3:
    c.ecx = 0u;  // 000231D3 xor ecx, ecx
loc_000231D5:
    Push(c, c.edi);  // 000231D5 push edi
    CallAt(c, 0x0028BFC0, 0x000231DB);  // 000231D6 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_000231E6;  // 000231DD jnz 0x000231E6
loc_000231DF:
    Push(c, c.edi);  // 000231DF push edi
    CallAt(c, 0x000428D0, 0x000231E5);  // 000231E0 call 0x000428D0
    c.ecx = Pop(c);  // 000231E5 pop ecx
loc_000231E6:
    return Ret(c);  // 000231E6 ret
}

// Path_BaseName (00044500)
// the file name in path[0..size) after the last '/' or '\\' into dest (*length its length, at most 0xfffe); with
// strip set and a '.' after the first character, the part up to the last '.' through 0x000443e0 instead
void Path_BaseName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00044500 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00044501 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 00044505 push esi
    Push(c, c.edi);  // 00044506 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00044507 mov edi, [esp+0x1C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0004450B or esi, 0xFFFFFFFF
    c.eax = 0u;  // 0004450E xor eax, eax
    ua = c.edi;
    c.edx = c.edi;  // 00044512 mov edx, edi
    if (int32_t(ua) <= 0) goto loc_00044533;  // 00044514 jle 0x00044533
loc_00044516:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebp * 1)));  // 00044516 mov cl, byte ptr [eax+ebp*1]
    if ((c.ecx & 0xFF) == 0x5Cu) goto loc_0004452C;  // 0004451C jz 0x0004452C
    if ((c.ecx & 0xFF) == 0x2Fu) goto loc_0004452C;  // 00044521 jz 0x0004452C
    if ((c.ecx & 0xFF) != 0x2Eu) goto loc_0004452E;  // 00044526 jnz 0x0004452E
    c.edx = c.eax;  // 00044528 mov edx, eax
    goto loc_0004452E;  // 0004452A jmp 0x0004452E
loc_0004452C:
    c.esi = c.eax;  // 0004452C mov esi, eax
loc_0004452E:
    c.eax = c.eax + 1u;  // 0004452E inc eax
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00044516;  // 00044531 jl 0x00044516
loc_00044533:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 00044533 mov al, byte ptr [esp+0x20]
    if ((c.eax & 0xFF) == 0) goto loc_00044561;  // 00044539 jz 0x00044561
    if (c.edx == 0) goto loc_00044561;  // 0004453D jz 0x00044561
    c.eax = R32(c.esp + 0x14u);  // 0004453F mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00044543 mov ecx, [esp+0x10]
    Push(c, 0xFFFFu);  // 00044547 push 0xFFFF
    c.edx = c.edx - c.esi;  // 0004454C sub edx, esi
    c.edx = c.edx - 1u;  // 0004454E dec edx
    Push(c, c.edx);  // 0004454F push edx
    c.esi = c.esi + 1u;  // 00044550 inc esi
    Push(c, c.esi);  // 00044551 push esi
    Push(c, c.ebp);  // 00044552 push ebp
    Push(c, c.eax);  // 00044553 push eax
    Push(c, c.ecx);  // 00044554 push ecx
    CallAt(c, 0x000443E0, 0x0004455A);  // 00044555 call 0x000443E0
    c.esp = c.esp + 0x18u;  // 0004455A add esp, 0x18
    c.edi = Pop(c);  // 0004455D pop edi
    c.esi = Pop(c);  // 0004455E pop esi
    c.ebp = Pop(c);  // 0004455F pop ebp
    return Ret(c);  // 00044560 ret
loc_00044561:
    c.eax = c.esi + 0x1u;  // 00044561 lea eax, [esi+0x01]
    if (int32_t(c.eax) >= int32_t(0xFFFFu)) goto loc_000445AB;  // 00044569 jnl 0x000445AB
    c.edx = c.eax;  // 0004456B mov edx, eax
    c.edx = c.edx - c.esi;  // 0004456D sub edx, esi
    c.esi = c.edx + c.edi * 1 - 0x1u;  // 0004456F lea esi, [edx+edi*1-0x01]
    if (int32_t(c.esi) > int32_t(0xFFFEu)) {  // 00044579 jle 0x00044580
        c.esi = 0xFFFEu;  // 0004457B mov esi, 0xFFFE
    }
    c.edx = 0u;  // 00044580 xor edx, edx
    ua = c.eax; ub = c.esi;
    Push(c, c.ebx);  // 00044584 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00044585 mov ebx, [esp+0x14]
    if (int32_t(ua) >= int32_t(ub)) goto loc_000445A0;  // 00044589 jnl 0x000445A0
    c.edi = c.ebx;  // 0004458B mov edi, ebx
    c.edi = c.edi - c.eax;  // 0004458D sub edi, eax
loc_00044590:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebp * 1)));  // 00044590 mov cl, byte ptr [eax+ebp*1]
    if ((c.ecx & 0xFF) == 0) goto loc_000445A0;  // 00044595 jz 0x000445A0
    W8(c.edi + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 00044597 mov byte ptr [edi+eax*1], cl
    c.eax = c.eax + 1u;  // 0004459A inc eax
    c.edx = c.edx + 1u;  // 0004459B inc edx
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_00044590;  // 0004459E jl 0x00044590
loc_000445A0:
    c.eax = R32(c.esp + 0x18u);  // 000445A0 mov eax, [esp+0x18]
    W32(c.eax, c.edx);  // 000445A4 mov [eax], edx
    W8(c.edx + c.ebx * 1, uint8_t(0x0u));  // 000445A6 mov byte ptr [edx+ebx*1], 0x00
    c.ebx = Pop(c);  // 000445AA pop ebx
loc_000445AB:
    c.edi = Pop(c);  // 000445AB pop edi
    c.esi = Pop(c);  // 000445AC pop esi
    c.ebp = Pop(c);  // 000445AD pop ebp
    return Ret(c);  // 000445AE ret
}

// G_ClearSpawnRecord (00247BC0): the three shorts at eax and the sixteen words from +8 set to zero (in: EAX)
void G_ClearSpawnRecord(X86Context& c) {
    c.ecx = 0u;  // 00247BC0 xor ecx, ecx
    W16(c.eax, uint16_t((c.ecx & 0xFFFF)));  // 00247BC2 mov word ptr [eax], cx
    W16(c.eax + 0x2u, uint16_t((c.ecx & 0xFFFF)));  // 00247BC5 mov word ptr [eax+0x02], cx
    W16(c.eax + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 00247BC9 mov word ptr [eax+0x04], cx
    c.eax = c.eax + 0x8u;  // 00247BCD add eax, 0x08
    W32(c.eax, c.ecx);  // 00247BD0 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 00247BD2 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 00247BD5 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00247BD8 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00247BDB mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00247BDE mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 00247BE1 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 00247BE4 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 00247BE7 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 00247BEA mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 00247BED mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 00247BF0 mov [eax+0x2C], ecx
    W32(c.eax + 0x30u, c.ecx);  // 00247BF3 mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 00247BF6 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 00247BF9 mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 00247BFC mov [eax+0x3C], ecx
    return Ret(c);  // 00247BFF ret
}

// G_FreeEntityStrings (00247C00): the four script strings at +0x38, +0x3C, +0x78 and +0x7C of esi released
// (0x11D660) (in: ESI)
void G_FreeEntityStrings(X86Context& c) {
    c.ecx = c.esi + 0x38u;  // 00247C00 lea ecx, [esi+0x38]
    CallAt(c, 0x0011D660, 0x00247C08);  // 00247C03 call 0x0011D660
    c.ecx = c.esi + 0x3Cu;  // 00247C08 lea ecx, [esi+0x3C]
    CallAt(c, 0x0011D660, 0x00247C10);  // 00247C0B call 0x0011D660
    c.ecx = c.esi + 0x78u;  // 00247C10 lea ecx, [esi+0x78]
    CallAt(c, 0x0011D660, 0x00247C18);  // 00247C13 call 0x0011D660
    c.ecx = c.esi + 0x7Cu;  // 00247C18 lea ecx, [esi+0x7C]
    return Jump(c, 0x0011D660);  // 00247C1B jmp 0x0011D660
}

// G_EntityLerpField0C (00247DE0): the entity's +0xC field, or when it has a linked entity (+0x3C, low 14 bits
// signed) the field lerped toward the linked one's by the fraction at edx+4 (in: EDX)
void G_EntityLerpField0C(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));  // 00247DE0 movsx eax, word ptr [edx]
    c.ecx = R32(c.eax * 4 + 0x95C228u);  // 00247DE3 mov ecx, [eax*4+0x95C228]
    c.eax = R32(c.ecx + 0x3Cu);  // 00247DEA mov eax, [ecx+0x3C]
    c.eax = c.eax << 18u;  // 00247DED shl eax, 0x12
    c.eax = uint32_t(int32_t(c.eax) >> 18u);  // 00247DF0 sar eax, 0x12
    if (int32_t(c.eax) < 0) {  // 00247DF5 jnl 0x00247DFD
        LoadSS(c, 0, R32(c.ecx + 0xCu));  // 00247DF7 movss xmm0, dword ptr [ecx+0x0C]
        return Ret(c);  // 00247DFC ret
    }
    c.eax = R32(c.eax * 4 + 0x95C228u);  // 00247DFD mov eax, [eax*4+0x95C228]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00247E04 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0xCu);  // 00247E09 subss xmm0, [ecx+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x4u));  // 00247E0E mulss xmm0, [edx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0xCu));  // 00247E13 addss xmm0, [ecx+0x0C]
    return Ret(c);  // 00247E18 ret
}

// G_EntityLerpField08 (00247E20): as G_EntityLerpField0C for the +8 field (in: EDX)
void G_EntityLerpField08(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));  // 00247E20 movsx eax, word ptr [edx]
    c.ecx = R32(c.eax * 4 + 0x95C228u);  // 00247E23 mov ecx, [eax*4+0x95C228]
    c.eax = R32(c.ecx + 0x3Cu);  // 00247E2A mov eax, [ecx+0x3C]
    c.eax = c.eax << 18u;  // 00247E2D shl eax, 0x12
    c.eax = uint32_t(int32_t(c.eax) >> 18u);  // 00247E30 sar eax, 0x12
    if (int32_t(c.eax) < 0) {  // 00247E35 jnl 0x00247E3D
        LoadSS(c, 0, R32(c.ecx + 0x8u));  // 00247E37 movss xmm0, dword ptr [ecx+0x08]
        return Ret(c);  // 00247E3C ret
    }
    c.eax = R32(c.eax * 4 + 0x95C228u);  // 00247E3D mov eax, [eax*4+0x95C228]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00247E44 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 00247E49 subss xmm0, [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x4u));  // 00247E4E mulss xmm0, [edx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x8u));  // 00247E53 addss xmm0, [ecx+0x08]
    return Ret(c);  // 00247E58 ret
}

// VehNode_FillUnsetValue0c (00247E60): each vehicle node without its value (+0xC) given the next set one's (in: EDI)
void VehNode_FillUnsetValue0c(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.xmm[0] = X86Xmm{};  // 00247E60 xorps xmm0, xmm0
    c.edi = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));  // 00247E63 movsx edi, di
    c.ecx = R32(c.edi * 4 + 0x95C228u);  // 00247E66 mov ecx, [edi*4+0x95C228]
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 00247E6D movss xmm1, dword ptr [ecx+0x0C]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 00247E75 jb 0x00247E7B
        c.xmm[0] = c.xmm[1];  // 00247E77 movaps xmm0, xmm1
        return Ret(c);  // 00247E7A ret
    }
    c.eax = R32(c.ecx + 0x3Cu);  // 00247E7B mov eax, [ecx+0x3C]
    LoadSS(c, 2, R32(0x83EB34u));  // 00247E7E movss xmm2, dword ptr [0x0083EB34]
    c.eax = c.eax << 4u;  // 00247E86 shl eax, 0x04
    c.eax = uint32_t(int32_t(c.eax) >> 18u);  // 00247E89 sar eax, 0x12
    ua = c.eax;
    Push(c, c.esi);  // 00247E8E push esi
    c.esi = R32(0x94D4D8u);  // 00247E8F mov esi, [0x0094D4D8]
    c.xmm[3] = c.xmm[0];  // 00247E95 movaps xmm3, xmm0
    c.xmm[1] = c.xmm[0];  // 00247E98 movaps xmm1, xmm0
    c.xmm[4] = c.xmm[2];  // 00247E9B movaps xmm4, xmm2
    if (int32_t(ua) < 0) goto loc_00247EEE;  // 00247E9E jl 0x00247EEE
    c.eax = R32(c.eax * 4 + 0x95C228u);  // 00247EA0 mov eax, [eax*4+0x95C228]
    c.edx = 0u;  // 00247EA7 xor edx, edx
    if (int32_t(c.esi) <= 0) goto loc_00247EEE;  // 00247EAB jle 0x00247EEE
    Push(c, c.ebx);  // 00247EAD push ebx
    // 00247EAE mov edi, edi (filler)
loc_00247EB0:
    LoadSS(c, 5, R32(c.eax + 0x38u));  // 00247EB0 movss xmm5, dword ptr [eax+0x38]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 00247EB5 addss xmm5, xmm1
    c.xmm[1] = c.xmm[5];  // 00247EB9 movaps xmm1, xmm5
    LoadSS(c, 5, R32(c.eax + 0xCu));  // 00247EBC movss xmm5, dword ptr [eax+0x0C]
    c.edx = c.edx + 1u;  // 00247EC1 inc edx
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) {  // 00247EC5 jnbe 0x00247EE8
        c.eax = R32(c.eax + 0x3Cu);  // 00247EC7 mov eax, [eax+0x3C]
        c.eax = c.eax << 4u;  // 00247ECA shl eax, 0x04
        c.eax = uint32_t(int32_t(c.eax) >> 18u);  // 00247ECD sar eax, 0x12
        if (int32_t(c.eax) < 0) goto loc_00247EED;  // 00247ED2 jl 0x00247EED
        if (c.eax == c.edi) goto loc_00247EED;  // 00247ED6 jz 0x00247EED
        c.eax = R32(c.eax * 4 + 0x95C228u);  // 00247ED8 mov eax, [eax*4+0x95C228]
        c.ebx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));  // 00247EDF movsx ebx, dx
        if (int32_t(c.ebx) < int32_t(c.esi)) goto loc_00247EB0;  // 00247EE4 jl 0x00247EB0
        goto loc_00247EED;  // 00247EE6 jmp 0x00247EED
    }
    LoadSS(c, 4, R32(c.eax + 0xCu));  // 00247EE8 movss xmm4, dword ptr [eax+0x0C]
loc_00247EED:
    c.ebx = Pop(c);  // 00247EED pop ebx
loc_00247EEE:
    c.edx = 0u;  // 00247EEE xor edx, edx
    if (int32_t(c.esi) <= 0) goto loc_00247F31;  // 00247EF2 jle 0x00247F31
loc_00247EF4:
    LoadSS(c, 5, R32(c.ecx + 0xCu));  // 00247EF4 movss xmm5, dword ptr [ecx+0x0C]
    c.edx = c.edx + 1u;  // 00247EF9 inc edx
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) {  // 00247EFD jnbe 0x00247F2C
        c.eax = R32(c.ecx + 0x3Cu);  // 00247EFF mov eax, [ecx+0x3C]
        c.eax = c.eax << 18u;  // 00247F02 shl eax, 0x12
        c.eax = uint32_t(int32_t(c.eax) >> 18u);  // 00247F05 sar eax, 0x12
        if (int32_t(c.eax) < 0) goto loc_00247F31;  // 00247F0A jl 0x00247F31
        if (c.eax == c.edi) goto loc_00247F31;  // 00247F0E jz 0x00247F31
        LoadSS(c, 5, R32(c.ecx + 0x38u));  // 00247F10 movss xmm5, dword ptr [ecx+0x38]
        c.ecx = R32(c.eax * 4 + 0x95C228u);  // 00247F15 mov ecx, [eax*4+0x95C228]
        c.eax = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));  // 00247F1C movsx eax, dx
        ua = c.eax; ub = c.esi;
        c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 00247F21 addss xmm5, xmm3
        c.xmm[3] = c.xmm[5];  // 00247F25 movaps xmm3, xmm5
        if (int32_t(ua) < int32_t(ub)) goto loc_00247EF4;  // 00247F28 jl 0x00247EF4
        goto loc_00247F31;  // 00247F2A jmp 0x00247F31
    }
    LoadSS(c, 2, R32(c.ecx + 0xCu));  // 00247F2C movss xmm2, dword ptr [ecx+0x0C]
loc_00247F31:
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    c.esi = Pop(c);  // 00247F34 pop esi
    if (fa > fb) {  // 00247F35 jbe 0x00247F40
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_00247F65;  // 00247F3A jnbe 0x00247F65
        c.xmm[0] = c.xmm[2];  // 00247F3C movaps xmm0, xmm2
        return Ret(c);  // 00247F3F ret
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 00247F43 jbe 0x00247F49
        c.xmm[0] = c.xmm[4];  // 00247F45 movaps xmm0, xmm4
        return Ret(c);  // 00247F48 ret
    }
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00247F49 addss xmm3, xmm1
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_00247F65;  // 00247F50 jnb 0x00247F65
    c.xmm[0] = c.xmm[1];  // 00247F52 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 00247F55 divss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 00247F59 subss xmm2, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00247F5D mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00247F61 addss xmm0, xmm4
loc_00247F65:
    return Ret(c);  // 00247F65 ret
}

// SpawnVars_Copy (00248080): (ESI to, EDI from): two script strings assigned, the fields copied and the bit fields of
// the word at +0x3C merged (in: EDI, ESI)
void SpawnVars_Copy(X86Context& c) {
    Push(c, c.edi);  // 00248080 push edi
    c.ecx = c.esi;  // 00248081 mov ecx, esi
    CallAt(c, 0x0011D600, 0x00248088);  // 00248083 call 0x0011D600
    c.eax = c.edi + 0x4u;  // 00248088 lea eax, [edi+0x04]
    Push(c, c.eax);  // 0024808B push eax
    c.ecx = c.esi + 0x4u;  // 0024808C lea ecx, [esi+0x04]
    CallAt(c, 0x0011D600, 0x00248094);  // 0024808F call 0x0011D600
    c.ecx = R32(c.edi + 0x3Cu);  // 00248094 mov ecx, [edi+0x3C]
    c.edx = R32(c.esi + 0x3Cu);  // 00248097 mov edx, [esi+0x3C]
    c.ecx = c.ecx << 2u;  // 0024809A shl ecx, 0x02
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0024809D sar ecx, 0x02
    c.ecx = c.ecx ^ c.edx;  // 002480A0 xor ecx, edx
    c.ecx = c.ecx & 0x30000000u;  // 002480A2 and ecx, 0x30000000
    c.edx = c.edx ^ c.ecx;  // 002480A8 xor edx, ecx
    W32(c.esi + 0x3Cu, c.edx);  // 002480AA mov [esi+0x3C], edx
    c.edx = R32(c.edi + 0x8u);  // 002480AD mov edx, [edi+0x08]
    W32(c.esi + 0x8u, c.edx);  // 002480B0 mov [esi+0x08], edx
    c.eax = R32(c.edi + 0xCu);  // 002480B3 mov eax, [edi+0x0C]
    W32(c.esi + 0xCu, c.eax);  // 002480B6 mov [esi+0x0C], eax
    c.ecx = R32(c.edi + 0x14u);  // 002480B9 mov ecx, [edi+0x14]
    W32(c.esi + 0x14u, c.ecx);  // 002480BC mov [esi+0x14], ecx
    c.edx = R32(c.edi + 0x18u);  // 002480BF mov edx, [edi+0x18]
    W32(c.esi + 0x18u, c.edx);  // 002480C2 mov [esi+0x18], edx
    c.eax = R32(c.edi + 0x1Cu);  // 002480C5 mov eax, [edi+0x1C]
    W32(c.esi + 0x1Cu, c.eax);  // 002480C8 mov [esi+0x1C], eax
    c.ecx = R32(c.edi + 0x20u);  // 002480CB mov ecx, [edi+0x20]
    W32(c.esi + 0x20u, c.ecx);  // 002480CE mov [esi+0x20], ecx
    c.edx = R32(c.edi + 0x24u);  // 002480D1 mov edx, [edi+0x24]
    W32(c.esi + 0x24u, c.edx);  // 002480D4 mov [esi+0x24], edx
    c.eax = R32(c.edi + 0x28u);  // 002480D7 mov eax, [edi+0x28]
    W32(c.esi + 0x28u, c.eax);  // 002480DA mov [esi+0x28], eax
    c.ecx = R32(c.edi + 0x2Cu);  // 002480DD mov ecx, [edi+0x2C]
    W32(c.esi + 0x2Cu, c.ecx);  // 002480E0 mov [esi+0x2C], ecx
    c.edx = R32(c.edi + 0x30u);  // 002480E3 mov edx, [edi+0x30]
    W32(c.esi + 0x30u, c.edx);  // 002480E6 mov [esi+0x30], edx
    c.eax = R32(c.edi + 0x34u);  // 002480E9 mov eax, [edi+0x34]
    W32(c.esi + 0x34u, c.eax);  // 002480EC mov [esi+0x34], eax
    c.ecx = R32(c.edi + 0x38u);  // 002480EF mov ecx, [edi+0x38]
    c.eax = R32(c.esi + 0x3Cu);  // 002480F2 mov eax, [esi+0x3C]
    W32(c.esi + 0x38u, c.ecx);  // 002480F5 mov [esi+0x38], ecx
    c.edx = R32(c.edi + 0x3Cu);  // 002480F8 mov edx, [edi+0x3C]
    c.edx = c.edx << 18u;  // 002480FB shl edx, 0x12
    c.edx = uint32_t(int32_t(c.edx) >> 18u);  // 002480FE sar edx, 0x12
    c.edx = c.edx ^ c.eax;  // 00248101 xor edx, eax
    c.edx = c.edx & 0x3FFFu;  // 00248103 and edx, 0x3FFF
    c.eax = c.eax ^ c.edx;  // 00248109 xor eax, edx
    W32(c.esi + 0x3Cu, c.eax);  // 0024810B mov [esi+0x3C], eax
    c.ecx = R32(c.edi + 0x3Cu);  // 0024810E mov ecx, [edi+0x3C]
    c.ecx = c.ecx << 4u;  // 00248111 shl ecx, 0x04
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);  // 00248114 sar ecx, 0x04
    c.ecx = c.ecx ^ c.eax;  // 00248117 xor ecx, eax
    c.ecx = c.ecx & 0xFFFC000u;  // 00248119 and ecx, 0xFFFC000
    c.ecx = c.ecx ^ c.eax;  // 0024811F xor ecx, eax
    W32(c.esi + 0x3Cu, c.ecx);  // 00248121 mov [esi+0x3C], ecx
    return Ret(c);  // 00248124 ret
}

// G_ResetMover (00248130): the mover (esi): its two script strings released, its two speeds -1, its vectors cleared,
// its angles limits pi, and its link bits reset (in: ESI)
void G_ResetMover(X86Context& c) {
    c.ecx = c.esi;  // 00248130 mov ecx, esi
    CallAt(c, 0x0011D660, 0x00248137);  // 00248132 call 0x0011D660
    c.ecx = c.esi + 0x4u;  // 00248137 lea ecx, [esi+0x04]
    CallAt(c, 0x0011D660, 0x0024813F);  // 0024813A call 0x0011D660
    c.edx = R32(c.esi + 0x3Cu);  // 0024813F mov edx, [esi+0x3C]
    LoadSS(c, 0, R32(0x83EB34u));  // 00248142 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0024814A movss [esi+0x08], xmm0
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 0024814F movss [esi+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 00248154 xorps xmm0, xmm0
    c.edx = c.edx & 0xCFFFFFFFu;  // 00248157 and edx, 0xCFFFFFFF
    W32(c.esi + 0x3Cu, c.edx);  // 0024815D mov [esi+0x3C], edx
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 00248160 movss [esi+0x1C], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 00248165 movss [esi+0x18], xmm0
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 0024816A movss [esi+0x14], xmm0
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 0024816F movss [esi+0x28], xmm0
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 00248174 movss [esi+0x24], xmm0
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00248179 movss [esi+0x20], xmm0
    LoadSS(c, 1, R32(0x8DB094u));  // 0024817E movss xmm1, dword ptr [0x008DB094]
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 00248186 movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(0x8DB098u));  // 0024818B movss xmm1, dword ptr [0x008DB098]
    c.eax = c.edx;  // 00248193 mov eax, edx
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 00248195 movss [esi+0x30], xmm1
    LoadSS(c, 1, R32(0x8DB09Cu));  // 0024819A movss xmm1, dword ptr [0x008DB09C]
    c.eax = c.eax | 0xFFFFFFFu;  // 002481A2 or eax, 0xFFFFFFF
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 002481A7 movss [esi+0x34], xmm1
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 002481AC movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.eax);  // 002481B1 mov [esi+0x3C], eax
    return Ret(c);  // 002481B4 ret
}

// G_EmptyUnused_2481C0 (002481C0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2481C0(X86Context& c) {
    return Ret(c);  // 002481C0 ret
}

// multi_wait (002482E0)
// a trigger's think: its wait is over (+0x328 cleared)
void multi_wait(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002482E0 mov eax, [esp+0x04]
    W32(c.eax + 0x328u, 0x0u);  // 002482E4 mov dword ptr [eax+0x328], 0x00
    return Ret(c);  // 002482EE ret
}

// G_TriggerContentsFromSpawnflags (002482F0)
// a trigger's contents (+0x134) from its spawnflags (+0x2a0): 0x40000000 unless flag 8, and the flags 1, 2, 4 and 0x10
// add their contents; returns the spawnflags (the game's ecx)
void G_TriggerContentsFromSpawnflags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x2A0u);  // 002482F0 mov ecx, [eax+0x2A0]
    ua = (c.ecx & 0xFF); ub = 0x8u;
    W32(c.eax + 0x134u, 0x0u);  // 002482F9 mov dword ptr [eax+0x134], 0x00
    if ((ua & ub) == 0) {  // 00248303 jnz 0x0024830F
        W32(c.eax + 0x134u, 0x40000000u);  // 00248305 mov dword ptr [eax+0x134], 0x40000000
    }
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 00248312 jz 0x0024831E
        W32(c.eax + 0x134u, R32(c.eax + 0x134u) | 0x40000u);  // 00248314 or dword ptr [eax+0x134], 0x40000
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 00248321 jz 0x0024832D
        W32(c.eax + 0x134u, R32(c.eax + 0x134u) | 0x80000u);  // 00248323 or dword ptr [eax+0x134], 0x80000
    }
    if (((c.ecx & 0xFF) & 0x4u) != 0) {  // 00248330 jz 0x0024833C
        W32(c.eax + 0x134u, R32(c.eax + 0x134u) | 0x100000u);  // 00248332 or dword ptr [eax+0x134], 0x100000
    }
    if (((c.ecx & 0xFF) & 0x10u) != 0) {  // 0024833F jz 0x00248348
        W32(c.eax + 0x134u, R32(c.eax + 0x134u) | 0x8u);  // 00248341 or dword ptr [eax+0x134], 0x08
    }
    return Ret(c);  // 00248348 ret
}

// Zlib_Uncompress (00248350): uncompress(eax, the argument, edx, ecx)
void Zlib_Uncompress(X86Context& c) {
    Push(c, c.eax);  // 00248350 push eax
    c.eax = R32(c.esp + 0x8u);  // 00248351 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 00248355 push ecx
    Push(c, c.edx);  // 00248356 push edx
    Push(c, c.eax);  // 00248357 push eax
    CallAt(c, 0x00057CF0, 0x0024835D);  // 00248358 call 0x00057CF0
    c.esp = c.esp + 0x10u;  // 0024835D add esp, 0x10
    return Ret(c);  // 00248360 ret
}

// Zlib_Compress (00248370): compress2 with level 1 of eax, ecx, edx and the argument
void Zlib_Compress(X86Context& c) {
    Push(c, 0x1u);  // 00248370 push 0x01
    Push(c, c.eax);  // 00248372 push eax
    c.eax = R32(c.esp + 0xCu);  // 00248373 mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00248377 push ecx
    Push(c, c.edx);  // 00248378 push edx
    Push(c, c.eax);  // 00248379 push eax
    CallAt(c, 0x00057D90, 0x0024837F);  // 0024837A call 0x00057D90
    c.esp = c.esp + 0x14u;  // 0024837F add esp, 0x14
    return Ret(c);  // 00248382 ret
}

// FloatBits (00248390): xmm0's bits returned in eax (in: XMM0)
void FloatBits(X86Context& c) {
    Push(c, c.ecx);  // 00248390 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00248391 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00248396 mov eax, [esp]
    c.ecx = Pop(c);  // 00248399 pop ecx
    return Ret(c);  // 0024839A ret
}

// G_EmptyStub_248410 (00248410): does nothing
void G_EmptyStub_248410(X86Context& c) {
    return Ret(c);  // 00248410 ret
}

// G_EmptyUnused_248420 (00248420): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248420(X86Context& c) {
    return Ret(c);  // 00248420 ret
}

// G_EmptyUnused_248430 (00248430): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248430(X86Context& c) {
    return Ret(c);  // 00248430 ret
}

// G_EmptyUnused_248440 (00248440): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248440(X86Context& c) {
    return Ret(c);  // 00248440 ret
}

// SP_script_vehicle_collmap (002485F0)
// script_vehicle_collmap: no contents, type 0x10
void SP_script_vehicle_collmap(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002485F0 mov eax, [esp+0x04]
    W32(c.eax + 0x134u, 0x0u);  // 002485F4 mov dword ptr [eax+0x134], 0x00
    W8(c.eax, uint8_t(0x10u));  // 002485FE mov byte ptr [eax], 0x10
    return Ret(c);  // 00248601 ret
}

// G_GetVehicleOwnerEnt (002486B0): the entity of the vehicle's (+0x248) owner number (+0x178) in the entity table
// 0x950A28, 0 when there is no vehicle (in: EAX)
void G_GetVehicleOwnerEnt(X86Context& c) {
    c.eax = R32(c.eax + 0x248u);  // 002486B0 mov eax, [eax+0x248]
    if (c.eax != 0) {  // 002486B8 jz 0x002486C9
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));  // 002486BA movsx ecx, word ptr [eax+0x178]
        c.eax = R32(c.ecx * 4 + 0x950A28u);  // 002486C1 mov eax, [ecx*4+0x950A28]
        return Ret(c);  // 002486C8 ret
    }
    c.eax = 0u;  // 002486C9 xor eax, eax
    return Ret(c);  // 002486CB ret
}

// G_EntityByNum (002486D0): the entity of the signed short ax in the entity table 0x950A28 (in: EAX)
void G_EntityByNum(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002486D0 movsx eax, ax
    c.eax = R32(c.eax * 4 + 0x950A28u);  // 002486D3 mov eax, [eax*4+0x950A28]
    return Ret(c);  // 002486DA ret
}

// G_SetDamageState8 (00248960): when ecx is not eax: +0x29C cleared, state +0x32C set to 8 and its time +0x328 to
// level time plus 10 (in: ECX, EAX)
void G_SetDamageState8(X86Context& c) {
    if (c.ecx != c.eax) {  // 00248962 jz 0x00248987
        W32(c.eax + 0x29Cu, 0x0u);  // 00248964 mov dword ptr [eax+0x29C], 0x00
        W32(c.eax + 0x32Cu, 0x8u);  // 0024896E mov dword ptr [eax+0x32C], 0x08
        c.ecx = R32(0x98540Cu);  // 00248978 mov ecx, [0x0098540C]
        c.ecx = c.ecx + 0xAu;  // 0024897E add ecx, 0x0A
        W32(c.eax + 0x328u, c.ecx);  // 00248981 mov [eax+0x328], ecx
    }
    return Ret(c);  // 00248987 ret
}

// G_SetEntityMoveState (00248990): the mover state (+0x24C) given ecx (+0xC) when it changed, with flag 8 of +2
// cleared and its time +0x1C now (in: EAX, ECX)
void G_SetEntityMoveState(X86Context& c) {
    c.eax = R32(c.eax + 0x24Cu);  // 00248990 mov eax, [eax+0x24C]
    if (R32(c.eax + 0xCu) != c.ecx) {  // 00248999 jz 0x002489AB
        W32(c.eax + 0xCu, c.ecx);  // 0024899B mov [eax+0x0C], ecx
        c.ecx = R32(0x98540Cu);  // 0024899E mov ecx, [0x0098540C]
        W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xF7u));  // 002489A4 and byte ptr [eax+0x02], 0xF7
        W32(c.eax + 0x1Cu, c.ecx);  // 002489A8 mov [eax+0x1C], ecx
    }
    return Ret(c);  // 002489AB ret
}

// IsNonZero (002489B0): 1 when ecx is set, else 0 (in: ECX)
void IsNonZero(X86Context& c) {
    c.eax = 0u;  // 002489B0 xor eax, eax
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);  // 002489B4 setnz al
    return Ret(c);  // 002489B7 ret
}

// Ent_Callback348Stub2 (00248A30): an empty entity callback
void Ent_Callback348Stub2(X86Context& c) {
    return Ret(c);  // 00248A30 ret
}

// G_AdvanceLevelTime (00248A80): the frame counter (0x985408) raised, the previous time (0x985410) kept and the
// level time (0x98540C) advanced by ecx (in: ECX)
void G_AdvanceLevelTime(X86Context& c) {
    W32(0x985408u, R32(0x985408u) + 1u);  // 00248A80 inc [0x00985408]
    c.eax = R32(0x98540Cu);  // 00248A86 mov eax, [0x0098540C]
    W32(0x985410u, c.eax);  // 00248A8B mov [0x00985410], eax
    c.eax = c.eax + c.ecx;  // 00248A90 add eax, ecx
    W32(0x98540Cu, c.eax);  // 00248A92 mov [0x0098540C], eax
    return Ret(c);  // 00248A97 ret
}

// Vehicle_StopEffects (002511C0)
// frees a vehicle entity's effects: 4 or 6 ids at +0x21c of its vehicle (+0x248; 4 when its def, by +0x178, has
// +0x20 = 1) and the one at +0x234, each set to -1
void Vehicle_StopEffects(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002511C0 push ebx
    c.ebx = R32(c.eax + 0x248u);  // 002511C1 mov ebx, [eax+0x248]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x178u)))));  // 002511C7 movsx ecx, word ptr [ebx+0x178]
    c.edx = R32(c.ecx * 4 + 0x950A28u);  // 002511CE mov edx, [ecx*4+0x950A28]
    c.eax = 0u;  // 002511D5 xor eax, eax
    ua = uint32_t(R16(c.edx + 0x20u)); ub = 0x1u;
    Push(c, c.esi);  // 002511DC push esi
    SetLow8(c.eax, (ua != ub) ? 1u : 0u);  // 002511DD setnz al
    c.eax = c.eax + c.eax * 1 + 0x4u;  // 002511E0 lea eax, [eax+eax*1+0x04]
    if (int32_t(c.eax) <= 0) goto loc_00251213;  // 002511E6 jle 0x00251213
    Push(c, c.ebp);  // 002511E8 push ebp
    Push(c, c.edi);  // 002511E9 push edi
    c.edi = c.ebx + 0x21Cu;  // 002511EA lea edi, [ebx+0x21C]
    c.ebp = c.eax;  // 002511F0 mov ebp, eax
loc_002511F2:
    c.eax = R32(c.edi);  // 002511F2 mov eax, [edi]
    if (c.eax != 0xFFFFFFFFu) {  // 002511F7 jz 0x0025120B
        c.esi = R32(0x95F5B4u);  // 002511F9 mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 002511FF push eax
        CallAt(c, 0x0029B620, 0x00251205);  // 00251200 call 0x0029B620
        W32(c.edi, 0xFFFFFFFFu);  // 00251205 mov dword ptr [edi], 0xFFFFFFFF
    }
    c.edi = c.edi + 0x4u;  // 0025120B add edi, 0x04
    c.ebp = c.ebp - 1u;  // 0025120E dec ebp
    if (c.ebp != 0) goto loc_002511F2;  // 0025120F jnz 0x002511F2
    c.edi = Pop(c);  // 00251211 pop edi
    c.ebp = Pop(c);  // 00251212 pop ebp
loc_00251213:
    c.eax = R32(c.ebx + 0x234u);  // 00251213 mov eax, [ebx+0x234]
    if (c.eax != 0xFFFFFFFFu) {  // 0025121C jz 0x00251234
        c.esi = R32(0x95F5B4u);  // 0025121E mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 00251224 push eax
        CallAt(c, 0x0029B620, 0x0025122A);  // 00251225 call 0x0029B620
        W32(c.ebx + 0x234u, 0xFFFFFFFFu);  // 0025122A mov dword ptr [ebx+0x234], 0xFFFFFFFF
    }
    c.esi = Pop(c);  // 00251234 pop esi
    c.ebx = Pop(c);  // 00251235 pop ebx
    return Ret(c);  // 00251236 ret
}

// G_InitAnimTrees (00251240): the anim trees set up and the anim scripts initialised
void G_InitAnimTrees(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 00251240 mov eax, [0x0095F49C]
    Push(c, c.esi);  // 00251245 push esi
    CallAt(c, R32(c.eax + 0x868u), 0x0025124C);  // 00251246 call [eax+0x868]
    c.ecx = R32(0x95F524u);  // 0025124C mov ecx, [0x0095F524]
    c.edx = R32(c.ecx + 0x4u);  // 00251252 mov edx, [ecx+0x04]
    c.eax = R32(c.edx);  // 00251255 mov eax, [edx]
    W32(0x927098u, c.eax);  // 00251257 mov [0x00927098], eax
    CallAt(c, 0x0024A070, 0x00251261);  // 0025125C call 0x0024A070
    CallAt(c, 0x0024ABB0, 0x00251266);  // 00251261 call 0x0024ABB0
    c.ecx = R32(c.esp + 0x8u);  // 00251266 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0025126A push ecx
    Push(c, 0x24A050u);  // 0025126B push 0x24A050
    CallAt(c, 0x002FE200, 0x00251275);  // 00251270 call 0x002FE200
    Push(c, 0x83A894u);  // 00251275 push 0x83A894
    CallAt(c, 0x002F5790, 0x0025127F);  // 0025127A call 0x002F5790
    c.esi = c.eax;  // 0025127F mov esi, eax
    c.esp = c.esp + 0xCu;  // 00251281 add esp, 0x0C
    if (c.esi == 0) {  // 00251286 jnz 0x0025129A
        Push(c, 0x83A894u);  // 00251288 push 0x83A894
        Push(c, 0x83A8A4u);  // 0025128D push 0x83A8A4
        CallAt(c, 0x00248AF0, 0x00251297);  // 00251292 call 0x00248AF0
        c.esp = c.esp + 0x8u;  // 00251297 add esp, 0x08
    }
    W32(0x987A90u, c.esi);  // 0025129A mov [0x00987A90], esi
    c.esi = Pop(c);  // 002512A0 pop esi
    return Ret(c);  // 002512A1 ret
}

// G_SyncRegisteredItems (002512B0)
// G_SyncRegisteredItems: 0x985414 the level time; on into 0x250010 when 0x986004 is set
void G_SyncRegisteredItems(X86Context& c) {
    c.eax = R32(0x98540Cu);  // 002512B0 mov eax, [0x0098540C]
    W32(0x985414u, c.eax);  // 002512B5 mov [0x00985414], eax
    c.eax = R32(0x986004u);  // 002512BA mov eax, [0x00986004]
    if (c.eax != 0) {  // 002512C1 jz 0x002512C8
        return Jump(c, 0x00250010);  // 002512C3 jmp 0x00250010
    }
    return Ret(c);  // 002512C8 ret
}

// G_StartMissionEndFade (002512D0): the mission end fade: server commands to the client and the cvars set
void G_StartMissionEndFade(X86Context& c) {
    c.eax = R32(0x97A75Cu);  // 002512D0 mov eax, [0x0097A75C]
    Push(c, c.esi);  // 002512D5 push esi
    Push(c, c.edi);  // 002512D6 push edi
    Push(c, c.eax);  // 002512D7 push eax
    c.edi = 0x260u;  // 002512D8 mov edi, 0x260
    c.esi = 0x97A8C0u;  // 002512DD mov esi, 0x97A8C0
    CallAt(c, 0x0024D700, 0x002512E7);  // 002512E2 call 0x0024D700
    c.ecx = R32(c.eax + 0x350u);  // 002512E7 mov ecx, [eax+0x350]
    if (int32_t(c.ecx) <= 0) goto loc_002513B4;  // 002512EF jle 0x002513B4
    c.eax = R32(0x95BF9Cu);  // 002512F5 mov eax, [0x0095BF9C]
    if (c.eax != 0) goto loc_002513B4;  // 002512FC jnz 0x002513B4
    c.ecx = R32(0x985EC8u);  // 00251302 mov ecx, [0x00985EC8]
    c.edx = R32(0x98540Cu);  // 00251308 mov edx, [0x0098540C]
    c.ecx = c.ecx + 0x2EEu;  // 0025130E add ecx, 0x2EE
    Push(c, c.ecx);  // 00251314 push ecx
    c.edx = c.edx + 0xFAu;  // 00251315 add edx, 0xFA
    Push(c, c.edx);  // 0025131B push edx
    Push(c, 0x83B37Cu);  // 0025131C push 0x83B37C
    CallAt(c, 0x002A93D0, 0x00251326);  // 00251321 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00251326 add esp, 0x08
    c.ecx = c.esp;  // 00251329 mov ecx, esp
    W32(c.ecx, 0x0u);  // 0025132B mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x00251336);  // 00251331 call 0x002BFFD0
    c.eax = R32(0x985EC8u);  // 00251336 mov eax, [0x00985EC8]
    c.eax = c.eax + 0x3E8u;  // 0025133B add eax, 0x3E8
    Push(c, c.eax);  // 00251340 push eax
    Push(c, 0x83BDB4u);  // 00251341 push 0x83BDB4
    CallAt(c, 0x002A93D0, 0x0025134B);  // 00251346 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 0025134B add esp, 0x08
    c.ecx = c.esp;  // 0025134E mov ecx, esp
    W32(c.ecx, 0x0u);  // 00251350 mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x0025135B);  // 00251356 call 0x002BFFD0
    c.ecx = R32(0x985EC8u);  // 0025135B mov ecx, [0x00985EC8]
    c.edx = R32(0x98540Cu);  // 00251361 mov edx, [0x0098540C]
    c.eax = c.edx + c.ecx * 1 + 0x3E8u;  // 00251367 lea eax, [edx+ecx*1+0x3E8]
    Push(c, 0x4u);  // 0025136E push 0x04
    Push(c, 0x8325B8u);  // 00251370 push 0x8325B8
    W32(0x985E28u, c.eax);  // 00251375 mov [0x00985E28], eax
    CallAt(c, 0x002A93D0, 0x0025137F);  // 0025137A call 0x002A93D0
    Push(c, 0x1u);  // 0025137F push 0x01
    Push(c, c.eax);  // 00251381 push eax
    Push(c, 0x82C89Cu);  // 00251382 push 0x82C89C
    CallAt(c, 0x0029C030, 0x0025138C);  // 00251387 call 0x0029C030
    c.eax = R32(0x985EB4u);  // 0025138C mov eax, [0x00985EB4]
    c.esp = c.esp + 0x18u;  // 00251391 add esp, 0x18
    if (c.eax == 0) goto loc_002513B4;  // 00251396 jz 0x002513B4
    Push(c, 0x10u);  // 00251398 push 0x10
    Push(c, 0x8325B8u);  // 0025139A push 0x8325B8
    CallAt(c, 0x002A93D0, 0x002513A4);  // 0025139F call 0x002A93D0
    Push(c, 0x1u);  // 002513A4 push 0x01
    Push(c, c.eax);  // 002513A6 push eax
    Push(c, 0x82C89Cu);  // 002513A7 push 0x82C89C
    CallAt(c, 0x0029C030, 0x002513B1);  // 002513AC call 0x0029C030
    c.esp = c.esp + 0x14u;  // 002513B1 add esp, 0x14
loc_002513B4:
    c.edi = Pop(c);  // 002513B4 pop edi
    c.esi = Pop(c);  // 002513B5 pop esi
    return Ret(c);  // 002513B6 ret
}

// G_StopAllSounds (00251440): all sounds stopped (EBX the level's sound state)
void G_StopAllSounds(X86Context& c) {
    Push(c, c.ebx);  // 00251440 push ebx
    c.ebx = R32(0x95F4C4u);  // 00251441 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x0025144C);  // 00251447 call 0x002C8D60
    c.ebx = Pop(c);  // 0025144C pop ebx
    return Ret(c);  // 0025144D ret
}

// Die_ForwardToOwner (00251700)
// Die_ForwardToOwner (self, inflictor, attacker, damage, mod, weapon, dir, hitloc, ...): Pain_ForwardToOwner
// (0x250b70) with the self, attacker, inflictor, the self's origin (+0x140), the damage and two later arguments
void Die_ForwardToOwner(X86Context& c) {
    c.eax = R32(c.esp + 0x24u);  // 00251700 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 00251704 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x14u);  // 00251708 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0025170C push eax
    c.eax = R32(c.esp + 0x8u);  // 0025170D mov eax, [esp+0x08]
    Push(c, c.ecx);  // 00251711 push ecx
    Push(c, c.edx);  // 00251712 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00251713 mov edx, [esp+0x1C]
    c.ecx = c.eax + 0x140u;  // 00251717 lea ecx, [eax+0x140]
    Push(c, c.ecx);  // 0025171D push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0025171E mov ecx, [esp+0x1C]
    Push(c, c.edx);  // 00251722 push edx
    Push(c, c.ecx);  // 00251723 push ecx
    Push(c, c.eax);  // 00251724 push eax
    CallAt(c, 0x00250B70, 0x0025172A);  // 00251725 call 0x00250B70
    c.esp = c.esp + 0x1Cu;  // 0025172A add esp, 0x1C
    return Ret(c);  // 0025172D ret
}

// G_SetPlayerHealth (00251810): the health (eax, at least 10) set in the cvar 0x832FF8 and the player's health
// fields (+0x580, +0x108, +0x100 and the client's +0x350) set from the cvar value + 0.5 (in: EAX)
void G_SetPlayerHealth(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0xAu)) {  // 00251813 jnl 0x0025181A
        c.eax = 0xAu;  // 00251815 mov eax, 0x0A
    }
    c.ecx = R32(0x95F534u);  // 0025181A mov ecx, [0x0095F534]
    Push(c, c.esi);  // 00251820 push esi
    c.esi = R32(c.ecx + 0x4u);  // 00251821 mov esi, [ecx+0x04]
    Push(c, c.eax);  // 00251824 push eax
    Push(c, 0x82DED4u);  // 00251825 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0025182F);  // 0025182A call 0x002A93D0
    Push(c, 0x1u);  // 0025182F push 0x01
    Push(c, c.eax);  // 00251831 push eax
    Push(c, 0x832FF8u);  // 00251832 push 0x832FF8
    CallAt(c, 0x0029C030, 0x0025183C);  // 00251837 call 0x0029C030
    LoadSS(c, 0, R32(0x950CE8u));  // 0025183C movss xmm0, dword ptr [0x00950CE8]
    c.eax = R32(c.esi + 0x23Cu);  // 00251844 mov eax, [esi+0x23C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 0025184A addss xmm0, [0x0083EB24]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00251852 cvttss2si edx, xmm0
    W32(c.eax + 0x580u, c.edx);  // 00251856 mov [eax+0x580], edx
    c.eax = R32(c.esi + 0x23Cu);  // 0025185C mov eax, [esi+0x23C]
    c.ecx = R32(c.eax + 0x580u);  // 00251862 mov ecx, [eax+0x580]
    W32(c.eax + 0x108u, c.ecx);  // 00251868 mov [eax+0x108], ecx
    c.eax = R32(c.esi + 0x23Cu);  // 0025186E mov eax, [esi+0x23C]
    c.edx = R32(c.eax + 0x108u);  // 00251874 mov edx, [eax+0x108]
    W32(c.eax + 0x100u, c.edx);  // 0025187A mov [eax+0x100], edx
    c.eax = R32(c.esi + 0x23Cu);  // 00251880 mov eax, [esi+0x23C]
    c.ecx = R32(c.eax + 0x100u);  // 00251886 mov ecx, [eax+0x100]
    c.esp = c.esp + 0x14u;  // 0025188C add esp, 0x14
    W32(c.esi + 0x350u, c.ecx);  // 0025188F mov [esi+0x350], ecx
    c.esi = Pop(c);  // 00251895 pop esi
    return Ret(c);  // 00251896 ret
}

// G_ProcessCheckpointTriggers (00251F90): the checkpoint triggers the player touches processed (in: EDI)
void G_ProcessCheckpointTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00251F90 sub esp, 0x08
    c.eax = R32(0x98706Cu);  // 00251F93 mov eax, [0x0098706C]
    c.edx = 0u;  // 00251F98 xor edx, edx
    ua = c.eax; ub = c.edx;
    W32(c.esp, c.edx);  // 00251F9C mov [esp], edx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002520E1;  // 00251F9F jle 0x002520E1
    Push(c, c.ebx);  // 00251FA5 push ebx
    Push(c, c.ebp);  // 00251FA6 push ebp
    Push(c, c.esi);  // 00251FA7 push esi
    Push(c, c.edi);  // 00251FA8 push edi
    c.esi = 0x98606Cu;  // 00251FA9 mov esi, 0x98606C
    // 00251FAE mov edi, edi (filler)
loc_00251FB0:
    c.ecx = R32(c.esi);  // 00251FB0 mov ecx, [esi]
    c.eax = c.ecx;  // 00251FB2 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00251FB4 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    c.ebp = c.esi;  // 00251FBE mov ebp, esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0025208C;  // 00251FC0 jnl 0x0025208C
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 00251FC6 mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00251FCD shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_0025208C;  // 00251FD2 jnz 0x0025208C
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00251FD8 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_0025208C;  // 00251FE1 jz 0x0025208C
    c.eax = R32(c.edi + 0xC4u);  // 00251FE7 mov eax, [edi+0xC4]
    if (c.eax != R32(c.esi + 0x8u)) goto loc_0025208C;  // 00251FF0 jnz 0x0025208C
    c.ecx = R32(c.esi + 0x4u);  // 00251FF6 mov ecx, [esi+0x04]
    c.eax = c.ecx;  // 00251FF9 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00251FFB and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025208C;  // 00252005 jnl 0x0025208C
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0025200B mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00252012 shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_0025208C;  // 00252017 jnz 0x0025208C
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 00252019 mov ebx, [eax*8+0x97A968]
    ua = c.ebx;
    W32(c.esp + 0x14u, c.ebx);  // 00252022 mov [esp+0x14], ebx
    if (ua == 0) goto loc_0025208C;  // 00252026 jz 0x0025208C
    c.ecx = R32(c.ebx + 0xC4u);  // 00252028 mov ecx, [ebx+0xC4]
    if (c.ecx != R32(c.esi + 0xCu)) goto loc_0025208C;  // 00252031 jnz 0x0025208C
    c.edx = c.edi + 0x264u;  // 00252033 lea edx, [edi+0x264]
    Push(c, 0x8353B8u);  // 00252039 push 0x8353B8
    Push(c, c.edx);  // 0025203E push edx
    CallAt(c, 0x0011D7C0, 0x00252044);  // 0025203F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00252044 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0025206D;  // 00252049 jz 0x0025206D
    c.eax = R32(c.edi + 0x26Cu);  // 0025204B mov eax, [edi+0x26C]
    if (c.eax != 0) {  // 00252053 jz 0x0025205A
        c.eax = c.eax + 0x6u;  // 00252055 add eax, 0x06
        goto loc_0025205C;  // 00252058 jmp 0x0025205C
    }
    c.eax = 0u;  // 0025205A xor eax, eax
loc_0025205C:
    c.ebx = R32(0x95F4E0u);  // 0025205C mov ebx, [0x0095F4E0]
    Push(c, 0x0u);  // 00252062 push 0x00
    CallAt(c, 0x002CD750, 0x00252069);  // 00252064 call 0x002CD750
    c.ebx = R32(c.esp + 0x14u);  // 00252069 mov ebx, [esp+0x14]
loc_0025206D:
    c.edx = R32(0x97A818u);  // 0025206D mov edx, [0x0097A818]
    c.eax = R32(c.ebx + 0x224u);  // 00252073 mov eax, [ebx+0x224]
    c.ecx = c.esp + 0x14u;  // 00252079 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0025207D push ecx
    Push(c, c.edx);  // 0025207E push edx
    W32(c.esp + 0x1Cu, c.eax);  // 0025207F mov [esp+0x1C], eax
    CallAt(c, 0x000265A0, 0x00252088);  // 00252083 call 0x000265A0
    c.edx = R32(c.esp + 0x10u);  // 00252088 mov edx, [esp+0x10]
loc_0025208C:
    c.eax = R32(0x98706Cu);  // 0025208C mov eax, [0x0098706C]
    c.eax = c.eax - 1u;  // 00252091 dec eax
    W32(0x98706Cu, c.eax);  // 00252092 mov [0x0098706C], eax
    c.eax = c.eax << 4u;  // 00252097 shl eax, 0x04
    c.eax = c.eax + 0x98606Cu;  // 0025209A add eax, 0x98606C
    c.ecx = R32(c.eax);  // 0025209F mov ecx, [eax]
    W32(c.ebp, c.ecx);  // 002520A1 mov [ebp], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002520A4 mov ecx, [eax+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 002520A7 mov [ebp+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002520AA mov ecx, [eax+0x08]
    W32(c.ebp + 0x8u, c.ecx);  // 002520AD mov [ebp+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 002520B0 mov eax, [eax+0x0C]
    c.edx = c.edx - 1u;  // 002520B3 dec edx
    c.esi = c.esi - 0x10u;  // 002520B4 sub esi, 0x10
    W32(c.ebp + 0xCu, c.eax);  // 002520B7 mov [ebp+0x0C], eax
    c.eax = R32(0x98706Cu);  // 002520BA mov eax, [0x0098706C]
    c.edx = c.edx + 1u;  // 002520BF inc edx
    c.esi = c.esi + 0x10u;  // 002520C0 add esi, 0x10
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 002520C5 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00251FB0;  // 002520C9 jl 0x00251FB0
    c.edi = Pop(c);  // 002520CF pop edi
    c.esi = Pop(c);  // 002520D0 pop esi
    c.ebp = Pop(c);  // 002520D1 pop ebp
    W32(0x98706Cu, 0x0u);  // 002520D2 mov dword ptr [0x0098706C], 0x00
    c.ebx = Pop(c);  // 002520DC pop ebx
    c.esp = c.esp + 0x8u;  // 002520DD add esp, 0x08
    return Ret(c);  // 002520E0 ret
loc_002520E1:
    W32(0x98706Cu, c.edx);  // 002520E1 mov [0x0098706C], edx
    c.esp = c.esp + 0x8u;  // 002520E7 add esp, 0x08
    return Ret(c);  // 002520EA ret
}

// Touch_TriggerNotify (00252290)
// Touch_TriggerNotify (self, other): 0x250cf0 (eax self) with the other
void Touch_TriggerNotify(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00252290 mov eax, [esp+0x08]
    Push(c, c.eax);  // 00252294 push eax
    c.eax = R32(c.esp + 0x8u);  // 00252295 mov eax, [esp+0x08]
    CallAt(c, 0x00250CF0, 0x0025229E);  // 00252299 call 0x00250CF0
    c.ecx = Pop(c);  // 0025229E pop ecx
    return Ret(c);  // 0025229F ret
}

// Activate_trigger_damage (002522A0): a damage trigger hit: the means of death checked, the trigger fired, a random
// delay (in: ESI, EDI)
void Activate_trigger_damage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x328u);  // 002522A0 mov eax, [esi+0x328]
    ua = c.eax;
    Push(c, c.ebx);  // 002522A8 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002522A9 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 002522AD push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002522AE mov ebp, [esp+0x0C]
    if (ua != 0) {  // 002522B2 jz 0x002522C1
        if (R32(c.esi + 0x32Cu) != 0x1Cu) goto loc_002523C6;  // 002522BB jnz 0x002523C6
    }
    c.eax = R32(c.esi + 0x3B4u);  // 002522C1 mov eax, [esi+0x3B4]
    if (int32_t(c.eax) > 0) {  // 002522C9 jle 0x002522D3
        if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002523C6;  // 002522CD jl 0x002523C6
    }
    c.eax = c.ebx;  // 002522D3 mov eax, ebx
    c.ecx = c.esi;  // 002522D5 mov ecx, esi
    CallAt(c, 0x002481D0, 0x002522DC);  // 002522D7 call 0x002481D0
    if (c.eax == 0) goto loc_002523C6;  // 002522DE jz 0x002523C6
    c.eax = R32(c.esi + 0x350u);  // 002522E4 mov eax, [esi+0x350]
    c.eax = c.eax - c.edi;  // 002522EA sub eax, edi
    W32(c.esi + 0x350u, c.eax);  // 002522EC mov [esi+0x350], eax
    c.ecx = c.eax;  // 002522F2 mov ecx, eax
    c.eax = R32(c.esi + 0x370u);  // 002522F4 mov eax, [esi+0x370]
    if (c.eax != 0) {  // 002522FC jz 0x0025230D
        c.edx = 0x7D00u;  // 002522FE mov edx, 0x7D00
        c.edx = c.edx - c.ecx;  // 00252303 sub edx, ecx
        if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002523C6;  // 00252307 jl 0x002523C6
    }
    ua = c.ebx; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x378u, c.ebp);  // 00252310 mov [esi+0x378], ebp
    if (ua != ub) {  // 00252316 jz 0x00252323
        Push(c, c.ebp);  // 00252318 push ebp
        c.eax = c.esi;  // 00252319 mov eax, esi
        CallAt(c, 0x00250CF0, 0x00252320);  // 0025231B call 0x00250CF0
        c.esp = c.esp + 0x4u;  // 00252320 add esp, 0x04
    }
    if (R32(c.esi + 0x32Cu) != 0x1Cu) {  // 0025232A jz 0x002523BC
        LoadSS(c, 0, R32(c.esi + 0x384u));  // 00252330 movss xmm0, dword ptr [esi+0x384]
        if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 0025233F jbe 0x0025239B
            W32(c.esi + 0x32Cu, 0x12u);  // 00252341 mov dword ptr [esi+0x32C], 0x12
            CallAt(c, 0x001EFCC0, 0x00252350);  // 0025234B call 0x001EFCC0
            c.ecx = R32(0x98540Cu);  // 00252350 mov ecx, [0x0098540C]
            c.xmm[0].f[0] = float(int32_t(c.eax));  // 00252356 cvtsi2ss xmm0, eax
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECF8u));  // 0025235A mulss xmm0, [0x0083ECF8]
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00252362 subss xmm0, [0x0083EB20]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x388u));  // 0025236A mulss xmm0, [esi+0x388]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x384u));  // 00252372 addss xmm0, [esi+0x384]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC74u));  // 0025237A mulss xmm0, [0x0083EC74]
            c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00252382 cvttss2si eax, xmm0
            c.ecx = c.ecx - c.eax;  // 00252386 sub ecx, eax
            c.ebp = Pop(c);  // 00252388 pop ebp
            W32(c.esi + 0x328u, c.ecx);  // 00252389 mov [esi+0x328], ecx
            W32(c.esi + 0x350u, 0x7D00u);  // 0025238F mov dword ptr [esi+0x350], 0x7D00
            c.ebx = Pop(c);  // 00252399 pop ebx
            return Ret(c);  // 0025239A ret
        }
        W32(c.esi + 0x338u, 0x0u);  // 0025239B mov dword ptr [esi+0x338], 0x00
        c.edx = R32(0x98540Cu);  // 002523A5 mov edx, [0x0098540C]
        c.edx = c.edx + 1u;  // 002523AB inc edx
        W32(c.esi + 0x328u, c.edx);  // 002523AC mov [esi+0x328], edx
        W32(c.esi + 0x32Cu, 0xCu);  // 002523B2 mov dword ptr [esi+0x32C], 0x0C
    }
    W32(c.esi + 0x350u, 0x7D00u);  // 002523BC mov dword ptr [esi+0x350], 0x7D00
loc_002523C6:
    c.ebp = Pop(c);  // 002523C6 pop ebp
    c.ebx = Pop(c);  // 002523C7 pop ebx
    return Ret(c);  // 002523C8 ret
}

// hurt_touch (002523D0): a hurt trigger touched: triggered and the damage dealt
void hurt_touch(X86Context& c) {
    Push(c, c.edi);  // 002523D0 push edi
    c.edi = R32(c.esp + 0xCu);  // 002523D1 mov edi, [esp+0x0C]
    c.eax = R32(c.edi + 0x29Cu);  // 002523D5 mov eax, [edi+0x29C]
    if (c.eax == 0) goto loc_00252480;  // 002523DD jz 0x00252480
    Push(c, c.esi);  // 002523E3 push esi
    c.esi = R32(c.esp + 0xCu);  // 002523E4 mov esi, [esp+0x0C]
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x2u) != 0) {  // 002523EF jz 0x002523FF
        c.eax = R32(c.edi + 0x240u);  // 002523F1 mov eax, [edi+0x240]
        if (c.eax != 0) goto loc_0025247F;  // 002523F9 jnz 0x0025247F
    }
    c.eax = R32(c.esi + 0x2F0u);  // 002523FF mov eax, [esi+0x2F0]
    if (int32_t(c.eax) > int32_t(R32(0x98540Cu))) goto loc_0025247F;  // 0025240B jnle 0x0025247F
    Push(c, c.edi);  // 0025240D push edi
    c.eax = c.esi;  // 0025240E mov eax, esi
    CallAt(c, 0x00250CF0, 0x00252415);  // 00252410 call 0x00250CF0
    c.eax = R32(c.esi + 0x2A0u);  // 00252415 mov eax, [esi+0x2A0]
    c.esp = c.esp + 0x4u;  // 0025241B add esp, 0x04
    if (((c.eax & 0xFF) & 0x10u) != 0) {  // 00252420 jz 0x00252436
        c.ecx = R32(0x98540Cu);  // 00252422 mov ecx, [0x0098540C]
        c.ecx = c.ecx + 0x3E8u;  // 00252428 add ecx, 0x3E8
        W32(c.esi + 0x2F0u, c.ecx);  // 0025242E mov [esi+0x2F0], ecx
        goto loc_00252445;  // 00252434 jmp 0x00252445
    }
    c.edx = R32(0x98540Cu);  // 00252436 mov edx, [0x0098540C]
    c.edx = c.edx + 0x64u;  // 0025243C add edx, 0x64
    W32(c.esi + 0x2F0u, c.edx);  // 0025243F mov [esi+0x2F0], edx
loc_00252445:
    Push(c, 0xFFFFFFFFu);  // 00252445 push 0xFFFFFFFF
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00252447 movsx eax, al
    Push(c, 0x0u);  // 0025244A push 0x00
    c.eax = c.eax & 0x8u;  // 0025244C and eax, 0x08
    Push(c, 0x16u);  // 0025244F push 0x16
    c.eax = c.eax << 2u;  // 00252451 shl eax, 0x02
    Push(c, c.eax);  // 00252454 push eax
    c.eax = R32(c.esi + 0x358u);  // 00252455 mov eax, [esi+0x358]
    Push(c, c.eax);  // 0025245B push eax
    Push(c, 0x0u);  // 0025245C push 0x00
    Push(c, c.esi);  // 0025245E push esi
    Push(c, c.esi);  // 0025245F push esi
    Push(c, c.edi);  // 00252460 push edi
    c.eax = 0u;  // 00252461 xor eax, eax
    CallAt(c, 0x00250340, 0x00252468);  // 00252463 call 0x00250340
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2A0u)));  // 00252468 mov al, byte ptr [esi+0x2A0]
    c.esp = c.esp + 0x24u;  // 0025246E add esp, 0x24
    if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_0025247F;  // 00252473 jz 0x0025247F
    W32(c.esi + 0x338u, 0x0u);  // 00252475 mov dword ptr [esi+0x338], 0x00
loc_0025247F:
    c.esi = Pop(c);  // 0025247F pop esi
loc_00252480:
    c.edi = Pop(c);  // 00252480 pop edi
    return Ret(c);  // 00252481 ret
}

// Touch_FriendlyChain (00252490)
// Touch_FriendlyChain (self, other): 0x2c0480 (ecx the other's sentient +0x244) with the path nodes (0x95f4f4) and
// the self's +0x26c, then the trigger notify (0x250cf0)
void Touch_FriendlyChain(X86Context& c) {
    c.ecx = R32(0x95F4F4u);  // 00252490 mov ecx, [0x0095F4F4]
    Push(c, c.esi);  // 00252496 push esi
    c.esi = R32(c.esp + 0x8u);  // 00252497 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0025249B push edi
    c.edi = R32(c.esp + 0x10u);  // 0025249C mov edi, [esp+0x10]
    c.eax = c.esi + 0x26Cu;  // 002524A0 lea eax, [esi+0x26C]
    Push(c, c.eax);  // 002524A6 push eax
    Push(c, c.ecx);  // 002524A7 push ecx
    c.ecx = R32(c.edi + 0x244u);  // 002524A8 mov ecx, [edi+0x244]
    CallAt(c, 0x002C0480, 0x002524B3);  // 002524AE call 0x002C0480
    Push(c, c.edi);  // 002524B3 push edi
    c.eax = c.esi;  // 002524B4 mov eax, esi
    CallAt(c, 0x00250CF0, 0x002524BB);  // 002524B6 call 0x00250CF0
    c.esp = c.esp + 0x4u;  // 002524BB add esp, 0x04
    c.edi = Pop(c);  // 002524BE pop edi
    c.esi = Pop(c);  // 002524BF pop esi
    return Ret(c);  // 002524C0 ret
}

// Touch_Multi (002524D0)
// Touch_Multi (self, other): the trigger notify (0x250cf0), then multi_trigger (0x249a40: esi self, eax other)
void Touch_Multi(X86Context& c) {
    Push(c, c.esi);  // 002524D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 002524D1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 002524D5 push edi
    c.edi = R32(c.esp + 0x10u);  // 002524D6 mov edi, [esp+0x10]
    Push(c, c.edi);  // 002524DA push edi
    c.eax = c.esi;  // 002524DB mov eax, esi
    CallAt(c, 0x00250CF0, 0x002524E2);  // 002524DD call 0x00250CF0
    c.esp = c.esp + 0x4u;  // 002524E2 add esp, 0x04
    c.eax = c.edi;  // 002524E5 mov eax, edi
    CallAt(c, 0x00249A40, 0x002524EC);  // 002524E7 call 0x00249A40
    c.edi = Pop(c);  // 002524EC pop edi
    c.esi = Pop(c);  // 002524ED pop esi
    return Ret(c);  // 002524EE ret
}

// G_ClearChildGoalWeights (002524F0): AnimTree_ClearChildGoalWeights with the argument's low word in eax and ecx in
// its slot (in: ECX)
void G_ClearChildGoalWeights(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));  // 002524F0 movzx eax, word ptr [esp+0x04]
    W32(c.esp + 0x4u, c.ecx);  // 002524F5 mov [esp+0x04], ecx
    return Jump(c, 0x002C9A90);  // 002524F9 jmp 0x002C9A90
}

// G_ClearGoalWeightBlend (00252500): AnimTree_ClearGoalWeight_r with the blend time xmm0 (0 under 0.001), the
// argument's low word and edx (in: XMM0)
void G_ClearGoalWeightBlend(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 00252500 push ecx
    LoadSS(c, 1, R32(0x83EB4Cu));  // 00252501 movss xmm1, dword ptr [0x0083EB4C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp, c.xmm[0].u[0]);  // 0025250C movss [esp], xmm0
    if (fa > fb) {  // 00252511 jbe 0x0025251B
        c.xmm[0] = X86Xmm{};  // 00252513 xorps xmm0, xmm0
        W32(c.esp, c.xmm[0].u[0]);  // 00252516 movss [esp], xmm0
    }
    c.eax = R32(c.esp);  // 0025251B mov eax, [esp]
    c.ecx = uint32_t(R16(c.esp + 0x8u));  // 0025251E movzx ecx, word ptr [esp+0x08]
    Push(c, c.eax);  // 00252523 push eax
    Push(c, c.ecx);  // 00252524 push ecx
    Push(c, c.edx);  // 00252525 push edx
    CallAt(c, 0x002C3E60, 0x0025252B);  // 00252526 call 0x002C3E60
    c.esp = c.esp + 0x10u;  // 0025252B add esp, 0x10
    return Ret(c);  // 0025252E ret
}

// G_GetEntAnimTree (00252BD0)
// an entity's anim tree (+0x254); an actor's (type 0xb) is its actor's entity's (+0x240 -> +0), made the first time.
// Two copies of the same function exist in the game.
void G_GetEntAnimTree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = uint32_t(R8(c.eax));  // 00252BD0 movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 00252BD3 sub ecx, 0x0B
    if (ua == ub) {  // 00252BD6 jnz 0x00252C06
        Push(c, c.esi);  // 00252BD8 push esi
        c.esi = R32(c.eax + 0x240u);  // 00252BD9 mov esi, [eax+0x240]
        c.eax = R32(c.esi);  // 00252BDF mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 00252BE1 mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 00252BE9 jnz 0x00252C03
            c.ecx = R32(0x987A90u);  // 00252BEB mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 00252BF1 push ecx
            Push(c, c.eax);  // 00252BF2 push eax
            CallAt(c, 0x002C4A00, 0x00252BF8);  // 00252BF3 call 0x002C4A00
            c.edx = R32(c.esi);  // 00252BF8 mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 00252BFA add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 00252BFD mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 00252C03 mov eax, [esi]
        c.esi = Pop(c);  // 00252C05 pop esi
    }
    c.eax = R32(c.eax + 0x254u);  // 00252C06 mov eax, [eax+0x254]
    return Ret(c);  // 00252C0C ret
}

// LookAtKiller (00253440): (attacker in EAX, inflictor in ECX, self in ESI): Q3's LookAtKiller (+0x104 of the
// client).
void LookAtKiller(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00253440 sub esp, 0x0C
    if (c.eax == 0) goto loc_00253480;  // 00253445 jz 0x00253480
    if (c.eax == c.esi) goto loc_00253480;  // 00253449 jz 0x00253480
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 0025344B movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);  // 00253453 subss xmm0, [esi+0x140]
    W32(c.esp, c.xmm[0].u[0]);  // 0025345B movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 00253460 movss xmm0, dword ptr [eax+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);  // 00253468 subss xmm0, [esi+0x144]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00253470 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00253476 movss xmm0, dword ptr [eax+0x148]
    goto loc_002534BB;  // 0025347E jmp 0x002534BB
loc_00253480:
    if (c.ecx == 0) goto loc_002534E5;  // 00253482 jz 0x002534E5
    if (c.ecx == c.esi) goto loc_002534E5;  // 00253486 jz 0x002534E5
    LoadSS(c, 0, R32(c.ecx + 0x140u));  // 00253488 movss xmm0, dword ptr [ecx+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);  // 00253490 subss xmm0, [esi+0x140]
    W32(c.esp, c.xmm[0].u[0]);  // 00253498 movss [esp], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x144u));  // 0025349D movss xmm0, dword ptr [ecx+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);  // 002534A5 subss xmm0, [esi+0x144]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002534AD movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x148u));  // 002534B3 movss xmm0, dword ptr [ecx+0x148]
loc_002534BB:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x148u);  // 002534BB subss xmm0, [esi+0x148]
    c.ecx = c.esp;  // 002534C3 lea ecx, [esp]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002534C6 movss [esp+0x08], xmm0
    CallAt(c, 0x002A1830, 0x002534D1);  // 002534CC call 0x002A1830
    c.ecx = R32(c.esi + 0x23Cu);  // 002534D1 mov ecx, [esi+0x23C]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002534D7 cvttss2si eax, xmm0
    W32(c.ecx + 0x104u, c.eax);  // 002534DB mov [ecx+0x104], eax
    c.esp = c.esp + 0xCu;  // 002534E1 add esp, 0x0C
    return Ret(c);  // 002534E4 ret
loc_002534E5:
    c.eax = R32(c.esi + 0x23Cu);  // 002534E5 mov eax, [esi+0x23C]
    c.edx = uint32_t(sse_cvtt(F(c.esi + 0x154u)));  // 002534EB cvttss2si edx, [esi+0x154]
    W32(c.eax + 0x104u, c.edx);  // 002534F3 mov [eax+0x104], edx
    c.esp = c.esp + 0xCu;  // 002534F9 add esp, 0x0C
    return Ret(c);  // 002534FC ret
}

// Bullet_RandomSpread (00253CB0)
// a bullet's end point with random spread: out = start (+0x24) + forward * range + right * x + up * y, where (x, y)
// lies at a random angle and a random fraction of range * tan(spread degrees) from the centre (range 0x0083ee50 for
// weapon class 5, else 0x00830bd8). The game keeps the tangent, then the angle, then its cosine in spread's argument
// slot.
void Bullet_RandomSpread(X86Context& c) {
    c.eax = R32(c.edi + 0x3Cu);  // 00253CB0 mov eax, [edi+0x3C]
    c.ecx = R32(c.eax + 0xA8u);  // 00253CB3 mov ecx, [eax+0xA8]
    LoadSS(c, 0, R32(0x83EE50u));  // 00253CB9 movss xmm0, dword ptr [0x0083EE50]
    c.esp = c.esp - 0x10u;  // 00253CC1 sub esp, 0x10
    if (c.ecx != 0x5u) {  // 00253CC7 jz 0x00253CD1
        LoadSS(c, 0, R32(0x830BD8u));  // 00253CC9 movss xmm0, dword ptr [0x00830BD8]
    }
    x87_push(c, double(F(c.esp + 0x14u)));  // 00253CD1 fld [esp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 00253CD5 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00253CDA fmul [0x0083ED00]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00253CE0 fdiv [0x0083EB60]
    CallAt(c, 0x0033AF10, 0x00253CEB);  // 00253CE6 call 0x0033AF10
    FstpF(c, c.esp + 0x14u);  // 00253CEB fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00253CEF fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00253CF3 fmul [esp]
    FstpF(c, c.esp + 0xCu);  // 00253CF6 fstp [esp+0x0C]
    CallAt(c, 0x001EFCC0, 0x00253CFF);  // 00253CFA call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00253CFF cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 00253D03 divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBCCu));  // 00253D0B mulss xmm0, [0x0083EBCC]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00253D13 movss [esp+0x14], xmm0
    CallAt(c, 0x001EFCC0, 0x00253D1E);  // 00253D19 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00253D1E cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 00253D22 divss xmm0, [0x0083EBC8]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00253D2A movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00253D30 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 00253D36 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 00253D3E divss xmm0, [0x0083EB60]
    Push(c, c.ecx);  // 00253D46 push ecx
    c.ecx = c.esp + 0x18u;  // 00253D47 lea ecx, [esp+0x18]
    c.eax = c.esp + 0xCu;  // 00253D4B lea eax, [esp+0x0C]
    W32(c.esp, c.xmm[0].u[0]);  // 00253D4F movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00253D59);  // 00253D54 call 0x000110F0
    LoadSS(c, 3, R32(c.edi));  // 00253D59 movss xmm3, dword ptr [edi]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 00253D5D movss xmm2, dword ptr [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00253D63 movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00253D69 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00253D6F mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00253D73 mulss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00253D77 movss xmm2, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00253D7D mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00253D81 mulss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 00253D85 movss xmm2, dword ptr [esp+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00253D8B mulss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.edi + 0x24u));  // 00253D8F addss xmm3, [edi+0x24]
    W32(c.esi, c.xmm[3].u[0]);  // 00253D94 movss [esi], xmm3
    LoadSS(c, 3, R32(c.edi + 0x4u));  // 00253D98 movss xmm3, dword ptr [edi+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00253D9D mulss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.edi + 0x28u));  // 00253DA1 addss xmm3, [edi+0x28]
    W32(c.esi + 0x4u, c.xmm[3].u[0]);  // 00253DA6 movss [esi+0x04], xmm3
    LoadSS(c, 3, R32(c.edi + 0x8u));  // 00253DAB movss xmm3, dword ptr [edi+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00253DB0 mulss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.edi + 0x2Cu));  // 00253DB4 addss xmm3, [edi+0x2C]
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 00253DB9 movss [esi+0x08], xmm3
    LoadSS(c, 2, R32(c.edi + 0xCu));  // 00253DBE movss xmm2, dword ptr [edi+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00253DC3 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi));  // 00253DC7 addss xmm2, [esi]
    W32(c.esi, c.xmm[2].u[0]);  // 00253DCB movss [esi], xmm2
    LoadSS(c, 2, R32(c.edi + 0x10u));  // 00253DCF movss xmm2, dword ptr [edi+0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00253DD4 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi + 0x4u));  // 00253DD8 addss xmm2, [esi+0x04]
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 00253DDD movss [esi+0x04], xmm2
    LoadSS(c, 2, R32(c.edi + 0x14u));  // 00253DE2 movss xmm2, dword ptr [edi+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00253DE7 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00253DEB addss xmm2, xmm3
    W32(c.esi + 0x8u, c.xmm[2].u[0]);  // 00253DEF movss [esi+0x08], xmm2
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 00253DF4 movss xmm0, dword ptr [edi+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00253DF9 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi));  // 00253DFD addss xmm0, [esi]
    W32(c.esi, c.xmm[0].u[0]);  // 00253E01 movss [esi], xmm0
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 00253E05 movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00253E0A mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 00253E0E addss xmm0, [esi+0x04]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00253E13 movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 00253E18 movss xmm0, dword ptr [edi+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00253E1D mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00253E21 addss xmm0, xmm2
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00253E25 movss [esi+0x08], xmm0
    c.esp = c.esp + 0x14u;  // 00253E2A add esp, 0x14
    return Ret(c);  // 00253E2D ret
}

// Die_trigger_damage (00253E30): trigger_damage's die callback: Activate_trigger_damage, health reset to 32000
// without a total.
void Die_trigger_damage(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00253E30 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0xCu);  // 00253E34 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 00253E38 push esi
    c.esi = R32(c.esp + 0x8u);  // 00253E39 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00253E3D push edi
    c.edi = R32(c.esp + 0x18u);  // 00253E3E mov edi, [esp+0x18]
    Push(c, c.eax);  // 00253E42 push eax
    Push(c, c.ecx);  // 00253E43 push ecx
    CallAt(c, 0x002522A0, 0x00253E49);  // 00253E44 call 0x002522A0
    c.eax = R32(c.esi + 0x370u);  // 00253E49 mov eax, [esi+0x370]
    c.esp = c.esp + 0x8u;  // 00253E4F add esp, 0x08
    if (c.eax == 0) {  // 00253E54 jnz 0x00253E60
        W32(c.esi + 0x350u, 0x7D00u);  // 00253E56 mov dword ptr [esi+0x350], 0x7D00
    }
    c.edi = Pop(c);  // 00253E60 pop edi
    c.esi = Pop(c);  // 00253E61 pop esi
    return Ret(c);  // 00253E62 ret
}

// Pain_trigger_damage (00253E70): trigger_damage's pain callback, as Die_trigger_damage.
void Pain_trigger_damage(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00253E70 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x8u);  // 00253E74 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 00253E78 push esi
    c.esi = R32(c.esp + 0x8u);  // 00253E79 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00253E7D push edi
    c.edi = R32(c.esp + 0x14u);  // 00253E7E mov edi, [esp+0x14]
    Push(c, c.eax);  // 00253E82 push eax
    Push(c, c.ecx);  // 00253E83 push ecx
    CallAt(c, 0x002522A0, 0x00253E89);  // 00253E84 call 0x002522A0
    c.eax = R32(c.esi + 0x370u);  // 00253E89 mov eax, [esi+0x370]
    c.esp = c.esp + 0x8u;  // 00253E8F add esp, 0x08
    if (c.eax == 0) {  // 00253E94 jnz 0x00253EA0
        W32(c.esi + 0x350u, 0x7D00u);  // 00253E96 mov dword ptr [esi+0x350], 0x7D00
    }
    c.edi = Pop(c);  // 00253EA0 pop edi
    c.esi = Pop(c);  // 00253EA1 pop esi
    return Ret(c);  // 00253EA2 ret
}

// Use_trigger_damage (00253EB0): trigger_damage's use callback: activates with the full damage total.
void Use_trigger_damage(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00253EB0 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00253EB4 push esi
    c.esi = R32(c.esp + 0x8u);  // 00253EB5 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00253EB9 push edi
    c.edi = R32(c.esi + 0x370u);  // 00253EBA mov edi, [esi+0x370]
    Push(c, 0xFFFFFFFFu);  // 00253EC0 push 0xFFFFFFFF
    c.edi = c.edi + 1u;  // 00253EC2 inc edi
    Push(c, c.eax);  // 00253EC3 push eax
    CallAt(c, 0x002522A0, 0x00253EC9);  // 00253EC4 call 0x002522A0
    c.esp = c.esp + 0x8u;  // 00253EC9 add esp, 0x08
    c.edi = Pop(c);  // 00253ECC pop edi
    c.esi = Pop(c);  // 00253ECD pop esi
    return Ret(c);  // 00253ECE ret
}

// G_UpdateMoverLink (002545E0): a mover's linked entities moved with it (in: ECX, EAX)
void G_UpdateMoverLink(X86Context& c) {
    Push(c, c.ebp);  // 002545E0 push ebp
    c.ebp = c.esp;  // 002545E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002545E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 002545E6 sub esp, 0x18
    c.xmm[2] = X86Xmm{};  // 002545E9 xorps xmm2, xmm2
    Push(c, c.esi);  // 002545EC push esi
    Push(c, c.edi);  // 002545ED push edi
    c.edi = R32(c.ebp + 0x8u);  // 002545EE mov edi, [ebp+0x08]
    c.esi = R32(c.edi);  // 002545F1 mov esi, [edi]
    if (c.esi == 0x9u) {  // 002545F6 jnz 0x0025468A
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002545FF jbe 0x00254685
            c.edx = R32(0x98540Cu);  // 00254605 mov edx, [0x0098540C]
            LoadSS(c, 0, R32(0x83EB9Cu));  // 0025460B movss xmm0, dword ptr [0x0083EB9C]
            W32(c.edi + 0x4u, c.edx);  // 00254613 mov [edi+0x04], edx
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00254616 mulss xmm1, xmm0
            c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0025461A cvttss2si edx, xmm1
            W32(c.edi + 0x8u, c.edx);  // 0025461E mov [edi+0x08], edx
            c.esi = R32(c.ecx);  // 00254621 mov esi, [ecx]
            W32(c.edi + 0xCu, c.esi);  // 00254623 mov [edi+0x0C], esi
            c.esi = R32(c.ecx + 0x4u);  // 00254626 mov esi, [ecx+0x04]
            W32(c.edi + 0x10u, c.esi);  // 00254629 mov [edi+0x10], esi
            c.esi = R32(c.ecx + 0x8u);  // 0025462C mov esi, [ecx+0x08]
            W32(c.edi + 0x14u, c.esi);  // 0025462F mov [edi+0x14], esi
            LoadSS(c, 1, R32(c.eax));  // 00254632 movss xmm1, dword ptr [eax]
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);  // 00254636 subss xmm1, [ecx]
            LoadSS(c, 2, R32(c.eax + 0x4u));  // 0025463A movss xmm2, dword ptr [eax+0x04]
            LoadSS(c, 3, R32(c.eax + 0x8u));  // 0025463F movss xmm3, dword ptr [eax+0x08]
            c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);  // 00254644 subss xmm2, [ecx+0x04]
            c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x8u);  // 00254649 subss xmm3, [ecx+0x08]
            c.xmm[4].f[0] = float(int32_t(c.edx));  // 0025464E cvtsi2ss xmm4, edx
            c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 00254652 divss xmm0, xmm4
            c.xmm[4] = c.xmm[0];  // 00254656 movaps xmm4, xmm0
            c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00254659 mulss xmm4, xmm1
            c.xmm[1] = c.xmm[0];  // 0025465D movaps xmm1, xmm0
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00254660 mulss xmm1, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00254664 mulss xmm0, xmm3
            W32(c.edi + 0x18u, c.xmm[4].u[0]);  // 00254668 movss [edi+0x18], xmm4
            W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 0025466D movss [edi+0x20], xmm0
            W32(c.edi, 0x3u);  // 00254672 mov dword ptr [edi], 0x03
            W32(c.edi + 0x1Cu, c.xmm[1].u[0]);  // 00254678 movss [edi+0x1C], xmm1
            c.eax = 0u;  // 0025467D xor eax, eax
            c.edi = Pop(c);  // 0025467F pop edi
            c.esi = Pop(c);  // 00254680 pop esi
            c.esp = c.ebp;  // 00254681 mov esp, ebp
            c.ebp = Pop(c);  // 00254683 pop ebp
            return Ret(c);  // 00254684 ret
        }
        if (c.xmm[2].f[0] >= c.xmm[1].f[0]) goto loc_00254693;  // 00254688 jnb 0x00254693
    }
    if (c.esi != 0x3u) goto loc_00254741;  // 0025468D jnz 0x00254741
loc_00254693:
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 00254693 movss xmm0, dword ptr [ebp+0x10]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00254741;  // 0025469B jbe 0x00254741
    c.ecx = R32(0x98540Cu);  // 002546A1 mov ecx, [0x0098540C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 002546A7 mulss xmm0, [0x0083EB9C]
    W32(c.edi + 0x4u, c.ecx);  // 002546AF mov [edi+0x04], ecx
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002546B2 cvttss2si ecx, xmm0
    W32(c.edi + 0x8u, c.ecx);  // 002546B6 mov [edi+0x08], ecx
    c.ecx = R32(c.eax);  // 002546B9 mov ecx, [eax]
    W32(c.edi + 0xCu, c.ecx);  // 002546BB mov [edi+0x0C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002546BE mov ecx, [eax+0x04]
    W32(c.edi + 0x10u, c.ecx);  // 002546C1 mov [edi+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002546C4 mov ecx, [eax+0x08]
    W32(c.edi + 0x14u, c.ecx);  // 002546C7 mov [edi+0x14], ecx
    LoadSS(c, 0, R32(c.edx));  // 002546CA movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 002546CE subss xmm0, [eax]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002546D2 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 002546D8 movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x4u);  // 002546DD subss xmm0, [eax+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002546E2 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 002546E8 movss xmm0, dword ptr [edx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x8u);  // 002546ED subss xmm0, [eax+0x08]
    c.esi = c.esp + 0x10u;  // 002546F2 lea esi, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002546F6 movss [esp+0x18], xmm0
    CallAt(c, 0x00297770, 0x00254701);  // 002546FC call 0x00297770
    LoadSS(c, 3, R32(c.ebp + 0xCu));  // 00254701 movss xmm3, dword ptr [ebp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00254706 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0025470C movss xmm1, dword ptr [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00254712 movss xmm2, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00254718 mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0025471C mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00254720 mulss xmm2, xmm3
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 00254724 movss [edi+0x18], xmm0
    W32(c.edi + 0x20u, c.xmm[2].u[0]);  // 00254729 movss [edi+0x20], xmm2
    W32(c.edi, 0xAu);  // 0025472E mov dword ptr [edi], 0x0A
    W32(c.edi + 0x1Cu, c.xmm[1].u[0]);  // 00254734 movss [edi+0x1C], xmm1
    c.eax = 0u;  // 00254739 xor eax, eax
    c.edi = Pop(c);  // 0025473B pop edi
    c.esi = Pop(c);  // 0025473C pop esi
    c.esp = c.ebp;  // 0025473D mov esp, ebp
    c.ebp = Pop(c);  // 0025473F pop ebp
    return Ret(c);  // 00254740 ret
loc_00254741:
    if (c.esi == 0x5u) {  // 00254744 jnz 0x00254798
        LoadSS(c, 0, R32(c.edi + 0xCu));  // 00254746 movss xmm0, dword ptr [edi+0x0C]
        c.eax = R32(0x98540Cu);  // 0025474B mov eax, [0x0098540C]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00254750 movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(c.edi + 0x10u));  // 00254756 movss xmm0, dword ptr [edi+0x10]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025475B movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.edi + 0x14u));  // 00254761 movss xmm0, dword ptr [edi+0x14]
        c.ecx = c.esp + 0x10u;  // 00254766 lea ecx, [esp+0x10]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025476A movss [esp+0x18], xmm0
        CallAt(c, 0x002D62C0, 0x00254775);  // 00254770 call 0x002D62C0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 00254775 movss xmm0, dword ptr [esp+0x10]
        W32(c.edi + 0xCu, c.xmm[0].u[0]);  // 0025477B movss [edi+0x0C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00254780 movss xmm0, dword ptr [esp+0x14]
        W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 00254786 movss [edi+0x10], xmm0
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 0025478B movss xmm0, dword ptr [esp+0x18]
        W32(c.edi + 0x14u, c.xmm[0].u[0]);  // 00254791 movss [edi+0x14], xmm0
        goto loc_002547A9;  // 00254796 jmp 0x002547A9
    }
    c.eax = R32(c.edx);  // 00254798 mov eax, [edx]
    W32(c.edi + 0xCu, c.eax);  // 0025479A mov [edi+0x0C], eax
    c.ecx = R32(c.edx + 0x4u);  // 0025479D mov ecx, [edx+0x04]
    W32(c.edi + 0x10u, c.ecx);  // 002547A0 mov [edi+0x10], ecx
    c.edx = R32(c.edx + 0x8u);  // 002547A3 mov edx, [edx+0x08]
    W32(c.edi + 0x14u, c.edx);  // 002547A6 mov [edi+0x14], edx
loc_002547A9:
    c.eax = R32(0x98540Cu);  // 002547A9 mov eax, [0x0098540C]
    W32(c.edi + 0x4u, c.eax);  // 002547AE mov [edi+0x04], eax
    W32(c.edi, 0x0u);  // 002547B1 mov dword ptr [edi], 0x00
    c.edi = Pop(c);  // 002547B7 pop edi
    c.eax = 0x1u;  // 002547B8 mov eax, 0x01
    c.esi = Pop(c);  // 002547BD pop esi
    c.esp = c.ebp;  // 002547BE mov esp, ebp
    c.ebp = Pop(c);  // 002547C0 pop ebp
    return Ret(c);  // 002547C1 ret
}

// G_InitSkillCvars (00254E70): the skill cvars registered and set from the difficulty
void G_InitSkillCvars(X86Context& c) {
    Push(c, c.ebx);  // 00254E70 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00254E71 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00254E75 push esi
    Push(c, c.edi);  // 00254E76 push edi
    c.esi = 0u;  // 00254E77 xor esi, esi
    c.edi = 0u;  // 00254E79 xor edi, edi
    if (c.ebx != 0) {  // 00254E7D jz 0x00254E9B
        c.esi = R32(0x950B3Cu);  // 00254E7F mov esi, [0x00950B3C]
        Push(c, c.edi);  // 00254E85 push edi
        Push(c, 0x82E058u);  // 00254E86 push 0x82E058
        Push(c, 0x832FF8u);  // 00254E8B push 0x832FF8
        CallAt(c, 0x0029C2D0, 0x00254E95);  // 00254E90 call 0x0029C2D0
        c.edi = R32(c.eax + 0x20u);  // 00254E95 mov edi, [eax+0x20]
        c.esp = c.esp + 0xCu;  // 00254E98 add esp, 0x0C
    }
    CallAt(c, 0x002530A0, 0x00254EA0);  // 00254E9B call 0x002530A0
    if (c.ebx != 0) {  // 00254EA2 jz 0x00254EEE
        Push(c, c.ecx);  // 00254EA4 push ecx
        c.xmm[0].f[0] = float(int32_t(c.esi));  // 00254EA5 cvtsi2ss xmm0, esi
        W32(c.esp, c.xmm[0].u[0]);  // 00254EA9 movss [esp], xmm0
        Push(c, 0x832FECu);  // 00254EAE push 0x832FEC
        CallAt(c, 0x0029FDD0, 0x00254EB8);  // 00254EB3 call 0x0029FDD0
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 00254EB8 cvtsi2ss xmm0, edi
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00254EBC movss [esp+0x18], xmm0
        c.eax = R32(c.esp + 0x18u);  // 00254EC2 mov eax, [esp+0x18]
        Push(c, c.eax);  // 00254EC6 push eax
        Push(c, 0x832FF8u);  // 00254EC7 push 0x832FF8
        W32(0x950B3Cu, c.esi);  // 00254ECC mov [0x00950B3C], esi
        CallAt(c, 0x0029FDD0, 0x00254ED7);  // 00254ED2 call 0x0029FDD0
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 00254ED7 movss xmm0, dword ptr [esp+0x20]
        c.esp = c.esp + 0x10u;  // 00254EDD add esp, 0x10
        W32(0x950CECu, c.edi);  // 00254EE0 mov [0x00950CEC], edi
        W32(0x950CE8u, c.xmm[0].u[0]);  // 00254EE6 movss [0x00950CE8], xmm0
    }
    Push(c, 0x0u);  // 00254EEE push 0x00
    Push(c, 0x82DED4u);  // 00254EF0 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x00254EFA);  // 00254EF5 call 0x002A93D0
    c.ecx = R32(0x947F98u);  // 00254EFA mov ecx, [0x00947F98]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x2Cu));  // 00254F00 imul ecx, ecx, 0x2C
    c.edx = R32(c.ecx + 0x940A10u);  // 00254F03 mov edx, [ecx+0x940A10]
    Push(c, 0x1u);  // 00254F09 push 0x01
    Push(c, c.eax);  // 00254F0B push eax
    Push(c, c.edx);  // 00254F0C push edx
    CallAt(c, 0x0029C030, 0x00254F12);  // 00254F0D call 0x0029C030
    c.ebx = 0x947F98u;  // 00254F12 mov ebx, 0x947F98
    CallAt(c, 0x00296EC0, 0x00254F1C);  // 00254F17 call 0x00296EC0
    c.eax = R32(0x94C230u);  // 00254F1C mov eax, [0x0094C230]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 00254F21 imul eax, eax, 0x2C
    c.ecx = R32(c.eax + 0x940A10u);  // 00254F24 mov ecx, [eax+0x940A10]
    Push(c, 0x1u);  // 00254F2A push 0x01
    Push(c, 0x82E098u);  // 00254F2C push 0x82E098
    Push(c, c.ecx);  // 00254F31 push ecx
    CallAt(c, 0x0029C030, 0x00254F37);  // 00254F32 call 0x0029C030
    c.ebx = 0x94C230u;  // 00254F37 mov ebx, 0x94C230
    CallAt(c, 0x00296EC0, 0x00254F41);  // 00254F3C call 0x00296EC0
    c.edx = R32(0x948778u);  // 00254F41 mov edx, [0x00948778]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x2Cu));  // 00254F47 imul edx, edx, 0x2C
    c.eax = R32(c.edx + 0x940A10u);  // 00254F4A mov eax, [edx+0x940A10]
    Push(c, 0x1u);  // 00254F50 push 0x01
    Push(c, 0x82E098u);  // 00254F52 push 0x82E098
    Push(c, c.eax);  // 00254F57 push eax
    CallAt(c, 0x0029C030, 0x00254F5D);  // 00254F58 call 0x0029C030
    c.ebx = 0x948778u;  // 00254F5D mov ebx, 0x948778
    CallAt(c, 0x00296EC0, 0x00254F67);  // 00254F62 call 0x00296EC0
    c.ecx = R32(0x94A3B8u);  // 00254F67 mov ecx, [0x0094A3B8]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x2Cu));  // 00254F6D imul ecx, ecx, 0x2C
    c.edx = R32(c.ecx + 0x940A10u);  // 00254F70 mov edx, [ecx+0x940A10]
    Push(c, 0x1u);  // 00254F76 push 0x01
    Push(c, 0x82E058u);  // 00254F78 push 0x82E058
    Push(c, c.edx);  // 00254F7D push edx
    CallAt(c, 0x0029C030, 0x00254F83);  // 00254F7E call 0x0029C030
    c.esp = c.esp + 0x38u;  // 00254F83 add esp, 0x38
    c.ebx = 0x94A3B8u;  // 00254F86 mov ebx, 0x94A3B8
    CallAt(c, 0x00296EC0, 0x00254F90);  // 00254F8B call 0x00296EC0
    c.edi = Pop(c);  // 00254F90 pop edi
    c.esi = Pop(c);  // 00254F91 pop esi
    c.ebx = Pop(c);  // 00254F92 pop ebx
    return Ret(c);  // 00254F93 ret
}

// G_UpdateScriptedAnimEnd (00255050): a scripted anim's end: its anim tree made, the end checked and the goal weights
// set, the tree freed (in: EDI)
void G_UpdateScriptedAnimEnd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00255050 push esi
    c.esi = R32(c.edi + 0x3D4u);  // 00255051 mov esi, [edi+0x3D4]
    if (c.esi == 0) goto loc_00255140;  // 00255059 jz 0x00255140
    c.eax = uint32_t(R8(c.edi));  // 0025505F movzx eax, byte ptr [edi]
    ua = c.eax; ub = 0xBu;
    c.eax = c.eax - 0xBu;  // 00255062 sub eax, 0x0B
    Push(c, c.ebx);  // 00255065 push ebx
    if (ua != ub) {  // 00255066 jz 0x00255070
        c.ebx = R32(c.edi + 0x254u);  // 00255068 mov ebx, [edi+0x254]
        goto loc_002550A2;  // 0025506E jmp 0x002550A2
    }
    c.ebx = R32(c.edi + 0x240u);  // 00255070 mov ebx, [edi+0x240]
    c.eax = R32(c.ebx);  // 00255076 mov eax, [ebx]
    c.ecx = R32(c.eax + 0x254u);  // 00255078 mov ecx, [eax+0x254]
    if (c.ecx == 0) {  // 00255080 jnz 0x0025509A
        c.ecx = R32(0x987A90u);  // 00255082 mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 00255088 push ecx
        Push(c, c.eax);  // 00255089 push eax
        CallAt(c, 0x002C4A00, 0x0025508F);  // 0025508A call 0x002C4A00
        c.edx = R32(c.ebx);  // 0025508F mov edx, [ebx]
        c.esp = c.esp + 0x8u;  // 00255091 add esp, 0x08
        W32(c.edx + 0x254u, c.eax);  // 00255094 mov [edx+0x254], eax
    }
    c.eax = R32(c.ebx);  // 0025509A mov eax, [ebx]
    c.ebx = R32(c.eax + 0x254u);  // 0025509C mov ebx, [eax+0x254]
loc_002550A2:
    if (c.ebx == 0) goto loc_0025512C;  // 002550A4 jz 0x0025512C
    if (uint32_t(R16(c.esi + 0x40u)) == 0x0u) goto loc_0025512C;  // 002550AF jz 0x0025512C
    c.eax = R32(c.esi + 0x48u);  // 002550B1 mov eax, [esi+0x48]
    if (c.eax == 0) {  // 002550B6 jnz 0x002550C2
        c.ebx = Pop(c);  // 002550B8 pop ebx
        W32(c.esi + 0x48u, 0x1u);  // 002550B9 mov dword ptr [esi+0x48], 0x01
        c.esi = Pop(c);  // 002550C0 pop esi
        return Ret(c);  // 002550C1 ret
    }
    c.ecx = R32(c.esi + 0x40u);  // 002550C2 mov ecx, [esi+0x40]
    Push(c, c.ecx);  // 002550C5 push ecx
    c.ecx = c.ebx;  // 002550C6 mov ecx, ebx
    CallAt(c, 0x00249AE0, 0x002550CD);  // 002550C8 call 0x00249AE0
    c.esp = c.esp + 0x4u;  // 002550CD add esp, 0x04
    if (c.eax == 0) goto loc_0025513F;  // 002550D2 jz 0x0025513F
    c.eax = R32(c.edi + 0x2A4u);  // 002550D4 mov eax, [edi+0x2A4]
    Push(c, 0x0u);  // 002550DA push 0x00
    Push(c, 0x0u);  // 002550DC push 0x00
    Push(c, 0x0u);  // 002550DE push 0x00
    Push(c, 0x3F800000u);  // 002550E0 push 0x3F800000
    c.eax = c.eax & 0xFEFFFFFFu;  // 002550E5 and eax, 0xFEFFFFFF
    Push(c, 0x0u);  // 002550EA push 0x00
    W32(c.edi + 0x2A4u, c.eax);  // 002550EC mov [edi+0x2A4], eax
    c.eax = uint32_t(R16(c.esi + 0x40u));  // 002550F2 movzx eax, word ptr [esi+0x40]
    Push(c, 0x3F800000u);  // 002550F6 push 0x3F800000
    Push(c, c.ebx);  // 002550FB push ebx
    CallAt(c, 0x002CF090, 0x00255101);  // 002550FC call 0x002CF090
    c.eax = uint32_t(R16(c.esi + 0x40u));  // 00255101 movzx eax, word ptr [esi+0x40]
    Push(c, 0x0u);  // 00255105 push 0x00
    Push(c, 0x0u);  // 00255107 push 0x00
    Push(c, 0x0u);  // 00255109 push 0x00
    Push(c, 0x3F800000u);  // 0025510B push 0x3F800000
    Push(c, 0x0u);  // 00255110 push 0x00
    Push(c, 0x0u);  // 00255112 push 0x00
    Push(c, c.ebx);  // 00255114 push ebx
    CallAt(c, 0x002CF090, 0x0025511A);  // 00255115 call 0x002CF090
    c.esp = c.esp + 0x38u;  // 0025511A add esp, 0x38
    c.ebx = Pop(c);  // 0025511D pop ebx
    W16(c.esi + 0x40u, uint16_t(0x0u));  // 0025511E mov word ptr [esi+0x40], 0x00
    W16(c.esi + 0x42u, uint16_t(0x0u));  // 00255124 mov word ptr [esi+0x42], 0x00
    c.esi = Pop(c);  // 0025512A pop esi
    return Ret(c);  // 0025512B ret
loc_0025512C:
    Push(c, c.esi);  // 0025512C push esi
    CallAt(c, 0x000428D0, 0x00255132);  // 0025512D call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00255132 add esp, 0x04
    W32(c.edi + 0x3D4u, 0x0u);  // 00255135 mov dword ptr [edi+0x3D4], 0x00
loc_0025513F:
    c.ebx = Pop(c);  // 0025513F pop ebx
loc_00255140:
    c.esi = Pop(c);  // 00255140 pop esi
    return Ret(c);  // 00255141 ret
}

// G_InitMover (00255150): the mover (ebx) given its move direction from its angles when they are not zero
// (G_SetMovedir), its brush model set and its flags, contents (0x405C0008) and +0xD4 set (in: EBX)
void G_InitMover(X86Context& c) {
    LoadSS(c, 1, R32(c.ebx + 0x150u));  // 00255150 movss xmm1, dword ptr [ebx+0x150]
    c.xmm[0] = X86Xmm{};  // 00255158 xorps xmm0, xmm0
    Push(c, c.esi);  // 0025515B push esi
    c.esi = c.ebx + 0x150u;  // 0025515C lea esi, [ebx+0x150]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00255165 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025518D;  // 00255169 jp 0x0025518D
    LoadSS(c, 1, R32(c.ebx + 0x154u));  // 0025516B movss xmm1, dword ptr [ebx+0x154]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00255176 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025518D;  // 0025517A jp 0x0025518D
    LoadSS(c, 1, R32(c.ebx + 0x158u));  // 0025517C movss xmm1, dword ptr [ebx+0x158]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00255187 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025519A;  // 0025518B jnp 0x0025519A
loc_0025518D:
    Push(c, c.edi);  // 0025518D push edi
    c.edi = c.ebx + 0x310u;  // 0025518E lea edi, [ebx+0x310]
    CallAt(c, 0x002D70A0, 0x00255199);  // 00255194 call 0x002D70A0
    c.edi = Pop(c);  // 00255199 pop edi
loc_0025519A:
    c.eax = c.ebx;  // 0025519A mov eax, ebx
    CallAt(c, 0x002D87A0, 0x002551A1);  // 0025519C call 0x002D87A0
    c.eax = R32(c.ebx + 0x10u);  // 002551A1 mov eax, [ebx+0x10]
    c.eax = c.eax | 0x2u;  // 002551A4 or eax, 0x02
    W32(c.ebx + 0x134u, 0x405C0008u);  // 002551A7 mov dword ptr [ebx+0x134], 0x405C0008
    W32(c.ebx + 0xD4u, 0x1u);  // 002551B1 mov dword ptr [ebx+0xD4], 0x01
    W32(c.ebx + 0x10u, c.eax);  // 002551BB mov [ebx+0x10], eax
    c.esi = Pop(c);  // 002551BE pop esi
    return Ret(c);  // 002551BF ret
}

// SP_script_origin (00255580): spawn for script_origin.
void SP_script_origin(X86Context& c) {
    Push(c, c.esi);  // 00255580 push esi
    c.esi = R32(c.esp + 0x8u);  // 00255581 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00255585 push edi
    CallAt(c, 0x0024C3B0, 0x0025558B);  // 00255586 call 0x0024C3B0
    c.edi = c.esi;  // 0025558B mov edi, esi
    W32(c.esi + 0x134u, 0x0u);  // 0025558D mov dword ptr [esi+0x134], 0x00
    CallAt(c, 0x002D7FE0, 0x0025559C);  // 00255597 call 0x002D7FE0
    c.eax = R32(c.esi + 0xA8u);  // 0025559C mov eax, [esi+0xA8]
    if (c.eax != 0) {  // 002555A4 jz 0x002555B4
        c.eax = R32(c.esi + 0x10u);  // 002555A6 mov eax, [esi+0x10]
        c.eax = c.eax | 0x80u;  // 002555A9 or eax, 0x80
        c.edi = Pop(c);  // 002555AE pop edi
        W32(c.esi + 0x10u, c.eax);  // 002555AF mov [esi+0x10], eax
        c.esi = Pop(c);  // 002555B2 pop esi
        return Ret(c);  // 002555B3 ret
    }
    c.eax = R32(c.esi + 0xD4u);  // 002555B4 mov eax, [esi+0xD4]
    c.eax = c.eax | 0x1u;  // 002555BA or eax, 0x01
    c.edi = Pop(c);  // 002555BD pop edi
    W32(c.esi + 0xD4u, c.eax);  // 002555BE mov [esi+0xD4], eax
    c.esi = Pop(c);  // 002555C4 pop esi
    return Ret(c);  // 002555C5 ret
}

// SP_script_brushmodel (002555D0): spawn for script_brushmodel.
void SP_script_brushmodel(X86Context& c) {
    Push(c, c.esi);  // 002555D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 002555D1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 002555D5 push edi
    c.eax = c.esi;  // 002555D6 mov eax, esi
    CallAt(c, 0x002D87A0, 0x002555DD);  // 002555D8 call 0x002D87A0
    CallAt(c, 0x0024C3B0, 0x002555E2);  // 002555DD call 0x0024C3B0
    c.edi = c.esi;  // 002555E2 mov edi, esi
    W32(c.esi + 0x134u, 0x1u);  // 002555E4 mov dword ptr [esi+0x134], 0x01
    CallAt(c, 0x002D7FE0, 0x002555F3);  // 002555EE call 0x002D7FE0
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x1u) != 0) {  // 002555FA jz 0x00255606
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | 0x3000u);  // 002555FC or dword ptr [esi+0x2A4], 0x3000
    }
    c.edi = Pop(c);  // 00255606 pop edi
    c.esi = Pop(c);  // 00255607 pop esi
    return Ret(c);  // 00255608 ret
}

// Reached_ScriptMover (00255610): a script mover has reached its end: stopped and notified
void Reached_ScriptMover(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00255610 push ebx
    Push(c, c.ebp);  // 00255611 push ebp
    Push(c, c.esi);  // 00255612 push esi
    c.esi = R32(c.esp + 0x10u);  // 00255613 mov esi, [esp+0x10]
    c.eax = R32(c.esi + 0x14u);  // 00255617 mov eax, [esi+0x14]
    ua = c.eax;
    Push(c, c.edi);  // 0025561C push edi
    c.edi = c.esi + 0x14u;  // 0025561D lea edi, [esi+0x14]
    if (ua == 0) goto loc_00255697;  // 00255620 jz 0x00255697
    c.eax = R32(c.esi + 0x1Cu);  // 00255622 mov eax, [esi+0x1C]
    c.edx = R32(c.esi + 0x18u);  // 00255625 mov edx, [esi+0x18]
    c.ecx = R32(0x98540Cu);  // 00255628 mov ecx, [0x0098540C]
    c.eax = c.eax + c.edx;  // 0025562E add eax, edx
    if (int32_t(c.eax) > int32_t(c.ecx)) goto loc_00255697;  // 00255632 jnle 0x00255697
    c.ebp = R32(c.esi + 0x38Cu);  // 00255634 mov ebp, [esi+0x38C]
    LoadSS(c, 0, R32(c.esi + 0x2FCu));  // 0025563A movss xmm0, dword ptr [esi+0x2FC]
    LoadSS(c, 1, R32(c.esi + 0x384u));  // 00255642 movss xmm1, dword ptr [esi+0x384]
    c.ecx = c.esi + 0x2C0u;  // 0025564A lea ecx, [esi+0x2C0]
    Push(c, c.ebp);  // 00255650 push ebp
    Push(c, c.ecx);  // 00255651 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00255652 movss [esp], xmm0
    c.edx = c.esi + 0x2E0u;  // 00255657 lea edx, [esi+0x2E0]
    c.eax = c.esi + 0x2D0u;  // 0025565D lea eax, [esi+0x2D0]
    Push(c, c.edi);  // 00255663 push edi
    c.ebx = c.esi + 0x140u;  // 00255664 lea ebx, [esi+0x140]
    CallAt(c, 0x002545E0, 0x0025566F);  // 0025566A call 0x002545E0
    c.ebp = c.eax;  // 0025566F mov ebp, eax
    c.eax = R32(0x98540Cu);  // 00255671 mov eax, [0x0098540C]
    c.esp = c.esp + 0xCu;  // 00255676 add esp, 0x0C
    c.ecx = c.ebx;  // 00255679 mov ecx, ebx
    CallAt(c, 0x002D62C0, 0x00255680);  // 0025567B call 0x002D62C0
    c.edi = c.esi;  // 00255680 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x00255687);  // 00255682 call 0x002D7FE0
    if (c.ebp == 0) goto loc_00255697;  // 00255689 jz 0x00255697
    c.ecx = R32(0x97A72Cu);  // 0025568B mov ecx, [0x0097A72C]
    Push(c, c.ecx);  // 00255691 push ecx
    CallAt(c, 0x002B75C0, 0x00255697);  // 00255692 call 0x002B75C0
loc_00255697:
    c.eax = R32(c.esi + 0x38u);  // 00255697 mov eax, [esi+0x38]
    ua = c.eax;
    c.edi = c.esi + 0x38u;  // 0025569C lea edi, [esi+0x38]
    if (ua == 0) goto loc_002557BB;  // 0025569F jz 0x002557BB
    c.edx = R32(c.esi + 0x40u);  // 002556A5 mov edx, [esi+0x40]
    c.ecx = R32(c.esi + 0x3Cu);  // 002556A8 mov ecx, [esi+0x3C]
    c.eax = R32(0x98540Cu);  // 002556AB mov eax, [0x0098540C]
    c.edx = c.edx + c.ecx;  // 002556B0 add edx, ecx
    if (int32_t(c.edx) > int32_t(c.eax)) goto loc_002557BB;  // 002556B4 jnle 0x002557BB
    c.ebp = R32(c.esi + 0x388u);  // 002556BA mov ebp, [esi+0x388]
    LoadSS(c, 0, R32(c.esi + 0x300u));  // 002556C0 movss xmm0, dword ptr [esi+0x300]
    LoadSS(c, 1, R32(c.esi + 0x2F4u));  // 002556C8 movss xmm1, dword ptr [esi+0x2F4]
    c.ecx = c.esi + 0x310u;  // 002556D0 lea ecx, [esi+0x310]
    Push(c, c.ebp);  // 002556D6 push ebp
    Push(c, c.ecx);  // 002556D7 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002556D8 movss [esp], xmm0
    c.edx = c.esi + 0x3A0u;  // 002556DD lea edx, [esi+0x3A0]
    c.eax = c.esi + 0x390u;  // 002556E3 lea eax, [esi+0x390]
    Push(c, c.edi);  // 002556E9 push edi
    c.ebx = c.esi + 0x150u;  // 002556EA lea ebx, [esi+0x150]
    CallAt(c, 0x002545E0, 0x002556F5);  // 002556F0 call 0x002545E0
    c.ebp = c.eax;  // 002556F5 mov ebp, eax
    c.eax = R32(0x98540Cu);  // 002556F7 mov eax, [0x0098540C]
    c.esp = c.esp + 0xCu;  // 002556FC add esp, 0x0C
    c.ecx = c.ebx;  // 002556FF mov ecx, ebx
    CallAt(c, 0x002D62C0, 0x00255706);  // 00255701 call 0x002D62C0
    c.edi = c.esi;  // 00255706 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0025570D);  // 00255708 call 0x002D7FE0
    if (c.ebp == 0) goto loc_002557BB;  // 0025570F jz 0x002557BB
    LoadSS(c, 0, R32(c.ebx));  // 00255715 movss xmm0, dword ptr [ebx]
    LoadSS(c, 1, R32(0x83EBD8u));  // 00255719 movss xmm1, dword ptr [0x0083EBD8]
    LoadSS(c, 2, R32(0x83EBD4u));  // 00255721 movss xmm2, dword ptr [0x0083EBD4]
    LoadSS(c, 3, R32(0x83EB60u));  // 00255729 movss xmm3, dword ptr [0x0083EB60]
    LoadSS(c, 4, R32(0x83EBCCu));  // 00255731 movss xmm4, dword ptr [0x0083EBCC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00255739 mulss xmm0, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0025573D cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 00255741 and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00255746 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0025574A mulss xmm0, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 00255751 jbe 0x00255757
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00255753 subss xmm0, xmm4
    }
    W32(c.ebx, c.xmm[0].u[0]);  // 00255757 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.esi + 0x154u));  // 0025575B movss xmm0, dword ptr [esi+0x154]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00255763 mulss xmm0, xmm1
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00255767 cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 0025576B and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00255771 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00255775 mulss xmm0, xmm2
    W32(c.esi + 0x154u, c.xmm[0].u[0]);  // 00255779 movss [esi+0x154], xmm0
    LoadSS(c, 0, R32(c.esi + 0x158u));  // 00255781 movss xmm0, dword ptr [esi+0x158]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00255789 mulss xmm0, xmm1
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0025578D cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 00255791 and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00255797 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0025579B mulss xmm0, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 002557A2 jbe 0x002557A8
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002557A4 subss xmm0, xmm4
    }
    W32(c.esi + 0x158u, c.xmm[0].u[0]);  // 002557A8 movss [esi+0x158], xmm0
    c.eax = R32(0x97A77Cu);  // 002557B0 mov eax, [0x0097A77C]
    Push(c, c.eax);  // 002557B5 push eax
    CallAt(c, 0x002B75C0, 0x002557BB);  // 002557B6 call 0x002B75C0
loc_002557BB:
    c.edi = Pop(c);  // 002557BB pop edi
    c.esi = Pop(c);  // 002557BC pop esi
    c.ebp = Pop(c);  // 002557BD pop ebp
    c.ebx = Pop(c);  // 002557BE pop ebx
    return Ret(c);  // 002557BF ret
}

// G_SpawnLightColor (00258220): the light (default 100) and color (default 1 1 1) spawn keys packed into a colour
// word (each channel times 255, the light times 0.25, at most 255) for the entity (in: ESI)
void G_SpawnLightColor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x1Cu;  // 00258220 sub esp, 0x1C
    Push(c, c.ebx);  // 00258223 push ebx
    c.ebx = R32(0x98E440u);  // 00258224 mov ebx, [0x0098E440]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.edi);  // 0025822D push edi
    if ((ua & ub) == 0) {  // 0025822E jnz 0x00258248
        c.ebx = c.ebx | 0x1u;  // 00258230 or ebx, 0x01
        c.edx = 0x83B07Cu;  // 00258233 mov edx, 0x83B07C
        W32(0x98E440u, c.ebx);  // 00258238 mov [0x0098E440], ebx
        CallAt(c, 0x00292FE0, 0x00258243);  // 0025823E call 0x00292FE0
        W32(0x98E43Cu, c.eax);  // 00258243 mov [0x0098E43C], eax
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 0025824B jnz 0x00258265
        c.ebx = c.ebx | 0x2u;  // 0025824D or ebx, 0x02
        c.edx = 0x83B074u;  // 00258250 mov edx, 0x83B074
        W32(0x98E440u, c.ebx);  // 00258255 mov [0x0098E440], ebx
        CallAt(c, 0x00292FE0, 0x00258260);  // 0025825B call 0x00292FE0
        W32(0x98E438u, c.eax);  // 00258260 mov [0x0098E438], eax
    }
    c.edx = R32(0x98E43Cu);  // 00258265 mov edx, [0x0098E43C]
    c.eax = c.esp + 0x8u;  // 0025826B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0025826F push eax
    Push(c, 0x42C80000u);  // 00258270 push 0x42C80000
    CallAt(c, 0x00249DA0, 0x0025827A);  // 00258275 call 0x00249DA0
    LoadSS(c, 0, R32(0x83EB20u));  // 0025827A movss xmm0, dword ptr [0x0083EB20]
    c.ebx = c.eax;  // 00258282 mov ebx, eax
    c.eax = R32(0x98E438u);  // 00258284 mov eax, [0x0098E438]
    c.esp = c.esp + 0x8u;  // 00258289 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0025828C lea ecx, [esp+0x18]
    c.edi = c.esp + 0xCu;  // 00258290 lea edi, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00258294 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025829A movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002582A0 movss [esp+0x14], xmm0
    CallAt(c, 0x00249CD0, 0x002582AB);  // 002582A6 call 0x00249CD0
    if (c.ebx == 0) {  // 002582AD jnz 0x002582B7
        if (c.eax == 0) goto loc_00258343;  // 002582B1 jz 0x00258343
    }
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 002582B7 movss xmm1, dword ptr [esp+0x18]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 002582BD movss xmm0, dword ptr [0x0083EB8C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002582C5 mulss xmm1, xmm0
    c.edi = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002582C9 cvttss2si edi, xmm1
    if (int32_t(c.edi) > int32_t(0xFFu)) {  // 002582D3 jle 0x002582DA
        c.edi = 0xFFu;  // 002582D5 mov edi, 0xFF
    }
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 002582DA movss xmm1, dword ptr [esp+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002582E0 mulss xmm1, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002582E4 cvttss2si edx, xmm1
    if (int32_t(c.edx) > int32_t(0xFFu)) {  // 002582EE jle 0x002582F5
        c.edx = 0xFFu;  // 002582F0 mov edx, 0xFF
    }
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002582F5 movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002582FB mulss xmm1, xmm0
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002582FF cvttss2si ecx, xmm1
    if (int32_t(c.ecx) > int32_t(0xFFu)) {  // 00258309 jle 0x00258310
        c.ecx = 0xFFu;  // 0025830B mov ecx, 0xFF
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00258310 movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 00258316 mulss xmm0, [0x0083EC24]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0025831E cvttss2si eax, xmm0
    if (int32_t(c.eax) > int32_t(0xFFu)) {  // 00258327 jle 0x0025832E
        c.eax = 0xFFu;  // 00258329 mov eax, 0xFF
    }
    c.eax = c.eax << 8u;  // 0025832E shl eax, 0x08
    c.eax = c.eax | c.ecx;  // 00258331 or eax, ecx
    c.eax = c.eax << 8u;  // 00258333 shl eax, 0x08
    c.eax = c.eax | c.edx;  // 00258336 or eax, edx
    c.eax = c.eax << 8u;  // 00258338 shl eax, 0x08
    c.eax = c.eax | c.edi;  // 0025833B or eax, edi
    W32(c.esi + 0xA8u, c.eax);  // 0025833D mov [esi+0xA8], eax
loc_00258343:
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x40u;
    W32(c.esi + 0x33Cu, 0x5u);  // 0025834A mov dword ptr [esi+0x33C], 0x05
    if ((ua & ub) == 0) {  // 00258354 jnz 0x00258360
        W32(c.esi + 0x330u, 0x1u);  // 00258356 mov dword ptr [esi+0x330], 0x01
    }
    c.edi = c.esi;  // 00258360 mov edi, esi
    W8(c.esi + 0x298u, uint8_t(0x7u));  // 00258362 mov byte ptr [esi+0x298], 0x07
    W32(c.esi + 0xD4u, 0x80u);  // 00258369 mov dword ptr [esi+0xD4], 0x80
    W8(c.esi, uint8_t(0x4u));  // 00258373 mov byte ptr [esi], 0x04
    CallAt(c, 0x002D7FE0, 0x0025837B);  // 00258376 call 0x002D7FE0
    LoadSS(c, 0, R32(c.esi + 0x2FCu));  // 0025837B movss xmm0, dword ptr [esi+0x2FC]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esi + 0x14u, 0x0u);  // 0025838A mov dword ptr [esi+0x14], 0x00
    c.ecx = R32(c.esi + 0x140u);  // 00258391 mov ecx, [esi+0x140]
    W32(c.esi + 0x20u, c.ecx);  // 00258397 mov [esi+0x20], ecx
    c.edx = R32(c.esi + 0x144u);  // 0025839A mov edx, [esi+0x144]
    W32(c.esi + 0x24u, c.edx);  // 002583A0 mov [esi+0x24], edx
    c.eax = R32(c.esi + 0x148u);  // 002583A3 mov eax, [esi+0x148]
    W32(c.esi + 0x28u, c.eax);  // 002583A9 mov [esi+0x28], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002583AC lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edi = Pop(c);  // 002583B0 pop edi
    c.ebx = Pop(c);  // 002583B1 pop ebx
    if (!EvenParity(ua & ub)) {  // 002583B2 jp 0x002583C4
        LoadSS(c, 0, R32(0x83EB90u));  // 002583B4 movss xmm0, dword ptr [0x0083EB90]
        W32(c.esi + 0x2FCu, c.xmm[0].u[0]);  // 002583BC movss [esi+0x2FC], xmm0
    }
    c.eax = uint32_t(sse_cvtt(F(c.esi + 0x2FCu)));  // 002583C4 cvttss2si eax, [esi+0x2FC]
    ua = c.eax;
    W32(c.esi + 0x40u, c.eax);  // 002583CE mov [esi+0x40], eax
    if (int32_t(ua) <= 0) {  // 002583D1 jnle 0x002583DA
        W32(c.esi + 0x40u, 0x1u);  // 002583D3 mov dword ptr [esi+0x40], 0x01
    }
    c.eax = R32(c.esi + 0x40u);  // 002583DA mov eax, [esi+0x40]
    W32(c.esi + 0x324u, c.eax);  // 002583DD mov [esi+0x324], eax
    W32(c.esi + 0x320u, c.eax);  // 002583E3 mov [esi+0x320], eax
    c.esp = c.esp + 0x1Cu;  // 002583E9 add esp, 0x1C
    return Ret(c);  // 002583EC ret
}

// G_LinkOrVtos (002589B0): with no +0x3B8: on into vtos of the origin +0x140; else state +0x33C set to 2 and the
// entity linked (in: EAX)
void G_LinkOrVtos(X86Context& c) {
    Push(c, c.edi);  // 002589B0 push edi
    c.edi = c.eax;  // 002589B1 mov edi, eax
    c.eax = R32(c.edi + 0x3B8u);  // 002589B3 mov eax, [edi+0x3B8]
    if (c.eax == 0) {  // 002589BB jnz 0x002589C9
        c.eax = c.edi + 0x140u;  // 002589BD lea eax, [edi+0x140]
        c.edi = Pop(c);  // 002589C3 pop edi
        return Jump(c, 0x002B78B0);  // 002589C4 jmp 0x002B78B0
    }
    W32(c.edi + 0x33Cu, 0x2u);  // 002589C9 mov dword ptr [edi+0x33C], 0x02
    CallAt(c, 0x002D7FE0, 0x002589D8);  // 002589D3 call 0x002D7FE0
    c.edi = Pop(c);  // 002589D8 pop edi
    return Ret(c);  // 002589D9 ret
}

// G_EntHasLiveDObj (002A7FF0): (entity in EAX): whether its DObj (+0x22c) is live (+0x9c bit 0 clear).
void G_EntHasLiveDObj(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);  // 002A7FF0 mov eax, [eax+0x22C]
    if (c.eax == 0) goto loc_002A8009;  // 002A7FF8 jz 0x002A8009
    if ((uint32_t(R8(c.eax + 0x9Cu)) & 0x1u) != 0) goto loc_002A8009;  // 002A8001 jnz 0x002A8009
    SetLow8(c.eax, 0x1u);  // 002A8003 mov al, 0x01
    c.eax = (c.eax & 0xFF);  // 002A8005 movzx eax, al
    return Ret(c);  // 002A8008 ret
loc_002A8009:
    SetLow8(c.eax, 0u);  // 002A8009 xor al, al
    c.eax = (c.eax & 0xFF);  // 002A800B movzx eax, al
    return Ret(c);  // 002A800E ret
}

// G_EntityDrawnThisFrame (002A8010): 1 when the entity's model (+0x250) was stamped this frame (+0xFC against
// 0x985414), else 0 (in: EAX)
void G_EntityDrawnThisFrame(X86Context& c) {
    c.eax = R32(c.eax + 0x250u);  // 002A8010 mov eax, [eax+0x250]
    if (c.eax != 0) {  // 002A8018 jz 0x002A802F
        c.edx = R32(c.eax + 0xFCu);  // 002A801A mov edx, [eax+0xFC]
        c.eax = R32(0x985414u);  // 002A8020 mov eax, [0x00985414]
        c.ecx = 0u;  // 002A8025 xor ecx, ecx
        SetLow8(c.ecx, (c.edx == c.eax) ? 1u : 0u);  // 002A8029 setz cl
        SetLow8(c.eax, (c.ecx & 0xFF));  // 002A802C mov al, cl
        return Ret(c);  // 002A802E ret
    }
    SetLow8(c.eax, 0u);  // 002A802F xor al, al
    return Ret(c);  // 002A8031 ret
}

// G_TeamsDiffer (002A8040): 1 when neither sentient's team (+0x244, its +4) is 3 and the two differ, else 0 (in:
// EAX, EDX)
void G_TeamsDiffer(X86Context& c) {
    c.ecx = R32(c.eax + 0x244u);  // 002A8040 mov ecx, [eax+0x244]
    c.eax = R32(c.ecx + 0x4u);  // 002A8046 mov eax, [ecx+0x04]
    if (c.eax == 0x3u) goto loc_002A8066;  // 002A804C jz 0x002A8066
    c.ecx = R32(c.edx + 0x244u);  // 002A804E mov ecx, [edx+0x244]
    c.ecx = R32(c.ecx + 0x4u);  // 002A8054 mov ecx, [ecx+0x04]
    if (c.ecx == 0x3u) goto loc_002A8066;  // 002A805A jz 0x002A8066
    c.edx = 0u;  // 002A805C xor edx, edx
    SetLow8(c.edx, (c.eax != c.ecx) ? 1u : 0u);  // 002A8060 setnz dl
    SetLow8(c.eax, (c.edx & 0xFF));  // 002A8063 mov al, dl
    return Ret(c);  // 002A8065 ret
loc_002A8066:
    SetLow8(c.eax, 0u);  // 002A8066 xor al, al
    return Ret(c);  // 002A8068 ret
}

// G_EntityTypeName (002A8070): the name of the entity's type (first byte, below 0x11) from 0x8D5090, else a warning
// text (in: EAX)
void G_EntityTypeName(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 002A8070 mov al, byte ptr [eax]
    if ((c.eax & 0xFF) < 0x11u) {  // 002A8074 jnb 0x002A8081
        c.ecx = (c.eax & 0xFF);  // 002A8076 movzx ecx, al
        c.eax = R32(c.ecx * 4 + 0x8D5090u);  // 002A8079 mov eax, [ecx*4+0x8D5090]
        return Ret(c);  // 002A8080 ret
    }
    c.eax = 0x832838u;  // 002A8081 mov eax, 0x832838
    return Ret(c);  // 002A8086 ret
}

// G_EmptyUnused_2A8090 (002A8090): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2A8090(X86Context& c) {
    return Ret(c);  // 002A8090 ret
}

// G_EmptyUnused_2A80A0 (002A80A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2A80A0(X86Context& c) {
    return Ret(c);  // 002A80A0 ret
}

// G_ClearField34C (002AC700): +0x34C of eax set to 0.0 and 1 returned in al (in: EAX)
void G_ClearField34C(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002AC700 xorps xmm0, xmm0
    W32(c.eax + 0x34Cu, c.xmm[0].u[0]);  // 002AC703 movss [eax+0x34C], xmm0
    SetLow8(c.eax, 0x1u);  // 002AC70B mov al, 0x01
    return Ret(c);  // 002AC70D ret
}

// G_IsBelowRank (002AC710): 1 when the rank byte of eax's +0xC8 (0 when out of range) in ecx's table (+0x44, +0x40)
// is below the argument's +0x594, else 0 (ret 4) (in: EAX, ECX)
void G_IsBelowRank(X86Context& c) {
    c.eax = R32(c.eax + 0xC8u);  // 002AC710 mov eax, [eax+0xC8]
    if (c.eax >= R32(c.ecx + 0x40u)) {  // 002AC719 jb 0x002AC71D
        c.eax = 0u;  // 002AC71B xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x44u);  // 002AC71D mov ecx, [ecx+0x44]
    c.edx = uint32_t(R8(c.ecx + c.eax * 1));  // 002AC720 movzx edx, byte ptr [ecx+eax*1]
    c.eax = R32(c.esp + 0x4u);  // 002AC724 mov eax, [esp+0x04]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(R32(c.eax + 0x594u))) ? 1u : 0u);  // 002AC72E setl al
    return Ret(c, 0x4);  // 002AC731 ret 0x04
}

// G_EntityRunNotifyCallbacks (002B6DE0)
// G_EntityRunNotifyCallbacks: each of the block's six {notify, handler} pairs (+8) for the notify runs its handler
// (0x002f5d60: the value in eax, the handler in esi, the entity in ecx), then the parent block's (+0x38) with no
// value; whether any ran in al (the rest of eax as the game leaves it)
void G_EntityRunNotifyCallbacks(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 002B6DE0 sub esp, 0x08
    Push(c, c.ebx);  // 002B6DE3 push ebx
    Push(c, c.ebp);  // 002B6DE4 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 002B6DE5 mov ebp, [esp+0x14]
    Push(c, c.edi);  // 002B6DE9 push edi
    W32(c.esp + 0x10u, c.ecx);  // 002B6DEA mov [esp+0x10], ecx
    SetLow8(c.ebx, 0u);  // 002B6DEE xor bl, bl
    c.edi = c.ecx + 0xCu;  // 002B6DF0 lea edi, [ecx+0x0C]
    W32(c.esp + 0xCu, 0x6u);  // 002B6DF3 mov dword ptr [esp+0x0C], 0x06
    Push(c, c.esi);  // 002B6DFB push esi
    // 002B6DFC lea esp, [esp] (filler)
loc_002B6E00:
    c.eax = R32(c.edi - 0x4u);  // 002B6E00 mov eax, [edi-0x04]
    if (c.eax == R32(c.esp + 0x20u)) {  // 002B6E07 jnz 0x002B6E18
        c.eax = R32(c.esp + 0x24u);  // 002B6E09 mov eax, [esp+0x24]
        c.esi = R32(c.edi);  // 002B6E0D mov esi, [edi]
        c.ecx = c.ebp;  // 002B6E0F mov ecx, ebp
        CallAt(c, 0x002F5D60, 0x002B6E16);  // 002B6E11 call 0x002F5D60
        SetLow8(c.ebx, 0x1u);  // 002B6E16 mov bl, 0x01
    }
    c.eax = R32(c.esp + 0x10u);  // 002B6E18 mov eax, [esp+0x10]
    c.edi = c.edi + 0x8u;  // 002B6E1C add edi, 0x08
    c.eax = c.eax - 1u;  // 002B6E1F dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 002B6E20 mov [esp+0x10], eax
    if (ua != 0) goto loc_002B6E00;  // 002B6E24 jnz 0x002B6E00
    c.ecx = R32(c.esp + 0x14u);  // 002B6E26 mov ecx, [esp+0x14]
    c.ecx = R32(c.ecx + 0x38u);  // 002B6E2A mov ecx, [ecx+0x38]
    ua = c.ecx;
    c.esi = Pop(c);  // 002B6E2F pop esi
    if (ua != 0) {  // 002B6E30 jz 0x002B6E41
        c.edx = R32(c.esp + 0x1Cu);  // 002B6E32 mov edx, [esp+0x1C]
        Push(c, 0x0u);  // 002B6E36 push 0x00
        Push(c, c.edx);  // 002B6E38 push edx
        Push(c, c.ebp);  // 002B6E39 push ebp
        CallAt(c, 0x002B6DE0, 0x002B6E3F);  // 002B6E3A call 0x002B6DE0
        SetLow8(c.ebx, (c.ebx & 0xFF) | (c.eax & 0xFF));  // 002B6E3F or bl, al
    }
    c.edi = Pop(c);  // 002B6E41 pop edi
    c.ebp = Pop(c);  // 002B6E42 pop ebp
    SetLow8(c.eax, (c.ebx & 0xFF));  // 002B6E43 mov al, bl
    c.ebx = Pop(c);  // 002B6E45 pop ebx
    c.esp = c.esp + 0x8u;  // 002B6E46 add esp, 0x08
    return Ret(c, 0xC);  // 002B6E49 ret 0x0C
}

// G_EntityRemoveNotifyCallback (002B6E50)
// G_EntityRemoveNotifyCallback: clears the entry {+8 key, +0xc value} matching key and value in a chain of blocks
// (six entries each, the next block at +0x38); al 1 when found (eax's upper bytes the entry's address, ecx its index,
// edx its block), else eax 0
void G_EntityRemoveNotifyCallback(X86Context& c) {
    Push(c, c.esi);  // 002B6E50 push esi
    c.esi = R32(c.esp + 0xCu);  // 002B6E51 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 002B6E55 push edi
    c.edi = R32(c.esp + 0xCu);  // 002B6E56 mov edi, [esp+0x0C]
    // 002B6E5A lea ebx, [ebx] (filler)
loc_002B6E60:
    c.ecx = 0u;  // 002B6E60 xor ecx, ecx
    c.eax = c.edx + 0xCu;  // 002B6E62 lea eax, [edx+0x0C]
loc_002B6E65:
    if (R32(c.eax - 0x4u) == c.edi) {  // 002B6E68 jnz 0x002B6E6E
        if (R32(c.eax) == c.esi) goto loc_002B6E82;  // 002B6E6C jz 0x002B6E82
    }
    c.ecx = c.ecx + 1u;  // 002B6E6E inc ecx
    c.eax = c.eax + 0x8u;  // 002B6E6F add eax, 0x08
    if (int32_t(c.ecx) < int32_t(0x6u)) goto loc_002B6E65;  // 002B6E75 jl 0x002B6E65
    c.eax = R32(c.edx + 0x38u);  // 002B6E77 mov eax, [edx+0x38]
    if (c.eax == 0) goto loc_002B6E99;  // 002B6E7C jz 0x002B6E99
    c.edx = c.eax;  // 002B6E7E mov edx, eax
    goto loc_002B6E60;  // 002B6E80 jmp 0x002B6E60
loc_002B6E82:
    c.edi = Pop(c);  // 002B6E82 pop edi
    c.esi = Pop(c);  // 002B6E83 pop esi
    W32(c.edx + c.ecx * 8 + 0xCu, 0x0u);  // 002B6E84 mov dword ptr [edx+ecx*8+0x0C], 0x00
    W32(c.edx + c.ecx * 8 + 0x8u, 0x0u);  // 002B6E8C mov dword ptr [edx+ecx*8+0x08], 0x00
    SetLow8(c.eax, 0x1u);  // 002B6E94 mov al, 0x01
    return Ret(c, 0x8);  // 002B6E96 ret 0x08
loc_002B6E99:
    c.edi = Pop(c);  // 002B6E99 pop edi
    c.esi = Pop(c);  // 002B6E9A pop esi
    SetLow8(c.eax, 0u);  // 002B6E9B xor al, al
    return Ret(c, 0x8);  // 002B6E9D ret 0x08
}

// G_EntityAddNotifyCallback (002B6EA0)
// G_EntityAddNotifyCallback: puts {key, value} in the first entry with no value of a chain of blocks (six entries
// each, the next at +0x38), adding a zeroed block of 0x3c bytes from the allocator at 0x0095f568 (0x00044850) when all
// are full; al 1 (ecx key, edx value), or 0 when the allocation fails
void G_EntityAddNotifyCallback(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002B6EA0 push esi
    Push(c, c.edi);  // 002B6EA1 push edi
    c.edi = c.eax;  // 002B6EA2 mov edi, eax
    c.esi = 0u;  // 002B6EA4 xor esi, esi
loc_002B6EA6:
    c.eax = 0u;  // 002B6EA6 xor eax, eax
    c.ecx = c.edi + 0xCu;  // 002B6EA8 lea ecx, [edi+0x0C]
    goto loc_002B6EB0;  // 002B6EAB jmp 0x002B6EB0
loc_002B6EB0:
    if (R32(c.ecx) == c.esi) goto loc_002B6F33;  // 002B6EB2 jz 0x002B6F33
    c.eax = c.eax + 1u;  // 002B6EB4 inc eax
    c.ecx = c.ecx + 0x8u;  // 002B6EB5 add ecx, 0x08
    if (int32_t(c.eax) < int32_t(0x6u)) goto loc_002B6EB0;  // 002B6EBB jl 0x002B6EB0
    if (R32(c.edi + 0x38u) != c.esi) goto loc_002B6F2B;  // 002B6EC0 jnz 0x002B6F2B
    c.ecx = R32(0x95F568u);  // 002B6EC2 mov ecx, [0x0095F568]
    Push(c, c.esi);  // 002B6EC8 push esi
    Push(c, 0x3Cu);  // 002B6EC9 push 0x3C
    CallAt(c, 0x00044850, 0x002B6ED0);  // 002B6ECB call 0x00044850
    if (c.eax == c.esi) goto loc_002B6F22;  // 002B6ED2 jz 0x002B6F22
    W32(c.eax, c.esi);  // 002B6ED4 mov [eax], esi
    W32(c.eax + 0x4u, c.esi);  // 002B6ED6 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.esi);  // 002B6ED9 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.esi);  // 002B6EDC mov [eax+0x0C], esi
    c.ecx = c.eax + 0x8u;  // 002B6EDF lea ecx, [eax+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 002B6EE2 mov [ecx+0x08], esi
    W32(c.ecx + 0xCu, c.esi);  // 002B6EE5 mov [ecx+0x0C], esi
    c.ecx = c.ecx + 0x8u;  // 002B6EE8 add ecx, 0x08
    W32(c.ecx + 0x8u, c.esi);  // 002B6EEB mov [ecx+0x08], esi
    W32(c.ecx + 0xCu, c.esi);  // 002B6EEE mov [ecx+0x0C], esi
    c.ecx = c.ecx + 0x8u;  // 002B6EF1 add ecx, 0x08
    W32(c.ecx + 0x8u, c.esi);  // 002B6EF4 mov [ecx+0x08], esi
    c.ecx = c.ecx + 0x8u;  // 002B6EF7 add ecx, 0x08
    W32(c.ecx + 0x4u, c.esi);  // 002B6EFA mov [ecx+0x04], esi
    c.ecx = c.ecx + 0x8u;  // 002B6EFD add ecx, 0x08
    W32(c.ecx, c.esi);  // 002B6F00 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 002B6F02 mov [ecx+0x04], esi
    c.ecx = c.ecx + 0x8u;  // 002B6F05 add ecx, 0x08
    W32(c.ecx, c.esi);  // 002B6F08 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 002B6F0A mov [ecx+0x04], esi
    W32(c.eax + 0x38u, c.esi);  // 002B6F0D mov [eax+0x38], esi
    c.ecx = c.eax + 0xCu;  // 002B6F10 lea ecx, [eax+0x0C]
    c.edx = 0x6u;  // 002B6F13 mov edx, 0x06
loc_002B6F18:
    W32(c.ecx, c.esi);  // 002B6F18 mov [ecx], esi
    c.ecx = c.ecx + 0x8u;  // 002B6F1A add ecx, 0x08
    c.edx = c.edx - 1u;  // 002B6F1D dec edx
    if (c.edx != 0) goto loc_002B6F18;  // 002B6F1E jnz 0x002B6F18
    goto loc_002B6F24;  // 002B6F20 jmp 0x002B6F24
loc_002B6F22:
    c.eax = 0u;  // 002B6F22 xor eax, eax
loc_002B6F24:
    ua = c.eax; ub = c.esi;
    W32(c.edi + 0x38u, c.eax);  // 002B6F26 mov [edi+0x38], eax
    if (ua == ub) goto loc_002B6F4A;  // 002B6F29 jz 0x002B6F4A
loc_002B6F2B:
    c.edi = R32(c.edi + 0x38u);  // 002B6F2B mov edi, [edi+0x38]
    goto loc_002B6EA6;  // 002B6F2E jmp 0x002B6EA6
loc_002B6F33:
    c.ecx = R32(c.esp + 0xCu);  // 002B6F33 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 002B6F37 mov edx, [esp+0x10]
    W32(c.edi + c.eax * 8 + 0x8u, c.ecx);  // 002B6F3B mov [edi+eax*8+0x08], ecx
    W32(c.edi + c.eax * 8 + 0xCu, c.edx);  // 002B6F3F mov [edi+eax*8+0x0C], edx
    c.edi = Pop(c);  // 002B6F43 pop edi
    SetLow8(c.eax, 0x1u);  // 002B6F44 mov al, 0x01
    c.esi = Pop(c);  // 002B6F46 pop esi
    return Ret(c, 0x8);  // 002B6F47 ret 0x08
loc_002B6F4A:
    c.edi = Pop(c);  // 002B6F4A pop edi
    SetLow8(c.eax, 0u);  // 002B6F4B xor al, al
    c.esi = Pop(c);  // 002B6F4D pop esi
    return Ret(c, 0x8);  // 002B6F4E ret 0x08
}

// G_AddNotifyByName (002B6F60): a name (edx) hashed (Com_HashKeyNoCase) and a notify callback added for it
// (G_EntityAddNotifyCallback) with the arguments (ret 8)
void G_AddNotifyByName(X86Context& c) {
    Push(c, c.esi);  // 002B6F60 push esi
    Push(c, c.ecx);  // 002B6F61 push ecx
    c.esi = c.esp;  // 002B6F62 mov esi, esp
    CallAt(c, 0x00292FE0, 0x002B6F69);  // 002B6F64 call 0x00292FE0
    W32(c.esi, c.eax);  // 002B6F69 mov [esi], eax
    c.eax = R32(c.esp + 0x10u);  // 002B6F6B mov eax, [esp+0x10]
    Push(c, c.eax);  // 002B6F6F push eax
    c.eax = R32(c.esp + 0x10u);  // 002B6F70 mov eax, [esp+0x10]
    CallAt(c, 0x002B6EA0, 0x002B6F79);  // 002B6F74 call 0x002B6EA0
    c.esi = Pop(c);  // 002B6F79 pop esi
    return Ret(c, 0x8);  // 002B6F7A ret 0x08
}

// G_FindConfigstringIndex (002C39A0)
// G_FindConfigstringIndex: the index (from 1) of a name among the configstrings from start + 1 (0x00964ce0, script
// strings, their text at +6), compared without case, up to max (ebx); when it is missing and create is set, the
// first empty slot is given the name (0x002bfd80) and 0x0098601c set for the model and the 0xe0 ranges. 0 for no
// name, when it is missing and not created (the error text built through va and dropped), or when there is no room
void G_FindConfigstringIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C39A0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002C39A1 mov ebp, [esp+0x08]
    if (c.ebp == 0) goto loc_002C3A84;  // 002C39A7 jz 0x002C3A84
    if (uint32_t(R8(c.ebp)) == 0x0u) goto loc_002C3A84;  // 002C39B1 jz 0x002C3A84
    c.ecx = R32(c.esp + 0xCu);  // 002C39B7 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 002C39BB push esi
    c.esi = 0x1u;  // 002C39BC mov esi, 0x01
    ua = c.ebx; ub = c.esi;
    Push(c, c.edi);  // 002C39C3 push edi
    if (int32_t(ua) <= int32_t(ub)) goto loc_002C3A00;  // 002C39C4 jle 0x002C3A00
    c.edi = c.ecx * 4 + 0x964CE4u;  // 002C39C6 lea edi, [ecx*4+0x964CE4]
    // 002C39CD lea ecx, [ecx] (filler)
loc_002C39D0:
    c.eax = R32(c.edi);  // 002C39D0 mov eax, [edi]
    if (c.eax != 0) {  // 002C39D4 jz 0x002C39DB
        c.eax = c.eax + 0x6u;  // 002C39D6 add eax, 0x06
        goto loc_002C39DD;  // 002C39D9 jmp 0x002C39DD
    }
    c.eax = 0u;  // 002C39DB xor eax, eax
loc_002C39DD:
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002C3A00;  // 002C39E0 jz 0x002C3A00
    Push(c, c.ebp);  // 002C39E2 push ebp
    Push(c, c.eax);  // 002C39E3 push eax
    CallAt(c, 0x001F1443, 0x002C39E9);  // 002C39E4 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002C39E9 add esp, 0x08
    if (c.eax == 0) goto loc_002C3A7E;  // 002C39EE jz 0x002C3A7E
    c.ecx = R32(c.esp + 0x14u);  // 002C39F4 mov ecx, [esp+0x14]
    c.esi = c.esi + 1u;  // 002C39F8 inc esi
    c.edi = c.edi + 0x4u;  // 002C39F9 add edi, 0x04
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002C39D0;  // 002C39FE jl 0x002C39D0
loc_002C3A00:
    c.eax = R32(c.esp + 0x18u);  // 002C3A00 mov eax, [esp+0x18]
    if (c.eax != 0) goto loc_002C3A25;  // 002C3A06 jnz 0x002C3A25
    c.eax = R32(c.esp + 0x1Cu);  // 002C3A08 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_002C3A1F;  // 002C3A0E jz 0x002C3A1F
    Push(c, c.ebp);  // 002C3A10 push ebp
    Push(c, c.eax);  // 002C3A11 push eax
    Push(c, 0x83289Cu);  // 002C3A12 push 0x83289C
    CallAt(c, 0x002A93D0, 0x002C3A1C);  // 002C3A17 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002C3A1C add esp, 0x0C
loc_002C3A1F:
    c.edi = Pop(c);  // 002C3A1F pop edi
    c.esi = Pop(c);  // 002C3A20 pop esi
    c.eax = 0u;  // 002C3A21 xor eax, eax
    c.ebp = Pop(c);  // 002C3A23 pop ebp
    return Ret(c);  // 002C3A24 ret
loc_002C3A25:
    if (c.esi == c.ebx) {  // 002C3A27 jnz 0x002C3A57
        if (int32_t(c.ecx) <= int32_t(0x230u)) {  // 002C3A2F jnle 0x002C3A45
            if (c.ecx == 0x230u) goto loc_002C3A1F;  // 002C3A31 jz 0x002C3A1F
            c.eax = c.ecx;  // 002C3A33 mov eax, ecx
            ua = c.eax; ub = 0x20u;
            c.eax = c.eax - 0x20u;  // 002C3A35 sub eax, 0x20
            if (ua == ub) goto loc_002C3A1F;  // 002C3A38 jz 0x002C3A1F
            c.edi = Pop(c);  // 002C3A3A pop edi
            c.esi = Pop(c);  // 002C3A3B pop esi
            c.eax = c.eax - 0x80u;  // 002C3A3C sub eax, 0x80
            c.eax = 0u;  // 002C3A41 xor eax, eax
            c.ebp = Pop(c);  // 002C3A43 pop ebp
            return Ret(c);  // 002C3A44 ret
        }
        c.eax = c.ecx;  // 002C3A45 mov eax, ecx
        ua = c.eax; ub = 0x293u;
        c.eax = c.eax - 0x293u;  // 002C3A47 sub eax, 0x293
        if (ua == ub) goto loc_002C3A1F;  // 002C3A4C jz 0x002C3A1F
        c.edi = Pop(c);  // 002C3A4E pop edi
        c.esi = Pop(c);  // 002C3A4F pop esi
        c.eax = c.eax - 0x40u;  // 002C3A50 sub eax, 0x40
        c.eax = 0u;  // 002C3A53 xor eax, eax
        c.ebp = Pop(c);  // 002C3A55 pop ebp
        return Ret(c);  // 002C3A56 ret
    }
    c.eax = c.esi + c.ecx * 1;  // 002C3A57 lea eax, [esi+ecx*1]
    Push(c, c.ebp);  // 002C3A5A push ebp
    Push(c, c.eax);  // 002C3A5B push eax
    CallAt(c, 0x002BFD80, 0x002C3A61);  // 002C3A5C call 0x002BFD80
    c.eax = R32(c.esp + 0x1Cu);  // 002C3A61 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 002C3A65 add esp, 0x08
    if (c.eax != 0x20u) {  // 002C3A6B jz 0x002C3A74
        if (c.eax != 0xE0u) goto loc_002C3A7E;  // 002C3A72 jnz 0x002C3A7E
    }
    W32(0x98601Cu, 0x1u);  // 002C3A74 mov dword ptr [0x0098601C], 0x01
loc_002C3A7E:
    c.edi = Pop(c);  // 002C3A7E pop edi
    c.eax = c.esi;  // 002C3A7F mov eax, esi
    c.esi = Pop(c);  // 002C3A81 pop esi
    c.ebp = Pop(c);  // 002C3A82 pop ebp
    return Ret(c);  // 002C3A83 ret
loc_002C3A84:
    c.eax = 0u;  // 002C3A84 xor eax, eax
    c.ebp = Pop(c);  // 002C3A86 pop ebp
    return Ret(c);  // 002C3A87 ret
}

// G_DObjCreateForEnt (002E3670): an entity's DObj allocated, built and created; the entity queued for removal when
// there is no memory (in: EDI)
void G_DObjCreateForEnt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x22Cu);  // 002E3670 mov eax, [edi+0x22C]
    if (c.eax != 0) goto loc_002E36E9;  // 002E3678 jnz 0x002E36E9
    c.eax = R32(c.edi + 0x220u);  // 002E367A mov eax, [edi+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 002E3683 push esi
    if (ua == ub) goto loc_002E36AF;  // 002E3684 jz 0x002E36AF
    if (int32_t(c.eax) < 0) goto loc_002E369B;  // 002E3688 jl 0x002E369B
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_002E369B;  // 002E368D jnl 0x002E369B
    c.ecx = R32(0x95F638u);  // 002E368F mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 002E3695 mov eax, [ecx+eax*4+0x38]
    goto loc_002E369D;  // 002E3699 jmp 0x002E369D
loc_002E369B:
    c.eax = 0u;  // 002E369B xor eax, eax
loc_002E369D:
    Push(c, 0xA0u);  // 002E369D push 0xA0
    Push(c, 0x10u);  // 002E36A2 push 0x10
    c.ecx = c.eax;  // 002E36A4 mov ecx, eax
    CallAt(c, 0x0028C0F0, 0x002E36AB);  // 002E36A6 call 0x0028C0F0
    if (c.eax != 0) goto loc_002E36BE;  // 002E36AD jnz 0x002E36BE
loc_002E36AF:
    Push(c, 0xA0u);  // 002E36AF push 0xA0
    Push(c, 0x10u);  // 002E36B4 push 0x10
    CallAt(c, 0x00042C50, 0x002E36BB);  // 002E36B6 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 002E36BB add esp, 0x08
loc_002E36BE:
    c.esi = c.eax;  // 002E36BE mov esi, eax
    if (c.esi != 0) {  // 002E36C2 jz 0x002E36D1
        c.eax = R32(c.edi + 0x220u);  // 002E36C4 mov eax, [edi+0x220]
        CallAt(c, 0x0023AFF0, 0x002E36CF);  // 002E36CA call 0x0023AFF0
        goto loc_002E36D3;  // 002E36CF jmp 0x002E36D3
    }
    c.eax = 0u;  // 002E36D1 xor eax, eax
loc_002E36D3:
    W32(c.edi + 0x22Cu, c.eax);  // 002E36D3 mov [edi+0x22C], eax
    c.eax = R32(c.edi + 0x224u);  // 002E36D9 mov eax, [edi+0x224]
    Push(c, c.eax);  // 002E36DF push eax
    CallAt(c, 0x0024CB10, 0x002E36E5);  // 002E36E0 call 0x0024CB10
    c.esp = c.esp + 0x4u;  // 002E36E5 add esp, 0x04
    c.esi = Pop(c);  // 002E36E8 pop esi
loc_002E36E9:
    c.edx = R32(c.edi + 0x22Cu);  // 002E36E9 mov edx, [edi+0x22C]
    c.eax = R32(c.esp + 0x8u);  // 002E36EF mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 002E36F3 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 002E36F7 push edx
    c.edx = R32(c.esp + 0x8u);  // 002E36F8 mov edx, [esp+0x08]
    Push(c, c.eax);  // 002E36FC push eax
    c.eax = R32(c.esp + 0x14u);  // 002E36FD mov eax, [esp+0x14]
    CallAt(c, 0x00245FF0, 0x002E3706);  // 002E3701 call 0x00245FF0
    c.ecx = R32(c.edi + 0x22Cu);  // 002E3706 mov ecx, [edi+0x22C]
    c.esp = c.esp + 0x8u;  // 002E370C add esp, 0x08
    W32(c.ecx + 0x88u, c.edi);  // 002E370F mov [ecx+0x88], edi
    return Ret(c, 0x10);  // 002E3715 ret 0x10
}

// G_DObjGetTagMatrixPtr (002E3720)
// G_DObjGetTagMatrixPtr: the address of an entity's bone matrix for a tag name (its index through 0x0023aea0, esi
// the name), after the skeleton is brought up to date (0x002d7210, edi the entity): 64 bytes a bone from +0x30 of the
// skeleton (+0x20 of the dobj +0x22c), past the dobj's root bones (+0x60), or the bone's offset alone without a
// skeleton; 0 with no dobj or no such tag. ecx as the game leaves it
void G_DObjGetTagMatrixPtr(X86Context& c) {
    Push(c, c.esi);  // 002E3720 push esi
    Push(c, c.edi);  // 002E3721 push edi
    c.edi = c.eax;  // 002E3722 mov edi, eax
    c.eax = R32(c.edi + 0x22Cu);  // 002E3724 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_002E376E;  // 002E372C jz 0x002E376E
    c.esi = c.ecx;  // 002E372E mov esi, ecx
    CallAt(c, 0x0023AEA0, 0x002E3735);  // 002E3730 call 0x0023AEA0
    c.esi = c.eax;  // 002E3735 mov esi, eax
    if (int32_t(c.esi) < 0) goto loc_002E376E;  // 002E3739 jl 0x002E376E
    CallAt(c, 0x002D7210, 0x002E3740);  // 002E373B call 0x002D7210
    c.eax = R32(c.edi + 0x22Cu);  // 002E3740 mov eax, [edi+0x22C]
    c.ecx = R32(c.eax + 0x20u);  // 002E3746 mov ecx, [eax+0x20]
    if (c.ecx == 0) {  // 002E374B jnz 0x002E3759
        c.eax = 0u;  // 002E374D xor eax, eax
        c.esi = c.esi << 6u;  // 002E374F shl esi, 0x06
        c.esi = c.esi + c.eax;  // 002E3752 add esi, eax
        c.edi = Pop(c);  // 002E3754 pop edi
        c.eax = c.esi;  // 002E3755 mov eax, esi
        c.esi = Pop(c);  // 002E3757 pop esi
        return Ret(c);  // 002E3758 ret
    }
    c.eax = uint32_t(R8(c.eax + 0x60u));  // 002E3759 movzx eax, byte ptr [eax+0x60]
    c.eax = c.eax << 6u;  // 002E375D shl eax, 0x06
    c.eax = c.eax + c.ecx * 1 + 0x30u;  // 002E3760 lea eax, [eax+ecx*1+0x30]
    c.esi = c.esi << 6u;  // 002E3764 shl esi, 0x06
    c.esi = c.esi + c.eax;  // 002E3767 add esi, eax
    c.edi = Pop(c);  // 002E3769 pop edi
    c.eax = c.esi;  // 002E376A mov eax, esi
    c.esi = Pop(c);  // 002E376C pop esi
    return Ret(c);  // 002E376D ret
loc_002E376E:
    c.edi = Pop(c);  // 002E376E pop edi
    c.eax = 0u;  // 002E376F xor eax, eax
    c.esi = Pop(c);  // 002E3771 pop esi
    return Ret(c);  // 002E3772 ret
}

// G_DObjGetWorldTagMatrix (002E3780)
// G_DObjGetWorldTagMatrix: a bone's world matrix into out: the skeleton brought up to date (0x002d7210, edi the
// entity), the entity's axis from its angles (+0x150; forward, then the right negated, then up) and its origin
// (+0x140) as a matrix in the game's locals, times the bone's matrix (64 bytes a bone from +0x30 of the skeleton,
// past the dobj's root bones) through 0x00295060 (eax the local matrix, ecx the bone's, edx out). eax as it returns
void G_DObjGetWorldTagMatrix(X86Context& c) {
    c.esp = c.esp - 0x3Cu;  // 002E3780 sub esp, 0x3C
    Push(c, c.ebx);  // 002E3783 push ebx
    c.ebx = R32(c.esp + 0x44u);  // 002E3784 mov ebx, [esp+0x44]
    Push(c, c.ebp);  // 002E3788 push ebp
    Push(c, c.esi);  // 002E3789 push esi
    Push(c, c.edi);  // 002E378A push edi
    c.edi = c.ebx;  // 002E378B mov edi, ebx
    CallAt(c, 0x002D7210, 0x002E3792);  // 002E378D call 0x002D7210
    c.eax = R32(c.ebx + 0x22Cu);  // 002E3792 mov eax, [ebx+0x22C]
    c.ecx = R32(c.eax + 0x20u);  // 002E3798 mov ecx, [eax+0x20]
    if (c.ecx == 0) {  // 002E379D jnz 0x002E37A3
        c.ebp = 0u;  // 002E379F xor ebp, ebp
        goto loc_002E37AE;  // 002E37A1 jmp 0x002E37AE
    }
    c.eax = uint32_t(R8(c.eax + 0x60u));  // 002E37A3 movzx eax, byte ptr [eax+0x60]
    c.eax = c.eax << 6u;  // 002E37A7 shl eax, 0x06
    c.ebp = c.eax + c.ecx * 1 + 0x30u;  // 002E37AA lea ebp, [eax+ecx*1+0x30]
loc_002E37AE:
    c.ecx = c.esp + 0x1Cu;  // 002E37AE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 002E37B2 push ecx
    c.edx = c.ebx + 0x150u;  // 002E37B3 lea edx, [ebx+0x150]
    Push(c, c.edx);  // 002E37B9 push edx
    c.esi = c.esp + 0x3Cu;  // 002E37BA lea esi, [esp+0x3C]
    c.edi = c.esp + 0x18u;  // 002E37BE lea edi, [esp+0x18]
    CallAt(c, 0x002A2AF0, 0x002E37C7);  // 002E37C2 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 002E37C7 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x5Cu);  // 002E37CA mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 002E37CE mov edx, [esp+0x60]
    c.xmm[1] = c.xmm[0];  // 002E37D2 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 002E37D5 subss xmm1, [esp+0x18]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002E37DB movss [esp+0x30], xmm1
    c.xmm[1] = c.xmm[0];  // 002E37E1 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 002E37E4 subss xmm0, [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 002E37EA subss xmm1, [esp+0x1C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002E37F0 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x140u));  // 002E37F6 movss xmm0, dword ptr [ebx+0x140]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002E37FE movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x144u));  // 002E3804 movss xmm0, dword ptr [ebx+0x144]
    c.ecx = c.ecx << 6u;  // 002E380C shl ecx, 0x06
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002E380F movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x148u));  // 002E3815 movss xmm0, dword ptr [ebx+0x148]
    c.esp = c.esp + 0x8u;  // 002E381D add esp, 0x08
    c.ecx = c.ecx + c.ebp;  // 002E3820 add ecx, ebp
    c.eax = c.esp + 0x1Cu;  // 002E3822 lea eax, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002E3826 movss [esp+0x2C], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002E382C movss [esp+0x48], xmm0
    CallAt(c, 0x00295060, 0x002E3837);  // 002E3832 call 0x00295060
    c.edi = Pop(c);  // 002E3837 pop edi
    c.esi = Pop(c);  // 002E3838 pop esi
    c.ebp = Pop(c);  // 002E3839 pop ebp
    c.ebx = Pop(c);  // 002E383A pop ebx
    c.esp = c.esp + 0x3Cu;  // 002E383B add esp, 0x3C
    return Ret(c);  // 002E383E ret
}

// G_SetBoneRotationByTag (002E3840): when the entity (edi) has a model and the tag eax exists (DObj_GetTagIndex),
// its rotation set (G_DObjSetBoneRotation) to the argument; 1, else 0 (in: EDI)
void G_SetBoneRotationByTag(X86Context& c) {
    c.eax = R32(c.edi + 0x22Cu);  // 002E3840 mov eax, [edi+0x22C]
    if (c.eax != 0) {  // 002E3848 jz 0x002E3853
        CallAt(c, 0x0023AEA0, 0x002E384F);  // 002E384A call 0x0023AEA0
        if (int32_t(c.eax) >= 0) goto loc_002E3856;  // 002E3851 jnl 0x002E3856
    }
    c.eax = 0u;  // 002E3853 xor eax, eax
    return Ret(c);  // 002E3855 ret
loc_002E3856:
    Push(c, 0x0u);  // 002E3856 push 0x00
    Push(c, c.eax);  // 002E3858 push eax
    c.eax = R32(c.esp + 0xCu);  // 002E3859 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 002E385D push eax
    Push(c, 0x82EEC0u);  // 002E385E push 0x82EEC0
    Push(c, c.edi);  // 002E3863 push edi
    CallAt(c, 0x002DE420, 0x002E3869);  // 002E3864 call 0x002DE420
    c.esp = c.esp + 0x14u;  // 002E3869 add esp, 0x14
    c.eax = 0x1u;  // 002E386C mov eax, 0x01
    return Ret(c);  // 002E3871 ret
}

// G_SetBoneRotationThunk (002E3880): G_DObjSetBoneRotation with eax, ecx, edx and two arguments; returns 1
void G_SetBoneRotationThunk(X86Context& c) {
    Push(c, c.eax);  // 002E3880 push eax
    c.eax = R32(c.esp + 0xCu);  // 002E3881 mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 002E3885 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 002E3886 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 002E388A push edx
    Push(c, c.eax);  // 002E388B push eax
    Push(c, c.ecx);  // 002E388C push ecx
    CallAt(c, 0x002DE420, 0x002E3892);  // 002E388D call 0x002DE420
    c.esp = c.esp + 0x14u;  // 002E3892 add esp, 0x14
    c.eax = 0x1u;  // 002E3895 mov eax, 0x01
    return Ret(c);  // 002E389A ret
}

// G_EntLinkToWithOffset (002E44B0): an entity linked to another's tag, with an origin and angle offset turned into an
// axis (in: EAX, EDX, ECX)
void G_EntLinkToWithOffset(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002E44B0 sub esp, 0x0C
    Push(c, c.esi);  // 002E44B3 push esi
    Push(c, c.eax);  // 002E44B4 push eax
    c.eax = R32(c.esp + 0x18u);  // 002E44B5 mov eax, [esp+0x18]
    c.esi = c.edx;  // 002E44B9 mov esi, edx
    Push(c, c.ecx);  // 002E44BB push ecx
    Push(c, c.esi);  // 002E44BC push esi
    CallAt(c, 0x002DF740, 0x002E44C2);  // 002E44BD call 0x002DF740
    c.esp = c.esp + 0xCu;  // 002E44C2 add esp, 0x0C
    if (c.eax == 0) {  // 002E44C7 jnz 0x002E44CE
        c.esi = Pop(c);  // 002E44C9 pop esi
        c.esp = c.esp + 0xCu;  // 002E44CA add esp, 0x0C
        return Ret(c);  // 002E44CD ret
    }
    c.edx = R32(c.esp + 0x1Cu);  // 002E44CE mov edx, [esp+0x1C]
    Push(c, c.ebx);  // 002E44D2 push ebx
    Push(c, c.ebp);  // 002E44D3 push ebp
    c.ebp = R32(c.esi + 0x3CCu);  // 002E44D4 mov ebp, [esi+0x3CC]
    Push(c, c.edi);  // 002E44DA push edi
    c.ebx = c.ebp + 0x10u;  // 002E44DB lea ebx, [ebp+0x10]
    Push(c, c.ebx);  // 002E44DE push ebx
    c.esi = c.ebx + 0x18u;  // 002E44DF lea esi, [ebx+0x18]
    Push(c, c.edx);  // 002E44E2 push edx
    c.edi = c.esp + 0x18u;  // 002E44E3 lea edi, [esp+0x18]
    CallAt(c, 0x002A2AF0, 0x002E44EC);  // 002E44E7 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 002E44EC xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 002E44EF mov eax, [esp+0x2C]
    c.xmm[1] = c.xmm[0];  // 002E44F3 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 002E44F6 subss xmm1, [esp+0x18]
    W32(c.ebx + 0xCu, c.xmm[1].u[0]);  // 002E44FC movss [ebx+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 002E4501 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 002E4504 subss xmm1, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 002E450A subss xmm0, [esp+0x20]
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);  // 002E4510 movss [ebx+0x10], xmm1
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 002E4515 movss [ebx+0x14], xmm0
    c.ecx = R32(c.eax);  // 002E451A mov ecx, [eax]
    W32(c.ebp + 0x34u, c.ecx);  // 002E451C mov [ebp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 002E451F mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 002E4522 add esp, 0x08
    W32(c.ebp + 0x38u, c.edx);  // 002E4525 mov [ebp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 002E4528 mov eax, [eax+0x08]
    c.edi = Pop(c);  // 002E452B pop edi
    W32(c.ebp + 0x3Cu, c.eax);  // 002E452C mov [ebp+0x3C], eax
    c.ebp = Pop(c);  // 002E452F pop ebp
    c.ebx = Pop(c);  // 002E4530 pop ebx
    c.eax = 0x1u;  // 002E4531 mov eax, 0x01
    c.esi = Pop(c);  // 002E4536 pop esi
    c.esp = c.esp + 0xCu;  // 002E4537 add esp, 0x0C
    return Ret(c);  // 002E453A ret
}

// G_SpawnAndLink (002E4540): 0x2DF740 of esi with eax and the argument; when that works 0x2E3F10 of esi and 1
void G_SpawnAndLink(X86Context& c) {
    Push(c, 0x0u);  // 002E4540 push 0x00
    Push(c, c.eax);  // 002E4542 push eax
    c.eax = R32(c.esp + 0xCu);  // 002E4543 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 002E4547 push esi
    CallAt(c, 0x002DF740, 0x002E454D);  // 002E4548 call 0x002DF740
    c.esp = c.esp + 0xCu;  // 002E454D add esp, 0x0C
    if (c.eax == 0) {  // 002E4552 jnz 0x002E4555
        return Ret(c);  // 002E4554 ret
    }
    Push(c, 0x0u);  // 002E4555 push 0x00
    Push(c, c.esi);  // 002E4557 push esi
    CallAt(c, 0x002E3F10, 0x002E455D);  // 002E4558 call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 002E455D add esp, 0x08
    c.eax = 0x1u;  // 002E4560 mov eax, 0x01
    return Ret(c);  // 002E4565 ret
}

// G_DObjTryGetTagMatrix (002E6420): (entity in EDI, tag name hash in ESI; out on the stack): the tag's world
// matrix when the DObj has it.
void G_DObjTryGetTagMatrix(X86Context& c) {
    c.eax = R32(c.edi + 0x22Cu);  // 002E6420 mov eax, [edi+0x22C]
    if (c.eax != 0) {  // 002E6428 jz 0x002E6433
        CallAt(c, 0x0023AEA0, 0x002E642F);  // 002E642A call 0x0023AEA0
        if (int32_t(c.eax) >= 0) goto loc_002E6436;  // 002E6431 jnl 0x002E6436
    }
    c.eax = 0u;  // 002E6433 xor eax, eax
    return Ret(c);  // 002E6435 ret
loc_002E6436:
    c.ecx = R32(c.esp + 0x4u);  // 002E6436 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 002E643A push ecx
    Push(c, c.eax);  // 002E643B push eax
    Push(c, c.edi);  // 002E643C push edi
    CallAt(c, 0x002E3780, 0x002E6442);  // 002E643D call 0x002E3780
    c.esp = c.esp + 0xCu;  // 002E6442 add esp, 0x0C
    c.eax = 0x1u;  // 002E6445 mov eax, 0x01
    return Ret(c);  // 002E644A ret
}

// G_SetBoneRotationByTag2 (002E6450): when the entity (edi) has a model and the tag eax exists, its rotation set
// (G_DObjSetBoneRotation) from two arguments; 1, else 0 (in: EDI)
void G_SetBoneRotationByTag2(X86Context& c) {
    c.eax = R32(c.edi + 0x22Cu);  // 002E6450 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_002E6482;  // 002E6458 jz 0x002E6482
    CallAt(c, 0x0023AEA0, 0x002E645F);  // 002E645A call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_002E6482;  // 002E6461 jl 0x002E6482
    c.ecx = R32(c.esp + 0xCu);  // 002E6463 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 002E6467 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 002E646B push ecx
    Push(c, c.eax);  // 002E646C push eax
    c.eax = R32(c.esp + 0xCu);  // 002E646D mov eax, [esp+0x0C]
    Push(c, c.edx);  // 002E6471 push edx
    Push(c, c.eax);  // 002E6472 push eax
    Push(c, c.edi);  // 002E6473 push edi
    CallAt(c, 0x002DE420, 0x002E6479);  // 002E6474 call 0x002DE420
    c.esp = c.esp + 0x14u;  // 002E6479 add esp, 0x14
    c.eax = 0x1u;  // 002E647C mov eax, 0x01
    return Ret(c);  // 002E6481 ret
loc_002E6482:
    c.eax = 0u;  // 002E6482 xor eax, eax
    return Ret(c);  // 002E6484 ret
}

// G_GeneralLink (002E6490): an entity linked into the world by its bounds (in: EAX)
void G_GeneralLink(X86Context& c) {
    c.esp = c.esp - 0x6Cu;  // 002E6490 sub esp, 0x6C
    Push(c, c.edi);  // 002E6493 push edi
    c.edi = c.eax;  // 002E6494 mov edi, eax
    c.eax = c.esp + 0x40u;  // 002E6496 lea eax, [esp+0x40]
    Push(c, c.eax);  // 002E649A push eax
    c.eax = c.edi;  // 002E649B mov eax, edi
    CallAt(c, 0x002DF3E0, 0x002E64A2);  // 002E649D call 0x002DF3E0
    c.eax = R32(c.edi + 0x3CCu);  // 002E64A2 mov eax, [edi+0x3CC]
    c.eax = c.eax + 0x10u;  // 002E64A8 add eax, 0x10
    Push(c, c.eax);  // 002E64AB push eax
    c.edx = c.esp + 0x18u;  // 002E64AC lea edx, [esp+0x18]
    c.eax = c.esp + 0x48u;  // 002E64B0 lea eax, [esp+0x48]
    CallAt(c, 0x002954A0, 0x002E64B9);  // 002E64B4 call 0x002954A0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002E64B9 movss xmm0, dword ptr [esp+0x3C]
    W32(c.edi + 0x140u, c.xmm[0].u[0]);  // 002E64BF movss [edi+0x140], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002E64C7 movss xmm0, dword ptr [esp+0x40]
    W32(c.edi + 0x144u, c.xmm[0].u[0]);  // 002E64CD movss [edi+0x144], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 002E64D5 movss xmm0, dword ptr [esp+0x44]
    W32(c.edi + 0x148u, c.xmm[0].u[0]);  // 002E64DB movss [edi+0x148], xmm0
    LoadSS(c, 0, R32(c.edi + 0x150u));  // 002E64E3 movss xmm0, dword ptr [edi+0x150]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E64EB movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x154u));  // 002E64F1 movss xmm0, dword ptr [edi+0x154]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E64F9 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x158u));  // 002E64FF movss xmm0, dword ptr [edi+0x158]
    c.esp = c.esp + 0x8u;  // 002E6507 add esp, 0x08
    c.eax = c.esp + 0x4u;  // 002E650A lea eax, [esp+0x04]
    c.ecx = c.edx;  // 002E650E mov ecx, edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E6510 movss [esp+0x0C], xmm0
    CallAt(c, 0x002A27F0, 0x002E651B);  // 002E6516 call 0x002A27F0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002E651B movss xmm0, dword ptr [esp+0x04]
    W32(c.edi + 0x150u, c.xmm[0].u[0]);  // 002E6521 movss [edi+0x150], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002E6529 movss xmm0, dword ptr [esp+0x08]
    W32(c.edi + 0x154u, c.xmm[0].u[0]);  // 002E652F movss [edi+0x154], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002E6537 movss xmm0, dword ptr [esp+0x0C]
    W32(c.edi + 0x158u, c.xmm[0].u[0]);  // 002E653D movss [edi+0x158], xmm0
    c.ecx = R32(c.edi + 0x140u);  // 002E6545 mov ecx, [edi+0x140]
    c.xmm[0] = X86Xmm{};  // 002E654B xorps xmm0, xmm0
    W32(c.edi + 0x20u, c.ecx);  // 002E654E mov [edi+0x20], ecx
    c.edx = R32(c.edi + 0x144u);  // 002E6551 mov edx, [edi+0x144]
    W32(c.edi + 0x24u, c.edx);  // 002E6557 mov [edi+0x24], edx
    c.eax = R32(c.edi + 0x148u);  // 002E655A mov eax, [edi+0x148]
    W32(c.edi + 0x28u, c.eax);  // 002E6560 mov [edi+0x28], eax
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 002E6563 movss [edi+0x34], xmm0
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 002E6568 movss [edi+0x30], xmm0
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 002E656D movss [edi+0x2C], xmm0
    c.eax = 0u;  // 002E6572 xor eax, eax
    W32(c.edi + 0x14u, c.eax);  // 002E6574 mov [edi+0x14], eax
    W32(c.edi + 0x18u, c.eax);  // 002E6577 mov [edi+0x18], eax
    W32(c.edi + 0x1Cu, c.eax);  // 002E657A mov [edi+0x1C], eax
    c.ecx = R32(c.edi + 0x140u);  // 002E657D mov ecx, [edi+0x140]
    W32(c.edi + 0x140u, c.ecx);  // 002E6583 mov [edi+0x140], ecx
    c.edx = R32(c.edi + 0x144u);  // 002E6589 mov edx, [edi+0x144]
    W32(c.edi + 0x144u, c.edx);  // 002E658F mov [edi+0x144], edx
    c.ecx = R32(c.edi + 0x148u);  // 002E6595 mov ecx, [edi+0x148]
    W32(c.edi + 0x148u, c.ecx);  // 002E659B mov [edi+0x148], ecx
    c.edx = R32(c.edi + 0x150u);  // 002E65A1 mov edx, [edi+0x150]
    W32(c.edi + 0x44u, c.edx);  // 002E65A7 mov [edi+0x44], edx
    c.ecx = R32(c.edi + 0x154u);  // 002E65AA mov ecx, [edi+0x154]
    W32(c.edi + 0x48u, c.ecx);  // 002E65B0 mov [edi+0x48], ecx
    c.edx = R32(c.edi + 0x158u);  // 002E65B3 mov edx, [edi+0x158]
    W32(c.edi + 0x50u, c.xmm[0].u[0]);  // 002E65B9 movss [edi+0x50], xmm0
    W32(c.edi + 0x4Cu, c.edx);  // 002E65BE mov [edi+0x4C], edx
    W32(c.edi + 0x38u, c.eax);  // 002E65C1 mov [edi+0x38], eax
    W32(c.edi + 0x3Cu, c.eax);  // 002E65C4 mov [edi+0x3C], eax
    W32(c.edi + 0x40u, c.eax);  // 002E65C7 mov [edi+0x40], eax
    W32(c.edi + 0x58u, c.xmm[0].u[0]);  // 002E65CA movss [edi+0x58], xmm0
    W32(c.edi + 0x54u, c.xmm[0].u[0]);  // 002E65CF movss [edi+0x54], xmm0
    c.eax = R32(c.edi + 0x150u);  // 002E65D4 mov eax, [edi+0x150]
    W32(c.edi + 0x150u, c.eax);  // 002E65DA mov [edi+0x150], eax
    c.ecx = R32(c.edi + 0x154u);  // 002E65E0 mov ecx, [edi+0x154]
    W32(c.edi + 0x154u, c.ecx);  // 002E65E6 mov [edi+0x154], ecx
    c.edx = R32(c.edi + 0x158u);  // 002E65EC mov edx, [edi+0x158]
    W32(c.edi + 0x158u, c.edx);  // 002E65F2 mov [edi+0x158], edx
    c.eax = R32(c.edi + 0x140u);  // 002E65F8 mov eax, [edi+0x140]
    W32(c.edi + 0x2Cu, c.eax);  // 002E65FE mov [edi+0x2C], eax
    c.ecx = R32(c.edi + 0x144u);  // 002E6601 mov ecx, [edi+0x144]
    W32(c.edi + 0x30u, c.ecx);  // 002E6607 mov [edi+0x30], ecx
    c.edx = R32(c.edi + 0x148u);  // 002E660A mov edx, [edi+0x148]
    W32(c.edi + 0x34u, c.edx);  // 002E6610 mov [edi+0x34], edx
    c.eax = R32(c.edi + 0x150u);  // 002E6613 mov eax, [edi+0x150]
    W32(c.edi + 0x50u, c.eax);  // 002E6619 mov [edi+0x50], eax
    c.ecx = R32(c.edi + 0x154u);  // 002E661C mov ecx, [edi+0x154]
    W32(c.edi + 0x54u, c.ecx);  // 002E6622 mov [edi+0x54], ecx
    c.edx = R32(c.edi + 0x158u);  // 002E6625 mov edx, [edi+0x158]
    c.eax = 0x1u;  // 002E662B mov eax, 0x01
    W32(c.edi + 0x58u, c.edx);  // 002E6630 mov [edi+0x58], edx
    W32(c.edi + 0x14u, c.eax);  // 002E6633 mov [edi+0x14], eax
    W32(c.edi + 0x38u, c.eax);  // 002E6636 mov [edi+0x38], eax
    CallAt(c, 0x002D7FE0, 0x002E663E);  // 002E6639 call 0x002D7FE0
    c.edi = Pop(c);  // 002E663E pop edi
    c.esp = c.esp + 0x6Cu;  // 002E663F add esp, 0x6C
    return Ret(c);  // 002E6642 ret
}

// G_FreeEntityDObj (002E8B40): DObj_Free of the entity's DObj; with free_model (low byte) also the ragdoll, the
// model memory (G_FreeXModel) and the entity-list slot.
void G_FreeEntityDObj(X86Context& c) {
    Push(c, c.ebp);  // 002E8B40 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002E8B41 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 002E8B45 push edi
    c.edi = R32(c.ebp + 0x22Cu);  // 002E8B46 mov edi, [ebp+0x22C]
    if (c.edi == 0) goto loc_002E8BA7;  // 002E8B4E jz 0x002E8BA7
    Push(c, 0x0u);  // 002E8B50 push 0x00
    CallAt(c, 0x00240CE0, 0x002E8B57);  // 002E8B52 call 0x00240CE0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 002E8B57 mov al, byte ptr [esp+0x14]
    c.esp = c.esp + 0x4u;  // 002E8B5B add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_002E8BA7;  // 002E8B60 jz 0x002E8BA7
    Push(c, c.esi);  // 002E8B62 push esi
    c.esi = R32(c.ebp + 0x238u);  // 002E8B63 mov esi, [ebp+0x238]
    if (c.esi != 0) {  // 002E8B6B jz 0x002E8B7C
        CallAt(c, 0x002348E0, 0x002E8B72);  // 002E8B6D call 0x002348E0
        W32(c.ebp + 0x238u, 0x0u);  // 002E8B72 mov dword ptr [ebp+0x238], 0x00
    }
    c.edi = R32(c.ebp + 0x22Cu);  // 002E8B7C mov edi, [ebp+0x22C]
    c.esi = R32(c.ebp + 0x220u);  // 002E8B82 mov esi, [ebp+0x220]
    CallAt(c, 0x000231B0, 0x002E8B8D);  // 002E8B88 call 0x000231B0
    W32(c.ebp + 0x22Cu, 0x0u);  // 002E8B8D mov dword ptr [ebp+0x22C], 0x00
    c.ebp = R32(c.ebp + 0x224u);  // 002E8B97 mov ebp, [ebp+0x224]
    Push(c, c.ebp);  // 002E8B9D push ebp
    CallAt(c, 0x0024CAB0, 0x002E8BA3);  // 002E8B9E call 0x0024CAB0
    c.esp = c.esp + 0x4u;  // 002E8BA3 add esp, 0x04
    c.esi = Pop(c);  // 002E8BA6 pop esi
loc_002E8BA7:
    c.edi = Pop(c);  // 002E8BA7 pop edi
    c.ebp = Pop(c);  // 002E8BA8 pop ebp
    return Ret(c, 0x8);  // 002E8BA9 ret 0x08
}

// G_EntDetachAll (002E91F0): every model attached to an entity detached
void G_EntDetachAll(X86Context& c) {
    Push(c, c.ebp);  // 002E91F0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002E91F1 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 002E91F5 push esi
    Push(c, c.edi);  // 002E91F6 push edi
    c.esi = c.ebp + 0x3DCu;  // 002E91F7 lea esi, [ebp+0x3DC]
    c.edi = 0x7u;  // 002E91FD mov edi, 0x07
loc_002E9202:
    c.ecx = c.esi;  // 002E9202 mov ecx, esi
    W32(c.esi - 0x4u, 0x0u);  // 002E9204 mov dword ptr [esi-0x04], 0x00
    CallAt(c, 0x0011D660, 0x002E9210);  // 002E920B call 0x0011D660
    c.esi = c.esi + 0x8u;  // 002E9210 add esi, 0x08
    c.edi = c.edi - 1u;  // 002E9213 dec edi
    if (c.edi != 0) goto loc_002E9202;  // 002E9214 jnz 0x002E9202
    Push(c, c.ebp);  // 002E9216 push ebp
    W8(c.ebp + 0x299u, uint8_t(0x0u));  // 002E9217 mov byte ptr [ebp+0x299], 0x00
    CallAt(c, 0x002E8BE0, 0x002E9223);  // 002E921E call 0x002E8BE0
    c.esp = c.esp + 0x4u;  // 002E9223 add esp, 0x04
    c.edi = Pop(c);  // 002E9226 pop edi
    c.esi = Pop(c);  // 002E9227 pop esi
    c.ebp = Pop(c);  // 002E9228 pop ebp
    return Ret(c);  // 002E9229 ret
}

// G_EntAttach (002E9230): a model attached to an entity at a tag
void G_EntAttach(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 002E9230 mov eax, [esp+0x0C]
    ua = c.eax;
    Push(c, c.ebx);  // 002E9236 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002E9237 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 002E923B push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002E923C mov ebp, [esp+0x0C]
    if (ua == 0) goto loc_002E9364;  // 002E9240 jz 0x002E9364
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002E9364;  // 002E9249 jz 0x002E9364
    Push(c, 0x7u);  // 002E924F push 0x07
    Push(c, 0x832870u);  // 002E9251 push 0x832870
    Push(c, c.ebx);  // 002E9256 push ebx
    CallAt(c, 0x001F1486, 0x002E925C);  // 002E9257 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002E925C add esp, 0x0C
    if (c.eax == 0) {  // 002E9261 jnz 0x002E9266
        c.ebx = c.ebx + 0x7u;  // 002E9263 add ebx, 0x07
    }
    Push(c, c.esi);  // 002E9266 push esi
    Push(c, c.edi);  // 002E9267 push edi
    c.esi = 0u;  // 002E9268 xor esi, esi
    c.edi = c.ebp + 0x3DCu;  // 002E926A lea edi, [ebp+0x3DC]
loc_002E9270:
    c.eax = R32(c.edi);  // 002E9270 mov eax, [edi]
    if (c.eax == 0) goto loc_002E92AD;  // 002E9274 jz 0x002E92AD
    c.eax = c.eax + 0x6u;  // 002E9276 add eax, 0x06
    if (c.eax == 0) goto loc_002E92AD;  // 002E9279 jz 0x002E92AD
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002E92AD;  // 002E927E jz 0x002E92AD
    c.ecx = R32(c.edi - 0x4u);  // 002E9280 mov ecx, [edi-0x04]
    if (c.ecx == 0) goto loc_002E92AD;  // 002E9285 jz 0x002E92AD
    c.ecx = R32(c.esp + 0x1Cu);  // 002E9287 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 002E928B push ecx
    Push(c, c.eax);  // 002E928C push eax
    CallAt(c, 0x001F1443, 0x002E9292);  // 002E928D call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002E9292 add esp, 0x08
    if (c.eax != 0) goto loc_002E92AD;  // 002E9297 jnz 0x002E92AD
    c.eax = R32(c.edi - 0x4u);  // 002E9299 mov eax, [edi-0x04]
    c.edx = R32(c.eax + 0x48u);  // 002E929C mov edx, [eax+0x48]
    Push(c, c.ebx);  // 002E929F push ebx
    Push(c, c.edx);  // 002E92A0 push edx
    CallAt(c, 0x001F1443, 0x002E92A6);  // 002E92A1 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002E92A6 add esp, 0x08
    if (c.eax == 0) goto loc_002E92BD;  // 002E92AB jz 0x002E92BD
loc_002E92AD:
    c.esi = c.esi + 1u;  // 002E92AD inc esi
    c.edi = c.edi + 0x8u;  // 002E92AE add edi, 0x08
    if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002E9270;  // 002E92B4 jl 0x002E9270
    c.edi = Pop(c);  // 002E92B6 pop edi
    c.esi = Pop(c);  // 002E92B7 pop esi
    c.ebp = Pop(c);  // 002E92B8 pop ebp
    c.eax = 0u;  // 002E92B9 xor eax, eax
    c.ebx = Pop(c);  // 002E92BB pop ebx
    return Ret(c);  // 002E92BC ret
loc_002E92BD:
    c.edi = c.ebp + c.esi * 8 + 0x3D8u;  // 002E92BD lea edi, [ebp+esi*8+0x3D8]
    c.ecx = c.ebp + c.esi * 8 + 0x3DCu;  // 002E92C4 lea ecx, [ebp+esi*8+0x3DC]
    W32(c.edi, 0x0u);  // 002E92CB mov dword ptr [edi], 0x00
    CallAt(c, 0x0011D660, 0x002E92D6);  // 002E92D1 call 0x0011D660
    if (int32_t(c.esi) >= int32_t(0x6u)) goto loc_002E9324;  // 002E92D9 jnl 0x002E9324
    c.ebx = c.esi + 0x1u;  // 002E92DB lea ebx, [esi+0x01]
    // 002E92DE mov edi, edi (filler)
loc_002E92E0:
    c.eax = R32(c.edi + 0x8u);  // 002E92E0 mov eax, [edi+0x08]
    c.ecx = c.edi + 0xCu;  // 002E92E3 lea ecx, [edi+0x0C]
    Push(c, c.ecx);  // 002E92E6 push ecx
    c.ecx = c.edi + 0x4u;  // 002E92E7 lea ecx, [edi+0x04]
    W32(c.edi, c.eax);  // 002E92EA mov [edi], eax
    CallAt(c, 0x0011D600, 0x002E92F1);  // 002E92EC call 0x0011D600
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x299u)));  // 002E92F1 mov al, byte ptr [ebp+0x299]
    c.ecx = c.ebx;  // 002E92F7 mov ecx, ebx
    c.edx = 0x1u;  // 002E92F9 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002E92FE shl edx, cl
    c.ecx = c.esi;  // 002E9300 mov ecx, esi
    ua = (c.eax & 0xFF); ub = (c.edx & 0xFF);
    SetLow8(c.edx, 0x1u);  // 002E9304 mov dl, 0x01
    if ((ua & ub) != 0) {  // 002E9306 jz 0x002E930E
        SetLow8(c.edx, (c.edx & 0xFF) << (c.ecx & 31));  // 002E9308 shl dl, cl
        SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));  // 002E930A or dl, al
        goto loc_002E9314;  // 002E930C jmp 0x002E9314
    }
    SetLow8(c.edx, (c.edx & 0xFF) << (c.ecx & 31));  // 002E930E shl dl, cl
    SetLow8(c.edx, ~(c.edx & 0xFF));  // 002E9310 not dl
    SetLow8(c.edx, (c.edx & 0xFF) & (c.eax & 0xFF));  // 002E9312 and dl, al
loc_002E9314:
    c.esi = c.esi + 1u;  // 002E9314 inc esi
    c.edi = c.edi + 0x8u;  // 002E9315 add edi, 0x08
    c.ebx = c.ebx + 1u;  // 002E9318 inc ebx
    ua = c.ebx; ub = 0x7u;
    W8(c.ebp + 0x299u, uint8_t((c.edx & 0xFF)));  // 002E931C mov byte ptr [ebp+0x299], dl
    if (int32_t(ua) < int32_t(ub)) goto loc_002E92E0;  // 002E9322 jl 0x002E92E0
loc_002E9324:
    c.ecx = c.ebp + c.esi * 8 + 0x3DCu;  // 002E9324 lea ecx, [ebp+esi*8+0x3DC]
    W32(c.ebp + c.esi * 8 + 0x3D8u, 0x0u);  // 002E932B mov dword ptr [ebp+esi*8+0x3D8], 0x00
    CallAt(c, 0x0011D660, 0x002E933B);  // 002E9336 call 0x0011D660
    SetLow8(c.edx, uint32_t(R8(c.ebp + 0x299u)));  // 002E933B mov dl, byte ptr [ebp+0x299]
    SetLow8(c.eax, 0x1u);  // 002E9341 mov al, 0x01
    c.ecx = c.esi;  // 002E9343 mov ecx, esi
    SetLow8(c.eax, (c.eax & 0xFF) << (c.ecx & 31));  // 002E9345 shl al, cl
    Push(c, c.ebp);  // 002E9347 push ebp
    SetLow8(c.eax, ~(c.eax & 0xFF));  // 002E9348 not al
    SetLow8(c.edx, (c.edx & 0xFF) & (c.eax & 0xFF));  // 002E934A and dl, al
    W8(c.ebp + 0x299u, uint8_t((c.edx & 0xFF)));  // 002E934C mov byte ptr [ebp+0x299], dl
    CallAt(c, 0x002E8BE0, 0x002E9357);  // 002E9352 call 0x002E8BE0
    c.esp = c.esp + 0x4u;  // 002E9357 add esp, 0x04
    c.edi = Pop(c);  // 002E935A pop edi
    c.esi = Pop(c);  // 002E935B pop esi
    c.ebp = Pop(c);  // 002E935C pop ebp
    c.eax = 0x1u;  // 002E935D mov eax, 0x01
    c.ebx = Pop(c);  // 002E9362 pop ebx
    return Ret(c);  // 002E9363 ret
loc_002E9364:
    c.ebp = Pop(c);  // 002E9364 pop ebp
    c.eax = 0u;  // 002E9365 xor eax, eax
    c.ebx = Pop(c);  // 002E9367 pop ebx
    return Ret(c);  // 002E9368 ret
}

// G_EntDetach (002E9370): a model detached from an entity by name and tag (in: ECX, EDI)
void G_EntDetach(X86Context& c) {
    c.esp = c.esp - 0x24u;  // 002E9370 sub esp, 0x24
    if (c.ecx != 0xFFFFFFFFu) goto loc_002E938B;  // 002E9376 jnz 0x002E938B
    c.ecx = R32(c.edi + 0x220u);  // 002E9378 mov ecx, [edi+0x220]
    if (c.ecx != 0xFFFFFFFFu) goto loc_002E938B;  // 002E9381 jnz 0x002E938B
    c.eax = R32(0x95F638u);  // 002E9383 mov eax, [0x0095F638]
    c.ecx = R32(c.eax + 0x34u);  // 002E9388 mov ecx, [eax+0x34]
loc_002E938B:
    Push(c, c.esi);  // 002E938B push esi
    c.esi = 0u;  // 002E938C xor esi, esi
    c.eax = c.edi + 0x3D8u;  // 002E938E lea eax, [edi+0x3D8]
loc_002E9394:
    if (R32(c.eax) != 0x0u) {  // 002E9397 jz 0x002E93A9
        c.esi = c.esi + 1u;  // 002E9399 inc esi
        c.eax = c.eax + 0x8u;  // 002E939A add eax, 0x08
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002E9394;  // 002E93A0 jl 0x002E9394
        c.eax = 0u;  // 002E93A2 xor eax, eax
        c.esi = Pop(c);  // 002E93A4 pop esi
        c.esp = c.esp + 0x24u;  // 002E93A5 add esp, 0x24
        return Ret(c);  // 002E93A8 ret
    }
    c.edx = R32(0x95F6ACu);  // 002E93A9 mov edx, [0x0095F6AC]
    c.eax = R32(c.esp + 0x2Cu);  // 002E93AF mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 002E93B3 push ecx
    c.ecx = c.esp + 0x8u;  // 002E93B4 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002E93B8 push ecx
    Push(c, c.edx);  // 002E93B9 push edx
    CallAt(c, 0x00241F40, 0x002E93BF);  // 002E93BA call 0x00241F40
    c.ecx = R32(c.esp + 0x30u);  // 002E93BF mov ecx, [esp+0x30]
    c.eax = R32(c.esp + 0x4u);  // 002E93C3 mov eax, [esp+0x04]
    Push(c, c.ecx);  // 002E93C7 push ecx
    Push(c, 0x1Fu);  // 002E93C8 push 0x1F
    c.edx = c.esp + 0xCu;  // 002E93CA lea edx, [esp+0x0C]
    W32(c.edi + c.esi * 8 + 0x3D8u, c.eax);  // 002E93CE mov [edi+esi*8+0x3D8], eax
    Push(c, c.edx);  // 002E93D5 push edx
    c.eax = c.esp + 0x14u;  // 002E93D6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 002E93DA push eax
    CallAt(c, 0x000442E0, 0x002E93E0);  // 002E93DB call 0x000442E0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x14u)));  // 002E93E0 mov cl, byte ptr [esp+0x14]
    c.edx = c.esp + 0x18u;  // 002E93E4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002E93E8 push edx
    W8(c.esp + 0x3Bu, uint8_t((c.ecx & 0xFF)));  // 002E93E9 mov byte ptr [esp+0x3B], cl
    CallAt(c, 0x001FA3B2, 0x002E93F2);  // 002E93ED call 0x001FA3B2
    c.esp = c.esp + 0x14u;  // 002E93F2 add esp, 0x14
    c.eax = c.esp + 0x8u;  // 002E93F5 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002E93F9 push eax
    c.ecx = c.edi + c.esi * 8 + 0x3DCu;  // 002E93FA lea ecx, [edi+esi*8+0x3DC]
    CallAt(c, 0x0011DD20, 0x002E9406);  // 002E9401 call 0x0011DD20
    c.eax = R32(c.esp + 0x34u);  // 002E9406 mov eax, [esp+0x34]
    if (c.eax != 0) {  // 002E940C jz 0x002E9422
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x299u)));  // 002E940E mov al, byte ptr [edi+0x299]
        SetLow8(c.edx, 0x1u);  // 002E9414 mov dl, 0x01
        c.ecx = c.esi;  // 002E9416 mov ecx, esi
        SetLow8(c.edx, (c.edx & 0xFF) << (c.ecx & 31));  // 002E9418 shl dl, cl
        SetLow8(c.eax, (c.eax & 0xFF) | (c.edx & 0xFF));  // 002E941A or al, dl
        W8(c.edi + 0x299u, uint8_t((c.eax & 0xFF)));  // 002E941C mov byte ptr [edi+0x299], al
    }
    Push(c, c.edi);  // 002E9422 push edi
    CallAt(c, 0x002E8BE0, 0x002E9428);  // 002E9423 call 0x002E8BE0
    c.esp = c.esp + 0x4u;  // 002E9428 add esp, 0x04
    c.eax = 0x1u;  // 002E942B mov eax, 0x01
    c.esi = Pop(c);  // 002E9430 pop esi
    c.esp = c.esp + 0x24u;  // 002E9431 add esp, 0x24
    return Ret(c);  // 002E9434 ret
}

// Ent_IsAiActive (002F9D30)
// Ent_IsAiActive (handle): al the actor AI's (+0x24c) byte +1 being set; 0 with a warning (the entity's +0x25c name)
// when the entity has no AI, 0 for a handle without an entity
void Ent_IsAiActive(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9D30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9D34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9D36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9D84;  // 002F9D40 jnl 0x002F9D84
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9D42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9D49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9D84;  // 002F9D4E jnz 0x002F9D84
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9D50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9D84;  // 002F9D59 jz 0x002F9D84
    c.ecx = R32(c.eax + 0x24Cu);  // 002F9D5B mov ecx, [eax+0x24C]
    if (c.ecx != 0) goto loc_002F9D87;  // 002F9D63 jnz 0x002F9D87
    c.eax = R32(c.eax + 0x25Cu);  // 002F9D65 mov eax, [eax+0x25C]
    if (c.eax != 0) {  // 002F9D6D jz 0x002F9D74
        c.eax = c.eax + 0x6u;  // 002F9D6F add eax, 0x06
        goto loc_002F9D76;  // 002F9D72 jmp 0x002F9D76
    }
    c.eax = 0u;  // 002F9D74 xor eax, eax
loc_002F9D76:
    Push(c, c.eax);  // 002F9D76 push eax
    Push(c, 0x832094u);  // 002F9D77 push 0x832094
    CallAt(c, 0x002A93D0, 0x002F9D81);  // 002F9D7C call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F9D81 add esp, 0x08
loc_002F9D84:
    SetLow8(c.eax, 0u);  // 002F9D84 xor al, al
    return Ret(c);  // 002F9D86 ret
loc_002F9D87:
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1u)));  // 002F9D87 mov al, byte ptr [ecx+0x01]
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 002F9D8C setnz al
    return Ret(c);  // 002F9D8F ret
}

// Ent_ClearAiFlag10 (002FA1E0)
// Ent_ClearAiFlag10 (handle): bit 0x10 of the actor AI's (+0x24c) byte +3 cleared; a warning (the entity's +0x25c
// name) when the entity has no AI
void Ent_ClearAiFlag10(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA1E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA1E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA1E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA24C;  // 002FA1F0 jnl 0x002FA24C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA1F2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA1F9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA24C;  // 002FA1FE jnz 0x002FA24C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA200 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA24C;  // 002FA209 jz 0x002FA24C
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA20B mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA213 jnz 0x002FA242
        c.eax = R32(c.eax + 0x25Cu);  // 002FA215 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA21D jz 0x002FA231
            c.eax = c.eax + 0x6u;  // 002FA21F add eax, 0x06
            Push(c, c.eax);  // 002FA222 push eax
            Push(c, 0x832094u);  // 002FA223 push 0x832094
            CallAt(c, 0x002A93D0, 0x002FA22D);  // 002FA228 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FA22D add esp, 0x08
            return Ret(c);  // 002FA230 ret
        }
        c.eax = 0u;  // 002FA231 xor eax, eax
        Push(c, c.eax);  // 002FA233 push eax
        Push(c, 0x832094u);  // 002FA234 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA23E);  // 002FA239 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA23E add esp, 0x08
        return Ret(c);  // 002FA241 ret
    }
    c.eax = R32(c.eax + 0x24Cu);  // 002FA242 mov eax, [eax+0x24C]
    W8(c.eax + 0x3u, uint8_t(uint32_t(R8(c.eax + 0x3u)) & 0xEFu));  // 002FA248 and byte ptr [eax+0x03], 0xEF
loc_002FA24C:
    return Ret(c);  // 002FA24C ret
}

// Ent_IsActor (002FADB0)
// Ent_IsActor (handle): 1 when the handle's entity has an actor (+0x240), else 0
void Ent_IsActor(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FADB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FADB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FADB6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FADEB;  // 002FADC0 jnl 0x002FADEB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FADC2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FADC9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FADEB;  // 002FADCE jnz 0x002FADEB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FADD0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FADEB;  // 002FADD9 jz 0x002FADEB
    c.ecx = R32(c.eax + 0x240u);  // 002FADDB mov ecx, [eax+0x240]
    if (c.ecx == 0) goto loc_002FADEB;  // 002FADE3 jz 0x002FADEB
    c.eax = 0x1u;  // 002FADE5 mov eax, 0x01
    return Ret(c);  // 002FADEA ret
loc_002FADEB:
    c.eax = 0u;  // 002FADEB xor eax, eax
    return Ret(c);  // 002FADED ret
}

// G_SetEntityHashedName (002FB020)
// G_SetEntityHashedName (entity, unused, name string): the entity's name string (+0x284) assigned and its case-folded
// hash kept (+0x288)
void G_SetEntityHashedName(X86Context& c) {
    Push(c, c.esi);  // 002FB020 push esi
    c.esi = R32(c.esp + 0x10u);  // 002FB021 mov esi, [esp+0x10]
    Push(c, c.edi);  // 002FB025 push edi
    c.edi = R32(c.esp + 0xCu);  // 002FB026 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 002FB02A push esi
    c.ecx = c.edi + 0x284u;  // 002FB02B lea ecx, [edi+0x284]
    CallAt(c, 0x0011D600, 0x002FB036);  // 002FB031 call 0x0011D600
    c.eax = R32(c.esi);  // 002FB036 mov eax, [esi]
    if (c.eax != 0) {  // 002FB03A jz 0x002FB04D
        c.edx = c.eax + 0x6u;  // 002FB03C lea edx, [eax+0x06]
        CallAt(c, 0x00292FE0, 0x002FB044);  // 002FB03F call 0x00292FE0
        W32(c.edi + 0x288u, c.eax);  // 002FB044 mov [edi+0x288], eax
        c.edi = Pop(c);  // 002FB04A pop edi
        c.esi = Pop(c);  // 002FB04B pop esi
        return Ret(c);  // 002FB04C ret
    }
    c.edx = 0u;  // 002FB04D xor edx, edx
    CallAt(c, 0x00292FE0, 0x002FB054);  // 002FB04F call 0x00292FE0
    W32(c.edi + 0x288u, c.eax);  // 002FB054 mov [edi+0x288], eax
    c.edi = Pop(c);  // 002FB05A pop edi
    c.esi = Pop(c);  // 002FB05B pop esi
    return Ret(c);  // 002FB05C ret
}

// G_EntityGetScriptObject (002FB230)
// G_EntityGetScriptObject (handle): the entity's object at +0x428, made on first use by the game import's +0x804
// (with two zeros) when there is one; 0 for a stale handle
void G_EntityGetScriptObject(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FB230 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FB234 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FB236 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FB240 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FB28C;  // 002FB241 jnl 0x002FB28C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FB243 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FB24A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FB28C;  // 002FB24F jnz 0x002FB28C
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FB251 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FB28C;  // 002FB25A jz 0x002FB28C
    c.eax = R32(c.esi + 0x428u);  // 002FB25C mov eax, [esi+0x428]
    if (c.eax != 0) goto loc_002FB284;  // 002FB264 jnz 0x002FB284
    c.eax = R32(0x95F49Cu);  // 002FB266 mov eax, [0x0095F49C]
    c.eax = R32(c.eax + 0x804u);  // 002FB26B mov eax, [eax+0x804]
    if (c.eax == 0) goto loc_002FB284;  // 002FB273 jz 0x002FB284
    Push(c, 0x0u);  // 002FB275 push 0x00
    Push(c, 0x0u);  // 002FB277 push 0x00
    CallAt(c, c.eax, 0x002FB27B);  // 002FB279 call eax
    c.esp = c.esp + 0x8u;  // 002FB27B add esp, 0x08
    W32(c.esi + 0x428u, c.eax);  // 002FB27E mov [esi+0x428], eax
loc_002FB284:
    c.eax = R32(c.esi + 0x428u);  // 002FB284 mov eax, [esi+0x428]
    c.esi = Pop(c);  // 002FB28A pop esi
    return Ret(c);  // 002FB28B ret
loc_002FB28C:
    c.eax = 0u;  // 002FB28C xor eax, eax
    c.esi = Pop(c);  // 002FB28E pop esi
    return Ret(c);  // 002FB28F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00247F70) { decomp::exact::VehNode_FillUnsetValue08(ctx); }
DECOMP_FUNC(00248270) { decomp::exact::hurt_use(ctx); }
DECOMP_FUNC(002488D0) { decomp::exact::Use_trigger_use(ctx); }
DECOMP_FUNC(002489F0) { decomp::exact::SP_sound_blend(ctx); }
DECOMP_FUNC(0028C380) { decomp::exact::MemContext_FindOwner(ctx); }
DECOMP_FUNC(002AFC00) { decomp::exact::Ent_HasBlockingPart(ctx); }
DECOMP_FUNC(000142A0) { decomp::exact::XModel_GetLodParts_000142A0(ctx); }
DECOMP_FUNC(000231B0) { decomp::exact::AnimObject_Release(ctx); }
DECOMP_FUNC(00044500) { decomp::exact::Path_BaseName(ctx); }
DECOMP_FUNC(00247BC0) { decomp::exact::G_ClearSpawnRecord(ctx); }
DECOMP_FUNC(00247C00) { decomp::exact::G_FreeEntityStrings(ctx); }
DECOMP_FUNC(00247DE0) { decomp::exact::G_EntityLerpField0C(ctx); }
DECOMP_FUNC(00247E20) { decomp::exact::G_EntityLerpField08(ctx); }
DECOMP_FUNC(00247E60) { decomp::exact::VehNode_FillUnsetValue0c(ctx); }
DECOMP_FUNC(00248080) { decomp::exact::SpawnVars_Copy(ctx); }
DECOMP_FUNC(00248130) { decomp::exact::G_ResetMover(ctx); }
DECOMP_FUNC(002481C0) { decomp::exact::G_EmptyUnused_2481C0(ctx); }
DECOMP_FUNC(002482E0) { decomp::exact::multi_wait(ctx); }
DECOMP_FUNC(002482F0) { decomp::exact::G_TriggerContentsFromSpawnflags(ctx); }
DECOMP_FUNC(00248350) { decomp::exact::Zlib_Uncompress(ctx); }
DECOMP_FUNC(00248370) { decomp::exact::Zlib_Compress(ctx); }
DECOMP_FUNC(00248390) { decomp::exact::FloatBits(ctx); }
DECOMP_FUNC(00248410) { decomp::exact::G_EmptyStub_248410(ctx); }
DECOMP_FUNC(00248420) { decomp::exact::G_EmptyUnused_248420(ctx); }
DECOMP_FUNC(00248430) { decomp::exact::G_EmptyUnused_248430(ctx); }
DECOMP_FUNC(00248440) { decomp::exact::G_EmptyUnused_248440(ctx); }
DECOMP_FUNC(002485F0) { decomp::exact::SP_script_vehicle_collmap(ctx); }
DECOMP_FUNC(002486B0) { decomp::exact::G_GetVehicleOwnerEnt(ctx); }
DECOMP_FUNC(002486D0) { decomp::exact::G_EntityByNum(ctx); }
DECOMP_FUNC(00248960) { decomp::exact::G_SetDamageState8(ctx); }
DECOMP_FUNC(00248990) { decomp::exact::G_SetEntityMoveState(ctx); }
DECOMP_FUNC(002489B0) { decomp::exact::IsNonZero(ctx); }
DECOMP_FUNC(00248A30) { decomp::exact::Ent_Callback348Stub2(ctx); }
DECOMP_FUNC(00248A80) { decomp::exact::G_AdvanceLevelTime(ctx); }
DECOMP_FUNC(002511C0) { decomp::exact::Vehicle_StopEffects(ctx); }
DECOMP_FUNC(00251240) { decomp::exact::G_InitAnimTrees(ctx); }
DECOMP_FUNC(002512B0) { decomp::exact::G_SyncRegisteredItems(ctx); }
DECOMP_FUNC(002512D0) { decomp::exact::G_StartMissionEndFade(ctx); }
DECOMP_FUNC(00251440) { decomp::exact::G_StopAllSounds(ctx); }
DECOMP_FUNC(00251700) { decomp::exact::Die_ForwardToOwner(ctx); }
DECOMP_FUNC(00251810) { decomp::exact::G_SetPlayerHealth(ctx); }
DECOMP_FUNC(00251F90) { decomp::exact::G_ProcessCheckpointTriggers(ctx); }
DECOMP_FUNC(00252290) { decomp::exact::Touch_TriggerNotify(ctx); }
DECOMP_FUNC(002522A0) { decomp::exact::Activate_trigger_damage(ctx); }
DECOMP_FUNC(002523D0) { decomp::exact::hurt_touch(ctx); }
DECOMP_FUNC(00252490) { decomp::exact::Touch_FriendlyChain(ctx); }
DECOMP_FUNC(002524D0) { decomp::exact::Touch_Multi(ctx); }
DECOMP_FUNC(002524F0) { decomp::exact::G_ClearChildGoalWeights(ctx); }
DECOMP_FUNC(00252500) { decomp::exact::G_ClearGoalWeightBlend(ctx); }
DECOMP_FUNC(00252BD0) { decomp::exact::G_GetEntAnimTree(ctx); }
DECOMP_FUNC(00253440) { decomp::exact::LookAtKiller(ctx); }
DECOMP_FUNC(00253CB0) { decomp::exact::Bullet_RandomSpread(ctx); }
DECOMP_FUNC(00253E30) { decomp::exact::Die_trigger_damage(ctx); }
DECOMP_FUNC(00253E70) { decomp::exact::Pain_trigger_damage(ctx); }
DECOMP_FUNC(00253EB0) { decomp::exact::Use_trigger_damage(ctx); }
DECOMP_FUNC(002545E0) { decomp::exact::G_UpdateMoverLink(ctx); }
DECOMP_FUNC(00254E70) { decomp::exact::G_InitSkillCvars(ctx); }
DECOMP_FUNC(00255050) { decomp::exact::G_UpdateScriptedAnimEnd(ctx); }
DECOMP_FUNC(00255150) { decomp::exact::G_InitMover(ctx); }
DECOMP_FUNC(00255580) { decomp::exact::SP_script_origin(ctx); }
DECOMP_FUNC(002555D0) { decomp::exact::SP_script_brushmodel(ctx); }
DECOMP_FUNC(00255610) { decomp::exact::Reached_ScriptMover(ctx); }
DECOMP_FUNC(00258220) { decomp::exact::G_SpawnLightColor(ctx); }
DECOMP_FUNC(002589B0) { decomp::exact::G_LinkOrVtos(ctx); }
DECOMP_FUNC(002A7FF0) { decomp::exact::G_EntHasLiveDObj(ctx); }
DECOMP_FUNC(002A8010) { decomp::exact::G_EntityDrawnThisFrame(ctx); }
DECOMP_FUNC(002A8040) { decomp::exact::G_TeamsDiffer(ctx); }
DECOMP_FUNC(002A8070) { decomp::exact::G_EntityTypeName(ctx); }
DECOMP_FUNC(002A8090) { decomp::exact::G_EmptyUnused_2A8090(ctx); }
DECOMP_FUNC(002A80A0) { decomp::exact::G_EmptyUnused_2A80A0(ctx); }
DECOMP_FUNC(002AC700) { decomp::exact::G_ClearField34C(ctx); }
DECOMP_FUNC(002AC710) { decomp::exact::G_IsBelowRank(ctx); }
DECOMP_FUNC(002B6DE0) { decomp::exact::G_EntityRunNotifyCallbacks(ctx); }
DECOMP_FUNC(002B6E50) { decomp::exact::G_EntityRemoveNotifyCallback(ctx); }
DECOMP_FUNC(002B6EA0) { decomp::exact::G_EntityAddNotifyCallback(ctx); }
DECOMP_FUNC(002B6F60) { decomp::exact::G_AddNotifyByName(ctx); }
DECOMP_FUNC(002C39A0) { decomp::exact::G_FindConfigstringIndex(ctx); }
DECOMP_FUNC(002E3670) { decomp::exact::G_DObjCreateForEnt(ctx); }
DECOMP_FUNC(002E3720) { decomp::exact::G_DObjGetTagMatrixPtr(ctx); }
DECOMP_FUNC(002E3780) { decomp::exact::G_DObjGetWorldTagMatrix(ctx); }
DECOMP_FUNC(002E3840) { decomp::exact::G_SetBoneRotationByTag(ctx); }
DECOMP_FUNC(002E3880) { decomp::exact::G_SetBoneRotationThunk(ctx); }
DECOMP_FUNC(002E44B0) { decomp::exact::G_EntLinkToWithOffset(ctx); }
DECOMP_FUNC(002E4540) { decomp::exact::G_SpawnAndLink(ctx); }
DECOMP_FUNC(002E6420) { decomp::exact::G_DObjTryGetTagMatrix(ctx); }
DECOMP_FUNC(002E6450) { decomp::exact::G_SetBoneRotationByTag2(ctx); }
DECOMP_FUNC(002E6490) { decomp::exact::G_GeneralLink(ctx); }
DECOMP_FUNC(002E8B40) { decomp::exact::G_FreeEntityDObj(ctx); }
DECOMP_FUNC(002E91F0) { decomp::exact::G_EntDetachAll(ctx); }
DECOMP_FUNC(002E9230) { decomp::exact::G_EntAttach(ctx); }
DECOMP_FUNC(002E9370) { decomp::exact::G_EntDetach(ctx); }
DECOMP_FUNC(002F9D30) { decomp::exact::Ent_IsAiActive(ctx); }
DECOMP_FUNC(002FA1E0) { decomp::exact::Ent_ClearAiFlag10(ctx); }
DECOMP_FUNC(002FADB0) { decomp::exact::Ent_IsActor(ctx); }
DECOMP_FUNC(002FB020) { decomp::exact::G_SetEntityHashedName(ctx); }
DECOMP_FUNC(002FB230) { decomp::exact::G_EntityGetScriptObject(ctx); }
