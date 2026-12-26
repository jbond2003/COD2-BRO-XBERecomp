// script / KASSPASS mission section, agent 2 round 43: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasspass_EndOnString_Vehicle_SetSpeed_death (004F9ED0): calls Scr_EndOnString ("death"), the script interface's GScr_Vehicle_SetSpeed, Scr_Wait, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's Scr_Abs, the script interface's Scr_RandomFloat (3 times), the script interface's GScr_Vehicle_SetTurretTargetEnt, ScrField_Default_4D917BA7, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrField_Default_4D917BA7, Scr_Wait, the script interface's Scr_QueueNotify, ScrField_Default_4D917BA7, the script interface's ScrEnt_GetOrigin, BroLvl_kasspass_CallSlot922414, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_GetTagOrigin ("tag_flash"), the script interface's GScr_GetTagAngles ("tag_flash"), the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_SetAngles, the script interface's GScr_PlaySound ("panzerIV_turret"), the script interface's GScr_PlaySound ("artillery_generic"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_SetSpeedMode2, the script interface's Scr_RandomFloat, Scr_Wait (notify hashes 0xFFFFFFFF, 0x3F800000, 0x2F9D0580, 0x41C80000, 0x42C80000, 0x43960000, 0x40400000); sets to 1 the byte +0x0C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_EndOnString_Vehicle_SetSpeed_death(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F9ED0 push 0xFFFFFFFF
    Push(c, 0x346A01u);  // 004F9ED2 push 0x346A01
    c.eax = R32(c.fs_base);  // 004F9ED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F9EDD push eax
    W32(c.fs_base, c.esp);  // 004F9EDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x11Cu;  // 004F9EE5 sub esp, 0x11C
    Push(c, c.ebx);  // 004F9EEB push ebx
    Push(c, c.ebp);  // 004F9EEC push ebp
    Push(c, c.esi);  // 004F9EED push esi
    c.esi = R32(c.esp + 0x138u);  // 004F9EEE mov esi, [esp+0x138]
    Push(c, c.edi);  // 004F9EF5 push edi
    Push(c, 0x831F60u);  // 004F9EF6 push 0x831F60
    Push(c, c.ecx);  // 004F9EFB push ecx
    c.eax = c.esp;  // 004F9EFC mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004F9EFE mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 004F9F02 mov [eax], esi
    CallAt(c, 0x0011D930, 0x004F9F09);  // 004F9F04 call 0x0011D930
    LoadSS(c, 0, R32(0x83ECF4u));  // 004F9F09 movss xmm0, dword ptr [0x0083ECF4]
    c.eax = R32(0x921DD0u);  // 004F9F11 mov eax, [0x00921DD0]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004F9F16 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 004F9F1C mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 004F9F20 add esp, 0x08
    W32(c.esp + 0x2Cu, c.eax);  // 004F9F23 mov [esp+0x2C], eax
    W32(c.esp + 0xA8u, c.ecx);  // 004F9F27 mov [esp+0xA8], ecx
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004F9F2E or ebx, 0xFFFFFFFF
loc_004F9F31:
    Push(c, 0x3F800000u);  // 004F9F31 push 0x3F800000
    Push(c, 0x0u);  // 004F9F36 push 0x00
    Push(c, c.esi);  // 004F9F38 push esi
    CallAt(c, R32(0x922890u), 0x004F9F3F);  // 004F9F39 call [0x00922890]
    Push(c, 0x3F800000u);  // 004F9F3F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F9F49);  // 004F9F44 call 0x0011E4F0
    c.edx = R32(c.esp + 0x3Cu);  // 004F9F49 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 004F9F4D push edx
    c.eax = c.esp + 0x104u;  // 004F9F4E lea eax, [esp+0x104]
    Push(c, c.eax);  // 004F9F55 push eax
    CallAt(c, R32(0x922B20u), 0x004F9F5C);  // 004F9F56 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F9F5C mov ecx, [eax]
    W32(c.esp + 0xD8u, c.ecx);  // 004F9F5E mov [esp+0xD8], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F9F65 mov edx, [eax+0x04]
    W32(c.esp + 0xDCu, c.edx);  // 004F9F68 mov [esp+0xDC], edx
    c.eax = R32(c.eax + 0x8u);  // 004F9F6F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x12Cu;  // 004F9F72 lea ecx, [esp+0x12C]
    Push(c, c.esi);  // 004F9F79 push esi
    Push(c, c.ecx);  // 004F9F7A push ecx
    W32(c.esp + 0xE8u, c.eax);  // 004F9F7B mov [esp+0xE8], eax
    CallAt(c, R32(0x922B20u), 0x004F9F88);  // 004F9F82 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F9F88 mov edx, [eax]
    W32(c.esp + 0xF8u, c.edx);  // 004F9F8A mov [esp+0xF8], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F9F91 mov ecx, [eax+0x04]
    W32(c.esp + 0xFCu, c.ecx);  // 004F9F94 mov [esp+0xFC], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F9F9B mov edx, [eax+0x08]
    c.eax = c.esp + 0xE0u;  // 004F9F9E lea eax, [esp+0xE0]
    Push(c, c.eax);  // 004F9FA5 push eax
    c.ecx = c.esp + 0xFCu;  // 004F9FA6 lea ecx, [esp+0xFC]
    Push(c, c.ecx);  // 004F9FAD push ecx
    W32(c.esp + 0x108u, c.edx);  // 004F9FAE mov [esp+0x108], edx
    CallAt(c, R32(0x922268u), 0x004F9FBB);  // 004F9FB5 call [0x00922268]
    FstpF(c, c.esp + 0xBCu);  // 004F9FBB fstp [esp+0xBC]
    LoadSS(c, 0, R32(c.esp + 0xBCu));  // 004F9FC2 movss xmm0, dword ptr [esp+0xBC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FEC48u));  // 004F9FCB mulss xmm0, [0x007FEC48]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xD0u));  // 004F9FD3 mulss xmm0, [esp+0xD0]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004F9FDC movss [esp+0x5C], xmm0
    c.edx = R32(c.esp + 0x5Cu);  // 004F9FE2 mov edx, [esp+0x5C]
    Push(c, c.edx);  // 004F9FE6 push edx
    CallAt(c, R32(0x922260u), 0x004F9FED);  // 004F9FE7 call [0x00922260]
    FstpF(c, c.esp + 0x6Cu);  // 004F9FED fstp [esp+0x6C]
    LoadSS(c, 0, R32(0x922EACu));  // 004F9FF1 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x2Cu;  // 004F9FF9 add esp, 0x2C
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004F9FFC movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 004FA002 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004FA00F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004FA013 jnp 0x004FA021
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x40u);  // 004FA015 divss xmm0, [esp+0x40]
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004FA01B movss [esp+0x58], xmm0
    }
    c.edi = R32(c.esp + 0x40u);  // 004FA021 mov edi, [esp+0x40]
    W32(c.esp + 0x14u, c.edi);  // 004FA025 mov [esp+0x14], edi
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004FA029 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F008u));  // 004FA02F mulss xmm0, [0x0083F008]
    W32(c.esp + 0x14u, c.edi);  // 004FA037 mov [esp+0x14], edi
    x87_push(c, double(F(c.esp + 0x14u)));  // 004FA03B fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83ED2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004FA03F fmul [0x0083ED2C]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004FA045 movss [esp+0xBC], xmm0
    FstpF(c, c.esp + 0x14u);  // 004FA04E fstp [esp+0x14]
    c.eax = R32(c.esp + 0x14u);  // 004FA052 mov eax, [esp+0x14]
    Push(c, c.eax);  // 004FA056 push eax
    CallAt(c, R32(0x922230u), 0x004FA05D);  // 004FA057 call [0x00922230]
    c.ecx = R32(c.esp + 0xC0u);  // 004FA05D mov ecx, [esp+0xC0]
    c.ebp = R32(c.esp + 0x5Cu);  // 004FA064 mov ebp, [esp+0x5C]
    FstpF(c, c.esp + 0x14u);  // 004FA068 fstp [esp+0x14]
    W32(c.esp + 0x18u, c.ecx);  // 004FA06C mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004FA070 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 004FA076 addss xmm0, [esp+0x14]
    W32(c.esp + 0x14u, c.ebp);  // 004FA07C mov [esp+0x14], ebp
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 004FA080 mulss xmm0, [esp+0x14]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 004FA086 movss [esp+0x94], xmm0
    W32(c.esp + 0x14u, c.edi);  // 004FA08F mov [esp+0x14], edi
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004FA093 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F008u));  // 004FA099 mulss xmm0, [0x0083F008]
    W32(c.esp + 0x14u, c.edi);  // 004FA0A1 mov [esp+0x14], edi
    x87_push(c, double(F(c.esp + 0x14u)));  // 004FA0A5 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83ED2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004FA0A9 fmul [0x0083ED2C]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004FA0AF movss [esp+0x9C], xmm0
    FstpF(c, c.esp + 0x14u);  // 004FA0B8 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 004FA0BC mov edx, [esp+0x14]
    Push(c, c.edx);  // 004FA0C0 push edx
    CallAt(c, R32(0x922230u), 0x004FA0C7);  // 004FA0C1 call [0x00922230]
    c.eax = R32(c.esp + 0xA0u);  // 004FA0C7 mov eax, [esp+0xA0]
    W32(c.esp + 0x18u, c.eax);  // 004FA0CE mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004FA0D2 movss xmm0, dword ptr [esp+0x18]
    FstpF(c, c.esp + 0x1Cu);  // 004FA0D8 fstp [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004FA0DC addss xmm0, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebp);  // 004FA0E2 mov [esp+0x18], ebp
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 004FA0E6 mulss xmm0, [esp+0x18]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004FA0EC movss [esp+0x88], xmm0
    W32(c.esp + 0x18u, c.edi);  // 004FA0F5 mov [esp+0x18], edi
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004FA0F9 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F064u));  // 004FA0FF mulss xmm0, [0x0083F064]
    W32(c.esp + 0x18u, c.edi);  // 004FA107 mov [esp+0x18], edi
    x87_push(c, double(F(c.esp + 0x18u)));  // 004FA10B fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83ED2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004FA10F fmul [0x0083ED2C]
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 004FA115 movss [esp+0xC0], xmm0
    FstpF(c, c.esp + 0x18u);  // 004FA11E fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 004FA122 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 004FA126 push ecx
    CallAt(c, R32(0x922230u), 0x004FA12D);  // 004FA127 call [0x00922230]
    c.edx = R32(c.esp + 0xC4u);  // 004FA12D mov edx, [esp+0xC4]
    LoadSS(c, 1, R32(c.esp + 0x9Cu));  // 004FA134 movss xmm1, dword ptr [esp+0x9C]
    W32(c.esp + 0x1Cu, c.edx);  // 004FA13D mov [esp+0x1C], edx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 004FA141 movss xmm0, dword ptr [esp+0x1C]
    FstpF(c, c.esp + 0x20u);  // 004FA147 fstp [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 004FA14B addss xmm0, [esp+0x20]
    W32(c.esp + 0xA8u, c.xmm[1].u[0]);  // 004FA151 movss [esp+0xA8], xmm1
    LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 004FA15A movss xmm1, dword ptr [esp+0x8C]
    c.eax = R32(c.esp + 0xA8u);  // 004FA163 mov eax, [esp+0xA8]
    W32(c.esp + 0x1Cu, c.ebp);  // 004FA16A mov [esp+0x1C], ebp
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004FA16E mulss xmm0, [esp+0x1C]
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004FA174 movss [esp+0xB0], xmm0
    c.edx = R32(c.esp + 0xB0u);  // 004FA17D mov edx, [esp+0xB0]
    W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 004FA184 movss [esp+0xAC], xmm1
    c.ecx = R32(c.esp + 0xACu);  // 004FA18D mov ecx, [esp+0xAC]
    W32(c.esp + 0x58u, c.eax);  // 004FA194 mov [esp+0x58], eax
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 004FA198 movss xmm2, dword ptr [esp+0x58]
    W32(c.esp + 0x5Cu, c.ecx);  // 004FA19E mov [esp+0x5C], ecx
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 004FA1A2 movss xmm1, dword ptr [esp+0x5C]
    W32(c.esp + 0x60u, c.edx);  // 004FA1A8 mov [esp+0x60], edx
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 004FA1AC movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 004FA1B2 addss xmm0, [0x007E5BF0]
    W32(c.esp + 0xD8u, c.xmm[2].u[0]);  // 004FA1BA movss [esp+0xD8], xmm2
    W32(c.esp + 0xDCu, c.xmm[1].u[0]);  // 004FA1C3 movss [esp+0xDC], xmm1
    c.edi = R32(c.esp + 0x38u);  // 004FA1CC mov edi, [esp+0x38]
    c.eax = c.esp + 0xD8u;  // 004FA1D0 lea eax, [esp+0xD8]
    Push(c, c.eax);  // 004FA1D7 push eax
    Push(c, c.edi);  // 004FA1D8 push edi
    Push(c, c.esi);  // 004FA1D9 push esi
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 004FA1DA movss [esp+0xEC], xmm0
    CallAt(c, R32(0x9228CCu), 0x004FA1E9);  // 004FA1E3 call [0x009228CC]
    c.esp = c.esp + 0x14u;  // 004FA1E9 add esp, 0x14
    c.eax = c.esp;  // 004FA1EC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004FA1EE mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004FA1F2 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004FA1F9);  // 004FA1F4 call 0x0012DAB0
    Push(c, 0x10u);  // 004FA1F9 push 0x10
    W32(c.eax, 0x0u);  // 004FA1FB mov dword ptr [eax], 0x00
    CallAt(c, R32(0x922928u), 0x004FA207);  // 004FA201 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004FA207 add esp, 0x08
    if (c.eax != 0) {  // 004FA20C jz 0x004FA224
        W32(c.eax, 0x7F4ADCu);  // 004FA20E mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x4EBF10u);  // 004FA214 mov dword ptr [eax+0x04], 0x4EBF10
        W32(c.eax + 0x8u, c.esi);  // 004FA21B mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 004FA21E mov byte ptr [eax+0x0C], 0x01
        goto loc_004FA226;  // 004FA222 jmp 0x004FA226
    }
    c.eax = 0u;  // 004FA224 xor eax, eax
loc_004FA226:
    Push(c, 0x0u);  // 004FA226 push 0x00
    Push(c, c.eax);  // 004FA228 push eax
    Push(c, c.esi);  // 004FA229 push esi
    Push(c, 0x0u);  // 004FA22A push 0x00
    Push(c, 0x0u);  // 004FA22C push 0x00
    Push(c, 0x0u);  // 004FA22E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FA236);  // 004FA230 call [0x0092216C]
    Push(c, 0xCu);  // 004FA236 push 0x0C
    CallAt(c, R32(0x922928u), 0x004FA23E);  // 004FA238 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004FA23E add esp, 0x1C
    if (c.eax != 0) {  // 004FA243 jz 0x004FA257
        W32(c.eax, 0x7F5BA0u);  // 004FA245 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EBED0u);  // 004FA24B mov dword ptr [eax+0x04], 0x4EBED0
        W32(c.eax + 0x8u, c.esi);  // 004FA252 mov [eax+0x08], esi
        goto loc_004FA259;  // 004FA255 jmp 0x004FA259
    }
    c.eax = 0u;  // 004FA257 xor eax, eax
loc_004FA259:
    Push(c, 0x0u);  // 004FA259 push 0x00
    Push(c, c.eax);  // 004FA25B push eax
    Push(c, c.esi);  // 004FA25C push esi
    Push(c, 0x0u);  // 004FA25D push 0x00
    Push(c, 0x0u);  // 004FA25F push 0x00
    Push(c, 0x0u);  // 004FA261 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FA269);  // 004FA263 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004FA269 add esp, 0x18
    c.esp = c.esp;  // 004FA26C lea esp, [esp]
loc_004FA270:
    Push(c, c.ecx);  // 004FA270 push ecx
    c.eax = c.esp;  // 004FA271 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004FA273 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004FA277 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004FA27E);  // 004FA279 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004FA27E mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004FA280 add esp, 0x04
    if (c.ecx == 0) {  // 004FA285 jnz 0x004FA293
        Push(c, 0x0u);  // 004FA287 push 0x00
        CallAt(c, 0x0011E4F0, 0x004FA28E);  // 004FA289 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004FA28E add esp, 0x04
        goto loc_004FA270;  // 004FA291 jmp 0x004FA270
    }
    Push(c, 0x2F9D0580u);  // 004FA293 push 0x2F9D0580
    Push(c, c.esi);  // 004FA298 push esi
    CallAt(c, R32(0x9221A4u), 0x004FA29F);  // 004FA299 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004FA29F add esp, 0x04
    c.eax = c.esp;  // 004FA2A2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004FA2A4 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004FA2A8 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004FA2AF);  // 004FA2AA call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004FA2AF mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004FA2B1 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_004FA64C;  // 004FA2B7 jnz 0x004FA64C
    c.ecx = c.esp + 0xFCu;  // 004FA2BD lea ecx, [esp+0xFC]
    Push(c, c.edi);  // 004FA2C4 push edi
    Push(c, c.ecx);  // 004FA2C5 push ecx
    CallAt(c, R32(0x922B20u), 0x004FA2CC);  // 004FA2C6 call [0x00922B20]
    c.edx = R32(c.eax);  // 004FA2CC mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 004FA2CE mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FA2D2 mov ecx, [eax+0x04]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 004FA2D5 movss xmm2, dword ptr [esp+0x24]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x54u));  // 004FA2DB addss xmm2, [esp+0x54]
    W32(c.esp + 0x28u, c.ecx);  // 004FA2E1 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FA2E5 mov edx, [eax+0x08]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004FA2E8 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x58u));  // 004FA2EE addss xmm1, [esp+0x58]
    W32(c.esp + 0xB8u, c.xmm[1].u[0]);  // 004FA2F4 movss [esp+0xB8], xmm1
    c.ecx = R32(c.esp + 0xB8u);  // 004FA2FD mov ecx, [esp+0xB8]
    Push(c, c.ecx);  // 004FA304 push ecx
    W32(c.esp + 0x30u, c.edx);  // 004FA305 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 004FA309 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 004FA30F addss xmm0, [esp+0x60]
    W32(c.esp + 0xB8u, c.xmm[2].u[0]);  // 004FA315 movss [esp+0xB8], xmm2
    c.eax = R32(c.esp + 0xB8u);  // 004FA31E mov eax, [esp+0xB8]
    c.edi = c.esp;  // 004FA325 mov edi, esp
    W32(c.edi, c.eax);  // 004FA327 mov [edi], eax
    W32(c.esp + 0x28u, c.eax);  // 004FA329 mov [esp+0x28], eax
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 004FA32D movss [esp+0xC0], xmm0
    c.edx = R32(c.esp + 0xC0u);  // 004FA336 mov edx, [esp+0xC0]
    c.eax = c.esp + 0x114u;  // 004FA33D lea eax, [esp+0x114]
    W32(c.edi + 0x4u, c.ecx);  // 004FA344 mov [edi+0x04], ecx
    Push(c, c.eax);  // 004FA347 push eax
    W32(c.esp + 0x30u, c.ecx);  // 004FA348 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 004FA34C mov [esp+0x34], edx
    W32(c.edi + 0x8u, c.edx);  // 004FA350 mov [edi+0x08], edx
    CallAt(c, 0x004F2C10, 0x004FA358);  // 004FA353 call 0x004F2C10
    c.ecx = R32(c.eax);  // 004FA358 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004FA35A mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FA35E mov edx, [eax+0x04]
    c.esp = c.esp + 0x10u;  // 004FA361 add esp, 0x10
    W32(c.esp + 0x20u, c.edx);  // 004FA364 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 004FA368 mov eax, [eax+0x08]
    Push(c, 0x83AB88u);  // 004FA36B push 0x83AB88
    c.ecx = c.esp + 0x48u;  // 004FA370 lea ecx, [esp+0x48]
    W32(c.esp + 0x28u, c.eax);  // 004FA374 mov [esp+0x28], eax
    CallAt(c, 0x0011EB50, 0x004FA37D);  // 004FA378 call 0x0011EB50
    Push(c, 0x0u);  // 004FA37D push 0x00
    c.ecx = c.esp + 0x20u;  // 004FA37F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FA383 push ecx
    c.edx = c.esp + 0x4Cu;  // 004FA384 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004FA388 push edx
    W32(c.esp + 0x140u, 0x0u);  // 004FA389 mov dword ptr [esp+0x140], 0x00
    CallAt(c, R32(0x9222F0u), 0x004FA39A);  // 004FA394 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004FA39A add esp, 0x0C
    c.ecx = c.esp + 0x44u;  // 004FA39D lea ecx, [esp+0x44]
    c.ebp = c.eax;  // 004FA3A1 mov ebp, eax
    W32(c.esp + 0x134u, c.ebx);  // 004FA3A3 mov [esp+0x134], ebx
    CallAt(c, 0x0011D640, 0x004FA3AF);  // 004FA3AA call 0x0011D640
    Push(c, 0x8389C0u);  // 004FA3AF push 0x8389C0
    c.ecx = c.esp + 0x34u;  // 004FA3B4 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x004FA3BD);  // 004FA3B8 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004FA3BD movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x30u;  // 004FA3C5 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004FA3C9 push eax
    c.ecx = c.esp + 0x60u;  // 004FA3CA lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 004FA3CE push ecx
    Push(c, c.esi);  // 004FA3CF push esi
    W32(c.esp + 0x140u, 0x1u);  // 004FA3D0 mov dword ptr [esp+0x140], 0x01
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004FA3DB movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004FA3E1 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004FA3E7 movss [esp+0x70], xmm0
    CallAt(c, R32(0x92261Cu), 0x004FA3F3);  // 004FA3ED call [0x0092261C]
    c.ecx = R32(c.esp + 0x70u);  // 004FA3F3 mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x68u);  // 004FA3F7 mov edx, [esp+0x68]
    c.eax = R32(c.esp + 0x6Cu);  // 004FA3FB mov eax, [esp+0x6C]
    W32(c.esp + 0x88u, c.ecx);  // 004FA3FF mov [esp+0x88], ecx
    c.esp = c.esp + 0xCu;  // 004FA406 add esp, 0x0C
    c.ecx = c.esp + 0x30u;  // 004FA409 lea ecx, [esp+0x30]
    W32(c.esp + 0x74u, c.edx);  // 004FA40D mov [esp+0x74], edx
    W32(c.esp + 0x78u, c.eax);  // 004FA411 mov [esp+0x78], eax
    W32(c.esp + 0x134u, c.ebx);  // 004FA415 mov [esp+0x134], ebx
    CallAt(c, 0x0011D640, 0x004FA421);  // 004FA41C call 0x0011D640
    Push(c, 0x8389C0u);  // 004FA421 push 0x8389C0
    c.ecx = c.esp + 0x4Cu;  // 004FA426 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x004FA42F);  // 004FA42A call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004FA42F movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x48u;  // 004FA437 lea edx, [esp+0x48]
    Push(c, c.edx);  // 004FA43B push edx
    c.eax = c.esp + 0x6Cu;  // 004FA43C lea eax, [esp+0x6C]
    Push(c, c.eax);  // 004FA440 push eax
    Push(c, c.esi);  // 004FA441 push esi
    W32(c.esp + 0x140u, 0x2u);  // 004FA442 mov dword ptr [esp+0x140], 0x02
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004FA44D movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004FA453 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004FA459 movss [esp+0x7C], xmm0
    CallAt(c, R32(0x922620u), 0x004FA465);  // 004FA45F call [0x00922620]
    c.esp = c.esp + 0xCu;  // 004FA465 add esp, 0x0C
    c.ecx = c.esp + 0x48u;  // 004FA468 lea ecx, [esp+0x48]
    W32(c.esp + 0x134u, c.ebx);  // 004FA46C mov [esp+0x134], ebx
    CallAt(c, 0x0011D640, 0x004FA478);  // 004FA473 call 0x0011D640
    Push(c, 0x83AB88u);  // 004FA478 push 0x83AB88
    c.ecx = c.esp + 0x3Cu;  // 004FA47D lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004FA486);  // 004FA481 call 0x0011EB50
    Push(c, 0x0u);  // 004FA486 push 0x00
    c.ecx = c.esp + 0x78u;  // 004FA488 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 004FA48C push ecx
    c.edx = c.esp + 0x40u;  // 004FA48D lea edx, [esp+0x40]
    Push(c, c.edx);  // 004FA491 push edx
    W32(c.esp + 0x140u, 0x3u);  // 004FA492 mov dword ptr [esp+0x140], 0x03
    CallAt(c, R32(0x9222F0u), 0x004FA4A3);  // 004FA49D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004FA4A3 add esp, 0x0C
    c.ecx = c.esp + 0x38u;  // 004FA4A6 lea ecx, [esp+0x38]
    c.edi = c.eax;  // 004FA4AA mov edi, eax
    W32(c.esp + 0x134u, c.ebx);  // 004FA4AC mov [esp+0x134], ebx
    CallAt(c, 0x0011D640, 0x004FA4B8);  // 004FA4B3 call 0x0011D640
    c.ecx = R32(c.esp + 0x74u);  // 004FA4B8 mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x78u);  // 004FA4BC mov edx, [esp+0x78]
    c.esp = c.esp - 0xCu;  // 004FA4C0 sub esp, 0x0C
    c.eax = c.esp;  // 004FA4C3 mov eax, esp
    W32(c.eax, c.ecx);  // 004FA4C5 mov [eax], ecx
    c.ecx = R32(c.esp + 0x88u);  // 004FA4C7 mov ecx, [esp+0x88]
    W32(c.eax + 0x4u, c.edx);  // 004FA4CE mov [eax+0x04], edx
    Push(c, c.edi);  // 004FA4D1 push edi
    W32(c.eax + 0x8u, c.ecx);  // 004FA4D2 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x004FA4DB);  // 004FA4D5 call [0x00922B24]
    c.eax = R32(c.esp + 0x78u);  // 004FA4DB mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004FA4DF mov ecx, [esp+0x7C]
    c.esp = c.esp + 0x4u;  // 004FA4E3 add esp, 0x04
    c.edx = c.esp;  // 004FA4E6 mov edx, esp
    W32(c.edx, c.eax);  // 004FA4E8 mov [edx], eax
    c.eax = R32(c.esp + 0x7Cu);  // 004FA4EA mov eax, [esp+0x7C]
    W32(c.edx + 0x4u, c.ecx);  // 004FA4EE mov [edx+0x04], ecx
    Push(c, c.edi);  // 004FA4F1 push edi
    W32(c.edx + 0x8u, c.eax);  // 004FA4F2 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x004FA4FB);  // 004FA4F5 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004FA4FB add esp, 0x10
    Push(c, 0x7FFA00u);  // 004FA4FE push 0x7FFA00
    c.ecx = c.esp + 0x2Cu;  // 004FA503 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004FA50C);  // 004FA507 call 0x0011EB50
    Push(c, 0x0u);  // 004FA50C push 0x00
    Push(c, 0x0u);  // 004FA50E push 0x00
    Push(c, 0x0u);  // 004FA510 push 0x00
    c.ecx = c.esp + 0x34u;  // 004FA512 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004FA516 push ecx
    Push(c, c.edi);  // 004FA517 push edi
    W32(c.esp + 0x148u, 0x4u);  // 004FA518 mov dword ptr [esp+0x148], 0x04
    CallAt(c, R32(0x9221DCu), 0x004FA529);  // 004FA523 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004FA529 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 004FA52C lea ecx, [esp+0x28]
    W32(c.esp + 0x134u, c.ebx);  // 004FA530 mov [esp+0x134], ebx
    CallAt(c, 0x0011D640, 0x004FA53C);  // 004FA537 call 0x0011D640
    Push(c, 0x7F50F0u);  // 004FA53C push 0x7F50F0
    c.ecx = c.esp + 0x1Cu;  // 004FA541 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FA54A);  // 004FA545 call 0x0011EB50
    Push(c, 0x0u);  // 004FA54A push 0x00
    Push(c, 0x0u);  // 004FA54C push 0x00
    W32(c.esp + 0x13Cu, 0x5u);  // 004FA54E mov dword ptr [esp+0x13C], 0x05
    Push(c, 0x0u);  // 004FA559 push 0x00
    c.edx = c.esp + 0x24u;  // 004FA55B lea edx, [esp+0x24]
    Push(c, c.edx);  // 004FA55F push edx
    Push(c, c.ebp);  // 004FA560 push ebp
    CallAt(c, R32(0x9221DCu), 0x004FA567);  // 004FA561 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004FA567 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004FA56A lea ecx, [esp+0x18]
    W32(c.esp + 0x134u, c.ebx);  // 004FA56E mov [esp+0x134], ebx
    CallAt(c, 0x0011D640, 0x004FA57A);  // 004FA575 call 0x0011D640
    c.eax = c.esp + 0x120u;  // 004FA57A lea eax, [esp+0x120]
    Push(c, c.ebp);  // 004FA581 push ebp
    Push(c, c.eax);  // 004FA582 push eax
    CallAt(c, R32(0x922B20u), 0x004FA589);  // 004FA583 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004FA589 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004FA58B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004FA58E mov eax, [eax+0x08]
    W32(c.esp + 0x8Cu, c.ecx);  // 004FA591 mov [esp+0x8C], ecx
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 004FA598 movss xmm0, dword ptr [esp+0x8C]
    Push(c, 0x41C80000u);  // 004FA5A1 push 0x41C80000
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004FA5A6 movss [esp+0xF0], xmm0
    W32(c.esp + 0x94u, c.edx);  // 004FA5AF mov [esp+0x94], edx
    LoadSS(c, 0, R32(c.esp + 0x94u));  // 004FA5B6 movss xmm0, dword ptr [esp+0x94]
    Push(c, 0x42C80000u);  // 004FA5BF push 0x42C80000
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004FA5C4 movss [esp+0xF8], xmm0
    W32(c.esp + 0x9Cu, c.eax);  // 004FA5CD mov [esp+0x9C], eax
    LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 004FA5D4 movss xmm0, dword ptr [esp+0x9C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 004FA5DD addss xmm0, [0x0083EB98]
    c.ecx = c.esp + 0xF4u;  // 004FA5E5 lea ecx, [esp+0xF4]
    Push(c, 0x43960000u);  // 004FA5EC push 0x43960000
    Push(c, c.ecx);  // 004FA5F1 push ecx
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 004FA5F2 movss [esp+0x104], xmm0
    CallAt(c, R32(0x922428u), 0x004FA601);  // 004FA5FB call [0x00922428]
    LoadSS(c, 0, R32(0x83EB98u));  // 004FA601 movss xmm0, dword ptr [0x0083EB98]
    Push(c, 0x10u);  // 004FA609 push 0x10
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004FA60B movss [esp+0x58], xmm0
    CallAt(c, R32(0x922928u), 0x004FA617);  // 004FA611 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004FA617 add esp, 0x1C
    if (c.eax != 0) {  // 004FA61C jz 0x004FA637
        c.edx = R32(c.esp + 0x3Cu);  // 004FA61E mov edx, [esp+0x3C]
        W32(c.eax, 0x7F4A70u);  // 004FA622 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4EBFA0u);  // 004FA628 mov dword ptr [eax+0x04], 0x4EBFA0
        W32(c.eax + 0x8u, c.ebp);  // 004FA62F mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.edx);  // 004FA632 mov [eax+0x0C], edx
        goto loc_004FA639;  // 004FA635 jmp 0x004FA639
    }
    c.eax = 0u;  // 004FA637 xor eax, eax
loc_004FA639:
    Push(c, 0x0u);  // 004FA639 push 0x00
    Push(c, c.eax);  // 004FA63B push eax
    Push(c, c.ebp);  // 004FA63C push ebp
    Push(c, 0x0u);  // 004FA63D push 0x00
    Push(c, 0x0u);  // 004FA63F push 0x00
    Push(c, 0x0u);  // 004FA641 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FA649);  // 004FA643 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004FA649 add esp, 0x18
loc_004FA64C:
    Push(c, 0x3F800000u);  // 004FA64C push 0x3F800000
    Push(c, c.esi);  // 004FA651 push esi
    CallAt(c, R32(0x922894u), 0x004FA658);  // 004FA652 call [0x00922894]
    Push(c, 0x40400000u);  // 004FA658 push 0x40400000
    CallAt(c, R32(0x922230u), 0x004FA663);  // 004FA65D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004FA663 fadd [0x0083ECE8]
    c.esp = c.esp + 0x8u;  // 004FA669 add esp, 0x08
    FstpF(c, c.esp);  // 004FA66C fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004FA674);  // 004FA66F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004FA674 add esp, 0x04
    goto loc_004F9F31;  // 004FA677 jmp 0x004F9F31
}

// BroLvl_kasserine_pass_ThrowPlayer (005009D0): calls the script interface's ScrEnt_GetOrigin, the script interface's Ent_UseBy, the script interface's Player_Teleport, the script interface's Scr_QueueNotify, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_LinkTo, the script interface's GScr_GetEntArray ("throw_player_start"), the script interface's ScrEnt_GetAngles (2 times), ScrField_script_delay, PtrArray_PushBack_KASSPASS, Scr_Alloc, Scr_Free, ScrField_script_delay, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, Scr_StartThread_ent_ent_hash_str_ent_ent_b_KASSPASS, Scr_Wait, the script interface's ScrEnt_GetAngles (2 times), Scr_StartThread_ent_vec_f_b_PROLOGUE, DynArray_Resize4_PROLOGUE, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_WaitTill, the script interface's GScr_Unlink, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, Scr_Wait, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, Scr_Wait, the script interface's GScr_PlayerSetInt_58c, the script interface's Ent_SetFlag100000, the script interface's GScr_Delete, BroLvl_kasserine_pass_RunOn_4FBB80 ("KPA_E02L04_DEN_ATigerWhat"), Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_E02L04a_HAW_Findafoxh"), Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0xB5B13719, 0x3F000000); sets to 1 the bytes +0xA4, +0x9C, +0x9C, +0x9C of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_RocketExplosion, BroScr_LerpPlayerAngles_2; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_ThrowPlayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005009D0 push 0xFFFFFFFF
    Push(c, 0x347186u);  // 005009D2 push 0x347186
    c.eax = R32(c.fs_base);  // 005009D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005009DD push eax
    W32(c.fs_base, c.esp);  // 005009DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 005009E5 sub esp, 0x84
    Push(c, c.ebx);  // 005009EB push ebx
    Push(c, c.ebp);  // 005009EC push ebp
    Push(c, c.esi);  // 005009ED push esi
    Push(c, c.edi);  // 005009EE push edi
    c.esi = 0u;  // 005009EF xor esi, esi
    c.ebp = 0u;  // 005009F1 xor ebp, ebp
    c.edi = 0u;  // 005009F3 xor edi, edi
    W32(c.esp + 0x2Cu, c.ebp);  // 005009F5 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.esi);  // 005009F9 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.edi);  // 005009FD mov [esp+0x34], edi
    W32(c.esp + 0x9Cu, c.esi);  // 00500A01 mov [esp+0x9C], esi
    W32(c.esp + 0x48u, c.esi);  // 00500A08 mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.esi);  // 00500A0C mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 00500A10 mov [esp+0x50], esi
    c.eax = R32(0x921DD0u);  // 00500A14 mov eax, [0x00921DD0]
    c.xmm[0] = X86Xmm{};  // 00500A19 xorps xmm0, xmm0
    Push(c, c.eax);  // 00500A1C push eax
    c.ecx = c.esp + 0x40u;  // 00500A1D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00500A21 push ecx
    W8(c.esp + 0xA4u, uint8_t(0x1u));  // 00500A22 mov byte ptr [esp+0xA4], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00500A2A movss [esp+0x30], xmm0
    CallAt(c, R32(0x922B20u), 0x00500A36);  // 00500A30 call [0x00922B20]
    c.edx = R32(c.eax);  // 00500A36 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 00500A38 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 00500A3C mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 00500A3F mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 00500A43 mov edx, [eax+0x08]
    c.eax = R32(0x921DD0u);  // 00500A46 mov eax, [0x00921DD0]
    c.ecx = R32(c.esp + 0xACu);  // 00500A4B mov ecx, [esp+0xAC]
    Push(c, c.eax);  // 00500A52 push eax
    Push(c, c.ecx);  // 00500A53 push ecx
    W32(c.esp + 0x70u, c.edx);  // 00500A54 mov [esp+0x70], edx
    CallAt(c, R32(0x92252Cu), 0x00500A5E);  // 00500A58 call [0x0092252C]
    c.eax = R32(0x921DD0u);  // 00500A5E mov eax, [0x00921DD0]
    c.edx = c.esp + 0x68u;  // 00500A63 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00500A67 push edx
    Push(c, c.eax);  // 00500A68 push eax
    CallAt(c, R32(0x9227F4u), 0x00500A6F);  // 00500A69 call [0x009227F4]
    c.eax = R32(0x921DBCu);  // 00500A6F mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00500A74 add esp, 0x18
    if (c.eax != c.esi) {  // 00500A79 jz 0x00500A80
        c.eax = c.eax + 0x4u;  // 00500A7B add eax, 0x04
        goto loc_00500A82;  // 00500A7E jmp 0x00500A82
    }
    c.eax = 0u;  // 00500A80 xor eax, eax
loc_00500A82:
    c.eax = R32(c.eax);  // 00500A82 mov eax, [eax]
    Push(c, 0xB5B13719u);  // 00500A84 push 0xB5B13719
    Push(c, c.eax);  // 00500A89 push eax
    CallAt(c, R32(0x9221A4u), 0x00500A90);  // 00500A8A call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00500A90 add esp, 0x08
    Push(c, 0x83AB88u);  // 00500A93 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00500A98 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00500AA1);  // 00500A9C call 0x0011EB50
    Push(c, c.esi);  // 00500AA1 push esi
    c.ecx = c.esp + 0x5Cu;  // 00500AA2 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00500AA6 push ecx
    c.edx = c.esp + 0x18u;  // 00500AA7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00500AAB push edx
    W8(c.esp + 0xA8u, uint8_t(0x2u));  // 00500AAC mov byte ptr [esp+0xA8], 0x02
    CallAt(c, R32(0x9222F0u), 0x00500ABA);  // 00500AB4 call [0x009222F0]
    c.ebx = c.eax;  // 00500ABA mov ebx, eax
    c.esp = c.esp + 0xCu;  // 00500ABC add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00500ABF lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 00500AC3 mov [esp+0x54], ebx
    W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 00500AC7 mov byte ptr [esp+0x9C], 0x01
    CallAt(c, 0x0011D640, 0x00500AD4);  // 00500ACF call 0x0011D640
    c.eax = R32(0x921DD0u);  // 00500AD4 mov eax, [0x00921DD0]
    Push(c, c.ebx);  // 00500AD9 push ebx
    Push(c, c.eax);  // 00500ADA push eax
    CallAt(c, R32(0x9224FCu), 0x00500AE1);  // 00500ADB call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00500AE1 add esp, 0x08
    Push(c, 0x800C48u);  // 00500AE4 push 0x800C48
    c.ecx = c.esp + 0x20u;  // 00500AE9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00500AF2);  // 00500AED call 0x0011EB50
    Push(c, 0x0u);  // 00500AF2 push 0x00
    Push(c, 0x0u);  // 00500AF4 push 0x00
    Push(c, 0x0u);  // 00500AF6 push 0x00
    c.ecx = c.esp + 0x28u;  // 00500AF8 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00500AFC push 0xD786B4C
    Push(c, c.ecx);  // 00500B01 push ecx
    W8(c.esp + 0xB0u, uint8_t(0x3u));  // 00500B02 mov byte ptr [esp+0xB0], 0x03
    CallAt(c, R32(0x9221C4u), 0x00500B10);  // 00500B0A call [0x009221C4]
    c.ebx = c.eax;  // 00500B10 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 00500B12 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00500B15 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.ebx);  // 00500B19 mov [esp+0x10], ebx
    W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 00500B1D mov byte ptr [esp+0x9C], 0x01
    CallAt(c, 0x0011D640, 0x00500B2A);  // 00500B25 call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 00500B2A lea edx, [esp+0x3C]
    Push(c, c.ebx);  // 00500B2E push ebx
    Push(c, c.edx);  // 00500B2F push edx
    CallAt(c, R32(0x922BA0u), 0x00500B36);  // 00500B30 call [0x00922BA0]
    c.eax = R32(0x921DD0u);  // 00500B36 mov eax, [0x00921DD0]
    Push(c, c.eax);  // 00500B3B push eax
    c.ecx = c.esp + 0x48u;  // 00500B3C lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00500B40 push ecx
    CallAt(c, R32(0x922BA0u), 0x00500B47);  // 00500B41 call [0x00922BA0]
    Push(c, c.ebx);  // 00500B47 push ebx
    CallAt(c, R32(0x922214u), 0x00500B4E);  // 00500B48 call [0x00922214]
    c.esp = c.esp + 0x14u;  // 00500B4E add esp, 0x14
    if (c.eax == 0) goto loc_00500CA8;  // 00500B53 jz 0x00500CA8
    c.esp = c.esp;  // 00500B59 lea esp, [esp]
loc_00500B60:
    Push(c, c.ecx);  // 00500B60 push ecx
    c.eax = c.esp;  // 00500B61 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00500B63 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 00500B67 mov [eax], ebx
    CallAt(c, 0x00190E70, 0x00500B6E);  // 00500B69 call 0x00190E70
    LoadSS(c, 0, R32(c.eax));  // 00500B6E movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 00500B72 add esp, 0x04
    c.edx = c.esp + 0x1Cu;  // 00500B75 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00500B79 push edx
    c.ecx = c.esp + 0x4Cu;  // 00500B7A lea ecx, [esp+0x4C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00500B7E movss [esp+0x20], xmm0
    CallAt(c, 0x0052D670, 0x00500B89);  // 00500B84 call 0x0052D670
    if (c.edi < c.esi) goto loc_00500BFD;  // 00500B8B jb 0x00500BFD
    c.eax = c.edi + 0x4u;  // 00500B8D lea eax, [edi+0x04]
    c.ebp = c.eax * 4;  // 00500B90 lea ebp, [eax*4]
    Push(c, 0x4u);  // 00500B97 push 0x04
    Push(c, c.ebp);  // 00500B99 push ebp
    CallAt(c, 0x002FB3D0, 0x00500B9F);  // 00500B9A call 0x002FB3D0
    c.esi = c.eax;  // 00500B9F mov esi, eax
    c.ebp = c.ebp + c.esi;  // 00500BA1 add ebp, esi
    c.esp = c.esp + 0x8u;  // 00500BA3 add esp, 0x08
    if (c.esi == c.ebp) goto loc_00500BC1;  // 00500BA8 jz 0x00500BC1
    c.ebx = c.ebx;  // 00500BAA lea ebx, [ebx]
loc_00500BB0:
    if (c.eax != 0) {  // 00500BB2 jz 0x00500BBA
        W32(c.eax, 0x0u);  // 00500BB4 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 00500BBA add eax, 0x04
    if (c.eax != c.ebp) goto loc_00500BB0;  // 00500BBF jnz 0x00500BB0
loc_00500BC1:
    if (int32_t(c.edi) == 0) goto loc_00500BDB;  // 00500BC3 jbe 0x00500BDB
    c.ecx = R32(c.esp + 0x2Cu);  // 00500BC5 mov ecx, [esp+0x2C]
    c.eax = c.esi;  // 00500BC9 mov eax, esi
    c.ecx = c.ecx - c.esi;  // 00500BCB sub ecx, esi
    c.edx = c.edi;  // 00500BCD mov edx, edi
loc_00500BD0:
    c.ebp = R32(c.eax + c.ecx * 1);  // 00500BD0 mov ebp, [eax+ecx*1]
    W32(c.eax, c.ebp);  // 00500BD3 mov [eax], ebp
    c.eax = c.eax + 0x4u;  // 00500BD5 add eax, 0x04
    c.edx = c.edx - 1u;  // 00500BD8 dec edx
    if (c.edx != 0) goto loc_00500BD0;  // 00500BD9 jnz 0x00500BD0
loc_00500BDB:
    c.eax = R32(c.esp + 0x2Cu);  // 00500BDB mov eax, [esp+0x2C]
    if (c.eax != 0) {  // 00500BE1 jz 0x00500BEC
        Push(c, c.eax);  // 00500BE3 push eax
        CallAt(c, 0x002F5E10, 0x00500BE9);  // 00500BE4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00500BE9 add esp, 0x04
    }
    W32(c.esp + 0x2Cu, c.esi);  // 00500BEC mov [esp+0x2C], esi
    c.ebp = R32(c.esp + 0x2Cu);  // 00500BF0 mov ebp, [esp+0x2C]
    c.eax = c.edi + 0x4u;  // 00500BF4 lea eax, [edi+0x04]
    c.esi = c.eax;  // 00500BF7 mov esi, eax
    W32(c.esp + 0x30u, c.esi);  // 00500BF9 mov [esp+0x30], esi
loc_00500BFD:
    Push(c, c.ecx);  // 00500BFD push ecx
    W32(c.ebp + c.edi * 4, c.ebx);  // 00500BFE mov [ebp+edi*4], ebx
    c.eax = c.esp;  // 00500C02 mov eax, esp
    c.edi = c.edi + 1u;  // 00500C04 inc edi
    W32(c.esp + 0x38u, c.edi);  // 00500C05 mov [esp+0x38], edi
    W32(c.esp + 0x28u, c.esp);  // 00500C09 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 00500C0D mov [eax], ebx
    CallAt(c, 0x00190E70, 0x00500C14);  // 00500C0F call 0x00190E70
    LoadSS(c, 0, R32(c.eax));  // 00500C14 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 00500C18 addss xmm0, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00500C1E add esp, 0x04
    c.eax = c.esp + 0x38u;  // 00500C21 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00500C25 push eax
    c.ecx = c.esp + 0x14u;  // 00500C26 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00500C2A movss [esp+0x2C], xmm0
    CallAt(c, 0x00119E50, 0x00500C35);  // 00500C30 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x38u;  // 00500C38 lea ecx, [esp+0x38]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00500C3C setnz bl
    CallAt(c, 0x0011D640, 0x00500C44);  // 00500C3F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00500C46 jz 0x00500C8C
        c.ecx = c.esp + 0x20u;  // 00500C48 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00500C4C push ecx
        c.ecx = c.esp + 0x14u;  // 00500C4D lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x00500C56);  // 00500C51 call 0x00119E50
        Push(c, 0x0u);  // 00500C56 push 0x00
        Push(c, 0x0u);  // 00500C58 push 0x00
        Push(c, 0x0u);  // 00500C5A push 0x00
        Push(c, 0xD786B4Cu);  // 00500C5C push 0xD786B4C
        Push(c, c.eax);  // 00500C61 push eax
        W8(c.esp + 0xB0u, uint8_t(0x4u));  // 00500C62 mov byte ptr [esp+0xB0], 0x04
        CallAt(c, R32(0x9221C4u), 0x00500C70);  // 00500C6A call [0x009221C4]
        c.ebx = c.eax;  // 00500C70 mov ebx, eax
        c.esp = c.esp + 0x14u;  // 00500C72 add esp, 0x14
        c.ecx = c.esp + 0x20u;  // 00500C75 lea ecx, [esp+0x20]
        W32(c.esp + 0x10u, c.ebx);  // 00500C79 mov [esp+0x10], ebx
        W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 00500C7D mov byte ptr [esp+0x9C], 0x01
        CallAt(c, 0x0011D640, 0x00500C8A);  // 00500C85 call 0x0011D640
        goto loc_00500C96;  // 00500C8A jmp 0x00500C96
    }
    c.ebx = R32(0x922E84u);  // 00500C8C mov ebx, [0x00922E84]
    W32(c.esp + 0x10u, c.ebx);  // 00500C92 mov [esp+0x10], ebx
loc_00500C96:
    Push(c, c.ebx);  // 00500C96 push ebx
    CallAt(c, R32(0x922214u), 0x00500C9D);  // 00500C97 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00500C9D add esp, 0x04
    if (c.eax != 0) goto loc_00500B60;  // 00500CA2 jnz 0x00500B60
loc_00500CA8:
    c.edx = R32(c.esp + 0x28u);  // 00500CA8 mov edx, [esp+0x28]
    Push(c, 0x922E90u);  // 00500CAC push 0x922E90
    W32(c.esp + 0x24u, c.edx);  // 00500CB1 mov [esp+0x24], edx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00500CB5 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 00500CBB addss xmm0, [0x0083EB20]
    c.ecx = c.esp + 0x3Cu;  // 00500CC3 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00500CC7 push ecx
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00500CC8 cvttss2si eax, xmm0
    W32(c.esp + 0x28u, c.eax);  // 00500CCC mov [esp+0x28], eax
    c.edx = c.esp + 0x24u;  // 00500CD0 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00500CD4 push edx
    c.eax = c.esp + 0x1Cu;  // 00500CD5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00500CD9 push eax
    c.ecx = c.esp + 0x34u;  // 00500CDA lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00500CDE push ecx
    c.edx = c.esp + 0x34u;  // 00500CDF lea edx, [esp+0x34]
    Push(c, c.edx);  // 00500CE3 push edx
    Push(c, c.ecx);  // 00500CE4 push ecx
    c.ecx = R32(0x921DD0u);  // 00500CE5 mov ecx, [0x00921DD0]
    c.eax = c.esp;  // 00500CEB mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00500CED mov [esp+0x30], esp
    Push(c, 0x4F0830u);  // 00500CF1 push 0x4F0830
    Push(c, 0x0u);  // 00500CF6 push 0x00
    Push(c, 0x0u);  // 00500CF8 push 0x00
    c.esi = 0x1u;  // 00500CFA mov esi, 0x01
    Push(c, 0x0u);  // 00500CFF push 0x00
    Push(c, 0x0u);  // 00500D01 push 0x00
    W32(c.esp + 0x68u, c.esi);  // 00500D03 mov [esp+0x68], esi
    W32(c.esp + 0x4Cu, c.esi);  // 00500D07 mov [esp+0x4C], esi
    W32(c.esp + 0x40u, 0xAu);  // 00500D0B mov dword ptr [esp+0x40], 0x0A
    W32(c.esp + 0x54u, 0x14u);  // 00500D13 mov dword ptr [esp+0x54], 0x14
    W32(c.eax, c.ecx);  // 00500D1B mov [eax], ecx
    CallAt(c, 0x0052CC30, 0x00500D22);  // 00500D1D call 0x0052CC30
    Push(c, 0x0u);  // 00500D22 push 0x00
    CallAt(c, 0x0011E4F0, 0x00500D29);  // 00500D24 call 0x0011E4F0
    c.edx = R32(0x921DD0u);  // 00500D29 mov edx, [0x00921DD0]
    Push(c, c.edx);  // 00500D2F push edx
    c.eax = c.esp + 0xC0u;  // 00500D30 lea eax, [esp+0xC0]
    Push(c, c.eax);  // 00500D37 push eax
    W8(c.esp + 0x57u, uint8_t(0x0u));  // 00500D38 mov byte ptr [esp+0x57], 0x00
    CallAt(c, R32(0x922BA0u), 0x00500D43);  // 00500D3D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00500D43 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00500D45 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00500D48 mov eax, [eax+0x08]
    W32(c.esp + 0xACu, c.ecx);  // 00500D4B mov [esp+0xAC], ecx
    c.ecx = R32(0x921DD0u);  // 00500D52 mov ecx, [0x00921DD0]
    W32(c.esp + 0xB0u, c.edx);  // 00500D58 mov [esp+0xB0], edx
    Push(c, c.ecx);  // 00500D5F push ecx
    c.edx = c.esp + 0xBCu;  // 00500D60 lea edx, [esp+0xBC]
    Push(c, c.edx);  // 00500D67 push edx
    W32(c.esp + 0xBCu, c.eax);  // 00500D68 mov [esp+0xBC], eax
    CallAt(c, R32(0x922BA0u), 0x00500D75);  // 00500D6F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00500D75 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00500D77 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00500D7A mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EB3Cu));  // 00500D7D movss xmm0, dword ptr [0x0083EB3C]
    c.esp = c.esp + 0x44u;  // 00500D85 add esp, 0x44
    W32(c.esp + 0x64u, c.ecx);  // 00500D88 mov [esp+0x64], ecx
    c.ecx = c.esp + 0x1Bu;  // 00500D8C lea ecx, [esp+0x1B]
    Push(c, c.ecx);  // 00500D90 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00500D91 mov [esp+0x6C], edx
    W32(c.esp + 0x70u, c.eax);  // 00500D95 mov [esp+0x70], eax
    c.edx = c.esp + 0x2Cu;  // 00500D99 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00500D9D push edx
    c.eax = c.esp + 0x44u;  // 00500D9E lea eax, [esp+0x44]
    Push(c, c.eax);  // 00500DA2 push eax
    Push(c, c.ecx);  // 00500DA3 push ecx
    c.ecx = R32(0x921DD0u);  // 00500DA4 mov ecx, [0x00921DD0]
    c.eax = c.esp;  // 00500DAA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00500DAC mov [esp+0x24], esp
    Push(c, 0x123900u);  // 00500DB0 push 0x123900
    Push(c, 0x0u);  // 00500DB5 push 0x00
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00500DB7 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 00500DBD movss xmm0, dword ptr [esp+0x80]
    Push(c, 0x0u);  // 00500DC6 push 0x00
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00500DC8 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x94u));  // 00500DCE movss xmm0, dword ptr [esp+0x94]
    Push(c, 0x0u);  // 00500DD7 push 0x00
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00500DD9 movss [esp+0x64], xmm0
    W32(c.eax, c.ecx);  // 00500DDF mov [eax], ecx
    Push(c, 0x0u);  // 00500DE1 push 0x00
    CallAt(c, 0x0045B5F0, 0x00500DE8);  // 00500DE3 call 0x0045B5F0
    c.eax = 0u;  // 00500DE8 xor eax, eax
    c.esp = c.esp + 0x24u;  // 00500DEA add esp, 0x24
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 00500DEF setnle al
    if (c.eax == 0) goto loc_00500EC8;  // 00500DF4 jz 0x00500EC8
    c.ebp = 0u;  // 00500DFA xor ebp, ebp
    c.esp = c.esp;  // 00500DFC lea esp, [esp]
loc_00500E00:
    c.ecx = R32(c.esp + 0x50u);  // 00500E00 mov ecx, [esp+0x50]
    c.eax = c.esi - 0x1u;  // 00500E04 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00500E09 jnb 0x00500E14
        c.edx = R32(c.esp + 0x48u);  // 00500E0B mov edx, [esp+0x48]
        c.ebx = c.edx + c.ebp * 1;  // 00500E0F lea ebx, [edx+ebp*1]
        goto loc_00500E29;  // 00500E12 jmp 0x00500E29
    }
    c.eax = c.esi + 0x3u;  // 00500E14 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00500E17 push eax
    Push(c, c.esi);  // 00500E18 push esi
    c.ecx = c.esp + 0x50u;  // 00500E19 lea ecx, [esp+0x50]
    CallAt(c, 0x0045CAD0, 0x00500E22);  // 00500E1D call 0x0045CAD0
    c.ecx = R32(c.esp + 0x48u);  // 00500E22 mov ecx, [esp+0x48]
    c.ebx = c.ecx + c.ebp * 1;  // 00500E26 lea ebx, [ecx+ebp*1]
loc_00500E29:
    c.eax = c.esi - 0x1u;  // 00500E29 lea eax, [esi-0x01]
    if (c.eax < c.edi) {  // 00500E2E jnb 0x00500E39
        c.edx = R32(c.esp + 0x2Cu);  // 00500E30 mov edx, [esp+0x2C]
        c.eax = c.edx + c.ebp * 1;  // 00500E34 lea eax, [edx+ebp*1]
        goto loc_00500E52;  // 00500E37 jmp 0x00500E52
    }
    c.eax = c.esi + 0x3u;  // 00500E39 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00500E3C push eax
    Push(c, c.esi);  // 00500E3D push esi
    c.ecx = c.esp + 0x34u;  // 00500E3E lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00500E47);  // 00500E42 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00500E47 mov ecx, [esp+0x2C]
    c.edi = R32(c.esp + 0x34u);  // 00500E4B mov edi, [esp+0x34]
    c.eax = c.ecx + c.ebp * 1;  // 00500E4F lea eax, [ecx+ebp*1]
loc_00500E52:
    c.edx = R32(c.eax);  // 00500E52 mov edx, [eax]
    Push(c, c.edx);  // 00500E54 push edx
    c.eax = c.esp + 0x80u;  // 00500E55 lea eax, [esp+0x80]
    Push(c, c.eax);  // 00500E5C push eax
    CallAt(c, R32(0x922B20u), 0x00500E63);  // 00500E5D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00500E63 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00500E65 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00500E69 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 00500E6C mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00500E70 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 00500E73 mov [esp+0x4C], eax
    c.ecx = R32(c.ebx);  // 00500E77 mov ecx, [ebx]
    c.ebx = R32(c.esp + 0x5Cu);  // 00500E79 mov ebx, [esp+0x5C]
    Push(c, 0x0u);  // 00500E7D push 0x00
    Push(c, 0x0u);  // 00500E7F push 0x00
    c.edx = c.ecx;  // 00500E81 mov edx, ecx
    Push(c, c.edx);  // 00500E83 push edx
    c.eax = c.esp + 0x50u;  // 00500E84 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00500E88 push eax
    Push(c, c.ebx);  // 00500E89 push ebx
    W32(c.esp + 0x40u, c.ecx);  // 00500E8A mov [esp+0x40], ecx
    CallAt(c, R32(0x922794u), 0x00500E94);  // 00500E8E call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 00500E94 add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 00500E97 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00500E9C push eax
    Push(c, c.ecx);  // 00500E9D push ecx
    c.eax = c.esp;  // 00500E9E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00500EA0 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 00500EA4 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x00500EAB);  // 00500EA6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00500EAB add esp, 0x08
    c.esi = c.esi + 1u;  // 00500EAE inc esi
    c.eax = 0u;  // 00500EAF xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00500EB1 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 00500EB4 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edi)) ? 1u : 0u);  // 00500EB9 setl al
    if (c.eax != 0) goto loc_00500E00;  // 00500EBE jnz 0x00500E00
    c.ebp = R32(c.esp + 0x2Cu);  // 00500EC4 mov ebp, [esp+0x2C]
loc_00500EC8:
    c.edx = R32(0x921DD0u);  // 00500EC8 mov edx, [0x00921DD0]
    Push(c, c.edx);  // 00500ECE push edx
    CallAt(c, R32(0x92250Cu), 0x00500ED5);  // 00500ECF call [0x0092250C]
    c.eax = R32(0x921DD0u);  // 00500ED5 mov eax, [0x00921DD0]
    Push(c, 0x0u);  // 00500EDA push 0x00
    Push(c, c.eax);  // 00500EDC push eax
    CallAt(c, R32(0x922820u), 0x00500EE3);  // 00500EDD call [0x00922820]
    c.ecx = R32(0x921DD0u);  // 00500EE3 mov ecx, [0x00921DD0]
    Push(c, 0x0u);  // 00500EE9 push 0x00
    Push(c, c.ecx);  // 00500EEB push ecx
    CallAt(c, R32(0x922824u), 0x00500EF2);  // 00500EEC call [0x00922824]
    c.edx = R32(0x921DD0u);  // 00500EF2 mov edx, [0x00921DD0]
    Push(c, 0x1u);  // 00500EF8 push 0x01
    Push(c, c.edx);  // 00500EFA push edx
    CallAt(c, R32(0x922828u), 0x00500F01);  // 00500EFB call [0x00922828]
    Push(c, 0x0u);  // 00500F01 push 0x00
    CallAt(c, 0x0011E4F0, 0x00500F08);  // 00500F03 call 0x0011E4F0
    c.eax = R32(0x921DD0u);  // 00500F08 mov eax, [0x00921DD0]
    Push(c, 0x1u);  // 00500F0D push 0x01
    Push(c, c.eax);  // 00500F0F push eax
    CallAt(c, R32(0x922820u), 0x00500F16);  // 00500F10 call [0x00922820]
    c.ecx = R32(0x921DD0u);  // 00500F16 mov ecx, [0x00921DD0]
    Push(c, 0x1u);  // 00500F1C push 0x01
    Push(c, c.ecx);  // 00500F1E push ecx
    CallAt(c, R32(0x922824u), 0x00500F25);  // 00500F1F call [0x00922824]
    c.edx = R32(0x921DD0u);  // 00500F25 mov edx, [0x00921DD0]
    Push(c, 0x1u);  // 00500F2B push 0x01
    Push(c, c.edx);  // 00500F2D push edx
    CallAt(c, R32(0x922828u), 0x00500F34);  // 00500F2E call [0x00922828]
    Push(c, 0x0u);  // 00500F34 push 0x00
    CallAt(c, 0x0011E4F0, 0x00500F3B);  // 00500F36 call 0x0011E4F0
    c.eax = R32(0x921DD0u);  // 00500F3B mov eax, [0x00921DD0]
    Push(c, 0x0u);  // 00500F40 push 0x00
    Push(c, c.eax);  // 00500F42 push eax
    CallAt(c, R32(0x922844u), 0x00500F49);  // 00500F43 call [0x00922844]
    c.ecx = R32(0x921DD0u);  // 00500F49 mov ecx, [0x00921DD0]
    c.esp = c.esp + 0x44u;  // 00500F4F add esp, 0x44
    Push(c, 0x1u);  // 00500F52 push 0x01
    Push(c, c.ecx);  // 00500F54 push ecx
    CallAt(c, R32(0x92281Cu), 0x00500F5B);  // 00500F55 call [0x0092281C]
    c.edx = R32(c.esp + 0x5Cu);  // 00500F5B mov edx, [esp+0x5C]
    Push(c, c.edx);  // 00500F5F push edx
    CallAt(c, R32(0x922540u), 0x00500F66);  // 00500F60 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00500F66 add esp, 0x08
    c.ecx = c.esp;  // 00500F69 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00500F6B mov [esp+0x18], esp
    Push(c, 0x800C2Cu);  // 00500F6F push 0x800C2C
    CallAt(c, 0x0011EB50, 0x00500F79);  // 00500F74 call 0x0011EB50
    Push(c, c.ecx);  // 00500F79 push ecx
    c.ecx = R32(0x921DBCu);  // 00500F7A mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00500F80 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00500F86 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00500F88 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00500F8C mov [eax], edx
    CallAt(c, 0x004FBB80, 0x00500F93);  // 00500F8E call 0x004FBB80
    Push(c, 0x3F000000u);  // 00500F93 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00500F9D);  // 00500F98 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00500F9D add esp, 0x08
    W32(c.esp + 0x18u, c.esp);  // 00500FA0 mov [esp+0x18], esp
    c.eax = c.esp;  // 00500FA4 mov eax, esp
    Push(c, c.ecx);  // 00500FA6 push ecx
    c.ecx = c.esp;  // 00500FA7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00500FA9 mov [esp+0x1C], esp
    Push(c, 0x800C10u);  // 00500FAD push 0x800C10
    W8(c.eax, uint8_t(0x0u));  // 00500FB2 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x00500FBA);  // 00500FB5 call 0x0011EB50
    Push(c, c.ecx);  // 00500FBA push ecx
    c.ecx = R32(0x921DBCu);  // 00500FBB mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 00500FC1 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 00500FC7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00500FC9 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00500FCD mov [eax], edx
    CallAt(c, 0x004F4900, 0x00500FD4);  // 00500FCF call 0x004F4900
    c.eax = R32(c.esp + 0x54u);  // 00500FD4 mov eax, [esp+0x54]
    c.esp = c.esp + 0xCu;  // 00500FD8 add esp, 0x0C
    ua = c.eax;
    W8(c.esp + 0x9Cu, uint8_t(0x0u));  // 00500FDD mov byte ptr [esp+0x9C], 0x00
    if (ua != 0) {  // 00500FE5 jz 0x00500FF0
        Push(c, c.eax);  // 00500FE7 push eax
        CallAt(c, 0x002F5E10, 0x00500FED);  // 00500FE8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00500FED add esp, 0x04
    }
    ua = c.ebp;
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 00500FF2 mov dword ptr [esp+0x9C], 0xFFFFFFFF
    if (ua != 0) {  // 00500FFD jz 0x00501008
        Push(c, c.ebp);  // 00500FFF push ebp
        CallAt(c, 0x002F5E10, 0x00501005);  // 00501000 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00501005 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x94u);  // 00501008 mov ecx, [esp+0x94]
    c.edi = Pop(c);  // 0050100F pop edi
    c.esi = Pop(c);  // 00501010 pop esi
    c.ebp = Pop(c);  // 00501011 pop ebp
    W32(c.fs_base, c.ecx);  // 00501012 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00501019 pop ebx
    c.esp = c.esp + 0x90u;  // 0050101A add esp, 0x90
    return Ret(c);  // 00501020 ret
}

// BroLvl_kasspass_EndOn_GetEntArray_e4_first_mg_nest_germans_0 (005021D0): calls the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("e4_first_mg_nest_germans_0"), the script interface's 0x17710, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrEnt_SetTargetname ("e4_first_mg_nest_german"), the script interface's GScr_GetNode ("targetname", "e4_first_mg_nest_germans_goal_"), the script interface's GScr_SetGoalPosFromNode, Scr_Alloc, Scr_Free, the script interface's 0x17710, the script interface's GScr_GetNode ("targetname", "e4_first_mg_nest_germans_goal_0"), ScrCall_ScrPathNode_GetTarget, the script interface's GScr_GetEntArray, DynArray_Resize ("e4_first_mg_nest_germans_goal_0"), DynArray_Resize, Scr_StartThread_ent_ent_str_PROLOGUE, the script interface's GScr_GetEntArray ("e4_nest_1_mg42"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's Turret_SetTarget, the script interface's Turret_SetF54, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill (2 times), the script interface's Scr_GetTurretTarget, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set; sets to 1 the bytes +0x40, +0x40, +0x40, +0x40, +0x40, +0x40, +0x40 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_GetNewUser; in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_GetEntArray_e4_first_mg_nest_germans_0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005021D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005021D6 push 0xFFFFFFFF
    Push(c, 0x3472CCu);  // 005021D8 push 0x3472CC
    Push(c, c.eax);  // 005021DD push eax
    c.eax = R32(0x921DBCu);  // 005021DE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 005021E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005021EA sub esp, 0x28
    Push(c, c.ebx);  // 005021ED push ebx
    Push(c, c.ebp);  // 005021EE push ebp
    c.ebp = 0u;  // 005021EF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 005021F3 push esi
    Push(c, c.edi);  // 005021F4 push edi
    if (ua != ub) {  // 005021F5 jz 0x005021FC
        c.eax = c.eax + 0x4u;  // 005021F7 add eax, 0x04
        goto loc_005021FE;  // 005021FA jmp 0x005021FE
    }
    c.eax = 0u;  // 005021FC xor eax, eax
loc_005021FE:
    c.eax = R32(c.eax);  // 005021FE mov eax, [eax]
    Push(c, 0x8F1A2BA3u);  // 00502200 push 0x8F1A2BA3
    Push(c, c.eax);  // 00502205 push eax
    CallAt(c, R32(0x922188u), 0x0050220C);  // 00502206 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0050220C add esp, 0x08
    Push(c, 0x800E38u);  // 0050220F push 0x800E38
    c.ecx = c.esp + 0x1Cu;  // 00502214 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebp);  // 00502218 mov [esp+0x18], ebp
    CallAt(c, 0x0011EB50, 0x00502221);  // 0050221C call 0x0011EB50
    Push(c, c.ebp);  // 00502221 push ebp
    Push(c, c.ebp);  // 00502222 push ebp
    Push(c, c.ebp);  // 00502223 push ebp
    c.eax = c.esp + 0x24u;  // 00502224 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00502228 push 0xD786B4C
    Push(c, c.eax);  // 0050222D push eax
    W32(c.esp + 0x54u, c.ebp);  // 0050222E mov [esp+0x54], ebp
    CallAt(c, R32(0x9221C4u), 0x00502238);  // 00502232 call [0x009221C4]
    c.edi = c.eax;  // 00502238 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0050223A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0050223D lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.edi);  // 00502241 mov [esp+0x24], edi
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00502245 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00502252);  // 0050224D call 0x0011D640
    c.ebx = 0u;  // 00502252 xor ebx, ebx
    W32(c.esp + 0x10u, c.ebp);  // 00502254 mov [esp+0x10], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00502258 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebx);  // 0050225C mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebp);  // 00502260 mov [esp+0x34], ebp
    Push(c, c.edi);  // 00502264 push edi
    W32(c.esp + 0x44u, 0x1u);  // 00502265 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x922B88u), 0x00502273);  // 0050226D call [0x00922B88]
    c.ecx = 0u;  // 00502273 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00502275 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0050227A setnle cl
    c.eax = c.ecx;  // 0050227D mov eax, ecx
    if (c.eax == c.ebp) goto loc_005023FD;  // 00502281 jz 0x005023FD
loc_00502287:
    Push(c, 0x0u);  // 00502287 push 0x00
    Push(c, c.edi);  // 00502289 push edi
    CallAt(c, R32(0x922520u), 0x00502290);  // 0050228A call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00502290 add esp, 0x08
    Push(c, 0x7F6000u);  // 00502293 push 0x7F6000
    Push(c, c.ecx);  // 00502298 push ecx
    c.esi = c.eax;  // 00502299 mov esi, eax
    c.eax = c.esp;  // 0050229B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0050229D mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005022A1 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005022A8);  // 005022A3 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005022A8 add esp, 0x08
    Push(c, 0x800E20u);  // 005022AB push 0x800E20
    c.ecx = c.esp + 0x1Cu;  // 005022B0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005022B9);  // 005022B4 call 0x0011EB50
    Push(c, c.ecx);  // 005022B9 push ecx
    c.edx = c.esp + 0x1Cu;  // 005022BA lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 005022BE mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005022C0 mov [esp+0x2C], esp
    Push(c, c.edx);  // 005022C4 push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 005022C5 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D5E0, 0x005022CF);  // 005022CA call 0x0011D5E0
    Push(c, c.esi);  // 005022CF push esi
    CallAt(c, R32(0x922B54u), 0x005022D6);  // 005022D0 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005022D6 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 005022D9 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005022DD mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x005022E7);  // 005022E2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005022E7 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005022EC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005022F5);  // 005022F0 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 005022F5 mov eax, [esp+0x14]
    Push(c, c.eax);  // 005022F9 push eax
    c.ecx = c.esp + 0x24u;  // 005022FA lea ecx, [esp+0x24]
    Push(c, 0x800E00u);  // 005022FE push 0x800E00
    Push(c, c.ecx);  // 00502303 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 00502304 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011A7D0, 0x0050230E);  // 00502309 call 0x0011A7D0
    Push(c, 0x0u);  // 0050230E push 0x00
    Push(c, 0x0u);  // 00502310 push 0x00
    c.edx = c.esp + 0x30u;  // 00502312 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00502316 push edx
    Push(c, c.eax);  // 00502317 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 00502318 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x9221CCu), 0x00502323);  // 0050231D call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00502323 add esp, 0x1C
    if (c.eax == 0xFFFFFFFFu) {  // 00502329 jnz 0x0050232D
        c.eax = 0u;  // 0050232B xor eax, eax
    }
    c.ecx = c.esp + 0x20u;  // 0050232D lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 00502331 mov [esp+0x10], eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00502335 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D640, 0x0050233F);  // 0050233A call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0050233F lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00502343 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0050234D);  // 00502348 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 0050234D lea eax, [esp+0x10]
    Push(c, c.eax);  // 00502351 push eax
    Push(c, c.esi);  // 00502352 push esi
    CallAt(c, R32(0x922688u), 0x00502359);  // 00502353 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00502359 add esp, 0x08
    if (c.ebp < c.ebx) goto loc_005023CD;  // 0050235E jb 0x005023CD
    c.eax = c.ebp + 0x4u;  // 00502360 lea eax, [ebp+0x04]
    c.ebx = c.eax * 4;  // 00502363 lea ebx, [eax*4]
    Push(c, 0x4u);  // 0050236A push 0x04
    Push(c, c.ebx);  // 0050236C push ebx
    CallAt(c, 0x002FB3D0, 0x00502372);  // 0050236D call 0x002FB3D0
    c.edi = c.eax;  // 00502372 mov edi, eax
    c.ebx = c.ebx + c.edi;  // 00502374 add ebx, edi
    c.esp = c.esp + 0x8u;  // 00502376 add esp, 0x08
    if (c.edi == c.ebx) goto loc_00502391;  // 0050237B jz 0x00502391
    c.ecx = c.ecx;  // 0050237D lea ecx, [ecx]
loc_00502380:
    if (c.eax != 0) {  // 00502382 jz 0x0050238A
        W32(c.eax, 0x0u);  // 00502384 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 0050238A add eax, 0x04
    if (c.eax != c.ebx) goto loc_00502380;  // 0050238F jnz 0x00502380
loc_00502391:
    if (int32_t(c.ebp) == 0) goto loc_005023AB;  // 00502393 jbe 0x005023AB
    c.ecx = R32(c.esp + 0x2Cu);  // 00502395 mov ecx, [esp+0x2C]
    c.eax = c.edi;  // 00502399 mov eax, edi
    c.ecx = c.ecx - c.edi;  // 0050239B sub ecx, edi
    c.edx = c.ebp;  // 0050239D mov edx, ebp
loc_005023A0:
    c.ebx = R32(c.ecx + c.eax * 1);  // 005023A0 mov ebx, [ecx+eax*1]
    W32(c.eax, c.ebx);  // 005023A3 mov [eax], ebx
    c.eax = c.eax + 0x4u;  // 005023A5 add eax, 0x04
    c.edx = c.edx - 1u;  // 005023A8 dec edx
    if (c.edx != 0) goto loc_005023A0;  // 005023A9 jnz 0x005023A0
loc_005023AB:
    c.eax = R32(c.esp + 0x2Cu);  // 005023AB mov eax, [esp+0x2C]
    if (c.eax != 0) {  // 005023B1 jz 0x005023BC
        Push(c, c.eax);  // 005023B3 push eax
        CallAt(c, 0x002F5E10, 0x005023B9);  // 005023B4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005023B9 add esp, 0x04
    }
    c.eax = c.ebp + 0x4u;  // 005023BC lea eax, [ebp+0x04]
    c.ebx = c.eax;  // 005023BF mov ebx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 005023C1 mov [esp+0x2C], edi
    c.edi = R32(c.esp + 0x24u);  // 005023C5 mov edi, [esp+0x24]
    W32(c.esp + 0x30u, c.ebx);  // 005023C9 mov [esp+0x30], ebx
loc_005023CD:
    c.ecx = R32(c.esp + 0x2Cu);  // 005023CD mov ecx, [esp+0x2C]
    W32(c.ecx + c.ebp * 4, c.esi);  // 005023D1 mov [ecx+ebp*4], esi
    c.esi = R32(c.esp + 0x14u);  // 005023D4 mov esi, [esp+0x14]
    c.ebp = c.ebp + 1u;  // 005023D8 inc ebp
    c.esi = c.esi + 1u;  // 005023D9 inc esi
    Push(c, c.edi);  // 005023DA push edi
    W32(c.esp + 0x38u, c.ebp);  // 005023DB mov [esp+0x38], ebp
    W32(c.esp + 0x18u, c.esi);  // 005023DF mov [esp+0x18], esi
    CallAt(c, R32(0x922B88u), 0x005023E9);  // 005023E3 call [0x00922B88]
    c.edx = 0u;  // 005023E9 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005023EB add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005023F0 setnle dl
    c.eax = c.edx;  // 005023F3 mov eax, edx
    if (c.eax != 0) goto loc_00502287;  // 005023F7 jnz 0x00502287
loc_005023FD:
    Push(c, 0x82DDA8u);  // 005023FD push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00502402 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0050240B);  // 00502406 call 0x0011EB50
    c.ebx = 0x5u;  // 0050240B mov ebx, 0x05
    Push(c, 0x800DE0u);  // 00502410 push 0x800DE0
    c.ecx = c.esp + 0x20u;  // 00502415 lea ecx, [esp+0x20]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00502419 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x00502422);  // 0050241D call 0x0011EB50
    Push(c, 0x0u);  // 00502422 push 0x00
    Push(c, 0x0u);  // 00502424 push 0x00
    c.eax = c.esp + 0x20u;  // 00502426 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0050242A push eax
    c.ecx = c.esp + 0x28u;  // 0050242B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0050242F push ecx
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 00502430 mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x9221CCu), 0x0050243B);  // 00502435 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0050243B add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00502441 jnz 0x00502445
        c.eax = 0u;  // 00502443 xor eax, eax
    }
    c.ecx = c.esp + 0x1Cu;  // 00502445 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 00502449 mov [esp+0x10], eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0050244D mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x00502456);  // 00502451 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00502456 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0050245A mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00502464);  // 0050245F call 0x0011D640
    c.edx = c.esp + 0x24u;  // 00502464 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00502468 push edx
    c.ecx = c.esp + 0x14u;  // 00502469 lea ecx, [esp+0x14]
    CallAt(c, 0x00119A80, 0x00502472);  // 0050246D call 0x00119A80
    Push(c, 0x0u);  // 00502472 push 0x00
    Push(c, 0x0u);  // 00502474 push 0x00
    Push(c, 0x0u);  // 00502476 push 0x00
    Push(c, 0xD786B4Cu);  // 00502478 push 0xD786B4C
    Push(c, c.eax);  // 0050247D push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 0050247E mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221C4u), 0x00502489);  // 00502483 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00502489 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0050248C lea ecx, [esp+0x24]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00502490 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0050249A);  // 00502495 call 0x0011D640
    Push(c, 0x800DE0u);  // 0050249A push 0x800DE0
    c.ecx = c.esp + 0x28u;  // 0050249F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005024A8);  // 005024A3 call 0x0011EB50
    c.edi = c.eax;  // 005024A8 mov edi, eax
    ua = c.ebp; ub = 0x1u;
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 005024AD mov byte ptr [esp+0x40], 0x08
    if (ua <= ub) {  // 005024B2 jnbe 0x005024C4
        Push(c, c.ebx);  // 005024B4 push ebx
        Push(c, 0x2u);  // 005024B5 push 0x02
        c.ecx = c.esp + 0x34u;  // 005024B7 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x005024C0);  // 005024BB call 0x00015A90
        c.ebp = R32(c.esp + 0x34u);  // 005024C0 mov ebp, [esp+0x34]
    }
    c.esi = R32(c.esp + 0x2Cu);  // 005024C4 mov esi, [esp+0x2C]
    c.esi = c.esi + 0x4u;  // 005024C8 add esi, 0x04
    if (int32_t(c.ebp) == 0) {  // 005024CD jnbe 0x005024DC
        Push(c, 0x4u);  // 005024CF push 0x04
        Push(c, 0x1u);  // 005024D1 push 0x01
        c.ecx = c.esp + 0x34u;  // 005024D3 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x005024DC);  // 005024D7 call 0x00015A90
    }
    Push(c, c.edi);  // 005024DC push edi
    Push(c, c.esi);  // 005024DD push esi
    Push(c, c.ecx);  // 005024DE push ecx
    c.ecx = R32(c.esp + 0x38u);  // 005024DF mov ecx, [esp+0x38]
    c.edx = R32(c.ecx);  // 005024E3 mov edx, [ecx]
    c.eax = c.esp;  // 005024E5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005024E7 mov [esp+0x34], esp
    Push(c, 0x4F0DE0u);  // 005024EB push 0x4F0DE0
    Push(c, 0x0u);  // 005024F0 push 0x00
    Push(c, 0x0u);  // 005024F2 push 0x00
    Push(c, 0x0u);  // 005024F4 push 0x00
    Push(c, 0x0u);  // 005024F6 push 0x00
    W32(c.eax, c.edx);  // 005024F8 mov [eax], edx
    CallAt(c, 0x0045B3B0, 0x005024FF);  // 005024FA call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 005024FF add esp, 0x20
    c.ecx = c.esp + 0x24u;  // 00502502 lea ecx, [esp+0x24]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00502506 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00502510);  // 0050250B call 0x0011D640
    Push(c, 0x800DD0u);  // 00502510 push 0x800DD0
    c.ecx = c.esp + 0x20u;  // 00502515 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0050251E);  // 00502519 call 0x0011EB50
    Push(c, 0x0u);  // 0050251E push 0x00
    Push(c, 0x0u);  // 00502520 push 0x00
    Push(c, 0x0u);  // 00502522 push 0x00
    c.eax = c.esp + 0x28u;  // 00502524 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00502528 push 0xD786B4C
    Push(c, c.eax);  // 0050252D push eax
    W8(c.esp + 0x54u, uint8_t(0x9u));  // 0050252E mov byte ptr [esp+0x54], 0x09
    CallAt(c, R32(0x9221C4u), 0x00502539);  // 00502533 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00502539 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0050253C lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 00502540 mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00502542 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0050254C);  // 00502547 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0050254C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00502550 push ecx
    c.ecx = c.esp + 0x4Cu;  // 00502551 lea ecx, [esp+0x4C]
    CallAt(c, 0x00119E50, 0x0050255A);  // 00502555 call 0x00119E50
    Push(c, 0x0u);  // 0050255A push 0x00
    Push(c, 0x0u);  // 0050255C push 0x00
    Push(c, 0x0u);  // 0050255E push 0x00
    Push(c, 0xD786B4Cu);  // 00502560 push 0xD786B4C
    Push(c, c.eax);  // 00502565 push eax
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 00502566 mov byte ptr [esp+0x54], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00502571);  // 0050256B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00502571 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00502574 lea ecx, [esp+0x24]
    c.edi = c.eax;  // 00502578 mov edi, eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0050257A mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00502584);  // 0050257F call 0x0011D640
    Push(c, c.edi);  // 00502584 push edi
    Push(c, c.esi);  // 00502585 push esi
    CallAt(c, R32(0x922590u), 0x0050258C);  // 00502586 call [0x00922590]
    Push(c, 0x3F800000u);  // 0050258C push 0x3F800000
    Push(c, c.esi);  // 00502591 push esi
    CallAt(c, R32(0x9225A4u), 0x00502598);  // 00502592 call [0x009225A4]
    c.esp = c.esp + 0xCu;  // 00502598 add esp, 0x0C
    c.eax = c.esp;  // 0050259B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0050259D mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005025A1 mov [eax], esi
    CallAt(c, 0x001904F0, 0x005025A8);  // 005025A3 call 0x001904F0
    c.xmm[0] = X86Xmm{};  // 005025A8 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 005025AB movss [eax], xmm0
    c.eax = c.esp;  // 005025AF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005025B1 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005025B5 mov [eax], esi
    CallAt(c, 0x0018FB10, 0x005025BC);  // 005025B7 call 0x0018FB10
    LoadSS(c, 0, R32(0x83EB20u));  // 005025BC movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 005025C4 movss [eax], xmm0
    c.eax = c.esp;  // 005025C8 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005025CA mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005025CE mov [eax], esi
    CallAt(c, 0x00194630, 0x005025D5);  // 005025D0 call 0x00194630
    LoadSS(c, 0, R32(0x83EB24u));  // 005025D5 movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 005025DD movss [eax], xmm0
    c.eax = c.esp;  // 005025E1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005025E3 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005025E7 mov [eax], esi
    CallAt(c, 0x00193310, 0x005025EE);  // 005025E9 call 0x00193310
    LoadSS(c, 0, R32(0x83EAF4u));  // 005025EE movss xmm0, dword ptr [0x0083EAF4]
    Push(c, 0x10u);  // 005025F6 push 0x10
    W32(c.eax, c.xmm[0].u[0]);  // 005025F8 movss [eax], xmm0
    CallAt(c, R32(0x922928u), 0x00502602);  // 005025FC call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00502602 add esp, 0x08
    if (c.eax != 0) {  // 00502607 jz 0x00502624
        W32(c.eax, 0x7F4A28u);  // 00502609 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F0D10u);  // 0050260F mov dword ptr [eax+0x04], 0x4F0D10
        W32(c.eax + 0x8u, c.esi);  // 00502616 mov [eax+0x08], esi
        c.edx = R32(0x921DD0u);  // 00502619 mov edx, [0x00921DD0]
        W32(c.eax + 0xCu, c.edx);  // 0050261F mov [eax+0x0C], edx
        goto loc_00502626;  // 00502622 jmp 0x00502626
    }
    c.eax = 0u;  // 00502624 xor eax, eax
loc_00502626:
    Push(c, 0x0u);  // 00502626 push 0x00
    Push(c, c.eax);  // 00502628 push eax
    Push(c, c.esi);  // 00502629 push esi
    Push(c, 0x0u);  // 0050262A push 0x00
    Push(c, 0x0u);  // 0050262C push 0x00
    Push(c, 0x0u);  // 0050262E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00502636);  // 00502630 call [0x0092216C]
    c.ebx = R32(c.esp + 0x60u);  // 00502636 mov ebx, [esp+0x60]
    c.ebp = 0x2B740DD3u;  // 0050263A mov ebp, 0x2B740DD3
    c.esp = c.esp + 0x18u;  // 0050263F add esp, 0x18
    W32(c.esp + 0x24u, c.ebp);  // 00502642 mov [esp+0x24], ebp
loc_00502646:
    Push(c, c.ebp);  // 00502646 push ebp
    Push(c, c.ecx);  // 00502647 push ecx
    c.eax = c.esp;  // 00502648 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0050264A mov [esp+0x30], esp
    W32(c.eax, c.ebx);  // 0050264E mov [eax], ebx
    CallAt(c, 0x0011E570, 0x00502655);  // 00502650 call 0x0011E570
    c.eax = R32(c.esp + 0x2Cu);  // 00502655 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00502659 add esp, 0x08
    Push(c, c.eax);  // 0050265C push eax
    Push(c, c.ecx);  // 0050265D push ecx
    c.eax = c.esp;  // 0050265E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00502660 mov [esp+0x30], esp
    W32(c.eax, c.ebx);  // 00502664 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0050266B);  // 00502666 call 0x0011E570
    Push(c, c.ebx);  // 0050266B push ebx
    CallAt(c, R32(0x922588u), 0x00502672);  // 0050266C call [0x00922588]
    c.esi = c.eax;  // 00502672 mov esi, eax
    Push(c, c.esi);  // 00502674 push esi
    CallAt(c, R32(0x922210u), 0x0050267B);  // 00502675 call [0x00922210]
    c.esp = c.esp + 0x10u;  // 0050267B add esp, 0x10
    if (c.eax == 0) goto loc_00502646;  // 00502680 jz 0x00502646
    Push(c, c.esi);  // 00502682 push esi
    CallAt(c, 0x0011DB20, 0x00502688);  // 00502683 call 0x0011DB20
    c.edi = c.eax;  // 00502688 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0050268A add esp, 0x04
    if (c.edi == 0) {  // 0050268F jnz 0x00502696
        c.edi = 0x922E94u;  // 00502691 mov edi, 0x922E94
    }
    Push(c, 0xD50635C7u);  // 00502696 push 0xD50635C7
    c.ecx = c.edi;  // 0050269B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005026A2);  // 0050269D call 0x0011DB70
    if (c.eax == 0) {  // 005026A4 jnz 0x005026C1
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005026A6 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x48u, uint8_t((c.ecx & 0xFF)));  // 005026AC mov byte ptr [esp+0x48], cl
        c.edx = R32(c.esp + 0x48u);  // 005026B0 mov edx, [esp+0x48]
        Push(c, c.edx);  // 005026B4 push edx
        Push(c, 0xD50635C7u);  // 005026B5 push 0xD50635C7
        c.ecx = c.edi;  // 005026BA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005026C1);  // 005026BC call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00502646;  // 005026C4 jnz 0x00502646
    Push(c, 0x10u);  // 005026C6 push 0x10
    CallAt(c, R32(0x922928u), 0x005026CE);  // 005026C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005026CE add esp, 0x04
    if (c.eax != 0) {  // 005026D3 jz 0x005026EE
        W32(c.eax, 0x7F4AACu);  // 005026D5 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x4F4730u);  // 005026DB mov dword ptr [eax+0x04], 0x4F4730
        W32(c.eax + 0x8u, c.esi);  // 005026E2 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 005026E5 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 005026E9 mov [eax+0x0C], ecx
        goto loc_005026F0;  // 005026EC jmp 0x005026F0
    }
    c.eax = 0u;  // 005026EE xor eax, eax
loc_005026F0:
    Push(c, 0x0u);  // 005026F0 push 0x00
    Push(c, c.eax);  // 005026F2 push eax
    Push(c, c.esi);  // 005026F3 push esi
    Push(c, 0x0u);  // 005026F4 push 0x00
    Push(c, 0x0u);  // 005026F6 push 0x00
    Push(c, 0x0u);  // 005026F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00502700);  // 005026FA call [0x0092216C]
    Push(c, c.esi);  // 00502700 push esi
    CallAt(c, 0x0011DB20, 0x00502706);  // 00502701 call 0x0011DB20
    c.esi = c.eax;  // 00502706 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 00502708 add esp, 0x1C
    if (c.esi == 0) {  // 0050270D jnz 0x00502714
        c.esi = 0x922E94u;  // 0050270F mov esi, 0x922E94
    }
    Push(c, 0xD50635C7u);  // 00502714 push 0xD50635C7
    c.ecx = c.esi;  // 00502719 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00502720);  // 0050271B call 0x0011DB70
    if (c.eax == 0) {  // 00502722 jnz 0x0050273F
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00502724 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.edx & 0xFF)));  // 0050272A mov byte ptr [esp+0x20], dl
        c.eax = R32(c.esp + 0x20u);  // 0050272E mov eax, [esp+0x20]
        Push(c, c.eax);  // 00502732 push eax
        Push(c, 0xD50635C7u);  // 00502733 push 0xD50635C7
        c.ecx = c.esi;  // 00502738 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0050273F);  // 0050273A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0050273F mov byte ptr [eax], 0x01
    goto loc_00502646;  // 00502742 jmp 0x00502646
}

// BroLvl_kasspass_Wait_pass_WaitLoop_513E30_e8_precave_guys (00514360): calls Scr_Wait, BroLvl_kasserine_pass_WaitLoop_513E30 ("e8_precave_guys"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "e8_stairs_wait_node"), the script interface's GScr_SetGoalPosFromNode, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "in_tunnel_node"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "cave_denley_convo_node"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "in_tunnel_node"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "cave_obryant_convo_node"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "in_tunnel_node"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "cave_kelly_convo_node"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, Scr_Wait, the script interface's ScrSentient_SetFloat_18 (3 times), Scr_WaitTillTimeout (3 times), Scr_Wait (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x40000000, 0x605D2365, 0x41800000, 0x41F00000, 0x3F99999A); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event8Charge; in an SEH frame, its script strings released
void BroLvl_kasspass_Wait_pass_WaitLoop_513E30_e8_precave_guys(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00514360 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00514366 push 0xFFFFFFFF
    Push(c, 0x3481CAu);  // 00514368 push 0x3481CA
    Push(c, c.eax);  // 0051436D push eax
    W32(c.fs_base, c.esp);  // 0051436E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00514375 sub esp, 0x0C
    Push(c, c.ebx);  // 00514378 push ebx
    Push(c, c.esi);  // 00514379 push esi
    Push(c, 0x40000000u);  // 0051437A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00514384);  // 0051437F call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00514384 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00514389 add esp, 0x04
    if (c.eax != 0) {  // 0051438E jz 0x00514395
        c.esi = c.eax + 0x4u;  // 00514390 lea esi, [eax+0x04]
        goto loc_00514397;  // 00514393 jmp 0x00514397
    }
    c.esi = 0u;  // 00514395 xor esi, esi
loc_00514397:
    c.eax = 0x2D36ED4Eu;  // 00514397 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0051439C push eax
    c.eax = R32(0x922EC0u);  // 0051439D mov eax, [0x00922EC0]
    Push(c, c.eax);  // 005143A2 push eax
    Push(c, c.ecx);  // 005143A3 push ecx
    c.ecx = c.esp;  // 005143A4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005143A6 mov [esp+0x1C], esp
    Push(c, 0x801800u);  // 005143AA push 0x801800
    CallAt(c, 0x0011EB50, 0x005143B4);  // 005143AF call 0x0011EB50
    Push(c, c.ecx);  // 005143B4 push ecx
    c.ecx = R32(c.esi);  // 005143B5 mov ecx, [esi]
    c.eax = c.esp;  // 005143B7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005143B9 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005143BD mov [eax], ecx
    CallAt(c, 0x00513E30, 0x005143C4);  // 005143BF call 0x00513E30
    c.eax = R32(0x921DBCu);  // 005143C4 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 005143C9 add esp, 0x10
    if (c.eax != 0) {  // 005143CE jz 0x005143D5
        c.eax = c.eax + 0x4u;  // 005143D0 add eax, 0x04
        goto loc_005143D7;  // 005143D3 jmp 0x005143D7
    }
    c.eax = 0u;  // 005143D5 xor eax, eax
loc_005143D7:
    c.eax = R32(c.eax);  // 005143D7 mov eax, [eax]
    Push(c, 0x605D2365u);  // 005143D9 push 0x605D2365
    Push(c, c.eax);  // 005143DE push eax
    CallAt(c, R32(0x9221A4u), 0x005143E5);  // 005143DF call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005143E5 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005143E8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005143ED lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0x0u);  // 005143F1 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011EB50, 0x005143FE);  // 005143F9 call 0x0011EB50
    Push(c, 0x8018F0u);  // 005143FE push 0x8018F0
    c.ecx = c.esp + 0x10u;  // 00514403 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0x0u);  // 00514407 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x00514414);  // 0051440F call 0x0011EB50
    Push(c, 0x0u);  // 00514414 push 0x00
    Push(c, 0x0u);  // 00514416 push 0x00
    c.edx = c.esp + 0x18u;  // 00514418 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051441C push edx
    c.eax = c.esp + 0x18u;  // 0051441D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00514421 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00514422 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x0051442D);  // 00514427 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0051442D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00514430 add esp, 0x10
    if (c.eax == c.esi) {  // 00514435 jnz 0x00514439
        c.eax = 0u;  // 00514437 xor eax, eax
    }
    c.ecx = c.esp + 0xCu;  // 00514439 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 0051443D mov [esp+0x08], eax
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00514441 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0051444B);  // 00514446 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0051444B lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 0051444F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00514458);  // 00514453 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00514458 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x840u);  // 0051445E mov eax, [ecx+0x840]
    c.edx = c.esp + 0x8u;  // 00514464 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00514468 push edx
    Push(c, c.eax);  // 00514469 push eax
    CallAt(c, R32(0x922688u), 0x00514470);  // 0051446A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00514470 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00514473 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00514478 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00514481);  // 0051447C call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00514481 lea eax, [esp+0x0C]
    c.ebx = 0x2u;  // 00514485 mov ebx, 0x02
    Push(c, c.eax);  // 0051448A push eax
    c.ecx = c.esp + 0xCu;  // 0051448B lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 0051448F mov [esp+0x20], ebx
    CallAt(c, 0x00119A80, 0x00514498);  // 00514493 call 0x00119A80
    Push(c, 0x0u);  // 00514498 push 0x00
    Push(c, 0x0u);  // 0051449A push 0x00
    c.ecx = c.esp + 0x18u;  // 0051449C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005144A0 push ecx
    Push(c, c.eax);  // 005144A1 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 005144A2 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221CCu), 0x005144AD);  // 005144A7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005144AD add esp, 0x10
    if (c.eax == c.esi) {  // 005144B2 jnz 0x005144B6
        c.eax = 0u;  // 005144B4 xor eax, eax
    }
    c.ecx = c.esp + 0xCu;  // 005144B6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 005144BA mov [esp+0x08], eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 005144BE mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x005144C7);  // 005144C2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005144C7 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 005144CB mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005144D4);  // 005144CF call 0x0011D640
    c.edx = R32(0x921DBCu);  // 005144D4 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 005144DA mov eax, [edx+0x9E8]
    c.ecx = c.esp + 0x8u;  // 005144E0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005144E4 push ecx
    Push(c, c.eax);  // 005144E5 push eax
    CallAt(c, R32(0x922688u), 0x005144EC);  // 005144E6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005144EC add esp, 0x08
    Push(c, 0x82DDA8u);  // 005144EF push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005144F4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005144FD);  // 005144F8 call 0x0011EB50
    c.ebx = 0x4u;  // 005144FD mov ebx, 0x04
    Push(c, 0x8018E0u);  // 00514502 push 0x8018E0
    c.ecx = c.esp + 0x14u;  // 00514507 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebx);  // 0051450B mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x00514514);  // 0051450F call 0x0011EB50
    Push(c, 0x0u);  // 00514514 push 0x00
    Push(c, 0x0u);  // 00514516 push 0x00
    c.edx = c.esp + 0x14u;  // 00514518 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051451C push edx
    c.eax = c.esp + 0x1Cu;  // 0051451D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00514521 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x5u));  // 00514522 mov byte ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0051452D);  // 00514527 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0051452D add esp, 0x10
    if (c.eax == c.esi) {  // 00514532 jnz 0x00514536
        c.eax = 0u;  // 00514534 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 00514536 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0051453A mov [esp+0x08], eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 0051453E mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00514547);  // 00514542 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00514547 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0051454B mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00514554);  // 0051454F call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00514554 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 0051455A mov eax, [ecx+0x974]
    c.edx = c.esp + 0x8u;  // 00514560 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00514564 push edx
    Push(c, c.eax);  // 00514565 push eax
    CallAt(c, R32(0x922688u), 0x0051456C);  // 00514566 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0051456C add esp, 0x08
    c.eax = 0x32304Cu;  // 0051456F mov eax, 0x32304C
    Push(c, c.eax);  // 00514574 push eax
    Push(c, c.ecx);  // 00514575 push ecx
    c.ecx = R32(0x921DBCu);  // 00514576 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0051457C mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00514582 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00514584 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00514588 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0051458F);  // 0051458A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051458F add esp, 0x08
    Push(c, 0x82DDA8u);  // 00514592 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00514597 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005145A0);  // 0051459B call 0x0011EB50
    c.ebx = 0x6u;  // 005145A0 mov ebx, 0x06
    Push(c, 0x8018C8u);  // 005145A5 push 0x8018C8
    c.ecx = c.esp + 0x14u;  // 005145AA lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebx);  // 005145AE mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x005145B7);  // 005145B2 call 0x0011EB50
    Push(c, 0x0u);  // 005145B7 push 0x00
    Push(c, 0x0u);  // 005145B9 push 0x00
    c.eax = c.esp + 0x14u;  // 005145BB lea eax, [esp+0x14]
    Push(c, c.eax);  // 005145BF push eax
    c.ecx = c.esp + 0x1Cu;  // 005145C0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005145C4 push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x7u));  // 005145C5 mov byte ptr [esp+0x2C], 0x07
    CallAt(c, R32(0x9221CCu), 0x005145D0);  // 005145CA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005145D0 add esp, 0x10
    if (c.eax == c.esi) {  // 005145D5 jnz 0x005145D9
        c.eax = 0u;  // 005145D7 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 005145D9 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 005145DD mov [esp+0x08], eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 005145E1 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x005145EA);  // 005145E5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005145EA lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 005145EE mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005145F7);  // 005145F2 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 005145F7 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 005145FD mov eax, [edx+0x974]
    c.ecx = c.esp + 0x8u;  // 00514603 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00514607 push ecx
    Push(c, c.eax);  // 00514608 push eax
    CallAt(c, R32(0x922688u), 0x0051460F);  // 00514609 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0051460F add esp, 0x08
    Push(c, 0x82DDA8u);  // 00514612 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00514617 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00514620);  // 0051461B call 0x0011EB50
    c.ebx = 0x8u;  // 00514620 mov ebx, 0x08
    Push(c, 0x8018E0u);  // 00514625 push 0x8018E0
    c.ecx = c.esp + 0x14u;  // 0051462A lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebx);  // 0051462E mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x00514637);  // 00514632 call 0x0011EB50
    Push(c, 0x0u);  // 00514637 push 0x00
    Push(c, 0x0u);  // 00514639 push 0x00
    c.edx = c.esp + 0x14u;  // 0051463B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051463F push edx
    c.eax = c.esp + 0x1Cu;  // 00514640 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00514644 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x9u));  // 00514645 mov byte ptr [esp+0x2C], 0x09
    CallAt(c, R32(0x9221CCu), 0x00514650);  // 0051464A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00514650 add esp, 0x10
    if (c.eax == c.esi) {  // 00514655 jnz 0x00514659
        c.eax = 0u;  // 00514657 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 00514659 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0051465D mov [esp+0x08], eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00514661 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x0051466A);  // 00514665 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0051466A lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0051466E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00514677);  // 00514672 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00514677 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E8u);  // 0051467D mov eax, [ecx+0x9E8]
    c.edx = c.esp + 0x8u;  // 00514683 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00514687 push edx
    Push(c, c.eax);  // 00514688 push eax
    CallAt(c, R32(0x922688u), 0x0051468F);  // 00514689 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0051468F add esp, 0x08
    c.eax = 0x32304Cu;  // 00514692 mov eax, 0x32304C
    Push(c, c.eax);  // 00514697 push eax
    Push(c, c.ecx);  // 00514698 push ecx
    c.ecx = R32(0x921DBCu);  // 00514699 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 0051469F mov edx, [ecx+0x9E8]
    c.eax = c.esp;  // 005146A5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005146A7 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005146AB mov [eax], edx
    CallAt(c, 0x0011E570, 0x005146B2);  // 005146AD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005146B2 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005146B5 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005146BA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005146C3);  // 005146BE call 0x0011EB50
    c.ebx = 0xAu;  // 005146C3 mov ebx, 0x0A
    Push(c, 0x8018B0u);  // 005146C8 push 0x8018B0
    c.ecx = c.esp + 0x14u;  // 005146CD lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebx);  // 005146D1 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x005146DA);  // 005146D5 call 0x0011EB50
    Push(c, 0x0u);  // 005146DA push 0x00
    Push(c, 0x0u);  // 005146DC push 0x00
    c.eax = c.esp + 0x14u;  // 005146DE lea eax, [esp+0x14]
    Push(c, c.eax);  // 005146E2 push eax
    c.ecx = c.esp + 0x1Cu;  // 005146E3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005146E7 push ecx
    W8(c.esp + 0x2Cu, uint8_t(0xBu));  // 005146E8 mov byte ptr [esp+0x2C], 0x0B
    CallAt(c, R32(0x9221CCu), 0x005146F3);  // 005146ED call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005146F3 add esp, 0x10
    if (c.eax == c.esi) {  // 005146F8 jnz 0x005146FC
        c.eax = 0u;  // 005146FA xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 005146FC lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 00514700 mov [esp+0x08], eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00514704 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x0051470D);  // 00514708 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0051470D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00514711 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0051471A);  // 00514715 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0051471A mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 00514720 mov eax, [edx+0x9E8]
    c.ecx = c.esp + 0x8u;  // 00514726 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0051472A push ecx
    Push(c, c.eax);  // 0051472B push eax
    CallAt(c, R32(0x922688u), 0x00514732);  // 0051472C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00514732 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00514735 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0051473A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00514743);  // 0051473E call 0x0011EB50
    Push(c, 0x8018E0u);  // 00514743 push 0x8018E0
    c.ecx = c.esp + 0x14u;  // 00514748 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0xCu);  // 0051474C mov dword ptr [esp+0x20], 0x0C
    CallAt(c, 0x0011EB50, 0x00514759);  // 00514754 call 0x0011EB50
    Push(c, 0x0u);  // 00514759 push 0x00
    Push(c, 0x0u);  // 0051475B push 0x00
    c.edx = c.esp + 0x14u;  // 0051475D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00514761 push edx
    c.eax = c.esp + 0x1Cu;  // 00514762 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00514766 push eax
    W8(c.esp + 0x2Cu, uint8_t(0xDu));  // 00514767 mov byte ptr [esp+0x2C], 0x0D
    CallAt(c, R32(0x9221CCu), 0x00514772);  // 0051476C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00514772 add esp, 0x10
    if (c.eax == c.esi) {  // 00514777 jnz 0x0051477B
        c.eax = 0u;  // 00514779 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0051477B lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0051477F mov [esp+0x08], eax
    W8(c.esp + 0x1Cu, uint8_t(0xCu));  // 00514783 mov byte ptr [esp+0x1C], 0x0C
    CallAt(c, 0x0011D640, 0x0051478D);  // 00514788 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0051478D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00514791 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0051479A);  // 00514795 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0051479A mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x840u);  // 005147A0 mov eax, [ecx+0x840]
    c.edx = c.esp + 0x8u;  // 005147A6 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005147AA push edx
    Push(c, c.eax);  // 005147AB push eax
    CallAt(c, R32(0x922688u), 0x005147B2);  // 005147AC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005147B2 add esp, 0x08
    c.eax = 0x32304Cu;  // 005147B5 mov eax, 0x32304C
    Push(c, c.eax);  // 005147BA push eax
    Push(c, c.ecx);  // 005147BB push ecx
    c.ecx = R32(0x921DBCu);  // 005147BC mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 005147C2 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 005147C8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005147CA mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005147CE mov [eax], edx
    CallAt(c, 0x0011E570, 0x005147D5);  // 005147D0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005147D5 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005147D8 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005147DD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005147E6);  // 005147E1 call 0x0011EB50
    c.ebx = 0xEu;  // 005147E6 mov ebx, 0x0E
    Push(c, 0x801898u);  // 005147EB push 0x801898
    c.ecx = c.esp + 0x14u;  // 005147F0 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebx);  // 005147F4 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x005147FD);  // 005147F8 call 0x0011EB50
    Push(c, 0x0u);  // 005147FD push 0x00
    Push(c, 0x0u);  // 005147FF push 0x00
    c.eax = c.esp + 0x14u;  // 00514801 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00514805 push eax
    c.ecx = c.esp + 0x1Cu;  // 00514806 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0051480A push ecx
    W8(c.esp + 0x2Cu, uint8_t(0xFu));  // 0051480B mov byte ptr [esp+0x2C], 0x0F
    CallAt(c, R32(0x9221CCu), 0x00514816);  // 00514810 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00514816 add esp, 0x10
    if (c.eax == c.esi) {  // 0051481B jnz 0x0051481F
        c.eax = 0u;  // 0051481D xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0051481F lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 00514823 mov [esp+0x08], eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00514827 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00514830);  // 0051482B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00514830 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00514834 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0051483D);  // 00514838 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0051483D mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x840u);  // 00514843 mov eax, [edx+0x840]
    c.ecx = c.esp + 0x8u;  // 00514849 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0051484D push ecx
    Push(c, c.eax);  // 0051484E push eax
    CallAt(c, R32(0x922688u), 0x00514855);  // 0051484F call [0x00922688]
    c.edx = R32(0x921DBCu);  // 00514855 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051485B add esp, 0x08
    c.eax = 0x32304Cu;  // 0051485E mov eax, 0x32304C
    Push(c, c.eax);  // 00514863 push eax
    Push(c, c.ecx);  // 00514864 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 00514865 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0051486B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0051486D mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00514871 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00514878);  // 00514873 call 0x0011E570
    Push(c, 0x0u);  // 00514878 push 0x00
    CallAt(c, 0x0011E4F0, 0x0051487F);  // 0051487A call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 0051487F mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x840u);  // 00514885 mov eax, [edx+0x840]
    Push(c, 0x41800000u);  // 0051488B push 0x41800000
    Push(c, c.eax);  // 00514890 push eax
    CallAt(c, R32(0x922DF4u), 0x00514897);  // 00514891 call [0x00922DF4]
    c.ecx = R32(0x921DBCu);  // 00514897 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0051489D mov edx, [ecx+0x974]
    Push(c, 0x41800000u);  // 005148A3 push 0x41800000
    Push(c, c.edx);  // 005148A8 push edx
    CallAt(c, R32(0x922DF4u), 0x005148AF);  // 005148A9 call [0x00922DF4]
    c.eax = R32(0x921DBCu);  // 005148AF mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9E8u);  // 005148B4 mov ecx, [eax+0x9E8]
    Push(c, 0x41800000u);  // 005148BA push 0x41800000
    Push(c, c.ecx);  // 005148BF push ecx
    CallAt(c, R32(0x922DF4u), 0x005148C6);  // 005148C0 call [0x00922DF4]
    c.edx = R32(0x921DBCu);  // 005148C6 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x24u;  // 005148CC add esp, 0x24
    c.eax = 0x32304Cu;  // 005148CF mov eax, 0x32304C
    Push(c, 0x41F00000u);  // 005148D4 push 0x41F00000
    Push(c, c.eax);  // 005148D9 push eax
    Push(c, c.ecx);  // 005148DA push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005148DB mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005148E1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005148E3 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005148E7 mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x005148EE);  // 005148E9 call 0x0011E5E0
    c.edx = R32(0x921DBCu);  // 005148EE mov edx, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 005148F4 add esp, 0x0C
    c.eax = 0x32304Cu;  // 005148F7 mov eax, 0x32304C
    Push(c, 0x41F00000u);  // 005148FC push 0x41F00000
    Push(c, c.eax);  // 00514901 push eax
    Push(c, c.ecx);  // 00514902 push ecx
    c.ecx = R32(c.edx + 0x9E8u);  // 00514903 mov ecx, [edx+0x9E8]
    c.eax = c.esp;  // 00514909 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0051490B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0051490F mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x00514916);  // 00514911 call 0x0011E5E0
    c.edx = R32(0x921DBCu);  // 00514916 mov edx, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 0051491C add esp, 0x0C
    c.eax = 0x32304Cu;  // 0051491F mov eax, 0x32304C
    Push(c, 0x41F00000u);  // 00514924 push 0x41F00000
    Push(c, c.eax);  // 00514929 push eax
    Push(c, c.ecx);  // 0051492A push ecx
    c.ecx = R32(c.edx + 0x974u);  // 0051492B mov ecx, [edx+0x974]
    c.eax = c.esp;  // 00514931 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00514933 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00514937 mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x0051493E);  // 00514939 call 0x0011E5E0
    c.edx = R32(0x921DBCu);  // 0051493E mov edx, [0x00921DBC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x994u)));  // 00514944 mov al, byte ptr [edx+0x994]
    c.esp = c.esp + 0xCu;  // 0051494A add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0051496A;  // 0051494F jnz 0x0051496A
loc_00514951:
    Push(c, 0x0u);  // 00514951 push 0x00
    CallAt(c, 0x0011E4F0, 0x00514958);  // 00514953 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00514958 mov eax, [0x00921DBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x994u)));  // 0051495D mov cl, byte ptr [eax+0x994]
    c.esp = c.esp + 0x4u;  // 00514963 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00514951;  // 00514968 jz 0x00514951
loc_0051496A:
    Push(c, 0x3F99999Au);  // 0051496A push 0x3F99999A
    CallAt(c, 0x0011E4F0, 0x00514974);  // 0051496F call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00514974 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00514979 add esp, 0x04
    if (c.eax != 0) {  // 0051497E jz 0x00514985
        c.eax = c.eax + 0x4u;  // 00514980 add eax, 0x04
        goto loc_00514987;  // 00514983 jmp 0x00514987
    }
    c.eax = 0u;  // 00514985 xor eax, eax
loc_00514987:
    c.esi = R32(c.eax);  // 00514987 mov esi, [eax]
    Push(c, 0xCu);  // 00514989 push 0x0C
    CallAt(c, R32(0x922928u), 0x00514991);  // 0051498B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00514991 add esp, 0x04
    if (c.eax != 0) {  // 00514996 jz 0x005149AA
        W32(c.eax, 0x7F5BA0u);  // 00514998 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x504780u);  // 0051499E mov dword ptr [eax+0x04], 0x504780
        W32(c.eax + 0x8u, c.esi);  // 005149A5 mov [eax+0x08], esi
        goto loc_005149AC;  // 005149A8 jmp 0x005149AC
    }
    c.eax = 0u;  // 005149AA xor eax, eax
loc_005149AC:
    Push(c, 0x0u);  // 005149AC push 0x00
    Push(c, c.eax);  // 005149AE push eax
    Push(c, c.esi);  // 005149AF push esi
    Push(c, 0x0u);  // 005149B0 push 0x00
    Push(c, 0x0u);  // 005149B2 push 0x00
    Push(c, 0x0u);  // 005149B4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005149BC);  // 005149B6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 005149BC mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005149C0 add esp, 0x18
    c.esi = Pop(c);  // 005149C3 pop esi
    W32(c.fs_base, c.ecx);  // 005149C4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005149CB pop ebx
    c.esp = c.esp + 0x18u;  // 005149CC add esp, 0x18
    return Ret(c);  // 005149CF ret
}

// BroLvl_kasspass_SetEntFlag4000000_ScrIface_Jump9E8_jeep_is_no_longer_in_idle_st (0051CD30): calls the script interface's GScr_SetEntFlag4000000, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, the script interface's Scr_EndOn (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_KASSPASS ("jeep is no longer in idle state"), Scr_WaitFrames; in an SEH frame, its script strings released
void BroLvl_kasspass_SetEntFlag4000000_ScrIface_Jump9E8_jeep_is_no_longer_in_idle_st(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0051CD30 push 0xFFFFFFFF
    Push(c, 0x348652u);  // 0051CD32 push 0x348652
    c.eax = R32(c.fs_base);  // 0051CD37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051CD3D push eax
    W32(c.fs_base, c.esp);  // 0051CD3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x98u;  // 0051CD45 sub esp, 0x98
    Push(c, c.ebx);  // 0051CD4B push ebx
    Push(c, c.ebp);  // 0051CD4C push ebp
    Push(c, c.esi);  // 0051CD4D push esi
    Push(c, c.edi);  // 0051CD4E push edi
    c.esi = R32(c.esp + 0xB8u);  // 0051CD4F mov esi, [esp+0xB8]
    c.ebx = 0u;  // 0051CD56 xor ebx, ebx
    Push(c, c.esi);  // 0051CD58 push esi
    W32(c.esp + 0xB4u, c.ebx);  // 0051CD59 mov [esp+0xB4], ebx
    CallAt(c, R32(0x922A40u), 0x0051CD66);  // 0051CD60 call [0x00922A40]
    Push(c, c.esi);  // 0051CD66 push esi
    CallAt(c, 0x0011DB20, 0x0051CD6C);  // 0051CD67 call 0x0011DB20
    c.edi = c.eax;  // 0051CD6C mov edi, eax
    c.esp = c.esp + 0x8u;  // 0051CD6E add esp, 0x08
    if (c.edi == c.ebx) {  // 0051CD73 jnz 0x0051CD7A
        c.edi = 0x922E94u;  // 0051CD75 mov edi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 0051CD7A push 0xC5DC77E2
    c.ecx = c.edi;  // 0051CD7F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CD86);  // 0051CD81 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CD88 jnz 0x0051CDA4
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0051CD8A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0051CD8F mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 0051CD93 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0051CD97 push ecx
        Push(c, 0xC5DC77E2u);  // 0051CD98 push 0xC5DC77E2
        c.ecx = c.edi;  // 0051CD9D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CDA4);  // 0051CD9F call 0x0011EA10
    }
    Push(c, c.esi);  // 0051CDA4 push esi
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0051CDA5 mov byte ptr [eax], bl
    CallAt(c, 0x0011DB20, 0x0051CDAC);  // 0051CDA7 call 0x0011DB20
    c.edi = c.eax;  // 0051CDAC mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CDAE add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CDB3 jnz 0x0051CDBA
        c.edi = 0x922E94u;  // 0051CDB5 mov edi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 0051CDBA push 0x801B0287
    c.ecx = c.edi;  // 0051CDBF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CDC6);  // 0051CDC1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CDC8 jnz 0x0051CDE5
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0051CDCA mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 0051CDD0 mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 0051CDD4 mov eax, [esp+0x10]
        Push(c, c.eax);  // 0051CDD8 push eax
        Push(c, 0x801B0287u);  // 0051CDD9 push 0x801B0287
        c.ecx = c.edi;  // 0051CDDE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CDE5);  // 0051CDE0 call 0x0011EA10
    }
    Push(c, c.esi);  // 0051CDE5 push esi
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0051CDE6 mov byte ptr [eax], bl
    CallAt(c, 0x0011DB20, 0x0051CDED);  // 0051CDE8 call 0x0011DB20
    c.edi = c.eax;  // 0051CDED mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CDEF add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CDF4 jnz 0x0051CDFB
        c.edi = 0x922E94u;  // 0051CDF6 mov edi, 0x922E94
    }
    Push(c, 0x991CE6DCu);  // 0051CDFB push 0x991CE6DC
    c.ecx = c.edi;  // 0051CE00 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CE07);  // 0051CE02 call 0x0011DB70
    c.ebp = c.eax;  // 0051CE07 mov ebp, eax
    if (c.ebp == c.ebx) {  // 0051CE0B jnz 0x0051CE21
        c.eax = R32(0x922EC0u);  // 0051CE0D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0051CE12 push eax
        Push(c, 0x991CE6DCu);  // 0051CE13 push 0x991CE6DC
        c.ecx = c.edi;  // 0051CE18 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CE1F);  // 0051CE1A call 0x0011EA10
        c.ebp = c.eax;  // 0051CE1F mov ebp, eax
    }
    CallAt(c, R32(0x92219Cu), 0x0051CE27);  // 0051CE21 call [0x0092219C]
    W32(c.ebp, c.eax);  // 0051CE27 mov [ebp], eax
    ua = uint32_t(R8(c.esp + 0xC4u)); ub = (c.ebx & 0xFF);
    c.ebp = R32(c.esp + 0xBCu);  // 0051CE31 mov ebp, [esp+0xBC]
    if (ua != ub) {  // 0051CE38 jz 0x0051CE49
        Push(c, 0x485DE552u);  // 0051CE3A push 0x485DE552
        Push(c, c.ebp);  // 0051CE3F push ebp
        CallAt(c, R32(0x922188u), 0x0051CE46);  // 0051CE40 call [0x00922188]
        c.esp = c.esp + 0x8u;  // 0051CE46 add esp, 0x08
    }
    Push(c, 0xD3832135u);  // 0051CE49 push 0xD3832135
    Push(c, c.esi);  // 0051CE4E push esi
    CallAt(c, R32(0x922188u), 0x0051CE55);  // 0051CE4F call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0051CE55 add esp, 0x08
loc_0051CE58:
    Push(c, c.esi);  // 0051CE58 push esi
    CallAt(c, 0x0011DB20, 0x0051CE5E);  // 0051CE59 call 0x0011DB20
    c.edi = c.eax;  // 0051CE5E mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CE60 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CE65 jnz 0x0051CE6C
        c.edi = 0x922E94u;  // 0051CE67 mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051CE6C push 0x65A4B507
    c.ecx = c.edi;  // 0051CE71 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CE78);  // 0051CE73 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CE7A jnz 0x0051CE8E
        c.eax = R32(0x922EB4u);  // 0051CE7C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051CE81 push eax
        Push(c, 0x65A4B507u);  // 0051CE82 push 0x65A4B507
        c.ecx = c.edi;  // 0051CE87 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CE8E);  // 0051CE89 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0051CE8E mov ecx, [eax]
    Push(c, c.ebp);  // 0051CE90 push ebp
    W32(c.esp + 0x1Cu, c.ecx);  // 0051CE91 mov [esp+0x1C], ecx
    CallAt(c, R32(0x922214u), 0x0051CE9B);  // 0051CE95 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0051CE9B add esp, 0x04
    if (c.eax == 0) goto loc_0051D2EB;  // 0051CEA0 jz 0x0051D2EB
    Push(c, c.ebp);  // 0051CEA6 push ebp
    CallAt(c, 0x0011DB20, 0x0051CEAC);  // 0051CEA7 call 0x0011DB20
    c.edi = c.eax;  // 0051CEAC mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CEAE add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CEB3 jnz 0x0051CEBA
        c.edi = 0x922E94u;  // 0051CEB5 mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051CEBA push 0xF895A04C
    c.ecx = c.edi;  // 0051CEBF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CEC6);  // 0051CEC1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CEC8 jnz 0x0051CEDC
        c.eax = R32(0x922EB4u);  // 0051CECA mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051CECF push eax
        Push(c, 0xF895A04Cu);  // 0051CED0 push 0xF895A04C
        c.ecx = c.edi;  // 0051CED5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CEDC);  // 0051CED7 call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0xE2AAA9BEu;
    Push(c, c.ebp);  // 0051CEE2 push ebp
    if (ua != ub) goto loc_0051D106;  // 0051CEE3 jnz 0x0051D106
    CallAt(c, R32(0x922214u), 0x0051CEEF);  // 0051CEE9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0051CEEF add esp, 0x04
    if (c.eax == 0) goto loc_0051CE58;  // 0051CEF4 jz 0x0051CE58
    c.ebx = c.ebx;  // 0051CEFA lea ebx, [ebx]
loc_0051CF00:
    Push(c, c.ebp);  // 0051CF00 push ebp
    CallAt(c, 0x0011DB20, 0x0051CF06);  // 0051CF01 call 0x0011DB20
    c.edi = c.eax;  // 0051CF06 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CF08 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CF0D jnz 0x0051CF14
        c.edi = 0x922E94u;  // 0051CF0F mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051CF14 push 0xF895A04C
    c.ecx = c.edi;  // 0051CF19 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CF20);  // 0051CF1B call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CF22 jnz 0x0051CF36
        c.eax = R32(0x922EB4u);  // 0051CF24 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051CF29 push eax
        Push(c, 0xF895A04Cu);  // 0051CF2A push 0xF895A04C
        c.ecx = c.edi;  // 0051CF2F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CF36);  // 0051CF31 call 0x0011EA10
    }
    if (R32(c.eax) != 0xE2AAA9BEu) goto loc_0051CE58;  // 0051CF3C jnz 0x0051CE58
    Push(c, c.esi);  // 0051CF42 push esi
    CallAt(c, 0x0011DB20, 0x0051CF48);  // 0051CF43 call 0x0011DB20
    c.edi = c.eax;  // 0051CF48 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CF4A add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CF4F jnz 0x0051CF56
        c.edi = 0x922E94u;  // 0051CF51 mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051CF56 push 0x65A4B507
    c.ecx = c.edi;  // 0051CF5B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CF62);  // 0051CF5D call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CF64 jnz 0x0051CF78
        c.eax = R32(0x922EB4u);  // 0051CF66 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051CF6B push eax
        Push(c, 0x65A4B507u);  // 0051CF6C push 0x65A4B507
        c.ecx = c.edi;  // 0051CF71 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CF78);  // 0051CF73 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0051CF78 mov edx, [eax]
    Push(c, c.esi);  // 0051CF7A push esi
    W32(c.esp + 0x1Cu, c.edx);  // 0051CF7B mov [esp+0x1C], edx
    CallAt(c, 0x0011DB20, 0x0051CF84);  // 0051CF7F call 0x0011DB20
    c.edi = c.eax;  // 0051CF84 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CF86 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CF8B jnz 0x0051CF92
        c.edi = 0x922E94u;  // 0051CF8D mov edi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 0051CF92 push 0x801B0287
    c.ecx = c.edi;  // 0051CF97 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CF9E);  // 0051CF99 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CFA0 jnz 0x0051CFBC
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0051CFA2 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 0051CFA7 mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 0051CFAB mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 0051CFAF push ecx
        Push(c, 0x801B0287u);  // 0051CFB0 push 0x801B0287
        c.ecx = c.edi;  // 0051CFB5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CFBC);  // 0051CFB7 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != (c.ebx & 0xFF)) goto loc_0051D0E6;  // 0051CFBE jnz 0x0051D0E6
    Push(c, c.esi);  // 0051CFC4 push esi
    CallAt(c, 0x0011DB20, 0x0051CFCA);  // 0051CFC5 call 0x0011DB20
    c.edi = c.eax;  // 0051CFCA mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CFCC add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CFD1 jnz 0x0051CFD8
        c.edi = 0x922E94u;  // 0051CFD3 mov edi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 0051CFD8 push 0xC5DC77E2
    c.ecx = c.edi;  // 0051CFDD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CFE4);  // 0051CFDF call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CFE6 jnz 0x0051D003
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0051CFE8 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x24u, uint8_t((c.edx & 0xFF)));  // 0051CFEE mov byte ptr [esp+0x24], dl
        c.eax = R32(c.esp + 0x24u);  // 0051CFF2 mov eax, [esp+0x24]
        Push(c, c.eax);  // 0051CFF6 push eax
        Push(c, 0xC5DC77E2u);  // 0051CFF7 push 0xC5DC77E2
        c.ecx = c.edi;  // 0051CFFC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D003);  // 0051CFFE call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != (c.ebx & 0xFF)) goto loc_0051D0E6;  // 0051D005 jnz 0x0051D0E6
    c.ecx = c.esp + 0x18u;  // 0051D00B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051D00F push ecx
    c.ecx = R32(0x921DBCu);  // 0051D010 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x19Cu;  // 0051D016 add ecx, 0x19C
    W32(c.esp + 0x18u, 0x555537BDu);  // 0051D01C mov dword ptr [esp+0x18], 0x555537BD
    CallAt(c, 0x004641E0, 0x0051D029);  // 0051D024 call 0x004641E0
    c.edi = c.eax;  // 0051D029 mov edi, eax
    c.edx = c.esp + 0x14u;  // 0051D02B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051D02F push edx
    c.eax = c.esp + 0x20u;  // 0051D030 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0051D034 push eax
    c.ecx = c.edi;  // 0051D035 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0051D03C);  // 0051D037 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0051D03C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0051D03F mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 0051D045 jnz 0x0051D06A
        c.ecx = c.esp + 0x28u;  // 0051D047 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0051D04B push ecx
        c.edx = c.esp + 0x6Cu;  // 0051D04C lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0051D050 push edx
        c.ecx = c.edi;  // 0051D051 mov ecx, edi
        W32(c.esp + 0x30u, 0x555537BDu);  // 0051D053 mov dword ptr [esp+0x30], 0x555537BD
        W32(c.esp + 0x34u, c.ebx);  // 0051D05B mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x0051D064);  // 0051D05F call 0x004608A0
        c.eax = R32(c.eax);  // 0051D064 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 0051D066 mov [esp+0x1C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0051D06A mov edi, [eax+0x0C]
    c.eax = c.esp + 0x90u;  // 0051D06D lea eax, [esp+0x90]
    Push(c, c.esi);  // 0051D074 push esi
    Push(c, c.eax);  // 0051D075 push eax
    CallAt(c, R32(0x922BA0u), 0x0051D07C);  // 0051D076 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0051D07C mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0051D07E mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051D082 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0051D085 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0051D089 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x80u;  // 0051D08C lea ecx, [esp+0x80]
    Push(c, c.esi);  // 0051D093 push esi
    Push(c, c.ecx);  // 0051D094 push ecx
    W32(c.esp + 0x50u, c.eax);  // 0051D095 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x0051D09F);  // 0051D099 call [0x00922B20]
    c.edx = R32(c.eax);  // 0051D09F mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0051D0A1 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051D0A5 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0051D0A8 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051D0AC mov edx, [eax+0x08]
    Push(c, c.edi);  // 0051D0AF push edi
    c.eax = c.esp + 0x4Cu;  // 0051D0B0 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0051D0B4 push eax
    c.ecx = c.esp + 0x5Cu;  // 0051D0B5 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0051D0B9 push ecx
    Push(c, 0x54E3B2B6u);  // 0051D0BA push 0x54E3B2B6
    Push(c, c.esi);  // 0051D0BF push esi
    W32(c.esp + 0x70u, c.edx);  // 0051D0C0 mov [esp+0x70], edx
    CallAt(c, R32(0x9224C0u), 0x0051D0CA);  // 0051D0C4 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051D0CA add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0051D0CD mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0051D0D2 push eax
    Push(c, c.ecx);  // 0051D0D3 push ecx
    c.eax = c.esp;  // 0051D0D4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0051D0D6 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0051D0DA mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051D0E1);  // 0051D0DC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051D0E1 add esp, 0x08
    goto loc_0051D0EF;  // 0051D0E4 jmp 0x0051D0EF
loc_0051D0E6:
    Push(c, c.ebx);  // 0051D0E6 push ebx
    CallAt(c, 0x0011E4F0, 0x0051D0EC);  // 0051D0E7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0051D0EC add esp, 0x04
loc_0051D0EF:
    Push(c, c.ebp);  // 0051D0EF push ebp
    CallAt(c, R32(0x922214u), 0x0051D0F6);  // 0051D0F0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0051D0F6 add esp, 0x04
    if (c.eax != 0) goto loc_0051CF00;  // 0051D0FB jnz 0x0051CF00
    goto loc_0051CE58;  // 0051D101 jmp 0x0051CE58
loc_0051D106:
    CallAt(c, 0x0011DB20, 0x0051D10B);  // 0051D106 call 0x0011DB20
    c.edi = c.eax;  // 0051D10B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051D10D add esp, 0x04
    if (c.edi == c.ebx) {  // 0051D112 jnz 0x0051D119
        c.edi = 0x922E94u;  // 0051D114 mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051D119 push 0xF895A04C
    c.ecx = c.edi;  // 0051D11E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051D125);  // 0051D120 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051D127 jnz 0x0051D13B
        c.eax = R32(0x922EB4u);  // 0051D129 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051D12E push eax
        Push(c, 0xF895A04Cu);  // 0051D12F push 0xF895A04C
        c.ecx = c.edi;  // 0051D134 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D13B);  // 0051D136 call 0x0011EA10
    }
    if (R32(c.eax) == 0x385D90u) goto loc_0051CE58;  // 0051D141 jz 0x0051CE58
    Push(c, c.ebp);  // 0051D147 push ebp
    CallAt(c, 0x0011DB20, 0x0051D14D);  // 0051D148 call 0x0011DB20
    c.edi = c.eax;  // 0051D14D mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051D14F add esp, 0x04
    if (c.edi == c.ebx) {  // 0051D154 jnz 0x0051D15B
        c.edi = 0x922E94u;  // 0051D156 mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051D15B push 0xF895A04C
    c.ecx = c.edi;  // 0051D160 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051D167);  // 0051D162 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051D169 jnz 0x0051D17D
        c.eax = R32(0x922EB4u);  // 0051D16B mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051D170 push eax
        Push(c, 0xF895A04Cu);  // 0051D171 push 0xF895A04C
        c.ecx = c.edi;  // 0051D176 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D17D);  // 0051D178 call 0x0011EA10
    }
    if (R32(c.eax) != 0x351DE5u) goto loc_0051D2DC;  // 0051D183 jnz 0x0051D2DC
    Push(c, c.ebp);  // 0051D189 push ebp
    CallAt(c, R32(0x922214u), 0x0051D190);  // 0051D18A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0051D190 add esp, 0x04
    if (c.eax == 0) goto loc_0051D2CA;  // 0051D195 jz 0x0051D2CA
    goto loc_0051D1A0;  // 0051D19B jmp 0x0051D1A0
loc_0051D1A0:
    Push(c, c.ebp);  // 0051D1A0 push ebp
    CallAt(c, 0x0011DB20, 0x0051D1A6);  // 0051D1A1 call 0x0011DB20
    c.edi = c.eax;  // 0051D1A6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051D1A8 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051D1AD jnz 0x0051D1B4
        c.edi = 0x922E94u;  // 0051D1AF mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051D1B4 push 0xF895A04C
    c.ecx = c.edi;  // 0051D1B9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051D1C0);  // 0051D1BB call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051D1C2 jnz 0x0051D1D6
        c.eax = R32(0x922EB4u);  // 0051D1C4 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051D1C9 push eax
        Push(c, 0xF895A04Cu);  // 0051D1CA push 0xF895A04C
        c.ecx = c.edi;  // 0051D1CF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D1D6);  // 0051D1D1 call 0x0011EA10
    }
    if (R32(c.eax) != 0x351DE5u) goto loc_0051D2CA;  // 0051D1DC jnz 0x0051D2CA
    c.ecx = R32(0x921DBCu);  // 0051D1E2 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051D1E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051D1EC push edx
    c.ecx = c.ecx + 0x19Cu;  // 0051D1ED add ecx, 0x19C
    W32(c.esp + 0x18u, 0x351DE5u);  // 0051D1F3 mov dword ptr [esp+0x18], 0x351DE5
    CallAt(c, 0x004641E0, 0x0051D200);  // 0051D1FB call 0x004641E0
    c.edi = c.eax;  // 0051D200 mov edi, eax
    c.eax = c.esp + 0x14u;  // 0051D202 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051D206 push eax
    c.ecx = c.esp + 0x14u;  // 0051D207 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051D20B push ecx
    c.ecx = c.edi;  // 0051D20C mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0051D213);  // 0051D20E call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0051D213 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0051D216 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0051D21C jnz 0x0051D241
        c.edx = c.esp + 0x30u;  // 0051D21E lea edx, [esp+0x30]
        Push(c, c.edx);  // 0051D222 push edx
        c.eax = c.esp + 0x74u;  // 0051D223 lea eax, [esp+0x74]
        Push(c, c.eax);  // 0051D227 push eax
        c.ecx = c.edi;  // 0051D228 mov ecx, edi
        W32(c.esp + 0x38u, 0x351DE5u);  // 0051D22A mov dword ptr [esp+0x38], 0x351DE5
        W32(c.esp + 0x3Cu, c.ebx);  // 0051D232 mov [esp+0x3C], ebx
        CallAt(c, 0x004608A0, 0x0051D23B);  // 0051D236 call 0x004608A0
        c.eax = R32(c.eax);  // 0051D23B mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0051D23D mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0051D241 mov edi, [eax+0x0C]
    c.ecx = c.esp + 0x84u;  // 0051D244 lea ecx, [esp+0x84]
    Push(c, c.esi);  // 0051D24B push esi
    Push(c, c.ecx);  // 0051D24C push ecx
    CallAt(c, R32(0x922BA0u), 0x0051D253);  // 0051D24D call [0x00922BA0]
    c.edx = R32(c.eax);  // 0051D253 mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 0051D255 mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051D259 mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 0051D25C mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051D260 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA4u;  // 0051D263 lea eax, [esp+0xA4]
    Push(c, c.esi);  // 0051D26A push esi
    Push(c, c.eax);  // 0051D26B push eax
    W32(c.esp + 0x74u, c.edx);  // 0051D26C mov [esp+0x74], edx
    CallAt(c, R32(0x922B20u), 0x0051D276);  // 0051D270 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0051D276 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0051D278 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051D27C mov edx, [eax+0x04]
    Push(c, c.edi);  // 0051D27F push edi
    W32(c.esp + 0x68u, c.edx);  // 0051D280 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 0051D284 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 0051D287 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0051D28B push ecx
    c.edx = c.esp + 0x68u;  // 0051D28C lea edx, [esp+0x68]
    Push(c, c.edx);  // 0051D290 push edx
    Push(c, 0x54E3B2B6u);  // 0051D291 push 0x54E3B2B6
    Push(c, c.esi);  // 0051D296 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 0051D297 mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x0051D2A1);  // 0051D29B call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051D2A1 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0051D2A4 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0051D2A9 push eax
    Push(c, c.ecx);  // 0051D2AA push ecx
    c.eax = c.esp;  // 0051D2AB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0051D2AD mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0051D2B1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051D2B8);  // 0051D2B3 call 0x0011E570
    Push(c, c.ebp);  // 0051D2B8 push ebp
    CallAt(c, R32(0x922214u), 0x0051D2BF);  // 0051D2B9 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0051D2BF add esp, 0x0C
    if (c.eax != 0) goto loc_0051D1A0;  // 0051D2C4 jnz 0x0051D1A0
loc_0051D2CA:
    Push(c, 0x801C94u);  // 0051D2CA push 0x801C94
    CallAt(c, 0x0052CD50, 0x0051D2D4);  // 0051D2CF call 0x0052CD50
    c.esp = c.esp + 0x4u;  // 0051D2D4 add esp, 0x04
    goto loc_0051CE58;  // 0051D2D7 jmp 0x0051CE58
loc_0051D2DC:
    Push(c, 0x5u);  // 0051D2DC push 0x05
    CallAt(c, 0x0011E540, 0x0051D2E3);  // 0051D2DE call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0051D2E3 add esp, 0x04
    goto loc_0051CE58;  // 0051D2E6 jmp 0x0051CE58
loc_0051D2EB:
    c.ecx = c.esp + 0xC0u;  // 0051D2EB lea ecx, [esp+0xC0]
    W32(c.esp + 0xB0u, 0xFFFFFFFFu);  // 0051D2F2 mov dword ptr [esp+0xB0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051D302);  // 0051D2FD call 0x0011D640
    c.ecx = R32(c.esp + 0xA8u);  // 0051D302 mov ecx, [esp+0xA8]
    c.edi = Pop(c);  // 0051D309 pop edi
    c.esi = Pop(c);  // 0051D30A pop esi
    c.ebp = Pop(c);  // 0051D30B pop ebp
    W32(c.fs_base, c.ecx);  // 0051D30C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051D313 pop ebx
    c.esp = c.esp + 0xA4u;  // 0051D314 add esp, 0xA4
    return Ret(c);  // 0051D31A ret
}

// BroLvl_kasserine_pass_Event3ManTheGun (0051DE00): calls Scr_WaitTill, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_E02L01_HAW_ManThatGun"), the script interface's ScrSentient_SetFloat_18 (2 times), the script interface's Scr_QueueNotify (2 times), ScrField_hasweapon, BroScr_PutGunInHand, the script interface's GScr_GetNode ("targetname", "event3_co_spot", "tag_driver"), Scr_StartThread_ent_str_f_f_KASSPASS_52CA40, the script interface's GScr_GetNode ("targetname", "event3_denley_spot", "tag_passenger"), Scr_StartThread_ent_str_f_f_KASSPASS_52CA40, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("activate destroy tanks objective"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_WaitTill, BroLvl_kasserine_pass_SaveJeepPosition, the script interface's GScr_SaveCheckpoint ("chk1"), the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_Kill, BroLvl_kasserine_pass_SetCharacterModels_Wait_4EE860 (notify hashes 0xFFFFFFFF, 0x3F800000, 0x54E3B2B6, 0x6A048F53, 0x3D4E1EED, 0x41200000, 0xD3832135, 0x454F0F18); threads of BroLvl_kasserine_pass_JeepJumpOff, BroScr_LetterboxFadeOn, BroScr_TurretStutterCall; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event3ManTheGun(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0051DE00 push 0xFFFFFFFF
    Push(c, 0x348722u);  // 0051DE02 push 0x348722
    c.eax = R32(c.fs_base);  // 0051DE07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051DE0D push eax
    W32(c.fs_base, c.esp);  // 0051DE0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0051DE15 sub esp, 0x14
    Push(c, c.ebx);  // 0051DE18 push ebx
    Push(c, c.ebp);  // 0051DE19 push ebp
    Push(c, c.esi);  // 0051DE1A push esi
    c.esi = R32(c.esp + 0x30u);  // 0051DE1B mov esi, [esp+0x30]
    Push(c, c.edi);  // 0051DE1F push edi
    c.eax = 0x485DE552u;  // 0051DE20 mov eax, 0x485DE552
    Push(c, c.eax);  // 0051DE25 push eax
    Push(c, c.ecx);  // 0051DE26 push ecx
    c.eax = c.esp;  // 0051DE27 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0051DE29 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0051DE2D mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051DE34);  // 0051DE2F call 0x0011E570
    c.ecx = R32(0x8C8774u);  // 0051DE34 mov ecx, [0x008C8774]
    c.edx = R32(0x8C8780u);  // 0051DE3A mov edx, [0x008C8780]
    c.eax = R32(0x921DBCu);  // 0051DE40 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x898u);  // 0051DE45 mov eax, [eax+0x898]
    c.ebx = 0x1u;  // 0051DE4B mov ebx, 0x01
    Push(c, c.ebx);  // 0051DE50 push ebx
    Push(c, 0x3F800000u);  // 0051DE51 push 0x3F800000
    c.ebp = 0u;  // 0051DE56 xor ebp, ebp
    Push(c, c.ebp);  // 0051DE58 push ebp
    Push(c, c.ebp);  // 0051DE59 push ebp
    Push(c, c.ecx);  // 0051DE5A push ecx
    Push(c, c.edx);  // 0051DE5B push edx
    Push(c, 0x54E3B2B6u);  // 0051DE5C push 0x54E3B2B6
    Push(c, c.eax);  // 0051DE61 push eax
    CallAt(c, R32(0x9225E4u), 0x0051DE68);  // 0051DE62 call [0x009225E4]
    Push(c, c.ebp);  // 0051DE68 push ebp
    CallAt(c, 0x0011E4F0, 0x0051DE6E);  // 0051DE69 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0051DE6E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x2Cu;  // 0051DE73 add esp, 0x2C
    if (c.eax != c.ebp) {  // 0051DE78 jz 0x0051DE7F
        c.eax = c.eax + 0x4u;  // 0051DE7A add eax, 0x04
        goto loc_0051DE81;  // 0051DE7D jmp 0x0051DE81
    }
    c.eax = 0u;  // 0051DE7F xor eax, eax
loc_0051DE81:
    c.edi = R32(c.eax);  // 0051DE81 mov edi, [eax]
    Push(c, 0x10u);  // 0051DE83 push 0x10
    CallAt(c, R32(0x922928u), 0x0051DE8B);  // 0051DE85 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051DE8B add esp, 0x04
    if (c.eax != c.ebp) {  // 0051DE90 jz 0x0051DEAB
        W32(c.eax, 0x7F4A1Cu);  // 0051DE92 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4EF280u);  // 0051DE98 mov dword ptr [eax+0x04], 0x4EF280
        W32(c.eax + 0x8u, c.edi);  // 0051DE9F mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2000u);  // 0051DEA2 mov dword ptr [eax+0x0C], 0x2000
        goto loc_0051DEAD;  // 0051DEA9 jmp 0x0051DEAD
    }
    c.eax = 0u;  // 0051DEAB xor eax, eax
loc_0051DEAD:
    Push(c, c.ebp);  // 0051DEAD push ebp
    Push(c, c.eax);  // 0051DEAE push eax
    Push(c, c.edi);  // 0051DEAF push edi
    Push(c, c.ebp);  // 0051DEB0 push ebp
    Push(c, c.ebp);  // 0051DEB1 push ebp
    Push(c, c.ebp);  // 0051DEB2 push ebp
    CallAt(c, R32(0x92216Cu), 0x0051DEB9);  // 0051DEB3 call [0x0092216C]
    Push(c, 0x6A048F53u);  // 0051DEB9 push 0x6A048F53
    Push(c, c.esi);  // 0051DEBE push esi
    CallAt(c, R32(0x9221A4u), 0x0051DEC5);  // 0051DEBF call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 0051DEC5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 0051DECA add esp, 0x20
    if (c.eax != c.ebp) {  // 0051DECF jz 0x0051DED6
        c.eax = c.eax + 0x4u;  // 0051DED1 add eax, 0x04
        goto loc_0051DED8;  // 0051DED4 jmp 0x0051DED8
    }
    c.eax = 0u;  // 0051DED6 xor eax, eax
loc_0051DED8:
    c.eax = R32(c.eax);  // 0051DED8 mov eax, [eax]
    Push(c, 0x3D4E1EEDu);  // 0051DEDA push 0x3D4E1EED
    Push(c, c.eax);  // 0051DEDF push eax
    CallAt(c, R32(0x9221A4u), 0x0051DEE6);  // 0051DEE0 call [0x009221A4]
    Push(c, 0xCu);  // 0051DEE6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051DEEE);  // 0051DEE8 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0051DEEE add esp, 0x0C
    if (c.eax != c.ebp) {  // 0051DEF3 jz 0x0051DF07
        W32(c.eax, 0x7F5BA0u);  // 0051DEF5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F5170u);  // 0051DEFB mov dword ptr [eax+0x04], 0x4F5170
        W32(c.eax + 0x8u, c.esi);  // 0051DF02 mov [eax+0x08], esi
        goto loc_0051DF09;  // 0051DF05 jmp 0x0051DF09
    }
    c.eax = 0u;  // 0051DF07 xor eax, eax
loc_0051DF09:
    Push(c, c.ebp);  // 0051DF09 push ebp
    Push(c, c.eax);  // 0051DF0A push eax
    Push(c, c.esi);  // 0051DF0B push esi
    Push(c, c.ebp);  // 0051DF0C push ebp
    Push(c, c.ebp);  // 0051DF0D push ebp
    Push(c, c.ebp);  // 0051DF0E push ebp
    CallAt(c, R32(0x92216Cu), 0x0051DF15);  // 0051DF0F call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0051DF15 add esp, 0x14
    W32(c.esp + 0x20u, c.esp);  // 0051DF18 mov [esp+0x20], esp
    c.eax = c.esp;  // 0051DF1C mov eax, esp
    Push(c, c.ecx);  // 0051DF1E push ecx
    c.ecx = c.esp;  // 0051DF1F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0051DF21 mov [esp+0x24], esp
    Push(c, 0x801D0Cu);  // 0051DF25 push 0x801D0C
    W8(c.eax, uint8_t(0x0u));  // 0051DF2A mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0051DF32);  // 0051DF2D call 0x0011EB50
    Push(c, c.ecx);  // 0051DF32 push ecx
    c.ecx = R32(0x921DBCu);  // 0051DF33 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 0051DF39 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0051DF3F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0051DF41 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0051DF45 mov [eax], edx
    CallAt(c, 0x004F4900, 0x0051DF4C);  // 0051DF47 call 0x004F4900
    c.eax = R32(0x921DBCu);  // 0051DF4C mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 0051DF51 mov ecx, [eax+0x974]
    Push(c, 0x41200000u);  // 0051DF57 push 0x41200000
    Push(c, c.ecx);  // 0051DF5C push ecx
    CallAt(c, R32(0x922DF4u), 0x0051DF63);  // 0051DF5D call [0x00922DF4]
    c.edx = R32(0x921DBCu);  // 0051DF63 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 0051DF69 mov eax, [edx+0x880]
    Push(c, 0x41200000u);  // 0051DF6F push 0x41200000
    Push(c, c.eax);  // 0051DF74 push eax
    CallAt(c, R32(0x922DF4u), 0x0051DF7B);  // 0051DF75 call [0x00922DF4]
    c.ecx = R32(0x921DBCu);  // 0051DF7B mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x880u);  // 0051DF81 mov eax, [ecx+0x880]
    Push(c, 0xD3832135u);  // 0051DF87 push 0xD3832135
    Push(c, c.eax);  // 0051DF8C push eax
    CallAt(c, R32(0x9221A4u), 0x0051DF93);  // 0051DF8D call [0x009221A4]
    c.edx = R32(0x921DBCu);  // 0051DF93 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 0051DF99 mov eax, [edx+0x974]
    Push(c, 0xD3832135u);  // 0051DF9F push 0xD3832135
    Push(c, c.eax);  // 0051DFA4 push eax
    CallAt(c, R32(0x9221A4u), 0x0051DFAB);  // 0051DFA5 call [0x009221A4]
    c.ecx = R32(0x921DBCu);  // 0051DFAB mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 0051DFB1 mov edx, [ecx+0x880]
    c.esp = c.esp + 0x28u;  // 0051DFB7 add esp, 0x28
    c.eax = c.esp;  // 0051DFBA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0051DFBC mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0051DFC0 mov [eax], edx
    CallAt(c, 0x001951F0, 0x0051DFC7);  // 0051DFC2 call 0x001951F0
    W32(c.eax, c.ebx);  // 0051DFC7 mov [eax], ebx
    c.esp = c.esp + 0x4u;  // 0051DFC9 add esp, 0x04
    c.eax = 0x7151174u;  // 0051DFCC mov eax, 0x7151174
    Push(c, c.eax);  // 0051DFD1 push eax
    Push(c, c.ecx);  // 0051DFD2 push ecx
    c.ecx = R32(0x921DBCu);  // 0051DFD3 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 0051DFD9 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0051DFDF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0051DFE1 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0051DFE5 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x0051DFEC);  // 0051DFE7 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 0051DFEC add esp, 0x08
    Push(c, 0x82DDA8u);  // 0051DFEF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0051DFF4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0051DFFD);  // 0051DFF8 call 0x0011EB50
    Push(c, 0x8017C0u);  // 0051DFFD push 0x8017C0
    c.ecx = c.esp + 0x18u;  // 0051E002 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebp);  // 0051E006 mov [esp+0x30], ebp
    CallAt(c, 0x0011EB50, 0x0051E00F);  // 0051E00A call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0051E00F push 0x7F5C28
    c.ecx = c.esp + 0x20u;  // 0051E014 lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0051E018 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011EB50, 0x0051E021);  // 0051E01C call 0x0011EB50
    c.esi = c.eax;  // 0051E021 mov esi, eax
    Push(c, c.ebp);  // 0051E023 push ebp
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0051E024 mov byte ptr [esp+0x30], 0x02
    Push(c, c.ebp);  // 0051E029 push ebp
    c.eax = c.esp + 0x20u;  // 0051E02A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0051E02E push eax
    c.ecx = c.esp + 0x20u;  // 0051E02F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0051E033 push ecx
    CallAt(c, R32(0x9221CCu), 0x0051E03A);  // 0051E034 call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0051E03A or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0051E03D add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 0051E042 mov [esp+0x10], eax
    if (ua == ub) {  // 0051E046 jnz 0x0051E04C
        W32(c.esp + 0x10u, c.ebp);  // 0051E048 mov [esp+0x10], ebp
    }
    c.edx = c.esp + 0x10u;  // 0051E04C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0051E050 push edx
    Push(c, c.esi);  // 0051E051 push esi
    c.eax = c.esp + 0x3Cu;  // 0051E052 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0051E056 push eax
    Push(c, c.ecx);  // 0051E057 push ecx
    c.ecx = R32(0x921DBCu);  // 0051E058 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 0051E05E mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0051E064 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0051E066 mov [esp+0x30], esp
    Push(c, 0x51CB00u);  // 0051E06A push 0x51CB00
    Push(c, c.ebp);  // 0051E06F push ebp
    Push(c, c.ebp);  // 0051E070 push ebp
    Push(c, c.ebp);  // 0051E071 push ebp
    Push(c, c.ebp);  // 0051E072 push ebp
    W32(c.eax, c.edx);  // 0051E073 mov [eax], edx
    CallAt(c, 0x0052CA40, 0x0051E07A);  // 0051E075 call 0x0052CA40
    c.esp = c.esp + 0x24u;  // 0051E07A add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0051E07D lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0051E081 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0051E08A);  // 0051E085 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0051E08A lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0051E08E mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0051E098);  // 0051E093 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0051E098 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.edi);  // 0051E09C mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0051E0A5);  // 0051E0A0 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0051E0A5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0051E0AA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051E0B3);  // 0051E0AE call 0x0011EB50
    Push(c, 0x801CF8u);  // 0051E0B3 push 0x801CF8
    c.ecx = c.esp + 0x18u;  // 0051E0B8 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x3u);  // 0051E0BC mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x0011EB50, 0x0051E0C9);  // 0051E0C4 call 0x0011EB50
    SetLow8(c.ebx, 0x4u);  // 0051E0C9 mov bl, 0x04
    Push(c, 0x7F5C18u);  // 0051E0CB push 0x7F5C18
    c.ecx = c.esp + 0x20u;  // 0051E0D0 lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0051E0D4 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011EB50, 0x0051E0DD);  // 0051E0D8 call 0x0011EB50
    c.esi = c.eax;  // 0051E0DD mov esi, eax
    Push(c, c.ebp);  // 0051E0DF push ebp
    Push(c, c.ebp);  // 0051E0E0 push ebp
    c.eax = c.esp + 0x18u;  // 0051E0E1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051E0E5 push eax
    c.ecx = c.esp + 0x20u;  // 0051E0E6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0051E0EA push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0051E0EB mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0051E0F6);  // 0051E0F0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0051E0F6 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0051E0FB mov [esp+0x18], eax
    if (ua == ub) {  // 0051E0FF jnz 0x0051E105
        W32(c.esp + 0x18u, c.ebp);  // 0051E101 mov [esp+0x18], ebp
    }
    c.edx = c.esp + 0x18u;  // 0051E105 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051E109 push edx
    Push(c, c.esi);  // 0051E10A push esi
    c.eax = c.esp + 0x3Cu;  // 0051E10B lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0051E10F push eax
    Push(c, c.ecx);  // 0051E110 push ecx
    c.ecx = R32(0x921DBCu);  // 0051E111 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0051E117 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 0051E11D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0051E11F mov [esp+0x30], esp
    Push(c, 0x51CB00u);  // 0051E123 push 0x51CB00
    Push(c, c.ebp);  // 0051E128 push ebp
    Push(c, c.ebp);  // 0051E129 push ebp
    Push(c, c.ebp);  // 0051E12A push ebp
    Push(c, c.ebp);  // 0051E12B push ebp
    W32(c.eax, c.edx);  // 0051E12C mov [eax], edx
    CallAt(c, 0x0052CA40, 0x0051E133);  // 0051E12E call 0x0052CA40
    c.esp = c.esp + 0x24u;  // 0051E133 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0051E136 lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0051E13A mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0051E143);  // 0051E13E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0051E143 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0051E147 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D640, 0x0051E151);  // 0051E14C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0051E151 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 0051E155 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0051E15E);  // 0051E159 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0051E15E mov eax, [0x00921DBC]
    if (c.eax != c.ebp) {  // 0051E165 jz 0x0051E16C
        c.eax = c.eax + 0x4u;  // 0051E167 add eax, 0x04
        goto loc_0051E16E;  // 0051E16A jmp 0x0051E16E
    }
    c.eax = 0u;  // 0051E16C xor eax, eax
loc_0051E16E:
    c.esi = R32(c.eax);  // 0051E16E mov esi, [eax]
    Push(c, 0xCu);  // 0051E170 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051E178);  // 0051E172 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051E178 add esp, 0x04
    if (c.eax != c.ebp) {  // 0051E17D jz 0x0051E191
        W32(c.eax, 0x7F5BA0u);  // 0051E17F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB220u);  // 0051E185 mov dword ptr [eax+0x04], 0x4EB220
        W32(c.eax + 0x8u, c.esi);  // 0051E18C mov [eax+0x08], esi
        goto loc_0051E193;  // 0051E18F jmp 0x0051E193
    }
    c.eax = 0u;  // 0051E191 xor eax, eax
loc_0051E193:
    Push(c, c.ebp);  // 0051E193 push ebp
    Push(c, c.eax);  // 0051E194 push eax
    Push(c, c.esi);  // 0051E195 push esi
    Push(c, c.ebp);  // 0051E196 push ebp
    Push(c, c.ebp);  // 0051E197 push ebp
    Push(c, c.ebp);  // 0051E198 push ebp
    CallAt(c, R32(0x92216Cu), 0x0051E19F);  // 0051E199 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0051E19F mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0051E1A4 add esp, 0x18
    if (c.eax != c.ebp) {  // 0051E1A9 jz 0x0051E1B0
        c.eax = c.eax + 0x4u;  // 0051E1AB add eax, 0x04
        goto loc_0051E1B2;  // 0051E1AE jmp 0x0051E1B2
    }
    c.eax = 0u;  // 0051E1B0 xor eax, eax
loc_0051E1B2:
    LoadSS(c, 0, R32(0x83EB20u));  // 0051E1B2 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 0051E1BA mov esi, [eax]
    Push(c, 0x14u);  // 0051E1BC push 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0051E1BE movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x0051E1CA);  // 0051E1C4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051E1CA add esp, 0x04
    if (c.eax != c.ebp) {  // 0051E1CF jz 0x0051E1EE
        c.ecx = R32(c.esp + 0x1Cu);  // 0051E1D1 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4BE4u);  // 0051E1D5 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0051E1DB mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0051E1E2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0051E1E5 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0051E1E8 mov byte ptr [eax+0x10], 0x00
        goto loc_0051E1F0;  // 0051E1EC jmp 0x0051E1F0
    }
    c.eax = 0u;  // 0051E1EE xor eax, eax
loc_0051E1F0:
    Push(c, c.ebp);  // 0051E1F0 push ebp
    Push(c, c.eax);  // 0051E1F1 push eax
    Push(c, c.esi);  // 0051E1F2 push esi
    Push(c, c.ebp);  // 0051E1F3 push ebp
    Push(c, c.ebp);  // 0051E1F4 push ebp
    Push(c, c.ebp);  // 0051E1F5 push ebp
    CallAt(c, R32(0x92216Cu), 0x0051E1FC);  // 0051E1F6 call [0x0092216C]
    c.esi = R32(0x921DBCu);  // 0051E1FC mov esi, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0051E202 add esp, 0x18
    if (c.esi != c.ebp) {  // 0051E207 jz 0x0051E20E
        c.esi = c.esi + 0x4u;  // 0051E209 add esi, 0x04
        goto loc_0051E210;  // 0051E20C jmp 0x0051E210
    }
    c.esi = 0u;  // 0051E20E xor esi, esi
loc_0051E210:
    c.edx = c.esp + 0x20u;  // 0051E210 lea edx, [esp+0x20]
    Push(c, 0x7FF8CCu);  // 0051E214 push 0x7FF8CC
    Push(c, c.edx);  // 0051E219 push edx
    CallAt(c, 0x0011D890, 0x0051E21F);  // 0051E21A call 0x0011D890
    c.eax = R32(c.eax);  // 0051E21F mov eax, [eax]
    c.ecx = R32(c.esi);  // 0051E221 mov ecx, [esi]
    Push(c, c.eax);  // 0051E223 push eax
    Push(c, c.ecx);  // 0051E224 push ecx
    CallAt(c, R32(0x9221A4u), 0x0051E22B);  // 0051E225 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 0051E22B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 0051E230 add esp, 0x10
    if (c.eax != c.ebp) {  // 0051E235 jz 0x0051E23C
        c.eax = c.eax + 0x4u;  // 0051E237 add eax, 0x04
        goto loc_0051E23E;  // 0051E23A jmp 0x0051E23E
    }
    c.eax = 0u;  // 0051E23C xor eax, eax
loc_0051E23E:
    c.esi = R32(c.eax);  // 0051E23E mov esi, [eax]
    Push(c, 0xCu);  // 0051E240 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051E248);  // 0051E242 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051E248 add esp, 0x04
    if (c.eax != c.ebp) {  // 0051E24D jz 0x0051E261
        W32(c.eax, 0x7F5BA0u);  // 0051E24F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50CB90u);  // 0051E255 mov dword ptr [eax+0x04], 0x50CB90
        W32(c.eax + 0x8u, c.esi);  // 0051E25C mov [eax+0x08], esi
        goto loc_0051E263;  // 0051E25F jmp 0x0051E263
    }
    c.eax = 0u;  // 0051E261 xor eax, eax
loc_0051E263:
    Push(c, c.ebp);  // 0051E263 push ebp
    Push(c, c.eax);  // 0051E264 push eax
    Push(c, c.esi);  // 0051E265 push esi
    Push(c, c.ebp);  // 0051E266 push ebp
    Push(c, c.ebp);  // 0051E267 push ebp
    Push(c, c.ebp);  // 0051E268 push ebp
    CallAt(c, R32(0x92216Cu), 0x0051E26F);  // 0051E269 call [0x0092216C]
    Push(c, c.ebp);  // 0051E26F push ebp
    CallAt(c, 0x0011E4F0, 0x0051E275);  // 0051E270 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0051E275 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x890u);  // 0051E27A mov ecx, [eax+0x890]
    c.edx = 0u;  // 0051E280 xor edx, edx
    c.esp = c.esp + 0x1Cu;  // 0051E282 add esp, 0x1C
    c.esi = 0u;  // 0051E285 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0051E289 setnle dl
    c.ecx = c.edx;  // 0051E28C mov ecx, edx
    if (c.ecx == c.ebp) goto loc_0051E34D;  // 0051E290 jz 0x0051E34D
    LoadSS(c, 0, R32(0x83EAF4u));  // 0051E296 movss xmm0, dword ptr [0x0083EAF4]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0051E29E movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0051E2A4 movss xmm0, dword ptr [0x0083EB24]
    c.ebp = R32(c.esp + 0x34u);  // 0051E2AC mov ebp, [esp+0x34]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0051E2B0 movss [esp+0x1C], xmm0
    c.ebx = R32(c.esp + 0x1Cu);  // 0051E2B6 mov ebx, [esp+0x1C]
    c.ebx = c.ebx;  // 0051E2BA lea ebx, [ebx]
loc_0051E2C0:
    c.edi = c.eax + 0x888u;  // 0051E2C0 lea edi, [eax+0x888]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0051E2C9 jnb 0x0051E2D2
        c.eax = R32(c.edi);  // 0051E2CB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0051E2CD lea eax, [eax+esi*4]
        goto loc_0051E2E6;  // 0051E2D0 jmp 0x0051E2E6
    }
    c.eax = c.esi + 0x1u;  // 0051E2D2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0051E2D5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0051E2D8 push ecx
    Push(c, c.eax);  // 0051E2D9 push eax
    c.ecx = c.edi;  // 0051E2DA mov ecx, edi
    CallAt(c, 0x00015A90, 0x0051E2E1);  // 0051E2DC call 0x00015A90
    c.edx = R32(c.edi);  // 0051E2E1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0051E2E3 lea eax, [edx+esi*4]
loc_0051E2E6:
    c.edi = R32(c.eax);  // 0051E2E6 mov edi, [eax]
    Push(c, 0x14u);  // 0051E2E8 push 0x14
    CallAt(c, R32(0x922928u), 0x0051E2F0);  // 0051E2EA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051E2F0 add esp, 0x04
    if (c.eax != 0) {  // 0051E2F5 jz 0x0051E30F
        W32(c.eax, 0x7F4A64u);  // 0051E2F7 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x13F550u);  // 0051E2FD mov dword ptr [eax+0x04], 0x13F550
        W32(c.eax + 0x8u, c.edi);  // 0051E304 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0051E307 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebp);  // 0051E30A mov [eax+0x10], ebp
        goto loc_0051E311;  // 0051E30D jmp 0x0051E311
    }
    c.eax = 0u;  // 0051E30F xor eax, eax
loc_0051E311:
    Push(c, 0x0u);  // 0051E311 push 0x00
    Push(c, c.eax);  // 0051E313 push eax
    Push(c, c.edi);  // 0051E314 push edi
    Push(c, 0x0u);  // 0051E315 push 0x00
    Push(c, 0x0u);  // 0051E317 push 0x00
    Push(c, 0x0u);  // 0051E319 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051E321);  // 0051E31B call [0x0092216C]
    Push(c, 0x0u);  // 0051E321 push 0x00
    CallAt(c, 0x0011E4F0, 0x0051E328);  // 0051E323 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0051E328 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x890u);  // 0051E32D mov ecx, [eax+0x890]
    c.esp = c.esp + 0x1Cu;  // 0051E333 add esp, 0x1C
    c.edx = 0u;  // 0051E336 xor edx, edx
    c.esi = c.esi + 1u;  // 0051E338 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0051E33B setl dl
    c.ecx = c.edx;  // 0051E33E mov ecx, edx
    if (c.ecx != 0) goto loc_0051E2C0;  // 0051E342 jnz 0x0051E2C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0051E348 or edi, 0xFFFFFFFF
    c.ebp = 0u;  // 0051E34B xor ebp, ebp
loc_0051E34D:
    c.eax = R32(c.eax + 0x4u);  // 0051E34D mov eax, [eax+0x04]
    c.ecx = 0x88C7E941u;  // 0051E350 mov ecx, 0x88C7E941
    Push(c, c.ecx);  // 0051E355 push ecx
    Push(c, c.ecx);  // 0051E356 push ecx
    c.ecx = c.esp;  // 0051E357 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0051E359 mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 0051E35D mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0051E364);  // 0051E35F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051E364 add esp, 0x08
    CallAt(c, 0x004EEE60, 0x0051E36C);  // 0051E367 call 0x004EEE60
    Push(c, 0x801CF0u);  // 0051E36C push 0x801CF0
    c.ecx = c.esp + 0x38u;  // 0051E371 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0051E37A);  // 0051E375 call 0x0011EB50
    c.eax = R32(c.esp + 0x34u);  // 0051E37A mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, 0x6u);  // 0051E380 mov dword ptr [esp+0x2C], 0x06
    if (ua != ub) {  // 0051E388 jz 0x0051E38F
        c.eax = c.eax + 0x6u;  // 0051E38A add eax, 0x06
        goto loc_0051E391;  // 0051E38D jmp 0x0051E391
    }
    c.eax = 0u;  // 0051E38F xor eax, eax
loc_0051E391:
    Push(c, c.eax);  // 0051E391 push eax
    CallAt(c, R32(0x922320u), 0x0051E398);  // 0051E392 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0051E398 add esp, 0x04
    c.ecx = c.esp + 0x34u;  // 0051E39B lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.edi);  // 0051E39F mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0051E3A8);  // 0051E3A3 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0051E3A8 mov eax, [0x00921DBC]
    if (c.eax != c.ebp) {  // 0051E3AF jz 0x0051E3B6
        c.eax = c.eax + 0x4u;  // 0051E3B1 add eax, 0x04
        goto loc_0051E3B8;  // 0051E3B4 jmp 0x0051E3B8
    }
    c.eax = 0u;  // 0051E3B6 xor eax, eax
loc_0051E3B8:
    c.ecx = R32(c.eax);  // 0051E3B8 mov ecx, [eax]
    Push(c, 0x454F0F18u);  // 0051E3BA push 0x454F0F18
    Push(c, c.ecx);  // 0051E3BF push ecx
    CallAt(c, R32(0x9221A4u), 0x0051E3C6);  // 0051E3C0 call [0x009221A4]
    c.edx = R32(0x921DBCu);  // 0051E3C6 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 0051E3CC mov eax, [edx+0x898]
    Push(c, c.eax);  // 0051E3D2 push eax
    CallAt(c, R32(0x92289Cu), 0x0051E3D9);  // 0051E3D3 call [0x0092289C]
    c.esp = c.esp + 0xCu;  // 0051E3D9 add esp, 0x0C
    CallAt(c, 0x004EE860, 0x0051E3E1);  // 0051E3DC call 0x004EE860
    c.ecx = R32(c.esp + 0x24u);  // 0051E3E1 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0051E3E5 pop edi
    c.esi = Pop(c);  // 0051E3E6 pop esi
    c.ebp = Pop(c);  // 0051E3E7 pop ebp
    W32(c.fs_base, c.ecx);  // 0051E3E8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051E3EF pop ebx
    c.esp = c.esp + 0x20u;  // 0051E3F0 add esp, 0x20
    return Ret(c);  // 0051E3F3 ret
}

// BroLvl_kasspass_Start_pass_Event4SpawnEngineers_Etc (00520850): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasspass_LoadVehicleSets, the script interface's GScr_GetEntArray ("event8_skipto_playerstart"), BroLvl_kasserine_pass_Wait_4EBAF0, the script interface's GScr_GetNode ("targetname", "molloy1947"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, DynArray_Resize, the script interface's GScr_ActorTryTeleport, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_ReserveString_PROLOGUE, the script interface's GScr_FindZone, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, Scr_Wait, the script interface's GScr_Spawn ("script_origin"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x60 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event4SpawnEngineers, BroLvl_kasserine_pass_SniperJeep; in an SEH frame, its script strings released
void BroLvl_kasspass_Start_pass_Event4SpawnEngineers_Etc(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00520850 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00520856 push 0xFFFFFFFF
    Push(c, 0x348902u);  // 00520858 push 0x348902
    Push(c, c.eax);  // 0052085D push eax
    W32(c.fs_base, c.esp);  // 0052085E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00520865 sub esp, 0x48
    Push(c, c.ebx);  // 00520868 push ebx
    Push(c, c.ebp);  // 00520869 push ebp
    Push(c, c.esi);  // 0052086A push esi
    Push(c, c.edi);  // 0052086B push edi
    Push(c, 0xCu);  // 0052086C push 0x0C
    CallAt(c, R32(0x922928u), 0x00520874);  // 0052086E call [0x00922928]
    c.ebp = R32(c.esp + 0x6Cu);  // 00520874 mov ebp, [esp+0x6C]
    c.ebx = 0u;  // 00520878 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0052087A add esp, 0x04
    if (c.eax != c.ebx) {  // 0052087F jz 0x00520893
        W32(c.eax, 0x7F5BA0u);  // 00520881 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB890u);  // 00520887 mov dword ptr [eax+0x04], 0x4EB890
        W32(c.eax + 0x8u, c.ebp);  // 0052088E mov [eax+0x08], ebp
        goto loc_00520895;  // 00520891 jmp 0x00520895
    }
    c.eax = 0u;  // 00520893 xor eax, eax
loc_00520895:
    Push(c, c.ebx);  // 00520895 push ebx
    Push(c, c.eax);  // 00520896 push eax
    Push(c, c.ebp);  // 00520897 push ebp
    Push(c, c.ebx);  // 00520898 push ebx
    Push(c, c.ebx);  // 00520899 push ebx
    Push(c, c.ebx);  // 0052089A push ebx
    CallAt(c, R32(0x92216Cu), 0x005208A1);  // 0052089B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005208A1 add esp, 0x18
    W32(c.esp + 0x14u, c.ebx);  // 005208A4 mov [esp+0x14], ebx
    CallAt(c, 0x004FB580, 0x005208AD);  // 005208A8 call 0x004FB580
    Push(c, 0x801558u);  // 005208AD push 0x801558
    c.ecx = c.esp + 0x1Cu;  // 005208B2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005208BB);  // 005208B6 call 0x0011EB50
    Push(c, c.ebx);  // 005208BB push ebx
    Push(c, c.ebx);  // 005208BC push ebx
    Push(c, c.ebx);  // 005208BD push ebx
    c.eax = c.esp + 0x24u;  // 005208BE lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005208C2 push 0xD786B4C
    Push(c, c.eax);  // 005208C7 push eax
    W32(c.esp + 0x74u, c.ebx);  // 005208C8 mov [esp+0x74], ebx
    CallAt(c, R32(0x9221C4u), 0x005208D2);  // 005208CC call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005208D2 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005208D5 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005208D8 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005208DC mov esi, eax
    W32(c.esp + 0x60u, c.edi);  // 005208DE mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x005208E7);  // 005208E2 call 0x0011D640
    Push(c, c.ecx);  // 005208E7 push ecx
    c.eax = c.esp;  // 005208E8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005208EA mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005208EE mov [eax], esi
    CallAt(c, 0x004EBAF0, 0x005208F5);  // 005208F0 call 0x004EBAF0
    c.esp = c.esp + 0x4u;  // 005208F5 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005208F8 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005208FD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00520906);  // 00520901 call 0x0011EB50
    Push(c, 0x801E80u);  // 00520906 push 0x801E80
    c.ecx = c.esp + 0x1Cu;  // 0052090B lea ecx, [esp+0x1C]
    W32(c.esp + 0x64u, 0x1u);  // 0052090F mov dword ptr [esp+0x64], 0x01
    CallAt(c, 0x0011EB50, 0x0052091C);  // 00520917 call 0x0011EB50
    Push(c, c.ebx);  // 0052091C push ebx
    Push(c, c.ebx);  // 0052091D push ebx
    c.ecx = c.esp + 0x24u;  // 0052091E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00520922 push ecx
    c.edx = c.esp + 0x24u;  // 00520923 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00520927 push edx
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 00520928 mov byte ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221CCu), 0x00520933);  // 0052092D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00520933 add esp, 0x10
    zf = c.eax == c.edi;  // 00520936 cmp eax, edi
    if (zf) c.eax = c.ebx;  // 00520938 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0052093B lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 0052093F mov [esp+0x14], eax
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 00520943 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011D640, 0x0052094D);  // 00520948 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0052094D lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00520951 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0052095A);  // 00520955 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 0052095A mov eax, [esp+0x14]
    Push(c, c.eax);  // 0052095E push eax
    c.ecx = c.esp + 0x44u;  // 0052095F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00520963 push ecx
    CallAt(c, R32(0x922AC0u), 0x0052096A);  // 00520964 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0052096A mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0052096C mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00520970 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00520973 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00520977 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0052097A mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0052097E push eax
    c.ecx = c.esp + 0x58u;  // 0052097F lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00520983 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00520984 mov [esp+0x40], edx
    CallAt(c, R32(0x922AB8u), 0x0052098E);  // 00520988 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0052098E mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00520990 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00520994 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 00520997 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0052099B mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 0052099E mov eax, [0x00921DBC]
    Push(c, 0x1u);  // 005209A3 push 0x01
    W32(c.esp + 0x50u, c.edx);  // 005209A5 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x974u);  // 005209A9 mov eax, [eax+0x974]
    c.ecx = c.esp + 0x3Cu;  // 005209AF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005209B3 push ecx
    c.edx = c.esp + 0x4Cu;  // 005209B4 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005209B8 push edx
    Push(c, c.eax);  // 005209B9 push eax
    CallAt(c, R32(0x9226F8u), 0x005209C0);  // 005209BA call [0x009226F8]
    c.eax = R32(0x921DBCu);  // 005209C0 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 005209C5 add esp, 0x20
    if (c.eax != c.ebx) {  // 005209CA jz 0x005209D1
        c.eax = c.eax + 0x4u;  // 005209CC add eax, 0x04
        goto loc_005209D3;  // 005209CF jmp 0x005209D3
    }
    c.eax = 0u;  // 005209D1 xor eax, eax
loc_005209D3:
    c.esi = R32(c.eax);  // 005209D3 mov esi, [eax]
    Push(c, 0xCu);  // 005209D5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005209DD);  // 005209D7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005209DD add esp, 0x04
    if (c.eax != c.ebx) {  // 005209E2 jz 0x005209F6
        W32(c.eax, 0x7F5BA0u);  // 005209E4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501DD0u);  // 005209EA mov dword ptr [eax+0x04], 0x501DD0
        W32(c.eax + 0x8u, c.esi);  // 005209F1 mov [eax+0x08], esi
        goto loc_005209F8;  // 005209F4 jmp 0x005209F8
    }
    c.eax = 0u;  // 005209F6 xor eax, eax
loc_005209F8:
    Push(c, c.ebx);  // 005209F8 push ebx
    Push(c, c.eax);  // 005209F9 push eax
    Push(c, c.esi);  // 005209FA push esi
    Push(c, c.ebx);  // 005209FB push ebx
    Push(c, c.ebx);  // 005209FC push ebx
    Push(c, c.ebx);  // 005209FD push ebx
    CallAt(c, R32(0x92216Cu), 0x00520A04);  // 005209FE call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00520A04 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00520A09 add esp, 0x18
    if (c.eax != c.ebx) {  // 00520A0E jz 0x00520A15
        c.ecx = c.eax + 0x4u;  // 00520A10 lea ecx, [eax+0x04]
        goto loc_00520A17;  // 00520A13 jmp 0x00520A17
    }
    c.ecx = 0u;  // 00520A15 xor ecx, ecx
loc_00520A17:
    c.eax = 0x404E5193u;  // 00520A17 mov eax, 0x404E5193
    Push(c, c.eax);  // 00520A1C push eax
    Push(c, c.ecx);  // 00520A1D push ecx
    c.ecx = R32(c.ecx);  // 00520A1E mov ecx, [ecx]
    c.eax = c.esp;  // 00520A20 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00520A22 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00520A26 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00520A2D);  // 00520A28 call 0x0011E570
    c.ecx = R32(0x921DBCu);  // 00520A2D mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x868u);  // 00520A33 mov eax, [ecx+0x868]
    c.edx = 0u;  // 00520A39 xor edx, edx
    c.esp = c.esp + 0x8u;  // 00520A3B add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00520A40 setnle dl
    c.eax = c.edx;  // 00520A43 mov eax, edx
    if (c.eax == c.ebx) goto loc_00520BD2;  // 00520A47 jz 0x00520BD2
    c.esi = 0x1u;  // 00520A4D mov esi, 0x01
    goto loc_00520A57;  // 00520A52 jmp 0x00520A57
loc_00520A54:
    c.edi = c.edi | 0xFFFFFFFFu;  // 00520A54 or edi, 0xFFFFFFFF
loc_00520A57:
    c.eax = c.esp + 0x18u;  // 00520A57 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00520A5B push eax
    c.ecx = c.esp + 0x18u;  // 00520A5C lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x00520A65);  // 00520A60 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 00520A68 lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00520A6C setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x00520A76);  // 00520A71 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00520A76 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 00520A7C jz 0x00520ADF
        Push(c, 0x82DDA8u);  // 00520A7E push 0x82DDA8
        c.ecx = c.esp + 0x20u;  // 00520A83 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x00520A8C);  // 00520A87 call 0x0011EB50
        c.ecx = c.esp + 0x20u;  // 00520A8C lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00520A90 push ecx
        c.ecx = c.esp + 0x18u;  // 00520A91 lea ecx, [esp+0x18]
        W32(c.esp + 0x64u, 0x3u);  // 00520A95 mov dword ptr [esp+0x64], 0x03
        CallAt(c, 0x00119A80, 0x00520AA2);  // 00520A9D call 0x00119A80
        Push(c, 0x0u);  // 00520AA2 push 0x00
        Push(c, 0x0u);  // 00520AA4 push 0x00
        c.edx = c.esp + 0x24u;  // 00520AA6 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00520AAA push edx
        Push(c, c.eax);  // 00520AAB push eax
        W8(c.esp + 0x70u, uint8_t(0x4u));  // 00520AAC mov byte ptr [esp+0x70], 0x04
        CallAt(c, R32(0x9221CCu), 0x00520AB7);  // 00520AB1 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 00520AB7 add esp, 0x10
        if (c.eax == c.edi) {  // 00520ABC jnz 0x00520AC0
            c.eax = 0u;  // 00520ABE xor eax, eax
        }
        c.ecx = c.esp + 0x20u;  // 00520AC0 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 00520AC4 mov [esp+0x14], eax
        W8(c.esp + 0x60u, uint8_t(0x3u));  // 00520AC8 mov byte ptr [esp+0x60], 0x03
        CallAt(c, 0x0011D640, 0x00520AD2);  // 00520ACD call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 00520AD2 lea ecx, [esp+0x1C]
        W32(c.esp + 0x60u, c.edi);  // 00520AD6 mov [esp+0x60], edi
        CallAt(c, 0x0011D640, 0x00520ADF);  // 00520ADA call 0x0011D640
    }
    c.eax = R32(c.esp + 0x14u);  // 00520ADF mov eax, [esp+0x14]
    Push(c, c.eax);  // 00520AE3 push eax
    c.ecx = c.esp + 0x50u;  // 00520AE4 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00520AE8 push ecx
    CallAt(c, R32(0x922AC0u), 0x00520AEF);  // 00520AE9 call [0x00922AC0]
    c.edx = R32(c.eax);  // 00520AEF mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00520AF1 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00520AF5 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00520AF8 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00520AFC mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 00520AFF mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00520B03 push eax
    c.ecx = c.esp + 0x4Cu;  // 00520B04 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00520B08 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00520B09 mov [esp+0x4C], edx
    CallAt(c, R32(0x922AB8u), 0x00520B13);  // 00520B0D call [0x00922AB8]
    c.edx = R32(c.eax);  // 00520B13 mov edx, [eax]
    c.edi = R32(0x921DBCu);  // 00520B15 mov edi, [0x00921DBC]
    W32(c.esp + 0x38u, c.edx);  // 00520B1B mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00520B1F mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00520B22 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00520B26 mov edx, [eax+0x08]
    c.edi = c.edi + 0x860u;  // 00520B29 add edi, 0x860
    W32(c.esp + 0x40u, c.edx);  // 00520B2F mov [esp+0x40], edx
    c.eax = R32(c.edi + 0x8u);  // 00520B33 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00520B36 lea ebp, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 00520B39 add esp, 0x10
    if (c.ebp >= c.eax) {  // 00520B3E jb 0x00520B4C
        c.eax = c.esi + 0x3u;  // 00520B40 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00520B43 push eax
        Push(c, c.esi);  // 00520B44 push esi
        c.ecx = c.edi;  // 00520B45 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00520B4C);  // 00520B47 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00520B4C mov eax, [edi]
    Push(c, 0x1u);  // 00520B4E push 0x01
    c.ecx = c.esp + 0x38u;  // 00520B50 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00520B54 push ecx
    c.eax = c.eax + c.ebx;  // 00520B55 add eax, ebx
    c.eax = R32(c.eax);  // 00520B57 mov eax, [eax]
    c.edx = c.esp + 0x30u;  // 00520B59 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00520B5D push edx
    Push(c, c.eax);  // 00520B5E push eax
    CallAt(c, R32(0x9226F8u), 0x00520B65);  // 00520B5F call [0x009226F8]
    c.edi = R32(0x921DBCu);  // 00520B65 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00520B6B mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 00520B71 add edi, 0x860
    c.esp = c.esp + 0x10u;  // 00520B77 add esp, 0x10
    if (c.ebp >= c.eax) {  // 00520B7C jb 0x00520B8A
        c.eax = c.esi + 0x3u;  // 00520B7E lea eax, [esi+0x03]
        Push(c, c.eax);  // 00520B81 push eax
        Push(c, c.esi);  // 00520B82 push esi
        c.ecx = c.edi;  // 00520B83 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00520B8A);  // 00520B85 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00520B8A mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00520B8C add eax, ebx
    c.eax = R32(c.eax);  // 00520B8E mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 00520B90 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00520B94 push ecx
    Push(c, c.eax);  // 00520B95 push eax
    CallAt(c, R32(0x922688u), 0x00520B9C);  // 00520B96 call [0x00922688]
    c.ecx = R32(0x921DBCu);  // 00520B9C mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x868u);  // 00520BA2 mov eax, [ecx+0x868]
    c.esp = c.esp + 0x8u;  // 00520BA8 add esp, 0x08
    c.esi = c.esi + 1u;  // 00520BAB inc esi
    W32(c.esp + 0x24u, c.ecx);  // 00520BAC mov [esp+0x24], ecx
    c.ecx = 0u;  // 00520BB0 xor ecx, ecx
    c.ebx = c.ebx + 0x4u;  // 00520BB2 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 00520BB5 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00520BBA setl cl
    c.eax = c.ecx;  // 00520BBD mov eax, ecx
    ua = c.eax;
    c.ecx = R32(c.esp + 0x24u);  // 00520BC1 mov ecx, [esp+0x24]
    if (ua != 0) goto loc_00520A54;  // 00520BC5 jnz 0x00520A54
    c.ebp = R32(c.esp + 0x68u);  // 00520BCB mov ebp, [esp+0x68]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00520BCF or edi, 0xFFFFFFFF
loc_00520BD2:
    c.eax = R32(c.ecx + 0x9B0u);  // 00520BD2 mov eax, [ecx+0x9B0]
    ua = c.eax; ub = 0x2u;
    c.esi = c.ecx + 0x9A8u;  // 00520BDB lea esi, [ecx+0x9A8]
    if (ua <= ub) {  // 00520BE1 jnbe 0x00520BEE
        Push(c, 0x6u);  // 00520BE3 push 0x06
        Push(c, 0x3u);  // 00520BE5 push 0x03
        c.ecx = c.esi;  // 00520BE7 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00520BEE);  // 00520BE9 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 00520BEE mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00520BF0 add eax, 0x08
    Push(c, c.eax);  // 00520BF3 push eax
    CallAt(c, R32(0x922494u), 0x00520BFA);  // 00520BF4 call [0x00922494]
    c.esi = c.eax;  // 00520BFA mov esi, eax
    Push(c, 0x0u);  // 00520BFC push 0x00
    Push(c, c.esi);  // 00520BFE push esi
    CallAt(c, R32(0x9224A4u), 0x00520C05);  // 00520BFF call [0x009224A4]
    Push(c, c.esi);  // 00520C05 push esi
    CallAt(c, 0x0011E780, 0x00520C0B);  // 00520C06 call 0x0011E780
    c.eax = R32(0x921DBCu);  // 00520C0B mov eax, [0x00921DBC]
    Push(c, 0x0u);  // 00520C10 push 0x00
    W32(c.eax + 0x844u, c.esi);  // 00520C12 mov [eax+0x844], esi
    CallAt(c, 0x0011E4F0, 0x00520C1D);  // 00520C18 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00520C1D add esp, 0x14
    Push(c, 0x83AB88u);  // 00520C20 push 0x83AB88
    c.ecx = c.esp + 0x6Cu;  // 00520C25 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x00520C2E);  // 00520C29 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00520C2E xorps xmm0, xmm0
    Push(c, 0x0u);  // 00520C31 push 0x00
    c.ecx = c.esp + 0x38u;  // 00520C33 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00520C37 push ecx
    c.edx = c.esp + 0x70u;  // 00520C38 lea edx, [esp+0x70]
    Push(c, c.edx);  // 00520C3C push edx
    W32(c.esp + 0x6Cu, 0x5u);  // 00520C3D mov dword ptr [esp+0x6C], 0x05
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00520C45 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00520C4B movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00520C51 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x00520C5D);  // 00520C57 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00520C5D add esp, 0x0C
    c.ecx = c.esp + 0x68u;  // 00520C60 lea ecx, [esp+0x68]
    c.esi = c.eax;  // 00520C64 mov esi, eax
    W32(c.esp + 0x60u, c.edi);  // 00520C66 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00520C6F);  // 00520C6A call 0x0011D640
    Push(c, 0xCu);  // 00520C6F push 0x0C
    CallAt(c, R32(0x922928u), 0x00520C77);  // 00520C71 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00520C77 add esp, 0x04
    if (c.eax != 0) {  // 00520C7C jz 0x00520C90
        W32(c.eax, 0x7F5BA0u);  // 00520C7E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x503600u);  // 00520C84 mov dword ptr [eax+0x04], 0x503600
        W32(c.eax + 0x8u, c.esi);  // 00520C8B mov [eax+0x08], esi
        goto loc_00520C92;  // 00520C8E jmp 0x00520C92
    }
    c.eax = 0u;  // 00520C90 xor eax, eax
loc_00520C92:
    Push(c, 0x0u);  // 00520C92 push 0x00
    Push(c, c.eax);  // 00520C94 push eax
    Push(c, c.esi);  // 00520C95 push esi
    Push(c, 0x0u);  // 00520C96 push 0x00
    Push(c, 0x0u);  // 00520C98 push 0x00
    Push(c, 0x0u);  // 00520C9A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00520CA2);  // 00520C9C call [0x0092216C]
    Push(c, 0x0u);  // 00520CA2 push 0x00
    CallAt(c, 0x0011E4F0, 0x00520CA9);  // 00520CA4 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00520CA9 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 00520CAE add esp, 0x1C
    if (c.eax != 0) {  // 00520CB3 jz 0x00520CBA
        c.eax = c.eax + 0x4u;  // 00520CB5 add eax, 0x04
        goto loc_00520CBC;  // 00520CB8 jmp 0x00520CBC
    }
    c.eax = 0u;  // 00520CBA xor eax, eax
loc_00520CBC:
    c.esi = R32(c.eax);  // 00520CBC mov esi, [eax]
    Push(c, 0xCu);  // 00520CBE push 0x0C
    CallAt(c, R32(0x922928u), 0x00520CC6);  // 00520CC0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00520CC6 add esp, 0x04
    if (c.eax != 0) {  // 00520CCB jz 0x00520CDF
        W32(c.eax, 0x7F5BA0u);  // 00520CCD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5205A0u);  // 00520CD3 mov dword ptr [eax+0x04], 0x5205A0
        W32(c.eax + 0x8u, c.esi);  // 00520CDA mov [eax+0x08], esi
        goto loc_00520CE1;  // 00520CDD jmp 0x00520CE1
    }
    c.eax = 0u;  // 00520CDF xor eax, eax
loc_00520CE1:
    Push(c, 0x0u);  // 00520CE1 push 0x00
    Push(c, c.eax);  // 00520CE3 push eax
    Push(c, c.esi);  // 00520CE4 push esi
    Push(c, 0x0u);  // 00520CE5 push 0x00
    Push(c, 0x0u);  // 00520CE7 push 0x00
    Push(c, 0x0u);  // 00520CE9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00520CF1);  // 00520CEB call [0x0092216C]
    Push(c, 0xCu);  // 00520CF1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00520CF9);  // 00520CF3 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00520CF9 add esp, 0x1C
    if (c.eax != 0) {  // 00520CFE jz 0x00520D12
        W32(c.eax, 0x7F5BA0u);  // 00520D00 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 00520D06 mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.ebp);  // 00520D0D mov [eax+0x08], ebp
        goto loc_00520D14;  // 00520D10 jmp 0x00520D14
    }
    c.eax = 0u;  // 00520D12 xor eax, eax
loc_00520D14:
    Push(c, 0x0u);  // 00520D14 push 0x00
    Push(c, c.eax);  // 00520D16 push eax
    Push(c, c.ebp);  // 00520D17 push ebp
    Push(c, 0x0u);  // 00520D18 push 0x00
    Push(c, 0x0u);  // 00520D1A push 0x00
    Push(c, 0x0u);  // 00520D1C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00520D24);  // 00520D1E call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00520D24 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00520D29 add esp, 0x18
    if (c.eax != 0) {  // 00520D2E jz 0x00520D35
        c.eax = c.eax + 0x4u;  // 00520D30 add eax, 0x04
        goto loc_00520D37;  // 00520D33 jmp 0x00520D37
    }
    c.eax = 0u;  // 00520D35 xor eax, eax
loc_00520D37:
    c.esi = R32(c.eax);  // 00520D37 mov esi, [eax]
    Push(c, 0xCu);  // 00520D39 push 0x0C
    CallAt(c, R32(0x922928u), 0x00520D41);  // 00520D3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00520D41 add esp, 0x04
    if (c.eax != 0) {  // 00520D46 jz 0x00520D5A
        W32(c.eax, 0x7F5BA0u);  // 00520D48 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F2240u);  // 00520D4E mov dword ptr [eax+0x04], 0x4F2240
        W32(c.eax + 0x8u, c.esi);  // 00520D55 mov [eax+0x08], esi
        goto loc_00520D5C;  // 00520D58 jmp 0x00520D5C
    }
    c.eax = 0u;  // 00520D5A xor eax, eax
loc_00520D5C:
    Push(c, 0x0u);  // 00520D5C push 0x00
    Push(c, c.eax);  // 00520D5E push eax
    Push(c, c.esi);  // 00520D5F push esi
    Push(c, 0x0u);  // 00520D60 push 0x00
    Push(c, 0x0u);  // 00520D62 push 0x00
    Push(c, 0x0u);  // 00520D64 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00520D6C);  // 00520D66 call [0x0092216C]
    c.ecx = R32(c.esp + 0x70u);  // 00520D6C mov ecx, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 00520D70 add esp, 0x18
    c.edi = Pop(c);  // 00520D73 pop edi
    c.esi = Pop(c);  // 00520D74 pop esi
    c.ebp = Pop(c);  // 00520D75 pop ebp
    W32(c.fs_base, c.ecx);  // 00520D76 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00520D7D pop ebx
    c.esp = c.esp + 0x54u;  // 00520D7E add esp, 0x54
    return Ret(c);  // 00520D81 ret
}

// BroLvl_kasserine_pass_Event9RandomP38s (00523600): calls DynArray_ReserveString_PROLOGUE ("rocket_explode_p38"), DynArray_Resize4_PROLOGUE ("P38_Over_1"), DynArray_ReserveString_PROLOGUE, DynArray_Resize4_PROLOGUE ("P38_Over_2"), DynArray_ReserveString_PROLOGUE, DynArray_Resize4_PROLOGUE ("P38_Over_3"), Scr_GetVehicleNodeArray ("targetname", "e9_p38_random"), the script interface's Scr_RandomFloat, Scr_Wait, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrVehNode_GetAngles ("p38", "e9_p38_0_poo", "v_p-38_wrockets"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, Scr_Wait, the script interface's ScrEnt_SetScriptNoteworthy ("noturrets"), BroScr_PlaneSpawnWingTurrets_50cal, the script interface's GScr_Vehicle_AttachPath, Scr_Wait, the script interface's GScr_Vehicle_StartPath, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_ReserveString_PROLOGUE, DynArray_Resize4_PROLOGUE, Scr_StartThread_ent_str_f_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (3 times); sets to 1 the bytes +0x0C, +0x8C of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event9Lines; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event9RandomP38s(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00523600 push 0xFFFFFFFF
    Push(c, 0x348B50u);  // 00523602 push 0x348B50
    c.eax = R32(c.fs_base);  // 00523607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052360D push eax
    W32(c.fs_base, c.esp);  // 0052360E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 00523615 sub esp, 0x74
    c.eax = R32(0x921DBCu);  // 00523618 mov eax, [0x00921DBC]
    Push(c, c.ebx);  // 0052361D push ebx
    Push(c, c.ebp);  // 0052361E push ebp
    Push(c, c.esi);  // 0052361F push esi
    W8(c.eax + 0x85Cu, uint8_t(0x0u));  // 00523620 mov byte ptr [eax+0x85C], 0x00
    c.ecx = R32(0x921DBCu);  // 00523627 mov ecx, [0x00921DBC]
    Push(c, c.edi);  // 0052362D push edi
    Push(c, 0x802054u);  // 0052362E push 0x802054
    c.ecx = c.ecx + 0x970u;  // 00523633 add ecx, 0x970
    CallAt(c, 0x0011DD20, 0x0052363E);  // 00523639 call 0x0011DD20
    c.edi = 0u;  // 0052363E xor edi, edi
    W32(c.esp + 0x48u, c.edi);  // 00523640 mov [esp+0x48], edi
    W32(c.esp + 0x4Cu, c.edi);  // 00523644 mov [esp+0x4C], edi
    W32(c.esp + 0x50u, c.edi);  // 00523648 mov [esp+0x50], edi
    W32(c.esp + 0x8Cu, c.edi);  // 0052364C mov [esp+0x8C], edi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00523653 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(c.esp + 0x30u, c.edi);  // 0052365B mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 0052365F mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 00523663 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 00523667 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 0052366B mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.edi);  // 0052366F mov [esp+0x44], edi
    Push(c, 0x4u);  // 00523673 push 0x04
    c.ebx = 0x1u;  // 00523675 mov ebx, 0x01
    Push(c, c.ebx);  // 0052367A push ebx
    c.ecx = c.esp + 0x38u;  // 0052367B lea ecx, [esp+0x38]
    W8(c.esp + 0x94u, uint8_t(0x2u));  // 0052367F mov byte ptr [esp+0x94], 0x02
    CallAt(c, 0x0045C2E0, 0x0052368C);  // 00523687 call 0x0045C2E0
    c.ebp = R32(c.esp + 0x30u);  // 0052368C mov ebp, [esp+0x30]
    Push(c, 0x7FD4F8u);  // 00523690 push 0x7FD4F8
    c.ecx = c.ebp;  // 00523695 mov ecx, ebp
    CallAt(c, 0x0011DD20, 0x0052369C);  // 00523697 call 0x0011DD20
    Push(c, 0x4u);  // 0052369C push 0x04
    Push(c, c.ebx);  // 0052369E push ebx
    c.ecx = c.esp + 0x44u;  // 0052369F lea ecx, [esp+0x44]
    CallAt(c, 0x0045CAD0, 0x005236A8);  // 005236A3 call 0x0045CAD0
    ua = R32(c.esp + 0x38u); ub = c.ebx;
    c.esi = R32(c.esp + 0x3Cu);  // 005236AC mov esi, [esp+0x3C]
    c.xmm[0] = X86Xmm{};  // 005236B0 xorps xmm0, xmm0
    W32(c.esi, c.xmm[0].u[0]);  // 005236B3 movss [esi], xmm0
    if (ua > ub) {  // 005236B7 jbe 0x005236BE
        c.ecx = c.ebp + 0x4u;  // 005236B9 lea ecx, [ebp+0x04]
        goto loc_005236D6;  // 005236BC jmp 0x005236D6
    }
    Push(c, 0x5u);  // 005236BE push 0x05
    Push(c, 0x2u);  // 005236C0 push 0x02
    c.ecx = c.esp + 0x38u;  // 005236C2 lea ecx, [esp+0x38]
    CallAt(c, 0x0045C2E0, 0x005236CB);  // 005236C6 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x30u);  // 005236CB mov ecx, [esp+0x30]
    c.ebp = R32(c.esp + 0x30u);  // 005236CF mov ebp, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 005236D3 add ecx, 0x04
loc_005236D6:
    Push(c, 0x7FD4E0u);  // 005236D6 push 0x7FD4E0
    CallAt(c, 0x0011DD20, 0x005236E0);  // 005236DB call 0x0011DD20
    if (R32(c.esp + 0x44u) > c.ebx) {  // 005236E4 jbe 0x005236EB
        c.eax = c.esi + 0x4u;  // 005236E6 lea eax, [esi+0x04]
        goto loc_00523703;  // 005236E9 jmp 0x00523703
    }
    Push(c, 0x5u);  // 005236EB push 0x05
    Push(c, 0x2u);  // 005236ED push 0x02
    c.ecx = c.esp + 0x44u;  // 005236EF lea ecx, [esp+0x44]
    CallAt(c, 0x0045CAD0, 0x005236F8);  // 005236F3 call 0x0045CAD0
    c.eax = R32(c.esp + 0x3Cu);  // 005236F8 mov eax, [esp+0x3C]
    c.esi = R32(c.esp + 0x3Cu);  // 005236FC mov esi, [esp+0x3C]
    c.eax = c.eax + 0x4u;  // 00523700 add eax, 0x04
loc_00523703:
    c.xmm[0] = X86Xmm{};  // 00523703 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 00523706 movss [eax], xmm0
    ua = R32(c.esp + 0x38u); ub = 0x2u;
    c.ebx = 0x3u;  // 0052370F mov ebx, 0x03
    if (ua > ub) {  // 00523714 jbe 0x0052371B
        c.ecx = c.ebp + 0x8u;  // 00523716 lea ecx, [ebp+0x08]
        goto loc_00523732;  // 00523719 jmp 0x00523732
    }
    Push(c, 0x6u);  // 0052371B push 0x06
    Push(c, c.ebx);  // 0052371D push ebx
    c.ecx = c.esp + 0x38u;  // 0052371E lea ecx, [esp+0x38]
    CallAt(c, 0x0045C2E0, 0x00523727);  // 00523722 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x30u);  // 00523727 mov ecx, [esp+0x30]
    c.ebp = R32(c.esp + 0x30u);  // 0052372B mov ebp, [esp+0x30]
    c.ecx = c.ecx + 0x8u;  // 0052372F add ecx, 0x08
loc_00523732:
    Push(c, 0x7FD4ECu);  // 00523732 push 0x7FD4EC
    CallAt(c, 0x0011DD20, 0x0052373C);  // 00523737 call 0x0011DD20
    if (R32(c.esp + 0x44u) > 0x2u) {  // 00523741 jbe 0x00523748
        c.eax = c.esi + 0x8u;  // 00523743 lea eax, [esi+0x08]
        goto loc_0052375B;  // 00523746 jmp 0x0052375B
    }
    Push(c, 0x6u);  // 00523748 push 0x06
    Push(c, c.ebx);  // 0052374A push ebx
    c.ecx = c.esp + 0x44u;  // 0052374B lea ecx, [esp+0x44]
    CallAt(c, 0x0045CAD0, 0x00523754);  // 0052374F call 0x0045CAD0
    c.eax = R32(c.esp + 0x3Cu);  // 00523754 mov eax, [esp+0x3C]
    c.eax = c.eax + 0x8u;  // 00523758 add eax, 0x08
loc_0052375B:
    c.xmm[0] = X86Xmm{};  // 0052375B xorps xmm0, xmm0
    Push(c, 0x82DDA8u);  // 0052375E push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00523763 lea ecx, [esp+0x1C]
    W32(c.eax, c.xmm[0].u[0]);  // 00523767 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00523770);  // 0052376B call 0x0011EB50
    Push(c, 0x802044u);  // 00523770 push 0x802044
    c.ecx = c.esp + 0x18u;  // 00523775 lea ecx, [esp+0x18]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 00523779 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011EB50, 0x00523785);  // 00523780 call 0x0011EB50
    c.ecx = c.esp + 0x48u;  // 00523785 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00523789 push ecx
    c.edx = c.esp + 0x1Cu;  // 0052378A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0052378E push edx
    c.eax = c.esp + 0x1Cu;  // 0052378F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00523793 push eax
    W8(c.esp + 0x98u, uint8_t(0x4u));  // 00523794 mov byte ptr [esp+0x98], 0x04
    CallAt(c, 0x0011F320, 0x005237A1);  // 0052379C call 0x0011F320
    c.esp = c.esp + 0xCu;  // 005237A1 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005237A4 lea ecx, [esp+0x14]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 005237A8 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x005237B4);  // 005237AF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005237B4 lea ecx, [esp+0x18]
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 005237B8 mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011D640, 0x005237C5);  // 005237C0 call 0x0011D640
    c.edx = R32(c.esp + 0x50u);  // 005237C5 mov edx, [esp+0x50]
    c.eax = 0u;  // 005237C9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 005237CD setnle al
    if (c.eax == c.edi) goto loc_00523B4D;  // 005237D2 jz 0x00523B4D
    c.ebx = 0u;  // 005237D8 xor ebx, ebx
    c.ebp = 0x1u;  // 005237DA mov ebp, 0x01
loc_005237E0:
    Push(c, 0x40800000u);  // 005237E0 push 0x40800000
    CallAt(c, R32(0x922230u), 0x005237EB);  // 005237E5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005237EB fadd [0x0083EBA8]
    FstpF(c, c.esp);  // 005237F1 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005237F9);  // 005237F4 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x54u);  // 005237F9 mov ecx, [esp+0x54]
    c.eax = c.ebp - 0x1u;  // 005237FD lea eax, [ebp-0x01]
    c.esp = c.esp + 0x4u;  // 00523800 add esp, 0x04
    if (c.eax < c.ecx) {  // 00523805 jnb 0x00523810
        c.ecx = R32(c.esp + 0x48u);  // 00523807 mov ecx, [esp+0x48]
        c.eax = c.ebx + c.ecx * 1;  // 0052380B lea eax, [ebx+ecx*1]
        goto loc_00523824;  // 0052380E jmp 0x00523824
    }
    c.edx = c.ebp + 0x3u;  // 00523810 lea edx, [ebp+0x03]
    Push(c, c.edx);  // 00523813 push edx
    Push(c, c.ebp);  // 00523814 push ebp
    c.ecx = c.esp + 0x50u;  // 00523815 lea ecx, [esp+0x50]
    CallAt(c, 0x0045C4A0, 0x0052381E);  // 00523819 call 0x0045C4A0
    c.eax = R32(c.esp + 0x48u);  // 0052381E mov eax, [esp+0x48]
    c.eax = c.eax + c.ebx;  // 00523822 add eax, ebx
loc_00523824:
    c.ecx = R32(c.eax);  // 00523824 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00523826 mov [esp+0x10], ecx
    Push(c, 0x800B00u);  // 0052382A push 0x800B00
    c.ecx = c.esp + 0x20u;  // 0052382F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00523838);  // 00523833 call 0x0011EB50
    Push(c, 0x802034u);  // 00523838 push 0x802034
    c.ecx = c.esp + 0x18u;  // 0052383D lea ecx, [esp+0x18]
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 00523841 mov byte ptr [esp+0x90], 0x05
    CallAt(c, 0x0011EB50, 0x0052384E);  // 00523849 call 0x0011EB50
    Push(c, 0x7FD130u);  // 0052384E push 0x7FD130
    c.ecx = c.esp + 0x1Cu;  // 00523853 lea ecx, [esp+0x1C]
    W8(c.esp + 0x90u, uint8_t(0x6u));  // 00523857 mov byte ptr [esp+0x90], 0x06
    CallAt(c, 0x0011EB50, 0x00523864);  // 0052385F call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 00523864 mov edx, [esp+0x10]
    Push(c, c.edx);  // 00523868 push edx
    c.eax = c.esp + 0x70u;  // 00523869 lea eax, [esp+0x70]
    Push(c, c.eax);  // 0052386D push eax
    W8(c.esp + 0x94u, uint8_t(0x7u));  // 0052386E mov byte ptr [esp+0x94], 0x07
    CallAt(c, R32(0x922AF8u), 0x0052387C);  // 00523876 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0052387C mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0052387E mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00523882 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 00523885 mov ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.edx);  // 00523889 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0052388D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00523890 push ecx
    c.edx = c.esp + 0x84u;  // 00523891 lea edx, [esp+0x84]
    Push(c, c.edx);  // 00523898 push edx
    W32(c.esp + 0x6Cu, c.eax);  // 00523899 mov [esp+0x6C], eax
    CallAt(c, R32(0x922AF0u), 0x005238A3);  // 0052389D call [0x00922AF0]
    c.ecx = R32(c.eax);  // 005238A3 mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 005238A5 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 005238A9 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 005238AC mov ecx, [0x00921DBC]
    W32(c.esp + 0x74u, c.edx);  // 005238B2 mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 005238B6 mov eax, [eax+0x08]
    W32(c.esp + 0x78u, c.eax);  // 005238B9 mov [esp+0x78], eax
    c.eax = R32(c.ecx + 0x844u);  // 005238BD mov eax, [ecx+0x844]
    Push(c, c.eax);  // 005238C3 push eax
    c.edx = c.esp + 0x68u;  // 005238C4 lea edx, [esp+0x68]
    Push(c, c.edx);  // 005238C8 push edx
    c.eax = c.esp + 0x78u;  // 005238C9 lea eax, [esp+0x78]
    Push(c, c.eax);  // 005238CD push eax
    c.ecx = c.esp + 0x38u;  // 005238CE lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005238D2 push ecx
    c.edx = c.esp + 0x34u;  // 005238D3 lea edx, [esp+0x34]
    Push(c, c.edx);  // 005238D7 push edx
    c.eax = c.esp + 0x3Cu;  // 005238D8 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005238DC push eax
    CallAt(c, R32(0x9222FCu), 0x005238E3);  // 005238DD call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 005238E3 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 005238E6 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005238EA mov esi, eax
    W8(c.esp + 0x8Cu, uint8_t(0x6u));  // 005238EC mov byte ptr [esp+0x8C], 0x06
    CallAt(c, 0x0011D640, 0x005238F9);  // 005238F4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005238F9 lea ecx, [esp+0x14]
    W8(c.esp + 0x8Cu, uint8_t(0x5u));  // 005238FD mov byte ptr [esp+0x8C], 0x05
    CallAt(c, 0x0011D640, 0x0052390A);  // 00523905 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0052390A lea ecx, [esp+0x1C]
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 0052390E mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011D640, 0x0052391B);  // 00523916 call 0x0011D640
    Push(c, c.edi);  // 0052391B push edi
    CallAt(c, 0x0011E4F0, 0x00523921);  // 0052391C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00523921 add esp, 0x04
    Push(c, 0x7F60B4u);  // 00523924 push 0x7F60B4
    c.ecx = c.esp + 0x24u;  // 00523929 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00523932);  // 0052392D call 0x0011EB50
    Push(c, c.ecx);  // 00523932 push ecx
    c.edx = c.esp + 0x24u;  // 00523933 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 00523937 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00523939 mov [esp+0x30], esp
    Push(c, c.edx);  // 0052393D push edx
    W8(c.esp + 0x94u, uint8_t(0x8u));  // 0052393E mov byte ptr [esp+0x94], 0x08
    CallAt(c, 0x0011D5E0, 0x0052394B);  // 00523946 call 0x0011D5E0
    Push(c, c.esi);  // 0052394B push esi
    CallAt(c, R32(0x922C2Cu), 0x00523952);  // 0052394C call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 00523952 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00523955 lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 00523959 mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011D640, 0x00523966);  // 00523961 call 0x0011D640
    Push(c, c.ecx);  // 00523966 push ecx
    c.eax = c.esp;  // 00523967 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00523969 mov [esp+0x30], esp
    Push(c, c.ecx);  // 0052396D push ecx
    W32(c.eax, c.edi);  // 0052396E mov [eax], edi
    c.eax = c.esp;  // 00523970 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00523972 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00523976 mov [eax], esi
    CallAt(c, 0x00155610, 0x0052397D);  // 00523978 call 0x00155610
    c.eax = c.esp + 0x18u;  // 0052397D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00523981 push eax
    Push(c, c.esi);  // 00523982 push esi
    CallAt(c, R32(0x92287Cu), 0x00523989);  // 00523983 call [0x0092287C]
    Push(c, 0x3DCCCCCDu);  // 00523989 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00523993);  // 0052398E call 0x0011E4F0
    Push(c, c.esi);  // 00523993 push esi
    CallAt(c, R32(0x922880u), 0x0052399A);  // 00523994 call [0x00922880]
    Push(c, c.esi);  // 0052399A push esi
    CallAt(c, 0x0011DB20, 0x005239A0);  // 0052399B call 0x0011DB20
    c.edi = c.eax;  // 005239A0 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 005239A2 add esp, 0x1C
    if (c.edi == 0) {  // 005239A7 jnz 0x005239AE
        c.edi = 0x922E94u;  // 005239A9 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 005239AE push 0xFD2768EA
    c.ecx = c.edi;  // 005239B3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005239BA);  // 005239B5 call 0x0011DB70
    if (c.eax == 0) {  // 005239BC jnz 0x005239CC
        Push(c, 0xFFFFFFFFu);  // 005239BE push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 005239C0 push 0xFD2768EA
        c.ecx = c.edi;  // 005239C5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005239CC);  // 005239C7 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 005239CC mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 005239D0 mov [eax], ecx
    c.edi = R32(0x921DBCu);  // 005239D2 mov edi, [0x00921DBC]
    Push(c, 0x14u);  // 005239D8 push 0x14
    c.edi = c.edi + 0x844u;  // 005239DA add edi, 0x844
    CallAt(c, R32(0x922928u), 0x005239E6);  // 005239E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005239E6 add esp, 0x04
    if (c.eax != 0) {  // 005239EB jz 0x00523A0B
        W32(c.eax, 0x7FFBF0u);  // 005239ED mov dword ptr [eax], 0x7FFBF0
        W32(c.eax + 0x4u, 0x50EF60u);  // 005239F3 mov dword ptr [eax+0x04], 0x50EF60
        W32(c.eax + 0x8u, c.esi);  // 005239FA mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xAu);  // 005239FD mov dword ptr [eax+0x0C], 0x0A
        c.edx = R32(c.edi);  // 00523A04 mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 00523A06 mov [eax+0x10], edx
        goto loc_00523A0D;  // 00523A09 jmp 0x00523A0D
    }
    c.eax = 0u;  // 00523A0B xor eax, eax
loc_00523A0D:
    Push(c, 0x0u);  // 00523A0D push 0x00
    Push(c, c.eax);  // 00523A0F push eax
    Push(c, c.esi);  // 00523A10 push esi
    Push(c, 0x0u);  // 00523A11 push 0x00
    Push(c, 0x0u);  // 00523A13 push 0x00
    Push(c, 0x0u);  // 00523A15 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00523A1D);  // 00523A17 call [0x0092216C]
    Push(c, 0x10u);  // 00523A1D push 0x10
    CallAt(c, R32(0x922928u), 0x00523A25);  // 00523A1F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00523A25 add esp, 0x1C
    if (c.eax != 0) {  // 00523A2A jz 0x00523A42
        W32(c.eax, 0x7F4ADCu);  // 00523A2C mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x5211B0u);  // 00523A32 mov dword ptr [eax+0x04], 0x5211B0
        W32(c.eax + 0x8u, c.esi);  // 00523A39 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00523A3C mov byte ptr [eax+0x0C], 0x01
        goto loc_00523A44;  // 00523A40 jmp 0x00523A44
    }
    c.eax = 0u;  // 00523A42 xor eax, eax
loc_00523A44:
    Push(c, 0x0u);  // 00523A44 push 0x00
    Push(c, c.eax);  // 00523A46 push eax
    Push(c, c.esi);  // 00523A47 push esi
    Push(c, 0x0u);  // 00523A48 push 0x00
    Push(c, 0x0u);  // 00523A4A push 0x00
    Push(c, 0x0u);  // 00523A4C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00523A54);  // 00523A4E call [0x0092216C]
    Push(c, 0xCu);  // 00523A54 push 0x0C
    CallAt(c, R32(0x922928u), 0x00523A5C);  // 00523A56 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00523A5C add esp, 0x1C
    if (c.eax != 0) {  // 00523A61 jz 0x00523A75
        W32(c.eax, 0x7F5BA0u);  // 00523A63 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EADB0u);  // 00523A69 mov dword ptr [eax+0x04], 0x4EADB0
        W32(c.eax + 0x8u, c.esi);  // 00523A70 mov [eax+0x08], esi
        goto loc_00523A77;  // 00523A73 jmp 0x00523A77
    }
    c.eax = 0u;  // 00523A75 xor eax, eax
loc_00523A77:
    Push(c, 0x0u);  // 00523A77 push 0x00
    Push(c, c.eax);  // 00523A79 push eax
    Push(c, c.esi);  // 00523A7A push esi
    Push(c, 0x0u);  // 00523A7B push 0x00
    Push(c, 0x0u);  // 00523A7D push 0x00
    Push(c, 0x0u);  // 00523A7F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00523A87);  // 00523A81 call [0x0092216C]
    c.ecx = R32(c.esp + 0x50u);  // 00523A87 mov ecx, [esp+0x50]
    c.eax = c.ebp - 0x1u;  // 00523A8B lea eax, [ebp-0x01]
    c.esp = c.esp + 0x18u;  // 00523A8E add esp, 0x18
    if (c.eax < c.ecx) {  // 00523A93 jnb 0x00523A9D
        c.eax = R32(c.esp + 0x30u);  // 00523A95 mov eax, [esp+0x30]
        c.eax = c.eax + c.ebx;  // 00523A99 add eax, ebx
        goto loc_00523AB2;  // 00523A9B jmp 0x00523AB2
    }
    c.ecx = c.ebp + 0x3u;  // 00523A9D lea ecx, [ebp+0x03]
    Push(c, c.ecx);  // 00523AA0 push ecx
    Push(c, c.ebp);  // 00523AA1 push ebp
    c.ecx = c.esp + 0x38u;  // 00523AA2 lea ecx, [esp+0x38]
    CallAt(c, 0x0045C2E0, 0x00523AAB);  // 00523AA6 call 0x0045C2E0
    c.edx = R32(c.esp + 0x30u);  // 00523AAB mov edx, [esp+0x30]
    c.eax = c.ebx + c.edx * 1;  // 00523AAF lea eax, [ebx+edx*1]
loc_00523AB2:
    Push(c, c.eax);  // 00523AB2 push eax
    c.ecx = c.esp + 0x2Cu;  // 00523AB3 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D5E0, 0x00523ABC);  // 00523AB7 call 0x0011D5E0
    c.edi = c.eax;  // 00523ABC mov edi, eax
    c.ecx = R32(c.esp + 0x44u);  // 00523ABE mov ecx, [esp+0x44]
    c.eax = c.ebp - 0x1u;  // 00523AC2 lea eax, [ebp-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x8Cu, uint8_t(0x9u));  // 00523AC7 mov byte ptr [esp+0x8C], 0x09
    if (ua < ub) {  // 00523ACF jnb 0x00523AD9
        c.eax = R32(c.esp + 0x3Cu);  // 00523AD1 mov eax, [esp+0x3C]
        c.eax = c.eax + c.ebx;  // 00523AD5 add eax, ebx
        goto loc_00523AEE;  // 00523AD7 jmp 0x00523AEE
    }
    c.ecx = c.ebp + 0x3u;  // 00523AD9 lea ecx, [ebp+0x03]
    Push(c, c.ecx);  // 00523ADC push ecx
    Push(c, c.ebp);  // 00523ADD push ebp
    c.ecx = c.esp + 0x44u;  // 00523ADE lea ecx, [esp+0x44]
    CallAt(c, 0x0045CAD0, 0x00523AE7);  // 00523AE2 call 0x0045CAD0
    c.edx = R32(c.esp + 0x3Cu);  // 00523AE7 mov edx, [esp+0x3C]
    c.eax = c.ebx + c.edx * 1;  // 00523AEB lea eax, [ebx+edx*1]
loc_00523AEE:
    LoadSS(c, 0, R32(c.eax));  // 00523AEE movss xmm0, dword ptr [eax]
    c.eax = c.esp + 0x24u;  // 00523AF2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00523AF6 push eax
    Push(c, c.edi);  // 00523AF7 push edi
    Push(c, c.ecx);  // 00523AF8 push ecx
    c.eax = c.esp;  // 00523AF9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00523AFB mov [esp+0x38], esp
    Push(c, 0x4EAD50u);  // 00523AFF push 0x4EAD50
    Push(c, 0x0u);  // 00523B04 push 0x00
    Push(c, 0x0u);  // 00523B06 push 0x00
    Push(c, 0x0u);  // 00523B08 push 0x00
    Push(c, 0x0u);  // 00523B0A push 0x00
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00523B0C movss [esp+0x44], xmm0
    W32(c.eax, c.esi);  // 00523B12 mov [eax], esi
    CallAt(c, 0x0045AC20, 0x00523B19);  // 00523B14 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00523B19 add esp, 0x20
    c.ecx = c.esp + 0x28u;  // 00523B1C lea ecx, [esp+0x28]
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 00523B20 mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011D640, 0x00523B2D);  // 00523B28 call 0x0011D640
    c.edx = R32(c.esp + 0x50u);  // 00523B2D mov edx, [esp+0x50]
    c.ebp = c.ebp + 1u;  // 00523B31 inc ebp
    c.eax = 0u;  // 00523B32 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 00523B34 add ebx, 0x04
    c.ecx = c.ebp - 0x1u;  // 00523B37 lea ecx, [ebp-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 00523B3C setl al
    c.edi = 0u;  // 00523B3F xor edi, edi
    if (c.eax != 0) goto loc_005237E0;  // 00523B43 jnz 0x005237E0
    c.ebp = R32(c.esp + 0x30u);  // 00523B49 mov ebp, [esp+0x30]
loc_00523B4D:
    c.eax = R32(0x921DBCu);  // 00523B4D mov eax, [0x00921DBC]
    if (c.eax != c.edi) {  // 00523B54 jz 0x00523B5B
        c.eax = c.eax + 0x4u;  // 00523B56 add eax, 0x04
        goto loc_00523B5D;  // 00523B59 jmp 0x00523B5D
    }
    c.eax = 0u;  // 00523B5B xor eax, eax
loc_00523B5D:
    c.esi = R32(c.eax);  // 00523B5D mov esi, [eax]
    Push(c, 0xCu);  // 00523B5F push 0x0C
    CallAt(c, R32(0x922928u), 0x00523B67);  // 00523B61 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00523B67 add esp, 0x04
    if (c.eax != c.edi) {  // 00523B6C jz 0x00523B80
        W32(c.eax, 0x7F5BA0u);  // 00523B6E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5206A0u);  // 00523B74 mov dword ptr [eax+0x04], 0x5206A0
        W32(c.eax + 0x8u, c.esi);  // 00523B7B mov [eax+0x08], esi
        goto loc_00523B82;  // 00523B7E jmp 0x00523B82
    }
    c.eax = 0u;  // 00523B80 xor eax, eax
loc_00523B82:
    Push(c, c.edi);  // 00523B82 push edi
    Push(c, c.eax);  // 00523B83 push eax
    Push(c, c.esi);  // 00523B84 push esi
    Push(c, c.edi);  // 00523B85 push edi
    Push(c, c.edi);  // 00523B86 push edi
    Push(c, c.edi);  // 00523B87 push edi
    CallAt(c, R32(0x92216Cu), 0x00523B8E);  // 00523B88 call [0x0092216C]
    c.eax = R32(c.esp + 0x54u);  // 00523B8E mov eax, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 00523B92 add esp, 0x18
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x8Cu, uint8_t(0x1u));  // 00523B97 mov byte ptr [esp+0x8C], 0x01
    if (ua != ub) {  // 00523B9F jz 0x00523BAA
        Push(c, c.eax);  // 00523BA1 push eax
        CallAt(c, 0x002F5E10, 0x00523BA7);  // 00523BA2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00523BA7 add esp, 0x04
    }
    ua = c.ebp; ub = c.edi;
    W8(c.esp + 0x8Cu, uint8_t(0x0u));  // 00523BAC mov byte ptr [esp+0x8C], 0x00
    if (ua == ub) goto loc_00523BE1;  // 00523BB4 jz 0x00523BE1
    c.edx = R32(c.esp + 0x38u);  // 00523BB6 mov edx, [esp+0x38]
    c.ebx = R32(c.esp + 0x30u);  // 00523BBA mov ebx, [esp+0x30]
    c.edi = c.ebp + c.edx * 4;  // 00523BBE lea edi, [ebp+edx*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebp;  // 00523BC4 mov esi, ebp
    if (ua == ub) goto loc_00523BD6;  // 00523BC6 jz 0x00523BD6
loc_00523BC8:
    c.ecx = c.esi;  // 00523BC8 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00523BCF);  // 00523BCA call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00523BCF add esi, 0x04
    if (c.esi != c.edi) goto loc_00523BC8;  // 00523BD4 jnz 0x00523BC8
loc_00523BD6:
    Push(c, c.ebx);  // 00523BD6 push ebx
    CallAt(c, 0x002F5E10, 0x00523BDC);  // 00523BD7 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00523BDC add esp, 0x04
    c.edi = 0u;  // 00523BDF xor edi, edi
loc_00523BE1:
    c.eax = R32(c.esp + 0x48u);  // 00523BE1 mov eax, [esp+0x48]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x8Cu, 0xFFFFFFFFu);  // 00523BE7 mov dword ptr [esp+0x8C], 0xFFFFFFFF
    if (ua != ub) {  // 00523BF2 jz 0x00523BFD
        Push(c, c.eax);  // 00523BF4 push eax
        CallAt(c, 0x002F5E10, 0x00523BFA);  // 00523BF5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00523BFA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x84u);  // 00523BFD mov ecx, [esp+0x84]
    c.edi = Pop(c);  // 00523C04 pop edi
    c.esi = Pop(c);  // 00523C05 pop esi
    c.ebp = Pop(c);  // 00523C06 pop ebp
    W32(c.fs_base, c.ecx);  // 00523C07 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00523C0E pop ebx
    c.esp = c.esp + 0x80u;  // 00523C0F add esp, 0x80
    return Ret(c);  // 00523C15 ret
}

// BroLvl_kasserine_pass_Event2Tank (005251F0): calls DynArray_Resize4_PROLOGUE (5 times), the script interface's GScr_GetVehicleNode ("event2_path_tank", "event2_tank", "event2_path_tank", "targetname"), the script interface's ScrVehNode_GetAngles ("panzeriv", "v_panzeriv_desert"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, DynArray_Resize, ScrField_script_accuracy, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE, DynArray_Resize, the script interface's GScr_GetVehicleNode ("targetname"), the script interface's GScr_GetEntArray ("panzeriv_targets_"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_AttachPath, Scr_Wait, the script interface's GScr_Vehicle_StartPath, Scr_Wait, the script interface's Scr_RandomInt, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_SetTurretTargetEnt, ScrField_Default_2F68C7A5, DynArray_Resize4_PROLOGUE, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0x3B666AE2, 0xFD2768EA, 0x3DCCCCCD, 0x4EF39652, 0x3F800000); sets to 1 the bytes +0x98, +0x94 of an object it holds (the level object for a notify); threads of BroScr_TankInit, BroLvl_kasserine_pass_Event9Lines, BroLvl_kasserine_pass_Event3BigBattle; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event2Tank(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005251F0 push 0xFFFFFFFF
    Push(c, 0x348C9Eu);  // 005251F2 push 0x348C9E
    c.eax = R32(c.fs_base);  // 005251F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005251FD push eax
    W32(c.fs_base, c.esp);  // 005251FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x7Cu;  // 00525205 sub esp, 0x7C
    Push(c, c.ebx);  // 00525208 push ebx
    Push(c, c.ebp);  // 00525209 push ebp
    Push(c, c.esi);  // 0052520A push esi
    Push(c, c.edi);  // 0052520B push edi
    c.ebx = 0u;  // 0052520C xor ebx, ebx
    Push(c, c.ebx);  // 0052520E push ebx
    c.ecx = c.esp + 0x1Cu;  // 0052520F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D5D0, 0x00525218);  // 00525213 call 0x0011D5D0
    Push(c, c.ebx);  // 00525218 push ebx
    c.ecx = c.esp + 0x18u;  // 00525219 lea ecx, [esp+0x18]
    W32(c.esp + 0x98u, c.ebx);  // 0052521D mov [esp+0x98], ebx
    CallAt(c, 0x0011D5D0, 0x00525229);  // 00525224 call 0x0011D5D0
    Push(c, c.ebx);  // 00525229 push ebx
    c.ecx = c.esp + 0x14u;  // 0052522A lea ecx, [esp+0x14]
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 0052522E mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D5D0, 0x0052523B);  // 00525236 call 0x0011D5D0
    W32(c.esp + 0x38u, c.ebx);  // 0052523B mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 0052523F mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 00525243 mov [esp+0x40], ebx
    c.esi = 0x5u;  // 00525247 mov esi, 0x05
    Push(c, c.esi);  // 0052524C push esi
    Push(c, 0x2u);  // 0052524D push 0x02
    c.ecx = c.esp + 0x40u;  // 0052524F lea ecx, [esp+0x40]
    W8(c.esp + 0x9Cu, uint8_t(0x3u));  // 00525253 mov byte ptr [esp+0x9C], 0x03
    CallAt(c, 0x0045CAD0, 0x00525260);  // 0052525B call 0x0045CAD0
    ua = R32(c.esp + 0x40u); ub = 0x2u;
    c.ecx = R32(c.esp + 0x38u);  // 00525265 mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x83EB20u));  // 00525269 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00525271 movss [ecx+0x04], xmm0
    if (ua > ub) {  // 00525276 jbe 0x0052527D
        c.eax = c.ecx + 0x8u;  // 00525278 lea eax, [ecx+0x08]
        goto loc_00525295;  // 0052527B jmp 0x00525295
    }
    Push(c, 0x6u);  // 0052527D push 0x06
    Push(c, 0x3u);  // 0052527F push 0x03
    c.ecx = c.esp + 0x40u;  // 00525281 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CAD0, 0x0052528A);  // 00525285 call 0x0045CAD0
    c.eax = R32(c.esp + 0x38u);  // 0052528A mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x38u);  // 0052528E mov ecx, [esp+0x38]
    c.eax = c.eax + 0x8u;  // 00525292 add eax, 0x08
loc_00525295:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00525295 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 0052529D movss [eax], xmm0
    if (R32(c.esp + 0x40u) > 0x3u) {  // 005252A6 jbe 0x005252AD
        c.eax = c.ecx + 0xCu;  // 005252A8 lea eax, [ecx+0x0C]
        goto loc_005252C5;  // 005252AB jmp 0x005252C5
    }
    Push(c, 0x7u);  // 005252AD push 0x07
    Push(c, 0x4u);  // 005252AF push 0x04
    c.ecx = c.esp + 0x40u;  // 005252B1 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CAD0, 0x005252BA);  // 005252B5 call 0x0045CAD0
    c.eax = R32(c.esp + 0x38u);  // 005252BA mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x38u);  // 005252BE mov ecx, [esp+0x38]
    c.eax = c.eax + 0xCu;  // 005252C2 add eax, 0x0C
loc_005252C5:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 005252C5 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 005252CD movss [eax], xmm0
    if (R32(c.esp + 0x40u) > 0x4u) {  // 005252D6 jbe 0x005252DD
        c.eax = c.ecx + 0x10u;  // 005252D8 lea eax, [ecx+0x10]
        goto loc_005252F4;  // 005252DB jmp 0x005252F4
    }
    Push(c, 0x8u);  // 005252DD push 0x08
    Push(c, c.esi);  // 005252DF push esi
    c.ecx = c.esp + 0x40u;  // 005252E0 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CAD0, 0x005252E9);  // 005252E4 call 0x0045CAD0
    c.eax = R32(c.esp + 0x38u);  // 005252E9 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x38u);  // 005252ED mov ecx, [esp+0x38]
    c.eax = c.eax + 0x10u;  // 005252F1 add eax, 0x10
loc_005252F4:
    LoadSS(c, 0, R32(0x83EB20u));  // 005252F4 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 005252FC movss [eax], xmm0
    if (R32(c.esp + 0x40u) > c.esi) {  // 00525304 jbe 0x0052530B
        c.eax = c.ecx + 0x14u;  // 00525306 lea eax, [ecx+0x14]
        goto loc_0052531F;  // 00525309 jmp 0x0052531F
    }
    Push(c, 0x9u);  // 0052530B push 0x09
    Push(c, 0x6u);  // 0052530D push 0x06
    c.ecx = c.esp + 0x40u;  // 0052530F lea ecx, [esp+0x40]
    CallAt(c, 0x0045CAD0, 0x00525318);  // 00525313 call 0x0045CAD0
    c.eax = R32(c.esp + 0x38u);  // 00525318 mov eax, [esp+0x38]
    c.eax = c.eax + 0x14u;  // 0052531C add eax, 0x14
loc_0052531F:
    c.xmm[0] = X86Xmm{};  // 0052531F xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 00525322 movss [eax], xmm0
    c.eax = R32(0x921DBCu);  // 00525326 mov eax, [0x00921DBC]
    W32(c.eax + 0x930u, c.esi);  // 0052532B mov [eax+0x930], esi
    c.edi = 0x1u;  // 00525331 mov edi, 0x01
    goto loc_00525340;  // 00525336 jmp 0x00525340
loc_00525338:
    c.ebx = 0u;  // 00525338 xor ebx, ebx
    c.ebx = c.ebx;  // 0052533A lea ebx, [ebx]
loc_00525340:
    Push(c, 0x8020C0u);  // 00525340 push 0x8020C0
    c.ecx = c.esp + 0x1Cu;  // 00525345 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011DD20, 0x0052534E);  // 00525349 call 0x0011DD20
    Push(c, c.edi);  // 0052534E push edi
    c.ecx = c.esp + 0x1Cu;  // 0052534F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EC30, 0x00525358);  // 00525353 call 0x0011EC30
    Push(c, 0x800920u);  // 00525358 push 0x800920
    c.ecx = c.esp + 0x18u;  // 0052535D lea ecx, [esp+0x18]
    CallAt(c, 0x0011DD20, 0x00525366);  // 00525361 call 0x0011DD20
    Push(c, c.edi);  // 00525366 push edi
    c.ecx = c.esp + 0x18u;  // 00525367 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EC30, 0x00525370);  // 0052536B call 0x0011EC30
    Push(c, 0x8020C0u);  // 00525370 push 0x8020C0
    c.ecx = c.esp + 0x14u;  // 00525375 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0052537E);  // 00525379 call 0x0011DD20
    Push(c, c.edi);  // 0052537E push edi
    c.ecx = c.esp + 0x14u;  // 0052537F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EC30, 0x00525388);  // 00525383 call 0x0011EC30
    Push(c, 0x82DDA8u);  // 00525388 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0052538D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00525396);  // 00525391 call 0x0011EB50
    Push(c, c.ebx);  // 00525396 push ebx
    Push(c, c.ebx);  // 00525397 push ebx
    c.ecx = c.esp + 0x28u;  // 00525398 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0052539C push ecx
    c.edx = c.esp + 0x24u;  // 0052539D lea edx, [esp+0x24]
    Push(c, c.edx);  // 005253A1 push edx
    W8(c.esp + 0xA4u, uint8_t(0x4u));  // 005253A2 mov byte ptr [esp+0xA4], 0x04
    CallAt(c, R32(0x9221D0u), 0x005253B0);  // 005253AA call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005253B0 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 005253B3 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 005253B7 mov esi, eax
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 005253B9 mov byte ptr [esp+0x94], 0x03
    CallAt(c, 0x0011D640, 0x005253C6);  // 005253C1 call 0x0011D640
    c.eax = 0u;  // 005253C6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(0x1u)) ? 1u : 0u);  // 005253CB setnle al
    if (c.eax != c.ebx) {  // 005253D0 jz 0x00525499
        Push(c, 0x7F755Cu);  // 005253D6 push 0x7F755C
        c.ecx = c.esp + 0x2Cu;  // 005253DB lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x005253E4);  // 005253DF call 0x0011EB50
        Push(c, 0x7FE6F8u);  // 005253E4 push 0x7FE6F8
        c.ecx = c.esp + 0x28u;  // 005253E9 lea ecx, [esp+0x28]
        W8(c.esp + 0x98u, uint8_t(0x5u));  // 005253ED mov byte ptr [esp+0x98], 0x05
        CallAt(c, 0x0011EB50, 0x005253FA);  // 005253F5 call 0x0011EB50
        c.eax = c.esp + 0x74u;  // 005253FA lea eax, [esp+0x74]
        Push(c, c.esi);  // 005253FE push esi
        Push(c, c.eax);  // 005253FF push eax
        W8(c.esp + 0x9Cu, uint8_t(0x6u));  // 00525400 mov byte ptr [esp+0x9C], 0x06
        CallAt(c, R32(0x922AF8u), 0x0052540E);  // 00525408 call [0x00922AF8]
        c.ecx = R32(c.eax);  // 0052540E mov ecx, [eax]
        W32(c.esp + 0x4Cu, c.ecx);  // 00525410 mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00525414 mov edx, [eax+0x04]
        W32(c.esp + 0x50u, c.edx);  // 00525417 mov [esp+0x50], edx
        c.eax = R32(c.eax + 0x8u);  // 0052541B mov eax, [eax+0x08]
        c.ecx = c.esp + 0x88u;  // 0052541E lea ecx, [esp+0x88]
        Push(c, c.esi);  // 00525425 push esi
        Push(c, c.ecx);  // 00525426 push ecx
        W32(c.esp + 0x5Cu, c.eax);  // 00525427 mov [esp+0x5C], eax
        CallAt(c, R32(0x922AF0u), 0x00525431);  // 0052542B call [0x00922AF0]
        c.edx = R32(c.eax);  // 00525431 mov edx, [eax]
        W32(c.esp + 0x60u, c.edx);  // 00525433 mov [esp+0x60], edx
        c.ecx = R32(c.eax + 0x4u);  // 00525437 mov ecx, [eax+0x04]
        W32(c.esp + 0x64u, c.ecx);  // 0052543A mov [esp+0x64], ecx
        c.edx = R32(c.eax + 0x8u);  // 0052543E mov edx, [eax+0x08]
        c.eax = R32(0x921DBCu);  // 00525441 mov eax, [0x00921DBC]
        W32(c.esp + 0x68u, c.edx);  // 00525446 mov [esp+0x68], edx
        c.eax = R32(c.eax + 0x844u);  // 0052544A mov eax, [eax+0x844]
        Push(c, c.eax);  // 00525450 push eax
        c.ecx = c.esp + 0x58u;  // 00525451 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 00525455 push ecx
        c.edx = c.esp + 0x68u;  // 00525456 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0052545A push edx
        c.eax = c.esp + 0x44u;  // 0052545B lea eax, [esp+0x44]
        Push(c, c.eax);  // 0052545F push eax
        c.ecx = c.esp + 0x34u;  // 00525460 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 00525464 push ecx
        c.edx = c.esp + 0x48u;  // 00525465 lea edx, [esp+0x48]
        Push(c, c.edx);  // 00525469 push edx
        CallAt(c, R32(0x9222FCu), 0x00525470);  // 0052546A call [0x009222FC]
        c.esp = c.esp + 0x28u;  // 00525470 add esp, 0x28
        c.ecx = c.esp + 0x24u;  // 00525473 lea ecx, [esp+0x24]
        c.esi = c.eax;  // 00525477 mov esi, eax
        W8(c.esp + 0x94u, uint8_t(0x5u));  // 00525479 mov byte ptr [esp+0x94], 0x05
        CallAt(c, 0x0011D640, 0x00525486);  // 00525481 call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 00525486 lea ecx, [esp+0x28]
        W8(c.esp + 0x94u, uint8_t(0x3u));  // 0052548A mov byte ptr [esp+0x94], 0x03
        CallAt(c, 0x0011D640, 0x00525497);  // 00525492 call 0x0011D640
        goto loc_005254BE;  // 00525497 jmp 0x005254BE
    }
    c.esi = R32(0x921DBCu);  // 00525499 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x890u);  // 0052549F mov eax, [esi+0x890]
    c.esi = c.esi + 0x888u;  // 005254A5 add esi, 0x888
    if (c.eax <= c.ebx) {  // 005254AD jnbe 0x005254BA
        Push(c, 0x4u);  // 005254AF push 0x04
        Push(c, 0x1u);  // 005254B1 push 0x01
        c.ecx = c.esi;  // 005254B3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005254BA);  // 005254B5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005254BA mov esi, [esi]
    c.esi = R32(c.esi);  // 005254BC mov esi, [esi]
loc_005254BE:
    Push(c, c.ecx);  // 005254BE push ecx
    c.eax = c.esp;  // 005254BF mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005254C1 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005254C5 mov [eax], esi
    CallAt(c, 0x00192770, 0x005254CC);  // 005254C7 call 0x00192770
    LoadSS(c, 0, R32(0x83ECE8u));  // 005254CC movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0xCu);  // 005254D4 push 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 005254D6 movss [eax], xmm0
    CallAt(c, R32(0x922928u), 0x005254E0);  // 005254DA call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005254E0 add esp, 0x08
    if (c.eax != c.ebx) {  // 005254E5 jz 0x005254F9
        W32(c.eax, 0x7F5BA0u);  // 005254E7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F0340u);  // 005254ED mov dword ptr [eax+0x04], 0x4F0340
        W32(c.eax + 0x8u, c.esi);  // 005254F4 mov [eax+0x08], esi
        goto loc_005254FB;  // 005254F7 jmp 0x005254FB
    }
    c.eax = 0u;  // 005254F9 xor eax, eax
loc_005254FB:
    Push(c, c.ebx);  // 005254FB push ebx
    Push(c, c.eax);  // 005254FC push eax
    Push(c, c.esi);  // 005254FD push esi
    Push(c, c.ebx);  // 005254FE push ebx
    Push(c, c.ebx);  // 005254FF push ebx
    Push(c, c.ebx);  // 00525500 push ebx
    CallAt(c, R32(0x92216Cu), 0x00525507);  // 00525501 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00525507 add esp, 0x18
    Push(c, 0x922E90u);  // 0052550A push 0x922E90
    Push(c, c.ecx);  // 0052550F push ecx
    c.eax = c.esp;  // 00525510 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00525512 mov [esp+0x3C], esp
    Push(c, 0x166FF0u);  // 00525516 push 0x166FF0
    Push(c, c.ebx);  // 0052551B push ebx
    Push(c, c.ebx);  // 0052551C push ebx
    Push(c, c.ebx);  // 0052551D push ebx
    Push(c, c.ebx);  // 0052551E push ebx
    W32(c.eax, c.esi);  // 0052551F mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00525526);  // 00525521 call 0x0045A7C0
    c.ebx = R32(0x921DBCu);  // 00525526 mov ebx, [0x00921DBC]
    c.eax = R32(c.ebx + 0x890u);  // 0052552C mov eax, [ebx+0x890]
    c.ebx = c.ebx + 0x888u;  // 00525532 add ebx, 0x888
    c.ebp = c.edi - 0x1u;  // 00525538 lea ebp, [edi-0x01]
    c.esp = c.esp + 0x1Cu;  // 0052553B add esp, 0x1C
    if (c.ebp >= c.eax) {  // 00525540 jb 0x00525551
        c.ecx = c.ebp + 0x4u;  // 00525542 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 00525545 push ecx
        c.edx = c.ebp + 0x1u;  // 00525546 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 00525549 push edx
        c.ecx = c.ebx;  // 0052554A mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00525551);  // 0052554C call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00525551 mov eax, [ebx]
    c.eax = c.eax + c.ebp * 4;  // 00525553 lea eax, [eax+ebp*4]
    W32(c.eax, c.esi);  // 00525556 mov [eax], esi
    Push(c, 0x82DDA8u);  // 00525558 push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 0052555D lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00525561 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011EB50, 0x0052556E);  // 00525569 call 0x0011EB50
    Push(c, 0x0u);  // 0052556E push 0x00
    Push(c, 0x0u);  // 00525570 push 0x00
    c.ecx = c.esp + 0x34u;  // 00525572 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00525576 push ecx
    c.edx = c.esp + 0x1Cu;  // 00525577 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0052557B push edx
    W8(c.esp + 0xA4u, uint8_t(0x7u));  // 0052557C mov byte ptr [esp+0xA4], 0x07
    CallAt(c, R32(0x9221D0u), 0x0052558A);  // 00525584 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0052558A add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 0052558D lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.eax);  // 00525591 mov [esp+0x1C], eax
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 00525595 mov byte ptr [esp+0x94], 0x03
    CallAt(c, 0x0011D640, 0x005255A2);  // 0052559D call 0x0011D640
    c.eax = c.edi - 0x1u;  // 005255A2 lea eax, [edi-0x01]
    Push(c, c.eax);  // 005255A5 push eax
    c.eax = c.esp + 0x34u;  // 005255A6 lea eax, [esp+0x34]
    Push(c, 0x8020ACu);  // 005255AA push 0x8020AC
    Push(c, c.eax);  // 005255AF push eax
    CallAt(c, 0x0011A7D0, 0x005255B5);  // 005255B0 call 0x0011A7D0
    Push(c, 0x0u);  // 005255B5 push 0x00
    Push(c, 0x0u);  // 005255B7 push 0x00
    Push(c, 0x0u);  // 005255B9 push 0x00
    Push(c, 0xD786B4Cu);  // 005255BB push 0xD786B4C
    Push(c, c.eax);  // 005255C0 push eax
    W8(c.esp + 0xB4u, uint8_t(0x8u));  // 005255C1 mov byte ptr [esp+0xB4], 0x08
    CallAt(c, R32(0x9221C4u), 0x005255CF);  // 005255C9 call [0x009221C4]
    Push(c, c.esi);  // 005255CF push esi
    c.ebx = c.eax;  // 005255D0 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x005255D7);  // 005255D2 call 0x0011DB20
    c.ebp = c.eax;  // 005255D7 mov ebp, eax
    c.esp = c.esp + 0x24u;  // 005255D9 add esp, 0x24
    if (c.ebp == 0) {  // 005255DE jnz 0x005255E5
        c.ebp = 0x922E94u;  // 005255E0 mov ebp, 0x922E94
    }
    Push(c, 0x3B666AE2u);  // 005255E5 push 0x3B666AE2
    c.ecx = c.ebp;  // 005255EA mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005255F1);  // 005255EC call 0x0011DB70
    if (c.eax == 0) {  // 005255F3 jnz 0x00525602
        Push(c, c.eax);  // 005255F5 push eax
        Push(c, 0x3B666AE2u);  // 005255F6 push 0x3B666AE2
        c.ecx = c.ebp;  // 005255FB mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00525602);  // 005255FD call 0x0011EA10
    }
    c.ecx = c.esp + 0x30u;  // 00525602 lea ecx, [esp+0x30]
    W32(c.eax, c.ebx);  // 00525606 mov [eax], ebx
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 00525608 mov byte ptr [esp+0x94], 0x03
    CallAt(c, 0x0011D640, 0x00525615);  // 00525610 call 0x0011D640
    Push(c, c.esi);  // 00525615 push esi
    CallAt(c, 0x0011DB20, 0x0052561B);  // 00525616 call 0x0011DB20
    c.ebx = c.eax;  // 0052561B mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0052561D add esp, 0x04
    if (c.ebx == 0) {  // 00525622 jnz 0x00525629
        c.ebx = 0x922E94u;  // 00525624 mov ebx, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00525629 push 0xFD2768EA
    c.ecx = c.ebx;  // 0052562E mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00525635);  // 00525630 call 0x0011DB70
    if (c.eax == 0) {  // 00525637 jnz 0x00525647
        Push(c, 0xFFFFFFFFu);  // 00525639 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0052563B push 0xFD2768EA
        c.ecx = c.ebx;  // 00525640 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00525647);  // 00525642 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00525647 mov ecx, [esp+0x1C]
    Push(c, 0x10u);  // 0052564B push 0x10
    W32(c.eax, c.ecx);  // 0052564D mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x00525655);  // 0052564F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00525655 add esp, 0x04
    if (c.eax != 0) {  // 0052565A jz 0x00525672
        W32(c.eax, 0x7F4ADCu);  // 0052565C mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x5211B0u);  // 00525662 mov dword ptr [eax+0x04], 0x5211B0
        W32(c.eax + 0x8u, c.esi);  // 00525669 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0052566C mov byte ptr [eax+0x0C], 0x00
        goto loc_00525674;  // 00525670 jmp 0x00525674
    }
    c.eax = 0u;  // 00525672 xor eax, eax
loc_00525674:
    Push(c, 0x0u);  // 00525674 push 0x00
    Push(c, c.eax);  // 00525676 push eax
    Push(c, c.esi);  // 00525677 push esi
    Push(c, 0x0u);  // 00525678 push 0x00
    Push(c, 0x0u);  // 0052567A push 0x00
    Push(c, 0x0u);  // 0052567C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00525684);  // 0052567E call [0x0092216C]
    c.edx = c.esp + 0x34u;  // 00525684 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00525688 push edx
    Push(c, c.esi);  // 00525689 push esi
    CallAt(c, R32(0x92287Cu), 0x00525690);  // 0052568A call [0x0092287C]
    Push(c, 0x3DCCCCCDu);  // 00525690 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0052569A);  // 00525695 call 0x0011E4F0
    Push(c, c.esi);  // 0052569A push esi
    CallAt(c, R32(0x922880u), 0x005256A1);  // 0052569B call [0x00922880]
    Push(c, 0x0u);  // 005256A1 push 0x00
    CallAt(c, 0x0011E4F0, 0x005256A8);  // 005256A3 call 0x0011E4F0
    Push(c, 0x1388u);  // 005256A8 push 0x1388
    CallAt(c, R32(0x92222Cu), 0x005256B3);  // 005256AD call [0x0092222C]
    c.eax = c.eax + 0x1388u;  // 005256B3 add eax, 0x1388
    Push(c, c.eax);  // 005256B8 push eax
    Push(c, c.esi);  // 005256B9 push esi
    CallAt(c, R32(0x922B94u), 0x005256C0);  // 005256BA call [0x00922B94]
    c.xmm[0] = X86Xmm{};  // 005256C0 xorps xmm0, xmm0
    c.esp = c.esp + 0x38u;  // 005256C3 add esp, 0x38
    if (c.edi == 0x1u) {  // 005256C9 jnz 0x005256F7
        c.eax = R32(0x921DBCu);  // 005256CB mov eax, [0x00921DBC]
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005256D0 movss [esp+0x5C], xmm0
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005256D6 movss [esp+0x60], xmm0
        LoadSS(c, 0, R32(0x83EF08u));  // 005256DC movss xmm0, dword ptr [0x0083EF08]
        c.ecx = c.esp + 0x5Cu;  // 005256E4 lea ecx, [esp+0x5C]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005256E8 movss [esp+0x64], xmm0
        c.eax = R32(c.eax + 0x898u);  // 005256EE mov eax, [eax+0x898]
        Push(c, c.ecx);  // 005256F4 push ecx
        goto loc_00525741;  // 005256F5 jmp 0x00525741
    }
    Push(c, c.esi);  // 005256F7 push esi
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 005256F8 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 005256FE movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00525704 movss [esp+0x74], xmm0
    CallAt(c, 0x0011DB20, 0x0052570F);  // 0052570A call 0x0011DB20
    c.ebx = c.eax;  // 0052570F mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00525711 add esp, 0x04
    if (c.ebx == 0) {  // 00525716 jnz 0x0052571D
        c.ebx = 0x922E94u;  // 00525718 mov ebx, 0x922E94
    }
    Push(c, 0x3B666AE2u);  // 0052571D push 0x3B666AE2
    c.ecx = c.ebx;  // 00525722 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00525729);  // 00525724 call 0x0011DB70
    if (c.eax == 0) {  // 0052572B jnz 0x0052573A
        Push(c, c.eax);  // 0052572D push eax
        Push(c, 0x3B666AE2u);  // 0052572E push 0x3B666AE2
        c.ecx = c.ebx;  // 00525733 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0052573A);  // 00525735 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0052573A mov eax, [eax]
    c.edx = c.esp + 0x68u;  // 0052573C lea edx, [esp+0x68]
    Push(c, c.edx);  // 00525740 push edx
loc_00525741:
    Push(c, c.eax);  // 00525741 push eax
    Push(c, c.esi);  // 00525742 push esi
    CallAt(c, R32(0x9228CCu), 0x00525749);  // 00525743 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 00525749 add esp, 0x0C
    Push(c, c.ecx);  // 0052574C push ecx
    c.eax = c.esp;  // 0052574D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0052574F mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00525753 mov [eax], esi
    CallAt(c, 0x00134E60, 0x0052575A);  // 00525755 call 0x00134E60
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA4u)));  // 0052575A mov al, byte ptr [esp+0xA4]
    c.esp = c.esp + 0x4u;  // 00525761 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 00525766 jz 0x00525792
        if (c.edi >= R32(c.esp + 0x40u)) {  // 0052576C jb 0x0052577F
            c.ecx = c.edi + 0x4u;  // 0052576E lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 00525771 push ecx
            c.edx = c.edi + 0x1u;  // 00525772 lea edx, [edi+0x01]
            Push(c, c.edx);  // 00525775 push edx
            c.ecx = c.esp + 0x40u;  // 00525776 lea ecx, [esp+0x40]
            CallAt(c, 0x0045CAD0, 0x0052577F);  // 0052577A call 0x0045CAD0
        }
        c.eax = R32(c.esp + 0x38u);  // 0052577F mov eax, [esp+0x38]
        c.ecx = R32(c.eax + c.edi * 4);  // 00525783 mov ecx, [eax+edi*4]
        c.eax = c.eax + c.edi * 4;  // 00525786 lea eax, [eax+edi*4]
        Push(c, c.ecx);  // 00525789 push ecx
        CallAt(c, 0x0011E4F0, 0x0052578F);  // 0052578A call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0052578F add esp, 0x04
    }
    c.edi = c.edi + 1u;  // 00525792 inc edi
    if (int32_t(c.edi) <= int32_t(0x5u)) goto loc_00525338;  // 00525796 jle 0x00525338
    c.eax = R32(0x921DBCu);  // 0052579C mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005257A3 jz 0x005257AA
        c.eax = c.eax + 0x4u;  // 005257A5 add eax, 0x04
        goto loc_005257AC;  // 005257A8 jmp 0x005257AC
    }
    c.eax = 0u;  // 005257AA xor eax, eax
loc_005257AC:
    c.eax = R32(c.eax);  // 005257AC mov eax, [eax]
    Push(c, 0x4EF39652u);  // 005257AE push 0x4EF39652
    Push(c, c.eax);  // 005257B3 push eax
    CallAt(c, R32(0x9221A4u), 0x005257BA);  // 005257B4 call [0x009221A4]
    Push(c, 0x3F800000u);  // 005257BA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005257C4);  // 005257BF call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 005257C4 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 005257C9 add esp, 0x0C
    if (c.eax != 0) {  // 005257CE jz 0x005257D5
        c.eax = c.eax + 0x4u;  // 005257D0 add eax, 0x04
        goto loc_005257D7;  // 005257D3 jmp 0x005257D7
    }
    c.eax = 0u;  // 005257D5 xor eax, eax
loc_005257D7:
    c.esi = R32(c.eax);  // 005257D7 mov esi, [eax]
    Push(c, 0xCu);  // 005257D9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005257E1);  // 005257DB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005257E1 add esp, 0x04
    if (c.eax != 0) {  // 005257E6 jz 0x005257FA
        W32(c.eax, 0x7F5BA0u);  // 005257E8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F56D0u);  // 005257EE mov dword ptr [eax+0x04], 0x4F56D0
        W32(c.eax + 0x8u, c.esi);  // 005257F5 mov [eax+0x08], esi
        goto loc_005257FC;  // 005257F8 jmp 0x005257FC
    }
    c.eax = 0u;  // 005257FA xor eax, eax
loc_005257FC:
    Push(c, 0x0u);  // 005257FC push 0x00
    Push(c, c.eax);  // 005257FE push eax
    Push(c, c.esi);  // 005257FF push esi
    Push(c, 0x0u);  // 00525800 push 0x00
    Push(c, 0x0u);  // 00525802 push 0x00
    Push(c, 0x0u);  // 00525804 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052580C);  // 00525806 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0052580C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00525811 add esp, 0x18
    if (c.eax != 0) {  // 00525816 jz 0x0052581D
        c.eax = c.eax + 0x4u;  // 00525818 add eax, 0x04
        goto loc_0052581F;  // 0052581B jmp 0x0052581F
    }
    c.eax = 0u;  // 0052581D xor eax, eax
loc_0052581F:
    c.esi = R32(c.eax);  // 0052581F mov esi, [eax]
    Push(c, 0xCu);  // 00525821 push 0x0C
    CallAt(c, R32(0x922928u), 0x00525829);  // 00525823 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00525829 add esp, 0x04
    if (c.eax != 0) {  // 0052582E jz 0x00525842
        W32(c.eax, 0x7F5BA0u);  // 00525830 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x521F00u);  // 00525836 mov dword ptr [eax+0x04], 0x521F00
        W32(c.eax + 0x8u, c.esi);  // 0052583D mov [eax+0x08], esi
        goto loc_00525844;  // 00525840 jmp 0x00525844
    }
    c.eax = 0u;  // 00525842 xor eax, eax
loc_00525844:
    Push(c, 0x0u);  // 00525844 push 0x00
    Push(c, c.eax);  // 00525846 push eax
    Push(c, c.esi);  // 00525847 push esi
    Push(c, 0x0u);  // 00525848 push 0x00
    Push(c, 0x0u);  // 0052584A push 0x00
    Push(c, 0x0u);  // 0052584C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00525854);  // 0052584E call [0x0092216C]
    c.eax = R32(c.esp + 0x50u);  // 00525854 mov eax, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 00525858 add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0x94u, uint8_t(0x2u));  // 0052585D mov byte ptr [esp+0x94], 0x02
    if (ua != 0) {  // 00525865 jz 0x00525870
        Push(c, c.eax);  // 00525867 push eax
        CallAt(c, 0x002F5E10, 0x0052586D);  // 00525868 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052586D add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 00525870 lea ecx, [esp+0x10]
    W8(c.esp + 0x94u, uint8_t(0x1u));  // 00525874 mov byte ptr [esp+0x94], 0x01
    CallAt(c, 0x0011D640, 0x00525881);  // 0052587C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00525881 lea ecx, [esp+0x14]
    W8(c.esp + 0x94u, uint8_t(0x0u));  // 00525885 mov byte ptr [esp+0x94], 0x00
    CallAt(c, 0x0011D640, 0x00525892);  // 0052588D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00525892 lea ecx, [esp+0x18]
    W32(c.esp + 0x94u, 0xFFFFFFFFu);  // 00525896 mov dword ptr [esp+0x94], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005258A6);  // 005258A1 call 0x0011D640
    c.ecx = R32(c.esp + 0x8Cu);  // 005258A6 mov ecx, [esp+0x8C]
    c.edi = Pop(c);  // 005258AD pop edi
    c.esi = Pop(c);  // 005258AE pop esi
    c.ebp = Pop(c);  // 005258AF pop ebp
    W32(c.fs_base, c.ecx);  // 005258B0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005258B7 pop ebx
    c.esp = c.esp + 0x88u;  // 005258B8 add esp, 0x88
    return Ret(c);  // 005258BE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004F9ED0) { decomp::BroLvl_kasspass_EndOnString_Vehicle_SetSpeed_death(ctx); }
DECOMP_FUNC(005009D0) { decomp::BroLvl_kasserine_pass_ThrowPlayer(ctx); }
DECOMP_FUNC(005021D0) { decomp::BroLvl_kasspass_EndOn_GetEntArray_e4_first_mg_nest_germans_0(ctx); }
DECOMP_FUNC(00514360) { decomp::BroLvl_kasspass_Wait_pass_WaitLoop_513E30_e8_precave_guys(ctx); }
DECOMP_FUNC(0051CD30) { decomp::BroLvl_kasspass_SetEntFlag4000000_ScrIface_Jump9E8_jeep_is_no_longer_in_idle_st(ctx); }
DECOMP_FUNC(0051DE00) { decomp::BroLvl_kasserine_pass_Event3ManTheGun(ctx); }
DECOMP_FUNC(00520850) { decomp::BroLvl_kasspass_Start_pass_Event4SpawnEngineers_Etc(ctx); }
DECOMP_FUNC(00523600) { decomp::BroLvl_kasserine_pass_Event9RandomP38s(ctx); }
DECOMP_FUNC(005251F0) { decomp::BroLvl_kasserine_pass_Event2Tank(ctx); }
