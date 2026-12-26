// script / LIBEATOR mission section, agent 1 round 66: libeator functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// BroLvl_liberator_SetBombPitch_LIBEATOR (0056E770): the bombpitch field read and a key table field set; calls ScrField_bombpitch_IsDefined_LIBEATOR, ScrField_bombpitch_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922188, 0x922BA0 (the same code as BroLvl_liberator_SetBombPitch, 0x0056DD30, of LIBEATOR)
void BroLvl_liberator_SetBombPitch_LIBEATOR(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 0056E770 sub esp, 0x1C
    Push(c, c.esi);  // 0056E773 push esi
    Push(c, c.edi);  // 0056E774 push edi
    c.edi = R32(c.esp + 0x28u);  // 0056E775 mov edi, [esp+0x28]
    Push(c, 0xE6F61FF2u);  // 0056E779 push 0xE6F61FF2
    Push(c, c.edi);  // 0056E77E push edi
    CallAt(c, R32(0x922188u), 0x0056E785);  // 0056E77F call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0056E785 add esp, 0x04
    c.eax = c.esp;  // 0056E788 mov eax, esp
    c.esi = c.esp + 0x2Cu;  // 0056E78A lea esi, [esp+0x2C]
    W32(c.eax, c.edi);  // 0056E78E mov [eax], edi
    CallAt(c, 0x0056AC70, 0x0056E795);  // 0056E790 call 0x0056AC70
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056E795 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056E797 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0056E79C jnz 0x0056E7D7
        c.eax = c.esp + 0x18u;  // 0056E79E lea eax, [esp+0x18]
        Push(c, c.edi);  // 0056E7A2 push edi
        Push(c, c.eax);  // 0056E7A3 push eax
        CallAt(c, R32(0x922BA0u), 0x0056E7AA);  // 0056E7A4 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0056E7AA mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0056E7AC mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0056E7AF mov eax, [eax+0x08]
        c.esp = c.esp + 0x4u;  // 0056E7B2 add esp, 0x04
        W32(c.esp + 0x18u, c.eax);  // 0056E7B5 mov [esp+0x18], eax
        c.eax = c.esp;  // 0056E7B9 mov eax, esp
        W32(c.esp + 0x10u, c.ecx);  // 0056E7BB mov [esp+0x10], ecx
        W32(c.esp + 0x14u, c.edx);  // 0056E7BF mov [esp+0x14], edx
        W32(c.eax, c.edi);  // 0056E7C3 mov [eax], edi
        CallAt(c, 0x0056AC20, 0x0056E7CA);  // 0056E7C5 call 0x0056AC20
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 0056E7CA movss xmm0, dword ptr [esp+0x10]
        c.esp = c.esp + 0x4u;  // 0056E7D0 add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 0056E7D3 movss [eax], xmm0
    }
    Push(c, c.edi);  // 0056E7D7 push edi
    CallAt(c, 0x0011DB20, 0x0056E7DD);  // 0056E7D8 call 0x0011DB20
    c.esi = c.eax;  // 0056E7DD mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056E7DF add esp, 0x04
    if (c.esi == 0) {  // 0056E7E4 jnz 0x0056E7EB
        c.esi = 0x922E94u;  // 0056E7E6 mov esi, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 0056E7EB push 0x83353D6B
    c.ecx = c.esi;  // 0056E7F0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056E7F7);  // 0056E7F2 call 0x0011DB70
    if (c.eax == 0) {  // 0056E7F9 jnz 0x0056E81A
        LoadSS(c, 0, R32(0x922EACu));  // 0056E7FB movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056E803 movss [esp+0x28], xmm0
        c.ecx = R32(c.esp + 0x28u);  // 0056E809 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 0056E80D push ecx
        Push(c, 0x83353D6Bu);  // 0056E80E push 0x83353D6B
        c.ecx = c.esi;  // 0056E813 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056E81A);  // 0056E815 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0056E81A mov edx, [eax]
    LoadSS(c, 0, R32(0x83EE48u));  // 0056E81C movss xmm0, dword ptr [0x0083EE48]
    W32(c.esp + 0x28u, c.edx);  // 0056E824 mov [esp+0x28], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 0056E82D jbe 0x0056E836
        c.eax = 0x1u;  // 0056E82F mov eax, 0x01
        goto loc_0056E838;  // 0056E834 jmp 0x0056E838
    }
    c.eax = 0u;  // 0056E836 xor eax, eax
loc_0056E838:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0056E838 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0056E843 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056E8EA;  // 0056E847 jnp 0x0056E8EA
    Push(c, c.ecx);  // 0056E84D push ecx
    c.eax = c.esp;  // 0056E84E mov eax, esp
    W32(c.eax, c.edi);  // 0056E850 mov [eax], edi
    CallAt(c, 0x0056AC20, 0x0056E857);  // 0056E852 call 0x0056AC20
    LoadSS(c, 0, R32(c.eax));  // 0056E857 movss xmm0, dword ptr [eax]
    c.eax = R32(c.esp + 0x30u);  // 0056E85B mov eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.eax);  // 0056E85F mov [esp+0x2C], eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0056E863 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0056E869 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC84u));  // 0056E86F mulss xmm0, [0x0083EC84]
    c.eax = c.esp;  // 0056E877 mov eax, esp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056E879 movss [esp+0x2C], xmm0
    W32(c.eax, c.edi);  // 0056E87F mov [eax], edi
    CallAt(c, 0x0056AC20, 0x0056E886);  // 0056E881 call 0x0056AC20
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0056E886 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 0056E88C subss xmm0, [esp+0x2C]
    W32(c.eax, c.xmm[0].u[0]);  // 0056E892 movss [eax], xmm0
    c.eax = c.esp;  // 0056E896 mov eax, esp
    W32(c.eax, c.edi);  // 0056E898 mov [eax], edi
    CallAt(c, 0x0056AC20, 0x0056E89F);  // 0056E89A call 0x0056AC20
    c.ecx = R32(c.eax);  // 0056E89F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0056E8A1 mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0056E8A5 movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0056E8AB add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EE48u)) {  // 0056E8B5 jbe 0x0056E8BE
        c.eax = 0x1u;  // 0056E8B7 mov eax, 0x01
        goto loc_0056E8C0;  // 0056E8BC jmp 0x0056E8C0
    }
    c.eax = 0u;  // 0056E8BE xor eax, eax
loc_0056E8C0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0056E8C0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0056E8CB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056E8EA;  // 0056E8CF jnp 0x0056E8EA
    Push(c, c.ecx);  // 0056E8D1 push ecx
    c.eax = c.esp;  // 0056E8D2 mov eax, esp
    W32(c.eax, c.edi);  // 0056E8D4 mov [eax], edi
    CallAt(c, 0x0056AC20, 0x0056E8DB);  // 0056E8D6 call 0x0056AC20
    LoadSS(c, 0, R32(0x83EE48u));  // 0056E8DB movss xmm0, dword ptr [0x0083EE48]
    c.esp = c.esp + 0x4u;  // 0056E8E3 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0056E8E6 movss [eax], xmm0
loc_0056E8EA:
    c.edi = Pop(c);  // 0056E8EA pop edi
    c.esi = Pop(c);  // 0056E8EB pop esi
    c.esp = c.esp + 0x1Cu;  // 0056E8EC add esp, 0x1C
    return Ret(c);  // 0056E8EF ret
}

// BroLvl_liberator_Call922568_LIBEATOR (0057F290): 0x922564 on the entity; calls DynArray_Resize; the script interface's 0x922564; no return of its own (runs on or jumps on) (the same code as BroLvl_liberator_Call922568, 0x0057F150, of LIBEATOR)
void BroLvl_liberator_Call922568_LIBEATOR(X86Context& c) {
    Push(c, c.esi);  // 0057F290 push esi
    c.esi = R32(0x921E54u);  // 0057F291 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F297 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F29D add esi, 0xCFC
    if (c.eax <= 0x5u) {  // 0057F2A6 jnbe 0x0057F2B3
        Push(c, 0x9u);  // 0057F2A8 push 0x09
        Push(c, 0x6u);  // 0057F2AA push 0x06
        c.ecx = c.esi;  // 0057F2AC mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F2B3);  // 0057F2AE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F2B3 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 0057F2B5 add eax, 0x14
    c.eax = R32(c.eax);  // 0057F2B8 mov eax, [eax]
    Push(c, c.eax);  // 0057F2BA push eax
    CallAt(c, R32(0x922564u), 0x0057F2C1);  // 0057F2BB call [0x00922564]
    c.esi = R32(0x921E54u);  // 0057F2C1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F2C7 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F2CD add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F2D3 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 0057F2D8 jnbe 0x0057F2E5
        Push(c, 0x4u);  // 0057F2DA push 0x04
        Push(c, 0x1u);  // 0057F2DC push 0x01
        c.ecx = c.esi;  // 0057F2DE mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F2E5);  // 0057F2E0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057F2E5 mov esi, [esi]
    c.ecx = R32(c.esi);  // 0057F2E7 mov ecx, [esi]
    Push(c, c.ecx);  // 0057F2E9 push ecx
    CallAt(c, R32(0x922564u), 0x0057F2F0);  // 0057F2EA call [0x00922564]
    c.esi = R32(0x921E54u);  // 0057F2F0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F2F6 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F2FC add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F302 add esp, 0x04
    if (c.eax <= 0x1u) {  // 0057F308 jnbe 0x0057F315
        Push(c, 0x5u);  // 0057F30A push 0x05
        Push(c, 0x2u);  // 0057F30C push 0x02
        c.ecx = c.esi;  // 0057F30E mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F315);  // 0057F310 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F315 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 0057F317 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0057F31A add eax, 0x04
    Push(c, c.edx);  // 0057F31D push edx
    CallAt(c, R32(0x922564u), 0x0057F324);  // 0057F31E call [0x00922564]
    c.esi = R32(0x921E54u);  // 0057F324 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F32A mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F330 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F336 add esp, 0x04
    if (c.eax <= 0x2u) {  // 0057F33C jnbe 0x0057F349
        Push(c, 0x6u);  // 0057F33E push 0x06
        Push(c, 0x3u);  // 0057F340 push 0x03
        c.ecx = c.esi;  // 0057F342 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F349);  // 0057F344 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F349 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0057F34B add eax, 0x08
    c.eax = R32(c.eax);  // 0057F34E mov eax, [eax]
    Push(c, c.eax);  // 0057F350 push eax
    CallAt(c, R32(0x922564u), 0x0057F357);  // 0057F351 call [0x00922564]
    c.esi = R32(0x921E54u);  // 0057F357 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F35D mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F363 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F369 add esp, 0x04
    if (c.eax <= 0x3u) {  // 0057F36F jnbe 0x0057F37C
        Push(c, 0x7u);  // 0057F371 push 0x07
        Push(c, 0x4u);  // 0057F373 push 0x04
        c.ecx = c.esi;  // 0057F375 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F37C);  // 0057F377 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F37C mov eax, [esi]
    c.ecx = R32(c.eax + 0xCu);  // 0057F37E mov ecx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 0057F381 add eax, 0x0C
    Push(c, c.ecx);  // 0057F384 push ecx
    CallAt(c, R32(0x922564u), 0x0057F38B);  // 0057F385 call [0x00922564]
    c.esi = R32(0x921E54u);  // 0057F38B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F391 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F397 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F39D add esp, 0x04
    if (c.eax <= 0x4u) {  // 0057F3A3 jnbe 0x0057F3B0
        Push(c, 0x8u);  // 0057F3A5 push 0x08
        Push(c, 0x5u);  // 0057F3A7 push 0x05
        c.ecx = c.esi;  // 0057F3A9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F3B0);  // 0057F3AB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F3B0 mov eax, [esi]
    c.edx = R32(c.eax + 0x10u);  // 0057F3B2 mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 0057F3B5 add eax, 0x10
    c.esi = Pop(c);  // 0057F3B8 pop esi
    W32(c.esp + 0x4u, c.edx);  // 0057F3B9 mov [esp+0x04], edx
    return Jump(c, R32(0x922564u));  // 0057F3BD jmp [0x00922564]
}

// LevelScript_libeator_ModuleEntry (005B3DC0): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_libeator_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 005B3DC0 push esi
    c.esi = R32(c.esp + 0xCu);  // 005B3DC1 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x005B3DCB);  // 005B3DC5 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 005B3DCB mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 005B3DCF push 0x9C
    W32(c.eax, 0x922140u);  // 005B3DD4 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 005B3DDA push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 005B3DDF mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x005B3DE8);  // 005B3DE6 call [esi]
    Push(c, c.esi);  // 005B3DE8 push esi
    W32(0x922E70u, 0x58ED20u);  // 005B3DE9 mov dword ptr [0x00922E70], 0x58ED20
    CallAt(c, 0x0011F180, 0x005B3DF8);  // 005B3DF3 call 0x0011F180
    Push(c, c.esi);  // 005B3DF8 push esi
    CallAt(c, 0x00599CE0, 0x005B3DFE);  // 005B3DF9 call 0x00599CE0
    Push(c, 0x1DCCA0u);  // 005B3DFE push 0x1DCCA0
    Push(c, 0x83A884u);  // 005B3E03 push 0x83A884
    W32(c.esi + 0x74u, 0x5678B0u);  // 005B3E08 mov dword ptr [esi+0x74], 0x5678B0
    W32(c.esi + 0x58u, 0x567A70u);  // 005B3E0F mov dword ptr [esi+0x58], 0x567A70
    W32(c.esi + 0x5Cu, 0x567950u);  // 005B3E16 mov dword ptr [esi+0x5C], 0x567950
    W32(c.esi + 0x60u, 0x5679D0u);  // 005B3E1D mov dword ptr [esi+0x60], 0x5679D0
    W32(c.esi + 0x54u, 0x567960u);  // 005B3E24 mov dword ptr [esi+0x54], 0x567960
    W32(c.esi + 0x68u, 0x567AA0u);  // 005B3E2B mov dword ptr [esi+0x68], 0x567AA0
    W32(c.esi + 0x64u, 0x567AB0u);  // 005B3E32 mov dword ptr [esi+0x64], 0x567AB0
    W32(c.esi + 0x6Cu, 0x567AC0u);  // 005B3E39 mov dword ptr [esi+0x6C], 0x567AC0
    W32(c.esi + 0x70u, 0x567940u);  // 005B3E40 mov dword ptr [esi+0x70], 0x567940
    W32(c.esi + 0x88u, 0x567B10u);  // 005B3E47 mov dword ptr [esi+0x88], 0x567B10
    W32(c.esi + 0x8Cu, 0x59D630u);  // 005B3E51 mov dword ptr [esi+0x8C], 0x59D630
    W32(c.esi + 0x84u, 0x1ACC10u);  // 005B3E5B mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x574850u);  // 005B3E65 mov dword ptr [esi+0x80], 0x574850
    CallAt(c, R32(c.esi + 0x94u), 0x005B3E75);  // 005B3E6F call [esi+0x94]
    Push(c, 0x1DD850u);  // 005B3E75 push 0x1DD850
    Push(c, 0x83A870u);  // 005B3E7A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x005B3E85);  // 005B3E7F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 005B3E85 push 0x1DCCD0
    Push(c, 0x83A850u);  // 005B3E8A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x005B3E95);  // 005B3E8F call [esi+0x94]
    Push(c, 0x1DE940u);  // 005B3E95 push 0x1DE940
    Push(c, 0x83A834u);  // 005B3E9A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x005B3EA5);  // 005B3E9F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 005B3EA5 push 0x1D96D0
    Push(c, 0x83A818u);  // 005B3EAA push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x005B3EB5);  // 005B3EAF call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 005B3EB5 push 0x1DCCF0
    Push(c, 0x83A800u);  // 005B3EBA push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x005B3EC5);  // 005B3EBF call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 005B3EC5 add esp, 0x40
    Push(c, 0x1DD870u);  // 005B3EC8 push 0x1DD870
    Push(c, 0x83A7E8u);  // 005B3ECD push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x005B3ED8);  // 005B3ED2 call [esi+0x94]
    Push(c, 0x1DE960u);  // 005B3ED8 push 0x1DE960
    Push(c, 0x83A7D0u);  // 005B3EDD push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x005B3EE8);  // 005B3EE2 call [esi+0x94]
    Push(c, 0x1DD890u);  // 005B3EE8 push 0x1DD890
    Push(c, 0x83A7B8u);  // 005B3EED push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x005B3EF8);  // 005B3EF2 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 005B3EF8 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 005B3EFD push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F08);  // 005B3F02 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 005B3F08 push 0x1D96F0
    Push(c, 0x83A784u);  // 005B3F0D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F18);  // 005B3F12 call [esi+0x94]
    Push(c, 0x1D9710u);  // 005B3F18 push 0x1D9710
    Push(c, 0x83A768u);  // 005B3F1D push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F28);  // 005B3F22 call [esi+0x94]
    Push(c, 0x1D9730u);  // 005B3F28 push 0x1D9730
    Push(c, 0x83A758u);  // 005B3F2D push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F38);  // 005B3F32 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 005B3F38 push 0x1C79E0
    Push(c, 0x83A738u);  // 005B3F3D push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F48);  // 005B3F42 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 005B3F48 add esp, 0x40
    Push(c, 0x1CDB10u);  // 005B3F4B push 0x1CDB10
    Push(c, 0x83A728u);  // 005B3F50 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F5B);  // 005B3F55 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 005B3F5B push 0x1E3DA0
    Push(c, 0x83A714u);  // 005B3F60 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F6B);  // 005B3F65 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 005B3F6B push 0x1E3C60
    Push(c, 0x83A704u);  // 005B3F70 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F7B);  // 005B3F75 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 005B3F7B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 005B3F80 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F8B);  // 005B3F85 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 005B3F8B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 005B3F90 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x005B3F9B);  // 005B3F95 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 005B3F9B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 005B3FA0 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x005B3FAB);  // 005B3FA5 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 005B3FAB push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 005B3FB0 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x005B3FBB);  // 005B3FB5 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 005B3FBB push 0x1C7A00
    Push(c, 0x83A69Cu);  // 005B3FC0 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x005B3FCB);  // 005B3FC5 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 005B3FCB add esp, 0x40
    Push(c, 0x1C7A40u);  // 005B3FCE push 0x1C7A40
    Push(c, 0x7F8C78u);  // 005B3FD3 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x005B3FDE);  // 005B3FD8 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 005B3FDE push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 005B3FE3 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x005B3FEE);  // 005B3FE8 call [esi+0x94]
    Push(c, 0x1C2610u);  // 005B3FEE push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 005B3FF3 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x005B3FFE);  // 005B3FF8 call [esi+0x94]
    Push(c, 0x1C2640u);  // 005B3FFE push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 005B4003 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x005B400E);  // 005B4008 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 005B400E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 005B4013 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x005B401E);  // 005B4018 call [esi+0x94]
    Push(c, 0x1836A0u);  // 005B401E push 0x1836A0
    Push(c, 0x83A5F0u);  // 005B4023 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x005B402E);  // 005B4028 call [esi+0x94]
    Push(c, 0x1836C0u);  // 005B402E push 0x1836C0
    Push(c, 0x83A5C0u);  // 005B4033 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x005B403E);  // 005B4038 call [esi+0x94]
    Push(c, 0x1836E0u);  // 005B403E push 0x1836E0
    Push(c, 0x83A4FCu);  // 005B4043 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x005B404E);  // 005B4048 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 005B404E add esp, 0x40
    Push(c, 0x1B8D80u);  // 005B4051 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 005B4056 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x005B4061);  // 005B405B call [esi+0x94]
    Push(c, 0x1B8D60u);  // 005B4061 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 005B4066 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x005B4071);  // 005B406B call [esi+0x94]
    Push(c, 0x1B8C80u);  // 005B4071 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 005B4076 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x005B4081);  // 005B407B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 005B4081 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 005B4086 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x005B4091);  // 005B408B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 005B4091 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 005B4096 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x005B40A1);  // 005B409B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 005B40A1 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 005B40A6 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x005B40B1);  // 005B40AB call [esi+0x94]
    Push(c, 0x1B8D20u);  // 005B40B1 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 005B40B6 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x005B40C1);  // 005B40BB call [esi+0x94]
    Push(c, 0x1B8D40u);  // 005B40C1 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 005B40C6 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x005B40D1);  // 005B40CB call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 005B40D1 add esp, 0x40
    Push(c, 0x1B8E00u);  // 005B40D4 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 005B40D9 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x005B40E4);  // 005B40DE call [esi+0x94]
    Push(c, 0x1B8C60u);  // 005B40E4 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 005B40E9 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x005B40F4);  // 005B40EE call [esi+0x94]
    Push(c, 0x1B8E80u);  // 005B40F4 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 005B40F9 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x005B4104);  // 005B40FE call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 005B4104 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 005B4109 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x005B4114);  // 005B410E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 005B4114 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 005B4119 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x005B4124);  // 005B411E call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 005B4124 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 005B4129 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x005B4134);  // 005B412E call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 005B4134 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 005B4139 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x005B4144);  // 005B413E call [esi+0x94]
    Push(c, 0x1B8E60u);  // 005B4144 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 005B4149 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x005B4154);  // 005B414E call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 005B4154 add esp, 0x40
    Push(c, 0x1B8E20u);  // 005B4157 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 005B415C push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x005B4167);  // 005B4161 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 005B4167 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 005B416C push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x005B4177);  // 005B4171 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 005B4177 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 005B417C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x005B4187);  // 005B4181 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 005B4187 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 005B418C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x005B4197);  // 005B4191 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 005B4197 add esp, 0x20
    c.eax = 0x5B3C80u;  // 005B419A mov eax, 0x5B3C80
    c.esi = Pop(c);  // 005B419F pop esi
    return Ret(c);  // 005B41A0 ret
}

// AeThreadFunctor4_ent_i_str_ent_Invoke_LIBEATOR (005B42D0): calls ScriptString_Copy (the same code as AeThreadFunctor4_ent_i_str_ent_Invoke, 0x005651D0, of KASSRINE)
void AeThreadFunctor4_ent_i_str_ent_Invoke_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 005B42D0 push ecx
    Push(c, c.esi);  // 005B42D1 push esi
    Push(c, c.ecx);  // 005B42D2 push ecx
    c.esi = c.ecx;  // 005B42D3 mov esi, ecx
    c.ecx = R32(c.esi + 0x14u);  // 005B42D5 mov ecx, [esi+0x14]
    W32(c.esp + 0x8u, c.esp);  // 005B42D8 mov [esp+0x08], esp
    c.eax = c.esp;  // 005B42DC mov eax, esp
    Push(c, c.ecx);  // 005B42DE push ecx
    W32(c.eax, c.ecx);  // 005B42DF mov [eax], ecx
    c.edx = c.esi + 0x10u;  // 005B42E1 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 005B42E4 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005B42E6 mov [esp+0x0C], esp
    Push(c, c.edx);  // 005B42EA push edx
    CallAt(c, 0x0011D5E0, 0x005B42F0);  // 005B42EB call 0x0011D5E0
    c.eax = R32(c.esi + 0xCu);  // 005B42F0 mov eax, [esi+0x0C]
    Push(c, c.eax);  // 005B42F3 push eax
    Push(c, c.ecx);  // 005B42F4 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 005B42F5 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 005B42F8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B42FA mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B42FE mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x005B4303);  // 005B4300 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 005B4303 add esp, 0x10
    c.esi = Pop(c);  // 005B4306 pop esi
    c.ecx = Pop(c);  // 005B4307 pop ecx
    return Ret(c);  // 005B4308 ret
}

// BroLvl_liberator_SendMessageA_LIBEATOR (005B4530): a text built (FUN_005b43b0) and sent (0x92214C); calls ScriptString_FromRep, FUN_005b43b0, ScriptString_Release; the script interface's 0x92214C; an SEH frame (the same code as BroLvl_liberator_SendMessageA, 0x005B44B0, of LIBEATOR)
void BroLvl_liberator_SendMessageA_LIBEATOR(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B4530 push 0xFFFFFFFF
    Push(c, 0x34DFC8u);  // 005B4532 push 0x34DFC8
    c.eax = R32(c.fs_base);  // 005B4537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B453D push eax
    W32(c.fs_base, c.esp);  // 005B453E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B4545 push ecx
    Push(c, 0x0u);  // 005B4546 push 0x00
    c.ecx = c.esp + 0x4u;  // 005B4548 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x005B4551);  // 005B454C call 0x0011D5D0
    c.eax = R32(c.esp + 0x1Cu);  // 005B4551 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 005B4555 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 005B4559 mov edx, [esp+0x14]
    Push(c, c.eax);  // 005B455D push eax
    Push(c, c.ecx);  // 005B455E push ecx
    Push(c, c.edx);  // 005B455F push edx
    c.eax = c.esp + 0xCu;  // 005B4560 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005B4564 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 005B4565 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x005B4430, 0x005B4572);  // 005B456D call 0x005B4430
    c.eax = R32(c.esp + 0x10u);  // 005B4572 mov eax, [esp+0x10]
    c.esp = c.esp + 0x10u;  // 005B4576 add esp, 0x10
    if (c.eax != 0) {  // 005B457B jz 0x005B4582
        c.eax = c.eax + 0x6u;  // 005B457D add eax, 0x06
        goto loc_005B4584;  // 005B4580 jmp 0x005B4584
    }
    c.eax = 0u;  // 005B4582 xor eax, eax
loc_005B4584:
    Push(c, c.eax);  // 005B4584 push eax
    CallAt(c, R32(0x92214Cu), 0x005B458B);  // 005B4585 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 005B458B add esp, 0x04
    c.ecx = c.esp;  // 005B458E lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005B4591 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B459E);  // 005B4599 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005B459E mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B45A2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B45A9 add esp, 0x10
    return Ret(c);  // 005B45AC ret
}

// ScrCall_SendGameMessageBoldCStr_LIBEATOR (005B45B0): calls ScriptString_FromRep, ScriptString_SetText, ScriptString_Release; the script interface's 0x92214C; an SEH frame (the same code as ScrCall_SendGameMessageBoldCStr_KASSPASS, 0x0052CD50, of KASSPASS)
void ScrCall_SendGameMessageBoldCStr_LIBEATOR(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B45B0 push 0xFFFFFFFF
    Push(c, 0x34DFC8u);  // 005B45B2 push 0x34DFC8
    c.eax = R32(c.fs_base);  // 005B45B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B45BD push eax
    W32(c.fs_base, c.esp);  // 005B45BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B45C5 push ecx
    Push(c, 0x0u);  // 005B45C6 push 0x00
    c.ecx = c.esp + 0x4u;  // 005B45C8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x005B45D1);  // 005B45CC call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 005B45D1 mov eax, [esp+0x14]
    Push(c, c.eax);  // 005B45D5 push eax
    c.ecx = c.esp + 0x4u;  // 005B45D6 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0x0u);  // 005B45DA mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011DD20, 0x005B45E7);  // 005B45E2 call 0x0011DD20
    c.eax = R32(c.esp);  // 005B45E7 mov eax, [esp]
    if (c.eax != 0) {  // 005B45EC jz 0x005B45F3
        c.eax = c.eax + 0x6u;  // 005B45EE add eax, 0x06
        goto loc_005B45F5;  // 005B45F1 jmp 0x005B45F5
    }
    c.eax = 0u;  // 005B45F3 xor eax, eax
loc_005B45F5:
    Push(c, c.eax);  // 005B45F5 push eax
    CallAt(c, R32(0x92214Cu), 0x005B45FC);  // 005B45F6 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 005B45FC add esp, 0x04
    c.ecx = c.esp;  // 005B45FF lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005B4602 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B460F);  // 005B460A call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005B460F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B4613 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B461A add esp, 0x10
    return Ret(c);  // 005B461D ret
}

// WaitTilOutputInst1_f_VFunc1_LIBEATOR (005B4A40): ret 0x4 (the same code as WaitTilOutputInst1_f_VFunc1, 0x0052D200, of KASSPASS)
void WaitTilOutputInst1_f_VFunc1_LIBEATOR(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 005B4A40 mov eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x4u);  // 005B4A43 mov ecx, [esp+0x04]
    W32(c.ecx + 0xCu, c.eax);  // 005B4A47 mov [ecx+0x0C], eax
    return Ret(c, 0x4);  // 005B4A4A ret 0x04
}

// WaitTilOutputInst1_f_VFunc2_LIBEATOR (005B4A50):  (the same code as WaitTilOutputInst1_f_VFunc2, 0x0052D210, of KASSPASS)
void WaitTilOutputInst1_f_VFunc2_LIBEATOR(X86Context& c) {
    c.eax = 0x1u;  // 005B4A50 mov eax, 0x01
    return Ret(c);  // 005B4A55 ret
}

// DynArray_Resize4_LIBEATOR (005B4B20): (ecx array of words, n, capacity) the count set to n, the block regrown (Scr_Alloc, the old words copied) when n passes the capacity (the same code as DynArray_Resize4_PROLOGUE, 0x0045CAD0, of PROLOGUE)
void DynArray_Resize4_LIBEATOR(X86Context& c) {
    Push(c, c.esi);  // 005B4B20 push esi
    c.esi = c.ecx;  // 005B4B21 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 005B4B23 mov eax, [esi+0x04]
    Push(c, c.edi);  // 005B4B26 push edi
    c.edi = R32(c.esp + 0xCu);  // 005B4B27 mov edi, [esp+0x0C]
    if (c.edi <= c.eax) {  // 005B4B2D jnbe 0x005B4B3E
        c.eax = R32(c.esi + 0x8u);  // 005B4B2F mov eax, [esi+0x08]
        W32(c.esi + 0x8u, c.edi);  // 005B4B32 mov [esi+0x08], edi
        c.edi = Pop(c);  // 005B4B35 pop edi
        W32(c.esp + 0x8u, c.eax);  // 005B4B36 mov [esp+0x08], eax
        c.esi = Pop(c);  // 005B4B3A pop esi
        return Ret(c, 0x8);  // 005B4B3B ret 0x08
    }
    Push(c, c.ebx);  // 005B4B3E push ebx
    Push(c, c.ebp);  // 005B4B3F push ebp
    c.ebp = R32(c.esp + 0x18u);  // 005B4B40 mov ebp, [esp+0x18]
    c.ecx = c.ebp * 4;  // 005B4B44 lea ecx, [ebp*4]
    Push(c, 0x4u);  // 005B4B4B push 0x04
    Push(c, c.ecx);  // 005B4B4D push ecx
    CallAt(c, 0x002FB3D0, 0x005B4B53);  // 005B4B4E call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 005B4B53 add esp, 0x08
    c.ebx = c.eax;  // 005B4B56 mov ebx, eax
    c.eax = 0u;  // 005B4B58 xor eax, eax
    c.ebx = c.ebx;  // 005B4B5A lea ebx, [ebx]
loc_005B4B60:
    c.ecx = R32(c.esi + 0x8u);  // 005B4B60 mov ecx, [esi+0x08]
    if (c.ecx >= c.edi) c.ecx = c.edi;  // 005B4B65 cmovnb ecx, edi (flags of 005B4B63 cmp ecx, edi)
    if (c.eax < c.ecx) {  // 005B4B6A jnb 0x005B4B77
        c.edx = R32(c.esi);  // 005B4B6C mov edx, [esi]
        c.ecx = R32(c.edx + c.eax * 4);  // 005B4B6E mov ecx, [edx+eax*4]
        W32(c.ebx + c.eax * 4, c.ecx);  // 005B4B71 mov [ebx+eax*4], ecx
        c.eax = c.eax + 1u;  // 005B4B74 inc eax
        goto loc_005B4B60;  // 005B4B75 jmp 0x005B4B60
    }
    c.eax = R32(c.esi);  // 005B4B77 mov eax, [esi]
    if (c.eax != 0) {  // 005B4B7B jz 0x005B4B86
        Push(c, c.eax);  // 005B4B7D push eax
        CallAt(c, 0x002F5E10, 0x005B4B83);  // 005B4B7E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005B4B83 add esp, 0x04
    }
    W32(c.esi + 0x4u, c.ebp);  // 005B4B86 mov [esi+0x04], ebp
    c.ebp = Pop(c);  // 005B4B89 pop ebp
    W32(c.esi, c.ebx);  // 005B4B8A mov [esi], ebx
    c.ebx = Pop(c);  // 005B4B8C pop ebx
    W32(c.esi + 0x8u, c.edi);  // 005B4B8D mov [esi+0x08], edi
    c.edi = Pop(c);  // 005B4B90 pop edi
    c.esi = Pop(c);  // 005B4B91 pop esi
    return Ret(c, 0x8);  // 005B4B92 ret 0x08
}

// HashMap_LowerBound_LIBEATOR (005B4E50): (ecx map, out, key; ret 8) the first node of the key's bucket whose key is not less than key, or the end (the same code as HashMap_LowerBound_PROLOGUE, 0x0045E450, of PROLOGUE)
void HashMap_LowerBound_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 005B4E50 push ecx
    c.eax = R32(c.esp + 0xCu);  // 005B4E51 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 005B4E55 mov edx, [ecx+0x20]
    Push(c, c.esi);  // 005B4E58 push esi
    c.esi = R32(c.eax);  // 005B4E59 mov esi, [eax]
    c.eax = c.esi;  // 005B4E5B mov eax, esi
    c.eax = c.eax ^ 0xDEADBEEFu;  // 005B4E5D xor eax, 0xDEADBEEF
    Push(c, c.edi);  // 005B4E62 push edi
    c.edi = R32(c.ecx + 0x24u);  // 005B4E63 mov edi, [ecx+0x24]
    c.eax = c.eax & c.edx;  // 005B4E66 and eax, edx
    if (c.edi <= c.eax) {  // 005B4E6A jnbe 0x005B4E75
        c.edx = c.edx >> 1u;  // 005B4E6C shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 005B4E6E or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 005B4E71 sub edi, edx
        c.eax = c.eax + c.edi;  // 005B4E73 add eax, edi
    }
    c.edx = R32(c.ecx + 0x14u);  // 005B4E75 mov edx, [ecx+0x14]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 005B4E78 mov edi, [edx+eax*4+0x04]
    c.edx = c.edx + c.eax * 4;  // 005B4E7C lea edx, [edx+eax*4]
    c.eax = R32(c.edx);  // 005B4E7F mov eax, [edx]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 005B4E83 mov [esp+0x14], eax
    if (ua == ub) goto loc_005B4E9F;  // 005B4E87 jz 0x005B4E9F
    c.edx = c.edi;  // 005B4E89 mov edx, edi
    goto loc_005B4E90;  // 005B4E8B jmp 0x005B4E90
loc_005B4E90:
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(c.esi)) goto loc_005B4EAE;  // 005B4E93 jnl 0x005B4EAE
    c.eax = R32(c.eax);  // 005B4E95 mov eax, [eax]
    if (c.eax != c.edx) goto loc_005B4E90;  // 005B4E99 jnz 0x005B4E90
    W32(c.esp + 0x14u, c.eax);  // 005B4E9B mov [esp+0x14], eax
loc_005B4E9F:
    c.edx = R32(c.ecx + 0x8u);  // 005B4E9F mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005B4EA2 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 005B4EA6 pop edi
    W32(c.eax, c.edx);  // 005B4EA7 mov [eax], edx
    c.esi = Pop(c);  // 005B4EA9 pop esi
    c.ecx = Pop(c);  // 005B4EAA pop ecx
    return Ret(c, 0x8);  // 005B4EAB ret 0x08
loc_005B4EAE:
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 005B4EB1 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) {  // 005B4EB5 jnl 0x005B4ED0
        c.eax = R32(c.ecx + 0x8u);  // 005B4EB7 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 005B4EBA mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 005B4EBE lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 005B4EC2 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 005B4EC4 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 005B4EC8 pop edi
        W32(c.eax, c.ecx);  // 005B4EC9 mov [eax], ecx
        c.esi = Pop(c);  // 005B4ECB pop esi
        c.ecx = Pop(c);  // 005B4ECC pop ecx
        return Ret(c, 0x8);  // 005B4ECD ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 005B4ED0 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 005B4ED4 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 005B4ED6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 005B4EDA pop edi
    W32(c.eax, c.ecx);  // 005B4EDB mov [eax], ecx
    c.esi = Pop(c);  // 005B4EDD pop esi
    c.ecx = Pop(c);  // 005B4EDE pop ecx
    return Ret(c, 0x8);  // 005B4EDF ret 0x08
}

// HashMap_LowerBound_LIBEATOR_Loop (005B4E8D): the loop of HashMap_LowerBound_PROLOGUE: the bucket's nodes walked while their key is less than esi (the same code as HashMap_LowerBound_PROLOGUE_Loop, 0x0045E48D, of PROLOGUE)
void HashMap_LowerBound_LIBEATOR_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005B4E8D lea ecx, [ecx]
loc_005B4E90:
    if (int32_t(R32(c.eax + 0x8u)) < int32_t(c.esi)) {  // 005B4E93 jnl 0x005B4EAE
        c.eax = R32(c.eax);  // 005B4E95 mov eax, [eax]
        if (c.eax != c.edx) goto loc_005B4E90;  // 005B4E99 jnz 0x005B4E90
        W32(c.esp + 0x14u, c.eax);  // 005B4E9B mov [esp+0x14], eax
        c.edx = R32(c.ecx + 0x8u);  // 005B4E9F mov edx, [ecx+0x08]
        c.eax = R32(c.esp + 0x10u);  // 005B4EA2 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 005B4EA6 pop edi
        W32(c.eax, c.edx);  // 005B4EA7 mov [eax], edx
        c.esi = Pop(c);  // 005B4EA9 pop esi
        c.ecx = Pop(c);  // 005B4EAA pop ecx
        return Ret(c, 0x8);  // 005B4EAB ret 0x08
    }
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 005B4EB1 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) {  // 005B4EB5 jnl 0x005B4ED0
        c.eax = R32(c.ecx + 0x8u);  // 005B4EB7 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 005B4EBA mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 005B4EBE lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 005B4EC2 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 005B4EC4 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 005B4EC8 pop edi
        W32(c.eax, c.ecx);  // 005B4EC9 mov [eax], ecx
        c.esi = Pop(c);  // 005B4ECB pop esi
        c.ecx = Pop(c);  // 005B4ECC pop ecx
        return Ret(c, 0x8);  // 005B4ECD ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 005B4ED0 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 005B4ED4 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 005B4ED6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 005B4EDA pop edi
    W32(c.eax, c.ecx);  // 005B4EDB mov [eax], ecx
    c.esi = Pop(c);  // 005B4EDD pop esi
    c.ecx = Pop(c);  // 005B4EDE pop ecx
    return Ret(c, 0x8);  // 005B4EDF ret 0x08
}

// std_vector_InsertN4_LIBEATOR (005B5130): (ecx vector of words, where, n, value*; ret 0xC) n copies of the value inserted at where, the block regrown when needed (std_vector_Xlen_PROLOGUE past the maximum) (the same code as std_vector_InsertN4_PROLOGUE, 0x0045ECC0, of PROLOGUE)
void std_vector_InsertN4_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 005B5130 push ebp
    c.ebp = c.esp;  // 005B5131 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 005B5133 push 0xFFFFFFFF
    Push(c, 0x34E050u);  // 005B5135 push 0x34E050
    c.eax = R32(c.fs_base);  // 005B513A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B5140 push eax
    W32(c.fs_base, c.esp);  // 005B5141 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005B5148 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 005B514B mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 005B514E push ebx
    Push(c, c.esi);  // 005B514F push esi
    c.esi = c.ecx;  // 005B5150 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 005B5152 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 005B5157 mov ecx, [eax]
    Push(c, c.edi);  // 005B5159 push edi
    W32(c.ebp - 0x10u, c.esp);  // 005B515A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 005B515D mov [ebp+0x10], ecx
    if (ua == 0) {  // 005B5160 jnz 0x005B5166
        c.eax = 0u;  // 005B5162 xor eax, eax
        goto loc_005B516E;  // 005B5164 jmp 0x005B516E
    }
    c.eax = R32(c.esi + 0xCu);  // 005B5166 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 005B5169 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B516B sar eax, 0x02
loc_005B516E:
    c.ebx = R32(c.ebp + 0xCu);  // 005B516E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_005B5363;  // 005B5173 jz 0x005B5363
    if (c.edx == 0) {  // 005B517B jnz 0x005B5181
        c.ecx = 0u;  // 005B517D xor ecx, ecx
        goto loc_005B5189;  // 005B517F jmp 0x005B5189
    }
    c.ecx = R32(c.esi + 0x8u);  // 005B5181 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 005B5184 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 005B5186 sar ecx, 0x02
loc_005B5189:
    c.edi = 0x3FFFFFFFu;  // 005B5189 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 005B518E sub edi, ecx
    if (c.edi < c.ebx) {  // 005B5192 jnb 0x005B519B
        c.ecx = c.esi;  // 005B5194 mov ecx, esi
        CallAt(c, 0x005B4FB0, 0x005B519B);  // 005B5196 call 0x005B4FB0
    }
    if (c.edx == 0) {  // 005B519D jnz 0x005B51A3
        c.ecx = 0u;  // 005B519F xor ecx, ecx
        goto loc_005B51AB;  // 005B51A1 jmp 0x005B51AB
    }
    c.ecx = R32(c.esi + 0x8u);  // 005B51A3 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 005B51A6 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 005B51A8 sar ecx, 0x02
loc_005B51AB:
    c.ecx = c.ecx + c.ebx;  // 005B51AB add ecx, ebx
    if (c.eax >= c.ecx) goto loc_005B52B6;  // 005B51AF jnb 0x005B52B6
    c.ecx = c.eax;  // 005B51B5 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 005B51B7 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 005B51B9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 005B51BE sub edi, ecx
    if (c.edi < c.eax) {  // 005B51C2 jnb 0x005B51C8
        c.eax = 0u;  // 005B51C4 xor eax, eax
        goto loc_005B51CA;  // 005B51C6 jmp 0x005B51CA
    }
    c.eax = c.eax + c.ecx;  // 005B51C8 add eax, ecx
loc_005B51CA:
    if (c.edx == 0) {  // 005B51CC jnz 0x005B51D2
        c.ecx = 0u;  // 005B51CE xor ecx, ecx
        goto loc_005B51DA;  // 005B51D0 jmp 0x005B51DA
    }
    c.ecx = R32(c.esi + 0x8u);  // 005B51D2 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 005B51D5 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 005B51D7 sar ecx, 0x02
loc_005B51DA:
    c.ecx = c.ecx + c.ebx;  // 005B51DA add ecx, ebx
    if (c.eax >= c.ecx) goto loc_005B51F2;  // 005B51DE jnb 0x005B51F2
    if (c.edx == 0) {  // 005B51E2 jnz 0x005B51E8
        c.eax = 0u;  // 005B51E4 xor eax, eax
        goto loc_005B51F0;  // 005B51E6 jmp 0x005B51F0
    }
    c.eax = R32(c.esi + 0x8u);  // 005B51E8 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 005B51EB sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B51ED sar eax, 0x02
loc_005B51F0:
    c.eax = c.eax + c.ebx;  // 005B51F0 add eax, ebx
loc_005B51F2:
    c.eax = c.eax << 2u;  // 005B51F2 shl eax, 0x02
    Push(c, 0x4u);  // 005B51F5 push 0x04
    Push(c, c.eax);  // 005B51F7 push eax
    W32(c.ebp - 0x14u, c.eax);  // 005B51F8 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x005B5200);  // 005B51FB call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 005B5200 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 005B5203 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 005B5206 push edx
    c.edi = c.eax;  // 005B5207 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 005B5209 mov eax, [esi+0x04]
    Push(c, c.esi);  // 005B520C push esi
    Push(c, c.edi);  // 005B520D push edi
    Push(c, c.ecx);  // 005B520E push ecx
    Push(c, c.eax);  // 005B520F push eax
    W32(c.ebp - 0x18u, c.edi);  // 005B5210 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 005B5213 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x005B4BA0, 0x005B521F);  // 005B521A call 0x005B4BA0
    c.edx = R32(c.ebp + 0x8u);  // 005B521F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 005B5222 add esp, 0x1C
    Push(c, c.edx);  // 005B5225 push edx
    Push(c, c.esi);  // 005B5226 push esi
    c.ecx = c.ebp + 0x10u;  // 005B5227 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 005B522A push ecx
    Push(c, c.ebx);  // 005B522B push ebx
    Push(c, c.eax);  // 005B522C push eax
    W32(c.ebp + 0xCu, c.eax);  // 005B522D mov [ebp+0x0C], eax
    CallAt(c, 0x005B4E20, 0x005B5235);  // 005B5230 call 0x005B4E20
    c.edx = R32(c.ebp + 0xCu);  // 005B5235 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 005B5238 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005B523B add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 005B523E lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 005B5241 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 005B5244 push edx
    Push(c, c.esi);  // 005B5245 push esi
    Push(c, c.eax);  // 005B5246 push eax
    c.eax = R32(c.ebp + 0x8u);  // 005B5247 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 005B524A push ecx
    Push(c, c.eax);  // 005B524B push eax
    CallAt(c, 0x005B4BA0, 0x005B5251);  // 005B524C call 0x005B4BA0
    c.ecx = R32(c.esi + 0x4u);  // 005B5251 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 005B5254 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 005B5259 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 005B5260 jnz 0x005B5266
        c.eax = 0u;  // 005B5262 xor eax, eax
        goto loc_005B526E;  // 005B5264 jmp 0x005B526E
    }
    c.eax = R32(c.esi + 0x8u);  // 005B5266 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 005B5269 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B526B sar eax, 0x02
loc_005B526E:
    c.ebx = c.ebx + c.eax;  // 005B526E add ebx, eax
    if (c.ecx != 0) {  // 005B5272 jz 0x005B527D
        Push(c, c.ecx);  // 005B5274 push ecx
        CallAt(c, 0x002F5E10, 0x005B527A);  // 005B5275 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005B527A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 005B527D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 005B5280 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 005B5282 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 005B5285 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 005B5288 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 005B528B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 005B528E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 005B5291 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005B5298 pop edi
    c.esi = Pop(c);  // 005B5299 pop esi
    c.ebx = Pop(c);  // 005B529A pop ebx
    c.esp = c.ebp;  // 005B529B mov esp, ebp
    c.ebp = Pop(c);  // 005B529D pop ebp
    return Ret(c, 0xC);  // 005B529E ret 0x0C
loc_005B52B6:
    c.eax = R32(c.esi + 0x8u);  // 005B52B6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 005B52B9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 005B52BC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 005B52BE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 005B52C0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 005B52C5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 005B52CC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 005B52CF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 005B52D2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 005B52D3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 005B52D6 push esi
    if (ua < ub) {  // 005B52D7 jnb 0x005B5336
        c.ecx = c.ecx + c.edi;  // 005B52D9 add ecx, edi
        Push(c, c.ecx);  // 005B52DB push ecx
        Push(c, c.eax);  // 005B52DC push eax
        Push(c, c.edi);  // 005B52DD push edi
        CallAt(c, 0x005B4BA0, 0x005B52E3);  // 005B52DE call 0x005B4BA0
        c.eax = R32(c.esi + 0x8u);  // 005B52E3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 005B52E6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 005B52E8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 005B52EB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 005B52ED lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 005B52F0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 005B52F1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 005B52F4 sub ebx, edx
        Push(c, c.ebx);  // 005B52F6 push ebx
        Push(c, c.eax);  // 005B52F7 push eax
        c.ecx = c.esi;  // 005B52F8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 005B52FA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x005B4F10, 0x005B5306);  // 005B5301 call 0x005B4F10
        c.ebx = R32(c.esi + 0x8u);  // 005B5306 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 005B5309 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 005B530C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 005B530E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 005B5311 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 005B5314 mov esi, ebx
        Push(c, c.ecx);  // 005B5316 push ecx
        c.esi = c.esi - c.eax;  // 005B5317 sub esi, eax
        Push(c, c.esi);  // 005B5319 push esi
        Push(c, c.edi);  // 005B531A push edi
        CallAt(c, 0x005B4200, 0x005B5320);  // 005B531B call 0x005B4200
        c.esp = c.esp + 0xCu;  // 005B5320 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 005B5323 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 005B5326 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 005B532D pop edi
        c.esi = Pop(c);  // 005B532E pop esi
        c.ebx = Pop(c);  // 005B532F pop ebx
        c.esp = c.ebp;  // 005B5330 mov esp, ebp
        c.ebp = Pop(c);  // 005B5332 pop ebp
        return Ret(c, 0xC);  // 005B5333 ret 0x0C
    }
    Push(c, c.eax);  // 005B5336 push eax
    c.ebx = c.eax;  // 005B5337 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 005B5339 sub ebx, ecx
    Push(c, c.eax);  // 005B533B push eax
    Push(c, c.ebx);  // 005B533C push ebx
    CallAt(c, 0x005B4BA0, 0x005B5342);  // 005B533D call 0x005B4BA0
    W32(c.esi + 0x8u, c.eax);  // 005B5342 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 005B5345 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 005B5348 push eax
    Push(c, c.ebx);  // 005B5349 push ebx
    Push(c, c.edi);  // 005B534A push edi
    CallAt(c, 0x005B4A10, 0x005B5350);  // 005B534B call 0x005B4A10
    c.edx = R32(c.ebp + 0x8u);  // 005B5350 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 005B5353 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 005B5356 push ecx
    c.edx = c.edx + c.edi;  // 005B5357 add edx, edi
    Push(c, c.edx);  // 005B5359 push edx
    Push(c, c.edi);  // 005B535A push edi
    CallAt(c, 0x005B4200, 0x005B5360);  // 005B535B call 0x005B4200
    c.esp = c.esp + 0x2Cu;  // 005B5360 add esp, 0x2C
loc_005B5363:
    c.ecx = R32(c.ebp - 0xCu);  // 005B5363 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 005B5366 pop edi
    c.esi = Pop(c);  // 005B5367 pop esi
    W32(c.fs_base, c.ecx);  // 005B5368 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B536F pop ebx
    c.esp = c.ebp;  // 005B5370 mov esp, ebp
    c.ebp = Pop(c);  // 005B5372 pop ebp
    return Ret(c, 0xC);  // 005B5373 ret 0x0C
}

// std_vector_InsertN4_Catch_LIBEATOR (005B52A1): a catch block of std_vector_InsertN4_PROLOGUE: the new block freed (Scr_Free) (the same code as std_vector_InsertN4_Catch, 0x0045EE31, of PROLOGUE)
void std_vector_InsertN4_Catch_LIBEATOR(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 005B52A1 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 005B52A4 push eax
    CallAt(c, 0x002F5E10, 0x005B52AA);  // 005B52A5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005B52AA add esp, 0x04
    return Jump(c, 0x005B52AD);  // 005B52AA runs on into 005B52AD
}

// std_vector_InsertN4_LIBEATOR_InPlace (005B52AD): the part of std_vector_InsertN4_PROLOGUE that inserts within the capacity: the tail moved (std_copy_backward_u32, std_uninitialized_copy_u32) and the gap filled (std_fill_u32, BroLvl_prologue_UninitFillN); ret 0xC (the same code as std_vector_InsertN4_PROLOGUE_InPlace, 0x0045EE3D, of PROLOGUE)
void std_vector_InsertN4_LIBEATOR_InPlace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 005B52AD push 0x00
    Push(c, 0x0u);  // 005B52AF push 0x00
    CallAt(c, 0x001F2302, 0x005B52B6);  // 005B52B1 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 005B52B6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 005B52B9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 005B52BC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 005B52BE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 005B52C0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 005B52C5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 005B52CC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 005B52CF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 005B52D2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 005B52D3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 005B52D6 push esi
    if (ua < ub) {  // 005B52D7 jnb 0x005B5336
        c.ecx = c.ecx + c.edi;  // 005B52D9 add ecx, edi
        Push(c, c.ecx);  // 005B52DB push ecx
        Push(c, c.eax);  // 005B52DC push eax
        Push(c, c.edi);  // 005B52DD push edi
        CallAt(c, 0x005B4BA0, 0x005B52E3);  // 005B52DE call 0x005B4BA0
        c.eax = R32(c.esi + 0x8u);  // 005B52E3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 005B52E6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 005B52E8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 005B52EB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 005B52ED lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 005B52F0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 005B52F1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 005B52F4 sub ebx, edx
        Push(c, c.ebx);  // 005B52F6 push ebx
        Push(c, c.eax);  // 005B52F7 push eax
        c.ecx = c.esi;  // 005B52F8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 005B52FA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x005B4F10, 0x005B5306);  // 005B5301 call 0x005B4F10
        c.ebx = R32(c.esi + 0x8u);  // 005B5306 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 005B5309 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 005B530C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 005B530E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 005B5311 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 005B5314 mov esi, ebx
        Push(c, c.ecx);  // 005B5316 push ecx
        c.esi = c.esi - c.eax;  // 005B5317 sub esi, eax
        Push(c, c.esi);  // 005B5319 push esi
        Push(c, c.edi);  // 005B531A push edi
        CallAt(c, 0x005B4200, 0x005B5320);  // 005B531B call 0x005B4200
        c.esp = c.esp + 0xCu;  // 005B5320 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 005B5323 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 005B5326 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 005B532D pop edi
        c.esi = Pop(c);  // 005B532E pop esi
        c.ebx = Pop(c);  // 005B532F pop ebx
        c.esp = c.ebp;  // 005B5330 mov esp, ebp
        c.ebp = Pop(c);  // 005B5332 pop ebp
        return Ret(c, 0xC);  // 005B5333 ret 0x0C
    }
    Push(c, c.eax);  // 005B5336 push eax
    c.ebx = c.eax;  // 005B5337 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 005B5339 sub ebx, ecx
    Push(c, c.eax);  // 005B533B push eax
    Push(c, c.ebx);  // 005B533C push ebx
    CallAt(c, 0x005B4BA0, 0x005B5342);  // 005B533D call 0x005B4BA0
    W32(c.esi + 0x8u, c.eax);  // 005B5342 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 005B5345 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 005B5348 push eax
    Push(c, c.ebx);  // 005B5349 push ebx
    Push(c, c.edi);  // 005B534A push edi
    CallAt(c, 0x005B4A10, 0x005B5350);  // 005B534B call 0x005B4A10
    c.edx = R32(c.ebp + 0x8u);  // 005B5350 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 005B5353 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 005B5356 push ecx
    c.edx = c.edx + c.edi;  // 005B5357 add edx, edi
    Push(c, c.edx);  // 005B5359 push edx
    Push(c, c.edi);  // 005B535A push edi
    CallAt(c, 0x005B4200, 0x005B5360);  // 005B535B call 0x005B4200
    c.esp = c.esp + 0x2Cu;  // 005B5360 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 005B5363 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 005B5366 pop edi
    c.esi = Pop(c);  // 005B5367 pop esi
    W32(c.fs_base, c.ecx);  // 005B5368 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B536F pop ebx
    c.esp = c.ebp;  // 005B5370 mov esp, ebp
    c.ebp = Pop(c);  // 005B5372 pop ebp
    return Ret(c, 0xC);  // 005B5373 ret 0x0C
}

// std_vector_ConstructN4_Catch_LIBEATOR (005B5579): a catch block of std_vector_ConstructN4_PROLOGUE: the vector cleared (BroLvl_prologue_DynArray_Clear) and the exception thrown on (the same code as std_vector_ConstructN4_Catch, 0x0045F329, of PROLOGUE)
void std_vector_ConstructN4_Catch_LIBEATOR(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 005B5579 mov ecx, [ebp-0x14]
    CallAt(c, 0x005B4F80, 0x005B5581);  // 005B557C call 0x005B4F80
    Push(c, 0x0u);  // 005B5581 push 0x00
    Push(c, 0x0u);  // 005B5583 push 0x00
    CallAt(c, 0x001F2302, 0x005B558A);  // 005B5585 call 0x001F2302
    x86_trap(c, 0x5B558A, "int3");  // 005B558A int3
}

// std_list_InsertRange_Catch_LIBEATOR (005B5615): a catch block of std_list_InsertRange_PROLOGUE: the nodes inserted so far erased (BroLvl_prologue_StringList_Erase) and the exception thrown on; ret 0x10 (the same code as std_list_InsertRange_Catch, 0x0045F445, of PROLOGUE)
void std_list_InsertRange_Catch_LIBEATOR(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 005B5615 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 005B5618 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_005B563A;  // 005B561D jz 0x005B563A
    c.ebx = R32(c.ebp - 0x14u);  // 005B561F mov ebx, [ebp-0x14]
loc_005B5622:
    c.edx = R32(c.ebp + 0x8u);  // 005B5622 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 005B5625 mov eax, [edx+0x04]
    Push(c, c.eax);  // 005B5628 push eax
    c.eax = c.ebp + 0xCu;  // 005B5629 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 005B562C push eax
    c.ecx = c.ebx;  // 005B562D mov ecx, ebx
    CallAt(c, 0x005B4C00, 0x005B5634);  // 005B562F call 0x005B4C00
    c.esi = R32(c.esi);  // 005B5634 mov esi, [esi]
    if (c.esi != c.edi) goto loc_005B5622;  // 005B5638 jnz 0x005B5622
loc_005B563A:
    Push(c, 0x0u);  // 005B563A push 0x00
    Push(c, 0x0u);  // 005B563C push 0x00
    CallAt(c, 0x001F2302, 0x005B5643);  // 005B563E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 005B5643 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 005B5646 pop edi
    c.esi = Pop(c);  // 005B5647 pop esi
    W32(c.fs_base, c.ecx);  // 005B5648 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B564F pop ebx
    c.esp = c.ebp;  // 005B5650 mov esp, ebp
    c.ebp = Pop(c);  // 005B5652 pop ebp
    return Ret(c, 0x10);  // 005B5653 ret 0x10
}

// HashMap_CopyFrom_LIBEATOR (005B56E0): (ecx map, other; ret 4) other's bucket vector size, traits and list copied (WordVector_Resize_PROLOGUE, std_list_InsertRange_PROLOGUE) and the buckets pointed at the copied nodes (the same code as HashMap_CopyFrom_PROLOGUE, 0x0045F650, of PROLOGUE)
void HashMap_CopyFrom_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 005B56E0 push ebp
    c.ebp = c.esp;  // 005B56E1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 005B56E3 push 0xFFFFFFFF
    Push(c, 0x34E0D0u);  // 005B56E5 push 0x34E0D0
    c.eax = R32(c.fs_base);  // 005B56EA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B56F0 push eax
    W32(c.fs_base, c.esp);  // 005B56F1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B56F8 sub esp, 0x08
    Push(c, c.ebx);  // 005B56FB push ebx
    Push(c, c.esi);  // 005B56FC push esi
    Push(c, c.edi);  // 005B56FD push edi
    c.edi = R32(c.ebp + 0x8u);  // 005B56FE mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 005B5701 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 005B5703 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 005B5708 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 005B570B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 005B570E mov [ebp-0x14], esi
    if (ua == 0) {  // 005B5711 jnz 0x005B5717
        c.eax = 0u;  // 005B5713 xor eax, eax
        goto loc_005B571F;  // 005B5715 jmp 0x005B571F
    }
    c.eax = R32(c.edi + 0x18u);  // 005B5717 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 005B571A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B571C sar eax, 0x02
loc_005B571F:
    Push(c, c.edx);  // 005B571F push edx
    c.ecx = c.esi + 0x10u;  // 005B5720 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 005B5723 push eax
    CallAt(c, 0x005B54A0, 0x005B5729);  // 005B5724 call 0x005B54A0
    c.eax = R32(c.edi + 0x20u);  // 005B5729 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 005B572C mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 005B572F mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 005B5732 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 005B5735 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 005B5738 mov ecx, ebx
    CallAt(c, 0x005B4C40, 0x005B573F);  // 005B573A call 0x005B4C40
    c.eax = R32(c.edi + 0x8u);  // 005B573F mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 005B5742 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 005B5745 mov ecx, [eax]
    Push(c, c.edx);  // 005B5747 push edx
    Push(c, c.eax);  // 005B5748 push eax
    c.eax = R32(c.esi + 0x8u);  // 005B5749 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 005B574C push ecx
    Push(c, c.eax);  // 005B574D push eax
    c.ecx = c.ebx;  // 005B574E mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 005B5750 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x005B55B0, 0x005B575C);  // 005B5757 call 0x005B55B0
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 005B575C mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 005B575E mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 005B5761 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 005B5763 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 005B5765 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 005B5768 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 005B576A mov [ebp+0x08], edx
    c.edx = 0u;  // 005B576D xor edx, edx
loc_005B5770:
    c.ecx = R32(c.esi + 0x14u);  // 005B5770 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_005B57DA;  // 005B5775 jz 0x005B57DA
    c.eax = R32(c.esi + 0x18u);  // 005B5777 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 005B577A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B577C sar eax, 0x02
    if (c.edx >= c.eax) goto loc_005B57DA;  // 005B5781 jnb 0x005B57DA
    c.eax = R32(c.edi + 0x14u);  // 005B5783 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 005B5786 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 005B578D add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 005B5791 jnz 0x005B57A0
        c.eax = R32(c.esi + 0x14u);  // 005B5793 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 005B5796 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 005B5798 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 005B579B mov [eax], ecx
        c.edx = c.edx + 1u;  // 005B579D inc edx
        goto loc_005B5770;  // 005B579E jmp 0x005B5770
    }
    c.eax = R32(c.ebp + 0x8u);  // 005B57A0 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 005B57A3 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 005B57A5 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 005B57A7 mov [ebp+0x08], ecx
    goto loc_005B5770;  // 005B57AA jmp 0x005B5770
loc_005B57DA:
    c.ecx = R32(c.ebp - 0xCu);  // 005B57DA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 005B57DD pop edi
    c.esi = Pop(c);  // 005B57DE pop esi
    W32(c.fs_base, c.ecx);  // 005B57DF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B57E6 pop ebx
    c.esp = c.ebp;  // 005B57E7 mov esp, ebp
    c.ebp = Pop(c);  // 005B57E9 pop ebp
    return Ret(c, 0x4);  // 005B57EA ret 0x04
}

// HashMap_CopyFrom_Catch_LIBEATOR (005B57AC): a catch block of HashMap_CopyFrom_PROLOGUE: the list cleared (std_list_Clear_PROLOGUE_45E540), the buckets reset (std_fill_u32_PROLOGUE) and the exception thrown on; ret 4 (the same code as HashMap_CopyFrom_Catch, 0x0045F71C, of PROLOGUE)
void HashMap_CopyFrom_Catch_LIBEATOR(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 005B57AC mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 005B57AF lea ecx, [esi+0x04]
    CallAt(c, 0x005B4C40, 0x005B57B7);  // 005B57B2 call 0x005B4C40
    c.eax = R32(c.esi + 0x18u);  // 005B57B7 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 005B57BA mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 005B57BD mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 005B57C0 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 005B57C3 push ecx
    Push(c, c.eax);  // 005B57C4 push eax
    Push(c, c.esi);  // 005B57C5 push esi
    W32(c.ebp + 0x8u, c.edx);  // 005B57C6 mov [ebp+0x08], edx
    CallAt(c, 0x005B4200, 0x005B57CE);  // 005B57C9 call 0x005B4200
    c.esp = c.esp + 0xCu;  // 005B57CE add esp, 0x0C
    Push(c, 0x0u);  // 005B57D1 push 0x00
    Push(c, 0x0u);  // 005B57D3 push 0x00
    CallAt(c, 0x001F2302, 0x005B57DA);  // 005B57D5 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 005B57DA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 005B57DD pop edi
    c.esi = Pop(c);  // 005B57DE pop esi
    W32(c.fs_base, c.ecx);  // 005B57DF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B57E6 pop ebx
    c.esp = c.ebp;  // 005B57E7 mov esp, ebp
    c.ebp = Pop(c);  // 005B57E9 pop ebp
    return Ret(c, 0x4);  // 005B57EA ret 0x04
}

// HashMap_InsertSigned_LIBEATOR (005B57F0): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted} (the same code as HashMap_InsertSigned_PROLOGUE, 0x00460650, of PROLOGUE)
void HashMap_InsertSigned_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 005B57F0 push ecx
    Push(c, c.ebx);  // 005B57F1 push ebx
    Push(c, c.ebp);  // 005B57F2 push ebp
    Push(c, c.esi);  // 005B57F3 push esi
    c.esi = c.ecx;  // 005B57F4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 005B57F6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 005B57F9 push edi
    c.edi = R32(c.esi + 0x24u);  // 005B57FA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 005B57FD shr eax, 0x02
    if (c.edi > c.eax) goto loc_005B5959;  // 005B5802 jnbe 0x005B5959
    c.edx = R32(c.esi + 0x14u);  // 005B5808 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 005B580D lea ecx, [esi+0x10]
    if (ua == 0) {  // 005B5810 jnz 0x005B5816
        c.eax = 0u;  // 005B5812 xor eax, eax
        goto loc_005B581E;  // 005B5814 jmp 0x005B581E
    }
    c.eax = R32(c.ecx + 0x8u);  // 005B5816 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 005B5819 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B581B sar eax, 0x02
loc_005B581E:
    c.eax = c.eax - 1u;  // 005B581E dec eax
    if (c.eax > c.edi) goto loc_005B584C;  // 005B5821 jnbe 0x005B584C
    c.edx = R32(c.ecx + 0x4u);  // 005B5823 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 005B5828 jnz 0x005B582E
        c.eax = 0u;  // 005B582A xor eax, eax
        goto loc_005B5836;  // 005B582C jmp 0x005B5836
    }
    c.eax = R32(c.ecx + 0x8u);  // 005B582E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 005B5831 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B5833 sar eax, 0x02
loc_005B5836:
    c.edx = R32(c.esi + 0x8u);  // 005B5836 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 005B5839 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 005B583D mov [esi+0x20], eax
    Push(c, c.edx);  // 005B5840 push edx
    c.eax = c.eax + 0x2u;  // 005B5841 add eax, 0x02
    Push(c, c.eax);  // 005B5844 push eax
    CallAt(c, 0x005B54A0, 0x005B584A);  // 005B5845 call 0x005B54A0
    goto loc_005B585A;  // 005B584A jmp 0x005B585A
loc_005B584C:
    c.eax = R32(c.esi + 0x20u);  // 005B584C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_005B585A;  // 005B5851 jnb 0x005B585A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 005B5853 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 005B5857 mov [esi+0x20], ecx
loc_005B585A:
    c.eax = R32(c.esi + 0x20u);  // 005B585A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 005B585D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 005B5860 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 005B5863 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 005B5865 sub edx, eax
    c.edx = c.edx - 1u;  // 005B5867 dec edx
    c.ebx = c.edx * 4;  // 005B5868 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 005B586F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 005B5872 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 005B5878 mov [esp+0x10], edx
    if (ua == ub) goto loc_005B5956;  // 005B587C jz 0x005B5956
loc_005B5882:
    c.eax = R32(c.edi + 0x8u);  // 005B5882 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 005B5885 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 005B5888 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 005B588D and eax, ebp
    if (c.eax == c.edx) {  // 005B5891 jnz 0x005B589A
        c.edi = R32(c.edi);  // 005B5893 mov edi, [edi]
        goto loc_005B593C;  // 005B5895 jmp 0x005B593C
    }
    c.ebp = R32(c.edi);  // 005B589A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_005B5912;  // 005B589F jz 0x005B5912
    c.ecx = R32(c.esi + 0x14u);  // 005B58A1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 005B58A4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 005B58A8 mov eax, edx
    if (ua != ub) goto loc_005B58CA;  // 005B58AA jnz 0x005B58CA
    c.esp = c.esp;  // 005B58AC lea esp, [esp]
loc_005B58B0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 005B58B2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 005B58B5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 005B58B8 mov [ecx], ebp
    if (ua == 0) goto loc_005B58CA;  // 005B58BA jz 0x005B58CA
    c.ecx = R32(c.esi + 0x14u);  // 005B58BC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 005B58BF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 005B58C0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 005B58C5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_005B58B0;  // 005B58C8 jz 0x005B58B0
loc_005B58CA:
    c.ebx = R32(c.esi + 0x8u);  // 005B58CA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 005B58CD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 005B58D2 jz 0x005B58DF
        Push(c, 0x0u);  // 005B58D4 push 0x00
        CallAt(c, 0x005B5380, 0x005B58DB);  // 005B58D6 call 0x005B5380
        c.edx = R32(c.esp + 0x10u);  // 005B58DB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 005B58DF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 005B58E2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 005B58E4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 005B58E7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 005B58E9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 005B58EC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 005B58EE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 005B58F1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 005B58F4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 005B58F7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 005B58FA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 005B58FD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 005B5900 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 005B5903 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 005B5906 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 005B5909 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 005B590C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 005B5910 mov [ecx], eax
loc_005B5912:
    c.eax = R32(c.esi + 0x24u);  // 005B5912 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_005B5935;  // 005B5917 jnb 0x005B5935
    c.esp = c.esp;  // 005B5919 lea esp, [esp]
loc_005B5920:
    c.ecx = R32(c.esi + 0x14u);  // 005B5920 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 005B5923 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 005B5929 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_005B5935;  // 005B592C jnz 0x005B5935
    c.eax = c.eax - 1u;  // 005B592E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 005B5931 mov [ecx], edi
    if (ua < ub) goto loc_005B5920;  // 005B5933 jb 0x005B5920
loc_005B5935:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_005B5956;  // 005B5938 jz 0x005B5956
    c.edi = c.ebp;  // 005B593A mov edi, ebp
loc_005B593C:
    c.eax = R32(c.esi + 0x14u);  // 005B593C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 005B593F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 005B5946 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 005B594C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_005B5882;  // 005B5950 jnz 0x005B5882
loc_005B5956:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 005B5956 inc [esi+0x24]
loc_005B5959:
    c.ebp = R32(c.esp + 0x1Cu);  // 005B5959 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 005B595D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 005B5960 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 005B5963 mov edi, [esi+0x24]
    c.eax = c.edx;  // 005B5966 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 005B5968 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 005B596D and eax, ecx
    if (c.edi <= c.eax) {  // 005B5971 jnbe 0x005B597C
        c.ecx = c.ecx >> 1u;  // 005B5973 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 005B5975 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 005B5978 sub edi, ecx
        c.eax = c.eax + c.edi;  // 005B597A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 005B597C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 005B597F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 005B5986 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 005B598A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 005B598E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_005B59A9;  // 005B5993 jz 0x005B59A9
loc_005B5995:
    c.edi = R32(c.edi + 0x4u);  // 005B5995 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_005B5A19;  // 005B599B jle 0x005B5A19
    c.eax = R32(c.esi + 0x14u);  // 005B599D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 005B59A0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005B59A3 add eax, ebx
    if (c.edi != c.ecx) goto loc_005B5995;  // 005B59A7 jnz 0x005B5995
loc_005B59A9:
    c.edx = R32(c.edi + 0x4u);  // 005B59A9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 005B59AC push ebp
    Push(c, c.edx);  // 005B59AD push edx
    c.ecx = c.esi + 0x4u;  // 005B59AE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 005B59B1 push edi
    CallAt(c, 0x005B4CA0, 0x005B59B7);  // 005B59B2 call 0x005B4CA0
    Push(c, 0x1u);  // 005B59B7 push 0x01
    c.ecx = c.esi + 0x4u;  // 005B59B9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 005B59BC mov ebp, eax
    CallAt(c, 0x005B5380, 0x005B59C3);  // 005B59BE call 0x005B5380
    W32(c.edi + 0x4u, c.ebp);  // 005B59C3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 005B59C6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 005B59C9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 005B59CB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 005B59CE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 005B59D1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 005B59D4 add eax, ebx
    if (c.edi != c.edx) goto loc_005B5A07;  // 005B59D8 jnz 0x005B5A07
    c.ebx = c.ebx;  // 005B59DA lea ebx, [ebx]
loc_005B59E0:
    c.eax = R32(c.esi + 0x14u);  // 005B59E0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 005B59E3 add eax, ebx
    W32(c.eax, c.ecx);  // 005B59E5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 005B59E7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_005B5A07;  // 005B59ED jz 0x005B5A07
    c.eax = c.eax - 1u;  // 005B59EF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 005B59F0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 005B59F4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 005B59FB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 005B59FE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005B5A01 add eax, ebx
    if (c.edi == c.edx) goto loc_005B59E0;  // 005B5A05 jz 0x005B59E0
loc_005B5A07:
    c.eax = R32(c.esp + 0x18u);  // 005B5A07 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 005B5A0B pop edi
    c.esi = Pop(c);  // 005B5A0C pop esi
    c.ebp = Pop(c);  // 005B5A0D pop ebp
    W32(c.eax, c.ecx);  // 005B5A0E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 005B5A10 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 005B5A14 pop ebx
    c.ecx = Pop(c);  // 005B5A15 pop ecx
    return Ret(c, 0x8);  // 005B5A16 ret 0x08
loc_005B5A19:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_005B5A1F;  // 005B5A19 jnl 0x005B5A1F (reached only from 005B599B jle 0x005B5A19 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 005B5A1B mov edi, [edi]
    goto loc_005B59A9;  // 005B5A1D jmp 0x005B59A9
loc_005B5A1F:
    c.eax = R32(c.esp + 0x18u);  // 005B5A1F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 005B5A23 mov [eax], edi
    c.edi = Pop(c);  // 005B5A25 pop edi
    c.esi = Pop(c);  // 005B5A26 pop esi
    c.ebp = Pop(c);  // 005B5A27 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 005B5A28 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 005B5A2C pop ebx
    c.ecx = Pop(c);  // 005B5A2D pop ecx
    return Ret(c, 0x8);  // 005B5A2E ret 0x08
}

// AllocAndConstruct_Catch_LIBEATOR (005B5BE8): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_LIBEATOR(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 005B5BE8 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 005B5BEB push eax
    CallAt(c, 0x002F5E10, 0x005B5BF1);  // 005B5BEC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005B5BF1 add esp, 0x04
    Push(c, 0x0u);  // 005B5BF4 push 0x00
    Push(c, 0x0u);  // 005B5BF6 push 0x00
    CallAt(c, 0x001F2302, 0x005B5BFD);  // 005B5BF8 call 0x001F2302
    x86_trap(c, 0x5B5BFD, "int3");  // 005B5BFD int3
}

// AllocAndConstruct_Catch_LIBEATOR_5B5C78 (005B5C78): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_LIBEATOR_5B5C78(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 005B5C78 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 005B5C7B push eax
    CallAt(c, 0x002F5E10, 0x005B5C81);  // 005B5C7C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005B5C81 add esp, 0x04
    Push(c, 0x0u);  // 005B5C84 push 0x00
    Push(c, 0x0u);  // 005B5C86 push 0x00
    CallAt(c, 0x001F2302, 0x005B5C8D);  // 005B5C88 call 0x001F2302
    x86_trap(c, 0x5B5C8D, "int3");  // 005B5C8D int3
}

// HashMap_InsertSigned_LIBEATOR_5B5E70 (005B5E70): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted} (the same code as HashMap_InsertSigned_PROLOGUE, 0x00460650, of PROLOGUE)
void HashMap_InsertSigned_LIBEATOR_5B5E70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 005B5E70 push ecx
    Push(c, c.ebx);  // 005B5E71 push ebx
    Push(c, c.ebp);  // 005B5E72 push ebp
    Push(c, c.esi);  // 005B5E73 push esi
    c.esi = c.ecx;  // 005B5E74 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 005B5E76 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 005B5E79 push edi
    c.edi = R32(c.esi + 0x24u);  // 005B5E7A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 005B5E7D shr eax, 0x02
    if (c.edi > c.eax) goto loc_005B5FD9;  // 005B5E82 jnbe 0x005B5FD9
    c.edx = R32(c.esi + 0x14u);  // 005B5E88 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 005B5E8D lea ecx, [esi+0x10]
    if (ua == 0) {  // 005B5E90 jnz 0x005B5E96
        c.eax = 0u;  // 005B5E92 xor eax, eax
        goto loc_005B5E9E;  // 005B5E94 jmp 0x005B5E9E
    }
    c.eax = R32(c.ecx + 0x8u);  // 005B5E96 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 005B5E99 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B5E9B sar eax, 0x02
loc_005B5E9E:
    c.eax = c.eax - 1u;  // 005B5E9E dec eax
    if (c.eax > c.edi) goto loc_005B5ECC;  // 005B5EA1 jnbe 0x005B5ECC
    c.edx = R32(c.ecx + 0x4u);  // 005B5EA3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 005B5EA8 jnz 0x005B5EAE
        c.eax = 0u;  // 005B5EAA xor eax, eax
        goto loc_005B5EB6;  // 005B5EAC jmp 0x005B5EB6
    }
    c.eax = R32(c.ecx + 0x8u);  // 005B5EAE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 005B5EB1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B5EB3 sar eax, 0x02
loc_005B5EB6:
    c.edx = R32(c.esi + 0x8u);  // 005B5EB6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 005B5EB9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 005B5EBD mov [esi+0x20], eax
    Push(c, c.edx);  // 005B5EC0 push edx
    c.eax = c.eax + 0x2u;  // 005B5EC1 add eax, 0x02
    Push(c, c.eax);  // 005B5EC4 push eax
    CallAt(c, 0x005B54A0, 0x005B5ECA);  // 005B5EC5 call 0x005B54A0
    goto loc_005B5EDA;  // 005B5ECA jmp 0x005B5EDA
loc_005B5ECC:
    c.eax = R32(c.esi + 0x20u);  // 005B5ECC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_005B5EDA;  // 005B5ED1 jnb 0x005B5EDA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 005B5ED3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 005B5ED7 mov [esi+0x20], ecx
loc_005B5EDA:
    c.eax = R32(c.esi + 0x20u);  // 005B5EDA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 005B5EDD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 005B5EE0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 005B5EE3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 005B5EE5 sub edx, eax
    c.edx = c.edx - 1u;  // 005B5EE7 dec edx
    c.ebx = c.edx * 4;  // 005B5EE8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 005B5EEF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 005B5EF2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 005B5EF8 mov [esp+0x10], edx
    if (ua == ub) goto loc_005B5FD6;  // 005B5EFC jz 0x005B5FD6
loc_005B5F02:
    c.eax = R32(c.edi + 0x8u);  // 005B5F02 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 005B5F05 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 005B5F08 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 005B5F0D and eax, ebp
    if (c.eax == c.edx) {  // 005B5F11 jnz 0x005B5F1A
        c.edi = R32(c.edi);  // 005B5F13 mov edi, [edi]
        goto loc_005B5FBC;  // 005B5F15 jmp 0x005B5FBC
    }
    c.ebp = R32(c.edi);  // 005B5F1A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_005B5F92;  // 005B5F1F jz 0x005B5F92
    c.ecx = R32(c.esi + 0x14u);  // 005B5F21 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 005B5F24 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 005B5F28 mov eax, edx
    if (ua != ub) goto loc_005B5F4A;  // 005B5F2A jnz 0x005B5F4A
    c.esp = c.esp;  // 005B5F2C lea esp, [esp]
loc_005B5F30:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 005B5F32 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 005B5F35 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 005B5F38 mov [ecx], ebp
    if (ua == 0) goto loc_005B5F4A;  // 005B5F3A jz 0x005B5F4A
    c.ecx = R32(c.esi + 0x14u);  // 005B5F3C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 005B5F3F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 005B5F40 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 005B5F45 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_005B5F30;  // 005B5F48 jz 0x005B5F30
loc_005B5F4A:
    c.ebx = R32(c.esi + 0x8u);  // 005B5F4A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 005B5F4D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 005B5F52 jz 0x005B5F5F
        Push(c, 0x0u);  // 005B5F54 push 0x00
        CallAt(c, 0x005B5090, 0x005B5F5B);  // 005B5F56 call 0x005B5090
        c.edx = R32(c.esp + 0x10u);  // 005B5F5B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 005B5F5F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 005B5F62 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 005B5F64 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 005B5F67 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 005B5F69 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 005B5F6C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 005B5F6E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 005B5F71 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 005B5F74 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 005B5F77 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 005B5F7A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 005B5F7D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 005B5F80 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 005B5F83 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 005B5F86 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 005B5F89 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 005B5F8C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 005B5F90 mov [ecx], eax
loc_005B5F92:
    c.eax = R32(c.esi + 0x24u);  // 005B5F92 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_005B5FB5;  // 005B5F97 jnb 0x005B5FB5
    c.esp = c.esp;  // 005B5F99 lea esp, [esp]
loc_005B5FA0:
    c.ecx = R32(c.esi + 0x14u);  // 005B5FA0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 005B5FA3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 005B5FA9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_005B5FB5;  // 005B5FAC jnz 0x005B5FB5
    c.eax = c.eax - 1u;  // 005B5FAE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 005B5FB1 mov [ecx], edi
    if (ua < ub) goto loc_005B5FA0;  // 005B5FB3 jb 0x005B5FA0
loc_005B5FB5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_005B5FD6;  // 005B5FB8 jz 0x005B5FD6
    c.edi = c.ebp;  // 005B5FBA mov edi, ebp
loc_005B5FBC:
    c.eax = R32(c.esi + 0x14u);  // 005B5FBC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 005B5FBF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 005B5FC6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 005B5FCC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_005B5F02;  // 005B5FD0 jnz 0x005B5F02
loc_005B5FD6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 005B5FD6 inc [esi+0x24]
loc_005B5FD9:
    c.ebp = R32(c.esp + 0x1Cu);  // 005B5FD9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 005B5FDD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 005B5FE0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 005B5FE3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 005B5FE6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 005B5FE8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 005B5FED and eax, ecx
    if (c.edi <= c.eax) {  // 005B5FF1 jnbe 0x005B5FFC
        c.ecx = c.ecx >> 1u;  // 005B5FF3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 005B5FF5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 005B5FF8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 005B5FFA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 005B5FFC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 005B5FFF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 005B6006 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 005B600A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 005B600E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_005B6029;  // 005B6013 jz 0x005B6029
loc_005B6015:
    c.edi = R32(c.edi + 0x4u);  // 005B6015 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_005B6099;  // 005B601B jle 0x005B6099
    c.eax = R32(c.esi + 0x14u);  // 005B601D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 005B6020 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005B6023 add eax, ebx
    if (c.edi != c.ecx) goto loc_005B6015;  // 005B6027 jnz 0x005B6015
loc_005B6029:
    c.edx = R32(c.edi + 0x4u);  // 005B6029 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 005B602C push ebp
    Push(c, c.edx);  // 005B602D push edx
    c.ecx = c.esi + 0x4u;  // 005B602E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 005B6031 push edi
    CallAt(c, 0x005B5B70, 0x005B6037);  // 005B6032 call 0x005B5B70
    Push(c, 0x1u);  // 005B6037 push 0x01
    c.ecx = c.esi + 0x4u;  // 005B6039 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 005B603C mov ebp, eax
    CallAt(c, 0x005B5090, 0x005B6043);  // 005B603E call 0x005B5090
    W32(c.edi + 0x4u, c.ebp);  // 005B6043 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 005B6046 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 005B6049 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 005B604B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 005B604E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 005B6051 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 005B6054 add eax, ebx
    if (c.edi != c.edx) goto loc_005B6087;  // 005B6058 jnz 0x005B6087
    c.ebx = c.ebx;  // 005B605A lea ebx, [ebx]
loc_005B6060:
    c.eax = R32(c.esi + 0x14u);  // 005B6060 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 005B6063 add eax, ebx
    W32(c.eax, c.ecx);  // 005B6065 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 005B6067 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_005B6087;  // 005B606D jz 0x005B6087
    c.eax = c.eax - 1u;  // 005B606F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 005B6070 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 005B6074 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 005B607B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 005B607E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005B6081 add eax, ebx
    if (c.edi == c.edx) goto loc_005B6060;  // 005B6085 jz 0x005B6060
loc_005B6087:
    c.eax = R32(c.esp + 0x18u);  // 005B6087 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 005B608B pop edi
    c.esi = Pop(c);  // 005B608C pop esi
    c.ebp = Pop(c);  // 005B608D pop ebp
    W32(c.eax, c.ecx);  // 005B608E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 005B6090 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 005B6094 pop ebx
    c.ecx = Pop(c);  // 005B6095 pop ecx
    return Ret(c, 0x8);  // 005B6096 ret 0x08
loc_005B6099:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_005B609F;  // 005B6099 jnl 0x005B609F (reached only from 005B601B jle 0x005B6099 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 005B609B mov edi, [edi]
    goto loc_005B6029;  // 005B609D jmp 0x005B6029
loc_005B609F:
    c.eax = R32(c.esp + 0x18u);  // 005B609F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 005B60A3 mov [eax], edi
    c.edi = Pop(c);  // 005B60A5 pop edi
    c.esi = Pop(c);  // 005B60A6 pop esi
    c.ebp = Pop(c);  // 005B60A7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 005B60A8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 005B60AC pop ebx
    c.ecx = Pop(c);  // 005B60AD pop ecx
    return Ret(c, 0x8);  // 005B60AE ret 0x08
}

// BroLvl_liberator_Call92239C_LIBEATOR (005673A0): a piece of FUN_00567290 (+0x100); 0x92239C and 0x922394; the script interface's 0x92239C, 0x922394; no return of its own (runs on or jumps on) (the same code as BroLvl_liberator_Call92239C, 0x00567390, of LIBEATOR)
void BroLvl_liberator_Call92239C_LIBEATOR(X86Context& c) {
    CallAt(c, R32(0x92239Cu), 0x005673A6);  // 005673A0 call [0x0092239C]
    return Jump(c, R32(0x922394u));  // 005673A6 jmp [0x00922394]
}

// BroLvl_liberator_Call92239C_LIBEATOR_5673B0 (005673B0): a piece of FUN_00567290 (+0x100); 0x92239C and 0x922398; the script interface's 0x92239C, 0x922398; no return of its own (runs on or jumps on) (the same code as BroLvl_liberator_Call92239C, 0x00567390, of LIBEATOR)
void BroLvl_liberator_Call92239C_LIBEATOR_5673B0(X86Context& c) {
    CallAt(c, R32(0x92239Cu), 0x005673B6);  // 005673B0 call [0x0092239C]
    return Jump(c, R32(0x922398u));  // 005673B6 jmp [0x00922398]
}

// BroLvl_liberator_Call922230_LIBEATOR (00567450): 0x922230 on the entity; the script interface's 0x922230 (the same code as BroLvl_liberator_Call922230, 0x00567150, of LIBEATOR)
void BroLvl_liberator_Call922230_LIBEATOR(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 00567450 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0056745B);  // 00567455 call [0x00922230]
    c.eax = R32(c.esp + 0x8u);  // 0056745B mov eax, [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0056745F fld [esp+0x0C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00567463 fxch st1
    c.esp = c.esp + 0x4u;  // 00567465 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00567468 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0056746A fstp st0
    if (da >= db) {  // 0056746C jb 0x00567472
        W8(c.eax, uint8_t(0x1u));  // 0056746E mov byte ptr [eax], 0x01
        return Ret(c);  // 00567471 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 00567472 mov byte ptr [eax], 0x00
    return Ret(c);  // 00567475 ret
}

// BroLvl_liberator_Call922230_LIBEATOR_5675A0 (005675A0): 0x922230 on the entity; the script interface's 0x922230 (the same code as BroLvl_liberator_Call922230, 0x00567150, of LIBEATOR)
void BroLvl_liberator_Call922230_LIBEATOR_5675A0(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 005675A0 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005675AB);  // 005675A5 call [0x00922230]
    c.eax = R32(c.esp + 0x8u);  // 005675AB mov eax, [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 005675AF fld [esp+0x0C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005675B3 fxch st1
    c.esp = c.esp + 0x4u;  // 005675B5 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005675B8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005675BA fstp st0
    if (da >= db) {  // 005675BC jb 0x005675C2
        W8(c.eax, uint8_t(0x1u));  // 005675BE mov byte ptr [eax], 0x01
        return Ret(c);  // 005675C1 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 005675C2 mov byte ptr [eax], 0x00
    return Ret(c);  // 005675C5 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_LIBEATOR (00567880): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_LIBEATOR(X86Context& c) {
    if (c.ecx != 0x5689D8A7u) {  // 00567886 jz 0x0056788B
        c.eax = 0u;  // 00567888 xor eax, eax
        return Ret(c);  // 0056788A ret
    }
    if (c.eax != 0) {  // 0056788D jz 0x0056789D
        c.ecx = R32(0x8C91C4u);  // 0056788F mov ecx, [0x008C91C4]
        W32(c.eax, c.ecx);  // 00567895 mov [eax], ecx
        c.eax = R32(0x8C91C4u);  // 00567897 mov eax, [0x008C91C4]
        return Ret(c);  // 0056789C ret
    }
    W32(0x8C91C4u, c.edx);  // 0056789D mov [0x008C91C4], edx
    c.eax = c.edx;  // 005678A3 mov eax, edx
    return Ret(c);  // 005678A5 ret
}

// BroLvl_libeator_AnimCallByNames (00567AC0): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_libeator_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00567AC0 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 00567AC3 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00567AC7 push esi
    Push(c, c.eax);  // 00567AC8 push eax
    c.ecx = c.esp + 0xCu;  // 00567AC9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00567ACD push ecx
    W32(c.esp + 0xCu, 0x0u);  // 00567ACE mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x00567ADB);  // 00567AD6 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 00567ADB mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 00567ADF mov esi, [eax]
    Push(c, c.edx);  // 00567AE1 push edx
    c.eax = c.esp + 0x14u;  // 00567AE2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00567AE6 push eax
    CallAt(c, 0x0011D890, 0x00567AEC);  // 00567AE7 call 0x0011D890
    c.eax = R32(c.eax);  // 00567AEC mov eax, [eax]
    Push(c, 0x0u);  // 00567AEE push 0x00
    c.ecx = c.esp + 0x18u;  // 00567AF0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00567AF4 push ecx
    Push(c, c.eax);  // 00567AF5 push eax
    Push(c, c.esi);  // 00567AF6 push esi
    CallAt(c, 0x005678C0, 0x00567AFC);  // 00567AF7 call 0x005678C0
    c.ecx = R32(c.esp + 0x24u);  // 00567AFC mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 00567B00 add esp, 0x20
    c.eax = 0u - c.eax;  // 00567B03 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 00567B05 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 00567B07 and eax, ecx
    c.esi = Pop(c);  // 00567B09 pop esi
    c.esp = c.esp + 0x8u;  // 00567B0A add esp, 0x08
    return Ret(c);  // 00567B0D ret
}

// BroLvl_liberator_Call922230_LIBEATOR_568D40 (00568D40): 0x922230 on the entity; the script interface's 0x922230 (the same code as BroLvl_liberator_Call922230, 0x00567150, of LIBEATOR)
void BroLvl_liberator_Call922230_LIBEATOR_568D40(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 00568D40 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00568D4B);  // 00568D45 call [0x00922230]
    c.eax = R32(c.esp + 0x8u);  // 00568D4B mov eax, [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00568D4F fld [esp+0x0C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00568D53 fxch st1
    c.esp = c.esp + 0x4u;  // 00568D55 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00568D58 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00568D5A fstp st0
    if (da >= db) {  // 00568D5C jb 0x00568D62
        W8(c.eax, uint8_t(0x1u));  // 00568D5E mov byte ptr [eax], 0x01
        return Ret(c);  // 00568D61 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 00568D62 mov byte ptr [eax], 0x00
    return Ret(c);  // 00568D65 ret
}

// BroLvl_liberator_Call922230_LIBEATOR_568E20 (00568E20): 0x922230 on the entity; the script interface's 0x922230 (the same code as BroLvl_liberator_Call922230, 0x00567150, of LIBEATOR)
void BroLvl_liberator_Call922230_LIBEATOR_568E20(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 00568E20 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00568E2B);  // 00568E25 call [0x00922230]
    c.eax = R32(c.esp + 0x8u);  // 00568E2B mov eax, [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00568E2F fld [esp+0x0C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00568E33 fxch st1
    c.esp = c.esp + 0x4u;  // 00568E35 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00568E38 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00568E3A fstp st0
    if (da >= db) {  // 00568E3C jb 0x00568E42
        W8(c.eax, uint8_t(0x1u));  // 00568E3E mov byte ptr [eax], 0x01
        return Ret(c);  // 00568E41 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 00568E42 mov byte ptr [eax], 0x00
    return Ret(c);  // 00568E45 ret
}

// BroLvl_liberator_Part569030_LIBEATOR (00569030): a piece of FUN_00568a10 (+0x300) (the same code as BroLvl_liberator_Part568D10, 0x00568D10, of LIBEATOR)
void BroLvl_liberator_Part569030_LIBEATOR(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00569030 mov ecx, [esp+0x08]
    if (c.ecx == R32(0x922EC0u)) {  // 0056903A jnz 0x00569047
        c.eax = R32(c.esp + 0x4u);  // 0056903C mov eax, [esp+0x04]
        W32(c.eax, 0x0u);  // 00569040 mov dword ptr [eax], 0x00
        return Ret(c);  // 00569046 ret
    }
    if (int32_t(c.ecx) < 0) {  // 00569049 jnl 0x0056904D
        c.ecx = 0u - c.ecx;  // 0056904B neg ecx
    }
    c.eax = R32(c.esp + 0x4u);  // 0056904D mov eax, [esp+0x04]
    W32(c.eax, c.ecx);  // 00569051 mov [eax], ecx
    return Ret(c);  // 00569053 ret
}

// BroLvl_liberator_DiveSound_LIBEATOR (00569250): the sound Liberator_Dive played (0x9221DC); the texts Liberator_Dive; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC; an SEH frame (the same code as BroLvl_liberator_DiveSound, 0x005691E0, of LIBEATOR)
void BroLvl_liberator_DiveSound_LIBEATOR(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00569250 push 0xFFFFFFFF
    Push(c, 0x34C144u);  // 00569252 push 0x34C144
    c.eax = R32(c.fs_base);  // 00569257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056925D push eax
    W32(c.fs_base, c.esp);  // 0056925E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00569265 push ecx
    Push(c, 0x80557Cu);  // 00569266 push 0x80557C
    c.ecx = c.esp + 0x4u;  // 0056926B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00569274);  // 0056926F call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00569274 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 00569279 mov eax, [eax+0xCD4]
    Push(c, 0x0u);  // 0056927F push 0x00
    Push(c, 0x0u);  // 00569281 push 0x00
    Push(c, 0x0u);  // 00569283 push 0x00
    c.ecx = c.esp + 0xCu;  // 00569285 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00569289 push ecx
    Push(c, c.eax);  // 0056928A push eax
    W32(c.esp + 0x20u, 0x0u);  // 0056928B mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x00569299);  // 00569293 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00569299 add esp, 0x14
    c.ecx = c.esp;  // 0056929C lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0056929F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005692AC);  // 005692A7 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005692AC mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005692B0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005692B7 add esp, 0x10
    return Ret(c);  // 005692BA ret
}

// BroLvl_liberator_DiveSound_LIBEATOR_5692C0 (005692C0): the sound Liberator_Dive played (0x9221DC); the texts Liberator_Dive; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC; an SEH frame (the same code as BroLvl_liberator_DiveSound, 0x005691E0, of LIBEATOR)
void BroLvl_liberator_DiveSound_LIBEATOR_5692C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005692C0 push 0xFFFFFFFF
    Push(c, 0x34C156u);  // 005692C2 push 0x34C156
    c.eax = R32(c.fs_base);  // 005692C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005692CD push eax
    W32(c.fs_base, c.esp);  // 005692CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005692D5 push ecx
    Push(c, 0x80558Cu);  // 005692D6 push 0x80558C
    c.ecx = c.esp + 0x4u;  // 005692DB lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005692E4);  // 005692DF call 0x0011EB50
    c.eax = R32(0x921E54u);  // 005692E4 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 005692E9 mov eax, [eax+0xCD4]
    Push(c, 0x0u);  // 005692EF push 0x00
    Push(c, 0x0u);  // 005692F1 push 0x00
    Push(c, 0x0u);  // 005692F3 push 0x00
    c.ecx = c.esp + 0xCu;  // 005692F5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005692F9 push ecx
    Push(c, c.eax);  // 005692FA push eax
    W32(c.esp + 0x20u, 0x0u);  // 005692FB mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x00569309);  // 00569303 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00569309 add esp, 0x14
    c.ecx = c.esp;  // 0056930C lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0056930F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056931C);  // 00569317 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0056931C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00569320 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00569327 add esp, 0x10
    return Ret(c);  // 0056932A ret
}

// BroLvl_liberator_Call922230_LIBEATOR_569960 (00569960): 0x922230 on the entity; the script interface's 0x922230 (the same code as BroLvl_liberator_Call922230, 0x00567150, of LIBEATOR)
void BroLvl_liberator_Call922230_LIBEATOR_569960(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 00569960 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0056996B);  // 00569965 call [0x00922230]
    c.eax = R32(c.esp + 0x8u);  // 0056996B mov eax, [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0056996F fld [esp+0x0C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00569973 fxch st1
    c.esp = c.esp + 0x4u;  // 00569975 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00569978 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0056997A fstp st0
    if (da >= db) {  // 0056997C jb 0x00569982
        W8(c.eax, uint8_t(0x1u));  // 0056997E mov byte ptr [eax], 0x01
        return Ret(c);  // 00569981 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 00569982 mov byte ptr [eax], 0x00
    return Ret(c);  // 00569985 ret
}

// BroLvl_liberator_Call922230_LIBEATOR_569B50 (00569B50): 0x922230 on the entity; the script interface's 0x922230 (the same code as BroLvl_liberator_Call922230, 0x00567150, of LIBEATOR)
void BroLvl_liberator_Call922230_LIBEATOR_569B50(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 00569B50 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00569B5B);  // 00569B55 call [0x00922230]
    c.eax = R32(c.esp + 0x8u);  // 00569B5B mov eax, [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00569B5F fld [esp+0x0C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00569B63 fxch st1
    c.esp = c.esp + 0x4u;  // 00569B65 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00569B68 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00569B6A fstp st0
    if (da >= db) {  // 00569B6C jb 0x00569B72
        W8(c.eax, uint8_t(0x1u));  // 00569B6E mov byte ptr [eax], 0x01
        return Ret(c);  // 00569B71 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 00569B72 mov byte ptr [eax], 0x00
    return Ret(c);  // 00569B75 ret
}

// BroLvl_liberator_Part56A000_LIBEATOR (0056A000): a piece of FUN_00568a10 (+0x300) (the same code as BroLvl_liberator_Part568D10, 0x00568D10, of LIBEATOR)
void BroLvl_liberator_Part56A000_LIBEATOR(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0056A000 mov ecx, [esp+0x08]
    if (c.ecx == R32(0x922EC0u)) {  // 0056A00A jnz 0x0056A017
        c.eax = R32(c.esp + 0x4u);  // 0056A00C mov eax, [esp+0x04]
        W32(c.eax, 0x0u);  // 0056A010 mov dword ptr [eax], 0x00
        return Ret(c);  // 0056A016 ret
    }
    if (int32_t(c.ecx) < 0) {  // 0056A019 jnl 0x0056A01D
        c.ecx = 0u - c.ecx;  // 0056A01B neg ecx
    }
    c.eax = R32(c.esp + 0x4u);  // 0056A01D mov eax, [esp+0x04]
    W32(c.eax, c.ecx);  // 0056A021 mov [eax], ecx
    return Ret(c);  // 0056A023 ret
}

// BroLvl_liberator_Call922230_LIBEATOR_56A230 (0056A230): 0x922230 on the entity; the script interface's 0x922230 (the same code as BroLvl_liberator_Call922230, 0x00567150, of LIBEATOR)
void BroLvl_liberator_Call922230_LIBEATOR_56A230(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 0056A230 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0056A23B);  // 0056A235 call [0x00922230]
    c.eax = R32(c.esp + 0x8u);  // 0056A23B mov eax, [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0056A23F fld [esp+0x0C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0056A243 fxch st1
    c.esp = c.esp + 0x4u;  // 0056A245 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0056A248 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0056A24A fstp st0
    if (da >= db) {  // 0056A24C jb 0x0056A252
        W8(c.eax, uint8_t(0x1u));  // 0056A24E mov byte ptr [eax], 0x01
        return Ret(c);  // 0056A251 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 0056A252 mov byte ptr [eax], 0x00
    return Ret(c);  // 0056A255 ret
}

// ScrField_hefb05f93_LIBEATOR (0056AB10): the entity's key table field 0x703296F4 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056AB10 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056AB11 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056AB15 push esi
    Push(c, c.eax);  // 0056AB16 push eax
    CallAt(c, 0x0011DB20, 0x0056AB1C);  // 0056AB17 call 0x0011DB20
    c.esi = c.eax;  // 0056AB1C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AB1E add esp, 0x04
    if (c.esi == 0) {  // 0056AB23 jnz 0x0056AB2A
        c.esi = 0x922E94u;  // 0056AB25 mov esi, 0x922E94
    }
    Push(c, 0x703296F4u);  // 0056AB2A push 0x703296F4
    c.ecx = c.esi;  // 0056AB2F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AB36);  // 0056AB31 call 0x0011DB70
    if (c.eax == 0) {  // 0056AB38 jnz 0x0056AB59
        LoadSS(c, 0, R32(0x922EACu));  // 0056AB3A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0056AB42 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0056AB48 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056AB4C push ecx
        Push(c, 0x703296F4u);  // 0056AB4D push 0x703296F4
        c.ecx = c.esi;  // 0056AB52 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056AB59);  // 0056AB54 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056AB59 pop esi
    c.ecx = Pop(c);  // 0056AB5A pop ecx
    return Ret(c);  // 0056AB5B ret
}

// ScrField_hefb05f93_LIBEATOR_56AC20 (0056AC20): the entity's key table field 0x83353D6B set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_LIBEATOR_56AC20(X86Context& c) {
    Push(c, c.ecx);  // 0056AC20 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056AC21 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056AC25 push esi
    Push(c, c.eax);  // 0056AC26 push eax
    CallAt(c, 0x0011DB20, 0x0056AC2C);  // 0056AC27 call 0x0011DB20
    c.esi = c.eax;  // 0056AC2C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AC2E add esp, 0x04
    if (c.esi == 0) {  // 0056AC33 jnz 0x0056AC3A
        c.esi = 0x922E94u;  // 0056AC35 mov esi, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 0056AC3A push 0x83353D6B
    c.ecx = c.esi;  // 0056AC3F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AC46);  // 0056AC41 call 0x0011DB70
    if (c.eax == 0) {  // 0056AC48 jnz 0x0056AC69
        LoadSS(c, 0, R32(0x922EACu));  // 0056AC4A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0056AC52 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0056AC58 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056AC5C push ecx
        Push(c, 0x83353D6Bu);  // 0056AC5D push 0x83353D6B
        c.ecx = c.esi;  // 0056AC62 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056AC69);  // 0056AC64 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056AC69 pop esi
    c.ecx = Pop(c);  // 0056AC6A pop ecx
    return Ret(c);  // 0056AC6B ret
}

// ScrField_hefb05f93_IsDefined_LIBEATOR (0056AC70): whether the entity's key table field 0x83353D6B is defined (and valid, 0x922214); calls ScrIface_Jump9E8, ScriptKeyTable_Find; the script interface's 0x922214 (the same code as ScrField_hefb05f93_IsDefined_TUNISIA, 0x004BAC20, of TUNISIA)
void ScrField_hefb05f93_IsDefined_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0056AC70 push ecx
    Push(c, c.edi);  // 0056AC71 push edi
    c.edi = R32(c.esp + 0xCu);  // 0056AC72 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0056AC76 push edi
    CallAt(c, R32(0x922214u), 0x0056AC7D);  // 0056AC77 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056AC7D add esp, 0x04
    if (c.eax != 0) {  // 0056AC82 jz 0x0056AC91
        Push(c, c.edi);  // 0056AC84 push edi
        CallAt(c, 0x0011DB20, 0x0056AC8A);  // 0056AC85 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056AC8A add esp, 0x04
        if (c.eax != 0) goto loc_0056AC99;  // 0056AC8F jnz 0x0056AC99
    }
    W8(c.esi, uint8_t(0x0u));  // 0056AC91 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056AC94 mov eax, esi
    c.edi = Pop(c);  // 0056AC96 pop edi
    c.ecx = Pop(c);  // 0056AC97 pop ecx
    return Ret(c);  // 0056AC98 ret
loc_0056AC99:
    Push(c, 0x83353D6Bu);  // 0056AC99 push 0x83353D6B
    c.ecx = c.eax;  // 0056AC9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056ACA5);  // 0056ACA0 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0056ACA7 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0056ACAF jz 0x0056ACB5
        c.eax = R32(c.eax);  // 0056ACB1 mov eax, [eax]
        goto loc_0056ACBF;  // 0056ACB3 jmp 0x0056ACBF
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0056ACB5 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0056ACBB mov eax, [esp+0x04]
loc_0056ACBF:
    W32(c.esp + 0x4u, c.eax);  // 0056ACBF mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0056ACC3 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0056ACCC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0056ACD0 jnp 0x0056ACE3
        c.eax = 0x1u;  // 0056ACD2 mov eax, 0x01
        SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0056ACD9 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056ACDC mov byte ptr [esi], al
        c.eax = c.esi;  // 0056ACDE mov eax, esi
        c.edi = Pop(c);  // 0056ACE0 pop edi
        c.ecx = Pop(c);  // 0056ACE1 pop ecx
        return Ret(c);  // 0056ACE2 ret
    }
    c.eax = 0u;  // 0056ACE3 xor eax, eax
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0056ACE7 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056ACEA mov byte ptr [esi], al
    c.eax = c.esi;  // 0056ACEC mov eax, esi
    c.edi = Pop(c);  // 0056ACEE pop edi
    c.ecx = Pop(c);  // 0056ACEF pop ecx
    return Ret(c);  // 0056ACF0 ret
}

// ScrField_h226a4d8b_LIBEATOR (0056AF50): the entity's key table field 0x226A09BF set to a vector; calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector (the same code as ScrField_h226a4d8b_LIBEATOR, 0x0056ADA0, of LIBEATOR)
void ScrField_h226a4d8b_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056AF50 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0056AF54 sub esp, 0x0C
    Push(c, c.esi);  // 0056AF57 push esi
    Push(c, c.eax);  // 0056AF58 push eax
    CallAt(c, 0x0011DB20, 0x0056AF5E);  // 0056AF59 call 0x0011DB20
    c.esi = c.eax;  // 0056AF5E mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AF60 add esp, 0x04
    if (c.esi == 0) {  // 0056AF65 jnz 0x0056AF6C
        c.esi = 0x922E94u;  // 0056AF67 mov esi, 0x922E94
    }
    Push(c, 0x226A09BFu);  // 0056AF6C push 0x226A09BF
    c.ecx = c.esi;  // 0056AF71 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AF78);  // 0056AF73 call 0x0011DB70
    if (c.eax == 0) {  // 0056AF7A jnz 0x0056AFA7
        LoadSS(c, 0, R32(0x922EB8u));  // 0056AF7C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0056AF84 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056AF88 push ecx
        Push(c, 0x226A09BFu);  // 0056AF89 push 0x226A09BF
        c.ecx = c.esi;  // 0056AF8E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0056AF90 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0056AF96 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0056AF9C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0056AFA7);  // 0056AFA2 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0056AFA7 mov eax, [eax]
    c.esi = Pop(c);  // 0056AFA9 pop esi
    c.esp = c.esp + 0xCu;  // 0056AFAA add esp, 0x0C
    return Ret(c);  // 0056AFAD ret
}

// ScrField_hefb05f93_LIBEATOR_56B1B0 (0056B1B0): the entity's key table field 0x96613D9E set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_LIBEATOR_56B1B0(X86Context& c) {
    Push(c, c.ecx);  // 0056B1B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B1B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B1B5 push esi
    Push(c, c.eax);  // 0056B1B6 push eax
    CallAt(c, 0x0011DB20, 0x0056B1BC);  // 0056B1B7 call 0x0011DB20
    c.esi = c.eax;  // 0056B1BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B1BE add esp, 0x04
    if (c.esi == 0) {  // 0056B1C3 jnz 0x0056B1CA
        c.esi = 0x922E94u;  // 0056B1C5 mov esi, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 0056B1CA push 0x96613D9E
    c.ecx = c.esi;  // 0056B1CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B1D6);  // 0056B1D1 call 0x0011DB70
    if (c.eax == 0) {  // 0056B1D8 jnz 0x0056B1F9
        LoadSS(c, 0, R32(0x922EACu));  // 0056B1DA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0056B1E2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0056B1E8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056B1EC push ecx
        Push(c, 0x96613D9Eu);  // 0056B1ED push 0x96613D9E
        c.ecx = c.esi;  // 0056B1F2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B1F9);  // 0056B1F4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B1F9 pop esi
    c.ecx = Pop(c);  // 0056B1FA pop ecx
    return Ret(c);  // 0056B1FB ret
}

// ScrField_h226a4d8b_LIBEATOR_56B5D0 (0056B5D0): the entity's key table field 0xD8F3B227 set to a vector; calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector (the same code as ScrField_h226a4d8b_LIBEATOR, 0x0056ADA0, of LIBEATOR)
void ScrField_h226a4d8b_LIBEATOR_56B5D0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056B5D0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0056B5D4 sub esp, 0x0C
    Push(c, c.esi);  // 0056B5D7 push esi
    Push(c, c.eax);  // 0056B5D8 push eax
    CallAt(c, 0x0011DB20, 0x0056B5DE);  // 0056B5D9 call 0x0011DB20
    c.esi = c.eax;  // 0056B5DE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B5E0 add esp, 0x04
    if (c.esi == 0) {  // 0056B5E5 jnz 0x0056B5EC
        c.esi = 0x922E94u;  // 0056B5E7 mov esi, 0x922E94
    }
    Push(c, 0xD8F3B227u);  // 0056B5EC push 0xD8F3B227
    c.ecx = c.esi;  // 0056B5F1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B5F8);  // 0056B5F3 call 0x0011DB70
    if (c.eax == 0) {  // 0056B5FA jnz 0x0056B627
        LoadSS(c, 0, R32(0x922EB8u));  // 0056B5FC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0056B604 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056B608 push ecx
        Push(c, 0xD8F3B227u);  // 0056B609 push 0xD8F3B227
        c.ecx = c.esi;  // 0056B60E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0056B610 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0056B616 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0056B61C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0056B627);  // 0056B622 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0056B627 mov eax, [eax]
    c.esi = Pop(c);  // 0056B629 pop esi
    c.esp = c.esp + 0xCu;  // 0056B62A add esp, 0x0C
    return Ret(c);  // 0056B62D ret
}

// ScrField_h226a4d8b_LIBEATOR_56B8E0 (0056B8E0): the entity's key table field 0xD8F389A7 set to a vector; calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector (the same code as ScrField_h226a4d8b_LIBEATOR, 0x0056ADA0, of LIBEATOR)
void ScrField_h226a4d8b_LIBEATOR_56B8E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056B8E0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0056B8E4 sub esp, 0x0C
    Push(c, c.esi);  // 0056B8E7 push esi
    Push(c, c.eax);  // 0056B8E8 push eax
    CallAt(c, 0x0011DB20, 0x0056B8EE);  // 0056B8E9 call 0x0011DB20
    c.esi = c.eax;  // 0056B8EE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B8F0 add esp, 0x04
    if (c.esi == 0) {  // 0056B8F5 jnz 0x0056B8FC
        c.esi = 0x922E94u;  // 0056B8F7 mov esi, 0x922E94
    }
    Push(c, 0xD8F389A7u);  // 0056B8FC push 0xD8F389A7
    c.ecx = c.esi;  // 0056B901 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B908);  // 0056B903 call 0x0011DB70
    if (c.eax == 0) {  // 0056B90A jnz 0x0056B937
        LoadSS(c, 0, R32(0x922EB8u));  // 0056B90C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0056B914 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056B918 push ecx
        Push(c, 0xD8F389A7u);  // 0056B919 push 0xD8F389A7
        c.ecx = c.esi;  // 0056B91E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0056B920 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0056B926 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0056B92C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0056B937);  // 0056B932 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0056B937 mov eax, [eax]
    c.esi = Pop(c);  // 0056B939 pop esi
    c.esp = c.esp + 0xCu;  // 0056B93A add esp, 0x0C
    return Ret(c);  // 0056B93D ret
}

// ScrField_hefb05f93_LIBEATOR_56B940 (0056B940): the entity's key table field 0x56615E5C set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_LIBEATOR_56B940(X86Context& c) {
    Push(c, c.ecx);  // 0056B940 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B941 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B945 push esi
    Push(c, c.eax);  // 0056B946 push eax
    CallAt(c, 0x0011DB20, 0x0056B94C);  // 0056B947 call 0x0011DB20
    c.esi = c.eax;  // 0056B94C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B94E add esp, 0x04
    if (c.esi == 0) {  // 0056B953 jnz 0x0056B95A
        c.esi = 0x922E94u;  // 0056B955 mov esi, 0x922E94
    }
    Push(c, 0x56615E5Cu);  // 0056B95A push 0x56615E5C
    c.ecx = c.esi;  // 0056B95F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B966);  // 0056B961 call 0x0011DB70
    if (c.eax == 0) {  // 0056B968 jnz 0x0056B989
        LoadSS(c, 0, R32(0x922EACu));  // 0056B96A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0056B972 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0056B978 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056B97C push ecx
        Push(c, 0x56615E5Cu);  // 0056B97D push 0x56615E5C
        c.ecx = c.esi;  // 0056B982 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B989);  // 0056B984 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B989 pop esi
    c.ecx = Pop(c);  // 0056B98A pop ecx
    return Ret(c);  // 0056B98B ret
}

// ScrField_fire_sound_IsDefined_LIBEATOR (0056BB60): calls ScrIface_Jump9E8, ScriptKeyTable_GetStringCopy, ScriptString_Release; the script interface's 0x922214 (the same code as ScrField_fire_sound_IsDefined_KASSPASS, 0x004F31B0, of KASSPASS)
void ScrField_fire_sound_IsDefined_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056BB60 push ecx
    Push(c, c.edi);  // 0056BB61 push edi
    c.edi = R32(c.esp + 0xCu);  // 0056BB62 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0056BB66 push edi
    CallAt(c, R32(0x922214u), 0x0056BB6D);  // 0056BB67 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056BB6D add esp, 0x04
    if (c.eax != 0) {  // 0056BB72 jz 0x0056BB81
        Push(c, c.edi);  // 0056BB74 push edi
        CallAt(c, 0x0011DB20, 0x0056BB7A);  // 0056BB75 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056BB7A add esp, 0x04
        if (c.eax != 0) goto loc_0056BB89;  // 0056BB7F jnz 0x0056BB89
    }
    W8(c.esi, uint8_t(0x0u));  // 0056BB81 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056BB84 mov eax, esi
    c.edi = Pop(c);  // 0056BB86 pop edi
    c.ecx = Pop(c);  // 0056BB87 pop ecx
    return Ret(c);  // 0056BB88 ret
loc_0056BB89:
    Push(c, 0x6229C1E2u);  // 0056BB89 push 0x6229C1E2
    c.ecx = c.esp + 0x8u;  // 0056BB8E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0056BB92 push ecx
    c.ecx = c.eax;  // 0056BB93 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0056BB9A);  // 0056BB95 call 0x0052BD10
    SetLow8(c.edx, (R32(c.eax) != 0x0u) ? 1u : 0u);  // 0056BB9D setnz dl
    c.ecx = c.esp + 0x4u;  // 0056BBA0 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0056BBA4 mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0056BBAB);  // 0056BBA6 call 0x0011D640
    c.eax = c.esi;  // 0056BBAB mov eax, esi
    c.edi = Pop(c);  // 0056BBAD pop edi
    c.ecx = Pop(c);  // 0056BBAE pop ecx
    return Ret(c);  // 0056BBAF ret
}

// ScrField_h226a4d8b_LIBEATOR_56BC50 (0056BC50): the entity's key table field 0xC51BBE06 set to a vector; calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector (the same code as ScrField_h226a4d8b_LIBEATOR, 0x0056ADA0, of LIBEATOR)
void ScrField_h226a4d8b_LIBEATOR_56BC50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056BC50 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0056BC54 sub esp, 0x0C
    Push(c, c.esi);  // 0056BC57 push esi
    Push(c, c.eax);  // 0056BC58 push eax
    CallAt(c, 0x0011DB20, 0x0056BC5E);  // 0056BC59 call 0x0011DB20
    c.esi = c.eax;  // 0056BC5E mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056BC60 add esp, 0x04
    if (c.esi == 0) {  // 0056BC65 jnz 0x0056BC6C
        c.esi = 0x922E94u;  // 0056BC67 mov esi, 0x922E94
    }
    Push(c, 0xC51BBE06u);  // 0056BC6C push 0xC51BBE06
    c.ecx = c.esi;  // 0056BC71 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056BC78);  // 0056BC73 call 0x0011DB70
    if (c.eax == 0) {  // 0056BC7A jnz 0x0056BCA7
        LoadSS(c, 0, R32(0x922EB8u));  // 0056BC7C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0056BC84 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056BC88 push ecx
        Push(c, 0xC51BBE06u);  // 0056BC89 push 0xC51BBE06
        c.ecx = c.esi;  // 0056BC8E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0056BC90 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0056BC96 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0056BC9C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0056BCA7);  // 0056BCA2 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0056BCA7 mov eax, [eax]
    c.esi = Pop(c);  // 0056BCA9 pop esi
    c.esp = c.esp + 0xCu;  // 0056BCAA add esp, 0x0C
    return Ret(c);  // 0056BCAD ret
}

// BroLvl_liberator_SetBomberKeyFields_LIBEATOR (0056DB50): the bomber's key table fields 0x003768B8, 0x06ED1731, 0x06ED1732 checked and set; calls ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_06ED1731_IsDefined_LIBEATOR, ScrField_06ED1732_IsDefined_LIBEATOR; the script interface's 0x9221F4 (the same code as BroLvl_liberator_SetBomberKeyFields, 0x0056DA30, of LIBEATOR)
void BroLvl_liberator_SetBomberKeyFields_LIBEATOR(X86Context& c) {
    Push(c, c.esi);  // 0056DB50 push esi
    Push(c, c.edi);  // 0056DB51 push edi
    c.edi = R32(c.esp + 0x10u);  // 0056DB52 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0056DB56 push ecx
    c.eax = c.esp;  // 0056DB57 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0056DB59 lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0056DB5D mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0056DB64);  // 0056DB5F call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056DB64 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056DB66 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056DB6B jz 0x0056DBAF
        Push(c, c.edi);  // 0056DB6D push edi
        CallAt(c, 0x0011DB20, 0x0056DB73);  // 0056DB6E call 0x0011DB20
        c.esi = c.eax;  // 0056DB73 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056DB75 add esp, 0x04
        if (c.esi == 0) {  // 0056DB7A jnz 0x0056DB81
            c.esi = 0x922E94u;  // 0056DB7C mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0056DB81 push 0x3768B8
        c.ecx = c.esi;  // 0056DB86 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056DB8D);  // 0056DB88 call 0x0011DB70
        if (c.eax == 0) {  // 0056DB8F jnz 0x0056DBA3
            c.eax = R32(0x922EC0u);  // 0056DB91 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056DB96 push eax
            Push(c, 0x3768B8u);  // 0056DB97 push 0x3768B8
            c.ecx = c.esi;  // 0056DB9C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056DBA3);  // 0056DB9E call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0056DBA3 mov eax, [eax]
        Push(c, c.eax);  // 0056DBA5 push eax
        CallAt(c, R32(0x9221F4u), 0x0056DBAC);  // 0056DBA6 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056DBAC add esp, 0x04
    }
    Push(c, c.ecx);  // 0056DBAF push ecx
    c.eax = c.esp;  // 0056DBB0 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0056DBB2 lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0056DBB6 mov [eax], edi
    CallAt(c, 0x0056A9C0, 0x0056DBBD);  // 0056DBB8 call 0x0056A9C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056DBBD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056DBBF add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056DBC4 jz 0x0056DC08
        Push(c, c.edi);  // 0056DBC6 push edi
        CallAt(c, 0x0011DB20, 0x0056DBCC);  // 0056DBC7 call 0x0011DB20
        c.esi = c.eax;  // 0056DBCC mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056DBCE add esp, 0x04
        if (c.esi == 0) {  // 0056DBD3 jnz 0x0056DBDA
            c.esi = 0x922E94u;  // 0056DBD5 mov esi, 0x922E94
        }
        Push(c, 0x6ED1731u);  // 0056DBDA push 0x6ED1731
        c.ecx = c.esi;  // 0056DBDF mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056DBE6);  // 0056DBE1 call 0x0011DB70
        if (c.eax == 0) {  // 0056DBE8 jnz 0x0056DBFC
            c.eax = R32(0x922EC0u);  // 0056DBEA mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056DBEF push eax
            Push(c, 0x6ED1731u);  // 0056DBF0 push 0x6ED1731
            c.ecx = c.esi;  // 0056DBF5 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056DBFC);  // 0056DBF7 call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 0056DBFC mov ecx, [eax]
        Push(c, c.ecx);  // 0056DBFE push ecx
        CallAt(c, R32(0x9221F4u), 0x0056DC05);  // 0056DBFF call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056DC05 add esp, 0x04
    }
    Push(c, c.ecx);  // 0056DC08 push ecx
    c.eax = c.esp;  // 0056DC09 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0056DC0B lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0056DC0F mov [eax], edi
    CallAt(c, 0x0056AAB0, 0x0056DC16);  // 0056DC11 call 0x0056AAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056DC16 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056DC18 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056DC1D jz 0x0056DC61
        Push(c, c.edi);  // 0056DC1F push edi
        CallAt(c, 0x0011DB20, 0x0056DC25);  // 0056DC20 call 0x0011DB20
        c.esi = c.eax;  // 0056DC25 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056DC27 add esp, 0x04
        if (c.esi == 0) {  // 0056DC2C jnz 0x0056DC33
            c.esi = 0x922E94u;  // 0056DC2E mov esi, 0x922E94
        }
        Push(c, 0x6ED1732u);  // 0056DC33 push 0x6ED1732
        c.ecx = c.esi;  // 0056DC38 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056DC3F);  // 0056DC3A call 0x0011DB70
        if (c.eax == 0) {  // 0056DC41 jnz 0x0056DC55
            c.eax = R32(0x922EC0u);  // 0056DC43 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056DC48 push eax
            Push(c, 0x6ED1732u);  // 0056DC49 push 0x6ED1732
            c.ecx = c.esi;  // 0056DC4E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056DC55);  // 0056DC50 call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 0056DC55 mov edx, [eax]
        Push(c, c.edx);  // 0056DC57 push edx
        CallAt(c, R32(0x9221F4u), 0x0056DC5E);  // 0056DC58 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056DC5E add esp, 0x04
    }
    c.edi = Pop(c);  // 0056DC61 pop edi
    c.esi = Pop(c);  // 0056DC62 pop esi
    return Ret(c);  // 0056DC63 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056E770) { decomp::BroLvl_liberator_SetBombPitch_LIBEATOR(ctx); }
DECOMP_FUNC(0057F290) { decomp::BroLvl_liberator_Call922568_LIBEATOR(ctx); }
DECOMP_FUNC(005B3DC0) { decomp::LevelScript_libeator_ModuleEntry(ctx); }
DECOMP_FUNC(005B42D0) { decomp::AeThreadFunctor4_ent_i_str_ent_Invoke_LIBEATOR(ctx); }
DECOMP_FUNC(005B4530) { decomp::BroLvl_liberator_SendMessageA_LIBEATOR(ctx); }
DECOMP_FUNC(005B45B0) { decomp::ScrCall_SendGameMessageBoldCStr_LIBEATOR(ctx); }
DECOMP_FUNC(005B4A40) { decomp::WaitTilOutputInst1_f_VFunc1_LIBEATOR(ctx); }
DECOMP_FUNC(005B4A50) { decomp::WaitTilOutputInst1_f_VFunc2_LIBEATOR(ctx); }
DECOMP_FUNC(005B4B20) { decomp::DynArray_Resize4_LIBEATOR(ctx); }
DECOMP_FUNC(005B4E50) { decomp::HashMap_LowerBound_LIBEATOR(ctx); }
DECOMP_FUNC(005B4E8D) { decomp::HashMap_LowerBound_LIBEATOR_Loop(ctx); }
DECOMP_FUNC(005B5130) { decomp::std_vector_InsertN4_LIBEATOR(ctx); }
DECOMP_FUNC(005B52A1) { decomp::std_vector_InsertN4_Catch_LIBEATOR(ctx); }
DECOMP_FUNC(005B52AD) { decomp::std_vector_InsertN4_LIBEATOR_InPlace(ctx); }
DECOMP_FUNC(005B5579) { decomp::std_vector_ConstructN4_Catch_LIBEATOR(ctx); }
DECOMP_FUNC(005B5615) { decomp::std_list_InsertRange_Catch_LIBEATOR(ctx); }
DECOMP_FUNC(005B56E0) { decomp::HashMap_CopyFrom_LIBEATOR(ctx); }
DECOMP_FUNC(005B57AC) { decomp::HashMap_CopyFrom_Catch_LIBEATOR(ctx); }
DECOMP_FUNC(005B57F0) { decomp::HashMap_InsertSigned_LIBEATOR(ctx); }
DECOMP_FUNC(005B5BE8) { decomp::AllocAndConstruct_Catch_LIBEATOR(ctx); }
DECOMP_FUNC(005B5C78) { decomp::AllocAndConstruct_Catch_LIBEATOR_5B5C78(ctx); }
DECOMP_FUNC(005B5E70) { decomp::HashMap_InsertSigned_LIBEATOR_5B5E70(ctx); }
DECOMP_FUNC(005673A0) { decomp::BroLvl_liberator_Call92239C_LIBEATOR(ctx); }
DECOMP_FUNC(005673B0) { decomp::BroLvl_liberator_Call92239C_LIBEATOR_5673B0(ctx); }
DECOMP_FUNC(00567450) { decomp::BroLvl_liberator_Call922230_LIBEATOR(ctx); }
DECOMP_FUNC(005675A0) { decomp::BroLvl_liberator_Call922230_LIBEATOR_5675A0(ctx); }
DECOMP_FUNC(00567880) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_LIBEATOR(ctx); }
DECOMP_FUNC(00567AC0) { decomp::BroLvl_libeator_AnimCallByNames(ctx); }
DECOMP_FUNC(00568D40) { decomp::BroLvl_liberator_Call922230_LIBEATOR_568D40(ctx); }
DECOMP_FUNC(00568E20) { decomp::BroLvl_liberator_Call922230_LIBEATOR_568E20(ctx); }
DECOMP_FUNC(00569030) { decomp::BroLvl_liberator_Part569030_LIBEATOR(ctx); }
DECOMP_FUNC(00569250) { decomp::BroLvl_liberator_DiveSound_LIBEATOR(ctx); }
DECOMP_FUNC(005692C0) { decomp::BroLvl_liberator_DiveSound_LIBEATOR_5692C0(ctx); }
DECOMP_FUNC(00569960) { decomp::BroLvl_liberator_Call922230_LIBEATOR_569960(ctx); }
DECOMP_FUNC(00569B50) { decomp::BroLvl_liberator_Call922230_LIBEATOR_569B50(ctx); }
DECOMP_FUNC(0056A000) { decomp::BroLvl_liberator_Part56A000_LIBEATOR(ctx); }
DECOMP_FUNC(0056A230) { decomp::BroLvl_liberator_Call922230_LIBEATOR_56A230(ctx); }
DECOMP_FUNC(0056AB10) { decomp::ScrField_hefb05f93_LIBEATOR(ctx); }
DECOMP_FUNC(0056AC20) { decomp::ScrField_hefb05f93_LIBEATOR_56AC20(ctx); }
DECOMP_FUNC(0056AC70) { decomp::ScrField_hefb05f93_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056AF50) { decomp::ScrField_h226a4d8b_LIBEATOR(ctx); }
DECOMP_FUNC(0056B1B0) { decomp::ScrField_hefb05f93_LIBEATOR_56B1B0(ctx); }
DECOMP_FUNC(0056B5D0) { decomp::ScrField_h226a4d8b_LIBEATOR_56B5D0(ctx); }
DECOMP_FUNC(0056B8E0) { decomp::ScrField_h226a4d8b_LIBEATOR_56B8E0(ctx); }
DECOMP_FUNC(0056B940) { decomp::ScrField_hefb05f93_LIBEATOR_56B940(ctx); }
DECOMP_FUNC(0056BB60) { decomp::ScrField_fire_sound_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056BC50) { decomp::ScrField_h226a4d8b_LIBEATOR_56BC50(ctx); }
DECOMP_FUNC(0056DB50) { decomp::BroLvl_liberator_SetBomberKeyFields_LIBEATOR(ctx); }
