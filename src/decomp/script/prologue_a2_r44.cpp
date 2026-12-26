// script / PROLOGUE mission section, agent 2 round 44: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_prologue_TankTurretFire (00427D50): calls the script interface's Scr_EndOn (2 times), the script interface's GScr_Vehicle_ClearTurretTarget, the script interface's Scr_RandomFloat (2 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), Scr_HashScriptString, ScrField_vehicletype, Scr_HashScriptString, the script interface's GScr_PlaySound ("panzer_turret_fire", "sherman_turret_fire"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, Scr_Wait, ScrField_he5d3774f_IsDefined, ScrField_he5d3774f, ScrField_script_fxid_IsDefined, ScrField_script_fxid, ScrField_script_exploder_IsDefined ("tank_generic"), ScrField_script_exploder, BroScr_Exploder, the script interface's ScrEnt_GetOrigin, Scr_StartThread_ent_vec_f_f_b_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin (2 times), ScrCall_Scr_AnglesToForward, the script interface's Ent_PlaySoundWithNotify, the script interface's GScr_PlaySound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, Scr_WaitTill, the script interface's GScr_Vehicle_FireWeapon, the script interface's GScr_GetTime, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTagAngles ("tag_turret"), the script interface's Scr_AnglesToForward, the script interface's GScr_Vehicle_PushFromPoint, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x24F76131, 0x3F800000, 0x43960000, 0x43C00000, 0xF931A702); sets to 1 the byte +0xA0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_TankTurretFire(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00427D50 push 0xFFFFFFFF
    Push(c, 0x33B998u);  // 00427D52 push 0x33B998
    c.eax = R32(c.fs_base);  // 00427D57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00427D5D push eax
    W32(c.fs_base, c.esp);  // 00427D5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 00427D65 sub esp, 0x68
    Push(c, c.ebx);  // 00427D68 push ebx
    Push(c, c.ebp);  // 00427D69 push ebp
    Push(c, c.esi);  // 00427D6A push esi
    Push(c, c.edi);  // 00427D6B push edi
    c.edi = R32(c.esp + 0x88u);  // 00427D6C mov edi, [esp+0x88]
    Push(c, 0x24F76131u);  // 00427D73 push 0x24F76131
    Push(c, c.edi);  // 00427D78 push edi
    CallAt(c, R32(0x922188u), 0x00427D7F);  // 00427D79 call [0x00922188]
    Push(c, 0x6730AE8u);  // 00427D7F push 0x6730AE8
    Push(c, c.edi);  // 00427D84 push edi
    CallAt(c, R32(0x922188u), 0x00427D8B);  // 00427D85 call [0x00922188]
    Push(c, c.edi);  // 00427D8B push edi
    CallAt(c, R32(0x9228D0u), 0x00427D92);  // 00427D8C call [0x009228D0]
    c.ebp = R32(c.esp + 0xACu);  // 00427D92 mov ebp, [esp+0xAC]
    c.xmm[0] = X86Xmm{};  // 00427D99 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0xA0u);  // 00427D9C mov esi, [esp+0xA0]
    c.esp = c.esp + 0x14u;  // 00427DA3 add esp, 0x14
    W32(c.esp + 0x88u, c.ebp);  // 00427DA6 mov [esp+0x88], ebp
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 00427DAD movss xmm1, dword ptr [esp+0x88]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x922EACu)));  // 00427DBD lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00427DC1 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00427DC7 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00427DCD movss [esp+0x38], xmm0
    if (!EvenParity(ua & ub)) goto loc_00427F58;  // 00427DD3 jnp 0x00427F58
    LoadSS(c, 1, R32(0x83EB20u));  // 00427DD9 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x88u, c.ebp);  // 00427DE1 mov [esp+0x88], ebp
    if (c.xmm[1].f[0] > F(c.esp + 0x88u)) {  // 00427DF0 jbe 0x00427DF9
        c.eax = 0x1u;  // 00427DF2 mov eax, 0x01
        goto loc_00427DFB;  // 00427DF7 jmp 0x00427DFB
    }
    c.eax = 0u;  // 00427DF9 xor eax, eax
loc_00427DFB:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00427DFB cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00427E02 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00427F58;  // 00427E06 jnp 0x00427F58
    x87_push(c, double(F(0x83EB20u)));  // 00427E0C fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00427E12 fsub [esp+0x98]
    FstpF(c, c.esp + 0x98u);  // 00427E19 fstp [esp+0x98]
    c.ebp = R32(c.esp + 0x98u);  // 00427E20 mov ebp, [esp+0x98]
    W32(c.esp + 0x88u, c.ebp);  // 00427E27 mov [esp+0x88], ebp
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 00427E2E movss xmm0, dword ptr [esp+0x88]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EF08u));  // 00427E37 mulss xmm0, [0x0083EF08]
    W32(c.esp + 0x88u, c.ebp);  // 00427E3F mov [esp+0x88], ebp
    x87_push(c, double(F(c.esp + 0x88u)));  // 00427E46 fld [esp+0x88]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00427E4D fadd st0, st0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00427E4F movss [esp+0x10], xmm0
    FstpF(c, c.esp + 0x88u);  // 00427E55 fstp [esp+0x88]
    c.eax = R32(c.esp + 0x88u);  // 00427E5C mov eax, [esp+0x88]
    Push(c, c.eax);  // 00427E63 push eax
    CallAt(c, R32(0x922230u), 0x00427E6A);  // 00427E64 call [0x00922230]
    c.ebx = R32(c.esp + 0x14u);  // 00427E6A mov ebx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00427E6E fsubr [esp+0x9C]
    W32(c.esp + 0x8Cu, c.ebx);  // 00427E75 mov [esp+0x8C], ebx
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 00427E7C movss xmm0, dword ptr [esp+0x8C]
    { uint32_t ea = (uint32_t)(0x83F090u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00427E85 fmul [0x0083F090]
    W32(c.esp + 0x8Cu, c.ebp);  // 00427E8B mov [esp+0x8C], ebp
    FstpF(c, c.esp + 0x18u);  // 00427E92 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x8Cu)));  // 00427E96 fld [esp+0x8C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00427E9D addss xmm0, [esp+0x18]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00427EA3 fadd st0, st0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00427EA5 movss [esp+0x18], xmm0
    FstpF(c, c.esp + 0x8Cu);  // 00427EAB fstp [esp+0x8C]
    c.ecx = R32(c.esp + 0x8Cu);  // 00427EB2 mov ecx, [esp+0x8C]
    Push(c, c.ecx);  // 00427EB9 push ecx
    CallAt(c, R32(0x922230u), 0x00427EC0);  // 00427EBA call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00427EC0 fsubr [esp+0xA0]
    W32(c.esp + 0xA0u, c.ebx);  // 00427EC7 mov [esp+0xA0], ebx
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 00427ECE movss xmm0, dword ptr [esp+0xA0]
    { uint32_t ea = (uint32_t)(0x83F090u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00427ED7 fmul [0x0083F090]
    c.edx = c.esp + 0x5Cu;  // 00427EDD lea edx, [esp+0x5C]
    Push(c, c.esi);  // 00427EE1 push esi
    FstpF(c, c.esp + 0x94u);  // 00427EE2 fstp [esp+0x94]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x94u));  // 00427EE9 addss xmm0, [esp+0x94]
    Push(c, c.edx);  // 00427EF2 push edx
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 00427EF3 movss [esp+0xA8], xmm0
    CallAt(c, R32(0x922B20u), 0x00427F02);  // 00427EFC call [0x00922B20]
    c.ecx = R32(c.eax);  // 00427F02 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00427F04 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00427F07 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00427F0A movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00427F10 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 00427F16 movss xmm0, dword ptr [esp+0xA8]
    W32(c.esp + 0x54u, c.eax);  // 00427F1F mov [esp+0x54], eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00427F23 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 00427F29 movss xmm0, dword ptr [esp+0x54]
    W32(c.esp + 0x4Cu, c.ecx);  // 00427F2F mov [esp+0x4C], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00427F33 mov ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.edx);  // 00427F37 mov [esp+0x50], edx
    c.edx = R32(c.esp + 0x5Cu);  // 00427F3B mov edx, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00427F3F movss [esp+0x60], xmm0
    c.eax = R32(c.esp + 0x60u);  // 00427F45 mov eax, [esp+0x60]
    c.esp = c.esp + 0x10u;  // 00427F49 add esp, 0x10
    W32(c.esp + 0x30u, c.ecx);  // 00427F4C mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 00427F50 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 00427F54 mov [esp+0x38], eax
loc_00427F58:
    c.ecx = c.esp + 0x30u;  // 00427F58 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00427F5C push ecx
    Push(c, c.esi);  // 00427F5D push esi
    Push(c, c.edi);  // 00427F5E push edi
    CallAt(c, R32(0x9228CCu), 0x00427F65);  // 00427F5F call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 00427F65 add esp, 0x0C
    c.eax = 0x3D70A110u;  // 00427F68 mov eax, 0x3D70A110
    Push(c, c.eax);  // 00427F6D push eax
    Push(c, c.ecx);  // 00427F6E push ecx
    c.eax = c.esp;  // 00427F6F mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 00427F71 mov [esp+0xA0], esp
    W32(c.eax, c.edi);  // 00427F78 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00427F7F);  // 00427F7A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00427F7F add esp, 0x08
    c.edx = c.esp + 0x98u;  // 00427F82 lea edx, [esp+0x98]
    Push(c, c.edx);  // 00427F89 push edx
    c.ecx = c.esp + 0x90u;  // 00427F8A lea ecx, [esp+0x90]
    CallAt(c, 0x0011A0D0, 0x00427F96);  // 00427F91 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x98u;  // 00427F99 lea ecx, [esp+0x98]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00427FA0 setnz bl
    CallAt(c, 0x0011D640, 0x00427FA8);  // 00427FA3 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00428474;  // 00427FAA jz 0x00428474
    c.eax = c.esp + 0x98u;  // 00427FB0 lea eax, [esp+0x98]
    Push(c, c.eax);  // 00427FB7 push eax
    c.ecx = c.esp + 0x90u;  // 00427FB8 lea ecx, [esp+0x90]
    CallAt(c, 0x0011A0D0, 0x00427FC4);  // 00427FBF call 0x0011A0D0
    Push(c, c.eax);  // 00427FC4 push eax
    c.ecx = c.esp + 0x14u;  // 00427FC5 lea ecx, [esp+0x14]
    c.ebx = 0u;  // 00427FC9 xor ebx, ebx
    Push(c, c.ecx);  // 00427FCB push ecx
    W32(c.esp + 0x88u, c.ebx);  // 00427FCC mov [esp+0x88], ebx
    CallAt(c, 0x0011D8B0, 0x00427FD8);  // 00427FD3 call 0x0011D8B0
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00427FD8 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00427FDB add esp, 0x08
    c.ecx = c.esp + 0x98u;  // 00427FDE lea ecx, [esp+0x98]
    W32(c.esp + 0x80u, c.ebp);  // 00427FE5 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x00427FF1);  // 00427FEC call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 00427FF1 mov eax, [esp+0x10]
    if (c.eax != 0x2FBCD8EBu) {  // 00427FFA jz 0x00428007
        if (c.eax != 0x953A3119u) goto loc_004284B8;  // 00428001 jnz 0x004284B8
    }
    Push(c, c.ecx);  // 00428007 push ecx
    c.eax = c.esp;  // 00428008 mov eax, esp
    W32(c.esp + 0x9Cu, c.esp);  // 0042800A mov [esp+0x9C], esp
    W32(c.eax, c.edi);  // 00428011 mov [eax], edi
    CallAt(c, 0x0018EC80, 0x00428018);  // 00428013 call 0x0018EC80
    Push(c, c.eax);  // 00428018 push eax
    c.edx = c.esp + 0x1Cu;  // 00428019 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0042801D push edx
    CallAt(c, 0x0011D8B0, 0x00428023);  // 0042801E call 0x0011D8B0
    c.eax = R32(c.esp + 0x20u);  // 00428023 mov eax, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 00428027 add esp, 0x0C
    ua = c.eax; ub = 0x9B9346CEu;
    c.ecx = c.esp + 0x98u;  // 0042802F lea ecx, [esp+0x98]
    if (ua == ub) {  // 00428036 jnz 0x0042805A
        Push(c, 0x7F5F34u);  // 00428038 push 0x7F5F34
        CallAt(c, 0x0011EB50, 0x00428042);  // 0042803D call 0x0011EB50
        Push(c, c.ebx);  // 00428042 push ebx
        Push(c, c.ebx);  // 00428043 push ebx
        Push(c, c.ebx);  // 00428044 push ebx
        c.eax = c.esp + 0xA4u;  // 00428045 lea eax, [esp+0xA4]
        W32(c.esp + 0x8Cu, 0x1u);  // 0042804C mov dword ptr [esp+0x8C], 0x01
        Push(c, c.eax);  // 00428057 push eax
        goto loc_0042807A;  // 00428058 jmp 0x0042807A
    }
    Push(c, 0x7F5F20u);  // 0042805A push 0x7F5F20
    CallAt(c, 0x0011EB50, 0x00428064);  // 0042805F call 0x0011EB50
    Push(c, c.ebx);  // 00428064 push ebx
    Push(c, c.ebx);  // 00428065 push ebx
    Push(c, c.ebx);  // 00428066 push ebx
    c.ecx = c.esp + 0xA4u;  // 00428067 lea ecx, [esp+0xA4]
    W32(c.esp + 0x8Cu, 0x2u);  // 0042806E mov dword ptr [esp+0x8C], 0x02
    Push(c, c.ecx);  // 00428079 push ecx
loc_0042807A:
    Push(c, c.edi);  // 0042807A push edi
    CallAt(c, R32(0x9221DCu), 0x00428081);  // 0042807B call [0x009221DC]
    c.ecx = c.esp + 0xACu;  // 00428081 lea ecx, [esp+0xAC]
    c.esp = c.esp + 0x14u;  // 00428088 add esp, 0x14
    W32(c.esp + 0x80u, c.ebp);  // 0042808B mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x00428097);  // 00428092 call 0x0011D640
    c.edx = c.esp + 0x54u;  // 00428097 lea edx, [esp+0x54]
    Push(c, c.esi);  // 0042809B push esi
    Push(c, c.edx);  // 0042809C push edx
    CallAt(c, R32(0x922B20u), 0x004280A3);  // 0042809D call [0x00922B20]
    c.ecx = R32(c.eax);  // 004280A3 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 004280A5 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 004280A9 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 004280AC mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 004280B0 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x68u;  // 004280B3 lea ecx, [esp+0x68]
    Push(c, c.edi);  // 004280B7 push edi
    Push(c, c.ecx);  // 004280B8 push ecx
    W32(c.esp + 0x60u, c.eax);  // 004280B9 mov [esp+0x60], eax
    CallAt(c, R32(0x922B20u), 0x004280C3);  // 004280BD call [0x00922B20]
    c.edx = R32(c.eax);  // 004280C3 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 004280C5 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004280C9 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 004280CC mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 004280D0 mov edx, [eax+0x08]
    c.eax = c.esp + 0x58u;  // 004280D3 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004280D7 push eax
    c.ecx = c.esp + 0x50u;  // 004280D8 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004280DC push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 004280DD mov [esp+0x5C], edx
    CallAt(c, R32(0x922268u), 0x004280E7);  // 004280E1 call [0x00922268]
    { uint32_t ea = (uint32_t)(0x83ED50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004280E7 fmul [0x0083ED50]
    c.esp = c.esp + 0x18u;  // 004280ED add esp, 0x18
    FstpF(c, c.esp + 0x98u);  // 004280F0 fstp [esp+0x98]
    c.ecx = R32(c.esp + 0x98u);  // 004280F7 mov ecx, [esp+0x98]
    W32(c.esp + 0x98u, c.ecx);  // 004280FE mov [esp+0x98], ecx
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 00428105 movss xmm0, dword ptr [esp+0x98]
    if (c.xmm[0].f[0] > F(0x83EBF8u)) {  // 00428115 jbe 0x0042811E
        c.eax = 0x1u;  // 00428117 mov eax, 0x01
        goto loc_00428120;  // 0042811C jmp 0x00428120
    }
    c.eax = 0u;  // 0042811E xor eax, eax
loc_00428120:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00428120 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0042812B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0042812F jnp 0x0042813A
        Push(c, c.ecx);  // 00428131 push ecx
        CallAt(c, 0x0011E4F0, 0x00428137);  // 00428132 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00428137 add esp, 0x04
    }
    Push(c, c.ebx);  // 0042813A push ebx
    c.ecx = c.esp + 0x8Cu;  // 0042813B lea ecx, [esp+0x8C]
    CallAt(c, 0x0011D5D0, 0x00428147);  // 00428142 call 0x0011D5D0
    Push(c, c.ecx);  // 00428147 push ecx
    W32(c.esp + 0x9Cu, c.esp);  // 00428148 mov [esp+0x9C], esp
    c.eax = c.esp;  // 0042814F mov eax, esp
    c.edx = c.esp + 0x9Cu;  // 00428151 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 00428158 push edx
    W32(c.esp + 0x88u, 0x3u);  // 00428159 mov dword ptr [esp+0x88], 0x03
    W32(c.eax, c.esi);  // 00428164 mov [eax], esi
    CallAt(c, 0x001917A0, 0x0042816B);  // 00428166 call 0x001917A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0042816B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0042816D add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 00428172 push ecx
    c.eax = c.esp;  // 00428173 mov eax, esp
    W32(c.esp + 0x9Cu, c.esp);  // 00428175 mov [esp+0x9C], esp
    W32(c.eax, c.esi);  // 0042817C mov [eax], esi
    if (ua != 0) {  // 0042817E jz 0x00428197
        CallAt(c, 0x00191770, 0x00428185);  // 00428180 call 0x00191770
        c.esp = c.esp + 0x4u;  // 00428185 add esp, 0x04
        Push(c, c.eax);  // 00428188 push eax
        c.ecx = c.esp + 0x8Cu;  // 00428189 lea ecx, [esp+0x8C]
        CallAt(c, 0x0011D600, 0x00428195);  // 00428190 call 0x0011D600
        goto loc_004281E1;  // 00428195 jmp 0x004281E1
    }
    c.eax = c.esp + 0x9Cu;  // 00428197 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 0042819E push eax
    CallAt(c, 0x00197550, 0x004281A4);  // 0042819F call 0x00197550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004281A4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004281A6 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 004281AB jz 0x004281D0
        Push(c, c.ecx);  // 004281AD push ecx
        c.eax = c.esp;  // 004281AE mov eax, esp
        W32(c.esp + 0x9Cu, c.esp);  // 004281B0 mov [esp+0x9C], esp
        W32(c.eax, c.esi);  // 004281B7 mov [eax], esi
        CallAt(c, 0x00197520, 0x004281BE);  // 004281B9 call 0x00197520
        c.esp = c.esp + 0x4u;  // 004281BE add esp, 0x04
        Push(c, c.eax);  // 004281C1 push eax
        c.ecx = c.esp + 0x8Cu;  // 004281C2 lea ecx, [esp+0x8C]
        CallAt(c, 0x0011D600, 0x004281CE);  // 004281C9 call 0x0011D600
        goto loc_004281E1;  // 004281CE jmp 0x004281E1
    }
    Push(c, 0x7F5F10u);  // 004281D0 push 0x7F5F10
    c.ecx = c.esp + 0x8Cu;  // 004281D5 lea ecx, [esp+0x8C]
    CallAt(c, 0x0011DD20, 0x004281E1);  // 004281DC call 0x0011DD20
loc_004281E1:
    Push(c, c.ecx);  // 004281E1 push ecx
    W32(c.esp + 0x9Cu, c.esp);  // 004281E2 mov [esp+0x9C], esp
    c.eax = c.esp;  // 004281E9 mov eax, esp
    c.ecx = c.esp + 0x9Cu;  // 004281EB lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 004281F2 push ecx
    W32(c.eax, c.esi);  // 004281F3 mov [eax], esi
    CallAt(c, 0x0018F450, 0x004281FA);  // 004281F5 call 0x0018F450
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004281FA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004281FC add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004282CE;  // 00428201 jz 0x004282CE
    c.eax = R32(0x921CBCu);  // 00428207 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0042820E jz 0x00428213
        c.ebx = c.eax + 0x4u;  // 00428210 lea ebx, [eax+0x04]
    }
    Push(c, c.ecx);  // 00428213 push ecx
    c.eax = c.esp;  // 00428214 mov eax, esp
    W32(c.esp + 0x9Cu, c.esp);  // 00428216 mov [esp+0x9C], esp
    W32(c.eax, c.esi);  // 0042821D mov [eax], esi
    CallAt(c, 0x0018F410, 0x00428224);  // 0042821F call 0x0018F410
    c.edx = R32(c.eax);  // 00428224 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00428226 add esp, 0x04
    Push(c, c.edx);  // 00428229 push edx
    Push(c, c.ecx);  // 0042822A push ecx
    c.ecx = R32(c.ebx);  // 0042822B mov ecx, [ebx]
    c.eax = c.esp;  // 0042822D mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 0042822F mov [esp+0xA0], esp
    W32(c.eax, c.ecx);  // 00428236 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x0042823D);  // 00428238 call 0x001A9BF0
    c.eax = R32(0x921CBCu);  // 0042823D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00428242 add esp, 0x08
    if (c.eax != 0) {  // 00428247 jz 0x0042824E
        c.ebx = c.eax + 0x4u;  // 00428249 lea ebx, [eax+0x04]
        goto loc_00428250;  // 0042824C jmp 0x00428250
    }
    c.ebx = 0u;  // 0042824E xor ebx, ebx
loc_00428250:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00428250 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x60u;  // 00428258 lea edx, [esp+0x60]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0042825C movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83F11Cu));  // 00428262 movss xmm0, dword ptr [0x0083F11C]
    Push(c, c.esi);  // 0042826A push esi
    Push(c, c.edx);  // 0042826B push edx
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 0042826C mov byte ptr [esp+0xA0], 0x01
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00428274 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x00428280);  // 0042827A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00428280 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00428282 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00428285 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00428288 add esp, 0x08
    W32(c.esp + 0x48u, c.ecx);  // 0042828B mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0042828F mov [esp+0x4C], edx
    c.ecx = c.esp + 0x98u;  // 00428293 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0042829A push ecx
    W32(c.esp + 0x54u, c.eax);  // 0042829B mov [esp+0x54], eax
    c.edx = c.esp + 0x1Cu;  // 0042829F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004282A3 push edx
    c.edx = R32(c.ebx);  // 004282A4 mov edx, [ebx]
    c.eax = c.esp + 0x24u;  // 004282A6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004282AA push eax
    c.ecx = c.esp + 0x54u;  // 004282AB lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004282AF push ecx
    Push(c, c.ecx);  // 004282B0 push ecx
    c.eax = c.esp;  // 004282B1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004282B3 mov [esp+0x34], esp
    Push(c, 0x425700u);  // 004282B7 push 0x425700
    Push(c, 0x0u);  // 004282BC push 0x00
    Push(c, 0x0u);  // 004282BE push 0x00
    Push(c, 0x0u);  // 004282C0 push 0x00
    Push(c, 0x0u);  // 004282C2 push 0x00
    W32(c.eax, c.edx);  // 004282C4 mov [eax], edx
    CallAt(c, 0x0045B080, 0x004282CB);  // 004282C6 call 0x0045B080
    c.esp = c.esp + 0x28u;  // 004282CB add esp, 0x28
loc_004282CE:
    c.eax = c.esp + 0x98u;  // 004282CE lea eax, [esp+0x98]
    Push(c, c.eax);  // 004282D5 push eax
    c.ecx = c.esp + 0x90u;  // 004282D6 lea ecx, [esp+0x90]
    CallAt(c, 0x00119E50, 0x004282E2);  // 004282DD call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x98u;  // 004282E5 lea ecx, [esp+0x98]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004282EC setnz bl
    CallAt(c, 0x0011D640, 0x004282F4);  // 004282EF call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004282F6 jz 0x00428400
        c.ecx = c.esp + 0x98u;  // 004282FC lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 00428303 push ecx
        c.ecx = c.esp + 0x90u;  // 00428304 lea ecx, [esp+0x90]
        CallAt(c, 0x00119E50, 0x00428310);  // 0042830B call 0x00119E50
        Push(c, 0x0u);  // 00428310 push 0x00
        Push(c, 0x0u);  // 00428312 push 0x00
        Push(c, 0x0u);  // 00428314 push 0x00
        Push(c, 0xD786B4Cu);  // 00428316 push 0xD786B4C
        Push(c, c.eax);  // 0042831B push eax
        W8(c.esp + 0x94u, uint8_t(0x4u));  // 0042831C mov byte ptr [esp+0x94], 0x04
        CallAt(c, R32(0x9221C4u), 0x0042832A);  // 00428324 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0042832A add esp, 0x14
        c.ecx = c.esp + 0x98u;  // 0042832D lea ecx, [esp+0x98]
        c.ebx = c.eax;  // 00428334 mov ebx, eax
        W8(c.esp + 0x80u, uint8_t(0x3u));  // 00428336 mov byte ptr [esp+0x80], 0x03
        CallAt(c, 0x0011D640, 0x00428343);  // 0042833E call 0x0011D640
        c.edx = c.esp + 0x60u;  // 00428343 lea edx, [esp+0x60]
        Push(c, c.esi);  // 00428347 push esi
        Push(c, c.edx);  // 00428348 push edx
        CallAt(c, R32(0x922B20u), 0x0042834F);  // 00428349 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0042834F mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00428351 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00428354 mov eax, [eax+0x08]
        W32(c.esp + 0x44u, c.ecx);  // 00428357 mov [esp+0x44], ecx
        c.ecx = c.esp + 0x74u;  // 0042835B lea ecx, [esp+0x74]
        Push(c, c.ebx);  // 0042835F push ebx
        Push(c, c.ecx);  // 00428360 push ecx
        W32(c.esp + 0x50u, c.edx);  // 00428361 mov [esp+0x50], edx
        W32(c.esp + 0x54u, c.eax);  // 00428365 mov [esp+0x54], eax
        CallAt(c, R32(0x922B20u), 0x0042836F);  // 00428369 call [0x00922B20]
        c.edx = R32(c.eax);  // 0042836F mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 00428371 mov ecx, [eax+0x04]
        W32(c.esp + 0x58u, c.edx);  // 00428374 mov [esp+0x58], edx
        c.edx = R32(c.eax + 0x8u);  // 00428378 mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x58u));  // 0042837B movss xmm2, dword ptr [esp+0x58]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x4Cu);  // 00428381 subss xmm2, [esp+0x4C]
        W32(c.esp + 0x5Cu, c.ecx);  // 00428387 mov [esp+0x5C], ecx
        LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 0042838B movss xmm1, dword ptr [esp+0x5C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x50u);  // 00428391 subss xmm1, [esp+0x50]
        c.eax = c.esp + 0x64u;  // 00428397 lea eax, [esp+0x64]
        W32(c.esp + 0x60u, c.edx);  // 0042839B mov [esp+0x60], edx
        LoadSS(c, 0, R32(c.esp + 0x60u));  // 0042839F movss xmm0, dword ptr [esp+0x60]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 004283A5 subss xmm0, [esp+0x54]
        Push(c, c.eax);  // 004283AB push eax
        c.ecx = c.esp + 0x5Cu;  // 004283AC lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 004283B0 push ecx
        W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 004283B1 movss [esp+0x6C], xmm2
        W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 004283B7 movss [esp+0x70], xmm1
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004283BD movss [esp+0x74], xmm0
        CallAt(c, 0x0011A660, 0x004283C8);  // 004283C3 call 0x0011A660
        c.edx = R32(c.esp + 0x60u);  // 004283C8 mov edx, [esp+0x60]
        c.eax = R32(c.esp + 0x64u);  // 004283CC mov eax, [esp+0x64]
        c.ecx = R32(c.esp + 0x68u);  // 004283D0 mov ecx, [esp+0x68]
        Push(c, 0x0u);  // 004283D4 push 0x00
        W32(c.esp + 0x70u, c.edx);  // 004283D6 mov [esp+0x70], edx
        Push(c, 0x0u);  // 004283DA push 0x00
        c.edx = c.esp + 0x74u;  // 004283DC lea edx, [esp+0x74]
        W32(c.esp + 0x78u, c.eax);  // 004283E0 mov [esp+0x78], eax
        Push(c, c.edx);  // 004283E4 push edx
        c.eax = c.esp + 0xACu;  // 004283E5 lea eax, [esp+0xAC]
        Push(c, c.eax);  // 004283EC push eax
        Push(c, c.esi);  // 004283ED push esi
        W32(c.esp + 0x88u, c.ecx);  // 004283EE mov [esp+0x88], ecx
        CallAt(c, R32(0x9221E0u), 0x004283FB);  // 004283F5 call [0x009221E0]
        c.esp = c.esp + 0x2Cu;  // 004283FB add esp, 0x2C
        goto loc_00428418;  // 004283FE jmp 0x00428418
    }
    Push(c, 0x0u);  // 00428400 push 0x00
    Push(c, 0x0u);  // 00428402 push 0x00
    Push(c, 0x0u);  // 00428404 push 0x00
    c.ecx = c.esp + 0x94u;  // 00428406 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0042840D push ecx
    Push(c, c.esi);  // 0042840E push esi
    CallAt(c, R32(0x9221DCu), 0x00428415);  // 0042840F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00428415 add esp, 0x14
loc_00428418:
    if (R32(c.esp + 0x10u) != 0x953A3119u) {  // 00428420 jz 0x0042845F
        c.edx = c.esp + 0x6Cu;  // 00428422 lea edx, [esp+0x6C]
        Push(c, c.esi);  // 00428426 push esi
        Push(c, c.edx);  // 00428427 push edx
        CallAt(c, R32(0x922B20u), 0x0042842E);  // 00428428 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0042842E mov ecx, [eax]
        W32(c.esp + 0x5Cu, c.ecx);  // 00428430 mov [esp+0x5C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00428434 mov edx, [eax+0x04]
        Push(c, 0x3F800000u);  // 00428437 push 0x3F800000
        Push(c, 0x43960000u);  // 0042843C push 0x43960000
        W32(c.esp + 0x68u, c.edx);  // 00428441 mov [esp+0x68], edx
        c.eax = R32(c.eax + 0x8u);  // 00428445 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x64u;  // 00428448 lea ecx, [esp+0x64]
        Push(c, 0x43C00000u);  // 0042844C push 0x43C00000
        Push(c, c.ecx);  // 00428451 push ecx
        W32(c.esp + 0x74u, c.eax);  // 00428452 mov [esp+0x74], eax
        CallAt(c, R32(0x922428u), 0x0042845C);  // 00428456 call [0x00922428]
        c.esp = c.esp + 0x18u;  // 0042845C add esp, 0x18
    }
    c.ecx = c.esp + 0x88u;  // 0042845F lea ecx, [esp+0x88]
    W32(c.esp + 0x80u, c.ebp);  // 00428466 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x00428472);  // 0042846D call 0x0011D640
    goto loc_004284B8;  // 00428472 jmp 0x004284B8
loc_00428474:
    W32(c.esp + 0x98u, c.ebp);  // 00428474 mov [esp+0x98], ebp
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 0042847B movss xmm0, dword ptr [esp+0x98]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0042848B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0042848F jp 0x004284AB
        c.eax = 0x36CA8C2Cu;  // 00428491 mov eax, 0x36CA8C2C
        Push(c, c.eax);  // 00428496 push eax
        Push(c, c.ecx);  // 00428497 push ecx
        c.eax = c.esp;  // 00428498 mov eax, esp
        W32(c.esp + 0xA0u, c.esp);  // 0042849A mov [esp+0xA0], esp
        W32(c.eax, c.edi);  // 004284A1 mov [eax], edi
        CallAt(c, 0x0011E570, 0x004284A8);  // 004284A3 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004284A8 add esp, 0x08
    }
    Push(c, c.edi);  // 004284AB push edi
    CallAt(c, R32(0x9228D4u), 0x004284B2);  // 004284AC call [0x009228D4]
    c.esp = c.esp + 0x4u;  // 004284B2 add esp, 0x04
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004284B5 or ebp, 0xFFFFFFFF
loc_004284B8:
    CallAt(c, R32(0x9223C4u), 0x004284BE);  // 004284B8 call [0x009223C4]
    Push(c, c.edi);  // 004284BE push edi
    c.ebx = c.eax;  // 004284BF mov ebx, eax
    CallAt(c, 0x0011DB20, 0x004284C6);  // 004284C1 call 0x0011DB20
    c.esi = c.eax;  // 004284C6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004284C8 add esp, 0x04
    if (c.esi == 0) {  // 004284CD jnz 0x004284D4
        c.esi = 0x922E94u;  // 004284CF mov esi, 0x922E94
    }
    Push(c, 0xB6525DFu);  // 004284D4 push 0xB6525DF
    c.ecx = c.esi;  // 004284D9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004284E0);  // 004284DB call 0x0011DB70
    if (c.eax == 0) {  // 004284E2 jnz 0x004284F6
        c.eax = R32(0x922EC0u);  // 004284E4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004284E9 push eax
        Push(c, 0xB6525DFu);  // 004284EA push 0xB6525DF
        c.ecx = c.esi;  // 004284EF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004284F6);  // 004284F1 call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 004284F6 mov [eax], ebx
    LoadSS(c, 0, R32(0x922EB8u));  // 004284F8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x838A48u);  // 00428500 push 0x838A48
    c.ecx = c.esp + 0x9Cu;  // 00428505 lea ecx, [esp+0x9C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0042850C movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00428512 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00428518 movss [esp+0x30], xmm0
    CallAt(c, 0x0011EB50, 0x00428523);  // 0042851E call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00428523 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x98u;  // 0042852B lea edx, [esp+0x98]
    Push(c, c.edx);  // 00428532 push edx
    c.eax = c.esp + 0x40u;  // 00428533 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00428537 push eax
    Push(c, c.edi);  // 00428538 push edi
    W32(c.esp + 0x8Cu, 0x5u);  // 00428539 mov dword ptr [esp+0x8C], 0x05
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00428544 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0042854A movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00428550 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x0042855C);  // 00428556 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 0042855C mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00428560 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00428564 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 0042856C mov eax, [esp+0x50]
    W32(c.esp + 0x60u, c.ecx);  // 00428570 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x60u;  // 00428574 lea ecx, [esp+0x60]
    W32(c.esp + 0x64u, c.edx);  // 00428578 mov [esp+0x64], edx
    Push(c, c.ecx);  // 0042857C push ecx
    c.edx = c.esp + 0x58u;  // 0042857D lea edx, [esp+0x58]
    Push(c, c.edx);  // 00428581 push edx
    W32(c.esp + 0x70u, c.eax);  // 00428582 mov [esp+0x70], eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00428586 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0042858C movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00428592 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922290u), 0x0042859E);  // 00428598 call [0x00922290]
    c.ecx = R32(c.esp + 0x60u);  // 0042859E mov ecx, [esp+0x60]
    c.eax = R32(c.esp + 0x5Cu);  // 004285A2 mov eax, [esp+0x5C]
    c.edx = R32(c.esp + 0x64u);  // 004285A6 mov edx, [esp+0x64]
    W32(c.esp + 0x3Cu, c.ecx);  // 004285AA mov [esp+0x3C], ecx
    c.esp = c.esp + 0x14u;  // 004285AE add esp, 0x14
    c.ecx = c.esp + 0x98u;  // 004285B1 lea ecx, [esp+0x98]
    W32(c.esp + 0x24u, c.eax);  // 004285B8 mov [esp+0x24], eax
    W32(c.esp + 0x2Cu, c.edx);  // 004285BC mov [esp+0x2C], edx
    W32(c.esp + 0x80u, c.ebp);  // 004285C0 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x004285CC);  // 004285C7 call 0x0011D640
    LoadSS(c, 0, R32(0x83EB90u));  // 004285CC movss xmm0, dword ptr [0x0083EB90]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 004285D4 movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004285DA mulss xmm1, xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 004285DE movss [esp+0x48], xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004285E4 movss xmm1, dword ptr [esp+0x28]
    c.eax = R32(c.esp + 0x48u);  // 004285EA mov eax, [esp+0x48]
    Push(c, 0x0u);  // 004285EE push 0x00
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004285F0 mulss xmm1, xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 004285F4 movss [esp+0x50], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 004285FA movss xmm1, dword ptr [esp+0x30]
    c.ecx = R32(c.esp + 0x50u);  // 00428600 mov ecx, [esp+0x50]
    Push(c, 0x0u);  // 00428604 push 0x00
    W32(c.esp + 0x2Cu, c.eax);  // 00428606 mov [esp+0x2C], eax
    Push(c, 0x3F800000u);  // 0042860A push 0x3F800000
    c.eax = c.esp + 0x30u;  // 0042860F lea eax, [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00428613 mulss xmm1, xmm0
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00428617 movss [esp+0x5C], xmm1
    c.edx = R32(c.esp + 0x5Cu);  // 0042861D mov edx, [esp+0x5C]
    Push(c, c.eax);  // 00428621 push eax
    Push(c, c.edi);  // 00428622 push edi
    W32(c.esp + 0x3Cu, c.ecx);  // 00428623 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 00428627 mov [esp+0x40], edx
    CallAt(c, R32(0x922898u), 0x00428631);  // 0042862B call [0x00922898]
    c.esi = R32(c.esp + 0xA4u);  // 00428631 mov esi, [esp+0xA4]
    LoadSS(c, 0, R32(0x922EACu));  // 00428638 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x14u;  // 00428640 add esp, 0x14
    W32(c.esp + 0x98u, c.esi);  // 00428643 mov [esp+0x98], esi
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 0042864A movss xmm1, dword ptr [esp+0x98]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00428656 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004286A0;  // 0042865A jnp 0x004286A0
    c.ecx = R32(c.esp + 0x94u);  // 0042865C mov ecx, [esp+0x94]
    W32(c.esp + 0x98u, c.ecx);  // 00428663 mov [esp+0x98], ecx
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 0042866A movss xmm1, dword ptr [esp+0x98]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00428676 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004286A0;  // 0042867A jnp 0x004286A0
    Push(c, c.ecx);  // 0042867C push ecx
    CallAt(c, R32(0x922230u), 0x00428683);  // 0042867D call [0x00922230]
    W32(c.esp + 0x9Cu, c.esi);  // 00428683 mov [esp+0x9C], esi
    x87_push(c, double(F(c.esp + 0x9Cu)));  // 0042868A fld [esp+0x9C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00428691 fadd st0, st1
    FstpF(c, c.esp);  // 00428693 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00428696 fstp st0
    CallAt(c, 0x0011E4F0, 0x0042869D);  // 00428698 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0042869D add esp, 0x04
loc_004286A0:
    Push(c, 0xF931A702u);  // 004286A0 push 0xF931A702
    Push(c, c.edi);  // 004286A5 push edi
    CallAt(c, R32(0x9221A4u), 0x004286AC);  // 004286A6 call [0x009221A4]
    c.ecx = R32(c.esp + 0x80u);  // 004286AC mov ecx, [esp+0x80]
    c.esp = c.esp + 0x8u;  // 004286B3 add esp, 0x08
    c.edi = Pop(c);  // 004286B6 pop edi
    c.esi = Pop(c);  // 004286B7 pop esi
    c.ebp = Pop(c);  // 004286B8 pop ebp
    W32(c.fs_base, c.ecx);  // 004286B9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004286C0 pop ebx
    c.esp = c.esp + 0x74u;  // 004286C1 add esp, 0x74
    return Ret(c);  // 004286C4 ret
}

// BroLvl_prologue_Event2Battle (0042AF40): calls Scr_GetEntArray ("event2_axis_group1"), DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize ("jl537"), ScrCall_ScrEnt_GetTarget, DynArray_Resize ("jl530"), ScrCall_ScrEnt_GetTarget, DynArray_Resize, the script interface's ScrEnt_SetScriptNoteworthy, DynArray_Resize ("event2_axis_forward"), the script interface's ScrEnt_SetTarget, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("sometimes", "event2_allies_group1"), Scr_Wait, Scr_GetEntArray ("event2_allies_group1"), DynArray_Resize, the script interface's GScr_IsAI, DynArray_Resize, DynArray_PushBack, DynArray_Resize, the script interface's ScrEnt_SetOrigin, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, the script interface's ScrEnt_SetTarget, the script interface's GScr_GetEntArray ("event2_sherman1"), Scr_WaitTill, Scr_Wait, DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize ("jl537"), ScrCall_ScrEnt_GetTarget, DynArray_Resize ("jl530"), ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, the script interface's ScrEnt_SetTarget, DynArray_Resize, the script interface's ScrEnt_SetOrigin, DynArray_Resize ("event2_allies_forward"), the script interface's ScrEnt_SetTarget, Scr_Free (3 times); sets to 1 the bytes +0x80, +0x13, +0x13 of an object it holds (the level object for a notify); threads of BroScr_SpawnerGroupManagerCall_3; in an SEH frame, its script strings released
void BroLvl_prologue_Event2Battle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042AF40 push 0xFFFFFFFF
    Push(c, 0x33BCB0u);  // 0042AF42 push 0x33BCB0
    c.eax = R32(c.fs_base);  // 0042AF47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042AF4D push eax
    W32(c.fs_base, c.esp);  // 0042AF4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0042AF55 sub esp, 0x58
    Push(c, c.ebx);  // 0042AF58 push ebx
    Push(c, c.ebp);  // 0042AF59 push ebp
    Push(c, c.esi);  // 0042AF5A push esi
    c.esi = 0u;  // 0042AF5B xor esi, esi
    c.ebx = 0u;  // 0042AF5D xor ebx, ebx
    W32(c.esp + 0x10u, c.ebx);  // 0042AF5F mov [esp+0x10], ebx
    Push(c, c.edi);  // 0042AF63 push edi
    W32(c.esp + 0x2Cu, c.esi);  // 0042AF64 mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 0042AF68 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 0042AF6C mov [esp+0x34], esi
    Push(c, 0x7F5CBCu);  // 0042AF70 push 0x7F5CBC
    c.ecx = c.esp + 0x1Cu;  // 0042AF75 lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0042AF79 mov [esp+0x74], esi
    CallAt(c, 0x0011EB50, 0x0042AF82);  // 0042AF7D call 0x0011EB50
    Push(c, c.esi);  // 0042AF82 push esi
    c.ecx = c.esp + 0x30u;  // 0042AF83 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0042AF87 push ecx
    c.eax = 0x2D36ED4Eu;  // 0042AF88 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0042AF8D push eax
    c.edx = c.esp + 0x24u;  // 0042AF8E lea edx, [esp+0x24]
    Push(c, c.edx);  // 0042AF92 push edx
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 0042AF93 mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0011F5D0, 0x0042AFA0);  // 0042AF9B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0042AFA0 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0042AFA3 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0042AFA7 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0042AFB0);  // 0042AFAB call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0042AFB0 mov ecx, [esp+0x34]
    c.eax = 0u;  // 0042AFB4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 0042AFB8 setnle al
    if (c.eax == c.esi) goto loc_0042B1C2;  // 0042AFBD jz 0x0042B1C2
    c.edi = 0u;  // 0042AFC3 xor edi, edi
    c.esi = 0x1u;  // 0042AFC5 mov esi, 0x01
    c.ebx = c.ebx;  // 0042AFCA lea ebx, [ebx]
loc_0042AFD0:
    c.ebp = c.esi - 0x1u;  // 0042AFD0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0042AFD5 jnb 0x0042AFE0
        c.eax = R32(c.esp + 0x2Cu);  // 0042AFD7 mov eax, [esp+0x2C]
        c.ecx = c.edi + c.eax * 1;  // 0042AFDB lea ecx, [edi+eax*1]
        goto loc_0042AFF5;  // 0042AFDE jmp 0x0042AFF5
    }
    c.ecx = c.esi + 0x3u;  // 0042AFE0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042AFE3 push ecx
    Push(c, c.esi);  // 0042AFE4 push esi
    c.ecx = c.esp + 0x34u;  // 0042AFE5 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042AFEE);  // 0042AFE9 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0042AFEE mov edx, [esp+0x2C]
    c.ecx = c.edi + c.edx * 1;  // 0042AFF2 lea ecx, [edi+edx*1]
loc_0042AFF5:
    c.eax = c.esp + 0x20u;  // 0042AFF5 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0042AFF9 push eax
    CallAt(c, 0x00119E50, 0x0042AFFF);  // 0042AFFA call 0x00119E50
    Push(c, 0x7F620Cu);  // 0042AFFF push 0x7F620C
    c.ebx = c.ebx | 0x1u;  // 0042B004 or ebx, 0x01
    Push(c, c.eax);  // 0042B007 push eax
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 0042B008 mov byte ptr [esp+0x78], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 0042B00D mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0042B016);  // 0042B011 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0042B016 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0042B070;  // 0042B01B jz 0x0042B070
    if (c.ebp < R32(c.esp + 0x34u)) {  // 0042B021 jnb 0x0042B02B
        c.ecx = R32(c.esp + 0x2Cu);  // 0042B023 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.edi;  // 0042B027 add ecx, edi
        goto loc_0042B040;  // 0042B029 jmp 0x0042B040
    }
    c.edx = c.esi + 0x3u;  // 0042B02B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042B02E push edx
    Push(c, c.esi);  // 0042B02F push esi
    c.ecx = c.esp + 0x34u;  // 0042B030 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042B039);  // 0042B034 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0042B039 mov eax, [esp+0x2C]
    c.ecx = c.edi + c.eax * 1;  // 0042B03D lea ecx, [edi+eax*1]
loc_0042B040:
    c.edx = c.esp + 0x1Cu;  // 0042B040 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0042B044 push edx
    CallAt(c, 0x00119E50, 0x0042B04A);  // 0042B045 call 0x00119E50
    Push(c, 0x7F6204u);  // 0042B04A push 0x7F6204
    c.ebx = c.ebx | 0x2u;  // 0042B04F or ebx, 0x02
    Push(c, c.eax);  // 0042B052 push eax
    W32(c.esp + 0x78u, 0x3u);  // 0042B053 mov dword ptr [esp+0x78], 0x03
    W32(c.esp + 0x1Cu, c.ebx);  // 0042B05B mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0042B064);  // 0042B05F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0042B064 add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0042B069 mov byte ptr [esp+0x13], 0x00
    if (ua != 0) goto loc_0042B075;  // 0042B06E jnz 0x0042B075
loc_0042B070:
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0042B070 mov byte ptr [esp+0x13], 0x01
loc_0042B075:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x70u, 0x2u);  // 0042B078 mov dword ptr [esp+0x70], 0x02
    if ((ua & ub) != 0) {  // 0042B080 jz 0x0042B092
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0042B082 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 0042B085 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.ebx);  // 0042B089 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0042B092);  // 0042B08D call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x70u, 0x0u);  // 0042B095 mov dword ptr [esp+0x70], 0x00
    if ((ua & ub) != 0) {  // 0042B09D jz 0x0042B0AF
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 0042B09F and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x20u;  // 0042B0A2 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.ebx);  // 0042B0A6 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0042B0AF);  // 0042B0AA call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0042B0AF mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0042B1A8;  // 0042B0B5 jz 0x0042B1A8
    if (c.ebp < R32(c.esp + 0x34u)) {  // 0042B0BF jnb 0x0042B0CA
        c.eax = R32(c.esp + 0x2Cu);  // 0042B0C1 mov eax, [esp+0x2C]
        c.ecx = c.edi + c.eax * 1;  // 0042B0C5 lea ecx, [edi+eax*1]
        goto loc_0042B0DF;  // 0042B0C8 jmp 0x0042B0DF
    }
    c.ecx = c.esi + 0x3u;  // 0042B0CA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042B0CD push ecx
    Push(c, c.esi);  // 0042B0CE push esi
    c.ecx = c.esp + 0x34u;  // 0042B0CF lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042B0D8);  // 0042B0D3 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0042B0D8 mov edx, [esp+0x2C]
    c.ecx = c.edi + c.edx * 1;  // 0042B0DC lea ecx, [edi+edx*1]
loc_0042B0DF:
    c.eax = c.esp + 0x24u;  // 0042B0DF lea eax, [esp+0x24]
    Push(c, c.eax);  // 0042B0E3 push eax
    CallAt(c, 0x00119E50, 0x0042B0E9);  // 0042B0E4 call 0x00119E50
    c.ebx = c.eax;  // 0042B0E9 mov ebx, eax
    ua = c.ebp; ub = R32(c.esp + 0x34u);
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 0042B0EF mov byte ptr [esp+0x70], 0x04
    if (ua < ub) {  // 0042B0F4 jnb 0x0042B0FF
        c.ecx = R32(c.esp + 0x2Cu);  // 0042B0F6 mov ecx, [esp+0x2C]
        c.ebp = c.edi + c.ecx * 1;  // 0042B0FA lea ebp, [edi+ecx*1]
        goto loc_0042B114;  // 0042B0FD jmp 0x0042B114
    }
    c.edx = c.esi + 0x3u;  // 0042B0FF lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042B102 push edx
    Push(c, c.esi);  // 0042B103 push esi
    c.ecx = c.esp + 0x34u;  // 0042B104 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042B10D);  // 0042B108 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0042B10D mov eax, [esp+0x2C]
    c.ebp = c.edi + c.eax * 1;  // 0042B111 lea ebp, [edi+eax*1]
loc_0042B114:
    Push(c, c.ecx);  // 0042B114 push ecx
    c.ecx = c.esp;  // 0042B115 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0042B117 mov [esp+0x2C], esp
    Push(c, c.ebx);  // 0042B11B push ebx
    CallAt(c, 0x0011D5E0, 0x0042B121);  // 0042B11C call 0x0011D5E0
    c.ecx = R32(c.ebp);  // 0042B121 mov ecx, [ebp]
    Push(c, c.ecx);  // 0042B124 push ecx
    CallAt(c, R32(0x922C2Cu), 0x0042B12B);  // 0042B125 call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 0042B12B add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0042B12E lea ecx, [esp+0x24]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 0042B132 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x0042B13C);  // 0042B137 call 0x0011D640
    Push(c, 0x7F61F0u);  // 0042B13C push 0x7F61F0
    c.ecx = c.esp + 0x1Cu;  // 0042B141 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0042B14A);  // 0042B145 call 0x0011EB50
    c.ecx = R32(c.esp + 0x34u);  // 0042B14A mov ecx, [esp+0x34]
    c.eax = c.esi - 0x1u;  // 0042B14E lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 0042B153 mov byte ptr [esp+0x70], 0x05
    if (ua < ub) {  // 0042B158 jnb 0x0042B163
        c.edx = R32(c.esp + 0x2Cu);  // 0042B15A mov edx, [esp+0x2C]
        c.ebp = c.edi + c.edx * 1;  // 0042B15E lea ebp, [edi+edx*1]
        goto loc_0042B178;  // 0042B161 jmp 0x0042B178
    }
    c.eax = c.esi + 0x3u;  // 0042B163 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0042B166 push eax
    Push(c, c.esi);  // 0042B167 push esi
    c.ecx = c.esp + 0x34u;  // 0042B168 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042B171);  // 0042B16C call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 0042B171 mov ecx, [esp+0x2C]
    c.ebp = c.edi + c.ecx * 1;  // 0042B175 lea ebp, [edi+ecx*1]
loc_0042B178:
    Push(c, c.ecx);  // 0042B178 push ecx
    c.edx = c.esp + 0x1Cu;  // 0042B179 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 0042B17D mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0042B17F mov [esp+0x2C], esp
    Push(c, c.edx);  // 0042B183 push edx
    CallAt(c, 0x0011D5E0, 0x0042B189);  // 0042B184 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 0042B189 mov eax, [ebp]
    Push(c, c.eax);  // 0042B18C push eax
    CallAt(c, R32(0x922B4Cu), 0x0042B193);  // 0042B18D call [0x00922B4C]
    c.esp = c.esp + 0x8u;  // 0042B193 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0042B196 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 0042B19A mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x0042B1A4);  // 0042B19F call 0x0011D640
    c.ebx = R32(c.esp + 0x14u);  // 0042B1A4 mov ebx, [esp+0x14]
loc_0042B1A8:
    c.ecx = R32(c.esp + 0x34u);  // 0042B1A8 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 0042B1AC inc esi
    c.eax = 0u;  // 0042B1AD xor eax, eax
    c.edi = c.edi + 0x4u;  // 0042B1AF add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0042B1B2 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0042B1B7 setl al
    if (c.eax != 0) goto loc_0042AFD0;  // 0042B1BC jnz 0x0042AFD0
loc_0042B1C2:
    c.eax = R32(0x921CBCu);  // 0042B1C2 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0042B1C9 jz 0x0042B1D0
        c.eax = c.eax + 0x4u;  // 0042B1CB add eax, 0x04
        goto loc_0042B1D2;  // 0042B1CE jmp 0x0042B1D2
    }
    c.eax = 0u;  // 0042B1D0 xor eax, eax
loc_0042B1D2:
    c.esi = R32(c.eax);  // 0042B1D2 mov esi, [eax]
    Push(c, 0xCu);  // 0042B1D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0042B1DC);  // 0042B1D6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042B1DC add esp, 0x04
    if (c.eax != 0) {  // 0042B1E1 jz 0x0042B1F5
        W32(c.eax, 0x7F5BA0u);  // 0042B1E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x424410u);  // 0042B1E9 mov dword ptr [eax+0x04], 0x424410
        W32(c.eax + 0x8u, c.esi);  // 0042B1F0 mov [eax+0x08], esi
        goto loc_0042B1F7;  // 0042B1F3 jmp 0x0042B1F7
    }
    c.eax = 0u;  // 0042B1F5 xor eax, eax
loc_0042B1F7:
    Push(c, 0x0u);  // 0042B1F7 push 0x00
    Push(c, c.eax);  // 0042B1F9 push eax
    Push(c, c.esi);  // 0042B1FA push esi
    Push(c, 0x0u);  // 0042B1FB push 0x00
    Push(c, 0x0u);  // 0042B1FD push 0x00
    Push(c, 0x0u);  // 0042B1FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042B207);  // 0042B201 call [0x0092216C]
    c.edi = R32(0x921CBCu);  // 0042B207 mov edi, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0042B20D add esp, 0x18
    if (c.edi != 0) {  // 0042B212 jz 0x0042B219
        c.edi = c.edi + 0x4u;  // 0042B214 add edi, 0x04
        goto loc_0042B21B;  // 0042B217 jmp 0x0042B21B
    }
    c.edi = 0u;  // 0042B219 xor edi, edi
loc_0042B21B:
    Push(c, 0x7F5CD0u);  // 0042B21B push 0x7F5CD0
    c.ecx = c.esp + 0x24u;  // 0042B220 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0042B229);  // 0042B224 call 0x0011EB50
    c.esi = c.eax;  // 0042B229 mov esi, eax
    SetLow8(c.ebx, 0x6u);  // 0042B22B mov bl, 0x06
    Push(c, 0x7F61D8u);  // 0042B22D push 0x7F61D8
    c.ecx = c.esp + 0x28u;  // 0042B232 lea ecx, [esp+0x28]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0042B236 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011EB50, 0x0042B23F);  // 0042B23A call 0x0011EB50
    Push(c, c.esi);  // 0042B23F push esi
    Push(c, 0x922E90u);  // 0042B240 push 0x922E90
    Push(c, 0x922EBCu);  // 0042B245 push 0x922EBC
    Push(c, 0x922E90u);  // 0042B24A push 0x922E90
    Push(c, c.eax);  // 0042B24F push eax
    Push(c, c.ecx);  // 0042B250 push ecx
    c.ecx = R32(c.edi);  // 0042B251 mov ecx, [edi]
    c.eax = c.esp;  // 0042B253 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0042B255 mov [esp+0x40], esp
    Push(c, 0x159530u);  // 0042B259 push 0x159530
    c.ebp = 0u;  // 0042B25E xor ebp, ebp
    Push(c, c.ebp);  // 0042B260 push ebp
    Push(c, c.ebp);  // 0042B261 push ebp
    Push(c, c.ebp);  // 0042B262 push ebp
    Push(c, c.ebp);  // 0042B263 push ebp
    W8(c.esp + 0x9Cu, uint8_t(0x7u));  // 0042B264 mov byte ptr [esp+0x9C], 0x07
    W32(c.eax, c.ecx);  // 0042B26C mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x0042B273);  // 0042B26E call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 0042B273 add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 0042B276 lea ecx, [esp+0x24]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0042B27A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0042B283);  // 0042B27E call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0042B283 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 0042B287 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x0042B291);  // 0042B28C call 0x0011D640
    Push(c, 0x3E800000u);  // 0042B291 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0042B29B);  // 0042B296 call 0x0011E4F0
    LoadSS(c, 0, R32(0x7F61D4u));  // 0042B29B movss xmm0, dword ptr [0x007F61D4]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0042B2A3 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F61D0u));  // 0042B2A9 movss xmm0, dword ptr [0x007F61D0]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0042B2B1 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83ECDCu));  // 0042B2B7 movss xmm0, dword ptr [0x0083ECDC]
    c.esp = c.esp + 0x4u;  // 0042B2BF add esp, 0x04
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0042B2C2 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.ebp);  // 0042B2C8 mov [esp+0x50], ebp
    W32(c.esp + 0x54u, c.ebp);  // 0042B2CC mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 0042B2D0 mov [esp+0x58], ebp
    W32(c.esp + 0x38u, c.ebp);  // 0042B2D4 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 0042B2D8 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 0042B2DC mov [esp+0x40], ebp
    Push(c, 0x7F61D8u);  // 0042B2E0 push 0x7F61D8
    c.ecx = c.esp + 0x1Cu;  // 0042B2E5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 0042B2E9 mov byte ptr [esp+0x74], 0x09
    CallAt(c, 0x0011EB50, 0x0042B2F3);  // 0042B2EE call 0x0011EB50
    Push(c, c.ebp);  // 0042B2F3 push ebp
    c.edx = c.esp + 0x54u;  // 0042B2F4 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0042B2F8 push edx
    c.eax = 0x2D36ED4Eu;  // 0042B2F9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0042B2FE push eax
    c.eax = c.esp + 0x24u;  // 0042B2FF lea eax, [esp+0x24]
    Push(c, c.eax);  // 0042B303 push eax
    W8(c.esp + 0x80u, uint8_t(0xAu));  // 0042B304 mov byte ptr [esp+0x80], 0x0A
    CallAt(c, 0x0011F5D0, 0x0042B311);  // 0042B30C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0042B311 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0042B314 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 0042B318 mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D640, 0x0042B322);  // 0042B31D call 0x0011D640
    c.eax = R32(c.esp + 0x58u);  // 0042B322 mov eax, [esp+0x58]
    c.ecx = 0u;  // 0042B326 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0042B32A setnle cl
    if (c.ecx == c.ebp) goto loc_0042B3B9;  // 0042B32F jz 0x0042B3B9
    c.edi = 0u;  // 0042B335 xor edi, edi
    c.esi = 0x1u;  // 0042B337 mov esi, 0x01
    c.esp = c.esp;  // 0042B33C lea esp, [esp]
loc_0042B340:
    c.ebx = c.esi - 0x1u;  // 0042B340 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0042B345 jnb 0x0042B350
        c.ecx = R32(c.esp + 0x50u);  // 0042B347 mov ecx, [esp+0x50]
        c.eax = c.edi + c.ecx * 1;  // 0042B34B lea eax, [edi+ecx*1]
        goto loc_0042B364;  // 0042B34E jmp 0x0042B364
    }
    c.edx = c.esi + 0x3u;  // 0042B350 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042B353 push edx
    Push(c, c.esi);  // 0042B354 push esi
    c.ecx = c.esp + 0x58u;  // 0042B355 lea ecx, [esp+0x58]
    CallAt(c, 0x00015A90, 0x0042B35E);  // 0042B359 call 0x00015A90
    c.eax = R32(c.esp + 0x50u);  // 0042B35E mov eax, [esp+0x50]
    c.eax = c.eax + c.edi;  // 0042B362 add eax, edi
loc_0042B364:
    c.eax = R32(c.eax);  // 0042B364 mov eax, [eax]
    Push(c, c.eax);  // 0042B366 push eax
    CallAt(c, R32(0x92221Cu), 0x0042B36D);  // 0042B367 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 0042B36D add esp, 0x04
    if (c.eax != 0) goto loc_0042B3A1;  // 0042B372 jnz 0x0042B3A1
    if (c.ebx < R32(c.esp + 0x58u)) {  // 0042B378 jnb 0x0042B383
        c.ecx = R32(c.esp + 0x50u);  // 0042B37A mov ecx, [esp+0x50]
        c.eax = c.edi + c.ecx * 1;  // 0042B37E lea eax, [edi+ecx*1]
        goto loc_0042B397;  // 0042B381 jmp 0x0042B397
    }
    c.edx = c.esi + 0x3u;  // 0042B383 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042B386 push edx
    Push(c, c.esi);  // 0042B387 push esi
    c.ecx = c.esp + 0x58u;  // 0042B388 lea ecx, [esp+0x58]
    CallAt(c, 0x00015A90, 0x0042B391);  // 0042B38C call 0x00015A90
    c.eax = R32(c.esp + 0x50u);  // 0042B391 mov eax, [esp+0x50]
    c.eax = c.eax + c.edi;  // 0042B395 add eax, edi
loc_0042B397:
    Push(c, c.eax);  // 0042B397 push eax
    c.ecx = c.esp + 0x3Cu;  // 0042B398 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015B50, 0x0042B3A1);  // 0042B39C call 0x00015B50
loc_0042B3A1:
    c.eax = R32(c.esp + 0x58u);  // 0042B3A1 mov eax, [esp+0x58]
    c.esi = c.esi + 1u;  // 0042B3A5 inc esi
    c.edx = 0u;  // 0042B3A6 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0042B3A8 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0042B3AB add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0042B3B0 setl dl
    c.ecx = c.edx;  // 0042B3B3 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_0042B340;  // 0042B3B7 jnz 0x0042B340
loc_0042B3B9:
    c.edx = R32(c.esp + 0x40u);  // 0042B3B9 mov edx, [esp+0x40]
    c.eax = 0u;  // 0042B3BD xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 0042B3C1 setnle al
    if (c.eax == c.ebp) goto loc_0042B548;  // 0042B3C6 jz 0x0042B548
    c.ebp = 0u;  // 0042B3CC xor ebp, ebp
    c.esi = 0x1u;  // 0042B3CE mov esi, 0x01
    c.ebx = c.edx;  // 0042B3D3 mov ebx, edx
loc_0042B3D5:
    c.eax = c.esi - 0x1u;  // 0042B3D5 lea eax, [esi-0x01]
    if (c.eax < c.ebx) {  // 0042B3DA jnb 0x0042B3E5
        c.eax = R32(c.esp + 0x38u);  // 0042B3DC mov eax, [esp+0x38]
        c.edi = c.eax + c.ebp * 1;  // 0042B3E0 lea edi, [eax+ebp*1]
        goto loc_0042B3FE;  // 0042B3E3 jmp 0x0042B3FE
    }
    c.ecx = c.esi + 0x3u;  // 0042B3E5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042B3E8 push ecx
    Push(c, c.esi);  // 0042B3E9 push esi
    c.ecx = c.esp + 0x40u;  // 0042B3EA lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0042B3F3);  // 0042B3EE call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 0042B3F3 mov edx, [esp+0x38]
    c.ebx = R32(c.esp + 0x40u);  // 0042B3F7 mov ebx, [esp+0x40]
    c.edi = c.edx + c.ebp * 1;  // 0042B3FB lea edi, [edx+ebp*1]
loc_0042B3FE:
    c.edx = R32(c.esp + 0x44u);  // 0042B3FE mov edx, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 0042B402 sub esp, 0x0C
    c.ecx = c.esp;  // 0042B405 mov ecx, esp
    W32(c.ecx, c.edx);  // 0042B407 mov [ecx], edx
    c.edx = R32(c.esp + 0x54u);  // 0042B409 mov edx, [esp+0x54]
    c.eax = c.edi;  // 0042B40D mov eax, edi
    c.eax = R32(c.eax);  // 0042B40F mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 0042B411 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x58u);  // 0042B414 mov edx, [esp+0x58]
    Push(c, c.eax);  // 0042B418 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0042B419 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0042B422);  // 0042B41C call [0x00922B24]
    c.eax = c.esi - 0x1u;  // 0042B422 lea eax, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 0042B425 add esp, 0x10
    if (c.eax >= c.ebx) {  // 0042B42A jb 0x0042B445
        c.ecx = c.esi + 0x3u;  // 0042B42C lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0042B42F push ecx
        Push(c, c.esi);  // 0042B430 push esi
        c.ecx = c.esp + 0x40u;  // 0042B431 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x0042B43A);  // 0042B435 call 0x00015A90
        c.edx = R32(c.esp + 0x38u);  // 0042B43A mov edx, [esp+0x38]
        c.ebx = R32(c.esp + 0x40u);  // 0042B43E mov ebx, [esp+0x40]
        c.edi = c.edx + c.ebp * 1;  // 0042B442 lea edi, [edx+ebp*1]
    }
    c.eax = c.esp + 0x24u;  // 0042B445 lea eax, [esp+0x24]
    c.ecx = c.edi;  // 0042B449 mov ecx, edi
    Push(c, c.eax);  // 0042B44B push eax
    CallAt(c, 0x0011A0D0, 0x0042B451);  // 0042B44C call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 0042B454 lea ecx, [esp+0x24]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 0042B458 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0042B462);  // 0042B45D call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0042B462 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 0042B468 jz 0x0042B4EE
        c.eax = c.esi - 0x1u;  // 0042B46E lea eax, [esi-0x01]
        if (c.eax >= c.ebx) {  // 0042B473 jb 0x0042B48E
            c.ecx = c.esi + 0x3u;  // 0042B475 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0042B478 push ecx
            Push(c, c.esi);  // 0042B479 push esi
            c.ecx = c.esp + 0x40u;  // 0042B47A lea ecx, [esp+0x40]
            CallAt(c, 0x00015A90, 0x0042B483);  // 0042B47E call 0x00015A90
            c.edx = R32(c.esp + 0x38u);  // 0042B483 mov edx, [esp+0x38]
            c.ebx = R32(c.esp + 0x40u);  // 0042B487 mov ebx, [esp+0x40]
            c.edi = c.edx + c.ebp * 1;  // 0042B48B lea edi, [edx+ebp*1]
        }
        c.eax = c.esp + 0x1Cu;  // 0042B48E lea eax, [esp+0x1C]
        c.ecx = c.edi;  // 0042B492 mov ecx, edi
        Push(c, c.eax);  // 0042B494 push eax
        CallAt(c, 0x0011A0D0, 0x0042B49A);  // 0042B495 call 0x0011A0D0
        W32(c.esp + 0x20u, c.eax);  // 0042B49A mov [esp+0x20], eax
        c.eax = c.esi - 0x1u;  // 0042B49E lea eax, [esi-0x01]
        ua = c.eax; ub = c.ebx;
        W8(c.esp + 0x70u, uint8_t(0xBu));  // 0042B4A3 mov byte ptr [esp+0x70], 0x0B
        if (ua >= ub) {  // 0042B4A8 jb 0x0042B4C3
            c.ecx = c.esi + 0x3u;  // 0042B4AA lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0042B4AD push ecx
            Push(c, c.esi);  // 0042B4AE push esi
            c.ecx = c.esp + 0x40u;  // 0042B4AF lea ecx, [esp+0x40]
            CallAt(c, 0x00015A90, 0x0042B4B8);  // 0042B4B3 call 0x00015A90
            c.edx = R32(c.esp + 0x38u);  // 0042B4B8 mov edx, [esp+0x38]
            c.ebx = R32(c.esp + 0x40u);  // 0042B4BC mov ebx, [esp+0x40]
            c.edi = c.edx + c.ebp * 1;  // 0042B4C0 lea edi, [edx+ebp*1]
        }
        c.eax = R32(c.esp + 0x20u);  // 0042B4C3 mov eax, [esp+0x20]
        Push(c, c.ecx);  // 0042B4C7 push ecx
        c.ecx = c.esp;  // 0042B4C8 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0042B4CA mov [esp+0x2C], esp
        Push(c, c.eax);  // 0042B4CE push eax
        CallAt(c, 0x0011D5E0, 0x0042B4D4);  // 0042B4CF call 0x0011D5E0
        c.ecx = R32(c.edi);  // 0042B4D4 mov ecx, [edi]
        Push(c, c.ecx);  // 0042B4D6 push ecx
        CallAt(c, R32(0x922B4Cu), 0x0042B4DD);  // 0042B4D7 call [0x00922B4C]
        c.esp = c.esp + 0x8u;  // 0042B4DD add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 0042B4E0 lea ecx, [esp+0x1C]
        W8(c.esp + 0x70u, uint8_t(0x9u));  // 0042B4E4 mov byte ptr [esp+0x70], 0x09
        CallAt(c, 0x0011D640, 0x0042B4EE);  // 0042B4E9 call 0x0011D640
    }
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0042B4EE movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 0042B4F4 movss xmm2, dword ptr [esp+0x44]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EC84u));  // 0042B4FA addss xmm1, [0x0083EC84]
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0042B502 movss xmm0, dword ptr [esp+0x4C]
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 0042B508 movss [esp+0x5C], xmm2
    c.edx = R32(c.esp + 0x5Cu);  // 0042B50E mov edx, [esp+0x5C]
    c.esi = c.esi + 1u;  // 0042B512 inc esi
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0042B513 movss [esp+0x60], xmm1
    c.eax = R32(c.esp + 0x60u);  // 0042B519 mov eax, [esp+0x60]
    W32(c.esp + 0x44u, c.edx);  // 0042B51D mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 0042B521 mov [esp+0x48], eax
    c.eax = 0u;  // 0042B525 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0042B527 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0042B52A lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 0042B52F setl al
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0042B532 movss [esp+0x64], xmm0
    c.ecx = R32(c.esp + 0x64u);  // 0042B538 mov ecx, [esp+0x64]
    W32(c.esp + 0x4Cu, c.ecx);  // 0042B53C mov [esp+0x4C], ecx
    if (c.eax != 0) goto loc_0042B3D5;  // 0042B542 jnz 0x0042B3D5
loc_0042B548:
    Push(c, 0x7F61C0u);  // 0042B548 push 0x7F61C0
    c.ecx = c.esp + 0x1Cu;  // 0042B54D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0042B556);  // 0042B551 call 0x0011EB50
    Push(c, 0x0u);  // 0042B556 push 0x00
    Push(c, 0x0u);  // 0042B558 push 0x00
    Push(c, 0x0u);  // 0042B55A push 0x00
    c.eax = c.esp + 0x24u;  // 0042B55C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0042B560 push 0xD786B4C
    Push(c, c.eax);  // 0042B565 push eax
    W8(c.esp + 0x84u, uint8_t(0xCu));  // 0042B566 mov byte ptr [esp+0x84], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0042B574);  // 0042B56E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0042B574 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0042B577 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0042B57B mov esi, eax
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 0042B57D mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D640, 0x0042B587);  // 0042B582 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0042B587 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0042B58C push eax
    Push(c, c.ecx);  // 0042B58D push ecx
    c.eax = c.esp;  // 0042B58E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0042B590 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0042B594 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0042B59B);  // 0042B596 call 0x0011E570
    Push(c, 0x41200000u);  // 0042B59B push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0042B5A5);  // 0042B5A0 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x40u);  // 0042B5A5 mov ecx, [esp+0x40]
    c.eax = 0u;  // 0042B5A9 xor eax, eax
    c.esp = c.esp + 0xCu;  // 0042B5AB add esp, 0x0C
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0042B5B0 setnle al
    if (c.eax == 0) goto loc_0042B74B;  // 0042B5B5 jz 0x0042B74B
    c.edi = 0u;  // 0042B5BB xor edi, edi
    c.esi = 0x1u;  // 0042B5BD mov esi, 0x01
loc_0042B5C2:
    c.ebp = c.esi - 0x1u;  // 0042B5C2 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0042B5C7 jnb 0x0042B5D1
        c.ecx = R32(c.esp + 0x2Cu);  // 0042B5C9 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.edi;  // 0042B5CD add ecx, edi
        goto loc_0042B5E6;  // 0042B5CF jmp 0x0042B5E6
    }
    c.edx = c.esi + 0x3u;  // 0042B5D1 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042B5D4 push edx
    Push(c, c.esi);  // 0042B5D5 push esi
    c.ecx = c.esp + 0x34u;  // 0042B5D6 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042B5DF);  // 0042B5DA call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0042B5DF mov eax, [esp+0x2C]
    c.ecx = c.edi + c.eax * 1;  // 0042B5E3 lea ecx, [edi+eax*1]
loc_0042B5E6:
    c.edx = c.esp + 0x20u;  // 0042B5E6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0042B5EA push edx
    CallAt(c, 0x00119E50, 0x0042B5F0);  // 0042B5EB call 0x00119E50
    c.ebx = R32(c.esp + 0x14u);  // 0042B5F0 mov ebx, [esp+0x14]
    Push(c, 0x7F620Cu);  // 0042B5F4 push 0x7F620C
    c.ebx = c.ebx | 0x4u;  // 0042B5F9 or ebx, 0x04
    Push(c, c.eax);  // 0042B5FC push eax
    W8(c.esp + 0x78u, uint8_t(0xDu));  // 0042B5FD mov byte ptr [esp+0x78], 0x0D
    W32(c.esp + 0x1Cu, c.ebx);  // 0042B602 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0042B60B);  // 0042B606 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0042B60B add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0042B666;  // 0042B610 jz 0x0042B666
    if (c.ebp < R32(c.esp + 0x34u)) {  // 0042B616 jnb 0x0042B621
        c.eax = R32(c.esp + 0x2Cu);  // 0042B618 mov eax, [esp+0x2C]
        c.ecx = c.edi + c.eax * 1;  // 0042B61C lea ecx, [edi+eax*1]
        goto loc_0042B636;  // 0042B61F jmp 0x0042B636
    }
    c.ecx = c.esi + 0x3u;  // 0042B621 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042B624 push ecx
    Push(c, c.esi);  // 0042B625 push esi
    c.ecx = c.esp + 0x34u;  // 0042B626 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042B62F);  // 0042B62A call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0042B62F mov edx, [esp+0x2C]
    c.ecx = c.edi + c.edx * 1;  // 0042B633 lea ecx, [edi+edx*1]
loc_0042B636:
    c.eax = c.esp + 0x24u;  // 0042B636 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0042B63A push eax
    CallAt(c, 0x00119E50, 0x0042B640);  // 0042B63B call 0x00119E50
    Push(c, 0x7F6204u);  // 0042B640 push 0x7F6204
    c.ebx = c.ebx | 0x8u;  // 0042B645 or ebx, 0x08
    Push(c, c.eax);  // 0042B648 push eax
    W32(c.esp + 0x78u, 0xEu);  // 0042B649 mov dword ptr [esp+0x78], 0x0E
    W32(c.esp + 0x1Cu, c.ebx);  // 0042B651 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0042B65A);  // 0042B655 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0042B65A add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0042B65F mov byte ptr [esp+0x13], 0x00
    if (ua != 0) goto loc_0042B66B;  // 0042B664 jnz 0x0042B66B
loc_0042B666:
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0042B666 mov byte ptr [esp+0x13], 0x01
loc_0042B66B:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x70u, 0xDu);  // 0042B66E mov dword ptr [esp+0x70], 0x0D
    if ((ua & ub) != 0) {  // 0042B676 jz 0x0042B688
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 0042B678 and ebx, 0xFFFFFFF7
        c.ecx = c.esp + 0x24u;  // 0042B67B lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.ebx);  // 0042B67F mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0042B688);  // 0042B683 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x70u, 0x9u);  // 0042B68B mov dword ptr [esp+0x70], 0x09
    if ((ua & ub) != 0) {  // 0042B693 jz 0x0042B6A5
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 0042B695 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x20u;  // 0042B698 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.ebx);  // 0042B69C mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0042B6A5);  // 0042B6A0 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0042B6A5 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0042B731;  // 0042B6AB jz 0x0042B731
    if (c.ebp < R32(c.esp + 0x34u)) {  // 0042B6B5 jnb 0x0042B6BF
        c.ecx = R32(c.esp + 0x2Cu);  // 0042B6B7 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.edi;  // 0042B6BB add ecx, edi
        goto loc_0042B6D4;  // 0042B6BD jmp 0x0042B6D4
    }
    c.edx = c.esi + 0x3u;  // 0042B6BF lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042B6C2 push edx
    Push(c, c.esi);  // 0042B6C3 push esi
    c.ecx = c.esp + 0x34u;  // 0042B6C4 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042B6CD);  // 0042B6C8 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0042B6CD mov eax, [esp+0x2C]
    c.ecx = c.edi + c.eax * 1;  // 0042B6D1 lea ecx, [edi+eax*1]
loc_0042B6D4:
    c.edx = c.esp + 0x1Cu;  // 0042B6D4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0042B6D8 push edx
    CallAt(c, 0x0011A0D0, 0x0042B6DE);  // 0042B6D9 call 0x0011A0D0
    c.ebx = c.eax;  // 0042B6DE mov ebx, eax
    ua = c.ebp; ub = R32(c.esp + 0x34u);
    W8(c.esp + 0x70u, uint8_t(0xFu));  // 0042B6E4 mov byte ptr [esp+0x70], 0x0F
    if (ua < ub) {  // 0042B6E9 jnb 0x0042B6F4
        c.eax = R32(c.esp + 0x2Cu);  // 0042B6EB mov eax, [esp+0x2C]
        c.ebp = c.edi + c.eax * 1;  // 0042B6EF lea ebp, [edi+eax*1]
        goto loc_0042B709;  // 0042B6F2 jmp 0x0042B709
    }
    c.ecx = c.esi + 0x3u;  // 0042B6F4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042B6F7 push ecx
    Push(c, c.esi);  // 0042B6F8 push esi
    c.ecx = c.esp + 0x34u;  // 0042B6F9 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042B702);  // 0042B6FD call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0042B702 mov edx, [esp+0x2C]
    c.ebp = c.edi + c.edx * 1;  // 0042B706 lea ebp, [edi+edx*1]
loc_0042B709:
    Push(c, c.ecx);  // 0042B709 push ecx
    c.ecx = c.esp;  // 0042B70A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0042B70C mov [esp+0x2C], esp
    Push(c, c.ebx);  // 0042B710 push ebx
    CallAt(c, 0x0011D5E0, 0x0042B716);  // 0042B711 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 0042B716 mov eax, [ebp]
    Push(c, c.eax);  // 0042B719 push eax
    CallAt(c, R32(0x922B4Cu), 0x0042B720);  // 0042B71A call [0x00922B4C]
    c.esp = c.esp + 0x8u;  // 0042B720 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0042B723 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 0042B727 mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D640, 0x0042B731);  // 0042B72C call 0x0011D640
loc_0042B731:
    c.ecx = R32(c.esp + 0x34u);  // 0042B731 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 0042B735 inc esi
    c.eax = 0u;  // 0042B736 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0042B738 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0042B73B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0042B740 setl al
    if (c.eax != 0) goto loc_0042B5C2;  // 0042B745 jnz 0x0042B5C2
loc_0042B74B:
    LoadSS(c, 0, R32(0x7F61BCu));  // 0042B74B movss xmm0, dword ptr [0x007F61BC]
    c.ecx = R32(c.esp + 0x40u);  // 0042B753 mov ecx, [esp+0x40]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0042B757 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x7F61B8u));  // 0042B75D movss xmm0, dword ptr [0x007F61B8]
    c.ebp = R32(c.esp + 0x5Cu);  // 0042B765 mov ebp, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0042B769 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x83EF58u));  // 0042B76F movss xmm0, dword ptr [0x0083EF58]
    c.ebx = R32(c.esp + 0x60u);  // 0042B777 mov ebx, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0042B77B movss [esp+0x64], xmm0
    c.eax = R32(c.esp + 0x64u);  // 0042B781 mov eax, [esp+0x64]
    W32(c.esp + 0x4Cu, c.eax);  // 0042B785 mov [esp+0x4C], eax
    c.eax = 0u;  // 0042B789 xor eax, eax
    c.esi = 0u;  // 0042B78B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0042B78F setnle al
    W32(c.esp + 0x44u, c.ebp);  // 0042B792 mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebx);  // 0042B796 mov [esp+0x48], ebx
    if (c.eax == 0) goto loc_0042B8AB;  // 0042B79C jz 0x0042B8AB
loc_0042B7A2:
    if (c.esi < c.ecx) {  // 0042B7A4 jnb 0x0042B7AF
        c.ecx = R32(c.esp + 0x38u);  // 0042B7A6 mov ecx, [esp+0x38]
        c.edi = c.ecx + c.esi * 4;  // 0042B7AA lea edi, [ecx+esi*4]
        goto loc_0042B7C7;  // 0042B7AD jmp 0x0042B7C7
    }
    c.eax = c.esi + 0x1u;  // 0042B7AF lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0042B7B2 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0042B7B5 push edx
    Push(c, c.eax);  // 0042B7B6 push eax
    c.ecx = c.esp + 0x40u;  // 0042B7B7 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0042B7C0);  // 0042B7BB call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 0042B7C0 mov eax, [esp+0x38]
    c.edi = c.eax + c.esi * 4;  // 0042B7C4 lea edi, [eax+esi*4]
loc_0042B7C7:
    c.edx = R32(c.esp + 0x4Cu);  // 0042B7C7 mov edx, [esp+0x4C]
    c.esp = c.esp - 0xCu;  // 0042B7CB sub esp, 0x0C
    c.ecx = c.esp;  // 0042B7CE mov ecx, esp
    W32(c.ecx, c.ebp);  // 0042B7D0 mov [ecx], ebp
    c.eax = c.edi;  // 0042B7D2 mov eax, edi
    c.eax = R32(c.eax);  // 0042B7D4 mov eax, [eax]
    W32(c.ecx + 0x4u, c.ebx);  // 0042B7D6 mov [ecx+0x04], ebx
    Push(c, c.eax);  // 0042B7D9 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0042B7DA mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0042B7E3);  // 0042B7DD call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0042B7E3 add esp, 0x10
    if (c.esi == 0) goto loc_0042B84B;  // 0042B7E8 jz 0x0042B84B
    if (c.esi == 0x1u) goto loc_0042B84B;  // 0042B7ED jz 0x0042B84B
    Push(c, 0x7F61A0u);  // 0042B7EF push 0x7F61A0
    c.ecx = c.esp + 0x1Cu;  // 0042B7F4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0042B7FD);  // 0042B7F8 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x40u);
    W8(c.esp + 0x70u, uint8_t(0x10u));  // 0042B801 mov byte ptr [esp+0x70], 0x10
    if (ua >= ub) {  // 0042B806 jb 0x0042B820
        c.eax = c.esi + 0x1u;  // 0042B808 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0042B80B lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0042B80E push ecx
        Push(c, c.eax);  // 0042B80F push eax
        c.ecx = c.esp + 0x40u;  // 0042B810 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x0042B819);  // 0042B814 call 0x00015A90
        c.edx = R32(c.esp + 0x38u);  // 0042B819 mov edx, [esp+0x38]
        c.edi = c.edx + c.esi * 4;  // 0042B81D lea edi, [edx+esi*4]
    }
    Push(c, c.ecx);  // 0042B820 push ecx
    c.eax = c.esp + 0x1Cu;  // 0042B821 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0042B825 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0042B827 mov [esp+0x2C], esp
    Push(c, c.eax);  // 0042B82B push eax
    CallAt(c, 0x0011D5E0, 0x0042B831);  // 0042B82C call 0x0011D5E0
    c.ecx = R32(c.edi);  // 0042B831 mov ecx, [edi]
    Push(c, c.ecx);  // 0042B833 push ecx
    CallAt(c, R32(0x922B4Cu), 0x0042B83A);  // 0042B834 call [0x00922B4C]
    c.esp = c.esp + 0x8u;  // 0042B83A add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0042B83D lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 0042B841 mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D640, 0x0042B84B);  // 0042B846 call 0x0011D640
loc_0042B84B:
    c.ecx = R32(c.esp + 0x40u);  // 0042B84B mov ecx, [esp+0x40]
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0042B84F movss xmm0, dword ptr [esp+0x4C]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0042B855 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 0042B85B movss xmm2, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB5Cu);  // 0042B861 subss xmm0, [0x0083EB5C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EEACu);  // 0042B869 subss xmm1, [0x0083EEAC]
    c.esi = c.esi + 1u;  // 0042B871 inc esi
    c.eax = 0u;  // 0042B872 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0042B876 setl al
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 0042B879 movss [esp+0x5C], xmm2
    c.ebp = R32(c.esp + 0x5Cu);  // 0042B87F mov ebp, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0042B883 movss [esp+0x60], xmm1
    c.ebx = R32(c.esp + 0x60u);  // 0042B889 mov ebx, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0042B88D movss [esp+0x64], xmm0
    c.edx = R32(c.esp + 0x64u);  // 0042B893 mov edx, [esp+0x64]
    ua = c.eax;
    W32(c.esp + 0x44u, c.ebp);  // 0042B899 mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebx);  // 0042B89D mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.edx);  // 0042B8A1 mov [esp+0x4C], edx
    if (ua != 0) goto loc_0042B7A2;  // 0042B8A5 jnz 0x0042B7A2
loc_0042B8AB:
    c.eax = R32(c.esp + 0x38u);  // 0042B8AB mov eax, [esp+0x38]
    ua = c.eax;
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 0042B8B1 mov byte ptr [esp+0x70], 0x08
    if (ua != 0) {  // 0042B8B6 jz 0x0042B8C1
        Push(c, c.eax);  // 0042B8B8 push eax
        CallAt(c, 0x002F5E10, 0x0042B8BE);  // 0042B8B9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042B8BE add esp, 0x04
    }
    c.eax = R32(c.esp + 0x50u);  // 0042B8C1 mov eax, [esp+0x50]
    ua = c.eax;
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 0042B8C7 mov byte ptr [esp+0x70], 0x00
    if (ua != 0) {  // 0042B8CC jz 0x0042B8D7
        Push(c, c.eax);  // 0042B8CE push eax
        CallAt(c, 0x002F5E10, 0x0042B8D4);  // 0042B8CF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042B8D4 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0042B8D7 mov eax, [esp+0x2C]
    ua = c.eax;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 0042B8DD mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != 0) {  // 0042B8E5 jz 0x0042B8F0
        Push(c, c.eax);  // 0042B8E7 push eax
        CallAt(c, 0x002F5E10, 0x0042B8ED);  // 0042B8E8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042B8ED add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 0042B8F0 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 0042B8F4 pop edi
    c.esi = Pop(c);  // 0042B8F5 pop esi
    c.ebp = Pop(c);  // 0042B8F6 pop ebp
    W32(c.fs_base, c.ecx);  // 0042B8F7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042B8FE pop ebx
    c.esp = c.esp + 0x64u;  // 0042B8FF add esp, 0x64
    return Ret(c);  // 0042B902 ret
}

// BroLvl_prologue_Event4TigerChargers (00434FB0): calls the script interface's GScr_GetEntArray ("event4_tiger_charge_spawner"), the script interface's 0x176B0, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrActor_SetInt_7e8, the script interface's Ent_Set29C, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_130c, the script interface's ScrActor_SetInt_1308, the script interface's ScrEnt_SetTargetname ("tiger_charger1"), the script interface's GScr_GetNode ("targetname", "event4_charger1_spot1"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrActor_SetInt_7e8, the script interface's Ent_Set29C, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_130c, the script interface's ScrActor_SetInt_1308, the script interface's ScrEnt_SetTargetname ("tiger_charger2"), the script interface's GScr_GetNode ("targetname", "event4_charger2_spot1"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrActor_SetInt_7e8, the script interface's Ent_Set29C, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_130c, the script interface's ScrActor_SetInt_1308, the script interface's ScrEnt_SetTargetname ("tiger_charger3"), the script interface's GScr_GetNode ("targetname", "event4_charger3_spot1"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("event4_tiger1"), the script interface's 0x170E0, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_7ec, the script interface's ScrSentient_SetInt_30, Scr_StartThread_ent_ent_str_PROLOGUE ("Tag_Enter_Man1"), Scr_Wait, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_7ec, the script interface's ScrSentient_SetInt_30, Scr_StartThread_ent_ent_str_PROLOGUE ("Tag_Enter_Man2"), Scr_Wait, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_7ec, the script interface's ScrSentient_SetInt_30, Scr_StartThread_ent_ent_str_PROLOGUE ("Tag_Enter_Man3"), Scr_Wait, the script interface's GScr_GetTagOrigin ("Tag_Enter_Man1"), the script interface's GScr_GetTagAngles ("Tag_Enter_Man1"), the script interface's GScr_AnimScriptedNoNotify, Scr_StartThread_ent_ent_str_PROLOGUE ("Tag_Enter_Man1"), Scr_HashName ("trigger anim man2"), Mission_WaitForMessage, the script interface's GScr_GetTagOrigin ("Tag_Enter_Man2"), the script interface's GScr_GetTagAngles ("Tag_Enter_Man2"), the script interface's GScr_AnimScriptedNoNotify, Scr_StartThread_ent_ent_str_PROLOGUE ("Tag_Enter_Man2"), Scr_HashName ("trigger anim Man3"), Mission_WaitForMessage, the script interface's GScr_GetTagOrigin ("Tag_Enter_Man3"), the script interface's GScr_GetTagAngles ("Tag_Enter_Man3"), the script interface's GScr_AnimScriptedNoNotify, Scr_StartThread_ent_ent_str_PROLOGUE ("Tag_Enter_Man3"), Scr_StartThread_ent_str_f_PROLOGUE ("PRO_ADDL07_ALL_Comeonpl") (notify hashes 0xFFFFFFFF, 0x42000000, 0x3F000000, 0x8F80CBB3, 0x41200000, 0x4C979D32, 0x3E800000, 0xCE00786E); threads of BroLvl_prologue_Man1bAnim; in an SEH frame, its script strings released
void BroLvl_prologue_Event4TigerChargers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00434FB0 push 0xFFFFFFFF
    Push(c, 0x33C5F4u);  // 00434FB2 push 0x33C5F4
    c.eax = R32(c.fs_base);  // 00434FB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00434FBD push eax
    W32(c.fs_base, c.esp);  // 00434FBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00434FC5 sub esp, 0x38
    Push(c, c.ebx);  // 00434FC8 push ebx
    Push(c, c.ebp);  // 00434FC9 push ebp
    Push(c, c.esi);  // 00434FCA push esi
    Push(c, c.edi);  // 00434FCB push edi
    Push(c, 0x7F6950u);  // 00434FCC push 0x7F6950
    c.ecx = c.esp + 0x14u;  // 00434FD1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00434FDA);  // 00434FD5 call 0x0011EB50
    c.esi = 0u;  // 00434FDA xor esi, esi
    Push(c, c.esi);  // 00434FDC push esi
    Push(c, c.esi);  // 00434FDD push esi
    Push(c, c.esi);  // 00434FDE push esi
    c.eax = c.esp + 0x1Cu;  // 00434FDF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00434FE3 push 0xD786B4C
    Push(c, c.eax);  // 00434FE8 push eax
    W32(c.esp + 0x64u, c.esi);  // 00434FE9 mov [esp+0x64], esi
    CallAt(c, R32(0x9221C4u), 0x00434FF3);  // 00434FED call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00434FF3 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00434FF6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00434FF9 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00434FFD mov ebp, eax
    W32(c.esp + 0x50u, c.ebx);  // 00434FFF mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435008);  // 00435003 call 0x0011D640
    Push(c, 0x3u);  // 00435008 push 0x03
    Push(c, c.ebp);  // 0043500A push ebp
    CallAt(c, R32(0x922B8Cu), 0x00435011);  // 0043500B call [0x00922B8C]
    Push(c, c.esi);  // 00435011 push esi
    Push(c, c.ebp);  // 00435012 push ebp
    CallAt(c, R32(0x922520u), 0x00435019);  // 00435013 call [0x00922520]
    c.esp = c.esp + 0x10u;  // 00435019 add esp, 0x10
    Push(c, 0x7F6000u);  // 0043501C push 0x7F6000
    Push(c, c.ecx);  // 00435021 push ecx
    c.edi = c.eax;  // 00435022 mov edi, eax
    c.eax = c.esp;  // 00435024 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00435026 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0043502A mov [eax], edi
    CallAt(c, 0x0011E750, 0x00435031);  // 0043502C call 0x0011E750
    Push(c, c.edi);  // 00435031 push edi
    CallAt(c, R32(0x922214u), 0x00435038);  // 00435032 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00435038 add esp, 0x0C
    if (c.eax != 0) {  // 0043503D jz 0x004350AD
        Push(c, 0x1u);  // 0043503F push 0x01
        Push(c, c.edi);  // 00435041 push edi
        CallAt(c, R32(0x922D14u), 0x00435048);  // 00435042 call [0x00922D14]
        Push(c, c.esi);  // 00435048 push esi
        Push(c, c.edi);  // 00435049 push edi
        CallAt(c, R32(0x92255Cu), 0x00435050);  // 0043504A call [0x0092255C]
        Push(c, 0x42000000u);  // 00435050 push 0x42000000
        Push(c, c.edi);  // 00435055 push edi
        CallAt(c, R32(0x922DF4u), 0x0043505C);  // 00435056 call [0x00922DF4]
        Push(c, c.esi);  // 0043505C push esi
        Push(c, c.edi);  // 0043505D push edi
        CallAt(c, R32(0x922D54u), 0x00435064);  // 0043505E call [0x00922D54]
        Push(c, c.esi);  // 00435064 push esi
        Push(c, c.edi);  // 00435065 push edi
        CallAt(c, R32(0x922D24u), 0x0043506C);  // 00435066 call [0x00922D24]
        c.esp = c.esp + 0x28u;  // 0043506C add esp, 0x28
        Push(c, 0x7F6940u);  // 0043506F push 0x7F6940
        c.ecx = c.esp + 0x14u;  // 00435074 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0043507D);  // 00435078 call 0x0011EB50
        Push(c, c.ecx);  // 0043507D push ecx
        c.edx = c.esp + 0x14u;  // 0043507E lea edx, [esp+0x14]
        c.ecx = c.esp;  // 00435082 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00435084 mov [esp+0x1C], esp
        Push(c, c.edx);  // 00435088 push edx
        W32(c.esp + 0x58u, 0x1u);  // 00435089 mov dword ptr [esp+0x58], 0x01
        CallAt(c, 0x0011D5E0, 0x00435096);  // 00435091 call 0x0011D5E0
        Push(c, c.edi);  // 00435096 push edi
        CallAt(c, R32(0x922B54u), 0x0043509D);  // 00435097 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 0043509D add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 004350A0 lea ecx, [esp+0x10]
        W32(c.esp + 0x50u, c.ebx);  // 004350A4 mov [esp+0x50], ebx
        CallAt(c, 0x0011D640, 0x004350AD);  // 004350A8 call 0x0011D640
    }
    Push(c, 0x82DDA8u);  // 004350AD push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004350B2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004350BB);  // 004350B6 call 0x0011EB50
    Push(c, 0x7F6928u);  // 004350BB push 0x7F6928
    c.ecx = c.esp + 0x14u;  // 004350C0 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0x2u);  // 004350C4 mov dword ptr [esp+0x54], 0x02
    CallAt(c, 0x0011EB50, 0x004350D1);  // 004350CC call 0x0011EB50
    Push(c, c.esi);  // 004350D1 push esi
    Push(c, c.esi);  // 004350D2 push esi
    c.eax = c.esp + 0x20u;  // 004350D3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004350D7 push eax
    c.ecx = c.esp + 0x1Cu;  // 004350D8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004350DC push ecx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 004350DD mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221CCu), 0x004350E8);  // 004350E2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004350E8 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x14u, c.eax);  // 004350ED mov [esp+0x14], eax
    if (ua == ub) {  // 004350F1 jnz 0x004350F7
        W32(c.esp + 0x14u, c.esi);  // 004350F3 mov [esp+0x14], esi
    }
    c.ecx = c.esp + 0x10u;  // 004350F7 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 004350FB mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x00435105);  // 00435100 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00435105 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 00435109 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435112);  // 0043510D call 0x0011D640
    c.edx = c.esp + 0x14u;  // 00435112 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00435116 push edx
    Push(c, c.edi);  // 00435117 push edi
    CallAt(c, R32(0x922688u), 0x0043511E);  // 00435118 call [0x00922688]
    Push(c, 0x3F000000u);  // 0043511E push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00435128);  // 00435123 call 0x0011E4F0
    Push(c, c.esi);  // 00435128 push esi
    Push(c, c.ebp);  // 00435129 push ebp
    CallAt(c, R32(0x922520u), 0x00435130);  // 0043512A call [0x00922520]
    c.esp = c.esp + 0x14u;  // 00435130 add esp, 0x14
    Push(c, 0x7F6000u);  // 00435133 push 0x7F6000
    Push(c, c.ecx);  // 00435138 push ecx
    c.esi = c.eax;  // 00435139 mov esi, eax
    c.eax = c.esp;  // 0043513B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0043513D mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00435141 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00435148);  // 00435143 call 0x0011E750
    Push(c, c.esi);  // 00435148 push esi
    CallAt(c, R32(0x922214u), 0x0043514F);  // 00435149 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0043514F add esp, 0x0C
    if (c.eax != 0) {  // 00435154 jz 0x004351C7
        Push(c, 0x1u);  // 00435156 push 0x01
        Push(c, c.esi);  // 00435158 push esi
        CallAt(c, R32(0x922D14u), 0x0043515F);  // 00435159 call [0x00922D14]
        Push(c, 0x0u);  // 0043515F push 0x00
        Push(c, c.esi);  // 00435161 push esi
        CallAt(c, R32(0x92255Cu), 0x00435168);  // 00435162 call [0x0092255C]
        Push(c, 0x42000000u);  // 00435168 push 0x42000000
        Push(c, c.esi);  // 0043516D push esi
        CallAt(c, R32(0x922DF4u), 0x00435174);  // 0043516E call [0x00922DF4]
        Push(c, 0x0u);  // 00435174 push 0x00
        Push(c, c.esi);  // 00435176 push esi
        CallAt(c, R32(0x922D54u), 0x0043517D);  // 00435177 call [0x00922D54]
        Push(c, 0x0u);  // 0043517D push 0x00
        Push(c, c.esi);  // 0043517F push esi
        CallAt(c, R32(0x922D24u), 0x00435186);  // 00435180 call [0x00922D24]
        c.esp = c.esp + 0x28u;  // 00435186 add esp, 0x28
        Push(c, 0x7F6918u);  // 00435189 push 0x7F6918
        c.ecx = c.esp + 0x1Cu;  // 0043518E lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00435197);  // 00435192 call 0x0011EB50
        Push(c, c.ecx);  // 00435197 push ecx
        c.eax = c.esp + 0x1Cu;  // 00435198 lea eax, [esp+0x1C]
        c.ecx = c.esp;  // 0043519C mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0043519E mov [esp+0x14], esp
        Push(c, c.eax);  // 004351A2 push eax
        W32(c.esp + 0x58u, 0x4u);  // 004351A3 mov dword ptr [esp+0x58], 0x04
        CallAt(c, 0x0011D5E0, 0x004351B0);  // 004351AB call 0x0011D5E0
        Push(c, c.esi);  // 004351B0 push esi
        CallAt(c, R32(0x922B54u), 0x004351B7);  // 004351B1 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 004351B7 add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 004351BA lea ecx, [esp+0x18]
        W32(c.esp + 0x50u, c.ebx);  // 004351BE mov [esp+0x50], ebx
        CallAt(c, 0x0011D640, 0x004351C7);  // 004351C2 call 0x0011D640
    }
    Push(c, 0x82DDA8u);  // 004351C7 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004351CC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004351D5);  // 004351D0 call 0x0011EB50
    Push(c, 0x7F6900u);  // 004351D5 push 0x7F6900
    c.ecx = c.esp + 0x1Cu;  // 004351DA lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, 0x5u);  // 004351DE mov dword ptr [esp+0x54], 0x05
    CallAt(c, 0x0011EB50, 0x004351EB);  // 004351E6 call 0x0011EB50
    Push(c, 0x0u);  // 004351EB push 0x00
    Push(c, 0x0u);  // 004351ED push 0x00
    c.ecx = c.esp + 0x18u;  // 004351EF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004351F3 push ecx
    c.edx = c.esp + 0x24u;  // 004351F4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004351F8 push edx
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 004351F9 mov byte ptr [esp+0x60], 0x06
    CallAt(c, R32(0x9221CCu), 0x00435204);  // 004351FE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00435204 add esp, 0x10
    if (c.eax == c.ebx) {  // 00435209 jnz 0x0043520D
        c.eax = 0u;  // 0043520B xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 0043520D lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00435211 mov [esp+0x14], eax
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 00435215 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011D640, 0x0043521F);  // 0043521A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0043521F lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 00435223 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x0043522C);  // 00435227 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 0043522C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00435230 push eax
    Push(c, c.esi);  // 00435231 push esi
    CallAt(c, R32(0x922688u), 0x00435238);  // 00435232 call [0x00922688]
    Push(c, 0x3F000000u);  // 00435238 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00435242);  // 0043523D call 0x0011E4F0
    Push(c, 0x0u);  // 00435242 push 0x00
    Push(c, c.ebp);  // 00435244 push ebp
    CallAt(c, R32(0x922520u), 0x0043524B);  // 00435245 call [0x00922520]
    c.esp = c.esp + 0x14u;  // 0043524B add esp, 0x14
    Push(c, 0x7F6000u);  // 0043524E push 0x7F6000
    Push(c, c.ecx);  // 00435253 push ecx
    c.ebp = c.eax;  // 00435254 mov ebp, eax
    c.eax = c.esp;  // 00435256 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00435258 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 0043525C mov [eax], ebp
    CallAt(c, 0x0011E750, 0x00435263);  // 0043525E call 0x0011E750
    Push(c, c.ebp);  // 00435263 push ebp
    CallAt(c, R32(0x922214u), 0x0043526A);  // 00435264 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0043526A add esp, 0x0C
    if (c.eax != 0) {  // 0043526F jz 0x004352E2
        Push(c, 0x1u);  // 00435271 push 0x01
        Push(c, c.ebp);  // 00435273 push ebp
        CallAt(c, R32(0x922D14u), 0x0043527A);  // 00435274 call [0x00922D14]
        Push(c, 0x0u);  // 0043527A push 0x00
        Push(c, c.ebp);  // 0043527C push ebp
        CallAt(c, R32(0x92255Cu), 0x00435283);  // 0043527D call [0x0092255C]
        Push(c, 0x42000000u);  // 00435283 push 0x42000000
        Push(c, c.ebp);  // 00435288 push ebp
        CallAt(c, R32(0x922DF4u), 0x0043528F);  // 00435289 call [0x00922DF4]
        Push(c, 0x0u);  // 0043528F push 0x00
        Push(c, c.ebp);  // 00435291 push ebp
        CallAt(c, R32(0x922D54u), 0x00435298);  // 00435292 call [0x00922D54]
        Push(c, 0x0u);  // 00435298 push 0x00
        Push(c, c.ebp);  // 0043529A push ebp
        CallAt(c, R32(0x922D24u), 0x004352A1);  // 0043529B call [0x00922D24]
        c.esp = c.esp + 0x28u;  // 004352A1 add esp, 0x28
        Push(c, 0x7F68F0u);  // 004352A4 push 0x7F68F0
        c.ecx = c.esp + 0x1Cu;  // 004352A9 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x004352B2);  // 004352AD call 0x0011EB50
        Push(c, c.ecx);  // 004352B2 push ecx
        c.edx = c.esp + 0x1Cu;  // 004352B3 lea edx, [esp+0x1C]
        c.ecx = c.esp;  // 004352B7 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 004352B9 mov [esp+0x14], esp
        Push(c, c.edx);  // 004352BD push edx
        W32(c.esp + 0x58u, 0x7u);  // 004352BE mov dword ptr [esp+0x58], 0x07
        CallAt(c, 0x0011D5E0, 0x004352CB);  // 004352C6 call 0x0011D5E0
        Push(c, c.ebp);  // 004352CB push ebp
        CallAt(c, R32(0x922B54u), 0x004352D2);  // 004352CC call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 004352D2 add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 004352D5 lea ecx, [esp+0x18]
        W32(c.esp + 0x50u, c.ebx);  // 004352D9 mov [esp+0x50], ebx
        CallAt(c, 0x0011D640, 0x004352E2);  // 004352DD call 0x0011D640
    }
    Push(c, 0x82DDA8u);  // 004352E2 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004352E7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004352F0);  // 004352EB call 0x0011EB50
    Push(c, 0x7F68D8u);  // 004352F0 push 0x7F68D8
    c.ecx = c.esp + 0x1Cu;  // 004352F5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, 0x8u);  // 004352F9 mov dword ptr [esp+0x54], 0x08
    CallAt(c, 0x0011EB50, 0x00435306);  // 00435301 call 0x0011EB50
    Push(c, 0x0u);  // 00435306 push 0x00
    Push(c, 0x0u);  // 00435308 push 0x00
    c.eax = c.esp + 0x18u;  // 0043530A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0043530E push eax
    c.ecx = c.esp + 0x24u;  // 0043530F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00435313 push ecx
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 00435314 mov byte ptr [esp+0x60], 0x09
    CallAt(c, R32(0x9221CCu), 0x0043531F);  // 00435319 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0043531F add esp, 0x10
    if (c.eax == c.ebx) {  // 00435324 jnz 0x00435328
        c.eax = 0u;  // 00435326 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 00435328 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 0043532C mov [esp+0x14], eax
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00435330 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011D640, 0x0043533A);  // 00435335 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0043533A lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 0043533E mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435347);  // 00435342 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 00435347 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0043534B push edx
    Push(c, c.ebp);  // 0043534C push ebp
    CallAt(c, R32(0x922688u), 0x00435353);  // 0043534D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00435353 add esp, 0x08
    Push(c, 0x7F6418u);  // 00435356 push 0x7F6418
    c.ecx = c.esp + 0x1Cu;  // 0043535B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435364);  // 0043535F call 0x0011EB50
    Push(c, 0x0u);  // 00435364 push 0x00
    Push(c, 0x0u);  // 00435366 push 0x00
    Push(c, 0x0u);  // 00435368 push 0x00
    c.eax = c.esp + 0x24u;  // 0043536A lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0043536E push 0xD786B4C
    Push(c, c.eax);  // 00435373 push eax
    W32(c.esp + 0x64u, 0xAu);  // 00435374 mov dword ptr [esp+0x64], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00435382);  // 0043537C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00435382 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00435385 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00435389 mov [esp+0x10], eax
    W32(c.esp + 0x50u, c.ebx);  // 0043538D mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435396);  // 00435391 call 0x0011D640
    goto loc_004353A0;  // 00435396 jmp 0x004353A0
loc_004353A0:
    c.ecx = R32(c.esp + 0x10u);  // 004353A0 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 004353A4 push ecx
    CallAt(c, R32(0x922B38u), 0x004353AB);  // 004353A5 call [0x00922B38]
    x87_push(c, double(F(0x83EAFCu)));  // 004353AB fld [0x0083EAFC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004353B1 fxch st1
    c.esp = c.esp + 0x4u;  // 004353B3 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004353B6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004353B8 fstp st0
    if (da > db) {  // 004353BA jbe 0x004353C3
        c.eax = 0x1u;  // 004353BC mov eax, 0x01
        goto loc_004353C5;  // 004353C1 jmp 0x004353C5
    }
    c.eax = 0u;  // 004353C3 xor eax, eax
loc_004353C5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004353C5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004353D0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004353D4 jnp 0x004353E5
        Push(c, 0x3F000000u);  // 004353D6 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x004353E0);  // 004353DB call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004353E0 add esp, 0x04
        goto loc_004353A0;  // 004353E3 jmp 0x004353A0
    }
    c.eax = R32(0x921CBCu);  // 004353E5 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004353EC jz 0x004353F3
        c.eax = c.eax + 0x4u;  // 004353EE add eax, 0x04
        goto loc_004353F5;  // 004353F1 jmp 0x004353F5
    }
    c.eax = 0u;  // 004353F3 xor eax, eax
loc_004353F5:
    c.eax = R32(c.eax);  // 004353F5 mov eax, [eax]
    Push(c, 0x8F80CBB3u);  // 004353F7 push 0x8F80CBB3
    Push(c, c.eax);  // 004353FC push eax
    CallAt(c, R32(0x9221A4u), 0x00435403);  // 004353FD call [0x009221A4]
    Push(c, 0x41200000u);  // 00435403 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0043540D);  // 00435408 call 0x0011E4F0
    c.edx = R32(0x921CBCu);  // 0043540D mov edx, [0x00921CBC]
    W32(c.edx + 0x870u, 0x0u);  // 00435413 mov dword ptr [edx+0x870], 0x00
    c.eax = R32(0x921CBCu);  // 0043541D mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00435422 add esp, 0x0C
    if (c.eax != 0) {  // 00435427 jz 0x0043542E
        c.eax = c.eax + 0x4u;  // 00435429 add eax, 0x04
        goto loc_00435430;  // 0043542C jmp 0x00435430
    }
    c.eax = 0u;  // 0043542E xor eax, eax
loc_00435430:
    c.eax = R32(c.eax);  // 00435430 mov eax, [eax]
    Push(c, 0x4C979D32u);  // 00435432 push 0x4C979D32
    Push(c, c.eax);  // 00435437 push eax
    CallAt(c, R32(0x9221A4u), 0x0043543E);  // 00435438 call [0x009221A4]
    Push(c, 0x1u);  // 0043543E push 0x01
    Push(c, c.edi);  // 00435440 push edi
    CallAt(c, R32(0x922D14u), 0x00435447);  // 00435441 call [0x00922D14]
    Push(c, 0x0u);  // 00435447 push 0x00
    Push(c, c.edi);  // 00435449 push edi
    CallAt(c, R32(0x922D1Cu), 0x00435450);  // 0043544A call [0x00922D1C]
    Push(c, 0x1u);  // 00435450 push 0x01
    Push(c, c.edi);  // 00435452 push edi
    CallAt(c, R32(0x922E0Cu), 0x00435459);  // 00435453 call [0x00922E0C]
    c.esp = c.esp + 0x20u;  // 00435459 add esp, 0x20
    Push(c, 0x7F68C8u);  // 0043545C push 0x7F68C8
    c.ecx = c.esp + 0x1Cu;  // 00435461 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0043546A);  // 00435465 call 0x0011EB50
    Push(c, c.eax);  // 0043546A push eax
    c.eax = c.esp + 0x14u;  // 0043546B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0043546F push eax
    Push(c, c.ecx);  // 00435470 push ecx
    c.eax = c.esp;  // 00435471 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00435473 mov [esp+0x2C], esp
    Push(c, 0x41DF30u);  // 00435477 push 0x41DF30
    Push(c, 0x0u);  // 0043547C push 0x00
    Push(c, 0x0u);  // 0043547E push 0x00
    Push(c, 0x0u);  // 00435480 push 0x00
    Push(c, 0x0u);  // 00435482 push 0x00
    W32(c.esp + 0x70u, 0xBu);  // 00435484 mov dword ptr [esp+0x70], 0x0B
    W32(c.eax, c.edi);  // 0043548C mov [eax], edi
    CallAt(c, 0x0045B3B0, 0x00435493);  // 0043548E call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00435493 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00435496 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 0043549A mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x004354A3);  // 0043549E call 0x0011D640
    Push(c, 0x3F000000u);  // 004354A3 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004354AD);  // 004354A8 call 0x0011E4F0
    Push(c, 0x1u);  // 004354AD push 0x01
    Push(c, c.esi);  // 004354AF push esi
    CallAt(c, R32(0x922D14u), 0x004354B6);  // 004354B0 call [0x00922D14]
    Push(c, 0x0u);  // 004354B6 push 0x00
    Push(c, c.esi);  // 004354B8 push esi
    CallAt(c, R32(0x922D1Cu), 0x004354BF);  // 004354B9 call [0x00922D1C]
    Push(c, 0x1u);  // 004354BF push 0x01
    Push(c, c.esi);  // 004354C1 push esi
    CallAt(c, R32(0x922E0Cu), 0x004354C8);  // 004354C2 call [0x00922E0C]
    c.esp = c.esp + 0x1Cu;  // 004354C8 add esp, 0x1C
    Push(c, 0x7F68B8u);  // 004354CB push 0x7F68B8
    c.ecx = c.esp + 0x1Cu;  // 004354D0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004354D9);  // 004354D4 call 0x0011EB50
    Push(c, c.eax);  // 004354D9 push eax
    c.ecx = c.esp + 0x14u;  // 004354DA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004354DE push ecx
    Push(c, c.ecx);  // 004354DF push ecx
    c.eax = c.esp;  // 004354E0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004354E2 mov [esp+0x2C], esp
    Push(c, 0x41DF30u);  // 004354E6 push 0x41DF30
    Push(c, 0x0u);  // 004354EB push 0x00
    Push(c, 0x0u);  // 004354ED push 0x00
    Push(c, 0x0u);  // 004354EF push 0x00
    Push(c, 0x0u);  // 004354F1 push 0x00
    W32(c.esp + 0x70u, 0xCu);  // 004354F3 mov dword ptr [esp+0x70], 0x0C
    W32(c.eax, c.esi);  // 004354FB mov [eax], esi
    CallAt(c, 0x0045B3B0, 0x00435502);  // 004354FD call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00435502 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00435505 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 00435509 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435512);  // 0043550D call 0x0011D640
    Push(c, 0x3F000000u);  // 00435512 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0043551C);  // 00435517 call 0x0011E4F0
    Push(c, 0x1u);  // 0043551C push 0x01
    Push(c, c.ebp);  // 0043551E push ebp
    CallAt(c, R32(0x922D14u), 0x00435525);  // 0043551F call [0x00922D14]
    Push(c, 0x0u);  // 00435525 push 0x00
    Push(c, c.ebp);  // 00435527 push ebp
    CallAt(c, R32(0x922D1Cu), 0x0043552E);  // 00435528 call [0x00922D1C]
    Push(c, 0x1u);  // 0043552E push 0x01
    Push(c, c.ebp);  // 00435530 push ebp
    CallAt(c, R32(0x922E0Cu), 0x00435537);  // 00435531 call [0x00922E0C]
    c.esp = c.esp + 0x1Cu;  // 00435537 add esp, 0x1C
    Push(c, 0x7F68A8u);  // 0043553A push 0x7F68A8
    c.ecx = c.esp + 0x1Cu;  // 0043553F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435548);  // 00435543 call 0x0011EB50
    Push(c, c.eax);  // 00435548 push eax
    c.edx = c.esp + 0x14u;  // 00435549 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0043554D push edx
    Push(c, c.ecx);  // 0043554E push ecx
    c.eax = c.esp;  // 0043554F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00435551 mov [esp+0x2C], esp
    Push(c, 0x41DF30u);  // 00435555 push 0x41DF30
    Push(c, 0x0u);  // 0043555A push 0x00
    Push(c, 0x0u);  // 0043555C push 0x00
    Push(c, 0x0u);  // 0043555E push 0x00
    Push(c, 0x0u);  // 00435560 push 0x00
    W32(c.esp + 0x70u, 0xDu);  // 00435562 mov dword ptr [esp+0x70], 0x0D
    W32(c.eax, c.ebp);  // 0043556A mov [eax], ebp
    CallAt(c, 0x0045B3B0, 0x00435571);  // 0043556C call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00435571 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00435574 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 00435578 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435581);  // 0043557C call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00435581 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x870u);  // 00435586 mov eax, [eax+0x870]
    c.ecx = 0u;  // 0043558C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 00435591 setl cl
    c.eax = c.ecx;  // 00435594 mov eax, ecx
    if (c.eax == 0) goto loc_004355C7;  // 00435598 jz 0x004355C7
    c.ebx = c.ebx;  // 0043559A lea ebx, [ebx]
loc_004355A0:
    Push(c, 0x3E800000u);  // 004355A0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004355AA);  // 004355A5 call 0x0011E4F0
    c.edx = R32(0x921CBCu);  // 004355AA mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x870u);  // 004355B0 mov eax, [edx+0x870]
    c.ecx = 0u;  // 004355B6 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004355B8 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 004355BE setl cl
    c.eax = c.ecx;  // 004355C1 mov eax, ecx
    if (c.eax != 0) goto loc_004355A0;  // 004355C5 jnz 0x004355A0
loc_004355C7:
    Push(c, 0x7F68C8u);  // 004355C7 push 0x7F68C8
    c.ecx = c.esp + 0x1Cu;  // 004355CC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004355D5);  // 004355D0 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004355D5 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x10u);  // 004355DD mov ecx, [esp+0x10]
    c.edx = c.esp + 0x18u;  // 004355E1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004355E5 push edx
    c.eax = c.esp + 0x40u;  // 004355E6 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004355EA push eax
    Push(c, c.ecx);  // 004355EB push ecx
    W32(c.esp + 0x5Cu, 0xEu);  // 004355EC mov dword ptr [esp+0x5C], 0x0E
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004355F4 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004355FA movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00435600 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x0043560C);  // 00435606 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 0043560C mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x48u);  // 00435610 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00435614 mov eax, [esp+0x4C]
    W32(c.esp + 0x44u, c.ecx);  // 00435618 mov [esp+0x44], ecx
    c.esp = c.esp + 0xCu;  // 0043561C add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0043561F lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edx);  // 00435623 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 00435627 mov [esp+0x34], eax
    W32(c.esp + 0x50u, c.ebx);  // 0043562B mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435634);  // 0043562F call 0x0011D640
    Push(c, 0x7F68C8u);  // 00435634 push 0x7F68C8
    c.ecx = c.esp + 0x1Cu;  // 00435639 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435642);  // 0043563D call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00435642 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x10u);  // 0043564A mov ecx, [esp+0x10]
    c.edx = c.esp + 0x18u;  // 0043564E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00435652 push edx
    c.eax = c.esp + 0x40u;  // 00435653 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00435657 push eax
    Push(c, c.ecx);  // 00435658 push ecx
    W32(c.esp + 0x5Cu, 0xFu);  // 00435659 mov dword ptr [esp+0x5C], 0x0F
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00435661 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00435667 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043566D movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x00435679);  // 00435673 call [0x00922620]
    c.ecx = R32(c.esp + 0x50u);  // 00435679 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x48u);  // 0043567D mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00435681 mov eax, [esp+0x4C]
    W32(c.esp + 0x38u, c.ecx);  // 00435685 mov [esp+0x38], ecx
    c.esp = c.esp + 0xCu;  // 00435689 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0043568C lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.edx);  // 00435690 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 00435694 mov [esp+0x28], eax
    W32(c.esp + 0x50u, c.ebx);  // 00435698 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x004356A1);  // 0043569C call 0x0011D640
    c.edx = R32(0x8C5A1Cu);  // 004356A1 mov edx, [0x008C5A1C]
    Push(c, c.edx);  // 004356A7 push edx
    c.eax = c.esp + 0x28u;  // 004356A8 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004356AC push eax
    c.ecx = c.esp + 0x38u;  // 004356AD lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004356B1 push ecx
    Push(c, 0xCE00786Eu);  // 004356B2 push 0xCE00786E
    Push(c, c.edi);  // 004356B7 push edi
    CallAt(c, R32(0x9224C0u), 0x004356BE);  // 004356B8 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 004356BE add esp, 0x14
    Push(c, 0x7F68C8u);  // 004356C1 push 0x7F68C8
    c.ecx = c.esp + 0x1Cu;  // 004356C6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004356CF);  // 004356CA call 0x0011EB50
    Push(c, c.eax);  // 004356CF push eax
    c.edx = c.esp + 0x14u;  // 004356D0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004356D4 push edx
    Push(c, c.ecx);  // 004356D5 push ecx
    c.eax = c.esp;  // 004356D6 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004356D8 mov [esp+0x2C], esp
    Push(c, 0x42DA60u);  // 004356DC push 0x42DA60
    Push(c, 0x0u);  // 004356E1 push 0x00
    Push(c, 0x0u);  // 004356E3 push 0x00
    Push(c, 0x0u);  // 004356E5 push 0x00
    Push(c, 0x0u);  // 004356E7 push 0x00
    W32(c.esp + 0x70u, 0x10u);  // 004356E9 mov dword ptr [esp+0x70], 0x10
    W32(c.eax, c.edi);  // 004356F1 mov [eax], edi
    CallAt(c, 0x0045B3B0, 0x004356F8);  // 004356F3 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 004356F8 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 004356FB lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 004356FF mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435708);  // 00435703 call 0x0011D640
    c.eax = c.esp + 0x20u;  // 00435708 lea eax, [esp+0x20]
    Push(c, 0x7F6894u);  // 0043570C push 0x7F6894
    Push(c, c.eax);  // 00435711 push eax
    CallAt(c, 0x0011D890, 0x00435717);  // 00435712 call 0x0011D890
    c.ecx = R32(c.eax);  // 00435717 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 00435719 add esp, 0x08
    Push(c, c.ecx);  // 0043571C push ecx
    c.eax = 0xCE00786Eu;  // 0043571D mov eax, 0xCE00786E
    Push(c, c.eax);  // 00435722 push eax
    Push(c, c.ecx);  // 00435723 push ecx
    c.eax = c.esp;  // 00435724 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00435726 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0043572A mov [eax], edi
    CallAt(c, 0x00135630, 0x00435731);  // 0043572C call 0x00135630
    c.esp = c.esp + 0xCu;  // 00435731 add esp, 0x0C
    Push(c, 0x7F68B8u);  // 00435734 push 0x7F68B8
    c.ecx = c.esp + 0x1Cu;  // 00435739 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435742);  // 0043573D call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00435742 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x10u);  // 0043574A mov edi, [esp+0x10]
    c.edx = c.esp + 0x18u;  // 0043574E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00435752 push edx
    c.eax = c.esp + 0x40u;  // 00435753 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00435757 push eax
    Push(c, c.edi);  // 00435758 push edi
    W32(c.esp + 0x5Cu, 0x11u);  // 00435759 mov dword ptr [esp+0x5C], 0x11
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00435761 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00435767 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043576D movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x00435779);  // 00435773 call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 00435779 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0043577D mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x50u);  // 00435781 mov eax, [esp+0x50]
    W32(c.esp + 0x3Cu, c.ecx);  // 00435785 mov [esp+0x3C], ecx
    c.esp = c.esp + 0xCu;  // 00435789 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0043578C lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edx);  // 00435790 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 00435794 mov [esp+0x38], eax
    W32(c.esp + 0x50u, c.ebx);  // 00435798 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x004357A1);  // 0043579C call 0x0011D640
    Push(c, 0x7F68B8u);  // 004357A1 push 0x7F68B8
    c.ecx = c.esp + 0x1Cu;  // 004357A6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004357AF);  // 004357AA call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004357AF movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x18u;  // 004357B7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004357BB push ecx
    c.edx = c.esp + 0x40u;  // 004357BC lea edx, [esp+0x40]
    Push(c, c.edx);  // 004357C0 push edx
    Push(c, c.edi);  // 004357C1 push edi
    W32(c.esp + 0x5Cu, 0x12u);  // 004357C2 mov dword ptr [esp+0x5C], 0x12
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004357CA movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004357D0 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004357D6 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004357E2);  // 004357DC call [0x00922620]
    c.ecx = R32(c.esp + 0x4Cu);  // 004357E2 mov ecx, [esp+0x4C]
    c.eax = R32(c.esp + 0x48u);  // 004357E6 mov eax, [esp+0x48]
    c.edx = R32(c.esp + 0x50u);  // 004357EA mov edx, [esp+0x50]
    W32(c.esp + 0x34u, c.ecx);  // 004357EE mov [esp+0x34], ecx
    c.esp = c.esp + 0xCu;  // 004357F2 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004357F5 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.eax);  // 004357F9 mov [esp+0x24], eax
    W32(c.esp + 0x2Cu, c.edx);  // 004357FD mov [esp+0x2C], edx
    W32(c.esp + 0x50u, c.ebx);  // 00435801 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x0043580A);  // 00435805 call 0x0011D640
    c.eax = R32(0x8C5A34u);  // 0043580A mov eax, [0x008C5A34]
    Push(c, c.eax);  // 0043580F push eax
    c.ecx = c.esp + 0x28u;  // 00435810 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00435814 push ecx
    c.edx = c.esp + 0x38u;  // 00435815 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00435819 push edx
    Push(c, 0xCE00786Eu);  // 0043581A push 0xCE00786E
    Push(c, c.esi);  // 0043581F push esi
    CallAt(c, R32(0x9224C0u), 0x00435826);  // 00435820 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 00435826 add esp, 0x14
    Push(c, 0x7F68B8u);  // 00435829 push 0x7F68B8
    c.ecx = c.esp + 0x1Cu;  // 0043582E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435837);  // 00435832 call 0x0011EB50
    Push(c, c.eax);  // 00435837 push eax
    c.eax = c.esp + 0x14u;  // 00435838 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0043583C push eax
    Push(c, c.ecx);  // 0043583D push ecx
    c.eax = c.esp;  // 0043583E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00435840 mov [esp+0x2C], esp
    Push(c, 0x42DA60u);  // 00435844 push 0x42DA60
    Push(c, 0x0u);  // 00435849 push 0x00
    Push(c, 0x0u);  // 0043584B push 0x00
    Push(c, 0x0u);  // 0043584D push 0x00
    Push(c, 0x0u);  // 0043584F push 0x00
    W32(c.esp + 0x70u, 0x13u);  // 00435851 mov dword ptr [esp+0x70], 0x13
    W32(c.eax, c.esi);  // 00435859 mov [eax], esi
    CallAt(c, 0x0045B3B0, 0x00435860);  // 0043585B call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00435860 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00435863 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 00435867 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435870);  // 0043586B call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00435870 lea ecx, [esp+0x20]
    Push(c, 0x7F6880u);  // 00435874 push 0x7F6880
    Push(c, c.ecx);  // 00435879 push ecx
    CallAt(c, 0x0011D890, 0x0043587F);  // 0043587A call 0x0011D890
    c.edx = R32(c.eax);  // 0043587F mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00435881 add esp, 0x08
    Push(c, c.edx);  // 00435884 push edx
    c.eax = 0xCE00786Eu;  // 00435885 mov eax, 0xCE00786E
    Push(c, c.eax);  // 0043588A push eax
    Push(c, c.ecx);  // 0043588B push ecx
    c.eax = c.esp;  // 0043588C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0043588E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00435892 mov [eax], esi
    CallAt(c, 0x00135630, 0x00435899);  // 00435894 call 0x00135630
    c.esp = c.esp + 0xCu;  // 00435899 add esp, 0x0C
    Push(c, 0x7F68A8u);  // 0043589C push 0x7F68A8
    c.ecx = c.esp + 0x1Cu;  // 004358A1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004358AA);  // 004358A5 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004358AA movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 004358B2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004358B6 push eax
    c.ecx = c.esp + 0x40u;  // 004358B7 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004358BB push ecx
    Push(c, c.edi);  // 004358BC push edi
    W32(c.esp + 0x5Cu, 0x14u);  // 004358BD mov dword ptr [esp+0x5C], 0x14
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004358C5 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004358CB movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004358D1 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x004358DD);  // 004358D7 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 004358DD mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x48u);  // 004358E1 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 004358E5 mov eax, [esp+0x4C]
    W32(c.esp + 0x44u, c.ecx);  // 004358E9 mov [esp+0x44], ecx
    c.esp = c.esp + 0xCu;  // 004358ED add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004358F0 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edx);  // 004358F4 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 004358F8 mov [esp+0x34], eax
    W32(c.esp + 0x50u, c.ebx);  // 004358FC mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435905);  // 00435900 call 0x0011D640
    Push(c, 0x7F68A8u);  // 00435905 push 0x7F68A8
    c.ecx = c.esp + 0x1Cu;  // 0043590A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435913);  // 0043590E call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00435913 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x18u;  // 0043591B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0043591F push edx
    c.eax = c.esp + 0x40u;  // 00435920 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00435924 push eax
    Push(c, c.edi);  // 00435925 push edi
    W32(c.esp + 0x5Cu, 0x15u);  // 00435926 mov dword ptr [esp+0x5C], 0x15
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043592E movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00435934 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043593A movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x00435946);  // 00435940 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 00435946 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0043594A mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x50u);  // 0043594E mov eax, [esp+0x50]
    c.esp = c.esp + 0xCu;  // 00435952 add esp, 0x0C
    W32(c.esp + 0x24u, c.ecx);  // 00435955 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 00435959 mov [esp+0x28], edx
    c.ecx = c.esp + 0x18u;  // 0043595D lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.eax);  // 00435961 mov [esp+0x2C], eax
    W32(c.esp + 0x50u, c.ebx);  // 00435965 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x0043596E);  // 00435969 call 0x0011D640
    c.ecx = R32(0x8C5A40u);  // 0043596E mov ecx, [0x008C5A40]
    Push(c, c.ecx);  // 00435974 push ecx
    c.edx = c.esp + 0x28u;  // 00435975 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00435979 push edx
    c.eax = c.esp + 0x38u;  // 0043597A lea eax, [esp+0x38]
    Push(c, c.eax);  // 0043597E push eax
    Push(c, 0xCE00786Eu);  // 0043597F push 0xCE00786E
    Push(c, c.ebp);  // 00435984 push ebp
    CallAt(c, R32(0x9224C0u), 0x0043598B);  // 00435985 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 0043598B add esp, 0x14
    Push(c, 0x7F68A8u);  // 0043598E push 0x7F68A8
    c.ecx = c.esp + 0x1Cu;  // 00435993 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0043599C);  // 00435997 call 0x0011EB50
    Push(c, c.eax);  // 0043599C push eax
    c.ecx = c.esp + 0x14u;  // 0043599D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004359A1 push ecx
    Push(c, c.ecx);  // 004359A2 push ecx
    c.eax = c.esp;  // 004359A3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004359A5 mov [esp+0x2C], esp
    Push(c, 0x42DA60u);  // 004359A9 push 0x42DA60
    Push(c, 0x0u);  // 004359AE push 0x00
    Push(c, 0x0u);  // 004359B0 push 0x00
    Push(c, 0x0u);  // 004359B2 push 0x00
    Push(c, 0x0u);  // 004359B4 push 0x00
    W32(c.esp + 0x70u, 0x16u);  // 004359B6 mov dword ptr [esp+0x70], 0x16
    W32(c.eax, c.ebp);  // 004359BE mov [eax], ebp
    CallAt(c, 0x0045B3B0, 0x004359C5);  // 004359C0 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 004359C5 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 004359C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 004359CC mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x004359D5);  // 004359D0 call 0x0011D640
    Push(c, 0x7F6868u);  // 004359D5 push 0x7F6868
    c.ecx = c.esp + 0x20u;  // 004359DA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004359E3);  // 004359DE call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004359E3 movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x18u;  // 004359EB lea edx, [esp+0x18]
    Push(c, c.edx);  // 004359EF push edx
    Push(c, c.eax);  // 004359F0 push eax
    Push(c, c.ecx);  // 004359F1 push ecx
    c.ecx = R32(0x921CBCu);  // 004359F2 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 004359F8 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 004359FE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00435A00 mov [esp+0x2C], esp
    Push(c, 0x41FE40u);  // 00435A04 push 0x41FE40
    Push(c, 0x0u);  // 00435A09 push 0x00
    Push(c, 0x0u);  // 00435A0B push 0x00
    Push(c, 0x0u);  // 00435A0D push 0x00
    Push(c, 0x0u);  // 00435A0F push 0x00
    W32(c.esp + 0x70u, 0x17u);  // 00435A11 mov dword ptr [esp+0x70], 0x17
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00435A19 movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 00435A1F mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00435A26);  // 00435A21 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00435A26 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 00435A29 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.ebx);  // 00435A2D mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435A36);  // 00435A31 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 00435A36 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00435A3A pop edi
    c.esi = Pop(c);  // 00435A3B pop esi
    c.ebp = Pop(c);  // 00435A3C pop ebp
    W32(c.fs_base, c.ecx);  // 00435A3D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00435A44 pop ebx
    c.esp = c.esp + 0x44u;  // 00435A45 add esp, 0x44
    return Ret(c);  // 00435A48 ret
}

// BroLvl_prologue_DynArray_Reserve12_PROLOGUE_DynArray_ResizeInt_PROLOGUE (0043C390): calls DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, BroLvl_prologue_WaitLoop_431840, Scr_Free (4 times); sets to 1 the byte +0x54 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_DynArray_Reserve12_PROLOGUE_DynArray_ResizeInt_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0043C390 push 0xFFFFFFFF
    Push(c, 0x33C8C9u);  // 0043C392 push 0x33C8C9
    c.eax = R32(c.fs_base);  // 0043C397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043C39D push eax
    W32(c.fs_base, c.esp);  // 0043C39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0043C3A5 sub esp, 0x3C
    Push(c, c.ebx);  // 0043C3A8 push ebx
    Push(c, c.ebp);  // 0043C3A9 push ebp
    c.ebx = 0u;  // 0043C3AA xor ebx, ebx
    Push(c, c.esi);  // 0043C3AC push esi
    Push(c, c.edi);  // 0043C3AD push edi
    W32(c.esp + 0x34u, c.ebx);  // 0043C3AE mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0043C3B2 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 0043C3B6 mov [esp+0x3C], ebx
    W32(c.esp + 0x54u, c.ebx);  // 0043C3BA mov [esp+0x54], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0043C3BE mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0043C3C2 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0043C3C6 mov [esp+0x30], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0043C3CA mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0043C3CE mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0043C3D2 mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0043C3D6 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0043C3DA mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0043C3DE mov [esp+0x18], ebx
    LoadSS(c, 0, R32(0x7F71F8u));  // 0043C3E2 movss xmm0, dword ptr [0x007F71F8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C3EA movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F71F4u));  // 0043C3F0 movss xmm0, dword ptr [0x007F71F4]
    Push(c, 0x4u);  // 0043C3F8 push 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C3FA movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F71F0u));  // 0043C400 movss xmm0, dword ptr [0x007F71F0]
    c.edi = 0x1u;  // 0043C408 mov edi, 0x01
    Push(c, c.edi);  // 0043C40D push edi
    c.ecx = c.esp + 0x3Cu;  // 0043C40E lea ecx, [esp+0x3C]
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 0043C412 mov byte ptr [esp+0x5C], 0x03
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043C417 movss [esp+0x50], xmm0
    CallAt(c, 0x0045CDE0, 0x0043C422);  // 0043C41D call 0x0045CDE0
    c.ebp = R32(c.esp + 0x34u);  // 0043C422 mov ebp, [esp+0x34]
    c.ecx = R32(c.esp + 0x40u);  // 0043C426 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043C42A mov edx, [esp+0x44]
    c.eax = c.ebp;  // 0043C42E mov eax, ebp
    W32(c.eax, c.ecx);  // 0043C430 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0043C432 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 0043C436 mov [eax+0x04], edx
    Push(c, 0x4u);  // 0043C439 push 0x04
    W32(c.eax + 0x8u, c.ecx);  // 0043C43B mov [eax+0x08], ecx
    Push(c, c.edi);  // 0043C43E push edi
    c.ecx = c.esp + 0x30u;  // 0043C43F lea ecx, [esp+0x30]
    CallAt(c, 0x0045C620, 0x0043C448);  // 0043C443 call 0x0045C620
    LoadSS(c, 0, R32(0x7F71ECu));  // 0043C448 movss xmm0, dword ptr [0x007F71EC]
    ua = R32(c.esp + 0x3Cu); ub = c.edi;
    c.esi = R32(c.esp + 0x28u);  // 0043C454 mov esi, [esp+0x28]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C458 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F71E8u));  // 0043C45E movss xmm0, dword ptr [0x007F71E8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C466 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F71E4u));  // 0043C46C movss xmm0, dword ptr [0x007F71E4]
    W32(c.esi, 0x3A3184u);  // 0043C474 mov dword ptr [esi], 0x3A3184
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C47A movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C480 jnbe 0x0043C493
        Push(c, 0x5u);  // 0043C482 push 0x05
        Push(c, 0x2u);  // 0043C484 push 0x02
        c.ecx = c.esp + 0x3Cu;  // 0043C486 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043C48F);  // 0043C48A call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043C48F mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043C493 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043C497 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043C49B mov ecx, [esp+0x48]
    W32(c.ebp + 0xCu, c.edx);  // 0043C49F mov [ebp+0x0C], edx
    W32(c.ebp + 0x10u, c.eax);  // 0043C4A2 mov [ebp+0x10], eax
    ua = R32(c.esp + 0x30u); ub = c.edi;
    W32(c.ebp + 0x14u, c.ecx);  // 0043C4A9 mov [ebp+0x14], ecx
    if (ua <= ub) {  // 0043C4AC jnbe 0x0043C4BF
        Push(c, 0x5u);  // 0043C4AE push 0x05
        Push(c, 0x2u);  // 0043C4B0 push 0x02
        c.ecx = c.esp + 0x30u;  // 0043C4B2 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043C4BB);  // 0043C4B6 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043C4BB mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F71E0u));  // 0043C4BF movss xmm0, dword ptr [0x007F71E0]
    ua = R32(c.esp + 0x3Cu); ub = 0x2u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C4CC movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F71DCu));  // 0043C4D2 movss xmm0, dword ptr [0x007F71DC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C4DA movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F71D8u));  // 0043C4E0 movss xmm0, dword ptr [0x007F71D8]
    W32(c.esi + 0x4u, 0x1A0899E6u);  // 0043C4E8 mov dword ptr [esi+0x04], 0x1A0899E6
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C4EF movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C4F5 jnbe 0x0043C508
        Push(c, 0x6u);  // 0043C4F7 push 0x06
        Push(c, 0x3u);  // 0043C4F9 push 0x03
        c.ecx = c.esp + 0x3Cu;  // 0043C4FB lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043C504);  // 0043C4FF call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043C504 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043C508 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043C50C mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043C510 mov ecx, [esp+0x48]
    W32(c.ebp + 0x18u, c.edx);  // 0043C514 mov [ebp+0x18], edx
    W32(c.ebp + 0x1Cu, c.eax);  // 0043C517 mov [ebp+0x1C], eax
    ua = R32(c.esp + 0x30u); ub = 0x2u;
    W32(c.ebp + 0x20u, c.ecx);  // 0043C51F mov [ebp+0x20], ecx
    if (ua <= ub) {  // 0043C522 jnbe 0x0043C535
        Push(c, 0x6u);  // 0043C524 push 0x06
        Push(c, 0x3u);  // 0043C526 push 0x03
        c.ecx = c.esp + 0x30u;  // 0043C528 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043C531);  // 0043C52C call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043C531 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F71D4u));  // 0043C535 movss xmm0, dword ptr [0x007F71D4]
    ua = R32(c.esp + 0x3Cu); ub = 0x3u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C542 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F71D0u));  // 0043C548 movss xmm0, dword ptr [0x007F71D0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C550 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F71CCu));  // 0043C556 movss xmm0, dword ptr [0x007F71CC]
    W32(c.esi + 0x8u, 0x38B00Bu);  // 0043C55E mov dword ptr [esi+0x08], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C565 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C56B jnbe 0x0043C57E
        Push(c, 0x7u);  // 0043C56D push 0x07
        Push(c, 0x4u);  // 0043C56F push 0x04
        c.ecx = c.esp + 0x3Cu;  // 0043C571 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043C57A);  // 0043C575 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043C57A mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043C57E mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043C582 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043C586 mov ecx, [esp+0x48]
    W32(c.ebp + 0x24u, c.edx);  // 0043C58A mov [ebp+0x24], edx
    W32(c.ebp + 0x28u, c.eax);  // 0043C58D mov [ebp+0x28], eax
    ua = R32(c.esp + 0x30u); ub = 0x3u;
    W32(c.ebp + 0x2Cu, c.ecx);  // 0043C595 mov [ebp+0x2C], ecx
    if (ua <= ub) {  // 0043C598 jnbe 0x0043C5AB
        Push(c, 0x7u);  // 0043C59A push 0x07
        Push(c, 0x4u);  // 0043C59C push 0x04
        c.ecx = c.esp + 0x30u;  // 0043C59E lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043C5A7);  // 0043C5A2 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043C5A7 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F71C8u));  // 0043C5AB movss xmm0, dword ptr [0x007F71C8]
    ua = R32(c.esp + 0x3Cu); ub = 0x4u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C5B8 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F71C4u));  // 0043C5BE movss xmm0, dword ptr [0x007F71C4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C5C6 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F71C0u));  // 0043C5CC movss xmm0, dword ptr [0x007F71C0]
    W32(c.esi + 0xCu, 0x6488A13u);  // 0043C5D4 mov dword ptr [esi+0x0C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C5DB movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C5E1 jnbe 0x0043C5F4
        Push(c, 0x8u);  // 0043C5E3 push 0x08
        Push(c, 0x5u);  // 0043C5E5 push 0x05
        c.ecx = c.esp + 0x3Cu;  // 0043C5E7 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043C5F0);  // 0043C5EB call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043C5F0 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043C5F4 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043C5F8 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043C5FC mov ecx, [esp+0x48]
    W32(c.ebp + 0x30u, c.edx);  // 0043C600 mov [ebp+0x30], edx
    W32(c.ebp + 0x34u, c.eax);  // 0043C603 mov [ebp+0x34], eax
    ua = R32(c.esp + 0x30u); ub = 0x4u;
    W32(c.ebp + 0x38u, c.ecx);  // 0043C60B mov [ebp+0x38], ecx
    if (ua <= ub) {  // 0043C60E jnbe 0x0043C621
        Push(c, 0x8u);  // 0043C610 push 0x08
        Push(c, 0x5u);  // 0043C612 push 0x05
        c.ecx = c.esp + 0x30u;  // 0043C614 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043C61D);  // 0043C618 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043C61D mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F71BCu));  // 0043C621 movss xmm0, dword ptr [0x007F71BC]
    ua = R32(c.esp + 0x3Cu); ub = 0x5u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C62E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F71B8u));  // 0043C634 movss xmm0, dword ptr [0x007F71B8]
    c.edi = 0x33AA34u;  // 0043C63C mov edi, 0x33AA34
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C641 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F71B4u));  // 0043C647 movss xmm0, dword ptr [0x007F71B4]
    W32(c.esi + 0x10u, c.edi);  // 0043C64F mov [esi+0x10], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C652 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C658 jnbe 0x0043C66B
        Push(c, 0x9u);  // 0043C65A push 0x09
        Push(c, 0x6u);  // 0043C65C push 0x06
        c.ecx = c.esp + 0x3Cu;  // 0043C65E lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043C667);  // 0043C662 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043C667 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043C66B mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043C66F mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043C673 mov ecx, [esp+0x48]
    W32(c.ebp + 0x3Cu, c.edx);  // 0043C677 mov [ebp+0x3C], edx
    W32(c.ebp + 0x40u, c.eax);  // 0043C67A mov [ebp+0x40], eax
    ua = R32(c.esp + 0x30u); ub = 0x5u;
    W32(c.ebp + 0x44u, c.ecx);  // 0043C682 mov [ebp+0x44], ecx
    if (ua <= ub) {  // 0043C685 jnbe 0x0043C698
        Push(c, 0x9u);  // 0043C687 push 0x09
        Push(c, 0x6u);  // 0043C689 push 0x06
        c.ecx = c.esp + 0x30u;  // 0043C68B lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043C694);  // 0043C68F call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043C694 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F71B0u));  // 0043C698 movss xmm0, dword ptr [0x007F71B0]
    ua = R32(c.esp + 0x3Cu); ub = 0x6u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C6A5 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F71ACu));  // 0043C6AB movss xmm0, dword ptr [0x007F71AC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C6B3 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F71A8u));  // 0043C6B9 movss xmm0, dword ptr [0x007F71A8]
    W32(c.esi + 0x14u, c.edi);  // 0043C6C1 mov [esi+0x14], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C6C4 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C6CA jnbe 0x0043C6DD
        Push(c, 0xAu);  // 0043C6CC push 0x0A
        Push(c, 0x7u);  // 0043C6CE push 0x07
        c.ecx = c.esp + 0x3Cu;  // 0043C6D0 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043C6D9);  // 0043C6D4 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043C6D9 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043C6DD mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043C6E1 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043C6E5 mov ecx, [esp+0x48]
    W32(c.ebp + 0x48u, c.edx);  // 0043C6E9 mov [ebp+0x48], edx
    W32(c.ebp + 0x4Cu, c.eax);  // 0043C6EC mov [ebp+0x4C], eax
    ua = R32(c.esp + 0x30u); ub = 0x6u;
    W32(c.ebp + 0x50u, c.ecx);  // 0043C6F4 mov [ebp+0x50], ecx
    if (ua <= ub) {  // 0043C6F7 jnbe 0x0043C70A
        Push(c, 0xAu);  // 0043C6F9 push 0x0A
        Push(c, 0x7u);  // 0043C6FB push 0x07
        c.ecx = c.esp + 0x30u;  // 0043C6FD lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043C706);  // 0043C701 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043C706 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F71A4u));  // 0043C70A movss xmm0, dword ptr [0x007F71A4]
    ua = R32(c.esp + 0x3Cu); ub = 0x7u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C717 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F71A0u));  // 0043C71D movss xmm0, dword ptr [0x007F71A0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C725 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F719Cu));  // 0043C72B movss xmm0, dword ptr [0x007F719C]
    W32(c.esi + 0x18u, c.edi);  // 0043C733 mov [esi+0x18], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C736 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C73C jnbe 0x0043C74F
        Push(c, 0xBu);  // 0043C73E push 0x0B
        Push(c, 0x8u);  // 0043C740 push 0x08
        c.ecx = c.esp + 0x3Cu;  // 0043C742 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043C74B);  // 0043C746 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043C74B mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043C74F mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043C753 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043C757 mov ecx, [esp+0x48]
    W32(c.ebp + 0x54u, c.edx);  // 0043C75B mov [ebp+0x54], edx
    W32(c.ebp + 0x58u, c.eax);  // 0043C75E mov [ebp+0x58], eax
    ua = R32(c.esp + 0x30u); ub = 0x7u;
    W32(c.ebp + 0x5Cu, c.ecx);  // 0043C766 mov [ebp+0x5C], ecx
    if (ua <= ub) {  // 0043C769 jnbe 0x0043C77C
        Push(c, 0xBu);  // 0043C76B push 0x0B
        Push(c, 0x8u);  // 0043C76D push 0x08
        c.ecx = c.esp + 0x30u;  // 0043C76F lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043C778);  // 0043C773 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043C778 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F7198u));  // 0043C77C movss xmm0, dword ptr [0x007F7198]
    ua = R32(c.esp + 0x3Cu); ub = 0x8u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C789 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7194u));  // 0043C78F movss xmm0, dword ptr [0x007F7194]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C797 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7190u));  // 0043C79D movss xmm0, dword ptr [0x007F7190]
    W32(c.esi + 0x1Cu, 0x6488A13u);  // 0043C7A5 mov dword ptr [esi+0x1C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C7AC movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C7B2 jnbe 0x0043C7C5
        Push(c, 0xCu);  // 0043C7B4 push 0x0C
        Push(c, 0x9u);  // 0043C7B6 push 0x09
        c.ecx = c.esp + 0x3Cu;  // 0043C7B8 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043C7C1);  // 0043C7BC call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043C7C1 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043C7C5 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043C7C9 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043C7CD mov ecx, [esp+0x48]
    W32(c.ebp + 0x60u, c.edx);  // 0043C7D1 mov [ebp+0x60], edx
    W32(c.ebp + 0x64u, c.eax);  // 0043C7D4 mov [ebp+0x64], eax
    ua = R32(c.esp + 0x30u); ub = 0x8u;
    W32(c.ebp + 0x68u, c.ecx);  // 0043C7DC mov [ebp+0x68], ecx
    if (ua <= ub) {  // 0043C7DF jnbe 0x0043C7F2
        Push(c, 0xCu);  // 0043C7E1 push 0x0C
        Push(c, 0x9u);  // 0043C7E3 push 0x09
        c.ecx = c.esp + 0x30u;  // 0043C7E5 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043C7EE);  // 0043C7E9 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043C7EE mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F718Cu));  // 0043C7F2 movss xmm0, dword ptr [0x007F718C]
    ua = R32(c.esp + 0x3Cu); ub = 0x9u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C7FF movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7188u));  // 0043C805 movss xmm0, dword ptr [0x007F7188]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C80D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7184u));  // 0043C813 movss xmm0, dword ptr [0x007F7184]
    W32(c.esi + 0x20u, 0x6488A13u);  // 0043C81B mov dword ptr [esi+0x20], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C822 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C828 jnbe 0x0043C83B
        Push(c, 0xDu);  // 0043C82A push 0x0D
        Push(c, 0xAu);  // 0043C82C push 0x0A
        c.ecx = c.esp + 0x3Cu;  // 0043C82E lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043C837);  // 0043C832 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043C837 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043C83B mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043C83F mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043C843 mov ecx, [esp+0x48]
    W32(c.ebp + 0x6Cu, c.edx);  // 0043C847 mov [ebp+0x6C], edx
    W32(c.ebp + 0x70u, c.eax);  // 0043C84A mov [ebp+0x70], eax
    ua = R32(c.esp + 0x30u); ub = 0x9u;
    W32(c.ebp + 0x74u, c.ecx);  // 0043C852 mov [ebp+0x74], ecx
    if (ua > ub) {  // 0043C855 jbe 0x0043C85C
        c.eax = c.esi + 0x24u;  // 0043C857 lea eax, [esi+0x24]
        goto loc_0043C870;  // 0043C85A jmp 0x0043C870
    }
    Push(c, 0xDu);  // 0043C85C push 0x0D
    Push(c, 0xAu);  // 0043C85E push 0x0A
    c.ecx = c.esp + 0x30u;  // 0043C860 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C620, 0x0043C869);  // 0043C864 call 0x0045C620
    c.eax = R32(c.esp + 0x28u);  // 0043C869 mov eax, [esp+0x28]
    c.eax = c.eax + 0x24u;  // 0043C86D add eax, 0x24
loc_0043C870:
    LoadSS(c, 0, R32(0x7F7180u));  // 0043C870 movss xmm0, dword ptr [0x007F7180]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C878 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F717Cu));  // 0043C87E movss xmm0, dword ptr [0x007F717C]
    Push(c, 0x4u);  // 0043C886 push 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C888 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F7178u));  // 0043C88E movss xmm0, dword ptr [0x007F7178]
    Push(c, 0x1u);  // 0043C896 push 0x01
    c.ecx = c.esp + 0x24u;  // 0043C898 lea ecx, [esp+0x24]
    W32(c.eax, 0x6488A13u);  // 0043C89C mov dword ptr [eax], 0x6488A13
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043C8A2 movss [esp+0x50], xmm0
    CallAt(c, 0x0045CDE0, 0x0043C8AD);  // 0043C8A8 call 0x0045CDE0
    c.esi = R32(c.esp + 0x1Cu);  // 0043C8AD mov esi, [esp+0x1C]
    c.eax = R32(c.esp + 0x40u);  // 0043C8B1 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043C8B5 mov ecx, [esp+0x44]
    c.edx = c.esi;  // 0043C8B9 mov edx, esi
    W32(c.edx, c.eax);  // 0043C8BB mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 0043C8BD mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.ecx);  // 0043C8C1 mov [edx+0x04], ecx
    Push(c, 0x4u);  // 0043C8C4 push 0x04
    Push(c, 0x1u);  // 0043C8C6 push 0x01
    c.ecx = c.esp + 0x18u;  // 0043C8C8 lea ecx, [esp+0x18]
    W32(c.edx + 0x8u, c.eax);  // 0043C8CC mov [edx+0x08], eax
    CallAt(c, 0x0045C620, 0x0043C8D4);  // 0043C8CF call 0x0045C620
    LoadSS(c, 0, R32(0x7F7174u));  // 0043C8D4 movss xmm0, dword ptr [0x007F7174]
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.edi = R32(c.esp + 0x10u);  // 0043C8E1 mov edi, [esp+0x10]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C8E5 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7170u));  // 0043C8EB movss xmm0, dword ptr [0x007F7170]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C8F3 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F716Cu));  // 0043C8F9 movss xmm0, dword ptr [0x007F716C]
    W32(c.edi, 0x38B00Bu);  // 0043C901 mov dword ptr [edi], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C907 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C90D jnbe 0x0043C920
        Push(c, 0x5u);  // 0043C90F push 0x05
        Push(c, 0x2u);  // 0043C911 push 0x02
        c.ecx = c.esp + 0x24u;  // 0043C913 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043C91C);  // 0043C917 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043C91C mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043C920 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043C924 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043C928 mov eax, [esp+0x48]
    W32(c.esi + 0xCu, c.ecx);  // 0043C92C mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.edx);  // 0043C92F mov [esi+0x10], edx
    W32(c.esi + 0x14u, c.eax);  // 0043C932 mov [esi+0x14], eax
    if (R32(c.esp + 0x18u) <= 0x1u) {  // 0043C93A jnbe 0x0043C94D
        Push(c, 0x5u);  // 0043C93C push 0x05
        Push(c, 0x2u);  // 0043C93E push 0x02
        c.ecx = c.esp + 0x18u;  // 0043C940 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043C949);  // 0043C944 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043C949 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7168u));  // 0043C94D movss xmm0, dword ptr [0x007F7168]
    ua = R32(c.esp + 0x24u); ub = 0x2u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C95A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7164u));  // 0043C960 movss xmm0, dword ptr [0x007F7164]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C968 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7160u));  // 0043C96E movss xmm0, dword ptr [0x007F7160]
    W32(c.edi + 0x4u, 0x38B00Bu);  // 0043C976 mov dword ptr [edi+0x04], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C97D movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C983 jnbe 0x0043C996
        Push(c, 0x6u);  // 0043C985 push 0x06
        Push(c, 0x3u);  // 0043C987 push 0x03
        c.ecx = c.esp + 0x24u;  // 0043C989 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043C992);  // 0043C98D call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043C992 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043C996 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043C99A mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043C99E mov eax, [esp+0x48]
    W32(c.esi + 0x18u, c.ecx);  // 0043C9A2 mov [esi+0x18], ecx
    W32(c.esi + 0x1Cu, c.edx);  // 0043C9A5 mov [esi+0x1C], edx
    W32(c.esi + 0x20u, c.eax);  // 0043C9A8 mov [esi+0x20], eax
    if (R32(c.esp + 0x18u) <= 0x2u) {  // 0043C9B0 jnbe 0x0043C9C3
        Push(c, 0x6u);  // 0043C9B2 push 0x06
        Push(c, 0x3u);  // 0043C9B4 push 0x03
        c.ecx = c.esp + 0x18u;  // 0043C9B6 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043C9BF);  // 0043C9BA call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043C9BF mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F715Cu));  // 0043C9C3 movss xmm0, dword ptr [0x007F715C]
    ua = R32(c.esp + 0x24u); ub = 0x3u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C9D0 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7158u));  // 0043C9D6 movss xmm0, dword ptr [0x007F7158]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C9DE movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7154u));  // 0043C9E4 movss xmm0, dword ptr [0x007F7154]
    W32(c.edi + 0x8u, 0x38B00Bu);  // 0043C9EC mov dword ptr [edi+0x08], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C9F3 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C9F9 jnbe 0x0043CA0C
        Push(c, 0x7u);  // 0043C9FB push 0x07
        Push(c, 0x4u);  // 0043C9FD push 0x04
        c.ecx = c.esp + 0x24u;  // 0043C9FF lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CA08);  // 0043CA03 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CA08 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CA0C mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CA10 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CA14 mov eax, [esp+0x48]
    W32(c.esi + 0x24u, c.ecx);  // 0043CA18 mov [esi+0x24], ecx
    W32(c.esi + 0x28u, c.edx);  // 0043CA1B mov [esi+0x28], edx
    W32(c.esi + 0x2Cu, c.eax);  // 0043CA1E mov [esi+0x2C], eax
    if (R32(c.esp + 0x18u) <= 0x3u) {  // 0043CA26 jnbe 0x0043CA39
        Push(c, 0x7u);  // 0043CA28 push 0x07
        Push(c, 0x4u);  // 0043CA2A push 0x04
        c.ecx = c.esp + 0x18u;  // 0043CA2C lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CA35);  // 0043CA30 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CA35 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7150u));  // 0043CA39 movss xmm0, dword ptr [0x007F7150]
    ua = R32(c.esp + 0x24u); ub = 0x4u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CA46 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F714Cu));  // 0043CA4C movss xmm0, dword ptr [0x007F714C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CA54 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7148u));  // 0043CA5A movss xmm0, dword ptr [0x007F7148]
    W32(c.edi + 0xCu, 0x38B00Bu);  // 0043CA62 mov dword ptr [edi+0x0C], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CA69 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CA6F jnbe 0x0043CA82
        Push(c, 0x8u);  // 0043CA71 push 0x08
        Push(c, 0x5u);  // 0043CA73 push 0x05
        c.ecx = c.esp + 0x24u;  // 0043CA75 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CA7E);  // 0043CA79 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CA7E mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CA82 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CA86 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CA8A mov eax, [esp+0x48]
    W32(c.esi + 0x30u, c.ecx);  // 0043CA8E mov [esi+0x30], ecx
    W32(c.esi + 0x34u, c.edx);  // 0043CA91 mov [esi+0x34], edx
    W32(c.esi + 0x38u, c.eax);  // 0043CA94 mov [esi+0x38], eax
    if (R32(c.esp + 0x18u) <= 0x4u) {  // 0043CA9C jnbe 0x0043CAAF
        Push(c, 0x8u);  // 0043CA9E push 0x08
        Push(c, 0x5u);  // 0043CAA0 push 0x05
        c.ecx = c.esp + 0x18u;  // 0043CAA2 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CAAB);  // 0043CAA6 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CAAB mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7144u));  // 0043CAAF movss xmm0, dword ptr [0x007F7144]
    ua = R32(c.esp + 0x24u); ub = 0x5u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CABC movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7140u));  // 0043CAC2 movss xmm0, dword ptr [0x007F7140]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CACA movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F713Cu));  // 0043CAD0 movss xmm0, dword ptr [0x007F713C]
    W32(c.edi + 0x10u, 0x38B00Bu);  // 0043CAD8 mov dword ptr [edi+0x10], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CADF movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CAE5 jnbe 0x0043CAF8
        Push(c, 0x9u);  // 0043CAE7 push 0x09
        Push(c, 0x6u);  // 0043CAE9 push 0x06
        c.ecx = c.esp + 0x24u;  // 0043CAEB lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CAF4);  // 0043CAEF call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CAF4 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CAF8 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CAFC mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CB00 mov eax, [esp+0x48]
    W32(c.esi + 0x3Cu, c.ecx);  // 0043CB04 mov [esi+0x3C], ecx
    W32(c.esi + 0x40u, c.edx);  // 0043CB07 mov [esi+0x40], edx
    W32(c.esi + 0x44u, c.eax);  // 0043CB0A mov [esi+0x44], eax
    if (R32(c.esp + 0x18u) <= 0x5u) {  // 0043CB12 jnbe 0x0043CB25
        Push(c, 0x9u);  // 0043CB14 push 0x09
        Push(c, 0x6u);  // 0043CB16 push 0x06
        c.ecx = c.esp + 0x18u;  // 0043CB18 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CB21);  // 0043CB1C call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CB21 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7138u));  // 0043CB25 movss xmm0, dword ptr [0x007F7138]
    ua = R32(c.esp + 0x24u); ub = 0x6u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CB32 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7134u));  // 0043CB38 movss xmm0, dword ptr [0x007F7134]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CB40 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7130u));  // 0043CB46 movss xmm0, dword ptr [0x007F7130]
    W32(c.edi + 0x14u, 0x38B00Bu);  // 0043CB4E mov dword ptr [edi+0x14], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CB55 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CB5B jnbe 0x0043CB6E
        Push(c, 0xAu);  // 0043CB5D push 0x0A
        Push(c, 0x7u);  // 0043CB5F push 0x07
        c.ecx = c.esp + 0x24u;  // 0043CB61 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CB6A);  // 0043CB65 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CB6A mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CB6E mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CB72 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CB76 mov eax, [esp+0x48]
    W32(c.esi + 0x48u, c.ecx);  // 0043CB7A mov [esi+0x48], ecx
    W32(c.esi + 0x4Cu, c.edx);  // 0043CB7D mov [esi+0x4C], edx
    W32(c.esi + 0x50u, c.eax);  // 0043CB80 mov [esi+0x50], eax
    if (R32(c.esp + 0x18u) <= 0x6u) {  // 0043CB88 jnbe 0x0043CB9B
        Push(c, 0xAu);  // 0043CB8A push 0x0A
        Push(c, 0x7u);  // 0043CB8C push 0x07
        c.ecx = c.esp + 0x18u;  // 0043CB8E lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CB97);  // 0043CB92 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CB97 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F712Cu));  // 0043CB9B movss xmm0, dword ptr [0x007F712C]
    ua = R32(c.esp + 0x24u); ub = 0x7u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CBA8 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7128u));  // 0043CBAE movss xmm0, dword ptr [0x007F7128]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CBB6 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7124u));  // 0043CBBC movss xmm0, dword ptr [0x007F7124]
    W32(c.edi + 0x18u, 0x1A0899E6u);  // 0043CBC4 mov dword ptr [edi+0x18], 0x1A0899E6
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CBCB movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CBD1 jnbe 0x0043CBE4
        Push(c, 0xBu);  // 0043CBD3 push 0x0B
        Push(c, 0x8u);  // 0043CBD5 push 0x08
        c.ecx = c.esp + 0x24u;  // 0043CBD7 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CBE0);  // 0043CBDB call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CBE0 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CBE4 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CBE8 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CBEC mov eax, [esp+0x48]
    W32(c.esi + 0x54u, c.ecx);  // 0043CBF0 mov [esi+0x54], ecx
    W32(c.esi + 0x58u, c.edx);  // 0043CBF3 mov [esi+0x58], edx
    W32(c.esi + 0x5Cu, c.eax);  // 0043CBF6 mov [esi+0x5C], eax
    if (R32(c.esp + 0x18u) <= 0x7u) {  // 0043CBFE jnbe 0x0043CC11
        Push(c, 0xBu);  // 0043CC00 push 0x0B
        Push(c, 0x8u);  // 0043CC02 push 0x08
        c.ecx = c.esp + 0x18u;  // 0043CC04 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CC0D);  // 0043CC08 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CC0D mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7120u));  // 0043CC11 movss xmm0, dword ptr [0x007F7120]
    ua = R32(c.esp + 0x24u); ub = 0x8u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CC1E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F711Cu));  // 0043CC24 movss xmm0, dword ptr [0x007F711C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CC2C movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6FE4u));  // 0043CC32 movss xmm0, dword ptr [0x007F6FE4]
    W32(c.edi + 0x1Cu, 0x38B00Bu);  // 0043CC3A mov dword ptr [edi+0x1C], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CC41 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CC47 jnbe 0x0043CC5A
        Push(c, 0xCu);  // 0043CC49 push 0x0C
        Push(c, 0x9u);  // 0043CC4B push 0x09
        c.ecx = c.esp + 0x24u;  // 0043CC4D lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CC56);  // 0043CC51 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CC56 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CC5A mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CC5E mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CC62 mov eax, [esp+0x48]
    W32(c.esi + 0x60u, c.ecx);  // 0043CC66 mov [esi+0x60], ecx
    W32(c.esi + 0x64u, c.edx);  // 0043CC69 mov [esi+0x64], edx
    W32(c.esi + 0x68u, c.eax);  // 0043CC6C mov [esi+0x68], eax
    if (R32(c.esp + 0x18u) <= 0x8u) {  // 0043CC74 jnbe 0x0043CC87
        Push(c, 0xCu);  // 0043CC76 push 0x0C
        Push(c, 0x9u);  // 0043CC78 push 0x09
        c.ecx = c.esp + 0x18u;  // 0043CC7A lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CC83);  // 0043CC7E call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CC83 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7118u));  // 0043CC87 movss xmm0, dword ptr [0x007F7118]
    ua = R32(c.esp + 0x24u); ub = 0x9u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CC94 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7114u));  // 0043CC9A movss xmm0, dword ptr [0x007F7114]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CCA2 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7110u));  // 0043CCA8 movss xmm0, dword ptr [0x007F7110]
    W32(c.edi + 0x20u, 0x38B00Bu);  // 0043CCB0 mov dword ptr [edi+0x20], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CCB7 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CCBD jnbe 0x0043CCD0
        Push(c, 0xDu);  // 0043CCBF push 0x0D
        Push(c, 0xAu);  // 0043CCC1 push 0x0A
        c.ecx = c.esp + 0x24u;  // 0043CCC3 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CCCC);  // 0043CCC7 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CCCC mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CCD0 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CCD4 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CCD8 mov eax, [esp+0x48]
    W32(c.esi + 0x6Cu, c.ecx);  // 0043CCDC mov [esi+0x6C], ecx
    W32(c.esi + 0x70u, c.edx);  // 0043CCDF mov [esi+0x70], edx
    W32(c.esi + 0x74u, c.eax);  // 0043CCE2 mov [esi+0x74], eax
    if (R32(c.esp + 0x18u) <= 0x9u) {  // 0043CCEA jnbe 0x0043CCFD
        Push(c, 0xDu);  // 0043CCEC push 0x0D
        Push(c, 0xAu);  // 0043CCEE push 0x0A
        c.ecx = c.esp + 0x18u;  // 0043CCF0 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CCF9);  // 0043CCF4 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CCF9 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F710Cu));  // 0043CCFD movss xmm0, dword ptr [0x007F710C]
    ua = R32(c.esp + 0x24u); ub = 0xAu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CD0A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7108u));  // 0043CD10 movss xmm0, dword ptr [0x007F7108]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CD18 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7104u));  // 0043CD1E movss xmm0, dword ptr [0x007F7104]
    W32(c.edi + 0x24u, 0x6488A13u);  // 0043CD26 mov dword ptr [edi+0x24], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CD2D movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CD33 jnbe 0x0043CD46
        Push(c, 0xEu);  // 0043CD35 push 0x0E
        Push(c, 0xBu);  // 0043CD37 push 0x0B
        c.ecx = c.esp + 0x24u;  // 0043CD39 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CD42);  // 0043CD3D call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CD42 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CD46 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CD4A mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CD4E mov eax, [esp+0x48]
    W32(c.esi + 0x78u, c.ecx);  // 0043CD52 mov [esi+0x78], ecx
    W32(c.esi + 0x7Cu, c.edx);  // 0043CD55 mov [esi+0x7C], edx
    W32(c.esi + 0x80u, c.eax);  // 0043CD58 mov [esi+0x80], eax
    if (R32(c.esp + 0x18u) <= 0xAu) {  // 0043CD63 jnbe 0x0043CD76
        Push(c, 0xEu);  // 0043CD65 push 0x0E
        Push(c, 0xBu);  // 0043CD67 push 0x0B
        c.ecx = c.esp + 0x18u;  // 0043CD69 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CD72);  // 0043CD6D call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CD72 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7100u));  // 0043CD76 movss xmm0, dword ptr [0x007F7100]
    ua = R32(c.esp + 0x24u); ub = 0xBu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CD83 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F70FCu));  // 0043CD89 movss xmm0, dword ptr [0x007F70FC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CD91 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F70F8u));  // 0043CD97 movss xmm0, dword ptr [0x007F70F8]
    W32(c.edi + 0x28u, 0x6488A13u);  // 0043CD9F mov dword ptr [edi+0x28], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CDA6 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CDAC jnbe 0x0043CDBF
        Push(c, 0xFu);  // 0043CDAE push 0x0F
        Push(c, 0xCu);  // 0043CDB0 push 0x0C
        c.ecx = c.esp + 0x24u;  // 0043CDB2 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CDBB);  // 0043CDB6 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CDBB mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CDBF mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CDC3 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CDC7 mov eax, [esp+0x48]
    W32(c.esi + 0x84u, c.ecx);  // 0043CDCB mov [esi+0x84], ecx
    W32(c.esi + 0x88u, c.edx);  // 0043CDD1 mov [esi+0x88], edx
    W32(c.esi + 0x8Cu, c.eax);  // 0043CDD7 mov [esi+0x8C], eax
    if (R32(c.esp + 0x18u) <= 0xBu) {  // 0043CDE2 jnbe 0x0043CDF5
        Push(c, 0xFu);  // 0043CDE4 push 0x0F
        Push(c, 0xCu);  // 0043CDE6 push 0x0C
        c.ecx = c.esp + 0x18u;  // 0043CDE8 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CDF1);  // 0043CDEC call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CDF1 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F70F4u));  // 0043CDF5 movss xmm0, dword ptr [0x007F70F4]
    ua = R32(c.esp + 0x24u); ub = 0xCu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CE02 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F70F0u));  // 0043CE08 movss xmm0, dword ptr [0x007F70F0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CE10 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F70ECu));  // 0043CE16 movss xmm0, dword ptr [0x007F70EC]
    W32(c.edi + 0x2Cu, 0x33AA34u);  // 0043CE1E mov dword ptr [edi+0x2C], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CE25 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CE2B jnbe 0x0043CE3E
        Push(c, 0x10u);  // 0043CE2D push 0x10
        Push(c, 0xDu);  // 0043CE2F push 0x0D
        c.ecx = c.esp + 0x24u;  // 0043CE31 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CE3A);  // 0043CE35 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CE3A mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CE3E mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CE42 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CE46 mov eax, [esp+0x48]
    W32(c.esi + 0x90u, c.ecx);  // 0043CE4A mov [esi+0x90], ecx
    W32(c.esi + 0x94u, c.edx);  // 0043CE50 mov [esi+0x94], edx
    W32(c.esi + 0x98u, c.eax);  // 0043CE56 mov [esi+0x98], eax
    if (R32(c.esp + 0x18u) <= 0xCu) {  // 0043CE61 jnbe 0x0043CE74
        Push(c, 0x10u);  // 0043CE63 push 0x10
        Push(c, 0xDu);  // 0043CE65 push 0x0D
        c.ecx = c.esp + 0x18u;  // 0043CE67 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CE70);  // 0043CE6B call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CE70 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F70E8u));  // 0043CE74 movss xmm0, dword ptr [0x007F70E8]
    ua = R32(c.esp + 0x24u); ub = 0xDu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CE81 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F70E4u));  // 0043CE87 movss xmm0, dword ptr [0x007F70E4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CE8F movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F70E0u));  // 0043CE95 movss xmm0, dword ptr [0x007F70E0]
    W32(c.edi + 0x30u, 0x6488A13u);  // 0043CE9D mov dword ptr [edi+0x30], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CEA4 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CEAA jnbe 0x0043CEBD
        Push(c, 0x11u);  // 0043CEAC push 0x11
        Push(c, 0xEu);  // 0043CEAE push 0x0E
        c.ecx = c.esp + 0x24u;  // 0043CEB0 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CEB9);  // 0043CEB4 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CEB9 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CEBD mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CEC1 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CEC5 mov eax, [esp+0x48]
    W32(c.esi + 0x9Cu, c.ecx);  // 0043CEC9 mov [esi+0x9C], ecx
    W32(c.esi + 0xA0u, c.edx);  // 0043CECF mov [esi+0xA0], edx
    W32(c.esi + 0xA4u, c.eax);  // 0043CED5 mov [esi+0xA4], eax
    if (R32(c.esp + 0x18u) <= 0xDu) {  // 0043CEE0 jnbe 0x0043CEF3
        Push(c, 0x11u);  // 0043CEE2 push 0x11
        Push(c, 0xEu);  // 0043CEE4 push 0x0E
        c.ecx = c.esp + 0x18u;  // 0043CEE6 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CEEF);  // 0043CEEA call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CEEF mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F70DCu));  // 0043CEF3 movss xmm0, dword ptr [0x007F70DC]
    ua = R32(c.esp + 0x24u); ub = 0xEu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CF00 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F70D8u));  // 0043CF06 movss xmm0, dword ptr [0x007F70D8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CF0E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F70D4u));  // 0043CF14 movss xmm0, dword ptr [0x007F70D4]
    W32(c.edi + 0x34u, 0x6488A13u);  // 0043CF1C mov dword ptr [edi+0x34], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CF23 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CF29 jnbe 0x0043CF3C
        Push(c, 0x12u);  // 0043CF2B push 0x12
        Push(c, 0xFu);  // 0043CF2D push 0x0F
        c.ecx = c.esp + 0x24u;  // 0043CF2F lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CF38);  // 0043CF33 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CF38 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CF3C mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CF40 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CF44 mov eax, [esp+0x48]
    W32(c.esi + 0xA8u, c.ecx);  // 0043CF48 mov [esi+0xA8], ecx
    W32(c.esi + 0xACu, c.edx);  // 0043CF4E mov [esi+0xAC], edx
    W32(c.esi + 0xB0u, c.eax);  // 0043CF54 mov [esi+0xB0], eax
    if (R32(c.esp + 0x18u) <= 0xEu) {  // 0043CF5F jnbe 0x0043CF72
        Push(c, 0x12u);  // 0043CF61 push 0x12
        Push(c, 0xFu);  // 0043CF63 push 0x0F
        c.ecx = c.esp + 0x18u;  // 0043CF65 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043CF6E);  // 0043CF69 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043CF6E mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F70D0u));  // 0043CF72 movss xmm0, dword ptr [0x007F70D0]
    ua = R32(c.esp + 0x24u); ub = 0xFu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043CF7F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F70CCu));  // 0043CF85 movss xmm0, dword ptr [0x007F70CC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043CF8D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F70C8u));  // 0043CF93 movss xmm0, dword ptr [0x007F70C8]
    W32(c.edi + 0x38u, 0x6488A13u);  // 0043CF9B mov dword ptr [edi+0x38], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043CFA2 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043CFA8 jnbe 0x0043CFBB
        Push(c, 0x13u);  // 0043CFAA push 0x13
        Push(c, 0x10u);  // 0043CFAC push 0x10
        c.ecx = c.esp + 0x24u;  // 0043CFAE lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043CFB7);  // 0043CFB2 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043CFB7 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043CFBB mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043CFBF mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043CFC3 mov eax, [esp+0x48]
    W32(c.esi + 0xB4u, c.ecx);  // 0043CFC7 mov [esi+0xB4], ecx
    W32(c.esi + 0xB8u, c.edx);  // 0043CFCD mov [esi+0xB8], edx
    W32(c.esi + 0xBCu, c.eax);  // 0043CFD3 mov [esi+0xBC], eax
    if (R32(c.esp + 0x18u) > 0xFu) {  // 0043CFDE jbe 0x0043CFE5
        c.eax = c.edi + 0x3Cu;  // 0043CFE0 lea eax, [edi+0x3C]
        goto loc_0043CFF9;  // 0043CFE3 jmp 0x0043CFF9
    }
    Push(c, 0x13u);  // 0043CFE5 push 0x13
    Push(c, 0x10u);  // 0043CFE7 push 0x10
    c.ecx = c.esp + 0x18u;  // 0043CFE9 lea ecx, [esp+0x18]
    CallAt(c, 0x0045C620, 0x0043CFF2);  // 0043CFED call 0x0045C620
    c.eax = R32(c.esp + 0x10u);  // 0043CFF2 mov eax, [esp+0x10]
    c.eax = c.eax + 0x3Cu;  // 0043CFF6 add eax, 0x3C
loc_0043CFF9:
    c.ecx = R32(c.esp + 0x60u);  // 0043CFF9 mov ecx, [esp+0x60]
    Push(c, c.ecx);  // 0043CFFD push ecx
    W32(c.eax, 0x6488A13u);  // 0043CFFE mov dword ptr [eax], 0x6488A13
    c.edx = c.esp + 0x14u;  // 0043D004 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0043D008 push edx
    c.eax = c.esp + 0x30u;  // 0043D009 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0043D00D push eax
    c.ecx = c.esp + 0x28u;  // 0043D00E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0043D012 push ecx
    c.edx = c.esp + 0x44u;  // 0043D013 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0043D017 push edx
    Push(c, c.ecx);  // 0043D018 push ecx
    c.ecx = R32(c.esp + 0x74u);  // 0043D019 mov ecx, [esp+0x74]
    c.eax = c.esp;  // 0043D01D mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 0043D01F mov [esp+0x78], esp
    W32(c.eax, c.ecx);  // 0043D023 mov [eax], ecx
    CallAt(c, 0x00431840, 0x0043D02A);  // 0043D025 call 0x00431840
    c.eax = R32(c.esp + 0x28u);  // 0043D02A mov eax, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0043D02E add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0043D033 mov byte ptr [esp+0x54], 0x02
    if (ua != ub) {  // 0043D038 jz 0x0043D043
        Push(c, c.eax);  // 0043D03A push eax
        CallAt(c, 0x002F5E10, 0x0043D040);  // 0043D03B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043D040 add esp, 0x04
    }
    ua = c.esi; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0043D045 mov byte ptr [esp+0x54], 0x01
    if (ua != ub) {  // 0043D04A jz 0x0043D055
        Push(c, c.esi);  // 0043D04C push esi
        CallAt(c, 0x002F5E10, 0x0043D052);  // 0043D04D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043D052 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 0043D055 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0043D05B mov byte ptr [esp+0x54], bl
    if (ua != ub) {  // 0043D05F jz 0x0043D06A
        Push(c, c.eax);  // 0043D061 push eax
        CallAt(c, 0x002F5E10, 0x0043D067);  // 0043D062 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043D067 add esp, 0x04
    }
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0043D06C mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 0043D074 jz 0x0043D07F
        Push(c, c.ebp);  // 0043D076 push ebp
        CallAt(c, 0x002F5E10, 0x0043D07C);  // 0043D077 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043D07C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 0043D07F mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 0043D083 pop edi
    c.esi = Pop(c);  // 0043D084 pop esi
    c.ebp = Pop(c);  // 0043D085 pop ebp
    W32(c.fs_base, c.ecx);  // 0043D086 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043D08D pop ebx
    c.esp = c.esp + 0x48u;  // 0043D08E add esp, 0x48
    return Ret(c);  // 0043D091 ret
}

// BroLvl_prologue_Event2To4Flow (00449F80): calls Scr_Wait, Mission_Call13BE00_Level ("event2_axis_group1"), Scr_StartThread_ent_str_PROLOGUE ("PRO_E02LAG_BLO_Throughtha"), BroLvl_prologue_FriendlyChainThink, the script interface's GScr_GetNode ("targetname", "event3_chain1"), the script interface's GScr_SetGoalNode, BroLvl_prologue_GetTime_ScrSentient_SetInt_30, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, Scr_GetVehicleNodeArray ("targetname", "event3_random_stukas"), Scr_StartThread_ent_arrvehiclenode_f_f_hash_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_GetEntArray ("event3_mortars1"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("md_990"), Scr_WaitTill, BroLvl_prologue_FriendlyChainThink, BroLvl_prologue_Event3House1, BroLvl_prologue_Event3Chains, the script interface's GScr_GetEntArray ("event4_start"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_f_f_PROLOGUE ("event3_axis_group2_ai"), Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("event3_axis_group3"), Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("event3_allies_group1"), Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x40000000, 0x625917C8, 0x3DCCCCCD, 0xD4F7F8B4, 0x3E5C07E6, 0xEE2890D4, 0xC10B325C); threads of BroLvl_prologue_Event3BacktrackMortar, BroLvl_prologue_Event3Mortars, BroLvl_prologue_Event3TankInBuilding, BroScr_MortarGroupShuffledLoop, BroLvl_prologue_Event3To5Flow, BroScr_SpawnerGroupManagerCall_3; in an SEH frame, its script strings released
void BroLvl_prologue_Event2To4Flow(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00449F80 push 0xFFFFFFFF
    Push(c, 0x33D172u);  // 00449F82 push 0x33D172
    c.eax = R32(c.fs_base);  // 00449F87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00449F8D push eax
    W32(c.fs_base, c.esp);  // 00449F8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00449F95 sub esp, 0x5C
    Push(c, c.ebx);  // 00449F98 push ebx
    Push(c, c.ebp);  // 00449F99 push ebp
    Push(c, c.esi);  // 00449F9A push esi
    Push(c, c.edi);  // 00449F9B push edi
    Push(c, 0x40000000u);  // 00449F9C push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00449FA6);  // 00449FA1 call 0x0011E4F0
    c.ecx = c.esp;  // 00449FA6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00449FA8 mov [esp+0x18], esp
    Push(c, 0x7F5CBCu);  // 00449FAC push 0x7F5CBC
    CallAt(c, 0x0011EB50, 0x00449FB6);  // 00449FB1 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x00449FBB);  // 00449FB6 call 0x0013BFC0
    c.eax = R32(0x921CBCu);  // 00449FBB mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 00449FC0 mov ecx, [eax+0x844]
    c.edi = 0x3DE9E600u;  // 00449FC6 mov edi, 0x3DE9E600
    c.esp = c.esp + 0x4u;  // 00449FCB add esp, 0x04
    c.ebp = 0u;  // 00449FCE xor ebp, ebp
    c.esi = c.esi | 0xFFFFFFFFu;  // 00449FD0 or esi, 0xFFFFFFFF
    if (c.ecx == c.edi) goto loc_0044A056;  // 00449FD5 jz 0x0044A056
    Push(c, 0x7F8060u);  // 00449FD7 push 0x7F8060
    c.ecx = c.esp + 0x18u;  // 00449FDC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00449FE5);  // 00449FE0 call 0x0011EB50
    Push(c, c.eax);  // 00449FE5 push eax
    Push(c, c.ecx);  // 00449FE6 push ecx
    c.ecx = R32(0x921CBCu);  // 00449FE7 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00449FED mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00449FF3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00449FF5 mov [esp+0x18], esp
    Push(c, 0x425640u);  // 00449FF9 push 0x425640
    Push(c, c.ebp);  // 00449FFE push ebp
    Push(c, c.ebp);  // 00449FFF push ebp
    Push(c, c.ebp);  // 0044A000 push ebp
    Push(c, c.ebp);  // 0044A001 push ebp
    W32(c.esp + 0x90u, c.ebp);  // 0044A002 mov [esp+0x90], ebp
    W32(c.eax, c.edx);  // 0044A009 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0044A010);  // 0044A00B call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0044A010 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0044A013 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.esi);  // 0044A017 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0044A020);  // 0044A01B call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044A020 mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 0044A027 jz 0x0044A02E
        c.eax = c.eax + 0x4u;  // 0044A029 add eax, 0x04
        goto loc_0044A030;  // 0044A02C jmp 0x0044A030
    }
    c.eax = 0u;  // 0044A02E xor eax, eax
loc_0044A030:
    LoadSS(c, 0, R32(0x83ECD0u));  // 0044A030 movss xmm0, dword ptr [0x0083ECD0]
    Push(c, c.ecx);  // 0044A038 push ecx
    c.ecx = c.esp;  // 0044A039 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0044A03B mov [esp+0x18], esp
    W32(c.ecx, c.xmm[0].u[0]);  // 0044A03F movss [ecx], xmm0
    c.eax = R32(c.eax);  // 0044A043 mov eax, [eax]
    Push(c, c.ecx);  // 0044A045 push ecx
    c.ecx = c.esp;  // 0044A046 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044A048 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 0044A04C mov [ecx], eax
    CallAt(c, 0x0041BE80, 0x0044A053);  // 0044A04E call 0x0041BE80
    c.esp = c.esp + 0x8u;  // 0044A053 add esp, 0x08
loc_0044A056:
    Push(c, 0x82DDA8u);  // 0044A056 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0044A05B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044A064);  // 0044A05F call 0x0011EB50
    c.ebx = 0x1u;  // 0044A064 mov ebx, 0x01
    Push(c, 0x7F8050u);  // 0044A069 push 0x7F8050
    c.ecx = c.esp + 0x14u;  // 0044A06E lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, c.ebx);  // 0044A072 mov [esp+0x78], ebx
    CallAt(c, 0x0011EB50, 0x0044A07B);  // 0044A076 call 0x0011EB50
    Push(c, c.ebp);  // 0044A07B push ebp
    Push(c, c.ebp);  // 0044A07C push ebp
    c.ecx = c.esp + 0x1Cu;  // 0044A07D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0044A081 push ecx
    c.edx = c.esp + 0x1Cu;  // 0044A082 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044A086 push edx
    W8(c.esp + 0x84u, uint8_t(0x2u));  // 0044A087 mov byte ptr [esp+0x84], 0x02
    CallAt(c, R32(0x9221CCu), 0x0044A095);  // 0044A08F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0044A095 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0044A09A mov [esp+0x18], eax
    if (ua == ub) {  // 0044A09E jnz 0x0044A0A4
        W32(c.esp + 0x18u, c.ebp);  // 0044A0A0 mov [esp+0x18], ebp
    }
    c.ecx = c.esp + 0x10u;  // 0044A0A4 lea ecx, [esp+0x10]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0044A0A8 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0044A0B1);  // 0044A0AC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0044A0B1 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.esi);  // 0044A0B5 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0044A0BE);  // 0044A0B9 call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 0044A0BE mov ecx, [0x00921CD0]
    c.eax = c.esp + 0x18u;  // 0044A0C4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044A0C8 push eax
    Push(c, c.ecx);  // 0044A0C9 push ecx
    CallAt(c, R32(0x922618u), 0x0044A0D0);  // 0044A0CA call [0x00922618]
    c.ecx = R32(0x921CBCu);  // 0044A0D0 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044A0D6 add esp, 0x08
    if (c.ecx != c.ebp) {  // 0044A0DB jz 0x0044A0E2
        c.edx = c.ecx + 0x4u;  // 0044A0DD lea edx, [ecx+0x04]
        goto loc_0044A0E4;  // 0044A0E0 jmp 0x0044A0E4
    }
    c.edx = 0u;  // 0044A0E2 xor edx, edx
loc_0044A0E4:
    LoadSS(c, 0, R32(0x7CE2FCu));  // 0044A0E4 movss xmm0, dword ptr [0x007CE2FC]
    LoadSS(c, 1, R32(0x7F804Cu));  // 0044A0EC movss xmm1, dword ptr [0x007F804C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0044A0F4 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F8048u));  // 0044A0FA movss xmm0, dword ptr [0x007F8048]
    c.esi = R32(c.esp + 0x24u);  // 0044A102 mov esi, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 0044A106 sub esp, 0x0C
    c.eax = c.esp;  // 0044A109 mov eax, esp
    W32(c.eax, c.esi);  // 0044A10B mov [eax], esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044A10D movss [esp+0x34], xmm0
    c.xmm[0] = X86Xmm{};  // 0044A113 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x34u);  // 0044A116 mov esi, [esp+0x34]
    W32(c.eax + 0x4u, c.esi);  // 0044A11A mov [eax+0x04], esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044A11D movss [esp+0x38], xmm0
    c.esi = R32(c.esp + 0x38u);  // 0044A123 mov esi, [esp+0x38]
    W32(c.eax + 0x8u, c.esi);  // 0044A127 mov [eax+0x08], esi
    c.esp = c.esp - 0xCu;  // 0044A12A sub esp, 0x0C
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0044A12D movss [esp+0x48], xmm1
    LoadSS(c, 1, R32(0x7F4E08u));  // 0044A133 movss xmm1, dword ptr [0x007F4E08]
    c.esi = R32(c.esp + 0x48u);  // 0044A13B mov esi, [esp+0x48]
    c.eax = c.esp;  // 0044A13F mov eax, esp
    W32(c.eax, c.esi);  // 0044A141 mov [eax], esi
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0044A143 movss [esp+0x4C], xmm1
    c.esi = R32(c.esp + 0x4Cu);  // 0044A149 mov esi, [esp+0x4C]
    LoadSS(c, 1, R32(0x83EF30u));  // 0044A14D movss xmm1, dword ptr [0x0083EF30]
    W32(c.eax + 0x4u, c.esi);  // 0044A155 mov [eax+0x04], esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0044A158 movss [esp+0x50], xmm0
    c.esi = R32(c.esp + 0x50u);  // 0044A15E mov esi, [esp+0x50]
    W32(c.eax + 0x8u, c.esi);  // 0044A162 mov [eax+0x08], esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0044A165 movss [esp+0x54], xmm0
    c.esi = R32(c.esp + 0x54u);  // 0044A16B mov esi, [esp+0x54]
    c.esp = c.esp - 0xCu;  // 0044A16F sub esp, 0x0C
    c.eax = c.esp;  // 0044A172 mov eax, esp
    W32(c.eax, c.esi);  // 0044A174 mov [eax], esi
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 0044A176 movss [esp+0x64], xmm1
    c.esi = R32(c.esp + 0x64u);  // 0044A17C mov esi, [esp+0x64]
    W32(c.eax + 0x4u, c.esi);  // 0044A180 mov [eax+0x04], esi
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0044A183 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x7F7B68u));  // 0044A189 movss xmm0, dword ptr [0x007F7B68]
    c.esi = R32(c.esp + 0x68u);  // 0044A191 mov esi, [esp+0x68]
    W32(c.eax + 0x8u, c.esi);  // 0044A195 mov [eax+0x08], esi
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0044A198 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x7F8044u));  // 0044A19E movss xmm0, dword ptr [0x007F8044]
    c.esi = R32(c.esp + 0x6Cu);  // 0044A1A6 mov esi, [esp+0x6C]
    c.esp = c.esp - 0xCu;  // 0044A1AA sub esp, 0x0C
    c.eax = c.esp;  // 0044A1AD mov eax, esp
    W32(c.eax, c.esi);  // 0044A1AF mov [eax], esi
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0044A1B1 movss [esp+0x7C], xmm0
    c.esi = R32(c.esp + 0x7Cu);  // 0044A1B7 mov esi, [esp+0x7C]
    LoadSS(c, 0, R32(0x7F8040u));  // 0044A1BB movss xmm0, dword ptr [0x007F8040]
    W32(c.eax + 0x4u, c.esi);  // 0044A1C3 mov [eax+0x04], esi
    Push(c, c.ecx);  // 0044A1C6 push ecx
    c.ecx = R32(c.ecx + 0x85Cu);  // 0044A1C7 mov ecx, [ecx+0x85C]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0044A1CD movss [esp+0x84], xmm0
    c.esi = R32(c.esp + 0x84u);  // 0044A1D6 mov esi, [esp+0x84]
    W32(c.eax + 0x8u, c.esi);  // 0044A1DD mov [eax+0x08], esi
    c.eax = c.esp;  // 0044A1E0 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0044A1E2 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 0044A1E6 mov [eax], ecx
    c.edx = R32(c.edx);  // 0044A1E8 mov edx, [edx]
    Push(c, c.ecx);  // 0044A1EA push ecx
    c.eax = c.esp;  // 0044A1EB mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0044A1ED mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 0044A1F1 mov [eax], edx
    CallAt(c, 0x00437750, 0x0044A1F8);  // 0044A1F3 call 0x00437750
    c.eax = R32(0x921CBCu);  // 0044A1F8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x38u;  // 0044A1FD add esp, 0x38
    if (c.eax != c.ebp) {  // 0044A202 jz 0x0044A209
        c.eax = c.eax + 0x4u;  // 0044A204 add eax, 0x04
        goto loc_0044A20B;  // 0044A207 jmp 0x0044A20B
    }
    c.eax = 0u;  // 0044A209 xor eax, eax
loc_0044A20B:
    c.esi = R32(c.eax);  // 0044A20B mov esi, [eax]
    Push(c, 0xCu);  // 0044A20D push 0x0C
    CallAt(c, R32(0x922928u), 0x0044A215);  // 0044A20F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A215 add esp, 0x04
    if (c.eax != c.ebp) {  // 0044A21A jz 0x0044A22E
        W32(c.eax, 0x7F5BA0u);  // 0044A21C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x446150u);  // 0044A222 mov dword ptr [eax+0x04], 0x446150
        W32(c.eax + 0x8u, c.esi);  // 0044A229 mov [eax+0x08], esi
        goto loc_0044A230;  // 0044A22C jmp 0x0044A230
    }
    c.eax = 0u;  // 0044A22E xor eax, eax
loc_0044A230:
    Push(c, c.ebp);  // 0044A230 push ebp
    Push(c, c.eax);  // 0044A231 push eax
    Push(c, c.esi);  // 0044A232 push esi
    Push(c, c.ebp);  // 0044A233 push ebp
    Push(c, c.ebp);  // 0044A234 push ebp
    Push(c, c.ebp);  // 0044A235 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044A23C);  // 0044A236 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044A23C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044A241 add esp, 0x18
    if (c.eax != c.ebp) {  // 0044A246 jz 0x0044A24D
        c.eax = c.eax + 0x4u;  // 0044A248 add eax, 0x04
        goto loc_0044A24F;  // 0044A24B jmp 0x0044A24F
    }
    c.eax = 0u;  // 0044A24D xor eax, eax
loc_0044A24F:
    c.esi = R32(c.eax);  // 0044A24F mov esi, [eax]
    Push(c, 0xCu);  // 0044A251 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044A259);  // 0044A253 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A259 add esp, 0x04
    if (c.eax != c.ebp) {  // 0044A25E jz 0x0044A272
        W32(c.eax, 0x7F5BA0u);  // 0044A260 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x446530u);  // 0044A266 mov dword ptr [eax+0x04], 0x446530
        W32(c.eax + 0x8u, c.esi);  // 0044A26D mov [eax+0x08], esi
        goto loc_0044A274;  // 0044A270 jmp 0x0044A274
    }
    c.eax = 0u;  // 0044A272 xor eax, eax
loc_0044A274:
    Push(c, c.ebp);  // 0044A274 push ebp
    Push(c, c.eax);  // 0044A275 push eax
    Push(c, c.esi);  // 0044A276 push esi
    Push(c, c.ebp);  // 0044A277 push ebp
    Push(c, c.ebp);  // 0044A278 push ebp
    Push(c, c.ebp);  // 0044A279 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044A280);  // 0044A27A call [0x0092216C]
    Push(c, c.ebp);  // 0044A280 push ebp
    CallAt(c, 0x0011E540, 0x0044A286);  // 0044A281 call 0x0011E540
    c.eax = R32(0x921CBCu);  // 0044A286 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 0044A28B add esp, 0x1C
    if (c.eax != c.ebp) {  // 0044A290 jz 0x0044A297
        c.eax = c.eax + 0x4u;  // 0044A292 add eax, 0x04
        goto loc_0044A299;  // 0044A295 jmp 0x0044A299
    }
    c.eax = 0u;  // 0044A297 xor eax, eax
loc_0044A299:
    c.esi = R32(c.eax);  // 0044A299 mov esi, [eax]
    Push(c, 0xCu);  // 0044A29B push 0x0C
    CallAt(c, R32(0x922928u), 0x0044A2A3);  // 0044A29D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A2A3 add esp, 0x04
    if (c.eax != c.ebp) {  // 0044A2A8 jz 0x0044A2BC
        W32(c.eax, 0x7F5BA0u);  // 0044A2AA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42C5B0u);  // 0044A2B0 mov dword ptr [eax+0x04], 0x42C5B0
        W32(c.eax + 0x8u, c.esi);  // 0044A2B7 mov [eax+0x08], esi
        goto loc_0044A2BE;  // 0044A2BA jmp 0x0044A2BE
    }
    c.eax = 0u;  // 0044A2BC xor eax, eax
loc_0044A2BE:
    Push(c, c.ebp);  // 0044A2BE push ebp
    Push(c, c.eax);  // 0044A2BF push eax
    Push(c, c.esi);  // 0044A2C0 push esi
    Push(c, c.ebp);  // 0044A2C1 push ebp
    Push(c, c.ebp);  // 0044A2C2 push ebp
    Push(c, c.ebp);  // 0044A2C3 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044A2CA);  // 0044A2C4 call [0x0092216C]
    Push(c, c.ebp);  // 0044A2CA push ebp
    CallAt(c, 0x0011E540, 0x0044A2D0);  // 0044A2CB call 0x0011E540
    c.eax = R32(0x921CBCu);  // 0044A2D0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 0044A2D5 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0044A2DA jz 0x0044A2E1
        c.eax = c.eax + 0x4u;  // 0044A2DC add eax, 0x04
        goto loc_0044A2E3;  // 0044A2DF jmp 0x0044A2E3
    }
    c.eax = 0u;  // 0044A2E1 xor eax, eax
loc_0044A2E3:
    c.esi = R32(c.eax);  // 0044A2E3 mov esi, [eax]
    Push(c, 0xCu);  // 0044A2E5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044A2ED);  // 0044A2E7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A2ED add esp, 0x04
    if (c.eax != c.ebp) {  // 0044A2F2 jz 0x0044A306
        W32(c.eax, 0x7F5BA0u);  // 0044A2F4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x442200u);  // 0044A2FA mov dword ptr [eax+0x04], 0x442200
        W32(c.eax + 0x8u, c.esi);  // 0044A301 mov [eax+0x08], esi
        goto loc_0044A308;  // 0044A304 jmp 0x0044A308
    }
    c.eax = 0u;  // 0044A306 xor eax, eax
loc_0044A308:
    Push(c, c.ebp);  // 0044A308 push ebp
    Push(c, c.eax);  // 0044A309 push eax
    Push(c, c.esi);  // 0044A30A push esi
    Push(c, c.ebp);  // 0044A30B push ebp
    Push(c, c.ebp);  // 0044A30C push ebp
    Push(c, c.ebp);  // 0044A30D push ebp
    CallAt(c, R32(0x92216Cu), 0x0044A314);  // 0044A30E call [0x0092216C]
    Push(c, c.ebp);  // 0044A314 push ebp
    CallAt(c, 0x0011E540, 0x0044A31A);  // 0044A315 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 0044A31A add esp, 0x1C
    W32(c.esp + 0x60u, c.ebp);  // 0044A31D mov [esp+0x60], ebp
    W32(c.esp + 0x64u, c.ebp);  // 0044A321 mov [esp+0x64], ebp
    W32(c.esp + 0x68u, c.ebp);  // 0044A325 mov [esp+0x68], ebp
    Push(c, 0x82DDA8u);  // 0044A329 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0044A32E lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, 0x3u);  // 0044A332 mov dword ptr [esp+0x78], 0x03
    CallAt(c, 0x0011EB50, 0x0044A33F);  // 0044A33A call 0x0011EB50
    SetLow8(c.ebx, 0x4u);  // 0044A33F mov bl, 0x04
    Push(c, 0x7F8028u);  // 0044A341 push 0x7F8028
    c.ecx = c.esp + 0x18u;  // 0044A346 lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0044A34A mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011EB50, 0x0044A353);  // 0044A34E call 0x0011EB50
    c.eax = c.esp + 0x60u;  // 0044A353 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0044A357 push eax
    c.ecx = c.esp + 0x14u;  // 0044A358 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0044A35C push ecx
    c.edx = c.esp + 0x1Cu;  // 0044A35D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044A361 push edx
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 0044A362 mov byte ptr [esp+0x80], 0x05
    CallAt(c, 0x0011F320, 0x0044A36F);  // 0044A36A call 0x0011F320
    c.esp = c.esp + 0xCu;  // 0044A36F add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0044A372 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0044A376 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0044A37F);  // 0044A37A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0044A37F lea ecx, [esp+0x10]
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 0044A383 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011D640, 0x0044A38D);  // 0044A388 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044A38D mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 0044A394 jz 0x0044A39B
        c.ecx = c.eax + 0x4u;  // 0044A396 lea ecx, [eax+0x04]
        goto loc_0044A39D;  // 0044A399 jmp 0x0044A39D
    }
    c.ecx = 0u;  // 0044A39B xor ecx, ecx
loc_0044A39D:
    LoadSS(c, 0, R32(0x83ECE8u));  // 0044A39D movss xmm0, dword ptr [0x0083ECE8]
    c.eax = c.esp + 0x14u;  // 0044A3A5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0044A3A9 push eax
    c.edx = c.esp + 0x14u;  // 0044A3AA lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044A3AE push edx
    c.eax = c.esp + 0x24u;  // 0044A3AF lea eax, [esp+0x24]
    Push(c, c.eax);  // 0044A3B3 push eax
    c.edx = c.esp + 0x6Cu;  // 0044A3B4 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0044A3B8 push edx
    Push(c, c.ecx);  // 0044A3B9 push ecx
    c.ecx = R32(c.ecx);  // 0044A3BA mov ecx, [ecx]
    c.eax = c.esp;  // 0044A3BC mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0044A3BE mov [esp+0x34], esp
    Push(c, 0x433660u);  // 0044A3C2 push 0x433660
    Push(c, c.ebp);  // 0044A3C7 push ebp
    Push(c, c.ebp);  // 0044A3C8 push ebp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0044A3C9 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83F1F8u));  // 0044A3CF movss xmm0, dword ptr [0x0083F1F8]
    Push(c, c.ebp);  // 0044A3D7 push ebp
    Push(c, c.ebp);  // 0044A3D8 push ebp
    W32(c.esp + 0x3Cu, 0x625917C8u);  // 0044A3D9 mov dword ptr [esp+0x3C], 0x625917C8
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044A3E1 movss [esp+0x44], xmm0
    W32(c.eax, c.ecx);  // 0044A3E7 mov [eax], ecx
    CallAt(c, 0x0045E030, 0x0044A3EE);  // 0044A3E9 call 0x0045E030
    c.eax = R32(0x921CBCu);  // 0044A3EE mov eax, [0x00921CBC]
    c.esp = c.esp + 0x28u;  // 0044A3F3 add esp, 0x28
    if (c.eax != c.ebp) {  // 0044A3F8 jz 0x0044A3FF
        c.eax = c.eax + 0x4u;  // 0044A3FA add eax, 0x04
        goto loc_0044A401;  // 0044A3FD jmp 0x0044A401
    }
    c.eax = 0u;  // 0044A3FF xor eax, eax
loc_0044A401:
    c.esi = R32(c.eax);  // 0044A401 mov esi, [eax]
    Push(c, 0xCu);  // 0044A403 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044A40B);  // 0044A405 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A40B add esp, 0x04
    if (c.eax != c.ebp) {  // 0044A410 jz 0x0044A424
        W32(c.eax, 0x7F5BA0u);  // 0044A412 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4424C0u);  // 0044A418 mov dword ptr [eax+0x04], 0x4424C0
        W32(c.eax + 0x8u, c.esi);  // 0044A41F mov [eax+0x08], esi
        goto loc_0044A426;  // 0044A422 jmp 0x0044A426
    }
    c.eax = 0u;  // 0044A424 xor eax, eax
loc_0044A426:
    Push(c, c.ebp);  // 0044A426 push ebp
    Push(c, c.eax);  // 0044A427 push eax
    Push(c, c.esi);  // 0044A428 push esi
    Push(c, c.ebp);  // 0044A429 push ebp
    Push(c, c.ebp);  // 0044A42A push ebp
    Push(c, c.ebp);  // 0044A42B push ebp
    CallAt(c, R32(0x92216Cu), 0x0044A432);  // 0044A42C call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 0044A432 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0044A43C);  // 0044A437 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0044A43C add esp, 0x1C
    W32(c.esp + 0x54u, c.ebp);  // 0044A43F mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 0044A443 mov [esp+0x58], ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 0044A447 mov [esp+0x5C], ebp
    SetLow8(c.ebx, 0x6u);  // 0044A44B mov bl, 0x06
    Push(c, 0x7F8018u);  // 0044A44D push 0x7F8018
    c.ecx = c.esp + 0x18u;  // 0044A452 lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0044A456 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011EB50, 0x0044A45F);  // 0044A45A call 0x0011EB50
    Push(c, c.ebp);  // 0044A45F push ebp
    c.edx = c.esp + 0x58u;  // 0044A460 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0044A464 push edx
    c.eax = 0xD786B4Cu;  // 0044A465 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044A46A push eax
    c.eax = c.esp + 0x20u;  // 0044A46B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0044A46F push eax
    W8(c.esp + 0x84u, uint8_t(0x7u));  // 0044A470 mov byte ptr [esp+0x84], 0x07
    CallAt(c, 0x0011F5D0, 0x0044A47D);  // 0044A478 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0044A47D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0044A480 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0044A484 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0044A48D);  // 0044A488 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044A48D mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 0044A494 jz 0x0044A49B
        c.ecx = c.eax + 0x4u;  // 0044A496 lea ecx, [eax+0x04]
        goto loc_0044A49D;  // 0044A499 jmp 0x0044A49D
    }
    c.ecx = 0u;  // 0044A49B xor ecx, ecx
loc_0044A49D:
    c.edx = c.esp + 0x1Cu;  // 0044A49D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044A4A1 push edx
    c.eax = c.esp + 0x18u;  // 0044A4A2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044A4A6 push eax
    c.edx = c.esp + 0x5Cu;  // 0044A4A7 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0044A4AB push edx
    Push(c, c.ecx);  // 0044A4AC push ecx
    c.ecx = R32(c.ecx);  // 0044A4AD mov ecx, [ecx]
    c.eax = c.esp;  // 0044A4AF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0044A4B1 mov [esp+0x30], esp
    Push(c, 0x170A90u);  // 0044A4B5 push 0x170A90
    Push(c, c.ebp);  // 0044A4BA push ebp
    Push(c, c.ebp);  // 0044A4BB push ebp
    Push(c, c.ebp);  // 0044A4BC push ebp
    Push(c, c.ebp);  // 0044A4BD push ebp
    W32(c.esp + 0x40u, 0xD4F7F8B4u);  // 0044A4BE mov dword ptr [esp+0x40], 0xD4F7F8B4
    W32(c.esp + 0x38u, 0x3E5C07E6u);  // 0044A4C6 mov dword ptr [esp+0x38], 0x3E5C07E6
    W32(c.eax, c.ecx);  // 0044A4CE mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x0044A4D5);  // 0044A4D0 call 0x0045DEF0
    c.eax = R32(0x921CBCu);  // 0044A4D5 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 0044A4DA add esp, 0x24
    if (c.eax != c.ebp) {  // 0044A4DF jz 0x0044A4E6
        c.eax = c.eax + 0x4u;  // 0044A4E1 add eax, 0x04
        goto loc_0044A4E8;  // 0044A4E4 jmp 0x0044A4E8
    }
    c.eax = 0u;  // 0044A4E6 xor eax, eax
loc_0044A4E8:
    c.esi = R32(c.eax);  // 0044A4E8 mov esi, [eax]
    Push(c, 0xCu);  // 0044A4EA push 0x0C
    CallAt(c, R32(0x922928u), 0x0044A4F2);  // 0044A4EC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A4F2 add esp, 0x04
    if (c.eax != c.ebp) {  // 0044A4F7 jz 0x0044A50B
        W32(c.eax, 0x7F5BA0u);  // 0044A4F9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x43D0E0u);  // 0044A4FF mov dword ptr [eax+0x04], 0x43D0E0
        W32(c.eax + 0x8u, c.esi);  // 0044A506 mov [eax+0x08], esi
        goto loc_0044A50D;  // 0044A509 jmp 0x0044A50D
    }
    c.eax = 0u;  // 0044A50B xor eax, eax
loc_0044A50D:
    Push(c, c.ebp);  // 0044A50D push ebp
    Push(c, c.eax);  // 0044A50E push eax
    Push(c, c.esi);  // 0044A50F push esi
    Push(c, c.ebp);  // 0044A510 push ebp
    Push(c, c.ebp);  // 0044A511 push ebp
    Push(c, c.ebp);  // 0044A512 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044A519);  // 0044A513 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044A519 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 0044A51E mov ecx, [eax+0x844]
    c.esp = c.esp + 0x18u;  // 0044A524 add esp, 0x18
    if (c.ecx == c.edi) goto loc_0044A5BC;  // 0044A529 jz 0x0044A5BC
    Push(c, 0x7F8010u);  // 0044A52F push 0x7F8010
    c.ecx = c.esp + 0x18u;  // 0044A534 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044A53D);  // 0044A538 call 0x0011EB50
    Push(c, c.ebp);  // 0044A53D push ebp
    Push(c, c.ebp);  // 0044A53E push ebp
    Push(c, c.ebp);  // 0044A53F push ebp
    c.edx = c.esp + 0x20u;  // 0044A540 lea edx, [esp+0x20]
    Push(c, 0xEE2890D4u);  // 0044A544 push 0xEE2890D4
    Push(c, c.edx);  // 0044A549 push edx
    W8(c.esp + 0x88u, uint8_t(0x8u));  // 0044A54A mov byte ptr [esp+0x88], 0x08
    CallAt(c, R32(0x9221C4u), 0x0044A558);  // 0044A552 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044A558 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0044A55B lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0044A55F mov esi, eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0044A561 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0044A56A);  // 0044A565 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0044A56A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0044A56F push eax
    Push(c, c.ecx);  // 0044A570 push ecx
    c.eax = c.esp;  // 0044A571 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0044A573 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0044A577 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0044A57E);  // 0044A579 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0044A57E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044A583 add esp, 0x08
    if (c.eax != c.ebp) {  // 0044A588 jz 0x0044A58F
        c.ecx = c.eax + 0x4u;  // 0044A58A lea ecx, [eax+0x04]
        goto loc_0044A591;  // 0044A58D jmp 0x0044A591
    }
    c.ecx = 0u;  // 0044A58F xor ecx, ecx
loc_0044A591:
    LoadSS(c, 0, R32(0x83F1F8u));  // 0044A591 movss xmm0, dword ptr [0x0083F1F8]
    Push(c, c.ecx);  // 0044A599 push ecx
    c.eax = c.esp;  // 0044A59A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0044A59C mov [esp+0x24], esp
    Push(c, c.ecx);  // 0044A5A0 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0044A5A1 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0044A5A5 mov ecx, [ecx]
    c.eax = c.esp;  // 0044A5A7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0044A5A9 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0044A5AD mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x0044A5B4);  // 0044A5AF call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 0044A5B4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044A5B9 add esp, 0x08
loc_0044A5BC:
    if (c.eax != c.ebp) {  // 0044A5BE jz 0x0044A5C5
        c.ecx = c.eax + 0x4u;  // 0044A5C0 lea ecx, [eax+0x04]
        goto loc_0044A5C7;  // 0044A5C3 jmp 0x0044A5C7
    }
    c.ecx = 0u;  // 0044A5C5 xor ecx, ecx
loc_0044A5C7:
    c.edx = R32(c.ecx);  // 0044A5C7 mov edx, [ecx]
    Push(c, c.ecx);  // 0044A5C9 push ecx
    c.eax = c.esp;  // 0044A5CA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0044A5CC mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0044A5D0 mov [eax], edx
    CallAt(c, 0x004443A0, 0x0044A5D7);  // 0044A5D2 call 0x004443A0
    c.ecx = R32(0x921CBCu);  // 0044A5D7 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0044A5DD add esp, 0x04
    if (c.ecx != c.ebp) {  // 0044A5E2 jz 0x0044A5E9
        c.ecx = c.ecx + 0x4u;  // 0044A5E4 add ecx, 0x04
        goto loc_0044A5EB;  // 0044A5E7 jmp 0x0044A5EB
    }
    c.ecx = 0u;  // 0044A5E9 xor ecx, ecx
loc_0044A5EB:
    Push(c, c.ecx);  // 0044A5EB push ecx
    c.ecx = R32(c.ecx);  // 0044A5EC mov ecx, [ecx]
    c.eax = c.esp;  // 0044A5EE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0044A5F0 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0044A5F4 mov [eax], ecx
    CallAt(c, 0x0043ED70, 0x0044A5FB);  // 0044A5F6 call 0x0043ED70
    c.esp = c.esp + 0x4u;  // 0044A5FB add esp, 0x04
    Push(c, 0x7F8000u);  // 0044A5FE push 0x7F8000
    c.ecx = c.esp + 0x18u;  // 0044A603 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044A60C);  // 0044A607 call 0x0011EB50
    Push(c, c.ebp);  // 0044A60C push ebp
    Push(c, c.ebp);  // 0044A60D push ebp
    Push(c, c.ebp);  // 0044A60E push ebp
    c.edx = c.esp + 0x20u;  // 0044A60F lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0044A613 push 0xD786B4C
    Push(c, c.edx);  // 0044A618 push edx
    W8(c.esp + 0x88u, uint8_t(0x9u));  // 0044A619 mov byte ptr [esp+0x88], 0x09
    CallAt(c, R32(0x9221C4u), 0x0044A627);  // 0044A621 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044A627 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0044A62A lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0044A62E mov edi, eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0044A630 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0044A639);  // 0044A634 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044A639 mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 0044A640 jz 0x0044A647
        c.eax = c.eax + 0x4u;  // 0044A642 add eax, 0x04
        goto loc_0044A649;  // 0044A645 jmp 0x0044A649
    }
    c.eax = 0u;  // 0044A647 xor eax, eax
loc_0044A649:
    c.esi = R32(c.eax);  // 0044A649 mov esi, [eax]
    Push(c, 0x10u);  // 0044A64B push 0x10
    CallAt(c, R32(0x922928u), 0x0044A653);  // 0044A64D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A653 add esp, 0x04
    if (c.eax != c.ebp) {  // 0044A658 jz 0x0044A66F
        W32(c.eax, 0x7F4A28u);  // 0044A65A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4340F0u);  // 0044A660 mov dword ptr [eax+0x04], 0x4340F0
        W32(c.eax + 0x8u, c.esi);  // 0044A667 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0044A66A mov [eax+0x0C], edi
        goto loc_0044A671;  // 0044A66D jmp 0x0044A671
    }
    c.eax = 0u;  // 0044A66F xor eax, eax
loc_0044A671:
    Push(c, c.ebp);  // 0044A671 push ebp
    Push(c, c.eax);  // 0044A672 push eax
    Push(c, c.esi);  // 0044A673 push esi
    Push(c, c.ebp);  // 0044A674 push ebp
    Push(c, c.ebp);  // 0044A675 push ebp
    Push(c, c.ebp);  // 0044A676 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044A67D);  // 0044A677 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044A67D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044A682 add esp, 0x18
    if (c.eax != c.ebp) {  // 0044A687 jz 0x0044A68E
        c.eax = c.eax + 0x4u;  // 0044A689 add eax, 0x04
        goto loc_0044A690;  // 0044A68C jmp 0x0044A690
    }
    c.eax = 0u;  // 0044A68E xor eax, eax
loc_0044A690:
    c.eax = R32(c.eax);  // 0044A690 mov eax, [eax]
    Push(c, 0xC10B325Cu);  // 0044A692 push 0xC10B325C
    Push(c, c.eax);  // 0044A697 push eax
    CallAt(c, R32(0x9221A4u), 0x0044A69E);  // 0044A698 call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 0044A69E mov eax, [0x00921CBC]
    W8(c.eax + 0x860u, uint8_t(0x0u));  // 0044A6A3 mov byte ptr [eax+0x860], 0x00
    c.esp = c.esp + 0x8u;  // 0044A6AA add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0044A6AD mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0044A6B2 push eax
    Push(c, c.ecx);  // 0044A6B3 push ecx
    c.eax = c.esp;  // 0044A6B4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0044A6B6 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0044A6BA mov [eax], edi
    CallAt(c, 0x0011E570, 0x0044A6C1);  // 0044A6BC call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0044A6C1 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044A6C6 add esp, 0x08
    if (c.eax != c.ebp) {  // 0044A6CB jz 0x0044A6D2
        c.eax = c.eax + 0x4u;  // 0044A6CD add eax, 0x04
        goto loc_0044A6D4;  // 0044A6D0 jmp 0x0044A6D4
    }
    c.eax = 0u;  // 0044A6D2 xor eax, eax
loc_0044A6D4:
    c.esi = R32(c.eax);  // 0044A6D4 mov esi, [eax]
    Push(c, 0xCu);  // 0044A6D6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044A6DE);  // 0044A6D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A6DE add esp, 0x04
    if (c.eax != c.ebp) {  // 0044A6E3 jz 0x0044A6F7
        W32(c.eax, 0x7F5BA0u);  // 0044A6E5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41D760u);  // 0044A6EB mov dword ptr [eax+0x04], 0x41D760
        W32(c.eax + 0x8u, c.esi);  // 0044A6F2 mov [eax+0x08], esi
        goto loc_0044A6F9;  // 0044A6F5 jmp 0x0044A6F9
    }
    c.eax = 0u;  // 0044A6F7 xor eax, eax
loc_0044A6F9:
    Push(c, c.ebp);  // 0044A6F9 push ebp
    Push(c, c.eax);  // 0044A6FA push eax
    Push(c, c.esi);  // 0044A6FB push esi
    Push(c, c.ebp);  // 0044A6FC push ebp
    Push(c, c.ebp);  // 0044A6FD push ebp
    Push(c, c.ebp);  // 0044A6FE push ebp
    CallAt(c, R32(0x92216Cu), 0x0044A705);  // 0044A6FF call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044A705 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044A70A add esp, 0x18
    if (c.eax != c.ebp) {  // 0044A70F jz 0x0044A716
        c.eax = c.eax + 0x4u;  // 0044A711 add eax, 0x04
        goto loc_0044A718;  // 0044A714 jmp 0x0044A718
    }
    c.eax = 0u;  // 0044A716 xor eax, eax
loc_0044A718:
    c.esi = R32(c.eax);  // 0044A718 mov esi, [eax]
    Push(c, 0xCu);  // 0044A71A push 0x0C
    CallAt(c, R32(0x922928u), 0x0044A722);  // 0044A71C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A722 add esp, 0x04
    if (c.eax != c.ebp) {  // 0044A727 jz 0x0044A73B
        W32(c.eax, 0x7F5BA0u);  // 0044A729 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4492C0u);  // 0044A72F mov dword ptr [eax+0x04], 0x4492C0
        W32(c.eax + 0x8u, c.esi);  // 0044A736 mov [eax+0x08], esi
        goto loc_0044A73D;  // 0044A739 jmp 0x0044A73D
    }
    c.eax = 0u;  // 0044A73B xor eax, eax
loc_0044A73D:
    Push(c, c.ebp);  // 0044A73D push ebp
    Push(c, c.eax);  // 0044A73E push eax
    Push(c, c.esi);  // 0044A73F push esi
    Push(c, c.ebp);  // 0044A740 push ebp
    Push(c, c.ebp);  // 0044A741 push ebp
    Push(c, c.ebp);  // 0044A742 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044A749);  // 0044A743 call [0x0092216C]
    c.esi = R32(0x921CBCu);  // 0044A749 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044A74F add esp, 0x18
    if (c.esi != c.ebp) {  // 0044A754 jz 0x0044A75B
        c.esi = c.esi + 0x4u;  // 0044A756 add esi, 0x04
        goto loc_0044A75D;  // 0044A759 jmp 0x0044A75D
    }
    c.esi = 0u;  // 0044A75B xor esi, esi
loc_0044A75D:
    Push(c, 0x7F7F40u);  // 0044A75D push 0x7F7F40
    c.ecx = c.esp + 0x14u;  // 0044A762 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044A76B);  // 0044A766 call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 0044A76B movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0x1Cu;  // 0044A773 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0044A777 push ecx
    c.edx = c.esp + 0x18u;  // 0044A778 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0044A77C push edx
    Push(c, c.eax);  // 0044A77D push eax
    Push(c, c.ecx);  // 0044A77E push ecx
    c.ecx = R32(c.esi);  // 0044A77F mov ecx, [esi]
    c.eax = c.esp;  // 0044A781 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0044A783 mov [esp+0x30], esp
    Push(c, 0x4309B0u);  // 0044A787 push 0x4309B0
    Push(c, c.ebp);  // 0044A78C push ebp
    Push(c, c.ebp);  // 0044A78D push ebp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044A78E movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0044A794 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebp);  // 0044A79C push ebp
    Push(c, c.ebp);  // 0044A79D push ebp
    W8(c.esp + 0x98u, uint8_t(0xAu));  // 0044A79E mov byte ptr [esp+0x98], 0x0A
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044A7A6 movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 0044A7AC mov [eax], ecx
    CallAt(c, 0x0045B190, 0x0044A7B3);  // 0044A7AE call 0x0045B190
    c.esp = c.esp + 0x24u;  // 0044A7B3 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 0044A7B6 lea ecx, [esp+0x10]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0044A7BA mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0044A7C3);  // 0044A7BE call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044A7C3 mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 0044A7CA jz 0x0044A7D1
        c.esi = c.eax + 0x4u;  // 0044A7CC lea esi, [eax+0x04]
        goto loc_0044A7D3;  // 0044A7CF jmp 0x0044A7D3
    }
    c.esi = 0u;  // 0044A7D1 xor esi, esi
loc_0044A7D3:
    Push(c, 0x7F7F88u);  // 0044A7D3 push 0x7F7F88
    c.ecx = c.esp + 0x20u;  // 0044A7D8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0044A7E1);  // 0044A7DC call 0x0011EB50
    c.edx = R32(c.esi);  // 0044A7E1 mov edx, [esi]
    Push(c, 0x922E90u);  // 0044A7E3 push 0x922E90
    Push(c, 0x922E90u);  // 0044A7E8 push 0x922E90
    Push(c, 0x922EBCu);  // 0044A7ED push 0x922EBC
    Push(c, 0x922E90u);  // 0044A7F2 push 0x922E90
    Push(c, c.eax);  // 0044A7F7 push eax
    Push(c, c.ecx);  // 0044A7F8 push ecx
    c.eax = c.esp;  // 0044A7F9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0044A7FB mov [esp+0x38], esp
    Push(c, 0x159530u);  // 0044A7FF push 0x159530
    Push(c, c.ebp);  // 0044A804 push ebp
    Push(c, c.ebp);  // 0044A805 push ebp
    Push(c, c.ebp);  // 0044A806 push ebp
    Push(c, c.ebp);  // 0044A807 push ebp
    W8(c.esp + 0xA0u, uint8_t(0xBu));  // 0044A808 mov byte ptr [esp+0xA0], 0x0B
    W32(c.eax, c.edx);  // 0044A810 mov [eax], edx
    CallAt(c, 0x0045AF50, 0x0044A817);  // 0044A812 call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 0044A817 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 0044A81A lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0044A81E mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0044A827);  // 0044A822 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044A827 mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 0044A82E jz 0x0044A835
        c.esi = c.eax + 0x4u;  // 0044A830 lea esi, [eax+0x04]
        goto loc_0044A837;  // 0044A833 jmp 0x0044A837
    }
    c.esi = 0u;  // 0044A835 xor esi, esi
loc_0044A837:
    Push(c, 0x7F7F70u);  // 0044A837 push 0x7F7F70
    c.ecx = c.esp + 0x20u;  // 0044A83C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0044A845);  // 0044A840 call 0x0011EB50
    Push(c, 0x922E90u);  // 0044A845 push 0x922E90
    Push(c, 0x922E90u);  // 0044A84A push 0x922E90
    Push(c, 0x922EBCu);  // 0044A84F push 0x922EBC
    Push(c, 0x922E90u);  // 0044A854 push 0x922E90
    Push(c, c.eax);  // 0044A859 push eax
    Push(c, c.ecx);  // 0044A85A push ecx
    c.ecx = R32(c.esi);  // 0044A85B mov ecx, [esi]
    c.eax = c.esp;  // 0044A85D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0044A85F mov [esp+0x38], esp
    Push(c, 0x159530u);  // 0044A863 push 0x159530
    Push(c, c.ebp);  // 0044A868 push ebp
    Push(c, c.ebp);  // 0044A869 push ebp
    Push(c, c.ebp);  // 0044A86A push ebp
    Push(c, c.ebp);  // 0044A86B push ebp
    W8(c.esp + 0xA0u, uint8_t(0xCu));  // 0044A86C mov byte ptr [esp+0xA0], 0x0C
    W32(c.eax, c.ecx);  // 0044A874 mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x0044A87B);  // 0044A876 call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 0044A87B add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 0044A87E lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0044A882 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0044A88B);  // 0044A886 call 0x0011D640
    c.eax = R32(c.esp + 0x54u);  // 0044A88B mov eax, [esp+0x54]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 0044A891 mov byte ptr [esp+0x74], 0x03
    if (ua != ub) {  // 0044A896 jz 0x0044A8A1
        Push(c, c.eax);  // 0044A898 push eax
        CallAt(c, 0x002F5E10, 0x0044A89E);  // 0044A899 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044A89E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x60u);  // 0044A8A1 mov eax, [esp+0x60]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0044A8A7 mov dword ptr [esp+0x74], 0xFFFFFFFF
    if (ua != ub) {  // 0044A8AF jz 0x0044A8BA
        Push(c, c.eax);  // 0044A8B1 push eax
        CallAt(c, 0x002F5E10, 0x0044A8B7);  // 0044A8B2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044A8B7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 0044A8BA mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 0044A8BE pop edi
    c.esi = Pop(c);  // 0044A8BF pop esi
    c.ebp = Pop(c);  // 0044A8C0 pop ebp
    W32(c.fs_base, c.ecx);  // 0044A8C1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044A8C8 pop ebx
    c.esp = c.esp + 0x68u;  // 0044A8C9 add esp, 0x68
    return Ret(c);  // 0044A8CC ret
}

// BroLvl_prologue_SpawnVehicleDrone (0044E120): calls Scr_Wait, the script interface's GScr_GetVehicleNode ("targetname"), the script interface's GScr_SpawnVehicle ("p47", "v_p47"), ScrField_vehicletype ("p47"), the script interface's GScr_SpawnVehicle ("willyjeep", "jeep", "v_willysjeep"), the script interface's GScr_SpawnVehicle ("willyjeep", "Stuka", "Stuka", "stuka_prologue"), ScrField_vehicletype ("Stuka"), Scr_StartThread_ent_i_i_b_PROLOGUE, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, ScrField_stuka_wing_PROLOGUE (2 times), the script interface's GScr_LinkTo, ScrField_stuka_wing_PROLOGUE ("stuka_leftwing_prologue"), the script interface's GScr_SetModel, the script interface's GScr_SpawnVehicle ("Stuka", "Stuka", "stuka_prologue"), ScrField_vehicletype ("Stuka"), ScrCall_ScrEnt_SetScriptNoteworthy ("noturrets"), Scr_StartThread_ent_i_i_b_PROLOGUE, ScrField_stuka_wing_PROLOGUE ("script_model"), ScrCall_ScrEnt_GetOrigin, ScrCall_GScr_Spawn, ScrField_stuka_wing_PROLOGUE, ScrIface_Jump4FC, ScrField_stuka_wing_PROLOGUE ("stuka_leftwing_prologue"), the script interface's GScr_SetModel, the script interface's GScr_SpawnVehicle ("p47", "v_p47"), ScrField_vehicletype, Scr_StartThread_ent_i_PROLOGUE, the script interface's GScr_SpawnVehicle ("ShermanTank", "sherman", "v_sherman"), ScrField_vehicletype ("ShermanTank"), ScrField_h147beb00, BroScr_TankInit_2 ("no_turret"), Scr_StartThread_ent_f_PROLOGUE, the script interface's GScr_SpawnVehicle ("prologue::Vehicle_TankDeath", "PanzerIV", "panzeriv", "v_panzeriv"), ScrField_vehicletype ("PanzerIV"), ScrField_h147beb00, BroScr_TankInit, Scr_StartThread_ent_f_PROLOGUE, Scr_HashName ("prologue::Vehicle_TankDeath"), the script interface's GScr_SetEntVar, the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_VehNodeHasScriptDelay, ScrVehNodeField_script_delay, Scr_StartThread_ent_str_f_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_PlaneSpawnWingTurrets, BroScr_PlaneSpawnWingTurrets_P47, BroLvl_prologue_Event1Flow; in an SEH frame, its script strings released
void BroLvl_prologue_SpawnVehicleDrone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0044E120 push 0xFFFFFFFF
    Push(c, 0x33D570u);  // 0044E122 push 0x33D570
    c.eax = R32(c.fs_base);  // 0044E127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044E12D push eax
    W32(c.fs_base, c.esp);  // 0044E12E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0044E135 sub esp, 0x24
    Push(c, c.ebx);  // 0044E138 push ebx
    Push(c, c.ebp);  // 0044E139 push ebp
    Push(c, c.esi);  // 0044E13A push esi
    Push(c, c.edi);  // 0044E13B push edi
    c.ecx = R32(c.esp + 0x54u);  // 0044E13C mov ecx, [esp+0x54]
    LoadSS(c, 0, R32(0x922EACu));  // 0044E140 movss xmm0, dword ptr [0x00922EAC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0044E148 or edi, 0xFFFFFFFF
    c.esi = 0u;  // 0044E14B xor esi, esi
    W32(c.esp + 0x54u, c.ecx);  // 0044E14D mov [esp+0x54], ecx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0044E151 movss xmm1, dword ptr [esp+0x54]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0044E15A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebx = 0x1u;  // 0044E15E mov ebx, 0x01
    W32(c.esp + 0x3Cu, c.ebx);  // 0044E163 mov [esp+0x3C], ebx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0044E167 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.edi);  // 0044E16D mov [esp+0x10], edi
    if (EvenParity(ua & ub)) {  // 0044E171 jnp 0x0044E17C
        Push(c, c.ecx);  // 0044E173 push ecx
        CallAt(c, 0x0011E4F0, 0x0044E179);  // 0044E174 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0044E179 add esp, 0x04
    }
    c.ebp = R32(c.esp + 0x58u);  // 0044E17C mov ebp, [esp+0x58]
    if (c.ebp == R32(0x922EC0u)) {  // 0044E186 jnz 0x0044E18D
        c.ebp = 0x3E8u;  // 0044E188 mov ebp, 0x3E8
    }
    Push(c, 0x82DDA8u);  // 0044E18D push 0x82DDA8
    c.ecx = c.esp + 0x58u;  // 0044E192 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x0044E19B);  // 0044E196 call 0x0011EB50
    Push(c, 0x0u);  // 0044E19B push 0x00
    Push(c, 0x0u);  // 0044E19D push 0x00
    c.eax = c.esp + 0x5Cu;  // 0044E19F lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0044E1A3 push eax
    c.ecx = c.esp + 0x5Cu;  // 0044E1A4 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0044E1A8 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0044E1A9 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221D0u), 0x0044E1B4);  // 0044E1AE call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044E1B4 add esp, 0x10
    c.ecx = c.esp + 0x54u;  // 0044E1B7 lea ecx, [esp+0x54]
    W32(c.esp + 0x10u, c.eax);  // 0044E1BB mov [esp+0x10], eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E1BF mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0044E1C8);  // 0044E1C3 call 0x0011D640
    c.eax = R32(c.esp + 0x4Cu);  // 0044E1C8 mov eax, [esp+0x4C]
    if (c.eax == R32(0x922EB4u)) goto loc_0044EC98;  // 0044E1D2 jz 0x0044EC98
    if (c.eax != 0x1C6B7u) goto loc_0044E2B4;  // 0044E1DD jnz 0x0044E2B4
    Push(c, 0x7F82B8u);  // 0044E1E3 push 0x7F82B8
    c.ecx = c.esp + 0x50u;  // 0044E1E8 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x0044E1F1);  // 0044E1EC call 0x0011EB50
    Push(c, 0x7F82B4u);  // 0044E1F1 push 0x7F82B4
    c.ecx = c.esp + 0x5Cu;  // 0044E1F6 lea ecx, [esp+0x5C]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0044E1FA mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011EB50, 0x0044E204);  // 0044E1FF call 0x0011EB50
    Push(c, 0x7F82ACu);  // 0044E204 push 0x7F82AC
    c.ecx = c.esp + 0x58u;  // 0044E209 lea ecx, [esp+0x58]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 0044E20D mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011EB50, 0x0044E217);  // 0044E212 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0044E217 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0044E21A push 0x00
    c.edx = c.esp + 0x20u;  // 0044E21C lea edx, [esp+0x20]
    Push(c, c.edx);  // 0044E220 push edx
    c.eax = c.esp + 0x30u;  // 0044E221 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0044E225 push eax
    c.ecx = c.esp + 0x58u;  // 0044E226 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0044E22A push ecx
    c.edx = c.esp + 0x68u;  // 0044E22B lea edx, [esp+0x68]
    Push(c, c.edx);  // 0044E22F push edx
    c.eax = c.esp + 0x68u;  // 0044E230 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0044E234 push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 0044E235 mov byte ptr [esp+0x54], 0x05
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044E23A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044E240 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044E246 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0044E24C movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044E252 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0044E258 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222FCu), 0x0044E264);  // 0044E25E call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0044E264 add esp, 0x18
    c.ecx = c.esp + 0x54u;  // 0044E267 lea ecx, [esp+0x54]
    c.esi = c.eax;  // 0044E26B mov esi, eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 0044E26D mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D640, 0x0044E277);  // 0044E272 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 0044E277 lea ecx, [esp+0x58]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0044E27B mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x0044E285);  // 0044E280 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 0044E285 lea ecx, [esp+0x4C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E289 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0044E292);  // 0044E28D call 0x0011D640
    Push(c, 0x7F82B4u);  // 0044E292 push 0x7F82B4
loc_0044E297:
    Push(c, c.ecx);  // 0044E297 push ecx
    c.eax = c.esp;  // 0044E298 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0044E29A mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 0044E29E mov [eax], esi
    CallAt(c, 0x0018EC80, 0x0044E2A5);  // 0044E2A0 call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 0044E2A5 add esp, 0x04
    c.ecx = c.eax;  // 0044E2A8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044E2AF);  // 0044E2AA call 0x0011DD20
    goto loc_0044EAEE;  // 0044E2AF jmp 0x0044EAEE
loc_0044E2B4:
    if (c.eax == 0x3498D0u) {  // 0044E2B9 jnz 0x0044E378
        Push(c, 0x7F4948u);  // 0044E2BF push 0x7F4948
        c.ecx = c.esp + 0x50u;  // 0044E2C4 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x0044E2CD);  // 0044E2C8 call 0x0011EB50
        Push(c, 0x7F82A4u);  // 0044E2CD push 0x7F82A4
        c.ecx = c.esp + 0x5Cu;  // 0044E2D2 lea ecx, [esp+0x5C]
        W8(c.esp + 0x40u, uint8_t(0x6u));  // 0044E2D6 mov byte ptr [esp+0x40], 0x06
        CallAt(c, 0x0011EB50, 0x0044E2E0);  // 0044E2DB call 0x0011EB50
        Push(c, 0x7F8294u);  // 0044E2E0 push 0x7F8294
        c.ecx = c.esp + 0x58u;  // 0044E2E5 lea ecx, [esp+0x58]
        W8(c.esp + 0x40u, uint8_t(0x7u));  // 0044E2E9 mov byte ptr [esp+0x40], 0x07
        CallAt(c, 0x0011EB50, 0x0044E2F3);  // 0044E2EE call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0044E2F3 xorps xmm0, xmm0
        Push(c, 0x0u);  // 0044E2F6 push 0x00
        c.ecx = c.esp + 0x2Cu;  // 0044E2F8 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0044E2FC push ecx
        c.edx = c.esp + 0x24u;  // 0044E2FD lea edx, [esp+0x24]
        Push(c, c.edx);  // 0044E301 push edx
        c.eax = c.esp + 0x58u;  // 0044E302 lea eax, [esp+0x58]
        Push(c, c.eax);  // 0044E306 push eax
        c.ecx = c.esp + 0x68u;  // 0044E307 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 0044E30B push ecx
        c.edx = c.esp + 0x68u;  // 0044E30C lea edx, [esp+0x68]
        Push(c, c.edx);  // 0044E310 push edx
        W8(c.esp + 0x54u, uint8_t(0x8u));  // 0044E311 mov byte ptr [esp+0x54], 0x08
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0044E316 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044E31C movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0044E322 movss [esp+0x48], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044E328 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044E32E movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044E334 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x9222FCu), 0x0044E340);  // 0044E33A call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0044E340 add esp, 0x18
        c.ecx = c.esp + 0x54u;  // 0044E343 lea ecx, [esp+0x54]
        c.esi = c.eax;  // 0044E347 mov esi, eax
        W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 0044E349 mov byte ptr [esp+0x3C], 0x07
        CallAt(c, 0x0011D640, 0x0044E353);  // 0044E34E call 0x0011D640
        c.ecx = c.esp + 0x58u;  // 0044E353 lea ecx, [esp+0x58]
        W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 0044E357 mov byte ptr [esp+0x3C], 0x06
        CallAt(c, 0x0011D640, 0x0044E361);  // 0044E35C call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 0044E361 lea ecx, [esp+0x4C]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E365 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E36E);  // 0044E369 call 0x0011D640
        Push(c, 0x7F4948u);  // 0044E36E push 0x7F4948
        goto loc_0044E297;  // 0044E373 jmp 0x0044E297
    }
    if (c.eax == 0x70BD901u) {  // 0044E37D jnz 0x0044E541
        Push(c, 0x7F60D0u);  // 0044E383 push 0x7F60D0
        c.ecx = c.esp + 0x1Cu;  // 0044E388 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0044E391);  // 0044E38C call 0x0011EB50
        Push(c, 0x7F60D0u);  // 0044E391 push 0x7F60D0
        c.ecx = c.esp + 0x50u;  // 0044E396 lea ecx, [esp+0x50]
        W8(c.esp + 0x40u, uint8_t(0x9u));  // 0044E39A mov byte ptr [esp+0x40], 0x09
        CallAt(c, 0x0011EB50, 0x0044E3A4);  // 0044E39F call 0x0011EB50
        Push(c, 0x7F60C0u);  // 0044E3A4 push 0x7F60C0
        c.ecx = c.esp + 0x58u;  // 0044E3A9 lea ecx, [esp+0x58]
        W8(c.esp + 0x40u, uint8_t(0xAu));  // 0044E3AD mov byte ptr [esp+0x40], 0x0A
        CallAt(c, 0x0011EB50, 0x0044E3B7);  // 0044E3B2 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0044E3B7 xorps xmm0, xmm0
        Push(c, 0x0u);  // 0044E3BA push 0x00
        c.eax = c.esp + 0x2Cu;  // 0044E3BC lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0044E3C0 push eax
        c.ecx = c.esp + 0x24u;  // 0044E3C1 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0044E3C5 push ecx
        c.edx = c.esp + 0x24u;  // 0044E3C6 lea edx, [esp+0x24]
        Push(c, c.edx);  // 0044E3CA push edx
        c.eax = c.esp + 0x5Cu;  // 0044E3CB lea eax, [esp+0x5C]
        Push(c, c.eax);  // 0044E3CF push eax
        c.ecx = c.esp + 0x68u;  // 0044E3D0 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 0044E3D4 push ecx
        W8(c.esp + 0x54u, uint8_t(0xBu));  // 0044E3D5 mov byte ptr [esp+0x54], 0x0B
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0044E3DA movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044E3E0 movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0044E3E6 movss [esp+0x48], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044E3EC movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044E3F2 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044E3F8 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x9222FCu), 0x0044E404);  // 0044E3FE call [0x009222FC]
        c.esi = c.eax;  // 0044E404 mov esi, eax
        c.esp = c.esp + 0x18u;  // 0044E406 add esp, 0x18
        c.ecx = c.esp + 0x54u;  // 0044E409 lea ecx, [esp+0x54]
        W32(c.esp + 0x58u, c.esi);  // 0044E40D mov [esp+0x58], esi
        W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 0044E411 mov byte ptr [esp+0x3C], 0x0A
        CallAt(c, 0x0011D640, 0x0044E41B);  // 0044E416 call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 0044E41B lea ecx, [esp+0x4C]
        W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 0044E41F mov byte ptr [esp+0x3C], 0x09
        CallAt(c, 0x0011D640, 0x0044E429);  // 0044E424 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 0044E429 lea ecx, [esp+0x18]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E42D mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E436);  // 0044E431 call 0x0011D640
        Push(c, 0x7F60D0u);  // 0044E436 push 0x7F60D0
        Push(c, c.ecx);  // 0044E43B push ecx
        c.eax = c.esp;  // 0044E43C mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 0044E43E mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 0044E442 mov [eax], esi
        CallAt(c, 0x0018EC80, 0x0044E449);  // 0044E444 call 0x0018EC80
        c.esp = c.esp + 0x4u;  // 0044E449 add esp, 0x04
        c.ecx = c.eax;  // 0044E44C mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0044E453);  // 0044E44E call 0x0011DD20
        c.edx = c.esp + 0x54u;  // 0044E453 lea edx, [esp+0x54]
        Push(c, c.edx);  // 0044E457 push edx
        Push(c, 0x922EBCu);  // 0044E458 push 0x922EBC
        c.eax = c.esp + 0x54u;  // 0044E45D lea eax, [esp+0x54]
        Push(c, c.eax);  // 0044E461 push eax
        Push(c, c.ecx);  // 0044E462 push ecx
        c.eax = c.esp;  // 0044E463 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0044E465 mov [esp+0x28], esp
        Push(c, 0x1529C0u);  // 0044E469 push 0x1529C0
        Push(c, 0x0u);  // 0044E46E push 0x00
        Push(c, 0x0u);  // 0044E470 push 0x00
        Push(c, 0x0u);  // 0044E472 push 0x00
        Push(c, 0x0u);  // 0044E474 push 0x00
        W8(c.esp + 0x78u, uint8_t(0x0u));  // 0044E476 mov byte ptr [esp+0x78], 0x00
        W32(c.esp + 0x70u, 0x3u);  // 0044E47B mov dword ptr [esp+0x70], 0x03
        W32(c.eax, c.esi);  // 0044E483 mov [eax], esi
        CallAt(c, 0x0045ABB0, 0x0044E48A);  // 0044E485 call 0x0045ABB0
        c.esp = c.esp + 0x24u;  // 0044E48A add esp, 0x24
        Push(c, 0x83AB98u);  // 0044E48D push 0x83AB98
        c.ecx = c.esp + 0x58u;  // 0044E492 lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x0044E49B);  // 0044E496 call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 0044E49B lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0044E49F push ecx
        W8(c.esp + 0x40u, uint8_t(0xCu));  // 0044E4A0 mov byte ptr [esp+0x40], 0x0C
        c.ecx = c.esp + 0x5Cu;  // 0044E4A5 lea ecx, [esp+0x5C]
        CallAt(c, 0x00119DA0, 0x0044E4AE);  // 0044E4A9 call 0x00119DA0
        Push(c, 0x0u);  // 0044E4AE push 0x00
        Push(c, c.eax);  // 0044E4B0 push eax
        c.edx = c.esp + 0x5Cu;  // 0044E4B1 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 0044E4B5 push edx
        CallAt(c, R32(0x9222F0u), 0x0044E4BC);  // 0044E4B6 call [0x009222F0]
        c.esp = c.esp + 0x8u;  // 0044E4BC add esp, 0x08
        c.edi = c.eax;  // 0044E4BF mov edi, eax
        c.eax = c.esp;  // 0044E4C1 mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 0044E4C3 mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 0044E4C7 mov [eax], esi
        CallAt(c, 0x00422C40, 0x0044E4CE);  // 0044E4C9 call 0x00422C40
        c.esp = c.esp + 0x4u;  // 0044E4CE add esp, 0x04
        c.ecx = c.esp + 0x54u;  // 0044E4D1 lea ecx, [esp+0x54]
        W32(c.eax, c.edi);  // 0044E4D5 mov [eax], edi
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E4D7 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E4E0);  // 0044E4DB call 0x0011D640
        Push(c, c.ecx);  // 0044E4E0 push ecx
        c.eax = c.esp;  // 0044E4E1 mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 0044E4E3 mov [esp+0x58], esp
        W32(c.eax, c.esi);  // 0044E4E7 mov [eax], esi
        CallAt(c, 0x00422C40, 0x0044E4EE);  // 0044E4E9 call 0x00422C40
        c.eax = R32(c.eax);  // 0044E4EE mov eax, [eax]
        Push(c, c.esi);  // 0044E4F0 push esi
        Push(c, c.eax);  // 0044E4F1 push eax
        CallAt(c, R32(0x9224FCu), 0x0044E4F8);  // 0044E4F2 call [0x009224FC]
        c.esp = c.esp + 0xCu;  // 0044E4F8 add esp, 0x0C
        Push(c, 0x7F609Cu);  // 0044E4FB push 0x7F609C
        c.ecx = c.esp + 0x58u;  // 0044E500 lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x0044E509);  // 0044E504 call 0x0011EB50
        Push(c, c.ecx);  // 0044E509 push ecx
        c.eax = c.esp;  // 0044E50A mov eax, esp
        W8(c.esp + 0x40u, uint8_t(0xDu));  // 0044E50C mov byte ptr [esp+0x40], 0x0D
        W32(c.esp + 0x5Cu, c.esp);  // 0044E511 mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 0044E515 mov [eax], esi
        CallAt(c, 0x00422C40, 0x0044E51C);  // 0044E517 call 0x00422C40
        c.eax = R32(c.eax);  // 0044E51C mov eax, [eax]
        Push(c, 0x0u);  // 0044E51E push 0x00
        c.ecx = c.esp + 0x5Cu;  // 0044E520 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0044E524 push ecx
        Push(c, c.eax);  // 0044E525 push eax
        CallAt(c, R32(0x922548u), 0x0044E52C);  // 0044E526 call [0x00922548]
        c.esp = c.esp + 0x10u;  // 0044E52C add esp, 0x10
        c.ecx = c.esp + 0x54u;  // 0044E52F lea ecx, [esp+0x54]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E533 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E53C);  // 0044E537 call 0x0011D640
        goto loc_0044EAEE;  // 0044E53C jmp 0x0044EAEE
    }
    if (c.eax == 0x229C91ACu) {  // 0044E546 jnz 0x0044E743
        Push(c, 0x7F60D0u);  // 0044E54C push 0x7F60D0
        c.ecx = c.esp + 0x1Cu;  // 0044E551 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0044E55A);  // 0044E555 call 0x0011EB50
        Push(c, 0x7F60D0u);  // 0044E55A push 0x7F60D0
        c.ecx = c.esp + 0x50u;  // 0044E55F lea ecx, [esp+0x50]
        W8(c.esp + 0x40u, uint8_t(0xEu));  // 0044E563 mov byte ptr [esp+0x40], 0x0E
        CallAt(c, 0x0011EB50, 0x0044E56D);  // 0044E568 call 0x0011EB50
        Push(c, 0x7F60C0u);  // 0044E56D push 0x7F60C0
        c.ecx = c.esp + 0x58u;  // 0044E572 lea ecx, [esp+0x58]
        W8(c.esp + 0x40u, uint8_t(0xFu));  // 0044E576 mov byte ptr [esp+0x40], 0x0F
        CallAt(c, 0x0011EB50, 0x0044E580);  // 0044E57B call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0044E580 xorps xmm0, xmm0
        Push(c, 0x0u);  // 0044E583 push 0x00
        c.edx = c.esp + 0x2Cu;  // 0044E585 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0044E589 push edx
        c.eax = c.esp + 0x24u;  // 0044E58A lea eax, [esp+0x24]
        Push(c, c.eax);  // 0044E58E push eax
        c.ecx = c.esp + 0x24u;  // 0044E58F lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0044E593 push ecx
        c.edx = c.esp + 0x5Cu;  // 0044E594 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 0044E598 push edx
        c.eax = c.esp + 0x68u;  // 0044E599 lea eax, [esp+0x68]
        Push(c, c.eax);  // 0044E59D push eax
        W8(c.esp + 0x54u, uint8_t(0x10u));  // 0044E59E mov byte ptr [esp+0x54], 0x10
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0044E5A3 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044E5A9 movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0044E5AF movss [esp+0x48], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044E5B5 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044E5BB movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044E5C1 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x9222FCu), 0x0044E5CD);  // 0044E5C7 call [0x009222FC]
        c.esi = c.eax;  // 0044E5CD mov esi, eax
        c.esp = c.esp + 0x18u;  // 0044E5CF add esp, 0x18
        c.ecx = c.esp + 0x54u;  // 0044E5D2 lea ecx, [esp+0x54]
        W32(c.esp + 0x58u, c.esi);  // 0044E5D6 mov [esp+0x58], esi
        W8(c.esp + 0x3Cu, uint8_t(0xFu));  // 0044E5DA mov byte ptr [esp+0x3C], 0x0F
        CallAt(c, 0x0011D640, 0x0044E5E4);  // 0044E5DF call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 0044E5E4 lea ecx, [esp+0x4C]
        W8(c.esp + 0x3Cu, uint8_t(0xEu));  // 0044E5E8 mov byte ptr [esp+0x3C], 0x0E
        CallAt(c, 0x0011D640, 0x0044E5F2);  // 0044E5ED call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 0044E5F2 lea ecx, [esp+0x18]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E5F6 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E5FF);  // 0044E5FA call 0x0011D640
        Push(c, 0x7F60D0u);  // 0044E5FF push 0x7F60D0
        Push(c, c.ecx);  // 0044E604 push ecx
        c.eax = c.esp;  // 0044E605 mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 0044E607 mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 0044E60B mov [eax], esi
        CallAt(c, 0x0018EC80, 0x0044E612);  // 0044E60D call 0x0018EC80
        c.esp = c.esp + 0x4u;  // 0044E612 add esp, 0x04
        c.ecx = c.eax;  // 0044E615 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0044E61C);  // 0044E617 call 0x0011DD20
        Push(c, 0x7F60B4u);  // 0044E61C push 0x7F60B4
        c.ecx = c.esp + 0x58u;  // 0044E621 lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x0044E62A);  // 0044E625 call 0x0011EB50
        c.ecx = c.esp + 0x54u;  // 0044E62A lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0044E62E push ecx
        c.ecx = c.esp + 0x5Cu;  // 0044E62F lea ecx, [esp+0x5C]
        W8(c.esp + 0x40u, uint8_t(0x11u));  // 0044E633 mov byte ptr [esp+0x40], 0x11
        CallAt(c, 0x0011A0A0, 0x0044E63D);  // 0044E638 call 0x0011A0A0
        c.ecx = c.esp + 0x54u;  // 0044E63D lea ecx, [esp+0x54]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E641 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E64A);  // 0044E645 call 0x0011D640
        c.edx = c.esp + 0x54u;  // 0044E64A lea edx, [esp+0x54]
        Push(c, c.edx);  // 0044E64E push edx
        Push(c, 0x922EBCu);  // 0044E64F push 0x922EBC
        c.eax = c.esp + 0x54u;  // 0044E654 lea eax, [esp+0x54]
        Push(c, c.eax);  // 0044E658 push eax
        Push(c, c.ecx);  // 0044E659 push ecx
        c.eax = c.esp;  // 0044E65A mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0044E65C mov [esp+0x28], esp
        Push(c, 0x1529C0u);  // 0044E660 push 0x1529C0
        Push(c, 0x0u);  // 0044E665 push 0x00
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 0044E667 mov byte ptr [esp+0x6C], 0x00
        W32(c.esp + 0x64u, 0x3u);  // 0044E66C mov dword ptr [esp+0x64], 0x03
        W32(c.eax, c.esi);  // 0044E674 mov [eax], esi
        Push(c, 0x0u);  // 0044E676 push 0x00
        Push(c, 0x0u);  // 0044E678 push 0x00
        Push(c, 0x0u);  // 0044E67A push 0x00
        CallAt(c, 0x0045ABB0, 0x0044E681);  // 0044E67C call 0x0045ABB0
        c.esp = c.esp + 0x24u;  // 0044E681 add esp, 0x24
        Push(c, 0x83AB98u);  // 0044E684 push 0x83AB98
        c.ecx = c.esp + 0x58u;  // 0044E689 lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x0044E692);  // 0044E68D call 0x0011EB50
        Push(c, c.ecx);  // 0044E692 push ecx
        c.eax = c.esp;  // 0044E693 mov eax, esp
        W8(c.esp + 0x40u, uint8_t(0x12u));  // 0044E695 mov byte ptr [esp+0x40], 0x12
        W32(c.esp + 0x50u, c.esp);  // 0044E69A mov [esp+0x50], esp
        W32(c.eax, c.esi);  // 0044E69E mov [eax], esi
        CallAt(c, 0x00422C40, 0x0044E6A5);  // 0044E6A0 call 0x00422C40
        c.esp = c.esp + 0x4u;  // 0044E6A5 add esp, 0x04
        Push(c, 0x0u);  // 0044E6A8 push 0x00
        c.ecx = c.esp + 0x2Cu;  // 0044E6AA lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0044E6AE push ecx
        c.ecx = c.esp + 0x60u;  // 0044E6AF lea ecx, [esp+0x60]
        c.edi = c.eax;  // 0044E6B3 mov edi, eax
        CallAt(c, 0x00119DA0, 0x0044E6BA);  // 0044E6B5 call 0x00119DA0
        Push(c, c.eax);  // 0044E6BA push eax
        c.edx = c.esp + 0x5Cu;  // 0044E6BB lea edx, [esp+0x5C]
        Push(c, c.edx);  // 0044E6BF push edx
        c.eax = c.esp + 0x24u;  // 0044E6C0 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0044E6C4 push eax
        CallAt(c, 0x0011A390, 0x0044E6CA);  // 0044E6C5 call 0x0011A390
        c.ecx = R32(c.eax);  // 0044E6CA mov ecx, [eax]
        W32(c.edi, c.ecx);  // 0044E6CC mov [edi], ecx
        c.esp = c.esp + 0x10u;  // 0044E6CE add esp, 0x10
        c.ecx = c.esp + 0x54u;  // 0044E6D1 lea ecx, [esp+0x54]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E6D5 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E6DE);  // 0044E6D9 call 0x0011D640
        c.edx = c.esp + 0x58u;  // 0044E6DE lea edx, [esp+0x58]
        Push(c, c.edx);  // 0044E6E2 push edx
        Push(c, c.ecx);  // 0044E6E3 push ecx
        c.eax = c.esp;  // 0044E6E4 mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 0044E6E6 mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 0044E6EA mov [eax], esi
        CallAt(c, 0x00422C40, 0x0044E6F1);  // 0044E6EC call 0x00422C40
        c.esp = c.esp + 0x4u;  // 0044E6F1 add esp, 0x04
        Push(c, c.eax);  // 0044E6F4 push eax
        CallAt(c, 0x0011A3E0, 0x0044E6FA);  // 0044E6F5 call 0x0011A3E0
        c.esp = c.esp + 0x8u;  // 0044E6FA add esp, 0x08
        Push(c, 0x7F609Cu);  // 0044E6FD push 0x7F609C
        c.ecx = c.esp + 0x58u;  // 0044E702 lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x0044E70B);  // 0044E706 call 0x0011EB50
        Push(c, c.ecx);  // 0044E70B push ecx
        c.eax = c.esp;  // 0044E70C mov eax, esp
        W8(c.esp + 0x40u, uint8_t(0x13u));  // 0044E70E mov byte ptr [esp+0x40], 0x13
        W32(c.esp + 0x5Cu, c.esp);  // 0044E713 mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 0044E717 mov [eax], esi
        CallAt(c, 0x00422C40, 0x0044E71E);  // 0044E719 call 0x00422C40
        c.eax = R32(c.eax);  // 0044E71E mov eax, [eax]
        Push(c, 0x0u);  // 0044E720 push 0x00
        c.ecx = c.esp + 0x5Cu;  // 0044E722 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0044E726 push ecx
        Push(c, c.eax);  // 0044E727 push eax
        CallAt(c, R32(0x922548u), 0x0044E72E);  // 0044E728 call [0x00922548]
        c.esp = c.esp + 0x10u;  // 0044E72E add esp, 0x10
        c.ecx = c.esp + 0x54u;  // 0044E731 lea ecx, [esp+0x54]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E735 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E73E);  // 0044E739 call 0x0011D640
        goto loc_0044EAEE;  // 0044E73E jmp 0x0044EAEE
    }
    if (c.eax == 0x6BC0B24Fu) {  // 0044E748 jnz 0x0044E84A
        Push(c, 0x7F82B8u);  // 0044E74E push 0x7F82B8
        c.ecx = c.esp + 0x50u;  // 0044E753 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x0044E75C);  // 0044E757 call 0x0011EB50
        Push(c, 0x7F82B4u);  // 0044E75C push 0x7F82B4
        c.ecx = c.esp + 0x5Cu;  // 0044E761 lea ecx, [esp+0x5C]
        W8(c.esp + 0x40u, uint8_t(0x14u));  // 0044E765 mov byte ptr [esp+0x40], 0x14
        CallAt(c, 0x0011EB50, 0x0044E76F);  // 0044E76A call 0x0011EB50
        Push(c, 0x7F82ACu);  // 0044E76F push 0x7F82AC
        c.ecx = c.esp + 0x58u;  // 0044E774 lea ecx, [esp+0x58]
        W8(c.esp + 0x40u, uint8_t(0x15u));  // 0044E778 mov byte ptr [esp+0x40], 0x15
        CallAt(c, 0x0011EB50, 0x0044E782);  // 0044E77D call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0044E782 xorps xmm0, xmm0
        Push(c, 0x0u);  // 0044E785 push 0x00
        c.edx = c.esp + 0x2Cu;  // 0044E787 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0044E78B push edx
        c.eax = c.esp + 0x24u;  // 0044E78C lea eax, [esp+0x24]
        Push(c, c.eax);  // 0044E790 push eax
        c.ecx = c.esp + 0x58u;  // 0044E791 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0044E795 push ecx
        c.edx = c.esp + 0x68u;  // 0044E796 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0044E79A push edx
        c.eax = c.esp + 0x68u;  // 0044E79B lea eax, [esp+0x68]
        Push(c, c.eax);  // 0044E79F push eax
        W8(c.esp + 0x54u, uint8_t(0x16u));  // 0044E7A0 mov byte ptr [esp+0x54], 0x16
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0044E7A5 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044E7AB movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0044E7B1 movss [esp+0x48], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044E7B7 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044E7BD movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044E7C3 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x9222FCu), 0x0044E7CF);  // 0044E7C9 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0044E7CF add esp, 0x18
        c.ecx = c.esp + 0x54u;  // 0044E7D2 lea ecx, [esp+0x54]
        c.esi = c.eax;  // 0044E7D6 mov esi, eax
        W8(c.esp + 0x3Cu, uint8_t(0x15u));  // 0044E7D8 mov byte ptr [esp+0x3C], 0x15
        CallAt(c, 0x0011D640, 0x0044E7E2);  // 0044E7DD call 0x0011D640
        c.ecx = c.esp + 0x58u;  // 0044E7E2 lea ecx, [esp+0x58]
        W8(c.esp + 0x3Cu, uint8_t(0x14u));  // 0044E7E6 mov byte ptr [esp+0x3C], 0x14
        CallAt(c, 0x0011D640, 0x0044E7F0);  // 0044E7EB call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 0044E7F0 lea ecx, [esp+0x4C]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E7F4 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E7FD);  // 0044E7F8 call 0x0011D640
        Push(c, 0x7F82B8u);  // 0044E7FD push 0x7F82B8
        Push(c, c.ecx);  // 0044E802 push ecx
        c.eax = c.esp;  // 0044E803 mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 0044E805 mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 0044E809 mov [eax], esi
        CallAt(c, 0x0018EC80, 0x0044E810);  // 0044E80B call 0x0018EC80
        c.esp = c.esp + 0x4u;  // 0044E810 add esp, 0x04
        c.ecx = c.eax;  // 0044E813 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0044E81A);  // 0044E815 call 0x0011DD20
        c.ecx = c.esp + 0x54u;  // 0044E81A lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0044E81E push ecx
        Push(c, c.ecx);  // 0044E81F push ecx
        c.eax = c.esp;  // 0044E820 mov eax, esp
        W32(c.esp + 0x60u, c.esp);  // 0044E822 mov [esp+0x60], esp
        Push(c, 0x155E50u);  // 0044E826 push 0x155E50
        Push(c, 0x0u);  // 0044E82B push 0x00
        Push(c, 0x0u);  // 0044E82D push 0x00
        Push(c, 0x0u);  // 0044E82F push 0x00
        Push(c, 0x0u);  // 0044E831 push 0x00
        W32(c.esp + 0x70u, 0x2u);  // 0044E833 mov dword ptr [esp+0x70], 0x02
        W32(c.eax, c.esi);  // 0044E83B mov [eax], esi
        CallAt(c, 0x0045A680, 0x0044E842);  // 0044E83D call 0x0045A680
        c.esp = c.esp + 0x1Cu;  // 0044E842 add esp, 0x1C
        goto loc_0044EAEE;  // 0044E845 jmp 0x0044EAEE
    }
    if (c.eax == 0x1668B852u) {  // 0044E84F jnz 0x0044E993
        Push(c, 0x7F7930u);  // 0044E855 push 0x7F7930
        c.ecx = c.esp + 0x50u;  // 0044E85A lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x0044E863);  // 0044E85E call 0x0011EB50
        Push(c, 0x7F7594u);  // 0044E863 push 0x7F7594
        c.ecx = c.esp + 0x5Cu;  // 0044E868 lea ecx, [esp+0x5C]
        W8(c.esp + 0x40u, uint8_t(0x17u));  // 0044E86C mov byte ptr [esp+0x40], 0x17
        CallAt(c, 0x0011EB50, 0x0044E876);  // 0044E871 call 0x0011EB50
        Push(c, 0x7F790Cu);  // 0044E876 push 0x7F790C
        c.ecx = c.esp + 0x58u;  // 0044E87B lea ecx, [esp+0x58]
        W8(c.esp + 0x40u, uint8_t(0x18u));  // 0044E87F mov byte ptr [esp+0x40], 0x18
        CallAt(c, 0x0011EB50, 0x0044E889);  // 0044E884 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0044E889 xorps xmm0, xmm0
        Push(c, 0x0u);  // 0044E88C push 0x00
        c.edx = c.esp + 0x2Cu;  // 0044E88E lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0044E892 push edx
        c.eax = c.esp + 0x24u;  // 0044E893 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0044E897 push eax
        c.ecx = c.esp + 0x58u;  // 0044E898 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0044E89C push ecx
        c.edx = c.esp + 0x68u;  // 0044E89D lea edx, [esp+0x68]
        Push(c, c.edx);  // 0044E8A1 push edx
        c.eax = c.esp + 0x68u;  // 0044E8A2 lea eax, [esp+0x68]
        Push(c, c.eax);  // 0044E8A6 push eax
        W8(c.esp + 0x54u, uint8_t(0x19u));  // 0044E8A7 mov byte ptr [esp+0x54], 0x19
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0044E8AC movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044E8B2 movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0044E8B8 movss [esp+0x48], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044E8BE movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044E8C4 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044E8CA movss [esp+0x3C], xmm0
        CallAt(c, R32(0x9222FCu), 0x0044E8D6);  // 0044E8D0 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0044E8D6 add esp, 0x18
        c.ecx = c.esp + 0x54u;  // 0044E8D9 lea ecx, [esp+0x54]
        c.esi = c.eax;  // 0044E8DD mov esi, eax
        W8(c.esp + 0x3Cu, uint8_t(0x18u));  // 0044E8DF mov byte ptr [esp+0x3C], 0x18
        CallAt(c, 0x0011D640, 0x0044E8E9);  // 0044E8E4 call 0x0011D640
        c.ecx = c.esp + 0x58u;  // 0044E8E9 lea ecx, [esp+0x58]
        W8(c.esp + 0x3Cu, uint8_t(0x17u));  // 0044E8ED mov byte ptr [esp+0x3C], 0x17
        CallAt(c, 0x0011D640, 0x0044E8F7);  // 0044E8F2 call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 0044E8F7 lea ecx, [esp+0x4C]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044E8FB mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0044E904);  // 0044E8FF call 0x0011D640
        Push(c, 0x7F7930u);  // 0044E904 push 0x7F7930
        Push(c, c.ecx);  // 0044E909 push ecx
        c.eax = c.esp;  // 0044E90A mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 0044E90C mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 0044E910 mov [eax], esi
        CallAt(c, 0x0018EC80, 0x0044E917);  // 0044E912 call 0x0018EC80
        c.esp = c.esp + 0x4u;  // 0044E917 add esp, 0x04
        c.ecx = c.eax;  // 0044E91A mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0044E921);  // 0044E91C call 0x0011DD20
        Push(c, c.ecx);  // 0044E921 push ecx
        c.eax = c.esp;  // 0044E922 mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 0044E924 mov [esp+0x58], esp
        W32(c.eax, c.esi);  // 0044E928 mov [eax], esi
        CallAt(c, 0x0012DA10, 0x0044E92F);  // 0044E92A call 0x0012DA10
        c.ecx = c.esp;  // 0044E92F mov ecx, esp
        W32(c.esp + 0x58u, c.esp);  // 0044E931 mov [esp+0x58], esp
        Push(c, 0x7F7820u);  // 0044E935 push 0x7F7820
        W32(c.eax, 0x0u);  // 0044E93A mov dword ptr [eax], 0x00
        CallAt(c, 0x0011EB50, 0x0044E945);  // 0044E940 call 0x0011EB50
        Push(c, c.ecx);  // 0044E945 push ecx
        c.eax = c.esp;  // 0044E946 mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 0044E948 mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 0044E94C mov [eax], esi
        CallAt(c, 0x001673C0, 0x0044E953);  // 0044E94E call 0x001673C0
        LoadSS(c, 0, R32(0x83EB24u));  // 0044E953 movss xmm0, dword ptr [0x0083EB24]
        c.esp = c.esp + 0x8u;  // 0044E95B add esp, 0x08
        c.ecx = c.esp + 0x54u;  // 0044E95E lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0044E962 push ecx
        Push(c, c.ecx);  // 0044E963 push ecx
        c.eax = c.esp;  // 0044E964 mov eax, esp
        W32(c.esp + 0x60u, c.esp);  // 0044E966 mov [esp+0x60], esp
        Push(c, 0x420850u);  // 0044E96A push 0x420850
        Push(c, 0x0u);  // 0044E96F push 0x00
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0044E971 movss [esp+0x64], xmm0
        W32(c.eax, c.esi);  // 0044E977 mov [eax], esi
        Push(c, 0x0u);  // 0044E979 push 0x00
        Push(c, 0x0u);  // 0044E97B push 0x00
        Push(c, 0x0u);  // 0044E97D push 0x00
        CallAt(c, 0x0045A920, 0x0044E984);  // 0044E97F call 0x0045A920
        Push(c, 0x7F5148u);  // 0044E984 push 0x7F5148
        c.edx = c.esp + 0x74u;  // 0044E989 lea edx, [esp+0x74]
        Push(c, c.edx);  // 0044E98D push edx
        goto loc_0044EAD7;  // 0044E98E jmp 0x0044EAD7
    }
    if (c.eax != 0x9B9346CEu) goto loc_0044EAEE;  // 0044E998 jnz 0x0044EAEE
    Push(c, 0x7F6638u);  // 0044E99E push 0x7F6638
    c.ecx = c.esp + 0x50u;  // 0044E9A3 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x0044E9AC);  // 0044E9A7 call 0x0011EB50
    Push(c, 0x7F755Cu);  // 0044E9AC push 0x7F755C
    c.ecx = c.esp + 0x5Cu;  // 0044E9B1 lea ecx, [esp+0x5C]
    W8(c.esp + 0x40u, uint8_t(0x1Au));  // 0044E9B5 mov byte ptr [esp+0x40], 0x1A
    CallAt(c, 0x0011EB50, 0x0044E9BF);  // 0044E9BA call 0x0011EB50
    Push(c, 0x7F782Cu);  // 0044E9BF push 0x7F782C
    c.ecx = c.esp + 0x58u;  // 0044E9C4 lea ecx, [esp+0x58]
    W8(c.esp + 0x40u, uint8_t(0x1Bu));  // 0044E9C8 mov byte ptr [esp+0x40], 0x1B
    CallAt(c, 0x0011EB50, 0x0044E9D2);  // 0044E9CD call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0044E9D2 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0044E9D5 push 0x00
    c.eax = c.esp + 0x2Cu;  // 0044E9D7 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0044E9DB push eax
    c.ecx = c.esp + 0x24u;  // 0044E9DC lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0044E9E0 push ecx
    c.edx = c.esp + 0x58u;  // 0044E9E1 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0044E9E5 push edx
    c.eax = c.esp + 0x68u;  // 0044E9E6 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0044E9EA push eax
    c.ecx = c.esp + 0x68u;  // 0044E9EB lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0044E9EF push ecx
    W8(c.esp + 0x54u, uint8_t(0x1Cu));  // 0044E9F0 mov byte ptr [esp+0x54], 0x1C
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0044E9F5 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044E9FB movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0044EA01 movss [esp+0x48], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044EA07 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044EA0D movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044EA13 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222FCu), 0x0044EA1F);  // 0044EA19 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0044EA1F add esp, 0x18
    c.ecx = c.esp + 0x54u;  // 0044EA22 lea ecx, [esp+0x54]
    c.esi = c.eax;  // 0044EA26 mov esi, eax
    W8(c.esp + 0x3Cu, uint8_t(0x1Bu));  // 0044EA28 mov byte ptr [esp+0x3C], 0x1B
    CallAt(c, 0x0011D640, 0x0044EA32);  // 0044EA2D call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 0044EA32 lea ecx, [esp+0x58]
    W8(c.esp + 0x3Cu, uint8_t(0x1Au));  // 0044EA36 mov byte ptr [esp+0x3C], 0x1A
    CallAt(c, 0x0011D640, 0x0044EA40);  // 0044EA3B call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 0044EA40 lea ecx, [esp+0x4C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0044EA44 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0044EA4D);  // 0044EA48 call 0x0011D640
    Push(c, 0x7F6638u);  // 0044EA4D push 0x7F6638
    Push(c, c.ecx);  // 0044EA52 push ecx
    c.eax = c.esp;  // 0044EA53 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0044EA55 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 0044EA59 mov [eax], esi
    CallAt(c, 0x0018EC80, 0x0044EA60);  // 0044EA5B call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 0044EA60 add esp, 0x04
    c.ecx = c.eax;  // 0044EA63 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EA6A);  // 0044EA65 call 0x0011DD20
    Push(c, c.ecx);  // 0044EA6A push ecx
    c.eax = c.esp;  // 0044EA6B mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0044EA6D mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 0044EA71 mov [eax], esi
    CallAt(c, 0x0012DA10, 0x0044EA78);  // 0044EA73 call 0x0012DA10
    c.ecx = c.esp;  // 0044EA78 mov ecx, esp
    W32(c.esp + 0x58u, c.esp);  // 0044EA7A mov [esp+0x58], esp
    Push(c, 0x922E90u);  // 0044EA7E push 0x922E90
    W32(c.eax, 0x0u);  // 0044EA83 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D5E0, 0x0044EA8E);  // 0044EA89 call 0x0011D5E0
    Push(c, c.ecx);  // 0044EA8E push ecx
    c.eax = c.esp;  // 0044EA8F mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0044EA91 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 0044EA95 mov [eax], esi
    CallAt(c, 0x00166FF0, 0x0044EA9C);  // 0044EA97 call 0x00166FF0
    LoadSS(c, 0, R32(0x83EB24u));  // 0044EA9C movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x8u;  // 0044EAA4 add esp, 0x08
    c.edx = c.esp + 0x54u;  // 0044EAA7 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0044EAAB push edx
    Push(c, c.ecx);  // 0044EAAC push ecx
    c.eax = c.esp;  // 0044EAAD mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 0044EAAF mov [esp+0x60], esp
    Push(c, 0x420850u);  // 0044EAB3 push 0x420850
    Push(c, 0x0u);  // 0044EAB8 push 0x00
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0044EABA movss [esp+0x64], xmm0
    W32(c.eax, c.esi);  // 0044EAC0 mov [eax], esi
    Push(c, 0x0u);  // 0044EAC2 push 0x00
    Push(c, 0x0u);  // 0044EAC4 push 0x00
    Push(c, 0x0u);  // 0044EAC6 push 0x00
    CallAt(c, 0x0045A920, 0x0044EACD);  // 0044EAC8 call 0x0045A920
    Push(c, 0x7F5148u);  // 0044EACD push 0x7F5148
    c.eax = c.esp + 0x74u;  // 0044EAD2 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0044EAD6 push eax
loc_0044EAD7:
    CallAt(c, 0x0011D890, 0x0044EADC);  // 0044EAD7 call 0x0011D890
    c.eax = R32(c.eax);  // 0044EADC mov eax, [eax]
    Push(c, c.eax);  // 0044EADE push eax
    Push(c, 0x6730AE8u);  // 0044EADF push 0x6730AE8
    Push(c, c.esi);  // 0044EAE4 push esi
    CallAt(c, R32(0x9221BCu), 0x0044EAEB);  // 0044EAE5 call [0x009221BC]
    c.esp = c.esp + 0x30u;  // 0044EAEB add esp, 0x30
loc_0044EAEE:
    c.eax = 0u;  // 0044EAEE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < 0) ? 1u : 0u);  // 0044EAF2 setl al
    if (c.eax == 0) goto loc_0044EB44;  // 0044EAF7 jz 0x0044EB44
    Push(c, 0x3E8u);  // 0044EAF9 push 0x3E8
    Push(c, c.esi);  // 0044EAFE push esi
    CallAt(c, R32(0x922B94u), 0x0044EB05);  // 0044EAFF call [0x00922B94]
    Push(c, 0x10u);  // 0044EB05 push 0x10
    CallAt(c, R32(0x922928u), 0x0044EB0D);  // 0044EB07 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0044EB0D add esp, 0x0C
    if (c.eax != 0) {  // 0044EB12 jz 0x0044EB2D
        W32(c.eax, 0x7F4A1Cu);  // 0044EB14 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4263F0u);  // 0044EB1A mov dword ptr [eax+0x04], 0x4263F0
        W32(c.eax + 0x8u, c.esi);  // 0044EB21 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x186A0u);  // 0044EB24 mov dword ptr [eax+0x0C], 0x186A0
        goto loc_0044EB2F;  // 0044EB2B jmp 0x0044EB2F
    }
    c.eax = 0u;  // 0044EB2D xor eax, eax
loc_0044EB2F:
    Push(c, 0x0u);  // 0044EB2F push 0x00
    Push(c, c.eax);  // 0044EB31 push eax
    Push(c, c.esi);  // 0044EB32 push esi
    Push(c, 0x0u);  // 0044EB33 push 0x00
    Push(c, 0x0u);  // 0044EB35 push 0x00
    Push(c, 0x0u);  // 0044EB37 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044EB3F);  // 0044EB39 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0044EB3F add esp, 0x18
    goto loc_0044EB4F;  // 0044EB42 jmp 0x0044EB4F
loc_0044EB44:
    Push(c, c.ebp);  // 0044EB44 push ebp
    Push(c, c.esi);  // 0044EB45 push esi
    CallAt(c, R32(0x922B94u), 0x0044EB4C);  // 0044EB46 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0044EB4C add esp, 0x08
loc_0044EB4F:
    Push(c, c.esi);  // 0044EB4F push esi
    CallAt(c, 0x0011DB20, 0x0044EB55);  // 0044EB50 call 0x0011DB20
    c.edi = c.eax;  // 0044EB55 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0044EB57 add esp, 0x04
    if (c.edi == 0) {  // 0044EB5C jnz 0x0044EB63
        c.edi = 0x922E94u;  // 0044EB5E mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0044EB63 push 0xFD2768EA
    c.ecx = c.edi;  // 0044EB68 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0044EB6F);  // 0044EB6A call 0x0011DB70
    if (c.eax == 0) {  // 0044EB71 jnz 0x0044EB81
        Push(c, 0xFFFFFFFFu);  // 0044EB73 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0044EB75 push 0xFD2768EA
        c.ecx = c.edi;  // 0044EB7A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0044EB81);  // 0044EB7C call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 0044EB81 mov ecx, [esp+0x10]
    c.edx = c.esp + 0x10u;  // 0044EB85 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044EB89 push edx
    Push(c, c.esi);  // 0044EB8A push esi
    W32(c.eax, c.ecx);  // 0044EB8B mov [eax], ecx
    CallAt(c, R32(0x92287Cu), 0x0044EB93);  // 0044EB8D call [0x0092287C]
    Push(c, c.esi);  // 0044EB93 push esi
    CallAt(c, R32(0x922880u), 0x0044EB9A);  // 0044EB94 call [0x00922880]
    c.eax = R32(c.esp + 0x68u);  // 0044EB9A mov eax, [esp+0x68]
    c.esp = c.esp + 0xCu;  // 0044EB9E add esp, 0x0C
    if (c.eax == 0) goto loc_0044EC1A;  // 0044EBA3 jz 0x0044EC1A
    c.eax = R32(c.esp + 0x10u);  // 0044EBA5 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0044EBA9 push eax
    c.ecx = c.esp + 0x58u;  // 0044EBAA lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0044EBAE push ecx
    CallAt(c, 0x00198BF0, 0x0044EBB4);  // 0044EBAF call 0x00198BF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0044EBB4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0044EBB6 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0044EBBB jz 0x0044EBD3
        c.edx = R32(c.esp + 0x10u);  // 0044EBBD mov edx, [esp+0x10]
        Push(c, c.edx);  // 0044EBC1 push edx
        c.eax = c.esp + 0x58u;  // 0044EBC2 lea eax, [esp+0x58]
        Push(c, c.eax);  // 0044EBC6 push eax
        CallAt(c, 0x0018B540, 0x0044EBCC);  // 0044EBC7 call 0x0018B540
        c.ecx = R32(c.eax);  // 0044EBCC mov ecx, [eax]
        c.esp = c.esp + 0x8u;  // 0044EBCE add esp, 0x08
        goto loc_0044EBEE;  // 0044EBD1 jmp 0x0044EBEE
    }
    c.ecx = R32(c.esp + 0x60u);  // 0044EBD3 mov ecx, [esp+0x60]
    W32(c.esp + 0x54u, c.ecx);  // 0044EBD7 mov [esp+0x54], ecx
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0044EBDB movss xmm0, dword ptr [esp+0x54]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0044EBE8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0044EBF2;  // 0044EBEC jnp 0x0044EBF2
loc_0044EBEE:
    W32(c.esp + 0x14u, c.ecx);  // 0044EBEE mov [esp+0x14], ecx
loc_0044EBF2:
    c.edx = c.esp + 0x14u;  // 0044EBF2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044EBF6 push edx
    c.eax = c.esp + 0x60u;  // 0044EBF7 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0044EBFB push eax
    Push(c, c.ecx);  // 0044EBFC push ecx
    c.eax = c.esp;  // 0044EBFD mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 0044EBFF mov [esp+0x60], esp
    Push(c, 0x4207B0u);  // 0044EC03 push 0x4207B0
    Push(c, 0x0u);  // 0044EC08 push 0x00
    Push(c, 0x0u);  // 0044EC0A push 0x00
    Push(c, 0x0u);  // 0044EC0C push 0x00
    Push(c, 0x0u);  // 0044EC0E push 0x00
    W32(c.eax, c.esi);  // 0044EC10 mov [eax], esi
    CallAt(c, 0x0045AC20, 0x0044EC17);  // 0044EC12 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0044EC17 add esp, 0x20
loc_0044EC1A:
    Push(c, 0x10u);  // 0044EC1A push 0x10
    CallAt(c, R32(0x922928u), 0x0044EC22);  // 0044EC1C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044EC22 add esp, 0x04
    if (c.eax != 0) {  // 0044EC27 jz 0x0044EC49
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x64u)));  // 0044EC29 mov cl, byte ptr [esp+0x64]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x68u)));  // 0044EC2D mov dl, byte ptr [esp+0x68]
        W32(c.eax, 0x7F4A7Cu);  // 0044EC31 mov dword ptr [eax], 0x7F4A7C
        W32(c.eax + 0x4u, 0x44B2C0u);  // 0044EC37 mov dword ptr [eax+0x04], 0x44B2C0
        W32(c.eax + 0x8u, c.esi);  // 0044EC3E mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0044EC41 mov byte ptr [eax+0x0C], cl
        W8(c.eax + 0xDu, uint8_t((c.edx & 0xFF)));  // 0044EC44 mov byte ptr [eax+0x0D], dl
        goto loc_0044EC4B;  // 0044EC47 jmp 0x0044EC4B
    }
    c.eax = 0u;  // 0044EC49 xor eax, eax
loc_0044EC4B:
    Push(c, 0x0u);  // 0044EC4B push 0x00
    Push(c, c.eax);  // 0044EC4D push eax
    Push(c, c.esi);  // 0044EC4E push esi
    Push(c, 0x0u);  // 0044EC4F push 0x00
    Push(c, 0x0u);  // 0044EC51 push 0x00
    Push(c, 0x0u);  // 0044EC53 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044EC5B);  // 0044EC55 call [0x0092216C]
    c.edi = R32(c.esp + 0x5Cu);  // 0044EC5B mov edi, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 0044EC5F add esp, 0x18
    c.ecx = c.esp + 0x50u;  // 0044EC62 lea ecx, [esp+0x50]
    W32(c.edi, c.esi);  // 0044EC66 mov [edi], esi
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0044EC68 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0044EC72);  // 0044EC6D call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 0044EC72 lea ecx, [esp+0x5C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0044EC76 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0044EC83);  // 0044EC7E call 0x0011D640
    c.eax = c.edi;  // 0044EC83 mov eax, edi
    c.ecx = R32(c.esp + 0x34u);  // 0044EC85 mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 0044EC89 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0044EC90 pop edi
    c.esi = Pop(c);  // 0044EC91 pop esi
    c.ebp = Pop(c);  // 0044EC92 pop ebp
    c.ebx = Pop(c);  // 0044EC93 pop ebx
    c.esp = c.esp + 0x30u;  // 0044EC94 add esp, 0x30
    return Ret(c);  // 0044EC97 ret
loc_0044EC98:
    c.esi = R32(c.esp + 0x44u);  // 0044EC98 mov esi, [esp+0x44]
    c.ecx = c.esp + 0x50u;  // 0044EC9C lea ecx, [esp+0x50]
    W32(c.esi, 0x0u);  // 0044ECA0 mov dword ptr [esi], 0x00
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0044ECA6 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0044ECB0);  // 0044ECAB call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 0044ECB0 lea ecx, [esp+0x5C]
    W32(c.esp + 0x3Cu, c.edi);  // 0044ECB4 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0044ECBD);  // 0044ECB8 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0044ECBD mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0044ECC1 pop edi
    c.eax = c.esi;  // 0044ECC2 mov eax, esi
    c.esi = Pop(c);  // 0044ECC4 pop esi
    c.ebp = Pop(c);  // 0044ECC5 pop ebp
    W32(c.fs_base, c.ecx);  // 0044ECC6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044ECCD pop ebx
    c.esp = c.esp + 0x30u;  // 0044ECCE add esp, 0x30
    return Ret(c);  // 0044ECD1 ret
}

// BroLvl_prologue_DynArray_Reserve12_PROLOGUE_CallThread_ent_arrvec_hash_hash_PROLOGUE_artillery_water (00454E4F): calls DynArray_Reserve12_PROLOGUE (6 times), Scr_CallThread_ent_arrvec_hash_hash_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_water"), DynArray_Reserve12_PROLOGUE (6 times), Scr_CallThread_ent_arrvec_hash_hash_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_f_PROLOGUE ("event2_axis_group2"), Scr_StartThread_ent_str_f_PROLOGUE ("event2_axis_group3"), the script interface's GScr_GetEntArray ("event2_sherman1"), Scr_WaitTill, BroLvl_prologue_FriendlyChainThink, Scr_StartThread_ent_str_f_PROLOGUE ("event2_axis_group2b"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_f_PROLOGUE ("Pro_E02L02_KEL_OnTheBridg"), Scr_StartThread_ent_str_f_PROLOGUE ("PRO_E02L03_BLO_NowsYourCh"), the script interface's GScr_GetEntArray ("event2_cleanup1"), Scr_WaitTill, BroLvl_prologue_FriendlyChainThink, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); threads of BroLvl_prologue_Event2Sherman; in an SEH frame, its script strings released
void BroLvl_prologue_DynArray_Reserve12_PROLOGUE_CallThread_ent_arrvec_hash_hash_PROLOGUE_artillery_water(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    W32(c.eax + 0x10u, c.ecx);  // 00454E4F mov [eax+0x10], ecx
    ua = R32(c.esp + 0x34u); ub = 0x2u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00454E57 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F8978u));  // 00454E5D movss xmm0, dword ptr [0x007F8978]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00454E65 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F8974u));  // 00454E6B movss xmm0, dword ptr [0x007F8974]
    W32(c.eax + 0x14u, c.edx);  // 00454E73 mov [eax+0x14], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00454E76 movss [esp+0x40], xmm0
    if (ua <= ub) {  // 00454E7C jnbe 0x00454E8F
        Push(c, 0x6u);  // 00454E7E push 0x06
        Push(c, 0x3u);  // 00454E80 push 0x03
        c.ecx = c.esp + 0x34u;  // 00454E82 lea ecx, [esp+0x34]
        CallAt(c, 0x0045CDE0, 0x00454E8B);  // 00454E86 call 0x0045CDE0
        c.eax = R32(c.esp + 0x2Cu);  // 00454E8B mov eax, [esp+0x2C]
    }
    c.ecx = R32(c.esp + 0x38u);  // 00454E8F mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00454E93 mov edx, [esp+0x3C]
    LoadSS(c, 0, R32(0x7F7B68u));  // 00454E97 movss xmm0, dword ptr [0x007F7B68]
    W32(c.eax + 0x18u, c.ecx);  // 00454E9F mov [eax+0x18], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00454EA2 mov ecx, [esp+0x40]
    W32(c.eax + 0x1Cu, c.edx);  // 00454EA6 mov [eax+0x1C], edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00454EA9 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F8970u));  // 00454EAF movss xmm0, dword ptr [0x007F8970]
    W32(c.eax + 0x20u, c.ecx);  // 00454EB7 mov [eax+0x20], ecx
    ua = R32(c.esp + 0x34u); ub = 0x3u;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00454EBF movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EED4u));  // 00454EC5 movss xmm0, dword ptr [0x0083EED4]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00454ECD movss [esp+0x40], xmm0
    if (ua <= ub) {  // 00454ED3 jnbe 0x00454EE6
        Push(c, 0x7u);  // 00454ED5 push 0x07
        Push(c, 0x4u);  // 00454ED7 push 0x04
        c.ecx = c.esp + 0x34u;  // 00454ED9 lea ecx, [esp+0x34]
        CallAt(c, 0x0045CDE0, 0x00454EE2);  // 00454EDD call 0x0045CDE0
        c.eax = R32(c.esp + 0x2Cu);  // 00454EE2 mov eax, [esp+0x2C]
    }
    c.edx = R32(c.esp + 0x38u);  // 00454EE6 mov edx, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00454EEA mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x7F896Cu));  // 00454EEE movss xmm0, dword ptr [0x007F896C]
    W32(c.eax + 0x24u, c.edx);  // 00454EF6 mov [eax+0x24], edx
    c.edx = R32(c.esp + 0x40u);  // 00454EF9 mov edx, [esp+0x40]
    W32(c.eax + 0x28u, c.ecx);  // 00454EFD mov [eax+0x28], ecx
    ua = R32(c.esp + 0x34u); ub = 0x4u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00454F05 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F8968u));  // 00454F0B movss xmm0, dword ptr [0x007F8968]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00454F13 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EF08u));  // 00454F19 movss xmm0, dword ptr [0x0083EF08]
    W32(c.eax + 0x2Cu, c.edx);  // 00454F21 mov [eax+0x2C], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00454F24 movss [esp+0x40], xmm0
    if (ua <= ub) {  // 00454F2A jnbe 0x00454F3D
        Push(c, 0x8u);  // 00454F2C push 0x08
        Push(c, 0x5u);  // 00454F2E push 0x05
        c.ecx = c.esp + 0x34u;  // 00454F30 lea ecx, [esp+0x34]
        CallAt(c, 0x0045CDE0, 0x00454F39);  // 00454F34 call 0x0045CDE0
        c.eax = R32(c.esp + 0x2Cu);  // 00454F39 mov eax, [esp+0x2C]
    }
    c.ecx = R32(c.esp + 0x38u);  // 00454F3D mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00454F41 mov edx, [esp+0x3C]
    LoadSS(c, 0, R32(0x7F8964u));  // 00454F45 movss xmm0, dword ptr [0x007F8964]
    W32(c.eax + 0x30u, c.ecx);  // 00454F4D mov [eax+0x30], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00454F50 mov ecx, [esp+0x40]
    W32(c.eax + 0x34u, c.edx);  // 00454F54 mov [eax+0x34], edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00454F57 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F4D88u));  // 00454F5D movss xmm0, dword ptr [0x007F4D88]
    W32(c.eax + 0x38u, c.ecx);  // 00454F65 mov [eax+0x38], ecx
    ua = R32(c.esp + 0x34u); ub = 0x5u;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00454F6D movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F8960u));  // 00454F73 movss xmm0, dword ptr [0x007F8960]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00454F7B movss [esp+0x40], xmm0
    c.ebx = 0x9u;  // 00454F81 mov ebx, 0x09
    if (ua <= ub) {  // 00454F86 jnbe 0x00454F98
        Push(c, c.ebx);  // 00454F88 push ebx
        Push(c, 0x6u);  // 00454F89 push 0x06
        c.ecx = c.esp + 0x34u;  // 00454F8B lea ecx, [esp+0x34]
        CallAt(c, 0x0045CDE0, 0x00454F94);  // 00454F8F call 0x0045CDE0
        c.eax = R32(c.esp + 0x2Cu);  // 00454F94 mov eax, [esp+0x2C]
    }
    c.edx = R32(c.esp + 0x38u);  // 00454F98 mov edx, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00454F9C mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x7F895Cu));  // 00454FA0 movss xmm0, dword ptr [0x007F895C]
    W32(c.eax + 0x3Cu, c.edx);  // 00454FA8 mov [eax+0x3C], edx
    c.edx = R32(c.esp + 0x40u);  // 00454FAB mov edx, [esp+0x40]
    W32(c.eax + 0x40u, c.ecx);  // 00454FAF mov [eax+0x40], ecx
    ua = R32(c.esp + 0x34u); ub = 0x6u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00454FB7 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F8958u));  // 00454FBD movss xmm0, dword ptr [0x007F8958]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00454FC5 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F7E28u));  // 00454FCB movss xmm0, dword ptr [0x007F7E28]
    W32(c.eax + 0x44u, c.edx);  // 00454FD3 mov [eax+0x44], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00454FD6 movss [esp+0x40], xmm0
    if (ua <= ub) {  // 00454FDC jnbe 0x00454FEE
        Push(c, c.ebp);  // 00454FDE push ebp
        Push(c, 0x7u);  // 00454FDF push 0x07
        c.ecx = c.esp + 0x34u;  // 00454FE1 lea ecx, [esp+0x34]
        CallAt(c, 0x0045CDE0, 0x00454FEA);  // 00454FE5 call 0x0045CDE0
        c.eax = R32(c.esp + 0x2Cu);  // 00454FEA mov eax, [esp+0x2C]
    }
    c.ecx = R32(c.esp + 0x38u);  // 00454FEE mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00454FF2 mov edx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83F238u));  // 00454FF6 movss xmm0, dword ptr [0x0083F238]
    W32(c.eax + 0x48u, c.ecx);  // 00454FFE mov [eax+0x48], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00455001 mov ecx, [esp+0x40]
    W32(c.eax + 0x4Cu, c.edx);  // 00455005 mov [eax+0x4C], edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00455008 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F8954u));  // 0045500E movss xmm0, dword ptr [0x007F8954]
    W32(c.eax + 0x50u, c.ecx);  // 00455016 mov [eax+0x50], ecx
    ua = R32(c.esp + 0x34u); ub = 0x7u;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0045501E movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F8950u));  // 00455024 movss xmm0, dword ptr [0x007F8950]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0045502C movss [esp+0x40], xmm0
    if (ua <= ub) {  // 00455032 jnbe 0x00455045
        Push(c, 0xBu);  // 00455034 push 0x0B
        Push(c, 0x8u);  // 00455036 push 0x08
        c.ecx = c.esp + 0x34u;  // 00455038 lea ecx, [esp+0x34]
        CallAt(c, 0x0045CDE0, 0x00455041);  // 0045503C call 0x0045CDE0
        c.eax = R32(c.esp + 0x2Cu);  // 00455041 mov eax, [esp+0x2C]
    }
    c.edx = R32(c.esp + 0x38u);  // 00455045 mov edx, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00455049 mov ecx, [esp+0x3C]
    c.eax = c.eax + 0x54u;  // 0045504D add eax, 0x54
    W32(c.eax, c.edx);  // 00455050 mov [eax], edx
    c.edx = R32(c.esp + 0x40u);  // 00455052 mov edx, [esp+0x40]
    W32(c.eax + 0x4u, c.ecx);  // 00455056 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 00455059 mov [eax+0x08], edx
    c.eax = R32(0x921CBCu);  // 0045505C mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00455063 jz 0x0045506A
        c.ecx = c.eax + 0x4u;  // 00455065 lea ecx, [eax+0x04]
        goto loc_0045506C;  // 00455068 jmp 0x0045506C
    }
    c.ecx = 0u;  // 0045506A xor ecx, ecx
loc_0045506C:
    c.eax = c.esp + 0x18u;  // 0045506C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00455070 push eax
    c.edx = c.esp + 0x18u;  // 00455071 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00455075 push edx
    c.eax = c.esp + 0x34u;  // 00455076 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0045507A push eax
    Push(c, c.ecx);  // 0045507B push ecx
    c.ecx = R32(c.ecx);  // 0045507C mov ecx, [ecx]
    c.eax = c.esp;  // 0045507E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00455080 mov [esp+0x30], esp
    Push(c, 0x447F30u);  // 00455084 push 0x447F30
    Push(c, 0x0u);  // 00455089 push 0x00
    Push(c, 0x0u);  // 0045508B push 0x00
    Push(c, 0x0u);  // 0045508D push 0x00
    Push(c, 0x0u);  // 0045508F push 0x00
    W32(c.esp + 0x3Cu, 0xED13F6F0u);  // 00455091 mov dword ptr [esp+0x3C], 0xED13F6F0
    W32(c.esp + 0x38u, c.edi);  // 00455099 mov [esp+0x38], edi
    W32(c.eax, c.ecx);  // 0045509D mov [eax], ecx
    CallAt(c, 0x0045DF80, 0x004550A4);  // 0045509F call 0x0045DF80
    c.esi = R32(0x921CBCu);  // 004550A4 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 004550AA add esp, 0x24
    c.edx = c.esp + 0x18u;  // 004550AD lea edx, [esp+0x18]
    Push(c, c.edx);  // 004550B1 push edx
    c.eax = c.esp + 0x18u;  // 004550B2 lea eax, [esp+0x18]
    c.esi = c.esi + 0x2E8u;  // 004550B6 add esi, 0x2E8
    c.edi = 0x8C7CA2FFu;  // 004550BC mov edi, 0x8C7CA2FF
    Push(c, c.eax);  // 004550C1 push eax
    c.ecx = c.esi;  // 004550C2 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 004550C4 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x004550CD);  // 004550C8 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004550CD mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004550D0 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004550D6 jnz 0x004550F9
        c.ecx = R32(0x922EC0u);  // 004550D8 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 004550DE lea edx, [esp+0x20]
        Push(c, c.edx);  // 004550E2 push edx
        c.eax = c.esp + 0x1Cu;  // 004550E3 lea eax, [esp+0x1C]
        W32(c.esp + 0x28u, c.ecx);  // 004550E7 mov [esp+0x28], ecx
        Push(c, c.eax);  // 004550EB push eax
        c.ecx = c.esi;  // 004550EC mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 004550EE mov [esp+0x28], edi
        CallAt(c, 0x004608A0, 0x004550F7);  // 004550F2 call 0x004608A0
        c.eax = R32(c.eax);  // 004550F7 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 004550F9 mov [eax+0x0C], ebp
    c.esi = R32(0x921CBCu);  // 004550FC mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x18u;  // 00455102 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00455106 push ecx
    c.edx = c.esp + 0x18u;  // 00455107 lea edx, [esp+0x18]
    c.esi = c.esi + 0x208u;  // 0045510B add esi, 0x208
    Push(c, c.edx);  // 00455111 push edx
    c.ecx = c.esi;  // 00455112 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 00455114 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0045511D);  // 00455118 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0045511D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00455120 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00455126 jnz 0x00455148
        c.eax = R32(0x922EC0u);  // 00455128 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x20u;  // 0045512D lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00455131 push ecx
        c.edx = c.esp + 0x1Cu;  // 00455132 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00455136 push edx
        c.ecx = c.esi;  // 00455137 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 00455139 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.eax);  // 0045513D mov [esp+0x2C], eax
        CallAt(c, 0x004608A0, 0x00455146);  // 00455141 call 0x004608A0
        c.eax = R32(c.eax);  // 00455146 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0xFu);  // 00455148 mov dword ptr [eax+0x0C], 0x0F
    c.ecx = R32(0x921CBCu);  // 0045514F mov ecx, [0x00921CBC]
    Push(c, 0x7F7ABCu);  // 00455155 push 0x7F7ABC
    c.eax = c.esp + 0x1Cu;  // 0045515A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045515E push eax
    c.ecx = c.ecx + 0x488u;  // 0045515F add ecx, 0x488
    W32(c.esp + 0x20u, c.edi);  // 00455165 mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x0045516E);  // 00455169 call 0x00461120
    c.ecx = c.eax;  // 0045516E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00455175);  // 00455170 call 0x0011DD20
    c.esi = 0u;  // 00455175 xor esi, esi
    W32(c.esp + 0x38u, c.esi);  // 00455177 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 0045517B mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 0045517F mov [esp+0x40], esi
    LoadSS(c, 0, R32(0x7F894Cu));  // 00455183 movss xmm0, dword ptr [0x007F894C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0045518B movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7F8984u));  // 00455191 movss xmm0, dword ptr [0x007F8984]
    Push(c, 0x4u);  // 00455199 push 0x04
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0045519B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F8948u));  // 004551A1 movss xmm0, dword ptr [0x007F8948]
    Push(c, 0x1u);  // 004551A9 push 0x01
    c.ecx = c.esp + 0x40u;  // 004551AB lea ecx, [esp+0x40]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 004551AF mov byte ptr [esp+0x54], bl
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004551B3 movss [esp+0x30], xmm0
    CallAt(c, 0x0045CDE0, 0x004551BE);  // 004551B9 call 0x0045CDE0
    c.ebp = R32(c.esp + 0x38u);  // 004551BE mov ebp, [esp+0x38]
    c.edx = R32(c.esp + 0x20u);  // 004551C2 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 004551C6 mov eax, [esp+0x24]
    LoadSS(c, 0, R32(0x7E5C14u));  // 004551CA movss xmm0, dword ptr [0x007E5C14]
    c.ecx = c.ebp;  // 004551D2 mov ecx, ebp
    W32(c.ecx, c.edx);  // 004551D4 mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 004551D6 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 004551DA mov [ecx+0x04], eax
    ua = R32(c.esp + 0x40u); ub = 0x1u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004551E2 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EBE8u));  // 004551E8 movss xmm0, dword ptr [0x0083EBE8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004551F0 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F8948u));  // 004551F6 movss xmm0, dword ptr [0x007F8948]
    W32(c.ecx + 0x8u, c.edx);  // 004551FE mov [ecx+0x08], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00455201 movss [esp+0x28], xmm0
    if (ua <= ub) {  // 00455207 jnbe 0x0045521A
        Push(c, 0x5u);  // 00455209 push 0x05
        Push(c, 0x2u);  // 0045520B push 0x02
        c.ecx = c.esp + 0x40u;  // 0045520D lea ecx, [esp+0x40]
        CallAt(c, 0x0045CDE0, 0x00455216);  // 00455211 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x38u);  // 00455216 mov ebp, [esp+0x38]
    }
    c.eax = R32(c.esp + 0x20u);  // 0045521A mov eax, [esp+0x20]
    LoadSS(c, 0, R32(0x7F7D14u));  // 0045521E movss xmm0, dword ptr [0x007F7D14]
    c.ecx = R32(c.esp + 0x24u);  // 00455226 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0045522A mov edx, [esp+0x28]
    W32(c.ebp + 0xCu, c.eax);  // 0045522E mov [ebp+0x0C], eax
    ua = R32(c.esp + 0x40u); ub = 0x2u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00455236 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83F1F4u));  // 0045523C movss xmm0, dword ptr [0x0083F1F4]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00455244 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F8948u));  // 0045524A movss xmm0, dword ptr [0x007F8948]
    W32(c.ebp + 0x10u, c.ecx);  // 00455252 mov [ebp+0x10], ecx
    W32(c.ebp + 0x14u, c.edx);  // 00455255 mov [ebp+0x14], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00455258 movss [esp+0x28], xmm0
    if (ua <= ub) {  // 0045525E jnbe 0x00455271
        Push(c, 0x6u);  // 00455260 push 0x06
        Push(c, 0x3u);  // 00455262 push 0x03
        c.ecx = c.esp + 0x40u;  // 00455264 lea ecx, [esp+0x40]
        CallAt(c, 0x0045CDE0, 0x0045526D);  // 00455268 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x38u);  // 0045526D mov ebp, [esp+0x38]
    }
    c.eax = R32(c.esp + 0x20u);  // 00455271 mov eax, [esp+0x20]
    LoadSS(c, 0, R32(0x7F8944u));  // 00455275 movss xmm0, dword ptr [0x007F8944]
    c.ecx = R32(c.esp + 0x24u);  // 0045527D mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00455281 mov edx, [esp+0x28]
    W32(c.ebp + 0x18u, c.eax);  // 00455285 mov [ebp+0x18], eax
    ua = R32(c.esp + 0x40u); ub = 0x3u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0045528D movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83F1F4u));  // 00455293 movss xmm0, dword ptr [0x0083F1F4]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0045529B movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F8948u));  // 004552A1 movss xmm0, dword ptr [0x007F8948]
    W32(c.ebp + 0x1Cu, c.ecx);  // 004552A9 mov [ebp+0x1C], ecx
    W32(c.ebp + 0x20u, c.edx);  // 004552AC mov [ebp+0x20], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004552AF movss [esp+0x28], xmm0
    if (ua <= ub) {  // 004552B5 jnbe 0x004552C8
        Push(c, 0x7u);  // 004552B7 push 0x07
        Push(c, 0x4u);  // 004552B9 push 0x04
        c.ecx = c.esp + 0x40u;  // 004552BB lea ecx, [esp+0x40]
        CallAt(c, 0x0045CDE0, 0x004552C4);  // 004552BF call 0x0045CDE0
        c.ebp = R32(c.esp + 0x38u);  // 004552C4 mov ebp, [esp+0x38]
    }
    c.eax = R32(c.esp + 0x20u);  // 004552C8 mov eax, [esp+0x20]
    LoadSS(c, 0, R32(0x7F65B4u));  // 004552CC movss xmm0, dword ptr [0x007F65B4]
    c.ecx = R32(c.esp + 0x24u);  // 004552D4 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 004552D8 mov edx, [esp+0x28]
    W32(c.ebp + 0x24u, c.eax);  // 004552DC mov [ebp+0x24], eax
    ua = R32(c.esp + 0x40u); ub = 0x4u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004552E4 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EE48u));  // 004552EA movss xmm0, dword ptr [0x0083EE48]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004552F2 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F8948u));  // 004552F8 movss xmm0, dword ptr [0x007F8948]
    W32(c.ebp + 0x28u, c.ecx);  // 00455300 mov [ebp+0x28], ecx
    W32(c.ebp + 0x2Cu, c.edx);  // 00455303 mov [ebp+0x2C], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00455306 movss [esp+0x28], xmm0
    if (ua <= ub) {  // 0045530C jnbe 0x0045531F
        Push(c, 0x8u);  // 0045530E push 0x08
        Push(c, 0x5u);  // 00455310 push 0x05
        c.ecx = c.esp + 0x40u;  // 00455312 lea ecx, [esp+0x40]
        CallAt(c, 0x0045CDE0, 0x0045531B);  // 00455316 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x38u);  // 0045531B mov ebp, [esp+0x38]
    }
    c.eax = R32(c.esp + 0x20u);  // 0045531F mov eax, [esp+0x20]
    LoadSS(c, 0, R32(0x7F8940u));  // 00455323 movss xmm0, dword ptr [0x007F8940]
    c.ecx = R32(c.esp + 0x24u);  // 0045532B mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0045532F mov edx, [esp+0x28]
    W32(c.ebp + 0x30u, c.eax);  // 00455333 mov [ebp+0x30], eax
    ua = R32(c.esp + 0x40u); ub = 0x5u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0045533B movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00455341 movss xmm0, dword ptr [0x007E5BF0]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00455349 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F8948u));  // 0045534F movss xmm0, dword ptr [0x007F8948]
    W32(c.ebp + 0x34u, c.ecx);  // 00455357 mov [ebp+0x34], ecx
    W32(c.ebp + 0x38u, c.edx);  // 0045535A mov [ebp+0x38], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0045535D movss [esp+0x28], xmm0
    if (ua <= ub) {  // 00455363 jnbe 0x00455375
        Push(c, c.ebx);  // 00455365 push ebx
        Push(c, 0x6u);  // 00455366 push 0x06
        c.ecx = c.esp + 0x40u;  // 00455368 lea ecx, [esp+0x40]
        CallAt(c, 0x0045CDE0, 0x00455371);  // 0045536C call 0x0045CDE0
        c.ebp = R32(c.esp + 0x38u);  // 00455371 mov ebp, [esp+0x38]
    }
    c.eax = R32(c.esp + 0x20u);  // 00455375 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 00455379 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0045537D mov edx, [esp+0x28]
    W32(c.ebp + 0x3Cu, c.eax);  // 00455381 mov [ebp+0x3C], eax
    W32(c.ebp + 0x40u, c.ecx);  // 00455384 mov [ebp+0x40], ecx
    W32(c.ebp + 0x44u, c.edx);  // 00455387 mov [ebp+0x44], edx
    c.eax = R32(0x921CBCu);  // 0045538A mov eax, [0x00921CBC]
    if (c.eax != c.esi) {  // 00455391 jz 0x00455398
        c.ecx = c.eax + 0x4u;  // 00455393 lea ecx, [eax+0x04]
        goto loc_0045539A;  // 00455396 jmp 0x0045539A
    }
    c.ecx = 0u;  // 00455398 xor ecx, ecx
loc_0045539A:
    c.eax = c.esp + 0x18u;  // 0045539A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0045539E push eax
    c.edx = c.esp + 0x18u;  // 0045539F lea edx, [esp+0x18]
    Push(c, c.edx);  // 004553A3 push edx
    c.eax = c.esp + 0x40u;  // 004553A4 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004553A8 push eax
    Push(c, c.ecx);  // 004553A9 push ecx
    c.ecx = R32(c.ecx);  // 004553AA mov ecx, [ecx]
    c.eax = c.esp;  // 004553AC mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004553AE mov [esp+0x30], esp
    Push(c, 0x447F30u);  // 004553B2 push 0x447F30
    Push(c, c.esi);  // 004553B7 push esi
    Push(c, c.esi);  // 004553B8 push esi
    Push(c, c.esi);  // 004553B9 push esi
    Push(c, c.esi);  // 004553BA push esi
    W32(c.esp + 0x3Cu, 0xED13F6F0u);  // 004553BB mov dword ptr [esp+0x3C], 0xED13F6F0
    W32(c.esp + 0x38u, c.edi);  // 004553C3 mov [esp+0x38], edi
    W32(c.eax, c.ecx);  // 004553C7 mov [eax], ecx
    CallAt(c, 0x0045DF80, 0x004553CE);  // 004553C9 call 0x0045DF80
    c.eax = R32(0x921CBCu);  // 004553CE mov eax, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 004553D3 add esp, 0x24
    if (c.eax != c.esi) {  // 004553D8 jz 0x004553DF
        c.eax = c.eax + 0x4u;  // 004553DA add eax, 0x04
        goto loc_004553E1;  // 004553DD jmp 0x004553E1
    }
    c.eax = 0u;  // 004553DF xor eax, eax
loc_004553E1:
    c.esi = R32(c.eax);  // 004553E1 mov esi, [eax]
    Push(c, 0xCu);  // 004553E3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004553EB);  // 004553E5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004553EB add esp, 0x04
    if (c.eax != 0) {  // 004553F0 jz 0x00455404
        W32(c.eax, 0x7F5BA0u);  // 004553F2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4523A0u);  // 004553F8 mov dword ptr [eax+0x04], 0x4523A0
        W32(c.eax + 0x8u, c.esi);  // 004553FF mov [eax+0x08], esi
        goto loc_00455406;  // 00455402 jmp 0x00455406
    }
    c.eax = 0u;  // 00455404 xor eax, eax
loc_00455406:
    Push(c, 0x0u);  // 00455406 push 0x00
    Push(c, c.eax);  // 00455408 push eax
    Push(c, c.esi);  // 00455409 push esi
    Push(c, 0x0u);  // 0045540A push 0x00
    Push(c, 0x0u);  // 0045540C push 0x00
    Push(c, 0x0u);  // 0045540E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00455416);  // 00455410 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00455416 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0045541B add esp, 0x18
    if (c.eax != 0) {  // 00455420 jz 0x00455427
        c.esi = c.eax + 0x4u;  // 00455422 lea esi, [eax+0x04]
        goto loc_00455429;  // 00455425 jmp 0x00455429
    }
    c.esi = 0u;  // 00455427 xor esi, esi
loc_00455429:
    Push(c, 0x7F892Cu);  // 00455429 push 0x7F892C
    c.ecx = c.esp + 0x18u;  // 0045542E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00455437);  // 00455432 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 00455437 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x18u;  // 0045543F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00455443 push edx
    Push(c, c.eax);  // 00455444 push eax
    Push(c, c.ecx);  // 00455445 push ecx
    c.ecx = R32(c.esi);  // 00455446 mov ecx, [esi]
    c.eax = c.esp;  // 00455448 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0045544A mov [esp+0x2C], esp
    Push(c, 0x42AD50u);  // 0045544E push 0x42AD50
    Push(c, 0x0u);  // 00455453 push 0x00
    Push(c, 0x0u);  // 00455455 push 0x00
    Push(c, 0x0u);  // 00455457 push 0x00
    Push(c, 0x0u);  // 00455459 push 0x00
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 0045545B mov byte ptr [esp+0x6C], 0x0A
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00455460 movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 00455466 mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x0045546D);  // 00455468 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0045546D add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00455470 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00455474 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0045547D);  // 00455478 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0045547D mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00455484 jz 0x0045548B
        c.esi = c.eax + 0x4u;  // 00455486 lea esi, [eax+0x04]
        goto loc_0045548D;  // 00455489 jmp 0x0045548D
    }
    c.esi = 0u;  // 0045548B xor esi, esi
loc_0045548D:
    Push(c, 0x7F8918u);  // 0045548D push 0x7F8918
    c.ecx = c.esp + 0x18u;  // 00455492 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0045549B);  // 00455496 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0045549B movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x18u;  // 004554A3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004554A7 push edx
    Push(c, c.eax);  // 004554A8 push eax
    Push(c, c.ecx);  // 004554A9 push ecx
    c.ecx = R32(c.esi);  // 004554AA mov ecx, [esi]
    c.eax = c.esp;  // 004554AC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004554AE mov [esp+0x2C], esp
    Push(c, 0x42AD50u);  // 004554B2 push 0x42AD50
    Push(c, 0x0u);  // 004554B7 push 0x00
    Push(c, 0x0u);  // 004554B9 push 0x00
    Push(c, 0x0u);  // 004554BB push 0x00
    Push(c, 0x0u);  // 004554BD push 0x00
    W8(c.esp + 0x6Cu, uint8_t(0xBu));  // 004554BF mov byte ptr [esp+0x6C], 0x0B
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004554C4 movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 004554CA mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x004554D1);  // 004554CC call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 004554D1 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 004554D4 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004554D8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004554E1);  // 004554DC call 0x0011D640
    Push(c, 0x7F61C0u);  // 004554E1 push 0x7F61C0
    c.ecx = c.esp + 0x1Cu;  // 004554E6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004554EF);  // 004554EA call 0x0011EB50
    Push(c, 0x0u);  // 004554EF push 0x00
    Push(c, 0x0u);  // 004554F1 push 0x00
    Push(c, 0x0u);  // 004554F3 push 0x00
    c.edx = c.esp + 0x24u;  // 004554F5 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004554F9 push 0xD786B4C
    Push(c, c.edx);  // 004554FE push edx
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 004554FF mov byte ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0045550A);  // 00455504 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0045550A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0045550D lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00455511 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00455513 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0045551C);  // 00455517 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0045551C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00455521 push eax
    Push(c, c.ecx);  // 00455522 push ecx
    c.eax = c.esp;  // 00455523 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00455525 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00455529 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00455530);  // 0045552B call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00455530 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00455535 add esp, 0x08
    if (c.eax != 0) {  // 0045553A jz 0x00455541
        c.ecx = c.eax + 0x4u;  // 0045553C lea ecx, [eax+0x04]
        goto loc_00455543;  // 0045553F jmp 0x00455543
    }
    c.ecx = 0u;  // 00455541 xor ecx, ecx
loc_00455543:
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00455543 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, c.ecx);  // 0045554B push ecx
    c.eax = c.esp;  // 0045554C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0045554E mov [esp+0x24], esp
    Push(c, c.ecx);  // 00455552 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00455553 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 00455557 mov ecx, [ecx]
    c.eax = c.esp;  // 00455559 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0045555B mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0045555F mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x00455566);  // 00455561 call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 00455566 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045556B add esp, 0x08
    if (c.eax != 0) {  // 00455570 jz 0x00455577
        c.esi = c.eax + 0x4u;  // 00455572 lea esi, [eax+0x04]
        goto loc_00455579;  // 00455575 jmp 0x00455579
    }
    c.esi = 0u;  // 00455577 xor esi, esi
loc_00455579:
    Push(c, 0x7F8904u);  // 00455579 push 0x7F8904
    c.ecx = c.esp + 0x18u;  // 0045557E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00455587);  // 00455582 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 00455587 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x18u;  // 0045558F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00455593 push edx
    Push(c, c.eax);  // 00455594 push eax
    Push(c, c.ecx);  // 00455595 push ecx
    c.ecx = R32(c.esi);  // 00455596 mov ecx, [esi]
    c.eax = c.esp;  // 00455598 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0045559A mov [esp+0x2C], esp
    Push(c, 0x42AD50u);  // 0045559E push 0x42AD50
    Push(c, 0x0u);  // 004555A3 push 0x00
    Push(c, 0x0u);  // 004555A5 push 0x00
    Push(c, 0x0u);  // 004555A7 push 0x00
    Push(c, 0x0u);  // 004555A9 push 0x00
    W8(c.esp + 0x6Cu, uint8_t(0xDu));  // 004555AB mov byte ptr [esp+0x6C], 0x0D
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004555B0 movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 004555B6 mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x004555BD);  // 004555B8 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 004555BD add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 004555C0 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004555C4 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004555CD);  // 004555C8 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004555CD mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004555D4 jz 0x004555DB
        c.eax = c.eax + 0x4u;  // 004555D6 add eax, 0x04
        goto loc_004555DD;  // 004555D9 jmp 0x004555DD
    }
    c.eax = 0u;  // 004555DB xor eax, eax
loc_004555DD:
    c.esi = R32(c.eax);  // 004555DD mov esi, [eax]
    Push(c, 0xCu);  // 004555DF push 0x0C
    CallAt(c, R32(0x922928u), 0x004555E7);  // 004555E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004555E7 add esp, 0x04
    if (c.eax != 0) {  // 004555EC jz 0x00455600
        W32(c.eax, 0x7F5BA0u);  // 004555EE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x452770u);  // 004555F4 mov dword ptr [eax+0x04], 0x452770
        W32(c.eax + 0x8u, c.esi);  // 004555FB mov [eax+0x08], esi
        goto loc_00455602;  // 004555FE jmp 0x00455602
    }
    c.eax = 0u;  // 00455600 xor eax, eax
loc_00455602:
    Push(c, 0x0u);  // 00455602 push 0x00
    Push(c, c.eax);  // 00455604 push eax
    Push(c, c.esi);  // 00455605 push esi
    Push(c, 0x0u);  // 00455606 push 0x00
    Push(c, 0x0u);  // 00455608 push 0x00
    Push(c, 0x0u);  // 0045560A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00455612);  // 0045560C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00455612 add esp, 0x18
    Push(c, 0x7F88E8u);  // 00455615 push 0x7F88E8
    c.ecx = c.esp + 0x18u;  // 0045561A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00455623);  // 0045561E call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 00455623 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x18u;  // 0045562B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0045562F push edx
    Push(c, c.eax);  // 00455630 push eax
    Push(c, c.ecx);  // 00455631 push ecx
    c.ecx = R32(0x921CBCu);  // 00455632 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 00455638 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0045563E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00455640 mov [esp+0x2C], esp
    Push(c, 0x41FE40u);  // 00455644 push 0x41FE40
    Push(c, 0x0u);  // 00455649 push 0x00
    Push(c, 0x0u);  // 0045564B push 0x00
    Push(c, 0x0u);  // 0045564D push 0x00
    Push(c, 0x0u);  // 0045564F push 0x00
    W8(c.esp + 0x6Cu, uint8_t(0xEu));  // 00455651 mov byte ptr [esp+0x6C], 0x0E
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00455656 movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 0045565C mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00455663);  // 0045565E call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00455663 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00455666 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0045566A mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00455673);  // 0045566E call 0x0011D640
    Push(c, 0x7F8414u);  // 00455673 push 0x7F8414
    c.ecx = c.esp + 0x18u;  // 00455678 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00455681);  // 0045567C call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 00455681 mov edx, [0x00921CBC]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00455687 movss xmm0, dword ptr [0x0083EC9C]
    c.ecx = c.esp + 0x18u;  // 0045568F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00455693 push ecx
    Push(c, c.eax);  // 00455694 push eax
    Push(c, c.ecx);  // 00455695 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 00455696 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0045569C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0045569E mov [esp+0x2C], esp
    Push(c, 0x41FE40u);  // 004556A2 push 0x41FE40
    Push(c, 0x0u);  // 004556A7 push 0x00
    Push(c, 0x0u);  // 004556A9 push 0x00
    Push(c, 0x0u);  // 004556AB push 0x00
    Push(c, 0x0u);  // 004556AD push 0x00
    W8(c.esp + 0x6Cu, uint8_t(0xFu));  // 004556AF mov byte ptr [esp+0x6C], 0x0F
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004556B4 movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 004556BA mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x004556C1);  // 004556BC call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 004556C1 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 004556C4 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004556C8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004556D1);  // 004556CC call 0x0011D640
    Push(c, 0x7F88D8u);  // 004556D1 push 0x7F88D8
    c.ecx = c.esp + 0x1Cu;  // 004556D6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004556DF);  // 004556DA call 0x0011EB50
    Push(c, 0x0u);  // 004556DF push 0x00
    Push(c, 0x0u);  // 004556E1 push 0x00
    Push(c, 0x0u);  // 004556E3 push 0x00
    c.edx = c.esp + 0x24u;  // 004556E5 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004556E9 push 0xD786B4C
    Push(c, c.edx);  // 004556EE push edx
    W8(c.esp + 0x60u, uint8_t(0x10u));  // 004556EF mov byte ptr [esp+0x60], 0x10
    CallAt(c, R32(0x9221C4u), 0x004556FA);  // 004556F4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004556FA add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004556FD lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00455701 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00455703 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0045570C);  // 00455707 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0045570C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00455711 push eax
    Push(c, c.ecx);  // 00455712 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00455713 mov [esp+0x28], esp
    c.eax = c.esp;  // 00455717 mov eax, esp
    W32(c.eax, c.esi);  // 00455719 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00455720);  // 0045571B call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00455720 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00455725 add esp, 0x08
    if (c.eax != 0) {  // 0045572A jz 0x00455731
        c.ecx = c.eax + 0x4u;  // 0045572C lea ecx, [eax+0x04]
        goto loc_00455733;  // 0045572F jmp 0x00455733
    }
    c.ecx = 0u;  // 00455731 xor ecx, ecx
loc_00455733:
    LoadSS(c, 0, R32(0x83ECE8u));  // 00455733 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ecx);  // 0045573B push ecx
    c.eax = c.esp;  // 0045573C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0045573E mov [esp+0x24], esp
    Push(c, c.ecx);  // 00455742 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00455743 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 00455747 mov ecx, [ecx]
    c.eax = c.esp;  // 00455749 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0045574B mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0045574F mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x00455756);  // 00455751 call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 00455756 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045575B add esp, 0x08
    if (c.eax != 0) {  // 00455760 jz 0x00455767
        c.eax = c.eax + 0x4u;  // 00455762 add eax, 0x04
        goto loc_00455769;  // 00455765 jmp 0x00455769
    }
    c.eax = 0u;  // 00455767 xor eax, eax
loc_00455769:
    c.esi = R32(c.eax);  // 00455769 mov esi, [eax]
    Push(c, 0xCu);  // 0045576B push 0x0C
    CallAt(c, R32(0x922928u), 0x00455773);  // 0045576D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00455773 add esp, 0x04
    if (c.eax != 0) {  // 00455778 jz 0x0045578C
        W32(c.eax, 0x7F5BA0u);  // 0045577A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x43E9D0u);  // 00455780 mov dword ptr [eax+0x04], 0x43E9D0
        W32(c.eax + 0x8u, c.esi);  // 00455787 mov [eax+0x08], esi
        goto loc_0045578E;  // 0045578A jmp 0x0045578E
    }
    c.eax = 0u;  // 0045578C xor eax, eax
loc_0045578E:
    Push(c, 0x0u);  // 0045578E push 0x00
    Push(c, c.eax);  // 00455790 push eax
    Push(c, c.esi);  // 00455791 push esi
    Push(c, 0x0u);  // 00455792 push 0x00
    Push(c, 0x0u);  // 00455794 push 0x00
    Push(c, 0x0u);  // 00455796 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045579E);  // 00455798 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045579E add esp, 0x18
    ua = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 004557A3 mov byte ptr [esp+0x4C], 0x08
    if (ua != 0) {  // 004557A8 jz 0x004557B3
        Push(c, c.ebp);  // 004557AA push ebp
        CallAt(c, 0x002F5E10, 0x004557B0);  // 004557AB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004557B0 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 004557B3 mov eax, [esp+0x2C]
    ua = c.eax;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 004557B9 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != 0) {  // 004557C1 jz 0x004557CC
        Push(c, c.eax);  // 004557C3 push eax
        CallAt(c, 0x002F5E10, 0x004557C9);  // 004557C4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004557C9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 004557CC mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 004557D0 pop edi
    c.esi = Pop(c);  // 004557D1 pop esi
    c.ebp = Pop(c);  // 004557D2 pop ebp
    W32(c.fs_base, c.ecx);  // 004557D3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004557DA pop ebx
    c.esp = c.esp + 0x40u;  // 004557DB add esp, 0x40
    return Ret(c);  // 004557DE ret
}

// BroLvl_prologue_Event1Drones (004566A0): calls Scr_GetEntArray ("event1_drones1"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_GetEntArray ("event1_drones1b"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_StartThread_ent_str_str_f_f_b_PROLOGUE ("event1_drones", "event1_drones2"), Scr_WaitTill, the script interface's GScr_GetEntArray ("event1_drones3a_start"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's GScr_GetEntArray ("event1_sherman_attack"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event1_drones1"), Scr_Wait, Scr_GetEntArray ("event1_drones3b"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), the script interface's GScr_GetEntArray ("event1_drones3c_start"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event1_drones2_drone"), BroLvl_prologue_SpawnVehicleDrone ("Stuka_FlyBy_2", "event1_stuka6_path"), the script interface's GScr_GetEntArray ("event1_aa_2"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's GScr_GetEntArray ("event1_start_random_stukas"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's GScr_GetEntArray ("event1_setup_event2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("event1_drones2a"), Scr_GetEntArray ("event1_drones3c"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), the script interface's GScr_GetEntArray ("event1_drones3e_swap"), Scr_WaitTill, Scr_GetEntArray ("event1_drones3"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event1_drones5"), Scr_GetEntArray ("event1_drones5a"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_Free; sets to 1 the bytes +0x60, +0x3B, +0x1C, +0x3F of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAllCall_6, BroScr_SpawnEventDronesCall_4, BroScr_NotifyEntsByTargetname, BroScr_StartDronesByTargetname, BroLvl_prologue_Event1Panzer1, BroScr_InitShrimps, BroScr_DronePathsStartAllStaggeredCall, BroScr_SpawnEventDronesCall_1; in an SEH frame, its script strings released
void BroLvl_prologue_Event1Drones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004566A0 push 0xFFFFFFFF
    Push(c, 0x33DBF8u);  // 004566A2 push 0x33DBF8
    c.eax = R32(c.fs_base);  // 004566A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004566AD push eax
    W32(c.fs_base, c.esp);  // 004566AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 004566B5 sub esp, 0x3C
    Push(c, c.ebx);  // 004566B8 push ebx
    c.ebx = 0u;  // 004566B9 xor ebx, ebx
    Push(c, c.esi);  // 004566BB push esi
    Push(c, c.edi);  // 004566BC push edi
    W32(c.esp + 0x24u, c.ebx);  // 004566BD mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 004566C1 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 004566C5 mov [esp+0x2C], ebx
    Push(c, 0x7F754Cu);  // 004566C9 push 0x7F754C
    c.ecx = c.esp + 0x14u;  // 004566CE lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 004566D2 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x004566DB);  // 004566D6 call 0x0011EB50
    Push(c, c.ebx);  // 004566DB push ebx
    c.ecx = c.esp + 0x28u;  // 004566DC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004566E0 push ecx
    c.eax = 0xD786B4Cu;  // 004566E1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004566E6 push eax
    c.edx = c.esp + 0x1Cu;  // 004566E7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004566EB push edx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 004566EC mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011F5D0, 0x004566F6);  // 004566F1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004566F6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004566F9 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004566FD mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456706);  // 00456701 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00456706 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0045670D jz 0x00456714
        c.esi = c.eax + 0x4u;  // 0045670F lea esi, [eax+0x04]
        goto loc_00456716;  // 00456712 jmp 0x00456716
    }
    c.esi = 0u;  // 00456714 xor esi, esi
loc_00456716:
    Push(c, 0x7F6644u);  // 00456716 push 0x7F6644
    c.ecx = c.esp + 0x20u;  // 0045671B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00456724);  // 0045671F call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 00456724 movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0xFu;  // 0045672C lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00456730 push ecx
    c.edx = c.esp + 0x14u;  // 00456731 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00456735 push edx
    c.ecx = c.esp + 0x1Cu;  // 00456736 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0045673A push ecx
    c.edx = c.esp + 0x24u;  // 0045673B lea edx, [esp+0x24]
    Push(c, c.edx);  // 0045673F push edx
    Push(c, c.eax);  // 00456740 push eax
    c.eax = c.esp + 0x38u;  // 00456741 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00456745 push eax
    Push(c, c.ecx);  // 00456746 push ecx
    c.ecx = R32(c.esi);  // 00456747 mov ecx, [esi]
    c.eax = c.esp;  // 00456749 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0045674B mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 0045674F push 0x173710
    Push(c, c.ebx);  // 00456754 push ebx
    Push(c, c.ebx);  // 00456755 push ebx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00456756 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 0045675C movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 00456764 push ebx
    Push(c, c.ebx);  // 00456765 push ebx
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 00456766 mov byte ptr [esp+0x80], 0x02
    W8(c.esp + 0x3Fu, uint8_t((c.ebx & 0xFF)));  // 0045676E mov byte ptr [esp+0x3F], bl
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00456772 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.ebx);  // 00456778 mov [esp+0x48], ebx
    W32(c.eax, c.ecx);  // 0045677C mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00456783);  // 0045677E call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00456783 add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 00456786 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0045678A mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456793);  // 0045678E call 0x0011D640
    Push(c, 0x7F72A4u);  // 00456793 push 0x7F72A4
    c.ecx = c.esp + 0x14u;  // 00456798 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004567A1);  // 0045679C call 0x0011EB50
    Push(c, c.ebx);  // 004567A1 push ebx
    c.edx = c.esp + 0x28u;  // 004567A2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004567A6 push edx
    c.eax = 0xD786B4Cu;  // 004567A7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004567AC push eax
    c.eax = c.esp + 0x1Cu;  // 004567AD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004567B1 push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 004567B2 mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011F5D0, 0x004567BC);  // 004567B7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004567BC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004567BF lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004567C3 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004567CC);  // 004567C7 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004567CC mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 004567D3 jz 0x004567DA
        c.esi = c.eax + 0x4u;  // 004567D5 lea esi, [eax+0x04]
        goto loc_004567DC;  // 004567D8 jmp 0x004567DC
    }
    c.esi = 0u;  // 004567DA xor esi, esi
loc_004567DC:
    Push(c, 0x7F6644u);  // 004567DC push 0x7F6644
    c.ecx = c.esp + 0x14u;  // 004567E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004567EA);  // 004567E5 call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 004567EA movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0xFu;  // 004567F2 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 004567F6 push ecx
    c.edx = c.esp + 0x20u;  // 004567F7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004567FB push edx
    c.ecx = c.esp + 0x20u;  // 004567FC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00456800 push ecx
    c.edx = c.esp + 0x20u;  // 00456801 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00456805 push edx
    Push(c, c.eax);  // 00456806 push eax
    c.eax = c.esp + 0x38u;  // 00456807 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0045680B push eax
    Push(c, c.ecx);  // 0045680C push ecx
    c.ecx = R32(c.esi);  // 0045680D mov ecx, [esi]
    c.eax = c.esp;  // 0045680F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00456811 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00456815 push 0x173710
    Push(c, c.ebx);  // 0045681A push ebx
    Push(c, c.ebx);  // 0045681B push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0045681C movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00456822 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 0045682A push ebx
    Push(c, c.ebx);  // 0045682B push ebx
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 0045682C mov byte ptr [esp+0x80], 0x04
    W8(c.esp + 0x3Fu, uint8_t((c.ebx & 0xFF)));  // 00456834 mov byte ptr [esp+0x3F], bl
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00456838 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 0045683E mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 00456842 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00456849);  // 00456844 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00456849 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 0045684C lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456850 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456859);  // 00456854 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00456859 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00456860 jz 0x00456867
        c.edi = c.eax + 0x4u;  // 00456862 lea edi, [eax+0x04]
        goto loc_00456869;  // 00456865 jmp 0x00456869
    }
    c.edi = 0u;  // 00456867 xor edi, edi
loc_00456869:
    Push(c, 0x7F6644u);  // 00456869 push 0x7F6644
    c.ecx = c.esp + 0x14u;  // 0045686E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456877);  // 00456872 call 0x0011EB50
    c.esi = c.eax;  // 00456877 mov esi, eax
    Push(c, 0x7F753Cu);  // 00456879 push 0x7F753C
    c.ecx = c.esp + 0x18u;  // 0045687E lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00456882 mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011EB50, 0x0045688C);  // 00456887 call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 0045688C movss xmm0, dword ptr [0x0083F1F8]
    c.edx = c.esp + 0xFu;  // 00456894 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00456898 push edx
    c.ecx = c.esp + 0x20u;  // 00456899 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0045689D push ecx
    c.edx = c.esp + 0x20u;  // 0045689E lea edx, [esp+0x20]
    Push(c, c.edx);  // 004568A2 push edx
    Push(c, c.esi);  // 004568A3 push esi
    Push(c, c.eax);  // 004568A4 push eax
    Push(c, c.ecx);  // 004568A5 push ecx
    c.ecx = R32(c.edi);  // 004568A6 mov ecx, [edi]
    c.eax = c.esp;  // 004568A8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004568AA mov [esp+0x38], esp
    Push(c, 0x1751B0u);  // 004568AE push 0x1751B0
    Push(c, c.ebx);  // 004568B3 push ebx
    Push(c, c.ebx);  // 004568B4 push ebx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004568B5 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 004568BB movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 004568C3 push ebx
    Push(c, c.ebx);  // 004568C4 push ebx
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 004568C5 mov byte ptr [esp+0x7C], 0x06
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 004568CA mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004568CF movss [esp+0x44], xmm0
    W32(c.eax, c.ecx);  // 004568D5 mov [eax], ecx
    CallAt(c, 0x0045A720, 0x004568DC);  // 004568D7 call 0x0045A720
    c.esp = c.esp + 0x2Cu;  // 004568DC add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 004568DF lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 004568E3 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011D640, 0x004568ED);  // 004568E8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004568ED lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004568F1 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004568FA);  // 004568F5 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004568FA mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00456901 jz 0x00456908
        c.ecx = c.eax + 0x4u;  // 00456903 lea ecx, [eax+0x04]
        goto loc_0045690A;  // 00456906 jmp 0x0045690A
    }
    c.ecx = 0u;  // 00456908 xor ecx, ecx
loc_0045690A:
    c.edx = R32(c.ecx);  // 0045690A mov edx, [ecx]
    c.eax = 0x5DA71CC2u;  // 0045690C mov eax, 0x5DA71CC2
    Push(c, c.eax);  // 00456911 push eax
    Push(c, c.ecx);  // 00456912 push ecx
    c.eax = c.esp;  // 00456913 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00456915 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00456919 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00456920);  // 0045691B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00456920 add esp, 0x08
    Push(c, 0x7F72DCu);  // 00456923 push 0x7F72DC
    c.ecx = c.esp + 0x14u;  // 00456928 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456931);  // 0045692C call 0x0011EB50
    Push(c, c.ebx);  // 00456931 push ebx
    Push(c, c.ebx);  // 00456932 push ebx
    Push(c, c.ebx);  // 00456933 push ebx
    c.eax = c.esp + 0x1Cu;  // 00456934 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00456938 push 0xD786B4C
    Push(c, c.eax);  // 0045693D push eax
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 0045693E mov byte ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221C4u), 0x00456949);  // 00456943 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00456949 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0045694C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00456950 mov edi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456952 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0045695B);  // 00456956 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0045695B mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00456962 jz 0x00456969
        c.eax = c.eax + 0x4u;  // 00456964 add eax, 0x04
        goto loc_0045696B;  // 00456967 jmp 0x0045696B
    }
    c.eax = 0u;  // 00456969 xor eax, eax
loc_0045696B:
    c.esi = R32(c.eax);  // 0045696B mov esi, [eax]
    Push(c, 0xCu);  // 0045696D push 0x0C
    CallAt(c, R32(0x922928u), 0x00456975);  // 0045696F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00456975 add esp, 0x04
    if (c.eax != c.ebx) {  // 0045697A jz 0x0045698E
        W32(c.eax, 0x7F5BA0u);  // 0045697C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x432DA0u);  // 00456982 mov dword ptr [eax+0x04], 0x432DA0
        W32(c.eax + 0x8u, c.esi);  // 00456989 mov [eax+0x08], esi
        goto loc_00456990;  // 0045698C jmp 0x00456990
    }
    c.eax = 0u;  // 0045698E xor eax, eax
loc_00456990:
    Push(c, c.eax);  // 00456990 push eax
    Push(c, 0xE2A210CFu);  // 00456991 push 0xE2A210CF
    Push(c, c.edi);  // 00456996 push edi
    Push(c, c.esi);  // 00456997 push esi
    Push(c, c.ebx);  // 00456998 push ebx
    Push(c, c.ebx);  // 00456999 push ebx
    Push(c, c.ebx);  // 0045699A push ebx
    CallAt(c, R32(0x922170u), 0x004569A1);  // 0045699B call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 004569A1 add esp, 0x1C
    Push(c, 0x7F72F4u);  // 004569A4 push 0x7F72F4
    c.ecx = c.esp + 0x14u;  // 004569A9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004569B2);  // 004569AD call 0x0011EB50
    Push(c, c.ebx);  // 004569B2 push ebx
    Push(c, c.ebx);  // 004569B3 push ebx
    Push(c, c.ebx);  // 004569B4 push ebx
    c.ecx = c.esp + 0x1Cu;  // 004569B5 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004569B9 push 0xD786B4C
    Push(c, c.ecx);  // 004569BE push ecx
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 004569BF mov byte ptr [esp+0x64], 0x08
    CallAt(c, R32(0x9221C4u), 0x004569CA);  // 004569C4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004569CA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004569CD lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004569D1 mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004569D3 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004569DC);  // 004569D7 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 004569DC mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004569E1 push eax
    Push(c, c.ecx);  // 004569E2 push ecx
    c.eax = c.esp;  // 004569E3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004569E5 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004569E9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004569F0);  // 004569EB call 0x0011E570
    c.eax = R32(0x921CBCu);  // 004569F0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004569F5 add esp, 0x08
    if (c.eax != c.ebx) {  // 004569FA jz 0x00456A01
        c.esi = c.eax + 0x4u;  // 004569FC lea esi, [eax+0x04]
        goto loc_00456A03;  // 004569FF jmp 0x00456A03
    }
    c.esi = 0u;  // 00456A01 xor esi, esi
loc_00456A03:
    Push(c, 0x7F754Cu);  // 00456A03 push 0x7F754C
    c.ecx = c.esp + 0x20u;  // 00456A08 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00456A11);  // 00456A0C call 0x0011EB50
    c.edx = R32(c.esi);  // 00456A11 mov edx, [esi]
    Push(c, c.eax);  // 00456A13 push eax
    Push(c, c.ecx);  // 00456A14 push ecx
    c.eax = c.esp;  // 00456A15 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00456A17 mov [esp+0x28], esp
    Push(c, 0x135ED0u);  // 00456A1B push 0x135ED0
    Push(c, c.ebx);  // 00456A20 push ebx
    Push(c, c.ebx);  // 00456A21 push ebx
    Push(c, c.ebx);  // 00456A22 push ebx
    Push(c, c.ebx);  // 00456A23 push ebx
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 00456A24 mov byte ptr [esp+0x6C], 0x09
    W32(c.eax, c.edx);  // 00456A29 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00456A30);  // 00456A2B call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00456A30 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00456A33 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456A37 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456A40);  // 00456A3B call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00456A40 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00456A4A);  // 00456A45 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00456A4A add esp, 0x04
    Push(c, 0x7F74FCu);  // 00456A4D push 0x7F74FC
    c.ecx = c.esp + 0x14u;  // 00456A52 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456A5B);  // 00456A56 call 0x0011EB50
    Push(c, c.ebx);  // 00456A5B push ebx
    c.ecx = c.esp + 0x28u;  // 00456A5C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00456A60 push ecx
    c.eax = 0xD786B4Cu;  // 00456A61 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00456A66 push eax
    c.edx = c.esp + 0x1Cu;  // 00456A67 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00456A6B push edx
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 00456A6C mov byte ptr [esp+0x60], 0x0A
    CallAt(c, 0x0011F5D0, 0x00456A76);  // 00456A71 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00456A76 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00456A79 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456A7D mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456A86);  // 00456A81 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00456A86 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00456A8D jz 0x00456A94
        c.esi = c.eax + 0x4u;  // 00456A8F lea esi, [eax+0x04]
        goto loc_00456A96;  // 00456A92 jmp 0x00456A96
    }
    c.esi = 0u;  // 00456A94 xor esi, esi
loc_00456A96:
    Push(c, 0x7F6644u);  // 00456A96 push 0x7F6644
    c.ecx = c.esp + 0x14u;  // 00456A9B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456AA4);  // 00456A9F call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 00456AA4 movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0xFu;  // 00456AAC lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00456AB0 push ecx
    c.edx = c.esp + 0x20u;  // 00456AB1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00456AB5 push edx
    c.ecx = c.esp + 0x20u;  // 00456AB6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00456ABA push ecx
    c.edx = c.esp + 0x20u;  // 00456ABB lea edx, [esp+0x20]
    Push(c, c.edx);  // 00456ABF push edx
    Push(c, c.eax);  // 00456AC0 push eax
    c.eax = c.esp + 0x38u;  // 00456AC1 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00456AC5 push eax
    Push(c, c.ecx);  // 00456AC6 push ecx
    c.ecx = R32(c.esi);  // 00456AC7 mov ecx, [esi]
    c.eax = c.esp;  // 00456AC9 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00456ACB mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00456ACF push 0x173710
    Push(c, c.ebx);  // 00456AD4 push ebx
    Push(c, c.ebx);  // 00456AD5 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00456AD6 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00456ADC movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 00456AE4 push ebx
    Push(c, c.ebx);  // 00456AE5 push ebx
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 00456AE6 mov byte ptr [esp+0x80], 0x0B
    W8(c.esp + 0x3Fu, uint8_t((c.ebx & 0xFF)));  // 00456AEE mov byte ptr [esp+0x3F], bl
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00456AF2 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, 0x2u);  // 00456AF8 mov dword ptr [esp+0x44], 0x02
    W32(c.eax, c.ecx);  // 00456B00 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00456B07);  // 00456B02 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00456B07 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00456B0A lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456B0E mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456B17);  // 00456B12 call 0x0011D640
    Push(c, 0x7F8A94u);  // 00456B17 push 0x7F8A94
    c.ecx = c.esp + 0x14u;  // 00456B1C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456B25);  // 00456B20 call 0x0011EB50
    Push(c, c.ebx);  // 00456B25 push ebx
    Push(c, c.ebx);  // 00456B26 push ebx
    Push(c, c.ebx);  // 00456B27 push ebx
    c.edx = c.esp + 0x1Cu;  // 00456B28 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00456B2C push 0xD786B4C
    Push(c, c.edx);  // 00456B31 push edx
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 00456B32 mov byte ptr [esp+0x64], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00456B3D);  // 00456B37 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00456B3D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00456B40 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00456B44 mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456B46 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456B4F);  // 00456B4A call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00456B4F mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00456B54 push eax
    Push(c, c.ecx);  // 00456B55 push ecx
    c.eax = c.esp;  // 00456B56 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00456B58 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00456B5C mov [eax], esi
    CallAt(c, 0x0011E570, 0x00456B63);  // 00456B5E call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00456B63 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00456B68 add esp, 0x08
    if (c.eax != c.ebx) {  // 00456B6D jz 0x00456B74
        c.esi = c.eax + 0x4u;  // 00456B6F lea esi, [eax+0x04]
        goto loc_00456B76;  // 00456B72 jmp 0x00456B76
    }
    c.esi = 0u;  // 00456B74 xor esi, esi
loc_00456B76:
    Push(c, 0x7F7464u);  // 00456B76 push 0x7F7464
    c.ecx = c.esp + 0x20u;  // 00456B7B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00456B84);  // 00456B7F call 0x0011EB50
    Push(c, c.eax);  // 00456B84 push eax
    Push(c, c.ecx);  // 00456B85 push ecx
    c.ecx = R32(c.esi);  // 00456B86 mov ecx, [esi]
    c.eax = c.esp;  // 00456B88 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00456B8A mov [esp+0x28], esp
    Push(c, 0x16D280u);  // 00456B8E push 0x16D280
    Push(c, c.ebx);  // 00456B93 push ebx
    Push(c, c.ebx);  // 00456B94 push ebx
    Push(c, c.ebx);  // 00456B95 push ebx
    Push(c, c.ebx);  // 00456B96 push ebx
    W8(c.esp + 0x6Cu, uint8_t(0xDu));  // 00456B97 mov byte ptr [esp+0x6C], 0x0D
    W32(c.eax, c.ecx);  // 00456B9C mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00456BA3);  // 00456B9E call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00456BA3 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00456BA6 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456BAA mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456BB3);  // 00456BAE call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00456BB3 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00456BBA jz 0x00456BC1
        c.esi = c.eax + 0x4u;  // 00456BBC lea esi, [eax+0x04]
        goto loc_00456BC3;  // 00456BBF jmp 0x00456BC3
    }
    c.esi = 0u;  // 00456BC1 xor esi, esi
loc_00456BC3:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00456BC3 movss xmm0, dword ptr [0x0083EC9C]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00456BCB mov byte ptr [esp+0x1C], 0x01
    c.edx = R32(c.esp + 0x1Cu);  // 00456BD0 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 00456BD4 push edx
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00456BD5 mov byte ptr [esp+0x20], bl
    c.eax = R32(c.esp + 0x20u);  // 00456BD9 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00456BDD push eax
    Push(c, c.ecx);  // 00456BDE push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 00456BDF mov [esp+0x2C], esp
    c.eax = c.esp;  // 00456BE3 mov eax, esp
    Push(c, c.ecx);  // 00456BE5 push ecx
    c.ecx = c.esp;  // 00456BE6 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00456BE8 mov [esp+0x30], esp
    Push(c, 0x7F608Cu);  // 00456BEC push 0x7F608C
    W32(c.eax, c.xmm[0].u[0]);  // 00456BF1 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00456BFA);  // 00456BF5 call 0x0011EB50
    LoadSS(c, 0, R32(0x7C6490u));  // 00456BFA movss xmm0, dword ptr [0x007C6490]
    Push(c, c.ecx);  // 00456C02 push ecx
    c.eax = c.esp;  // 00456C03 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00456C05 mov [esp+0x30], esp
    Push(c, c.ecx);  // 00456C09 push ecx
    W32(c.eax, 0x2710u);  // 00456C0A mov dword ptr [eax], 0x2710
    W32(c.esp + 0x34u, c.esp);  // 00456C10 mov [esp+0x34], esp
    c.eax = c.esp;  // 00456C14 mov eax, esp
    Push(c, c.ecx);  // 00456C16 push ecx
    c.ecx = c.esp;  // 00456C17 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00456C19 mov [esp+0x38], esp
    Push(c, 0x7F8A80u);  // 00456C1D push 0x7F8A80
    W8(c.esp + 0x70u, uint8_t(0xEu));  // 00456C22 mov byte ptr [esp+0x70], 0x0E
    W32(c.eax, c.xmm[0].u[0]);  // 00456C27 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00456C30);  // 00456C2B call 0x0011EB50
    c.eax = 0x229C91ACu;  // 00456C30 mov eax, 0x229C91AC
    Push(c, c.eax);  // 00456C35 push eax
    Push(c, c.ecx);  // 00456C36 push ecx
    c.ecx = R32(c.esi);  // 00456C37 mov ecx, [esi]
    c.eax = c.esp;  // 00456C39 mov eax, esp
    c.edx = c.esp + 0x44u;  // 00456C3B lea edx, [esp+0x44]
    W32(c.esp + 0x44u, c.esp);  // 00456C3F mov [esp+0x44], esp
    Push(c, c.edx);  // 00456C43 push edx
    W32(c.eax, c.ecx);  // 00456C44 mov [eax], ecx
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00456C46 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0044E120, 0x00456C4F);  // 00456C4A call 0x0044E120
    c.esp = c.esp + 0x28u;  // 00456C4F add esp, 0x28
    Push(c, 0x7F65C0u);  // 00456C52 push 0x7F65C0
    c.ecx = c.esp + 0x14u;  // 00456C57 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456C60);  // 00456C5B call 0x0011EB50
    Push(c, c.ebx);  // 00456C60 push ebx
    Push(c, c.ebx);  // 00456C61 push ebx
    Push(c, c.ebx);  // 00456C62 push ebx
    c.eax = c.esp + 0x1Cu;  // 00456C63 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00456C67 push 0xD786B4C
    Push(c, c.eax);  // 00456C6C push eax
    W8(c.esp + 0x64u, uint8_t(0xFu));  // 00456C6D mov byte ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x9221C4u), 0x00456C78);  // 00456C72 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00456C78 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00456C7B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00456C7F mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456C81 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456C8A);  // 00456C85 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 00456C8A lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00456C8E push esi
    Push(c, c.ecx);  // 00456C8F push ecx
    CallAt(c, R32(0x922B20u), 0x00456C96);  // 00456C90 call [0x00922B20]
    c.edx = R32(c.eax);  // 00456C96 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00456C98 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00456C9C mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00456C9F mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00456CA3 mov edx, [eax+0x08]
    Push(c, c.esi);  // 00456CA6 push esi
    W32(c.esp + 0x44u, c.edx);  // 00456CA7 mov [esp+0x44], edx
    CallAt(c, R32(0x922B90u), 0x00456CB1);  // 00456CAB call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00456CB1 add eax, 0x64
    W32(c.esp + 0x28u, c.eax);  // 00456CB4 mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00456CB8 fild [esp+0x28]
    c.eax = c.esp + 0x3Cu;  // 00456CBC lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00456CC0 push eax
    FstpF(c, c.esp + 0x2Cu);  // 00456CC1 fstp [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00456CC5 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00456CC9 push ecx
    Push(c, c.esi);  // 00456CCA push esi
    CallAt(c, R32(0x922558u), 0x00456CD1);  // 00456CCB call [0x00922558]
    c.esp = c.esp + 0x18u;  // 00456CD1 add esp, 0x18
    Push(c, 0x7F8A64u);  // 00456CD4 push 0x7F8A64
    c.ecx = c.esp + 0x14u;  // 00456CD9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456CE2);  // 00456CDD call 0x0011EB50
    Push(c, c.ebx);  // 00456CE2 push ebx
    Push(c, c.ebx);  // 00456CE3 push ebx
    Push(c, c.ebx);  // 00456CE4 push ebx
    c.edx = c.esp + 0x1Cu;  // 00456CE5 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00456CE9 push 0xD786B4C
    Push(c, c.edx);  // 00456CEE push edx
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 00456CEF mov byte ptr [esp+0x64], 0x10
    CallAt(c, R32(0x9221C4u), 0x00456CFA);  // 00456CF4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00456CFA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00456CFD lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00456D01 mov edi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456D03 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456D0C);  // 00456D07 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00456D0C mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00456D13 jz 0x00456D1A
        c.eax = c.eax + 0x4u;  // 00456D15 add eax, 0x04
        goto loc_00456D1C;  // 00456D18 jmp 0x00456D1C
    }
    c.eax = 0u;  // 00456D1A xor eax, eax
loc_00456D1C:
    c.esi = R32(c.eax);  // 00456D1C mov esi, [eax]
    Push(c, 0xCu);  // 00456D1E push 0x0C
    CallAt(c, R32(0x922928u), 0x00456D26);  // 00456D20 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00456D26 add esp, 0x04
    if (c.eax != c.ebx) {  // 00456D2B jz 0x00456D3F
        W32(c.eax, 0x7F5BA0u);  // 00456D2D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4520F0u);  // 00456D33 mov dword ptr [eax+0x04], 0x4520F0
        W32(c.eax + 0x8u, c.esi);  // 00456D3A mov [eax+0x08], esi
        goto loc_00456D41;  // 00456D3D jmp 0x00456D41
    }
    c.eax = 0u;  // 00456D3F xor eax, eax
loc_00456D41:
    Push(c, c.eax);  // 00456D41 push eax
    Push(c, 0xE2A210CFu);  // 00456D42 push 0xE2A210CF
    Push(c, c.edi);  // 00456D47 push edi
    Push(c, c.esi);  // 00456D48 push esi
    Push(c, c.ebx);  // 00456D49 push ebx
    Push(c, c.ebx);  // 00456D4A push ebx
    Push(c, c.ebx);  // 00456D4B push ebx
    CallAt(c, R32(0x922170u), 0x00456D52);  // 00456D4C call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 00456D52 add esp, 0x1C
    Push(c, 0x7F8A50u);  // 00456D55 push 0x7F8A50
    c.ecx = c.esp + 0x14u;  // 00456D5A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456D63);  // 00456D5E call 0x0011EB50
    Push(c, c.ebx);  // 00456D63 push ebx
    Push(c, c.ebx);  // 00456D64 push ebx
    Push(c, c.ebx);  // 00456D65 push ebx
    c.eax = c.esp + 0x1Cu;  // 00456D66 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00456D6A push 0xD786B4C
    Push(c, c.eax);  // 00456D6F push eax
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 00456D70 mov byte ptr [esp+0x64], 0x11
    CallAt(c, R32(0x9221C4u), 0x00456D7B);  // 00456D75 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00456D7B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00456D7E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00456D82 mov edi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456D84 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456D8D);  // 00456D88 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00456D8D mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00456D94 jz 0x00456D9B
        c.eax = c.eax + 0x4u;  // 00456D96 add eax, 0x04
        goto loc_00456D9D;  // 00456D99 jmp 0x00456D9D
    }
    c.eax = 0u;  // 00456D9B xor eax, eax
loc_00456D9D:
    c.esi = R32(c.eax);  // 00456D9D mov esi, [eax]
    Push(c, 0xCu);  // 00456D9F push 0x0C
    CallAt(c, R32(0x922928u), 0x00456DA7);  // 00456DA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00456DA7 add esp, 0x04
    if (c.eax != c.ebx) {  // 00456DAC jz 0x00456DC0
        W32(c.eax, 0x7F5BA0u);  // 00456DAE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x455D70u);  // 00456DB4 mov dword ptr [eax+0x04], 0x455D70
        W32(c.eax + 0x8u, c.esi);  // 00456DBB mov [eax+0x08], esi
        goto loc_00456DC2;  // 00456DBE jmp 0x00456DC2
    }
    c.eax = 0u;  // 00456DC0 xor eax, eax
loc_00456DC2:
    Push(c, c.eax);  // 00456DC2 push eax
    Push(c, 0xE2A210CFu);  // 00456DC3 push 0xE2A210CF
    Push(c, c.edi);  // 00456DC8 push edi
    Push(c, c.esi);  // 00456DC9 push esi
    Push(c, c.ebx);  // 00456DCA push ebx
    Push(c, c.ebx);  // 00456DCB push ebx
    Push(c, c.ebx);  // 00456DCC push ebx
    CallAt(c, R32(0x922170u), 0x00456DD3);  // 00456DCD call [0x00922170]
    c.eax = R32(0x921CBCu);  // 00456DD3 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 00456DD8 add esp, 0x1C
    if (c.eax != c.ebx) {  // 00456DDD jz 0x00456DE4
        c.eax = c.eax + 0x4u;  // 00456DDF add eax, 0x04
        goto loc_00456DE6;  // 00456DE2 jmp 0x00456DE6
    }
    c.eax = 0u;  // 00456DE4 xor eax, eax
loc_00456DE6:
    c.esi = R32(c.eax);  // 00456DE6 mov esi, [eax]
    Push(c, 0xCu);  // 00456DE8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00456DF0);  // 00456DEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00456DF0 add esp, 0x04
    if (c.eax != c.ebx) {  // 00456DF5 jz 0x00456E09
        W32(c.eax, 0x7F5BA0u);  // 00456DF7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x441880u);  // 00456DFD mov dword ptr [eax+0x04], 0x441880
        W32(c.eax + 0x8u, c.esi);  // 00456E04 mov [eax+0x08], esi
        goto loc_00456E0B;  // 00456E07 jmp 0x00456E0B
    }
    c.eax = 0u;  // 00456E09 xor eax, eax
loc_00456E0B:
    Push(c, c.ebx);  // 00456E0B push ebx
    Push(c, c.eax);  // 00456E0C push eax
    Push(c, c.esi);  // 00456E0D push esi
    Push(c, c.ebx);  // 00456E0E push ebx
    Push(c, c.ebx);  // 00456E0F push ebx
    Push(c, c.ebx);  // 00456E10 push ebx
    CallAt(c, R32(0x92216Cu), 0x00456E17);  // 00456E11 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00456E17 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00456E1C add esp, 0x18
    if (c.eax != c.ebx) {  // 00456E21 jz 0x00456E28
        c.esi = c.eax + 0x4u;  // 00456E23 lea esi, [eax+0x04]
        goto loc_00456E2A;  // 00456E26 jmp 0x00456E2A
    }
    c.esi = 0u;  // 00456E28 xor esi, esi
loc_00456E2A:
    Push(c, 0x7F752Cu);  // 00456E2A push 0x7F752C
    c.ecx = c.esp + 0x20u;  // 00456E2F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00456E38);  // 00456E33 call 0x0011EB50
    Push(c, c.eax);  // 00456E38 push eax
    Push(c, c.ecx);  // 00456E39 push ecx
    c.ecx = R32(c.esi);  // 00456E3A mov ecx, [esi]
    c.eax = c.esp;  // 00456E3C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00456E3E mov [esp+0x28], esp
    Push(c, 0x13DDF0u);  // 00456E42 push 0x13DDF0
    Push(c, c.ebx);  // 00456E47 push ebx
    Push(c, c.ebx);  // 00456E48 push ebx
    Push(c, c.ebx);  // 00456E49 push ebx
    Push(c, c.ebx);  // 00456E4A push ebx
    W8(c.esp + 0x6Cu, uint8_t(0x12u));  // 00456E4B mov byte ptr [esp+0x6C], 0x12
    W32(c.eax, c.ecx);  // 00456E50 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00456E57);  // 00456E52 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00456E57 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00456E5A lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456E5E mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456E67);  // 00456E62 call 0x0011D640
    Push(c, 0x7F74ECu);  // 00456E67 push 0x7F74EC
    c.ecx = c.esp + 0x14u;  // 00456E6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456E75);  // 00456E70 call 0x0011EB50
    Push(c, c.ebx);  // 00456E75 push ebx
    c.edx = c.esp + 0x28u;  // 00456E76 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00456E7A push edx
    c.eax = 0xD786B4Cu;  // 00456E7B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00456E80 push eax
    c.eax = c.esp + 0x1Cu;  // 00456E81 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00456E85 push eax
    W8(c.esp + 0x60u, uint8_t(0x13u));  // 00456E86 mov byte ptr [esp+0x60], 0x13
    CallAt(c, 0x0011F5D0, 0x00456E90);  // 00456E8B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00456E90 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00456E93 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456E97 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456EA0);  // 00456E9B call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00456EA0 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00456EA7 jz 0x00456EAE
        c.esi = c.eax + 0x4u;  // 00456EA9 lea esi, [eax+0x04]
        goto loc_00456EB0;  // 00456EAC jmp 0x00456EB0
    }
    c.esi = 0u;  // 00456EAE xor esi, esi
loc_00456EB0:
    Push(c, 0x7F6644u);  // 00456EB0 push 0x7F6644
    c.ecx = c.esp + 0x14u;  // 00456EB5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456EBE);  // 00456EB9 call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 00456EBE movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0xFu;  // 00456EC6 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00456ECA push ecx
    c.edx = c.esp + 0x20u;  // 00456ECB lea edx, [esp+0x20]
    Push(c, c.edx);  // 00456ECF push edx
    c.ecx = c.esp + 0x20u;  // 00456ED0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00456ED4 push ecx
    c.edx = c.esp + 0x20u;  // 00456ED5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00456ED9 push edx
    Push(c, c.eax);  // 00456EDA push eax
    c.eax = c.esp + 0x38u;  // 00456EDB lea eax, [esp+0x38]
    Push(c, c.eax);  // 00456EDF push eax
    Push(c, c.ecx);  // 00456EE0 push ecx
    c.ecx = R32(c.esi);  // 00456EE1 mov ecx, [esi]
    c.eax = c.esp;  // 00456EE3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00456EE5 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00456EE9 push 0x173710
    Push(c, c.ebx);  // 00456EEE push ebx
    Push(c, c.ebx);  // 00456EEF push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00456EF0 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00456EF6 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 00456EFE push ebx
    Push(c, c.ebx);  // 00456EFF push ebx
    W8(c.esp + 0x80u, uint8_t(0x14u));  // 00456F00 mov byte ptr [esp+0x80], 0x14
    W8(c.esp + 0x3Fu, uint8_t((c.ebx & 0xFF)));  // 00456F08 mov byte ptr [esp+0x3F], bl
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00456F0C movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, 0x1u);  // 00456F12 mov dword ptr [esp+0x44], 0x01
    W32(c.eax, c.ecx);  // 00456F1A mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00456F21);  // 00456F1C call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00456F21 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00456F24 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456F28 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456F31);  // 00456F2C call 0x0011D640
    Push(c, 0x7F8A38u);  // 00456F31 push 0x7F8A38
    c.ecx = c.esp + 0x14u;  // 00456F36 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456F3F);  // 00456F3A call 0x0011EB50
    Push(c, c.ebx);  // 00456F3F push ebx
    Push(c, c.ebx);  // 00456F40 push ebx
    Push(c, c.ebx);  // 00456F41 push ebx
    c.edx = c.esp + 0x1Cu;  // 00456F42 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00456F46 push 0xD786B4C
    Push(c, c.edx);  // 00456F4B push edx
    W8(c.esp + 0x64u, uint8_t(0x15u));  // 00456F4C mov byte ptr [esp+0x64], 0x15
    CallAt(c, R32(0x9221C4u), 0x00456F57);  // 00456F51 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00456F57 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00456F5A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00456F5E mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456F60 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456F69);  // 00456F64 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00456F69 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00456F6E push eax
    Push(c, c.ecx);  // 00456F6F push ecx
    c.eax = c.esp;  // 00456F70 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00456F72 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00456F76 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00456F7D);  // 00456F78 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00456F7D add esp, 0x08
    Push(c, 0x7F751Cu);  // 00456F80 push 0x7F751C
    c.ecx = c.esp + 0x14u;  // 00456F85 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456F8E);  // 00456F89 call 0x0011EB50
    Push(c, c.ebx);  // 00456F8E push ebx
    c.ecx = c.esp + 0x28u;  // 00456F8F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00456F93 push ecx
    c.eax = 0xD786B4Cu;  // 00456F94 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00456F99 push eax
    c.edx = c.esp + 0x1Cu;  // 00456F9A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00456F9E push edx
    W8(c.esp + 0x60u, uint8_t(0x16u));  // 00456F9F mov byte ptr [esp+0x60], 0x16
    CallAt(c, 0x0011F5D0, 0x00456FA9);  // 00456FA4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00456FA9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00456FAC lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00456FB0 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00456FB9);  // 00456FB4 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00456FB9 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00456FC0 jz 0x00456FC7
        c.esi = c.eax + 0x4u;  // 00456FC2 lea esi, [eax+0x04]
        goto loc_00456FC9;  // 00456FC5 jmp 0x00456FC9
    }
    c.esi = 0u;  // 00456FC7 xor esi, esi
loc_00456FC9:
    Push(c, 0x7F6644u);  // 00456FC9 push 0x7F6644
    c.ecx = c.esp + 0x14u;  // 00456FCE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00456FD7);  // 00456FD2 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC78u));  // 00456FD7 movss xmm0, dword ptr [0x0083EC78]
    c.ecx = c.esp + 0xFu;  // 00456FDF lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00456FE3 push ecx
    c.edx = c.esp + 0x20u;  // 00456FE4 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00456FE8 push edx
    c.ecx = c.esp + 0x20u;  // 00456FE9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00456FED push ecx
    c.edx = c.esp + 0x20u;  // 00456FEE lea edx, [esp+0x20]
    Push(c, c.edx);  // 00456FF2 push edx
    Push(c, c.eax);  // 00456FF3 push eax
    c.eax = c.esp + 0x38u;  // 00456FF4 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00456FF8 push eax
    Push(c, c.ecx);  // 00456FF9 push ecx
    c.ecx = R32(c.esi);  // 00456FFA mov ecx, [esi]
    c.eax = c.esp;  // 00456FFC mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00456FFE mov [esp+0x3C], esp
    Push(c, 0x1737E0u);  // 00457002 push 0x1737E0
    Push(c, c.ebx);  // 00457007 push ebx
    Push(c, c.ebx);  // 00457008 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00457009 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ED78u));  // 0045700F movss xmm0, dword ptr [0x0083ED78]
    Push(c, c.ebx);  // 00457017 push ebx
    Push(c, c.ebx);  // 00457018 push ebx
    W8(c.esp + 0x80u, uint8_t(0x17u));  // 00457019 mov byte ptr [esp+0x80], 0x17
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 00457021 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00457026 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 0045702C mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 00457030 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00457037);  // 00457032 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00457037 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 0045703A lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0045703E mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00457047);  // 00457042 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00457047 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0045704E jz 0x00457055
        c.ecx = c.eax + 0x4u;  // 00457050 lea ecx, [eax+0x04]
        goto loc_00457057;  // 00457053 jmp 0x00457057
    }
    c.ecx = 0u;  // 00457055 xor ecx, ecx
loc_00457057:
    c.edx = R32(c.ecx);  // 00457057 mov edx, [ecx]
    c.eax = 0xB1F02979u;  // 00457059 mov eax, 0xB1F02979
    Push(c, c.eax);  // 0045705E push eax
    Push(c, c.ecx);  // 0045705F push ecx
    c.eax = c.esp;  // 00457060 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00457062 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00457066 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0045706D);  // 00457068 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0045706D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00457072 add esp, 0x08
    if (c.eax != c.ebx) {  // 00457077 jz 0x0045707E
        c.esi = c.eax + 0x4u;  // 00457079 lea esi, [eax+0x04]
        goto loc_00457080;  // 0045707C jmp 0x00457080
    }
    c.esi = 0u;  // 0045707E xor esi, esi
loc_00457080:
    Push(c, 0x7F74BCu);  // 00457080 push 0x7F74BC
    c.ecx = c.esp + 0x20u;  // 00457085 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0045708E);  // 00457089 call 0x0011EB50
    Push(c, c.eax);  // 0045708E push eax
    Push(c, c.ecx);  // 0045708F push ecx
    c.ecx = R32(c.esi);  // 00457090 mov ecx, [esi]
    c.eax = c.esp;  // 00457092 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00457094 mov [esp+0x28], esp
    Push(c, 0x174F60u);  // 00457098 push 0x174F60
    Push(c, c.ebx);  // 0045709D push ebx
    Push(c, c.ebx);  // 0045709E push ebx
    Push(c, c.ebx);  // 0045709F push ebx
    Push(c, c.ebx);  // 004570A0 push ebx
    W8(c.esp + 0x6Cu, uint8_t(0x18u));  // 004570A1 mov byte ptr [esp+0x6C], 0x18
    W32(c.eax, c.ecx);  // 004570A6 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x004570AD);  // 004570A8 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004570AD add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 004570B0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004570B4 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004570BD);  // 004570B8 call 0x0011D640
    Push(c, 0x7F74ACu);  // 004570BD push 0x7F74AC
    c.ecx = c.esp + 0x14u;  // 004570C2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004570CB);  // 004570C6 call 0x0011EB50
    Push(c, c.ebx);  // 004570CB push ebx
    c.edx = c.esp + 0x28u;  // 004570CC lea edx, [esp+0x28]
    Push(c, c.edx);  // 004570D0 push edx
    c.eax = 0xD786B4Cu;  // 004570D1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004570D6 push eax
    c.eax = c.esp + 0x1Cu;  // 004570D7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004570DB push eax
    W8(c.esp + 0x60u, uint8_t(0x19u));  // 004570DC mov byte ptr [esp+0x60], 0x19
    CallAt(c, 0x0011F5D0, 0x004570E6);  // 004570E1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004570E6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004570E9 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004570ED mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004570F6);  // 004570F1 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004570F6 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 004570FD jz 0x00457104
        c.esi = c.eax + 0x4u;  // 004570FF lea esi, [eax+0x04]
        goto loc_00457106;  // 00457102 jmp 0x00457106
    }
    c.esi = 0u;  // 00457104 xor esi, esi
loc_00457106:
    Push(c, 0x7F6644u);  // 00457106 push 0x7F6644
    c.ecx = c.esp + 0x14u;  // 0045710B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00457114);  // 0045710F call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 00457114 movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0xFu;  // 0045711C lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00457120 push ecx
    c.edx = c.esp + 0x20u;  // 00457121 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00457125 push edx
    c.ecx = c.esp + 0x20u;  // 00457126 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0045712A push ecx
    c.edx = c.esp + 0x20u;  // 0045712B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0045712F push edx
    Push(c, c.eax);  // 00457130 push eax
    c.eax = c.esp + 0x38u;  // 00457131 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00457135 push eax
    Push(c, c.ecx);  // 00457136 push ecx
    c.ecx = R32(c.esi);  // 00457137 mov ecx, [esi]
    c.eax = c.esp;  // 00457139 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0045713B mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 0045713F push 0x173710
    Push(c, c.ebx);  // 00457144 push ebx
    Push(c, c.ebx);  // 00457145 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00457146 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 0045714C movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 00457154 push ebx
    Push(c, c.ebx);  // 00457155 push ebx
    W8(c.esp + 0x80u, uint8_t(0x1Au));  // 00457156 mov byte ptr [esp+0x80], 0x1A
    W8(c.esp + 0x3Fu, uint8_t((c.ebx & 0xFF)));  // 0045715E mov byte ptr [esp+0x3F], bl
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00457162 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 00457168 mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 0045716C mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00457173);  // 0045716E call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00457173 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00457176 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0045717A mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00457183);  // 0045717E call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00457183 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00457189 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 00457191 jz 0x0045719C
        Push(c, c.eax);  // 00457193 push eax
        CallAt(c, 0x002F5E10, 0x00457199);  // 00457194 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00457199 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 0045719C mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 004571A0 pop edi
    c.esi = Pop(c);  // 004571A1 pop esi
    W32(c.fs_base, c.ecx);  // 004571A2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004571A9 pop ebx
    c.esp = c.esp + 0x48u;  // 004571AA add esp, 0x48
    return Ret(c);  // 004571AD ret
}

// BroLvl_prologue_Event1Intro (00457720): calls Mission_Call141890, the script interface's GScr_FindZone ("prologue_cs_intro"), the script interface's GScr_LoadZoneSync, BroLvl_prologue_SwapLodModel (3 times), the script interface's GScr_LoadZoneSync, BroLvl_prologue_Event1JeepAndAA, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event1_aa_1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event1_aa_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's GScr_GetEntArray ("event1_jeep2"), the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event1_jeep2_path"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_AttachPath, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, BroLvl_prologue_PlayerAllowByMode, the script interface's GScr_PlayerTakeAllWeapons, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event1_jeep1_passenger_ai"), ScrField_script_increment, Scr_Wait (2 times), BroLvl_prologue_SwapLodModel, the script interface's GScr_ZoneClearField34; threads of BroLvl_prologue_MapGuys, BroLvl_prologue_Event1Truck, BroLvl_prologue_Event1Drones, BroLvl_prologue_Intro, BroLvl_prologue_Event1Shermans, BroLvl_prologue_Event1Dozer, BroLvl_prologue_StukaDeath, BroLvl_prologue_SpawnEvent1AI; in an SEH frame, its script strings released
void BroLvl_prologue_Event1Intro(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00457720 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921CBCu);  // 00457726 mov ecx, [0x00921CBC]
    Push(c, 0xFFFFFFFFu);  // 0045772C push 0xFFFFFFFF
    Push(c, 0x33DC64u);  // 0045772E push 0x33DC64
    Push(c, c.eax);  // 00457733 push eax
    W32(c.fs_base, c.esp);  // 00457734 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0045773B sub esp, 0x24
    ua = c.ecx;
    Push(c, c.ebx);  // 00457740 push ebx
    Push(c, c.ebp);  // 00457741 push ebp
    Push(c, c.esi);  // 00457742 push esi
    Push(c, c.edi);  // 00457743 push edi
    if (ua != 0) {  // 00457744 jz 0x0045774B
        c.ecx = c.ecx + 0x4u;  // 00457746 add ecx, 0x04
        goto loc_0045774D;  // 00457749 jmp 0x0045774D
    }
    c.ecx = 0u;  // 0045774B xor ecx, ecx
loc_0045774D:
    c.xmm[0] = X86Xmm{};  // 0045774D xorps xmm0, xmm0
    Push(c, c.ecx);  // 00457750 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00457751 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00457755 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00457757 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 0045775A push ecx
    c.eax = c.esp;  // 0045775B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045775D mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00457761 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00457762 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 00457766 mov ecx, [ecx]
    c.eax = c.esp;  // 00457768 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0045776A mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0045776E mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x00457775);  // 00457770 call 0x00148CE0
    c.esp = c.esp + 0xCu;  // 00457775 add esp, 0x0C
    Push(c, 0x7F8AC0u);  // 00457778 push 0x7F8AC0
    c.ecx = c.esp + 0x14u;  // 0045777D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00457786);  // 00457781 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00457786 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0045778A push edx
    W32(c.esp + 0x40u, 0x0u);  // 0045778B mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922494u), 0x00457799);  // 00457793 call [0x00922494]
    c.ecx = R32(0x921CBCu);  // 00457799 mov ecx, [0x00921CBC]
    W32(c.ecx + 0x854u, c.eax);  // 0045779F mov [ecx+0x854], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 004577A5 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 004577A8 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 004577AB lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 004577AF mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x004577B8);  // 004577B3 call 0x0011D640
    c.edx = R32(0x921CBCu);  // 004577B8 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x854u);  // 004577BE mov eax, [edx+0x854]
    Push(c, c.eax);  // 004577C4 push eax
    CallAt(c, R32(0x9224ACu), 0x004577CB);  // 004577C5 call [0x009224AC]
    c.esp = c.esp + 0x4u;  // 004577CB add esp, 0x04
    c.eax = 0xE2DE2626u;  // 004577CE mov eax, 0xE2DE2626
    Push(c, c.eax);  // 004577D3 push eax
    Push(c, c.ecx);  // 004577D4 push ecx
    c.eax = c.esp;  // 004577D5 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004577D7 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 004577DA mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004577DE push ecx
    c.ecx = R32(0x921CBCu);  // 004577DF mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x88Cu);  // 004577E5 mov edx, [ecx+0x88C]
    c.eax = c.esp;  // 004577EB mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004577ED mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 004577F1 mov [eax], edx
    CallAt(c, 0x0043D730, 0x004577F8);  // 004577F3 call 0x0043D730
    c.esp = c.esp + 0xCu;  // 004577F8 add esp, 0x0C
    c.eax = 0xE2DE2626u;  // 004577FB mov eax, 0xE2DE2626
    Push(c, c.eax);  // 00457800 push eax
    Push(c, c.ecx);  // 00457801 push ecx
    c.eax = c.esp;  // 00457802 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00457804 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 00457807 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0045780B push ecx
    c.ecx = R32(0x921CBCu);  // 0045780C mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00457812 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00457818 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0045781A mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0045781E mov [eax], edx
    CallAt(c, 0x0043D730, 0x00457825);  // 00457820 call 0x0043D730
    c.esp = c.esp + 0xCu;  // 00457825 add esp, 0x0C
    c.eax = 0xE2DE2626u;  // 00457828 mov eax, 0xE2DE2626
    Push(c, c.eax);  // 0045782D push eax
    Push(c, c.ecx);  // 0045782E push ecx
    c.eax = c.esp;  // 0045782F mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00457831 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 00457834 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00457838 push ecx
    c.ecx = R32(0x921CBCu);  // 00457839 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 0045783F mov edx, [ecx+0x840]
    c.eax = c.esp;  // 00457845 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00457847 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0045784B mov [eax], edx
    CallAt(c, 0x0043D730, 0x00457852);  // 0045784D call 0x0043D730
    c.eax = R32(0x921CBCu);  // 00457852 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x894u);  // 00457857 mov eax, [eax+0x894]
    Push(c, c.eax);  // 0045785D push eax
    CallAt(c, R32(0x9224ACu), 0x00457864);  // 0045785E call [0x009224AC]
    c.esp = c.esp + 0x10u;  // 00457864 add esp, 0x10
    CallAt(c, 0x00432200, 0x0045786C);  // 00457867 call 0x00432200
    c.eax = R32(0x921CBCu);  // 0045786C mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00457873 jz 0x0045787A
        c.eax = c.eax + 0x4u;  // 00457875 add eax, 0x04
        goto loc_0045787C;  // 00457878 jmp 0x0045787C
    }
    c.eax = 0u;  // 0045787A xor eax, eax
loc_0045787C:
    c.esi = R32(c.eax);  // 0045787C mov esi, [eax]
    Push(c, 0xCu);  // 0045787E push 0x0C
    CallAt(c, R32(0x922928u), 0x00457886);  // 00457880 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457886 add esp, 0x04
    if (c.eax != 0) {  // 0045788B jz 0x0045789F
        W32(c.eax, 0x7F5BA0u);  // 0045788D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x429940u);  // 00457893 mov dword ptr [eax+0x04], 0x429940
        W32(c.eax + 0x8u, c.esi);  // 0045789A mov [eax+0x08], esi
        goto loc_004578A1;  // 0045789D jmp 0x004578A1
    }
    c.eax = 0u;  // 0045789F xor eax, eax
loc_004578A1:
    Push(c, 0x0u);  // 004578A1 push 0x00
    Push(c, c.eax);  // 004578A3 push eax
    Push(c, c.esi);  // 004578A4 push esi
    Push(c, 0x0u);  // 004578A5 push 0x00
    Push(c, 0x0u);  // 004578A7 push 0x00
    Push(c, 0x0u);  // 004578A9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004578B1);  // 004578AB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004578B1 add esp, 0x18
    Push(c, 0x7F65D8u);  // 004578B4 push 0x7F65D8
    c.ecx = c.esp + 0x14u;  // 004578B9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004578C2);  // 004578BD call 0x0011EB50
    Push(c, 0x0u);  // 004578C2 push 0x00
    Push(c, 0x0u);  // 004578C4 push 0x00
    Push(c, 0x0u);  // 004578C6 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004578C8 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004578CC push 0xD786B4C
    Push(c, c.ecx);  // 004578D1 push ecx
    W32(c.esp + 0x50u, 0x1u);  // 004578D2 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x004578E0);  // 004578DA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004578E0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004578E3 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004578E7 mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 004578E9 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x004578F2);  // 004578ED call 0x0011D640
    LoadSS(c, 0, R32(0x83EBA8u));  // 004578F2 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004578FA movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00457900 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x18u);  // 00457908 push 0x18
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0045790A movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00457916);  // 00457910 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457916 add esp, 0x04
    ua = c.eax;
    c.ebx = 0x430370u;  // 0045791B mov ebx, 0x430370
    c.ebp = 0x1F4u;  // 00457920 mov ebp, 0x1F4
    if (ua != 0) {  // 00457925 jz 0x00457946
        c.edx = R32(c.esp + 0x14u);  // 00457927 mov edx, [esp+0x14]
        c.ecx = R32(c.esp + 0x10u);  // 0045792B mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A04u);  // 0045792F mov dword ptr [eax], 0x7F4A04
        W32(c.eax + 0x4u, c.ebx);  // 00457935 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00457938 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0045793B mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 0045793E mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 00457941 mov [eax+0x14], ecx
        goto loc_00457948;  // 00457944 jmp 0x00457948
    }
    c.eax = 0u;  // 00457946 xor eax, eax
loc_00457948:
    Push(c, 0x0u);  // 00457948 push 0x00
    Push(c, c.eax);  // 0045794A push eax
    Push(c, c.esi);  // 0045794B push esi
    Push(c, 0x0u);  // 0045794C push 0x00
    Push(c, 0x0u);  // 0045794E push 0x00
    Push(c, 0x0u);  // 00457950 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457958);  // 00457952 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00457958 add esp, 0x18
    Push(c, 0x7F65C0u);  // 0045795B push 0x7F65C0
    c.ecx = c.esp + 0x14u;  // 00457960 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00457969);  // 00457964 call 0x0011EB50
    Push(c, 0x0u);  // 00457969 push 0x00
    Push(c, 0x0u);  // 0045796B push 0x00
    Push(c, 0x0u);  // 0045796D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0045796F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00457973 push 0xD786B4C
    Push(c, c.edx);  // 00457978 push edx
    W32(c.esp + 0x50u, 0x2u);  // 00457979 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x00457987);  // 00457981 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00457987 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0045798A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0045798E mov edi, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00457990 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0045799D);  // 00457998 call 0x0011D640
    LoadSS(c, 0, R32(0x83EB20u));  // 0045799D movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004579A5 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 004579AB movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x18u);  // 004579B3 push 0x18
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004579B5 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x004579C1);  // 004579BB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004579C1 add esp, 0x04
    if (c.eax != 0) {  // 004579C6 jz 0x004579E7
        c.ecx = R32(c.esp + 0x14u);  // 004579C8 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x10u);  // 004579CC mov edx, [esp+0x10]
        W32(c.eax, 0x7F4A04u);  // 004579D0 mov dword ptr [eax], 0x7F4A04
        W32(c.eax + 0x4u, c.ebx);  // 004579D6 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 004579D9 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 004579DC mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ecx);  // 004579DF mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 004579E2 mov [eax+0x14], edx
        goto loc_004579E9;  // 004579E5 jmp 0x004579E9
    }
    c.eax = 0u;  // 004579E7 xor eax, eax
loc_004579E9:
    Push(c, 0x0u);  // 004579E9 push 0x00
    Push(c, c.eax);  // 004579EB push eax
    Push(c, c.edi);  // 004579EC push edi
    Push(c, 0x0u);  // 004579ED push 0x00
    Push(c, 0x0u);  // 004579EF push 0x00
    Push(c, 0x0u);  // 004579F1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004579F9);  // 004579F3 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004579F9 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004579FE add esp, 0x18
    if (c.eax != 0) {  // 00457A03 jz 0x00457A0A
        c.eax = c.eax + 0x4u;  // 00457A05 add eax, 0x04
        goto loc_00457A0C;  // 00457A08 jmp 0x00457A0C
    }
    c.eax = 0u;  // 00457A0A xor eax, eax
loc_00457A0C:
    c.ebp = R32(c.eax);  // 00457A0C mov ebp, [eax]
    Push(c, 0x14u);  // 00457A0E push 0x14
    CallAt(c, R32(0x922928u), 0x00457A16);  // 00457A10 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457A16 add esp, 0x04
    if (c.eax != 0) {  // 00457A1B jz 0x00457A35
        W32(c.eax, 0x7F4A10u);  // 00457A1D mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x450A00u);  // 00457A23 mov dword ptr [eax+0x04], 0x450A00
        W32(c.eax + 0x8u, c.ebp);  // 00457A2A mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.esi);  // 00457A2D mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edi);  // 00457A30 mov [eax+0x10], edi
        goto loc_00457A37;  // 00457A33 jmp 0x00457A37
    }
    c.eax = 0u;  // 00457A35 xor eax, eax
loc_00457A37:
    Push(c, 0x0u);  // 00457A37 push 0x00
    Push(c, c.eax);  // 00457A39 push eax
    Push(c, c.ebp);  // 00457A3A push ebp
    Push(c, 0x0u);  // 00457A3B push 0x00
    Push(c, 0x0u);  // 00457A3D push 0x00
    Push(c, 0x0u);  // 00457A3F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457A47);  // 00457A41 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00457A47 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00457A4C add esp, 0x18
    if (c.eax != 0) {  // 00457A51 jz 0x00457A58
        c.eax = c.eax + 0x4u;  // 00457A53 add eax, 0x04
        goto loc_00457A5A;  // 00457A56 jmp 0x00457A5A
    }
    c.eax = 0u;  // 00457A58 xor eax, eax
loc_00457A5A:
    c.esi = R32(c.eax);  // 00457A5A mov esi, [eax]
    Push(c, 0xCu);  // 00457A5C push 0x0C
    CallAt(c, R32(0x922928u), 0x00457A64);  // 00457A5E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457A64 add esp, 0x04
    if (c.eax != 0) {  // 00457A69 jz 0x00457A7D
        W32(c.eax, 0x7F5BA0u);  // 00457A6B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x450700u);  // 00457A71 mov dword ptr [eax+0x04], 0x450700
        W32(c.eax + 0x8u, c.esi);  // 00457A78 mov [eax+0x08], esi
        goto loc_00457A7F;  // 00457A7B jmp 0x00457A7F
    }
    c.eax = 0u;  // 00457A7D xor eax, eax
loc_00457A7F:
    Push(c, 0x0u);  // 00457A7F push 0x00
    Push(c, c.eax);  // 00457A81 push eax
    Push(c, c.esi);  // 00457A82 push esi
    Push(c, 0x0u);  // 00457A83 push 0x00
    Push(c, 0x0u);  // 00457A85 push 0x00
    Push(c, 0x0u);  // 00457A87 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457A8F);  // 00457A89 call [0x0092216C]
    Push(c, 0x0u);  // 00457A8F push 0x00
    CallAt(c, 0x0011E540, 0x00457A96);  // 00457A91 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 00457A96 add esp, 0x1C
    Push(c, 0x7F6678u);  // 00457A99 push 0x7F6678
    c.ecx = c.esp + 0x14u;  // 00457A9E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00457AA7);  // 00457AA2 call 0x0011EB50
    Push(c, 0x0u);  // 00457AA7 push 0x00
    Push(c, 0x0u);  // 00457AA9 push 0x00
    Push(c, 0x0u);  // 00457AAB push 0x00
    c.eax = c.esp + 0x1Cu;  // 00457AAD lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00457AB1 push 0xD786B4C
    Push(c, c.eax);  // 00457AB6 push eax
    W32(c.esp + 0x50u, 0x3u);  // 00457AB7 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221C4u), 0x00457AC5);  // 00457ABF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00457AC5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00457AC8 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00457ACC mov esi, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00457ACE mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00457ADB);  // 00457AD6 call 0x0011D640
    Push(c, 0x3E8u);  // 00457ADB push 0x3E8
    Push(c, c.esi);  // 00457AE0 push esi
    CallAt(c, R32(0x922B94u), 0x00457AE7);  // 00457AE1 call [0x00922B94]
    Push(c, 0x10u);  // 00457AE7 push 0x10
    CallAt(c, R32(0x922928u), 0x00457AEF);  // 00457AE9 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00457AEF add esp, 0x0C
    if (c.eax != 0) {  // 00457AF4 jz 0x00457B0F
        W32(c.eax, 0x7F4A1Cu);  // 00457AF6 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4263F0u);  // 00457AFC mov dword ptr [eax+0x04], 0x4263F0
        W32(c.eax + 0x8u, c.esi);  // 00457B03 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x186A0u);  // 00457B06 mov dword ptr [eax+0x0C], 0x186A0
        goto loc_00457B11;  // 00457B0D jmp 0x00457B11
    }
    c.eax = 0u;  // 00457B0F xor eax, eax
loc_00457B11:
    Push(c, 0x0u);  // 00457B11 push 0x00
    Push(c, c.eax);  // 00457B13 push eax
    Push(c, c.esi);  // 00457B14 push esi
    Push(c, 0x0u);  // 00457B15 push 0x00
    Push(c, 0x0u);  // 00457B17 push 0x00
    Push(c, 0x0u);  // 00457B19 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457B21);  // 00457B1B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00457B21 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00457B24 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00457B29 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00457B32);  // 00457B2D call 0x0011EB50
    c.ebx = 0x4u;  // 00457B32 mov ebx, 0x04
    Push(c, 0x7F8AACu);  // 00457B37 push 0x7F8AAC
    c.ecx = c.esp + 0x14u;  // 00457B3C lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebx);  // 00457B40 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x00457B49);  // 00457B44 call 0x0011EB50
    Push(c, 0x0u);  // 00457B49 push 0x00
    Push(c, 0x0u);  // 00457B4B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00457B4D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00457B51 push ecx
    c.edx = c.esp + 0x1Cu;  // 00457B52 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00457B56 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 00457B57 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221D0u), 0x00457B62);  // 00457B5C call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00457B62 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00457B65 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00457B69 mov [esp+0x18], eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00457B6D mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00457B76);  // 00457B71 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00457B76 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 00457B79 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 00457B7D mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00457B86);  // 00457B81 call 0x0011D640
    Push(c, c.esi);  // 00457B86 push esi
    CallAt(c, 0x0011DB20, 0x00457B8C);  // 00457B87 call 0x0011DB20
    c.edi = c.eax;  // 00457B8C mov edi, eax
    c.esp = c.esp + 0x4u;  // 00457B8E add esp, 0x04
    if (c.edi == 0) {  // 00457B93 jnz 0x00457B9A
        c.edi = 0x922E94u;  // 00457B95 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00457B9A push 0xFD2768EA
    c.ecx = c.edi;  // 00457B9F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00457BA6);  // 00457BA1 call 0x0011DB70
    if (c.eax == 0) {  // 00457BA8 jnz 0x00457BB7
        Push(c, c.ebx);  // 00457BAA push ebx
        Push(c, 0xFD2768EAu);  // 00457BAB push 0xFD2768EA
        c.ecx = c.edi;  // 00457BB0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00457BB7);  // 00457BB2 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x18u);  // 00457BB7 mov ecx, [esp+0x18]
    c.edx = c.esp + 0x18u;  // 00457BBB lea edx, [esp+0x18]
    Push(c, c.edx);  // 00457BBF push edx
    Push(c, c.esi);  // 00457BC0 push esi
    W32(c.eax, c.ecx);  // 00457BC1 mov [eax], ecx
    CallAt(c, R32(0x92287Cu), 0x00457BC9);  // 00457BC3 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 00457BC9 add esp, 0x08
    Push(c, 0x83AB88u);  // 00457BCC push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00457BD1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00457BDA);  // 00457BD5 call 0x0011EB50
    c.eax = R32(0x921CD0u);  // 00457BDA mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00457BDF push eax
    c.ecx = c.esp + 0x2Cu;  // 00457BE0 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00457BE4 push ecx
    W32(c.esp + 0x44u, 0x6u);  // 00457BE5 mov dword ptr [esp+0x44], 0x06
    CallAt(c, R32(0x922B20u), 0x00457BF3);  // 00457BED call [0x00922B20]
    c.edx = R32(c.eax);  // 00457BF3 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00457BF5 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 00457BF9 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 00457BFC mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00457C00 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00457C03 push 0x00
    c.eax = c.esp + 0x28u;  // 00457C05 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00457C09 push eax
    c.ecx = c.esp + 0x24u;  // 00457C0A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00457C0E push ecx
    W32(c.esp + 0x38u, c.edx);  // 00457C0F mov [esp+0x38], edx
    CallAt(c, R32(0x9222F0u), 0x00457C19);  // 00457C13 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00457C19 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00457C1C lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00457C20 mov edi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 00457C22 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00457C2B);  // 00457C26 call 0x0011D640
    c.edx = R32(0x921CD0u);  // 00457C2B mov edx, [0x00921CD0]
    Push(c, c.edi);  // 00457C31 push edi
    Push(c, c.edx);  // 00457C32 push edx
    CallAt(c, R32(0x9224FCu), 0x00457C39);  // 00457C33 call [0x009224FC]
    c.eax = c.esp + 0x30u;  // 00457C39 lea eax, [esp+0x30]
    Push(c, c.edi);  // 00457C3D push edi
    Push(c, c.eax);  // 00457C3E push eax
    CallAt(c, R32(0x922B20u), 0x00457C45);  // 00457C3F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00457C45 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00457C47 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00457C4A mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 00457C4D mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00457C51 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 00457C57 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00457C5B movss xmm1, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 00457C61 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00457C65 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED78u));  // 00457C6B addss xmm0, [0x0083ED78]
    c.esp = c.esp + 0x4u;  // 00457C73 add esp, 0x04
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00457C76 movss [esp+0x28], xmm2
    c.edx = R32(c.esp + 0x28u);  // 00457C7C mov edx, [esp+0x28]
    c.ecx = c.esp;  // 00457C80 mov ecx, esp
    W32(c.ecx, c.edx);  // 00457C82 mov [ecx], edx
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00457C84 movss [esp+0x2C], xmm1
    c.eax = R32(c.esp + 0x2Cu);  // 00457C8A mov eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00457C8E movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 00457C94 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 00457C98 mov [ecx+0x04], eax
    Push(c, c.edi);  // 00457C9B push edi
    W32(c.ecx + 0x8u, c.edx);  // 00457C9C mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00457CA5);  // 00457C9F call [0x00922B24]
    c.eax = R32(0x921CBCu);  // 00457CA5 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 00457CAA add esp, 0x10
    if (c.eax != 0) {  // 00457CAF jz 0x00457CB6
        c.ecx = c.eax + 0x4u;  // 00457CB1 lea ecx, [eax+0x04]
        goto loc_00457CB8;  // 00457CB4 jmp 0x00457CB8
    }
    c.ecx = 0u;  // 00457CB6 xor ecx, ecx
loc_00457CB8:
    c.eax = 0xC0D4BA61u;  // 00457CB8 mov eax, 0xC0D4BA61
    Push(c, c.eax);  // 00457CBD push eax
    Push(c, c.ecx);  // 00457CBE push ecx
    c.ecx = R32(c.ecx);  // 00457CBF mov ecx, [ecx]
    c.eax = c.esp;  // 00457CC1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00457CC3 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00457CC7 mov [eax], ecx
    CallAt(c, 0x0041F1A0, 0x00457CCE);  // 00457CC9 call 0x0041F1A0
    c.edx = R32(0x921CD0u);  // 00457CCE mov edx, [0x00921CD0]
    Push(c, c.edx);  // 00457CD4 push edx
    CallAt(c, R32(0x9227D0u), 0x00457CDB);  // 00457CD5 call [0x009227D0]
    c.eax = R32(0x921CBCu);  // 00457CDB mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00457CE0 add esp, 0x0C
    if (c.eax != 0) {  // 00457CE5 jz 0x00457CEC
        c.eax = c.eax + 0x4u;  // 00457CE7 add eax, 0x04
        goto loc_00457CEE;  // 00457CEA jmp 0x00457CEE
    }
    c.eax = 0u;  // 00457CEC xor eax, eax
loc_00457CEE:
    c.esi = R32(c.eax);  // 00457CEE mov esi, [eax]
    Push(c, 0xCu);  // 00457CF0 push 0x0C
    CallAt(c, R32(0x922928u), 0x00457CF8);  // 00457CF2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457CF8 add esp, 0x04
    if (c.eax != 0) {  // 00457CFD jz 0x00457D11
        W32(c.eax, 0x7F5BA0u);  // 00457CFF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4566A0u);  // 00457D05 mov dword ptr [eax+0x04], 0x4566A0
        W32(c.eax + 0x8u, c.esi);  // 00457D0C mov [eax+0x08], esi
        goto loc_00457D13;  // 00457D0F jmp 0x00457D13
    }
    c.eax = 0u;  // 00457D11 xor eax, eax
loc_00457D13:
    Push(c, 0x0u);  // 00457D13 push 0x00
    Push(c, c.eax);  // 00457D15 push eax
    Push(c, c.esi);  // 00457D16 push esi
    Push(c, 0x0u);  // 00457D17 push 0x00
    Push(c, 0x0u);  // 00457D19 push 0x00
    Push(c, 0x0u);  // 00457D1B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457D23);  // 00457D1D call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00457D23 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00457D28 add esp, 0x18
    if (c.eax != 0) {  // 00457D2D jz 0x00457D34
        c.eax = c.eax + 0x4u;  // 00457D2F add eax, 0x04
        goto loc_00457D36;  // 00457D32 jmp 0x00457D36
    }
    c.eax = 0u;  // 00457D34 xor eax, eax
loc_00457D36:
    c.esi = R32(c.eax);  // 00457D36 mov esi, [eax]
    Push(c, 0xCu);  // 00457D38 push 0x0C
    CallAt(c, R32(0x922928u), 0x00457D40);  // 00457D3A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457D40 add esp, 0x04
    if (c.eax != 0) {  // 00457D45 jz 0x00457D59
        W32(c.eax, 0x7F5BA0u);  // 00457D47 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x453450u);  // 00457D4D mov dword ptr [eax+0x04], 0x453450
        W32(c.eax + 0x8u, c.esi);  // 00457D54 mov [eax+0x08], esi
        goto loc_00457D5B;  // 00457D57 jmp 0x00457D5B
    }
    c.eax = 0u;  // 00457D59 xor eax, eax
loc_00457D5B:
    Push(c, 0x0u);  // 00457D5B push 0x00
    Push(c, c.eax);  // 00457D5D push eax
    Push(c, c.esi);  // 00457D5E push esi
    Push(c, 0x0u);  // 00457D5F push 0x00
    Push(c, 0x0u);  // 00457D61 push 0x00
    Push(c, 0x0u);  // 00457D63 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457D6B);  // 00457D65 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00457D6B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00457D70 add esp, 0x18
    if (c.eax != 0) {  // 00457D75 jz 0x00457D7C
        c.eax = c.eax + 0x4u;  // 00457D77 add eax, 0x04
        goto loc_00457D7E;  // 00457D7A jmp 0x00457D7E
    }
    c.eax = 0u;  // 00457D7C xor eax, eax
loc_00457D7E:
    c.esi = R32(c.eax);  // 00457D7E mov esi, [eax]
    Push(c, 0xCu);  // 00457D80 push 0x0C
    CallAt(c, R32(0x922928u), 0x00457D88);  // 00457D82 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457D88 add esp, 0x04
    if (c.eax != 0) {  // 00457D8D jz 0x00457DA1
        W32(c.eax, 0x7F5BA0u);  // 00457D8F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x44DA60u);  // 00457D95 mov dword ptr [eax+0x04], 0x44DA60
        W32(c.eax + 0x8u, c.esi);  // 00457D9C mov [eax+0x08], esi
        goto loc_00457DA3;  // 00457D9F jmp 0x00457DA3
    }
    c.eax = 0u;  // 00457DA1 xor eax, eax
loc_00457DA3:
    Push(c, 0x0u);  // 00457DA3 push 0x00
    Push(c, c.eax);  // 00457DA5 push eax
    Push(c, c.esi);  // 00457DA6 push esi
    Push(c, 0x0u);  // 00457DA7 push 0x00
    Push(c, 0x0u);  // 00457DA9 push 0x00
    Push(c, 0x0u);  // 00457DAB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457DB3);  // 00457DAD call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00457DB3 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00457DB8 add esp, 0x18
    if (c.eax != 0) {  // 00457DBD jz 0x00457DC4
        c.eax = c.eax + 0x4u;  // 00457DBF add eax, 0x04
        goto loc_00457DC6;  // 00457DC2 jmp 0x00457DC6
    }
    c.eax = 0u;  // 00457DC4 xor eax, eax
loc_00457DC6:
    c.esi = R32(c.eax);  // 00457DC6 mov esi, [eax]
    Push(c, 0xCu);  // 00457DC8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00457DD0);  // 00457DCA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457DD0 add esp, 0x04
    if (c.eax != 0) {  // 00457DD5 jz 0x00457DE9
        W32(c.eax, 0x7F5BA0u);  // 00457DD7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x44D390u);  // 00457DDD mov dword ptr [eax+0x04], 0x44D390
        W32(c.eax + 0x8u, c.esi);  // 00457DE4 mov [eax+0x08], esi
        goto loc_00457DEB;  // 00457DE7 jmp 0x00457DEB
    }
    c.eax = 0u;  // 00457DE9 xor eax, eax
loc_00457DEB:
    Push(c, 0x0u);  // 00457DEB push 0x00
    Push(c, c.eax);  // 00457DED push eax
    Push(c, c.esi);  // 00457DEE push esi
    Push(c, 0x0u);  // 00457DEF push 0x00
    Push(c, 0x0u);  // 00457DF1 push 0x00
    Push(c, 0x0u);  // 00457DF3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457DFB);  // 00457DF5 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00457DFB mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00457E00 add esp, 0x18
    if (c.eax != 0) {  // 00457E05 jz 0x00457E0C
        c.ecx = c.eax + 0x4u;  // 00457E07 lea ecx, [eax+0x04]
        goto loc_00457E0E;  // 00457E0A jmp 0x00457E0E
    }
    c.ecx = 0u;  // 00457E0C xor ecx, ecx
loc_00457E0E:
    c.eax = 0x5BCEFC19u;  // 00457E0E mov eax, 0x5BCEFC19
    Push(c, c.eax);  // 00457E13 push eax
    Push(c, c.ecx);  // 00457E14 push ecx
    c.ecx = R32(c.ecx);  // 00457E15 mov ecx, [ecx]
    c.eax = c.esp;  // 00457E17 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00457E19 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00457E1D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00457E24);  // 00457E1F call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00457E24 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00457E29 add esp, 0x08
    if (c.eax != 0) {  // 00457E2E jz 0x00457E35
        c.eax = c.eax + 0x4u;  // 00457E30 add eax, 0x04
        goto loc_00457E37;  // 00457E33 jmp 0x00457E37
    }
    c.eax = 0u;  // 00457E35 xor eax, eax
loc_00457E37:
    c.esi = R32(c.eax);  // 00457E37 mov esi, [eax]
    Push(c, 0xCu);  // 00457E39 push 0x0C
    CallAt(c, R32(0x922928u), 0x00457E41);  // 00457E3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457E41 add esp, 0x04
    if (c.eax != 0) {  // 00457E46 jz 0x00457E5A
        W32(c.eax, 0x7F5BA0u);  // 00457E48 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x432EC0u);  // 00457E4E mov dword ptr [eax+0x04], 0x432EC0
        W32(c.eax + 0x8u, c.esi);  // 00457E55 mov [eax+0x08], esi
        goto loc_00457E5C;  // 00457E58 jmp 0x00457E5C
    }
    c.eax = 0u;  // 00457E5A xor eax, eax
loc_00457E5C:
    Push(c, 0x0u);  // 00457E5C push 0x00
    Push(c, c.eax);  // 00457E5E push eax
    Push(c, c.esi);  // 00457E5F push esi
    Push(c, 0x0u);  // 00457E60 push 0x00
    Push(c, 0x0u);  // 00457E62 push 0x00
    Push(c, 0x0u);  // 00457E64 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457E6C);  // 00457E66 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00457E6C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00457E71 add esp, 0x18
    if (c.eax != 0) {  // 00457E76 jz 0x00457E7D
        c.eax = c.eax + 0x4u;  // 00457E78 add eax, 0x04
        goto loc_00457E7F;  // 00457E7B jmp 0x00457E7F
    }
    c.eax = 0u;  // 00457E7D xor eax, eax
loc_00457E7F:
    c.esi = R32(c.eax);  // 00457E7F mov esi, [eax]
    Push(c, 0xCu);  // 00457E81 push 0x0C
    CallAt(c, R32(0x922928u), 0x00457E89);  // 00457E83 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457E89 add esp, 0x04
    if (c.eax != 0) {  // 00457E8E jz 0x00457EA2
        W32(c.eax, 0x7F5BA0u);  // 00457E90 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x429C20u);  // 00457E96 mov dword ptr [eax+0x04], 0x429C20
        W32(c.eax + 0x8u, c.esi);  // 00457E9D mov [eax+0x08], esi
        goto loc_00457EA4;  // 00457EA0 jmp 0x00457EA4
    }
    c.eax = 0u;  // 00457EA2 xor eax, eax
loc_00457EA4:
    Push(c, 0x0u);  // 00457EA4 push 0x00
    Push(c, c.eax);  // 00457EA6 push eax
    Push(c, c.esi);  // 00457EA7 push esi
    Push(c, 0x0u);  // 00457EA8 push 0x00
    Push(c, 0x0u);  // 00457EAA push 0x00
    Push(c, 0x0u);  // 00457EAC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457EB4);  // 00457EAE call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00457EB4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00457EB9 add esp, 0x18
    if (c.eax != 0) {  // 00457EBE jz 0x00457EC5
        c.eax = c.eax + 0x4u;  // 00457EC0 add eax, 0x04
        goto loc_00457EC7;  // 00457EC3 jmp 0x00457EC7
    }
    c.eax = 0u;  // 00457EC5 xor eax, eax
loc_00457EC7:
    c.esi = R32(c.eax);  // 00457EC7 mov esi, [eax]
    Push(c, 0x10u);  // 00457EC9 push 0x10
    CallAt(c, R32(0x922928u), 0x00457ED1);  // 00457ECB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457ED1 add esp, 0x04
    if (c.eax != 0) {  // 00457ED6 jz 0x00457EED
        W32(c.eax, 0x7F4A28u);  // 00457ED8 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x453F40u);  // 00457EDE mov dword ptr [eax+0x04], 0x453F40
        W32(c.eax + 0x8u, c.esi);  // 00457EE5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00457EE8 mov [eax+0x0C], edi
        goto loc_00457EEF;  // 00457EEB jmp 0x00457EEF
    }
    c.eax = 0u;  // 00457EED xor eax, eax
loc_00457EEF:
    Push(c, 0x0u);  // 00457EEF push 0x00
    Push(c, c.eax);  // 00457EF1 push eax
    Push(c, c.esi);  // 00457EF2 push esi
    Push(c, 0x0u);  // 00457EF3 push 0x00
    Push(c, 0x0u);  // 00457EF5 push 0x00
    Push(c, 0x0u);  // 00457EF7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457EFF);  // 00457EF9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00457EFF add esp, 0x18
    Push(c, 0x7F6688u);  // 00457F02 push 0x7F6688
    c.ecx = c.esp + 0x18u;  // 00457F07 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00457F10);  // 00457F0B call 0x0011EB50
    Push(c, 0x0u);  // 00457F10 push 0x00
    Push(c, 0x0u);  // 00457F12 push 0x00
    Push(c, 0x0u);  // 00457F14 push 0x00
    c.edx = c.esp + 0x20u;  // 00457F16 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00457F1A push 0xD786B4C
    Push(c, c.edx);  // 00457F1F push edx
    W32(c.esp + 0x50u, 0x7u);  // 00457F20 mov dword ptr [esp+0x50], 0x07
    CallAt(c, R32(0x9221C4u), 0x00457F2E);  // 00457F28 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00457F2E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00457F31 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00457F35 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 00457F37 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00457F40);  // 00457F3B call 0x0011D640
loc_00457F40:
    Push(c, c.ecx);  // 00457F40 push ecx
    c.eax = c.esp;  // 00457F41 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00457F43 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00457F47 mov [eax], esi
    CallAt(c, 0x0018E320, 0x00457F4E);  // 00457F49 call 0x0018E320
    c.ecx = R32(c.eax);  // 00457F4E mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00457F50 add esp, 0x04
    ua = c.ecx;
    Push(c, 0x3DCCCCCDu);  // 00457F55 push 0x3DCCCCCD
    if (ua == 0) {  // 00457F5A jnz 0x00457F66
        CallAt(c, 0x0011E4F0, 0x00457F61);  // 00457F5C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00457F61 add esp, 0x04
        goto loc_00457F40;  // 00457F64 jmp 0x00457F40
    }
    CallAt(c, 0x0011E4F0, 0x00457F6B);  // 00457F66 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00457F6B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00457F70 add esp, 0x04
    if (c.eax != 0) {  // 00457F75 jz 0x00457F7C
        c.eax = c.eax + 0x4u;  // 00457F77 add eax, 0x04
        goto loc_00457F7E;  // 00457F7A jmp 0x00457F7E
    }
    c.eax = 0u;  // 00457F7C xor eax, eax
loc_00457F7E:
    c.ecx = R32(0x922EB4u);  // 00457F7E mov ecx, [0x00922EB4]
    c.eax = R32(c.eax);  // 00457F84 mov eax, [eax]
    Push(c, c.ecx);  // 00457F86 push ecx
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00457F87 mov byte ptr [esp+0x18], 0x00
    c.edx = R32(c.esp + 0x18u);  // 00457F8C mov edx, [esp+0x18]
    Push(c, c.edx);  // 00457F90 push edx
    Push(c, c.ecx);  // 00457F91 push ecx
    c.ecx = c.esp;  // 00457F92 mov ecx, esp
    W32(c.ecx, c.eax);  // 00457F94 mov [ecx], eax
    CallAt(c, 0x0043D730, 0x00457F9B);  // 00457F96 call 0x0043D730
    c.eax = R32(0x921CBCu);  // 00457F9B mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x854u);  // 00457FA0 mov ecx, [eax+0x854]
    Push(c, c.ecx);  // 00457FA6 push ecx
    CallAt(c, R32(0x9224A8u), 0x00457FAD);  // 00457FA7 call [0x009224A8]
    c.ecx = R32(c.esp + 0x44u);  // 00457FAD mov ecx, [esp+0x44]
    c.esp = c.esp + 0x10u;  // 00457FB1 add esp, 0x10
    c.edi = Pop(c);  // 00457FB4 pop edi
    c.esi = Pop(c);  // 00457FB5 pop esi
    c.ebp = Pop(c);  // 00457FB6 pop ebp
    W32(c.fs_base, c.ecx);  // 00457FB7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00457FBE pop ebx
    c.esp = c.esp + 0x30u;  // 00457FBF add esp, 0x30
    return Ret(c);  // 00457FC2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00427D50) { decomp::BroLvl_prologue_TankTurretFire(ctx); }
DECOMP_FUNC(0042AF40) { decomp::BroLvl_prologue_Event2Battle(ctx); }
DECOMP_FUNC(00434FB0) { decomp::BroLvl_prologue_Event4TigerChargers(ctx); }
DECOMP_FUNC(0043C390) { decomp::BroLvl_prologue_DynArray_Reserve12_PROLOGUE_DynArray_ResizeInt_PROLOGUE(ctx); }
DECOMP_FUNC(00449F80) { decomp::BroLvl_prologue_Event2To4Flow(ctx); }
DECOMP_FUNC(0044E120) { decomp::BroLvl_prologue_SpawnVehicleDrone(ctx); }
DECOMP_FUNC(00454E4F) { decomp::BroLvl_prologue_DynArray_Reserve12_PROLOGUE_CallThread_ent_arrvec_hash_hash_PROLOGUE_artillery_water(ctx); }
DECOMP_FUNC(004566A0) { decomp::BroLvl_prologue_Event1Drones(ctx); }
DECOMP_FUNC(00457720) { decomp::BroLvl_prologue_Event1Intro(ctx); }
