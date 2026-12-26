// script / TUNISIA mission section, agent 2 round 44: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_tunisia_TurretThink (004CEFF0): calls Scr_EndOnString ("death"), Scr_EndOnString ("stopthink"), ScrField_triggeredthink_IsDefined, ScrField_Default_9A652FCD, ScrWait_NotifyName ("triggeredthink"), the script interface's GScr_GetTime, ScrField_B527D7F6_IsDefined_TUNISIA, BroLvl_tunisia_FieldB527D7F6Spawn, ScrField_script_accuracy_IsDefined, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, ScrField_script_accuracy, the script interface's Scr_RandomInt (3 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, Vec3_SetScaled, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's GScr_Vehicle_SetTurretTargetEnt, ScrField_Default_4D917BA7, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_tunisia_FieldB527D7F6Spawn, ScrField_Default_4D917BA7, the script interface's GScr_GetTime, Scr_Wait, Scr_HashName ("novistarget"), the script interface's Scr_QueueNotify, ScrField_Default_4D917BA7, BroLvl_tunisia_FieldB527D7F6Spawn, the script interface's GScr_GetTime (2 times), BroLvl_tunisia_FieldB527D7F6Spawn, Scr_Wait, BroLvl_tunisia_FieldB527D7F6Spawn, Scr_HashName ("turret_fire"), the script interface's Scr_QueueNotify, the script interface's GScr_GetTime (2 times), BroLvl_tunisia_FieldB527D7F6Spawn, Scr_Wait, BroLvl_tunisia_FieldB527D7F6Spawn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's Scr_RandomInt, the script interface's GScr_GetTime (2 times), BroLvl_tunisia_FieldB527D7F6Spawn, Scr_Wait, ScrField_B527D7F6_IsDefined_TUNISIA, BroLvl_tunisia_FieldB527D7F6Spawn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, ScrField_B527D7F6_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrArray_RemoveValue, the script interface's Scr_QueueNotify, Scr_WaitFrames, Scr_Wait, the script interface's GScr_GetTime, the script interface's Scr_QueueNotify, the script interface's Scr_RandomInt, Scr_WaitFrames, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_ArrayCopyLoopB, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, Scr_Free, the script interface's GScr_Vehicle_ClearTurretTarget, Scr_Wait (notify hashes 0xFFFFFFFF, 0xB527D7F6, 0x3E4CCCCD, 0x3DCCCCCD, 0x3E99999A); in an SEH frame, its script strings released
void BroLvl_tunisia_TurretThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004CEFF0 push 0xFFFFFFFF
    Push(c, 0x344F5Au);  // 004CEFF2 push 0x344F5A
    c.eax = R32(c.fs_base);  // 004CEFF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CEFFD push eax
    W32(c.fs_base, c.esp);  // 004CEFFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x108u;  // 004CF005 sub esp, 0x108
    Push(c, c.ebx);  // 004CF00B push ebx
    Push(c, c.ebp);  // 004CF00C push ebp
    Push(c, c.esi);  // 004CF00D push esi
    Push(c, c.edi);  // 004CF00E push edi
    c.edi = R32(c.esp + 0x128u);  // 004CF00F mov edi, [esp+0x128]
    Push(c, 0x831F60u);  // 004CF016 push 0x831F60
    Push(c, c.ecx);  // 004CF01B push ecx
    c.eax = c.esp;  // 004CF01C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004CF01E mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 004CF022 mov [eax], edi
    CallAt(c, 0x0011D930, 0x004CF029);  // 004CF024 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CF029 add esp, 0x08
    Push(c, 0x7FDFA0u);  // 004CF02C push 0x7FDFA0
    Push(c, c.ecx);  // 004CF031 push ecx
    c.eax = c.esp;  // 004CF032 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004CF034 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 004CF038 mov [eax], edi
    CallAt(c, 0x0011D930, 0x004CF03F);  // 004CF03A call 0x0011D930
    LoadSS(c, 0, R32(0x922EB8u));  // 004CF03F movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 004CF047 add esp, 0x04
    c.eax = c.esp;  // 004CF04A mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004CF04C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004CF052 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004CF058 movss [esp+0x2C], xmm0
    W32(c.eax, c.edi);  // 004CF05E mov [eax], edi
    c.eax = c.esp + 0x23u;  // 004CF060 lea eax, [esp+0x23]
    W32(c.esp + 0x30u, c.esp);  // 004CF064 mov [esp+0x30], esp
    Push(c, c.eax);  // 004CF068 push eax
    CallAt(c, 0x00129830, 0x004CF06E);  // 004CF069 call 0x00129830
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004CF06E mov al, byte ptr [eax]
    c.ebx = 0u;  // 004CF070 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 004CF072 add esp, 0x08
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF0A7;  // 004CF077 jz 0x004CF0A7
    Push(c, c.ecx);  // 004CF079 push ecx
    c.eax = c.esp;  // 004CF07A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004CF07C mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 004CF080 mov [eax], edi
    CallAt(c, 0x001297F0, 0x004CF087);  // 004CF082 call 0x001297F0
    c.ecx = R32(c.eax);  // 004CF087 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004CF089 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_004CF0A7;  // 004CF08F jnz 0x004CF0A7
    Push(c, 0x7FE754u);  // 004CF091 push 0x7FE754
    Push(c, c.ecx);  // 004CF096 push ecx
    c.eax = c.esp;  // 004CF097 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004CF099 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 004CF09D mov [eax], edi
    CallAt(c, 0x0011E750, 0x004CF0A4);  // 004CF09F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004CF0A4 add esp, 0x08
loc_004CF0A7:
    W32(c.esp + 0x34u, c.ebx);  // 004CF0A7 mov [esp+0x34], ebx
    CallAt(c, R32(0x9223C4u), 0x004CF0B1);  // 004CF0AB call [0x009223C4]
    c.ebp = c.eax;  // 004CF0B1 mov ebp, eax
    W32(c.esp + 0x44u, c.ebp);  // 004CF0B3 mov [esp+0x44], ebp
loc_004CF0B7:
    Push(c, c.ecx);  // 004CF0B7 push ecx
    c.eax = c.esp;  // 004CF0B8 mov eax, esp
    c.esi = c.esp + 0x23u;  // 004CF0BA lea esi, [esp+0x23]
    W32(c.eax, c.edi);  // 004CF0BE mov [eax], edi
    CallAt(c, 0x004C9C90, 0x004CF0C5);  // 004CF0C0 call 0x004C9C90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF0C5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004CF0C7 add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF0CC jz 0x004CF9A4
    Push(c, c.ecx);  // 004CF0D2 push ecx
    c.ecx = R32(0x922E84u);  // 004CF0D3 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF0D9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF0DB mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CF0DF push ecx
    W32(c.eax, c.ecx);  // 004CF0E0 mov [eax], ecx
    c.eax = c.esp;  // 004CF0E2 mov eax, esp
    c.edx = c.esp + 0x43u;  // 004CF0E4 lea edx, [esp+0x43]
    W32(c.esp + 0x18u, c.esp);  // 004CF0E8 mov [esp+0x18], esp
    Push(c, c.edx);  // 004CF0EC push edx
    W32(c.eax, c.edi);  // 004CF0ED mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF0F4);  // 004CF0EF call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF0F4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF0F6 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF0FB jz 0x004CF9A4
    Push(c, c.ecx);  // 004CF101 push ecx
    c.eax = c.esp;  // 004CF102 mov eax, esp
    W32(c.eax, c.edi);  // 004CF104 mov [eax], edi
    c.eax = c.esp + 0x36u;  // 004CF106 lea eax, [esp+0x36]
    W32(c.esp + 0x14u, c.esp);  // 004CF10A mov [esp+0x14], esp
    Push(c, c.eax);  // 004CF10E push eax
    CallAt(c, 0x001927C0, 0x004CF114);  // 004CF10F call 0x001927C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF114 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004CF116 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF335;  // 004CF11B jz 0x004CF335
    Push(c, c.edi);  // 004CF121 push edi
    CallAt(c, 0x0011DB20, 0x004CF127);  // 004CF122 call 0x0011DB20
    c.esi = c.eax;  // 004CF127 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CF129 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CF12E jnz 0x004CF135
        c.esi = 0x922E94u;  // 004CF130 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CF135 push 0xB527D7F6
    c.ecx = c.esi;  // 004CF13A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CF141);  // 004CF13C call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CF143 jnz 0x004CF180
        W32(c.esp + 0xBCu, c.ebx);  // 004CF145 mov [esp+0xBC], ebx
        W32(c.esp + 0xC0u, c.ebx);  // 004CF14C mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 004CF153 mov [esp+0xC4], ebx
        c.ecx = c.esp + 0xBCu;  // 004CF15A lea ecx, [esp+0xBC]
        Push(c, c.ecx);  // 004CF161 push ecx
        Push(c, 0xB527D7F6u);  // 004CF162 push 0xB527D7F6
        c.ecx = c.esi;  // 004CF167 mov ecx, esi
        W32(c.esp + 0x128u, c.ebx);  // 004CF169 mov [esp+0x128], ebx
        CallAt(c, 0x0045CC80, 0x004CF175);  // 004CF170 call 0x0045CC80
        W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CF175 mov dword ptr [esp+0x120], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 004CF180 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CF185 jnbe 0x004CF192
        Push(c, 0x4u);  // 004CF187 push 0x04
        Push(c, 0x1u);  // 004CF189 push 0x01
        c.ecx = c.esi;  // 004CF18B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CF192);  // 004CF18D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CF192 mov esi, [esi]
    c.edx = R32(c.esi);  // 004CF194 mov edx, [esi]
    Push(c, c.edx);  // 004CF196 push edx
    c.eax = c.esp + 0xF8u;  // 004CF197 lea eax, [esp+0xF8]
    Push(c, c.eax);  // 004CF19E push eax
    CallAt(c, R32(0x922B20u), 0x004CF1A5);  // 004CF19F call [0x00922B20]
    c.ecx = R32(c.eax);  // 004CF1A5 mov ecx, [eax]
    W32(c.esp + 0x88u, c.ecx);  // 004CF1A7 mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x4u);  // 004CF1AE mov edx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.edx);  // 004CF1B1 mov [esp+0x8C], edx
    c.eax = R32(c.eax + 0x8u);  // 004CF1B8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x108u;  // 004CF1BB lea ecx, [esp+0x108]
    Push(c, c.edi);  // 004CF1C2 push edi
    Push(c, c.ecx);  // 004CF1C3 push ecx
    W32(c.esp + 0x98u, c.eax);  // 004CF1C4 mov [esp+0x98], eax
    CallAt(c, R32(0x922B20u), 0x004CF1D1);  // 004CF1CB call [0x00922B20]
    c.edx = R32(c.eax);  // 004CF1D1 mov edx, [eax]
    W32(c.esp + 0xC0u, c.edx);  // 004CF1D3 mov [esp+0xC0], edx
    c.ecx = R32(c.eax + 0x4u);  // 004CF1DA mov ecx, [eax+0x04]
    W32(c.esp + 0xC4u, c.ecx);  // 004CF1DD mov [esp+0xC4], ecx
    c.edx = R32(c.eax + 0x8u);  // 004CF1E4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x90u;  // 004CF1E7 lea eax, [esp+0x90]
    Push(c, c.eax);  // 004CF1EE push eax
    c.ecx = c.esp + 0xC4u;  // 004CF1EF lea ecx, [esp+0xC4]
    Push(c, c.ecx);  // 004CF1F6 push ecx
    W32(c.esp + 0xD0u, c.edx);  // 004CF1F7 mov [esp+0xD0], edx
    CallAt(c, R32(0x922268u), 0x004CF204);  // 004CF1FE call [0x00922268]
    c.esp = c.esp + 0x14u;  // 004CF204 add esp, 0x14
    c.eax = c.esp;  // 004CF207 mov eax, esp
    FstpF(c, c.esp + 0x50u);  // 004CF209 fstp [esp+0x50]
    W32(c.esp + 0x14u, c.esp);  // 004CF20D mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 004CF211 mov [eax], edi
    CallAt(c, 0x00192770, 0x004CF218);  // 004CF213 call 0x00192770
    c.edx = R32(c.eax);  // 004CF218 mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 004CF21A movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FEC48u));  // 004CF220 mulss xmm0, [0x007FEC48]
    W32(c.esp + 0x14u, c.edx);  // 004CF228 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 004CF22C movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004CF232 mulss xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 004CF236 movss [esp+0x74], xmm1
    c.eax = R32(c.esp + 0x74u);  // 004CF23C mov eax, [esp+0x74]
    W32(c.esp + 0x14u, c.eax);  // 004CF240 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004CF244 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F008u));  // 004CF24A mulss xmm0, [0x0083F008]
    W32(c.esp + 0x14u, c.eax);  // 004CF252 mov [esp+0x14], eax
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 004CF256 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 004CF25C mulss xmm1, [0x0083ED2C]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004CF264 movss [esp+0x64], xmm0
    c.eax = R32(c.esp + 0x64u);  // 004CF26A mov eax, [esp+0x64]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 004CF26E movss [esp+0x4C], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 004CF274 movss xmm1, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 004CF27C add esp, 0x04
    W32(c.esp + 0x10u, c.eax);  // 004CF27F mov [esp+0x10], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 004CF288 jbe 0x004CF291
        c.eax = 0x1u;  // 004CF28A mov eax, 0x01
        goto loc_004CF293;  // 004CF28F jmp 0x004CF293
    }
    c.eax = 0u;  // 004CF291 xor eax, eax
loc_004CF293:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 004CF293 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(0x83EAFCu)));  // 004CF29E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004CF2A2 jnp 0x004CF2A7
        c.xmm[0] = c.xmm[1];  // 004CF2A4 movaps xmm0, xmm1
    }
    c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 004CF2A7 cvttss2si esi, xmm0
    Push(c, c.esi);  // 004CF2AB push esi
    CallAt(c, R32(0x92222Cu), 0x004CF2B2);  // 004CF2AC call [0x0092222C]
    c.ebp = R32(c.esp + 0x4Cu);  // 004CF2B2 mov ebp, [esp+0x4C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF2B6 cvtsi2ss xmm0, eax
    W32(c.esp + 0x14u, c.ebp);  // 004CF2BA mov [esp+0x14], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 004CF2BE addss xmm0, [esp+0x14]
    Push(c, c.esi);  // 004CF2C4 push esi
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004CF2C5 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92222Cu), 0x004CF2D1);  // 004CF2CB call [0x0092222C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF2D1 cvtsi2ss xmm0, eax
    W32(c.esp + 0x18u, c.ebp);  // 004CF2D5 mov [esp+0x18], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 004CF2D9 addss xmm0, [esp+0x18]
    Push(c, c.esi);  // 004CF2DF push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004CF2E0 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92222Cu), 0x004CF2EC);  // 004CF2E6 call [0x0092222C]
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 004CF2EC movss xmm1, dword ptr [esp+0x5C]
    W32(c.esp + 0x1Cu, c.ebp);  // 004CF2F2 mov [esp+0x1C], ebp
    c.ebp = R32(c.esp + 0x50u);  // 004CF2F6 mov ebp, [esp+0x50]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF2FA cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004CF2FE addss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 004CF304 addss xmm0, [0x007E5BF0]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 004CF30C movss [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 004CF312 movss xmm1, dword ptr [esp+0x38]
    c.ecx = R32(c.esp + 0x60u);  // 004CF318 mov ecx, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 004CF31C movss [esp+0x64], xmm1
    c.edx = R32(c.esp + 0x64u);  // 004CF322 mov edx, [esp+0x64]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004CF326 movss [esp+0x68], xmm0
    c.eax = R32(c.esp + 0x68u);  // 004CF32C mov eax, [esp+0x68]
    c.esp = c.esp + 0xCu;  // 004CF330 add esp, 0x0C
    goto loc_004CF35E;  // 004CF333 jmp 0x004CF35E
loc_004CF335:
    c.xmm[0] = X86Xmm{};  // 004CF335 xorps xmm0, xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004CF338 movss [esp+0x64], xmm0
    c.ecx = R32(c.esp + 0x64u);  // 004CF33E mov ecx, [esp+0x64]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004CF342 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004CF348 movss xmm0, dword ptr [0x007E5BF0]
    c.edx = R32(c.esp + 0x68u);  // 004CF350 mov edx, [esp+0x68]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004CF354 movss [esp+0x6C], xmm0
    c.eax = R32(c.esp + 0x6Cu);  // 004CF35A mov eax, [esp+0x6C]
loc_004CF35E:
    W32(c.esp + 0x20u, c.ecx);  // 004CF35E mov [esp+0x20], ecx
    c.ecx = R32(0x921D6Cu);  // 004CF362 mov ecx, [0x00921D6C]
    W32(c.esp + 0x24u, c.edx);  // 004CF368 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 004CF36C mov [esp+0x28], eax
    c.edx = R32(c.ecx + 0x6ECu);  // 004CF370 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 004CF376 push edx
    CallAt(c, R32(0x922214u), 0x004CF37D);  // 004CF377 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CF37D add esp, 0x04
    if (c.eax == 0) goto loc_004CF4D5;  // 004CF382 jz 0x004CF4D5
    Push(c, c.edi);  // 004CF388 push edi
    CallAt(c, 0x0011DB20, 0x004CF38E);  // 004CF389 call 0x0011DB20
    c.esi = c.eax;  // 004CF38E mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CF390 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CF395 jnz 0x004CF39C
        c.esi = 0x922E94u;  // 004CF397 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CF39C push 0xB527D7F6
    c.ecx = c.esi;  // 004CF3A1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CF3A8);  // 004CF3A3 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_004CF3F0;  // 004CF3AA jnz 0x004CF3F0
    W32(c.esp + 0x98u, c.ebx);  // 004CF3AC mov [esp+0x98], ebx
    W32(c.esp + 0x9Cu, c.ebx);  // 004CF3B3 mov [esp+0x9C], ebx
    W32(c.esp + 0xA0u, c.ebx);  // 004CF3BA mov [esp+0xA0], ebx
    c.eax = c.esp + 0x98u;  // 004CF3C1 lea eax, [esp+0x98]
    Push(c, c.eax);  // 004CF3C8 push eax
    Push(c, 0xB527D7F6u);  // 004CF3C9 push 0xB527D7F6
    c.ecx = c.esi;  // 004CF3CE mov ecx, esi
    W32(c.esp + 0x128u, 0x1u);  // 004CF3D0 mov dword ptr [esp+0x128], 0x01
    CallAt(c, 0x0045CC80, 0x004CF3E0);  // 004CF3DB call 0x0045CC80
    W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CF3E0 mov dword ptr [esp+0x120], 0xFFFFFFFF
    goto loc_004CF3F0;  // 004CF3EB jmp 0x004CF3F0
loc_004CF3F0:
    c.esi = R32(c.eax);  // 004CF3F0 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CF3F5 jnbe 0x004CF402
        Push(c, 0x4u);  // 004CF3F7 push 0x04
        Push(c, 0x1u);  // 004CF3F9 push 0x01
        c.ecx = c.esi;  // 004CF3FB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CF402);  // 004CF3FD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CF402 mov esi, [esi]
    c.eax = R32(0x921D6Cu);  // 004CF404 mov eax, [0x00921D6C]
    c.esi = R32(c.esi);  // 004CF409 mov esi, [esi]
    if (c.esi != R32(c.eax + 0x6ECu)) goto loc_004CF4D5;  // 004CF411 jnz 0x004CF4D5
    c.eax = R32(c.eax + 0x918u);  // 004CF417 mov eax, [eax+0x918]
    if (c.eax == R32(0x922EC0u)) goto loc_004CF4D5;  // 004CF423 jz 0x004CF4D5
    LoadSS(c, 0, R32(0x83EB24u));  // 004CF429 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 004CF431 push ecx
    c.eax = c.esp;  // 004CF432 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004CF434 movss [eax], xmm0
    c.edx = R32(c.esp + 0x24u);  // 004CF438 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 004CF43C mov eax, [esp+0x28]
    W32(c.esp + 0x14u, c.esp);  // 004CF440 mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 004CF444 sub esp, 0x0C
    c.ecx = c.esp;  // 004CF447 mov ecx, esp
    W32(c.ecx, c.edx);  // 004CF449 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 004CF44B mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 004CF44F mov [ecx+0x04], eax
    c.eax = c.esp + 0x11Cu;  // 004CF452 lea eax, [esp+0x11C]
    Push(c, c.eax);  // 004CF459 push eax
    W32(c.ecx + 0x8u, c.edx);  // 004CF45A mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x004CF462);  // 004CF45D call 0x00182090
    c.ecx = R32(c.eax);  // 004CF462 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004CF464 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004CF468 mov edx, [eax+0x04]
    c.ecx = R32(0x921D6Cu);  // 004CF46B mov ecx, [0x00921D6C]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 004CF471 movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 004CF477 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004CF47B mov eax, [eax+0x08]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 004CF47E movss xmm1, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 004CF484 mov [esp+0x3C], eax
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x918u)));  // 004CF488 cvtsi2ss xmm0, [ecx+0x918]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 004CF490 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x88u, c.xmm[2].u[0]);  // 004CF496 movss [esp+0x88], xmm2
    c.edx = R32(c.esp + 0x88u);  // 004CF49F mov edx, [esp+0x88]
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 004CF4A6 movss [esp+0x8C], xmm1
    c.eax = R32(c.esp + 0x8Cu);  // 004CF4AF mov eax, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 004CF4B6 movss [esp+0x90], xmm0
    c.ecx = R32(c.esp + 0x90u);  // 004CF4BF mov ecx, [esp+0x90]
    c.esp = c.esp + 0x14u;  // 004CF4C6 add esp, 0x14
    W32(c.esp + 0x20u, c.edx);  // 004CF4C9 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 004CF4CD mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 004CF4D1 mov [esp+0x28], ecx
loc_004CF4D5:
    Push(c, c.edi);  // 004CF4D5 push edi
    CallAt(c, 0x0011DB20, 0x004CF4DB);  // 004CF4D6 call 0x0011DB20
    c.esi = c.eax;  // 004CF4DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CF4DD add esp, 0x04
    if (c.esi == c.ebx) {  // 004CF4E2 jnz 0x004CF4E9
        c.esi = 0x922E94u;  // 004CF4E4 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CF4E9 push 0xB527D7F6
    c.ecx = c.esi;  // 004CF4EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CF4F5);  // 004CF4F0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CF4F7 jnz 0x004CF538
        W32(c.esp + 0xA4u, c.ebx);  // 004CF4F9 mov [esp+0xA4], ebx
        W32(c.esp + 0xA8u, c.ebx);  // 004CF500 mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 004CF507 mov [esp+0xAC], ebx
        c.edx = c.esp + 0xA4u;  // 004CF50E lea edx, [esp+0xA4]
        Push(c, c.edx);  // 004CF515 push edx
        Push(c, 0xB527D7F6u);  // 004CF516 push 0xB527D7F6
        c.ecx = c.esi;  // 004CF51B mov ecx, esi
        W32(c.esp + 0x128u, 0x2u);  // 004CF51D mov dword ptr [esp+0x128], 0x02
        CallAt(c, 0x0045CC80, 0x004CF52D);  // 004CF528 call 0x0045CC80
        W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CF52D mov dword ptr [esp+0x120], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 004CF538 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CF53D jnbe 0x004CF54A
        Push(c, 0x4u);  // 004CF53F push 0x04
        Push(c, 0x1u);  // 004CF541 push 0x01
        c.ecx = c.esi;  // 004CF543 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CF54A);  // 004CF545 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CF54A mov esi, [esi]
    c.eax = R32(c.esi);  // 004CF54C mov eax, [esi]
    c.ecx = c.esp + 0x20u;  // 004CF54E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004CF552 push ecx
    Push(c, c.eax);  // 004CF553 push eax
    Push(c, c.edi);  // 004CF554 push edi
    CallAt(c, R32(0x9228CCu), 0x004CF55B);  // 004CF555 call [0x009228CC]
    c.esp = c.esp + 0x8u;  // 004CF55B add esp, 0x08
    c.eax = c.esp;  // 004CF55E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF560 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 004CF564 mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x004CF56B);  // 004CF566 call 0x0012DAB0
    Push(c, 0xCu);  // 004CF56B push 0x0C
    W32(c.eax, c.ebx);  // 004CF56D mov [eax], ebx
    CallAt(c, R32(0x922928u), 0x004CF575);  // 004CF56F call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004CF575 add esp, 0x08
    if (c.eax != c.ebx) {  // 004CF57A jz 0x004CF58E
        W32(c.eax, 0x7F5BA0u);  // 004CF57C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B3E40u);  // 004CF582 mov dword ptr [eax+0x04], 0x4B3E40
        W32(c.eax + 0x8u, c.edi);  // 004CF589 mov [eax+0x08], edi
        goto loc_004CF590;  // 004CF58C jmp 0x004CF590
    }
    c.eax = 0u;  // 004CF58E xor eax, eax
loc_004CF590:
    Push(c, c.ebx);  // 004CF590 push ebx
    Push(c, c.eax);  // 004CF591 push eax
    Push(c, c.edi);  // 004CF592 push edi
    Push(c, c.ebx);  // 004CF593 push ebx
    Push(c, c.ebx);  // 004CF594 push ebx
    Push(c, c.ebx);  // 004CF595 push ebx
    CallAt(c, R32(0x92216Cu), 0x004CF59C);  // 004CF596 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004CF59C add esp, 0x18
loc_004CF5A0:
    c.edx = R32(0x922E84u);  // 004CF5A0 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 004CF5A6 push ecx
    c.eax = c.esp;  // 004CF5A7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF5A9 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CF5AD push ecx
    W32(c.eax, c.edx);  // 004CF5AE mov [eax], edx
    c.eax = c.esp;  // 004CF5B0 mov eax, esp
    W32(c.eax, c.edi);  // 004CF5B2 mov [eax], edi
    c.eax = c.esp + 0x47u;  // 004CF5B4 lea eax, [esp+0x47]
    W32(c.esp + 0x18u, c.esp);  // 004CF5B8 mov [esp+0x18], esp
    Push(c, c.eax);  // 004CF5BC push eax
    CallAt(c, 0x004CB620, 0x004CF5C2);  // 004CF5BD call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF5C2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF5C4 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF60A;  // 004CF5C9 jz 0x004CF60A
    Push(c, c.ecx);  // 004CF5CB push ecx
    c.eax = c.esp;  // 004CF5CC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF5CE mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 004CF5D2 mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x004CF5D9);  // 004CF5D4 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004CF5D9 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004CF5DB add esp, 0x04
    if (c.ecx != c.ebx) goto loc_004CF60A;  // 004CF5E0 jnz 0x004CF60A
    c.esi = c.ebp + 0x2710u;  // 004CF5E2 lea esi, [ebp+0x2710]
    CallAt(c, R32(0x9223C4u), 0x004CF5EE);  // 004CF5E8 call [0x009223C4]
    c.ecx = 0u;  // 004CF5EE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 004CF5F2 setl cl
    c.eax = c.ecx;  // 004CF5F5 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CF60A;  // 004CF5F9 jz 0x004CF60A
    Push(c, 0x3E4CCCCDu);  // 004CF5FB push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004CF605);  // 004CF600 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CF605 add esp, 0x04
    goto loc_004CF5A0;  // 004CF608 jmp 0x004CF5A0
loc_004CF60A:
    c.edx = c.esp + 0xE4u;  // 004CF60A lea edx, [esp+0xE4]
    Push(c, 0x7FCEC8u);  // 004CF611 push 0x7FCEC8
    Push(c, c.edx);  // 004CF616 push edx
    CallAt(c, 0x0011D890, 0x004CF61C);  // 004CF617 call 0x0011D890
    c.eax = R32(c.eax);  // 004CF61C mov eax, [eax]
    Push(c, c.eax);  // 004CF61E push eax
    Push(c, c.edi);  // 004CF61F push edi
    CallAt(c, R32(0x9221A4u), 0x004CF626);  // 004CF620 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 004CF626 add esp, 0x0C
    c.eax = c.esp;  // 004CF629 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF62B mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 004CF62F mov [eax], edi
    CallAt(c, 0x0012DAB0, 0x004CF636);  // 004CF631 call 0x0012DAB0
    W32(c.eax, c.ebx);  // 004CF636 mov [eax], ebx
    c.ecx = R32(0x922E84u);  // 004CF638 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF63E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CF640 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CF644 push ecx
    W32(c.eax, c.ecx);  // 004CF645 mov [eax], ecx
    c.eax = c.esp;  // 004CF647 mov eax, esp
    c.edx = c.esp + 0x49u;  // 004CF649 lea edx, [esp+0x49]
    W32(c.esp + 0x18u, c.esp);  // 004CF64D mov [esp+0x18], esp
    Push(c, c.edx);  // 004CF651 push edx
    W32(c.eax, c.edi);  // 004CF652 mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF659);  // 004CF654 call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF659 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF65B add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF660 jz 0x004CF9A4
    c.eax = R32(0x921D6Cu);  // 004CF666 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x77Cu);  // 004CF66B mov eax, [eax+0x77C]
    if (c.eax == R32(0x922EC0u)) goto loc_004CF71A;  // 004CF677 jz 0x004CF71A
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 004CF67D imul eax, eax, 0x3E8
    c.esi = c.eax;  // 004CF683 mov esi, eax
    CallAt(c, R32(0x9223C4u), 0x004CF68B);  // 004CF685 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 004CF68B mov ecx, [0x00922EC0]
    c.eax = c.eax + c.esi;  // 004CF691 add eax, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF695 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 004CF699 jnz 0x004CF6A3
        LoadSS(c, 0, R32(0x922EACu));  // 004CF69B movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CF6A3 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004CF6A9 mov ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.ecx);  // 004CF6AD mov [esp+0x10], ecx
loc_004CF6B1:
    CallAt(c, R32(0x9223C4u), 0x004CF6B7);  // 004CF6B1 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 004CF6B7 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF6BD cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 004CF6C4 jbe 0x004CF6CD
        c.eax = 0x1u;  // 004CF6C6 mov eax, 0x01
        goto loc_004CF6CF;  // 004CF6CB jmp 0x004CF6CF
    }
    c.eax = 0u;  // 004CF6CD xor eax, eax
loc_004CF6CF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF6CF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004CF6DA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004CF71A;  // 004CF6DE jnp 0x004CF71A
    c.edx = R32(0x922E84u);  // 004CF6E0 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 004CF6E6 push ecx
    c.eax = c.esp;  // 004CF6E7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF6E9 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF6ED push ecx
    W32(c.eax, c.edx);  // 004CF6EE mov [eax], edx
    c.eax = c.esp;  // 004CF6F0 mov eax, esp
    W32(c.eax, c.edi);  // 004CF6F2 mov [eax], edi
    c.eax = c.esp + 0x4Bu;  // 004CF6F4 lea eax, [esp+0x4B]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF6F8 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CF6FC push eax
    CallAt(c, 0x004CB620, 0x004CF702);  // 004CF6FD call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF702 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF704 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF71A;  // 004CF709 jz 0x004CF71A
    Push(c, 0x3DCCCCCDu);  // 004CF70B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004CF715);  // 004CF710 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CF715 add esp, 0x04
    goto loc_004CF6B1;  // 004CF718 jmp 0x004CF6B1
loc_004CF71A:
    Push(c, c.ecx);  // 004CF71A push ecx
    c.ecx = R32(0x922E84u);  // 004CF71B mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF721 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF723 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF727 push ecx
    W32(c.eax, c.ecx);  // 004CF728 mov [eax], ecx
    c.eax = c.esp;  // 004CF72A mov eax, esp
    c.edx = c.esp + 0x48u;  // 004CF72C lea edx, [esp+0x48]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF730 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004CF734 push edx
    W32(c.eax, c.edi);  // 004CF735 mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF73C);  // 004CF737 call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF73C mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF73E add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF743 jz 0x004CF9A4
    c.eax = c.esp + 0xE0u;  // 004CF749 lea eax, [esp+0xE0]
    Push(c, 0x83AA04u);  // 004CF750 push 0x83AA04
    Push(c, c.eax);  // 004CF755 push eax
    CallAt(c, 0x0011D890, 0x004CF75B);  // 004CF756 call 0x0011D890
    c.eax = R32(c.eax);  // 004CF75B mov eax, [eax]
    Push(c, c.eax);  // 004CF75D push eax
    Push(c, c.edi);  // 004CF75E push edi
    CallAt(c, R32(0x9221A4u), 0x004CF765);  // 004CF75F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004CF765 add esp, 0x10
    CallAt(c, R32(0x9223C4u), 0x004CF76E);  // 004CF768 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 004CF76E mov ecx, [0x00922EC0]
    c.eax = c.eax + 0x3E8u;  // 004CF774 add eax, 0x3E8
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF77B cvtsi2ss xmm0, eax
    if (ua == ub) {  // 004CF77F jnz 0x004CF789
        LoadSS(c, 0, R32(0x922EACu));  // 004CF781 movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CF789 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004CF78F mov ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.ecx);  // 004CF793 mov [esp+0x10], ecx
loc_004CF797:
    CallAt(c, R32(0x9223C4u), 0x004CF79D);  // 004CF797 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 004CF79D movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF7A3 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 004CF7AA jbe 0x004CF7B3
        c.eax = 0x1u;  // 004CF7AC mov eax, 0x01
        goto loc_004CF7B5;  // 004CF7B1 jmp 0x004CF7B5
    }
    c.eax = 0u;  // 004CF7B3 xor eax, eax
loc_004CF7B5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF7B5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004CF7C0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004CF800;  // 004CF7C4 jnp 0x004CF800
    c.edx = R32(0x922E84u);  // 004CF7C6 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 004CF7CC push ecx
    c.eax = c.esp;  // 004CF7CD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF7CF mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF7D3 push ecx
    W32(c.eax, c.edx);  // 004CF7D4 mov [eax], edx
    c.eax = c.esp;  // 004CF7D6 mov eax, esp
    W32(c.eax, c.edi);  // 004CF7D8 mov [eax], edi
    c.eax = c.esp + 0x3Bu;  // 004CF7DA lea eax, [esp+0x3B]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF7DE mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CF7E2 push eax
    CallAt(c, 0x004CB620, 0x004CF7E8);  // 004CF7E3 call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF7E8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF7EA add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF800;  // 004CF7EF jz 0x004CF800
    Push(c, 0x3DCCCCCDu);  // 004CF7F1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004CF7FB);  // 004CF7F6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CF7FB add esp, 0x04
    goto loc_004CF797;  // 004CF7FE jmp 0x004CF797
loc_004CF800:
    Push(c, c.ecx);  // 004CF800 push ecx
    c.ecx = R32(0x922E84u);  // 004CF801 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF807 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF809 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF80D push ecx
    W32(c.eax, c.ecx);  // 004CF80E mov [eax], ecx
    c.eax = c.esp;  // 004CF810 mov eax, esp
    c.edx = c.esp + 0x4Au;  // 004CF812 lea edx, [esp+0x4A]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF816 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004CF81A push edx
    W32(c.eax, c.edi);  // 004CF81B mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF822);  // 004CF81D call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF822 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF824 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF9A4;  // 004CF829 jz 0x004CF9A4
    c.xmm[0] = X86Xmm{};  // 004CF82F xorps xmm0, xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004CF832 movss [esp+0xD4], xmm0
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004CF83B movss [esp+0xD8], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004CF844 movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.edi);  // 004CF84C push edi
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004CF84D movss [esp+0xE0], xmm0
    CallAt(c, 0x0011DB20, 0x004CF85B);  // 004CF856 call 0x0011DB20
    c.esi = c.eax;  // 004CF85B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CF85D add esp, 0x04
    if (c.esi == c.ebx) {  // 004CF862 jnz 0x004CF869
        c.esi = 0x922E94u;  // 004CF864 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CF869 push 0xB527D7F6
    c.ecx = c.esi;  // 004CF86E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CF875);  // 004CF870 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CF877 jnz 0x004CF8B8
        W32(c.esp + 0x8Cu, c.ebx);  // 004CF879 mov [esp+0x8C], ebx
        W32(c.esp + 0x90u, c.ebx);  // 004CF880 mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 004CF887 mov [esp+0x94], ebx
        c.eax = c.esp + 0x8Cu;  // 004CF88E lea eax, [esp+0x8C]
        Push(c, c.eax);  // 004CF895 push eax
        Push(c, 0xB527D7F6u);  // 004CF896 push 0xB527D7F6
        c.ecx = c.esi;  // 004CF89B mov ecx, esi
        W32(c.esp + 0x128u, 0x3u);  // 004CF89D mov dword ptr [esp+0x128], 0x03
        CallAt(c, 0x0045CC80, 0x004CF8AD);  // 004CF8A8 call 0x0045CC80
        W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CF8AD mov dword ptr [esp+0x120], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 004CF8B8 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CF8BD jnbe 0x004CF8CA
        Push(c, 0x4u);  // 004CF8BF push 0x04
        Push(c, 0x1u);  // 004CF8C1 push 0x01
        c.ecx = c.esi;  // 004CF8C3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CF8CA);  // 004CF8C5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CF8CA mov esi, [esi]
    c.eax = R32(c.esi);  // 004CF8CC mov eax, [esi]
    c.ecx = c.esp + 0xD4u;  // 004CF8CE lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 004CF8D5 push ecx
    Push(c, c.eax);  // 004CF8D6 push eax
    Push(c, c.edi);  // 004CF8D7 push edi
    CallAt(c, R32(0x9228CCu), 0x004CF8DE);  // 004CF8D8 call [0x009228CC]
    Push(c, 0x7D0u);  // 004CF8DE push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x004CF8E9);  // 004CF8E3 call [0x0092222C]
    c.esi = c.eax;  // 004CF8E9 mov esi, eax
    c.esp = c.esp + 0x10u;  // 004CF8EB add esp, 0x10
    c.esi = c.esi + 0x5DCu;  // 004CF8EE add esi, 0x5DC
    CallAt(c, R32(0x9223C4u), 0x004CF8FA);  // 004CF8F4 call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 004CF8FA mov ecx, [0x00922EC0]
    c.eax = c.eax + c.esi;  // 004CF900 add eax, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF904 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 004CF908 jnz 0x004CF912
        LoadSS(c, 0, R32(0x922EACu));  // 004CF90A movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CF912 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 004CF918 mov edx, [esp+0x18]
    W32(c.esp + 0x10u, c.edx);  // 004CF91C mov [esp+0x10], edx
loc_004CF920:
    CallAt(c, R32(0x9223C4u), 0x004CF926);  // 004CF920 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 004CF926 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF92C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 004CF933 jbe 0x004CF93C
        c.eax = 0x1u;  // 004CF935 mov eax, 0x01
        goto loc_004CF93E;  // 004CF93A jmp 0x004CF93E
    }
    c.eax = 0u;  // 004CF93C xor eax, eax
loc_004CF93E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CF93E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004CF949 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004CF989;  // 004CF94D jnp 0x004CF989
    Push(c, c.ecx);  // 004CF94F push ecx
    c.ecx = R32(0x922E84u);  // 004CF950 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004CF956 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CF958 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004CF95C push ecx
    W32(c.eax, c.ecx);  // 004CF95D mov [eax], ecx
    c.eax = c.esp;  // 004CF95F mov eax, esp
    c.edx = c.esp + 0x39u;  // 004CF961 lea edx, [esp+0x39]
    W32(c.esp + 0x1Cu, c.esp);  // 004CF965 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004CF969 push edx
    W32(c.eax, c.edi);  // 004CF96A mov [eax], edi
    CallAt(c, 0x004CB620, 0x004CF971);  // 004CF96C call 0x004CB620
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF971 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 004CF973 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004CF989;  // 004CF978 jz 0x004CF989
    Push(c, 0x3E99999Au);  // 004CF97A push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004CF984);  // 004CF97F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CF984 add esp, 0x04
    goto loc_004CF920;  // 004CF987 jmp 0x004CF920
loc_004CF989:
    c.eax = R32(c.esp + 0x34u);  // 004CF989 mov eax, [esp+0x34]
    c.eax = c.eax + 1u;  // 004CF98D inc eax
    c.ecx = 0u;  // 004CF98E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 004CF993 setnle cl
    W32(c.esp + 0x34u, c.eax);  // 004CF996 mov [esp+0x34], eax
    c.eax = c.ecx;  // 004CF99A mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CF0B7;  // 004CF99E jz 0x004CF0B7
loc_004CF9A4:
    Push(c, c.ecx);  // 004CF9A4 push ecx
    c.eax = c.esp;  // 004CF9A5 mov eax, esp
    c.esi = c.esp + 0x40u;  // 004CF9A7 lea esi, [esp+0x40]
    W32(c.esp + 0x38u, c.ebx);  // 004CF9AB mov [esp+0x38], ebx
    W32(c.esp + 0x18u, c.esp);  // 004CF9AF mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004CF9B3 mov [eax], edi
    CallAt(c, 0x004C9C90, 0x004CF9BA);  // 004CF9B5 call 0x004C9C90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF9BA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004CF9BC add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 004CF9C1 jz 0x004CFBBB
        c.edx = R32(0x922E84u);  // 004CF9C7 mov edx, [0x00922E84]
        Push(c, c.ecx);  // 004CF9CD push ecx
        c.eax = c.esp;  // 004CF9CE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CF9D0 mov [esp+0x18], esp
        Push(c, c.ecx);  // 004CF9D4 push ecx
        W32(c.eax, c.edx);  // 004CF9D5 mov [eax], edx
        c.eax = c.esp;  // 004CF9D7 mov eax, esp
        W32(c.eax, c.edi);  // 004CF9D9 mov [eax], edi
        c.eax = c.esp + 0x45u;  // 004CF9DB lea eax, [esp+0x45]
        W32(c.esp + 0x1Cu, c.esp);  // 004CF9DF mov [esp+0x1C], esp
        Push(c, c.eax);  // 004CF9E3 push eax
        CallAt(c, 0x004CB620, 0x004CF9E9);  // 004CF9E4 call 0x004CB620
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CF9E9 mov cl, byte ptr [eax]
        c.esp = c.esp + 0xCu;  // 004CF9EB add esp, 0x0C
        if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 004CF9F0 jnz 0x004CFAE4
            Push(c, c.edi);  // 004CF9F6 push edi
            CallAt(c, 0x0011DB20, 0x004CF9FC);  // 004CF9F7 call 0x0011DB20
            c.esi = c.eax;  // 004CF9FC mov esi, eax
            c.esp = c.esp + 0x4u;  // 004CF9FE add esp, 0x04
            if (c.esi == c.ebx) {  // 004CFA03 jnz 0x004CFA0A
                c.esi = 0x922E94u;  // 004CFA05 mov esi, 0x922E94
            }
            Push(c, 0xB527D7F6u);  // 004CFA0A push 0xB527D7F6
            c.ecx = c.esi;  // 004CFA0F mov ecx, esi
            CallAt(c, 0x0011DB70, 0x004CFA16);  // 004CFA11 call 0x0011DB70
            if (c.eax == c.ebx) {  // 004CFA18 jnz 0x004CFA60
                W32(c.esp + 0xC8u, c.ebx);  // 004CFA1A mov [esp+0xC8], ebx
                W32(c.esp + 0xCCu, c.ebx);  // 004CFA21 mov [esp+0xCC], ebx
                W32(c.esp + 0xD0u, c.ebx);  // 004CFA28 mov [esp+0xD0], ebx
                c.ecx = c.esp + 0xC8u;  // 004CFA2F lea ecx, [esp+0xC8]
                Push(c, c.ecx);  // 004CFA36 push ecx
                Push(c, 0xB527D7F6u);  // 004CFA37 push 0xB527D7F6
                c.ecx = c.esi;  // 004CFA3C mov ecx, esi
                W32(c.esp + 0x128u, 0x4u);  // 004CFA3E mov dword ptr [esp+0x128], 0x04
                CallAt(c, 0x0045CC80, 0x004CFA4E);  // 004CFA49 call 0x0045CC80
                W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CFA4E mov dword ptr [esp+0x120], 0xFFFFFFFF
                c.esp = c.esp;  // 004CFA59 lea esp, [esp]
            }
            c.esi = R32(c.eax);  // 004CFA60 mov esi, [eax]
            if (R32(c.esi + 0x8u) <= c.ebx) {  // 004CFA65 jnbe 0x004CFA72
                Push(c, 0x4u);  // 004CFA67 push 0x04
                Push(c, 0x1u);  // 004CFA69 push 0x01
                c.ecx = c.esi;  // 004CFA6B mov ecx, esi
                CallAt(c, 0x00015A90, 0x004CFA72);  // 004CFA6D call 0x00015A90
            }
            c.esi = R32(c.esi);  // 004CFA72 mov esi, [esi]
            c.ebp = R32(c.esi);  // 004CFA74 mov ebp, [esi]
            Push(c, c.ecx);  // 004CFA76 push ecx
            c.eax = c.esp;  // 004CFA77 mov eax, esp
            c.esi = c.esp + 0x42u;  // 004CFA79 lea esi, [esp+0x42]
            W32(c.eax, c.edi);  // 004CFA7D mov [eax], edi
            CallAt(c, 0x004C9C90, 0x004CFA84);  // 004CFA7F call 0x004C9C90
            SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CFA84 mov cl, byte ptr [eax]
            c.esp = c.esp + 0x4u;  // 004CFA86 add esp, 0x04
            if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 004CFA8B jz 0x004CFAB9
                Push(c, c.ecx);  // 004CFA8D push ecx
                c.eax = c.esp;  // 004CFA8E mov eax, esp
                Push(c, c.edi);  // 004CFA90 push edi
                W32(c.eax, c.ebp);  // 004CFA91 mov [eax], ebp
                CallAt(c, 0x0011DB20, 0x004CFA98);  // 004CFA93 call 0x0011DB20
                c.esp = c.esp + 0x4u;  // 004CFA98 add esp, 0x04
                if (c.eax == c.ebx) {  // 004CFA9D jnz 0x004CFAA4
                    c.eax = 0x922E94u;  // 004CFA9F mov eax, 0x922E94
                }
                Push(c, 0xB527D7F6u);  // 004CFAA4 push 0xB527D7F6
                c.ecx = c.eax;  // 004CFAA9 mov ecx, eax
                CallAt(c, 0x0045CD50, 0x004CFAB0);  // 004CFAAB call 0x0045CD50
                Push(c, c.eax);  // 004CFAB0 push eax
                CallAt(c, 0x0019BA60, 0x004CFAB6);  // 004CFAB1 call 0x0019BA60
                c.esp = c.esp + 0x8u;  // 004CFAB6 add esp, 0x08
            }
            Push(c, 0xD76D0BDu);  // 004CFAB9 push 0xD76D0BD
            Push(c, c.edi);  // 004CFABE push edi
            CallAt(c, R32(0x9221A4u), 0x004CFAC5);  // 004CFABF call [0x009221A4]
            Push(c, c.ebx);  // 004CFAC5 push ebx
            CallAt(c, 0x0011E540, 0x004CFACB);  // 004CFAC6 call 0x0011E540
            c.ebp = R32(c.esp + 0x50u);  // 004CFACB mov ebp, [esp+0x50]
            c.esp = c.esp + 0xCu;  // 004CFACF add esp, 0x0C
            Push(c, 0x3E99999Au);  // 004CFAD2 push 0x3E99999A
            CallAt(c, 0x0011E4F0, 0x004CFADC);  // 004CFAD7 call 0x0011E4F0
            c.esp = c.esp + 0x4u;  // 004CFADC add esp, 0x04
            goto loc_004CF0B7;  // 004CFADF jmp 0x004CF0B7
        }
        c.esi = c.ebp + 0x2710u;  // 004CFAE4 lea esi, [ebp+0x2710]
        CallAt(c, R32(0x9223C4u), 0x004CFAF0);  // 004CFAEA call [0x009223C4]
        c.edx = 0u;  // 004CFAF0 xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 004CFAF4 setnle dl
        c.eax = c.edx;  // 004CFAF7 mov eax, edx
        if (c.eax == c.ebx) goto loc_004CFBC5;  // 004CFAFB jz 0x004CFBC5
        Push(c, 0xD76D0BDu);  // 004CFB01 push 0xD76D0BD
        Push(c, c.edi);  // 004CFB06 push edi
        CallAt(c, R32(0x9221A4u), 0x004CFB0D);  // 004CFB07 call [0x009221A4]
        Push(c, 0x64u);  // 004CFB0D push 0x64
        CallAt(c, R32(0x92222Cu), 0x004CFB15);  // 004CFB0F call [0x0092222C]
        c.esp = c.esp + 0xCu;  // 004CFB15 add esp, 0x0C
        if (int32_t(c.eax) <= int32_t(0x4Bu)) goto loc_004CFBC5;  // 004CFB1B jle 0x004CFBC5
        Push(c, c.ebx);  // 004CFB21 push ebx
        CallAt(c, 0x0011E540, 0x004CFB27);  // 004CFB22 call 0x0011E540
        Push(c, c.edi);  // 004CFB27 push edi
        CallAt(c, 0x0011DB20, 0x004CFB2D);  // 004CFB28 call 0x0011DB20
        c.esp = c.esp + 0x8u;  // 004CFB2D add esp, 0x08
        if (c.eax == c.ebx) {  // 004CFB32 jnz 0x004CFB39
            c.eax = 0x922E94u;  // 004CFB34 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004CFB39 push 0xB527D7F6
        c.ecx = c.eax;  // 004CFB3E mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CFB45);  // 004CFB40 call 0x0045CD50
        c.esp = c.esp - 0xCu;  // 004CFB45 sub esp, 0x0C
        c.ecx = c.esp;  // 004CFB48 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 004CFB4A mov [esp+0x20], esp
        Push(c, c.eax);  // 004CFB4E push eax
        W32(c.ecx, c.ebx);  // 004CFB4F mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 004CFB51 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 004CFB54 mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x004CFB5C);  // 004CFB57 call 0x0045C270
        c.eax = c.esp + 0xF4u;  // 004CFB5C lea eax, [esp+0xF4]
        Push(c, c.eax);  // 004CFB63 push eax
        CallAt(c, 0x004C9850, 0x004CFB69);  // 004CFB64 call 0x004C9850
        c.esp = c.esp + 0x10u;  // 004CFB69 add esp, 0x10
        Push(c, c.eax);  // 004CFB6C push eax
        Push(c, c.edi);  // 004CFB6D push edi
        W32(c.esp + 0x128u, 0x5u);  // 004CFB6E mov dword ptr [esp+0x128], 0x05
        CallAt(c, 0x0011DB20, 0x004CFB7E);  // 004CFB79 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004CFB7E add esp, 0x04
        if (c.eax == c.ebx) {  // 004CFB83 jnz 0x004CFB8A
            c.eax = 0x922E94u;  // 004CFB85 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004CFB8A push 0xB527D7F6
        c.ecx = c.eax;  // 004CFB8F mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CFB96);  // 004CFB91 call 0x0045CD50
        c.ecx = c.eax;  // 004CFB96 mov ecx, eax
        CallAt(c, 0x0045C270, 0x004CFB9D);  // 004CFB98 call 0x0045C270
        c.eax = R32(c.esp + 0xE8u);  // 004CFB9D mov eax, [esp+0xE8]
        ua = c.eax; ub = c.ebx;
        W32(c.esp + 0x120u, 0xFFFFFFFFu);  // 004CFBA6 mov dword ptr [esp+0x120], 0xFFFFFFFF
        if (ua == ub) goto loc_004CFBC5;  // 004CFBB1 jz 0x004CFBC5
        Push(c, c.eax);  // 004CFBB3 push eax
        CallAt(c, 0x002F5E10, 0x004CFBB9);  // 004CFBB4 call 0x002F5E10
        goto loc_004CFBC2;  // 004CFBB9 jmp 0x004CFBC2
    }
    Push(c, c.edi);  // 004CFBBB push edi
    CallAt(c, R32(0x9228D0u), 0x004CFBC2);  // 004CFBBC call [0x009228D0]
loc_004CFBC2:
    c.esp = c.esp + 0x4u;  // 004CFBC2 add esp, 0x04
loc_004CFBC5:
    Push(c, 0x3E99999Au);  // 004CFBC5 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004CFBCF);  // 004CFBCA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CFBCF add esp, 0x04
    goto loc_004CF0B7;  // 004CFBD2 jmp 0x004CF0B7
}

// BroLvl_tunisia_EndOn_WaitTill_event4_justincase1 (004D1330): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_GetEntArray ("event4_justincase1"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("event4_justincase2"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("event4_panzer_1"), the script interface's ScrEnt_SetGroupname ("event4_tanks"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("tunisia2::event4_AddFriendlyTargetsToTank"), the script interface's GScr_SetEntVar, Scr_WaitFrames, the script interface's ScrEnt_SetHealth, the script interface's GScr_GetEntArray ("event4_panzer_2"), the script interface's ScrEnt_SetGroupname ("event4_tanks"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("tunisia2::event4_AddFriendlyTargetsToTank"), the script interface's GScr_SetEntVar, Scr_WaitFrames, the script interface's ScrEnt_SetHealth, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, ScrField_hefb05f93_TUNISIA, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, ScrField_hefb05f93_TUNISIA, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, ScrField_hefb05f93_TUNISIA, BroLvl_tunisia_Event4RifleInfantry, BroLvl_tunisia_Event5TruckGuys, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event4_stuka1_start"), the script interface's GScr_GetVehicleNode ("script_noteworthy", "event4_drop_bomb_1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event4_stuka2_start"), the script interface's GScr_GetVehicleNode ("script_noteworthy", "event4_drop_bomb_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("Stuka_By_3"), BroLvl_tunisia_Wait_GetEntArray ("event4_tanks"), BroLvl_tunisia_Event3TankwaitFlak2, the script interface's Scr_QueueNotify (3 times) (notify hashes 0xFFFFFFFF, 0x6ABF357D, 0xCE270885, 0xCB47DCE3, 0x4BEAE305, 0xE8D1EA1C); sets to 1 the bytes +0x849, +0x8C4 of an object it holds (the level object for a notify); threads of BroScr_PanzerIVSetup_2, BroLvl_tunisia_Event4Stuka; in an SEH frame, its script strings released
void BroLvl_tunisia_EndOn_WaitTill_event4_justincase1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004D1330 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004D1336 push 0xFFFFFFFF
    Push(c, 0x345126u);  // 004D1338 push 0x345126
    Push(c, c.eax);  // 004D133D push eax
    c.eax = R32(0x921D6Cu);  // 004D133E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004D1343 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004D134A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 004D134F push ebx
    Push(c, c.ebp);  // 004D1350 push ebp
    Push(c, c.esi);  // 004D1351 push esi
    Push(c, c.edi);  // 004D1352 push edi
    if (ua != 0) {  // 004D1353 jz 0x004D135A
        c.eax = c.eax + 0x4u;  // 004D1355 add eax, 0x04
        goto loc_004D135C;  // 004D1358 jmp 0x004D135C
    }
    c.eax = 0u;  // 004D135A xor eax, eax
loc_004D135C:
    c.eax = R32(c.eax);  // 004D135C mov eax, [eax]
    Push(c, 0x6ABF357Du);  // 004D135E push 0x6ABF357D
    Push(c, c.eax);  // 004D1363 push eax
    CallAt(c, R32(0x922188u), 0x004D136A);  // 004D1364 call [0x00922188]
    c.ecx = R32(0x921D6Cu);  // 004D136A mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D1370 add esp, 0x08
    if (c.ecx != 0) {  // 004D1375 jz 0x004D137C
        c.ecx = c.ecx + 0x4u;  // 004D1377 add ecx, 0x04
        goto loc_004D137E;  // 004D137A jmp 0x004D137E
    }
    c.ecx = 0u;  // 004D137C xor ecx, ecx
loc_004D137E:
    c.eax = 0x8B47DCE3u;  // 004D137E mov eax, 0x8B47DCE3
    Push(c, c.eax);  // 004D1383 push eax
    Push(c, c.ecx);  // 004D1384 push ecx
    c.ecx = R32(c.ecx);  // 004D1385 mov ecx, [ecx]
    c.eax = c.esp;  // 004D1387 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D1389 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004D138D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D1394);  // 004D138F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004D1394 add esp, 0x08
    Push(c, 0x7FE370u);  // 004D1397 push 0x7FE370
    c.ecx = c.esp + 0x14u;  // 004D139C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D13A5);  // 004D13A0 call 0x0011EB50
    c.ebx = 0x1u;  // 004D13A5 mov ebx, 0x01
    Push(c, c.ebx);  // 004D13AA push ebx
    Push(c, 0x0u);  // 004D13AB push 0x00
    Push(c, 0x0u);  // 004D13AD push 0x00
    c.edx = c.esp + 0x1Cu;  // 004D13AF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004D13B3 push 0xD786B4C
    Push(c, c.edx);  // 004D13B8 push edx
    W32(c.esp + 0x38u, 0x0u);  // 004D13B9 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x004D13C7);  // 004D13C1 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004D13C7 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004D13CA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004D13CD lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004D13D1 mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 004D13D3 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D13DC);  // 004D13D7 call 0x0011D640
    Push(c, c.esi);  // 004D13DC push esi
    CallAt(c, R32(0x922214u), 0x004D13E3);  // 004D13DD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D13E3 add esp, 0x04
    if (c.eax != 0) {  // 004D13E8 jz 0x004D13F4
        Push(c, c.esi);  // 004D13EA push esi
        CallAt(c, R32(0x922540u), 0x004D13F1);  // 004D13EB call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004D13F1 add esp, 0x04
    }
    Push(c, 0x7FE35Cu);  // 004D13F4 push 0x7FE35C
    c.ecx = c.esp + 0x14u;  // 004D13F9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D1402);  // 004D13FD call 0x0011EB50
    Push(c, c.ebx);  // 004D1402 push ebx
    Push(c, 0x0u);  // 004D1403 push 0x00
    Push(c, 0x0u);  // 004D1405 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004D1407 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004D140B push 0xD786B4C
    Push(c, c.eax);  // 004D1410 push eax
    W32(c.esp + 0x38u, c.ebx);  // 004D1411 mov [esp+0x38], ebx
    CallAt(c, R32(0x9221C4u), 0x004D141B);  // 004D1415 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D141B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004D141E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004D1422 mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 004D1424 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D142D);  // 004D1428 call 0x0011D640
    Push(c, c.esi);  // 004D142D push esi
    CallAt(c, R32(0x922214u), 0x004D1434);  // 004D142E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D1434 add esp, 0x04
    if (c.eax != 0) {  // 004D1439 jz 0x004D1445
        Push(c, c.esi);  // 004D143B push esi
        CallAt(c, R32(0x922540u), 0x004D1442);  // 004D143C call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004D1442 add esp, 0x04
    }
    Push(c, 0x7FEEB4u);  // 004D1445 push 0x7FEEB4
    c.ecx = c.esp + 0x14u;  // 004D144A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D1453);  // 004D144E call 0x0011EB50
    Push(c, 0x0u);  // 004D1453 push 0x00
    Push(c, 0x0u);  // 004D1455 push 0x00
    Push(c, 0x0u);  // 004D1457 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004D1459 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004D145D push 0xD786B4C
    Push(c, c.ecx);  // 004D1462 push ecx
    W32(c.esp + 0x38u, 0x2u);  // 004D1463 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x004D1471);  // 004D146B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D1471 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004D1474 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004D1478 mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 004D147A mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D1483);  // 004D147E call 0x0011D640
    Push(c, c.esi);  // 004D1483 push esi
    CallAt(c, R32(0x922214u), 0x004D148A);  // 004D1484 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D148A add esp, 0x04
    ua = c.eax;
    c.edi = 0x1567F0u;  // 004D148F mov edi, 0x1567F0
    if (ua == 0) goto loc_004D153B;  // 004D1494 jz 0x004D153B
    Push(c, 0x7FE39Cu);  // 004D149A push 0x7FE39C
    c.ecx = c.esp + 0x14u;  // 004D149F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D14A8);  // 004D14A3 call 0x0011EB50
    Push(c, c.ecx);  // 004D14A8 push ecx
    c.edx = c.esp + 0x14u;  // 004D14A9 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 004D14AD mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004D14AF mov [esp+0x18], esp
    Push(c, c.edx);  // 004D14B3 push edx
    W32(c.esp + 0x2Cu, 0x3u);  // 004D14B4 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D5E0, 0x004D14C1);  // 004D14BC call 0x0011D5E0
    Push(c, c.esi);  // 004D14C1 push esi
    CallAt(c, R32(0x922C1Cu), 0x004D14C8);  // 004D14C2 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004D14C8 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004D14CB lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebp);  // 004D14CF mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D14D8);  // 004D14D3 call 0x0011D640
    Push(c, 0xCu);  // 004D14D8 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D14E0);  // 004D14DA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D14E0 add esp, 0x04
    if (c.eax != 0) {  // 004D14E5 jz 0x004D14F5
        W32(c.eax, 0x7F5BA0u);  // 004D14E7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004D14ED mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D14F0 mov [eax+0x08], esi
        goto loc_004D14F7;  // 004D14F3 jmp 0x004D14F7
    }
    c.eax = 0u;  // 004D14F5 xor eax, eax
loc_004D14F7:
    Push(c, 0x0u);  // 004D14F7 push 0x00
    Push(c, c.eax);  // 004D14F9 push eax
    Push(c, c.esi);  // 004D14FA push esi
    Push(c, 0x0u);  // 004D14FB push 0x00
    Push(c, 0x0u);  // 004D14FD push 0x00
    Push(c, 0x0u);  // 004D14FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D1507);  // 004D1501 call [0x0092216C]
    c.eax = c.esp + 0x2Cu;  // 004D1507 lea eax, [esp+0x2C]
    Push(c, 0x7FEE88u);  // 004D150B push 0x7FEE88
    Push(c, c.eax);  // 004D1510 push eax
    CallAt(c, 0x0011D890, 0x004D1516);  // 004D1511 call 0x0011D890
    c.eax = R32(c.eax);  // 004D1516 mov eax, [eax]
    Push(c, c.eax);  // 004D1518 push eax
    Push(c, 0xCE270885u);  // 004D1519 push 0xCE270885
    Push(c, c.esi);  // 004D151E push esi
    CallAt(c, R32(0x9221BCu), 0x004D1525);  // 004D151F call [0x009221BC]
    Push(c, 0x0u);  // 004D1525 push 0x00
    CallAt(c, 0x0011E540, 0x004D152C);  // 004D1527 call 0x0011E540
    Push(c, 0xDACu);  // 004D152C push 0xDAC
    Push(c, c.esi);  // 004D1531 push esi
    CallAt(c, R32(0x922B94u), 0x004D1538);  // 004D1532 call [0x00922B94]
    c.esp = c.esp + 0x38u;  // 004D1538 add esp, 0x38
loc_004D153B:
    Push(c, 0x7FEE78u);  // 004D153B push 0x7FEE78
    c.ecx = c.esp + 0x14u;  // 004D1540 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D1549);  // 004D1544 call 0x0011EB50
    Push(c, 0x0u);  // 004D1549 push 0x00
    Push(c, 0x0u);  // 004D154B push 0x00
    Push(c, 0x0u);  // 004D154D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004D154F lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004D1553 push 0xD786B4C
    Push(c, c.ecx);  // 004D1558 push ecx
    W32(c.esp + 0x38u, 0x4u);  // 004D1559 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x004D1567);  // 004D1561 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D1567 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004D156A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004D156E mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 004D1570 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D1579);  // 004D1574 call 0x0011D640
    Push(c, c.esi);  // 004D1579 push esi
    CallAt(c, R32(0x922214u), 0x004D1580);  // 004D157A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D1580 add esp, 0x04
    if (c.eax == 0) goto loc_004D162C;  // 004D1585 jz 0x004D162C
    Push(c, 0x7FE39Cu);  // 004D158B push 0x7FE39C
    c.ecx = c.esp + 0x14u;  // 004D1590 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D1599);  // 004D1594 call 0x0011EB50
    Push(c, c.ecx);  // 004D1599 push ecx
    c.edx = c.esp + 0x14u;  // 004D159A lea edx, [esp+0x14]
    c.ecx = c.esp;  // 004D159E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004D15A0 mov [esp+0x18], esp
    Push(c, c.edx);  // 004D15A4 push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 004D15A5 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D5E0, 0x004D15B2);  // 004D15AD call 0x0011D5E0
    Push(c, c.esi);  // 004D15B2 push esi
    CallAt(c, R32(0x922C1Cu), 0x004D15B9);  // 004D15B3 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004D15B9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004D15BC lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebp);  // 004D15C0 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D15C9);  // 004D15C4 call 0x0011D640
    Push(c, 0xCu);  // 004D15C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D15D1);  // 004D15CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D15D1 add esp, 0x04
    if (c.eax != 0) {  // 004D15D6 jz 0x004D15E6
        W32(c.eax, 0x7F5BA0u);  // 004D15D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004D15DE mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D15E1 mov [eax+0x08], esi
        goto loc_004D15E8;  // 004D15E4 jmp 0x004D15E8
    }
    c.eax = 0u;  // 004D15E6 xor eax, eax
loc_004D15E8:
    Push(c, 0x0u);  // 004D15E8 push 0x00
    Push(c, c.eax);  // 004D15EA push eax
    Push(c, c.esi);  // 004D15EB push esi
    Push(c, 0x0u);  // 004D15EC push 0x00
    Push(c, 0x0u);  // 004D15EE push 0x00
    Push(c, 0x0u);  // 004D15F0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D15F8);  // 004D15F2 call [0x0092216C]
    c.eax = c.esp + 0x2Cu;  // 004D15F8 lea eax, [esp+0x2C]
    Push(c, 0x7FEE88u);  // 004D15FC push 0x7FEE88
    Push(c, c.eax);  // 004D1601 push eax
    CallAt(c, 0x0011D890, 0x004D1607);  // 004D1602 call 0x0011D890
    c.eax = R32(c.eax);  // 004D1607 mov eax, [eax]
    Push(c, c.eax);  // 004D1609 push eax
    Push(c, 0xCE270885u);  // 004D160A push 0xCE270885
    Push(c, c.esi);  // 004D160F push esi
    CallAt(c, R32(0x9221BCu), 0x004D1616);  // 004D1610 call [0x009221BC]
    Push(c, 0x0u);  // 004D1616 push 0x00
    CallAt(c, 0x0011E540, 0x004D161D);  // 004D1618 call 0x0011E540
    Push(c, 0xDACu);  // 004D161D push 0xDAC
    Push(c, c.esi);  // 004D1622 push esi
    CallAt(c, R32(0x922B94u), 0x004D1629);  // 004D1623 call [0x00922B94]
    c.esp = c.esp + 0x38u;  // 004D1629 add esp, 0x38
loc_004D162C:
    c.esi = R32(0x921D6Cu);  // 004D162C mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D1632 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D1638 add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004D1640 jnbe 0x004D164C
        Push(c, 0x4u);  // 004D1642 push 0x04
        Push(c, c.ebx);  // 004D1644 push ebx
        c.ecx = c.esi;  // 004D1645 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D164C);  // 004D1647 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D164C mov esi, [esi]
    c.esi = R32(c.esi);  // 004D164E mov esi, [esi]
    Push(c, c.esi);  // 004D1650 push esi
    CallAt(c, R32(0x922210u), 0x004D1657);  // 004D1651 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D1657 add esp, 0x04
    if (c.eax != 0) {  // 004D165C jz 0x004D169A
        c.esi = R32(0x921D6Cu);  // 004D165E mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004D1664 mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004D166A add esi, 0x90C
        if (int32_t(c.eax) == 0) {  // 004D1672 jnbe 0x004D167E
            Push(c, 0x4u);  // 004D1674 push 0x04
            Push(c, c.ebx);  // 004D1676 push ebx
            c.ecx = c.esi;  // 004D1677 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004D167E);  // 004D1679 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 004D167E mov esi, [esi]
        Push(c, c.ecx);  // 004D1680 push ecx
        c.ecx = R32(c.esi);  // 004D1681 mov ecx, [esi]
        c.eax = c.esp;  // 004D1683 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D1685 mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 004D1689 mov [eax], ecx
        CallAt(c, 0x004BABD0, 0x004D1690);  // 004D168B call 0x004BABD0
        c.xmm[0] = X86Xmm{};  // 004D1690 xorps xmm0, xmm0
        c.esp = c.esp + 0x4u;  // 004D1693 add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 004D1696 movss [eax], xmm0
    }
    c.esi = R32(0x921D6Cu);  // 004D169A mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D16A0 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D16A6 add esi, 0x90C
    if (c.eax <= c.ebx) {  // 004D16AE jnbe 0x004D16BB
        Push(c, 0x5u);  // 004D16B0 push 0x05
        Push(c, 0x2u);  // 004D16B2 push 0x02
        c.ecx = c.esi;  // 004D16B4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D16BB);  // 004D16B6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D16BB mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D16BD add eax, 0x04
    c.eax = R32(c.eax);  // 004D16C0 mov eax, [eax]
    Push(c, c.eax);  // 004D16C2 push eax
    CallAt(c, R32(0x922210u), 0x004D16C9);  // 004D16C3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D16C9 add esp, 0x04
    if (c.eax != 0) {  // 004D16CE jz 0x004D1711
        c.esi = R32(0x921D6Cu);  // 004D16D0 mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004D16D6 mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004D16DC add esi, 0x90C
        if (c.eax <= c.ebx) {  // 004D16E4 jnbe 0x004D16F1
            Push(c, 0x5u);  // 004D16E6 push 0x05
            Push(c, 0x2u);  // 004D16E8 push 0x02
            c.ecx = c.esi;  // 004D16EA mov ecx, esi
            CallAt(c, 0x00015A90, 0x004D16F1);  // 004D16EC call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004D16F1 mov eax, [esi]
        c.edx = R32(c.eax + 0x4u);  // 004D16F3 mov edx, [eax+0x04]
        Push(c, c.ecx);  // 004D16F6 push ecx
        c.eax = c.eax + 0x4u;  // 004D16F7 add eax, 0x04
        c.ecx = c.esp;  // 004D16FA mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 004D16FC mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 004D1700 mov [ecx], edx
        CallAt(c, 0x004BABD0, 0x004D1707);  // 004D1702 call 0x004BABD0
        c.xmm[0] = X86Xmm{};  // 004D1707 xorps xmm0, xmm0
        c.esp = c.esp + 0x4u;  // 004D170A add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 004D170D movss [eax], xmm0
    }
    c.esi = R32(0x921D6Cu);  // 004D1711 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D1717 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D171D add esi, 0x90C
    c.edi = 0x2u;  // 004D1723 mov edi, 0x02
    ua = c.eax; ub = c.edi;
    c.ebx = 0x6u;  // 004D172A mov ebx, 0x06
    if (ua <= ub) {  // 004D172F jnbe 0x004D173B
        Push(c, c.ebx);  // 004D1731 push ebx
        Push(c, 0x3u);  // 004D1732 push 0x03
        c.ecx = c.esi;  // 004D1734 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D173B);  // 004D1736 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D173B mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D173D add eax, 0x08
    c.eax = R32(c.eax);  // 004D1740 mov eax, [eax]
    Push(c, c.eax);  // 004D1742 push eax
    CallAt(c, R32(0x922210u), 0x004D1749);  // 004D1743 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D1749 add esp, 0x04
    if (c.eax != 0) {  // 004D174E jz 0x004D178F
        c.esi = R32(0x921D6Cu);  // 004D1750 mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004D1756 mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004D175C add esi, 0x90C
        if (c.eax <= c.edi) {  // 004D1764 jnbe 0x004D1770
            Push(c, c.ebx);  // 004D1766 push ebx
            Push(c, 0x3u);  // 004D1767 push 0x03
            c.ecx = c.esi;  // 004D1769 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004D1770);  // 004D176B call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004D1770 mov eax, [esi]
        Push(c, c.ecx);  // 004D1772 push ecx
        c.eax = c.eax + 0x8u;  // 004D1773 add eax, 0x08
        c.eax = R32(c.eax);  // 004D1776 mov eax, [eax]
        c.ecx = c.esp;  // 004D1778 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 004D177A mov [esp+0x18], esp
        W32(c.ecx, c.eax);  // 004D177E mov [ecx], eax
        CallAt(c, 0x004BABD0, 0x004D1785);  // 004D1780 call 0x004BABD0
        c.xmm[0] = X86Xmm{};  // 004D1785 xorps xmm0, xmm0
        c.esp = c.esp + 0x4u;  // 004D1788 add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 004D178B movss [eax], xmm0
    }
    CallAt(c, 0x004BCBC0, 0x004D1794);  // 004D178F call 0x004BCBC0
    CallAt(c, 0x004C1EF0, 0x004D1799);  // 004D1794 call 0x004C1EF0
    c.eax = R32(0x921D6Cu);  // 004D1799 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D17A0 jz 0x004D17A7
        c.eax = c.eax + 0x4u;  // 004D17A2 add eax, 0x04
        goto loc_004D17A9;  // 004D17A5 jmp 0x004D17A9
    }
    c.eax = 0u;  // 004D17A7 xor eax, eax
loc_004D17A9:
    c.esi = R32(c.eax);  // 004D17A9 mov esi, [eax]
    Push(c, 0xCu);  // 004D17AB push 0x0C
    CallAt(c, R32(0x922928u), 0x004D17B3);  // 004D17AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D17B3 add esp, 0x04
    if (c.eax != 0) {  // 004D17B8 jz 0x004D17CC
        W32(c.eax, 0x7F5BA0u);  // 004D17BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CDB80u);  // 004D17C0 mov dword ptr [eax+0x04], 0x4CDB80
        W32(c.eax + 0x8u, c.esi);  // 004D17C7 mov [eax+0x08], esi
        goto loc_004D17CE;  // 004D17CA jmp 0x004D17CE
    }
    c.eax = 0u;  // 004D17CC xor eax, eax
loc_004D17CE:
    Push(c, 0x0u);  // 004D17CE push 0x00
    Push(c, c.eax);  // 004D17D0 push eax
    Push(c, c.esi);  // 004D17D1 push esi
    Push(c, 0x0u);  // 004D17D2 push 0x00
    Push(c, 0x0u);  // 004D17D4 push 0x00
    Push(c, 0x0u);  // 004D17D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D17DE);  // 004D17D8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D17DE add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D17E1 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D17E6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D17EF);  // 004D17EA call 0x0011EB50
    Push(c, 0x7FEE64u);  // 004D17EF push 0x7FEE64
    c.ecx = c.esp + 0x14u;  // 004D17F4 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 004D17F8 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x004D1801);  // 004D17FC call 0x0011EB50
    Push(c, 0x0u);  // 004D1801 push 0x00
    Push(c, 0x0u);  // 004D1803 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004D1805 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D1809 push ecx
    c.edx = c.esp + 0x1Cu;  // 004D180A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004D180E push edx
    W8(c.esp + 0x34u, uint8_t(0x7u));  // 004D180F mov byte ptr [esp+0x34], 0x07
    CallAt(c, R32(0x9221D0u), 0x004D181A);  // 004D1814 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D181A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004D181D lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004D1821 mov edi, eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004D1823 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004D182C);  // 004D1827 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D182C lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 004D1830 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D1839);  // 004D1834 call 0x0011D640
    Push(c, 0x833AB0u);  // 004D1839 push 0x833AB0
    c.ecx = c.esp + 0x14u;  // 004D183E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D1847);  // 004D1842 call 0x0011EB50
    Push(c, 0x7FEE50u);  // 004D1847 push 0x7FEE50
    c.ecx = c.esp + 0x18u;  // 004D184C lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x8u);  // 004D1850 mov dword ptr [esp+0x28], 0x08
    CallAt(c, 0x0011EB50, 0x004D185D);  // 004D1858 call 0x0011EB50
    Push(c, 0x0u);  // 004D185D push 0x00
    Push(c, 0x0u);  // 004D185F push 0x00
    c.eax = c.esp + 0x18u;  // 004D1861 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004D1865 push eax
    c.ecx = c.esp + 0x20u;  // 004D1866 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004D186A push ecx
    W8(c.esp + 0x34u, uint8_t(0x9u));  // 004D186B mov byte ptr [esp+0x34], 0x09
    CallAt(c, R32(0x9221D0u), 0x004D1876);  // 004D1870 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D1876 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D1879 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004D187D mov ebp, eax
    W8(c.esp + 0x24u, uint8_t(0x8u));  // 004D187F mov byte ptr [esp+0x24], 0x08
    CallAt(c, 0x0011D640, 0x004D1889);  // 004D1884 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004D1889 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004D188D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D189A);  // 004D1895 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004D189A mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D18A1 jz 0x004D18A8
        c.eax = c.eax + 0x4u;  // 004D18A3 add eax, 0x04
        goto loc_004D18AA;  // 004D18A6 jmp 0x004D18AA
    }
    c.eax = 0u;  // 004D18A8 xor eax, eax
loc_004D18AA:
    c.esi = R32(c.eax);  // 004D18AA mov esi, [eax]
    Push(c, 0x14u);  // 004D18AC push 0x14
    CallAt(c, R32(0x922928u), 0x004D18B4);  // 004D18AE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D18B4 add esp, 0x04
    if (c.eax != 0) {  // 004D18B9 jz 0x004D18D3
        W32(c.eax, 0x7FCEE4u);  // 004D18BB mov dword ptr [eax], 0x7FCEE4
        W32(c.eax + 0x4u, 0x4BCD40u);  // 004D18C1 mov dword ptr [eax+0x04], 0x4BCD40
        W32(c.eax + 0x8u, c.esi);  // 004D18C8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D18CB mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebp);  // 004D18CE mov [eax+0x10], ebp
        goto loc_004D18D5;  // 004D18D1 jmp 0x004D18D5
    }
    c.eax = 0u;  // 004D18D3 xor eax, eax
loc_004D18D5:
    Push(c, 0x0u);  // 004D18D5 push 0x00
    Push(c, c.eax);  // 004D18D7 push eax
    Push(c, c.esi);  // 004D18D8 push esi
    Push(c, 0x0u);  // 004D18D9 push 0x00
    Push(c, 0x0u);  // 004D18DB push 0x00
    Push(c, 0x0u);  // 004D18DD push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D18E5);  // 004D18DF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D18E5 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D18E8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004D18ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D18F6);  // 004D18F1 call 0x0011EB50
    c.ebx = 0xAu;  // 004D18F6 mov ebx, 0x0A
    Push(c, 0x7FEE3Cu);  // 004D18FB push 0x7FEE3C
    c.ecx = c.esp + 0x18u;  // 004D1900 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebx);  // 004D1904 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x004D190D);  // 004D1908 call 0x0011EB50
    Push(c, 0x0u);  // 004D190D push 0x00
    Push(c, 0x0u);  // 004D190F push 0x00
    c.edx = c.esp + 0x18u;  // 004D1911 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D1915 push edx
    c.eax = c.esp + 0x20u;  // 004D1916 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D191A push eax
    W8(c.esp + 0x34u, uint8_t(0xBu));  // 004D191B mov byte ptr [esp+0x34], 0x0B
    CallAt(c, R32(0x9221D0u), 0x004D1926);  // 004D1920 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D1926 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D1929 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004D192D mov edi, eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004D192F mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004D1938);  // 004D1933 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004D1938 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 004D193B lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 004D193F mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x004D1948);  // 004D1943 call 0x0011D640
    Push(c, 0x833AB0u);  // 004D1948 push 0x833AB0
    c.ecx = c.esp + 0x14u;  // 004D194D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D1956);  // 004D1951 call 0x0011EB50
    Push(c, 0x7FEE28u);  // 004D1956 push 0x7FEE28
    c.ecx = c.esp + 0x18u;  // 004D195B lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0xCu);  // 004D195F mov dword ptr [esp+0x28], 0x0C
    CallAt(c, 0x0011EB50, 0x004D196C);  // 004D1967 call 0x0011EB50
    Push(c, 0x0u);  // 004D196C push 0x00
    Push(c, 0x0u);  // 004D196E push 0x00
    c.ecx = c.esp + 0x18u;  // 004D1970 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004D1974 push ecx
    c.edx = c.esp + 0x20u;  // 004D1975 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004D1979 push edx
    W8(c.esp + 0x34u, uint8_t(0xDu));  // 004D197A mov byte ptr [esp+0x34], 0x0D
    CallAt(c, R32(0x9221D0u), 0x004D1985);  // 004D197F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D1985 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D1988 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004D198C mov ebp, eax
    W8(c.esp + 0x24u, uint8_t(0xCu));  // 004D198E mov byte ptr [esp+0x24], 0x0C
    CallAt(c, 0x0011D640, 0x004D1998);  // 004D1993 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004D1998 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 004D199C mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x004D19A5);  // 004D19A0 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004D19A5 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D19AC jz 0x004D19B3
        c.eax = c.eax + 0x4u;  // 004D19AE add eax, 0x04
        goto loc_004D19B5;  // 004D19B1 jmp 0x004D19B5
    }
    c.eax = 0u;  // 004D19B3 xor eax, eax
loc_004D19B5:
    c.esi = R32(c.eax);  // 004D19B5 mov esi, [eax]
    Push(c, 0x14u);  // 004D19B7 push 0x14
    CallAt(c, R32(0x922928u), 0x004D19BF);  // 004D19B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D19BF add esp, 0x04
    if (c.eax != 0) {  // 004D19C4 jz 0x004D19DE
        W32(c.eax, 0x7FCEE4u);  // 004D19C6 mov dword ptr [eax], 0x7FCEE4
        W32(c.eax + 0x4u, 0x4BCD40u);  // 004D19CC mov dword ptr [eax+0x04], 0x4BCD40
        W32(c.eax + 0x8u, c.esi);  // 004D19D3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D19D6 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebp);  // 004D19D9 mov [eax+0x10], ebp
        goto loc_004D19E0;  // 004D19DC jmp 0x004D19E0
    }
    c.eax = 0u;  // 004D19DE xor eax, eax
loc_004D19E0:
    Push(c, 0x0u);  // 004D19E0 push 0x00
    Push(c, c.eax);  // 004D19E2 push eax
    Push(c, c.esi);  // 004D19E3 push esi
    Push(c, 0x0u);  // 004D19E4 push 0x00
    Push(c, 0x0u);  // 004D19E6 push 0x00
    Push(c, 0x0u);  // 004D19E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D19F0);  // 004D19EA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D19F0 add esp, 0x18
    Push(c, 0x7FEE1Cu);  // 004D19F3 push 0x7FEE1C
    c.ecx = c.esp + 0x1Cu;  // 004D19F8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D1A01);  // 004D19FC call 0x0011EB50
    c.ecx = R32(0x921D88u);  // 004D1A01 mov ecx, [0x00921D88]
    Push(c, 0x0u);  // 004D1A07 push 0x00
    Push(c, 0x0u);  // 004D1A09 push 0x00
    Push(c, 0x0u);  // 004D1A0B push 0x00
    c.eax = c.esp + 0x24u;  // 004D1A0D lea eax, [esp+0x24]
    Push(c, c.eax);  // 004D1A11 push eax
    Push(c, c.ecx);  // 004D1A12 push ecx
    W32(c.esp + 0x38u, 0xEu);  // 004D1A13 mov dword ptr [esp+0x38], 0x0E
    CallAt(c, R32(0x9221DCu), 0x004D1A21);  // 004D1A1B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004D1A21 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004D1A24 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.ebx);  // 004D1A28 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x004D1A31);  // 004D1A2C call 0x0011D640
    Push(c, c.ecx);  // 004D1A31 push ecx
    c.ecx = c.esp;  // 004D1A32 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004D1A34 mov [esp+0x18], esp
    Push(c, 0x7FE39Cu);  // 004D1A38 push 0x7FE39C
    CallAt(c, 0x0011EB50, 0x004D1A42);  // 004D1A3D call 0x0011EB50
    CallAt(c, 0x004C6F10, 0x004D1A47);  // 004D1A42 call 0x004C6F10
    c.esp = c.esp + 0x4u;  // 004D1A47 add esp, 0x04
    CallAt(c, 0x004B4F10, 0x004D1A4F);  // 004D1A4A call 0x004B4F10
    c.eax = R32(0x921D6Cu);  // 004D1A4F mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D1A56 jz 0x004D1A5D
        c.eax = c.eax + 0x4u;  // 004D1A58 add eax, 0x04
        goto loc_004D1A5F;  // 004D1A5B jmp 0x004D1A5F
    }
    c.eax = 0u;  // 004D1A5D xor eax, eax
loc_004D1A5F:
    c.edx = R32(c.eax);  // 004D1A5F mov edx, [eax]
    Push(c, 0xCB47DCE3u);  // 004D1A61 push 0xCB47DCE3
    Push(c, c.edx);  // 004D1A66 push edx
    CallAt(c, R32(0x9221A4u), 0x004D1A6D);  // 004D1A67 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004D1A6D mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D1A72 add esp, 0x08
    if (c.eax != 0) {  // 004D1A77 jz 0x004D1A7E
        c.eax = c.eax + 0x4u;  // 004D1A79 add eax, 0x04
        goto loc_004D1A80;  // 004D1A7C jmp 0x004D1A80
    }
    c.eax = 0u;  // 004D1A7E xor eax, eax
loc_004D1A80:
    c.eax = R32(c.eax);  // 004D1A80 mov eax, [eax]
    Push(c, 0x4BEAE305u);  // 004D1A82 push 0x4BEAE305
    Push(c, c.eax);  // 004D1A87 push eax
    CallAt(c, R32(0x9221A4u), 0x004D1A8E);  // 004D1A88 call [0x009221A4]
    c.ecx = R32(0x921D6Cu);  // 004D1A8E mov ecx, [0x00921D6C]
    W8(c.ecx + 0x849u, uint8_t(0x1u));  // 004D1A94 mov byte ptr [ecx+0x849], 0x01
    c.edx = R32(0x921D6Cu);  // 004D1A9B mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x4u);  // 004D1AA1 mov eax, [edx+0x04]
    Push(c, 0xE8D1EA1Cu);  // 004D1AA4 push 0xE8D1EA1C
    Push(c, c.eax);  // 004D1AA9 push eax
    CallAt(c, R32(0x9221A4u), 0x004D1AB0);  // 004D1AAA call [0x009221A4]
    c.ecx = R32(0x921D6Cu);  // 004D1AB0 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x10u;  // 004D1AB6 add esp, 0x10
    c.edi = Pop(c);  // 004D1AB9 pop edi
    c.esi = Pop(c);  // 004D1ABA pop esi
    W8(c.ecx + 0x8C4u, uint8_t(0x1u));  // 004D1ABB mov byte ptr [ecx+0x8C4], 0x01
    c.ecx = R32(c.esp + 0x14u);  // 004D1AC2 mov ecx, [esp+0x14]
    c.ebp = Pop(c);  // 004D1AC6 pop ebp
    W32(c.fs_base, c.ecx);  // 004D1AC7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D1ACE pop ebx
    c.esp = c.esp + 0x18u;  // 004D1ACF add esp, 0x18
    return Ret(c);  // 004D1AD2 ret
}

// BroLvl_tunisia_SkipToDropoff4 (004D8460): calls the script interface's GScr_GetVehicleNode ("targetname", "event6_dropoff4"), the script interface's ScrVehNode_GetOrigin, the script interface's Player_Teleport, the script interface's GScr_FindZone ("tunisia_zone08"), the script interface's GScr_FindZone ("tunisia_zone09"), the script interface's GScr_FindZone ("tunisia_zone10"), Scr_WaitOnObject (3 times), BroLvl_tunisia_CrossroadsInfantry, the script interface's GScr_SetCvar ("r_zfar"), the script interface's GScr_GetEntArray ("player_tank"), the script interface's GScr_Delete, the script interface's ScrVehNode_GetOrigin ("stuart_tunisia", "player_tank", "v_stuart_mp"), the script interface's GScr_SpawnVehicle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_UseBy, BroLvl_tunisia_SkipToApplyDifficulty_WaitFrames_4B8990, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event6_dropoff1"), DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event6_dropoff2"), DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event6_dropoff3"), DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_tunisia_HandleEarlyEventGroups, BroLvl_tunisia_Event3Event4Spots, the script interface's GameApi_SetFloat34AndBump, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_tunisia_Event3TankWait, the script interface's Scr_QueueNotify (4 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, DynArray_Resize, the script interface's GScr_Vehicle_StartPath (notify hashes 0xFFFFFFFF, 0xFD2768EA, 0xB2CD278E, 0x4BEAC305, 0x4BEAE305, 0xC6B57A8C, 0x3F800000); sets to 1 the bytes +0x5C, +0x94C, +0x849, +0x84A of an object it holds (the level object for a notify); threads of BroScr_TunisiaPanzerIVInit, BroLvl_tunisia_TurretThink; in an SEH frame, its script strings released
void BroLvl_tunisia_SkipToDropoff4(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004D8460 push 0xFFFFFFFF
    Push(c, 0x3455E9u);  // 004D8462 push 0x3455E9
    c.eax = R32(c.fs_base);  // 004D8467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D846D push eax
    W32(c.fs_base, c.esp);  // 004D846E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004D8475 sub esp, 0x34
    Push(c, c.ebx);  // 004D8478 push ebx
    Push(c, c.ebp);  // 004D8479 push ebp
    Push(c, c.esi);  // 004D847A push esi
    Push(c, c.edi);  // 004D847B push edi
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004D847C or ebp, 0xFFFFFFFF
    Push(c, 0x82DDA8u);  // 004D847F push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D8484 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.ebp);  // 004D8488 mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x004D8491);  // 004D848C call 0x0011EB50
    Push(c, 0x7FF33Cu);  // 004D8491 push 0x7FF33C
    c.ecx = c.esp + 0x18u;  // 004D8496 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, 0x0u);  // 004D849A mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011EB50, 0x004D84A7);  // 004D84A2 call 0x0011EB50
    Push(c, 0x0u);  // 004D84A7 push 0x00
    Push(c, 0x0u);  // 004D84A9 push 0x00
    c.eax = c.esp + 0x20u;  // 004D84AB lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D84AF push eax
    c.ecx = c.esp + 0x20u;  // 004D84B0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004D84B4 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 004D84B5 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221D0u), 0x004D84C0);  // 004D84BA call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D84C0 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D84C3 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 004D84C7 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 004D84CB mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x004D84D5);  // 004D84D0 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D84D5 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D84D9 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D84E2);  // 004D84DD call 0x0011D640
    c.edx = R32(c.esp + 0x10u);  // 004D84E2 mov edx, [esp+0x10]
    Push(c, c.edx);  // 004D84E6 push edx
    c.eax = c.esp + 0x30u;  // 004D84E7 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004D84EB push eax
    CallAt(c, R32(0x922AF0u), 0x004D84F2);  // 004D84EC call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004D84F2 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004D84F4 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D84F8 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 004D84FB mov [esp+0x2C], edx
    c.edx = R32(0x921D88u);  // 004D84FF mov edx, [0x00921D88]
    c.eax = R32(c.eax + 0x8u);  // 004D8505 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 004D8508 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004D850C push ecx
    Push(c, c.edx);  // 004D850D push edx
    W32(c.esp + 0x38u, c.eax);  // 004D850E mov [esp+0x38], eax
    CallAt(c, R32(0x9227F4u), 0x004D8518);  // 004D8512 call [0x009227F4]
    c.esp = c.esp + 0x10u;  // 004D8518 add esp, 0x10
    Push(c, 0x7FF270u);  // 004D851B push 0x7FF270
    c.ecx = c.esp + 0x1Cu;  // 004D8520 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D8529);  // 004D8524 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004D8529 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004D852D push eax
    W32(c.esp + 0x50u, 0x2u);  // 004D852E mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x922494u), 0x004D853C);  // 004D8536 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004D853C mov ecx, [0x00921D6C]
    W32(c.ecx + 0x91Cu, c.eax);  // 004D8542 mov [ecx+0x91C], eax
    c.esp = c.esp + 0x4u;  // 004D8548 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004D854B lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D854F mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D8558);  // 004D8553 call 0x0011D640
    Push(c, 0x7FF32Cu);  // 004D8558 push 0x7FF32C
    c.ecx = c.esp + 0x1Cu;  // 004D855D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D8566);  // 004D8561 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004D8566 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D856A push edx
    W32(c.esp + 0x50u, 0x3u);  // 004D856B mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x922494u), 0x004D8579);  // 004D8573 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004D8579 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x894u, c.eax);  // 004D857F mov [ecx+0x894], eax
    c.esp = c.esp + 0x4u;  // 004D8585 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004D8588 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D858C mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D8595);  // 004D8590 call 0x0011D640
    Push(c, 0x7FF31Cu);  // 004D8595 push 0x7FF31C
    c.ecx = c.esp + 0x1Cu;  // 004D859A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D85A3);  // 004D859E call 0x0011EB50
    W32(c.esp + 0x4Cu, 0x4u);  // 004D85A3 mov dword ptr [esp+0x4C], 0x04
    c.edx = c.esp + 0x18u;  // 004D85AB lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D85AF push edx
    CallAt(c, R32(0x922494u), 0x004D85B6);  // 004D85B0 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004D85B6 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8ECu, c.eax);  // 004D85BC mov [ecx+0x8EC], eax
    c.esp = c.esp + 0x4u;  // 004D85C2 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004D85C5 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D85C9 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D85D2);  // 004D85CD call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004D85D2 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x91Cu);  // 004D85D8 mov eax, [edx+0x91C]
    Push(c, c.eax);  // 004D85DE push eax
    CallAt(c, 0x0011E780, 0x004D85E4);  // 004D85DF call 0x0011E780
    c.ecx = R32(0x921D6Cu);  // 004D85E4 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x894u);  // 004D85EA mov edx, [ecx+0x894]
    Push(c, c.edx);  // 004D85F0 push edx
    CallAt(c, 0x0011E780, 0x004D85F6);  // 004D85F1 call 0x0011E780
    c.eax = R32(0x921D6Cu);  // 004D85F6 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8ECu);  // 004D85FB mov ecx, [eax+0x8EC]
    Push(c, c.ecx);  // 004D8601 push ecx
    CallAt(c, 0x0011E780, 0x004D8607);  // 004D8602 call 0x0011E780
    c.ecx = R32(0x921D6Cu);  // 004D8607 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004D860D add esp, 0x0C
    if (c.ecx != 0) {  // 004D8612 jz 0x004D8619
        c.ecx = c.ecx + 0x4u;  // 004D8614 add ecx, 0x04
        goto loc_004D861B;  // 004D8617 jmp 0x004D861B
    }
    c.ecx = 0u;  // 004D8619 xor ecx, ecx
loc_004D861B:
    c.edx = R32(c.ecx);  // 004D861B mov edx, [ecx]
    Push(c, c.ecx);  // 004D861D push ecx
    c.eax = c.esp;  // 004D861E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D8620 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 004D8624 mov [eax], edx
    CallAt(c, 0x004C0310, 0x004D862B);  // 004D8626 call 0x004C0310
    Push(c, 0x7FF268u);  // 004D862B push 0x7FF268
    Push(c, 0x83C34Cu);  // 004D8630 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x004D863B);  // 004D8635 call [0x009222E4]
    c.esp = c.esp + 0xCu;  // 004D863B add esp, 0x0C
    Push(c, 0x82DD9Cu);  // 004D863E push 0x82DD9C
    c.ecx = c.esp + 0x1Cu;  // 004D8643 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D864C);  // 004D8647 call 0x0011EB50
    Push(c, 0x0u);  // 004D864C push 0x00
    Push(c, 0x0u);  // 004D864E push 0x00
    Push(c, 0x0u);  // 004D8650 push 0x00
    c.eax = c.esp + 0x24u;  // 004D8652 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004D8656 push 0xD786B4C
    Push(c, c.eax);  // 004D865B push eax
    W32(c.esp + 0x60u, 0x5u);  // 004D865C mov dword ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9221C4u), 0x004D866A);  // 004D8664 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D866A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004D866D lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004D8671 mov esi, eax
    W32(c.esp + 0x4Cu, c.ebp);  // 004D8673 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D867C);  // 004D8677 call 0x0011D640
    Push(c, c.esi);  // 004D867C push esi
    CallAt(c, R32(0x922540u), 0x004D8683);  // 004D867D call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004D8683 add esp, 0x04
    Push(c, 0x7FEC0Cu);  // 004D8686 push 0x7FEC0C
    c.ecx = c.esp + 0x20u;  // 004D868B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004D8694);  // 004D868F call 0x0011EB50
    Push(c, 0x82DD9Cu);  // 004D8694 push 0x82DD9C
    c.ecx = c.esp + 0x18u;  // 004D8699 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, 0x6u);  // 004D869D mov dword ptr [esp+0x50], 0x06
    CallAt(c, 0x0011EB50, 0x004D86AA);  // 004D86A5 call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 004D86AA mov bl, 0x07
    Push(c, 0x7FEC00u);  // 004D86AC push 0x7FEC00
    c.ecx = c.esp + 0x1Cu;  // 004D86B1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004D86B5 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011EB50, 0x004D86BE);  // 004D86B9 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 004D86BE mov ecx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 004D86C2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF38u));  // 004D86C5 movss xmm1, dword ptr [0x0083EF38]
    Push(c, c.ecx);  // 004D86CD push ecx
    c.edx = c.esp + 0x3Cu;  // 004D86CE lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D86D2 push edx
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004D86D3 mov byte ptr [esp+0x54], 0x08
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004D86D8 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 004D86DE movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004D86E4 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922AF0u), 0x004D86F0);  // 004D86EA call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004D86F0 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004D86F2 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D86F6 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 004D86F9 push 0x00
    W32(c.esp + 0x3Cu, c.edx);  // 004D86FB mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 004D86FF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 004D8702 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004D8706 push ecx
    c.edx = c.esp + 0x3Cu;  // 004D8707 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D870B push edx
    W32(c.esp + 0x48u, c.eax);  // 004D870C mov [esp+0x48], eax
    c.eax = c.esp + 0x30u;  // 004D8710 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004D8714 push eax
    c.ecx = c.esp + 0x2Cu;  // 004D8715 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004D8719 push ecx
    c.edx = c.esp + 0x34u;  // 004D871A lea edx, [esp+0x34]
    Push(c, c.edx);  // 004D871E push edx
    CallAt(c, R32(0x9222FCu), 0x004D8725);  // 004D871F call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004D8725 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 004D8728 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004D872C mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004D872E mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004D8737);  // 004D8732 call 0x0011D640
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 004D8737 mov byte ptr [esp+0x4C], 0x06
    c.ecx = c.esp + 0x14u;  // 004D873C lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x004D8745);  // 004D8740 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004D8745 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D8749 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D8752);  // 004D874D call 0x0011D640
    Push(c, 0xCu);  // 004D8752 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D875A);  // 004D8754 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D875A add esp, 0x04
    if (c.eax != 0) {  // 004D875F jz 0x004D8773
        W32(c.eax, 0x7F5BA0u);  // 004D8761 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1579D0u);  // 004D8767 mov dword ptr [eax+0x04], 0x1579D0
        W32(c.eax + 0x8u, c.esi);  // 004D876E mov [eax+0x08], esi
        goto loc_004D8775;  // 004D8771 jmp 0x004D8775
    }
    c.eax = 0u;  // 004D8773 xor eax, eax
loc_004D8775:
    Push(c, 0x0u);  // 004D8775 push 0x00
    Push(c, c.eax);  // 004D8777 push eax
    Push(c, c.esi);  // 004D8778 push esi
    Push(c, 0x0u);  // 004D8779 push 0x00
    Push(c, 0x0u);  // 004D877B push 0x00
    Push(c, 0x0u);  // 004D877D push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D8785);  // 004D877F call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004D8785 mov eax, [0x00921D6C]
    W32(c.eax + 0x6ECu, c.esi);  // 004D878A mov [eax+0x6EC], esi
    c.ecx = R32(0x921D6Cu);  // 004D8790 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x7F8u);  // 004D8796 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 004D879C push eax
    Push(c, c.esi);  // 004D879D push esi
    CallAt(c, R32(0x92252Cu), 0x004D87A4);  // 004D879E call [0x0092252C]
    c.eax = R32(0x921D6Cu);  // 004D87A4 mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x920u)));  // 004D87A9 mov cl, byte ptr [eax+0x920]
    c.esp = c.esp + 0x20u;  // 004D87AF add esp, 0x20
    if ((c.ecx & 0xFF) != 0) {  // 004D87B4 jz 0x004D87C0
        CallAt(c, 0x004B8990, 0x004D87BB);  // 004D87B6 call 0x004B8990
        c.eax = R32(0x921D6Cu);  // 004D87BB mov eax, [0x00921D6C]
    }
    c.esi = R32(c.eax + 0x7F8u);  // 004D87C0 mov esi, [eax+0x7F8]
    Push(c, 0x10u);  // 004D87C6 push 0x10
    c.edi = c.eax + 0x6ECu;  // 004D87C8 lea edi, [eax+0x6EC]
    CallAt(c, R32(0x922928u), 0x004D87D4);  // 004D87CE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D87D4 add esp, 0x04
    if (c.eax != 0) {  // 004D87D9 jz 0x004D87F2
        W32(c.eax, 0x7F4A28u);  // 004D87DB mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4BEA00u);  // 004D87E1 mov dword ptr [eax+0x04], 0x4BEA00
        W32(c.eax + 0x8u, c.esi);  // 004D87E8 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 004D87EB mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 004D87ED mov [eax+0x0C], edx
        goto loc_004D87F4;  // 004D87F0 jmp 0x004D87F4
    }
    c.eax = 0u;  // 004D87F2 xor eax, eax
loc_004D87F4:
    Push(c, 0x0u);  // 004D87F4 push 0x00
    Push(c, c.eax);  // 004D87F6 push eax
    Push(c, c.esi);  // 004D87F7 push esi
    Push(c, 0x0u);  // 004D87F8 push 0x00
    Push(c, 0x0u);  // 004D87FA push 0x00
    Push(c, 0x0u);  // 004D87FC push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D8804);  // 004D87FE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D8804 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D8807 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D880C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D8815);  // 004D8810 call 0x0011EB50
    c.ebx = 0x9u;  // 004D8815 mov ebx, 0x09
    Push(c, 0x7FF30Cu);  // 004D881A push 0x7FF30C
    c.ecx = c.esp + 0x20u;  // 004D881F lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebx);  // 004D8823 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x004D882C);  // 004D8827 call 0x0011EB50
    Push(c, 0x0u);  // 004D882C push 0x00
    Push(c, 0x0u);  // 004D882E push 0x00
    c.eax = c.esp + 0x20u;  // 004D8830 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004D8834 push eax
    c.ecx = c.esp + 0x28u;  // 004D8835 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004D8839 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 004D883A mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x9221D0u), 0x004D8845);  // 004D883F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D8845 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 004D8848 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 004D884C mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004D8850 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004D8859);  // 004D8854 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D8859 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D885D mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D8866);  // 004D8861 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D8866 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D886C mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8872 add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004D887A jnbe 0x004D8887
        Push(c, 0x4u);  // 004D887C push 0x04
        Push(c, 0x1u);  // 004D887E push 0x01
        c.ecx = c.esi;  // 004D8880 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8887);  // 004D8882 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D8887 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D8889 mov esi, [esi]
    Push(c, c.esi);  // 004D888B push esi
    CallAt(c, 0x0011DB20, 0x004D8891);  // 004D888C call 0x0011DB20
    c.esi = c.eax;  // 004D8891 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D8893 add esp, 0x04
    if (c.esi == 0) {  // 004D8898 jnz 0x004D889F
        c.esi = 0x922E94u;  // 004D889A mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D889F push 0xFD2768EA
    c.ecx = c.esi;  // 004D88A4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D88AB);  // 004D88A6 call 0x0011DB70
    if (c.eax == 0) {  // 004D88AD jnz 0x004D88BC
        Push(c, c.ebp);  // 004D88AF push ebp
        Push(c, 0xFD2768EAu);  // 004D88B0 push 0xFD2768EA
        c.ecx = c.esi;  // 004D88B5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D88BC);  // 004D88B7 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 004D88BC mov edx, [esp+0x10]
    W32(c.eax, c.edx);  // 004D88C0 mov [eax], edx
    c.esi = R32(0x921D6Cu);  // 004D88C2 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D88C8 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D88CE add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004D88D6 jnbe 0x004D88E3
        Push(c, 0x4u);  // 004D88D8 push 0x04
        Push(c, 0x1u);  // 004D88DA push 0x01
        c.ecx = c.esi;  // 004D88DC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D88E3);  // 004D88DE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D88E3 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D88E5 mov esi, [esi]
    c.eax = c.esp + 0x10u;  // 004D88E7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004D88EB push eax
    Push(c, c.esi);  // 004D88EC push esi
    CallAt(c, R32(0x92287Cu), 0x004D88F3);  // 004D88ED call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004D88F3 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D88F9 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D88FF add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D8905 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004D890A jnbe 0x004D8917
        Push(c, 0x4u);  // 004D890C push 0x04
        Push(c, 0x1u);  // 004D890E push 0x01
        c.ecx = c.esi;  // 004D8910 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8917);  // 004D8912 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D8917 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D8919 mov esi, [esi]
    Push(c, 0x10u);  // 004D891B push 0x10
    CallAt(c, R32(0x922928u), 0x004D8923);  // 004D891D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D8923 add esp, 0x04
    ua = c.eax;
    c.edi = 0x4D61B0u;  // 004D8928 mov edi, 0x4D61B0
    if (ua != 0) {  // 004D892D jz 0x004D8944
        W32(c.eax, 0x7F8F1Cu);  // 004D892F mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.edi);  // 004D8935 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D8938 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 004D893B mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D893F mov [eax+0x0C], ecx
        goto loc_004D8946;  // 004D8942 jmp 0x004D8946
    }
    c.eax = 0u;  // 004D8944 xor eax, eax
loc_004D8946:
    Push(c, 0x0u);  // 004D8946 push 0x00
    Push(c, c.eax);  // 004D8948 push eax
    Push(c, c.esi);  // 004D8949 push esi
    Push(c, 0x0u);  // 004D894A push 0x00
    Push(c, 0x0u);  // 004D894C push 0x00
    Push(c, 0x0u);  // 004D894E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D8956);  // 004D8950 call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004D8956 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D895C mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8962 add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D8968 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 004D896D jnbe 0x004D897A
        Push(c, 0x4u);  // 004D896F push 0x04
        Push(c, 0x1u);  // 004D8971 push 0x01
        c.ecx = c.esi;  // 004D8973 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D897A);  // 004D8975 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D897A mov esi, [esi]
    c.esi = R32(c.esi);  // 004D897C mov esi, [esi]
    Push(c, 0xCu);  // 004D897E push 0x0C
    CallAt(c, R32(0x922928u), 0x004D8986);  // 004D8980 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D8986 add esp, 0x04
    if (c.eax != 0) {  // 004D898B jz 0x004D899F
        W32(c.eax, 0x7F5BA0u);  // 004D898D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D8993 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.esi);  // 004D899A mov [eax+0x08], esi
        goto loc_004D89A1;  // 004D899D jmp 0x004D89A1
    }
    c.eax = 0u;  // 004D899F xor eax, eax
loc_004D89A1:
    Push(c, 0x0u);  // 004D89A1 push 0x00
    Push(c, c.eax);  // 004D89A3 push eax
    Push(c, c.esi);  // 004D89A4 push esi
    Push(c, 0x0u);  // 004D89A5 push 0x00
    Push(c, 0x0u);  // 004D89A7 push 0x00
    Push(c, 0x0u);  // 004D89A9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D89B1);  // 004D89AB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D89B1 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D89B4 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D89B9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D89C2);  // 004D89BD call 0x0011EB50
    c.ebx = 0xBu;  // 004D89C2 mov ebx, 0x0B
    Push(c, 0x7FF2FCu);  // 004D89C7 push 0x7FF2FC
    c.ecx = c.esp + 0x20u;  // 004D89CC lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebx);  // 004D89D0 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x004D89D9);  // 004D89D4 call 0x0011EB50
    Push(c, 0x0u);  // 004D89D9 push 0x00
    Push(c, 0x0u);  // 004D89DB push 0x00
    c.edx = c.esp + 0x20u;  // 004D89DD lea edx, [esp+0x20]
    Push(c, c.edx);  // 004D89E1 push edx
    c.eax = c.esp + 0x28u;  // 004D89E2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004D89E6 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xCu));  // 004D89E7 mov byte ptr [esp+0x5C], 0x0C
    CallAt(c, R32(0x9221D0u), 0x004D89F2);  // 004D89EC call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D89F2 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 004D89F5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 004D89F9 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004D89FD mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004D8A06);  // 004D8A01 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D8A06 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D8A0A mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D8A13);  // 004D8A0E call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D8A13 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8A19 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8A1F add esi, 0x90C
    if (c.eax <= 0x1u) {  // 004D8A28 jnbe 0x004D8A35
        Push(c, 0x5u);  // 004D8A2A push 0x05
        Push(c, 0x2u);  // 004D8A2C push 0x02
        c.ecx = c.esi;  // 004D8A2E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8A35);  // 004D8A30 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D8A35 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 004D8A37 add esi, 0x04
    c.esi = R32(c.esi);  // 004D8A3A mov esi, [esi]
    Push(c, c.esi);  // 004D8A3C push esi
    CallAt(c, 0x0011DB20, 0x004D8A42);  // 004D8A3D call 0x0011DB20
    c.esi = c.eax;  // 004D8A42 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D8A44 add esp, 0x04
    if (c.esi == 0) {  // 004D8A49 jnz 0x004D8A50
        c.esi = 0x922E94u;  // 004D8A4B mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D8A50 push 0xFD2768EA
    c.ecx = c.esi;  // 004D8A55 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D8A5C);  // 004D8A57 call 0x0011DB70
    if (c.eax == 0) {  // 004D8A5E jnz 0x004D8A6D
        Push(c, c.ebp);  // 004D8A60 push ebp
        Push(c, 0xFD2768EAu);  // 004D8A61 push 0xFD2768EA
        c.ecx = c.esi;  // 004D8A66 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D8A6D);  // 004D8A68 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 004D8A6D mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 004D8A71 mov [eax], ecx
    c.esi = R32(0x921D6Cu);  // 004D8A73 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8A79 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8A7F add esi, 0x90C
    c.ebx = 0x1u;  // 004D8A85 mov ebx, 0x01
    if (c.eax <= c.ebx) {  // 004D8A8C jnbe 0x004D8A99
        Push(c, 0x5u);  // 004D8A8E push 0x05
        Push(c, 0x2u);  // 004D8A90 push 0x02
        c.ecx = c.esi;  // 004D8A92 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8A99);  // 004D8A94 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8A99 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D8A9B add eax, 0x04
    c.eax = R32(c.eax);  // 004D8A9E mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 004D8AA0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004D8AA4 push edx
    Push(c, c.eax);  // 004D8AA5 push eax
    CallAt(c, R32(0x92287Cu), 0x004D8AAC);  // 004D8AA6 call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004D8AAC mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8AB2 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8AB8 add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D8ABE add esp, 0x08
    if (c.eax <= c.ebx) {  // 004D8AC3 jnbe 0x004D8AD0
        Push(c, 0x5u);  // 004D8AC5 push 0x05
        Push(c, 0x2u);  // 004D8AC7 push 0x02
        c.ecx = c.esi;  // 004D8AC9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8AD0);  // 004D8ACB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8AD0 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004D8AD2 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004D8AD5 add eax, 0x04
    Push(c, 0x10u);  // 004D8AD8 push 0x10
    CallAt(c, R32(0x922928u), 0x004D8AE0);  // 004D8ADA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D8AE0 add esp, 0x04
    if (c.eax != 0) {  // 004D8AE5 jz 0x004D8AFC
        W32(c.eax, 0x7F8F1Cu);  // 004D8AE7 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.edi);  // 004D8AED mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D8AF0 mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 004D8AF3 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D8AF7 mov [eax+0x0C], ecx
        goto loc_004D8AFE;  // 004D8AFA jmp 0x004D8AFE
    }
    c.eax = 0u;  // 004D8AFC xor eax, eax
loc_004D8AFE:
    Push(c, 0x0u);  // 004D8AFE push 0x00
    Push(c, c.eax);  // 004D8B00 push eax
    Push(c, c.esi);  // 004D8B01 push esi
    Push(c, 0x0u);  // 004D8B02 push 0x00
    Push(c, 0x0u);  // 004D8B04 push 0x00
    Push(c, 0x0u);  // 004D8B06 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D8B0E);  // 004D8B08 call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004D8B0E mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8B14 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8B1A add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D8B20 add esp, 0x18
    if (c.eax <= c.ebx) {  // 004D8B25 jnbe 0x004D8B32
        Push(c, 0x5u);  // 004D8B27 push 0x05
        Push(c, 0x2u);  // 004D8B29 push 0x02
        c.ecx = c.esi;  // 004D8B2B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8B32);  // 004D8B2D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8B32 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004D8B34 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004D8B37 add eax, 0x04
    Push(c, 0xCu);  // 004D8B3A push 0x0C
    CallAt(c, R32(0x922928u), 0x004D8B42);  // 004D8B3C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D8B42 add esp, 0x04
    if (c.eax != 0) {  // 004D8B47 jz 0x004D8B5B
        W32(c.eax, 0x7F5BA0u);  // 004D8B49 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D8B4F mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.esi);  // 004D8B56 mov [eax+0x08], esi
        goto loc_004D8B5D;  // 004D8B59 jmp 0x004D8B5D
    }
    c.eax = 0u;  // 004D8B5B xor eax, eax
loc_004D8B5D:
    Push(c, 0x0u);  // 004D8B5D push 0x00
    Push(c, c.eax);  // 004D8B5F push eax
    Push(c, c.esi);  // 004D8B60 push esi
    Push(c, 0x0u);  // 004D8B61 push 0x00
    Push(c, 0x0u);  // 004D8B63 push 0x00
    Push(c, 0x0u);  // 004D8B65 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D8B6D);  // 004D8B67 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D8B6D add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D8B70 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004D8B75 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D8B7E);  // 004D8B79 call 0x0011EB50
    c.ebx = 0xDu;  // 004D8B7E mov ebx, 0x0D
    Push(c, 0x7FF2ECu);  // 004D8B83 push 0x7FF2EC
    c.ecx = c.esp + 0x20u;  // 004D8B88 lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebx);  // 004D8B8C mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x004D8B95);  // 004D8B90 call 0x0011EB50
    Push(c, 0x0u);  // 004D8B95 push 0x00
    Push(c, 0x0u);  // 004D8B97 push 0x00
    c.edx = c.esp + 0x20u;  // 004D8B99 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004D8B9D push edx
    c.eax = c.esp + 0x28u;  // 004D8B9E lea eax, [esp+0x28]
    Push(c, c.eax);  // 004D8BA2 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xEu));  // 004D8BA3 mov byte ptr [esp+0x5C], 0x0E
    CallAt(c, R32(0x9221D0u), 0x004D8BAE);  // 004D8BA8 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D8BAE add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 004D8BB1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 004D8BB5 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004D8BB9 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004D8BC2);  // 004D8BBD call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D8BC2 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebp);  // 004D8BC6 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x004D8BCF);  // 004D8BCA call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D8BCF mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8BD5 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8BDB add esi, 0x90C
    if (c.eax <= 0x2u) {  // 004D8BE4 jnbe 0x004D8BF1
        Push(c, 0x6u);  // 004D8BE6 push 0x06
        Push(c, 0x3u);  // 004D8BE8 push 0x03
        c.ecx = c.esi;  // 004D8BEA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8BF1);  // 004D8BEC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D8BF1 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 004D8BF3 add esi, 0x08
    c.esi = R32(c.esi);  // 004D8BF6 mov esi, [esi]
    Push(c, c.esi);  // 004D8BF8 push esi
    CallAt(c, 0x0011DB20, 0x004D8BFE);  // 004D8BF9 call 0x0011DB20
    c.esi = c.eax;  // 004D8BFE mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D8C00 add esp, 0x04
    if (c.esi == 0) {  // 004D8C05 jnz 0x004D8C0C
        c.esi = 0x922E94u;  // 004D8C07 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D8C0C push 0xFD2768EA
    c.ecx = c.esi;  // 004D8C11 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D8C18);  // 004D8C13 call 0x0011DB70
    if (c.eax == 0) {  // 004D8C1A jnz 0x004D8C29
        Push(c, c.ebp);  // 004D8C1C push ebp
        Push(c, 0xFD2768EAu);  // 004D8C1D push 0xFD2768EA
        c.ecx = c.esi;  // 004D8C22 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D8C29);  // 004D8C24 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 004D8C29 mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 004D8C2D mov [eax], ecx
    c.esi = R32(0x921D6Cu);  // 004D8C2F mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8C35 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8C3B add esi, 0x90C
    c.ebx = 0x2u;  // 004D8C41 mov ebx, 0x02
    if (c.eax <= c.ebx) {  // 004D8C48 jnbe 0x004D8C55
        Push(c, 0x6u);  // 004D8C4A push 0x06
        Push(c, 0x3u);  // 004D8C4C push 0x03
        c.ecx = c.esi;  // 004D8C4E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8C55);  // 004D8C50 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8C55 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D8C57 add eax, 0x08
    c.eax = R32(c.eax);  // 004D8C5A mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 004D8C5C lea edx, [esp+0x10]
    Push(c, c.edx);  // 004D8C60 push edx
    Push(c, c.eax);  // 004D8C61 push eax
    CallAt(c, R32(0x92287Cu), 0x004D8C68);  // 004D8C62 call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004D8C68 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8C6E mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8C74 add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D8C7A add esp, 0x08
    if (c.eax <= c.ebx) {  // 004D8C7F jnbe 0x004D8C8C
        Push(c, 0x6u);  // 004D8C81 push 0x06
        Push(c, 0x3u);  // 004D8C83 push 0x03
        c.ecx = c.esi;  // 004D8C85 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8C8C);  // 004D8C87 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8C8C mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004D8C8E mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004D8C91 add eax, 0x08
    Push(c, 0x10u);  // 004D8C94 push 0x10
    CallAt(c, R32(0x922928u), 0x004D8C9C);  // 004D8C96 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D8C9C add esp, 0x04
    if (c.eax != 0) {  // 004D8CA1 jz 0x004D8CB8
        W32(c.eax, 0x7F8F1Cu);  // 004D8CA3 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.edi);  // 004D8CA9 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004D8CAC mov [eax+0x08], esi
        c.ecx = R32(c.esp + 0x10u);  // 004D8CAF mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D8CB3 mov [eax+0x0C], ecx
        goto loc_004D8CBA;  // 004D8CB6 jmp 0x004D8CBA
    }
    c.eax = 0u;  // 004D8CB8 xor eax, eax
loc_004D8CBA:
    Push(c, 0x0u);  // 004D8CBA push 0x00
    Push(c, c.eax);  // 004D8CBC push eax
    Push(c, c.esi);  // 004D8CBD push esi
    Push(c, 0x0u);  // 004D8CBE push 0x00
    Push(c, 0x0u);  // 004D8CC0 push 0x00
    Push(c, 0x0u);  // 004D8CC2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D8CCA);  // 004D8CC4 call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004D8CCA mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8CD0 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8CD6 add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004D8CDC add esp, 0x18
    if (c.eax <= c.ebx) {  // 004D8CE1 jnbe 0x004D8CEE
        Push(c, 0x6u);  // 004D8CE3 push 0x06
        Push(c, 0x3u);  // 004D8CE5 push 0x03
        c.ecx = c.esi;  // 004D8CE7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8CEE);  // 004D8CE9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8CEE mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004D8CF0 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004D8CF3 add eax, 0x08
    Push(c, 0xCu);  // 004D8CF6 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D8CFE);  // 004D8CF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D8CFE add esp, 0x04
    if (c.eax != 0) {  // 004D8D03 jz 0x004D8D17
        W32(c.eax, 0x7F5BA0u);  // 004D8D05 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D8D0B mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.esi);  // 004D8D12 mov [eax+0x08], esi
        goto loc_004D8D19;  // 004D8D15 jmp 0x004D8D19
    }
    c.eax = 0u;  // 004D8D17 xor eax, eax
loc_004D8D19:
    Push(c, 0x0u);  // 004D8D19 push 0x00
    Push(c, c.eax);  // 004D8D1B push eax
    Push(c, c.esi);  // 004D8D1C push esi
    Push(c, 0x0u);  // 004D8D1D push 0x00
    Push(c, 0x0u);  // 004D8D1F push 0x00
    Push(c, 0x0u);  // 004D8D21 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D8D29);  // 004D8D23 call [0x0092216C]
    CallAt(c, 0x004C27E0, 0x004D8D2E);  // 004D8D29 call 0x004C27E0
    CallAt(c, 0x004BD670, 0x004D8D33);  // 004D8D2E call 0x004BD670
    c.edx = R32(0x921D6Cu);  // 004D8D33 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8B8u);  // 004D8D39 mov eax, [edx+0x8B8]
    Push(c, 0x0u);  // 004D8D3F push 0x00
    Push(c, c.eax);  // 004D8D41 push eax
    CallAt(c, R32(0x9224A4u), 0x004D8D48);  // 004D8D42 call [0x009224A4]
    c.eax = R32(0x921D6Cu);  // 004D8D48 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x20u;  // 004D8D4D add esp, 0x20
    if (c.eax != 0) {  // 004D8D52 jz 0x004D8D59
        c.eax = c.eax + 0x4u;  // 004D8D54 add eax, 0x04
        goto loc_004D8D5B;  // 004D8D57 jmp 0x004D8D5B
    }
    c.eax = 0u;  // 004D8D59 xor eax, eax
loc_004D8D5B:
    c.esi = R32(c.eax);  // 004D8D5B mov esi, [eax]
    Push(c, 0xCu);  // 004D8D5D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D8D65);  // 004D8D5F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D8D65 add esp, 0x04
    if (c.eax != 0) {  // 004D8D6A jz 0x004D8D7E
        W32(c.eax, 0x7F5BA0u);  // 004D8D6C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C1970u);  // 004D8D72 mov dword ptr [eax+0x04], 0x4C1970
        W32(c.eax + 0x8u, c.esi);  // 004D8D79 mov [eax+0x08], esi
        goto loc_004D8D80;  // 004D8D7C jmp 0x004D8D80
    }
    c.eax = 0u;  // 004D8D7E xor eax, eax
loc_004D8D80:
    Push(c, 0x0u);  // 004D8D80 push 0x00
    Push(c, c.eax);  // 004D8D82 push eax
    Push(c, c.esi);  // 004D8D83 push esi
    Push(c, 0x0u);  // 004D8D84 push 0x00
    Push(c, 0x0u);  // 004D8D86 push 0x00
    Push(c, 0x0u);  // 004D8D88 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D8D90);  // 004D8D8A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D8D90 add esp, 0x18
    CallAt(c, 0x004BC0C0, 0x004D8D98);  // 004D8D93 call 0x004BC0C0
    c.eax = R32(0x921D6Cu);  // 004D8D98 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D8D9F jz 0x004D8DA6
        c.eax = c.eax + 0x4u;  // 004D8DA1 add eax, 0x04
        goto loc_004D8DA8;  // 004D8DA4 jmp 0x004D8DA8
    }
    c.eax = 0u;  // 004D8DA6 xor eax, eax
loc_004D8DA8:
    c.eax = R32(c.eax);  // 004D8DA8 mov eax, [eax]
    Push(c, 0xB2CD278Eu);  // 004D8DAA push 0xB2CD278E
    Push(c, c.eax);  // 004D8DAF push eax
    CallAt(c, R32(0x9221A4u), 0x004D8DB6);  // 004D8DB0 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004D8DB6 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D8DBB add esp, 0x08
    if (c.eax != 0) {  // 004D8DC0 jz 0x004D8DC7
        c.eax = c.eax + 0x4u;  // 004D8DC2 add eax, 0x04
        goto loc_004D8DC9;  // 004D8DC5 jmp 0x004D8DC9
    }
    c.eax = 0u;  // 004D8DC7 xor eax, eax
loc_004D8DC9:
    c.eax = R32(c.eax);  // 004D8DC9 mov eax, [eax]
    Push(c, 0x4BEAC305u);  // 004D8DCB push 0x4BEAC305
    Push(c, c.eax);  // 004D8DD0 push eax
    CallAt(c, R32(0x9221A4u), 0x004D8DD7);  // 004D8DD1 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004D8DD7 mov eax, [0x00921D6C]
    W8(c.eax + 0x94Cu, uint8_t(0x1u));  // 004D8DDC mov byte ptr [eax+0x94C], 0x01
    c.eax = R32(0x921D6Cu);  // 004D8DE3 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D8DE8 add esp, 0x08
    if (c.eax != 0) {  // 004D8DED jz 0x004D8DF4
        c.eax = c.eax + 0x4u;  // 004D8DEF add eax, 0x04
        goto loc_004D8DF6;  // 004D8DF2 jmp 0x004D8DF6
    }
    c.eax = 0u;  // 004D8DF4 xor eax, eax
loc_004D8DF6:
    c.eax = R32(c.eax);  // 004D8DF6 mov eax, [eax]
    Push(c, 0x4BEAE305u);  // 004D8DF8 push 0x4BEAE305
    Push(c, c.eax);  // 004D8DFD push eax
    CallAt(c, R32(0x9221A4u), 0x004D8E04);  // 004D8DFE call [0x009221A4]
    c.ecx = R32(0x921D6Cu);  // 004D8E04 mov ecx, [0x00921D6C]
    W8(c.ecx + 0x849u, uint8_t(0x1u));  // 004D8E0A mov byte ptr [ecx+0x849], 0x01
    c.eax = R32(0x921D6Cu);  // 004D8E11 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D8E16 add esp, 0x08
    if (c.eax != 0) {  // 004D8E1B jz 0x004D8E22
        c.eax = c.eax + 0x4u;  // 004D8E1D add eax, 0x04
        goto loc_004D8E24;  // 004D8E20 jmp 0x004D8E24
    }
    c.eax = 0u;  // 004D8E22 xor eax, eax
loc_004D8E24:
    c.eax = R32(c.eax);  // 004D8E24 mov eax, [eax]
    Push(c, 0xC6B57A8Cu);  // 004D8E26 push 0xC6B57A8C
    Push(c, c.eax);  // 004D8E2B push eax
    CallAt(c, R32(0x9221A4u), 0x004D8E32);  // 004D8E2C call [0x009221A4]
    c.edx = R32(0x921D6Cu);  // 004D8E32 mov edx, [0x00921D6C]
    W8(c.edx + 0x84Au, uint8_t(0x1u));  // 004D8E38 mov byte ptr [edx+0x84A], 0x01
    c.eax = R32(0x921D6Cu);  // 004D8E3F mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D8E44 add esp, 0x08
    if (c.eax != 0) {  // 004D8E49 jz 0x004D8E50
        c.eax = c.eax + 0x4u;  // 004D8E4B add eax, 0x04
        goto loc_004D8E52;  // 004D8E4E jmp 0x004D8E52
    }
    c.eax = 0u;  // 004D8E50 xor eax, eax
loc_004D8E52:
    c.esi = R32(c.eax);  // 004D8E52 mov esi, [eax]
    Push(c, 0xCu);  // 004D8E54 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D8E5C);  // 004D8E56 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D8E5C add esp, 0x04
    if (c.eax != 0) {  // 004D8E61 jz 0x004D8E75
        W32(c.eax, 0x7F5BA0u);  // 004D8E63 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C8B40u);  // 004D8E69 mov dword ptr [eax+0x04], 0x4C8B40
        W32(c.eax + 0x8u, c.esi);  // 004D8E70 mov [eax+0x08], esi
        goto loc_004D8E77;  // 004D8E73 jmp 0x004D8E77
    }
    c.eax = 0u;  // 004D8E75 xor eax, eax
loc_004D8E77:
    Push(c, 0x0u);  // 004D8E77 push 0x00
    Push(c, c.eax);  // 004D8E79 push eax
    Push(c, c.esi);  // 004D8E7A push esi
    Push(c, 0x0u);  // 004D8E7B push 0x00
    Push(c, 0x0u);  // 004D8E7D push 0x00
    Push(c, 0x0u);  // 004D8E7F push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D8E87);  // 004D8E81 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004D8E87 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D8E8C add esp, 0x18
    if (c.eax != 0) {  // 004D8E91 jz 0x004D8E98
        c.ecx = c.eax + 0x4u;  // 004D8E93 lea ecx, [eax+0x04]
        goto loc_004D8E9A;  // 004D8E96 jmp 0x004D8E9A
    }
    c.ecx = 0u;  // 004D8E98 xor ecx, ecx
loc_004D8E9A:
    c.eax = 0xD06E3679u;  // 004D8E9A mov eax, 0xD06E3679
    Push(c, c.eax);  // 004D8E9F push eax
    Push(c, c.ecx);  // 004D8EA0 push ecx
    c.ecx = R32(c.ecx);  // 004D8EA1 mov ecx, [ecx]
    c.eax = c.esp;  // 004D8EA3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D8EA5 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004D8EA9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D8EB0);  // 004D8EAB call 0x0011E570
    Push(c, 0x3F800000u);  // 004D8EB0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004D8EBA);  // 004D8EB5 call 0x0011E4F0
    c.esi = R32(0x921D6Cu);  // 004D8EBA mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8EC0 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8EC6 add esi, 0x90C
    c.esp = c.esp + 0xCu;  // 004D8ECC add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 004D8ED1 jnbe 0x004D8EDE
        Push(c, 0x4u);  // 004D8ED3 push 0x04
        Push(c, 0x1u);  // 004D8ED5 push 0x01
        c.ecx = c.esi;  // 004D8ED7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8EDE);  // 004D8ED9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D8EDE mov esi, [esi]
    c.edx = R32(c.esi);  // 004D8EE0 mov edx, [esi]
    Push(c, c.edx);  // 004D8EE2 push edx
    CallAt(c, R32(0x922880u), 0x004D8EE9);  // 004D8EE3 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D8EE9 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8EEF mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8EF5 add esi, 0x90C
    c.esp = c.esp + 0x4u;  // 004D8EFB add esp, 0x04
    if (c.eax <= 0x1u) {  // 004D8F01 jnbe 0x004D8F0D
        Push(c, 0x5u);  // 004D8F03 push 0x05
        Push(c, c.ebx);  // 004D8F05 push ebx
        c.ecx = c.esi;  // 004D8F06 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8F0D);  // 004D8F08 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8F0D mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D8F0F add eax, 0x04
    c.eax = R32(c.eax);  // 004D8F12 mov eax, [eax]
    Push(c, c.eax);  // 004D8F14 push eax
    CallAt(c, R32(0x922880u), 0x004D8F1B);  // 004D8F15 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D8F1B mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D8F21 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8F27 add esi, 0x90C
    c.esp = c.esp + 0x4u;  // 004D8F2D add esp, 0x04
    if (c.eax <= c.ebx) {  // 004D8F32 jnbe 0x004D8F3F
        Push(c, 0x6u);  // 004D8F34 push 0x06
        Push(c, 0x3u);  // 004D8F36 push 0x03
        c.ecx = c.esi;  // 004D8F38 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8F3F);  // 004D8F3A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8F3F mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 004D8F41 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004D8F44 add eax, 0x08
    Push(c, c.ecx);  // 004D8F47 push ecx
    CallAt(c, R32(0x922880u), 0x004D8F4E);  // 004D8F48 call [0x00922880]
    c.ecx = R32(c.esp + 0x48u);  // 004D8F4E mov ecx, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 004D8F52 add esp, 0x04
    c.edi = Pop(c);  // 004D8F55 pop edi
    c.esi = Pop(c);  // 004D8F56 pop esi
    c.ebp = Pop(c);  // 004D8F57 pop ebp
    W32(c.fs_base, c.ecx);  // 004D8F58 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D8F5F pop ebx
    c.esp = c.esp + 0x40u;  // 004D8F60 add esp, 0x40
    return Ret(c);  // 004D8F63 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004CEFF0) { decomp::BroLvl_tunisia_TurretThink(ctx); }
DECOMP_FUNC(004D1330) { decomp::BroLvl_tunisia_EndOn_WaitTill_event4_justincase1(ctx); }
DECOMP_FUNC(004D8460) { decomp::BroLvl_tunisia_SkipToDropoff4(ctx); }
