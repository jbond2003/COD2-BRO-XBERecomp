// script / BUCHHOLZ mission section, agent 2 round 43: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_buchholz_EndOn_triggeredthink_IsDefined (00773CD0): calls the script interface's Scr_EndOn, ScrField_triggeredthink_IsDefined, Scr_WaitTill, BroLvl_buchholz_Key4CED49F6CheckB, BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0, ScrField_Slot_4CED49F6 (2 times), the script interface's Scr_RandomIntRange, DynArray_Resize, ScrField_script_accuracy_IsDefined, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, ScrField_script_accuracy, the script interface's Scr_Abs, the script interface's Scr_RandomFloat (3 times), the script interface's GScr_Vehicle_SetTurretTargetEnt, ScrField_Default_4D917BA7, Scr_StartThreadFunctor1, BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0, ScrField_Default_4D917BA7, Scr_Wait, the script interface's Scr_QueueNotify, ScrField_Default_4D917BA7, BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0, the script interface's GScr_Vehicle_ClearTurretTarget, the script interface's GScr_GetTime (2 times), BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0, Scr_Wait, BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0, the script interface's Scr_QueueNotify, the script interface's GScr_GetTime (2 times), BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0, Scr_WaitFrames, BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0, ScrField_Slot_4CED49F6, DynArray_Resize, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's Scr_RandomInt, the script interface's GScr_GetTime (2 times), BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0, Scr_Wait, ScrField_h4ced49f6_IsDefined, BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0, ScrField_Slot_4CED49F6, DynArray_Resize, BroLvl_buchholz_Key4CED49F6Check, ScrField_IsSet_DE065107, the script interface's Scr_QueueNotify, Scr_Wait (notify hashes 0x3E4CCCCD, 0x2F9D0580, 0xAC1C7BAC, 0x3E99999A, 0x4D7BEB69)
void BroLvl_buchholz_EndOn_triggeredthink_IsDefined(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xA8u;  // 00773CD0 sub esp, 0xA8
    Push(c, c.ebx);  // 00773CD6 push ebx
    Push(c, c.ebp);  // 00773CD7 push ebp
    Push(c, c.esi);  // 00773CD8 push esi
    c.esi = R32(c.esp + 0xB8u);  // 00773CD9 mov esi, [esp+0xB8]
    Push(c, c.edi);  // 00773CE0 push edi
    Push(c, 0x6730AE8u);  // 00773CE1 push 0x6730AE8
    Push(c, c.esi);  // 00773CE6 push esi
    CallAt(c, R32(0x922188u), 0x00773CED);  // 00773CE7 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 00773CED add esp, 0x04
    c.eax = c.esp;  // 00773CF0 mov eax, esp
    W32(c.eax, c.esi);  // 00773CF2 mov [eax], esi
    c.eax = c.esp + 0x1Fu;  // 00773CF4 lea eax, [esp+0x1F]
    Push(c, c.eax);  // 00773CF8 push eax
    CallAt(c, 0x00129830, 0x00773CFE);  // 00773CF9 call 0x00129830
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00773CFE mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00773D00 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00773D05 jz 0x00773D1A
        c.eax = 0x9A652FCDu;  // 00773D07 mov eax, 0x9A652FCD
        Push(c, c.eax);  // 00773D0C push eax
        Push(c, c.ecx);  // 00773D0D push ecx
        c.eax = c.esp;  // 00773D0E mov eax, esp
        W32(c.eax, c.esi);  // 00773D10 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00773D17);  // 00773D12 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00773D17 add esp, 0x08
    }
    c.ebp = 0u;  // 00773D1A xor ebp, ebp
    W32(c.esp + 0x28u, c.ebp);  // 00773D1C mov [esp+0x28], ebp
loc_00773D20:
    Push(c, c.ecx);  // 00773D20 push ecx
    c.eax = c.esp;  // 00773D21 mov eax, esp
    c.ecx = c.esp + 0x1Fu;  // 00773D23 lea ecx, [esp+0x1F]
    Push(c, c.ecx);  // 00773D27 push ecx
    W32(c.eax, c.esi);  // 00773D28 mov [eax], esi
    CallAt(c, 0x0076D140, 0x00773D2F);  // 00773D2A call 0x0076D140
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00773D2F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00773D31 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0077438C;  // 00773D36 jz 0x0077438C
    c.edx = R32(0x922E84u);  // 00773D3C mov edx, [0x00922E84]
    Push(c, c.ecx);  // 00773D42 push ecx
    c.eax = c.esp;  // 00773D43 mov eax, esp
    W32(c.eax, c.edx);  // 00773D45 mov [eax], edx
    Push(c, c.ecx);  // 00773D47 push ecx
    c.eax = c.esp;  // 00773D48 mov eax, esp
    W32(c.eax, c.esi);  // 00773D4A mov [eax], esi
    c.eax = c.esp + 0x2Du;  // 00773D4C lea eax, [esp+0x2D]
    Push(c, c.eax);  // 00773D50 push eax
    CallAt(c, 0x0076D2A0, 0x00773D56);  // 00773D51 call 0x0076D2A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00773D56 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00773D58 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_0077438C;  // 00773D5D jz 0x0077438C
    Push(c, c.ecx);  // 00773D63 push ecx
    c.eax = c.esp;  // 00773D64 mov eax, esp
    W32(c.eax, c.esi);  // 00773D66 mov [eax], esi
    CallAt(c, 0x00146B00, 0x00773D6D);  // 00773D68 call 0x00146B00
    c.edi = R32(c.eax + 0x8u);  // 00773D6D mov edi, [eax+0x08]
    c.eax = c.esp;  // 00773D70 mov eax, esp
    W32(c.eax, c.esi);  // 00773D72 mov [eax], esi
    CallAt(c, 0x00146B00, 0x00773D79);  // 00773D74 call 0x00146B00
    Push(c, c.edi);  // 00773D79 push edi
    Push(c, 0x0u);  // 00773D7A push 0x00
    c.ebx = c.eax;  // 00773D7C mov ebx, eax
    CallAt(c, R32(0x922234u), 0x00773D84);  // 00773D7E call [0x00922234]
    c.edi = c.eax;  // 00773D84 mov edi, eax
    c.eax = R32(c.ebx + 0x8u);  // 00773D86 mov eax, [ebx+0x08]
    c.esp = c.esp + 0xCu;  // 00773D89 add esp, 0x0C
    if (c.edi >= c.eax) {  // 00773D8E jb 0x00773D9F
        c.edx = c.edi + 0x4u;  // 00773D90 lea edx, [edi+0x04]
        Push(c, c.edx);  // 00773D93 push edx
        c.eax = c.edi + 0x1u;  // 00773D94 lea eax, [edi+0x01]
        Push(c, c.eax);  // 00773D97 push eax
        c.ecx = c.ebx;  // 00773D98 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00773D9F);  // 00773D9A call 0x00015A90
    }
    c.ecx = R32(c.ebx);  // 00773D9F mov ecx, [ebx]
    c.xmm[0] = X86Xmm{};  // 00773DA1 xorps xmm0, xmm0
    c.ebp = R32(c.ecx + c.edi * 4);  // 00773DA4 mov ebp, [ecx+edi*4]
    Push(c, c.ecx);  // 00773DA7 push ecx
    c.edi = c.ecx + c.edi * 4;  // 00773DA8 lea edi, [ecx+edi*4]
    c.eax = c.esp;  // 00773DAB mov eax, esp
    c.edx = c.esp + 0x2Au;  // 00773DAD lea edx, [esp+0x2A]
    Push(c, c.edx);  // 00773DB1 push edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00773DB2 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00773DB8 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00773DBE movss [esp+0x48], xmm0
    W32(c.eax, c.esi);  // 00773DC4 mov [eax], esi
    CallAt(c, 0x001927C0, 0x00773DCB);  // 00773DC6 call 0x001927C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00773DCB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00773DCD add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00773DD2 jz 0x00774005
        c.eax = c.esp + 0xA0u;  // 00773DD8 lea eax, [esp+0xA0]
        Push(c, c.ebp);  // 00773DDF push ebp
        Push(c, c.eax);  // 00773DE0 push eax
        CallAt(c, R32(0x922B20u), 0x00773DE7);  // 00773DE1 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00773DE7 mov ecx, [eax]
        W32(c.esp + 0x78u, c.ecx);  // 00773DE9 mov [esp+0x78], ecx
        c.edx = R32(c.eax + 0x4u);  // 00773DED mov edx, [eax+0x04]
        W32(c.esp + 0x7Cu, c.edx);  // 00773DF0 mov [esp+0x7C], edx
        c.eax = R32(c.eax + 0x8u);  // 00773DF4 mov eax, [eax+0x08]
        c.ecx = c.esp + 0xB4u;  // 00773DF7 lea ecx, [esp+0xB4]
        Push(c, c.esi);  // 00773DFE push esi
        Push(c, c.ecx);  // 00773DFF push ecx
        W32(c.esp + 0x88u, c.eax);  // 00773E00 mov [esp+0x88], eax
        CallAt(c, R32(0x922B20u), 0x00773E0D);  // 00773E07 call [0x00922B20]
        c.edx = R32(c.eax);  // 00773E0D mov edx, [eax]
        W32(c.esp + 0x98u, c.edx);  // 00773E0F mov [esp+0x98], edx
        c.ecx = R32(c.eax + 0x4u);  // 00773E16 mov ecx, [eax+0x04]
        W32(c.esp + 0x9Cu, c.ecx);  // 00773E19 mov [esp+0x9C], ecx
        c.edx = R32(c.eax + 0x8u);  // 00773E20 mov edx, [eax+0x08]
        c.eax = c.esp + 0x80u;  // 00773E23 lea eax, [esp+0x80]
        Push(c, c.eax);  // 00773E2A push eax
        c.ecx = c.esp + 0x9Cu;  // 00773E2B lea ecx, [esp+0x9C]
        Push(c, c.ecx);  // 00773E32 push ecx
        W32(c.esp + 0xA8u, c.edx);  // 00773E33 mov [esp+0xA8], edx
        CallAt(c, R32(0x922268u), 0x00773E40);  // 00773E3A call [0x00922268]
        c.esp = c.esp + 0x14u;  // 00773E40 add esp, 0x14
        c.eax = c.esp;  // 00773E43 mov eax, esp
        FstpF(c, c.esp + 0x60u);  // 00773E45 fstp [esp+0x60]
        W32(c.eax, c.esi);  // 00773E49 mov [eax], esi
        CallAt(c, 0x00192770, 0x00773E50);  // 00773E4B call 0x00192770
        c.edx = R32(c.eax);  // 00773E50 mov edx, [eax]
        LoadSS(c, 0, R32(c.esp + 0x60u));  // 00773E52 movss xmm0, dword ptr [esp+0x60]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FEC48u));  // 00773E58 mulss xmm0, [0x007FEC48]
        W32(c.esp + 0x18u, c.edx);  // 00773E60 mov [esp+0x18], edx
        LoadSS(c, 1, R32(c.esp + 0x18u));  // 00773E64 movss xmm1, dword ptr [esp+0x18]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00773E6A mulss xmm1, xmm0
        W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00773E6E movss [esp+0x48], xmm1
        c.eax = R32(c.esp + 0x48u);  // 00773E74 mov eax, [esp+0x48]
        Push(c, c.eax);  // 00773E78 push eax
        CallAt(c, R32(0x922260u), 0x00773E7F);  // 00773E79 call [0x00922260]
        FstpF(c, c.esp + 0x3Cu);  // 00773E7F fstp [esp+0x3C]
        LoadSS(c, 0, R32(0x922EACu));  // 00773E83 movss xmm0, dword ptr [0x00922EAC]
        c.esp = c.esp + 0x8u;  // 00773E8B add esp, 0x08
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00773E8E movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 00773E94 movss xmm0, dword ptr [esp+0x44]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00773EA1 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00773EA5 jnp 0x00773EB3
            c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x34u);  // 00773EA7 divss xmm0, [esp+0x34]
            W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00773EAD movss [esp+0x30], xmm0
        }
        c.edi = R32(c.esp + 0x34u);  // 00773EB3 mov edi, [esp+0x34]
        W32(c.esp + 0x14u, c.edi);  // 00773EB7 mov [esp+0x14], edi
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00773EBB movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 00773EC1 mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x14u, c.edi);  // 00773EC9 mov [esp+0x14], edi
        x87_push(c, double(F(c.esp + 0x14u)));  // 00773ECD fld [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00773ED1 fmul [0x0083F008]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00773ED7 movss [esp+0x64], xmm0
        FstpF(c, c.esp + 0x14u);  // 00773EDD fstp [esp+0x14]
        c.ecx = R32(c.esp + 0x14u);  // 00773EE1 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00773EE5 push ecx
        CallAt(c, R32(0x922230u), 0x00773EEC);  // 00773EE6 call [0x00922230]
        c.edx = R32(c.esp + 0x68u);  // 00773EEC mov edx, [esp+0x68]
        c.ebx = R32(c.esp + 0x34u);  // 00773EF0 mov ebx, [esp+0x34]
        FstpF(c, c.esp + 0x14u);  // 00773EF4 fstp [esp+0x14]
        W32(c.esp + 0x18u, c.edx);  // 00773EF8 mov [esp+0x18], edx
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 00773EFC movss xmm0, dword ptr [esp+0x18]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00773F02 addss xmm0, [esp+0x14]
        W32(c.esp + 0x14u, c.ebx);  // 00773F08 mov [esp+0x14], ebx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00773F0C mulss xmm0, [esp+0x14]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00773F12 movss [esp+0x64], xmm0
        W32(c.esp + 0x14u, c.edi);  // 00773F18 mov [esp+0x14], edi
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00773F1C movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 00773F22 mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x14u, c.edi);  // 00773F2A mov [esp+0x14], edi
        x87_push(c, double(F(c.esp + 0x14u)));  // 00773F2E fld [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00773F32 fmul [0x0083F008]
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00773F38 movss [esp+0x5C], xmm0
        FstpF(c, c.esp + 0x14u);  // 00773F3E fstp [esp+0x14]
        c.eax = R32(c.esp + 0x14u);  // 00773F42 mov eax, [esp+0x14]
        Push(c, c.eax);  // 00773F46 push eax
        CallAt(c, R32(0x922230u), 0x00773F4D);  // 00773F47 call [0x00922230]
        c.ecx = R32(c.esp + 0x60u);  // 00773F4D mov ecx, [esp+0x60]
        W32(c.esp + 0x18u, c.ecx);  // 00773F51 mov [esp+0x18], ecx
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 00773F55 movss xmm0, dword ptr [esp+0x18]
        FstpF(c, c.esp + 0x1Cu);  // 00773F5B fstp [esp+0x1C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 00773F5F addss xmm0, [esp+0x1C]
        W32(c.esp + 0x18u, c.ebx);  // 00773F65 mov [esp+0x18], ebx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00773F69 mulss xmm0, [esp+0x18]
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00773F6F movss [esp+0x70], xmm0
        W32(c.esp + 0x18u, c.edi);  // 00773F75 mov [esp+0x18], edi
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 00773F79 movss xmm0, dword ptr [esp+0x18]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 00773F7F mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x18u, c.edi);  // 00773F87 mov [esp+0x18], edi
        x87_push(c, double(F(c.esp + 0x18u)));  // 00773F8B fld [esp+0x18]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00773F8F fmul [0x0083F008]
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00773F95 movss [esp+0x74], xmm0
        FstpF(c, c.esp + 0x18u);  // 00773F9B fstp [esp+0x18]
        c.edx = R32(c.esp + 0x18u);  // 00773F9F mov edx, [esp+0x18]
        Push(c, c.edx);  // 00773FA3 push edx
        CallAt(c, R32(0x922230u), 0x00773FAA);  // 00773FA4 call [0x00922230]
        c.eax = R32(c.esp + 0x78u);  // 00773FAA mov eax, [esp+0x78]
        LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 00773FAE movss xmm1, dword ptr [esp+0x6C]
        W32(c.esp + 0x1Cu, c.eax);  // 00773FB4 mov [esp+0x1C], eax
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00773FB8 movss xmm0, dword ptr [esp+0x1C]
        FstpF(c, c.esp + 0x20u);  // 00773FBE fstp [esp+0x20]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 00773FC2 addss xmm0, [esp+0x20]
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00773FC8 movss [esp+0x58], xmm1
        LoadSS(c, 1, R32(c.esp + 0x74u));  // 00773FCE movss xmm1, dword ptr [esp+0x74]
        c.ecx = R32(c.esp + 0x58u);  // 00773FD4 mov ecx, [esp+0x58]
        W32(c.esp + 0x1Cu, c.ebx);  // 00773FD8 mov [esp+0x1C], ebx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 00773FDC mulss xmm0, [esp+0x1C]
        W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00773FE2 movss [esp+0x5C], xmm1
        c.edx = R32(c.esp + 0x5Cu);  // 00773FE8 mov edx, [esp+0x5C]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00773FEC movss [esp+0x60], xmm0
        c.eax = R32(c.esp + 0x60u);  // 00773FF2 mov eax, [esp+0x60]
        c.esp = c.esp + 0xCu;  // 00773FF6 add esp, 0x0C
        W32(c.esp + 0x38u, c.ecx);  // 00773FF9 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 00773FFD mov [esp+0x3C], edx
        W32(c.esp + 0x40u, c.eax);  // 00774001 mov [esp+0x40], eax
    }
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00774005 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 0077400B addss xmm0, [0x007E5BF0]
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00774013 movss xmm1, dword ptr [esp+0x3C]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 00774019 movss xmm2, dword ptr [esp+0x38]
    c.ecx = c.esp + 0x94u;  // 0077401F lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 00774026 push ecx
    Push(c, c.ebp);  // 00774027 push ebp
    Push(c, c.esi);  // 00774028 push esi
    W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 00774029 movss [esp+0xA0], xmm2
    W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 00774032 movss [esp+0xA4], xmm1
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 0077403B movss [esp+0xA8], xmm0
    CallAt(c, R32(0x9228CCu), 0x0077404A);  // 00774044 call [0x009228CC]
    c.esp = c.esp + 0x8u;  // 0077404A add esp, 0x08
    c.eax = c.esp;  // 0077404D mov eax, esp
    W32(c.eax, c.esi);  // 0077404F mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x00774056);  // 00774051 call 0x0012DAB0
    W32(c.eax, 0x0u);  // 00774056 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0077405C mov eax, esp
    Push(c, 0x772350u);  // 0077405E push 0x772350
    Push(c, 0x0u);  // 00774063 push 0x00
    Push(c, 0x0u);  // 00774065 push 0x00
    Push(c, 0x0u);  // 00774067 push 0x00
    Push(c, 0x0u);  // 00774069 push 0x00
    W32(c.eax, c.esi);  // 0077406B mov [eax], esi
    CallAt(c, 0x0011A910, 0x00774072);  // 0077406D call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00774072 add esp, 0x18
loc_00774075:
    c.edx = R32(0x922E84u);  // 00774075 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 0077407B push ecx
    c.eax = c.esp;  // 0077407C mov eax, esp
    W32(c.eax, c.edx);  // 0077407E mov [eax], edx
    Push(c, c.ecx);  // 00774080 push ecx
    c.eax = c.esp;  // 00774081 mov eax, esp
    W32(c.eax, c.esi);  // 00774083 mov [eax], esi
    c.eax = c.esp + 0x35u;  // 00774085 lea eax, [esp+0x35]
    Push(c, c.eax);  // 00774089 push eax
    CallAt(c, 0x0076D2A0, 0x0077408F);  // 0077408A call 0x0076D2A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077408F mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00774091 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_007740BA;  // 00774096 jz 0x007740BA
    Push(c, c.ecx);  // 00774098 push ecx
    c.eax = c.esp;  // 00774099 mov eax, esp
    W32(c.eax, c.esi);  // 0077409B mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x007740A2);  // 0077409D call 0x0012DAB0
    c.ecx = R32(c.eax);  // 007740A2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007740A4 add esp, 0x04
    if (c.ecx != 0) goto loc_007740BA;  // 007740A9 jnz 0x007740BA
    Push(c, 0x3E4CCCCDu);  // 007740AB push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x007740B5);  // 007740B0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007740B5 add esp, 0x04
    goto loc_00774075;  // 007740B8 jmp 0x00774075
loc_007740BA:
    Push(c, 0x2F9D0580u);  // 007740BA push 0x2F9D0580
    Push(c, c.esi);  // 007740BF push esi
    CallAt(c, R32(0x9221A4u), 0x007740C6);  // 007740C0 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 007740C6 add esp, 0x04
    c.eax = c.esp;  // 007740C9 mov eax, esp
    W32(c.eax, c.esi);  // 007740CB mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x007740D2);  // 007740CD call 0x0012DAB0
    W32(c.eax, 0x0u);  // 007740D2 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922E84u);  // 007740D8 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 007740DE mov eax, esp
    Push(c, c.ecx);  // 007740E0 push ecx
    W32(c.eax, c.ecx);  // 007740E1 mov [eax], ecx
    c.eax = c.esp;  // 007740E3 mov eax, esp
    c.edx = c.esp + 0x37u;  // 007740E5 lea edx, [esp+0x37]
    Push(c, c.edx);  // 007740E9 push edx
    W32(c.eax, c.esi);  // 007740EA mov [eax], esi
    CallAt(c, 0x0076D2A0, 0x007740F1);  // 007740EC call 0x0076D2A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007740F1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 007740F3 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_0077438C;  // 007740F8 jz 0x0077438C
    Push(c, c.esi);  // 007740FE push esi
    CallAt(c, R32(0x9228D0u), 0x00774105);  // 007740FF call [0x009228D0]
    c.eax = R32(0x922078u);  // 00774105 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x77Cu);  // 0077410A mov eax, [eax+0x77C]
    c.ecx = R32(0x922EC0u);  // 00774110 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00774116 add esp, 0x04
    if (c.eax == c.ecx) goto loc_007741A4;  // 0077411B jz 0x007741A4
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 00774121 imul eax, eax, 0x3E8
    c.edi = c.eax;  // 00774127 mov edi, eax
    CallAt(c, R32(0x9223C4u), 0x0077412F);  // 00774129 call [0x009223C4]
    c.eax = c.eax + c.edi;  // 0077412F add eax, edi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00774131 cvtsi2ss xmm0, eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00774135 movss [esp+0x48], xmm0
    c.ecx = R32(c.esp + 0x48u);  // 0077413B mov ecx, [esp+0x48]
    W32(c.esp + 0x10u, c.ecx);  // 0077413F mov [esp+0x10], ecx
loc_00774143:
    CallAt(c, R32(0x9223C4u), 0x00774149);  // 00774143 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00774149 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0077414F cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00774156 jbe 0x0077415F
        c.eax = 0x1u;  // 00774158 mov eax, 0x01
        goto loc_00774161;  // 0077415D jmp 0x00774161
    }
    c.eax = 0u;  // 0077415F xor eax, eax
loc_00774161:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00774161 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0077416C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007741A4;  // 00774170 jnp 0x007741A4
    c.edx = R32(0x922E84u);  // 00774172 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 00774178 push ecx
    c.eax = c.esp;  // 00774179 mov eax, esp
    W32(c.eax, c.edx);  // 0077417B mov [eax], edx
    Push(c, c.ecx);  // 0077417D push ecx
    c.eax = c.esp;  // 0077417E mov eax, esp
    W32(c.eax, c.esi);  // 00774180 mov [eax], esi
    c.eax = c.esp + 0x2Fu;  // 00774182 lea eax, [esp+0x2F]
    Push(c, c.eax);  // 00774186 push eax
    CallAt(c, 0x0076D2A0, 0x0077418C);  // 00774187 call 0x0076D2A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077418C mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 0077418E add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_007741A4;  // 00774193 jz 0x007741A4
    Push(c, 0x3E4CCCCDu);  // 00774195 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0077419F);  // 0077419A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0077419F add esp, 0x04
    goto loc_00774143;  // 007741A2 jmp 0x00774143
loc_007741A4:
    Push(c, c.ecx);  // 007741A4 push ecx
    c.ecx = R32(0x922E84u);  // 007741A5 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 007741AB mov eax, esp
    Push(c, c.ecx);  // 007741AD push ecx
    W32(c.eax, c.ecx);  // 007741AE mov [eax], ecx
    c.eax = c.esp;  // 007741B0 mov eax, esp
    c.edx = c.esp + 0x2Bu;  // 007741B2 lea edx, [esp+0x2B]
    Push(c, c.edx);  // 007741B6 push edx
    W32(c.eax, c.esi);  // 007741B7 mov [eax], esi
    CallAt(c, 0x0076D2A0, 0x007741BE);  // 007741B9 call 0x0076D2A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007741BE mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 007741C0 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_0077438C;  // 007741C5 jz 0x0077438C
    Push(c, 0xAC1C7BACu);  // 007741CB push 0xAC1C7BAC
    Push(c, c.esi);  // 007741D0 push esi
    CallAt(c, R32(0x9221A4u), 0x007741D7);  // 007741D1 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007741D7 add esp, 0x08
    CallAt(c, R32(0x9223C4u), 0x007741E0);  // 007741DA call [0x009223C4]
    c.eax = c.eax + 0x3E8u;  // 007741E0 add eax, 0x3E8
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007741E5 cvtsi2ss xmm0, eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007741E9 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 007741EF mov eax, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 007741F3 mov [esp+0x10], eax
loc_007741F7:
    CallAt(c, R32(0x9223C4u), 0x007741FD);  // 007741F7 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 007741FD movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00774203 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0077420A jbe 0x00774213
        c.eax = 0x1u;  // 0077420C mov eax, 0x01
        goto loc_00774215;  // 00774211 jmp 0x00774215
    }
    c.eax = 0u;  // 00774213 xor eax, eax
loc_00774215:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00774215 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00774220 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00774255;  // 00774224 jnp 0x00774255
    Push(c, c.ecx);  // 00774226 push ecx
    c.ecx = R32(0x922E84u);  // 00774227 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0077422D mov eax, esp
    Push(c, c.ecx);  // 0077422F push ecx
    W32(c.eax, c.ecx);  // 00774230 mov [eax], ecx
    c.eax = c.esp;  // 00774232 mov eax, esp
    c.edx = c.esp + 0x36u;  // 00774234 lea edx, [esp+0x36]
    Push(c, c.edx);  // 00774238 push edx
    W32(c.eax, c.esi);  // 00774239 mov [eax], esi
    CallAt(c, 0x0076D2A0, 0x00774240);  // 0077423B call 0x0076D2A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00774240 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00774242 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_00774255;  // 00774247 jz 0x00774255
    Push(c, 0x0u);  // 00774249 push 0x00
    CallAt(c, 0x0011E540, 0x00774250);  // 0077424B call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00774250 add esp, 0x04
    goto loc_007741F7;  // 00774253 jmp 0x007741F7
loc_00774255:
    Push(c, c.ecx);  // 00774255 push ecx
    c.ecx = R32(0x922E84u);  // 00774256 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0077425C mov eax, esp
    Push(c, c.ecx);  // 0077425E push ecx
    W32(c.eax, c.ecx);  // 0077425F mov [eax], ecx
    c.eax = c.esp;  // 00774261 mov eax, esp
    c.edx = c.esp + 0x28u;  // 00774263 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00774267 push edx
    W32(c.eax, c.esi);  // 00774268 mov [eax], esi
    CallAt(c, 0x0076D2A0, 0x0077426F);  // 0077426A call 0x0076D2A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077426F mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00774271 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_0077438C;  // 00774276 jz 0x0077438C
    Push(c, c.ecx);  // 0077427C push ecx
    c.eax = c.esp;  // 0077427D mov eax, esp
    W32(c.eax, c.esi);  // 0077427F mov [eax], esi
    CallAt(c, 0x00146B00, 0x00774286);  // 00774281 call 0x00146B00
    c.ecx = R32(c.eax + 0x8u);  // 00774286 mov ecx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 00774289 add esp, 0x04
    if (int32_t(c.ecx) == 0) {  // 0077428E jnbe 0x0077429B
        Push(c, 0x4u);  // 00774290 push 0x04
        Push(c, 0x1u);  // 00774292 push 0x01
        c.ecx = c.eax;  // 00774294 mov ecx, eax
        CallAt(c, 0x00015A90, 0x0077429B);  // 00774296 call 0x00015A90
    }
    c.xmm[0] = X86Xmm{};  // 0077429B xorps xmm0, xmm0
    c.eax = c.esp + 0x7Cu;  // 0077429E lea eax, [esp+0x7C]
    Push(c, c.eax);  // 007742A2 push eax
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 007742A3 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 007742AC movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 007742B5 movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.ebp);  // 007742BD push ebp
    Push(c, c.esi);  // 007742BE push esi
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 007742BF movss [esp+0x90], xmm0
    CallAt(c, R32(0x9228CCu), 0x007742CE);  // 007742C8 call [0x009228CC]
    Push(c, 0x7D0u);  // 007742CE push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x007742D9);  // 007742D3 call [0x0092222C]
    c.edi = c.eax;  // 007742D9 mov edi, eax
    c.esp = c.esp + 0x10u;  // 007742DB add esp, 0x10
    c.edi = c.edi + 0x5DCu;  // 007742DE add edi, 0x5DC
    CallAt(c, R32(0x9223C4u), 0x007742EA);  // 007742E4 call [0x009223C4]
    c.edi = c.edi + c.eax;  // 007742EA add edi, eax
    ua = c.edi; ub = R32(0x922EC0u);
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 007742F2 cvtsi2ss xmm0, edi
    if (ua == ub) {  // 007742F6 jnz 0x00774300
        LoadSS(c, 0, R32(0x922EACu));  // 007742F8 movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00774300 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00774306 mov ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.ecx);  // 0077430A mov [esp+0x10], ecx
    c.edi = c.edi;  // 0077430E mov edi, edi
loc_00774310:
    CallAt(c, R32(0x9223C4u), 0x00774316);  // 00774310 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00774316 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0077431C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00774323 jbe 0x0077432C
        c.eax = 0x1u;  // 00774325 mov eax, 0x01
        goto loc_0077432E;  // 0077432A jmp 0x0077432E
    }
    c.eax = 0u;  // 0077432C xor eax, eax
loc_0077432E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0077432E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00774339 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00774371;  // 0077433D jnp 0x00774371
    c.edx = R32(0x922E84u);  // 0077433F mov edx, [0x00922E84]
    Push(c, c.ecx);  // 00774345 push ecx
    c.eax = c.esp;  // 00774346 mov eax, esp
    W32(c.eax, c.edx);  // 00774348 mov [eax], edx
    Push(c, c.ecx);  // 0077434A push ecx
    c.eax = c.esp;  // 0077434B mov eax, esp
    W32(c.eax, c.esi);  // 0077434D mov [eax], esi
    c.eax = c.esp + 0x34u;  // 0077434F lea eax, [esp+0x34]
    Push(c, c.eax);  // 00774353 push eax
    CallAt(c, 0x0076D2A0, 0x00774359);  // 00774354 call 0x0076D2A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00774359 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 0077435B add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_00774371;  // 00774360 jz 0x00774371
    Push(c, 0x3E99999Au);  // 00774362 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0077436C);  // 00774367 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0077436C add esp, 0x04
    goto loc_00774310;  // 0077436F jmp 0x00774310
loc_00774371:
    c.eax = R32(c.esp + 0x28u);  // 00774371 mov eax, [esp+0x28]
    c.eax = c.eax + 1u;  // 00774375 inc eax
    c.ecx = 0u;  // 00774376 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 0077437B setnle cl
    W32(c.esp + 0x28u, c.eax);  // 0077437E mov [esp+0x28], eax
    c.eax = c.ecx;  // 00774382 mov eax, ecx
    if (c.eax == 0) goto loc_00773D20;  // 00774386 jz 0x00773D20
loc_0077438C:
    Push(c, c.ecx);  // 0077438C push ecx
    c.eax = c.esp;  // 0077438D mov eax, esp
    c.edx = c.esp + 0x25u;  // 0077438F lea edx, [esp+0x25]
    Push(c, c.edx);  // 00774393 push edx
    W32(c.esp + 0x30u, 0x0u);  // 00774394 mov dword ptr [esp+0x30], 0x00
    W32(c.eax, c.esi);  // 0077439C mov [eax], esi
    CallAt(c, 0x00146B30, 0x007743A3);  // 0077439E call 0x00146B30
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007743A3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 007743A5 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 007743AA jz 0x00774412
        Push(c, c.ecx);  // 007743AC push ecx
        c.ecx = R32(0x922E84u);  // 007743AD mov ecx, [0x00922E84]
        c.eax = c.esp;  // 007743B3 mov eax, esp
        Push(c, c.ecx);  // 007743B5 push ecx
        W32(c.eax, c.ecx);  // 007743B6 mov [eax], ecx
        c.eax = c.esp;  // 007743B8 mov eax, esp
        c.edx = c.esp + 0x2Au;  // 007743BA lea edx, [esp+0x2A]
        Push(c, c.edx);  // 007743BE push edx
        W32(c.eax, c.esi);  // 007743BF mov [eax], esi
        CallAt(c, 0x0076D2A0, 0x007743C6);  // 007743C1 call 0x0076D2A0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007743C6 mov cl, byte ptr [eax]
        c.esp = c.esp + 0xCu;  // 007743C8 add esp, 0x0C
        ua = (c.ecx & 0xFF);
        Push(c, c.ecx);  // 007743CD push ecx
        c.eax = c.esp;  // 007743CE mov eax, esp
        W32(c.eax, c.esi);  // 007743D0 mov [eax], esi
        if (ua == 0) {  // 007743D2 jnz 0x007743FF
            CallAt(c, 0x00146B00, 0x007743D9);  // 007743D4 call 0x00146B00
            c.ecx = R32(c.eax + 0x8u);  // 007743D9 mov ecx, [eax+0x08]
            c.esp = c.esp + 0x4u;  // 007743DC add esp, 0x04
            if (int32_t(c.ecx) == 0) {  // 007743E1 jnbe 0x007743EE
                Push(c, 0x4u);  // 007743E3 push 0x04
                Push(c, 0x1u);  // 007743E5 push 0x01
                c.ecx = c.eax;  // 007743E7 mov ecx, eax
                CallAt(c, 0x00015A90, 0x007743EE);  // 007743E9 call 0x00015A90
            }
            Push(c, c.ecx);  // 007743EE push ecx
            c.eax = c.esp;  // 007743EF mov eax, esp
            W32(c.eax, c.ebp);  // 007743F1 mov [eax], ebp
            Push(c, c.ecx);  // 007743F3 push ecx
            c.eax = c.esp;  // 007743F4 mov eax, esp
            W32(c.eax, c.esi);  // 007743F6 mov [eax], esi
            CallAt(c, 0x0076A620, 0x007743FD);  // 007743F8 call 0x0076A620
            goto loc_0077441E;  // 007743FD jmp 0x0077441E
        }
        c.eax = c.esp + 0x28u;  // 007743FF lea eax, [esp+0x28]
        Push(c, c.eax);  // 00774403 push eax
        CallAt(c, 0x001298D0, 0x00774409);  // 00774404 call 0x001298D0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00774409 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 0077440B add esp, 0x08
        if ((c.ecx & 0xFF) != 0) goto loc_00774421;  // 00774410 jnz 0x00774421
    }
    Push(c, 0x4D7BEB69u);  // 00774412 push 0x4D7BEB69
    Push(c, c.esi);  // 00774417 push esi
    CallAt(c, R32(0x9221A4u), 0x0077441E);  // 00774418 call [0x009221A4]
loc_0077441E:
    c.esp = c.esp + 0x8u;  // 0077441E add esp, 0x08
loc_00774421:
    Push(c, 0x3E99999Au);  // 00774421 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0077442B);  // 00774426 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0077442B add esp, 0x04
    goto loc_00773D20;  // 0077442E jmp 0x00773D20
}

// BroLvl_buchholz_SpawnVehicle_ShermanVsPanzer_sherman (007773D7): calls the script interface's GScr_SpawnVehicle ("sherman", "ShermanTank", "sherman", "v_sherman_snow"), the script interface's GScr_SpawnVehicle ("sherman_special", "ShermanTank", "sherman", "v_sherman_buchholz"), the script interface's GScr_SpawnVehicle ("panzeriv", "panzerIV", "panzeriv", "v_panzeriv_europesnow"), BroLvl_buchholz_ShermanVsPanzer ("no_turret"), ScrIface_Jump9E8, ScriptKeyTable_GetString, Scr_StartThreadFunctor1, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt, the script interface's GScr_IsAlive, BroLvl_buchholz_GetEntKeyB527D7F6, BroScr_AppendIfValidEnt, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt, the script interface's Scr_QueueNotify ("player_panzeriv"), the script interface's Scr_QueueNotify, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_VehNodeHasScriptDelay, ScrVehNodeField_script_delay, Scr_StartThread_ent_str_f_ORAN_4B0950, Scr_Wait, the script interface's GScr_SpawnVehicle ("panzerIV", "player_panzeriv", "v_panzeriv_europesnow"), Scr_StartThreadFunctor1, the script interface's Vehicle_SetOverride (notify hashes 0x3D396AD0, 0xB527D7F6, 0xCC67C172, 0xC48330BB, 0xFD2768EA, 0xFFFFFFFF); sets to 1 the byte +0x98 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_SpawnVehicle_ShermanVsPanzer_sherman(X86Context& c) {
    c.esp = c.esp;  // 007773D7 lea esp, [esp]
    c.edi = c.edi;  // 007773DE mov edi, edi
loc_007773E0:
    c.eax = R32(c.esp + 0xA8u);  // 007773E0 mov eax, [esp+0xA8]
    if (c.eax == 0) goto loc_00777A2E;  // 007773E9 jz 0x00777A2E
    c.edx = c.esp + 0xA8u;  // 007773EF lea edx, [esp+0xA8]
    Push(c, 0x7F7594u);  // 007773F6 push 0x7F7594
    Push(c, c.edx);  // 007773FB push edx
    CallAt(c, 0x0011D7C0, 0x00777401);  // 007773FC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00777401 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00777406 jz 0x007774CB
        Push(c, 0x7F7930u);  // 0077740C push 0x7F7930
        c.ecx = c.esp + 0x28u;  // 00777411 lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x0077741A);  // 00777415 call 0x0011EB50
        c.esi = c.eax;  // 0077741A mov esi, eax
        Push(c, 0x7F7594u);  // 0077741C push 0x7F7594
        c.ecx = c.esp + 0x24u;  // 00777421 lea ecx, [esp+0x24]
        W8(c.esp + 0x9Cu, uint8_t(0x5u));  // 00777425 mov byte ptr [esp+0x9C], 0x05
        CallAt(c, 0x0011EB50, 0x00777432);  // 0077742D call 0x0011EB50
        c.edi = c.eax;  // 00777432 mov edi, eax
        Push(c, 0x821090u);  // 00777434 push 0x821090
        c.ecx = c.esp + 0x20u;  // 00777439 lea ecx, [esp+0x20]
        W8(c.esp + 0x9Cu, uint8_t(0x6u));  // 0077743D mov byte ptr [esp+0x9C], 0x06
        CallAt(c, 0x0011EB50, 0x0077744A);  // 00777445 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0077744A xorps xmm0, xmm0
        Push(c, 0x0u);  // 0077744D push 0x00
        c.ecx = c.esp + 0x4Cu;  // 0077744F lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 00777453 push ecx
        c.edx = c.esp + 0x5Cu;  // 00777454 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 00777458 push edx
        Push(c, c.esi);  // 00777459 push esi
        Push(c, c.edi);  // 0077745A push edi
        Push(c, c.eax);  // 0077745B push eax
        W8(c.esp + 0xB0u, uint8_t(0x7u));  // 0077745C mov byte ptr [esp+0xB0], 0x07
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00777464 movss [esp+0x60], xmm0
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0077746A movss [esp+0x64], xmm0
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00777470 movss [esp+0x68], xmm0
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00777476 movss [esp+0x6C], xmm0
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0077747C movss [esp+0x70], xmm0
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00777482 movss [esp+0x74], xmm0
        CallAt(c, R32(0x9222FCu), 0x0077748E);  // 00777488 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 0077748E add esp, 0x18
        c.ecx = c.esp + 0x1Cu;  // 00777491 lea ecx, [esp+0x1C]
        c.esi = c.eax;  // 00777495 mov esi, eax
        W8(c.esp + 0x98u, uint8_t(0x6u));  // 00777497 mov byte ptr [esp+0x98], 0x06
        CallAt(c, 0x0011D640, 0x007774A4);  // 0077749F call 0x0011D640
        c.ecx = c.esp + 0x20u;  // 007774A4 lea ecx, [esp+0x20]
        W8(c.esp + 0x98u, uint8_t(0x5u));  // 007774A8 mov byte ptr [esp+0x98], 0x05
        CallAt(c, 0x0011D640, 0x007774B5);  // 007774B0 call 0x0011D640
        c.ecx = c.esp + 0x24u;  // 007774B5 lea ecx, [esp+0x24]
        W8(c.esp + 0x98u, uint8_t(0x3u));  // 007774B9 mov byte ptr [esp+0x98], 0x03
        CallAt(c, 0x0011D640, 0x007774C6);  // 007774C1 call 0x0011D640
        goto loc_007777E4;  // 007774C6 jmp 0x007777E4
    }
    c.eax = c.esp + 0xA8u;  // 007774CB lea eax, [esp+0xA8]
    Push(c, 0x821080u);  // 007774D2 push 0x821080
    Push(c, c.eax);  // 007774D7 push eax
    CallAt(c, 0x0011D7C0, 0x007774DD);  // 007774D8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007774DD add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007774E2 jz 0x007775B3
        Push(c, 0x7F7930u);  // 007774E8 push 0x7F7930
        c.ecx = c.esp + 0x34u;  // 007774ED lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x007774F6);  // 007774F1 call 0x0011EB50
        c.esi = c.eax;  // 007774F6 mov esi, eax
        Push(c, 0x7F7594u);  // 007774F8 push 0x7F7594
        c.ecx = c.esp + 0x30u;  // 007774FD lea ecx, [esp+0x30]
        W8(c.esp + 0x9Cu, uint8_t(0x8u));  // 00777501 mov byte ptr [esp+0x9C], 0x08
        CallAt(c, 0x0011EB50, 0x0077750E);  // 00777509 call 0x0011EB50
        c.edi = c.eax;  // 0077750E mov edi, eax
        Push(c, 0x82106Cu);  // 00777510 push 0x82106C
        c.ecx = c.esp + 0x2Cu;  // 00777515 lea ecx, [esp+0x2C]
        W8(c.esp + 0x9Cu, uint8_t(0x9u));  // 00777519 mov byte ptr [esp+0x9C], 0x09
        CallAt(c, 0x0011EB50, 0x00777526);  // 00777521 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00777526 xorps xmm0, xmm0
        Push(c, 0x0u);  // 00777529 push 0x00
        c.ecx = c.esp + 0x64u;  // 0077752B lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 0077752F push ecx
        c.edx = c.esp + 0x74u;  // 00777530 lea edx, [esp+0x74]
        Push(c, c.edx);  // 00777534 push edx
        Push(c, c.esi);  // 00777535 push esi
        Push(c, c.edi);  // 00777536 push edi
        Push(c, c.eax);  // 00777537 push eax
        W8(c.esp + 0xB0u, uint8_t(0xAu));  // 00777538 mov byte ptr [esp+0xB0], 0x0A
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00777540 movss [esp+0x78], xmm0
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00777546 movss [esp+0x7C], xmm0
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0077754C movss [esp+0x80], xmm0
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00777555 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0077755E movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00777567 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x9222FCu), 0x00777576);  // 00777570 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 00777576 add esp, 0x18
        c.ecx = c.esp + 0x28u;  // 00777579 lea ecx, [esp+0x28]
        c.esi = c.eax;  // 0077757D mov esi, eax
        W8(c.esp + 0x98u, uint8_t(0x9u));  // 0077757F mov byte ptr [esp+0x98], 0x09
        CallAt(c, 0x0011D640, 0x0077758C);  // 00777587 call 0x0011D640
        c.ecx = c.esp + 0x2Cu;  // 0077758C lea ecx, [esp+0x2C]
        W8(c.esp + 0x98u, uint8_t(0x8u));  // 00777590 mov byte ptr [esp+0x98], 0x08
        CallAt(c, 0x0011D640, 0x0077759D);  // 00777598 call 0x0011D640
        c.ecx = c.esp + 0x30u;  // 0077759D lea ecx, [esp+0x30]
        W8(c.esp + 0x98u, uint8_t(0x3u));  // 007775A1 mov byte ptr [esp+0x98], 0x03
        CallAt(c, 0x0011D640, 0x007775AE);  // 007775A9 call 0x0011D640
        goto loc_007777E4;  // 007775AE jmp 0x007777E4
    }
    c.eax = c.esp + 0xA8u;  // 007775B3 lea eax, [esp+0xA8]
    Push(c, 0x7F755Cu);  // 007775BA push 0x7F755C
    Push(c, c.eax);  // 007775BF push eax
    CallAt(c, 0x0011D7C0, 0x007775C5);  // 007775C0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007775C5 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007775CA jz 0x007777C7
        Push(c, 0x7F499Cu);  // 007775D0 push 0x7F499C
        c.ecx = c.esp + 0x40u;  // 007775D5 lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x007775DE);  // 007775D9 call 0x0011EB50
        c.esi = c.eax;  // 007775DE mov esi, eax
        Push(c, 0x7F755Cu);  // 007775E0 push 0x7F755C
        c.ecx = c.esp + 0x3Cu;  // 007775E5 lea ecx, [esp+0x3C]
        W8(c.esp + 0x9Cu, uint8_t(0xBu));  // 007775E9 mov byte ptr [esp+0x9C], 0x0B
        CallAt(c, 0x0011EB50, 0x007775F6);  // 007775F1 call 0x0011EB50
        c.edi = c.eax;  // 007775F6 mov edi, eax
        Push(c, 0x821054u);  // 007775F8 push 0x821054
        c.ecx = c.esp + 0x38u;  // 007775FD lea ecx, [esp+0x38]
        W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 00777601 mov byte ptr [esp+0x9C], bl
        CallAt(c, 0x0011EB50, 0x0077760D);  // 00777608 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0077760D xorps xmm0, xmm0
        Push(c, 0x0u);  // 00777610 push 0x00
        c.ecx = c.esp + 0x7Cu;  // 00777612 lea ecx, [esp+0x7C]
        Push(c, c.ecx);  // 00777616 push ecx
        c.edx = c.esp + 0x8Cu;  // 00777617 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 0077761E push edx
        Push(c, c.esi);  // 0077761F push esi
        Push(c, c.edi);  // 00777620 push edi
        Push(c, c.eax);  // 00777621 push eax
        W8(c.esp + 0xB0u, uint8_t(0xDu));  // 00777622 mov byte ptr [esp+0xB0], 0x0D
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0077762A movss [esp+0x90], xmm0
        W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00777633 movss [esp+0x94], xmm0
        W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0077763C movss [esp+0x98], xmm0
        W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00777645 movss [esp+0x9C], xmm0
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 0077764E movss [esp+0xA0], xmm0
        W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00777657 movss [esp+0xA4], xmm0
        CallAt(c, R32(0x9222FCu), 0x00777666);  // 00777660 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 00777666 add esp, 0x18
        c.ecx = c.esp + 0x34u;  // 00777669 lea ecx, [esp+0x34]
        c.esi = c.eax;  // 0077766D mov esi, eax
        W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0077766F mov byte ptr [esp+0x98], bl
        CallAt(c, 0x0011D640, 0x0077767B);  // 00777676 call 0x0011D640
        c.ecx = c.esp + 0x38u;  // 0077767B lea ecx, [esp+0x38]
        W8(c.esp + 0x98u, uint8_t(0xBu));  // 0077767F mov byte ptr [esp+0x98], 0x0B
        CallAt(c, 0x0011D640, 0x0077768C);  // 00777687 call 0x0011D640
        c.ecx = c.esp + 0x3Cu;  // 0077768C lea ecx, [esp+0x3C]
        W8(c.esp + 0x98u, uint8_t(0x3u));  // 00777690 mov byte ptr [esp+0x98], 0x03
        CallAt(c, 0x0011D640, 0x0077769D);  // 00777698 call 0x0011D640
        Push(c, c.ecx);  // 0077769D push ecx
        c.ecx = c.esp;  // 0077769E mov ecx, esp
        W32(c.esp + 0x44u, c.esp);  // 007776A0 mov [esp+0x44], esp
        Push(c, 0x7F7820u);  // 007776A4 push 0x7F7820
        CallAt(c, 0x0011EB50, 0x007776AE);  // 007776A9 call 0x0011EB50
        Push(c, c.ecx);  // 007776AE push ecx
        c.eax = c.esp;  // 007776AF mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 007776B1 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 007776B5 mov [eax], esi
        CallAt(c, 0x00774E50, 0x007776BC);  // 007776B7 call 0x00774E50
        c.esp = c.esp + 0x8u;  // 007776BC add esp, 0x08
        c.eax = c.esp + 0xC4u;  // 007776BF lea eax, [esp+0xC4]
        Push(c, c.eax);  // 007776C6 push eax
        Push(c, c.esi);  // 007776C7 push esi
        CallAt(c, 0x0011DB20, 0x007776CD);  // 007776C8 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007776CD add esp, 0x04
        if (c.eax == 0) {  // 007776D2 jnz 0x007776D9
            c.eax = 0x922E94u;  // 007776D4 mov eax, 0x922E94
        }
        Push(c, 0x3D396AD0u);  // 007776D9 push 0x3D396AD0
        c.ecx = c.eax;  // 007776DE mov ecx, eax
        CallAt(c, 0x00458DA0, 0x007776E5);  // 007776E0 call 0x00458DA0
        c.ecx = c.eax;  // 007776E5 mov ecx, eax
        CallAt(c, 0x0011D600, 0x007776EC);  // 007776E7 call 0x0011D600
        Push(c, c.ecx);  // 007776EC push ecx
        c.eax = c.esp;  // 007776ED mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 007776EF mov [esp+0x44], esp
        Push(c, 0x767590u);  // 007776F3 push 0x767590
        Push(c, 0x0u);  // 007776F8 push 0x00
        Push(c, 0x0u);  // 007776FA push 0x00
        Push(c, 0x0u);  // 007776FC push 0x00
        Push(c, 0x0u);  // 007776FE push 0x00
        W32(c.eax, c.esi);  // 00777700 mov [eax], esi
        CallAt(c, 0x0011A910, 0x00777707);  // 00777702 call 0x0011A910
        c.ecx = R32(0x922078u);  // 00777707 mov ecx, [0x00922078]
        c.edx = R32(c.ecx + 0x6ECu);  // 0077770D mov edx, [ecx+0x6EC]
        c.esp = c.esp + 0x14u;  // 00777713 add esp, 0x14
        c.eax = c.esp;  // 00777716 mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 00777718 mov [esp+0x44], esp
        Push(c, c.esi);  // 0077771C push esi
        W32(c.eax, c.edx);  // 0077771D mov [eax], edx
        CallAt(c, 0x0011DB20, 0x00777724);  // 0077771F call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00777724 add esp, 0x04
        if (c.eax == 0) {  // 00777729 jnz 0x00777730
            c.eax = 0x922E94u;  // 0077772B mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 00777730 push 0xB527D7F6
        c.ecx = c.eax;  // 00777735 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0077773C);  // 00777737 call 0x0045CD50
        Push(c, c.eax);  // 0077773C push eax
        CallAt(c, 0x001A8840, 0x00777742);  // 0077773D call 0x001A8840
        c.eax = R32(0x922078u);  // 00777742 mov eax, [0x00922078]
        c.eax = R32(c.eax + 0x878u);  // 00777747 mov eax, [eax+0x878]
        Push(c, c.eax);  // 0077774D push eax
        CallAt(c, R32(0x922210u), 0x00777754);  // 0077774E call [0x00922210]
        c.esp = c.esp + 0xCu;  // 00777754 add esp, 0x0C
        if (c.eax != 0) {  // 00777759 jz 0x0077778A
            Push(c, c.ecx);  // 0077775B push ecx
            c.ecx = R32(0x922078u);  // 0077775C mov ecx, [0x00922078]
            c.edx = R32(c.ecx + 0x878u);  // 00777762 mov edx, [ecx+0x878]
            c.eax = c.esp;  // 00777768 mov eax, esp
            W32(c.esp + 0x44u, c.esp);  // 0077776A mov [esp+0x44], esp
            Push(c, c.ecx);  // 0077776E push ecx
            W32(c.eax, c.edx);  // 0077776F mov [eax], edx
            c.eax = c.esp;  // 00777771 mov eax, esp
            W32(c.esp + 0x48u, c.esp);  // 00777773 mov [esp+0x48], esp
            W32(c.eax, c.esi);  // 00777777 mov [eax], esi
            CallAt(c, 0x0076DC20, 0x0077777E);  // 00777779 call 0x0076DC20
            c.esp = c.esp + 0x4u;  // 0077777E add esp, 0x04
            Push(c, c.eax);  // 00777781 push eax
            CallAt(c, 0x001A8840, 0x00777787);  // 00777782 call 0x001A8840
            c.esp = c.esp + 0x8u;  // 00777787 add esp, 0x08
        }
        Push(c, c.ecx);  // 0077778A push ecx
        c.eax = c.esp;  // 0077778B mov eax, esp
        W32(c.eax, c.esi);  // 0077778D mov [eax], esi
        c.eax = R32(0x922078u);  // 0077778F mov eax, [0x00922078]
        c.eax = R32(c.eax + 0x878u);  // 00777794 mov eax, [eax+0x878]
        W32(c.esp + 0x44u, c.esp);  // 0077779A mov [esp+0x44], esp
        Push(c, c.eax);  // 0077779E push eax
        CallAt(c, 0x0011DB20, 0x007777A4);  // 0077779F call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007777A4 add esp, 0x04
        if (c.eax == 0) {  // 007777A9 jnz 0x007777B0
            c.eax = 0x922E94u;  // 007777AB mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 007777B0 push 0xB527D7F6
        c.ecx = c.eax;  // 007777B5 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x007777BC);  // 007777B7 call 0x0045CD50
        Push(c, c.eax);  // 007777BC push eax
        CallAt(c, 0x001A8840, 0x007777C2);  // 007777BD call 0x001A8840
        c.esp = c.esp + 0x8u;  // 007777C2 add esp, 0x08
        goto loc_007777E4;  // 007777C5 jmp 0x007777E4
    }
    c.ecx = c.esp + 0xA8u;  // 007777C7 lea ecx, [esp+0xA8]
    Push(c, 0x821044u);  // 007777CE push 0x821044
    Push(c, c.ecx);  // 007777D3 push ecx
    CallAt(c, 0x0011D7C0, 0x007777D9);  // 007777D4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007777D9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00777915;  // 007777DE jnz 0x00777915
loc_007777E4:
    Push(c, 0xCC67C172u);  // 007777E4 push 0xCC67C172
    Push(c, c.esi);  // 007777E9 push esi
    CallAt(c, R32(0x9221A4u), 0x007777F0);  // 007777EA call [0x009221A4]
    Push(c, 0xC48330BBu);  // 007777F0 push 0xC48330BB
    Push(c, c.esi);  // 007777F5 push esi
    CallAt(c, R32(0x9221A4u), 0x007777FC);  // 007777F6 call [0x009221A4]
    c.edx = R32(c.esp + 0xC4u);  // 007777FC mov edx, [esp+0xC4]
    Push(c, c.edx);  // 00777803 push edx
    Push(c, c.esi);  // 00777804 push esi
    CallAt(c, R32(0x922B94u), 0x0077780B);  // 00777805 call [0x00922B94]
    Push(c, c.esi);  // 0077780B push esi
    CallAt(c, 0x0011DB20, 0x00777811);  // 0077780C call 0x0011DB20
    c.edi = c.eax;  // 00777811 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 00777813 add esp, 0x1C
    if (c.edi == 0) {  // 00777818 jnz 0x0077781F
        c.edi = 0x922E94u;  // 0077781A mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0077781F push 0xFD2768EA
    c.ecx = c.edi;  // 00777824 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0077782B);  // 00777826 call 0x0011DB70
    if (c.eax == 0) {  // 0077782D jnz 0x0077783D
        Push(c, 0xFFFFFFFFu);  // 0077782F push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00777831 push 0xFD2768EA
        c.ecx = c.edi;  // 00777836 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0077783D);  // 00777838 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x14u);  // 0077783D mov ecx, [esp+0x14]
    c.edx = c.esp + 0x14u;  // 00777841 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00777845 push edx
    Push(c, c.esi);  // 00777846 push esi
    W32(c.eax, c.ecx);  // 00777847 mov [eax], ecx
    CallAt(c, R32(0x92287Cu), 0x0077784F);  // 00777849 call [0x0092287C]
    Push(c, c.esi);  // 0077784F push esi
    CallAt(c, R32(0x922880u), 0x00777856);  // 00777850 call [0x00922880]
    c.eax = R32(c.esp + 0xC4u);  // 00777856 mov eax, [esp+0xC4]
    c.esp = c.esp + 0xCu;  // 0077785D add esp, 0x0C
    if (c.eax == 0) goto loc_007778E9;  // 00777862 jz 0x007778E9
    c.eax = R32(c.esp + 0x14u);  // 00777868 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0077786C push eax
    c.ecx = c.esp + 0x17u;  // 0077786D lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 00777871 push ecx
    CallAt(c, 0x00198BF0, 0x00777877);  // 00777872 call 0x00198BF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00777877 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00777879 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_007778BE;  // 0077787E jz 0x007778BE
    c.edx = R32(c.esp + 0x14u);  // 00777880 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00777884 push edx
    c.eax = c.esp + 0x48u;  // 00777885 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00777889 push eax
    CallAt(c, 0x0018B540, 0x0077788F);  // 0077788A call 0x0018B540
    c.ecx = R32(c.eax);  // 0077788F mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 00777891 add esp, 0x08
    W32(c.esp + 0x18u, c.ecx);  // 00777894 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00777898 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 007778A5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 007778A9 jnp 0x007778B5
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 007778AB cvttss2si edx, xmm0
        W32(c.esp + 0x18u, c.edx);  // 007778AF mov [esp+0x18], edx
        goto loc_007778BE;  // 007778B3 jmp 0x007778BE
    }
    c.eax = R32(0x922EC0u);  // 007778B5 mov eax, [0x00922EC0]
    W32(c.esp + 0x18u, c.eax);  // 007778BA mov [esp+0x18], eax
loc_007778BE:
    c.ecx = c.esp + 0x18u;  // 007778BE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007778C2 push ecx
    c.edx = c.esp + 0xBCu;  // 007778C3 lea edx, [esp+0xBC]
    Push(c, c.edx);  // 007778CA push edx
    Push(c, c.ecx);  // 007778CB push ecx
    c.eax = c.esp;  // 007778CC mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007778CE mov [esp+0x4C], esp
    Push(c, 0x760790u);  // 007778D2 push 0x760790
    Push(c, 0x0u);  // 007778D7 push 0x00
    Push(c, 0x0u);  // 007778D9 push 0x00
    Push(c, 0x0u);  // 007778DB push 0x00
    Push(c, 0x0u);  // 007778DD push 0x00
    W32(c.eax, c.esi);  // 007778DF mov [eax], esi
    CallAt(c, 0x004B0950, 0x007778E6);  // 007778E1 call 0x004B0950
    c.esp = c.esp + 0x20u;  // 007778E6 add esp, 0x20
loc_007778E9:
    c.eax = R32(c.esp + 0xC0u);  // 007778E9 mov eax, [esp+0xC0]
    Push(c, c.eax);  // 007778F0 push eax
    CallAt(c, 0x0011E4F0, 0x007778F6);  // 007778F1 call 0x0011E4F0
    c.edx = R32(c.esp + 0xC0u);  // 007778F6 mov edx, [esp+0xC0]
    c.esp = c.esp + 0x4u;  // 007778FD add esp, 0x04
    c.ebp = c.ebp + 1u;  // 00777900 inc ebp
    c.eax = 0u;  // 00777901 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 00777905 setl al
    if (c.eax != 0) goto loc_007773E0;  // 0077790A jnz 0x007773E0
    goto loc_00777A2E;  // 00777910 jmp 0x00777A2E
loc_00777915:
    Push(c, 0x7F499Cu);  // 00777915 push 0x7F499C
    c.ecx = c.esp + 0x38u;  // 0077791A lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00777923);  // 0077791E call 0x0011EB50
    c.esi = c.eax;  // 00777923 mov esi, eax
    Push(c, 0x821044u);  // 00777925 push 0x821044
    c.ecx = c.esp + 0x3Cu;  // 0077792A lea ecx, [esp+0x3C]
    W8(c.esp + 0x9Cu, uint8_t(0xEu));  // 0077792E mov byte ptr [esp+0x9C], 0x0E
    CallAt(c, 0x0011EB50, 0x0077793B);  // 00777936 call 0x0011EB50
    c.edi = c.eax;  // 0077793B mov edi, eax
    SetLow8(c.ebx, 0xFu);  // 0077793D mov bl, 0x0F
    Push(c, 0x821054u);  // 0077793F push 0x821054
    c.ecx = c.esp + 0x40u;  // 00777944 lea ecx, [esp+0x40]
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 00777948 mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011EB50, 0x00777954);  // 0077794F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00777954 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 00777957 movss xmm1, dword ptr [0x0083EB64]
    Push(c, 0x0u);  // 0077795F push 0x00
    c.ecx = c.esp + 0x88u;  // 00777961 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 00777968 push ecx
    c.edx = c.esp + 0x80u;  // 00777969 lea edx, [esp+0x80]
    Push(c, c.edx);  // 00777970 push edx
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 00777971 movss [esp+0x90], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0077797A movss [esp+0x98], xmm0
    LoadSS(c, 0, R32(0x821040u));  // 00777983 movss xmm0, dword ptr [0x00821040]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0077798B movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(0x82103Cu));  // 00777994 movss xmm0, dword ptr [0x0082103C]
    Push(c, c.esi);  // 0077799C push esi
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0077799D movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(0x821038u));  // 007779A6 movss xmm0, dword ptr [0x00821038]
    Push(c, c.edi);  // 007779AE push edi
    Push(c, c.eax);  // 007779AF push eax
    W8(c.esp + 0xB0u, uint8_t(0x10u));  // 007779B0 mov byte ptr [esp+0xB0], 0x10
    W32(c.esp + 0xA0u, c.xmm[1].u[0]);  // 007779B8 movss [esp+0xA0], xmm1
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 007779C1 movss [esp+0x98], xmm0
    CallAt(c, R32(0x9222FCu), 0x007779D0);  // 007779CA call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 007779D0 add esp, 0x18
    c.ecx = c.esp + 0x3Cu;  // 007779D3 lea ecx, [esp+0x3C]
    c.esi = c.eax;  // 007779D7 mov esi, eax
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 007779D9 mov byte ptr [esp+0x98], bl
    CallAt(c, 0x0011D640, 0x007779E5);  // 007779E0 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 007779E5 lea ecx, [esp+0x38]
    W8(c.esp + 0x98u, uint8_t(0xEu));  // 007779E9 mov byte ptr [esp+0x98], 0x0E
    CallAt(c, 0x0011D640, 0x007779F6);  // 007779F1 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 007779F6 lea ecx, [esp+0x34]
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 007779FA mov byte ptr [esp+0x98], 0x03
    CallAt(c, 0x0011D640, 0x00777A07);  // 00777A02 call 0x0011D640
    Push(c, c.ecx);  // 00777A07 push ecx
    c.eax = c.esp;  // 00777A08 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00777A0A mov [esp+0x44], esp
    Push(c, 0x76D0F0u);  // 00777A0E push 0x76D0F0
    Push(c, 0x0u);  // 00777A13 push 0x00
    Push(c, 0x0u);  // 00777A15 push 0x00
    Push(c, 0x0u);  // 00777A17 push 0x00
    Push(c, 0x0u);  // 00777A19 push 0x00
    W32(c.eax, c.esi);  // 00777A1B mov [eax], esi
    CallAt(c, 0x0011A910, 0x00777A22);  // 00777A1D call 0x0011A910
    Push(c, 0x1u);  // 00777A22 push 0x01
    Push(c, c.esi);  // 00777A24 push esi
    CallAt(c, R32(0x9228C0u), 0x00777A2B);  // 00777A25 call [0x009228C0]
    c.esp = c.esp + 0x20u;  // 00777A2B add esp, 0x20
loc_00777A2E:
    c.edi = R32(c.esp + 0xA0u);  // 00777A2E mov edi, [esp+0xA0]
    c.ecx = c.esp + 0xA8u;  // 00777A35 lea ecx, [esp+0xA8]
    W32(c.edi, c.esi);  // 00777A3C mov [edi], esi
    W8(c.esp + 0x98u, uint8_t(0x2u));  // 00777A3E mov byte ptr [esp+0x98], 0x02
    CallAt(c, 0x0011D640, 0x00777A4B);  // 00777A46 call 0x0011D640
    c.ecx = c.esp + 0xACu;  // 00777A4B lea ecx, [esp+0xAC]
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 00777A52 mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D640, 0x00777A5F);  // 00777A5A call 0x0011D640
    c.ecx = c.esp + 0xB8u;  // 00777A5F lea ecx, [esp+0xB8]
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00777A66 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00777A73);  // 00777A6E call 0x0011D640
    c.ecx = c.esp + 0xC4u;  // 00777A73 lea ecx, [esp+0xC4]
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 00777A7A mov dword ptr [esp+0x98], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00777A8A);  // 00777A85 call 0x0011D640
    c.ecx = R32(c.esp + 0x90u);  // 00777A8A mov ecx, [esp+0x90]
    c.eax = c.edi;  // 00777A91 mov eax, edi
    c.edi = Pop(c);  // 00777A93 pop edi
    c.esi = Pop(c);  // 00777A94 pop esi
    c.ebp = Pop(c);  // 00777A95 pop ebp
    W32(c.fs_base, c.ecx);  // 00777A96 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00777A9D pop ebx
    c.esp = c.esp + 0x8Cu;  // 00777A9E add esp, 0x8C
    return Ret(c);  // 00777AA4 ret
}

// BroLvl_buchholz_HashMapFindOrInsertB_ScrIface_Alloc_event_6 (00783690): calls BroLvl_buchholz_HashMapFindOrInsertB, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's G_CreateCodNote ("event_6"), Scr_WaitTill, BroLvl_buchholz_GetEntArrayFirst ("ev6_igc_trigger"), Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, BroLvl_buchholz_Ev1IgcSound_WaitTill_7695C0, BroLvl_buchholz_GetEntArrayFirst ("ev6_igc_player_lookat"), BroLvl_buchholz_StartThread_ent_i_f_i_i_BUCHHOLZ_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_SetEntFlag4000000, the script interface's GScr_StopSound (2 times), the script interface's G_StartCodNote, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Sound_UnloadBankByName ("buch_foot"), Scr_WaitTill, the script interface's Sound_LoadBankByName ("buch_tank"), Scr_WaitTill, BroLvl_buchholz_SetEntFlag4000000, BroLvl_buchholz_StartThread_ent_f_b_PROLOGUE_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_Wait_774C30, the script interface's GScr_Delete, BroLvl_buchholz_DeleteLoop, the script interface's GScr_SaveCheckpoint ("chkpnt_event7"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_HudFadeAlpha, the script interface's ScrEnt_SetAnimname ("kelly"), the script interface's GScr_Delete; sets to 1 the byte +0x10 of an object it holds (the level object for a notify); threads of BroLvl_buchholz_SetCutsceneModels, BroScr_LetterboxFadeOn, BroLvl_buchholz_SetCharacterModels, BroLvl_buchholz_Event7Start; in an SEH frame, its script strings released
void BroLvl_buchholz_HashMapFindOrInsertB_ScrIface_Alloc_event_6(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00783690 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00783696 push 0xFFFFFFFF
    Push(c, 0x369263u);  // 00783698 push 0x369263
    Push(c, c.eax);  // 0078369D push eax
    W32(c.fs_base, c.esp);  // 0078369E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 007836A5 sub esp, 0x2C
    Push(c, c.ebp);  // 007836A8 push ebp
    Push(c, c.esi);  // 007836A9 push esi
    Push(c, c.edi);  // 007836AA push edi
    c.eax = 0xA5CEA129u;  // 007836AB mov eax, 0xA5CEA129
    Push(c, 0x0u);  // 007836B0 push 0x00
    c.ecx = 0x139B38F6u;  // 007836B2 mov ecx, 0x139B38F6
    Push(c, c.eax);  // 007836B7 push eax
    Push(c, c.ecx);  // 007836B8 push ecx
    CallAt(c, 0x0077ADA0, 0x007836BE);  // 007836B9 call 0x0077ADA0
    c.eax = R32(0x922078u);  // 007836BE mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 007836C3 add esp, 0x0C
    if (c.eax != 0) {  // 007836C8 jz 0x007836CF
        c.eax = c.eax + 0x4u;  // 007836CA add eax, 0x04
        goto loc_007836D1;  // 007836CD jmp 0x007836D1
    }
    c.eax = 0u;  // 007836CF xor eax, eax
loc_007836D1:
    c.esi = R32(c.eax);  // 007836D1 mov esi, [eax]
    Push(c, 0xCu);  // 007836D3 push 0x0C
    CallAt(c, R32(0x922928u), 0x007836DB);  // 007836D5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007836DB add esp, 0x04
    if (c.eax != 0) {  // 007836E0 jz 0x007836F4
        W32(c.eax, 0x7F5BA0u);  // 007836E2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7603C0u);  // 007836E8 mov dword ptr [eax+0x04], 0x7603C0
        W32(c.eax + 0x8u, c.esi);  // 007836EF mov [eax+0x08], esi
        goto loc_007836F6;  // 007836F2 jmp 0x007836F6
    }
    c.eax = 0u;  // 007836F4 xor eax, eax
loc_007836F6:
    Push(c, 0x0u);  // 007836F6 push 0x00
    Push(c, c.eax);  // 007836F8 push eax
    Push(c, c.esi);  // 007836F9 push esi
    Push(c, 0x0u);  // 007836FA push 0x00
    Push(c, 0x0u);  // 007836FC push 0x00
    Push(c, 0x0u);  // 007836FE push 0x00
    CallAt(c, R32(0x92216Cu), 0x00783706);  // 00783700 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00783706 add esp, 0x18
    Push(c, 0x821D04u);  // 00783709 push 0x821D04
    c.ecx = c.esp + 0x10u;  // 0078370E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00783717);  // 00783712 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 00783717 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x40u, 0x0u);  // 0078371D mov dword ptr [esp+0x40], 0x00
    if (ua != 0) {  // 00783725 jz 0x0078372C
        c.eax = c.eax + 0x6u;  // 00783727 add eax, 0x06
        goto loc_0078372E;  // 0078372A jmp 0x0078372E
    }
    c.eax = 0u;  // 0078372C xor eax, eax
loc_0078372E:
    Push(c, 0x0u);  // 0078372E push 0x00
    Push(c, 0x3F000000u);  // 00783730 push 0x3F000000
    Push(c, 0x3F000000u);  // 00783735 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 0078373A push 0x5B1AF321
    Push(c, c.eax);  // 0078373F push eax
    CallAt(c, R32(0x922A30u), 0x00783746);  // 00783740 call [0x00922A30]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00783746 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00783749 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0078374C lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00783750 mov edi, eax
    W32(c.esp + 0x40u, c.ebp);  // 00783752 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0078375B);  // 00783756 call 0x0011D640
    c.eax = R32(0x922078u);  // 0078375B mov eax, [0x00922078]
    if (c.eax != 0) {  // 00783762 jz 0x00783769
        c.ecx = c.eax + 0x4u;  // 00783764 lea ecx, [eax+0x04]
        goto loc_0078376B;  // 00783767 jmp 0x0078376B
    }
    c.ecx = 0u;  // 00783769 xor ecx, ecx
loc_0078376B:
    c.eax = 0x5B1AF321u;  // 0078376B mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00783770 push eax
    Push(c, c.ecx);  // 00783771 push ecx
    c.ecx = R32(c.ecx);  // 00783772 mov ecx, [ecx]
    c.eax = c.esp;  // 00783774 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00783776 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0078377A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00783781);  // 0078377C call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00783781 add esp, 0x04
    c.ecx = c.esp;  // 00783784 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00783786 mov [esp+0x20], esp
    Push(c, 0x821CF4u);  // 0078378A push 0x821CF4
    CallAt(c, 0x0011EB50, 0x00783794);  // 0078378F call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 00783794 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00783798 push edx
    CallAt(c, 0x00764E40, 0x0078379E);  // 00783799 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0078379E add esp, 0x08
    c.eax = 0xE2A210CFu;  // 007837A1 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007837A6 push eax
    Push(c, c.ecx);  // 007837A7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 007837A8 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 007837AC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007837AE mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 007837B2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007837B9);  // 007837B4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007837B9 add esp, 0x08
    Push(c, 0x83AB88u);  // 007837BC push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 007837C1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007837CA);  // 007837C5 call 0x0011EB50
    c.edx = R32(0x92208Cu);  // 007837CA mov edx, [0x0092208C]
    Push(c, c.edx);  // 007837D0 push edx
    c.eax = c.esp + 0x30u;  // 007837D1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 007837D5 push eax
    W32(c.esp + 0x48u, 0x1u);  // 007837D6 mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x922B20u), 0x007837E4);  // 007837DE call [0x00922B20]
    c.ecx = R32(c.eax);  // 007837E4 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 007837E6 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 007837EA mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 007837ED mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 007837F1 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 007837F4 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 007837F6 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 007837FA push ecx
    c.edx = c.esp + 0x1Cu;  // 007837FB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007837FF push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00783800 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222F0u), 0x0078380A);  // 00783804 call [0x009222F0]
    c.ecx = R32(0x922078u);  // 0078380A mov ecx, [0x00922078]
    W32(c.ecx + 0x92Cu, c.eax);  // 00783810 mov [ecx+0x92C], eax
    c.esp = c.esp + 0x14u;  // 00783816 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00783819 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebp);  // 0078381D mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00783826);  // 00783821 call 0x0011D640
    c.edx = R32(0x922078u);  // 00783826 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x92Cu);  // 0078382C mov eax, [edx+0x92C]
    Push(c, c.eax);  // 00783832 push eax
    c.eax = R32(0x92208Cu);  // 00783833 mov eax, [0x0092208C]
    Push(c, c.eax);  // 00783838 push eax
    CallAt(c, R32(0x9224FCu), 0x0078383F);  // 00783839 call [0x009224FC]
    c.eax = R32(0x922EC0u);  // 0078383F mov eax, [0x00922EC0]
    c.ecx = c.esp + 0x18u;  // 00783844 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00783848 push ecx
    c.edx = c.esp + 0x18u;  // 00783849 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0078384D push edx
    W32(c.esp + 0x1Cu, c.eax);  // 0078384E mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 00783852 mov [esp+0x20], eax
    CallAt(c, 0x007695C0, 0x0078385B);  // 00783856 call 0x007695C0
    c.esp = c.esp + 0xCu;  // 0078385B add esp, 0x0C
    c.ecx = c.esp;  // 0078385E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00783860 mov [esp+0x20], esp
    Push(c, 0x820B08u);  // 00783864 push 0x820B08
    CallAt(c, 0x0011EB50, 0x0078386E);  // 00783869 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0078386E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00783872 push eax
    CallAt(c, 0x00764E40, 0x00783878);  // 00783873 call 0x00764E40
    c.ecx = R32(0x922EA4u);  // 00783878 mov ecx, [0x00922EA4]
    c.eax = R32(0x92208Cu);  // 0078387E mov eax, [0x0092208C]
    c.esp = c.esp + 0x8u;  // 00783883 add esp, 0x08
    Push(c, c.ecx);  // 00783886 push ecx
    Push(c, c.ecx);  // 00783887 push ecx
    c.edx = R32(c.esp + 0x24u);  // 00783888 mov edx, [esp+0x24]
    c.ecx = c.esp;  // 0078388C mov ecx, esp
    W32(c.ecx, c.edx);  // 0078388E mov [ecx], edx
    Push(c, c.ecx);  // 00783890 push ecx
    c.ecx = c.esp;  // 00783891 mov ecx, esp
    W32(c.ecx, c.eax);  // 00783893 mov [ecx], eax
    CallAt(c, 0x00765470, 0x0078389A);  // 00783895 call 0x00765470
    c.eax = R32(0x922078u);  // 0078389A mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 0078389F add esp, 0x0C
    if (c.eax != 0) {  // 007838A4 jz 0x007838AB
        c.eax = c.eax + 0x4u;  // 007838A6 add eax, 0x04
        goto loc_007838AD;  // 007838A9 jmp 0x007838AD
    }
    c.eax = 0u;  // 007838AB xor eax, eax
loc_007838AD:
    LoadSS(c, 0, R32(0x83EB24u));  // 007838AD movss xmm0, dword ptr [0x0083EB24]
    c.esi = R32(c.eax);  // 007838B5 mov esi, [eax]
    Push(c, 0x14u);  // 007838B7 push 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007838B9 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x007838C5);  // 007838BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007838C5 add esp, 0x04
    if (c.eax != 0) {  // 007838CA jz 0x007838E9
        c.ecx = R32(c.esp + 0x1Cu);  // 007838CC mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4BE4u);  // 007838D0 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 007838D6 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 007838DD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 007838E0 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 007838E3 mov byte ptr [eax+0x10], 0x01
        goto loc_007838EB;  // 007838E7 jmp 0x007838EB
    }
    c.eax = 0u;  // 007838E9 xor eax, eax
loc_007838EB:
    Push(c, 0x0u);  // 007838EB push 0x00
    Push(c, c.eax);  // 007838ED push eax
    Push(c, c.esi);  // 007838EE push esi
    Push(c, 0x0u);  // 007838EF push 0x00
    Push(c, 0x0u);  // 007838F1 push 0x00
    Push(c, 0x0u);  // 007838F3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007838FB);  // 007838F5 call [0x0092216C]
    CallAt(c, 0x00761D60, 0x00783900);  // 007838FB call 0x00761D60
    c.edx = R32(c.esp + 0x24u);  // 00783900 mov edx, [esp+0x24]
    Push(c, c.edx);  // 00783904 push edx
    CallAt(c, R32(0x9221ECu), 0x0078390B);  // 00783905 call [0x009221EC]
    c.eax = R32(c.esp + 0x2Cu);  // 0078390B mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0078390F push eax
    CallAt(c, R32(0x9221ECu), 0x00783916);  // 00783910 call [0x009221EC]
    Push(c, 0x0u);  // 00783916 push 0x00
    Push(c, 0xF95C2FCFu);  // 00783918 push 0xF95C2FCF
    Push(c, c.edi);  // 0078391D push edi
    CallAt(c, R32(0x922A34u), 0x00783924);  // 0078391E call [0x00922A34]
    c.eax = R32(0x922078u);  // 00783924 mov eax, [0x00922078]
    c.esp = c.esp + 0x2Cu;  // 00783929 add esp, 0x2C
    if (c.eax != 0) {  // 0078392E jz 0x00783935
        c.eax = c.eax + 0x4u;  // 00783930 add eax, 0x04
        goto loc_00783937;  // 00783933 jmp 0x00783937
    }
    c.eax = 0u;  // 00783935 xor eax, eax
loc_00783937:
    c.esi = R32(c.eax);  // 00783937 mov esi, [eax]
    Push(c, 0xCu);  // 00783939 push 0x0C
    CallAt(c, R32(0x922928u), 0x00783941);  // 0078393B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00783941 add esp, 0x04
    if (c.eax != 0) {  // 00783946 jz 0x0078395A
        W32(c.eax, 0x7F5BA0u);  // 00783948 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7649D0u);  // 0078394E mov dword ptr [eax+0x04], 0x7649D0
        W32(c.eax + 0x8u, c.esi);  // 00783955 mov [eax+0x08], esi
        goto loc_0078395C;  // 00783958 jmp 0x0078395C
    }
    c.eax = 0u;  // 0078395A xor eax, eax
loc_0078395C:
    Push(c, 0x0u);  // 0078395C push 0x00
    Push(c, c.eax);  // 0078395E push eax
    Push(c, c.esi);  // 0078395F push esi
    Push(c, 0x0u);  // 00783960 push 0x00
    Push(c, 0x0u);  // 00783962 push 0x00
    Push(c, 0x0u);  // 00783964 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078396C);  // 00783966 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0078396C add esp, 0x18
    Push(c, 0x821CE8u);  // 0078396F push 0x821CE8
    c.ecx = c.esp + 0x14u;  // 00783974 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0078397D);  // 00783978 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0078397D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00783981 push ecx
    W32(c.esp + 0x44u, 0x2u);  // 00783982 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x92231Cu), 0x00783990);  // 0078398A call [0x0092231C]
    c.esp = c.esp + 0x4u;  // 00783990 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00783993 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 00783997 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x007839A0);  // 0078399B call 0x0011D640
    c.eax = R32(0x922078u);  // 007839A0 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007839A7 jz 0x007839AE
        c.ecx = c.eax + 0x4u;  // 007839A9 lea ecx, [eax+0x04]
        goto loc_007839B0;  // 007839AC jmp 0x007839B0
    }
    c.ecx = 0u;  // 007839AE xor ecx, ecx
loc_007839B0:
    c.edx = R32(c.ecx);  // 007839B0 mov edx, [ecx]
    c.eax = 0x64C42077u;  // 007839B2 mov eax, 0x64C42077
    Push(c, c.eax);  // 007839B7 push eax
    Push(c, c.ecx);  // 007839B8 push ecx
    c.eax = c.esp;  // 007839B9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007839BB mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 007839BF mov [eax], edx
    CallAt(c, 0x0011E570, 0x007839C6);  // 007839C1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007839C6 add esp, 0x08
    Push(c, 0x821CDCu);  // 007839C9 push 0x821CDC
    c.ecx = c.esp + 0x14u;  // 007839CE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007839D7);  // 007839D2 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007839D7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007839DB push eax
    W32(c.esp + 0x44u, 0x3u);  // 007839DC mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x922318u), 0x007839EA);  // 007839E4 call [0x00922318]
    c.esp = c.esp + 0x4u;  // 007839EA add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 007839ED lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 007839F1 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x007839FA);  // 007839F5 call 0x0011D640
    c.eax = R32(0x922078u);  // 007839FA mov eax, [0x00922078]
    if (c.eax != 0) {  // 00783A01 jz 0x00783A08
        c.ecx = c.eax + 0x4u;  // 00783A03 lea ecx, [eax+0x04]
        goto loc_00783A0A;  // 00783A06 jmp 0x00783A0A
    }
    c.ecx = 0u;  // 00783A08 xor ecx, ecx
loc_00783A0A:
    c.eax = 0xF95C2FCFu;  // 00783A0A mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 00783A0F push eax
    Push(c, c.ecx);  // 00783A10 push ecx
    c.ecx = R32(c.ecx);  // 00783A11 mov ecx, [ecx]
    c.eax = c.esp;  // 00783A13 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00783A15 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00783A19 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00783A20);  // 00783A1B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00783A20 add esp, 0x08
    CallAt(c, 0x00761DD0, 0x00783A28);  // 00783A23 call 0x00761DD0
    c.eax = R32(0x922078u);  // 00783A28 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00783A2F jz 0x00783A36
        c.ecx = c.eax + 0x4u;  // 00783A31 lea ecx, [eax+0x04]
        goto loc_00783A38;  // 00783A34 jmp 0x00783A38
    }
    c.ecx = 0u;  // 00783A36 xor ecx, ecx
loc_00783A38:
    LoadSS(c, 0, R32(0x83EB24u));  // 00783A38 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 00783A40 push ecx
    c.eax = c.esp;  // 00783A41 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00783A43 mov [esp+0x20], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00783A47 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 00783A4B mov edx, [ecx]
    Push(c, c.ecx);  // 00783A4D push ecx
    c.eax = c.esp;  // 00783A4E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00783A50 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00783A54 mov [eax], edx
    CallAt(c, 0x00765620, 0x00783A5B);  // 00783A56 call 0x00765620
    c.eax = R32(0x922078u);  // 00783A5B mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00783A60 add esp, 0x08
    if (c.eax != 0) {  // 00783A65 jz 0x00783A6C
        c.eax = c.eax + 0x4u;  // 00783A67 add eax, 0x04
        goto loc_00783A6E;  // 00783A6A jmp 0x00783A6E
    }
    c.eax = 0u;  // 00783A6C xor eax, eax
loc_00783A6E:
    c.esi = R32(c.eax);  // 00783A6E mov esi, [eax]
    Push(c, 0xCu);  // 00783A70 push 0x0C
    CallAt(c, R32(0x922928u), 0x00783A78);  // 00783A72 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00783A78 add esp, 0x04
    if (c.eax != 0) {  // 00783A7D jz 0x00783A91
        W32(c.eax, 0x7F5BA0u);  // 00783A7F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x760540u);  // 00783A85 mov dword ptr [eax+0x04], 0x760540
        W32(c.eax + 0x8u, c.esi);  // 00783A8C mov [eax+0x08], esi
        goto loc_00783A93;  // 00783A8F jmp 0x00783A93
    }
    c.eax = 0u;  // 00783A91 xor eax, eax
loc_00783A93:
    Push(c, 0x0u);  // 00783A93 push 0x00
    Push(c, c.eax);  // 00783A95 push eax
    Push(c, c.esi);  // 00783A96 push esi
    Push(c, 0x0u);  // 00783A97 push 0x00
    Push(c, 0x0u);  // 00783A99 push 0x00
    Push(c, 0x0u);  // 00783A9B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00783AA3);  // 00783A9D call [0x0092216C]
    c.eax = R32(0x922078u);  // 00783AA3 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00783AA8 add esp, 0x18
    if (c.eax != 0) {  // 00783AAD jz 0x00783AB4
        c.ecx = c.eax + 0x4u;  // 00783AAF lea ecx, [eax+0x04]
        goto loc_00783AB6;  // 00783AB2 jmp 0x00783AB6
    }
    c.ecx = 0u;  // 00783AB4 xor ecx, ecx
loc_00783AB6:
    Push(c, c.ecx);  // 00783AB6 push ecx
    c.ecx = R32(c.ecx);  // 00783AB7 mov ecx, [ecx]
    c.eax = c.esp;  // 00783AB9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00783ABB mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00783ABF mov [eax], ecx
    CallAt(c, 0x00774C30, 0x00783AC6);  // 00783AC1 call 0x00774C30
    c.edx = R32(0x922078u);  // 00783AC6 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x1D0u);  // 00783ACC mov eax, [edx+0x1D0]
    Push(c, c.eax);  // 00783AD2 push eax
    CallAt(c, R32(0x922540u), 0x00783AD9);  // 00783AD3 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00783AD9 add esp, 0x08
    CallAt(c, 0x0076FF70, 0x00783AE1);  // 00783ADC call 0x0076FF70
    Push(c, 0x821CCCu);  // 00783AE1 push 0x821CCC
    c.ecx = c.esp + 0x14u;  // 00783AE6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00783AEF);  // 00783AEA call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00783AEF mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x40u, 0x4u);  // 00783AF5 mov dword ptr [esp+0x40], 0x04
    if (ua != 0) {  // 00783AFD jz 0x00783B04
        c.eax = c.eax + 0x6u;  // 00783AFF add eax, 0x06
        goto loc_00783B06;  // 00783B02 jmp 0x00783B06
    }
    c.eax = 0u;  // 00783B04 xor eax, eax
loc_00783B06:
    Push(c, c.eax);  // 00783B06 push eax
    CallAt(c, R32(0x922320u), 0x00783B0D);  // 00783B07 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00783B0D add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00783B10 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 00783B14 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00783B1D);  // 00783B18 call 0x0011D640
    c.eax = R32(0x922078u);  // 00783B1D mov eax, [0x00922078]
    if (c.eax != 0) {  // 00783B24 jz 0x00783B2B
        c.eax = c.eax + 0x4u;  // 00783B26 add eax, 0x04
        goto loc_00783B2D;  // 00783B29 jmp 0x00783B2D
    }
    c.eax = 0u;  // 00783B2B xor eax, eax
loc_00783B2D:
    c.esi = R32(c.eax);  // 00783B2D mov esi, [eax]
    Push(c, 0xCu);  // 00783B2F push 0x0C
    CallAt(c, R32(0x922928u), 0x00783B37);  // 00783B31 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00783B37 add esp, 0x04
    if (c.eax != 0) {  // 00783B3C jz 0x00783B50
        W32(c.eax, 0x7F5BA0u);  // 00783B3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x783210u);  // 00783B44 mov dword ptr [eax+0x04], 0x783210
        W32(c.eax + 0x8u, c.esi);  // 00783B4B mov [eax+0x08], esi
        goto loc_00783B52;  // 00783B4E jmp 0x00783B52
    }
    c.eax = 0u;  // 00783B50 xor eax, eax
loc_00783B52:
    Push(c, 0x0u);  // 00783B52 push 0x00
    Push(c, c.eax);  // 00783B54 push eax
    Push(c, c.esi);  // 00783B55 push esi
    Push(c, 0x0u);  // 00783B56 push 0x00
    Push(c, 0x0u);  // 00783B58 push 0x00
    Push(c, 0x0u);  // 00783B5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00783B62);  // 00783B5C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00783B62 add esp, 0x18
    CallAt(c, 0x00762B10, 0x00783B6A);  // 00783B65 call 0x00762B10
    Push(c, 0x7F6024u);  // 00783B6A push 0x7F6024
    c.ecx = c.esp + 0x18u;  // 00783B6F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00783B78);  // 00783B73 call 0x0011EB50
    c.esi = R32(0x922078u);  // 00783B78 mov esi, [0x00922078]
    Push(c, c.ecx);  // 00783B7E push ecx
    c.eax = c.esp + 0x18u;  // 00783B7F lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00783B83 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00783B85 mov [esp+0x20], esp
    Push(c, c.eax);  // 00783B89 push eax
    W32(c.esp + 0x48u, 0x5u);  // 00783B8A mov dword ptr [esp+0x48], 0x05
    c.esi = c.esi + 0x868u;  // 00783B92 add esi, 0x868
    CallAt(c, 0x0011D5E0, 0x00783B9D);  // 00783B98 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 00783B9D mov ecx, [esi]
    Push(c, c.ecx);  // 00783B9F push ecx
    CallAt(c, R32(0x922C44u), 0x00783BA6);  // 00783BA0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00783BA6 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00783BA9 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebp);  // 00783BAD mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00783BB6);  // 00783BB1 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 00783BB6 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00783BBA push edx
    CallAt(c, R32(0x922540u), 0x00783BC1);  // 00783BBB call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 00783BC1 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 00783BC5 add esp, 0x04
    c.edi = Pop(c);  // 00783BC8 pop edi
    c.esi = Pop(c);  // 00783BC9 pop esi
    W32(c.fs_base, c.ecx);  // 00783BCA mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00783BD1 pop ebp
    c.esp = c.esp + 0x38u;  // 00783BD2 add esp, 0x38
    return Ret(c);  // 00783BD5 ret
}

// BroLvl_buchholz_SpawnSherman (00785C20): calls BroLvl_buchholz_GetEntArrayFirst ("sherman1"), the script interface's ScrEnt_SetHealth, ScrField_ha22fa6ba, ScrField_h147beb00, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_AttachPath, BroLvl_buchholz_HashMapFindOrInsertC, the script interface's GScr_GetEntArray ("sherman2"), ScrCall_ScrVehNode_GetTargetname, BroLvl_buchholz_RunOn_779370 ("sherman_special"), the script interface's GScr_Vehicle_AttachPath, the script interface's ScrEnt_SetHealth, the script interface's GScr_Delete, Scr_WaitFrames, ScrCall_ScrVehNode_GetTargetname, BroLvl_buchholz_RunOn_779370 ("sherman"), ScrField_ha22fa6ba, ScrField_h147beb00, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_TankInit_2, ScrField_Default_2F68C7A5, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_buchholz_HashMapFindOrInsertC (11 times), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xFD2768EA); threads of BroScr_TankInit_2, BroLvl_buchholz_Ev3BarnExploder, BroLvl_buchholz_Ev4Mg42Nest2, BroLvl_buchholz_Ev5FinalWave, BroLvl_buchholz_Ev4PanzerGuys; in an SEH frame, its script strings released
void BroLvl_buchholz_SpawnSherman(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00785C20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00785C26 push 0xFFFFFFFF
    Push(c, 0x369371u);  // 00785C28 push 0x369371
    Push(c, c.eax);  // 00785C2D push eax
    c.eax = R32(c.esp + 0x14u);  // 00785C2E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00785C32 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00785C39 sub esp, 0x0C
    Push(c, c.esi);  // 00785C3C push esi
    Push(c, c.edi);  // 00785C3D push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 00785C3E or edi, 0xFFFFFFFF
    if (c.eax == c.edi) goto loc_00785DD3;  // 00785C43 jz 0x00785DD3
    Push(c, c.ecx);  // 00785C49 push ecx
    c.ecx = c.esp;  // 00785C4A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00785C4C mov [esp+0x0C], esp
    Push(c, 0x821F44u);  // 00785C50 push 0x821F44
    CallAt(c, 0x0011EB50, 0x00785C5A);  // 00785C55 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00785C5A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00785C5E push eax
    CallAt(c, 0x00764E40, 0x00785C64);  // 00785C5F call 0x00764E40
    c.ecx = R32(c.eax);  // 00785C64 mov ecx, [eax]
    c.edx = R32(0x922078u);  // 00785C66 mov edx, [0x00922078]
    W32(c.edx + 0x918u, c.ecx);  // 00785C6C mov [edx+0x918], ecx
    c.eax = R32(0x922078u);  // 00785C72 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x918u);  // 00785C77 mov ecx, [eax+0x918]
    Push(c, 0x3E8u);  // 00785C7D push 0x3E8
    Push(c, c.ecx);  // 00785C82 push ecx
    CallAt(c, R32(0x922B94u), 0x00785C89);  // 00785C83 call [0x00922B94]
    c.edx = R32(0x922078u);  // 00785C89 mov edx, [0x00922078]
    c.ecx = R32(c.edx + 0x918u);  // 00785C8F mov ecx, [edx+0x918]
    c.esp = c.esp + 0xCu;  // 00785C95 add esp, 0x0C
    c.eax = c.esp;  // 00785C98 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00785C9A mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00785C9E mov [eax], ecx
    CallAt(c, 0x00129ED0, 0x00785CA5);  // 00785CA0 call 0x00129ED0
    LoadSS(c, 0, R32(0x83EF08u));  // 00785CA5 movss xmm0, dword ptr [0x0083EF08]
    W32(c.eax, c.xmm[0].u[0]);  // 00785CAD movss [eax], xmm0
    c.edx = R32(0x922078u);  // 00785CB1 mov edx, [0x00922078]
    c.ecx = R32(c.edx + 0x918u);  // 00785CB7 mov ecx, [edx+0x918]
    c.eax = c.esp;  // 00785CBD mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00785CBF mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00785CC3 mov [eax], ecx
    CallAt(c, 0x0012DA10, 0x00785CCA);  // 00785CC5 call 0x0012DA10
    W32(c.eax, 0x0u);  // 00785CCA mov dword ptr [eax], 0x00
    c.edx = R32(0x922078u);  // 00785CD0 mov edx, [0x00922078]
    c.esi = R32(c.edx + 0x918u);  // 00785CD6 mov esi, [edx+0x918]
    Push(c, 0xCu);  // 00785CDC push 0x0C
    CallAt(c, R32(0x922928u), 0x00785CE4);  // 00785CDE call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00785CE4 add esp, 0x08
    if (c.eax != 0) {  // 00785CE9 jz 0x00785CFD
        W32(c.eax, 0x7F5BA0u);  // 00785CEB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x766FA0u);  // 00785CF1 mov dword ptr [eax+0x04], 0x766FA0
        W32(c.eax + 0x8u, c.esi);  // 00785CF8 mov [eax+0x08], esi
        goto loc_00785CFF;  // 00785CFB jmp 0x00785CFF
    }
    c.eax = 0u;  // 00785CFD xor eax, eax
loc_00785CFF:
    Push(c, 0x0u);  // 00785CFF push 0x00
    Push(c, c.eax);  // 00785D01 push eax
    Push(c, c.esi);  // 00785D02 push esi
    Push(c, 0x0u);  // 00785D03 push 0x00
    Push(c, 0x0u);  // 00785D05 push 0x00
    Push(c, 0x0u);  // 00785D07 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00785D0F);  // 00785D09 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00785D0F add esp, 0x18
    Push(c, 0x7F7820u);  // 00785D12 push 0x7F7820
    c.ecx = c.esp + 0xCu;  // 00785D17 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00785D20);  // 00785D1B call 0x0011EB50
    Push(c, c.eax);  // 00785D20 push eax
    Push(c, c.ecx);  // 00785D21 push ecx
    c.ecx = R32(0x922078u);  // 00785D22 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x918u);  // 00785D28 mov edx, [ecx+0x918]
    c.eax = c.esp;  // 00785D2E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00785D30 mov [esp+0x14], esp
    Push(c, 0x1673C0u);  // 00785D34 push 0x1673C0
    Push(c, 0x0u);  // 00785D39 push 0x00
    Push(c, 0x0u);  // 00785D3B push 0x00
    Push(c, 0x0u);  // 00785D3D push 0x00
    Push(c, 0x0u);  // 00785D3F push 0x00
    W32(c.esp + 0x38u, 0x0u);  // 00785D41 mov dword ptr [esp+0x38], 0x00
    W32(c.eax, c.edx);  // 00785D49 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00785D50);  // 00785D4B call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00785D50 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 00785D53 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 00785D57 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00785D60);  // 00785D5B call 0x0011D640
    c.eax = R32(0x922078u);  // 00785D60 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x918u);  // 00785D65 mov eax, [eax+0x918]
    Push(c, c.eax);  // 00785D6B push eax
    CallAt(c, 0x0011DB20, 0x00785D71);  // 00785D6C call 0x0011DB20
    c.esi = c.eax;  // 00785D71 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00785D73 add esp, 0x04
    if (c.esi == 0) {  // 00785D78 jnz 0x00785D7F
        c.esi = 0x922E94u;  // 00785D7A mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00785D7F push 0xFD2768EA
    c.ecx = c.esi;  // 00785D84 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00785D8B);  // 00785D86 call 0x0011DB70
    if (c.eax == 0) {  // 00785D8D jnz 0x00785D9C
        Push(c, c.edi);  // 00785D8F push edi
        Push(c, 0xFD2768EAu);  // 00785D90 push 0xFD2768EA
        c.ecx = c.esi;  // 00785D95 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00785D9C);  // 00785D97 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x28u);  // 00785D9C mov ecx, [esp+0x28]
    W32(c.eax, c.ecx);  // 00785DA0 mov [eax], ecx
    c.edx = R32(0x922078u);  // 00785DA2 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 00785DA8 mov eax, [edx+0x918]
    c.ecx = c.esp + 0x28u;  // 00785DAE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00785DB2 push ecx
    Push(c, c.eax);  // 00785DB3 push eax
    CallAt(c, R32(0x92287Cu), 0x00785DBA);  // 00785DB4 call [0x0092287C]
    c.eax = 0xDAA5B575u;  // 00785DBA mov eax, 0xDAA5B575
    Push(c, 0x768E70u);  // 00785DBF push 0x768E70
    c.ecx = 0xCD170A73u;  // 00785DC4 mov ecx, 0xCD170A73
    Push(c, c.eax);  // 00785DC9 push eax
    Push(c, c.ecx);  // 00785DCA push ecx
    CallAt(c, 0x0077CCD0, 0x00785DD0);  // 00785DCB call 0x0077CCD0
    c.esp = c.esp + 0x14u;  // 00785DD0 add esp, 0x14
loc_00785DD3:
    if (R32(c.esp + 0x2Cu) == c.edi) goto loc_007861A4;  // 00785DD7 jz 0x007861A4
    Push(c, 0x821F38u);  // 00785DDD push 0x821F38
    c.ecx = c.esp + 0xCu;  // 00785DE2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00785DEB);  // 00785DE6 call 0x0011EB50
    Push(c, 0x1u);  // 00785DEB push 0x01
    Push(c, 0x0u);  // 00785DED push 0x00
    Push(c, 0x0u);  // 00785DEF push 0x00
    c.edx = c.esp + 0x14u;  // 00785DF1 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00785DF5 push 0xD786B4C
    Push(c, c.edx);  // 00785DFA push edx
    W32(c.esp + 0x30u, 0x1u);  // 00785DFB mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x00785E09);  // 00785E03 call [0x009221C4]
    c.ecx = R32(0x922078u);  // 00785E09 mov ecx, [0x00922078]
    W32(c.ecx + 0x878u, c.eax);  // 00785E0F mov [ecx+0x878], eax
    c.esp = c.esp + 0x14u;  // 00785E15 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00785E18 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 00785E1C mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00785E25);  // 00785E20 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 00785E25 mov al, byte ptr [esp+0x30]
    if ((c.eax & 0xFF) == 0) goto loc_00785F01;  // 00785E2B jz 0x00785F01
    c.edx = R32(0x922078u);  // 00785E31 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 00785E37 mov eax, [edx+0x878]
    Push(c, c.eax);  // 00785E3D push eax
    CallAt(c, R32(0x922214u), 0x00785E44);  // 00785E3E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00785E44 add esp, 0x04
    ua = c.eax;
    c.eax = R32(0x922078u);  // 00785E49 mov eax, [0x00922078]
    if (ua != 0) goto loc_00785ECC;  // 00785E4E jnz 0x00785ECC
    if (c.eax != 0) {  // 00785E52 jz 0x00785E59
        c.esi = c.eax + 0x4u;  // 00785E54 lea esi, [eax+0x04]
        goto loc_00785E5B;  // 00785E57 jmp 0x00785E5B
    }
    c.esi = 0u;  // 00785E59 xor esi, esi
loc_00785E5B:
    c.xmm[0] = X86Xmm{};  // 00785E5B xorps xmm0, xmm0
    Push(c, c.ecx);  // 00785E5E push ecx
    c.eax = c.esp;  // 00785E5F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00785E61 mov [esp+0x10], esp
    Push(c, c.ecx);  // 00785E65 push ecx
    W32(c.eax, 0x3E8u);  // 00785E66 mov dword ptr [eax], 0x3E8
    W32(c.esp + 0x14u, c.esp);  // 00785E6C mov [esp+0x14], esp
    c.eax = c.esp;  // 00785E70 mov eax, esp
    Push(c, c.ecx);  // 00785E72 push ecx
    c.ecx = c.esp;  // 00785E73 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00785E75 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00785E79 push ecx
    c.ecx = c.esp + 0x3Cu;  // 00785E7A lea ecx, [esp+0x3C]
    W32(c.eax, c.xmm[0].u[0]);  // 00785E7E movss [eax], xmm0
    CallAt(c, 0x00119B70, 0x00785E87);  // 00785E82 call 0x00119B70
    Push(c, c.ecx);  // 00785E87 push ecx
    c.ecx = c.esp;  // 00785E88 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00785E8A mov [esp+0x18], esp
    Push(c, 0x821080u);  // 00785E8E push 0x821080
    W32(c.esp + 0x30u, 0x2u);  // 00785E93 mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EB50, 0x00785EA0);  // 00785E9B call 0x0011EB50
    c.edx = R32(c.esi);  // 00785EA0 mov edx, [esi]
    Push(c, c.ecx);  // 00785EA2 push ecx
    c.eax = c.esp;  // 00785EA3 mov eax, esp
    W32(c.eax, c.edx);  // 00785EA5 mov [eax], edx
    c.eax = c.esp + 0x24u;  // 00785EA7 lea eax, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 00785EAB mov [esp+0x20], esp
    Push(c, c.eax);  // 00785EAF push eax
    W32(c.esp + 0x34u, c.edi);  // 00785EB0 mov [esp+0x34], edi
    CallAt(c, 0x00779370, 0x00785EB9);  // 00785EB4 call 0x00779370
    c.ecx = R32(c.eax);  // 00785EB9 mov ecx, [eax]
    c.edx = R32(0x922078u);  // 00785EBB mov edx, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00785EC1 add esp, 0x18
    W32(c.edx + 0x878u, c.ecx);  // 00785EC4 mov [edx+0x878], ecx
    goto loc_00785EE1;  // 00785ECA jmp 0x00785EE1
loc_00785ECC:
    c.eax = R32(c.eax + 0x878u);  // 00785ECC mov eax, [eax+0x878]
    c.ecx = c.esp + 0x2Cu;  // 00785ED2 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00785ED6 push ecx
    Push(c, c.eax);  // 00785ED7 push eax
    CallAt(c, R32(0x92287Cu), 0x00785EDE);  // 00785ED8 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 00785EDE add esp, 0x08
loc_00785EE1:
    c.edx = R32(0x922078u);  // 00785EE1 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 00785EE7 mov eax, [edx+0x878]
    Push(c, 0x3E8u);  // 00785EED push 0x3E8
    Push(c, c.eax);  // 00785EF2 push eax
    CallAt(c, R32(0x922B94u), 0x00785EF9);  // 00785EF3 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00785EF9 add esp, 0x08
    goto loc_00785F9D;  // 00785EFC jmp 0x00785F9D
loc_00785F01:
    c.ecx = R32(0x922078u);  // 00785F01 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x878u);  // 00785F07 mov eax, [ecx+0x878]
    Push(c, c.eax);  // 00785F0D push eax
    CallAt(c, R32(0x922540u), 0x00785F14);  // 00785F0E call [0x00922540]
    Push(c, 0x0u);  // 00785F14 push 0x00
    CallAt(c, 0x0011E540, 0x00785F1B);  // 00785F16 call 0x0011E540
    c.eax = R32(0x922078u);  // 00785F1B mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00785F20 add esp, 0x08
    if (c.eax != 0) {  // 00785F25 jz 0x00785F2C
        c.esi = c.eax + 0x4u;  // 00785F27 lea esi, [eax+0x04]
        goto loc_00785F2E;  // 00785F2A jmp 0x00785F2E
    }
    c.esi = 0u;  // 00785F2C xor esi, esi
loc_00785F2E:
    c.xmm[0] = X86Xmm{};  // 00785F2E xorps xmm0, xmm0
    Push(c, c.ecx);  // 00785F31 push ecx
    c.eax = c.esp;  // 00785F32 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00785F34 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00785F38 push ecx
    W32(c.eax, 0x3E8u);  // 00785F39 mov dword ptr [eax], 0x3E8
    W32(c.esp + 0x18u, c.esp);  // 00785F3F mov [esp+0x18], esp
    c.eax = c.esp;  // 00785F43 mov eax, esp
    Push(c, c.ecx);  // 00785F45 push ecx
    c.edx = c.esp;  // 00785F46 mov edx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00785F48 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00785F4C push edx
    c.ecx = c.esp + 0x3Cu;  // 00785F4D lea ecx, [esp+0x3C]
    W32(c.eax, c.xmm[0].u[0]);  // 00785F51 movss [eax], xmm0
    CallAt(c, 0x00119B70, 0x00785F5A);  // 00785F55 call 0x00119B70
    Push(c, c.ecx);  // 00785F5A push ecx
    c.ecx = c.esp;  // 00785F5B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00785F5D mov [esp+0x1C], esp
    Push(c, 0x7F7594u);  // 00785F61 push 0x7F7594
    W32(c.esp + 0x30u, 0x3u);  // 00785F66 mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x0011EB50, 0x00785F73);  // 00785F6E call 0x0011EB50
    Push(c, c.ecx);  // 00785F73 push ecx
    c.ecx = R32(c.esi);  // 00785F74 mov ecx, [esi]
    c.eax = c.esp;  // 00785F76 mov eax, esp
    c.edx = c.esp + 0x1Cu;  // 00785F78 lea edx, [esp+0x1C]
    W32(c.esp + 0x24u, c.esp);  // 00785F7C mov [esp+0x24], esp
    Push(c, c.edx);  // 00785F80 push edx
    W32(c.eax, c.ecx);  // 00785F81 mov [eax], ecx
    W32(c.esp + 0x34u, c.edi);  // 00785F83 mov [esp+0x34], edi
    CallAt(c, 0x00779370, 0x00785F8C);  // 00785F87 call 0x00779370
    c.eax = R32(c.eax);  // 00785F8C mov eax, [eax]
    c.ecx = R32(0x922078u);  // 00785F8E mov ecx, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00785F94 add esp, 0x18
    W32(c.ecx + 0x878u, c.eax);  // 00785F97 mov [ecx+0x878], eax
loc_00785F9D:
    c.edx = R32(0x922078u);  // 00785F9D mov edx, [0x00922078]
    Push(c, c.ecx);  // 00785FA3 push ecx
    c.ecx = R32(c.edx + 0x878u);  // 00785FA4 mov ecx, [edx+0x878]
    c.eax = c.esp;  // 00785FAA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00785FAC mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00785FB0 mov [eax], ecx
    CallAt(c, 0x00129ED0, 0x00785FB7);  // 00785FB2 call 0x00129ED0
    LoadSS(c, 0, R32(0x83EF08u));  // 00785FB7 movss xmm0, dword ptr [0x0083EF08]
    W32(c.eax, c.xmm[0].u[0]);  // 00785FBF movss [eax], xmm0
    c.edx = R32(0x922078u);  // 00785FC3 mov edx, [0x00922078]
    c.ecx = R32(c.edx + 0x878u);  // 00785FC9 mov ecx, [edx+0x878]
    c.eax = c.esp;  // 00785FCF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00785FD1 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00785FD5 mov [eax], ecx
    CallAt(c, 0x0012DA10, 0x00785FDC);  // 00785FD7 call 0x0012DA10
    W32(c.eax, 0x0u);  // 00785FDC mov dword ptr [eax], 0x00
    c.edx = R32(0x922078u);  // 00785FE2 mov edx, [0x00922078]
    c.esi = R32(c.edx + 0x878u);  // 00785FE8 mov esi, [edx+0x878]
    Push(c, 0xCu);  // 00785FEE push 0x0C
    CallAt(c, R32(0x922928u), 0x00785FF6);  // 00785FF0 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00785FF6 add esp, 0x08
    if (c.eax != 0) {  // 00785FFB jz 0x0078600F
        W32(c.eax, 0x7F5BA0u);  // 00785FFD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x766FA0u);  // 00786003 mov dword ptr [eax+0x04], 0x766FA0
        W32(c.eax + 0x8u, c.esi);  // 0078600A mov [eax+0x08], esi
        goto loc_00786011;  // 0078600D jmp 0x00786011
    }
    c.eax = 0u;  // 0078600F xor eax, eax
loc_00786011:
    Push(c, 0x0u);  // 00786011 push 0x00
    Push(c, c.eax);  // 00786013 push eax
    Push(c, c.esi);  // 00786014 push esi
    Push(c, 0x0u);  // 00786015 push 0x00
    Push(c, 0x0u);  // 00786017 push 0x00
    Push(c, 0x0u);  // 00786019 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00786021);  // 0078601B call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00786021 add esp, 0x14
    c.ecx = c.esp;  // 00786024 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00786026 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 0078602A push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00786034);  // 0078602F call 0x0011D5E0
    Push(c, c.ecx);  // 00786034 push ecx
    c.ecx = R32(0x922078u);  // 00786035 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x878u);  // 0078603B mov edx, [ecx+0x878]
    c.eax = c.esp;  // 00786041 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00786043 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00786047 mov [eax], edx
    CallAt(c, 0x001673C0, 0x0078604E);  // 00786049 call 0x001673C0
    c.ecx = R32(0x922078u);  // 0078604E mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x878u);  // 00786054 mov edx, [ecx+0x878]
    c.esp = c.esp + 0x4u;  // 0078605A add esp, 0x04
    c.eax = c.esp;  // 0078605D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0078605F mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00786063 mov [eax], edx
    CallAt(c, 0x00134E60, 0x0078606A);  // 00786065 call 0x00134E60
    c.eax = R32(0x922078u);  // 0078606A mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 0078606F mov eax, [eax+0x878]
    Push(c, c.eax);  // 00786075 push eax
    CallAt(c, 0x0011DB20, 0x0078607B);  // 00786076 call 0x0011DB20
    c.esi = c.eax;  // 0078607B mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078607D add esp, 0x08
    if (c.esi == 0) {  // 00786082 jnz 0x00786089
        c.esi = 0x922E94u;  // 00786084 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00786089 push 0xFD2768EA
    c.ecx = c.esi;  // 0078608E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00786095);  // 00786090 call 0x0011DB70
    if (c.eax == 0) {  // 00786097 jnz 0x007860A6
        Push(c, c.edi);  // 00786099 push edi
        Push(c, 0xFD2768EAu);  // 0078609A push 0xFD2768EA
        c.ecx = c.esi;  // 0078609F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007860A6);  // 007860A1 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 007860A6 mov ecx, [esp+0x2C]
    W32(c.eax, c.ecx);  // 007860AA mov [eax], ecx
    c.eax = 0x7F3BAEAu;  // 007860AC mov eax, 0x7F3BAEA
    Push(c, 0x764830u);  // 007860B1 push 0x764830
    c.ecx = 0xCD170A70u;  // 007860B6 mov ecx, 0xCD170A70
    Push(c, c.eax);  // 007860BB push eax
    Push(c, c.ecx);  // 007860BC push ecx
    CallAt(c, 0x0077CCD0, 0x007860C2);  // 007860BD call 0x0077CCD0
    c.eax = 0x6A462249u;  // 007860C2 mov eax, 0x6A462249
    Push(c, 0x76CC90u);  // 007860C7 push 0x76CC90
    c.ecx = 0xCD170A70u;  // 007860CC mov ecx, 0xCD170A70
    Push(c, c.eax);  // 007860D1 push eax
    Push(c, c.ecx);  // 007860D2 push ecx
    CallAt(c, 0x0077CCD0, 0x007860D8);  // 007860D3 call 0x0077CCD0
    c.eax = 0xBED22D44u;  // 007860D8 mov eax, 0xBED22D44
    Push(c, 0x7824E0u);  // 007860DD push 0x7824E0
    c.ecx = 0xCD170A70u;  // 007860E2 mov ecx, 0xCD170A70
    Push(c, c.eax);  // 007860E7 push eax
    Push(c, c.ecx);  // 007860E8 push ecx
    CallAt(c, 0x0077CCD0, 0x007860EE);  // 007860E9 call 0x0077CCD0
    c.eax = 0xC3A49E09u;  // 007860EE mov eax, 0xC3A49E09
    Push(c, 0x782540u);  // 007860F3 push 0x782540
    c.ecx = 0xCD170A70u;  // 007860F8 mov ecx, 0xCD170A70
    Push(c, c.eax);  // 007860FD push eax
    Push(c, c.ecx);  // 007860FE push ecx
    CallAt(c, 0x0077CCD0, 0x00786104);  // 007860FF call 0x0077CCD0
    c.eax = 0xC3A49E0Au;  // 00786104 mov eax, 0xC3A49E0A
    Push(c, 0x77E720u);  // 00786109 push 0x77E720
    c.ecx = 0xCD170A70u;  // 0078610E mov ecx, 0xCD170A70
    Push(c, c.eax);  // 00786113 push eax
    Push(c, c.ecx);  // 00786114 push ecx
    CallAt(c, 0x0077CCD0, 0x0078611A);  // 00786115 call 0x0077CCD0
    c.eax = 0x56DB0A0u;  // 0078611A mov eax, 0x56DB0A0
    Push(c, 0x76E470u);  // 0078611F push 0x76E470
    c.ecx = 0xCD170A70u;  // 00786124 mov ecx, 0xCD170A70
    Push(c, c.eax);  // 00786129 push eax
    Push(c, c.ecx);  // 0078612A push ecx
    CallAt(c, 0x0077CCD0, 0x00786130);  // 0078612B call 0x0077CCD0
    c.esp = c.esp + 0x48u;  // 00786130 add esp, 0x48
    c.eax = 0xAE7BB88Eu;  // 00786133 mov eax, 0xAE7BB88E
    Push(c, 0x761310u);  // 00786138 push 0x761310
    c.ecx = 0xCD170A70u;  // 0078613D mov ecx, 0xCD170A70
    Push(c, c.eax);  // 00786142 push eax
    Push(c, c.ecx);  // 00786143 push ecx
    CallAt(c, 0x0077CCD0, 0x00786149);  // 00786144 call 0x0077CCD0
    c.eax = 0xE6BAA000u;  // 00786149 mov eax, 0xE6BAA000
    Push(c, 0x785970u);  // 0078614E push 0x785970
    c.ecx = 0xCD170A70u;  // 00786153 mov ecx, 0xCD170A70
    Push(c, c.eax);  // 00786158 push eax
    Push(c, c.ecx);  // 00786159 push ecx
    CallAt(c, 0x0077CCD0, 0x0078615F);  // 0078615A call 0x0077CCD0
    c.eax = 0x96947042u;  // 0078615F mov eax, 0x96947042
    Push(c, 0x780F40u);  // 00786164 push 0x780F40
    c.ecx = 0xCD170A70u;  // 00786169 mov ecx, 0xCD170A70
    Push(c, c.eax);  // 0078616E push eax
    Push(c, c.ecx);  // 0078616F push ecx
    CallAt(c, 0x0077CCD0, 0x00786175);  // 00786170 call 0x0077CCD0
    c.eax = 0xF16FCE88u;  // 00786175 mov eax, 0xF16FCE88
    Push(c, 0x7826C0u);  // 0078617A push 0x7826C0
    c.ecx = 0xCD170A70u;  // 0078617F mov ecx, 0xCD170A70
    Push(c, c.eax);  // 00786184 push eax
    Push(c, c.ecx);  // 00786185 push ecx
    CallAt(c, 0x0077CCD0, 0x0078618B);  // 00786186 call 0x0077CCD0
    c.eax = 0x224156AAu;  // 0078618B mov eax, 0x224156AA
    Push(c, 0x77FB40u);  // 00786190 push 0x77FB40
    c.ecx = 0xCD170A70u;  // 00786195 mov ecx, 0xCD170A70
    Push(c, c.eax);  // 0078619A push eax
    Push(c, c.ecx);  // 0078619B push ecx
    CallAt(c, 0x0077CCD0, 0x007861A1);  // 0078619C call 0x0077CCD0
    c.esp = c.esp + 0x3Cu;  // 007861A1 add esp, 0x3C
loc_007861A4:
    c.eax = R32(0x922078u);  // 007861A4 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007861AB jz 0x007861B2
        c.eax = c.eax + 0x4u;  // 007861AD add eax, 0x04
        goto loc_007861B4;  // 007861B0 jmp 0x007861B4
    }
    c.eax = 0u;  // 007861B2 xor eax, eax
loc_007861B4:
    c.edx = R32(c.eax);  // 007861B4 mov edx, [eax]
    Push(c, 0x4E286D9u);  // 007861B6 push 0x4E286D9
    Push(c, c.edx);  // 007861BB push edx
    CallAt(c, R32(0x9221A4u), 0x007861C2);  // 007861BC call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 007861C2 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 007861C6 add esp, 0x08
    c.edi = Pop(c);  // 007861C9 pop edi
    W32(c.fs_base, c.ecx);  // 007861CA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007861D1 pop esi
    c.esp = c.esp + 0x18u;  // 007861D2 add esp, 0x18
    return Ret(c);  // 007861D5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00773CD0) { decomp::BroLvl_buchholz_EndOn_triggeredthink_IsDefined(ctx); }
DECOMP_FUNC(007773D7) { decomp::BroLvl_buchholz_SpawnVehicle_ShermanVsPanzer_sherman(ctx); }
DECOMP_FUNC(00783690) { decomp::BroLvl_buchholz_HashMapFindOrInsertB_ScrIface_Alloc_event_6(ctx); }
DECOMP_FUNC(00785C20) { decomp::BroLvl_buchholz_SpawnSherman(ctx); }
