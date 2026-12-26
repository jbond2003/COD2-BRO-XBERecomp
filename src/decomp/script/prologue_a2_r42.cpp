// script / PROLOGUE mission section, agent 2 round 42: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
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

// BroLvl_prologue_GrenadeThrowModel (00424AC0): calls the script interface's ScrActor_GetInt_184 (2 times), the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's GScr_GetCvarInt ("g_gravity"), the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrField_he5f891d2, Scr_WaitTillArgs, the script interface's GScr_GetTagOrigin ("Bip01 R Hand", "script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("w_us_nade_world"), the script interface's GScr_RotateVelocity, the script interface's GScr_MoverMoveGravity, the script interface's Scr_QueueNotify, Scr_Wait (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x59414211, 0x3D8CF578, 0x3F800000); sets to 1 the byte +0x74 of an object it holds (the level object for a notify); threads of BroLvl_prologue_Event5RedSmoke; in an SEH frame, its script strings released
void BroLvl_prologue_GrenadeThrowModel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00424AC0 push 0xFFFFFFFF
    Push(c, 0x33B767u);  // 00424AC2 push 0x33B767
    c.eax = R32(c.fs_base);  // 00424AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00424ACD push eax
    W32(c.fs_base, c.esp);  // 00424ACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 00424AD5 sub esp, 0x50
    LoadSS(c, 0, R32(0x922EB8u));  // 00424AD8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 00424AE0 push ebx
    Push(c, c.ebp);  // 00424AE1 push ebp
    Push(c, c.esi);  // 00424AE2 push esi
    c.esi = R32(c.esp + 0x6Cu);  // 00424AE3 mov esi, [esp+0x6C]
    Push(c, c.edi);  // 00424AE7 push edi
    Push(c, c.esi);  // 00424AE8 push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00424AE9 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00424AEF movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00424AF5 movss [esp+0x24], xmm0
    c.ebx = 0u;  // 00424AFB xor ebx, ebx
    CallAt(c, R32(0x922DC0u), 0x00424B03);  // 00424AFD call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 00424B03 add esp, 0x04
    if (c.eax == 0x70B89A4u) {  // 00424B0B jnz 0x00424B2C
        c.xmm[0] = X86Xmm{};  // 00424B0D xorps xmm0, xmm0
        c.ebx = R32(0x8CF4B0u);  // 00424B10 mov ebx, [0x008CF4B0]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00424B16 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00424B1C movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(0x83ECDCu));  // 00424B22 movss xmm0, dword ptr [0x0083ECDC]
        goto loc_00424B5A;  // 00424B2A jmp 0x00424B5A
    }
    Push(c, c.esi);  // 00424B2C push esi
    CallAt(c, R32(0x922DC0u), 0x00424B33);  // 00424B2D call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 00424B33 add esp, 0x04
    if (c.eax != 0xC1165808u) goto loc_00424B78;  // 00424B3B jnz 0x00424B78
    c.xmm[0] = X86Xmm{};  // 00424B3D xorps xmm0, xmm0
    c.ebx = R32(0x8CE5C8u);  // 00424B40 mov ebx, [0x008CE5C8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00424B46 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00424B4C movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F5CFCu));  // 00424B52 movss xmm0, dword ptr [0x007F5CFC]
loc_00424B5A:
    c.eax = R32(c.esp + 0x24u);  // 00424B5A mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00424B5E mov ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00424B62 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 00424B68 mov edx, [esp+0x2C]
    W32(c.esp + 0x18u, c.eax);  // 00424B6C mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 00424B70 mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.edx);  // 00424B74 mov [esp+0x20], edx
loc_00424B78:
    c.eax = c.esp + 0x54u;  // 00424B78 lea eax, [esp+0x54]
    Push(c, c.esi);  // 00424B7C push esi
    Push(c, c.eax);  // 00424B7D push eax
    CallAt(c, R32(0x922B20u), 0x00424B84);  // 00424B7E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00424B84 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00424B86 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00424B89 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 00424B8C movss xmm0, dword ptr [esp+0x84]
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 00424B95 movss xmm1, dword ptr [esp+0x80]
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 00424B9E movss xmm2, dword ptr [esp+0x7C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00424BA4 mov [esp+0x2C], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x2Cu);  // 00424BA8 subss xmm2, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 00424BAE mov [esp+0x30], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 00424BB2 subss xmm1, [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 00424BB8 mov [esp+0x34], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 00424BBC subss xmm0, [esp+0x34]
    c.ecx = c.esp + 0x50u;  // 00424BC2 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00424BC6 push ecx
    c.edx = c.esp + 0x30u;  // 00424BC7 lea edx, [esp+0x30]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00424BCB movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00424BD1 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00424BD9 push edx
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 00424BDA movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00424BE0 movss [esp+0x5C], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00424BE6 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00424BEC movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00424BF2 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922284u), 0x00424BFE);  // 00424BF8 call [0x00922284]
    c.eax = R32(c.esp + 0x34u);  // 00424BFE mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00424C02 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00424C06 mov edx, [esp+0x3C]
    Push(c, 0x83365Cu);  // 00424C0A push 0x83365C
    W32(c.esp + 0x5Cu, c.eax);  // 00424C0F mov [esp+0x5C], eax
    W32(c.esp + 0x60u, c.ecx);  // 00424C13 mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 00424C17 mov [esp+0x64], edx
    CallAt(c, R32(0x9222DCu), 0x00424C21);  // 00424C1B call [0x009222DC]
    c.eax = 0u - c.eax;  // 00424C21 neg eax
    c.ebp = c.eax;  // 00424C23 mov ebp, eax
    c.eax = c.esp + 0x68u;  // 00424C25 lea eax, [esp+0x68]
    Push(c, c.esi);  // 00424C29 push esi
    Push(c, c.eax);  // 00424C2A push eax
    CallAt(c, R32(0x922B20u), 0x00424C31);  // 00424C2B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00424C31 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00424C33 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00424C36 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 00424C39 mov [esp+0x48], eax
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00424C3D movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x3Cu));  // 00424C43 addss xmm1, [esp+0x3C]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00424C49 movss [esp+0x54], xmm1
    LoadSS(c, 1, R32(0x922EACu));  // 00424C4F movss xmm1, dword ptr [0x00922EAC]
    W32(c.esp + 0x44u, c.edx);  // 00424C57 mov [esp+0x44], edx
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00424C5B movss xmm2, dword ptr [esp+0x44]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x38u));  // 00424C61 addss xmm2, [esp+0x38]
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 00424C67 movss [esp+0x8C], xmm1
    c.edi = R32(c.esp + 0x8Cu);  // 00424C70 mov edi, [esp+0x8C]
    c.esp = c.esp + 0x1Cu;  // 00424C77 add esp, 0x1C
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00424C7A movss [esp+0x34], xmm2
    W32(c.esp + 0x10u, c.edi);  // 00424C80 mov [esp+0x10], edi
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00424C84 movss xmm2, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 00424C8D lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x24u, c.ecx);  // 00424C91 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00424C95 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00424C9B addss xmm0, [esp+0x18]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00424CA1 movss [esp+0x30], xmm0
    if (!EvenParity(ua & ub)) {  // 00424CA7 jp 0x00424CD0
        c.ecx = c.esp + 0x74u;  // 00424CA9 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 00424CAD push ecx
        c.edx = c.esp + 0x34u;  // 00424CAE lea edx, [esp+0x34]
        Push(c, c.edx);  // 00424CB2 push edx
        CallAt(c, R32(0x922268u), 0x00424CB9);  // 00424CB3 call [0x00922268]
        { uint32_t ea = (uint32_t)(0x83F07Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00424CB9 fmul [0x0083F07C]
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 00424CBF movss xmm0, dword ptr [esp+0x38]
        c.esp = c.esp + 0x8u;  // 00424CC5 add esp, 0x08
        FstpF(c, c.esp + 0x70u);  // 00424CC8 fstp [esp+0x70]
        c.edi = R32(c.esp + 0x70u);  // 00424CCC mov edi, [esp+0x70]
    }
    LoadSS(c, 3, R32(c.esp + 0x74u));  // 00424CD0 movss xmm3, dword ptr [esp+0x74]
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 00424CD6 movss xmm1, dword ptr [esp+0x7C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 00424CDC subss xmm1, [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x78u));  // 00424CE2 movss xmm2, dword ptr [esp+0x78]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 00424CE8 subss xmm2, [esp+0x34]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 00424CEE subss xmm3, xmm0
    W32(c.esp + 0x10u, c.edi);  // 00424CF2 mov [esp+0x10], edi
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00424CF6 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 00424CFC mov [esp+0x14], edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00424D00 mulss xmm0, [esp+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00424D06 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 00424D0C mov eax, [esp+0x14]
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 00424D10 cvtsi2ss xmm0, ebp
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00424D14 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00424D1C movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00424D22 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(0x83EB20u));  // 00424D26 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x70u);  // 00424D2E divss xmm0, [esp+0x70]
    W32(c.esp + 0x14u, c.eax);  // 00424D34 mov [esp+0x14], eax
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 00424D38 movss xmm4, dword ptr [esp+0x14]
    W32(c.esp + 0x10u, c.ecx);  // 00424D3E mov [esp+0x10], ecx
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x10u));  // 00424D42 mulss xmm4, [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 00424D48 subss xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00424D4C mulss xmm1, xmm0
    c.xmm[4] = c.xmm[0];  // 00424D50 movaps xmm4, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00424D53 mulss xmm0, xmm3
    c.edx = c.esp + 0x54u;  // 00424D57 lea edx, [esp+0x54]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00424D5B movss [esp+0x3C], xmm0
    c.xmm[0] = X86Xmm{};  // 00424D61 xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00424D64 movss [esp+0x44], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00424D6A movss xmm1, dword ptr [esp+0x4C]
    Push(c, c.esi);  // 00424D70 push esi
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00424D71 mulss xmm4, xmm2
    Push(c, c.edx);  // 00424D75 push edx
    W32(c.esp + 0x48u, c.xmm[4].u[0]);  // 00424D76 movss [esp+0x48], xmm4
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00424D7C movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00424D82 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00424D88 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922B20u), 0x00424D94);  // 00424D8E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00424D94 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00424D96 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00424D9A mov edx, [eax+0x04]
    Push(c, c.ebx);  // 00424D9D push ebx
    W32(c.esp + 0x58u, c.edx);  // 00424D9E mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 00424DA2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 00424DA5 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00424DA9 push ecx
    c.edx = c.esp + 0x58u;  // 00424DAA lea edx, [esp+0x58]
    Push(c, c.edx);  // 00424DAE push edx
    Push(c, 0x59414211u);  // 00424DAF push 0x59414211
    Push(c, c.esi);  // 00424DB4 push esi
    W32(c.esp + 0x6Cu, c.eax);  // 00424DB5 mov [esp+0x6C], eax
    CallAt(c, R32(0x9224C0u), 0x00424DBF);  // 00424DB9 call [0x009224C0]
    c.esp = c.esp + 0x18u;  // 00424DBF add esp, 0x18
    c.eax = c.esp;  // 00424DC2 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00424DC4 mov [esp+0x74], esp
    W32(c.eax, c.esi);  // 00424DC8 mov [eax], esi
    CallAt(c, 0x001941E0, 0x00424DCF);  // 00424DCA call 0x001941E0
    W32(c.eax, 0x1u);  // 00424DCF mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 00424DD5 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00424DD7 mov [esp+0x74], esp
    Push(c, c.ecx);  // 00424DDB push ecx
    W32(c.eax, 0x0u);  // 00424DDC mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00424DE2 mov eax, esp
    W32(c.eax, 0x0u);  // 00424DE4 mov dword ptr [eax], 0x00
    W32(c.esp + 0x78u, c.esp);  // 00424DEA mov [esp+0x78], esp
    c.eax = 0x32AA25u;  // 00424DEE mov eax, 0x32AA25
    Push(c, c.eax);  // 00424DF3 push eax
    c.ecx = 0x59414211u;  // 00424DF4 mov ecx, 0x59414211
    Push(c, c.ecx);  // 00424DF9 push ecx
    Push(c, c.ecx);  // 00424DFA push ecx
    c.eax = c.esp;  // 00424DFB mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 00424DFD mov [esp+0x84], esp
    W32(c.eax, c.esi);  // 00424E04 mov [eax], esi
    CallAt(c, 0x0011E650, 0x00424E0B);  // 00424E06 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00424E0B add esp, 0x14
    Push(c, 0x83C66Cu);  // 00424E0E push 0x83C66C
    c.ecx = c.esp + 0x14u;  // 00424E13 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00424E1C);  // 00424E17 call 0x0011EB50
    W32(c.esp + 0x68u, 0x0u);  // 00424E1C mov dword ptr [esp+0x68], 0x00
    Push(c, 0x83AB98u);  // 00424E24 push 0x83AB98
    c.ecx = c.esp + 0x74u;  // 00424E29 lea ecx, [esp+0x74]
    CallAt(c, 0x0011EB50, 0x00424E32);  // 00424E2D call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00424E32 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 00424E3A lea eax, [esp+0x10]
    Push(c, c.eax);  // 00424E3E push eax
    c.ecx = c.esp + 0x28u;  // 00424E3F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00424E43 push ecx
    Push(c, c.esi);  // 00424E44 push esi
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 00424E45 mov byte ptr [esp+0x74], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00424E4A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00424E50 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00424E56 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00424E62);  // 00424E5C call [0x0092261C]
    c.edx = R32(c.esp + 0x30u);  // 00424E62 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00424E66 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00424E6A mov ecx, [esp+0x38]
    W32(c.esp + 0x54u, c.edx);  // 00424E6E mov [esp+0x54], edx
    Push(c, 0x0u);  // 00424E72 push 0x00
    c.edx = c.esp + 0x58u;  // 00424E74 lea edx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.eax);  // 00424E78 mov [esp+0x5C], eax
    Push(c, c.edx);  // 00424E7C push edx
    c.eax = c.esp + 0x84u;  // 00424E7D lea eax, [esp+0x84]
    Push(c, c.eax);  // 00424E84 push eax
    W32(c.esp + 0x68u, c.ecx);  // 00424E85 mov [esp+0x68], ecx
    CallAt(c, R32(0x9222F0u), 0x00424E8F);  // 00424E89 call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 00424E8F add esp, 0x18
    c.ecx = c.esp + 0x70u;  // 00424E92 lea ecx, [esp+0x70]
    c.ebp = c.eax;  // 00424E96 mov ebp, eax
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 00424E98 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x00424EA2);  // 00424E9D call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00424EA2 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 00424EA5 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.ebx);  // 00424EA9 mov [esp+0x68], ebx
    CallAt(c, 0x0011D640, 0x00424EB2);  // 00424EAD call 0x0011D640
    Push(c, 0x7F5CECu);  // 00424EB2 push 0x7F5CEC
    c.ecx = c.esp + 0x74u;  // 00424EB7 lea ecx, [esp+0x74]
    CallAt(c, 0x0011EB50, 0x00424EC0);  // 00424EBB call 0x0011EB50
    Push(c, 0x0u);  // 00424EC0 push 0x00
    c.ecx = c.esp + 0x74u;  // 00424EC2 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00424EC6 push ecx
    Push(c, c.ebp);  // 00424EC7 push ebp
    W32(c.esp + 0x74u, 0x2u);  // 00424EC8 mov dword ptr [esp+0x74], 0x02
    CallAt(c, R32(0x922548u), 0x00424ED6);  // 00424ED0 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00424ED6 add esp, 0x0C
    c.ecx = c.esp + 0x70u;  // 00424ED9 lea ecx, [esp+0x70]
    W32(c.esp + 0x68u, c.ebx);  // 00424EDD mov [esp+0x68], ebx
    CallAt(c, 0x0011D640, 0x00424EE6);  // 00424EE1 call 0x0011D640
    LoadSS(c, 0, R32(0x83EC24u));  // 00424EE6 movss xmm0, dword ptr [0x0083EC24]
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00424EEE movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00424EF4 mulss xmm1, xmm0
    Push(c, 0x0u);  // 00424EF8 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00424EFA movss [esp+0x4C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00424F00 movss xmm1, dword ptr [esp+0x44]
    Push(c, 0x0u);  // 00424F06 push 0x00
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00424F08 mulss xmm1, xmm0
    Push(c, c.edi);  // 00424F0C push edi
    c.edx = c.esp + 0x54u;  // 00424F0D lea edx, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00424F11 movss [esp+0x58], xmm1
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 00424F17 movss xmm1, dword ptr [esp+0x50]
    Push(c, c.edx);  // 00424F1D push edx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00424F1E mulss xmm1, xmm0
    Push(c, c.ebp);  // 00424F22 push ebp
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00424F23 movss [esp+0x64], xmm1
    CallAt(c, R32(0x9227B8u), 0x00424F2F);  // 00424F29 call [0x009227B8]
    Push(c, c.edi);  // 00424F2F push edi
    c.eax = c.esp + 0x54u;  // 00424F30 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00424F34 push eax
    Push(c, c.ebp);  // 00424F35 push ebp
    CallAt(c, R32(0x9227A4u), 0x00424F3C);  // 00424F36 call [0x009227A4]
    Push(c, 0x3D8CF578u);  // 00424F3C push 0x3D8CF578
    Push(c, c.esi);  // 00424F41 push esi
    CallAt(c, R32(0x9221A4u), 0x00424F48);  // 00424F42 call [0x009221A4]
    Push(c, c.edi);  // 00424F48 push edi
    CallAt(c, 0x0011E4F0, 0x00424F4E);  // 00424F49 call 0x0011E4F0
    Push(c, 0x3F800000u);  // 00424F4E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00424F58);  // 00424F53 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00424F58 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x30u;  // 00424F5D add esp, 0x30
    if (c.eax != 0) {  // 00424F62 jz 0x00424F69
        c.eax = c.eax + 0x4u;  // 00424F64 add eax, 0x04
        goto loc_00424F6B;  // 00424F67 jmp 0x00424F6B
    }
    c.eax = 0u;  // 00424F69 xor eax, eax
loc_00424F6B:
    c.esi = R32(c.eax);  // 00424F6B mov esi, [eax]
    Push(c, 0x10u);  // 00424F6D push 0x10
    CallAt(c, R32(0x922928u), 0x00424F75);  // 00424F6F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00424F75 add esp, 0x04
    if (c.eax != 0) {  // 00424F7A jz 0x00424F91
        W32(c.eax, 0x7F4A28u);  // 00424F7C mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x41E8B0u);  // 00424F82 mov dword ptr [eax+0x04], 0x41E8B0
        W32(c.eax + 0x8u, c.esi);  // 00424F89 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00424F8C mov [eax+0x0C], ebp
        goto loc_00424F93;  // 00424F8F jmp 0x00424F93
    }
    c.eax = 0u;  // 00424F91 xor eax, eax
loc_00424F93:
    Push(c, 0x0u);  // 00424F93 push 0x00
    Push(c, c.eax);  // 00424F95 push eax
    Push(c, c.esi);  // 00424F96 push esi
    Push(c, 0x0u);  // 00424F97 push 0x00
    Push(c, 0x0u);  // 00424F99 push 0x00
    Push(c, 0x0u);  // 00424F9B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00424FA3);  // 00424F9D call [0x0092216C]
    c.ecx = R32(c.esp + 0x78u);  // 00424FA3 mov ecx, [esp+0x78]
    c.esp = c.esp + 0x18u;  // 00424FA7 add esp, 0x18
    c.edi = Pop(c);  // 00424FAA pop edi
    c.esi = Pop(c);  // 00424FAB pop esi
    c.ebp = Pop(c);  // 00424FAC pop ebp
    W32(c.fs_base, c.ecx);  // 00424FAD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00424FB4 pop ebx
    c.esp = c.esp + 0x5Cu;  // 00424FB5 add esp, 0x5C
    return Ret(c);  // 00424FB8 ret
}

// BroLvl_prologue_FlakVierlingFire (004258C0): calls the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_EndOn (3 times), ScrField_vehicletype ("FlakVierling"), the script interface's Scr_RandomInt ("flak_burst"), the script interface's GScr_PlaySound ("tag_flash", "flakvierling_mf_1", "tracer_flak_single_wflash_1", "tag_flash_2" ...), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, BroLvl_prologue_WaitTill_420690, the script interface's GScr_GetTagAngles, the script interface's Scr_AnglesToForward, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, Scr_StartThread_ent_vec_str_PROLOGUE, the script interface's Scr_RandomFloat, Scr_Wait (notify hashes 0xFFFFFFFF, 0x8908B28F, 0xA05165AD, 0x43C00000, 0x3DCCCCCD, 0x3E4CCCCD, 0x3E800000, 0xF1FEA246); sets to 1 the bytes +0x18, +0xEC of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_FlakVierlingFire(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004258C0 push 0xFFFFFFFF
    Push(c, 0x33B7CCu);  // 004258C2 push 0x33B7CC
    c.eax = R32(c.fs_base);  // 004258C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004258CD push eax
    W32(c.fs_base, c.esp);  // 004258CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xD0u;  // 004258D5 sub esp, 0xD0
    Push(c, c.ebx);  // 004258DB push ebx
    Push(c, c.ebp);  // 004258DC push ebp
    Push(c, c.esi);  // 004258DD push esi
    c.esi = R32(c.esp + 0xECu);  // 004258DE mov esi, [esp+0xEC]
    Push(c, c.edi);  // 004258E5 push edi
    Push(c, 0x8908B28Fu);  // 004258E6 push 0x8908B28F
    Push(c, c.esi);  // 004258EB push esi
    CallAt(c, R32(0x9221A4u), 0x004258F2);  // 004258EC call [0x009221A4]
    Push(c, 0x2u);  // 004258F2 push 0x02
    CallAt(c, 0x0011E540, 0x004258F9);  // 004258F4 call 0x0011E540
    Push(c, 0x8908B28Fu);  // 004258F9 push 0x8908B28F
    Push(c, c.esi);  // 004258FE push esi
    CallAt(c, R32(0x922188u), 0x00425905);  // 004258FF call [0x00922188]
    Push(c, 0xA05165ADu);  // 00425905 push 0xA05165AD
    Push(c, c.esi);  // 0042590A push esi
    CallAt(c, R32(0x922188u), 0x00425911);  // 0042590B call [0x00922188]
    Push(c, 0x6730AE8u);  // 00425911 push 0x6730AE8
    Push(c, c.esi);  // 00425916 push esi
    CallAt(c, R32(0x922188u), 0x0042591D);  // 00425917 call [0x00922188]
    c.esp = c.esp + 0x24u;  // 0042591D add esp, 0x24
    c.ebx = 0u;  // 00425920 xor ebx, ebx
    Push(c, c.ebx);  // 00425922 push ebx
    c.ecx = c.esp + 0x18u;  // 00425923 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x5u);  // 00425927 mov dword ptr [esp+0x28], 0x05
    W32(c.esp + 0x24u, 0xFu);  // 0042592F mov dword ptr [esp+0x24], 0x0F
    CallAt(c, 0x0011D5D0, 0x0042593C);  // 00425937 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 0042593C movss xmm0, dword ptr [0x00922EB8]
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00425944 mov al, byte ptr [0x00922ED0]
    Push(c, 0x7F5DCCu);  // 00425949 push 0x7F5DCC
    Push(c, c.ecx);  // 0042594E push ecx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0042594F movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00425955 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0042595B movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 00425961 movss xmm0, dword ptr [0x0083EBF8]
    W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 00425969 mov byte ptr [esp+0x20], al
    c.eax = c.esp;  // 0042596D mov eax, esp
    W32(c.esp + 0xF0u, c.ebx);  // 0042596F mov [esp+0xF0], ebx
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00425976 movss [esp+0x98], xmm0
    W32(c.esp + 0x30u, c.esp);  // 0042597F mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00425983 mov [eax], esi
    CallAt(c, 0x0018EC80, 0x0042598A);  // 00425985 call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 0042598A add esp, 0x04
    Push(c, c.eax);  // 0042598D push eax
    CallAt(c, 0x0011D7C0, 0x00425993);  // 0042598E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00425993 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00425998 jz 0x004259AF
        W8(c.esp + 0x18u, uint8_t(0x1u));  // 0042599A mov byte ptr [esp+0x18], 0x01
        W32(c.esp + 0x24u, 0x7u);  // 0042599F mov dword ptr [esp+0x24], 0x07
        W32(c.esp + 0x20u, 0x14u);  // 004259A7 mov dword ptr [esp+0x20], 0x14
    }
    Push(c, c.ebx);  // 004259AF push ebx
    c.ecx = c.esp + 0x14u;  // 004259B0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x004259B9);  // 004259B4 call 0x0011D5D0
    Push(c, 0x7F5DC0u);  // 004259B9 push 0x7F5DC0
    c.ecx = c.esp + 0x20u;  // 004259BE lea ecx, [esp+0x20]
    W8(c.esp + 0xECu, uint8_t(0x1u));  // 004259C2 mov byte ptr [esp+0xEC], 0x01
    CallAt(c, 0x0011EB50, 0x004259CF);  // 004259CA call 0x0011EB50
    c.ecx = R32(c.esp + 0xF4u);  // 004259CF mov ecx, [esp+0xF4]
    W8(c.esp + 0xE8u, uint8_t(0x2u));  // 004259D6 mov byte ptr [esp+0xE8], 0x02
    W32(c.esp + 0x28u, c.ecx);  // 004259DE mov [esp+0x28], ecx
loc_004259E2:
    c.edx = R32(c.esp + 0x20u);  // 004259E2 mov edx, [esp+0x20]
    Push(c, c.edx);  // 004259E6 push edx
    CallAt(c, R32(0x92222Cu), 0x004259ED);  // 004259E7 call [0x0092222C]
    c.ecx = R32(c.esp + 0x28u);  // 004259ED mov ecx, [esp+0x28]
    c.eax = c.eax + c.ecx;  // 004259F1 add eax, ecx
    c.ecx = 0u;  // 004259F3 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004259F5 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004259FA setnle cl
    if (c.ecx == 0) goto loc_00425E9E;  // 004259FF jz 0x00425E9E
    c.edx = R32(c.esp + 0x90u);  // 00425A05 mov edx, [esp+0x90]
    W32(c.esp + 0x8Cu, c.edx);  // 00425A0C mov [esp+0x8C], edx
    W32(c.esp + 0x34u, c.eax);  // 00425A13 mov [esp+0x34], eax
loc_00425A17:
    ua = c.ebx;
    c.ecx = c.esp + 0x14u;  // 00425A19 lea ecx, [esp+0x14]
    if (ua == 0) {  // 00425A1D jnz 0x00425A5D
        Push(c, 0x8389C0u);  // 00425A1F push 0x8389C0
        CallAt(c, 0x0011DD20, 0x00425A29);  // 00425A24 call 0x0011DD20
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 00425A29 mov al, byte ptr [esp+0x18]
        ua = (c.eax & 0xFF);
        c.ecx = c.esp + 0x10u;  // 00425A2F lea ecx, [esp+0x10]
        if (ua != 0) {  // 00425A33 jz 0x00425A49
            Push(c, 0x7F5DACu);  // 00425A35 push 0x7F5DAC
            CallAt(c, 0x0011DD20, 0x00425A3F);  // 00425A3A call 0x0011DD20
            c.ebx = 0x2u;  // 00425A3F mov ebx, 0x02
            goto loc_00425AD1;  // 00425A44 jmp 0x00425AD1
        }
        Push(c, 0x7F5D90u);  // 00425A49 push 0x7F5D90
        CallAt(c, 0x0011DD20, 0x00425A53);  // 00425A4E call 0x0011DD20
        c.ebx = 0x1u;  // 00425A53 mov ebx, 0x01
        goto loc_00425B4E;  // 00425A58 jmp 0x00425B4E
    }
    if (c.ebx == 0x1u) {  // 00425A60 jnz 0x00425A81
        Push(c, 0x8389A4u);  // 00425A62 push 0x8389A4
        CallAt(c, 0x0011DD20, 0x00425A6C);  // 00425A67 call 0x0011DD20
        Push(c, 0x7F5D74u);  // 00425A6C push 0x7F5D74
        c.ecx = c.esp + 0x14u;  // 00425A71 lea ecx, [esp+0x14]
        CallAt(c, 0x0011DD20, 0x00425A7A);  // 00425A75 call 0x0011DD20
        c.ebx = 0x2u;  // 00425A7A mov ebx, 0x02
        goto loc_00425AD1;  // 00425A7F jmp 0x00425AD1
    }
    if (c.ebx == 0x2u) {  // 00425A84 jnz 0x00425AB7
        Push(c, 0x8389B0u);  // 00425A86 push 0x8389B0
        CallAt(c, 0x0011DD20, 0x00425A90);  // 00425A8B call 0x0011DD20
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 00425A90 mov al, byte ptr [esp+0x18]
        ua = (c.eax & 0xFF);
        c.ecx = c.esp + 0x10u;  // 00425A96 lea ecx, [esp+0x10]
        if (ua != 0) {  // 00425A9A jz 0x00425AA3
            Push(c, 0x7F5D60u);  // 00425A9C push 0x7F5D60
            goto loc_00425ACA;  // 00425AA1 jmp 0x00425ACA
        }
        Push(c, 0x7F5D40u);  // 00425AA3 push 0x7F5D40
        CallAt(c, 0x0011DD20, 0x00425AAD);  // 00425AA8 call 0x0011DD20
        c.ebx = 0x3u;  // 00425AAD mov ebx, 0x03
        goto loc_00425B4E;  // 00425AB2 jmp 0x00425B4E
    }
    Push(c, 0x838994u);  // 00425AB7 push 0x838994
    CallAt(c, 0x0011DD20, 0x00425AC1);  // 00425ABC call 0x0011DD20
    Push(c, 0x7F5D20u);  // 00425AC1 push 0x7F5D20
    c.ecx = c.esp + 0x14u;  // 00425AC6 lea ecx, [esp+0x14]
loc_00425ACA:
    CallAt(c, 0x0011DD20, 0x00425ACF);  // 00425ACA call 0x0011DD20
    c.ebx = 0u;  // 00425ACF xor ebx, ebx
loc_00425AD1:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 00425AD1 mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) goto loc_00425B4E;  // 00425AD7 jz 0x00425B4E
    Push(c, 0x7F5D0Cu);  // 00425AD9 push 0x7F5D0C
    c.ecx = c.esp + 0x30u;  // 00425ADE lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00425AE7);  // 00425AE2 call 0x0011EB50
    Push(c, 0x0u);  // 00425AE7 push 0x00
    Push(c, 0x0u);  // 00425AE9 push 0x00
    Push(c, 0x0u);  // 00425AEB push 0x00
    c.eax = c.esp + 0x38u;  // 00425AED lea eax, [esp+0x38]
    Push(c, c.eax);  // 00425AF1 push eax
    Push(c, c.esi);  // 00425AF2 push esi
    W8(c.esp + 0xFCu, uint8_t(0x3u));  // 00425AF3 mov byte ptr [esp+0xFC], 0x03
    CallAt(c, R32(0x9221DCu), 0x00425B01);  // 00425AFB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00425B01 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 00425B04 lea ecx, [esp+0x2C]
    W8(c.esp + 0xE8u, uint8_t(0x2u));  // 00425B08 mov byte ptr [esp+0xE8], 0x02
    CallAt(c, 0x0011D640, 0x00425B15);  // 00425B10 call 0x0011D640
    Push(c, 0x10u);  // 00425B15 push 0x10
    CallAt(c, R32(0x922928u), 0x00425B1D);  // 00425B17 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00425B1D add esp, 0x04
    if (c.eax != 0) {  // 00425B22 jz 0x00425B39
        W32(c.eax, 0x7F4A1Cu);  // 00425B24 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x41A570u);  // 00425B2A mov dword ptr [eax+0x04], 0x41A570
        W32(c.eax + 0x8u, c.esi);  // 00425B31 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00425B34 mov [eax+0x0C], ebx
        goto loc_00425B3B;  // 00425B37 jmp 0x00425B3B
    }
    c.eax = 0u;  // 00425B39 xor eax, eax
loc_00425B3B:
    Push(c, 0x0u);  // 00425B3B push 0x00
    Push(c, c.eax);  // 00425B3D push eax
    Push(c, c.esi);  // 00425B3E push esi
    Push(c, 0x0u);  // 00425B3F push 0x00
    Push(c, 0x0u);  // 00425B41 push 0x00
    Push(c, 0x0u);  // 00425B43 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00425B4B);  // 00425B45 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00425B4B add esp, 0x18
loc_00425B4E:
    Push(c, 0x0u);  // 00425B4E push 0x00
    Push(c, 0x0u);  // 00425B50 push 0x00
    Push(c, 0x0u);  // 00425B52 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00425B54 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00425B58 push ecx
    Push(c, c.esi);  // 00425B59 push esi
    CallAt(c, R32(0x9221DCu), 0x00425B60);  // 00425B5A call [0x009221DC]
    c.edx = c.esp + 0xD0u;  // 00425B60 lea edx, [esp+0xD0]
    Push(c, c.esi);  // 00425B67 push esi
    Push(c, c.edx);  // 00425B68 push edx
    CallAt(c, R32(0x922B20u), 0x00425B6F);  // 00425B69 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00425B6F mov ecx, [eax]
    W32(c.esp + 0xB4u, c.ecx);  // 00425B71 mov [esp+0xB4], ecx
    c.edx = R32(c.eax + 0x4u);  // 00425B78 mov edx, [eax+0x04]
    Push(c, 0x43C00000u);  // 00425B7B push 0x43C00000
    c.ecx = c.esp + 0xB8u;  // 00425B80 lea ecx, [esp+0xB8]
    Push(c, c.ecx);  // 00425B87 push ecx
    W32(c.esp + 0xC0u, c.edx);  // 00425B88 mov [esp+0xC0], edx
    c.eax = R32(c.eax + 0x8u);  // 00425B8F mov eax, [eax+0x08]
    Push(c, 0x3DCCCCCDu);  // 00425B92 push 0x3DCCCCCD
    Push(c, 0x3E4CCCCDu);  // 00425B97 push 0x3E4CCCCD
    W32(c.esp + 0xCCu, c.eax);  // 00425B9C mov [esp+0xCC], eax
    CallAt(c, R32(0x922444u), 0x00425BA9);  // 00425BA3 call [0x00922444]
    Push(c, 0x3E800000u);  // 00425BA9 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x00425BB4);  // 00425BAE call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0xBCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00425BB4 fadd [esp+0xBC]
    FstpF(c, c.esp + 0xA8u);  // 00425BBB fstp [esp+0xA8]
    c.edx = R32(c.esp + 0xA8u);  // 00425BC2 mov edx, [esp+0xA8]
    Push(c, c.edx);  // 00425BC9 push edx
    CallAt(c, 0x0011E4F0, 0x00425BCF);  // 00425BCA call 0x0011E4F0
    Push(c, 0x64u);  // 00425BCF push 0x64
    CallAt(c, R32(0x92222Cu), 0x00425BD7);  // 00425BD1 call [0x0092222C]
    c.esp = c.esp + 0x38u;  // 00425BD7 add esp, 0x38
    if (int32_t(c.eax) >= int32_t(0x50u)) goto loc_00425E94;  // 00425BDD jnl 0x00425E94
    Push(c, c.esi);  // 00425BE3 push esi
    CallAt(c, 0x0011DB20, 0x00425BE9);  // 00425BE4 call 0x0011DB20
    c.edi = c.eax;  // 00425BE9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00425BEB add esp, 0x04
    if (c.edi == 0) {  // 00425BF0 jnz 0x00425BF7
        c.edi = 0x922E94u;  // 00425BF2 mov edi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 00425BF7 push 0xF1FEA246
    c.ecx = c.edi;  // 00425BFC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00425C03);  // 00425BFE call 0x0011DB70
    if (c.eax == 0) {  // 00425C05 jnz 0x00425C27
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00425C07 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x94u, uint8_t((c.eax & 0xFF)));  // 00425C0C mov byte ptr [esp+0x94], al
        c.ecx = R32(c.esp + 0x94u);  // 00425C13 mov ecx, [esp+0x94]
        Push(c, c.ecx);  // 00425C1A push ecx
        Push(c, 0xF1FEA246u);  // 00425C1B push 0xF1FEA246
        c.ecx = c.edi;  // 00425C20 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00425C27);  // 00425C22 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00425CCF;  // 00425C2A jz 0x00425CCF
    c.eax = R32(0x921CBCu);  // 00425C30 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00425C37 jz 0x00425C3E
        c.ebp = c.eax + 0x4u;  // 00425C39 lea ebp, [eax+0x04]
        goto loc_00425C40;  // 00425C3C jmp 0x00425C40
    }
    c.ebp = 0u;  // 00425C3E xor ebp, ebp
loc_00425C40:
    Push(c, c.ecx);  // 00425C40 push ecx
    c.edx = c.esp + 0x20u;  // 00425C41 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00425C45 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00425C47 mov [esp+0x34], esp
    Push(c, c.edx);  // 00425C4B push edx
    CallAt(c, 0x0011D5E0, 0x00425C51);  // 00425C4C call 0x0011D5E0
    Push(c, c.esi);  // 00425C51 push esi
    W8(c.esp + 0xF0u, uint8_t(0x4u));  // 00425C52 mov byte ptr [esp+0xF0], 0x04
    CallAt(c, 0x0011DB20, 0x00425C5F);  // 00425C5A call 0x0011DB20
    c.edi = c.eax;  // 00425C5F mov edi, eax
    c.esp = c.esp + 0x4u;  // 00425C61 add esp, 0x04
    if (c.edi == 0) {  // 00425C66 jnz 0x00425C6D
        c.edi = 0x922E94u;  // 00425C68 mov edi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 00425C6D push 0x726AFFB
    c.ecx = c.edi;  // 00425C72 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00425C79);  // 00425C74 call 0x0011DB70
    if (c.eax == 0) {  // 00425C7B jnz 0x00425C8A
        Push(c, c.eax);  // 00425C7D push eax
        Push(c, 0x726AFFBu);  // 00425C7E push 0x726AFFB
        c.ecx = c.edi;  // 00425C83 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00425C8A);  // 00425C85 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00425C8A mov eax, [eax]
    Push(c, c.eax);  // 00425C8C push eax
    c.ecx = c.esp + 0xD0u;  // 00425C8D lea ecx, [esp+0xD0]
    Push(c, c.ecx);  // 00425C94 push ecx
    CallAt(c, R32(0x922B20u), 0x00425C9B);  // 00425C95 call [0x00922B20]
    Push(c, c.ecx);  // 00425C9B push ecx
    c.ecx = R32(c.eax);  // 00425C9C mov ecx, [eax]
    c.edx = c.esp;  // 00425C9E mov edx, esp
    W32(c.edx, c.ecx);  // 00425CA0 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00425CA2 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00425CA5 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00425CA8 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00425CAB push ecx
    c.ecx = R32(c.ebp);  // 00425CAC mov ecx, [ebp]
    W32(c.edx + 0x8u, c.eax);  // 00425CAF mov [edx+0x08], eax
    c.eax = c.esp;  // 00425CB2 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00425CB4 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 00425CB8 mov [eax], ecx
    W8(c.esp + 0xFCu, uint8_t(0x2u));  // 00425CBA mov byte ptr [esp+0xFC], 0x02
    CallAt(c, 0x00420690, 0x00425CC7);  // 00425CC2 call 0x00420690
    c.esp = c.esp + 0x14u;  // 00425CC7 add esp, 0x14
    goto loc_00425E94;  // 00425CCA jmp 0x00425E94
loc_00425CCF:
    LoadSS(c, 0, R32(0x922EB8u));  // 00425CCF movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x14u;  // 00425CD7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00425CDB push edx
    c.eax = c.esp + 0x48u;  // 00425CDC lea eax, [esp+0x48]
    Push(c, c.eax);  // 00425CE0 push eax
    Push(c, c.esi);  // 00425CE1 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00425CE2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00425CE8 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00425CEE movss [esp+0x58], xmm0
    CallAt(c, R32(0x922620u), 0x00425CFA);  // 00425CF4 call [0x00922620]
    c.ecx = R32(c.esp + 0x50u);  // 00425CFA mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 00425CFE mov edx, [esp+0x54]
    LoadSS(c, 0, R32(0x922EB8u));  // 00425D02 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x58u);  // 00425D0A mov eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.ecx);  // 00425D0E mov [esp+0x5C], ecx
    c.ecx = c.esp + 0x5Cu;  // 00425D12 lea ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.edx);  // 00425D16 mov [esp+0x60], edx
    Push(c, c.ecx);  // 00425D1A push ecx
    c.edx = c.esp + 0x48u;  // 00425D1B lea edx, [esp+0x48]
    Push(c, c.edx);  // 00425D1F push edx
    W32(c.esp + 0x6Cu, c.eax);  // 00425D20 mov [esp+0x6C], eax
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00425D24 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00425D2A movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00425D30 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922290u), 0x00425D3C);  // 00425D36 call [0x00922290]
    c.eax = R32(c.esp + 0x4Cu);  // 00425D3C mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 00425D40 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 00425D44 mov edx, [esp+0x54]
    Push(c, 0x7D0u);  // 00425D48 push 0x7D0
    W32(c.esp + 0x94u, c.eax);  // 00425D4D mov [esp+0x94], eax
    W32(c.esp + 0x98u, c.ecx);  // 00425D54 mov [esp+0x98], ecx
    W32(c.esp + 0x9Cu, c.edx);  // 00425D5B mov [esp+0x9C], edx
    CallAt(c, R32(0x92222Cu), 0x00425D68);  // 00425D62 call [0x0092222C]
    LoadSS(c, 1, R32(c.esp + 0x9Cu));  // 00425D68 movss xmm1, dword ptr [esp+0x9C]
    c.eax = c.eax + 0xBB8u;  // 00425D71 add eax, 0xBB8
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00425D76 cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00425D7A mulss xmm1, xmm0
    W32(c.esp + 0xA0u, c.xmm[1].u[0]);  // 00425D7E movss [esp+0xA0], xmm1
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 00425D87 movss xmm1, dword ptr [esp+0x98]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00425D90 mulss xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 00425D94 movss [esp+0x74], xmm1
    LoadSS(c, 1, R32(c.esp + 0x94u));  // 00425D9A movss xmm1, dword ptr [esp+0x94]
    c.eax = c.esp + 0xECu;  // 00425DA3 lea eax, [esp+0xEC]
    Push(c, c.esi);  // 00425DAA push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00425DAB mulss xmm1, xmm0
    Push(c, c.eax);  // 00425DAF push eax
    W32(c.esp + 0xD0u, c.xmm[1].u[0]);  // 00425DB0 movss [esp+0xD0], xmm1
    CallAt(c, R32(0x922B20u), 0x00425DBF);  // 00425DB9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00425DBF mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00425DC1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00425DC4 mov eax, [eax+0x08]
    W32(c.esp + 0x88u, c.eax);  // 00425DC7 mov [esp+0x88], eax
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 00425DCE movss xmm0, dword ptr [esp+0x88]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xA8u));  // 00425DD7 addss xmm0, [esp+0xA8]
    W32(c.esp + 0x80u, c.ecx);  // 00425DE0 mov [esp+0x80], ecx
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 00425DE7 movss xmm2, dword ptr [esp+0x80]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0xD0u));  // 00425DF0 addss xmm2, [esp+0xD0]
    W32(c.esp + 0x84u, c.edx);  // 00425DF9 mov [esp+0x84], edx
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 00425E00 movss xmm1, dword ptr [esp+0x84]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x7Cu));  // 00425E09 addss xmm1, [esp+0x7C]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00425E0F movss [esp+0x94], xmm0
    c.eax = R32(c.esp + 0x94u);  // 00425E18 mov eax, [esp+0x94]
    W32(c.esp + 0xCCu, c.eax);  // 00425E1F mov [esp+0xCC], eax
    c.eax = R32(0x921CBCu);  // 00425E26 mov eax, [0x00921CBC]
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 00425E2B movss [esp+0x8C], xmm2
    c.ecx = R32(c.esp + 0x8Cu);  // 00425E34 mov ecx, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00425E3B movss [esp+0x90], xmm1
    c.edx = R32(c.esp + 0x90u);  // 00425E44 mov edx, [esp+0x90]
    c.esp = c.esp + 0x20u;  // 00425E4B add esp, 0x20
    ua = c.eax;
    W32(c.esp + 0xA4u, c.ecx);  // 00425E50 mov [esp+0xA4], ecx
    W32(c.esp + 0xA8u, c.edx);  // 00425E57 mov [esp+0xA8], edx
    if (ua != 0) {  // 00425E5E jz 0x00425E65
        c.ecx = c.eax + 0x4u;  // 00425E60 lea ecx, [eax+0x04]
        goto loc_00425E67;  // 00425E63 jmp 0x00425E67
    }
    c.ecx = 0u;  // 00425E65 xor ecx, ecx
loc_00425E67:
    c.edx = c.esp + 0x1Cu;  // 00425E67 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00425E6B push edx
    c.eax = c.esp + 0xA8u;  // 00425E6C lea eax, [esp+0xA8]
    Push(c, c.eax);  // 00425E73 push eax
    Push(c, c.ecx);  // 00425E74 push ecx
    c.ecx = R32(c.ecx);  // 00425E75 mov ecx, [ecx]
    c.eax = c.esp;  // 00425E77 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00425E79 mov [esp+0x3C], esp
    Push(c, 0x420690u);  // 00425E7D push 0x420690
    Push(c, 0x0u);  // 00425E82 push 0x00
    Push(c, 0x0u);  // 00425E84 push 0x00
    Push(c, 0x0u);  // 00425E86 push 0x00
    Push(c, 0x0u);  // 00425E88 push 0x00
    W32(c.eax, c.ecx);  // 00425E8A mov [eax], ecx
    CallAt(c, 0x0045B780, 0x00425E91);  // 00425E8C call 0x0045B780
    c.esp = c.esp + 0x20u;  // 00425E91 add esp, 0x20
loc_00425E94:
    W32(c.esp + 0x34u, R32(c.esp + 0x34u) - 1u);  // 00425E94 dec [esp+0x34]
    if (R32(c.esp + 0x34u) != 0) goto loc_00425A17;  // 00425E98 jnz 0x00425A17
loc_00425E9E:
    c.edx = R32(c.esp + 0xF8u);  // 00425E9E mov edx, [esp+0xF8]
    Push(c, c.edx);  // 00425EA5 push edx
    CallAt(c, R32(0x922230u), 0x00425EAC);  // 00425EA6 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00425EAC fld [esp+0x2C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00425EB0 fadd st0, st1
    FstpF(c, c.esp);  // 00425EB2 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00425EB5 fstp st0
    CallAt(c, 0x0011E4F0, 0x00425EBC);  // 00425EB7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00425EBC add esp, 0x04
    goto loc_004259E2;  // 00425EBF jmp 0x004259E2
}

// BroLvl_prologue_EndOn_ScrIface_Jump9E8_script_origin (00425ED0): calls the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTime (2 times), the script interface's Scr_RandomInt (2 times), the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_SetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_LinkTo, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's Scr_RandomFloat, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Unlink, the script interface's GScr_GetTime, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Delete, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set; in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_ScrIface_Jump9E8_script_origin(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00425ED0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00425ED6 push 0xFFFFFFFF
    Push(c, 0x33B7E1u);  // 00425ED8 push 0x33B7E1
    Push(c, c.eax);  // 00425EDD push eax
    W32(c.fs_base, c.esp);  // 00425EDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8Cu;  // 00425EE5 sub esp, 0x8C
    Push(c, c.ebx);  // 00425EEB push ebx
    Push(c, c.ebp);  // 00425EEC push ebp
    Push(c, c.esi);  // 00425EED push esi
    Push(c, c.edi);  // 00425EEE push edi
    c.edi = R32(c.esp + 0xACu);  // 00425EEF mov edi, [esp+0xAC]
    Push(c, 0x6730AE8u);  // 00425EF6 push 0x6730AE8
    Push(c, c.edi);  // 00425EFB push edi
    CallAt(c, R32(0x922188u), 0x00425F02);  // 00425EFC call [0x00922188]
    Push(c, c.edi);  // 00425F02 push edi
    CallAt(c, 0x0011DB20, 0x00425F08);  // 00425F03 call 0x0011DB20
    c.esi = c.eax;  // 00425F08 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00425F0A add esp, 0x0C
    if (c.esi == 0) {  // 00425F0F jnz 0x00425F16
        c.esi = 0x922E94u;  // 00425F11 mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 00425F16 push 0xF1FEA246
    c.ecx = c.esi;  // 00425F1B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00425F22);  // 00425F1D call 0x0011DB70
    if (c.eax == 0) {  // 00425F24 jnz 0x00425F40
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00425F26 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00425F2B mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 00425F2F mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 00425F33 push ecx
        Push(c, 0xF1FEA246u);  // 00425F34 push 0xF1FEA246
        c.ecx = c.esi;  // 00425F39 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00425F40);  // 00425F3B call 0x0011EA10
    }
    Push(c, 0x83AB88u);  // 00425F40 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00425F45 lea ecx, [esp+0x14]
    W8(c.eax, uint8_t(0x1u));  // 00425F49 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00425F51);  // 00425F4C call 0x0011EB50
    c.edx = c.esp + 0x78u;  // 00425F51 lea edx, [esp+0x78]
    Push(c, c.edi);  // 00425F55 push edi
    Push(c, c.edx);  // 00425F56 push edx
    W32(c.esp + 0xACu, 0x0u);  // 00425F57 mov dword ptr [esp+0xAC], 0x00
    CallAt(c, R32(0x922B20u), 0x00425F68);  // 00425F62 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00425F68 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00425F6A mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00425F6E mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00425F71 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00425F75 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00425F78 push 0x00
    c.ecx = c.esp + 0x24u;  // 00425F7A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00425F7E push ecx
    c.edx = c.esp + 0x20u;  // 00425F7F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00425F83 push edx
    W32(c.esp + 0x34u, c.eax);  // 00425F84 mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x00425F8E);  // 00425F88 call [0x009222F0]
    Push(c, c.edi);  // 00425F8E push edi
    c.ebx = c.eax;  // 00425F8F mov ebx, eax
    CallAt(c, 0x0011DB20, 0x00425F96);  // 00425F91 call 0x0011DB20
    c.esi = c.eax;  // 00425F96 mov esi, eax
    c.esp = c.esp + 0x18u;  // 00425F98 add esp, 0x18
    if (c.esi == 0) {  // 00425F9D jnz 0x00425FA4
        c.esi = 0x922E94u;  // 00425F9F mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 00425FA4 push 0x726AFFB
    c.ecx = c.esi;  // 00425FA9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00425FB0);  // 00425FAB call 0x0011DB70
    if (c.eax == 0) {  // 00425FB2 jnz 0x00425FC1
        Push(c, c.eax);  // 00425FB4 push eax
        Push(c, 0x726AFFBu);  // 00425FB5 push 0x726AFFB
        c.ecx = c.esi;  // 00425FBA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00425FC1);  // 00425FBC call 0x0011EA10
    }
    c.ecx = c.esp + 0x10u;  // 00425FC1 lea ecx, [esp+0x10]
    W32(c.eax, c.ebx);  // 00425FC5 mov [eax], ebx
    W32(c.esp + 0xA4u, 0xFFFFFFFFu);  // 00425FC7 mov dword ptr [esp+0xA4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00425FD7);  // 00425FD2 call 0x0011D640
    c.eax = R32(c.esp + 0xB8u);  // 00425FD7 mov eax, [esp+0xB8]
    W32(c.esp + 0x10u, c.eax);  // 00425FDE mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00425FE2 movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00425FEF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00426351;  // 00425FF3 jnp 0x00426351
    c.ecx = R32(c.esp + 0xB4u);  // 00425FF9 mov ecx, [esp+0xB4]
    W32(c.esp + 0x10u, c.ecx);  // 00426000 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00426004 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 0042600A mulss xmm0, [0x0083EB9C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00426012 movss [esp+0x10], xmm0
    CallAt(c, R32(0x9223C4u), 0x0042601E);  // 00426018 call [0x009223C4]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042601E cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00426022 addss xmm0, [esp+0x10]
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00426028 cvttss2si ebp, xmm0
    CallAt(c, R32(0x9223C4u), 0x00426032);  // 0042602C call [0x009223C4]
    if (int32_t(c.eax) >= int32_t(c.ebp)) goto loc_00426312;  // 00426034 jnl 0x00426312
    LoadSS(c, 0, R32(0x83EB20u));  // 0042603A movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xB8u);  // 00426042 subss xmm0, [esp+0xB8]
    c.ebx = R32(c.esp + 0xB0u);  // 0042604B mov ebx, [esp+0xB0]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00426052 movss [esp+0x10], xmm0
    goto loc_00426060;  // 00426058 jmp 0x00426060
loc_00426060:
    Push(c, 0x400u);  // 00426060 push 0x400
    CallAt(c, R32(0x92222Cu), 0x0042606B);  // 00426065 call [0x0092222C]
    c.eax = c.eax + 0x200u;  // 0042606B add eax, 0x200
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00426070 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00426074 mulss xmm0, [esp+0x14]
    Push(c, 0xB4u);  // 0042607A push 0xB4
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0042607F movss [esp+0x1C], xmm0
    CallAt(c, R32(0x92222Cu), 0x0042608B);  // 00426085 call [0x0092222C]
    c.eax = c.eax + 0x5Au;  // 0042608B add eax, 0x5A
    c.edx = c.esp + 0x8Cu;  // 0042608E lea edx, [esp+0x8C]
    Push(c, c.ebx);  // 00426095 push ebx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00426096 cvtsi2ss xmm0, eax
    Push(c, c.edx);  // 0042609A push edx
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0042609B movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922BA0u), 0x004260AA);  // 004260A4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004260AA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004260AC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004260AF mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 004260B2 mov [esp+0x64], ecx
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 004260B6 movss xmm0, dword ptr [esp+0x64]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004260BC movss [esp+0x7C], xmm0
    W32(c.esp + 0x68u, c.edx);  // 004260C2 mov [esp+0x68], edx
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 004260C6 movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x8Cu));  // 004260CC addss xmm0, [esp+0x8C]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004260D5 movss [esp+0x80], xmm0
    c.ecx = c.esp + 0x7Cu;  // 004260DE lea ecx, [esp+0x7C]
    W32(c.esp + 0x6Cu, c.eax);  // 004260E2 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 004260E6 movss xmm0, dword ptr [esp+0x6C]
    Push(c, c.ecx);  // 004260EC push ecx
    c.edx = c.esp + 0x44u;  // 004260ED lea edx, [esp+0x44]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004260F1 movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004260FA movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00426102 push edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00426103 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00426109 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0042610F movss [esp+0x50], xmm0
    CallAt(c, R32(0x922290u), 0x0042611B);  // 00426115 call [0x00922290]
    c.eax = R32(c.esp + 0x48u);  // 0042611B mov eax, [esp+0x48]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0042611F movss xmm0, dword ptr [esp+0x2C]
    c.ecx = R32(c.esp + 0x4Cu);  // 00426125 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 00426129 mov edx, [esp+0x50]
    W32(c.esp + 0x78u, c.eax);  // 0042612D mov [esp+0x78], eax
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 00426131 movss xmm1, dword ptr [esp+0x78]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00426137 mulss xmm1, xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0042613B movss [esp+0x54], xmm1
    W32(c.esp + 0x7Cu, c.ecx);  // 00426141 mov [esp+0x7C], ecx
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 00426145 movss xmm1, dword ptr [esp+0x7C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042614B mulss xmm1, xmm0
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0042614F movss [esp+0x58], xmm1
    W32(c.esp + 0x80u, c.edx);  // 00426155 mov [esp+0x80], edx
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 0042615C movss xmm1, dword ptr [esp+0x80]
    c.eax = c.esp + 0xA8u;  // 00426165 lea eax, [esp+0xA8]
    Push(c, c.ebx);  // 0042616C push ebx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042616D mulss xmm1, xmm0
    Push(c, c.eax);  // 00426171 push eax
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00426172 movss [esp+0x64], xmm1
    CallAt(c, R32(0x922B20u), 0x0042617E);  // 00426178 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042617E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00426180 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00426183 mov eax, [eax+0x08]
    W32(c.esp + 0x68u, c.ecx);  // 00426186 mov [esp+0x68], ecx
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0042618A movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x5Cu));  // 00426190 addss xmm0, [esp+0x5C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00426196 movss [esp+0x38], xmm0
    W32(c.esp + 0x6Cu, c.edx);  // 0042619C mov [esp+0x6C], edx
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 004261A0 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 004261A6 addss xmm0, [esp+0x60]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004261AC movss [esp+0x3C], xmm0
    W32(c.esp + 0x70u, c.eax);  // 004261B2 mov [esp+0x70], eax
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 004261B6 movss xmm0, dword ptr [esp+0x70]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 004261BC addss xmm0, [esp+0x64]
    Push(c, c.edi);  // 004261C2 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004261C3 movss [esp+0x44], xmm0
    CallAt(c, 0x0011DB20, 0x004261CE);  // 004261C9 call 0x0011DB20
    c.esi = c.eax;  // 004261CE mov esi, eax
    c.esp = c.esp + 0x24u;  // 004261D0 add esp, 0x24
    if (c.esi == 0) {  // 004261D5 jnz 0x004261DC
        c.esi = 0x922E94u;  // 004261D7 mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 004261DC push 0x726AFFB
    c.ecx = c.esi;  // 004261E1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004261E8);  // 004261E3 call 0x0011DB70
    if (c.eax == 0) {  // 004261EA jnz 0x004261F9
        Push(c, c.eax);  // 004261EC push eax
        Push(c, 0x726AFFBu);  // 004261ED push 0x726AFFB
        c.ecx = c.esi;  // 004261F2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004261F9);  // 004261F4 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x18u);  // 004261F9 mov edx, [esp+0x18]
    c.eax = R32(c.eax);  // 004261FD mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004261FF sub esp, 0x0C
    c.ecx = c.esp;  // 00426202 mov ecx, esp
    W32(c.ecx, c.edx);  // 00426204 mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 00426206 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.edx);  // 0042620A mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0042620D mov edx, [esp+0x2C]
    Push(c, c.eax);  // 00426211 push eax
    W32(c.ecx + 0x8u, c.edx);  // 00426212 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0042621B);  // 00426215 call [0x00922B24]
    Push(c, c.edi);  // 0042621B push edi
    CallAt(c, 0x0011DB20, 0x00426221);  // 0042621C call 0x0011DB20
    c.esi = c.eax;  // 00426221 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00426223 add esp, 0x14
    if (c.esi == 0) {  // 00426228 jnz 0x0042622F
        c.esi = 0x922E94u;  // 0042622A mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 0042622F push 0x726AFFB
    c.ecx = c.esi;  // 00426234 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0042623B);  // 00426236 call 0x0011DB70
    if (c.eax == 0) {  // 0042623D jnz 0x0042624C
        Push(c, c.eax);  // 0042623F push eax
        Push(c, 0x726AFFBu);  // 00426240 push 0x726AFFB
        c.ecx = c.esi;  // 00426245 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042624C);  // 00426247 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0042624C mov ecx, [eax]
    Push(c, c.ebx);  // 0042624E push ebx
    Push(c, c.ecx);  // 0042624F push ecx
    CallAt(c, R32(0x9224FCu), 0x00426256);  // 00426250 call [0x009224FC]
    c.xmm[0] = X86Xmm{};  // 00426256 xorps xmm0, xmm0
    Push(c, c.edi);  // 00426259 push edi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0042625A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00426260 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00426266 movss [esp+0x38], xmm0
    CallAt(c, 0x0011DB20, 0x00426271);  // 0042626C call 0x0011DB20
    c.esi = c.eax;  // 00426271 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00426273 add esp, 0x0C
    if (c.esi == 0) {  // 00426278 jnz 0x0042627F
        c.esi = 0x922E94u;  // 0042627A mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 0042627F push 0x726AFFB
    c.ecx = c.esi;  // 00426284 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0042628B);  // 00426286 call 0x0011DB70
    if (c.eax == 0) {  // 0042628D jnz 0x0042629C
        Push(c, c.eax);  // 0042628F push eax
        Push(c, 0x726AFFBu);  // 00426290 push 0x726AFFB
        c.ecx = c.esi;  // 00426295 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042629C);  // 00426297 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0042629C mov eax, [eax]
    c.edx = c.esp + 0x24u;  // 0042629E lea edx, [esp+0x24]
    Push(c, c.edx);  // 004262A2 push edx
    Push(c, c.eax);  // 004262A3 push eax
    Push(c, c.edi);  // 004262A4 push edi
    CallAt(c, R32(0x9228CCu), 0x004262AB);  // 004262A5 call [0x009228CC]
    Push(c, 0x3ECCCCCDu);  // 004262AB push 0x3ECCCCCD
    CallAt(c, R32(0x922230u), 0x004262B6);  // 004262B0 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004262B6 fadd [0x0083EBF8]
    c.esp = c.esp + 0xCu;  // 004262BC add esp, 0x0C
    FstpF(c, c.esp);  // 004262BF fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004262C7);  // 004262C2 call 0x0011E4F0
    Push(c, c.edi);  // 004262C7 push edi
    CallAt(c, 0x0011DB20, 0x004262CD);  // 004262C8 call 0x0011DB20
    c.esi = c.eax;  // 004262CD mov esi, eax
    c.esp = c.esp + 0x8u;  // 004262CF add esp, 0x08
    if (c.esi == 0) {  // 004262D4 jnz 0x004262DB
        c.esi = 0x922E94u;  // 004262D6 mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 004262DB push 0x726AFFB
    c.ecx = c.esi;  // 004262E0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004262E7);  // 004262E2 call 0x0011DB70
    if (c.eax == 0) {  // 004262E9 jnz 0x004262F8
        Push(c, c.eax);  // 004262EB push eax
        Push(c, 0x726AFFBu);  // 004262EC push 0x726AFFB
        c.ecx = c.esi;  // 004262F1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004262F8);  // 004262F3 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 004262F8 mov ecx, [eax]
    Push(c, c.ecx);  // 004262FA push ecx
    CallAt(c, R32(0x92250Cu), 0x00426301);  // 004262FB call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 00426301 add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x0042630A);  // 00426304 call [0x009223C4]
    if (int32_t(c.eax) < int32_t(c.ebp)) goto loc_00426060;  // 0042630C jl 0x00426060
loc_00426312:
    Push(c, c.edi);  // 00426312 push edi
    CallAt(c, 0x0011DB20, 0x00426318);  // 00426313 call 0x0011DB20
    c.esi = c.eax;  // 00426318 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0042631A add esp, 0x04
    if (c.esi == 0) {  // 0042631F jnz 0x00426326
        c.esi = 0x922E94u;  // 00426321 mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 00426326 push 0x726AFFB
    c.ecx = c.esi;  // 0042632B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00426332);  // 0042632D call 0x0011DB70
    if (c.eax == 0) {  // 00426334 jnz 0x00426343
        Push(c, c.eax);  // 00426336 push eax
        Push(c, 0x726AFFBu);  // 00426337 push 0x726AFFB
        c.ecx = c.esi;  // 0042633C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00426343);  // 0042633E call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 00426343 mov edx, [eax]
    Push(c, c.edx);  // 00426345 push edx
    CallAt(c, R32(0x922540u), 0x0042634C);  // 00426346 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0042634C add esp, 0x04
    goto loc_0042638A;  // 0042634F jmp 0x0042638A
loc_00426351:
    c.ecx = R32(c.esp + 0xB0u);  // 00426351 mov ecx, [esp+0xB0]
    c.xmm[0] = X86Xmm{};  // 00426358 xorps xmm0, xmm0
    c.eax = c.esp + 0x24u;  // 0042635B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0042635F push eax
    Push(c, c.ecx);  // 00426360 push ecx
    Push(c, c.edi);  // 00426361 push edi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00426362 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00426368 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042636E movss [esp+0x38], xmm0
    CallAt(c, R32(0x9228CCu), 0x0042637A);  // 00426374 call [0x009228CC]
    c.edx = R32(c.esp + 0xC0u);  // 0042637A mov edx, [esp+0xC0]
    Push(c, c.edx);  // 00426381 push edx
    CallAt(c, 0x0011E4F0, 0x00426387);  // 00426382 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00426387 add esp, 0x10
loc_0042638A:
    Push(c, c.edi);  // 0042638A push edi
    CallAt(c, 0x0011DB20, 0x00426390);  // 0042638B call 0x0011DB20
    c.esi = c.eax;  // 00426390 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00426392 add esp, 0x04
    if (c.esi == 0) {  // 00426397 jnz 0x0042639E
        c.esi = 0x922E94u;  // 00426399 mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 0042639E push 0xF1FEA246
    c.ecx = c.esi;  // 004263A3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004263AA);  // 004263A5 call 0x0011DB70
    if (c.eax == 0) {  // 004263AC jnz 0x004263C8
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004263AE mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 004263B3 mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 004263B7 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 004263BB push ecx
        Push(c, 0xF1FEA246u);  // 004263BC push 0xF1FEA246
        c.ecx = c.esi;  // 004263C1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004263C8);  // 004263C3 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x9Cu);  // 004263C8 mov ecx, [esp+0x9C]
    c.edi = Pop(c);  // 004263CF pop edi
    c.esi = Pop(c);  // 004263D0 pop esi
    c.ebp = Pop(c);  // 004263D1 pop ebp
    W8(c.eax, uint8_t(0x0u));  // 004263D2 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 004263D5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004263DC pop ebx
    c.esp = c.esp + 0x98u;  // 004263DD add esp, 0x98
    return Ret(c);  // 004263E3 ret
}

// BroLvl_prologue_EndOn_DynArray_Reserve12_PROLOGUE_event2_ceiling_dust (0042A820): calls the script interface's Scr_EndOn, DynArray_Reserve12_PROLOGUE (7 times), Scr_GetEntArray ("event2_ceiling_dust"), DynArray_Shuffle12, the script interface's GScr_Spawn ("script_origin"), DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_SetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify, DynArray_Shuffle, the script interface's Scr_RandomInt (2 times), DynArray_Resize ("dust_ceiling_lg", "dust_ceiling_md", "dust_ceiling_sm"), the script interface's GScr_PlaySound, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait (notify hashes 0xFFFFFFFF, 0x62B86D47, 0x3FC00000, 0x3DBF66F5, 0x3E800000, 0x40400000); sets to 1 the bytes +0x4C, +0x48, +0x48 of an object it holds (the level object for a notify); threads of BroScr_ShellIncomingThenImpact_2; in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_DynArray_Reserve12_PROLOGUE_event2_ceiling_dust(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0042A820 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0042A826 push 0xFFFFFFFF
    Push(c, 0x33BBB0u);  // 0042A828 push 0x33BBB0
    Push(c, c.eax);  // 0042A82D push eax
    c.eax = R32(0x921CBCu);  // 0042A82E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0042A833 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0042A83A sub esp, 0x30
    Push(c, c.ebx);  // 0042A83D push ebx
    Push(c, c.ebp);  // 0042A83E push ebp
    Push(c, c.esi);  // 0042A83F push esi
    c.esi = 0u;  // 0042A840 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0042A844 push edi
    if (ua != ub) {  // 0042A845 jz 0x0042A84C
        c.eax = c.eax + 0x4u;  // 0042A847 add eax, 0x04
        goto loc_0042A84E;  // 0042A84A jmp 0x0042A84E
    }
    c.eax = 0u;  // 0042A84C xor eax, eax
loc_0042A84E:
    c.eax = R32(c.eax);  // 0042A84E mov eax, [eax]
    Push(c, 0x62B86D47u);  // 0042A850 push 0x62B86D47
    Push(c, c.eax);  // 0042A855 push eax
    CallAt(c, R32(0x922188u), 0x0042A85C);  // 0042A856 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0042A85C add esp, 0x08
    W32(c.esp + 0x1Cu, c.esi);  // 0042A85F mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 0042A863 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 0042A867 mov [esp+0x24], esi
    LoadSS(c, 0, R32(0x7F619Cu));  // 0042A86B movss xmm0, dword ptr [0x007F619C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A873 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F4D5Cu));  // 0042A879 movss xmm0, dword ptr [0x007F4D5C]
    Push(c, 0x4u);  // 0042A881 push 0x04
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A883 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F6198u));  // 0042A889 movss xmm0, dword ptr [0x007F6198]
    Push(c, 0x1u);  // 0042A891 push 0x01
    c.ecx = c.esp + 0x24u;  // 0042A893 lea ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.esi);  // 0042A897 mov [esp+0x50], esi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0042A89B movss [esp+0x44], xmm0
    CallAt(c, 0x0045CDE0, 0x0042A8A6);  // 0042A8A1 call 0x0045CDE0
    c.eax = R32(c.esp + 0x1Cu);  // 0042A8A6 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x34u);  // 0042A8AA mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0042A8AE mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F6194u));  // 0042A8B2 movss xmm0, dword ptr [0x007F6194]
    W32(c.eax, c.ecx);  // 0042A8BA mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0042A8BC mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0042A8C0 mov [eax+0x04], edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A8C3 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6190u));  // 0042A8C9 movss xmm0, dword ptr [0x007F6190]
    W32(c.eax + 0x8u, c.ecx);  // 0042A8D1 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042A8D9 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F618Cu));  // 0042A8DF movss xmm0, dword ptr [0x007F618C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A8E7 movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042A8ED jnbe 0x0042A8FC
        Push(c, 0x5u);  // 0042A8EF push 0x05
        Push(c, 0x2u);  // 0042A8F1 push 0x02
        c.ecx = c.esp + 0x24u;  // 0042A8F3 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042A8FC);  // 0042A8F7 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042A8FC mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x34u);  // 0042A900 mov edx, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0042A904 mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F6188u));  // 0042A908 movss xmm0, dword ptr [0x007F6188]
    c.eax = c.eax + 0xCu;  // 0042A910 add eax, 0x0C
    W32(c.eax, c.edx);  // 0042A913 mov [eax], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0042A915 mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.ecx);  // 0042A919 mov [eax+0x04], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A91C movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6184u));  // 0042A922 movss xmm0, dword ptr [0x007F6184]
    W32(c.eax + 0x8u, c.edx);  // 0042A92A mov [eax+0x08], edx
    ua = R32(c.esp + 0x24u); ub = 0x2u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042A932 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6180u));  // 0042A938 movss xmm0, dword ptr [0x007F6180]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A940 movss [esp+0x3C], xmm0
    c.ebx = 0x3u;  // 0042A946 mov ebx, 0x03
    if (ua <= ub) {  // 0042A94B jnbe 0x0042A959
        Push(c, 0x6u);  // 0042A94D push 0x06
        Push(c, c.ebx);  // 0042A94F push ebx
        c.ecx = c.esp + 0x24u;  // 0042A950 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042A959);  // 0042A954 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042A959 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x34u);  // 0042A95D mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0042A961 mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F617Cu));  // 0042A965 movss xmm0, dword ptr [0x007F617C]
    c.eax = c.eax + 0x18u;  // 0042A96D add eax, 0x18
    W32(c.eax, c.ecx);  // 0042A970 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0042A972 mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0042A976 mov [eax+0x04], edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A979 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6178u));  // 0042A97F movss xmm0, dword ptr [0x007F6178]
    W32(c.eax + 0x8u, c.ecx);  // 0042A987 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x24u); ub = c.ebx;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042A98E movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6180u));  // 0042A994 movss xmm0, dword ptr [0x007F6180]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A99C movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042A9A2 jnbe 0x0042A9B1
        Push(c, 0x7u);  // 0042A9A4 push 0x07
        Push(c, 0x4u);  // 0042A9A6 push 0x04
        c.ecx = c.esp + 0x24u;  // 0042A9A8 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042A9B1);  // 0042A9AC call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042A9B1 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x34u);  // 0042A9B5 mov edx, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0042A9B9 mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F6194u));  // 0042A9BD movss xmm0, dword ptr [0x007F6194]
    c.eax = c.eax + 0x24u;  // 0042A9C5 add eax, 0x24
    W32(c.eax, c.edx);  // 0042A9C8 mov [eax], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0042A9CA mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.ecx);  // 0042A9CE mov [eax+0x04], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A9D1 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6174u));  // 0042A9D7 movss xmm0, dword ptr [0x007F6174]
    W32(c.eax + 0x8u, c.edx);  // 0042A9DF mov [eax+0x08], edx
    ua = R32(c.esp + 0x24u); ub = 0x4u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042A9E7 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6170u));  // 0042A9ED movss xmm0, dword ptr [0x007F6170]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A9F5 movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042A9FB jnbe 0x0042AA0A
        Push(c, 0x8u);  // 0042A9FD push 0x08
        Push(c, 0x5u);  // 0042A9FF push 0x05
        c.ecx = c.esp + 0x24u;  // 0042AA01 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042AA0A);  // 0042AA05 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042AA0A mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x34u);  // 0042AA0E mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0042AA12 mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F616Cu));  // 0042AA16 movss xmm0, dword ptr [0x007F616C]
    c.eax = c.eax + 0x30u;  // 0042AA1E add eax, 0x30
    W32(c.eax, c.ecx);  // 0042AA21 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0042AA23 mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0042AA27 mov [eax+0x04], edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042AA2A movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6168u));  // 0042AA30 movss xmm0, dword ptr [0x007F6168]
    W32(c.eax + 0x8u, c.ecx);  // 0042AA38 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x24u); ub = 0x5u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042AA40 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6164u));  // 0042AA46 movss xmm0, dword ptr [0x007F6164]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042AA4E movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042AA54 jnbe 0x0042AA63
        Push(c, 0x9u);  // 0042AA56 push 0x09
        Push(c, 0x6u);  // 0042AA58 push 0x06
        c.ecx = c.esp + 0x24u;  // 0042AA5A lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042AA63);  // 0042AA5E call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042AA63 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x34u);  // 0042AA67 mov edx, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0042AA6B mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F6160u));  // 0042AA6F movss xmm0, dword ptr [0x007F6160]
    c.eax = c.eax + 0x3Cu;  // 0042AA77 add eax, 0x3C
    W32(c.eax, c.edx);  // 0042AA7A mov [eax], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0042AA7C mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.ecx);  // 0042AA80 mov [eax+0x04], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042AA83 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F615Cu));  // 0042AA89 movss xmm0, dword ptr [0x007F615C]
    W32(c.eax + 0x8u, c.edx);  // 0042AA91 mov [eax+0x08], edx
    ua = R32(c.esp + 0x24u); ub = 0x6u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042AA99 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6158u));  // 0042AA9F movss xmm0, dword ptr [0x007F6158]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042AAA7 movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042AAAD jnbe 0x0042AABC
        Push(c, 0xAu);  // 0042AAAF push 0x0A
        Push(c, 0x7u);  // 0042AAB1 push 0x07
        c.ecx = c.esp + 0x24u;  // 0042AAB3 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042AABC);  // 0042AAB7 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042AABC mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x34u);  // 0042AAC0 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0042AAC4 mov edx, [esp+0x38]
    W32(c.eax + 0x48u, c.ecx);  // 0042AAC8 mov [eax+0x48], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0042AACB mov ecx, [esp+0x3C]
    c.eax = c.eax + 0x48u;  // 0042AACF add eax, 0x48
    W32(c.eax + 0x4u, c.edx);  // 0042AAD2 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0042AAD5 mov [eax+0x08], ecx
    W32(c.esp + 0x28u, c.esi);  // 0042AAD8 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.esi);  // 0042AADC mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 0042AAE0 mov [esp+0x30], esi
    Push(c, 0x7F6144u);  // 0042AAE4 push 0x7F6144
    c.ecx = c.esp + 0x18u;  // 0042AAE9 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0042AAED mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x0042AAF7);  // 0042AAF2 call 0x0011EB50
    Push(c, c.esi);  // 0042AAF7 push esi
    c.edx = c.esp + 0x2Cu;  // 0042AAF8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0042AAFC push edx
    c.eax = 0xD786B4Cu;  // 0042AAFD mov eax, 0xD786B4C
    Push(c, c.eax);  // 0042AB02 push eax
    c.eax = c.esp + 0x20u;  // 0042AB03 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0042AB07 push eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 0042AB08 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011F5D0, 0x0042AB12);  // 0042AB0D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0042AB12 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0042AB15 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0042AB19 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0042AB23);  // 0042AB1E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0042AB23 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0042AB27 push ecx
    CallAt(c, 0x001A97C0, 0x0042AB2D);  // 0042AB28 call 0x001A97C0
    c.esp = c.esp + 0x4u;  // 0042AB2D add esp, 0x04
    Push(c, 0x83AB88u);  // 0042AB30 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0042AB35 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0042AB3E);  // 0042AB39 call 0x0011EB50
    LoadSS(c, 0, R32(0x7F619Cu));  // 0042AB3E movss xmm0, dword ptr [0x007F619C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042AB46 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F4D5Cu));  // 0042AB4C movss xmm0, dword ptr [0x007F4D5C]
    Push(c, c.esi);  // 0042AB54 push esi
    c.edx = c.esp + 0x38u;  // 0042AB55 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0042AB59 push edx
    c.eax = c.esp + 0x1Cu;  // 0042AB5A lea eax, [esp+0x1C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042AB5E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6198u));  // 0042AB64 movss xmm0, dword ptr [0x007F6198]
    Push(c, c.eax);  // 0042AB6C push eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0042AB6D mov byte ptr [esp+0x54], bl
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0042AB71 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x0042AB7D);  // 0042AB77 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0042AB7D add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0042AB80 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0042AB84 mov ebp, eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0042AB86 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0042AB90);  // 0042AB8B call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0042AB90 mov ecx, [esp+0x24]
    c.ecx = c.ecx + 0xFFFFFFF9u;  // 0042AB94 add ecx, 0xFFFFFFF9
    W32(c.esp + 0x18u, c.ecx);  // 0042AB97 mov [esp+0x18], ecx
    Push(c, c.esi);  // 0042AB9B push esi
    c.ecx = c.esp + 0x14u;  // 0042AB9C lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x0042ABA5);  // 0042ABA0 call 0x0011D5D0
    c.eax = R32(c.esp + 0x24u);  // 0042ABA5 mov eax, [esp+0x24]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0042ABA9 mov byte ptr [esp+0x48], 0x04
    c.edi = c.edi;  // 0042ABAE mov edi, edi
loc_0042ABB0:
    c.ebx = 0u;  // 0042ABB0 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_0042ABB0;  // 0042ABB4 jle 0x0042ABB0
    c.esi = 0u;  // 0042ABB6 xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 0042ABB8 mov [esp+0x14], esi
    goto loc_0042ABC2;  // 0042ABBC jmp 0x0042ABC2
loc_0042ABBE:
    c.esi = R32(c.esp + 0x14u);  // 0042ABBE mov esi, [esp+0x14]
loc_0042ABC2:
    if (c.ebx >= c.eax) {  // 0042ABC4 jb 0x0042ABD7
        c.eax = c.ebx + 0x1u;  // 0042ABC6 lea eax, [ebx+0x01]
        c.ecx = c.eax + 0x3u;  // 0042ABC9 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0042ABCC push ecx
        Push(c, c.eax);  // 0042ABCD push eax
        c.ecx = c.esp + 0x24u;  // 0042ABCE lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042ABD7);  // 0042ABD2 call 0x0045CDE0
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0042ABD7 mov edx, [esp+0x1C]
    c.eax = c.esi + c.edx * 1;  // 0042ABDB lea eax, [esi+edx*1]
    c.edx = R32(c.eax);  // 0042ABDE mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 0042ABE0 sub esp, 0x0C
    c.ecx = c.esp;  // 0042ABE3 mov ecx, esp
    W32(c.ecx, c.edx);  // 0042ABE5 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0042ABE7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042ABEA mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0042ABED mov [ecx+0x04], edx
    Push(c, c.ebp);  // 0042ABF0 push ebp
    W32(c.ecx + 0x8u, c.eax);  // 0042ABF1 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x0042ABFA);  // 0042ABF4 call [0x00922B24]
    Push(c, 0x10u);  // 0042ABFA push 0x10
    CallAt(c, R32(0x922928u), 0x0042AC02);  // 0042ABFC call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0042AC02 add esp, 0x14
    if (c.eax != 0) {  // 0042AC07 jz 0x0042AC22
        W32(c.eax, 0x7F4B00u);  // 0042AC09 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x171450u);  // 0042AC0F mov dword ptr [eax+0x04], 0x171450
        W32(c.eax + 0x8u, c.ebp);  // 0042AC16 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, 0xD4F7F8B4u);  // 0042AC19 mov dword ptr [eax+0x0C], 0xD4F7F8B4
        goto loc_0042AC24;  // 0042AC20 jmp 0x0042AC24
    }
    c.eax = 0u;  // 0042AC22 xor eax, eax
loc_0042AC24:
    Push(c, 0x0u);  // 0042AC24 push 0x00
    Push(c, c.eax);  // 0042AC26 push eax
    Push(c, c.ebp);  // 0042AC27 push ebp
    Push(c, 0x0u);  // 0042AC28 push 0x00
    Push(c, 0x0u);  // 0042AC2A push 0x00
    Push(c, 0x0u);  // 0042AC2C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042AC34);  // 0042AC2E call [0x0092216C]
    Push(c, 0x3FC00000u);  // 0042AC34 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0042AC3E);  // 0042AC39 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0042AC3E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 0042AC43 add esp, 0x1C
    if (c.eax != 0) {  // 0042AC48 jz 0x0042AC4F
        c.eax = c.eax + 0x4u;  // 0042AC4A add eax, 0x04
        goto loc_0042AC51;  // 0042AC4D jmp 0x0042AC51
    }
    c.eax = 0u;  // 0042AC4F xor eax, eax
loc_0042AC51:
    c.ecx = R32(c.eax);  // 0042AC51 mov ecx, [eax]
    Push(c, 0x3DBF66F5u);  // 0042AC53 push 0x3DBF66F5
    Push(c, c.ecx);  // 0042AC58 push ecx
    CallAt(c, R32(0x9221A4u), 0x0042AC5F);  // 0042AC59 call [0x009221A4]
    c.edx = c.esp + 0x30u;  // 0042AC5F lea edx, [esp+0x30]
    Push(c, c.edx);  // 0042AC63 push edx
    CallAt(c, 0x001A95E0, 0x0042AC69);  // 0042AC64 call 0x001A95E0
    Push(c, 0x7u);  // 0042AC69 push 0x07
    CallAt(c, R32(0x92222Cu), 0x0042AC71);  // 0042AC6B call [0x0092222C]
    c.ecx = R32(c.esp + 0x28u);  // 0042AC71 mov ecx, [esp+0x28]
    c.edi = c.eax;  // 0042AC75 mov edi, eax
    c.edi = c.edi + c.ecx;  // 0042AC77 add edi, ecx
    c.esp = c.esp + 0x10u;  // 0042AC79 add esp, 0x10
    c.esi = 0u;  // 0042AC7C xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_0042AD14;  // 0042AC80 jle 0x0042AD14
loc_0042AC86:
    Push(c, 0x2u);  // 0042AC86 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0042AC8E);  // 0042AC88 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0042AC8E add esp, 0x04
    if (c.eax == 0) {  // 0042AC93 jnz 0x0042AC9C
        Push(c, 0x7F6134u);  // 0042AC95 push 0x7F6134
        goto loc_0042ACAD;  // 0042AC9A jmp 0x0042ACAD
    }
    if (c.eax == 0x1u) {  // 0042AC9F jnz 0x0042ACA8
        Push(c, 0x7F6124u);  // 0042ACA1 push 0x7F6124
        goto loc_0042ACAD;  // 0042ACA6 jmp 0x0042ACAD
    }
    Push(c, 0x7F6114u);  // 0042ACA8 push 0x7F6114
loc_0042ACAD:
    c.ecx = c.esp + 0x14u;  // 0042ACAD lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0042ACB6);  // 0042ACB1 call 0x0011DD20
    if (c.esi < R32(c.esp + 0x30u)) {  // 0042ACBA jnb 0x0042ACC5
        c.eax = R32(c.esp + 0x28u);  // 0042ACBC mov eax, [esp+0x28]
        c.eax = c.eax + c.esi * 4;  // 0042ACC0 lea eax, [eax+esi*4]
        goto loc_0042ACDD;  // 0042ACC3 jmp 0x0042ACDD
    }
    c.eax = c.esi + 0x1u;  // 0042ACC5 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0042ACC8 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0042ACCB push ecx
    Push(c, c.eax);  // 0042ACCC push eax
    c.ecx = c.esp + 0x30u;  // 0042ACCD lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0042ACD6);  // 0042ACD1 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0042ACD6 mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 0042ACDA lea eax, [edx+esi*4]
loc_0042ACDD:
    c.edx = R32(c.eax);  // 0042ACDD mov edx, [eax]
    Push(c, 0x0u);  // 0042ACDF push 0x00
    Push(c, 0x0u);  // 0042ACE1 push 0x00
    Push(c, 0x0u);  // 0042ACE3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0042ACE5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0042ACE9 push ecx
    Push(c, c.edx);  // 0042ACEA push edx
    CallAt(c, R32(0x9221DCu), 0x0042ACF1);  // 0042ACEB call [0x009221DC]
    Push(c, 0x3E800000u);  // 0042ACF1 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x0042ACFC);  // 0042ACF6 call [0x00922230]
    FstpF(c, c.esp + 0x14u);  // 0042ACFC fstp [esp+0x14]
    c.esp = c.esp + 0x14u;  // 0042AD00 add esp, 0x14
    CallAt(c, 0x0011E4F0, 0x0042AD08);  // 0042AD03 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0042AD08 add esp, 0x04
    c.esi = c.esi + 1u;  // 0042AD0B inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_0042AC86;  // 0042AD0E jl 0x0042AC86
loc_0042AD14:
    Push(c, 0x40400000u);  // 0042AD14 push 0x40400000
    CallAt(c, R32(0x922230u), 0x0042AD1F);  // 0042AD19 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0042AD1F fadd [0x0083EB20]
    FstpF(c, c.esp);  // 0042AD25 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0042AD2D);  // 0042AD28 call 0x0011E4F0
    c.edx = R32(c.esp + 0x18u);  // 0042AD2D mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x28u);  // 0042AD31 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0042AD35 add esp, 0x04
    c.ebx = c.ebx + 1u;  // 0042AD38 inc ebx
    c.edx = c.edx + 0xCu;  // 0042AD39 add edx, 0x0C
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x14u, c.edx);  // 0042AD3E mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0042ABBE;  // 0042AD42 jl 0x0042ABBE
    goto loc_0042ABB0;  // 0042AD48 jmp 0x0042ABB0
}

// BroLvl_prologue_Event4DoorBash (0042D3A0): calls the script interface's GScr_GetNode ("targetname", "event4_bash_node"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetInt_7e8, the script interface's Actor_SetFlag2000000, the script interface's Actor_SetAllowedStances, Scr_GetEntArray ("event4_wood_beams"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, Scr_Wait, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTillArgs, the script interface's GScr_GetEntArray ("event4_mg42_door_blocker"), the script interface's GScr_ConnectPaths, DynArray_Resize ("Door_Kick_wood"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTillArgs, the script interface's GScr_Delete, the script interface's ScrSentient_SetFloat_18, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetInt_7e8, the script interface's GScr_SetGoalEntity, the script interface's Actor_SetAllowedStances, Scr_Free; sets to 1 the byte +0x70 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_Event4DoorBash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042D3A0 push 0xFFFFFFFF
    Push(c, 0x33BE0Cu);  // 0042D3A2 push 0x33BE0C
    c.eax = R32(c.fs_base);  // 0042D3A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042D3AD push eax
    W32(c.fs_base, c.esp);  // 0042D3AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 0042D3B5 sub esp, 0x48
    Push(c, c.ebx);  // 0042D3B8 push ebx
    Push(c, c.ebp);  // 0042D3B9 push ebp
    Push(c, c.esi);  // 0042D3BA push esi
    c.esi = R32(0x8C5A4Cu);  // 0042D3BB mov esi, [0x008C5A4C]
    Push(c, c.edi);  // 0042D3C1 push edi
    Push(c, 0x82DDA8u);  // 0042D3C2 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0042D3C7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0042D3D0);  // 0042D3CB call 0x0011EB50
    c.ebx = 0u;  // 0042D3D0 xor ebx, ebx
    Push(c, 0x7F62FCu);  // 0042D3D2 push 0x7F62FC
    c.ecx = c.esp + 0x18u;  // 0042D3D7 lea ecx, [esp+0x18]
    W32(c.esp + 0x64u, c.ebx);  // 0042D3DB mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x0042D3E4);  // 0042D3DF call 0x0011EB50
    Push(c, c.ebx);  // 0042D3E4 push ebx
    Push(c, c.ebx);  // 0042D3E5 push ebx
    c.eax = c.esp + 0x20u;  // 0042D3E6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0042D3EA push eax
    c.ecx = c.esp + 0x20u;  // 0042D3EB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0042D3EF push ecx
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 0042D3F0 mov byte ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221CCu), 0x0042D3FB);  // 0042D3F5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0042D3FB add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0042D401 mov [esp+0x10], eax
    if (ua == ub) {  // 0042D405 jnz 0x0042D40B
        W32(c.esp + 0x10u, c.ebx);  // 0042D407 mov [esp+0x10], ebx
    }
    c.ecx = c.esp + 0x14u;  // 0042D40B lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0042D40F mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x0042D418);  // 0042D413 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0042D418 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 0042D41C mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042D429);  // 0042D424 call 0x0011D640
    c.edx = R32(0x921CBCu);  // 0042D429 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x85Cu);  // 0042D42F mov eax, [edx+0x85C]
    Push(c, 0x40800000u);  // 0042D435 push 0x40800000
    Push(c, c.eax);  // 0042D43A push eax
    CallAt(c, R32(0x922DF4u), 0x0042D441);  // 0042D43B call [0x00922DF4]
    c.ecx = R32(0x921CBCu);  // 0042D441 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 0042D447 mov edx, [ecx+0x85C]
    Push(c, 0x1u);  // 0042D44D push 0x01
    Push(c, c.edx);  // 0042D44F push edx
    CallAt(c, R32(0x922E0Cu), 0x0042D456);  // 0042D450 call [0x00922E0C]
    c.eax = R32(0x921CBCu);  // 0042D456 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x85Cu);  // 0042D45B mov ecx, [eax+0x85C]
    Push(c, c.ebx);  // 0042D461 push ebx
    Push(c, c.ecx);  // 0042D462 push ecx
    CallAt(c, R32(0x922D24u), 0x0042D469);  // 0042D463 call [0x00922D24]
    c.edx = R32(0x921CBCu);  // 0042D469 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x85Cu);  // 0042D46F mov eax, [edx+0x85C]
    Push(c, 0x1u);  // 0042D475 push 0x01
    Push(c, c.eax);  // 0042D477 push eax
    CallAt(c, R32(0x922D14u), 0x0042D47E);  // 0042D478 call [0x00922D14]
    c.ecx = R32(0x921CBCu);  // 0042D47E mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x85Cu);  // 0042D484 mov eax, [ecx+0x85C]
    Push(c, 0x1u);  // 0042D48A push 0x01
    Push(c, c.eax);  // 0042D48C push eax
    CallAt(c, R32(0x922790u), 0x0042D493);  // 0042D48D call [0x00922790]
    c.edx = R32(0x921CBCu);  // 0042D493 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x85Cu);  // 0042D499 mov eax, [edx+0x85C]
    Push(c, 0x70B89A4u);  // 0042D49F push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0042D4A4 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0042D4A9 push 0x70B89A4
    Push(c, c.eax);  // 0042D4AE push eax
    CallAt(c, R32(0x922710u), 0x0042D4B5);  // 0042D4AF call [0x00922710]
    c.esp = c.esp + 0x38u;  // 0042D4B5 add esp, 0x38
    W32(c.esp + 0x1Cu, c.ebx);  // 0042D4B8 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0042D4BC mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0042D4C0 mov [esp+0x24], ebx
    Push(c, 0x7F62E8u);  // 0042D4C4 push 0x7F62E8
    c.ecx = c.esp + 0x1Cu;  // 0042D4C9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x64u, 0x2u);  // 0042D4CD mov dword ptr [esp+0x64], 0x02
    CallAt(c, 0x0011EB50, 0x0042D4DA);  // 0042D4D5 call 0x0011EB50
    Push(c, c.ebx);  // 0042D4DA push ebx
    c.ecx = c.esp + 0x20u;  // 0042D4DB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0042D4DF push ecx
    c.eax = 0xD786B4Cu;  // 0042D4E0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0042D4E5 push eax
    c.edx = c.esp + 0x24u;  // 0042D4E6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0042D4EA push edx
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 0042D4EB mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011F5D0, 0x0042D4F5);  // 0042D4F0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0042D4F5 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0042D4F8 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0042D4FC mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x0042D506);  // 0042D501 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0042D506 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x85Cu);  // 0042D50B mov eax, [eax+0x85C]
    c.ecx = c.esp + 0x10u;  // 0042D511 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042D515 push ecx
    Push(c, c.eax);  // 0042D516 push eax
    CallAt(c, R32(0x922688u), 0x0042D51D);  // 0042D517 call [0x00922688]
    c.edx = R32(0x921CBCu);  // 0042D51D mov edx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0042D523 add esp, 0x08
    c.eax = 0x32304Cu;  // 0042D526 mov eax, 0x32304C
    Push(c, c.eax);  // 0042D52B push eax
    Push(c, c.ecx);  // 0042D52C push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0042D52D mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0042D533 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0042D535 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0042D539 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0042D540);  // 0042D53B call 0x0011E570
    Push(c, 0x40000000u);  // 0042D540 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0042D54A);  // 0042D545 call 0x0011E4F0
    c.edx = R32(c.esp + 0x1Cu);  // 0042D54A mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0042D54E push edx
    c.eax = c.esp + 0x50u;  // 0042D54F lea eax, [esp+0x50]
    Push(c, c.eax);  // 0042D553 push eax
    CallAt(c, R32(0x922AC0u), 0x0042D55A);  // 0042D554 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0042D55A mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0042D55C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042D560 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 0042D563 mov ecx, [esp+0x24]
    W32(c.esp + 0x40u, c.edx);  // 0042D567 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0042D56B mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0042D56E push ecx
    c.edx = c.esp + 0x64u;  // 0042D56F lea edx, [esp+0x64]
    Push(c, c.edx);  // 0042D573 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0042D574 mov [esp+0x4C], eax
    CallAt(c, R32(0x922AB8u), 0x0042D57E);  // 0042D578 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0042D57E mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0042D580 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042D584 mov edx, [eax+0x04]
    c.ecx = R32(0x921CBCu);  // 0042D587 mov ecx, [0x00921CBC]
    W32(c.esp + 0x54u, c.edx);  // 0042D58D mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0042D591 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0042D594 push esi
    W32(c.esp + 0x5Cu, c.eax);  // 0042D595 mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0042D599 mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x48u;  // 0042D59F lea edx, [esp+0x48]
    Push(c, c.edx);  // 0042D5A3 push edx
    c.ecx = c.esp + 0x58u;  // 0042D5A4 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0042D5A8 push ecx
    Push(c, 0x308A08u);  // 0042D5A9 push 0x308A08
    Push(c, c.eax);  // 0042D5AE push eax
    CallAt(c, R32(0x9224C0u), 0x0042D5B5);  // 0042D5AF call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0042D5B5 add esp, 0x2C
    c.eax = c.esp;  // 0042D5B8 mov eax, esp
    W32(c.eax, c.ebx);  // 0042D5BA mov [eax], ebx
    W32(c.esp + 0x1Cu, c.esp);  // 0042D5BC mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0042D5C0 push ecx
    c.eax = c.esp;  // 0042D5C1 mov eax, esp
    W32(c.eax, c.ebx);  // 0042D5C3 mov [eax], ebx
    c.edx = R32(0x921CBCu);  // 0042D5C5 mov edx, [0x00921CBC]
    W32(c.esp + 0x20u, c.esp);  // 0042D5CB mov [esp+0x20], esp
    c.eax = 0x34280Bu;  // 0042D5CF mov eax, 0x34280B
    Push(c, c.eax);  // 0042D5D4 push eax
    c.ecx = 0x308A08u;  // 0042D5D5 mov ecx, 0x308A08
    Push(c, c.ecx);  // 0042D5DA push ecx
    Push(c, c.ecx);  // 0042D5DB push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0042D5DC mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0042D5E2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0042D5E4 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0042D5E8 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x0042D5EF);  // 0042D5EA call 0x0011E650
    c.esp = c.esp + 0x14u;  // 0042D5EF add esp, 0x14
    Push(c, 0x7F62CCu);  // 0042D5F2 push 0x7F62CC
    c.ecx = c.esp + 0x1Cu;  // 0042D5F7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0042D600);  // 0042D5FB call 0x0011EB50
    Push(c, c.ebx);  // 0042D600 push ebx
    Push(c, c.ebx);  // 0042D601 push ebx
    Push(c, c.ebx);  // 0042D602 push ebx
    c.edx = c.esp + 0x24u;  // 0042D603 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0042D607 push 0xD786B4C
    Push(c, c.edx);  // 0042D60C push edx
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 0042D60D mov byte ptr [esp+0x74], 0x04
    CallAt(c, R32(0x9221C4u), 0x0042D618);  // 0042D612 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0042D618 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0042D61B lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0042D61F mov esi, eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0042D621 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x0042D62B);  // 0042D626 call 0x0011D640
    Push(c, c.esi);  // 0042D62B push esi
    CallAt(c, R32(0x922574u), 0x0042D632);  // 0042D62C call [0x00922574]
    c.esp = c.esp + 0x4u;  // 0042D632 add esp, 0x04
    Push(c, 0x7F62BCu);  // 0042D635 push 0x7F62BC
    c.ecx = c.esp + 0x1Cu;  // 0042D63A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0042D643);  // 0042D63E call 0x0011EB50
    ua = R32(c.esp + 0x24u); ub = c.ebx;
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 0042D647 mov byte ptr [esp+0x60], 0x05
    if (ua <= ub) {  // 0042D64C jnbe 0x0042D65B
        Push(c, 0x4u);  // 0042D64E push 0x04
        Push(c, 0x1u);  // 0042D650 push 0x01
        c.ecx = c.esp + 0x24u;  // 0042D652 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0042D65B);  // 0042D656 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042D65B mov eax, [esp+0x1C]
    c.eax = R32(c.eax);  // 0042D65F mov eax, [eax]
    Push(c, c.ebx);  // 0042D661 push ebx
    Push(c, c.ebx);  // 0042D662 push ebx
    Push(c, c.ebx);  // 0042D663 push ebx
    c.ecx = c.esp + 0x24u;  // 0042D664 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0042D668 push ecx
    Push(c, c.eax);  // 0042D669 push eax
    CallAt(c, R32(0x9221DCu), 0x0042D670);  // 0042D66A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0042D670 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0042D673 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0042D677 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x0042D681);  // 0042D67C call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0042D681 mov ecx, [esp+0x24]
    c.eax = 0u;  // 0042D685 xor eax, eax
    c.edi = 0u;  // 0042D687 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0042D68B setnle al
    if (c.eax == c.ebx) goto loc_0042D6F3;  // 0042D690 jz 0x0042D6F3
loc_0042D692:
    if (c.edi >= c.ecx) {  // 0042D694 jb 0x0042D6A7
        c.eax = c.edi + 0x1u;  // 0042D696 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 0042D699 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0042D69C push ecx
        Push(c, c.eax);  // 0042D69D push eax
        c.ecx = c.esp + 0x24u;  // 0042D69E lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0042D6A7);  // 0042D6A2 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0042D6A7 mov edx, [esp+0x1C]
    c.ebp = R32(c.edx + c.edi * 4);  // 0042D6AB mov ebp, [edx+edi*4]
    c.eax = c.edx + c.edi * 4;  // 0042D6AE lea eax, [edx+edi*4]
    Push(c, 0xCu);  // 0042D6B1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0042D6B9);  // 0042D6B3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042D6B9 add esp, 0x04
    if (c.eax != c.ebx) {  // 0042D6BE jz 0x0042D6D2
        W32(c.eax, 0x7F5BA0u);  // 0042D6C0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4248A0u);  // 0042D6C6 mov dword ptr [eax+0x04], 0x4248A0
        W32(c.eax + 0x8u, c.ebp);  // 0042D6CD mov [eax+0x08], ebp
        goto loc_0042D6D4;  // 0042D6D0 jmp 0x0042D6D4
    }
    c.eax = 0u;  // 0042D6D2 xor eax, eax
loc_0042D6D4:
    Push(c, c.ebx);  // 0042D6D4 push ebx
    Push(c, c.eax);  // 0042D6D5 push eax
    Push(c, c.ebp);  // 0042D6D6 push ebp
    Push(c, c.ebx);  // 0042D6D7 push ebx
    Push(c, c.ebx);  // 0042D6D8 push ebx
    Push(c, c.ebx);  // 0042D6D9 push ebx
    CallAt(c, R32(0x92216Cu), 0x0042D6E0);  // 0042D6DA call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0042D6E0 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0042D6E4 add esp, 0x18
    c.edi = c.edi + 1u;  // 0042D6E7 inc edi
    c.eax = 0u;  // 0042D6E8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0042D6EC setl al
    if (c.eax != c.ebx) goto loc_0042D692;  // 0042D6F1 jnz 0x0042D692
loc_0042D6F3:
    Push(c, c.ecx);  // 0042D6F3 push ecx
    c.eax = c.esp;  // 0042D6F4 mov eax, esp
    W32(c.eax, c.ebx);  // 0042D6F6 mov [eax], ebx
    W32(c.esp + 0x1Cu, c.esp);  // 0042D6F8 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0042D6FC push ecx
    c.eax = c.esp;  // 0042D6FD mov eax, esp
    W32(c.eax, c.ebx);  // 0042D6FF mov [eax], ebx
    W32(c.esp + 0x20u, c.esp);  // 0042D701 mov [esp+0x20], esp
    c.eax = 0x199A4u;  // 0042D705 mov eax, 0x199A4
    Push(c, c.eax);  // 0042D70A push eax
    c.ecx = 0x308A08u;  // 0042D70B mov ecx, 0x308A08
    Push(c, c.ecx);  // 0042D710 push ecx
    Push(c, c.ecx);  // 0042D711 push ecx
    c.ecx = R32(0x921CBCu);  // 0042D712 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 0042D718 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 0042D71E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0042D720 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0042D724 mov [eax], edx
    CallAt(c, 0x0011E650, 0x0042D72B);  // 0042D726 call 0x0011E650
    Push(c, c.esi);  // 0042D72B push esi
    CallAt(c, R32(0x922540u), 0x0042D732);  // 0042D72C call [0x00922540]
    c.eax = R32(0x921CBCu);  // 0042D732 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x85Cu);  // 0042D737 mov ecx, [eax+0x85C]
    Push(c, 0x42000000u);  // 0042D73D push 0x42000000
    Push(c, c.ecx);  // 0042D742 push ecx
    CallAt(c, R32(0x922DF4u), 0x0042D749);  // 0042D743 call [0x00922DF4]
    c.edx = R32(0x921CBCu);  // 0042D749 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x85Cu);  // 0042D74F mov eax, [edx+0x85C]
    Push(c, c.ebx);  // 0042D755 push ebx
    Push(c, c.eax);  // 0042D756 push eax
    CallAt(c, R32(0x922E0Cu), 0x0042D75D);  // 0042D757 call [0x00922E0C]
    c.ecx = R32(0x921CBCu);  // 0042D75D mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 0042D763 mov edx, [ecx+0x85C]
    Push(c, c.ebx);  // 0042D769 push ebx
    Push(c, c.edx);  // 0042D76A push edx
    CallAt(c, R32(0x922D24u), 0x0042D771);  // 0042D76B call [0x00922D24]
    c.eax = R32(0x921CBCu);  // 0042D771 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x85Cu);  // 0042D776 mov ecx, [eax+0x85C]
    Push(c, c.ebx);  // 0042D77C push ebx
    Push(c, c.ecx);  // 0042D77D push ecx
    CallAt(c, R32(0x922D14u), 0x0042D784);  // 0042D77E call [0x00922D14]
    c.edx = R32(0x921CBCu);  // 0042D784 mov edx, [0x00921CBC]
    c.ecx = R32(0x921CD0u);  // 0042D78A mov ecx, [0x00921CD0]
    c.eax = R32(c.edx + 0x85Cu);  // 0042D790 mov eax, [edx+0x85C]
    Push(c, c.ecx);  // 0042D796 push ecx
    Push(c, c.eax);  // 0042D797 push eax
    CallAt(c, R32(0x92268Cu), 0x0042D79E);  // 0042D798 call [0x0092268C]
    c.edx = R32(0x921CBCu);  // 0042D79E mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x85Cu);  // 0042D7A4 mov eax, [edx+0x85C]
    c.esp = c.esp + 0x40u;  // 0042D7AA add esp, 0x40
    Push(c, 0x738B1A5u);  // 0042D7AD push 0x738B1A5
    Push(c, 0xC1165808u);  // 0042D7B2 push 0xC1165808
    Push(c, 0x70B89A4u);  // 0042D7B7 push 0x70B89A4
    Push(c, c.eax);  // 0042D7BC push eax
    CallAt(c, R32(0x922710u), 0x0042D7C3);  // 0042D7BD call [0x00922710]
    c.eax = R32(c.esp + 0x2Cu);  // 0042D7C3 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 0042D7C7 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 0042D7CC mov dword ptr [esp+0x60], 0xFFFFFFFF
    if (ua != ub) {  // 0042D7D4 jz 0x0042D7DF
        Push(c, c.eax);  // 0042D7D6 push eax
        CallAt(c, 0x002F5E10, 0x0042D7DC);  // 0042D7D7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042D7DC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x58u);  // 0042D7DF mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 0042D7E3 pop edi
    c.esi = Pop(c);  // 0042D7E4 pop esi
    c.ebp = Pop(c);  // 0042D7E5 pop ebp
    W32(c.fs_base, c.ecx);  // 0042D7E6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042D7ED pop ebx
    c.esp = c.esp + 0x54u;  // 0042D7EE add esp, 0x54
    return Ret(c);  // 0042D7F1 ret
}

// BroLvl_prologue_Event4Flak (00435C30): calls the script interface's GScr_GetEntArray ("event4_flak"), BroScr_ReplaceWithVehicle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event4_flak_target"), Scr_Wait, BroScr_FindFlakvierlings, Scr_GetEntArray ("event4_flak_guys"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrField_deathanim, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize ("no_mount_anim"), the script interface's ScrEnt_SetScriptNoteworthy, DynArray_Resize, Mission_Call1580A0_Undef, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroScr_ReleaseGunners, the script interface's Scr_QueueNotify, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("PRO_E04L09_ALL_NiceShotSa"), BroLvl_prologue_FriendlyChainThink, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x40000000, 0x47845E90, 0x3F800000); in an SEH frame, its script strings released
void BroLvl_prologue_Event4Flak(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00435C30 push 0xFFFFFFFF
    Push(c, 0x33C658u);  // 00435C32 push 0x33C658
    c.eax = R32(c.fs_base);  // 00435C37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00435C3D push eax
    W32(c.fs_base, c.esp);  // 00435C3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00435C45 sub esp, 0x24
    Push(c, c.ebx);  // 00435C48 push ebx
    Push(c, c.ebp);  // 00435C49 push ebp
    Push(c, c.esi);  // 00435C4A push esi
    Push(c, c.edi);  // 00435C4B push edi
    Push(c, 0x7F69F0u);  // 00435C4C push 0x7F69F0
    c.ecx = c.esp + 0x14u;  // 00435C51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00435C5A);  // 00435C55 call 0x0011EB50
    c.edi = 0u;  // 00435C5A xor edi, edi
    Push(c, c.edi);  // 00435C5C push edi
    Push(c, c.edi);  // 00435C5D push edi
    Push(c, c.edi);  // 00435C5E push edi
    c.eax = c.esp + 0x1Cu;  // 00435C5F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00435C63 push 0xD786B4C
    Push(c, c.eax);  // 00435C68 push eax
    W32(c.esp + 0x50u, c.edi);  // 00435C69 mov [esp+0x50], edi
    CallAt(c, R32(0x9221C4u), 0x00435C73);  // 00435C6D call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00435C73 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00435C76 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00435C79 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00435C7D mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 00435C7F mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00435C88);  // 00435C83 call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 00435C88 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x864u);  // 00435C8E mov edx, [ecx+0x864]
    Push(c, c.edx);  // 00435C94 push edx
    Push(c, c.ecx);  // 00435C95 push ecx
    c.eax = c.esp;  // 00435C96 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00435C98 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00435C9C mov [eax], esi
    c.eax = c.esp + 0x1Cu;  // 00435C9E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00435CA2 push eax
    CallAt(c, 0x00133FC0, 0x00435CA8);  // 00435CA3 call 0x00133FC0
    c.esi = R32(c.eax);  // 00435CA8 mov esi, [eax]
    Push(c, 0xCu);  // 00435CAA push 0x0C
    W32(c.esp + 0x20u, c.esi);  // 00435CAC mov [esp+0x20], esi
    CallAt(c, R32(0x922928u), 0x00435CB6);  // 00435CB0 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00435CB6 add esp, 0x10
    if (c.eax != c.edi) {  // 00435CBB jz 0x00435CCF
        W32(c.eax, 0x7F5BA0u);  // 00435CBD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42E300u);  // 00435CC3 mov dword ptr [eax+0x04], 0x42E300
        W32(c.eax + 0x8u, c.esi);  // 00435CCA mov [eax+0x08], esi
        goto loc_00435CD1;  // 00435CCD jmp 0x00435CD1
    }
    c.eax = 0u;  // 00435CCF xor eax, eax
loc_00435CD1:
    Push(c, c.edi);  // 00435CD1 push edi
    Push(c, c.eax);  // 00435CD2 push eax
    Push(c, c.esi);  // 00435CD3 push esi
    Push(c, c.edi);  // 00435CD4 push edi
    Push(c, c.edi);  // 00435CD5 push edi
    Push(c, c.edi);  // 00435CD6 push edi
    CallAt(c, R32(0x92216Cu), 0x00435CDD);  // 00435CD7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00435CDD add esp, 0x18
    Push(c, 0x7F69DCu);  // 00435CE0 push 0x7F69DC
    c.ecx = c.esp + 0x18u;  // 00435CE5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00435CEE);  // 00435CE9 call 0x0011EB50
    Push(c, c.edi);  // 00435CEE push edi
    Push(c, c.edi);  // 00435CEF push edi
    Push(c, c.edi);  // 00435CF0 push edi
    c.ecx = c.esp + 0x20u;  // 00435CF1 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00435CF5 push 0xD786B4C
    Push(c, c.ecx);  // 00435CFA push ecx
    W32(c.esp + 0x50u, 0x1u);  // 00435CFB mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x00435D09);  // 00435D03 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00435D09 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00435D0C lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 00435D10 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00435D19);  // 00435D14 call 0x0011D640
    Push(c, 0x40000000u);  // 00435D19 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00435D23);  // 00435D1E call 0x0011E4F0
    c.eax = c.esp;  // 00435D23 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00435D25 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00435D29 push ecx
    W32(c.eax, 0x64u);  // 00435D2A mov dword ptr [eax], 0x64
    c.eax = c.esp;  // 00435D30 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00435D32 mov [esp+0x1C], esp
    W32(c.eax, 0x64u);  // 00435D36 mov dword ptr [eax], 0x64
    CallAt(c, 0x00157B40, 0x00435D41);  // 00435D3C call 0x00157B40
    c.esp = c.esp + 0x8u;  // 00435D41 add esp, 0x08
    W32(c.esp + 0x28u, c.edi);  // 00435D44 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00435D48 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 00435D4C mov [esp+0x30], edi
    c.ebx = 0u;  // 00435D50 xor ebx, ebx
    W32(c.esp + 0x3Cu, 0x2u);  // 00435D52 mov dword ptr [esp+0x3C], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 00435D5A mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.edi);  // 00435D5E mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 00435D62 mov [esp+0x24], edi
    Push(c, 0x7F69C8u);  // 00435D66 push 0x7F69C8
    c.ecx = c.esp + 0x18u;  // 00435D6B lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00435D6F mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011EB50, 0x00435D79);  // 00435D74 call 0x0011EB50
    Push(c, c.edi);  // 00435D79 push edi
    c.edx = c.esp + 0x2Cu;  // 00435D7A lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00435D7E push edx
    c.eax = 0x2D36ED4Eu;  // 00435D7F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00435D84 push eax
    c.eax = c.esp + 0x20u;  // 00435D85 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00435D89 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00435D8A mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011F5D0, 0x00435D94);  // 00435D8F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00435D94 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00435D97 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00435D9B mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x00435DA5);  // 00435DA0 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00435DA5 mov ecx, [esp+0x30]
    c.eax = 0u;  // 00435DA9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00435DAD setnle al
    if (c.eax == c.edi) goto loc_00435FAA;  // 00435DB2 jz 0x00435FAA
    c.ebp = 0u;  // 00435DB8 xor ebp, ebp
    c.esi = 0x1u;  // 00435DBA mov esi, 0x01
    goto loc_00435DC3;  // 00435DBF jmp 0x00435DC3
loc_00435DC1:
    c.edi = 0u;  // 00435DC1 xor edi, edi
loc_00435DC3:
    c.ebx = c.esi - 0x1u;  // 00435DC3 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00435DC8 jnb 0x00435DD3
        c.ecx = R32(c.esp + 0x28u);  // 00435DCA mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 00435DCE lea eax, [ecx+ebp*1]
        goto loc_00435DE7;  // 00435DD1 jmp 0x00435DE7
    }
    c.edx = c.esi + 0x3u;  // 00435DD3 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00435DD6 push edx
    Push(c, c.esi);  // 00435DD7 push esi
    c.ecx = c.esp + 0x30u;  // 00435DD8 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00435DE1);  // 00435DDC call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00435DE1 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 00435DE5 add eax, ebp
loc_00435DE7:
    c.eax = R32(c.eax);  // 00435DE7 mov eax, [eax]
    Push(c, c.edi);  // 00435DE9 push edi
    Push(c, c.eax);  // 00435DEA push eax
    CallAt(c, R32(0x922520u), 0x00435DF1);  // 00435DEB call [0x00922520]
    W32(c.esp + 0x20u, c.eax);  // 00435DF1 mov [esp+0x20], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00435DF5 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00435DF9 add esp, 0x08
    if (c.ebx < c.eax) {  // 00435DFE jnb 0x00435E09
        c.ecx = R32(c.esp + 0x1Cu);  // 00435E00 mov ecx, [esp+0x1C]
        c.edi = c.ecx + c.ebp * 1;  // 00435E04 lea edi, [ecx+ebp*1]
        goto loc_00435E1E;  // 00435E07 jmp 0x00435E1E
    }
    c.edx = c.esi + 0x3u;  // 00435E09 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00435E0C push edx
    Push(c, c.esi);  // 00435E0D push esi
    c.ecx = c.esp + 0x24u;  // 00435E0E lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00435E17);  // 00435E12 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00435E17 mov eax, [esp+0x1C]
    c.edi = c.eax + c.ebp * 1;  // 00435E1B lea edi, [eax+ebp*1]
loc_00435E1E:
    ua = c.ebx; ub = R32(c.esp + 0x24u);
    c.ecx = R32(c.esp + 0x18u);  // 00435E22 mov ecx, [esp+0x18]
    W32(c.edi, c.ecx);  // 00435E26 mov [edi], ecx
    if (ua >= ub) {  // 00435E28 jb 0x00435E3F
        c.edx = c.esi + 0x3u;  // 00435E2A lea edx, [esi+0x03]
        Push(c, c.edx);  // 00435E2D push edx
        Push(c, c.esi);  // 00435E2E push esi
        c.ecx = c.esp + 0x24u;  // 00435E2F lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00435E38);  // 00435E33 call 0x00015A90
        c.eax = R32(c.esp + 0x1Cu);  // 00435E38 mov eax, [esp+0x1C]
        c.edi = c.eax + c.ebp * 1;  // 00435E3C lea edi, [eax+ebp*1]
    }
    Push(c, c.ecx);  // 00435E3F push ecx
    c.ecx = R32(c.edi);  // 00435E40 mov ecx, [edi]
    c.eax = c.esp;  // 00435E42 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00435E44 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00435E48 mov [eax], ecx
    CallAt(c, 0x001A3ED0, 0x00435E4F);  // 00435E4A call 0x001A3ED0
    c.edx = R32(0x8CE7B4u);  // 00435E4F mov edx, [0x008CE7B4]
    W32(c.eax, c.edx);  // 00435E55 mov [eax], edx
    c.eax = R32(c.esp + 0x28u);  // 00435E57 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00435E5B add esp, 0x04
    if (c.ebx >= c.eax) {  // 00435E60 jb 0x00435E77
        c.eax = c.esi + 0x3u;  // 00435E62 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00435E65 push eax
        Push(c, c.esi);  // 00435E66 push esi
        c.ecx = c.esp + 0x24u;  // 00435E67 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00435E70);  // 00435E6B call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 00435E70 mov ecx, [esp+0x1C]
        c.edi = c.ecx + c.ebp * 1;  // 00435E74 lea edi, [ecx+ebp*1]
    }
    c.edx = R32(c.edi);  // 00435E77 mov edx, [edi]
    Push(c, 0x1u);  // 00435E79 push 0x01
    Push(c, c.edx);  // 00435E7B push edx
    CallAt(c, R32(0x922D14u), 0x00435E82);  // 00435E7C call [0x00922D14]
    c.eax = R32(c.esp + 0x2Cu);  // 00435E82 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00435E86 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00435E8B jb 0x00435EA2
        c.eax = c.esi + 0x3u;  // 00435E8D lea eax, [esi+0x03]
        Push(c, c.eax);  // 00435E90 push eax
        Push(c, c.esi);  // 00435E91 push esi
        c.ecx = c.esp + 0x24u;  // 00435E92 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00435E9B);  // 00435E96 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 00435E9B mov ecx, [esp+0x1C]
        c.edi = c.ecx + c.ebp * 1;  // 00435E9F lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 00435EA2 mov eax, edi
    c.ebx = R32(c.eax);  // 00435EA4 mov ebx, [eax]
    Push(c, 0x10u);  // 00435EA6 push 0x10
    CallAt(c, R32(0x922928u), 0x00435EAE);  // 00435EA8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00435EAE add esp, 0x04
    if (c.eax != 0) {  // 00435EB3 jz 0x00435ECE
        c.edx = R32(c.esp + 0x10u);  // 00435EB5 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4A28u);  // 00435EB9 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x41E6A0u);  // 00435EBF mov dword ptr [eax+0x04], 0x41E6A0
        W32(c.eax + 0x8u, c.ebx);  // 00435EC6 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edx);  // 00435EC9 mov [eax+0x0C], edx
        goto loc_00435ED0;  // 00435ECC jmp 0x00435ED0
    }
    c.eax = 0u;  // 00435ECE xor eax, eax
loc_00435ED0:
    Push(c, 0x0u);  // 00435ED0 push 0x00
    Push(c, c.eax);  // 00435ED2 push eax
    Push(c, c.ebx);  // 00435ED3 push ebx
    Push(c, 0x0u);  // 00435ED4 push 0x00
    Push(c, 0x0u);  // 00435ED6 push 0x00
    Push(c, 0x0u);  // 00435ED8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00435EE0);  // 00435EDA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00435EE0 add esp, 0x18
    Push(c, 0x7F69B8u);  // 00435EE3 push 0x7F69B8
    c.ecx = c.esp + 0x18u;  // 00435EE8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00435EF1);  // 00435EEC call 0x0011EB50
    c.ecx = R32(c.esp + 0x24u);  // 00435EF1 mov ecx, [esp+0x24]
    c.eax = c.esi - 0x1u;  // 00435EF5 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 00435EFA mov byte ptr [esp+0x3C], 0x05
    if (ua >= ub) {  // 00435EFF jb 0x00435F16
        c.eax = c.esi + 0x3u;  // 00435F01 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00435F04 push eax
        Push(c, c.esi);  // 00435F05 push esi
        c.ecx = c.esp + 0x24u;  // 00435F06 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00435F0F);  // 00435F0A call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 00435F0F mov ecx, [esp+0x1C]
        c.edi = c.ecx + c.ebp * 1;  // 00435F13 lea edi, [ecx+ebp*1]
    }
    Push(c, c.ecx);  // 00435F16 push ecx
    c.edx = c.esp + 0x18u;  // 00435F17 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00435F1B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00435F1D mov [esp+0x1C], esp
    Push(c, c.edx);  // 00435F21 push edx
    CallAt(c, 0x0011D5E0, 0x00435F27);  // 00435F22 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00435F27 mov eax, [edi]
    Push(c, c.eax);  // 00435F29 push eax
    CallAt(c, R32(0x922C2Cu), 0x00435F30);  // 00435F2A call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 00435F30 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00435F33 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00435F37 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x00435F41);  // 00435F3C call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00435F41 mov ecx, [esp+0x24]
    c.eax = c.esi - 0x1u;  // 00435F45 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00435F4A jb 0x00435F61
        c.ecx = c.esi + 0x3u;  // 00435F4C lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00435F4F push ecx
        Push(c, c.esi);  // 00435F50 push esi
        c.ecx = c.esp + 0x24u;  // 00435F51 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00435F5A);  // 00435F55 call 0x00015A90
        c.edx = R32(c.esp + 0x1Cu);  // 00435F5A mov edx, [esp+0x1C]
        c.edi = c.edx + c.ebp * 1;  // 00435F5E lea edi, [edx+ebp*1]
    }
    c.edx = R32(c.esp + 0x10u);  // 00435F61 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 00435F65 push ecx
    c.ecx = R32(c.edi);  // 00435F66 mov ecx, [edi]
    c.eax = c.esp;  // 00435F68 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00435F6A mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00435F6E push ecx
    W32(c.eax, c.ecx);  // 00435F6F mov [eax], ecx
    c.eax = c.esp;  // 00435F71 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00435F73 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00435F77 mov [eax], edx
    CallAt(c, 0x00159DE0, 0x00435F7E);  // 00435F79 call 0x00159DE0
    c.ecx = R32(c.esp + 0x38u);  // 00435F7E mov ecx, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 00435F82 add esp, 0x08
    c.esi = c.esi + 1u;  // 00435F85 inc esi
    c.edx = 0u;  // 00435F86 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00435F88 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00435F8B add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00435F90 setl dl
    c.eax = c.edx;  // 00435F93 mov eax, edx
    if (c.eax != 0) goto loc_00435DC1;  // 00435F97 jnz 0x00435DC1
    c.esi = R32(c.esp + 0x10u);  // 00435F9D mov esi, [esp+0x10]
    c.ebx = R32(c.esp + 0x1Cu);  // 00435FA1 mov ebx, [esp+0x1C]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00435FA5 or ebp, 0xFFFFFFFF
    c.edi = 0u;  // 00435FA8 xor edi, edi
loc_00435FAA:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00435FAA movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00435FB2 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00435FB8 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x18u);  // 00435FC0 push 0x18
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00435FC2 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x00435FCE);  // 00435FC8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00435FCE add esp, 0x04
    if (c.eax != c.edi) {  // 00435FD3 jz 0x00435FFC
        c.ecx = R32(c.esp + 0x18u);  // 00435FD5 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 00435FD9 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A04u);  // 00435FDD mov dword ptr [eax], 0x7F4A04
        W32(c.eax + 0x4u, 0x430370u);  // 00435FE3 mov dword ptr [eax+0x04], 0x430370
        W32(c.eax + 0x8u, c.esi);  // 00435FEA mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1F4u);  // 00435FED mov dword ptr [eax+0x0C], 0x1F4
        W32(c.eax + 0x10u, c.ecx);  // 00435FF4 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 00435FF7 mov [eax+0x14], edx
        goto loc_00435FFE;  // 00435FFA jmp 0x00435FFE
    }
    c.eax = 0u;  // 00435FFC xor eax, eax
loc_00435FFE:
    Push(c, c.edi);  // 00435FFE push edi
    Push(c, c.eax);  // 00435FFF push eax
    Push(c, c.esi);  // 00436000 push esi
    Push(c, c.edi);  // 00436001 push edi
    Push(c, c.edi);  // 00436002 push edi
    Push(c, c.edi);  // 00436003 push edi
    CallAt(c, R32(0x92216Cu), 0x0043600A);  // 00436004 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0043600A add esp, 0x18
    c.eax = 0xA05165ADu;  // 0043600D mov eax, 0xA05165AD
    Push(c, c.eax);  // 00436012 push eax
    Push(c, c.ecx);  // 00436013 push ecx
    c.eax = c.esp;  // 00436014 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00436016 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0043601A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00436021);  // 0043601C call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00436021 add esp, 0x04
    c.eax = c.esp;  // 00436024 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00436026 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0043602A mov [eax], esi
    CallAt(c, 0x001485F0, 0x00436031);  // 0043602C call 0x001485F0
    c.eax = R32(0x921CBCu);  // 00436031 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00436036 add esp, 0x04
    if (c.eax != c.edi) {  // 0043603B jz 0x00436042
        c.eax = c.eax + 0x4u;  // 0043603D add eax, 0x04
        goto loc_00436044;  // 00436040 jmp 0x00436044
    }
    c.eax = 0u;  // 00436042 xor eax, eax
loc_00436044:
    c.eax = R32(c.eax);  // 00436044 mov eax, [eax]
    Push(c, 0x47845E90u);  // 00436046 push 0x47845E90
    Push(c, c.eax);  // 0043604B push eax
    CallAt(c, R32(0x9221A4u), 0x00436052);  // 0043604C call [0x009221A4]
    Push(c, 0x3F800000u);  // 00436052 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0043605C);  // 00436057 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0043605C add esp, 0x0C
    Push(c, 0x7F699Cu);  // 0043605F push 0x7F699C
    c.ecx = c.esp + 0x1Cu;  // 00436064 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0043606D);  // 00436068 call 0x0011EB50
    Push(c, c.eax);  // 0043606D push eax
    Push(c, c.ecx);  // 0043606E push ecx
    c.ecx = R32(0x921CBCu);  // 0043606F mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 00436075 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 0043607B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0043607D mov [esp+0x1C], esp
    Push(c, 0x425640u);  // 00436081 push 0x425640
    Push(c, c.edi);  // 00436086 push edi
    Push(c, c.edi);  // 00436087 push edi
    Push(c, c.edi);  // 00436088 push edi
    Push(c, c.edi);  // 00436089 push edi
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 0043608A mov byte ptr [esp+0x58], 0x06
    W32(c.eax, c.edx);  // 0043608F mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00436096);  // 00436091 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00436096 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00436099 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0043609D mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x004360A7);  // 004360A2 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004360A7 mov eax, [0x00921CBC]
    if (c.eax != c.edi) {  // 004360AE jz 0x004360B5
        c.ecx = c.eax + 0x4u;  // 004360B0 lea ecx, [eax+0x04]
        goto loc_004360B7;  // 004360B3 jmp 0x004360B7
    }
    c.ecx = 0u;  // 004360B5 xor ecx, ecx
loc_004360B7:
    LoadSS(c, 0, R32(0x7F4D78u));  // 004360B7 movss xmm0, dword ptr [0x007F4D78]
    Push(c, c.ecx);  // 004360BF push ecx
    c.eax = c.esp;  // 004360C0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004360C2 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004360C6 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004360C7 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 004360CB mov ecx, [ecx]
    c.eax = c.esp;  // 004360CD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004360CF mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004360D3 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x004360DA);  // 004360D5 call 0x0041BE80
    c.esp = c.esp + 0x8u;  // 004360DA add esp, 0x08
    ua = c.ebx; ub = c.edi;
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 004360DF mov byte ptr [esp+0x3C], 0x02
    if (ua != ub) {  // 004360E4 jz 0x004360EF
        Push(c, c.ebx);  // 004360E6 push ebx
        CallAt(c, 0x002F5E10, 0x004360EC);  // 004360E7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004360EC add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 004360EF mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, c.ebp);  // 004360F5 mov [esp+0x3C], ebp
    if (ua != ub) {  // 004360F9 jz 0x00436104
        Push(c, c.eax);  // 004360FB push eax
        CallAt(c, 0x002F5E10, 0x00436101);  // 004360FC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00436101 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 00436104 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00436108 pop edi
    c.esi = Pop(c);  // 00436109 pop esi
    c.ebp = Pop(c);  // 0043610A pop ebp
    W32(c.fs_base, c.ecx);  // 0043610B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00436112 pop ebx
    c.esp = c.esp + 0x30u;  // 00436113 add esp, 0x30
    return Ret(c);  // 00436116 ret
}

// BroLvl_prologue_ArtilleryImpact (00447700): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_water"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), DynArray_Resize4_PROLOGUE (2 times), DynArray_Reserve12_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, Scr_Free (2 times); in an SEH frame, its script strings released
void BroLvl_prologue_ArtilleryImpact(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00447700 push 0xFFFFFFFF
    Push(c, 0x33CFA0u);  // 00447702 push 0x33CFA0
    c.eax = R32(c.fs_base);  // 00447707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044770D push eax
    W32(c.fs_base, c.esp);  // 0044770E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00447715 sub esp, 0x18
    Push(c, c.ebx);  // 00447718 push ebx
    Push(c, c.ebp);  // 00447719 push ebp
    Push(c, c.esi);  // 0044771A push esi
    Push(c, c.edi);  // 0044771B push edi
    c.esi = R32(0x921CBCu);  // 0044771C mov esi, [0x00921CBC]
    c.eax = c.esp + 0x14u;  // 00447722 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00447726 push eax
    c.ecx = c.esp + 0x14u;  // 00447727 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 0044772B add esi, 0x2E8
    Push(c, c.ecx);  // 00447731 push ecx
    c.edi = 0x8C7CA2FFu;  // 00447732 mov edi, 0x8C7CA2FF
    c.ecx = c.esi;  // 00447737 mov ecx, esi
    W32(c.esp + 0x38u, 0x1u);  // 00447739 mov dword ptr [esp+0x38], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 00447741 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x0044774A);  // 00447745 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044774A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0044774D mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00447753 jnz 0x00447776
        c.edx = R32(0x922EC0u);  // 00447755 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x20u;  // 0044775B lea eax, [esp+0x20]
        Push(c, c.eax);  // 0044775F push eax
        c.ecx = c.esp + 0x1Cu;  // 00447760 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00447764 push ecx
        c.ecx = c.esi;  // 00447765 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 00447767 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.edx);  // 0044776B mov [esp+0x2C], edx
        CallAt(c, 0x004608A0, 0x00447774);  // 0044776F call 0x004608A0
        c.eax = R32(c.eax);  // 00447774 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 00447776 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921CBCu);  // 0044777D mov esi, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 00447783 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00447787 push edx
    c.eax = c.esp + 0x14u;  // 00447788 lea eax, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 0044778C add esi, 0x208
    Push(c, c.eax);  // 00447792 push eax
    c.ecx = c.esi;  // 00447793 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 00447795 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x0044779E);  // 00447799 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044779E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 004477A1 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 004477A7 jnz 0x004477CA
        c.ecx = R32(0x922EC0u);  // 004477A9 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 004477AF lea edx, [esp+0x20]
        Push(c, c.edx);  // 004477B3 push edx
        c.eax = c.esp + 0x1Cu;  // 004477B4 lea eax, [esp+0x1C]
        W32(c.esp + 0x28u, c.ecx);  // 004477B8 mov [esp+0x28], ecx
        Push(c, c.eax);  // 004477BC push eax
        c.ecx = c.esi;  // 004477BD mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 004477BF mov [esp+0x28], edi
        CallAt(c, 0x004608A0, 0x004477C8);  // 004477C3 call 0x004608A0
        c.eax = R32(c.eax);  // 004477C8 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x9u);  // 004477CA mov dword ptr [eax+0x0C], 0x09
    c.esi = R32(0x921CBCu);  // 004477D1 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x14u;  // 004477D7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004477DB push ecx
    c.edx = c.esp + 0x14u;  // 004477DC lea edx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 004477E0 add esi, 0x71C
    Push(c, c.edx);  // 004477E6 push edx
    c.ecx = c.esi;  // 004477E7 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 004477E9 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x004477F2);  // 004477ED call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004477F2 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 004477F5 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 004477FB jnz 0x0044781D
        c.eax = R32(0x922EC0u);  // 004477FD mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x20u;  // 00447802 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00447806 push ecx
        c.edx = c.esp + 0x1Cu;  // 00447807 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0044780B push edx
        c.ecx = c.esi;  // 0044780C mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 0044780E mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.eax);  // 00447812 mov [esp+0x2C], eax
        CallAt(c, 0x004608A0, 0x0044781B);  // 00447816 call 0x004608A0
        c.eax = R32(c.eax);  // 0044781B mov eax, [eax]
    }
    c.ebp = 0u;  // 0044781D xor ebp, ebp
    W32(c.eax + 0xCu, c.ebp);  // 0044781F mov [eax+0x0C], ebp
    c.ecx = R32(0x921CBCu);  // 00447822 mov ecx, [0x00921CBC]
    Push(c, 0x7F7ABCu);  // 00447828 push 0x7F7ABC
    c.eax = c.esp + 0x18u;  // 0044782D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00447831 push eax
    c.ecx = c.ecx + 0x488u;  // 00447832 add ecx, 0x488
    W32(c.esp + 0x1Cu, c.edi);  // 00447838 mov [esp+0x1C], edi
    CallAt(c, 0x00461120, 0x00447841);  // 0044783C call 0x00461120
    c.ecx = c.eax;  // 00447841 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00447848);  // 00447843 call 0x0011DD20
    c.esi = R32(0x921CBCu);  // 00447848 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x14u;  // 0044784E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00447852 push ecx
    c.edx = c.esp + 0x14u;  // 00447853 lea edx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 00447857 add esi, 0x2E8
    c.edi = 0xD4F7F8B4u;  // 0044785D mov edi, 0xD4F7F8B4
    Push(c, c.edx);  // 00447862 push edx
    c.ecx = c.esi;  // 00447863 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 00447865 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x0044786E);  // 00447869 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044786E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00447871 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00447877 jnz 0x00447899
        c.eax = R32(0x922EC0u);  // 00447879 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x20u;  // 0044787E lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00447882 push ecx
        c.edx = c.esp + 0x1Cu;  // 00447883 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00447887 push edx
        c.ecx = c.esi;  // 00447888 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 0044788A mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.eax);  // 0044788E mov [esp+0x2C], eax
        CallAt(c, 0x004608A0, 0x00447897);  // 00447892 call 0x004608A0
        c.eax = R32(c.eax);  // 00447897 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 00447899 mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921CBCu);  // 004478A0 mov esi, [0x00921CBC]
    c.eax = c.esp + 0x14u;  // 004478A6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004478AA push eax
    c.ecx = c.esp + 0x14u;  // 004478AB lea ecx, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 004478AF add esi, 0x208
    Push(c, c.ecx);  // 004478B5 push ecx
    c.ecx = c.esi;  // 004478B6 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 004478B8 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x004478C1);  // 004478BC call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004478C1 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 004478C4 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 004478CA jnz 0x004478ED
        c.edx = R32(0x922EC0u);  // 004478CC mov edx, [0x00922EC0]
        c.eax = c.esp + 0x20u;  // 004478D2 lea eax, [esp+0x20]
        Push(c, c.eax);  // 004478D6 push eax
        c.ecx = c.esp + 0x1Cu;  // 004478D7 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004478DB push ecx
        c.ecx = c.esi;  // 004478DC mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 004478DE mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.edx);  // 004478E2 mov [esp+0x2C], edx
        CallAt(c, 0x004608A0, 0x004478EB);  // 004478E6 call 0x004608A0
        c.eax = R32(c.eax);  // 004478EB mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x7u);  // 004478ED mov dword ptr [eax+0x0C], 0x07
    c.esi = R32(0x921CBCu);  // 004478F4 mov esi, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 004478FA lea edx, [esp+0x14]
    Push(c, c.edx);  // 004478FE push edx
    c.eax = c.esp + 0x14u;  // 004478FF lea eax, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 00447903 add esi, 0x71C
    Push(c, c.eax);  // 00447909 push eax
    c.ecx = c.esi;  // 0044790A mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 0044790C mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x00447915);  // 00447910 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00447915 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00447918 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044791E jnz 0x00447941
        c.ecx = R32(0x922EC0u);  // 00447920 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 00447926 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0044792A push edx
        c.eax = c.esp + 0x1Cu;  // 0044792B lea eax, [esp+0x1C]
        W32(c.esp + 0x28u, c.ecx);  // 0044792F mov [esp+0x28], ecx
        Push(c, c.eax);  // 00447933 push eax
        c.ecx = c.esi;  // 00447934 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 00447936 mov [esp+0x28], edi
        CallAt(c, 0x004608A0, 0x0044793F);  // 0044793A call 0x004608A0
        c.eax = R32(c.eax);  // 0044793F mov eax, [eax]
    }
    Push(c, 0x7F7C7Cu);  // 00447941 push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 00447946 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0044794A push ecx
    W32(c.eax + 0xCu, c.ebp);  // 0044794B mov [eax+0x0C], ebp
    c.ecx = R32(0x921CBCu);  // 0044794E mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x488u;  // 00447954 add ecx, 0x488
    W32(c.esp + 0x1Cu, c.edi);  // 0044795A mov [esp+0x1C], edi
    CallAt(c, 0x00461120, 0x00447963);  // 0044795E call 0x00461120
    c.ecx = c.eax;  // 00447963 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044796A);  // 00447965 call 0x0011DD20
    c.edx = R32(c.esp + 0x44u);  // 0044796A mov edx, [esp+0x44]
    c.eax = 0u;  // 0044796E xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00447972 setnle al
    W32(c.esp + 0x14u, c.edi);  // 00447975 mov [esp+0x14], edi
    if (c.eax == c.ebp) goto loc_00447ACD;  // 0044797B jz 0x00447ACD
    c.edx = R32(c.esp + 0x54u);  // 00447981 mov edx, [esp+0x54]
    W32(c.esp + 0x18u, c.edx);  // 00447985 mov [esp+0x18], edx
    W32(c.esp + 0x10u, c.ebp);  // 00447989 mov [esp+0x10], ebp
    c.esi = 0x1u;  // 0044798D mov esi, 0x01
    goto loc_004479A0;  // 00447992 jmp 0x004479A0
loc_00447994:
    c.edi = 0xD4F7F8B4u;  // 00447994 mov edi, 0xD4F7F8B4
    c.esp = c.esp;  // 00447999 lea esp, [esp]
loc_004479A0:
    c.eax = R32(c.esp + 0x50u);  // 004479A0 mov eax, [esp+0x50]
    c.ebx = c.esi - 0x1u;  // 004479A4 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 004479A9 jnb 0x004479B3
        c.eax = R32(c.esp + 0x48u);  // 004479AB mov eax, [esp+0x48]
        c.eax = c.eax + c.ebp;  // 004479AF add eax, ebp
        goto loc_004479C8;  // 004479B1 jmp 0x004479C8
    }
    c.ecx = c.esi + 0x3u;  // 004479B3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004479B6 push ecx
    Push(c, c.esi);  // 004479B7 push esi
    c.ecx = c.esp + 0x50u;  // 004479B8 lea ecx, [esp+0x50]
    CallAt(c, 0x0045CAD0, 0x004479C1);  // 004479BC call 0x0045CAD0
    c.edx = R32(c.esp + 0x48u);  // 004479C1 mov edx, [esp+0x48]
    c.eax = c.edx + c.ebp * 1;  // 004479C5 lea eax, [edx+ebp*1]
loc_004479C8:
    if (R32(c.eax) == 0x1u) {  // 004479CB jnz 0x004479D3
        W32(c.esp + 0x14u, c.edi);  // 004479CD mov [esp+0x14], edi
        goto loc_004479FB;  // 004479D1 jmp 0x004479FB
    }
    if (c.ebx >= R32(c.esp + 0x50u)) {  // 004479D7 jb 0x004479EE
        c.eax = c.esi + 0x3u;  // 004479D9 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004479DC push eax
        Push(c, c.esi);  // 004479DD push esi
        c.ecx = c.esp + 0x50u;  // 004479DE lea ecx, [esp+0x50]
        CallAt(c, 0x0045CAD0, 0x004479E7);  // 004479E2 call 0x0045CAD0
        c.ecx = R32(c.esp + 0x48u);  // 004479E7 mov ecx, [esp+0x48]
        c.eax = c.ecx + c.ebp * 1;  // 004479EB lea eax, [ecx+ebp*1]
    }
    if (R32(c.eax) != 0x2u) goto loc_004479FB;  // 004479F1 jnz 0x004479FB
    W32(c.esp + 0x14u, 0x8C7CA2FFu);  // 004479F3 mov dword ptr [esp+0x14], 0x8C7CA2FF
loc_004479FB:
    c.eax = R32(0x921CBCu);  // 004479FB mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00447A02 jz 0x00447A09
        c.edi = c.eax + 0x4u;  // 00447A04 lea edi, [eax+0x04]
        goto loc_00447A0B;  // 00447A07 jmp 0x00447A0B
    }
    c.edi = 0u;  // 00447A09 xor edi, edi
loc_00447A0B:
    if (c.ebx < R32(c.esp + 0x44u)) {  // 00447A0F jnb 0x00447A1E
        c.edx = R32(c.esp + 0x3Cu);  // 00447A11 mov edx, [esp+0x3C]
        c.eax = R32(c.esp + 0x10u);  // 00447A15 mov eax, [esp+0x10]
        c.ebx = c.eax + c.edx * 1;  // 00447A19 lea ebx, [eax+edx*1]
        goto loc_00447A37;  // 00447A1C jmp 0x00447A37
    }
    c.ecx = c.esi + 0x3u;  // 00447A1E lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00447A21 push ecx
    Push(c, c.esi);  // 00447A22 push esi
    c.ecx = c.esp + 0x44u;  // 00447A23 lea ecx, [esp+0x44]
    CallAt(c, 0x0045CDE0, 0x00447A2C);  // 00447A27 call 0x0045CDE0
    c.edx = R32(c.esp + 0x10u);  // 00447A2C mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x3Cu);  // 00447A30 mov eax, [esp+0x3C]
    c.ebx = c.edx + c.eax * 1;  // 00447A34 lea ebx, [edx+eax*1]
loc_00447A37:
    c.edi = R32(c.edi);  // 00447A37 mov edi, [edi]
    Push(c, 0x1Cu);  // 00447A39 push 0x1C
    CallAt(c, R32(0x922928u), 0x00447A41);  // 00447A3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00447A41 add esp, 0x04
    if (c.eax != 0) {  // 00447A46 jz 0x00447A74
        W32(c.eax, 0x7F4BD8u);  // 00447A48 mov dword ptr [eax], 0x7F4BD8
        W32(c.eax + 0x4u, 0x41EE80u);  // 00447A4E mov dword ptr [eax+0x04], 0x41EE80
        W32(c.eax + 0x8u, c.edi);  // 00447A55 mov [eax+0x08], edi
        c.edx = R32(c.ebx);  // 00447A58 mov edx, [ebx]
        c.ecx = c.eax + 0xCu;  // 00447A5A lea ecx, [eax+0x0C]
        W32(c.ecx, c.edx);  // 00447A5D mov [ecx], edx
        c.edx = R32(c.ebx + 0x4u);  // 00447A5F mov edx, [ebx+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 00447A62 mov [ecx+0x04], edx
        c.edx = R32(c.ebx + 0x8u);  // 00447A65 mov edx, [ebx+0x08]
        W32(c.ecx + 0x8u, c.edx);  // 00447A68 mov [ecx+0x08], edx
        c.ecx = R32(c.esp + 0x14u);  // 00447A6B mov ecx, [esp+0x14]
        W32(c.eax + 0x18u, c.ecx);  // 00447A6F mov [eax+0x18], ecx
        goto loc_00447A76;  // 00447A72 jmp 0x00447A76
    }
    c.eax = 0u;  // 00447A74 xor eax, eax
loc_00447A76:
    Push(c, 0x0u);  // 00447A76 push 0x00
    Push(c, c.eax);  // 00447A78 push eax
    Push(c, c.edi);  // 00447A79 push edi
    Push(c, 0x0u);  // 00447A7A push 0x00
    Push(c, 0x0u);  // 00447A7C push 0x00
    Push(c, 0x0u);  // 00447A7E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00447A86);  // 00447A80 call [0x0092216C]
    c.edx = R32(c.esp + 0x70u);  // 00447A86 mov edx, [esp+0x70]
    Push(c, c.edx);  // 00447A8A push edx
    CallAt(c, R32(0x922230u), 0x00447A91);  // 00447A8B call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00447A91 fadd [esp+0x34]
    FstpF(c, c.esp + 0x3Cu);  // 00447A95 fstp [esp+0x3C]
    c.eax = R32(c.esp + 0x3Cu);  // 00447A99 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00447A9D push eax
    CallAt(c, 0x0011E4F0, 0x00447AA3);  // 00447A9E call 0x0011E4F0
    c.edi = R32(c.esp + 0x30u);  // 00447AA3 mov edi, [esp+0x30]
    c.edx = R32(c.esp + 0x64u);  // 00447AA7 mov edx, [esp+0x64]
    c.esp = c.esp + 0x20u;  // 00447AAB add esp, 0x20
    c.ebp = c.ebp + 0x4u;  // 00447AAE add ebp, 0x04
    c.esi = c.esi + 1u;  // 00447AB1 inc esi
    c.edi = c.edi + 0xCu;  // 00447AB2 add edi, 0x0C
    c.eax = 0u;  // 00447AB5 xor eax, eax
    c.ecx = c.esi - 0x1u;  // 00447AB7 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 00447ABC setl al
    W32(c.esp + 0x10u, c.edi);  // 00447ABF mov [esp+0x10], edi
    if (c.eax != 0) goto loc_00447994;  // 00447AC5 jnz 0x00447994
    c.ebp = 0u;  // 00447ACB xor ebp, ebp
loc_00447ACD:
    c.eax = R32(c.esp + 0x3Cu);  // 00447ACD mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00447AD3 mov byte ptr [esp+0x30], 0x00
    if (ua != ub) {  // 00447AD8 jz 0x00447AE3
        Push(c, c.eax);  // 00447ADA push eax
        CallAt(c, 0x002F5E10, 0x00447AE0);  // 00447ADB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00447AE0 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x48u);  // 00447AE3 mov eax, [esp+0x48]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00447AE9 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 00447AF1 jz 0x00447AFC
        Push(c, c.eax);  // 00447AF3 push eax
        CallAt(c, 0x002F5E10, 0x00447AF9);  // 00447AF4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00447AF9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00447AFC mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00447B00 pop edi
    c.esi = Pop(c);  // 00447B01 pop esi
    c.ebp = Pop(c);  // 00447B02 pop ebp
    W32(c.fs_base, c.ecx);  // 00447B03 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00447B0A pop ebx
    c.esp = c.esp + 0x24u;  // 00447B0B add esp, 0x24
    return Ret(c);  // 00447B0E ret
}

// LevelScript_prologue_InternalMain (004581E0): calls the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's GScr_SetCvar ("r_zfar"), the script interface's GScr_SetCvar ("r_lightscale"), the script interface's GScr_GetCvarInt ("artist"), the script interface's GScr_SetCvar ("do_test"), BroLvl_prologue_DistantFlakFx, BroLvl_prologue_SetLevelTexts, BroLvl_prologue_InitDialogueBloomfield, BroLvl_prologue_InitDialogueKelly, BroLvl_prologue_InitLevelTables, BroLvl_prologue_InitLevelEntArrays, BroLvl_prologue_SetupDrones, BroLvl_prologue_RegisterFourKeys, Scr_Wait, Scr_GetEntArray ("event1_drones1"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("c_1stInffall_Multi_3A"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Bro__load_gmi__main, BroScr_Nop, BroLvl_prologue_InitVehicleSpawners, BroLvl_prologue_SetLevelTexts, BroLvl_prologue_InitDialogueBloomfield, BroLvl_prologue_InitDialogueKelly, BroLvl_prologue_InitLevelTables, BroLvl_prologue_InitLevelEntArrays, BroLvl_prologue_SetupDrones, BroLvl_prologue_RegisterFourKeys, BroLvl_prologue_DistantFlakFxThen4217B0, BroLvl_prologue_InitDvarDefaults ("artillery_generic", "artillery_dirt"), BroLvl_prologue_StartCheckpointThread, BroLvl_prologue_SetupSquad, Scr_GetEntArray ("garbage"), DynArray_Resize, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("prologue_squadcall::PlayerDeath"), the script interface's GScr_SetEntVar, BroLvl_prologue_Event1Intro, Scr_Free; sets to 1 the byte +0x88 of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAllCall_6, BroLvl_prologue_DroneDeathplant, BroLvl_prologue_InitMusic, BroLvl_prologue_FlickitRagdollTest; in an SEH frame, its script strings released
void LevelScript_prologue_InternalMain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004581E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004581E6 push 0xFFFFFFFF
    Push(c, 0x33DCEAu);  // 004581E8 push 0x33DCEA
    Push(c, c.eax);  // 004581ED push eax
    W32(c.fs_base, c.esp);  // 004581EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 004581F5 sub esp, 0x60
    Push(c, c.ebx);  // 004581F8 push ebx
    Push(c, c.ebp);  // 004581F9 push ebp
    Push(c, c.esi);  // 004581FA push esi
    Push(c, c.edi);  // 004581FB push edi
    Push(c, 0x45FA0000u);  // 004581FC push 0x45FA0000
    Push(c, 0x44160000u);  // 00458201 push 0x44160000
    CallAt(c, R32(0x922A08u), 0x0045820C);  // 00458206 call [0x00922A08]
    Push(c, 0x3E591687u);  // 0045820C push 0x3E591687
    Push(c, 0x3E5D2F1Bu);  // 00458211 push 0x3E5D2F1B
    Push(c, 0x3E828F5Cu);  // 00458216 push 0x3E828F5C
    CallAt(c, R32(0x922A10u), 0x00458221);  // 0045821B call [0x00922A10]
    Push(c, 0x7F8AECu);  // 00458221 push 0x7F8AEC
    Push(c, 0x83C34Cu);  // 00458226 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x00458231);  // 0045822B call [0x009222E4]
    Push(c, 0x82E058u);  // 00458231 push 0x82E058
    Push(c, 0x7F8ADCu);  // 00458236 push 0x7F8ADC
    CallAt(c, R32(0x9222E4u), 0x00458241);  // 0045823B call [0x009222E4]
    Push(c, 0x7F4CC4u);  // 00458241 push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x0045824C);  // 00458246 call [0x009222DC]
    c.esp = c.esp + 0x28u;  // 0045824C add esp, 0x28
    if (int32_t(c.eax) <= 0) goto loc_004584FB;  // 00458251 jle 0x004584FB
    Push(c, 0x82E098u);  // 00458257 push 0x82E098
    Push(c, 0x7F5FA0u);  // 0045825C push 0x7F5FA0
    CallAt(c, R32(0x9222E4u), 0x00458267);  // 00458261 call [0x009222E4]
    c.eax = R32(0x921CBCu);  // 00458267 mov eax, [0x00921CBC]
    c.ebx = 0u;  // 0045826C xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 0045826E add esp, 0x08
    if (c.eax != c.ebx) {  // 00458273 jz 0x0045827A
        c.ecx = c.eax + 0x4u;  // 00458275 lea ecx, [eax+0x04]
        goto loc_0045827C;  // 00458278 jmp 0x0045827C
    }
    c.ecx = 0u;  // 0045827A xor ecx, ecx
loc_0045827C:
    Push(c, c.ecx);  // 0045827C push ecx
    c.ecx = R32(c.ecx);  // 0045827D mov ecx, [ecx]
    c.eax = c.esp;  // 0045827F mov eax, esp
    W32(c.eax, c.ecx);  // 00458281 mov [eax], ecx
    CallAt(c, 0x00448880, 0x00458288);  // 00458283 call 0x00448880
    CallAt(c, 0x0044ED20, 0x0045828D);  // 00458288 call 0x0044ED20
    CallAt(c, 0x0044EDF0, 0x00458292);  // 0045828D call 0x0044EDF0
    CallAt(c, 0x0044F1E0, 0x00458297);  // 00458292 call 0x0044F1E0
    CallAt(c, 0x0044F4B0, 0x0045829C);  // 00458297 call 0x0044F4B0
    CallAt(c, 0x0044F5D0, 0x004582A1);  // 0045829C call 0x0044F5D0
    CallAt(c, 0x0044F690, 0x004582A6);  // 004582A1 call 0x0044F690
    CallAt(c, 0x0044FC20, 0x004582AB);  // 004582A6 call 0x0044FC20
    Push(c, 0x3F800000u);  // 004582AB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004582B5);  // 004582B0 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004582B5 add esp, 0x08
    W32(c.esp + 0x4Cu, c.ebx);  // 004582B8 mov [esp+0x4C], ebx
    W32(c.esp + 0x50u, c.ebx);  // 004582BC mov [esp+0x50], ebx
    W32(c.esp + 0x54u, c.ebx);  // 004582C0 mov [esp+0x54], ebx
    Push(c, 0x7F754Cu);  // 004582C4 push 0x7F754C
    c.ecx = c.esp + 0x18u;  // 004582C9 lea ecx, [esp+0x18]
    W32(c.esp + 0x7Cu, c.ebx);  // 004582CD mov [esp+0x7C], ebx
    CallAt(c, 0x0011EB50, 0x004582D6);  // 004582D1 call 0x0011EB50
    Push(c, c.ebx);  // 004582D6 push ebx
    c.edx = c.esp + 0x50u;  // 004582D7 lea edx, [esp+0x50]
    Push(c, c.edx);  // 004582DB push edx
    c.eax = 0xD786B4Cu;  // 004582DC mov eax, 0xD786B4C
    Push(c, c.eax);  // 004582E1 push eax
    c.eax = c.esp + 0x20u;  // 004582E2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004582E6 push eax
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 004582E7 mov byte ptr [esp+0x88], 0x01
    CallAt(c, 0x0011F5D0, 0x004582F4);  // 004582EF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004582F4 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004582F7 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 004582FB mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x00458304);  // 004582FF call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00458304 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0045830B jz 0x00458312
        c.esi = c.eax + 0x4u;  // 0045830D lea esi, [eax+0x04]
        goto loc_00458314;  // 00458310 jmp 0x00458314
    }
    c.esi = 0u;  // 00458312 xor esi, esi
loc_00458314:
    Push(c, 0x7F6644u);  // 00458314 push 0x7F6644
    c.ecx = c.esp + 0x24u;  // 00458319 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00458322);  // 0045831D call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 00458322 movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0x13u;  // 0045832A lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0045832E push ecx
    c.edx = c.esp + 0x20u;  // 0045832F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00458333 push edx
    c.ecx = c.esp + 0x20u;  // 00458334 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00458338 push ecx
    c.edx = c.esp + 0x20u;  // 00458339 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0045833D push edx
    Push(c, c.eax);  // 0045833E push eax
    c.eax = c.esp + 0x60u;  // 0045833F lea eax, [esp+0x60]
    Push(c, c.eax);  // 00458343 push eax
    Push(c, c.ecx);  // 00458344 push ecx
    c.ecx = R32(c.esi);  // 00458345 mov ecx, [esi]
    c.eax = c.esp;  // 00458347 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00458349 mov [esp+0x40], esp
    Push(c, 0x173710u);  // 0045834D push 0x173710
    Push(c, c.ebx);  // 00458352 push ebx
    Push(c, c.ebx);  // 00458353 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00458354 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 0045835A movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 00458362 push ebx
    Push(c, c.ebx);  // 00458363 push ebx
    W8(c.esp + 0xA8u, uint8_t(0x2u));  // 00458364 mov byte ptr [esp+0xA8], 0x02
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 0045836C mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00458370 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 00458376 mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 0045837A mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00458381);  // 0045837C call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00458381 add esp, 0x30
    c.ecx = c.esp + 0x20u;  // 00458384 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00458388 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x00458391);  // 0045838C call 0x0011D640
    c.edx = R32(0x921CD0u);  // 00458391 mov edx, [0x00921CD0]
    Push(c, c.edx);  // 00458397 push edx
    c.eax = c.esp + 0x5Cu;  // 00458398 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0045839C push eax
    CallAt(c, R32(0x922B20u), 0x004583A3);  // 0045839D call [0x00922B20]
    c.edi = R32(c.eax);  // 004583A3 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 004583A5 mov ebp, [eax+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 004583A8 mov ecx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 004583AB add esp, 0x08
    W32(c.esp + 0x34u, c.edi);  // 004583AE mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.ebp);  // 004583B2 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ecx);  // 004583B6 mov [esp+0x3C], ecx
    W32(c.esp + 0x1Cu, c.ebx);  // 004583BA mov [esp+0x1C], ebx
    c.edi = c.edi;  // 004583BE mov edi, edi
loc_004583C0:
    Push(c, 0x83AB98u);  // 004583C0 push 0x83AB98
    c.ecx = c.esp + 0x18u;  // 004583C5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004583CE);  // 004583C9 call 0x0011EB50
    c.edx = R32(0x921CD0u);  // 004583CE mov edx, [0x00921CD0]
    Push(c, c.edx);  // 004583D4 push edx
    c.eax = c.esp + 0x68u;  // 004583D5 lea eax, [esp+0x68]
    Push(c, c.eax);  // 004583D9 push eax
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 004583DA mov byte ptr [esp+0x80], 0x03
    CallAt(c, R32(0x922B20u), 0x004583E8);  // 004583E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004583E8 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 004583EA mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 004583EE mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 004583F1 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 004583F5 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 004583F8 push ebx
    c.ecx = c.esp + 0x64u;  // 004583F9 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 004583FD push ecx
    c.edx = c.esp + 0x24u;  // 004583FE lea edx, [esp+0x24]
    Push(c, c.edx);  // 00458402 push edx
    W32(c.esp + 0x74u, c.eax);  // 00458403 mov [esp+0x74], eax
    CallAt(c, R32(0x9222F0u), 0x0045840D);  // 00458407 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0045840D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00458410 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00458414 mov esi, eax
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00458416 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0045841F);  // 0045841A call 0x0011D640
    Push(c, 0x7F7244u);  // 0045841F push 0x7F7244
    c.ecx = c.esp + 0x1Cu;  // 00458424 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0045842D);  // 00458428 call 0x0011EB50
    Push(c, c.ebx);  // 0045842D push ebx
    c.eax = c.esp + 0x1Cu;  // 0045842E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00458432 push eax
    Push(c, c.esi);  // 00458433 push esi
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 00458434 mov byte ptr [esp+0x84], 0x04
    CallAt(c, R32(0x922548u), 0x00458442);  // 0045843C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00458442 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00458445 lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00458449 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x00458452);  // 0045844D call 0x0011D640
    Push(c, 0x18u);  // 00458452 push 0x18
    CallAt(c, R32(0x922928u), 0x0045845A);  // 00458454 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045845A add esp, 0x04
    if (c.eax != c.ebx) {  // 0045845F jz 0x00458482
        c.edx = R32(c.esp + 0x3Cu);  // 00458461 mov edx, [esp+0x3C]
        c.ecx = c.eax + 0xCu;  // 00458465 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00458468 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x4286D0u);  // 0045846E mov dword ptr [eax+0x04], 0x4286D0
        W32(c.eax + 0x8u, c.esi);  // 00458475 mov [eax+0x08], esi
        W32(c.ecx, c.edi);  // 00458478 mov [ecx], edi
        W32(c.ecx + 0x4u, c.ebp);  // 0045847A mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.edx);  // 0045847D mov [ecx+0x08], edx
        goto loc_00458484;  // 00458480 jmp 0x00458484
    }
    c.eax = 0u;  // 00458482 xor eax, eax
loc_00458484:
    Push(c, c.ebx);  // 00458484 push ebx
    Push(c, c.eax);  // 00458485 push eax
    Push(c, c.esi);  // 00458486 push esi
    Push(c, c.ebx);  // 00458487 push ebx
    Push(c, c.ebx);  // 00458488 push ebx
    Push(c, c.ebx);  // 00458489 push ebx
    CallAt(c, R32(0x92216Cu), 0x00458490);  // 0045848A call [0x0092216C]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00458490 movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00458496 movss xmm0, dword ptr [esp+0x50]
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0045849C movss xmm2, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB90u));  // 004584A2 addss xmm0, [0x0083EB90]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 004584AA movss [esp+0x60], xmm1
    c.eax = R32(c.esp + 0x60u);  // 004584B0 mov eax, [esp+0x60]
    W32(c.esp + 0x54u, c.eax);  // 004584B4 mov [esp+0x54], eax
    c.eax = R32(c.esp + 0x34u);  // 004584B8 mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 004584BC add esp, 0x18
    c.eax = c.eax + 1u;  // 004584BF inc eax
    c.ecx = 0u;  // 004584C0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x28u)) ? 1u : 0u);  // 004584C5 setl cl
    W32(c.esp + 0x1Cu, c.eax);  // 004584C8 mov [esp+0x1C], eax
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 004584CC movss [esp+0x40], xmm2
    c.edi = R32(c.esp + 0x40u);  // 004584D2 mov edi, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004584D6 movss [esp+0x44], xmm0
    c.ebp = R32(c.esp + 0x44u);  // 004584DC mov ebp, [esp+0x44]
    W32(c.esp + 0x34u, c.edi);  // 004584E0 mov [esp+0x34], edi
    c.eax = c.ecx;  // 004584E4 mov eax, ecx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.ebp);  // 004584E8 mov [esp+0x38], ebp
    if (ua != ub) goto loc_004583C0;  // 004584EC jnz 0x004583C0
    c.eax = R32(c.esp + 0x4Cu);  // 004584F2 mov eax, [esp+0x4C]
    goto loc_00458758;  // 004584F6 jmp 0x00458758
loc_004584FB:
    CallAt(c, 0x00148D10, 0x00458500);  // 004584FB call 0x00148D10
    CallAt(c, 0x0011FF70, 0x00458505);  // 00458500 call 0x0011FF70
    CallAt(c, 0x0041AA50, 0x0045850A);  // 00458505 call 0x0041AA50
    CallAt(c, 0x0044ED20, 0x0045850F);  // 0045850A call 0x0044ED20
    CallAt(c, 0x0044EDF0, 0x00458514);  // 0045850F call 0x0044EDF0
    CallAt(c, 0x0044F1E0, 0x00458519);  // 00458514 call 0x0044F1E0
    CallAt(c, 0x0044F4B0, 0x0045851E);  // 00458519 call 0x0044F4B0
    CallAt(c, 0x0044F5D0, 0x00458523);  // 0045851E call 0x0044F5D0
    CallAt(c, 0x0044F690, 0x00458528);  // 00458523 call 0x0044F690
    CallAt(c, 0x0044FC20, 0x0045852D);  // 00458528 call 0x0044FC20
    CallAt(c, 0x00448F30, 0x00458532);  // 0045852D call 0x00448F30
    c.edx = R32(0x921CBCu);  // 00458532 mov edx, [0x00921CBC]
    LoadSS(c, 0, R32(0x83EB20u));  // 00458538 movss xmm0, dword ptr [0x0083EB20]
    c.ebx = 0u;  // 00458540 xor ebx, ebx
    W8(c.edx + 0x8C0u, uint8_t((c.ebx & 0xFF)));  // 00458542 mov byte ptr [edx+0x8C0], bl
    c.eax = R32(0x921CBCu);  // 00458548 mov eax, [0x00921CBC]
    W32(c.eax + 0x844u, c.ebx);  // 0045854D mov [eax+0x844], ebx
    c.ecx = R32(0x921CBCu);  // 00458553 mov ecx, [0x00921CBC]
    c.esi = 0x5u;  // 00458559 mov esi, 0x05
    W32(c.ecx + 0xF8u, c.esi);  // 0045855E mov [ecx+0xF8], esi
    c.edx = R32(0x921CBCu);  // 00458564 mov edx, [0x00921CBC]
    W32(c.edx + 0x158u, c.esi);  // 0045856A mov [edx+0x158], esi
    c.eax = R32(0x921CBCu);  // 00458570 mov eax, [0x00921CBC]
    W32(c.eax + 0x544u, c.xmm[0].u[0]);  // 00458575 movss [eax+0x544], xmm0
    c.ecx = R32(0x921CBCu);  // 0045857D mov ecx, [0x00921CBC]
    Push(c, 0x7F50F0u);  // 00458583 push 0x7F50F0
    c.ecx = c.ecx + 0x264u;  // 00458588 add ecx, 0x264
    CallAt(c, 0x0011DD20, 0x00458593);  // 0045858E call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 00458593 mov ecx, [0x00921CBC]
    Push(c, 0x7F7C7Cu);  // 00458599 push 0x7F7C7C
    c.ecx = c.ecx + 0x6E8u;  // 0045859E add ecx, 0x6E8
    CallAt(c, 0x0011DD20, 0x004585A9);  // 004585A4 call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 004585A9 mov ecx, [0x00921CBC]
    W32(c.ecx + 0x5A8u, 0x3E8u);  // 004585AF mov dword ptr [ecx+0x5A8], 0x3E8
    CallAt(c, 0x0041BA60, 0x004585BE);  // 004585B9 call 0x0041BA60
    CallAt(c, 0x00457FD0, 0x004585C3);  // 004585BE call 0x00457FD0
    CallAt(c, 0x00428A10, 0x004585C8);  // 004585C3 call 0x00428A10
    W32(c.esp + 0x28u, c.ebx);  // 004585C8 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 004585CC mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 004585D0 mov [esp+0x30], ebx
    Push(c, 0x7F8AD4u);  // 004585D4 push 0x7F8AD4
    c.ecx = c.esp + 0x20u;  // 004585D9 lea ecx, [esp+0x20]
    W32(c.esp + 0x7Cu, c.esi);  // 004585DD mov [esp+0x7C], esi
    CallAt(c, 0x0011EB50, 0x004585E6);  // 004585E1 call 0x0011EB50
    Push(c, c.ebx);  // 004585E6 push ebx
    c.edx = c.esp + 0x2Cu;  // 004585E7 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004585EB push edx
    c.eax = 0xD786B4Cu;  // 004585EC mov eax, 0xD786B4C
    Push(c, c.eax);  // 004585F1 push eax
    c.eax = c.esp + 0x28u;  // 004585F2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004585F6 push eax
    W8(c.esp + 0x88u, uint8_t(0x6u));  // 004585F7 mov byte ptr [esp+0x88], 0x06
    CallAt(c, 0x0011F5D0, 0x00458604);  // 004585FF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00458604 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00458607 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 0045860B mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011D640, 0x00458615);  // 00458610 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 00458615 mov eax, [esp+0x30]
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_00458671;  // 0045861B jle 0x00458671
    c.ecx = 0u;  // 0045861D xor ecx, ecx
    c.esi = 0u;  // 0045861F xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00458623 setnle cl
    if (c.ecx == c.ebx) goto loc_00458671;  // 00458628 jz 0x00458671
    c.ebx = c.ebx;  // 0045862A lea ebx, [ebx]
loc_00458630:
    if (c.esi < c.eax) {  // 00458632 jnb 0x0045863D
        c.ecx = R32(c.esp + 0x28u);  // 00458634 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.esi * 4;  // 00458638 lea eax, [ecx+esi*4]
        goto loc_00458655;  // 0045863B jmp 0x00458655
    }
    c.eax = c.esi + 0x1u;  // 0045863D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00458640 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00458643 push edx
    Push(c, c.eax);  // 00458644 push eax
    c.ecx = c.esp + 0x30u;  // 00458645 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0045864E);  // 00458649 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0045864E mov eax, [esp+0x28]
    c.eax = c.eax + c.esi * 4;  // 00458652 lea eax, [eax+esi*4]
loc_00458655:
    c.eax = R32(c.eax);  // 00458655 mov eax, [eax]
    Push(c, c.eax);  // 00458657 push eax
    CallAt(c, R32(0x922540u), 0x0045865E);  // 00458658 call [0x00922540]
    c.eax = R32(c.esp + 0x34u);  // 0045865E mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00458662 add esp, 0x04
    c.esi = c.esi + 1u;  // 00458665 inc esi
    c.ecx = 0u;  // 00458666 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0045866A setl cl
    if (c.ecx != c.ebx) goto loc_00458630;  // 0045866F jnz 0x00458630
loc_00458671:
    c.eax = R32(0x921CBCu);  // 00458671 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00458678 jz 0x0045867F
        c.eax = c.eax + 0x4u;  // 0045867A add eax, 0x04
        goto loc_00458681;  // 0045867D jmp 0x00458681
    }
    c.eax = 0u;  // 0045867F xor eax, eax
loc_00458681:
    LoadSS(c, 0, R32(0x83EBF8u));  // 00458681 movss xmm0, dword ptr [0x0083EBF8]
    c.esi = R32(c.eax);  // 00458689 mov esi, [eax]
    Push(c, 0x14u);  // 0045868B push 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0045868D movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x00458699);  // 00458693 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00458699 add esp, 0x04
    if (c.eax != c.ebx) {  // 0045869E jz 0x004586C0
        c.ecx = R32(c.esp + 0x20u);  // 004586A0 mov ecx, [esp+0x20]
        W32(c.eax, 0x7F49ECu);  // 004586A4 mov dword ptr [eax], 0x7F49EC
        W32(c.eax + 0x4u, 0x41BC10u);  // 004586AA mov dword ptr [eax+0x04], 0x41BC10
        W32(c.eax + 0x8u, c.esi);  // 004586B1 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 004586B4 mov dword ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ecx);  // 004586BB mov [eax+0x10], ecx
        goto loc_004586C2;  // 004586BE jmp 0x004586C2
    }
    c.eax = 0u;  // 004586C0 xor eax, eax
loc_004586C2:
    Push(c, c.ebx);  // 004586C2 push ebx
    Push(c, c.eax);  // 004586C3 push eax
    Push(c, c.esi);  // 004586C4 push esi
    Push(c, c.ebx);  // 004586C5 push ebx
    Push(c, c.ebx);  // 004586C6 push ebx
    Push(c, c.ebx);  // 004586C7 push ebx
    CallAt(c, R32(0x92216Cu), 0x004586CE);  // 004586C8 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004586CE mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004586D3 add esp, 0x18
    if (c.eax != c.ebx) {  // 004586D8 jz 0x004586DF
        c.eax = c.eax + 0x4u;  // 004586DA add eax, 0x04
        goto loc_004586E1;  // 004586DD jmp 0x004586E1
    }
    c.eax = 0u;  // 004586DF xor eax, eax
loc_004586E1:
    c.esi = R32(c.eax);  // 004586E1 mov esi, [eax]
    Push(c, 0xCu);  // 004586E3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004586EB);  // 004586E5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004586EB add esp, 0x04
    if (c.eax != c.ebx) {  // 004586F0 jz 0x00458704
        W32(c.eax, 0x7F5BA0u);  // 004586F2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x438140u);  // 004586F8 mov dword ptr [eax+0x04], 0x438140
        W32(c.eax + 0x8u, c.esi);  // 004586FF mov [eax+0x08], esi
        goto loc_00458706;  // 00458702 jmp 0x00458706
    }
    c.eax = 0u;  // 00458704 xor eax, eax
loc_00458706:
    Push(c, c.ebx);  // 00458706 push ebx
    Push(c, c.eax);  // 00458707 push eax
    Push(c, c.esi);  // 00458708 push esi
    Push(c, c.ebx);  // 00458709 push ebx
    Push(c, c.ebx);  // 0045870A push ebx
    Push(c, c.ebx);  // 0045870B push ebx
    CallAt(c, R32(0x92216Cu), 0x00458712);  // 0045870C call [0x0092216C]
    c.edx = c.esp + 0x3Cu;  // 00458712 lea edx, [esp+0x3C]
    Push(c, 0x7F7200u);  // 00458716 push 0x7F7200
    Push(c, c.edx);  // 0045871B push edx
    CallAt(c, 0x0011D890, 0x00458721);  // 0045871C call 0x0011D890
    c.eax = R32(c.eax);  // 00458721 mov eax, [eax]
    Push(c, c.eax);  // 00458723 push eax
    c.eax = R32(0x921CD0u);  // 00458724 mov eax, [0x00921CD0]
    Push(c, 0x6730AE8u);  // 00458729 push 0x6730AE8
    Push(c, c.eax);  // 0045872E push eax
    CallAt(c, R32(0x9221BCu), 0x00458735);  // 0045872F call [0x009221BC]
    c.eax = R32(0x921CBCu);  // 00458735 mov eax, [0x00921CBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8C0u)));  // 0045873A mov cl, byte ptr [eax+0x8C0]
    c.esp = c.esp + 0x2Cu;  // 00458740 add esp, 0x2C
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00458754;  // 00458745 jnz 0x00458754
    if (R32(c.eax + 0x844u) != c.ebx) goto loc_00458754;  // 0045874D jnz 0x00458754
    CallAt(c, 0x00457720, 0x00458754);  // 0045874F call 0x00457720
loc_00458754:
    c.eax = R32(c.esp + 0x28u);  // 00458754 mov eax, [esp+0x28]
loc_00458758:
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0045875A mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != ub) {  // 00458762 jz 0x0045876D
        Push(c, c.eax);  // 00458764 push eax
        CallAt(c, 0x002F5E10, 0x0045876A);  // 00458765 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045876A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 0045876D mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 00458771 pop edi
    c.esi = Pop(c);  // 00458772 pop esi
    c.ebp = Pop(c);  // 00458773 pop ebp
    W32(c.fs_base, c.ecx);  // 00458774 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045877B pop ebx
    c.esp = c.esp + 0x6Cu;  // 0045877C add esp, 0x6C
    return Ret(c);  // 0045877F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00424AC0) { decomp::BroLvl_prologue_GrenadeThrowModel(ctx); }
DECOMP_FUNC(004258C0) { decomp::BroLvl_prologue_FlakVierlingFire(ctx); }
DECOMP_FUNC(00425ED0) { decomp::BroLvl_prologue_EndOn_ScrIface_Jump9E8_script_origin(ctx); }
DECOMP_FUNC(0042A820) { decomp::BroLvl_prologue_EndOn_DynArray_Reserve12_PROLOGUE_event2_ceiling_dust(ctx); }
DECOMP_FUNC(0042D3A0) { decomp::BroLvl_prologue_Event4DoorBash(ctx); }
DECOMP_FUNC(00435C30) { decomp::BroLvl_prologue_Event4Flak(ctx); }
DECOMP_FUNC(00447700) { decomp::BroLvl_prologue_ArtilleryImpact(ctx); }
DECOMP_FUNC(004581E0) { decomp::LevelScript_prologue_InternalMain(ctx); }
