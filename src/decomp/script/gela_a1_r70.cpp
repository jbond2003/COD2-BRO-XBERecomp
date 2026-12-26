// script / GELA mission section, agent 1 round 70: gela level script functions (one per code shape; the functions of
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

// BroLvl_gela_SquadArraysTail (005E3EA5): a piece of FUN_005e39b0 (+0x4F5); calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrHandle_GetString2B48, ScriptString_Release; the script interface's 0x922B20, 0x922268, 0x922284, 0x922290, 0x9221C4, 0x922540, 0x922214, 0x922928, 0x92216C; a loop
void BroLvl_gela_SquadArraysTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    goto loc_005E3EA5;
loc_005E3AD1:
    c.edi = R32(c.esp + 0x158u);  // 005E3AD1 mov edi, [esp+0x158]
    Push(c, c.edi);  // 005E3AD8 push edi
    CallAt(c, 0x0011DB20, 0x005E3ADE);  // 005E3AD9 call 0x0011DB20
    c.esi = c.eax;  // 005E3ADE mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3AE0 add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3AE5 jnz 0x005E3AEC
        c.esi = 0x922E94u;  // 005E3AE7 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3AEC push 0x1CD93
    c.ecx = c.esi;  // 005E3AF1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3AF8);  // 005E3AF3 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_005E3B40;  // 005E3AFA jnz 0x005E3B40
    W32(c.esp + 0xCCu, c.ebx);  // 005E3AFC mov [esp+0xCC], ebx
    W32(c.esp + 0xD0u, c.ebx);  // 005E3B03 mov [esp+0xD0], ebx
    W32(c.esp + 0xD4u, c.ebx);  // 005E3B0A mov [esp+0xD4], ebx
    c.eax = c.esp + 0xCCu;  // 005E3B11 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 005E3B18 push eax
    Push(c, 0x1CD93u);  // 005E3B19 push 0x1CD93
    c.ecx = c.esi;  // 005E3B1E mov ecx, esi
    W32(c.esp + 0x158u, 0x1u);  // 005E3B20 mov dword ptr [esp+0x158], 0x01
    CallAt(c, 0x006029C0, 0x005E3B30);  // 005E3B2B call 0x006029C0
    W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3B30 mov dword ptr [esp+0x150], 0xFFFFFFFF
    goto loc_005E3B40;  // 005E3B3B jmp 0x005E3B40
loc_005E3B40:
    c.eax = R32(c.eax);  // 005E3B40 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 005E3B42 mov ebp, [eax+0x08]
    Push(c, c.edi);  // 005E3B45 push edi
    CallAt(c, 0x0011DB20, 0x005E3B4B);  // 005E3B46 call 0x0011DB20
    c.esi = c.eax;  // 005E3B4B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3B4D add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3B52 jnz 0x005E3B59
        c.esi = 0x922E94u;  // 005E3B54 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3B59 push 0x1CD93
    c.ecx = c.esi;  // 005E3B5E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3B65);  // 005E3B60 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3B67 jnz 0x005E3BA8
        W32(c.esp + 0xE4u, c.ebx);  // 005E3B69 mov [esp+0xE4], ebx
        W32(c.esp + 0xE8u, c.ebx);  // 005E3B70 mov [esp+0xE8], ebx
        W32(c.esp + 0xECu, c.ebx);  // 005E3B77 mov [esp+0xEC], ebx
        c.ecx = c.esp + 0xE4u;  // 005E3B7E lea ecx, [esp+0xE4]
        Push(c, c.ecx);  // 005E3B85 push ecx
        Push(c, 0x1CD93u);  // 005E3B86 push 0x1CD93
        c.ecx = c.esi;  // 005E3B8B mov ecx, esi
        W32(c.esp + 0x158u, 0x2u);  // 005E3B8D mov dword ptr [esp+0x158], 0x02
        CallAt(c, 0x006029C0, 0x005E3B9D);  // 005E3B98 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3B9D mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 005E3BA8 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 005E3BAA mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 005E3BAD lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 005E3BB2 jnb 0x005E3BBE
        c.eax = R32(c.edi);  // 005E3BB4 mov eax, [edi]
        c.edx = c.esi + c.esi * 2;  // 005E3BB6 lea edx, [esi+esi*2]
        c.esi = c.eax + c.edx * 4;  // 005E3BB9 lea esi, [eax+edx*4]
        goto loc_005E3BD5;  // 005E3BBC jmp 0x005E3BD5
    }
    c.ecx = c.esi + 0x4u;  // 005E3BBE lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 005E3BC1 push ecx
    c.edx = c.esi + 0x1u;  // 005E3BC2 lea edx, [esi+0x01]
    Push(c, c.edx);  // 005E3BC5 push edx
    c.ecx = c.edi;  // 005E3BC6 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x005E3BCD);  // 005E3BC8 call 0x0045CDE0
    c.ecx = R32(c.edi);  // 005E3BCD mov ecx, [edi]
    c.eax = c.esi + c.esi * 2;  // 005E3BCF lea eax, [esi+esi*2]
    c.esi = c.ecx + c.eax * 4;  // 005E3BD2 lea esi, [ecx+eax*4]
loc_005E3BD5:
    c.edx = R32(c.esp + 0x18u);  // 005E3BD5 mov edx, [esp+0x18]
    Push(c, c.edx);  // 005E3BD9 push edx
    c.eax = c.esp + 0x11Cu;  // 005E3BDA lea eax, [esp+0x11C]
    Push(c, c.eax);  // 005E3BE1 push eax
    CallAt(c, R32(0x922B20u), 0x005E3BE8);  // 005E3BE2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E3BE8 mov ecx, [eax]
    W32(c.esp + 0x110u, c.ecx);  // 005E3BEA mov [esp+0x110], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E3BF1 mov edx, [eax+0x04]
    W32(c.esp + 0x114u, c.edx);  // 005E3BF4 mov [esp+0x114], edx
    c.eax = R32(c.eax + 0x8u);  // 005E3BFB mov eax, [eax+0x08]
    c.ecx = c.esp + 0x110u;  // 005E3BFE lea ecx, [esp+0x110]
    Push(c, c.esi);  // 005E3C05 push esi
    Push(c, c.ecx);  // 005E3C06 push ecx
    W32(c.esp + 0x120u, c.eax);  // 005E3C07 mov [esp+0x120], eax
    CallAt(c, R32(0x922268u), 0x005E3C14);  // 005E3C0E call [0x00922268]
    c.edx = R32(c.esp + 0x168u);  // 005E3C14 mov edx, [esp+0x168]
    FstpF(c, c.esp + 0x48u);  // 005E3C1B fstp [esp+0x48]
    Push(c, c.edx);  // 005E3C1F push edx
    CallAt(c, 0x0011DB20, 0x005E3C25);  // 005E3C20 call 0x0011DB20
    c.esi = c.eax;  // 005E3C25 mov esi, eax
    c.esp = c.esp + 0x14u;  // 005E3C27 add esp, 0x14
    if (c.esi == c.ebx) {  // 005E3C2C jnz 0x005E3C33
        c.esi = 0x922E94u;  // 005E3C2E mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3C33 push 0x1CD93
    c.ecx = c.esi;  // 005E3C38 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3C3F);  // 005E3C3A call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3C41 jnz 0x005E3C82
        W32(c.esp + 0xC0u, c.ebx);  // 005E3C43 mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 005E3C4A mov [esp+0xC4], ebx
        W32(c.esp + 0xC8u, c.ebx);  // 005E3C51 mov [esp+0xC8], ebx
        c.eax = c.esp + 0xC0u;  // 005E3C58 lea eax, [esp+0xC0]
        Push(c, c.eax);  // 005E3C5F push eax
        Push(c, 0x1CD93u);  // 005E3C60 push 0x1CD93
        c.ecx = c.esi;  // 005E3C65 mov ecx, esi
        W32(c.esp + 0x158u, 0x3u);  // 005E3C67 mov dword ptr [esp+0x158], 0x03
        CallAt(c, 0x006029C0, 0x005E3C77);  // 005E3C72 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3C77 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.ecx = R32(c.esp + 0x158u);  // 005E3C82 mov ecx, [esp+0x158]
    c.eax = R32(c.eax);  // 005E3C89 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 005E3C8B mov ebp, [eax+0x08]
    Push(c, c.ecx);  // 005E3C8E push ecx
    CallAt(c, 0x0011DB20, 0x005E3C94);  // 005E3C8F call 0x0011DB20
    c.esi = c.eax;  // 005E3C94 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3C96 add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3C9B jnz 0x005E3CA2
        c.esi = 0x922E94u;  // 005E3C9D mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3CA2 push 0x1CD93
    c.ecx = c.esi;  // 005E3CA7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3CAE);  // 005E3CA9 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3CB0 jnz 0x005E3CF1
        W32(c.esp + 0x9Cu, c.ebx);  // 005E3CB2 mov [esp+0x9C], ebx
        W32(c.esp + 0xA0u, c.ebx);  // 005E3CB9 mov [esp+0xA0], ebx
        W32(c.esp + 0xA4u, c.ebx);  // 005E3CC0 mov [esp+0xA4], ebx
        c.edx = c.esp + 0x9Cu;  // 005E3CC7 lea edx, [esp+0x9C]
        Push(c, c.edx);  // 005E3CCE push edx
        Push(c, 0x1CD93u);  // 005E3CCF push 0x1CD93
        c.ecx = c.esi;  // 005E3CD4 mov ecx, esi
        W32(c.esp + 0x158u, 0x4u);  // 005E3CD6 mov dword ptr [esp+0x158], 0x04
        CallAt(c, 0x006029C0, 0x005E3CE6);  // 005E3CE1 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3CE6 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 005E3CF1 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 005E3CF3 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 005E3CF6 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 005E3CFB jnb 0x005E3D07
        c.ecx = R32(c.edi);  // 005E3CFD mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 005E3CFF lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 005E3D02 lea eax, [ecx+eax*4]
        goto loc_005E3D1E;  // 005E3D05 jmp 0x005E3D1E
    }
    c.edx = c.esi + 0x4u;  // 005E3D07 lea edx, [esi+0x04]
    Push(c, c.edx);  // 005E3D0A push edx
    c.eax = c.esi + 0x1u;  // 005E3D0B lea eax, [esi+0x01]
    Push(c, c.eax);  // 005E3D0E push eax
    c.ecx = c.edi;  // 005E3D0F mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x005E3D16);  // 005E3D11 call 0x0045CDE0
    c.edx = R32(c.edi);  // 005E3D16 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 005E3D18 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 005E3D1B lea eax, [edx+ecx*4]
loc_005E3D1E:
    c.ecx = R32(c.eax);  // 005E3D1E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E3D20 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E3D23 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 005E3D26 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x38u);  // 005E3D2A mov ecx, [esp+0x38]
    W32(c.esp + 0x14u, c.ecx);  // 005E3D2E mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005E3D32 movss xmm0, dword ptr [esp+0x14]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x30u, c.edx);  // 005E3D3F mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 005E3D43 mov [esp+0x34], eax
    if (fa > fb) {  // 005E3D47 jbe 0x005E3D50
        c.eax = 0x1u;  // 005E3D49 mov eax, 0x01
        goto loc_005E3D52;  // 005E3D4E jmp 0x005E3D52
    }
    c.eax = 0u;  // 005E3D50 xor eax, eax
loc_005E3D52:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E3D52 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005E3D5D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005E418D;  // 005E3D61 jnp 0x005E418D
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005E3D67 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 005E3D6D mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 005E3D75 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005E3D7B cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E3D81 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 005E3D85 jnz 0x005E3D8F
        LoadSS(c, 0, R32(0x922EACu));  // 005E3D87 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = R32(c.esp + 0x18u);  // 005E3D8F mov edx, [esp+0x18]
    Push(c, c.edx);  // 005E3D93 push edx
    c.eax = c.esp + 0x134u;  // 005E3D94 lea eax, [esp+0x134]
    Push(c, c.eax);  // 005E3D9B push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005E3D9C movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x005E3DA8);  // 005E3DA2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E3DA8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E3DAA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E3DAD mov eax, [eax+0x08]
    W32(c.esp + 0x84u, c.ecx);  // 005E3DB0 mov [esp+0x84], ecx
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 005E3DB7 movss xmm2, dword ptr [esp+0x84]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 005E3DC0 subss xmm2, [esp+0x34]
    W32(c.esp + 0x88u, c.edx);  // 005E3DC6 mov [esp+0x88], edx
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 005E3DCD movss xmm1, dword ptr [esp+0x88]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 005E3DD6 subss xmm1, [esp+0x38]
    W32(c.esp + 0x8Cu, c.eax);  // 005E3DDC mov [esp+0x8C], eax
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 005E3DE3 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 005E3DEC subss xmm0, [esp+0x3C]
    c.ecx = c.esp + 0xE0u;  // 005E3DF2 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 005E3DF9 push ecx
    c.edx = c.esp + 0x48u;  // 005E3DFA lea edx, [esp+0x48]
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 005E3DFE movss [esp+0xEC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005E3E07 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 005E3E0F push edx
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 005E3E10 movss [esp+0xE8], xmm2
    W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 005E3E19 movss [esp+0xEC], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005E3E22 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005E3E28 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E3E2E movss [esp+0x54], xmm0
    CallAt(c, R32(0x922284u), 0x005E3E3A);  // 005E3E34 call [0x00922284]
    c.eax = R32(c.esp + 0x4Cu);  // 005E3E3A mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 005E3E3E mov ecx, [esp+0x50]
    LoadSS(c, 0, R32(0x922EB8u));  // 005E3E42 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x54u);  // 005E3E4A mov edx, [esp+0x54]
    W32(c.esp + 0x30u, c.eax);  // 005E3E4E mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 005E3E52 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 005E3E56 mov [esp+0x34], ecx
    Push(c, c.eax);  // 005E3E5A push eax
    c.ecx = c.esp + 0x5Cu;  // 005E3E5B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 005E3E5F push ecx
    W32(c.esp + 0x40u, c.edx);  // 005E3E60 mov [esp+0x40], edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005E3E64 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005E3E6A movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005E3E70 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922290u), 0x005E3E7C);  // 005E3E76 call [0x00922290]
    c.edx = R32(c.esp + 0x60u);  // 005E3E7C mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005E3E80 mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 005E3E84 mov ecx, [esp+0x68]
    W32(c.esp + 0x38u, c.edx);  // 005E3E88 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x34u);  // 005E3E8C mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005E3E90 add esp, 0x18
    W32(c.esp + 0x24u, c.eax);  // 005E3E93 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 005E3E97 mov [esp+0x28], ecx
    W32(c.esp + 0x14u, c.ebx);  // 005E3E9B mov [esp+0x14], ebx
    W32(c.esp + 0x78u, c.edx);  // 005E3E9F mov [esp+0x78], edx
    goto loc_005E3EB0;  // 005E3EA3 jmp 0x005E3EB0
loc_005E3EA5:
    c.esp = c.esp;  // 005E3EA5 lea esp, [esp]
    c.esp = c.esp;  // 005E3EAC lea esp, [esp]
loc_005E3EB0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 005E3EB0 cvtsi2ss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 005E3EB6 movss xmm1, dword ptr [esp+0x78]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 005E3EBF jbe 0x005E3EC8
        c.eax = 0x1u;  // 005E3EC1 mov eax, 0x01
        goto loc_005E3ECA;  // 005E3EC6 jmp 0x005E3ECA
    }
    c.eax = 0u;  // 005E3EC8 xor eax, eax
loc_005E3ECA:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E3ECA cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005E3ED5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005E418D;  // 005E3ED9 jnp 0x005E418D
    c.eax = R32(c.esp + 0x158u);  // 005E3EDF mov eax, [esp+0x158]
    Push(c, c.eax);  // 005E3EE6 push eax
    CallAt(c, 0x0011DB20, 0x005E3EEC);  // 005E3EE7 call 0x0011DB20
    c.esi = c.eax;  // 005E3EEC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3EEE add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3EF3 jnz 0x005E3EFA
        c.esi = 0x922E94u;  // 005E3EF5 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3EFA push 0x1CD93
    c.ecx = c.esi;  // 005E3EFF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3F06);  // 005E3F01 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3F08 jnz 0x005E3F50
        W32(c.esp + 0xFCu, c.ebx);  // 005E3F0A mov [esp+0xFC], ebx
        W32(c.esp + 0x100u, c.ebx);  // 005E3F11 mov [esp+0x100], ebx
        W32(c.esp + 0x104u, c.ebx);  // 005E3F18 mov [esp+0x104], ebx
        c.ecx = c.esp + 0xFCu;  // 005E3F1F lea ecx, [esp+0xFC]
        Push(c, c.ecx);  // 005E3F26 push ecx
        Push(c, 0x1CD93u);  // 005E3F27 push 0x1CD93
        c.ecx = c.esi;  // 005E3F2C mov ecx, esi
        W32(c.esp + 0x158u, 0x5u);  // 005E3F2E mov dword ptr [esp+0x158], 0x05
        CallAt(c, 0x006029C0, 0x005E3F3E);  // 005E3F39 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3F3E mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 005E3F49 lea esp, [esp]
    }
    c.edx = R32(c.esp + 0x158u);  // 005E3F50 mov edx, [esp+0x158]
    c.eax = R32(c.eax);  // 005E3F57 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 005E3F59 mov ebp, [eax+0x08]
    Push(c, c.edx);  // 005E3F5C push edx
    CallAt(c, 0x0011DB20, 0x005E3F62);  // 005E3F5D call 0x0011DB20
    c.esi = c.eax;  // 005E3F62 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3F64 add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3F69 jnz 0x005E3F70
        c.esi = 0x922E94u;  // 005E3F6B mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3F70 push 0x1CD93
    c.ecx = c.esi;  // 005E3F75 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3F7C);  // 005E3F77 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3F7E jnz 0x005E3FC0
        W32(c.esp + 0xF0u, c.ebx);  // 005E3F80 mov [esp+0xF0], ebx
        W32(c.esp + 0xF4u, c.ebx);  // 005E3F87 mov [esp+0xF4], ebx
        W32(c.esp + 0xF8u, c.ebx);  // 005E3F8E mov [esp+0xF8], ebx
        c.eax = c.esp + 0xF0u;  // 005E3F95 lea eax, [esp+0xF0]
        Push(c, c.eax);  // 005E3F9C push eax
        Push(c, 0x1CD93u);  // 005E3F9D push 0x1CD93
        c.ecx = c.esi;  // 005E3FA2 mov ecx, esi
        W32(c.esp + 0x158u, 0x6u);  // 005E3FA4 mov dword ptr [esp+0x158], 0x06
        CallAt(c, 0x006029C0, 0x005E3FB4);  // 005E3FAF call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3FB4 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 005E3FC0 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 005E3FC2 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 005E3FC5 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 005E3FCA jnb 0x005E3FD6
        c.edx = R32(c.edi);  // 005E3FCC mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 005E3FCE lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 005E3FD1 lea eax, [edx+ecx*4]
        goto loc_005E3FED;  // 005E3FD4 jmp 0x005E3FED
    }
    c.eax = c.esi + 0x4u;  // 005E3FD6 lea eax, [esi+0x04]
    Push(c, c.eax);  // 005E3FD9 push eax
    c.ecx = c.esi + 0x1u;  // 005E3FDA lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 005E3FDD push ecx
    c.ecx = c.edi;  // 005E3FDE mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x005E3FE5);  // 005E3FE0 call 0x0045CDE0
    c.eax = R32(c.edi);  // 005E3FE5 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 005E3FE7 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 005E3FEA lea eax, [eax+edx*4]
loc_005E3FED:
    c.ecx = R32(c.eax);  // 005E3FED mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E3FEF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E3FF2 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 005E3FF5 movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 005E3FFD push ecx
    W32(c.esp + 0x38u, c.eax);  // 005E3FFE mov [esp+0x38], eax
    c.eax = c.esp;  // 005E4002 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E4004 movss [eax], xmm0
    c.eax = R32(c.esp + 0x28u);  // 005E4008 mov eax, [esp+0x28]
    W32(c.esp + 0x30u, c.ecx);  // 005E400C mov [esp+0x30], ecx
    W32(c.esp + 0x118u, c.esp);  // 005E4010 mov [esp+0x118], esp
    W32(c.esp + 0x34u, c.edx);  // 005E4017 mov [esp+0x34], edx
    c.edx = R32(c.esp + 0x24u);  // 005E401B mov edx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 005E401F sub esp, 0x0C
    c.ecx = c.esp;  // 005E4022 mov ecx, esp
    W32(c.ecx, c.edx);  // 005E4024 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 005E4026 mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 005E402A mov [ecx+0x04], eax
    c.eax = c.esp + 0x134u;  // 005E402D lea eax, [esp+0x134]
    Push(c, c.eax);  // 005E4034 push eax
    W32(c.ecx + 0x8u, c.edx);  // 005E4035 mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x005E403D);  // 005E4038 call 0x00182090
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 005E403D movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 005E4042 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 005E4047 movss xmm2, dword ptr [eax]
    c.ebp = R32(c.esp + 0x16Cu);  // 005E404B mov ebp, [esp+0x16C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 005E4052 addss xmm0, [esp+0x48]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 005E4058 addss xmm1, [esp+0x44]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 005E405E addss xmm2, [esp+0x40]
    Push(c, c.ebp);  // 005E4064 push ebp
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 005E4065 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 005E406B movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 005E4071 movss [esp+0x80], xmm0
    CallAt(c, 0x0011DB20, 0x005E407F);  // 005E407A call 0x0011DB20
    c.esi = c.eax;  // 005E407F mov esi, eax
    c.esp = c.esp + 0x18u;  // 005E4081 add esp, 0x18
    if (c.esi == c.ebx) {  // 005E4086 jnz 0x005E408D
        c.esi = 0x922E94u;  // 005E4088 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E408D push 0x1CD93
    c.ecx = c.esi;  // 005E4092 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E4099);  // 005E4094 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E409B jnz 0x005E40E0
        W32(c.esp + 0xA8u, c.ebx);  // 005E409D mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 005E40A4 mov [esp+0xAC], ebx
        W32(c.esp + 0xB0u, c.ebx);  // 005E40AB mov [esp+0xB0], ebx
        c.ecx = c.esp + 0xA8u;  // 005E40B2 lea ecx, [esp+0xA8]
        Push(c, c.ecx);  // 005E40B9 push ecx
        Push(c, 0x1CD93u);  // 005E40BA push 0x1CD93
        c.ecx = c.esi;  // 005E40BF mov ecx, esi
        W32(c.esp + 0x158u, 0x7u);  // 005E40C1 mov dword ptr [esp+0x158], 0x07
        CallAt(c, 0x006029C0, 0x005E40D1);  // 005E40CC call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E40D1 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 005E40DC lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 005E40E0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 005E40E2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 005E40E5 push ebp
    CallAt(c, 0x0011DB20, 0x005E40EB);  // 005E40E6 call 0x0011DB20
    c.esi = c.eax;  // 005E40EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E40ED add esp, 0x04
    if (c.esi == c.ebx) {  // 005E40F2 jnz 0x005E40F9
        c.esi = 0x922E94u;  // 005E40F4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E40F9 push 0x1CD93
    c.ecx = c.esi;  // 005E40FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E4105);  // 005E4100 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E4107 jnz 0x005E4148
        W32(c.esp + 0xB4u, c.ebx);  // 005E4109 mov [esp+0xB4], ebx
        W32(c.esp + 0xB8u, c.ebx);  // 005E4110 mov [esp+0xB8], ebx
        W32(c.esp + 0xBCu, c.ebx);  // 005E4117 mov [esp+0xBC], ebx
        c.edx = c.esp + 0xB4u;  // 005E411E lea edx, [esp+0xB4]
        Push(c, c.edx);  // 005E4125 push edx
        Push(c, 0x1CD93u);  // 005E4126 push 0x1CD93
        c.ecx = c.esi;  // 005E412B mov ecx, esi
        W32(c.esp + 0x158u, 0x8u);  // 005E412D mov dword ptr [esp+0x158], 0x08
        CallAt(c, 0x006029C0, 0x005E413D);  // 005E4138 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E413D mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 005E4148 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 005E414D jnb 0x005E4159
        c.ecx = R32(c.esi);  // 005E414F mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 005E4151 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 005E4154 lea eax, [ecx+eax*4]
        goto loc_005E4170;  // 005E4157 jmp 0x005E4170
    }
    c.edx = c.edi + 0x4u;  // 005E4159 lea edx, [edi+0x04]
    Push(c, c.edx);  // 005E415C push edx
    c.eax = c.edi + 0x1u;  // 005E415D lea eax, [edi+0x01]
    Push(c, c.eax);  // 005E4160 push eax
    c.ecx = c.esi;  // 005E4161 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x005E4168);  // 005E4163 call 0x0045CDE0
    c.edx = R32(c.esi);  // 005E4168 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 005E416A lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 005E416D lea eax, [edx+ecx*4]
loc_005E4170:
    c.ecx = R32(c.esp + 0x60u);  // 005E4170 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 005E4174 mov edx, [esp+0x64]
    W32(c.eax, c.ecx);  // 005E4178 mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 005E417A mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 005E417E mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005E4181 mov [eax+0x08], ecx
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 005E4184 inc [esp+0x14]
    goto loc_005E3EB0;  // 005E4188 jmp 0x005E3EB0
loc_005E418D:
    c.edx = R32(c.esp + 0x18u);  // 005E418D mov edx, [esp+0x18]
    Push(c, c.edx);  // 005E4191 push edx
    c.eax = c.esp + 0x140u;  // 005E4192 lea eax, [esp+0x140]
    Push(c, c.eax);  // 005E4199 push eax
    CallAt(c, R32(0x922B20u), 0x005E41A0);  // 005E419A call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E41A0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E41A2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E41A5 mov eax, [eax+0x08]
    c.ebp = R32(c.esp + 0x160u);  // 005E41A8 mov ebp, [esp+0x160]
    Push(c, c.ebp);  // 005E41AF push ebp
    W32(c.esp + 0x60u, c.ecx);  // 005E41B0 mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 005E41B4 mov [esp+0x64], edx
    W32(c.esp + 0x68u, c.eax);  // 005E41B8 mov [esp+0x68], eax
    CallAt(c, 0x0011DB20, 0x005E41C1);  // 005E41BC call 0x0011DB20
    c.esi = c.eax;  // 005E41C1 mov esi, eax
    c.esp = c.esp + 0xCu;  // 005E41C3 add esp, 0x0C
    if (c.esi == c.ebx) {  // 005E41C8 jnz 0x005E41CF
        c.esi = 0x922E94u;  // 005E41CA mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E41CF push 0x1CD93
    c.ecx = c.esi;  // 005E41D4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E41DB);  // 005E41D6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E41DD jnz 0x005E4220
        W32(c.esp + 0x90u, c.ebx);  // 005E41DF mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 005E41E6 mov [esp+0x94], ebx
        W32(c.esp + 0x98u, c.ebx);  // 005E41ED mov [esp+0x98], ebx
        c.ecx = c.esp + 0x90u;  // 005E41F4 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 005E41FB push ecx
        Push(c, 0x1CD93u);  // 005E41FC push 0x1CD93
        c.ecx = c.esi;  // 005E4201 mov ecx, esi
        W32(c.esp + 0x158u, 0x9u);  // 005E4203 mov dword ptr [esp+0x158], 0x09
        CallAt(c, 0x006029C0, 0x005E4213);  // 005E420E call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E4213 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.edi = c.edi;  // 005E421E mov edi, edi
    }
    c.eax = R32(c.eax);  // 005E4220 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 005E4222 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 005E4225 push ebp
    CallAt(c, 0x0011DB20, 0x005E422B);  // 005E4226 call 0x0011DB20
    c.esi = c.eax;  // 005E422B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E422D add esp, 0x04
    if (c.esi == c.ebx) {  // 005E4232 jnz 0x005E4239
        c.esi = 0x922E94u;  // 005E4234 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E4239 push 0x1CD93
    c.ecx = c.esi;  // 005E423E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E4245);  // 005E4240 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E4247 jnz 0x005E4280
        W32(c.esp + 0x6Cu, c.ebx);  // 005E4249 mov [esp+0x6C], ebx
        W32(c.esp + 0x70u, c.ebx);  // 005E424D mov [esp+0x70], ebx
        W32(c.esp + 0x74u, c.ebx);  // 005E4251 mov [esp+0x74], ebx
        c.edx = c.esp + 0x6Cu;  // 005E4255 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 005E4259 push edx
        Push(c, 0x1CD93u);  // 005E425A push 0x1CD93
        c.ecx = c.esi;  // 005E425F mov ecx, esi
        W32(c.esp + 0x158u, 0xAu);  // 005E4261 mov dword ptr [esp+0x158], 0x0A
        CallAt(c, 0x006029C0, 0x005E4271);  // 005E426C call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E4271 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 005E427C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 005E4280 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 005E4285 jnb 0x005E4291
        c.ecx = R32(c.esi);  // 005E4287 mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 005E4289 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 005E428C lea eax, [ecx+eax*4]
        goto loc_005E42A8;  // 005E428F jmp 0x005E42A8
    }
    c.edx = c.edi + 0x4u;  // 005E4291 lea edx, [edi+0x04]
    Push(c, c.edx);  // 005E4294 push edx
    c.eax = c.edi + 0x1u;  // 005E4295 lea eax, [edi+0x01]
    Push(c, c.eax);  // 005E4298 push eax
    c.ecx = c.esi;  // 005E4299 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x005E42A0);  // 005E429B call 0x0045CDE0
    c.edx = R32(c.esi);  // 005E42A0 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 005E42A2 lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 005E42A5 lea eax, [edx+ecx*4]
loc_005E42A8:
    c.ecx = R32(c.esp + 0x54u);  // 005E42A8 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 005E42AC mov edx, [esp+0x58]
    c.esi = R32(c.esp + 0x18u);  // 005E42B0 mov esi, [esp+0x18]
    W32(c.eax, c.ecx);  // 005E42B4 mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 005E42B6 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 005E42BA mov [eax+0x04], edx
    c.edx = c.esp + 0x88u;  // 005E42BD lea edx, [esp+0x88]
    W32(c.eax + 0x8u, c.ecx);  // 005E42C4 mov [eax+0x08], ecx
    Push(c, c.edx);  // 005E42C7 push edx
    c.ecx = c.esp + 0x18u;  // 005E42C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.esi);  // 005E42CC mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 005E42D0 mov [esp+0x1C], ebx
    CallAt(c, 0x00119E50, 0x005E42D9);  // 005E42D4 call 0x00119E50
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x88u;  // 005E42DB lea ecx, [esp+0x88]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 005E42E2 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x005E42EC);  // 005E42E7 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) {  // 005E42F0 jz 0x005E433B
        c.eax = c.esp + 0x8Cu;  // 005E42F2 lea eax, [esp+0x8C]
        Push(c, c.eax);  // 005E42F9 push eax
        c.ecx = c.esp + 0x18u;  // 005E42FA lea ecx, [esp+0x18]
        CallAt(c, 0x00119E50, 0x005E4303);  // 005E42FE call 0x00119E50
        Push(c, c.ebx);  // 005E4303 push ebx
        Push(c, c.ebx);  // 005E4304 push ebx
        Push(c, c.ebx);  // 005E4305 push ebx
        Push(c, 0xD786B4Cu);  // 005E4306 push 0xD786B4C
        Push(c, c.eax);  // 005E430B push eax
        W32(c.esp + 0x164u, 0xBu);  // 005E430C mov dword ptr [esp+0x164], 0x0B
        CallAt(c, R32(0x9221C4u), 0x005E431D);  // 005E4317 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 005E431D add esp, 0x14
        c.ecx = c.esp + 0x8Cu;  // 005E4320 lea ecx, [esp+0x8C]
        W32(c.esp + 0x18u, c.eax);  // 005E4327 mov [esp+0x18], eax
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E432B mov dword ptr [esp+0x150], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x005E433B);  // 005E4336 call 0x0011D640
    }
    Push(c, c.esi);  // 005E433B push esi
    CallAt(c, R32(0x922540u), 0x005E4342);  // 005E433C call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 005E4342 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005E4346 push ecx
    CallAt(c, R32(0x922214u), 0x005E434D);  // 005E4347 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 005E434D add esp, 0x08
    if (c.eax != 0) goto loc_005E3AD1;  // 005E4352 jnz 0x005E3AD1
    Push(c, 0xCu);  // 005E4358 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E4360);  // 005E435A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E4360 add esp, 0x04
    if (c.eax != c.ebx) {  // 005E4365 jz 0x005E4380
        c.edx = R32(c.esp + 0x158u);  // 005E4367 mov edx, [esp+0x158]
        W32(c.eax, 0x7F5BA0u);  // 005E436E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DD6A0u);  // 005E4374 mov dword ptr [eax+0x04], 0x5DD6A0
        W32(c.eax + 0x8u, c.edx);  // 005E437B mov [eax+0x08], edx
        goto loc_005E4382;  // 005E437E jmp 0x005E4382
    }
    c.eax = 0u;  // 005E4380 xor eax, eax
loc_005E4382:
    Push(c, c.ebx);  // 005E4382 push ebx
    Push(c, c.eax);  // 005E4383 push eax
    c.eax = R32(c.esp + 0x160u);  // 005E4384 mov eax, [esp+0x160]
    Push(c, c.eax);  // 005E438B push eax
    Push(c, c.ebx);  // 005E438C push ebx
    Push(c, c.ebx);  // 005E438D push ebx
    Push(c, c.ebx);  // 005E438E push ebx
    CallAt(c, R32(0x92216Cu), 0x005E4395);  // 005E438F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E4395 add esp, 0x18
    c.ecx = R32(c.esp + 0x148u);  // 005E4398 mov ecx, [esp+0x148]
    c.edi = Pop(c);  // 005E439F pop edi
    c.esi = Pop(c);  // 005E43A0 pop esi
    c.ebp = Pop(c);  // 005E43A1 pop ebp
    W32(c.fs_base, c.ecx);  // 005E43A2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E43A9 pop ebx
    c.esp = c.esp + 0x144u;  // 005E43AA add esp, 0x144
    return Ret(c);  // 005E43B0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005E3EA5) { decomp::BroLvl_gela_SquadArraysTail(ctx); }
